// [Alien pure view (js) | 261 fns, 0 structs | 0 effectful]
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
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** True for an integer that fits the 61-bit fixnum range (BigInt literals and floats are never fixnums). */
/** @returns {boolean} */
function xctFixP(x) {
  return (numberp(x) && (al_bool((x >= -1152921504606846976n)) && al_bool((x < 1152921504606846976n))));
}

/** Build a normalized abstract value: a fully known value is always public. */
/** @param {bigint} kz @param {bigint} ko */
function xctMk(s, kz, ko, hz, fx, rs, so) {
  const full = (al_truthy(hz) ? al_bool(((kz | ko) === 65535n)) : null);
  return [
    (al_truthy(full) ? null : s),
    kz,
    ko,
    hz,
    (al_truthy(full) ? true : fx),
    rs,
    so,
    hz,
    null,
    null,
    null,
    null,
    null
  ];
}

/** Secret flag of an abstract value. */
function xctS(v) {
  return al_at(v, 0n);
}

/** Known-zero mask of bits 0..15. */
/** @returns {bigint} */
function xctKz(v) {
  return al_at(v, 1n);
}

/** Known-one mask of bits 0..15. */
/** @returns {bigint} */
function xctKo(v) {
  return al_at(v, 2n);
}

/** True when bits 16..63 are known zero. */
function xctHz(v) {
  return al_at(v, 3n);
}

/** True when the value lies in the signed 61-bit fixnum range. */
function xctFx(v) {
  return al_at(v, 4n);
}

/** Region set the value may point into (nil = not a pointer). */
function xctRs(v) {
  return al_at(v, 5n);
}

/** Stack offset of a stack pointer (Level B), or nil. */
function xctSo(v) {
  return al_at(v, 6n);
}

/** True when the value is known non-negative. */
function xctNn(v) {
  return al_at(v, 7n);
}

/** Object position of a pointer (exact, (lb) or nil). */
function xctPo(v) {
  return al_at(v, 8n);
}

/** Possible exact byte lengths of the string v points to, when v is a tagged string pointer (object position 2). */
function xctLn(v) {
  if (al_equal(xctPo(v), 2n)) {
    return al_at(v, 9n);
  } else {
    return null;
  }
}

/**
 * True for an object length/capacity word: it counts elements of an allocated object, so it is below 2^57 (no
 * virtual address space holds 2^57 bytes) and shifting it left by at most 3 stays a non-negative fixnum.
 */
function xctSm(v) {
  return al_at(v, 10n);
}

/** Known signed lower bound of a non-negative fixnum scalar (Level B `xcb-sgn-refine`), or nil. */
function xctLb(v) {
  return al_at(v, 11n);
}

/** Proven exclusive unsigned upper bound u > 0 (0 <=u v < u, Level B `xcb-uub-refine`), or nil. */
function xctUub(v) {
  return al_at(v, 12n);
}

/** Effective exclusive unsigned upper bound u > 0 (0 <=u v < u) from slot 12 and known bits (hz + kz), or nil. */
function xctUubOf(v) {
  const u0 = xctUub(v);
  const kb = (al_truthy(xctHz(v)) ? al_wrap(((xctKz(v) ^ 65535n) + 1n)) : null);
  if ((numberp(u0) && numberp(kb))) {
    if ((u0 < kb)) {
      return u0;
    } else {
      return kb;
    }
  } else if (numberp(u0)) {
    return u0;
  } else if (numberp(kb)) {
    return kb;
  } else {
    return null;
  }
}

/** Effective lower bound of a non-negative scalar `v` (from slot 11 or exact known constant), or nil. */
function xctLbOf(v) {
  if (numberp(xctLb(v))) {
    return xctLb(v);
  } else if (al_truthy(xctKnownP(v))) {
    return xctKo(v);
  } else {
    return null;
  }
}

/** Align an inclusive non-negative bound `m` down using trailing known-zero bits `kz` (up to 64-byte stride). */
// local
/** @param {bigint} m @param {bigint} kz @returns {bigint} */
function xctAlignMax(m, kz) {
  if (((kz & 63n) === 63n)) {
    return (m & -64n);
  } else if (((kz & 31n) === 31n)) {
    return (m & -32n);
  } else if (((kz & 15n) === 15n)) {
    return (m & -16n);
  } else if (((kz & 7n) === 7n)) {
    return (m & -8n);
  } else if (((kz & 3n) === 3n)) {
    return (m & -4n);
  } else if (((kz & 1n) === 1n)) {
    return (m & -2n);
  } else {
    return m;
  }
}

/**
 * Inclusive upper bound of a proven non-negative scalar `v` (from exclusive `xct-uub-of` and trailing known-zero
 * alignment bits in `kz`), or nil when unbounded.
 */
function xctMaxOf(v) {
  const u = xctUubOf(v);
  if (((!numberp(u)) || (u <= 0n))) {
    return null;
  } else {
    return xctAlignMax(al_wrap((u - 1n)), xctKz(v));
  }
}

/** Copy v with length set ln. */
function xctWithLn(v, ln) {
  return mapPut(v, 9n, ln);
}

/** Join of two length sets: their union, or unknown (nil) when either is unknown or the union exceeds 8 lengths. */
function xctLnJoin(a, b) {
  if (((a === null) || (b === null))) {
    return null;
  } else {
    const u = xavListFold(
      ((acc, k) => {
        return mapPut(acc, k, true);
      }),
      a,
      mapKeys(b)
    );
    if ((al_len(u) > 8n)) {
      return null;
    } else {
      return u;
    }
  }
}

/** Copy v marked non-negative. */
function xctWithNn(v) {
  return mapPut(v, 7n, true);
}

/** Copy v with object position po. */
function xctWithPo(v, po) {
  return mapPut(v, 8n, po);
}

/** The region set of an unattributed pointer. */
function xctUnkRs() {
  return mapPut(new Map(), "unk", true);
}

/** A public value with no known bits that is not a pointer. */
function xctPub() {
  return xctMk(null, 0n, 0n, null, null, null, null);
}

/** Fail-closed top: a secret value that may point anywhere. */
function xctTop() {
  return xctMk(true, 0n, 0n, null, null, xctUnkRs(), null);
}

/** A secret scalar with no known bits. */
function xctSec() {
  return xctMk(true, 0n, 0n, null, null, null, null);
}

/** Abstract value of an integer constant (BigInt constants are public with no known bits). */
function xctConst(c) {
  if (al_truthy(xctFixP(c))) {
    const lo = (c & 65535n);
    const v = xctMk(null, (lo ^ 65535n), lo, (al_bool((c >= 0n)) && al_bool((c < 65536n))), true, null, null);
    if ((c >= 0n)) {
      return xctWithNn(v);
    } else {
      return v;
    }
  } else {
    return xctPub();
  }
}

/** Copy v with a new secret flag. */
function xctWithS(v, s) {
  return mapPut(v, 0n, (al_truthy(xctKnownP(v)) ? null : s));
}

/** Copy v with a new region set and stack offset. */
function xctWithRs(v, rs, so) {
  return mapPut(mapPut(v, 5n, rs), 6n, so);
}

/** True when every bit of v is known (v is a public constant). */
/** @returns {boolean} */
function xctKnownP(v) {
  return (al_truthy(xctHz(v)) ? al_bool(((xctKz(v) | xctKo(v)) === 65535n)) : null);
}

/** The low 3 bits (object tag) of v when all three are known, else -1. */
/** @returns {bigint} */
function xctLow3(v) {
  if ((((xctKz(v) | xctKo(v)) & 7n) === 7n)) {
    return (xctKo(v) & 7n);
  } else {
    return -1n;
  }
}

/** True when v is statically a tagged fixnum (low 3 bits known zero), so type dispatch on it is public. */
/** @returns {boolean} */
function xctFixnumP(v) {
  return al_bool((xctLow3(v) === 0n));
}

/** Number of consecutive known low bits of v (0..16). */
/** @param {unknown} v @param {bigint} i @returns {bigint} */
function xctTknown(v, i) {
  if ((i >= 16n)) {
    return 16n;
  } else if (((((xctKz(v) | xctKo(v)) >> (i & 63n)) & 1n) === 0n)) {
    return i;
  } else {
    return xctTknown(v, al_wrap((i + 1n)));
  }
}

/** Mask with the low n bits set (0 <= n <= 16). */
/** @param {bigint} n @returns {bigint} */
function xctLomask(n) {
  return al_wrap((al_wrap((1n << (n & 63n))) - 1n));
}

/** Union of two region sets where nil means not a pointer. */
function xctRsUnion(a, b) {
  if ((a === null)) {
    return b;
  } else if ((b === null)) {
    return a;
  } else {
    return xavMapUnion(a, b);
  }
}

/** Add the unattributed region to a region set. */
function xctRsAddUnk(rs) {
  return mapPut(((rs === null) ? new Map() : rs), "unk", true);
}

/**
 * Region set of v once its bytes round-trip through memory or a partial rewrite: its own regions, plus the
 * unattributed region for a stack address (the frame offset is lost).
 */
function xctMemRs(v) {
  if ((xctSo(v) === null)) {
    return xctRs(v);
  } else {
    return xctRsAddUnk(xctRs(v));
  }
}

/**
 * Region set rs of the words a memory access at byte offset off overlaps, as the accessed bytes carry it: an
 * unaligned access mixes the bytes of a pointer with its neighbour's, so any pointer there becomes unattributed.
 */
/** @param {bigint} off */
function xctSpanRs(rs, off) {
  if (((rs === null) || ((off & 7n) === 0n))) {
    return rs;
  } else {
    return xctRsAddUnk(rs);
  }
}

/** Join of two region sets at a control-flow merge: a pointer joined with a non-pointer becomes unattributed. */
function xctRsJoin(a, b) {
  if (((a === null) && (b === null))) {
    return null;
  } else if (((a === null) || (b === null))) {
    return mapPut(xctRsUnion(a, b), "unk", true);
  } else {
    return xavMapUnion(a, b);
  }
}

/**
 * Monotonic finite-height upper-bound join for `slot 12` (`uub`): preserves exact `u` when both sides agree or one
 * side is a known constant `< u`, otherwise jumps up through a 9-level power-of-two ladder to guarantee O(1) fixpoint.
 */
// local
/** @param {bigint} u */
function xctUubLadder(u) {
  if ((u <= 16n)) {
    return 16n;
  } else if ((u <= 32n)) {
    return 32n;
  } else if ((u <= 64n)) {
    return 64n;
  } else if ((u <= 128n)) {
    return 128n;
  } else if ((u <= 256n)) {
    return 256n;
  } else if ((u <= 512n)) {
    return 512n;
  } else if ((u <= 1024n)) {
    return 1024n;
  } else if ((u <= 4096n)) {
    return 4096n;
  } else {
    return null;
  }
}

/**
 * Join two optional exclusive unsigned upper bounds (`a`/`b` abstract values, `ua`/`ub` effective `xct-uub-of`).
 * Keeps slot 12 nil when neither side carries an explicit bound (known bits already capture `0|k`), adopts an explicit
 * bound `sb`/`sa` verbatim when it covers the other side's known-bit bound, and ladders distinct explicit bounds.
 */
// local
function xctUubJoin(a, b, ua, ub) {
  const sa = xctUub(a);
  const sb = xctUub(b);
  if (((!numberp(ua)) || (!numberp(ub)))) {
    return null;
  } else if (((sa === null) && (sb === null))) {
    return null;
  } else if ((numberp(sa) && ((sb === null) || (sb <= sa)) && (ub <= sa))) {
    return sa;
  } else if (((sa === null) && numberp(sb) && (ua <= sb))) {
    return sb;
  } else if ((numberp(sa) && numberp(sb) && (sa === sb))) {
    return sa;
  } else if ((ua === ub)) {
    return ua;
  } else if ((al_truthy(xctKnownP(a)) && (xctKo(a) < ub))) {
    return ub;
  } else if ((al_truthy(xctKnownP(b)) && (xctKo(b) < ua))) {
    return ua;
  } else {
    return xctUubLadder(((ua > ub) ? ua : ub));
  }
}

/**
 * Least upper bound of two abstract values (nil is bottom = not yet reached).
 * Joining a heap pointer with the exact tagged nil sentinel (word 7, modeled as "const" at Level A) keeps
 * its region set plus "const" rather than widening to "unk".
 */
function xctJoin(a, b) {
  if ((a === null)) {
    return b;
  } else if ((b === null)) {
    return a;
  } else if (al_truthy(xctSameP(a, b))) {
    return a;
  } else {
    const soA = xctSo(a);
    const soB = xctSo(b);
    const soEq = (al_bool((!(soA === null))) && (al_bool((!(soB === null))) && al_bool((soA === soB))));
    const ra = (
      (al_truthy(xctExactNilP(a)) && (!(xctRs(b) === null)))
        ? mapPut(new Map(), "const", true)
        : xctRs(a)
    );
    const rb = (
      (al_truthy(xctExactNilP(b)) && (!(xctRs(a) === null)))
        ? mapPut(new Map(), "const", true)
        : xctRs(b)
    );
    const rs = xctRsJoin(ra, rb);
    const rs2 = (((!al_truthy(soEq)) && ((!(soA === null)) || (!(soB === null)))) ? xctRsAddUnk(rs) : rs);
    const r = xctMk(al_or(xctS(a), () => xctS(b)), (xctKz(a) & xctKz(b)), (xctKo(a) & xctKo(b)), (al_truthy(xctHz(a)) ? xctHz(b) : null), (al_truthy(xctFx(a)) ? xctFx(b) : null), rs2, (al_truthy(soEq) ? soA : null));
    const la = xctLbOf(a);
    const lb = xctLbOf(b);
    const ua = xctUubOf(a);
    const ub = xctUubOf(b);
    return mapPut(mapPut(mapPut(xctWithLn(xctWithPo(((al_truthy(xctNn(a)) && al_truthy(xctNn(b))) ? xctWithNn(r) : r), xctPoJoin(xctPo(a), xctPo(b))), xctLnJoin(xctLn(a), xctLn(b))), 10n, (al_truthy(xctSm(a)) ? xctSm(b) : null)), 11n, (
      (numberp(la) && numberp(lb) && (numberp(xctLb(a)) || numberp(xctLb(b)) || (!(la === lb))))
        ? ((la < lb) ? la : lb)
        : null
    )), 12n, xctUubJoin(a, b, ua, ub));
  }
}

/** Lower bound of an object position (nil when unknown). */
function xctPoLb(p) {
  if ((p === null)) {
    return null;
  } else if (pairp(p)) {
    return head(p);
  } else {
    return p;
  }
}

/** Upper bound of an object position (exact integer or `(lo . hi)` finite interval; nil when unbounded/unknown). */
function xctPoUb(p) {
  if (numberp(p)) {
    return p;
  } else if ((pairp(p) && numberp(tail(p)))) {
    return tail(p);
  } else {
    return null;
  }
}

/** Join of two object positions: equal exact or interval positions stay unchanged, otherwise the smaller lower bound. */
function xctPoJoin(a, b) {
  if (((a === null) || (b === null))) {
    return null;
  } else if (al_equal(a, b)) {
    return a;
  } else {
    return [((xctPoLb(a) < xctPoLb(b)) ? xctPoLb(a) : xctPoLb(b))];
  }
}

/** Add two fixnums, returning nil if either operand or the sum leaves [-2^58, 2^58] so object positions stay below 2^63. */
/** @param {bigint} a @param {bigint} b */
function xctPoSum(a, b) {
  const lim = 288230376151711744n;
  if (((a < al_wrap((0n - lim))) || (a > lim) || (b < al_wrap((0n - lim))) || (b > lim))) {
    return null;
  } else {
    const s = al_wrap((a + b));
    if (((s < al_wrap((0n - lim))) || (s > lim))) {
      return null;
    } else {
      return s;
    }
  }
}

/** Shift an object position by a constant (preserving exact integers and `(lo . hi)` intervals). */
/** @param {bigint} k */
function xctPoAdd(p, k) {
  if ((p === null)) {
    return null;
  } else {
    const s = xctPoSum(xctPoLb(p), k);
    const u = xctPoUb(p);
    if ((s === null)) {
      return null;
    } else if ((!pairp(p))) {
      return s;
    } else if (numberp(u)) {
      const su = xctPoSum(u, k);
      if ((su === null)) {
        return [s];
      } else {
        return cons(s, su);
      }
    } else {
      return [s];
    }
  }
}

/**
 * Position of a + b (or a - b): pointer plus a known constant shifts it; a pointer with a known upper bound plus a
 * bounded non-negative scalar keeps an exact `(lo . hi)` interval; an exact pointer plus an unbounded nn scalar
 * keeps a lower bound `(lo)` (chaining a second unbounded nn offset fails closed against 2^64 wrap).
 */
/** @param {boolean} subP */
function xctPoAddsub(a, b, subP) {
  const pa = xctPo(a);
  const pb = xctPo(b);
  if (((!(pa === null)) && (pb === null) && al_truthy(xctKnownP(b)))) {
    return xctPoAdd(pa, (al_truthy(subP) ? al_wrap((0n - xctKo(b))) : xctKo(b)));
  } else if (((!(pa === null)) &&
    (pb === null) &&
    (!al_truthy(subP)) &&
    al_truthy(xctNn(b)) &&
    (xctRs(b) === null))) {
    const ua = xctPoUb(pa);
    const mb = xctMaxOf(b);
    const lbb = xctLbOf(b);
    if ((numberp(ua) && numberp(mb) && (mb <= 67108864n))) {
      const lo0 = ((numberp(lbb) && (lbb >= 0n)) ? xctPoSum(xctPoLb(pa), lbb) : xctPoLb(pa));
      const lo = ((lo0 === null) ? xctPoLb(pa) : lo0);
      const hi = xctPoSum(ua, mb);
      if ((hi === null)) {
        return [lo];
      } else {
        return cons(lo, hi);
      }
    } else if (numberp(pa)) {
      return [pa];
    } else {
      return null;
    }
  } else if (((!al_truthy(subP)) && (!(pb === null)) && (pa === null) && al_truthy(xctKnownP(a)))) {
    return xctPoAdd(pb, xctKo(a));
  } else if (((!al_truthy(subP)) &&
    (!(pb === null)) &&
    (pa === null) &&
    al_truthy(xctNn(a)) &&
    (xctRs(a) === null))) {
    const ub = xctPoUb(pb);
    const ma = xctMaxOf(a);
    const lba = xctLbOf(a);
    if ((numberp(ub) && numberp(ma) && (ma <= 67108864n))) {
      const lo0 = ((numberp(lba) && (lba >= 0n)) ? xctPoSum(xctPoLb(pb), lba) : xctPoLb(pb));
      const lo = ((lo0 === null) ? xctPoLb(pb) : lo0);
      const hi = xctPoSum(ub, ma);
      if ((hi === null)) {
        return [lo];
      } else {
        return cons(lo, hi);
      }
    } else if (numberp(pb)) {
      return [pb];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Canonical string of a region set. */
/** @returns {string} */
function xctRsSer(rs) {
  if ((rs === null)) {
    return "-";
  } else {
    return al_str(mapKeys(rs));
  }
}

/** Canonical string of an abstract value, used for change detection and call-context keys. */
/** @returns {string} */
function xctSer(v) {
  if ((v === null)) {
    return "_";
  } else {
    return ((al_truthy(xctS(v)) ? "S" : "P") + al_str(xctKz(v)) + "/" + al_str(xctKo(v)) + (al_truthy(xctHz(v)) ? "h" : "") + (al_truthy(xctFx(v)) ? "f" : "") + xctRsSer(xctRs(v)) + ((xctSo(v) === null) ? "" : ("@" + al_str(xctSo(v)))) + (al_truthy(xctNn(v)) ? "n" : "") + ((xctPo(v) === null) ? "" : ("p" + al_str(xctPo(v)))) + ((xctLn(v) === null) ? "" : ("l" + al_str(mapKeys(xctLn(v))))) + (al_truthy(xctSm(v)) ? "q" : "") + ((xctLb(v) === null) ? "" : ("b" + al_str(xctLb(v)))) + ((xctUub(v) === null) ? "" : ("u" + al_str(xctUub(v)))));
  }
}

/** True when two abstract values are identical. */
/** @returns {boolean} */
function xctSameP(a, b) {
  return al_equal(xctSer(a), xctSer(b));
}

/**
 * Bitwise and: a bit is known zero when either side is, known one when both are. Masking with a value known to be
 * a non-negative fixnum m gives a result in [0, m], and for any non-negative scalar `a` with `0 <= a < u`,
 * `(a & b) <= a < u` preserves the exclusive upper bound `u` (and symmetrically for `b`).
 */
function xctAnd(a, b) {
  const hz = al_or(xctHz(a), () => xctHz(b));
  const nfx = al_or((al_truthy(xctNn(a)) ? xctFx(a) : null), () => (al_truthy(xctNn(b)) ? xctFx(b) : null));
  const r = xctMk(al_or(xctS(a), () => xctS(b)), (xctKz(a) | xctKz(b)), (xctKo(a) & xctKo(b)), hz, (al_truthy(hz) ? hz : (al_truthy(nfx) ? nfx : (al_truthy(xctFx(a)) ? xctFx(b) : null))), xctRsUnion(xctMemRs(a), xctMemRs(b)), null);
  const r1 = ((al_truthy(xctNn(a)) || al_truthy(xctNn(b))) ? xctWithNn(r) : r);
  const ua = (
    (al_truthy(xctNn(a)) && al_truthy(xctScalarP(a)) && al_truthy(xctScalarP(b)))
      ? xctUub(a)
      : null
  );
  const ub = (
    (al_truthy(xctNn(b)) && al_truthy(xctScalarP(a)) && al_truthy(xctScalarP(b)))
      ? xctUub(b)
      : null
  );
  const u = ((numberp(ua) && numberp(ub)) ? ((ua < ub) ? ua : ub) : (numberp(ua) ? ua : (numberp(ub) ? ub : null)));
  if ((numberp(u) && (!al_truthy(xctKnownP(r1))))) {
    return mapPut(r1, 12n, u);
  } else {
    return r1;
  }
}

/** Bitwise or. */
function xctOr(a, b) {
  return xctMk(al_or(xctS(a), () => xctS(b)), (xctKz(a) & xctKz(b)), (xctKo(a) | xctKo(b)), (al_truthy(xctHz(a)) ? xctHz(b) : null), (al_truthy(xctFx(a)) ? xctFx(b) : null), xctRsUnion(xctMemRs(a), xctMemRs(b)), null);
}

/** Bitwise xor. */
function xctXor(a, b) {
  const kz = ((xctKz(a) & xctKz(b)) | (xctKo(a) & xctKo(b)));
  const ko = ((xctKz(a) & xctKo(b)) | (xctKo(a) & xctKz(b)));
  return xctMk(al_or(xctS(a), () => xctS(b)), kz, ko, (al_truthy(xctHz(a)) ? xctHz(b) : null), (al_truthy(xctFx(a)) ? xctFx(b) : null), xctRsUnion(xctMemRs(a), xctMemRs(b)), null);
}

/** True when v carries no pointer provenance (neither heap/global/TCB region set nor stack offset). */
/** @returns {boolean} */
function xctScalarP(v) {
  return (al_bool((xctRs(v) === null)) && al_bool((xctSo(v) === null)));
}

/**
 * Addition or subtraction: low bits stay known up to the first unknown bit of either operand. For pure non-pointer
 * 64-bit scalars, adding two [0, 2^16) values stays in [0, 2^17 - 2] (nn and fx, not hz), and adding two non-negative
 * fixnums [0, 2^60) stays in [0, 2^61 - 2] < 2^63 (nn only, fx cleared so sums cannot chain toward 2^63).
 */
/** @param {boolean} subP */
function xctAddsub(a, b, subP) {
  const n = ((xctTknown(a, 0n) < xctTknown(b, 0n)) ? xctTknown(a, 0n) : xctTknown(b, 0n));
  const m = xctLomask(n);
  const r = ((al_truthy(subP) ? al_wrap((xctKo(a) - xctKo(b))) : al_wrap((xctKo(a) + xctKo(b)))) & m);
  const so = (((!(xctSo(a) === null)) && al_truthy(xctKnownP(b))) ? (al_truthy(subP) ? xcbFxSub(xctSo(a), xctKo(b)) : xcbFxAdd(xctSo(a), xctKo(b))) : (((!al_truthy(subP)) && (!(xctSo(b) === null)) && al_truthy(xctKnownP(a))) ? xcbFxAdd(xctSo(b), xctKo(a)) : null));
  const rs = xctRsUnion(xctRs(a), xctRs(b));
  const rs2 = (((so === null) && ((!(xctSo(a) === null)) || (!(xctSo(b) === null)))) ? xctRsAddUnk(rs) : rs);
  const pure = (
    (rs2 === null)
      ? ((so === null) ? (al_truthy(xctScalarP(a)) ? xctScalarP(b) : null) : null)
      : null
  );
  const s = al_or(xctS(a), () => xctS(b));
  const kz = ((r ^ m) & m);
  return xctLbSub(a, b, subP, xctWithPo(((al_truthy(xctKnownP(a)) && al_truthy(xctKnownP(b))) ? xctWithRs(xctConst((al_truthy(subP) ? (xctKo(a) - xctKo(b)) : (xctKo(a) + xctKo(b)))), rs2, so) : ((al_truthy(xctKnownP(b)) &&
    (xctKo(b) === 0n) &&
    (!al_truthy(xctS(b))) &&
    al_truthy(xctScalarP(b))) ? a : (((!al_truthy(subP)) &&
    al_truthy(xctKnownP(a)) &&
    (xctKo(a) === 0n) &&
    (!al_truthy(xctS(a))) &&
    al_truthy(xctScalarP(a))) ? b : (((!al_truthy(subP)) && al_truthy(pure) && al_truthy(xctHz(a)) && al_truthy(xctHz(b))) ? xctWithNn(xctMk(s, kz, r, null, true, null, null)) : (((!al_truthy(subP)) &&
    al_truthy(pure) &&
    al_truthy(xctNn(a)) &&
    al_truthy(xctFx(a)) &&
    al_truthy(xctNn(b)) &&
    al_truthy(xctFx(b))) ? xctWithNn(xctMk(s, kz, r, null, null, null, null)) : xctMk(s, kz, r, null, null, rs2, so)))))), xctPoAddsub(a, b, subP)));
}

/**
 * Propagate lower bound (`lb`, slot 11) and exclusive unsigned upper bound (`uub`, slot 12) for pure scalar
 * `a - k` (when `lb(a) >= k >= 0`) and `a + b` (when both `a` and `b` are non-negative with bounded `xct-max-of`).
 */
/** @param {boolean} subP */
function xctLbSub(a, b, subP, r) {
  const pure = (al_truthy(xctScalarP(a)) ? xctScalarP(b) : null);
  const la = xctLbOf(a);
  const r1 = ((al_truthy(subP) && al_truthy(xctNfxKP(a, b)) && numberp(la) && (la >= xctKo(b))) ? (() => {
    const k = xctKo(b);
    const r0 = mapPut(xctWithNn(mapPut(r, 4n, true)), 11n, al_wrap((la - k)));
    const ma = xctMaxOf(a);
    if ((numberp(ma) && (ma <= 67108864n) && (ma >= k))) {
      return mapPut(r0, 12n, al_wrap((al_wrap((ma - k)) + 1n)));
    } else {
      return r0;
    }
  })() : (((!al_truthy(subP)) &&
    al_truthy(xctNfxKP(a, b)) &&
    numberp(la) &&
    (la >= 0n) &&
    (xctKo(b) >= 0n) &&
    (!al_truthy(xctKnownP(r)))) ? mapPut(r, 11n, la) : r));
  if (((!al_truthy(subP)) &&
    al_truthy(pure) &&
    al_truthy(xctNn(a)) &&
    al_truthy(xctNn(b)) &&
    (!al_truthy(xctKnownP(r1))))) {
    const ma = xctMaxOf(a);
    const mb = xctMaxOf(b);
    if ((numberp(ma) && numberp(mb) && (ma <= 67108864n) && (mb <= 67108864n))) {
      const sm = al_wrap((ma + mb));
      const r2 = mapPut(xctWithNn(r1), 4n, true);
      const r3 = ((sm < 65536n) ? mapPut(r2, 3n, true) : r2);
      if (((numberp(xctUub(a)) || numberp(xctUub(b))) && (sm <= 4096n))) {
        const ea = (numberp(xctUub(a)) ? xctAlignMax(al_wrap((xctUub(a) - 1n)), xctKz(a)) : ma);
        const eb = (numberp(xctUub(b)) ? xctAlignMax(al_wrap((xctUub(b) - 1n)), xctKz(b)) : mb);
        const es = al_wrap((ea + eb));
        if ((es <= 4096n)) {
          return mapPut(r3, 12n, al_wrap((es + 1n)));
        } else {
          return r3;
        }
      } else {
        return r3;
      }
    } else {
      return r1;
    }
  } else {
    return r1;
  }
}

/** True when a is a non-negative fixnum scalar and b a known constant in [0, 2^16): a + b < 2^61 stays non-negative. */
/** @returns {boolean} */
function xctNfxKP(a, b) {
  return (
    al_truthy(xctNn(a))
      ? (
        al_truthy(xctFx(a))
          ? (
            (xctRs(a) === null)
              ? (
                (xctSo(a) === null)
                  ? (
                    al_truthy(xctKnownP(b))
                      ? (al_bool((xctRs(b) === null)) && al_bool((xctSo(b) === null)))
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

/** Multiplication: trailing known-zero bits add up. */
function xctMul(a, b) {
  const za = xctTz(a, 0n);
  const zb = xctTz(b, 0n);
  const z = ((al_wrap((za + zb)) > 16n) ? 16n : al_wrap((za + zb)));
  const rs = xctRsUnion(xctMemRs(a), xctMemRs(b));
  if ((al_truthy(xctKnownP(a)) && al_truthy(xctKnownP(b)))) {
    return xctWithRs(xctConst((xctKo(a) * xctKo(b))), rs, null);
  } else {
    return xctMk(al_or(xctS(a), () => xctS(b)), xctLomask(z), 0n, null, null, rs, null);
  }
}

/** Number of consecutive known-zero low bits of v (0..16). */
/** @param {unknown} v @param {bigint} i @returns {bigint} */
function xctTz(v, i) {
  if ((i >= 16n)) {
    return 16n;
  } else if ((((xctKz(v) >> (i & 63n)) & 1n) === 0n)) {
    return i;
  } else {
    return xctTz(v, al_wrap((i + 1n)));
  }
}

/**
 * Shift a scalar by constant k, preserving non-negativity when the sign bit is proved zero.
 * Keep the 16-bit bound only when the source bits that would leave the low 16 are also known zero.
 */
/** @param {bigint} k */
function xctShlK(a, k) {
  if ((k <= 0n)) {
    return a;
  } else if ((al_truthy(xctKnownP(a)) && (k < 32n) && (xctRs(a) === null) && (xctSo(a) === null))) {
    return xctConst(al_wrap((xctKo(a) << (k & 63n))));
  } else if ((k >= 16n)) {
    return xctMk(xctS(a), 65535n, 0n, null, null, xctMemRs(a), null);
  } else {
    const hzNn = (al_truthy(xctHz(a)) ? (al_bool((xctRs(a) === null)) && al_bool((xctSo(a) === null))) : null);
    const hz = (al_truthy(hzNn) ? al_bool(((xctKz(a) >> (al_wrap((16n - k)) & 63n)) === xctLomask(k))) : null);
    const fxNn = (
      (k <= 3n)
        ? (
          al_truthy(xctNn(a))
            ? (al_truthy(xctFx(a)) ? (al_bool((xctRs(a) === null)) && al_bool((xctSo(a) === null))) : null)
            : null
        )
        : null
    );
    const r = xctMk(xctS(a), ((al_wrap((xctKz(a) << (k & 63n))) | xctLomask(k)) & 65535n), (al_wrap((xctKo(a) << (k & 63n))) & 65535n), hz, (al_truthy(hzNn) ? hzNn : (al_truthy(fxNn) ? xctSm(a) : null)), xctMemRs(a), null);
    const ua = (
      (al_truthy(xctNn(a)) && (xctRs(a) === null) && (xctSo(a) === null))
        ? (numberp(xctUub(a)) ? xctUub(a) : xctUubOf(a))
        : null
    );
    const nu = (
      (numberp(ua) && (ua > 0n) && (ua <= 67108864n) && (al_wrap((ua << (k & 63n))) <= 67108864n))
        ? al_wrap((ua << (k & 63n)))
        : null
    );
    const r1 = ((al_truthy(hzNn) || al_truthy(fxNn) || numberp(nu)) ? xctWithNn(r) : r);
    if (numberp(nu)) {
      return mapPut(r1, 12n, nu);
    } else {
      return r1;
    }
  }
}

/**
 * Arithmetic (arith-p) or logical right shift by the constant k; either shift keeps a non-negative value
 * non-negative (the sign bit shifted in by sar is 0) and tightens any proven `uub`.
 */
/** @param {bigint} k @param {boolean} arithP */
function xctShrK(a, k, arithP) {
  const fx = al_or(
    (al_truthy(arithP) ? al_bool((k >= 3n)) : null),
    () => ((k >= 4n) ? true : al_or(xctHz(a), () => (al_truthy(arithP) ? xctFx(a) : null)))
  );
  const rs = xctMemRs(a);
  const ua = ((al_truthy(xctNn(a)) && (xctRs(a) === null) && (xctSo(a) === null)) ? xctUubOf(a) : null);
  const nu = (
    (numberp(ua) && (ua > 0n) && (k < 16n))
      ? al_wrap(((al_wrap((ua - 1n)) >> (k & 63n)) + 1n))
      : null
  );
  const r = ((k <= 0n) ? a : (((k >= 16n) && al_truthy(xctHz(a))) ? xctWithRs(xctConst(0n), rs, null) : ((k >= 16n) ? xctMk(xctS(a), 0n, 0n, null, fx, rs, null) : (al_truthy(xctHz(a)) ? xctMk(xctS(a), ((xctKz(a) >> (k & 63n)) | (65535n ^ (65535n >> (k & 63n)))), (xctKo(a) >> (k & 63n)), true, true, rs, null) : ((!al_truthy(xctNn(a))) ? xctMk(xctS(a), (xctKz(a) >> (k & 63n)), (xctKo(a) >> (k & 63n)), null, fx, rs, null) : xctWithNn(xctMk(xctS(a), (xctKz(a) >> (k & 63n)), (xctKo(a) >> (k & 63n)), null, fx, rs, null)))))));
  if (((k > 0n) && numberp(nu))) {
    return mapPut(r, 12n, nu);
  } else {
    return r;
  }
}

/** Bitwise not. */
function xctNot(a) {
  return xctMk(xctS(a), xctKo(a), xctKz(a), null, xctFx(a), xctMemRs(a), null);
}

/** A data-dependent scalar result of the given operands with no known bits. */
/** @param {readonly unknown[]} avs */
function xctData(avs) {
  const rs = xavListFold(
    ((acc, v) => {
      return xctRsUnion(acc, xctMemRs(v));
    }),
    null,
    avs
  );
  return xctMk(xavListAnyP(
    ((v) => {
      return al_bool((!(xctS(v) === null)));
    }),
    avs
  ), 0n, 0n, null, null, rs, null);
}

/** Zero-extension from a width in bits (8, 16 or 32; 1 for booleans). */
/** @param {bigint} w */
function xctZext(a, w) {
  const rs = xctMemRs(a);
  if ((w <= 1n)) {
    return xctMk(xctS(a), (xctKz(a) | 65534n), (xctKo(a) & 1n), true, true, rs, null);
  } else if ((w <= 8n)) {
    return xctMk(xctS(a), (xctKz(a) | 65280n), (xctKo(a) & 255n), true, true, rs, null);
  } else if ((w <= 16n)) {
    return xctMk(xctS(a), xctKz(a), xctKo(a), true, true, rs, null);
  } else if ((w <= 32n)) {
    return xctWithNn(xctMk(xctS(a), xctKz(a), xctKo(a), null, true, rs, null));
  } else {
    return a;
  }
}

/** Width in bits of an AIR scalar type name (64 when unknown). */
/** @returns {bigint} */
function xctTyWidth(ty) {
  if (al_equal(ty, "b1")) {
    return 1n;
  } else if ((al_equal(ty, "i8") || al_equal(ty, "u8"))) {
    return 8n;
  } else if ((al_equal(ty, "i16") || al_equal(ty, "u16"))) {
    return 16n;
  } else if ((al_equal(ty, "i32") || al_equal(ty, "u32") || al_equal(ty, "f32"))) {
    return 32n;
  } else {
    return 64n;
  }
}

/**
 * Decide a comparison: 1 = always true, 0 = always false, -1 = data dependent. same-p means both operands are the
 * same dynamic value. Fully known operands are small non-negative integers, so signed and unsigned orders agree.
 */
/** @param {string} op @param {boolean} sameP @returns {bigint} */
function xctCmpDecide(op, a, b, sameP) {
  const eqk = (al_truthy(sameP) ? 1n : ((al_truthy(xctKnownP(a)) && al_truthy(xctKnownP(b))) ? ((xctKo(a) === xctKo(b)) ? 1n : 0n) : ((!(((xctKz(a) & xctKo(b)) | (xctKo(a) & xctKz(b))) === 0n)) ? 0n : -1n)));
  const lt = (al_truthy(sameP) ? 0n : ((al_truthy(xctKnownP(a)) && al_truthy(xctKnownP(b))) ? ((xctKo(a) < xctKo(b)) ? 1n : 0n) : -1n));
  if (al_equal(op, "eq")) {
    return eqk;
  } else if (al_equal(op, "ne")) {
    if ((eqk < 0n)) {
      return -1n;
    } else {
      return al_wrap((1n - eqk));
    }
  } else if ((lt < 0n)) {
    return -1n;
  } else if ((al_equal(op, "lt") || al_equal(op, "ult"))) {
    return lt;
  } else if ((al_equal(op, "ge") || al_equal(op, "uge"))) {
    return al_wrap((1n - lt));
  } else if ((al_equal(op, "le") || al_equal(op, "ule"))) {
    if (((lt === 1n) || (eqk === 1n))) {
      return 1n;
    } else {
      return 0n;
    }
  } else if ((al_equal(op, "gt") || al_equal(op, "ugt"))) {
    if (((lt === 1n) || (eqk === 1n))) {
      return 0n;
    } else {
      return 1n;
    }
  } else {
    return -1n;
  }
}

/** Boolean (b1) result of a comparison with decision d over operands a and b. */
/** @param {bigint} d */
function xctBoolAv(d, a, b) {
  if ((d === 1n)) {
    return xctConst(1n);
  } else if ((d === 0n)) {
    return xctConst(0n);
  } else {
    return xctMk(al_or(xctS(a), () => xctS(b)), 65534n, 0n, true, true, null, null);
  }
}

/** Decide a b1 branch condition: 1 / 0 when the low bit is known, -1 otherwise. */
/** @returns {bigint} */
function xctB1Decide(c) {
  if (((xctKo(c) & 1n) === 1n)) {
    return 1n;
  } else if (((xctKz(c) & 1n) === 1n)) {
    return 0n;
  } else {
    return -1n;
  }
}

/** Record a violation when the context is in its checking pass (deduplicated, insertion ordered). */
/** @param {XaiCfgMap} c @param {string} msg @returns {XaiCfgMap} */
function xctViol(c, msg) {
  if ((!(al_truthy((c.get("check") ?? null))))) {
    return c;
  } else if ((c.get("vseen") ?? null).has(msg)) {
    return c;
  } else {
    return mapPut(mapPut(c, "vseen", mapPut((c.get("vseen") ?? null), msg, true)), "viol", cons(msg, (c.get("viol") ?? null)));
  }
}

/**
 * Region record for id: unattributed and unknown regions are fully secret; immutable constants default public,
 * and absent mutable globals ("g:*") default public only while no unattributed secret store ("unkst") occurred.
 * The thread control block ("tcb") always reads as fully secret: its record joins only stores through TCB pointers,
 * while secrets stored at exact offsets live in the "gs" map, and a read through a TCB pointer at an offset a runtime
 * helper picks may leave the 128 KiB block (exact TCB loads read "gs" instead, xcb-tc-load-w).
 */
/** @param {XaiCfgMap} c @param {string} id */
function xctRgGet(c, id) {
  const r = ((c.get("store") ?? null).get(id) ?? null);
  if (al_equal(id, "tcb")) {
    return [true, true, null, "obj"];
  } else if ((!(r === null))) {
    return r;
  } else if (al_equal(id, "const")) {
    return [null, null, true, "obj"];
  } else if (al_equal(id, "cstr")) {
    return [null, null, true, "str"];
  } else if ((al_truthy(xavStrStartsWithP(id, "g:")) &&
    (al_truthy(xctConstCellP(al_sub(id, 2n, al_len(id)))) ||
      (!(al_truthy((c.get("unkst") ?? null))))))) {
    return [null, null, true, "obj"];
  } else {
    return [true, true, null, "obj"];
  }
}

/** Weakly join a region record into the store, flagging a store change. */
/** @param {XaiCfgMap} c @param {string} id @param {string} kind @returns {XaiCfgMap} */
function xctRgPut(c, id, ms, cs, cfx, kind) {
  if (al_equal(id, "unk")) {
    return c;
  } else {
    const old = ((c.get("store") ?? null).get(id) ?? null);
    const nr = (
      (old === null)
        ? [ms, cs, cfx, kind]
        : [
          (al_truthy(ms) ? ms : al_at(old, 0n)),
          (al_truthy(cs) ? cs : al_at(old, 1n)),
          (al_truthy(cfx) ? al_at(old, 2n) : null),
          (al_equal(kind, al_at(old, 3n)) ? kind : "obj")
        ]
    );
    if (((!(old === null)) && al_equal(old, nr))) {
      return c;
    } else {
      return mapPut(mapPut(c, "store", mapPut((c.get("store") ?? null), id, nr)), "sver", al_wrap((al_map_get_or(c, "sver", 0n) + 1n)));
    }
  }
}

/** True for region kinds whose header and length words are laid out separately from the content. */
/** @returns {boolean} */
function xctMetaKindP(kind) {
  return (al_equal(kind, "str") || (al_equal(kind, "i64vec") || al_equal(kind, "sbuf")));
}

/** End of the header/length words of a region kind (strbufs also keep their capacity in the header). */
/** @param {string} kind @returns {bigint} */
function xctMetaEnd(kind) {
  if (al_equal(kind, "sbuf")) {
    return 24n;
  } else {
    return 16n;
  }
}

/**
 * Classify an access at object-relative offset objrel (an exact offset, (lb) for an indexed access known to lie at
 * or above lb, or nil when unknown) into 0 meta, 1 content or 2 both.
 */
/** @param {string} kind @returns {bigint} */
function xctCls(kind, objrel) {
  if ((!al_truthy(xctMetaKindP(kind)))) {
    return 2n;
  } else if ((objrel === null)) {
    return 2n;
  } else if (pairp(objrel)) {
    if ((head(objrel) >= xctMetaEnd(kind))) {
      return 1n;
    } else {
      return 2n;
    }
  } else if ((objrel < 0n)) {
    return 2n;
  } else if ((objrel < xctMetaEnd(kind))) {
    return 0n;
  } else {
    return 1n;
  }
}

/**
 * Object-relative offset of [base + disp (+ idx*scale)] from the base's object position: exact, (lb) when adding
 * one proven non-negative index to an exact base position (never chaining onto a lower-bounded base), or nil.
 */
/** @param {boolean} idxP @param {boolean} idxNn */
function xctObjrel(base, disp, idxP, idxNn) {
  const p = xctPo(base);
  if (((p === null) || (!al_truthy(xctFixP(disp))))) {
    return null;
  } else if ((al_truthy(idxP) && (!al_truthy(idxNn)))) {
    return null;
  } else if (al_truthy(idxP)) {
    if (numberp(p)) {
      const s = xctPoSum(p, disp);
      if ((s === null)) {
        return null;
      } else {
        return [s];
      }
    } else {
      return null;
    }
  } else {
    return xctPoAdd(p, disp);
  }
}

/**
 * Widen an exact object-relative offset of a w-byte access that straddles a header/content boundary (16 for
 * strings and i64 vectors, 24 for strbufs) to the lower bound (lb), so it touches both header and content.
 */
/** @param {bigint} w */
function xctOrelW(objrel, w) {
  if ((!numberp(objrel))) {
    return objrel;
  } else if ((objrel < 0n)) {
    return null;
  } else if ((((objrel < 16n) && (al_wrap((objrel + w)) > 16n)) ||
    ((objrel < 24n) && (al_wrap((objrel + w)) > 24n)))) {
    return [objrel];
  } else {
    return objrel;
  }
}

/** True when an aligned 8-byte load at [base + objrel] reads a real header/length word of every region in base. */
/** @param {XaiCfgMap} c @param {bigint} w @returns {boolean} */
function xctMetaLoadP(c, base, objrel, w) {
  return (
    (w === 8n)
      ? (
        numberp(objrel)
          ? (
            (objrel >= 0n)
              ? (
                ((objrel & 7n) === 0n)
                  ? (
                    (!(xctRs(base) === null))
                      ? xavListAllP(
                        ((id) => {
                          const k = al_at(xctRgGet(c, id), 3n);
                          return (al_truthy(xctMetaKindP(k)) ? al_bool((objrel < xctMetaEnd(k))) : null);
                        }),
                        mapKeys(xctRs(base))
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

/** Tag an untainted aligned metadata word load as non-negative, and as a fixnum length/capacity word when objrel >= 8. */
function xctMetaAv(v, objrel) {
  if (al_truthy(xctS(v))) {
    return v;
  } else {
    return xctWithNn(((numberp(objrel) && (objrel >= 8n)) ? mapPut(mapPut(v, 4n, true), 10n, true) : v));
  }
}

/** Region ids of a base value; a non-pointer base is unattributed. */
/** @returns {XaiStrList} */
function xctBaseIds(base) {
  if ((xctRs(base) === null)) {
    return ["unk"];
  } else {
    return mapKeys(xctRs(base));
  }
}

/**
 * Read through base: returns (values s fx). Unattributed regions read as secret. A region-wide read of an inline
 * bump object ("hp@...") also reads the shared "hp" region, which absorbs stores made through the heap pointer.
 */
/** @param {XaiCfgMap} c @param {XaiStrList} ids */
function xctRgReadLoop(c, ids, objrel, s, fx) {
  if ((ids === null)) {
    return [s, fx];
  } else {
    const r = xctRgGet(c, head(ids));
    const k = xctCls(al_at(r, 3n), objrel);
    const ids_2 = (al_truthy(xavStrStartsWithP(head(ids), "hp@")) ? cons(head(ids), cons("hp", tail(ids))) : ids);
    if ((k === 0n)) {
      return xctRgReadLoop(c, tail(ids_2), objrel, (al_truthy(s) ? s : al_at(r, 0n)), fx);
    } else if ((k === 1n)) {
      return xctRgReadLoop(c, tail(ids_2), objrel, (al_truthy(s) ? s : al_at(r, 1n)), (al_truthy(fx) ? al_at(r, 2n) : null));
    } else {
      return xctRgReadLoop(c, tail(ids_2), objrel, (al_truthy(s) ? s : al_or(al_at(r, 0n), () => al_at(r, 1n))), (al_truthy(fx) ? al_at(r, 2n) : null));
    }
  }
}

/**
 * Read the length word (object offset 8) through regions ids: (values s fx), exact from the field slots when every
 * region tracks it (an inline-allocated string or vector keeps its public length there), else the region-wide bits.
 */
/** @param {XaiCfgMap} c @param {XaiStrList} ids */
function xctRgReadMeta(c, ids) {
  return xctRgReadWord(c, ids, 8n, 8n);
}

/** Read the header word (object offset 0) through regions ids: (values s fx). */
/** @param {XaiCfgMap} c @param {XaiStrList} ids */
function xctRgReadHdr(c, ids) {
  return xctRgReadWord(c, ids, 0n, 8n);
}

/** True when any metadata word (header at 0, length at 8, and for sbufs capacity at 16) of regions ids is secret. */
/** @param {XaiCfgMap} c @param {XaiStrList} ids @param {boolean} sbufP @returns {boolean} */
function xctRgMetaSecP(c, ids, sbufP) {
  const [hs, _hf] = xctRgReadHdr(c, ids);
  const [ms, _mf] = xctRgReadMeta(c, ids);
  if ((al_truthy(hs) || al_truthy(ms))) {
    return true;
  } else if (al_truthy(sbufP)) {
    const [cs, _cf] = xctRgReadWord(c, ids, 16n, 8n);
    return cs;
  } else {
    return null;
  }
}

/**
 * Taint and range flag of a w-byte read at objrel through regions ids: (values s fx), per region from its exact field
 * slot when it tracks one there, else from its region-wide bits.
 */
/** @param {XaiCfgMap} c @param {XaiStrList} ids @param {bigint} w */
function xctRgReadWord(c, ids, objrel, w) {
  const r = xavListFold(
    ((acc, id) => {
      const fv = xctFldLoad(c, [id], objrel, w);
      const [s, fx] = ((fv === null) ? xctRgReadLoop(c, [id], objrel, null, true) : [xctS(fv), xctFx(fv)]);
      return cons(al_or(head(acc), () => s), (al_truthy(tail(acc)) ? fx : null));
    }),
    cons(null, true),
    ids
  );
  return [head(r), tail(r)];
}

/**
 * Join a stored value's taint into every region of ids (weak update), splitting metadata from content, and drop the
 * field-sensitive slots of each written region (the store is not an exact aligned word write).
 */
/** @param {XaiCfgMap} c @param {XaiStrList} ids @returns {XaiCfgMap} */
function xctRgWriteLoop(c, ids, objrel, s, fx) {
  return xctRgJoinLoop(xavListFold(
    ((acc, id) => {
      return xctFldKill(acc, id);
    }),
    c,
    ids
  ), ids, objrel, s, fx);
}

/** True when a heap store at object-relative offset objrel is not provably at offset >= 8 (so it may overwrite [obj-8] or [obj+0]). */
/** @returns {boolean} */
function xctHdrTouchP(objrel) {
  return al_bool((!((numberp(objrel) && (objrel >= 8n)) || (pairp(objrel) && (head(objrel) >= 8n)))));
}

/** Mark region id as having had a store that may touch bytes < 8 (refcount or header word), flagging a store change. */
/** @param {XaiCfgMap} c @param {string} id @returns {XaiCfgMap} */
function xctMarkDhdr(c, id) {
  const dm = (c.get("dhdr") ?? null);
  if (((!(dm === null)) && dm.has(id))) {
    return c;
  } else {
    return mapPut(mapPut(c, "dhdr", mapPut(((dm === null) ? new Map() : dm), id, true)), "sver", al_wrap((al_map_get_or(c, "sver", 0n) + 1n)));
  }
}

/**
 * Region-wide weak join of a store into every region of ids (field slots untouched). A store into an inline-bump
 * object ("hp@...") also joins into the shared "hp" region, so reads through the heap pointer itself stay sound;
 * a store through the heap pointer itself ("hp") may reach any bump object, so it kills and joins into every one.
 */
/** @param {XaiCfgMap} c @param {XaiStrList} ids @returns {XaiCfgMap} */
function xctRgJoinLoop(c, ids, objrel, s, fx) {
  if ((ids === null)) {
    return c;
  } else {
    const id = head(ids);
    const r = xctRgGet(c, id);
    const k = xctCls(al_at(r, 3n), objrel);
    const c1 = (al_truthy(xavStrStartsWithP(id, "hp@")) ? xctRgPut(c, "hp", s, s, fx, "obj") : (al_equal(id, "hp") ? xctHpJoinAll(c, s, fx) : c));
    const c2 = (al_equal(id, "unk") ? (() => {
      const cu0 = xctRgWriteAll(c1, mapKeys((c1.get("store") ?? null)), s, fx);
      const cu = (
        al_truthy((cu0.get("unkdhdr") ?? null))
          ? cu0
          : mapPut(mapPut(cu0, "unkdhdr", true), "sver", al_wrap((al_map_get_or(cu0, "sver", 0n) + 1n)))
      );
      if ((al_truthy(s) && (!(al_truthy((cu.get("unkst") ?? null)))))) {
        return mapPut(mapPut(cu, "unkst", true), "sver", al_wrap((al_map_get_or(cu, "sver", 0n) + 1n)));
      } else {
        return cu;
      }
    })() : ((k === 0n) ? xctRgPut(c1, id, s, null, true, al_at(r, 3n)) : ((k === 1n) ? xctRgPut(c1, id, null, s, fx, al_at(r, 3n)) : xctRgPut(c1, id, s, s, fx, al_at(r, 3n)))));
    const c3 = (((!(al_equal(id, "unk"))) && al_truthy(xctHdrTouchP(objrel))) ? xctMarkDhdr(c2, id) : c2);
    return xctRgJoinLoop(c3, tail(ids), objrel, s, fx);
  }
}

/** Join a store through the heap pointer into every inline bump object region, dropping their field slots. */
/** @param {XaiCfgMap} c @returns {XaiCfgMap} */
function xctHpJoinAll(c, s, fx) {
  return xavListFold(
    ((acc, id) => {
      if (al_truthy(xavStrStartsWithP(id, "hp@"))) {
        return xctRgPut(xctFldKill(acc, id), id, s, s, fx, "obj");
      } else {
        return acc;
      }
    }),
    c,
    mapKeys((c.get("store") ?? null))
  );
}

/** A store through an unattributed pointer may alias every region: join into all of them and drop all field slots. */
/** @param {XaiCfgMap} c @param {XaiStrList} ids @returns {XaiCfgMap} */
function xctRgWriteAll(c, ids, s, fx) {
  if ((ids === null)) {
    return c;
  } else {
    const r = xctRgGet(c, head(ids));
    return xctRgWriteAll(xctRgPut(xctFldKill(c, head(ids)), head(ids), s, s, fx, al_at(r, 3n)), tail(ids), s, fx);
  }
}

/** True for an exact, non-negative, 8-byte aligned word access (the only shape a field slot tracks). */
/** @param {bigint} w @returns {boolean} */
function xctFldWordP(objrel, w) {
  return (
    numberp(objrel) &&
    (al_bool((w === 8n)) && (al_bool((objrel >= 0n)) && al_bool(((objrel & 7n) === 0n))))
  );
}

/** Start tracking the field slots of region id with initial slots m (no-op when already tracked or killed). */
/** @param {XaiCfgMap} c @param {string} id @param {XctAmap} m @returns {XaiCfgMap} */
function xctFldInit(c, id, m) {
  if ((c.get("fld") ?? null).has(id)) {
    return c;
  } else {
    return mapPut(c, "fld", mapPut((c.get("fld") ?? null), id, m));
  }
}

/** True when region id has live field slots. */
/** @param {XaiCfgMap} c @param {string} id @returns {boolean} */
function xctFldLiveP(c, id) {
  const m = ((c.get("fld") ?? null).get(id) ?? null);
  return (al_bool((!(m === null))) && al_bool((!stringp(m))));
}

/** Stop tracking region id's slots (its loads fall back to the region-wide bits), flagging a store change. */
/** @param {XaiCfgMap} c @param {string} id @returns {XaiCfgMap} */
function xctFldKill(c, id) {
  if (al_truthy(xctFldLiveP(c, id))) {
    return mapPut(mapPut(c, "fld", mapPut((c.get("fld") ?? null), id, "x")), "sver", al_wrap((al_map_get_or(c, "sver", 0n) + 1n)));
  } else {
    return c;
  }
}

/**
 * Weakly join v into slot off of region id, flagging a store change. A stack pointer (whose frame offset is only
 * meaningful in the storing function) is not tracked: the region falls back to its region-wide bits.
 */
/** @param {XaiCfgMap} c @param {string} id @param {bigint} off @returns {XaiCfgMap} */
function xctFldPut(c, id, off, v) {
  if ((!(al_truthy(xctFldLiveP(c, id))))) {
    return c;
  } else if ((!(xctSo(v) === null))) {
    return xctFldKill(c, id);
  } else {
    const m = ((c.get("fld") ?? null).get(id) ?? null);
    const old = (m.get(off) ?? null);
    const nv = xctJoin(old, v);
    if (((!(old === null)) && al_truthy(xctSameP(old, nv)))) {
      return c;
    } else {
      return mapPut(mapPut(c, "fld", mapPut((c.get("fld") ?? null), id, mapPut(m, off, nv))), "sver", al_wrap((al_map_get_or(c, "sver", 0n) + 1n)));
    }
  }
}

/**
 * Heap store of v (taint s, range flag fx) through regions ids: an exact aligned word store updates the field slots
 * of every tracked region and joins the region-wide bits; any other store (or one through an unattributed pointer)
 * drops the slots of every region it may reach.
 */
/** @param {XaiCfgMap} c @param {XaiStrList} ids @param {bigint} w @returns {XaiCfgMap} */
function xctHeapStore(c, ids, objrel, w, v, s, fx) {
  if ((al_truthy(xctFldWordP(objrel, w)) &&
    (!(al_truthy(xavListAnyP(
      ((id) => {
        return al_equal(id, "unk");
      }),
      ids
    )))))) {
    return xavListFold(
      ((acc, id) => {
        return xctFldPut(acc, id, objrel, v);
      }),
      xctRgJoinLoop(c, ids, objrel, s, fx),
      ids
    );
  } else {
    return xctRgWriteLoop(c, ids, objrel, s, fx);
  }
}

/**
 * Exact value of an aligned word load at objrel through regions ids: the join of their slots when every region is
 * tracked and holds that slot, else nil (the caller uses the region-wide bits).
 */
/** @param {XaiCfgMap} c @param {XaiStrList} ids @param {bigint} w */
function xctFldLoad(c, ids, objrel, w) {
  if ((al_truthy(xctFldWordP(objrel, w)) &&
    al_truthy(xavListAllP(
      ((id) => {
        return (
          al_truthy(xctFldLiveP(c, id))
            ? al_bool(((c.get("fld") ?? null).get(id) ?? null).has(objrel))
            : null
        );
      }),
      ids
    )))) {
    return xavListFold(
      ((acc, id) => {
        return xctJoin(acc, (((c.get("fld") ?? null).get(id) ?? null).get(objrel) ?? null));
      }),
      null,
      ids
    );
  } else {
    return null;
  }
}

/**
 * True when a store of v to the exact thread-context byte offset off is a GC-scanned value slot write that carries
 * no secret type information: off is one of the four x86-64 multi-value roots gs:[232..264) or an aligned word of the
 * extra-argument area [512..8704), and v is statically a tagged fixnum word (low 3 bits known zero; the region set of
 * a raw address it may carry travels with it through the "gs" map).
 * The root scanner's type dispatch on such a word is public, as for a secret fixnum in a GC frame slot or an
 * xct-need-fixnum heap store; every other secret TC store stays a sink, and the slot keeps v's taint for reloads.
 */
/** @param {bigint} off @returns {boolean} */
function xctTcFixSlotP(off, v) {
  return (al_truthy(xctTcValSlotP(off)) ? xctFixnumP(v) : null);
}

/** True for the exact GC-scanned value-slot words of xct-tc-fix-slot-p (multi-value roots and extra arguments). */
/** @param {bigint} off @returns {boolean} */
function xctTcValSlotP(off) {
  return (
    al_bool(((off & 7n) === 0n)) &&
    (
      (al_bool((off >= 232n)) && al_bool((off < 264n))) ||
      (al_bool((off >= 512n)) && al_bool((off < 8704n)))
    )
  );
}

/**
 * True when the w bytes at thread-context offset off lie inside the 128 KiB block (docs/ACR.md): the memory around it
 * belongs to other mappings (another thread's block in the ACR pool), which no compiled code reaches through it.
 */
/** @param {bigint} off @param {bigint} w @returns {boolean} */
function xctTcInBlockP(off, w) {
  return (al_bool((off >= 0n)) && al_bool((al_wrap((off + w)) <= 131072n)));
}

/**
 * Initial content of thread-context word off, which the runtime owns: public (it predates the analyzed code, whose
 * secret TCB stores are sinks or set "unkst", which xca-tc-region-join adds), but possibly a pointer: a GC heap
 * address or a stale value in the plain-data words (xav-tc-clean-p, mv-roots and the extra-argument area included),
 * and in every other word also a frame or TCB address (the catch chain, the stack limits, the arena and FFI frames).
 * A pointer derived from it is unattributed, so it reads and writes nothing as another region's data, and outside
 * the plain-data words it may also reach the TCB (xca-tc-p).
 */
/** @param {bigint} off */
function xctTcInitAv(off) {
  return xctMk(null, 0n, 0n, null, null, (al_truthy(xavTcCleanP(off, 8n)) ? xctUnkRs() : mapPut(xctUnkRs(), "tcb", true)), null);
}

/**
 * Abstract load of thread-context word off from the "gs" map: (values c av). The map joins every analyzed store,
 * wherever it ran, and the word may still hold its initial content (xct-tc-init-av) where none reached it first, so
 * the result joins that content too. A value slot no analyzed code has written (and the entry function did not
 * receive) reads as a public tagged fixnum so a caller's later store does not join stale unknown bits into it while
 * the rounds converge, and records a violation: in the final round the map holds every store of the converged
 * analysis, so such a read is a genuinely unwritten slot (fail closed).
 */
/** @param {XaiCfgMap} c @param {bigint} off @param {string} where */
function xctTcLoad(c, off, where) {
  const v = ((c.get("gs") ?? null).get(off) ?? null);
  if ((!(v === null))) {
    return [c, xctJoin(v, xctTcInitAv(off))];
  } else if (al_truthy(xctTcValSlotP(off))) {
    return [xctViol(c, (where + ": read of thread-context value slot " + al_str(off) + " that no analyzed code writes (fail closed)")), xctMk(null, 7n, 0n, null, true, null, null)];
  } else {
    return [c, xctTcInitAv(off)];
  }
}

/**
 * Taint and region-set union of the "gs" slots in slots: (values c s rs). Each slot reads through xct-tc-load (an
 * unwritten value slot fails closed) and contributes its region set as its bytes carry it (xct-mem-rs).
 */
/** @param {XaiCfgMap} c @param {readonly unknown[]} slots @param {string} where */
function xctTcLoadSpanLoop(c, slots, where, s, rs) {
  if ((slots === null)) {
    return [c, s, rs];
  } else {
    const [c1, v] = xctTcLoad(c, head(slots), where);
    return xctTcLoadSpanLoop(c1, tail(slots), where, (al_truthy(s) ? s : al_bool((!(xctS(v) === null)))), xctRsUnion(rs, xctMemRs(v)));
  }
}

/**
 * Width- and alignment-aware TCB load over every 8-byte aligned slot overlapping [off, off + w): (values c av). It
 * joins the taint of every overlapped slot and strips exact bit-level facts (overlapping writes to adjacent aligned
 * slots cannot be laundered, and no flow-insensitive "gs" word is ever read verbatim), but keeps their region sets
 * (xct-span-rs): a 16-byte or unaligned reload of a public pointer to secret data still reaches it.
 */
/** @param {XaiCfgMap} c @param {bigint} off @param {bigint} w @param {string} where */
function xctTcLoadSpan(c, off, w, where) {
  const [c1, s, rs] = xctTcLoadSpanLoop(c, xcbSpan(off, w), where, null, null);
  return [c1, xctMk(s, 0n, 0n, null, al_bool((w <= 4n)), xctSpanRs(rs, off), null)];
}

/**
 * True for a rip-relative / literal-pool value cell of an immutable constant: a quoted literal (xq_*), an
 * interned symbol (xsym_*), a BigInt literal (xbig_*) or the runtime's frozen empty-string root (rt_val_empty_str).
 * The value it holds points into constant data, which no code writes (the Level B counterpart of a Level A h.const).
 */
/** @returns {boolean} */
function xctConstCellP(lbl) {
  return (
    stringp(lbl)
      ? al_or(
        xavStrStartsWithP(lbl, "xq_"),
        () => al_or(
          xavStrStartsWithP(lbl, "xsym_"),
          () => al_or(xavStrStartsWithP(lbl, "xbig_"), () => al_equal(lbl, "rt_val_empty_str"))
        )
      )
      : null
  );
}

/**
 * Abstract value loaded from the value cell lbl: the cell's own taint, and for an immutable constant cell a
 * pointer into the public "const" region, a tagged string of length 0 for the empty-string root (any other cell
 * may hold a pointer anywhere: unattributed).
 */
/** @param {XaiCfgMap} c */
function xctCellLoadAv(c, lbl) {
  const [s, fx] = xctRgReadLoop(c, [("g:" + al_str(lbl))], null, null, true);
  if (((s === null) && al_truthy(xctConstCellP(lbl)))) {
    if (al_equal(lbl, "rt_val_empty_str")) {
      return xctWithLn(xctPtrAv("cstr", "str"), mapPut(new Map(), 0n, true));
    } else {
      return xctPtrAv("const", "obj");
    }
  } else {
    return xctMk(s, 0n, 0n, null, fx, xctUnkRs(), null);
  }
}

/** True when the value or anything it may point to is secret (fail closed for unattributed pointers). */
/** @param {XaiCfgMap} c @returns {boolean} */
function xctReachSecretP(c, v) {
  if ((v === null)) {
    return null;
  } else if (al_truthy(xctS(v))) {
    return true;
  } else if ((xctRs(v) === null)) {
    return null;
  } else {
    return xavListAnyP(
      ((id) => {
        const r = xctRgGet(c, id);
        return (al_bool((!(al_at(r, 0n) === null))) || al_bool((!(al_at(r, 1n) === null))));
      }),
      mapKeys(xctRs(v))
    );
  }
}

/** Abstract tag value for a pointer to a region kind (string tag 2, i64-vec tag 5), unknown otherwise. */
/** @param {string} kind @returns {bigint} */
function xctKindTag(kind) {
  if (al_equal(kind, "str")) {
    return 2n;
  } else if ((al_equal(kind, "i64vec") || al_equal(kind, "sbuf"))) {
    return 5n;
  } else {
    return -1n;
  }
}

/** Public pointer to region id with the tag implied by kind. */
/** @param {string} id @param {string} kind */
function xctPtrAv(id, kind) {
  const tg = xctKindTag(kind);
  if ((tg < 0n)) {
    return xctWithPo(xctMk(null, 0n, 0n, null, null, mapPut(new Map(), id, true), null), (al_equal(kind, "obj") ? null : 0n));
  } else {
    return xctWithPo(xctMk(null, (tg ^ 7n), tg, null, null, mapPut(new Map(), id, true), null), tg);
  }
}

/**
 * The pinned heap pointer (x86-64 r12, AArch64 x27): a public pointer into the "hp" region, which holds every object
 * allocated inline by bumping it (its content taint is the join of all their stores; object positions are unknown).
 * Object position 0 marks it fresh: no live copy of its current value exists (see xct-hp-fresh-p).
 */
function xctHpAv() {
  return xctPtrAv("hp", "obj");
}

/** The pinned heap pointer at a function entry: fresh (no copy of its value is live yet). */
function xctHpEntryAv() {
  return xctWithPo(xctHpAv(), 0n);
}

/** Register the "hp" region as initially public (an unknown region would read as fully secret). */
/** @param {XaiCfgMap} c @returns {XaiCfgMap} */
function xctHpInit(c) {
  return xctRgPut(c, "hp", null, null, true, "obj");
}

/** True when v is exactly the public pinned heap pointer (region set {"hp"}). */
/** @returns {boolean} */
function xctHpRegP(v) {
  return (
    al_bool((!al_truthy(xctS(v)))) &&
    (
      al_bool((!(xctRs(v) === null))) &&
      (al_bool(xctRs(v).has("hp")) && al_bool((al_len(mapKeys(xctRs(v))) === 1n)))
    )
  );
}

/** True when v is the fresh pinned heap pointer: a copy of it starts a new object that no other pointer reaches. */
/** @returns {boolean} */
function xctHpFreshP(v) {
  return (al_truthy(xctHpRegP(v)) ? al_equal(xctPo(v), 0n) : null);
}

/**
 * Copy of the pinned heap pointer at instruction idx (the start of an inline bump allocation): (values c av), a public
 * pointer at object position 0 into the fresh field-tracked region "hp@<fn>@<idx>", whose stores also join into
 * "hp". The object is reached only through this copy until it is tagged, as compiled bump sequences guarantee; callers
 * take it only from a fresh heap pointer (xcb-hp-copy), so two copies of one value never become two objects.
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xctHpCopy(c, idx) {
  const site = ("hp@" + (c.get("fn") ?? null) + "@" + al_str(idx));
  return [xctFldInit(xctRgPut(c, site, null, null, true, "obj"), site, new Map()), xctWithPo(xctMk(null, 0n, 0n, null, null, mapPut(new Map(), site, true), null), 0n)];
}

/** Public tagged fixnum result with taint s (low 3 bits known zero). */
function xctFixnumAv(s) {
  return xctMk(s, 7n, 0n, null, null, null, null);
}

/**
 * Explicit M4b x86-64 JIT compatibility trap aliases (`rt_err_i64_r0..15` -> `rt_err_not_num`,
 * `src/xa_comp_mod_m4b.aln:671-678`), audited by exact name with zero prefix wildcards.
 */
// local
/** @param {string} name @returns {boolean} */
function xctRtErrRAliasP(name) {
  return (
    (al_len(name) >= 13n)
      ? (
        (al_len(name) <= 14n)
          ? (
            al_truthy(stringEqAt(name, 0n, "rt_err_i64_r"))
              ? (
                al_equal(name, "rt_err_i64_r0") ||
                (
                  al_equal(name, "rt_err_i64_r1") ||
                  (
                    al_equal(name, "rt_err_i64_r2") ||
                    (
                      al_equal(name, "rt_err_i64_r3") ||
                      (
                        al_equal(name, "rt_err_i64_r4") ||
                        (
                          al_equal(name, "rt_err_i64_r5") ||
                          (
                            al_equal(name, "rt_err_i64_r6") ||
                            (
                              al_equal(name, "rt_err_i64_r7") ||
                              (
                                al_equal(name, "rt_err_i64_r8") ||
                                (
                                  al_equal(name, "rt_err_i64_r9") ||
                                  (
                                    al_equal(name, "rt_err_i64_r10") ||
                                    (
                                      al_equal(name, "rt_err_i64_r11") ||
                                      (
                                        al_equal(name, "rt_err_i64_r12") ||
                                        (
                                          al_equal(name, "rt_err_i64_r13") ||
                                          (al_equal(name, "rt_err_i64_r14") || al_equal(name, "rt_err_i64_r15"))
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
          : null
      )
      : null
  );
}

/**
 * Explicit audited `rt_err_*` noreturn trap definitions across core/Wave-1 runtimes (`src/xa_air_rt_{core,w1_data,w1_num_big,w1_sys_gc}.aln`)
 * and M4b `rt_err_i64_r0..15` aliases; explicitly excludes returning helper `rt_err_i64_msg` and rejects unknown names.
 */
// local
/** @param {string} name @returns {boolean} */
function xctRtErrAbortP(name) {
  return (
    (al_len(name) >= 9n)
      ? (
        al_truthy(stringEqAt(name, 0n, "rt_err_"))
          ? (
            al_equal(name, "rt_err_pair")
              ? true
              : (
                al_equal(name, "rt_err_pair_val")
                  ? true
                  : (
                    al_equal(name, "rt_err_not_num")
                      ? true
                      : (
                        al_equal(name, "rt_err_not_num_val")
                          ? true
                          : (
                            al_equal(name, "rt_err_not_str")
                              ? true
                              : (
                                al_equal(name, "rt_err_not_str_val")
                                  ? true
                                  : (
                                    al_equal(name, "rt_err_not_vec")
                                      ? true
                                      : (
                                        al_equal(name, "rt_err_str_big")
                                          ? true
                                          : (
                                            al_equal(name, "rt_err_str_big_val")
                                              ? true
                                              : (
                                                al_equal(name, "rt_err_arity")
                                                  ? true
                                                  : (
                                                    al_equal(name, "rt_err_arity_clo")
                                                      ? true
                                                      : (
                                                        al_equal(name, "rt_err_notfn")
                                                          ? true
                                                          : (
                                                            al_equal(name, "rt_err_user")
                                                              ? true
                                                              : (
                                                                al_equal(name, "rt_err_type")
                                                                  ? true
                                                                  : (
                                                                    al_equal(name, "rt_err_type_val")
                                                                      ? true
                                                                      : (
                                                                        al_equal(name, "rt_err_i64raw_ovf")
                                                                          ? true
                                                                          : (
                                                                            al_equal(name, "rt_err_i64_val")
                                                                              ? true
                                                                              : (
                                                                                al_equal(name, "rt_err_catch_depth")
                                                                                  ? true
                                                                                  : (
                                                                                    al_equal(name, "rt_err_expects")
                                                                                      ? true
                                                                                      : (
                                                                                        al_equal(name, "rt_err_len_type")
                                                                                          ? true
                                                                                          : (
                                                                                            al_equal(name, "rt_err_not_map")
                                                                                              ? true
                                                                                              : (
                                                                                                al_equal(name, "rt_err_not_slice")
                                                                                                  ? true
                                                                                                  : (
                                                                                                    al_equal(name, "rt_err_depth")
                                                                                                      ? true
                                                                                                      : (
                                                                                                        al_equal(name, "rt_err_i32_rng")
                                                                                                          ? true
                                                                                                          : (
                                                                                                            al_equal(name, "rt_err_u8_rng")
                                                                                                              ? true
                                                                                                              : (
                                                                                                                al_equal(name, "rt_err_vsz")
                                                                                                                  ? true
                                                                                                                  : (
                                                                                                                    al_equal(name, "rt_err_not_f64")
                                                                                                                      ? true
                                                                                                                      : (
                                                                                                                        al_equal(name, "rt_err_not_i64v")
                                                                                                                          ? true
                                                                                                                          : (
                                                                                                                            al_equal(name, "rt_err_not_f64v")
                                                                                                                              ? true
                                                                                                                              : (
                                                                                                                                al_equal(name, "rt_err_not_f32v")
                                                                                                                                  ? true
                                                                                                                                  : (
                                                                                                                                    al_equal(name, "rt_err_not_i32v")
                                                                                                                                      ? true
                                                                                                                                      : (
                                                                                                                                        al_equal(name, "rt_err_not_u8v")
                                                                                                                                          ? true
                                                                                                                                          : (
                                                                                                                                            al_equal(name, "rt_err_f32add_len")
                                                                                                                                              ? true
                                                                                                                                              : (
                                                                                                                                                al_equal(name, "rt_err_i32add_len")
                                                                                                                                                  ? true
                                                                                                                                                  : (
                                                                                                                                                    al_equal(name, "rt_err_nul")
                                                                                                                                                      ? true
                                                                                                                                                      : (
                                                                                                                                                        al_equal(name, "rt_err_io")
                                                                                                                                                          ? true
                                                                                                                                                          : (
                                                                                                                                                            al_equal(name, "rt_err_f64_int")
                                                                                                                                                              ? true
                                                                                                                                                              : (al_equal(name, "rt_err_arena_depth") ? true : xctRtErrRAliasP(name))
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
                              )
                          )
                      )
                  )
              )
          )
          : null
      )
      : null
  );
}

/**
 * Explicit audited noreturn runtime abort traps and aliases across supported runtimes (zero prefix wildcards;
 * excludes returning helpers such as `rt_err_i64_msg` and fails closed on unknown or non-trap names).
 */
/** @param {string} name @returns {boolean} */
function xctRtAbortP(name) {
  return (
    (al_len(name) >= 9n)
      ? (
        al_truthy(stringEqAt(name, 0n, "rt_"))
          ? (
            al_equal(name, "rt_prim_oob")
              ? true
              : (
                al_equal(name, "rt_prim_oob_val")
                  ? true
                  : (
                    al_equal(name, "rt_div_zero")
                      ? true
                      : (
                        al_equal(name, "rt_b_error")
                          ? true
                          : (
                            al_equal(name, "rt_sb_stack_err")
                              ? true
                              : (
                                al_equal(name, "rt_sb_cap_err")
                                  ? true
                                  : (
                                    al_equal(name, "rt_sandbox_fuel_err")
                                      ? true
                                      : (
                                        al_equal(name, "rt_sandbox_stack_err")
                                          ? true
                                          : (
                                            al_equal(name, "rt_sandbox_mem_err")
                                              ? true
                                              : (
                                                al_equal(name, "rt_gc_oom")
                                                  ? true
                                                  : (
                                                    al_equal(name, "rt_fatal_str")
                                                      ? true
                                                      : (
                                                        al_equal(name, "rt_fatal_str_plain")
                                                          ? true
                                                          : (
                                                            al_equal(name, "rt_bad_ret")
                                                              ? true
                                                              : (al_equal(name, "rt_bytes_notstr") ? true : xctRtErrAbortP(name))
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
      : null
  );
}

/** Summary class of a runtime helper, or nil when it has no audited constant-time summary. */
/** @param {string} name */
function xctRtKind(name) {
  if ((al_equal(name, "rt_b_len") ||
    al_equal(name, "rt_b_length") ||
    al_equal(name, "rt_b_string_length") ||
    al_equal(name, "rt_b_vec_len") ||
    al_equal(name, "rt_b_i64_vec_len"))) {
    return "len";
  } else if ((al_equal(name, "rt_b_at") || al_equal(name, "rt_b_i64_vec_ref"))) {
    return "at";
  } else if ((al_equal(name, "rt_b_bytes_u32_at") ||
    al_equal(name, "rt_b_bytes_u16_at") ||
    al_equal(name, "rt_b_bytes_u56_at") ||
    al_equal(name, "rt_b_bytes_u16be_at") ||
    al_equal(name, "rt_b_bytes_u32be_at") ||
    al_equal(name, "rt_b_char_code_at"))) {
    return "bytes";
  } else if ((al_equal(name, "rt_b_put") ||
    al_equal(name, "rt_fbip_i64_vec_set") ||
    al_equal(name, "rt_b_i64_vec_set"))) {
    return "vset";
  } else if (al_equal(name, "rt_b_i64_vec_make")) {
    return "vmake";
  } else if (al_equal(name, "rt_b_i64_vec_from_list")) {
    return "vlist";
  } else if ((al_equal(name, "rt_b_i64_vec_ntt") || al_equal(name, "rt_fbip_i64_vec_ntt"))) {
    return "vntt";
  } else if ((al_equal(name, "rt_b_i64_vec_pqmul") || al_equal(name, "rt_fbip_i64_vec_pqmul"))) {
    return "vpqmul";
  } else if ((al_equal(name, "rt_b_i64_vec_ecc") || al_equal(name, "rt_fbip_i64_vec_ecc"))) {
    return "vecc";
  } else if ((al_equal(name, "rt_b_bytes_keccak_f1600") ||
    al_equal(name, "rt_b_bytes_keccak_absorb") ||
    al_equal(name, "rt_b_bytes_keccak_sponge") ||
    al_equal(name, "rt_b_bytes_sha512") ||
    al_equal(name, "rt_b_bytes_sha384") ||
    al_equal(name, "rt_b_bytes_sha1") ||
    al_equal(name, "rt_b_bytes_hmac_sha256_init") ||
    al_equal(name, "rt_b_sha256") ||
    al_equal(name, "rt_b_bytes_sha256_midstate") ||
    al_equal(name, "rt_b_bytes_keccak_f1600_4x") ||
    al_equal(name, "rt_b_bytes_keccak_xof4x"))) {
    return "keccak";
  } else if ((al_equal(name, "rt_b_hmac_sha256") ||
    al_equal(name, "rt_b_bytes_hmac_sha1") ||
    al_equal(name, "rt_b_bytes_hmac_sha256_mac"))) {
    return "hmac";
  } else if (al_equal(name, "rt_b_bytes_sha256_from_midstate")) {
    return "sha256-mid";
  } else if ((al_equal(name, "rt_b_bytes_blake2b") || al_equal(name, "rt_b_bytes_blake2b_param"))) {
    return "blake2b";
  } else if ((al_equal(name, "rt_b_bytes_aes128_ecb_block") ||
    al_equal(name, "rt_b_bytes_aes256_ecb_block") ||
    al_equal(name, "rt_b_bytes_aes128_ecb_decrypt_block") ||
    al_equal(name, "rt_b_bytes_aes256_ecb_decrypt_block"))) {
    return "aead-ecb";
  } else if (al_equal(name, "rt_b_bytes_aes128_cbc_mac")) {
    return "aead-cbcmac";
  } else if (al_equal(name, "rt_b_bytes_aes128_ctr32be")) {
    return "aead-ctr";
  } else if ((al_equal(name, "rt_b_bytes_aes128_gcm_seal") ||
    al_equal(name, "rt_b_bytes_aes256_gcm_seal") ||
    al_equal(name, "rt_b_bytes_aes128_gcm_seal_iv") ||
    al_equal(name, "rt_b_bytes_aes256_gcm_seal_iv") ||
    al_equal(name, "rt_b_bytes_chacha20_poly1305_seal") ||
    al_equal(name, "rt_b_bytes_aes256_gcm_siv_seal"))) {
    return "aead-seal";
  } else if ((al_equal(name, "rt_b_bytes_aes128_gcm_open") ||
    al_equal(name, "rt_b_bytes_aes256_gcm_open") ||
    al_equal(name, "rt_b_bytes_aes128_gcm_open_iv") ||
    al_equal(name, "rt_b_bytes_aes256_gcm_open_iv") ||
    al_equal(name, "rt_b_bytes_chacha20_poly1305_open") ||
    al_equal(name, "rt_b_bytes_aes256_gcm_siv_open"))) {
    return "aead-open";
  } else if ((al_equal(name, "rt_b_secret_slot_aead_seal_into") ||
    al_equal(name, "rt_fbip_secret_slot_aead_seal_into"))) {
    return "sslot-seal-into";
  } else if ((al_equal(name, "rt_b_secret_slot_aead_open_into") ||
    al_equal(name, "rt_fbip_secret_slot_aead_open_into"))) {
    return "sslot-open-into";
  } else if ((al_equal(name, "rt_b_secret_slot_quic_1rtt_seal_into") ||
    al_equal(name, "rt_fbip_secret_slot_quic_1rtt_seal_into"))) {
    return "sslot-quic-seal";
  } else if ((al_equal(name, "rt_b_secret_slot_quic_1rtt_open_into") ||
    al_equal(name, "rt_fbip_secret_slot_quic_1rtt_open_into"))) {
    return "sslot-quic-open";
  } else if (al_equal(name, "rt_b_secret_slot_tls13_seal")) {
    return "sslot-tls13-seal";
  } else if (al_equal(name, "rt_b_secret_slot_tls13_open")) {
    return "sslot-tls13-open";
  } else if ((al_equal(name, "rt_b_i32_vec_argon2_fill_block") ||
    al_equal(name, "rt_fbip_i32_vec_argon2_fill_block"))) {
    return "argon2-fill";
  } else if (al_equal(name, "rt_b_bytes_modexp_ct")) {
    return "modexp";
  } else if (al_equal(name, "rt_b_strbuf_new")) {
    return "sbnew";
  } else if (al_equal(name, "rt_alloc")) {
    return "alloc";
  } else if ((al_equal(name, "rt_fbip_strbuf_push_u56") ||
    al_equal(name, "rt_fbip_strbuf_push_u32") ||
    al_equal(name, "rt_fbip_strbuf_push_u16") ||
    al_equal(name, "rt_fbip_strbuf_push_byte"))) {
    return "sbpush";
  } else if ((al_equal(name, "rt_b_strbuf_push_str") || al_equal(name, "rt_fbip_strbuf_push_str"))) {
    return "sbpush-str";
  } else if ((al_equal(name, "rt_b_strbuf_push_slice") || al_equal(name, "rt_fbip_strbuf_push_slice"))) {
    return "sbpush-slice";
  } else if ((al_equal(name, "rt_b_strbuf_to_str") || al_equal(name, "rt_fbip_strbuf_to_str"))) {
    return "sbstr";
  } else if ((al_equal(name, "rt_str_append2") || al_equal(name, "rt_b_substring"))) {
    return "strcopy";
  } else if (al_equal(name, "rt_b_bytes_patch_u32")) {
    return "patch32";
  } else if ((al_equal(name, "rt_w1d_vec_writable") ||
    al_equal(name, "rt_w1d_strbuf_writable") ||
    al_equal(name, "rt_w1d_in_nursery") ||
    al_equal(name, "rt_w1d_hash_seed"))) {
    return "meta0";
  } else if (al_equal(name, "rt_b_fxmulhi")) {
    return "mulhi";
  } else if (al_equal(name, "rt_val_to_raw_i64")) {
    return "unbox";
  } else if (al_equal(name, "rt_i64_to_val")) {
    return "box";
  } else if (al_equal(name, "rt_aead_hw_probe")) {
    return "hw-probe";
  } else if ((al_equal(name, "rt_aead_aes128_gcm_hw") || al_equal(name, "rt_aead_aes256_gcm_hw"))) {
    return "zc-gcm-hw";
  } else if ((al_equal(name, "rt_aead_chacha20_avx2") || al_equal(name, "rt_aead_chacha20_avx512"))) {
    return "zc-cc-hw";
  } else if (al_equal(name, "rt_sha256_blocks_shani")) {
    return "zc-shani";
  } else if ((al_equal(name, "rt_ffi_zc_sha256") || al_equal(name, "rt_ffi_zc_hmac_sha256"))) {
    return "zc-ffi-hash";
  } else if ((al_equal(name, "rt_ffi_zc_aes128_gcm_seal") ||
    al_equal(name, "rt_ffi_zc_aes128_gcm_open") ||
    al_equal(name, "rt_ffi_zc_aes256_gcm_seal") ||
    al_equal(name, "rt_ffi_zc_aes256_gcm_open") ||
    al_equal(name, "rt_ffi_zc_chacha20_poly1305_seal") ||
    al_equal(name, "rt_ffi_zc_chacha20_poly1305_open"))) {
    return "zc-ffi-aead";
  } else if (al_truthy(xctRtAbortP(name))) {
    return "abort";
  } else {
    return null;
  }
}

/** Argument n of a helper call (public when absent). */
/** @param {readonly unknown[]} args @param {bigint} n */
function xctArg(args, n) {
  const v = nth(n, args);
  if ((v === null)) {
    return xctPub();
  } else {
    return v;
  }
}

/** Require a public argument for a helper, recording a violation otherwise. */
/** @param {XaiCfgMap} c @param {string} what @param {string} where @returns {XaiCfgMap} */
function xctNeedPub(c, v, what, where) {
  if (al_truthy(xctS(v))) {
    return xctViol(c, (where + ": secret " + what));
  } else {
    return c;
  }
}

/** Require that a value stored by a helper has a public type tag (a secret non-fixnum would be boxed or dispatched). */
/** @param {XaiCfgMap} c @param {string} name @param {string} where @returns {XaiCfgMap} */
function xctNeedFixnum(c, v, name, where) {
  if ((al_truthy(xctS(v)) && (!al_truthy(xctFixnumP(v))))) {
    return xctViol(c, (where + ": secret value of unproven type passed to " + name + " (secret-dependent dispatch or boxing)"));
  } else {
    return c;
  }
}

/** True when every region v may point into has a proven O(1) raw-buffer layout (str, i64vec or sbuf). */
/** @param {XaiCfgMap} c @returns {boolean} */
function xctBaseMetaP(c, v) {
  return (
    (!(xctRs(v) === null))
      ? xavListAllP(
        ((id) => {
          return xctMetaKindP(al_at(xctRgGet(c, id), 3n));
        }),
        mapKeys(xctRs(v))
      )
      : null
  );
}

/** True when every region v may point into is proven to be an i64-vec. */
/** @param {XaiCfgMap} c @returns {boolean} */
function xctBaseI64vecP(c, v) {
  return (
    (!(xctRs(v) === null))
      ? xavListAllP(
        ((id) => {
          return al_equal(al_at(xctRgGet(c, id), 3n), "i64vec");
        }),
        mapKeys(xctRs(v))
      )
      : null
  );
}

/**
 * Apply the CT summary of a reading helper class (len, at, bytes) to args. The O(1) len/at summaries apply only
 * when every base region is proven str, i64vec or sbuf; otherwise polymorphic helpers may walk a list or dispatch
 * on object headers, so any reachable secret fails closed. Runtime readers branch on header/length words (and
 * compute negative-index addresses from length), so bytes/at require public header and length metadata, and len
 * helpers that dispatch on the header word require a public header word.
 */
/** @param {XaiCfgMap} c @param {string} kind @param {string} name @param {readonly unknown[]} args @param {string} where */
function xctRtRead(c, kind, name, args, where) {
  const v = xctArg(args, 0n);
  const i = xctArg(args, 1n);
  const c1 = xctNeedPub(c, v, ("object pointer passed to " + name), where);
  const c2 = (al_equal(kind, "len") ? c1 : xctNeedPub(c1, i, ("index passed to " + name), where));
  const ids = xctBaseIds(v);
  if (((al_equal(kind, "len") || al_equal(kind, "at")) && (!(al_truthy(xctBaseMetaP(c2, v)))))) {
    if (al_truthy(xctReachSecretP(c2, v))) {
      return [xctViol(c2, (where + ": " + name + " on unproven container kind reaching secret data (may walk a list or dispatch on secret header, fail closed)")), xctTop()];
    } else {
      return [c2, (
        al_equal(kind, "len")
          ? xctWithNn(xctMk(null, 7n, 0n, null, null, null, null))
          : xctMk(null, 0n, 0n, null, null, xctUnkRs(), null)
      )];
    }
  } else {
    const [s, fx] = (al_equal(kind, "len") ? xctRgReadMeta(c2, ids) : xctRgReadLoop(c2, ids, null, null, true));
    if (al_equal(kind, "len")) {
      const hdrDisp = (
        al_bool((!(al_equal(name, "rt_b_string_length")))) &&
        al_bool((!((al_equal(name, "rt_b_len") || al_equal(name, "rt_b_length")) && (xctLow3(v) === 2n))))
      );
      const [hs, _hf] = (al_truthy(hdrDisp) ? xctRgReadHdr(c2, ids) : [null, true]);
      const c3 = (
        al_truthy(hs)
          ? xctViol(c2, (where + ": secret container header passed to " + name + " (header-dependent dispatch)"))
          : c2
      );
      return [c3, xctWithNn(xctMk(s, 7n, 0n, null, null, null, null))];
    } else if (al_equal(kind, "bytes")) {
      const c3 = (
        al_truthy(xctRgMetaSecP(c2, ids, null))
          ? xctViol(c2, (where + ": secret container length or metadata passed to " + name + " (length-dependent bounds check or negative-index address)"))
          : c2
      );
      return [c3, xctFixnumAv(s)];
    } else {
      const c3 = (
        al_truthy(xctRgMetaSecP(c2, ids, null))
          ? xctViol(c2, (where + ": secret container length or metadata passed to " + name + " (header dispatch, length-dependent bounds check or negative-index address)"))
          : c2
      );
      if ((al_truthy(s) && (!al_truthy(fx)))) {
        return [xctViol(c3, (where + ": " + name + " on secret content of unproven fixnum range (secret-dependent boxing)")), xctTop()];
      } else {
        return [c3, (al_truthy(fx) ? xctFixnumAv(s) : xctMk(s, 0n, 0n, null, null, xctUnkRs(), null))];
      }
    }
  }
}

/**
 * Only the fixnum fast path of `rt_val_to_raw_i64` is modeled (an arithmetic shift by 3 keeping taint and provenance);
 * an unproven tag may take the BigInt path, which reads through the pointer and is not modeled: fail closed.
 */
/** @param {XaiCfgMap} c @param {string} name @param {string} where */
function xctRtUnbox(c, v, name, where) {
  return [(
    al_truthy(xctFixnumP(v))
      ? c
      : xctViol(c, (where + ": value of unproven type passed to " + name + " (BigInt path not modeled, fail closed)"))
  ), xctShrK(v, 3n, true), true];
}

/**
 * Only the non-allocating path of `rt_i64_to_val` is modeled (a shift by 3 keeping taint and provenance); a raw value
 * outside proven signed 61-bit range may allocate a BigInt and run the GC, which is not modeled: fail closed.
 */
/** @param {XaiCfgMap} c @param {string} name @param {string} where */
function xctRtBox(c, r, name, where) {
  return [(
    al_truthy(xctFx(r))
      ? c
      : xctViol(c, (where + ": raw value of unproven fixnum range passed to " + name + " (allocating path not modeled, fail closed)"))
  ), xctShlK(r, 3n), true];
}

/** Apply the CT summary of a writing or allocating helper class to args; site names a fresh region. */
/** @param {XaiCfgMap} c @param {string} kind @param {string} name @param {readonly unknown[]} args @param {string} site @param {string} where */
function xctRtWrite(c, kind, name, args, site, where) {
  const a0 = xctArg(args, 0n);
  const a1 = xctArg(args, 1n);
  const a2 = xctArg(args, 2n);
  if (al_equal(kind, "vset")) {
    const c1 = xctNeedPub(xctNeedPub(c, a0, ("object pointer passed to " + name), where), a1, ("index passed to " + name), where);
    const ids = xctBaseIds(a0);
    if ((al_equal(name, "rt_b_put") && (!(al_truthy(xctBaseI64vecP(c1, a0)))))) {
      const c2 = (al_truthy(xctStoreTaint(c1, a2)) ? xctViol(c1, (where + ": secret value passed to polymorphic rt_b_put on unproven container kind (may range-trap or dispatch on secret, fail closed)")) : (al_truthy(xctReachSecretP(c1, a0)) ? xctViol(c1, (where + ": polymorphic rt_b_put on unproven container reaching secret data (fail closed)")) : c1));
      return [xctRgWriteLoop(c2, ids, null, xctStoreTaint(c2, a2), null), a0];
    } else {
      const c2 = xctNeedFixnum(c1, a2, name, where);
      const c3 = (
        al_truthy(xctRgMetaSecP(c2, ids, null))
          ? xctViol(c2, (where + ": secret vector length or metadata passed to " + name))
          : c2
      );
      return [xctRgWriteLoop(c3, ids, 16n, xctStoreTaint(c3, a2), xctFixnumP(a2)), a0];
    }
  } else if (al_equal(kind, "vntt")) {
    return xctRtNtt(c, name, args, site, where);
  } else if (al_equal(kind, "vpqmul")) {
    return xctRtPqmul(c, name, args, site, where);
  } else if (al_equal(kind, "vecc")) {
    return xctRtEcc(c, name, args, site, where);
  } else if (al_equal(kind, "keccak")) {
    return xctRtKeccak(c, name, args, site, where);
  } else if (al_equal(kind, "hmac")) {
    return xctRtHmac(c, name, args, site, where);
  } else if (al_equal(kind, "sha256-mid")) {
    return xctRtSha256Mid(c, name, args, site, where);
  } else if (al_equal(kind, "blake2b")) {
    return xctRtBlake2b(c, name, args, site, where);
  } else if ((al_equal(kind, "aead-ecb") ||
    al_equal(kind, "aead-cbcmac") ||
    al_equal(kind, "aead-ctr") ||
    al_equal(kind, "aead-seal") ||
    al_equal(kind, "aead-open"))) {
    return xctRtAead(c, kind, name, args, site, where);
  } else if ((al_equal(kind, "sslot-seal-into") || al_equal(kind, "sslot-open-into"))) {
    return xctRtSslotAeadInto(c, al_equal(kind, "sslot-open-into"), name, args, site, where);
  } else if ((al_equal(kind, "sslot-quic-seal") || al_equal(kind, "sslot-quic-open"))) {
    return xctRtSslotQuic(c, al_equal(kind, "sslot-quic-open"), name, args, site, where);
  } else if ((al_equal(kind, "sslot-tls13-seal") || al_equal(kind, "sslot-tls13-open"))) {
    return xctRtSslotTls13(c, al_equal(kind, "sslot-tls13-open"), name, args, site, where);
  } else if (al_equal(kind, "argon2-fill")) {
    return xctRtArgon2Fill(c, name, args, site, where);
  } else if (al_equal(kind, "modexp")) {
    return xctRtModexp(c, name, args, site, where);
  } else if (al_equal(kind, "strcopy")) {
    return xctRtStrcopy(c, name, args, site, where);
  } else if (al_equal(kind, "patch32")) {
    const c1 = xctNeedPub(xctNeedPub(c, a0, ("string pointer passed to " + name), where), a1, ("offset passed to " + name), where);
    const c2 = xctNeedFixnum(c1, a2, name, where);
    const ids = xctBaseIds(a0);
    const [ms, mfx] = xctRgReadMeta(c2, ids);
    const [cs, cfx] = xctRgReadLoop(c2, ids, 16n, null, true);
    return [xctRgPut((al_truthy(ms) ? xctViol(c2, (where + ": secret string length passed to " + name)) : c2), site, null, (al_truthy(cs) ? cs : xctS(a2)), null, "str"), xctWithLn(xctPtrAv(site, "str"), xctLn(a0))];
  } else if (al_equal(kind, "vmake")) {
    const c1 = xctNeedFixnum(xctNeedPub(c, a0, ("allocation length passed to " + name), where), a1, name, where);
    return [xctRgPut(c1, site, null, xctS(a1), xctFixnumP(a1), "i64vec"), xctPtrAv(site, "i64vec")];
  } else if (al_equal(kind, "sbnew")) {
    return [xctRgPut(xctNeedPub(c, a0, ("capacity passed to " + name), where), site, null, null, null, "sbuf"), xctPtrAv(site, "sbuf")];
  } else if (al_equal(kind, "vlist")) {
    const c0 = xctNeedPub(c, a0, ("list pointer passed to " + name), where);
    const c1 = (
      al_truthy(xctReachSecretP(c0, a0))
        ? xctViol(c0, (where + ": secret list content passed to " + name + " (secret-dependent spine walk, allocation length and element tag dispatch)"))
        : c0
    );
    return [xctRgPut(c1, site, null, null, null, "i64vec"), xctPtrAv(site, "i64vec")];
  } else if (al_equal(kind, "alloc")) {
    return [xctFldInit(xctRgPut(xctNeedPub(c, a0, ("allocation length passed to " + name), where), site, null, null, null, "obj"), site, new Map()), xctWithPo(xctPtrAv(site, "obj"), 0n)];
  } else if (al_equal(kind, "sbpush")) {
    const c1 = xctNeedFixnum(xctNeedPub(c, a0, ("buffer pointer passed to " + name), where), a1, name, where);
    const ids = xctBaseIds(a0);
    const c2 = (
      al_truthy(xctRgMetaSecP(c1, ids, true))
        ? xctViol(c1, (where + ": secret buffer metadata or length passed to " + name))
        : c1
    );
    return [xctRgWriteLoop(c2, ids, 24n, xctS(a1), null), a0];
  } else if ((al_equal(kind, "sbpush-str") || al_equal(kind, "sbpush-slice"))) {
    return xctRtSbpushSpan(c, al_equal(kind, "sbpush-slice"), name, args, site, where);
  } else {
    return xctRtSbstr(c, name, a0, site, where);
  }
}

/**
 * CT summary of `strbuf-push-str!` / `strbuf-push-slice!` (`rt_b_` copy, `rt_fbip_` in place): builder pointer,
 * source string pointer, builder metadata (header/len/cap), source string metadata (header/len), and slice bounds
 * must all be public (they govern capacity checks, range checks and copy widths); byte content copies are
 * data-independent (zero rt_d_byte_strs lookup), so source content taint joins into the builder / fresh result.
 */
/** @param {XaiCfgMap} c @param {boolean} sliceP @param {string} name @param {readonly unknown[]} args @param {string} site @param {string} where */
function xctRtSbpushSpan(c, sliceP, name, args, site, where) {
  const a0 = xctArg(args, 0n);
  const a1 = xctArg(args, 1n);
  const c1 = xctNeedPub(xctNeedPub(c, a0, ("buffer pointer passed to " + name), where), a1, ("string pointer passed to " + name), where);
  const c2 = (
    al_truthy(sliceP)
      ? xctNeedPub(xctNeedPub(c1, xctArg(args, 2n), ("start passed to " + name), where), xctArg(args, 3n), ("end passed to " + name), where)
      : c1
  );
  const ids = xctBaseIds(a0);
  const sids = xctBaseIds(a1);
  const fb = xavStrStartsWithP(name, "rt_fbip_");
  const [bc, _bfx] = xctRgReadLoop(c2, ids, 24n, null, true);
  const [sc, _sfx] = xctRgReadLoop(c2, sids, 16n, null, true);
  const c3 = (
    al_truthy(xctRgMetaSecP(c2, ids, true))
      ? xctViol(c2, (where + ": secret buffer metadata or length passed to " + name))
      : c2
  );
  const c4 = (
    al_truthy(xctRgMetaSecP(c3, sids, null))
      ? xctViol(c3, (where + ": secret string length or metadata passed to " + name))
      : c3
  );
  const taint = (al_truthy(bc) ? bc : sc);
  const c5 = (al_truthy(fb) ? xctRgWriteLoop(c4, ids, 24n, sc, null) : c4);
  const c6 = xctRgPut(c5, site, null, taint, null, "sbuf");
  const sv = xctPtrAv(site, "sbuf");
  return [c6, (al_truthy(fb) ? xctWithRs(sv, xctRsUnion(xctRs(sv), xctMemRs(a0)), null) : sv)];
}

/**
 * CT summary of `strbuf-to-str`: the builder pointer and its length must be public (the length fixes the copy), and
 * the result string takes the builder's taints. The copying `rt_b_strbuf_to_str` returns a fresh string; the
 * consuming `rt_fbip_strbuf_to_str` retags the builder's block in place (its header, length and capacity words and the
 * last content word, src/xa_air_rt_w1_data_str.aln) and returns a pointer into it, so it writes the builder's regions
 * (dropping their field slots) and its result also points into them. Level B then retires every pointer to the
 * consumed block (xcb-rt-consume), whose tail the allocator may hand out again.
 */
/** @param {XaiCfgMap} c @param {string} name @param {string} site @param {string} where */
function xctRtSbstr(c, name, a0, site, where) {
  const c1 = xctNeedPub(c, a0, ("buffer pointer passed to " + name), where);
  const ids = xctBaseIds(a0);
  const fb = al_equal(name, "rt_fbip_strbuf_to_str");
  const [cs, cfx] = xctRgReadLoop(c1, ids, 24n, null, true);
  const ms = xctRgMetaSecP(c1, ids, true);
  const c2 = (
    al_truthy(ms)
      ? xctViol(c1, (where + ": secret buffer length passed to " + name + " (length-dependent copy)"))
      : c1
  );
  const c3 = (al_truthy(fb) ? xctRgWriteLoop(xctRgWriteLoop(c2, ids, 8n, ms, true), ids, 24n, cs, null) : c2);
  const sv = xctPtrAv(site, "str");
  return [xctRgPut(c3, site, ms, cs, null, "str"), (al_truthy(fb) ? xctWithRs(sv, xctRsUnion(xctRs(sv), xctMemRs(a0)), null) : sv)];
}

/**
 * CT summary of two-string `cat` (rt_str_append2) and `sub` (rt_b_substring): the string pointers, their lengths and
 * the substring bounds must be public (they fix every branch, copy length and allocation); the bytes are copied with
 * data-independent control flow into a fresh string, or the result shares an operand (an empty side, a full range)
 * or the constant empty string, so it may point into any of those regions. A 1-byte substring is interned through a
 * lookup in rt_d_byte_strs indexed by its byte, so a secret source fails unless every possible length rules it out.
 */
/** @param {XaiCfgMap} c @param {string} name @param {readonly unknown[]} args @param {string} site @param {string} where */
function xctRtStrcopy(c, name, args, site, where) {
  const catP = al_equal(name, "rt_str_append2");
  const srcs = (al_truthy(catP) ? [xctArg(args, 0n), xctArg(args, 1n)] : [xctArg(args, 0n)]);
  const c1 = xavListFold(
    ((acc, v) => {
      return xctNeedPub(acc, v, ("string pointer passed to " + name), where);
    }),
    c,
    srcs
  );
  const c2 = (
    al_truthy(catP)
      ? c1
      : xctNeedPub(xctNeedPub(c1, xctArg(args, 1n), ("start passed to " + name), where), xctArg(args, 2n), ("end passed to " + name), where)
  );
  const ids = xavListFold(
    ((acc, v) => {
      return append(xctBaseIds(v), acc);
    }),
    null,
    srcs
  );
  const ln = (
    al_truthy(catP)
      ? xctLnSums(xctLn(xctArg(args, 0n)), xctLn(xctArg(args, 1n)))
      : xctSubLens(xctLn(xctArg(args, 0n)), xctArg(args, 1n), xctArg(args, 2n))
  );
  const [cs, cfx] = xctRgReadLoop(c2, ids, 16n, null, true);
  const ms = xctRgMetaSecP(c2, ids, null);
  const rs = xavListFold(
    ((acc, v) => {
      return xctRsUnion(acc, xctMemRs(v));
    }),
    mapPut(mapPut(new Map(), site, true), "cstr", true),
    srcs
  );
  const c3 = (al_truthy(ms) ? xctViol(c2, (where + ": secret string length passed to " + name)) : c2);
  const c4 = (
    (al_truthy(cs) && (!al_truthy(catP)) && ((ln === null) || (al_len(ln) === 0n) || ln.has(1n)))
      ? xctViol(c3, (where + ": secret string passed to " + name + " with a possible 1-byte result" + " (interned by a secret-indexed rt_d_byte_strs lookup)"))
      : c3
  );
  return [xctRgPut(c4, site, null, cs, null, "str"), xctWithLn(xctWithRs(xctPtrAv(site, "str"), rs, null), ln)];
}

/** Length set of a two-string concatenation: every pairwise sum, or nil when either side is unknown. */
function xctLnSums(a, b) {
  if (((a === null) || (b === null))) {
    return null;
  } else {
    return xavListFold(
      ((acc, x) => {
        return xctLnJoin(acc, xavListFold(
          ((m, y) => {
            return mapPut(m, al_wrap((x + y)), true);
          }),
          new Map(),
          mapKeys(b)
        ));
      }),
      new Map(),
      mapKeys(a)
    );
  }
}

/**
 * Length set of (sub s start end) for the length set ln of s and known non-negative fixnum bounds: the runtime clamps
 * both bounds to the length, so each result is max(0, min(end, n) - min(start, n)); nil when anything is unknown.
 */
function xctSubLens(ln, a1, a2) {
  if (((ln === null) ||
    (!al_truthy(xctKnownP(a1))) ||
    (!al_truthy(xctKnownP(a2))) ||
    (!((xctKo(a1) & 7n) === 0n)) ||
    (!((xctKo(a2) & 7n) === 0n)))) {
    return null;
  } else {
    const s = (xctKo(a1) >> 3n);
    const e = (xctKo(a2) >> 3n);
    return xavListFold(
      ((m, n) => {
        const d = al_wrap((((e < n) ? e : n) - ((s < n) ? s : n)));
        return mapPut(m, ((d > 0n) ? d : 0n), true);
      }),
      new Map(),
      mapKeys(ln)
    );
  }
}

/**
 * CT summary of `i64-vec-ntt` (`rt_b_` copy, `rt_fbip_` in place): the vector pointer, mode, offset and count must be
 * public (the runtime's loop bounds, indices and twiddles depend on nothing else); every output lane depends on every
 * input lane, so the content taint joins into the whole result. Lanes outside the transformed window keep their
 * raw input bits, so the result is in fixnum range only when the input was; a secret vector length also fails.
 */
/** @param {XaiCfgMap} c @param {string} name @param {readonly unknown[]} args @param {string} site @param {string} where */
function xctRtNtt(c, name, args, site, where) {
  const a0 = xctArg(args, 0n);
  const c1 = xctNeedPub(xctNeedPub(c, a0, ("object pointer passed to " + name), where), xctArg(args, 1n), ("mode passed to " + name), where);
  const c2 = xctNeedPub(xctNeedPub(c1, xctArg(args, 2n), ("offset passed to " + name), where), xctArg(args, 3n), ("polynomial count passed to " + name), where);
  const [s, fx] = xctRgReadLoop(c2, xctBaseIds(a0), 16n, null, true);
  const ms = xctRgMetaSecP(c2, xctBaseIds(a0), null);
  const c3 = (
    al_truthy(ms)
      ? xctViol(c2, (where + ": secret vector length or metadata passed to " + name))
      : c2
  );
  if (al_equal(name, "rt_fbip_i64_vec_ntt")) {
    return [xctRgWriteLoop(c3, xctBaseIds(a0), 16n, s, fx), a0];
  } else {
    return [xctRgPut(c3, site, null, s, fx, "i64vec"), xctPtrAv(site, "i64vec")];
  }
}

/**
 * CT summary of `i64-vec-pqmul` (`rt_b_` copy, `rt_fbip_` in place): the three vector pointers and the spec (mode,
 * term count and polynomial indices) must be public, as must the three vector lengths; the product reads every lane of
 * the addressed operand polynomials with data-independent control flow, so the content taint of the destination and
 * both operands joins into the result, whose untouched lanes keep the destination's fixnum-range status.
 */
/** @param {XaiCfgMap} c @param {string} name @param {readonly unknown[]} args @param {string} site @param {string} where */
function xctRtPqmul(c, name, args, site, where) {
  const a0 = xctArg(args, 0n);
  const a1 = xctArg(args, 1n);
  const a2 = xctArg(args, 2n);
  const c1 = xctNeedPub(xctNeedPub(c, a0, ("object pointer passed to " + name), where), a1, ("operand pointer passed to " + name), where);
  const c2 = xctNeedPub(xctNeedPub(c1, a2, ("operand pointer passed to " + name), where), xctArg(args, 3n), ("spec passed to " + name), where);
  const [s, fx] = xctRgReadLoop(c2, xctBaseIds(a0), 16n, null, true);
  const [so, ofx] = xctRgReadLoop(c2, append(xctBaseIds(a1), xctBaseIds(a2)), 16n, null, true);
  const ms = xctRgMetaSecP(c2, append(xctBaseIds(a0), append(xctBaseIds(a1), xctBaseIds(a2))), null);
  const c3 = (
    al_truthy(ms)
      ? xctViol(c2, (where + ": secret vector length or metadata passed to " + name))
      : c2
  );
  const taint = (al_truthy(s) ? s : so);
  if (al_equal(name, "rt_fbip_i64_vec_pqmul")) {
    return [xctRgWriteLoop(c3, xctBaseIds(a0), 16n, taint, fx), a0];
  } else {
    return [xctRgPut(c3, site, null, taint, fx, "i64vec"), xctPtrAv(site, "i64vec")];
  }
}

/**
 * CT summary of `i64-vec-ecc` (`rt_b_` copy, `rt_fbip_` in place): the state pointer and length, the program
 * string (pointer, length and content: it fixes every lane and code address) and lo / hi must be public; the field
 * VM touches lanes at program-fixed addresses only, so the state content taint carries over. Lanes are provably in
 * fixnum range afterwards only when hi carries the statically known sanitize bit (4096 -> tagged bit 32768), which
 * makes the runtime mask every lane to 52 bits ([0, 2^52)) before returning.
 */
/** @param {XaiCfgMap} c @param {string} name @param {readonly unknown[]} args @param {string} site @param {string} where */
function xctRtEcc(c, name, args, site, where) {
  const a0 = xctArg(args, 0n);
  const a1 = xctArg(args, 1n);
  const a3 = xctArg(args, 3n);
  const san = (al_truthy(xctKnownP(a3)) ? al_bool((!((xctKo(a3) & 32768n) === 0n))) : null);
  const c1 = xctNeedPub(xctNeedPub(c, a0, ("object pointer passed to " + name), where), a1, ("program pointer passed to " + name), where);
  const c2 = xctNeedPub(xctNeedPub(c1, xctArg(args, 2n), ("range passed to " + name), where), a3, ("range passed to " + name), where);
  const [ms, mfx] = xctRgReadLoop(c2, append(xctBaseIds(a0), xctBaseIds(a1)), 8n, null, true);
  const [ps, pfx] = xctRgReadLoop(c2, xctBaseIds(a1), 16n, null, true);
  const [s, fx] = xctRgReadLoop(c2, xctBaseIds(a0), 16n, null, true);
  const c3 = (
    al_truthy(ms)
      ? xctViol(c2, (where + ": secret vector or program length passed to " + name))
      : c2
  );
  const c4 = (al_truthy(ps) ? xctViol(c3, (where + ": secret program passed to " + name)) : c3);
  if (((san === null) && al_equal(name, "rt_fbip_i64_vec_ecc"))) {
    return [xctRgWriteLoop(c4, xctBaseIds(a0), 16n, s, null), a0];
  } else {
    return [xctRgPut(c4, site, null, s, san, "i64vec"), xctPtrAv(site, "i64vec")];
  }
}

/**
 * CT summary of the Keccak builtins (`bytes-keccak-f1600`, `-absorb`, `-sponge`, the 4-way `bytes-keccak-f1600-4x`
 * and `bytes-keccak-xof4x`) and the SHA-2 builtins
 * (`bytes-sha512`, `bytes-sha384`, `sha256`): the string pointer, its length, rate, domain byte and output length must be public
 * (they fix every loop bound, block count and allocation); the compression reads every message byte with data-
 * independent control flow, so the message content taint joins into the content of the fresh result.
 */
/** @param {XaiCfgMap} c @param {string} name @param {readonly unknown[]} args @param {string} site @param {string} where */
function xctRtKeccak(c, name, args, site, where) {
  const a0 = xctArg(args, 0n);
  const na = ((al_equal(name, "rt_b_bytes_keccak_f1600") ||
    al_equal(name, "rt_b_bytes_sha512") ||
    al_equal(name, "rt_b_sha256") ||
    al_equal(name, "rt_b_bytes_sha384") ||
    al_equal(name, "rt_b_bytes_sha1") ||
    al_equal(name, "rt_b_bytes_hmac_sha256_init") ||
    al_equal(name, "rt_b_bytes_sha256_midstate") ||
    al_equal(name, "rt_b_bytes_keccak_f1600_4x")) ? 1n : (al_equal(name, "rt_b_bytes_keccak_absorb") ? 3n : 4n));
  const c1 = xctNeedPub(c, a0, ("string pointer passed to " + name), where);
  const c2 = (
    (na < 3n)
      ? c1
      : xctNeedPub(xctNeedPub(c1, xctArg(args, 1n), ("rate passed to " + name), where), xctArg(args, 2n), ("domain byte passed to " + name), where)
  );
  const c3 = ((na < 4n) ? c2 : xctNeedPub(c2, xctArg(args, 3n), ("output length passed to " + name), where));
  const [ms, mfx] = xctRgReadMeta(c3, xctBaseIds(a0));
  const [cs, cfx] = xctRgReadLoop(c3, xctBaseIds(a0), 16n, null, true);
  return [xctRgPut((al_truthy(ms) ? xctViol(c3, (where + ": secret message length passed to " + name)) : c3), site, null, cs, null, "str"), xctWithLn(xctPtrAv(site, "str"), xctHashLn(name, xctArg(args, 3n)))];
}

/**
 * CT summary of `hmac-sha256`, `bytes-hmac-sha1` and `bytes-hmac-sha256-mac`: both string pointers and lengths must
 * be public (they select the key/state path and fix the block count and padding); the hash compression is
 * data-independent, so key/midstate and message content join into the fixed-size digest (32 or 20 bytes).
 */
/** @param {XaiCfgMap} c @param {string} name @param {readonly unknown[]} args @param {string} site @param {string} where */
function xctRtHmac(c, name, args, site, where) {
  const k = xctBaseIds(xctArg(args, 0n));
  const m = xctBaseIds(xctArg(args, 1n));
  const c1 = xctNeedPub(xctNeedPub(c, xctArg(args, 0n), ("key pointer passed to " + name), where), xctArg(args, 1n), ("message pointer passed to " + name), where);
  const [ks, kfx] = xctRgReadMeta(c1, k);
  const [ms, mfx] = xctRgReadMeta(c1, m);
  const [kc, kcfx] = xctRgReadLoop(c1, k, 16n, null, true);
  const [mc, mcfx] = xctRgReadLoop(c1, m, 16n, null, true);
  const c2 = (al_truthy(ks) ? xctViol(c1, (where + ": secret key length passed to " + name)) : c1);
  const c3 = (al_truthy(ms) ? xctViol(c2, (where + ": secret message length passed to " + name)) : c2);
  const dlen = (al_equal(name, "rt_b_bytes_hmac_sha1") ? 20n : 32n);
  return [xctRgPut(c3, site, null, (al_truthy(kc) ? kc : mc), null, "str"), xctWithLn(xctPtrAv(site, "str"), mapPut(new Map(), dlen, true))];
}

/**
 * CT summary of `bytes-sha256-from-midstate`: all three string pointers/lengths, prefix-bytes, and out-len must be
 * public (they fix block counts, padding, and allocation); compression is data-independent, so content taints of
 * st32, hdr, and msg join into the fresh out-len-byte digest string. Each string's region list is read independently
 * so an unknown (nil) region on one operand never collapses into another operand's known public region.
 */
/** @param {XaiCfgMap} c @param {string} name @param {readonly unknown[]} args @param {string} site @param {string} where */
function xctRtSha256Mid(c, name, args, site, where) {
  const a0 = xctArg(args, 0n);
  const a1 = xctArg(args, 1n);
  const a2 = xctArg(args, 2n);
  const a3 = xctArg(args, 3n);
  const a4 = xctArg(args, 4n);
  const c1 = xctNeedPub(xctNeedPub(xctNeedPub(c, a0, ("midstate pointer passed to " + name), where), a1, ("header pointer passed to " + name), where), a2, ("message pointer passed to " + name), where);
  const c2 = xctNeedPub(xctNeedPub(c1, a3, ("prefix length passed to " + name), where), a4, ("output length passed to " + name), where);
  const i0 = xctBaseIds(a0);
  const i1 = xctBaseIds(a1);
  const i2 = xctBaseIds(a2);
  const ln = (
    (al_truthy(xctKnownP(a4)) &&
      ((xctKo(a4) & 7n) === 0n) &&
      ((xctKo(a4) >> 3n) >= 1n) &&
      ((xctKo(a4) >> 3n) <= 32n))
      ? mapPut(new Map(), (xctKo(a4) >> 3n), true)
      : null
  );
  const [ms0, mfx0] = xctRgReadMeta(c2, i0);
  const [ms1, mfx1] = xctRgReadMeta(c2, i1);
  const [ms2, mfx2] = xctRgReadMeta(c2, i2);
  const [cs0, cfx0] = xctRgReadLoop(c2, i0, 16n, null, true);
  const [cs1, cfx1] = xctRgReadLoop(c2, i1, 16n, null, true);
  const [cs2, cfx2] = xctRgReadLoop(c2, i2, 16n, null, true);
  const ms = (al_truthy(ms0) ? ms0 : (al_truthy(ms1) ? ms1 : ms2));
  const cs = (al_truthy(cs0) ? cs0 : (al_truthy(cs1) ? cs1 : cs2));
  return [xctRgPut((al_truthy(ms) ? xctViol(c2, (where + ": secret string length passed to " + name)) : c2), site, null, cs, null, "str"), xctWithLn(xctPtrAv(site, "str"), ln)];
}

/**
 * CT summary of `bytes-blake2b` and `bytes-blake2b-param`: all string pointers/lengths and `out-len` must be public
 * (they fix the block count, padding and allocation); the 12-round compression is data-independent, so content taints
 * of data, key (and salt/personal for `-param`) join into the fresh digest string.
 */
/** @param {XaiCfgMap} c @param {string} name @param {readonly unknown[]} args @param {string} site @param {string} where */
function xctRtBlake2b(c, name, args, site, where) {
  const a0 = xctArg(args, 0n);
  const a1 = xctArg(args, 1n);
  const a2 = xctArg(args, 2n);
  const p5 = al_equal(name, "rt_b_bytes_blake2b_param");
  const a3 = (al_truthy(p5) ? xctArg(args, 3n) : null);
  const a4 = (al_truthy(p5) ? xctArg(args, 4n) : null);
  const c1 = xctNeedPub(xctNeedPub(xctNeedPub(c, a0, ("data pointer passed to " + name), where), a1, ("output length passed to " + name), where), a2, ("key pointer passed to " + name), where);
  const c2 = (
    (!al_truthy(p5))
      ? c1
      : xctNeedPub(xctNeedPub(c1, a3, ("salt pointer passed to " + name), where), a4, ("personal pointer passed to " + name), where)
  );
  const ids0 = xctBaseIds(a0);
  const ids2 = xctBaseIds(a2);
  const ids = (
    al_truthy(p5)
      ? append(ids0, append(ids2, append(xctBaseIds(a3), xctBaseIds(a4))))
      : append(ids0, ids2)
  );
  const ln = (
    (al_truthy(xctKnownP(a1)) &&
      ((xctKo(a1) & 7n) === 0n) &&
      ((xctKo(a1) >> 3n) >= 1n) &&
      ((xctKo(a1) >> 3n) <= 64n))
      ? mapPut(new Map(), (xctKo(a1) >> 3n), true)
      : null
  );
  const [ms, mfx] = xctRgReadMeta(c2, ids);
  const [cs, cfx] = xctRgReadLoop(c2, ids, 16n, null, true);
  return [xctRgPut((al_truthy(ms) ? xctViol(c2, (where + ": secret string length passed to " + name)) : c2), site, null, cs, null, "str"), xctWithLn(xctPtrAv(site, "str"), ln)];
}

/**
 * CT summary of the AEAD and AES-ECB builtins (`bytes-aes128-ecb-block`, `bytes-aes{128,256}-gcm-{seal,open}{,-iv}`,
 * `bytes-chacha20-poly1305-{seal,open}`): all input string pointers and lengths must be public (they determine key/IV
 * length checks, GHASH/CTR/Poly1305 block counts and allocation sizes); all byte processing is constant-time, so input
 * content taints join into the fresh result string. `open` returns `str | nil` (declassified auth verdict, unknown tag
 * bits so callers may branch on `(null pt)` while the plaintext bytes remain secret-tainted).
 */
/** @param {XaiCfgMap} c @param {string} kind @param {string} name @param {readonly unknown[]} args @param {string} site @param {string} where */
function xctRtAead(c, kind, name, args, site, where) {
  const ecb = al_equal(kind, "aead-ecb");
  const cbc = al_equal(kind, "aead-cbcmac");
  const ctr = al_equal(kind, "aead-ctr");
  const opn = al_equal(kind, "aead-open");
  const a0 = xctArg(args, 0n);
  const a1 = xctArg(args, 1n);
  const a2 = (al_truthy(ecb) ? null : xctArg(args, 2n));
  const a3 = ((al_truthy(ecb) || al_truthy(cbc) || al_truthy(ctr)) ? null : xctArg(args, 3n));
  const c1 = xctNeedPub(xctNeedPub(c, a0, ("key pointer passed to " + name), where), a1, ((al_truthy(ecb) ? "block" : "nonce/iv") + " pointer passed to " + name), where);
  const c2 = (al_truthy(ecb) ? c1 : ((al_truthy(cbc) || al_truthy(ctr)) ? xctNeedPub(c1, a2, ("data pointer passed to " + name), where) : xctNeedPub(xctNeedPub(c1, a2, ("aad pointer passed to " + name), where), a3, ((al_truthy(opn) ? "ciphertext" : "plaintext") + " pointer passed to " + name), where)));
  const ids0 = append(xctBaseIds(a0), xctBaseIds(a1));
  const ids = (al_truthy(ecb) ? ids0 : ((al_truthy(cbc) || al_truthy(ctr)) ? append(ids0, xctBaseIds(a2)) : append(ids0, append(xctBaseIds(a2), xctBaseIds(a3)))));
  const ln = ((al_truthy(ecb) || al_truthy(cbc)) ? mapPut(new Map(), 16n, true) : (al_truthy(ctr) ? xctLn(a2) : (((!al_truthy(opn)) && (!(xctLn(a3) === null))) ? xavListFold(
    ((m, n) => {
      return mapPut(m, al_wrap((n + 16n)), true);
    }),
    new Map(),
    mapKeys(xctLn(a3))
  ) : null)));
  const [ms, mfx] = xctRgReadMeta(c2, ids);
  const [cs, cfx] = xctRgReadLoop(c2, ids, 16n, null, true);
  const c3 = xctRgPut((al_truthy(ms) ? xctViol(c2, (where + ": secret string length passed to " + name)) : c2), site, null, cs, null, "str");
  const ret = (
    al_truthy(opn)
      ? xctWithPo(xctMk(null, 0n, 0n, null, null, mapPut(new Map(), site, true), null), 2n)
      : xctWithLn(xctPtrAv(site, "str"), ln)
  );
  return [c3, ret];
}

/** True when v is statically known to be the exact tagged `nil` sentinel (word 7, non-pointer). */
/** @returns {boolean} */
function xctExactNilP(v) {
  return (al_truthy(xctKnownP(v)) ? (al_bool((xctKo(v) === 7n)) && al_bool((xctRs(v) === null))) : null);
}

/**
 * CT summary of `i32-vec-argon2-fill-block`: vector pointers, offsets, and xor flag must be public; joins input
 * content taints (skipping exact `nil` zero-block sentinels) and returns an `i64vec`-kinded result with public length.
 */
/** @param {XaiCfgMap} c @param {string} name @param {readonly unknown[]} args @param {string} site @param {string} where */
function xctRtArgon2Fill(c, name, args, site, where) {
  const a0 = xctArg(args, 0n);
  const a1 = xctArg(args, 1n);
  const a2 = xctArg(args, 2n);
  const a3 = xctArg(args, 3n);
  const a4 = xctArg(args, 4n);
  const a5 = xctArg(args, 5n);
  const a6 = ((al_len(args) < 7n) ? xctTop() : xctArg(args, 6n));
  const c1 = xctNeedPub(xctNeedPub(xctNeedPub(c, a0, ("dst pointer passed to " + name), where), a1, ("dst offset passed to " + name), where), a2, ("prev pointer passed to " + name), where);
  const c2 = xctNeedPub(xctNeedPub(xctNeedPub(xctNeedPub(c1, a3, ("prev offset passed to " + name), where), a4, ("ref pointer passed to " + name), where), a5, ("ref offset passed to " + name), where), a6, ("xor flag passed to " + name), where);
  const dids = xctBaseIds(a0);
  const pids = (al_truthy(xctExactNilP(a2)) ? null : xctBaseIds(a2));
  const rids = (al_truthy(xctExactNilP(a4)) ? null : xctBaseIds(a4));
  const ids = append(dids, append(pids, rids));
  const fb = xavStrStartsWithP(name, "rt_fbip_");
  const [s, fx] = xctRgReadLoop(c2, ids, 16n, null, true);
  const ms = xctRgMetaSecP(c2, ids, null);
  const c3 = (al_truthy(ms) ? xctViol(c2, (where + ": secret length or metadata passed to " + name)) : c2);
  const c4 = (al_truthy(fb) ? xctRgWriteLoop(c3, dids, 16n, s, null) : c3);
  const c5 = xctRgPut(c4, site, null, s, null, "i64vec");
  const rs = (
    al_truthy(fb)
      ? xctRsUnion(mapPut(new Map(), site, true), xctMemRs(a0))
      : mapPut(new Map(), site, true)
  );
  return [c5, xctWithRs(xctPtrAv(site, "i64vec"), rs, null)];
}

/**
 * CT summary of `secret-slot-aead-{seal,open}-into` (`rt_b_` copy, `rt_fbip_` in place): dst/src/nonce/aad pointers,
 * alg, handle, lengths and src-len must all be public; secret SecretSlot key + src/aad/nonce content taint dst bytes
 * (with `open-into` returning a declassified `u8-vec | nil` verdict while keeping plaintext bytes secret-tainted).
 */
/** @param {XaiCfgMap} c @param {boolean} opn @param {string} name @param {readonly unknown[]} args @param {string} site @param {string} where */
function xctRtSslotAeadInto(c, opn, name, args, site, where) {
  const a0 = xctArg(args, 0n);
  const a1 = xctArg(args, 1n);
  const a2 = xctArg(args, 2n);
  const a3 = xctArg(args, 3n);
  const a4 = xctArg(args, 4n);
  const a5 = xctArg(args, 5n);
  const a6 = ((al_len(args) < 7n) ? xctTop() : xctArg(args, 6n));
  const c1 = xctNeedPub(xctNeedPub(xctNeedPub(c, a0, ("dst pointer passed to " + name), where), a1, ("alg passed to " + name), where), a2, ("secret-slot handle passed to " + name), where);
  const c2 = xctNeedPub(xctNeedPub(xctNeedPub(xctNeedPub(c1, a3, ("nonce pointer passed to " + name), where), a4, ("aad pointer passed to " + name), where), a5, ("src pointer passed to " + name), where), a6, ("src-len passed to " + name), where);
  const dids = xctBaseIds(a0);
  const ids = append(dids, append(xctBaseIds(a3), append(xctBaseIds(a4), xctBaseIds(a5))));
  const fb = xavStrStartsWithP(name, "rt_fbip_");
  const ms = xctRgMetaSecP(c2, ids, null);
  const c3 = (al_truthy(ms) ? xctViol(c2, (where + ": secret length or metadata passed to " + name)) : c2);
  const c4 = (al_truthy(fb) ? xctRgWriteLoop(c3, dids, 16n, true, null) : c3);
  const c5 = xctRgPut(c4, site, null, true, null, "obj");
  const rs = (
    al_truthy(fb)
      ? xctRsUnion(mapPut(new Map(), site, true), xctMemRs(a0))
      : mapPut(new Map(), site, true)
  );
  const ret = (
    al_truthy(opn)
      ? xctWithPo(xctMk(null, 0n, 0n, null, null, rs, null), 5n)
      : xctWithRs(xctPtrAv(site, "obj"), rs, null)
  );
  return [c5, ret];
}

/**
 * CT summary of `secret-slot-quic-1rtt-{seal,open}-into` (`rt_b_` copy, `rt_fbip_` in place): all buffer pointers,
 * suite, handle, packet numbers, offsets, lengths, and container metadata must be public; SecretSlot key + input bytes
 * taint output bytes (`open-into` returns a declassified `u8-vec | nil` verdict while keeping plaintext secret-tainted).
 */
/** @param {XaiCfgMap} c @param {boolean} opn @param {string} name @param {readonly unknown[]} args @param {string} site @param {string} where */
function xctRtSslotQuic(c, opn, name, args, site, where) {
  const a0 = xctArg(args, 0n);
  const a1 = xctArg(args, 1n);
  const a2 = xctArg(args, 2n);
  const a3 = xctArg(args, 3n);
  const a4 = xctArg(args, 4n);
  const a5 = xctArg(args, 5n);
  const a6 = ((al_len(args) < 7n) ? xctTop() : xctArg(args, 6n));
  const a7 = (al_truthy(opn) ? xctPub() : ((al_len(args) < 8n) ? xctTop() : xctArg(args, 7n)));
  const c1 = xctNeedPub(xctNeedPub(xctNeedPub(c, a0, ("dst pointer passed to " + name), where), a1, ("suite passed to " + name), where), a2, ("secret-slot handle passed to " + name), where);
  const c2 = (
    al_truthy(opn)
      ? xctNeedPub(xctNeedPub(xctNeedPub(xctNeedPub(c1, a3, ("largest-pn passed to " + name), where), a4, ("pn-off passed to " + name), where), a5, ("pkt pointer passed to " + name), where), a6, ("pkt-len passed to " + name), where)
      : xctNeedPub(xctNeedPub(xctNeedPub(xctNeedPub(xctNeedPub(c1, a3, ("pn passed to " + name), where), a4, ("pn-off passed to " + name), where), a5, ("pn-len passed to " + name), where), a6, ("pt pointer passed to " + name), where), a7, ("pt-len passed to " + name), where)
  );
  const dids = xctBaseIds(a0);
  const sids = xctBaseIds((al_truthy(opn) ? a5 : a6));
  const ids = append(dids, sids);
  const fb = xavStrStartsWithP(name, "rt_fbip_");
  const ms = xctRgMetaSecP(c2, ids, null);
  const c3 = (al_truthy(ms) ? xctViol(c2, (where + ": secret length or metadata passed to " + name)) : c2);
  const c4 = (al_truthy(fb) ? xctRgWriteLoop(c3, dids, 16n, true, null) : c3);
  const c5 = xctRgPut(c4, site, null, true, null, "i64vec");
  const rs = (
    al_truthy(fb)
      ? xctRsUnion(mapPut(new Map(), site, true), xctMemRs(a0))
      : mapPut(new Map(), site, true)
  );
  const ret = (
    al_truthy(opn)
      ? xctWithPo(xctMk(null, 0n, 0n, null, null, rs, null), 5n)
      : xctWithRs(xctPtrAv(site, "i64vec"), rs, null)
  );
  return [c5, ret];
}

/**
 * CT summary of `secret-slot-tls13-{seal,open}`: suite, handle, seq, ict (for seal), and body/rec pointer & length
 * must be public; SecretSlot traffic key taints output bytes (`open` returns a declassified `str | nil` verdict).
 */
/** @param {XaiCfgMap} c @param {boolean} opn @param {string} name @param {readonly unknown[]} args @param {string} site @param {string} where */
function xctRtSslotTls13(c, opn, name, args, site, where) {
  const a0 = xctArg(args, 0n);
  const a1 = xctArg(args, 1n);
  const a2 = xctArg(args, 2n);
  const a3 = xctArg(args, 3n);
  const strA = (al_truthy(opn) ? a3 : xctArg(args, 4n));
  const c1 = xctNeedPub(xctNeedPub(xctNeedPub(c, a0, ("suite passed to " + name), where), a1, ("secret-slot handle passed to " + name), where), a2, ("seq passed to " + name), where);
  const c2 = (
    al_truthy(opn)
      ? xctNeedPub(c1, a3, ("record pointer passed to " + name), where)
      : xctNeedPub(xctNeedPub(c1, a3, ("content-type passed to " + name), where), strA, ("body pointer passed to " + name), where)
  );
  const sids = xctBaseIds(strA);
  const [ms, _mfx] = xctRgReadMeta(c2, sids);
  const c3 = (al_truthy(ms) ? xctViol(c2, (where + ": secret length passed to " + name)) : c2);
  const bsite = (site + "_b");
  const c4 = (
    al_truthy(opn)
      ? (() => {
        const cb = xctRgPut(c3, bsite, true, true, null, "str");
        const cp = xctRgPut(cb, site, null, true, null, "obj");
        const fm = mapPut(mapPut(new Map(), 8n, xctMk(true, 0n, 0n, null, true, null, null)), 16n, xctWithRs(xctPtrAv(bsite, "str"), mapPut(new Map(), bsite, true), null));
        return xctFldInit(cp, site, fm);
      })()
      : xctRgPut(c3, site, null, true, null, "str")
  );
  const rs = mapPut(new Map(), site, true);
  const ret = (
    al_truthy(opn)
      ? xctWithPo(xctMk(null, 0n, 0n, null, null, rs, null), 1n)
      : xctWithRs(xctPtrAv(site, "str"), rs, null)
  );
  return [c4, ret];
}

/**
 * CT summary of `bytes-modexp-ct`: all three string pointers (`base`, `exp`, `mod`) and their lengths must be public
 * (lengths fix the limb count, fixed-window iterations, and allocation); Montgomery exponentiation with constant-time
 * linear table gather is data-independent, so content taints of base, exp, and mod join into the fresh len(mod)-byte result.
 */
/** @param {XaiCfgMap} c @param {string} name @param {readonly unknown[]} args @param {string} site @param {string} where */
function xctRtModexp(c, name, args, site, where) {
  const a0 = xctArg(args, 0n);
  const a1 = xctArg(args, 1n);
  const a2 = xctArg(args, 2n);
  const c1 = xctNeedPub(xctNeedPub(xctNeedPub(c, a0, ("base pointer passed to " + name), where), a1, ("exponent pointer passed to " + name), where), a2, ("modulus pointer passed to " + name), where);
  const ids = append(xctBaseIds(a0), append(xctBaseIds(a1), xctBaseIds(a2)));
  const [ms, mfx] = xctRgReadMeta(c1, ids);
  const [cs, cfx] = xctRgReadLoop(c1, ids, 16n, null, true);
  return [xctRgPut((al_truthy(ms) ? xctViol(c1, (where + ": secret string length passed to " + name)) : c1), site, null, cs, null, "str"), xctWithLn(xctPtrAv(site, "str"), xctLn(a2))];
}

/** Length set of a SHA-1, SHA-2 or sponge digest: 64, 48, 32 or 20 bytes, or the sponge's known positive output length (else nil). */
/** @param {string} name */
function xctHashLn(name, a3) {
  if (al_equal(name, "rt_b_bytes_sha1")) {
    return mapPut(new Map(), 20n, true);
  } else if (al_equal(name, "rt_b_bytes_hmac_sha256_init")) {
    return mapPut(new Map(), 64n, true);
  } else if ((al_equal(name, "rt_b_sha256") || al_equal(name, "rt_b_bytes_sha256_midstate"))) {
    return mapPut(new Map(), 32n, true);
  } else if (al_equal(name, "rt_b_bytes_sha512")) {
    return mapPut(new Map(), 64n, true);
  } else if (al_equal(name, "rt_b_bytes_sha384")) {
    return mapPut(new Map(), 48n, true);
  } else if ((al_equal(name, "rt_b_bytes_keccak_sponge") &&
    al_truthy(xctKnownP(a3)) &&
    ((xctKo(a3) & 7n) === 0n) &&
    (xctKo(a3) > 0n))) {
    return mapPut(new Map(), (xctKo(a3) >> 3n), true);
  } else {
    return null;
  }
}

/**
 * Apply a runtime helper call: (values c result handled-p); result nil means the helper never returns.
 * Helpers without a summary fail closed when any input (or anything it points to) is secret.
 */
/** @param {XaiCfgMap} c @param {string} name @param {readonly unknown[]} args @param {string} site @param {string} where */
function xctRtApply(c, name, args, site, where) {
  const kind = xctRtKind(name);
  if ((kind === null)) {
    return [c, xctTop(), null];
  } else if (al_equal(kind, "abort")) {
    return [c, null, true];
  } else if ((al_equal(kind, "len") || al_equal(kind, "at") || al_equal(kind, "bytes"))) {
    const [c2, r] = xctRtRead(c, kind, name, args, where);
    return [c2, r, true];
  } else if (al_equal(kind, "meta0")) {
    return [xctNeedPub(c, xctArg(args, 0n), ("pointer passed to " + name), where), xctMk(null, 65534n, 0n, true, true, null, null), true];
  } else if (al_equal(kind, "mulhi")) {
    return [xctNeedFixnum(xctNeedFixnum(c, xctArg(args, 0n), name, where), xctArg(args, 1n), name, where), xctFixnumAv(al_or(xctS(xctArg(args, 0n)), () => xctS(xctArg(args, 1n)))), true];
  } else if (al_equal(kind, "unbox")) {
    return xctRtUnbox(c, xctArg(args, 0n), name, where);
  } else if (al_equal(kind, "box")) {
    return xctRtBox(c, xctArg(args, 0n), name, where);
  } else if (al_equal(kind, "hw-probe")) {
    if ((!(al_truthy((c.get("rt-mode") ?? null))))) {
      return [xctViol(c, (where + ": privileged HW probe " + name + " forbidden outside --ct-rt (fail closed)")), xctTop(), null];
    } else {
      return [xctNeedPub(c, xctArg(args, 0n), ("argument passed to " + name), where), xctPub(), true];
    }
  } else if ((al_equal(kind, "zc-gcm-hw") || al_equal(kind, "zc-cc-hw"))) {
    if ((!(al_truthy((c.get("rt-mode") ?? null))))) {
      return [xctViol(c, (where + ": privileged HW crypto leaf " + name + " forbidden outside --ct-rt (fail closed)")), xctSec(), null];
    } else {
      const [c2, r] = xctRtZcAeadHw(c, al_equal(kind, "zc-gcm-hw"), name, args, where);
      return [c2, r, true];
    }
  } else if (al_equal(kind, "zc-shani")) {
    if ((!(al_truthy((c.get("rt-mode") ?? null))))) {
      return [xctViol(c, (where + ": privileged HW crypto leaf " + name + " forbidden outside --ct-rt (fail closed)")), xctSec(), null];
    } else {
      const [c2, r] = xctRtZcShani(c, name, args, where);
      return [c2, r, true];
    }
  } else if ((al_equal(kind, "zc-ffi-hash") || al_equal(kind, "zc-ffi-aead"))) {
    const [c2, r] = xctRtZcFfi(c, name, args, where);
    return [c2, r, true];
  } else {
    const [c2, r] = xctRtWrite(c, kind, name, args, site, where);
    return [c2, r, true];
  }
}

/**
 * Parse "fn:i,j,..." into (values ok-p fn-name index-list kind-overrides err). Each index may carry a kind
 * suffix declaring the parameter's type precondition: s = string with secret bytes, v = i64-vec with secret
 * elements, n = i64-vec with secret fixnum-range elements, x = secret fixnum, or a struct field list ("[...]" boxed,
 * "r[...]" raw i64, see xct-parse-struct); without a suffix the kind comes from the AIR-L parameter facts (unknown =
 * secret value and content, fail closed).
 */
/** @param {string} spec */
function xctParseSpec(spec) {
  const k = xctLastColon(spec, al_wrap((al_len(spec) - 1n)));
  if ((k < 1n)) {
    return [null, null, null, null, ("invalid --ct-check spec (expected <fn>:<i,j,...>): " + spec)];
  } else {
    const r = xctParseIdxList(al_sub(spec, al_wrap((k + 1n)), al_len(spec)), 0n, 0n, null, null, new Map());
    if (al_eq(r, sym("bad"))) {
      return [null, null, null, null, ("invalid secret parameter index list in --ct-check spec: " + spec)];
    } else {
      return [true, al_sub(spec, 0n, k), head(r), tail(r), null];
    }
  }
}

/** Index of the last ':' in s at or before i, or -1. */
/** @param {string} s @param {bigint} i @returns {bigint} */
function xctLastColon(s, i) {
  if ((i < 0n)) {
    return -1n;
  } else if ((al_at(s, i) === 58n)) {
    return i;
  } else {
    return xctLastColon(s, al_wrap((i - 1n)));
  }
}

/** Kind named by a spec suffix byte, or nil (`p` = borrowed secret raw buffer, `P` = borrowed public raw buffer). */
/** @param {bigint} b */
function xctSuffixKind(b) {
  if ((b === 115n)) {
    return "str";
  } else if ((b === 118n)) {
    return "i64vec";
  } else if ((b === 110n)) {
    return "i64fix";
  } else if ((b === 120n)) {
    return "fix";
  } else if ((b === 112n)) {
    return "rawbuf-s";
  } else if ((b === 80n)) {
    return "rawbuf-p";
  } else {
    return null;
  }
}

/**
 * Parse a comma-separated list of decimal indices with optional kind suffixes (empty allowed); returns
 * (indices . overrides) or 'bad.
 */
/** @param {string} s @param {bigint} i @param {bigint} acc @param {boolean} have @param {readonly unknown[]} out @param {XctAmap} ovr */
function xctParseIdxList(s, i, acc, have, out, ovr) {
  if ((i >= al_len(s))) {
    if (al_truthy(have)) {
      return cons(reverse(cons(acc, out)), ovr);
    } else if ((out === null)) {
      return cons(null, ovr);
    } else {
      return sym("bad");
    }
  } else if ((al_at(s, i) === 44n)) {
    if (al_truthy(have)) {
      return xctParseIdxList(s, al_wrap((i + 1n)), 0n, null, cons(acc, out), ovr);
    } else {
      return sym("bad");
    }
  } else if (((al_at(s, i) >= 48n) && (al_at(s, i) <= 57n) && (acc < 100000n))) {
    return xctParseIdxList(s, al_wrap((i + 1n)), al_wrap((al_wrap((acc * 10n)) + al_wrap((al_at(s, i) - 48n)))), true, out, ovr);
  } else if ((al_truthy(have) &&
    (!(xctSuffixKind(al_at(s, i)) === null)) &&
    ((al_wrap((i + 1n)) === al_len(s)) || (al_at(s, al_wrap((i + 1n))) === 44n)))) {
    return xctParseIdxList(s, al_wrap((i + 1n)), acc, have, out, mapPut(ovr, acc, xctSuffixKind(al_at(s, i))));
  } else if ((al_truthy(have) && al_truthy(xctStructOpenP(s, i)))) {
    const r = xctParseStruct(s, i);
    if ((pairp(r) && ((tail(r) === al_len(s)) || (al_at(s, tail(r)) === 44n)))) {
      return xctParseIdxList(s, tail(r), acc, have, out, mapPut(ovr, acc, head(r)));
    } else {
      return sym("bad");
    }
  } else {
    return sym("bad");
  }
}

/** True when a struct field list opens at i: "[" (boxed struct), "r[" (raw Alien struct), or "c[" (raw C-ABI struct). */
/** @param {string} s @param {bigint} i @returns {boolean} */
function xctStructOpenP(s, i) {
  return (
    al_bool((i < al_len(s))) &&
    (
      al_bool((al_at(s, i) === 91n)) ||
      (
        (al_bool((al_at(s, i) === 114n)) || al_bool((al_at(s, i) === 99n))) &&
        (al_bool((al_wrap((i + 1n)) < al_len(s))) && al_bool((al_at(s, al_wrap((i + 1n))) === 91n)))
      )
    )
  );
}

/**
 * Parse a struct parameter spec at i into ((list mode fields) . next-index) or 'bad, with mode nil (boxed Alien),
 * t (raw Alien `r[...]`), or `'c` (raw C-ABI `c[...]`).
 */
/** @param {string} s @param {bigint} i */
function xctParseStruct(s, i) {
  const mode = ((al_at(s, i) === 99n) ? sym("c") : ((al_at(s, i) === 114n) ? true : null));
  return xctParseFields(s, ((mode === null) ? al_wrap((i + 1n)) : al_wrap((i + 2n))), mode, null);
}

/** Index just past the decimal digit run of s starting at i. */
/** @param {string} s @param {bigint} i @returns {bigint} */
function xctDigitsEnd(s, i) {
  if (((i < al_len(s)) && (al_at(s, i) >= 48n) && (al_at(s, i) <= 57n))) {
    return xctDigitsEnd(s, al_wrap((i + 1n)));
  } else {
    return i;
  }
}

/** Decimal value of the digits s[i..e). */
/** @param {string} s @param {bigint} i @param {bigint} e @param {bigint} acc @returns {bigint} */
function xctDigitsVal(s, i, e, acc) {
  if ((i >= e)) {
    return acc;
  } else {
    return xctDigitsVal(s, al_wrap((i + 1n)), e, al_wrap((al_wrap((acc * 10n)) + al_wrap((al_at(s, i) - 48n)))));
  }
}

/** Field-list loop of xct-parse-struct (fields accumulated in reverse). */
/** @param {string} s @param {bigint} i @param {readonly unknown[]} acc */
function xctParseFields(s, i, mode, acc) {
  const cP = al_eq(mode, sym("c"));
  const rawP = al_eq(mode, true);
  if ((i >= al_len(s))) {
    return sym("bad");
  } else if ((al_at(s, i) === 93n)) {
    return cons([mode, reverse(acc)], al_wrap((i + 1n)));
  } else if ((al_at(s, i) === 46n)) {
    return xctParseFields(s, al_wrap((i + 1n)), mode, acc);
  } else if (((al_at(s, i) >= 48n) && (al_at(s, i) <= 57n))) {
    const e = xctDigitsEnd(s, i);
    if ((al_wrap((e - i)) > 6n)) {
      return sym("bad");
    } else {
      return xctParseFields(s, e, mode, cons(xctDigitsVal(s, i, e, 0n), acc));
    }
  } else if (((!al_truthy(rawP)) &&
    al_truthy(xctStructOpenP(s, i)) &&
    ((!al_truthy(cP)) || (al_at(s, i) === 99n)))) {
    const r = xctParseStruct(s, i);
    if (pairp(r)) {
      return xctParseFields(s, tail(r), mode, cons(head(r), acc));
    } else {
      return sym("bad");
    }
  } else if (al_truthy(xavListAnyP(
    ((b) => {
      return al_bool((b === al_at(s, i)));
    }),
    (al_truthy(cP) ? [112n, 120n, 98n, 66n] : (al_truthy(rawP) ? [112n, 120n] : [112n, 120n, 80n, 115n, 83n, 118n, 86n, 110n]))
  ))) {
    return xctParseFields(s, al_wrap((i + 1n)), mode, cons(al_sub(s, i, al_wrap((i + 1n))), acc));
  } else {
    return sym("bad");
  }
}

/** True when the function name matches the requested name exactly or after a module "/" prefix. */
/** @param {string} fname @param {string} want @returns {boolean} */
function xctNameMatchP(fname, want) {
  return (al_equal(fname, want) ? true : xavStrEndsWithP(fname, ("/" + want)));
}

/** Kind of an AIR parameter form: "raw" for unboxed scalars, "fix", "str", "i64vec", or "val" when unknown. */
/** @returns {string} */
function xctParamKind(p) {
  const ty = ((pairp(p) && pairp(tail(p))) ? xavAirTypeStr(nth(1n, p)) : "val");
  const fs = ((pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) ? nth(2n, p) : null);
  if ((!(al_equal(ty, "val")))) {
    return "raw";
  } else if (al_truthy(xctFactsHasP(fs, "fix"))) {
    return "fix";
  } else if (al_truthy(xctFactsKindP(fs, "string"))) {
    return "str";
  } else if ((al_truthy(xctFactsKindP(fs, "i64-vec")) ||
    al_truthy(xctFactsKindP(fs, "i32-vec")) ||
    al_truthy(xctFactsKindP(fs, "u8-vec")))) {
    return "i64vec";
  } else {
    return "val";
  }
}

/** True when an AIR facts list contains the bare fact key. */
/** @param {string} key @returns {boolean} */
function xctFactsHasP(fs, key) {
  return (
    pairp(fs)
      ? xavListAnyP(
        ((f) => {
          return al_equal(xavAirId(f), key);
        }),
        fs
      )
      : null
  );
}

/** True when an AIR facts list contains (kind k). */
/** @param {string} k @returns {boolean} */
function xctFactsKindP(fs, k) {
  return (
    pairp(fs)
      ? xavListAnyP(
        ((f) => {
          return (
            pairp(f) &&
            (al_equal(xavAirId(head(f)), "kind") && (pairp(tail(f)) && al_equal(xavAirId(nth(1n, f)), k)))
          );
        }),
        fs
      )
      : null
  );
}

/** Maps keyed by registers, stack offsets, parameter indices or instruction indices. */
/** @typedef {ReadonlyMap<unknown, unknown>} XctAmap */

/**
 * Initial abstract argument i of the entry function: (values c av). Secret pointers keep a public address and
 * length but secret content; secret scalars and unknown-kind values are fully secret.
 */
/** @param {XaiCfgMap} c @param {bigint} i @param {boolean} secret */
function xctEntryArg(c, kind, i, secret) {
  return xctEntryAv(c, kind, ("arg" + al_str(i)), secret);
}

/**
 * Initial abstract value of an entry value of the given kind rooted at region id: (values c av). A struct spec
 * (list raw-p fields) builds a field-tracked region whose header, length and type-symbol words are public.
 */
/** @param {XaiCfgMap} c @param {string} id @param {boolean} secret */
function xctEntryAv(c, kind, id, secret) {
  if (pairp(kind)) {
    return xctEntryStruct(c, kind, id);
  } else if (al_equal(kind, "raw")) {
    return [c, (al_truthy(secret) ? xctSec() : xctPub())];
  } else if (al_equal(kind, "fix")) {
    return [c, xctMk(secret, 7n, 0n, null, null, null, null)];
  } else if (al_equal(kind, "str")) {
    return [xctRgPut(c, id, null, secret, null, "str"), xctPtrAv(id, "str")];
  } else if (al_equal(kind, "i64vec")) {
    return [xctRgPut(c, id, null, secret, null, "i64vec"), xctPtrAv(id, "i64vec")];
  } else if (al_equal(kind, "i64fix")) {
    return [xctRgPut(c, id, null, secret, true, "i64vec"), xctPtrAv(id, "i64vec")];
  } else if (al_equal(kind, "rawbuf-s")) {
    return [xctRgPut(c, id, true, true, null, "obj"), xctWithPo(xctMk(null, 0n, 0n, null, null, mapPut(new Map(), id, true), null), 0n)];
  } else if (al_equal(kind, "rawbuf-p")) {
    return [xctRgPut(c, id, null, null, null, "obj"), xctWithPo(xctMk(null, 0n, 0n, null, null, mapPut(new Map(), id, true), null), 0n)];
  } else {
    return [xctRgPut(c, id, secret, secret, null, "obj"), xctMk(secret, 0n, 0n, null, null, mapPut(new Map(), id, true), null)];
  }
}

/**
 * Entry struct region id for spec (list mode fields): mode `'c` builds a raw C-ABI struct (`xct-entry-c-struct`),
 * mode `t` builds a raw Alien struct, and mode `nil` builds a boxed Alien struct.
 */
/** @param {XaiCfgMap} c @param {string} id */
function xctEntryStruct(c, spec, id) {
  if (al_eq(nth(0n, spec), sym("c"))) {
    return xctEntryCStruct(c, nth(1n, spec), id);
  } else {
    const rawP = nth(0n, spec);
    const n = xavListLen(nth(1n, spec));
    const hdr = (
      al_truthy(rawP)
        ? (al_wrap((al_wrap((16n + al_wrap((8n * n)))) << 8n)) | 152n)
        : (al_wrap((al_wrap((24n + al_wrap((8n * n)))) << 8n)) | 104n)
    );
    const m0 = mapPut(mapPut(new Map(), 0n, xctConst(hdr)), 8n, (al_truthy(rawP) ? xctPtrAv("const", "obj") : xctConst(al_wrap((n + 1n)))));
    const m1 = (al_truthy(rawP) ? m0 : mapPut(m0, 16n, xctPtrAv("const", "obj")));
    const [c2, m] = xctEntryFields(c, nth(1n, spec), id, rawP, (al_truthy(rawP) ? 16n : 24n), 0n, m1);
    return [xctFldInit(mapPut(xctRgPut(c2, id, null, true, null, "obj"), "sspec", true), id, m), xctWithPo(xctMk(null, 2n, 5n, null, null, mapPut(new Map(), id, true), null), 5n)];
  }
}

/** Build the slots of the struct fields from byte offset off: (values c slots). */
/** @param {XaiCfgMap} c @param {readonly unknown[]} fs @param {string} id @param {boolean} rawP @param {bigint} off @param {bigint} k @param {XctAmap} m */
function xctEntryFields(c, fs, id, rawP, off, k, m) {
  if ((fs === null)) {
    return [c, m];
  } else {
    const [c2, v] = xctEntryField(c, head(fs), (id + "." + al_str(k)), rawP);
    return xctEntryFields(c2, tail(fs), id, rawP, al_wrap((off + 8n)), al_wrap((k + 1n)), mapPut(m, off, v));
  }
}

/**
 * Abstract value of one struct field spec (raw fields are untagged i64 words in fixnum range, boxed scalars tagged
 * fixnums): (values c av).
 */
/** @param {XaiCfgMap} c @param {string} id @param {boolean} rawP */
function xctEntryField(c, f, id, rawP) {
  if (pairp(f)) {
    return xctEntryStruct(c, f, id);
  } else if (numberp(f)) {
    return [c, (al_truthy(rawP) ? xctConst(f) : xctHconstInt(f))];
  } else if (al_equal(f, "p")) {
    return [c, (al_truthy(rawP) ? xctMk(null, 0n, 0n, null, true, null, null) : xctFixnumAv(null))];
  } else if (al_equal(f, "x")) {
    return [c, (al_truthy(rawP) ? xctMk(true, 0n, 0n, null, true, null, null) : xctFixnumAv(true))];
  } else if (al_equal(f, "P")) {
    return xctEntryAv(c, "val", id, null);
  } else if (al_equal(f, "n")) {
    return xctEntryAv(c, "i64fix", id, true);
  } else {
    return xctEntryAv(c, ((al_equal(f, "s") || al_equal(f, "S")) ? "str" : "i64vec"), id, (al_equal(f, "s") || al_equal(f, "v")));
  }
}

/** Build the entry argument list for parameter kinds against the secret index list: (values c avs). */
/** @param {XaiCfgMap} c @param {XaiStrList} kinds @param {bigint} i @param {readonly unknown[]} idxs @param {XctAmap} ovr @param {readonly unknown[]} acc */
function xctEntryArgsLoop(c, kinds, i, idxs, ovr, acc) {
  if ((kinds === null)) {
    return [c, reverse(acc)];
  } else {
    const [c2, av] = xctEntryArg(c, al_map_get_or(ovr, i, head(kinds)), i, xavListAnyP(
  ((j) => {
    return al_bool((j === i));
  }),
  idxs
));
    return xctEntryArgsLoop(c2, tail(kinds), al_wrap((i + 1n)), idxs, ovr, cons(av, acc));
  }
}

/** Fresh analysis context map shared by both levels. */
/** @param {readonly unknown[]} declass @returns {XaiCfgMap} */
function xctNewCtx(declass) {
  const c = new Map();
  const c_2 = mapPut(c, "store", new Map());
  const c_3 = mapPut(c_2, "sver", 0n);
  const c_4 = mapPut(c_3, "viol", null);
  const c_5 = mapPut(c_4, "vseen", new Map());
  const c_6 = mapPut(c_5, "check", null);
  const c_7 = mapPut(c_6, "memo", new Map());
  const c_8 = mapPut(c_7, "rdone", new Map());
  const c_9 = mapPut(c_8, "inprog", new Map());
  const c_10 = mapPut(c_9, "nctx", new Map());
  const c_11 = mapPut(c_10, "mchg", null);
  const c_12 = mapPut(c_11, "dhdr", new Map());
  const c_13 = mapPut(c_12, "fld", new Map());
  return mapPut(c_13, "declass", xavBuildSetLoop(declass, new Map()));
}

/** True when fname is named by a --ct-declassify entry (exact or module-suffix match). */
/** @param {XaiCfgMap} c @param {string} fname @returns {boolean} */
function xctDeclassP(c, fname) {
  return xavListAnyP(
    ((d) => {
      return xctNameMatchP(fname, d);
    }),
    mapKeys((c.get("declass") ?? null))
  );
}

/** Parse the instruction forms of a block body into (values ok insts term err), the last form being the terminator. */
/** @param {unknown} forms @param {readonly unknown[]} acc */
function xctParseBody(forms, acc) {
  if ((forms === null)) {
    return [null, null, null, "block has no terminator"];
  } else if ((!pairp(forms))) {
    return [null, null, null, "malformed block body"];
  } else if ((pairp(head(forms)) && al_equal(xavAirId(head(head(forms))), "attrs"))) {
    return xctParseBody(tail(forms), acc);
  } else {
    const [ok, p, err] = xavAirParseInst(head(forms));
    if ((ok === null)) {
      return [null, null, null, err];
    } else if ((tail(forms) === null)) {
      if (al_truthy(xavAirTermOpP(nth(1n, p)))) {
        return [true, reverse(acc), p, null];
      } else {
        return [null, null, null, "block does not end in a terminator"];
      }
    } else {
      return xctParseBody(tail(forms), cons(p, acc));
    }
  }
}

/** Parse one (block name (params) body...) form into (vec name param-names insts term) or an error string. */
function xctParseBlock(b) {
  if ((!(pairp(b) && al_equal(xavAirId(head(b)), "block") && (xavListLen(b) >= 4n)))) {
    return "malformed AIR block";
  } else {
    const [okp, ps, errp] = xavAirParseParamsLoop(nth(2n, b), null);
    if ((okp === null)) {
      return errp;
    } else {
      const [ok, insts, term, err] = xctParseBody(tail(tail(tail(b))), null);
      if ((ok === null)) {
        return ("block " + al_str(nth(1n, b)) + ": " + err);
      } else {
        return [xavAirId(nth(1n, b)), xctCars(ps, null), insts, term];
      }
    }
  }
}

/** Parse a (func name (params) -> (rets) [attrs] blocks...) form into (vec name params blocks blkmap) or an error. */
function xctParseFunc(f) {
  const bforms = xavListFold(
    ((acc, x) => {
      if ((pairp(x) && al_equal(xavAirId(head(x)), "block"))) {
        return cons(x, acc);
      } else {
        return acc;
      }
    }),
    null,
    tail(tail(tail(f)))
  );
  return xctParseBlocksLoop(reverse(bforms), null, new Map(), xavAirId(nth(1n, f)), nth(2n, f));
}

/** Parse block forms in order into a function record. */
/** @param {readonly unknown[]} bs @param {readonly unknown[]} acc @param {XaiCfgMap} bm @param {string} name */
function xctParseBlocksLoop(bs, acc, bm, name, params) {
  if ((bs === null)) {
    if ((acc === null)) {
      return (name + ": function has no blocks");
    } else if (al_truthy(xctSsaErr(reverse(acc)))) {
      return (name + ": " + xctSsaErr(reverse(acc)));
    } else {
      return [name, params, reverse(acc), bm];
    }
  } else {
    const b = xctParseBlock(head(bs));
    if (stringp(b)) {
      return (name + ": " + b);
    } else {
      return xctParseBlocksLoop(tail(bs), cons(b, acc), mapPut(bm, al_at(b, 0n), b), name, params);
    }
  }
}

/**
 * SSA precondition of the persistent identity map: every block parameter and instruction destination is defined
 * once, and no name contains "@" or ":" (reserved for synthesized "root@+k" identities and map key prefixes).
 * Returns the first error string, or nil.
 */
/** @param {readonly unknown[]} blocks */
function xctSsaErr(blocks) {
  return xctSsaNamesErr(xavListFold(
    ((acc, b) => {
      return xavListFold(
        ((l, ins) => {
          return append(xctCars(nth(0n, ins), null), l);
        }),
        append(al_at(b, 1n), acc),
        al_at(b, 2n)
      );
    }),
    null,
    blocks
  ), new Map());
}

/** First duplicate or reserved-character name of names (seen holds the names already defined), or nil. */
/** @param {readonly unknown[]} names @param {XctAmap} seen */
function xctSsaNamesErr(names, seen) {
  if ((names === null)) {
    return null;
  } else {
    const nm = al_str(head(names));
    if (seen.has(nm)) {
      return ("duplicate SSA definition of '" + nm + "' (CT check needs SSA)");
    } else if (((stringFind(nm, "@", 0n) >= 0n) || (stringFind(nm, ":", 0n) >= 0n))) {
      return ("value name '" + nm + "' contains a reserved character (@ or :)");
    } else {
      return xctSsaNamesErr(tail(names), mapPut(seen, nm, true));
    }
  }
}

/** Index the funcs of an (air-module ...) form by name: (values ok fns-map ordered-names err). */
/** @param {unknown} forms @param {XaiCfgMap} m @param {readonly unknown[]} names */
function xctIndexFuncs(forms, m, names) {
  if ((forms === null)) {
    return [true, m, reverse(names), null];
  } else if ((!pairp(forms))) {
    return [null, null, null, "malformed AIR module"];
  } else if ((pairp(head(forms)) &&
    al_equal(xavAirId(head(head(forms))), "func") &&
    (xavListLen(head(forms)) >= 3n))) {
    const nm = xavAirId(nth(1n, head(forms)));
    return xctIndexFuncs(tail(forms), mapPut(m, nm, head(forms)), cons(nm, names));
  } else {
    return xctIndexFuncs(tail(forms), m, names);
  }
}

/** Resolve a requested function name against the ordered names: (values name-or-nil err). */
/** @param {readonly unknown[]} names @param {string} want */
function xctResolveName(names, want) {
  const hits = xavListFold(
    ((acc, n) => {
      if (al_truthy(xctNameMatchP(n, want))) {
        return cons(n, acc);
      } else {
        return acc;
      }
    }),
    null,
    names
  );
  if ((hits === null)) {
    return [null, ("function not found: " + want)];
  } else if (al_truthy(xavListAnyP(
    ((n) => {
      return al_equal(n, want);
    }),
    hits
  ))) {
    return [want, null];
  } else if ((tail(hits) === null)) {
    return [head(hits), null];
  } else {
    return [null, ("ambiguous function name " + want + ": " + al_str(hits))];
  }
}

/** Abstract value of an operand in the current block: SSA names read the value map (nil = not yet computed). */
/** @param {XaiCfgMap} c */
function xctOpnd(c, x) {
  if (symbolp(x)) {
    if (((x === null) || al_eq(x, true))) {
      return xctPtrAv("const", "obj");
    } else {
      return xctTag0Refine(c, al_str(x), ((c.get("vals") ?? null).get(al_str(x)) ?? null));
    }
  } else if ((pairp(x) && al_equal(xavAirId(head(x)), "i") && pairp(tail(x)))) {
    return xctConst(nth(1n, x));
  } else if ((pairp(x) && al_equal(xavAirId(head(x)), "f"))) {
    return xctPub();
  } else if (numberp(x)) {
    return xctConst(x);
  } else {
    return xctPub();
  }
}

/**
 * Value of SSA name n refined by dominating "t0:n" (tag-0 fixnum word), "fx:n" (0 <= n < 2^60), and "ub:n"
 * (0 <= n < 2^16) branch facts for public pure scalars. Secret values and pointers are never narrowed by range facts.
 */
/** @param {XaiCfgMap} c @param {string} n */
function xctTag0Refine(c, n, v) {
  if ((v === null)) {
    return v;
  } else {
    const f = (c.get("facts") ?? null);
    const vn = al_map_get_or((c.get("loc") ?? null), n, n);
    const v1 = (
      f.has(("t0:" + n))
        ? (() => {
          const r = xctMk(xctS(v), (xctKz(v) | 7n), (xctKo(v) & 65528n), xctHz(v), xctFx(v), xctRs(v), xctSo(v));
          return xctWithPo((al_truthy(xctNn(v)) ? xctWithNn(r) : r), xctPo(v));
        })()
        : v
    );
    const v2 = (
      ((!al_truthy(xctS(v1))) &&
        al_truthy(xctScalarP(v1)) &&
        (f.has(("fx:" + n)) || f.has(("fx:" + vn))))
        ? xctWithNn(mapPut(v1, 4n, true))
        : v1
    );
    if (((!al_truthy(xctS(v2))) &&
      al_truthy(xctNn(v2)) &&
      al_truthy(xctScalarP(v2)) &&
      (f.has(("ub:" + n)) || f.has(("ub:" + vn))))) {
      return xctWithNn(xctMk(null, xctKz(v2), xctKo(v2), true, true, null, null));
    } else {
      return v2;
    }
  }
}

/**
 * Identity of an operand: its block-local alias (an "al:" cdefs entry valid only under this block's abstract state),
 * else its SSA-wide alias recorded by xct-loc-alias, else its own name.
 */
/** @param {XaiCfgMap} c */
function xctVn(c, x) {
  if ((symbolp(x) && (!(x === null)) && (!(al_eq(x, true))))) {
    return al_map_get_or((c.get("cdefs") ?? null), ("al:" + al_str(x)), al_map_get_or((c.get("loc") ?? null), al_str(x), al_str(x)));
  } else {
    return null;
  }
}

/** True when operand x's identity is block-local (derived from the current abstract state, not from SSA structure). */
/** @param {XaiCfgMap} c @returns {boolean} */
function xctVnLocalP(c, x) {
  return (
    symbolp(x) &&
    (al_bool((!(x === null))) && al_bool((c.get("cdefs") ?? null).has(("al:" + al_str(x)))))
  );
}

/** Join av into SSA value name, flagging a change. */
/** @param {XaiCfgMap} c @param {string} name @returns {XaiCfgMap} */
function xctDef(c, name, av) {
  const old = ((c.get("vals") ?? null).get(name) ?? null);
  const nv = xctJoin(old, av);
  if (((!(old === null)) && al_truthy(xctSameP(old, nv)))) {
    return c;
  } else {
    return mapPut(mapPut(c, "vals", mapPut((c.get("vals") ?? null), name, nv)), "chg", true);
  }
}

/** Define every destination of an instruction with the same abstract value. */
/** @param {XaiCfgMap} c @param {readonly unknown[]} dsts @returns {XaiCfgMap} */
function xctDefDsts(c, dsts, av) {
  if (((dsts === null) || (av === null))) {
    return c;
  } else {
    return xctDefDsts(xctDef(c, head(head(dsts)), av), tail(dsts), av);
  }
}

/**
 * Record an identity fact name == vn: SSA-wide in "loc" (it persists across blocks and fixpoint passes, so it may
 * only follow from SSA structure), or block-local in "cdefs" when local-p (it depends on the current abstract state).
 */
/** @param {XaiCfgMap} c @param {string} name @param {boolean} localP @returns {XaiCfgMap} */
function xctLocAlias(c, name, vn, localP) {
  if ((vn === null)) {
    return c;
  } else if (al_truthy(localP)) {
    return mapPut(c, "cdefs", mapPut((c.get("cdefs") ?? null), ("al:" + name), vn));
  } else {
    return mapPut(c, "loc", mapPut((c.get("loc") ?? null), name, vn));
  }
}

/** Location string for violation messages. */
/** @param {XaiCfgMap} c @returns {string} */
function xctWhere(c) {
  return ("[A] " + (c.get("fn") ?? null) + ": block " + (c.get("blk") ?? null));
}

/** True when all operand values are computed. */
/** @param {readonly unknown[]} avs @returns {boolean} */
function xctAllP(avs) {
  return xavListAllP(
    ((v) => {
      return al_bool((!(v === null)));
    }),
    avs
  );
}

/** Operand values of a list of operand forms. */
/** @param {XaiCfgMap} c @param {readonly unknown[]} xs @returns {readonly unknown[]} */
function xctOpnds(c, xs) {
  return reverse(
    xavListFold(
      ((acc, x) => {
        return cons(xctOpnd(c, x), acc);
      }),
      null,
      xs
    )
  );
}

/** The cars of a list of pairs, in order. */
/** @param {readonly unknown[]} xs @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xctCars(xs, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xctCars(tail(xs), cons(head(head(xs)), acc));
  }
}

/** Last element of a list (nil when empty). */
function xctLast(xs) {
  if ((xs === null)) {
    return null;
  } else if ((tail(xs) === null)) {
    return head(xs);
  } else {
    return xctLast(tail(xs));
  }
}

/** The integer of an (i N) operand, or nil. */
function xctImm(x) {
  if ((pairp(x) &&
    al_equal(xavAirId(head(x)), "i") &&
    pairp(tail(x)) &&
    al_truthy(xctFixP(nth(1n, x))))) {
    return nth(1n, x);
  } else {
    return null;
  }
}

/** The type name of a (type T) operand, or "i64". */
/** @returns {string} */
function xctTypeOf(x) {
  if ((pairp(x) && al_equal(xavAirId(head(x)), "type") && pairp(tail(x)))) {
    return xavAirTypeStr(nth(1n, x));
  } else {
    return "i64";
  }
}

/**
 * Loaded value for type ty with region taint s and content range flag fx. Signed sub-64-bit loads (i8/i16/i32)
 * sign-extend into 64-bit registers (fx = t, no hz/nn); f32/f64 loads carry arbitrary float bits (no zext/fx).
 */
/** @param {string} ty */
function xctLoaded(ty, s, fx) {
  const w = xctTyWidth(ty);
  if ((al_equal(ty, "val") || al_equal(ty, "ptr"))) {
    return xctMk(s, 0n, 0n, null, null, xctUnkRs(), null);
  } else if ((al_equal(ty, "f32") || al_equal(ty, "f64"))) {
    return xctMk(s, 0n, 0n, null, null, null, null);
  } else if ((al_equal(ty, "i8") || al_equal(ty, "i16") || al_equal(ty, "i32"))) {
    return xctMk(s, 0n, 0n, null, true, null, null);
  } else if ((w < 64n)) {
    return xctZext(xctMk(s, 0n, 0n, null, null, null, null), w);
  } else if ((al_equal(ty, "i64") || al_equal(ty, "u64"))) {
    return xctMk(s, 0n, 0n, null, fx, null, null);
  } else {
    return xctMk(s, 0n, 0n, null, null, null, null);
  }
}

/**
 * Operand forms of a memory op as (base idx scale disp val) following xa_irv_air.aln: l.load* / l.store* are
 * ((type T) base off [val]) with off an immediate or a dynamic SSA offset, l.loadx is ((type T) base idx scale
 * [disp]), l.storex is ((type T) base idx scale [disp] val) and l.store.wb is ([(type val)] base off val).
 */
/** @param {string} op @param {readonly unknown[]} args @returns {readonly unknown[]} */
function xctMemShape(op, args) {
  const typed = (pairp(head(args)) && al_equal(xavAirId(head(head(args))), "type"));
  const rem = ((al_equal(op, "l.store.wb") && (!al_truthy(typed))) ? args : tail(args));
  const n = xavListLen(rem);
  if (al_equal(op, "l.loadx")) {
    return [nth(0n, rem), nth(1n, rem), nth(2n, rem), nth(3n, rem), null];
  } else if (al_equal(op, "l.storex")) {
    return [
      nth(0n, rem),
      nth(1n, rem),
      nth(2n, rem),
      ((n > 4n) ? nth(3n, rem) : null),
      nth(al_wrap((n - 1n)), rem)
    ];
  } else {
    return [nth(0n, rem), null, null, nth(1n, rem), nth(2n, rem)];
  }
}

/** Displacement of a memory operand: 0 when absent, the immediate, or nil for a dynamic offset (unknown position). */
function xctDispOf(x) {
  if ((x === null)) {
    return 0n;
  } else if (al_truthy(xctImm(x))) {
    return xctImm(x);
  } else {
    return null;
  }
}

/** Abstract value of a memory op's dynamic offset/displacement operand (public constant when absent or immediate). */
/** @param {XaiCfgMap} c */
function xctDispAv(c, x) {
  if (((x === null) || al_truthy(xctImm(x)))) {
    return xctConst(0n);
  } else {
    return xctOpnd(c, x);
  }
}

/** Address sink checks shared by loads and stores: secret base, index or dynamic offset leak the address. */
/** @param {XaiCfgMap} c @param {string} op @returns {XaiCfgMap} */
function xctAddrCheck(c, op, base, idx, dav) {
  const c1 = (al_truthy(xctS(base)) ? xctViol(c, (xctWhere(c) + ": secret base address in " + op)) : c);
  const c2 = (
    al_truthy(xctS(idx))
      ? xctViol(c1, (xctWhere(c) + ": secret index in " + op + " (secret table lookup)"))
      : c1
  );
  if (al_truthy(xctS(dav))) {
    return xctViol(c2, (xctWhere(c) + ": secret address offset in " + op + " (secret table lookup)"));
  } else {
    return c2;
  }
}

/** Known fixnum byte scale of l.loadx/l.storex (immediate or fully-known constant SSA value), or nil when dynamic. */
function xctIdxScale(scOp, scav) {
  const ki = xctImm(scOp);
  if ((!(ki === null))) {
    return ki;
  } else if (((!(scav === null)) && al_truthy(xctKnownP(scav)))) {
    return xctKo(scav);
  } else {
    return null;
  }
}

/**
 * True when non-negative index idx (proven by nn0) scaled by byte multiplier sc cannot wrap signed 64-bit arithmetic:
 * scale 0 or 1 never wraps; larger positive scales require a pure scalar with a proven upper bound below 2^63 / sc.
 */
/** @param {boolean} nn0 @returns {boolean} */
function xctScaledIdxNnP(idx, nn0, sc) {
  if (((!al_truthy(nn0)) || (!al_truthy(fixnump(sc))) || (sc < 0n))) {
    return null;
  } else if ((sc <= 1n)) {
    return true;
  } else if ((!al_truthy(xctScalarP(idx)))) {
    return null;
  } else if ((al_truthy(xctHz(idx)) && (sc <= 65536n))) {
    return true;
  } else if ((al_truthy(xctSm(idx)) && (sc <= 32n))) {
    return true;
  } else if ((al_truthy(xctFx(idx)) && (sc <= 8n))) {
    return true;
  } else {
    return null;
  }
}

/** Transfer and sink checks for l.load / l.loadx and their ordered variants. */
/** @param {XaiCfgMap} c @param {string} op @param {readonly unknown[]} dsts @param {readonly unknown[]} args */
function xctEvalLoad(c, op, dsts, args) {
  const sh = xctMemShape(op, args);
  const indexed = al_equal(op, "l.loadx");
  const ty = xctTypeOf(nth(0n, args));
  const base = xctOpnd(c, nth(0n, sh));
  const idx = (al_truthy(indexed) ? xctOpnd(c, nth(1n, sh)) : xctConst(0n));
  const scav = (al_truthy(indexed) ? xctOpnd(c, nth(2n, sh)) : xctConst(1n));
  const dav = xctDispAv(c, nth(3n, sh));
  if ((!(al_truthy(xctAllP([base, idx, scav, dav]))))) {
    return c;
  } else {
    const c2a = xctAddrCheck(c, op, base, idx, dav);
    const c2 = (
      (al_truthy(indexed) && al_truthy(xctS(scav)))
        ? xctViol(c2a, (xctWhere(c2a) + ": secret scale in " + op + " (secret table lookup)"))
        : c2a
    );
    const idxNn = (
      al_truthy(indexed)
        ? xctScaledIdxNnP(idx, xctIdxNnP(c, nth(1n, sh), idx), xctIdxScale(nth(2n, sh), scav))
        : null
    );
    const orel = xctOrelW(xctObjrel(base, xctDispOf(nth(3n, sh)), indexed, idxNn), (al_wrap((xctTyWidth(ty) + 7n)) >> 3n));
    const [s, fx] = xctRgReadWord(c2, xctBaseIds(base), orel, (al_truthy(indexed) ? 0n : (al_wrap((xctTyWidth(ty) + 7n)) >> 3n)));
    const v = xctLoaded(ty, s, fx);
    const fv = (
      (al_truthy(indexed) || (!al_truthy(xctWordTyP(ty))))
        ? null
        : xctFldLoad(c2, xctBaseIds(base), orel, 8n)
    );
    return xctDefDsts(c2, dsts, ((!(fv === null)) ? fv : (((!al_truthy(indexed)) &&
      (al_equal(ty, "i64") || al_equal(ty, "u64")) &&
      al_truthy(xctMetaLoadP(c2, base, orel, 8n))) ? xctMetaAv(v, orel) : v)));
  }
}

/** True for the integer and pointer word types whose loads may read an exact field slot back. */
/** @param {string} ty @returns {boolean} */
function xctWordTyP(ty) {
  return (al_equal(ty, "i64") || (al_equal(ty, "u64") || (al_equal(ty, "val") || al_equal(ty, "ptr"))));
}

/** True when an index operand (or its block-local alias) is proven non-negative by its value or a dominating bounds check. */
/** @param {XaiCfgMap} c @returns {boolean} */
function xctIdxNnP(c, x, idx) {
  const vn = xctVn(c, x);
  return al_or(
    xctNn(idx),
    () => (
      (symbolp(x) && (!(x === null)) && (c.get("facts") ?? null).has(al_str(x)))
        ? true
        : ((!(vn === null)) ? ((c.get("facts") ?? null).has(vn) ? true : xctOffNnP(c, vn)) : null)
    )
  );
}

/** Transfer and sink checks for l.store / l.storex / l.store.wb and ordered variants. */
/** @param {XaiCfgMap} c @param {string} op @param {readonly unknown[]} args */
function xctEvalStore(c, op, args) {
  const sh = xctMemShape(op, args);
  const indexed = al_equal(op, "l.storex");
  const ty = (al_equal(op, "l.store.wb") ? "val" : xctTypeOf(nth(0n, args)));
  const base = xctOpnd(c, nth(0n, sh));
  const idx = (al_truthy(indexed) ? xctOpnd(c, nth(1n, sh)) : xctConst(0n));
  const scav = (al_truthy(indexed) ? xctOpnd(c, nth(2n, sh)) : xctConst(1n));
  const dav = xctDispAv(c, nth(3n, sh));
  const val = ((nth(4n, sh) === null) ? null : xctOpnd(c, nth(4n, sh)));
  if ((nth(4n, sh) === null)) {
    return xctViol(c, (xctWhere(c) + ": malformed " + op + " (no stored value)"));
  } else if ((!(al_truthy(xctAllP([base, idx, scav, dav, val]))))) {
    return c;
  } else {
    const c2a = xctAddrCheck(c, op, base, idx, dav);
    const c2 = (
      (al_truthy(indexed) && al_truthy(xctS(scav)))
        ? xctViol(c2a, (xctWhere(c2a) + ": secret scale in " + op + " (secret table lookup)"))
        : c2a
    );
    const fx = (al_equal(ty, "i64") ? xctFx(val) : null);
    const w = (al_wrap((xctTyWidth(ty) + 7n)) >> 3n);
    const idxNn = (
      al_truthy(indexed)
        ? xctScaledIdxNnP(idx, xctIdxNnP(c, nth(1n, sh), idx), xctIdxScale(nth(2n, sh), scav))
        : null
    );
    const orel = xctOrelW(xctObjrel(base, xctDispOf(nth(3n, sh)), indexed, idxNn), w);
    return xctHeapStore(c2, xctBaseIds(base), orel, ((al_truthy(indexed) || (!al_truthy(xctWordTyP(ty)))) ? 0n : w), val, xctStoreTaint(c2, val), fx);
  }
}

/**
 * True when v is secret or a pointer to anything secret: the taint of the data a store exposes, which the thread
 * control block sinks check (a frame address is public there only as the multi-value marker, xcb-tc-store-check).
 */
/** @param {XaiCfgMap} c @returns {boolean} */
function xctReachTaint(c, v) {
  return ((!(xctS(v) === null)) ? true : ((!(xctRs(v) === null)) ? xctReachSecretP(c, v) : null));
}

/**
 * Taint a store joins into the target regions: xct-reach-taint, or secret for a stack address or a pointer that may
 * reach the thread control block (pointees of stored pointers are not tracked, and a partial, indexed or raw reload
 * drops a frame offset or the "tcb" attribution, after which xor with another pointer re-attributes it, so loads and
 * stores through the reloaded pointer must stay secret; compiled code stores neither into the heap or a global).
 */
/** @param {XaiCfgMap} c @returns {boolean} */
function xctStoreTaint(c, v) {
  return al_or(
    xctReachTaint(c, v),
    () => (
      al_bool((!(xctSo(v) === null))) ||
      (al_bool((!(xctRs(v) === null))) && al_bool(xctRs(v).has("tcb")))
    )
  );
}

/**
 * Shift transfer: 64-bit constants (count reduced mod 64 per AIR/ISA semantics) keep known bits and the
 * block-local shl/sar identity, plus non-wrapping public pure-scalar shl-3 metadata for UB back-propagation.
 * Narrow results can sign-extend, so keep only their taint. Secret variable counts remain sinks.
 */
/** @param {XaiCfgMap} c @param {string} op @param {string} dst @param {readonly unknown[]} args */
function xctEvalShift(c, op, dst, args) {
  const a = xctOpnd(c, nth(0n, args));
  const ki = xctImm(nth(1n, args));
  const k = ((ki === null) ? null : (ki & 63n));
  const cnt = xctOpnd(c, nth(1n, args));
  const narrow = al_bool((xctTyWidth(al_map_get_or((c.get("tys") ?? null), dst, "i64")) < 64n));
  if ((!(al_truthy(xctAllP([a, cnt]))))) {
    return c;
  } else if ((k === null)) {
    const r0 = xctData([a, cnt]);
    const r = (
      ((!al_truthy(narrow)) && al_equal(op, "l.sar") && al_truthy(xctFx(a)))
        ? mapPut(r0, 4n, true)
        : r0
    );
    return xctDef((
      al_truthy(xctS(cnt))
        ? xctViol(c, (xctWhere(c) + ": secret variable shift count in " + op))
        : c
    ), dst, r);
  } else if (al_truthy(narrow)) {
    return xctDef(c, dst, xctData([a, cnt]));
  } else if (al_equal(op, "l.shl")) {
    const x0 = nth(0n, args);
    const c1 = (
      ((k === 3n) && al_truthy(xctFx(a)))
        ? mapPut(c, "cdefs", mapPut((c.get("cdefs") ?? null), ("sh3:" + dst), xctVn(c, x0)))
        : c
    );
    const c2 = (
      ((k === 3n) &&
        symbolp(x0) &&
        (!(x0 === null)) &&
        (!(al_eq(x0, true))) &&
        (!al_truthy(xctS(a))) &&
        al_truthy(xctScalarP(a)) &&
        al_truthy(xctNn(a)) &&
        al_truthy(xctFx(a)))
        ? mapPut(c1, "cdefs", mapPut((c1.get("cdefs") ?? null), ("sh3u:" + dst), [al_str(x0), xctVn(c, x0)]))
        : c1
    );
    return xctDef(c2, dst, xctShlK(a, k));
  } else {
    const src = xctVn(c, nth(0n, args));
    const orig = (
      (al_equal(op, "l.sar") && (k === 3n) && (!(src === null)))
        ? ((c.get("cdefs") ?? null).get(("sh3:" + src)) ?? null)
        : null
    );
    const c1 = ((orig === null) ? c : xctLocAlias(c, dst, orig, true));
    return xctDef(c1, dst, xctShrK(a, k, al_equal(op, "l.sar")));
  }
}

/**
 * Abstract sum a + b for 64-bit pure scalars, non-negative when one operand (or its block-local alias) is non-negative
 * and below a constant (a "ub:" branch fact) and the other is a known constant below 2^16: their sum cannot wrap.
 */
/** @param {XaiCfgMap} c */
function xctAddNn(c, xa, a, xb, b) {
  const r = xctAddsub(a, b, null);
  const ubP = ((x, v) => {
    const vn = xctVn(c, x);
    return (
      al_truthy(xctNn(v))
        ? (
          al_bool((!al_truthy(xctS(v)))) &&
          (
            (
              symbolp(x) &&
              (al_bool((!(x === null))) && al_bool((c.get("facts") ?? null).has(("ub:" + al_str(x)))))
            ) ||
            (al_bool((!(vn === null))) && al_bool((c.get("facts") ?? null).has(("ub:" + vn))))
          )
        )
        : null
    );
  });
  if ((al_truthy(xctScalarP(a)) &&
    al_truthy(xctScalarP(b)) &&
    ((al_truthy(ubP(xa, a)) && al_truthy(xctKnownP(b)) && al_truthy(xctNn(b))) ||
      (al_truthy(ubP(xb, b)) && al_truthy(xctKnownP(a)) && al_truthy(xctNn(a)))))) {
    return xctWithNn(r);
  } else {
    return r;
  }
}

/**
 * Record dst = x + k (k negated for sub, offsets of offsets folded) for a constant k as the identity "root@+k", with
 * "o:root@+k" -> (root . k), so recomputed offsets of one SSA value share facts (both sides wrap identically).
 */
/** @param {XaiCfgMap} c @param {string} dst @param {boolean} subP @returns {XaiCfgMap} */
function xctOffAlias(c, dst, x, y, subP) {
  const k = xctImm(y);
  const vn = xctVn(c, x);
  const o = ((vn === null) ? null : ((c.get("loc") ?? null).get(("o:" + vn)) ?? null));
  const k2 = (
    (k === null)
      ? 0n
      : al_wrap((((o === null) ? 0n : tail(o)) + (al_truthy(subP) ? al_wrap((0n - k)) : k)))
  );
  if (((k === null) || (vn === null) || (k2 > 4294967296n) || (k2 < -4294967296n))) {
    return c;
  } else if ((k2 === 0n)) {
    return xctLocAlias(c, dst, ((o === null) ? vn : head(o)), xctVnLocalP(c, x));
  } else {
    const root = ((o === null) ? vn : head(o));
    const nv = (root + "@+" + al_str(k2));
    const c1 = xctLocAlias(c, dst, nv, xctVnLocalP(c, x));
    return mapPut(c1, "loc", mapPut((c1.get("loc") ?? null), ("o:" + nv), cons(root, k2)));
  }
}

/**
 * True when identity vn = root + k lies between two offsets of root proven non-negative, root + lo and root + hi with
 * lo <= k <= hi: a = root + lo and a + (hi - lo) are both in [0, 2^63) with hi - lo < 2^33, so a + (k - lo) is too.
 */
/** @param {XaiCfgMap} c @param {string} vn @returns {boolean} */
function xctOffNnP(c, vn) {
  const loc = (c.get("loc") ?? null);
  const o = (loc.get(("o:" + vn)) ?? null);
  const root = ((o === null) ? vn : head(o));
  const k = ((o === null) ? 0n : tail(o));
  const lh = xavListFold(
    ((acc, fk) => {
      const fv = al_map_get_or(loc, fk, fk);
      const fo = (loc.get(("o:" + fv)) ?? null);
      const kk = ((!(fo === null)) ? (al_equal(head(fo), root) ? tail(fo) : null) : (al_equal(fv, root) ? 0n : null));
      if ((kk === null)) {
        return acc;
      } else {
        return [al_or(head(acc), () => al_bool((kk <= k))), al_or(nth(1n, acc), () => al_bool((kk >= k)))];
      }
    }),
    [null, null],
    mapKeys((c.get("facts") ?? null))
  );
  return (al_truthy(head(lh)) ? nth(1n, lh) : null);
}

/**
 * Binary arithmetic/logic transfer (add, sub, mul, and, or, xor; divisions and dynamic rotr32 counts are sinks on secrets).
 * Sub-64-bit integer results wrap and sign-extend to destination width, so fail closed on narrow widths.
 */
/** @param {XaiCfgMap} c @param {string} op @param {string} dst @param {readonly unknown[]} args */
function xctEvalBinop(c, op, dst, args) {
  const a = xctOpnd(c, nth(0n, args));
  const b = xctOpnd(c, nth(1n, args));
  const narrow = al_bool((xctTyWidth(al_map_get_or((c.get("tys") ?? null), dst, "i64")) < 64n));
  if ((!(al_truthy(xctAllP([a, b]))))) {
    return c;
  } else if ((al_equal(op, "l.add") || al_equal(op, "l.ptr.add"))) {
    if (al_truthy(narrow)) {
      return xctDef(c, dst, xctData([a, b]));
    } else {
      return xctDef(xctOffAlias(c, dst, nth(0n, args), nth(1n, args), null), dst, xctAddNn(c, nth(0n, args), a, nth(1n, args), b));
    }
  } else if (al_equal(op, "l.sub")) {
    if (al_truthy(narrow)) {
      return xctDef(c, dst, xctData([a, b]));
    } else {
      return xctDef(xctOffAlias(c, dst, nth(0n, args), nth(1n, args), true), dst, xctAddsub(a, b, true));
    }
  } else if (al_equal(op, "l.mul")) {
    return xctDef(c, dst, (al_truthy(narrow) ? xctData([a, b]) : xctMul(a, b)));
  } else if (al_equal(op, "l.and")) {
    if (al_truthy(narrow)) {
      return xctDef(c, dst, xctData([a, b]));
    } else {
      return xctDef((
        (symbolp(nth(0n, args)) &&
          (!(nth(0n, args) === null)) &&
          al_truthy(xctKnownP(b)) &&
          (xctKo(b) === 7n))
          ? mapPut(c, "cdefs", mapPut((c.get("cdefs") ?? null), ("t7:" + dst), al_str(nth(0n, args))))
          : c
      ), dst, xctAnd(a, b));
    }
  } else if (al_equal(op, "l.or")) {
    return xctDef(c, dst, (al_truthy(narrow) ? xctData([a, b]) : xctOr(a, b)));
  } else if (al_equal(op, "l.xor")) {
    return xctDef(c, dst, (al_truthy(narrow) ? xctData([a, b]) : xctXor(a, b)));
  } else if ((al_equal(op, "l.rotr32") && (xctImm(nth(1n, args)) === null) && al_truthy(xctS(b)))) {
    return xctDef(xctViol(c, (xctWhere(c) + ": secret variable shift count in " + op)), dst, xctData([a, b]));
  } else if ((al_equal(op, "l.sdiv") ||
    al_equal(op, "l.udiv") ||
    al_equal(op, "l.srem") ||
    al_equal(op, "l.urem"))) {
    return xctDef((
      (al_truthy(xctS(a)) || al_truthy(xctS(b)))
        ? xctViol(c, (xctWhere(c) + ": secret operand to variable-latency " + op))
        : c
    ), dst, xctData([a, b]));
  } else {
    return xctDef(c, dst, xctData([a, b]));
  }
}

/** Comparison transfer with block-local identity (the fixnum range check (sar (shl x 3) 3) == x is decided). */
/** @param {XaiCfgMap} c @param {string} op @param {string} dst @param {readonly unknown[]} args */
function xctEvalCmp(c, op, dst, args) {
  const a = xctOpnd(c, nth(0n, args));
  const b = xctOpnd(c, nth(1n, args));
  const va = xctVn(c, nth(0n, args));
  const vb = xctVn(c, nth(1n, args));
  if ((!(al_truthy(xctAllP([a, b]))))) {
    return c;
  } else {
    const same = (al_bool((!(va === null))) && al_equal(va, vb));
    const c1 = (
      (symbolp(nth(0n, args)) && (!(nth(0n, args) === null)))
        ? mapPut(c, "cdefs", mapPut((c.get("cdefs") ?? null), dst, [al_sub(op, 2n, al_len(op)), al_str(nth(0n, args)), b, va, a]))
        : c
    );
    return xctDef(c1, dst, xctBoolAv(xctCmpDecide(al_sub(op, 2n, al_len(op)), a, b, same), a, b));
  }
}

/**
 * Copy-like and conversion transfers (val.bits, fix.word, refine, addr, bitcast, tag, zext/sext/trunc, unary ops).
 * Sub-64-bit l.trunc, narrow l.not, narrow l.bitcast, and non-widening narrow l.zext sign-extend, so fail closed.
 * l.fix.word without tag0 lowers to and -8 (clearing low 3 bits without aliasing), and l.tag lowers as p + tg.
 */
/** @param {XaiCfgMap} c @param {string} op @param {string} dst @param {readonly unknown[]} args */
function xctEvalUnop(c, op, dst, args, cls) {
  if ((args === null)) {
    return xctViol(c, (xctWhere(c) + ": malformed " + op + " (no operand)"));
  } else {
    const lastP = (
      al_equal(op, "l.zext") ||
      (al_equal(op, "l.sext") || (al_equal(op, "l.trunc") || al_equal(op, "l.bitcast")))
    );
    const srcOp = (al_truthy(lastP) ? xctLast(args) : head(args));
    const a = xctOpnd(c, srcOp);
    const dty = al_map_get_or((c.get("tys") ?? null), dst, "i64");
    const dw = xctTyWidth(dty);
    const narrow = al_bool((dw < 64n));
    if ((a === null)) {
      return c;
    } else if ((al_equal(op, "l.val.bits") ||
      al_equal(op, "h.refine") ||
      al_equal(op, "l.i64.to.ptr") ||
      al_equal(op, "l.ptr.to.i64"))) {
      return xctDef(xctLocAlias(c, dst, xctVn(c, srcOp), xctVnLocalP(c, srcOp)), dst, a);
    } else if (al_equal(op, "l.fix.word")) {
      if ((al_truthy(xctFixnumP(a)) || al_truthy(xavAirClausesHasAttrP(cls, "tag0")))) {
        return xctDef(xctLocAlias(c, dst, xctVn(c, srcOp), xctVnLocalP(c, srcOp)), dst, a);
      } else {
        const pa = xctPo(a);
        const npo = ((numberp(pa) && (pa >= 0n)) ? al_wrap((pa - (pa & 7n))) : null);
        const r = xctMk(xctS(a), (xctKz(a) | 7n), (xctKo(a) & 65528n), xctHz(a), xctFx(a), xctMemRs(a), null);
        return xctDef(c, dst, xctWithPo((al_truthy(xctNn(a)) ? xctWithNn(r) : r), npo));
      }
    } else if (al_equal(op, "l.addr")) {
      const pa = xctPo(a);
      const npo = ((numberp(pa) && (pa >= 0n)) ? al_wrap((pa - (pa & 7n))) : null);
      const r = xctMk(xctS(a), (xctKz(a) | 7n), (xctKo(a) & 65528n), xctHz(a), xctFx(a), xctMemRs(a), null);
      return xctDef(c, dst, xctWithPo((al_truthy(xctNn(a)) ? xctWithNn(r) : r), npo));
    } else if (al_equal(op, "l.bitcast")) {
      const tw = ((pairp(tail(args)) && pairp(head(args))) ? xctTyWidth(xctTypeOf(head(args))) : 64n);
      if ((al_truthy(narrow) || (tw < 64n) || al_equal(dty, "f64") || al_equal(dty, "f32"))) {
        return xctDef(c, dst, xctData([a]));
      } else {
        return xctDef(xctLocAlias(c, dst, xctVn(c, srcOp), xctVnLocalP(c, srcOp)), dst, a);
      }
    } else if (al_equal(op, "l.tag")) {
      const tg = ((xavListLen(args) === 2n) ? xctImm(nth(1n, args)) : null);
      if (((tg === null) || (tg < 1n) || (tg > 6n))) {
        return xctDef(xctViol(c, (xctWhere(c) + ": invalid l.tag immediate (expected tag in 1..6, fail closed)")), dst, xctTop());
      } else if (((xctKz(a) & 7n) === 7n)) {
        return xctDef(c, dst, xctWithPo(xctMk(xctS(a), ((xctKz(a) & 65528n) | (tg ^ 7n)), ((xctKo(a) & 65528n) | tg), xctHz(a), null, xctMemRs(a), null), xctPoAdd(xctPo(a), tg)));
      } else {
        const r = xctAddsub(a, xctConst(tg), null);
        return xctDef(c, dst, xctWithRs(r, xctMemRs(r), null));
      }
    } else if (al_equal(op, "l.zext")) {
      const sw = xctTyWidth(al_map_get_or((c.get("tys") ?? null), al_str(srcOp), "i64"));
      return xctDef(c, dst, ((al_truthy(narrow) && (sw >= dw)) ? xctData([a]) : xctZext(a, sw)));
    } else if (al_equal(op, "l.trunc")) {
      return xctDef(c, dst, xctData([a]));
    } else if (al_equal(op, "l.not")) {
      return xctDef(c, dst, (al_truthy(narrow) ? xctData([a]) : xctNot(a)));
    } else {
      return xctDef(c, dst, xctData([a]));
    }
  }
}

/** l.select is the constant-time conditional move: the result joins both arms and the condition taint. */
/** @param {XaiCfgMap} c @param {string} dst @param {readonly unknown[]} args */
function xctEvalSelect(c, dst, args) {
  const cc = xctOpnd(c, nth(0n, args));
  const a = xctOpnd(c, nth(1n, args));
  const b = xctOpnd(c, nth(2n, args));
  if ((!(al_truthy(xctAllP([cc, a, b]))))) {
    return c;
  } else if ((xctB1Decide(cc) === 1n)) {
    return xctDef(c, dst, a);
  } else if ((xctB1Decide(cc) === 0n)) {
    return xctDef(c, dst, b);
  } else {
    const j = xctJoin(a, b);
    return xctDef(c, dst, xctWithS(j, al_or(xctS(j), () => xctS(cc))));
  }
}

/**
 * Allocation transfer: a public size gives a fresh region per site (header taint joined region-wide and into slot 0);
 * a secret size is a sink.
 */
/** @param {XaiCfgMap} c @param {string} op @param {string} dst @param {readonly unknown[]} args */
function xctEvalAlloc(c, op, dst, args) {
  const sz = xctOpnd(c, nth(0n, args));
  const site = ((c.get("fn") ?? null) + "@" + dst);
  if ((sz === null)) {
    return c;
  } else {
    const c1 = (al_truthy(xctS(sz)) ? xctViol(c, (xctWhere(c) + ": secret allocation size in " + op)) : c);
    if (al_equal(op, "l.alloc.fill")) {
      return xctEvalAllocFill(c1, dst, site, args);
    } else {
      const hdr = xctOpnd(c1, nth(1n, args));
      if ((hdr === null)) {
        return c1;
      } else {
        return xctDef(xctFldPut(xctFldInit(xctRgPut(c1, site, xctStoreTaint(c1, hdr), null, null, "obj"), site, new Map()), site, 0n, hdr), dst, xctWithPo(xctMk(null, 7n, 0n, null, null, mapPut(new Map(), site, true), null), 0n));
      }
    }
  }
}

/** l.alloc.fill N HDR v: the header word carries HDR's taint and every content word holds v. */
/** @param {XaiCfgMap} c @param {string} dst @param {string} site @param {readonly unknown[]} args @returns {XaiCfgMap} */
function xctEvalAllocFill(c, dst, site, args) {
  const hdr = xctOpnd(c, nth(1n, args));
  const v = xctOpnd(c, nth(2n, args));
  if ((!(al_truthy(xctAllP([hdr, v]))))) {
    return c;
  } else {
    return xctDef(xctRgPut(c, site, xctS(hdr), xctStoreTaint(c, v), null, "obj"), dst, xctWithPo(xctMk(null, 7n, 0n, null, null, mapPut(new Map(), site, true), null), 0n));
  }
}

/** Floating-point and conversion ops: data flow on public operands, a sink on secret ones (variable latency). */
/** @param {XaiCfgMap} c @param {string} op @param {readonly unknown[]} dsts @param {readonly unknown[]} args */
function xctEvalFloat(c, op, dsts, args) {
  const avs = xctOpnds(c, xavListFold(
    ((acc, x) => {
      if ((pairp(x) && al_equal(xavAirId(head(x)), "type"))) {
        return acc;
      } else {
        return cons(x, acc);
      }
    }),
    null,
    args
  ));
  if ((!al_truthy(xctAllP(avs)))) {
    return c;
  } else {
    const r = xctData(avs);
    return xctDefDsts((
      al_truthy(xctS(r))
        ? xctViol(c, (xctWhere(c) + ": secret operand to floating-point " + op))
        : c
    ), dsts, r);
  }
}

/** Op-name predicates used by the instruction dispatcher. */
/** @param {string} op @returns {boolean} */
function xctLoadOpP(op) {
  return (
    al_equal(op, "l.load") ||
    (
      al_equal(op, "l.loadx") ||
      (
        al_equal(op, "l.load.imm") ||
        (al_equal(op, "l.load.vol") || (al_equal(op, "l.load.acq") || al_equal(op, "l.load.sc")))
      )
    )
  );
}

/** Store ops handled by xct-eval-store. */
/** @param {string} op @returns {boolean} */
function xctStoreOpP(op) {
  return (
    al_equal(op, "l.store") ||
    (
      al_equal(op, "l.storex") ||
      (al_equal(op, "l.store.wb") || (al_equal(op, "l.store.rel") || al_equal(op, "l.store.sc")))
    )
  );
}

/** Comparison ops handled by xct-eval-cmp. */
/** @param {string} op @returns {boolean} */
function xctCmpOpP(op) {
  return (
    al_equal(op, "l.eq") ||
    (
      al_equal(op, "l.ne") ||
      (
        al_equal(op, "l.lt") ||
        (
          al_equal(op, "l.le") ||
          (
            al_equal(op, "l.gt") ||
            (
              al_equal(op, "l.ge") ||
              (
                al_equal(op, "l.ult") ||
                (al_equal(op, "l.ule") || (al_equal(op, "l.ugt") || al_equal(op, "l.uge")))
              )
            )
          )
        )
      )
    )
  );
}

/** Floating-point ops handled by xct-eval-float. */
/** @param {string} op @returns {boolean} */
function xctFloatOpP(op) {
  return (
    al_equal(op, "l.fadd") ||
    (
      al_equal(op, "l.fsub") ||
      (
        al_equal(op, "l.fmul") ||
        (
          al_equal(op, "l.fdiv") ||
          (
            al_equal(op, "l.fsqrt") ||
            (
              al_equal(op, "l.ffloor") ||
              (
                al_equal(op, "l.fceil") ||
                (
                  al_equal(op, "l.ftrunc") ||
                  (
                    al_equal(op, "l.fma") ||
                    (
                      al_equal(op, "l.fmsub") ||
                      (
                        al_equal(op, "l.fmin") ||
                        (
                          al_equal(op, "l.fmax") ||
                          (
                            al_equal(op, "l.fcmp") ||
                            (
                              al_equal(op, "l.cvt.i64.f64") ||
                              (
                                al_equal(op, "l.cvt.f64.i64") ||
                                (al_equal(op, "l.cvt.f32.f64") || al_equal(op, "l.cvt.f64.f32"))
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

/** Data-flow-only unary ops handled by xct-eval-unop. */
/** @param {string} op @returns {boolean} */
function xctUnopP(op) {
  return (
    al_equal(op, "l.val.bits") ||
    (
      al_equal(op, "l.fix.word") ||
      (
        al_equal(op, "h.refine") ||
        (
          al_equal(op, "l.addr") ||
          (
            al_equal(op, "l.bitcast") ||
            (
              al_equal(op, "l.i64.to.ptr") ||
              (
                al_equal(op, "l.ptr.to.i64") ||
                (
                  al_equal(op, "l.tag") ||
                  (
                    al_equal(op, "l.zext") ||
                    (
                      al_equal(op, "l.sext") ||
                      (
                        al_equal(op, "l.trunc") ||
                        (
                          al_equal(op, "l.not") ||
                          (
                            al_equal(op, "l.neg") ||
                            (
                              al_equal(op, "l.popcnt") ||
                              (al_equal(op, "l.clz") || (al_equal(op, "l.ctz") || al_equal(op, "l.bswap")))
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

/** Binary ops handled by xct-eval-binop. */
/** @param {string} op @returns {boolean} */
function xctBinopP(op) {
  return (
    al_equal(op, "l.add") ||
    (
      al_equal(op, "l.sub") ||
      (
        al_equal(op, "l.mul") ||
        (
          al_equal(op, "l.and") ||
          (
            al_equal(op, "l.or") ||
            (
              al_equal(op, "l.xor") ||
              (
                al_equal(op, "l.sdiv") ||
                (
                  al_equal(op, "l.udiv") ||
                  (
                    al_equal(op, "l.srem") ||
                    (
                      al_equal(op, "l.urem") ||
                      (
                        al_equal(op, "l.mulh") ||
                        (
                          al_equal(op, "l.umulh") ||
                          (
                            al_equal(op, "l.rotr32") ||
                            (
                              al_equal(op, "l.ptr.add") ||
                              (
                                al_equal(op, "l.add.ovf") ||
                                (
                                  al_equal(op, "l.sub.ovf") ||
                                  (al_equal(op, "l.mul.ovf") || (al_equal(op, "l.add.c") || al_equal(op, "l.sub.c")))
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

/**
 * h.const transfer: a fixnum literal n is the public tagged word 8n (a public tagged fixnum with unknown high bits
 * when 8n leaves the 61-bit range), a BigInt literal is a public pointer of unknown tag, and data/symbols/t/nil are
 * public pointers into constant data.
 */
/** @param {XaiCfgMap} c @param {string} dst @param {readonly unknown[]} args */
function xctEvalHconst(c, dst, args) {
  const x = head(args);
  return xctDef(c, dst, ((pairp(x) && al_equal(xavAirId(head(x)), "i")) ? xctHconstInt(nth(1n, x)) : ((pairp(x) && al_equal(xavAirId(head(x)), "str")) ? xctPtrAv("cstr", "str") : xctPtrAv("const", "obj"))));
}

/** Abstract value of the h.const integer literal n (the tagged word 8n of a fixnum, else a BigInt pointer). */
function xctHconstInt(n) {
  if ((!al_truthy(xctFixP(n)))) {
    return xctPtrAv("const", "obj");
  } else if (al_truthy(xctFixP((n * 8n)))) {
    return xctConst((n * 8n));
  } else {
    return xctMk(null, 7n, 0n, null, null, null, null);
  }
}

/** Evaluate one parsed AIR-L instruction (list dsts op args clauses); unmodeled ops fail closed. */
/** @param {XaiCfgMap} c @returns {XaiCfgMap} */
function xctEvalInst(c, ins) {
  const dsts = nth(0n, ins);
  const op = nth(1n, ins);
  const args = nth(2n, ins);
  const dst = ((dsts === null) ? "" : head(head(dsts)));
  const c_2 = ((dsts === null) ? c : mapPut(c, "tys", mapPut((c.get("tys") ?? null), dst, tail(head(dsts)))));
  if (al_equal(op, "h.const")) {
    return xctEvalHconst(c_2, dst, args);
  } else if (al_truthy(xctLoadOpP(op))) {
    return xctEvalLoad(c_2, op, dsts, args);
  } else if (al_truthy(xctStoreOpP(op))) {
    return xctEvalStore(c_2, op, args);
  } else if ((al_equal(op, "l.shl") || al_equal(op, "l.shr") || al_equal(op, "l.sar"))) {
    return xctEvalShift(c_2, op, dst, args);
  } else if (al_truthy(xctBinopP(op))) {
    if ((xavListLen(dsts) > 1n)) {
      return xctEvalMulti(c_2, op, dsts, args);
    } else {
      return xctEvalBinop(c_2, op, dst, args);
    }
  } else if (al_truthy(xctCmpOpP(op))) {
    return xctEvalCmp(c_2, op, dst, args);
  } else if (al_truthy(xctUnopP(op))) {
    return xctEvalUnop(c_2, op, dst, args, nth(3n, ins));
  } else if (al_equal(op, "l.select")) {
    return xctEvalSelect(c_2, dst, args);
  } else if ((al_equal(op, "l.alloc") || al_equal(op, "l.alloc.fill"))) {
    return xctEvalAlloc(c_2, op, dst, args);
  } else if (al_equal(op, "l.alloca")) {
    return xctEvalAlloca(c_2, dst, args);
  } else if (al_equal(op, "v.load")) {
    return xctEvalVload(c_2, dsts, args);
  } else if (al_equal(op, "v.store")) {
    return xctEvalVstore(c_2, args);
  } else if (al_equal(op, "call.ext.raw")) {
    return xctEvalExtRaw(c_2, dsts, args);
  } else if (al_truthy(xctFloatOpP(op))) {
    return xctEvalFloat(c_2, op, dsts, args);
  } else if (al_equal(op, "l.tc.load")) {
    return xctDefDsts(c_2, dsts, (al_truthy((c_2.get("unkst") ?? null)) ? xctTop() : xctPub()));
  } else if ((al_equal(op, "l.cycles") || al_equal(op, "l.cpu.has"))) {
    return xctDefDsts(c_2, dsts, xctPub());
  } else if ((al_equal(op, "l.fence") || al_equal(op, "l.spin-hint"))) {
    return c_2;
  } else if (al_equal(op, "l.tc.store")) {
    return xctEvalTcstore(c_2, args);
  } else if ((al_equal(op, "l.memcpy") || al_equal(op, "l.memset"))) {
    return xctEvalMem(c_2, op, args);
  } else if (al_equal(op, "l.sym.addr")) {
    return xctDef(c_2, dst, xctPtrAv(("g:" + al_str(xctSymName(head(args)))), "obj"));
  } else if ((al_equal(op, "call") || al_equal(op, "call.rt"))) {
    return xctEvalCall(c_2, op, dsts, args);
  } else {
    return xctViol(c_2, (xctWhere(c_2) + ": unmodeled AIR-L opcode " + op + " (fail closed)"));
  }
}

/** True when multiplying signed 61-bit fixnum a by small non-negative constant b (0..8) cannot overflow signed i64. */
/** @returns {boolean} */
function xctFixMulNoOvfP(a, b) {
  return (
    al_truthy(xctFx(a))
      ? (al_truthy(xctKnownP(b)) ? (al_bool((xctKo(b) >= 0n)) && al_bool((xctKo(b) <= 8n))) : null)
      : null
  );
}

/**
 * Multi-destination arithmetic (overflow/carry pairs): l.mul.ovf of a proven fixnum by 0..8 cannot overflow signed i64
 * (the RT-4 i64-vec lane tag check `l.mul.ovf lane 8`), so its overflow flag is public 0; other pairs join taint.
 */
/** @param {XaiCfgMap} c @param {string} op @param {readonly unknown[]} dsts @param {readonly unknown[]} args */
function xctEvalMulti(c, op, dsts, args) {
  const avs = xctOpnds(c, args);
  if ((!al_truthy(xctAllP(avs)))) {
    return c;
  } else if ((al_equal(op, "l.mul.ovf") &&
    (xavListLen(dsts) === 2n) &&
    (xavListLen(avs) === 2n) &&
    (al_truthy(xctFixMulNoOvfP(nth(0n, avs), nth(1n, avs))) ||
      al_truthy(xctFixMulNoOvfP(nth(1n, avs), nth(0n, avs)))))) {
    const a = nth(0n, avs);
    const b = nth(1n, avs);
    const prod = ((al_truthy(xctKnownP(b)) && (xctKo(b) === 8n)) ? xctShlK(a, 3n) : ((al_truthy(xctKnownP(a)) && (xctKo(a) === 8n)) ? xctShlK(b, 3n) : xctMul(a, b)));
    const c1 = xctDef(c, head(nth(0n, dsts)), prod);
    return xctDef(c1, head(nth(1n, dsts)), xctConst(0n));
  } else {
    return xctDefDsts(c, dsts, xctData(avs));
  }
}

/** A secret store (or pointer to secret data) into the thread control block would make later runtime decisions secret: fail closed. */
/** @param {XaiCfgMap} c @param {readonly unknown[]} args */
function xctEvalTcstore(c, args) {
  const v = xctOpnd(c, xctLast(args));
  if (((!(v === null)) && al_truthy(xctStoreTaint(c, v)))) {
    return xctViol(c, (xctWhere(c) + ": secret store into the thread control block"));
  } else {
    return c;
  }
}

/** memcpy/memset: a secret length or pointer is a sink; contents flow into the destination regions. */
/** @param {XaiCfgMap} c @param {string} op @param {readonly unknown[]} args */
function xctEvalMem(c, op, args) {
  const d = xctOpnd(c, nth(0n, args));
  const sv = xctOpnd(c, nth(1n, args));
  const n = xctOpnd(c, nth(2n, args));
  if ((!(al_truthy(xctAllP([d, sv, n]))))) {
    return c;
  } else {
    const c1 = (
      (al_truthy(xctS(d)) || al_truthy(xctS(n)) || (al_equal(op, "l.memcpy") && al_truthy(xctS(sv))))
        ? xctViol(c, (xctWhere(c) + ": secret pointer or length in " + op))
        : c
    );
    const s = (
      al_equal(op, "l.memcpy")
        ? (() => {
          const [rs, rfx] = xctRgReadLoop(c1, xctBaseIds(sv), null, null, true);
          return rs;
        })()
        : xctS(sv)
    );
    return xctRgWriteLoop(c1, xctBaseIds(d), null, s, null);
  }
}

/** Name string of a (sym NAME) operand, or nil. */
function xctSymName(x) {
  if ((pairp(x) && al_equal(xavAirId(head(x)), "sym") && pairp(tail(x)))) {
    return xavAirId(nth(1n, x));
  } else {
    return null;
  }
}

/** Call transfer: module functions are analyzed in context, runtime helpers use audited summaries; returns c. */
/** @param {XaiCfgMap} c @param {string} op @param {readonly unknown[]} dsts @param {readonly unknown[]} args */
function xctEvalCall(c, op, dsts, args) {
  const [c2, r] = xctDoCall(c, op, args, ((dsts === null) ? "" : head(head(dsts))));
  return xctDefDsts(c2, dsts, r);
}

/**
 * Shared call logic for call/call.rt/tailcall/tailcall.rt: (values c result) with result nil when it never returns.
 * A helper without a CT summary may still write public values through any pointer it reaches (an argument, or one
 * stored in memory, such as `rt_b_vec_set`), so it drops every field slot: no exact slot value outlives the call.
 */
/** @param {XaiCfgMap} c @param {string} op @param {readonly unknown[]} args @param {string} dst */
function xctDoCall(c, op, args, dst) {
  const name = xctSymName(head(args));
  const avs = xctOpnds(c, tail(args));
  const where = xctWhere(c);
  if ((!al_truthy(xctAllP(avs)))) {
    return [c, null];
  } else if ((name === null)) {
    return [xctViol(c, (where + ": indirect call (unaudited control transfer)")), xctTop()];
  } else if (((al_equal(op, "call") ||
      al_equal(op, "tailcall") ||
      (al_truthy((c.get("rt-mode") ?? null)) &&
        (al_equal(op, "call.rt") || al_equal(op, "tailcall.rt")))) &&
    (c.get("fns") ?? null).has(name))) {
    return xctCallFn(c, name, avs);
  } else if (al_equal(name, "rt_x64_wr_slow")) {
    return [xctViol(c, (where + ": direct AIR call to MIR-only private leaf rt_x64_wr_slow (fail closed)")), xctTop()];
  } else {
    const [c2, r, handled] = xctRtApply(c, name, avs, ((c.get("fn") ?? null) + "@" + dst), where);
    if (al_truthy(handled)) {
      return [c2, r];
    } else if (al_truthy(xavListAnyP(
      ((v) => {
        return xctReachSecretP(c2, v);
      }),
      avs
    ))) {
      return [xctViol(c2, (where + ": call to non-CT-summarized function " + name + " with secret input")), r];
    } else {
      return [xavListFold(
        ((acc, id) => {
          return xctFldKill(acc, id);
        }),
        c2,
        mapKeys((c2.get("fld") ?? null))
      ), r];
    }
  }
}

/**
 * Bind block parameters of bname to the edge arguments and mark the block reached (skipped while an argument is
 * not yet computed). A branch fact about a target parameter (a loop header testing its own parameter) describes the
 * value being replaced, so it is dropped: only xct-param-nn, judged on the outgoing argument, reaches the parameter.
 */
/** @param {XaiCfgMap} c @param {string} bname @param {readonly unknown[]} argforms @param {readonly unknown[]} extra @returns {XaiCfgMap} */
function xctEdge(c, bname, argforms, extra) {
  const b = ((al_at((c.get("pf") ?? null), 3n)).get(bname) ?? null);
  const avs = xctOpnds(c, argforms);
  if ((b === null)) {
    return xctViol(c, (xctWhere(c) + ": edge to unknown block " + bname));
  } else if ((!al_truthy(xctAllP(avs)))) {
    return c;
  } else if ((!(xavListLen(avs) === xavListLen(al_at(b, 1n))))) {
    return xctViol(c, (xctWhere(c) + ": block argument count mismatch for " + bname));
  } else {
    const ps = xavListFold(
      ((acc, p) => {
        return mapPut(acc, p, true);
      }),
      new Map(),
      al_at(b, 1n)
    );
    const cx = mapPut(c, "facts", xavListFold(
      ((acc, n) => {
        return mapPut(acc, n, true);
      }),
      (c.get("facts") ?? null),
      extra
    ));
    const nn = xctParamNn(cx, al_at(b, 1n), argforms, avs, null);
    const ex = xavListFold(
      ((acc, k) => {
        if (al_truthy(xctFactRedefP(ps, k))) {
          return acc;
        } else {
          return cons(k, acc);
        }
      }),
      null,
      extra
    );
    const c1 = xctBindParams(xctEdgeFacts(c, bname, append(ex, nn), ps), al_at(b, 1n), avs);
    const reach = (c1.get("reach") ?? null);
    if (reach.has(bname)) {
      return c1;
    } else {
      return mapPut(mapPut(c1, "reach", mapPut(reach, bname, true)), "chg", true);
    }
  }
}

/** Target parameters whose edge argument is proven non-negative (by value, fact or bracketing offsets). */
/** @param {XaiCfgMap} c @param {readonly unknown[]} ps @param {readonly unknown[]} args @param {readonly unknown[]} avs @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xctParamNn(c, ps, args, avs, acc) {
  if (((ps === null) || (args === null))) {
    return acc;
  } else {
    return xctParamNn(c, tail(ps), tail(args), tail(avs), (al_truthy(xctIdxNnP(c, head(args), head(avs))) ? cons(head(ps), acc) : acc));
  }
}

/**
 * Flow the current block's non-negativity facts, minus facts about the target's parameters ps (they are rebound), plus
 * the edge's extra facts into target bname: the target's entry facts are the intersection over all incoming edges
 * (absent = not yet reached).
 */
/** @param {XaiCfgMap} c @param {string} bname @param {readonly unknown[]} extra @param {XctAmap} ps @returns {XaiCfgMap} */
function xctEdgeFacts(c, bname, extra, ps) {
  const kept = xavListFold(
    ((acc, k) => {
      if (al_truthy(xctFactRedefP(ps, k))) {
        return acc;
      } else {
        return mapPut(acc, k, true);
      }
    }),
    new Map(),
    mapKeys((c.get("facts") ?? null))
  );
  const out = xavListFold(
    ((acc, n) => {
      return mapPut(acc, n, true);
    }),
    kept,
    extra
  );
  const old = ((c.get("bfacts") ?? null).get(bname) ?? null);
  const nf = (
    (old === null)
      ? out
      : xavListFold(
        ((acc, k) => {
          if (out.has(k)) {
            return mapPut(acc, k, true);
          } else {
            return acc;
          }
        }),
        new Map(),
        mapKeys(old)
      )
  );
  if (((!(old === null)) && (xavListLen(mapKeys(old)) === xavListLen(mapKeys(nf))))) {
    return c;
  } else {
    return mapPut(mapPut(c, "bfacts", mapPut((c.get("bfacts") ?? null), bname, nf)), "chg", true);
  }
}

/** Join each argument into its block parameter. */
/** @param {XaiCfgMap} c @param {readonly unknown[]} ps @param {readonly unknown[]} avs @returns {XaiCfgMap} */
function xctBindParams(c, ps, avs) {
  if ((ps === null)) {
    return c;
  } else {
    return xctBindParams(xctDef(c, head(ps), head(avs)), tail(ps), tail(avs));
  }
}

/**
 * True when block bname only materializes constants and returns them (directly or via jumps, depth-bounded):
 * a secret branch into such tails only selects the declassified return value.
 */
/** @param {XaiCfgMap} c @param {string} bname @param {bigint} depth @returns {boolean} */
function xctResultTailP(c, bname, depth) {
  const b = ((al_at((c.get("pf") ?? null), 3n)).get(bname) ?? null);
  return (
    (!(b === null))
      ? (
        (depth < 4n)
          ? (
            al_truthy(xavListAllP(
              ((ins) => {
                return al_equal(nth(1n, ins), "h.const");
              }),
              al_at(b, 2n)
            ))
              ? (() => {
                const tm = al_at(b, 3n);
                if (al_equal(nth(1n, tm), "ret")) {
                  return true;
                } else if (al_equal(nth(1n, tm), "jump")) {
                  return xctResultTailP(c, xavAirId(head(nth(2n, tm))), al_wrap((depth + 1n)));
                } else {
                  return null;
                }
              })()
              : null
          )
          : null
      )
      : null
  );
}

/**
 * br terminator: a known condition prunes the dead edge; an unknown secret condition is a sink unless the function's
 * result is declassified and both targets are pure result-selection tails.
 */
/** @param {XaiCfgMap} c @param {readonly unknown[]} args @returns {XaiCfgMap} */
function xctEvalBr(c, args) {
  const cv = xctOpnd(c, nth(0n, args));
  const [ok1, r1, e1] = xavAirParseBlkRef(nth(1n, args));
  const [ok2, r2, e2] = xavAirParseBlkRef(nth(2n, args));
  if (((ok1 === null) || (ok2 === null))) {
    return xctViol(c, (xctWhere(c) + ": malformed br"));
  } else if ((cv === null)) {
    return c;
  } else {
    const d = xctB1Decide(cv);
    const sel = (
      al_truthy(xctDeclassP(c, (c.get("fn") ?? null)))
        ? (al_truthy(xctResultTailP(c, head(r1), 0n)) ? xctResultTailP(c, head(r2), 0n) : null)
        : null
    );
    const c1 = (
      ((d < 0n) && al_truthy(xctS(cv)) && (!al_truthy(sel)))
        ? xctViol(c, (xctWhere(c) + ": secret branch condition (br " + al_str(nth(0n, args)) + ")"))
        : c
    );
    const fs = xctBrFacts(c, nth(0n, args));
    const c2 = ((d === 0n) ? c1 : xctEdge(c1, head(r1), tail(r1), head(fs)));
    if ((d === 1n)) {
      return c2;
    } else {
      return xctEdge(c2, head(r2), tail(r2), tail(fs));
    }
  }
}

/**
 * Extra "ub:" facts back-propagated from a block-local non-wrapping 64-bit shift y = x << 3 when y <= K < 2^16:
 * 0 <= x < 2^60 implies 0 <= 8*x = y < 2^16, so 0 <= x < 2^13 < 2^16.
 */
/** @param {XaiCfgMap} c @param {string} nm @returns {readonly unknown[]} */
function xctSh3UbFacts(c, nm, va) {
  const cdefs = (c.get("cdefs") ?? null);
  const sh = al_or(
    (cdefs.get(("sh3u:" + nm)) ?? null),
    () => ((va === null) ? null : (cdefs.get(("sh3u:" + va)) ?? null))
  );
  if ((sh === null)) {
    return null;
  } else {
    const xnm = nth(0n, sh);
    const xvn = nth(1n, sh);
    const ov = xctTag0Refine(c, xnm, ((c.get("vals") ?? null).get(xnm) ?? null));
    if (((!(ov === null)) &&
      (!al_truthy(xctS(ov))) &&
      al_truthy(xctScalarP(ov)) &&
      al_truthy(xctNn(ov)) &&
      al_truthy(xctFx(ov)))) {
      if (((!(xvn === null)) && (!(al_equal(xvn, xnm))))) {
        const vv = xctTag0Refine(c, xvn, ((c.get("vals") ?? null).get(xvn) ?? null));
        if (((vv === null) ||
          ((!al_truthy(xctS(vv))) &&
            al_truthy(xctScalarP(vv)) &&
            al_truthy(xctNn(vv)) &&
            al_truthy(xctFx(vv))))) {
          return [("ub:" + xnm), ("ub:" + xvn)];
        } else {
          return [("ub:" + xnm)];
        }
      } else {
        return [("ub:" + xnm)];
      }
    } else {
      return null;
    }
  }
}

/**
 * Facts a br on a compare establishes: (then-names . else-names). x <u n or x <=u n with n non-negative proves x
 * non-negative on the edge where the comparison holds; a signed public pure-scalar compare x < K or x <= K (or the
 * failing edge of x >= K or x > K) against a public scalar K in [0, 2^16) records "ub:x" (plus "ub:orig" when x is a
 * block-local non-wrapping 64-bit orig << 3) and the other edge proves x non-negative; the true edge of a tag test
 * t == 0 with t = (l.and x (i 7)) in the same block records "t0:x" (x is a tagged fixnum word there).
 */
/** @param {XaiCfgMap} c @returns {[readonly unknown[], readonly unknown[]]} */
function xctBrFacts(c, condX) {
  const d = (
    (symbolp(condX) && (!(condX === null)) && (c.get("bdefs") ?? null).has(al_str(condX)))
      ? ((c.get("cdefs") ?? null).get(al_str(condX)) ?? null)
      : null
  );
  if ((d === null)) {
    return cons(null, null);
  } else {
    const nm = nth(1n, d);
    const b = nth(2n, d);
    const va = nth(3n, d);
    const a = nth(4n, d);
    const both = ((pfx) => {
      if (((!(va === null)) && (!(al_equal(va, nm))))) {
        return [(pfx + nm), (pfx + va)];
      } else {
        return [(pfx + nm)];
      }
    });
    const ubs = (() => {
      return append(both("ub:"), xctSh3UbFacts(c, nm, va));
    });
    const ufx = (() => {
      if (((!al_truthy(xctS(b))) &&
        al_truthy(xctScalarP(b)) &&
        al_truthy(xctFx(b)) &&
        (!al_truthy(xctS(a))) &&
        al_truthy(xctScalarP(a)))) {
        return append(both(""), both("fx:"));
      } else {
        return both("");
      }
    });
    if ((al_equal(head(d), "eq") &&
      al_truthy(xctKnownP(b)) &&
      (xctKo(b) === 0n) &&
      (c.get("cdefs") ?? null).has(("t7:" + nm)))) {
      return cons([("t0:" + ((c.get("cdefs") ?? null).get(("t7:" + nm)) ?? null))], null);
    } else if ((!al_truthy(xctNn(b)))) {
      return cons(null, null);
    } else if ((al_equal(head(d), "ult") || al_equal(head(d), "ule"))) {
      return cons(ufx(), null);
    } else if ((al_equal(head(d), "uge") || al_equal(head(d), "ugt"))) {
      return cons(null, ufx());
    } else if ((!((al_truthy(xctKnownP(b)) || al_truthy(xctHz(b))) &&
      (!al_truthy(xctS(b))) &&
      al_truthy(xctScalarP(b)) &&
      (!al_truthy(xctS(a))) &&
      al_truthy(xctScalarP(a))))) {
      return cons(null, null);
    } else if ((al_equal(head(d), "lt") || al_equal(head(d), "le"))) {
      return cons(ubs(), both(""));
    } else if ((al_equal(head(d), "ge") || al_equal(head(d), "gt"))) {
      return cons(both(""), ubs());
    } else {
      return cons(null, null);
    }
  }
}

/** switch terminator: a secret scrutinee is a sink (jump table index); every arm is reachable. */
/** @param {XaiCfgMap} c @returns {XaiCfgMap} */
function xctEvalSwitch(c, term) {
  const v = xctOpnd(c, nth(0n, nth(2n, term)));
  const [ok, tgts, vs, err] = xavAirTermInfo(term);
  if ((ok === null)) {
    return xctViol(c, (xctWhere(c) + ": malformed switch: " + err));
  } else if ((v === null)) {
    return c;
  } else {
    return xavListFold(
      ((acc, tg) => {
        return xctEdge(acc, head(tg), tail(tg), null);
      }),
      (
        al_truthy(xctS(v))
          ? xctViol(c, (xctWhere(c) + ": secret switch scrutinee (jump table index)"))
          : c
      ),
      tgts
    );
  }
}

/** Join a returned value into the function result. */
/** @param {XaiCfgMap} c @returns {XaiCfgMap} */
function xctAddRet(c, r) {
  if ((r === null)) {
    return c;
  } else {
    const old = (c.get("ret") ?? null);
    const nv = xctJoin(old, r);
    if (((!(old === null)) && al_truthy(xctSameP(old, nv)))) {
      return c;
    } else {
      return mapPut(mapPut(c, "ret", nv), "chg", true);
    }
  }
}

/** Evaluate a block terminator. */
/** @param {XaiCfgMap} c @returns {XaiCfgMap} */
function xctEvalTerm(c, term) {
  const op = nth(1n, term);
  const args = nth(2n, term);
  if (al_equal(op, "jump")) {
    return xctEdge(c, xavAirId(head(args)), tail(args), null);
  } else if (al_equal(op, "br")) {
    return xctEvalBr(c, args);
  } else if (al_equal(op, "switch")) {
    return xctEvalSwitch(c, term);
  } else if (al_equal(op, "ret")) {
    const avs = xctOpnds(c, args);
    if (al_truthy(xctAllP(avs))) {
      return xctAddRet(c, (
        (avs === null)
          ? xctConst(0n)
          : xavListFold(
            ((acc, v) => {
              return xctJoin(acc, v);
            }),
            null,
            avs
          )
      ));
    } else {
      return c;
    }
  } else if ((al_equal(op, "tailcall") || al_equal(op, "tailcall.rt"))) {
    const [c2, r] = xctDoCall(c, (al_equal(op, "tailcall") ? "call" : "call.rt"), args, "tail");
    return xctAddRet(c2, r);
  } else if (al_equal(op, "trap")) {
    if (al_truthy(xavListAnyP(
      ((v) => {
        return ((!(v === null)) ? xctS(v) : null);
      }),
      xctOpnds(c, tail(args))
    ))) {
      return xctViol(c, (xctWhere(c) + ": secret payload passed to trap"));
    } else {
      return c;
    }
  } else if (al_equal(op, "unreachable")) {
    return c;
  } else {
    return xctViol(c, (xctWhere(c) + ": unmodeled terminator " + op + " (fail closed)"));
  }
}

/** True when fact key k ("x", "ub:x", "t0:x", "fx:x", optionally with an "@+k" offset) is about a value defs redefines. */
/** @param {XctAmap} defs @param {string} k @returns {boolean} */
function xctFactRedefP(defs, k) {
  const k1 = (
    (al_truthy(xavStrStartsWithP(k, "ub:")) ||
      al_truthy(xavStrStartsWithP(k, "t0:")) ||
      al_truthy(xavStrStartsWithP(k, "fx:")))
      ? al_sub(k, 3n, al_len(k))
      : k
  );
  const atI = stringFind(k1, "@+", 0n);
  return (
    al_bool(defs.has(k)) ||
    (al_bool(defs.has(k1)) || (al_bool((atI >= 0n)) && al_bool(defs.has(al_sub(k1, 0n, atI)))))
  );
}

/**
 * Evaluate one block: instructions in order with the entry facts minus facts about values the block redefines
 * (including "x@+k" offsets of them), then the terminator. Identities are SSA facts, so they persist across blocks.
 */
/** @param {XaiCfgMap} c @returns {XaiCfgMap} */
function xctRunBlock(c, b) {
  const defs = xavListFold(
    ((acc, ins) => {
      return xavListFold(
        ((a2, d) => {
          return mapPut(a2, head(d), true);
        }),
        acc,
        nth(0n, ins)
      );
    }),
    new Map(),
    al_at(b, 2n)
  );
  const inf = al_map_get_or((c.get("bfacts") ?? null), al_at(b, 0n), new Map());
  const facts = xavListFold(
    ((acc, k) => {
      if (al_truthy(xctFactRedefP(defs, k))) {
        return acc;
      } else {
        return mapPut(acc, k, true);
      }
    }),
    new Map(),
    mapKeys(inf)
  );
  const c1 = mapPut(mapPut(mapPut(mapPut(c, "blk", al_at(b, 0n)), "bdefs", defs), "facts", facts), "cdefs", new Map());
  return xctEvalTerm(xavListFold(
    ((acc, ins) => {
      return xctEvalInst(acc, ins);
    }),
    c1,
    al_at(b, 2n)
  ), al_at(b, 3n));
}

/** One round-robin pass over the reached blocks; a store change also counts as a change. */
/** @param {XaiCfgMap} c @returns {XaiCfgMap} */
function xctPass(c) {
  const sv = al_map_get_or(c, "sver", 0n);
  const c1 = xavListFold(
    ((acc, b) => {
      if ((acc.get("reach") ?? null).has(al_at(b, 0n))) {
        return xctRunBlock(acc, b);
      } else {
        return acc;
      }
    }),
    mapPut(c, "chg", null),
    al_at((c.get("pf") ?? null), 2n)
  );
  if ((sv === al_map_get_or(c1, "sver", 0n))) {
    return c1;
  } else {
    return mapPut(c1, "chg", true);
  }
}

/** Iterate passes to the monotone fixpoint (bounded; failing to converge is a violation). */
/** @param {XaiCfgMap} c @param {bigint} n @returns {XaiCfgMap} */
function xctFixLoop(c, n) {
  const c1 = xctPass(c);
  if ((!(al_truthy((c1.get("chg") ?? null))))) {
    return c1;
  } else if ((n > 400n)) {
    return xctViol(mapPut(c1, "check", true), ("[A] " + (c.get("fn") ?? null) + ": taint fixpoint did not converge (fail closed)"));
  } else {
    return xctFixLoop(c1, al_wrap((n + 1n)));
  }
}

/** Keys of the per-function analysis frame saved around nested calls. */
/** @returns {XaiStrList} */
function xctFrameKeys() {
  return [
    "fn",
    "blk",
    "vals",
    "reach",
    "ret",
    "chg",
    "loc",
    "tys",
    "pf",
    "check",
    "bfacts",
    "facts",
    "bdefs",
    "cdefs"
  ];
}

/** Copy the frame keys from src into dst. */
/** @param {XaiCfgMap} dst @param {XaiCfgMap} src @param {XaiStrList} ks @returns {XaiCfgMap} */
function xctCopyKeys(dst, src, ks) {
  if ((ks === null)) {
    return dst;
  } else {
    return xctCopyKeys(mapPut(dst, head(ks), (src.get(head(ks)) ?? null)), src, tail(ks));
  }
}

/** Analyze parsed function pf for argument values avs to its fixpoint plus one checking pass: (values c ret). */
/** @param {XaiCfgMap} c @param {readonly unknown[]} avs */
function xctRunFn(c, pf, avs) {
  const entry = head(al_at(pf, 2n));
  const c0 = xctCopyKeys(new Map(), c, xctFrameKeys());
  const c1 = mapPut(mapPut(mapPut(mapPut(mapPut(c, "fn", al_at(pf, 0n)), "pf", pf), "ret", null), "loc", new Map()), "tys", new Map());
  const c2 = mapPut(mapPut(mapPut(mapPut(c1, "vals", new Map()), "reach", mapPut(new Map(), al_at(entry, 0n), true)), "check", null), "bfacts", mapPut(new Map(), al_at(entry, 0n), new Map()));
  if ((!(xavListLen(avs) === xavListLen(al_at(entry, 1n))))) {
    return [xctCopyKeys(xctViol(mapPut(c2, "check", true), ("[A] " + al_at(pf, 0n) + ": argument count mismatch")), c0, xctFrameKeys()), xctTop()];
  } else {
    const c3 = xctFixLoop(xctBindParams(c2, al_at(entry, 1n), avs), 0n);
    const c4 = xctPass(mapPut(c3, "check", true));
    const r = (c4.get("ret") ?? null);
    return [xctCopyKeys(c4, c0, xctFrameKeys()), r];
  }
}

/** Parsed record of module function name (cached); an unparsable body yields its error string. */
/** @param {XaiCfgMap} c @param {string} name */
function xctGetParsed(c, name) {
  const hit = ((c.get("pfs") ?? null).get(name) ?? null);
  if ((!(hit === null))) {
    return [c, hit];
  } else {
    const pf = xctParseFunc(((c.get("fns") ?? null).get(name) ?? null));
    return [mapPut(c, "pfs", mapPut((c.get("pfs") ?? null), name, pf)), pf];
  }
}

/**
 * Widen call-context arguments (keep only tag bits, and an object position only when it is an exact tag offset 0..7)
 * once a function has many contexts, bounding recursion: the widened values range over a finite set.
 */
function xctWiden(v) {
  const p = xctPo(v);
  const r = xctMk(xctS(v), (xctKz(v) & 7n), (xctKo(v) & 7n), xctHz(v), xctFx(v), xctRs(v), xctSo(v));
  return xctWithPo((al_truthy(xctNn(v)) ? xctWithNn(r) : r), ((numberp(p) && (p >= 0n) && (p < 8n)) ? p : null));
}

/** Serialize an argument list into a context key suffix. */
/** @param {readonly unknown[]} avs @returns {string} */
function xctSerList(avs) {
  return xavListFold(
    ((acc, v) => {
      return (acc + "," + xctSer(v));
    }),
    "",
    avs
  );
}

/**
 * Interprocedural call of module function name: per-round memoized by context; a context already on the call
 * stack (recursion) uses the previous round's summary, and the round loop iterates until summaries are stable.
 */
/** @param {XaiCfgMap} c @param {string} name @param {readonly unknown[]} avs0 */
function xctCallFn(c, name, avs0) {
  const n = al_map_get_or((c.get("nctx") ?? null), name, 0n);
  const avs = (
    (n >= 16n)
      ? reverse(
        xavListFold(
          ((acc, v) => {
            return cons(xctWiden(v), acc);
          }),
          null,
          avs0
        )
      )
      : avs0
  );
  const key = (name + "|" + xctSerList(avs));
  if (((c.get("rdone") ?? null).has(key) || (c.get("inprog") ?? null).has(key))) {
    return [c, ((c.get("memo") ?? null).get(key) ?? null)];
  } else {
    const [c1, pf] = xctGetParsed(mapPut(mapPut(c, "nctx", mapPut((c.get("nctx") ?? null), name, al_wrap((n + 1n)))), "inprog", mapPut((c.get("inprog") ?? null), key, true)), name);
    if (stringp(pf)) {
      return [mapPut(xctViol(mapPut(c1, "check", true), ("[A] unparsable AIR-L function " + pf)), "check", (c1.get("check") ?? null)), xctTop()];
    } else {
      const [c2, r] = xctRunFn(c1, pf, avs);
      const old = ((c2.get("memo") ?? null).get(key) ?? null);
      const c3 = (
        ((c2.get("memo") ?? null).has(key) && al_equal(xctSer(old), xctSer(r)))
          ? c2
          : mapPut(c2, "mchg", true)
      );
      return [mapPut(mapPut(mapPut(c3, "memo", mapPut((c3.get("memo") ?? null), key, r)), "rdone", mapPut((c3.get("rdone") ?? null), key, true)), "inprog", mapDel((c3.get("inprog") ?? null), key)), r];
    }
  }
}

/** Run analysis rounds from the entry until the region store and all call summaries are stable (bounded). */
/** @param {XaiCfgMap} c @param {string} name @param {readonly unknown[]} avs @param {bigint} n @returns {XaiCfgMap} */
function xctRounds(c, name, avs, n) {
  const sv = al_map_get_or(c, "sver", 0n);
  const c1 = mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(c, "viol", null), "vseen", new Map()), "rdone", new Map()), "mchg", null), "inprog", new Map()), "nctx", new Map());
  const [c2, r] = xctCallFn(c1, name, avs);
  if (((!(al_truthy((c2.get("mchg") ?? null)))) && (sv === al_map_get_or(c2, "sver", 0n)))) {
    return xctNoretCheck(c2, ("[A] " + name), r);
  } else if ((n > 40n)) {
    return mapPut(c2, "viol", cons(
      ("[A] " + name + ": interprocedural taint rounds did not converge (fail closed)"),
      (c2.get("viol") ?? null)
    ));
  } else {
    return xctRounds(c2, name, avs, al_wrap((n + 1n)));
  }
}

/**
 * A struct parameter spec whose field list does not match the struct layout makes the struct's own shape checks
 * trap on every path, so an entry that never returns under such a spec fails closed instead of passing vacuously.
 */
/** @param {XaiCfgMap} c @param {string} who @returns {XaiCfgMap} */
function xctNoretCheck(c, who, r) {
  if ((al_truthy((c.get("sspec") ?? null)) && (r === null))) {
    return mapPut(c, "viol", cons(
      (who + ": never returns under the struct parameter spec (field list does not match the struct layout?) (fail closed)"),
      (c.get("viol") ?? null)
    ));
  } else {
    return c;
  }
}

/**
 * Level A entry point with explicit `rt-mode` (opt-in privileged runtime checking):
 * returns `(values ok-p message violations resolved-name)`.
 */
/** @param {string} want @param {readonly unknown[]} idxs @param {XctAmap} ovr @param {readonly unknown[]} declass @param {boolean} rtMode */
function xctCheckAirOpts(lmod, want, idxs, ovr, declass, rtMode) {
  const [ok, fns, names, err] = xctIndexFuncs((pairp(lmod) ? tail(lmod) : null), new Map(), null);
  if ((ok === null)) {
    return [null, err, null, null];
  } else {
    const [name, rerr] = xctResolveName(names, want);
    if ((name === null)) {
      return [null, rerr, null, null];
    } else {
      const f = (fns.get(name) ?? null);
      const kinds = reverse(
        xavListFold(
          ((acc, p) => {
            return cons(xctParamKind(p), acc);
          }),
          null,
          nth(2n, f)
        )
      );
      const bad = xavListAnyP(
        ((i) => {
          return al_bool((i >= xavListLen(kinds)));
        }),
        idxs
      );
      if (al_truthy(bad)) {
        return [null, (name + ": secret parameter index out of range (arity " + al_str(xavListLen(kinds)) + ")"), null, name];
      } else {
        const [c0, avs] = xctEntryArgsLoop(mapPut(mapPut(mapPut(xctNewCtx(declass), "rt-mode", rtMode), "fns", fns), "pfs", new Map()), kinds, 0n, idxs, ovr, null);
        const viols = reverse(((xctRounds(c0, name, avs, 0n)).get("viol") ?? null));
        return [al_bool((viols === null)), ((viols === null) ? "OK" : head(viols)), viols, name];
      }
    }
  }
}

/**
 * Level A entry point: check function want of AIR-L module lmod with secret parameter indices idxs.
 * Returns (values ok-p message violations resolved-name).
 */
/** @param {string} want @param {readonly unknown[]} idxs @param {XctAmap} ovr @param {readonly unknown[]} declass */
function xctCheckAir(lmod, want, idxs, ovr, declass) {
  return xctCheckAirOpts(lmod, want, idxs, ovr, declass, null);
}

