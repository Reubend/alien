// [Alien pure view (ts) | 247 fns, 0 structs | 0 effectful]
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
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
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

/** Returns true if form x is a proper list of exact length n. */
export function xaAirRtSFormP(x: unknown, n: unknown): unknown {
  return (pairp(x) ? (al_truthy(xaAirProperListP(x)) ? al_bool((xaListLen(x) === n)) : null) : null);
}

/** Validates a typed Alien-S identifier symbol, rejecting empty, nil/t, and reserved xa-s- names. */
export function xaAirRtSName(x: unknown): unknown {
  if ((symbolp(x) && (!(x === null)) && (!(al_eq(x, true))))) {
    const s = symbolToString(x);
    if ((al_len(s) === 0n)) {
      throw new Error("Alien-S: empty identifier");
    } else if (((al_len(s) >= 5n) && al_equal(al_sub(s, 0n, 5n), "xa-s-"))) {
      throw new Error("Alien-S: names beginning with xa-s- are reserved");
    } else {
      return s;
    }
  } else {
    throw new Error("Alien-S: expected an identifier");
  }
}

/** Looks up an identifier in the typed Alien-S lexical environment or fails on unbound names. */
export function xaAirRtSBinding(x: unknown, env: unknown): unknown {
  const nm = xaAirRtSName(x);
  const entry = xaSbGet(nm, env);
  if ((entry === null)) {
    throw new Error(("Alien-S: unbound name " + nm));
  } else {
    return tail(entry);
  }
}

/** Resolves a borrowed byte-slice parameter binding, rejecting scalar i64 locals. */
export function xaAirRtSSlice(x: unknown, env: unknown): unknown {
  const b = xaAirRtSBinding(x, env);
  if (pairp(b)) {
    return b;
  } else {
    throw new Error("Alien-S: expected a (slice u8) parameter");
  }
}

/** Resolve a writable (slice u8 mut) parameter binding, rejecting read-only slices and scalars. */
export function xaAirRtSMutSlice(x: unknown, env: unknown): unknown {
  const b = xaAirRtSBinding(x, env);
  if ((pairp(b) && al_truthy(nth(2n, b)))) {
    return b;
  } else {
    throw new Error("Alien-S: put! requires a (slice u8 mut) parameter");
  }
}

/** Parses typed Alien-S parameters into the lexical env, flattened 64-bit ABI params, and hoisted ptr binds. */
export function xaAirRtSParams(ps: unknown, env: unknown, abiRev: unknown, ptrRev: unknown): unknown {
  if ((ps === null)) {
    return [env, reverse(abiRev), reverse(ptrRev)];
  } else {
    const p = head(ps);
    const valid = (
      al_truthy(xaAirRtSFormP(p, 2n))
        ? true
        : (() => { throw new Error("Alien-S: expected (name type) parameter"); })()
    );
    const nm = xaAirRtSName(head(p));
    const ty = nth(1n, p);
    if ((!(xaSbGet(nm, env) === null))) {
      throw new Error(("Alien-S: duplicate parameter " + nm));
    } else if (al_eq(ty, sym("i64"))) {
      return xaAirRtSParams(tail(ps), xaSbPut(nm, sym("i64"), env), cons(p, abiRev), ptrRev);
    } else if ((al_equal(ty, [sym("slice"), sym("u8")]) || al_equal(ty, [sym("slice"), sym("u8"), sym("mut")]))) {
      const base = stringToSymbol(("xa-s-base-" + nm));
      const len_2 = stringToSymbol(("xa-s-len-" + nm));
      const ptr = stringToSymbol(("xa-s-ptr-" + nm));
      const mut = al_equal(ty, [sym("slice"), sym("u8"), sym("mut")]);
      return xaAirRtSParams(tail(ps), xaSbPut(nm, [ptr, len_2, mut, base], env), cons([len_2, sym("i64")], cons([base, sym("i64")], abiRev)), cons([ptr, sym("ptr"), [sym("i64->ptr"), base]], ptrRev));
    } else {
      throw new Error("Alien-S: expected i64, (slice u8), or (slice u8 mut) parameter");
    }
  }
}

/** Atom naming the constant zero in bounds facts. */
export function xaAirRtSZero(): unknown {
  return "xa-s-zero";
}

/** Returns true if k is an integer with |k| < 2^31, the only constants bounds facts carry. */
export function xaAirRtSSmallP(k: unknown): unknown {
  return (
    numberp(k) &&
    (al_bool((!f64p(k))) && (al_bool((k >= -2147483648n)) && al_bool((k <= 2147483647n))))
  );
}

/** Records the tightest fact per pair. Bounds relative to zero may describe the entire signed range. */
export function xaAirRtSFactAdd(fs: unknown, a: unknown, b: unknown, c: unknown): unknown {
  if ((!(al_truthy(xaAirRtSSmallP(c)) ||
    ((al_equal(a, xaAirRtSZero()) || al_equal(b, xaAirRtSZero())) &&
      (c >= -9223372036854775808n) &&
      (c <= 9223372036854775808n))))) {
    return fs;
  } else if ((al_equal(a, b) && (c >= 0n))) {
    return fs;
  } else {
    return xaAirRtSFactAddLoop(fs, fs, a, b, c, null);
  }
}

/** Scans for an existing (a b c') fact: keeps fs when c' <= c, replaces it when c is tighter, else prepends. */
export function xaAirRtSFactAddLoop(fs: unknown, xs: unknown, a: unknown, b: unknown, c: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons([a, b, c], fs);
  } else if ((al_equal(nth(0n, head(xs)), a) && al_equal(nth(1n, head(xs)), b))) {
    if ((nth(2n, head(xs)) <= c)) {
      return fs;
    } else {
      return xaRevPrepend(acc, cons([a, b, c], tail(xs)));
    }
  } else {
    return xaAirRtSFactAddLoop(fs, tail(xs), a, b, c, cons(head(xs), acc));
  }
}

/** Records every fact of xs into fs. */
export function xaAirRtSFactAddAll(fs: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return fs;
  } else {
    return xaAirRtSFactAddAll(xaAirRtSFactAdd(fs, nth(0n, head(xs)), nth(1n, head(xs)), nth(2n, head(xs))), tail(xs));
  }
}

/** One Bellman-Ford pass: each fact (a b c) relaxes edge b -> a with weight c; returns (changed . dist). */
export function xaAirRtSRelax(cs: unknown, dist: unknown, changed: unknown): unknown {
  if ((cs === null)) {
    return cons(changed, dist);
  } else {
    const c = head(cs);
    const db = xaSbGetVal(nth(1n, c), dist);
    if ((db === null)) {
      return xaAirRtSRelax(tail(cs), dist, changed);
    } else {
      const nd = (db + nth(2n, c));
      const da = xaSbGetVal(nth(0n, c), dist);
      if (((da === null) || (nd < da))) {
        return xaAirRtSRelax(tail(cs), xaSbPut(nth(0n, c), nd, dist), true);
      } else {
        return xaAirRtSRelax(tail(cs), dist, changed);
      }
    }
  }
}

/** Repeats relaxation passes until stable; returns nil if a pass still changes after the bound (contradictory facts). */
export function xaAirRtSDistsLoop(fs: unknown, dist: unknown, rounds: unknown): unknown {
  const r = xaAirRtSRelax(fs, dist, null);
  if ((head(r) === null)) {
    return tail(r);
  } else if ((rounds <= 0n)) {
    return null;
  } else {
    return xaAirRtSDistsLoop(fs, tail(r), al_wrap((rounds - 1n)));
  }
}

/** Maps each atom x reachable from src to the tightest c with x - src <= c, or nil when the facts contradict. */
export function xaAirRtSDists(fs: unknown, src: unknown): unknown {
  return xaAirRtSDistsLoop(fs, xaSbPut(src, 0n, new Map()), xaListLen(fs));
}

/** Returns the tightest derivable c with a - b <= c, or nil when unbounded or contradictory. */
export function xaAirRtSBound(fs: unknown, a: unknown, b: unknown): unknown {
  if (al_equal(a, b)) {
    return 0n;
  } else {
    const d = xaAirRtSDists(fs, b);
    if ((d === null)) {
      return null;
    } else {
      return xaSbGetVal(a, d);
    }
  }
}

/** Returns true if fs holds a direct fact (a b c') with c' <= c (the common one-step case, no path search). */
export function xaAirRtSDirectP(fs: unknown, a: unknown, b: unknown, c: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if ((al_equal(nth(0n, head(fs)), a) && al_equal(nth(1n, head(fs)), b) && (nth(2n, head(fs)) <= c))) {
    return true;
  } else {
    return xaAirRtSDirectP(tail(fs), a, b, c);
  }
}

/** Returns true if a - b <= c follows from fs. */
export function xaAirRtSProve(fs: unknown, a: unknown, b: unknown, c: unknown): unknown {
  if (al_truthy(xaAirRtSDirectP(fs, a, b, c))) {
    return true;
  } else {
    const k = xaAirRtSBound(fs, a, b);
    return (al_bool((!(k === null))) && al_bool((k <= c)));
  }
}

/** Reverses every fact edge, so distances from x give bounds of x - y instead of y - x. */
export function xaAirRtSRev(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return acc;
  } else {
    return xaAirRtSRev(tail(fs), cons([nth(1n, head(fs)), nth(0n, head(fs)), nth(2n, head(fs))], acc));
  }
}

/** Collects the distinct atoms mentioned by fs onto acc. */
export function xaAirRtSAtoms(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return acc;
  } else {
    const a = nth(0n, head(fs));
    const b = nth(1n, head(fs));
    const acc1 = (al_truthy(xaAirRtInListP(a, acc)) ? acc : cons(a, acc));
    return xaAirRtSAtoms(tail(fs), (al_truthy(xaAirRtInListP(b, acc1)) ? acc1 : cons(b, acc1)));
  }
}

/** Adds edge (atom src 0) for every atom, giving one source that reaches the whole fact graph. */
export function xaAirRtSSrcEdges(atoms: unknown, src: unknown, acc: unknown): unknown {
  if ((atoms === null)) {
    return acc;
  } else {
    return xaAirRtSSrcEdges(tail(atoms), src, cons([head(atoms), src, 0n], acc));
  }
}

/** Returns true unless fs is contradictory (a negative cycle, i.e. an unreachable program point). */
export function xaAirRtSFeasibleP(fs: unknown): unknown {
  return al_bool((!(xaAirRtSDists(xaAirRtSSrcEdges(xaAirRtSAtoms(fs, null), "xa-s-src", fs), "xa-s-src") === null)));
}

/**
 * Splits fs around atom x into (ins outs rest): ins are (u x c) facts and outs are (x v c) facts. A self-loop
 * (x x c) (c < 0: contradictory facts, an unreachable point) moves to rest as (zero zero c), keeping the
 * contradiction without mentioning x.
 */
export function xaAirRtSSplit(fs: unknown, x: unknown, ins: unknown, outs: unknown, rest: unknown): unknown {
  if ((fs === null)) {
    return [ins, outs, rest];
  } else if ((al_equal(nth(0n, head(fs)), x) && al_equal(nth(1n, head(fs)), x))) {
    return xaAirRtSSplit(tail(fs), x, ins, outs, cons([xaAirRtSZero(), xaAirRtSZero(), nth(2n, head(fs))], rest));
  } else if (al_equal(nth(1n, head(fs)), x)) {
    return xaAirRtSSplit(tail(fs), x, cons(head(fs), ins), outs, rest);
  } else if (al_equal(nth(0n, head(fs)), x)) {
    return xaAirRtSSplit(tail(fs), x, ins, cons(head(fs), outs), rest);
  } else {
    return xaAirRtSSplit(tail(fs), x, ins, outs, cons(head(fs), rest));
  }
}

/** Combines one (u x c1) fact with every (x v c2) fact into u - v <= c1 + c2. */
export function xaAirRtSElimPair(in_: unknown, outs: unknown, fs: unknown): unknown {
  if ((outs === null)) {
    return fs;
  } else {
    return xaAirRtSElimPair(in_, tail(outs), xaAirRtSFactAdd(fs, nth(0n, in_), nth(1n, head(outs)), (nth(2n, in_) + nth(2n, head(outs)))));
  }
}

/** Combines every (u x c1) fact with every (x v c2) fact. */
export function xaAirRtSElimIns(ins: unknown, outs: unknown, fs: unknown): unknown {
  if ((ins === null)) {
    return fs;
  } else {
    return xaAirRtSElimIns(tail(ins), outs, xaAirRtSElimPair(head(ins), outs, fs));
  }
}

/** True when string s[i..end-1] consists of one or more ASCII digits. */
export function xaAirRtSDigitsP(s: unknown, i: unknown, end: unknown): unknown {
  if ((i >= end)) {
    return true;
  } else {
    const c = al_at(s, i);
    if (((c >= 48n) && (c <= 57n))) {
      return xaAirRtSDigitsP(s, al_wrap((i + 1n)), end);
    } else {
      return null;
    }
  }
}

/** True when atom a is a derived `xa-s-sar-<k>-<len-nm>` atom for slice length atom `len-nm`. */
export function xaAirRtSSarOfLenP(a: unknown, lenNm: unknown): unknown {
  const slen = (1n + al_len(lenNm));
  const alen = al_len(a);
  return (
    (alen > (9n + slen))
      ? (
        al_equal(al_sub(a, 0n, 9n), "xa-s-sar-")
          ? (
            al_equal(al_sub(a, (alen - slen), alen), ("-" + lenNm))
              ? xaAirRtSDigitsP(a, 9n, (alen - slen))
              : null
          )
          : null
      )
      : null
  );
}

/** Collects all derived `xa-s-sar-<k>-<len-nm>` atoms present in `atoms`. */
export function xaAirRtSSarAtomsFor(atoms: unknown, lenNm: unknown, acc: unknown): unknown {
  if ((atoms === null)) {
    return acc;
  } else {
    const a = head(atoms);
    return xaAirRtSSarAtomsFor(tail(atoms), lenNm, (al_truthy(xaAirRtSSarOfLenP(a, lenNm)) ? cons(a, acc) : acc));
  }
}

/** Forgets a single atom x while keeping every implied fact between other atoms (Fourier-Motzkin elimination). */
export function xaAirRtSElimOne(fs: unknown, x: unknown): unknown {
  const sp = xaAirRtSSplit(fs, x, null, null, null);
  return xaAirRtSElimIns(nth(0n, sp), nth(1n, sp), nth(2n, sp));
}

/** Eliminates each atom in xs using single-atom Fourier-Motzkin elimination. */
export function xaAirRtSElimOnes(fs: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return fs;
  } else {
    return xaAirRtSElimOnes(xaAirRtSElimOne(fs, head(xs)), tail(xs));
  }
}

/** Forgets derived MMIO base-alignment atoms (`xa-s-al4-<len-nm>`, `xa-s-al8-<len-nm>`) for slice length `len-nm`. */
export function xaAirRtSElimMmioAlign(fs: unknown, lenNm: unknown): unknown {
  return xaAirRtSElimOnes(fs, [("xa-s-al4-" + lenNm), ("xa-s-al8-" + lenNm)]);
}

/** Forgets atom x (and any derived `xa-s-sar-*-<x>` and MMIO-alignment atoms when x is a slice length), keeping implied facts. */
export function xaAirRtSElim(fs: unknown, x: unknown): unknown {
  const fs1 = xaAirRtSElimOne(fs, x);
  if (((al_len(x) >= 9n) && al_equal(al_sub(x, 0n, 9n), "xa-s-len-"))) {
    return xaAirRtSElimMmioAlign(xaAirRtSElimOnes(fs1, xaAirRtSSarAtomsFor(xaAirRtSAtoms(fs1, null), x, null)), x);
  } else {
    return fs1;
  }
}

/** Eliminates every atom named in xs. */
export function xaAirRtSElimAll(fs: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return fs;
  } else {
    return xaAirRtSElimAll(xaAirRtSElim(fs, head(xs)), tail(xs));
  }
}

/**
 * Rewrites facts for x := x + k: (x b c) becomes (x b c+k) and (a x c) becomes (a x c-k); a self-loop
 * (x x c) is unchanged by the shift.
 */
export function xaAirRtSShift(fs: unknown, x: unknown, k: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return acc;
  } else {
    const f = head(fs);
    const a = nth(0n, f);
    const b = nth(1n, f);
    const c = nth(2n, f);
    return xaAirRtSShift(tail(fs), x, k, ((al_equal(a, x) && al_equal(b, x)) ? xaAirRtSFactAdd(acc, a, b, c) : (al_equal(a, x) ? xaAirRtSFactAdd(acc, a, b, (c + k)) : (al_equal(b, x) ? xaAirRtSFactAdd(acc, a, b, (c - k)) : xaAirRtSFactAdd(acc, a, b, c)))));
  }
}

/** Returns the larger of two bounds. */
export function xaAirRtSMax(a: unknown, b: unknown): unknown {
  if ((a > b)) {
    return a;
  } else {
    return b;
  }
}

/** Adds the join of both paths' bounds of each a - src (a in atoms) to acc. */
export function xaAirRtSJoinDst(atoms: unknown, src: unknown, d1: unknown, d2: unknown, acc: unknown): unknown {
  if ((atoms === null)) {
    return acc;
  } else {
    const a = head(atoms);
    const e1 = (((d1 === null) || al_equal(a, src)) ? null : xaSbGetVal(a, d1));
    const e2 = (((d2 === null) || al_equal(a, src)) ? null : xaSbGetVal(a, d2));
    return xaAirRtSJoinDst(tail(atoms), src, d1, d2, (((e1 === null) || (e2 === null)) ? acc : xaAirRtSFactAdd(acc, a, src, xaAirRtSMax(e1, e2))));
  }
}

/** Adds joined bounds for every source atom in srcs. */
export function xaAirRtSJoinSrc(srcs: unknown, atoms: unknown, f1: unknown, f2: unknown, acc: unknown): unknown {
  if ((srcs === null)) {
    return acc;
  } else {
    const b = head(srcs);
    return xaAirRtSJoinSrc(tail(srcs), atoms, f1, f2, xaAirRtSJoinDst(atoms, b, xaAirRtSDists(f1, b), xaAirRtSDists(f2, b), acc));
  }
}

/** Keeps the atoms of xs that also occur in ys. */
export function xaAirRtSCommon(xs: unknown, ys: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else if (al_truthy(xaAirRtInListP(head(xs), ys))) {
    return xaAirRtSCommon(tail(xs), ys, cons(head(xs), acc));
  } else {
    return xaAirRtSCommon(tail(xs), ys, acc);
  }
}

/**
 * Facts holding after either of two paths: every bound derivable on both, at the weaker constant
 * (only atoms mentioned on both paths can be bounded on both; a contradictory path contributes nothing).
 */
export function xaAirRtSJoin(f1: unknown, f2: unknown): unknown {
  if (al_equal(f1, f2)) {
    return f1;
  } else if ((!al_truthy(xaAirRtSFeasibleP(f1)))) {
    return f2;
  } else if ((!al_truthy(xaAirRtSFeasibleP(f2)))) {
    return f1;
  } else {
    const atoms = xaAirRtSCommon(xaAirRtSAtoms(f1, null), xaAirRtSAtoms(f2, null), null);
    return xaAirRtSJoinSrc(atoms, atoms, f1, f2, null);
  }
}

/** Joins a list of break-point fact sets into fs. */
export function xaAirRtSJoinAll(fss: unknown, fs: unknown): unknown {
  if ((fss === null)) {
    return fs;
  } else {
    return xaAirRtSJoinAll(tail(fss), xaAirRtSJoin(head(fss), fs));
  }
}

/** Returns true if the source expression x mentions any symbol in names. */
export function xaAirRtSMentionsP(stk: unknown, names: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if (symbolp(head(stk))) {
    if (al_truthy(xaAirRtInListP(head(stk), names))) {
      return true;
    } else {
      return xaAirRtSMentionsP(tail(stk), names);
    }
  } else if (pairp(head(stk))) {
    return xaAirRtSMentionsP(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), names);
  } else {
    return xaAirRtSMentionsP(tail(stk), names);
  }
}

/** Collects the names assigned by set! anywhere in a statement worklist (conservatively ignoring shadowing). */
export function xaAirRtSAssigned(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if ((!pairp(head(stk)))) {
    return xaAirRtSAssigned(tail(stk), acc);
  } else if ((al_eq(head(head(stk)), sym("set!")) && pairp(tail(head(stk))) && symbolp(nth(1n, head(stk))))) {
    const nm = symbolToString(nth(1n, head(stk)));
    return xaAirRtSAssigned(tail(stk), (al_truthy(xaAirRtInListP(nm, acc)) ? acc : cons(nm, acc)));
  } else {
    return xaAirRtSAssigned(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), acc);
  }
}

/**
 * Returns true if atom p plus constant k stays in i64 range: some fact bounds p away from the end k moves toward.
 * Against zero the bound itself must leave room (k > 0: p <= e needs e <= INT64_MAX - k; k < 0: p >= -e needs
 * e <= 2^63 + k); against another atom y (itself in i64 range) it must keep a margin of |k|.
 */
export function xaAirRtSRoomP(fs: unknown, p: unknown, k: unknown): unknown {
  if ((al_equal(p, xaAirRtSZero()) || (k === 0n))) {
    return true;
  } else if (((al_len(p) >= 9n) && al_equal(al_sub(p, 0n, 9n), "xa-s-sar-") && al_truthy(xaAirRtSSmallP(k)))) {
    return true;
  } else if ((k > 0n)) {
    return xaAirRtSRoomKeys(xaAirRtSAtoms(fs, null), xaAirRtSDists(xaAirRtSRev(fs, null), p), p, (0n - k), (9223372036854775807n - k));
  } else {
    return xaAirRtSRoomKeys(xaAirRtSAtoms(fs, null), xaAirRtSDists(fs, p), p, k, (9223372036854775808n + k));
  }
}

/** Scans atoms ks for zero bounded by at most zcap in distance map d, or another non-p atom bounded by at most lim. */
export function xaAirRtSRoomKeys(ks: unknown, d: unknown, p: unknown, lim: unknown, zcap: unknown): unknown {
  if (((ks === null) || (d === null))) {
    return null;
  } else {
    const e = (al_equal(head(ks), p) ? null : xaSbGetVal(head(ks), d));
    if ((e === null)) {
      return xaAirRtSRoomKeys(tail(ks), d, p, lim, zcap);
    } else if (al_equal(head(ks), xaAirRtSZero())) {
      if ((e <= zcap)) {
        return true;
      } else {
        return xaAirRtSRoomKeys(tail(ks), d, p, lim, zcap);
      }
    } else if ((e <= lim)) {
      return true;
    } else {
      return xaAirRtSRoomKeys(tail(ks), d, p, lim, zcap);
    }
  }
}

/** Collects the symbols occurring anywhere in the forms of worklist stk onto acc. */
export function xaAirRtSSyms(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if (symbolp(head(stk))) {
    return xaAirRtSSyms(tail(stk), (
      ((head(stk) === null) || al_truthy(xaAirRtInListP(head(stk), acc)))
        ? acc
        : cons(head(stk), acc)
    ));
  } else if (pairp(head(stk))) {
    return xaAirRtSSyms(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), acc);
  } else {
    return xaAirRtSSyms(tail(stk), acc);
  }
}

/**
 * Collects the symbols of the forms in stk that can carry an index-relevant value onto acc: subforms headed by
 * slice/field loads yield loaded data, so neither their slice nor their index symbols count.
 */
export function xaAirRtSFlowSyms(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if (symbolp(head(stk))) {
    return xaAirRtSFlowSyms(tail(stk), (
      ((head(stk) === null) || al_truthy(xaAirRtInListP(head(stk), acc)))
        ? acc
        : cons(head(stk), acc)
    ));
  } else if ((pairp(head(stk)) &&
    al_truthy(xaAirRtInListP(
      head(head(stk)),
      [
        sym("at"),
        sym("at-unchecked"),
        sym("load-u16"),
        sym("load-u32"),
        sym("load-u64"),
        sym("field-get")
      ]
    )))) {
    return xaAirRtSFlowSyms(tail(stk), acc);
  } else if (pairp(head(stk))) {
    return xaAirRtSFlowSyms(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), acc);
  } else {
    return xaAirRtSFlowSyms(tail(stk), acc);
  }
}

/** Collects locals and slice lengths that can affect an index through a linear alias or a bounded ALU op. */
export function xaAirRtSValueSyms(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    if (symbolp(x)) {
      return xaAirRtSValueSyms(tail(stk), (((x === null) || al_truthy(xaAirRtInListP(x, acc))) ? acc : cons(x, acc)));
    } else if ((al_truthy(xaAirRtSFormP(x, 2n)) && al_eq(head(x), sym("len")))) {
      return xaAirRtSValueSyms(cons(nth(1n, x), tail(stk)), acc);
    } else if ((al_truthy(xaAirRtSFormP(x, 3n)) &&
      al_truthy(xaAirRtInListP(
        head(x),
        [sym("+"), sym("-"), sym("*"), sym("bit-and"), sym("shr"), sym("shl"), sym("sar")]
      )))) {
      return xaAirRtSValueSyms(cons(nth(1n, x), cons(nth(2n, x), tail(stk))), acc);
    } else if ((al_truthy(xaAirRtSFormP(x, 4n)) && al_eq(head(x), sym("if")))) {
      return xaAirRtSValueSyms(cons(nth(2n, x), cons(nth(3n, x), tail(stk))), acc);
    } else {
      return xaAirRtSValueSyms(tail(stk), acc);
    }
  }
}

/** Adds the symbols of xs missing from rel; returns (changed . rel). */
export function xaAirRtSRelAdd(xs: unknown, rel: unknown, changed: unknown): unknown {
  if ((xs === null)) {
    return cons(changed, rel);
  } else if (al_truthy(xaAirRtInListP(head(xs), rel))) {
    return xaAirRtSRelAdd(tail(xs), rel, changed);
  } else {
    return xaAirRtSRelAdd(tail(xs), cons(head(xs), rel), true);
  }
}

/** Returns true if any symbol of xs is in rel. */
export function xaAirRtSRelAnyP(xs: unknown, rel: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(xaAirRtInListP(head(xs), rel))) {
    return true;
  } else {
    return xaAirRtSRelAnyP(tail(xs), rel);
  }
}

/**
 * Relevance flows both ways across one assignment or binding of name x to e: a relevant x makes the symbols
 * e may alias relevant, and a relevant one of them makes x relevant (x may alias it). Returns (changed . rel).
 */
export function xaAirRtSRelFlow(x: unknown, e: unknown, rel: unknown, changed: unknown): unknown {
  const xs = xaAirRtSValueSyms([e], null);
  if (al_truthy(xaAirRtInListP(x, rel))) {
    return xaAirRtSRelAdd(xs, rel, changed);
  } else if (al_truthy(xaAirRtSRelAnyP(xs, rel))) {
    return xaAirRtSRelAdd([x], rel, changed);
  } else {
    return cons(changed, rel);
  }
}

/** Applies the relevance flow rule to every (name i64 init) binding of a let/let* list. */
export function xaAirRtSRelBinds(bs: unknown, rel: unknown, changed: unknown): unknown {
  if ((!pairp(bs))) {
    return cons(changed, rel);
  } else if ((al_truthy(xaAirRtSFormP(head(bs), 3n)) && symbolp(head(head(bs))))) {
    const r = xaAirRtSRelFlow(head(head(bs)), nth(2n, head(bs)), rel, changed);
    return xaAirRtSRelBinds(tail(bs), tail(r), head(r));
  } else {
    return xaAirRtSRelBinds(tail(bs), rel, changed);
  }
}

/** Returns `(list v)` if `while` form `f` has a constant-bound `(while (<|<= v HI) ... (set! v (+ v STEP)))` shape. */
// local
function xaAirRtSConstLoopVar(f: unknown): unknown {
  const c = nth(1n, f);
  const body = tail(tail(f));
  if ((al_truthy(xaAirRtSFormP(c, 3n)) &&
    (al_eq(head(c), sym("<")) || al_eq(head(c), sym("<="))) &&
    symbolp(nth(1n, c)) &&
    pairp(body) &&
    pairp(tail(body)) &&
    al_truthy((() => {
      const hi = nth(2n, c);
      return (
        (numberp(hi) && al_bool((!f64p(hi)))) ||
        (pairp(hi) && (al_eq(head(hi), sym("sizeof")) || al_eq(head(hi), sym("offsetof"))))
      );
    })()))) {
    const v = nth(1n, c);
    const last = tail(xaAirRtSSplitLast(body, null));
    if ((al_truthy(xaAirRtSFormP(last, 3n)) &&
      al_eq(head(last), sym("set!")) &&
      al_eq(nth(1n, last), v) &&
      al_truthy(xaAirRtSFormP(nth(2n, last), 3n)) &&
      al_eq(head(nth(2n, last)), sym("+")) &&
      al_eq(nth(1n, nth(2n, last)), v) &&
      numberp(nth(2n, nth(2n, last))) &&
      (!(f64p(nth(2n, nth(2n, last))))) &&
      (nth(2n, nth(2n, last)) >= 1n))) {
      return [v];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * One relevance pass over a worklist of source forms: index operands of slice/field loads and stores are relevant;
 * relevance flows both ways across assignments and bindings and to every symbol of a comparison that mentions a
 * relevant one, plus counters of constant-bound loops eligible for unrolling. Returns (changed . rel).
 */
export function xaAirRtSRelPass(stk: unknown, rel: unknown, changed: unknown): unknown {
  if ((stk === null)) {
    return cons(changed, rel);
  } else {
    const f = head(stk);
    if ((!(pairp(f) && al_truthy(xaAirProperListP(f))))) {
      return xaAirRtSRelPass(tail(stk), rel, changed);
    } else {
      const op = head(f);
      const n = xaListLen(f);
      const r = ((al_truthy(xaAirRtInListP(
          op,
          [
            sym("at"),
            sym("load-u16"),
            sym("load-u32"),
            sym("load-u64"),
            sym("put!"),
            sym("put-u16!"),
            sym("put-u32!"),
            sym("put-u64!"),
            sym("mmio-load-u8"),
            sym("mmio-load-u16"),
            sym("mmio-load-u32"),
            sym("mmio-load-u64"),
            sym("mmio-put-u8!"),
            sym("mmio-put-u16!"),
            sym("mmio-put-u32!"),
            sym("mmio-put-u64!"),
            sym("atomic-load-acq-u64"),
            sym("atomic-store-rel-u64!"),
            sym("atomic-cas-u64!"),
            sym("atomic-xadd-u64!")
          ]
        )) &&
        (n >= 3n)) ? xaAirRtSRelAdd(xaAirRtSSyms([nth(2n, f)], null), rel, changed) : (((al_eq(op, sym("field-get")) || al_eq(op, sym("field-put!"))) && (n >= 5n)) ? xaAirRtSRelAdd(xaAirRtSSyms([nth(4n, f)], null), rel, changed) : ((al_eq(op, sym("set!")) && (n === 3n) && symbolp(nth(1n, f))) ? xaAirRtSRelFlow(nth(1n, f), nth(2n, f), rel, changed) : (((al_eq(op, sym("let")) || al_eq(op, sym("let*"))) && (n >= 2n)) ? xaAirRtSRelBinds(nth(1n, f), rel, changed) : ((al_eq(op, sym("while")) && (n >= 3n)) ? (() => {
        const cv = xaAirRtSConstLoopVar(f);
        if ((cv === null)) {
          return cons(changed, rel);
        } else {
          return xaAirRtSRelAdd(cv, rel, changed);
        }
      })() : (((n === 3n) &&
        al_truthy(xaAirRtInListP(
          op,
          [
            sym("<"),
            sym("<="),
            sym(">"),
            sym(">="),
            sym("="),
            sym("!="),
            sym("u<"),
            sym("u<="),
            sym("u>"),
            sym("u>=")
          ]
        ))) ? (() => {
        const xs = xaAirRtSFlowSyms(tail(f), null);
        if (al_truthy(xaAirRtSRelAnyP(xs, rel))) {
          return xaAirRtSRelAdd(xs, rel, changed);
        } else {
          return cons(changed, rel);
        }
      })() : cons(changed, rel)))))));
      return xaAirRtSRelPass(xaAppendFast((pairp(op) ? f : tail(f)), tail(stk)), tail(r), head(r));
    }
  }
}

/** Repeats relevance passes over the body until no symbol is added. */
export function xaAirRtSRelFix(body: unknown, rel: unknown): unknown {
  const r = xaAirRtSRelPass(body, rel, null);
  if (al_truthy(head(r))) {
    return xaAirRtSRelFix(body, tail(r));
  } else {
    return tail(r);
  }
}

/**
 * Map of locals that can matter to a bounds proof (by name, flow-insensitively), seeded with the slice
 * parameter names so locals tied to a length count; facts about other locals are never recorded, which keeps
 * the fact graph small and only ever loses precision.
 */
export function xaAirRtSRelevant(body: unknown, seeds: unknown): unknown {
  return xaAirRtSRelMap(xaAirRtSRelFix(body, seeds), new Map());
}

/** Symbols of the slice parameters in a typed parameter list (the relevance seeds). */
export function xaAirRtSSliceSyms(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return acc;
  } else if ((al_truthy(xaAirRtSFormP(head(ps), 2n)) && pairp(nth(1n, head(ps))) && symbolp(head(head(ps))))) {
    return xaAirRtSSliceSyms(tail(ps), cons(head(head(ps)), acc));
  } else {
    return xaAirRtSSliceSyms(tail(ps), acc);
  }
}

/** Converts a symbol list into a name-string set. */
export function xaAirRtSRelMap(syms: unknown, m: unknown): unknown {
  if ((syms === null)) {
    return m;
  } else {
    return xaAirRtSRelMap(tail(syms), xaSbPut(symbolToString(head(syms)), true, m));
  }
}

/** Returns true if fact atom a may carry facts: zero, slice lengths, sar-scaled lengths, and relevant locals. */
export function xaAirRtSRelP(a: unknown, env: unknown): unknown {
  const rel = xaSbGetVal("xa-s-rel", env);
  return (
    (rel === null)
      ? true
      : (
        al_equal(a, xaAirRtSZero())
          ? true
          : (
            ((al_len(a) >= 9n) && al_equal(al_sub(a, 0n, 9n), "xa-s-len-"))
              ? true
              : (((al_len(a) >= 9n) && al_equal(al_sub(a, 0n, 9n), "xa-s-sar-")) ? true : xaSbHasP(a, rel))
          )
      )
  );
}

/** Returns k when x is an integer literal usable as a bounds-fact constant (|k| < 2^31), else nil. */
export function xaAirRtSSmallLit(x: unknown): unknown {
  if ((numberp(x) && (!f64p(x)) && al_truthy(xaAirRtSSmallP(x)))) {
    return x;
  } else {
    return null;
  }
}

/** Resolves a compile-time `(sizeof S)` or `(offsetof S f)` constant against env's struct-layout table, or nil. */
export function xaAirRtSConstForm(x: unknown, env: unknown): unknown {
  const stbl = xaSbGetVal("xa-s-structs", env);
  if (((stbl === null) || (!pairp(x)))) {
    return null;
  } else if ((al_truthy(xaAirRtSFormP(x, 2n)) && al_eq(head(x), sym("sizeof")) && symbolp(nth(1n, x)))) {
    const se = xaSbGet(symbolToString(nth(1n, x)), stbl);
    if ((se === null)) {
      return null;
    } else {
      return nth(0n, tail(se));
    }
  } else if ((al_truthy(xaAirRtSFormP(x, 3n)) &&
    al_eq(head(x), sym("offsetof")) &&
    symbolp(nth(1n, x)) &&
    symbolp(nth(2n, x)))) {
    const se = xaSbGet(symbolToString(nth(1n, x)), stbl);
    if ((se === null)) {
      return null;
    } else {
      const fe = xaSbGet(symbolToString(nth(2n, x)), nth(2n, tail(se)));
      if ((fe === null)) {
        return null;
      } else {
        return nth(0n, tail(fe));
      }
    }
  } else {
    return null;
  }
}

/** Returns k when x is an integer literal or struct sizeof/offsetof constant with |k| < 2^31, else nil. */
export function xaAirRtSSmallLitEnv(x: unknown, env: unknown): unknown {
  const k = xaAirRtSSmallLit(x);
  if ((!(k === null))) {
    return k;
  } else {
    const ck = xaAirRtSConstForm(x, env);
    if (((!(ck === null)) && al_truthy(xaAirRtSSmallP(ck)))) {
      return ck;
    } else {
      return null;
    }
  }
}

/** Canonical fact atom name for `(sar (len s) k)` given shift k and slice length atom `len-nm`. */
export function xaAirRtSSarAtom(k: unknown, lenNm: unknown): unknown {
  return ("xa-s-sar-" + (numberToString(k) + ("-" + lenNm)));
}

/** Resolves the innermost term of a constant chain: an i64 local, `(len s)`, `(sar (len s) k)`, or a literal/const. */
export function xaAirRtSLinAtom(x: unknown, env: unknown): unknown {
  const k = xaAirRtSSmallLitEnv(x, env);
  if ((!(k === null))) {
    return cons(xaAirRtSZero(), k);
  } else if (symbolp(x)) {
    const e = ((x === null) ? null : xaSbGet(symbolToString(x), env));
    if (((!(e === null)) && al_eq(tail(e), sym("i64")))) {
      return cons(symbolToString(x), 0n);
    } else {
      return null;
    }
  } else if ((al_truthy(xaAirRtSFormP(x, 2n)) && al_eq(head(x), sym("len")) && symbolp(nth(1n, x)))) {
    const e = ((nth(1n, x) === null) ? null : xaSbGet(symbolToString(nth(1n, x)), env));
    if (((!(e === null)) && pairp(tail(e)))) {
      return cons(symbolToString(nth(1n, tail(e))), 0n);
    } else {
      return null;
    }
  } else if ((al_truthy(xaAirRtSFormP(x, 3n)) &&
    al_eq(head(x), sym("sar")) &&
    al_truthy(xaAirRtSFormP(nth(1n, x), 2n)) &&
    al_eq(head(nth(1n, x)), sym("len")) &&
    symbolp(nth(1n, nth(1n, x))))) {
    const sh = xaAirRtSSmallLitEnv(nth(2n, x), env);
    const e = ((nth(1n, nth(1n, x)) === null) ? null : xaSbGet(symbolToString(nth(1n, nth(1n, x))), env));
    if (((!(sh === null)) && (sh >= 1n) && (sh <= 30n) && (!(e === null)) && pairp(tail(e)))) {
      return cons(xaAirRtSSarAtom(sh, symbolToString(nth(1n, tail(e)))), 0n);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Peels `(+ e k)`, `(+ k e)` and `(- e k)` layers off x, pushing each constant (outermost last) onto ks.
 * Returns (innermost-term . constants innermost-first).
 */
export function xaAirRtSLinPeel(x: unknown, env: unknown, ks: unknown): unknown {
  if ((al_truthy(xaAirRtSFormP(x, 3n)) && (al_eq(head(x), sym("+")) || al_eq(head(x), sym("-"))))) {
    const kr = xaAirRtSSmallLitEnv(nth(2n, x), env);
    const kl = (al_eq(head(x), sym("+")) ? xaAirRtSSmallLitEnv(nth(1n, x), env) : null);
    if ((!(kr === null))) {
      return xaAirRtSLinPeel(nth(1n, x), env, cons((al_eq(head(x), sym("+")) ? kr : (0n - kr)), ks));
    } else if ((!(kl === null))) {
      return xaAirRtSLinPeel(nth(2n, x), env, cons(kl, ks));
    } else {
      return cons(x, ks);
    }
  } else {
    return cons(x, ks);
  }
}

/** Adds the peeled constants innermost-first, requiring each partial sum atom + k to stay in i64 range. */
export function xaAirRtSLinSum(fs: unknown, p: unknown, k: unknown, ks: unknown): unknown {
  if ((ks === null)) {
    return cons(p, k);
  } else {
    const k1 = (k + head(ks));
    if ((al_truthy(xaAirRtSSmallP(k1)) && al_truthy(xaAirRtSRoomP(fs, p, k1)))) {
      return xaAirRtSLinSum(fs, p, k1, tail(ks));
    } else {
      return null;
    }
  }
}

/** Returns (atom . k) when expression x equals atom + k without wrapping, or nil when x is not such a linear term. */
export function xaAirRtSLin(x: unknown, env: unknown, fs: unknown): unknown {
  const pk = xaAirRtSLinPeel(x, env, null);
  const base = xaAirRtSLinAtom(head(pk), env);
  if ((base === null)) {
    return null;
  } else {
    return xaAirRtSLinSum(fs, head(base), tail(base), tail(pk));
  }
}

/** Records lin(a) - lin(b) <= c when both sides are linear terms. */
export function xaAirRtSFactLin(fs: unknown, la: unknown, lb: unknown, c: unknown): unknown {
  if (((la === null) || (lb === null))) {
    return fs;
  } else {
    return xaAirRtSFactAdd(fs, head(la), head(lb), ((c - tail(la)) + tail(lb)));
  }
}

/** Linear term of x when its atom may carry facts (see xa-air-rt-s-rel-p), else nil. */
export function xaAirRtSRelLin(x: unknown, env: unknown, fs: unknown): unknown {
  const l = xaAirRtSLin(x, env, fs);
  if (((!(l === null)) && al_truthy(xaAirRtSRelP(head(l), env)))) {
    return l;
  } else {
    return null;
  }
}

/** Returns true if linear term l is provably >= 0. */
export function xaAirRtSNonnegP(fs: unknown, l: unknown): unknown {
  return ((!(l === null)) ? xaAirRtSProve(fs, xaAirRtSZero(), head(l), tail(l)) : null);
}

/** Adds the facts implied by comparison `(op a b)` evaluating to pol. */
export function xaAirRtSCmpFacts(op: unknown, a: unknown, b: unknown, pol: unknown, env: unknown, fs: unknown): unknown {
  if (al_eq(op, sym(">"))) {
    return xaAirRtSCmpFactsLin(sym("<"), b, a, pol, env, fs);
  } else if (al_eq(op, sym(">="))) {
    return xaAirRtSCmpFactsLin(sym("<="), b, a, pol, env, fs);
  } else if (al_eq(op, sym("u>"))) {
    return xaAirRtSCmpFactsLin(sym("u<"), b, a, pol, env, fs);
  } else if (al_eq(op, sym("u>="))) {
    return xaAirRtSCmpFactsLin(sym("u<="), b, a, pol, env, fs);
  } else {
    return xaAirRtSCmpFactsLin(op, a, b, pol, env, fs);
  }
}

/** Adds the facts of a normalized comparison (op is <, <=, =, !=, u< or u<=) evaluating to pol. */
export function xaAirRtSCmpFactsLin(op: unknown, a: unknown, b: unknown, pol: unknown, env: unknown, fs: unknown): unknown {
  const fa = xaAirRtSAfterRead(a, env, fs, fs);
  const fs_2 = xaAirRtSAfterRead(b, env, fs, fa);
  const la = xaAirRtSRelLin(a, env, fs_2);
  const lb = xaAirRtSRelLin(b, env, fs_2);
  const z = cons(xaAirRtSZero(), 0n);
  if (al_eq(op, sym("<"))) {
    if (al_truthy(pol)) {
      return xaAirRtSFactLin(fs_2, la, lb, -1n);
    } else {
      return xaAirRtSFactLin(fs_2, lb, la, 0n);
    }
  } else if (al_eq(op, sym("<="))) {
    if (al_truthy(pol)) {
      return xaAirRtSFactLin(fs_2, la, lb, 0n);
    } else {
      return xaAirRtSFactLin(fs_2, lb, la, -1n);
    }
  } else if (((al_eq(op, sym("=")) && al_truthy(pol)) || (al_eq(op, sym("!=")) && (!al_truthy(pol))))) {
    return xaAirRtSFactLin(xaAirRtSFactLin(fs_2, la, lb, 0n), lb, la, 0n);
  } else if ((al_eq(op, sym("u<")) || al_eq(op, sym("u<=")))) {
    const strict = (al_eq(op, sym("u<")) ? -1n : 0n);
    if ((al_truthy(pol) && al_truthy(xaAirRtSNonnegP(fs_2, lb)))) {
      return xaAirRtSFactLin(xaAirRtSFactLin(fs_2, z, la, 0n), la, lb, strict);
    } else if (((!al_truthy(pol)) && al_truthy(xaAirRtSNonnegP(fs_2, la)))) {
      return xaAirRtSFactLin(xaAirRtSFactLin(fs_2, z, lb, 0n), lb, la, (-1n - strict));
    } else {
      return fs_2;
    }
  } else {
    return fs_2;
  }
}

/** Adds the facts implied by bool condition c evaluating to pol (and/or/not follow short-circuit order). */
export function xaAirRtSCondFacts(c: unknown, pol: unknown, env: unknown, fs: unknown): unknown {
  if ((!(pairp(c) && al_truthy(xaAirProperListP(c))))) {
    return fs;
  } else {
    const op = head(c);
    const n = xaListLen(c);
    if ((al_eq(op, sym("not")) && (n === 2n))) {
      return xaAirRtSCondFacts(nth(1n, c), al_bool((!al_truthy(pol))), env, fs);
    } else if (al_eq(op, sym("and"))) {
      if (al_truthy(pol)) {
        return xaAirRtSConjFacts(tail(c), true, env, fs);
      } else {
        return fs;
      }
    } else if (al_eq(op, sym("or"))) {
      if (al_truthy(pol)) {
        return fs;
      } else {
        return xaAirRtSConjFacts(tail(c), null, env, fs);
      }
    } else if (((n === 3n) &&
      al_truthy(xaAirRtInListP(
        op,
        [
          sym("<"),
          sym("<="),
          sym(">"),
          sym(">="),
          sym("="),
          sym("!="),
          sym("u<"),
          sym("u<="),
          sym("u>"),
          sym("u>=")
        ]
      )))) {
      return xaAirRtSCmpFacts(op, nth(1n, c), nth(2n, c), pol, env, fs);
    } else {
      return fs;
    }
  }
}

/** Adds the facts of every operand of an and (pol true) or or (pol false) in evaluation order. */
export function xaAirRtSConjFacts(cs: unknown, pol: unknown, env: unknown, fs: unknown): unknown {
  if ((cs === null)) {
    return fs;
  } else {
    return xaAirRtSConjFacts(tail(cs), pol, env, xaAirRtSCondFacts(head(cs), pol, env, fs));
  }
}

/** Facts after local x takes the value of an if-expression: the join of both arms under their conditions. */
export function xaAirRtSAssignIf(fs: unknown, x: unknown, e: unknown, env: unknown): unknown {
  return xaAirRtSJoin(xaAirRtSAssign(xaAirRtSCondFacts(nth(1n, e), true, env, fs), x, nth(2n, e), env), xaAirRtSAssign(xaAirRtSCondFacts(nth(1n, e), null, env, fs), x, nth(3n, e), env));
}

/** Returns the absolute upper bound of a linear expression, if known against zero. */
export function xaAirRtSUpper(e: unknown, env: unknown, fs: unknown): unknown {
  const l = xaAirRtSLin(e, env, fs);
  const hi = ((l === null) ? null : xaAirRtSBound(fs, head(l), xaAirRtSZero()));
  if ((hi === null)) {
    return null;
  } else {
    return (hi + tail(l));
  }
}

/** A nonnegative AND operand bounds the result above and clears its sign bit. */
export function xaAirRtSMaskUpper(e: unknown, env: unknown, fs: unknown): unknown {
  const c = xaAirRtSConstForm(e, env);
  const k = (numberp(e) ? e : c);
  const hi = ((k === null) ? xaAirRtSUpper(e, env, fs) : k);
  if (((!(hi === null)) &&
    (hi >= 0n) &&
    ((!(k === null)) || al_truthy(xaAirRtSNonnegP(fs, xaAirRtSLin(e, env, fs)))))) {
    return hi;
  } else {
    return null;
  }
}

/** Bounds directly recognizable unsigned loads, logical shifts, and nonnegative linear expressions. */
export function xaAirRtSUpperAtom(e: unknown, env: unknown, fs: unknown): unknown {
  const span = xaAirRtSReadSpan(e, env);
  if ((!(span === null))) {
    const w = nth(3n, span);
    if ((w < 8n)) {
      return (xaAirH2lPow2ValLoop((8n * w), 1n) - 1n);
    } else {
      return null;
    }
  } else if ((al_truthy(xaAirRtSFormP(e, 3n)) && al_eq(head(e), sym("shr")))) {
    const k = nth(2n, e);
    const n = (numberp(k) ? al_mod((al_mod(k, 64n) + 64n), 64n) : 0n);
    if ((n > 0n)) {
      return (xaAirH2lPow2ValLoop((64n - n), 1n) - 1n);
    } else {
      return null;
    }
  } else {
    return xaAirRtSMaskUpper(e, env, fs);
  }
}

/** Combines two bounds, rejecting additions and multiplications that can wrap into the signed range. */
export function xaAirRtSUpperMerge(op: unknown, a: unknown, b: unknown): unknown {
  if (al_eq(op, sym("bit-and"))) {
    if ((a === null)) {
      return b;
    } else if ((b === null)) {
      return a;
    } else if ((a < b)) {
      return a;
    } else {
      return b;
    }
  } else if (((a === null) || (b === null))) {
    return null;
  } else {
    const hi = (al_eq(op, sym("*")) ? (a * b) : (a + b));
    if ((hi <= 9223372036854775807n)) {
      return hi;
    } else {
      return null;
    }
  }
}

/** Evaluates bounds in postorder using an explicit stack, keeping Stage-0 recursion tail-only. */
export function xaAirRtSUpperLoop(work: unknown, vals: unknown, env: unknown, fs: unknown): unknown {
  if ((work === null)) {
    return head(vals);
  } else {
    const op = head(head(work));
    const rest = tail(work);
    if (al_eq(op, sym("expr"))) {
      const e = nth(1n, head(work));
      const bin = (al_truthy(xaAirRtSFormP(e, 3n)) ? head(e) : null);
      if (al_truthy(xaAirRtInListP(bin, [sym("bit-and"), sym("+"), sym("*")]))) {
        return xaAirRtSUpperLoop(cons([sym("expr"), nth(1n, e)], cons([sym("expr"), nth(2n, e)], cons([bin], rest))), vals, env, fs);
      } else if ((al_eq(bin, sym("shl")) &&
        al_truthy((() => {
          const k0 = nth(2n, e);
          const k = (numberp(k0) ? k0 : xaAirRtSConstForm(k0, env));
          return (numberp(k) && (al_bool((!f64p(k))) && (al_bool((k >= 0n)) && al_bool((k <= 62n)))));
        })()))) {
        const k0 = nth(2n, e);
        const k = (numberp(k0) ? k0 : xaAirRtSConstForm(k0, env));
        return xaAirRtSUpperLoop(cons([sym("expr"), nth(1n, e)], cons([sym("shl-k"), k], rest)), vals, env, fs);
      } else {
        return xaAirRtSUpperLoop(rest, cons(xaAirRtSUpperAtom(e, env, fs), vals), env, fs);
      }
    } else if (al_eq(op, sym("shl-k"))) {
      const a = head(vals);
      const k = nth(1n, head(work));
      const hi = ((a === null) ? null : (a * xaAirH2lPow2ValLoop(k, 1n)));
      return xaAirRtSUpperLoop(rest, cons((((!(hi === null)) && (hi <= 9223372036854775807n)) ? hi : null), tail(vals)), env, fs);
    } else {
      return xaAirRtSUpperLoop(rest, cons(xaAirRtSUpperMerge(op, head(vals), nth(1n, vals)), tail(tail(vals))), env, fs);
    }
  }
}

/** Returns an absolute upper bound for a nonnegative expression, or nil when it cannot be proved. */
export function xaAirRtSUnsignedUpper(e: unknown, env: unknown, fs: unknown): unknown {
  return xaAirRtSUpperLoop([[sym("expr"), e]], null, env, fs);
}

/** Returns exponent k (1..30) when c == 2^k, or nil otherwise. */
export function xaAirRtSPow2Shift(c: unknown): unknown {
  if ((numberp(c) && (!f64p(c)) && (c >= 2n) && (c <= 1073741824n))) {
    const k = xaAirOptU64Pow2Exp(c);
    if (((k >= 1n) && (k <= 30n))) {
      return k;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Recognizes a power-of-two scaled expression `(* base 2^k)`, `(* 2^k base)`, or `(shl base k)` for 1 <= k <= 30. */
export function xaAirRtSScaleExpr(e: unknown, env: unknown): unknown {
  if ((!(al_truthy(xaAirRtSFormP(e, 3n))))) {
    return null;
  } else {
    const op = head(e);
    if (al_eq(op, sym("shl"))) {
      const k = xaAirRtSSmallLitEnv(nth(2n, e), env);
      if (((!(k === null)) && (k >= 1n) && (k <= 30n))) {
        return cons(nth(1n, e), k);
      } else {
        return null;
      }
    } else if (al_eq(op, sym("*"))) {
      const kr = xaAirRtSPow2Shift(xaAirRtSSmallLitEnv(nth(2n, e), env));
      const kl = xaAirRtSPow2Shift(xaAirRtSSmallLitEnv(nth(1n, e), env));
      if ((!(kr === null))) {
        return cons(nth(1n, e), kr);
      } else if ((!(kl === null))) {
        return cons(nth(2n, e), kl);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/**
 * Given linear term lb >= 0 and shift k (1..30), proves margin c*2^k when fs shows lb <= sar(len, k) - c (c >= 1).
 * Since floor(len / 2^k) >= lb + c >= 1 and len <= INT64_MAX, lb * 2^k cannot wrap and satisfies 0 <= lb*2^k <= len - margin.
 */
export function xaAirRtSSarMargin(fs: unknown, lb: unknown, sarAtom: unknown, k: unknown): unknown {
  if ((!(al_truthy(xaAirRtSNonnegP(fs, lb))))) {
    return null;
  } else {
    const ub = xaAirRtSBound(fs, head(lb), sarAtom);
    if ((ub === null)) {
      return null;
    } else {
      const d = (ub + tail(lb));
      if ((d >= 0n)) {
        return null;
      } else {
        const c = (0n - d);
        const stride = xaAirH2lPow2ValLoop(k, 1n);
        const m = (c * stride);
        if (al_truthy(xaAirRtSSmallP(m))) {
          return m;
        } else {
          return stride;
        }
      }
    }
  }
}

/** Collects (len-name . margin) bounds implied by `e = base * 2^k` against every `xa-s-sar-k-<len>` atom in fs. */
export function xaAirRtSSarBoundsLoop(atoms: unknown, pfx: unknown, plen: unknown, fs: unknown, lb: unknown, k: unknown, acc: unknown): unknown {
  if ((atoms === null)) {
    return acc;
  } else {
    const a = head(atoms);
    if (((al_len(a) > plen) && al_equal(al_sub(a, 0n, plen), pfx))) {
      const m = xaAirRtSSarMargin(fs, lb, a, k);
      return xaAirRtSSarBoundsLoop(tail(atoms), pfx, plen, fs, lb, k, ((m === null) ? acc : cons(cons(al_sub(a, plen, al_len(a)), m), acc)));
    } else {
      return xaAirRtSSarBoundsLoop(tail(atoms), pfx, plen, fs, lb, k, acc);
    }
  }
}

/** Adds proven `(0 <= x <= len - margin)` and `(len >= margin)` facts for every `(len . margin)` pair in bs. */
export function xaAirRtSSarAddBounds(fs: unknown, x: unknown, bs: unknown): unknown {
  if ((bs === null)) {
    return fs;
  } else {
    const lenNm = head(head(bs));
    const m = tail(head(bs));
    const fs1 = xaAirRtSFactAdd(fs, xaAirRtSZero(), x, 0n);
    const fs2 = xaAirRtSFactAdd(fs1, x, lenNm, (0n - m));
    const fs3 = xaAirRtSFactAdd(fs2, xaAirRtSZero(), lenNm, (0n - m));
    return xaAirRtSSarAddBounds(fs3, x, tail(bs));
  }
}

/** Derives slice-relative bounds when local x is assigned a power-of-two multiple of a `sar(len, k)`-bounded index. */
export function xaAirRtSSarBounds(fs: unknown, e: unknown, env: unknown): unknown {
  const sc = xaAirRtSScaleExpr(e, env);
  if ((sc === null)) {
    return null;
  } else {
    const lb = xaAirRtSLin(head(sc), env, fs);
    const k = tail(sc);
    const pfx = ("xa-s-sar-" + (numberToString(k) + "-"));
    if (al_truthy(xaAirRtSNonnegP(fs, lb))) {
      return xaAirRtSSarBoundsLoop(xaAirRtSAtoms(fs, null), pfx, al_len(pfx), fs, lb, k, null);
    } else {
      return null;
    }
  }
}

/** Checks that every partial constant offset sum stays inside `[0, max-disp]`, preventing intermediate i64 wraparound. */
export function xaAirRtSDispSafeP(ks: unknown, cur: unknown, maxDisp: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else {
    const s = (cur + head(ks));
    if (((s >= 0n) && (s <= maxDisp))) {
      return xaAirRtSDispSafeP(tail(ks), s, maxDisp);
    } else {
      return null;
    }
  }
}

/** Proves direct scaled index `(* base 2^k) + disp` in bounds for slice length `n` and span `w` from `sar(len, k)` facts. */
export function xaAirRtSScaledInboundsP(idx: unknown, n: unknown, w: unknown, env: unknown, fs: unknown): unknown {
  const pk = xaAirRtSLinPeel(idx, env, null);
  const sc = xaAirRtSScaleExpr(head(pk), env);
  if ((sc === null)) {
    return null;
  } else {
    const lb = xaAirRtSLin(head(sc), env, fs);
    const k = tail(sc);
    const sarAtom = xaAirRtSSarAtom(k, n);
    const margin = ((lb === null) ? null : xaAirRtSSarMargin(fs, lb, sarAtom, k));
    return (
      (!(margin === null))
        ? ((margin >= w) ? xaAirRtSDispSafeP(tail(pk), 0n, (margin - w)) : null)
        : null
    );
  }
}

/** Facts after local x takes the value of e: use linear relations first, then sar-scaled and nonnegative intervals. */
export function xaAirRtSAssign(fs: unknown, x: unknown, e: unknown, env: unknown): unknown {
  if ((!(al_truthy(xaAirRtSRelP(x, env))))) {
    return xaAirRtSElim(fs, x);
  } else if ((al_truthy(xaAirRtSFormP(e, 4n)) && al_eq(head(e), sym("if")))) {
    return xaAirRtSAssignIf(fs, x, e, env);
  } else {
    const l = xaAirRtSRelLin(e, env, fs);
    const sbs = ((l === null) ? xaAirRtSSarBounds(fs, e, env) : null);
    const next = xaAirRtSSarAddBounds(xaAirRtSAssignLin(fs, x, l), x, sbs);
    const hi = ((l === null) ? xaAirRtSUnsignedUpper(e, env, fs) : null);
    if ((hi === null)) {
      return next;
    } else {
      return xaAirRtSFactAdd(xaAirRtSFactAdd(next, xaAirRtSZero(), x, 0n), x, xaAirRtSZero(), hi);
    }
  }
}

/** Facts after local x takes the value lin l = (atom . k) (or an unknown value when l is nil). */
export function xaAirRtSAssignLin(fs: unknown, x: unknown, l: unknown): unknown {
  if ((l === null)) {
    return xaAirRtSElim(fs, x);
  } else if (al_equal(head(l), x)) {
    return xaAirRtSShift(fs, x, tail(l), null);
  } else {
    const fs1 = xaAirRtSElim(fs, x);
    return xaAirRtSFactAdd(xaAirRtSFactAdd(fs1, x, head(l), tail(l)), head(l), x, (0n - tail(l)));
  }
}

/** Selects residual guards. A proven minimum length permits one unsigned index comparison for wide accesses. */
export function xaAirRtSCheckMode(idx: unknown, sl: unknown, w: unknown, env: unknown, fs: unknown): unknown {
  const l = xaAirRtSLin(idx, env, fs);
  const n = symbolToString(nth(1n, sl));
  const lo = xaAirRtSNonnegP(fs, l);
  const hi = ((!(l === null)) ? xaAirRtSProve(fs, head(l), n, (0n - (tail(l) + w))) : null);
  if (((al_truthy(lo) && al_truthy(hi)) || al_truthy(xaAirRtSScaledInboundsP(idx, n, w, env, fs)))) {
    return sym("none");
  } else if (al_truthy(hi)) {
    return sym("neg");
  } else if (((w > 1n) && al_truthy(xaAirRtSProve(fs, xaAirRtSZero(), n, (0n - w))))) {
    return sym("range");
  } else if ((al_truthy(lo) && (w > 1n) && al_truthy(xaAirRtSSmallTopP(fs, l, w)))) {
    return sym("bounded");
  } else if (al_truthy(lo)) {
    return sym("end");
  } else {
    return sym("both");
  }
}

/**
 * True when linear term l has a derivable upper bound that keeps `l + w` far from i64 overflow, so the single
 * guard `len < idx + w` is exact for a nonnegative index ("bounded" check mode).
 */
export function xaAirRtSSmallTopP(fs: unknown, l: unknown, w: unknown): unknown {
  const u = xaAirRtSBound(fs, head(l), xaAirRtSZero());
  return (al_bool((!(u === null))) && al_bool(((u + (tail(l) + w)) <= 4611686018427387904n)));
}

/** Keeps the facts of cands that still follow from fs. */
export function xaAirRtSProvable(fs: unknown, cands: unknown, acc: unknown): unknown {
  if ((cands === null)) {
    return reverse(acc);
  } else {
    const c = head(cands);
    return xaAirRtSProvable(fs, tail(cands), (al_truthy(xaAirRtSProve(fs, nth(0n, c), nth(1n, c), nth(2n, c))) ? cons(c, acc) : acc));
  }
}

/** Adds candidate invariants relating assigned local x to every atom y the loop leaves unchanged. */
export function xaAirRtSCandsYs(ys: unknown, x: unknown, dfw: unknown, dbw: unknown, assigned: unknown, acc: unknown): unknown {
  if ((ys === null)) {
    return acc;
  } else {
    const y = head(ys);
    const ef = (((dfw === null) || al_truthy(xaAirRtInListP(y, assigned))) ? null : xaSbGetVal(y, dfw));
    const eb = (((dbw === null) || al_truthy(xaAirRtInListP(y, assigned))) ? null : xaSbGetVal(y, dbw));
    const acc1 = ((ef === null) ? acc : xaAirRtSFactAdd(acc, y, x, ef));
    return xaAirRtSCandsYs(tail(ys), x, dfw, dbw, assigned, ((eb === null) ? acc1 : xaAirRtSFactAdd(acc1, x, y, eb)));
  }
}

/** Candidate loop invariants: every bound between an assigned local and an atom the loop leaves unchanged. */
export function xaAirRtSLoopCands(xs: unknown, fs: unknown, assigned: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    const x = head(xs);
    return xaAirRtSLoopCands(tail(xs), fs, assigned, xaAirRtSCandsYs(xaAirRtSAtoms(fs, null), x, xaAirRtSDists(fs, x), xaAirRtSDists(xaAirRtSRev(fs, null), x), assigned, acc));
  }
}

/** Drops facts about names from the break-point fact sets recorded since old (they leave a let scope). */
export function xaAirRtSBrkElim(brk: unknown, old: unknown, names: unknown, acc: unknown): unknown {
  if ((al_eq(brk, old) || (!pairp(brk)))) {
    return xaRevPrepend(acc, brk);
  } else {
    return xaAirRtSBrkElim(tail(brk), old, names, cons(xaAirRtSElimAll(head(brk), names), acc));
  }
}

/** Typechecks and expands a typed Alien-S expression, enforcing that its inferred type equals want. */
export function xaAirRtSExpr(x: unknown, want: unknown, env: unknown, fs: unknown): unknown {
  const typed = xaAirRtSExprType(x, env, fs);
  const actual = head(typed);
  if (al_eq(actual, want)) {
    return tail(typed);
  } else {
    throw new Error(("Alien-S: expected " + symbolToString(want) + ", got " + symbolToString(actual)));
  }
}

/** Expands and/or operands in order, each under the facts its evaluation implies (and: earlier true, or: earlier false). */
export function xaAirRtSBoolArgs(xs: unknown, pol: unknown, env: unknown, fs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const e = xaAirRtSExpr(head(xs), sym("bool"), env, fs);
    return xaAirRtSBoolArgs(tail(xs), pol, env, xaAirRtSCondFacts(head(xs), pol, env, fs), cons(e, acc));
  }
}

/** Infers type ('i64 or 'bool) and expands a whitelisted typed Alien-S expression into routine-DSL form. */
export function xaAirRtSExprType(x: unknown, env: unknown, fs: unknown): unknown {
  if ((numberp(x) && (!f64p(x)))) {
    if (((x < -9223372036854775808n) || (x > 9223372036854775807n))) {
      throw new Error("Alien-S: i64 literal out of range");
    } else {
      return cons(sym("i64"), x);
    }
  } else if (symbolp(x)) {
    if (al_eq(xaAirRtSBinding(x, env), sym("i64"))) {
      return cons(sym("i64"), x);
    } else {
      throw new Error("Alien-S: a slice isn't a scalar; use len or at");
    }
  } else if ((pairp(x) && al_truthy(xaAirProperListP(x)))) {
    const op = head(x);
    if ((al_eq(op, sym("len")) && al_truthy(xaAirRtSFormP(x, 2n)))) {
      return cons(sym("i64"), nth(1n, xaAirRtSSlice(nth(1n, x), env)));
    } else if ((al_eq(op, sym("at")) && al_truthy(xaAirRtSFormP(x, 3n)))) {
      const sl = xaAirRtSSlice(nth(1n, x), env);
      const idx = xaAirRtSExpr(nth(2n, x), sym("i64"), env, fs);
      const mode = xaAirRtSCheckMode(nth(2n, x), sl, 1n, env, fs);
      return cons(
        sym("i64"),
        (
          al_eq(mode, sym("none"))
            ? xaAirRtSEmitElidedLoad(1n, 0n, sl, nth(2n, x), idx, env, fs)
            : [sym("xa-s-byte-at"), mode, head(sl), nth(1n, sl), idx]
        )
      );
    } else if ((al_eq(op, sym("at-unchecked")) && al_truthy(xaAirRtSFormP(x, 3n)))) {
      const sl = xaAirRtSSlice(nth(1n, x), env);
      const idx = xaAirRtSExpr(nth(2n, x), sym("i64"), env, fs);
      return cons(sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), head(sl), idx]]);
    } else if ((al_eq(op, sym("load-u64")) && al_truthy(xaAirRtSFormP(x, 3n)))) {
      const sl = xaAirRtSSlice(nth(1n, x), env);
      const idx = xaAirRtSExpr(nth(2n, x), sym("i64"), env, fs);
      const mode = xaAirRtSCheckMode(nth(2n, x), sl, 8n, env, fs);
      return cons(
        sym("i64"),
        (
          al_eq(mode, sym("none"))
            ? xaAirRtSEmitElidedLoad(8n, 0n, sl, nth(2n, x), idx, env, fs)
            : [sym("xa-s-load-u64"), mode, head(sl), nth(1n, sl), idx]
        )
      );
    } else if (((al_eq(op, sym("load-u16")) || al_eq(op, sym("load-u32"))) && al_truthy(xaAirRtSFormP(x, 3n)))) {
      const w = (al_eq(op, sym("load-u16")) ? 2n : 4n);
      const sl = xaAirRtSSlice(nth(1n, x), env);
      const idx = xaAirRtSExpr(nth(2n, x), sym("i64"), env, fs);
      const mode = xaAirRtSCheckMode(nth(2n, x), sl, w, env, fs);
      return cons(
        sym("i64"),
        (
          al_eq(mode, sym("none"))
            ? xaAirRtSEmitElidedLoad(w, 0n, sl, nth(2n, x), idx, env, fs)
            : [sym("xa-s-load-w"), w, 0n, mode, head(sl), nth(1n, sl), idx]
        )
      );
    } else if ((al_truthy(xaAirRtInListP(
        op,
        [sym("mmio-load-u8"), sym("mmio-load-u16"), sym("mmio-load-u32"), sym("mmio-load-u64")]
      )) &&
      al_truthy(xaAirRtSFormP(x, 3n)))) {
      return cons(sym("i64"), xaAirRtSMmioForm(x, env, fs, null));
    } else if (al_truthy(xaAirRtSIsaExprP(op))) {
      return cons(sym("i64"), xaAirRtSExpandIsaExpr(x, env, fs));
    } else if (((al_eq(op, sym("atomic-load-acq-u64")) && al_truthy(xaAirRtSFormP(x, 3n))) ||
      (al_eq(op, sym("atomic-xadd-u64!")) && al_truthy(xaAirRtSFormP(x, 4n))) ||
      (al_eq(op, sym("atomic-cas-u64!")) && al_truthy(xaAirRtSFormP(x, 5n))))) {
      return cons(sym("i64"), xaAirRtSAtomicForm(x, env, fs));
    } else if ((al_eq(op, sym("sizeof")) && al_truthy(xaAirRtSFormP(x, 2n)))) {
      return cons(sym("i64"), nth(0n, xaAirRtSLookupStruct(nth(1n, x), env)));
    } else if ((al_eq(op, sym("offsetof")) && al_truthy(xaAirRtSFormP(x, 3n)))) {
      return cons(sym("i64"), nth(0n, xaAirRtSLookupField(nth(1n, x), nth(2n, x), env)));
    } else if ((al_eq(op, sym("field-get")) && al_truthy(xaAirRtSFormP(x, 5n)))) {
      const fld = xaAirRtSLookupField(nth(1n, x), nth(2n, x), env);
      const off = nth(0n, fld);
      const w = nth(1n, fld);
      const sl = xaAirRtSSlice(nth(3n, x), env);
      const idx = xaAirRtSExpr(nth(4n, x), sym("i64"), env, fs);
      const mode = xaAirRtSCheckMode(nth(4n, x), sl, (off + w), env, fs);
      return cons(
        sym("i64"),
        (
          al_eq(mode, sym("none"))
            ? xaAirRtSEmitElidedLoad(w, off, sl, nth(4n, x), idx, env, fs)
            : [sym("xa-s-load-w"), w, off, mode, head(sl), nth(1n, sl), idx]
        )
      );
    } else if ((al_eq(op, sym("call-leaf")) && (xaListLen(x) >= 2n))) {
      return cons(sym("i64"), xaAirRtSExpandCallLeaf(nth(1n, x), tail(tail(x)), env, fs));
    } else if ((al_truthy(xaAirRtSUnopP(op)) && al_truthy(xaAirRtSFormP(x, 2n)))) {
      const _isr = (
        (al_eq(op, sym("popcnt")) && al_truthy(xaSbGetVal("xa-s-isr", env)))
          ? (() => { throw new Error("Alien-S: popcnt is not ISR-safe; use popcnt-swar in (attrs isr) leaves"); })()
          : true
      );
      const e = xaAirRtSExpr(nth(1n, x), sym("i64"), env, fs);
      return cons(sym("i64"), (al_eq(op, sym("bit-not")) ? [sym("xor"), e, -1n] : [op, e]));
    } else if ((al_eq(op, sym("if")) &&
      al_truthy(xaAirRtSFormP(x, 4n)) &&
      (!(xaAirRtSBlIf(nth(1n, x), nth(2n, x), nth(3n, x), env, fs) === null)))) {
      return cons(sym("i64"), xaAirRtSBlIf(nth(1n, x), nth(2n, x), nth(3n, x), env, fs));
    } else if ((al_eq(op, sym("if")) && al_truthy(xaAirRtSFormP(x, 4n)))) {
      const c = xaAirRtSExpr(nth(1n, x), sym("bool"), env, fs);
      const a = xaAirRtSExpr(nth(2n, x), sym("i64"), env, xaAirRtSCondFacts(nth(1n, x), true, env, fs));
      const b = xaAirRtSExpr(nth(3n, x), sym("i64"), env, xaAirRtSCondFacts(nth(1n, x), null, env, fs));
      return cons(
        sym("i64"),
        (
          ((!(xaSbGet("xa-s-fns", env) === null)) &&
            al_truthy(xaAirRtSBlCondP(nth(1n, x), env)) &&
            ((al_truthy(xaAirRtSFormP(nth(2n, x), 3n)) &&
                al_eq(head(nth(2n, x)), sym("-")) &&
                al_equal(nth(1n, nth(2n, x)), 0n) &&
                symbolp(nth(3n, x)) &&
                al_eq(nth(2n, nth(2n, x)), nth(3n, x))) ||
              (al_truthy(xaAirRtSFormP(nth(3n, x), 3n)) &&
                al_eq(head(nth(3n, x)), sym("-")) &&
                al_equal(nth(1n, nth(3n, x)), 0n) &&
                symbolp(nth(2n, x)) &&
                al_eq(nth(2n, nth(3n, x)), nth(2n, x)))))
            ? [sym("select"), c, a, b]
            : xaAirRtSIfValue(c, a, b)
        )
      );
    } else if (((al_eq(op, sym("and")) || al_eq(op, sym("or"))) && (xaListLen(x) >= 2n))) {
      return cons(sym("bool"), cons(op, xaAirRtSBoolArgs(tail(x), al_eq(op, sym("and")), env, fs, null)));
    } else if ((al_eq(op, sym("not")) && al_truthy(xaAirRtSFormP(x, 2n)))) {
      return cons(sym("bool"), [sym("not"), xaAirRtSExpr(nth(1n, x), sym("bool"), env, fs)]);
    } else if ((al_truthy(xaAirRtSFormP(x, 3n)) && al_truthy(xaAirRtSBinopP(op)))) {
      const math = xaAirRtInListP(
        op,
        [
          sym("+"),
          sym("-"),
          sym("*"),
          sym("umulh"),
          sym("mulh"),
          sym("bit-and"),
          sym("bit-or"),
          sym("bit-xor")
        ]
      );
      const a = xaAirRtSExpr(nth(1n, x), sym("i64"), env, fs);
      const b = xaAirRtSExpr(nth(2n, x), sym("i64"), env, fs);
      return cons((al_truthy(math) ? sym("i64") : sym("bool")), [xaAirRtSBinopTarget(op), a, b]);
    } else if ((al_truthy(xaAirRtSFormP(x, 3n)) && al_truthy(xaAirRtSShiftP(op)))) {
      const a = xaAirRtSExpr(nth(1n, x), sym("i64"), env, fs);
      const b = xaAirRtSExpr(nth(2n, x), sym("i64"), env, fs);
      return cons(sym("i64"), xaAirRtSShiftExpr(op, a, b));
    } else {
      throw new Error("Alien-S: unsupported expression or wrong operand count");
    }
  } else {
    throw new Error("Alien-S: expected an i64 expression");
  }
}

/** Returns true if op is a whitelisted total 64-bit unary ALU operator. */
export function xaAirRtSUnopP(op: unknown): unknown {
  return xaAirRtInListP(
    op,
    [
      sym("ctz"),
      sym("clz"),
      sym("popcnt"),
      sym("popcnt-swar"),
      sym("bswap64"),
      sym("neg"),
      sym("bit-not")
    ]
  );
}

/** Returns true if op is a whitelisted binary arithmetic, bitwise, or signed/unsigned comparison operator. */
export function xaAirRtSBinopP(op: unknown): unknown {
  return xaAirRtInListP(
    op,
    [
      sym("+"),
      sym("-"),
      sym("*"),
      sym("umulh"),
      sym("mulh"),
      sym("bit-and"),
      sym("bit-or"),
      sym("bit-xor"),
      sym("="),
      sym("!="),
      sym("<"),
      sym("<="),
      sym(">"),
      sym(">="),
      sym("u<"),
      sym("u<="),
      sym("u>"),
      sym("u>=")
    ]
  );
}

/** Map a typed Alien-S binary operator symbol to the underlying routine-DSL operator. */
export function xaAirRtSBinopTarget(op: unknown): unknown {
  if (al_eq(op, sym("bit-and"))) {
    return sym("and");
  } else if (al_eq(op, sym("bit-or"))) {
    return sym("or");
  } else if (al_eq(op, sym("bit-xor"))) {
    return sym("xor");
  } else if (al_eq(op, sym("="))) {
    return sym("==");
  } else {
    return op;
  }
}

/** Return true if op is one of the 64-bit i64 shift operators (shl, shr, sar). */
export function xaAirRtSShiftP(op: unknown): unknown {
  return xaAirRtInListP(op, [sym("shl"), sym("shr"), sym("sar")]);
}

/** Fold constant left shifts to the signed i64 bit pattern; other shifts keep AIR's modulo-64 semantics. */
export function xaAirRtSShiftExpr(op: unknown, a: unknown, b: unknown): unknown {
  const n = (numberp(b) ? al_mod((al_mod(b, 64n) + 64n), 64n) : b);
  if ((al_eq(op, sym("shl")) && numberp(a) && numberp(n))) {
    const u = al_mod((al_mod((a * xaAirH2lPow2ValLoop(n, 1n)), 18446744073709551616n) + 18446744073709551616n), 18446744073709551616n);
    return xaAirOptI64Wrap(u);
  } else {
    return [op, a, n];
  }
}

/** Materialize a single-bit mask from a boolean without branching. All other conditional arms stay lazy. */
export function xaAirRtSIfValue(c: unknown, a: unknown, b: unknown): unknown {
  if ((numberp(a) && numberp(b))) {
    const flip = al_bool((a === 0n));
    const bit = (al_truthy(flip) ? b : a);
    const z = (al_truthy(flip) ? a : b);
    const k = xaAirOptU64Pow2Exp(xaAirOptU64Wrap(bit));
    if (((z === 0n) && (bit === 1n))) {
      return [sym("zext"), sym("i64"), (al_truthy(flip) ? [sym("not"), c] : c)];
    } else if (((z === 0n) && (k >= 0n))) {
      return [sym("shl"), [sym("zext"), sym("i64"), (al_truthy(flip) ? [sym("not"), c] : c)], k];
    } else {
      return [sym("if"), c, a, b];
    }
  } else {
    return [sym("if"), c, a, b];
  }
}

/**
 * Finds the tightest strictly smaller exact-equality local `root` in `fs` with `atom == root + d` (`d > 0`)
 * such that `0 <= base-k + d <= max-off`; returns `(root . (+ base-k d))` or `(atom . base-k)`.
 */
export function xaAirRtSEqRoot(fs: unknown, cur: unknown, atom: unknown, baseK: unknown, maxOff: unknown, env: unknown, bestR: unknown, bestD: unknown): unknown {
  if ((cur === null)) {
    if ((bestR === null)) {
      return cons(atom, baseK);
    } else {
      return cons(bestR, (baseK + bestD));
    }
  } else {
    const f = head(cur);
    const a = nth(0n, f);
    const b = nth(1n, f);
    const d = nth(2n, f);
    if ((al_equal(a, atom) &&
      (!(al_equal(b, atom))) &&
      (d > bestD) &&
      al_eq(xaSbGetVal(b, env), sym("i64")) &&
      ((baseK + d) >= 0n) &&
      ((baseK + d) <= maxOff) &&
      al_truthy(xaAirRtSDirectP(fs, b, atom, (0n - d))))) {
      return xaAirRtSEqRoot(fs, tail(cur), atom, baseK, maxOff, env, b, d);
    } else {
      return xaAirRtSEqRoot(fs, tail(cur), atom, baseK, maxOff, env, bestR, bestD);
    }
  }
}

/**
 * Splits a proven-in-bounds index expression into `('const . k)` or `(base-sym . off)` (with `0 <= off <= 65544 - w`),
 * canonicalizing linear offsets and exact equality aliases so nearby accesses share one `l.ptr.add` base pointer.
 */
export function xaAirRtSSplitBaseOff(idxSrc: unknown, extraOff: unknown, w: unknown, env: unknown, fs: unknown): unknown {
  const l = xaAirRtSLin(idxSrc, env, fs);
  if ((l === null)) {
    return null;
  } else {
    const atom = head(l);
    const k = (tail(l) + extraOff);
    const maxOff = (65544n - w);
    if (al_equal(atom, xaAirRtSZero())) {
      if (((k >= 0n) && ((k + w) <= 2147483647n))) {
        return cons(sym("const"), k);
      } else {
        return null;
      }
    } else if (al_eq(xaSbGetVal(atom, env), sym("i64"))) {
      const rr = xaAirRtSEqRoot(fs, fs, atom, k, maxOff, env, null, 0n);
      if (((tail(rr) >= 0n) && (tail(rr) <= maxOff))) {
        return cons(stringToSymbol(head(rr)), tail(rr));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Maps byte width 1/2/4/8 to its Alien-S v2 memory type symbol (`i8`/`i16`/`i32`/`i64`). */
export function xaAirRtSMemSym(w: unknown): unknown {
  if ((w === 1n)) {
    return sym("i8");
  } else if ((w === 2n)) {
    return sym("i16");
  } else if ((w === 4n)) {
    return sym("i32");
  } else {
    return sym("i64");
  }
}

/** Maximum unsigned value for sub-64-bit store widths 1/2/4, or -1 for u64. */
export function xaAirRtSVmax(w: unknown): unknown {
  if ((w === 1n)) {
    return 255n;
  } else if ((w === 2n)) {
    return 65535n;
  } else if ((w === 4n)) {
    return 4294967295n;
  } else {
    return -1n;
  }
}

/** Single-node non-recursive check that expression `e` lies in `[0, vmax]` (literals, narrow reads, linear bounds). */
export function xaAirRtSValAtomInRangeP(e: unknown, vmax: unknown, env: unknown, fs: unknown): unknown {
  if ((numberp(e) && (!f64p(e)))) {
    return (al_bool((e >= 0n)) && al_bool((e <= vmax)));
  } else if ((!(xaAirRtSReadSpan(e, env) === null))) {
    const rw = nth(3n, xaAirRtSReadSpan(e, env));
    return (al_bool((rw < 8n)) && al_bool(((xaAirH2lPow2ValLoop((8n * rw), 1n) - 1n) <= vmax)));
  } else {
    const l = xaAirRtSLin(e, env, fs);
    const hi = (al_truthy(xaAirRtSNonnegP(fs, l)) ? xaAirRtSUpper(e, env, fs) : null);
    return (al_bool((!(hi === null))) && al_bool((hi <= vmax)));
  }
}

/** Tail-recursive worklist proving every `(expr vmax fs)` obligation in `stk` lies in `[0, vmax]` (`vmax = 2^k - 1`). */
export function xaAirRtSValRangeLoop(stk: unknown, env: unknown, fuel: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else if ((fuel <= 0n)) {
    return null;
  } else {
    const it = head(stk);
    const rest = tail(stk);
    const e = nth(0n, it);
    const vmax = nth(1n, it);
    const fs = nth(2n, it);
    if ((vmax < 0n)) {
      return null;
    } else if (al_truthy(xaAirRtSValAtomInRangeP(e, vmax, env, fs))) {
      return xaAirRtSValRangeLoop(rest, env, al_wrap((fuel - 1n)));
    } else if ((al_truthy(xaAirRtSFormP(e, 3n)) && al_eq(head(e), sym("bit-and")))) {
      if ((al_truthy(xaAirRtSValAtomInRangeP(nth(1n, e), vmax, env, fs)) ||
        al_truthy(xaAirRtSValAtomInRangeP(nth(2n, e), vmax, env, fs)))) {
        return xaAirRtSValRangeLoop(rest, env, al_wrap((fuel - 1n)));
      } else {
        return xaAirRtSValRangeLoop(cons([nth(2n, e), vmax, fs], rest), env, al_wrap((fuel - 1n)));
      }
    } else if ((al_truthy(xaAirRtSFormP(e, 3n)) &&
      (al_eq(head(e), sym("bit-or")) || al_eq(head(e), sym("bit-xor"))))) {
      return xaAirRtSValRangeLoop(cons([nth(1n, e), vmax, fs], cons([nth(2n, e), vmax, fs], rest)), env, al_wrap((fuel - 1n)));
    } else if ((al_truthy(xaAirRtSFormP(e, 3n)) &&
      al_eq(head(e), sym("shr")) &&
      numberp(nth(2n, e)) &&
      (!(f64p(nth(2n, e)))))) {
      const n = al_mod((al_mod(nth(2n, e), 64n) + 64n), 64n);
      if (((n > 0n) && ((xaAirH2lPow2ValLoop((64n - n), 1n) - 1n) <= vmax))) {
        return xaAirRtSValRangeLoop(rest, env, al_wrap((fuel - 1n)));
      } else if (((n > 0n) && (n <= 30n))) {
        const hi = (((vmax + 1n) * xaAirH2lPow2ValLoop(n, 1n)) - 1n);
        return xaAirRtSValRangeLoop(cons([nth(1n, e), ((hi > 9223372036854775807n) ? 9223372036854775807n : hi), fs], rest), env, al_wrap((fuel - 1n)));
      } else {
        return null;
      }
    } else if ((al_truthy(xaAirRtSFormP(e, 4n)) && al_eq(head(e), sym("if")))) {
      return xaAirRtSValRangeLoop(cons(
        [nth(2n, e), vmax, xaAirRtSCondFacts(nth(1n, e), true, env, fs)],
        cons([nth(3n, e), vmax, xaAirRtSCondFacts(nth(1n, e), null, env, fs)], rest)
      ), env, al_wrap((fuel - 1n)));
    } else {
      return null;
    }
  }
}

/** True when expression `e` is statically proven to lie in `[0, vmax]` (with `vmax = 2^k - 1`), eliding `l.ugt`. */
export function xaAirRtSValInRangeP(e: unknown, vmax: unknown, env: unknown, fs: unknown, fuel: unknown): unknown {
  return xaAirRtSValRangeLoop([[e, vmax, fs]], env, al_wrap((fuel * 4n)));
}

/** Emits a proven-in-bounds slice load, sharing `ptr+` base pointers across offsets and direct displacements for constants. */
export function xaAirRtSEmitElidedLoad(w: unknown, extraOff: unknown, sl: unknown, idxSrc: unknown, idx: unknown, env: unknown, fs: unknown): unknown {
  const ptr = head(sl);
  const slen = nth(1n, sl);
  const ms = xaAirRtSMemSym(w);
  const sp = xaAirRtSSplitBaseOff(idxSrc, extraOff, w, env, fs);
  if (((!(sp === null)) && al_eq(head(sp), sym("const")))) {
    const ld = [sym("load"), ms, ptr, tail(sp)];
    if ((w === 8n)) {
      return ld;
    } else {
      return [sym("zext"), sym("i64"), ld];
    }
  } else if (((w === 8n) && (extraOff === 0n))) {
    return [sym("load"), sym("i64"), ptr, idx];
  } else if (((!(sp === null)) && (tail(sp) > 0n))) {
    return [sym("xa-s-load-w"), w, tail(sp), sym("none"), ptr, slen, head(sp)];
  } else if (((!(sp === null)) && ((w === 2n) || (w === 4n)))) {
    return [sym("zext"), sym("i64"), [sym("load"), ms, [sym("ptr+"), ptr, head(sp)], 0n]];
  } else if ((extraOff === 0n)) {
    if ((w === 8n)) {
      return [sym("load"), sym("i64"), ptr, idx];
    } else if ((w === 1n)) {
      return [sym("zext"), sym("i64"), [sym("load"), sym("i8"), ptr, idx]];
    } else {
      return [sym("xa-s-load-w"), w, 0n, sym("none"), ptr, slen, idx];
    }
  } else {
    return [sym("xa-s-load-w"), w, extraOff, sym("none"), ptr, slen, idx];
  }
}

/** Emits a proven-in-bounds slice store, sharing `ptr+` base pointers and dropping `l.ugt` when value range is proven. */
export function xaAirRtSEmitElidedStore(w: unknown, extraOff: unknown, sl: unknown, idxSrc: unknown, idx: unknown, valSrc: unknown, val: unknown, env: unknown, fs: unknown): unknown {
  const ptr = head(sl);
  const slen = nth(1n, sl);
  const ms = xaAirRtSMemSym(w);
  const vmax = xaAirRtSVmax(w);
  const litOk = (
    al_bool((vmax >= 0n)) &&
    (numberp(val) && (al_bool((!f64p(val))) && (al_bool((val >= 0n)) && al_bool((val <= vmax)))))
  );
  const valOk = (
    (w === 8n)
      ? true
      : (al_truthy(litOk) ? litOk : xaAirRtSValInRangeP(valSrc, vmax, env, fs, 8n))
  );
  const sp = xaAirRtSSplitBaseOff(idxSrc, extraOff, w, env, fs);
  const vform = ((w === 8n) ? val : [sym("trunc"), ms, val]);
  if ((al_truthy(valOk) && (!(sp === null)) && al_eq(head(sp), sym("const")))) {
    return [sym("store"), ms, ptr, tail(sp), vform];
  } else if (((!(sp === null)) && al_eq(head(sp), sym("const")))) {
    if ((w === 1n)) {
      return [sym("xa-s-byte-put"), sym("none"), ptr, slen, tail(sp), val];
    } else {
      return [sym("xa-s-put-w"), w, 0n, sym("none"), ptr, slen, tail(sp), val];
    }
  } else if ((((w === 8n) || al_truthy(litOk)) && (!(sp === null)) && (tail(sp) > 0n))) {
    return [sym("xa-s-put-w"), w, tail(sp), sym("none"), ptr, slen, head(sp), val];
  } else if ((al_truthy(valOk) && (!(sp === null)) && ((tail(sp) > 0n) || (w === 2n) || (w === 4n)))) {
    return [sym("store"), ms, [sym("ptr+"), ptr, head(sp)], tail(sp), vform];
  } else if ((al_truthy(valOk) && (extraOff === 0n) && ((w === 1n) || (w === 8n)))) {
    return [sym("store"), ms, ptr, idx, vform];
  } else if (((!(sp === null)) && (tail(sp) > 0n))) {
    return [sym("xa-s-put-w"), w, tail(sp), sym("none"), ptr, slen, head(sp), val];
  } else if (((w === 1n) && (extraOff === 0n))) {
    return [sym("xa-s-byte-put"), sym("none"), ptr, slen, idx, val];
  } else {
    return [sym("xa-s-put-w"), w, extraOff, sym("none"), ptr, slen, idx, val];
  }
}

/**
 * Records proven natural base alignment (`2`, `4`, or `8` bytes) for slice `sl` only when `idx` is an integer literal
 * divisible by `w` (`idx mod w == 0`, so `(base | idx) & (w-1) == 0` / `(base + idx) & (w-1) == 0` strictly implies `base mod w == 0`).
 */
export function xaAirRtSAddMmioAlign(sl: unknown, idx: unknown, w: unknown, fs: unknown): unknown {
  if (((w >= 2n) && numberp(idx) && (!f64p(idx)) && (al_mod(idx, w) === 0n))) {
    const n = symbolToString(nth(1n, sl));
    const z = xaAirRtSZero();
    const fs1 = xaAirRtSFactAdd(fs, ("xa-s-al2-" + n), z, 0n);
    const fs2 = ((w >= 4n) ? xaAirRtSFactAdd(fs1, ("xa-s-al4-" + n), z, 0n) : fs1);
    if ((w === 8n)) {
      return xaAirRtSFactAdd(fs2, ("xa-s-al8-" + n), z, 0n);
    } else {
      return fs2;
    }
  } else {
    return fs;
  }
}

/** True when `fs` already proves slice `sl` is naturally `w`-byte aligned and `idx` is an aligned constant offset. */
export function xaAirRtSMmioAlignedP(sl: unknown, idx: unknown, w: unknown, fs: unknown): unknown {
  return (
    (w === 1n)
      ? true
      : (
        numberp(idx)
          ? (
            (!f64p(idx))
              ? (
                (al_mod(idx, w) === 0n)
                  ? xaAirRtSDirectP(fs, (((w === 8n) ? "xa-s-al8-" : ((w === 4n) ? "xa-s-al4-" : "xa-s-al2-")) + symbolToString(nth(1n, sl))), xaAirRtSZero(), 0n)
                  : null
              )
              : null
          )
          : null
      )
  );
}

/** Describes a checked read as (slice index span width), or nil for a different expression. */
export function xaAirRtSReadSpan(e: unknown, env: unknown): unknown {
  if ((!pairp(e))) {
    return null;
  } else if (al_truthy(xaAirRtSFormP(e, 3n))) {
    const op = head(e);
    if (al_eq(op, sym("at"))) {
      return [nth(1n, e), nth(2n, e), 1n, 1n];
    } else if (al_eq(op, sym("load-u16"))) {
      return [nth(1n, e), nth(2n, e), 2n, 2n];
    } else if (al_eq(op, sym("load-u32"))) {
      return [nth(1n, e), nth(2n, e), 4n, 4n];
    } else if (al_eq(op, sym("load-u64"))) {
      return [nth(1n, e), nth(2n, e), 8n, 8n];
    } else if (al_eq(op, sym("mmio-load-u8"))) {
      return [nth(1n, e), nth(2n, e), 1n, 1n];
    } else if (al_eq(op, sym("mmio-load-u16"))) {
      return [nth(1n, e), nth(2n, e), 2n, 2n];
    } else if (al_eq(op, sym("mmio-load-u32"))) {
      return [nth(1n, e), nth(2n, e), 4n, 4n];
    } else if (al_eq(op, sym("mmio-load-u64"))) {
      return [nth(1n, e), nth(2n, e), 8n, 8n];
    } else if (al_eq(op, sym("atomic-load-acq-u64"))) {
      return [nth(1n, e), nth(2n, e), 8n, 8n];
    } else {
      return null;
    }
  } else if ((al_eq(head(e), sym("atomic-xadd-u64!")) && al_truthy(xaAirRtSFormP(e, 4n)))) {
    return [nth(1n, e), nth(2n, e), 8n, 8n];
  } else if ((al_eq(head(e), sym("atomic-cas-u64!")) && al_truthy(xaAirRtSFormP(e, 5n)))) {
    return [nth(1n, e), nth(2n, e), 8n, 8n];
  } else if ((al_eq(head(e), sym("field-get")) && al_truthy(xaAirRtSFormP(e, 5n)))) {
    const fld = xaAirRtSLookupField(nth(1n, e), nth(2n, e), env);
    return [nth(3n, e), nth(4n, e), (nth(0n, fld) + nth(1n, fld)), nth(1n, fld)];
  } else {
    return null;
  }
}

/**
 * Learns the minimum length and index bounds on the continuation of a checked access.
 * Linearization uses entry facts; the caller ensures neither operand is shadowed in fs.
 */
export function xaAirRtSAfterAccess(sl: unknown, index: unknown, span: unknown, env: unknown, entry: unknown, fs: unknown): unknown {
  const n = symbolToString(nth(1n, sl));
  const z = xaAirRtSZero();
  const idx = xaAirRtSRelLin(index, env, entry);
  const next = xaAirRtSFactAdd(fs, z, n, (0n - span));
  if ((idx === null)) {
    return next;
  } else {
    return xaAirRtSFactAdd(xaAirRtSFactAdd(next, z, head(idx), tail(idx)), head(idx), n, (0n - (tail(idx) + span)));
  }
}

/** Worklist walk learning bounds and MMIO alignment from strictly evaluated checked reads (never into if/and/or). */
export function xaAirRtSAfterReadLoop(stk: unknown, env: unknown, entry: unknown, fs: unknown): unknown {
  if ((stk === null)) {
    return fs;
  } else {
    const e = head(stk);
    const rest = tail(stk);
    const span = xaAirRtSReadSpan(e, env);
    if ((!(span === null))) {
      const sl = xaAirRtSSlice(head(span), env);
      const op = head(e);
      const fs1 = xaAirRtSAfterAccess(sl, nth(1n, span), nth(2n, span), env, entry, fs);
      const fs2 = (al_eq(op, sym("mmio-load-u16")) ? xaAirRtSAddMmioAlign(sl, nth(1n, span), 2n, fs1) : (al_eq(op, sym("mmio-load-u32")) ? xaAirRtSAddMmioAlign(sl, nth(1n, span), 4n, fs1) : ((al_eq(op, sym("mmio-load-u64")) ||
        al_eq(op, sym("atomic-load-acq-u64")) ||
        al_eq(op, sym("atomic-xadd-u64!")) ||
        al_eq(op, sym("atomic-cas-u64!"))) ? xaAirRtSAddMmioAlign(sl, nth(1n, span), 8n, fs1) : fs1)));
      return xaAirRtSAfterReadLoop(cons(nth(1n, span), rest), env, entry, fs2);
    } else if ((pairp(e) && al_truthy(xaAirProperListP(e)))) {
      const op = head(e);
      const n = xaListLen(e);
      if (((n === 2n) && al_truthy(xaAirRtSUnopP(op)))) {
        return xaAirRtSAfterReadLoop(cons(nth(1n, e), rest), env, entry, fs);
      } else if (((n === 3n) && (al_truthy(xaAirRtSBinopP(op)) || al_truthy(xaAirRtSShiftP(op))))) {
        return xaAirRtSAfterReadLoop(cons(nth(1n, e), cons(nth(2n, e), rest)), env, entry, fs);
      } else {
        return xaAirRtSAfterReadLoop(rest, env, entry, fs);
      }
    } else {
      return xaAirRtSAfterReadLoop(rest, env, entry, fs);
    }
  }
}

/** Learn from strictly evaluated checked reads (and MMIO alignment), never from unchecked or conditional subexpressions. */
export function xaAirRtSAfterRead(e: unknown, env: unknown, entry: unknown, fs: unknown): unknown {
  return xaAirRtSAfterReadLoop([e], env, entry, fs);
}

/** Expands sequential let* scalar bindings left-to-right, returning (bindings env facts names). */
export function xaAirRtSBindings(bs: unknown, env: unknown, fs: unknown, acc: unknown, names: unknown): unknown {
  if ((bs === null)) {
    return [reverse(acc), env, fs, names];
  } else {
    const b = head(bs);
    const valid = (
      (al_truthy(xaAirRtSFormP(b, 3n)) && al_eq(nth(1n, b), sym("i64")))
        ? true
        : (() => { throw new Error("Alien-S: expected (name i64 initializer)"); })()
    );
    const nm = xaAirRtSName(head(b));
    const e = nth(2n, b);
    const init = xaAirRtSExpr(e, sym("i64"), env, fs);
    return xaAirRtSBindings(tail(bs), xaSbPut(nm, sym("i64"), env), xaAirRtSAssign(xaAirRtSAfterRead(e, env, fs, fs), nm, e, env), cons([head(b), sym("i64"), init], acc), cons(nm, names));
  }
}

/**
 * Expand parallel let bindings in outer-env, rejecting duplicate names in the same binding list.
 * Initializers expand under the entry facts fs0 (they read the outer scope); fs accumulates the bindings.
 * Returns (bindings body-env facts names); an initializer naming an earlier sibling records no facts.
 */
export function xaAirRtSLetBindings(bs: unknown, outerEnv: unknown, bodyEnv: unknown, fs0: unknown, fs: unknown, seen: unknown, acc: unknown, syms: unknown): unknown {
  if ((bs === null)) {
    return [reverse(acc), bodyEnv, fs, xaAirRtSSymNames(syms, null)];
  } else {
    const b = head(bs);
    const valid = (
      (al_truthy(xaAirRtSFormP(b, 3n)) && al_eq(nth(1n, b), sym("i64")))
        ? true
        : (() => { throw new Error("Alien-S: expected (name i64 initializer)"); })()
    );
    const nm = xaAirRtSName(head(b));
    const dup = (
      (xaSbGet(nm, seen) === null)
        ? true
        : (() => { throw new Error(("Alien-S: duplicate let binding " + nm)); })()
    );
    const e = nth(2n, b);
    const init = xaAirRtSExpr(e, sym("i64"), outerEnv, fs0);
    const fs1 = (
      al_truthy(xaAirRtSMentionsP([e], syms))
        ? xaAirRtSElim(fs, nm)
        : xaAirRtSAssign(xaAirRtSAfterRead(e, outerEnv, fs0, fs), nm, e, outerEnv)
    );
    return xaAirRtSLetBindings(tail(bs), outerEnv, xaSbPut(nm, sym("i64"), bodyEnv), fs0, fs1, xaSbPut(nm, true, seen), cons([head(b), sym("i64"), init], acc), cons(head(b), syms));
  }
}

/** Converts bound symbols to their name strings. */
export function xaAirRtSSymNames(syms: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return acc;
  } else {
    return xaAirRtSSymNames(tail(syms), cons(symbolToString(head(syms)), acc));
  }
}

/**
 * Expands statements in order, threading facts; returns (stmts facts exits brk).
 * After a statement that never falls through, the rest is unreachable and keeps the earlier facts.
 */
export function xaAirRtSStmts(xs: unknown, env: unknown, fs: unknown, brk: unknown, acc: unknown, exits: unknown): unknown {
  if ((xs === null)) {
    return [reverse(acc), fs, exits, brk];
  } else {
    const ys = xaAirRtSBlRetPair(xs, env);
    const r = xaAirRtSStmt(head(ys), env, fs, brk);
    return xaAirRtSStmts(tail(ys), env, (al_truthy(nth(2n, r)) ? fs : nth(1n, r)), nth(3n, r), cons(nth(0n, r), acc), (al_truthy(exits) ? exits : nth(2n, r)));
  }
}

/** Expands a let/let* body and leaves its scope: facts about the bound names are forgotten (also at breaks inside). */
export function xaAirRtSScope(head_2: unknown, b: unknown, body: unknown, brk: unknown): unknown {
  const r = xaAirRtSStmts(body, nth(1n, b), nth(2n, b), brk, null, null);
  const names = nth(3n, b);
  return [
    cons(head_2, cons(nth(0n, b), nth(0n, r))),
    xaAirRtSElimAll(nth(1n, r), names),
    nth(2n, r),
    xaAirRtSBrkElim(nth(3n, r), brk, names, null)
  ];
}

/** Expands one if arm as a single statement, returning (stmt facts exits brk) like xa-air-rt-s-stmt. */
export function xaAirRtSArm(x: unknown, env: unknown, fs: unknown, brk: unknown): unknown {
  const r = xaAirRtSStmts([x], env, fs, brk, null, null);
  return [head(nth(0n, r)), nth(1n, r), nth(2n, r), nth(3n, r)];
}

/**
 * Returns `(i-sym k bound-form bound-atom)` when `c` is `(<=|< (+ i K) bound)` (or `(+ K i)`) with `1 <= K <= 4096`
 * and loop-invariant `i64` `bound` (local symbol or `(len s)`), else `nil`.
 */
// local
function xaAirRtSMatchAddCmp(c: unknown, env: unknown, assigned: unknown): unknown {
  if ((!(al_truthy(xaAirRtSFormP(c, 3n)) &&
    (al_eq(head(c), sym("<=")) || al_eq(head(c), sym("<"))) &&
    al_truthy(xaAirRtSFormP(nth(1n, c), 3n)) &&
    al_eq(head(nth(1n, c)), sym("+"))))) {
    return null;
  } else {
    const lhs = nth(1n, c);
    const rhs = nth(2n, c);
    const a = nth(1n, lhs);
    const b = nth(2n, lhs);
    const ik = ((symbolp(a) &&
      al_eq(xaAirRtSBinding(a, env), sym("i64")) &&
      numberp(b) &&
      (!f64p(b)) &&
      (b >= 1n) &&
      (b <= 4096n)) ? cons(a, b) : ((symbolp(b) &&
      al_eq(xaAirRtSBinding(b, env), sym("i64")) &&
      numberp(a) &&
      (!f64p(a)) &&
      (a >= 1n) &&
      (a <= 4096n)) ? cons(b, a) : null));
    if ((ik === null)) {
      return null;
    } else {
      const bat = ((symbolp(rhs) &&
        al_eq(xaAirRtSBinding(rhs, env), sym("i64")) &&
        (!(al_truthy(xaAirRtInListP(symbolToString(rhs), assigned))))) ? symbolToString(rhs) : ((al_truthy(xaAirRtSFormP(rhs, 2n)) && al_eq(head(rhs), sym("len")) && symbolp(nth(1n, rhs))) ? (() => {
        const e = xaSbGet(symbolToString(nth(1n, rhs)), env);
        if (((!(e === null)) && pairp(tail(e)))) {
          return symbolToString(nth(1n, tail(e)));
        } else {
          return null;
        }
      })() : null));
      if ((bat === null)) {
        return null;
      } else {
        return [head(ik), tail(ik), rhs, bat];
      }
    }
  }
}

/** Rewrites `(<=|< (+ i K) bound)` to `(<=|< i (- bound K))` when `fs` proves neither `i + K` nor `bound - K` wraps. */
// local
function xaAirRtSRewriteAddCmp(c: unknown, env: unknown, fs: unknown, assigned: unknown): unknown {
  const m = xaAirRtSMatchAddCmp(c, env, assigned);
  if (((!(m === null)) &&
    al_truthy(xaAirRtSRoomP(fs, symbolToString(nth(0n, m)), nth(1n, m))) &&
    al_truthy(xaAirRtSRoomP(fs, nth(3n, m), (0n - nth(1n, m)))))) {
    return [head(c), nth(0n, m), [sym("-"), nth(2n, m), nth(1n, m)]];
  } else {
    return c;
  }
}

/** Expands a while loop: candidate invariants that fail at the end of the body are dropped and the body re-expanded. */
export function xaAirRtSWhileFix(x: unknown, env: unknown, base: unknown, cands: unknown, brk: unknown, assigned: unknown): unknown {
  const head_2 = xaAirRtSFactAddAll(base, cands);
  const c0 = xaAirRtSRewriteAddCmp(xaAirRtSFoldAnd(nth(1n, x), env, head_2), env, head_2, assigned);
  const c = xaAirRtSExpr(c0, sym("bool"), env, head_2);
  const r = xaAirRtSStmts(tail(tail(x)), env, xaAirRtSCondFacts(nth(1n, x), true, env, head_2), null, null, null);
  const kept = (al_truthy(nth(2n, r)) ? cands : xaAirRtSProvable(nth(1n, r), cands, null));
  if ((xaListLen(kept) < xaListLen(cands))) {
    return xaAirRtSWhileFix(x, env, base, kept, brk, assigned);
  } else {
    return [
      cons(sym("while"), cons(c, nth(0n, r))),
      xaAirRtSJoinAll(nth(3n, r), xaAirRtSCondFacts(nth(1n, x), null, env, head_2)),
      null,
      brk
    ];
  }
}

/**
 * Expands a checked aligned 64-bit atomic slice op (`atomic-load-acq-u64`, `atomic-store-rel-u64!`,
 * `atomic-cas-u64!`, `atomic-xadd-u64!`), reusing BCE bounds mode and proven 8-byte alignment facts from `fs`.
 */
export function xaAirRtSAtomicForm(x: unknown, env: unknown, fs: unknown): unknown {
  const op = head(x);
  const isLd = al_eq(op, sym("atomic-load-acq-u64"));
  const sl = (al_truthy(isLd) ? xaAirRtSSlice(nth(1n, x), env) : xaAirRtSMutSlice(nth(1n, x), env));
  const mode = xaAirRtSCheckMode(nth(2n, x), sl, 8n, env, fs);
  const idx = xaAirRtSExpr(nth(2n, x), sym("i64"), env, fs);
  const alP = xaAirRtSMmioAlignedP(sl, idx, 8n, fs);
  const tag = cons(alP, mode);
  const baseArgs = [tag, head(sl), nth(1n, sl), nth(3n, sl), idx];
  if (al_truthy(isLd)) {
    if ((al_truthy(alP) && al_eq(mode, sym("none")))) {
      return [sym("load-acq"), sym("i64"), head(sl), idx];
    } else {
      return cons(sym("xa-s-atomic-load"), baseArgs);
    }
  } else if (al_eq(op, sym("atomic-store-rel-u64!"))) {
    const val = xaAirRtSExpr(nth(3n, x), sym("i64"), env, fs);
    if ((al_truthy(alP) && al_eq(mode, sym("none")))) {
      return [sym("store-rel"), sym("i64"), head(sl), idx, val];
    } else {
      return cons(sym("xa-s-atomic-store"), append(baseArgs, [val]));
    }
  } else if (al_eq(op, sym("atomic-xadd-u64!"))) {
    const delta = xaAirRtSExpr(nth(3n, x), sym("i64"), env, fs);
    if ((al_truthy(alP) && al_eq(mode, sym("none")))) {
      return [sym("xadd"), sym("i64"), head(sl), idx, delta];
    } else {
      return cons(sym("xa-s-atomic-xadd"), append(baseArgs, [delta]));
    }
  } else {
    const exp = xaAirRtSExpr(nth(3n, x), sym("i64"), env, fs);
    const des = xaAirRtSExpr(nth(4n, x), sym("i64"), env, fs);
    return cons(sym("xa-s-atomic-cas"), append(baseArgs, [exp, des]));
  }
}

/**
 * Keeps the slice's raw ABI base for alignment and selects residual bounds mode from `fs`.
 * Emits a direct volatile load when bounds and natural base+offset alignment are already proven in `fs`.
 */
export function xaAirRtSMmioForm(x: unknown, env: unknown, fs: unknown, writeP: unknown): unknown {
  const op = head(x);
  const w = ((al_eq(op, sym("mmio-load-u8")) || al_eq(op, sym("mmio-put-u8!"))) ? 1n : ((al_eq(op, sym("mmio-load-u16")) || al_eq(op, sym("mmio-put-u16!"))) ? 2n : ((al_eq(op, sym("mmio-load-u32")) || al_eq(op, sym("mmio-put-u32!"))) ? 4n : 8n)));
  const sl = (al_truthy(writeP) ? xaAirRtSMutSlice(nth(1n, x), env) : xaAirRtSSlice(nth(1n, x), env));
  const mode = xaAirRtSCheckMode(nth(2n, x), sl, w, env, fs);
  const idx = xaAirRtSExpr(nth(2n, x), sym("i64"), env, fs);
  const args = [cons(w, mode), head(sl), nth(1n, sl), nth(3n, sl), idx];
  if (al_truthy(writeP)) {
    return cons(sym("xa-s-mmio-put"), append(args, [xaAirRtSExpr(nth(3n, x), sym("i64"), env, fs)]));
  } else if ((al_eq(mode, sym("none")) && al_truthy(xaAirRtSMmioAlignedP(sl, idx, w, fs)))) {
    if ((w === 8n)) {
      return [sym("load-vol"), sym("i64"), head(sl), idx];
    } else {
      return [sym("zext"), sym("i64"), [sym("load-vol"), xaAirRtSMemSym(w), head(sl), idx]];
    }
  } else {
    return cons(sym("xa-s-mmio-load"), args);
  }
}

/**
 * Typechecks and expands one statement; returns (stmt facts exits brk), where brk lists break-point facts
 * of the innermost while (or is 'none outside loops) and exits is true when control never falls through.
 */
export function xaAirRtSStmt(x: unknown, env: unknown, fs: unknown, brk: unknown): unknown {
  if ((!(pairp(x) && al_truthy(xaAirProperListP(x))))) {
    throw new Error("Alien-S: expected a statement");
  } else {
    const op = head(x);
    const n = xaListLen(x);
    if ((al_eq(op, sym("return")) && (n === 2n))) {
      return [[sym("ret"), xaAirRtSExpr(nth(1n, x), sym("i64"), env, fs)], fs, true, brk];
    } else if ((al_eq(op, sym("set!")) && (n === 3n))) {
      const v = nth(1n, x);
      if (al_eq(xaAirRtSBinding(v, env), sym("i64"))) {
        return [
          [sym("set!"), v, xaAirRtSExpr(nth(2n, x), sym("i64"), env, fs)],
          xaAirRtSAssign(xaAirRtSAfterRead(nth(2n, x), env, fs, fs), symbolToString(v), nth(2n, x), env),
          null,
          brk
        ];
      } else {
        throw new Error("Alien-S: slice parameters cannot be assigned");
      }
    } else if ((al_eq(op, sym("put!")) && (n === 4n))) {
      const sl = xaAirRtSMutSlice(nth(1n, x), env);
      const idx = xaAirRtSExpr(nth(2n, x), sym("i64"), env, fs);
      const fs1 = xaAirRtSAfterRead(nth(2n, x), env, fs, fs);
      const val = xaAirRtSExpr(nth(3n, x), sym("i64"), env, fs1);
      const fs2 = xaAirRtSAfterRead(nth(3n, x), env, fs1, fs1);
      const mode = xaAirRtSCheckMode(nth(2n, x), sl, 1n, env, fs1);
      return [
        (
          al_eq(mode, sym("none"))
            ? xaAirRtSEmitElidedStore(1n, 0n, sl, nth(2n, x), idx, nth(3n, x), val, env, fs1)
            : [sym("xa-s-byte-put"), mode, head(sl), nth(1n, sl), idx, val]
        ),
        xaAirRtSAfterAccess(sl, nth(2n, x), 1n, env, fs2, fs2),
        null,
        brk
      ];
    } else if (((al_eq(op, sym("put-u16!")) || al_eq(op, sym("put-u32!")) || al_eq(op, sym("put-u64!"))) &&
      (n === 4n))) {
      const w = (al_eq(op, sym("put-u16!")) ? 2n : (al_eq(op, sym("put-u32!")) ? 4n : 8n));
      const sl = xaAirRtSMutSlice(nth(1n, x), env);
      const idx = xaAirRtSExpr(nth(2n, x), sym("i64"), env, fs);
      const fs1 = xaAirRtSAfterRead(nth(2n, x), env, fs, fs);
      const val = xaAirRtSExpr(nth(3n, x), sym("i64"), env, fs1);
      const fs2 = xaAirRtSAfterRead(nth(3n, x), env, fs1, fs1);
      const mode = xaAirRtSCheckMode(nth(2n, x), sl, w, env, fs1);
      return [
        (
          al_eq(mode, sym("none"))
            ? xaAirRtSEmitElidedStore(w, 0n, sl, nth(2n, x), idx, nth(3n, x), val, env, fs1)
            : [sym("xa-s-put-w"), w, 0n, mode, head(sl), nth(1n, sl), idx, val]
        ),
        xaAirRtSAfterAccess(sl, nth(2n, x), w, env, fs2, fs2),
        null,
        brk
      ];
    } else if ((al_truthy(xaAirRtInListP(
        op,
        [sym("mmio-put-u8!"), sym("mmio-put-u16!"), sym("mmio-put-u32!"), sym("mmio-put-u64!")]
      )) &&
      (n === 4n))) {
      const w = (al_eq(op, sym("mmio-put-u8!")) ? 1n : (al_eq(op, sym("mmio-put-u16!")) ? 2n : (al_eq(op, sym("mmio-put-u32!")) ? 4n : 8n)));
      const sl = xaAirRtSMutSlice(nth(1n, x), env);
      return [
        xaAirRtSMmioForm(x, env, fs, true),
        xaAirRtSAddMmioAlign(sl, nth(2n, x), w, xaAirRtSAfterAccess(sl, nth(2n, x), w, env, fs, fs)),
        null,
        brk
      ];
    } else if (al_truthy(xaAirRtSIsaStmtP(op))) {
      return [xaAirRtSExpandIsaStmt(x, env, fs), fs, null, brk];
    } else if ((al_eq(op, sym("let-mv")) && (n >= 4n) && al_truthy(xaAirProperListP(nth(1n, x))))) {
      return xaAirRtSExpandLetMv(x, env, fs, brk);
    } else if ((((al_eq(op, sym("atomic-store-rel-u64!")) || al_eq(op, sym("atomic-xadd-u64!"))) && (n === 4n)) ||
      (al_eq(op, sym("atomic-cas-u64!")) && (n === 5n)))) {
      const sl = xaAirRtSMutSlice(nth(1n, x), env);
      return [
        xaAirRtSAtomicForm(x, env, fs),
        xaAirRtSAddMmioAlign(sl, nth(2n, x), 8n, xaAirRtSAfterAccess(sl, nth(2n, x), 8n, env, fs, fs)),
        null,
        brk
      ];
    } else if (((n === 1n) &&
      al_truthy(xaAirRtInListP(op, [sym("fence-acq"), sym("fence-rel"), sym("fence-seq")])))) {
      return [
        [
          sym("fence"),
          (al_eq(op, sym("fence-acq")) ? sym("io-acq") : (al_eq(op, sym("fence-rel")) ? sym("io-rel") : sym("io-seq")))
        ],
        fs,
        null,
        brk
      ];
    } else if ((al_eq(op, sym("field-put!")) && (n === 6n))) {
      const fld = xaAirRtSLookupField(nth(1n, x), nth(2n, x), env);
      const off = nth(0n, fld);
      const w = nth(1n, fld);
      const sl = xaAirRtSMutSlice(nth(3n, x), env);
      const idx = xaAirRtSExpr(nth(4n, x), sym("i64"), env, fs);
      const fs1 = xaAirRtSAfterRead(nth(4n, x), env, fs, fs);
      const val = xaAirRtSExpr(nth(5n, x), sym("i64"), env, fs1);
      const fs2 = xaAirRtSAfterRead(nth(5n, x), env, fs1, fs1);
      const mode = xaAirRtSCheckMode(nth(4n, x), sl, (off + w), env, fs1);
      return [
        (
          al_eq(mode, sym("none"))
            ? xaAirRtSEmitElidedStore(w, off, sl, nth(4n, x), idx, nth(5n, x), val, env, fs1)
            : [sym("xa-s-put-w"), w, off, mode, head(sl), nth(1n, sl), idx, val]
        ),
        xaAirRtSAfterAccess(sl, nth(4n, x), (off + w), env, fs2, fs2),
        null,
        brk
      ];
    } else if ((al_eq(op, sym("break")) && (n === 1n))) {
      if (al_eq(brk, sym("none"))) {
        throw new Error("Alien-S: break outside while");
      } else {
        return [[sym("break")], fs, true, cons(fs, brk)];
      }
    } else if ((al_eq(op, sym("let")) && (n >= 3n) && al_truthy(xaAirProperListP(nth(1n, x))))) {
      return xaAirRtSScope(sym("let"), xaAirRtSLetBindings(nth(1n, x), env, env, fs, fs, new Map(), null, null), tail(tail(x)), brk);
    } else if ((al_eq(op, sym("let*")) && (n >= 3n) && al_truthy(xaAirProperListP(nth(1n, x))))) {
      return xaAirRtSScope(sym("let*"), xaAirRtSBindings(nth(1n, x), env, fs, null, null), tail(tail(x)), brk);
    } else if ((al_eq(op, sym("if")) && ((n === 3n) || (n === 4n)))) {
      const c = xaAirRtSExpr(xaAirRtSFoldCond(nth(1n, x), env, fs), sym("bool"), env, fs);
      const rt = xaAirRtSArm(nth(2n, x), env, xaAirRtSCondFacts(nth(1n, x), true, env, fs), brk);
      const fe = xaAirRtSCondFacts(nth(1n, x), null, env, fs);
      const re = ((n === 4n) ? xaAirRtSArm(nth(3n, x), env, fe, nth(3n, rt)) : [null, fe, null, nth(3n, rt)]);
      const ext = nth(2n, rt);
      const exe = nth(2n, re);
      return [
        xaAirRtSEmitIfFused(c, nth(0n, rt), nth(0n, re), al_bool((n === 4n))),
        ((al_truthy(ext) && al_truthy(exe)) ? fs : (al_truthy(ext) ? nth(1n, re) : (al_truthy(exe) ? nth(1n, rt) : xaAirRtSJoin(nth(1n, rt), nth(1n, re))))),
        (al_truthy(ext) ? exe : null),
        nth(3n, re)
      ];
    } else if ((al_eq(op, sym("while")) && (n >= 3n))) {
      return xaAirRtSWhile(x, env, fs, brk);
    } else if (al_eq(op, sym("progn"))) {
      const r = xaAirRtSStmts(tail(x), env, fs, brk, null, null);
      return [cons(sym("progn"), nth(0n, r)), nth(1n, r), nth(2n, r), nth(3n, r)];
    } else {
      throw new Error("Alien-S: unsupported statement or wrong operand count");
    }
  }
}

/** True when x is an integer literal in the i64 range (the only literals xa-air-rt-s-expr-type accepts). */
export function xaAirRtSI64LitP(x: unknown): unknown {
  return (
    numberp(x) &&
    (
      al_bool((!f64p(x))) &&
      (al_bool((x >= -9223372036854775808n)) && al_bool((x <= 9223372036854775807n)))
    )
  );
}

/** True when x is an integer literal or an i64 local: an operand that costs nothing to evaluate and cannot trap. */
export function xaAirRtSBlAtomP(x: unknown, env: unknown): unknown {
  if (numberp(x)) {
    return xaAirRtSI64LitP(x);
  } else if ((symbolp(x) && (!(x === null)) && (!(al_eq(x, true))))) {
    const e = xaSbGet(symbolToString(x), env);
    return (al_bool((!(e === null))) && al_eq(tail(e), sym("i64")));
  } else {
    return null;
  }
}

/** True when x is an atom or one total ALU operation over atoms (no slice access or call, so evaluating it never traps). */
export function xaAirRtSBlTermP(x: unknown, env: unknown): unknown {
  if (al_truthy(xaAirRtSBlAtomP(x, env))) {
    return true;
  } else if ((al_truthy(xaAirRtSFormP(x, 2n)) && al_truthy(xaAirRtSUnopP(head(x))))) {
    return xaAirRtSBlAtomP(nth(1n, x), env);
  } else if ((al_truthy(xaAirRtSFormP(x, 3n)) &&
    (al_truthy(xaAirRtInListP(
        head(x),
        [sym("+"), sym("-"), sym("*"), sym("bit-and"), sym("bit-or"), sym("bit-xor")]
      )) ||
      al_truthy(xaAirRtSShiftP(head(x)))))) {
    return (al_truthy(xaAirRtSBlAtomP(nth(1n, x), env)) ? xaAirRtSBlAtomP(nth(2n, x), env) : null);
  } else {
    return null;
  }
}

/** Worklist check for xa-air-rt-s-bl-cond-p: k counts the comparisons seen so far (at most 4 are eager). */
export function xaAirRtSBlCondLoop(stk: unknown, env: unknown, k: unknown): unknown {
  if ((k > 4n)) {
    return null;
  } else if ((stk === null)) {
    return true;
  } else {
    const c = head(stk);
    if ((!(pairp(c) && al_truthy(xaAirProperListP(c))))) {
      return null;
    } else if ((al_eq(head(c), sym("not")) && al_truthy(xaAirRtSFormP(c, 2n)))) {
      return xaAirRtSBlCondLoop(cons(nth(1n, c), tail(stk)), env, k);
    } else if (((al_eq(head(c), sym("and")) || al_eq(head(c), sym("or"))) && (xaListLen(c) >= 2n))) {
      return xaAirRtSBlCondLoop(xaAppendFast(tail(c), tail(stk)), env, k);
    } else if ((al_truthy(xaAirRtSFormP(c, 3n)) &&
      al_truthy(xaAirRtInListP(
        head(c),
        [
          sym("<"),
          sym("<="),
          sym(">"),
          sym(">="),
          sym("="),
          sym("!="),
          sym("u<"),
          sym("u<="),
          sym("u>"),
          sym("u>=")
        ]
      )))) {
      return (
        al_truthy(xaAirRtSBlTermP(nth(1n, c), env))
          ? (
            al_truthy(xaAirRtSBlTermP(nth(2n, c), env))
              ? xaAirRtSBlCondLoop(tail(stk), env, al_wrap((k + 1n)))
              : null
          )
          : null
      );
    } else {
      return null;
    }
  }
}

/**
 * True when condition c is at most 4 comparisons of trap-free terms joined by and/or/not, so evaluating all of it
 * eagerly (no short circuit) has the same result and no effect.
 */
export function xaAirRtSBlCondP(c: unknown, env: unknown): unknown {
  return xaAirRtSBlCondLoop([c], env, 0n);
}

/** The comparison that holds exactly when `(op a b)` does not. */
export function xaAirRtSNegCmp(op: unknown): unknown {
  if (al_eq(op, sym("<"))) {
    return sym(">=");
  } else if (al_eq(op, sym(">="))) {
    return sym("<");
  } else if (al_eq(op, sym(">"))) {
    return sym("<=");
  } else if (al_eq(op, sym("<="))) {
    return sym(">");
  } else if (al_eq(op, sym("="))) {
    return sym("!=");
  } else if (al_eq(op, sym("!="))) {
    return sym("=");
  } else if (al_eq(op, sym("u<"))) {
    return sym("u>=");
  } else if (al_eq(op, sym("u>="))) {
    return sym("u<");
  } else if (al_eq(op, sym("u>"))) {
    return sym("u<=");
  } else {
    return sym("u>");
  }
}

/**
 * Expands an eager condition (xa-air-rt-s-bl-cond-p) to an i64 that is 1 when c evaluates to pol and 0 otherwise:
 * each comparison (negated for pol false) becomes a zext bit and and/or become bitwise and/or (De Morgan).
 */
export function xaAirRtSBlBits(c: unknown, pol: unknown, env: unknown, fs: unknown): unknown {
  const op = head(c);
  if (al_eq(op, sym("not"))) {
    return xaAirRtSBlBits(nth(1n, c), al_bool((!al_truthy(pol))), env, fs);
  } else if ((al_eq(op, sym("and")) || al_eq(op, sym("or")))) {
    const bits = xaAirRtSBlBitsArgs(tail(c), pol, env, fs, null);
    return xaAirRtSBlFold((al_eq(al_eq(op, sym("and")), pol) ? sym("and") : sym("or")), head(bits), tail(bits));
  } else {
    return [
      sym("zext"),
      sym("i64"),
      xaAirRtSExpr((al_truthy(pol) ? c : [xaAirRtSNegCmp(op), nth(1n, c), nth(2n, c)]), sym("bool"), env, fs)
    ];
  }
}

/** Folds expanded 0/1 operands into nested binary bitwise `(op (op a b) c)` forms (a single operand is itself). */
export function xaAirRtSBlFold(op: unknown, acc: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaAirRtSBlFold(op, [op, acc, head(xs)], tail(xs));
  }
}

/** Expands each operand of an eager and/or with xa-air-rt-s-bl-bits. */
export function xaAirRtSBlBitsArgs(xs: unknown, pol: unknown, env: unknown, fs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaAirRtSBlBitsArgs(tail(xs), pol, env, fs, cons(xaAirRtSBlBits(head(xs), pol, env, fs), acc));
  }
}

/** Branch-free `(if c a b)` for eager `c`: handles `{0, 2^k}` on all leaves, and `{-1, 1}` / 3-way `(-1, 1, 0)` on module leaves. */
export function xaAirRtSBlIf(c: unknown, a: unknown, b: unknown, env: unknown, fs: unknown): unknown {
  if ((!(al_truthy(xaAirRtSBlCondP(c, env))))) {
    return null;
  } else if (((!(xaSbGet("xa-s-fns", env) === null)) &&
    al_equal(a, -1n) &&
    al_truthy(xaAirRtSFormP(c, 3n)) &&
    al_eq(head(c), sym("<")) &&
    al_truthy(xaAirRtSFormP(b, 4n)) &&
    al_eq(head(b), sym("if")) &&
    al_equal(nth(2n, b), 1n) &&
    al_equal(nth(3n, b), 0n) &&
    al_truthy(xaAirRtSFormP(nth(1n, b), 3n)) &&
    al_eq(head(nth(1n, b)), sym(">")) &&
    al_equal(nth(1n, c), nth(1n, nth(1n, b))) &&
    al_equal(nth(2n, c), nth(2n, nth(1n, b))))) {
    return [sym("-"), xaAirRtSBlBits(nth(1n, b), true, env, fs), xaAirRtSBlBits(c, true, env, fs)];
  } else if ((!(al_truthy(xaAirRtSI64LitP(a)) && al_truthy(xaAirRtSI64LitP(b)) && (!(a === b))))) {
    return null;
  } else if (((a === 0n) || (b === 0n))) {
    const pol = al_bool((!(a === 0n)));
    const bit = (al_truthy(pol) ? a : b);
    const k = xaAirOptU64Pow2Exp(xaAirOptU64Wrap(bit));
    if ((bit === 1n)) {
      return xaAirRtSBlBits(c, pol, env, fs);
    } else if ((k >= 0n)) {
      return [sym("shl"), xaAirRtSBlBits(c, pol, env, fs), k];
    } else {
      return null;
    }
  } else if (((!(xaSbGet("xa-s-fns", env) === null)) &&
    (((a === -1n) && (b === 1n)) || ((a === 1n) && (b === -1n))))) {
    return [sym("-"), [sym("shl"), xaAirRtSBlBits(c, al_bool((a === 1n)), env, fs), 1n], 1n];
  } else {
    return null;
  }
}

/**
 * Rewrites `(if c (return a))` followed by `(return b)`, for integer literals a/b, into `(return (if c a b))`, which
 * xa-air-rt-s-bl-if can then expand branch-free; other statement lists are returned unchanged.
 */
export function xaAirRtSBlRetPair(xs: unknown, env: unknown): unknown {
  const s1 = head(xs);
  const s2 = (pairp(tail(xs)) ? head(tail(xs)) : null);
  if ((al_truthy(xaAirRtSFormP(s1, 3n)) &&
    al_eq(head(s1), sym("if")) &&
    al_truthy(xaAirRtSFormP(nth(2n, s1), 2n)) &&
    al_eq(head(nth(2n, s1)), sym("return")) &&
    al_truthy(xaAirRtSFormP(s2, 2n)) &&
    al_eq(head(s2), sym("return")) &&
    al_truthy(xaAirRtSI64LitP(nth(1n, nth(2n, s1)))) &&
    al_truthy(xaAirRtSI64LitP(nth(1n, s2))) &&
    al_truthy(xaAirRtSBlCondP(nth(1n, s1), env)))) {
    return cons([sym("return"), [sym("if"), nth(1n, s1), nth(1n, nth(2n, s1)), nth(1n, s2)]], tail(tail(xs)));
  } else {
    return xs;
  }
}

/** True when facts fs prove that eager condition c holds: assuming its negation leaves the facts contradictory. */
export function xaAirRtSProvenP(c: unknown, env: unknown, fs: unknown): unknown {
  return (
    al_truthy(xaAirRtSBlCondP(c, env))
      ? al_bool((!(al_truthy(xaAirRtSFeasibleP(xaAirRtSCondFacts(c, null, env, fs))))))
      : null
  );
}

/**
 * Drops the operands of a top-level `and` that the facts (plus the earlier operands) already prove, keeping at
 * least the last operand; c is unchanged when it is not an `and`. The result evaluates the same under fs.
 */
export function xaAirRtSFoldAnd(c: unknown, env: unknown, fs: unknown): unknown {
  if ((pairp(c) &&
    al_eq(head(c), sym("and")) &&
    al_truthy(xaAirProperListP(c)) &&
    (xaListLen(c) >= 3n))) {
    const kept = xaAirRtSFoldAndLoop(tail(c), env, fs, null);
    if ((kept === null)) {
      return head(reverse(tail(c)));
    } else if ((tail(kept) === null)) {
      return head(kept);
    } else {
      return cons(sym("and"), kept);
    }
  } else {
    return c;
  }
}

/** Keeps each operand of xs not proven by fs, threading every operand's facts left to right. */
export function xaAirRtSFoldAndLoop(xs: unknown, env: unknown, fs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaAirRtSFoldAndLoop(tail(xs), env, xaAirRtSCondFacts(head(xs), true, env, fs), (al_truthy(xaAirRtSProvenP(head(xs), env, fs)) ? acc : cons(head(xs), acc)));
  }
}

/** Counts the residual bounds guards (accesses with a mode other than none) in an expanded statement worklist. */
export function xaAirRtSGuardCount(stk: unknown, k: unknown): unknown {
  if ((stk === null)) {
    return k;
  } else if ((!pairp(head(stk)))) {
    return xaAirRtSGuardCount(tail(stk), k);
  } else {
    const f = head(stk);
    const hd = head(f);
    const mode = ((al_truthy(xaAirRtInListP(hd, [sym("xa-s-byte-at"), sym("xa-s-load-u64"), sym("xa-s-byte-put")])) &&
      pairp(tail(f))) ? nth(1n, f) : ((al_truthy(xaAirRtInListP(hd, [sym("xa-s-load-w"), sym("xa-s-put-w")])) && (xaListLen(f) >= 4n)) ? nth(3n, f) : ((al_truthy(xaAirRtInListP(
        hd,
        [
          sym("xa-s-mmio-load"),
          sym("xa-s-mmio-put"),
          sym("xa-s-atomic-load"),
          sym("xa-s-atomic-store"),
          sym("xa-s-atomic-cas"),
          sym("xa-s-atomic-xadd")
        ]
      )) &&
      pairp(tail(f)) &&
      pairp(nth(1n, f))) ? tail(nth(1n, f)) : sym("none"))));
    return xaAirRtSGuardCount(cons(head(f), cons(tail(f), tail(stk))), (al_eq(mode, sym("none")) ? k : al_wrap((k + 1n))));
  }
}

/** True when `sym` is proven equal to any symbol in `xs` under bounds facts `fs`. */
// local
function xaAirRtSSymEqAnyP(sym_2: unknown, xs: unknown, fs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(xaAirRtSSymEqP(sym_2, head(xs), fs))) {
    return true;
  } else {
    return xaAirRtSSymEqAnyP(sym_2, tail(xs), fs);
  }
}

/** True when atom `nm` is already proven to lie in `[0, 2^62 - 1]` under `fs`. */
// local
function xaAirRtSLenInRangeP(fs: unknown, nm: unknown): unknown {
  return (
    al_truthy(xaAirRtSProve(fs, xaAirRtSZero(), nm, 0n))
      ? xaAirRtSProve(fs, nm, xaAirRtSZero(), 4611686018427387903n)
      : null
  );
}

/** Length atoms (xa-s-len-NAME symbols) of the slices loop x mentions whose length fs does not prove in `[0, 2^62 - 1]`. */
export function xaAirRtSLoopLens(syms: unknown, env: unknown, fs: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return acc;
  } else {
    const e = xaSbGet(symbolToString(head(syms)), env);
    const ln = (((!(e === null)) && pairp(tail(e))) ? nth(1n, tail(e)) : null);
    return xaAirRtSLoopLens(tail(syms), env, fs, (
      ((ln === null) ||
        al_truthy(xaAirRtSSymEqAnyP(ln, acc, fs)) ||
        al_truthy(xaAirRtSLenInRangeP(fs, symbolToString(ln))))
        ? acc
        : cons(ln, acc)
    ));
  }
}

/** Also appends loop-invariant `bound` symbol of `(<=|< (+ i K) bound)` to `lens` when not proven in `[0, 2^62 - 1]`. */
// local
function xaAirRtSAddCondBound(c: unknown, env: unknown, fs: unknown, assigned: unknown, lens: unknown): unknown {
  const m = xaAirRtSMatchAddCmp(c, env, assigned);
  if (((!(m === null)) &&
    symbolp(nth(2n, m)) &&
    (!(al_truthy(xaAirRtSSymEqAnyP(nth(2n, m), lens, fs)))) &&
    (!(al_truthy(xaAirRtSLenInRangeP(fs, nth(3n, m))))))) {
    return cons(nth(2n, m), lens);
  } else {
    return lens;
  }
}

/** Adds `0 <= s <= 2^62 - 1` (`4611686018427387903`) for every symbol in `lens` to `fs`. */
export function xaAirRtSNonnegLens(lens: unknown, fs: unknown): unknown {
  if ((lens === null)) {
    return fs;
  } else {
    const nm = symbolToString(head(lens));
    const z = xaAirRtSZero();
    const fs1 = xaAirRtSFactAdd(fs, z, nm, 0n);
    const fs2 = xaAirRtSFactAdd(fs1, nm, z, 4611686018427387903n);
    return xaAirRtSNonnegLens(tail(lens), fs2);
  }
}

/** Folds a non-empty symbol list into nested routine-DSL bitwise `(or ...)` expressions. */
// local
function xaAirRtSOrSyms(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaAirRtSOrSyms(tail(xs), [sym("or"), acc, head(xs)]);
  }
}

/** Routine-DSL test that some symbol in `lens` lies outside `[0, 2^62 - 1]` (`(!= (shr (or l1 ...) 62) 0)`). */
export function xaAirRtSLensTest(lens: unknown): unknown {
  return [sym("!="), [sym("shr"), xaAirRtSOrSyms(tail(lens), head(lens)), 62n], 0n];
}

/** True when `rhs` is `(+ v step)` or `(+ step v)` matching `k` (`k == 0` accepts any literal `1..4096`; `k > 0` requires exact `k`). */
// local
function xaAirRtSStepRhsP(v: unknown, rhs: unknown, k: unknown): unknown {
  return (
    al_truthy(xaAirRtSFormP(rhs, 3n))
      ? (
        al_eq(head(rhs), sym("+"))
          ? (() => {
            const c = (al_eq(nth(1n, rhs), v) ? nth(2n, rhs) : (al_eq(nth(2n, rhs), v) ? nth(1n, rhs) : null));
            return (
              numberp(c)
                ? (
                  (!f64p(c))
                    ? ((k === 0n) ? (al_bool((c >= 1n)) && al_bool((c <= 4096n))) : al_equal(c, k))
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

/** Worklist check: returns `t` when `v` has >= 1 `set!` in `stk` and every `set!` matches `xa-air-rt-s-step-rhs-p` with `k`. */
// local
function xaAirRtSStepWalk(stk: unknown, v: unknown, k: unknown, seen: unknown): unknown {
  if ((stk === null)) {
    return seen;
  } else if ((!pairp(head(stk)))) {
    return xaAirRtSStepWalk(tail(stk), v, k, seen);
  } else {
    const f = head(stk);
    if ((al_eq(head(f), sym("set!")) && pairp(tail(f)) && al_eq(nth(1n, f), v))) {
      if ((al_truthy(xaAirRtSFormP(f, 3n)) && al_truthy(xaAirRtSStepRhsP(v, nth(2n, f), k)))) {
        return xaAirRtSStepWalk(tail(stk), v, k, true);
      } else {
        return null;
      }
    } else if (((al_eq(head(f), sym("let")) || al_eq(head(f), sym("let*"))) &&
      pairp(tail(f)) &&
      al_truthy(xaAirRtSBindsSymP(nth(1n, f), v)))) {
      return null;
    } else {
      return xaAirRtSStepWalk(cons(head(f), cons(tail(f), tail(stk))), v, k, seen);
    }
  }
}

/** Collects relevant monotonically-incremented `i64` IVs in `assigned` not yet proven `>= 0` in `fs`. */
// local
function xaAirRtSMonoIvs(assigned: unknown, body: unknown, env: unknown, fs: unknown, acc: unknown): unknown {
  if ((assigned === null)) {
    return reverse(acc);
  } else {
    const nm = head(assigned);
    const sym_2 = stringToSymbol(nm);
    const e = xaSbGet(nm, env);
    const ok = (
      (!(e === null))
        ? (
          al_eq(tail(e), sym("i64"))
            ? (
              al_truthy(xaAirRtSRelP(nm, env))
                ? (
                  (!(al_truthy(xaAirRtSProve(fs, xaAirRtSZero(), nm, 0n))))
                    ? xaAirRtSStepWalk(body, sym_2, 0n, null)
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    return xaAirRtSMonoIvs(tail(assigned), body, env, fs, (al_truthy(ok) ? cons(sym_2, acc) : acc));
  }
}

/** Adds `0 <= v` for each IV symbol in `ivs` to `fs`. */
// local
function xaAirRtSNonnegIvs(ivs: unknown, fs: unknown): unknown {
  if ((ivs === null)) {
    return fs;
  } else {
    return xaAirRtSNonnegIvs(tail(ivs), xaAirRtSFactAdd(fs, xaAirRtSZero(), symbolToString(head(ivs)), 0n));
  }
}

/** Routine-DSL test that some IV in `ivs` is negative (`(< (or v1 ...) 0)`). */
// local
function xaAirRtSIvsTest(ivs: unknown): unknown {
  return [sym("<"), xaAirRtSOrSyms(tail(ivs), head(ivs)), 0n];
}

/** True when x is an integer literal or a symbol the loop never assigns (names in assigned). */
export function xaAirRtSInvAtomP(x: unknown, assigned: unknown): unknown {
  if (numberp(x)) {
    return al_bool((!f64p(x)));
  } else if ((symbolp(x) && (!(x === null)) && (!(al_eq(x, true))))) {
    return al_bool((!(al_truthy(xaAirRtInListP(symbolToString(x), assigned)))));
  } else {
    return null;
  }
}

/**
 * True when routine-DSL x is a total i64 ALU operation of two loop-invariant atoms, at least one a symbol. `and`/`or`
 * are never hoisted: in a loop test they may be the boolean short-circuit forms rather than bitwise ops.
 */
export function xaAirRtSInvP(x: unknown, assigned: unknown): unknown {
  return (
    al_truthy(xaAirRtSFormP(x, 3n))
      ? (
        al_truthy(xaAirRtInListP(
          head(x),
          [sym("+"), sym("-"), sym("*"), sym("shl"), sym("shr"), sym("sar"), sym("xor")]
        ))
          ? (
            al_truthy(xaAirRtSInvAtomP(nth(1n, x), assigned))
              ? (
                al_truthy(xaAirRtSInvAtomP(nth(2n, x), assigned))
                  ? al_bool((!(numberp(nth(1n, x)) && numberp(nth(2n, x)))))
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
 * Replaces each loop-invariant term (xa-air-rt-s-inv-p) of routine-DSL form x by a fresh local named pfx + K;
 * st is (next-K . reversed let bindings). Returns (x' . st').
 */
export function xaAirRtSInvTerm(x: unknown, assigned: unknown, pfx: unknown, st: unknown): unknown {
  if (al_truthy(xaAirRtSInvP(x, assigned))) {
    const nm = stringToSymbol((pfx + al_str(head(st))));
    return cons(nm, cons(al_wrap((head(st) + 1n)), cons([nm, sym("i64"), x], tail(st))));
  } else if ((pairp(x) && al_truthy(xaAirProperListP(x)))) {
    const r = xaAirRtSInvArgs(tail(x), assigned, pfx, st, null);
    return cons(cons(head(x), head(r)), tail(r));
  } else {
    return cons(x, st);
  }
}

/** Applies xa-air-rt-s-inv-term to each operand of a routine-DSL form. */
export function xaAirRtSInvArgs(xs: unknown, assigned: unknown, pfx: unknown, st: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(reverse(acc), st);
  } else {
    const r = xaAirRtSInvTerm(head(xs), assigned, pfx, st);
    return xaAirRtSInvArgs(tail(xs), assigned, pfx, tail(r), cons(head(r), acc));
  }
}

/**
 * Inverts an expanded `(while c body...)` to bottom-tested form when `fs` proves eager condition `src-c` holds on
 * entry and `body` contains no `continue`, eliminating the initial jump and redundant entry test.
 */
// local
function xaAirRtSInvertProven(stmt: unknown, srcC: unknown, env: unknown, fs: unknown): unknown {
  if ((pairp(stmt) &&
    al_eq(head(stmt), sym("while")) &&
    (!(al_equal(nth(1n, stmt), [sym("=="), 1n, 1n]))) &&
    al_truthy(xaAirRtSFeasibleP(fs)) &&
    al_truthy(xaAirRtSProvenP(srcC, env, fs)) &&
    (!al_truthy(xaAirRtSHasContinueP(tail(tail(stmt))))))) {
    return cons(
      sym("while"),
      cons(
        [sym("=="), 1n, 1n],
        append(tail(tail(stmt)), [[sym("if"), [sym("not"), nth(1n, stmt)], [sym("break")]]])
      )
    );
  } else {
    return stmt;
  }
}

/**
 * Hoists the loop-invariant total ALU terms of an expanded `(while c body...)` test into a `let` around the loop, so
 * they are computed once (operands never change in the loop and the operations cannot trap). The locals are named
 * xa-s-inv-<loop depth>-<k>, so a nested loop's hoisted names never shadow an enclosing loop's.
 */
export function xaAirRtSHoistWhile(stmt: unknown, assigned: unknown, depth: unknown): unknown {
  const r = xaAirRtSInvTerm(nth(1n, stmt), assigned, ("xa-s-inv-" + al_str(depth) + "-"), cons(0n, null));
  if ((tail(tail(r)) === null)) {
    return stmt;
  } else {
    return [sym("let"), reverse(tail(tail(r))), cons(sym("while"), cons(head(r), tail(tail(stmt))))];
  }
}

/** Hoists invariant loop test terms and inverts the loop to bottom-tested form when entry facts prove `src-c`. */
// local
function xaAirRtSHoistAndInvert(stmt: unknown, srcC: unknown, env: unknown, fs: unknown, assigned: unknown, depth: unknown): unknown {
  const r = xaAirRtSInvTerm(nth(1n, stmt), assigned, ("xa-s-inv-" + al_str(depth) + "-"), cons(0n, null));
  const w1 = xaAirRtSInvertProven(cons(sym("while"), cons(head(r), tail(tail(stmt)))), srcC, env, fs);
  if ((tail(tail(r)) === null)) {
    return w1;
  } else {
    return [sym("let"), reverse(tail(tail(r))), w1];
  }
}

/** Splits non-empty list `xs` into `(prefix . last)` (tail-recursive for Stage-0). */
export function xaAirRtSSplitLast(xs: unknown, acc: unknown): unknown {
  if ((tail(xs) === null)) {
    return cons(reverse(acc), head(xs));
  } else {
    return xaAirRtSSplitLast(tail(xs), cons(head(xs), acc));
  }
}

/** True when any binding in `bs` declares symbol `v` or names `v` as its type. */
// local
function xaAirRtSBindsSymP(bs: unknown, v: unknown): unknown {
  if ((!pairp(bs))) {
    return null;
  } else if ((pairp(head(bs)) &&
    (al_eq(head(head(bs)), v) || (pairp(tail(head(bs))) && al_eq(nth(1n, head(bs)), v))))) {
    return true;
  } else {
    return xaAirRtSBindsSymP(tail(bs), v);
  }
}

/**
 * Checks that worklist `wl` has <= `lim` nodes and no disallowed ops (mutating/shadowing `v`, loops, exits, calls,
 * MMIO, quoted data, or `v` appearing in a non-expression struct/field/slice name slot).
 */
// local
function xaAirRtSUnrollBodyOkP(wl: unknown, v: unknown, lim: bigint): unknown {
  if ((lim < 0n)) {
    return null;
  } else if ((wl === null)) {
    return true;
  } else {
    const f = head(wl);
    if ((f === null)) {
      return xaAirRtSUnrollBodyOkP(tail(wl), v, lim);
    } else if ((!pairp(f))) {
      return xaAirRtSUnrollBodyOkP(tail(wl), v, al_wrap((lim - 1n)));
    } else {
      const hd = head(f);
      if (al_eq(hd, v)) {
        return null;
      } else if (al_truthy(xaAirRtInListP(
        hd,
        [
          sym("while"),
          sym("break"),
          sym("continue"),
          sym("return"),
          sym("call-leaf"),
          sym("quote"),
          sym("quasiquote"),
          sym("let-mv"),
          sym("mmio-load-u8"),
          sym("mmio-load-u16"),
          sym("mmio-load-u32"),
          sym("mmio-load-u64"),
          sym("mmio-put-u8!"),
          sym("mmio-put-u16!"),
          sym("mmio-put-u32!"),
          sym("mmio-put-u64!"),
          sym("fence-acq"),
          sym("fence-rel"),
          sym("fence-seq"),
          sym("x64-in8"),
          sym("x64-in16"),
          sym("x64-in32"),
          sym("x64-out8!"),
          sym("x64-out16!"),
          sym("x64-out32!"),
          sym("x64-rdmsr"),
          sym("x64-wrmsr!"),
          sym("x64-cpuid"),
          sym("x64-rdtsc"),
          sym("x64-rdrand"),
          sym("x64-rdseed"),
          sym("x64-hlt"),
          sym("a64-mrs"),
          sym("a64-msr!"),
          sym("a64-rndr"),
          sym("a64-rndrrs"),
          sym("a64-hvc0"),
          sym("a64-smc0"),
          sym("a64-wfi"),
          sym("a64-dc-cvac"),
          sym("a64-dc-civac"),
          sym("a64-dc-ivac"),
          sym("a64-ic-ivau"),
          sym("a64-dsb-sy"),
          sym("a64-dsb-ish"),
          sym("a64-dsb-ishst"),
          sym("a64-isb")
        ]
      ))) {
        return null;
      } else if ((al_eq(hd, sym("set!")) && pairp(tail(f)) && al_eq(nth(1n, f), v))) {
        return null;
      } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("let*"))) &&
        pairp(tail(f)) &&
        al_truthy(xaAirRtSBindsSymP(nth(1n, f), v)))) {
        return null;
      } else if (((al_eq(hd, sym("field-get")) || al_eq(hd, sym("field-put!"))) &&
        (xaListLen(f) >= 4n) &&
        (al_eq(nth(1n, f), v) || al_eq(nth(2n, f), v) || al_eq(nth(3n, f), v)))) {
        return null;
      } else if ((al_truthy(xaAirRtInListP(
          hd,
          [
            sym("sizeof"),
            sym("offsetof"),
            sym("len"),
            sym("at"),
            sym("at-unchecked"),
            sym("load-u16"),
            sym("load-u32"),
            sym("load-u64"),
            sym("put!"),
            sym("put-u16!"),
            sym("put-u32!"),
            sym("put-u64!"),
            sym("atomic-load-acq-u64"),
            sym("atomic-store-rel-u64!"),
            sym("atomic-xadd-u64!"),
            sym("atomic-cas-u64!")
          ]
        )) &&
        pairp(tail(f)) &&
        al_eq(nth(1n, f), v))) {
        return null;
      } else if (pairp(hd)) {
        return xaAirRtSUnrollBodyOkP(cons(hd, xaAppendFast(tail(f), tail(wl))), v, al_wrap((lim - 1n)));
      } else {
        return xaAirRtSUnrollBodyOkP(xaAppendFast(tail(f), tail(wl)), v, al_wrap((lim - 1n)));
      }
    }
  }
}

/** Number of leading non-expression list items (operator + non-expr name/binder slots) preserved verbatim by `subst`. */
// local
function xaAirRtSSubstKeepN(hd: unknown): unknown {
  if ((al_eq(hd, sym("field-get")) || al_eq(hd, sym("field-put!")))) {
    return 4n;
  } else if (al_eq(hd, sym("set!"))) {
    return 2n;
  } else if (al_truthy(xaAirRtInListP(
    hd,
    [
      sym("len"),
      sym("at"),
      sym("at-unchecked"),
      sym("load-u16"),
      sym("load-u32"),
      sym("load-u64"),
      sym("put!"),
      sym("put-u16!"),
      sym("put-u32!"),
      sym("put-u64!"),
      sym("atomic-load-acq-u64"),
      sym("atomic-store-rel-u64!"),
      sym("atomic-xadd-u64!"),
      sym("atomic-cas-u64!")
    ]
  ))) {
    return 2n;
  } else {
    return 1n;
  }
}

/** Pushes `('lit . elem)` for the first `keep` items of `xs` and `('down . elem)` for the remaining expression items. */
// local
function xaAirRtSPushForm(xs: unknown, keep: bigint, rest: unknown): unknown {
  return xaObjWasmBs(reverse(xaAirRtSTagForm(xs, keep, null)), rest);
}

/** Tags the first `keep` elements of `xs` as `'lit` (non-expression positions) and the rest as `'down` (expressions). */
// local
function xaAirRtSTagForm(xs: unknown, keep: bigint, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaAirRtSTagForm(tail(xs), al_wrap((keep - 1n)), cons(cons(((keep > 0n) ? sym("lit") : sym("down")), head(xs)), acc));
  }
}

/** Pushes `let`/`let*` bindings `(name [ty] init)` so `name`/`ty` stay `'lit` and `init` substitutes as `'down`. */
// local
function xaAirRtSPushBinds(binds: unknown, rest: unknown): unknown {
  return xaAirRtSPushBindsRev(reverse(binds), cons(cons(sym("up"), xaListLen(binds)), rest));
}

/** Reversed helper for `xa-air-rt-s-push-binds`. */
// local
function xaAirRtSPushBindsRev(rbs: unknown, rest: unknown): unknown {
  if ((rbs === null)) {
    return rest;
  } else {
    const b = head(rbs);
    return xaAirRtSPushBindsRev(tail(rbs), (
      (pairp(b) && pairp(tail(b)))
        ? (() => {
          const n = xaListLen(b);
          return xaAirRtSPushForm(b, ((n >= 3n) ? 2n : 1n), cons(cons(sym("up"), n), rest));
        })()
        : cons(cons(sym("lit"), b), rest)
    ));
  }
}

/** Expression-position-only substitution of `v -> k` inside a statement list (skips quotes, binders, and name slots). */
// local
function xaAirRtSSubstSymStk(stmts: unknown, v: unknown, k: unknown): unknown {
  const w0 = xaObjWasmBs(reverse(xaAirRtSTagForm(stmts, 0n, null)), [cons(sym("up"), xaListLen(stmts))]);
  return xaAirRtSSubstStkLoop(w0, null, v, k);
}

/** Stack machine for `xa-air-rt-s-subst-sym-stk`: `work` entries are `('down . node)`, `('lit . node)`, or `('up . n)`. */
// local
function xaAirRtSSubstStkLoop(work: unknown, vals: unknown, v: unknown, k: unknown): unknown {
  if ((work === null)) {
    return head(vals);
  } else {
    const item = head(work);
    const rest = tail(work);
    if (al_eq(head(item), sym("up"))) {
      const r = xaAirRtSPopN(vals, tail(item), null);
      return xaAirRtSSubstStkLoop(rest, cons(head(r), tail(r)), v, k);
    } else if (al_eq(head(item), sym("lit"))) {
      return xaAirRtSSubstStkLoop(rest, cons(tail(item), vals), v, k);
    } else {
      const nd = tail(item);
      if (al_eq(nd, v)) {
        return xaAirRtSSubstStkLoop(rest, cons(k, vals), v, k);
      } else if ((!pairp(nd))) {
        return xaAirRtSSubstStkLoop(rest, cons(nd, vals), v, k);
      } else if (al_truthy(xaAirRtInListP(head(nd), [sym("quote"), sym("quasiquote"), sym("sizeof"), sym("offsetof")]))) {
        return xaAirRtSSubstStkLoop(rest, cons(nd, vals), v, k);
      } else if (((al_eq(head(nd), sym("let")) || al_eq(head(nd), sym("let*"))) &&
        pairp(tail(nd)) &&
        pairp(nth(1n, nd)))) {
        const wBody = xaAirRtSPushForm(tail(tail(nd)), 0n, cons(cons(sym("up"), xaListLen(nd)), rest));
        const wBnd = xaAirRtSPushBinds(nth(1n, nd), wBody);
        return xaAirRtSSubstStkLoop(cons(cons(sym("lit"), head(nd)), wBnd), vals, v, k);
      } else {
        const w1 = xaAirRtSPushForm(nd, xaAirRtSSubstKeepN(head(nd)), cons(cons(sym("up"), xaListLen(nd)), rest));
        return xaAirRtSSubstStkLoop(w1, vals, v, k);
      }
    }
  }
}

/** Pops `n` values from `vals` into a list in order, returning `(list . remaining-vals)`. */
// local
function xaAirRtSPopN(vals: unknown, n: bigint, acc: unknown): unknown {
  if ((n <= 0n)) {
    return cons(acc, vals);
  } else {
    return xaAirRtSPopN(tail(vals), al_wrap((n - 1n)), cons(head(vals), acc));
  }
}

/** Computes `f^n(u)` over GF(2) where `f(x) = (x >> 1) ^ (if (x & 1) == 1 then c else 0)` for non-negative `u, c`. */
// local
function xaAirRtSGf2Pow(u: unknown, c: unknown, n: bigint): unknown {
  if ((n <= 0n)) {
    return u;
  } else {
    const odd = al_bool((al_mod(u, 2n) === 1n));
    const h = al_div(u, 2n);
    return xaAirRtSGf2Pow((al_truthy(odd) ? (h ^ c) : h), c, al_wrap((n - 1n)));
  }
}

/** Builds the list of bit-masked GF(2) terms `(bit-and (sar (shl acc (63 - b)) 63) f^n(2^b))` for `b = 0..n-1`. */
// local
function xaAirRtSGf2Terms(acc: unknown, c: unknown, b: bigint, n: bigint, out: unknown): unknown {
  if ((b >= n)) {
    return reverse(out);
  } else {
    const mb = xaAirRtSGf2Pow(xaAirH2lPow2ValLoop(b, 1n), c, n);
    const term = (
      (mb === 0n)
        ? null
        : [sym("bit-and"), [sym("sar"), [sym("shl"), acc, al_wrap((63n - b))], 63n], mb]
    );
    return xaAirRtSGf2Terms(acc, c, al_wrap((b + 1n)), n, ((term === null) ? out : cons(term, out)));
  }
}

/** Folds expression list `xs` into a left-associative `bit-xor` chain onto `acc`. */
// local
function xaAirRtSXorChain(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaAirRtSXorChain(tail(xs), [sym("bit-xor"), acc, head(xs)]);
  }
}

/** Splits `xs` into alternating even/odd lists `(evens . odds)` for low-register 2-accumulator XOR reduction. */
// local
function xaAirRtSSplitEo(xs: unknown, ev: unknown, od: unknown): unknown {
  if ((xs === null)) {
    return cons(reverse(ev), reverse(od));
  } else if ((tail(xs) === null)) {
    return cons(reverse(cons(head(xs), ev)), reverse(od));
  } else {
    return xaAirRtSSplitEo(tail(tail(xs)), cons(head(xs), ev), cons(nth(1n, xs), od));
  }
}

/** Reduces `xs` into a 2-accumulator `bit-xor` tree (halves serial depth while keeping at most 2 live temps). */
// local
function xaAirRtSXorTree(xs: unknown): unknown {
  const sp = xaAirRtSSplitEo(xs, null, null);
  const ev = head(sp);
  const od = tail(sp);
  if ((od === null)) {
    return xaAirRtSXorChain(tail(ev), head(ev));
  } else {
    return [sym("bit-xor"), xaAirRtSXorChain(tail(ev), head(ev)), xaAirRtSXorChain(tail(od), head(od))];
  }
}

/** True when `e` matches `(- 0 (bit-and acc 1))` or `(- 0 (bit-and 1 acc))`. */
// local
function xaAirRtSBit0MaskP(e: unknown, acc: unknown): unknown {
  return (
    al_truthy(xaAirRtSFormP(e, 3n))
      ? (
        al_eq(head(e), sym("-"))
          ? (
            al_equal(nth(1n, e), 0n)
              ? (
                al_truthy(xaAirRtSFormP(nth(2n, e), 3n))
                  ? (
                    al_eq(head(nth(2n, e)), sym("bit-and")) &&
                    (
                      (al_eq(nth(1n, nth(2n, e)), acc) && al_equal(nth(2n, nth(2n, e)), 1n)) ||
                      (al_equal(nth(1n, nth(2n, e)), 1n) && al_eq(nth(2n, nth(2n, e)), acc))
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
}

/** Matches `(bit-and C (- 0 (bit-and acc 1)))` (either operand order) for non-negative constant `C < 2^60`; returns `C` or `nil`. */
// local
function xaAirRtSLfsrPoly(e: unknown, acc: unknown): unknown {
  if ((!(al_truthy(xaAirRtSFormP(e, 3n)) && al_eq(head(e), sym("bit-and"))))) {
    return null;
  } else {
    const a = nth(1n, e);
    const b = nth(2n, e);
    if ((numberp(a) &&
      (!f64p(a)) &&
      (a >= 1n) &&
      (a <= 1152921504606846975n) &&
      al_truthy(xaAirRtSBit0MaskP(b, acc)))) {
      return a;
    } else if ((numberp(b) &&
      (!f64p(b)) &&
      (b >= 1n) &&
      (b <= 1152921504606846975n) &&
      al_truthy(xaAirRtSBit0MaskP(a, acc)))) {
      return b;
    } else {
      return null;
    }
  }
}

/**
 * Matches a 1-bit shift-xor LFSR/CRC step `(set! acc (bit-xor (shr acc 1) (bit-and C (- 0 (bit-and acc 1)))))`
 * (either `bit-xor` operand order) where `acc != v` and `1 <= C < 2^60`; returns `(acc . C)` or `nil`.
 */
// local
function xaAirRtSMatchLfsr(prefix: unknown, v: unknown): unknown {
  if (((prefix === null) || (!(tail(prefix) === null)))) {
    return null;
  } else {
    const s = head(prefix);
    if ((!(al_truthy(xaAirRtSFormP(s, 3n)) &&
      al_eq(head(s), sym("set!")) &&
      symbolp(nth(1n, s)) &&
      (!(al_eq(nth(1n, s), v))) &&
      al_truthy(xaAirRtSFormP(nth(2n, s), 3n)) &&
      al_eq(head(nth(2n, s)), sym("bit-xor"))))) {
      return null;
    } else {
      const acc = nth(1n, s);
      const x = nth(2n, s);
      const a = nth(1n, x);
      const b = nth(2n, x);
      const sa = (
        al_truthy(xaAirRtSFormP(a, 3n))
          ? (al_eq(head(a), sym("shr")) && (al_eq(nth(1n, a), acc) && al_equal(nth(2n, a), 1n)))
          : null
      );
      const sb = (
        al_truthy(xaAirRtSFormP(b, 3n))
          ? (al_eq(head(b), sym("shr")) && (al_eq(nth(1n, b), acc) && al_equal(nth(2n, b), 1n)))
          : null
      );
      const poly = (al_truthy(sa) ? xaAirRtSLfsrPoly(b, acc) : (al_truthy(sb) ? xaAirRtSLfsrPoly(a, acc) : null));
      if ((poly === null)) {
        return null;
      } else {
        return cons(acc, poly);
      }
    }
  }
}

/** Builds a single parallel GF(2) `n`-bit (`2 <= n <= 8`) linear-composed LFSR/CRC step followed by `(set! v endv)`. */
// local
function xaAirRtSLfsrUnroll(acc: unknown, c: unknown, ntrips: bigint, v: unknown, endv: unknown): unknown {
  const terms = cons([sym("shr"), acc, ntrips], xaAirRtSGf2Terms(acc, c, 0n, ntrips, null));
  const step = [sym("set!"), acc, xaAirRtSXorTree(terms)];
  return [step, [sym("set!"), v, endv]];
}

/** Builds the `N`-iteration unrolled statement list for `v = lo, lo+step, ..., lo+(n-1)*step` followed by `(set! v end)`. */
// local
function xaAirRtSUnrollBuild(prefix: unknown, v: unknown, cur: bigint, step: bigint, rem: bigint, acc: unknown): unknown {
  if ((rem <= 0n)) {
    return xaAppendFast(reverse(acc), [[sym("set!"), v, cur]]);
  } else {
    return xaAirRtSUnrollBuild(prefix, v, (cur + step), step, al_wrap((rem - 1n)), xaRevPrepend(xaAirRtSSubstSymStk(prefix, v, cur), acc));
  }
}

/**
 * Fully unrolls a tiny constant-trip-count (2..8 iters) `(while (<|<= v HI) prefix... (set! v (+ v STEP)))`
 * when `fs` proves `v == LO` on entry and `prefix` is small, `v`/`HI` are unmutated, and `prefix` is exit/call/MMIO-free.
 */
// local
function xaAirRtSTryUnrollConst(x: unknown, env: unknown, fs: unknown, brk: unknown): unknown {
  const c = nth(1n, x);
  const body = tail(tail(x));
  if ((!(al_truthy(xaAirRtSFormP(c, 3n)) &&
    (al_eq(head(c), sym("<")) || al_eq(head(c), sym("<="))) &&
    symbolp(nth(1n, c)) &&
    al_eq(xaAirRtSBinding(nth(1n, c), env), sym("i64")) &&
    pairp(body) &&
    pairp(tail(body)) &&
    al_truthy(xaAirRtSFeasibleP(fs))))) {
    return null;
  } else {
    const v = nth(1n, c);
    const vn = symbolToString(v);
    const z = xaAirRtSZero();
    const hi = (
      (numberp(nth(2n, c)) && (!(f64p(nth(2n, c)))))
        ? nth(2n, c)
        : xaAirRtSConstForm(nth(2n, c), env)
    );
    const hiV = xaAirRtSBound(fs, vn, z);
    const loNeg = xaAirRtSBound(fs, z, vn);
    const lo = (((!(hiV === null)) && (!(loNeg === null)) && (hiV === (0n - loNeg))) ? hiV : null);
    const sp = xaAirRtSSplitLast(body, null);
    const prefix = head(sp);
    const last = tail(sp);
    const step = (
      (al_truthy(xaAirRtSFormP(last, 3n)) &&
        al_eq(head(last), sym("set!")) &&
        al_eq(nth(1n, last), v) &&
        al_truthy(xaAirRtSFormP(nth(2n, last), 3n)) &&
        al_eq(head(nth(2n, last)), sym("+")) &&
        al_eq(nth(1n, nth(2n, last)), v) &&
        numberp(nth(2n, nth(2n, last))) &&
        (!(f64p(nth(2n, nth(2n, last))))))
        ? nth(2n, nth(2n, last))
        : null
    );
    if ((!((!(lo === null)) && (!(hi === null)) && (!(step === null)) && (step >= 1n) && (step <= 4096n)))) {
      return null;
    } else {
      const incP = al_eq(head(c), sym("<="));
      const lim = (al_truthy(incP) ? hi : (hi - 1n));
      const ntrips = ((lo > lim) ? 0n : (al_div((lim - lo), step) + 1n));
      const endv = (lo + (ntrips * step));
      const pAsgn = xaAirRtSAssigned(prefix, null);
      if (((ntrips >= 2n) &&
        (ntrips <= 8n) &&
        (endv <= 2147483647n) &&
        (endv >= -2147483648n) &&
        (!(al_truthy(xaAirRtInListP(vn, pAsgn)))) &&
        (!(al_truthy(xaAirRtSMentionsP([nth(2n, c)], xaAirRtSAssigned(body, null))))) &&
        al_truthy(xaAirRtSUnrollBodyOkP(prefix, v, 80n)))) {
        const lfsr = xaAirRtSMatchLfsr(prefix, v);
        const unrolled = (
          (lfsr === null)
            ? xaAirRtSUnrollBuild(prefix, v, lo, step, ntrips, null)
            : xaAirRtSLfsrUnroll(head(lfsr), tail(lfsr), ntrips, v, endv)
        );
        const r = xaAirRtSStmts(unrolled, env, fs, brk, null, null);
        return [cons(sym("progn"), nth(0n, r)), nth(1n, r), nth(2n, r), nth(3n, r)];
      } else {
        return null;
      }
    }
  }
}

/**
 * True when expression worklist `stk` strictly evaluates a checked slice access at index `iv` with span >= `min-w`
 * (never descending into short-circuit/conditional `if`/`and`/`or` subexpressions).
 */
// local
function xaAirRtSExprStrictHitP(stk: unknown, iv: unknown, minW: unknown, env: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rest = tail(stk);
    const sp = xaAirRtSReadSpan(e, env);
    if (((!(sp === null)) && al_eq(nth(1n, sp), iv) && (nth(2n, sp) >= minW))) {
      return true;
    } else if ((!(sp === null))) {
      return xaAirRtSExprStrictHitP(cons(nth(1n, sp), rest), iv, minW, env);
    } else if ((pairp(e) && al_truthy(xaAirProperListP(e)))) {
      const op = head(e);
      const n = xaListLen(e);
      if (((n === 2n) && al_truthy(xaAirRtSUnopP(op)))) {
        return xaAirRtSExprStrictHitP(cons(nth(1n, e), rest), iv, minW, env);
      } else if (((n === 3n) && (al_truthy(xaAirRtSBinopP(op)) || al_truthy(xaAirRtSShiftP(op))))) {
        return xaAirRtSExprStrictHitP(cons(nth(1n, e), cons(nth(2n, e), rest)), iv, minW, env);
      } else {
        return xaAirRtSExprStrictHitP(rest, iv, minW, env);
      }
    } else {
      return xaAirRtSExprStrictHitP(rest, iv, minW, env);
    }
  }
}

/**
 * True when expression worklist `wl` has <= `lim` nodes and uses ONLY the strict positive allowlist of pure
 * side-effect-free Typed Alien-S operators (no calls, writes, MMIO, atomics, fences, or ISA intrinsics).
 */
// local
function xaAirRtSRoSmallP(wl: unknown, lim: bigint): unknown {
  if ((lim < 0n)) {
    return null;
  } else if ((wl === null)) {
    return true;
  } else if ((!pairp(head(wl)))) {
    return xaAirRtSRoSmallP(tail(wl), al_wrap((lim - 1n)));
  } else {
    const hd = head(head(wl));
    if ((symbolp(hd) &&
      al_truthy(xaAirRtInListP(
        hd,
        [
          sym("+"),
          sym("-"),
          sym("*"),
          sym("umulh"),
          sym("mulh"),
          sym("bit-and"),
          sym("bit-or"),
          sym("bit-xor"),
          sym("shl"),
          sym("shr"),
          sym("sar"),
          sym("ctz"),
          sym("clz"),
          sym("popcnt"),
          sym("popcnt-swar"),
          sym("bswap64"),
          sym("neg"),
          sym("bit-not"),
          sym("="),
          sym("!="),
          sym("<"),
          sym("<="),
          sym(">"),
          sym(">="),
          sym("u<"),
          sym("u<="),
          sym("u>"),
          sym("u>="),
          sym("and"),
          sym("or"),
          sym("not"),
          sym("if"),
          sym("len"),
          sym("at"),
          sym("at-unchecked"),
          sym("load-u16"),
          sym("load-u32"),
          sym("load-u64"),
          sym("field-get"),
          sym("sizeof"),
          sym("offsetof")
        ]
      )))) {
      return xaAirRtSRoSmallP(xaAppendFast(tail(head(wl)), tail(wl)), al_wrap((lim - 1n)));
    } else {
      return null;
    }
  }
}

/** True when every `(name ty init)` binding in `bs` does not shadow `iv` and has a pure `init` within `lim` nodes. */
// local
function xaAirRtSRoBindsP(bs: unknown, iv: unknown, lim: bigint): unknown {
  if ((bs === null)) {
    return true;
  } else if ((pairp(bs) &&
    al_truthy(xaAirRtSFormP(head(bs), 3n)) &&
    symbolp(head(head(bs))) &&
    (!(al_eq(head(head(bs)), iv))) &&
    al_truthy(xaAirRtSRoSmallP([nth(2n, head(bs))], lim)))) {
    return xaAirRtSRoBindsP(tail(bs), iv, lim);
  } else {
    return null;
  }
}

/**
 * Checks `let`/`let*` binding initializers strictly for a checked access at `iv` (`span >= min-w`), stopping
 * immediately if any initializer is not strictly pure or shadows `iv`. Returns `'hit`, `'stop`, or `'cont`.
 */
// local
function xaAirRtSBindsStrictHit(bs: unknown, iv: unknown, minW: unknown, env: unknown): unknown {
  if ((!pairp(bs))) {
    return sym("cont");
  } else if ((al_truthy(xaAirRtSFormP(head(bs), 3n)) && symbolp(head(head(bs))))) {
    const init = nth(2n, head(bs));
    if ((!(al_truthy(xaAirRtSRoSmallP([init], 64n))))) {
      return sym("stop");
    } else if (al_truthy(xaAirRtSExprStrictHitP([init], iv, minW, env))) {
      return sym("hit");
    } else if (al_eq(head(head(bs)), iv)) {
      return sym("stop");
    } else {
      return xaAirRtSBindsStrictHit(tail(bs), iv, minW, env);
    }
  } else {
    return sym("stop");
  }
}

/**
 * True when statement list `xs` unconditionally evaluates a checked slice access at `iv` (`span >= min-w`)
 * before any observable side effect (writes, calls, MMIO, atomics, ISA), control-flow branch/exit, or `iv` mutation.
 */
// local
function xaAirRtSStrictAccessP(xs: unknown, iv: unknown, minW: unknown, env: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else {
    const s = head(xs);
    if ((!(pairp(s) && al_truthy(xaAirProperListP(s))))) {
      return null;
    } else {
      const op = head(s);
      const n = xaListLen(s);
      if (((al_eq(op, sym("let")) || al_eq(op, sym("let*"))) && (n >= 3n))) {
        const br = xaAirRtSBindsStrictHit(nth(1n, s), iv, minW, env);
        if (al_eq(br, sym("hit"))) {
          return true;
        } else if (al_eq(br, sym("stop"))) {
          return null;
        } else {
          return xaAirRtSStrictAccessP(tail(tail(s)), iv, minW, env);
        }
      } else if ((al_eq(op, sym("set!")) && (n === 3n))) {
        const rhs = nth(2n, s);
        if ((!(al_truthy(xaAirRtSRoSmallP([rhs], 64n))))) {
          return null;
        } else if (al_truthy(xaAirRtSExprStrictHitP([rhs], iv, minW, env))) {
          return true;
        } else if (al_eq(nth(1n, s), iv)) {
          return null;
        } else {
          return xaAirRtSStrictAccessP(tail(xs), iv, minW, env);
        }
      } else if ((al_eq(op, sym("if")) && ((n === 3n) || (n === 4n)))) {
        return (
          al_truthy(xaAirRtSRoSmallP([nth(1n, s)], 64n))
            ? xaAirRtSExprStrictHitP([nth(1n, s)], iv, minW, env)
            : null
        );
      } else if ((al_eq(op, sym("return")) && (n === 2n))) {
        return (
          al_truthy(xaAirRtSRoSmallP([nth(1n, s)], 64n))
            ? xaAirRtSExprStrictHitP([nth(1n, s)], iv, minW, env)
            : null
        );
      } else if ((al_truthy(xaAirRtInListP(op, [sym("put!"), sym("put-u16!"), sym("put-u32!"), sym("put-u64!")])) &&
        (n === 4n))) {
        const w = (al_eq(op, sym("put!")) ? 1n : (al_eq(op, sym("put-u16!")) ? 2n : (al_eq(op, sym("put-u32!")) ? 4n : 8n)));
        return (
          al_truthy(xaAirRtSRoSmallP([nth(2n, s), nth(3n, s)], 64n))
            ? (
              (al_eq(nth(2n, s), iv) && (w >= minW))
                ? true
                : xaAirRtSExprStrictHitP([nth(2n, s), nth(3n, s)], iv, minW, env)
            )
            : null
        );
      } else if (al_eq(op, sym("progn"))) {
        return xaAirRtSStrictAccessP(xaAppendFast(tail(s), tail(xs)), iv, minW, env);
      } else {
        return null;
      }
    }
  }
}

/** Shared 2x stride-`2*k` bottom-tested loop builder; returns `(cons inv2 bot2)` when zero guards remain, else `nil`. */
// local
function xaAirRtSU2Build(iSym: unknown, k: unknown, bForm: unknown, bAtom: unknown, brkStep: unknown, env2: unknown, fs: unknown, assigned: unknown, depth: unknown): unknown {
  const k2 = al_wrap((k * 2n));
  const step1 = xaAirRtSSubstSymStk(brkStep, iSym, [sym("+"), iSym, k]);
  const u2Body = xaAppendFast(brkStep, xaAppendFast(step1, [[sym("set!"), iSym, [sym("+"), iSym, k2]]]));
  const xU2 = cons(sym("while"), cons([sym("<="), iSym, [sym("-"), bForm, k2]], u2Body));
  const fsU2 = xaAirRtSFactAdd(fs, xaAirRtSZero(), bAtom, (0n - k2));
  const rU2 = xaAirRtSWhileFix(xU2, env2, xaAirRtSElimAll(fsU2, assigned), xaAirRtSLoopCands(assigned, fsU2, assigned, null), null, assigned);
  if ((!(xaAirRtSGuardCount([head(rU2)], 0n) === 0n))) {
    return null;
  } else {
    const inv2 = stringToSymbol(("xa-s-inv2-" + al_str(depth) + "-0"));
    return cons(
      inv2,
      cons(
        sym("while"),
        cons(
          [sym("=="), 1n, 1n],
          append(tail(tail(head(rU2))), [[sym("if"), [sym(">"), iSym, inv2], [sym("break")]]])
        )
      )
    );
  }
}

/** True when statement `s` unconditionally exits via `return` or `break` (directly or as the tail of `let`/`let*`/`progn`). */
// local
function xaAirRtSExitStmtP(s: unknown): unknown {
  if ((!(pairp(s) && al_truthy(xaAirProperListP(s))))) {
    return null;
  } else if ((al_eq(head(s), sym("return")) || al_eq(head(s), sym("break")))) {
    return true;
  } else if (((al_eq(head(s), sym("let")) || al_eq(head(s), sym("let*"))) && (xaListLen(s) >= 3n))) {
    return xaAirRtSExitStmtP(tail(xaAirRtSSplitLast(tail(tail(s)), null)));
  } else if ((al_eq(head(s), sym("progn")) && pairp(tail(s)))) {
    return xaAirRtSExitStmtP(tail(xaAirRtSSplitLast(tail(s), null)));
  } else {
    return null;
  }
}

/**
 * Rewrites a read-only single-statement early-exit scan `body` ending literally in `(set! i (+ i k))` (or `(+ k i)`)
 * into `(cons direct-p rewritten-step)`, or `nil` when ineligible.
 */
// local
function xaAirRtSScanToBreak(body: unknown, iSym: unknown, k: unknown): unknown {
  const sp = xaAirRtSSplitLast(body, null);
  const prefix = head(sp);
  const last = tail(sp);
  const stepOk = (
    al_truthy(xaAirRtSFormP(last, 3n))
      ? (
        al_eq(head(last), sym("set!"))
          ? (
            al_eq(nth(1n, last), iSym)
              ? (
                al_truthy(xaAirRtSFormP(nth(2n, last), 3n))
                  ? (
                    al_eq(head(nth(2n, last)), sym("+")) &&
                    (
                      (al_eq(nth(1n, nth(2n, last)), iSym) && al_equal(nth(2n, nth(2n, last)), k)) ||
                      (al_equal(nth(1n, nth(2n, last)), k) && al_eq(nth(2n, nth(2n, last)), iSym))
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
  if (((!al_truthy(stepOk)) || (prefix === null) || (!(tail(prefix) === null)))) {
    return null;
  } else {
    const s = head(prefix);
    if ((al_truthy(xaAirRtSFormP(s, 3n)) &&
      al_eq(head(s), sym("if")) &&
      al_truthy(xaAirRtSExitStmtP(nth(2n, s))) &&
      al_truthy(xaAirRtSRoSmallP([nth(1n, s)], 30n)))) {
      const litRet = (
        al_truthy(xaAirRtSFormP(nth(2n, s), 2n))
          ? (al_eq(head(nth(2n, s)), sym("return")) ? xaAirRtSI64LitP(nth(1n, nth(2n, s))) : null)
          : null
      );
      return cons(litRet, [[sym("if"), nth(1n, s), (al_truthy(litRet) ? nth(2n, s) : [sym("break")])]]);
    } else if ((pairp(s) &&
      (al_eq(head(s), sym("let*")) || al_eq(head(s), sym("let"))) &&
      (xaListLen(s) === 3n) &&
      al_truthy(xaAirRtSFormP(nth(2n, s), 3n)) &&
      al_eq(head(nth(2n, s)), sym("if")) &&
      al_truthy(xaAirRtSExitStmtP(nth(2n, nth(2n, s)))) &&
      al_truthy(xaAirRtSRoBindsP(nth(1n, s), iSym, 30n)) &&
      al_truthy(xaAirRtSRoSmallP([nth(1n, nth(2n, s))], 25n)))) {
      return cons(null, [[head(s), nth(1n, s), [sym("if"), nth(1n, nth(2n, s)), [sym("break")]]]]);
    } else {
      return null;
    }
  }
}

/**
 * Builds a 2x-unrolled stride-`2*k` pre-loop before the 1x cleanup when `body` is a small read-only early-exit scan
 * ending strictly in `(set! i (+ i k))` and `i` is the sole loop-mutated local, else `nil`.
 */
// local
function xaAirRtSTryUnroll2x(iSym: unknown, k: unknown, bForm: unknown, bExp: unknown, bAtom: unknown, body: unknown, env: unknown, env2: unknown, fs: unknown, assigned: unknown, depth: unknown, r1: unknown): unknown {
  const sb = (
    ((!(xaSbGet("xa-s-fns", env) === null)) &&
      al_equal(assigned, [symbolToString(iSym)]) &&
      pairp(body) &&
      pairp(tail(body)))
      ? xaAirRtSScanToBreak(body, iSym, k)
      : null
  );
  if ((sb === null)) {
    return null;
  } else {
    const ub = xaAirRtSU2Build(iSym, k, bForm, bAtom, tail(sb), env2, fs, assigned, depth);
    if ((ub === null)) {
      return null;
    } else {
      const inv2 = head(ub);
      const bot2 = tail(ub);
      const k2 = al_wrap((k * 2n));
      const inv1 = stringToSymbol(("xa-s-inv-" + al_str(depth) + "-0"));
      const wrapE = [sym("+"), iSym, k];
      const r1Body = tail(tail(head(r1)));
      const tail1 = (
        al_truthy(head(sb))
          ? [sym("if"), [sym("<="), iSym, inv1], cons(sym("progn"), r1Body)]
          : cons(sym("while"), cons([sym("<="), iSym, inv1], r1Body))
      );
      const u2If = [sym("if"), [sym(">="), bExp, k2], [sym("let"), [[inv2, sym("i64"), [sym("-"), inv1, k]]], bot2]];
      return [
        sym("if"),
        [sym(">="), bExp, k],
        [
          sym("let"),
          [[inv1, sym("i64"), [sym("-"), bExp, k]]],
          u2If,
          tail1,
          [
            sym("if"),
            [sym("and"), [sym(">"), iSym, inv1], [sym("<"), wrapE, 0n]],
            [sym("trap"), sym("bounds")]
          ]
        ]
      ];
    }
  }
}

/**
 * Theorem 1: zero-slow-loop lowering for `(while (<= (+ i K) bound) body...)` when `i == 0` on entry, exact step `K`,
 * no `continue`, strict checked slice access of span >= `K` at `i`, and `fs + (K <= bound)` elides every guard.
 */
// local
function xaAirRtSTryZeroSlowAdd(x: unknown, env: unknown, env2: unknown, fs: unknown, assigned: unknown, depth: unknown, brk: unknown): unknown {
  const c = nth(1n, x);
  const body = tail(tail(x));
  if ((!((!(xaSbGet("xa-s-fns", env) === null)) &&
    al_truthy(xaAirRtSFormP(c, 3n)) &&
    al_eq(head(c), sym("<=")) &&
    (!al_truthy(xaAirRtSHasContinueP(body)))))) {
    return null;
  } else {
    const m = xaAirRtSMatchAddCmp(c, env, assigned);
    if ((m === null)) {
      return null;
    } else {
      const iSym = nth(0n, m);
      const k = nth(1n, m);
      const bForm = nth(2n, m);
      const bAtom = nth(3n, m);
      const iNm = symbolToString(iSym);
      const z = xaAirRtSZero();
      if ((!(al_truthy(xaAirRtSProve(fs, z, iNm, 0n)) &&
        al_truthy(xaAirRtSProve(fs, iNm, z, 0n)) &&
        al_truthy(xaAirRtSStepWalk(body, iSym, k, null)) &&
        al_truthy(xaAirRtSStrictAccessP(body, iSym, k, env))))) {
        return null;
      } else {
        const fsF = xaAirRtSFactAdd(fs, z, bAtom, (0n - k));
        const xInv = cons(sym("while"), cons([sym("<="), iSym, [sym("-"), bForm, k]], body));
        const cands = xaAirRtSLoopCands(assigned, fsF, assigned, null);
        const base = xaAirRtSElimAll(fsF, assigned);
        const r2 = xaAirRtSWhileFix(xInv, env2, base, cands, brk, assigned);
        if ((!(xaAirRtSGuardCount([head(r2)], 0n) === 0n))) {
          return null;
        } else {
          const bExp = xaAirRtSExpr(bForm, sym("i64"), env, fs);
          const u2 = xaAirRtSTryUnroll2x(iSym, k, bForm, bExp, bAtom, body, env, env2, fs, assigned, depth, r2);
          if ((!(u2 === null))) {
            return [u2, xaAirRtSJoin(fs, nth(1n, r2)), null, brk];
          } else {
            const invSym = stringToSymbol(("xa-s-inv-" + al_str(depth) + "-0"));
            const wrapE = [sym("+"), iSym, k];
            const exitChk = [
              sym("if"),
              [sym(">"), iSym, invSym],
              [sym("progn"), [sym("if"), [sym("<"), wrapE, 0n], [sym("trap"), sym("bounds")]], [sym("break")]]
            ];
            const botLoop = cons(sym("while"), cons([sym("=="), 1n, 1n], append(tail(tail(head(r2))), [exitChk])));
            const stmt = [
              sym("if"),
              [sym(">="), bExp, k],
              [sym("let"), [[invSym, sym("i64"), [sym("-"), bExp, k]]], botLoop]
            ];
            return [stmt, xaAirRtSJoin(fs, nth(1n, r2)), null, brk];
          }
        }
      }
    }
  }
}

/**
 * Theorem 2: zero-slow-loop lowering for `(while (<|<= i bound) body...)` with single monotonic IV `i` not proven `>= 0`
 * on entry, no `continue`, strict checked slice access at `i`, and `fs + (0 <= i)` eliding every guard in `body`.
 * Emits `(if (<|<= i bound) (progn (if (< i 0) (trap bounds)) (while 1 fast-body (if (not-op i bound) (break)))))`.
 */
// local
function xaAirRtSTryZeroSlowIv(x: unknown, env: unknown, fs: unknown, ivs: unknown, r2: unknown, depth: unknown, assigned: unknown, brk: unknown): unknown {
  const c = nth(1n, x);
  const body = tail(tail(x));
  if ((!((!(xaSbGet("xa-s-fns", env) === null)) &&
    pairp(ivs) &&
    (tail(ivs) === null) &&
    al_truthy(xaAirRtSFormP(c, 3n)) &&
    (al_eq(head(c), sym("<")) || al_eq(head(c), sym("<="))) &&
    al_eq(nth(1n, c), head(ivs)) &&
    (!al_truthy(xaAirRtSHasContinueP(body))) &&
    al_truthy(xaAirRtSStrictAccessP(body, head(ivs), 1n, env))))) {
    return null;
  } else {
    const iSym = head(ivs);
    const bExp = xaAirRtSExpr(nth(2n, c), sym("i64"), env, fs);
    const cExp = [head(c), iSym, bExp];
    const negC = [(al_eq(head(c), sym("<")) ? sym(">=") : sym(">")), iSym, bExp];
    const botLoop = cons(
      sym("while"),
      cons([sym("=="), 1n, 1n], append(tail(tail(head(r2))), [[sym("if"), negC, [sym("break")]]]))
    );
    const stmt = [
      sym("if"),
      cExp,
      [sym("progn"), [sym("if"), [sym("<"), iSym, 0n], [sym("trap"), sym("bounds")]], botLoop]
    ];
    return [stmt, xaAirRtSJoin(xaAirRtSCondFacts(c, null, env, fs), nth(1n, r2)), null, brk];
  }
}

/** Tries one versioning fact set `fs-cand` for loop `x`; returns `(list r-cand guard-count)`. */
// local
function xaAirRtSTryVer(x: unknown, env2: unknown, fsCand: unknown, assigned: unknown, brk: unknown): unknown {
  const rc = xaAirRtSWhileFix(x, env2, xaAirRtSElimAll(fsCand, assigned), xaAirRtSLoopCands(assigned, fsCand, assigned, null), brk, assigned);
  return [rc, xaAirRtSGuardCount([head(rc)], 0n)];
}

/** Selects and emits the cleanest versioned loop (preferring zero-slow-loop, IV-only, lens-only, then combined) or `r1`. */
// local
function xaAirRtSWhileVersion(x: unknown, env: unknown, env2: unknown, fs: unknown, assigned: unknown, depth: unknown, brk: unknown, r1: unknown, g1: unknown, lens: unknown, ivs: unknown): unknown {
  const zsAdd = xaAirRtSTryZeroSlowAdd(x, env, env2, fs, assigned, depth, brk);
  if ((!(zsAdd === null))) {
    return zsAdd;
  } else {
    const tryIv = ((ivs === null) ? null : xaAirRtSTryVer(x, env2, xaAirRtSNonnegIvs(ivs, fs), assigned, brk));
    const gIv = ((tryIv === null) ? g1 : nth(1n, tryIv));
    const zsIv = (
      ((!(tryIv === null)) && (gIv === 0n))
        ? xaAirRtSTryZeroSlowIv(x, env, fs, ivs, nth(0n, tryIv), depth, assigned, brk)
        : null
    );
    if ((!(zsIv === null))) {
      return zsIv;
    } else {
      const tryLn = (
        ((gIv === 0n) || (lens === null))
          ? null
          : xaAirRtSTryVer(x, env2, xaAirRtSNonnegLens(lens, fs), assigned, brk)
      );
      const gLn = ((tryLn === null) ? g1 : nth(1n, tryLn));
      const tryB = (
        ((gIv === 0n) || (gLn === 0n) || (ivs === null) || (lens === null))
          ? null
          : xaAirRtSTryVer(x, env2, xaAirRtSNonnegIvs(ivs, xaAirRtSNonnegLens(lens, fs)), assigned, brk)
      );
      const gB = ((tryB === null) ? g1 : nth(1n, tryB));
      if (((!(tryIv === null)) && (gIv < g1) && (gIv <= gLn) && (gIv <= gB))) {
        const r2 = nth(0n, tryIv);
        return [
          [
            sym("if"),
            xaAirRtSIvsTest(ivs),
            xaAirRtSHoistWhile(head(r1), assigned, depth),
            xaAirRtSHoistWhile(head(r2), assigned, depth)
          ],
          xaAirRtSJoin(nth(1n, r2), nth(1n, r1)),
          null,
          brk
        ];
      } else if (((!(tryLn === null)) && (gLn < g1) && (gLn <= gB))) {
        const r2 = nth(0n, tryLn);
        return [
          xaAirRtSEmitVersioned(lens, head(r1), head(r2), fs, depth, assigned),
          xaAirRtSJoin(nth(1n, r2), nth(1n, r1)),
          null,
          brk
        ];
      } else if (((!(tryB === null)) && (gB < g1))) {
        const r2 = nth(0n, tryB);
        return [
          [
            sym("if"),
            [sym("or"), xaAirRtSLensTest(lens), xaAirRtSIvsTest(ivs)],
            xaAirRtSHoistWhile(head(r1), assigned, depth),
            xaAirRtSHoistWhile(head(r2), assigned, depth)
          ],
          xaAirRtSJoin(nth(1n, r2), nth(1n, r1)),
          null,
          brk
        ];
      } else {
        return [
          xaAirRtSHoistAndInvert(head(r1), nth(1n, x), env, fs, assigned, depth),
          nth(1n, r1),
          nth(2n, r1),
          nth(3n, r1)
        ];
      }
    }
  }
}

/**
 * 2x-unrolls an already-proven zero-guard counted stride-8 scan `(while (<|<= i bound) ... (set! i (+ i 8)))`
 * on module leaves using `inv2 = bound - 16` (`bound >= 16`, so `i + 16 <= bound` never wraps even at `INT64_MAX`).
 */
// local
function xaAirRtSTryUnroll2xG0(x: unknown, env: unknown, env2: unknown, fs: unknown, assigned: unknown, depth: unknown, r1: unknown): unknown {
  const c = nth(1n, x);
  const body = tail(tail(x));
  const sb = (
    ((!(xaSbGet("xa-s-fns", env) === null)) &&
      (xaSbGet("xa-s-nover", env) === null) &&
      al_truthy(xaAirRtSFormP(c, 3n)) &&
      (al_eq(head(c), sym("<")) || al_eq(head(c), sym("<="))) &&
      symbolp(nth(1n, c)) &&
      symbolp(nth(2n, c)) &&
      al_equal(assigned, [symbolToString(nth(1n, c))]) &&
      (!(al_truthy(xaAirRtInListP(symbolToString(nth(2n, c)), assigned)))) &&
      al_eq(xaAirRtSBinding(nth(1n, c), env), sym("i64")) &&
      al_eq(xaAirRtSBinding(nth(2n, c), env), sym("i64")) &&
      al_truthy(xaAirRtSProve(fs, xaAirRtSZero(), symbolToString(nth(1n, c)), 0n)) &&
      (!al_truthy(xaAirRtSHasContinueP(body))) &&
      pairp(body) &&
      pairp(tail(body)) &&
      al_truthy(xaAirRtSStepWalk(body, nth(1n, c), 8n, null)))
      ? xaAirRtSScanToBreak(body, nth(1n, c), 8n)
      : null
  );
  if ((sb === null)) {
    return null;
  } else {
    const iSym = nth(1n, c);
    const bSym = nth(2n, c);
    const ub = xaAirRtSU2Build(iSym, 8n, bSym, symbolToString(bSym), tail(sb), env2, fs, assigned, depth);
    if ((ub === null)) {
      return null;
    } else {
      return [
        sym("progn"),
        [
          sym("if"),
          [sym(">="), bSym, 16n],
          [
            sym("let"),
            [[head(ub), sym("i64"), [sym("-"), bSym, 16n]]],
            [sym("if"), [sym("<="), iSym, head(ub)], tail(ub)]
          ]
        ],
        xaAirRtSHoistWhile(head(r1), assigned, depth)
      ];
    }
  }
}

/** Expands a while loop, unrolling tiny constant-trip loops or hoisting invariant test terms and versioning lengths/IVs. */
export function xaAirRtSWhile(x: unknown, env: unknown, fs: unknown, brk: unknown): unknown {
  const ur = xaAirRtSTryUnrollConst(x, env, fs, brk);
  if ((!(ur === null))) {
    return ur;
  } else {
    const assigned = xaAirRtSAssigned(tail(tail(x)), null);
    const d0 = xaSbGetVal("xa-s-depth", env);
    const depth = ((d0 === null) ? 0n : d0);
    const env2 = xaSbPut("xa-s-depth", al_wrap((depth + 1n)), xaSbPut("xa-s-nover", true, env));
    const r1 = xaAirRtSWhileFix(x, env2, xaAirRtSElimAll(fs, assigned), xaAirRtSLoopCands(assigned, fs, assigned, null), brk, assigned);
    const g1 = xaAirRtSGuardCount([head(r1)], 0n);
    const u2g0 = ((g1 === 0n) ? xaAirRtSTryUnroll2xG0(x, env, env2, fs, assigned, depth, r1) : null);
    if ((!(u2g0 === null))) {
      return [u2g0, nth(1n, r1), nth(2n, r1), nth(3n, r1)];
    } else {
      const canVer = (al_bool((g1 > 0n)) && al_bool((xaSbGet("xa-s-nover", env) === null)));
      const lens0 = (al_truthy(canVer) ? xaAirRtSLoopLens(xaAirRtSSyms([x], null), env, fs, null) : null);
      const lens = ((lens0 === null) ? null : xaAirRtSAddCondBound(nth(1n, x), env, fs, assigned, lens0));
      const ivs = (al_truthy(canVer) ? xaAirRtSMonoIvs(assigned, tail(tail(x)), env, fs, null) : null);
      if (((lens === null) && (ivs === null))) {
        return [
          xaAirRtSHoistAndInvert(head(r1), nth(1n, x), env, fs, assigned, depth),
          nth(1n, r1),
          nth(2n, r1),
          nth(3n, r1)
        ];
      } else {
        return xaAirRtSWhileVersion(x, env, env2, fs, assigned, depth, brk, r1, g1, lens, ivs);
      }
    }
  }
}

/** Looks up a declared struct-layout descriptor `(size align field-map)` in env or fails with an error. */
export function xaAirRtSLookupStruct(sname: unknown, env: unknown): unknown {
  const nm = xaAirRtSName(sname);
  const stbl = xaSbGetVal("xa-s-structs", env);
  const e = ((stbl === null) ? null : xaSbGet(nm, stbl));
  if ((e === null)) {
    throw new Error(("Alien-S: unknown struct-layout " + nm));
  } else {
    return tail(e);
  }
}

/** Looks up a field descriptor `(offset width)` inside a declared struct-layout or fails with an error. */
export function xaAirRtSLookupField(sname: unknown, fname: unknown, env: unknown): unknown {
  const sd = xaAirRtSLookupStruct(sname, env);
  const fnm = xaAirRtSName(fname);
  const fe = xaSbGet(fnm, nth(2n, sd));
  if ((fe === null)) {
    throw new Error(("Alien-S: unknown field " + fnm + " in struct-layout " + xaAirRtSName(sname)));
  } else {
    return tail(fe);
  }
}

/** Returns the byte width of a supported struct-layout field type (`u8`/`u16`/`u32`/`u64`/`i64`) or errors. */
export function xaAirRtSFieldWidth(ty: unknown): unknown {
  if (al_eq(ty, sym("u8"))) {
    return 1n;
  } else if (al_eq(ty, sym("u16"))) {
    return 2n;
  } else if (al_eq(ty, sym("u32"))) {
    return 4n;
  } else if ((al_eq(ty, sym("u64")) || al_eq(ty, sym("i64")))) {
    return 8n;
  } else {
    throw new Error("Alien-S: struct-layout field type must be u8, u16, u32, u64, or i64");
  }
}

/** Rounds non-negative byte offset up to the next multiple of power-of-two alignment `align`. */
export function xaAirRtSAlignUp(off: unknown, align: unknown): unknown {
  const rem = al_mod(off, align);
  if ((rem === 0n)) {
    return off;
  } else {
    return (off + (align - rem));
  }
}

/** Parses struct-layout fields into `(total-size max-align field-map)`, enforcing natural or packed alignment. */
export function xaAirRtSParseFields(fs: unknown, packedP: unknown, off: unknown, maxa: unknown, fmap: unknown): unknown {
  if ((fs === null)) {
    const tot = (al_truthy(packedP) ? off : xaAirRtSAlignUp(off, maxa));
    if ((tot > 65536n)) {
      throw new Error("Alien-S: struct-layout exceeds 65536-byte limit");
    } else {
      return [tot, maxa, fmap];
    }
  } else {
    const f = head(fs);
    const ok = (
      al_truthy(xaAirRtSFormP(f, 2n))
        ? true
        : (() => { throw new Error("Alien-S: expected (field type) in struct-layout"); })()
    );
    const fnm = xaAirRtSName(head(f));
    const dup = (
      (xaSbGet(fnm, fmap) === null)
        ? true
        : (() => { throw new Error(("Alien-S: duplicate struct field " + fnm)); })()
    );
    const w = xaAirRtSFieldWidth(nth(1n, f));
    const fa = (al_truthy(packedP) ? 1n : w);
    const aoff = xaAirRtSAlignUp(off, fa);
    const nmaxa = ((fa > maxa) ? fa : maxa);
    return xaAirRtSParseFields(tail(fs), packedP, (aoff + w), nmaxa, xaSbPut(fnm, [aoff, w], fmap));
  }
}

/** Parses one `(struct-layout [:packed] Name (field ty) ...)` form and inserts it into `stbl`. */
export function xaAirRtSParseStruct(form: unknown, stbl: unknown): unknown {
  const rest = tail(form);
  const packedP = (pairp(rest) && (symbolp(head(rest)) && al_equal(symbolToString(head(rest)), ":packed")));
  const after = (al_truthy(packedP) ? tail(rest) : rest);
  if ((!(pairp(after) && pairp(tail(after))))) {
    throw new Error("Alien-S: expected (struct-layout [:packed] Name (field ty) ...)");
  } else {
    const snm = xaAirRtSName(head(after));
    const dup = (
      (xaSbGet(snm, stbl) === null)
        ? true
        : (() => { throw new Error(("Alien-S: duplicate struct-layout " + snm)); })()
    );
    const desc = xaAirRtSParseFields(tail(after), packedP, 0n, 1n, new Map());
    return xaSbPut(snm, desc, stbl);
  }
}

/** Returns true if `s` starts with prefix `pfx`. */
export function xaAirRtSPfxP(s: unknown, pfx: unknown): unknown {
  const n = al_len(pfx);
  return (al_bool((al_len(s) >= n)) && al_equal(al_sub(s, 0n, n), pfx));
}

/** Validates a module-level typed Alien-S leaf name, rejecting reserved runtime and assembler namespaces. */
export function xaAirRtSModFnName(x: unknown): unknown {
  const nm = xaAirRtSName(x);
  if ((al_truthy(xaAirRtSPfxP(nm, "rt_")) ||
    al_truthy(xaAirRtSPfxP(nm, "_")) ||
    al_truthy(xaAirRtSPfxP(nm, "xa_")) ||
    al_truthy(xaAirRtSPfxP(nm, "m4b_")) ||
    al_truthy(xaAirRtSPfxP(nm, "acr_")) ||
    al_truthy(xaAirRtSPfxP(nm, "xfn_")) ||
    al_truthy(xaAirRtSPfxP(nm, "alien_")) ||
    al_equal(nm, "main"))) {
    throw new Error(("Alien-S: reserved leaf name " + nm));
  } else {
    return nm;
  }
}

/** Extracts parameter kinds (`i64`, `slice-ro`, `slice-mut`) and flattened ABI word count for a leaf signature. */
export function xaAirRtSParamKinds(ps: unknown, kindsRev: unknown, nwords: unknown): unknown {
  if ((ps === null)) {
    if ((nwords > 6n)) {
      throw new Error("Alien-S: leaf exceeds 6 flattened ABI parameter words");
    } else {
      return reverse(kindsRev);
    }
  } else {
    const p = head(ps);
    const ok = (
      al_truthy(xaAirRtSFormP(p, 2n))
        ? true
        : (() => { throw new Error("Alien-S: expected (name type) parameter"); })()
    );
    const ty = nth(1n, p);
    if (al_eq(ty, sym("i64"))) {
      return xaAirRtSParamKinds(tail(ps), cons(sym("i64"), kindsRev), al_wrap((nwords + 1n)));
    } else if (al_equal(ty, [sym("slice"), sym("u8")])) {
      return xaAirRtSParamKinds(tail(ps), cons(sym("slice-ro"), kindsRev), al_wrap((nwords + 2n)));
    } else if (al_equal(ty, [sym("slice"), sym("u8"), sym("mut")])) {
      return xaAirRtSParamKinds(tail(ps), cons(sym("slice-mut"), kindsRev), al_wrap((nwords + 2n)));
    } else {
      throw new Error("Alien-S: expected i64, (slice u8), or (slice u8 mut) parameter");
    }
  }
}

/** Typechecks and lowers arguments for `(call-leaf callee arg...)`, checking slice mutability and double-mut lint. */
export function xaAirRtSCallArgs(args: unknown, kinds: unknown, env: unknown, fs: unknown, seenSl: unknown, acc: unknown): unknown {
  if (((args === null) && (kinds === null))) {
    return reverse(acc);
  } else if (((args === null) || (kinds === null))) {
    throw new Error("Alien-S: call-leaf argument count mismatch");
  } else {
    const a = head(args);
    const k = head(kinds);
    if (al_eq(k, sym("i64"))) {
      return xaAirRtSCallArgs(tail(args), tail(kinds), env, fs, seenSl, cons(xaAirRtSExpr(a, sym("i64"), env, fs), acc));
    } else if ((al_eq(k, sym("slice-ro")) || al_eq(k, sym("slice-mut")))) {
      const sl = (al_eq(k, sym("slice-mut")) ? xaAirRtSMutSlice(a, env) : xaAirRtSSlice(a, env));
      const snm = xaAirRtSName(a);
      const prev = xaSbGet(snm, seenSl);
      const isMut = al_eq(k, sym("slice-mut"));
      const aliasOk = (
        ((!(prev === null)) && (al_truthy(isMut) || al_truthy(tail(prev))))
          ? (() => { throw new Error(("Alien-S: call-leaf passes same slice twice with mutable access: " + snm)); })()
          : true
      );
      const seen1 = xaSbPut(snm, (al_truthy(isMut) ? isMut : ((!(prev === null)) ? tail(prev) : null)), seenSl);
      return xaAirRtSCallArgs(tail(args), tail(kinds), env, fs, seen1, cons(nth(1n, sl), cons(nth(3n, sl), acc)));
    } else {
      throw new Error("Alien-S: internal invalid call-leaf parameter kind");
    }
  }
}

/** Parses optional `(attrs isr)` immediately after `-> i64` on a Typed Alien-S `def`, returning `(isr-p . body-stmts)`. */
export function xaAirRtSParseDefAttrs(tail_2: unknown): unknown {
  if ((pairp(tail_2) &&
    pairp(head(tail_2)) &&
    al_truthy(xaAirProperListP(head(tail_2))) &&
    al_eq(head(head(tail_2)), sym("attrs")))) {
    const as = tail(head(tail_2));
    const body = tail(tail_2);
    const _body = (
      pairp(body)
        ? true
        : (() => { throw new Error("Alien-S: missing body statements after (attrs ...)"); })()
    );
    return cons(xaAirRtSCheckDefAttrs(as, null), body);
  } else {
    return cons(null, tail_2);
  }
}

/** Validates Typed Alien-S leaf attributes (currently only `isr`) and returns true when `isr` is present. */
export function xaAirRtSCheckDefAttrs(as: unknown, isrP: unknown): unknown {
  if ((as === null)) {
    return isrP;
  } else {
    const a = head(as);
    if (al_eq(a, sym("isr"))) {
      return xaAirRtSCheckDefAttrs(tail(as), true);
    } else {
      throw new Error(("Alien-S: unsupported leaf attribute " + formatSexp(a)));
    }
  }
}

/**
 * Selects a sync-bearing call only when the checked module graph marks the callee as doing I/O.
 * Enforces that `(attrs isr)` leaves may only call other `(attrs isr)` leaves.
 */
export function xaAirRtSExpandCallLeaf(callee: unknown, args: unknown, env: unknown, fs: unknown): unknown {
  const cnm = xaAirRtSName(callee);
  const ftbl = xaSbGetVal("xa-s-fns", env);
  const e = ((ftbl === null) ? null : xaSbGet(cnm, ftbl));
  if ((e === null)) {
    throw new Error(("Alien-S: unknown call-leaf callee " + cnm));
  } else {
    const info = tail(e);
    const calleeIsr = head(info);
    const kinds = tail(info);
    const _isr = (
      (al_truthy(xaSbGetVal("xa-s-isr", env)) && (!al_truthy(calleeIsr)))
        ? (() => { throw new Error(("Alien-S: ISR leaf cannot call non-ISR leaf " + cnm)); })()
        : true
    );
    const syncs = xaSbGetVal("xa-s-syncs", env);
    const op = (
      al_eq(xaSbGetVal(cnm, syncs), sym("sync"))
        ? sym("xa-s-call-leaf-sync")
        : sym("xa-s-call-leaf")
    );
    return cons(op, cons(cnm, xaAirRtSCallArgs(args, kinds, env, fs, new Map(), null)));
  }
}

/** Identifies the Typed Alien-S operations that introduce hardware I/O, ISA, or atomic synchronization. */
export function xaAirRtSIoOpP(op: unknown): unknown {
  return (
    al_eq(op, sym("fence-acq"))
      ? true
      : (
        al_eq(op, sym("fence-rel"))
          ? true
          : (
            al_eq(op, sym("fence-seq"))
              ? true
              : (
                al_eq(op, sym("mmio-load-u8"))
                  ? true
                  : (
                    al_eq(op, sym("mmio-load-u16"))
                      ? true
                      : (
                        al_eq(op, sym("mmio-load-u32"))
                          ? true
                          : (
                            al_eq(op, sym("mmio-load-u64"))
                              ? true
                              : (
                                al_eq(op, sym("mmio-put-u8!"))
                                  ? true
                                  : (
                                    al_eq(op, sym("mmio-put-u16!"))
                                      ? true
                                      : (
                                        al_eq(op, sym("mmio-put-u32!"))
                                          ? true
                                          : (
                                            al_eq(op, sym("mmio-put-u64!"))
                                              ? true
                                              : (
                                                al_eq(op, sym("atomic-load-acq-u64"))
                                                  ? true
                                                  : (
                                                    al_eq(op, sym("atomic-store-rel-u64!"))
                                                      ? true
                                                      : (
                                                        al_eq(op, sym("atomic-cas-u64!"))
                                                          ? true
                                                          : (
                                                            al_eq(op, sym("atomic-xadd-u64!"))
                                                              ? true
                                                              : al_or(xaAirRtSIsaExprP(op), () => al_or(xaAirRtSIsaStmtP(op), () => xaAirRtSIsaMvP(op)))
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

/** Pushes let initializers, not bindings themselves: a variable name is not an operator. */
export function xaAirRtSPushInits(bindings: unknown, stk: unknown): unknown {
  if ((!pairp(bindings))) {
    return stk;
  } else {
    const b = head(bindings);
    return xaAirRtSPushInits(tail(bindings), (
      (pairp(b) && al_truthy(xaAirProperListP(b)) && (xaListLen(b) === 3n))
        ? cons(nth(2n, b), stk)
        : stk
    ));
  }
}

/** Collects dependencies as (distinct-callees . direct-sync) from expression and statement nodes. */
export function xaAirRtSCollectDeps(stk: unknown, callees: unknown, sync: unknown): unknown {
  if ((stk === null)) {
    return cons(callees, sync);
  } else {
    const x = head(stk);
    const rest = tail(stk);
    if ((!(pairp(x) && al_truthy(xaAirProperListP(x))))) {
      return xaAirRtSCollectDeps(rest, callees, sync);
    } else {
      const op = head(x);
      const args = tail(x);
      if (((al_eq(op, sym("let")) || al_eq(op, sym("let*"))) && pairp(args))) {
        return xaAirRtSCollectDeps(xaAirRtSPushInits(head(args), xaAppendFast(tail(args), rest)), callees, sync);
      } else if ((al_eq(op, sym("let-mv")) && pairp(args) && pairp(tail(args)))) {
        return xaAirRtSCollectDeps(xaAppendFast(tail(args), rest), callees, sync);
      } else if ((al_eq(op, sym("call-leaf")) && pairp(args) && symbolp(head(args)))) {
        const nm = symbolToString(head(args));
        const cs = (al_truthy(xaAirRtInListP(nm, callees)) ? callees : cons(nm, callees));
        return xaAirRtSCollectDeps(xaAppendFast(tail(args), rest), cs, sync);
      } else {
        const tail_2 = xaAppendFast(args, rest);
        const todo = (pairp(op) ? cons(op, tail_2) : tail_2);
        return xaAirRtSCollectDeps(todo, callees, (al_truthy(sync) ? sync : xaAirRtSIoOpP(op)));
      }
    }
  }
}

/** Queries already-completed callees in dependency order to propagate synchronization transitively. */
export function xaAirRtSSyncCalleeP(callees: unknown, state: unknown): unknown {
  if ((callees === null)) {
    return null;
  } else if (al_eq(xaSbGetVal(head(callees), state), sym("sync"))) {
    return true;
  } else {
    return xaAirRtSSyncCalleeP(tail(callees), state);
  }
}

/** Checks the leaf graph for cycles and finalizes each callee's synchronization effect before its callers. */
export function xaAirRtSDagDfs(stk: unknown, edges: unknown, state: unknown): unknown {
  if ((stk === null)) {
    return state;
  } else {
    const top = head(stk);
    const kind = head(top);
    const nm = tail(top);
    const mark = xaSbGetVal(nm, state);
    if (al_eq(kind, sym("done"))) {
      const dep = xaSbGetVal(nm, edges);
      const sync = (pairp(dep) ? al_or(tail(dep), () => xaAirRtSSyncCalleeP(head(dep), state)) : null);
      return xaAirRtSDagDfs(tail(stk), edges, xaSbPut(nm, (al_truthy(sync) ? sym("sync") : sym("nosync")), state));
    } else if (al_eq(mark, sym("gray"))) {
      throw new Error(("Alien-S: recursive call-leaf cycle involving " + nm));
    } else if ((!(mark === null))) {
      return xaAirRtSDagDfs(tail(stk), edges, state);
    } else {
      const dep = xaSbGetVal(nm, edges);
      return xaAirRtSDagDfs(xaAirRtSPushVisits((pairp(dep) ? head(dep) : null), cons(cons(sym("done"), nm), tail(stk))), edges, xaSbPut(nm, sym("gray"), state));
    }
  }
}

/** Pushes `(visit . callee)` entries onto the DFS worklist. */
export function xaAirRtSPushVisits(cs: unknown, stk: unknown): unknown {
  if ((cs === null)) {
    return stk;
  } else {
    return xaAirRtSPushVisits(tail(cs), cons(cons(sym("visit"), head(cs)), stk));
  }
}

/** Checks every leaf and returns the finalized name-to-sync-mark map. */
export function xaAirRtSCheckDag(names: unknown, edges: unknown, state: unknown): unknown {
  if ((names === null)) {
    return state;
  } else {
    return xaAirRtSCheckDag(tail(names), edges, xaAirRtSDagDfs([cons(sym("visit"), head(names))], edges, state));
  }
}

/** Scans a typed Alien-S module's forms into `(structs fns edges def-forms def-names)`. */
export function xaAirRtSScanMod(forms: unknown, stbl: unknown, ftbl: unknown, edges: unknown, defs: unknown, names: unknown): unknown {
  if ((forms === null)) {
    return [stbl, ftbl, edges, reverse(defs), reverse(names)];
  } else {
    const f = head(forms);
    if ((!(pairp(f) && al_truthy(xaAirProperListP(f))))) {
      throw new Error("Alien-S: expected (struct-layout ...) or (def ...) in module");
    } else if (al_eq(head(f), sym("struct-layout"))) {
      return xaAirRtSScanMod(tail(forms), xaAirRtSParseStruct(f, stbl), ftbl, edges, defs, names);
    } else if ((al_eq(head(f), sym("def")) &&
      (xaListLen(f) >= 6n) &&
      al_truthy(xaAirProperListP(nth(2n, f))) &&
      al_eq(nth(3n, f), sym("->")) &&
      al_eq(nth(4n, f), sym("i64")))) {
      const nm = xaAirRtSModFnName(nth(1n, f));
      const dup = (
        (xaSbGet(nm, ftbl) === null)
          ? true
          : (() => { throw new Error(("Alien-S: duplicate leaf def " + nm)); })()
      );
      const kinds = xaAirRtSParamKinds(nth(2n, f), null, 0n);
      const ap = xaAirRtSParseDefAttrs(tail(tail(tail(tail(tail(f))))));
      const isrP = head(ap);
      const src = tail(ap);
      const dep = xaAirRtSCollectDeps(src, null, null);
      return xaAirRtSScanMod(tail(forms), stbl, xaSbPut(nm, cons(isrP, kinds), ftbl), xaSbPut(nm, dep, edges), cons(f, defs), cons(nm, names));
    } else {
      throw new Error("Alien-S: expected (struct-layout ...) or (def name (params...) -> i64 ...) in module");
    }
  }
}

/** Expands a typed Alien-S leaf with explicit struct-layout and sibling-leaf tables into a noguard routine form. */
export function xaAirRtSExpandIn(form: unknown, stbl: unknown, ftbl: unknown, syncs: unknown): unknown {
  if ((!(pairp(form) &&
    al_truthy(xaAirProperListP(form)) &&
    (xaListLen(form) >= 6n) &&
    al_eq(head(form), sym("def")) &&
    al_truthy(xaAirProperListP(nth(2n, form))) &&
    al_eq(nth(3n, form), sym("->")) &&
    al_eq(nth(4n, form), sym("i64"))))) {
    throw new Error("Alien-S: expected (def name (params...) -> i64 statements...)");
  } else {
    const name = xaAirRtSName(nth(1n, form));
    const p = xaAirRtSParams(nth(2n, form), new Map(), null, null);
    const ap = xaAirRtSParseDefAttrs(tail(tail(tail(tail(tail(form))))));
    const isrP = head(ap);
    const src = tail(ap);
    const env0 = xaSbPut("xa-s-rel", xaAirRtSRelevant(src, xaAirRtSSliceSyms(nth(2n, form), null)), nth(0n, p));
    const env1 = ((stbl === null) ? env0 : xaSbPut("xa-s-structs", stbl, env0));
    const env2 = ((ftbl === null) ? env1 : xaSbPut("xa-s-syncs", syncs, xaSbPut("xa-s-fns", ftbl, env1)));
    const env = (al_truthy(isrP) ? xaSbPut("xa-s-isr", true, env2) : env2);
    const body = nth(0n, xaAirRtSStmts(src, env, null, sym("none"), null, null));
    const ptrs = nth(2n, p);
    const stmts = ((ptrs === null) ? body : [cons(sym("let"), cons(ptrs, body))]);
    const rattrs = (al_truthy(isrP) ? [sym("attrs"), sym("noguard"), sym("no-tc"), sym("isr")] : ((ftbl === null) ? [sym("attrs"), sym("noguard")] : [sym("attrs"), sym("noguard"), sym("no-tc")]));
    return append([sym("routine"), name, nth(1n, p), sym("->"), [sym("i64")], rattrs], stmts);
  }
}

/** Expands a single standalone typed Alien-S leaf `(def name (params...) -> i64 stmts...)` into a noguard routine form. */
export function xaAirRtSExpand(form: unknown): unknown {
  return xaAirRtSExpandIn(form, null, null, null);
}

/** Expands all def forms in a scanned module into routine ASTs in declaration order. */
export function xaAirRtSExpandDefs(defs: unknown, stbl: unknown, ftbl: unknown, syncs: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return reverse(acc);
  } else {
    return xaAirRtSExpandDefs(tail(defs), stbl, ftbl, syncs, cons(xaAirRtSExpandIn(head(defs), stbl, ftbl, syncs), acc));
  }
}

/** Expands a typed Alien-S module containing `(struct-layout ...)` and `(def ...)` leaves into noguard routines. */
export function xaAirRtSExpandMod(forms: unknown): unknown {
  const sc = xaAirRtSScanMod(forms, new Map(), new Map(), new Map(), null, null);
  const stbl = nth(0n, sc);
  const ftbl = nth(1n, sc);
  const edges = nth(2n, sc);
  const defs = nth(3n, sc);
  const names = nth(4n, sc);
  const syncs = xaAirRtSCheckDag(names, edges, new Map());
  return xaAirRtSExpandDefs(defs, stbl, ftbl, syncs, null);
}

/** Returns `(e . K)` (`0 <= K <= 2147483647`) matching signed upper-bound on `i64` local `e` (`hi-p` = `t`: `>`/`>=`; `nil`: `<=`/`<`). */
// local
function xaAirRtSUrangeK(c: unknown, env: unknown, hiP: unknown): unknown {
  if ((!(al_truthy(xaAirRtSFormP(c, 3n))))) {
    return null;
  } else {
    const op = head(c);
    const a = nth(1n, c);
    const b = nth(2n, c);
    const s1 = (al_truthy(hiP) ? sym(">") : sym("<="));
    const s2 = (al_truthy(hiP) ? sym("<") : sym(">="));
    const w1 = (al_truthy(hiP) ? sym(">=") : sym("<"));
    const w2 = (al_truthy(hiP) ? sym("<=") : sym(">"));
    const p = ((al_eq(op, s1) || al_eq(op, w1)) ? cons(a, b) : ((al_eq(op, s2) || al_eq(op, w2)) ? cons(b, a) : null));
    const adj = ((al_eq(op, w1) || al_eq(op, w2)) ? 1n : 0n);
    if (((!(p === null)) &&
      symbolp(head(p)) &&
      numberp(tail(p)) &&
      (!f64p(tail(p))) &&
      (tail(p) >= adj) &&
      (tail(p) <= (2147483647n + adj)) &&
      al_eq(xaAirRtSBinding(head(p), env), sym("i64")))) {
      return cons(head(p), (tail(p) - adj));
    } else {
      return null;
    }
  }
}

/** Returns local `i64` symbol `e` when `c` is `(< e 0)`/`(> 0 e)` (`or-p` true) or `(>= e 0)`/`(<= 0 e)` (`or-p` nil). */
// local
function xaAirRtSZeroCmpSym(c: unknown, env: unknown, orP: unknown): unknown {
  const o1 = (al_truthy(orP) ? sym("<") : sym(">="));
  const o2 = (al_truthy(orP) ? sym(">") : sym("<="));
  if ((!(al_truthy(xaAirRtSFormP(c, 3n))))) {
    return null;
  } else {
    const s = ((al_eq(head(c), o1) && al_equal(nth(2n, c), 0n)) ? nth(1n, c) : ((al_eq(head(c), o2) && al_equal(nth(1n, c), 0n)) ? nth(2n, c) : null));
    if ((symbolp(s) && al_eq(xaAirRtSBinding(s, env), sym("i64")))) {
      return s;
    } else {
      return null;
    }
  }
}

/** Fuses adjacent 1-bit-differing `(!= e C1)`+`(!= e C2)` (`and`) or `(= e C1)`+`(= e C2)` (`or`) on `i64` local `e`. */
// local
function xaAirRtSFuse1bit(c1: unknown, c2: unknown, env: unknown, orP: unknown): unknown {
  const op = (al_truthy(orP) ? sym("=") : sym("!="));
  if ((al_truthy(xaAirRtSFormP(c1, 3n)) &&
    al_truthy(xaAirRtSFormP(c2, 3n)) &&
    al_eq(head(c1), op) &&
    al_eq(head(c2), op) &&
    symbolp(nth(1n, c1)) &&
    al_eq(nth(1n, c1), nth(1n, c2)) &&
    al_eq(xaAirRtSBinding(nth(1n, c1), env), sym("i64")) &&
    numberp(nth(2n, c1)) &&
    (!(f64p(nth(2n, c1)))) &&
    numberp(nth(2n, c2)) &&
    (!(f64p(nth(2n, c2)))) &&
    (nth(2n, c1) >= 0n) &&
    (nth(2n, c1) <= 2147483647n) &&
    (nth(2n, c2) >= 0n) &&
    (nth(2n, c2) <= 2147483647n))) {
    const d = (nth(2n, c1) ^ nth(2n, c2));
    if (((d > 0n) && ((d & al_wrap((d - 1n))) === 0n))) {
      return [op, [sym("bit-and"), nth(1n, c1), [sym("bit-not"), d]], (nth(2n, c1) & nth(2n, c2))];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Fuses adjacent signed zero+bound comparisons or 1-bit-differing constant equalities in `or`/`and`.
 * Bit-exact for all 64-bit signed `e` (including `INT64_MIN` and `-1`) when `0 <= K <= 2^31 - 1`.
 */
// local
function xaAirRtSFuseUrange(cs: unknown, env: unknown, orP: unknown, acc: unknown): unknown {
  const joinOp = (al_truthy(orP) ? sym("or") : sym("and"));
  const uop = (al_truthy(orP) ? sym("u>") : sym("u<="));
  if ((cs === null)) {
    const r = reverse(acc);
    if ((tail(r) === null)) {
      return head(r);
    } else {
      return cons(joinOp, r);
    }
  } else if ((tail(cs) === null)) {
    return xaAirRtSFuseUrange(null, env, orP, cons(head(cs), acc));
  } else {
    const c1 = head(cs);
    const c2 = head(tail(cs));
    const b1 = xaAirRtSFuse1bit(c1, c2, env, orP);
    const s1 = ((b1 === null) ? xaAirRtSZeroCmpSym(c1, env, orP) : null);
    const p2 = ((s1 === null) ? null : xaAirRtSUrangeK(c2, env, orP));
    const s2 = (((b1 === null) && (p2 === null)) ? xaAirRtSZeroCmpSym(c2, env, orP) : null);
    const p1 = ((s2 === null) ? null : xaAirRtSUrangeK(c1, env, orP));
    if ((!(b1 === null))) {
      return xaAirRtSFuseUrange(tail(tail(cs)), env, orP, cons(b1, acc));
    } else if (((!(s1 === null)) && (!(p2 === null)) && al_eq(s1, head(p2)))) {
      return xaAirRtSFuseUrange(tail(tail(cs)), env, orP, cons([uop, s1, tail(p2)], acc));
    } else if (((!(s2 === null)) && (!(p1 === null)) && al_eq(s2, head(p1)))) {
      return xaAirRtSFuseUrange(tail(tail(cs)), env, orP, cons([uop, s2, tail(p1)], acc));
    } else {
      return xaAirRtSFuseUrange(tail(cs), env, orP, cons(c1, acc));
    }
  }
}

/**
 * Drops operands of a top-level `and` proven true (or `or` proven false) by `fs`, fuses signed range checks on pure
 * `i64` locals into unsigned `(u> e K)` / `(u<= e K)`, and simplifies `(>=|< a (+ b 1))` when `b + 1` cannot overflow.
 */
export function xaAirRtSFoldCond(c: unknown, env: unknown, fs: unknown): unknown {
  if ((pairp(c) && al_eq(head(c), sym("and")) && pairp(tail(c)))) {
    const c1 = xaAirRtSFoldAnd(c, env, fs);
    if ((pairp(c1) && al_eq(head(c1), sym("and")) && pairp(tail(c1)))) {
      return xaAirRtSFuseUrange(tail(c1), env, null, null);
    } else {
      return c1;
    }
  } else if ((pairp(c) && al_eq(head(c), sym("or")) && pairp(tail(c)))) {
    const c1 = xaAirRtSFoldOrLoop(tail(c), env, fs, null);
    if ((pairp(c1) && al_eq(head(c1), sym("or")) && pairp(tail(c1)))) {
      return xaAirRtSFuseUrange(tail(c1), env, true, null);
    } else {
      return c1;
    }
  } else if ((al_truthy(xaAirRtSFormP(c, 3n)) &&
    (al_eq(head(c), sym(">=")) || al_eq(head(c), sym("<"))) &&
    al_truthy(xaAirRtSFormP(nth(2n, c), 3n)) &&
    al_eq(head(nth(2n, c)), sym("+")) &&
    symbolp(nth(1n, nth(2n, c))) &&
    al_equal(nth(2n, nth(2n, c)), 1n) &&
    al_truthy(xaAirRtSProve(fs, symbolToString(nth(1n, nth(2n, c))), xaAirRtSZero(), 4294967295n)))) {
    return [(al_eq(head(c), sym(">=")) ? sym(">") : sym("<=")), nth(1n, c), nth(1n, nth(2n, c))];
  } else {
    return c;
  }
}

/** Walks `or` operands, skipping any proven false under `fs` and assuming each kept operand false for the rest. */
export function xaAirRtSFoldOrLoop(cs: unknown, env: unknown, fs: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    if ((tail(acc) === null)) {
      return head(acc);
    } else {
      return cons(sym("or"), reverse(acc));
    }
  } else if (((tail(cs) === null) && (acc === null))) {
    return head(cs);
  } else if (al_truthy(xaAirRtSProvenP([sym("not"), head(cs)], env, fs))) {
    return xaAirRtSFoldOrLoop(tail(cs), env, fs, acc);
  } else {
    return xaAirRtSFoldOrLoop(tail(cs), env, xaAirRtSCondFacts(head(cs), null, env, fs), cons(head(cs), acc));
  }
}

/**
 * Combines `(or (< a 0) (< b K) rest...)` (`a`, `b` symbols, `1 <= K <= 4096`) into a single sign test
 * `(< (or (or a b) (- b K)) 0)`, sharing `xa-s-lim-0 = (- b K)` when `rest` checks `(> off (- b K))`.
 * Exact for all 64-bit signed `(a, b)` including `INT64_MIN`.
 */
export function xaAirRtSEmitIfFused(c: unknown, thenS: unknown, elseS: unknown, hasElse: unknown): unknown {
  if ((pairp(c) && al_eq(head(c), sym("or")) && pairp(tail(c)) && pairp(tail(tail(c))))) {
    const c1 = nth(1n, c);
    const c2 = nth(2n, c);
    const rest = tail(tail(tail(c)));
    if ((al_truthy(xaAirRtSFormP(c1, 3n)) &&
      al_eq(head(c1), sym("<")) &&
      symbolp(nth(1n, c1)) &&
      al_equal(nth(2n, c1), 0n) &&
      al_truthy(xaAirRtSFormP(c2, 3n)) &&
      al_eq(head(c2), sym("<")) &&
      symbolp(nth(1n, c2)) &&
      al_truthy((() => {
        const k = nth(2n, c2);
        return (numberp(k) && (al_bool((!f64p(k))) && (al_bool((k >= 1n)) && al_bool((k <= 4096n)))));
      })()))) {
      const a = nth(1n, c1);
      const b = nth(1n, c2);
      const k = nth(2n, c2);
      if ((pairp(rest) &&
        (tail(rest) === null) &&
        al_truthy(xaAirRtSFormP(head(rest), 3n)) &&
        al_eq(head(head(rest)), sym(">")) &&
        al_equal(nth(2n, head(rest)), [sym("-"), b, k]))) {
        const lim = sym("xa-s-lim-0");
        const nc = [
          sym("or"),
          [sym("<"), [sym("or"), [sym("or"), a, b], lim], 0n],
          [sym(">"), nth(1n, head(rest)), lim]
        ];
        return [
          sym("let"),
          [[lim, sym("i64"), [sym("-"), b, k]]],
          (al_truthy(hasElse) ? [sym("if"), nc, thenS, elseS] : [sym("if"), nc, thenS])
        ];
      } else {
        const sTest = [sym("<"), [sym("or"), [sym("or"), a, b], [sym("-"), b, k]], 0n];
        const nc = ((rest === null) ? sTest : cons(sym("or"), cons(sTest, rest)));
        if (al_truthy(hasElse)) {
          return [sym("if"), nc, thenS, elseS];
        } else {
          return [sym("if"), nc, thenS];
        }
      }
    } else if (al_truthy(hasElse)) {
      return [sym("if"), c, thenS, elseS];
    } else {
      return [sym("if"), c, thenS];
    }
  } else if (al_truthy(hasElse)) {
    return [sym("if"), c, thenS, elseS];
  } else {
    return [sym("if"), c, thenS];
  }
}

/** True when worklist `wl` contains a `(continue)` outside any nested `while` loop (tail-recursive for Stage-0). */
export function xaAirRtSHasContinueP(wl: unknown): unknown {
  if ((!pairp(wl))) {
    return null;
  } else {
    const f = head(wl);
    if ((pairp(f) && al_eq(head(f), sym("continue")))) {
      return true;
    } else if ((pairp(f) && al_eq(head(f), sym("while")))) {
      return xaAirRtSHasContinueP(tail(wl));
    } else if (pairp(f)) {
      return xaAirRtSHasContinueP(cons(head(f), cons(tail(f), tail(wl))));
    } else {
      return xaAirRtSHasContinueP(tail(wl));
    }
  }
}

/** True when symbol `a` is proven equal to symbol `b` in bounds facts `fs` (or syntactically identical). */
export function xaAirRtSSymEqP(a: unknown, b: unknown, fs: unknown): unknown {
  return (
    al_eq(a, b)
      ? true
      : (
        symbolp(a)
          ? (
            symbolp(b)
              ? (() => {
                const an = symbolToString(a);
                const bn = symbolToString(b);
                return (al_truthy(xaAirRtSProve(fs, an, bn, 0n)) ? xaAirRtSProve(fs, bn, an, 0n) : null);
              })()
              : null
          )
          : null
      )
  );
}

/**
 * Inverts a versioned fast loop `(while (<= v (- bound K)) body...)` into a single range guard plus bottom-tested loop
 * `(if (lens-test lens) slow (if (>= bound K) (let ((inv (- bound K))) (while 1 body... (if (> v inv) (break))))))`
 * whenever `v` is proven 0 on entry, `1 <= K <= 4096`, `bound` is invariant and non-wrapping for `bound - K`, and `body` has no `continue`.
 */
export function xaAirRtSTryInvertVersioned(lens: unknown, slowHoisted: unknown, fastStmt: unknown, fs: unknown, depth: unknown, assigned: unknown): unknown {
  if (((lens === null) || (!pairp(fastStmt)) || (!(al_eq(head(fastStmt), sym("while")))))) {
    return null;
  } else {
    const condE = nth(1n, fastStmt);
    const body = tail(tail(fastStmt));
    if ((al_truthy(xaAirRtSFormP(condE, 3n)) &&
      al_eq(head(condE), sym("<=")) &&
      symbolp(nth(1n, condE)) &&
      al_truthy(xaAirRtSFormP(nth(2n, condE), 3n)) &&
      al_eq(head(nth(2n, condE)), sym("-")) &&
      symbolp(nth(1n, nth(2n, condE))) &&
      (!(al_truthy(xaAirRtInListP(symbolToString(nth(1n, nth(2n, condE))), assigned)))) &&
      al_truthy((() => {
        const k = nth(2n, nth(2n, condE));
        const bs = nth(1n, nth(2n, condE));
        return (
          numberp(k)
            ? (
              (!f64p(k))
                ? (
                  (k >= 1n)
                    ? (
                      (k <= 4096n)
                        ? al_or(xaAirRtSSymEqAnyP(bs, lens, fs), () => xaAirRtSRoomP(fs, symbolToString(bs), (0n - k)))
                        : null
                    )
                    : null
                )
                : null
            )
            : null
        );
      })()) &&
      al_truthy((() => {
        const vn = symbolToString(nth(1n, condE));
        return (
          al_truthy(xaAirRtSProve(fs, xaAirRtSZero(), vn, 0n))
            ? xaAirRtSProve(fs, vn, xaAirRtSZero(), 0n)
            : null
        );
      })()) &&
      (!al_truthy(xaAirRtSHasContinueP(body))))) {
      const vSym = nth(1n, condE);
      const boundSym = nth(1n, nth(2n, condE));
      const k = nth(2n, nth(2n, condE));
      const invSym = stringToSymbol(("xa-s-inv-" + al_str(depth) + "-0"));
      const botLoop = cons(
        sym("while"),
        cons([sym("=="), 1n, 1n], append(body, [[sym("if"), [sym(">"), vSym, invSym], [sym("break")]]]))
      );
      return [
        sym("if"),
        xaAirRtSLensTest(lens),
        slowHoisted,
        [
          sym("if"),
          [sym(">="), boundSym, k],
          [sym("let"), [[invSym, sym("i64"), [sym("-"), boundSym, k]]], botLoop]
        ]
      ];
    } else {
      return null;
    }
  }
}

/** Emit a versioned while loop, preferring bottom-tested single-guard inversion when eligible. */
export function xaAirRtSEmitVersioned(lens: unknown, slow: unknown, fast: unknown, fs: unknown, depth: unknown, assigned: unknown): unknown {
  const slowH = xaAirRtSHoistWhile(slow, assigned, depth);
  const inv = xaAirRtSTryInvertVersioned(lens, slowH, fast, fs, depth, assigned);
  if ((!(inv === null))) {
    return inv;
  } else {
    return [sym("if"), xaAirRtSLensTest(lens), slowH, xaAirRtSHoistWhile(fast, assigned, depth)];
  }
}

/** True when `op` is a single-value Typed Alien-S ISA expression intrinsic. */
export function xaAirRtSIsaExprP(op: unknown): unknown {
  return xaAirRtInListP(
    op,
    [
      sym("x64-in8"),
      sym("x64-in16"),
      sym("x64-in32"),
      sym("x64-rdmsr"),
      sym("x64-rdtsc"),
      sym("a64-mrs")
    ]
  );
}

/** True when `op` is a void Typed Alien-S ISA statement intrinsic. */
export function xaAirRtSIsaStmtP(op: unknown): unknown {
  return xaAirRtInListP(
    op,
    [
      sym("x64-out8!"),
      sym("x64-out16!"),
      sym("x64-out32!"),
      sym("x64-wrmsr!"),
      sym("x64-hlt"),
      sym("a64-msr!"),
      sym("a64-wfi"),
      sym("a64-dc-cvac"),
      sym("a64-dc-civac"),
      sym("a64-dc-ivac"),
      sym("a64-ic-ivau"),
      sym("a64-dsb-sy"),
      sym("a64-dsb-ish"),
      sym("a64-dsb-ishst"),
      sym("a64-isb")
    ]
  );
}

/** True when `op` is a multi-value Typed Alien-S ISA intrinsic bound via `let-mv`. */
export function xaAirRtSIsaMvP(op: unknown): unknown {
  return xaAirRtInListP(
    op,
    [
      sym("x64-cpuid"),
      sym("x64-rdrand"),
      sym("x64-rdseed"),
      sym("a64-rndr"),
      sym("a64-rndrrs"),
      sym("a64-hvc0"),
      sym("a64-smc0")
    ]
  );
}

/** Validates an allowlisted AArch64 system register symbol for read (`"r"`) or write (`"w"`) access. */
// local
function xaAirRtSChkSysreg(sym_2: unknown, dir: unknown): unknown {
  const okSym = (
    (symbolp(sym_2) && (!(sym_2 === null)))
      ? true
      : (() => { throw new Error("Alien-S: a64-mrs/a64-msr! expects a system register symbol"); })()
  );
  const nm = symbolToString(sym_2);
  const info = xaAirA64SysregInfo(nm);
  if ((info === null)) {
    throw new Error(("Alien-S: disallowed or unknown AArch64 sysreg " + nm));
  } else if ((al_equal(dir, "r") && al_equal(nth(1n, info), "wo"))) {
    throw new Error(("Alien-S: cannot read write-only AArch64 sysreg " + nm));
  } else if ((al_equal(dir, "w") && al_equal(nth(1n, info), "ro"))) {
    throw new Error(("Alien-S: cannot write read-only AArch64 sysreg " + nm));
  } else {
    return nm;
  }
}

/** Expands a list of `i64` ISA arguments left-to-right. */
// local
function xaAirRtSIsaArgs(xs: unknown, env: unknown, fs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaAirRtSIsaArgs(tail(xs), env, fs, cons(xaAirRtSExpr(head(xs), sym("i64"), env, fs), acc));
  }
}

/** Expands a single-value Typed Alien-S ISA expression into an Alien-S v2 `(isa ...)` form. */
export function xaAirRtSExpandIsaExpr(x: unknown, env: unknown, fs: unknown): unknown {
  const op = head(x);
  const n = xaListLen(x);
  if ((al_eq(op, sym("a64-mrs")) && (n === 2n))) {
    return [sym("isa"), "a64-mrs", xaAirRtSChkSysreg(nth(1n, x), "r")];
  } else if ((al_eq(op, sym("x64-rdtsc")) && (n === 1n))) {
    return [sym("isa"), "x64-rdtsc"];
  } else if ((al_truthy(xaAirRtInListP(op, [sym("x64-in8"), sym("x64-in16"), sym("x64-in32"), sym("x64-rdmsr")])) &&
    (n === 2n))) {
    return [sym("isa"), symbolToString(op), xaAirRtSExpr(nth(1n, x), sym("i64"), env, fs)];
  } else {
    throw new Error(("Alien-S: wrong operand count for ISA intrinsic " + symbolToString(op)));
  }
}

/** Expands a void Typed Alien-S ISA statement into an Alien-S v2 `(isa-void ...)` form. */
export function xaAirRtSExpandIsaStmt(x: unknown, env: unknown, fs: unknown): unknown {
  const op = head(x);
  const n = xaListLen(x);
  if ((al_eq(op, sym("a64-msr!")) && (n === 3n))) {
    return [
      sym("isa-void"),
      "a64-msr",
      xaAirRtSChkSysreg(nth(1n, x), "w"),
      xaAirRtSExpr(nth(2n, x), sym("i64"), env, fs)
    ];
  } else if ((al_truthy(xaAirRtInListP(
      op,
      [
        sym("x64-hlt"),
        sym("a64-wfi"),
        sym("a64-dsb-sy"),
        sym("a64-dsb-ish"),
        sym("a64-dsb-ishst"),
        sym("a64-isb")
      ]
    )) &&
    (n === 1n))) {
    return [sym("isa-void"), symbolToString(op)];
  } else if ((al_truthy(xaAirRtInListP(
      op,
      [sym("a64-dc-cvac"), sym("a64-dc-civac"), sym("a64-dc-ivac"), sym("a64-ic-ivau")]
    )) &&
    (n === 2n))) {
    return [sym("isa-void"), symbolToString(op), xaAirRtSExpr(nth(1n, x), sym("i64"), env, fs)];
  } else if ((al_truthy(xaAirRtInListP(op, [sym("x64-out8!"), sym("x64-out16!"), sym("x64-out32!"), sym("x64-wrmsr!")])) &&
    (n === 3n))) {
    const kind = (al_eq(op, sym("x64-out8!")) ? "x64-out8" : (al_eq(op, sym("x64-out16!")) ? "x64-out16" : (al_eq(op, sym("x64-out32!")) ? "x64-out32" : "x64-wrmsr")));
    return [
      sym("isa-void"),
      kind,
      xaAirRtSExpr(nth(1n, x), sym("i64"), env, fs),
      xaAirRtSExpr(nth(2n, x), sym("i64"), env, fs)
    ];
  } else {
    throw new Error(("Alien-S: wrong operand count for ISA statement " + symbolToString(op)));
  }
}

/** Validates `(let-mv ((name i64) ...) ...)` binding slots, returning `(bindings body-env facts names)`. */
// local
function xaAirRtSMvBinds(bs: unknown, env: unknown, fs: unknown, seen: unknown, acc: unknown, names: unknown): unknown {
  if ((bs === null)) {
    return [reverse(acc), env, fs, names];
  } else {
    const b = head(bs);
    const _ok = (
      (al_truthy(xaAirRtSFormP(b, 2n)) && al_eq(nth(1n, b), sym("i64")))
        ? true
        : (() => { throw new Error("Alien-S: let-mv binding must be (name i64)"); })()
    );
    const nm = xaAirRtSName(head(b));
    const _dup = (
      (xaSbGet(nm, seen) === null)
        ? true
        : (() => { throw new Error(("Alien-S: duplicate let-mv binding " + nm)); })()
    );
    return xaAirRtSMvBinds(tail(bs), xaSbPut(nm, sym("i64"), env), xaAirRtSElim(fs, nm), xaSbPut(nm, true, seen), cons([head(b), sym("i64")], acc), cons(nm, names));
  }
}

/** Expands `(let-mv ((name i64) ...) <mv-isa-form> body...)` into Alien-S v2 `let-mv` over `(isa ...)`. */
export function xaAirRtSExpandLetMv(x: unknown, env: unknown, fs: unknown, brk: unknown): unknown {
  const bsRaw = nth(1n, x);
  const mve = nth(2n, x);
  const body = tail(tail(tail(x)));
  const _ok = (
    (pairp(mve) && al_truthy(xaAirProperListP(mve)) && al_truthy(xaAirRtSIsaMvP(head(mve))))
      ? true
      : (() => { throw new Error("Alien-S: let-mv expects a multi-value ISA intrinsic"); })()
  );
  const kind = symbolToString(head(mve));
  const info = xaAirIsaInfo(kind);
  const nargs = nth(1n, info);
  const ndsts = nth(2n, info);
  const _aok = (
    (xaListLen(tail(mve)) === nargs)
      ? true
      : (() => { throw new Error(("Alien-S: wrong operand count for " + kind)); })()
  );
  const _dok = (
    (xaListLen(bsRaw) === ndsts)
      ? true
      : (() => { throw new Error(("Alien-S: wrong let-mv binding count for " + kind)); })()
  );
  const eargs = xaAirRtSIsaArgs(tail(mve), env, fs, null);
  const b = xaAirRtSMvBinds(bsRaw, env, fs, new Map(), null, null);
  const r = xaAirRtSStmts(body, nth(1n, b), nth(2n, b), brk, null, null);
  const names = nth(3n, b);
  return [
    cons(sym("let-mv"), cons(nth(0n, b), cons(cons(sym("isa"), cons(kind, eargs)), nth(0n, r)))),
    xaAirRtSElimAll(nth(1n, r), names),
    nth(2n, r),
    xaAirRtSBrkElim(nth(3n, r), brk, names, null)
  ];
}

