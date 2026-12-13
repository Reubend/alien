// [Alien pure view (ts) | 191 fns, 0 structs | 0 effectful]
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

/** 2^63, 2^64 and the signed/unsigned word bounds. */
export function xaBeLeafIvP63(): unknown {
  return 9223372036854775808n;
}

export function xaBeLeafIvP64(): unknown {
  return 18446744073709551616n;
}

export function xaBeLeafIvSmin(): unknown {
  return -9223372036854775808n;
}

export function xaBeLeafIvSmax(): unknown {
  return 9223372036854775807n;
}

export function xaBeLeafIvUmax(): unknown {
  return 18446744073709551615n;
}

/** Exact integer minimum / maximum. */
export function xaBeLeafIvMin(a: unknown, b: unknown): unknown {
  if ((a < b)) {
    return a;
  } else {
    return b;
  }
}

export function xaBeLeafIvMax(a: unknown, b: unknown): unknown {
  if ((a < b)) {
    return b;
  } else {
    return a;
  }
}

/** Exact 2^k for 0 <= k. */
export function xaBeLeafIvPow2(k: unknown): unknown {
  return xaBeLeafIvPow2Acc(k, 1n);
}

export function xaBeLeafIvPow2Acc(k: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return acc;
  } else {
    return xaBeLeafIvPow2Acc(al_wrap((k - 1n)), (2n * acc));
  }
}

/** Floor division of exact integer x by positive d (exact for negative x too). */
export function xaBeLeafIvFdiv(x: unknown, d: unknown): unknown {
  return al_div((x - al_mod(x, d)), d);
}

/** Round x up / down to a multiple of 8. */
export function xaBeLeafIvCeil8(x: unknown): unknown {
  if ((al_mod(x, 8n) === 0n)) {
    return x;
  } else {
    return (x + (8n - al_mod(x, 8n)));
  }
}

export function xaBeLeafIvFloor8(x: unknown): unknown {
  return (x - al_mod(x, 8n));
}

/** Smallest 2^k - 1 >= max(a, b) for non-negative a, b (`bit_ceil_mask`). */
export function xaBeLeafIvBcm(a: unknown, b: unknown): unknown {
  return xaBeLeafIvBcmLoop(xaBeLeafIvMax(a, b), 0n);
}

export function xaBeLeafIvBcmLoop(m: unknown, acc: unknown): unknown {
  if ((m <= acc)) {
    return acc;
  } else {
    return xaBeLeafIvBcmLoop(m, ((acc * 2n) + 1n));
  }
}

/** Put every `key value` pair of the flat list kvs into map m. */
export function xaBeLeafIvPuts(m: unknown, kvs: unknown): unknown {
  if (((kvs === null) || (tail(kvs) === null))) {
    return m;
  } else {
    return xaBeLeafIvPuts(mapPut(m, head(kvs), nth(1n, kvs)), tail(tail(kvs)));
  }
}

/** Field accessors. */
export function xaBeLeafIvLo(v: unknown): unknown {
  return al_vec_ref(v, 0n);
}

export function xaBeLeafIvHi(v: unknown): unknown {
  return al_vec_ref(v, 1n);
}

export function xaBeLeafIvUlo(v: unknown): unknown {
  return al_vec_ref(v, 2n);
}

export function xaBeLeafIvUhi(v: unknown): unknown {
  return al_vec_ref(v, 3n);
}

export function xaBeLeafIvZ(v: unknown): unknown {
  return al_vec_ref(v, 4n);
}

/** The top word `(top_s, top_u, Z = false)`. */
export function xaBeLeafIvTop(): unknown {
  return [xaBeLeafIvSmin(), xaBeLeafIvSmax(), 0n, xaBeLeafIvUmax(), null];
}

/** True when AV v is the top word. */
export function xaBeLeafIvTopP(v: unknown): unknown {
  return (
    vecp(v) &&
    (
      al_bool((xaBeLeafIvLo(v) === xaBeLeafIvSmin())) &&
      (
        al_bool((xaBeLeafIvHi(v) === xaBeLeafIvSmax())) &&
        (
          al_bool((xaBeLeafIvUlo(v) === 0n)) &&
          (al_bool((xaBeLeafIvUhi(v) === xaBeLeafIvUmax())) && al_bool((!al_truthy(xaBeLeafIvZ(v)))))
        )
      )
    )
  );
}

/**
 * One bridging + Z-rounding pass: `lo >= 0 -> U := U intersect S`, `uhi <= 2^63 - 1 -> S := S intersect U` (the ONLY
 * cross-view inference), and `Z` rounds both views inward to multiples of 8.
 */
export function xaBeLeafIvBridge(lo: unknown, hi: unknown, ulo: unknown, uhi: unknown, z: unknown): unknown {
  const u1lo = ((lo >= 0n) ? xaBeLeafIvMax(ulo, lo) : ulo);
  const u1hi = ((lo >= 0n) ? xaBeLeafIvMin(uhi, hi) : uhi);
  const s1lo = ((u1hi <= xaBeLeafIvSmax()) ? xaBeLeafIvMax(lo, u1lo) : lo);
  const s1hi = ((u1hi <= xaBeLeafIvSmax()) ? xaBeLeafIvMin(hi, u1hi) : hi);
  if (al_truthy(z)) {
    return [xaBeLeafIvCeil8(s1lo), xaBeLeafIvFloor8(s1hi), xaBeLeafIvCeil8(u1lo), xaBeLeafIvFloor8(u1hi)];
  } else {
    return [s1lo, s1hi, u1lo, u1hi];
  }
}

/**
 * Normalize raw bounds into an AV: clamp to the word ranges, bridge twice, and return 'bot when any view is empty
 * (an inverted interval is never stored).
 */
export function xaBeLeafIvNorm(lo: unknown, hi: unknown, ulo: unknown, uhi: unknown, z: unknown): unknown {
  const b1 = xaBeLeafIvBridge(xaBeLeafIvMax(lo, xaBeLeafIvSmin()), xaBeLeafIvMin(hi, xaBeLeafIvSmax()), xaBeLeafIvMax(ulo, 0n), xaBeLeafIvMin(uhi, xaBeLeafIvUmax()), z);
  const b2 = xaBeLeafIvBridge(nth(0n, b1), nth(1n, b1), nth(2n, b1), nth(3n, b1), z);
  if (((nth(0n, b2) > nth(1n, b2)) || (nth(2n, b2) > nth(3n, b2)))) {
    return sym("bot");
  } else {
    return [nth(0n, b2), nth(1n, b2), nth(2n, b2), nth(3n, b2), (al_truthy(z) ? true : null)];
  }
}

/** An AV from a signed interval only (top unsigned view), or top_s when `ok` is false or the bounds leave the word. */
export function xaBeLeafIvSv(ok: unknown, lo: unknown, hi: unknown, z: unknown): unknown {
  if ((al_truthy(ok) && (lo >= xaBeLeafIvSmin()) && (hi <= xaBeLeafIvSmax()) && (lo <= hi))) {
    return xaBeLeafIvNorm(lo, hi, 0n, xaBeLeafIvUmax(), z);
  } else {
    return xaBeLeafIvNorm(xaBeLeafIvSmin(), xaBeLeafIvSmax(), 0n, xaBeLeafIvUmax(), z);
  }
}

/** Combine an S result `sv` and a U result `(uok ulo uhi)` into one AV (each view keeps its own proof). */
export function xaBeLeafIvSu(sv: unknown, uok: unknown, ulo: unknown, uhi: unknown, z: unknown): unknown {
  const uOk = (
    al_truthy(uok)
      ? (al_bool((ulo >= 0n)) && (al_bool((uhi <= xaBeLeafIvUmax())) && al_bool((ulo <= uhi))))
      : null
  );
  if (al_eq(sv, sym("bot"))) {
    return sym("bot");
  } else {
    return xaBeLeafIvNorm(xaBeLeafIvLo(sv), xaBeLeafIvHi(sv), (al_truthy(uOk) ? ulo : 0n), (al_truthy(uOk) ? uhi : xaBeLeafIvUmax()), z);
  }
}

/** Hull (non-loop block-parameter join); 'bot is the identity. */
export function xaBeLeafIvJoin(a: unknown, b: unknown): unknown {
  if (al_eq(a, sym("bot"))) {
    return b;
  } else if (al_eq(b, sym("bot"))) {
    return a;
  } else {
    return xaBeLeafIvNorm(xaBeLeafIvMin(xaBeLeafIvLo(a), xaBeLeafIvLo(b)), xaBeLeafIvMax(xaBeLeafIvHi(a), xaBeLeafIvHi(b)), xaBeLeafIvMin(xaBeLeafIvUlo(a), xaBeLeafIvUlo(b)), xaBeLeafIvMax(xaBeLeafIvUhi(a), xaBeLeafIvUhi(b)), (al_truthy(xaBeLeafIvZ(a)) ? xaBeLeafIvZ(b) : null));
  }
}

/** Intersection (refinement); 'bot when empty. */
export function xaBeLeafIvMeet(a: unknown, b: unknown): unknown {
  if ((al_eq(a, sym("bot")) || al_eq(b, sym("bot")))) {
    return sym("bot");
  } else if ((a === null)) {
    return b;
  } else if ((b === null)) {
    return a;
  } else {
    return xaBeLeafIvNorm(xaBeLeafIvMax(xaBeLeafIvLo(a), xaBeLeafIvLo(b)), xaBeLeafIvMin(xaBeLeafIvHi(a), xaBeLeafIvHi(b)), xaBeLeafIvMax(xaBeLeafIvUlo(a), xaBeLeafIvUlo(b)), xaBeLeafIvMin(xaBeLeafIvUhi(a), xaBeLeafIvUhi(b)), al_or(xaBeLeafIvZ(a), () => xaBeLeafIvZ(b)));
  }
}

/** Containment `a subset-of b` (every concretization of a is one of b). */
export function xaBeLeafIvLeq(a: unknown, b: unknown): unknown {
  if (al_eq(a, sym("bot"))) {
    return true;
  } else if (al_eq(b, sym("bot"))) {
    return null;
  } else {
    return (
      (xaBeLeafIvLo(a) >= xaBeLeafIvLo(b))
        ? (
          (xaBeLeafIvHi(a) <= xaBeLeafIvHi(b))
            ? (
              (xaBeLeafIvUlo(a) >= xaBeLeafIvUlo(b))
                ? (
                  (xaBeLeafIvUhi(a) <= xaBeLeafIvUhi(b))
                    ? ((!al_truthy(xaBeLeafIvZ(b))) ? true : xaBeLeafIvZ(a))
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

/** Exact equality of two AVs. */
export function xaBeLeafIvEqv(a: unknown, b: unknown): unknown {
  return (al_truthy(xaBeLeafIvLeq(a, b)) ? xaBeLeafIvLeq(b, a) : null);
}

/**
 * Raw `i64` immediate k normalized to its 64-bit machine word FIRST (Sol R4-1): `u = k mod 2^64`,
 * `s = u - 2^64` if `u >= 2^63`; returns `(s . u)`.
 */
export function xaBeLeafIvWord(k: unknown): unknown {
  const u = al_mod(k, xaBeLeafIvP64());
  return cons(((u >= xaBeLeafIvP63()) ? (u - xaBeLeafIvP64()) : u), u);
}

/** The singleton AV of raw immediate k: `S = [s, s]`, `U = [u, u]`, `Z = ((u & 7) == 0)`. */
export function xaBeLeafIvConst(k: unknown): unknown {
  const w = xaBeLeafIvWord(k);
  return [head(w), head(w), tail(w), tail(w), al_bool((al_mod(tail(w), 8n) === 0n))];
}

/** Signed 61-bit fixnum range check of a raw `h.const` integer (NO wrapping: an out-of-range n is a BigInt). */
export function xaBeLeafIvFixP(n: unknown): unknown {
  return (numberp(n) && (al_bool((n >= -1152921504606846976n)) && al_bool((n <= 1152921504606846975n))));
}

/** Representation-tag seed of a packed parameter word (Section 3.3 Seeds), or nil for a tag with no word seed. */
export function xaBeLeafIvSeed(tag: unknown): unknown {
  if (al_equal(tag, "tagged-56-ptr")) {
    return xaBeLeafIvNorm(0n, (xaBeLeafIvPow2(59n) - 8n), 0n, xaBeLeafIvUmax(), true);
  } else if (al_equal(tag, "tagged-61-signed")) {
    return xaBeLeafIvNorm(xaBeLeafIvSmin(), (xaBeLeafIvP63() - 8n), 0n, xaBeLeafIvUmax(), true);
  } else if (al_equal(tag, "tagged-60-unsigned")) {
    return xaBeLeafIvNorm(0n, (xaBeLeafIvP63() - 8n), 0n, xaBeLeafIvUmax(), true);
  } else if (al_equal(tag, "raw-i32")) {
    return xaBeLeafIvNorm((0n - xaBeLeafIvPow2(34n)), (xaBeLeafIvPow2(34n) - 8n), 0n, xaBeLeafIvUmax(), true);
  } else if (al_equal(tag, "raw-u32")) {
    return xaBeLeafIvNorm(0n, (xaBeLeafIvPow2(35n) - 8n), 0n, xaBeLeafIvUmax(), true);
  } else if (al_equal(tag, "raw-u64-mod")) {
    return xaBeLeafIvTop();
  } else if (al_equal(tag, "raw-bool")) {
    return xaBeLeafIvNorm(0n, 1n, 0n, 1n, null);
  } else {
    return null;
  }
}

/** Normalized immediate shift count `u` when operand o is `(imm-i k)` with `0 <= u <= 63`, else nil (Sol R3-1). */
export function xaBeLeafIvShcnt(o: unknown): unknown {
  if ((pairp(o) && al_eq(head(o), sym("imm-i")) && numberp(nth(1n, o)))) {
    const u = tail(xaBeLeafIvWord(nth(1n, o)));
    if ((u <= 63n)) {
      return u;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Normalized `(s . u)` word of operand o when it is an `(imm-i k)` immediate, else nil. */
export function xaBeLeafIvImmw(o: unknown): unknown {
  if ((pairp(o) && al_eq(head(o), sym("imm-i")) && numberp(nth(1n, o)))) {
    return xaBeLeafIvWord(nth(1n, o));
  } else {
    return null;
  }
}

/** Bit width of a raw integer AIR type string (b1 counts as 1), or nil. */
export function xaBeLeafIvWidth(ty: unknown): unknown {
  if (al_equal(ty, "i8")) {
    return 8n;
  } else if (al_equal(ty, "i16")) {
    return 16n;
  } else if (al_equal(ty, "i32")) {
    return 32n;
  } else if (al_equal(ty, "i64")) {
    return 64n;
  } else if (al_equal(ty, "b1")) {
    return 1n;
  } else {
    return null;
  }
}

/** `l.add` / `l.sub` exact S and U views with Z when both operands have Z. */
export function xaBeLeafIvAddsub(subP: unknown, a: unknown, b: unknown): unknown {
  const lo = (al_truthy(subP) ? (xaBeLeafIvLo(a) - xaBeLeafIvHi(b)) : (xaBeLeafIvLo(a) + xaBeLeafIvLo(b)));
  const hi = (al_truthy(subP) ? (xaBeLeafIvHi(a) - xaBeLeafIvLo(b)) : (xaBeLeafIvHi(a) + xaBeLeafIvHi(b)));
  const z = (al_truthy(xaBeLeafIvZ(a)) ? xaBeLeafIvZ(b) : null);
  const sv = xaBeLeafIvSv(true, lo, hi, z);
  if (al_truthy(subP)) {
    return xaBeLeafIvSu(sv, al_bool((xaBeLeafIvUlo(a) >= xaBeLeafIvUhi(b))), (xaBeLeafIvUlo(a) - xaBeLeafIvUhi(b)), (xaBeLeafIvUhi(a) - xaBeLeafIvUlo(b)), z);
  } else {
    return xaBeLeafIvSu(sv, true, (xaBeLeafIvUlo(a) + xaBeLeafIvUlo(b)), (xaBeLeafIvUhi(a) + xaBeLeafIvUhi(b)), z);
  }
}

/** Singleton normalized `(s . u)` word of AV v when either view is a singleton, else nil. */
export function xaBeLeafIvSingw(v: unknown): unknown {
  if ((v === null)) {
    return null;
  } else if ((xaBeLeafIvLo(v) === xaBeLeafIvHi(v))) {
    return xaBeLeafIvWord(xaBeLeafIvLo(v));
  } else if ((xaBeLeafIvUlo(v) === xaBeLeafIvUhi(v))) {
    return xaBeLeafIvWord(xaBeLeafIvUlo(v));
  } else {
    return null;
  }
}

/** `l.mul` (d): constant or singleton factor (either operand order) gives both views; otherwise top. Z when either. */
export function xaBeLeafIvMul(a: unknown, b: unknown, oa: unknown, ob: unknown): unknown {
  const wb = (() => {
    const iw = xaBeLeafIvImmw(ob);
    if (al_truthy(iw)) {
      return iw;
    } else {
      return xaBeLeafIvSingw(b);
    }
  })();
  const wa = (() => {
    const iw = xaBeLeafIvImmw(oa);
    if (al_truthy(iw)) {
      return iw;
    } else {
      return xaBeLeafIvSingw(a);
    }
  })();
  const x = ((wb === null) ? b : a);
  const w = ((wb === null) ? wa : wb);
  const z = al_or(xaBeLeafIvZ(a), () => xaBeLeafIvZ(b));
  if ((w === null)) {
    return xaBeLeafIvSv(null, 0n, 0n, z);
  } else {
    const c = head(w);
    const p1 = (xaBeLeafIvLo(x) * c);
    const p2 = (xaBeLeafIvHi(x) * c);
    const sv = xaBeLeafIvSv(true, xaBeLeafIvMin(p1, p2), xaBeLeafIvMax(p1, p2), z);
    return xaBeLeafIvSu(sv, al_bool((c >= 0n)), (xaBeLeafIvUlo(x) * c), (xaBeLeafIvUhi(x) * c), z);
  }
}

/** `l.and` with a constant/singleton mask (either order) or general intervals; Z(x) with mask in [0, 7] is 0. */
export function xaBeLeafIvAnd(a: unknown, b: unknown, oa: unknown, ob: unknown): unknown {
  const wb = (() => {
    const iw = xaBeLeafIvImmw(ob);
    if (al_truthy(iw)) {
      return iw;
    } else {
      return xaBeLeafIvSingw(b);
    }
  })();
  const wa = (() => {
    const iw = xaBeLeafIvImmw(oa);
    if (al_truthy(iw)) {
      return iw;
    } else {
      return xaBeLeafIvSingw(a);
    }
  })();
  const x = ((wb === null) ? b : a);
  const w = ((wb === null) ? wa : wb);
  if ((w === null)) {
    const z = al_or(xaBeLeafIvZ(a), () => xaBeLeafIvZ(b));
    const nn = (al_bool((xaBeLeafIvLo(a) >= 0n)) && al_bool((xaBeLeafIvLo(b) >= 0n)));
    const sv = xaBeLeafIvSv(nn, 0n, xaBeLeafIvMin(xaBeLeafIvHi(a), xaBeLeafIvHi(b)), z);
    return xaBeLeafIvSu(sv, true, 0n, xaBeLeafIvMin(xaBeLeafIvUhi(a), xaBeLeafIvUhi(b)), z);
  } else {
    const ms = head(w);
    const mu = tail(w);
    const z = al_or(xaBeLeafIvZ(x), () => al_bool((al_mod(mu, 8n) === 0n)));
    if ((al_truthy(xaBeLeafIvZ(x)) && (ms >= 0n) && (ms <= 7n))) {
      return xaBeLeafIvConst(0n);
    } else {
      return xaBeLeafIvSu(xaBeLeafIvSv(al_bool((ms >= 0n)), 0n, ((xaBeLeafIvLo(x) >= 0n) ? xaBeLeafIvMin(xaBeLeafIvHi(x), ms) : ms), z), true, 0n, xaBeLeafIvMin(xaBeLeafIvUhi(x), mu), z);
    }
  }
}

/** `l.or` / `l.xor` of non-negative signed intervals; `l.or` also has an unsigned rule. Z when both. */
export function xaBeLeafIvOrxor(xorP: unknown, a: unknown, b: unknown): unknown {
  const z = (al_truthy(xaBeLeafIvZ(a)) ? xaBeLeafIvZ(b) : null);
  const nn = (al_bool((xaBeLeafIvLo(a) >= 0n)) && al_bool((xaBeLeafIvLo(b) >= 0n)));
  const sv = (
    al_truthy(nn)
      ? xaBeLeafIvSv(true, (al_truthy(xorP) ? 0n : xaBeLeafIvMax(xaBeLeafIvLo(a), xaBeLeafIvLo(b))), xaBeLeafIvBcm(xaBeLeafIvHi(a), xaBeLeafIvHi(b)), z)
      : xaBeLeafIvSv(null, 0n, 0n, z)
  );
  return xaBeLeafIvSu(sv, al_bool((!al_truthy(xorP))), xaBeLeafIvMax(xaBeLeafIvUlo(a), xaBeLeafIvUlo(b)), xaBeLeafIvBcm(xaBeLeafIvUhi(a), xaBeLeafIvUhi(b)), z);
}

/**
 * `l.shl` / `l.shr` / `l.sar` by a normalized immediate count `0 <= k <= 63` or a variable count whose proven unsigned
 * interval lies inside `[0, 63]` (no mod-64 wrap); any out-of-range immediate count is top with NO Z (Sol R3-1).
 */
export function xaBeLeafIvShift(op: unknown, a: unknown, ob: unknown): unknown {
  return xaBeLeafIvShift2(op, a, null, ob);
}

export function xaBeLeafIvShift2(op: unknown, a: unknown, b: unknown, ob: unknown): unknown {
  const immP = (pairp(ob) && al_eq(head(ob), sym("imm-i")));
  const k = (al_truthy(immP) ? xaBeLeafIvShcnt(ob) : null);
  const varOk = (
    al_bool((!al_truthy(immP))) &&
    (
      pairp(ob) &&
      (
        al_eq(head(ob), sym("var")) &&
        (al_bool((!(b === null))) && al_bool((xaBeLeafIvUhi(b) <= 63n)))
      )
    )
  );
  if ((!(k === null))) {
    return xaBeLeafIvShiftRng(op, a, k, k);
  } else if (al_truthy(varOk)) {
    return xaBeLeafIvShiftRng(op, a, xaBeLeafIvUlo(b), xaBeLeafIvUhi(b));
  } else if ((al_equal(op, "l.shl") && pairp(ob) && al_eq(head(ob), sym("var")) && al_truthy(xaBeLeafIvZ(a)))) {
    return xaBeLeafIvNorm(xaBeLeafIvSmin(), xaBeLeafIvSmax(), 0n, xaBeLeafIvUmax(), true);
  } else {
    return xaBeLeafIvTop();
  }
}

/** Exact `l.shl` / `l.shr` / `l.sar` over proven shift-count range `0 <= klo <= khi <= 63`. */
export function xaBeLeafIvShiftRng(op: unknown, a: unknown, klo: unknown, khi: unknown): unknown {
  const plo = xaBeLeafIvPow2(klo);
  const phi = xaBeLeafIvPow2(khi);
  if (al_equal(op, "l.shl")) {
    const z = ((klo >= 3n) ? true : xaBeLeafIvZ(a));
    const alo = xaBeLeafIvLo(a);
    const ahi = xaBeLeafIvHi(a);
    const slo = ((alo >= 0n) ? (alo * plo) : (alo * phi));
    const shi = ((ahi <= 0n) ? (ahi * plo) : (ahi * phi));
    return xaBeLeafIvSu(xaBeLeafIvSv(true, slo, shi, z), true, (xaBeLeafIvUlo(a) * plo), (xaBeLeafIvUhi(a) * phi), z);
  } else if (al_equal(op, "l.shr")) {
    return xaBeLeafIvSu(xaBeLeafIvSv(al_bool((xaBeLeafIvLo(a) >= 0n)), xaBeLeafIvFdiv(xaBeLeafIvLo(a), phi), xaBeLeafIvFdiv(xaBeLeafIvHi(a), plo), null), true, xaBeLeafIvFdiv(xaBeLeafIvUlo(a), phi), xaBeLeafIvFdiv(xaBeLeafIvUhi(a), plo), null);
  } else {
    return xaBeLeafIvSv(true, xaBeLeafIvMin(xaBeLeafIvFdiv(xaBeLeafIvLo(a), plo), xaBeLeafIvFdiv(xaBeLeafIvLo(a), phi)), xaBeLeafIvMax(xaBeLeafIvFdiv(xaBeLeafIvHi(a), plo), xaBeLeafIvFdiv(xaBeLeafIvHi(a), phi)), null);
  }
}

/** Exact unbounded range of an overflow-checked op (c): `(lo . hi)`. */
export function xaBeLeafIvOvfRange(op: unknown, a: unknown, b: unknown): unknown {
  if (al_equal(op, "l.add.ovf")) {
    return cons((xaBeLeafIvLo(a) + xaBeLeafIvLo(b)), (xaBeLeafIvHi(a) + xaBeLeafIvHi(b)));
  } else if (al_equal(op, "l.sub.ovf")) {
    return cons((xaBeLeafIvLo(a) - xaBeLeafIvHi(b)), (xaBeLeafIvHi(a) - xaBeLeafIvLo(b)));
  } else {
    const p1 = (xaBeLeafIvLo(a) * xaBeLeafIvLo(b));
    const p2 = (xaBeLeafIvLo(a) * xaBeLeafIvHi(b));
    const p3 = (xaBeLeafIvHi(a) * xaBeLeafIvLo(b));
    const p4 = (xaBeLeafIvHi(a) * xaBeLeafIvHi(b));
    return cons(
      xaBeLeafIvMin(xaBeLeafIvMin(p1, p2), xaBeLeafIvMin(p3, p4)),
      xaBeLeafIvMax(xaBeLeafIvMax(p1, p2), xaBeLeafIvMax(p3, p4))
    );
  }
}

/** True when the exact overflow-op range lies inside the signed word, so its flag is the constant false. */
export function xaBeLeafIvOvfFitsP(op: unknown, a: unknown, b: unknown): unknown {
  const r = xaBeLeafIvOvfRange(op, a, b);
  return (al_bool((head(r) >= xaBeLeafIvSmin())) && al_bool((tail(r) <= xaBeLeafIvSmax())));
}

/** Result `r` of an overflow-checked op: the exact range when it fits, else top_s; Z per (e). */
export function xaBeLeafIvOvfVal(op: unknown, a: unknown, b: unknown): unknown {
  const r = xaBeLeafIvOvfRange(op, a, b);
  const z = (
    al_equal(op, "l.mul.ovf")
      ? al_or(xaBeLeafIvZ(a), () => xaBeLeafIvZ(b))
      : (al_truthy(xaBeLeafIvZ(a)) ? xaBeLeafIvZ(b) : null)
  );
  return xaBeLeafIvSv(xaBeLeafIvOvfFitsP(op, a, b), head(r), tail(r), z);
}

/**
 * Transfer of one `i64`-destination ALU op over operand AVs `a`, `b` (operands `oa`, `ob`, source type `sty` of the
 * first operand for `l.zext`/`l.sext`). Every op without an exact rule is top (Z false).
 */
export function xaBeLeafIvXfer(op: unknown, a: unknown, b: unknown, oa: unknown, ob: unknown, sty: unknown): unknown {
  if (al_equal(op, "l.add")) {
    return xaBeLeafIvAddsub(null, a, b);
  } else if (al_equal(op, "l.sub")) {
    return xaBeLeafIvAddsub(true, a, b);
  } else if (al_equal(op, "l.mul")) {
    return xaBeLeafIvMul(a, b, oa, ob);
  } else if (al_equal(op, "l.neg")) {
    return xaBeLeafIvSv(al_bool((xaBeLeafIvLo(a) > xaBeLeafIvSmin())), (0n - xaBeLeafIvHi(a)), (0n - xaBeLeafIvLo(a)), xaBeLeafIvZ(a));
  } else if (al_equal(op, "l.not")) {
    return xaBeLeafIvNorm((-1n - xaBeLeafIvHi(a)), (-1n - xaBeLeafIvLo(a)), (xaBeLeafIvUmax() - xaBeLeafIvUhi(a)), (xaBeLeafIvUmax() - xaBeLeafIvUlo(a)), null);
  } else if (al_equal(op, "l.and")) {
    return xaBeLeafIvAnd(a, b, oa, ob);
  } else if (al_equal(op, "l.or")) {
    return xaBeLeafIvOrxor(null, a, b);
  } else if (al_equal(op, "l.xor")) {
    return xaBeLeafIvOrxor(true, a, b);
  } else if ((al_equal(op, "l.shl") || al_equal(op, "l.shr") || al_equal(op, "l.sar"))) {
    return xaBeLeafIvShift2(op, a, b, ob);
  } else if (al_equal(op, "l.urem")) {
    if ((al_truthy(b) && (xaBeLeafIvUlo(b) >= 1n))) {
      return xaBeLeafIvNorm(xaBeLeafIvSmin(), xaBeLeafIvSmax(), 0n, xaBeLeafIvMin(xaBeLeafIvUhi(a), (xaBeLeafIvUhi(b) - 1n)), null);
    } else {
      return xaBeLeafIvTop();
    }
  } else if (al_equal(op, "l.udiv")) {
    if ((al_truthy(b) && (xaBeLeafIvUlo(b) >= 1n))) {
      return xaBeLeafIvNorm(xaBeLeafIvSmin(), xaBeLeafIvSmax(), xaBeLeafIvFdiv(xaBeLeafIvUlo(a), xaBeLeafIvUhi(b)), xaBeLeafIvFdiv(xaBeLeafIvUhi(a), xaBeLeafIvUlo(b)), null);
    } else {
      return xaBeLeafIvTop();
    }
  } else if (al_equal(op, "l.srem")) {
    if ((al_truthy(b) && (xaBeLeafIvLo(b) >= 1n))) {
      return xaBeLeafIvSv(true, ((xaBeLeafIvLo(a) >= 0n) ? 0n : xaBeLeafIvMax(xaBeLeafIvLo(a), (1n - xaBeLeafIvHi(b)))), ((xaBeLeafIvHi(a) <= 0n) ? 0n : xaBeLeafIvMin(xaBeLeafIvHi(a), (xaBeLeafIvHi(b) - 1n))), null);
    } else {
      return xaBeLeafIvTop();
    }
  } else if (al_equal(op, "l.sdiv")) {
    if ((al_truthy(b) && (xaBeLeafIvLo(a) >= 0n) && (xaBeLeafIvLo(b) >= 1n))) {
      return xaBeLeafIvSv(true, xaBeLeafIvFdiv(xaBeLeafIvLo(a), xaBeLeafIvHi(b)), xaBeLeafIvFdiv(xaBeLeafIvHi(a), xaBeLeafIvLo(b)), null);
    } else {
      return xaBeLeafIvTop();
    }
  } else if (al_equal(op, "l.umulh")) {
    return xaBeLeafIvNorm(xaBeLeafIvSmin(), xaBeLeafIvSmax(), 0n, xaBeLeafIvFdiv((xaBeLeafIvUhi(a) * xaBeLeafIvUhi(b)), xaBeLeafIvP64()), null);
  } else if (al_equal(op, "l.zext")) {
    const w = xaBeLeafIvWidth(sty);
    if ((w === null)) {
      return xaBeLeafIvTop();
    } else if ((w === 64n)) {
      return a;
    } else {
      return xaBeLeafIvNorm(0n, (xaBeLeafIvPow2(w) - 1n), 0n, (xaBeLeafIvPow2(w) - 1n), null);
    }
  } else if (al_equal(op, "l.sext")) {
    const w = xaBeLeafIvWidth(sty);
    if (((w === null) || (w === 1n))) {
      return xaBeLeafIvTop();
    } else if ((w === 64n)) {
      return a;
    } else {
      return xaBeLeafIvSv(true, (0n - xaBeLeafIvPow2(al_wrap((w - 1n)))), (xaBeLeafIvPow2(al_wrap((w - 1n))) - 1n), null);
    }
  } else {
    return xaBeLeafIvTop();
  }
}

/** Constrain the S (or U when `u-p`) view of v to [lo, hi]. */
export function xaBeLeafIvCs(v: unknown, uP: unknown, lo: unknown, hi: unknown): unknown {
  if (al_truthy(uP)) {
    return xaBeLeafIvMeet(v, xaBeLeafIvNorm(xaBeLeafIvSmin(), xaBeLeafIvSmax(), lo, hi, null));
  } else {
    return xaBeLeafIvMeet(v, xaBeLeafIvNorm(lo, hi, 0n, xaBeLeafIvUmax(), null));
  }
}

/** Refine `x < y` (strict) or `x <= y` on the S or U view: `(x' . y')`, or 'bot when infeasible. */
export function xaBeLeafIvRfLt(x: unknown, y: unknown, strict: unknown, uP: unknown): unknown {
  const d = (al_truthy(strict) ? 1n : 0n);
  const xhi = (al_truthy(uP) ? xaBeLeafIvUhi(y) : xaBeLeafIvHi(y));
  const ylo = (al_truthy(uP) ? xaBeLeafIvUlo(x) : xaBeLeafIvLo(x));
  const x1 = xaBeLeafIvCs(x, uP, (al_truthy(uP) ? 0n : xaBeLeafIvSmin()), (xhi - d));
  const y1 = xaBeLeafIvCs(y, uP, (ylo + d), (al_truthy(uP) ? xaBeLeafIvUmax() : xaBeLeafIvSmax()));
  if ((al_eq(x1, sym("bot")) || al_eq(y1, sym("bot")))) {
    return sym("bot");
  } else {
    return cons(x1, y1);
  }
}

/**
 * Remove the single word of y from x on both views when y is a singleton in either view and the point sits on a bound
 * (x != y). Both views name the SAME word, so a signed singleton c is the unsigned word `c mod 2^64` and an unsigned
 * singleton u is the signed word `u - 2^64` when `u >= 2^63`: the unsigned point is never read from a U view that a
 * transfer left at top_u (a computed negative singleton such as `(l.sub 0 8)` keeps `U = top_u`).
 */
export function xaBeLeafIvRfNe1(x: unknown, y: unknown): unknown {
  if (((xaBeLeafIvLo(y) === xaBeLeafIvHi(y)) || (xaBeLeafIvUlo(y) === xaBeLeafIvUhi(y)))) {
    const s1 = al_bool((xaBeLeafIvLo(y) === xaBeLeafIvHi(y)));
    const u1 = al_bool((xaBeLeafIvUlo(y) === xaBeLeafIvUhi(y)));
    const c = (al_truthy(s1) ? xaBeLeafIvLo(y) : head(xaBeLeafIvWord(xaBeLeafIvUlo(y))));
    const cu = (al_truthy(u1) ? xaBeLeafIvUlo(y) : tail(xaBeLeafIvWord(xaBeLeafIvLo(y))));
    const lo = ((xaBeLeafIvLo(x) === c) ? (c + 1n) : xaBeLeafIvLo(x));
    const hi = ((xaBeLeafIvHi(x) === c) ? (c - 1n) : xaBeLeafIvHi(x));
    const ulo = ((xaBeLeafIvUlo(x) === cu) ? (cu + 1n) : xaBeLeafIvUlo(x));
    const uhi = ((xaBeLeafIvUhi(x) === cu) ? (cu - 1n) : xaBeLeafIvUhi(x));
    return xaBeLeafIvNorm(lo, hi, ulo, uhi, xaBeLeafIvZ(x));
  } else {
    return x;
  }
}

/**
 * Refine operand AVs `(x . y)` of compare op on edge truth `tv`: `(x' . y')`, 'bot when that edge is infeasible,
 * or nil when op is not a refinable compare.
 */
export function xaBeLeafIvRefine(op: unknown, x: unknown, y: unknown, tv: unknown): unknown {
  const uP = (
    al_equal(op, "l.ult") ||
    (al_equal(op, "l.ule") || (al_equal(op, "l.ugt") || al_equal(op, "l.uge")))
  );
  if ((al_equal(op, "l.lt") || al_equal(op, "l.ult"))) {
    if (al_truthy(tv)) {
      return xaBeLeafIvRfLt(x, y, true, uP);
    } else {
      return xaBeLeafIvRfSwap(xaBeLeafIvRfLt(y, x, null, uP));
    }
  } else if ((al_equal(op, "l.le") || al_equal(op, "l.ule"))) {
    if (al_truthy(tv)) {
      return xaBeLeafIvRfLt(x, y, null, uP);
    } else {
      return xaBeLeafIvRfSwap(xaBeLeafIvRfLt(y, x, true, uP));
    }
  } else if ((al_equal(op, "l.gt") || al_equal(op, "l.ugt"))) {
    if (al_truthy(tv)) {
      return xaBeLeafIvRfSwap(xaBeLeafIvRfLt(y, x, true, uP));
    } else {
      return xaBeLeafIvRfLt(x, y, null, uP);
    }
  } else if ((al_equal(op, "l.ge") || al_equal(op, "l.uge"))) {
    if (al_truthy(tv)) {
      return xaBeLeafIvRfSwap(xaBeLeafIvRfLt(y, x, null, uP));
    } else {
      return xaBeLeafIvRfLt(x, y, true, uP);
    }
  } else if (((al_equal(op, "l.eq") && al_truthy(tv)) || (al_equal(op, "l.ne") && (!al_truthy(tv))))) {
    const m = xaBeLeafIvMeet(x, y);
    if (al_eq(m, sym("bot"))) {
      return sym("bot");
    } else {
      return cons(m, m);
    }
  } else if ((al_equal(op, "l.eq") || al_equal(op, "l.ne"))) {
    const x1 = xaBeLeafIvRfNe1(x, y);
    const y1 = xaBeLeafIvRfNe1(y, x);
    if ((al_eq(x1, sym("bot")) || al_eq(y1, sym("bot")))) {
      return sym("bot");
    } else {
      return cons(x1, y1);
    }
  } else {
    return null;
  }
}

/** Swap a refinement pair (or pass 'bot through). */
export function xaBeLeafIvRfSwap(p: unknown): unknown {
  if (al_eq(p, sym("bot"))) {
    return sym("bot");
  } else {
    return cons(tail(p), head(p));
  }
}

/** Evaluate a compare to 'true / 'false / nil: an infeasible true edge proves false, an infeasible false edge true. */
export function xaBeLeafIvCmpEval(op: unknown, x: unknown, y: unknown): unknown {
  const rt = xaBeLeafIvRefine(op, x, y, true);
  const rf = xaBeLeafIvRefine(op, x, y, null);
  if (((rt === null) || (rf === null))) {
    return null;
  } else if ((al_eq(rt, sym("bot")) && al_eq(rf, sym("bot")))) {
    return null;
  } else if (al_eq(rt, sym("bot"))) {
    return sym("false");
  } else if (al_eq(rf, sym("bot"))) {
    return sym("true");
  } else {
    return null;
  }
}

/** True when op is an integer compare the domain refines. */
export function xaBeLeafIvCmpOpP(op: unknown): unknown {
  return xaBeX64LeafInP(
    op,
    ["l.eq", "l.ne", "l.lt", "l.le", "l.gt", "l.ge", "l.ult", "l.ule", "l.ugt", "l.uge"]
  );
}

/** Collect `(slot name args)` for every block reference of terminator `tm` (slot 0 jump, 1/2 br true/false, 3.. switch). */
export function xaBeLeafIvTermRefs(tm: unknown): unknown {
  const op = al_str(xaAirTermOp(tm));
  const ta = xaAirTermArgs(tm);
  if (al_equal(op, "jump")) {
    return xaBeLeafIvBrefs(ta, 0n, null);
  } else if (al_equal(op, "br")) {
    return xaBeLeafIvBrefs(tail(ta), 1n, null);
  } else if (al_equal(op, "switch")) {
    return xaBeLeafIvBrefs(tail(ta), 3n, null);
  } else {
    return null;
  }
}

/** Walk operands `os` from slot `k`, collecting blk-refs directly or one level inside a switch arm. */
export function xaBeLeafIvBrefs(os: unknown, k: unknown, acc: unknown): unknown {
  if ((os === null)) {
    return reverse(acc);
  } else if ((pairp(head(os)) && al_eq(head(head(os)), sym("blk-ref")))) {
    return xaBeLeafIvBrefs(tail(os), al_wrap((k + 1n)), cons([k, nth(1n, head(os)), nth(2n, head(os))], acc));
  } else if ((pairp(head(os)) &&
    al_eq(head(head(os)), sym("sw-arm")) &&
    pairp(tail(tail(head(os)))) &&
    pairp(nth(2n, head(os))) &&
    al_eq(head(nth(2n, head(os))), sym("blk-ref")))) {
    const r = nth(2n, head(os));
    return xaBeLeafIvBrefs(tail(os), al_wrap((k + 1n)), cons([k, nth(1n, r), nth(2n, r)], acc));
  } else {
    return xaBeLeafIvBrefs(tail(os), k, acc);
  }
}

/**
 * Index block names, instruction definitions, SSA types and use sites into a CFG map, or 'fail on an unknown target
 * or a duplicate block/SSA name.
 */
export function xaBeLeafIvCfg(fn: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  const nb = xaAirVNblks(blks);
  const bi = xaBeLeafIvCfgNames(blks, 0n, nb, new Map());
  if (al_eq(bi, sym("fail"))) {
    return sym("fail");
  } else {
    const c = xaBeLeafIvCfgBlks(blks, 0n, nb, bi, xaBeLeafIvPuts(new Map(), [
      "nb",
      nb,
      "bidx",
      bi,
      "succ",
      new Map(),
      "pred",
      new Map(),
      "ins",
      new Map(),
      "pblk",
      new Map(),
      "ty",
      xaBeLeafIvCfgPtys(xaAirFnParams(fn), new Map())
    ]));
    if (al_eq(c, sym("fail"))) {
      return sym("fail");
    } else {
      return mapPut(mapPut(c, "blks", blks), "uses", xaBeLeafIvCfgUses(blks, 0n, nb, new Map()));
    }
  }
}

/** Map block names to indices, rejecting duplicates. */
export function xaBeLeafIvCfgNames(blks: unknown, b: unknown, nb: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const nm = xaAirBlkName(xaAirVBlkAt(blks, b));
    if (m.has(nm)) {
      return sym("fail");
    } else {
      return xaBeLeafIvCfgNames(blks, al_wrap((b + 1n)), nb, mapPut(m, nm, b));
    }
  }
}

/** Record function parameter types. */
export function xaBeLeafIvCfgPtys(ps: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    return xaBeLeafIvCfgPtys(tail(ps), mapPut(m, xaAirVParamName(head(ps)), al_str(xaAirVParamType(head(ps)))));
  }
}

/** Add one block's parameters, instructions and terminator edges to CFG map c. */
export function xaBeLeafIvCfgBlks(blks: unknown, b: unknown, nb: unknown, bi: unknown, c: unknown): unknown {
  if ((b >= nb)) {
    return c;
  } else {
    const blk = xaAirVBlkAt(blks, b);
    const bps = xaAirBlkParams(blk);
    const ty1 = xaBeLeafIvCfgBpTys(bps, (c.get("ty") ?? null), new Map(), al_bool((b === 0n)));
    const pb1 = xaBeLeafIvCfgPblks(bps, b, (c.get("pblk") ?? null));
    const ii = (
      al_eq(ty1, sym("fail"))
        ? sym("fail")
        : xaBeLeafIvCfgInsts(xaAirBlkInsts(blk), 0n, xaAirVNinsts(xaAirBlkInsts(blk)), b, (c.get("ins") ?? null), ty1)
    );
    const refs = xaBeLeafIvTermRefs(xaAirBlkTerm(blk));
    const e = (
      al_eq(ii, sym("fail"))
        ? sym("fail")
        : xaBeLeafIvCfgEdges(refs, b, bi, (c.get("succ") ?? null), (c.get("pred") ?? null))
    );
    if (al_eq(e, sym("fail"))) {
      return sym("fail");
    } else {
      return xaBeLeafIvCfgBlks(blks, al_wrap((b + 1n)), nb, bi, mapPut(mapPut(mapPut(mapPut(mapPut(c, "ins", head(ii)), "ty", tail(ii)), "pblk", pb1), "succ", head(e)), "pred", tail(e)));
    }
  }
}

/** Record `param-name -> defining block index` for every block parameter (including block 0 and spliced headers). */
export function xaBeLeafIvCfgPblks(ps: unknown, b: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    return xaBeLeafIvCfgPblks(tail(ps), b, mapPut(m, xaAirVParamName(head(ps)), b));
  }
}

/** Record block-parameter types (the entry block's parameters mirror the function parameters). */
export function xaBeLeafIvCfgBpTys(ps: unknown, ty: unknown, seen: unknown, entryP: unknown): unknown {
  if ((ps === null)) {
    return ty;
  } else if (((!al_truthy(entryP)) && ty.has(xaAirVParamName(head(ps))))) {
    return sym("fail");
  } else {
    return xaBeLeafIvCfgBpTys(tail(ps), mapPut(ty, xaAirVParamName(head(ps)), al_str(xaAirVParamType(head(ps)))), seen, entryP);
  }
}

/** Record `name -> (block . inst)` and destination types for instructions i..n-1 of block b. */
export function xaBeLeafIvCfgInsts(insts: unknown, i: unknown, n: unknown, b: unknown, im: unknown, ty: unknown): unknown {
  if ((i >= n)) {
    return cons(im, ty);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const r = xaBeLeafIvCfgDsts(xaAirInstDsts(ins), b, ins, im, ty);
    if (al_eq(r, sym("fail"))) {
      return sym("fail");
    } else {
      return xaBeLeafIvCfgInsts(insts, al_wrap((i + 1n)), n, b, head(r), tail(r));
    }
  }
}

/** Record each destination of one instruction. */
export function xaBeLeafIvCfgDsts(ds: unknown, b: unknown, ins: unknown, im: unknown, ty: unknown): unknown {
  if ((ds === null)) {
    return cons(im, ty);
  } else if (((xaAirVDstName(head(ds)) === null) || ty.has(xaAirVDstName(head(ds))))) {
    return sym("fail");
  } else {
    return xaBeLeafIvCfgDsts(tail(ds), b, ins, mapPut(im, xaAirVDstName(head(ds)), cons(b, ins)), mapPut(ty, xaAirVDstName(head(ds)), al_str(xaAirVDstType(head(ds)))));
  }
}

/** Record successor refs `(slot tgt args)` of b and predecessor refs `(b slot args)` of each target. */
export function xaBeLeafIvCfgEdges(refs: unknown, b: unknown, bi: unknown, sm: unknown, pm: unknown): unknown {
  if ((refs === null)) {
    return cons((sm.has(b) ? sm : mapPut(sm, b, null)), pm);
  } else {
    const r = head(refs);
    const tgt = (bi.has(nth(1n, r)) ? (bi.get(nth(1n, r)) ?? null) : null);
    if ((tgt === null)) {
      return sym("fail");
    } else {
      return xaBeLeafIvCfgEdges(tail(refs), b, bi, mapPut(sm, b, xaAppendFast((sm.has(b) ? (sm.get(b) ?? null) : null), [[nth(0n, r), tgt, nth(2n, r)]])), mapPut(pm, tgt, xaAppendFast((pm.has(tgt) ? (pm.get(tgt) ?? null) : null), [[b, nth(0n, r), nth(2n, r)]])));
    }
  }
}

/** Map each SSA name to the list of block indices whose instructions or terminator read it. */
export function xaBeLeafIvCfgUses(blks: unknown, b: unknown, nb: unknown, um: unknown): unknown {
  if ((b >= nb)) {
    return um;
  } else {
    const blk = xaAirVBlkAt(blks, b);
    const u1 = xaBeLeafIvUsesInsts(xaAirBlkInsts(blk), 0n, xaAirVNinsts(xaAirBlkInsts(blk)), b, um);
    return xaBeLeafIvCfgUses(blks, al_wrap((b + 1n)), nb, xaBeLeafIvUsesOps(xaAirTermArgs(xaAirBlkTerm(blk)), b, u1));
  }
}

/** Add the reads of instructions i..n-1 of block b. */
export function xaBeLeafIvUsesInsts(insts: unknown, i: unknown, n: unknown, b: unknown, um: unknown): unknown {
  if ((i >= n)) {
    return um;
  } else {
    return xaBeLeafIvUsesInsts(insts, al_wrap((i + 1n)), n, b, xaBeLeafIvUsesOps(xaAirInstArgs(xaAirVInstAt(insts, i)), b, um));
  }
}

/** Add every `(var x)` inside operand list os (block-ref arguments included) as a read in block b. */
export function xaBeLeafIvUsesOps(os: unknown, b: unknown, um: unknown): unknown {
  if ((os === null)) {
    return um;
  } else if ((!pairp(head(os)))) {
    return xaBeLeafIvUsesOps(tail(os), b, um);
  } else if ((al_eq(head(head(os)), sym("var")) && stringp(nth(1n, head(os))))) {
    const v = nth(1n, head(os));
    return xaBeLeafIvUsesOps(tail(os), b, mapPut(um, v, cons(b, (um.has(v) ? (um.get(v) ?? null) : null))));
  } else if (al_eq(head(head(os)), sym("blk-ref"))) {
    return xaBeLeafIvUsesOps(xaAppendFast(nth(2n, head(os)), tail(os)), b, um);
  } else if (al_eq(head(head(os)), sym("sw-arm"))) {
    return xaBeLeafIvUsesOps(xaAppendFast(tail(tail(head(os))), tail(os)), b, um);
  } else {
    return xaBeLeafIvUsesOps(tail(os), b, um);
  }
}

/** Successor refs / predecessor refs of block b. */
export function xaBeLeafIvSuccs(cfg: unknown, b: unknown): unknown {
  const m = (cfg.get("succ") ?? null);
  if (m.has(b)) {
    return (m.get(b) ?? null);
  } else {
    return null;
  }
}

export function xaBeLeafIvPreds(cfg: unknown, b: unknown): unknown {
  const m = (cfg.get("pred") ?? null);
  if (m.has(b)) {
    return (m.get(b) ?? null);
  } else {
    return null;
  }
}

/** Reverse postorder of the blocks reachable from entry (iterative DFS). */
export function xaBeLeafIvRpo(cfg: unknown): unknown {
  return xaBeLeafIvRpoLoop(cfg, [cons(0n, xaBeLeafIvSuccs(cfg, 0n))], mapPut(new Map(), 0n, true), null);
}

export function xaBeLeafIvRpoLoop(cfg: unknown, stk: unknown, seen: unknown, post: unknown): unknown {
  if ((stk === null)) {
    return post;
  } else {
    const top = head(stk);
    const b = head(top);
    const rs = tail(top);
    if ((rs === null)) {
      return xaBeLeafIvRpoLoop(cfg, tail(stk), seen, cons(b, post));
    } else if (seen.has(nth(1n, head(rs)))) {
      return xaBeLeafIvRpoLoop(cfg, cons(cons(b, tail(rs)), tail(stk)), seen, post);
    } else {
      const s = nth(1n, head(rs));
      return xaBeLeafIvRpoLoop(cfg, cons(cons(s, xaBeLeafIvSuccs(cfg, s)), cons(cons(b, tail(rs)), tail(stk))), mapPut(seen, s, true), post);
    }
  }
}

/** Map block -> RPO position. */
export function xaBeLeafIvRpoPos(rpo: unknown, i: unknown, m: unknown): unknown {
  if ((rpo === null)) {
    return m;
  } else {
    return xaBeLeafIvRpoPos(tail(rpo), al_wrap((i + 1n)), mapPut(m, head(rpo), i));
  }
}

/** Immediate dominators over the RPO (Cooper-Harvey-Kennedy), restricted to reachable predecessors. */
export function xaBeLeafIvIdom(cfg: unknown, rpo: unknown, pos: unknown): unknown {
  return xaBeLeafIvIdomFix(cfg, tail(rpo), pos, mapPut(new Map(), 0n, 0n), 0n);
}

export function xaBeLeafIvIdomFix(cfg: unknown, rest: unknown, pos: unknown, idom: unknown, guard: unknown): unknown {
  const r = xaBeLeafIvIdomPass(cfg, rest, pos, idom, null);
  if (((!al_truthy(tail(r))) || (guard > 1024n))) {
    return head(r);
  } else {
    return xaBeLeafIvIdomFix(cfg, rest, pos, head(r), al_wrap((guard + 1n)));
  }
}

export function xaBeLeafIvIdomPass(cfg: unknown, bs: unknown, pos: unknown, idom: unknown, chg: unknown): unknown {
  if ((bs === null)) {
    return cons(idom, chg);
  } else {
    const b = head(bs);
    const nd = xaBeLeafIvIdomPreds(xaBeLeafIvPreds(cfg, b), pos, idom, null);
    if (((nd === null) || (idom.has(b) && al_equal((idom.get(b) ?? null), nd)))) {
      return xaBeLeafIvIdomPass(cfg, tail(bs), pos, idom, chg);
    } else {
      return xaBeLeafIvIdomPass(cfg, tail(bs), pos, mapPut(idom, b, nd), true);
    }
  }
}

export function xaBeLeafIvIdomPreds(ps: unknown, pos: unknown, idom: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else if ((!idom.has(head(head(ps))))) {
    return xaBeLeafIvIdomPreds(tail(ps), pos, idom, acc);
  } else if ((acc === null)) {
    return xaBeLeafIvIdomPreds(tail(ps), pos, idom, head(head(ps)));
  } else {
    return xaBeLeafIvIdomPreds(tail(ps), pos, idom, xaBeLeafIvIsect(head(head(ps)), acc, pos, idom));
  }
}

export function xaBeLeafIvIsect(a: unknown, b: unknown, pos: unknown, idom: unknown): unknown {
  if ((a === b)) {
    return a;
  } else if (((pos.get(a) ?? null) > (pos.get(b) ?? null))) {
    return xaBeLeafIvIsect((idom.get(a) ?? null), b, pos, idom);
  } else {
    return xaBeLeafIvIsect(a, (idom.get(b) ?? null), pos, idom);
  }
}

/** True when block a dominates block b (both reachable). */
export function xaBeLeafIvDomP(idom: unknown, a: unknown, b: unknown): unknown {
  if ((a === b)) {
    return true;
  } else if (((!idom.has(b)) || (b === 0n))) {
    return null;
  } else {
    return xaBeLeafIvDomP(idom, a, (idom.get(b) ?? null));
  }
}

/**
 * Reducibility gate (Sol R3-5): every RPO-retreating edge must target a dominator of its source, which is
 * equivalent to every cyclic SCC having a single dominating header at every nesting level.
 */
export function xaBeLeafIvReducibleP(cfg: unknown, rpo: unknown, pos: unknown, idom: unknown): unknown {
  if ((rpo === null)) {
    return true;
  } else if (al_truthy(xaBeLeafIvRetreatOkP(xaBeLeafIvSuccs(cfg, head(rpo)), head(rpo), pos, idom))) {
    return xaBeLeafIvReducibleP(cfg, tail(rpo), pos, idom);
  } else {
    return null;
  }
}

export function xaBeLeafIvRetreatOkP(rs: unknown, b: unknown, pos: unknown, idom: unknown): unknown {
  if ((rs === null)) {
    return true;
  } else if ((((pos.get(nth(1n, head(rs))) ?? null) <= (pos.get(b) ?? null)) &&
    (!(al_truthy(xaBeLeafIvDomP(idom, nth(1n, head(rs)), b)))))) {
    return null;
  } else {
    return xaBeLeafIvRetreatOkP(tail(rs), b, pos, idom);
  }
}

/** Defining instruction of SSA name nm, or nil for a parameter. */
export function xaBeLeafIvDef(cfg: unknown, nm: unknown): unknown {
  const m = (cfg.get("ins") ?? null);
  if (m.has(nm)) {
    return tail((m.get(nm) ?? null));
  } else {
    return null;
  }
}

/** Defining block of nm (instruction def or block/function parameter; -1 only for unknown names). */
export function xaBeLeafIvDefBlk(cfg: unknown, nm: unknown): unknown {
  const m = (cfg.get("ins") ?? null);
  const pm = (cfg.get("pblk") ?? null);
  if (m.has(nm)) {
    return head((m.get(nm) ?? null));
  } else if ((al_truthy(pm) && pm.has(nm))) {
    return (pm.get(nm) ?? null);
  } else {
    return -1n;
  }
}

/** AIR type string of SSA name nm, or "". */
export function xaBeLeafIvTy(cfg: unknown, nm: unknown): unknown {
  const m = (cfg.get("ty") ?? null);
  if (m.has(nm)) {
    return (m.get(nm) ?? null);
  } else {
    return "";
  }
}

/** Operand-1 SSA name of instruction ins when it is `(var x)`, else nil. */
export function xaBeLeafIvA0var(ins: unknown): unknown {
  const a = xaAirInstArgs(ins);
  if ((pairp(a) && pairp(head(a)) && al_eq(head(head(a)), sym("var")))) {
    return nth(1n, head(a));
  } else {
    return null;
  }
}

/** vb-m key of an `i64` word: `(l.val.bits v)` shares the key of `v`; other names key themselves. */
export function xaBeLeafIvKey(cfg: unknown, nm: unknown): unknown {
  return xaBeLeafIvKeyF(cfg, nm, 64n);
}

export function xaBeLeafIvKeyF(cfg: unknown, nm: unknown, fuel: unknown): unknown {
  const ins = xaBeLeafIvDef(cfg, nm);
  if ((al_truthy(ins) &&
    (fuel > 0n) &&
    al_equal(al_str(xaAirInstOp(ins)), "l.val.bits") &&
    al_truthy(xaBeLeafIvA0var(ins)))) {
    return xaBeLeafIvVkeyF(cfg, xaBeLeafIvA0var(ins), al_wrap((fuel - 1n)));
  } else {
    return nm;
  }
}

/**
 * vb-m key of a `val`: `h.refine` is identity on the word; `l.fix.word` clears the low three bits and therefore
 * keeps its own key (evaluated by `xa-be-leaf-iv-mask8` in `inst-eval`, never conflated with an unmasked input).
 */
export function xaBeLeafIvVkey(cfg: unknown, v: unknown): unknown {
  return xaBeLeafIvVkeyF(cfg, v, 64n);
}

export function xaBeLeafIvVkeyF(cfg: unknown, v: unknown, fuel: unknown): unknown {
  const ins = xaBeLeafIvDef(cfg, v);
  const op = (al_truthy(ins) ? al_str(xaAirInstOp(ins)) : "");
  if (((ins === null) || (fuel <= 0n) || (xaBeLeafIvA0var(ins) === null))) {
    return v;
  } else if (al_equal(op, "h.refine")) {
    return xaBeLeafIvVkeyF(cfg, xaBeLeafIvA0var(ins), al_wrap((fuel - 1n)));
  } else {
    return v;
  }
}

/**
 * Exact 64-bit `w & ~7` transfer for `l.fix.word`: Euclidean `floor8` matches two's-complement bit clearing on both
 * signed and unsigned bounds and sets `Z = true`.
 */
export function xaBeLeafIvMask8(a: unknown): unknown {
  return xaBeLeafIvNorm(xaBeLeafIvFloor8(xaBeLeafIvLo(a)), xaBeLeafIvFloor8(xaBeLeafIvHi(a)), xaBeLeafIvFloor8(xaBeLeafIvUlo(a)), xaBeLeafIvFloor8(xaBeLeafIvUhi(a)), true);
}

/** Canonical key of any SSA name by its type (val names use the val congruence). */
export function xaBeLeafIvCkey(cfg: unknown, nm: unknown): unknown {
  if (al_equal(xaBeLeafIvTy(cfg, nm), "val")) {
    return xaBeLeafIvVkey(cfg, nm);
  } else {
    return xaBeLeafIvKey(cfg, nm);
  }
}

/** Stored base AV of key k (top when not yet computed). */
export function xaBeLeafIvBase(st: unknown, k: unknown): unknown {
  const vals = (st.get("vals") ?? null);
  if (vals.has(k)) {
    return (vals.get(k) ?? null);
  } else {
    return xaBeLeafIvTop();
  }
}

/** AV of operand o under refinement map env: immediates by their word, nil/val consts by their word. */
export function xaBeLeafIvOpvEnv(st: unknown, env: unknown, o: unknown): unknown {
  if ((pairp(o) && al_eq(head(o), sym("imm-i")) && numberp(nth(1n, o)))) {
    return xaBeLeafIvConst(nth(1n, o));
  } else if ((pairp(o) && al_eq(head(o), sym("var")))) {
    const k = xaBeLeafIvCkey((st.get("cfg") ?? null), nth(1n, o));
    const b = xaBeLeafIvBase(st, k);
    if ((al_truthy(env) && env.has(k))) {
      return xaBeLeafIvMeet(b, (env.get(k) ?? null));
    } else {
      return b;
    }
  } else {
    return xaBeLeafIvTop();
  }
}

/** Stored refinement map at the entry of block b. */
export function xaBeLeafIvEnv(st: unknown, b: unknown): unknown {
  const m = (st.get("env") ?? null);
  if (m.has(b)) {
    return (m.get(b) ?? null);
  } else {
    return new Map();
  }
}

/** AV of operand o used in block b (base value met with every refinement dominating b). */
export function xaBeLeafIvAt(st: unknown, b: unknown, o: unknown): unknown {
  return xaBeLeafIvOpvEnv(st, xaBeLeafIvEnv(st, b), o);
}

/** Operand type string (immediates are `i64`). */
export function xaBeLeafIvOty(cfg: unknown, o: unknown): unknown {
  if ((pairp(o) && al_eq(head(o), sym("imm-i")))) {
    return "i64";
  } else if ((pairp(o) && al_eq(head(o), sym("var")))) {
    return xaBeLeafIvTy(cfg, nth(1n, o));
  } else {
    return "";
  }
}

/** Meet one refinement into a refinement map. */
export function xaBeLeafIvEnvAdd(env: unknown, k: unknown, v: unknown): unknown {
  if (env.has(k)) {
    return mapPut(env, k, xaBeLeafIvMeet((env.get(k) ?? null), v));
  } else {
    return mapPut(env, k, v);
  }
}

/** Meet every entry of refinement map b into a (either may be 'bot). */
export function xaBeLeafIvEnvMerge(a: unknown, b: unknown): unknown {
  if ((al_eq(a, sym("bot")) || al_eq(b, sym("bot")))) {
    return sym("bot");
  } else {
    return xaBeLeafIvEnvMergeKs(a, b, mapKeys(b));
  }
}

export function xaBeLeafIvEnvMergeKs(a: unknown, b: unknown, ks: unknown): unknown {
  if ((ks === null)) {
    return a;
  } else {
    const a1 = xaBeLeafIvEnvAdd(a, head(ks), (b.get(head(ks)) ?? null));
    if (al_eq((a1.get(head(ks)) ?? null), sym("bot"))) {
      return sym("bot");
    } else {
      return xaBeLeafIvEnvMergeKs(a1, b, tail(ks));
    }
  }
}

/** Operand list of ins with a leading `(imm-type ...)` dropped. */
export function xaBeLeafIvVargs(ins: unknown): unknown {
  const a = xaAirInstArgs(ins);
  if ((pairp(a) && pairp(head(a)) && al_eq(head(head(a)), sym("imm-type")))) {
    return tail(a);
  } else {
    return a;
  }
}

/** Abstract result of one instruction under env: a list of `('av key AV)` / `('bc name const)` facts. */
export function xaBeLeafIvInstEval(st: unknown, env: unknown, ins: unknown): unknown {
  const cfg = (st.get("cfg") ?? null);
  const op = al_str(xaAirInstOp(ins));
  const ds = xaAirInstDsts(ins);
  const d0 = (pairp(ds) ? xaAirVDstName(head(ds)) : null);
  const dty = (pairp(ds) ? al_str(xaAirVDstType(head(ds))) : "");
  const as = xaBeLeafIvVargs(ins);
  const oa = (pairp(as) ? head(as) : null);
  const ob = ((pairp(as) && pairp(tail(as))) ? nth(1n, as) : null);
  if ((d0 === null)) {
    return null;
  } else if ((al_equal(op, "l.val.bits") || al_equal(op, "h.refine"))) {
    return null;
  } else if (al_equal(op, "l.fix.word")) {
    const a = xaBeLeafIvOpvEnv(st, env, oa);
    const m = xaBeLeafIvMask8(a);
    const t0 = xaBeX64AttrFlagP(xaAirInstAttrs(ins), "tag0");
    return [[sym("av"), d0, ((al_truthy(t0) && (!al_truthy(xaBeLeafIvZ(a)))) ? xaBeLeafIvJoin(a, m) : m)]];
  } else if ((al_equal(op, "l.add.ovf") || al_equal(op, "l.sub.ovf") || al_equal(op, "l.mul.ovf"))) {
    const a = xaBeLeafIvOpvEnv(st, env, oa);
    const b = xaBeLeafIvOpvEnv(st, env, ob);
    if ((pairp(tail(ds)) &&
      al_equal(xaBeLeafIvOty(cfg, oa), "i64") &&
      al_equal(xaBeLeafIvOty(cfg, ob), "i64"))) {
      return [
        [sym("av"), d0, xaBeLeafIvOvfVal(op, a, b)],
        [
          sym("bc"),
          xaAirVDstName(nth(1n, ds)),
          (al_truthy(xaBeLeafIvOvfFitsP(op, a, b)) ? sym("false") : null)
        ]
      ];
    } else {
      return [[sym("av"), d0, xaBeLeafIvTop()]];
    }
  } else if (al_equal(dty, "b1")) {
    if ((al_truthy(xaBeLeafIvCmpOpP(op)) &&
      al_equal(xaBeLeafIvOty(cfg, oa), "i64") &&
      al_equal(xaBeLeafIvOty(cfg, ob), "i64"))) {
      return [[sym("bc"), d0, xaBeLeafIvCmpEval(op, xaBeLeafIvOpvEnv(st, env, oa), xaBeLeafIvOpvEnv(st, env, ob))]];
    } else {
      return [[sym("bc"), d0, null]];
    }
  } else if (al_equal(op, "h.const")) {
    return [[sym("av"), d0, xaBeLeafIvHconst(oa, dty)]];
  } else if ((al_equal(op, "l.select") && (!(al_equal(dty, "i64") || al_equal(dty, "val"))))) {
    return [[sym("av"), d0, xaBeLeafIvTop()]];
  } else if (al_equal(op, "l.select")) {
    const c = xaBeLeafIvB1Of(st, oa);
    const x = xaBeLeafIvOpvEnv(st, env, ob);
    const y = xaBeLeafIvOpvEnv(st, env, nth(2n, as));
    return [[sym("av"), d0, (al_eq(c, sym("true")) ? x : (al_eq(c, sym("false")) ? y : xaBeLeafIvJoin(x, y)))]];
  } else if ((al_equal(op, "l.zext") && al_equal(dty, "i64") && al_equal(xaBeLeafIvOty(cfg, oa), "b1"))) {
    const c = xaBeLeafIvB1Of(st, oa);
    return [
      [
        sym("av"),
        d0,
        (al_eq(c, sym("true")) ? xaBeLeafIvConst(1n) : (al_eq(c, sym("false")) ? xaBeLeafIvConst(0n) : xaBeLeafIvNorm(0n, 1n, 0n, 1n, null)))
      ]
    ];
  } else if (al_equal(dty, "i64")) {
    const va = xaBeLeafIvOpvEnv(st, env, oa);
    const vb = ((ob === null) ? null : xaBeLeafIvOpvEnv(st, env, ob));
    const r0 = xaBeLeafIvXfer(op, va, vb, oa, ob, xaBeLeafIvOty(cfg, oa));
    const gm = (al_equal(op, "l.sub") ? xaBeLeafIvGmRem(cfg, oa, ob, va) : null);
    return [[sym("av"), d0, (al_truthy(gm) ? xaBeLeafIvMeet(r0, gm) : r0)]];
  } else {
    return [[sym("av"), d0, xaBeLeafIvTop()]];
  }
}

/**
 * Verify exact Granlund-Montgomery constant-divisor unsigned remainder `x - q * d` (from `-O2` strength reduction of
 * `l.urem` by constant d >= 2): checks exact arbitrary-precision bounds proving `q == floor(x / d)` for every 64-bit
 * unsigned word x, returning `U = [0, min(uhi(x), d - 1)]`, or nil when the shape or inequality does not hold.
 */
export function xaBeLeafIvGmRem(cfg: unknown, oa: unknown, ob: unknown, va: unknown): unknown {
  const xk = ((pairp(oa) && al_eq(head(oa), sym("var"))) ? xaBeLeafIvCkey(cfg, nth(1n, oa)) : null);
  const qdi = (
    (al_truthy(xk) && pairp(ob) && al_eq(head(ob), sym("var")))
      ? xaBeLeafIvDef(cfg, nth(1n, ob))
      : null
  );
  const qdas = ((al_truthy(qdi) && al_equal(al_str(xaAirInstOp(qdi)), "l.mul")) ? xaAirInstArgs(qdi) : null);
  const dw = (
    (pairp(qdas) && pairp(tail(qdas)))
      ? (al_truthy(xaBeLeafIvImmw(nth(1n, qdas))) ? cons(head(qdas), tail(xaBeLeafIvImmw(nth(1n, qdas)))) : (al_truthy(xaBeLeafIvImmw(head(qdas))) ? cons(nth(1n, qdas), tail(xaBeLeafIvImmw(head(qdas)))) : null))
      : null
  );
  const q = (
    (al_truthy(dw) && (tail(dw) >= 2n) && pairp(head(dw)) && al_eq(head(head(dw)), sym("var")))
      ? nth(1n, head(dw))
      : null
  );
  const d = (al_truthy(q) ? tail(dw) : null);
  if ((al_truthy(q) && al_truthy(xaBeLeafIvGmQOkP(cfg, q, xk, d)))) {
    return xaBeLeafIvNorm(xaBeLeafIvSmin(), xaBeLeafIvSmax(), 0n, xaBeLeafIvMin(xaBeLeafIvUhi(va), (d - 1n)), null);
  } else {
    return null;
  }
}

/**
 * True when SSA name q computes exact `floor(x / d)` for every u64 word x by either the simple `(umulh x m) >> sh`
 * or add-shift `(t1 + ((x - t1) >> 1)) >> sh` Granlund-Montgomery sequence.
 */
export function xaBeLeafIvGmQOkP(cfg: unknown, q: unknown, xk: unknown, d: unknown): unknown {
  const qi = xaBeLeafIvDef(cfg, q);
  const qop = (al_truthy(qi) ? al_str(xaAirInstOp(qi)) : "");
  const qas = (al_truthy(qi) ? xaAirInstArgs(qi) : null);
  const sh = (
    (al_equal(qop, "l.shr") &&
      pairp(qas) &&
      pairp(tail(qas)) &&
      pairp(head(qas)) &&
      al_eq(head(head(qas)), sym("var")))
      ? xaBeLeafIvShcnt(nth(1n, qas))
      : null
  );
  const src = ((!(sh === null)) ? nth(1n, head(qas)) : q);
  const shn = ((!(sh === null)) ? sh : 0n);
  const m1 = xaBeLeafIvGmUmulh(cfg, src, xk);
  const m2 = (al_truthy(m1) ? null : xaBeLeafIvGmAddsh(cfg, src, xk));
  if ((!(m1 === null))) {
    return xaBeLeafIvGmIneq(m1, xaBeLeafIvPow2(al_wrap((64n + shn))), d);
  } else if ((!(m2 === null))) {
    return xaBeLeafIvGmIneq((xaBeLeafIvP64() + m2), xaBeLeafIvPow2(al_wrap((65n + shn))), d);
  } else {
    return null;
  }
}

/** Exact GM inequality for effective multiplier M and power P: `M * d >= P` and `kmax * (M * d - P) + (d - 1) * M < P`. */
export function xaBeLeafIvGmIneq(m: unknown, p: unknown, d: unknown): unknown {
  const md = (m * d);
  return (
    al_bool((md >= p)) &&
    al_bool((((xaBeLeafIvFdiv(xaBeLeafIvUmax(), d) * (md - p)) + ((d - 1n) * m)) < p))
  );
}

/** Match `src = (l.umulh x (imm-i m))` (either operand order) for key xk, returning unsigned m or nil. */
export function xaBeLeafIvGmUmulh(cfg: unknown, src: unknown, xk: unknown): unknown {
  const i = xaBeLeafIvDef(cfg, src);
  const as = ((al_truthy(i) && al_equal(al_str(xaAirInstOp(i)), "l.umulh")) ? xaAirInstArgs(i) : null);
  if ((!(pairp(as) && pairp(tail(as))))) {
    return null;
  } else if ((pairp(head(as)) &&
    al_eq(head(head(as)), sym("var")) &&
    al_equal(xaBeLeafIvCkey(cfg, nth(1n, head(as))), xk) &&
    al_truthy(xaBeLeafIvImmw(nth(1n, as))))) {
    return tail(xaBeLeafIvImmw(nth(1n, as)));
  } else if ((pairp(nth(1n, as)) &&
    al_eq(head(nth(1n, as)), sym("var")) &&
    al_equal(xaBeLeafIvCkey(cfg, nth(1n, nth(1n, as))), xk) &&
    al_truthy(xaBeLeafIvImmw(head(as))))) {
    return tail(xaBeLeafIvImmw(head(as)));
  } else {
    return null;
  }
}

/** Match `src = (l.add t1 (l.shr (l.sub x t1) (i 1)))` (either add order) where `t1 = (l.umulh x m)`, returning m or nil. */
export function xaBeLeafIvGmAddsh(cfg: unknown, src: unknown, xk: unknown): unknown {
  const i = xaBeLeafIvDef(cfg, src);
  const as = ((al_truthy(i) && al_equal(al_str(xaAirInstOp(i)), "l.add")) ? xaAirInstArgs(i) : null);
  if ((pairp(as) &&
    pairp(tail(as)) &&
    pairp(head(as)) &&
    al_eq(head(head(as)), sym("var")) &&
    pairp(nth(1n, as)) &&
    al_eq(head(nth(1n, as)), sym("var")))) {
    const a = xaBeLeafIvGmAddsh1(cfg, nth(1n, head(as)), nth(1n, nth(1n, as)), xk);
    if (al_truthy(a)) {
      return a;
    } else {
      return xaBeLeafIvGmAddsh1(cfg, nth(1n, nth(1n, as)), nth(1n, head(as)), xk);
    }
  } else {
    return null;
  }
}

export function xaBeLeafIvGmAddsh1(cfg: unknown, t1: unknown, t3: unknown, xk: unknown): unknown {
  const m = xaBeLeafIvGmUmulh(cfg, t1, xk);
  const i3 = (al_truthy(m) ? xaBeLeafIvDef(cfg, t3) : null);
  const a3 = ((al_truthy(i3) && al_equal(al_str(xaAirInstOp(i3)), "l.shr")) ? xaAirInstArgs(i3) : null);
  const t2 = (
    (pairp(a3) &&
      pairp(tail(a3)) &&
      pairp(head(a3)) &&
      al_eq(head(head(a3)), sym("var")) &&
      al_equal(xaBeLeafIvShcnt(nth(1n, a3)), 1n))
      ? nth(1n, head(a3))
      : null
  );
  const i2 = (al_truthy(t2) ? xaBeLeafIvDef(cfg, t2) : null);
  const a2 = ((al_truthy(i2) && al_equal(al_str(xaAirInstOp(i2)), "l.sub")) ? xaAirInstArgs(i2) : null);
  if ((pairp(a2) &&
    pairp(tail(a2)) &&
    pairp(head(a2)) &&
    al_eq(head(head(a2)), sym("var")) &&
    al_equal(xaBeLeafIvCkey(cfg, nth(1n, head(a2))), xk) &&
    pairp(nth(1n, a2)) &&
    al_eq(head(nth(1n, a2)), sym("var")) &&
    al_equal(nth(1n, nth(1n, a2)), t1))) {
    return m;
  } else {
    return null;
  }
}

/**
 * Word AV of an `h.const`: an in-range `val` fixnum is the word `8n` (Z), out-of-range `imm-i` is top (a BigInt),
 * `imm-nil` is the word 7, `imm-t` is the symbolic `sym-t` (top, Z false); an `i64` immediate is its word.
 */
export function xaBeLeafIvHconst(o: unknown, dty: unknown): unknown {
  if ((pairp(o) && al_eq(head(o), sym("imm-i")) && al_equal(dty, "val"))) {
    if (al_truthy(xaBeLeafIvFixP(nth(1n, o)))) {
      return xaBeLeafIvConst((8n * nth(1n, o)));
    } else {
      return xaBeLeafIvTop();
    }
  } else if ((pairp(o) && al_eq(head(o), sym("imm-i")) && numberp(nth(1n, o)))) {
    return xaBeLeafIvConst(nth(1n, o));
  } else if ((pairp(o) && al_eq(head(o), sym("imm-nil")))) {
    return xaBeLeafIvConst(7n);
  } else {
    return xaBeLeafIvTop();
  }
}

/** Proven b1 constant of operand o ('true / 'false / nil). */
export function xaBeLeafIvB1Of(st: unknown, o: unknown): unknown {
  if ((pairp(o) && al_eq(head(o), sym("var")))) {
    const m = (st.get("bc") ?? null);
    if (m.has(nth(1n, o))) {
      return (m.get(nth(1n, o)) ?? null);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Branch facts of block p: `(decision rf-true rf-false)`; decision 'true / 'false / nil, each rf a refinement map
 * or 'bot. Rule (f) zero-trip continuation edges are 'bot and their continuation facts are met into their slot.
 */
export function xaBeLeafIvBrInfo(st: unknown, p: unknown): unknown {
  const cfg = (st.get("cfg") ?? null);
  const tm = xaAirBlkTerm(xaAirVBlkAt((cfg.get("blks") ?? null), p));
  const ta = xaAirTermArgs(tm);
  const cv = (
    (al_equal(al_str(xaAirTermOp(tm)), "br") &&
      pairp(ta) &&
      pairp(head(ta)) &&
      al_eq(head(head(ta)), sym("var")))
      ? nth(1n, head(ta))
      : null
  );
  const ins = (al_truthy(cv) ? xaBeLeafIvDef(cfg, cv) : null);
  const op = (al_truthy(ins) ? al_str(xaAirInstOp(ins)) : "");
  const as = (al_truthy(ins) ? xaBeLeafIvVargs(ins) : null);
  const cmpP = (
    al_truthy(ins)
      ? (
        al_truthy(xaBeLeafIvCmpOpP(op))
          ? (
            pairp(as) &&
            (
              pairp(tail(as)) &&
              (
                al_equal(xaBeLeafIvOty(cfg, head(as)), "i64") &&
                al_equal(xaBeLeafIvOty(cfg, nth(1n, as)), "i64")
              )
            )
          )
          : null
      )
      : null
  );
  const env = xaBeLeafIvEnv(st, p);
  const xv = (al_truthy(cmpP) ? xaBeLeafIvOpvEnv(st, env, head(as)) : null);
  const yv = (al_truthy(cmpP) ? xaBeLeafIvOpvEnv(st, env, nth(1n, as)) : null);
  const rt = (al_truthy(cmpP) ? xaBeLeafIvRfMap(cfg, as, xaBeLeafIvRefine(op, xv, yv, true)) : new Map());
  const rf = (al_truthy(cmpP) ? xaBeLeafIvRfMap(cfg, as, xaBeLeafIvRefine(op, xv, yv, null)) : new Map());
  const b1 = ((cv === null) ? null : xaBeLeafIvB1Of(st, head(ta)));
  const d0 = ((cv === null) ? null : (al_eq(rt, sym("bot")) ? sym("false") : (al_eq(rf, sym("bot")) ? sym("true") : b1)));
  const ef = (st.get("ef") ?? null);
  const e1 = (ef.has((al_str(p) + ":1")) ? (ef.get((al_str(p) + ":1")) ?? null) : null);
  const e2 = (ef.has((al_str(p) + ":2")) ? (ef.get((al_str(p) + ":2")) ?? null) : null);
  const rt1 = (al_eq(d0, sym("false")) ? sym("bot") : ((e1 === null) ? rt : xaBeLeafIvEnvMerge(rt, e1)));
  const rf1 = (al_eq(d0, sym("true")) ? sym("bot") : ((e2 === null) ? rf : xaBeLeafIvEnvMerge(rf, e2)));
  return [
    (al_eq(rt1, sym("bot")) ? (al_eq(rf1, sym("bot")) ? d0 : sym("false")) : (al_eq(rf1, sym("bot")) ? sym("true") : d0)),
    rt1,
    rf1
  ];
}

/** Refinement map `key -> AV` for the variable operands of a refined compare pair (or 'bot when same-key meet is empty). */
export function xaBeLeafIvRfMap(cfg: unknown, as: unknown, pr: unknown): unknown {
  if (al_eq(pr, sym("bot"))) {
    return sym("bot");
  } else if ((pr === null)) {
    return new Map();
  } else {
    const m1 = (
      al_eq(head(head(as)), sym("var"))
        ? mapPut(new Map(), xaBeLeafIvCkey(cfg, nth(1n, head(as))), head(pr))
        : new Map()
    );
    const o2 = nth(1n, as);
    if (al_eq(head(o2), sym("var"))) {
      const k2 = xaBeLeafIvCkey(cfg, nth(1n, o2));
      const m2 = xaBeLeafIvEnvAdd(m1, k2, tail(pr));
      if (al_eq((m2.get(k2) ?? null), sym("bot"))) {
        return sym("bot");
      } else {
        return m2;
      }
    } else {
      return m1;
    }
  }
}

/** Refinement map of edge (p, slot), or 'bot when p is unreached or the edge is proven never taken. */
export function xaBeLeafIvEdgeRf(st: unknown, p: unknown, slot: unknown): unknown {
  if ((!((st.get("reach") ?? null).has(p)))) {
    return sym("bot");
  } else if (((slot === 1n) || (slot === 2n))) {
    const bi = xaBeLeafIvBrInfo(st, p);
    if ((slot === 1n)) {
      return nth(1n, bi);
    } else {
      return nth(2n, bi);
    }
  } else {
    return new Map();
  }
}

/** Refinement map in force on edge (p, slot) at the end of p (p's entry env met with the edge's own refinement). */
export function xaBeLeafIvEdgeEnv(st: unknown, p: unknown, slot: unknown): unknown {
  return xaBeLeafIvEnvMerge(xaBeLeafIvEnv(st, p), xaBeLeafIvEdgeRf(st, p, slot));
}

/** Classify predecessor refs of header h into `(backs . ents)` (a backedge source is dominated by h). */
export function xaBeLeafIvSplitPreds(ps: unknown, h: unknown, idom: unknown, reach: unknown, backs: unknown, ents: unknown): unknown {
  if ((ps === null)) {
    return cons(reverse(backs), reverse(ents));
  } else if ((!idom.has(head(head(ps))))) {
    return xaBeLeafIvSplitPreds(tail(ps), h, idom, reach, backs, ents);
  } else if (al_truthy(xaBeLeafIvDomP(idom, h, head(head(ps))))) {
    return xaBeLeafIvSplitPreds(tail(ps), h, idom, reach, cons(head(ps), backs), ents);
  } else {
    return xaBeLeafIvSplitPreds(tail(ps), h, idom, reach, backs, cons(head(ps), ents));
  }
}

/** True when every backedge ref passes `(var pn)` itself at parameter position j (a pass-through parameter). */
export function xaBeLeafIvPassP(backs: unknown, j: unknown, pn: unknown): unknown {
  if ((backs === null)) {
    return true;
  } else if (al_truthy((() => {
    const a = nth(j, nth(2n, head(backs)));
    return (pairp(a) && (al_eq(head(a), sym("var")) && al_equal(nth(1n, a), pn)));
  })())) {
    return xaBeLeafIvPassP(tail(backs), j, pn);
  } else {
    return null;
  }
}

/**
 * Signed step of a backedge argument for loop header key xk: returns `(step . shl3-p)` or nil. Admits
 * `(l.fix.word (l.add|l.sub X' (imm-i s)))` (for `val`, strictly requiring `s mod 8 == 0` so the tag mask is
 * redundant once entry `Z` holds), `(l.add|l.sub X' (imm-i s))` (for `i64`), and the `-O2` `uiv2` unboxed-IV step
 * `(l.sar (l.add|l.sub (l.shl X' 3) (imm-i 8*s)) 3)` (for `i64`, `shl3-p = t` so `closed-f` also verifies `8*X`
 * never wraps). Any `l.add.ovf` join stays unmatched per Section 3.3 (f).
 */
export function xaBeLeafIvStepOf(cfg: unknown, a: unknown, xk: unknown, valP: unknown): unknown {
  const y = ((pairp(a) && al_eq(head(a), sym("var"))) ? nth(1n, a) : null);
  const yi = (al_truthy(y) ? xaBeLeafIvDef(cfg, y) : null);
  const yop = (al_truthy(yi) ? al_str(xaAirInstOp(yi)) : "");
  const z = ((yi === null) ? null : ((!al_truthy(valP)) ? y : (al_equal(yop, "l.fix.word") ? xaBeLeafIvA0var(yi) : null)));
  const s0 = xaBeLeafIvStepAddsub(cfg, z, xk, null);
  if (((!(s0 === null)) && ((!al_truthy(valP)) || (al_mod(s0, 8n) === 0n)))) {
    return cons(s0, null);
  } else if (((!al_truthy(valP)) &&
    al_truthy(yi) &&
    al_equal(yop, "l.sar") &&
    al_equal(xaBeLeafIvTy(cfg, y), "i64") &&
    pairp(xaAirInstArgs(yi)) &&
    pairp(tail(xaAirInstArgs(yi))) &&
    al_equal(xaBeLeafIvShcnt(nth(1n, xaAirInstArgs(yi))), 3n))) {
    const s1 = xaBeLeafIvStepAddsub(cfg, xaBeLeafIvA0var(yi), xk, true);
    if ((al_truthy(s1) && (al_mod(s1, 8n) === 0n))) {
      return cons(xaBeLeafIvFdiv(s1, 8n), true);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Extract signed immediate step from `z = (l.add|l.sub base (imm-i s))` where base is congruent to xk (or `(l.shl X' 3)`
 * when `shl3-p` is true).
 */
export function xaBeLeafIvStepAddsub(cfg: unknown, z: unknown, xk: unknown, shl3P: unknown): unknown {
  const zi = (al_truthy(z) ? xaBeLeafIvDef(cfg, z) : null);
  const zop = (al_truthy(zi) ? al_str(xaAirInstOp(zi)) : "");
  const as = (al_truthy(zi) ? xaAirInstArgs(zi) : null);
  if ((!(al_truthy(zi) && al_equal(xaBeLeafIvTy(cfg, z), "i64") && pairp(as) && pairp(tail(as))))) {
    return null;
  } else if ((al_equal(zop, "l.add") &&
    al_truthy(xaBeLeafIvStepBaseP(cfg, head(as), xk, shl3P)) &&
    al_truthy(xaBeLeafIvImmw(nth(1n, as))))) {
    return head(xaBeLeafIvImmw(nth(1n, as)));
  } else if ((al_equal(zop, "l.add") &&
    al_truthy(xaBeLeafIvStepBaseP(cfg, nth(1n, as), xk, shl3P)) &&
    al_truthy(xaBeLeafIvImmw(head(as))))) {
    return head(xaBeLeafIvImmw(head(as)));
  } else if ((al_equal(zop, "l.sub") &&
    al_truthy(xaBeLeafIvStepBaseP(cfg, head(as), xk, shl3P)) &&
    al_truthy(xaBeLeafIvImmw(nth(1n, as))))) {
    return (0n - head(xaBeLeafIvImmw(nth(1n, as))));
  } else {
    return null;
  }
}

export function xaBeLeafIvStepBaseP(cfg: unknown, o: unknown, xk: unknown, shl3P: unknown): unknown {
  if ((!(pairp(o) && al_eq(head(o), sym("var"))))) {
    return null;
  } else if ((!al_truthy(shl3P))) {
    return al_equal(xaBeLeafIvCkey(cfg, nth(1n, o)), xk);
  } else {
    const si = xaBeLeafIvDef(cfg, nth(1n, o));
    const sas = ((al_truthy(si) && al_equal(al_str(xaAirInstOp(si)), "l.shl")) ? xaAirInstArgs(si) : null);
    return (
      pairp(sas) &&
      (
        pairp(tail(sas)) &&
        (
          pairp(head(sas)) &&
          (
            al_eq(head(head(sas)), sym("var")) &&
            (
              al_equal(xaBeLeafIvCkey(cfg, nth(1n, head(sas))), xk) &&
              al_equal(xaBeLeafIvShcnt(nth(1n, sas)), 3n)
            )
          )
        )
      )
    );
  }
}

/** Steps of every backedge at parameter j as `(steps . any-shl3-p)`, or nil when any backedge fails the step shape. */
export function xaBeLeafIvSteps(cfg: unknown, backs: unknown, j: unknown, xk: unknown, valP: unknown, acc: unknown, shl3: unknown): unknown {
  if ((backs === null)) {
    return cons(reverse(acc), shl3);
  } else {
    const sr = xaBeLeafIvStepOf(cfg, nth(j, nth(2n, head(backs))), xk, valP);
    if (((sr === null) || (head(sr) === 0n))) {
      return null;
    } else {
      return xaBeLeafIvSteps(cfg, tail(backs), j, xk, valP, cons(head(sr), acc), (al_truthy(shl3) ? shl3 : tail(sr)));
    }
  }
}

/** Lockstep step `c >= 0` of an `i64` header parameter q every backedge passes as `(l.add q (imm-i c))` (either order), or nil. */
export function xaBeLeafIvQstep(cfg: unknown, backs: unknown, j: unknown, qn: unknown, c: unknown): unknown {
  if ((backs === null)) {
    return c;
  } else {
    const a = nth(j, nth(2n, head(backs)));
    const yi = ((pairp(a) && al_eq(head(a), sym("var"))) ? xaBeLeafIvDef(cfg, nth(1n, a)) : null);
    const as = (al_truthy(yi) ? xaAirInstArgs(yi) : null);
    const w = ((!(al_truthy(yi) &&
      al_equal(al_str(xaAirInstOp(yi)), "l.add") &&
      al_equal(xaBeLeafIvTy(cfg, nth(1n, a)), "i64") &&
      pairp(as) &&
      pairp(tail(as)))) ? null : ((pairp(head(as)) && al_eq(head(head(as)), sym("var")) && al_equal(nth(1n, head(as)), qn)) ? xaBeLeafIvImmw(nth(1n, as)) : ((pairp(nth(1n, as)) &&
      al_eq(head(nth(1n, as)), sym("var")) &&
      al_equal(nth(1n, nth(1n, as)), qn)) ? xaBeLeafIvImmw(head(as)) : null)));
    if ((al_truthy(w) && (head(w) >= 0n) && ((c === null) || (c === head(w))))) {
      return xaBeLeafIvQstep(cfg, tail(backs), j, qn, head(w));
    } else {
      return null;
    }
  }
}

/** Index of the header parameter whose congruence key is xk, or nil. */
export function xaBeLeafIvPhiIdx(cfg: unknown, ps: unknown, xk: unknown, i: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if (al_equal(xaBeLeafIvCkey(cfg, xaAirVParamName(head(ps))), xk)) {
    return i;
  } else {
    return xaBeLeafIvPhiIdx(cfg, tail(ps), xk, al_wrap((i + 1n)));
  }
}

/** True when every element of xs satisfies the sign of `pos-p`. */
export function xaBeLeafIvAllSignP(xs: unknown, posP: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (al_truthy((al_truthy(posP) ? al_bool((head(xs) > 0n)) : al_bool((head(xs) < 0n))))) {
    return xaBeLeafIvAllSignP(tail(xs), posP);
  } else {
    return null;
  }
}

/** True when every element of xs equals x. */
export function xaBeLeafIvAllEqP(xs: unknown, x: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((head(xs) === x)) {
    return xaBeLeafIvAllEqP(tail(xs), x);
  } else {
    return null;
  }
}

/**
 * Loop invariance of bound operand o at header h: an immediate, a key defined outside the loop (not dominated by h),
 * or a pass-through parameter of h.
 */
export function xaBeLeafIvInvariantP(cfg: unknown, idom: unknown, h: unknown, o: unknown, passNames: unknown): unknown {
  if ((pairp(o) && al_eq(head(o), sym("imm-i")))) {
    return true;
  } else if ((pairp(o) && al_eq(head(o), sym("var")))) {
    const k = xaBeLeafIvCkey(cfg, nth(1n, o));
    const d = xaBeLeafIvDefBlk(cfg, k);
    if (al_truthy(xaBeX64LeafInP(k, passNames))) {
      return true;
    } else if ((d >= 0n)) {
      return al_bool((!(al_truthy(xaBeLeafIvDomP(idom, h, d)))));
    } else {
      return ((h > 0n) ? xaBeLeafIvEntryParamP(cfg, k) : null);
    }
  } else {
    return null;
  }
}

/** True when name k is a function (entry-block) parameter. */
export function xaBeLeafIvEntryParamP(cfg: unknown, k: unknown): unknown {
  return xaBeX64LeafInP(
    k,
    xaBeX64LeafNames(xaAirBlkParams(xaAirVBlkAt((cfg.get("blks") ?? null), 0n)), null)
  );
}

/** Names of the pass-through parameters of header params ps. */
export function xaBeLeafIvPassNames(ps: unknown, backs: unknown, j: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else if (al_truthy(xaBeLeafIvPassP(backs, j, xaAirVParamName(head(ps))))) {
    return xaBeLeafIvPassNames(tail(ps), backs, al_wrap((j + 1n)), cons(xaAirVParamName(head(ps)), acc));
  } else {
    return xaBeLeafIvPassNames(tail(ps), backs, al_wrap((j + 1n)), acc);
  }
}

/** Collect rule (g) parameters `(j qname c)` of header params ps (all `i64`, not the loop word itself). */
export function xaBeLeafIvGparams(cfg: unknown, ps: unknown, backs: unknown, j: unknown, phiJ: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else if (((!(j === phiJ)) && al_equal(al_str(xaAirVParamType(head(ps))), "i64"))) {
    const c = xaBeLeafIvQstep(cfg, backs, j, xaAirVParamName(head(ps)), null);
    return xaBeLeafIvGparams(cfg, tail(ps), backs, al_wrap((j + 1n)), phiJ, ((c === null) ? acc : cons([j, xaAirVParamName(head(ps)), c], acc)));
  } else {
    return xaBeLeafIvGparams(cfg, tail(ps), backs, al_wrap((j + 1n)), phiJ, acc);
  }
}

/** Swap an ordered compare opcode when flipping operand order (`B op X` -> `X op' B`). */
export function xaBeLeafIvFlipCmp(op: unknown): unknown {
  if (al_equal(op, "l.lt")) {
    return "l.gt";
  } else if (al_equal(op, "l.le")) {
    return "l.ge";
  } else if (al_equal(op, "l.gt")) {
    return "l.lt";
  } else if (al_equal(op, "l.ge")) {
    return "l.le";
  } else {
    return "";
  }
}

/**
 * Match operand o as a non-pass-through header parameter `(j xk csh coff)`: direct phi `(j k nil 0)`, `-O2`
 * unboxed-IV scaled form `(l.shl phi (imm-i 3))` `(ju ku t 0)`, or constant-offset `(l.add|l.sub X (imm-i c))`
 * `(ja ka nil c)` / `(ja ka nil -c)` (chunked buffer loops `(<= (+ i k) n)`).
 */
export function xaBeLeafIvHdrPhi(cfg: unknown, ps: unknown, pass: unknown, o: unknown): unknown {
  if ((pairp(o) && al_eq(head(o), sym("var")))) {
    const v = nth(1n, o);
    const k = xaBeLeafIvCkey(cfg, v);
    const j = xaBeLeafIvPhiIdx(cfg, ps, k, 0n);
    if ((al_truthy(j) && (!(al_truthy(xaBeX64LeafInP(xaAirVParamName(nth(j, ps)), pass)))))) {
      return [j, k, null, 0n];
    } else {
      const si = xaBeLeafIvDef(cfg, v);
      const sop = (al_truthy(si) ? al_str(xaAirInstOp(si)) : "");
      const sas = ((al_truthy(si) && al_equal(xaBeLeafIvTy(cfg, v), "i64")) ? xaAirInstArgs(si) : null);
      if ((al_equal(sop, "l.shl") &&
        pairp(sas) &&
        pairp(tail(sas)) &&
        pairp(head(sas)) &&
        al_eq(head(head(sas)), sym("var")) &&
        al_equal(xaBeLeafIvShcnt(nth(1n, sas)), 3n))) {
        const ku = xaBeLeafIvCkey(cfg, nth(1n, head(sas)));
        const ju = xaBeLeafIvPhiIdx(cfg, ps, ku, 0n);
        if ((al_truthy(ju) &&
          al_equal(al_str(xaAirVParamType(nth(ju, ps))), "i64") &&
          (!(al_truthy(xaBeX64LeafInP(xaAirVParamName(nth(ju, ps)), pass)))))) {
          return [ju, ku, true, 0n];
        } else {
          return null;
        }
      } else if (((al_equal(sop, "l.add") || al_equal(sop, "l.sub")) && pairp(sas) && pairp(tail(sas)))) {
        return xaBeLeafIvHdrOff(cfg, ps, pass, sop, head(sas), nth(1n, sas));
      } else {
        return null;
      }
    }
  } else {
    return null;
  }
}

/** Match constant-offset `(l.add|l.sub X (imm-i c))` (either order for `l.add`) against header phi list ps. */
export function xaBeLeafIvHdrOff(cfg: unknown, ps: unknown, pass: unknown, op: unknown, a: unknown, b: unknown): unknown {
  const wb = xaBeLeafIvImmw(b);
  const wa = (((wb === null) && al_equal(op, "l.add")) ? xaBeLeafIvImmw(a) : null);
  const vo = (al_truthy(wb) ? a : (al_truthy(wa) ? b : null));
  const c = (al_truthy(wb) ? (al_equal(op, "l.sub") ? (0n - head(wb)) : head(wb)) : (al_truthy(wa) ? head(wa) : null));
  const k = (
    (al_truthy(c) && pairp(vo) && al_eq(head(vo), sym("var")))
      ? xaBeLeafIvCkey(cfg, nth(1n, vo))
      : null
  );
  const j = (al_truthy(k) ? xaBeLeafIvPhiIdx(cfg, ps, k, 0n) : null);
  if ((al_truthy(j) && (!(al_truthy(xaBeX64LeafInP(xaAirVParamName(nth(j, ps)), pass)))))) {
    return [j, k, null, c];
  } else {
    return null;
  }
}

/**
 * Rule (f)/(g) shape match of header h: a map of the loop description, or a map with only "backs"/"pass" when the
 * counted-loop rule is unmatched (its parameters then widen). Accepts `(op X B)`, `(op (l.shl X 3) B)`,
 * `(op (l.add|l.sub X c) B)`, and symmetric forms.
 */
export function xaBeLeafIvMatchLoop(cfg: unknown, idom: unknown, h: unknown, backs: unknown, ents: unknown): unknown {
  const blk = xaAirVBlkAt((cfg.get("blks") ?? null), h);
  const ps = xaAirBlkParams(blk);
  const pass = xaBeLeafIvPassNames(ps, backs, 0n, null);
  const base = mapPut(mapPut(mapPut(new Map(), "backs", backs), "ents", ents), "pass", pass);
  const tm = xaAirBlkTerm(blk);
  const ta = xaAirTermArgs(tm);
  const cv = (
    (al_equal(al_str(xaAirTermOp(tm)), "br") &&
      pairp(ta) &&
      pairp(head(ta)) &&
      al_eq(head(head(ta)), sym("var")))
      ? nth(1n, head(ta))
      : null
  );
  const ci = (al_truthy(cv) ? xaBeLeafIvDef(cfg, cv) : null);
  const op0 = (al_truthy(ci) ? al_str(xaAirInstOp(ci)) : "");
  const as = (al_truthy(ci) ? xaAirInstArgs(ci) : null);
  const ordP = (
    al_truthy(xaBeX64LeafInP(op0, ["l.lt", "l.le", "l.gt", "l.ge"]))
      ? (
        pairp(as) &&
        (
          pairp(tail(as)) &&
          (
            al_equal(xaBeLeafIvOty(cfg, head(as)), "i64") &&
            al_equal(xaBeLeafIvOty(cfg, nth(1n, as)), "i64")
          )
        )
      )
      : null
  );
  const m0 = (al_truthy(ordP) ? xaBeLeafIvHdrPhi(cfg, ps, pass, head(as)) : null);
  const m1 = ((al_truthy(ordP) && (m0 === null)) ? xaBeLeafIvHdrPhi(cfg, ps, pass, nth(1n, as)) : null);
  const flip = (al_bool((m0 === null)) && al_bool((!(m1 === null))));
  const mh = (al_truthy(flip) ? m1 : m0);
  const op = (al_truthy(flip) ? xaBeLeafIvFlipCmp(op0) : op0);
  const j = (al_truthy(mh) ? nth(0n, mh) : null);
  const xk = (al_truthy(mh) ? nth(1n, mh) : null);
  const csh = (al_truthy(mh) ? nth(2n, mh) : null);
  const coff = (al_truthy(mh) ? nth(3n, mh) : 0n);
  const bop = (al_truthy(ordP) ? (al_truthy(flip) ? head(as) : nth(1n, as)) : null);
  const pn = (al_truthy(j) ? xaAirVParamName(nth(j, ps)) : null);
  const valp = (al_truthy(j) ? al_equal(al_str(xaAirVParamType(nth(j, ps))), "val") : null);
  const sr = (al_truthy(j) ? xaBeLeafIvSteps(cfg, backs, j, xk, valp, null, null) : null);
  const steps = (al_truthy(sr) ? head(sr) : null);
  const shl3 = (al_truthy(sr) ? tail(sr) : null);
  const inc = (al_truthy(steps) ? xaBeLeafIvAllSignP(steps, true) : null);
  const dec = (al_truthy(steps) ? xaBeLeafIvAllSignP(steps, null) : null);
  const slot = ((steps === null) ? null : (al_truthy(inc) ? ((al_equal(op, "l.lt") || al_equal(op, "l.le")) ? 1n : 2n) : (al_truthy(dec) ? ((al_equal(op, "l.gt") || al_equal(op, "l.ge")) ? 1n : 2n) : null)));
  const strict = (
    al_truthy(inc)
      ? (al_equal(op, "l.lt") || al_equal(op, "l.ge"))
      : (al_equal(op, "l.gt") || al_equal(op, "l.le"))
  );
  const cref = (al_truthy(slot) ? xaBeLeafIvSlotRef(xaBeLeafIvSuccs(cfg, h), slot) : null);
  const c = (al_truthy(cref) ? nth(1n, cref) : null);
  if ((al_truthy(c) &&
    (xaListLen(xaBeLeafIvPreds(cfg, c)) === 1n) &&
    (xaListLen(backs) > 0n) &&
    al_truthy(xaBeLeafIvBacksDomP(idom, c, backs)) &&
    al_truthy(xaBeLeafIvInvariantP(cfg, idom, h, bop, pass)) &&
    (!(al_truthy(xaBeX64LeafInP(pn, pass)))))) {
    return xaBeLeafIvPuts(base, [
      "f",
      true,
      "j",
      j,
      "pn",
      pn,
      "xk",
      xk,
      "bop",
      bop,
      "slot",
      slot,
      "strict",
      strict,
      "inc",
      inc,
      "steps",
      steps,
      "shl3",
      shl3,
      "csh",
      csh,
      "coff",
      coff,
      "valp",
      valp,
      "c",
      c,
      "g",
      (
        (al_truthy(inc) && al_truthy(xaBeLeafIvAllEqP(steps, head(steps))))
          ? xaBeLeafIvGparams(cfg, ps, backs, 0n, j, null)
          : null
      )
    ]);
  } else {
    return base;
  }
}

/** The successor ref of slot k. */
export function xaBeLeafIvSlotRef(rs: unknown, k: unknown): unknown {
  if ((rs === null)) {
    return null;
  } else if ((nth(0n, head(rs)) === k)) {
    return head(rs);
  } else {
    return xaBeLeafIvSlotRef(tail(rs), k);
  }
}

/** True when block c dominates every backedge source. */
export function xaBeLeafIvBacksDomP(idom: unknown, c: unknown, backs: unknown): unknown {
  if ((backs === null)) {
    return true;
  } else if (al_truthy(xaBeLeafIvDomP(idom, c, head(head(backs))))) {
    return xaBeLeafIvBacksDomP(idom, c, tail(backs));
  } else {
    return null;
  }
}

/** Map every loop header (a block with a backedge predecessor) to its loop description. */
export function xaBeLeafIvLoops(cfg: unknown, rpo: unknown, idom: unknown, acc: unknown): unknown {
  if ((rpo === null)) {
    return acc;
  } else {
    const h = head(rpo);
    const sp = xaBeLeafIvSplitPreds(xaBeLeafIvPreds(cfg, h), h, idom, null, null, null);
    return xaBeLeafIvLoops(cfg, tail(rpo), idom, (
      (head(sp) === null)
        ? acc
        : mapPut(acc, h, xaBeLeafIvMatchLoop(cfg, idom, h, head(sp), tail(sp)))
    ));
  }
}

/** Hull of a list of AVs ('bot when empty). */
export function xaBeLeafIvHull(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaBeLeafIvHull(tail(xs), xaBeLeafIvJoin(acc, head(xs)));
  }
}

/** Join of a list of b1 constants: the common constant, or nil. */
export function xaBeLeafIvB1Join(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((head(xs) === null)) {
    return null;
  } else if (al_truthy(xaBeLeafIvAllSameP(tail(xs), head(xs)))) {
    return head(xs);
  } else {
    return null;
  }
}

export function xaBeLeafIvAllSameP(xs: unknown, x: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (al_eq(head(xs), x)) {
    return xaBeLeafIvAllSameP(tail(xs), x);
  } else {
    return null;
  }
}

/** Feasible incoming refs of block b: `(p slot args env)` for every reached predecessor whose edge is not 'bot. */
export function xaBeLeafIvFeasible(st: unknown, ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const r = head(ps);
    const e = (
      (st.get("reach") ?? null).has(nth(0n, r))
        ? xaBeLeafIvEdgeEnv(st, nth(0n, r), nth(1n, r))
        : sym("bot")
    );
    return xaBeLeafIvFeasible(st, tail(ps), (al_eq(e, sym("bot")) ? acc : cons([nth(0n, r), nth(1n, r), nth(2n, r), e], acc)));
  }
}

/** Contribution of argument a (to a parameter of type pty) evaluated at the end of its predecessor under env e. */
export function xaBeLeafIvContrib(st: unknown, pty: unknown, a: unknown, e: unknown): unknown {
  if (al_equal(pty, "b1")) {
    return xaBeLeafIvB1Of(st, a);
  } else {
    return xaBeLeafIvOpvEnv(st, e, a);
  }
}

/** Contributions at parameter position j from refs rs. */
export function xaBeLeafIvContribs(st: unknown, rs: unknown, j: unknown, pty: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return reverse(acc);
  } else {
    return xaBeLeafIvContribs(st, tail(rs), j, pty, cons(xaBeLeafIvContrib(st, pty, nth(j, nth(2n, head(rs))), nth(3n, head(rs))), acc));
  }
}

/** Synthetic entry-edge seed of function parameter pn (Section 3.3): its representation-tag seed, top otherwise. */
export function xaBeLeafIvSeedOf(st: unknown, pn: unknown, pty: unknown): unknown {
  const sd = (st.get("seeds") ?? null);
  if (al_equal(pty, "b1")) {
    return null;
  } else if ((sd.has(pn) && (!((sd.get(pn) ?? null) === null)))) {
    return (sd.get(pn) ?? null);
  } else {
    return xaBeLeafIvTop();
  }
}

/**
 * Rule (f) closed form at header h from entry-side hull `eh` of the loop word and bound AV bv:
 * `(hdr cont cont-bot xmax ilo)` or nil when the overflow precondition fails (rule unmatched).
 */
export function xaBeLeafIvClosedF(lp: unknown, eh: unknown, bv: unknown): unknown {
  const steps = (lp.get("steps") ?? null);
  const shl3 = (lp.get("shl3") ?? null);
  const csh = (lp.get("csh") ?? null);
  const coff0 = (lp.get("coff") ?? null);
  const coff = (numberp(coff0) ? coff0 : 0n);
  const zs = xaBeLeafIvStepsZ8P(steps);
  const zx = (al_truthy(xaBeLeafIvZ(eh)) ? zs : null);
  const zb = xaBeLeafIvZ(bv);
  const ilo = xaBeLeafIvLo(eh);
  const ihi = xaBeLeafIvHi(eh);
  const smin = xaBeLeafIvSmin();
  const smax = xaBeLeafIvSmax();
  if ((al_truthy((lp.get("valp") ?? null)) && (!al_truthy(zx)))) {
    return null;
  } else if ((al_truthy(csh) && (((8n * ilo) < smin) || ((8n * ihi) > smax)))) {
    return null;
  } else if (((!(coff === 0n)) && (((ilo + coff) < smin) || ((ihi + coff) > smax)))) {
    return null;
  } else if (al_truthy((lp.get("inc") ?? null))) {
    const smx = xaBeLeafIvListMax(steps);
    const bhi = xaBeLeafIvHi(bv);
    const xmax = (al_truthy(csh) ? xaBeLeafIvFdiv((al_truthy((lp.get("strict") ?? null)) ? (bhi - 1n) : bhi), 8n) : ((!(al_truthy((lp.get("strict") ?? null)))) ? (bhi - coff) : ((al_truthy(zx) && al_truthy(zb) && (al_mod(coff, 8n) === 0n)) ? ((bhi - 8n) - coff) : ((bhi - 1n) - coff))));
    const hhi = xaBeLeafIvMax(ihi, (xmax + smx));
    const coffOk = (al_bool((coff === 0n)) || (al_bool(((ilo + coff) >= smin)) && al_bool(((hhi + coff) <= smax))));
    const shOk = (al_truthy(csh) ? (al_bool(((8n * ilo) >= smin)) && al_bool(((8n * hhi) <= smax))) : (al_truthy(shl3) ? (al_bool(((8n * ilo) >= smin)) && al_bool(((8n * (xmax + smx)) <= smax))) : true));
    if ((xmax < ilo)) {
      return [xaBeLeafIvSv(true, ilo, ihi, zx), sym("bot"), true, xmax, ilo];
    } else if ((al_truthy(coffOk) && al_truthy(shOk) && ((xmax + smx) <= smax))) {
      return [xaBeLeafIvSv(true, ilo, hhi, zx), xaBeLeafIvSv(true, ilo, xmax, zx), null, xmax, ilo];
    } else {
      return null;
    }
  } else {
    const smn = xaBeLeafIvListMin(steps);
    const blo = xaBeLeafIvLo(bv);
    const xmin = (al_truthy(csh) ? xaBeLeafIvFdiv((blo + (al_truthy((lp.get("strict") ?? null)) ? 8n : 7n)), 8n) : ((!(al_truthy((lp.get("strict") ?? null)))) ? (blo - coff) : ((al_truthy(zx) && al_truthy(zb) && (al_mod(coff, 8n) === 0n)) ? ((blo + 8n) - coff) : ((blo + 1n) - coff))));
    const hlo = xaBeLeafIvMin(ilo, (xmin + smn));
    const coffOk = (al_bool((coff === 0n)) || (al_bool(((hlo + coff) >= smin)) && al_bool(((ihi + coff) <= smax))));
    const shOk = (al_truthy(csh) ? (al_bool(((8n * hlo) >= smin)) && al_bool(((8n * ihi) <= smax))) : (al_truthy(shl3) ? (al_bool(((8n * (xmin + smn)) >= smin)) && al_bool(((8n * ihi) <= smax))) : true));
    if ((xmin > ihi)) {
      return [xaBeLeafIvSv(true, ilo, ihi, zx), sym("bot"), true, xmin, ihi];
    } else if ((al_truthy(coffOk) && al_truthy(shOk) && ((xmin + smn) >= smin))) {
      return [xaBeLeafIvSv(true, hlo, ihi, zx), xaBeLeafIvSv(true, xmin, ihi, zx), null, xmin, ihi];
    } else {
      return null;
    }
  }
}

/** True when every step is a multiple of 8. */
export function xaBeLeafIvStepsZ8P(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((al_mod(head(xs), 8n) === 0n)) {
    return xaBeLeafIvStepsZ8P(tail(xs));
  } else {
    return null;
  }
}

export function xaBeLeafIvListMax(xs: unknown): unknown {
  return xaBeLeafIvListExt(tail(xs), head(xs), true);
}

export function xaBeLeafIvListExt(xs: unknown, acc: unknown, maxP: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaBeLeafIvListExt(tail(xs), (al_truthy(maxP) ? xaBeLeafIvMax(acc, head(xs)) : xaBeLeafIvMin(acc, head(xs))), maxP);
  }
}

export function xaBeLeafIvListMin(xs: unknown): unknown {
  return xaBeLeafIvListExt(tail(xs), head(xs), null);
}

/**
 * Rule (g) closed form of a lockstep `i64` parameter with entry hull qh, step c, loop step s, and rule (f) result fr:
 * `(hdr . cont)`, or nil when `qhi + c*(T + 1)` leaves the signed word (q then widens).
 */
export function xaBeLeafIvClosedG(qh: unknown, c: unknown, s: unknown, fr: unknown): unknown {
  const zq = (al_truthy(xaBeLeafIvZ(qh)) ? al_bool((al_mod(c, 8n) === 0n)) : null);
  const qlo = xaBeLeafIvLo(qh);
  const qhi = xaBeLeafIvHi(qh);
  if (al_truthy(nth(2n, fr))) {
    return cons(xaBeLeafIvSv(true, qlo, qhi, zq), sym("bot"));
  } else {
    const tt = xaBeLeafIvFdiv((nth(3n, fr) - nth(4n, fr)), s);
    const top1 = (qhi + (c * (tt + 1n)));
    if ((top1 <= xaBeLeafIvSmax())) {
      return cons(xaBeLeafIvSv(true, qlo, top1, zq), xaBeLeafIvSv(true, qlo, (qhi + (c * tt)), zq));
    } else {
      return null;
    }
  }
}

/**
 * Entry refinement map of block b from its feasible refs frs: the edge env of a single feasible ref (that edge
 * dominates b), otherwise the env of b's immediate dominator; the entry block has none.
 */
export function xaBeLeafIvBlkEnv(st: unknown, b: unknown, frs: unknown): unknown {
  if ((b === 0n)) {
    return new Map();
  } else if ((pairp(frs) && (tail(frs) === null))) {
    return nth(3n, head(frs));
  } else {
    const idom = (st.get("idom") ?? null);
    if (idom.has(b)) {
      return xaBeLeafIvEnv(st, (idom.get(b) ?? null));
    } else {
      return new Map();
    }
  }
}

/** Refs among frs whose source is NOT dominated by header h (entry-side contributions). */
export function xaBeLeafIvEnts(st: unknown, h: unknown, frs: unknown, acc: unknown): unknown {
  if ((frs === null)) {
    return reverse(acc);
  } else if (al_truthy(xaBeLeafIvDomP((st.get("idom") ?? null), h, nth(0n, head(frs))))) {
    return xaBeLeafIvEnts(st, h, tail(frs), acc);
  } else {
    return xaBeLeafIvEnts(st, h, tail(frs), cons(head(frs), acc));
  }
}

/**
 * Parameter results of block b: `(plist efacts)` where plist holds `(name type kind value)` (kind 'join / 'cf /
 * 'widen) and efacts is nil or `(slot . refmap-or-bot)` for a matched counted loop's continuation edge.
 */
export function xaBeLeafIvParamsEval(st: unknown, b: unknown, frs: unknown, env: unknown): unknown {
  const cfg = (st.get("cfg") ?? null);
  const ps = xaAirBlkParams(xaAirVBlkAt((cfg.get("blks") ?? null), b));
  const lps = (st.get("loops") ?? null);
  const lp = ((lps.has(b) && (!((st.get("um") ?? null).has(b)))) ? (lps.get(b) ?? null) : null);
  const ents = (al_truthy(lp) ? xaBeLeafIvEnts(st, b, frs, null) : frs);
  const fp = (al_truthy(lp) ? (lp.get("f") ?? null) : null);
  const j0 = (al_truthy(fp) ? (lp.get("j") ?? null) : -1n);
  const eh = (
    al_truthy(fp)
      ? xaBeLeafIvHull(xaBeLeafIvPcontribs(st, b, ents, j0, ps), sym("bot"))
      : sym("bot")
  );
  const fr = (
    (al_truthy(fp) && (!(al_eq(eh, sym("bot")))))
      ? xaBeLeafIvClosedF(lp, eh, xaBeLeafIvOpvEnv(st, env, (lp.get("bop") ?? null)))
      : null
  );
  const gs = (al_truthy(fr) ? xaBeLeafIvGvals(st, b, ents, ps, lp, fr, (lp.get("g") ?? null), null) : null);
  return [
    xaBeLeafIvPlist(st, b, frs, ents, ps, ps, 0n, lp, fr, gs, null),
    (
      al_truthy(fr)
        ? cons(
          (lp.get("slot") ?? null),
          (
            al_truthy(nth(2n, fr))
              ? sym("bot")
              : xaBeLeafIvGfacts(cfg, gs, mapPut(new Map(), (lp.get("xk") ?? null), nth(1n, fr)))
          )
        )
        : null
    )
  ];
}

/** Contributions at parameter j of block b from refs rs, plus the synthetic entry edge when b is the entry block. */
export function xaBeLeafIvPcontribs(st: unknown, b: unknown, rs: unknown, j: unknown, ps: unknown): unknown {
  const p = nth(j, ps);
  const pty = al_str(xaAirVParamType(p));
  const cs = xaBeLeafIvContribs(st, rs, j, pty, null);
  if ((b === 0n)) {
    return cons(xaBeLeafIvSeedOf(st, xaAirVParamName(p), pty), cs);
  } else {
    return cs;
  }
}

/** Rule (g) values `(j qname hdr cont)` of the lockstep parameters gl whose closed form exists. */
export function xaBeLeafIvGvals(st: unknown, b: unknown, ents: unknown, ps: unknown, lp: unknown, fr: unknown, gl: unknown, acc: unknown): unknown {
  if ((gl === null)) {
    return reverse(acc);
  } else {
    const g = head(gl);
    const qh = xaBeLeafIvHull(xaBeLeafIvPcontribs(st, b, ents, nth(0n, g), ps), sym("bot"));
    const cg = (
      al_eq(qh, sym("bot"))
        ? null
        : xaBeLeafIvClosedG(qh, nth(2n, g), head((lp.get("steps") ?? null)), fr)
    );
    return xaBeLeafIvGvals(st, b, ents, ps, lp, fr, tail(gl), ((cg === null) ? acc : cons([nth(0n, g), nth(1n, g), head(cg), tail(cg)], acc)));
  }
}

/** Add each rule (g) continuation fact to refinement map m. */
export function xaBeLeafIvGfacts(cfg: unknown, gs: unknown, m: unknown): unknown {
  if ((gs === null)) {
    return m;
  } else {
    return xaBeLeafIvGfacts(cfg, tail(gs), mapPut(m, xaBeLeafIvCkey(cfg, nth(1n, head(gs))), nth(3n, head(gs))));
  }
}

/** Rule (g) entry for parameter index j, or nil. */
export function xaBeLeafIvGfind(gs: unknown, j: unknown): unknown {
  if ((gs === null)) {
    return null;
  } else if ((nth(0n, head(gs)) === j)) {
    return head(gs);
  } else {
    return xaBeLeafIvGfind(tail(gs), j);
  }
}

/** Per-parameter results in order (aps is the full parameter list, ps its unvisited tail at index j). */
export function xaBeLeafIvPlist(st: unknown, b: unknown, frs: unknown, ents: unknown, aps: unknown, ps: unknown, j: unknown, lp: unknown, fr: unknown, gs: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    const pty = al_str(xaAirVParamType(p));
    const g = xaBeLeafIvGfind(gs, j);
    const r = (al_equal(pty, "b1") ? [sym("join"), xaBeLeafIvB1Join(xaBeLeafIvPcontribs(st, b, frs, j, aps))] : ((al_truthy(fr) && (j === (lp.get("j") ?? null))) ? [sym("cf"), nth(0n, fr)] : (al_truthy(g) ? [sym("cf"), nth(2n, g)] : ((al_truthy(lp) && al_truthy(xaBeX64LeafInP(pn, (lp.get("pass") ?? null)))) ? [sym("join"), xaBeLeafIvHull(xaBeLeafIvPcontribs(st, b, ents, j, aps), sym("bot"))] : (al_truthy(lp) ? [sym("widen"), xaBeLeafIvHull(xaBeLeafIvPcontribs(st, b, frs, j, aps), sym("bot"))] : [sym("join"), xaBeLeafIvHull(xaBeLeafIvPcontribs(st, b, frs, j, aps), sym("bot"))])))));
    return xaBeLeafIvPlist(st, b, frs, ents, aps, tail(ps), al_wrap((j + 1n)), lp, fr, gs, cons([pn, pty, nth(0n, r), nth(1n, r)], acc));
  }
}

/**
 * Store one block parameter result under the per-SSA widening budget (Neon R4-3): at most 4 `(S, U)` growths per
 * round (a 5th is absorbing top), unmatched loop-header parameters widen still-growing bounds after 2 visits.
 * Returns `(st . changed-p)`.
 */
export function xaBeLeafIvPutParam(st: unknown, pe: unknown): unknown {
  const pn = nth(0n, pe);
  const pty = nth(1n, pe);
  const kind = nth(2n, pe);
  const val = nth(3n, pe);
  if (al_equal(pty, "b1")) {
    const bc = (st.get("bc") ?? null);
    const old = (bc.has(pn) ? (bc.get(pn) ?? null) : sym("none"));
    const v = (al_eq(old, sym("none")) ? val : (al_eq(old, val) ? val : null));
    return cons(mapPut(st, "bc", mapPut(bc, pn, v)), al_bool((!(al_eq(old, v)))));
  } else {
    const vals = (st.get("vals") ?? null);
    const old = (vals.has(pn) ? (vals.get(pn) ?? null) : sym("bot"));
    const nv = (al_eq(val, sym("bot")) ? xaBeLeafIvTop() : val);
    const v0 = (al_eq(kind, sym("cf")) ? nv : xaBeLeafIvJoin(old, nv));
    const sug = (
      al_bool((!(al_eq(old, sym("bot"))))) &&
      al_bool((!(al_truthy(xaBeLeafIvLeq(xaBeLeafIvNorm(xaBeLeafIvLo(v0), xaBeLeafIvHi(v0), xaBeLeafIvUlo(v0), xaBeLeafIvUhi(v0), null), xaBeLeafIvNorm(xaBeLeafIvLo(old), xaBeLeafIvHi(old), xaBeLeafIvUlo(old), xaBeLeafIvUhi(old), null))))))
    );
    const gm = (st.get("grow") ?? null);
    const gn = (al_truthy(sug) ? al_wrap(((gm.has(pn) ? (gm.get(pn) ?? null) : 0n) + 1n)) : (gm.has(pn) ? (gm.get(pn) ?? null) : 0n));
    const vm = (st.get("vis") ?? null);
    const vn = al_wrap(((vm.has(pn) ? (vm.get(pn) ?? null) : 0n) + 1n));
    const v = ((gn > 4n) ? xaBeLeafIvTop() : ((al_eq(kind, sym("widen")) && al_truthy(sug) && (vn > 2n)) ? xaBeLeafIvNorm(xaBeLeafIvSmin(), xaBeLeafIvSmax(), 0n, xaBeLeafIvUmax(), xaBeLeafIvZ(v0)) : v0));
    return cons(
      mapPut(mapPut(mapPut(st, "vals", mapPut(vals, pn, v)), "grow", mapPut(gm, pn, gn)), "vis", mapPut(vm, pn, vn)),
      al_bool((!((!(al_eq(old, sym("bot")))) && al_truthy(xaBeLeafIvEqv(v, old)))))
    );
  }
}

/** Store all parameter results; `(st . changed-p)`. */
export function xaBeLeafIvPutParams(st: unknown, pl: unknown, chg: unknown): unknown {
  if ((pl === null)) {
    return cons(st, chg);
  } else {
    const r = xaBeLeafIvPutParam(st, head(pl));
    return xaBeLeafIvPutParams(head(r), tail(pl), (al_truthy(chg) ? chg : tail(r)));
  }
}

/** Store instruction facts monotonically (AVs join, a b1 constant that changes becomes unknown); `(st . changed-p)`. */
export function xaBeLeafIvPutFacts(st: unknown, fs: unknown, chg: unknown): unknown {
  if ((fs === null)) {
    return cons(st, chg);
  } else {
    const f = head(fs);
    if (al_eq(nth(0n, f), sym("bc"))) {
      const bc = (st.get("bc") ?? null);
      const old = (bc.has(nth(1n, f)) ? (bc.get(nth(1n, f)) ?? null) : sym("none"));
      const v = (al_eq(old, sym("none")) ? nth(2n, f) : (al_eq(old, nth(2n, f)) ? old : null));
      return xaBeLeafIvPutFacts(mapPut(st, "bc", mapPut(bc, nth(1n, f), v)), tail(fs), (al_truthy(chg) ? chg : al_bool((!(al_eq(old, v))))));
    } else {
      const vals = (st.get("vals") ?? null);
      const old = (vals.has(nth(1n, f)) ? (vals.get(nth(1n, f)) ?? null) : sym("bot"));
      const v = xaBeLeafIvJoin(old, nth(2n, f));
      return xaBeLeafIvPutFacts(mapPut(st, "vals", mapPut(vals, nth(1n, f), v)), tail(fs), (
        al_truthy(chg)
          ? chg
          : (al_eq(old, sym("bot")) || al_bool((!(al_truthy(xaBeLeafIvEqv(v, old))))))
      ));
    }
  }
}

/** Evaluate and store instructions i..n-1 of a block under env; `(st . changed-p)`. */
export function xaBeLeafIvPutInsts(st: unknown, env: unknown, insts: unknown, i: unknown, n: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons(st, chg);
  } else {
    const r = xaBeLeafIvPutFacts(st, xaBeLeafIvInstEval(st, env, xaAirVInstAt(insts, i)), null);
    return xaBeLeafIvPutInsts(head(r), env, insts, al_wrap((i + 1n)), n, (al_truthy(chg) ? chg : tail(r)));
  }
}

/** Equality of two refinement maps (or 'bot). */
export function xaBeLeafIvEnvEq(a: unknown, b: unknown): unknown {
  if ((al_eq(a, sym("bot")) || al_eq(b, sym("bot")))) {
    return al_eq(a, b);
  } else if (((a === null) || (b === null))) {
    return (al_bool((a === null)) && al_bool((b === null)));
  } else if ((!(al_len(a) === al_len(b)))) {
    return null;
  } else {
    return xaBeLeafIvEnvEqKs(a, b, mapKeys(a));
  }
}

export function xaBeLeafIvEnvEqKs(a: unknown, b: unknown, ks: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if ((b.has(head(ks)) &&
    al_truthy(xaBeLeafIvEqv((a.get(head(ks)) ?? null), (b.get(head(ks)) ?? null))))) {
    return xaBeLeafIvEnvEqKs(a, b, tail(ks));
  } else {
    return null;
  }
}

/**
 * Visit block b: recompute its env, parameters (joins, closed forms, budget), instruction facts and counted-loop
 * continuation facts. Returns `(st . blocks-to-enqueue)`.
 */
export function xaBeLeafIvVisit(st: unknown, b: unknown): unknown {
  const cfg = (st.get("cfg") ?? null);
  const frs = xaBeLeafIvFeasible(st, xaBeLeafIvPreds(cfg, b), null);
  if (((!(b === 0n)) && (frs === null))) {
    return cons(st, null);
  } else {
    const first = al_bool((!((st.get("reach") ?? null).has(b))));
    const env = xaBeLeafIvBlkEnv(st, b, frs);
    const envChg = (al_truthy(first) ? first : al_bool((!(al_truthy(xaBeLeafIvEnvEq(env, xaBeLeafIvEnv(st, b)))))));
    const st1 = mapPut(mapPut(st, "reach", mapPut((st.get("reach") ?? null), b, true)), "env", mapPut((st.get("env") ?? null), b, env));
    const pe = xaBeLeafIvParamsEval(st1, b, frs, env);
    const r2 = xaBeLeafIvPutParams(st1, nth(0n, pe), null);
    const efk = (al_truthy(nth(1n, pe)) ? (al_str(b) + ":" + al_str(head(nth(1n, pe)))) : null);
    const ef0 = (head(r2).get("ef") ?? null);
    const stale = xaBeLeafIvEfStale(ef0, b, efk);
    const ef = xaBeLeafIvEfDrop(ef0, stale);
    const efChg = (
      pairp(stale)
        ? true
        : (
          al_truthy(efk)
            ? (
              al_bool((!ef.has(efk))) ||
              al_bool((!(al_truthy(xaBeLeafIvEnvEq((ef.get(efk) ?? null), tail(nth(1n, pe)))))))
            )
            : null
        )
    );
    const st3 = mapPut(head(r2), "ef", (al_truthy(efk) ? mapPut(ef, efk, tail(nth(1n, pe))) : ef));
    const insts = xaAirBlkInsts(xaAirVBlkAt((cfg.get("blks") ?? null), b));
    const r4 = xaBeLeafIvPutInsts(st3, env, insts, 0n, xaAirVNinsts(insts), null);
    if ((al_truthy(first) ||
      al_truthy(envChg) ||
      al_truthy(tail(r2)) ||
      al_truthy(efChg) ||
      al_truthy(tail(r4)))) {
      return cons(head(r4), xaBeLeafIvDependents(head(r4), b, insts));
    } else {
      return cons(head(r4), null);
    }
  }
}

/**
 * Keys of the continuation-edge facts `b:1` / `b:2` stored in ef for header b other than efk (the slot the current
 * visit matched, nil when rule (f) is unmatched or its closed form failed): every such fact is stale and must go.
 */
export function xaBeLeafIvEfStale(ef: unknown, b: unknown, efk: unknown): unknown {
  const k1 = (al_str(b) + ":1");
  const k2 = (al_str(b) + ":2");
  return xaAppendFast(
    ((ef.has(k1) && (!(al_equal(k1, efk)))) ? [k1] : null),
    ((ef.has(k2) && (!(al_equal(k2, efk)))) ? [k2] : null)
  );
}

/** ef without the keys ks. */
export function xaBeLeafIvEfDrop(ef: unknown, ks: unknown): unknown {
  if ((ks === null)) {
    return ef;
  } else {
    return xaBeLeafIvEfDrop(mapDel(ef, head(ks)), tail(ks));
  }
}

/**
 * Blocks to revisit after block b changed: CFG successors, readers of b's parameters and definitions, dominator
 * children (their env may inherit from b).
 */
export function xaBeLeafIvDependents(st: unknown, b: unknown, insts: unknown): unknown {
  const cfg = (st.get("cfg") ?? null);
  const s1 = xaBeLeafIvRefTgts(xaBeLeafIvSuccs(cfg, b), null);
  const nms = xaBeX64LeafNames(xaAirBlkParams(xaAirVBlkAt((cfg.get("blks") ?? null), b)), null);
  const s2 = xaBeLeafIvReaders(st, xaBeLeafIvInstNames(insts, 0n, xaAirVNinsts(insts), nms), s1);
  const kids = (st.get("kids") ?? null);
  return xaAppendFast((kids.has(b) ? (kids.get(b) ?? null) : null), s2);
}

/** Targets of successor refs rs. */
export function xaBeLeafIvRefTgts(rs: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return acc;
  } else {
    return xaBeLeafIvRefTgts(tail(rs), cons(nth(1n, head(rs)), acc));
  }
}

/** Destination names of instructions i..n-1 prepended onto acc. */
export function xaBeLeafIvInstNames(insts: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaBeLeafIvInstNames(insts, al_wrap((i + 1n)), n, xaRevPrepend(xaBeX64LeafNames(xaAirInstDsts(xaAirVInstAt(insts, i)), null), acc));
  }
}

/** Blocks reading any name congruent (same key) to a name of nms. */
export function xaBeLeafIvReaders(st: unknown, nms: unknown, acc: unknown): unknown {
  if ((nms === null)) {
    return acc;
  } else {
    const ku = (st.get("kuses") ?? null);
    const k = xaBeLeafIvCkey((st.get("cfg") ?? null), head(nms));
    return xaBeLeafIvReaders(st, tail(nms), xaAppendFast((ku.has(k) ? (ku.get(k) ?? null) : null), acc));
  }
}

/** Insert the blocks of bs into the RPO-sorted, deduplicated worklist wl. */
export function xaBeLeafIvWlAdd(wl: unknown, bs: unknown, pos: unknown): unknown {
  if ((bs === null)) {
    return wl;
  } else {
    return xaBeLeafIvWlAdd(xaBeLeafIvWlIns(wl, head(bs), pos), tail(bs), pos);
  }
}

export function xaBeLeafIvWlIns(wl: unknown, b: unknown, pos: unknown): unknown {
  return xaBeLeafIvWlInsAcc(wl, b, pos, null);
}

export function xaBeLeafIvWlInsAcc(wl: unknown, b: unknown, pos: unknown, acc: unknown): unknown {
  if ((!pos.has(b))) {
    return xaRevPrepend(acc, wl);
  } else if ((wl === null)) {
    return reverse(cons(b, acc));
  } else if ((head(wl) === b)) {
    return xaRevPrepend(acc, wl);
  } else if (((pos.get(b) ?? null) < (pos.get(head(wl)) ?? null))) {
    return xaRevPrepend(acc, cons(b, wl));
  } else {
    return xaBeLeafIvWlInsAcc(tail(wl), b, pos, cons(head(wl), acc));
  }
}

/**
 * Deduplicated worklist that always pops the earliest queued block in RPO, hard-capped at `fuel` visits
 * (reaching the cap is an implementation fault: 'fail declines cloning).
 */
export function xaBeLeafIvWl(st: unknown, wl: unknown, fuel: unknown): unknown {
  if ((wl === null)) {
    return st;
  } else if ((fuel <= 0n)) {
    return sym("fail");
  } else {
    const r = xaBeLeafIvVisit(st, head(wl));
    return xaBeLeafIvWl(head(r), xaBeLeafIvWlAdd(tail(wl), tail(r), (st.get("pos") ?? null)), al_wrap((fuel - 1n)));
  }
}

/** True when every key of the stored env `se` is refined at least as tightly by the recomputed env `re`. */
export function xaBeLeafIvEnvSoundP(re: unknown, se: unknown, ks: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if (al_eq(re, sym("bot"))) {
    return true;
  } else if ((re.has(head(ks)) &&
    al_truthy(xaBeLeafIvLeq((re.get(head(ks)) ?? null), (se.get(head(ks)) ?? null))))) {
    return xaBeLeafIvEnvSoundP(re, se, tail(ks));
  } else {
    return null;
  }
}

/** True when every AV of xs is contained in stored AV s. */
export function xaBeLeafIvAllLeqP(xs: unknown, s: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(xaBeLeafIvLeq(head(xs), s))) {
    return xaBeLeafIvAllLeqP(tail(xs), s);
  } else {
    return null;
  }
}

/** Check one recomputed parameter result against the stored state (closed forms must equal and contain every latch). */
export function xaBeLeafIvChkParam(st: unknown, b: unknown, frs: unknown, ents: unknown, ps: unknown, j: unknown, pe: unknown): unknown {
  const pn = nth(0n, pe);
  const pty = nth(1n, pe);
  const kind = nth(2n, pe);
  const val = nth(3n, pe);
  if (al_equal(pty, "b1")) {
    const bc = (st.get("bc") ?? null);
    return (
      al_bool(bc.has(pn)) &&
      (al_bool(((bc.get(pn) ?? null) === null)) || al_eq((bc.get(pn) ?? null), val))
    );
  } else {
    const vals = (st.get("vals") ?? null);
    return (
      vals.has(pn)
        ? (
          (!(al_eq((vals.get(pn) ?? null), sym("bot"))))
            ? (
              al_eq(kind, sym("cf"))
                ? (
                  al_truthy(xaBeLeafIvEqv(val, (vals.get(pn) ?? null)))
                    ? xaBeLeafIvAllLeqP(xaBeLeafIvContribs(st, xaBeLeafIvMinusRefs(frs, ents), j, pty, null), (vals.get(pn) ?? null))
                    : null
                )
                : xaBeLeafIvLeq(val, (vals.get(pn) ?? null))
            )
            : null
        )
        : null
    );
  }
}

/** Refs of frs not in ents (by identity). */
export function xaBeLeafIvMinusRefs(frs: unknown, ents: unknown): unknown {
  return xaBeLeafIvMinusRefsAcc(frs, ents, null);
}

export function xaBeLeafIvMinusRefsAcc(frs: unknown, ents: unknown, acc: unknown): unknown {
  if ((frs === null)) {
    return reverse(acc);
  } else if (al_truthy(member(head(frs), ents))) {
    return xaBeLeafIvMinusRefsAcc(tail(frs), ents, acc);
  } else {
    return xaBeLeafIvMinusRefsAcc(tail(frs), ents, cons(head(frs), acc));
  }
}

/** Check every parameter result of block b. */
export function xaBeLeafIvChkParams(st: unknown, b: unknown, frs: unknown, ents: unknown, ps: unknown, j: unknown, pl: unknown): unknown {
  if ((pl === null)) {
    return true;
  } else if (al_truthy(xaBeLeafIvChkParam(st, b, frs, ents, ps, j, head(pl)))) {
    return xaBeLeafIvChkParams(st, b, frs, ents, ps, al_wrap((j + 1n)), tail(pl));
  } else {
    return null;
  }
}

/** Check recomputed instruction facts of insts i..n-1 against the stored ones. */
export function xaBeLeafIvChkInsts(st: unknown, env: unknown, insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(xaBeLeafIvChkFacts(st, xaBeLeafIvInstEval(st, env, xaAirVInstAt(insts, i))))) {
    return xaBeLeafIvChkInsts(st, env, insts, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

export function xaBeLeafIvChkFacts(st: unknown, fs: unknown): unknown {
  if ((fs === null)) {
    return true;
  } else if (al_eq(nth(0n, head(fs)), sym("bc"))) {
    const bc = (st.get("bc") ?? null);
    const f = head(fs);
    return (
      bc.has(nth(1n, f))
        ? (
          (((bc.get(nth(1n, f)) ?? null) === null) || al_eq((bc.get(nth(1n, f)) ?? null), nth(2n, f)))
            ? xaBeLeafIvChkFacts(st, tail(fs))
            : null
        )
        : null
    );
  } else {
    const vals = (st.get("vals") ?? null);
    const f = head(fs);
    return (
      vals.has(nth(1n, f))
        ? (
          al_truthy(xaBeLeafIvLeq(nth(2n, f), (vals.get(nth(1n, f)) ?? null)))
            ? xaBeLeafIvChkFacts(st, tail(fs))
            : null
        )
        : null
    );
  }
}

/**
 * Checked post-fixpoint for block b (Opus R4-1, Neon R4-1, Sol R3-5): reachability agrees with stored facts, the
 * stored env is sound, every parameter contains each reachable incoming contribution (closed forms equal), counted
 * loop continuation facts equal their closed forms, and every transfer is contained in the stored value.
 */
export function xaBeLeafIvChkBlk(st: unknown, b: unknown): unknown {
  const cfg = (st.get("cfg") ?? null);
  const frs = xaBeLeafIvFeasible(st, xaBeLeafIvPreds(cfg, b), null);
  const now = (al_bool((b === 0n)) || pairp(frs));
  const stored = al_bool((st.get("reach") ?? null).has(b));
  if ((al_truthy(now) && (!al_truthy(stored)))) {
    return null;
  } else if ((!al_truthy(stored))) {
    return true;
  } else {
    const env = xaBeLeafIvBlkEnv(st, b, frs);
    const senv = xaBeLeafIvEnv(st, b);
    const pe = xaBeLeafIvParamsEval(st, b, frs, senv);
    const lps = (st.get("loops") ?? null);
    const lp = ((lps.has(b) && (!((st.get("um") ?? null).has(b)))) ? (lps.get(b) ?? null) : null);
    const ents = (al_truthy(lp) ? xaBeLeafIvEnts(st, b, frs, null) : frs);
    const ps = xaAirBlkParams(xaAirVBlkAt((cfg.get("blks") ?? null), b));
    const efk = (al_truthy(nth(1n, pe)) ? (al_str(b) + ":" + al_str(head(nth(1n, pe)))) : null);
    const insts = xaAirBlkInsts(xaAirVBlkAt((cfg.get("blks") ?? null), b));
    return (
      al_truthy(xaBeLeafIvEnvSoundP(env, senv, mapKeys(senv)))
        ? (
          al_truthy(xaBeLeafIvChkParams(st, b, frs, ents, ps, 0n, nth(0n, pe)))
            ? (
              (xaBeLeafIvEfStale((st.get("ef") ?? null), b, efk) === null)
                ? (
                  al_truthy((
                    (efk === null)
                      ? true
                      : (
                        (st.get("ef") ?? null).has(efk)
                          ? xaBeLeafIvEnvEq(((st.get("ef") ?? null).get(efk) ?? null), tail(nth(1n, pe)))
                          : null
                      )
                  ))
                    ? xaBeLeafIvChkInsts(st, senv, insts, 0n, xaAirVNinsts(insts))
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

/** Check every block of the RPO. */
export function xaBeLeafIvChkAll(st: unknown, rpo: unknown): unknown {
  if ((rpo === null)) {
    return true;
  } else if (al_truthy(xaBeLeafIvChkBlk(st, head(rpo)))) {
    return xaBeLeafIvChkAll(st, tail(rpo));
  } else {
    return null;
  }
}

/** Map every key to the blocks reading any congruent name. */
export function xaBeLeafIvKuses(cfg: unknown, ks: unknown, um: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = xaBeLeafIvCkey(cfg, head(ks));
    return xaBeLeafIvKuses(cfg, tail(ks), um, mapPut(acc, k, xaAppendFast((um.get(head(ks)) ?? null), (acc.has(k) ? (acc.get(k) ?? null) : null))));
  }
}

/** Map every block to its dominator-tree children. */
export function xaBeLeafIvKids(rpo: unknown, idom: unknown, acc: unknown): unknown {
  if ((rpo === null)) {
    return acc;
  } else {
    const b = head(rpo);
    return xaBeLeafIvKids(tail(rpo), idom, (
      (b === 0n)
        ? acc
        : mapPut(acc, (idom.get(b) ?? null), cons(b, (acc.has((idom.get(b) ?? null)) ? (acc.get((idom.get(b) ?? null)) ?? null) : null)))
    ));
  }
}

/** Total block-parameter count of blks. */
export function xaBeLeafIvNparams(blks: unknown, b: unknown, nb: unknown, n: unknown): unknown {
  if ((b >= nb)) {
    return n;
  } else {
    return xaBeLeafIvNparams(blks, al_wrap((b + 1n)), nb, al_wrap((n + xaListLen(xaAirBlkParams(xaAirVBlkAt(blks, b))))));
  }
}

/**
 * One round of the Section 3.3 abstract interpretation on fn with parameter seeds `seeds` (name -> AV): the
 * reducibility gate, the deduplicated RPO worklist under the 7-transition per-SSA budget and the
 * `#blocks * (7 * #block-params + 1)` visit cap, then the checked post-fixpoint. Returns the analysis state or 'fail.
 */
export function xaBeLeafIvAnalyze(fn: unknown, seeds: unknown): unknown {
  const cfg = xaBeLeafIvCfg(fn);
  if (al_eq(cfg, sym("fail"))) {
    return sym("fail");
  } else {
    const rpo = xaBeLeafIvRpo(cfg);
    const pos = xaBeLeafIvRpoPos(rpo, 0n, new Map());
    const idom = xaBeLeafIvIdom(cfg, rpo, pos);
    if ((!(al_truthy(xaBeLeafIvReducibleP(cfg, rpo, pos, idom))))) {
      return sym("fail");
    } else {
      const nb = (cfg.get("nb") ?? null);
      const cap = al_wrap((nb * al_wrap((al_wrap((7n * xaBeLeafIvNparams((cfg.get("blks") ?? null), 0n, nb, 0n))) + 1n))));
      const st0 = xaBeLeafIvPuts(new Map(), [
        "cfg",
        cfg,
        "rpo",
        rpo,
        "pos",
        pos,
        "idom",
        idom,
        "seeds",
        seeds,
        "loops",
        xaBeLeafIvLoops(cfg, rpo, idom, new Map()),
        "um",
        new Map(),
        "kuses",
        xaBeLeafIvKuses(cfg, mapKeys((cfg.get("uses") ?? null)), (cfg.get("uses") ?? null), new Map()),
        "kids",
        xaBeLeafIvKids(rpo, idom, new Map()),
        "vals",
        new Map(),
        "bc",
        new Map(),
        "env",
        new Map(),
        "reach",
        new Map(),
        "grow",
        new Map(),
        "vis",
        new Map(),
        "ef",
        new Map()
      ]);
      const st1 = xaBeLeafIvWl(st0, [0n], cap);
      if ((al_eq(st1, sym("fail")) || (!(al_truthy(xaBeLeafIvChkAll(st1, rpo)))))) {
        return sym("fail");
      } else {
        return st1;
      }
    }
  }
}

/** True when block b is reachable in analysis state st. */
export function xaBeLeafIvReachedP(st: unknown, b: unknown): unknown {
  return al_bool((st.get("reach") ?? null).has(b));
}

/**
 * Proven branch decision of reachable block b ('true / 'false / nil): an infeasible or rule (f) 'bot edge is never
 * taken.
 */
export function xaBeLeafIvDecision(st: unknown, b: unknown): unknown {
  if (al_truthy(xaBeLeafIvReachedP(st, b))) {
    return nth(0n, xaBeLeafIvBrInfo(st, b));
  } else {
    return null;
  }
}

/** Block index of block name nm in analysis state st, or nil. */
export function xaBeLeafIvBidx(st: unknown, nm: unknown): unknown {
  const bi = ((st.get("cfg") ?? null).get("bidx") ?? null);
  if (bi.has(nm)) {
    return (bi.get(nm) ?? null);
  } else {
    return null;
  }
}

