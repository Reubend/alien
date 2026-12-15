// [Alien pure view (ts) | 157 fns, 0 structs | 0 effectful]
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

/** Read-only presence check for `r` in copy alist to avoid allocating when absent. */
export function xaBeA64PeepAlHasCopyP(r: bigint, al: XaBeA64RegPairList): boolean {
  if ((al === null)) {
    return null;
  } else if (((head(head(al)) === r) || (tail(head(al)) === r))) {
    return true;
  } else {
    return xaBeA64PeepAlHasCopyP(r, tail(al));
  }
}

/** Remove all register-copy entries mentioning `r`, relinking any remaining peers `(p2 . r)` to the first peer `p1`. */
export function xaBeA64PeepAlDelCopyLoop(r: bigint, al: XaBeA64RegPairList, peer: bigint, acc: XaBeA64RegPairList): XaBeA64RegPairList {
  if ((al === null)) {
    return acc;
  } else {
    const p = head(al);
    if (((head(p) === r) || (tail(p) === r))) {
      const other = ((head(p) === r) ? tail(p) : head(p));
      if ((other === r)) {
        return xaBeA64PeepAlDelCopyLoop(r, tail(al), peer, acc);
      } else if ((peer < 0n)) {
        return xaBeA64PeepAlDelCopyLoop(r, tail(al), other, acc);
      } else if ((other === peer)) {
        return xaBeA64PeepAlDelCopyLoop(r, tail(al), peer, acc);
      } else {
        return xaBeA64PeepAlDelCopyLoop(r, tail(al), peer, cons(cons(other, peer), acc));
      }
    } else {
      return xaBeA64PeepAlDelCopyLoop(r, tail(al), peer, cons(p, acc));
    }
  }
}

/** Remove register-copy entries mentioning `r`, returning `al` unchanged without allocation when absent. */
export function xaBeA64PeepAlDelCopy(r: bigint, al: XaBeA64RegPairList, acc: XaBeA64RegPairList): XaBeA64RegPairList {
  if (((acc === null) && (!(al_truthy(xaBeA64PeepAlHasCopyP(r, al)))))) {
    return al;
  } else {
    return xaBeA64PeepAlDelCopyLoop(r, al, -1n, acc);
  }
}

/** Read-only presence check for `r` in CSE alist (including 2-reg `orr-r` entries) to avoid allocating when absent. */
export function xaBeA64PeepAlHasAndP(r: bigint, al: unknown): boolean {
  if ((al === null)) {
    return null;
  } else if (al_truthy((() => {
    const p = head(al);
    return (
      al_bool((head(p) === r)) ||
      (
        al_bool((head(tail(p)) === r)) ||
        (al_eq(nth(1n, tail(p)), sym("orr-r")) && al_bool((nth(2n, tail(p)) === r)))
      )
    );
  })())) {
    return true;
  } else {
    return xaBeA64PeepAlHasAndP(r, tail(al));
  }
}

/** Tail-recursive filter removing CSE entries mentioning `r` (including 2-reg `orr-r` entries). */
export function xaBeA64PeepAlDelAndLoop(r: bigint, al: unknown, acc: unknown): unknown {
  if ((al === null)) {
    return acc;
  } else {
    const p = head(al);
    if (((head(p) === r) ||
      (head(tail(p)) === r) ||
      (al_eq(nth(1n, tail(p)), sym("orr-r")) && (nth(2n, tail(p)) === r)))) {
      return xaBeA64PeepAlDelAndLoop(r, tail(al), acc);
    } else {
      return xaBeA64PeepAlDelAndLoop(r, tail(al), cons(p, acc));
    }
  }
}

/** Remove all bitmask-AND/CSE cache entries whose target or source register equals `r` (zero-alloc when absent). */
export function xaBeA64PeepAlDelAnd(r: bigint, al: unknown, acc: unknown): unknown {
  if (((acc === null) && (!(al_truthy(xaBeA64PeepAlHasAndP(r, al)))))) {
    return al;
  } else {
    return xaBeA64PeepAlDelAndLoop(r, al, acc);
  }
}

/** Read-only presence check for register `r` in slot cache alist. */
export function xaBeA64PeepAlHasSlotRegP(r: bigint, al: XaBeA64RegPairList): boolean {
  if ((al === null)) {
    return null;
  } else if ((tail(head(al)) === r)) {
    return true;
  } else {
    return xaBeA64PeepAlHasSlotRegP(r, tail(al));
  }
}

/** Tail-recursive filter removing slot-cache entries holding register `r`. */
export function xaBeA64PeepAlDelSlotRegLoop(r: bigint, al: XaBeA64RegPairList, acc: XaBeA64RegPairList): XaBeA64RegPairList {
  if ((al === null)) {
    return acc;
  } else {
    const p = head(al);
    if ((tail(p) === r)) {
      return xaBeA64PeepAlDelSlotRegLoop(r, tail(al), acc);
    } else {
      return xaBeA64PeepAlDelSlotRegLoop(r, tail(al), cons(p, acc));
    }
  }
}

/** Invalidate cached stack-slot entries holding register `r` (zero-alloc when absent). */
export function xaBeA64PeepAlDelSlotReg(r: bigint, al: XaBeA64RegPairList, acc: XaBeA64RegPairList): XaBeA64RegPairList {
  if (((acc === null) && (!(al_truthy(xaBeA64PeepAlHasSlotRegP(r, al)))))) {
    return al;
  } else {
    return xaBeA64PeepAlDelSlotRegLoop(r, al, acc);
  }
}

/** Read-only presence check for offset `off` in slot cache alist. */
export function xaBeA64PeepAlHasSlotOffP<V>(off: bigint, al: XaBeA64Alist<bigint, V>): boolean {
  if ((al === null)) {
    return null;
  } else if ((head(head(al)) === off)) {
    return true;
  } else {
    return xaBeA64PeepAlHasSlotOffP(off, tail(al));
  }
}

/** Tail-recursive filter removing slot-cache entries for frame offset `off`. */
export function xaBeA64PeepAlDelSlotOffLoop<V>(off: bigint, al: XaBeA64Alist<bigint, V>, acc: XaBeA64Alist<bigint, V>): XaBeA64Alist<bigint, V> {
  if ((al === null)) {
    return acc;
  } else {
    const p = head(al);
    if ((head(p) === off)) {
      return xaBeA64PeepAlDelSlotOffLoop(off, tail(al), acc);
    } else {
      return xaBeA64PeepAlDelSlotOffLoop(off, tail(al), cons(p, acc));
    }
  }
}

/** Invalidate cached stack-slot entries for frame offset `off` (zero-alloc when absent). */
export function xaBeA64PeepAlDelSlotOff<V>(off: bigint, al: XaBeA64Alist<bigint, V>, acc: XaBeA64Alist<bigint, V>): XaBeA64Alist<bigint, V> {
  if (((acc === null) && (!(al_truthy(xaBeA64PeepAlHasSlotOffP(off, al)))))) {
    return al;
  } else {
    return xaBeA64PeepAlDelSlotOffLoop(off, al, acc);
  }
}

/** Invalidate cached stack-slot entries whose `[k, k+w)` byte range overlaps `[off, off+w)`. */
export function xaBeA64PeepAlDelSlotOverlap<V>(off: bigint, w: bigint, al: XaBeA64Alist<bigint, V>, acc: XaBeA64Alist<bigint, V>): XaBeA64Alist<bigint, V> {
  if ((al === null)) {
    return acc;
  } else {
    const p = head(al);
    const k = head(p);
    if (((al_wrap((k + w)) > off) && (k < al_wrap((off + w))))) {
      return xaBeA64PeepAlDelSlotOverlap(off, w, tail(al), acc);
    } else {
      return xaBeA64PeepAlDelSlotOverlap(off, w, tail(al), cons(p, acc));
    }
  }
}

/** Collect the set of all labels referenced by branches, address loads, or jump-table entries in an AArch64 IR list. */
export function xaBeA64PeepCountRefs(xs: unknown, refM: unknown): unknown {
  if ((xs === null)) {
    return refM;
  } else {
    const ins = head(xs);
    const op = head(ins);
    switch (op) {
      case sym("b"):
      case sym("b-far"):
      case sym("u64-lbl"):
      case sym("addr"):
      {
        const l = nth(1n, ins);
        return xaBeA64PeepCountRefs(tail(xs), (refM.has(l) ? refM : mapPut(refM, l, true)));
      }
      case sym("bcond"):
      case sym("bcond-far"):
      case sym("cbz"):
      case sym("cbz-far"):
      case sym("cbnz"):
      case sym("cbnz-far"):
      case sym("adr-lbl"):
      case sym("adr-lbl-add"):
      case sym("adr-ldr-x"):
      {
        const l = nth(2n, ins);
        return xaBeA64PeepCountRefs(tail(xs), (refM.has(l) ? refM : mapPut(refM, l, true)));
      }
      case sym("tbz"):
      case sym("tbz-far"):
      case sym("tbnz"):
      case sym("tbnz-far"):
      case sym("adr-str-x"):
      {
        const l = nth(3n, ins);
        return xaBeA64PeepCountRefs(tail(xs), (refM.has(l) ? refM : mapPut(refM, l, true)));
      }
      default:
      {
        return xaBeA64PeepCountRefs(tail(xs), refM);
      }
    }
  }
}

/** Return the first non-label tail `(ins . after)` at or after the front of `xs`, or nil. */
export function xaBeA64PeepFirstNonlblTail(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_eq(head(head(xs)), sym("lbl"))) {
    return xaBeA64PeepFirstNonlblTail(tail(xs));
  } else {
    return xs;
  }
}

/**
 * Map local labels whose first non-label instruction is `(b M)` to `M` in `jmp-m`, and local labels starting with
 * `cbz`/`cbnz`/`tbz`/`tbnz` to `(op r bit-or-nil tgt fall-lbl)` in `cond-m`, while tracking fallthrough `(b L)` in one pass.
 */
export function xaBeA64PeepBuildJmpMapEx(xs: unknown, jmpM: unknown, condM: unknown, hasFt: unknown): unknown {
  if ((xs === null)) {
    return [jmpM, condM, hasFt];
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    const op = head(ins);
    if ((al_eq(op, sym("lbl")) && al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins))))) {
      const l = nth(1n, ins);
      const tl = xaBeA64PeepFirstNonlblTail(r1);
      const nxt = ((tl === null) ? null : head(tl));
      const nop = ((nxt === null) ? null : head(nxt));
      if ((pairp(r1) &&
        al_eq(head(head(r1)), sym("lbl")) &&
        al_truthy(xaBeX64PeepLocalLblP(nth(1n, head(r1)))) &&
        (!(al_equal(nth(1n, head(r1)), l))))) {
        return xaBeA64PeepBuildJmpMapEx(r1, mapPut(jmpM, l, nth(1n, head(r1))), condM, hasFt);
      } else if ((al_eq(nop, sym("b")) &&
        al_truthy(xaBeX64PeepLocalLblP(nth(1n, nxt))) &&
        (!(al_equal(nth(1n, nxt), l))))) {
        return xaBeA64PeepBuildJmpMapEx(r1, mapPut(jmpM, l, nth(1n, nxt)), condM, hasFt);
      } else if ((al_eq(nop, sym("cbz")) || al_eq(nop, sym("cbnz")))) {
        const aft = tail(tl);
        const fl = (
          (pairp(aft) &&
            al_eq(head(head(aft)), sym("lbl")) &&
            al_truthy(xaBeX64PeepLocalLblP(nth(1n, head(aft)))))
            ? nth(1n, head(aft))
            : null
        );
        return xaBeA64PeepBuildJmpMapEx(r1, jmpM, mapPut(condM, l, [nop, nth(1n, nxt), null, nth(2n, nxt), fl]), hasFt);
      } else if ((al_eq(nop, sym("tbz")) || al_eq(nop, sym("tbnz")))) {
        const aft = tail(tl);
        const fl = (
          (pairp(aft) &&
            al_eq(head(head(aft)), sym("lbl")) &&
            al_truthy(xaBeX64PeepLocalLblP(nth(1n, head(aft)))))
            ? nth(1n, head(aft))
            : null
        );
        return xaBeA64PeepBuildJmpMapEx(r1, jmpM, mapPut(condM, l, [nop, nth(1n, nxt), nth(2n, nxt), nth(3n, nxt), fl]), hasFt);
      } else {
        return xaBeA64PeepBuildJmpMapEx(r1, jmpM, condM, hasFt);
      }
    } else if (((!al_truthy(hasFt)) &&
      al_eq(op, sym("b")) &&
      al_truthy(xaBeA64PeepLeadingLblP(r1, nth(1n, ins))))) {
      return xaBeA64PeepBuildJmpMapEx(r1, jmpM, condM, true);
    } else {
      return xaBeA64PeepBuildJmpMapEx(r1, jmpM, condM, hasFt);
    }
  }
}

/** Follow a local jump-threading chain up to `fuel` hops, stopping on cycles or non-threaded targets. */
export function xaBeA64PeepResolveJmp(lbl: unknown, jmpM: unknown, fuel: unknown): unknown {
  if ((fuel <= 0n)) {
    return lbl;
  } else {
    const nxt = (jmpM.get(lbl) ?? null);
    if (((nxt === null) || al_equal(nxt, lbl))) {
      return lbl;
    } else {
      return xaBeA64PeepResolveJmp(nxt, jmpM, al_wrap((fuel - 1n)));
    }
  }
}

/** Thread a `cbz`/`cbnz`/`tbz`/`tbnz` target past a known-condition branch at `l` using `cond-m` and `jmp-m`. */
// local
function xaBeA64PeepThreadCondTgt(op: unknown, r: unknown, bit: unknown, l: unknown, jmpM: unknown, condM: unknown, fuel: unknown): unknown {
  if (((fuel <= 0n) || (condM === null) || (!condM.has(l)))) {
    return l;
  } else {
    const ci = (condM.get(l) ?? null);
    const cop = nth(0n, ci);
    const cr = nth(1n, ci);
    const cbit = nth(2n, ci);
    const ctgt = nth(3n, ci);
    const cfl = nth(4n, ci);
    if (((!(al_equal(cr, r))) || (!(al_equal(cbit, bit))))) {
      return l;
    } else if ((al_eq(op, cop) && al_truthy(xaBeX64PeepLocalLblP(ctgt)) && (!(al_equal(ctgt, l))))) {
      const nl = (((!(jmpM === null)) && jmpM.has(ctgt)) ? xaBeA64PeepResolveJmp(ctgt, jmpM, 8n) : ctgt);
      if (al_equal(nl, l)) {
        return l;
      } else {
        return xaBeA64PeepThreadCondTgt(op, r, bit, nl, jmpM, condM, al_wrap((fuel - 1n)));
      }
    } else if (((!(cfl === null)) &&
      (!(al_equal(cfl, l))) &&
      ((al_eq(op, sym("cbz")) && al_eq(cop, sym("cbnz"))) ||
        (al_eq(op, sym("cbnz")) && al_eq(cop, sym("cbz"))) ||
        (al_eq(op, sym("tbz")) && al_eq(cop, sym("tbnz"))) ||
        (al_eq(op, sym("tbnz")) && al_eq(cop, sym("tbz")))))) {
      const nl = (((!(jmpM === null)) && jmpM.has(cfl)) ? xaBeA64PeepResolveJmp(cfl, jmpM, 8n) : cfl);
      if (al_equal(nl, l)) {
        return l;
      } else {
        return xaBeA64PeepThreadCondTgt(op, r, bit, nl, jmpM, condM, al_wrap((fuel - 1n)));
      }
    } else {
      return l;
    }
  }
}

/** Rewrite local branch targets through `jmp-m` and `cond-m` and drop fallthrough `(b L)` right before `(lbl L)`. */
export function xaBeA64PeepRewriteJmpsEx(xs: unknown, jmpM: unknown, condM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    const op = head(ins);
    switch (op) {
      case sym("b"):
      {
        const l = nth(1n, ins);
        const nl = (((!(jmpM === null)) && jmpM.has(l)) ? xaBeA64PeepResolveJmp(l, jmpM, 8n) : l);
        if (al_truthy(xaBeA64PeepLeadingLblP(r1, nl))) {
          return xaBeA64PeepRewriteJmpsEx(r1, jmpM, condM, acc);
        } else {
          return xaBeA64PeepRewriteJmpsEx(r1, jmpM, condM, cons((al_equal(nl, l) ? ins : [sym("b"), nl]), acc));
        }
      }
      case sym("bcond"):
      {
        const l = nth(2n, ins);
        const nl = (((!(jmpM === null)) && jmpM.has(l)) ? xaBeA64PeepResolveJmp(l, jmpM, 8n) : l);
        const nins = (al_equal(nl, l) ? ins : [sym("bcond"), nth(1n, ins), nl]);
        return xaBeA64PeepRewriteJmpsEx(r1, jmpM, condM, cons(nins, acc));
      }
      case sym("cbz"):
      case sym("cbnz"):
      {
        const r = nth(1n, ins);
        const l = nth(2n, ins);
        const l1 = (((!(jmpM === null)) && jmpM.has(l)) ? xaBeA64PeepResolveJmp(l, jmpM, 8n) : l);
        const nl = xaBeA64PeepThreadCondTgt(op, r, null, l1, jmpM, condM, 4n);
        const nins = (al_equal(nl, l) ? ins : [op, r, nl]);
        return xaBeA64PeepRewriteJmpsEx(r1, jmpM, condM, cons(nins, acc));
      }
      case sym("tbz"):
      case sym("tbnz"):
      {
        const r = nth(1n, ins);
        const bit = nth(2n, ins);
        const l = nth(3n, ins);
        const l1 = (((!(jmpM === null)) && jmpM.has(l)) ? xaBeA64PeepResolveJmp(l, jmpM, 8n) : l);
        const nl = xaBeA64PeepThreadCondTgt(op, r, bit, l1, jmpM, condM, 4n);
        const nins = (al_equal(nl, l) ? ins : [op, r, bit, nl]);
        return xaBeA64PeepRewriteJmpsEx(r1, jmpM, condM, cons(nins, acc));
      }
      default:
      {
        return xaBeA64PeepRewriteJmpsEx(r1, jmpM, condM, cons(ins, acc));
      }
    }
  }
}

/** Thread local `L: b M` chains, known-condition `cbz`/`cbnz`/`tbz`/`tbnz` targets, and prune fallthrough `(b L)`. */
export function xaBeA64PeepThreadJmps(irList: unknown): unknown {
  const r = xaBeA64PeepBuildJmpMapEx(irList, new Map(), new Map(), null);
  const jm = nth(0n, r);
  const cm = nth(1n, r);
  const hasJm = al_bool((al_len(jm) > 0n));
  const hasCm = al_bool((al_len(cm) > 0n));
  if ((al_truthy(hasJm) || al_truthy(hasCm) || al_truthy(nth(2n, r)))) {
    return xaBeA64PeepRewriteJmpsEx(irList, (al_truthy(hasJm) ? jm : null), (al_truthy(hasCm) ? cm : null), null);
  } else {
    return irList;
  }
}

/** Remove unreferenced local `(lbl L)` definitions so adjacent instructions across fallthrough boundaries fuse. */
export function xaBeA64PeepStripUnrefLblsLoop(xs: unknown, refM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    if ((al_eq(head(ins), sym("lbl")) &&
      al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins))) &&
      (!(refM.has(nth(1n, ins)))))) {
      return xaBeA64PeepStripUnrefLblsLoop(tail(xs), refM, acc);
    } else {
      return xaBeA64PeepStripUnrefLblsLoop(tail(xs), refM, cons(ins, acc));
    }
  }
}

/** Check whether `xs` contains any unreferenced local `(lbl L)` entry. */
export function xaBeA64PeepHasUnrefLblP(xs: unknown, refM: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((al_eq(head(head(xs)), sym("lbl")) &&
    al_truthy(xaBeX64PeepLocalLblP(nth(1n, head(xs)))) &&
    (!(refM.has(nth(1n, head(xs))))))) {
    return true;
  } else {
    return xaBeA64PeepHasUnrefLblP(tail(xs), refM);
  }
}

/** Strip unreferenced local labels from `xs` only when at least one exists (zero-alloc fast path). */
export function xaBeA64PeepStripUnrefLbls(xs: unknown, refM: unknown): unknown {
  if (al_truthy(xaBeA64PeepHasUnrefLblP(xs, refM))) {
    return xaBeA64PeepStripUnrefLblsLoop(xs, refM, null);
  } else {
    return xs;
  }
}

/** Skip consecutive unreferenced local `(lbl ...)` entries at the front of `xs`. */
export function xaBeA64PeepSkipUnrefLbls(xs: unknown, refM: unknown): unknown {
  if ((xs === null)) {
    return xs;
  } else if ((al_eq(head(head(xs)), sym("lbl")) &&
    al_truthy(xaBeX64PeepLocalLblP(nth(1n, head(xs)))) &&
    (!(refM.has(nth(1n, head(xs))))))) {
    return xaBeA64PeepSkipUnrefLbls(tail(xs), refM);
  } else {
    return xs;
  }
}

/** Identify instructions that unconditionally overwrite NZCV flags or transfer across a flag-clobbering ABI boundary. */
export function xaBeA64PeepFlagSinkP(op: unknown): unknown {
  switch (op) {
    case sym("cmp-i"):
    case sym("cmn-i"):
    case sym("cmp-i12"):
    case sym("cmn-i12"):
    case sym("cmp-r"):
    case sym("cmp-sp"):
    case sym("cmp-r-asr63"):
    case sym("cmp-r-lsl"):
    case sym("cmp-r-lsr"):
    case sym("cmp-r-asr"):
    case sym("tst-bm"):
    case sym("tst-bm0"):
    case sym("tst-r"):
    case sym("tst-r-lsl"):
    case sym("tst-r-lsr"):
    case sym("tst-r-asr"):
    case sym("adds-i"):
    case sym("subs-i"):
    case sym("adds-i12"):
    case sym("subs-i12"):
    case sym("adds-r"):
    case sym("subs-r"):
    case sym("fcmp-d"):
    case sym("fcmp-s"):
    case sym("bl"):
    case sym("blr"):
    case sym("ret"):
    case sym("svc"):
    case sym("brk"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Identify instructions that read NZCV condition flags (including `mrs-sysreg` which can read `NZCV`). */
export function xaBeA64PeepFlagReaderP(op: unknown): unknown {
  switch (op) {
    case sym("bcond"):
    case sym("bcond-far"):
    case sym("cset"):
    case sym("csel"):
    case sym("csinc"):
    case sym("csinv"):
    case sym("csneg"):
    case sym("ccmp-i"):
    case sym("fcsel-d"):
    case sym("mrs-sysreg"):
    case sym("hvc"):
    case sym("smc"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Look up to `fuel` flag-transparent instructions ahead (and across known-dead `b` targets) to prove NZCV flags dead. */
export function xaBeA64PeepFlagsDeadNextP(rest: unknown, flagM: unknown, fuel: unknown): unknown {
  if ((rest === null)) {
    return true;
  } else if ((fuel <= 0n)) {
    return null;
  } else {
    const ins = head(rest);
    const op = head(ins);
    if (al_truthy(xaBeA64PeepFlagSinkP(op))) {
      return true;
    } else if (al_truthy(xaBeA64PeepFlagReaderP(op))) {
      return null;
    } else if (al_eq(op, sym("b"))) {
      return (
        al_bool((!(al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins)))))) ||
        (al_bool((!(flagM === null))) && al_bool(flagM.has(nth(1n, ins))))
      );
    } else if ((al_eq(op, sym("cbz")) ||
      al_eq(op, sym("cbnz")) ||
      al_eq(op, sym("cbz-far")) ||
      al_eq(op, sym("cbnz-far")))) {
      if (((!(al_truthy(xaBeX64PeepLocalLblP(nth(2n, ins))))) ||
        ((!(flagM === null)) && flagM.has(nth(2n, ins))))) {
        return xaBeA64PeepFlagsDeadNextP(tail(rest), flagM, al_wrap((fuel - 1n)));
      } else {
        return null;
      }
    } else if ((al_eq(op, sym("tbz")) ||
      al_eq(op, sym("tbnz")) ||
      al_eq(op, sym("tbz-far")) ||
      al_eq(op, sym("tbnz-far")))) {
      if (((!(al_truthy(xaBeX64PeepLocalLblP(nth(3n, ins))))) ||
        ((!(flagM === null)) && flagM.has(nth(3n, ins))))) {
        return xaBeA64PeepFlagsDeadNextP(tail(rest), flagM, al_wrap((fuel - 1n)));
      } else {
        return null;
      }
    } else if ((al_eq(op, sym("b-far")) || al_eq(op, sym("br")))) {
      return null;
    } else {
      return xaBeA64PeepFlagsDeadNextP(tail(rest), flagM, al_wrap((fuel - 1n)));
    }
  }
}

/**
 * Single-block lookahead (up to `fuel` steps) proving NZCV flags dead BEFORE falling out of the current block.
 * Unlike `flags-dead-next-p`, reaching `(null rest)` returns `nil` because a basic block may fall through to a flag reader.
 */
export function xaBeA64PeepFlagsDeadBlkP(rest: unknown, flagM: unknown, fuel: unknown): unknown {
  if (((rest === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(rest);
    const op = head(ins);
    if (al_truthy(xaBeA64PeepFlagSinkP(op))) {
      return true;
    } else if (al_truthy(xaBeA64PeepFlagReaderP(op))) {
      return null;
    } else if (al_eq(op, sym("b"))) {
      return (
        al_bool((!(al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins)))))) ||
        (al_bool((!(flagM === null))) && al_bool(flagM.has(nth(1n, ins))))
      );
    } else if ((al_eq(op, sym("lbl")) ||
      al_eq(op, sym("cbz")) ||
      al_eq(op, sym("cbnz")) ||
      al_eq(op, sym("tbz")) ||
      al_eq(op, sym("tbnz")) ||
      al_eq(op, sym("cbz-far")) ||
      al_eq(op, sym("cbnz-far")) ||
      al_eq(op, sym("tbz-far")) ||
      al_eq(op, sym("tbnz-far")) ||
      al_eq(op, sym("b-far")) ||
      al_eq(op, sym("br")))) {
      return null;
    } else {
      return xaBeA64PeepFlagsDeadBlkP(tail(rest), flagM, al_wrap((fuel - 1n)));
    }
  }
}

/** Scan up to `fuel` straight-line flag-transparent ops at a label entry; return `'dead`, `'live`, or `(cons 'jmp tgt)`. */
// local
function xaBeA64PeepFlagsDeadOrJmp(rest: unknown, fuel: unknown): unknown {
  if ((rest === null)) {
    return sym("dead");
  } else if ((fuel <= 0n)) {
    return sym("live");
  } else {
    const ins = head(rest);
    const op = head(ins);
    if (al_truthy(xaBeA64PeepFlagSinkP(op))) {
      return sym("dead");
    } else if (al_truthy(xaBeA64PeepFlagReaderP(op))) {
      return sym("live");
    } else if (al_eq(op, sym("b"))) {
      const tgt = nth(1n, ins);
      if (al_truthy(xaBeX64PeepLocalLblP(tgt))) {
        return cons(sym("jmp"), tgt);
      } else {
        return sym("dead");
      }
    } else if ((al_eq(op, sym("cbz")) ||
      al_eq(op, sym("cbnz")) ||
      al_eq(op, sym("cbz-far")) ||
      al_eq(op, sym("cbnz-far")) ||
      al_eq(op, sym("tbz")) ||
      al_eq(op, sym("tbnz")) ||
      al_eq(op, sym("tbz-far")) ||
      al_eq(op, sym("tbnz-far")) ||
      al_eq(op, sym("b-far")) ||
      al_eq(op, sym("br")))) {
      return sym("live");
    } else {
      return xaBeA64PeepFlagsDeadOrJmp(tail(rest), al_wrap((fuel - 1n)));
    }
  }
}

/** Propagate `flag-m` across local unconditional jump stubs `(l . tgt)` until convergence (bounded at 3 passes). */
// local
function xaBeA64PeepFlagJmpPass(fjmps: unknown, flagM: unknown, rem: unknown, changed: unknown): unknown {
  if ((fjmps === null)) {
    return cons(changed, cons(flagM, rem));
  } else {
    const pr = head(fjmps);
    const l = head(pr);
    const tgt = tail(pr);
    if (flagM.has(tgt)) {
      return xaBeA64PeepFlagJmpPass(tail(fjmps), mapPut(flagM, l, true), rem, true);
    } else {
      return xaBeA64PeepFlagJmpPass(tail(fjmps), flagM, cons(pr, rem), changed);
    }
  }
}

/** Resolve collected `(lbl . tgt)` flag-forwarding stubs against `flag-m` with up to `iters` fixed-point sweeps. */
// local
function xaBeA64PeepFlagJmpResolve(fjmps: unknown, flagM: unknown, iters: unknown): unknown {
  if (((fjmps === null) || (iters <= 0n))) {
    return flagM;
  } else {
    const r = xaBeA64PeepFlagJmpPass(fjmps, flagM, null, null);
    if (al_truthy(head(r))) {
      return xaBeA64PeepFlagJmpResolve(tail(tail(r)), head(tail(r)), al_wrap((iters - 1n)));
    } else {
      return head(tail(r));
    }
  }
}

/** Prove NZCV flags are dead on both the fallthrough path and the branch target `tgt`. */
export function xaBeA64PeepFlagsDeadBothP(rest: unknown, tgt: unknown, flagM: unknown): unknown {
  return (
    al_truthy(xaBeA64PeepFlagsDeadNextP(rest, flagM, 16n))
      ? (al_bool((!al_truthy(xaBeX64PeepLocalLblP(tgt)))) || al_bool(flagM.has(tgt)))
      : null
  );
}

/**
 * Return true when a straight-line label body reaches single-GPR `ret` (`str-x 31 28 224` + epilogue + `ret`)
 * without reading any caller-saved GPR `x1..x17`.
 */
export function xaBeA64PeepRet1BodyP(xs: unknown, seenClr: unknown, fuel: unknown): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    switch (op) {
      case sym("ret"):
      {
        return seenClr;
      }
      case sym("lbl"):
      {
        return xaBeA64PeepRet1BodyP(tail(xs), seenClr, al_wrap((fuel - 1n)));
      }
      case sym("str-x"):
      {
        if ((al_equal(nth(1n, ins), 31n) && al_equal(nth(2n, ins), 28n) && al_equal(nth(3n, ins), 224n))) {
          return xaBeA64PeepRet1BodyP(tail(xs), true, al_wrap((fuel - 1n)));
        } else {
          return null;
        }
      }
      case sym("movz"):
      case sym("movn"):
      case sym("adr-lbl"):
      case sym("adr-lbl-add"):
      case sym("adr-ldr-x"):
      {
        if (al_equal(nth(1n, ins), 0n)) {
          return xaBeA64PeepRet1BodyP(tail(xs), seenClr, al_wrap((fuel - 1n)));
        } else {
          return null;
        }
      }
      case sym("add-i"):
      case sym("sub-i"):
      case sym("ldr-x"):
      case sym("ldur-x"):
      {
        if (((al_equal(nth(1n, ins), 0n) && al_equal(nth(2n, ins), 0n)) ||
          (al_equal(nth(2n, ins), 29n) && (nth(1n, ins) >= 19n) && (nth(1n, ins) <= 28n)))) {
          return xaBeA64PeepRet1BodyP(tail(xs), seenClr, al_wrap((fuel - 1n)));
        } else {
          return null;
        }
      }
      case sym("ldp-off"):
      {
        if ((al_equal(nth(3n, ins), 29n) &&
          (nth(1n, ins) >= 19n) &&
          (nth(1n, ins) <= 28n) &&
          (nth(2n, ins) >= 19n) &&
          (nth(2n, ins) <= 28n))) {
          return xaBeA64PeepRet1BodyP(tail(xs), seenClr, al_wrap((fuel - 1n)));
        } else {
          return null;
        }
      }
      case sym("ldur-d"):
      case sym("ldp-d-off"):
      {
        if (al_equal(nth((al_eq(op, sym("ldp-d-off")) ? 3n : 2n), ins), 29n)) {
          return xaBeA64PeepRet1BodyP(tail(xs), seenClr, al_wrap((fuel - 1n)));
        } else {
          return null;
        }
      }
      case sym("mov-rr"):
      {
        if (((al_equal(nth(1n, ins), 31n) && al_equal(nth(2n, ins), 29n)) ||
          (al_equal(nth(1n, ins), 0n) && (nth(2n, ins) >= 19n) && (nth(2n, ins) <= 28n)))) {
          return xaBeA64PeepRet1BodyP(tail(xs), seenClr, al_wrap((fuel - 1n)));
        } else {
          return null;
        }
      }
      case sym("ldp-post"):
      {
        if ((al_equal(nth(1n, ins), 29n) && al_equal(nth(2n, ins), 30n) && al_equal(nth(3n, ins), 31n))) {
          return xaBeA64PeepRet1BodyP(tail(xs), seenClr, al_wrap((fuel - 1n)));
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

/** Increment a label reference count in `ref-m`, saturating at 2 since consumers only distinguish 0, 1, or >=2. */
export function xaBeA64PeepBumpRef(refM: unknown, l: unknown): unknown {
  const c = (refM.get(l) ?? null);
  if ((c === null)) {
    return mapPut(refM, l, 1n);
  } else if ((c === 1n)) {
    return mapPut(refM, l, 2n);
  } else {
    return refM;
  }
}

/** Internal loop collecting label refs, flag-dead labels (+ forwarding jump stubs), single-return labels, and back-edge labels. */
// local
function xaBeA64PeepLabelInfoLoop(xs: unknown, refM: unknown, flagM: unknown, fjmps: unknown, ret1M: unknown, seen: unknown, backM: unknown): unknown {
  if ((xs === null)) {
    return [refM, xaBeA64PeepFlagJmpResolve(fjmps, flagM, 3n), ret1M, backM];
  } else {
    const ins = head(xs);
    const rest = tail(xs);
    const op = head(ins);
    switch (op) {
      case sym("lbl"):
      {
        const l = head(tail(ins));
        const fd = xaBeA64PeepFlagsDeadOrJmp(rest, 16n);
        const fm1 = (al_eq(fd, sym("dead")) ? mapPut(flagM, l, true) : flagM);
        const fj1 = (pairp(fd) ? cons(cons(l, tail(fd)), fjmps) : fjmps);
        const r1m = (al_truthy(xaBeA64PeepRet1BodyP(rest, null, 14n)) ? mapPut(ret1M, l, true) : ret1M);
        return xaBeA64PeepLabelInfoLoop(rest, refM, fm1, fj1, r1m, mapPut(seen, l, true), backM);
      }
      case sym("b"):
      case sym("b-far"):
      {
        const l = head(tail(ins));
        return xaBeA64PeepLabelInfoLoop(rest, xaBeA64PeepBumpRef(refM, l), flagM, fjmps, ret1M, seen, ((seen.has(l) && (!backM.has(l))) ? mapPut(backM, l, true) : backM));
      }
      case sym("u64-lbl"):
      case sym("addr"):
      {
        const l = head(tail(ins));
        return xaBeA64PeepLabelInfoLoop(rest, xaBeA64PeepBumpRef(refM, l), flagM, fjmps, ret1M, seen, (backM.has(l) ? backM : mapPut(backM, l, true)));
      }
      case sym("bl"):
      {
        const l = head(tail(ins));
        if (al_truthy(xaBeX64PeepLocalLblP(l))) {
          return xaBeA64PeepLabelInfoLoop(rest, xaBeA64PeepBumpRef(refM, l), flagM, fjmps, ret1M, seen, (backM.has(l) ? backM : mapPut(backM, l, true)));
        } else {
          return xaBeA64PeepLabelInfoLoop(rest, refM, flagM, fjmps, ret1M, seen, backM);
        }
      }
      case sym("bcond"):
      case sym("bcond-far"):
      case sym("cbz"):
      case sym("cbz-far"):
      case sym("cbnz"):
      case sym("cbnz-far"):
      {
        const l = nth(2n, ins);
        return xaBeA64PeepLabelInfoLoop(rest, xaBeA64PeepBumpRef(refM, l), flagM, fjmps, ret1M, seen, ((seen.has(l) && (!backM.has(l))) ? mapPut(backM, l, true) : backM));
      }
      case sym("adr-lbl"):
      case sym("adr-lbl-add"):
      case sym("adr-ldr-x"):
      {
        const l = nth(2n, ins);
        return xaBeA64PeepLabelInfoLoop(rest, xaBeA64PeepBumpRef(refM, l), flagM, fjmps, ret1M, seen, (backM.has(l) ? backM : mapPut(backM, l, true)));
      }
      case sym("tbz"):
      case sym("tbz-far"):
      case sym("tbnz"):
      case sym("tbnz-far"):
      {
        const l = nth(3n, ins);
        return xaBeA64PeepLabelInfoLoop(rest, xaBeA64PeepBumpRef(refM, l), flagM, fjmps, ret1M, seen, ((seen.has(l) && (!backM.has(l))) ? mapPut(backM, l, true) : backM));
      }
      case sym("adr-str-x"):
      {
        const l = nth(3n, ins);
        return xaBeA64PeepLabelInfoLoop(rest, xaBeA64PeepBumpRef(refM, l), flagM, fjmps, ret1M, seen, (backM.has(l) ? backM : mapPut(backM, l, true)));
      }
      default:
      {
        return xaBeA64PeepLabelInfoLoop(rest, refM, flagM, fjmps, ret1M, seen, backM);
      }
    }
  }
}

/**
 * Collect label reference counts (`ref-m`, saturated at 2), labels discarding NZCV flags (`flag-m`),
 * single-return labels (`ret1-m`), and back-edge/address-taken labels (`back-m`) in one linear pass.
 */
export function xaBeA64PeepLabelInfoEx(xs: unknown, refM: unknown, flagM: unknown, ret1M: unknown, seen: unknown, backM: unknown): unknown {
  return xaBeA64PeepLabelInfoLoop(xs, refM, flagM, null, ret1M, seen, backM);
}

/** Map an unscaled/scaled GPR or FP/SIMD load opcode to its register-offset opcode and log2 scale `(op . lsl-shift)`. */
export function xaBeA64PeepLoadRxInfo(op: unknown): unknown {
  switch (op) {
    case sym("ldur-x"):
    case sym("ldr-x"):
    {
      return cons(sym("ldr-rx"), 3n);
    }
    case sym("ldur-w"):
    case sym("ldr-w"):
    {
      return cons(sym("ldr-rw"), 2n);
    }
    case sym("ldursw-x"):
    case sym("ldrsw-x"):
    {
      return cons(sym("ldrsw-rx"), 2n);
    }
    case sym("ldur-h"):
    case sym("ldr-h"):
    {
      return cons(sym("ldr-rh"), 1n);
    }
    case sym("ldursh-x"):
    case sym("ldrsh-x"):
    {
      return cons(sym("ldrsh-rx"), 1n);
    }
    case sym("ldur-b"):
    case sym("ldr-b"):
    {
      return cons(sym("ldr-rb"), 0n);
    }
    case sym("ldursb-x"):
    case sym("ldrsb-x"):
    {
      return cons(sym("ldrsb-rx"), 0n);
    }
    case sym("ldur-d"):
    case sym("ldr-d"):
    {
      return cons(sym("ldr-rd"), 3n);
    }
    case sym("ldur-s"):
    case sym("ldr-s"):
    {
      return cons(sym("ldr-rs"), 2n);
    }
    case sym("ldur-q"):
    case sym("ldr-q"):
    {
      return cons(sym("ldr-rq"), 4n);
    }
    default:
    {
      return null;
    }
  }
}

/** Map an unscaled/scaled GPR or FP/SIMD store opcode to its register-offset opcode and log2 scale `(op . lsl-shift)`. */
export function xaBeA64PeepStoreRxInfo(op: unknown): unknown {
  switch (op) {
    case sym("stur-x"):
    case sym("str-x"):
    {
      return cons(sym("str-rx"), 3n);
    }
    case sym("stur-w"):
    case sym("str-w"):
    {
      return cons(sym("str-rw"), 2n);
    }
    case sym("stur-h"):
    case sym("str-h"):
    {
      return cons(sym("str-rh"), 1n);
    }
    case sym("stur-b"):
    case sym("str-b"):
    {
      return cons(sym("str-rb"), 0n);
    }
    case sym("stur-d"):
    case sym("str-d"):
    {
      return cons(sym("str-rd"), 3n);
    }
    case sym("stur-s"):
    case sym("str-s"):
    {
      return cons(sym("str-rs"), 2n);
    }
    case sym("stur-q"):
    case sym("str-q"):
    {
      return cons(sym("str-rq"), 4n);
    }
    default:
    {
      return null;
    }
  }
}

/** Return true when a register-offset load/store targets an FP/SIMD register (destination/value is not a GPR). */
export function xaBeA64PeepFpRxOpP(op: unknown): unknown {
  switch (op) {
    case sym("ldr-rd"):
    case sym("ldr-rs"):
    case sym("ldr-rq"):
    case sym("str-rd"):
    case sym("str-rs"):
    case sym("str-rq"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Map an AArch64 integer load opcode to its width/signedness kind symbol (`x`/`w`/`sw`/`h`/`sh`/`b`/`sb`), or nil. */
export function xaBeA64PeepLoadWk(op: unknown): unknown {
  switch (op) {
    case sym("ldr-x"):
    case sym("ldur-x"):
    {
      return sym("x");
    }
    case sym("ldr-w"):
    case sym("ldur-w"):
    {
      return sym("w");
    }
    case sym("ldrsw-x"):
    case sym("ldursw-x"):
    {
      return sym("sw");
    }
    case sym("ldr-h"):
    case sym("ldur-h"):
    {
      return sym("h");
    }
    case sym("ldrsh-x"):
    case sym("ldursh-x"):
    {
      return sym("sh");
    }
    case sym("ldr-b"):
    case sym("ldur-b"):
    {
      return sym("b");
    }
    case sym("ldrsb-x"):
    case sym("ldursb-x"):
    {
      return sym("sb");
    }
    default:
    {
      return null;
    }
  }
}

/** Fold `add-i`/`sub-i rd, base, imm` into an immediately following load from `[rd + off]` into `rd`, or nil. */
export function xaBeA64PeepFoldAddLoad(ins: unknown, ins1: unknown): unknown {
  const op = head(ins);
  const rd = nth(1n, ins);
  const base = nth(2n, ins);
  const imm = nth(3n, ins);
  const wk = xaBeA64PeepLoadWk(head(ins1));
  if (((wk === null) ||
    (!(rd < 31n)) ||
    (!(base < 31n)) ||
    (!(al_equal(nth(1n, ins1), rd))) ||
    (!(al_equal(nth(2n, ins1), rd))))) {
    return null;
  } else {
    const delta = (al_eq(op, sym("sub-i")) ? (0n - imm) : imm);
    const sum_2 = (delta + nth(3n, ins1));
    const sc = xaBeA64WkScale(wk);
    if (((sum_2 >= 0n) && (sum_2 <= al_wrap((4095n * sc))) && (al_mod(sum_2, sc) === 0n))) {
      return [xaBeA64LdScaledOp(wk), rd, base, sum_2];
    } else if (((sum_2 >= -256n) && (sum_2 <= 255n))) {
      return [xaBeA64LdUnscaledOp(wk), rd, base, sum_2];
    } else {
      return null;
    }
  }
}

/** Invert a conditional branch (`bcond`/`cbz`/`cbnz`/`tbz`/`tbnz`) to jump to `tgt`, or nil for unconditional `al`/`nv`. */
export function xaBeA64PeepInvertBr(ins: unknown, tgt: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case sym("bcond"):
    {
      const cc = nth(1n, ins);
      if ((xaBeA64CcCode(cc) >= 14n)) {
        return null;
      } else {
        return [sym("bcond"), xaBeA64InvertCc(cc), tgt];
      }
    }
    case sym("cbz"):
    {
      return [sym("cbnz"), nth(1n, ins), tgt];
    }
    case sym("cbnz"):
    {
      return [sym("cbz"), nth(1n, ins), tgt];
    }
    case sym("tbz"):
    {
      return [sym("tbnz"), nth(1n, ins), nth(2n, ins), tgt];
    }
    case sym("tbnz"):
    {
      return [sym("tbz"), nth(1n, ins), nth(2n, ins), tgt];
    }
    default:
    {
      return null;
    }
  }
}

/** Extract the target label of a conditional branch instruction, or nil. */
export function xaBeA64PeepBrTgt(ins: unknown): unknown {
  switch (head(ins)) {
    case sym("bcond"):
    case sym("cbz"):
    case sym("cbnz"):
    {
      return nth(2n, ins);
    }
    case sym("tbz"):
    case sym("tbnz"):
    {
      return nth(3n, ins);
    }
    default:
    {
      return null;
    }
  }
}

/** Test whether `target-lbl` appears among consecutive leading `(lbl ...)` forms at the front of `xs`. */
export function xaBeA64PeepLeadingLblP(xs: unknown, targetLbl: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((!(al_eq(head(head(xs)), sym("lbl"))))) {
    return null;
  } else if (al_equal(nth(1n, head(xs)), targetLbl)) {
    return true;
  } else {
    return xaBeA64PeepLeadingLblP(tail(xs), targetLbl);
  }
}

/** Test whether `ins` unconditionally overwrites all 64 bits of GPR `d` without reading `d`. */
export function xaBeA64PeepKillsGprP(ins: unknown, d: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case sym("movz"):
    case sym("movn"):
    case sym("adr-lbl"):
    case sym("adr-lbl-add"):
    case sym("adr-ldr-x"):
    case sym("adr-ldr-w"):
    case sym("adr-ldr-h"):
    case sym("adr-ldr-b"):
    case sym("adrp-lbl"):
    case sym("adrp-add-lbl"):
    case sym("adrp-ldr-lbl"):
    case sym("cset"):
    case sym("mrs-cntvct"):
    case sym("mrs-tpidr"):
    case sym("mrs-ctr-el0"):
    case sym("mrs-sysreg"):
    case sym("fmov-xd"):
    case sym("fmov-xs"):
    case sym("fcvtzs-xd"):
    case sym("v-umov-b"):
    case sym("v-umov-h"):
    case sym("v-umov-s"):
    case sym("v-umov-d"):
    case sym("v-smov-b"):
    case sym("v-smov-h"):
    case sym("v-smov-s"):
    {
      return al_bool((nth(1n, ins) === d));
    }
    case sym("mov-fp-sp"):
    {
      return al_bool((d === 29n));
    }
    case sym("mov-rr"):
    case sym("mvn-r"):
    case sym("neg-r"):
    case sym("clz"):
    case sym("rbit"):
    case sym("rev"):
    case sym("rev32"):
    case sym("ror-i32"):
    case sym("ror-i64"):
    case sym("add-i"):
    case sym("sub-i"):
    case sym("add-i12"):
    case sym("sub-i12"):
    case sym("adds-i"):
    case sym("subs-i"):
    case sym("adds-i12"):
    case sym("subs-i12"):
    case sym("and-bm"):
    case sym("and-bm0"):
    case sym("orr-bm"):
    case sym("orr-bm0"):
    case sym("eor-bm"):
    case sym("eor-bm0"):
    case sym("ubfm"):
    case sym("sbfm"):
    case sym("ldur-x"):
    case sym("ldr-x"):
    case sym("ldur-w"):
    case sym("ldr-w"):
    case sym("ldursw-x"):
    case sym("ldrsw-x"):
    case sym("ldur-h"):
    case sym("ldr-h"):
    case sym("ldursh-x"):
    case sym("ldrsh-x"):
    case sym("ldur-b"):
    case sym("ldr-b"):
    case sym("ldursb-x"):
    case sym("ldrsb-x"):
    {
      return (al_bool((nth(1n, ins) === d)) && al_bool((!(nth(2n, ins) === d))));
    }
    case sym("add-r"):
    case sym("sub-r"):
    case sym("adds-r"):
    case sym("subs-r"):
    case sym("add-r-lsl"):
    case sym("add-r-lsr"):
    case sym("add-r-asr"):
    case sym("sub-r-lsl"):
    case sym("sub-r-lsr"):
    case sym("sub-r-asr"):
    case sym("and-r"):
    case sym("bic-r"):
    case sym("orr-r"):
    case sym("eor-r"):
    case sym("orn-r"):
    case sym("and-r-lsl"):
    case sym("and-r-lsr"):
    case sym("and-r-asr"):
    case sym("orr-r-lsl"):
    case sym("orr-r-lsr"):
    case sym("orr-r-asr"):
    case sym("eor-r-lsl"):
    case sym("eor-r-lsr"):
    case sym("eor-r-asr"):
    case sym("mul"):
    case sym("smulh"):
    case sym("umulh"):
    case sym("sdiv"):
    case sym("udiv"):
    case sym("udiv32"):
    case sym("lslv"):
    case sym("lsrv"):
    case sym("asrv"):
    case sym("rorv"):
    case sym("rorv32"):
    case sym("csel"):
    case sym("csinc"):
    case sym("csinv"):
    case sym("csneg"):
    case sym("ldr-rx"):
    case sym("ldr-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rh"):
    case sym("ldrsh-rx"):
    case sym("ldr-rb"):
    case sym("ldrsb-rx"):
    {
      return (
        al_bool((nth(1n, ins) === d)) &&
        (al_bool((!(nth(2n, ins) === d))) && al_bool((!(nth(3n, ins) === d))))
      );
    }
    case sym("madd"):
    case sym("msub"):
    {
      return (
        al_bool((nth(1n, ins) === d)) &&
        (
          al_bool((!(nth(2n, ins) === d))) &&
          (al_bool((!(nth(3n, ins) === d))) && al_bool((!(nth(4n, ins) === d))))
        )
      );
    }
    case sym("ldp-off"):
    case sym("ldp-post"):
    {
      return (
        (al_bool((nth(1n, ins) === d)) || al_bool((nth(2n, ins) === d))) &&
        al_bool((!(nth(3n, ins) === d)))
      );
    }
    case sym("adr-str-x"):
    case sym("adr-str-w"):
    case sym("adr-str-h"):
    case sym("adr-str-b"):
    case sym("adrp-str-lbl"):
    {
      return (al_bool((nth(2n, ins) === d)) && al_bool((!(nth(1n, ins) === d))));
    }
    default:
    {
      return null;
    }
  }
}

/** Fold `(mov-rr d s)` directly into a following instruction that unconditionally overwrites all 64 bits of `d`. */
export function xaBeA64PeepFoldMovOp(d: unknown, s: unknown, ins1: unknown): unknown {
  const op1 = head(ins1);
  switch (op1) {
    case sym("mvn-r"):
    case sym("neg-r"):
    case sym("clz"):
    case sym("rbit"):
    case sym("rev"):
    case sym("rev32"):
    {
      if (((nth(1n, ins1) === d) && (nth(2n, ins1) === d))) {
        return [op1, d, s];
      } else {
        return null;
      }
    }
    case sym("add-i"):
    case sym("sub-i"):
    case sym("add-i12"):
    case sym("sub-i12"):
    case sym("adds-i"):
    case sym("subs-i"):
    case sym("adds-i12"):
    case sym("subs-i12"):
    case sym("ror-i32"):
    case sym("ror-i64"):
    case sym("ldur-x"):
    case sym("ldr-x"):
    case sym("ldur-w"):
    case sym("ldr-w"):
    case sym("ldursw-x"):
    case sym("ldrsw-x"):
    case sym("ldur-h"):
    case sym("ldr-h"):
    case sym("ldursh-x"):
    case sym("ldrsh-x"):
    case sym("ldur-b"):
    case sym("ldr-b"):
    case sym("ldursb-x"):
    case sym("ldrsb-x"):
    {
      if (((nth(1n, ins1) === d) && (nth(2n, ins1) === d))) {
        return [op1, d, s, nth(3n, ins1)];
      } else {
        return null;
      }
    }
    case sym("and-bm"):
    case sym("and-bm0"):
    case sym("orr-bm"):
    case sym("orr-bm0"):
    case sym("eor-bm"):
    case sym("eor-bm0"):
    case sym("ubfm"):
    case sym("sbfm"):
    {
      if (((nth(1n, ins1) === d) && (nth(2n, ins1) === d))) {
        return [op1, d, s, nth(3n, ins1), nth(4n, ins1)];
      } else {
        return null;
      }
    }
    case sym("add-r"):
    case sym("sub-r"):
    case sym("adds-r"):
    case sym("subs-r"):
    case sym("and-r"):
    case sym("bic-r"):
    case sym("orr-r"):
    case sym("eor-r"):
    case sym("orn-r"):
    case sym("mul"):
    case sym("smulh"):
    case sym("umulh"):
    case sym("sdiv"):
    case sym("udiv"):
    case sym("udiv32"):
    case sym("lslv"):
    case sym("lsrv"):
    case sym("asrv"):
    case sym("rorv"):
    case sym("rorv32"):
    {
      if (((nth(1n, ins1) === d) && ((nth(2n, ins1) === d) || (nth(3n, ins1) === d)))) {
        return xaBeLeafKeepDivTag(
          ins1,
          [op1, d, ((nth(2n, ins1) === d) ? s : nth(2n, ins1)), ((nth(3n, ins1) === d) ? s : nth(3n, ins1))]
        );
      } else {
        return null;
      }
    }
    case sym("add-r-lsl"):
    case sym("add-r-lsr"):
    case sym("add-r-asr"):
    case sym("sub-r-lsl"):
    case sym("sub-r-lsr"):
    case sym("sub-r-asr"):
    case sym("and-r-lsl"):
    case sym("and-r-lsr"):
    case sym("and-r-asr"):
    case sym("orr-r-lsl"):
    case sym("orr-r-lsr"):
    case sym("orr-r-asr"):
    case sym("eor-r-lsl"):
    case sym("eor-r-lsr"):
    case sym("eor-r-asr"):
    case sym("csel"):
    case sym("csinc"):
    case sym("csinv"):
    case sym("csneg"):
    case sym("ldr-rx"):
    case sym("ldr-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rh"):
    case sym("ldrsh-rx"):
    case sym("ldr-rb"):
    case sym("ldrsb-rx"):
    {
      if (((nth(1n, ins1) === d) && ((nth(2n, ins1) === d) || (nth(3n, ins1) === d)))) {
        return [
          op1,
          d,
          ((nth(2n, ins1) === d) ? s : nth(2n, ins1)),
          ((nth(3n, ins1) === d) ? s : nth(3n, ins1)),
          nth(4n, ins1)
        ];
      } else {
        return null;
      }
    }
    case sym("madd"):
    case sym("msub"):
    {
      if (((nth(1n, ins1) === d) &&
        ((nth(2n, ins1) === d) || (nth(3n, ins1) === d) || (nth(4n, ins1) === d)))) {
        return [
          op1,
          d,
          ((nth(2n, ins1) === d) ? s : nth(2n, ins1)),
          ((nth(3n, ins1) === d) ? s : nth(3n, ins1)),
          ((nth(4n, ins1) === d) ? s : nth(4n, ins1))
        ];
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

/** Return true when straight-line instruction `ins` definitely does not read GPR `d`. */
export function xaBeA64PeepNotReadsGprP(ins: unknown, d: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case sym("lbl"):
    case sym("movz"):
    case sym("movn"):
    case sym("adr-lbl"):
    case sym("adr-lbl-add"):
    case sym("adr-ldr-x"):
    case sym("adr-ldr-w"):
    case sym("adr-ldr-h"):
    case sym("adr-ldr-b"):
    case sym("adrp-lbl"):
    case sym("adrp-add-lbl"):
    case sym("adrp-ldr-lbl"):
    case sym("cset"):
    case sym("nop"):
    case sym("yield"):
    case sym("clrex"):
    case sym("dmb-ish"):
    case sym("dmb-osh"):
    case sym("dmb-ishld"):
    case sym("dmb-oshld"):
    case sym("dsb-ish"):
    case sym("dsb-ishst"):
    case sym("dsb-sy"):
    case sym("isb"):
    case sym("mrs-cntvct"):
    case sym("mrs-tpidr"):
    case sym("mrs-ctr-el0"):
    case sym("mrs-sysreg"):
    case sym("fmov-xd"):
    case sym("fmov-xs"):
    case sym("fcvtzs-xd"):
    case sym("v-umov-b"):
    case sym("v-umov-h"):
    case sym("v-umov-s"):
    case sym("v-umov-d"):
    case sym("v-smov-b"):
    case sym("v-smov-h"):
    case sym("v-smov-s"):
    case sym("fadd-d"):
    case sym("fsub-d"):
    case sym("fmul-d"):
    case sym("fdiv-d"):
    case sym("fsqrt-d"):
    case sym("frintm-d"):
    case sym("frintp-d"):
    case sym("frintz-d"):
    case sym("fmadd-d"):
    case sym("fmsub-d"):
    case sym("fcmp-d"):
    case sym("fcsel-d"):
    case sym("fmov-dd"):
    case sym("fmov-di"):
    case sym("fadd-s"):
    case sym("fsub-s"):
    case sym("fmul-s"):
    case sym("fdiv-s"):
    case sym("fsqrt-s"):
    case sym("fmadd-s"):
    case sym("fmsub-s"):
    case sym("fcmp-s"):
    case sym("fmov-ss"):
    case sym("fcvt-ds"):
    case sym("fcvt-sd"):
    case sym("fcvt-sh"):
    case sym("fcvt-hs"):
    case sym("v-mov"):
    case sym("v-movi0"):
    case sym("v-add"):
    case sym("v-sub"):
    case sym("v-mul"):
    case sym("v-mla"):
    case sym("v-smin"):
    case sym("v-smax"):
    case sym("v-cmeq"):
    case sym("v-cmgt"):
    case sym("v-fadd"):
    case sym("v-fsub"):
    case sym("v-fmul"):
    case sym("v-fdiv"):
    case sym("v-fsqrt"):
    case sym("v-fmla"):
    case sym("v-fmls"):
    case sym("v-fcmeq"):
    case sym("v-fcmgt"):
    case sym("v-orr"):
    case sym("v-and"):
    case sym("v-eor"):
    case sym("v-bsl"):
    case sym("v-ushr"):
    case sym("v-usra"):
    case sym("v-addv"):
    case sym("v-sminv"):
    case sym("v-smaxv"):
    case sym("v-dup-elt"):
    case sym("v-fcvtl"):
    case sym("v-fcvtl2"):
    case sym("v-fcvtl-h"):
    case sym("v-fcvtl2-h"):
    case sym("v-fcvtn-h"):
    case sym("v-fcvtn2-h"):
    case sym("v-sxtl"):
    case sym("v-addp-d"):
    case sym("v-faddp-d"):
    case sym("v-dup-s"):
    case sym("v-dup-d"):
    case sym("cnt-8b"):
    case sym("addv-8b"):
    case sym("v-rev32"):
    case sym("v-smull-h8"):
    case sym("v-smull2-h8"):
    case sym("v-smull-s4"):
    case sym("v-smull2-s4"):
    case sym("v-addp-s4"):
    case sym("v-saddlp-s4"):
    case sym("v-sdot-s4"):
    {
      return true;
    }
    case sym("mov-fp-sp"):
    case sym("sub-sp"):
    case sym("add-sp"):
    {
      return al_bool((!(d === 31n)));
    }
    case sym("mov-sp-fp"):
    {
      return al_bool((!(d === 29n)));
    }
    case sym("sub-sp-r"):
    {
      return (al_bool((!(d === 31n))) && al_bool((!(nth(1n, ins) === d))));
    }
    case sym("movk"):
    {
      return al_bool((!(nth(1n, ins) === d)));
    }
    case sym("mov-rr"):
    case sym("mvn-r"):
    case sym("neg-r"):
    case sym("clz"):
    case sym("rbit"):
    case sym("rev"):
    case sym("rev32"):
    case sym("ror-i32"):
    case sym("ror-i64"):
    case sym("add-i"):
    case sym("sub-i"):
    case sym("add-i12"):
    case sym("sub-i12"):
    case sym("adds-i"):
    case sym("subs-i"):
    case sym("adds-i12"):
    case sym("subs-i12"):
    case sym("and-bm"):
    case sym("and-bm0"):
    case sym("orr-bm"):
    case sym("orr-bm0"):
    case sym("eor-bm"):
    case sym("eor-bm0"):
    case sym("ubfm"):
    case sym("sbfm"):
    case sym("fmov-dx"):
    case sym("fmov-sx"):
    case sym("scvtf-dx"):
    case sym("ldur-x"):
    case sym("ldr-x"):
    case sym("ldur-w"):
    case sym("ldr-w"):
    case sym("ldursw-x"):
    case sym("ldrsw-x"):
    case sym("ldur-h"):
    case sym("ldr-h"):
    case sym("ldursh-x"):
    case sym("ldrsh-x"):
    case sym("ldur-b"):
    case sym("ldr-b"):
    case sym("ldursb-x"):
    case sym("ldrsb-x"):
    case sym("ldar-x"):
    case sym("ldar-w"):
    case sym("ldar-h"):
    case sym("ldar-b"):
    case sym("ldaxr-x"):
    case sym("ldaxr-w"):
    case sym("ldaxr-h"):
    case sym("ldaxr-b"):
    {
      return al_bool((!(nth(2n, ins) === d)));
    }
    case sym("v-dup-gpr"):
    {
      return al_bool((!(nth(3n, ins) === d)));
    }
    case sym("add-r"):
    case sym("sub-r"):
    case sym("adds-r"):
    case sym("subs-r"):
    case sym("and-r"):
    case sym("bic-r"):
    case sym("orr-r"):
    case sym("eor-r"):
    case sym("orn-r"):
    case sym("mul"):
    case sym("smulh"):
    case sym("umulh"):
    case sym("sdiv"):
    case sym("udiv"):
    case sym("udiv32"):
    case sym("lslv"):
    case sym("lsrv"):
    case sym("asrv"):
    case sym("rorv"):
    case sym("rorv32"):
    case sym("add-r-lsl"):
    case sym("add-r-lsr"):
    case sym("add-r-asr"):
    case sym("sub-r-lsl"):
    case sym("sub-r-lsr"):
    case sym("sub-r-asr"):
    case sym("and-r-lsl"):
    case sym("and-r-lsr"):
    case sym("and-r-asr"):
    case sym("orr-r-lsl"):
    case sym("orr-r-lsr"):
    case sym("orr-r-asr"):
    case sym("eor-r-lsl"):
    case sym("eor-r-lsr"):
    case sym("eor-r-asr"):
    case sym("csel"):
    case sym("csinc"):
    case sym("csinv"):
    case sym("csneg"):
    case sym("ldr-rx"):
    case sym("ldr-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rh"):
    case sym("ldrsh-rx"):
    case sym("ldr-rb"):
    case sym("ldrsb-rx"):
    case sym("ldr-rd"):
    case sym("ldr-rs"):
    case sym("ldr-rq"):
    case sym("str-rd"):
    case sym("str-rs"):
    case sym("str-rq"):
    case sym("stlxr-x"):
    case sym("stlxr-w"):
    case sym("stlxr-h"):
    case sym("stlxr-b"):
    {
      return (al_bool((!(nth(2n, ins) === d))) && al_bool((!(nth(3n, ins) === d))));
    }
    case sym("madd"):
    case sym("msub"):
    {
      return (
        al_bool((!(nth(2n, ins) === d))) &&
        (al_bool((!(nth(3n, ins) === d))) && al_bool((!(nth(4n, ins) === d))))
      );
    }
    case sym("cmp-i"):
    case sym("cmn-i"):
    case sym("cmp-i12"):
    case sym("cmn-i12"):
    case sym("ccmp-i"):
    case sym("tst-bm"):
    case sym("tst-bm0"):
    case sym("adr-str-x"):
    case sym("adr-str-w"):
    case sym("adr-str-h"):
    case sym("adr-str-b"):
    case sym("adrp-str-lbl"):
    {
      return al_bool((!(nth(1n, ins) === d)));
    }
    case sym("cmp-r"):
    case sym("cmp-sp"):
    case sym("cmp-r-asr63"):
    case sym("cmp-r-lsl"):
    case sym("cmp-r-lsr"):
    case sym("cmp-r-asr"):
    case sym("tst-r"):
    case sym("tst-r-lsl"):
    case sym("tst-r-lsr"):
    case sym("tst-r-asr"):
    {
      return (al_bool((!(nth(1n, ins) === d))) && al_bool((!(nth(2n, ins) === d))));
    }
    case sym("stur-x"):
    case sym("str-x"):
    case sym("stur-w"):
    case sym("str-w"):
    case sym("stur-h"):
    case sym("str-h"):
    case sym("stur-b"):
    case sym("str-b"):
    case sym("stlr-x"):
    case sym("stlr-w"):
    case sym("stlr-h"):
    case sym("stlr-b"):
    {
      return (al_bool((!(nth(1n, ins) === d))) && al_bool((!(nth(2n, ins) === d))));
    }
    case sym("str-rx"):
    case sym("str-rw"):
    case sym("str-rh"):
    case sym("str-rb"):
    {
      return (
        al_bool((!(nth(1n, ins) === d))) &&
        (al_bool((!(nth(2n, ins) === d))) && al_bool((!(nth(3n, ins) === d))))
      );
    }
    case sym("ldur-d"):
    case sym("ldr-d"):
    case sym("ldur-s"):
    case sym("ldr-s"):
    case sym("ldur-q"):
    case sym("ldr-q"):
    case sym("stur-d"):
    case sym("str-d"):
    case sym("stur-s"):
    case sym("str-s"):
    case sym("stur-q"):
    case sym("str-q"):
    {
      return al_bool((!(nth(2n, ins) === d)));
    }
    case sym("stp-off"):
    case sym("stp-pre"):
    {
      return (
        al_bool((!(nth(1n, ins) === d))) &&
        (al_bool((!(nth(2n, ins) === d))) && al_bool((!(nth(3n, ins) === d))))
      );
    }
    case sym("ldp-off"):
    case sym("ldp-post"):
    case sym("stp-d-off"):
    case sym("ldp-d-off"):
    case sym("stp-q-off"):
    case sym("ldp-q-off"):
    {
      return al_bool((!(nth(3n, ins) === d)));
    }
    default:
    {
      return null;
    }
  }
}

/** Prove GPR `d` is dead before being read within `fuel` steps (overwritten, or caller-saved temp x12..x17 reaching bl/ret/tail-b). */
export function xaBeA64PeepGprDeadInP(xs: unknown, d: unknown, fuel: unknown): unknown {
  const tmpP = (al_bool((d >= 12n)) && al_bool((d <= 17n)));
  if ((xs === null)) {
    return (al_bool((d === 16n)) || al_bool((d === 17n)));
  } else if ((fuel <= 0n)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (al_truthy(xaBeA64PeepKillsGprP(ins, d))) {
      return true;
    } else if ((al_truthy(tmpP) &&
      (al_eq(op, sym("bl")) ||
        al_eq(op, sym("ret")) ||
        (al_eq(op, sym("b")) && (!(al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins))))))))) {
      return true;
    } else if (al_truthy(xaBeA64PeepNotReadsGprP(ins, d))) {
      return xaBeA64PeepGprDeadInP(tail(xs), d, al_wrap((fuel - 1n)));
    } else {
      return null;
    }
  }
}

/** Fold `(mov-rr d s)` on scratch `x16`/`x17` into a following load/store mentioning `d` when `d` is proven dead. */
export function xaBeA64PeepFoldMovMem(d: unknown, s: unknown, ins1: unknown, rest: unknown): unknown {
  if ((!((d === 16n) || (d === 17n)))) {
    return null;
  } else {
    const op1 = head(ins1);
    switch (op1) {
      case sym("ldur-x"):
      case sym("ldr-x"):
      case sym("ldur-w"):
      case sym("ldr-w"):
      case sym("ldursw-x"):
      case sym("ldrsw-x"):
      case sym("ldur-h"):
      case sym("ldr-h"):
      case sym("ldursh-x"):
      case sym("ldrsh-x"):
      case sym("ldur-b"):
      case sym("ldr-b"):
      case sym("ldursb-x"):
      case sym("ldrsb-x"):
      case sym("ldur-d"):
      case sym("ldr-d"):
      case sym("ldur-s"):
      case sym("ldr-s"):
      case sym("ldur-q"):
      case sym("ldr-q"):
      case sym("stur-d"):
      case sym("str-d"):
      case sym("stur-s"):
      case sym("str-s"):
      case sym("stur-q"):
      case sym("str-q"):
      {
        if ((al_equal(nth(2n, ins1), d) && al_truthy(xaBeA64PeepGprDeadInP(rest, d, 4n)))) {
          return [op1, nth(1n, ins1), s, nth(3n, ins1)];
        } else {
          return null;
        }
      }
      case sym("stur-x"):
      case sym("str-x"):
      case sym("stur-w"):
      case sym("str-w"):
      case sym("stur-h"):
      case sym("str-h"):
      case sym("stur-b"):
      case sym("str-b"):
      {
        if (((al_equal(nth(1n, ins1), d) || al_equal(nth(2n, ins1), d)) &&
          al_truthy(xaBeA64PeepGprDeadInP(rest, d, 4n)))) {
          return [
            op1,
            (al_equal(nth(1n, ins1), d) ? s : nth(1n, ins1)),
            (al_equal(nth(2n, ins1), d) ? s : nth(2n, ins1)),
            nth(3n, ins1)
          ];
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

/** Retarget a 3-address GPR-defining instruction directly to `rd2` when followed by `mov-rr rd2 rd; <kills rd>`. */
export function xaBeA64PeepTryRetarget(ins: unknown, r1: unknown): unknown {
  if ((!(pairp(r1) && al_eq(head(head(r1)), sym("mov-rr")) && pairp(tail(r1))))) {
    return null;
  } else {
    const rd = nth(1n, ins);
    const mv = head(r1);
    const rd2 = nth(1n, mv);
    const ms = nth(2n, mv);
    if (((rd < 31n) &&
      (!(rd === 29n)) &&
      al_equal(ms, rd) &&
      (rd2 < 31n) &&
      (!(rd2 === 29n)) &&
      (!(rd2 === rd)) &&
      (!(al_truthy(xaBeA64InListP(head(ins), [sym("ldr-x"), sym("ldr-w"), sym("ldrsw-x"), sym("ldr-b")])) &&
        al_equal(nth(2n, ins), 29n) &&
        numberp(nth(3n, ins)) &&
        (nth(3n, ins) >= 16n))) &&
      al_truthy(xaBeA64PeepKillsGprP(head(tail(r1)), rd)))) {
      return cons(head(ins), cons(rd2, tail(tail(ins))));
    } else {
      return null;
    }
  }
}

/** True when `ins` unconditionally overwrites scalar FP register `d` without reading it. */
export function xaBeA64PeepKillsFprP(ins: unknown, d: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case sym("fmov-di"):
    case sym("fmov-dx"):
    case sym("fmov-sx"):
    case sym("scvtf-dx"):
    case sym("ldr-d"):
    case sym("ldur-d"):
    case sym("ldr-s"):
    case sym("ldur-s"):
    {
      return al_equal(nth(1n, ins), d);
    }
    case sym("fmov-dd"):
    case sym("fmov-ss"):
    case sym("fsqrt-d"):
    case sym("frintm-d"):
    case sym("frintp-d"):
    case sym("frintz-d"):
    case sym("fsqrt-s"):
    case sym("fcvt-ds"):
    case sym("fcvt-sd"):
    {
      return (al_equal(nth(1n, ins), d) && al_bool((!(al_equal(nth(2n, ins), d)))));
    }
    case sym("fadd-d"):
    case sym("fsub-d"):
    case sym("fmul-d"):
    case sym("fdiv-d"):
    case sym("fadd-s"):
    case sym("fsub-s"):
    case sym("fmul-s"):
    case sym("fdiv-s"):
    {
      return (
        al_equal(nth(1n, ins), d) &&
        (al_bool((!(al_equal(nth(2n, ins), d)))) && al_bool((!(al_equal(nth(3n, ins), d)))))
      );
    }
    case sym("fmadd-d"):
    case sym("fmsub-d"):
    case sym("fmadd-s"):
    case sym("fmsub-s"):
    {
      return (
        al_equal(nth(1n, ins), d) &&
        (
          al_bool((!(al_equal(nth(2n, ins), d)))) &&
          (al_bool((!(al_equal(nth(3n, ins), d)))) && al_bool((!(al_equal(nth(4n, ins), d)))))
        )
      );
    }
    default:
    {
      return null;
    }
  }
}

/** Retarget pure FP producer `(fop rd ...)` directly into `rd2` when followed by `(fmov-dd/ss rd2 rd)` and `rd` is immediately killed. */
export function xaBeA64PeepTryFpRetarget(ins: unknown, r1: unknown): unknown {
  if ((!(pairp(r1) && pairp(tail(r1))))) {
    return null;
  } else {
    const op = head(ins);
    const mv = head(r1);
    const mop = head(mv);
    const isD = (() => {
      switch (op) {
        case sym("fadd-d"):
        case sym("fsub-d"):
        case sym("fmul-d"):
        case sym("fdiv-d"):
        case sym("fsqrt-d"):
        case sym("frintm-d"):
        case sym("frintp-d"):
        case sym("frintz-d"):
        case sym("fmadd-d"):
        case sym("fmsub-d"):
        case sym("fcvt-ds"):
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })();
    const isS = (() => {
      switch (op) {
        case sym("fadd-s"):
        case sym("fsub-s"):
        case sym("fmul-s"):
        case sym("fdiv-s"):
        case sym("fsqrt-s"):
        case sym("fmadd-s"):
        case sym("fmsub-s"):
        case sym("fcvt-sd"):
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })();
    const okMv = al_or(
      (al_truthy(isD) ? al_eq(mop, sym("fmov-dd")) : null),
      () => (al_truthy(isS) ? al_eq(mop, sym("fmov-ss")) : null)
    );
    if ((!al_truthy(okMv))) {
      return null;
    } else {
      const rd = nth(1n, ins);
      const rd2 = nth(1n, mv);
      const ms = nth(2n, mv);
      if ((al_equal(ms, rd) &&
        (!(al_equal(rd2, rd))) &&
        al_truthy(xaBeA64PeepKillsFprP(head(tail(r1)), rd)))) {
        return cons(op, cons(rd2, tail(tail(ins))));
      } else {
        return null;
      }
    }
  }
}

/** Fold two consecutive `add-i`/`sub-i` instructions writing GPR `d < 29` when their combined delta fits in `[-4095, 4095]`. */
export function xaBeA64PeepFoldAddAdd(ins: unknown, ins1: unknown): unknown {
  const op2 = head(ins1);
  if ((!(al_eq(op2, sym("add-i")) || al_eq(op2, sym("sub-i"))))) {
    return null;
  } else {
    const d = nth(1n, ins);
    const base = nth(2n, ins);
    if (((!(d < 29n)) ||
      (!(base < 29n)) ||
      (!(al_equal(nth(1n, ins1), d))) ||
      (!(al_equal(nth(2n, ins1), d))))) {
      return null;
    } else {
      const d1 = (al_eq(head(ins), sym("sub-i")) ? al_wrap((0n - nth(3n, ins))) : nth(3n, ins));
      const d2 = (al_eq(op2, sym("sub-i")) ? al_wrap((0n - nth(3n, ins1))) : nth(3n, ins1));
      const tot = al_wrap((d1 + d2));
      if ((tot === 0n)) {
        if ((d === base)) {
          return sym("nop");
        } else {
          return [sym("mov-rr"), d, base];
        }
      } else if (((tot > 0n) && (tot <= 4095n))) {
        return [sym("add-i"), d, base, tot];
      } else if (((tot < 0n) && (tot >= -4095n))) {
        return [sym("sub-i"), d, base, al_wrap((0n - tot))];
      } else {
        return null;
      }
    }
  }
}

/** Fold `(mul d rn rm)` + `(add-r/sub-r xd ...)` into single-instruction `madd`/`msub` when `d` is overwritten or dead in `rest`. */
export function xaBeA64PeepFoldMulAddEx(ins: unknown, ins1: unknown, rest: unknown): unknown {
  const d = nth(1n, ins);
  const op1 = head(ins1);
  if (((!(d < 31n)) || (d === 29n) || (!(al_eq(op1, sym("add-r")) || al_eq(op1, sym("sub-r")))))) {
    return null;
  } else {
    const xd = nth(1n, ins1);
    const a = nth(2n, ins1);
    const b = nth(3n, ins1);
    if (((!(xd < 31n)) ||
      (xd === 29n) ||
      (!(al_equal(xd, d) || al_truthy(xaBeA64PeepGprDeadInP(rest, d, 16n)))))) {
      return null;
    } else if (al_eq(op1, sym("add-r"))) {
      if ((al_equal(a, d) && (!(al_equal(b, d))) && (b < 31n))) {
        return [sym("madd"), xd, nth(2n, ins), nth(3n, ins), b];
      } else if ((al_equal(b, d) && (!(al_equal(a, d))) && (a < 31n))) {
        return [sym("madd"), xd, nth(2n, ins), nth(3n, ins), a];
      } else {
        return null;
      }
    } else if ((al_equal(b, d) && (!(al_equal(a, d))) && (a < 31n))) {
      return [sym("msub"), xd, nth(2n, ins), nth(3n, ins), a];
    } else {
      return null;
    }
  }
}

/** Map unshifted 3-reg ALU/logical op + shift kind (`lsl`/`lsr`/`asr`) to shifted-register mnemonic. */
export function xaBeA64PeepShOp(op1: unknown, sk: unknown): unknown {
  switch (op1) {
    case sym("add-r"):
    {
      switch (sk) {
        case sym("lsl"):
        {
          return sym("add-r-lsl");
        }
        case sym("lsr"):
        {
          return sym("add-r-lsr");
        }
        default:
        {
          return sym("add-r-asr");
        }
      }
    }
    case sym("sub-r"):
    {
      switch (sk) {
        case sym("lsl"):
        {
          return sym("sub-r-lsl");
        }
        case sym("lsr"):
        {
          return sym("sub-r-lsr");
        }
        default:
        {
          return sym("sub-r-asr");
        }
      }
    }
    case sym("and-r"):
    {
      switch (sk) {
        case sym("lsl"):
        {
          return sym("and-r-lsl");
        }
        case sym("lsr"):
        {
          return sym("and-r-lsr");
        }
        default:
        {
          return sym("and-r-asr");
        }
      }
    }
    case sym("orr-r"):
    {
      switch (sk) {
        case sym("lsl"):
        {
          return sym("orr-r-lsl");
        }
        case sym("lsr"):
        {
          return sym("orr-r-lsr");
        }
        default:
        {
          return sym("orr-r-asr");
        }
      }
    }
    case sym("eor-r"):
    {
      switch (sk) {
        case sym("lsl"):
        {
          return sym("eor-r-lsl");
        }
        case sym("lsr"):
        {
          return sym("eor-r-lsr");
        }
        default:
        {
          return sym("eor-r-asr");
        }
      }
    }
    default:
    {
      return null;
    }
  }
}

/** Map unshifted 2-reg compare/test op + shift kind (`lsl`/`lsr`/`asr`) to shifted-register mnemonic. */
export function xaBeA64PeepShCmpOp(op1: unknown, sk: unknown): unknown {
  switch (op1) {
    case sym("cmp-r"):
    {
      switch (sk) {
        case sym("lsl"):
        {
          return sym("cmp-r-lsl");
        }
        case sym("lsr"):
        {
          return sym("cmp-r-lsr");
        }
        default:
        {
          return sym("cmp-r-asr");
        }
      }
    }
    case sym("tst-r"):
    {
      switch (sk) {
        case sym("lsl"):
        {
          return sym("tst-r-lsl");
        }
        case sym("lsr"):
        {
          return sym("tst-r-lsr");
        }
        default:
        {
          return sym("tst-r-asr");
        }
      }
    }
    default:
    {
      return null;
    }
  }
}

/** Core shift + ALU/compare fusion when `d-dead-p` proves the shifted temp `d` is dead after `ins1` (or overwritten). */
export function xaBeA64PeepFoldShiftAluCore(ins: unknown, ins1: unknown, dDeadP: unknown): unknown {
  const op0 = head(ins);
  const d = nth(1n, ins);
  const rn = nth(2n, ins);
  const immr = nth(3n, ins);
  const imms = nth(4n, ins);
  const op1 = head(ins1);
  const shInfo = ((al_eq(op0, sym("ubfm")) && (imms === 63n)) ? cons(sym("lsr"), immr) : ((al_eq(op0, sym("sbfm")) && (imms === 63n)) ? cons(sym("asr"), immr) : ((al_eq(op0, sym("ubfm")) && (immr >= 1n) && (imms === al_wrap((immr - 1n)))) ? cons(sym("lsl"), al_wrap((64n - immr))) : null)));
  if (((shInfo === null) || (!(d < 31n)) || (d === 29n) || (!(rn < 31n)))) {
    return null;
  } else {
    const mop = xaBeA64PeepShOp(op1, head(shInfo));
    if ((!(mop === null))) {
      const xd = nth(1n, ins1);
      const a = nth(2n, ins1);
      const b = nth(3n, ins1);
      if (((xd < 31n) && (!(xd === 29n)) && (al_equal(xd, d) || al_truthy(dDeadP)))) {
        if ((al_eq(op1, sym("sub-r")) &&
          al_eq(head(shInfo), sym("lsl")) &&
          (tail(shInfo) === 2n) &&
          al_equal(a, d) &&
          al_equal(b, rn) &&
          (!(al_equal(d, rn))))) {
          return [sym("add-r-lsl"), xd, rn, rn, 1n];
        } else if ((al_equal(b, d) && (!(al_equal(a, d))) && (a < 31n))) {
          return [mop, xd, a, rn, tail(shInfo)];
        } else if (((!(al_eq(op1, sym("sub-r")))) && al_equal(a, d) && (!(al_equal(b, d))) && (b < 31n))) {
          return [mop, xd, b, rn, tail(shInfo)];
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else {
      const cop = xaBeA64PeepShCmpOp(op1, head(shInfo));
      if (((!(cop === null)) && al_truthy(dDeadP))) {
        const a = nth(1n, ins1);
        const b = nth(2n, ins1);
        if ((al_equal(b, d) && (!(al_equal(a, d))) && (a < 31n))) {
          return [cop, a, rn, tail(shInfo)];
        } else if ((al_eq(op1, sym("tst-r")) && al_equal(a, d) && (!(al_equal(b, d))) && (b < 31n))) {
          return [cop, b, rn, tail(shInfo)];
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }
}

/**
 * Fold constant shift (`ubfm`/`sbfm`) + 3-reg ALU/logical or `cmp-r`/`tst-r` into one shifted-register instruction
 * when the shifted temp `d` is overwritten by `ins1` or proven dead in `rest`, respecting SP/XZR operand rules.
 */
export function xaBeA64PeepFoldShiftAluEx(ins: unknown, ins1: unknown, rest: unknown): unknown {
  const d = nth(1n, ins);
  const op1 = head(ins1);
  const ov = (
    al_bool((!(al_eq(op1, sym("cmp-r"))))) &&
    (al_bool((!(al_eq(op1, sym("tst-r"))))) && al_equal(nth(1n, ins1), d))
  );
  const deadP = (al_truthy(ov) ? ov : ((d < 31n) ? xaBeA64PeepGprDeadInP(rest, d, 16n) : null));
  if (al_truthy(deadP)) {
    return xaBeA64PeepFoldShiftAluCore(ins, ins1, deadP);
  } else {
    return null;
  }
}

/** Tail-recursive filter removing extension-knowledge entries for register `r`. */
export function xaBeA64PeepAlDelExtLoop(r: unknown, al: unknown, acc: unknown): unknown {
  if ((al === null)) {
    return acc;
  } else {
    const p = head(al);
    if ((head(p) === r)) {
      return xaBeA64PeepAlDelExtLoop(r, tail(al), acc);
    } else {
      return xaBeA64PeepAlDelExtLoop(r, tail(al), cons(p, acc));
    }
  }
}

/** Remove any extension-knowledge entry for register `r` from `ext-m` (zero-alloc when absent). */
export function xaBeA64PeepAlDelExt(r: unknown, al: unknown, acc: unknown): unknown {
  if (((acc === null) && (!(al_truthy(xaBeX64PeepAlHasSlotOffP(r, al)))))) {
    return al;
  } else {
    return xaBeA64PeepAlDelExtLoop(r, al, acc);
  }
}

/** Return known sign/zero-extension tag for `(movz _ imm hw)` when `hw = 0`, or nil. */
export function xaBeA64PeepMovzExt(imm: unknown, hw: unknown): unknown {
  if ((!(hw === 0n))) {
    return null;
  } else if ((imm <= 1n)) {
    return cons(sym("zext"), 0n);
  } else if ((imm <= 127n)) {
    return cons(sym("zext"), 6n);
  } else if ((imm <= 255n)) {
    return cons(sym("zext"), 7n);
  } else if ((imm <= 32767n)) {
    return cons(sym("zext"), 14n);
  } else {
    return cons(sym("zext"), 15n);
  }
}

/** Return known sign-extension tag for `(movn _ imm hw)` when `hw = 0`, or nil. */
export function xaBeA64PeepMovnExt(imm: unknown, hw: unknown): unknown {
  if ((!(hw === 0n))) {
    return null;
  } else if ((imm <= 127n)) {
    return cons(sym("sext"), 7n);
  } else if ((imm <= 32767n)) {
    return cons(sym("sext"), 15n);
  } else {
    return cons(sym("sext"), 31n);
  }
}

/**
 * Resolve a read GPR operand through `copy-m`, substituting an active canonical source `0..28` without extending scratch
 * lifetimes or rewriting the closure-environment register `x9` away from its inline `call.clo` tag/arity guard.
 */
export function xaBeA64PeepCpReg(r: unknown, copyM: unknown): unknown {
  if (((copyM === null) || (!(r < 31n)) || (r === 29n) || (r === 9n))) {
    return r;
  } else {
    const s = xaAirRaAlistGetInt(r, copyM);
    if (((!(s === null)) &&
      (s >= 0n) &&
      (s <= 28n) &&
      ((r === 16n) || (r === 17n) || ((!(s === 16n)) && (!(s === 17n)))))) {
      return s;
    } else {
      return r;
    }
  }
}

/**
 * Forward-propagate active register copies from `copy-m` into read-only GPR operands of `ins`, preserving stored value
 * registers of frame stores (through `x29`, `x17` far-frame addresses, or any `fpd` x29-derived base) so cold-safepoint
 * save/reload plans keep exact register identity.
 */
export function xaBeA64PeepCopyPropFpd(ins: unknown, copyM: unknown, fpd: unknown): unknown {
  if ((copyM === null)) {
    return ins;
  } else {
    const op = head(ins);
    switch (op) {
      case sym("mov-rr"):
      {
        const s = nth(2n, ins);
        const ns = xaBeA64PeepCpReg(s, copyM);
        if ((ns === s)) {
          return ins;
        } else {
          return [sym("mov-rr"), nth(1n, ins), ns];
        }
      }
      case sym("cmp-i"):
      case sym("cmn-i"):
      case sym("cmp-i12"):
      case sym("cmn-i12"):
      case sym("cbz"):
      case sym("cbnz"):
      {
        const a = nth(1n, ins);
        const na = xaBeA64PeepCpReg(a, copyM);
        if ((na === a)) {
          return ins;
        } else {
          return [op, na, nth(2n, ins)];
        }
      }
      case sym("ccmp-i"):
      {
        const a = nth(1n, ins);
        const na = xaBeA64PeepCpReg(a, copyM);
        if ((na === a)) {
          return ins;
        } else {
          return [sym("ccmp-i"), na, nth(2n, ins), nth(3n, ins), nth(4n, ins)];
        }
      }
      case sym("tst-bm"):
      case sym("tst-bm0"):
      case sym("tbz"):
      case sym("tbnz"):
      {
        const a = nth(1n, ins);
        const na = xaBeA64PeepCpReg(a, copyM);
        if ((na === a)) {
          return ins;
        } else {
          return [op, na, nth(2n, ins), nth(3n, ins)];
        }
      }
      case sym("cmp-r"):
      case sym("cmp-r-asr63"):
      case sym("tst-r"):
      {
        const a = nth(1n, ins);
        const b = nth(2n, ins);
        const na = xaBeA64PeepCpReg(a, copyM);
        const nb = xaBeA64PeepCpReg(b, copyM);
        if (((na === a) && (nb === b))) {
          return ins;
        } else {
          return [op, na, nb];
        }
      }
      case sym("cmp-r-lsl"):
      case sym("cmp-r-lsr"):
      case sym("cmp-r-asr"):
      case sym("tst-r-lsl"):
      case sym("tst-r-lsr"):
      case sym("tst-r-asr"):
      {
        const a = nth(1n, ins);
        const b = nth(2n, ins);
        const na = xaBeA64PeepCpReg(a, copyM);
        const nb = xaBeA64PeepCpReg(b, copyM);
        if (((na === a) && (nb === b))) {
          return ins;
        } else {
          return [op, na, nb, nth(3n, ins)];
        }
      }
      case sym("cmp-sp"):
      {
        const b = nth(2n, ins);
        const nb = xaBeA64PeepCpReg(b, copyM);
        if ((nb === b)) {
          return ins;
        } else {
          return [sym("cmp-sp"), nth(1n, ins), nb];
        }
      }
      case sym("mvn-r"):
      case sym("neg-r"):
      case sym("clz"):
      case sym("rbit"):
      case sym("rev"):
      case sym("rev32"):
      case sym("fmov-dx"):
      case sym("fmov-sx"):
      case sym("scvtf-dx"):
      {
        const a = nth(2n, ins);
        const na = xaBeA64PeepCpReg(a, copyM);
        if ((na === a)) {
          return ins;
        } else {
          return [op, nth(1n, ins), na];
        }
      }
      case sym("add-i"):
      case sym("sub-i"):
      case sym("add-i12"):
      case sym("sub-i12"):
      case sym("adds-i"):
      case sym("subs-i"):
      case sym("adds-i12"):
      case sym("subs-i12"):
      case sym("ror-i32"):
      case sym("ror-i64"):
      case sym("ldur-x"):
      case sym("ldr-x"):
      case sym("ldur-w"):
      case sym("ldr-w"):
      case sym("ldursw-x"):
      case sym("ldrsw-x"):
      case sym("ldur-h"):
      case sym("ldr-h"):
      case sym("ldursh-x"):
      case sym("ldrsh-x"):
      case sym("ldur-b"):
      case sym("ldr-b"):
      case sym("ldursb-x"):
      case sym("ldrsb-x"):
      case sym("ldur-d"):
      case sym("ldr-d"):
      case sym("ldur-s"):
      case sym("ldr-s"):
      case sym("ldur-q"):
      case sym("ldr-q"):
      case sym("stur-d"):
      case sym("str-d"):
      case sym("stur-s"):
      case sym("str-s"):
      case sym("stur-q"):
      case sym("str-q"):
      {
        const a = nth(2n, ins);
        const na = xaBeA64PeepCpReg(a, copyM);
        if ((na === a)) {
          return ins;
        } else {
          return [op, nth(1n, ins), na, nth(3n, ins)];
        }
      }
      case sym("and-bm"):
      case sym("and-bm0"):
      case sym("orr-bm"):
      case sym("orr-bm0"):
      case sym("eor-bm"):
      case sym("eor-bm0"):
      case sym("ubfm"):
      case sym("sbfm"):
      {
        const a = nth(2n, ins);
        const na = xaBeA64PeepCpReg(a, copyM);
        if ((na === a)) {
          return ins;
        } else {
          return [op, nth(1n, ins), na, nth(3n, ins), nth(4n, ins)];
        }
      }
      case sym("add-r"):
      case sym("sub-r"):
      case sym("adds-r"):
      case sym("subs-r"):
      case sym("and-r"):
      case sym("bic-r"):
      case sym("orr-r"):
      case sym("eor-r"):
      case sym("orn-r"):
      case sym("mul"):
      case sym("smulh"):
      case sym("umulh"):
      case sym("sdiv"):
      case sym("udiv"):
      case sym("udiv32"):
      case sym("lslv"):
      case sym("lsrv"):
      case sym("asrv"):
      case sym("rorv"):
      case sym("rorv32"):
      {
        const a = nth(2n, ins);
        const b = nth(3n, ins);
        const na = xaBeA64PeepCpReg(a, copyM);
        const nb = xaBeA64PeepCpReg(b, copyM);
        if (((na === a) && (nb === b))) {
          return ins;
        } else {
          return xaBeLeafKeepDivTag(ins, [op, nth(1n, ins), na, nb]);
        }
      }
      case sym("add-r-lsl"):
      case sym("add-r-lsr"):
      case sym("add-r-asr"):
      case sym("sub-r-lsl"):
      case sym("sub-r-lsr"):
      case sym("sub-r-asr"):
      case sym("and-r-lsl"):
      case sym("and-r-lsr"):
      case sym("and-r-asr"):
      case sym("orr-r-lsl"):
      case sym("orr-r-lsr"):
      case sym("orr-r-asr"):
      case sym("eor-r-lsl"):
      case sym("eor-r-lsr"):
      case sym("eor-r-asr"):
      case sym("csel"):
      case sym("csinc"):
      case sym("csinv"):
      case sym("csneg"):
      case sym("ldr-rx"):
      case sym("ldr-rw"):
      case sym("ldrsw-rx"):
      case sym("ldr-rh"):
      case sym("ldrsh-rx"):
      case sym("ldr-rb"):
      case sym("ldrsb-rx"):
      case sym("ldr-rd"):
      case sym("ldr-rs"):
      case sym("ldr-rq"):
      case sym("str-rd"):
      case sym("str-rs"):
      case sym("str-rq"):
      {
        const a = nth(2n, ins);
        const b = nth(3n, ins);
        const na = xaBeA64PeepCpReg(a, copyM);
        const nb = xaBeA64PeepCpReg(b, copyM);
        if (((na === a) && (nb === b))) {
          return ins;
        } else {
          return [op, nth(1n, ins), na, nb, nth(4n, ins)];
        }
      }
      case sym("madd"):
      case sym("msub"):
      {
        const a = nth(2n, ins);
        const b = nth(3n, ins);
        const c = nth(4n, ins);
        const na = xaBeA64PeepCpReg(a, copyM);
        const nb = xaBeA64PeepCpReg(b, copyM);
        const nc = xaBeA64PeepCpReg(c, copyM);
        if (((na === a) && (nb === b) && (nc === c))) {
          return ins;
        } else {
          return [op, nth(1n, ins), na, nb, nc];
        }
      }
      case sym("stur-x"):
      case sym("str-x"):
      case sym("stur-w"):
      case sym("str-w"):
      case sym("stur-h"):
      case sym("str-h"):
      case sym("stur-b"):
      case sym("str-b"):
      {
        const a = nth(1n, ins);
        const b = nth(2n, ins);
        const fpBase = al_or(xaBeA64PeepFpdSrcP(b, fpd), () => al_bool((b === 17n)));
        const na = ((al_truthy(fpBase) && (!(a === 17n))) ? a : xaBeA64PeepCpReg(a, copyM));
        const nb = xaBeA64PeepCpReg(b, copyM);
        if (((na === a) && (nb === b))) {
          return ins;
        } else {
          return [op, na, nb, nth(3n, ins)];
        }
      }
      case sym("str-rx"):
      case sym("str-rw"):
      case sym("str-rh"):
      case sym("str-rb"):
      {
        const a = nth(1n, ins);
        const b = nth(2n, ins);
        const c = nth(3n, ins);
        const na = xaBeA64PeepCpReg(a, copyM);
        const nb = xaBeA64PeepCpReg(b, copyM);
        const nc = xaBeA64PeepCpReg(c, copyM);
        if (((na === a) && (nb === b) && (nc === c))) {
          return ins;
        } else {
          return [op, na, nb, nc, nth(4n, ins)];
        }
      }
      case sym("adr-str-x"):
      {
        const a = nth(1n, ins);
        const rd = nth(2n, ins);
        const na = xaBeA64PeepCpReg(a, copyM);
        if (((na === a) || (na === rd))) {
          return ins;
        } else {
          return [sym("adr-str-x"), na, rd, nth(3n, ins)];
        }
      }
      case sym("stp-off"):
      {
        const a = nth(1n, ins);
        const b = nth(2n, ins);
        const c = nth(3n, ins);
        const fpBase = al_or(xaBeA64PeepFpdSrcP(c, fpd), () => al_bool((c === 17n)));
        const na = ((al_truthy(fpBase) && (!(a === 17n))) ? a : xaBeA64PeepCpReg(a, copyM));
        const nb = ((al_truthy(fpBase) && (!(b === 17n))) ? b : xaBeA64PeepCpReg(b, copyM));
        const nc = xaBeA64PeepCpReg(c, copyM);
        if (((na === a) && (nb === b) && (nc === c))) {
          return ins;
        } else {
          return [sym("stp-off"), na, nb, nc, nth(4n, ins)];
        }
      }
      case sym("ldp-off"):
      case sym("stp-d-off"):
      case sym("ldp-d-off"):
      case sym("stp-q-off"):
      case sym("ldp-q-off"):
      {
        const c = nth(3n, ins);
        const nc = xaBeA64PeepCpReg(c, copyM);
        if ((nc === c)) {
          return ins;
        } else {
          return [op, nth(1n, ins), nth(2n, ins), nc, nth(4n, ins)];
        }
      }
      default:
      {
        return ins;
      }
    }
  }
}

/** Join two `ext-m` extension tags `(sext|zext . top-bit)` for both arms of `csel`, or nil if unknown. */
export function xaBeA64PeepJoinExt(ea: unknown, eb: unknown): unknown {
  if (((ea === null) || (eb === null))) {
    return null;
  } else {
    const ka = head(ea);
    const ba = tail(ea);
    const kb = head(eb);
    const bb = tail(eb);
    if ((al_eq(ka, sym("zext")) && al_eq(kb, sym("zext")))) {
      return cons(sym("zext"), ((ba >= bb) ? ba : bb));
    } else if ((al_eq(ka, sym("sext")) && al_eq(kb, sym("sext")))) {
      return cons(sym("sext"), ((ba >= bb) ? ba : bb));
    } else {
      const bz = (al_eq(ka, sym("zext")) ? ba : bb);
      const bs = (al_eq(ka, sym("sext")) ? ba : bb);
      const b1 = al_wrap((bz + 1n));
      if ((b1 <= 63n)) {
        return cons(sym("sext"), ((b1 >= bs) ? b1 : bs));
      } else {
        return null;
      }
    }
  }
}

/** Look up extension tag for GPR `r` (treating `xzr=31` as `(zext . 0)`). */
export function xaBeA64PeepRegExt(r: unknown, extM: unknown): unknown {
  if ((r === 31n)) {
    return cons(sym("zext"), 0n);
  } else if ((extM === null)) {
    return null;
  } else {
    return xaAirRaAlistGetInt(r, extM);
  }
}

/** Return the known sign/zero-extension tag `(sext|zext . top-bit)` produced by a single-GPR-def opcode, or nil. */
export function xaBeA64PeepOpExt(op: unknown): unknown {
  switch (op) {
    case sym("v-smov-b"):
    case sym("ldrsb-x"):
    case sym("ldursb-x"):
    case sym("ldrsb-rx"):
    {
      return cons(sym("sext"), 7n);
    }
    case sym("v-smov-h"):
    case sym("ldrsh-x"):
    case sym("ldursh-x"):
    case sym("ldrsh-rx"):
    {
      return cons(sym("sext"), 15n);
    }
    case sym("v-smov-s"):
    case sym("ldrsw-x"):
    case sym("ldursw-x"):
    case sym("ldrsw-rx"):
    {
      return cons(sym("sext"), 31n);
    }
    case sym("v-umov-b"):
    case sym("ldr-b"):
    case sym("ldur-b"):
    case sym("ldr-rb"):
    {
      return cons(sym("zext"), 7n);
    }
    case sym("v-umov-h"):
    case sym("ldr-h"):
    case sym("ldur-h"):
    case sym("ldr-rh"):
    {
      return cons(sym("zext"), 15n);
    }
    case sym("v-umov-s"):
    case sym("ldr-w"):
    case sym("ldur-w"):
    case sym("ldr-rw"):
    case sym("udiv32"):
    {
      return cons(sym("zext"), 31n);
    }
    case sym("clz"):
    {
      return cons(sym("zext"), 6n);
    }
    case sym("cset"):
    {
      return cons(sym("zext"), 0n);
    }
    default:
    {
      return null;
    }
  }
}

/** Return true when `ext-entry` proves `(sbfm/ubfm _ rn 0 imms)` is a no-op (`sxt-p` selects sign- vs zero-extension). */
export function xaBeA64PeepExtRedundantP(extEntry: unknown, sxtP: unknown, imms: unknown): unknown {
  if ((extEntry === null)) {
    return null;
  } else {
    const ek = head(extEntry);
    const eb = tail(extEntry);
    if (al_truthy(sxtP)) {
      return (
        (al_eq(ek, sym("sext")) && al_bool((eb <= imms))) ||
        (al_eq(ek, sym("zext")) && al_bool((eb < imms)))
      );
    } else {
      return (al_eq(ek, sym("zext")) && al_bool((eb <= imms)));
    }
  }
}

/** Extract `(kind is-ld rt rn off sz)` for a single 64-bit GPR, 64-bit FP, or 128-bit SIMD load/store, else nil. */
export function xaBeA64PeepMemInfo(ins: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case sym("ldr-x"):
    case sym("ldur-x"):
    {
      return [sym("x"), true, nth(1n, ins), nth(2n, ins), nth(3n, ins), 8n];
    }
    case sym("str-x"):
    case sym("stur-x"):
    {
      return [sym("x"), null, nth(1n, ins), nth(2n, ins), nth(3n, ins), 8n];
    }
    case sym("ldr-d"):
    case sym("ldur-d"):
    {
      return [sym("d"), true, nth(1n, ins), nth(2n, ins), nth(3n, ins), 8n];
    }
    case sym("str-d"):
    case sym("stur-d"):
    {
      return [sym("d"), null, nth(1n, ins), nth(2n, ins), nth(3n, ins), 8n];
    }
    case sym("ldr-q"):
    case sym("ldur-q"):
    {
      return [sym("q"), true, nth(1n, ins), nth(2n, ins), nth(3n, ins), 16n];
    }
    case sym("str-q"):
    case sym("stur-q"):
    {
      return [sym("q"), null, nth(1n, ins), nth(2n, ins), nth(3n, ins), 16n];
    }
    default:
    {
      return null;
    }
  }
}

/** Attempt to merge two adjacent loads or two adjacent stores into one `ldp-*`/`stp-*` pair instruction, or nil. */
export function xaBeA64PeepTryPairLdst(ins0: unknown, ins1: unknown): unknown {
  const m0 = xaBeA64PeepMemInfo(ins0);
  if ((m0 === null)) {
    return null;
  } else {
    const m1 = xaBeA64PeepMemInfo(ins1);
    if ((m1 === null)) {
      return null;
    } else {
      const k0 = nth(0n, m0);
      const ld0 = nth(1n, m0);
      const rt0 = nth(2n, m0);
      const rn0 = nth(3n, m0);
      const o0 = nth(4n, m0);
      const sz = nth(5n, m0);
      const k1 = nth(0n, m1);
      const ld1 = nth(1n, m1);
      const rt1 = nth(2n, m1);
      const rn1 = nth(3n, m1);
      const o1 = nth(4n, m1);
      if ((!(al_eq(k0, k1) && al_eq(ld0, ld1) && (rn0 === rn1)))) {
        return null;
      } else {
        const fwd = al_bool((o1 === al_wrap((o0 + sz))));
        const rev = (al_bool((!al_truthy(fwd))) && al_bool((o0 === al_wrap((o1 + sz)))));
        if ((!(al_truthy(fwd) || al_truthy(rev)))) {
          return null;
        } else {
          const lo = (al_truthy(fwd) ? o0 : o1);
          const rlo = (al_truthy(fwd) ? rt0 : rt1);
          const rhi = (al_truthy(fwd) ? rt1 : rt0);
          const okAlign = al_bool((al_mod(lo, sz) === 0n));
          const q = (al_truthy(okAlign) ? al_div(lo, sz) : 999n);
          const okRange = (
            al_truthy(okAlign)
              ? (
                (q >= -64n)
                  ? (
                    (q <= 63n)
                      ? (al_truthy(ld0) ? ld0 : (al_bool((!(rn0 === 28n))) || al_bool((lo >= 232n))))
                      : null
                  )
                  : null
              )
              : null
          );
          const okRegs = (
            al_truthy(ld0)
              ? (
                al_bool((!(rt0 === rt1))) &&
                (
                  al_bool((!(al_eq(k0, sym("x"))))) ||
                  (al_bool((rt0 < 31n)) && (al_bool((rt1 < 31n)) && al_bool((!(rt0 === rn0)))))
                )
              )
              : true
          );
          if ((al_truthy(okRange) && al_truthy(okRegs))) {
            const pop = (() => {
              switch (k0) {
                case sym("x"):
                {
                  if (al_truthy(ld0)) {
                    return sym("ldp-off");
                  } else {
                    return sym("stp-off");
                  }
                }
                case sym("d"):
                {
                  if (al_truthy(ld0)) {
                    return sym("ldp-d-off");
                  } else {
                    return sym("stp-d-off");
                  }
                }
                default:
                {
                  if (al_truthy(ld0)) {
                    return sym("ldp-q-off");
                  } else {
                    return sym("stp-q-off");
                  }
                }
              }
            })();
            return [pop, rlo, rhi, rn0, q];
          } else {
            return null;
          }
        }
      }
    }
  }
}

/** Check whether `mid` is a pure GPR-only non-branch non-flag non-memory instruction safe to slide across a load/store. */
export function xaBeA64PeepPureRegMidP(mid: unknown): unknown {
  const op = head(mid);
  switch (op) {
    case sym("mov-rr"):
    case sym("movz"):
    case sym("movn"):
    case sym("movk"):
    case sym("add-i"):
    case sym("sub-i"):
    case sym("add-i12"):
    case sym("sub-i12"):
    case sym("add-r"):
    case sym("sub-r"):
    case sym("add-r-lsl"):
    case sym("add-r-lsr"):
    case sym("add-r-asr"):
    case sym("sub-r-lsl"):
    case sym("sub-r-lsr"):
    case sym("sub-r-asr"):
    case sym("and-r"):
    case sym("bic-r"):
    case sym("orr-r"):
    case sym("eor-r"):
    case sym("orn-r"):
    case sym("and-r-lsl"):
    case sym("and-r-lsr"):
    case sym("and-r-asr"):
    case sym("orr-r-lsl"):
    case sym("orr-r-lsr"):
    case sym("orr-r-asr"):
    case sym("eor-r-lsl"):
    case sym("eor-r-lsr"):
    case sym("eor-r-asr"):
    case sym("and-bm"):
    case sym("and-bm0"):
    case sym("orr-bm"):
    case sym("orr-bm0"):
    case sym("eor-bm"):
    case sym("eor-bm0"):
    case sym("ubfm"):
    case sym("sbfm"):
    case sym("mul"):
    case sym("madd"):
    case sym("msub"):
    case sym("neg-r"):
    case sym("mvn-r"):
    case sym("clz"):
    case sym("rbit"):
    case sym("rev"):
    case sym("rev32"):
    case sym("ror-i32"):
    case sym("ror-i64"):
    case sym("adr-lbl"):
    case sym("adr-lbl-add"):
    {
      return (al_bool((nth(1n, mid) < 31n)) && al_bool((!(nth(1n, mid) === 29n))));
    }
    default:
    {
      return null;
    }
  }
}

/** Check whether pure register op `mid` reads GPR `r`. */
export function xaBeA64PeepMidReadsP(mid: unknown, r: unknown): unknown {
  const op = head(mid);
  switch (op) {
    case sym("movz"):
    case sym("movn"):
    case sym("adr-lbl"):
    case sym("adr-lbl-add"):
    {
      return null;
    }
    case sym("movk"):
    {
      return al_equal(nth(1n, mid), r);
    }
    case sym("mov-rr"):
    case sym("add-i"):
    case sym("sub-i"):
    case sym("add-i12"):
    case sym("sub-i12"):
    case sym("and-bm"):
    case sym("and-bm0"):
    case sym("orr-bm"):
    case sym("orr-bm0"):
    case sym("eor-bm"):
    case sym("eor-bm0"):
    case sym("ubfm"):
    case sym("sbfm"):
    case sym("neg-r"):
    case sym("mvn-r"):
    case sym("clz"):
    case sym("rbit"):
    case sym("rev"):
    case sym("rev32"):
    case sym("ror-i32"):
    case sym("ror-i64"):
    {
      return al_equal(nth(2n, mid), r);
    }
    case sym("madd"):
    case sym("msub"):
    {
      return (al_equal(nth(2n, mid), r) || (al_equal(nth(3n, mid), r) || al_equal(nth(4n, mid), r)));
    }
    default:
    {
      return (al_equal(nth(2n, mid), r) || al_equal(nth(3n, mid), r));
    }
  }
}

/** A pure register instruction can cross a load/store only if it preserves the base and transferred value. */
// local
function xaBeA64PeepMemCrossP(mem: unknown, mid: unknown): unknown {
  const d = head(tail(mid));
  const r = nth(2n, mem);
  return (
    al_bool((!(al_equal(d, nth(3n, mem))))) &&
    (
      al_bool((!(al_eq(head(mem), sym("x"))))) ||
      (
        al_bool((!(al_equal(d, r)))) &&
        (al_bool((!(al_truthy(nth(1n, mem))))) || al_bool((!(al_truthy(xaBeA64PeepMidReadsP(mid, r))))))
      )
    )
  );
}

/** Describe an `x29`-based private frame load/store as `(is-ld off width r1 r2 rcls)`, or nil for other ops. */
// local
function xaBeA64PeepFpMidInfo(ins: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case sym("ldr-x"):
    case sym("ldur-x"):
    {
      if (al_equal(nth(2n, ins), 29n)) {
        return [true, nth(3n, ins), 8n, nth(1n, ins), -1n, sym("x")];
      } else {
        return null;
      }
    }
    case sym("str-x"):
    case sym("stur-x"):
    {
      if (al_equal(nth(2n, ins), 29n)) {
        return [null, nth(3n, ins), 8n, nth(1n, ins), -1n, sym("x")];
      } else {
        return null;
      }
    }
    case sym("ldr-w"):
    case sym("ldur-w"):
    case sym("ldrsw-x"):
    case sym("ldursw-x"):
    {
      if (al_equal(nth(2n, ins), 29n)) {
        return [true, nth(3n, ins), 4n, nth(1n, ins), -1n, sym("x")];
      } else {
        return null;
      }
    }
    case sym("str-w"):
    case sym("stur-w"):
    {
      if (al_equal(nth(2n, ins), 29n)) {
        return [null, nth(3n, ins), 4n, nth(1n, ins), -1n, sym("x")];
      } else {
        return null;
      }
    }
    case sym("ldr-h"):
    case sym("ldur-h"):
    case sym("ldrsh-x"):
    case sym("ldursh-x"):
    {
      if (al_equal(nth(2n, ins), 29n)) {
        return [true, nth(3n, ins), 2n, nth(1n, ins), -1n, sym("x")];
      } else {
        return null;
      }
    }
    case sym("str-h"):
    case sym("stur-h"):
    {
      if (al_equal(nth(2n, ins), 29n)) {
        return [null, nth(3n, ins), 2n, nth(1n, ins), -1n, sym("x")];
      } else {
        return null;
      }
    }
    case sym("ldr-b"):
    case sym("ldur-b"):
    case sym("ldrsb-x"):
    case sym("ldursb-x"):
    {
      if (al_equal(nth(2n, ins), 29n)) {
        return [true, nth(3n, ins), 1n, nth(1n, ins), -1n, sym("x")];
      } else {
        return null;
      }
    }
    case sym("str-b"):
    case sym("stur-b"):
    {
      if (al_equal(nth(2n, ins), 29n)) {
        return [null, nth(3n, ins), 1n, nth(1n, ins), -1n, sym("x")];
      } else {
        return null;
      }
    }
    case sym("ldr-d"):
    case sym("ldur-d"):
    {
      if (al_equal(nth(2n, ins), 29n)) {
        return [true, nth(3n, ins), 8n, nth(1n, ins), -1n, sym("f")];
      } else {
        return null;
      }
    }
    case sym("str-d"):
    case sym("stur-d"):
    {
      if (al_equal(nth(2n, ins), 29n)) {
        return [null, nth(3n, ins), 8n, nth(1n, ins), -1n, sym("f")];
      } else {
        return null;
      }
    }
    case sym("ldr-s"):
    case sym("ldur-s"):
    {
      if (al_equal(nth(2n, ins), 29n)) {
        return [true, nth(3n, ins), 4n, nth(1n, ins), -1n, sym("f")];
      } else {
        return null;
      }
    }
    case sym("str-s"):
    case sym("stur-s"):
    {
      if (al_equal(nth(2n, ins), 29n)) {
        return [null, nth(3n, ins), 4n, nth(1n, ins), -1n, sym("f")];
      } else {
        return null;
      }
    }
    case sym("ldr-q"):
    case sym("ldur-q"):
    {
      if (al_equal(nth(2n, ins), 29n)) {
        return [true, nth(3n, ins), 16n, nth(1n, ins), -1n, sym("f")];
      } else {
        return null;
      }
    }
    case sym("str-q"):
    case sym("stur-q"):
    {
      if (al_equal(nth(2n, ins), 29n)) {
        return [null, nth(3n, ins), 16n, nth(1n, ins), -1n, sym("f")];
      } else {
        return null;
      }
    }
    case sym("ldp-off"):
    {
      if (al_equal(nth(3n, ins), 29n)) {
        return [true, al_wrap((nth(4n, ins) * 8n)), 16n, nth(1n, ins), nth(2n, ins), sym("x")];
      } else {
        return null;
      }
    }
    case sym("stp-off"):
    {
      if (al_equal(nth(3n, ins), 29n)) {
        return [null, al_wrap((nth(4n, ins) * 8n)), 16n, nth(1n, ins), nth(2n, ins), sym("x")];
      } else {
        return null;
      }
    }
    case sym("ldp-d-off"):
    {
      if (al_equal(nth(3n, ins), 29n)) {
        return [true, al_wrap((nth(4n, ins) * 8n)), 16n, nth(1n, ins), nth(2n, ins), sym("f")];
      } else {
        return null;
      }
    }
    case sym("stp-d-off"):
    {
      if (al_equal(nth(3n, ins), 29n)) {
        return [null, al_wrap((nth(4n, ins) * 8n)), 16n, nth(1n, ins), nth(2n, ins), sym("f")];
      } else {
        return null;
      }
    }
    case sym("ldp-q-off"):
    {
      if (al_equal(nth(3n, ins), 29n)) {
        return [true, al_wrap((nth(4n, ins) * 16n)), 32n, nth(1n, ins), nth(2n, ins), sym("f")];
      } else {
        return null;
      }
    }
    case sym("stp-q-off"):
    {
      if (al_equal(nth(3n, ins), 29n)) {
        return [null, al_wrap((nth(4n, ins) * 16n)), 32n, nth(1n, ins), nth(2n, ins), sym("f")];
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

/** True when `mid` is safe to slide across a load/store in `mem` (either a pure reg op or a strictly disjoint `[x29]` access). */
// local
function xaBeA64PeepMidCanCrossP(mem: unknown, mid: unknown): unknown {
  if (al_truthy(xaBeA64PeepPureRegMidP(mid))) {
    return xaBeA64PeepMemCrossP(mem, mid);
  } else if ((nth(3n, mem) === 29n)) {
    const fi = xaBeA64PeepFpMidInfo(mid);
    if ((fi === null)) {
      return null;
    } else {
      const o0 = nth(4n, mem);
      const sz0 = nth(5n, mem);
      const mld = nth(0n, fi);
      const mo = nth(1n, fi);
      const mw = nth(2n, fi);
      const mr1 = nth(3n, fi);
      const mr2 = nth(4n, fi);
      const mk = nth(5n, fi);
      const k0 = (al_eq(nth(0n, mem), sym("x")) ? sym("x") : sym("f"));
      const ld0 = nth(1n, mem);
      const rt0 = nth(2n, mem);
      return (
        ((al_wrap((o0 + sz0)) <= mo) || (al_wrap((mo + mw)) <= o0))
          ? (
            ((!al_truthy(ld0)) || (!(al_eq(k0, sym("x")))) || (!(rt0 === 29n)))
              ? (
                ((!al_truthy(mld)) || (!(al_eq(mk, sym("x")))) || ((!(mr1 === 29n)) && (!(mr2 === 29n))))
                  ? (
                    (!(al_eq(k0, mk)))
                      ? true
                      : (
                        al_truthy(ld0)
                          ? (al_bool((!(rt0 === mr1))) && al_bool((!(rt0 === mr2))))
                          : (al_bool((!al_truthy(mld))) || (al_bool((!(rt0 === mr1))) && al_bool((!(rt0 === mr2)))))
                      )
                  )
                  : null
              )
              : null
          )
          : null
      );
    }
  } else {
    return null;
  }
}

/** True when `mid` can potentially be crossed by `m0` (pure GPR op or disjoint `[x29]` access when `m0` is `[x29]`). */
// local
function xaBeA64PeepMidCandP(m0: unknown, mid: unknown): unknown {
  return al_or(
    xaBeA64PeepPureRegMidP(mid),
    () => (al_bool((nth(3n, m0) === 29n)) && al_bool((!(xaBeA64PeepFpMidInfo(mid) === null))))
  );
}

/** Pair across one middle instruction, sinking the first op if possible. Return (suffix . replacement). */
// local
function xaBeA64PeepPairOverOne(i0: unknown, m0: unknown, r1: unknown): unknown {
  const mid = head(r1);
  const i2 = head(tail(r1));
  const p = xaBeA64PeepTryPairLdst(i0, i2);
  if ((p === null)) {
    return null;
  } else if (al_truthy(xaBeA64PeepMidCanCrossP(m0, mid))) {
    return cons(tail(tail(r1)), [mid, p]);
  } else if (al_truthy(xaBeA64PeepMidCanCrossP(xaBeA64PeepMemInfo(i2), mid))) {
    return cons(tail(tail(r1)), [p, mid]);
  } else {
    return null;
  }
}

/** Pair across two middle instructions without swapping the two middle instructions. */
// local
function xaBeA64PeepPairOverTwo(i0: unknown, m0: unknown, mid0: unknown, r2: unknown): unknown {
  const mid1 = head(r2);
  const i3 = head(tail(r2));
  const p = xaBeA64PeepTryPairLdst(i0, i3);
  if ((p === null)) {
    return null;
  } else {
    const sink0 = xaBeA64PeepMidCanCrossP(m0, mid0);
    const m3 = xaBeA64PeepMemInfo(i3);
    if ((al_truthy(sink0) && al_truthy(xaBeA64PeepMidCanCrossP(m0, mid1)))) {
      return cons(tail(tail(r2)), [mid0, mid1, p]);
    } else if ((al_truthy(sink0) && al_truthy(xaBeA64PeepMidCanCrossP(m3, mid1)))) {
      return cons(tail(tail(r2)), [mid0, p, mid1]);
    } else if ((al_truthy(xaBeA64PeepMidCanCrossP(m3, mid0)) && al_truthy(xaBeA64PeepMidCanCrossP(m3, mid1)))) {
      return cons(tail(tail(r2)), [p, mid0, mid1]);
    } else {
      return null;
    }
  }
}

/** Pair across three middle instructions without reordering the middle instructions. */
// local
function xaBeA64PeepPairOverThree(i0: unknown, m0: unknown, mid0: unknown, mid1: unknown, r3: unknown): unknown {
  const mid2 = head(r3);
  const i4 = head(tail(r3));
  const p = xaBeA64PeepTryPairLdst(i0, i4);
  if ((p === null)) {
    return null;
  } else {
    const s0 = xaBeA64PeepMidCanCrossP(m0, mid0);
    const s1 = (al_truthy(s0) ? xaBeA64PeepMidCanCrossP(m0, mid1) : null);
    const s2 = (al_truthy(s1) ? xaBeA64PeepMidCanCrossP(m0, mid2) : null);
    const m4 = xaBeA64PeepMemInfo(i4);
    const h2 = xaBeA64PeepMidCanCrossP(m4, mid2);
    const h1 = (al_truthy(h2) ? xaBeA64PeepMidCanCrossP(m4, mid1) : null);
    const h0 = (al_truthy(h1) ? xaBeA64PeepMidCanCrossP(m4, mid0) : null);
    if (al_truthy(s2)) {
      return cons(tail(tail(r3)), [mid0, mid1, mid2, p]);
    } else if ((al_truthy(s1) && al_truthy(h2))) {
      return cons(tail(tail(r3)), [mid0, mid1, p, mid2]);
    } else if ((al_truthy(s0) && al_truthy(h1))) {
      return cons(tail(tail(r3)), [mid0, p, mid1, mid2]);
    } else if (al_truthy(h0)) {
      return cons(tail(tail(r3)), [p, mid0, mid1, mid2]);
    } else {
      return null;
    }
  }
}

/**
 * Detect a 4-instruction `x16`/`x17` 16-byte copy between disjoint `x28`/`x29` bases (`ldr/ldur t; str/stur t` x2)
 * and fuse it into `ldp-off` + `stp-off` (adjacent sources) or `ld; ld; stp-off` (non-adjacent `x29` sources) when
 * both `x16` and `x17` are proven dead in the suffix and `[x28 + < 232]` control slots are never paired.
 */
// local
function xaBeA64PeepPairCopy16(xs: unknown, x16Ok: unknown, x17Ok: unknown): unknown {
  if ((!(pairp(xs) && pairp(tail(xs)) && pairp(tail(tail(xs))) && pairp(tail(tail(tail(xs))))))) {
    return null;
  } else {
    const i0 = nth(0n, xs);
    const i1 = nth(1n, xs);
    const i2 = nth(2n, xs);
    const i3 = nth(3n, xs);
    const m0 = xaBeA64PeepMemInfo(i0);
    const m1 = xaBeA64PeepMemInfo(i1);
    const m2 = xaBeA64PeepMemInfo(i2);
    const m3 = xaBeA64PeepMemInfo(i3);
    const treg = ((!(m0 === null)) ? nth(2n, m0) : -1n);
    const otreg = ((treg === 16n) ? 17n : 16n);
    const otOk = ((otreg === 17n) ? x17Ok : x16Ok);
    if ((al_truthy(otOk) &&
      ((treg === 16n) || (treg === 17n)) &&
      (!(m0 === null)) &&
      (!(m1 === null)) &&
      (!(m2 === null)) &&
      (!(m3 === null)) &&
      al_eq(nth(0n, m0), sym("x")) &&
      al_truthy(nth(1n, m0)) &&
      (nth(2n, m0) === treg) &&
      al_eq(nth(0n, m1), sym("x")) &&
      (!(al_truthy(nth(1n, m1)))) &&
      (nth(2n, m1) === treg) &&
      al_eq(nth(0n, m2), sym("x")) &&
      al_truthy(nth(1n, m2)) &&
      (nth(2n, m2) === treg) &&
      al_eq(nth(0n, m3), sym("x")) &&
      (!(al_truthy(nth(1n, m3)))) &&
      (nth(2n, m3) === treg) &&
      (nth(3n, m0) === nth(3n, m2)) &&
      (nth(3n, m1) === nth(3n, m3)) &&
      (((nth(3n, m0) === 28n) && (nth(3n, m1) === 29n)) ||
        ((nth(3n, m0) === 29n) && (nth(3n, m1) === 28n)) ||
        ((nth(3n, m0) === 29n) &&
          (nth(3n, m1) === 29n) &&
          al_truthy((() => {
            const s0 = nth(4n, m0);
            const s1 = nth(4n, m2);
            const d0 = nth(4n, m1);
            const d1 = nth(4n, m3);
            return (
              (al_bool((al_wrap((s0 + 8n)) <= d0)) || al_bool((al_wrap((d0 + 8n)) <= s0))) &&
              (
                (al_bool((al_wrap((s0 + 8n)) <= d1)) || al_bool((al_wrap((d1 + 8n)) <= s0))) &&
                (
                  (al_bool((al_wrap((s1 + 8n)) <= d0)) || al_bool((al_wrap((d0 + 8n)) <= s1))) &&
                  (al_bool((al_wrap((s1 + 8n)) <= d1)) || al_bool((al_wrap((d1 + 8n)) <= s1)))
                )
              )
            );
          })()))))) {
      const s0 = nth(4n, m0);
      const s1 = nth(4n, m2);
      const d0 = nth(4n, m1);
      const d1 = nth(4n, m3);
      const sfwd = al_bool((s1 === al_wrap((s0 + 8n))));
      const srev = (al_bool((!al_truthy(sfwd))) && al_bool((s0 === al_wrap((s1 + 8n)))));
      const dfwd = al_bool((d1 === al_wrap((d0 + 8n))));
      const drev = (al_bool((!al_truthy(dfwd))) && al_bool((d0 === al_wrap((d1 + 8n)))));
      const tail_2 = tail(tail(tail(tail(xs))));
      if (((al_truthy(dfwd) || al_truthy(drev)) &&
        al_truthy(xaBeA64PeepGprDeadInP(tail_2, 16n, 8n)) &&
        al_truthy(xaBeA64PeepGprDeadInP(tail_2, 17n, 8n)))) {
        const dlo = (al_truthy(dfwd) ? d0 : d1);
        const dq = ((al_mod(dlo, 8n) === 0n) ? al_div(dlo, 8n) : 999n);
        const dqOk = (
          al_bool((dq >= -64n)) &&
          (
            al_bool((dq <= 63n)) &&
            (
              (al_bool((!(nth(3n, m1) === 28n))) || al_bool((dlo >= 232n))) &&
              al_bool((!((nth(3n, m1) === 29n) && (dlo >= -16n) && (dlo <= 8n))))
            )
          )
        );
        if ((!al_truthy(dqOk))) {
          return null;
        } else if ((al_truthy(sfwd) || al_truthy(srev))) {
          const slo = (al_truthy(sfwd) ? s0 : s1);
          const sq = ((al_mod(slo, 8n) === 0n) ? al_div(slo, 8n) : 999n);
          if (((sq >= -64n) && (sq <= 63n))) {
            const lr0 = (al_truthy(sfwd) ? 16n : 17n);
            const lr1 = (al_truthy(sfwd) ? 17n : 16n);
            const sr0 = (al_truthy(dfwd) ? 16n : 17n);
            const sr1 = (al_truthy(dfwd) ? 17n : 16n);
            return cons(
              tail_2,
              [[sym("ldp-off"), lr0, lr1, nth(3n, m0), sq], [sym("stp-off"), sr0, sr1, nth(3n, m1), dq]]
            );
          } else {
            return null;
          }
        } else if (((nth(3n, m0) === 29n) && (nth(3n, m1) === 29n))) {
          const sr0 = (al_truthy(dfwd) ? treg : otreg);
          const sr1 = (al_truthy(dfwd) ? otreg : treg);
          const ld1 = [head(i2), otreg, 29n, s1];
          return cons(tail_2, [i0, ld1, [sym("stp-off"), sr0, sr1, 29n, dq]]);
        } else {
          return null;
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
 * Pair `(movz/movn 16 c0 hw0); (str/stur 16 b o0); (movz/movn 16 c1 hw1); (str/stur 16 b o1)` into 2 or 3 insns
 * using `stp-off`, preserving `x16 = c1` and refusing `[x28 + < 232]` TC control slots and `[x29 - 8]` GC headers.
 */
// local
function xaBeA64PeepPairSt2imm(xs: unknown, x17Ok: unknown): unknown {
  if ((!(pairp(xs) && pairp(tail(xs)) && pairp(tail(tail(xs))) && pairp(tail(tail(tail(xs))))))) {
    return null;
  } else {
    const i0 = nth(0n, xs);
    const i1 = nth(1n, xs);
    const i2 = nth(2n, xs);
    const i3 = nth(3n, xs);
    const op0 = head(i0);
    const op2 = head(i2);
    if (((al_eq(op0, sym("movz")) || al_eq(op0, sym("movn"))) &&
      al_equal(nth(1n, i0), 16n) &&
      (al_eq(op2, sym("movz")) || al_eq(op2, sym("movn"))) &&
      al_equal(nth(1n, i2), 16n) &&
      (al_eq(head(i1), sym("str-x")) || al_eq(head(i1), sym("stur-x"))) &&
      al_equal(nth(1n, i1), 16n) &&
      (al_eq(head(i3), sym("str-x")) || al_eq(head(i3), sym("stur-x"))) &&
      al_equal(nth(1n, i3), 16n))) {
      const b = nth(2n, i1);
      const o0 = nth(3n, i1);
      const o1 = nth(3n, i3);
      const fwd = al_bool((o1 === al_wrap((o0 + 8n))));
      const rev = (al_bool((!al_truthy(fwd))) && al_bool((o0 === al_wrap((o1 + 8n)))));
      const lo = (al_truthy(fwd) ? o0 : o1);
      const q = (((al_truthy(fwd) || al_truthy(rev)) && (al_mod(lo, 8n) === 0n)) ? al_div(lo, 8n) : 999n);
      const tail_2 = tail(tail(tail(tail(xs))));
      if (((b === nth(2n, i3)) &&
        (b < 31n) &&
        (!(b === 16n)) &&
        (!(b === 17n)) &&
        (al_truthy(fwd) || al_truthy(rev)) &&
        (q >= -64n) &&
        (q <= 63n) &&
        ((!(b === 28n)) || (lo >= 232n)) &&
        (!((b === 29n) && (lo >= -16n) && (lo <= 8n))))) {
        if (al_equal(i0, i2)) {
          return cons(tail_2, [i0, [sym("stp-off"), 16n, 16n, b, q]]);
        } else if ((al_truthy(x17Ok) && al_truthy(xaBeA64PeepGprDeadInP(tail_2, 17n, 8n)))) {
          const rlo = (al_truthy(fwd) ? 17n : 16n);
          const rhi = (al_truthy(fwd) ? 16n : 17n);
          return cons(tail_2, [[op0, 17n, nth(2n, i0), nth(3n, i0)], i2, [sym("stp-off"), rlo, rhi, b, q]]);
        } else {
          return null;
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
 * Prefer the nearest pair; never cross a label, branch, flag op, or potentially aliasing memory access.
 * When `fp-only` is true (functions with volatile ops), pair only `x29` frame accesses so MMIO ops never merge.
 */
// local
function xaBeA64PeepPairAt(xs: unknown, fpOnly: unknown, x16Ok: unknown, x17Ok: unknown): unknown {
  const i0 = head(xs);
  const st2 = (al_truthy(fpOnly) ? null : xaBeA64PeepPairSt2imm(xs, x17Ok));
  if ((!(st2 === null))) {
    return st2;
  } else {
    const m0 = xaBeA64PeepMemInfo(i0);
    const r1 = tail(xs);
    if (((m0 === null) || (r1 === null) || (al_truthy(fpOnly) && (!(nth(3n, m0) === 29n))))) {
      return null;
    } else {
      const i1 = head(r1);
      const r2 = tail(r1);
      const p = xaBeA64PeepTryPairLdst(i0, i1);
      if (al_truthy(p)) {
        return cons(r2, [p]);
      } else if (((!al_truthy(fpOnly)) && al_truthy(xaBeA64PeepPairCopy16(xs, x16Ok, x17Ok)))) {
        return xaBeA64PeepPairCopy16(xs, x16Ok, x17Ok);
      } else if (((!al_truthy(fpOnly)) && al_truthy(xaBeA64PairGap1Store(xs, x17Ok)))) {
        return xaBeA64PairGap1Store(xs, x17Ok);
      } else if ((pairp(r2) && al_truthy(xaBeA64PeepMidCandP(m0, i1)))) {
        return al_or(
          xaBeA64PeepPairOverOne(i0, m0, r1),
          () => (
            pairp(tail(r2))
              ? (
                al_truthy(xaBeA64PeepMidCandP(m0, head(r2)))
                  ? al_or(
                    xaBeA64PeepPairOverTwo(i0, m0, i1, r2),
                    () => (
                      pairp(tail(tail(r2)))
                        ? (
                          al_truthy(xaBeA64PeepMidCandP(m0, head(tail(r2))))
                            ? xaBeA64PeepPairOverThree(i0, m0, i1, head(r2), tail(r2))
                            : null
                        )
                        : null
                    )
                  )
                  : null
              )
              : null
          )
        );
      } else {
        return null;
      }
    }
  }
}

/** Scan for the first pair so pair-free functions can retain their original list. */
// local
function xaBeA64PeepHasPairP(xs: unknown, fpOnly: unknown, x16Ok: unknown, x17Ok: unknown): unknown {
  return (
    pairp(xs)
      ? (
        pairp(tail(xs))
          ? al_or(
            xaBeA64PeepPairAt(xs, fpOnly, x16Ok, x17Ok),
            () => xaBeA64PeepHasPairP(tail(xs), fpOnly, x16Ok, x17Ok)
          )
          : null
      )
      : null
  );
}

/** True when `xs` holds any register-offset 128-bit NEON load or store (`ldr-rq` / `str-rq`). */
// local
function xaBeA64PeepHasRqP(xs: unknown): unknown {
  return (
    pairp(xs)
      ? (
        al_eq(head(head(xs)), sym("ldr-rq"))
          ? true
          : (al_eq(head(head(xs)), sym("str-rq")) ? true : xaBeA64PeepHasRqP(tail(xs)))
      )
      : null
  );
}

/** Remove all entries of `add16-m` whose key or value equals overwritten GPR `r`. */
// local
function xaBeA64PeepA16Kill(ks: unknown, r: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else if ((al_equal(head(ks), r) || al_equal((m.get(head(ks)) ?? null), r))) {
    return xaBeA64PeepA16Kill(tail(ks), r, mapDel(m, head(ks)));
  } else {
    return xaBeA64PeepA16Kill(tail(ks), r, m);
  }
}

/** Advance the per-block `rd -> rn` (`rd == rn + 16`) map across one instruction `ins`. */
// local
function xaBeA64PeepA16Step(ins: unknown, m: unknown): unknown {
  const op = head(ins);
  if ((al_eq(op, sym("add-i")) && al_equal(nth(3n, ins), 16n))) {
    const rd = nth(1n, ins);
    const rn = nth(2n, ins);
    const m1 = xaBeA64PeepA16Kill(mapKeys(m), rd, m);
    if (((rd < 28n) &&
      (rn < 28n) &&
      (!(rd === rn)) &&
      (!(rd === 16n)) &&
      (!(rn === 16n)) &&
      (!(rd === 17n)) &&
      (!(rn === 17n)))) {
      return mapPut(m1, rd, rn);
    } else {
      return m1;
    }
  } else if (al_truthy(xaBeA64PeepSingleGprDefP(op))) {
    return xaBeA64PeepA16Kill(mapKeys(m), nth(1n, ins), m);
  } else if (al_eq(op, sym("ldp-off"))) {
    const m1 = xaBeA64PeepA16Kill(mapKeys(m), nth(1n, ins), m);
    return xaBeA64PeepA16Kill(mapKeys(m1), nth(2n, ins), m1);
  } else if (al_eq(op, sym("ldp-post"))) {
    const m1 = xaBeA64PeepA16Kill(mapKeys(m), nth(1n, ins), m);
    const m2 = xaBeA64PeepA16Kill(mapKeys(m1), nth(2n, ins), m1);
    return xaBeA64PeepA16Kill(mapKeys(m2), nth(3n, ins), m2);
  } else if (al_eq(op, sym("stp-pre"))) {
    return xaBeA64PeepA16Kill(mapKeys(m), nth(3n, ins), m);
  } else if (al_truthy((() => {
    switch (op) {
      case sym("ldr-d"):
      case sym("ldur-d"):
      case sym("ldr-s"):
      case sym("ldur-s"):
      case sym("ldr-q"):
      case sym("ldur-q"):
      case sym("ldr-rd"):
      case sym("ldr-rs"):
      case sym("ldr-rq"):
      case sym("ldp-d-off"):
      case sym("ldp-q-off"):
      case sym("str-x"):
      case sym("stur-x"):
      case sym("str-w"):
      case sym("stur-w"):
      case sym("str-h"):
      case sym("stur-h"):
      case sym("str-b"):
      case sym("stur-b"):
      case sym("str-d"):
      case sym("stur-d"):
      case sym("str-s"):
      case sym("stur-s"):
      case sym("str-q"):
      case sym("stur-q"):
      case sym("str-rx"):
      case sym("str-rw"):
      case sym("str-rh"):
      case sym("str-rb"):
      case sym("str-rd"):
      case sym("str-rs"):
      case sym("str-rq"):
      case sym("stp-off"):
      case sym("stp-d-off"):
      case sym("stp-q-off"):
      case sym("v-add"):
      case sym("v-sub"):
      case sym("v-mul"):
      case sym("v-mla"):
      case sym("v-smin"):
      case sym("v-smax"):
      case sym("v-cmeq"):
      case sym("v-cmgt"):
      case sym("v-fadd"):
      case sym("v-fsub"):
      case sym("v-fmul"):
      case sym("v-fdiv"):
      case sym("v-fsqrt"):
      case sym("v-fmla"):
      case sym("v-fmls"):
      case sym("v-fcmeq"):
      case sym("v-fcmgt"):
      case sym("v-orr"):
      case sym("v-and"):
      case sym("v-eor"):
      case sym("v-bsl"):
      case sym("v-mov"):
      case sym("v-movi0"):
      case sym("v-dup-elt"):
      case sym("v-dup-gpr"):
      case sym("v-dup-s"):
      case sym("v-dup-d"):
      case sym("v-fcvtl"):
      case sym("v-fcvtl2"):
      case sym("v-sxtl"):
      case sym("v-ushr"):
      case sym("v-usra"):
      case sym("v-addv"):
      case sym("v-sminv"):
      case sym("v-smaxv"):
      case sym("v-addp-d"):
      case sym("v-faddp-d"):
      case sym("fadd-d"):
      case sym("fsub-d"):
      case sym("fmul-d"):
      case sym("fdiv-d"):
      case sym("fsqrt-d"):
      case sym("frintm-d"):
      case sym("frintp-d"):
      case sym("frintz-d"):
      case sym("fadd-s"):
      case sym("fsub-s"):
      case sym("fmul-s"):
      case sym("fdiv-s"):
      case sym("fsqrt-s"):
      case sym("fmov-dd"):
      case sym("fmov-ss"):
      case sym("fcvt-ds"):
      case sym("fcvt-sd"):
      case sym("cmp-r"):
      case sym("cmp-i"):
      case sym("cmn-i"):
      case sym("cmp-i12"):
      case sym("cmn-i12"):
      case sym("tst-r"):
      case sym("tst-bm"):
      case sym("fcmp-d"):
      case sym("fcmp-s"):
      {
        return true;
      }
      default:
      {
        return null;
      }
    }
  })())) {
    return m;
  } else {
    return new Map();
  }
}

/** Pair adjacent `ldr-rq`/`str-rq` at `[rn, rm0]` and `[rn, rm0 + 16]` into `add-r x16, rn, rm0` + `ldp-q-off`/`stp-q-off`. */
// local
function xaBeA64PeepTryPairRq(i0: unknown, i1: unknown, a16: unknown): unknown {
  const op0 = head(i0);
  const op1 = head(i1);
  if ((!(al_eq(op0, op1) &&
    (al_eq(op0, sym("ldr-rq")) || al_eq(op0, sym("str-rq"))) &&
    (nth(4n, i0) === 0n) &&
    (nth(4n, i1) === 0n)))) {
    return null;
  } else {
    const ldP = al_eq(op0, sym("ldr-rq"));
    const rt0 = nth(1n, i0);
    const rn0 = nth(2n, i0);
    const rm0 = nth(3n, i0);
    const rt1 = nth(1n, i1);
    const rn1 = nth(2n, i1);
    const rm1 = nth(3n, i1);
    const fwd = (al_bool(a16.has(rm1)) && al_equal((a16.get(rm1) ?? null), rm0));
    const rev = (al_bool((!al_truthy(fwd))) && (al_bool(a16.has(rm0)) && al_equal((a16.get(rm0) ?? null), rm1)));
    const boff = (al_truthy(fwd) ? rm0 : rm1);
    const rlo = (al_truthy(fwd) ? rt0 : rt1);
    const rhi = (al_truthy(fwd) ? rt1 : rt0);
    if (((al_truthy(fwd) || al_truthy(rev)) &&
      (rn0 === rn1) &&
      (rn0 < 28n) &&
      (!(rn0 === 16n)) &&
      (!(rn0 === 17n)) &&
      (boff < 28n) &&
      (!(boff === 16n)) &&
      (!(boff === 17n)) &&
      ((!al_truthy(ldP)) || (!(rt0 === rt1))))) {
      return [
        [sym("add-r"), 16n, rn0, boff],
        [(al_truthy(ldP) ? sym("ldp-q-off") : sym("stp-q-off")), rlo, rhi, 16n, 0n]
      ];
    } else {
      return null;
    }
  }
}

/**
 * Linear peephole loop pairing contiguous `ldr-rq`/`str-rq` pairs via `a16` (`rd -> rn` for `rd = rn + 16`),
 * only when scratch `x16` is proven dead in the suffix (never clobbering live `x16`).
 */
// local
function xaBeA64PeepPairRqLoop(xs: unknown, a16: unknown, x16Ok: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const i0 = head(xs);
    const r1 = tail(xs);
    const tail_2 = (pairp(r1) ? tail(r1) : null);
    const pr = (
      (pairp(r1) &&
        (al_truthy(xaBeA64PeepGprDeadInP(tail_2, 16n, 16n)) ||
          al_truthy(xaBeA64PeepX16DeadTailP(tail_2, x16Ok, 16n))))
        ? xaBeA64PeepTryPairRq(i0, head(r1), a16)
        : null
    );
    if ((!(pr === null))) {
      return xaBeA64PeepPairRqLoop(tail_2, a16, x16Ok, xaRevPrepend(pr, acc));
    } else {
      return xaBeA64PeepPairRqLoop(r1, xaBeA64PeepA16Step(i0, a16), x16Ok, cons(i0, acc));
    }
  }
}

/** True when `ins` is safe to cross while scanning straight-line prologue stores for a dead-init `[x29, off]` overwrite. */
// local
function xaBeA64PeepFpinitCrossP(ins: unknown, off: unknown): unknown {
  const op = head(ins);
  if ((al_eq(op, sym("lbl")) ||
    al_eq(op, sym("b")) ||
    al_eq(op, sym("b-far")) ||
    al_eq(op, sym("bcond")) ||
    al_eq(op, sym("bcond-far")) ||
    al_eq(op, sym("cbz")) ||
    al_eq(op, sym("cbnz")) ||
    al_eq(op, sym("cbz-far")) ||
    al_eq(op, sym("cbnz-far")) ||
    al_eq(op, sym("tbz")) ||
    al_eq(op, sym("tbnz")) ||
    al_eq(op, sym("tbz-far")) ||
    al_eq(op, sym("tbnz-far")) ||
    al_eq(op, sym("bl")) ||
    al_eq(op, sym("blr")) ||
    al_eq(op, sym("br")) ||
    al_eq(op, sym("ret")) ||
    al_eq(op, sym("brk")) ||
    al_eq(op, sym("svc")))) {
    return null;
  } else if (al_eq(op, sym("stp-off"))) {
    return (
      (nth(3n, ins) === 29n)
        ? (() => {
          const o = al_wrap((nth(4n, ins) * 8n));
          return (al_bool((al_wrap((o + 16n)) <= off)) || al_bool((al_wrap((off + 8n)) <= o)));
        })()
        : null
    );
  } else if ((al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x")))) {
    return (
      (nth(2n, ins) === 29n)
        ? (() => {
          const o = nth(3n, ins);
          return (al_bool((al_wrap((o + 8n)) <= off)) || al_bool((al_wrap((off + 8n)) <= o)));
        })()
        : null
    );
  } else if ((al_eq(op, sym("ldur-x")) || al_eq(op, sym("ldr-x")))) {
    return (
      (nth(2n, ins) === 29n)
        ? (
          (!(nth(1n, ins) === 29n))
            ? (() => {
              const o = nth(3n, ins);
              return (al_bool((al_wrap((o + 8n)) <= off)) || al_bool((al_wrap((off + 8n)) <= o)));
            })()
            : null
        )
        : null
    );
  } else if (al_eq(op, sym("ldp-off"))) {
    return (
      (nth(3n, ins) === 29n)
        ? (
          (!(nth(1n, ins) === 29n))
            ? (
              (!(nth(2n, ins) === 29n))
                ? (() => {
                  const o = al_wrap((nth(4n, ins) * 8n));
                  return (al_bool((al_wrap((o + 16n)) <= off)) || al_bool((al_wrap((off + 8n)) <= o)));
                })()
                : null
            )
            : null
        )
        : null
    );
  } else if (al_truthy(xaBeA64PeepPureRegMidP(ins))) {
    return al_bool((!(al_equal(nth(1n, ins), 29n))));
  } else {
    return null;
  }
}

/**
 * Scan up to `fuel` straight-line instructions after a prologue `stp-off` for an overwriting `stur-x`/`str-x` at `[x29, off]`
 * whose stored reg `rv` was not written along the way; returns `(rv . rest-without-store)` or nil.
 */
// local
function xaBeA64PeepFpinitFind(xs: unknown, off: unknown, fuel: unknown, writtenM: unknown, prefRev: unknown): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x"))) &&
      (nth(2n, ins) === 29n) &&
      (nth(3n, ins) === off) &&
      al_truthy((() => {
        const rv = nth(1n, ins);
        return (
          al_bool((rv >= 0n)) &&
          (al_bool((rv <= 31n)) && (al_bool((!(rv === 29n))) && al_bool((!writtenM.has(rv)))))
        );
      })()))) {
      return cons(nth(1n, ins), xaRevPrepend(prefRev, tail(xs)));
    } else if (al_truthy(xaBeA64PeepFpinitCrossP(ins, off))) {
      const wm1 = (al_eq(op, sym("ldp-off")) ? mapPut(mapPut(writtenM, nth(1n, ins), true), nth(2n, ins), true) : ((al_eq(op, sym("ldur-x")) || al_eq(op, sym("ldr-x")) || al_truthy(xaBeA64PeepSingleGprDefP(op))) ? mapPut(writtenM, nth(1n, ins), true) : writtenM));
      return xaBeA64PeepFpinitFind(tail(xs), off, al_wrap((fuel - 1n)), wm1, cons(ins, prefRev));
    } else {
      return null;
    }
  }
}

/**
 * Fold straight-line dead nil-init `stp-off` halves (`x16` at `[x29, off]`, `off < -8`) directly with a subsequent
 * `stur-x`/`str-x rv, [x29, off]`, eliminating redundant prologue argument-spill stores before the first branch/call.
 */
// local
function xaBeA64PeepFoldDeadFpInit(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((((!(acc === null)) && al_eq(op, sym("lbl"))) ||
      al_eq(op, sym("b")) ||
      al_eq(op, sym("b-far")) ||
      al_eq(op, sym("bcond")) ||
      al_eq(op, sym("bcond-far")) ||
      al_eq(op, sym("cbz")) ||
      al_eq(op, sym("cbnz")) ||
      al_eq(op, sym("cbz-far")) ||
      al_eq(op, sym("cbnz-far")) ||
      al_eq(op, sym("tbz")) ||
      al_eq(op, sym("tbnz")) ||
      al_eq(op, sym("tbz-far")) ||
      al_eq(op, sym("tbnz-far")) ||
      al_eq(op, sym("bl")) ||
      al_eq(op, sym("blr")) ||
      al_eq(op, sym("br")) ||
      al_eq(op, sym("ret")) ||
      al_eq(op, sym("brk")) ||
      al_eq(op, sym("svc")))) {
      return xaRevPrepend(acc, xs);
    } else if ((al_eq(op, sym("stp-off")) &&
      (nth(3n, ins) === 29n) &&
      ((nth(1n, ins) === 16n) || (nth(2n, ins) === 16n)))) {
      const rt1 = nth(1n, ins);
      const rt2 = nth(2n, ins);
      const q = nth(4n, ins);
      const o1 = al_wrap((q * 8n));
      const o2 = al_wrap((o1 + 8n));
      const h1 = (((rt1 === 16n) && (o1 < -8n)) ? xaBeA64PeepFpinitFind(r1, o1, 16n, new Map(), null) : null);
      const rt1n = ((h1 === null) ? rt1 : head(h1));
      const r1a = ((h1 === null) ? r1 : tail(h1));
      const h2 = (((rt2 === 16n) && (o2 < -8n)) ? xaBeA64PeepFpinitFind(r1a, o2, 16n, new Map(), null) : null);
      const rt2n = ((h2 === null) ? rt2 : head(h2));
      const r1b = ((h2 === null) ? r1a : tail(h2));
      if (((h1 === null) && (h2 === null))) {
        return xaBeA64PeepFoldDeadFpInit(r1, cons(ins, acc));
      } else {
        return xaBeA64PeepFoldDeadFpInit(r1b, cons([sym("stp-off"), rt1n, rt2n, 29n, q], acc));
      }
    } else {
      return xaBeA64PeepFoldDeadFpInit(r1, cons(ins, acc));
    }
  }
}

/**
 * True when `ins` is a pure framed-epilogue restore/teardown instruction (callee-saved GPR/FP restores,
 * `mov sp, x29`, `ldp x29, x30, [sp], #16`, or `add sp, sp, #imm`) eligible for suffix-aware tail-merging.
 */
// local
function xaBeA64PeepEpiOpP(ins: unknown): unknown {
  const op = head(ins);
  return (
    al_equal(ins, [sym("mov-rr"), 31n, 29n]) ||
    (
      al_equal(ins, [sym("ldp-post"), 29n, 30n, 31n, 2n]) ||
      (
        (
          al_eq(op, sym("ldp-off")) &&
          (
            al_bool((nth(3n, ins) === 29n)) &&
            (
              al_bool((nth(1n, ins) >= 19n)) &&
              (
                al_bool((nth(1n, ins) <= 28n)) &&
                (al_bool((nth(2n, ins) >= 19n)) && al_bool((nth(2n, ins) <= 28n)))
              )
            )
          )
        ) ||
        (
          (
            (al_eq(op, sym("ldur-x")) || al_eq(op, sym("ldr-x"))) &&
            (
              al_bool((nth(2n, ins) === 29n)) &&
              (al_bool((nth(1n, ins) >= 19n)) && al_bool((nth(1n, ins) <= 28n)))
            )
          ) ||
          (
            (
              al_eq(op, sym("ldp-d-off")) &&
              (
                al_bool((nth(3n, ins) === 29n)) &&
                (
                  al_bool((nth(1n, ins) >= 8n)) &&
                  (
                    al_bool((nth(1n, ins) <= 15n)) &&
                    (al_bool((nth(2n, ins) >= 8n)) && al_bool((nth(2n, ins) <= 15n)))
                  )
                )
              )
            ) ||
            (
              (
                (al_eq(op, sym("ldur-d")) || al_eq(op, sym("ldr-d"))) &&
                (
                  al_bool((nth(2n, ins) === 29n)) &&
                  (al_bool((nth(1n, ins) >= 8n)) && al_bool((nth(1n, ins) <= 15n)))
                )
              ) ||
              (
                al_eq(op, sym("add-i")) &&
                (al_bool((nth(1n, ins) === 31n)) && al_bool((nth(2n, ins) === 31n)))
              )
            )
          )
        )
      )
    )
  );
}

/** Extract pure framed-epilogue core immediately before `term` from reversed prefix `rev-pref`. */
// local
function xaBeA64PeepEpiTake(revPref: unknown, acc: unknown, n: unknown): unknown {
  if (((revPref === null) || (n >= 12n) || (!al_truthy(xaBeA64PeepEpiOpP(head(revPref)))))) {
    return [n, acc, revPref];
  } else {
    return xaBeA64PeepEpiTake(tail(revPref), cons(head(revPref), acc), al_wrap((n + 1n)));
  }
}

/** True when `ins` is a tail-mergeable return or external tail-call terminator. */
// local
function xaBeA64PeepEpiTermP(ins: unknown): unknown {
  const op = head(ins);
  return (
    al_eq(op, sym("ret")) ||
    (
      al_eq(op, sym("b")) &&
      (stringp(nth(1n, ins)) && al_bool((!(al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins)))))))
    )
  );
}

/** True when `lbl` names an immutable non-quote `.data` constant safe for `(adr-ldr-x 0 lbl) (ret)` tail merging (excludes `xq_`). */
// local
function xaBeA64PeepEpiConstLblP(lbl: unknown): unknown {
  return (
    stringp(lbl)
      ? (
        al_equal(lbl, "rt_val_t")
          ? true
          : (
            al_equal(lbl, "rt_val_empty_str")
              ? true
              : (
                (al_len(lbl) >= 5n)
                  ? (() => {
                    const p5 = al_sub(lbl, 0n, 5n);
                    return (al_equal(p5, "xsym_") || (al_equal(p5, "xstr_") || al_equal(p5, "xbig_")));
                  })()
                  : null
              )
          )
      )
      : null
  );
}

/** True when instruction list `xs` publishes a multi-value return count to `[x28 + 216]`. */
// local
function xaBeA64PeepHasMvStoreP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy((() => {
    const ins = head(xs);
    return (
      pairp(ins) &&
      (
        (al_eq(head(ins), sym("str-x")) || al_eq(head(ins), sym("stur-x"))) &&
        (al_equal(nth(2n, ins), 28n) && al_equal(nth(3n, ins), 216n))
      )
    );
  })())) {
    return true;
  } else {
    return xaBeA64PeepHasMvStoreP(tail(xs));
  }
}

/**
 * Collect a multi-value return publish prefix from reversed `rem` starting at `(str-x r 28 224)` (`r != 31`).
 * Returns `(cons count fwd-seq)` covering optional preceding `(movz 16 k 0) (str-x 16 28 216) (ldr-x 16 29 0)`.
 */
// local
function xaBeA64PeepEpiMvPref(rem: unknown): unknown {
  const s0 = head(rem);
  const r = nth(1n, s0);
  const r1 = tail(rem);
  const hasLdr = (
    al_equal(r, 16n) &&
    (
      pairp(r1) &&
      (
        al_equal(head(r1), [sym("ldr-x"), 16n, 29n, 0n]) ||
        al_equal(head(r1), [sym("ldur-x"), 16n, 29n, 0n])
      )
    )
  );
  const r2 = (al_truthy(hasLdr) ? tail(r1) : r1);
  const hasCnt = (
    pairp(r2) &&
    (
      al_equal(head(r2), [sym("str-x"), 16n, 28n, 216n]) ||
      al_equal(head(r2), [sym("stur-x"), 16n, 28n, 216n])
    )
  );
  const r3 = (al_truthy(hasCnt) ? tail(r2) : r2);
  const hasMov = (
    al_truthy(hasCnt)
      ? (
        pairp(r3) &&
        (
          al_eq(head(head(r3)), sym("movz")) &&
          (al_equal(nth(1n, head(r3)), 16n) && al_equal(nth(3n, head(r3)), 0n))
        )
      )
      : null
  );
  const p0 = [s0];
  const p1 = (al_truthy(hasLdr) ? cons(head(r1), p0) : p0);
  const p2 = (al_truthy(hasCnt) ? cons(head(r2), p1) : p1);
  const p3 = (al_truthy(hasMov) ? cons(head(r3), p2) : p2);
  const n = al_wrap((1n + al_wrap(((al_truthy(hasLdr) ? 1n : 0n) + al_wrap(((al_truthy(hasCnt) ? 1n : 0n) + (al_truthy(hasMov) ? 1n : 0n)))))));
  return cons(n, p3);
}

/**
 * Match a mergeable epilogue prefix immediately before `term` from reversed prefix `rev-pref`:
 * returns `(list n has-clr key)` where `key` is `(cons term core-seq)`. Multi-value publish epilogues include
 * their publish prefix in `core-seq` (whose first op is never in `epi-op-p`), keeping MV keys disjoint from SV keys.
 */
// local
function xaBeA64PeepEpiMatch(term: unknown, revPref: unknown, hasMv: unknown): unknown {
  if ((pairp(revPref) && al_equal(head(revPref), [sym("ldp-post"), 29n, 30n, 31n, 2n]))) {
    const tk = xaBeA64PeepEpiTake(revPref, null, 0n);
    const n = nth(0n, tk);
    const core = nth(1n, tk);
    const rem = nth(2n, tk);
    const hasClr = (pairp(rem) && al_equal(head(rem), [sym("str-x"), 31n, 28n, 224n]));
    const isMvPub = (
      al_truthy(hasMv)
        ? (
          pairp(rem) &&
          (
            al_eq(head(head(rem)), sym("str-x")) &&
            (
              al_equal(nth(2n, head(rem)), 28n) &&
              (al_equal(nth(3n, head(rem)), 224n) && al_bool((!(al_equal(nth(1n, head(rem)), 31n)))))
            )
          )
        )
        : null
    );
    if ((n < 2n)) {
      return null;
    } else if (al_truthy(isMvPub)) {
      const mv = xaBeA64PeepEpiMvPref(rem);
      return [al_wrap((n + head(mv))), null, cons(term, xaAppendFast(tail(mv), core))];
    } else {
      return [n, hasClr, cons(term, core)];
    }
  } else if ((al_eq(head(term), sym("ret")) &&
    pairp(revPref) &&
    al_equal(head(revPref), [sym("str-x"), 31n, 28n, 224n]) &&
    pairp(tail(revPref)) &&
    al_eq(head(head(tail(revPref))), sym("adr-ldr-x")) &&
    al_equal(nth(1n, head(tail(revPref))), 0n) &&
    al_truthy(xaBeA64PeepEpiConstLblP(nth(2n, head(tail(revPref))))))) {
    return [2n, null, [term, head(tail(revPref)), [sym("str-x"), 31n, 28n, 224n]]];
  } else if ((al_eq(head(term), sym("ret")) &&
    pairp(revPref) &&
    al_eq(head(head(revPref)), sym("adr-ldr-x")) &&
    al_equal(nth(1n, head(revPref)), 0n) &&
    al_truthy(xaBeA64PeepEpiConstLblP(nth(2n, head(revPref)))))) {
    return [1n, null, [term, head(revPref)]];
  } else {
    return null;
  }
}

/** Scan `xs` to collect existing label names, per-core `(tot . clr)` occurrence counts, and deterministic key order. */
// local
function xaBeA64PeepEpiScan(xs: unknown, revPref: unknown, lblsM: unknown, cntM: unknown, order: unknown, hasMv: unknown): unknown {
  if ((xs === null)) {
    return [lblsM, cntM, reverse(order)];
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (al_eq(op, sym("lbl"))) {
      return xaBeA64PeepEpiScan(tail(xs), null, mapPut(lblsM, nth(1n, ins), true), cntM, order, hasMv);
    } else if (al_truthy(xaBeA64PeepEpiTermP(ins))) {
      const mt = xaBeA64PeepEpiMatch(ins, revPref, hasMv);
      if ((mt === null)) {
        return xaBeA64PeepEpiScan(tail(xs), null, lblsM, cntM, order, hasMv);
      } else {
        const hasClr = nth(1n, mt);
        const key = nth(2n, mt);
        const prev = (cntM.get(key) ?? null);
        const tot = al_wrap((((prev === null) ? 0n : head(prev)) + 1n));
        const clr = al_wrap((((prev === null) ? 0n : tail(prev)) + (al_truthy(hasClr) ? 1n : 0n)));
        const ord1 = ((prev === null) ? cons(key, order) : order);
        return xaBeA64PeepEpiScan(tail(xs), null, lblsM, mapPut(cntM, key, cons(tot, clr)), ord1, hasMv);
      }
    } else {
      return xaBeA64PeepEpiScan(tail(xs), cons(ins, revPref), lblsM, cntM, order, hasMv);
    }
  }
}

/** Pick a collision-free module-unique local `.Ltm_<fn>_<n>` label name absent from `lbls-m`. */
// local
function xaBeA64PeepEpiFreshLbl(pfx: unknown, lblsM: unknown, idx: unknown): unknown {
  const cand = (pfx + al_str(idx));
  if (lblsM.has(cand)) {
    return xaBeA64PeepEpiFreshLbl(pfx, lblsM, al_wrap((idx + 1n)));
  } else {
    return cons(cand, al_wrap((idx + 1n)));
  }
}

/** Pre-assign tail-merge plans (`clr-only`, `core-only`, `one-clr`, or `dual`) for every core epilogue with `tot >= 2`. */
// local
function xaBeA64PeepEpiPlan(order: unknown, cntM: unknown, pfx: unknown, lblsM: unknown, idx: unknown, planM: unknown): unknown {
  if ((order === null)) {
    return planM;
  } else {
    const key = head(order);
    const cc = (cntM.get(key) ?? null);
    const tot = head(cc);
    const clr = tail(cc);
    if ((tot < 2n)) {
      return xaBeA64PeepEpiPlan(tail(order), cntM, pfx, lblsM, idx, planM);
    } else {
      const f0 = xaBeA64PeepEpiFreshLbl(pfx, lblsM, idx);
      const l0 = head(f0);
      const lm1 = mapPut(lblsM, l0, true);
      const idx1 = tail(f0);
      if ((clr === tot)) {
        return xaBeA64PeepEpiPlan(tail(order), cntM, pfx, lm1, idx1, mapPut(planM, key, [sym("clr-only"), l0]));
      } else if ((clr === 0n)) {
        return xaBeA64PeepEpiPlan(tail(order), cntM, pfx, lm1, idx1, mapPut(planM, key, [sym("core-only"), l0]));
      } else if ((clr === 1n)) {
        return xaBeA64PeepEpiPlan(tail(order), cntM, pfx, lm1, idx1, mapPut(planM, key, [sym("one-clr"), l0]));
      } else {
        const f1 = xaBeA64PeepEpiFreshLbl(pfx, lm1, idx1);
        const l1 = head(f1);
        return xaBeA64PeepEpiPlan(tail(order), cntM, pfx, mapPut(lm1, l1, true), tail(f1), mapPut(planM, key, [sym("dual"), l0, l1]));
      }
    }
  }
}

/** Rewrite duplicate framed/MV return & tail-call epilogues and `rt_val_t` return tails using pre-assigned `plan-m`. */
// local
function xaBeA64PeepEpiRw(xs: unknown, planM: unknown, emittedM: unknown, acc: unknown, chg: unknown, hasMv: unknown): unknown {
  if ((xs === null)) {
    return cons(chg, reverse(acc));
  } else {
    const ins = head(xs);
    if (al_truthy(xaBeA64PeepEpiTermP(ins))) {
      const mt = xaBeA64PeepEpiMatch(ins, acc, hasMv);
      const plan = ((mt === null) ? null : (planM.get(nth(2n, mt)) ?? null));
      if ((plan === null)) {
        return xaBeA64PeepEpiRw(tail(xs), planM, emittedM, cons(ins, acc), chg, hasMv);
      } else {
        const n = nth(0n, mt);
        const hasClr = nth(1n, mt);
        const key = nth(2n, mt);
        const seq = tail(key);
        const baseCore = xaObjBssDrop(acc, n);
        const baseClr = (al_truthy(hasClr) ? tail(baseCore) : baseCore);
        const pk = nth(0n, plan);
        const l0 = nth(1n, plan);
        const done = al_bool(emittedM.has(key));
        if (al_eq(pk, sym("clr-only"))) {
          if (al_truthy(done)) {
            return xaBeA64PeepEpiRw(tail(xs), planM, emittedM, cons([sym("b"), l0], baseClr), true, hasMv);
          } else {
            const acc1 = cons(ins, xaRevPrepend(seq, cons([sym("str-x"), 31n, 28n, 224n], cons([sym("lbl"), l0], baseClr))));
            return xaBeA64PeepEpiRw(tail(xs), planM, mapPut(emittedM, key, true), acc1, true, hasMv);
          }
        } else if (al_eq(pk, sym("core-only"))) {
          if (al_truthy(done)) {
            return xaBeA64PeepEpiRw(tail(xs), planM, emittedM, cons([sym("b"), l0], baseCore), true, hasMv);
          } else {
            const acc1 = cons(ins, xaRevPrepend(seq, cons([sym("lbl"), l0], baseCore)));
            return xaBeA64PeepEpiRw(tail(xs), planM, mapPut(emittedM, key, true), acc1, true, hasMv);
          }
        } else if (al_eq(pk, sym("one-clr"))) {
          if (al_truthy(hasClr)) {
            const acc1 = cons(ins, xaRevPrepend(seq, cons([sym("lbl"), l0], baseCore)));
            return xaBeA64PeepEpiRw(tail(xs), planM, emittedM, acc1, true, hasMv);
          } else {
            return xaBeA64PeepEpiRw(tail(xs), planM, emittedM, cons([sym("b"), l0], baseCore), true, hasMv);
          }
        } else {
          const l1 = nth(2n, plan);
          if ((!al_truthy(hasClr))) {
            return xaBeA64PeepEpiRw(tail(xs), planM, emittedM, cons([sym("b"), l1], baseCore), true, hasMv);
          } else if (al_truthy(done)) {
            return xaBeA64PeepEpiRw(tail(xs), planM, emittedM, cons([sym("b"), l0], baseClr), true, hasMv);
          } else {
            const acc1 = cons(
              ins,
              xaRevPrepend(
                seq,
                cons([sym("lbl"), l1], cons([sym("str-x"), 31n, 28n, 224n], cons([sym("lbl"), l0], baseClr)))
              )
            );
            return xaBeA64PeepEpiRw(tail(xs), planM, mapPut(emittedM, key, true), acc1, true, hasMv);
          }
        }
      }
    } else {
      return xaBeA64PeepEpiRw(tail(xs), planM, emittedM, cons(ins, acc), chg, hasMv);
    }
  }
}

/** Take a straight-line 2..12-insn block ending in `(ret)` (no labels, calls, branches, or directives), or nil. */
// local
function xaBeA64PeepRetblkTake(xs: unknown, acc: unknown, n: unknown): unknown {
  if (((xs === null) || (n >= 12n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (al_eq(op, sym("ret"))) {
      if ((n >= 1n)) {
        return cons(reverse(cons(ins, acc)), tail(xs));
      } else {
        return null;
      }
    } else if (al_truthy((() => {
      switch (op) {
        case sym("lbl"):
        case sym("b"):
        case sym("b-far"):
        case sym("bcond"):
        case sym("bcond-far"):
        case sym("cbz"):
        case sym("cbnz"):
        case sym("cbz-far"):
        case sym("cbnz-far"):
        case sym("tbz"):
        case sym("tbnz"):
        case sym("tbz-far"):
        case sym("tbnz-far"):
        case sym("bl"):
        case sym("blr"):
        case sym("br"):
        case sym("brk"):
        case sym("svc"):
        case sym("nop"):
        case sym("dmb-ish"):
        case sym("dmb-ishld"):
        case sym("dmb-osh"):
        case sym("dmb-oshld"):
        case sym("dsb-ish"):
        case sym("dsb-ishst"):
        case sym("dsb-sy"):
        case sym("isb"):
        case sym("wfi"):
        case sym("yield"):
        case sym("clrex"):
        case sym("align8"):
        case sym("align16"):
        case sym("align32"):
        case sym("bytes"):
        case sym("zeros"):
        case sym("u32"):
        case sym("u64"):
        case sym("u64-lbl"):
        case sym("addr"):
        case sym("air-mark"):
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })())) {
      return null;
    } else {
      return xaBeA64PeepRetblkTake(tail(xs), cons(ins, acc), al_wrap((n + 1n)));
    }
  }
}

/** Scan `xs` for identical unreachable-by-fallthrough local-labeled `ret` blocks, building `dup-m` (`L_dup -> L_first`). */
// local
function xaBeA64PeepRetblkScan(xs: unknown, deadFt: unknown, nonbrM: unknown, seenM: unknown, dupM: unknown): unknown {
  if ((xs === null)) {
    return dupM;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((al_truthy(deadFt) &&
      al_eq(op, sym("lbl")) &&
      al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins))) &&
      (!(nonbrM.has(nth(1n, ins)))))) {
      const tk = xaBeA64PeepRetblkTake(r1, null, 0n);
      if ((tk === null)) {
        return xaBeA64PeepRetblkScan(r1, null, nonbrM, seenM, dupM);
      } else {
        const l = nth(1n, ins);
        const body = head(tk);
        const first = (seenM.get(body) ?? null);
        if ((first === null)) {
          return xaBeA64PeepRetblkScan(tail(tk), true, nonbrM, mapPut(seenM, body, l), dupM);
        } else {
          return xaBeA64PeepRetblkScan(tail(tk), true, nonbrM, seenM, mapPut(dupM, l, first));
        }
      }
    } else {
      const dft1 = (
        al_eq(op, sym("b")) ||
        (
          al_eq(op, sym("b-far")) ||
          (al_eq(op, sym("ret")) || (al_eq(op, sym("brk")) || al_eq(op, sym("br"))))
        )
      );
      return xaBeA64PeepRetblkScan(r1, dft1, nonbrM, seenM, dupM);
    }
  }
}

/** Rewrite branch targets through `dup-m` and drop deduplicated unreachable `(lbl L_dup) ... (ret)` blocks. */
// local
function xaBeA64PeepRetblkRw(xs: unknown, dupM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((al_eq(op, sym("lbl")) && dupM.has(nth(1n, ins)))) {
      const tk = xaBeA64PeepRetblkTake(r1, null, 0n);
      if ((tk === null)) {
        return xaBeA64PeepRetblkRw(r1, dupM, cons(ins, acc));
      } else {
        return xaBeA64PeepRetblkRw(tail(tk), dupM, acc);
      }
    } else if ((al_eq(op, sym("b")) || al_eq(op, sym("b-far")))) {
      const hit = (dupM.get(nth(1n, ins)) ?? null);
      return xaBeA64PeepRetblkRw(r1, dupM, cons(((hit === null) ? ins : [op, hit]), acc));
    } else if ((al_eq(op, sym("bcond")) ||
      al_eq(op, sym("bcond-far")) ||
      al_eq(op, sym("cbz")) ||
      al_eq(op, sym("cbz-far")) ||
      al_eq(op, sym("cbnz")) ||
      al_eq(op, sym("cbnz-far")))) {
      const hit = (dupM.get(nth(2n, ins)) ?? null);
      return xaBeA64PeepRetblkRw(r1, dupM, cons(((hit === null) ? ins : [op, nth(1n, ins), hit]), acc));
    } else if ((al_eq(op, sym("tbz")) ||
      al_eq(op, sym("tbz-far")) ||
      al_eq(op, sym("tbnz")) ||
      al_eq(op, sym("tbnz-far")))) {
      const hit = (dupM.get(nth(3n, ins)) ?? null);
      return xaBeA64PeepRetblkRw(r1, dupM, cons(((hit === null) ? ins : [op, nth(1n, ins), nth(2n, ins), hit]), acc));
    } else {
      return xaBeA64PeepRetblkRw(r1, dupM, cons(ins, acc));
    }
  }
}

/** Deduplicate identical unreachable-by-fallthrough local-labeled `ret` blocks (preserving `bp-lbls`; zero extra dynamic insns). */
// local
function xaBeA64PeepDedupRetBlks(xs: unknown, bpLbls: unknown): unknown {
  if (((xaBeA64IrCountOpLoop(xs, sym("ret"), 0n) < 2n) || al_truthy(xaBeA64PeepHasOpP(xs, sym("br"))))) {
    return xs;
  } else {
    const nonbr0 = ((bpLbls === null) ? new Map() : bpLbls);
    const nonbrM = xaBeA64PeepTrapNonbrRefs(xs, nonbr0);
    const dupM = xaBeA64PeepRetblkScan(xs, null, nonbrM, new Map(), new Map());
    if ((al_len(dupM) === 0n)) {
      return xs;
    } else {
      return xaBeA64PeepRetblkRw(xs, dupM, null);
    }
  }
}

/**
 * Tail-merge identical framed/MV return & tail-call epilogues, `rt_val_t` return tails,
 * and identical unreachable-by-fallthrough `ret` blocks inside functions (preserving `bp-lbls`).
 */
// local
function xaBeA64PeepMergeEpiloguesBp(xs: unknown, bpLbls: unknown): unknown {
  if (((!(pairp(xs) && al_eq(head(head(xs)), sym("lbl")) && stringp(head(tail(head(xs)))))) ||
    al_truthy(xaBeA64StrPfxP(head(tail(head(xs))), "__xat_")))) {
    return xs;
  } else {
    const hasMv = xaBeA64PeepHasMvStoreP(xs);
    const sc = xaBeA64PeepEpiScan(xs, null, new Map(), new Map(), null, hasMv);
    const lblsM = nth(0n, sc);
    const cntM = nth(1n, sc);
    const order = nth(2n, sc);
    const xs1 = (
      (al_len(cntM) === 0n)
        ? xs
        : (() => {
          const pfx = (".Ltm_" + (head(tail(head(xs))) + "_"));
          const planM = xaBeA64PeepEpiPlan(order, cntM, pfx, lblsM, 0n, new Map());
          if ((al_len(planM) === 0n)) {
            return xs;
          } else {
            const rw = xaBeA64PeepEpiRw(xs, planM, new Map(), null, null, hasMv);
            if (al_truthy(head(rw))) {
              return xaBeA64PeepStripDeadBlks(xaBeA64PeepThreadJmpsBp(tail(rw), bpLbls));
            } else {
              return xs;
            }
          }
        })()
    );
    return xaBeA64PeepDedupRetBlks(xs1, bpLbls);
  }
}

/**
 * Linear post-peephole X/D/Q pairing across up to three pure-reg or disjoint `[x29]` ops (restricted to `x29` when `fp-only` is true).
 * Runs a second pass when pass 1 makes progress, folds dead prologue nil-init stores, and merges duplicate epilogues preserving `bp-lbls`.
 */
export function xaBeA64PeepPairLdstExBp(xs: unknown, acc: unknown, fpOnly: unknown, bpLbls: unknown): unknown {
  const ue = (al_truthy(fpOnly) ? 3n : xaBeA64PeepRegs1617UeLoop(xs, null, null, 0n));
  const x16Ok = al_bool(((ue & 1n) === 0n));
  const x17Ok = al_bool(((ue & 2n) === 0n));
  const xs1 = (
    ((acc === null) && (!(al_truthy(xaBeA64PeepHasPairP(xs, fpOnly, x16Ok, x17Ok)))))
      ? xs
      : xaBeA64PeepPairLdstLoop(xs, acc, fpOnly, x16Ok, x17Ok)
  );
  const xs2 = (
    ((!(al_eq(xs1, xs))) && al_truthy(xaBeA64PeepHasPairP(xs1, fpOnly, x16Ok, x17Ok)))
      ? xaBeA64PeepPairLdstLoop(xs1, null, fpOnly, x16Ok, x17Ok)
      : xs1
  );
  const xs3 = (
    ((!al_truthy(fpOnly)) && al_truthy(xaBeA64PeepHasRqP(xs2)))
      ? xaBeA64PeepPairRqLoop(xs2, new Map(), al_bool((!(al_truthy(xaBeA64PeepX16UeP(xs2, null))))), null)
      : xs2
  );
  const xs4 = (((!al_truthy(fpOnly)) && (acc === null)) ? xaBeA64PeepFoldDeadFpInit(xs3, null) : xs3);
  if (((!al_truthy(fpOnly)) && (acc === null))) {
    return xaBeA64PeepMergeEpiloguesBp(xs4, bpLbls);
  } else {
    return xs4;
  }
}

export function xaBeA64PeepPairLdstEx(xs: unknown, acc: unknown, fpOnly: unknown): unknown {
  return xaBeA64PeepPairLdstExBp(xs, acc, fpOnly, null);
}

/** Emit each replacement in order and advance past its consumed instructions. */
// local
function xaBeA64PeepPairLdstLoop(xs: unknown, acc: unknown, fpOnly: unknown, x16Ok: unknown, x17Ok: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const paired = xaBeA64PeepPairAt(xs, fpOnly, x16Ok, x17Ok);
    if ((paired === null)) {
      return xaBeA64PeepPairLdstLoop(tail(xs), cons(head(xs), acc), fpOnly, x16Ok, x17Ok);
    } else {
      return xaBeA64PeepPairLdstLoop(head(paired), xaRevPrepend(tail(paired), acc), fpOnly, x16Ok, x17Ok);
    }
  }
}

/** Return true when opcode `op` defines a single GPR in operand slot 1. */
export function xaBeA64PeepSingleGprDefP(op: unknown): unknown {
  switch (op) {
    case sym("mov-rr"):
    case sym("movz"):
    case sym("movn"):
    case sym("movk"):
    case sym("add-i"):
    case sym("add-i12"):
    case sym("sub-i"):
    case sym("sub-i12"):
    case sym("adds-i"):
    case sym("subs-i"):
    case sym("adds-i12"):
    case sym("subs-i12"):
    case sym("add-r"):
    case sym("sub-r"):
    case sym("adds-r"):
    case sym("subs-r"):
    case sym("add-r-lsl"):
    case sym("add-r-lsr"):
    case sym("add-r-asr"):
    case sym("sub-r-lsl"):
    case sym("sub-r-lsr"):
    case sym("sub-r-asr"):
    case sym("and-r"):
    case sym("bic-r"):
    case sym("orr-r"):
    case sym("eor-r"):
    case sym("orn-r"):
    case sym("and-r-lsl"):
    case sym("and-r-lsr"):
    case sym("and-r-asr"):
    case sym("orr-r-lsl"):
    case sym("orr-r-lsr"):
    case sym("orr-r-asr"):
    case sym("eor-r-lsl"):
    case sym("eor-r-lsr"):
    case sym("eor-r-asr"):
    case sym("mul"):
    case sym("smulh"):
    case sym("umulh"):
    case sym("sdiv"):
    case sym("udiv"):
    case sym("udiv32"):
    case sym("madd"):
    case sym("msub"):
    case sym("and-bm"):
    case sym("and-bm0"):
    case sym("orr-bm"):
    case sym("orr-bm0"):
    case sym("eor-bm"):
    case sym("eor-bm0"):
    case sym("lslv"):
    case sym("lsrv"):
    case sym("asrv"):
    case sym("rorv"):
    case sym("rorv32"):
    case sym("ror-i32"):
    case sym("ror-i64"):
    case sym("ubfm"):
    case sym("sbfm"):
    case sym("rbit"):
    case sym("clz"):
    case sym("rev"):
    case sym("rev32"):
    case sym("neg-r"):
    case sym("mvn-r"):
    case sym("cset"):
    case sym("csel"):
    case sym("csinc"):
    case sym("csinv"):
    case sym("csneg"):
    case sym("adr-lbl"):
    case sym("adr-lbl-add"):
    case sym("adr-ldr-x"):
    case sym("fmov-xd"):
    case sym("fmov-xs"):
    case sym("fcvtzs-xd"):
    case sym("v-umov-b"):
    case sym("v-umov-h"):
    case sym("v-umov-s"):
    case sym("v-umov-d"):
    case sym("v-smov-b"):
    case sym("v-smov-h"):
    case sym("v-smov-s"):
    case sym("ldr-x"):
    case sym("ldur-x"):
    case sym("ldr-w"):
    case sym("ldur-w"):
    case sym("ldrsw-x"):
    case sym("ldursw-x"):
    case sym("ldr-h"):
    case sym("ldur-h"):
    case sym("ldrsh-x"):
    case sym("ldursh-x"):
    case sym("ldr-b"):
    case sym("ldur-b"):
    case sym("ldrsb-x"):
    case sym("ldursb-x"):
    case sym("ldr-rx"):
    case sym("ldr-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rh"):
    case sym("ldrsh-rx"):
    case sym("ldr-rb"):
    case sym("ldrsb-rx"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Clean up fallthrough b/cond-br or cond-br-over-b at the tail of acc immediately before label lbl. */
export function xaBeA64PeepTrimAccLbl(acc: unknown, lbl: unknown): unknown {
  if ((acc === null)) {
    return acc;
  } else {
    const p0 = head(acc);
    const op0 = head(p0);
    if ((al_eq(op0, sym("b")) && al_equal(nth(1n, p0), lbl))) {
      return xaBeA64PeepTrimAccLbl(tail(acc), lbl);
    } else if (((al_eq(op0, sym("bcond")) ||
        al_eq(op0, sym("cbz")) ||
        al_eq(op0, sym("cbnz")) ||
        al_eq(op0, sym("tbz")) ||
        al_eq(op0, sym("tbnz"))) &&
      al_equal(xaBeA64PeepBrTgt(p0), lbl))) {
      return xaBeA64PeepTrimAccLbl(tail(acc), lbl);
    } else if ((al_eq(op0, sym("b")) &&
      pairp(tail(acc)) &&
      al_truthy((() => {
        const p1 = head(tail(acc));
        const op1 = head(p1);
        return (
          (
            al_eq(op1, sym("bcond")) ||
            (
              al_eq(op1, sym("cbz")) ||
              (al_eq(op1, sym("cbnz")) || (al_eq(op1, sym("tbz")) || al_eq(op1, sym("tbnz"))))
            )
          ) &&
          al_equal(xaBeA64PeepBrTgt(p1), lbl)
        );
      })()))) {
      const inv = xaBeA64PeepInvertBr(head(tail(acc)), nth(1n, p0));
      if ((!(inv === null))) {
        return cons(inv, tail(tail(acc)));
      } else {
        return acc;
      }
    } else {
      return acc;
    }
  }
}

/**
 * Fold `(add-r rd rn rm)` or `(add-r-lsl rd rn rm sh)` into a following `[rd, #0]` load (overwriting `rd`, or with `rd` dead for FP/SIMD)
 * or store (when `rd` is proven dead afterwards) using register-offset `ldr-r*` / `str-r*`.
 */
export function xaBeA64PeepFoldAddrRx(ins: unknown, ins1: unknown, rest: unknown): unknown {
  const op = head(ins);
  const rd = nth(1n, ins);
  const rn = nth(2n, ins);
  const rm = nth(3n, ins);
  const sh = (al_eq(op, sym("add-r-lsl")) ? nth(4n, ins) : 0n);
  if ((!((rd < 31n) &&
    (rn < 31n) &&
    (rm < 31n) &&
    (!(rd === 29n)) &&
    al_equal(nth(2n, ins1), rd) &&
    al_equal(nth(3n, ins1), 0n)))) {
    return null;
  } else {
    const li = xaBeA64PeepLoadRxInfo(head(ins1));
    if (((!(li === null)) &&
      al_truthy((
        al_truthy(xaBeA64PeepFpRxOpP(head(li)))
          ? xaBeA64PeepGprDeadInP(rest, rd, 4n)
          : (al_equal(nth(1n, ins1), rd) ? true : xaBeA64PeepGprDeadInP(rest, rd, 4n))
      )))) {
      if ((sh === 0n)) {
        return [head(li), nth(1n, ins1), rn, rm, 0n];
      } else if (((tail(li) > 0n) && (sh === tail(li)))) {
        return [head(li), nth(1n, ins1), rn, rm, 1n];
      } else {
        return null;
      }
    } else {
      const si = xaBeA64PeepStoreRxInfo(head(ins1));
      if (((!(si === null)) &&
        (al_truthy(xaBeA64PeepFpRxOpP(head(si))) || (!(al_equal(nth(1n, ins1), rd)))) &&
        al_truthy(xaBeA64PeepGprDeadInP(rest, rd, 4n)))) {
        if ((sh === 0n)) {
          return [head(si), nth(1n, ins1), rn, rm, 0n];
        } else if (((tail(si) > 0n) && (sh === tail(si)))) {
          return [head(si), nth(1n, ins1), rn, rm, 1n];
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }
}

/** Fold `(mov-rr d s) (cmp-i/tst-bm d ...) (bcond cc tgt) <op overwriting d>` when `1 <= d <= 17` and `tgt` is in `ret1-m`. */
export function xaBeA64PeepFoldMovCmpBr(d: unknown, s: unknown, r1: unknown, ret1M: unknown): unknown {
  if ((!((d >= 1n) && (d <= 17n) && pairp(r1) && pairp(tail(r1)) && pairp(tail(tail(r1)))))) {
    return null;
  } else {
    const ins1 = head(r1);
    const op1 = head(ins1);
    const ins2 = head(tail(r1));
    const ins3 = head(tail(tail(r1)));
    if (((al_eq(op1, sym("cmp-i")) || al_eq(op1, sym("tst-bm")) || al_eq(op1, sym("tst-bm0"))) &&
      al_equal(nth(1n, ins1), d) &&
      al_eq(head(ins2), sym("bcond")) &&
      ret1M.has(nth(2n, ins2)))) {
      const f3 = xaBeA64PeepFoldMovOp(d, s, ins3);
      if ((f3 === null)) {
        return null;
      } else {
        const i1p = (
          al_eq(op1, sym("cmp-i"))
            ? [sym("cmp-i"), s, nth(2n, ins1)]
            : [op1, s, nth(2n, ins1), nth(3n, ins1)]
        );
        return cons(i1p, cons(ins2, cons(f3, tail(tail(tail(r1))))));
      }
    } else {
      return null;
    }
  }
}

/** Return true for single-value AIR runtime helpers guaranteed to return with `[x28 + 224] == 0`. */
export function xaBeA64PeepRtSvP(lbl: unknown): unknown {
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
                            return (
                              al_equal(lbl, "rt_add2") ||
                              (al_equal(lbl, "rt_add2_fold") || (al_equal(lbl, "rt_alloc") || al_equal(lbl, "rt_alloc_slow")))
                            );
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
                                                  al_equal(lbl, "rt_b_map_get_raw") ||
                                                  (
                                                    al_equal(lbl, "rt_b_map_get_sym_raw") ||
                                                    (
                                                      al_equal(lbl, "rt_b_map_get_id_sub") ||
                                                      (
                                                        al_equal(lbl, "rt_b_map_get_str_sub") ||
                                                        (
                                                          al_equal(lbl, "rt_b_map_has") ||
                                                          (
                                                            al_equal(lbl, "rt_b_map_del") ||
                                                            (
                                                              al_equal(lbl, "rt_b_map_keys") ||
                                                              (
                                                                al_equal(lbl, "rt_b_make_map") ||
                                                                (
                                                                  al_equal(lbl, "rt_b_reverse") ||
                                                                  (
                                                                    al_equal(lbl, "rt_b_substring") ||
                                                                    (
                                                                      al_equal(lbl, "rt_b_lt") ||
                                                                      (
                                                                        al_equal(lbl, "rt_b_gt") ||
                                                                        (
                                                                          al_equal(lbl, "rt_b_le") ||
                                                                          (
                                                                            al_equal(lbl, "rt_b_ge") ||
                                                                            (
                                                                              al_equal(lbl, "rt_b_num_eq") ||
                                                                              (
                                                                                al_equal(lbl, "rt_b_char_code_at") ||
                                                                                (
                                                                                  al_equal(lbl, "rt_b_char_code") ||
                                                                                  (
                                                                                    al_equal(lbl, "rt_b_int") ||
                                                                                    (
                                                                                      al_equal(lbl, "rt_b_string_ref") ||
                                                                                      (
                                                                                        al_equal(lbl, "rt_b_car") ||
                                                                                        (
                                                                                          al_equal(lbl, "rt_b_cdr") ||
                                                                                          (
                                                                                            al_equal(lbl, "rt_b_bytes_concat") ||
                                                                                            (
                                                                                              al_equal(lbl, "rt_b_string_append") ||
                                                                                              (
                                                                                                al_equal(lbl, "rt_b_string_downcase") ||
                                                                                                (
                                                                                                  al_equal(lbl, "rt_b_format_sexp") ||
                                                                                                  (
                                                                                                    al_equal(lbl, "rt_b_str") ||
                                                                                                    (
                                                                                                      al_equal(lbl, "rt_b_sym") ||
                                                                                                      (
                                                                                                        al_equal(lbl, "rt_b_len") ||
                                                                                                        (
                                                                                                          al_equal(lbl, "rt_b_length") ||
                                                                                                          (
                                                                                                            al_equal(lbl, "rt_b_nth") ||
                                                                                                            (
                                                                                                              al_equal(lbl, "rt_b_elt") ||
                                                                                                              (
                                                                                                                al_equal(lbl, "rt_b_member") ||
                                                                                                                (al_equal(lbl, "rt_b_append") || (al_equal(lbl, "rt_b_assoc") || al_equal(lbl, "rt_b_put")))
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
                            return (al_equal(lbl, "rt_fbip_reverse") || al_equal(lbl, "rt_fbip_map_put"));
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

/** Clear cached `cmp-sig` when GPR `d` is overwritten (returning `cmp-sig` unchanged when unaffected). */
export function xaBeA64PeepCsigKill(d: unknown, cmpSig: unknown): unknown {
  if (((cmpSig === null) || ((!(d === nth(1n, cmpSig))) && (!(d === nth(2n, cmpSig)))))) {
    return cmpSig;
  } else {
    return null;
  }
}

/** Sets (when `derived-p`) or clears GPR `d` in the mask `fpd` (x29, x30, SP and XZR are never tracked). */
export function xaBeA64PeepFpdSet(d: unknown, derivedP: unknown, fpd: unknown): unknown {
  const bit = xaBeA64PeepGbit(d);
  if (al_truthy(derivedP)) {
    return (fpd | bit);
  } else {
    return (fpd ^ (fpd & bit));
  }
}

/** True when GPR operand `r` is x29 itself or may hold an x29-derived frame address per `fpd`. */
export function xaBeA64PeepFpdSrcP(r: unknown, fpd: unknown): unknown {
  return (al_bool((r === 29n)) || al_bool((!((fpd & xaBeA64PeepGbit(r)) === 0n))));
}

/**
 * True when the single-source ALU result of `ins` may be a frame address: its source is derived, or it is x29 and
 * the result is not provably `x29 + k` with `k < ssm` (an `l.alloca` buffer, outside the forwarded slot range).
 */
export function xaBeA64PeepFpdAlu1P(ins: unknown, op: unknown, fpd: unknown, ssm: unknown): unknown {
  const s = nth(2n, ins);
  if ((!(s === 29n))) {
    return al_bool((!((fpd & xaBeA64PeepGbit(s)) === 0n)));
  } else if (al_eq(op, sym("mov-rr"))) {
    return al_bool((0n >= ssm));
  } else if ((al_eq(op, sym("add-i")) || al_eq(op, sym("adds-i")))) {
    return al_bool((nth(3n, ins) >= ssm));
  } else if ((al_eq(op, sym("sub-i")) || al_eq(op, sym("subs-i")))) {
    return al_bool((al_wrap((0n - nth(3n, ins))) >= ssm));
  } else if ((al_eq(op, sym("add-i12")) || al_eq(op, sym("adds-i12")))) {
    return al_bool((al_wrap((nth(3n, ins) * 4096n)) >= ssm));
  } else if ((al_eq(op, sym("sub-i12")) || al_eq(op, sym("subs-i12")))) {
    return al_bool((al_wrap((0n - al_wrap((nth(3n, ins) * 4096n)))) >= ssm));
  } else {
    return true;
  }
}

/**
 * Mask entering label `l` per tracker env `(vec in-m gbr gcall addr-m entry esc)`: direct-branch sources, `br` sources
 * at non-entry non-local or address-taken labels, and call sources (catch-handler entries) at address-taken labels.
 */
export function xaBeA64PeepFpdLblIn(env: unknown, l: unknown): unknown {
  const in0 = ((al_vec_ref(env, 0n)).get(l) ?? null);
  const in_ = ((in0 === null) ? 0n : in0);
  const addrP = al_bool((al_vec_ref(env, 3n)).has(l));
  const in1 = (
    (al_truthy(addrP) ||
      ((!al_truthy(xaBeX64PeepLocalLblP(l))) && (!(al_equal(l, al_vec_ref(env, 4n))))))
      ? (in_ | al_vec_ref(env, 1n))
      : in_
  );
  if (al_truthy(addrP)) {
    return (in1 | al_vec_ref(env, 2n));
  } else {
    return in1;
  }
}

/**
 * Advances `fpd` over one IR instruction: results computed from x29 or a derived register become derived, loads clear
 * theirs (unless `env` escaped), labels merge their entry mask, transfers end fallthrough, calls clobber x0..x17.
 */
export function xaBeA64PeepFpdStep(ins: unknown, fpd: unknown, env: unknown, ssm: unknown): unknown {
  const op = head(ins);
  const esc = al_vec_ref(env, 5n);
  switch (op) {
    case sym("lbl"):
    {
      if (al_truthy(esc)) {
        return 536870911n;
      } else {
        return (fpd | xaBeA64PeepFpdLblIn(env, nth(1n, ins)));
      }
    }
    case sym("b"):
    case sym("b-far"):
    case sym("br"):
    case sym("ret"):
    case sym("brk"):
    {
      return 0n;
    }
    case sym("mov-rr"):
    case sym("mvn-r"):
    case sym("neg-r"):
    case sym("clz"):
    case sym("rbit"):
    case sym("rev"):
    case sym("rev32"):
    case sym("ror-i32"):
    case sym("ror-i64"):
    case sym("add-i"):
    case sym("sub-i"):
    case sym("add-i12"):
    case sym("sub-i12"):
    case sym("adds-i"):
    case sym("subs-i"):
    case sym("adds-i12"):
    case sym("subs-i12"):
    case sym("and-bm"):
    case sym("and-bm0"):
    case sym("orr-bm"):
    case sym("orr-bm0"):
    case sym("eor-bm"):
    case sym("eor-bm0"):
    case sym("ubfm"):
    case sym("sbfm"):
    {
      return xaBeA64PeepFpdSet(nth(1n, ins), xaBeA64PeepFpdAlu1P(ins, op, fpd, ssm), fpd);
    }
    case sym("movk"):
    {
      return xaBeA64PeepFpdSet(nth(1n, ins), xaBeA64PeepFpdSrcP(nth(1n, ins), fpd), fpd);
    }
    case sym("add-r"):
    case sym("sub-r"):
    case sym("adds-r"):
    case sym("subs-r"):
    case sym("add-ext"):
    case sym("sub-ext"):
    case sym("add-r-lsl"):
    case sym("add-r-lsr"):
    case sym("add-r-asr"):
    case sym("sub-r-lsl"):
    case sym("sub-r-lsr"):
    case sym("sub-r-asr"):
    case sym("and-r"):
    case sym("bic-r"):
    case sym("orr-r"):
    case sym("eor-r"):
    case sym("orn-r"):
    case sym("and-r-lsl"):
    case sym("and-r-lsr"):
    case sym("and-r-asr"):
    case sym("orr-r-lsl"):
    case sym("orr-r-lsr"):
    case sym("orr-r-asr"):
    case sym("eor-r-lsl"):
    case sym("eor-r-lsr"):
    case sym("eor-r-asr"):
    case sym("mul"):
    case sym("smulh"):
    case sym("umulh"):
    case sym("sdiv"):
    case sym("udiv"):
    case sym("udiv32"):
    case sym("lslv"):
    case sym("lsrv"):
    case sym("asrv"):
    case sym("rorv"):
    case sym("rorv32"):
    case sym("csel"):
    case sym("csinc"):
    case sym("csinv"):
    case sym("csneg"):
    {
      return xaBeA64PeepFpdSet(nth(1n, ins), al_or(xaBeA64PeepFpdSrcP(nth(2n, ins), fpd), () => xaBeA64PeepFpdSrcP(nth(3n, ins), fpd)), fpd);
    }
    case sym("madd"):
    case sym("msub"):
    {
      return xaBeA64PeepFpdSet(nth(1n, ins), al_or(
        xaBeA64PeepFpdSrcP(nth(2n, ins), fpd),
        () => al_or(xaBeA64PeepFpdSrcP(nth(3n, ins), fpd), () => xaBeA64PeepFpdSrcP(nth(4n, ins), fpd))
      ), fpd);
    }
    case sym("movz"):
    case sym("movn"):
    case sym("adr-lbl"):
    case sym("adr-lbl-add"):
    case sym("cset"):
    case sym("mrs-cntvct"):
    case sym("mrs-tpidr"):
    case sym("mrs-ctr-el0"):
    case sym("mrs-sysreg"):
    case sym("stlxr-x"):
    case sym("stlxr-w"):
    case sym("stlxr-h"):
    case sym("stlxr-b"):
    {
      return xaBeA64PeepFpdSet(nth(1n, ins), null, fpd);
    }
    case sym("adr-str-x"):
    {
      return xaBeA64PeepFpdSet(nth(2n, ins), null, fpd);
    }
    case sym("ldr-x"):
    case sym("ldur-x"):
    case sym("ldr-w"):
    case sym("ldur-w"):
    case sym("ldrsw-x"):
    case sym("ldursw-x"):
    case sym("ldr-h"):
    case sym("ldur-h"):
    case sym("ldrsh-x"):
    case sym("ldursh-x"):
    case sym("ldr-b"):
    case sym("ldur-b"):
    case sym("ldrsb-x"):
    case sym("ldursb-x"):
    case sym("ldar-x"):
    case sym("ldar-w"):
    case sym("ldar-h"):
    case sym("ldar-b"):
    case sym("ldaxr-x"):
    case sym("ldaxr-w"):
    case sym("ldaxr-h"):
    case sym("ldaxr-b"):
    case sym("casal-x"):
    case sym("casal-w"):
    case sym("casal-h"):
    case sym("casal-b"):
    case sym("ldr-rx"):
    case sym("ldr-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rh"):
    case sym("ldrsh-rx"):
    case sym("ldr-rb"):
    case sym("ldrsb-rx"):
    case sym("adr-ldr-x"):
    case sym("fmov-xd"):
    case sym("fmov-xs"):
    case sym("fcvtzs-xd"):
    case sym("v-umov-b"):
    case sym("v-umov-h"):
    case sym("v-umov-s"):
    case sym("v-umov-d"):
    case sym("v-smov-b"):
    case sym("v-smov-h"):
    case sym("v-smov-s"):
    {
      return xaBeA64PeepFpdSet(nth(1n, ins), esc, fpd);
    }
    case sym("ldaddal-x"):
    case sym("ldaddal-w"):
    case sym("ldaddal-h"):
    case sym("ldaddal-b"):
    case sym("swpal-x"):
    case sym("swpal-w"):
    case sym("swpal-h"):
    case sym("swpal-b"):
    case sym("ldsetal-x"):
    case sym("ldsetal-w"):
    case sym("ldclral-x"):
    case sym("ldclral-w"):
    {
      return xaBeA64PeepFpdSet(nth(2n, ins), esc, fpd);
    }
    case sym("ldp-off"):
    case sym("ldp-post"):
    {
      return xaBeA64PeepFpdSet(nth(2n, ins), esc, xaBeA64PeepFpdSet(nth(1n, ins), esc, fpd));
    }
    case sym("bl"):
    case sym("blr"):
    case sym("hvc"):
    case sym("smc"):
    {
      if (al_truthy(esc)) {
        return (fpd | 262143n);
      } else {
        return (fpd ^ (fpd & 262143n));
      }
    }
    case sym("svc"):
    {
      return xaBeA64PeepFpdSet(0n, esc, fpd);
    }
    case sym("str-x"):
    case sym("stur-x"):
    case sym("str-w"):
    case sym("stur-w"):
    case sym("str-h"):
    case sym("stur-h"):
    case sym("str-b"):
    case sym("stur-b"):
    case sym("str-d"):
    case sym("stur-d"):
    case sym("str-s"):
    case sym("stur-s"):
    case sym("str-q"):
    case sym("stur-q"):
    case sym("stlr-x"):
    case sym("stlr-w"):
    case sym("stlr-h"):
    case sym("stlr-b"):
    case sym("str-rx"):
    case sym("str-rw"):
    case sym("str-rh"):
    case sym("str-rb"):
    case sym("str-rd"):
    case sym("str-rs"):
    case sym("str-rq"):
    case sym("stp-off"):
    case sym("stp-pre"):
    case sym("stp-d-off"):
    case sym("stp-q-off"):
    case sym("bcond"):
    case sym("bcond-far"):
    case sym("cbz"):
    case sym("cbz-far"):
    case sym("cbnz"):
    case sym("cbnz-far"):
    case sym("tbz"):
    case sym("tbz-far"):
    case sym("tbnz"):
    case sym("tbnz-far"):
    case sym("nop"):
    case sym("dmb-oshld"):
    case sym("dmb-osh"):
    case sym("dmb-ishld"):
    case sym("dmb-ish"):
    case sym("dsb-ish"):
    case sym("dsb-ishst"):
    case sym("dsb-sy"):
    case sym("isb"):
    case sym("wfi"):
    case sym("yield"):
    case sym("clrex"):
    case sym("dc-cvau"):
    case sym("dc-cvac"):
    case sym("dc-civac"):
    case sym("dc-ivac"):
    case sym("ic-ivau"):
    case sym("msr-tpidr"):
    case sym("msr-sysreg"):
    case sym("cmp-r"):
    case sym("cmp-r-lsl"):
    case sym("cmp-r-lsr"):
    case sym("cmp-r-asr"):
    case sym("cmp-r-asr63"):
    case sym("cmp-i"):
    case sym("cmp-i12"):
    case sym("cmn-i"):
    case sym("cmn-i12"):
    case sym("ccmp-i"):
    case sym("cmp-sp"):
    case sym("tst-r"):
    case sym("tst-r-lsl"):
    case sym("tst-r-lsr"):
    case sym("tst-r-asr"):
    case sym("tst-bm"):
    case sym("tst-bm0"):
    case sym("fadd-d"):
    case sym("fsub-d"):
    case sym("fmul-d"):
    case sym("fdiv-d"):
    case sym("fsqrt-d"):
    case sym("frintm-d"):
    case sym("frintp-d"):
    case sym("frintz-d"):
    case sym("fmadd-d"):
    case sym("fmsub-d"):
    case sym("fcmp-d"):
    case sym("fcsel-d"):
    case sym("fmov-dd"):
    case sym("fmov-dx"):
    case sym("scvtf-dx"):
    case sym("fadd-s"):
    case sym("fsub-s"):
    case sym("fmul-s"):
    case sym("fdiv-s"):
    case sym("fsqrt-s"):
    case sym("fmadd-s"):
    case sym("fmsub-s"):
    case sym("fcmp-s"):
    case sym("fmov-ss"):
    case sym("fmov-sx"):
    case sym("fcvt-ds"):
    case sym("fcvt-sd"):
    case sym("fcvt-sh"):
    case sym("fcvt-hs"):
    case sym("v-fcvtl-h"):
    case sym("v-fcvtl2-h"):
    case sym("v-fcvtn-h"):
    case sym("v-fcvtn2-h"):
    case sym("ldr-d"):
    case sym("ldur-d"):
    case sym("ldr-s"):
    case sym("ldur-s"):
    case sym("ldr-q"):
    case sym("ldur-q"):
    case sym("ldr-rd"):
    case sym("ldr-rs"):
    case sym("ldr-rq"):
    case sym("ldp-d-off"):
    case sym("ldp-q-off"):
    case sym("cnt-8b"):
    case sym("addv-8b"):
    case sym("v-add"):
    case sym("v-sub"):
    case sym("v-mul"):
    case sym("v-mla"):
    case sym("v-smin"):
    case sym("v-smax"):
    case sym("v-cmeq"):
    case sym("v-cmgt"):
    case sym("v-fadd"):
    case sym("v-fsub"):
    case sym("v-fmul"):
    case sym("v-fdiv"):
    case sym("v-fsqrt"):
    case sym("v-fmla"):
    case sym("v-fmls"):
    case sym("v-fcmeq"):
    case sym("v-fcmgt"):
    case sym("v-orr"):
    case sym("v-and"):
    case sym("v-eor"):
    case sym("v-bsl"):
    case sym("v-mov"):
    case sym("v-fcvtl"):
    case sym("v-fcvtl2"):
    case sym("v-sxtl"):
    case sym("v-rev32"):
    case sym("v-sha1c"):
    case sym("v-sha1p"):
    case sym("v-sha1m"):
    case sym("v-sha1su0"):
    case sym("v-sha1h"):
    case sym("v-sha1su1"):
    case sym("v-sha256h"):
    case sym("v-sha256h2"):
    case sym("v-sha256su0"):
    case sym("v-sha256su1"):
    case sym("v-smull-h8"):
    case sym("v-smull2-h8"):
    case sym("v-smull-s4"):
    case sym("v-smull2-s4"):
    case sym("v-addp-s4"):
    case sym("v-saddlp-s4"):
    case sym("v-sdot-s4"):
    case sym("v-ushr"):
    case sym("v-usra"):
    case sym("v-addv"):
    case sym("v-sminv"):
    case sym("v-smaxv"):
    case sym("v-addp-d"):
    case sym("v-faddp-d"):
    case sym("v-dup-gpr"):
    case sym("v-dup-elt"):
    case sym("v-dup-s"):
    case sym("v-dup-d"):
    case sym("v-movi0"):
    case sym("fmov-di"):
    case sym("align8"):
    case sym("align16"):
    case sym("align32"):
    case sym("zeros"):
    case sym("bytes"):
    case sym("u64"):
    case sym("u64-lbl"):
    case sym("addr"):
    {
      return fpd;
    }
    default:
    {
      return 536870911n;
    }
  }
}

/** True when store `ins` addresses memory through a base or index register that may hold an x29-derived address. */
export function xaBeA64PeepFpdStoreHitP(ins: unknown, fpd: unknown): unknown {
  switch (head(ins)) {
    case sym("str-x"):
    case sym("stur-x"):
    case sym("str-w"):
    case sym("stur-w"):
    case sym("str-h"):
    case sym("stur-h"):
    case sym("str-b"):
    case sym("stur-b"):
    case sym("str-d"):
    case sym("stur-d"):
    case sym("str-s"):
    case sym("stur-s"):
    case sym("str-q"):
    case sym("stur-q"):
    case sym("stlr-x"):
    case sym("stlr-w"):
    case sym("stlr-h"):
    case sym("stlr-b"):
    {
      return al_bool((!((fpd & xaBeA64PeepGbit(nth(2n, ins))) === 0n)));
    }
    case sym("str-rx"):
    case sym("str-rw"):
    case sym("str-rh"):
    case sym("str-rb"):
    case sym("str-rd"):
    case sym("str-rs"):
    case sym("str-rq"):
    {
      return al_bool((!((fpd & (xaBeA64PeepGbit(nth(2n, ins)) | xaBeA64PeepGbit(nth(3n, ins)))) === 0n)));
    }
    case sym("stp-off"):
    case sym("stp-pre"):
    case sym("stp-d-off"):
    case sym("stp-q-off"):
    case sym("stlxr-x"):
    case sym("stlxr-w"):
    case sym("stlxr-h"):
    case sym("stlxr-b"):
    case sym("casal-x"):
    case sym("casal-w"):
    case sym("casal-h"):
    case sym("casal-b"):
    case sym("ldaddal-x"):
    case sym("ldaddal-w"):
    case sym("ldaddal-h"):
    case sym("ldaddal-b"):
    case sym("swpal-x"):
    case sym("swpal-w"):
    case sym("swpal-h"):
    case sym("swpal-b"):
    case sym("ldsetal-x"):
    case sym("ldsetal-w"):
    case sym("ldclral-x"):
    case sym("ldclral-w"):
    {
      return al_bool((!((fpd & xaBeA64PeepGbit(nth(3n, ins))) === 0n)));
    }
    default:
    {
      return null;
    }
  }
}

/**
 * True when storing data register `r` through base `b` may let a frame address escape: a derived register anywhere, or
 * x29 itself into this frame (via x29, SP or a derived base). The runtime alone reloads x29 kept in TC/catch records.
 */
export function xaBeA64PeepFpdEscDataP(r: unknown, b: unknown, fpd: unknown): unknown {
  if ((!((fpd & xaBeA64PeepGbit(r)) === 0n))) {
    return true;
  } else if ((!(r === 29n))) {
    return null;
  } else {
    return (
      al_bool((b === 29n)) ||
      (al_bool((b === 31n)) || al_bool((!((fpd & xaBeA64PeepGbit(b)) === 0n))))
    );
  }
}

/**
 * True when `ins` lets a frame address escape to memory, FP/SIMD or TPIDR where a later load could return it; the
 * `stp x29, x30, [sp]` frame-record save is exempt (it holds the caller's frame pointer).
 */
export function xaBeA64PeepFpdEscapeP(ins: unknown, fpd: unknown): unknown {
  switch (head(ins)) {
    case sym("str-x"):
    case sym("stur-x"):
    case sym("str-w"):
    case sym("stur-w"):
    case sym("str-h"):
    case sym("stur-h"):
    case sym("str-b"):
    case sym("stur-b"):
    case sym("stlr-x"):
    case sym("stlr-w"):
    case sym("stlr-h"):
    case sym("stlr-b"):
    case sym("str-rx"):
    case sym("str-rw"):
    case sym("str-rh"):
    case sym("str-rb"):
    {
      return xaBeA64PeepFpdEscDataP(nth(1n, ins), nth(2n, ins), fpd);
    }
    case sym("stlxr-x"):
    case sym("stlxr-w"):
    case sym("stlxr-h"):
    case sym("stlxr-b"):
    case sym("casal-x"):
    case sym("casal-w"):
    case sym("casal-h"):
    case sym("casal-b"):
    {
      return xaBeA64PeepFpdEscDataP(nth(2n, ins), nth(3n, ins), fpd);
    }
    case sym("ldaddal-x"):
    case sym("ldaddal-w"):
    case sym("ldaddal-h"):
    case sym("ldaddal-b"):
    case sym("swpal-x"):
    case sym("swpal-w"):
    case sym("swpal-h"):
    case sym("swpal-b"):
    case sym("ldsetal-x"):
    case sym("ldsetal-w"):
    case sym("ldclral-x"):
    case sym("ldclral-w"):
    {
      return xaBeA64PeepFpdEscDataP(nth(1n, ins), nth(3n, ins), fpd);
    }
    case sym("stp-off"):
    case sym("stp-pre"):
    {
      return (
        (!((nth(1n, ins) === 29n) && (nth(2n, ins) === 30n) && (nth(3n, ins) === 31n)))
          ? al_or(
            xaBeA64PeepFpdEscDataP(nth(1n, ins), nth(3n, ins), fpd),
            () => xaBeA64PeepFpdEscDataP(nth(2n, ins), nth(3n, ins), fpd)
          )
          : null
      );
    }
    case sym("adr-str-x"):
    case sym("msr-tpidr"):
    case sym("msr-sysreg"):
    {
      return xaBeA64PeepFpdSrcP(nth(1n, ins), fpd);
    }
    case sym("fmov-dx"):
    case sym("fmov-sx"):
    case sym("scvtf-dx"):
    {
      return xaBeA64PeepFpdSrcP(nth(2n, ins), fpd);
    }
    case sym("v-dup-gpr"):
    {
      return xaBeA64PeepFpdSrcP(nth(3n, ins), fpd);
    }
    default:
    {
      return null;
    }
  }
}

/** Collects the labels whose address is taken (`adr-lbl`, `adr-lbl-add`, `u64-lbl`, `addr`): indirect-entry points. */
export function xaBeA64PeepFpdAddrLbls(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    const ins = head(xs);
    return xaBeA64PeepFpdAddrLbls(tail(xs), (() => {
      switch (head(ins)) {
        case sym("adr-lbl"):
        case sym("adr-lbl-add"):
        {
          return mapPut(acc, nth(2n, ins), true);
        }
        case sym("u64-lbl"):
        case sym("addr"):
        {
          return mapPut(acc, nth(1n, ins), true);
        }
        default:
        {
          return acc;
        }
      }
    })());
  }
}

/** Joins `fpd` into the entry mask of label `l` in `r` = `(vec in-m gbr gcall changed)`, flagging growth. */
export function xaBeA64PeepFpdJoin(r: unknown, l: unknown, fpd: unknown): unknown {
  const inM = al_vec_ref(r, 0n);
  const old0 = (inM.get(l) ?? null);
  const old = ((old0 === null) ? 0n : old0);
  const new_ = (old | fpd);
  if ((new_ === old)) {
    return r;
  } else {
    return [mapPut(inM, l, new_), al_vec_ref(r, 1n), al_vec_ref(r, 2n), true];
  }
}

/**
 * One linear pass of the tracker over `xs` under `env`: joins the mask at every branch into its target label (`br`
 * and calls into the indirect-entry masks); returns `(vec in-m gbr gcall changed)`, or nil when an address escapes.
 */
export function xaBeA64PeepFpdScan(xs: unknown, fpd: unknown, env: unknown, ssm: unknown, r: unknown): unknown {
  if ((xs === null)) {
    return r;
  } else {
    const ins = head(xs);
    if (al_truthy(xaBeA64PeepFpdEscapeP(ins, fpd))) {
      return null;
    } else {
      return xaBeA64PeepFpdScan(tail(xs), xaBeA64PeepFpdStep(ins, fpd, env, ssm), env, ssm, (
        (fpd === 0n)
          ? r
          : (() => {
            switch (head(ins)) {
              case sym("b"):
              case sym("b-far"):
              {
                return xaBeA64PeepFpdJoin(r, nth(1n, ins), fpd);
              }
              case sym("bcond"):
              case sym("bcond-far"):
              case sym("cbz"):
              case sym("cbz-far"):
              case sym("cbnz"):
              case sym("cbnz-far"):
              {
                return xaBeA64PeepFpdJoin(r, nth(2n, ins), fpd);
              }
              case sym("tbz"):
              case sym("tbz-far"):
              case sym("tbnz"):
              case sym("tbnz-far"):
              {
                return xaBeA64PeepFpdJoin(r, nth(3n, ins), fpd);
              }
              case sym("br"):
              {
                if (((al_vec_ref(r, 1n) | fpd) === al_vec_ref(r, 1n))) {
                  return r;
                } else {
                  return [al_vec_ref(r, 0n), (al_vec_ref(r, 1n) | fpd), al_vec_ref(r, 2n), true];
                }
              }
              case sym("bl"):
              case sym("blr"):
              {
                if (((al_vec_ref(r, 2n) | fpd) === al_vec_ref(r, 2n))) {
                  return r;
                } else {
                  return [al_vec_ref(r, 0n), al_vec_ref(r, 1n), (al_vec_ref(r, 2n) | fpd), true];
                }
              }
              default:
              {
                return r;
              }
            }
          })()
      ));
    }
  }
}

/**
 * Iterates the pre-scan until every label's entry mask is stable (masks only grow over 29 bits), returning the env
 * for `xa-be-a64-peep-run-loop`; an escape or the bound yields the escape env, where every register counts as derived.
 */
export function xaBeA64PeepFpdFix(xs: unknown, env: unknown, ssm: unknown, iters: unknown): unknown {
  const r = xaBeA64PeepFpdScan(xs, 0n, env, ssm, [al_vec_ref(env, 0n), al_vec_ref(env, 1n), al_vec_ref(env, 2n), null]);
  if (((r === null) || (al_truthy(al_vec_ref(r, 3n)) && (iters <= 0n)))) {
    return [new Map(), 536870911n, 536870911n, al_vec_ref(env, 3n), al_vec_ref(env, 4n), true];
  } else if ((!(al_truthy(al_vec_ref(r, 3n))))) {
    return env;
  } else {
    return xaBeA64PeepFpdFix(xs, [
      al_vec_ref(r, 0n),
      al_vec_ref(r, 1n),
      al_vec_ref(r, 2n),
      al_vec_ref(env, 3n),
      al_vec_ref(env, 4n),
      null
    ], ssm, al_wrap((iters - 1n)));
  }
}

/** Zero-alloc prescan checking whether any instruction in `xs` can derive or escape an `x29` frame address from `fpd == 0`. */
// local
function xaBeA64PeepFpdMayDeriveP(xs: unknown, ssm: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    switch (op) {
      case sym("lbl"):
      case sym("b"):
      case sym("b-far"):
      case sym("br"):
      case sym("ret"):
      case sym("brk"):
      case sym("movz"):
      case sym("movn"):
      case sym("movk"):
      case sym("adr-lbl"):
      case sym("adr-lbl-add"):
      case sym("cset"):
      case sym("mrs-cntvct"):
      case sym("mrs-tpidr"):
      case sym("mrs-ctr-el0"):
      case sym("mrs-sysreg"):
      case sym("ldr-x"):
      case sym("ldur-x"):
      case sym("ldr-w"):
      case sym("ldur-w"):
      case sym("ldrsw-x"):
      case sym("ldursw-x"):
      case sym("ldr-h"):
      case sym("ldur-h"):
      case sym("ldrsh-x"):
      case sym("ldursh-x"):
      case sym("ldr-b"):
      case sym("ldur-b"):
      case sym("ldrsb-x"):
      case sym("ldursb-x"):
      case sym("ldar-x"):
      case sym("ldar-w"):
      case sym("ldar-h"):
      case sym("ldar-b"):
      case sym("ldaxr-x"):
      case sym("ldaxr-w"):
      case sym("ldaxr-h"):
      case sym("ldaxr-b"):
      case sym("ldr-rx"):
      case sym("ldr-rw"):
      case sym("ldrsw-rx"):
      case sym("ldr-rh"):
      case sym("ldrsh-rx"):
      case sym("ldr-rb"):
      case sym("ldrsb-rx"):
      case sym("adr-ldr-x"):
      case sym("fmov-xd"):
      case sym("fmov-xs"):
      case sym("fcvtzs-xd"):
      case sym("v-umov-b"):
      case sym("v-umov-h"):
      case sym("v-umov-s"):
      case sym("v-umov-d"):
      case sym("v-smov-b"):
      case sym("v-smov-h"):
      case sym("v-smov-s"):
      case sym("ldp-off"):
      case sym("ldp-post"):
      case sym("bl"):
      case sym("blr"):
      case sym("svc"):
      case sym("hvc"):
      case sym("smc"):
      case sym("str-d"):
      case sym("stur-d"):
      case sym("str-s"):
      case sym("stur-s"):
      case sym("str-q"):
      case sym("stur-q"):
      case sym("str-rd"):
      case sym("str-rs"):
      case sym("str-rq"):
      case sym("stp-d-off"):
      case sym("stp-q-off"):
      case sym("bcond"):
      case sym("bcond-far"):
      case sym("cbz"):
      case sym("cbz-far"):
      case sym("cbnz"):
      case sym("cbnz-far"):
      case sym("tbz"):
      case sym("tbz-far"):
      case sym("tbnz"):
      case sym("tbnz-far"):
      case sym("nop"):
      case sym("dmb-oshld"):
      case sym("dmb-osh"):
      case sym("dmb-ishld"):
      case sym("dmb-ish"):
      case sym("dsb-ish"):
      case sym("dsb-ishst"):
      case sym("dsb-sy"):
      case sym("isb"):
      case sym("wfi"):
      case sym("yield"):
      case sym("clrex"):
      case sym("dc-cvau"):
      case sym("dc-cvac"):
      case sym("dc-civac"):
      case sym("dc-ivac"):
      case sym("ic-ivau"):
      case sym("cmp-r"):
      case sym("cmp-r-lsl"):
      case sym("cmp-r-lsr"):
      case sym("cmp-r-asr"):
      case sym("cmp-r-asr63"):
      case sym("cmp-i"):
      case sym("cmp-i12"):
      case sym("cmn-i"):
      case sym("cmn-i12"):
      case sym("ccmp-i"):
      case sym("cmp-sp"):
      case sym("tst-r"):
      case sym("tst-r-lsl"):
      case sym("tst-r-lsr"):
      case sym("tst-r-asr"):
      case sym("tst-bm"):
      case sym("tst-bm0"):
      case sym("fadd-d"):
      case sym("fsub-d"):
      case sym("fmul-d"):
      case sym("fdiv-d"):
      case sym("fsqrt-d"):
      case sym("frintm-d"):
      case sym("frintp-d"):
      case sym("frintz-d"):
      case sym("fmadd-d"):
      case sym("fmsub-d"):
      case sym("fcmp-d"):
      case sym("fcsel-d"):
      case sym("fmov-dd"):
      case sym("fadd-s"):
      case sym("fsub-s"):
      case sym("fmul-s"):
      case sym("fdiv-s"):
      case sym("fsqrt-s"):
      case sym("fmadd-s"):
      case sym("fmsub-s"):
      case sym("fcmp-s"):
      case sym("fmov-ss"):
      case sym("fcvt-ds"):
      case sym("fcvt-sd"):
      case sym("fcvt-sh"):
      case sym("fcvt-hs"):
      case sym("v-fcvtl-h"):
      case sym("v-fcvtl2-h"):
      case sym("v-fcvtn-h"):
      case sym("v-fcvtn2-h"):
      case sym("ldr-d"):
      case sym("ldur-d"):
      case sym("ldr-s"):
      case sym("ldur-s"):
      case sym("ldr-q"):
      case sym("ldur-q"):
      case sym("ldr-rd"):
      case sym("ldr-rs"):
      case sym("ldr-rq"):
      case sym("ldp-d-off"):
      case sym("ldp-q-off"):
      case sym("cnt-8b"):
      case sym("addv-8b"):
      case sym("v-add"):
      case sym("v-sub"):
      case sym("v-mul"):
      case sym("v-mla"):
      case sym("v-smin"):
      case sym("v-smax"):
      case sym("v-cmeq"):
      case sym("v-cmgt"):
      case sym("v-fadd"):
      case sym("v-fsub"):
      case sym("v-fmul"):
      case sym("v-fdiv"):
      case sym("v-fsqrt"):
      case sym("v-fmla"):
      case sym("v-fmls"):
      case sym("v-fcmeq"):
      case sym("v-fcmgt"):
      case sym("v-orr"):
      case sym("v-and"):
      case sym("v-eor"):
      case sym("v-bsl"):
      case sym("v-mov"):
      case sym("v-fcvtl"):
      case sym("v-fcvtl2"):
      case sym("v-sxtl"):
      case sym("v-rev32"):
      case sym("v-sha1c"):
      case sym("v-sha1p"):
      case sym("v-sha1m"):
      case sym("v-sha1su0"):
      case sym("v-sha1h"):
      case sym("v-sha1su1"):
      case sym("v-sha256h"):
      case sym("v-sha256h2"):
      case sym("v-sha256su0"):
      case sym("v-sha256su1"):
      case sym("v-smull-h8"):
      case sym("v-smull2-h8"):
      case sym("v-smull-s4"):
      case sym("v-smull2-s4"):
      case sym("v-addp-s4"):
      case sym("v-saddlp-s4"):
      case sym("v-sdot-s4"):
      case sym("v-ushr"):
      case sym("v-usra"):
      case sym("v-addv"):
      case sym("v-sminv"):
      case sym("v-smaxv"):
      case sym("v-addp-d"):
      case sym("v-faddp-d"):
      case sym("v-dup-elt"):
      case sym("v-dup-s"):
      case sym("v-dup-d"):
      case sym("v-movi0"):
      case sym("fmov-di"):
      case sym("align8"):
      case sym("align16"):
      case sym("align32"):
      case sym("zeros"):
      case sym("bytes"):
      case sym("u64"):
      case sym("u64-lbl"):
      case sym("addr"):
      {
        return xaBeA64PeepFpdMayDeriveP(tail(xs), ssm);
      }
      case sym("mov-rr"):
      case sym("mvn-r"):
      case sym("neg-r"):
      case sym("clz"):
      case sym("rbit"):
      case sym("rev"):
      case sym("rev32"):
      case sym("ror-i32"):
      case sym("ror-i64"):
      case sym("add-i"):
      case sym("sub-i"):
      case sym("add-i12"):
      case sym("sub-i12"):
      case sym("adds-i"):
      case sym("subs-i"):
      case sym("adds-i12"):
      case sym("subs-i12"):
      case sym("and-bm"):
      case sym("and-bm0"):
      case sym("orr-bm"):
      case sym("orr-bm0"):
      case sym("eor-bm"):
      case sym("eor-bm0"):
      case sym("ubfm"):
      case sym("sbfm"):
      {
        if (((nth(2n, ins) === 29n) &&
          (head(tail(ins)) < 29n) &&
          al_truthy(xaBeA64PeepFpdAlu1P(ins, op, 0n, ssm)))) {
          return true;
        } else {
          return xaBeA64PeepFpdMayDeriveP(tail(xs), ssm);
        }
      }
      case sym("add-r"):
      case sym("sub-r"):
      case sym("adds-r"):
      case sym("subs-r"):
      case sym("add-ext"):
      case sym("sub-ext"):
      case sym("add-r-lsl"):
      case sym("add-r-lsr"):
      case sym("add-r-asr"):
      case sym("sub-r-lsl"):
      case sym("sub-r-lsr"):
      case sym("sub-r-asr"):
      case sym("and-r"):
      case sym("bic-r"):
      case sym("orr-r"):
      case sym("eor-r"):
      case sym("orn-r"):
      case sym("and-r-lsl"):
      case sym("and-r-lsr"):
      case sym("and-r-asr"):
      case sym("orr-r-lsl"):
      case sym("orr-r-lsr"):
      case sym("orr-r-asr"):
      case sym("eor-r-lsl"):
      case sym("eor-r-lsr"):
      case sym("eor-r-asr"):
      case sym("mul"):
      case sym("smulh"):
      case sym("umulh"):
      case sym("sdiv"):
      case sym("udiv"):
      case sym("udiv32"):
      case sym("lslv"):
      case sym("lsrv"):
      case sym("asrv"):
      case sym("rorv"):
      case sym("rorv32"):
      case sym("csel"):
      case sym("csinc"):
      case sym("csinv"):
      case sym("csneg"):
      {
        if (((head(tail(ins)) < 29n) && ((nth(2n, ins) === 29n) || (nth(3n, ins) === 29n)))) {
          return true;
        } else {
          return xaBeA64PeepFpdMayDeriveP(tail(xs), ssm);
        }
      }
      case sym("madd"):
      case sym("msub"):
      {
        if (((head(tail(ins)) < 29n) &&
          ((nth(2n, ins) === 29n) || (nth(3n, ins) === 29n) || (nth(4n, ins) === 29n)))) {
          return true;
        } else {
          return xaBeA64PeepFpdMayDeriveP(tail(xs), ssm);
        }
      }
      case sym("str-x"):
      case sym("stur-x"):
      case sym("str-w"):
      case sym("stur-w"):
      case sym("str-h"):
      case sym("stur-h"):
      case sym("str-b"):
      case sym("stur-b"):
      case sym("stlr-x"):
      case sym("stlr-w"):
      case sym("stlr-h"):
      case sym("stlr-b"):
      case sym("str-rx"):
      case sym("str-rw"):
      case sym("str-rh"):
      case sym("str-rb"):
      {
        if (((head(tail(ins)) === 29n) && ((nth(2n, ins) === 29n) || (nth(2n, ins) === 31n)))) {
          return true;
        } else {
          return xaBeA64PeepFpdMayDeriveP(tail(xs), ssm);
        }
      }
      case sym("stlxr-x"):
      case sym("stlxr-w"):
      case sym("stlxr-h"):
      case sym("stlxr-b"):
      case sym("casal-x"):
      case sym("casal-w"):
      case sym("casal-h"):
      case sym("casal-b"):
      {
        if (((nth(2n, ins) === 29n) && ((nth(3n, ins) === 29n) || (nth(3n, ins) === 31n)))) {
          return true;
        } else {
          return xaBeA64PeepFpdMayDeriveP(tail(xs), ssm);
        }
      }
      case sym("ldaddal-x"):
      case sym("ldaddal-w"):
      case sym("ldaddal-h"):
      case sym("ldaddal-b"):
      case sym("swpal-x"):
      case sym("swpal-w"):
      case sym("swpal-h"):
      case sym("swpal-b"):
      case sym("ldsetal-x"):
      case sym("ldsetal-w"):
      case sym("ldclral-x"):
      case sym("ldclral-w"):
      {
        if (((nth(1n, ins) === 29n) && ((nth(3n, ins) === 29n) || (nth(3n, ins) === 31n)))) {
          return true;
        } else {
          return xaBeA64PeepFpdMayDeriveP(tail(xs), ssm);
        }
      }
      case sym("stp-off"):
      case sym("stp-pre"):
      {
        if (((!((head(tail(ins)) === 29n) && (nth(2n, ins) === 30n) && (nth(3n, ins) === 31n))) &&
          ((head(tail(ins)) === 29n) || (nth(2n, ins) === 29n)) &&
          ((nth(3n, ins) === 29n) || (nth(3n, ins) === 31n)))) {
          return true;
        } else {
          return xaBeA64PeepFpdMayDeriveP(tail(xs), ssm);
        }
      }
      case sym("adr-str-x"):
      case sym("msr-tpidr"):
      case sym("msr-sysreg"):
      {
        if ((head(tail(ins)) === 29n)) {
          return true;
        } else {
          return xaBeA64PeepFpdMayDeriveP(tail(xs), ssm);
        }
      }
      case sym("fmov-dx"):
      case sym("fmov-sx"):
      case sym("scvtf-dx"):
      {
        if ((nth(2n, ins) === 29n)) {
          return true;
        } else {
          return xaBeA64PeepFpdMayDeriveP(tail(xs), ssm);
        }
      }
      case sym("v-dup-gpr"):
      {
        if ((nth(3n, ins) === 29n)) {
          return true;
        } else {
          return xaBeA64PeepFpdMayDeriveP(tail(xs), ssm);
        }
      }
      default:
      {
        return true;
      }
    }
  }
}

/** Builds the frame-address tracker env for `xs` (nil when slot forwarding is off or no instruction can derive from `x29`). */
export function xaBeA64PeepFpdEnv(xs: unknown, ssm: unknown): unknown {
  if (((ssm >= 0n) || (!(al_truthy(xaBeA64PeepFpdMayDeriveP(xs, ssm)))))) {
    return null;
  } else {
    return xaBeA64PeepFpdFix(xs, [
      new Map(),
      0n,
      0n,
      xaBeA64PeepFpdAddrLbls(xs, new Map()),
      ((pairp(xs) && al_eq(head(head(xs)), sym("lbl"))) ? nth(1n, head(xs)) : null),
      null
    ], ssm, 64n);
  }
}

/**
 * Fold `(cset d cc); (and-r/orr-r xd a b)` into 1-insn `(csel xd other 31 cc)` / `(csinc xd other 31 (inv cc))`
 * when `other` is proven boolean (`(zext . 0)` in `ext-m`) and `d` is overwritten or dead in `tail`.
 */
export function xaBeA64PeepFoldCsetBitop(ins: unknown, ins1: unknown, tail_2: unknown, extM: unknown): unknown {
  const op1 = head(ins1);
  if ((!(al_eq(head(ins), sym("cset")) &&
    (al_eq(op1, sym("and-r")) || al_eq(op1, sym("orr-r"))) &&
    (xaBeA64CcCode(nth(2n, ins)) < 14n)))) {
    return null;
  } else {
    const d = nth(1n, ins);
    const cc = nth(2n, ins);
    const xd = nth(1n, ins1);
    const a = nth(2n, ins1);
    const b = nth(3n, ins1);
    const other = ((al_equal(a, d) && (!(al_equal(b, d)))) ? b : ((al_equal(b, d) && (!(al_equal(a, d)))) ? a : -1n));
    if (((d >= 0n) &&
      (d <= 28n) &&
      (xd >= 0n) &&
      (xd <= 28n) &&
      (other >= 0n) &&
      (other <= 28n) &&
      al_equal(xaBeA64PeepRegExt(other, extM), cons(sym("zext"), 0n)) &&
      ((xd === d) || al_truthy(xaBeA64PeepGprDeadInP(tail_2, d, 16n))))) {
      if (al_eq(op1, sym("and-r"))) {
        return [sym("csel"), xd, other, 31n, cc];
      } else {
        return [sym("csinc"), xd, other, 31n, xaBeA64InvertCc(cc)];
      }
    } else {
      return null;
    }
  }
}

/**
 * Fold two equality compares against constants differing in exactly one bit `(A ^ B == 1 << k)`:
 * 1) `cmp r, A; b.eq L; cmp r, B; b.eq L`       -> `orr x16, r, #(1<<k); cmp x16, #(A|B); b.eq L`
 * 2) `cmp r, A; b.eq L_in; cmp r, B; b.ne L_out; L_in:` -> `orr x16, r, #(1<<k); cmp x16, #(A|B); b.ne L_out`
 */
export function xaBeA64PeepFoldCmp1bit(r: unknown, a: unknown, r1: unknown, flagM: unknown, x16OkP: unknown, copyM: unknown): unknown {
  if (((!al_truthy(x16OkP)) ||
    (flagM === null) ||
    (r < 0n) ||
    (r > 28n) ||
    (r === 16n) ||
    (a < 0n) ||
    (a > 4095n) ||
    (!(pairp(r1) && pairp(tail(r1)) && pairp(tail(tail(r1))))))) {
    return null;
  } else {
    const b1 = nth(0n, r1);
    const c2 = nth(1n, r1);
    const b2 = nth(2n, r1);
    const tail_2 = tail(tail(tail(r1)));
    if ((!(al_eq(head(b1), sym("bcond")) &&
      (al_equal(nth(1n, b1), "eq") || al_equal(nth(1n, b1), "e")) &&
      al_eq(head(c2), sym("cmp-i")) &&
      (xaBeA64PeepCpReg(nth(1n, c2), copyM) === r) &&
      (nth(2n, c2) >= 0n) &&
      (nth(2n, c2) <= 4095n) &&
      al_eq(head(b2), sym("bcond"))))) {
      return null;
    } else {
      const b = nth(2n, c2);
      const diff = (a ^ b);
      const k = ((diff === 1n) ? 0n : xaBeA64ImmPow2K(diff));
      const hi = (a | b);
      const l1 = nth(2n, b1);
      const cc2 = nth(1n, b2);
      const l2 = nth(2n, b2);
      if (((k < 0n) || (k > 11n) || (hi > 4095n))) {
        return null;
      } else {
        const orrIns = [sym("orr-bm"), 16n, r, (al_wrap((64n - k)) & 63n), 0n];
        const cmpIns = [sym("cmp-i"), 16n, hi];
        if (((al_equal(cc2, "eq") || al_equal(cc2, "e")) &&
          al_equal(l1, l2) &&
          al_truthy(xaBeA64PeepFlagsDeadBothP(tail_2, l1, flagM)) &&
          al_truthy(xaBeA64PeepX16DeadTailP(tail_2, x16OkP, 12n)))) {
          return cons(orrIns, cons(cmpIns, cons([sym("bcond"), "eq", l1], tail_2)));
        } else if ((al_equal(cc2, "ne") &&
          al_truthy(xaBeA64PeepLeadingLblP(tail_2, l1)) &&
          al_truthy(xaBeA64PeepFlagsDeadBothP(tail_2, l2, flagM)) &&
          al_truthy(xaBeA64PeepX16DeadTailP(tail_2, x16OkP, 12n)))) {
          return cons(orrIns, cons(cmpIns, cons([sym("bcond"), "ne", l2], tail_2)));
        } else {
          return null;
        }
      }
    }
  }
}

/** True when `ins` is a straight-line non-flag-touching op safe to factor out of an identical-tail branch diamond. */
// local
function xaBeA64PeepTdSOkP(ins: unknown): unknown {
  switch (head(ins)) {
    case sym("mov-rr"):
    case sym("movz"):
    case sym("movn"):
    case sym("movk"):
    case sym("add-i"):
    case sym("sub-i"):
    case sym("add-i12"):
    case sym("sub-i12"):
    case sym("add-r"):
    case sym("sub-r"):
    case sym("add-r-lsl"):
    case sym("add-r-lsr"):
    case sym("add-r-asr"):
    case sym("sub-r-lsl"):
    case sym("sub-r-lsr"):
    case sym("sub-r-asr"):
    case sym("and-r"):
    case sym("bic-r"):
    case sym("orr-r"):
    case sym("eor-r"):
    case sym("orn-r"):
    case sym("and-bm"):
    case sym("and-bm0"):
    case sym("orr-bm"):
    case sym("orr-bm0"):
    case sym("eor-bm"):
    case sym("eor-bm0"):
    case sym("ubfm"):
    case sym("sbfm"):
    case sym("neg-r"):
    case sym("mvn-r"):
    case sym("adr-lbl"):
    case sym("adr-lbl-add"):
    case sym("adr-ldr-x"):
    case sym("ldr-x"):
    case sym("ldur-x"):
    case sym("str-x"):
    case sym("stur-x"):
    case sym("fmov-dd"):
    case sym("fmov-di"):
    case sym("v-movi0"):
    case sym("v-mov"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** True when `ins` is safe inside the hoisted test block `T` of a tail-diamond (no labels, calls, far branches, or frame/TC stores). */
// local
function xaBeA64PeepTdTOkP(ins: unknown, tgt: unknown): unknown {
  const op = head(ins);
  if (al_truthy((() => {
    switch (op) {
      case sym("lbl"):
      case sym("b"):
      case sym("b-far"):
      case sym("bl"):
      case sym("blr"):
      case sym("br"):
      case sym("ret"):
      case sym("brk"):
      case sym("svc"):
      case sym("hvc"):
      case sym("smc"):
      case sym("stp-pre"):
      case sym("ldp-post"):
      case sym("bcond-far"):
      case sym("cbz-far"):
      case sym("cbnz-far"):
      case sym("tbz-far"):
      case sym("tbnz-far"):
      {
        return true;
      }
      default:
      {
        return null;
      }
    }
  })())) {
    return null;
  } else if ((al_eq(op, sym("bcond")) ||
    al_eq(op, sym("cbz")) ||
    al_eq(op, sym("cbnz")) ||
    al_eq(op, sym("tbz")) ||
    al_eq(op, sym("tbnz")))) {
    return al_bool((!(al_equal(xaBeA64PeepBrTgt(ins), tgt))));
  } else if (al_truthy((() => {
    switch (op) {
      case sym("str-x"):
      case sym("stur-x"):
      case sym("str-w"):
      case sym("stur-w"):
      case sym("str-h"):
      case sym("stur-h"):
      case sym("str-b"):
      case sym("stur-b"):
      case sym("str-d"):
      case sym("stur-d"):
      case sym("str-s"):
      case sym("stur-s"):
      case sym("str-q"):
      case sym("stur-q"):
      {
        return (al_equal(nth(2n, ins), 29n) || (al_equal(nth(2n, ins), 28n) || al_equal(nth(2n, ins), 31n)));
      }
      case sym("stp-off"):
      case sym("stp-d-off"):
      case sym("stp-q-off"):
      {
        return (al_equal(nth(3n, ins), 29n) || (al_equal(nth(3n, ins), 28n) || al_equal(nth(3n, ins), 31n)));
      }
      default:
      {
        return null;
      }
    }
  })())) {
    return null;
  } else {
    return true;
  }
}

/** Extract `(list seq-s ljoin after-mid)` from `r1` matching `S(0..4); (b ljoin); (lbl tgt)`. */
// local
function xaBeA64PeepTdTakeS(xs: unknown, tgt: unknown, rem: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((al_eq(head(head(xs)), sym("b")) &&
    pairp(tail(xs)) &&
    al_eq(head(head(tail(xs))), sym("lbl")) &&
    al_equal(nth(1n, head(tail(xs))), tgt) &&
    (!(al_equal(nth(1n, head(xs)), tgt))))) {
    return [reverse(acc), nth(1n, head(xs)), tail(tail(xs))];
  } else if (((rem <= 0n) || (!al_truthy(xaBeA64PeepTdSOkP(head(xs)))))) {
    return null;
  } else {
    return xaBeA64PeepTdTakeS(tail(xs), tgt, al_wrap((rem - 1n)), cons(head(xs), acc));
  }
}

/** Match exact prefix `seq` at the front of `xs`, returning the suffix after `seq`, or `'no`. */
// local
function xaBeA64PeepTdMatchSeq(xs: unknown, seq: unknown): unknown {
  if ((seq === null)) {
    return xs;
  } else if (((xs === null) || (!(al_equal(head(xs), head(seq)))))) {
    return sym("no");
  } else {
    return xaBeA64PeepTdMatchSeq(tail(xs), tail(seq));
  }
}

/** Scan `1..6` test insns `T` at `after-mid` for a duplicate `seq-s` followed by `(b ljoin)` or `(lbl ljoin)`. */
// local
function xaBeA64PeepTdScanT(xs: unknown, br: unknown, tgt: unknown, seqS: unknown, ljoin: unknown, rem: unknown, tAcc: unknown): unknown {
  if (((xs === null) || (rem <= 0n) || (!(al_truthy(xaBeA64PeepTdTOkP(head(xs), tgt)))))) {
    return null;
  } else {
    const t1 = cons(head(xs), tAcc);
    const nxt = tail(xs);
    const aft = xaBeA64PeepTdMatchSeq(nxt, seqS);
    if (((!(al_eq(aft, sym("no")))) &&
      ((pairp(aft) && al_eq(head(head(aft)), sym("b")) && al_equal(nth(1n, head(aft)), ljoin)) ||
        al_truthy(xaBeA64PeepLeadingLblP(aft, ljoin))))) {
      if ((!(seqS === null))) {
        return cons(xaBeA64PeepInvertBr(br, tgt), xaAppendFast(reverse(t1), cons([sym("lbl"), tgt], nxt)));
      } else if (al_truthy(xaBeX64PeepLocalLblP(ljoin))) {
        return cons(xaBeA64PeepInvertBr(br, ljoin), xaAppendFast(reverse(t1), aft));
      } else {
        return null;
      }
    } else {
      return xaBeA64PeepTdScanT(nxt, br, tgt, seqS, ljoin, al_wrap((rem - 1n)), t1);
    }
  }
}

/**
 * True when `xs` (`seq-s` of a tail-diamond) has no upward-exposed read of AArch64 IP0/IP1 scratch `x16`/`x17`
 * (mask `196608`), treating `movk` as read+write so factoring `seq-s` below `(lbl tgt)` never leaves `x16`/`x17` live across a label.
 */
// local
function xaBeA64PeepTdSNoX1617UeP(xs: unknown, defd: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const ud = xaBeA64PeepLiveUd(ins, 477630463n, 477626369n, null);
    const u = (ud & 536870911n);
    const d = (al_eq(op, sym("movk")) ? xaBeA64PeepGbit(nth(1n, ins)) : (ud >> 29n));
    if (((ud === 536870911n) || (!(((u & (defd ^ 536870911n)) & 196608n) === 0n)))) {
      return null;
    } else {
      return xaBeA64PeepTdSNoX1617UeP(tail(xs), (defd | d));
    }
  }
}

/**
 * Hoist an identical-tail branch diamond (`br L_mid; S; b L_j; L_mid: T; S; (b|lbl) L_j`) into
 * `(inv br) L_mid; T; L_mid: S; (b|lbl) L_j`, eliminating duplicate edge copies and an unconditional branch.
 */
export function xaBeA64PeepFoldTailDiamond(br: unknown, r1: unknown, tgt: unknown, refM: unknown, backM: unknown): unknown {
  if (((refM === null) ||
    (!al_truthy(xaBeX64PeepLocalLblP(tgt))) ||
    (!(al_equal((refM.get(tgt) ?? null), 1n))) ||
    backM.has(tgt) ||
    (xaBeA64PeepInvertBr(br, tgt) === null))) {
    return null;
  } else {
    const sp = xaBeA64PeepTdTakeS(r1, tgt, 4n, null);
    if (((sp === null) || (!(al_truthy(xaBeA64PeepTdSNoX1617UeP(nth(0n, sp), 0n)))))) {
      return null;
    } else {
      return xaBeA64PeepTdScanT(nth(2n, sp), br, tgt, nth(0n, sp), nth(1n, sp), 6n, null);
    }
  }
}

/** True when `op` is a vector/word reg-indexed load/store safe for `(idx, 11)` payload-offset sharing (excludes byte `xstr` loads). */
// local
function xaBeA64PostIdx11OpP(op: unknown): unknown {
  switch (op) {
    case sym("ldr-rd"):
    case sym("str-rd"):
    case sym("ldr-rs"):
    case sym("str-rs"):
    case sym("ldr-rx"):
    case sym("str-rx"):
    case sym("ldr-rw"):
    case sym("str-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rq"):
    case sym("str-rq"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** True when `(add-i 16 base 11); (op rt 16 idx 0)` is an unscaled vector-payload indexed access with non-`x16` base/idx/dest. */
// local
function xaBeA64PostIdx11PairP(i0: unknown, i1: unknown): unknown {
  return (
    al_eq(head(i0), sym("add-i"))
      ? (
        al_equal(nth(1n, i0), 16n)
          ? (
            al_equal(nth(3n, i0), 11n)
              ? (
                al_truthy((() => {
                  const b = nth(2n, i0);
                  return (al_bool((b >= 0n)) && (al_bool((b <= 28n)) && al_bool((!(b === 16n)))));
                })())
                  ? (
                    al_truthy(xaBeA64PostIdx11OpP(head(i1)))
                      ? (
                        al_equal(nth(2n, i1), 16n)
                          ? (
                            al_equal(nth(4n, i1), 0n)
                              ? (
                                al_truthy((() => {
                                  const idx = nth(3n, i1);
                                  return (al_bool((idx >= 0n)) && (al_bool((idx <= 28n)) && al_bool((!(idx === 16n)))));
                                })())
                                  ? (
                                    al_bool((!(al_truthy((() => {
                                      switch (head(i1)) {
                                        case sym("ldr-rx"):
                                        case sym("ldr-rw"):
                                        case sym("ldrsw-rx"):
                                        case sym("str-rx"):
                                        case sym("str-rw"):
                                        {
                                          return true;
                                        }
                                        default:
                                        {
                                          return null;
                                        }
                                      }
                                    })())))) ||
                                    al_bool((!(al_equal(nth(1n, i1), 16n))))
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
 * Collect a straight-line run of instructions sharing `(add-i 16 idx 11)` across `>= 2` `(add-i 16 base 11); (op rt 16 idx 0)` pairs.
 * Returns `(list cnt rev-out tail)` where `rev-out` holds rewritten instructions (after the leading `(add-i 16 idx 11)`).
 */
// local
function xaBeA64PostIdx11Run(xs: unknown, idx: unknown, cnt: unknown, revOut: unknown): unknown {
  if ((xs === null)) {
    return [cnt, revOut, null];
  } else if ((pairp(tail(xs)) &&
    al_truthy(xaBeA64PostIdx11PairP(head(xs), head(tail(xs)))) &&
    al_equal(nth(3n, head(tail(xs))), idx))) {
    const i0 = head(xs);
    const i1 = head(tail(xs));
    const ni1 = [head(i1), nth(1n, i1), nth(2n, i0), 16n, 0n];
    const tail_2 = tail(tail(xs));
    const killsIdx = (
      al_truthy((() => {
        switch (head(i1)) {
          case sym("ldr-rx"):
          case sym("ldr-rw"):
          case sym("ldrsw-rx"):
          {
            return true;
          }
          default:
          {
            return null;
          }
        }
      })())
        ? al_equal(nth(1n, i1), idx)
        : null
    );
    if (al_truthy(killsIdx)) {
      return [al_wrap((cnt + 1n)), cons(ni1, revOut), tail_2];
    } else {
      return xaBeA64PostIdx11Run(tail_2, idx, al_wrap((cnt + 1n)), cons(ni1, revOut));
    }
  } else {
    const ins = head(xs);
    const op = head(ins);
    const ud = xaBeA64PeepLiveUd(ins, 477630463n, 477626369n, null);
    const u = (ud & 536870911n);
    const d = (al_eq(op, sym("movk")) ? xaBeA64PeepGbit(nth(1n, ins)) : (ud >> 29n));
    if ((al_eq(op, sym("lbl")) ||
      al_eq(op, sym("b")) ||
      al_eq(op, sym("b-far")) ||
      al_eq(op, sym("bcond")) ||
      al_eq(op, sym("bcond-far")) ||
      al_eq(op, sym("cbz")) ||
      al_eq(op, sym("cbnz")) ||
      al_eq(op, sym("tbz")) ||
      al_eq(op, sym("tbnz")) ||
      al_eq(op, sym("bl")) ||
      al_eq(op, sym("blr")) ||
      al_eq(op, sym("br")) ||
      al_eq(op, sym("ret")) ||
      al_eq(op, sym("brk")) ||
      al_eq(op, sym("svc")) ||
      (!(((u | d) & 65536n) === 0n)) ||
      (!((d & xaBeA64PeepGbit(idx)) === 0n)))) {
      return [cnt, revOut, xs];
    } else {
      return xaBeA64PostIdx11Run(tail(xs), idx, cnt, cons(ins, revOut));
    }
  }
}

/** Share `(add-i 16 idx 11)` across multi-array indexed vector loads/stores within one basic block `fwd` (live-out `lout`). */
export function xaBeA64PostShareIdx11Blk(fwd: unknown, lout: unknown, acc: unknown, chg: unknown): unknown {
  if ((fwd === null)) {
    return cons(chg, reverse(acc));
  } else if ((pairp(tail(fwd)) && al_truthy(xaBeA64PostIdx11PairP(head(fwd), head(tail(fwd)))))) {
    const idx = nth(3n, head(tail(fwd)));
    const run = xaBeA64PostIdx11Run(fwd, idx, 0n, null);
    const cnt = nth(0n, run);
    const revOut = nth(1n, run);
    const tail_2 = nth(2n, run);
    if (((cnt >= 2n) && al_truthy(xaBeA64PostX16DeadBlkP(tail_2, lout)))) {
      return xaBeA64PostShareIdx11Blk(tail_2, lout, xaAppendFast(revOut, cons([sym("add-i"), 16n, idx, 11n], acc)), true);
    } else {
      return xaBeA64PostShareIdx11Blk(tail(fwd), lout, cons(head(fwd), acc), chg);
    }
  } else {
    return xaBeA64PostShareIdx11Blk(tail(fwd), lout, cons(head(fwd), acc), chg);
  }
}

/** True when `mid` is flag-neutral, straight-line, and neither reads nor writes GPR bit `rbit` (and never writes `extra-wbit`). */
// local
function xaBeA64PostCsetMidOkP(mid: unknown, rbit: unknown, extraWbit: unknown): unknown {
  const op = head(mid);
  if ((al_truthy(xaBeA64PeepFlagSinkP(op)) ||
    al_truthy(xaBeA64PeepFlagReaderP(op)) ||
    al_truthy((() => {
      switch (op) {
        case sym("lbl"):
        case sym("b"):
        case sym("b-far"):
        case sym("cbz"):
        case sym("cbz-far"):
        case sym("cbnz"):
        case sym("cbnz-far"):
        case sym("tbz"):
        case sym("tbz-far"):
        case sym("tbnz"):
        case sym("tbnz-far"):
        case sym("br"):
        case sym("ret"):
        case sym("brk"):
        case sym("svc"):
        case sym("hvc"):
        case sym("smc"):
        case sym("adcs"):
        case sym("adc"):
        case sym("msr-sysreg"):
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })()))) {
    return null;
  } else {
    const ud = xaBeA64PeepLiveUd(mid, 477630463n, 477626369n, null);
    const u = (ud & 536870911n);
    const d = (ud >> 29n);
    return (
      al_bool((((u | d) & rbit) === 0n)) &&
      (al_bool((extraWbit === 0n)) || al_bool(((d & extraWbit) === 0n)))
    );
  }
}

/**
 * Scan backward up to `fuel` neutral instructions in `rev-tail` for `(cset r cc)` or 1-bit `(and-bm r rn immr 0)`.
 * Returns `(cons new-br-op remaining-rev-without-def)` or nil.
 */
// local
function xaBeA64PostFindCsetDef(revTail: unknown, bop: unknown, r: unknown, rbit: unknown, tgt: unknown, fuel: unknown, midsFwd: unknown): unknown {
  if (((revTail === null) || (fuel < 0n))) {
    return null;
  } else {
    const ins = head(revTail);
    const op = head(ins);
    if ((al_eq(op, sym("cset")) && al_equal(nth(1n, ins), r) && (xaBeA64CcCode(nth(2n, ins)) < 14n))) {
      const cc = (al_eq(bop, sym("cbz")) ? xaBeA64InvertCc(nth(2n, ins)) : nth(2n, ins));
      return cons([sym("bcond"), cc, tgt], xaRevPrepend(midsFwd, tail(revTail)));
    } else if ((al_eq(op, sym("and-bm")) &&
      al_equal(nth(1n, ins), r) &&
      al_equal(nth(4n, ins), 0n) &&
      (nth(2n, ins) < 31n) &&
      ((midsFwd === null) ||
        ((nth(2n, ins) >= 0n) &&
          (nth(2n, ins) <= 28n) &&
          al_truthy(xaBeA64PostMidsNoWriteP(midsFwd, xaBeA64PeepGbit(nth(2n, ins)))))))) {
      const bit = (al_wrap((64n - nth(3n, ins))) & 63n);
      return cons(
        [(al_eq(bop, sym("cbz")) ? sym("tbz") : sym("tbnz")), nth(2n, ins), bit, tgt],
        xaRevPrepend(midsFwd, tail(revTail))
      );
    } else if (((fuel > 0n) && al_truthy(xaBeA64PostCsetMidOkP(ins, rbit, 0n)))) {
      return xaBeA64PostFindCsetDef(tail(revTail), bop, r, rbit, tgt, al_wrap((fuel - 1n)), cons(ins, midsFwd));
    } else {
      return null;
    }
  }
}

/** True when no instruction in `mids` writes any GPR in bitmask `wbit`. */
// local
function xaBeA64PostMidsNoWriteP(mids: unknown, wbit: unknown): unknown {
  if (((mids === null) || (wbit === 0n))) {
    return true;
  } else if (al_truthy((() => {
    const m = head(mids);
    const ud = xaBeA64PeepLiveUd(m, 477630463n, 477626369n, null);
    const d = (al_eq(head(m), sym("movk")) ? xaBeA64PeepGbit(nth(1n, m)) : ((ud === 536870911n) ? 536870911n : (ud >> 29n)));
    return al_bool((!((d & wbit) === 0n)));
  })())) {
    return null;
  } else {
    return xaBeA64PostMidsNoWriteP(tail(mids), wbit);
  }
}

/** True when NZCV flags are proven dead entering the fallthrough block `next-fwd` (`nil` = end of function). */
// local
function xaBeA64PostFlagsDeadFtP(nextFwd: unknown, flagM: unknown): unknown {
  if ((nextFwd === null)) {
    return true;
  } else if (al_eq(head(head(nextFwd)), sym("lbl"))) {
    const l = nth(1n, head(nextFwd));
    return (
      ((!(flagM === null)) && flagM.has(l))
        ? true
        : xaBeA64PeepFlagsDeadBlkP(xaBeA64PeepFirstNonlblTail(nextFwd), flagM, 16n)
    );
  } else {
    return xaBeA64PeepFlagsDeadBlkP(nextFwd, flagM, 16n);
  }
}

/** Advance 29-bit `b1` (`{0, 1}` boolean) GPR bitmask across one AArch64 IR instruction `ins`. */
// local
function xaBeA64PostB1Step(ins: unknown, b1m: unknown): unknown {
  const op = head(ins);
  const ud = xaBeA64PeepLiveUd(ins, 477630463n, 477626369n, null);
  const d = (al_eq(op, sym("movk")) ? xaBeA64PeepGbit(nth(1n, ins)) : ((al_eq(op, sym("bl")) || al_eq(op, sym("blr"))) ? ((ud >> 29n) | 262144n) : ((ud === 536870911n) ? 536870911n : (ud >> 29n))));
  const b1a = (b1m & (536870911n ^ d));
  if ((al_eq(op, sym("cset")) && (nth(1n, ins) < 29n))) {
    return (b1a | xaBeA64PeepGbit(nth(1n, ins)));
  } else if ((al_eq(op, sym("movz")) &&
    (nth(1n, ins) < 29n) &&
    (nth(3n, ins) === 0n) &&
    (nth(2n, ins) >= 0n) &&
    (nth(2n, ins) <= 1n))) {
    return (b1a | xaBeA64PeepGbit(nth(1n, ins)));
  } else if ((al_eq(op, sym("and-bm")) &&
    (nth(1n, ins) < 29n) &&
    (nth(3n, ins) === 0n) &&
    (nth(4n, ins) === 0n))) {
    return (b1a | xaBeA64PeepGbit(nth(1n, ins)));
  } else if ((al_eq(op, sym("eor-bm")) &&
    (nth(1n, ins) < 29n) &&
    (nth(3n, ins) === 0n) &&
    (nth(4n, ins) === 0n) &&
    (nth(2n, ins) < 29n) &&
    (!((b1m & xaBeA64PeepGbit(nth(2n, ins))) === 0n)))) {
    return (b1a | xaBeA64PeepGbit(nth(1n, ins)));
  } else if ((al_eq(op, sym("mov-rr")) &&
    (nth(1n, ins) < 29n) &&
    (nth(2n, ins) < 29n) &&
    (!((b1m & xaBeA64PeepGbit(nth(2n, ins))) === 0n)))) {
    return (b1a | xaBeA64PeepGbit(nth(1n, ins)));
  } else if ((al_eq(op, sym("and-r")) &&
    (nth(1n, ins) < 29n) &&
    (((nth(2n, ins) < 29n) && (!((b1m & xaBeA64PeepGbit(nth(2n, ins))) === 0n))) ||
      ((nth(3n, ins) < 29n) && (!((b1m & xaBeA64PeepGbit(nth(3n, ins))) === 0n)))))) {
    return (b1a | xaBeA64PeepGbit(nth(1n, ins)));
  } else if (((al_eq(op, sym("orr-r")) || al_eq(op, sym("eor-r"))) &&
    (nth(1n, ins) < 29n) &&
    (nth(2n, ins) < 29n) &&
    (nth(3n, ins) < 29n) &&
    (!((b1m & xaBeA64PeepGbit(nth(2n, ins))) === 0n)) &&
    (!((b1m & xaBeA64PeepGbit(nth(3n, ins))) === 0n)))) {
    return (b1a | xaBeA64PeepGbit(nth(1n, ins)));
  } else if ((al_eq(op, sym("csel")) &&
    (nth(1n, ins) < 29n) &&
    ((nth(2n, ins) === 31n) ||
      ((nth(2n, ins) < 29n) && (!((b1m & xaBeA64PeepGbit(nth(2n, ins))) === 0n)))) &&
    ((nth(3n, ins) === 31n) ||
      ((nth(3n, ins) < 29n) && (!((b1m & xaBeA64PeepGbit(nth(3n, ins))) === 0n)))))) {
    return (b1a | xaBeA64PeepGbit(nth(1n, ins)));
  } else if ((al_eq(op, sym("csinc")) &&
    (nth(1n, ins) < 29n) &&
    (nth(3n, ins) === 31n) &&
    ((nth(2n, ins) === 31n) ||
      ((nth(2n, ins) < 29n) && (!((b1m & xaBeA64PeepGbit(nth(2n, ins))) === 0n)))))) {
    return (b1a | xaBeA64PeepGbit(nth(1n, ins)));
  } else {
    return b1a;
  }
}

/** Track `b1` (`{0, 1}`) GPR bitmask forward over `n` instructions of `fwd`. */
// local
function xaBeA64PostB1Mask(fwd: unknown, n: unknown, b1m: unknown): unknown {
  if (((fwd === null) || (n <= 0n))) {
    return b1m;
  } else {
    return xaBeA64PostB1Mask(tail(fwd), al_wrap((n - 1n)), xaBeA64PostB1Step(head(fwd), b1m));
  }
}

/** Meet outgoing `b1` mask `out` into successor block `sid` of map `bm` (first visit sets `out`, else bitwise AND). */
// local
function xaBeA64PostB1Meet(bm: unknown, sid: unknown, out: unknown, chg: unknown): unknown {
  if (((sid === null) || (sid < 0n))) {
    return cons(chg, bm);
  } else {
    const prev = (bm.get(sid) ?? null);
    if ((prev === null)) {
      return cons(true, mapPut(bm, sid, out));
    } else if (((prev & out) === prev)) {
      return cons(chg, bm);
    } else {
      return cons(true, mapPut(bm, sid, (prev & out)));
    }
  }
}

/** Meet `out` into all local branch targets `tgts` via `lbl-m`. */
// local
function xaBeA64PostB1MeetTgts(tgts: unknown, lblM: unknown, out: unknown, bm: unknown, chg: unknown): unknown {
  if ((tgts === null)) {
    return cons(chg, bm);
  } else {
    const sid = (lblM.get(head(tgts)) ?? null);
    const r = xaBeA64PostB1Meet(bm, sid, out, chg);
    return xaBeA64PostB1MeetTgts(tail(tgts), lblM, out, tail(r), head(r));
  }
}

/** One forward sweep of cross-block `b1` dataflow across `bvec[i..n)`. */
// local
function xaBeA64PostB1Sweep(bvec: unknown, i: unknown, n: unknown, lblM: unknown, bm: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons(chg, bm);
  } else {
    const cur = (bm.get(i) ?? null);
    if ((cur === null)) {
      return xaBeA64PostB1Sweep(bvec, al_wrap((i + 1n)), n, lblM, bm, chg);
    } else {
      const blk = al_vec_ref(bvec, i);
      const fwd = reverse(nth(1n, blk));
      const out = xaBeA64PostB1Mask(fwd, xaListLen(fwd), cur);
      const r1 = (
        (al_truthy(nth(6n, blk)) && (al_wrap((i + 1n)) < n))
          ? xaBeA64PostB1Meet(bm, al_wrap((i + 1n)), out, chg)
          : cons(chg, bm)
      );
      const r2 = xaBeA64PostB1MeetTgts(nth(4n, blk), lblM, out, tail(r1), head(r1));
      return xaBeA64PostB1Sweep(bvec, al_wrap((i + 1n)), n, lblM, tail(r2), head(r2));
    }
  }
}

/**
 * Bounded forward fixpoint solving per-block entry `b1` (`{0, 1}`) GPR bitmasks (`bm[0] = 0`);
 * fails closed to `nil` (empty masks) if the iteration bound expires before convergence.
 */
export function xaBeA64PostB1Solve(bvec: unknown, lblM: unknown, bm: unknown, rem: unknown): unknown {
  if ((rem <= 0n)) {
    return null;
  } else {
    const r = xaBeA64PostB1Sweep(bvec, 0n, al_len(bvec), lblM, bm, null);
    if (al_truthy(head(r))) {
      return xaBeA64PostB1Solve(bvec, lblM, tail(r), al_wrap((rem - 1n)));
    } else {
      return tail(r);
    }
  }
}

/** Compute forward list of per-instruction `live-after` GPR bitmasks from reversed block instructions `rev-ins` and `lout`. */
// local
function xaBeA64PostLiveAfter(revIns: unknown, live: unknown, callUseM: unknown, acc: unknown): unknown {
  if ((revIns === null)) {
    return acc;
  } else {
    const ins = head(revIns);
    const ud = xaBeA64PeepLiveUd(ins, 477630463n, 477626369n, callUseM);
    const u = (ud & 536870911n);
    const d = (ud >> 29n);
    const lprev = (u | (live & (536870911n ^ d)));
    return xaBeA64PostLiveAfter(tail(revIns), lprev, callUseM, cons(live, acc));
  }
}

/** Try exact-liveness `(sbfm d s 63 63); (eor-r xd x d); (sub-r xd xd d)` -> `(eor-r-asr xd x s 63); (sub-r-asr xd xd s 63)`. */
// local
function xaBeA64PostTryAsr63Neg(i0: unknown, i1: unknown, i2: unknown, la2: unknown): unknown {
  if ((!(al_eq(head(i0), sym("sbfm")) &&
    al_equal(nth(3n, i0), 63n) &&
    al_equal(nth(4n, i0), 63n) &&
    al_eq(head(i1), sym("eor-r")) &&
    al_eq(head(i2), sym("sub-r"))))) {
    return null;
  } else {
    const d = nth(1n, i0);
    const s = nth(2n, i0);
    const xd = nth(1n, i1);
    const a = nth(2n, i1);
    const b = nth(3n, i1);
    const x = ((al_equal(a, d) && (!(al_equal(b, d)))) ? b : ((al_equal(b, d) && (!(al_equal(a, d)))) ? a : -1n));
    if (((d >= 0n) &&
      (d <= 28n) &&
      (s >= 0n) &&
      (s <= 28n) &&
      (xd >= 0n) &&
      (xd <= 28n) &&
      (x >= 0n) &&
      (x <= 28n) &&
      (!(xd === d)) &&
      (!(xd === s)) &&
      al_equal(nth(1n, i2), xd) &&
      al_equal(nth(2n, i2), xd) &&
      al_equal(nth(3n, i2), d) &&
      ((la2 & xaBeA64PeepGbit(d)) === 0n))) {
      return [[sym("eor-r-asr"), xd, x, s, 63n], [sym("sub-r-asr"), xd, xd, s, 63n]];
    } else {
      return null;
    }
  }
}

/**
 * Intra-block exact-liveness fold of:
 * 1) `(cset d cc); (and-r/orr-r xd other d)` -> `(csel/csinc xd other 31 cc/inv)`;
 * 2) `(sbfm d s 63 63); (eor-r xd x d); (sub-r xd xd d)` -> `(eor-r-asr xd x s 63); (sub-r-asr xd xd s 63)`;
 * 3) `(ubfm/sbfm d s ...); (alu/cmp/tst ...)` -> shifted-reg op when `d` is dead in `live-after`.
 */
// local
function xaBeA64PostCsetBitopLoop(fwd: unknown, lafts: unknown, b1m: unknown, acc: unknown, chg: unknown): unknown {
  if ((fwd === null)) {
    return cons(chg, reverse(acc));
  } else if ((pairp(tail(fwd)) &&
    al_eq(head(head(fwd)), sym("cset")) &&
    al_truthy((() => {
      const op1 = head(head(tail(fwd)));
      return (al_eq(op1, sym("and-r")) || al_eq(op1, sym("orr-r")));
    })()))) {
    const i0 = head(fwd);
    const i1 = head(tail(fwd));
    const d = nth(1n, i0);
    const cc = nth(2n, i0);
    const op1 = head(i1);
    const xd = nth(1n, i1);
    const a = nth(2n, i1);
    const b = nth(3n, i1);
    const other = ((al_equal(a, d) && (!(al_equal(b, d)))) ? b : ((al_equal(b, d) && (!(al_equal(a, d)))) ? a : -1n));
    const la1 = head(tail(lafts));
    if (((d >= 0n) &&
      (d <= 28n) &&
      (xd >= 0n) &&
      (xd <= 28n) &&
      (other >= 0n) &&
      (other <= 28n) &&
      (xaBeA64CcCode(cc) < 14n) &&
      (!((b1m & xaBeA64PeepGbit(other)) === 0n)) &&
      ((xd === d) || ((la1 & xaBeA64PeepGbit(d)) === 0n)))) {
      const ni = (
        al_eq(op1, sym("and-r"))
          ? [sym("csel"), xd, other, 31n, cc]
          : [sym("csinc"), xd, other, 31n, xaBeA64InvertCc(cc)]
      );
      const b1n = xaBeA64PostB1Step(ni, b1m);
      return xaBeA64PostCsetBitopLoop(tail(tail(fwd)), tail(tail(lafts)), b1n, cons(ni, acc), true);
    } else {
      return xaBeA64PostCsetBitopLoop(tail(fwd), tail(lafts), xaBeA64PostB1Step(i0, b1m), cons(i0, acc), chg);
    }
  } else if ((pairp(tail(fwd)) &&
    pairp(tail(tail(fwd))) &&
    al_eq(head(head(fwd)), sym("sbfm")) &&
    al_truthy((() => {
      const an = xaBeA64PostTryAsr63Neg(head(fwd), head(tail(fwd)), head(tail(tail(fwd))), head(tail(tail(lafts))));
      return al_bool((!(an === null)));
    })()))) {
    const an = xaBeA64PostTryAsr63Neg(head(fwd), head(tail(fwd)), head(tail(tail(fwd))), head(tail(tail(lafts))));
    const b1a = xaBeA64PostB1Step(nth(0n, an), b1m);
    const b1b = xaBeA64PostB1Step(nth(1n, an), b1a);
    return xaBeA64PostCsetBitopLoop(tail(tail(tail(fwd))), tail(tail(tail(lafts))), b1b, cons(nth(1n, an), cons(nth(0n, an), acc)), true);
  } else if ((pairp(tail(fwd)) &&
    (al_eq(head(head(fwd)), sym("ubfm")) || al_eq(head(head(fwd)), sym("sbfm"))) &&
    (nth(1n, head(fwd)) >= 0n) &&
    (nth(1n, head(fwd)) <= 28n) &&
    al_truthy((() => {
      const d = nth(1n, head(fwd));
      const la1 = head(tail(lafts));
      const deadP = al_bool(((la1 & xaBeA64PeepGbit(d)) === 0n));
      return al_bool((!(xaBeA64PeepFoldShiftAluCore(head(fwd), head(tail(fwd)), deadP) === null)));
    })()))) {
    const d = nth(1n, head(fwd));
    const deadP = al_bool(((head(tail(lafts)) & xaBeA64PeepGbit(d)) === 0n));
    const ni = xaBeA64PeepFoldShiftAluCore(head(fwd), head(tail(fwd)), deadP);
    return xaBeA64PostCsetBitopLoop(tail(tail(fwd)), tail(tail(lafts)), xaBeA64PostB1Step(ni, b1m), cons(ni, acc), true);
  } else {
    return xaBeA64PostCsetBitopLoop(tail(fwd), tail(lafts), xaBeA64PostB1Step(head(fwd), b1m), cons(head(fwd), acc), chg);
  }
}

/**
 * Rewrite one basic block's `cset` idioms using exact CFG liveness `lout` and cross-block `b1-in`:
 * 1) intra-block `(cset d cc); (and-r/orr-r xd other d)` -> `(csel/csinc xd other 31 cc/inv)`;
 * 2) tail `(cset r cc)` / 1-bit `(and-bm r ...)` + 0..4 neutral insns + `(cbz/cbnz r tgt)` -> `bcond`/`tbz`/`tbnz`;
 * 3) tail `(cset d cc); (tst-r other d); (bcond eq/ne tgt)` -> `(ccmp-i other 0 4 cc); (bcond eq/ne tgt)`.
 */
export function xaBeA64PostRwBlkTailEx(revIns: unknown, lout: unknown, b1In: unknown, nextFwd: unknown, flagM: unknown, callUseM: unknown): unknown {
  if ((!(pairp(revIns) && pairp(tail(revIns))))) {
    return cons(null, revIns);
  } else {
    const fwd0 = reverse(revIns);
    const lafts = xaBeA64PostLiveAfter(revIns, lout, callUseM, null);
    const cr = xaBeA64PostCsetBitopLoop(fwd0, lafts, b1In, null, null);
    const chg0 = head(cr);
    const rev1 = (al_truthy(chg0) ? reverse(tail(cr)) : revIns);
    const br = head(rev1);
    const bop = head(br);
    if ((!pairp(tail(rev1)))) {
      return cons(chg0, rev1);
    } else if ((al_eq(bop, sym("cbz")) || al_eq(bop, sym("cbnz")))) {
      const r = nth(1n, br);
      const tgt = nth(2n, br);
      const rbit = xaBeA64PeepGbit(r);
      if (((r >= 0n) && (r <= 28n) && ((lout & rbit) === 0n))) {
        const hit = xaBeA64PostFindCsetDef(tail(rev1), bop, r, rbit, tgt, 4n, null);
        if ((hit === null)) {
          return cons(chg0, rev1);
        } else {
          return cons(true, cons(head(hit), tail(hit)));
        }
      } else {
        return cons(chg0, rev1);
      }
    } else if ((al_eq(bop, sym("bcond")) &&
      (al_equal(nth(1n, br), "eq") || al_equal(nth(1n, br), "e") || al_equal(nth(1n, br), "ne")) &&
      (!(flagM === null)) &&
      pairp(tail(tail(rev1))) &&
      al_eq(head(head(tail(rev1))), sym("tst-r")) &&
      al_eq(head(head(tail(tail(rev1)))), sym("cset")))) {
      const tst = head(tail(rev1));
      const cs = head(tail(tail(rev1)));
      const d = nth(1n, cs);
      const cc = nth(2n, cs);
      const a = nth(1n, tst);
      const b = nth(2n, tst);
      const other = ((al_equal(a, d) && (!(al_equal(b, d)))) ? b : ((al_equal(b, d) && (!(al_equal(a, d)))) ? a : -1n));
      const tgt = nth(2n, br);
      if (((d >= 0n) &&
        (d <= 28n) &&
        (other >= 0n) &&
        (other <= 28n) &&
        (xaBeA64CcCode(cc) < 14n) &&
        ((lout & xaBeA64PeepGbit(d)) === 0n) &&
        ((!al_truthy(xaBeX64PeepLocalLblP(tgt))) || flagM.has(tgt)) &&
        al_truthy(xaBeA64PostFlagsDeadFtP(nextFwd, flagM)) &&
        al_truthy((() => {
          const fwd1 = (al_truthy(chg0) ? tail(cr) : fwd0);
          const b1m = xaBeA64PostB1Mask(fwd1, al_wrap((xaListLen(fwd1) - 3n)), b1In);
          return al_bool((!((b1m & xaBeA64PeepGbit(other)) === 0n)));
        })()))) {
        return cons(true, cons(br, cons([sym("ccmp-i"), other, 0n, 4n, cc], tail(tail(tail(rev1))))));
      } else {
        return cons(chg0, rev1);
      }
    } else {
      return cons(chg0, rev1);
    }
  }
}

