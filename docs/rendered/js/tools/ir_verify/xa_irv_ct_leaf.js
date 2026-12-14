// [Alien pure view (js) | 145 fns, 0 structs | 5 effectful]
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
function al_vec_ref(v, i) { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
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

/** Public value with unsigned upper bound ub (-1 = unbounded; bounds past 2^32 widen to unbounded). */
/** @param {bigint} ub @returns {bigint} */
function xclPv(ub) {
  if (((ub < 0n) || (ub > 4294967296n))) {
    return 1n;
  } else {
    return al_wrap((1n + al_wrap((8n * al_wrap((ub + 1n))))));
  }
}

/** Kind of an abstract value. */
/** @param {bigint} v @returns {bigint} */
function xclK(v) {
  return (v & 7n);
}

/** Upper bound of a public value, -1 when unbounded or not a public scalar. */
/** @param {bigint} v @returns {bigint} */
function xclUb(v) {
  if ((xclK(v) === 1n)) {
    return al_wrap(((v >> 3n) - 1n));
  } else {
    return -1n;
  }
}

/** Stack pointer value with offset range [lo, hi] (X when out of range). */
/** @param {bigint} lo @param {bigint} hi @returns {bigint} */
function xclSpv(lo, hi) {
  if (((lo < -1000000n) || (hi > 1000000n) || (lo > hi))) {
    return 4n;
  } else {
    return al_wrap((5n + al_wrap((8n * al_wrap((al_wrap((lo + 2097152n)) + al_wrap((4194304n * al_wrap((hi + 2097152n))))))))));
  }
}

/** Lowest offset of a stack pointer value. */
/** @param {bigint} v @returns {bigint} */
function xclSplo(v) {
  return al_wrap((((v >> 3n) & 4194303n) - 2097152n));
}

/** Highest offset of a stack pointer value. */
/** @param {bigint} v @returns {bigint} */
function xclSphi(v) {
  return al_wrap(((v >> 25n) - 2097152n));
}

/** True for stack pointer kinds (X or SP). */
/** @param {bigint} v @returns {boolean} */
function xclStkP(v) {
  return (al_bool((xclK(v) === 4n)) || al_bool((xclK(v) === 5n)));
}

/** Smaller / larger of two integers. */
/** @param {bigint} a @param {bigint} b @returns {bigint} */
function xclMin(a, b) {
  if ((a < b)) {
    return a;
  } else {
    return b;
  }
}

/** @param {bigint} a @param {bigint} b @returns {bigint} */
function xclMax(a, b) {
  if ((a > b)) {
    return a;
  } else {
    return b;
  }
}

/** Least upper bound of two abstract values. */
/** @param {bigint} a @param {bigint} b @returns {bigint} */
function xclJoin(a, b) {
  if ((a === b)) {
    return a;
  } else if (((a === 2n) || (b === 2n))) {
    return 2n;
  } else if (((xclK(a) === 5n) && (xclK(b) === 5n))) {
    return xclSpv(xclMin(xclSplo(a), xclSplo(b)), xclMax(xclSphi(a), xclSphi(b)));
  } else if ((al_truthy(xclStkP(a)) || al_truthy(xclStkP(b)) || (a === 7n) || (b === 7n))) {
    return 4n;
  } else if ((al_truthy(xclGlobalP(a)) && al_truthy(xclGlobalP(b)))) {
    return 27n;
  } else if (((a === 0n) || (b === 0n) || (xclK(a) === 3n) || (xclK(b) === 3n))) {
    return 0n;
  } else if (((xclK(a) === 6n) && (xclK(b) === 6n))) {
    return 6n;
  } else if (((a === 14n) && (xclK(b) === 1n))) {
    return xclJoin(xclPv(1n), b);
  } else if (((b === 14n) && (xclK(a) === 1n))) {
    return xclJoin(a, xclPv(1n));
  } else if (((xclK(a) === 1n) && (xclK(b) === 1n))) {
    if (((xclUb(a) < 0n) || (xclUb(b) < 0n))) {
      return 1n;
    } else {
      return xclPv(xclMax(xclUb(a), xclUb(b)));
    }
  } else {
    return 1n;
  }
}

/** Join with widening: a growing stack range becomes X and a growing public bound becomes unbounded. */
/** @param {bigint} old @param {bigint} new_ @returns {bigint} */
function xclWiden(old, new_) {
  const j = xclJoin(old, new_);
  if ((j === old)) {
    return old;
  } else if ((xclK(j) === 5n)) {
    return 4n;
  } else if ((xclK(j) === 1n)) {
    return 1n;
  } else {
    return j;
  }
}

/**
 * Result of an arithmetic instruction over value v: stack pointers and wide-pointer upper sentinel (7) become X (4),
 * context/global/TCB provenance (`k == 3` or `M = 0`) becomes M (0: loads as secret, forbids secret stores).
 */
/** @param {bigint} v @returns {bigint} */
function xclNorm(v) {
  if ((v === 2n)) {
    return 2n;
  } else if ((al_truthy(xclStkP(v)) || (v === 7n))) {
    return 4n;
  } else if (((v === 0n) || (xclK(v) === 3n))) {
    return 0n;
  } else {
    return 1n;
  }
}

/** Value of register key k. */
/** @param {bigint} k @returns {bigint} */
function xclRv(st, k) {
  return al_vec_ref(al_at(st, 0n), k);
}

/** State with register key k set to v. */
/** @param {bigint} k @param {bigint} v */
function xclSet(st, k, v) {
  return [i64VecSet(al_at(st, 0n), k, v), al_at(st, 1n)];
}

/** Value of frame cell c (never-written cells are secret fail-closed). */
/** @param {bigint} c @returns {bigint} */
function xclCget(st, c) {
  return al_map_get_or(al_at(st, 1n), c, 2n);
}

/** State with frame cell c set to v. */
/** @param {bigint} c @param {bigint} v */
function xclCput(st, c, v) {
  return [al_at(st, 0n), mapPut(al_at(st, 1n), c, v)];
}

/** Frame cell holding byte offset off (relative to the entry stack pointer). */
/** @param {bigint} off @returns {bigint} */
function xclCkey(off) {
  return (al_wrap((off + 1048576n)) >> 2n);
}

/** Byte offset of the first byte of frame cell c. */
/** @param {bigint} c @returns {bigint} */
function xclCoff(c) {
  return al_wrap((al_wrap((c * 4n)) - 1048576n));
}

/**
 * Entry state: every register public, the stack pointer at offset 0, argument registers from `args` (key . value).
 * Slots 85 (`gs-tcb-active` = 0) and 86 (`active-catch-idx` = -1) track slow-shim %gs and catch-handler state.
 */
/** @param {bigint} spk */
function xclInitSt(spk, args) {
  const st = xclSet([new Array(al_idx(87n)).fill(1n), new Map()], spk, xclSpv(0n, 0n));
  return xclSet(xclSet(xclSet(xclSet(xclSetArgs(st, args), 81n, -1n), 84n, 0n), 85n, 0n), 86n, -1n);
}

/** State with every (key . value) of args written. */
function xclSetArgs(st, args) {
  if ((args === null)) {
    return st;
  } else {
    return xclSetArgs(xclSet(st, head(head(args)), tail(head(args))), tail(args));
  }
}

/**
 * Pointwise join (widening when w) of frame cells over keys ks.
 * Enforce lattice: public < absent (unwritten -> secret on read) < 2 (secret-written -> must wipe on ret).
 */
/** @param {boolean} w */
function xclCjoinKeys(ks, acc, a, b, w) {
  if ((ks === null)) {
    return acc;
  } else {
    const c = head(ks);
    const ha = al_bool(a.has(c));
    const hb = al_bool(b.has(c));
    if ((al_truthy(ha) && al_truthy(hb))) {
      const x = (a.get(c) ?? null);
      const y = (b.get(c) ?? null);
      return xclCjoinKeys(tail(ks), mapPut(acc, c, (al_truthy(w) ? xclWiden(x, y) : xclJoin(x, y))), a, b, w);
    } else if (((al_truthy(ha) && ((a.get(c) ?? null) === 2n)) ||
      (al_truthy(hb) && ((b.get(c) ?? null) === 2n)))) {
      return xclCjoinKeys(tail(ks), mapPut(acc, c, 2n), a, b, w);
    } else {
      return xclCjoinKeys(tail(ks), acc, a, b, w);
    }
  }
}

/** Pointwise join of register keys i..80 into the i64-vec acc. */
/** @param {bigint} i @param {boolean} w */
function xclRjoin(acc, ra, rb, i, w) {
  if ((i > 80n)) {
    return acc;
  } else {
    const x = al_vec_ref(ra, i);
    const y = al_vec_ref(rb, i);
    const v = ((x === y) ? x : (al_truthy(w) ? xclWiden(x, y) : xclJoin(x, y)));
    return xclRjoin(((v === x) ? acc : i64VecSet(acc, i, v)), ra, rb, al_wrap((i + 1n)), w);
  }
}

/** Join of two states (widening when w); the compare tuple (81..83) survives only when all three slots match. */
/** @param {boolean} w */
function xclSjoin(a, b, w) {
  const ra = al_at(a, 0n);
  const rb = al_at(b, 0n);
  const r0 = xclRjoin(ra, ra, rb, 0n, w);
  const cmpOk = (
    al_bool((al_vec_ref(ra, 81n) === al_vec_ref(rb, 81n))) &&
    (
      al_bool((al_vec_ref(ra, 82n) === al_vec_ref(rb, 82n))) &&
      al_bool((al_vec_ref(ra, 83n) === al_vec_ref(rb, 83n)))
    )
  );
  const r1 = (al_truthy(cmpOk) ? r0 : i64VecSet(i64VecSet(i64VecSet(r0, 81n, -1n), 82n, -1n), 83n, 0n));
  const va = al_vec_ref(ra, 84n);
  const vb = al_vec_ref(rb, 84n);
  const r2 = ((va >= vb) ? r1 : i64VecSet(r1, 84n, vb));
  const ga = al_vec_ref(ra, 85n);
  const gb = al_vec_ref(rb, 85n);
  const r3 = i64VecSet(r2, 85n, xclMin(ga, gb));
  const ca = al_vec_ref(ra, 86n);
  const cb = al_vec_ref(rb, 86n);
  const r4 = i64VecSet(r3, 86n, ((ca === cb) ? ca : -1n));
  const cs = xclCjoinKeys(mapKeys(al_at(b, 1n)), xclCjoinKeys(mapKeys(al_at(a, 1n)), new Map(), al_at(a, 1n), al_at(b, 1n), w), al_at(a, 1n), al_at(b, 1n), w);
  return [r4, cs];
}

/** True when register vectors agree on keys i..86. */
/** @param {bigint} i @returns {boolean} */
function xclReq(ra, rb, i) {
  if ((i > 86n)) {
    return true;
  } else if ((al_vec_ref(ra, i) === al_vec_ref(rb, i))) {
    return xclReq(ra, rb, al_wrap((i + 1n)));
  } else {
    return null;
  }
}

/** True when every cell of map a has the same value in b (-1 sentinel keeps absent distinct from public 1). */
/** @returns {boolean} */
function xclCeq(ks, a, b) {
  if ((ks === null)) {
    return true;
  } else if ((al_map_get_or(a, head(ks), -1n) === al_map_get_or(b, head(ks), -1n))) {
    return xclCeq(tail(ks), a, b);
  } else {
    return null;
  }
}

/** State equality. */
/** @returns {boolean} */
function xclSeq(a, b) {
  return (
    al_truthy(xclReq(al_at(a, 0n), al_at(b, 0n), 0n))
      ? (
        al_truthy(xclCeq(mapKeys(al_at(a, 1n)), al_at(a, 1n), al_at(b, 1n)))
          ? xclCeq(mapKeys(al_at(b, 1n)), al_at(b, 1n), al_at(a, 1n))
          : null
      )
      : null
  );
}

/**
 * Classify the address of mem: (vec kind lo hi) with kind 0 = stack bytes [lo, hi] (first-byte offsets), 1 = stack
 * at an unknown offset, 2 = context field lo, 3 = public pointer, 4 = pc-relative global, 5 = secret address.
 */
function xclEa(st, mem) {
  const b = al_at(mem, 0n);
  const x = al_at(mem, 1n);
  const d = al_at(mem, 2n);
  const bv = ((b >= 0n) ? xclRv(st, b) : 1n);
  const xv = ((x >= 0n) ? xclRv(st, x) : xclPv(0n));
  if (((bv === 2n) || (xv === 2n))) {
    return [5n, 0n, 0n];
  } else if (((b === -2n) || ((b === -1n) && (x === -1n)))) {
    return [4n, 0n, 0n];
  } else if (al_truthy(xclStkP(xv))) {
    return [1n, 0n, 0n];
  } else if ((xclK(bv) === 5n)) {
    const u = xclUb(xv);
    if (((u < 0n) || (u > 1000000n) || (al_wrap((xclSphi(bv) - xclSplo(bv))) > 1000000n))) {
      return [1n, 0n, 0n];
    } else {
      return [
        0n,
        al_wrap((xclSplo(bv) + d)),
        al_wrap((al_wrap((xclSphi(bv) + d)) + al_wrap((u * al_at(mem, 5n)))))
      ];
    }
  } else if ((bv === 4n)) {
    return [1n, 0n, 0n];
  } else if (((bv === 0n) ||
    (xv === 0n) ||
    (bv === 43n) ||
    ((xclK(bv) === 3n) && (x >= 0n)) ||
    (xclK(xv) === 3n))) {
    return [6n, 0n, 0n];
  } else if (((xclK(bv) === 3n) && (x < 0n))) {
    return [2n, d, bv];
  } else {
    return [3n, 0n, 0n];
  }
}

/** Join of cells c..ce starting from acc. */
/** @param {bigint} c @param {bigint} ce @param {bigint} acc @returns {bigint} */
function xclCjoinRange(st, c, ce, acc) {
  if ((c > ce)) {
    return acc;
  } else {
    return xclCjoinRange(st, al_wrap((c + 1n)), ce, xclJoin(acc, xclCget(st, c)));
  }
}

/** Join of every recorded frame cell starting from acc. */
/** @param {bigint} acc @returns {bigint} */
function xclCallJoin(st, ks, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    return xclCallJoin(st, tail(ks), xclJoin(acc, xclCget(st, head(ks))));
  }
}

/**
 * Value loaded from address class ea with width w (pubm: every public pointer reads public data).
 * SP(lo, hi) and C survive only across an exact 4-byte-aligned 8-byte reload whose upper cell holds the
 * wide-pointer sentinel 7; all other loads normalize SP -> X and C/7 -> P.
 */
/** @param {bigint} w @param {boolean} pubm @returns {bigint} */
function xclLoad(st, ea, w, pubm) {
  return xclLoadEx(st, ea, w, pubm, 0n);
}

/**
 * Policy-aware variant of `xcl-load`: enforces exact provenance subkinds for slow trampolines (`pk == 6`) and
 * AArch64 TC save/restore helpers (`pk == 7`) without changing HW leaf (`pk 0..3`) behavior (`sub == 3`).
 */
/** @param {bigint} w @param {boolean} pubm @param {bigint} pk @returns {bigint} */
function xclLoadEx(st, ea, w, pubm, pk) {
  const k = al_at(ea, 0n);
  if ((k === 0n)) {
    const lo = al_at(ea, 1n);
    const exact = al_bool((lo === al_at(ea, 2n)));
    const al = al_bool(((lo & 3n) === 0n));
    const c0 = xclCkey(lo);
    const ce = xclCkey(al_wrap((al_at(ea, 2n) + al_wrap((w - 1n)))));
    const v0 = xclCget(st, c0);
    if ((al_truthy(exact) &&
      al_truthy(al) &&
      (w === 8n) &&
      ((xclK(v0) === 3n) || (xclK(v0) === 5n) || (xclK(v0) === 6n)) &&
      (xclCget(st, al_wrap((c0 + 1n))) === 7n))) {
      return v0;
    } else {
      const v = xclCjoinRange(st, al_wrap((c0 + 1n)), ce, v0);
      if ((v === 2n)) {
        return 2n;
      } else if (((xclK(v) === 1n) && (xclUb(v) >= 0n))) {
        if ((c0 === ce)) {
          return v;
        } else if ((al_truthy(exact) &&
          al_truthy(al) &&
          (w <= 8n) &&
          (xclCjoinRange(st, al_wrap((c0 + 2n)), ce, xclCget(st, al_wrap((c0 + 1n)))) === xclPv(0n)))) {
          return v0;
        } else {
          return 1n;
        }
      } else {
        return xclNorm(v);
      }
    }
  } else if ((k === 1n)) {
    return 2n;
  } else if ((k === 2n)) {
    const d = al_at(ea, 1n);
    const sub = al_at(ea, 2n);
    if ((sub === 3n)) {
      return 1n;
    } else if ((sub === 11n)) {
      if ((d === 0n)) {
        return 11n;
      } else if ((d === 208n)) {
        return 19n;
      } else if ((d === 344n)) {
        return al_map_get_or(al_at(st, 1n), -1n, 1n);
      } else if ((d === 352n)) {
        return al_map_get_or(al_at(st, 1n), -2n, 1n);
      } else if ((d === 360n)) {
        return 27n;
      } else if ((d === 70032n)) {
        return 43n;
      } else {
        return 1n;
      }
    } else if ((sub === 51n)) {
      return 1n;
    } else if (al_truthy(xclGlobalP(sub))) {
      return 1n;
    } else if (((sub === 35n) && (pk === 7n) && (d >= 0n) && (al_wrap((d + w)) <= 120n))) {
      if ((d === 0n)) {
        return 19n;
      } else if ((d === 48n)) {
        return 27n;
      } else {
        return 1n;
      }
    } else {
      return 2n;
    }
  } else if (((k === 4n) || al_truthy(pubm))) {
    return 1n;
  } else {
    return 2n;
  }
}

/**
 * Part of a store of v that lands in the cell at byte o: SP(lo, hi), C subkinds, and NZ/EXACT1 stay only on exact
 * 4-byte-aligned 8-byte stores (low cell holds v, upper cell holds sentinel 7); bounds below 2^32 stay on the first
 * cell with P(0) above; unaligned or mismatched-width stores normalize SP -> X and C/bounds -> P.
 */
/** @param {bigint} v @param {bigint} o @param {bigint} lo @param {bigint} w @returns {bigint} */
function xclCellV(v, o, lo, w) {
  const k = xclK(v);
  if ((k === 6n)) {
    if (((w === 8n) && ((lo & 3n) === 0n))) {
      if ((o === lo)) {
        return v;
      } else {
        return 7n;
      }
    } else {
      return 1n;
    }
  } else if (((k === 3n) || (k === 5n))) {
    if (((w === 8n) && ((lo & 3n) === 0n))) {
      if ((o === lo)) {
        return v;
      } else {
        return 7n;
      }
    } else {
      return xclNorm(v);
    }
  } else if (((w > 4n) && (!((lo & 3n) === 0n)))) {
    if ((v === xclPv(0n))) {
      return v;
    } else {
      return xclNorm(v);
    }
  } else if (((w <= 4n) || (!(k === 1n)) || (xclUb(v) < 0n))) {
    return v;
  } else if ((xclUb(v) >= 4294967296n)) {
    return 1n;
  } else if ((o === lo)) {
    return v;
  } else {
    return xclPv(0n);
  }
}

/**
 * Store v over bytes [lo, hi + w): cells fully covered by an exact (lo = hi) store take v; weak stores join into
 * already-written cells and record only secrets into previously unwritten cells (preserving unwritten-read secrecy).
 */
/** @param {bigint} c @param {bigint} ce @param {bigint} lo @param {bigint} end @param {bigint} v @param {boolean} strong */
function xclCstore(st, c, ce, lo, end, v, strong) {
  if ((c > ce)) {
    return st;
  } else {
    const o = xclCoff(c);
    const full = (al_truthy(strong) ? (al_bool((o >= lo)) && al_bool((al_wrap((o + 4n)) <= end))) : null);
    const cv = xclCellV(v, o, lo, al_wrap((end - lo)));
    const nv = xclNorm(v);
    const st1 = (al_truthy(full) ? xclCput(st, c, cv) : ((al_at(st, 1n)).has(c) ? xclCput(st, c, xclJoin(xclCget(st, c), nv)) : ((nv === 2n) ? xclCput(st, c, 2n) : st)));
    return xclCstore(st1, al_wrap((c + 1n)), ce, lo, end, v, strong);
  }
}

/** Join v into every frame cell from the stack pointer value sp up to the entry stack pointer and every recorded cell. */
/** @param {bigint} sp @param {bigint} v */
function xclSmear(st, sp, v) {
  const lo = ((xclK(sp) === 5n) ? xclSplo(sp) : 0n);
  const st1 = xclCstore(st, xclCkey(lo), al_wrap((xclCkey(0n) - 1n)), lo, 0n, v, null);
  return xclSmearKeys(st1, mapKeys(al_at(st1, 1n)), v);
}

/** Join v into every cell of ks. */
/** @param {bigint} v */
function xclSmearKeys(st, ks, v) {
  if ((ks === null)) {
    return st;
  } else {
    return xclSmearKeys(xclCput(st, head(ks), xclJoin(xclCget(st, head(ks)), v)), tail(ks), v);
  }
}

/** Store v of width w at address class ea: (pair state error-or-nil). */
/** @param {bigint} w @param {bigint} v @param {bigint} sp */
function xclStore(st, ea, w, v, sp) {
  return xclStoreEx(st, ea, w, v, sp, 0n);
}

/**
 * Policy-aware variant of `xcl-store`: slow trampolines (`pk == 6`) may save `SP` (rbp/rsp/x29/sp) into TCB (`k == 2`),
 * remembering TCB_TRAP_FP (344) / TCB_TRAP_SP (352) for catch-handler frame reload, and split `st[84]` on exact
 * Policy-aware variant of `xcl-store`: enforces strict provenance separation on TCB (`11`), TCB_HI (`51`),
 * write-only CATCH_REC (`19`), read-only GLOBAL (`27`), and bounded TC_SAVE_BUF (`35`), clears stale trap FP/SP
 * (`-1`/`-2`) on non-SP stores, and splits `st[84]` ONLY on exact literal `EXACT1 (14)` (never `P(1)`).
 */
/** @param {bigint} w @param {bigint} v @param {bigint} sp @param {bigint} pk */
function xclStoreEx(st, ea, w, v, sp, pk) {
  const k = al_at(ea, 0n);
  const vk = xclK(v);
  if ((k === 0n)) {
    const lo = al_at(ea, 1n);
    const end = al_wrap((al_at(ea, 2n) + w));
    if ((end > 0n)) {
      return cons(st, "stack store above the entry stack pointer");
    } else {
      const exact = al_bool((lo === al_at(ea, 2n)));
      const isFlag1 = (
        (pk === 6n)
          ? (
            al_truthy(exact)
              ? (al_bool((w === 8n)) && (al_bool((v === 14n)) && al_bool((xclRv(st, 84n) === 0n))))
              : null
          )
          : null
      );
      const st1 = xclCstore(st, xclCkey(lo), xclCkey(al_wrap((end - 1n))), lo, end, v, exact);
      return cons((al_truthy(isFlag1) ? xclSet(st1, 84n, 2n) : st1), null);
    }
  } else if ((k === 1n)) {
    return cons(xclSmear(st, sp, v), ((v === 2n) ? "secret stored to the stack at an unbounded offset" : null));
  } else if (((k === 2n) && (!(al_at(ea, 2n) === 3n)))) {
    const d = al_at(ea, 1n);
    const sub = al_at(ea, 2n);
    const pubSc = (al_bool((vk === 1n)) || al_bool((vk === 6n)));
    if ((v === 2n)) {
      return cons(st, "secret stored into TCB/context memory");
    } else if ((sub === 11n)) {
      if ((d === 0n)) {
        return cons(st, "TCB self-pointer [TCB+0] is read-only");
      } else if ((d === 208n)) {
        if (((v === 19n) || (v === xclPv(0n)))) {
          return cons(st, null);
        } else {
          return cons(st, "invalid non-CATCH_REC value stored to TCB catch-stack head [TCB+208]");
        }
      } else if (((d === 344n) || (d === 352n))) {
        const ck = ((d === 344n) ? -1n : -2n);
        if (((w === 8n) && (vk === 5n))) {
          return cons(xclCput(st, ck, v), null);
        } else if (al_truthy(pubSc)) {
          return cons(xclCput(st, ck, 1n), null);
        } else {
          return cons(st, "invalid value stored to TCB trap FP/SP");
        }
      } else if ((d === 360n)) {
        if (al_truthy(xclGlobalP(v))) {
          const ci = xclGlobalCi(v);
          return cons(((ci >= 0n) ? xclSet(st, 86n, ci) : st), null);
        } else if (al_truthy(pubSc)) {
          return cons(st, null);
        } else {
          return cons(st, "invalid value stored to TCB trap IP [TCB+360]");
        }
      } else if ((d === 70032n)) {
        if (((v === 43n) || al_truthy(pubSc))) {
          return cons(st, null);
        } else {
          return cons(st, "invalid value stored to TCB saved gs_base");
        }
      } else if (al_truthy(pubSc)) {
        return cons(st, null);
      } else {
        return cons(st, "pointer/SP value stored to scalar TCB slot");
      }
    } else if ((sub === 51n)) {
      if (al_truthy(pubSc)) {
        return cons(st, null);
      } else {
        return cons(st, "non-scalar value stored to shifted TCB slot");
      }
    } else if ((sub === 19n)) {
      if (((d === 0n) && ((v === 19n) || (v === xclPv(0n))))) {
        return cons(st, null);
      } else if ((((d === 8n) || (d === 16n)) && (vk === 5n))) {
        return cons(st, null);
      } else if (((d === 24n) && al_truthy(xclGlobalP(v)))) {
        return cons(st, null);
      } else {
        return cons(st, "invalid offset or value stored to CATCH_REC");
      }
    } else if (((sub === 35n) && (pk === 7n))) {
      if (((d < 0n) || (al_wrap((d + w)) > 120n))) {
        return cons(st, "TC save buffer store outside [0, 120)");
      } else if (((d === 0n) && ((v === 19n) || al_truthy(pubSc)))) {
        return cons(st, null);
      } else if (((d === 48n) && (al_truthy(xclGlobalP(v)) || al_truthy(pubSc)))) {
        return cons(st, null);
      } else if (al_truthy(pubSc)) {
        return cons(st, null);
      } else {
        return cons(st, "invalid value stored to TC save buffer");
      }
    } else if (al_truthy(xclGlobalP(sub))) {
      return cons(st, "plain store to GLOBAL memory forbidden");
    } else {
      return cons(st, "store through disallowed context subkind");
    }
  } else if (al_truthy(xclStkP(v))) {
    return cons(st, "stack pointer stored outside the frame");
  } else if (((v === 2n) && (k === 2n))) {
    return cons(st, "secret stored into the public context struct");
  } else if (((v === 2n) && (k === 4n))) {
    return cons(st, "secret stored to pc-relative global memory");
  } else if (((v === 2n) && (k === 6n))) {
    return cons(st, "secret stored through a pointer that may alias context or global memory");
  } else if ((((vk === 3n) || (v === 0n)) && ((k === 2n) || (k === 4n) || (k === 6n)))) {
    return cons(st, "context/global pointer stored into public-read memory");
  } else if ((k === 5n)) {
    return cons(st, "secret-indexed memory access");
  } else {
    return cons(st, null);
  }
}

/** Join of the values of register keys ks starting from acc (-1 = no value yet). */
/** @param {bigint} acc @returns {bigint} */
function xclJkeys(st, ks, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    return xclJkeys(st, tail(ks), (() => {
      const v = xclRv(st, head(ks));
      if ((acc === -1n)) {
        return v;
      } else {
        return xclJoin(acc, v);
      }
    })());
  }
}

/** Write v to every key of ks (the flags key fk records only public/secret) and refresh the compare slots. */
/** @param {bigint} v @param {bigint} fk */
function xclWkeys(st, ks, v, fk) {
  if ((ks === null)) {
    return st;
  } else {
    const k = head(ks);
    const st1 = xclSet(st, k, ((k === fk) ? ((v === 2n) ? 2n : 1n) : v));
    const a = xclRv(st1, 81n);
    return xclWkeys((
      ((a >= 0n) && (!(k === fk)) && ((k === a) || (k === xclRv(st1, 82n))))
        ? xclSet(st1, 81n, -1n)
        : st1
    ), tail(ks), v, fk);
  }
}

/** Record the compare facts of ins (a b imm) or clear them when ins writes the flags without a compare. */
/** @param {bigint} fk */
function xclCmpSlots(st, ins, fk) {
  const c = al_at(ins, 10n);
  if ((!(c === null))) {
    return xclSet(xclSet(xclSet(st, 81n, al_at(c, 0n)), 82n, al_at(c, 1n)), 83n, al_at(c, 2n));
  } else if (al_truthy(member(fk, al_at(ins, 2n)))) {
    return xclSet(st, 81n, -1n);
  } else {
    return st;
  }
}

/**
 * Finish an instruction: write v to its destinations, zero its zero-destinations, store to memory when it writes
 * memory, refresh compare facts. Returns (pair state errors).
 */
/** @param {bigint} v */
function xclFinish(st, ins, v, av, errs) {
  const fk = al_at(av, 1n);
  const pk = ((al_len(av) > 4n) ? al_at(al_at(av, 4n), 0n) : 0n);
  const st1 = xclWkeys(st, al_at(ins, 2n), v, fk);
  const st2 = xclWkeys(st1, ((al_at(ins, 8n) === null) ? null : al_at(ins, 8n)), 1n, fk);
  const mem = al_at(ins, 4n);
  const r = (
    ((!(mem === null)) && (al_at(mem, 4n) >= 2n))
      ? xclStoreEx(st2, xclEa(st, mem), al_at(mem, 3n), v, xclRv(st, al_at(av, 0n)), pk)
      : cons(st2, null)
  );
  return cons(xclCmpSlots(head(r), ins, fk), ((tail(r) === null) ? errs : cons(tail(r), errs)));
}

/**
 * Value read through the load operand of ins (or `none` when it has none), failing closed on secret-indexed
 * addresses and (for secret-bearing leaves, pubm=nil) stack loads at or above the entry stack pointer
 * (except exact incoming caller stack-arg slots on 12-arg AEAD C-ABI shims).
 */
/** @param {boolean} pubm @returns {[bigint, unknown]} */
function xclMload(st, ins, pubm) {
  return xclMloadEx(st, ins, pubm, null, "");
}

/** Policy-aware variant of `xcl-mload`. */
/** @param {boolean} pubm @param {string} arch @returns {[bigint, unknown]} */
function xclMloadEx(st, ins, pubm, pol, arch) {
  const mem = al_at(ins, 4n);
  if (((mem === null) || (al_at(mem, 4n) === 2n))) {
    return cons(-1n, null);
  } else {
    const ea = xclEa(st, mem);
    const pk = ((pol === null) ? 0n : al_at(pol, 0n));
    if ((al_at(ea, 0n) === 5n)) {
      return cons(2n, "secret-indexed memory access");
    } else if (((al_at(ea, 0n) === 2n) && (al_at(ea, 2n) === 19n) && (!(al_at(mem, 4n) === 0n)))) {
      return cons(2n, "load from write-only CATCH_REC");
    } else if (((al_at(ea, 0n) === 2n) &&
      (al_at(ea, 2n) === 35n) &&
      ((!(pk === 7n)) || (al_at(ea, 1n) < 0n) || (al_wrap((al_at(ea, 1n) + al_at(mem, 3n))) > 120n)))) {
      return cons(2n, "TC save buffer load outside [0, 120)");
    } else if (((!al_truthy(pubm)) &&
      (al_at(ea, 0n) === 0n) &&
      (al_wrap((al_at(ea, 2n) + al_at(mem, 3n))) > 0n))) {
      if (((!(pol === null)) &&
        (al_at(ea, 1n) === al_at(ea, 2n)) &&
        al_truthy(xclShimStackArgOkP(arch, pol, al_at(ea, 1n), al_wrap((al_at(ea, 2n) + al_at(mem, 3n))))))) {
        return cons(1n, null);
      } else {
        return cons(2n, "stack load above the entry stack pointer");
      }
    } else {
      return cons((al_truthy(pubm) ? 1n : xclLoadEx(st, ea, al_at(mem, 3n), pubm, pk)), null);
    }
  }
}

/** Store-address check for stores whose value is computed later: a secret base/index is an error. */
function xclSaddrErr(st, ins) {
  const mem = al_at(ins, 4n);
  if (((!(mem === null)) && (al_at(mem, 4n) === 2n) && (al_at(xclEa(st, mem), 0n) === 5n))) {
    return "secret-indexed memory access";
  } else {
    return null;
  }
}

/**
 * Value of an add-immediate: stack offsets shift, context/global pointers downgrade to M (0) for HW leaves
 * (or stay C for slow trampolines/TC helpers `pk >= 6` so TCB+imm accesses remain classified as TCB).
 */
/** @param {bigint} v @param {bigint} imm @returns {bigint} */
function xclAddiV(v, imm) {
  return xclAddiVEx(v, imm, 0n);
}

/** Policy-aware variant of `xcl-addi-v` with strict provenance transitions for TCB/CATCH_REC/GLOBAL/TCB_HI. */
/** @param {bigint} v @param {bigint} imm @param {bigint} pk @returns {bigint} */
function xclAddiVEx(v, imm, pk) {
  if ((xclK(v) === 5n)) {
    return xclSpv(al_wrap((xclSplo(v) + imm)), al_wrap((xclSphi(v) + imm)));
  } else if ((v === 2n)) {
    return 2n;
  } else if (al_truthy(xclStkP(v))) {
    return 4n;
  } else if (((pk >= 6n) && (v === 11n))) {
    if (((imm === 8704n) || (imm === 66624n))) {
      return 19n;
    } else if ((imm >= 4096n)) {
      return 51n;
    } else {
      return 0n;
    }
  } else if (((pk === 6n) && (v === 51n))) {
    if (((imm === 512n) || (imm === 1088n))) {
      return 19n;
    } else if ((imm >= 0n)) {
      return 51n;
    } else {
      return 0n;
    }
  } else if (((pk === 6n) && (v === 19n) && (imm === 32n))) {
    return 19n;
  } else if (((pk >= 4n) && al_truthy(xclGlobalP(v)) && (imm >= 0n) && (imm < 4096n))) {
    return v;
  } else if (((xclK(v) === 3n) || (v === 0n))) {
    return 0n;
  } else if (((imm >= 0n) && (xclUb(v) >= 0n))) {
    return xclPv(al_wrap((xclUb(v) + imm)));
  } else {
    return 1n;
  }
}

/** Value of a register add a + b: a stack pointer plus a bounded public index widens its range. */
/** @param {bigint} a @param {bigint} b @returns {bigint} */
function xclAdd2V(a, b) {
  if (((a === 2n) || (b === 2n))) {
    return 2n;
  } else if (((xclK(a) === 5n) && (xclUb(b) >= 0n))) {
    return xclSpv(xclSplo(a), al_wrap((xclSphi(a) + xclUb(b))));
  } else if (((xclK(b) === 5n) && (xclUb(a) >= 0n))) {
    return xclSpv(xclSplo(b), al_wrap((xclSphi(b) + xclUb(a))));
  } else if (((xclUb(a) >= 0n) && (xclUb(b) >= 0n))) {
    return xclPv(al_wrap((xclUb(a) + xclUb(b))));
  } else {
    return xclNorm(xclJoin(a, b));
  }
}

/**
 * Value of `lea` of mem (materialized RIP-relative or context-derived addresses become M = 0 via xcl-norm/join;
 * for shims `pk >= 4`, RIP-relative becomes GLOBAL (27), and `[TCB + 0x2200/0x10440]` / `[CATCH_REC + 32]` become CATCH_REC (19)).
 */
/** @returns {bigint} */
function xclLeaV(st, mem) {
  return xclLeaVEx(st, mem, 0n);
}

/** Policy-aware variant of `xcl-lea-v`. */
/** @param {bigint} pk @returns {bigint} */
function xclLeaVEx(st, mem, pk) {
  const b = al_at(mem, 0n);
  const x = al_at(mem, 1n);
  const d = al_at(mem, 2n);
  const bv = ((b >= 0n) ? xclRv(st, b) : 1n);
  const xv = ((x >= 0n) ? xclRv(st, x) : xclPv(0n));
  if (((bv === 2n) || (xv === 2n))) {
    return 2n;
  } else if (((pk >= 4n) && (b === -2n))) {
    return 27n;
  } else if ((b === -2n)) {
    return 0n;
  } else if (((pk === 6n) && (bv === 11n) && (x < 0n))) {
    if (((d === 8704n) || (d === 66624n))) {
      return 19n;
    } else if ((d >= 4096n)) {
      return 51n;
    } else {
      return 0n;
    }
  } else if (((pk === 6n) && (bv === 19n) && (x < 0n) && (d === 32n))) {
    return 19n;
  } else if (((xclK(bv) === 5n) && (xclUb(xv) >= 0n))) {
    return xclSpv(al_wrap((xclSplo(bv) + d)), al_wrap((al_wrap((xclSphi(bv) + d)) + al_wrap((xclUb(xv) * al_at(mem, 5n))))));
  } else {
    return xclNorm(xclJoin(bv, xv));
  }
}

/** Push/pop/stos transfer: (pair state errors). */
/** @param {bigint} op */
function xclStepStack(st, ins, op, av) {
  const spk = al_at(av, 0n);
  const sp = xclRv(st, spk);
  if (((op < 10n) && (!((xclK(sp) === 5n) && (xclSplo(sp) === xclSphi(sp)))))) {
    return cons(st, ["push/pop with an untracked stack pointer"]);
  } else if ((op === 8n)) {
    const o = al_wrap((xclSplo(sp) - 8n));
    return xclFinish(xclSet(st, spk, xclSpv(o, o)), [0n, 0n, null, null, [spk, -1n, 0n, 8n, 2n, 1n], -1n, "", null, null, 0n, null, 0n], xclRv(st, head(al_at(ins, 3n))), av, null);
  } else if ((op === 9n)) {
    const o = xclSplo(sp);
    return cons(
      xclSet(xclSet(xclSet(st, spk, xclSpv(al_wrap((o + 8n)), al_wrap((o + 8n)))), head(al_at(ins, 2n)), xclLoad(st, [0n, o, o], 8n, null)), 81n, -1n),
      null
    );
  } else {
    const dv = xclRv(st, 7n);
    const cv = xclRv(st, 1n);
    if (((dv === 2n) || (cv === 2n))) {
      return cons(st, ["secret-indexed memory access"]);
    } else {
      const r = xclStore(st, (al_truthy(xclStkP(dv)) ? [1n, 0n, 0n] : ((dv === 0n) ? [6n, 0n, 0n] : ((dv === 3n) ? [2n, 0n, 0n] : [3n, 0n, 0n]))), 1n, xclRv(st, 0n), xclRv(st, spk));
      return cons(
        xclSet(xclSet(xclSet(head(r), 7n, xclNorm(dv)), 1n, xclPv(0n)), 81n, -1n),
        ((tail(r) === null) ? null : [tail(r)])
      );
    }
  }
}

/**
 * AArch64 has no red zone: tracked stack accesses must fit in the currently allocated frame
 * (except exact incoming caller stack-arg reads on 12-arg AEAD C-ABI shims).
 */
function xclA64FrameErr(st, ins, av) {
  const mem = al_at(ins, 4n);
  if (((mem === null) || (!(al_at(av, 0n) === 31n)))) {
    return null;
  } else {
    const ea = xclEa(st, mem);
    const k = al_at(ea, 0n);
    const sp = xclRv(st, 31n);
    const pol = ((al_len(av) > 4n) ? al_at(av, 4n) : null);
    if ((k === 1n)) {
      return "unbounded offset in AArch64 stack access";
    } else if (((k === 0n) &&
      (al_at(mem, 4n) === 1n) &&
      (!(pol === null)) &&
      (al_at(ea, 1n) === al_at(ea, 2n)) &&
      al_truthy(xclShimStackArgOkP("aarch64", pol, al_at(ea, 1n), al_wrap((al_at(ea, 2n) + al_at(mem, 3n))))))) {
      return null;
    } else if (((k === 0n) &&
      ((!(xclK(sp) === 5n)) ||
        (al_at(ea, 1n) < xclSphi(sp)) ||
        (al_wrap((al_at(ea, 2n) + al_at(mem, 3n))) > 0n)))) {
      return "stack access outside the allocated frame";
    } else {
      return null;
    }
  }
}

/** Transfer of one non-branch instruction under arch info av (vec spk fk vkeys pubm [pol arch]): (pair state errors). */
function xclStep(st, ins, av) {
  const op = al_at(ins, 1n);
  const fk = al_at(av, 1n);
  const pubm = al_at(av, 3n);
  const pol = ((al_len(av) > 4n) ? al_at(av, 4n) : null);
  const pk = ((pol === null) ? 0n : al_at(pol, 0n));
  const arch = ((al_len(av) > 5n) ? al_at(av, 5n) : "");
  const ml = xclMloadEx(st, ins, pubm, pol, arch);
  const lv = head(ml);
  const tcErr = xclShimTcRegErr(arch, pk, ins);
  const err = (
    al_truthy(tcErr)
      ? tcErr
      : al_or(xclA64FrameErr(st, ins, av), () => al_or(tail(ml), () => xclSaddrErr(st, ins)))
  );
  const e0 = ((err === null) ? null : [err]);
  const sv = xclJkeys(st, al_at(ins, 3n), ((lv === -1n) ? -1n : lv));
  const gv = ((sv === -1n) ? 1n : sv);
  if ((op === 14n)) {
    return cons(st, null);
  } else if ((op >= 8n)) {
    if ((op <= 10n)) {
      return xclStepStack(st, ins, op, av);
    } else if ((op === 11n)) {
      return xclFinish(st, ins, xclAddiVEx(xclRv(st, head(al_at(ins, 3n))), al_at(ins, 9n), pk), av, e0);
    } else if ((op === 12n)) {
      const lv_2 = xclLeaVEx(st, al_at(ins, 4n), pk);
      return xclFinish(st, ins, ((al_at(ins, 3n) === null) ? lv_2 : xclJoin(xclJkeys(st, al_at(ins, 3n), -1n), lv_2)), av, e0);
    } else if ((op === 13n)) {
      return xclFinish(st, ins, xclNorm(gv), av, ((gv === 2n) ? cons("bit scan of a secret operand", e0) : e0));
    } else if ((op === 16n)) {
      return xclFinish(st, ins, ((xclK(gv) === 1n) ? xclPv(al_at(ins, 9n)) : xclNorm(gv)), av, e0);
    } else if ((op === 17n)) {
      return xclFinish(st, ins, xclNorm(gv), av, ((xclRv(st, al_at(ins, 9n)) === 2n) ? cons("secret variable shift count", e0) : e0));
    } else {
      return xclFinish(st, ins, xclAdd2V(xclRv(st, head(al_at(ins, 3n))), xclRv(st, nth(1n, al_at(ins, 3n)))), av, e0);
    }
  } else if ((op === 2n)) {
    return xclFinish(st, ins, (((pk === 6n) && (al_at(ins, 9n) === 1n)) ? 14n : xclPv(al_at(ins, 9n))), av, e0);
  } else if ((op === 1n)) {
    return xclFinish(st, ins, (() => {
      const v = ((lv === -1n) ? xclRv(st, head(al_at(ins, 3n))) : lv);
      if (((xclK(v) === 6n) && (!(pk === 6n)))) {
        return 1n;
      } else {
        return v;
      }
    })(), av, e0);
  } else {
    return xclFinish(st, ins, xclNorm(gv), av, e0);
  }
}

/**
 * Refine the last unsigned compare a < b / a <= b on a branch edge (taken = t): class 1 jb/lo, 2 jae/hs, 3 jbe/ls,
 * 4 ja/hi.
 */
/** @param {boolean} taken */
function xclRefine(st, ins, taken) {
  const cls = al_at(ins, 9n);
  const a = xclRv(st, 81n);
  const lt = (al_truthy(taken) ? al_bool((cls === 1n)) : al_bool((cls === 2n)));
  const le = (al_truthy(taken) ? al_bool((cls === 3n)) : al_bool((cls === 4n)));
  if (((a < 0n) || (!(al_truthy(lt) || al_truthy(le))) || (!(xclK(xclRv(st, a)) === 1n)))) {
    return st;
  } else {
    const b = xclRv(st, 82n);
    const bound = ((b < 0n) ? xclRv(st, 83n) : xclUb(xclRv(st, b)));
    const nb = (al_truthy(lt) ? al_wrap((bound - 1n)) : bound);
    const ua = xclUb(xclRv(st, a));
    if ((bound < 0n)) {
      return st;
    } else {
      return xclSet(st, a, xclPv(((ua < 0n) ? xclMax(nb, 0n) : xclMin(ua, xclMax(nb, 0n)))));
    }
  }
}

/**
 * Record error msg at instruction i under category key k: a later message of the same instruction and category
 * (from a larger fixpoint state) replaces the earlier one.
 */
/** @param {bigint} i @param {string} k @param {string} msg */
function xclErrK(cx, i, k, msg) {
  const ins = ((cx.get("ins") ?? null).get(i) ?? null);
  const key = (al_str(i) + ":" + k);
  const m = ("+0x" + xclHex(((ins === null) ? (cx.get("size") ?? null) : al_at(ins, 11n))) + ((ins === null) ? "" : (" " + al_at(ins, 6n))) + ": " + msg);
  if ((cx.get("eset") ?? null).has(key)) {
    return mapPut(cx, "eset", mapPut((cx.get("eset") ?? null), key, m));
  } else {
    return mapPut(mapPut(cx, "eset", mapPut((cx.get("eset") ?? null), key, m)), "errs", cons(key, (cx.get("errs") ?? null)));
  }
}

/** Record error msg at instruction i (deduplicated by message). */
/** @param {bigint} i @param {string} msg */
function xclErr(cx, i, msg) {
  return xclErrK(cx, i, msg, msg);
}

/** Record every message of errs at instruction i. */
/** @param {bigint} i */
function xclErrs(cx, i, errs) {
  if ((errs === null)) {
    return cx;
  } else {
    return xclErrs(xclErr(cx, i, head(errs)), i, tail(errs));
  }
}

/**
 * Join st into the state of leader j0 with st's verdict count (widening after 64 visits) and queue that key when it
 * changed; a nil st (infeasible edge) is dropped.
 */
/** @param {bigint} j0 */
function xclProp(cx, j0, st) {
  if ((st === null)) {
    return cx;
  } else {
    const j = al_wrap((al_wrap((j0 * 8n)) + xclRv(st, 84n)));
    const sts = (cx.get("st") ?? null);
    const old = (sts.get(j) ?? null);
    const vis = al_wrap((1n + al_map_get_or((cx.get("vis") ?? null), j, 0n)));
    const cx1 = mapPut(cx, "vis", mapPut((cx.get("vis") ?? null), j, vis));
    if ((old === null)) {
      return mapPut(mapPut(cx1, "st", mapPut(sts, j, st)), "wl", cons(j, (cx1.get("wl") ?? null)));
    } else {
      const nw = xclSjoin(old, st, al_bool((vis > 64n)));
      if (al_truthy(xclSeq(nw, old))) {
        return cx1;
      } else {
        return mapPut(mapPut(cx1, "st", mapPut(sts, j, nw)), "wl", cons(j, (cx1.get("wl") ?? null)));
      }
    }
  }
}

/** Check that no branch can enter a verdict sequence after its first instruction. */
/** @param {bigint} lo @param {bigint} hi */
function xclVerdictLinear(lo, hi, leaders) {
  return (
    (lo > hi)
      ? true
      : ((!leaders.has(lo)) ? xclVerdictLinear(al_wrap((lo + 1n)), hi, leaders) : null)
  );
}

/**
 * The AArch64 ChaCha verdict must test both tag words from ctx+56. Pin the contiguous six-word sequence
 * (tag pointer load, two tag loads, two XORs, ORR); the only variable encoding is the CBZ target.
 */
/** @param {bigint} i @param {bigint} key */
function xclCcVerdict(cx, i, ins, st, key) {
  const sig = (cx.get("cc-verdict") ?? null);
  const off = al_wrap((al_at(ins, 11n) - 24n));
  return (
    (sig === null)
      ? true
      : (
        (off >= 0n)
          ? (
            (key === 8n)
              ? (
                (al_at(ins, 9n) === 10n)
                  ? (
                    (xclRv(st, 15n) === 3n)
                      ? (
                        al_truthy(xclVerdictLinear(al_wrap((i - 5n)), i, (cx.get("lead") ?? null)))
                          ? stringEqAt((cx.get("code") ?? null), al_wrap(((cx.get("base") ?? null) + off)), sig)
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
  );
}

/**
 * Check that a conditional branch tests public data, or directly tests a declared OR fold / vptest verdict.
 * Both x86-64 (jz/jnz only) and AArch64 (cbz/cbnz only) require a zero test with no edge bypassing the fold.
 */
/** @param {bigint} i */
function xclCondChk(cx, i, ins, st, prev) {
  const fk = al_at((cx.get("av") ?? null), 1n);
  const key = ((al_at(ins, 1n) === 3n) ? fk : head(al_at(ins, 3n)));
  if ((!(xclRv(st, key) === 2n))) {
    return cons(cx, null);
  } else if (((!(prev === null)) &&
    al_truthy(al_at(prev, 7n)) &&
    al_truthy(member(key, al_at(prev, 2n))) &&
    (al_at((cx.get("pol") ?? null), 1n) > 0n) &&
    al_truthy((
      al_equal((cx.get("arch") ?? null), "aarch64")
        ? (
          al_truthy(member(al_at(ins, 9n), [10n, 11n]))
            ? al_bool((!((cx.get("lead") ?? null).has(i))))
            : null
        )
        : (
          al_truthy(member(al_at(ins, 9n), [5n, 6n]))
            ? al_bool((!((cx.get("lead") ?? null).has(i))))
            : null
        )
    )) &&
    al_truthy(xclCcVerdict(cx, i, ins, st, key)))) {
    return cons(mapPut(cx, "vd", mapPut((cx.get("vd") ?? null), i, true)), true);
  } else {
    return cons(xclErr(cx, i, "conditional branch on secret data"), null);
  }
}

/**
 * Conditional branch at i: count a verdict on this path (failing when one path takes more than the declared number,
 * e.g. a verdict inside an early-exit compare loop), then propagate both refined edges (or check external shim edge).
 */
/** @param {bigint} i */
function xclWalkCbr(cx, i, ins, st, prev) {
  const r = xclCondChk(cx, i, ins, st, prev);
  const cx1 = head(r);
  const st1 = (al_truthy(tail(r)) ? xclSet(st, 84n, al_wrap((1n + xclRv(st, 84n)))) : st);
  const mx = al_at((cx.get("pol") ?? null), 1n);
  const tgt = al_at(ins, 5n);
  if ((al_truthy(tail(r)) && (xclRv(st1, 84n) > mx))) {
    return xclErr(cx1, i, ("verdict branch inside a loop or taken more than the declared " + al_str(mx) + " time(s) on one path"));
  } else {
    const stT = xclZref(xclRefine(st1, ins, true), ins, true);
    const stF = xclZref(xclRefine(st1, ins, null), ins, null);
    const cx2 = ((tgt === -2n) ? ((stT === null) ? cx1 : xclRetExt(cx1, i, stT)) : ((tgt === -3n) ? cx1 : xclProp(cx1, tgt, stT)));
    return xclProp(cx2, al_wrap((i + 1n)), stF);
  }
}

/**
 * Zero/nonzero refinement of a public register on a cbz/cbnz edge (slot 9: 10..13) or x86-64 `test r, r; je/jne`
 * edge (slot 9: 5 je, 6 jne with compare slot `st[83] == -2`): nil when the edge is infeasible.
 */
/** @param {boolean} taken */
function xclZref(st, ins, taken) {
  const cls = al_at(ins, 9n);
  if ((((cls === 5n) || (cls === 6n)) &&
    (xclRv(st, 81n) >= 0n) &&
    (xclRv(st, 82n) === -1n) &&
    (xclRv(st, 83n) === -2n))) {
    const r = xclRv(st, 81n);
    const v = xclRv(st, r);
    const zero = ((cls === 5n) ? taken : al_bool((!al_truthy(taken))));
    if ((al_truthy(zero) && (xclK(v) === 6n))) {
      return null;
    } else if (((!al_truthy(zero)) && (xclUb(v) === 0n))) {
      return null;
    } else {
      return st;
    }
  } else if (((cls < 10n) || (cls > 13n))) {
    return st;
  } else {
    const r = head(al_at(ins, 3n));
    const v = xclRv(st, r);
    const zero = (((cls & 1n) === 0n) ? taken : al_bool((!al_truthy(taken))));
    if ((al_truthy(zero) && (cls >= 12n))) {
      return st;
    } else if ((al_truthy(zero) && (xclK(v) === 6n))) {
      return null;
    } else if ((al_truthy(zero) && (xclK(v) === 1n))) {
      return xclSet(st, r, xclPv(0n));
    } else if (al_truthy(zero)) {
      return st;
    } else if ((xclUb(v) === 0n)) {
      return null;
    } else if ((v === 1n)) {
      return xclSet(st, r, 6n);
    } else {
      return st;
    }
  }
}

/** Register name of key k for diagnostics. */
/** @param {bigint} k @returns {string} */
function xclKname(cx, k) {
  if (al_equal((cx.get("arch") ?? null), "aarch64")) {
    if ((k >= 32n)) {
      return ("v" + al_str(al_wrap((k - 32n))));
    } else {
      return ("x" + al_str(k));
    }
  } else if ((k < 16n)) {
    return ("r" + al_str(k));
  } else if ((k < 48n)) {
    return ("xmm" + al_str(al_wrap((k - 16n))));
  } else {
    return ("ymm" + al_str(al_wrap((k - 48n))) + ".hi");
  }
}

/** Secret-holding keys among ks. */
function xclSecKeys(st, ks, acc) {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    return xclSecKeys(st, tail(ks), ((xclRv(st, head(ks)) === 2n) ? cons(head(ks), acc) : acc));
  }
}

/** ECC arithmetic leaves (`pk == 3`) and AArch64 TC helpers (`pk == 7`) must leave GPRs and flags free of secrets. */
/** @param {bigint} i */
function xclRetEcc(cx, i, st) {
  const pk = al_at((cx.get("pol") ?? null), 0n);
  if ((pk === 3n)) {
    const lim = (al_equal((cx.get("arch") ?? null), "aarch64") ? 31n : 16n);
    const ks = xclSecKeys(st, xclRange(0n, lim, [80n]), null);
    if ((ks === null)) {
      return cx;
    } else {
      return xclErrK(cx, i, "gpr", "missing zeroization: secret left in ECC registers or flags at ret");
    }
  } else if ((pk === 7n)) {
    const ks = xclSecKeys(st, [16n, 17n, 80n], null);
    if ((ks === null)) {
      return cx;
    } else {
      return xclErrK(cx, i, "gpr", "missing zeroization: secret left in TC helper scratch registers or flags at ret");
    }
  } else {
    return cx;
  }
}

/**
 * External transfer check (tail-jump `tgt == -2` or `alien_<op>` fallthrough): enforces `xcl-ret` plus zero secrets
 * in ALL GPRs and flags so a shim can never pass a secret scalar into a public-arg entry point or `rt_zc_*`.
 */
/** @param {bigint} i */
function xclRetExt(cx, i, st) {
  const cx1 = xclRet(cx, i, st);
  const lim = (al_equal((cx.get("arch") ?? null), "aarch64") ? 31n : 16n);
  const ks = xclSecKeys(st, xclRange(0n, lim, [80n]), null);
  if ((ks === null)) {
    return cx1;
  } else {
    return xclErrK(cx1, i, "ext-gpr", "secret left in GPR or flags across external shim transfer");
  }
}

/** Check stack balance, AArch64 link register taint, and the register and frame wipe requirements at each return. */
/** @param {bigint} i */
function xclRet(cx, i, st) {
  const av = (cx.get("av") ?? null);
  const sp = xclRv(st, al_at(av, 0n));
  const cx0 = ((sp === xclSpv(0n, 0n)) ? cx : xclErr(cx, i, "unbalanced stack pointer at ret"));
  const cx1 = (
    (al_equal((cx.get("arch") ?? null), "aarch64") && (xclRv(st, 30n) === 2n))
      ? xclErr(cx0, i, "secret link register x30 at ret")
      : cx0
  );
  const cx1_2 = xclRetEcc(cx1, i, st);
  const vs = xclSecKeys(st, append((cx.get("wipe-gprs") ?? null), al_at(av, 2n)), null);
  const cx2 = (
    (vs === null)
      ? cx1_2
      : xclErrK(cx1_2, i, "vec", ("missing zeroization: secret left in " + stringJoin(
        xclMapl(((k) => {
          return xclKname(cx, k);
        }), vs),
        ","
      ) + " at ret"))
  );
  const cs = xclSecKeysC(st, mapKeys(al_at(st, 1n)), null);
  if ((cs === null)) {
    return cx2;
  } else {
    return xclErrK(cx2, i, "stack", ("missing zeroization: " + al_str(xavListLen(cs)) + " stack cells hold secret data at ret (" + xclCellSpan(cs) + ")"));
  }
}

/** Secret frame cells among ks. */
function xclSecKeysC(st, ks, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    return xclSecKeysC(st, tail(ks), ((xclCget(st, head(ks)) === 2n) ? cons(head(ks), acc) : acc));
  }
}

/** "entry_sp-0x..+0x.." span of cells cs. */
/** @returns {string} */
function xclCellSpan(cs) {
  const lo = xclLmin(cs, head(cs));
  const hi = al_wrap((0n - xclLmin(xclMapl(((c) => {
    return al_wrap((0n - c));
  }), cs), al_wrap((0n - head(cs))))));
  return ("entry_sp-0x" + xclHex(al_wrap((0n - xclCoff(lo)))) + " .. entry_sp-0x" + xclHex(al_wrap((0n - xclCoff(hi)))));
}

/** Walk from instruction i with state st (prev = previous instruction of this walk). */
/** @param {bigint} i */
function xclWalk(cx, i, st, prev) {
  if ((i >= (cx.get("n") ?? null))) {
    if (al_truthy(xclShimFallthroughOkP(cx))) {
      return xclRetExt(cx, i, st);
    } else {
      return xclErr(cx, i, "execution falls off the end of the leaf");
    }
  } else {
    const ins = ((cx.get("ins") ?? null).get(i) ?? null);
    const op = al_at(ins, 1n);
    const pk = al_at((cx.get("pol") ?? null), 0n);
    const arch = (cx.get("arch") ?? null);
    const tcE = xclShimTcRegErr(arch, pk, ins);
    const thE = xclShimTcHelperErr(pk, ins);
    const cx0 = mapPut(cx, "seen", mapPut((cx.get("seen") ?? null), i, true));
    const cx1 = ((tcE === null) ? cx0 : xclErr(cx0, i, tcE));
    const cx_2 = ((thE === null) ? cx1 : xclErr(cx1, i, thE));
    if ((op === 7n)) {
      return xclErr(cx_2, i, ("forbidden or unmodeled instruction: " + al_at(ins, 6n)));
    } else if ((op === 6n)) {
      return xclRet(cx_2, i, st);
    } else if ((op === 5n)) {
      const tgt = al_at(ins, 5n);
      if ((tgt === -2n)) {
        return xclRetExt(cx_2, i, st);
      } else if ((tgt === -3n)) {
        return cx_2;
      } else {
        return xclProp(cx_2, tgt, st);
      }
    } else if (((op === 3n) || (op === 4n))) {
      return xclWalkCbr(cx_2, i, ins, st, prev);
    } else {
      const r = ((op === 18n) ? xclShimStepCall(st, ins, cx_2) : ((op >= 19n) ? xclShimStepOp(st, ins, i, cx_2) : xclStep(st, ins, (cx_2.get("av") ?? null))));
      const cm = (cx_2.get("catch-map") ?? null);
      const ci = ((cm === null) ? null : (cm.get(i) ?? null));
      const stNxt = (
        ((op === 12n) && (!(ci === null)) && pairp(al_at(ins, 2n)))
          ? xclSet(head(r), head(al_at(ins, 2n)), xclGlobalWithCi(ci))
          : head(r)
      );
      const cx1_2 = xclErrs(cx_2, i, tail(r));
      const cx2 = ((op === 18n) ? xclShimPropCatch(cx1_2, i, ins, stNxt) : cx1_2);
      const j = al_wrap((i + 1n));
      if ((cx2.get("lead") ?? null).has(j)) {
        return xclProp(cx2, j, stNxt);
      } else {
        return xclWalk(cx2, j, stNxt, ins);
      }
    }
  }
}

/** Run the worklist to a fixpoint (fails closed after `fuel` walks). */
/** @param {bigint} fuel */
function xclFix(cx, fuel) {
  const wl = (cx.get("wl") ?? null);
  if ((wl === null)) {
    return cx;
  } else if ((fuel <= 0n)) {
    return xclErr(mapPut(cx, "wl", null), 0n, "taint fixpoint did not converge");
  } else {
    const cx1 = mapPut(cx, "wl", tail(wl));
    return xclFix(xclWalk(cx1, (head(wl) >> 3n), ((cx1.get("st") ?? null).get(head(wl)) ?? null), null), al_wrap((fuel - 1n)));
  }
}

/** Instruction record constructor. */
/** @param {bigint} n @param {bigint} op @param {bigint} tgt @param {string} txt */
function xclIns(n, op, dsts, srcs, mem, tgt, txt) {
  return [n, op, dsts, srcs, mem, tgt, txt, null, null, 0n, null, 0n];
}

/** Forbidden / undecodable instruction of length n. */
/** @param {bigint} n @param {string} txt */
function xclBad(n, txt) {
  return xclIns(n, 7n, null, null, null, -1n, txt);
}

/** Public-constant instruction writing keys ds with constant imm (-1 = unknown). */
/** @param {bigint} n @param {bigint} imm @param {string} txt */
function xclPub(n, ds, imm, txt) {
  return vecSet(xclIns(n, 2n, ds, null, null, -1n, txt), 9n, imm);
}

/** Mem operand with width w and direction dir. */
/** @param {bigint} w @param {bigint} dir */
function xclMemw(m, w, dir) {
  return [al_at(m, 0n), al_at(m, 1n), al_at(m, 2n), w, dir, al_at(m, 5n)];
}

/** Decode loop: records (map idx -> ins), offsets (map off -> idx), errors; stops at the first undecodable byte. */
/** @param {string} code @param {bigint} p @param {bigint} end @param {bigint} base @param {bigint} addr @param {string} arch @param {bigint} i */
function xclDecLoop(code, p, end, base, addr, arch, i, im, om, errs) {
  if ((p >= end)) {
    return [im, om, i, errs];
  } else {
    const ins0 = (
      al_equal(arch, "aarch64")
        ? xclA64Dec(code, p, end, al_wrap((addr + al_wrap((p - base)))))
        : xclX86Dec(code, p, end, al_wrap((addr + al_wrap((p - base)))))
    );
    const n = al_at(ins0, 0n);
    const off = al_wrap((p - base));
    const ins = vecSet(ins0, 11n, off);
    const e = (((n <= 0n) || (al_wrap((p + n)) > end)) ? ("+0x" + xclHex(off) + ": truncated or undecodable instruction bytes") : ((al_at(ins, 1n) === 7n) ? ("+0x" + xclHex(off) + " " + al_at(ins, 6n) + ": forbidden or unmodeled instruction") : null));
    if (((n <= 0n) || (al_wrap((p + n)) > end))) {
      return [im, om, i, cons(e, errs)];
    } else {
      return xclDecLoop(code, al_wrap((p + n)), end, base, addr, arch, al_wrap((i + 1n)), mapPut(im, i, ins), mapPut(om, off, i), ((e === null) ? errs : cons(e, errs)));
    }
  }
}

/**
 * Resolve branch targets (absolute addresses -> instruction indices) and the leader set: (vec im lead errs).
 * For C-ABI shims (`pk >= 4`), also validates exact-allowlisted external branches and direct `call`/`bl` targets.
 */
/** @param {bigint} n @param {bigint} addr @param {bigint} i */
function xclResolve(im, om, n, addr, i, lead, errs) {
  return xclResolveEx(im, om, n, addr, i, lead, errs, "", [2n, 0n], null);
}

/** Policy- and symbol-aware branch/call resolver. */
/** @param {bigint} n @param {bigint} addr @param {bigint} i @param {string} arch */
function xclResolveEx(im, om, n, addr, i, lead, errs, arch, pol, asym) {
  if ((i >= n)) {
    return [im, lead, errs];
  } else {
    const ins = (im.get(i) ?? null);
    const op = al_at(ins, 1n);
    const pk = al_at(pol, 0n);
    const br = (al_bool((op === 3n)) || (al_bool((op === 4n)) || al_bool((op === 5n))));
    const ti = (al_truthy(br) ? (om.get(al_wrap((al_at(ins, 5n) - addr))) ?? null) : null);
    const lead1 = ((al_truthy(br) || (op === 6n)) ? mapPut(lead, al_wrap((i + 1n)), true) : lead);
    if (((pk < 4n) && (op >= 19n))) {
      return xclResolveEx(im, om, n, addr, al_wrap((i + 1n)), lead1, cons(
        ("+0x" + xclHex(al_at(ins, 11n)) + " " + al_at(ins, 6n) + ": forbidden or unmodeled instruction"),
        errs
      ), arch, pol, asym);
    } else if ((op === 18n)) {
      const tnm = ((asym === null) ? null : (asym.get(al_at(ins, 5n)) ?? null));
      const ck = ((pk >= 4n) ? xclShimCallKind(arch, pol, tnm) : null);
      if ((ck === null)) {
        return xclResolveEx(im, om, n, addr, al_wrap((i + 1n)), lead1, cons(
          ("+0x" + xclHex(al_at(ins, 11n)) + " " + al_at(ins, 6n) + (
            (pk < 4n)
              ? " (leaves must not call out): forbidden or unmodeled instruction"
              : (": unallowlisted call target " + ((tnm === null) ? ("0x" + xclHex(al_at(ins, 5n))) : tnm))
          )),
          errs
        ), arch, pol, asym);
      } else {
        return xclResolveEx(mapPut(im, i, vecSet(ins, 10n, ck)), om, n, addr, al_wrap((i + 1n)), lead1, errs, arch, pol, asym);
      }
    } else if ((!al_truthy(br))) {
      return xclResolveEx(im, om, n, addr, al_wrap((i + 1n)), lead1, errs, arch, pol, asym);
    } else if ((ti === null)) {
      const tnm = ((asym === null) ? null : (asym.get(al_at(ins, 5n)) ?? null));
      const ek = ((pk >= 4n) ? xclShimExtBranchKind(pol, op, tnm) : -1n);
      if ((ek < -1n)) {
        return xclResolveEx(mapPut(im, i, vecSet(ins, 5n, ek)), om, n, addr, al_wrap((i + 1n)), lead1, errs, arch, pol, asym);
      } else {
        return xclResolveEx(im, om, n, addr, al_wrap((i + 1n)), lead1, cons(
          ("+0x" + xclHex(al_at(ins, 11n)) + " " + al_at(ins, 6n) + ": branch target outside the leaf or inside an instruction"),
          errs
        ), arch, pol, asym);
      }
    } else {
      return xclResolveEx(mapPut(im, i, vecSet(ins, 5n, ti)), om, n, addr, al_wrap((i + 1n)), mapPut(lead1, ti, true), errs, arch, pol, asym);
    }
  }
}

/** The x86-64 ECC arithmetic leaves share the stricter register scrub policy and allow no verdict branches. */
function xclX64EccLeaves() {
  return [
    "rt_fe25519_mul_hw",
    "rt_fe25519_sq_hw",
    "rt_fe25519_add_hw",
    "rt_fe25519_sub_hw",
    "rt_p256_mont_mul_hw",
    "rt_p256_mont_sq_hw",
    "rt_p256_add_hw",
    "rt_p256_sub_hw",
    "rt_p256_dbl_hw",
    "rt_p256_madd_hw",
    "rt_fe25519_ed_dbl_hw",
    "rt_fe25519_ed_add_hw",
    "rt_ecc_lookup_hw",
    "rt_p384_mont_mul_hw",
    "rt_p384_mont_sq_hw",
    "rt_p384_add_hw",
    "rt_p384_sub_hw",
    "rt_p384_lookup_hw",
    "rt_mont_mul_hw",
    "rt_mont_sqr_hw",
    "rt_mont_gather_hw",
    "rt_mont_rmodn_hw"
  ];
}

/**
 * Policy of a known leaf: (vec kind max-verdicts [strict-cc or GPR wipe list]), or nil for unknown symbols. Kind 0 is a
 * probe (public inputs only), 1 is a context pointer in the first argument, 2 is pointer arguments, and 3 is
 * pointer arguments with the ECC register and flag scrub.
 */
/** @param {string} arch @param {string} name */
function xclPolicy(arch, name) {
  const tbl = (
    al_equal(arch, "aarch64")
      ? [
        ["rt_aead_hw_probe", 0n, 0n],
        ["rt_sha512_hw_probe", 0n, 0n],
        ["rt_pqc_hw_probe", 0n, 0n],
        ["rt_aead_aes128_ecb_hw", 1n, 0n, [1n, 2n, 3n, 4n, 9n]],
        ["rt_aead_aes_ecb_hw", 1n, 0n, [1n, 2n, 3n, 4n, 5n, 6n, 7n, 8n, 9n]],
        ["rt_aead_aes128_cbcmac_hw", 1n, 0n, [1n, 2n, 3n, 4n, 9n]],
        ["rt_aead_aes128_ctr_hw", 1n, 0n, [1n, 2n, 3n, 4n, 9n, 13n, 14n]],
        ["rt_aead_aes128_gcm_hw", 1n, 1n],
        ["rt_aead_aes256_gcm_hw", 1n, 1n],
        ["rt_aead_chacha20_avx2", 1n, 1n, sym("strict-cc")],
        ["rt_sha512_blocks_hw", 2n, 0n],
        ["rt_keccak1x_hw", 2n, 0n],
        ["rt_sha256_blocks_shani", 2n, 0n],
        ["rt_sha1_blocks_shani", 2n, 0n],
        ["rt_ntt_a64", 2n, 0n],
        ["rt_pqmul_a64", 2n, 0n]
      ]
      : [
        ["rt_aead_hw_probe", 0n, 0n],
        ["rt_sha512_hw_probe", 0n, 0n],
        ["rt_pqc_hw_probe", 0n, 0n],
        ["rt_aead_aes128_ecb_hw", 1n, 0n],
        ["rt_aead_aes_ecb_hw", 1n, 0n],
        ["rt_aead_aes128_cbcmac_hw", 1n, 0n],
        ["rt_aead_aes128_ctr_hw", 1n, 0n],
        ["rt_aead_aes128_gcm_hw", 1n, 1n],
        ["rt_aead_aes256_gcm_hw", 1n, 1n],
        ["rt_aead_chacha20_avx2", 1n, 1n],
        ["rt_aead_chacha20_avx512", 1n, 1n],
        ["rt_aead_aes256_gcm_siv_hw", 1n, 1n],
        ["rt_argon2_fill_block_avx512", 2n, 0n],
        ["rt_argon2_fill_block_avx2", 2n, 0n],
        ["rt_sha512_blocks_hw", 2n, 0n],
        ["rt_sha512_blocks_avx512", 2n, 0n],
        ["rt_keccak1x_hw", 2n, 0n],
        ["rt_keccak1x_avx512", 2n, 0n],
        ["rt_keccak1x_absorb_avx512", 2n, 0n],
        ["rt_keccak4x_hw", 2n, 0n],
        ["rt_ntt_avx2", 2n, 4n],
        ["rt_pqmul_avx2", 2n, 2n],
        ["rt_sha256_blocks_shani", 2n, 0n],
        ["rt_sha1_blocks_shani", 2n, 0n]
      ]
  );
  if ((al_equal(arch, "x86-64") &&
    (al_equal(name, "rt_ecc_hw_probe") || al_equal(name, "rt_modexp_hw_probe")))) {
    return [0n, 0n];
  } else if ((al_equal(arch, "x86-64") && al_truthy(member(name, xclX64EccLeaves())))) {
    return [3n, 0n];
  } else {
    const p = xclPolicyFind(tbl, name);
    if ((p === null)) {
      return xclShimPolicy(arch, name);
    } else {
      return p;
    }
  }
}

/** Linear lookup in a policy table. */
/** @param {string} name */
function xclPolicyFind(tbl, name) {
  if ((tbl === null)) {
    return null;
  } else if (al_equal(caar(tbl), name)) {
    const row = cdar(tbl);
    if ((tail(tail(row)) === null)) {
      return [head(row), nth(1n, row)];
    } else {
      return [head(row), nth(1n, row), nth(2n, row)];
    }
  } else {
    return xclPolicyFind(tail(tbl), name);
  }
}

/** Every known leaf (and C-ABI crypto shim) name of arch. */
/** @param {string} arch */
function xclKnownLeaves(arch) {
  return xavAppendFast(
    (
      al_equal(arch, "aarch64")
        ? [
          "rt_aead_hw_probe",
          "rt_sha512_hw_probe",
          "rt_pqc_hw_probe",
          "rt_aead_aes128_ecb_hw",
          "rt_aead_aes_ecb_hw",
          "rt_aead_aes128_cbcmac_hw",
          "rt_aead_aes128_ctr_hw",
          "rt_aead_aes128_gcm_hw",
          "rt_aead_aes256_gcm_hw",
          "rt_aead_chacha20_avx2",
          "rt_sha512_blocks_hw",
          "rt_keccak1x_hw",
          "rt_sha256_blocks_shani",
          "rt_sha1_blocks_shani",
          "rt_ntt_a64",
          "rt_pqmul_a64"
        ]
        : xavAppendFast(
          [
            "rt_aead_hw_probe",
            "rt_sha512_hw_probe",
            "rt_pqc_hw_probe",
            "rt_aead_aes128_ecb_hw",
            "rt_aead_aes_ecb_hw",
            "rt_aead_aes128_cbcmac_hw",
            "rt_aead_aes128_ctr_hw",
            "rt_aead_aes128_gcm_hw",
            "rt_aead_aes256_gcm_hw",
            "rt_aead_chacha20_avx2",
            "rt_aead_chacha20_avx512",
            "rt_aead_aes256_gcm_siv_hw",
            "rt_argon2_fill_block_avx512",
            "rt_argon2_fill_block_avx2",
            "rt_sha512_blocks_hw",
            "rt_sha512_blocks_avx512",
            "rt_keccak1x_hw",
            "rt_keccak1x_avx512",
            "rt_keccak1x_absorb_avx512",
            "rt_keccak4x_hw",
            "rt_ntt_avx2",
            "rt_pqmul_avx2",
            "rt_sha256_blocks_shani",
            "rt_sha1_blocks_shani",
            "rt_ecc_hw_probe",
            "rt_modexp_hw_probe"
          ],
          xclX64EccLeaves()
        )
    ),
    xclShimKnownNames(arch)
  );
}

/** Arch info (vec sp-key flags-key vector-keys pubm [pol arch]) for policy kind pk. */
/** @param {string} arch @param {bigint} pk */
function xclAv(arch, pk) {
  if (al_equal(arch, "aarch64")) {
    return [31n, 80n, xclRange(32n, 64n, null), al_bool((pk === 0n))];
  } else {
    return [4n, 80n, xclRange(16n, 80n, null), al_bool((pk === 0n))];
  }
}

/** Policy-carrying variant of `xcl-av` used inside `xcl-audit-ex`. */
// local
/** @param {string} arch */
function xclAvPol(arch, pol) {
  const pk = al_at(pol, 0n);
  if (al_equal(arch, "aarch64")) {
    return [31n, 80n, xclRange(32n, 64n, null), al_bool((pk === 0n)), pol, arch];
  } else {
    return [4n, 80n, xclRange(16n, 80n, null), al_bool((pk === 0n)), pol, arch];
  }
}

/** List of (f x) for every x of xs. */
function xclMapl(f, xs) {
  return xclMaplLoop(f, xs, null);
}

/** Accumulating loop of `xcl-mapl`. */
function xclMaplLoop(f, xs, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xclMaplLoop(f, tail(xs), cons(f(head(xs)), acc));
  }
}

/** Minimum of the integers xs and m. */
/** @param {bigint} m @returns {bigint} */
function xclLmin(xs, m) {
  if ((xs === null)) {
    return m;
  } else {
    return xclLmin(tail(xs), xclMin(m, head(xs)));
  }
}

/** Print every string of xs indented. */
/** @caps !io */
function xclPrintAll(xs) {
  if ((xs === null)) {
    return 0n;
  } else {
    print(("  " + head(xs)));
    return xclPrintAll(tail(xs));
  }
}

/** Integers lo..hi-1. */
/** @param {bigint} lo @param {bigint} hi */
function xclRange(lo, hi, acc) {
  if ((lo >= hi)) {
    return reverse(acc);
  } else {
    return xclRange(al_wrap((lo + 1n)), hi, cons(lo, acc));
  }
}

/** Fail closed on instructions that no path reaches (other than nop padding): they may be inline data. */
/** @param {bigint} i @param {bigint} n */
function xclUnreached(cx, i, n, acc) {
  if ((i < n)) {
    return xclUnreached(cx, al_wrap((i + 1n)), n, (
      ((cx.get("seen") ?? null).has(i) ||
        (al_at(((cx.get("ins") ?? null).get(i) ?? null), 1n) === 14n))
        ? acc
        : cons(i, acc)
    ));
  } else if ((acc === null)) {
    return cx;
  } else {
    return xclErr(cx, head(reverse(acc)), (al_str(xavListLen(acc)) + " unreachable non-padding instruction(s) (possible inline data)"));
  }
}

/** Context map from a flat key/value list. */
function xclCxNew(kv, m) {
  if ((kv === null)) {
    return m;
  } else {
    return xclCxNew(tail(tail(kv)), mapPut(m, head(kv), head(tail(kv))));
  }
}

/** Insert every leader index of `xs` into leader map `m`. */
// local
function xclAddLeaders(m, xs) {
  if ((xs === null)) {
    return m;
  } else {
    return xclAddLeaders(mapPut(m, head(xs), true), tail(xs));
  }
}

/** Audit the leaf bytes code[p, p + size) at address addr: (vec ok-p errors n-insns n-verdicts). */
/** @param {string} code @param {bigint} p @param {bigint} size @param {bigint} addr @param {string} arch @param {string} sym_2 */
function xclAudit(code, p, size, addr, arch, sym_2, pol) {
  return xclAuditEx(code, p, size, addr, arch, sym_2, pol, null, null);
}

/** Symbol- and relocation-aware leaf/shim audit: `asym` maps address -> ELF symbol name, `relas` carries `.rela.text`. */
/** @param {string} code @param {bigint} p @param {bigint} size @param {bigint} addr @param {string} arch @param {string} sym_2 */
function xclAuditEx(code, p, size, addr, arch, sym_2, pol, asym, relas) {
  const d = xclDecLoop(code, p, al_wrap((p + size)), p, addr, arch, 0n, new Map(), new Map(), null);
  const n = al_at(d, 2n);
  const pk = al_at(pol, 0n);
  const r = xclResolveEx(al_at(d, 0n), al_at(d, 1n), n, addr, 0n, mapPut(new Map(), 0n, true), al_at(d, 3n), arch, pol, asym);
  const rc = xclShimCheckRelas(relas, al_at(r, 0n), al_at(d, 1n), n, addr, size, arch, pk, asym);
  const rErrs = xavAppendFast(al_at(rc, 2n), al_at(r, 2n));
  const lead = xclAddLeaders(al_at(r, 1n), al_at(rc, 1n));
  const av = xclAvPol(arch, pol);
  const ctxk = (al_equal(arch, "aarch64") ? 0n : 7n);
  const initRegs = ((pk === 1n) ? [cons(ctxk, 3n)] : ((pk === 7n) ? [cons(28n, 11n), cons(9n, 35n)] : ((al_equal(arch, "x86-64") &&
    (al_equal(sym_2, "rt_p256_madd_hw") ||
      al_equal(sym_2, "rt_fe25519_ed_add_hw") ||
      al_equal(sym_2, "rt_mont_gather_hw") ||
      al_equal(sym_2, "rt_p384_lookup_hw"))) ? [cons(2n, 2n)] : ((al_equal(arch, "x86-64") && al_equal(sym_2, "rt_ecc_lookup_hw")) ? [cons(8n, 2n)] : null))));
  const st0 = xclInitSt(al_at(av, 0n), initRegs);
  const extra = (((pk < 4n) && (al_len(pol) > 2n)) ? al_at(pol, 2n) : null);
  const strictCc = al_eq(extra, sym("strict-cc"));
  const ccSig = (
    al_truthy(strictCc)
      ? xclUnhex("ee1d40f9 c60140f9 c70540f9 080106ca 290107ca 080109aa", 0n, null)
      : null
  );
  const cx0 = xclCxNew([
    "cc-verdict",
    ccSig,
    "wipe-gprs",
    (al_truthy(strictCc) ? null : extra),
    "code",
    code,
    "base",
    p,
    "addr",
    addr,
    "asym",
    asym,
    "catch-map",
    al_at(rc, 0n),
    "ins",
    al_at(r, 0n),
    "n",
    n,
    "lead",
    lead,
    "st",
    mapPut(new Map(), 0n, st0),
    "vis",
    new Map(),
    "wl",
    [0n],
    "errs",
    null,
    "eset",
    new Map(),
    "vd",
    new Map(),
    "seen",
    new Map(),
    "pol",
    pol,
    "av",
    av,
    "arch",
    arch,
    "sym",
    sym_2,
    "size",
    size
  ], new Map());
  const cx = (((n === 0n) || (!(rErrs === null))) ? cx0 : xclFix(cx0, 400000n));
  const cx_2 = (((n === 0n) || (!(rErrs === null))) ? cx : xclUnreached(cx, 0n, n, null));
  const nv = xavListLen(mapKeys((cx_2.get("vd") ?? null)));
  const errs = xclMapl(((e) => {
    return (sym_2 + e);
  }), xavAppendFast(
    reverse(rErrs),
    xclMapl(((k) => {
      return ((cx_2.get("eset") ?? null).get(k) ?? null);
    }), reverse((cx_2.get("errs") ?? null)))
  ));
  const errs2 = ((n === 0n) ? cons((sym_2 + ": empty leaf"), errs) : ((nv > al_at(pol, 1n)) ? cons(
    (sym_2 + ": " + al_str(nv) + " verdict branches exceed the declared " + al_str(al_at(pol, 1n))),
    errs
  ) : errs));
  return [al_bool((errs2 === null)), errs2, n, nv];
}

/** Signed 8-bit and 32-bit immediates at byte q. */
/** @param {string} code @param {bigint} q @returns {bigint} */
function xclS8(code, q) {
  const b = al_at(code, q);
  if ((b >= 128n)) {
    return al_wrap((b - 256n));
  } else {
    return b;
  }
}

/** @param {string} code @param {bigint} q @returns {bigint} */
function xclS32(code, q) {
  const u = bytesU32At(code, q);
  if ((u >= 2147483648n)) {
    return al_wrap((u - 4294967296n));
  } else {
    return u;
  }
}

/** ModRM displacement tail: (vec nbytes mod reg rmreg mem) with mem (vec base index disp 0 0 scale). */
/** @param {string} code @param {bigint} p @param {bigint} end @param {bigint} md @param {bigint} rg @param {bigint} base @param {bigint} idx @param {bigint} sc @param {bigint} nb */
function xclDisp(code, p, end, md, rg, base, idx, sc, nb) {
  if ((md === 0n)) {
    return [nb, md, rg, -1n, [base, idx, 0n, 0n, 0n, sc]];
  } else if ((md === 1n)) {
    if ((p >= end)) {
      return null;
    } else {
      return [al_wrap((nb + 1n)), md, rg, -1n, [base, idx, xclS8(code, p), 0n, 0n, sc]];
    }
  } else {
    if ((al_wrap((p + 4n)) > end)) {
      return null;
    } else {
      return [al_wrap((nb + 4n)), md, rg, -1n, [base, idx, xclS32(code, p), 0n, 0n, sc]];
    }
  }
}

/** SIB byte at p. */
/** @param {string} code @param {bigint} p @param {bigint} end @param {bigint} md @param {bigint} rg @param {bigint} bx @param {bigint} xx */
function xclSib(code, p, end, md, rg, bx, xx) {
  if ((p >= end)) {
    return null;
  } else {
    const s = al_at(code, p);
    const sc = al_wrap((1n << ((s >> 6n) & 63n)));
    const ix = (((s >> 3n) & 7n) | xx);
    const bs = (s & 7n);
    const idx = ((ix === 4n) ? -1n : ix);
    if (((md === 0n) && (bs === 5n))) {
      if ((al_wrap((p + 5n)) > end)) {
        return null;
      } else {
        return [6n, 0n, rg, -1n, [-1n, idx, xclS32(code, al_wrap((p + 1n))), 0n, 0n, sc]];
      }
    } else {
      return xclDisp(code, al_wrap((p + 1n)), end, md, rg, (bs | bx), idx, sc, 2n);
    }
  }
}

/** ModRM (+ SIB + displacement) at q under REX bits rex: (vec nbytes mod reg rmreg mem), nil when truncated. */
/** @param {string} code @param {bigint} q @param {bigint} end @param {bigint} rex */
function xclModrm(code, q, end, rex) {
  if ((q >= end)) {
    return null;
  } else {
    const m = al_at(code, q);
    const md = (m >> 6n);
    const rg = (((m >> 3n) & 7n) | (((rex & 4n) === 0n) ? 0n : 8n));
    const rm = (m & 7n);
    const bx = (((rex & 1n) === 0n) ? 0n : 8n);
    const xx = (((rex & 2n) === 0n) ? 0n : 8n);
    if ((md === 3n)) {
      return [1n, 3n, rg, (rm | bx), null];
    } else if ((rm === 4n)) {
      return xclSib(code, al_wrap((q + 1n)), end, md, rg, bx, xx);
    } else if (((md === 0n) && (rm === 5n))) {
      if ((al_wrap((q + 5n)) > end)) {
        return null;
      } else {
        return [5n, 0n, rg, -1n, [-2n, -1n, xclS32(code, al_wrap((q + 1n))), 0n, 0n, 1n]];
      }
    } else {
      return xclDisp(code, al_wrap((q + 1n)), end, md, rg, (rm | bx), -1n, 1n, 1n);
    }
  }
}

/** Byte register key: without any REX prefix, 4..7 name ah..bh (parts of rax..rbx). */
/** @param {bigint} r @param {bigint} rex @returns {bigint} */
function xclB8(r, rex) {
  if (((rex === 0n) && (r >= 4n) && (r < 8n))) {
    return al_wrap((r - 4n));
  } else {
    return r;
  }
}

/** GPR operand width from prefixes. */
/** @param {bigint} pf @param {bigint} rex @returns {bigint} */
function xclOw(pf, rex) {
  if ((!((rex & 8n) === 0n))) {
    return 8n;
  } else if ((!((pf & 1n) === 0n))) {
    return 2n;
  } else {
    return 4n;
  }
}

/**
 * Instruction over ModRM operand E (register keys ekl in register form): E is read when er and written when ew,
 * plus destination keys ds and source keys ss.
 */
/** @param {bigint} n @param {bigint} op @param {bigint} w @param {string} txt */
function xclEop(n, op, mr, ekl, w, er, ew, ds, ss, txt) {
  if ((al_at(mr, 1n) === 3n)) {
    return xclIns(n, op, (al_truthy(ew) ? xavAppendFast(ekl, ds) : ds), (al_truthy(er) ? xavAppendFast(ekl, ss) : ss), null, -1n, txt);
  } else {
    return xclIns(n, op, ds, ss, xclMemw(al_at(mr, 4n), w, ((al_truthy(er) && al_truthy(ew)) ? 3n : (al_truthy(ew) ? 2n : 1n))), -1n, txt);
  }
}

/** Base and index register keys of mem (pc-relative and absent ones dropped). */
function xclMregs(m) {
  return xavAppendFast(
    ((al_at(m, 0n) >= 0n) ? [al_at(m, 0n)] : null),
    ((al_at(m, 1n) >= 0n) ? [al_at(m, 1n)] : null)
  );
}

/** Mark ins as a verdict-capable OR fold / vptest. */
function xclVd(ins) {
  return vecSet(ins, 7n, true);
}

/** Condition class of x86 condition code cc for compare refinement (1..4) and verdict zero-test (5=jz, 6=jnz). */
/** @param {bigint} cc @returns {bigint} */
function xclX86Cls(cc) {
  if ((cc === 2n)) {
    return 1n;
  } else if ((cc === 3n)) {
    return 2n;
  } else if ((cc === 6n)) {
    return 3n;
  } else if ((cc === 7n)) {
    return 4n;
  } else if ((cc === 4n)) {
    return 5n;
  } else if ((cc === 5n)) {
    return 6n;
  } else {
    return 0n;
  }
}

/** Conditional branch record. */
/** @param {bigint} n @param {bigint} tgt @param {bigint} cls @param {string} txt */
function xclJcc(n, tgt, cls, txt) {
  return vecSet(xclIns(n, 3n, null, [80n], null, tgt, txt), 9n, cls);
}

/** Prefix scanner: pf bits 1 = 66, 2 = F2, 4 = F3, 8 = GS (0x65), 16 = LOCK (0xF0); rex = 256 | REX byte. */
/** @param {string} code @param {bigint} p0 @param {bigint} q @param {bigint} end @param {bigint} addr @param {bigint} pf @param {bigint} rex */
function xclX86Pfx(code, p0, q, end, addr, pf, rex) {
  if (((q >= end) || (al_wrap((q - p0)) > 14n))) {
    return xclBad(0n, "truncated");
  } else {
    const b = al_at(code, q);
    if ((b === 102n)) {
      return xclX86Pfx(code, p0, al_wrap((q + 1n)), end, addr, (pf | 1n), 0n);
    } else if ((b === 242n)) {
      return xclX86Pfx(code, p0, al_wrap((q + 1n)), end, addr, (pf | 2n), 0n);
    } else if ((b === 243n)) {
      return xclX86Pfx(code, p0, al_wrap((q + 1n)), end, addr, (pf | 4n), 0n);
    } else if ((b === 101n)) {
      return xclX86Pfx(code, p0, al_wrap((q + 1n)), end, addr, (pf | 8n), 0n);
    } else if ((b === 240n)) {
      return xclX86Pfx(code, p0, al_wrap((q + 1n)), end, addr, (pf | 16n), 0n);
    } else if (((b >= 64n) && (b <= 79n))) {
      return xclX86Pfx(code, p0, al_wrap((q + 1n)), end, addr, pf, (256n | b));
    } else if ((!((pf & 8n) === 0n))) {
      return xclX86GsDec(code, p0, q, end, pf, rex, b);
    } else if ((!((pf & 16n) === 0n))) {
      return xclX86LockDec(code, p0, q, end, pf, rex);
    } else if (((b === 196n) || (b === 197n))) {
      if (((!(pf === 0n)) || (!(rex === 0n)))) {
        return xclBad(1n, "prefixed VEX");
      } else {
        return xclX86Vex(code, p0, q, end);
      }
    } else if ((b === 98n)) {
      if (((!(pf === 0n)) || (!(rex === 0n)))) {
        return xclBad(1n, "prefixed EVEX");
      } else {
        return xclX86Evex(code, p0, q, end);
      }
    } else if ((b === 15n)) {
      return xclX860f(code, p0, al_wrap((q + 1n)), end, addr, pf, rex);
    } else {
      return xclX861b(code, p0, q, end, addr, pf, rex, b);
    }
  }
}

/** Decode one x86-64 instruction at p (virtual address addr). */
/** @param {string} code @param {bigint} p @param {bigint} end @param {bigint} addr */
function xclX86Dec(code, p, end, addr) {
  return xclX86Pfx(code, p, p, end, addr, 0n, 0n);
}

/** Integer ALU source keys: adc / sbb (k = 2, 3) also read the flags. */
/** @param {bigint} k */
function xclAluSs(k, ss) {
  if (((k === 2n) || (k === 3n))) {
    return cons(80n, ss);
  } else {
    return ss;
  }
}

/** Mnemonic of ALU group index k. */
/** @param {bigint} k @returns {string} */
function xclAluName(k) {
  return nth(k, ["add", "or", "adc", "sbb", "and", "sub", "xor", "cmp"]);
}

/** ALU opcodes 00..3D (forms E,G / G,E / AL|eAX,imm). */
/** @param {string} code @param {bigint} p0 @param {bigint} q @param {bigint} end @param {bigint} pf @param {bigint} rex @param {bigint} b */
function xclX86Alu(code, p0, q, end, pf, rex, b) {
  const k = (b >> 3n);
  const form = (b & 7n);
  const byte = al_bool(((form & 1n) === 0n));
  const nm = xclAluName(k);
  if ((form >= 4n)) {
    const isz = (al_truthy(byte) ? 1n : ((xclOw(pf, rex) === 2n) ? 2n : 4n));
    const n = al_wrap((al_wrap((q - p0)) + al_wrap((1n + isz))));
    if ((al_wrap((p0 + n)) > end)) {
      return xclBad(0n, "truncated");
    } else if ((k === 7n)) {
      return xclIns(n, 0n, [80n], [0n], null, -1n, nm);
    } else {
      return xclIns(n, 0n, [0n, 80n], xclAluSs(k, [0n]), null, -1n, nm);
    }
  } else {
    const mr = xclModrm(code, al_wrap((q + 1n)), end, rex);
    if ((mr === null)) {
      return xclBad(0n, "truncated");
    } else {
      const n = al_wrap((al_wrap((q - p0)) + al_wrap((1n + al_at(mr, 0n)))));
      const w = (al_truthy(byte) ? 1n : xclOw(pf, rex));
      const gk = (al_truthy(byte) ? xclB8(al_at(mr, 2n), rex) : al_at(mr, 2n));
      const ek = (al_truthy(byte) ? xclB8(al_at(mr, 3n), rex) : al_at(mr, 3n));
      const edst = al_bool((form < 2n));
      const r3 = al_bool((al_at(mr, 1n) === 3n));
      if ((al_truthy(r3) && ((k === 5n) || (k === 6n)) && (gk === ek) && (w >= 4n))) {
        return xclPub(n, [ek, 80n], 0n, nm);
      } else if ((al_truthy(r3) && (k === 0n) && (w === 8n))) {
        return xclIns(n, 15n, [(al_truthy(edst) ? ek : gk), 80n], [ek, gk], null, -1n, nm);
      } else if ((k === 7n)) {
        const ins = xclEop(n, 0n, mr, [ek], w, true, null, [80n], [gk], nm);
        if ((al_truthy(r3) && (w === 8n))) {
          return vecSet(ins, 10n, [(al_truthy(edst) ? ek : gk), (al_truthy(edst) ? gk : ek), 0n]);
        } else {
          return ins;
        }
      } else {
        const ins = (
          al_truthy(edst)
            ? xclEop(n, 0n, mr, [ek], w, true, true, [80n], xclAluSs(k, [gk]), nm)
            : xclEop(n, 0n, mr, [ek], w, true, null, [gk, 80n], xclAluSs(k, [gk]), nm)
        );
        if ((al_truthy(r3) && (k === 1n) && (w === 8n) && (!(gk === ek)))) {
          return xclVd(ins);
        } else {
          return ins;
        }
      }
    }
  }
}

/** Group 1 (80, 81, 83): ALU E, imm; add/sub of a register is an add-immediate (tracks stack offsets and bounds). */
/** @param {string} code @param {bigint} p0 @param {bigint} q @param {bigint} end @param {bigint} pf @param {bigint} rex @param {bigint} b */
function xclX86Grp1(code, p0, q, end, pf, rex, b) {
  const mr = xclModrm(code, al_wrap((q + 1n)), end, rex);
  if (((mr === null) || (b === 130n))) {
    return xclBad(0n, "truncated or invalid group 1");
  } else {
    const byte = al_bool((b === 128n));
    const isz = ((b === 129n) ? ((xclOw(pf, rex) === 2n) ? 2n : 4n) : 1n);
    const ip = al_wrap((al_wrap((q + 1n)) + al_at(mr, 0n)));
    const n = al_wrap((al_wrap((ip - p0)) + isz));
    const imm = ((al_wrap((ip + isz)) > end) ? 0n : ((isz === 4n) ? xclS32(code, ip) : ((isz === 1n) ? xclS8(code, ip) : (() => {
      const u = bytesU16At(code, ip);
      if ((u >= 32768n)) {
        return al_wrap((u - 65536n));
      } else {
        return u;
      }
    })())));
    const k = (al_at(mr, 2n) & 7n);
    const w = (al_truthy(byte) ? 1n : xclOw(pf, rex));
    const r3 = al_bool((al_at(mr, 1n) === 3n));
    const ek = (al_truthy(byte) ? xclB8(al_at(mr, 3n), rex) : al_at(mr, 3n));
    const nm = xclAluName(k);
    if ((al_wrap((ip + isz)) > end)) {
      return xclBad(0n, "truncated");
    } else if ((k === 7n)) {
      const ins = xclEop(n, 0n, mr, [ek], w, true, null, [80n], null, nm);
      if ((al_truthy(r3) && (w === 8n) && (imm >= 0n))) {
        return vecSet(ins, 10n, [ek, -1n, imm]);
      } else {
        return ins;
      }
    } else if ((al_truthy(r3) && (w === 8n) && ((k === 0n) || (k === 5n)))) {
      return vecSet(xclIns(n, 11n, [ek, 80n], [ek], null, -1n, nm), 9n, ((k === 5n) ? al_wrap((0n - imm)) : imm));
    } else {
      return xclEop(n, 0n, mr, [ek], w, true, true, [80n], xclAluSs(k, null), nm);
    }
  }
}

/** Shift group 2 (C0, C1, D0..D3): E <- shift(E) (D2/D3 count in cl); flags are read because a zero count keeps them. */
/** @param {string} code @param {bigint} p0 @param {bigint} q @param {bigint} end @param {bigint} pf @param {bigint} rex @param {bigint} b */
function xclX86Grp2(code, p0, q, end, pf, rex, b) {
  const mr = xclModrm(code, al_wrap((q + 1n)), end, rex);
  if ((mr === null)) {
    return xclBad(0n, "truncated");
  } else {
    const byte = (al_bool((b === 192n)) || (al_bool((b === 208n)) || al_bool((b === 210n))));
    const isz = ((b < 194n) ? 1n : 0n);
    const n = al_wrap((al_wrap((q - p0)) + al_wrap((1n + al_wrap((al_at(mr, 0n) + isz))))));
    const ek = (al_truthy(byte) ? xclB8(al_at(mr, 3n), rex) : al_at(mr, 3n));
    if ((al_wrap((p0 + n)) > end)) {
      return xclBad(0n, "truncated");
    } else {
      const ins = xclEop(n, ((b >= 210n) ? 17n : 0n), mr, [ek], (al_truthy(byte) ? 1n : xclOw(pf, rex)), true, true, [80n], ((b >= 210n) ? [1n, 80n] : [80n]), "shift");
      if ((b >= 210n)) {
        return vecSet(ins, 9n, 1n);
      } else {
        return ins;
      }
    }
  }
}

/** Group 3 (F6, F7): test imm / not / neg / mul / imul; div and idiv are forbidden (variable latency). */
/** @param {string} code @param {bigint} p0 @param {bigint} q @param {bigint} end @param {bigint} pf @param {bigint} rex @param {bigint} b */
function xclX86Grp3(code, p0, q, end, pf, rex, b) {
  const mr = xclModrm(code, al_wrap((q + 1n)), end, rex);
  if ((mr === null)) {
    return xclBad(0n, "truncated");
  } else {
    const byte = al_bool((b === 246n));
    const k = (al_at(mr, 2n) & 7n);
    const isz = ((k < 2n) ? (al_truthy(byte) ? 1n : ((xclOw(pf, rex) === 2n) ? 2n : 4n)) : 0n);
    const n = al_wrap((al_wrap((q - p0)) + al_wrap((1n + al_wrap((al_at(mr, 0n) + isz))))));
    const w = (al_truthy(byte) ? 1n : xclOw(pf, rex));
    const ek = [(al_truthy(byte) ? xclB8(al_at(mr, 3n), rex) : al_at(mr, 3n))];
    if ((al_wrap((p0 + n)) > end)) {
      return xclBad(0n, "truncated");
    } else if ((k < 2n)) {
      return xclEop(n, 0n, mr, ek, w, true, null, [80n], null, "test");
    } else if ((k === 2n)) {
      return xclEop(n, 0n, mr, ek, w, true, true, null, null, "not");
    } else if ((k === 3n)) {
      return xclEop(n, 0n, mr, ek, w, true, true, [80n], null, "neg");
    } else if ((k < 6n)) {
      return xclEop(n, 0n, mr, ek, w, true, null, (al_truthy(byte) ? [0n, 80n] : [0n, 2n, 80n]), ((w === 2n) ? [0n, 2n] : [0n]), "mul");
    } else {
      return xclBad(n, ((k === 6n) ? "div (variable-latency divide)" : "idiv (variable-latency divide)"));
    }
  }
}

/** Groups 4/5 (FE, FF): inc / dec / push; call and jmp through registers or memory are forbidden. */
/** @param {string} code @param {bigint} p0 @param {bigint} q @param {bigint} end @param {bigint} pf @param {bigint} rex @param {bigint} b */
function xclX86Grp5(code, p0, q, end, pf, rex, b) {
  const mr = xclModrm(code, al_wrap((q + 1n)), end, rex);
  if ((mr === null)) {
    return xclBad(0n, "truncated");
  } else {
    const k = (al_at(mr, 2n) & 7n);
    const n = al_wrap((al_wrap((q - p0)) + al_wrap((1n + al_at(mr, 0n)))));
    const byte = al_bool((b === 254n));
    const ek = (al_truthy(byte) ? xclB8(al_at(mr, 3n), rex) : al_at(mr, 3n));
    if ((k < 2n)) {
      return xclEop(n, 0n, mr, [ek], (al_truthy(byte) ? 1n : xclOw(pf, rex)), true, true, [80n], [80n], ((k === 0n) ? "inc" : "dec"));
    } else if (((k === 6n) && (!al_truthy(byte)) && (al_at(mr, 1n) === 3n))) {
      if ((xclOw(pf, rex) === 2n)) {
        return xclBad(n, "16-bit push");
      } else {
        return xclIns(n, 8n, null, [ek], null, -1n, "push");
      }
    } else {
      return xclBad(n, "indirect call/jmp or unmodeled group 5");
    }
  }
}

/** MOV / LEA / TEST forms with a ModRM operand (84, 85, 88..8B, 8D, C6, C7). */
/** @param {string} code @param {bigint} p0 @param {bigint} q @param {bigint} end @param {bigint} pf @param {bigint} rex @param {bigint} b */
function xclX86Movs(code, p0, q, end, pf, rex, b) {
  const mr = xclModrm(code, al_wrap((q + 1n)), end, rex);
  if ((mr === null)) {
    return xclBad(0n, "truncated");
  } else {
    const byte = (
      al_bool((b === 132n)) ||
      (al_bool((b === 136n)) || (al_bool((b === 138n)) || al_bool((b === 198n))))
    );
    const w = (al_truthy(byte) ? 1n : xclOw(pf, rex));
    const gk = (al_truthy(byte) ? xclB8(al_at(mr, 2n), rex) : al_at(mr, 2n));
    const ek = [(al_truthy(byte) ? xclB8(al_at(mr, 3n), rex) : al_at(mr, 3n))];
    const isz = ((b === 198n) ? 1n : ((b === 199n) ? ((xclOw(pf, rex) === 2n) ? 2n : 4n) : 0n));
    const ip = al_wrap((al_wrap((q + 1n)) + al_at(mr, 0n)));
    const n = al_wrap((al_wrap((ip - p0)) + isz));
    if ((al_wrap((ip + isz)) > end)) {
      return xclBad(0n, "truncated");
    } else if ((b < 134n)) {
      const ins = xclEop(n, 0n, mr, ek, w, true, null, [80n], [gk], "test");
      if (((al_at(mr, 1n) === 3n) && (w === 8n) && (gk === head(ek)))) {
        return vecSet(ins, 10n, [gk, -1n, -2n]);
      } else {
        return ins;
      }
    } else if (((b < 138n) && (w < 4n))) {
      return xclEop(n, 0n, mr, ek, w, true, true, null, [gk], "mov");
    } else if (((b < 138n) && (w === 8n))) {
      return xclEop(n, 1n, mr, ek, w, null, true, null, [gk], "mov");
    } else if ((b < 138n)) {
      return xclEop(n, 0n, mr, ek, w, null, true, null, [gk], "mov");
    } else if (((b < 140n) && (w < 4n))) {
      return xclEop(n, 0n, mr, ek, w, true, null, [gk], [gk], "mov");
    } else if (((b < 140n) && (w === 8n))) {
      return xclEop(n, 1n, mr, ek, w, true, null, [gk], null, "mov");
    } else if ((b < 140n)) {
      return xclEop(n, 0n, mr, ek, w, true, null, [gk], null, "mov");
    } else if ((b === 141n)) {
      if ((al_at(mr, 1n) === 3n)) {
        return xclBad(n, "lea with a register operand");
      } else if (((w === 8n) || (al_at(al_at(mr, 4n), 0n) === -2n))) {
        return xclIns(n, 12n, [gk], ((w === 2n) ? [gk] : null), xclMemw(al_at(mr, 4n), 0n, 0n), -1n, "lea");
      } else if ((w === 2n)) {
        return xclIns(n, 0n, [gk], cons(gk, xclMregs(al_at(mr, 4n))), null, -1n, "lea");
      } else {
        return xclIns(n, 0n, [gk], xclMregs(al_at(mr, 4n)), null, -1n, "lea");
      }
    } else if ((!((al_at(mr, 2n) & 7n) === 0n))) {
      return xclBad(n, "unmodeled C6/C7");
    } else if (((al_at(mr, 1n) === 3n) && (w < 4n))) {
      return xclIns(n, 0n, ek, ek, null, -1n, "mov");
    } else if ((al_at(mr, 1n) === 3n)) {
      return xclPub(n, ek, xclS32(code, ip), "mov");
    } else {
      return vecSet(
        xclEop(n, 2n, mr, ek, w, null, true, null, null, "mov"),
        9n,
        ((isz === 1n) ? al_at(code, ip) : ((isz === 2n) ? bytesU16At(code, ip) : ((w === 4n) ? bytesU32At(code, ip) : xclS32(code, ip))))
      );
    }
  }
}

/** One-byte opcode map. */
/** @param {string} code @param {bigint} p0 @param {bigint} q @param {bigint} end @param {bigint} addr @param {bigint} pf @param {bigint} rex @param {bigint} b */
function xclX861b(code, p0, q, end, addr, pf, rex, b) {
  const bx = (((rex & 1n) === 0n) ? 0n : 8n);
  const n1 = al_wrap((al_wrap((q - p0)) + 1n));
  if (((b < 64n) && ((b & 7n) < 6n))) {
    return xclX86Alu(code, p0, q, end, pf, rex, b);
  } else if (((b >= 80n) && (b < 88n))) {
    if ((xclOw(pf, rex) === 2n)) {
      return xclBad(n1, "16-bit push");
    } else {
      return xclIns(n1, 8n, null, [(al_wrap((b - 80n)) | bx)], null, -1n, "push");
    }
  } else if (((b >= 88n) && (b < 96n))) {
    if ((xclOw(pf, rex) === 2n)) {
      return xclBad(n1, "16-bit pop");
    } else {
      return xclIns(n1, 9n, [(al_wrap((b - 88n)) | bx)], null, null, -1n, "pop");
    }
  } else if ((b === 106n)) {
    if ((xclOw(pf, rex) === 2n)) {
      return xclBad(n1, "16-bit push imm8");
    } else if ((al_wrap((q + 1n)) >= end)) {
      return xclBad(0n, "truncated");
    } else {
      return vecSet(
        xclIns(al_wrap((n1 + 1n)), 19n, null, null, null, -1n, "push imm8"),
        9n,
        xclS8(code, al_wrap((q + 1n)))
      );
    }
  } else if (((!((pf & 1n) === 0n)) &&
    (((b >= 112n) && (b < 128n)) || (b === 195n) || (b === 232n) || (b === 233n) || (b === 235n)))) {
    return xclBad(n1, "operand-size prefixed near branch or return (vendor-dependent width)");
  } else if (((b >= 112n) && (b < 128n))) {
    if ((al_wrap((q + 1n)) >= end)) {
      return xclBad(0n, "truncated");
    } else {
      return xclJcc(al_wrap((n1 + 1n)), al_wrap((al_wrap((addr + al_wrap((n1 + 1n)))) + xclS8(code, al_wrap((q + 1n))))), xclX86Cls(al_wrap((b - 112n))), "jcc");
    }
  } else if (((b >= 128n) && (b <= 131n))) {
    return xclX86Grp1(code, p0, q, end, pf, rex, b);
  } else if (((b === 132n) ||
    (b === 133n) ||
    ((b >= 136n) && (b <= 139n)) ||
    (b === 141n) ||
    (b === 198n) ||
    (b === 199n))) {
    return xclX86Movs(code, p0, q, end, pf, rex, b);
  } else if (((b === 144n) && (bx === 0n))) {
    return xclIns(n1, 14n, null, null, null, -1n, "nop");
  } else if (((b === 46n) &&
    (pf === 1n) &&
    (rex === 0n) &&
    (al_wrap((q + 9n)) <= end) &&
    (al_at(code, al_wrap((q + 1n))) === 15n) &&
    (al_at(code, al_wrap((q + 2n))) === 31n) &&
    (al_at(code, al_wrap((q + 3n))) === 132n) &&
    (al_at(code, al_wrap((q + 4n))) === 0n) &&
    (al_at(code, al_wrap((q + 5n))) === 0n) &&
    (al_at(code, al_wrap((q + 6n))) === 0n) &&
    (al_at(code, al_wrap((q + 7n))) === 0n) &&
    (al_at(code, al_wrap((q + 8n))) === 0n))) {
    return xclIns(al_wrap((n1 + 8n)), 14n, null, null, null, -1n, "nop");
  } else if ((b === 168n)) {
    if ((al_wrap((q + 1n)) >= end)) {
      return xclBad(0n, "truncated");
    } else {
      return xclIns(al_wrap((n1 + 1n)), 0n, [80n], [0n], null, -1n, "test");
    }
  } else if ((b === 169n)) {
    const n = al_wrap((n1 + ((xclOw(pf, rex) === 2n) ? 2n : 4n)));
    if ((al_wrap((p0 + n)) > end)) {
      return xclBad(0n, "truncated");
    } else {
      return xclIns(n, 0n, [80n], [0n], null, -1n, "test");
    }
  } else if ((((b === 170n) || (b === 171n)) && ((pf & 4n) === 0n))) {
    return xclBad(n1, "stos without rep (unmodeled)");
  } else if (((b === 170n) || (b === 171n))) {
    return xclIns(n1, 10n, [7n, 1n], [0n, 7n, 1n], null, -1n, "rep stos");
  } else if (((b >= 176n) && (b < 184n))) {
    if ((al_wrap((q + 1n)) >= end)) {
      return xclBad(0n, "truncated");
    } else {
      const r = [xclB8((al_wrap((b - 176n)) | bx), rex)];
      return xclIns(al_wrap((n1 + 1n)), 0n, r, r, null, -1n, "mov");
    }
  } else if (((b >= 184n) && (b < 192n))) {
    const isz = ((!((rex & 8n) === 0n)) ? 8n : ((!((pf & 1n) === 0n)) ? 2n : 4n));
    const n = al_wrap((n1 + isz));
    if ((al_wrap((p0 + n)) > end)) {
      return xclBad(0n, "truncated");
    } else if ((isz === 2n)) {
      const r = [(al_wrap((b - 184n)) | bx)];
      return xclIns(n, 0n, r, r, null, -1n, "mov");
    } else {
      return xclPub(n, [(al_wrap((b - 184n)) | bx)], ((isz === 4n) ? bytesU32At(code, al_wrap((q + 1n))) : -1n), "mov");
    }
  } else if (((b === 192n) || (b === 193n) || ((b >= 208n) && (b <= 211n)))) {
    return xclX86Grp2(code, p0, q, end, pf, rex, b);
  } else if ((b === 195n)) {
    return xclIns(n1, 6n, null, null, null, -1n, "ret");
  } else if (((b === 233n) || (b === 235n))) {
    const n = al_wrap((n1 + ((b === 233n) ? 4n : 1n)));
    if ((al_wrap((p0 + n)) > end)) {
      return xclBad(0n, "truncated");
    } else {
      return xclIns(n, 5n, null, null, null, al_wrap((al_wrap((addr + n)) + ((b === 233n) ? xclS32(code, al_wrap((q + 1n))) : xclS8(code, al_wrap((q + 1n)))))), "jmp");
    }
  } else if (((b === 246n) || (b === 247n))) {
    return xclX86Grp3(code, p0, q, end, pf, rex, b);
  } else if (((b === 254n) || (b === 255n))) {
    return xclX86Grp5(code, p0, q, end, pf, rex, b);
  } else if ((b === 232n)) {
    const n = al_wrap((n1 + 4n));
    if ((al_wrap((p0 + n)) > end)) {
      return xclBad(0n, "truncated");
    } else {
      return xclIns(n, 18n, null, null, null, al_wrap((al_wrap((addr + n)) + xclS32(code, al_wrap((q + 1n))))), "call");
    }
  } else {
    return xclBad(n1, ("unknown opcode 0x" + xclHex(b)));
  }
}

/** Two-byte opcode map (q = byte after 0F). */
/** @param {string} code @param {bigint} p0 @param {bigint} q @param {bigint} end @param {bigint} addr @param {bigint} pf @param {bigint} rex */
function xclX860f(code, p0, q, end, addr, pf, rex) {
  if ((q >= end)) {
    return xclBad(0n, "truncated");
  } else {
    const b = al_at(code, q);
    const n1 = al_wrap((al_wrap((q - p0)) + 1n));
    if ((b === 5n)) {
      return xclIns(n1, 21n, [0n, 1n, 11n, 80n], [0n, 7n, 6n, 2n, 10n, 8n, 9n], null, -1n, "syscall");
    } else if (((b === 174n) &&
      (pf === 4n) &&
      (al_wrap((q + 1n)) < end) &&
      al_truthy((() => {
        const mb = al_at(code, al_wrap((q + 1n)));
        return (
          al_bool((mb >= 192n)) &&
          (al_bool((((mb >> 3n) & 7n) === 1n)) || al_bool((((mb >> 3n) & 7n) === 3n)))
        );
      })()))) {
      const mb = al_at(code, al_wrap((q + 1n)));
      const rg = ((mb >> 3n) & 7n);
      const rm = ((mb & 7n) | (((rex & 1n) === 0n) ? 0n : 8n));
      if ((rg === 1n)) {
        return xclIns(al_wrap((n1 + 1n)), 21n, [rm], null, null, -1n, "rdgsbase");
      } else {
        return xclIns(al_wrap((n1 + 1n)), 21n, null, [rm], null, -1n, "wrgsbase");
      }
    } else if ((b === 31n)) {
      const mr = xclModrm(code, al_wrap((q + 1n)), end, rex);
      if (((mr === null) || (!((al_at(mr, 2n) & 7n) === 0n)))) {
        return xclBad(n1, "unmodeled 0x0f 0x1f");
      } else {
        return xclIns(al_wrap((n1 + al_at(mr, 0n))), 14n, null, null, null, -1n, "nop");
      }
    } else if ((b === 56n)) {
      return xclX860f38(code, p0, al_wrap((q + 1n)), end, pf, rex);
    } else if ((b === 58n)) {
      return xclX860f3a(code, p0, al_wrap((q + 1n)), end, pf, rex);
    } else if ((b === 162n)) {
      return xclIns(n1, 0n, [0n, 1n, 2n, 3n], [0n, 1n], null, -1n, "cpuid");
    } else if (((b === 1n) && (al_wrap((q + 1n)) < end) && (al_at(code, al_wrap((q + 1n))) === 208n))) {
      return xclIns(al_wrap((n1 + 1n)), 0n, [0n, 2n], [1n], null, -1n, "xgetbv");
    } else if (((b >= 128n) && (b < 144n) && (!((pf & 1n) === 0n)))) {
      return xclBad(n1, "operand-size prefixed near branch or return (vendor-dependent width)");
    } else if (((b >= 128n) && (b < 144n))) {
      if ((al_wrap((q + 5n)) > end)) {
        return xclBad(0n, "truncated");
      } else {
        return xclJcc(al_wrap((n1 + 4n)), al_wrap((al_wrap((addr + al_wrap((n1 + 4n)))) + xclS32(code, al_wrap((q + 1n))))), xclX86Cls(al_wrap((b - 128n))), "jcc");
      }
    } else if (((b >= 200n) && (b < 208n))) {
      const r = (al_wrap((b - 200n)) | (((rex & 1n) === 0n) ? 0n : 8n));
      return xclIns(n1, 0n, [r], [r], null, -1n, "bswap");
    } else {
      return xclX86Gpr0f(code, p0, q, end, pf, rex, b);
    }
  }
}

/** Two-byte map GPR forms with ModRM (nop, cmov, setcc, imul, movzx/movsx, bsf/bsr/tzcnt/lzcnt, popcnt), else SSE. */
/** @param {string} code @param {bigint} p0 @param {bigint} q @param {bigint} end @param {bigint} pf @param {bigint} rex @param {bigint} b */
function xclX86Gpr0f(code, p0, q, end, pf, rex, b) {
  const mr = xclModrm(code, al_wrap((q + 1n)), end, rex);
  if ((mr === null)) {
    return xclBad(0n, "truncated");
  } else {
    const n = al_wrap((al_wrap((q - p0)) + al_wrap((1n + al_at(mr, 0n)))));
    const w = xclOw(pf, rex);
    const gk = al_at(mr, 2n);
    const ek = [al_at(mr, 3n)];
    const bk = [xclB8(al_at(mr, 3n), rex)];
    const gs = ((w === 2n) ? [gk] : null);
    if (((b === 31n) && ((gk & 7n) === 0n))) {
      return xclIns(n, 14n, null, null, null, -1n, "nop");
    } else if (((b >= 64n) && (b < 80n))) {
      return xclEop(n, 0n, mr, ek, w, true, null, [gk], [gk, 80n], "cmov");
    } else if (((b >= 144n) && (b < 160n))) {
      return xclEop(n, 0n, mr, bk, 1n, true, true, null, [80n], "setcc");
    } else if ((b === 175n)) {
      return xclEop(n, 0n, mr, ek, w, true, null, [gk, 80n], [gk], "imul");
    } else if (((b === 182n) || (b === 190n))) {
      return xclEop(n, 0n, mr, bk, 1n, true, null, [gk], gs, "movzx");
    } else if (((b === 183n) || (b === 191n))) {
      return xclEop(n, 0n, mr, ek, 2n, true, null, [gk], gs, "movzx");
    } else if (((b === 188n) || (b === 189n))) {
      return xclEop(n, 13n, mr, ek, w, true, null, [gk, 80n], [gk], "bit scan");
    } else if (((b === 184n) && (pf === 4n))) {
      return xclEop(n, 0n, mr, ek, w, true, null, [gk, 80n], gs, "popcnt");
    } else {
      return xclX86Sse(code, p0, q, end, pf, rex, b);
    }
  }
}

/**
 * Legacy SSE operation at opcode byte q (ModRM at q + 1) in mode 0 = G op= E, 1 = G <- E, 2 = E <- G, 3 = flags,
 * 4 = shift E by imm; eg / gg select GPR (else xmm) operands; isz immediate bytes; xs extra sources.
 */
/** @param {string} code @param {bigint} p0 @param {bigint} q @param {bigint} end @param {bigint} rex @param {bigint} mode @param {bigint} w @param {bigint} isz @param {string} txt @param {boolean} eg @param {boolean} gg */
function xclXop(code, p0, q, end, rex, mode, w, isz, txt, eg, gg, xs) {
  const mr = xclModrm(code, al_wrap((q + 1n)), end, rex);
  if ((mr === null)) {
    return xclBad(0n, "truncated");
  } else {
    const n = al_wrap((al_wrap((q - p0)) + al_wrap((1n + al_wrap((al_at(mr, 0n) + isz))))));
    const gk = (al_truthy(gg) ? al_at(mr, 2n) : al_wrap((16n + al_at(mr, 2n))));
    const ek = (al_truthy(eg) ? al_at(mr, 3n) : al_wrap((16n + al_at(mr, 3n))));
    const r3 = al_bool((al_at(mr, 1n) === 3n));
    if ((al_wrap((p0 + n)) > end)) {
      return xclBad(0n, "truncated");
    } else if ((mode === 0n)) {
      return xclEop(n, 0n, mr, [ek], w, true, null, [gk], cons(gk, xs), txt);
    } else if ((mode === 1n)) {
      return xclEop(n, 0n, mr, [ek], w, true, null, [gk], xs, txt);
    } else if ((mode === 2n)) {
      return xclEop(n, 0n, mr, [ek], w, null, true, null, [gk], txt);
    } else if ((mode === 3n)) {
      const ins = xclEop(n, 0n, mr, [ek], w, true, null, [80n], [gk], txt);
      if ((al_truthy(r3) && (gk === ek))) {
        return xclVd(ins);
      } else {
        return ins;
      }
    } else if (al_truthy(r3)) {
      return xclIns(n, 0n, [ek], [ek], null, -1n, txt);
    } else {
      return xclBad(n, "shift with a memory operand");
    }
  }
}

/** True when the ModRM at q + 1 is a register form whose reg and rm fields name the same register. */
/** @param {string} code @param {bigint} q @param {bigint} end @returns {boolean} */
function xclSameRr(code, q, end) {
  return (
    (al_wrap((q + 1n)) < end)
      ? (() => {
        const m = al_at(code, al_wrap((q + 1n)));
        return (al_bool(((m >> 6n) === 3n)) && al_bool((((m >> 3n) & 7n) === (m & 7n))));
      })()
      : null
  );
}

/** Legacy SSE two-byte map (pxor/pand/por/padd* /punpck*, movdqa/movdqu, pshufd, shifts, movd/movq, movups/movaps). */
/** @param {string} code @param {bigint} p0 @param {bigint} q @param {bigint} end @param {bigint} pf @param {bigint} rex @param {bigint} b */
function xclX86Sse(code, p0, q, end, pf, rex, b) {
  const wq = (((rex & 8n) === 0n) ? 4n : 8n);
  const rb = al_bool(((rex & 4n) === al_wrap(((rex & 1n) << 2n))));
  if (((pf === 1n) &&
    al_truthy(member(b, [239n])) &&
    al_truthy(xclSameRr(code, q, end)) &&
    al_truthy(rb))) {
    return xclPub(al_wrap((al_wrap((q - p0)) + 2n)), [al_wrap((16n + (((al_at(code, al_wrap((q + 1n))) >> 3n) & 7n) | (((rex & 4n) === 0n) ? 0n : 8n))))], 0n, "pxor");
  } else if (((pf === 1n) &&
    al_truthy(member(
      b,
      [212n, 219n, 223n, 235n, 239n, 254n, 250n, 251n, 108n, 109n, 98n, 106n, 97n, 105n, 244n, 118n, 102n]
    )))) {
    return xclXop(code, p0, q, end, rex, 0n, 16n, 0n, "sse", null, null, null);
  } else if ((((pf === 1n) || (pf === 4n)) && (b === 111n))) {
    return xclXop(code, p0, q, end, rex, 1n, 16n, 0n, "movdqu", null, null, null);
  } else if ((((pf === 1n) || (pf === 4n)) && (b === 127n))) {
    return xclXop(code, p0, q, end, rex, 2n, 16n, 0n, "movdqu", null, null, null);
  } else if (((!(pf === 0n)) && (b === 112n))) {
    return xclXop(code, p0, q, end, rex, 1n, 16n, 1n, "pshufd", null, null, null);
  } else if (((pf === 1n) && ((b === 113n) || (b === 114n) || (b === 115n)))) {
    return xclXop(code, p0, q, end, rex, 4n, 16n, 1n, "psh", null, null, null);
  } else if (((pf === 1n) && (b === 110n))) {
    return xclXop(code, p0, q, end, rex, 1n, wq, 0n, "movd", true, null, null);
  } else if (((pf === 1n) && (b === 126n))) {
    return xclXop(code, p0, q, end, rex, 2n, wq, 0n, "movd", true, null, null);
  } else if (((pf === 4n) && (b === 126n))) {
    return xclXop(code, p0, q, end, rex, 1n, 8n, 0n, "movq", null, null, null);
  } else if (((pf === 1n) && (b === 214n))) {
    return xclXop(code, p0, q, end, rex, 2n, 8n, 0n, "movq", null, null, null);
  } else if (((pf === 0n) && ((b === 16n) || (b === 40n)))) {
    return xclXop(code, p0, q, end, rex, 1n, 16n, 0n, "movups", null, null, null);
  } else if (((pf === 0n) && ((b === 17n) || (b === 41n)))) {
    return xclXop(code, p0, q, end, rex, 2n, 16n, 0n, "movups", null, null, null);
  } else {
    return xclBad(al_wrap((al_wrap((q - p0)) + 1n)), ("unknown opcode 0x0f 0x" + xclHex(b)));
  }
}

/**
 * ADX preserves every flag except its own carry bit. The shared flags key joins all flags, so it is both read
 * and written, even when the two explicit operands are public.
 */
/** @param {string} code @param {bigint} p0 @param {bigint} q @param {bigint} end @param {bigint} pf @param {bigint} rex */
function xclX86Adx(code, p0, q, end, pf, rex) {
  const mr = xclModrm(code, al_wrap((q + 1n)), end, rex);
  if ((mr === null)) {
    return xclBad(0n, "truncated ADX operand");
  } else {
    const g = al_at(mr, 2n);
    const n = al_wrap((al_wrap((al_wrap((q - p0)) + 1n)) + al_at(mr, 0n)));
    return xclEop(n, 0n, mr, [al_at(mr, 3n)], (((rex & 8n) === 0n) ? 4n : 8n), true, null, [g, 80n], [g, 80n], ((pf === 1n) ? "adcx" : "adox"));
  }
}

/** Three-byte map 0F 38 (ADX, pshufb, aesenc*, aesimc, ptest, sha1nexte/msg1/msg2, sha256rnds2/msg1/msg2). */
/** @param {string} code @param {bigint} p0 @param {bigint} q @param {bigint} end @param {bigint} pf @param {bigint} rex */
function xclX860f38(code, p0, q, end, pf, rex) {
  if ((q >= end)) {
    return xclBad(0n, "truncated");
  } else {
    const b = al_at(code, q);
    if (((b === 246n) && ((pf === 1n) || (pf === 4n)))) {
      return xclX86Adx(code, p0, q, end, pf, rex);
    } else if (((pf === 1n) && al_truthy(member(b, [0n, 220n, 221n, 222n, 223n, 4n, 11n, 28n, 29n, 30n])))) {
      return xclXop(code, p0, q, end, rex, 0n, 16n, 0n, "sse38", null, null, null);
    } else if (((pf === 1n) && (b === 219n))) {
      return xclXop(code, p0, q, end, rex, 1n, 16n, 0n, "aesimc", null, null, null);
    } else if (((pf === 1n) && (b === 23n))) {
      return xclXop(code, p0, q, end, rex, 3n, 16n, 0n, "ptest", null, null, null);
    } else if (((pf === 0n) && ((b === 200n) || (b === 201n) || (b === 202n)))) {
      return xclXop(code, p0, q, end, rex, 0n, 16n, 0n, "sha1", null, null, null);
    } else if (((pf === 0n) && (b === 203n))) {
      return xclXop(code, p0, q, end, rex, 0n, 16n, 0n, "sha256rnds2", null, null, [16n]);
    } else if (((pf === 0n) && ((b === 204n) || (b === 205n)))) {
      return xclXop(code, p0, q, end, rex, 0n, 16n, 0n, "sha256msg", null, null, null);
    } else {
      return xclBad(al_wrap((al_wrap((q - p0)) + 1n)), ("unknown opcode 0x0f 0x38 0x" + xclHex(b)));
    }
  }
}

/** Three-byte map 0F 3A (palignr, pclmulqdq, aeskeygenassist, pblendw, sha1rnds4). */
/** @param {string} code @param {bigint} p0 @param {bigint} q @param {bigint} end @param {bigint} pf @param {bigint} rex */
function xclX860f3a(code, p0, q, end, pf, rex) {
  if ((q >= end)) {
    return xclBad(0n, "truncated");
  } else {
    const b = al_at(code, q);
    if (((pf === 1n) && al_truthy(member(b, [15n, 68n, 14n])))) {
      return xclXop(code, p0, q, end, rex, 0n, 16n, 1n, "sse3a", null, null, null);
    } else if (((pf === 1n) && (b === 223n))) {
      return xclXop(code, p0, q, end, rex, 1n, 16n, 1n, "aeskeygenassist", null, null, null);
    } else if (((pf === 0n) && (b === 204n))) {
      return xclXop(code, p0, q, end, rex, 0n, 16n, 1n, "sha1rnds4", null, null, null);
    } else {
      return xclBad(al_wrap((al_wrap((q - p0)) + 1n)), ("unknown opcode 0x0f 0x3a 0x" + xclHex(b)));
    }
  }
}

/** VEX prefix (C4 / C5 at q): decode the fields and dispatch the opcode. */
/** @param {string} code @param {bigint} p0 @param {bigint} q @param {bigint} end */
function xclX86Vex(code, p0, q, end) {
  const three = al_bool((al_at(code, q) === 196n));
  if ((al_wrap((q + (al_truthy(three) ? 4n : 3n))) >= end)) {
    return xclBad(0n, "truncated");
  } else {
    const b1 = al_at(code, al_wrap((q + 1n)));
    const b2 = (al_truthy(three) ? al_at(code, al_wrap((q + 2n))) : b1);
    const r = (((b1 & 128n) === 0n) ? 4n : 0n);
    const x = ((al_truthy(three) && ((b1 & 64n) === 0n)) ? 2n : 0n);
    const bb = ((al_truthy(three) && ((b1 & 32n) === 0n)) ? 1n : 0n);
    const mm = (al_truthy(three) ? (b1 & 31n) : 1n);
    const w = ((al_truthy(three) && (b2 >= 128n)) ? 8n : 0n);
    const vvvv = (((b2 >> 3n) & 15n) ^ 15n);
    const l = ((b2 >> 2n) & 1n);
    const pp = (b2 & 3n);
    return xclVexOp(code, p0, al_wrap((q + (al_truthy(three) ? 3n : 2n))), end, (320n | (w | (r | (x | bb)))), mm, pp, l, vvvv);
  }
}

/** Vector operand keys of register n (both halves when l = 1). */
/** @param {bigint} n @param {bigint} l */
function xclVk(n, l) {
  if ((l === 1n)) {
    return [al_wrap((16n + n)), al_wrap((48n + n))];
  } else {
    return [al_wrap((16n + n))];
  }
}

/**
 * VEX operand form of (map, pp, opcode): 1 rvm, 2 rm, 3 vmi (shift imm), 4 mr (store / extract), 5 vptest,
 * 6 rorx, 7 andn, 8 mulx, 9 vmovd/q xmm <- gpr, 10 vmovd/q gpr <- xmm; 0 unmodeled.
 */
/** @param {bigint} mm @param {bigint} pp @param {bigint} o @returns {bigint} */
function xclVexForm(mm, pp, o) {
  if (((mm === 1n) && (pp === 1n))) {
    if (al_truthy(member(
      o,
      [
        212n,
        219n,
        223n,
        235n,
        239n,
        254n,
        250n,
        251n,
        108n,
        109n,
        98n,
        106n,
        97n,
        105n,
        244n,
        118n,
        102n,
        252n,
        213n,
        214n
      ]
    ))) {
      if ((o === 214n)) {
        return 4n;
      } else {
        return 1n;
      }
    } else if (((o === 111n) || (o === 112n))) {
      return 2n;
    } else if (al_truthy(member(o, [113n, 114n, 115n]))) {
      return 3n;
    } else if ((o === 127n)) {
      return 4n;
    } else if ((o === 110n)) {
      return 9n;
    } else if ((o === 126n)) {
      return 10n;
    } else {
      return 0n;
    }
  } else if (((mm === 1n) && (pp === 2n))) {
    if (((o === 111n) || (o === 126n))) {
      return 2n;
    } else if ((o === 127n)) {
      return 4n;
    } else {
      return 0n;
    }
  } else if (((mm === 1n) && (pp === 0n))) {
    if ((o === 87n)) {
      return 1n;
    } else if (((o === 16n) || (o === 40n))) {
      return 2n;
    } else if (((o === 17n) || (o === 41n))) {
      return 4n;
    } else {
      return 0n;
    }
  } else if (((mm === 2n) && (pp === 1n))) {
    if (al_truthy(member(
      o,
      [
        0n,
        220n,
        221n,
        222n,
        223n,
        40n,
        64n,
        54n,
        69n,
        70n,
        71n,
        11n,
        43n,
        57n,
        59n,
        61n,
        63n,
        62n,
        4n,
        28n,
        29n,
        30n
      ]
    ))) {
      return 1n;
    } else if (al_truthy(member(o, [88n, 89n, 90n, 37n, 24n, 25n, 32n, 33n, 35n, 36n]))) {
      return 2n;
    } else if ((o === 23n)) {
      return 5n;
    } else {
      return 0n;
    }
  } else if (((mm === 2n) && (pp === 0n) && (o === 242n))) {
    return 7n;
  } else if (((mm === 2n) && (pp === 3n) && (o === 246n))) {
    return 8n;
  } else if (((mm === 3n) && (pp === 1n))) {
    if (al_truthy(member(o, [15n, 68n, 70n, 56n, 2n, 14n, 0n, 1n]))) {
      if ((o <= 1n)) {
        return 2n;
      } else {
        return 1n;
      }
    } else if ((o === 57n)) {
      return 4n;
    } else {
      return 0n;
    }
  } else if (((mm === 3n) && (pp === 3n) && (o === 240n))) {
    return 6n;
  } else {
    return 0n;
  }
}

/** VEX instruction at opcode byte q (rexlike carries W/R/X/B), length-checked. */
/** @param {string} code @param {bigint} p0 @param {bigint} q @param {bigint} end @param {bigint} rx @param {bigint} mm @param {bigint} pp @param {bigint} l @param {bigint} v */
function xclVexOp(code, p0, q, end, rx, mm, pp, l, v) {
  const o = al_at(code, q);
  const n1 = al_wrap((al_wrap((q - p0)) + 1n));
  if (((mm === 1n) && (o === 119n))) {
    return xclPub(n1, ((l === 1n) ? xclRange(16n, 32n, reverse(xclRange(48n, 64n, null))) : xclRange(48n, 64n, null)), 0n, ((l === 1n) ? "vzeroall" : "vzeroupper"));
  } else {
    const f = xclVexForm(mm, pp, o);
    const mr = xclModrm(code, al_wrap((q + 1n)), end, rx);
    if (((f === 0n) || (mr === null) || ((f === 8n) && (!(l === 0n))))) {
      return xclBad(n1, ("unmodeled VEX opcode map " + al_str(mm) + " 0x" + xclHex(o)));
    } else {
      const isz = (((mm === 3n) || ((mm === 1n) && (o >= 112n) && (o <= 115n))) ? 1n : 0n);
      const n = al_wrap((n1 + al_wrap((al_at(mr, 0n) + isz))));
      if ((al_wrap((p0 + n)) > end)) {
        return xclBad(0n, "truncated");
      } else {
        return xclVexBuild(n, f, mr, o, l, v, (((rx & 8n) === 0n) ? 4n : 8n), (
          al_bool((f === 1n)) &&
          (al_bool((mm === 1n)) && (al_bool((o === 239n)) || al_bool((o === 87n))))
        ));
      }
    }
  }
}

/** Build the record of a decoded VEX instruction of form f (see `xcl-vex-form`). */
/** @param {bigint} n @param {bigint} f @param {bigint} o @param {bigint} l @param {bigint} v @param {bigint} wq @param {boolean} zp */
function xclVexBuild(n, f, mr, o, l, v, wq, zp) {
  const g = al_at(mr, 2n);
  const e = al_at(mr, 3n);
  const r3 = al_bool((al_at(mr, 1n) === 3n));
  const vw = ((l === 1n) ? 32n : 16n);
  const zd = ((l === 1n) ? null : [al_wrap((48n + g))]);
  const ek = (al_truthy(r3) ? xclVk(e, l) : null);
  if ((al_truthy(zp) && al_truthy(r3) && (v === e))) {
    return xclPub(n, [al_wrap((16n + g)), al_wrap((48n + g))], 0n, "vpxor");
  } else if ((f === 1n)) {
    return vecSet(xclEop(n, 0n, mr, ek, vw, true, null, xclVk(g, l), xclVk(v, l), "vex"), 8n, zd);
  } else if ((f === 2n)) {
    return vecSet(
      xclEop(n, 0n, mr, ek, ((o === 126n) ? 8n : vw), true, null, xclVk(g, l), null, "vex"),
      8n,
      zd
    );
  } else if ((f === 3n)) {
    if (al_truthy(r3)) {
      return vecSet(
        xclIns(n, 0n, xclVk(v, l), ek, null, -1n, "vshift"),
        8n,
        ((l === 1n) ? null : [al_wrap((48n + v))])
      );
    } else {
      return xclBad(n, "vex shift with memory");
    }
  } else if ((f === 4n)) {
    if ((o === 57n)) {
      return vecSet(
        xclEop(n, 0n, mr, (al_truthy(r3) ? [al_wrap((16n + e))] : null), 16n, null, true, null, xclVk(g, 1n), "vextracti128"),
        8n,
        (al_truthy(r3) ? [al_wrap((48n + e))] : null)
      );
    } else {
      return vecSet(
        xclEop(n, 0n, mr, ek, ((o === 214n) ? 8n : vw), null, true, null, xclVk(g, l), "vmov"),
        8n,
        ((al_truthy(r3) && (l === 0n)) ? [al_wrap((48n + e))] : null)
      );
    }
  } else if ((f === 5n)) {
    const ins = xclEop(n, 0n, mr, ek, vw, true, null, [80n], xclVk(g, l), "vptest");
    if ((al_truthy(r3) && (g === e))) {
      return xclVd(ins);
    } else {
      return ins;
    }
  } else if ((f === 6n)) {
    return xclEop(n, 0n, mr, [e], wq, true, null, [g], null, "rorx");
  } else if ((f === 7n)) {
    return xclEop(n, 0n, mr, [e], wq, true, null, [g, 80n], [v], "andn");
  } else if ((f === 8n)) {
    return xclEop(n, 0n, mr, [e], wq, true, null, [g, v], [2n], "mulx");
  } else if ((f === 9n)) {
    return vecSet(
      xclEop(n, 0n, mr, [e], wq, true, null, [al_wrap((16n + g))], null, "vmovd"),
      8n,
      [al_wrap((48n + g))]
    );
  } else {
    return xclEop(n, 0n, mr, [e], wq, null, true, null, [al_wrap((16n + g))], "vmovd");
  }
}

/**
 * EVEX (62 at q): unmasked, no broadcast / rounding, L'L <= 2 (xmm, ymm, zmm) and registers 0..31; the high key of a
 * vector register covers all of its bits above 127. Only the opcodes of `xcl-evex-form` are modeled (fail closed).
 */
/** @param {string} code @param {bigint} p0 @param {bigint} q @param {bigint} end */
function xclX86Evex(code, p0, q, end) {
  if ((al_wrap((q + 5n)) >= end)) {
    return xclBad(0n, "truncated");
  } else {
    const e0 = al_at(code, al_wrap((q + 1n)));
    const e1 = al_at(code, al_wrap((q + 2n)));
    const e2 = al_at(code, al_wrap((q + 3n)));
    const w = (e1 >> 7n);
    const ll = ((e2 >> 5n) & 3n);
    const v = ((((e1 >> 3n) & 15n) ^ 15n) | (((e2 & 8n) === 0n) ? 16n : 0n));
    const rx = (320n | (al_wrap((w << 3n)) | ((((e0 & 128n) === 0n) ? 4n : 0n) | ((((e0 & 64n) === 0n) ? 2n : 0n) | (((e0 & 32n) === 0n) ? 1n : 0n)))));
    if (((!((e0 & 12n) === 0n)) || ((e1 & 4n) === 0n) || (!((e2 & 151n) === 0n)) || (ll > 2n))) {
      return xclBad(al_wrap((al_wrap((q - p0)) + 5n)), "unmodeled EVEX instruction (masking, broadcast, rounding or reserved bits)");
    } else {
      return xclEvexOp(code, p0, al_wrap((q + 4n)), end, rx, (e0 & 3n), (e1 & 3n), ll, v, e0);
    }
  }
}

/**
 * EVEX operand form of (map, pp, opcode, w) as in `xcl-vex-form` (1 rvm, 2 rm, 3 vmi shift, 4 mr) and the memory operand
 * size for vector length ll: (pair form size), form 0 = unmodeled. Full-vector operands have size 16 << ll; the
 * 128 / 256-bit broadcast, insert and extract forms have their fixed tuple size, and W-sensitive T1S forms validate W.
 */
/** @param {bigint} mm @param {bigint} pp @param {bigint} o @param {bigint} ll @param {bigint} w @returns {[bigint, bigint]} */
function xclEvexForm(mm, pp, o, ll, w) {
  const fv = al_wrap((16n << (ll & 63n)));
  const w1 = al_bool((!(w === 0n)));
  if (((mm === 1n) && (pp === 1n))) {
    if (al_truthy(member(o, [239n, 254n, 212n, 219n, 235n, 223n, 108n, 109n, 98n, 106n, 244n, 250n, 251n]))) {
      return cons(1n, fv);
    } else if (((o === 111n) || (o === 112n))) {
      return cons(2n, fv);
    } else if (al_truthy(member(o, [113n, 114n, 115n]))) {
      return cons(3n, fv);
    } else if ((o === 127n)) {
      return cons(4n, fv);
    } else if (((o === 214n) && (ll === 0n) && al_truthy(w1))) {
      return cons(4n, 8n);
    } else if (((o === 110n) && (ll === 0n))) {
      return cons(9n, (al_truthy(w1) ? 8n : 4n));
    } else if (((o === 126n) && (ll === 0n))) {
      return cons(10n, (al_truthy(w1) ? 8n : 4n));
    } else {
      return cons(0n, 0n);
    }
  } else if (((mm === 1n) && (pp === 2n))) {
    if ((o === 111n)) {
      return cons(2n, fv);
    } else if (((o === 126n) && (ll === 0n) && al_truthy(w1))) {
      return cons(2n, 8n);
    } else if ((o === 127n)) {
      return cons(4n, fv);
    } else {
      return cons(0n, 0n);
    }
  } else if (((mm === 2n) && (pp === 1n))) {
    if (al_truthy(member(o, [0n, 220n, 221n, 222n, 223n, 64n, 180n, 181n]))) {
      return cons(1n, fv);
    } else if (((o === 88n) && (!al_truthy(w1)))) {
      return cons(2n, 4n);
    } else if (((o === 89n) && al_truthy(w1))) {
      return cons(2n, 8n);
    } else if (((o === 90n) && (ll > 0n))) {
      return cons(2n, 16n);
    } else {
      return cons(0n, 0n);
    }
  } else if (((mm === 3n) && (pp === 1n))) {
    if (al_truthy(member(o, [68n, 37n, 67n, 3n, 15n]))) {
      return cons(1n, fv);
    } else if (((o === 0n) && (ll > 0n) && al_truthy(w1))) {
      return cons(2n, fv);
    } else if ((o === 56n)) {
      return cons(1n, 16n);
    } else if ((o === 58n)) {
      return cons(1n, 32n);
    } else if ((o === 57n)) {
      return cons(4n, 16n);
    } else if ((o === 59n)) {
      return cons(4n, 32n);
    } else {
      return cons(0n, 0n);
    }
  } else {
    return cons(0n, 0n);
  }
}

/**
 * EVEX instruction at opcode byte q: extend ModRM.reg by EVEX.R' and a register rm by EVEX.X (rejecting EVEX.X == 0
 * on GPR rm forms 9/10), scale a disp8 by the memory operand size, build through `xcl-vex-build`, then set the exact
 * memory width; vpternlog and vpmadd52 also read their destination.
 */
/** @param {string} code @param {bigint} p0 @param {bigint} q @param {bigint} end @param {bigint} rx @param {bigint} mm @param {bigint} pp @param {bigint} ll @param {bigint} v @param {bigint} e0 */
function xclEvexOp(code, p0, q, end, rx, mm, pp, ll, v, e0) {
  const o = al_at(code, q);
  const n1 = al_wrap((al_wrap((q - p0)) + 1n));
  const fs = xclEvexForm(mm, pp, o, ll, ((rx >> 3n) & 1n));
  const f = head(fs);
  const nm = tail(fs);
  const mr0 = xclModrm(code, al_wrap((q + 1n)), end, rx);
  if (((f === 0n) ||
    (mr0 === null) ||
    ((mm === 2n) && (o === 90n) && (al_at(mr0, 1n) === 3n)) ||
    (((f === 9n) || (f === 10n)) && (al_at(mr0, 1n) === 3n) && ((e0 & 64n) === 0n)))) {
    return xclBad(n1, ("unmodeled EVEX opcode map " + al_str(mm) + " 0x" + xclHex(o)));
  } else {
    const r3 = al_bool((al_at(mr0, 1n) === 3n));
    const m0 = al_at(mr0, 4n);
    const l = ((ll > 0n) ? 1n : 0n);
    const g = (al_at(mr0, 2n) | (((e0 & 16n) === 0n) ? 16n : 0n));
    const e = (
      (al_truthy(r3) && (!((f === 9n) || (f === 10n))))
        ? (al_at(mr0, 3n) | (((e0 & 64n) === 0n) ? 16n : 0n))
        : al_at(mr0, 3n)
    );
    const mem = (
      ((!al_truthy(r3)) && (al_at(mr0, 1n) === 1n))
        ? vecSet(m0, 2n, al_wrap((al_at(m0, 2n) * nm)))
        : m0
    );
    const isz = (((mm === 3n) || ((mm === 1n) && (o >= 112n) && (o <= 115n))) ? 1n : 0n);
    const n = al_wrap((n1 + al_wrap((al_at(mr0, 0n) + isz))));
    if ((al_wrap((p0 + n)) > end)) {
      return xclBad(0n, "truncated");
    } else {
      const ins = xclVexBuild(n, f, [al_at(mr0, 0n), al_at(mr0, 1n), g, e, mem], o, l, v, 4n, (al_bool((f === 1n)) && (al_bool((mm === 1n)) && al_bool((o === 239n)))));
      const im = al_at(ins, 4n);
      const ins1 = ((im === null) ? ins : vecSet(ins, 4n, xclMemw(im, nm, al_at(im, 4n))));
      if ((((mm === 3n) && (o === 37n)) || ((mm === 2n) && ((o === 180n) || (o === 181n))))) {
        return vecSet(ins1, 3n, xavAppendFast(xclVk(g, l), al_at(ins1, 3n)));
      } else {
        return ins1;
      }
    }
  }
}

/** Lowercase hexadecimal rendering of a non-negative integer. */
/** @param {bigint} n @returns {string} */
function xclHex(n) {
  if ((n < 16n)) {
    return al_sub("0123456789abcdef", n, al_wrap((n + 1n)));
  } else {
    return (xclHex((n >> 4n)) + xclHex((n & 15n)));
  }
}

/** Bytes of an even-length hex string (whitespace ignored), nil when malformed. */
/** @param {string} s @param {bigint} i */
function xclUnhex(s, i, acc) {
  if ((i >= al_len(s))) {
    return bytesConcat(reverse(acc));
  } else if (al_truthy(xavIsWs(al_at(s, i)))) {
    return xclUnhex(s, al_wrap((i + 1n)), acc);
  } else if (((al_wrap((i + 1n)) < al_len(s)) &&
    al_truthy(xavIsHexCharP(al_at(s, i))) &&
    al_truthy(xavIsHexCharP(al_at(s, al_wrap((i + 1n))))))) {
    return xclUnhex(s, al_wrap((i + 2n)), cons(
      bytesByte(al_wrap((al_wrap((16n * xavHexVal(al_at(s, i)))) + xavHexVal(al_at(s, al_wrap((i + 1n))))))),
      acc
    ));
  } else {
    return null;
  }
}

/** NUL-terminated string at offset o. */
/** @param {string} s @param {bigint} o @returns {string} */
function xclCstr(s, o) {
  const e = stringFind(s, bytesByte(0n), o);
  if ((e < 0n)) {
    return "";
  } else {
    return al_sub(s, o, e);
  }
}

/** Section header field reader: (vec type flags addr off size link) of section i. */
/** @param {string} s @param {bigint} shoff @param {bigint} i */
function xclShdr(s, shoff, i) {
  const h = al_wrap((shoff + al_wrap((i * 64n))));
  return [
    bytesU32At(s, al_wrap((h + 4n))),
    bytesU64At(s, al_wrap((h + 8n))),
    bytesU64At(s, al_wrap((h + 16n))),
    bytesU64At(s, al_wrap((h + 24n))),
    bytesU64At(s, al_wrap((h + 32n))),
    bytesU32At(s, al_wrap((h + 40n)))
  ];
}

/** Index of the first SYMTAB section at or after i, or -1. */
/** @param {string} s @param {bigint} shoff @param {bigint} i @param {bigint} n @returns {bigint} */
function xclFindSymtab(s, shoff, i, n) {
  if ((i >= n)) {
    return -1n;
  } else if ((al_at(xclShdr(s, shoff, i), 0n) === 2n)) {
    return i;
  } else {
    return xclFindSymtab(s, shoff, al_wrap((i + 1n)), n);
  }
}

/**
 * Verify that virtual range [va, va + sz) maps uniquely into one executable file-backed PT_LOAD at file offset foff
 * with no other PT_LOAD overlapping any 4 KiB loader page intersecting [va, va + sz).
 */
/** @param {string} s @param {bigint} phoff @param {bigint} phent @param {bigint} phnum @param {bigint} i @param {bigint} va @param {bigint} sz @param {bigint} foff @param {bigint} hits @returns {boolean} */
function xclPtloadOk(s, phoff, phent, phnum, i, va, sz, foff, hits) {
  if ((i >= phnum)) {
    return al_bool((hits === 1n));
  } else {
    const p = al_wrap((phoff + al_wrap((i * phent))));
    const pt = bytesU32At(s, p);
    if ((!(pt === 1n))) {
      return xclPtloadOk(s, phoff, phent, phnum, al_wrap((i + 1n)), va, sz, foff, hits);
    } else {
      const pf = bytesU32At(s, al_wrap((p + 4n)));
      const po = bytesU64At(s, al_wrap((p + 8n)));
      const pv = bytesU64At(s, al_wrap((p + 16n)));
      const pfsz = bytesU64At(s, al_wrap((p + 32n)));
      const pmsz = bytesU64At(s, al_wrap((p + 40n)));
      const end = al_wrap((va + sz));
      const pve = al_wrap((pv + pmsz));
      const pfe = al_wrap((po + pfsz));
      const vaPg = (va & -4096n);
      const endPg = (al_wrap((end + 4095n)) & -4096n);
      const pvPg = (pv & -4096n);
      const pvePg = (al_wrap((pve + 4095n)) & -4096n);
      if (((po < 0n) ||
        (pv < 0n) ||
        (pfsz < 0n) ||
        (pmsz < 0n) ||
        (pfsz > pmsz) ||
        (pve < pv) ||
        (pfe < po) ||
        (pfe > al_len(s)) ||
        (va < 0n) ||
        (end < va) ||
        (endPg < vaPg) ||
        (pvePg < pvPg))) {
        return null;
      } else if (((endPg <= pvPg) || (vaPg >= pvePg))) {
        return xclPtloadOk(s, phoff, phent, phnum, al_wrap((i + 1n)), va, sz, foff, hits);
      } else if (((!((pf & 1n) === 0n)) &&
        (va >= 0n) &&
        (end >= va) &&
        (va >= pv) &&
        (end <= al_wrap((pv + pfsz))) &&
        (al_wrap((po + al_wrap((va - pv)))) === foff))) {
        return xclPtloadOk(s, phoff, phent, phnum, al_wrap((i + 1n)), va, sz, foff, al_wrap((hits + 1n)));
      } else {
        return null;
      }
    }
  }
}

/** Collect executable STT_FUNC symbols: map name -> (vec file-offset address size), or 'dup if distinct ranges share a name. */
/** @param {string} s @param {bigint} shoff @param {bigint} shnum @param {bigint} so @param {bigint} stro @param {bigint} phoff @param {bigint} phent @param {bigint} phnum @param {bigint} i @param {bigint} n */
function xclSyms(s, shoff, shnum, so, stro, phoff, phent, phnum, i, n, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    const e = al_wrap((so + al_wrap((i * 24n))));
    const shndx = bytesU16At(s, al_wrap((e + 6n)));
    const val = bytesU64At(s, al_wrap((e + 8n)));
    const sz = bytesU64At(s, al_wrap((e + 16n)));
    const ok = (
      al_bool(((al_at(s, al_wrap((e + 4n))) & 15n) === 2n)) &&
      (al_bool((shndx > 0n)) && al_bool((shndx < shnum)))
    );
    const sh = (al_truthy(ok) ? xclShdr(s, shoff, shndx) : null);
    const foff = (al_truthy(ok) ? al_wrap((al_at(sh, 3n) + al_wrap((val - al_at(sh, 2n))))) : 0n);
    const good = (
      al_truthy(ok)
        ? (
          (!((al_at(sh, 1n) & 4n) === 0n))
            ? (
              (sz > 0n)
                ? (
                  (val >= al_at(sh, 2n))
                    ? (
                      (al_wrap((val + sz)) <= al_wrap((al_at(sh, 2n) + al_at(sh, 4n))))
                        ? (
                          (al_wrap((foff + sz)) <= al_len(s))
                            ? ((phnum === 0n) ? true : xclPtloadOk(s, phoff, phent, phnum, 0n, val, sz, foff, 0n))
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
    const nm = (al_truthy(ok) ? xclCstr(s, al_wrap((stro + bytesU32At(s, e)))) : "");
    const rec = (al_truthy(good) ? [foff, val, sz, shndx] : sym("bad"));
    const prev = (al_truthy(ok) ? (acc.get(nm) ?? null) : null);
    const nextV = ((!al_truthy(good)) ? sym("bad") : (al_eq(prev, sym("bad")) ? sym("bad") : (((prev === null) || al_equal(prev, rec)) ? rec : sym("dup"))));
    return xclSyms(s, shoff, shnum, so, stro, phoff, phent, phnum, al_wrap((i + 1n)), n, ((al_truthy(ok) && (al_len(nm) > 0n)) ? mapPut(acc, nm, nextV) : acc));
  }
}

/** Parse an ELF64 little-endian image: (vec arch syms) or an error string. */
/** @param {string} s */
function xclElf(s) {
  if (((al_len(s) < 64n) ||
    (!(al_equal(al_sub(s, 0n, 4n), (bytesByte(127n) + "ELF")))) ||
    (!(al_at(s, 4n) === 2n)) ||
    (!(al_at(s, 5n) === 1n)))) {
    return "not an ELF64 little-endian file";
  } else {
    const etype = bytesU16At(s, 16n);
    const mach = bytesU16At(s, 18n);
    const phoff = bytesU64At(s, 32n);
    const phent = bytesU16At(s, 54n);
    const phnum = bytesU16At(s, 56n);
    const shoff = bytesU64At(s, 40n);
    const shnum = bytesU16At(s, 60n);
    const arch = ((mach === 62n) ? "x86-64" : ((mach === 183n) ? "aarch64" : null));
    if ((arch === null)) {
      return "unsupported ELF machine (expected x86-64 or AArch64)";
    } else if (((!(etype === 1n)) &&
      ((phnum === 0n) ||
        (phent < 56n) ||
        (phoff < 0n) ||
        (al_wrap((phnum * phent)) > al_wrap((al_len(s) - phoff)))))) {
      return "missing or truncated ELF program headers";
    } else if ((shnum === 0n)) {
      return "no section headers and no .symtab (build the binary with -g)";
    } else if ((al_wrap((shoff + al_wrap((shnum * 64n)))) > al_len(s))) {
      return "truncated section headers";
    } else {
      const si = xclFindSymtab(s, shoff, 0n, shnum);
      if ((si < 0n)) {
        return "no .symtab (build the binary with -g)";
      } else {
        const sh = xclShdr(s, shoff, si);
        const lk = al_at(sh, 5n);
        if (((lk >= shnum) || (al_wrap((al_at(sh, 3n) + al_at(sh, 4n))) > al_len(s)))) {
          return "corrupt .symtab";
        } else {
          return [
            arch,
            xclSyms(s, shoff, shnum, al_at(sh, 3n), al_at(xclShdr(s, shoff, lk), 3n), phoff, phent, ((etype === 1n) ? 0n : phnum), 0n, al_wrap(al_div(al_at(sh, 4n), 24n)), new Map()),
            xclElfTextRelas(s, shoff, shnum, etype)
          ];
        }
      }
    }
  }
}

/** Print one leaf verdict line (and its errors); returns ok-p. */
/** @param {string} arch @param {string} sym_2 @param {bigint} size @caps !io @returns {boolean} */
function xclReport(arch, sym_2, r, size) {
  if (al_truthy(al_at(r, 0n))) {
    print(("CT-LEAF PASS " + arch + " " + sym_2 + ": " + al_str(al_at(r, 2n)) + " insns, " + al_str(size) + " B, " + al_str(al_at(r, 3n)) + " verdict branch(es)"));
  } else {
    print(("CT-LEAF FAIL " + arch + " " + sym_2 + ": " + al_str(xavListLen(al_at(r, 1n))) + " violation(s)"));
    xclPrintAll(al_at(r, 1n));
  }
  return al_at(r, 0n);
}

/** Audit each name of names found in syms; missing names fail when required. */
/** @param {string} s @param {string} arch @param {boolean} req @param {boolean} ok @param {bigint} cnt @caps !io @returns {[boolean, bigint]} */
function xclRunSyms(s, arch, syms, asym, relas, names, req, ok, cnt) {
  if ((names === null)) {
    return cons(ok, cnt);
  } else {
    const nm = head(names);
    const e = (syms.get(head(names)) ?? null);
    if ((e === null)) {
      if (al_truthy(req)) {
        print(("CT-LEAF FAIL " + arch + " " + nm + ": symbol not found"));
        return xclRunSyms(s, arch, syms, asym, relas, tail(names), req, null, cnt);
      } else {
        return xclRunSyms(s, arch, syms, asym, relas, tail(names), req, ok, cnt);
      }
    } else if (al_eq(e, sym("dup"))) {
      print(("CT-LEAF FAIL " + arch + " " + nm + ": duplicate executable symbol definitions"));
      return xclRunSyms(s, arch, syms, asym, relas, tail(names), req, null, al_wrap((cnt + 1n)));
    } else if (al_eq(e, sym("bad"))) {
      print(("CT-LEAF FAIL " + arch + " " + nm + ": symbol failed executable PT_LOAD/section validation"));
      return xclRunSyms(s, arch, syms, asym, relas, tail(names), req, null, al_wrap((cnt + 1n)));
    } else {
      const pol = (() => {
        const p = xclPolicy(arch, nm);
        if ((p === null)) {
          return [2n, 0n];
        } else {
          return p;
        }
      })();
      const r = xclAuditEx(s, al_at(e, 0n), al_at(e, 2n), al_at(e, 1n), arch, nm, pol, asym, relas);
      return xclRunSyms(s, arch, syms, asym, relas, tail(names), req, (al_truthy(xclReport(arch, nm, r, al_at(e, 2n))) ? ok : null), al_wrap((cnt + 1n)));
    }
  }
}

/** --ct-leaf <elf>: audit every known leaf present (and every --leaf name, which must be present). True on success. */
/** @param {string} path @caps (!io !fs-ro !try) @returns {boolean} */
function xclRunElf(path, want) {
  const rf = xaTry(
    (() => {
      return readFile(path);
    })
  );
  if ((!(vecp(rf) && al_eq(al_at(rf, 0n), sym("ok"))))) {
    print(("CT-LEAF FAIL " + path + ": read error: " + al_str((vecp(rf) ? al_at(rf, 1n) : rf))));
    return null;
  } else {
    const s = al_at(rf, 1n);
    const pe = xclElf(s);
    if (stringp(pe)) {
      print(("CT-LEAF FAIL " + path + ": " + pe));
      return null;
    } else {
      const arch = al_at(pe, 0n);
      const syms = al_at(pe, 1n);
      const relas = al_at(pe, 2n);
      const wantSh = ((vecp(relas) && (al_at(relas, 0n) === 1n)) ? al_at(relas, 1n) : -1n);
      const asym = xclAddrSymMapSec(syms, wantSh);
      const r = (
        (want === null)
          ? xclRunSyms(s, arch, syms, asym, relas, xclKnownLeaves(arch), null, true, 0n)
          : xclRunSyms(s, arch, syms, asym, relas, want, true, true, 0n)
      );
      print(("CT-LEAF SUMMARY " + arch + " " + path + ": " + al_str(tail(r)) + " leaves audited, " + (al_truthy(head(r)) ? "all pass" : "FAIL")));
      return (al_truthy(head(r)) ? al_bool((tail(r) > 0n)) : null);
    }
  }
}

/**
 * --ct-leaf-hex <hex>: audit a raw instruction stream for arch under the policy of leaf name nm (default: pointer
 * arguments, no verdict branches). True on success.
 */
/** @param {string} hex @param {string} arch @caps !io @returns {boolean} */
function xclRunHex(hex, arch, nm) {
  const code = xclUnhex(hex, 0n, null);
  if (((code === null) || (al_len(code) === 0n))) {
    print("CT-LEAF FAIL hex: malformed or empty hex stream");
    return null;
  } else {
    const name = ((nm === null) ? "hex" : nm);
    const pol = (() => {
      const p = ((nm === null) ? null : xclPolicy(arch, nm));
      if ((p === null)) {
        return [2n, 0n];
      } else {
        return p;
      }
    })();
    return xclReport(arch, name, xclAudit(code, 0n, al_len(code), 4194304n, arch, name, pol), al_len(code));
  }
}

