// [Alien pure view (ts) | 156 fns, 0 structs | 0 effectful]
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Lookup integer key `k` in peephole alist `al`, returning its cdr or nil. */
export function xaBeX64PeepAlGet(k: unknown, al: unknown): unknown {
  if ((al === null)) {
    return null;
  } else if ((head(head(al)) === k)) {
    return tail(head(al));
  } else {
    return xaBeX64PeepAlGet(k, tail(al));
  }
}

/** Return true if GPR `r` appears as destination or source in register-copy alist `al`. */
export function xaBeX64PeepAlHasCopyP(r: unknown, al: unknown): unknown {
  if ((al === null)) {
    return null;
  } else if (((head(head(al)) === r) || (tail(head(al)) === r))) {
    return true;
  } else {
    return xaBeX64PeepAlHasCopyP(r, tail(al));
  }
}

/** Tail-recursively remove GPR `r` from copy alist `al`, relinking any remaining peers `(p2 . r)` to the first peer `p1`. */
export function xaBeX64PeepAlDelCopyLoop(r: unknown, al: unknown, peer: unknown, acc: unknown): unknown {
  if ((al === null)) {
    return acc;
  } else {
    const p = head(al);
    if (((head(p) === r) || (tail(p) === r))) {
      const other = ((head(p) === r) ? tail(p) : head(p));
      if ((other === r)) {
        return xaBeX64PeepAlDelCopyLoop(r, tail(al), peer, acc);
      } else if ((peer < 0n)) {
        return xaBeX64PeepAlDelCopyLoop(r, tail(al), other, acc);
      } else if ((other === peer)) {
        return xaBeX64PeepAlDelCopyLoop(r, tail(al), peer, acc);
      } else {
        return xaBeX64PeepAlDelCopyLoop(r, tail(al), peer, cons(cons(other, peer), acc));
      }
    } else {
      return xaBeX64PeepAlDelCopyLoop(r, tail(al), peer, cons(p, acc));
    }
  }
}

/** Remove all register-copy cache entries involving GPR `r` (zero-alloc when absent), preserving transitive peer links. */
export function xaBeX64PeepAlDelCopy(r: unknown, al: unknown, acc: unknown): unknown {
  if (((acc === null) && (!(al_truthy(xaBeX64PeepAlHasCopyP(r, al)))))) {
    return al;
  } else {
    return xaBeX64PeepAlDelCopyLoop(r, al, -1n, acc);
  }
}

/** Return true if GPR `r` appears as result or input in cached `and`-mask alist `al`. */
export function xaBeX64PeepAlHasAndP(r: unknown, al: unknown): unknown {
  if ((al === null)) {
    return null;
  } else if (((head(head(al)) === r) || (head(tail(head(al))) === r))) {
    return true;
  } else {
    return xaBeX64PeepAlHasAndP(r, tail(al));
  }
}

/** Tail-recursively filter cached `and`-mask facts involving GPR `r`. */
export function xaBeX64PeepAlDelAndLoop(r: unknown, al: unknown, acc: unknown): unknown {
  if ((al === null)) {
    return acc;
  } else {
    const p = head(al);
    return xaBeX64PeepAlDelAndLoop(r, tail(al), (((head(p) === r) || (head(tail(p)) === r)) ? acc : cons(p, acc)));
  }
}

/** Remove all cached `and`-mask facts involving GPR `r` (zero-alloc when absent). */
export function xaBeX64PeepAlDelAnd(r: unknown, al: unknown, acc: unknown): unknown {
  if (((acc === null) && (!(al_truthy(xaBeX64PeepAlHasAndP(r, al)))))) {
    return al;
  } else {
    return xaBeX64PeepAlDelAndLoop(r, al, acc);
  }
}

/** Return true if any stack-slot cache entry currently maps to GPR `r`. */
export function xaBeX64PeepAlHasSlotRegP(r: unknown, al: unknown): unknown {
  if ((al === null)) {
    return null;
  } else if ((tail(head(al)) === r)) {
    return true;
  } else {
    return xaBeX64PeepAlHasSlotRegP(r, tail(al));
  }
}

/** Tail-recursively filter stack-slot cache entries whose cached value resides in GPR `r`. */
export function xaBeX64PeepAlDelSlotRegLoop(r: unknown, al: unknown, acc: unknown): unknown {
  if ((al === null)) {
    return acc;
  } else {
    const p = head(al);
    return xaBeX64PeepAlDelSlotRegLoop(r, tail(al), ((tail(p) === r) ? acc : cons(p, acc)));
  }
}

/** Find another live GPR aliased to `r` in copy alist `cm`, or -1. */
// local
function xaBeX64PeepCopyPeer(r: unknown, cm: unknown): unknown {
  if ((cm === null)) {
    return -1n;
  } else if ((head(head(cm)) === r)) {
    return tail(head(cm));
  } else if ((tail(head(cm)) === r)) {
    return head(head(cm));
  } else {
    return xaBeX64PeepCopyPeer(r, tail(cm));
  }
}

/** Rewrite stack-slot entries cached in `r` to peer GPR `p`. */
// local
function xaBeX64PeepAlXferSlotLoop(r: unknown, p: unknown, al: unknown, acc: unknown): unknown {
  if ((al === null)) {
    return acc;
  } else {
    const e = head(al);
    return xaBeX64PeepAlXferSlotLoop(r, p, tail(al), cons(((tail(e) === r) ? cons(head(e), p) : e), acc));
  }
}

/** Transfer stack-slot entries cached in `r` to a live copy peer in `cm`, else drop them (zero-alloc when absent). */
// local
function xaBeX64PeepAlXferSlotReg(r: unknown, cm: unknown, sm: unknown): unknown {
  if (((sm === null) || (!(al_truthy(xaBeX64PeepAlHasSlotRegP(r, sm)))))) {
    return sm;
  } else {
    const p = ((cm === null) ? -1n : xaBeX64PeepCopyPeer(r, cm));
    if (((p >= 0n) && (!(p === 4n)) && (!(p === 5n)))) {
      return xaBeX64PeepAlXferSlotLoop(r, p, sm, null);
    } else {
      return xaBeX64PeepAlDelSlotRegLoop(r, sm, null);
    }
  }
}

/** Invalidate stack-slot cache entries whose cached value resides in GPR `r` (zero-alloc when absent). */
export function xaBeX64PeepAlDelSlotReg(r: unknown, al: unknown, acc: unknown): unknown {
  if (((acc === null) && (!(al_truthy(xaBeX64PeepAlHasSlotRegP(r, al)))))) {
    return al;
  } else {
    return xaBeX64PeepAlDelSlotRegLoop(r, al, acc);
  }
}

/** Return true if frame offset `off` is present in stack-slot cache `al`. */
export function xaBeX64PeepAlHasSlotOffP(off: unknown, al: unknown): unknown {
  if ((al === null)) {
    return null;
  } else if ((head(head(al)) === off)) {
    return true;
  } else {
    return xaBeX64PeepAlHasSlotOffP(off, tail(al));
  }
}

/** Tail-recursively filter the stack-slot cache entry for frame offset `off`. */
export function xaBeX64PeepAlDelSlotOffLoop(off: unknown, al: unknown, acc: unknown): unknown {
  if ((al === null)) {
    return acc;
  } else {
    const p = head(al);
    return xaBeX64PeepAlDelSlotOffLoop(off, tail(al), ((head(p) === off) ? acc : cons(p, acc)));
  }
}

/** Invalidate the stack-slot cache entry for frame offset `off` (zero-alloc when absent). */
export function xaBeX64PeepAlDelSlotOff(off: unknown, al: unknown, acc: unknown): unknown {
  if (((acc === null) && (!(al_truthy(xaBeX64PeepAlHasSlotOffP(off, al)))))) {
    return al;
  } else {
    return xaBeX64PeepAlDelSlotOffLoop(off, al, acc);
  }
}

/** Invalidate cached stack-slot entries whose `[k, k+w)` byte range overlaps `[off, off+w)`. */
export function xaBeX64PeepAlDelSlotOverlap(off: unknown, w: unknown, al: unknown, acc: unknown): unknown {
  if ((al === null)) {
    return acc;
  } else {
    const p = head(al);
    const k = head(p);
    if (((al_wrap((k + w)) > off) && (k < al_wrap((off + w))))) {
      return xaBeX64PeepAlDelSlotOverlap(off, w, tail(al), acc);
    } else {
      return xaBeX64PeepAlDelSlotOverlap(off, w, tail(al), cons(p, acc));
    }
  }
}

/**
 * Drops leading local labels that no jump references (fallthrough-only block entries) from an IR suffix
 * (`ref-m` is the `(referenced-labels . flag-users)` pair of `xa-be-x64-peep-label-info`).
 */
export function xaBeX64PeepSkipUnrefLbls(xs: unknown, refM: unknown): unknown {
  if ((pairp(xs) &&
    (head(head(xs)) === 0n) &&
    al_truthy(xaBeX64PeepLocalLblP(nth(1n, head(xs)))) &&
    (!(head(refM).has(nth(1n, head(xs))))))) {
    return xaBeX64PeepSkipUnrefLbls(tail(xs), refM);
  } else {
    return xs;
  }
}

/** Return true if `lbl` is a function-local label (numeric ID or `.L`-prefixed string). */
export function xaBeX64PeepLocalLblP(lbl: unknown): unknown {
  return (
    numberp(lbl) ||
    (
      stringp(lbl) &&
      (
        al_bool((al_len(lbl) >= 2n)) &&
        (al_bool((al_at(lbl, 0n) === 46n)) && al_bool((al_at(lbl, 1n) === 76n)))
      )
    )
  );
}

/** Record a predecessor fact once. Any disagreement (including an unknown input) is absorbing. */
// local
function xaBeX64PeepNotePred(m: unknown, lbl: unknown, fact: unknown): unknown {
  const old = (m.get(lbl) ?? null);
  if (al_eq(old, sym("bad"))) {
    return m;
  } else if ((old === null)) {
    return mapPut(m, lbl, fact);
  } else if (al_equal(old, fact)) {
    return m;
  } else {
    return mapPut(m, lbl, sym("bad"));
  }
}

/** A single predecessor can supply either a slot store or a register copy, never both. */
// local
function xaBeX64PeepPredFact(ins: unknown): unknown {
  if ((ins === null)) {
    return sym("bad");
  } else if (((head(ins) === 3n) &&
    (head(tail(ins)) === 5n) &&
    (nth(2n, ins) < 0n) &&
    (!(nth(3n, ins) === 5n)))) {
    return cons(sym("slot"), cons(nth(2n, ins), nth(3n, ins)));
  } else if ((head(ins) === 1n)) {
    const d = head(tail(ins));
    const src = nth(2n, ins);
    if (((d === src) || (d === 4n) || (d === 5n) || (src === 4n) || (src === 5n))) {
      return sym("bad");
    } else {
      return cons(sym("copy"), cons(d, src));
    }
  } else {
    return sym("bad");
  }
}

/**
 * Collect refs, flags, back edges, and a uniform predecessor fact for each local target.
 * A target with mixed or unknown inputs gets no fact, just as with separate store/copy tables.
 * The labels already passed live in a bit table over the span of the fixnum labels `xs` defines when `seen` starts
 * empty and the span is at most 65536 (`xa-be-x64-peep-label-info-bs`), else in the `seen` map.
 */
export function xaBeX64PeepLabelInfoR2(xs: unknown, refM: unknown, flagM: unknown, seen: unknown, backM: unknown, predM: unknown, prevIns: unknown): unknown {
  const rg = ((al_len(seen) === 0n) ? xaBeX64PeepDefLblSpan(xs, 0n, 0n, null) : null);
  const res = (
    ((rg === null) || (al_wrap((tail(rg) - head(rg))) > 65535n))
      ? xaBeX64PeepLabelInfoM(xs, refM, flagM, seen, backM, predM, prevIns)
      : xaBeX64PeepLabelInfoBs(xs, refM, flagM, new Array(al_idx(al_wrap((al_wrap((tail(rg) - head(rg))) + 1n)))).fill(0n), head(rg), tail(rg), seen, backM, predM, prevIns)
  );
  return [nth(0n, res), nth(1n, res), nth(2n, res), xaBeX64PeepColdClobs(xs, refM, nth(3n, res))];
}

/** `(lo . hi)` of the fixnum labels that label instructions of `xs` define, or nil when there are none. */
export function xaBeX64PeepDefLblSpan(xs: unknown, lo: unknown, hi: unknown, found: unknown): unknown {
  if ((xs === null)) {
    if (al_truthy(found)) {
      return cons(lo, hi);
    } else {
      return null;
    }
  } else {
    const ins = head(xs);
    if (((head(ins) === 0n) && numberp(head(tail(ins))))) {
      const l = head(tail(ins));
      if (al_truthy(found)) {
        return xaBeX64PeepDefLblSpan(tail(xs), ((l < lo) ? l : lo), ((l > hi) ? l : hi), true);
      } else {
        return xaBeX64PeepDefLblSpan(tail(xs), l, l, true);
      }
    } else {
      return xaBeX64PeepDefLblSpan(tail(xs), lo, hi, found);
    }
  }
}

/**
 * xa-be-x64-peep-label-info-m with the passed fixnum labels `lo..hi` marked in slot `l - lo` of `sb`, filled in place
 * (other labels go to the `seen` map).
 */
// local
/** @unique sb: !i64-vec */
function xaBeX64PeepLabelInfoBs(xs: unknown, refM: unknown, flagM: unknown, sb: bigint[], lo: bigint, hi: bigint, seen: unknown, backM: unknown, predM: unknown, prevIns: unknown): unknown {
  if ((xs === null)) {
    return [refM, flagM, backM, predM];
  } else {
    const ins = head(xs);
    const rest = tail(xs);
    const op = head(ins);
    switch (op) {
      case 0n:
      {
        const l = head(tail(ins));
        const inP = (numberp(l) && (al_bool((l >= lo)) && al_bool((l <= hi))));
        return xaBeX64PeepLabelInfoBs(rest, refM, (al_truthy(xaBeX64PeepFlagsDeadNextP(rest, null, 8n)) ? mapPut(flagM, l, true) : flagM), (al_truthy(inP) ? i64VecSet(sb, al_wrap((l - lo)), 1n) : sb), lo, hi, (al_truthy(inP) ? seen : mapPut(seen, l, true)), backM, predM, null);
      }
      case 51n:
      case 191n:
      {
        return xaBeX64PeepLabelInfoBs(rest, refM, flagM, sb, lo, hi, seen, backM, predM, prevIns);
      }
      case 5n:
      case 6n:
      case 7n:
      case 8n:
      {
        const jcc = al_bool((op <= 6n));
        const l = (al_truthy(jcc) ? nth(2n, ins) : head(tail(ins)));
        const pred1 = (
          al_truthy(xaBeX64PeepLocalLblP(l))
            ? xaBeX64PeepNotePred(predM, l, (al_truthy(jcc) ? sym("bad") : xaBeX64PeepPredFact(prevIns)))
            : predM
        );
        const seenP = (
          (numberp(l) && (l >= lo) && (l <= hi))
            ? al_bool((al_vec_ref(sb, al_wrap((l - lo))) === 1n))
            : al_bool(seen.has(l))
        );
        return xaBeX64PeepLabelInfoBs(rest, (refM.has(l) ? refM : mapPut(refM, l, true)), flagM, sb, lo, hi, seen, (al_truthy(seenP) ? mapPut(backM, l, true) : backM), pred1, null);
      }
      case 15n:
      case 16n:
      case 17n:
      case 47n:
      {
        const l = ((op <= 16n) ? nth(2n, ins) : head(tail(ins)));
        const pred1 = (al_truthy(xaBeX64PeepLocalLblP(l)) ? xaBeX64PeepNotePred(predM, l, sym("bad")) : predM);
        return xaBeX64PeepLabelInfoBs(rest, (refM.has(l) ? refM : mapPut(refM, l, true)), flagM, sb, lo, hi, seen, mapPut(backM, l, true), pred1, null);
      }
      default:
      {
        return xaBeX64PeepLabelInfoBs(rest, refM, flagM, sb, lo, hi, seen, backM, predM, ins);
      }
    }
  }
}

/** xa-be-x64-peep-label-info-r2 with every passed label in the `seen` map. */
// local
function xaBeX64PeepLabelInfoM(xs: unknown, refM: unknown, flagM: unknown, seen: unknown, backM: unknown, predM: unknown, prevIns: unknown): unknown {
  if ((xs === null)) {
    return [refM, flagM, backM, predM];
  } else {
    const ins = head(xs);
    const rest = tail(xs);
    const op = head(ins);
    switch (op) {
      case 0n:
      {
        const l = head(tail(ins));
        return xaBeX64PeepLabelInfoM(rest, refM, (al_truthy(xaBeX64PeepFlagsDeadNextP(rest, null, 8n)) ? mapPut(flagM, l, true) : flagM), mapPut(seen, l, true), backM, predM, null);
      }
      case 51n:
      case 191n:
      {
        return xaBeX64PeepLabelInfoM(rest, refM, flagM, seen, backM, predM, prevIns);
      }
      case 5n:
      case 6n:
      case 7n:
      case 8n:
      {
        const jcc = al_bool((op <= 6n));
        const l = (al_truthy(jcc) ? nth(2n, ins) : head(tail(ins)));
        const pred1 = (
          al_truthy(xaBeX64PeepLocalLblP(l))
            ? xaBeX64PeepNotePred(predM, l, (al_truthy(jcc) ? sym("bad") : xaBeX64PeepPredFact(prevIns)))
            : predM
        );
        return xaBeX64PeepLabelInfoM(rest, (refM.has(l) ? refM : mapPut(refM, l, true)), flagM, seen, (seen.has(l) ? mapPut(backM, l, true) : backM), pred1, null);
      }
      case 15n:
      case 16n:
      case 17n:
      case 47n:
      {
        const l = ((op <= 16n) ? nth(2n, ins) : head(tail(ins)));
        const pred1 = (al_truthy(xaBeX64PeepLocalLblP(l)) ? xaBeX64PeepNotePred(predM, l, sym("bad")) : predM);
        return xaBeX64PeepLabelInfoM(rest, (refM.has(l) ? refM : mapPut(refM, l, true)), flagM, seen, mapPut(backM, l, true), pred1, null);
      }
      default:
      {
        return xaBeX64PeepLabelInfoM(rest, refM, flagM, seen, backM, predM, ins);
      }
    }
  }
}

/**
 * Single-pass IR label scan collecting referenced labels, flag-discarding label entries, and backward/indirect
 * targets (`back-m`), returning `(list ref-m flag-m back-m)` so forward-only labels can safely intersect `copy-m`.
 */
export function xaBeX64PeepLabelInfoEx(xs: unknown, refM: unknown, flagM: unknown, seen: unknown, backM: unknown): unknown {
  const r = xaBeX64PeepLabelInfoR2(xs, refM, flagM, seen, backM, new Map(), null);
  return [nth(0n, r), nth(1n, r), nth(2n, r)];
}

/** Collect referenced labels and independently prove which label entries discard incoming flags. */
export function xaBeX64PeepLabelInfo(xs: unknown, refM: unknown, flagM: unknown): unknown {
  const r = xaBeX64PeepLabelInfoEx(xs, refM, flagM, new Map(), new Map());
  return cons(nth(0n, r), nth(1n, r));
}

/** Follow copy-m chains (max 4 hops) to find the canonical GPR holding the same value as r. */
export function xaBeX64PeepCopyRoot(r: unknown, copyM: unknown, fuel: unknown): unknown {
  if (((copyM === null) || (fuel <= 0n))) {
    return r;
  } else {
    const hit = xaBeX64PeepAlGet(r, copyM);
    if ((hit === null)) {
      return r;
    } else {
      return xaBeX64PeepCopyRoot(hit, copyM, al_wrap((fuel - 1n)));
    }
  }
}

/**
 * Substitute READ-ONLY GPR source operands of `ins` using `copy-m` so redundant copies become dead.
 * Never substitutes into destination/RMW operands, never places rsp/r12 in a SIB index, never substitutes rbp
 * (copy-m excludes rsp/rbp), and never rewrites `mov-ripr` to source r11 (far JIT invariant).
 */
export function xaBeX64PeepSubstIns(ins: unknown, copyM: unknown): unknown {
  if ((copyM === null)) {
    return ins;
  } else {
    const op = head(ins);
    switch (op) {
      case 1n:
      {
        const d = nth(1n, ins);
        const s = nth(2n, ins);
        const s1 = xaBeX64PeepCopyRoot(s, copyM, 4n);
        if ((s1 === s)) {
          return ins;
        } else {
          return [1n, d, s1];
        }
      }
      case 10n:
      case 13n:
      {
        const r = nth(1n, ins);
        const r1 = xaBeX64PeepCopyRoot(r, copyM, 4n);
        if ((r1 === r)) {
          return ins;
        } else {
          return [op, r1, nth(2n, ins)];
        }
      }
      case 22n:
      case 28n:
      case 263n:
      {
        const a = nth(1n, ins);
        const b = nth(2n, ins);
        const a1 = xaBeX64PeepCopyRoot(a, copyM, 4n);
        const b1 = xaBeX64PeepCopyRoot(b, copyM, 4n);
        if (((a1 === a) && (b1 === b))) {
          return ins;
        } else {
          return [op, a1, b1];
        }
      }
      case 2n:
      case 14n:
      case 38n:
      case 135n:
      case 143n:
      case 245n:
      case 261n:
      {
        const b = nth(2n, ins);
        const b1 = ((b === 5n) ? 5n : xaBeX64PeepCopyRoot(b, copyM, 4n));
        if ((b1 === b)) {
          return ins;
        } else {
          return [op, nth(1n, ins), b1, nth(3n, ins)];
        }
      }
      case 3n:
      case 39n:
      case 136n:
      case 144n:
      {
        const b = nth(1n, ins);
        const v = nth(3n, ins);
        const b1 = ((b === 5n) ? 5n : xaBeX64PeepCopyRoot(b, copyM, 4n));
        const v1 = xaBeX64PeepCopyRoot(v, copyM, 4n);
        if (((b1 === b) && (v1 === v))) {
          return ins;
        } else {
          return [op, b1, nth(2n, ins), v1];
        }
      }
      case 148n:
      {
        const b = nth(2n, ins);
        const idx = nth(3n, ins);
        const b1 = ((b === 5n) ? 5n : xaBeX64PeepCopyRoot(b, copyM, 4n));
        const i0 = xaBeX64PeepCopyRoot(idx, copyM, 4n);
        const i1 = (((i0 & 7n) === 4n) ? idx : i0);
        if (((b1 === b) && (i1 === idx))) {
          return ins;
        } else {
          return [148n, nth(1n, ins), b1, i1, nth(4n, ins), nth(5n, ins)];
        }
      }
      case 40n:
      case 42n:
      case 44n:
      case 187n:
      case 120n:
      case 246n:
      case 247n:
      {
        const b = nth(2n, ins);
        const idx = nth(3n, ins);
        const b1 = ((b === 5n) ? 5n : xaBeX64PeepCopyRoot(b, copyM, 4n));
        const i0 = xaBeX64PeepCopyRoot(idx, copyM, 4n);
        const i1 = (((i0 & 7n) === 4n) ? idx : i0);
        if (((b1 === b) && (i1 === idx))) {
          return ins;
        } else {
          const t4 = tail(tail(tail(tail(ins))));
          if (pairp(t4)) {
            return [op, nth(1n, ins), b1, i1, head(t4)];
          } else {
            return [op, nth(1n, ins), b1, i1];
          }
        }
      }
      case 41n:
      case 43n:
      case 45n:
      case 188n:
      case 248n:
      {
        const b = nth(1n, ins);
        const idx = nth(2n, ins);
        const v = nth(3n, ins);
        const b1 = ((b === 5n) ? 5n : xaBeX64PeepCopyRoot(b, copyM, 4n));
        const i0 = xaBeX64PeepCopyRoot(idx, copyM, 4n);
        const i1 = (((i0 & 7n) === 4n) ? idx : i0);
        const v1 = xaBeX64PeepCopyRoot(v, copyM, 4n);
        if (((b1 === b) && (i1 === idx) && (v1 === v))) {
          return ins;
        } else {
          const t4 = tail(tail(tail(tail(ins))));
          if (pairp(t4)) {
            return [op, b1, i1, v1, head(t4)];
          } else {
            return [op, b1, i1, v1];
          }
        }
      }
      case 23n:
      case 24n:
      case 25n:
      case 26n:
      case 27n:
      case 37n:
      case 56n:
      case 69n:
      case 78n:
      case 189n:
      case 79n:
      case 92n:
      case 139n:
      {
        const d = nth(1n, ins);
        const s = nth(2n, ins);
        if (((op === 27n) && (d === s))) {
          return ins;
        } else {
          const s1 = xaBeX64PeepCopyRoot(s, copyM, 4n);
          if ((s1 === s)) {
            return ins;
          } else {
            return [op, d, s1];
          }
        }
      }
      case 77n:
      {
        const s = nth(2n, ins);
        const s1 = xaBeX64PeepCopyRoot(s, copyM, 4n);
        if ((s1 === s)) {
          return ins;
        } else {
          return [77n, nth(1n, ins), s1, nth(3n, ins)];
        }
      }
      case 76n:
      {
        const s = nth(3n, ins);
        const s1 = xaBeX64PeepCopyRoot(s, copyM, 4n);
        if ((s1 === s)) {
          return ins;
        } else {
          return [76n, nth(1n, ins), nth(2n, ins), s1];
        }
      }
      case 145n:
      {
        const s = nth(3n, ins);
        const s1 = xaBeX64PeepCopyRoot(s, copyM, 4n);
        if ((s1 === s)) {
          return ins;
        } else {
          return [145n, nth(1n, ins), nth(2n, ins), s1];
        }
      }
      case 71n:
      {
        const v = nth(2n, ins);
        const v1 = xaBeX64PeepCopyRoot(v, copyM, 4n);
        if ((v1 === v)) {
          return ins;
        } else {
          return [71n, nth(1n, ins), v1];
        }
      }
      case 17n:
      {
        const v = nth(2n, ins);
        const v0 = xaBeX64PeepCopyRoot(v, copyM, 4n);
        const v1 = ((v0 === 11n) ? v : v0);
        if ((v1 === v)) {
          return ins;
        } else {
          return [17n, nth(1n, ins), v1];
        }
      }
      default:
      {
        return ins;
      }
    }
  }
}

/** Preserve a non-nested base flag fact (`cmp-ri`/`cmp-rr`/`test-ri`/`test-rr`) across a flag-free def of GPR `d`. */
export function xaBeX64PeepBaseFlagsOnDef(lf: unknown, d: unknown): unknown {
  if (((lf === null) || al_eq(head(lf), sym("logic")))) {
    return null;
  } else {
    switch (head(lf)) {
      case sym("cmp-ri"):
      case sym("test-ri"):
      {
        if ((nth(1n, lf) === d)) {
          return null;
        } else {
          return lf;
        }
      }
      case sym("cmp-rr"):
      case sym("test-rr"):
      {
        if (((nth(1n, lf) === d) || (nth(2n, lf) === d))) {
          return null;
        } else {
          return lf;
        }
      }
      default:
      {
        return null;
      }
    }
  }
}

/**
 * Preserve non-logic `last-flags` (`cmp-ri`/`cmp-rr`/`test-ri`/`test-rr`/`setcc`) across flag-free defs that do not
 * modify any compared register; `'logic` is invalidated to preserve existing `test`-after-`mov` expectations.
 */
export function xaBeX64PeepFlagsOnDef(lastFlags: unknown, d: unknown): unknown {
  if (((lastFlags === null) || al_eq(head(lastFlags), sym("logic")))) {
    return null;
  } else if (al_eq(head(lastFlags), sym("setcc"))) {
    const b1 = xaBeX64PeepBaseFlagsOnDef(nth(1n, lastFlags), d);
    if ((nth(2n, lastFlags) === d)) {
      return b1;
    } else {
      return [sym("setcc"), b1, nth(2n, lastFlags), nth(3n, lastFlags)];
    }
  } else {
    return xaBeX64PeepBaseFlagsOnDef(lastFlags, d);
  }
}

/** Upsert `(r . v)` into `const-m`, removing any prior binding for `r` (and skipping rsp/rbp). */
export function xaBeX64PeepConstSet(r: unknown, v: unknown, constM: unknown): unknown {
  if (((r === 4n) || (r === 5n))) {
    return constM;
  } else {
    return cons(cons(r, v), ((constM === null) ? null : xaBeX64PeepAlDelConst(r, constM, null)));
  }
}

/** Statically evaluate `(5 cc tgt)` against `last-flags` and `const-m`; returns `'taken`, `'not-taken`, or nil. */
export function xaBeX64PeepStaticJcc(cc: unknown, lastFlags: unknown, constM: unknown): unknown {
  const lf = (((lastFlags === null) || (constM === null)) ? null : (al_eq(head(lastFlags), sym("setcc")) ? nth(1n, lastFlags) : lastFlags));
  if ((lf === null)) {
    return null;
  } else {
    const tag = head(lf);
    if (((al_eq(tag, sym("test-rr")) && (nth(1n, lf) === nth(2n, lf))) || al_eq(tag, sym("logic")))) {
      const k = xaBeX64PeepAlGet((al_eq(tag, sym("logic")) ? tail(lf) : nth(1n, lf)), constM);
      const k64 = (numberp(k) ? al_mod(k, 18446744073709551616n) : k);
      if ((k64 === null)) {
        return null;
      } else if (al_equal(k64, 0n)) {
        switch (cc) {
          case "e":
          {
            return sym("taken");
          }
          case "ne":
          {
            return sym("not-taken");
          }
          default:
          {
            return null;
          }
        }
      } else if ((al_eq(k64, sym("nz")) || (numberp(k64) && (!(al_equal(k64, 0n)))))) {
        switch (cc) {
          case "e":
          {
            return sym("not-taken");
          }
          case "ne":
          {
            return sym("taken");
          }
          default:
          {
            return null;
          }
        }
      } else {
        return null;
      }
    } else if (al_eq(tag, sym("cmp-ri"))) {
      const imm = nth(2n, lf);
      const k = xaBeX64PeepAlGet(nth(1n, lf), constM);
      if ((al_eq(k, sym("nz")) && al_equal(imm, 0n))) {
        switch (cc) {
          case "e":
          {
            return sym("not-taken");
          }
          case "ne":
          {
            return sym("taken");
          }
          default:
          {
            return null;
          }
        }
      } else if ((numberp(k) && al_truthy(xaBeX64I32Fits(k)) && al_truthy(xaBeX64I32Fits(imm)))) {
        switch (cc) {
          case "e":
          {
            if (al_equal(k, imm)) {
              return sym("taken");
            } else {
              return sym("not-taken");
            }
          }
          case "ne":
          {
            if (al_equal(k, imm)) {
              return sym("not-taken");
            } else {
              return sym("taken");
            }
          }
          case "l":
          {
            if ((k < imm)) {
              return sym("taken");
            } else {
              return sym("not-taken");
            }
          }
          case "le":
          {
            if ((k <= imm)) {
              return sym("taken");
            } else {
              return sym("not-taken");
            }
          }
          case "g":
          {
            if ((k > imm)) {
              return sym("taken");
            } else {
              return sym("not-taken");
            }
          }
          case "ge":
          {
            if ((k >= imm)) {
              return sym("taken");
            } else {
              return sym("not-taken");
            }
          }
          default:
          {
            return null;
          }
        }
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/**
 * Refine `const-m` along the taken and fallthrough edges of `(5 cc tgt)` using `last-flags` (`cmp-ri`, `test-rr`,
 * `logic`, and `setcc+movzx` boolean flags); returns `(cons taken-const-m fall-const-m)`.
 */
export function xaBeX64PeepBranchConsts(cc: unknown, lastFlags: unknown, constM: unknown): unknown {
  if ((lastFlags === null)) {
    return cons(constM, constM);
  } else {
    const isSc = al_eq(head(lastFlags), sym("setcc"));
    const baseLf = (al_truthy(isSc) ? nth(1n, lastFlags) : lastFlags);
    const inv = xaBeX64InvertCc(cc);
    const tk0 = (
      al_truthy(isSc)
        ? (() => {
          const sr = nth(2n, lastFlags);
          const scc = nth(3n, lastFlags);
          if (al_equal(cc, scc)) {
            return xaBeX64PeepConstSet(sr, 1n, constM);
          } else if (al_equal(inv, scc)) {
            return xaBeX64PeepConstSet(sr, 0n, constM);
          } else {
            return constM;
          }
        })()
        : constM
    );
    const fl0 = (
      al_truthy(isSc)
        ? (() => {
          const sr = nth(2n, lastFlags);
          const scc = nth(3n, lastFlags);
          if (al_equal(cc, scc)) {
            return xaBeX64PeepConstSet(sr, 0n, constM);
          } else if (al_equal(inv, scc)) {
            return xaBeX64PeepConstSet(sr, 1n, constM);
          } else {
            return constM;
          }
        })()
        : constM
    );
    if ((baseLf === null)) {
      return cons(tk0, fl0);
    } else {
      const tag = head(baseLf);
      if (al_eq(tag, sym("cmp-ri"))) {
        const r = nth(1n, baseLf);
        const imm = nth(2n, baseLf);
        if (al_equal(cc, "e")) {
          return cons(
            xaBeX64PeepConstSet(r, imm, tk0),
            (al_equal(imm, 0n) ? xaBeX64PeepConstSet(r, sym("nz"), fl0) : fl0)
          );
        } else if (al_equal(cc, "ne")) {
          return cons(
            (al_equal(imm, 0n) ? xaBeX64PeepConstSet(r, sym("nz"), tk0) : tk0),
            xaBeX64PeepConstSet(r, imm, fl0)
          );
        } else {
          return cons(tk0, fl0);
        }
      } else if (((al_eq(tag, sym("test-rr")) && (nth(1n, baseLf) === nth(2n, baseLf))) ||
        al_eq(tag, sym("logic")))) {
        const r = (al_eq(tag, sym("logic")) ? tail(baseLf) : nth(1n, baseLf));
        if (al_equal(cc, "e")) {
          return cons(xaBeX64PeepConstSet(r, 0n, tk0), xaBeX64PeepConstSet(r, sym("nz"), fl0));
        } else if (al_equal(cc, "ne")) {
          return cons(xaBeX64PeepConstSet(r, sym("nz"), tk0), xaBeX64PeepConstSet(r, 0n, fl0));
        } else {
          return cons(tk0, fl0);
        }
      } else {
        return cons(tk0, fl0);
      }
    }
  }
}

/**
 * Drop a dead `cmp`/`test` immediately at the head of reversed `acc` after folding a statically not-taken `jcc`,
 * provided RFLAGS is dead in `r1`.
 */
export function xaBeX64PeepTrimDeadCmp(acc: unknown, r1: unknown, flagM: unknown): unknown {
  if ((pairp(acc) &&
    al_truthy((() => {
      const op0 = head(head(acc));
      return (
        al_bool((op0 === 10n)) ||
        (al_bool((op0 === 13n)) || (al_bool((op0 === 22n)) || al_bool((op0 === 28n))))
      );
    })()) &&
    al_truthy(xaBeX64PeepFlagsDeadNextP(r1, flagM, 12n)))) {
    return tail(acc);
  } else {
    return acc;
  }
}

/** Skip unreachable straight-line non-label instructions immediately following a statically folded unconditional jump. */
export function xaBeX64PeepSkipDeadToLbl(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((head(head(xs)) === 0n)) {
    return xs;
  } else {
    return xaBeX64PeepSkipDeadToLbl(tail(xs));
  }
}

/**
 * Recognize complete arithmetic flag overwrites and AIR ABI calls/returns/indirect tailcalls, which pass no flags.
 * Return true if `op` overwrites RFLAGS without reading it (O(1) jump-table dispatch).
 */
export function xaBeX64PeepFlagSinkP(op: unknown): unknown {
  switch (op) {
    case 9n:
    case 10n:
    case 11n:
    case 12n:
    case 13n:
    case 21n:
    case 22n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 28n:
    case 31n:
    case 32n:
    case 33n:
    case 59n:
    case 60n:
    case 69n:
    case 91n:
    case 163n:
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Allow straight-line copies and address calculations between a zero and its flag overwrite. */
export function xaBeX64PeepFlagTranspP(op: unknown): unknown {
  switch (op) {
    case 0n:
    case 1n:
    case 2n:
    case 3n:
    case 4n:
    case 14n:
    case 15n:
    case 16n:
    case 17n:
    case 18n:
    case 19n:
    case 20n:
    case 34n:
    case 35n:
    case 36n:
    case 38n:
    case 39n:
    case 40n:
    case 41n:
    case 42n:
    case 43n:
    case 44n:
    case 187n:
    case 45n:
    case 188n:
    case 51n:
    case 191n:
    case 56n:
    case 70n:
    case 71n:
    case 245n:
    case 246n:
    case 247n:
    case 248n:
    case 79n:
    case 80n:
    case 81n:
    case 92n:
    case 93n:
    case 94n:
    case 95n:
    case 96n:
    case 97n:
    case 98n:
    case 114n:
    case 115n:
    case 120n:
    case 135n:
    case 136n:
    case 141n:
    case 142n:
    case 143n:
    case 144n:
    case 145n:
    case 148n:
    case 150n:
    case 151n:
    case 152n:
    case 168n:
    case 180n:
    case 181n:
    case 192n:
    case 193n:
    case 194n:
    case 195n:
    case 196n:
    case 197n:
    case 261n:
    case 198n:
    case 199n:
    case 200n:
    case 201n:
    case 202n:
    case 203n:
    case 204n:
    case 205n:
    case 206n:
    case 208n:
    case 209n:
    case 210n:
    case 211n:
    case 212n:
    case 213n:
    case 214n:
    case 215n:
    case 216n:
    case 217n:
    case 218n:
    case 219n:
    case 220n:
    case 221n:
    case 222n:
    case 223n:
    case 224n:
    case 225n:
    case 226n:
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Look through a bounded run of transparent instructions or to a separately proven jump target or non-local tailcall. */
export function xaBeX64PeepFlagsDeadNextP(rest: unknown, flagM: unknown, fuel: unknown): unknown {
  if (((rest === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(rest);
    const op = head(ins);
    if (al_truthy(xaBeX64PeepFlagSinkP(op))) {
      return al_bool((!al_truthy(xaPeepNopP(ins))));
    } else if (((op === 7n) || (op === 8n))) {
      const tgt = nth(1n, ins);
      return (
        al_bool((!al_truthy(xaBeX64PeepLocalLblP(tgt)))) ||
        (al_bool((!(flagM === null))) && al_bool(flagM.has(tgt)))
      );
    } else if (al_truthy(xaBeX64PeepFlagTranspP(op))) {
      return xaBeX64PeepFlagsDeadNextP(tail(rest), flagM, al_wrap((fuel - 1n)));
    } else {
      return null;
    }
  }
}

/** Check whether target-lbl appears among consecutive leading labels or align16 NOPs of xs. */
export function xaBeX64PeepLeadingLblP(xs: unknown, targetLbl: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((op === 0n)) {
      if (al_equal(nth(1n, ins), targetLbl)) {
        return true;
      } else {
        return xaBeX64PeepLeadingLblP(tail(xs), targetLbl);
      }
    } else if (((op === 51n) || (op === 191n))) {
      return xaBeX64PeepLeadingLblP(tail(xs), targetLbl);
    } else {
      return null;
    }
  }
}

/** Strictly check whether ins1 unconditionally overwrites GPR d without reading d. */
export function xaBeX64PeepOverwritesGprP(ins1: unknown, d: unknown): unknown {
  const op1 = head(ins1);
  if ((op1 === 1n)) {
    return (al_bool((nth(1n, ins1) === d)) && al_bool((!(nth(2n, ins1) === d))));
  } else if ((op1 === 4n)) {
    return al_bool((nth(1n, ins1) === d));
  } else if ((op1 === 2n)) {
    return (al_bool((nth(1n, ins1) === d)) && al_bool((!(nth(2n, ins1) === d))));
  } else if ((op1 === 14n)) {
    return (al_bool((nth(1n, ins1) === d)) && al_bool((!(nth(2n, ins1) === d))));
  } else if (((op1 === 27n) || (op1 === 163n))) {
    return (al_bool((nth(1n, ins1) === d)) && al_bool((nth(2n, ins1) === d)));
  } else {
    return null;
  }
}

/** Clean up fallthrough jmp/jcc or jcc-over-jmp at the tail of acc immediately before label lbl. */
export function xaBeX64PeepTrimAccLbl(acc: unknown, lbl: unknown): unknown {
  if ((acc === null)) {
    return acc;
  } else {
    const p0 = head(acc);
    const op0 = head(p0);
    if (((op0 === 7n) && al_equal(nth(1n, p0), lbl))) {
      return xaBeX64PeepTrimAccLbl(tail(acc), lbl);
    } else if (((op0 === 5n) && al_equal(nth(2n, p0), lbl))) {
      return xaBeX64PeepTrimAccLbl(tail(acc), lbl);
    } else if (((op0 === 7n) &&
      pairp(tail(acc)) &&
      (head(head(tail(acc))) === 5n) &&
      al_equal(nth(2n, head(tail(acc))), lbl) &&
      al_truthy(xaBeX64PeepLocalLblP(nth(1n, p0))))) {
      return cons([5n, xaBeX64InvertCc(nth(1n, head(tail(acc)))), nth(1n, p0)], tail(tail(acc)));
    } else {
      return acc;
    }
  }
}

/** Return true if `op` defines a single destination GPR in operand slot 1 (O(1) jump-table dispatch). */
export function xaBeX64PeepSingleGprDefP(op: unknown): unknown {
  switch (op) {
    case 1n:
    case 2n:
    case 4n:
    case 11n:
    case 12n:
    case 14n:
    case 15n:
    case 16n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 29n:
    case 30n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 37n:
    case 38n:
    case 40n:
    case 42n:
    case 44n:
    case 187n:
    case 245n:
    case 246n:
    case 247n:
    case 56n:
    case 57n:
    case 58n:
    case 61n:
    case 62n:
    case 67n:
    case 69n:
    case 70n:
    case 77n:
    case 78n:
    case 189n:
    case 80n:
    case 84n:
    case 93n:
    case 120n:
    case 132n:
    case 135n:
    case 137n:
    case 183n:
    case 138n:
    case 207n:
    case 139n:
    case 141n:
    case 143n:
    case 148n:
    case 261n:
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Return true if an x86-64 IR opcode is a bitwise logic op (`and`/`or`/`xor` reg or imm) that sets ZF/SF on its result. */
export function xaBeX64PeepLogicOpP(op: unknown): unknown {
  return (
    al_bool((op === 25n)) ||
    (
      al_bool((op === 26n)) ||
      (
        al_bool((op === 27n)) ||
        (al_bool((op === 31n)) || (al_bool((op === 32n)) || al_bool((op === 33n))))
      )
    )
  );
}

/** Return true if an x86-64 IR opcode is an `add`/`sub` reg or imm op that sets flags on its result. */
export function xaBeX64PeepAddsubOpP(op: unknown): unknown {
  return (
    al_bool((op === 11n)) ||
    (al_bool((op === 12n)) || (al_bool((op === 23n)) || al_bool((op === 24n))))
  );
}

/** Fold `(14 r base disp)` + load OR scale-0 `lea-sib` consuming `r` and overwriting `r`. */
export function xaBeX64PeepFoldLeaLoad(ins: unknown, ins1: unknown): unknown {
  const r = nth(1n, ins);
  const base = nth(2n, ins);
  const disp = nth(3n, ins);
  const op1 = head(ins1);
  if ((((op1 === 40n) ||
      (op1 === 42n) ||
      (op1 === 44n) ||
      (op1 === 187n) ||
      (op1 === 120n) ||
      (op1 === 246n) ||
      (op1 === 247n)) &&
    (nth(1n, ins1) === r) &&
    (nth(2n, ins1) === r) &&
    (!(nth(3n, ins1) === r)) &&
    al_truthy(xaBeX64SibRegsOkP(base, nth(3n, ins1))))) {
    const t4 = tail(tail(tail(tail(ins1))));
    const disp2 = (pairp(t4) ? head(t4) : 0n);
    const sum_2 = (disp + disp2);
    if ((al_truthy(xaBeX64I32Fits(sum_2)) && (!((base === 5n) && (sum_2 < 0n))))) {
      if ((sum_2 === 0n)) {
        return [op1, r, base, nth(3n, ins1)];
      } else {
        return [op1, r, base, nth(3n, ins1), sum_2];
      }
    } else {
      return null;
    }
  } else if ((((op1 === 2n) ||
      (op1 === 38n) ||
      (op1 === 135n) ||
      (op1 === 143n) ||
      (op1 === 245n) ||
      (op1 === 261n)) &&
    (nth(1n, ins1) === r) &&
    (nth(2n, ins1) === r))) {
    const sum_2 = (disp + nth(3n, ins1));
    if ((al_truthy(xaBeX64I32Fits(sum_2)) && (!((base === 5n) && (sum_2 < 0n))))) {
      return [op1, r, base, sum_2];
    } else {
      return null;
    }
  } else if (((op1 === 148n) && (nth(1n, ins1) === r) && (nth(4n, ins1) === 0n))) {
    const b2 = nth(2n, ins1);
    const i2 = nth(3n, ins1);
    const sum_2 = (disp + nth(5n, ins1));
    if ((!al_truthy(xaBeX64I32Fits(sum_2)))) {
      return null;
    } else if (((i2 === r) &&
      (!(b2 === r)) &&
      (!((base & 7n) === 4n)) &&
      (!(((b2 === 5n) || (base === 5n)) && (sum_2 < 0n))))) {
      return [148n, r, b2, base, 0n, sum_2];
    } else if (((b2 === r) &&
      (!(i2 === r)) &&
      (!((i2 & 7n) === 4n)) &&
      (!(((base === 5n) || (i2 === 5n)) && (sum_2 < 0n))))) {
      return [148n, r, base, i2, 0n, sum_2];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Retarget an address calculation copied back to its base when the next instruction kills the temporary. */
export function xaBeX64PeepFoldLeaCopy(ins: unknown, rest: unknown): unknown {
  const mv = head(rest);
  const tmp = nth(1n, ins);
  const base = nth(2n, ins);
  if (((head(mv) === 1n) &&
    (nth(1n, mv) === base) &&
    (nth(2n, mv) === tmp) &&
    (!(base === tmp)) &&
    (!((base === 4n) || (base === 5n) || (tmp === 4n) || (tmp === 5n))) &&
    pairp(tail(rest)))) {
    const kill = head(tail(rest));
    const kOp = head(kill);
    if ((((kOp === 1n) || (kOp === 4n) || (kOp === 14n)) &&
      (nth(1n, kill) === tmp) &&
      ((kOp === 4n) || (!(nth(2n, kill) === tmp))))) {
      return [14n, base, base, nth(3n, ins)];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Intersect two alists keyed by integer, keeping only exact `(k . v)` pairs equal in both (`copy-m`/`slot-m`/`const-m`). */
export function xaBeX64PeepAlIsect(a1: unknown, a2: unknown, acc: unknown): unknown {
  if (((a1 === null) || (a2 === null))) {
    return acc;
  } else {
    const p = head(a1);
    const hit = xaBeX64PeepAlGet(head(p), a2);
    if (((!(hit === null)) && al_equal(hit, tail(p)))) {
      return xaBeX64PeepAlIsect(tail(a1), a2, cons(p, acc));
    } else {
      return xaBeX64PeepAlIsect(tail(a1), a2, acc);
    }
  }
}

/** Intersect two `copy-m` alists, keeping only exact `(dst . src)` register equalities present in both. */
export function xaBeX64PeepCopyIsect(cm1: unknown, cm2: unknown, acc: unknown): unknown {
  return xaBeX64PeepAlIsect(cm1, cm2, acc);
}

/** Extract the back-edge map from a bare map/nil or the peephole configuration vector. */
export function xaBeX64PeepCfgBm(cfg: unknown): unknown {
  if (vecp(cfg)) {
    return al_vec_ref(cfg, 0n);
  } else {
    return cfg;
  }
}

/** Record `(list copy-m slot-m const-m)` along a forward local edge to `tgt` into `edge-cm` (intersecting on join). */
export function xaBeX64PeepRecordEdgeEx(tgt: unknown, copyM: unknown, slotM: unknown, constM: unknown, backM: unknown, edgeCm: unknown): unknown {
  const bm = xaBeX64PeepCfgBm(backM);
  if (((bm === null) || (!al_truthy(xaBeX64PeepLocalLblP(tgt))) || bm.has(tgt))) {
    return edgeCm;
  } else {
    const prev = (edgeCm.get(tgt) ?? null);
    if ((prev === null)) {
      return mapPut(edgeCm, tgt, [copyM, slotM, constM]);
    } else if (((head(prev) === null) && (head(tail(prev)) === null) && (nth(2n, prev) === null))) {
      return edgeCm;
    } else {
      return mapPut(edgeCm, tgt, [
        xaBeX64PeepAlIsect(head(prev), copyM, null),
        xaBeX64PeepAlIsect(head(tail(prev)), slotM, null),
        xaBeX64PeepAlIsect(nth(2n, prev), constM, null)
      ]);
    }
  }
}

/** Backwards-compatible forward-edge recorder carrying `copy-m` only. */
export function xaBeX64PeepRecordEdge(tgt: unknown, copyM: unknown, backM: unknown, edgeCm: unknown): unknown {
  return xaBeX64PeepRecordEdgeEx(tgt, copyM, null, null, backM, edgeCm);
}

/** Return true if key `r` is bound in constant-reg alist `al`. */
export function xaBeX64PeepAlHasConstP(r: unknown, al: unknown): unknown {
  if ((al === null)) {
    return null;
  } else if ((head(head(al)) === r)) {
    return true;
  } else {
    return xaBeX64PeepAlHasConstP(r, tail(al));
  }
}

/** Tail-recursively filter constant-reg binding `r` from `const-m`. */
export function xaBeX64PeepAlDelConstLoop(r: unknown, al: unknown, acc: unknown): unknown {
  if ((al === null)) {
    return acc;
  } else {
    const p = head(al);
    return xaBeX64PeepAlDelConstLoop(r, tail(al), ((head(p) === r) ? acc : cons(p, acc)));
  }
}

/** Return a GPR in `const-m` (excluding `rsp`/`rbp`/`forbid`) already holding `imm`, or -1. */
// local
function xaBeX64PeepFindConstReg(imm: unknown, constM: unknown, forbid: unknown): unknown {
  if ((constM === null)) {
    return -1n;
  } else if (al_truthy((() => {
    const r = head(head(constM));
    return (
      al_bool((r >= 0n)) &&
      (
        al_bool((!(r === 4n))) &&
        (al_bool((!(r === 5n))) && (al_bool((!(r === forbid))) && al_equal(tail(head(constM)), imm)))
      )
    );
  })())) {
    return head(head(constM));
  } else {
    return xaBeX64PeepFindConstReg(imm, tail(constM), forbid);
  }
}

/** Swap condition code `cc` for reversed operand order (`cmp b, a` -> `cmp a, b`), or nil if unswappable. */
// local
function xaBeX64PeepSwapCc(cc: unknown): unknown {
  if (al_equal(cc, "e")) {
    return "e";
  } else if (al_equal(cc, "ne")) {
    return "ne";
  } else if (al_equal(cc, "l")) {
    return "g";
  } else if (al_equal(cc, "g")) {
    return "l";
  } else if (al_equal(cc, "le")) {
    return "ge";
  } else if (al_equal(cc, "ge")) {
    return "le";
  } else if (al_equal(cc, "b")) {
    return "a";
  } else if (al_equal(cc, "a")) {
    return "b";
  } else if (al_equal(cc, "be")) {
    return "ae";
  } else if (al_equal(cc, "ae")) {
    return "be";
  } else {
    return null;
  }
}

/** Rewrite swapped `(22 a b)` when `last-flags` is `('cmp-rr b a)` and next op is `setcc`/`jcc` with dead post-flags; else nil. */
// local
function xaBeX64PeepTrySwapCmp(a: unknown, b: unknown, r1: unknown, refM: unknown, lastFlags: unknown): unknown {
  if ((!((!(lastFlags === null)) &&
    al_eq(head(lastFlags), sym("cmp-rr")) &&
    (nth(1n, lastFlags) === b) &&
    (nth(2n, lastFlags) === a) &&
    pairp(r1)))) {
    return null;
  } else {
    const nx = head(r1);
    const nop = head(nx);
    const scc = (((nop === 140n) || (nop === 5n) || (nop === 6n)) ? xaBeX64PeepSwapCc(nth(1n, nx)) : null);
    if ((scc === null)) {
      return null;
    } else if (((nop === 140n) && al_truthy(xaBeX64PeepFlagsDeadNextP(tail(r1), tail(refM), 8n)))) {
      return cons([140n, scc, nth(2n, nx)], tail(r1));
    } else if ((((nop === 5n) || (nop === 6n)) &&
      al_truthy(xaBeX64PeepFlagsDeadNextP(tail(r1), tail(refM), 8n)) &&
      tail(refM).has(nth(2n, nx)))) {
      return cons([nop, scc, nth(2n, nx)], tail(r1));
    } else {
      return null;
    }
  }
}

/** Remove any constant-reg binding for `r` from `const-m` (zero-alloc when absent). */
export function xaBeX64PeepAlDelConst(r: unknown, al: unknown, acc: unknown): unknown {
  if (((acc === null) && (!(al_truthy(xaBeX64PeepAlHasConstP(r, al)))))) {
    return al;
  } else {
    return xaBeX64PeepAlDelConstLoop(r, al, acc);
  }
}

/** Return true for single-value AIR runtime helpers guaranteed to return with `gs:[224] == 0`. */
export function xaBeX64PeepRtSvP(lbl: unknown): unknown {
  return (
    stringp(lbl)
      ? (
        (al_len(lbl) >= 6n)
          ? (
            (al_at(lbl, 0n) === 114n)
              ? (
                (al_at(lbl, 1n) === 116n)
                  ? (
                    (al_at(lbl, 2n) === 95n)
                      ? (() => {
                        switch (al_at(lbl, 3n)) {
                          case 97n:
                          {
                            return (al_equal(lbl, "rt_add2") || al_equal(lbl, "rt_add2_fold"));
                          }
                          case 98n:
                          {
                            return (
                              al_equal(lbl, "rt_b_vec_ref") ||
                              (
                                al_equal(lbl, "rt_b_at") ||
                                (
                                  al_equal(lbl, "rt_b_cons") ||
                                  (
                                    al_equal(lbl, "rt_b_equal") ||
                                    (
                                      al_equal(lbl, "rt_b_bytes_skip_ws") ||
                                      (
                                        al_equal(lbl, "rt_b_bytes_find_html_special") ||
                                        (
                                          al_equal(lbl, "rt_b_bytes_scan_atom") ||
                                          (
                                            al_equal(lbl, "rt_b_bytes_find_byte") ||
                                            (
                                              al_equal(lbl, "rt_b_map_get") ||
                                              (
                                                al_equal(lbl, "rt_b_map_put") ||
                                                (
                                                  al_equal(lbl, "rt_b_map_get_id_sub") ||
                                                  (
                                                    al_equal(lbl, "rt_b_map_get_sym_raw") ||
                                                    (
                                                      al_equal(lbl, "rt_b_map_has_sym_raw") ||
                                                      (
                                                        al_equal(lbl, "rt_b_map_get_str_sub") ||
                                                        (al_equal(lbl, "rt_b_reverse") || al_equal(lbl, "rt_b_substring"))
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
                          case 99n:
                          {
                            return al_equal(lbl, "rt_cmp");
                          }
                          case 100n:
                          {
                            return al_equal(lbl, "rt_div2");
                          }
                          case 101n:
                          {
                            return al_equal(lbl, "rt_equal_bool");
                          }
                          case 102n:
                          {
                            return al_equal(lbl, "rt_fbip_reverse");
                          }
                          case 109n:
                          {
                            return (al_equal(lbl, "rt_mul2") || (al_equal(lbl, "rt_mod2") || al_equal(lbl, "rt_mul2_fold")));
                          }
                          case 110n:
                          {
                            return al_equal(lbl, "rt_neg");
                          }
                          case 115n:
                          {
                            return (
                              al_equal(lbl, "rt_sub2") ||
                              (
                                al_equal(lbl, "rt_str_append2") ||
                                (
                                  al_equal(lbl, "rt_sub2_fold") ||
                                  (al_equal(lbl, "rt_str_range_to_sym") || al_equal(lbl, "rt_str_range_to_str"))
                                )
                              )
                            );
                          }
                          default:
                          {
                            return null;
                          }
                        }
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
  );
}

/** Fold `(148 r base idx sc disp)` (`lea-sib`) + following load `(2/38/135 r r disp2)` into one direct SIB load. */
export function xaBeX64PeepFoldLeasibLoad(ins: unknown, ins1: unknown): unknown {
  const r = nth(1n, ins);
  const base = nth(2n, ins);
  const idx = nth(3n, ins);
  const sc = nth(4n, ins);
  const op1 = head(ins1);
  const sop = (((op1 === 2n) && (sc === 3n)) ? 44n : (((op1 === 2n) && (sc === 0n)) ? 187n : (((op1 === 135n) && (sc === 2n)) ? 42n : (((op1 === 135n) && (sc === 0n)) ? 247n : (((op1 === 261n) && (sc === 2n)) ? 120n : (((op1 === 245n) && (sc === 0n)) ? 246n : (((op1 === 38n) && (sc === 0n)) ? 40n : 0n)))))));
  if (((!(sop === 0n)) &&
    (nth(1n, ins1) === r) &&
    (nth(2n, ins1) === r) &&
    al_truthy(xaBeX64SibRegsOkP(base, idx)))) {
    const sum_2 = (nth(5n, ins) + nth(3n, ins1));
    if ((al_truthy(xaBeX64I32Fits(sum_2)) && (!(((base === 5n) || (idx === 5n)) && (sum_2 < 0n))))) {
      if ((sum_2 === 0n)) {
        return [sop, r, base, idx];
      } else {
        return [sop, r, base, idx, sum_2];
      }
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Return true when `(1 d s)` immediately precedes `(7 tgt)`, `(8 tgt)`, or `(0 tgt)` (past markers) whose
 * precomputed `pred-m` entry relies on that copy edge (including post-`subst-ins` `copy-root` sources), so
 * rewriting `(1 d s)` to `(4 d sc)` would break R1 copy tracking.
 */
// local
function xaBeX64PeepPredCopyP(d: bigint, s: bigint, xs: unknown, copyM: unknown, backM: unknown): unknown {
  if (((xs === null) || (!vecp(backM)) || (al_len(backM) <= 1n))) {
    return null;
  } else if (al_truthy((() => {
    const op = head(head(xs));
    return (al_bool((op === 51n)) || al_bool((op === 191n)));
  })())) {
    return xaBeX64PeepPredCopyP(d, s, tail(xs), copyM, backM);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const pm = al_vec_ref(backM, 1n);
    return (
      (!(pm === null))
        ? (
          ((op === 7n) || (op === 8n) || (op === 0n))
            ? (() => {
              const fact = (pm.get(head(tail(ins))) ?? null);
              return (
                pairp(fact)
                  ? (
                    al_eq(head(fact), sym("copy"))
                      ? (() => {
                        const fd = head(tail(fact));
                        const fs = tail(tail(fact));
                        return (
                          (
                            al_bool((fd === d)) &&
                            (al_bool((fs === s)) || al_bool((xaBeX64PeepCopyRoot(fs, copyM, 4n) === s)))
                          ) ||
                          (
                            al_bool((op === 0n)) &&
                            (
                              al_bool((fs === d)) &&
                              (al_bool((fd === s)) || al_bool((xaBeX64PeepCopyRoot(fd, copyM, 4n) === s)))
                            )
                          )
                        );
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
}

/**
 * Return true when register `d` feeds a nearby fixnum tag guard (`or`/`test`/`and` with 7) before being
 * overwritten or crossing control flow, so `(1 d s)` keeps its copy link for R1 verification.
 */
// local
function xaBeX64PeepFeedsFxGuardP(d: bigint, xs: unknown, fuel: bigint): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 25n) && ((nth(1n, ins) === d) || (nth(2n, ins) === d)))) {
      return true;
    } else if ((((op === 13n) || (op === 31n)) && (nth(1n, ins) === d) && al_equal(nth(2n, ins), 7n))) {
      return true;
    } else if (((op === 0n) ||
      (op === 5n) ||
      (op === 6n) ||
      (op === 7n) ||
      (op === 8n) ||
      (op === 9n) ||
      (op === 21n) ||
      (op === 75n) ||
      (op === 186n))) {
      return null;
    } else if (al_truthy(xaBeX64PeepOverwritesGprP(ins, d))) {
      return null;
    } else {
      return xaBeX64PeepFeedsFxGuardP(d, tail(xs), al_wrap((fuel - 1n)));
    }
  }
}

/**
 * Forward streaming x86-64 peephole with constant-reg propagation (`const-m`), copy propagation (including
 * exact intersection across forward-only local CFG edges via `back-m`/`edge-cm`), redundant cmp/test/mov/reload/store
 * elimination, 3-op mov+add/lea+add -> lea/lea-sib, lea-sib+load -> SIB load, lea-rip+mov-rm -> mov-rrip, and branch cleanup.
 * True when `r11` was just loaded from a positive caller-stack slot `[rbp + >=16]` within the last `steps` emitted ops
 * AND the private spill slot `[rbp + off]` has >= 2 loads in `rem` (so the store stays alive and `r11` must stay dead
 * after the store for Wave 4A-3 spilled-home verification, while single-use slots still promote cleanly to `r11`).
 */
// local
function xaBeX64PeepSlotMultiLoadP(xs: unknown, off: unknown, cnt: unknown): unknown {
  if ((cnt >= 2n)) {
    return true;
  } else if ((xs === null)) {
    return null;
  } else {
    const x = head(xs);
    const op = head(x);
    if (((op === 2n) && al_equal(nth(2n, x), 5n) && al_equal(nth(3n, x), off))) {
      return xaBeX64PeepSlotMultiLoadP(tail(xs), off, al_wrap((cnt + 1n)));
    } else {
      return xaBeX64PeepSlotMultiLoadP(tail(xs), off, cnt);
    }
  }
}

// local
function xaBeX64PeepStkR11P(xs: unknown, steps: unknown, rem: unknown, off: unknown): unknown {
  if (((xs === null) || (steps <= 0n))) {
    return null;
  } else {
    const x = head(xs);
    const op = head(x);
    if ((op === 50n)) {
      return xaBeX64PeepStkR11P(tail(xs), steps, rem, off);
    } else if ((((op === 2n) || (op === 38n) || (op === 135n)) &&
      al_equal(nth(1n, x), 11n) &&
      al_equal(nth(2n, x), 5n) &&
      numberp(nth(3n, x)) &&
      (nth(3n, x) >= 16n))) {
      return xaBeX64PeepSlotMultiLoadP(rem, off, 0n);
    } else if (((op === 0n) || (op === 5n) || (op === 6n) || (op === 7n) || (op === 8n))) {
      return null;
    } else {
      return xaBeX64PeepStkR11P(tail(xs), al_wrap((steps - 1n)), rem, off);
    }
  }
}

export function xaBeX64PeepRunEx(xs: unknown, refM: unknown, safeSlotMin: unknown, hasJtblP: unknown, copyM: unknown, andM: unknown, slotM: unknown, constM: unknown, lastFlags: unknown, backM: unknown, edgeCm: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins0 = head(xs);
    const ins = xaBeX64PeepSubstIns(ins0, copyM);
    const r1 = tail(xs);
    const op = head(ins);
    switch (op) {
      case 0n:
      {
        return xaBeX64PeepArm0(ins, r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
      }
      case 51n:
      case 191n:
      {
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, cons(ins, acc));
      }
      case 1n:
      {
        return xaBeX64PeepArm1(ins, r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
      }
      case 2n:
      {
        return xaBeX64PeepArm2(ins, r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
      }
      default:
      {
        return xaBeX64PeepRunExTail(ins, op, r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
      }
    }
  }
}

/** Dispatch remaining (less-common) opcode arms of `xa-be-x64-peep-run-ex` to keep the main dispatcher under 150 LOC. */
export function xaBeX64PeepRunExTail(ins: unknown, op: unknown, r1: unknown, refM: unknown, safeSlotMin: unknown, hasJtblP: unknown, copyM: unknown, andM: unknown, slotM: unknown, constM: unknown, lastFlags: unknown, backM: unknown, edgeCm: unknown, acc: unknown): unknown {
  switch (op) {
    case 3n:
    {
      const base = head(tail(ins));
      const off = nth(2n, ins);
      const r = nth(3n, ins);
      if ((!(base === 5n))) {
        const rc = ((constM === null) ? null : xaBeX64PeepAlGet(r, constM));
        const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(-1n, constM, null));
        if ((numberp(rc) && al_truthy(xaBeX64I32Fits(rc)))) {
          return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, km1, lastFlags, backM, edgeCm, cons([142n, base, off, rc], acc));
        } else {
          return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, km1, lastFlags, backM, edgeCm, cons(ins, acc));
        }
      } else if (((off < 0n) && (off >= safeSlotMin))) {
        const cached = ((slotM === null) ? null : xaBeX64PeepAlGet(off, slotM));
        if (((!(cached === null)) && (cached === r))) {
          return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
        } else {
          const sm0 = ((slotM === null) ? null : xaBeX64PeepAlDelSlotOverlap(off, 8n, slotM, null));
          const sm1 = (
            ((r === 5n) || ((r === 11n) && al_truthy(xaBeX64PeepStkR11P(acc, 6n, r1, off))))
              ? sm0
              : cons(cons(off, r), sm0)
          );
          return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, sm1, constM, lastFlags, backM, edgeCm, cons(ins, acc));
        }
      } else {
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, null, constM, lastFlags, backM, edgeCm, cons(ins, acc));
      }
    }
    case 4n:
    {
      const r = head(tail(ins));
      const imm = nth(2n, ins);
      const curK = ((constM === null) ? null : xaBeX64PeepAlGet(r, constM));
      const cmovK = (
        ((r === 11n) &&
          pairp(r1) &&
          (head(head(r1)) === 76n) &&
          (nth(3n, head(r1)) === 11n) &&
          (!(constM === null)))
          ? (() => {
            const kr = xaBeX64PeepFindConstReg(imm, constM, 11n);
            if (((kr >= 0n) &&
              (!(kr === nth(2n, head(r1)))) &&
              al_truthy(xaBeX64PeepDeadAfterP(11n, tail(r1), 8n)))) {
              return kr;
            } else {
              return -1n;
            }
          })()
          : -1n
      );
      if (((!(curK === null)) && al_equal(curK, imm))) {
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
      } else if ((cmovK >= 0n)) {
        const cins = head(r1);
        return xaBeX64PeepRunEx(cons([76n, nth(1n, cins), nth(2n, cins), cmovK], tail(r1)), refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
      } else {
        const cm1 = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(r, copyM, null));
        const am1 = ((andM === null) ? null : xaBeX64PeepAlDelAnd(r, andM, null));
        const sm1 = xaBeX64PeepAlXferSlotReg(r, copyM, slotM);
        const km0 = ((constM === null) ? null : xaBeX64PeepAlDelConst(r, constM, null));
        const km1 = (((r === 4n) || (r === 5n)) ? km0 : cons(cons(r, imm), km0));
        if ((al_equal(imm, 0n) && al_truthy(xaBeX64PeepFlagsDeadNextP(r1, tail(refM), 8n)))) {
          return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, cons(sym("logic"), r), backM, edgeCm, cons([163n, r, r], acc));
        } else {
          return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, xaBeX64PeepFlagsOnDef(lastFlags, r), backM, edgeCm, cons(ins, acc));
        }
      }
    }
    case 5n:
    {
      return xaBeX64PeepArm5(ins, r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
    }
    case 6n:
    {
      const ecm1 = xaBeX64PeepRecordEdgeEx(nth(2n, ins), copyM, slotM, constM, backM, edgeCm);
      return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, ecm1, cons(ins, acc));
    }
    case 7n:
    {
      if (al_truthy(xaBeX64PeepLeadingLblP(r1, head(tail(ins))))) {
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
      } else if ((pairp(acc) &&
        (head(head(acc)) === 5n) &&
        al_truthy(xaBeX64PeepLocalLblP(head(tail(ins)))) &&
        al_truthy(xaBeX64PeepLeadingLblP(r1, nth(2n, head(acc)))))) {
        const inv = [5n, xaBeX64InvertCc(nth(1n, head(acc))), head(tail(ins))];
        const ecm1 = xaBeX64PeepRecordEdgeEx(head(tail(ins)), copyM, slotM, constM, backM, edgeCm);
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, null, null, null, null, null, backM, ecm1, cons(inv, tail(acc)));
      } else {
        const ecm1 = xaBeX64PeepRecordEdgeEx(head(tail(ins)), copyM, slotM, constM, backM, edgeCm);
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, null, null, null, null, null, backM, ecm1, cons(ins, acc));
      }
    }
    case 8n:
    {
      const ecm1 = xaBeX64PeepRecordEdgeEx(head(tail(ins)), copyM, slotM, constM, backM, edgeCm);
      return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, null, null, null, null, null, backM, ecm1, cons(ins, acc));
    }
    case 10n:
    {
      const r = head(tail(ins));
      const imm = nth(2n, ins);
      if (((!(lastFlags === null)) &&
        al_eq(head(lastFlags), sym("cmp-ri")) &&
        (nth(1n, lastFlags) === r) &&
        al_equal(nth(2n, lastFlags), imm))) {
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
      } else {
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, [sym("cmp-ri"), r, imm], backM, edgeCm, cons(ins, acc));
      }
    }
    case 13n:
    {
      const r = head(tail(ins));
      const imm = nth(2n, ins);
      if (((!(lastFlags === null)) &&
        al_eq(head(lastFlags), sym("test-ri")) &&
        (nth(1n, lastFlags) === r) &&
        al_equal(nth(2n, lastFlags), imm))) {
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
      } else {
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, [sym("test-ri"), r, imm], backM, edgeCm, cons(ins, acc));
      }
    }
    case 22n:
    {
      const a = head(tail(ins));
      const b = nth(2n, ins);
      const bc = ((constM === null) ? null : xaBeX64PeepAlGet(b, constM));
      const sw = (
        (numberp(bc) && al_truthy(xaBeX64I32Fits(bc)))
          ? null
          : xaBeX64PeepTrySwapCmp(a, b, r1, refM, lastFlags)
      );
      if ((numberp(bc) && al_truthy(xaBeX64I32Fits(bc)))) {
        return xaBeX64PeepRunEx(cons([10n, a, bc], r1), refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
      } else if (((!(lastFlags === null)) &&
        al_eq(head(lastFlags), sym("cmp-rr")) &&
        (nth(1n, lastFlags) === a) &&
        (nth(2n, lastFlags) === b))) {
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
      } else if ((!(sw === null))) {
        return xaBeX64PeepRunEx(cons(head(sw), tail(sw)), refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
      } else {
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, [sym("cmp-rr"), a, b], backM, edgeCm, cons(ins, acc));
      }
    }
    case 28n:
    {
      const a = head(tail(ins));
      const b = nth(2n, ins);
      if (((!(lastFlags === null)) &&
        (a === b) &&
        al_eq(head(lastFlags), sym("logic")) &&
        (tail(lastFlags) === a))) {
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
      } else if (((!(lastFlags === null)) &&
        al_eq(head(lastFlags), sym("test-rr")) &&
        (((nth(1n, lastFlags) === a) && (nth(2n, lastFlags) === b)) ||
          ((nth(1n, lastFlags) === b) && (nth(2n, lastFlags) === a))))) {
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
      } else {
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, [sym("test-rr"), a, b], backM, edgeCm, cons(ins, acc));
      }
    }
    case 15n:
    {
      const r = head(tail(ins));
      const lbl = nth(2n, ins);
      const fold = (
        pairp(r1) &&
        (
          al_bool((head(head(r1)) === 2n)) &&
          (
            al_bool((nth(1n, head(r1)) === r)) &&
            (al_bool((nth(2n, head(r1)) === r)) && al_bool((nth(3n, head(r1)) === 0n)))
          )
        )
      );
      const cm1 = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(r, copyM, null));
      const am1 = ((andM === null) ? null : xaBeX64PeepAlDelAnd(r, andM, null));
      const sm1 = xaBeX64PeepAlXferSlotReg(r, copyM, slotM);
      const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(r, constM, null));
      const lf1 = xaBeX64PeepFlagsOnDef(lastFlags, r);
      return xaBeX64PeepRunEx((al_truthy(fold) ? tail(r1) : r1), refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, lf1, backM, edgeCm, cons((al_truthy(fold) ? [16n, r, lbl] : ins), acc));
    }
    case 14n:
    {
      return xaBeX64PeepArm14(ins, r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
    }
    case 148n:
    {
      const fls = (pairp(r1) ? xaBeX64PeepFoldLeasibLoad(ins, head(r1)) : null);
      const d = ((fls === null) ? head(tail(ins)) : nth(1n, fls));
      const cm1 = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
      const am1 = ((andM === null) ? null : xaBeX64PeepAlDelAnd(d, andM, null));
      const sm1 = (
        ((fls === null) && ((nth(2n, ins) === 5n) || (nth(3n, ins) === 5n)))
          ? null
          : xaBeX64PeepAlXferSlotReg(d, copyM, slotM)
      );
      const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(d, constM, null));
      const lf1 = xaBeX64PeepFlagsOnDef(lastFlags, d);
      return xaBeX64PeepRunEx(((fls === null) ? r1 : tail(r1)), refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, lf1, backM, edgeCm, cons(((fls === null) ? ins : fls), acc));
    }
    case 145n:
    {
      return xaBeX64PeepArm145(ins, r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
    }
    default:
    {
      return xaBeX64PeepRunExTailB(ins, op, r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
    }
  }
}

/**
 * Sign-extend an integer immediate `v` to sub-64-bit AIR width `wty` ("i8"/"i16"/"i32"), matching `movsx`
 * (normalizes negative `mod` remainders so negative fixnums and BigInts match 2's-complement bit truncation).
 */
export function xaBeX64FoldTruncImm(v: unknown, wty: unknown): unknown {
  if (al_equal(wty, "i8")) {
    const b = al_mod(v, 256n);
    const u = ((b < 0n) ? (b + 256n) : b);
    if ((u >= 128n)) {
      return (u - 256n);
    } else {
      return u;
    }
  } else if (al_equal(wty, "i16")) {
    const b = al_mod(v, 65536n);
    const u = ((b < 0n) ? (b + 65536n) : b);
    if ((u >= 32768n)) {
      return (u - 65536n);
    } else {
      return u;
    }
  } else if (al_equal(wty, "i32")) {
    const b = al_mod(v, 4294967296n);
    const u = ((b < 0n) ? (b + 4294967296n) : b);
    if ((u >= 2147483648n)) {
      return (u - 4294967296n);
    } else {
      return u;
    }
  } else {
    return v;
  }
}

/** True when `op` is a narrow memory store whose width (8/16/32) is at most `w`, so it only reads the low bits. */
// local
function xaBeX64PeepNarrowStoreP(op: unknown, w: unknown): unknown {
  return (
    (al_bool((op === 39n)) && al_bool((w >= 8n))) ||
    (
      (al_bool((op === 144n)) && al_bool((w >= 16n))) ||
      (al_bool((op === 136n)) && al_bool((w >= 32n)))
    )
  );
}

/** True when GPR `d` is neither a multi-value return register (rax/rcx/rdx/r8) nor callee-saved/frame/stack reg. */
// local
function xaBeX64PeepDeadAtRetP(d: unknown): unknown {
  return (
    al_bool((!(d === 0n))) &&
    (
      al_bool((!(d === 1n))) &&
      (
        al_bool((!(d === 2n))) &&
        (
          al_bool((!(d === 8n))) &&
          (
            al_bool((!(d === 3n))) &&
            (
              al_bool((!(d === 4n))) &&
              (
                al_bool((!(d === 5n))) &&
                (
                  al_bool((!(d === 12n))) &&
                  (al_bool((!(d === 13n))) && (al_bool((!(d === 14n))) && al_bool((!(d === 15n)))))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** True when GPR `d` is immediately dead (overwritten without being read, or function returns with d dead) in `xs`. */
// local
function xaBeX64PeepDeadAfterP(d: unknown, xs: unknown, fuel: bigint): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((op === 21n)) {
      return xaBeX64PeepDeadAtRetP(d);
    } else if ((op === 4n)) {
      if ((head(tail(ins)) === d)) {
        return true;
      } else {
        return xaBeX64PeepDeadAfterP(d, tail(xs), al_wrap((fuel - 1n)));
      }
    } else if ((((op === 27n) || (op === 163n)) && (head(tail(ins)) === nth(2n, ins)))) {
      if ((head(tail(ins)) === d)) {
        return true;
      } else {
        return xaBeX64PeepDeadAfterP(d, tail(xs), al_wrap((fuel - 1n)));
      }
    } else if (((op === 1n) ||
      (op === 2n) ||
      (op === 14n) ||
      (op === 38n) ||
      (op === 135n) ||
      (op === 143n) ||
      (op === 245n) ||
      (op === 261n))) {
      if (((head(tail(ins)) === d) && (!(nth(2n, ins) === d)))) {
        return true;
      } else if ((nth(2n, ins) === d)) {
        return null;
      } else {
        return xaBeX64PeepDeadAfterP(d, tail(xs), al_wrap((fuel - 1n)));
      }
    } else if (((op === 40n) ||
      (op === 42n) ||
      (op === 44n) ||
      (op === 148n) ||
      (op === 187n) ||
      (op === 246n) ||
      (op === 247n))) {
      if (((head(tail(ins)) === d) && (!(nth(2n, ins) === d)) && (!(nth(3n, ins) === d)))) {
        return true;
      } else if (((nth(2n, ins) === d) || (nth(3n, ins) === d))) {
        return null;
      } else {
        return xaBeX64PeepDeadAfterP(d, tail(xs), al_wrap((fuel - 1n)));
      }
    } else if (((op === 10n) ||
      (op === 11n) ||
      (op === 12n) ||
      (op === 13n) ||
      (op === 31n) ||
      (op === 32n) ||
      (op === 33n) ||
      (op === 34n) ||
      (op === 35n) ||
      (op === 36n))) {
      if (((head(tail(ins)) === d) || (!(numberp(nth(2n, ins)))))) {
        return null;
      } else {
        return xaBeX64PeepDeadAfterP(d, tail(xs), al_wrap((fuel - 1n)));
      }
    } else if (((op === 39n) || (op === 136n) || (op === 144n) || (op === 3n))) {
      if (((head(tail(ins)) === d) || (nth(3n, ins) === d))) {
        return null;
      } else {
        return xaBeX64PeepDeadAfterP(d, tail(xs), al_wrap((fuel - 1n)));
      }
    } else if ((op === 150n)) {
      return xaBeX64PeepDeadAfterP(d, tail(xs), al_wrap((fuel - 1n)));
    } else if ((op === 142n)) {
      if ((head(tail(ins)) === d)) {
        return null;
      } else {
        return xaBeX64PeepDeadAfterP(d, tail(xs), al_wrap((fuel - 1n)));
      }
    } else {
      return null;
    }
  }
}

/**
 * Try to eliminate `(189 d s)` + `(1 r d)` (e.g. `tzcnt rsi, rcx; mov rcx, rsi`) by targeting `r` directly and
 * substituting straight-line uses of `d` -> `r` until `d` dies (ret/overwrite) before `r` is modified.
 * Returns the rewritten tail `(cons (list 189 r s) rest')` or nil.
 */
// local
function xaBeX64PeepTzcntCoal(d: unknown, s: unknown, r: unknown, rest: unknown, fuel: bigint, acc: unknown): unknown {
  if (((rest === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(rest);
    const op = head(ins);
    if (((op === 21n) && al_truthy(xaBeX64PeepDeadAtRetP(d)))) {
      return xaRevPrepend(cons(ins, acc), tail(rest));
    } else if (((op === 0n) ||
      (op === 5n) ||
      (op === 6n) ||
      (op === 7n) ||
      (op === 8n) ||
      (op === 9n) ||
      (op === 59n) ||
      (op === 60n))) {
      return null;
    } else if (((op === 4n) && (!(head(tail(ins)) === r)))) {
      if ((head(tail(ins)) === d)) {
        return xaRevPrepend(acc, rest);
      } else {
        return xaBeX64PeepTzcntCoal(d, s, r, tail(rest), al_wrap((fuel - 1n)), cons(ins, acc));
      }
    } else if ((((op === 57n) || (op === 58n) || (op === 67n)) &&
      (!(d === 1n)) &&
      (!(r === 1n)) &&
      (!(head(tail(ins)) === r)) &&
      (!(head(tail(ins)) === d)))) {
      return xaBeX64PeepTzcntCoal(d, s, r, tail(rest), al_wrap((fuel - 1n)), cons(ins, acc));
    } else if ((((op === 34n) || (op === 35n) || (op === 36n) || (op === 11n) || (op === 12n)) &&
      (!(head(tail(ins)) === r)) &&
      (!(head(tail(ins)) === d)))) {
      return xaBeX64PeepTzcntCoal(d, s, r, tail(rest), al_wrap((fuel - 1n)), cons(ins, acc));
    } else if (((op === 1n) && (!(head(tail(ins)) === r)) && (!(head(tail(ins)) === d)))) {
      const s2 = ((nth(2n, ins) === d) ? r : nth(2n, ins));
      return xaBeX64PeepTzcntCoal(d, s, r, tail(rest), al_wrap((fuel - 1n)), cons([1n, head(tail(ins)), s2], acc));
    } else if ((((op === 23n) || (op === 24n) || (op === 25n) || (op === 26n) || (op === 27n)) &&
      (!(head(tail(ins)) === r)) &&
      (!(head(tail(ins)) === d)))) {
      const s2 = ((nth(2n, ins) === d) ? r : nth(2n, ins));
      return xaBeX64PeepTzcntCoal(d, s, r, tail(rest), al_wrap((fuel - 1n)), cons([op, head(tail(ins)), s2], acc));
    } else if ((((op === 188n) || (op === 45n)) && (!(nth(1n, ins) === d)) && (!(nth(2n, ins) === d)))) {
      const sv = ((nth(3n, ins) === d) ? r : nth(3n, ins));
      const nins = (
        pairp(tail(tail(tail(tail(ins)))))
          ? [op, nth(1n, ins), nth(2n, ins), sv, nth(4n, ins)]
          : [op, nth(1n, ins), nth(2n, ins), sv]
      );
      return xaBeX64PeepTzcntCoal(d, s, r, tail(rest), al_wrap((fuel - 1n)), cons(nins, acc));
    } else if (((op === 148n) && (!(head(tail(ins)) === r)) && (!(head(tail(ins)) === d)))) {
      const b = ((nth(2n, ins) === d) ? r : nth(2n, ins));
      const ix = ((nth(3n, ins) === d) ? r : nth(3n, ins));
      if ((ix === 4n)) {
        return null;
      } else {
        return xaBeX64PeepTzcntCoal(d, s, r, tail(rest), al_wrap((fuel - 1n)), cons([148n, head(tail(ins)), b, ix, nth(4n, ins), nth(5n, ins)], acc));
      }
    } else {
      return null;
    }
  }
}

/** `(145 w d s)` arm: drop redundant movsx before narrow stores (or 8-bit `and 255`) by forwarding `s` directly. */
export function xaBeX64PeepArm145(ins: unknown, r1: unknown, refM: unknown, safeSlotMin: unknown, hasJtblP: unknown, copyM: unknown, andM: unknown, slotM: unknown, constM: unknown, lastFlags: unknown, backM: unknown, edgeCm: unknown, acc: unknown): unknown {
  const w = head(tail(ins));
  const d = nth(2n, ins);
  const s = nth(3n, ins);
  const sk = xaBeX64Peep145Skip(w, d, s, r1, acc, refM);
  if ((!(sk === null))) {
    return xaBeX64PeepRunEx((al_eq(sk, sym("drop2")) ? tail(r1) : r1), refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
  } else if ((pairp(r1) &&
    (!(s === 4n)) &&
    (!(s === 5n)) &&
    al_truthy(xaBeX64PeepNarrowStoreP(head(head(r1)), w)) &&
    (nth(3n, head(r1)) === d) &&
    (!(nth(1n, head(r1)) === d)))) {
    const stIns = head(r1);
    const nst = [head(stIns), nth(1n, stIns), nth(2n, stIns), s];
    if (al_truthy(xaBeX64PeepDeadAfterP(d, tail(r1), 4n))) {
      return xaBeX64PeepRunEx(cons(nst, tail(r1)), refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
    } else {
      const cm1 = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
      const am1 = ((andM === null) ? null : xaBeX64PeepAlDelAnd(d, andM, null));
      const sm1 = xaBeX64PeepAlXferSlotReg(d, copyM, slotM);
      const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(d, constM, null));
      const lf1 = xaBeX64PeepFlagsOnDef(lastFlags, d);
      return xaBeX64PeepRunEx(cons(nst, tail(r1)), refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, lf1, backM, edgeCm, cons(ins, acc));
    }
  } else {
    const cm1 = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
    const am1 = ((andM === null) ? null : xaBeX64PeepAlDelAnd(d, andM, null));
    const sm1 = xaBeX64PeepAlXferSlotReg(d, copyM, slotM);
    const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(d, constM, null));
    const lf1 = xaBeX64PeepFlagsOnDef(lastFlags, d);
    return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, lf1, backM, edgeCm, cons(ins, acc));
  }
}

/** `(189 d s)` arm: coalesce `(189 d s)` + `(1 r d)` into `(189 r s)` when `d` dies before `r` changes. */
export function xaBeX64PeepArm189(ins: unknown, r1: unknown, refM: unknown, safeSlotMin: unknown, hasJtblP: unknown, copyM: unknown, andM: unknown, slotM: unknown, constM: unknown, lastFlags: unknown, backM: unknown, edgeCm: unknown, acc: unknown): unknown {
  const d = head(tail(ins));
  const s = nth(2n, ins);
  const coal = (
    (pairp(r1) &&
      (head(head(r1)) === 1n) &&
      (nth(2n, head(r1)) === d) &&
      al_truthy((() => {
        const r = head(tail(head(r1)));
        return (al_bool((!(r === d))) && (al_bool((!(r === 4n))) && al_bool((!(r === 5n)))));
      })()))
      ? xaBeX64PeepTzcntCoal(d, s, head(tail(head(r1))), tail(r1), 12n, null)
      : null
  );
  if ((!(coal === null))) {
    const r = head(tail(head(r1)));
    const acc0 = (
      ((!(d === s)) &&
        pairp(acc) &&
        (head(head(acc)) === 163n) &&
        (head(tail(head(acc))) === d) &&
        (nth(2n, head(acc)) === d))
        ? tail(acc)
        : acc
    );
    const acc1 = ((r === s) ? acc0 : cons([163n, r, r], acc0));
    const cm1 = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(r, xaBeX64PeepAlDelCopy(d, copyM, null), null));
    const am1 = ((andM === null) ? null : xaBeX64PeepAlDelAnd(r, xaBeX64PeepAlDelAnd(d, andM, null), null));
    const sm1 = (
      (slotM === null)
        ? null
        : xaBeX64PeepAlDelSlotReg(r, xaBeX64PeepAlDelSlotReg(d, slotM, null), null)
    );
    const km1 = (
      (constM === null)
        ? null
        : xaBeX64PeepAlDelConst(r, xaBeX64PeepAlDelConst(d, constM, null), null)
    );
    return xaBeX64PeepRunEx(coal, refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, null, backM, edgeCm, cons([189n, r, s], acc1));
  } else {
    const cm1 = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
    const am1 = ((andM === null) ? null : xaBeX64PeepAlDelAnd(d, andM, null));
    const sm1 = ((slotM === null) ? null : xaBeX64PeepAlDelSlotReg(d, slotM, null));
    const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(d, constM, null));
    return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, null, backM, edgeCm, cons(ins, acc));
  }
}

/**
 * Fold `(34 d k)` (`shl d, k`, k in 1..3) + optional `(11 d imm)` / `(14 t d imm)` + optional independent
 * stack reload `(2 tmp 5 off)` + `(148 dst b idx 0 disp2)` into one scaled `lea-sib` `(148 dst b d k disp)`
 * when `d` (and `t`) and flags are dead after the `lea-sib`. Returns `(cons emitted-list rest)` or nil.
 */
// local
function xaBeX64PeepFoldShlLeasib(ins: unknown, r1: unknown, refM: unknown): unknown {
  const d = head(tail(ins));
  const k = nth(2n, ins);
  if (((r1 === null) || (!numberp(k)) || (k < 1n) || (k > 3n) || (d === 4n) || (d === 5n))) {
    return null;
  } else {
    const ins1 = head(r1);
    const op1 = head(ins1);
    if (((op1 === 148n) && (nth(4n, ins1) === 0n))) {
      const dst = nth(1n, ins1);
      const b = nth(2n, ins1);
      const i = nth(3n, ins1);
      const disp = nth(5n, ins1);
      const other = (((i === d) && (!(b === d))) ? b : (((b === d) && (!(i === d))) ? i : -1n));
      const r2 = tail(r1);
      if (((other >= 0n) &&
        (!((other === 5n) && (disp < 0n))) &&
        ((dst === d) || al_truthy(xaBeX64PeepDeadAfterP(d, r2, 8n))) &&
        al_truthy(xaBeX64PeepFlagsDeadNextP(r2, tail(refM), 16n)))) {
        return cons([[148n, dst, other, d, k, disp]], r2);
      } else {
        return null;
      }
    } else if ((pairp(tail(r1)) &&
      (((op1 === 11n) && (head(tail(ins1)) === d)) ||
        ((op1 === 14n) &&
          (nth(2n, ins1) === d) &&
          (!(head(tail(ins1)) === 4n)) &&
          (!(head(tail(ins1)) === 5n)))))) {
      const treg = head(tail(ins1));
      const imm = ((op1 === 11n) ? nth(2n, ins1) : nth(3n, ins1));
      const m1 = head(tail(r1));
      const skipLd = (
        al_bool((head(m1) === 2n)) &&
        (
          al_bool((nth(2n, m1) === 5n)) &&
          (
            al_bool((!(head(tail(m1)) === d))) &&
            (
              al_bool((!(head(tail(m1)) === treg))) &&
              (pairp(tail(tail(r1))) && al_bool((head(head(tail(tail(r1)))) === 148n)))
            )
          )
        )
      );
      const ins2 = (al_truthy(skipLd) ? head(tail(tail(r1))) : m1);
      const r3 = (al_truthy(skipLd) ? tail(tail(tail(r1))) : tail(tail(r1)));
      if ((!((head(ins2) === 148n) && (nth(4n, ins2) === 0n)))) {
        return null;
      } else {
        const dst = nth(1n, ins2);
        const b = nth(2n, ins2);
        const i = nth(3n, ins2);
        const sum_2 = (imm + nth(5n, ins2));
        const other = (((i === treg) && (!(b === treg)) && (!(b === d))) ? b : (((b === treg) && (!(i === treg)) && (!(i === d))) ? i : -1n));
        if (((other >= 0n) &&
          al_truthy(xaBeX64I32Fits(sum_2)) &&
          (!((other === 5n) && (sum_2 < 0n))) &&
          ((!al_truthy(skipLd)) || ((!(head(tail(m1)) === other)) && (!(head(tail(m1)) === dst)))) &&
          ((dst === d) || al_truthy(xaBeX64PeepDeadAfterP(d, r3, 8n))) &&
          ((treg === d) || (dst === treg) || al_truthy(xaBeX64PeepDeadAfterP(treg, r3, 8n))) &&
          al_truthy(xaBeX64PeepFlagsDeadNextP(r3, tail(refM), 16n)))) {
          return cons(
            (al_truthy(skipLd) ? [m1, [148n, dst, other, d, k, sum_2]] : [[148n, dst, other, d, k, sum_2]]),
            r3
          );
        } else {
          return null;
        }
      }
    } else {
      return null;
    }
  }
}

/**
 * True when `(31 d 65535)` immediately after `(143 d base disp)` is dead because `d` only feeds a 16-bit/8-bit
 * store `(144/39 sb sd d)` (with `sb != d`) across up to 2 pure address instructions, then `d` and flags are dead.
 */
// local
function xaBeX64PeepU16StoreDeadMaskP(d: unknown, xs: unknown, refM: unknown, fuel: bigint): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((((op === 144n) || (op === 39n)) && (nth(3n, ins) === d) && (!(nth(1n, ins) === d)))) {
      return (
        al_truthy(xaBeX64PeepDeadAfterP(d, tail(xs), 10n))
          ? xaBeX64PeepFlagsDeadNextP(tail(xs), tail(refM), 32n)
          : null
      );
    } else if ((((op === 14n) || (op === 148n)) &&
      (!(nth(1n, ins) === d)) &&
      (!(nth(2n, ins) === d)) &&
      ((op === 14n) || (!(nth(3n, ins) === d))))) {
      return xaBeX64PeepU16StoreDeadMaskP(d, tail(xs), refM, al_wrap((fuel - 1n)));
    } else {
      return null;
    }
  }
}

/** `(24 d s)` sub-rr arm: record `('cmp-rr a s)` flags when `d` was copied from an unmodified peer `a != d`. */
// local
function xaBeX64PeepArm24(ins: unknown, r1: unknown, refM: unknown, safeSlotMin: unknown, hasJtblP: unknown, copyM: unknown, andM: unknown, slotM: unknown, constM: unknown, backM: unknown, edgeCm: unknown, acc: unknown): unknown {
  const d = head(tail(ins));
  const s = nth(2n, ins);
  const a = (((copyM === null) || (d === 4n) || (d === 5n)) ? d : xaBeX64PeepCopyRoot(d, copyM, 4n));
  const lf1 = (
    ((!(a === d)) && (!(a === 4n)) && (!(a === 5n)) && (!(s === d)))
      ? [sym("cmp-rr"), a, s]
      : null
  );
  const cm1 = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
  const am1 = ((andM === null) ? null : xaBeX64PeepAlDelAnd(d, andM, null));
  const sm1 = xaBeX64PeepAlXferSlotReg(d, copyM, slotM);
  const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(d, constM, null));
  return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, lf1, backM, edgeCm, cons(ins, acc));
}

/** `(143 d base disp)` arm: drop dead `(31 d 65535)` mask when `d` only feeds a 16-bit/8-bit store. */
// local
function xaBeX64PeepArm143(ins: unknown, r1: unknown, refM: unknown, safeSlotMin: unknown, hasJtblP: unknown, copyM: unknown, andM: unknown, slotM: unknown, constM: unknown, lastFlags: unknown, backM: unknown, edgeCm: unknown, acc: unknown): unknown {
  const d = head(tail(ins));
  const dropMask = (
    (!(d === 4n))
      ? (
        (!(d === 5n))
          ? (
            pairp(r1)
              ? (
                (head(head(r1)) === 31n)
                  ? (
                    (head(tail(head(r1))) === d)
                      ? (
                        al_equal(nth(2n, head(r1)), 65535n)
                          ? xaBeX64PeepU16StoreDeadMaskP(d, tail(r1), refM, 3n)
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
  const cm1 = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
  const am1 = ((andM === null) ? null : xaBeX64PeepAlDelAnd(d, andM, null));
  const sm1 = xaBeX64PeepAlXferSlotReg(d, copyM, slotM);
  const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(d, constM, null));
  const lf1 = xaBeX64PeepFlagsOnDef(lastFlags, d);
  return xaBeX64PeepRunEx((al_truthy(dropMask) ? tail(r1) : r1), refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, lf1, backM, edgeCm, cons(ins, acc));
}

/** `(34 d k)` arm: fold shift + optional add/lea + optional stack reload + scale-0 `lea-sib` into one scaled `lea-sib`. */
// local
function xaBeX64PeepArm34(ins: unknown, r1: unknown, refM: unknown, safeSlotMin: unknown, hasJtblP: unknown, copyM: unknown, andM: unknown, slotM: unknown, constM: unknown, lastFlags: unknown, backM: unknown, edgeCm: unknown, acc: unknown): unknown {
  const fl = xaBeX64PeepFoldShlLeasib(ins, r1, refM);
  if ((!(fl === null))) {
    return xaBeX64PeepRunEx(xaAppendFast(head(fl), tail(fl)), refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
  } else {
    const d = head(tail(ins));
    const cm1 = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
    const am1 = ((andM === null) ? null : xaBeX64PeepAlDelAnd(d, andM, null));
    const sm1 = xaBeX64PeepAlXferSlotReg(d, copyM, slotM);
    const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(d, constM, null));
    return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, null, backM, edgeCm, cons(ins, acc));
  }
}

/** Continuation of `xa-be-x64-peep-run-ex-tail`: remaining opcode arms. */
export function xaBeX64PeepRunExTailB(ins: unknown, op: unknown, r1: unknown, refM: unknown, safeSlotMin: unknown, hasJtblP: unknown, copyM: unknown, andM: unknown, slotM: unknown, constM: unknown, lastFlags: unknown, backM: unknown, edgeCm: unknown, acc: unknown): unknown {
  switch (op) {
    case 76n:
    {
      const d = nth(2n, ins);
      const cm1 = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
      const am1 = ((andM === null) ? null : xaBeX64PeepAlDelAnd(d, andM, null));
      const sm1 = xaBeX64PeepAlXferSlotReg(d, copyM, slotM);
      const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(d, constM, null));
      const lf1 = xaBeX64PeepFlagsOnDef(lastFlags, d);
      return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, lf1, backM, edgeCm, cons(ins, acc));
    }
    case 140n:
    {
      const d = nth(2n, ins);
      const cm1 = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
      const am1 = ((andM === null) ? null : xaBeX64PeepAlDelAnd(d, andM, null));
      const sm1 = xaBeX64PeepAlXferSlotReg(d, copyM, slotM);
      const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(d, constM, null));
      const lf0 = xaBeX64PeepFlagsOnDef(lastFlags, d);
      if ((pairp(r1) &&
        (head(head(r1)) === 141n) &&
        (nth(1n, head(r1)) === d) &&
        (!(d === 4n)) &&
        (!(d === 5n)))) {
        return xaBeX64PeepRunEx(tail(r1), refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, [sym("setcc"), lf0, d, head(tail(ins))], backM, edgeCm, cons(head(r1), cons(ins, acc)));
      } else {
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, lf0, backM, edgeCm, cons(ins, acc));
      }
    }
    case 150n:
    {
      const off = head(tail(ins));
      const imm = nth(2n, ins);
      if (((off === 224n) && al_equal(imm, 0n))) {
        if ((!(xaBeX64PeepAlGet(-1n, constM) === null))) {
          return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
        } else {
          return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, cons(cons(-1n, true), constM), lastFlags, backM, edgeCm, cons(ins, acc));
        }
      } else if (((off >= 217n) && (off <= 231n))) {
        const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(-1n, constM, null));
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, km1, lastFlags, backM, edgeCm, cons(ins, acc));
      } else {
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, cons(ins, acc));
      }
    }
    case 71n:
    {
      const off = head(tail(ins));
      const r = nth(2n, ins);
      if (((off === 216n) &&
        (r === 11n) &&
        (!(constM === null)) &&
        (!(pairp(acc) && (head(head(acc)) === 4n) && al_equal(head(tail(head(acc))), 11n))) &&
        al_truthy((() => {
          const kv = xaBeX64PeepAlGet(11n, constM);
          return (numberp(kv) && (al_bool((!f64p(kv))) && (al_bool((kv >= 2n)) && al_bool((kv <= 8n)))));
        })()))) {
        const kv = xaBeX64PeepAlGet(11n, constM);
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, cons([150n, 216n, kv], acc));
      } else if (((off === 224n) && (!(constM === null)) && al_equal(xaBeX64PeepAlGet(r, constM), 0n))) {
        const km1 = ((!(xaBeX64PeepAlGet(-1n, constM) === null)) ? constM : cons(cons(-1n, true), constM));
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, km1, lastFlags, backM, edgeCm, cons(ins, acc));
      } else if (((off >= 217n) && (off <= 231n))) {
        const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(-1n, constM, null));
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, km1, lastFlags, backM, edgeCm, cons(ins, acc));
      } else {
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, cons(ins, acc));
      }
    }
    case 17n:
    {
      const cm1 = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(11n, copyM, null));
      const am1 = ((andM === null) ? null : xaBeX64PeepAlDelAnd(11n, andM, null));
      const sm1 = xaBeX64PeepAlXferSlotReg(11n, copyM, slotM);
      const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(11n, constM, null));
      const lf1 = xaBeX64PeepFlagsOnDef(lastFlags, 11n);
      return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, lf1, backM, edgeCm, cons(ins, acc));
    }
    case 79n:
    case 94n:
    case 95n:
    case 97n:
    case 114n:
    case 168n:
    case 196n:
    case 197n:
    case 210n:
    {
      return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, cons(ins, acc));
    }
    case 41n:
    case 43n:
    case 45n:
    case 188n:
    case 211n:
    case 248n:
    {
      const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(-1n, constM, null));
      if (((head(tail(ins)) === 5n) || (nth(2n, ins) === 5n))) {
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, null, km1, lastFlags, backM, edgeCm, cons(ins, acc));
      } else {
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, km1, lastFlags, backM, edgeCm, cons(ins, acc));
      }
    }
    case 142n:
    {
      const base = head(tail(ins));
      const off = nth(2n, ins);
      if ((!(base === 5n))) {
        const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(-1n, constM, null));
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, km1, lastFlags, backM, edgeCm, cons(ins, acc));
      } else if (((off < 0n) && (off >= safeSlotMin))) {
        const sm1 = ((slotM === null) ? null : xaBeX64PeepAlDelSlotOverlap(off, 8n, slotM, null));
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, sm1, constM, lastFlags, backM, edgeCm, cons(ins, acc));
      } else {
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, null, constM, lastFlags, backM, edgeCm, cons(ins, acc));
      }
    }
    case 39n:
    case 136n:
    case 144n:
    case 96n:
    case 98n:
    case 115n:
    {
      if ((!(head(tail(ins)) === 5n))) {
        const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(-1n, constM, null));
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, km1, lastFlags, backM, edgeCm, cons(ins, acc));
      } else {
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, null, constM, lastFlags, backM, edgeCm, cons(ins, acc));
      }
    }
    case 25n:
    case 26n:
    case 27n:
    case 31n:
    case 32n:
    case 33n:
    {
      const d = head(tail(ins));
      const cm1 = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
      const am1 = ((andM === null) ? null : xaBeX64PeepAlDelAnd(d, andM, null));
      const sm1 = xaBeX64PeepAlXferSlotReg(d, copyM, slotM);
      const zself = (al_bool((op === 27n)) && al_bool((d === nth(2n, ins))));
      const km0 = ((constM === null) ? null : xaBeX64PeepAlDelConst(d, constM, null));
      const km1 = ((al_truthy(zself) && (!(d === 4n)) && (!(d === 5n))) ? cons(cons(d, 0n), km0) : km0);
      return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, (al_truthy(xaPeepNopP(ins)) ? null : cons(sym("logic"), d)), backM, edgeCm, cons((al_truthy(zself) ? [163n, d, d] : ins), acc));
    }
    case 11n:
    case 12n:
    {
      return xaBeX64PeepArm1112(
        ins,
        op,
        r1,
        refM,
        safeSlotMin,
        hasJtblP,
        copyM,
        andM,
        slotM,
        constM,
        lastFlags,
        backM,
        edgeCm,
        acc
      );
    }
    case 143n:
    {
      return xaBeX64PeepArm143(ins, r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
    }
    case 16n:
    case 38n:
    case 40n:
    case 42n:
    case 44n:
    case 187n:
    case 245n:
    case 246n:
    case 247n:
    case 56n:
    case 70n:
    case 80n:
    case 84n:
    case 93n:
    case 120n:
    case 132n:
    case 135n:
    case 141n:
    case 261n:
    {
      const d = head(tail(ins));
      const cm1 = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
      const am1 = ((andM === null) ? null : xaBeX64PeepAlDelAnd(d, andM, null));
      const sm1 = xaBeX64PeepAlXferSlotReg(d, copyM, slotM);
      const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(d, constM, null));
      const lf1 = xaBeX64PeepFlagsOnDef(lastFlags, d);
      return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, lf1, backM, edgeCm, cons(ins, acc));
    }
    case 77n:
    {
      const d = head(tail(ins));
      const s = nth(2n, ins);
      const imm = nth(3n, ins);
      const sc = (
        ((!(d === 4n)) &&
          (!(d === 5n)) &&
          (!(s === 4n)) &&
          (!(s === 5n)) &&
          (!((s & 7n) === 4n)) &&
          al_truthy(xaBeX64PeepFlagsDeadNextP(r1, tail(refM), 8n)))
          ? xaBeX64MulLeaSc(imm)
          : 0n
      );
      if ((sc > 0n)) {
        return xaBeX64PeepRunEx(cons([148n, d, s, s, sc, 0n], r1), refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
      } else {
        const cm1 = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
        const am1 = ((andM === null) ? null : xaBeX64PeepAlDelAnd(d, andM, null));
        const sm1 = xaBeX64PeepAlXferSlotReg(d, copyM, slotM);
        const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(d, constM, null));
        return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, null, backM, edgeCm, cons(ins, acc));
      }
    }
    case 189n:
    {
      return xaBeX64PeepArm189(ins, r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
    }
    case 34n:
    {
      return xaBeX64PeepArm34(ins, r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
    }
    case 24n:
    {
      return xaBeX64PeepArm24(ins, r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, backM, edgeCm, acc);
    }
    case 23n:
    case 29n:
    case 30n:
    case 35n:
    case 36n:
    case 37n:
    case 57n:
    case 58n:
    case 61n:
    case 62n:
    case 67n:
    case 69n:
    case 78n:
    case 137n:
    case 183n:
    case 138n:
    case 207n:
    case 139n:
    case 163n:
    {
      const d = head(tail(ins));
      const cm1 = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
      const am1 = ((andM === null) ? null : xaBeX64PeepAlDelAnd(d, andM, null));
      const sm1 = xaBeX64PeepAlXferSlotReg(d, copyM, slotM);
      const km0 = ((constM === null) ? null : xaBeX64PeepAlDelConst(d, constM, null));
      const km1 = (
        ((op === 163n) && (d === nth(2n, ins)) && (!(d === 4n)) && (!(d === 5n)))
          ? cons(cons(d, 0n), km0)
          : km0
      );
      return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, null, backM, edgeCm, cons(ins, acc));
    }
    case 9n:
    {
      const tgt = head(tail(ins));
      const svHit = al_or(
        xaBeX64PeepRtSvP(tgt),
        () => (
          vecp(backM)
            ? (
              (al_len(backM) > 3n)
                ? (() => {
                  const svm = al_vec_ref(backM, 3n);
                  return (al_bool((!(svm === null))) && al_bool(svm.has(tgt)));
                })()
                : null
            )
            : null
        )
      );
      const km1 = (al_truthy(svHit) ? [cons(-1n, true)] : null);
      return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, null, null, null, km1, null, backM, edgeCm, cons(ins, acc));
    }
    default:
    {
      return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, null, null, null, null, null, backM, edgeCm, cons(ins, acc));
    }
  }
}

/** `(0 lbl)` arm: drop unreferenced local labels and refresh alias/const/slot state at join points from edge records. */
export function xaBeX64PeepArm0(ins: unknown, r1: unknown, refM: unknown, safeSlotMin: unknown, hasJtblP: unknown, copyM: unknown, andM: unknown, slotM: unknown, constM: unknown, lastFlags: unknown, backM: unknown, edgeCm: unknown, acc: unknown): unknown {
  const lbl = head(tail(ins));
  const fallP = (
    pairp(acc)
      ? (() => {
        const pop = head(head(acc));
        return al_bool((!((pop === 7n) || (pop === 8n) || (pop === 21n) || (pop === 60n))));
      })()
      : null
  );
  const acc1 = xaBeX64PeepTrimAccLbl(acc, lbl);
  const bm = xaBeX64PeepCfgBm(backM);
  if (((!al_truthy(hasJtblP)) && al_truthy(xaBeX64PeepLocalLblP(lbl)) && (!head(refM).has(lbl)))) {
    return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, cons(ins, acc1));
  } else if (((!(bm === null)) && (!bm.has(lbl)) && al_truthy(xaBeX64PeepLocalLblP(lbl)) && edgeCm.has(lbl))) {
    const ec = (edgeCm.get(lbl) ?? null);
    const ecCm = nth(0n, ec);
    const ecSm = nth(1n, ec);
    const ecKm = nth(2n, ec);
    const cmIn = (al_truthy(fallP) ? xaBeX64PeepAlIsect(copyM, ecCm, null) : ecCm);
    const smIn = (al_truthy(fallP) ? xaBeX64PeepAlIsect(slotM, ecSm, null) : ecSm);
    const kmIn = (al_truthy(fallP) ? xaBeX64PeepAlIsect(constM, ecKm, null) : ecKm);
    return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, cmIn, null, smIn, kmIn, null, backM, edgeCm, cons(ins, acc1));
  } else if ((vecp(backM) && al_truthy(xaBeX64PeepLocalLblP(lbl)) && (!((al_vec_ref(backM, 2n)).has(lbl))))) {
    const fact = ((al_vec_ref(backM, 1n)).get(lbl) ?? null);
    if ((al_truthy(fallP) && pairp(fact) && al_eq(head(fact), sym("cold-clob")))) {
      const k = xaBeX64PeepKillMask(tail(fact), copyM, slotM);
      return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, head(k), null, tail(k), null, null, backM, edgeCm, cons(ins, acc1));
    } else {
      const ps = ((pairp(fact) && al_eq(head(fact), sym("slot"))) ? tail(fact) : null);
      const smIn = (
        (pairp(ps) &&
          (head(ps) >= safeSlotMin) &&
          ((!al_truthy(fallP)) ||
            al_truthy((() => {
              const h = xaBeX64PeepAlGet(head(ps), slotM);
              return (al_bool((!(h === null))) && al_bool((h === tail(ps))));
            })())))
          ? [ps]
          : null
      );
      const pc = ((pairp(fact) && al_eq(head(fact), sym("copy"))) ? tail(fact) : null);
      const cmIn = (
        (pairp(pc) &&
          ((!al_truthy(fallP)) ||
            al_truthy((() => {
              const h1 = xaBeX64PeepAlGet(head(pc), copyM);
              const h2 = xaBeX64PeepAlGet(tail(pc), copyM);
              return (
                (al_bool((!(h1 === null))) && al_bool((h1 === tail(pc)))) ||
                (al_bool((!(h2 === null))) && al_bool((h2 === head(pc))))
              );
            })())))
          ? [pc]
          : null
      );
      return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, cmIn, null, smIn, null, null, backM, edgeCm, cons(ins, acc1));
    }
  } else {
    return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, null, null, null, null, null, backM, edgeCm, cons(ins, acc1));
  }
}

/** `(1 d s)` mov-rr arm: see earlier commit for full behavior comment. */
export function xaBeX64PeepArm1(ins: unknown, r1: unknown, refM: unknown, safeSlotMin: unknown, hasJtblP: unknown, copyM: unknown, andM: unknown, slotM: unknown, constM: unknown, lastFlags: unknown, backM: unknown, edgeCm: unknown, acc: unknown): unknown {
  const d = head(tail(ins));
  const s = nth(2n, ins);
  const sc = ((constM === null) ? null : xaBeX64PeepAlGet(s, constM));
  const fcl = (
    (pairp(r1) && (!(d === 4n)) && (!(d === 5n)) && (!(d === s)))
      ? xaBeX64PeepFoldLeaLoad([14n, d, s, 0n], head(r1))
      : null
  );
  const cs = ((fcl === null) ? xaBeX64PeepTryCommSwap(d, s, r1, refM) : null);
  if ((d === s)) {
    return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
  } else if ((!(fcl === null))) {
    return xaBeX64PeepRunEx(cons(fcl, tail(r1)), refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
  } else if ((!(cs === null))) {
    return xaBeX64PeepRunEx(cons(cs, tail(tail(r1))), refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
  } else if (((!(d === 4n)) &&
    (!(d === 5n)) &&
    (!(d === 11n)) &&
    (!(s === 4n)) &&
    (!(s === 5n)) &&
    (!(s === 11n)) &&
    (!(d === s)) &&
    pairp(r1) &&
    (head(head(r1)) === 2n) &&
    (head(tail(head(r1))) === 11n) &&
    (nth(2n, head(r1)) === 5n) &&
    numberp(nth(3n, head(r1))) &&
    (nth(3n, head(r1)) < 0n) &&
    pairp(tail(r1)) &&
    al_truthy((() => {
      const i2 = head(tail(r1));
      return (
        ((head(i2) === 23n) ||
          (head(i2) === 25n) ||
          (head(i2) === 26n) ||
          (head(i2) === 27n) ||
          (head(i2) === 37n))
          ? (
            (head(tail(i2)) === d)
              ? ((nth(2n, i2) === 11n) ? xaBeX64PeepDeadAfterP(11n, tail(tail(r1)), 10n) : null)
              : null
          )
          : null
      );
    })()))) {
    const ld = head(r1);
    const alu = head(tail(r1));
    const r3 = tail(tail(r1));
    return xaBeX64PeepRunEx(cons([2n, d, 5n, nth(3n, ld)], cons([head(alu), d, s], r3)), refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
  } else if (((s === 11n) &&
    (!(d === 4n)) &&
    (!(d === 5n)) &&
    (!(d === 11n)) &&
    pairp(r1) &&
    (head(head(r1)) === 33n) &&
    (nth(1n, head(r1)) === d) &&
    pairp(tail(r1)) &&
    (head(head(tail(r1))) === 190n) &&
    al_truthy((() => {
      const rmw = head(tail(r1));
      return (
        (nth(3n, rmw) === d)
          ? (
            (!(nth(1n, rmw) === d))
              ? (
                (!(nth(2n, rmw) === d))
                  ? (
                    (!(nth(1n, rmw) === 11n))
                      ? (
                        (!(nth(2n, rmw) === 11n))
                          ? (
                            al_truthy(xaBeX64PeepDeadAfterP(d, tail(tail(r1)), 6n))
                              ? xaBeX64PeepDeadAfterP(11n, tail(tail(r1)), 6n)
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
    })()))) {
    const xorI = head(r1);
    const rmw = head(tail(r1));
    const nxor = [33n, 11n, nth(2n, xorI)];
    const nrmw = [190n, nth(1n, rmw), nth(2n, rmw), 11n, nth(4n, rmw), nth(5n, rmw)];
    return xaBeX64PeepRunEx(cons(nxor, cons(nrmw, tail(tail(r1)))), refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
  } else if (((!(d === 4n)) &&
    (!(d === 5n)) &&
    pairp(r1) &&
    al_truthy(xaBeX64PeepOverwritesGprP(head(r1), d)))) {
    return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
  } else if ((pairp(r1) && (head(head(r1)) === 31n) && (nth(1n, head(r1)) === d))) {
    const ins1 = head(r1);
    const imm = nth(2n, ins1);
    const r2 = tail(r1);
    const curAnd = ((andM === null) ? null : xaBeX64PeepAlGet(d, andM));
    const nextCmpP = (
      (!(curAnd === null))
        ? (
          (head(curAnd) === s)
            ? (
              (tail(curAnd) === imm)
                ? (
                  pairp(r2)
                    ? (() => {
                      const op2 = head(head(r2));
                      return (
                        (al_bool((op2 === 10n)) && al_bool((nth(1n, head(r2)) === d))) ||
                        (
                          al_bool((op2 === 22n)) &&
                          (al_bool((nth(1n, head(r2)) === d)) || al_bool((nth(2n, head(r2)) === d)))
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
    );
    if (al_truthy(nextCmpP)) {
      return xaBeX64PeepRunEx(r2, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, null, backM, edgeCm, acc);
    } else {
      const cm1 = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
      const am1 = cons(cons(d, cons(s, imm)), ((andM === null) ? null : xaBeX64PeepAlDelAnd(d, andM, null)));
      const sm1 = xaBeX64PeepAlXferSlotReg(d, copyM, slotM);
      const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(d, constM, null));
      return xaBeX64PeepRunEx(r2, refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, cons(sym("logic"), d), backM, edgeCm, cons(ins1, cons(ins, acc)));
    }
  } else if (((!(copyM === null)) &&
    al_truthy((() => {
      const c1 = xaBeX64PeepAlGet(d, copyM);
      const c2 = xaBeX64PeepAlGet(s, copyM);
      return (
        (al_bool((!(c1 === null))) && al_bool((c1 === s))) ||
        (al_bool((!(c2 === null))) && al_bool((c2 === d)))
      );
    })()))) {
    return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
  } else if (((!(d === 4n)) &&
    (!(d === 5n)) &&
    numberp(sc) &&
    al_truthy(xaBeX64I32Fits(sc)) &&
    (!(al_truthy(xaBeX64PeepFeedsFxGuardP(d, r1, 4n)))) &&
    (!(al_truthy(xaBeX64PeepPredCopyP(d, s, r1, copyM, backM)))))) {
    return xaBeX64PeepRunEx(cons([4n, d, sc], r1), refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
  } else if (((!(d === 4n)) &&
    (!(s === 4n)) &&
    (!(d === 5n)) &&
    (!(s === 5n)) &&
    pairp(r1) &&
    ((head(head(r1)) === 11n) || (head(head(r1)) === 12n)) &&
    (nth(1n, head(r1)) === d) &&
    al_truthy((() => {
      const disp = ((head(head(r1)) === 11n) ? nth(2n, head(r1)) : al_wrap((0n - nth(2n, head(r1)))));
      return (al_truthy(xaBeX64I32Fits(disp)) ? xaBeX64PeepFlagsDeadNextP(tail(r1), tail(refM), 16n) : null);
    })()))) {
    const disp = ((head(head(r1)) === 11n) ? nth(2n, head(r1)) : al_wrap((0n - nth(2n, head(r1)))));
    if ((disp === 0n)) {
      return xaBeX64PeepRunEx(cons(ins, tail(r1)), refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
    } else {
      const cmPost = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
      return xaBeX64PeepRunEx(cons([14n, d, s, disp], tail(r1)), refM, safeSlotMin, hasJtblP, cmPost, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
    }
  } else if (((!(d === 4n)) &&
    (!(s === 4n)) &&
    (!(d === 5n)) &&
    (!(s === 5n)) &&
    pairp(r1) &&
    (head(head(r1)) === 23n) &&
    (nth(1n, head(r1)) === d) &&
    al_truthy((() => {
      const rawR2 = nth(2n, head(r1));
      const cmD = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
      const r2 = xaBeX64PeepCopyRoot(rawR2, cmD, 4n);
      return (
        (!(rawR2 === d))
          ? (
            (!(r2 === d))
              ? (
                (!(r2 === 4n))
                  ? (
                    (!(r2 === 5n))
                      ? (
                        ((!((r2 & 7n) === 4n)) || (!((s & 7n) === 4n)))
                          ? xaBeX64PeepFlagsDeadNextP(tail(r1), tail(refM), 8n)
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
    })()))) {
    const cmD = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
    const r2 = xaBeX64PeepCopyRoot(nth(2n, head(r1)), cmD, 4n);
    const swp = al_bool(((r2 & 7n) === 4n));
    const lb = (al_truthy(swp) ? r2 : s);
    const li = (al_truthy(swp) ? s : r2);
    return xaBeX64PeepRunEx(cons([148n, d, lb, li, 0n, 0n], tail(r1)), refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
  } else if (((!(d === 4n)) &&
    (!(s === 4n)) &&
    (!(d === 5n)) &&
    (!(s === 5n)) &&
    (!((s & 7n) === 4n)) &&
    pairp(r1) &&
    (head(head(r1)) === 34n) &&
    (nth(1n, head(r1)) === d) &&
    (nth(2n, head(r1)) === 1n) &&
    al_truthy(xaBeX64PeepFlagsDeadNextP(tail(r1), tail(refM), 8n)))) {
    return xaBeX64PeepRunEx(cons([148n, d, s, s, 0n, 0n], tail(r1)), refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
  } else {
    const cm0 = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
    const cm1 = (((d === 4n) || (d === 5n) || (s === 4n) || (s === 5n)) ? cm0 : cons(cons(d, s), cm0));
    const am1 = ((andM === null) ? null : xaBeX64PeepAlDelAnd(d, andM, null));
    const sm1 = xaBeX64PeepAlXferSlotReg(d, copyM, slotM);
    const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(d, constM, null));
    const lf1 = xaBeX64PeepFlagsOnDef(lastFlags, d);
    return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, lf1, backM, edgeCm, cons(ins, acc));
  }
}

/** `(2 r base off)` load arm. */
export function xaBeX64PeepArm2(ins: unknown, r1: unknown, refM: unknown, safeSlotMin: unknown, hasJtblP: unknown, copyM: unknown, andM: unknown, slotM: unknown, constM: unknown, lastFlags: unknown, backM: unknown, edgeCm: unknown, acc: unknown): unknown {
  const r = head(tail(ins));
  const base = nth(2n, ins);
  const off = nth(3n, ins);
  const spP = (al_bool((base === 5n)) && (al_bool((off < 0n)) && al_bool((off >= safeSlotMin))));
  const cached = ((al_truthy(spP) && (!(slotM === null))) ? xaBeX64PeepAlGet(off, slotM) : null);
  if (((!(cached === null)) && (cached === r))) {
    return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
  } else if ((!(cached === null))) {
    return xaBeX64PeepRunEx(cons([1n, r, cached], r1), refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
  } else {
    const cm1 = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(r, copyM, null));
    const am1 = ((andM === null) ? null : xaBeX64PeepAlDelAnd(r, andM, null));
    const sm0 = xaBeX64PeepAlXferSlotReg(r, copyM, ((al_truthy(spP) && (!(slotM === null))) ? xaBeX64PeepAlDelSlotOff(off, slotM, null) : slotM));
    const sm1 = ((al_truthy(spP) && (!(r === 5n))) ? cons(cons(off, r), sm0) : sm0);
    const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(r, constM, null));
    const lf1 = xaBeX64PeepFlagsOnDef(lastFlags, r);
    return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, lf1, backM, edgeCm, cons(ins, acc));
  }
}

/** `(5 cc tgt)` jcc arm. */
export function xaBeX64PeepArm5(ins: unknown, r1: unknown, refM: unknown, safeSlotMin: unknown, hasJtblP: unknown, copyM: unknown, andM: unknown, slotM: unknown, constM: unknown, lastFlags: unknown, backM: unknown, edgeCm: unknown, acc: unknown): unknown {
  const cc = head(tail(ins));
  const tgt = nth(2n, ins);
  const jtblFnP = (
    al_truthy(hasJtblP)
      ? hasJtblP
      : al_or(
        (
          vecp(backM)
            ? (
              (al_len(backM) > 2n)
                ? (() => {
                  const r0 = al_vec_ref(backM, 2n);
                  return (al_bool((!(r0 === null))) && al_bool((al_len(r0) > 0n)));
                })()
                : null
            )
            : null
        ),
        () => (vecp(backM) && (al_bool((al_len(backM) > 4n)) && al_bool((!(al_vec_ref(backM, 4n) === null)))))
      )
  );
  const stJcc = (
    ((!al_truthy(jtblFnP)) && al_truthy(xaBeX64PeepLocalLblP(tgt)))
      ? xaBeX64PeepStaticJcc(cc, lastFlags, constM)
      : null
  );
  if (al_eq(stJcc, sym("not-taken"))) {
    const acc1 = xaBeX64PeepTrimDeadCmp(acc, r1, tail(refM));
    return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, (al_eq(acc1, acc) ? lastFlags : null), backM, edgeCm, acc1);
  } else if (al_eq(stJcc, sym("taken"))) {
    if (al_truthy(xaBeX64PeepLeadingLblP(r1, tgt))) {
      return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
    } else {
      const ecm1 = xaBeX64PeepRecordEdgeEx(tgt, copyM, slotM, constM, backM, edgeCm);
      return xaBeX64PeepRunEx(xaBeX64PeepSkipDeadToLbl(r1), refM, safeSlotMin, hasJtblP, null, null, null, null, null, backM, ecm1, cons([7n, tgt], acc));
    }
  } else {
    const r1s = (al_truthy(hasJtblP) ? r1 : xaBeX64PeepSkipUnrefLbls(r1, refM));
    if (al_truthy(xaBeX64PeepLeadingLblP(r1, tgt))) {
      return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, lastFlags, backM, edgeCm, acc);
    } else if ((pairp(r1s) &&
      (head(head(r1s)) === 7n) &&
      al_truthy(xaBeX64PeepLocalLblP(nth(1n, head(r1s)))) &&
      al_truthy(xaBeX64PeepLeadingLblP(tail(r1s), tgt)))) {
      const bc = xaBeX64PeepBranchConsts(cc, lastFlags, constM);
      const tkKm = head(bc);
      const flKm = tail(bc);
      const tgt2 = nth(1n, head(r1s));
      const inv = [5n, xaBeX64InvertCc(cc), tgt2];
      const dropInv = xaBeX64PeepLeadingLblP(tail(r1s), tgt2);
      const ecm1 = (al_truthy(dropInv) ? edgeCm : xaBeX64PeepRecordEdgeEx(tgt2, copyM, slotM, flKm, backM, edgeCm));
      return xaBeX64PeepRunEx(tail(r1s), refM, safeSlotMin, hasJtblP, copyM, andM, slotM, (al_truthy(dropInv) ? constM : tkKm), lastFlags, backM, ecm1, (al_truthy(dropInv) ? acc : cons(inv, acc)));
    } else {
      const bc = xaBeX64PeepBranchConsts(cc, lastFlags, constM);
      const tkKm = head(bc);
      const flKm = tail(bc);
      const ecm1 = xaBeX64PeepRecordEdgeEx(tgt, copyM, slotM, tkKm, backM, edgeCm);
      return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, copyM, andM, slotM, flKm, lastFlags, backM, ecm1, cons(ins, acc));
    }
  }
}

/** `(14 d base disp)` lea-disp arm. */
export function xaBeX64PeepArm14(ins: unknown, r1: unknown, refM: unknown, safeSlotMin: unknown, hasJtblP: unknown, copyM: unknown, andM: unknown, slotM: unknown, constM: unknown, lastFlags: unknown, backM: unknown, edgeCm: unknown, acc: unknown): unknown {
  const folded = (
    pairp(r1)
      ? al_or(xaBeX64PeepFoldLeaCopy(ins, r1), () => xaBeX64PeepFoldLeaLoad(ins, head(r1)))
      : null
  );
  if ((!(folded === null))) {
    const r = nth(1n, folded);
    const cm1 = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(r, copyM, null));
    const am1 = ((andM === null) ? null : xaBeX64PeepAlDelAnd(r, andM, null));
    const fpEsc = (
      al_bool((head(folded) === 148n)) &&
      (al_bool((nth(2n, folded) === 5n)) || al_bool((nth(3n, folded) === 5n)))
    );
    const sm1 = (al_truthy(fpEsc) ? null : xaBeX64PeepAlXferSlotReg(r, copyM, slotM));
    const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(r, constM, null));
    const lf1 = xaBeX64PeepFlagsOnDef(lastFlags, r);
    return xaBeX64PeepRunEx(tail(r1), refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, lf1, backM, edgeCm, cons(folded, acc));
  } else if ((pairp(r1) &&
    al_truthy((() => {
      const d = head(tail(ins));
      const base = nth(2n, ins);
      const ins1 = head(r1);
      return (
        (!(d === 4n))
          ? (
            (!(d === 5n))
              ? (
                (!(base === 4n))
                  ? (
                    (!(base === 5n))
                      ? (
                        ((head(ins1) === 11n) || (head(ins1) === 12n))
                          ? (
                            (nth(1n, ins1) === d)
                              ? (() => {
                                const sum_2 = (nth(3n, ins) + ((head(ins1) === 11n) ? nth(2n, ins1) : al_wrap((0n - nth(2n, ins1)))));
                                return (al_truthy(xaBeX64I32Fits(sum_2)) ? xaBeX64PeepFlagsDeadNextP(tail(r1), tail(refM), 8n) : null);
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
      );
    })()))) {
    const d = head(tail(ins));
    const base = nth(2n, ins);
    const ins1 = head(r1);
    const sum_2 = (nth(3n, ins) + ((head(ins1) === 11n) ? nth(2n, ins1) : al_wrap((0n - nth(2n, ins1)))));
    if (((sum_2 === 0n) && (d === base))) {
      return xaBeX64PeepRunEx(tail(r1), refM, safeSlotMin, hasJtblP, copyM, andM, slotM, constM, null, backM, edgeCm, acc);
    } else if ((sum_2 === 0n)) {
      const cmPost = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
      return xaBeX64PeepRunEx(cons([1n, d, base], tail(r1)), refM, safeSlotMin, hasJtblP, cmPost, andM, slotM, constM, null, backM, edgeCm, acc);
    } else {
      const cmPost = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
      return xaBeX64PeepRunEx(cons([14n, d, base, sum_2], tail(r1)), refM, safeSlotMin, hasJtblP, cmPost, andM, slotM, constM, null, backM, edgeCm, acc);
    }
  } else if ((pairp(r1) &&
    (head(head(r1)) === 23n) &&
    (nth(1n, head(r1)) === head(tail(ins))) &&
    al_truthy((() => {
      const d = head(tail(ins));
      const base = nth(2n, ins);
      const rawR2 = nth(2n, head(r1));
      const cmD = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
      const r2 = xaBeX64PeepCopyRoot(rawR2, cmD, 4n);
      return (
        (!(d === 4n))
          ? (
            (!(d === 5n))
              ? (
                (!(base === 4n))
                  ? (
                    (!(base === 5n))
                      ? (
                        (!(rawR2 === d))
                          ? (
                            (!(r2 === d))
                              ? (
                                (!(r2 === 4n))
                                  ? (
                                    (!(r2 === 5n))
                                      ? (
                                        ((!((r2 & 7n) === 4n)) || (!((base & 7n) === 4n)))
                                          ? xaBeX64PeepFlagsDeadNextP(tail(r1), tail(refM), 8n)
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
    })()))) {
    const d = head(tail(ins));
    const base = nth(2n, ins);
    const cmD = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
    const r2 = xaBeX64PeepCopyRoot(nth(2n, head(r1)), cmD, 4n);
    const swp = al_bool(((r2 & 7n) === 4n));
    const lb = (al_truthy(swp) ? r2 : base);
    const li = (al_truthy(swp) ? base : r2);
    return xaBeX64PeepRunEx(cons([148n, d, lb, li, 0n, nth(3n, ins)], tail(r1)), refM, safeSlotMin, hasJtblP, cmD, andM, slotM, constM, null, backM, edgeCm, acc);
  } else {
    const d = head(tail(ins));
    const cm1 = ((copyM === null) ? null : xaBeX64PeepAlDelCopy(d, copyM, null));
    const am1 = ((andM === null) ? null : xaBeX64PeepAlDelAnd(d, andM, null));
    const sm1 = (
      ((nth(2n, ins) === 5n) && (nth(3n, ins) < 0n))
        ? null
        : xaBeX64PeepAlXferSlotReg(d, copyM, slotM)
    );
    const km1 = ((constM === null) ? null : xaBeX64PeepAlDelConst(d, constM, null));
    const lf1 = xaBeX64PeepFlagsOnDef(lastFlags, d);
    return xaBeX64PeepRunEx(r1, refM, safeSlotMin, hasJtblP, cm1, am1, sm1, km1, lf1, backM, edgeCm, cons(ins, acc));
  }
}

/**
 * R2/R3 post-liveness micro-peepholes (relocated from xa_be_x64_opts_b.aln to keep < 3000 LOC).
 * True when `tgt` appears at the head of `xs` separated only by labels/alignment/NOP metadata.
 */
// local
function xaBeX64PpLeadLblP(xs: unknown, tgt: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (((head(head(xs)) === 0n) && al_equal(nth(1n, head(xs)), tgt))) {
    return true;
  } else if (((head(head(xs)) === 0n) ||
    (head(head(xs)) === 50n) ||
    (head(head(xs)) === 51n) ||
    (head(head(xs)) === 191n))) {
    return xaBeX64PpLeadLblP(tail(xs), tgt);
  } else {
    return null;
  }
}

/** Collect referenced label keys across `ir` so `pp-try-r2` can safely skip unreferenced `(0 lbl)` labels between `jcc` and `jmp`. */
// local
function xaBeX64PpRefLbls(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const m1 = (((op === 5n) || (op === 6n)) ? mapPut(m, nth(2n, ins), true) : (((op === 7n) || (op === 8n) || (op === 9n) || (op === 47n)) ? mapPut(m, nth(1n, ins), true) : (((op === 15n) || (op === 16n) || (op === 180n)) ? mapPut(m, nth(2n, ins), true) : ((op === 17n) ? mapPut(m, nth(1n, ins), true) : m))));
    return xaBeX64PpRefLbls(tail(xs), m1);
  }
}

/**
 * Bail out of unref-label skipping whenever `ir` contains any jump table (47), RIP-relative/address-taken label
 * reference (15/16/17/180), or debug location anchor (50).
 */
// local
function xaBeX64PpHasIndirectLblP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy((() => {
    const op = head(head(xs));
    return (
      al_bool((op === 47n)) ||
      (
        al_bool((op === 15n)) ||
        (
          al_bool((op === 16n)) ||
          (al_bool((op === 17n)) || (al_bool((op === 180n)) || al_bool((op === 50n))))
        )
      )
    );
  })())) {
    return true;
  } else {
    return xaBeX64PpHasIndirectLblP(tail(xs));
  }
}

// local
function xaBeX64PpSkipUnref(xs: unknown, refM: unknown): unknown {
  if (((xs === null) || (refM === null))) {
    return xs;
  } else if (((head(head(xs)) === 0n) &&
    al_truthy(xaBeX64PeepLocalLblP(nth(1n, head(xs)))) &&
    (!(refM.has(nth(1n, head(xs))))))) {
    return xaBeX64PpSkipUnref(tail(xs), refM);
  } else {
    return xs;
  }
}

/**
 * R2 post-liveness micro-peepholes: returns `(cons rev-emitted rest)` or nil.
 * Rules (15)-(16) strictly require full 128-bit `op 97` (`movupd-xm` load) and `op 152` (`movapd` move) for EVERY matched
 * copy, preserving exact IEEE-754 operand order and 128-bit exit states.
 * Rule (14) is restricted strictly to scalar `op 94` (`movsd`, never `152` `movapd`) so upper 64-bit lanes are never disturbed.
 * `no-mv-ret-p` ONLY marks `rcx/r8` dead at `ret` inside `xa-be-x64-pp-r2-dead-wl` (`rax` and `rdx` stay live at `ret`);
 * legacy helpers (`dead-at-lbl-p` / `overwrites-soon-sr-p`) always receive `nil`.
 * Collect local label positions `lbl -> idx` and set of loop-header labels targeted by any backward jump
 * so Rule 26 inverts `(5|6 cc L_out) (7|8 L_back)` whenever `L_back` is a backward loop edge (`pos(L_back) < cur`)
 * and `L_out` is either forward (`pos(L_out) > cur`), an outer loop (`pos(L_out) < pos(L_back)`), or NOT a loop header!
 */
// local
function xaBeX64PpLblPos(xs: unknown, i: bigint, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    return xaBeX64PpLblPos(tail(xs), al_wrap((i + 1n)), (
      ((head(ins) === 0n) &&
        al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins))) &&
        (!(m.has(nth(1n, ins)))))
        ? mapPut(m, nth(1n, ins), i)
        : m
    ));
  }
}

// local
function xaBeX64PpBkHdrs(xs: unknown, i: bigint, lposM: unknown, bm: unknown): unknown {
  if ((xs === null)) {
    return bm;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const tgt = (((op === 5n) || (op === 6n)) ? nth(2n, ins) : (((op === 7n) || (op === 8n)) ? nth(1n, ins) : null));
    const p = ((tgt === null) ? null : (lposM.get(tgt) ?? null));
    return xaBeX64PpBkHdrs(tail(xs), al_wrap((i + 1n)), lposM, ((numberp(p) && (p < i)) ? mapPut(bm, tgt, true) : bm));
  }
}

/**
 * R17-4: Pure Leaf Sub-CFG Shrink-Wrap Parser (called from `xa-be-x64-sw-collect-exits` in `xa_be_x64_opts_b.aln`).
 * Validates a self-contained frameless leaf sub-CFG (0 calls, 0 traps, 0 rsp/rbp/callee-saved touches, only caller-saved
 * pure ops, non-frame heap stores, internal local branches, and clean `(21)` epilogues) up to 48 blocks / 360 insns.
 */
// local
function xaBeX64SwLeafRegOkP(r: bigint, forbidM: bigint): boolean {
  return (
    al_bool((r >= 0n)) &&
    (al_bool((r <= 15n)) && al_bool(((al_wrap((1n << (r & 63n))) & forbidM) === 0n)))
  );
}

/** Return the GPR read|write mask of a pure leaf-CFG op (GPR-only, zero SIMD/calls/traps/forbid-m), or -1. */
// local
function xaBeX64SwLeafInsRw(ins: unknown, forbidM: bigint): bigint {
  const op = head(ins);
  if (((op === 3n) || (op === 39n) || (op === 136n) || (op === 144n))) {
    const r1 = nth(1n, ins);
    const r3 = nth(3n, ins);
    if ((al_truthy(xaBeX64SwLeafRegOkP(r1, forbidM)) && al_truthy(xaBeX64SwLeafRegOkP(r3, forbidM)))) {
      return (al_wrap((1n << (r1 & 63n))) | al_wrap((1n << (r3 & 63n))));
    } else {
      return -1n;
    }
  } else if (((op === 41n) || (op === 43n) || (op === 45n) || (op === 188n) || (op === 248n))) {
    const r1 = nth(1n, ins);
    const r2 = nth(2n, ins);
    const r3 = nth(3n, ins);
    if ((al_truthy(xaBeX64SwLeafRegOkP(r1, forbidM)) &&
      al_truthy(xaBeX64SwLeafRegOkP(r2, forbidM)) &&
      al_truthy(xaBeX64SwLeafRegOkP(r3, forbidM)))) {
      return (al_wrap((1n << (r1 & 63n))) | (al_wrap((1n << (r2 & 63n))) | al_wrap((1n << (r3 & 63n)))));
    } else {
      return -1n;
    }
  } else {
    const pi = xaBeX64SwPureInfo(ins, true);
    if (((!(pi === null)) && ((head(pi) & forbidM) === 0n) && ((tail(pi) & forbidM) === 0n))) {
      return (head(pi) | tail(pi));
    } else {
      return -1n;
    }
  }
}

// local
function xaBeX64SwLeafBlk(xs: unknown, rem: bigint, forbidM: bigint, rwm: bigint, acc: unknown, succs: unknown): unknown {
  const epi = xaBeX64SwParseEpi(xs, 0n);
  if (((!(epi === null)) && (head(epi) === 21n))) {
    return [reverse(cons([21n], acc)), succs, rem, rwm];
  } else if (((xs === null) || (rem <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((op === 0n)) {
      if (al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins)))) {
        return [reverse(cons([7n, nth(1n, ins)], acc)), cons(nth(1n, ins), succs), rem, rwm];
      } else {
        return null;
      }
    } else if (((op === 7n) || (op === 8n))) {
      if (al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins)))) {
        return [reverse(cons([7n, nth(1n, ins)], acc)), cons(nth(1n, ins), succs), al_wrap((rem - 1n)), rwm];
      } else {
        return null;
      }
    } else if (((op === 5n) || (op === 6n))) {
      if (al_truthy(xaBeX64PeepLocalLblP(nth(2n, ins)))) {
        return xaBeX64SwLeafBlk(tail(xs), al_wrap((rem - 1n)), forbidM, rwm, cons([5n, nth(1n, ins), nth(2n, ins)], acc), cons(nth(2n, ins), succs));
      } else {
        return null;
      }
    } else if (((op === 51n) || (op === 191n))) {
      return xaBeX64SwLeafBlk(tail(xs), al_wrap((rem - 1n)), forbidM, rwm, acc, succs);
    } else {
      const irw = xaBeX64SwLeafInsRw(ins, forbidM);
      if ((irw >= 0n)) {
        return xaBeX64SwLeafBlk(tail(xs), al_wrap((rem - 1n)), forbidM, (rwm | irw), cons(ins, acc), succs);
      } else {
        return null;
      }
    }
  }
}

// local
function xaBeX64SwLeafWl(wl: unknown, tails: unknown, brem: bigint, irem: bigint, forbidM: bigint, rwm: bigint, ord: unknown, bm: unknown): unknown {
  if ((wl === null)) {
    return [sym("leaf-cfg"), reverse(ord), bm, rwm];
  } else if (bm.has(head(wl))) {
    return xaBeX64SwLeafWl(tail(wl), tails, brem, irem, forbidM, rwm, ord, bm);
  } else if ((brem <= 0n)) {
    return null;
  } else {
    const lbl = head(wl);
    const tl = (tails.get(lbl) ?? null);
    if ((tl === null)) {
      return null;
    } else {
      const br = xaBeX64SwLeafBlk(tl, irem, forbidM, rwm, null, null);
      if ((br === null)) {
        return null;
      } else {
        return xaBeX64SwLeafWl(xaRevPrepend(nth(1n, br), tail(wl)), tails, al_wrap((brem - 1n)), nth(2n, br), forbidM, nth(3n, br), cons(lbl, ord), mapPut(bm, lbl, nth(0n, br)));
      }
    }
  }
}

/** Parse a SysV-only pure leaf sub-CFG (disabled on Win64 where rsi/rdi/xmm6..15 are callee-saved; GPR-only). */
export function xaBeX64SwParseLeafCfg(rootLbl: unknown, tails: unknown, forbidM: bigint, win64P: unknown): unknown {
  if ((al_truthy(win64P) || (tails === null) || (!tails.has(rootLbl)))) {
    return null;
  } else {
    return xaBeX64SwLeafWl([rootLbl], tails, 48n, 360n, (61496n | forbidM), 0n, null, new Map());
  }
}

/** Convenience entry point indexing `ir` via `xa-be-x64-sw-local-tails` before `xa-be-x64-sw-parse-leaf-cfg`. */
export function xaBeX64SwParseLeafCfgIr(rootLbl: unknown, ir: unknown, forbidM: bigint, win64P: unknown): unknown {
  return xaBeX64SwParseLeafCfg(rootLbl, xaBeX64SwLocalTails(ir, new Map()), forbidM, win64P);
}

// local
function xaBeX64SwLeafRmap(ord: unknown, cmod: unknown, m: unknown): unknown {
  if ((ord === null)) {
    return cons(m, cmod);
  } else {
    const lp = xaCmodLabel(".Lsw_", cmod);
    return xaBeX64SwLeafRmap(tail(ord), tail(lp), mapPut(m, head(ord), head(lp)));
  }
}

// local
function xaBeX64SwLeafRwBlk(xs: unknown, rm: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const ni = (((op === 5n) && rm.has(nth(2n, ins))) ? [5n, nth(1n, ins), (rm.get(nth(2n, ins)) ?? null)] : (((op === 7n) && rm.has(nth(1n, ins))) ? [7n, (rm.get(nth(1n, ins)) ?? null)] : ins));
    return xaBeX64SwLeafRwBlk(tail(xs), rm, cons(ni, acc));
  }
}

// local
function xaBeX64SwLeafEmitLoop(ord: unknown, bm: unknown, rm: unknown, acc: unknown): unknown {
  if ((ord === null)) {
    return acc;
  } else {
    const lbl = head(ord);
    const nlbl = (rm.get(lbl) ?? null);
    return xaBeX64SwLeafEmitLoop(tail(ord), bm, rm, xaBeX64SwLeafRwBlk((bm.get(lbl) ?? null), rm, cons([0n, nlbl], acc)));
  }
}

export function xaBeX64SwEmitLeafCfg(spec: unknown, slbl: unknown, cmod: unknown, stubsAcc: unknown): unknown {
  const ord = nth(1n, spec);
  const bm = nth(2n, spec);
  const rr = xaBeX64SwLeafRmap(tail(ord), cmod, mapPut(new Map(), head(ord), slbl));
  return cons(xaBeX64SwLeafEmitLoop(ord, bm, head(rr), stubsAcc), tail(rr));
}

/**
 * Collect 32-bit store displacements `(136 base disp val)` and `(43 base idx val [disp])` so Rule 24 skips
 * `movsxd-rm32` (`op 261`) on fields written in the same function (preventing Zen 4 STLF replay stalls on
 * sign-extending loads forwarding from 32-bit stores while preserving `op 261` on read-only fields).
 */
// local
function xaBeX64PpSt32Disps(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    const op = head(ins);
    return xaBeX64PpSt32Disps(tail(xs), ((op === 136n) ? mapPut(m, nth(2n, ins), true) : ((op === 43n) ? mapPut(m, xaIdxDisp(ins), true) : m)));
  }
}

/**
 * Rule 24 helper: fuse `(135 t base disp)` + `(145 32 d t)` -> `(261 d base disp)` (`movsxd r64, dword [base+disp]`)
 * when `disp` is not written by a 32-bit store in the function (avoids store-to-load forwarding replay stalls) and
 * `base != 5` (`%rbp`), preserving Wave 4A-3 C-stack `raw-i32` `(135 t 5 disp) + (145 32 d t)` load pairs.
 */
// local
function xaBeX64PpTryMovsxdRm32(ins: unknown, r1: unknown, ltM: unknown, st32M: unknown, noMvRetP: unknown): unknown {
  if (((!pairp(r1)) || (nth(2n, ins) === 5n) || ((!(st32M === null)) && st32M.has(nth(3n, ins))))) {
    return null;
  } else {
    const nx = head(r1);
    const t0 = nth(1n, ins);
    if (((head(nx) === 145n) &&
      (nth(1n, nx) === 32n) &&
      (nth(3n, nx) === t0) &&
      (!(t0 === 4n)) &&
      (!(t0 === 5n)) &&
      (!(nth(2n, nx) === 4n)) &&
      (!(nth(2n, nx) === 5n)) &&
      ((nth(2n, nx) === t0) || al_truthy(xaBeX64PpR2DeadSrP(t0, tail(r1), ltM, noMvRetP, 96n))))) {
      return cons([[261n, nth(2n, nx), nth(2n, ins), nth(3n, ins)]], tail(r1));
    } else {
      return null;
    }
  }
}

/** Compute `(M+1)`-bit membership mask for `{v in 0..M : (v ^ k) < c}` (`M in {7, 15}`). */
// local
function xaBeX64PpBtLowmask(v: bigint, m: bigint, k: bigint, c: bigint, acc: bigint): bigint {
  if ((v > m)) {
    return acc;
  } else {
    return xaBeX64PpBtLowmask(al_wrap((v + 1n)), m, k, c, (((v ^ k) < c) ? (acc | al_wrap((1n << (v & 63n)))) : acc));
  }
}

/**
 * Rule (28) helper: collapse small-modulus bitset membership test
 *   `(1 t s); (31 t M); [(33 t K)]; (10 t C); (5|6 "b"|"ae" L)` (`M in {7, 15}`, `t != s`, `t` dead on both edges,
 *   flags dead on both edges!) -> `(4 t mask64); (263 t s); (5 cc' L)` (`bt r64, r64` wraps mod 64, so replicating
 *   the `(M+1)`-bit mask across all 64 bits is bit-exact for ALL 2^64 signed/unsigned values of `s`, eliminates
 *   the 3-cycle serial `mov -> and -> xor -> cmp` chain, and never modifies `s`!).
 */
// local
function xaBeX64PpTryBtMask(ins: unknown, r1: unknown, ltM: unknown, noMvRetP: unknown): unknown {
  const t0 = nth(1n, ins);
  const s0 = nth(2n, ins);
  if (((t0 === s0) || (t0 === 4n) || (t0 === 5n) || (s0 === 4n) || (s0 === 5n) || (!pairp(r1)))) {
    return null;
  } else {
    const i1 = head(r1);
    const r2 = tail(r1);
    if ((!((head(i1) === 31n) &&
      (nth(1n, i1) === t0) &&
      (al_equal(nth(2n, i1), 7n) || al_equal(nth(2n, i1), 15n)) &&
      pairp(r2)))) {
      return null;
    } else {
      const m = nth(2n, i1);
      const hasX = (
        al_bool((head(head(r2)) === 33n)) &&
        (
          al_bool((nth(1n, head(r2)) === t0)) &&
          (
            numberp(nth(2n, head(r2))) &&
            (al_bool((nth(2n, head(r2)) >= 0n)) && al_bool((nth(2n, head(r2)) <= m)))
          )
        )
      );
      const k = (al_truthy(hasX) ? nth(2n, head(r2)) : 0n);
      const r3 = (al_truthy(hasX) ? tail(r2) : r2);
      if ((!(pairp(r3) && pairp(tail(r3))))) {
        return null;
      } else {
        const ci = head(r3);
        const ji = head(tail(r3));
        const rest = tail(tail(r3));
        if ((!((head(ci) === 10n) &&
          (nth(1n, ci) === t0) &&
          numberp(nth(2n, ci)) &&
          (nth(2n, ci) >= 1n) &&
          (nth(2n, ci) <= m) &&
          ((head(ji) === 5n) || (head(ji) === 6n)) &&
          (al_equal(nth(1n, ji), "b") || al_equal(nth(1n, ji), "ae")) &&
          al_truthy(xaBeX64PeepLocalLblP(nth(2n, ji)))))) {
          return null;
        } else {
          const tgt = nth(2n, ji);
          const tl = (ltM.get(tgt) ?? null);
          const cc = nth(1n, ji);
          const ml = xaBeX64PpBtLowmask(0n, m, k, nth(2n, ci), 0n);
          const full = ((m === 7n) ? 255n : 65535n);
          const lim = ((m === 7n) ? 16n : 4096n);
          const mul = ((m === 7n) ? 72340172838076673n : 281479271743489n);
          const inv = (ml ^ full);
          const useInv = (al_bool((ml >= lim)) && al_bool((inv < lim)));
          const fits = ((ml < lim) ? true : useInv);
          if ((al_truthy(fits) &&
            (!(tl === null)) &&
            al_truthy(xaBeX64PpR2FlagsDeadLtP(rest, ltM, 16n)) &&
            al_truthy(xaBeX64PpR2FlagsDeadLtP(tl, ltM, 16n)) &&
            al_truthy(xaBeX64PpR2DeadSrP(t0, rest, ltM, noMvRetP, 64n)) &&
            al_truthy(xaBeX64PpR2DeadSrP(t0, tl, ltM, noMvRetP, 64n)))) {
            const mask64 = al_wrap(((al_truthy(useInv) ? inv : ml) * mul));
            const ncc = (al_truthy(useInv) ? xaBeX64InvertCc(cc) : cc);
            return cons([[5n, ncc, tgt], [263n, t0, s0], [4n, t0, mask64]], rest);
          } else {
            return null;
          }
        }
      }
    }
  }
}

/**
 * Rule (29) helper: fold `(1 r s); [optional store reading s, not touching r]; (10|22|28 cmp using r)` when `r` is dead
 * after `cmp` -> drop `(1 r s)` and substitute `s` into `cmp` (kills `mov %r13,%r14; cmp %r9,%r14` and `mov; store; cmp`!).
 */
// local
function xaBeX64PpTryMovStCmp(ins: unknown, r1: unknown, ltM: unknown, noMvRetP: unknown): unknown {
  const r = nth(1n, ins);
  const s = nth(2n, ins);
  if (((r === s) || (r === 4n) || (r === 5n) || (s === 4n) || (s === 5n) || (!pairp(r1)))) {
    return null;
  } else {
    const i1 = head(r1);
    const op1 = head(i1);
    if (((((op1 === 10n) && (nth(1n, i1) === r)) ||
        (((op1 === 22n) || (op1 === 28n)) && ((nth(1n, i1) === r) || (nth(2n, i1) === r)))) &&
      al_truthy(xaBeX64PpR2DeadSrP(r, tail(r1), ltM, noMvRetP, 64n)))) {
      const nci = (
        (op1 === 10n)
          ? [10n, s, nth(2n, i1)]
          : [op1, ((nth(1n, i1) === r) ? s : nth(1n, i1)), ((nth(2n, i1) === r) ? s : nth(2n, i1))]
      );
      return cons([nci], tail(r1));
    } else if ((!pairp(tail(r1)))) {
      return null;
    } else {
      const st = i1;
      const sop = op1;
      const ci = head(tail(r1));
      const cop = head(ci);
      const rest = tail(tail(r1));
      if (((((sop === 43n) && (!(nth(1n, st) === r)) && (!(nth(2n, st) === r)) && (!(nth(3n, st) === r))) ||
          ((sop === 136n) && (!(nth(1n, st) === r)) && (!(nth(3n, st) === r)))) &&
        (((cop === 10n) && (nth(1n, ci) === r)) ||
          (((cop === 22n) || (cop === 28n)) && ((nth(1n, ci) === r) || (nth(2n, ci) === r)))) &&
        al_truthy(xaBeX64PpR2DeadSrP(r, rest, ltM, noMvRetP, 64n)))) {
        const nci = (
          (cop === 10n)
            ? [10n, s, nth(2n, ci)]
            : [cop, ((nth(1n, ci) === r) ? s : nth(1n, ci)), ((nth(2n, ci) === r) ? s : nth(2n, ci))]
        );
        return cons([nci, st], rest);
      } else {
        return null;
      }
    }
  }
}

/**
 * Rule (30) helper: same-address 32-bit store-to-load forwarding `(43 b i s [d]); (42|120 dst b i [d])` ->
 * `(43 b i s [d]); (56 dst s) | (145 32 dst s)` (and constant-offset `(136 b d s); (135|261 dst b d)`),
 * eliminating 5-cycle Zen 4 STLF stalls (including post-`dup-back-edges` header reloads) with bit-exact 32-bit ext!
 */
// local
function xaBeX64PpTrySt32Fwd(ins: unknown, op: bigint, r1: unknown, ltM: unknown, noMvRetP: unknown): unknown {
  if ((!pairp(r1))) {
    return null;
  } else {
    const nx = head(r1);
    const nop = head(nx);
    if (((op === 43n) &&
      ((nop === 42n) || (nop === 120n)) &&
      (nth(2n, nx) === nth(1n, ins)) &&
      (nth(3n, nx) === nth(2n, ins)) &&
      al_equal(xaIdxDisp(nx), xaIdxDisp(ins)) &&
      (!(nth(1n, nx) === 4n)) &&
      (!(nth(1n, nx) === 5n)))) {
      const fwd = (
        ((nop === 42n) ||
          al_truthy(xaBeX64PpHi32DeadWl(nth(1n, nx), tail(r1), null, new Map(), ltM, noMvRetP, 128n)))
          ? [56n, nth(1n, nx), nth(3n, ins)]
          : [145n, 32n, nth(1n, nx), nth(3n, ins)]
      );
      return cons([fwd, ins], tail(r1));
    } else if (((op === 136n) &&
      ((nop === 135n) || (nop === 261n)) &&
      (nth(2n, nx) === nth(1n, ins)) &&
      al_equal(nth(3n, nx), nth(2n, ins)) &&
      (!(nth(1n, nx) === 4n)) &&
      (!(nth(1n, nx) === 5n)))) {
      const fwd = (
        ((nop === 135n) ||
          al_truthy(xaBeX64PpHi32DeadWl(nth(1n, nx), tail(r1), null, new Map(), ltM, noMvRetP, 128n)))
          ? [56n, nth(1n, nx), nth(3n, ins)]
          : [145n, 32n, nth(1n, nx), nth(3n, ins)]
      );
      return cons([fwd, ins], tail(r1));
    } else {
      return null;
    }
  }
}

/**
 * Rules (25), (26), (27), (28), (29), & (30) helper:
 *   (25) Fold self-compare dead branch `(22 r r) (5|6 cc L)`.
 *   (26) Invert loop-backedge branch `(5|6 cc L_out) (7|8 L_back)` to favor inner backward loop edge.
 *   (27) Fold `(4 d k1); cmp(10|22|28 a b); (4 t k2); (76 cc d t)` where `{k1,k2}=={0,1}`, `cmp` does not touch `d`,
 *        and `t` & flags are dead after `cmovcc` -> `cmp; (140 cc' d); (141 d)` (`setcc` + `movzx`, freeing `t`!).
 *   (30) Same-address 32-bit store-to-load forwarding across `(43)->(42|120)` and `(136)->(135|261)`.
 */
// local
function xaBeX64PpTryR2526(ins: unknown, op: bigint, r1: unknown, ltM: unknown, lposM: unknown, curI: bigint, noMvRetP: unknown): unknown {
  if (((op === 43n) || (op === 136n))) {
    return xaBeX64PpTrySt32Fwd(ins, op, r1, ltM, noMvRetP);
  } else if (((op === 1n) && pairp(r1) && (head(head(r1)) === 31n))) {
    return xaBeX64PpTryBtMask(ins, r1, ltM, noMvRetP);
  } else if (((op === 1n) &&
    pairp(r1) &&
    al_truthy((() => {
      const o1 = head(head(r1));
      return (
        al_bool((o1 === 10n)) ||
        (
          al_bool((o1 === 22n)) ||
          (al_bool((o1 === 28n)) || (al_bool((o1 === 43n)) || al_bool((o1 === 136n))))
        )
      );
    })()))) {
    return xaBeX64PpTryMovStCmp(ins, r1, ltM, noMvRetP);
  } else if (((op === 4n) &&
    (al_equal(nth(2n, ins), 0n) || al_equal(nth(2n, ins), 1n)) &&
    (!(nth(1n, ins) === 4n)) &&
    (!(nth(1n, ins) === 5n)) &&
    pairp(r1) &&
    pairp(tail(r1)) &&
    pairp(tail(tail(r1))) &&
    al_truthy((() => {
      const d = nth(1n, ins);
      const k1 = nth(2n, ins);
      const ci = nth(0n, r1);
      const cop = head(ci);
      const ti = nth(1n, r1);
      const mi = nth(2n, r1);
      return (
        ((cop === 10n) || (cop === 22n) || (cop === 28n))
          ? (
            (!(nth(1n, ci) === d))
              ? (
                ((cop === 10n) || (!(nth(2n, ci) === d)))
                  ? (
                    (head(ti) === 4n)
                      ? (
                        (!(nth(1n, ti) === d))
                          ? (
                            (!(nth(1n, ti) === 4n))
                              ? (
                                (!(nth(1n, ti) === 5n))
                                  ? (
                                    al_equal(nth(2n, ti), ((k1 === 0n) ? 1n : 0n))
                                      ? (
                                        (head(mi) === 76n)
                                          ? (
                                            (nth(2n, mi) === d)
                                              ? (
                                                (nth(3n, mi) === nth(1n, ti))
                                                  ? (
                                                    al_truthy(xaBeX64InvertibleCcP(nth(1n, mi)))
                                                      ? (
                                                        al_truthy(xaBeX64PpR2FlagsDeadP(tail(tail(tail(r1))), 16n))
                                                          ? xaBeX64PpR2DeadSrP(nth(1n, ti), tail(tail(tail(r1))), ltM, noMvRetP, 64n)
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
    })()))) {
    const d = nth(1n, ins);
    const k1 = nth(2n, ins);
    const ci = nth(0n, r1);
    const cc = nth(1n, nth(2n, r1));
    const ncc = ((k1 === 0n) ? cc : xaBeX64InvertCc(cc));
    return cons([[141n, d], [140n, ncc, d], ci], tail(tail(tail(r1))));
  } else if ((((op === 5n) || (op === 6n)) &&
    pairp(r1) &&
    al_equal(head(r1), [51n]) &&
    pairp(tail(r1)) &&
    (head(head(tail(r1))) === 0n))) {
    return cons([ins], tail(r1));
  } else if (((op === 22n) &&
    (nth(1n, ins) === nth(2n, ins)) &&
    pairp(r1) &&
    al_truthy((() => {
      const nx = head(r1);
      return (
        ((head(nx) === 5n) || (head(nx) === 6n))
          ? (
            al_truthy(xaBeX64PeepLocalLblP(nth(2n, nx)))
              ? (
                al_truthy(xaBeX64PpR2FlagsDeadP(tail(r1), 16n))
                  ? (() => {
                    const tl = (ltM.get(nth(2n, nx)) ?? null);
                    return ((!(tl === null)) ? xaBeX64PpR2FlagsDeadP(tl, 16n) : null);
                  })()
                  : null
              )
              : null
          )
          : null
      );
    })()))) {
    const cc = nth(1n, head(r1));
    const tgt = nth(2n, head(r1));
    if ((al_equal(cc, "ne") ||
      al_equal(cc, "l") ||
      al_equal(cc, "g") ||
      al_equal(cc, "b") ||
      al_equal(cc, "a"))) {
      return cons(null, tail(r1));
    } else if ((al_equal(cc, "e") ||
      al_equal(cc, "le") ||
      al_equal(cc, "ge") ||
      al_equal(cc, "be") ||
      al_equal(cc, "ae"))) {
      return cons([[7n, tgt]], tail(r1));
    } else {
      return null;
    }
  } else if (((!(lposM === null)) &&
    ((op === 5n) || (op === 6n)) &&
    al_truthy(xaBeX64InvertibleCcP(nth(1n, ins))) &&
    pairp(r1) &&
    ((head(head(r1)) === 7n) || (head(head(r1)) === 8n)) &&
    al_truthy(xaBeX64PeepLocalLblP(nth(2n, ins))) &&
    al_truthy(xaBeX64PeepLocalLblP(nth(1n, head(r1)))) &&
    al_truthy((() => {
      const pm = head(lposM);
      const bm = tail(lposM);
      const pOut = (pm.get(nth(2n, ins)) ?? null);
      const pBk = (pm.get(nth(1n, head(r1))) ?? null);
      return (
        numberp(pOut)
          ? (
            numberp(pBk)
              ? (
                (pBk < curI)
                  ? (
                    (pOut > curI)
                      ? true
                      : (
                        (pOut < pBk)
                          ? true
                          : (
                            (!(bm.has(nth(2n, ins))))
                              ? true
                              : (
                                (pBk < pOut)
                                  ? (() => {
                                    const ot = (ltM.get(nth(2n, ins)) ?? null);
                                    return (
                                      pairp(ot)
                                        ? (
                                          pairp(tail(ot))
                                            ? (
                                              ((head(head(tail(ot))) === 7n) || (head(head(tail(ot))) === 8n))
                                                ? (() => {
                                                  const po2 = (pm.get(nth(1n, head(tail(ot)))) ?? null);
                                                  return (numberp(po2) && al_bool((po2 < pBk)));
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
                          )
                      )
                  )
                  : null
              )
              : null
          )
          : null
      );
    })()))) {
    return cons([[7n, nth(2n, ins)], [5n, xaBeX64InvertCc(nth(1n, ins)), nth(1n, head(r1))]], tail(r1));
  } else {
    return null;
  }
}

export function xaBeX64PpTryR2Ex3(ins: unknown, r1: unknown, ltM: unknown, refM: unknown, st32M: unknown, lposM: unknown, curI: bigint, noMvRetP: unknown): unknown {
  const op = head(ins);
  const m25 = xaBeX64PpTryR2526(ins, op, r1, ltM, lposM, curI, noMvRetP);
  if ((!(m25 === null))) {
    return m25;
  } else if ((((op === 5n) || (op === 6n)) &&
    al_truthy(xaBeX64InvertibleCcP(nth(1n, ins))) &&
    al_truthy((() => {
      const r1s = xaBeX64PpSkipUnref(r1, refM);
      return (
        pairp(r1s)
          ? (
            ((head(head(r1s)) === 7n) || (head(head(r1s)) === 8n))
              ? (
                al_truthy(xaBeX64PeepLocalLblP(nth(1n, head(r1s))))
                  ? xaBeX64PpLeadLblP(tail(r1s), nth(2n, ins))
                  : null
              )
              : null
          )
          : null
      );
    })()))) {
    const r1s = xaBeX64PpSkipUnref(r1, refM);
    return cons([[5n, xaBeX64InvertCc(nth(1n, ins)), nth(1n, head(r1s))]], tail(r1s));
  } else if (((op === 94n) &&
    pairp(r1) &&
    ((head(head(r1)) === 90n) || (head(head(r1)) === 262n)) &&
    (nth(1n, head(r1)) === nth(1n, ins)) &&
    (nth(2n, head(r1)) === nth(1n, ins)))) {
    return cons(
      [
        (
          (head(head(r1)) === 262n)
            ? [262n, nth(1n, ins), nth(2n, ins), nth(3n, head(r1))]
            : [90n, nth(1n, ins), nth(2n, ins)]
        )
      ],
      tail(r1)
    );
  } else if (((op === 152n) &&
    (!(nth(1n, ins) === nth(2n, ins))) &&
    pairp(r1) &&
    ((head(head(r1)) === 90n) || (head(head(r1)) === 262n)) &&
    (nth(1n, head(r1)) === nth(1n, ins)) &&
    (nth(2n, head(r1)) === nth(1n, ins)) &&
    al_truthy(xaBeX64PpXmmHiDeadM(al_wrap((1n << (nth(1n, ins) & 63n))), tail(r1), 32n)))) {
    return cons(
      [
        (
          (head(head(r1)) === 262n)
            ? [262n, nth(1n, ins), nth(2n, ins), nth(3n, head(r1))]
            : [90n, nth(1n, ins), nth(2n, ins)]
        )
      ],
      tail(r1)
    );
  } else if ((((op === 97n) || (op === 95n)) &&
    (!(nth(1n, ins) === 15n)) &&
    (!((nth(2n, ins) === 5n) && numberp(nth(3n, ins)) && (nth(3n, ins) >= 16n))) &&
    pairp(r1) &&
    (head(head(r1)) === 152n) &&
    (nth(1n, head(r1)) === 15n) &&
    (nth(2n, head(r1)) === nth(1n, ins)) &&
    pairp(tail(r1)) &&
    (head(head(tail(r1))) === 152n) &&
    (nth(1n, head(tail(r1))) === nth(1n, ins)) &&
    (!(nth(2n, head(tail(r1))) === 15n)) &&
    (!(nth(2n, head(tail(r1))) === nth(1n, ins))) &&
    pairp(tail(tail(r1))) &&
    (nth(1n, head(tail(tail(r1)))) === nth(1n, ins)) &&
    (nth(2n, head(tail(tail(r1)))) === 15n) &&
    al_truthy((() => {
      const xo = head(head(tail(tail(r1))));
      if ((op === 97n)) {
        return (
          al_bool((xo === 86n)) ||
          (
            al_bool((xo === 87n)) ||
            (
              al_bool((xo === 88n)) ||
              (
                al_bool((xo === 89n)) ||
                (
                  al_bool((xo === 99n)) ||
                  (al_bool((xo === 100n)) || (al_bool((xo === 194n)) || al_bool((xo === 208n))))
                )
              )
            )
          )
        );
      } else {
        return (
          al_bool((xo === 86n)) ||
          (al_bool((xo === 87n)) || (al_bool((xo === 88n)) || al_bool((xo === 89n))))
        );
      }
    })()))) {
    return cons([[op, 15n, nth(2n, ins), nth(3n, ins)]], tail(r1));
  } else if (((op === 152n) &&
    (nth(1n, ins) === 15n) &&
    (!(nth(2n, ins) === 15n)) &&
    pairp(r1) &&
    al_equal(head(r1), [101n, 15n, 15n]) &&
    (!(xaBeX64PpDropDupX15(nth(2n, ins), tail(r1), 6n, null) === null)))) {
    const m = xaBeX64PpDropDupX15(nth(2n, ins), tail(r1), 6n, null);
    return cons(xaAppendFast(head(m), [[101n, 15n, 15n], ins]), tail(m));
  } else if (((op === 152n) &&
    (!(nth(1n, ins) === 15n)) &&
    (!(nth(2n, ins) === 15n)) &&
    pairp(r1) &&
    (head(head(r1)) === 101n) &&
    (nth(1n, head(r1)) === nth(1n, ins)) &&
    (nth(2n, head(r1)) === nth(1n, ins)) &&
    pairp(tail(r1)) &&
    (head(head(tail(r1))) === 152n) &&
    (nth(1n, head(tail(r1))) === 15n) &&
    (nth(2n, head(tail(r1))) === nth(1n, ins)) &&
    pairp(tail(tail(r1))) &&
    (head(head(tail(tail(r1)))) === 152n) &&
    (nth(1n, head(tail(tail(r1)))) === nth(1n, ins)) &&
    (!(nth(2n, head(tail(tail(r1)))) === 15n)) &&
    (!(nth(2n, head(tail(tail(r1)))) === nth(1n, ins))) &&
    pairp(tail(tail(tail(r1)))) &&
    (head(head(tail(tail(tail(r1))))) === 100n) &&
    (nth(1n, head(tail(tail(tail(r1))))) === nth(1n, ins)) &&
    (nth(2n, head(tail(tail(tail(r1))))) === 15n))) {
    return cons([[101n, 15n, 15n], [152n, 15n, nth(2n, ins)]], tail(tail(r1)));
  } else if (((op === 145n) &&
    (nth(1n, ins) === 32n) &&
    pairp(r1) &&
    al_equal(head(r1), [145n, 32n, nth(2n, ins), nth(2n, ins)]))) {
    return cons([ins], tail(r1));
  } else if ((((op === 120n) || ((op === 145n) && (nth(1n, ins) === 32n))) &&
    pairp(r1) &&
    al_truthy((() => {
      const d = ((op === 120n) ? nth(1n, ins) : nth(2n, ins));
      return (
        (
          al_bool((head(head(r1)) === 145n)) &&
          (al_bool((nth(1n, head(r1)) === 32n)) && al_bool((nth(3n, head(r1)) === d)))
        ) ||
        (
          (al_bool((head(head(r1)) === 3n)) || al_bool((head(head(r1)) === 136n))) &&
          (
            pairp(tail(r1)) &&
            (
              al_bool((head(head(tail(r1))) === 145n)) &&
              (al_bool((nth(1n, head(tail(r1))) === 32n)) && al_bool((nth(3n, head(tail(r1))) === d)))
            )
          )
        )
      );
    })()))) {
    const d = ((op === 120n) ? nth(1n, ins) : nth(2n, ins));
    if ((head(head(r1)) === 145n)) {
      return xaBeX64PpTryFoldSext32After(ins, head(r1), tail(r1), ltM, noMvRetP);
    } else {
      const st = head(r1);
      const nx = head(tail(r1));
      const d2 = nth(2n, nx);
      const r3 = tail(tail(r1));
      if ((d2 === d)) {
        return cons([st, ins], r3);
      } else {
        return cons([[1n, d2, d], st, ins], r3);
      }
    }
  } else if (((op === 135n) &&
    (!((nth(2n, ins) === 5n) && (nth(3n, ins) >= 16n))) &&
    pairp(r1) &&
    al_equal(head(r1), [145n, 32n, nth(1n, ins), nth(1n, ins)]) &&
    pairp(tail(r1)))) {
    return al_or(
      xaBeX64PpTryDropSext32(ins, tail(r1), ltM, noMvRetP),
      () => xaBeX64PpTryMovsxdRm32(ins, r1, ltM, st32M, noMvRetP)
    );
  } else if (((op === 1n) &&
    (!(nth(1n, ins) === nth(2n, ins))) &&
    pairp(r1) &&
    al_equal(head(r1), [61n, nth(1n, ins)]) &&
    pairp(tail(r1)) &&
    al_equal(head(tail(r1)), [28n, nth(2n, ins), nth(2n, ins)]) &&
    pairp(tail(tail(r1))) &&
    (head(head(tail(tail(r1)))) === 140n) &&
    (al_equal(nth(1n, head(tail(tail(r1)))), "s") || al_equal(nth(1n, head(tail(tail(r1)))), "l")) &&
    al_truthy((() => {
      const neg = nth(1n, ins);
      const x = nth(2n, ins);
      const c = nth(2n, head(tail(tail(r1))));
      const r4 = tail(tail(tail(r1)));
      return (
        (!(c === x))
          ? (
            (!(c === neg))
              ? (
                pairp(r4)
                  ? (
                    al_equal(head(r4), [141n, c])
                      ? (
                        pairp(tail(r4))
                          ? (
                            al_equal(head(tail(r4)), [28n, c, c])
                              ? (
                                pairp(tail(tail(r4)))
                                  ? (
                                    (head(head(tail(tail(r4)))) === 1n)
                                      ? (
                                        (nth(2n, head(tail(tail(r4)))) === x)
                                          ? (() => {
                                            const dst = nth(1n, head(tail(tail(r4))));
                                            const r7 = tail(tail(tail(r4)));
                                            return (
                                              (!(dst === x))
                                                ? (
                                                  (!(dst === neg))
                                                    ? (
                                                      (!(dst === c))
                                                        ? (
                                                          pairp(r7)
                                                            ? (
                                                              al_equal(head(r7), [76n, "ne", dst, neg])
                                                                ? (
                                                                  al_truthy(xaBeX64PpR2FlagsDeadP(tail(r7), 16n))
                                                                    ? (
                                                                      al_truthy(xaBeX64PpR2DeadP(c, tail(r7), ltM, 40n))
                                                                        ? xaBeX64PpR2DeadP(neg, tail(r7), ltM, 40n)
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
      );
    })()))) {
    const x = nth(2n, ins);
    const r4 = tail(tail(tail(r1)));
    const dst = nth(1n, head(tail(tail(r4))));
    const r8 = tail(tail(tail(tail(r4))));
    return cons([[76n, "s", dst, x], [61n, dst], [1n, dst, x]], r8);
  } else if (((op === 14n) &&
    (!(nth(1n, ins) === nth(2n, ins))) &&
    (!(nth(2n, ins) === 4n)) &&
    (nth(3n, ins) >= -268435456n) &&
    (nth(3n, ins) <= 268435455n))) {
    return xaBeX64PpTryLeaSib(ins, r1);
  } else if (((op === 1n) &&
    (!(nth(1n, ins) === nth(2n, ins))) &&
    pairp(r1) &&
    al_truthy((() => {
      const nx = head(r1);
      const nop = head(head(r1));
      const d = nth(1n, ins);
      return (
        (((nop === 22n) && ((nth(1n, nx) === d) || (nth(2n, nx) === d))) ||
          ((nop === 10n) && (nth(1n, nx) === d)))
          ? xaBeX64PpR2DeadSrP(d, tail(r1), ltM, noMvRetP, 96n)
          : null
      );
    })()))) {
    const d = nth(1n, ins);
    const s = nth(2n, ins);
    const nx = head(r1);
    const nop = head(nx);
    if ((nop === 10n)) {
      return cons([[10n, s, nth(2n, nx)]], tail(r1));
    } else {
      return cons(
        [[22n, ((nth(1n, nx) === d) ? s : nth(1n, nx)), ((nth(2n, nx) === d) ? s : nth(2n, nx))]],
        tail(r1)
      );
    }
  } else if (((op === 120n) &&
    al_truthy(xaBeX64PpHi32DeadWl(nth(1n, ins), r1, null, new Map(), ltM, noMvRetP, 128n)))) {
    return cons([[42n, nth(1n, ins), nth(2n, ins), nth(3n, ins), xaIdxDisp(ins)]], r1);
  } else if (((op === 145n) &&
    (nth(1n, ins) === 32n) &&
    pairp(r1) &&
    al_truthy((() => {
      const d = nth(2n, ins);
      const s = nth(3n, ins);
      const st = head(r1);
      const sop = head(st);
      return (
        (!(d === 4n))
          ? (
            (!(d === 5n))
              ? (
                (!(s === 4n))
                  ? (
                    (!(s === 5n))
                      ? (
                        (((sop === 43n) && (nth(3n, st) === d) && (!(nth(1n, st) === d)) && (!(nth(2n, st) === d))) ||
                          ((sop === 136n) && (nth(3n, st) === d) && (!(nth(1n, st) === d))))
                          ? xaBeX64PpR2DeadSrP(d, tail(r1), ltM, noMvRetP, 96n)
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
    })()))) {
    const s = nth(3n, ins);
    const st = head(r1);
    const sop = head(st);
    return cons(
      [
        (
          (sop === 43n)
            ? [43n, nth(1n, st), nth(2n, st), s, xaIdxDisp(st)]
            : [136n, nth(1n, st), nth(2n, st), s]
        )
      ],
      tail(r1)
    );
  } else if (((op === 135n) && pairp(r1) && (head(head(r1)) === 145n) && (nth(1n, head(r1)) === 32n))) {
    return xaBeX64PpTryMovsxdRm32(ins, r1, ltM, st32M, noMvRetP);
  } else if (((op === 1n) && (!(xaBeX64PpTryMul2k1(ins, r1, ltM, noMvRetP) === null)))) {
    return xaBeX64PpTryMul2k1(ins, r1, ltM, noMvRetP);
  } else if (((op === 140n) &&
    al_truthy(xaBeX64InvertibleCcP(nth(1n, ins))) &&
    pairp(r1) &&
    al_equal(head(r1), [141n, nth(2n, ins)]) &&
    pairp(tail(r1)) &&
    al_equal(head(tail(r1)), [28n, nth(2n, ins), nth(2n, ins)]))) {
    return xaBeX64PpTrySetccCmov(nth(1n, ins), nth(2n, ins), tail(tail(r1)), ltM, noMvRetP);
  } else {
    return null;
  }
}

export function xaBeX64PpTryR2Ex2(ins: unknown, r1: unknown, ltM: unknown, refM: unknown, st32M: unknown, noMvRetP: unknown): unknown {
  return xaBeX64PpTryR2Ex3(ins, r1, ltM, refM, st32M, null, 0n, noMvRetP);
}

export function xaBeX64PpTryR2Ex(ins: unknown, r1: unknown, ltM: unknown, refM: unknown, noMvRetP: unknown): unknown {
  return xaBeX64PpTryR2Ex3(ins, r1, ltM, refM, null, null, 0n, noMvRetP);
}

export function xaBeX64PpTryR2(ins: unknown, r1: unknown, ltM: unknown, noMvRetP: unknown): unknown {
  return xaBeX64PpTryR2Ex(ins, r1, ltM, null, noMvRetP);
}

/**
 * Flags-dead check extending `xa-be-x64-pp-flags-dead-p` with flag-clobbering `9=call, 21=ret, 61=neg` and verified
 * flag-preserving moves/loads/stores/lea/pops (`0=lbl, 1=mov-rr, 2=mov-rm, 3=mov-mr, 4=mov-ri, 14=lea-disp, 19=pop,
 * 51=align, 120=movsxd-rx32, 135=mov-rm32, 136=mov-mr32, 141=movzx-rb, 145=movsx-rr, 148=lea-idx, 191=align32`).
 */
export function xaBeX64PpR2FlagsDeadLtP(xs: unknown, ltM: unknown, fuel: bigint): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else if (al_truthy((() => {
    const op = head(head(xs));
    return (
      al_bool((op === 61n)) ||
      (
        al_bool((op === 21n)) ||
        (
          al_bool((op === 9n)) ||
          (
            (al_bool((op === 34n)) || (al_bool((op === 35n)) || al_bool((op === 36n)))) &&
            (
              numberp(nth(2n, head(xs))) &&
              (al_bool((nth(2n, head(xs)) >= 1n)) && al_bool((nth(2n, head(xs)) <= 63n)))
            )
          )
        )
      )
    );
  })())) {
    return true;
  } else if (al_truthy((() => {
    const op = head(head(xs));
    return (al_bool((op === 7n)) || al_bool((op === 8n)));
  })())) {
    const tl = ((ltM === null) ? null : (ltM.get(nth(1n, head(xs))) ?? null));
    if ((tl === null)) {
      return null;
    } else {
      return xaBeX64PpR2FlagsDeadLtP(tl, ltM, al_wrap((fuel - 1n)));
    }
  } else if (al_truthy((() => {
    const op = head(head(xs));
    return (
      al_bool((op === 0n)) ||
      (
        al_bool((op === 1n)) ||
        (
          al_bool((op === 2n)) ||
          (
            al_bool((op === 3n)) ||
            (
              al_bool((op === 4n)) ||
              (
                al_bool((op === 14n)) ||
                (
                  al_bool((op === 19n)) ||
                  (
                    al_bool((op === 34n)) ||
                    (
                      al_bool((op === 35n)) ||
                      (
                        al_bool((op === 36n)) ||
                        (
                          al_bool((op === 40n)) ||
                          (
                            al_bool((op === 41n)) ||
                            (
                              al_bool((op === 42n)) ||
                              (
                                al_bool((op === 43n)) ||
                                (
                                  al_bool((op === 44n)) ||
                                  (
                                    al_bool((op === 45n)) ||
                                    (
                                      al_bool((op === 51n)) ||
                                      (
                                        al_bool((op === 120n)) ||
                                        (
                                          al_bool((op === 135n)) ||
                                          (
                                            al_bool((op === 136n)) ||
                                            (
                                              al_bool((op === 141n)) ||
                                              (
                                                al_bool((op === 143n)) ||
                                                (
                                                  al_bool((op === 145n)) ||
                                                  (
                                                    al_bool((op === 148n)) ||
                                                    (
                                                      al_bool((op === 187n)) ||
                                                      (
                                                        al_bool((op === 188n)) ||
                                                        (
                                                          al_bool((op === 191n)) ||
                                                          (
                                                            al_bool((op === 245n)) ||
                                                            (
                                                              al_bool((op === 246n)) ||
                                                              (al_bool((op === 247n)) || (al_bool((op === 248n)) || al_bool((op === 261n))))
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
    );
  })())) {
    return xaBeX64PpR2FlagsDeadLtP(tail(xs), ltM, al_wrap((fuel - 1n)));
  } else {
    return xaBeX64PpFlagsDeadP(xs, fuel);
  }
}

// local
function xaBeX64PpR2FlagsDeadP(xs: unknown, fuel: bigint): unknown {
  return xaBeX64PpR2FlagsDeadLtP(xs, null, fuel);
}

/**
 * Strictly 0-argument `() -> ()` / `() -> (val)` `(attrs noguard noreturn)` runtime trap routines
 * (verified in `src/xa_air_rt_core.aln` and `src/xa_air_rt_w1_data.aln`; excludes 1-arg `rt_fatal_str`,
 * `rt_err_vsz`, `rt_err_i64_val`, `rt_b_error`, `rt_w1d_err_len_type_val`). Never read any SysV GPR arg!
 */
// local
function xaBeX64NoreturnRt0P(nm: unknown): unknown {
  return (
    stringp(nm) &&
    (
      al_equal(nm, "rt_err_i32_rng") ||
      (
        al_equal(nm, "rt_err_u8_rng") ||
        (
          al_equal(nm, "rt_prim_oob") ||
          (
            al_equal(nm, "rt_prim_oob_val") ||
            (
              al_equal(nm, "rt_div_zero") ||
              (
                al_equal(nm, "rt_sb_stack_err") ||
                (
                  al_equal(nm, "rt_gc_oom") ||
                  (
                    al_equal(nm, "rt_err_i64raw_ovf") ||
                    (
                      al_equal(nm, "rt_err_type") ||
                      (
                        al_equal(nm, "rt_err_type_val") ||
                        (
                          al_equal(nm, "rt_err_not_num") ||
                          (
                            al_equal(nm, "rt_err_not_num_val") ||
                            (
                              al_equal(nm, "rt_err_pair") ||
                              (
                                al_equal(nm, "rt_err_pair_val") ||
                                (
                                  al_equal(nm, "rt_err_not_str") ||
                                  (
                                    al_equal(nm, "rt_err_not_str_val") ||
                                    (
                                      al_equal(nm, "rt_err_not_vec") ||
                                      (
                                        al_equal(nm, "rt_err_arity") ||
                                        (
                                          al_equal(nm, "rt_err_notfn") ||
                                          (
                                            al_equal(nm, "rt_err_str_big") ||
                                            (
                                              al_equal(nm, "rt_err_str_big_val") ||
                                              (al_equal(nm, "rt_sb_cap_err") || al_equal(nm, "rt_sandbox_fuel_err"))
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

/** Strictly tail-recursive worklist dead-GPR check (handles callee-saved GPRs + CFG cycles via `seen` label map). */
// local
function xaBeX64PpR2DeadWl(r: bigint, xs: unknown, wl: unknown, seen: unknown, ltM: unknown, singleRetP: unknown, fuel: bigint): unknown {
  if ((fuel <= 0n)) {
    return null;
  } else if ((xs === null)) {
    if ((wl === null)) {
      return true;
    } else {
      return xaBeX64PpR2DeadWl(r, head(wl), tail(wl), seen, ltM, singleRetP, fuel);
    }
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((((op === 2n) && (nth(1n, ins) === r) && (!(nth(2n, ins) === r))) ||
      ((op === 4n) && (nth(1n, ins) === r)) ||
      ((op === 1n) && (nth(1n, ins) === r) && (!(nth(2n, ins) === r))) ||
      ((op === 14n) && (nth(1n, ins) === r) && (!(nth(2n, ins) === r))) ||
      (((op === 135n) || (op === 261n)) && (nth(1n, ins) === r) && (!(nth(2n, ins) === r))) ||
      (((op === 40n) || (op === 42n) || (op === 44n) || (op === 120n) || (op === 148n)) &&
        (nth(1n, ins) === r) &&
        (!(nth(2n, ins) === r)) &&
        (!(nth(3n, ins) === r))) ||
      ((op === 19n) && (nth(1n, ins) === r) && (!(r === 4n))) ||
      (((op === 27n) || (op === 163n)) && (nth(1n, ins) === r) && (nth(2n, ins) === r)) ||
      ((op === 140n) &&
        (nth(2n, ins) === r) &&
        pairp(tail(xs)) &&
        al_equal(head(tail(xs)), [141n, r])))) {
      if ((wl === null)) {
        return true;
      } else {
        return xaBeX64PpR2DeadWl(r, head(wl), tail(wl), seen, ltM, singleRetP, al_wrap((fuel - 1n)));
      }
    } else if (((op === 19n) && (!(nth(1n, ins) === r)) && (!(r === 4n)))) {
      return xaBeX64PpR2DeadWl(r, tail(xs), wl, seen, ltM, singleRetP, al_wrap((fuel - 1n)));
    } else if ((((op === 7n) || (op === 9n)) && al_truthy(xaBeX64NoreturnRtP(nth(1n, ins))))) {
      if (((r === 4n) || (r === 5n))) {
        return null;
      } else if (((!(al_truthy(xaBeX64NoreturnRt0P(nth(1n, ins))))) &&
        ((r === 1n) || (r === 2n) || (r === 6n) || (r === 7n) || (r === 8n) || (r === 9n)))) {
        return null;
      } else if ((wl === null)) {
        return true;
      } else {
        return xaBeX64PpR2DeadWl(r, head(wl), tail(wl), seen, ltM, singleRetP, al_wrap((fuel - 1n)));
      }
    } else if (((op === 7n) || (op === 8n))) {
      const lbl = nth(1n, ins);
      if (seen.has(lbl)) {
        if ((wl === null)) {
          return true;
        } else {
          return xaBeX64PpR2DeadWl(r, head(wl), tail(wl), seen, ltM, singleRetP, al_wrap((fuel - 1n)));
        }
      } else {
        const t1 = (ltM.get(lbl) ?? null);
        if ((t1 === null)) {
          return null;
        } else {
          return xaBeX64PpR2DeadWl(r, t1, wl, mapPut(seen, lbl, true), ltM, singleRetP, al_wrap((fuel - 1n)));
        }
      }
    } else if ((op === 0n)) {
      const lbl = nth(1n, ins);
      if (seen.has(lbl)) {
        if ((wl === null)) {
          return true;
        } else {
          return xaBeX64PpR2DeadWl(r, head(wl), tail(wl), seen, ltM, singleRetP, al_wrap((fuel - 1n)));
        }
      } else {
        return xaBeX64PpR2DeadWl(r, tail(xs), wl, mapPut(seen, lbl, true), ltM, singleRetP, al_wrap((fuel - 1n)));
      }
    } else if (((op === 50n) || (op === 51n) || (op === 191n))) {
      return xaBeX64PpR2DeadWl(r, tail(xs), wl, seen, ltM, singleRetP, al_wrap((fuel - 1n)));
    } else if ((op === 21n)) {
      if (((r === 6n) ||
        (r === 7n) ||
        (r === 9n) ||
        (r === 10n) ||
        (r === 11n) ||
        (al_truthy(singleRetP) &&
          ((r === 1n) || (r === 8n) || (al_eq(singleRetP, sym("sr1")) && (r === 2n)))))) {
        if ((wl === null)) {
          return true;
        } else {
          return xaBeX64PpR2DeadWl(r, head(wl), tail(wl), seen, ltM, singleRetP, al_wrap((fuel - 1n)));
        }
      } else {
        return null;
      }
    } else if ((((op === 5n) || (op === 6n)) && (xaListLen(wl) < 24n))) {
      const lbl = nth(2n, ins);
      if (seen.has(lbl)) {
        return xaBeX64PpR2DeadWl(r, tail(xs), wl, seen, ltM, singleRetP, al_wrap((fuel - 1n)));
      } else {
        const t1 = (ltM.get(lbl) ?? null);
        if ((t1 === null)) {
          return null;
        } else {
          return xaBeX64PpR2DeadWl(r, tail(xs), cons(t1, wl), mapPut(seen, lbl, true), ltM, singleRetP, al_wrap((fuel - 1n)));
        }
      }
    } else if (((op === 5n) || (op === 6n) || (op === 9n))) {
      return null;
    } else {
      const m = xaBeX64CcwInsGprMask(ins);
      if (((m >= 0n) && ((m & al_wrap((1n << (r & 63n)))) === 0n))) {
        return xaBeX64PpR2DeadWl(r, tail(xs), wl, seen, ltM, singleRetP, al_wrap((fuel - 1n)));
      } else {
        return null;
      }
    }
  }
}

// local
function xaBeX64PpR2DeadP(r: bigint, xs: unknown, ltM: unknown, fuel: bigint): unknown {
  return xaBeX64PpR2DeadWl(r, xs, null, new Map(), ltM, null, al_wrap((fuel * 3n)));
}

export function xaBeX64PpR2DeadSrP(r: bigint, xs: unknown, ltM: unknown, singleRetP: unknown, fuel: bigint): unknown {
  return xaBeX64PpR2DeadWl(r, xs, null, new Map(), ltM, singleRetP, al_wrap((fuel * 3n)));
}

/** Scan up to `fuel` non-clobbering XMM ops after `(152 15 s) (101 15 15)` for a redundant `(152 15 s)` with `xmm15` hi-dead. */
// local
function xaBeX64PpDropDupX15(s: bigint, xs: unknown, fuel: bigint, mid: unknown): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 152n) &&
      (nth(1n, ins) === 15n) &&
      (nth(2n, ins) === s) &&
      al_truthy(xaBeX64PpXmmHiDeadM(32768n, tail(xs), 16n)))) {
      return cons(mid, tail(xs));
    } else if ((((op === 95n) || (op === 97n)) && (!(nth(1n, ins) === 15n)) && (!(nth(1n, ins) === s)))) {
      return xaBeX64PpDropDupX15(s, tail(xs), al_wrap((fuel - 1n)), cons(ins, mid));
    } else if ((((op === 86n) ||
        (op === 87n) ||
        (op === 88n) ||
        (op === 89n) ||
        (op === 90n) ||
        (op === 94n) ||
        (op === 99n) ||
        (op === 100n) ||
        (op === 101n) ||
        (op === 102n) ||
        (op === 152n) ||
        (op === 194n) ||
        (op === 208n) ||
        (op === 209n) ||
        (op === 262n)) &&
      (!(nth(1n, ins) === 15n)) &&
      (!(nth(1n, ins) === s)))) {
      return xaBeX64PpDropDupX15(s, tail(xs), al_wrap((fuel - 1n)), cons(ins, mid));
    } else if (((op === 96n) || (op === 98n))) {
      return xaBeX64PpDropDupX15(s, tail(xs), al_wrap((fuel - 1n)), cons(ins, mid));
    } else {
      return null;
    }
  }
}

/**
 * Exact 16-bit bitmask straight-line XMM upper-lane dead check (tracks every `(152 d s)` copy into bitmask `mk`;
 * succeeds ONLY when every bit in `mk` is fully overwritten before any packed/upper-lane read!).
 */
// local
function xaBeX64PpXmmHiDeadM(mk: bigint, xs: unknown, fuel: bigint): unknown {
  if ((mk === 0n)) {
    return true;
  } else if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 95n) || (op === 97n))) {
      return xaBeX64PpXmmHiDeadM((mk & (65535n ^ al_wrap((1n << (nth(1n, ins) & 63n))))), tail(xs), al_wrap((fuel - 1n)));
    } else if ((op === 152n)) {
      const d = nth(1n, ins);
      const s = nth(2n, ins);
      const db = al_wrap((1n << (d & 63n)));
      const sb = al_wrap((1n << (s & 63n)));
      const mk1 = ((!((mk & sb) === 0n)) ? (mk | db) : (mk & (65535n ^ db)));
      return xaBeX64PpXmmHiDeadM(mk1, tail(xs), al_wrap((fuel - 1n)));
    } else if (((op === 86n) ||
      (op === 87n) ||
      (op === 88n) ||
      (op === 89n) ||
      (op === 90n) ||
      (op === 94n) ||
      (op === 96n) ||
      (op === 262n))) {
      return xaBeX64PpXmmHiDeadM(mk, tail(xs), al_wrap((fuel - 1n)));
    } else if ((op === 101n)) {
      const db = al_wrap((1n << (nth(1n, ins) & 63n)));
      return xaBeX64PpXmmHiDeadM((mk & (65535n ^ db)), tail(xs), al_wrap((fuel - 1n)));
    } else if (((op === 99n) ||
      (op === 100n) ||
      (op === 102n) ||
      (op === 194n) ||
      (op === 208n) ||
      (op === 209n))) {
      if ((!((mk & (al_wrap((1n << (nth(1n, ins) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n))))) === 0n))) {
        return null;
      } else {
        return xaBeX64PpXmmHiDeadM(mk, tail(xs), al_wrap((fuel - 1n)));
      }
    } else if ((op === 98n)) {
      if ((!((mk & al_wrap((1n << (nth(3n, ins) & 63n)))) === 0n))) {
        return null;
      } else {
        return xaBeX64PpXmmHiDeadM(mk, tail(xs), al_wrap((fuel - 1n)));
      }
    } else if (((op === 0n) || (op === 50n) || (op === 51n) || (op === 191n))) {
      return xaBeX64PpXmmHiDeadM(mk, tail(xs), al_wrap((fuel - 1n)));
    } else {
      return null;
    }
  }
}

/** Standalone R2 post-liveness micro-peephole loop; tracks `chg` so `xa-be-x64-pp-r2-pass` preserves pointer identity when unchanged. */
export function xaBeX64PpR2LoopEx3(xs: unknown, ltM: unknown, refM: unknown, st32M: unknown, lposM: unknown, curI: bigint, singleRetP: unknown, acc: unknown, chg: unknown): unknown {
  if ((xs === null)) {
    return cons((al_truthy(chg) ? reverse(acc) : null), chg);
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    const deadSc = (
      (head(ins) === 140n)
        ? (
          pairp(r1)
            ? (
              (head(head(r1)) === 141n)
                ? (
                  (nth(2n, ins) === nth(1n, head(r1)))
                    ? xaBeX64PpR2DeadSrP(nth(2n, ins), tail(r1), ltM, singleRetP, 40n)
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    if (al_truthy(deadSc)) {
      return xaBeX64PpR2LoopEx3(tail(r1), ltM, refM, st32M, lposM, al_wrap((curI + 2n)), singleRetP, acc, true);
    } else {
      const m = xaBeX64PpTryR2Ex3(ins, r1, ltM, refM, st32M, lposM, curI, singleRetP);
      if ((!(m === null))) {
        return xaBeX64PpR2LoopEx3(tail(m), ltM, refM, st32M, lposM, al_wrap((curI + xaBeX64PpR2AdvCnt(xs, tail(m), 0n))), singleRetP, append(head(m), acc), true);
      } else {
        return xaBeX64PpR2LoopEx3(r1, ltM, refM, st32M, lposM, al_wrap((curI + 1n)), singleRetP, cons(ins, acc), chg);
      }
    }
  }
}

// local
function xaBeX64PpR2AdvCnt(xs: unknown, tail_2: unknown, k: bigint): bigint {
  if (((xs === null) || al_eq(xs, tail_2))) {
    return k;
  } else {
    return xaBeX64PpR2AdvCnt(tail(xs), tail_2, al_wrap((k + 1n)));
  }
}

export function xaBeX64PpR2LoopEx2(xs: unknown, ltM: unknown, refM: unknown, st32M: unknown, singleRetP: unknown, acc: unknown, chg: unknown): unknown {
  return xaBeX64PpR2LoopEx3(xs, ltM, refM, st32M, null, 0n, singleRetP, acc, chg);
}

export function xaBeX64PpR2LoopEx(xs: unknown, ltM: unknown, refM: unknown, singleRetP: unknown, acc: unknown, chg: unknown): unknown {
  return xaBeX64PpR2LoopEx2(xs, ltM, refM, null, singleRetP, acc, chg);
}

export function xaBeX64PpR2Loop(xs: unknown, ltM: unknown, acc: unknown, chg: unknown): unknown {
  return xaBeX64PpR2LoopEx(xs, ltM, null, null, acc, chg);
}

// local
function xaBeX64HbPureOpP(op: bigint): unknown {
  return (
    al_bool((op === 1n)) ||
    (
      al_bool((op === 2n)) ||
      (
        al_bool((op === 4n)) ||
        (
          al_bool((op === 10n)) ||
          (
            al_bool((op === 11n)) ||
            (
              al_bool((op === 12n)) ||
              (
                al_bool((op === 13n)) ||
                (
                  al_bool((op === 14n)) ||
                  (
                    al_bool((op === 22n)) ||
                    (
                      al_bool((op === 23n)) ||
                      (
                        al_bool((op === 24n)) ||
                        (
                          al_bool((op === 25n)) ||
                          (
                            al_bool((op === 26n)) ||
                            (
                              al_bool((op === 27n)) ||
                              (
                                al_bool((op === 28n)) ||
                                (
                                  al_bool((op === 263n)) ||
                                  (
                                    al_bool((op === 34n)) ||
                                    (
                                      al_bool((op === 35n)) ||
                                      (
                                        al_bool((op === 36n)) ||
                                        (
                                          al_bool((op === 38n)) ||
                                          (
                                            al_bool((op === 40n)) ||
                                            (
                                              al_bool((op === 42n)) ||
                                              (
                                                al_bool((op === 44n)) ||
                                                (
                                                  al_bool((op === 61n)) ||
                                                  (
                                                    al_bool((op === 62n)) ||
                                                    (
                                                      al_bool((op === 120n)) ||
                                                      (
                                                        al_bool((op === 135n)) ||
                                                        (
                                                          al_bool((op === 140n)) ||
                                                          (
                                                            al_bool((op === 141n)) ||
                                                            (
                                                              al_bool((op === 143n)) ||
                                                              (al_bool((op === 261n)) || (al_bool((op === 145n)) || al_bool((op === 148n))))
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
  );
}

/** Collect labels referenced indirectly (`15/16/17/47/180`) so `R15-C` never crosses them. */
// local
function xaBeX64HbIndLbls(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const m1 = (((op === 47n) || (op === 17n)) ? mapPut(m, nth(1n, ins), true) : (((op === 15n) || (op === 16n) || (op === 180n)) ? mapPut(m, nth(2n, ins), true) : m));
    return xaBeX64HbIndLbls(tail(xs), m1);
  }
}

/**
 * Scan up to `rem` ops after `(0 L)` for `(1 d s)` preceded by pure ops / side-exit branches / unref local labels `P`.
 * Returns `(list d s rev-P post-copy)` or nil.
 */
// local
function xaBeX64HbMatchHdr(lbl: unknown, xs: unknown, rem: bigint, revP: unknown, ltM: unknown, refM: unknown, indM: unknown, noMvRetP: unknown, unrefOkP: unknown): unknown {
  if (((xs === null) || (rem < 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 1n) &&
      (!(nth(1n, ins) === nth(2n, ins))) &&
      (!(nth(1n, ins) === 4n)) &&
      (!(nth(1n, ins) === 5n)) &&
      (!(nth(2n, ins) === 4n)) &&
      (!(nth(2n, ins) === 5n)) &&
      al_truthy(xaBeX64HbPOk(revP, nth(1n, ins), nth(2n, ins), lbl, ltM, refM, indM, noMvRetP, unrefOkP)) &&
      al_truthy(xaBeX64PpR2DeadSrP(nth(2n, ins), tail(xs), ltM, noMvRetP, 96n)))) {
      return [nth(1n, ins), nth(2n, ins), revP, tail(xs)];
    } else if (((rem > 0n) &&
      (al_truthy(xaBeX64HbPureOpP(op)) ||
        (op === 5n) ||
        (op === 6n) ||
        (op === 51n) ||
        (op === 191n) ||
        (al_truthy(unrefOkP) &&
          (op === 0n) &&
          al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins))) &&
          (!(refM.has(nth(1n, ins)))) &&
          (!(indM.has(nth(1n, ins)))))))) {
      return xaBeX64HbMatchHdr(lbl, tail(xs), al_wrap((rem - 1n)), cons(ins, revP), ltM, refM, indM, noMvRetP, unrefOkP);
    } else {
      return null;
    }
  }
}

// local
function xaBeX64HbPOk(revP: unknown, d: bigint, s: bigint, lbl: unknown, ltM: unknown, refM: unknown, indM: unknown, noMvRetP: unknown, unrefOkP: unknown): unknown {
  if ((revP === null)) {
    return true;
  } else {
    const ins = head(revP);
    const op = head(ins);
    const dsm = (al_wrap((1n << (d & 63n))) | al_wrap((1n << (s & 63n))));
    if (((op === 51n) || (op === 191n))) {
      return xaBeX64HbPOk(tail(revP), d, s, lbl, ltM, refM, indM, noMvRetP, unrefOkP);
    } else if ((al_truthy(unrefOkP) &&
      (op === 0n) &&
      al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins))) &&
      (!(refM.has(nth(1n, ins)))) &&
      (!(indM.has(nth(1n, ins)))))) {
      return xaBeX64HbPOk(tail(revP), d, s, lbl, ltM, refM, indM, noMvRetP, unrefOkP);
    } else if (((op === 5n) || (op === 6n))) {
      const t0 = nth(2n, ins);
      const txs = (ltM.get(t0) ?? null);
      if (((!(al_equal(t0, lbl))) &&
        (!(txs === null)) &&
        al_truthy(xaBeX64PpR2DeadSrP(d, txs, ltM, noMvRetP, 64n)))) {
        return xaBeX64HbPOk(tail(revP), d, s, lbl, ltM, refM, indM, noMvRetP, unrefOkP);
      } else {
        return null;
      }
    } else if (al_truthy(xaBeX64HbPureOpP(op))) {
      const m = xaBeX64CcwInsGprMask(ins);
      if (((m >= 0n) && ((m & dsm) === 0n))) {
        return xaBeX64HbPOk(tail(revP), d, s, lbl, ltM, refM, indM, noMvRetP, unrefOkP);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Match `0..2` pure ops not touching `d`/`s` followed by `(5|6 cc lbl)` or `(7|8 lbl)`; returns `(list rev-Q j-ins rest)` or nil. */
// local
function xaBeX64HbMatchBounce(xs: unknown, d: bigint, s: bigint, lbl: unknown, rem: bigint, revQ: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((((op === 5n) || (op === 6n)) && al_equal(nth(2n, ins), lbl))) {
      return [revQ, ins, tail(xs)];
    } else if ((((op === 7n) || (op === 8n)) && al_equal(nth(1n, ins), lbl))) {
      return [revQ, ins, tail(xs)];
    } else if (((rem > 0n) &&
      al_truthy(xaBeX64HbPureOpP(op)) &&
      al_truthy((() => {
        const m = xaBeX64CcwInsGprMask(ins);
        return (
          al_bool((m >= 0n)) &&
          al_bool(((m & (al_wrap((1n << (d & 63n))) | al_wrap((1n << (s & 63n))))) === 0n))
        );
      })()))) {
      return xaBeX64HbMatchBounce(tail(xs), d, s, lbl, al_wrap((rem - 1n)), cons(ins, revQ));
    } else {
      return null;
    }
  }
}

/** True when `ir` contains at least one `(1 s d); Q; (jcc|jmp lbl)` bounce site. */
// local
function xaBeX64HbHasBounceP(xs: unknown, d: bigint, s: bigint, lbl: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    if (((head(ins) === 1n) &&
      (nth(1n, ins) === s) &&
      (nth(2n, ins) === d) &&
      (!(xaBeX64HbMatchBounce(tail(xs), d, s, lbl, 2n, null) === null)))) {
      return true;
    } else {
      return xaBeX64HbHasBounceP(tail(xs), d, s, lbl);
    }
  }
}

/** Find first non-entry local label `(0 lbl)` with matching header `(1 d s)` and >= 1 bounce site. */
// local
function xaBeX64HbFind(xs: unknown, fullIr: unknown, seenAny: bigint, ltM: unknown, refM: unknown, indM: unknown, doneM: unknown, noMvRetP: unknown, unrefOkP: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    if (((head(ins) === 0n) &&
      (seenAny > 0n) &&
      al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins))) &&
      (!(indM.has(nth(1n, ins)))) &&
      (!(doneM.has(nth(1n, ins)))))) {
      const lbl = nth(1n, ins);
      const hm = xaBeX64HbMatchHdr(lbl, tail(xs), 5n, null, ltM, refM, indM, noMvRetP, unrefOkP);
      if (((!(hm === null)) && al_truthy(xaBeX64HbHasBounceP(fullIr, nth(0n, hm), nth(1n, hm), lbl)))) {
        return cons(lbl, hm);
      } else {
        return xaBeX64HbFind(tail(xs), fullIr, 1n, ltM, refM, indM, doneM, noMvRetP, unrefOkP);
      }
    } else {
      return xaBeX64HbFind(tail(xs), fullIr, 1n, ltM, refM, indM, doneM, noMvRetP, unrefOkP);
    }
  }
}

/**
 * Rewrite side-exit branches in `P` (forward order) where `s` is live at `T`, accumulating cold stubs `(0 T_fix) (1 s d) (7 T)`.
 * Always emit near rel32 `jcc` (`op 5`) for appended stubs so `op 6` (`jcc-s`) never overflows `rel8`.
 */
// local
function xaBeX64HbRwP(ps: unknown, d: bigint, s: bigint, lbl: unknown, k: bigint, ltM: unknown, noMvRetP: unknown, pAcc: unknown, stubsAcc: unknown): unknown {
  if ((ps === null)) {
    return cons(reverse(pAcc), reverse(stubsAcc));
  } else {
    const ins = head(ps);
    const op = head(ins);
    if ((((op === 5n) || (op === 6n)) &&
      (!(al_truthy(xaBeX64PpR2DeadSrP(s, (ltM.get(nth(2n, ins)) ?? null), ltM, noMvRetP, 64n)))))) {
      const flbl = (".L" + al_str(lbl) + "_r15hbf" + al_str(k));
      if (ltM.has(flbl)) {
        return null;
      } else {
        const nins = [5n, nth(1n, ins), flbl];
        const st = [[7n, nth(2n, ins)], [1n, s, d], [0n, flbl]];
        return xaBeX64HbRwP(tail(ps), d, s, lbl, al_wrap((k + 1n)), ltM, noMvRetP, cons(nins, pAcc), xaAppendFast(st, stubsAcc));
      }
    } else {
      return xaBeX64HbRwP(tail(ps), d, s, lbl, k, ltM, noMvRetP, cons(ins, pAcc), stubsAcc);
    }
  }
}

/** Pass 1: hoist `(1 d s)` between `(0 lbl)` and 16B-aligned `(0 lbl_in)`, emitting rewritten `P'`. */
// local
function xaBeX64HbRwHdr(xs: unknown, lbl: unknown, lblIn: unknown, d: bigint, s: bigint, plen: bigint, newP: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    if (((head(ins) === 0n) && al_equal(nth(1n, ins), lbl))) {
      const after = xaBeX64HbDropN(tail(xs), al_wrap((plen + 1n)));
      const hdr = xaAppendFast([ins, [1n, d, s], [51n], [0n, lblIn]], newP);
      return xaAppendFast(reverse(acc), xaAppendFast(hdr, after));
    } else {
      return xaBeX64HbRwHdr(tail(xs), lbl, lblIn, d, s, plen, newP, cons(ins, acc));
    }
  }
}

// local
function xaBeX64HbDropN(xs: unknown, n: bigint): unknown {
  if (((n <= 0n) || (xs === null))) {
    return xs;
  } else {
    return xaBeX64HbDropN(tail(xs), al_wrap((n - 1n)));
  }
}

/** Widen short `rel8` branches (`6 -> 5`, `8 -> 7`) so inserted header/alignment/sunk bytes never overflow `rel8`. */
// local
function xaBeX64HbWidenIns(ins: unknown): unknown {
  const op = head(ins);
  if ((op === 6n)) {
    return [5n, nth(1n, ins), nth(2n, ins)];
  } else if ((op === 8n)) {
    return [7n, nth(1n, ins)];
  } else {
    return ins;
  }
}

/** Pass 2: rewrite all `(1 s d); Q; (5|6|7|8 ... lbl)` bounce sites to `Q; (5|7 ... lbl_in) [sunk (1 s d)]` and widen short branches. */
// local
function xaBeX64HbRwBounces(xs: unknown, d: bigint, s: bigint, lbl: unknown, lblIn: unknown, ltM: unknown, noMvRetP: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    if (((head(ins) === 1n) && (nth(1n, ins) === s) && (nth(2n, ins) === d))) {
      const bm = xaBeX64HbMatchBounce(tail(xs), d, s, lbl, 2n, null);
      if ((bm === null)) {
        return xaBeX64HbRwBounces(tail(xs), d, s, lbl, lblIn, ltM, noMvRetP, cons(ins, acc));
      } else {
        const revQ = nth(0n, bm);
        const jins = nth(1n, bm);
        const rest = nth(2n, bm);
        const jop = head(jins);
        const nj = (((jop === 5n) || (jop === 6n)) ? [5n, nth(1n, jins), lblIn] : [7n, lblIn]);
        const needSink = (
          (al_bool((jop === 5n)) || al_bool((jop === 6n))) &&
          al_bool((!(al_truthy(xaBeX64PpR2DeadSrP(s, rest, ltM, noMvRetP, 64n)))))
        );
        const a1 = xaAppendFast(revQ, acc);
        const a2 = cons(nj, a1);
        const a3 = (al_truthy(needSink) ? cons([1n, s, d], a2) : a2);
        return xaBeX64HbRwBounces(rest, d, s, lbl, lblIn, ltM, noMvRetP, a3);
      }
    } else {
      return xaBeX64HbRwBounces(tail(xs), d, s, lbl, lblIn, ltM, noMvRetP, cons(xaBeX64HbWidenIns(ins), acc));
    }
  }
}

/** True when `ir` ends in an unconditional terminator (`ret`/`jmp`/`noreturn call`) with no trailing label so appended cold stubs cannot be fallen into. */
// local
function xaBeX64HbEndsTermP(xs: unknown, lastOp: unknown, lastArg: unknown): unknown {
  if ((xs === null)) {
    return (
      (lastOp === 21n)
        ? true
        : (
          (lastOp === 7n)
            ? true
            : ((lastOp === 8n) ? true : ((lastOp === 9n) ? xaBeX64NoreturnRtP(lastArg) : null))
        )
    );
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 50n) ||
      (op === 51n) ||
      (op === 191n) ||
      ((op === 75n) && (lastOp === 9n) && al_truthy(xaBeX64NoreturnRtP(lastArg))))) {
      return xaBeX64HbEndsTermP(tail(xs), lastOp, lastArg);
    } else {
      return xaBeX64HbEndsTermP(tail(xs), op, (pairp(tail(ins)) ? nth(1n, ins) : null));
    }
  }
}

// local
function xaBeX64PpR2HdrBounceLoop(ir: unknown, noMvRetP: unknown, unrefOkP: unknown, doneM: unknown, rem: bigint): unknown {
  if (((rem <= 0n) || (ir === null))) {
    return ir;
  } else {
    const ltM = xaBeX64PpLblTails(ir, new Map());
    const refM = xaBeX64PpRefLbls(ir, new Map());
    const indM = xaBeX64HbIndLbls(ir, new Map());
    const hit = xaBeX64HbFind(ir, ir, 0n, ltM, refM, indM, doneM, noMvRetP, unrefOkP);
    if ((hit === null)) {
      return ir;
    } else {
      const lbl = nth(0n, hit);
      const d = nth(1n, hit);
      const s = nth(2n, hit);
      const revP = nth(3n, hit);
      const lblIn = (".L" + al_str(lbl) + "_r15hb");
      if (ltM.has(lblIn)) {
        return xaBeX64PpR2HdrBounceLoop(ir, noMvRetP, unrefOkP, mapPut(doneM, lbl, true), al_wrap((rem - 1n)));
      } else {
        const pr = xaBeX64HbRwP(reverse(revP), d, s, lbl, 0n, ltM, noMvRetP, null, null);
        if (((pr === null) || (pairp(tail(pr)) && (!(al_truthy(xaBeX64HbEndsTermP(ir, -1n, null))))))) {
          return xaBeX64PpR2HdrBounceLoop(ir, noMvRetP, unrefOkP, mapPut(doneM, lbl, true), al_wrap((rem - 1n)));
        } else {
          const ir1 = xaBeX64HbRwHdr(ir, lbl, lblIn, d, s, xaListLen(revP), head(pr), null);
          const ir1b = ((tail(pr) === null) ? ir1 : xaAppendFast(ir1, tail(pr)));
          const lt1 = xaBeX64PpLblTails(ir1b, new Map());
          const ir2 = xaBeX64HbRwBounces(ir1b, d, s, lbl, lblIn, lt1, noMvRetP, null);
          return xaBeX64PpR2HdrBounceLoop(ir2, noMvRetP, unrefOkP, mapPut(mapPut(doneM, lbl, true), lblIn, true), al_wrap((rem - 1n)));
        }
      }
    }
  }
}

/** Fold `(1 tmp x) (34 tmp k) (23 x tmp)` (`k in 4..16`) into 1-insn `(77 x x (2^k+1))` when `tmp` and post-add flags are dead. */
// local
function xaBeX64PpTryMul2k1(ins: unknown, r1: unknown, ltM: unknown, noMvRetP: unknown): unknown {
  if (((!(nth(1n, ins) === nth(2n, ins))) &&
    (!(nth(1n, ins) === 4n)) &&
    (!(nth(1n, ins) === 5n)) &&
    pairp(r1) &&
    (head(head(r1)) === 34n) &&
    (nth(1n, head(r1)) === nth(1n, ins)) &&
    numberp(nth(2n, head(r1))) &&
    (nth(2n, head(r1)) >= 4n) &&
    (nth(2n, head(r1)) <= 16n) &&
    pairp(tail(r1)) &&
    (head(head(tail(r1))) === 23n) &&
    (nth(1n, head(tail(r1))) === nth(2n, ins)) &&
    (nth(2n, head(tail(r1))) === nth(1n, ins)) &&
    al_truthy(xaBeX64PpR2FlagsDeadP(tail(tail(r1)), 16n)) &&
    al_truthy(xaBeX64PpR2DeadSrP(nth(1n, ins), tail(tail(r1)), ltM, noMvRetP, 40n)))) {
    return cons(
      [[77n, nth(2n, ins), nth(2n, ins), al_wrap((al_wrap((1n << (nth(2n, head(r1)) & 63n))) + 1n))]],
      tail(tail(r1))
    );
  } else {
    return null;
  }
}

/** Scan a single-block straight-line MIR body for `(used-mask . kcount-map)` of repeated `(4 11 K); (76 cc d 11)` pairs. */
// local
function xaBeX64PpCmovScan(xs: unknown, um: unknown, cm: unknown, noMvRetP: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const rest = tail(xs);
    if (((op === 21n) && (rest === null))) {
      return cons(um, cm);
    } else if (((op === 0n) ||
      (op === 5n) ||
      (op === 6n) ||
      (op === 7n) ||
      (op === 8n) ||
      (op === 9n) ||
      (op === 18n) ||
      (op === 19n) ||
      (op === 21n))) {
      return null;
    } else {
      const m = xaBeX64CcwInsGprMask(ins);
      if ((m < 0n)) {
        return null;
      } else {
        const um1 = (um | m);
        const cm1 = (
          ((op === 4n) &&
            (nth(1n, ins) === 11n) &&
            numberp(nth(2n, ins)) &&
            al_truthy(xaBeX64I32Fits(nth(2n, ins))) &&
            pairp(rest) &&
            (head(head(rest)) === 76n) &&
            (nth(3n, head(rest)) === 11n) &&
            (!(nth(2n, head(rest)) === 11n)) &&
            al_truthy(xaBeX64PpR2DeadSrP(11n, tail(rest), new Map(), noMvRetP, 48n)))
            ? (() => {
              const k = nth(2n, ins);
              return mapPut(cm, k, al_wrap(((cm.has(k) ? (cm.get(k) ?? null) : 0n) + 1n)));
            })()
            : cm
        );
        return xaBeX64PpCmovScan(rest, um1, cm1, noMvRetP);
      }
    }
  }
}

/** Assign unused scratch GPRs from `cands` to constants with count >= 2 in `cm`; returns `(cons kreg-map init-rev)`. */
// local
function xaBeX64PpCmovAssign(ks: unknown, cm: unknown, um: unknown, cands: unknown, fdP: unknown, krm: unknown, inits: unknown): unknown {
  if (((ks === null) || (cands === null))) {
    return cons(krm, inits);
  } else {
    const k = head(ks);
    if (((cm.get(k) ?? null) < 2n)) {
      return xaBeX64PpCmovAssign(tail(ks), cm, um, cands, fdP, krm, inits);
    } else {
      const u = head(cands);
      if ((!((um & al_wrap((1n << (u & 63n)))) === 0n))) {
        return xaBeX64PpCmovAssign(ks, cm, um, tail(cands), fdP, krm, inits);
      } else {
        const initI = ((al_equal(k, 0n) && al_truthy(fdP)) ? [163n, u, u] : [4n, u, k]);
        return xaBeX64PpCmovAssign(tail(ks), cm, um, tail(cands), fdP, mapPut(krm, k, u), cons(initI, inits));
      }
    }
  }
}

/** Rewrite `(4 11 K); (76 cc d 11)` to `(76 cc d kreg)` across a single-block body using `krm`. */
// local
function xaBeX64PpCmovRw(xs: unknown, krm: unknown, noMvRetP: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const rest = tail(xs);
    if (((op === 4n) &&
      (nth(1n, ins) === 11n) &&
      krm.has(nth(2n, ins)) &&
      pairp(rest) &&
      (head(head(rest)) === 76n) &&
      (nth(3n, head(rest)) === 11n) &&
      (!(nth(2n, head(rest)) === 11n)) &&
      al_truthy(xaBeX64PpR2DeadSrP(11n, tail(rest), new Map(), noMvRetP, 48n)))) {
      const ci = head(rest);
      const u = (krm.get(nth(2n, ins)) ?? null);
      return xaBeX64PpCmovRw(tail(rest), krm, noMvRetP, cons([76n, nth(1n, ci), nth(2n, ci), u], acc));
    } else {
      return xaBeX64PpCmovRw(rest, krm, noMvRetP, cons(ins, acc));
    }
  }
}

/** Hoist repeated `cmovcc` immediate loads (`>= 2` uses of `mov $K, %r11; cmovcc %r11, dst`) into free volatile GPRs. */
// local
function xaBeX64PpHoistCmovConsts(ir: unknown, noMvRetP: unknown): unknown {
  if (((ir === null) || (!(head(head(ir)) === 0n)) || (tail(ir) === null))) {
    return ir;
  } else {
    const hdr = head(ir);
    const body = tail(ir);
    const sc = xaBeX64PpCmovScan(body, 0n, new Map(), noMvRetP);
    if (((sc === null) || (al_len(tail(sc)) === 0n))) {
      return ir;
    } else {
      const cands = (al_truthy(noMvRetP) ? [9n, 8n, 10n] : [9n, 10n]);
      const fdP = xaBeX64PpR2FlagsDeadP(body, 16n);
      const asg = xaBeX64PpCmovAssign(mapKeys(tail(sc)), tail(sc), head(sc), cands, fdP, new Map(), null);
      if ((al_len(head(asg)) === 0n)) {
        return ir;
      } else {
        return cons(hdr, xaRevPrepend(tail(asg), xaBeX64PpCmovRw(body, head(asg), noMvRetP, null)));
      }
    }
  }
}

/**
 * R17-6: Exact-liveness `select(cmp, 0|1, 1|0) -> cmp; setcc d; movzx d` (called from `xa-be-x64-lv-rw-extra` in `opts_a2`).
 * Matches `(4 d k1); cmp(10|22|28 a b); (4 t k2); (76 cc d t)` with `{k1,k2}=={0,1}`, `cmp` not touching `d`,
 * flag-preserving `op 4` (`mov-ri`, NEVER flag-clobbering `op 163`!), and both `t` and RFLAGS provably dead in `l_mi`.
 */
export function xaBeX64LvFoldCmovBool(ins: unknown, rem: unknown, out: unknown, outLives: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  const d = nth(1n, ins);
  const k1 = nth(2n, ins);
  if (((d === 4n) ||
    (d === 5n) ||
    (!(al_equal(k1, 0n) || al_equal(k1, 1n))) ||
    (out === null) ||
    (tail(out) === null) ||
    (tail(tail(out)) === null))) {
    return null;
  } else {
    const ci = nth(0n, out);
    const cop = head(ci);
    const ti = nth(1n, out);
    const top = head(ti);
    const mi = nth(2n, out);
    const lmi = nth(2n, outLives);
    const treg = ((top === 4n) ? nth(1n, ti) : -1n);
    const k2 = ((top === 4n) ? nth(2n, ti) : -1n);
    if ((((cop === 10n) || (cop === 22n) || (cop === 28n)) &&
      (!(nth(1n, ci) === d)) &&
      ((cop === 10n) || (!(nth(2n, ci) === d))) &&
      (treg >= 0n) &&
      (!(treg === d)) &&
      (!(treg === 4n)) &&
      (!(treg === 5n)) &&
      al_equal(k2, ((k1 === 0n) ? 1n : 0n)) &&
      (head(mi) === 76n) &&
      (nth(2n, mi) === d) &&
      (nth(3n, mi) === treg) &&
      al_truthy(xaBeX64InvertibleCcP(nth(1n, mi))) &&
      ((lmi & 65536n) === 0n) &&
      ((lmi & al_wrap((1n << (treg & 63n)))) === 0n))) {
      const cc = nth(1n, mi);
      const ncc = ((k1 === 0n) ? cc : xaBeX64InvertCc(cc));
      const tailO0 = tail(tail(tail(out)));
      const tailL0 = tail(tail(tail(outLives)));
      const dropSx = (pairp(tailO0) && al_equal(head(tailO0), [145n, 32n, d, d]));
      const tailO = (al_truthy(dropSx) ? tail(tailO0) : tailO0);
      const tailL = (al_truthy(dropSx) ? tail(tailL0) : tailL0);
      const lEnd = (al_truthy(dropSx) ? head(tailL0) : lmi);
      const i3 = [141n, d];
      const l3 = xaBeX64LvStep(i3, lEnd, lblToBid, liveInM, callArityM, retMask);
      const i2 = [140n, ncc, d];
      const l2 = xaBeX64LvStep(i2, l3, lblToBid, liveInM, callArityM, retMask);
      const l1 = xaBeX64LvStep(ci, l2, lblToBid, liveInM, callArityM, retMask);
      return [rem, l1, cons(ci, cons(i2, cons(i3, tailO))), cons(l2, cons(l3, cons(lEnd, tailL)))];
    } else {
      return null;
    }
  }
}

/**
 * R18-2: Exact-liveness `(1 t s)` folds (called from `xa-be-x64-lv-rw-extra`):
 *   (A) Dead-copy cmp fold: `(1 t s); (10|22|28 cmp using t)` with `t` dead in `out-lives[0]` -> substitute `s`!
 *   (B) Rule 28 (`bt-rr`, op 263) bitset membership collapse: `(1 t s); (31 t M); [(33 t K);] (10 t lim); (5 cc tgt)`.
 */
export function xaBeX64LvFoldBtMask(ins: unknown, rem: unknown, out: unknown, outLives: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  const treg = nth(1n, ins);
  const sreg = nth(2n, ins);
  if (((treg === sreg) ||
    (treg === 4n) ||
    (treg === 5n) ||
    (sreg === 4n) ||
    (sreg === 5n) ||
    (out === null))) {
    return null;
  } else {
    const i0 = nth(0n, out);
    const o0 = head(i0);
    const l0 = nth(0n, outLives);
    if (((((o0 === 10n) && (nth(1n, i0) === treg)) ||
        (((o0 === 22n) || (o0 === 28n)) && ((nth(1n, i0) === treg) || (nth(2n, i0) === treg)))) &&
      ((l0 & al_wrap((1n << (treg & 63n)))) === 0n))) {
      const nci = (
        (o0 === 10n)
          ? [10n, sreg, nth(2n, i0)]
          : [o0, ((nth(1n, i0) === treg) ? sreg : nth(1n, i0)), ((nth(2n, i0) === treg) ? sreg : nth(2n, i0))]
      );
      const nl = xaBeX64LvStep(nci, l0, lblToBid, liveInM, callArityM, retMask);
      return [rem, nl, cons(nci, tail(out)), outLives];
    } else if (((tail(out) === null) || (tail(tail(out)) === null))) {
      return null;
    } else {
      const i1 = i0;
      const hasXor = (
        al_bool((head(nth(1n, out)) === 33n)) &&
        (
          al_bool((nth(1n, nth(1n, out)) === treg)) &&
          (numberp(nth(2n, nth(1n, out))) && pairp(tail(tail(tail(out)))))
        )
      );
      const kval = (al_truthy(hasXor) ? nth(2n, nth(1n, out)) : 0n);
      const iCmp = (al_truthy(hasXor) ? nth(2n, out) : nth(1n, out));
      const iJcc = (al_truthy(hasXor) ? nth(3n, out) : nth(2n, out));
      const lJcc = (al_truthy(hasXor) ? nth(3n, outLives) : nth(2n, outLives));
      const mval = (((head(i1) === 31n) && (nth(1n, i1) === treg) && numberp(nth(2n, i1))) ? nth(2n, i1) : -1n);
      const cval = (
        ((head(iCmp) === 10n) && (nth(1n, iCmp) === treg) && numberp(nth(2n, iCmp)))
          ? nth(2n, iCmp)
          : -1n
      );
      const cc = ((head(iJcc) === 5n) ? nth(1n, iJcc) : "");
      const lTgt = ((head(iJcc) === 5n) ? xaBeX64LvTgtIn(nth(2n, iJcc), lblToBid, liveInM) : -1n);
      const lBoth = ((lTgt >= 0n) ? (lJcc | lTgt) : -1n);
      if ((!(((mval === 7n) || (mval === 15n)) &&
        (kval >= 0n) &&
        (kval <= mval) &&
        (cval >= 1n) &&
        (cval <= mval) &&
        (al_equal(cc, "b") || al_equal(cc, "ae")) &&
        (lBoth >= 0n) &&
        ((lBoth & 65536n) === 0n) &&
        ((lBoth & al_wrap((1n << (treg & 63n)))) === 0n)))) {
        return null;
      } else {
        const ml = xaBeX64PpBtLowmask(0n, mval, kval, cval, 0n);
        const full = ((mval === 7n) ? 255n : 65535n);
        const lim = ((mval === 7n) ? 16n : 4096n);
        const mul = ((mval === 7n) ? 72340172838076673n : 281479271743489n);
        const inv = (ml ^ full);
        const useInv = (al_bool((ml >= lim)) && al_bool((inv < lim)));
        const fits = ((ml < lim) ? true : useInv);
        if ((!al_truthy(fits))) {
          return null;
        } else {
          const mask = al_wrap(((al_truthy(useInv) ? inv : ml) * mul));
          const ncc = (al_truthy(useInv) ? xaBeX64InvertCc(cc) : cc);
          const tailO = (al_truthy(hasXor) ? tail(tail(tail(tail(out)))) : tail(tail(tail(out))));
          const tailL = (al_truthy(hasXor) ? tail(tail(tail(tail(outLives)))) : tail(tail(tail(outLives))));
          const jnew = [5n, ncc, nth(2n, iJcc)];
          const lj = xaBeX64LvStep(jnew, lJcc, lblToBid, liveInM, callArityM, retMask);
          const ibt = [263n, treg, sreg];
          const lbt = xaBeX64LvStep(ibt, lj, lblToBid, liveInM, callArityM, retMask);
          const imv = [4n, treg, mask];
          const lmv = xaBeX64LvStep(imv, lbt, lblToBid, liveInM, callArityM, retMask);
          return [rem, lmv, cons(imv, cons(ibt, cons(jnew, tailO))), cons(lbt, cons(lj, cons(lJcc, tailL)))];
        }
      }
    }
  }
}

export function xaBeX64PpR2PassEx4(ir: unknown, noMvRetP: unknown, unrefOkP: unknown, hbLblOkP: unknown): unknown {
  if ((ir === null)) {
    return ir;
  } else {
    const lt1 = xaBeX64PpLblTails(ir, new Map());
    const rf1 = (
      ((!al_truthy(unrefOkP)) || al_truthy(xaBeX64PpHasIndirectLblP(ir)))
        ? null
        : xaBeX64PpRefLbls(ir, new Map())
    );
    const st1 = xaBeX64PpSt32Disps(ir, new Map());
    const pm1 = xaBeX64PpLblPos(ir, 0n, new Map());
    const lp1 = cons(pm1, xaBeX64PpBkHdrs(ir, 0n, pm1, new Map()));
    const r1 = xaBeX64PpR2LoopEx3(ir, lt1, rf1, st1, lp1, 0n, noMvRetP, null, null);
    const irMid = (
      (!al_truthy(tail(r1)))
        ? ir
        : (() => {
          const ir1 = head(r1);
          const rf2 = (
            ((!al_truthy(unrefOkP)) || al_truthy(xaBeX64PpHasIndirectLblP(ir1)))
              ? null
              : xaBeX64PpRefLbls(ir1, new Map())
          );
          const st2 = xaBeX64PpSt32Disps(ir1, new Map());
          const pm2 = xaBeX64PpLblPos(ir1, 0n, new Map());
          const lp2 = cons(pm2, xaBeX64PpBkHdrs(ir1, 0n, pm2, new Map()));
          const r2 = xaBeX64PpR2LoopEx3(ir1, xaBeX64PpLblTails(ir1, new Map()), rf2, st2, lp2, 0n, noMvRetP, null, null);
          if (al_truthy(tail(r2))) {
            return head(r2);
          } else {
            return ir1;
          }
        })()
    );
    const irHb = xaBeX64PpR2HdrBounceLoop(irMid, noMvRetP, hbLblOkP, new Map(), 4n);
    const irHc = xaBeX64PpHoistCmovConsts(irHb, noMvRetP);
    return xaBeX64PpHoistBtMask(irHc, noMvRetP);
  }
}

export function xaBeX64PpR2PassEx3(ir: unknown, noMvRetP: unknown, unrefOkP: unknown): unknown {
  return xaBeX64PpR2PassEx4(ir, noMvRetP, unrefOkP, unrefOkP);
}

/** Legacy wrappers default `unref-ok-p` to `nil` (fail-closed when EH/debug side-tables are unknown to caller). */
export function xaBeX64PpR2PassEx(ir: unknown, noMvRetP: unknown): unknown {
  return xaBeX64PpR2PassEx3(ir, noMvRetP, null);
}

export function xaBeX64PpR2Pass(ir: unknown): unknown {
  return xaBeX64PpR2PassEx3(ir, null, null);
}

/**
 * Match `[0..2 non-flag mov-rr/mov-ri] + (76 "ne"|"e" dst src)` after `(140 cc c) (141 c) (28 c c)` when post-cmov
 * flags are dead; returns `(cons rev-emitted rest)` or nil.
 */
// local
function xaBeX64PpTrySetccCmov(cc: unknown, c: bigint, xs: unknown, ltM: unknown, noMvRetP: unknown): unknown {
  return xaBeX64PpScmLoop(cc, c, xs, 0n, null, ltM, noMvRetP);
}

/** Inner scanner for `xa-be-x64-pp-try-setcc-cmov` (excludes `(4 r 0)` in case zero-imm mov lowers to `xor` clobbering RFLAGS). */
// local
function xaBeX64PpScmLoop(cc: unknown, c: bigint, xs: unknown, k: bigint, mid: unknown, ltM: unknown, noMvRetP: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 76n) &&
      (al_equal(nth(1n, ins), "ne") || al_equal(nth(1n, ins), "e")) &&
      (!(nth(2n, ins) === c)) &&
      (!(nth(3n, ins) === c)) &&
      al_truthy(xaBeX64PpR2FlagsDeadP(tail(xs), 16n)))) {
      const ecc = (al_equal(nth(1n, ins), "ne") ? cc : xaBeX64InvertCc(cc));
      const cDead = al_or(
        xaBeX64PpOverwritesSoonSrP(c, tail(xs), ltM, 28n, null),
        () => xaBeX64PpR2DeadSrP(c, tail(xs), ltM, noMvRetP, 40n)
      );
      if (al_truthy(cDead)) {
        return cons(cons([76n, ecc, nth(2n, ins), nth(3n, ins)], mid), tail(xs));
      } else {
        return cons(
          cons([76n, ecc, nth(2n, ins), nth(3n, ins)], xaAppendFast(mid, [[141n, c], [140n, cc, c]])),
          tail(xs)
        );
      }
    } else if (((k < 2n) &&
      (((op === 1n) && (!(nth(1n, ins) === c)) && (!(nth(2n, ins) === c))) ||
        ((op === 4n) && (!(nth(1n, ins) === c)))))) {
      return xaBeX64PpScmLoop(cc, c, tail(xs), al_wrap((k + 1n)), cons(ins, mid), ltM, noMvRetP);
    } else {
      return null;
    }
  }
}

/**
 * Drop redundant `(145 32 r r)` (`movslq r32, r64`) after zero-extending `(135 r base off)` (`movl mem, r32`) when
 * the following instruction(s) produce bit-identical results & flags:
 *   (a) `(31 r mask)` (`and-ri`) with `0 <= mask <= 2^31-1` (bits 63..31 of mask are 0 -> identical 64-bit result & flags),
 *   (b) `(28 r r)` + `(5|6 "e"|"ne" tgt)` (R2 Rule 18) or `(28 r r)` + `(140 "e"|"ne" r)` + `(141 r)` with flags dead after,
 *   (c) `(10 r imm)` (`0 <= imm <= 2^31-1`) + `(5|6 "e"|"ne" tgt)` with `r` & flags dead on both taken and fallthrough edges.
 */
// local
function xaBeX64PpTryDropSext32(ins: unknown, r2: unknown, ltM: unknown, noMvRetP: unknown): unknown {
  const r = nth(1n, ins);
  const nx = head(r2);
  const nop = head(nx);
  const r3 = tail(r2);
  if (((nop === 31n) && (nth(1n, nx) === r) && (nth(2n, nx) >= 0n) && (nth(2n, nx) <= 2147483647n))) {
    return cons([ins], r2);
  } else if ((al_equal(nx, [28n, r, r]) && pairp(r3))) {
    const b = head(r3);
    const bop = head(head(r3));
    if ((((bop === 5n) || (bop === 6n)) &&
      al_truthy((() => {
        const cc = nth(1n, b);
        const tgt = nth(2n, b);
        const tl = (ltM.get(nth(2n, b)) ?? null);
        return al_or(
          (
            al_equal(cc, "ne")
              ? (
                (!(tl === null))
                  ? (
                    al_truthy(xaBeX64PpR2FlagsDeadP(tl, 16n))
                      ? (
                        al_truthy(xaBeX64PpR2FlagsDeadP(tail(r3), 16n))
                          ? al_or(
                            xaBeX64PpDeadAtLblP(r, tgt, ltM, null),
                            () => al_or(
                              xaBeX64PpLblOverwritesP(r, tgt, ltM),
                              () => xaBeX64PpR2DeadSrP(r, tl, ltM, noMvRetP, 120n)
                            )
                          )
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          ),
          () => (
            al_equal(cc, "e")
              ? (
                (!(tl === null))
                  ? (
                    al_truthy(xaBeX64PpR2FlagsDeadP(tl, 16n))
                      ? (
                        al_truthy(xaBeX64PpFlagsDeadP(tail(r3), 16n))
                          ? xaBeX64PpOverwritesSoonSrP(r, tail(r3), ltM, 8n, null)
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          )
        );
      })()))) {
      return cons([ins], r2);
    } else if (((bop === 140n) &&
      (al_equal(nth(1n, b), "e") || al_equal(nth(1n, b), "ne")) &&
      (nth(2n, b) === r) &&
      pairp(tail(r3)) &&
      al_equal(head(tail(r3)), [141n, r]) &&
      al_truthy(xaBeX64PpR2FlagsDeadP(tail(tail(r3)), 16n)))) {
      return cons([ins], r2);
    } else {
      return null;
    }
  } else if (((nop === 10n) &&
    (nth(1n, nx) === r) &&
    (nth(2n, nx) >= 0n) &&
    (nth(2n, nx) <= 2147483647n) &&
    pairp(r3) &&
    ((head(head(r3)) === 5n) || (head(head(r3)) === 6n)) &&
    (al_equal(nth(1n, head(r3)), "e") || al_equal(nth(1n, head(r3)), "ne")))) {
    const tgt = nth(2n, head(r3));
    const tl = (ltM.get(tgt) ?? null);
    if (((!(tl === null)) &&
      al_truthy(xaBeX64PpR2DeadSrP(r, r3, ltM, noMvRetP, 40n)) &&
      al_truthy(xaBeX64PpR2FlagsDeadP(tail(r3), 16n)) &&
      al_truthy(xaBeX64PpR2FlagsDeadP(tl, 16n)))) {
      return cons([ins], r2);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Rule (18c) helper: eliminate/fold/downgrade redundant `(145 32 d2 d)` after `(120 d base idx disp)` or `(145 32 d s)`. */
// local
function xaBeX64PpTryFoldSext32After(ins: unknown, nx: unknown, r2: unknown, ltM: unknown, noMvRetP: unknown): unknown {
  const op = head(ins);
  const d = ((op === 120n) ? nth(1n, ins) : nth(2n, ins));
  const d2 = nth(2n, nx);
  if ((d2 === d)) {
    return cons([ins], r2);
  } else if (al_truthy(xaBeX64PpR2DeadSrP(d, r2, ltM, noMvRetP, 40n))) {
    if ((op === 120n)) {
      const dp = xaIdxDisp(ins);
      return cons(
        [
          (
            (dp === 0n)
              ? [120n, d2, nth(2n, ins), nth(3n, ins)]
              : [120n, d2, nth(2n, ins), nth(3n, ins), dp]
          )
        ],
        r2
      );
    } else {
      return cons([[145n, 32n, d2, nth(3n, ins)]], r2);
    }
  } else if ((pairp(r2) &&
    (head(head(r2)) === 10n) &&
    (nth(1n, head(r2)) === d2) &&
    al_truthy(xaBeX64PpR2DeadSrP(d2, tail(r2), ltM, noMvRetP, 40n)))) {
    return cons([[10n, d, nth(2n, head(r2))], ins], tail(r2));
  } else if ((pairp(r2) &&
    (head(head(r2)) === 22n) &&
    ((nth(1n, head(r2)) === d2) || (nth(2n, head(r2)) === d2)) &&
    al_truthy(xaBeX64PpR2DeadSrP(d2, tail(r2), ltM, noMvRetP, 96n)))) {
    const c1 = ((nth(1n, head(r2)) === d2) ? d : nth(1n, head(r2)));
    const c2 = ((nth(2n, head(r2)) === d2) ? d : nth(2n, head(r2)));
    return cons([[22n, c1, c2], ins], tail(r2));
  } else {
    return cons([[1n, d2, d], ins], r2);
  }
}

/**
 * Rule (20) helper: rewrite SIB load/store `m` replacing index `idx` with `base` and displacement `disp + K*S` when
 * `disp2` fits in signed 32-bit `[-2147483648, 2147483647]`. Returns rewritten instruction or `nil`.
 */
// local
function xaBeX64PpLeaSibRw(idx: bigint, base: bigint, k: bigint, m: unknown): unknown {
  const op = head(m);
  if ((((op === 40n) || (op === 42n) || (op === 44n) || (op === 120n)) && (nth(3n, m) === idx))) {
    const sc = ((op === 40n) ? 1n : ((op === 44n) ? 8n : 4n));
    const d2 = al_wrap((xaIdxDisp(m) + al_wrap((k * sc))));
    if (((d2 >= -2147483648n) && (d2 <= 2147483647n))) {
      return [op, nth(1n, m), nth(2n, m), base, d2];
    } else {
      return null;
    }
  } else if ((((op === 41n) || (op === 43n) || (op === 45n)) && (nth(2n, m) === idx))) {
    const sc = ((op === 41n) ? 1n : ((op === 45n) ? 8n : 4n));
    const d2 = al_wrap((xaIdxDisp(m) + al_wrap((k * sc))));
    if (((d2 >= -2147483648n) && (d2 <= 2147483647n))) {
      return [op, nth(1n, m), base, nth(3n, m), d2];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

// local
function xaBeX64PpTryLeaSib(ins: unknown, r1: unknown): unknown {
  if ((r1 === null)) {
    return null;
  } else {
    const idx = nth(1n, ins);
    const base = nth(2n, ins);
    const k = nth(3n, ins);
    const rw0 = xaBeX64PpLeaSibRw(idx, base, k, head(r1));
    if ((!(rw0 === null))) {
      return cons([rw0, ins], tail(r1));
    } else if ((al_truthy((() => {
        const c0 = head(head(r1));
        return (
          al_bool((c0 === 10n)) ||
          (al_bool((c0 === 22n)) || (al_bool((c0 === 13n)) || al_bool((c0 === 28n))))
        );
      })()) &&
      pairp(tail(r1)) &&
      al_truthy((() => {
        const b0 = head(head(tail(r1)));
        return (al_bool((b0 === 5n)) || al_bool((b0 === 6n)));
      })()) &&
      pairp(tail(tail(r1))))) {
      const rw2 = xaBeX64PpLeaSibRw(idx, base, k, head(tail(tail(r1))));
      if ((!(rw2 === null))) {
        return cons([rw2, head(tail(r1)), head(r1), ins], tail(tail(tail(r1))));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/**
 * Rule (22) worklist proof: returns `t` iff register `r` has ZERO reachable uses sensitive to bits 63..32
 * (i.e. `zext32(v)` is 100% observationally indistinguishable from `sext32(v)` on every reachable path).
 */
// local
function xaBeX64PpHi32DeadWl(r: bigint, xs: unknown, wl: unknown, seen: unknown, ltM: unknown, singleRetP: unknown, fuel: bigint): unknown {
  if ((fuel <= 0n)) {
    return null;
  } else if ((xs === null)) {
    if ((wl === null)) {
      return true;
    } else {
      return xaBeX64PpHi32DeadWl(r, head(wl), tail(wl), seen, ltM, singleRetP, fuel);
    }
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((((op === 2n) && (nth(1n, ins) === r) && (!(nth(2n, ins) === r))) ||
      ((op === 4n) && (nth(1n, ins) === r)) ||
      ((op === 1n) && (nth(1n, ins) === r) && (!(nth(2n, ins) === r))) ||
      ((op === 14n) && (nth(1n, ins) === r) && (!(nth(2n, ins) === r))) ||
      (((op === 135n) || (op === 261n)) && (nth(1n, ins) === r) && (!(nth(2n, ins) === r))) ||
      (((op === 40n) || (op === 42n) || (op === 44n) || (op === 120n) || (op === 148n)) &&
        (nth(1n, ins) === r) &&
        (!(nth(2n, ins) === r)) &&
        (!(nth(3n, ins) === r))) ||
      ((op === 19n) && (nth(1n, ins) === r) && (!(r === 4n))) ||
      (((op === 27n) || (op === 163n)) && (nth(1n, ins) === r) && (nth(2n, ins) === r)))) {
      if ((wl === null)) {
        return true;
      } else {
        return xaBeX64PpHi32DeadWl(r, head(wl), tail(wl), seen, ltM, singleRetP, al_wrap((fuel - 1n)));
      }
    } else if (((op === 19n) && (!(nth(1n, ins) === r)))) {
      return xaBeX64PpHi32DeadWl(r, tail(xs), wl, seen, ltM, singleRetP, al_wrap((fuel - 1n)));
    } else if (((op === 31n) && (nth(1n, ins) === r) && (nth(2n, ins) >= 0n) && (nth(2n, ins) <= 2147483647n))) {
      if ((wl === null)) {
        return true;
      } else {
        return xaBeX64PpHi32DeadWl(r, head(wl), tail(wl), seen, ltM, singleRetP, al_wrap((fuel - 1n)));
      }
    } else if (((op === 1n) &&
      (nth(2n, ins) === r) &&
      (!(nth(1n, ins) === r)) &&
      pairp(tail(xs)) &&
      al_truthy((() => {
        const nx = head(tail(xs));
        return (
          al_bool((head(nx) === 31n)) &&
          (
            al_bool((nth(1n, nx) === nth(1n, ins))) &&
            (al_bool((nth(2n, nx) >= 0n)) && al_bool((nth(2n, nx) <= 2147483647n)))
          )
        );
      })()))) {
      return xaBeX64PpHi32DeadWl(r, tail(tail(xs)), wl, seen, ltM, singleRetP, al_wrap((fuel - 1n)));
    } else if ((((op === 32n) || (op === 33n)) &&
      (nth(1n, ins) === r) &&
      (nth(2n, ins) >= 0n) &&
      (nth(2n, ins) <= 2147483647n) &&
      al_truthy(xaBeX64PpR2FlagsDeadP(tail(xs), 16n)))) {
      return xaBeX64PpHi32DeadWl(r, tail(xs), wl, seen, ltM, singleRetP, al_wrap((fuel - 1n)));
    } else if (((op === 263n) && (nth(2n, ins) === r) && (!(nth(1n, ins) === r)))) {
      return xaBeX64PpHi32DeadWl(r, tail(xs), wl, seen, ltM, singleRetP, al_wrap((fuel - 1n)));
    } else if ((((op === 43n) && (nth(3n, ins) === r) && (!(nth(1n, ins) === r)) && (!(nth(2n, ins) === r))) ||
      ((op === 136n) && (nth(3n, ins) === r) && (!(nth(1n, ins) === r))))) {
      return xaBeX64PpHi32DeadWl(r, tail(xs), wl, seen, ltM, singleRetP, al_wrap((fuel - 1n)));
    } else if (((((op === 10n) && (nth(1n, ins) === r) && (nth(2n, ins) >= 0n) && (nth(2n, ins) <= 2147483647n)) ||
        al_equal(ins, [28n, r, r])) &&
      pairp(tail(xs)) &&
      al_truthy((() => {
        const jc = head(tail(xs));
        return (
          ((head(jc) === 5n) || (head(jc) === 6n))
            ? (
              (al_equal(nth(1n, jc), "e") || al_equal(nth(1n, jc), "ne"))
                ? (
                  (xaListLen(wl) < 10n)
                    ? (() => {
                      const tl = (ltM.get(nth(2n, jc)) ?? null);
                      return (
                        (!(tl === null))
                          ? (al_truthy(xaBeX64PpR2FlagsDeadP(tail(tail(xs)), 16n)) ? xaBeX64PpR2FlagsDeadP(tl, 16n) : null)
                          : null
                      );
                    })()
                    : null
                )
                : null
            )
            : null
        );
      })()))) {
      const lbl = nth(2n, head(tail(xs)));
      const t1 = (ltM.get(lbl) ?? null);
      if (seen.has(lbl)) {
        return xaBeX64PpHi32DeadWl(r, tail(tail(xs)), wl, seen, ltM, singleRetP, al_wrap((fuel - 1n)));
      } else {
        return xaBeX64PpHi32DeadWl(r, tail(tail(xs)), cons(t1, wl), mapPut(seen, lbl, true), ltM, singleRetP, al_wrap((fuel - 1n)));
      }
    } else if ((((op === 7n) || (op === 9n)) && al_truthy(xaBeX64NoreturnRtP(nth(1n, ins))))) {
      if (((r === 4n) || (r === 5n))) {
        return null;
      } else if (((!(al_truthy(xaBeX64NoreturnRt0P(nth(1n, ins))))) &&
        ((r === 1n) || (r === 2n) || (r === 6n) || (r === 7n) || (r === 8n) || (r === 9n)))) {
        return null;
      } else if ((wl === null)) {
        return true;
      } else {
        return xaBeX64PpHi32DeadWl(r, head(wl), tail(wl), seen, ltM, singleRetP, al_wrap((fuel - 1n)));
      }
    } else if (((op === 7n) || (op === 8n))) {
      const lbl = nth(1n, ins);
      if (seen.has(lbl)) {
        if ((wl === null)) {
          return true;
        } else {
          return xaBeX64PpHi32DeadWl(r, head(wl), tail(wl), seen, ltM, singleRetP, al_wrap((fuel - 1n)));
        }
      } else {
        const t1 = (ltM.get(lbl) ?? null);
        if ((t1 === null)) {
          return null;
        } else {
          return xaBeX64PpHi32DeadWl(r, t1, wl, mapPut(seen, lbl, true), ltM, singleRetP, al_wrap((fuel - 1n)));
        }
      }
    } else if ((op === 0n)) {
      const lbl = nth(1n, ins);
      if (seen.has(lbl)) {
        if ((wl === null)) {
          return true;
        } else {
          return xaBeX64PpHi32DeadWl(r, head(wl), tail(wl), seen, ltM, singleRetP, al_wrap((fuel - 1n)));
        }
      } else {
        return xaBeX64PpHi32DeadWl(r, tail(xs), wl, mapPut(seen, lbl, true), ltM, singleRetP, al_wrap((fuel - 1n)));
      }
    } else if (((op === 50n) || (op === 51n) || (op === 191n))) {
      return xaBeX64PpHi32DeadWl(r, tail(xs), wl, seen, ltM, singleRetP, al_wrap((fuel - 1n)));
    } else if ((op === 21n)) {
      if (((r === 6n) ||
        (r === 7n) ||
        (r === 9n) ||
        (r === 10n) ||
        (r === 11n) ||
        (al_truthy(singleRetP) &&
          ((r === 1n) || (r === 8n) || (al_eq(singleRetP, sym("sr1")) && (r === 2n)))))) {
        if ((wl === null)) {
          return true;
        } else {
          return xaBeX64PpHi32DeadWl(r, head(wl), tail(wl), seen, ltM, singleRetP, al_wrap((fuel - 1n)));
        }
      } else {
        return null;
      }
    } else if ((((op === 5n) || (op === 6n)) && (xaListLen(wl) < 10n))) {
      const lbl = nth(2n, ins);
      if (seen.has(lbl)) {
        return xaBeX64PpHi32DeadWl(r, tail(xs), wl, seen, ltM, singleRetP, al_wrap((fuel - 1n)));
      } else {
        const t1 = (ltM.get(lbl) ?? null);
        if ((t1 === null)) {
          return null;
        } else {
          return xaBeX64PpHi32DeadWl(r, tail(xs), cons(t1, wl), mapPut(seen, lbl, true), ltM, singleRetP, al_wrap((fuel - 1n)));
        }
      }
    } else if (((op === 5n) || (op === 6n) || (op === 9n))) {
      return null;
    } else {
      const m = xaBeX64CcwInsGprMask(ins);
      if (((m >= 0n) && ((m & al_wrap((1n << (r & 63n)))) === 0n))) {
        return xaBeX64PpHi32DeadWl(r, tail(xs), wl, seen, ltM, singleRetP, al_wrap((fuel - 1n)));
      } else {
        return null;
      }
    }
  }
}

