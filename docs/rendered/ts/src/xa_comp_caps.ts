// [Alien pure view (ts) | 176 fns, 0 structs | 0 effectful]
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

/**
 * Maps one capability name to its bitmask (`io`=1, `fs-ro`=2, `fs-rw`=4, `fs`=6, `net`=8, `exec`=16,
 * `actors`=32, `jit`=64, `try`=128, `dyn`=256, `ffi`=512; composites `io+ffi`, `io+fs-ro`, `io+fs-rw` OR theirs).
 */
export function xaCapOneMask(c: unknown): unknown {
  return xaStrCase(
    c,
    "io"(1n),
    "fs-ro"(2n),
    "fs-rw"(4n),
    "fs"(6n),
    "net"(8n),
    "exec"(16n),
    "actors"(32n),
    "jit"(64n),
    "try"(128n),
    "dyn"(256n),
    "ffi"(512n),
    "io+ffi"(513n),
    "io+fs-ro"(3n),
    "io+fs-rw"(5n),
    t(0n)
  );
}

/** Folds a list of capability names into a combined capability bitmask. */
export function xaCapsToMaskLoop(caps: unknown, acc: unknown): unknown {
  if ((caps === null)) {
    return acc;
  } else {
    return xaCapsToMaskLoop(tail(caps), (acc | xaCapOneMask(head(caps))));
  }
}

/** Converts a list of capability name strings into a single integer bitmask. */
export function xaCapsToMask(caps: unknown): unknown {
  return xaCapsToMaskLoop(caps, 0n);
}

/** Decodes a capability bitmask back into its ordered list of capability name strings. */
export function xaMaskToCaps(mask: unknown): unknown {
  const c9 = ((!(al_equal((mask & 512n), 0n))) ? ["ffi"] : null);
  const c8 = ((!(al_equal((mask & 256n), 0n))) ? cons("dyn", c9) : c9);
  const c7 = ((!(al_equal((mask & 128n), 0n))) ? cons("try", c8) : c8);
  const c6 = ((!(al_equal((mask & 64n), 0n))) ? cons("jit", c7) : c7);
  const c5 = ((!(al_equal((mask & 32n), 0n))) ? cons("actors", c6) : c6);
  const c4 = ((!(al_equal((mask & 16n), 0n))) ? cons("exec", c5) : c5);
  const c3 = ((!(al_equal((mask & 8n), 0n))) ? cons("net", c4) : c4);
  const c2 = ((!(al_equal((mask & 4n), 0n))) ? cons("fs-rw", c3) : c3);
  const c1 = ((!(al_equal((mask & 2n), 0n))) ? cons("fs-ro", c2) : c2);
  if ((!(al_equal((mask & 1n), 0n)))) {
    return cons("io", c1);
  } else {
    return c1;
  }
}

/** Inserts a non-nil string into a small deduplicated capability/callee list. */
export function xaFncapAddCap(c: unknown, acc: unknown): unknown {
  if ((c === null)) {
    return acc;
  } else if (stringp(c)) {
    if (al_truthy(xaStrInListP(c, acc))) {
      return acc;
    } else {
      return cons(c, acc);
    }
  } else if (al_truthy(xaFncapCapMemberP(c, acc))) {
    return acc;
  } else {
    return cons(c, acc);
  }
}

/**
 * Structural membership test for a non-string capability item, so an instantiated call-site effect
 * variable `("euv" e)` merges into an effect union without tripping the string-only fast path.
 */
export function xaFncapCapMemberP(c: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), c)) {
    return true;
  } else {
    return xaFncapCapMemberP(c, tail(xs));
  }
}

/** Unions two deduplicated string lists used during per-function capability and escape scanning. */
export function xaFncapUnionCaps(cs: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return acc;
  } else {
    return xaFncapUnionCaps(tail(cs), xaFncapAddCap(head(cs), acc));
  }
}

/** Separates `"dyn"` from concrete capability names in a function's declared capability list. */
export function xaFncapSplitDyn(cs: unknown, hasdyn: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return cons(hasdyn, reverse(acc));
  } else if (al_equal(head(cs), "dyn")) {
    return xaFncapSplitDyn(tail(cs), true, acc);
  } else {
    return xaFncapSplitDyn(tail(cs), hasdyn, cons(head(cs), acc));
  }
}

/** Looks up an external `.xao2` function's recorded capability bitmask under `" ?xc <name>"` in `globs`. */
export function xaFncapExtLookup(nm: unknown, globs: unknown): unknown {
  if ((globs === null)) {
    return null;
  } else {
    const h1 = xaSbGet((" ?xc " + stringDowncase(nm)), globs);
    if ((al_bool((h1 === null)) === null)) {
      return h1;
    } else {
      return xaSbGet((" ?xc " + nm), globs);
    }
  }
}

/** Pushes all test and body expressions of `cond` clauses onto the per-function capability scan stack. */
export function xaFncapPushCond(cls: unknown, bnd: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const cl = head(cls);
    const s1 = (pairp(cl) ? xaPushExprsWith(bnd, stk, cl) : stk);
    return xaFncapPushCond(tail(cls), bnd, s1);
  }
}

/** Pushes all `case` clause bodies onto the per-function capability scan stack. */
export function xaFncapPushCase(cls: unknown, bnd: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const cl = head(cls);
    const s1 = (pairp(cl) ? xaPushExprsWith(bnd, stk, tail(cl)) : stk);
    return xaFncapPushCase(tail(cls), bnd, s1);
  }
}

/** Pushes `let` initializer RHS expressions onto the per-function capability scan stack. */
export function xaFncapPushLetRhss(bnds: unknown, bnd: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return stk;
  } else {
    const b = head(bnds);
    const s1 = ((pairp(b) && pairp(tail(b))) ? cons(cons(nth(1n, b), bnd), stk) : stk);
    return xaFncapPushLetRhss(tail(bnds), bnd, s1);
  }
}

/** Sequentially pushes `let*` initializer RHSs while extending lexical shadowing `bnd` for capability scanning. */
export function xaFncapPushLetstar(bnds: unknown, bnd: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return cons(bnd, stk);
  } else {
    const b = head(bnds);
    if (((pairp(b) === null) || (pairp(tail(b)) === null))) {
      return xaFncapPushLetstar(tail(bnds), bnd, stk);
    } else {
      const s1 = cons(cons(nth(1n, b), bnd), stk);
      const nm = al_str(xaMacBndVar(b));
      return xaFncapPushLetstar(tail(bnds), xaAvlPut(nm, true, bnd), s1);
    }
  }
}

/**
 * Scan state: (caps_mask calset callist ind effesc escfns esclams pmapfns pmaplams escbis hasu targs evars)
 * Allocates an empty 13-slot capability scan state seeded with initial capability mask `caps0`.
 */
export function xaFncapStNew(caps0: unknown): unknown {
  return [caps0, null, null, null, null, null, null, null, null, null, 0n, null, null];
}

/** Sets a required capability's bit in slot 0 of the capability scan state. */
export function xaFncapStCap(st: unknown, rc: unknown): unknown {
  if ((rc === null)) {
    return st;
  } else {
    const cm = xaCapOneMask(rc);
    const oldm = nth(0n, st);
    if (al_equal((oldm & cm), cm)) {
      return st;
    } else {
      return [
        (oldm | cm),
        nth(1n, st),
        nth(2n, st),
        nth(3n, st),
        nth(4n, st),
        nth(5n, st),
        nth(6n, st),
        nth(7n, st),
        nth(8n, st),
        nth(9n, st),
        nth(10n, st),
        nth(11n, st),
        nth(12n, st)
      ];
    }
  }
}

/** Bitwise-ORs a capability bitmask directly into slot 0 of the capability scan state. */
export function xaFncapStMask(st: unknown, mask: unknown): unknown {
  const oldm = nth(0n, st);
  if (al_equal((oldm & mask), mask)) {
    return st;
  } else {
    return [
      (oldm | mask),
      nth(1n, st),
      nth(2n, st),
      nth(3n, st),
      nth(4n, st),
      nth(5n, st),
      nth(6n, st),
      nth(7n, st),
      nth(8n, st),
      nth(9n, st),
      nth(10n, st),
      nth(11n, st),
      nth(12n, st)
    ];
  }
}

/** Unions invoked polymorphic effect variable names `evs` into slot 12 (`evars`) of the capability scan state. */
export function xaFncapStEvars(st: unknown, evs: unknown): unknown {
  if ((evs === null)) {
    return st;
  } else {
    return [
      nth(0n, st),
      nth(1n, st),
      nth(2n, st),
      nth(3n, st),
      nth(4n, st),
      nth(5n, st),
      nth(6n, st),
      nth(7n, st),
      nth(8n, st),
      nth(9n, st),
      nth(10n, st),
      nth(11n, st),
      xaFncapUnionCaps(evs, nth(12n, st))
    ];
  }
}

/** Records a typed-effect call-site argument entry in slot 11 (`targs`) of the capability scan state. */
export function xaFncapStTarg(st: unknown, item: unknown): unknown {
  return [
    nth(0n, st),
    nth(1n, st),
    nth(2n, st),
    nth(3n, st),
    nth(4n, st),
    nth(5n, st),
    nth(6n, st),
    nth(7n, st),
    nth(8n, st),
    nth(9n, st),
    nth(10n, st),
    cons(item, nth(11n, st)),
    nth(12n, st)
  ];
}

/** Records a direct user-function call dependency in slots 1–2 of the capability scan state. */
export function xaFncapStCallee(st: unknown, hn: unknown): unknown {
  if ((!(xaSbHasP(hn, nth(1n, st)) === null))) {
    return st;
  } else {
    return [
      nth(0n, st),
      xaAvlPut(hn, true, nth(1n, st)),
      cons(hn, nth(2n, st)),
      nth(3n, st),
      nth(4n, st),
      nth(5n, st),
      nth(6n, st),
      nth(7n, st),
      nth(8n, st),
      nth(9n, st),
      nth(10n, st),
      nth(11n, st),
      nth(12n, st)
    ];
  }
}

/**
 * Marks slot 3 (`ind`) when a function performs an indirect/dynamic closure call whose target carries no
 * tracked effect; `t` always wins over an earlier effect-tracked `'tracked` marker.
 */
export function xaFncapStInd(st: unknown): unknown {
  if (al_eq(nth(3n, st), true)) {
    return st;
  } else {
    return [
      nth(0n, st),
      nth(1n, st),
      nth(2n, st),
      true,
      nth(4n, st),
      nth(5n, st),
      nth(6n, st),
      nth(7n, st),
      nth(8n, st),
      nth(9n, st),
      nth(10n, st),
      nth(11n, st),
      nth(12n, st)
    ];
  }
}

/**
 * Marks slot 3 (`ind`) as an EFFECT-TRACKED dynamic closure call: the target's effect is published by a
 * type the effect checker already charges the caller for (a callback read out of an `(Router !e)` field,
 * say), so `!dyn` isolation does not have to cover it even when the module has escaping effectful closures.
 */
export function xaFncapStIndTracked(st: unknown): unknown {
  if ((nth(3n, st) === null)) {
    return [
      nth(0n, st),
      nth(1n, st),
      nth(2n, st),
      sym("tracked"),
      nth(4n, st),
      nth(5n, st),
      nth(6n, st),
      nth(7n, st),
      nth(8n, st),
      nth(9n, st),
      nth(10n, st),
      nth(11n, st),
      nth(12n, st)
    ];
  } else {
    return st;
  }
}

/**
 * Joins two indirection markers: an untracked call (`t`) wins over an effect-tracked one (`'tracked`),
 * which wins over no indirection at all.
 */
export function xaFncapIndJoin(a: unknown, b: unknown): unknown {
  if ((al_eq(a, true) || al_eq(b, true))) {
    return true;
  } else if (((a === null) && (b === null))) {
    return null;
  } else if ((((a === null) || al_eq(a, sym("tracked"))) && ((b === null) || al_eq(b, sym("tracked"))))) {
    return sym("tracked");
  } else {
    return true;
  }
}

/** Records an effectful builtin escaping as a first-class value (setting `effesc`, `caps_mask`, and `escbis`). */
export function xaFncapStEscbi(st: unknown, nm: unknown, rc: unknown): unknown {
  const nc = (nth(0n, st) | xaCapOneMask(rc));
  const nb = xaFncapAddCap(nm, nth(9n, st));
  return [
    nc,
    nth(1n, st),
    nth(2n, st),
    nth(3n, st),
    true,
    nth(5n, st),
    nth(6n, st),
    nth(7n, st),
    nth(8n, st),
    nb,
    nth(10n, st),
    nth(11n, st),
    nth(12n, st)
  ];
}

/**
 * Records an effect-carrying parameter or binding escaping as a first-class value: same bookkeeping as
 * `xa-fncap-st-escbi`, but tagged so the `!dyn` diagnostic does not call it an effectful builtin.
 */
export function xaFncapStEscpv(st: unknown, nm: unknown, rc: unknown): unknown {
  return xaFncapStEscbi(st, (" ?pv " + nm), rc);
}

/** Records a user function escaping as a first-class value in `escfns` (slot 5) for post-fixpoint effect checks. */
export function xaFncapStEscfn(st: unknown, nm: unknown): unknown {
  const nf = xaFncapAddCap(nm, nth(5n, st));
  return [
    nth(0n, st),
    nth(1n, st),
    nth(2n, st),
    nth(3n, st),
    nth(4n, st),
    nf,
    nth(6n, st),
    nth(7n, st),
    nth(8n, st),
    nth(9n, st),
    nth(10n, st),
    nth(11n, st),
    nth(12n, st)
  ];
}

/** Records an escaping `lambda` `(bnd body)` in `esclams` (slot 6) for deferred nested effect analysis. */
export function xaFncapStEsclam(st: unknown, nbnd: unknown, lbody: unknown): unknown {
  return [
    nth(0n, st),
    nth(1n, st),
    nth(2n, st),
    nth(3n, st),
    nth(4n, st),
    nth(5n, st),
    cons([nbnd, lbody], nth(6n, st)),
    nth(7n, st),
    nth(8n, st),
    nth(9n, st),
    nth(10n, st),
    nth(11n, st),
    nth(12n, st)
  ];
}

/**
 * Records a user function passed as a parallel worker (`pmap`/`pmap-vec`/`pfold`/`par-let`/`future`) for
 * purity verification.
 */
export function xaFncapStPmapfn(st: unknown, nm: unknown): unknown {
  const np = xaFncapAddCap(nm, nth(7n, st));
  return [
    nth(0n, st),
    nth(1n, st),
    nth(2n, st),
    nth(3n, st),
    nth(4n, st),
    nth(5n, st),
    nth(6n, st),
    np,
    nth(8n, st),
    nth(9n, st),
    nth(10n, st),
    nth(11n, st),
    nth(12n, st)
  ];
}

/** Records an inline lambda passed as a parallel worker in `pmaplams` (slot 8) for worker-purity verification. */
export function xaFncapStPmaplam(st: unknown, nbnd: unknown, lbody: unknown): unknown {
  return [
    nth(0n, st),
    nth(1n, st),
    nth(2n, st),
    nth(3n, st),
    nth(4n, st),
    nth(5n, st),
    nth(6n, st),
    nth(7n, st),
    cons([nbnd, lbody], nth(8n, st)),
    nth(9n, st),
    nth(10n, st),
    nth(11n, st),
    nth(12n, st)
  ];
}

/**
 * Sets bitmask flags in `hasu` (slot 10): bit 1 marks real uniqueness/arena use, bit 2 marks a typed
 * `let`/`let*`/`lambda`/`bind` annotation wrapper requiring `xa-gtyp-check-mod-lim` and post-typecheck stripping.
 */
export function xaFncapStUniqBit(st: unknown, bit: unknown): unknown {
  const old = nth(10n, st);
  if (((old & bit) === bit)) {
    return st;
  } else {
    return [
      nth(0n, st),
      nth(1n, st),
      nth(2n, st),
      nth(3n, st),
      nth(4n, st),
      nth(5n, st),
      nth(6n, st),
      nth(7n, st),
      nth(8n, st),
      nth(9n, st),
      (old | bit),
      nth(11n, st),
      nth(12n, st)
    ];
  }
}

/**
 * Sets bit 1 of `hasu` (slot 10) when `__xa_uniq`, `with-arena`, or a `!T` lambda param is encountered to
 * trigger uniqueness checking.
 */
export function xaFncapStUniq(st: unknown): unknown {
  return xaFncapStUniqBit(st, 1n);
}

/** Parses a raw parameter type as an explicit effect-annotated `(fn (A ...) R eff)` (unwrapping `(? ...)`), returning `("eff" mask evars)` or `nil`. */
export function xaFncapRawtFnEff(rawt: unknown): unknown {
  if ((pairp(rawt) &&
    al_truthy(xaProperListP(rawt)) &&
    symbolp(head(rawt)) &&
    al_equal(stringDowncase(al_str(head(rawt))), "?") &&
    al_equal(xaListLen(tail(rawt)), 1n))) {
    return xaFncapRawtFnEff(nth(1n, rawt));
  } else if ((pairp(rawt) &&
    al_truthy(xaProperListP(rawt)) &&
    symbolp(head(rawt)) &&
    al_equal(stringDowncase(al_str(head(rawt))), "or"))) {
    return xaFncapRawtOrFnEff(tail(rawt));
  } else if ((pairp(rawt) &&
    al_truthy(xaProperListP(rawt)) &&
    symbolp(head(rawt)) &&
    al_equal(stringDowncase(al_str(head(rawt))), "fn") &&
    al_equal(xaListLen(tail(rawt)), 3n))) {
    return xaParseFnTypeEff(nth(3n, rawt), null, null);
  } else {
    return null;
  }
}

/**
 * True when a raw union member without an explicit `(fn ... eff)` annotation may still hold an unannotated callable
 * (`any`, bare `fn`/`function`, effect-less `(fn ...)`/`(function ...)`, or a nullable wrapper around one).
 */
export function xaFncapRawtMayBeFnP(rawt: unknown): unknown {
  if ((rawt === null)) {
    return null;
  } else if (symbolp(rawt)) {
    return xaStrIn(stringDowncase(al_str(rawt)), "any", "fn", "function");
  } else if ((pairp(rawt) && al_truthy(xaProperListP(rawt)) && symbolp(head(rawt)))) {
    const hs = stringDowncase(al_str(head(rawt)));
    if (al_truthy(xaStrIn(hs, "fn", "function"))) {
      return true;
    } else if ((al_equal(hs, "?") && al_equal(xaListLen(tail(rawt)), 1n))) {
      return xaFncapRawtMayBeFnP(nth(1n, rawt));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Worker of `xa-fncap-rawt-or-fn-eff` joining the effects of every effect-annotated callable member in a union,
 * returning `nil` (opaque callable) if any member may hold an unannotated callable or if no member carries an effect.
 */
export function xaFncapRawtOrFnEffLoop(ms: unknown, found: unknown, mask: unknown, evs: unknown): unknown {
  if ((pairp(ms) === null)) {
    if (al_truthy(found)) {
      return ["eff", mask, evs];
    } else {
      return null;
    }
  } else {
    const m = head(ms);
    const pe = xaFncapRawtFnEff(m);
    if ((!(pe === null))) {
      return xaFncapRawtOrFnEffLoop(tail(ms), true, (mask | nth(1n, pe)), xaFncapUnionCaps(nth(2n, pe), evs));
    } else if (al_truthy(xaFncapRawtMayBeFnP(m))) {
      return null;
    } else {
      return xaFncapRawtOrFnEffLoop(tail(ms), found, mask, evs);
    }
  }
}

/**
 * Returns the joined effect spec of all effect-annotated `(fn ...)` members of a union annotation, or `nil` when any
 * member is an unannotated callable (`any`/`fn`/effect-less `(fn ...)`) so impure union arms cannot masquerade as pure.
 */
export function xaFncapRawtOrFnEff(ms: unknown): unknown {
  return xaFncapRawtOrFnEffLoop(ms, null, 0n, null);
}

/**
 * Builds initial lexical binding map `bnd0` mapping each parameter to `("eff" mask evars)` if effect-annotated,
 * to `("eff" mask evars "cont")` if it is a CONTAINER of effect-polymorphic callbacks, else `t`. A `"cont"`
 * entry is read only by the effect-tracking test (`xa-fncap-eff-tracked-p`): every escape rule keeps
 * ignoring it, because merely projecting a callback out of such a parameter is not an escape.
 * Binds `nm` to `val` in `bnd`, recording `" ?has_eff_bnd"` whenever `val` carries an effect or tracked status.
 */
export function xaFncapPutBnd(nm: unknown, val: unknown, bnd: unknown): unknown {
  if (al_eq(val, true)) {
    return xaAvlPut(nm, true, bnd);
  } else {
    return xaAvlPut(" ?has_eff_bnd", true, xaAvlPut(nm, val, bnd));
  }
}

/** Seeds the capability scanner's lexical binding map `bnd` from function parameters with effect-annotated entries marked. */
export function xaFncapInitBnd(params: unknown, rawps: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    const nm = al_str(head(params));
    const rt = (pairp(rawps) ? head(rawps) : null);
    const pe = xaFncapRawtFnEff(rt);
    const ce = ((pe === null) ? xaFncapRawtContEff(rt) : null);
    const rnext = (pairp(rawps) ? tail(rawps) : null);
    return xaFncapInitBnd(tail(params), rnext, xaFncapPutBnd(nm, ((!(pe === null)) ? pe : ((!(ce === null)) ? ce : true)), acc));
  }
}

/**
 * Effect spec of a parameter whose effect-polymorphic callbacks sit inside a container type
 * (`(list (fn (A) R !e))`, `(map K (fn (A) R !e))`), tagged `"cont"`, or `nil` when it carries none or when any
 * other slot of it could hold an unannotated callable (`xa-fncap-rawt-calls-eff-p`), which a projection could read.
 */
export function xaFncapRawtContEff(rawt: unknown): unknown {
  const pe = xaFncapRawtArgEff(rawt);
  if ((pairp(pe) && (!(nth(2n, pe) === null)) && al_truthy(xaFncapRawtCallsEffP([rawt])))) {
    return ["eff", nth(1n, pe), nth(2n, pe), "cont"];
  } else {
    return null;
  }
}

/**
 * Extends `bnd` with lambda parameters from `rawps` as plain opaque bindings, never trusting a `(fn ... eff)`
 * annotation on them: nothing verifies what a caller passes to a lambda, so calling one must stay an `ind`/`!dyn` call.
 */
export function xaFncapBindLamParams(rawps: unknown, bnd: unknown): unknown {
  if ((rawps === null)) {
    return bnd;
  } else {
    const p = head(rawps);
    if ((pairp(p) && symbolp(head(p)) && pairp(tail(p)))) {
      return xaFncapBindLamParams(tail(rawps), xaAvlPut(al_str(head(p)), true, bnd));
    } else if (symbolp(p)) {
      return xaFncapBindLamParams(tail(rawps), xaAvlPut(al_str(p), true, bnd));
    } else {
      return xaFncapBindLamParams(tail(rawps), bnd);
    }
  }
}

/**
 * True when `ps` is a proper list of plain 2-element `(param type)` pairs with no `&rest`, refinements, or
 * `error` parameter shadowing the builtin `error`.
 */
export function xaFncapStubParamsOkP(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((pairp(ps) === null)) {
    return null;
  } else {
    const p = head(ps);
    if ((pairp(p) &&
      al_truthy(xaProperListP(p)) &&
      al_equal(xaListLen(p), 2n) &&
      symbolp(head(p)) &&
      (!(al_equal(stringDowncase(al_str(head(p))), "error"))) &&
      (!(al_equal(stringDowncase(al_str(head(p))), "&rest"))))) {
      return xaFncapStubParamsOkP(tail(ps));
    } else {
      return null;
    }
  }
}

/**
 * True when `val` is a literal 5-element `(lambda ((p0 T0) ...) -> R (error "<msg>"))` stub with no header
 * contracts/refinements and unshadowed builtin `error` (not in `bnd`, `funs`, or its own parameters), so its
 * declared effect annotation stays sound even under `--no-typecheck`.
 */
export function xaFncapPureErrLamP(val: unknown, bnd: unknown, funs: unknown): unknown {
  return (
    pairp(val)
      ? (
        al_truthy(xaProperListP(val))
          ? (
            al_equal(xaListLen(val), 5n)
              ? (
                symbolp(head(val))
                  ? (
                    al_equal(stringDowncase(al_str(head(val))), "lambda")
                      ? (
                        al_truthy(xaFncapStubParamsOkP(nth(1n, val)))
                          ? (
                            symbolp(nth(2n, val))
                              ? (
                                al_equal(al_str(nth(2n, val)), "->")
                                  ? (
                                    (xaSbHasP("error", bnd) === null)
                                      ? (
                                        (xaSbHasP("error", funs) === null)
                                          ? (() => {
                                            const body = nth(4n, val);
                                            return (
                                              pairp(body)
                                                ? (
                                                  al_truthy(xaProperListP(body))
                                                    ? (
                                                      al_equal(xaListLen(body), 2n) &&
                                                      (symbolp(head(body)) && (al_equal(al_str(head(body)), "error") && stringp(nth(1n, body))))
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
  );
}

/**
 * Extracts an explicit `(fn ... eff)` effect annotation from a typed `let` binding's 3-arg `(__xa_uniq _ rhs (quote T))`
 * RHS, trusting it only for a literal lambda whose body the checker itself walks (or an unshadowed pure
 * `(error "<msg>")` stub when `--no-typecheck` is set), never for an opaque value.
 */
export function xaFncapLetBndPeff(b: unknown, notc: unknown, bnd: unknown, funs: unknown): unknown {
  if (((pairp(b) === null) || (pairp(tail(b)) === null))) {
    return null;
  } else {
    const rhs = nth(1n, b);
    if ((pairp(rhs) &&
      symbolp(head(rhs)) &&
      al_equal(al_str(head(rhs)), "__xa_uniq") &&
      pairp(tail(rhs)) &&
      pairp(tail(tail(rhs))) &&
      pairp(tail(tail(tail(rhs)))) &&
      pairp(nth(3n, rhs)) &&
      al_equal(head(nth(3n, rhs)), sym("quote")) &&
      pairp(tail(nth(3n, rhs))))) {
      const pe = xaFncapRawtFnEff(nth(1n, nth(3n, rhs)));
      const val = nth(2n, rhs);
      if ((pairp(val) &&
        symbolp(head(val)) &&
        al_equal(stringDowncase(al_str(head(val))), "lambda") &&
        ((notc === null) ||
          ((!(al_eq(funs, sym("no-funs")))) && al_truthy(xaFncapPureErrLamP(val, bnd, funs)))))) {
        return pe;
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Extends `bnd` with parallel `let` bindings, preserving typed `(fn ... eff)` annotations when typechecking is enabled. */
export function xaFncapBindLetBnds(bnds: unknown, bnd: unknown, notc: unknown): unknown {
  if ((bnds === null)) {
    return bnd;
  } else {
    const b = head(bnds);
    if ((pairp(b) && pairp(tail(b)))) {
      const nm = al_str(xaMacBndVar(b));
      const pe = xaFncapLetBndPeff(b, notc, bnd, sym("no-funs"));
      return xaFncapBindLetBnds(tail(bnds), xaFncapPutBnd(nm, ((pe === null) ? true : pe), bnd), notc);
    } else {
      return xaFncapBindLetBnds(tail(bnds), bnd, notc);
    }
  }
}

/** Sequentially pushes `let*` initializer RHSs while extending `bnd` with explicit `(fn ... eff)` annotations when typechecking is enabled. */
export function xaFncapPushLetstarEff(bnds: unknown, bnd: unknown, stk: unknown, notc: unknown): unknown {
  if ((bnds === null)) {
    return cons(bnd, stk);
  } else {
    const b = head(bnds);
    if (((pairp(b) === null) || (pairp(tail(b)) === null))) {
      return xaFncapPushLetstarEff(tail(bnds), bnd, stk, notc);
    } else {
      const s1 = cons(cons(nth(1n, b), bnd), stk);
      const nm = al_str(xaMacBndVar(b));
      const pe = xaFncapLetBndPeff(b, notc, bnd, sym("no-funs"));
      return xaFncapPushLetstarEff(tail(bnds), xaFncapPutBnd(nm, ((pe === null) ? true : pe), bnd), s1, notc);
    }
  }
}

/**
 * Effect carried by a parameter whose EFFECT-POLYMORPHIC callbacks sit INSIDE a container
 * (`(list (fn (A) R !e))`, `(map K (fn (A) R !e))`, `(tuple i64 (fn (A) R !e))`), so an effectful function
 * may be built into such an argument exactly as it may be passed directly, bounded by the effect the call
 * site instantiates. Only the argument-checking path uses this wider search; a parameter's own binding
 * keeps the narrow `xa-fncap-rawt-fn-eff` reading, and a nominal effect argument such as `(Router !e)` is
 * left to the precise generic checker.
 */
export function xaFncapRawtArgEff(rawt: unknown): unknown {
  const direct = xaFncapRawtFnEff(rawt);
  if ((!(direct === null))) {
    return direct;
  } else if (((pairp(rawt) === null) || (xaProperListP(rawt) === null) || (symbolp(head(rawt)) === null))) {
    return null;
  } else {
    const hs = stringDowncase(al_str(head(rawt)));
    if (al_equal(hs, "fn")) {
      return null;
    } else {
      return xaFncapRawtArgEffList(tail(rawt), null);
    }
  }
}

/**
 * Returns the single EFFECT-POLYMORPHIC callback effect a container type's arguments agree on, `nil` when
 * there is none, or `'multi` when two different ones appear (which no single positional effect can
 * describe). Only an effect variable widens the escape rule: a container of concretely effectful callbacks
 * keeps the historical "cannot escape as first-class value without !dyn" treatment.
 */
export function xaFncapRawtArgEffList(xs: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return acc;
  } else {
    const pe = xaFncapRawtArgEff(head(xs));
    if (al_eq(pe, sym("multi"))) {
      return sym("multi");
    } else if (((pe === null) || (nth(2n, pe) === null))) {
      return xaFncapRawtArgEffList(tail(xs), acc);
    } else if ((acc === null)) {
      return xaFncapRawtArgEffList(tail(xs), pe);
    } else if (al_equal(acc, pe)) {
      return xaFncapRawtArgEffList(tail(xs), acc);
    } else {
      return sym("multi");
    }
  }
}

/**
 * Collects `(idx . ("eff" mask evars))` entries for all effect-carrying parameters of `rawps`.
 * Effect an argument at this parameter must satisfy. A direct `(fn ... eff)` annotation always counts; a
 * container's element effect counts only when the callee itself declares every effect variable it names,
 * because only then can the callee propagate that effect to its own caller.
 */
export function xaFncapParamEff(rawt: unknown, decl: unknown): unknown {
  const direct = xaFncapRawtFnEff(rawt);
  if ((!(direct === null))) {
    return direct;
  } else {
    const pe = xaFncapRawtArgEff(rawt);
    if ((pairp(pe) && al_truthy(xaFncapEvarsAllInP(nth(2n, pe), decl)))) {
      return pe;
    } else {
      return null;
    }
  }
}

/** Tests whether every effect variable name in `evs` is declared in `target`. */
export function xaFncapEvarsAllInP(evs: unknown, target: unknown): unknown {
  if ((evs === null)) {
    return true;
  } else if ((stringp(head(evs)) && al_truthy(xaStrInListP(head(evs), target)))) {
    return xaFncapEvarsAllInP(tail(evs), target);
  } else {
    return null;
  }
}

/** Collect declared effect-parameter indices for a generic function signature. */
export function xaFncapEffParamsLoop(rawps: unknown, idx: unknown, decl: unknown, acc: unknown): unknown {
  if ((rawps === null)) {
    return reverse(acc);
  } else {
    const pe = xaFncapParamEff(head(rawps), decl);
    return xaFncapEffParamsLoop(tail(rawps), (idx + 1n), decl, ((pe === null) ? acc : cons(cons(idx, pe), acc)));
  }
}

/** Looks up the list of effect-annotated `(idx . eff)` parameters for `callee` from `stypes` (`nil` if none). */
export function xaFncapCalleeEffParams(callee: unknown, stypes: unknown): unknown {
  if ((stypes === null)) {
    return null;
  } else {
    const ghit = xaSbGetVal((" ?gfn:" + callee), stypes);
    if ((ghit === null)) {
      return null;
    } else {
      return xaFncapEffParamsLoop(head(ghit), 0n, xaSbGetVal((" ?fneffdecl:" + callee), stypes), null);
    }
  }
}

/** Returns the `("eff" mask evars)` spec for positional index `idx` from an `eps` alist, or `nil`. */
export function xaFncapEffParamAt(idx: unknown, eps: unknown): unknown {
  if ((eps === null)) {
    return null;
  } else if (al_equal(head(head(eps)), idx)) {
    return tail(head(eps));
  } else {
    return xaFncapEffParamAt(idx, tail(eps));
  }
}

/**
 * Checks whether `bnd` binds `nm` to an unshadowed effect-annotated parameter `("eff" mask evars)`, returning it or `nil`.
 * A `"cont"` container binding is deliberately NOT returned here: projecting a callback out of a container
 * is not a call of it and not an escape of it, so every caller of this lookup keeps its previous behavior.
 */
export function xaFncapBndPeff(nm: unknown, bnd: unknown): unknown {
  const pe = xaFncapBndPeffAny(nm, bnd);
  if (((!(pe === null)) && (xaNthSafe(3n, pe) === null))) {
    return pe;
  } else {
    return null;
  }
}

/**
 * Same lookup as `xa-fncap-bnd-peff`, but container (`"cont"`) bindings count too: used only to decide
 * whether a dynamic call target is effect-tracked.
 */
export function xaFncapBndPeffAny(nm: unknown, bnd: unknown): unknown {
  const bh = xaAvlGet(nm, bnd);
  if (((!(bh === null)) && pairp(tail(bh)) && al_equal(head(tail(bh)), "eff"))) {
    return tail(bh);
  } else {
    return null;
  }
}

/**
 * Builtins that read a callback back out of a container: the effect an effect-tracked container publishes
 * travels with the element, so calling that element is still an accounted dynamic call.
 */
export function xaFncapProjBiP(bn: unknown): unknown {
  return xaStrIn(
    bn,
    "car",
    "cdr",
    "at",
    "vec-ref",
    "pvec-get",
    "get",
    "get-or",
    "map-get",
    "map-get-or",
    "vec-get-or",
    "pvec-get-or",
    "list-head-or",
    "first",
    "second",
    "third",
    "last",
    "rest"
  );
}

/**
 * True when module function `fn` publishes an effect variable in its declared return type, EVERY such variable
 * also occurs in one of its parameter types, and every callable slot of that return type is an effect-annotated
 * function type (`xa-fncap-rawt-calls-eff-p`), so whatever a projection reads out of the result carries an effect
 * the call site binds from an argument (a generated `Router-routes` field accessor, say). A return effect variable
 * no parameter mentions is bound by nothing at a call site (`(def (get-h !e) ((r any)) -> (fn (map) map !e) ...)`),
 * and an `any` or effect-less slot (`(pair (fn (i64) i64 !e) any)`) charges no effect, so neither makes a dynamic
 * call through the result effect-tracked.
 */
export function xaFncapFnRetEvarsP(fn: unknown, stypes: unknown): unknown {
  const ghit = ((stypes === null) ? null : xaSbGetVal((" ?gfn:" + fn), stypes));
  if ((ghit === null)) {
    return null;
  } else {
    const revs = xaFncapRawtEvars([tail(ghit)], null);
    return (
      (!(revs === null))
        ? (
          al_truthy(xaFncapEvarsAllInP(revs, xaFncapRawtEvars(head(ghit), null)))
            ? xaFncapRawtCallsEffP([tail(ghit)])
            : null
        )
        : null
    );
  }
}

/**
 * True when every component of the raw types in worklist `stk` that can hold a callable is a function type with an
 * explicit effect annotation. Scalars qualify; `any`, a bare `fn`, an effect-less `(fn (A) R)`, a bare container
 * name, a type parameter and a nominal type do not, since a call through such a slot charges no known effect.
 */
export function xaFncapRawtCallsEffP(stk: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (numberp(x)) {
      return xaFncapRawtCallsEffP(rem);
    } else if (symbolp(x)) {
      if (al_truthy(xaFncapRawtScalarP(stringDowncase(al_str(x))))) {
        return xaFncapRawtCallsEffP(rem);
      } else {
        return null;
      }
    } else if (((pairp(x) === null) || (xaProperListP(x) === null) || (symbolp(head(x)) === null))) {
      return null;
    } else {
      const hs = stringDowncase(al_str(head(x)));
      if (al_equal(hs, "fn")) {
        if ((xaFncapRawtFnEff(x) === null)) {
          return null;
        } else {
          return xaFncapRawtCallsEffP(rem);
        }
      } else if (al_truthy(xaStrIn(hs, "list", "vec", "pvec", "pair", "tuple", "?", "or", "values", "map", "future"))) {
        return xaFncapRawtCallsEffP(xaRevPrepend(tail(x), rem));
      } else if (al_truthy(xaFncapRawtScalarP(hs))) {
        return xaFncapRawtCallsEffP(rem);
      } else {
        return null;
      }
    }
  }
}

/** Base type names whose values are never callable (numbers, strings, symbols, actor handles, strbuf, packed vectors). */
export function xaFncapRawtScalarP(s: unknown): unknown {
  return al_or(
    xaStrIn(
      s,
      "i64",
      "f64",
      "f32",
      "i32",
      "u8",
      "bool",
      "str",
      "sym",
      "nil",
      "slice",
      "strbuf",
      "ext-bytes",
      "mut-bytes",
      "pid"
    ),
    () => xaStrIn(s, "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec")
  );
}

/**
 * Collects the effect variables a worklist of raw types passes as NOMINAL effect arguments (the `!e` of
 * `(r (Router !e))` or `(r (Router (!e !io)))`). A function type's own effect slot is skipped: the typed-effect
 * argument checks already cover a callback passed there, while nothing outside the type checker sees a nominal arg.
 */
export function xaFncapRawtNomEvars(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      const ev = xaEffTokenName(x);
      return xaFncapRawtNomEvars(rem, (stringp(ev) ? xaFncapAddCap(ev, acc) : acc));
    } else if (((pairp(x) === null) || (xaProperListP(x) === null))) {
      return xaFncapRawtNomEvars(rem, acc);
    } else if ((symbolp(head(x)) && al_equal(stringDowncase(al_str(head(x))), "fn"))) {
      const ps = xaNthSafe(1n, x);
      const r1 = cons(xaNthSafe(2n, x), rem);
      return xaFncapRawtNomEvars((al_truthy(xaProperListP(ps)) ? xaRevPrepend(ps, r1) : r1), acc);
    } else if (al_truthy(xaEffListTargP(x))) {
      return xaFncapRawtNomEvars(xaRevPrepend(x, rem), acc);
    } else {
      return xaFncapRawtNomEvars(xaRevPrepend(tail(x), rem), acc);
    }
  }
}

/**
 * True when module function `fn` declares an effect variable that one of its parameters takes as a nominal
 * effect argument (`(r (Router !e))`). Only a DIRECT call lets the type checker instantiate that variable from
 * the argument and charge the caller for it, so a `funcall`/`apply`/`spawn` naming `fn` is an unaccounted
 * dynamic call (`(funcall dispatch io-router req)` would otherwise run the `!io` handler uncharged).
 */
export function xaFncapFnNomEvarsP(fn: unknown, stypes: unknown): unknown {
  const ghit = ((stypes === null) ? null : xaSbGetVal((" ?gfn:" + fn), stypes));
  return (
    al_bool((!(ghit === null))) &&
    (
      al_bool((!(xaSbGetVal((" ?fneffdecl:" + fn), stypes) === null))) &&
      al_bool((!(xaFncapRawtNomEvars(head(ghit), null) === null)))
    )
  );
}

/**
 * Tests whether a dynamic call target expression is EFFECT-TRACKED: an effect-annotated binding, a
 * projection out of one (seen through a `__xa_uniq` binder tag), an ADT `match` field read whose accessor would be
 * tracked (the checker types the binder as that accessor call), or a call to a function whose declared return type
 * publishes an effect variable.
 * The effect checker already charges the caller for such a call, so it is not the unaccounted `any`-typed
 * dynamic call that `!dyn` isolation exists to catch; `xa-fncap-pass2-loop` exempts it.
 */
export function xaFncapEffTrackedP(e: unknown, bnd: unknown, stypes: unknown, depth: unknown): unknown {
  if ((depth > 8n)) {
    return null;
  } else if (symbolp(e)) {
    const bh = xaAvlGet(al_str(e), bnd);
    return (
      al_bool((!(bh === null))) &&
      (
        al_eq(tail(bh), sym("tracked-val")) ||
        al_bool((!(xaFncapBndPeffAny(al_str(e), bnd) === null)))
      )
    );
  } else if (((pairp(e) === null) ||
    (xaProperListP(e) === null) ||
    (symbolp(head(e)) === null) ||
    (pairp(tail(e)) === null))) {
    return null;
  } else if ((!(xaSbHasP(al_str(head(e)), bnd) === null))) {
    return null;
  } else if (al_truthy(xaTrdynDynmCalleeP(e))) {
    return true;
  } else if ((al_equal(al_str(head(e)), "__xa_uniq") && pairp(tail(tail(e))))) {
    const spec = xaGtypMfldSpec(tail(e));
    return al_or(
      ((!(spec === null)) ? xaFncapFnRetEvarsP(al_str(head(spec)), stypes) : null),
      () => xaFncapEffTrackedP(nth(2n, e), bnd, stypes, (depth + 1n))
    );
  } else {
    const hn = stringDowncase(al_str(head(e)));
    if (al_truthy(xaFncapFnRetEvarsP(hn, stypes))) {
      return true;
    } else if (al_equal(xaBiName(hn), "nth")) {
      return xaFncapEffTrackedP(xaNthSafe(2n, e), bnd, stypes, (depth + 1n));
    } else if (al_truthy(xaFncapProjBiP(xaBiName(hn)))) {
      return xaFncapEffTrackedP(nth(1n, e), bnd, stypes, (depth + 1n));
    } else {
      return null;
    }
  }
}

/**
 * Marks `bnd` as being OUTSIDE the enclosing function's return position, so an effect-polymorphic value
 * escaping here is not covered by the declared return type's effect variables. Only a function whose return
 * type publishes an effect variable pays for the marker, so the common path allocates nothing.
 */
export function xaFncapNoret(bnd: unknown, effctx: unknown): unknown {
  if (((xaNthSafe(4n, effctx) === null) || (!(xaSbHasP(" ?noret", bnd) === null)))) {
    return bnd;
  } else {
    return xaAvlPut(" ?noret", true, bnd);
  }
}

/**
 * Pure constructors that build the returned value itself (including the in-place field update a generated
 * struct updater emits): return-position status propagates into their arguments and into nothing else, so a
 * callback reaching the return value through one of them is still published by the declared return type.
 * `values` is excluded on purpose: nothing here says WHICH component a callback lands in, and C2's
 * `(values (NoBox 0) (vec-set slot 0 f))` hides `f` in the component that publishes no effect.
 */
export function xaFncapRetCtorP(hn: unknown, bnd: unknown): unknown {
  return (
    (xaSbHasP(hn, bnd) === null)
      ? xaStrIn(
        xaBiName(hn),
        "list",
        "vec",
        "__xa_vec_lit",
        "cons",
        "tuple",
        "pair",
        "vec-set",
        "put",
        "map-put",
        "__xa_raw_i64_struct",
        "__xa_raw_f64_struct"
      )
      : null
  );
}

/**
 * Fast-guarded wrapper around `xa-fncap-eff-tracked-p` skipping the walk when neither `bnd` has effect-tracked
 * bindings nor the module declares any return-effect-polymorphic functions.
 */
export function xaFncapEffTrackedCtxP(rhs: unknown, bnd: unknown, effctx: unknown): unknown {
  const idx = xaNthSafe(6n, effctx);
  if (((!(idx === null)) && (al_at(idx, 3n) === null) && (xaSbHasP(" ?has_eff_bnd", bnd) === null))) {
    return xaTrdynDynmCalleeP(rhs);
  } else {
    return xaFncapEffTrackedP(rhs, bnd, nth(0n, effctx), 0n);
  }
}

/**
 * Binding value a `let`/`let*` name takes in the capability scanner: a trusted explicit `(fn ... eff)`
 * annotation when there is one, `'tracked-val` when the initializer is an effect-tracked projection (so
 * calling the name later stays an accounted dynamic call), else an opaque `t`.
 */
export function xaFncapLetBndVal(b: unknown, rhs: unknown, bnd: unknown, funs: unknown, effctx: unknown): unknown {
  const pe = xaFncapLetBndPeff(b, xaNthSafe(3n, effctx), bnd, funs);
  if ((!(pe === null))) {
    return pe;
  } else if (al_truthy(xaFncapEffTrackedCtxP(rhs, bnd, effctx))) {
    return sym("tracked-val");
  } else {
    return true;
  }
}

/** Verifies every effect variable in `evars` is declared in `effdecl-set` on `curfn`, raising a capability error if missing. */
export function xaFncapChkEvarsDecl(evars: unknown, effdeclSet: unknown, curfn: unknown, what: unknown): unknown {
  if ((evars === null)) {
    return true;
  } else if (((!(effdeclSet === null)) && al_truthy(xaSbHasP(head(evars), effdeclSet)))) {
    return xaFncapChkEvarsDecl(tail(evars), effdeclSet, curfn, what);
  } else {
    throw new Error(("Capability error in " + (curfn + (": " + (what + (" requires effect !" + (head(evars) + (" not declared on " + curfn))))))));
  }
}

/** Formats a capability bitmask as `()`, `!cap`, or `(!c1 !c2 ...)` for effect error diagnostics. */
export function xaFncapFmtMaskLoop(cs: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return (acc + ")");
  } else {
    const sep = (al_equal(al_len(acc), 1n) ? "" : " ");
    return xaFncapFmtMaskLoop(tail(cs), (acc + (sep + ("!" + head(cs)))));
  }
}

/** Formats a capability bitmask into readable surface syntax (`()`, `!io`, `(!io !fs)`). */
export function xaFncapFmtMask(mask: unknown): unknown {
  if (al_equal(mask, 0n)) {
    return "()";
  } else {
    const cs = xaMaskToCaps(mask);
    if ((tail(cs) === null)) {
      return ("!" + head(cs));
    } else {
      return xaFncapFmtMaskLoop(cs, "(");
    }
  }
}

/** Tests whether any effect variable in `evs` appears in `target-list`. */
export function xaFncapAnyInListP(evs: unknown, targetList: unknown): unknown {
  if (((evs === null) || (targetList === null))) {
    return null;
  } else if (al_truthy(xaStrInListP(head(evs), targetList))) {
    return true;
  } else {
    return xaFncapAnyInListP(tail(evs), targetList);
  }
}

/**
 * Classifies higher-order builtins (`spawn`=0, `xa-try`=1, `pmap`=2, `funcall`/`apply`=3, `pmap-vec`=4,
 * `pfold`=5, `__xa_future`=6, `__xa_par_run`=7), stripping `__xa_b_` builtin aliases.
 */
export function xaFncapHoKind(hn0: unknown): unknown {
  const hn = xaBiName(hn0);
  if ((al_len(hn) < 4n)) {
    return null;
  } else {
    switch (al_at(hn, 0n)) {
      case 95n:
      {
        if (al_equal(hn, "__xa_future")) {
          return 6n;
        } else if (al_equal(hn, "__xa_par_run")) {
          return 7n;
        } else {
          return null;
        }
      }
      case 97n:
      {
        if (al_equal(hn, "apply")) {
          return 3n;
        } else {
          return null;
        }
      }
      case 102n:
      {
        if (al_equal(hn, "funcall")) {
          return 3n;
        } else {
          return null;
        }
      }
      case 109n:
      {
        if (al_equal(hn, "map-fold")) {
          return 3n;
        } else {
          return null;
        }
      }
      case 112n:
      {
        if (al_equal(hn, "pmap")) {
          return 2n;
        } else if (al_equal(hn, "pmap-vec")) {
          return 4n;
        } else if (al_equal(hn, "pfold")) {
          return 5n;
        } else {
          return null;
        }
      }
      case 115n:
      {
        if (al_equal(hn, "spawn")) {
          return 0n;
        } else {
          return null;
        }
      }
      case 120n:
      {
        if (al_equal(hn, "xa-try")) {
          return 1n;
        } else {
          return null;
        }
      }
      default:
      {
        return null;
      }
    }
  }
}

/** Returns the capability required directly by a higher-order op (`"actors"` for `spawn`/`pmap`, `"try"` for `xa-try`). */
export function xaFncapHoReq(kind: unknown): unknown {
  if ((al_equal(kind, 0n) || al_equal(kind, 2n))) {
    return "actors";
  } else if (al_equal(kind, 1n)) {
    return "try";
  } else {
    return null;
  }
}

/** Recognizes an inline `(lambda ...)` argument so higher-order calls can analyze its body directly. */
export function xaFncapIsInlineLamP(x: unknown): unknown {
  return (pairp(x) && (symbolp(head(x)) && (al_equal(al_str(head(x)), "lambda") && pairp(tail(x)))));
}

/**
 * Identifies parallel worker forms (`pmap`, `pmap-vec`, `pfold`, `__xa_future`, `__xa_par_run`) whose
 * worker must be pure.
 */
export function xaFncapPureWorkerKindP(kind: unknown): unknown {
  return (
    al_equal(kind, 2n) ||
    (al_equal(kind, 4n) || (al_equal(kind, 5n) || (al_equal(kind, 6n) || al_equal(kind, 7n))))
  );
}

/**
 * Validates a worker argument passed to a parallel form, rejecting effectful builtins and `extern-c` foreign
 * functions (`stypes`) and recording user fns/lambdas for purity checks.
 */
export function xaFncapScanPureArg(targ: unknown, kind: unknown, bnd: unknown, funs: unknown, stypes: unknown, st: unknown, sr: unknown): unknown {
  if ((symbolp(targ) && (xaSbHasP(al_str(targ), bnd) === null))) {
    const tn = al_str(targ);
    if (al_truthy(xaSbHasP(tn, funs))) {
      return cons(xaFncapStPmapfn(st, tn), sr);
    } else {
      const extP = xaExternCP(tn, stypes);
      const rc = (al_truthy(extP) ? "ffi" : xaOpRequiredCap(tn));
      const thk = (al_truthy(extP) ? null : xaFncapHoKind(tn));
      if ((!(rc === null))) {
        throw new Error((
  al_equal(kind, 2n)
    ? "Capability error: pmap worker function must be pure"
    : "Capability error: worker function must be pure"
));
      } else if ((al_equal(thk, 4n) || al_equal(thk, 5n) || al_equal(thk, 6n) || al_equal(thk, 7n))) {
        throw new Error(("Capability error: " + (tn + " cannot be used as first-class value (worker purity requires direct call)")));
      } else if (al_equal(thk, 2n)) {
        throw new Error("Capability error: indirect pmap call cannot verify worker purity");
      } else if (((!(thk === null)) || (xaBuiltinInfo(tn) === null))) {
        return cons(xaFncapStPmaplam(st, bnd, [[sym("funcall"), null]]), sr);
      } else {
        return cons(st, sr);
      }
    }
  } else if ((symbolp(targ) && (!(xaFncapBndPeff(al_str(targ), bnd) === null)))) {
    const pe = xaFncapBndPeff(al_str(targ), bnd);
    if ((al_equal(nth(1n, pe), 0n) && (nth(2n, pe) === null))) {
      return cons(st, sr);
    } else {
      throw new Error((
  al_equal(kind, 2n)
    ? "Capability error: pmap worker function must be pure"
    : "Capability error: worker function must be pure"
));
    }
  } else if (al_truthy(xaFncapIsInlineLamP(targ))) {
    const lh = xaParseLambdaHdr(tail(targ));
    const _lhok = xaChkLamHdrTypes(lh);
    const nbnd = xaSymSetAddList(nth(1n, lh), bnd);
    const lbody = nth(4n, lh);
    const st1 = (al_truthy(xaUqPsHasUniqP(nth(0n, lh))) ? xaFncapStUniq(st) : st);
    const st2 = (
      (al_truthy(xaPureTypedBinderP(nth(0n, lh))) || al_truthy(nth(2n, lh)))
        ? xaFncapStUniqBit(st1, 2n)
        : st1
    );
    return cons(xaFncapStPmaplam(st2, nbnd, lbody), sr);
  } else {
    return cons(xaFncapStPmaplam(st, bnd, [[sym("funcall"), null]]), cons(cons(targ, bnd), sr));
  }
}

/** Scans every thunk inside `(__xa_par_vec ...)` for `par-let` worker purity. */
export function xaFncapScanParVec(elems: unknown, kind: unknown, bnd: unknown, funs: unknown, stypes: unknown, st: unknown, sr: unknown): unknown {
  if ((elems === null)) {
    return cons(st, sr);
  } else {
    const res = xaFncapScanPureArg(head(elems), kind, bnd, funs, stypes, st, sr);
    return xaFncapScanParVec(tail(elems), kind, bnd, funs, stypes, head(res), tail(res));
  }
}

/**
 * Analyzes higher-order calls (`spawn`, `xa-try`, `funcall`/`apply`, `pmap*`, `pfold`, `par-let`, `future`)
 * for caps, indirection, and worker purity.
 */
export function xaFncapScanHo(kind: unknown, args: unknown, bnd: unknown, rem: unknown, funs: unknown, st: unknown, effctx: unknown): unknown {
  const st0 = xaFncapStCap(st, xaFncapHoReq(kind));
  const nbd = xaFncapNoret(bnd, effctx);
  if ((pairp(args) === null)) {
    if (al_equal(kind, 7n)) {
      return xaFncapScanLoop(rem, funs, xaFncapStPmaplam(st0, bnd, [[sym("funcall"), null]]), effctx);
    } else {
      return xaFncapScanLoop(rem, funs, st0, effctx);
    }
  } else if (al_equal(kind, 7n)) {
    const a0 = head(args);
    if (((tail(args) === null) &&
      pairp(a0) &&
      symbolp(head(a0)) &&
      al_equal(al_str(head(a0)), "__xa_par_vec"))) {
      const pr = xaFncapScanParVec(tail(a0), kind, bnd, funs, nth(0n, effctx), st0, rem);
      return xaFncapScanLoop(tail(pr), funs, head(pr), effctx);
    } else {
      return xaFncapScanLoop(xaPushExprsWith(nbd, rem, args), funs, xaFncapStPmaplam(st0, bnd, [[sym("funcall"), null]]), effctx);
    }
  } else if (al_equal(kind, 5n)) {
    const rest1 = tail(args);
    if (pairp(rest1)) {
      const sr0 = xaPushExprsWith(nbd, rem, tail(rest1));
      const p0 = xaFncapScanPureArg(head(args), kind, bnd, funs, nth(0n, effctx), st0, sr0);
      const p1 = xaFncapScanPureArg(head(rest1), kind, bnd, funs, nth(0n, effctx), head(p0), tail(p0));
      return xaFncapScanLoop(tail(p1), funs, head(p1), effctx);
    } else {
      const p0 = xaFncapScanPureArg(head(args), kind, bnd, funs, nth(0n, effctx), st0, rem);
      return xaFncapScanLoop(tail(p0), funs, head(p0), effctx);
    }
  } else if (al_truthy(xaFncapPureWorkerKindP(kind))) {
    const sr0 = xaPushExprsWith(nbd, rem, tail(args));
    const p0 = xaFncapScanPureArg(head(args), kind, bnd, funs, nth(0n, effctx), st0, sr0);
    return xaFncapScanLoop(tail(p0), funs, head(p0), effctx);
  } else {
    const targ = head(args);
    const sr = xaPushExprsWith(nbd, rem, tail(args));
    if ((symbolp(targ) && (!(xaFncapBndPeff(al_str(targ), bnd) === null)))) {
      const pe = xaFncapBndPeff(al_str(targ), bnd);
      const _evok = xaFncapChkEvarsDecl(nth(2n, pe), nth(2n, effctx), nth(1n, effctx), ("calling " + al_str(targ)));
      return xaFncapScanLoop(sr, funs, xaFncapStEvars(xaFncapStMask(st0, nth(1n, pe)), nth(2n, pe)), effctx);
    } else if ((symbolp(targ) && (xaSbHasP(al_str(targ), bnd) === null))) {
      const tn = al_str(targ);
      if (al_truthy(xaSbHasP(tn, funs))) {
        return xaFncapScanLoop(sr, funs, xaFncapStCallee((al_truthy(xaFncapFnNomEvarsP(tn, nth(0n, effctx))) ? xaFncapStInd(st0) : st0), tn), effctx);
      } else {
        const extP = xaExternCP(tn, nth(0n, effctx));
        const rc = (al_truthy(extP) ? "ffi" : xaOpRequiredCap(tn));
        const thk = (al_truthy(extP) ? null : xaFncapHoKind(tn));
        if ((!(rc === null))) {
          if (al_equal(thk, 2n)) {
            throw new Error("Capability error: indirect pmap call cannot verify worker purity");
          } else {
            const st1 = xaFncapStCap(st0, rc);
            const st2 = ((al_truthy(extP) || (!(thk === null))) ? xaFncapStInd(st1) : st1);
            return xaFncapScanLoop(sr, funs, st2, effctx);
          }
        } else if ((al_equal(thk, 4n) || al_equal(thk, 5n) || al_equal(thk, 6n) || al_equal(thk, 7n))) {
          throw new Error(("Capability error: " + (tn + " cannot be used as first-class value (worker purity requires direct call)")));
        } else if (((!(thk === null)) || (xaBuiltinInfo(tn) === null))) {
          return xaFncapScanLoop(sr, funs, xaFncapStInd(st0), effctx);
        } else {
          return xaFncapScanLoop(sr, funs, st0, effctx);
        }
      }
    } else if (al_truthy(xaFncapIsInlineLamP(targ))) {
      const lh = xaParseLambdaHdr(tail(targ));
      const _lhok = xaChkLamHdrTypes(lh);
      const nbnd = xaSymSetAddList(nth(1n, lh), bnd);
      const lbody = nth(4n, lh);
      const st1 = (al_truthy(xaUqPsHasUniqP(nth(0n, lh))) ? xaFncapStUniq(st0) : st0);
      const st2 = xaFncapStUniqBit(st1, ((al_truthy(xaPureTypedBinderP(nth(0n, lh))) || al_truthy(nth(2n, lh))) ? 10n : 8n));
      return xaFncapScanLoop(xaPushExprsWith(nbnd, sr, lbody), funs, st2, effctx);
    } else {
      return xaFncapScanLoop(cons(cons(targ, nbd), sr), funs, (
        (al_equal(kind, 3n) &&
          (xaNthSafe(3n, effctx) === null) &&
          al_truthy(xaFncapEffTrackedCtxP(targ, bnd, effctx)))
          ? xaFncapStIndTracked(st0)
          : xaFncapStInd(st0)
      ), effctx);
    }
  }
}

/**
 * Checks direct call arguments against a callee's effect-annotated parameters, expanding an inline
 * container constructor in an effect-checked position first so its elements are checked one by one.
 */
export function xaFncapScanEffArgs(callee: unknown, args: unknown, idx: unknown, eps: unknown, bnd: unknown, funs: unknown, stypes: unknown, notc: unknown, st: unknown, sr: unknown): unknown {
  const ex = xaFncapExpandEffArgs(args, idx, eps, bnd, null, null, idx);
  return xaFncapScanEffArgsLoop(callee, head(ex), idx, tail(ex), bnd, funs, stypes, notc, st, sr);
}

/**
 * Expands an inline container constructor sitting in an effect-checked argument position into its own
 * elements (each inheriting the container's element effect), returning `(args . eps)` for one flat
 * tail-recursive scan. The non-element parts of the constructor (a `put` receiver and key) follow the
 * elements with no effect entry, so they are still scanned as ordinary arguments. Everything else is
 * passed through unchanged.
 */
export function xaFncapExpandEffArgs(args: unknown, idx: unknown, eps: unknown, bnd: unknown, aacc: unknown, eacc: unknown, nidx: unknown): unknown {
  if ((args === null)) {
    return cons(reverse(aacc), eacc);
  } else {
    const a = head(args);
    const pe = xaFncapEffParamAt(idx, eps);
    const sp = ((pe === null) ? null : xaFncapContSplit(a, bnd));
    if ((!(sp === null))) {
      const es = head(sp);
      const os = tail(sp);
      const ne = xaListLen(es);
      return xaFncapExpandEffArgs(tail(args), (idx + 1n), eps, bnd, xaRevPrepend(os, xaRevPrepend(es, aacc)), xaFncapAllEffEps(es, nidx, pe, eacc), (nidx + (ne + xaListLen(os))));
    } else {
      return xaFncapExpandEffArgs(tail(args), (idx + 1n), eps, bnd, cons(a, aacc), ((pe === null) ? eacc : cons(cons(nidx, pe), eacc)), (nidx + 1n));
    }
  }
}

/** Worker of `xa-fncap-scan-eff-args` partitioning already-expanded call arguments into `targs` vs normal */
export function xaFncapScanEffArgsLoop(callee: unknown, args: unknown, idx: unknown, eps: unknown, bnd: unknown, funs: unknown, stypes: unknown, notc: unknown, st: unknown, sr: unknown): unknown {
  if ((args === null)) {
    return cons(st, sr);
  } else {
    const a = head(args);
    const pe = xaFncapEffParamAt(idx, eps);
    if ((pe === null)) {
      return xaFncapScanEffArgsLoop(callee, tail(args), (idx + 1n), eps, bnd, funs, stypes, notc, st, cons(cons(a, bnd), sr));
    } else {
      const emask = nth(1n, pe);
      const eevars = nth(2n, pe);
      const ecnt = xaNthSafe(3n, pe);
      if (((a === null) || numberp(a) || stringp(a))) {
        return xaFncapScanEffArgsLoop(callee, tail(args), (idx + 1n), eps, bnd, funs, stypes, notc, st, sr);
      } else if (al_truthy(xaFncapIsInlineLamP(a))) {
        const lh = xaParseLambdaHdr(tail(a));
        const _lhok = xaChkLamHdrTypes(lh);
        const nbnd = xaSymSetAddList(nth(1n, lh), bnd);
        const st1 = (al_truthy(xaUqPsHasUniqP(nth(0n, lh))) ? xaFncapStUniq(st) : st);
        const st2 = (
          (al_truthy(xaPureTypedBinderP(nth(0n, lh))) || al_truthy(nth(2n, lh)))
            ? xaFncapStUniqBit(st1, 2n)
            : st1
        );
        const st3 = xaFncapStTarg(st2, [callee, emask, eevars, sym("lam"), [nbnd, nth(4n, lh)], ecnt]);
        return xaFncapScanEffArgsLoop(callee, tail(args), (idx + 1n), eps, bnd, funs, stypes, notc, st3, sr);
      } else if ((symbolp(a) && (!(xaFncapBndPeff(al_str(a), bnd) === null)))) {
        const st1 = xaFncapStTarg(st, [callee, emask, eevars, sym("peff"), xaFncapBndPeff(al_str(a), bnd), ecnt]);
        return xaFncapScanEffArgsLoop(callee, tail(args), (idx + 1n), eps, bnd, funs, stypes, notc, st1, sr);
      } else if ((symbolp(a) && (xaSbHasP(al_str(a), bnd) === null))) {
        const sn = al_str(a);
        if (al_truthy(xaSbHasP(sn, funs))) {
          return xaFncapScanEffArgsLoop(callee, tail(args), (idx + 1n), eps, bnd, funs, stypes, notc, ((!(xaFncapCalleeEffParams(sn, stypes) === null)) ? xaFncapStTarg(xaFncapStCallee(xaFncapStInd(st), sn), [callee, emask, eevars, sym("dyn"), null, ecnt]) : (((!(stypes === null)) && (!(xaSbGetVal((" ?fneffdecl:" + sn), stypes) === null))) ? xaFncapStTarg(xaFncapStInd(st), [callee, emask, eevars, sym("dyn"), null, ecnt]) : xaFncapStTarg(st, [callee, emask, eevars, sym("fn"), sn, ecnt]))), sr);
        } else if ((!(xaBuiltinInfo(xaBiName(sn)) === null))) {
          const extP = xaExternCP(sn, stypes);
          const rc = (al_truthy(extP) ? "ffi" : xaOpRequiredCap(sn));
          const thk = (al_truthy(extP) ? null : xaFncapHoKind(sn));
          const bm = ((rc === null) ? 0n : xaCapOneMask(rc));
          if ((al_equal(thk, 2n) ||
            al_equal(thk, 4n) ||
            al_equal(thk, 5n) ||
            al_equal(thk, 6n) ||
            al_equal(thk, 7n))) {
            throw new Error(("Capability error: " + (sn + " cannot be used as first-class value (worker purity requires direct call)")));
          } else if ((!(thk === null))) {
            return xaFncapScanEffArgsLoop(callee, tail(args), (idx + 1n), eps, bnd, funs, stypes, notc, xaFncapStTarg(xaFncapStMask(xaFncapStInd(st), bm), [callee, emask, eevars, sym("dyn"), null, ecnt]), sr);
          } else {
            return xaFncapScanEffArgsLoop(callee, tail(args), (idx + 1n), eps, bnd, funs, stypes, notc, xaFncapStTarg(st, [callee, emask, eevars, sym("bi"), cons(sn, bm), ecnt]), sr);
          }
        } else {
          return xaFncapScanEffArgsLoop(callee, tail(args), (idx + 1n), eps, bnd, funs, stypes, notc, xaFncapStTarg(xaFncapStInd(st), [callee, emask, eevars, sym("dyn"), null, ecnt]), cons(cons(a, bnd), sr));
        }
      } else {
        return xaFncapScanEffArgsLoop(callee, tail(args), (idx + 1n), eps, bnd, funs, stypes, notc, xaFncapStTarg((
          ((notc === null) && al_truthy(xaFncapEffTrackedP(a, bnd, stypes, 0n)))
            ? xaFncapStIndTracked(st)
            : xaFncapStInd(st)
        ), [callee, emask, eevars, sym("dyn"), null, ecnt]), cons(cons(a, bnd), sr));
      }
    }
  }
}

/**
 * Classifies an inline container constructor argument whose elements land in a parameter whose element
 * type carries the callee's effect: `1` for a `list`/`vec` literal (every argument is an element), `2` for
 * a `put`/`map-put` insertion (only the value is), `0` for anything else.
 */
export function xaFncapContKind(a: unknown, bnd: unknown): unknown {
  if (((pairp(a) === null) ||
    (symbolp(head(a)) === null) ||
    (xaProperListP(a) === null) ||
    (pairp(tail(a)) === null) ||
    (!(xaSbHasP(al_str(head(a)), bnd) === null)))) {
    return 0n;
  } else {
    const bn = xaBiName(al_str(head(a)));
    if (al_truthy(xaStrIn(bn, "list", "vec", "__xa_vec_lit"))) {
      return 1n;
    } else if ((al_truthy(xaStrIn(bn, "put", "map-put")) && al_equal(xaListLen(tail(a)), 3n))) {
      return 2n;
    } else {
      return 0n;
    }
  }
}

/**
 * Recognizes an inline container constructor argument (`(list ...)`, `(vec ...)`, `#(...)`,
 * `(put m k v)`) whose elements land in a parameter whose element type carries the callee's effect, so
 * each element is checked against that effect instead of counting as an unconstrained escape.
 */
export function xaFncapContainerCtorP(a: unknown, bnd: unknown): unknown {
  return al_bool((xaFncapContKind(a, bnd) > 0n));
}

/** Tags each argument of a `list`/`vec` literal as an element candidate for `xa-fncap-cont-split-loop`. */
export function xaFncapContItems(xs: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return reverse(acc);
  } else {
    return xaFncapContItems(tail(xs), cons(cons(head(xs), true), acc));
  }
}

/**
 * Worklist flattening nested container constructors into `(elems . others)`: an item marked an element
 * candidate becomes an element unless it is itself a container, in which case its own parts are queued.
 * `n` bounds the work so a pathological literal cannot blow up the scan; exceeding it gives up (`nil`),
 * which leaves the argument opaque exactly as before this expansion existed.
 */
export function xaFncapContSplitLoop(stk: unknown, bnd: unknown, elems: unknown, others: unknown, n: unknown): unknown {
  if ((stk === null)) {
    return cons(reverse(elems), reverse(others));
  } else if ((n > 512n)) {
    return null;
  } else {
    const it = head(stk);
    const x = head(it);
    const rem = tail(stk);
    const k = xaFncapContKind(x, bnd);
    if (al_equal(k, 1n)) {
      return xaFncapContSplitLoop(xaAppendFast(xaFncapContItems(tail(x), null), rem), bnd, elems, others, (n + 1n));
    } else if (al_equal(k, 2n)) {
      const as = tail(x);
      return xaFncapContSplitLoop(cons(cons(nth(0n, as), null), cons(cons(nth(1n, as), null), cons(cons(nth(2n, as), true), rem))), bnd, elems, others, (n + 1n));
    } else if ((tail(it) === null)) {
      return xaFncapContSplitLoop(rem, bnd, elems, cons(x, others), (n + 1n));
    } else {
      return xaFncapContSplitLoop(rem, bnd, cons(x, elems), others, (n + 1n));
    }
  }
}

/**
 * Splits a container-constructor argument into the element expressions that inherit the parameter's
 * element effect and the remaining sub-expressions that stay ordinary arguments, flattening nested
 * containers so `(list (list io-fn))` and `(put (make-map) "k" io-fn)` are checked element by element.
 * Returns `(elems . others)`, or `nil` when the argument is not a container constructor.
 */
export function xaFncapContSplit(a: unknown, bnd: unknown): unknown {
  if ((xaFncapContainerCtorP(a, bnd) === null)) {
    return null;
  } else {
    return xaFncapContSplitLoop([cons(a, true)], bnd, null, null, 0n);
  }
}

/**
 * Prepends onto `acc` a positional effect entry for EVERY element of a container constructor, each
 * carrying the element effect `pe` of the parameter the container flows into, tagged `"cont"` so the
 * module-wide laundering check can tell a closure built into a container from one passed directly.
 */
export function xaFncapAllEffEps(xs: unknown, idx: unknown, pe: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaFncapAllEffEps(tail(xs), (idx + 1n), pe, cons(cons(idx, ["eff", nth(1n, pe), nth(2n, pe), "cont"]), acc));
  }
}

/**
 * Returns `(name . eps)` when the target of a `funcall`/`apply`/`spawn` is an unshadowed user function with
 * effect-typed callback parameters (whose arguments must be checked like a direct call's), else `nil`.
 */
export function xaFncapCbTarget(args: unknown, bnd: unknown, funs: unknown, stypes: unknown): unknown {
  if ((pairp(args) &&
    symbolp(head(args)) &&
    (!(head(args) === null)) &&
    (xaSbHasP(al_str(head(args)), bnd) === null))) {
    const tn = al_str(head(args));
    if (al_truthy(xaSbHasP(tn, funs))) {
      const eps = xaFncapCalleeEffParams(tn, stypes);
      if ((eps === null)) {
        return null;
      } else {
        return cons(tn, eps);
      }
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Records an unchecked dynamic (`'dyn`, plus `ind`) argument for every effect-typed parameter at index >= `from`
 * (the ones an `apply`/`spawn` feeds from a runtime list).
 */
export function xaFncapDynEffParams(callee: unknown, eps: unknown, from: unknown, st: unknown): unknown {
  if ((eps === null)) {
    return st;
  } else if ((head(head(eps)) >= from)) {
    const pe = tail(head(eps));
    return xaFncapDynEffParams(callee, tail(eps), from, xaFncapStTarg(xaFncapStInd(st), [callee, nth(1n, pe), nth(2n, pe), sym("dyn"), null]));
  } else {
    return xaFncapDynEffParams(callee, tail(eps), from, st);
  }
}

/**
 * Scans `(funcall F a ...)`, `(apply F a ... xs)` or `(spawn F xs)` for a user function F with effect-typed
 * callback parameters: positional arguments get the direct-call typed-effect checks, list-fed ones count as `'dyn`.
 */
export function xaFncapScanHoCb(bn: unknown, cbt: unknown, args: unknown, bnd: unknown, rem: unknown, funs: unknown, st: unknown, effctx: unknown): unknown {
  const tn = head(cbt);
  const eps = tail(cbt);
  const rest = tail(args);
  const nrest = xaListLen(rest);
  const abnd = xaFncapNoret(bnd, effctx);
  const npos = (al_equal(bn, "funcall") ? nrest : ((al_equal(bn, "apply") && (nrest > 0n)) ? (nrest - 1n) : 0n));
  const td = xaTakeDrop(rest, npos, null);
  const pr = xaFncapScanEffArgs(tn, head(td), 0n, eps, abnd, funs, nth(0n, effctx), xaNthSafe(3n, effctx), xaFncapStCallee(st, tn), xaPushExprsWith(abnd, rem, tail(td)));
  const st1 = (al_equal(bn, "funcall") ? head(pr) : xaFncapDynEffParams(tn, eps, npos, head(pr)));
  const st2 = (al_truthy(xaFncapFnNomEvarsP(tn, nth(0n, effctx))) ? xaFncapStInd(st1) : st1);
  return xaFncapScanLoop(tail(pr), funs, st2, effctx);
}

/**
 * Pushes only compound expressions and symbols from `xs` paired with `bnd` onto the capability scan stack,
 * skipping inert literals (numbers, strings, `nil`, `t`, floats).
 */
export function xaFncapPushExprs(bnd: unknown, acc: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    const x = head(xs);
    return xaFncapPushExprs(bnd, ((pairp(x) || symbolp(x)) ? cons(cons(x, bnd), acc) : acc), tail(xs));
  }
}

/** Sets `hasu` bit 16 on capability scan state `st` when `nm` names a function with `!unique` parameters in `fidx`. */
export function xaFncapMarkUqName(st: unknown, nm: unknown, effctx: unknown): unknown {
  const idx = xaNthSafe(6n, effctx);
  if (((idx === null) || (al_len(idx) < 5n))) {
    return st;
  } else {
    const up = al_at(idx, 4n);
    if ((up === null)) {
      return st;
    } else if (head(up).has(nm)) {
      return xaFncapStUniqBit(st, 16n);
    } else if ((al_truthy(xaStrHasUpperP(nm, 0n, al_len(nm))) && tail(up).has(stringDowncase(nm)))) {
      return xaFncapStUniqBit(st, 16n);
    } else {
      return st;
    }
  }
}

/** True when any name in list `nms` matches an entry in string-keyed uniqueness table `up` `(exact-map . low-map)`. */
export function xaFncapNamesInUpP(nms: unknown, up: unknown): unknown {
  if ((nms === null)) {
    return null;
  } else {
    const nm = head(nms);
    if ((head(up).has(nm) ||
      (al_truthy(xaStrHasUpperP(nm, 0n, al_len(nm))) && tail(up).has(stringDowncase(nm))))) {
      return true;
    } else {
      return xaFncapNamesInUpP(tail(nms), up);
    }
  }
}

/** True when any typed-effect argument in `targs` (recursing into `'lamrec`) references a `!unique`-param function in `up`. */
export function xaFncapTargsInUpP(stk: unknown, up: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const ta = head(stk);
    const rem = tail(stk);
    const kind = nth(3n, ta);
    const aval = nth(4n, ta);
    if (al_eq(kind, sym("fn"))) {
      if ((head(up).has(aval) ||
        (al_truthy(xaStrHasUpperP(aval, 0n, al_len(aval))) && tail(up).has(stringDowncase(aval))))) {
        return true;
      } else {
        return xaFncapTargsInUpP(rem, up);
      }
    } else if (al_eq(kind, sym("lamrec"))) {
      return xaFncapTargsInUpP(xaAppendFast(nth(9n, aval), rem), up);
    } else {
      return xaFncapTargsInUpP(rem, up);
    }
  }
}

/** Builds a string-keyed `(exact-map . low-map)` of `!unique`-parameter function names from `utbl` for fused scanning. */
export function xaFncapBuildUpstrLoop(ks: unknown, utbl: unknown, em: unknown, lm: unknown): unknown {
  if ((ks === null)) {
    if ((al_len(em) === 0n)) {
      return null;
    } else {
      return cons(em, lm);
    }
  } else {
    const fn = head(ks);
    const uhit = xaSbGetVal(fn, utbl);
    if ((pairp(uhit) && (!(head(uhit) === null)))) {
      return xaFncapBuildUpstrLoop(tail(ks), utbl, mapPut(em, fn, true), mapPut(lm, stringDowncase(fn), true));
    } else {
      return xaFncapBuildUpstrLoop(tail(ks), utbl, em, lm);
    }
  }
}

/** Builds the string-keyed `!unique`-parameter set from `utbl`'s `" ?uq_pfns"` list (falling back to all `utbl` keys). */
export function xaFncapBuildUpstr(utbl: unknown): unknown {
  if ((utbl === null)) {
    return null;
  } else {
    const pfns = xaSbGetVal(" ?uq_pfns", utbl);
    if ((!(pfns === null))) {
      return xaFncapBuildUpstrLoop(pfns, utbl, new Map(), new Map());
    } else {
      return xaFncapBuildUpstrLoop(mapKeys(utbl), utbl, new Map(), new Map());
    }
  }
}

/**
 * True when capability summary `rec1` needs uniqueness checking (uses `with-arena`/`__xa_uniq`/unique lambda or
 * references any `!unique`-parameter function via calls, escapes, parallel workers, or typed-effect args).
 */
export function xaFncapRecNeedsUqP(rec1: unknown, fidx: unknown): unknown {
  const h = nth(9n, rec1);
  if ((!((h & 17n) === 0n))) {
    return true;
  } else if (((fidx === null) || (al_len(fidx) < 5n) || (al_at(fidx, 4n) === null))) {
    return null;
  } else {
    const up = al_at(fidx, 4n);
    return al_or(
      xaFncapNamesInUpP(nth(2n, rec1), up),
      () => al_or(
        xaFncapNamesInUpP(nth(6n, rec1), up),
        () => ((!(nth(10n, rec1) === null)) ? xaFncapTargsInUpP(nth(10n, rec1), up) : null)
      )
    );
  }
}

/**
 * Scans a non-special call form `(hn args...)`, validating `xa-try` thunk arity, higher-order calls,
 * `extern-c` calls, local effect variables, and callee typed-effect arguments.
 */
export function xaFncapScanCall(hn: unknown, args: unknown, bnd: unknown, rem: unknown, funs: unknown, st: unknown, effctx: unknown): unknown {
  const abnd = (
    ((xaNthSafe(4n, effctx) === null) || al_truthy(xaFncapRetCtorP(hn, bnd)))
      ? bnd
      : xaFncapNoret(bnd, effctx)
  );
  const s1 = xaFncapPushExprs(abnd, rem, args);
  const st0 = xaFncapMarkUqName(st, hn, effctx);
  const st_2 = (
    (al_equal(hn, "vec-make") || al_equal(hn, "__xa_b_vec-make"))
      ? xaFncapStUniqBit(st0, 16n)
      : st0
  );
  if (((al_equal(hn, "__xa_b_xa-try") ||
      (al_equal(hn, "xa-try") &&
        (xaSbHasP(hn, bnd) === null) &&
        (xaSbGetVal(hn, funs) === null) &&
        (xaExternCP(hn, nth(0n, effctx)) === null))) &&
    pairp(args) &&
    (tail(args) === null) &&
    al_truthy(xaFncapIsInlineLamP(head(args))) &&
    pairp(head(tail(head(args)))))) {
    throw new Error(("Type error: xa-try expects a 0-argument thunk, got " + (al_str(xaListLen(head(tail(head(args))))) + "-arg lambda")));
  } else if ((al_equal(hn, "__xa_par_run") || al_equal(hn, "__xa_future"))) {
    return xaFncapScanHo(xaFncapHoKind(hn), args, bnd, rem, funs, st_2, effctx);
  } else if ((al_equal(hn, "__xa_par_vec") || al_equal(hn, "__xa_par_ref"))) {
    return xaFncapScanLoop(s1, funs, st_2, effctx);
  } else {
    const bh = xaAvlGet(hn, bnd);
    if ((!(bh === null))) {
      const bv = tail(bh);
      if ((pairp(bv) && al_equal(head(bv), "eff") && (xaNthSafe(3n, bv) === null))) {
        const _evok = xaFncapChkEvarsDecl(nth(2n, bv), nth(2n, effctx), nth(1n, effctx), ("calling " + hn));
        const st1 = xaFncapStEvars(xaFncapStMask(st_2, nth(1n, bv)), nth(2n, bv));
        return xaFncapScanLoop(s1, funs, st1, effctx);
      } else if (al_eq(bv, sym("local-lam"))) {
        return xaFncapScanLoop(s1, funs, st_2, effctx);
      } else {
        return xaFncapScanLoop(s1, funs, xaFncapStInd(st_2), effctx);
      }
    } else if (al_truthy(xaExternCP(hn, nth(0n, effctx)))) {
      return xaFncapScanLoop(s1, funs, xaFncapStCap(st_2, "ffi"), effctx);
    } else {
      const frec = xaSbGetVal(hn, funs);
      if ((!(frec === null))) {
        if ((xaListLen(args) === nth(1n, frec))) {
          const st1 = xaFncapStCallee(st_2, hn);
          const idx = xaNthSafe(6n, effctx);
          const eps = (
            (!(idx === null))
              ? (() => {
                const epm = al_at(idx, 2n);
                if ((epm === null)) {
                  return null;
                } else {
                  return (epm.get(hn) ?? null);
                }
              })()
              : xaFncapCalleeEffParams(hn, nth(0n, effctx))
          );
          if ((eps === null)) {
            return xaFncapScanLoop(s1, funs, st1, effctx);
          } else {
            const pr = xaFncapScanEffArgs(hn, args, 0n, eps, abnd, funs, nth(0n, effctx), xaNthSafe(3n, effctx), st1, rem);
            return xaFncapScanLoop(tail(pr), funs, head(pr), effctx);
          }
        } else {
          return xaFncapScanLoop(s1, funs, xaFncapStInd(st_2), effctx);
        }
      } else {
        const hk = xaFncapHoKind(hn);
        const cbt = (
          (al_equal(hk, 0n) || al_equal(hk, 3n))
            ? xaFncapCbTarget(args, bnd, funs, nth(0n, effctx))
            : null
        );
        if ((!(cbt === null))) {
          return xaFncapScanHoCb(xaBiName(hn), cbt, args, bnd, rem, funs, xaFncapStCap(st_2, xaFncapHoReq(hk)), effctx);
        } else if ((!(hk === null))) {
          return xaFncapScanHo(hk, args, bnd, rem, funs, st_2, effctx);
        } else {
          const bn = xaBiName(hn);
          const s2 = (
            ((al_equal(bn, "null") || al_equal(bn, "not") || al_equal(bn, "functionp")) &&
              pairp(args) &&
              (tail(args) === null) &&
              symbolp(head(args)) &&
              al_truthy(xaSbHasP(" ?has_eff_bnd", bnd)) &&
              (!(xaFncapBndPeff(al_str(head(args)), bnd) === null)))
              ? rem
              : s1
          );
          return xaFncapScanLoop(s2, funs, xaFncapStCap(st_2, xaOpCallRequiredCap(hn, args)), effctx);
        }
      }
    }
  }
}

/** Tests whether symbol name `nm` appears in a list of binding symbols `syms`. */
export function xaFncapSymInListP(nm: unknown, syms: unknown): unknown {
  if ((syms === null)) {
    return null;
  } else if ((symbolp(head(syms)) && al_equal(al_str(head(syms)), nm))) {
    return true;
  } else {
    return xaFncapSymInListP(nm, tail(syms));
  }
}

/** Counts bindings in `bnds` whose bound variable name equals `nm` to detect duplicate parallel `let` binders. */
export function xaFncapDupBndP(nm: unknown, bnds: unknown, cnt: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return al_bool((cnt > 1n));
  } else if ((pairp(head(bnds)) &&
    symbolp(xaMacBndVar(head(bnds))) &&
    al_equal(al_str(xaMacBndVar(head(bnds))), nm))) {
    return xaFncapDupBndP(nm, tail(bnds), (cnt + 1n));
  } else {
    return xaFncapDupBndP(nm, tail(bnds), cnt);
  }
}

/** Tests whether any parameter spec in a lambda's `rawps` carries an explicit `(fn ... eff)` effect annotation. */
export function xaFncapLamHasEffParamP(rawps: unknown): unknown {
  if ((pairp(rawps) === null)) {
    return null;
  } else if ((pairp(head(rawps)) &&
    pairp(tail(head(rawps))) &&
    (!(xaFncapRawtFnEff(nth(1n, head(rawps))) === null)))) {
    return true;
  } else {
    return xaFncapLamHasEffParamP(tail(rawps));
  }
}

/** Pushes every RHS of a `let` binding list onto the direct-call escape-check stack, returning `'bad` on malformed entries. */
export function xaFncapDirectPushLetRhss(bnds: unknown, inLam: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return stk;
  } else if ((pairp(bnds) === null)) {
    return sym("bad");
  } else {
    const b = head(bnds);
    if (((pairp(b) === null) || (pairp(tail(b)) === null))) {
      return sym("bad");
    } else {
      return xaFncapDirectPushLetRhss(tail(bnds), inLam, cons(cons(nth(1n, b), inLam), stk));
    }
  }
}

/** Checks whether any binding in a `let` binding list shadows `nm`, returning `'bad` on malformed binding lists. */
export function xaFncapDirectLetShadowsP(bnds: unknown, nm: unknown): unknown {
  if ((bnds === null)) {
    return null;
  } else if ((pairp(bnds) === null)) {
    return sym("bad");
  } else if (((pairp(head(bnds)) === null) || (symbolp(xaMacBndVar(head(bnds))) === null))) {
    return sym("bad");
  } else if (al_equal(al_str(xaMacBndVar(head(bnds))), nm)) {
    return true;
  } else {
    return xaFncapDirectLetShadowsP(tail(bnds), nm);
  }
}

/** Sequentially pushes `let*` RHSs (and `body` if `nm` is never shadowed) onto the direct-call escape-check stack. */
export function xaFncapDirectPushLetstar(bnds: unknown, body: unknown, nm: unknown, inLam: unknown, stk: unknown): unknown {
  if ((bnds === null)) {
    return xaPushExprsWith(inLam, stk, body);
  } else if ((pairp(bnds) === null)) {
    return sym("bad");
  } else {
    const b = head(bnds);
    if (((pairp(b) === null) || (pairp(tail(b)) === null) || (symbolp(xaMacBndVar(b)) === null))) {
      return sym("bad");
    } else {
      const s1 = cons(cons(nth(1n, b), inLam), stk);
      if (al_equal(al_str(xaMacBndVar(b)), nm)) {
        return s1;
      } else {
        return xaFncapDirectPushLetstar(tail(bnds), body, nm, inLam, s1);
      }
    }
  }
}

/** Pushes all `cond` clause expressions onto the direct-call escape-check stack, returning `'bad` on malformed clauses. */
export function xaFncapDirectPushCond(cls: unknown, inLam: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else if (((pairp(cls) === null) || (pairp(head(cls)) === null) || (xaProperListP(head(cls)) === null))) {
    return sym("bad");
  } else {
    return xaFncapDirectPushCond(tail(cls), inLam, xaPushExprsWith(inLam, stk, head(cls)));
  }
}

/** Pushes all `case` clause bodies (skipping key datums) onto the direct-call escape-check stack, returning `'bad` on malformed clauses. */
export function xaFncapDirectPushCase(cls: unknown, inLam: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else if (((pairp(cls) === null) || (pairp(head(cls)) === null) || (xaProperListP(head(cls)) === null))) {
    return sym("bad");
  } else {
    return xaFncapDirectPushCase(tail(cls), inLam, xaPushExprsWith(inLam, stk, tail(head(cls))));
  }
}

/**
 * Explicit-stack escape verifier proving local binding `nm` is never mutated, never captured by any nested `lambda`,
 * and never referenced outside direct same-level call head position `(nm arg ...)`.
 */
export function xaFncapVarDirectLoop(stk: unknown, nm: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const expr = head(it);
    const inLam = tail(it);
    if (symbolp(expr)) {
      if (al_equal(al_str(expr), nm)) {
        return null;
      } else {
        return xaFncapVarDirectLoop(rem, nm);
      }
    } else if ((pairp(expr) === null)) {
      return xaFncapVarDirectLoop(rem, nm);
    } else if ((xaProperListP(expr) === null)) {
      return null;
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaFncapVarDirectLoop(xaPushExprsWith(inLam, rem, expr), nm);
      } else {
        switch (hd) {
          case sym("quote"):
          {
            return xaFncapVarDirectLoop(rem, nm);
          }
          case sym("let"):
          {
            if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
              return null;
            } else {
              const s1 = xaFncapDirectPushLetRhss(head(args), inLam, rem);
              const sh = xaFncapDirectLetShadowsP(head(args), nm);
              if ((al_eq(s1, sym("bad")) || al_eq(sh, sym("bad")))) {
                return null;
              } else {
                return xaFncapVarDirectLoop((al_truthy(sh) ? s1 : xaPushExprsWith(inLam, s1, tail(args))), nm);
              }
            }
          }
          case sym("let*"):
          {
            if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
              return null;
            } else {
              const s1 = xaFncapDirectPushLetstar(head(args), tail(args), nm, inLam, rem);
              if (al_eq(s1, sym("bad"))) {
                return null;
              } else {
                return xaFncapVarDirectLoop(s1, nm);
              }
            }
          }
          case sym("mv-let"):
          case sym("bind"):
          {
            if (((pairp(args) === null) ||
              (pairp(tail(args)) === null) ||
              (pairp(tail(tail(args))) === null) ||
              (xaProperListP(head(args)) === null))) {
              return null;
            } else {
              const sh = xaFncapSymInListP(nm, xaPureParamNames(head(args), null));
              const s1 = cons(
                cons(nth(1n, args), inLam),
                (al_truthy(sh) ? rem : xaPushExprsWith(inLam, rem, tail(tail(args))))
              );
              return xaFncapVarDirectLoop(s1, nm);
            }
          }
          case sym("lambda"):
          {
            if ((pairp(args) === null)) {
              return null;
            } else {
              const lh = xaParseLambdaHdr(args);
              if (al_truthy(xaFncapSymInListP(nm, nth(1n, lh)))) {
                return xaFncapVarDirectLoop(rem, nm);
              } else {
                return xaFncapVarDirectLoop(xaPushExprsWith(true, rem, nth(4n, lh)), nm);
              }
            }
          }
          case sym("cond"):
          {
            const s1 = xaFncapDirectPushCond(args, inLam, rem);
            if (al_eq(s1, sym("bad"))) {
              return null;
            } else {
              return xaFncapVarDirectLoop(s1, nm);
            }
          }
          case sym("case"):
          {
            if ((pairp(args) === null)) {
              return null;
            } else {
              const s1 = xaFncapDirectPushCase(tail(args), inLam, cons(cons(head(args), inLam), rem));
              if (al_eq(s1, sym("bad"))) {
                return null;
              } else {
                return xaFncapVarDirectLoop(s1, nm);
              }
            }
          }
          case sym("if"):
          case sym("and"):
          case sym("or"):
          case sym("progn"):
          case sym("catch-return"):
          case sym("return-val"):
          case sym("values"):
          case sym("with-arena"):
          {
            return xaFncapVarDirectLoop(xaPushExprsWith(inLam, rem, args), nm);
          }
          default:
          {
            const hn = al_str(hd);
            if (al_equal(hn, "__xa_vec_lit")) {
              return xaFncapVarDirectLoop(rem, nm);
            } else if (al_equal(hn, "__xa_setq")) {
              if (((pairp(args) === null) || (pairp(tail(args)) === null) || (symbolp(head(args)) === null))) {
                return null;
              } else if (al_equal(al_str(head(args)), nm)) {
                return null;
              } else {
                return xaFncapVarDirectLoop(cons(cons(nth(1n, args), inLam), rem), nm);
              }
            } else if (al_equal(hn, "__xa_uniq")) {
              if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
                return null;
              } else {
                return xaFncapVarDirectLoop(cons(cons(nth(1n, args), inLam), rem), nm);
              }
            } else if (al_equal(hn, "__xa_while")) {
              return xaFncapVarDirectLoop(xaPushExprsWith(inLam, rem, args), nm);
            } else if (al_equal(hn, nm)) {
              if (al_truthy(inLam)) {
                return null;
              } else {
                return xaFncapVarDirectLoop(xaPushExprsWith(inLam, rem, args), nm);
              }
            } else {
              return xaFncapVarDirectLoop(xaPushExprsWith(inLam, rem, args), nm);
            }
          }
        }
      }
    }
  }
}

/**
 * Processes parallel `let` bindings for `xa-fncap-scan-loop`: inlines non-escaping local lambda bodies directly into
 * the enclosing scan state (binding `'local-lam` in `nbnd`) so direct calls require no `!dyn`. An initializer is
 * scanned outside return position, and a name bound to an effect-tracked projection keeps that status.
 */
export function xaFncapScanLetBnds(bnds: unknown, allb: unknown, body: unknown, obnd: unknown, nbnd: unknown, funs: unknown, st: unknown, stk: unknown, effctx: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return [nbnd, st, stk];
  } else {
    const b = head(bnds);
    if (((pairp(b) === null) || (pairp(tail(b)) === null))) {
      return xaFncapScanLetBnds(tail(bnds), allb, body, obnd, nbnd, funs, st, stk, effctx);
    } else {
      const v0 = head(b);
      const rhs = nth(1n, b);
      const nm = al_str(xaMacBndVar(b));
      if ((symbolp(v0) &&
        (!(v0 === null)) &&
        (tail(tail(b)) === null) &&
        al_truthy(xaFncapIsInlineLamP(rhs)) &&
        (xaFncapDupBndP(nm, allb, 0n) === null) &&
        al_truthy((() => {
          const lh = xaParseLambdaHdr(tail(rhs));
          return (
            (xaFncapLamHasEffParamP(nth(0n, lh)) === null)
              ? xaFncapVarDirectLoop(xaPushExprsWith(null, null, body), nm)
              : null
          );
        })()))) {
        const lh = xaParseLambdaHdr(tail(rhs));
        const lbnd = xaFncapBindLamParams(nth(0n, lh), xaFncapNoret(obnd, effctx));
        const st1 = (al_truthy(xaUqPsHasUniqP(nth(0n, lh))) ? xaFncapStUniq(st) : st);
        const st2 = xaFncapStUniqBit(st1, ((al_truthy(xaPureTypedBinderP(nth(0n, lh))) || al_truthy(nth(2n, lh))) ? 10n : 8n));
        const stk1 = xaPushExprsWith(lbnd, stk, nth(4n, lh));
        return xaFncapScanLetBnds(tail(bnds), allb, body, obnd, xaAvlPut(nm, sym("local-lam"), nbnd), funs, st2, stk1, effctx);
      } else {
        return xaFncapScanLetBnds(tail(bnds), allb, body, obnd, xaFncapPutBnd(nm, xaFncapLetBndVal(b, rhs, obnd, funs, effctx), nbnd), funs, st, cons(cons(rhs, xaFncapNoret(obnd, effctx)), stk), effctx);
      }
    }
  }
}

/**
 * Processes sequential `let*` bindings for `xa-fncap-scan-loop`, inlining non-escaping local lambda bodies directly
 * into the enclosing scan state (binding `'local-lam`) when remaining bindings and body only direct-call it.
 */
export function xaFncapScanLetstarBnds(bnds: unknown, body: unknown, cbnd: unknown, funs: unknown, st: unknown, stk: unknown, effctx: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return [cbnd, st, stk];
  } else {
    const b = head(bnds);
    if (((pairp(b) === null) || (pairp(tail(b)) === null))) {
      return xaFncapScanLetstarBnds(tail(bnds), body, cbnd, funs, st, stk, effctx);
    } else {
      const v0 = head(b);
      const rhs = nth(1n, b);
      const nm = al_str(xaMacBndVar(b));
      const tail_2 = tail(bnds);
      if ((symbolp(v0) &&
        (!(v0 === null)) &&
        (tail(tail(b)) === null) &&
        al_truthy(xaFncapIsInlineLamP(rhs)) &&
        al_truthy((() => {
          const lh = xaParseLambdaHdr(tail(rhs));
          return (
            (xaFncapLamHasEffParamP(nth(0n, lh)) === null)
              ? (() => {
                const s0 = xaFncapDirectPushLetstar(tail_2, body, nm, null, null);
                return ((!(al_eq(s0, sym("bad")))) ? xaFncapVarDirectLoop(s0, nm) : null);
              })()
              : null
          );
        })()))) {
        const lh = xaParseLambdaHdr(tail(rhs));
        const lbnd = xaFncapBindLamParams(nth(0n, lh), xaFncapNoret(cbnd, effctx));
        const st1 = (al_truthy(xaUqPsHasUniqP(nth(0n, lh))) ? xaFncapStUniq(st) : st);
        const st2 = xaFncapStUniqBit(st1, ((al_truthy(xaPureTypedBinderP(nth(0n, lh))) || al_truthy(nth(2n, lh))) ? 10n : 8n));
        const stk1 = xaPushExprsWith(lbnd, stk, nth(4n, lh));
        return xaFncapScanLetstarBnds(tail_2, body, xaAvlPut(nm, sym("local-lam"), cbnd), funs, st2, stk1, effctx);
      } else {
        return xaFncapScanLetstarBnds(tail_2, body, xaFncapPutBnd(nm, xaFncapLetBndVal(b, rhs, cbnd, funs, effctx), cbnd), funs, st, cons(cons(rhs, xaFncapNoret(cbnd, effctx)), stk), effctx);
      }
    }
  }
}

/** Pushes a sequential expression list onto `stk`, marking every non-final expression outside return position (`?noret`). */
export function xaFncapPushSeq(bnd: unknown, stk: unknown, exprs: unknown, effctx: unknown): unknown {
  if (((xaNthSafe(4n, effctx) === null) || al_truthy(xaSbHasP(" ?noret", bnd)))) {
    return xaPushExprsWith(bnd, stk, exprs);
  } else {
    return xaFncapPushBodyLoop(bnd, xaFncapNoret(bnd, effctx), exprs, stk);
  }
}

/**
 * Pushes `cond` clauses onto `stk`: a body-less clause `(test)` returns `test` (keeps `bnd`); otherwise `test` and
 * non-final body expressions are marked outside return position (`?noret`).
 */
export function xaFncapPushCondRet(cls: unknown, bnd: unknown, stk: unknown, effctx: unknown): unknown {
  if ((pairp(cls) === null)) {
    return stk;
  } else {
    const cl = head(cls);
    const s1 = (
      pairp(cl)
        ? (
          (tail(cl) === null)
            ? cons(cons(head(cl), bnd), stk)
            : cons(cons(head(cl), xaFncapNoret(bnd, effctx)), xaFncapPushSeq(bnd, stk, tail(cl), effctx))
        )
        : stk
    );
    return xaFncapPushCondRet(tail(cls), bnd, s1, effctx);
  }
}

/** Pushes `case` clause bodies onto `stk`, marking non-final body expressions outside return position (`?noret`). */
export function xaFncapPushCaseRet(cls: unknown, bnd: unknown, stk: unknown, effctx: unknown): unknown {
  if ((pairp(cls) === null)) {
    return stk;
  } else {
    const cl = head(cls);
    const s1 = (pairp(cl) ? xaFncapPushSeq(bnd, stk, tail(cl), effctx) : stk);
    return xaFncapPushCaseRet(tail(cls), bnd, s1, effctx);
  }
}

/** Pushes an `if` form's test (outside return position, skipped when testing an effect-tracked param) and branches. */
export function xaFncapPushIfRet(args: unknown, bnd: unknown, stk: unknown, effctx: unknown): unknown {
  if ((pairp(args) === null)) {
    return stk;
  } else {
    const skipTest = (
      symbolp(head(args))
        ? (
          al_truthy(xaSbHasP(" ?has_eff_bnd", bnd))
            ? al_bool((!(xaFncapBndPeff(al_str(head(args)), bnd) === null)))
            : null
        )
        : null
    );
    if (al_truthy(skipTest)) {
      return xaFncapPushExprs(bnd, stk, tail(args));
    } else {
      return cons(cons(head(args), xaFncapNoret(bnd, effctx)), xaFncapPushExprs(bnd, stk, tail(args)));
    }
  }
}

/** Component types of a declared `(values T0 T1 ...)` return type, or `nil` for any other return type. */
export function xaFncapValuesComps(rawret: unknown): unknown {
  if ((pairp(rawret) &&
    al_truthy(xaProperListP(rawret)) &&
    symbolp(head(rawret)) &&
    al_equal(stringDowncase(al_str(head(rawret))), "values"))) {
    return tail(rawret);
  } else {
    return null;
  }
}

/**
 * Pushes the operands of a `(values ...)`, keeping return-position status only on the components whose
 * declared return-type slot publishes an effect variable. C2 hid an effectful callback in the `(vec any)`
 * component of a `(values (Box !e) (vec any))` return, which publishes none and must not be covered.
 */
export function xaFncapPushValuesLoop(args: unknown, idx: unknown, comps: unknown, bnd: unknown, nbnd: unknown, stk: unknown): unknown {
  if ((pairp(args) === null)) {
    return stk;
  } else {
    return xaFncapPushValuesLoop(tail(args), (idx + 1n), comps, bnd, nbnd, cons(
      cons(head(args), ((xaFncapRawtEvars([xaNthSafe(idx, comps)], null) === null) ? nbnd : bnd)),
      stk
    ));
  }
}

/** Entry point of `xa-fncap-push-values-loop`, skipped when the function publishes no effect variable at all. */
export function xaFncapPushValues(args: unknown, bnd: unknown, rem: unknown, effctx: unknown): unknown {
  if ((xaNthSafe(4n, effctx) === null)) {
    return xaPushExprsWith(bnd, rem, args);
  } else {
    return xaFncapPushValuesLoop(args, 0n, xaFncapValuesComps(xaNthSafe(5n, effctx)), bnd, xaFncapNoret(bnd, effctx), rem);
  }
}

/**
 * Explicit-stack per-function capability/effect scanner tracking caps, callees, escapes (escaping `!e` callbacks need
 * `!e` declared), parallel workers, typed-effect args, and `!T`/typed binders (alias-expanded `!` binders rejected).
 */
export function xaFncapScanLoop(stk: unknown, funs: unknown, st: unknown, effctx: unknown): unknown {
  if ((stk === null)) {
    return st;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const expr = head(it);
    const bnd = tail(it);
    if (symbolp(expr)) {
      const nm = al_str(expr);
      const bh = xaAvlGet(nm, bnd);
      if ((bh === null)) {
        if ((((al_len(nm) > 0n) &&
            (al_at(nm, 0n) === 95n) &&
            (al_equal(nm, "__xa_par_run") || al_equal(nm, "__xa_future"))) ||
          al_eq(expr, sym("pmap")) ||
          al_eq(expr, sym("pmap-vec")) ||
          al_eq(expr, sym("pfold")))) {
          throw new Error(("Capability error: " + (nm + " cannot be used as first-class value (worker purity requires direct call)")));
        } else {
          const st0 = xaFncapMarkUqName(st, nm, effctx);
          const rc = (al_truthy(xaExternCP(nm, nth(0n, effctx))) ? "ffi" : xaOpRequiredCap(nm));
          if ((!(rc === null))) {
            return xaFncapScanLoop(rem, funs, xaFncapStEscbi(st0, nm, rc), effctx);
          } else if (al_truthy(xaSbHasP(nm, funs))) {
            return xaFncapScanLoop(rem, funs, xaFncapStEscfn(st0, nm), effctx);
          } else {
            return xaFncapScanLoop(rem, funs, st0, effctx);
          }
        }
      } else if ((xaSbHasP(" ?has_eff_bnd", bnd) === null)) {
        return xaFncapScanLoop(rem, funs, st, effctx);
      } else {
        const bv = tail(bh);
        if ((pairp(bv) &&
          al_equal(head(bv), "eff") &&
          (xaNthSafe(3n, bv) === null) &&
          ((!(al_equal(nth(1n, bv), 0n))) || (!(nth(2n, bv) === null))))) {
          const _evok = xaFncapChkEvarsDecl(nth(2n, bv), nth(2n, effctx), nth(1n, effctx), ("escaping " + nm));
          const retok = (
            (xaSbHasP(" ?noret", bnd) === null)
              ? xaFncapEvarsAllInP(nth(2n, bv), xaNthSafe(4n, effctx))
              : null
          );
          const st1 = xaFncapStEvars(xaFncapStMask(st, nth(1n, bv)), nth(2n, bv));
          return xaFncapScanLoop(rem, funs, ((!(al_equal(nth(1n, bv), 0n))) ? xaFncapStEscpv(st1, nm, head(xaMaskToCaps(nth(1n, bv)))) : (al_truthy(retok) ? st1 : xaFncapStEscpv(st1, nm, "dyn"))), effctx);
        } else {
          return xaFncapScanLoop(rem, funs, st, effctx);
        }
      }
    } else if ((pairp(expr) === null)) {
      return xaFncapScanLoop(rem, funs, st, effctx);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaFncapScanLoop(xaPushExprsWith(bnd, rem, expr), funs, xaFncapStInd(st), effctx);
      } else {
        switch (hd) {
          case sym("quote"):
          {
            return xaFncapScanLoop(rem, funs, st, effctx);
          }
          case sym("let"):
          {
            if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
              return xaFncapScanLoop(rem, funs, st, effctx);
            } else {
              const bnds = head(args);
              const body = tail(args);
              const lr = xaFncapScanLetBnds(bnds, bnds, body, bnd, bnd, funs, st, rem, effctx);
              return xaFncapScanLoop(xaFncapPushSeq(nth(0n, lr), nth(2n, lr), body, effctx), funs, nth(1n, lr), effctx);
            }
          }
          case sym("let*"):
          {
            if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
              return xaFncapScanLoop(rem, funs, st, effctx);
            } else {
              const body = tail(args);
              const lr = xaFncapScanLetstarBnds(head(args), body, bnd, funs, st, rem, effctx);
              return xaFncapScanLoop(xaFncapPushSeq(nth(0n, lr), nth(2n, lr), body, effctx), funs, nth(1n, lr), effctx);
            }
          }
          case sym("mv-let"):
          case sym("bind"):
          {
            if (((pairp(args) === null) || (pairp(tail(args)) === null) || (pairp(tail(tail(args))) === null))) {
              return xaFncapScanLoop(rem, funs, st, effctx);
            } else {
              const _uqok = xaChkBinderUniqLoop(head(args));
              const _nvok = xaChkBinderNotValuesLoop(head(args));
              const nbnd = xaSymSetAddList(xaPureParamNames(head(args), null), bnd);
              const st1 = (al_truthy(xaPureTypedBinderP(head(args))) ? xaFncapStUniqBit(st, 10n) : st);
              const s1 = cons(
                cons(nth(1n, args), xaFncapNoret(bnd, effctx)),
                xaFncapPushSeq(nbnd, rem, tail(tail(args)), effctx)
              );
              return xaFncapScanLoop(s1, funs, st1, effctx);
            }
          }
          case sym("lambda"):
          {
            if ((pairp(args) === null)) {
              return xaFncapScanLoop(rem, funs, st, effctx);
            } else {
              const lh = xaParseLambdaHdr(args);
              const _rtok = (
                (al_truthy(nth(2n, lh)) && al_truthy(xaLamRetHasUniqP(nth(3n, lh))))
                  ? (() => { throw new Error("Type error: uniqueness annotation ! is not supported in lambda return type"); })()
                  : true
              );
              const _lhok = xaChkLamHdrTypes(lh);
              const nbnd = xaSymSetAddList(nth(1n, lh), bnd);
              const st1 = (al_truthy(xaUqPsHasUniqP(nth(0n, lh))) ? xaFncapStUniq(st) : st);
              const st2 = xaFncapStUniqBit(st1, ((al_truthy(xaPureTypedBinderP(nth(0n, lh))) || al_truthy(nth(2n, lh))) ? 10n : 8n));
              return xaFncapScanLoop(rem, funs, xaFncapStEsclam(st2, nbnd, nth(4n, lh)), effctx);
            }
          }
          case sym("cond"):
          {
            return xaFncapScanLoop(xaFncapPushCondRet(args, bnd, rem, effctx), funs, st, effctx);
          }
          case sym("case"):
          {
            if ((pairp(args) === null)) {
              return xaFncapScanLoop(rem, funs, st, effctx);
            } else {
              const s1 = cons(cons(head(args), xaFncapNoret(bnd, effctx)), rem);
              return xaFncapScanLoop(xaFncapPushCaseRet(tail(args), bnd, s1, effctx), funs, st, effctx);
            }
          }
          case sym("if"):
          {
            return xaFncapScanLoop(xaFncapPushIfRet(args, bnd, rem, effctx), funs, st, effctx);
          }
          case sym("and"):
          case sym("progn"):
          case sym("catch-return"):
          {
            return xaFncapScanLoop(xaFncapPushSeq(bnd, rem, args, effctx), funs, st, effctx);
          }
          case sym("or"):
          {
            return xaFncapScanLoop(xaFncapPushExprs(bnd, rem, args), funs, st, effctx);
          }
          case sym("return-val"):
          {
            return xaFncapScanLoop(xaFncapPushExprs(xaFncapNoret(bnd, effctx), rem, args), funs, st, effctx);
          }
          case sym("values"):
          {
            return xaFncapScanLoop(xaFncapPushValues(args, bnd, rem, effctx), funs, st, effctx);
          }
          case sym("with-arena"):
          {
            return xaFncapScanLoop(xaFncapPushSeq(bnd, rem, args, effctx), funs, xaFncapStUniq(st), effctx);
          }
          default:
          {
            const hn = al_str(hd);
            if (((al_len(hn) > 0n) && (al_at(hn, 0n) === 95n))) {
              if (al_equal(hn, "__xa_vec_lit")) {
                return xaFncapScanLoop(rem, funs, st, effctx);
              } else if (al_equal(hn, "__xa_setq")) {
                const s1 = (pairp(tail(args)) ? cons(cons(nth(1n, args), xaFncapNoret(bnd, effctx)), rem) : rem);
                return xaFncapScanLoop(s1, funs, xaFncapStUniqBit(st, 4n), effctx);
              } else if ((al_truthy(xaNtCastHeadP(hn)) && pairp(tail(args)))) {
                return xaFncapScanLoop(cons(cons(nth(1n, args), bnd), rem), funs, st, effctx);
              } else if (al_equal(hn, "__xa_uniq")) {
                const s1 = (pairp(tail(args)) ? cons(cons(nth(1n, args), bnd), rem) : rem);
                const b1 = ((pairp(args) && (!(head(args) === null))) ? 1n : 0n);
                const b2 = ((pairp(tail(args)) && pairp(tail(tail(args)))) ? 2n : 0n);
                const bits = (8n | (b1 | b2));
                const st1 = xaFncapStUniqBit(st, bits);
                return xaFncapScanLoop(s1, funs, st1, effctx);
              } else if (al_equal(hn, "__xa_while")) {
                return xaFncapScanLoop(xaPushExprsWith(xaFncapNoret(bnd, effctx), rem, args), funs, st, effctx);
              } else {
                return xaFncapScanCall(hn, args, bnd, rem, funs, st, effctx);
              }
            } else {
              return xaFncapScanCall(hn, args, bnd, rem, funs, st, effctx);
            }
          }
        }
      }
    }
  }
}

/** Extracts `'lam` payload `(nbnd lbody)` entries from `targs` onto `acc` for transitive worklist scanning. */
export function xaFncapTargsLams(targs: unknown, acc: unknown): unknown {
  if ((targs === null)) {
    return acc;
  } else {
    const ta = head(targs);
    return xaFncapTargsLams(tail(targs), (al_eq(nth(3n, ta), sym("lam")) ? cons(nth(4n, ta), acc) : acc));
  }
}

/**
 * Bitwise-ORs required capability masks of escaping effectful builtins from typed-effect callbacks into `mask`;
 * a name an `(extern-c ...)` of the module binds (`stypes`) is a foreign function, charged `!ffi`.
 */
export function xaFncapEscbisMask(escbis: unknown, stypes: unknown, mask: unknown): unknown {
  if ((escbis === null)) {
    return mask;
  } else {
    const rc = (al_truthy(xaExternCP(head(escbis), stypes)) ? "ffi" : xaOpRequiredCap(head(escbis)));
    return xaFncapEscbisMask(tail(escbis), stypes, ((rc === null) ? mask : (mask | xaCapOneMask(rc))));
  }
}

/**
 * Explicit-worklist analyzer computing transitive caps, indirection, escaping/worker refs, nested typed-effect
 * args, invoked effect variables, and nested escaping lambdas of an escaping or worker lambda.
 */
export function xaFncapAnalyzeLamWork(work: unknown, funs: unknown, caps: unknown, ind: unknown, effesc: unknown, callist: unknown, escfns: unknown, pmapfns: unknown, pmaplams: unknown, escbis: unknown, hasu: unknown, targs: unknown, evars: unknown, esclams: unknown, effctx: unknown): unknown {
  if ((work === null)) {
    return [caps, ind, effesc, callist, escfns, pmapfns, pmaplams, escbis, hasu, targs, evars, esclams];
  } else {
    const lam = head(work);
    const nbnd = nth(0n, lam);
    const lbody = nth(1n, lam);
    const lst = xaFncapScanLoop(xaPushExprsWith(nbnd, null, lbody), funs, xaFncapStNew(0n), effctx);
    const nwork0 = xaAppendFast(nth(6n, lst), tail(work));
    const nwork = xaFncapTargsLams(nth(11n, lst), nwork0);
    return xaFncapAnalyzeLamWork(nwork, funs, (nth(0n, lst) | caps), (al_truthy(ind) ? ind : nth(3n, lst)), (al_truthy(effesc) ? effesc : nth(4n, lst)), xaFncapUnionCaps(nth(2n, lst), callist), xaFncapUnionCaps(nth(5n, lst), escfns), xaFncapUnionCaps(nth(7n, lst), pmapfns), xaAppendFast(nth(8n, lst), pmaplams), xaFncapUnionCaps(nth(9n, lst), escbis), (hasu | nth(10n, lst)), xaAppendFast(nth(11n, lst), targs), xaFncapUnionCaps(nth(12n, lst), evars), xaAppendFast(nth(6n, lst), esclams), effctx);
  }
}

/**
 * Analyzes all typed-effect call-site arguments (`'lam` entries scanned into `'lamrec` records that keep slot 5, the
 * container-expansion flag `xa-fncap-targs-cont-ee-p` reads), propagating worker-purity targets, indirection, `hasu`,
 * and nested escaping closures/fns/builtins while keeping outer callbacks out of `esclams`.
 */
export function xaFncapAnalyzeTargsLoop(todo: unknown, funs: unknown, effctx: unknown, ind: unknown, effesc: unknown, escfns: unknown, pmapfns: unknown, pmaplams: unknown, escbis: unknown, hasu: unknown, esclams: unknown, acc: unknown): unknown {
  if ((todo === null)) {
    return [ind, pmapfns, pmaplams, hasu, reverse(acc), effesc, escfns, escbis, esclams];
  } else {
    const ta = head(todo);
    const kind = nth(3n, ta);
    if (al_eq(kind, sym("lam"))) {
      const lr = xaFncapAnalyzeLamWork([nth(4n, ta)], funs, 0n, null, null, null, null, null, null, null, 0n, null, null, null, effctx);
      const ntodo = xaAppendFast(nth(9n, lr), tail(todo));
      const nta = [nth(0n, ta), nth(1n, ta), nth(2n, ta), sym("lamrec"), lr, xaNthSafe(5n, ta)];
      return xaFncapAnalyzeTargsLoop(ntodo, funs, effctx, (al_truthy(ind) ? ind : nth(1n, lr)), (al_truthy(effesc) ? effesc : nth(2n, lr)), xaFncapUnionCaps(nth(4n, lr), escfns), xaFncapUnionCaps(nth(5n, lr), pmapfns), xaAppendFast(nth(6n, lr), pmaplams), xaFncapUnionCaps(nth(7n, lr), escbis), (hasu | nth(8n, lr)), xaAppendFast(nth(11n, lr), esclams), cons(nta, acc));
    } else {
      return xaFncapAnalyzeTargsLoop(tail(todo), funs, effctx, ind, effesc, escfns, pmapfns, pmaplams, escbis, hasu, esclams, cons(ta, acc));
    }
  }
}

/**
 * Analyzes a list of captured lambdas individually (including nested typed-effect call args) and aggregates
 * their combined capabilities, dependencies, uniqueness flags, and analyzed typed-effect arguments.
 */
export function xaFncapAnalyzeLams(lams: unknown, funs: unknown, caps: unknown, ind: unknown, callist: unknown, escfns: unknown, pmapfns: unknown, pmaplams: unknown, hasu: unknown, targs: unknown, effctx: unknown, acc: unknown): unknown {
  if ((lams === null)) {
    return [caps, ind, callist, escfns, pmapfns, pmaplams, hasu, reverse(acc), targs];
  } else {
    const r0 = xaFncapAnalyzeLamWork([head(lams)], funs, 0n, null, null, null, null, null, null, null, 0n, null, null, null, effctx);
    const tr = (
      (nth(9n, r0) === null)
        ? [null, null, null, 0n, null, null, null, null, null]
        : xaFncapAnalyzeTargsLoop(nth(9n, r0), funs, effctx, null, null, null, null, null, null, 0n, null, null)
    );
    const atargs = nth(4n, tr);
    const r = [
      nth(0n, r0),
      al_or(nth(1n, r0), () => nth(0n, tr)),
      al_or(nth(2n, r0), () => nth(5n, tr)),
      nth(3n, r0),
      xaFncapUnionCaps(nth(6n, tr), nth(4n, r0)),
      xaFncapUnionCaps(nth(1n, tr), nth(5n, r0)),
      xaAppendFast(nth(2n, tr), nth(6n, r0)),
      xaFncapUnionCaps(nth(7n, tr), nth(7n, r0)),
      (nth(8n, r0) | nth(3n, tr)),
      atargs,
      nth(10n, r0)
    ];
    return xaFncapAnalyzeLams(tail(lams), funs, (nth(0n, r) | caps), (al_truthy(ind) ? ind : nth(1n, r)), xaFncapUnionCaps(nth(3n, r), callist), xaFncapUnionCaps(nth(4n, r), escfns), xaFncapUnionCaps(nth(5n, r), pmapfns), xaAppendFast(nth(6n, r), pmaplams), (hasu | nth(8n, r)), xaAppendFast(atargs, targs), effctx, cons(r, acc));
  }
}

/**
 * Tests whether any callee dependency is an external declaration lacking `.xao2` capability metadata
 * (forcing conservative `ind`).
 */
export function xaFncapHasUnknownExtP(deps: unknown, funs: unknown, globs: unknown): unknown {
  if ((deps === null)) {
    return null;
  } else {
    const d = head(deps);
    const frec = xaSbGetVal(d, funs);
    if (((!(frec === null)) && (nth(3n, frec) === null) && (xaFncapExtLookup(d, globs) === null))) {
      return true;
    } else {
      return xaFncapHasUnknownExtP(tail(deps), funs, globs);
    }
  }
}

/**
 * Transitively analyzes nested parallel-worker lambdas discovered inside outer parallel workers,
 * preserving all nested typed-effect arguments for capability propagation and checking.
 */
export function xaFncapCollectPlamsLoop(todo: unknown, funs: unknown, ind: unknown, pmapfns: unknown, pelams: unknown, hasu: unknown, ptargs: unknown, effctx: unknown): unknown {
  if ((todo === null)) {
    return [ind, pmapfns, pelams, hasu, ptargs];
  } else {
    const pr = xaFncapAnalyzeLams(todo, funs, 0n, null, null, null, null, null, 0n, null, effctx, null);
    return xaFncapCollectPlamsLoop(nth(5n, pr), funs, (al_truthy(ind) ? ind : nth(1n, pr)), xaFncapUnionCaps(nth(4n, pr), pmapfns), xaAppendFast(nth(7n, pr), pelams), (hasu | nth(6n, pr)), xaAppendFast(nth(8n, pr), ptargs), effctx);
  }
}

/**
 * Pushes a function body onto the scan stack, marking every form but the last as outside return position:
 * only the value the function actually returns is published by its declared return type, so a callback
 * escaping into an earlier statement is not covered by the return type's effect variables.
 */
export function xaFncapPushBodyLoop(bnd: unknown, nbnd: unknown, exprs: unknown, acc: unknown): unknown {
  if ((pairp(exprs) === null)) {
    return acc;
  } else if ((pairp(tail(exprs)) === null)) {
    return cons(cons(head(exprs), bnd), acc);
  } else {
    return xaFncapPushBodyLoop(bnd, nbnd, tail(exprs), cons(cons(head(exprs), nbnd), acc));
  }
}

/**
 * Entry point of `xa-fncap-push-body-loop`, skipped entirely when the function publishes no effect
 * variable in its return type (then no escape is ever covered and the marker would only cost work).
 */
export function xaFncapPushBody(bnd: unknown, exprs: unknown, effctx: unknown): unknown {
  if ((xaNthSafe(4n, effctx) === null)) {
    return xaPushExprsWith(bnd, null, exprs);
  } else {
    return xaFncapPushBodyLoop(bnd, xaFncapNoret(bnd, effctx), exprs, null);
  }
}

/** Scans an expression list and all nested escaping/worker/typed-effect lambdas into an 11-slot function capability summary record. */
export function xaFncapScanExprs(exprs: unknown, bnd0: unknown, funs: unknown, globs: unknown, effctx: unknown): unknown {
  const st0 = xaFncapScanLoop(xaFncapPushBody(bnd0, exprs, effctx), funs, xaFncapStNew(0n), effctx);
  if (((nth(6n, st0) === null) && (nth(8n, st0) === null) && (nth(11n, st0) === null))) {
    const prop0 = xaFncapUnionCaps(xaTrdynDropThunks(nth(5n, st0), null), nth(2n, st0));
    const ownInd = xaFncapIndJoin(nth(3n, st0), (al_truthy(xaFncapHasUnknownExtP(prop0, funs, globs)) ? true : null));
    return [
      nth(0n, st0),
      ownInd,
      prop0,
      nth(4n, st0),
      nth(5n, st0),
      null,
      nth(7n, st0),
      null,
      nth(9n, st0),
      nth(10n, st0),
      null
    ];
  } else {
    const tr = xaFncapAnalyzeTargsLoop(nth(11n, st0), funs, effctx, null, null, null, null, null, null, 0n, null, null);
    const allElamRaw = xaAppendFast(nth(8n, tr), nth(6n, st0));
    const er = xaFncapAnalyzeLams(allElamRaw, funs, 0n, null, null, null, null, null, 0n, null, effctx, null);
    const allPlams = xaAppendFast(nth(2n, tr), xaAppendFast(nth(8n, st0), nth(5n, er)));
    const pr = xaFncapCollectPlamsLoop(allPlams, funs, null, null, null, 0n, null, effctx);
    const allTargs = xaAppendFast(nth(4n, tr), xaAppendFast(nth(8n, er), nth(4n, pr)));
    const allEffesc = al_or(nth(4n, st0), () => nth(5n, tr));
    const allEscfns = xaFncapUnionCaps(nth(6n, tr), nth(5n, st0));
    const allEscbis = xaFncapUnionCaps(nth(7n, tr), nth(9n, st0));
    const prop0 = xaFncapUnionCaps(xaTrdynDropThunks(nth(3n, er), null), xaFncapUnionCaps(nth(2n, er), xaFncapUnionCaps(xaTrdynDropThunks(allEscfns, null), nth(2n, st0))));
    const ownInd = xaFncapIndJoin(nth(3n, st0), xaFncapIndJoin(nth(1n, er), xaFncapIndJoin(nth(0n, tr), xaFncapIndJoin(nth(0n, pr), (al_truthy(xaFncapHasUnknownExtP(prop0, funs, globs)) ? true : null)))));
    const caps0 = (xaFncapEscbisMask(nth(7n, tr), nth(0n, effctx), 0n) | (nth(0n, er) | nth(0n, st0)));
    const allPfns = xaFncapUnionCaps(nth(1n, tr), xaFncapUnionCaps(nth(1n, pr), xaFncapUnionCaps(nth(4n, er), nth(7n, st0))));
    const hasu = (nth(10n, st0) | (nth(6n, er) | (nth(3n, tr) | nth(3n, pr))));
    return [
      caps0,
      ownInd,
      prop0,
      allEffesc,
      allEscfns,
      nth(7n, er),
      allPfns,
      nth(2n, pr),
      allEscbis,
      hasu,
      allTargs
    ];
  }
}

/**
 * Collects every effect variable a raw type expression mentions, so an escaping effect-polymorphic value
 * is allowed exactly when the function's declared return type publishes that effect to its caller.
 */
export function xaFncapRawtEvars(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      const ev = xaEffTokenName(x);
      return xaFncapRawtEvars(rem, (stringp(ev) ? xaFncapAddCap(ev, acc) : acc));
    } else if (pairp(x)) {
      return xaFncapRawtEvars(cons(head(x), cons(tail(x), rem)), acc);
    } else {
      return xaFncapRawtEvars(rem, acc);
    }
  }
}

/** Early-out predicate testing whether a raw type expression tree contains any `!e` effect variable token. */
export function xaFncapRawtHasEvarP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      if (stringp(xaEffTokenName(x))) {
        return true;
      } else {
        return xaFncapRawtHasEvarP(rem);
      }
    } else if (pairp(x)) {
      return xaFncapRawtHasEvarP(cons(head(x), cons(tail(x), rem)));
    } else {
      return xaFncapRawtHasEvarP(rem);
    }
  }
}

/** True when any element of a raw parameter type list is a compound list (only compound types can carry `(fn ... eff)`). */
export function xaFncapRawpsHasPairP(ps: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if (pairp(head(ps))) {
    return true;
  } else {
    return xaFncapRawpsHasPairP(tail(ps));
  }
}

/** Single pass over `stypes` keys indexing `" ?gfn:"` and `" ?fneffdecl:"` entries and detecting return-effect polymorphism. */
export function xaFncapIndexStypes(ks: unknown, stypes: unknown, gfn: unknown, fneff: unknown, retp: unknown): unknown {
  if ((ks === null)) {
    return [gfn, fneff, retp];
  } else {
    const k = head(ks);
    const n = al_len(k);
    if (((n >= 6n) && al_truthy(stringEqAt(k, 0n, " ?gfn:")))) {
      const fn = al_sub(k, 6n, n);
      const g = (stypes.get(k) ?? null);
      const nretp = ((al_truthy(retp) || (tail(g) === null)) ? retp : xaFncapRawtHasEvarP([tail(g)]));
      return xaFncapIndexStypes(tail(ks), stypes, mapPut(gfn, fn, g), fneff, nretp);
    } else if (((n >= 12n) && al_truthy(stringEqAt(k, 0n, " ?fneffdecl:")))) {
      return xaFncapIndexStypes(tail(ks), stypes, gfn, mapPut(fneff, al_sub(k, 12n, n), (stypes.get(k) ?? null)), retp);
    } else {
      return xaFncapIndexStypes(tail(ks), stypes, gfn, fneff, retp);
    }
  }
}

/** Precomputes effect-annotated parameter lists for every function in `gfn` that declares compound parameter types. */
export function xaFncapBuildEpm(ks: unknown, gfn: unknown, fneff: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const fn = head(ks);
    const rawps = head((gfn.get(fn) ?? null));
    if (al_truthy(xaFncapRawpsHasPairP(rawps))) {
      const eps = xaFncapEffParamsLoop(rawps, 0n, ((fneff === null) ? null : (fneff.get(fn) ?? null)), null);
      return xaFncapBuildEpm(tail(ks), gfn, fneff, ((eps === null) ? acc : mapPut(acc, fn, eps)));
    } else {
      return xaFncapBuildEpm(tail(ks), gfn, fneff, acc);
    }
  }
}

/** Builds compact lookup tables `#(gfn-idx fneff-idx eff-params-idx has-ret-evars-p upstr)` once per `xa-check-fn-caps-mod`. */
export function xaFncapBuildIdx(stypes: unknown, upstr: unknown): unknown {
  if (((stypes === null) ||
    ((xaSbHasP(" ?has_gen", stypes) === null) && (xaSbHasP(" ?has_fneffdecl", stypes) === null)))) {
    return [null, null, null, null, upstr];
  } else {
    const ir = xaFncapIndexStypes(mapKeys(stypes), stypes, new Map(), new Map(), null);
    const gfn0 = nth(0n, ir);
    const fneff0 = nth(1n, ir);
    const retp = nth(2n, ir);
    const gfn = ((al_len(gfn0) === 0n) ? null : gfn0);
    const fneff = ((al_len(fneff0) === 0n) ? null : fneff0);
    const epm0 = ((gfn === null) ? null : xaFncapBuildEpm(mapKeys(gfn), gfn, fneff, new Map()));
    const epm = (((epm0 === null) || (al_len(epm0) === 0n)) ? null : epm0);
    return [gfn, fneff, epm, retp, upstr];
  }
}

/** Scans one function into `(rec1 . has5-p)`, or `nil` for extern/bodyless declarations, using precomputed `fidx`. */
export function xaFncapInitOne(fn: unknown, fncaps: unknown, funs: unknown, globs: unknown, stypes: unknown, notc: unknown, fidx: unknown): unknown {
  const frec = xaSbGetVal(fn, funs);
  if (((frec === null) || (nth(3n, frec) === null))) {
    return null;
  } else {
    const params = nth(2n, frec);
    const body = nth(3n, frec);
    const gfn = ((fidx === null) ? null : al_at(fidx, 0n));
    const fneff = ((fidx === null) ? null : al_at(fidx, 1n));
    const ghit = ((!(fidx === null)) ? ((gfn === null) ? null : (gfn.get(fn) ?? null)) : ((stypes === null) ? null : xaSbGetVal((" ?gfn:" + fn), stypes)));
    const rawps = ((ghit === null) ? null : head(ghit));
    const bnd0 = xaFncapInitBnd(params, rawps, null);
    const efdecl = ((!(fidx === null)) ? ((fneff === null) ? null : (fneff.get(fn) ?? null)) : (((stypes === null) || (xaSbHasP(" ?has_fneffdecl", stypes) === null)) ? null : xaSbGetVal((" ?fneffdecl:" + fn), stypes)));
    const efset = ((efdecl === null) ? null : xaStrListToAvl(efdecl, null));
    const retefs = (
      ((ghit === null) || (tail(ghit) === null) || ((!(fidx === null)) && (al_at(fidx, 3n) === null)))
        ? null
        : xaFncapRawtEvars([tail(ghit)], null)
    );
    const effctx = [stypes, fn, efset, notc, retefs, ((ghit === null) ? null : tail(ghit)), fidx];
    const rec = xaFncapScanExprs(body, bnd0, funs, globs, effctx);
    const chit = xaSbGet(fn, fncaps);
    const cspec = (((chit === null) || (tail(chit) === null)) ? null : tail(chit));
    const dcaps = ((cspec === null) ? null : head(cspec));
    const rec1 = (
      al_truthy(xaStrInListP("dyn", dcaps))
        ? (() => {
          const c1 = (256n | nth(0n, rec));
          return [
            c1,
            nth(1n, rec),
            nth(2n, rec),
            nth(3n, rec),
            nth(4n, rec),
            nth(5n, rec),
            nth(6n, rec),
            nth(7n, rec),
            nth(8n, rec),
            nth(9n, rec),
            nth(10n, rec)
          ];
        })()
        : rec
    );
    return cons(rec1, al_bool((!(tail(tail(tail(tail(frec)))) === null))));
  }
}

/** True when a scanned function summary may need post-typecheck let/lambda annotation stripping. */
export function xaFncapRecNeedsLaP(rec1: unknown, has5: unknown): unknown {
  return (
    al_truthy(has5)
      ? has5
      : (
        al_bool((!((nth(9n, rec1) & 10n) === 0n))) ||
        (
          al_bool((!(nth(5n, rec1) === null))) ||
          (al_bool((!(nth(7n, rec1) === null))) || al_bool((!(nth(10n, rec1) === null))))
        )
      )
  );
}

/** Sequential capability-summary scanner over `names`, collecting `tbl`, `depnames`, `hasu`, and per-feature function sets. */
export function xaFncapInitInfoSeq(names: unknown, fncaps: unknown, funs: unknown, globs: unknown, stypes: unknown, notc: unknown, fidx: unknown, tbl: unknown, depnames: unknown, hasu: unknown, uqfns: unknown, lafns: unknown, sqfns: unknown): unknown {
  if ((names === null)) {
    return [tbl, reverse(depnames), hasu, uqfns, reverse(lafns), reverse(sqfns)];
  } else {
    const fn = head(names);
    const r = xaFncapInitOne(fn, fncaps, funs, globs, stypes, notc, fidx);
    if ((r === null)) {
      return xaFncapInitInfoSeq(tail(names), fncaps, funs, globs, stypes, notc, fidx, tbl, depnames, hasu, uqfns, lafns, sqfns);
    } else {
      const rec1 = head(r);
      const has5 = tail(r);
      const h = nth(9n, rec1);
      const ndep = (((nth(2n, rec1) === null) && (nth(10n, rec1) === null)) ? depnames : cons(fn, depnames));
      const nuq = (al_truthy(xaFncapRecNeedsUqP(rec1, fidx)) ? mapPut(uqfns, fn, true) : uqfns);
      const nla = (al_truthy(xaFncapRecNeedsLaP(rec1, has5)) ? cons(fn, lafns) : lafns);
      const nsq = (((h & 4n) === 0n) ? sqfns : cons(fn, sqfns));
      return xaFncapInitInfoSeq(tail(names), fncaps, funs, globs, stypes, notc, fidx, xaSbPut(fn, rec1, tbl), ndep, (hasu | h), nuq, nla, nsq);
    }
  }
}

/** Worker loop scanning one slice of function names into IPC-safe `(fn rec1 has5)` or `('deep . fn)` entries. */
export function xaFncapInitChunkLoop(names: unknown, fncaps: unknown, funs: unknown, globs: unknown, stypes: unknown, notc: unknown, fidx: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const fn = head(names);
    const r = xaFncapInitOne(fn, fncaps, funs, globs, stypes, notc, fidx);
    if ((r === null)) {
      return xaFncapInitChunkLoop(tail(names), fncaps, funs, globs, stypes, notc, fidx, acc);
    } else {
      const rec1 = head(r);
      const has5 = tail(r);
      return xaFncapInitChunkLoop(tail(names), fncaps, funs, globs, stypes, notc, fidx, cons((al_truthy(xaAstExceedsDepthP(rec1, 200n)) ? cons(sym("deep"), fn) : [fn, rec1, has5]), acc));
    }
  }
}

/** `pmap-vec` worker entry scanning one slice of functions for `xa-fncap-init-info-par`. */
export function xaFncapInitChunkWorker(task: unknown): unknown {
  return xaFncapInitChunkLoop(al_at(task, 0n), al_at(task, 1n), al_at(task, 2n), al_at(task, 3n), al_at(task, 4n), al_at(task, 5n), al_at(task, 6n), null);
}

/** Builds the vector of chunk tasks for parallel `xa-fncap-init-info-par`. */
export function xaFncapMkInitTasks(chunks: unknown, fncaps: unknown, funs: unknown, globs: unknown, stypes: unknown, notc: unknown, fidx: unknown, acc: unknown): unknown {
  if ((chunks === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaFncapMkInitTasks(tail(chunks), fncaps, funs, globs, stypes, notc, fidx, cons([head(chunks), fncaps, funs, globs, stypes, notc, fidx], acc));
  }
}

/** Merges one chunk's `(fn rec1 has5)` / `('deep . fn)` records into the capability summary tables in exact order. */
export function xaFncapMergeInitItems(items: unknown, tbl: unknown, depnames: unknown, hasu: unknown, uqfns: unknown, lafns: unknown, sqfns: unknown, fncaps: unknown, funs: unknown, globs: unknown, stypes: unknown, notc: unknown, fidx: unknown): unknown {
  if ((items === null)) {
    return [tbl, depnames, hasu, uqfns, lafns, sqfns];
  } else {
    const it = head(items);
    if (al_eq(head(it), sym("deep"))) {
      const fn = tail(it);
      const r = xaFncapInitOne(fn, fncaps, funs, globs, stypes, notc, fidx);
      const rec1 = head(r);
      const has5 = tail(r);
      const h = nth(9n, rec1);
      const ndep = (((nth(2n, rec1) === null) && (nth(10n, rec1) === null)) ? depnames : cons(fn, depnames));
      const nuq = (al_truthy(xaFncapRecNeedsUqP(rec1, fidx)) ? mapPut(uqfns, fn, true) : uqfns);
      const nla = (al_truthy(xaFncapRecNeedsLaP(rec1, has5)) ? cons(fn, lafns) : lafns);
      const nsq = (((h & 4n) === 0n) ? sqfns : cons(fn, sqfns));
      return xaFncapMergeInitItems(tail(items), xaSbPut(fn, rec1, tbl), ndep, (hasu | h), nuq, nla, nsq, fncaps, funs, globs, stypes, notc, fidx);
    } else {
      const fn = nth(0n, it);
      const rec1 = nth(1n, it);
      const has5 = nth(2n, it);
      const h = nth(9n, rec1);
      const ndep = (((nth(2n, rec1) === null) && (nth(10n, rec1) === null)) ? depnames : cons(fn, depnames));
      const nuq = (al_truthy(xaFncapRecNeedsUqP(rec1, fidx)) ? mapPut(uqfns, fn, true) : uqfns);
      const nla = (al_truthy(xaFncapRecNeedsLaP(rec1, has5)) ? cons(fn, lafns) : lafns);
      const nsq = (((h & 4n) === 0n) ? sqfns : cons(fn, sqfns));
      return xaFncapMergeInitItems(tail(items), xaSbPut(fn, rec1, tbl), ndep, (hasu | h), nuq, nla, nsq, fncaps, funs, globs, stypes, notc, fidx);
    }
  }
}

/** Merges all parallel chunk vectors from `xa-fncap-init-info-par` in exact chunk order. */
export function xaFncapMergeInitVec(resVec: unknown, idx: unknown, n: unknown, tbl: unknown, depnames: unknown, hasu: unknown, uqfns: unknown, lafns: unknown, sqfns: unknown, fncaps: unknown, funs: unknown, globs: unknown, stypes: unknown, notc: unknown, fidx: unknown): unknown {
  if ((idx >= n)) {
    return [tbl, reverse(depnames), hasu, uqfns, reverse(lafns), reverse(sqfns)];
  } else {
    const m = xaFncapMergeInitItems(al_at(resVec, idx), tbl, depnames, hasu, uqfns, lafns, sqfns, fncaps, funs, globs, stypes, notc, fidx);
    return xaFncapMergeInitVec(resVec, al_wrap((idx + 1n)), n, nth(0n, m), nth(1n, m), nth(2n, m), nth(3n, m), nth(4n, m), nth(5n, m), fncaps, funs, globs, stypes, notc, fidx);
  }
}

/**
 * Scans all module functions to build initial capability records using precomputed `fidx`, parallelizing via
 * `pmap-vec` only for large non-sandbox modules (>=1024 defs) so small/medium compiles stay single-threaded with no extra GC.
 */
export function xaFncapInitInfoPar(names: unknown, fncaps: unknown, funs: unknown, globs: unknown, stypes: unknown, notc: unknown, fidx: unknown, sb: unknown): unknown {
  const n = xaListLen(names);
  if (((sb === null) && (n >= 1024n))) {
    const nw = 8n;
    const chunks = xaO2SplitNamesLoop(names, nw, al_wrap(al_div(n, nw)), al_mod(n, nw), null);
    const tasks = xaFncapMkInitTasks(chunks, fncaps, funs, globs, stypes, notc, fidx, null);
    const rv = pmapVec(xaFncapInitChunkWorker, tasks);
    return xaFncapMergeInitVec(rv, 0n, al_len(rv), new Map(), null, 0n, new Map(), null, null, fncaps, funs, globs, stypes, notc, fidx);
  } else {
    return xaFncapInitInfoSeq(names, fncaps, funs, globs, stypes, notc, fidx, new Map(), null, 0n, new Map(), null, null);
  }
}

/**
 * Scans all module functions to build initial capability records (adding bit 256 for `!dyn`, seeding effect-annotated
 * params in `bnd0`) and tracks uniqueness/typed-binder usage.
 */
export function xaFncapInitInfo(names: unknown, fncaps: unknown, funs: unknown, globs: unknown, stypes: unknown, tbl: unknown, depnames: unknown, hasu: unknown, notc: unknown): unknown {
  const fidx = xaFncapBuildIdx(stypes, null);
  const r = xaFncapInitInfoSeq(names, fncaps, funs, globs, stypes, notc, fidx, ((tbl === null) ? new Map() : tbl), depnames, hasu, new Map(), null, null);
  return [nth(0n, r), nth(1n, r), nth(2n, r)];
}

/** Bitwise-ORs inferred capability masks from all direct and external `.xao2` dependencies into `mask`. */
export function xaFncapMergeDeps(deps: unknown, info: unknown, globs: unknown, mask: unknown): unknown {
  if ((deps === null)) {
    return mask;
  } else {
    const d = head(deps);
    const irec = xaSbGetVal(d, info);
    if ((!(irec === null))) {
      return xaFncapMergeDeps(tail(deps), info, globs, (nth(0n, irec) | mask));
    } else {
      const xhit = xaFncapExtLookup(d, globs);
      if ((xhit === null)) {
        return xaFncapMergeDeps(tail(deps), info, globs, mask);
      } else {
        return xaFncapMergeDeps(tail(deps), info, globs, (tail(xhit) | mask));
      }
    }
  }
}

/** Explicit-worklist helper computing the transitive capability bitmask of analyzed typed-effect arguments. */
export function xaFncapTargMaskWork(stk: unknown, info: unknown, globs: unknown, stypes: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const ta = head(stk);
    const rem = tail(stk);
    const kind = nth(3n, ta);
    const aval = nth(4n, ta);
    if (al_eq(kind, sym("fn"))) {
      return xaFncapTargMaskWork(rem, info, globs, stypes, (acc | xaFncapFnMask(aval, info, globs)));
    } else if (al_eq(kind, sym("bi"))) {
      return xaFncapTargMaskWork(rem, info, globs, stypes, (acc | tail(aval)));
    } else if (al_eq(kind, sym("peff"))) {
      return xaFncapTargMaskWork(rem, info, globs, stypes, (acc | nth(1n, aval)));
    } else if (al_eq(kind, sym("lamrec"))) {
      const m1 = xaFncapMergeDeps(nth(3n, aval), info, globs, nth(0n, aval));
      const m2 = xaFncapMergeDeps(xaTrdynDropThunks(nth(4n, aval), null), info, globs, m1);
      const nrem = xaAppendFast(nth(9n, aval), rem);
      return xaFncapTargMaskWork(nrem, info, globs, stypes, (acc | m2));
    } else {
      return xaFncapTargMaskWork(rem, info, globs, stypes, acc);
    }
  }
}

/**
 * Explicit-worklist predicate testing whether any typed-effect arg (including those nested in analyzed lambda
 * arguments) passes an unchecked dynamic value (`'dyn`).
 */
export function xaFncapTargsHasDynP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const ta = head(stk);
    const kind = nth(3n, ta);
    if (al_eq(kind, sym("dyn"))) {
      return true;
    } else if (al_eq(kind, sym("lamrec"))) {
      return xaFncapTargsHasDynP(xaAppendFast(nth(9n, nth(4n, ta)), tail(stk)));
    } else {
      return xaFncapTargsHasDynP(tail(stk));
    }
  }
}

/** Explicit-worklist predicate testing whether any typed-effect arg invokes a polymorphic effect var, effect-poly fn, or dynamic call (`ind`). */
export function xaFncapTargsHasPolyOrIndP(stk: unknown, funs: unknown, info: unknown, globs: unknown, stypes: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const ta = head(stk);
    const rem = tail(stk);
    const kind = nth(3n, ta);
    const aval = nth(4n, ta);
    if (al_eq(kind, sym("dyn"))) {
      return true;
    } else if ((al_eq(kind, sym("peff")) && (!(nth(2n, aval) === null)))) {
      return true;
    } else if (al_eq(kind, sym("fn"))) {
      const irec = xaSbGetVal(aval, info);
      if ((((!(stypes === null)) && (!(xaSbGetVal((" ?fneffdecl:" + aval), stypes) === null))) ||
        al_truthy(xaFncapUnknownExtP(aval, funs, info, globs)) ||
        ((!(irec === null)) && al_truthy(nth(1n, irec))))) {
        return true;
      } else {
        return xaFncapTargsHasPolyOrIndP(rem, funs, info, globs, stypes);
      }
    } else if (al_eq(kind, sym("lamrec"))) {
      if ((al_truthy(nth(1n, aval)) || (!(nth(10n, aval) === null)))) {
        return true;
      } else {
        return xaFncapTargsHasPolyOrIndP(xaAppendFast(nth(9n, aval), rem), funs, info, globs, stypes);
      }
    } else {
      return xaFncapTargsHasPolyOrIndP(rem, funs, info, globs, stypes);
    }
  }
}

/** Propagates polymorphic call-site argument capability masks into the caller's bitmask when `callee` declares `!e` or `!dyn`. */
export function xaFncapMergeTargs(targs: unknown, fncaps: unknown, info: unknown, globs: unknown, stypes: unknown, mask: unknown): unknown {
  if ((targs === null)) {
    return mask;
  } else {
    const ta = head(targs);
    const callee = nth(0n, ta);
    const eevars = nth(2n, ta);
    const cdecl = (
      ((eevars === null) || (stypes === null))
        ? null
        : xaSbGetVal((" ?fneffdecl:" + callee), stypes)
    );
    const prop = al_or(
      xaFncapAnyInListP(eevars, cdecl),
      () => ((!(eevars === null)) ? xaFncapFnHasdynP(callee, fncaps, info, globs) : null)
    );
    if (al_truthy(prop)) {
      const am = xaFncapTargMaskWork([ta], info, globs, stypes, 0n);
      return xaFncapMergeTargs(tail(targs), fncaps, info, globs, stypes, (mask | am));
    } else {
      return xaFncapMergeTargs(tail(targs), fncaps, info, globs, stypes, mask);
    }
  }
}

/** Enforces monomorphic and polymorphic capability bounds on all typed-effect call-site arguments in `targs`. */
export function xaFncapCheckTargsLoop(fn: unknown, effdeclSet: unknown, targs: unknown, funs: unknown, fncaps: unknown, info: unknown, globs: unknown, stypes: unknown): unknown {
  if ((targs === null)) {
    return true;
  } else {
    const ta = head(targs);
    const callee = nth(0n, ta);
    const emask = nth(1n, ta);
    const eevars = nth(2n, ta);
    const kind = nth(3n, ta);
    const aval = nth(4n, ta);
    const amask = xaFncapTargMaskWork([ta], info, globs, stypes, 0n);
    if ((eevars === null)) {
      if ((!(al_equal((amask & emask), amask)))) {
        throw new Error(("Capability error in " + (fn + (": argument to " + (callee + (" has effect " + (xaFncapFmtMask(amask) + (" exceeding expected " + xaFncapFmtMask(emask)))))))));
      } else if (al_truthy(xaFncapTargsHasPolyOrIndP([ta], funs, info, globs, stypes))) {
        throw new Error(("Capability error in " + (fn + (": polymorphic or dynamic effect argument to " + (callee + (" exceeds expected " + xaFncapFmtMask(emask)))))));
      } else {
        return xaFncapCheckTargsLoop(fn, effdeclSet, tail(targs), funs, fncaps, info, globs, stypes);
      }
    } else {
      const cdecl = ((stypes === null) ? null : xaSbGetVal((" ?fneffdecl:" + callee), stypes));
      const prop = al_or(xaFncapAnyInListP(eevars, cdecl), () => xaFncapFnHasdynP(callee, fncaps, info, globs));
      const _evok = ((al_eq(kind, sym("peff")) && al_truthy(prop)) ? xaFncapChkEvarsDecl(nth(2n, aval), effdeclSet, fn, ("call to " + callee)) : ((al_eq(kind, sym("lamrec")) && al_truthy(prop) && (!(nth(10n, aval) === null))) ? xaFncapChkEvarsDecl(nth(10n, aval), effdeclSet, fn, ("call to " + callee)) : true));
      return xaFncapCheckTargsLoop(fn, effdeclSet, tail(targs), funs, fncaps, info, globs, stypes);
    }
  }
}

/** Tests whether any typed-effect call-site argument passes an effectful callable into a `!dyn` callee (escaping effects). */
export function xaFncapTargsDynEeP(targs: unknown, funs: unknown, fncaps: unknown, info: unknown, globs: unknown, stypes: unknown): unknown {
  if ((targs === null)) {
    return null;
  } else {
    const ta = head(targs);
    const callee = nth(0n, ta);
    const eevars = nth(2n, ta);
    if (((!(eevars === null)) &&
      al_truthy(xaFncapFnHasdynP(callee, fncaps, info, globs)) &&
      ((!(al_equal(xaFncapTargMaskWork([ta], info, globs, stypes, 0n), 0n))) ||
        al_truthy(xaFncapTargsHasPolyOrUnkP([ta], funs, info, globs))))) {
      return true;
    } else {
      return xaFncapTargsDynEeP(tail(targs), funs, fncaps, info, globs, stypes);
    }
  }
}

/**
 * Tests whether any typed-effect call-site argument admitted an EFFECTFUL (or effect-unknown) callable where it
 * becomes a first-class value the callee hands back: a container expanded at an effect-checked parameter, or a
 * parameter whose effect variable the callee publishes in its declared return type, so the callable may come
 * back out through the return value (a generated constructor such as `make-Router` or `HBox` always does, and
 * so does `(def (wrap !e) ((f (fn (i64) i64 !e))) -> (fn (i64) i64 !e) !e f)`). Either way the closure can reach
 * an `any`-typed or otherwise untyped slot, where an unaccounted dynamic call invokes it with no effect charged.
 * Marking the module `has-ee` forces every such unaccounted dynamic call to declare `!dyn` (and every parallel
 * worker to stay free of dynamic calls), while an effect-tracked one stays legal. `encl` names the function whose
 * arguments `targs` are (nil at top level): a merely polymorphic argument it re-publishes is left to its callers.
 */
export function xaFncapTargsContEeP(targs: unknown, encl: unknown, funs: unknown, info: unknown, globs: unknown, stypes: unknown): unknown {
  if ((targs === null)) {
    return null;
  } else {
    const ta = head(targs);
    const cont = al_bool((!(xaNthSafe(5n, ta) === null)));
    if (((al_truthy(cont) || al_truthy(xaFncapRetPubsEvarsP(nth(0n, ta), nth(2n, ta), stypes))) &&
      ((!(al_equal(xaFncapTargMaskWork([ta], info, globs, stypes, 0n), 0n))) ||
        (al_truthy(xaFncapTargsHasPolyOrUnkP([ta], funs, info, globs)) &&
          (al_truthy(cont) || (xaFncapTargRepubP(ta, encl, funs, info, globs, stypes) === null)))))) {
      return true;
    } else {
      return xaFncapTargsContEeP(tail(targs), encl, funs, info, globs, stypes);
    }
  }
}

/**
 * True when a polymorphic typed-effect argument `ta` carries only effect variables (a parameter's own `!e`, or
 * those a lambda calls through) that the enclosing function `encl` publishes in its declared return type, as
 * `(acr-child-spec id start)` does passing `start` on to `make-ChildSpec`. The callable then leaves `encl` only
 * with a value whose type names those variables, so every caller instantiating them with an effectful callable
 * is itself marked by `xa-fncap-targs-cont-ee-p`, the same rule that lets `encl` return such a value at all.
 */
export function xaFncapTargRepubP(ta: unknown, encl: unknown, funs: unknown, info: unknown, globs: unknown, stypes: unknown): unknown {
  const kind = nth(3n, ta);
  const aval = nth(4n, ta);
  const evs = (al_eq(kind, sym("peff")) ? nth(2n, aval) : ((al_eq(kind, sym("lamrec")) &&
    (xaFncapTargsHasPolyOrUnkP(nth(9n, aval), funs, info, globs) === null)) ? nth(10n, aval) : null));
  const ghit = (((encl === null) || (stypes === null)) ? null : xaSbGetVal((" ?gfn:" + encl), stypes));
  return (
    al_bool((!(evs === null))) &&
    (
      al_bool((!(ghit === null))) &&
      al_bool((xaGtypEvarsMinus(evs, xaFncapRawtEvars([tail(ghit)], null), null) === null))
    )
  );
}

/**
 * True when `callee`'s declared return type mentions one of the effect variables `evs` that a typed-effect
 * parameter of it carries, so a callable passed at that parameter may be returned or built into the result.
 */
export function xaFncapRetPubsEvarsP(callee: unknown, evs: unknown, stypes: unknown): unknown {
  if (((evs === null) || (stypes === null))) {
    return null;
  } else {
    const ghit = xaSbGetVal((" ?gfn:" + callee), stypes);
    return ((!(ghit === null)) ? xaFncapAnyInListP(evs, xaFncapRawtEvars([tail(ghit)], null)) : null);
  }
}

/** Module-wide `xa-fncap-targs-cont-ee-p` sweep across every analyzed function record. */
export function xaFncapAnyContEeP(names: unknown, funs: unknown, info: unknown, globs: unknown, stypes: unknown): unknown {
  if ((names === null)) {
    return null;
  } else {
    const rec = xaSbGetVal(head(names), info);
    if (((!(rec === null)) &&
      al_truthy(xaFncapTargsContEeP(nth(10n, rec), head(names), funs, info, globs, stypes)))) {
      return true;
    } else {
      return xaFncapAnyContEeP(tail(names), funs, info, globs, stypes);
    }
  }
}

/** Runs one inter-procedural capability propagation sweep across functions with dependencies or polymorphic effect calls. */
export function xaFncapFpStep(names: unknown, fncaps: unknown, info: unknown, globs: unknown, stypes: unknown, changed: unknown): unknown {
  if ((names === null)) {
    return cons(changed, info);
  } else {
    const fn = head(names);
    const rec = xaSbGetVal(fn, info);
    if ((rec === null)) {
      return xaFncapFpStep(tail(names), fncaps, info, globs, stypes, changed);
    } else {
      const ocaps = nth(0n, rec);
      const ncaps0 = xaFncapMergeDeps(nth(2n, rec), info, globs, ocaps);
      const ncaps = xaFncapMergeTargs(nth(10n, rec), fncaps, info, globs, stypes, ncaps0);
      if ((!(al_equal(ncaps, ocaps)))) {
        const nrec = [
          ncaps,
          nth(1n, rec),
          nth(2n, rec),
          nth(3n, rec),
          nth(4n, rec),
          nth(5n, rec),
          nth(6n, rec),
          nth(7n, rec),
          nth(8n, rec),
          nth(9n, rec),
          nth(10n, rec)
        ];
        return xaFncapFpStep(tail(names), fncaps, xaSbPut(fn, nrec, info), globs, stypes, true);
      } else {
        return xaFncapFpStep(tail(names), fncaps, info, globs, stypes, changed);
      }
    }
  }
}

/** Iterates `xa-fncap-fp-step` to a least fixpoint computing transitive capability masks across the call graph. */
export function xaFncapFpLoop(names: unknown, fncaps: unknown, info: unknown, globs: unknown, stypes: unknown): unknown {
  if ((names === null)) {
    return info;
  } else {
    const st = xaFncapFpStep(names, fncaps, info, globs, stypes, null);
    if (al_truthy(head(st))) {
      return xaFncapFpLoop(names, fncaps, tail(st), globs, stypes);
    } else {
      return tail(st);
    }
  }
}

/** Verifies every capability declared on a function (other than `!dyn`) is permitted by the module's `--caps` allowlist. */
export function xaFncapChkDeclAllowed(fn: unknown, dcaps: unknown, allowed: unknown): unknown {
  if ((dcaps === null)) {
    return true;
  } else {
    const dc = head(dcaps);
    if ((al_equal(dc, "dyn") || al_truthy(xaCapAllowedP(dc, allowed)))) {
      return xaFncapChkDeclAllowed(fn, tail(dcaps), allowed);
    } else {
      throw new Error(("Capability error in " + (fn + (": declared !" + (dc + " not allowed by module --caps")))));
    }
  }
}

/** Verifies every transitively required capability is declared on the function (enforcing pure-by-default semantics). */
export function xaFncapChkInfCaps(fn: unknown, icaps: unknown, deffcaps: unknown, hasdecl: unknown, rawstr: unknown): unknown {
  if ((icaps === null)) {
    return true;
  } else {
    const ic = head(icaps);
    if (al_truthy(xaCapAllowedP(ic, deffcaps))) {
      return xaFncapChkInfCaps(fn, tail(icaps), deffcaps, hasdecl, rawstr);
    } else if (al_truthy(hasdecl)) {
      throw new Error(("Capability error in " + (fn + (": requires !" + (ic + (" not in " + rawstr))))));
    } else {
      throw new Error(("Capability error in " + (fn + (": requires !" + (ic + (" (functions are pure by default; annotate !" + (ic + " if intended)")))))));
    }
  }
}

/** Looks up a function's transitive capability bitmask from local `info` or external `.xao2` `globs`. */
export function xaFncapFnMask(nm: unknown, info: unknown, globs: unknown): unknown {
  const irec = xaSbGetVal(nm, info);
  if ((!(irec === null))) {
    return nth(0n, irec);
  } else {
    const xhit = xaFncapExtLookup(nm, globs);
    if ((xhit === null)) {
      return 0n;
    } else {
      return tail(xhit);
    }
  }
}

/**
 * Checks whether a function is an external declaration with no `.xao2` capability summary (treated as
 * potentially effectful).
 */
export function xaFncapUnknownExtP(nm: unknown, funs: unknown, info: unknown, globs: unknown): unknown {
  return (
    (xaSbHasP(nm, info) === null)
      ? (
        (xaFncapExtLookup(nm, globs) === null)
          ? (() => {
            const frec = xaSbGetVal(nm, funs);
            return (al_bool((!(frec === null))) && al_bool((nth(3n, frec) === null)));
          })()
          : null
      )
      : null
  );
}

/** Tests whether a local or external function carries the `!dyn` dynamic-effect permission. */
export function xaFncapFnHasdynP(nm: unknown, fncaps: unknown, info: unknown, globs: unknown): unknown {
  const irec = xaSbGetVal(nm, info);
  if ((!(irec === null))) {
    if ((!(al_equal((nth(0n, irec) & 256n), 0n)))) {
      return true;
    } else {
      const chit = xaSbGet(nm, fncaps);
      if (((chit === null) || (tail(chit) === null))) {
        return null;
      } else {
        return head(xaFncapSplitDyn(head(tail(chit)), null, null));
      }
    }
  } else {
    const xhit = xaFncapExtLookup(nm, globs);
    if ((xhit === null)) {
      return null;
    } else {
      return al_bool((!(al_equal((tail(xhit) & 256n), 0n))));
    }
  }
}

/**
 * Enforces that every user function passed as a parallel worker
 * (`pmap`/`pmap-vec`/`pfold`/`par-let`/`future`) is strictly pure.
 */
export function xaFncapCheckPmapfns(fn: unknown, pmapfns: unknown, funs: unknown, info: unknown, globs: unknown): unknown {
  if ((pmapfns === null)) {
    return true;
  } else {
    const pfn = head(pmapfns);
    if (((!(al_equal(xaFncapFnMask(pfn, info, globs), 0n))) ||
      al_truthy(xaFncapUnknownExtP(pfn, funs, info, globs)))) {
      throw new Error(("Capability error in " + (fn + (": pmap target " + (pfn + " must be pure")))));
    } else {
      return xaFncapCheckPmapfns(fn, tail(pmapfns), funs, info, globs);
    }
  }
}

/** Tests whether any dependency of a lambda is effectful, unknown-extern, or (when `chk-dyn`) carries `!dyn`. */
export function xaFncapAnyDepEffP(deps: unknown, funs: unknown, info: unknown, globs: unknown, chkDyn: unknown, fncaps: unknown): unknown {
  if ((deps === null)) {
    return null;
  } else {
    const d = head(deps);
    if (((!(al_equal(xaFncapFnMask(d, info, globs), 0n))) ||
      al_truthy(xaFncapUnknownExtP(d, funs, info, globs)) ||
      (al_truthy(chkDyn) && al_truthy(xaFncapFnHasdynP(d, fncaps, info, globs))))) {
      return true;
    } else {
      return xaFncapAnyDepEffP(tail(deps), funs, info, globs, chkDyn, fncaps);
    }
  }
}

/**
 * Explicit-worklist predicate testing whether any typed-effect arg inside an escaping or worker lambda
 * invokes a polymorphic effect var or passes an unknown external function (excluding plain `'dyn` indirection,
 * which already sets `ind` and is enforced by pass 2 and `xa-fncap-check-pmap-ind`).
 */
export function xaFncapTargsHasPolyOrUnkP(stk: unknown, funs: unknown, info: unknown, globs: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const ta = head(stk);
    const rem = tail(stk);
    const kind = nth(3n, ta);
    const aval = nth(4n, ta);
    if ((al_eq(kind, sym("peff")) && (!(nth(2n, aval) === null)))) {
      return true;
    } else if ((al_eq(kind, sym("fn")) && al_truthy(xaFncapUnknownExtP(aval, funs, info, globs)))) {
      return true;
    } else if (al_eq(kind, sym("lamrec"))) {
      if ((!(nth(10n, aval) === null))) {
        return true;
      } else {
        return xaFncapTargsHasPolyOrUnkP(xaAppendFast(nth(9n, aval), rem), funs, info, globs);
      }
    } else {
      return xaFncapTargsHasPolyOrUnkP(rem, funs, info, globs);
    }
  }
}

/**
 * Decides whether a lambda record can perform or escape any side effect (directly or via callees,
 * polymorphic effect vars, nested typed-effect calls, or nested escapes). A dyn pack's thunks do not make the
 * lambda effectful (packing is a pure allocation), though an effectful one still marks the module's escape flag
 * in `xa-fncap-check-elams`.
 */
export function xaFncapLamEffP(lam: unknown, funs: unknown, info: unknown, globs: unknown, fncaps: unknown, stypes: unknown): unknown {
  return (
    (!(al_equal(nth(0n, lam), 0n)))
      ? true
      : al_or(
        nth(2n, lam),
        () => (
          (!(nth(7n, lam) === null))
            ? true
            : (
              (!(xaNthSafe(10n, lam) === null))
                ? true
                : (
                  (!(al_equal(xaFncapTargMaskWork(nth(9n, lam), info, globs, stypes, 0n), 0n)))
                    ? true
                    : al_or(
                      xaFncapTargsHasPolyOrUnkP(nth(9n, lam), funs, info, globs),
                      () => al_or(
                        xaFncapAnyDepEffP(nth(3n, lam), funs, info, globs, true, fncaps),
                        () => al_or(
                          xaFncapAnyDepEffP(xaTrdynDropThunks(nth(4n, lam), null), funs, info, globs, true, fncaps),
                          () => xaFncapAnyDepEffP(nth(5n, lam), funs, info, globs, true, fncaps)
                        )
                      )
                    )
                )
            )
        )
      )
  );
}

/** Enforces that every inline parallel-worker lambda is strictly pure. */
export function xaFncapCheckPelams(fn: unknown, pelams: unknown, funs: unknown, info: unknown, globs: unknown, fncaps: unknown, stypes: unknown): unknown {
  if ((pelams === null)) {
    return true;
  } else if (al_truthy(xaFncapLamEffP(head(pelams), funs, info, globs, fncaps, stypes))) {
    throw new Error(("Capability error in " + (fn + ": pmap worker function must be pure")));
  } else {
    return xaFncapCheckPelams(fn, tail(pelams), funs, info, globs, fncaps, stypes);
  }
}

/**
 * Describes an escaping first-class value in the `!dyn` diagnostic: an effect-carrying parameter or
 * binding recorded by `xa-fncap-st-escpv` reads as one (a struct field carrying both `!e` and a concrete
 * effect is not a builtin), every other entry is an effectful builtin.
 */
export function xaFncapEscWhat(nm: unknown): unknown {
  if (((al_len(nm) > 5n) && al_equal(al_sub(nm, 0n, 5n), " ?pv "))) {
    return ("effect-carrying value " + al_sub(nm, 5n, al_len(nm)));
  } else {
    return ("effectful builtin " + nm);
  }
}

/**
 * Enforces that effectful builtins cannot escape as first-class values from non-`!dyn` functions and tracks
 * module-wide `has-ee`.
 */
export function xaFncapCheckEscbis(fn: unknown, hasdyn: unknown, istop: unknown, escbis: unknown, hasEe: unknown): unknown {
  if ((escbis === null)) {
    return hasEe;
  } else if (((istop === null) && (hasdyn === null))) {
    throw new Error(("Capability error in " + (fn + (": " + (xaFncapEscWhat(head(escbis)) + " cannot escape as first-class value without !dyn")))));
  } else {
    return true;
  }
}

/**
 * Enforces that effectful user functions cannot escape as first-class values from non-`!dyn` functions and
 * updates `has-ee`.
 */
export function xaFncapCheckEscfns(fn: unknown, hasdyn: unknown, istop: unknown, escfns: unknown, funs: unknown, info: unknown, globs: unknown, hasEe: unknown): unknown {
  if ((escfns === null)) {
    return hasEe;
  } else {
    const efn = head(escfns);
    if (((!(al_equal(xaFncapFnMask(efn, info, globs), 0n))) ||
      al_truthy(xaFncapUnknownExtP(efn, funs, info, globs)))) {
      if (((istop === null) && (hasdyn === null) && (xaTrdynThunkFnP(efn) === null))) {
        throw new Error(("Capability error in " + (fn + (": effectful function " + (efn + " cannot escape as first-class value without !dyn")))));
      } else {
        return xaFncapCheckEscfns(fn, hasdyn, istop, tail(escfns), funs, info, globs, true);
      }
    } else {
      return xaFncapCheckEscfns(fn, hasdyn, istop, tail(escfns), funs, info, globs, hasEe);
    }
  }
}

/** Enforces that effectful closures cannot escape as first-class values from non-`!dyn` functions and updates `has-ee`. */
export function xaFncapCheckElams(fn: unknown, hasdyn: unknown, istop: unknown, elams: unknown, funs: unknown, info: unknown, globs: unknown, fncaps: unknown, stypes: unknown, hasEe: unknown): unknown {
  if ((elams === null)) {
    return hasEe;
  } else if (al_truthy(xaFncapLamEffP(head(elams), funs, info, globs, fncaps, stypes))) {
    if (((istop === null) && (hasdyn === null))) {
      throw new Error(("Capability error in " + (fn + ": effectful closure cannot escape as first-class value without !dyn")));
    } else {
      return xaFncapCheckElams(fn, hasdyn, istop, tail(elams), funs, info, globs, fncaps, stypes, true);
    }
  } else {
    return xaFncapCheckElams(fn, hasdyn, istop, tail(elams), funs, info, globs, fncaps, stypes, (
      al_truthy(hasEe)
        ? hasEe
        : xaFncapAnyDepEffP(xaTrdynKeepThunks(nth(4n, head(elams)), null), funs, info, globs, true, fncaps)
    ));
  }
}

/**
 * Checks whether any external `.xao2` dependency carries `!dyn` (bit 256), propagating `has-ee` across
 * compilation units.
 */
export function xaFncapDepsExtDyneffP(deps: unknown, info: unknown, globs: unknown): unknown {
  if ((deps === null)) {
    return null;
  } else {
    const d = head(deps);
    if ((xaSbHasP(d, info) === null)) {
      const xhit = xaFncapExtLookup(d, globs);
      if (((!(xhit === null)) && numberp(tail(xhit)) && (!(al_equal((tail(xhit) & 256n), 0n))))) {
        return true;
      } else {
        return xaFncapDepsExtDyneffP(tail(deps), info, globs);
      }
    } else {
      return xaFncapDepsExtDyneffP(tail(deps), info, globs);
    }
  }
}

/**
 * Pass 1 of capability enforcement: checks declared caps, typed-effect call-site bounds, parallel-worker purity,
 * effectful escapes, and records ` ?xf <fn>` masks.
 */
export function xaFncapPass1Loop(names: unknown, fncaps: unknown, funs: unknown, info: unknown, globs: unknown, stypes: unknown, checkModP: unknown, allowedMod: unknown, hasModcaps: unknown, hasEe: unknown): unknown {
  if ((names === null)) {
    return cons(hasEe, globs);
  } else {
    const fn = head(names);
    const rec = xaSbGetVal(fn, info);
    if ((rec === null)) {
      return xaFncapPass1Loop(tail(names), fncaps, funs, info, globs, stypes, checkModP, allowedMod, hasModcaps, hasEe);
    } else {
      const chit = xaSbGet(fn, fncaps);
      const cspec = (((chit === null) || (tail(chit) === null)) ? null : tail(chit));
      const hasdecl = al_bool((!(cspec === null)));
      const dcaps = (al_truthy(hasdecl) ? head(cspec) : null);
      const rawstr = (al_truthy(hasdecl) ? tail(cspec) : "");
      const hasdyn = xaStrInListP("dyn", dcaps);
      const efdecl = (
        ((stypes === null) || (xaSbHasP(" ?has_fneffdecl", stypes) === null))
          ? null
          : xaSbGetVal((" ?fneffdecl:" + fn), stypes)
      );
      const efset = ((efdecl === null) ? null : xaStrListToAvl(efdecl, null));
      const _mck = (
        (al_truthy(checkModP) && al_truthy(hasModcaps))
          ? xaFncapChkDeclAllowed(fn, dcaps, allowedMod)
          : true
      );
      const _tck = xaFncapCheckTargsLoop(fn, efset, nth(10n, rec), funs, fncaps, info, globs, stypes);
      const _pfk = xaFncapCheckPmapfns(fn, nth(6n, rec), funs, info, globs);
      const _plk = xaFncapCheckPelams(fn, nth(7n, rec), funs, info, globs, fncaps, stypes);
      const ee1 = xaFncapCheckEscbis(fn, hasdyn, null, nth(8n, rec), hasEe);
      const ee2 = xaFncapCheckEscfns(fn, hasdyn, null, nth(4n, rec), funs, info, globs, ee1);
      const ee3 = xaFncapCheckElams(fn, hasdyn, null, nth(5n, rec), funs, info, globs, fncaps, stypes, ee2);
      const imask = nth(0n, rec);
      const _cck = (
        al_equal(imask, 0n)
          ? true
          : xaFncapChkInfCaps(fn, xaMaskToCaps(imask), dcaps, hasdecl, rawstr)
      );
      const ee4 = (
        al_truthy(ee3)
          ? ee3
          : al_or(
            xaFncapTargsDynEeP(nth(10n, rec), funs, fncaps, info, globs, stypes),
            () => xaFncapDepsExtDyneffP(nth(2n, rec), info, globs)
          )
      );
      const dmask = xaCapsToMask(dcaps);
      const globs1 = xaSbPut(
        (" ?xd " + stringDowncase(fn)),
        dmask,
        xaSbPut((" ?xf " + stringDowncase(fn)), imask, globs)
      );
      return xaFncapPass1Loop(tail(names), fncaps, funs, info, globs1, stypes, checkModP, allowedMod, hasModcaps, ee4);
    }
  }
}

/**
 * Checks whether any parallel-worker lambda performs an indirect/dynamic closure call, directly or through a callee
 * it calls (`xa-fncap-deps-poly-or-ind-p`).
 */
export function xaFncapPelamsIndP(pelams: unknown, info: unknown, stypes: unknown): unknown {
  if ((pelams === null)) {
    return null;
  } else if (al_truthy(nth(1n, head(pelams)))) {
    return true;
  } else if (al_truthy(xaFncapDepsPolyOrIndP(nth(3n, head(pelams)), info, stypes))) {
    return true;
  } else {
    return xaFncapPelamsIndP(tail(pelams), info, stypes);
  }
}

/**
 * True when one of the direct callees `deps` of a parallel worker is effect-polymorphic (` ?fneffdecl:`), so its
 * effect at the call depends on arguments this pass cannot see (`(dispatch r x)` on an `(Router !io)`), or makes an
 * effect-tracked dynamic call of its own (`ind` = `'tracked`), whose callback the type checker charges only to that
 * callee's caller. Once effectful closures escape, either can run one inside the worker, which must stay pure. A
 * callee with an untracked dynamic call is left to pass 2, which requires `!dyn` of it (and so purity checks reject it).
 */
export function xaFncapDepsPolyOrIndP(deps: unknown, info: unknown, stypes: unknown): unknown {
  if ((deps === null)) {
    return null;
  } else if (al_truthy(xaFncapDepPolyOrIndP(head(deps), info, stypes))) {
    return true;
  } else {
    return xaFncapDepsPolyOrIndP(tail(deps), info, stypes);
  }
}

/** One callee of `xa-fncap-deps-poly-or-ind-p`. */
export function xaFncapDepPolyOrIndP(d: unknown, info: unknown, stypes: unknown): unknown {
  const irec = xaSbGetVal(d, info);
  return (
    (al_bool((!(irec === null))) && al_eq(nth(1n, irec), sym("tracked"))) ||
    (
      al_bool((!(stypes === null))) &&
      al_bool((!(xaSbGetVal((" ?fneffdecl:" + d), stypes) === null)))
    )
  );
}

/**
 * Checks whether any parallel-worker target function performs an indirect/dynamic or effect-polymorphic call, itself
 * or through a direct callee (`xa-fncap-deps-poly-or-ind-p`); a worker with effect-typed callback parameters counts
 * too, since its arguments (list elements, fold accumulators) are unchecked.
 */
export function xaFncapPmapfnsIndP(pmapfns: unknown, info: unknown, stypes: unknown): unknown {
  if ((pmapfns === null)) {
    return null;
  } else {
    const pfn = head(pmapfns);
    const irec = xaSbGetVal(pfn, info);
    if ((((!(irec === null)) && al_truthy(nth(1n, irec))) ||
      ((!(irec === null)) && al_truthy(xaFncapDepsPolyOrIndP(nth(2n, irec), info, stypes))) ||
      ((!(stypes === null)) && (!(xaSbGetVal((" ?fneffdecl:" + pfn), stypes) === null))) ||
      (!(xaFncapCalleeEffParams(pfn, stypes) === null)))) {
      return true;
    } else {
      return xaFncapPmapfnsIndP(tail(pmapfns), info, stypes);
    }
  }
}

/** Rejects dynamic closure calls inside parallel workers whenever the module has escaping effectful closures (`has-ee`). */
export function xaFncapCheckPmapInd(fn: unknown, pmapfns: unknown, pelams: unknown, info: unknown, stypes: unknown, hasEe: unknown, hasPi: unknown): unknown {
  if (((pmapfns === null) && (pelams === null))) {
    return hasPi;
  } else {
    const lInd = xaFncapPelamsIndP(pelams, info, stypes);
    const fInd = xaFncapPmapfnsIndP(pmapfns, info, stypes);
    if ((al_truthy(lInd) && al_truthy(hasEe))) {
      throw new Error("Capability error: pmap worker lambda cannot perform dynamic closure call when module has escaping effectful closures");
    } else if ((al_truthy(fInd) && al_truthy(hasEe))) {
      throw new Error(("Capability error in " + (fn + ": pmap target cannot perform dynamic closure call when module has escaping effectful closures")));
    } else {
      return (al_truthy(hasPi) ? hasPi : (al_truthy(lInd) ? lInd : fInd));
    }
  }
}

/** Maps each parameter symbol of a function to its 0-based positional index (keyed by name string) in an AVL table. */
export function xaFncapParamIdxMap(pnames: unknown, idx: unknown, acc: unknown): unknown {
  if ((pnames === null)) {
    return acc;
  } else {
    return xaFncapParamIdxMap(tail(pnames), (idx + 1n), xaAvlPut(al_str(head(pnames)), idx, acc));
  }
}

/** Checks whether an integer parameter index is already recorded in `xs`. */
export function xaFncapIntInListP(x: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(x, head(xs))) {
    return true;
  } else {
    return xaFncapIntInListP(x, tail(xs));
  }
}

/**
 * Walks a function body to verify all dynamic calls target unshadowed parameters of the function directly,
 * returning the list of invoked parameter indices or `'bad` if any other indirect call occurs.
 */
export function xaFncapParamIndLoop(stk: unknown, pmap: unknown, pset: unknown, funs: unknown, info: unknown, globs: unknown, stypes: unknown, pidxs: unknown): unknown {
  if ((stk === null)) {
    return pidxs;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const expr = head(it);
    const sh = tail(it);
    if ((pairp(expr) === null)) {
      return xaFncapParamIndLoop(rem, pmap, pset, funs, info, globs, stypes, pidxs);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return sym("bad");
      } else {
        switch (hd) {
          case sym("quote"):
          {
            return xaFncapParamIndLoop(rem, pmap, pset, funs, info, globs, stypes, pidxs);
          }
          case sym("let"):
          {
            if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
              return xaFncapParamIndLoop(rem, pmap, pset, funs, info, globs, stypes, pidxs);
            } else {
              const bnds = head(args);
              const s1 = xaFncapPushLetRhss(bnds, sh, rem);
              const nsh = xaSymSetAddList(xaO2LetBndNames(bnds, null), sh);
              return xaFncapParamIndLoop(xaPushExprsWith(nsh, s1, tail(args)), pmap, pset, funs, info, globs, stypes, pidxs);
            }
          }
          case sym("let*"):
          {
            if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
              return xaFncapParamIndLoop(rem, pmap, pset, funs, info, globs, stypes, pidxs);
            } else {
              const lr = xaFncapPushLetstar(head(args), sh, rem);
              return xaFncapParamIndLoop(xaPushExprsWith(head(lr), tail(lr), tail(args)), pmap, pset, funs, info, globs, stypes, pidxs);
            }
          }
          case sym("mv-let"):
          case sym("bind"):
          {
            if (((pairp(args) === null) || (pairp(tail(args)) === null) || (pairp(tail(tail(args))) === null))) {
              return xaFncapParamIndLoop(rem, pmap, pset, funs, info, globs, stypes, pidxs);
            } else {
              const nsh = xaSymSetAddList(xaPureParamNames(head(args), null), sh);
              const s1 = cons(cons(nth(1n, args), sh), xaPushExprsWith(nsh, rem, tail(tail(args))));
              return xaFncapParamIndLoop(s1, pmap, pset, funs, info, globs, stypes, pidxs);
            }
          }
          case sym("lambda"):
          {
            if ((pairp(args) === null)) {
              return xaFncapParamIndLoop(rem, pmap, pset, funs, info, globs, stypes, pidxs);
            } else {
              const lh = xaParseLambdaHdr(args);
              const allb = xaSymSetAddList(nth(1n, lh), xaSymSetAddList(pset, sh));
              const lr = xaFncapAnalyzeLamWork([[allb, nth(4n, lh)]], funs, 0n, null, null, null, null, null, null, null, 0n, null, null, null, [stypes, "", null]);
              if ((al_truthy(nth(1n, lr)) || al_truthy(xaFncapHasUnknownExtP(nth(3n, lr), funs, globs)))) {
                return sym("bad");
              } else {
                return xaFncapParamIndLoop(rem, pmap, pset, funs, info, globs, stypes, pidxs);
              }
            }
          }
          case sym("cond"):
          {
            return xaFncapParamIndLoop(xaFncapPushCond(args, sh, rem), pmap, pset, funs, info, globs, stypes, pidxs);
          }
          case sym("case"):
          {
            if ((pairp(args) === null)) {
              return xaFncapParamIndLoop(rem, pmap, pset, funs, info, globs, stypes, pidxs);
            } else {
              return xaFncapParamIndLoop(cons(cons(head(args), sh), xaFncapPushCase(tail(args), sh, rem)), pmap, pset, funs, info, globs, stypes, pidxs);
            }
          }
          case sym("if"):
          case sym("and"):
          case sym("or"):
          case sym("progn"):
          case sym("catch-return"):
          case sym("return-val"):
          case sym("values"):
          case sym("with-arena"):
          {
            return xaFncapParamIndLoop(xaPushExprsWith(sh, rem, args), pmap, pset, funs, info, globs, stypes, pidxs);
          }
          default:
          {
            const hn = al_str(hd);
            if (al_equal(hn, "__xa_vec_lit")) {
              return xaFncapParamIndLoop(rem, pmap, pset, funs, info, globs, stypes, pidxs);
            } else if ((al_equal(hn, "__xa_setq") || al_equal(hn, "__xa_uniq"))) {
              const s1 = (pairp(tail(args)) ? cons(cons(nth(1n, args), sh), rem) : rem);
              return xaFncapParamIndLoop(s1, pmap, pset, funs, info, globs, stypes, pidxs);
            } else if (al_equal(hn, "__xa_while")) {
              return xaFncapParamIndLoop(xaPushExprsWith(sh, rem, args), pmap, pset, funs, info, globs, stypes, pidxs);
            } else if (al_truthy(xaSbHasP(hn, sh))) {
              return sym("bad");
            } else if ((!(xaAvlGet(hn, pmap) === null))) {
              const pidx = tail(xaAvlGet(hn, pmap));
              const np = (al_truthy(xaFncapIntInListP(pidx, pidxs)) ? pidxs : cons(pidx, pidxs));
              return xaFncapParamIndLoop(xaPushExprsWith(sh, rem, args), pmap, pset, funs, info, globs, stypes, np);
            } else if ((!(xaSbGetVal(hn, funs) === null))) {
              const frec = xaSbGetVal(hn, funs);
              if (((xaListLen(args) === nth(1n, frec)) &&
                (xaFncapUnknownExtP(hn, funs, info, globs) === null) &&
                (xaFncapCalleeEffParams(hn, stypes) === null) &&
                ((stypes === null) || (xaSbGetVal((" ?fneffdecl:" + hn), stypes) === null)))) {
                return xaFncapParamIndLoop(xaPushExprsWith(sh, rem, args), pmap, pset, funs, info, globs, stypes, pidxs);
              } else {
                return sym("bad");
              }
            } else {
              const hk = xaFncapHoKind(hn);
              if ((hk === null)) {
                return xaFncapParamIndLoop(xaPushExprsWith(sh, rem, args), pmap, pset, funs, info, globs, stypes, pidxs);
              } else if (al_equal(hk, 3n)) {
                if ((pairp(args) === null)) {
                  return sym("bad");
                } else {
                  const t0 = head(args);
                  const s1 = xaPushExprsWith(sh, rem, tail(args));
                  if ((symbolp(t0) && (xaSbHasP(al_str(t0), sh) === null))) {
                    const tn = al_str(t0);
                    const ph = xaAvlGet(tn, pmap);
                    if ((!(ph === null))) {
                      const pidx = tail(ph);
                      const np = (al_truthy(xaFncapIntInListP(pidx, pidxs)) ? pidxs : cons(pidx, pidxs));
                      return xaFncapParamIndLoop(s1, pmap, pset, funs, info, globs, stypes, np);
                    } else if ((al_truthy(xaSbHasP(tn, funs)) &&
                      (xaFncapUnknownExtP(tn, funs, info, globs) === null) &&
                      ((stypes === null) || (xaSbGetVal((" ?fneffdecl:" + tn), stypes) === null)))) {
                      return xaFncapParamIndLoop(s1, pmap, pset, funs, info, globs, stypes, pidxs);
                    } else if (((!(xaBuiltinInfo(xaBiName(tn)) === null)) &&
                      (xaFncapHoKind(tn) === null) &&
                      (xaExternCP(tn, stypes) === null))) {
                      return xaFncapParamIndLoop(s1, pmap, pset, funs, info, globs, stypes, pidxs);
                    } else {
                      return sym("bad");
                    }
                  } else if (al_truthy(xaFncapIsInlineLamP(t0))) {
                    const lh = xaParseLambdaHdr(tail(t0));
                    const nsh = xaSymSetAddList(nth(1n, lh), sh);
                    return xaFncapParamIndLoop(xaPushExprsWith(nsh, s1, nth(4n, lh)), pmap, pset, funs, info, globs, stypes, pidxs);
                  } else {
                    return sym("bad");
                  }
                }
              } else if ((al_equal(hk, 0n) || al_equal(hk, 1n))) {
                if ((pairp(args) === null)) {
                  return sym("bad");
                } else {
                  const t0 = head(args);
                  const s1 = xaPushExprsWith(sh, rem, tail(args));
                  if (al_truthy(xaFncapIsInlineLamP(t0))) {
                    const lh = xaParseLambdaHdr(tail(t0));
                    const nsh = xaSymSetAddList(nth(1n, lh), sh);
                    return xaFncapParamIndLoop(xaPushExprsWith(nsh, s1, nth(4n, lh)), pmap, pset, funs, info, globs, stypes, pidxs);
                  } else if ((symbolp(t0) &&
                    (xaSbHasP(al_str(t0), sh) === null) &&
                    al_truthy(xaSbHasP(al_str(t0), funs)) &&
                    (xaFncapUnknownExtP(al_str(t0), funs, info, globs) === null) &&
                    ((stypes === null) || (xaSbGetVal((" ?fneffdecl:" + al_str(t0)), stypes) === null)))) {
                    return xaFncapParamIndLoop(s1, pmap, pset, funs, info, globs, stypes, pidxs);
                  } else {
                    return sym("bad");
                  }
                }
              } else {
                return xaFncapParamIndLoop(xaPushExprsWith(sh, rem, args), pmap, pset, funs, info, globs, stypes, pidxs);
              }
            }
          }
        }
      }
    }
  }
}

