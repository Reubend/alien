// [Alien pure view (ts) | 33 fns, 0 structs | 1 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a: any, b: any) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
const al_eq = (a: any, b: any): any => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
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
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** The 32-bit word at offset `i` of `s`. */
export function xaDwaWord(s: unknown, i: unknown): unknown {
  return (al_at(s, i) | (al_wrap((al_at(s, al_wrap((i + 1n))) << 8n)) | (al_wrap((al_at(s, al_wrap((i + 2n))) << 16n)) | al_wrap((al_at(s, al_wrap((i + 3n))) << 24n)))));
}

/** Sign-extend the low `n` bits of `v`. */
export function xaDwaSext(v: unknown, n: unknown): unknown {
  const m = al_wrap((1n << (al_wrap((n - 1n)) & 63n)));
  if (((v & m) === 0n)) {
    return v;
  } else {
    return al_wrap((v - al_wrap((m << 1n))));
  }
}

/** Branch record of kind `k` whose `n`-bit word offset field starts at bit `lo` of `w`. */
export function xaDwaBranch(w: unknown, k: unknown, lo: unknown, n: unknown): unknown {
  return xaDwcPk(
    4n,
    k,
    al_wrap((al_wrap((4n * xaDwaSext(((w >> (lo & 63n)) & al_wrap((al_wrap((1n << (n & 63n))) - 1n))), n))) - 4n))
  );
}

/** Amount of an `add`/`sub` (immediate) word: imm12, shifted left 12 when bit 22 is set. */
export function xaDwaAddsubImm(w: unknown): unknown {
  const imm = ((w >> 10n) & 4095n);
  if (((w & 4194304n) === 0n)) {
    return imm;
  } else {
    return al_wrap((imm << 12n));
  }
}

/** Classify a branch, exception or system word, or nil when it is none of them. */
export function xaDwaClsBranch(w: unknown): unknown {
  if (((w & 4227858432n) === 335544320n)) {
    return xaDwaBranch(w, 9n, 0n, 26n);
  } else if (((w & 4227858432n) === 2483027968n)) {
    return xaDwaBranch(w, 18n, 0n, 26n);
  } else if (((w & 4278190096n) === 1409286144n)) {
    return xaDwaBranch(w, 10n, 5n, 19n);
  } else if (((w & 2113929216n) === 872415232n)) {
    return xaDwaBranch(w, 10n, 5n, 19n);
  } else if (((w & 2113929216n) === 905969664n)) {
    return xaDwaBranch(w, 10n, 5n, 14n);
  } else if (((w & 4294966303n) === 3592355840n)) {
    return xaDwcPk(4n, 11n, 0n);
  } else if (((w & 4294966303n) === 3594452992n)) {
    return xaDwcPk(4n, 18n, xaDwcNoTarget());
  } else if (((w & 4294966303n) === 3596550144n)) {
    return xaDwcPk(4n, 8n, 0n);
  } else if (((w & 4292870175n) === 3558866944n)) {
    return xaDwcPk(4n, 12n, 0n);
  } else if (((w >> 16n) === 0n)) {
    return xaDwcPk(4n, 12n, 0n);
  } else {
    return null;
  }
}

/**
 * Classify an `add`/`sub` (immediate) or logical (immediate) word that may name sp: the tracked frame forms, any
 * other write to sp (kind 13) or to x29 (kind 14), or nil.
 */
export function xaDwaClsImm(w: unknown): unknown {
  const rd = (w & 31n);
  if ((w === 2432697341n)) {
    return xaDwcPk(4n, 5n, 0n);
  } else if ((w === 2432697279n)) {
    return xaDwcPk(4n, 6n, 0n);
  } else if (((w & 4286579711n) === 3506439167n)) {
    return xaDwcPk(4n, 3n, xaDwaAddsubImm(w));
  } else if (((w & 4286579711n) === 2432697343n)) {
    return xaDwcPk(4n, 4n, xaDwaAddsubImm(w));
  } else if ((((w & 520093696n) === 285212672n) && ((w & 536870912n) === 0n) && (rd === 31n))) {
    return xaDwcPk(4n, 13n, 0n);
  } else if ((((w & 528482304n) === 301989888n) && (!((w & 1610612736n) === 1610612736n)) && (rd === 31n))) {
    return xaDwcPk(4n, 13n, 0n);
  } else if ((((w & 469762048n) === 268435456n) && (rd === 29n))) {
    return xaDwcPk(4n, 14n, 0n);
  } else {
    return null;
  }
}

/** True when load/store word `w` (paired when `pair`) writes back to its base register `Rn` (GPR, FP, or `ldraa!`). */
export function xaDwaLdstWbP(w: unknown, pair: unknown): unknown {
  if (al_truthy(pair)) {
    return (al_bool((!((w & 25165824n) === 16777216n))) && al_bool((!((w & 25165824n) === 0n))));
  } else {
    return (
      (
        al_bool(((w & 989855744n) === 939524096n)) &&
        (al_bool(((w & 2097152n) === 0n)) && al_bool(((w & 1024n) === 1024n)))
      ) ||
      al_bool(((w & 991955968n) === 941624320n))
    );
  }
}

/**
 * True when AArch64 load/store word `w` (`pair` for paired forms) writes GPR `x29` (excludes FP/SIMD `V=1`
 * accesses, covers unsigned/signed single-reg loads, PC-relative literals, `ldraa`/`ldrab`, and exclusive/atomic ops).
 */
export function xaDwaLdstWritesX29P(w: unknown, pair: unknown): unknown {
  const rt = (w & 31n);
  const rt2 = ((w >> 10n) & 31n);
  const rs = ((w >> 16n) & 31n);
  const v = al_bool((!((w & 67108864n) === 0n)));
  const load = al_bool((!((w & 4194304n) === 0n)));
  if (al_truthy(v)) {
    return null;
  } else if (al_truthy(pair)) {
    return (al_truthy(load) ? (al_bool((rt === 29n)) || al_bool((rt2 === 29n))) : null);
  } else if (((w & 1056964608n) === 134217728n)) {
    if (((w & 10485760n) === 10485760n)) {
      return al_bool((rs === 29n));
    } else if (((w & 2157969408n) === 2097152n)) {
      return al_bool(((rs & 30n) === 28n));
    } else if (al_truthy(load)) {
      return (al_bool((rt === 29n)) || (al_bool((!((w & 2097152n) === 0n))) && al_bool((rt2 === 29n))));
    } else {
      return al_bool((rs === 29n));
    }
  } else if ((!(rt === 29n))) {
    return null;
  } else if (((w & 1006632960n) === 939524096n)) {
    return (
      al_bool((!((w & 12582912n) === 0n))) ||
      (al_bool(((w & 991955968n) === 941621248n)) || al_bool(((w & 991953920n) === 941622272n)))
    );
  } else if (((w & 1056964608n) === 419430400n)) {
    return al_bool((!((w & 12582912n) === 0n)));
  } else if (((w & 1006632960n) === 402653184n)) {
    return al_bool((!((w >> 30n) === 3n)));
  } else {
    return null;
  }
}

/**
 * True when FP/SIMD data-processing word `w` writes a general register: FP-to-integer and FP-to-fixed-point
 * conversions, `fmov` to a general register, `fjcvtzs`, and Advanced SIMD `smov`/`umov` (all other forms write V regs).
 */
export function xaDwaFpWritesGprP(w: unknown): unknown {
  const opc = ((w >> 16n) & 7n);
  if (((w & 1595997184n) === 505413632n)) {
    return (
      al_bool((opc < 2n)) ||
      (al_bool((opc === 4n)) || (al_bool((opc === 5n)) || al_bool((opc === 6n))))
    );
  } else if (((w & 1595932672n) === 503316480n)) {
    return al_bool((opc < 2n));
  } else {
    return (al_bool(((w & 3219192832n) === 234892288n)) || al_bool(((w & 3219192832n) === 234896384n)));
  }
}

/**
 * Classify a load/store word: the frame-record pair forms, simultaneous x29 + sp writes (kind 15), any load or
 * write-back into x29 (kind 14), any write-back to sp (kind 13), or nil (plain).
 */
export function xaDwaClsLdst(w: unknown): unknown {
  const rt = (w & 31n);
  const rn = ((w >> 5n) & 31n);
  const rt2 = ((w >> 10n) & 31n);
  const rs = ((w >> 16n) & 31n);
  if (((!(rn === 31n)) &&
    (!(rn === 29n)) &&
    (!(rt === 29n)) &&
    (!(rt2 === 29n)) &&
    (!((rs & 30n) === 28n)))) {
    return null;
  } else {
    const pair = al_bool(((w & 973078528n) === 671088640n));
    const wb = (((rn === 29n) || (rn === 31n)) ? xaDwaLdstWbP(w, pair) : null);
    const wFp = al_or(
      ((rn === 29n) ? wb : null),
      () => (((rt === 29n) || (rt2 === 29n) || ((rs & 30n) === 28n)) ? xaDwaLdstWritesX29P(w, pair) : null)
    );
    const wSp = ((rn === 31n) ? wb : null);
    if (((w & 4290805759n) === 2843769853n)) {
      return xaDwcPk(4n, 19n, al_wrap((-8n * xaDwaSext(((w >> 15n) & 127n), 7n))));
    } else if (((w & 4290805759n) === 2831186941n)) {
      return xaDwcPk(4n, 20n, al_wrap((8n * xaDwaSext(((w >> 15n) & 127n), 7n))));
    } else if ((al_truthy(wFp) && al_truthy(wSp))) {
      return xaDwcPk(4n, 15n, 0n);
    } else if (al_truthy(wFp)) {
      return xaDwcPk(4n, 14n, 0n);
    } else if (al_truthy(wSp)) {
      return xaDwcPk(4n, 13n, 0n);
    } else {
      return null;
    }
  }
}

/** Decode the AArch64 instruction at offset `i` of `s` into a packed record (0 when it runs past `end`). */
export function xaDwaDecode(s: unknown, i: unknown, end: unknown): unknown {
  if ((al_wrap((i + 4n)) > end)) {
    return 0n;
  } else {
    const w = xaDwaWord(s, i);
    const op0 = ((w >> 25n) & 15n);
    if (((op0 & 14n) === 10n)) {
      const b = xaDwaClsBranch(w);
      if ((b === null)) {
        return xaDwcPk(4n, 0n, 0n);
      } else {
        return b;
      }
    } else if (((op0 & 14n) === 8n)) {
      const b = xaDwaClsImm(w);
      if ((b === null)) {
        return xaDwcPk(4n, 0n, 0n);
      } else {
        return b;
      }
    } else if (((op0 & 5n) === 4n)) {
      const b = xaDwaClsLdst(w);
      if ((b === null)) {
        return xaDwcPk(4n, 0n, 0n);
      } else {
        return b;
      }
    } else if ((((op0 & 7n) === 5n) && ((w & 31n) === 29n))) {
      return xaDwcPk(4n, 14n, 0n);
    } else if ((((op0 & 7n) === 7n) && ((w & 31n) === 29n) && al_truthy(xaDwaFpWritesGprP(w)))) {
      return xaDwcPk(4n, 14n, 0n);
    } else {
      if (((w >> 16n) === 0n)) {
        return xaDwcPk(4n, 12n, 0n);
      } else {
        return xaDwcPk(4n, 0n, 0n);
      }
    }
  }
}

/**
 * Rewrite `ldp x29, x30, [sp], #16` (kind 20) to kind 22 when it immediately closes a straight-line
 * `stp x29, x30, [sp, #-16]!; bl <ext>; ldp x29, x30, [sp], #16` call bracket (such as `qs-chk`) with no internal
 * branch landing on the `bl` or `ldp`.
 */
export function xaDwaMarkCallBrackets(evs: unknown, fnlen: unknown, tgts: unknown, acc: unknown): unknown {
  if ((evs === null)) {
    return reverse(acc);
  } else {
    const e0 = head(evs);
    const r1 = tail(evs);
    const e1 = (pairp(r1) ? head(r1) : null);
    const r2 = (pairp(r1) ? tail(r1) : null);
    const e2 = (pairp(r2) ? head(r2) : null);
    const p0 = head(e0);
    const pk0 = tail(e0);
    if ((pairp(e1) &&
      pairp(e2) &&
      (xaDwcPkKind(pk0) === 19n) &&
      (xaDwcPkArg(pk0) === 16n) &&
      (head(e1) === al_wrap((p0 + 4n))) &&
      (xaDwcPkKind(tail(e1)) === 18n) &&
      (xaDwcEvTarget(e1, fnlen, true) < 0n) &&
      (!(al_truthy(xaDwcCsTargetInP(tgts, al_wrap((p0 + 4n)))))) &&
      (head(e2) === al_wrap((p0 + 8n))) &&
      (xaDwcPkKind(tail(e2)) === 20n) &&
      (xaDwcPkArg(tail(e2)) === 16n) &&
      (!(al_truthy(xaDwcCsTargetInP(tgts, al_wrap((p0 + 8n)))))))) {
      return xaDwaMarkCallBrackets(tail(r2), fnlen, tgts, cons(cons(head(e2), xaDwcPk(4n, 22n, 16n)), cons(e1, cons(e0, acc))));
    } else {
      return xaDwaMarkCallBrackets(r1, fnlen, tgts, cons(e0, acc));
    }
  }
}

/** True for an AArch64 callee-saved GPR tracked in `.debug_frame` (x19..x28). */
export function xaDwaCsRegP(r: unknown): unknown {
  return (al_bool((r >= 19n)) && al_bool((r <= 28n)));
}

/**
 * True when every instruction in `[off, off + end)` leaves x19..x28 untouched and makes no calls (safe for
 * shrink-wrapped fast paths before `stp x29, x30, [sp, #-N]!`).
 */
export function xaDwaPreCleanP(s: unknown, off: unknown, i: unknown, end: unknown): unknown {
  if ((i >= end)) {
    return true;
  } else {
    const eff = xaDwlEffectA64(xaDwaWord(s, al_wrap((off + i))));
    const k = head(eff);
    if (((k === 3n) || (k === 4n))) {
      return null;
    } else if (((k === 1n) && (!((head(tail(eff)) & 536346624n) === 0n)))) {
      return null;
    } else if (((k === 2n) && al_truthy(xaDwaCsRegP(head(tail(eff)))))) {
      return null;
    } else {
      return xaDwaPreCleanP(s, off, al_wrap((i + 4n)), end);
    }
  }
}

/**
 * First prologue `stp x29, x30, [sp, #-N]!` event in `evs` with positive 8-byte-aligned frame push `N`
 * (skipping closed `stp; bl; ldp` call brackets marked with kind 22), or nil.
 */
export function xaDwaFindStp(evs: unknown): unknown {
  if ((evs === null)) {
    return null;
  } else if (al_truthy((() => {
    const pk = tail(head(evs));
    return (
      al_bool((xaDwcPkKind(pk) === 19n)) &&
      (al_bool((xaDwcPkArg(pk) > 0n)) && al_bool(((xaDwcPkArg(pk) & 7n) === 0n)))
    );
  })())) {
    const r1 = tail(evs);
    const r2 = (pairp(r1) ? tail(r1) : null);
    if ((pairp(r2) &&
      (xaDwcPkKind(tail(head(r2))) === 22n) &&
      (head(head(r2)) === al_wrap((head(head(evs)) + 8n))))) {
      return xaDwaFindStp(tail(r2));
    } else {
      return head(evs);
    }
  } else {
    return xaDwaFindStp(tail(evs));
  }
}

/** True when CFA slot `slot` already holds a recorded callee-saved register in `acc`. */
export function xaDwaCsSlotUsedP(acc: unknown, slot: unknown): unknown {
  if ((acc === null)) {
    return null;
  } else if ((tail(head(acc)) === slot)) {
    return true;
  } else {
    return xaDwaCsSlotUsedP(tail(acc), slot);
  }
}

/**
 * Record `(r . slot)` into `#(seen acc last-p)` when `r` is an unseen, unmodified x19..x28 register at a positive
 * 8-aligned slot; returns `'clobber` if the store overwrites an already-recorded save slot.
 */
export function xaDwaCsRec(r: unknown, slot: unknown, p: unknown, dirty: unknown, st: unknown): unknown {
  if (al_eq(st, sym("clobber"))) {
    return sym("clobber");
  } else {
    const seen = al_at(st, 0n);
    const acc = al_at(st, 1n);
    if (al_truthy(xaDwaCsSlotUsedP(acc, slot))) {
      return sym("clobber");
    } else if ((al_truthy(xaDwaCsRegP(r)) &&
      (slot > 0n) &&
      ((slot & 7n) === 0n) &&
      ((seen & al_wrap((1n << (r & 63n)))) === 0n) &&
      ((dirty & al_wrap((1n << (r & 63n)))) === 0n))) {
      return [(seen | al_wrap((1n << (r & 63n)))), cons(cons(r, slot), acc), p];
    } else {
      return st;
    }
  }
}

/**
 * Try to record callee-saved GPR stores from one non-writeback `[x29]` or `[sp]` GPR store `w` at offset `p`
 * (including mixed pairs such as `stp x1, x25, [x29, #-48]`), returning updated state, `'clobber`, or nil.
 */
export function xaDwaCsStore(w: unknown, p: unknown, fpD: unknown, spD: unknown, dirty: unknown, st: unknown): unknown {
  const rt = (w & 31n);
  const rt2 = ((w >> 10n) & 31n);
  if (((fpD > 0n) && ((w & 4290773984n) === 2835350432n))) {
    const doff = al_wrap((8n * xaDwaSext(((w >> 15n) & 127n), 7n)));
    return xaDwaCsRec(rt2, al_wrap((fpD - al_wrap((doff + 8n)))), p, dirty, xaDwaCsRec(rt, al_wrap((fpD - doff)), p, dirty, st));
  } else if (((fpD > 0n) && ((w & 4292874208n) === 4160750496n))) {
    return xaDwaCsRec(rt, al_wrap((fpD - xaDwaSext(((w >> 12n) & 511n), 9n))), p, dirty, st);
  } else if (((fpD > 0n) && ((w & 4290773984n) === 4177527712n))) {
    return xaDwaCsRec(rt, al_wrap((fpD - al_wrap((8n * ((w >> 10n) & 4095n))))), p, dirty, st);
  } else if (((spD > 0n) && ((w & 4290773984n) === 2835350496n))) {
    const doff = al_wrap((8n * xaDwaSext(((w >> 15n) & 127n), 7n)));
    return xaDwaCsRec(rt2, al_wrap((spD - al_wrap((doff + 8n)))), p, dirty, xaDwaCsRec(rt, al_wrap((spD - doff)), p, dirty, st));
  } else if (((spD > 0n) && ((w & 4290773984n) === 4177527776n))) {
    return xaDwaCsRec(rt, al_wrap((spD - al_wrap((8n * ((w >> 10n) & 4095n))))), p, dirty, st);
  } else if (((spD > 0n) && ((w & 4292874208n) === 4160750560n))) {
    return xaDwaCsRec(rt, al_wrap((spD - xaDwaSext(((w >> 12n) & 511n), 9n))), p, dirty, st);
  } else {
    return null;
  }
}

/**
 * Walk up to `left` straight-line prologue instructions from offset `p` collecting callee-saved x19..x28 slot saves,
 * tracking `dirty` (x19..x28 bits overwritten so far) and stopping at any branch, call, unknown op, or frame change.
 */
export function xaDwaCsWalk(s: unknown, off: unknown, fnlen: unknown, p: unknown, fpD: unknown, spD: unknown, tgts: unknown, left: unknown, dirty: unknown, st: unknown): unknown {
  if (((p >= fnlen) || (left <= 0n) || al_truthy(xaDwcCsTargetInP(tgts, p)))) {
    if ((al_at(st, 1n) === null)) {
      return null;
    } else {
      return cons(reverse(al_at(st, 1n)), al_at(st, 2n));
    }
  } else {
    const w = xaDwaWord(s, al_wrap((off + p)));
    const st1 = xaDwaCsStore(w, p, fpD, spD, dirty, st);
    if (al_eq(st1, sym("clobber"))) {
      return null;
    } else if ((!(st1 === null))) {
      return xaDwaCsWalk(s, off, fnlen, al_wrap((p + 4n)), fpD, spD, tgts, al_wrap((left - 1n)), dirty, st1);
    } else if (((w & 4286579711n) === 3506439167n)) {
      return xaDwaCsWalk(s, off, fnlen, al_wrap((p + 4n)), fpD, ((spD < 0n) ? -1n : al_wrap((spD + xaDwaAddsubImm(w)))), tgts, al_wrap((left - 1n)), dirty, st);
    } else if (((w & 4286579711n) === 2432697343n)) {
      const imm = xaDwaAddsubImm(w);
      return xaDwaCsWalk(s, off, fnlen, al_wrap((p + 4n)), fpD, ((spD < imm) ? -1n : al_wrap((spD - imm))), tgts, al_wrap((left - 1n)), dirty, st);
    } else if (((w & 4292871167n) === 3407873023n)) {
      return xaDwaCsWalk(s, off, fnlen, al_wrap((p + 4n)), fpD, -1n, tgts, al_wrap((left - 1n)), dirty, st);
    } else {
      const pk = xaDwaDecode(s, al_wrap((off + p)), al_wrap((off + fnlen)));
      const eff = ((xaDwcPkKind(pk) === 0n) ? xaDwlEffectA64(w) : [4n]);
      const ek = head(eff);
      if (((ek === 0n) || (ek === 3n) || (ek === 4n))) {
        if ((al_at(st, 1n) === null)) {
          return null;
        } else {
          return cons(reverse(al_at(st, 1n)), al_at(st, 2n));
        }
      } else {
        const wmask = ((ek === 1n) ? head(tail(eff)) : xaDwlA64Bit(head(tail(eff))));
        if ((!((wmask & 536870912n) === 0n))) {
          if ((al_at(st, 1n) === null)) {
            return null;
          } else {
            return cons(reverse(al_at(st, 1n)), al_at(st, 2n));
          }
        } else {
          return xaDwaCsWalk(s, off, fnlen, al_wrap((p + 4n)), fpD, spD, tgts, al_wrap((left - 1n)), (dirty | (wmask & 536346624n)), st);
        }
      }
    }
  }
}

/**
 * Scan an AArch64 function `[off, off+fnlen)` for prologue callee-saved x19..x28 saves: `(saves . completing-offset)`
 * or nil when none exist or the prologue is unsafe.
 */
export function xaDwaCsScan(s: unknown, off: unknown, fnlen: unknown, evs: unknown, tgts: unknown): unknown {
  const stp = xaDwaFindStp(evs);
  if ((stp === null)) {
    return null;
  } else {
    const p0 = head(stp);
    const n = xaDwcPkArg(tail(stp));
    if ((!(al_truthy(xaDwaPreCleanP(s, off, 0n, p0))))) {
      return null;
    } else {
      const p1 = al_wrap((p0 + 4n));
      const hasFp = (
        al_bool((p1 < fnlen)) &&
        (
          al_bool((!(al_truthy(xaDwcCsTargetInP(tgts, p1))))) &&
          al_bool((xaDwaWord(s, al_wrap((off + p1))) === 2432697341n))
        )
      );
      return xaDwaCsWalk(s, off, fnlen, (al_truthy(hasFp) ? al_wrap((p0 + 8n)) : p1), (al_truthy(hasFp) ? n : -1n), n, tgts, 48n, 0n, [0n, null, -1n]);
    }
  }
}

/** Insert the synthetic kind-21 event at offset `p` (completing the AArch64 callee-saved set) in ascending offset order. */
export function xaDwaCsMark(evs: unknown, p: unknown, acc: unknown): unknown {
  if ((evs === null)) {
    return reverse(cons(cons(p, xaDwcPk(4n, 21n, 0n)), acc));
  } else if ((head(head(evs)) === p)) {
    return xaObjWasmBs(cons(cons(p, xaDwcPk(4n, 21n, 0n)), acc), tail(evs));
  } else if ((head(head(evs)) > p)) {
    return xaObjWasmBs(cons(cons(p, xaDwcPk(4n, 21n, 0n)), acc), evs);
  } else {
    return xaDwaCsMark(tail(evs), p, cons(head(evs), acc));
  }
}

/**
 * Scan AArch64 `[off + p, off + fnlen)` for the C-ABI trampoline prologue `sub sp, sp, #frame_sz` (`frame_sz >= 416`)
 * followed by sequential `stp`/`str` saves of x29, x30, x19..x28 and d8..d15. Returns `#(p frame-sz saves)` or nil.
 */
export function xaDwaFfiFindPro(s: unknown, off: unknown, fnlen: unknown, p: unknown): unknown {
  if ((al_wrap((p + 44n)) > fnlen)) {
    return null;
  } else {
    const w = xaDwaWord(s, al_wrap((off + p)));
    if (((w & 4286579711n) === 3506439167n)) {
      const fsz = xaDwaAddsubImm(w);
      if (((fsz >= 416n) && ((fsz & 15n) === 0n))) {
        const sv = xaDwaFfiScanSaves(s, off, fnlen, al_wrap((p + 4n)), fsz, 0n, 0n, null);
        if ((!(sv === null))) {
          return [p, fsz, sv];
        } else {
          return xaDwaFfiFindPro(s, off, fnlen, al_wrap((p + 4n)));
        }
      } else {
        return xaDwaFfiFindPro(s, off, fnlen, al_wrap((p + 4n)));
      }
    } else {
      return xaDwaFfiFindPro(s, off, fnlen, al_wrap((p + 4n)));
    }
  }
}

/** True when `r` is a C callee-saved AArch64 GPR (`x19..x28`, `x29`, `x30`). */
export function xaDwaFfiGprP(r: unknown): unknown {
  return (al_bool((r >= 19n)) && al_bool((r <= 30n)));
}

/** True when `r` is a C callee-saved AArch64 FPR (`d8..d15`). */
export function xaDwaFfiFprP(r: unknown): unknown {
  return (al_bool((r >= 8n)) && al_bool((r <= 15n)));
}

/**
 * Collect sequential 64-bit `stp`/`str` saves of C callee-saved regs (`x19..x30`, `d8..d15`) into `[sp, #off]`.
 * Returns ascending `(after-off . (dwreg . cfa-slot))` list once all 12 GPRs and 8 FPRs are seen, else nil.
 */
export function xaDwaFfiScanSaves(s: unknown, off: unknown, fnlen: unknown, p: unknown, fsz: unknown, gmask: unknown, fmask: unknown, acc: unknown): unknown {
  if (((gmask === 4095n) && (fmask === 255n))) {
    return reverse(acc);
  } else if ((al_wrap((p + 4n)) >= fnlen)) {
    return null;
  } else {
    const w = xaDwaWord(s, al_wrap((off + p)));
    const hi = (w & 4290773984n);
    const rt = (w & 31n);
    const rt2 = ((w >> 10n) & 31n);
    const p1 = al_wrap((p + 4n));
    if (((hi === 2835350496n) && al_truthy(xaDwaFfiGprP(rt)) && al_truthy(xaDwaFfiGprP(rt2)))) {
      const so = al_wrap((8n * xaDwaSext(((w >> 15n) & 127n), 7n)));
      const s1 = al_wrap((fsz - so));
      const s2 = al_wrap((fsz - al_wrap((so + 8n))));
      if (((so >= 0n) && (s2 > 0n) && ((s1 & 7n) === 0n))) {
        return xaDwaFfiScanSaves(s, off, fnlen, p1, fsz, (gmask | (al_wrap((1n << (al_wrap((rt - 19n)) & 63n))) | al_wrap((1n << (al_wrap((rt2 - 19n)) & 63n))))), fmask, cons(cons(p1, cons(rt2, s2)), cons(cons(p1, cons(rt, s1)), acc)));
      } else {
        return null;
      }
    } else if (((hi === 1828717536n) && al_truthy(xaDwaFfiFprP(rt)) && al_truthy(xaDwaFfiFprP(rt2)))) {
      const so = al_wrap((8n * xaDwaSext(((w >> 15n) & 127n), 7n)));
      const s1 = al_wrap((fsz - so));
      const s2 = al_wrap((fsz - al_wrap((so + 8n))));
      if (((so >= 0n) && (s2 > 0n) && ((s1 & 7n) === 0n))) {
        return xaDwaFfiScanSaves(s, off, fnlen, p1, fsz, gmask, (fmask | (al_wrap((1n << (al_wrap((rt - 8n)) & 63n))) | al_wrap((1n << (al_wrap((rt2 - 8n)) & 63n))))), cons(cons(p1, cons(al_wrap((64n + rt2)), s2)), cons(cons(p1, cons(al_wrap((64n + rt)), s1)), acc)));
      } else {
        return null;
      }
    } else if (((hi === 4177527776n) && al_truthy(xaDwaFfiGprP(rt)))) {
      const slot = al_wrap((fsz - al_wrap((8n * ((w >> 10n) & 4095n)))));
      if (((slot > 0n) && ((slot & 7n) === 0n))) {
        return xaDwaFfiScanSaves(s, off, fnlen, p1, fsz, (gmask | al_wrap((1n << (al_wrap((rt - 19n)) & 63n)))), fmask, cons(cons(p1, cons(rt, slot)), acc));
      } else {
        return null;
      }
    } else if (((hi === 4244636640n) && al_truthy(xaDwaFfiFprP(rt)))) {
      const slot = al_wrap((fsz - al_wrap((8n * ((w >> 10n) & 4095n)))));
      if (((slot > 0n) && ((slot & 7n) === 0n))) {
        return xaDwaFfiScanSaves(s, off, fnlen, p1, fsz, gmask, (fmask | al_wrap((1n << (al_wrap((rt - 8n)) & 63n)))), cons(cons(p1, cons(al_wrap((64n + rt)), slot)), acc));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/**
 * Scan backward from `p` (just before `add sp, sp, #fsz; ret`) for sequential `ldp`/`ldr` restores from `[sp, #off]`.
 * Returns ascending `(after-off . dwreg)` list or nil.
 */
export function xaDwaFfiScanLoads(s: unknown, off: unknown, p: unknown, acc: unknown): unknown {
  if ((p < 0n)) {
    return acc;
  } else {
    const w = xaDwaWord(s, al_wrap((off + p)));
    const hi = (w & 4290773984n);
    const rt = (w & 31n);
    const rt2 = ((w >> 10n) & 31n);
    const p1 = al_wrap((p + 4n));
    if (((hi === 2839544800n) && al_truthy(xaDwaFfiGprP(rt)) && al_truthy(xaDwaFfiGprP(rt2)))) {
      return xaDwaFfiScanLoads(s, off, al_wrap((p - 4n)), cons(cons(p1, rt), cons(cons(p1, rt2), acc)));
    } else if (((hi === 1832911840n) && al_truthy(xaDwaFfiFprP(rt)) && al_truthy(xaDwaFfiFprP(rt2)))) {
      return xaDwaFfiScanLoads(s, off, al_wrap((p - 4n)), cons(cons(p1, al_wrap((64n + rt))), cons(cons(p1, al_wrap((64n + rt2))), acc)));
    } else if (((hi === 4181722080n) && al_truthy(xaDwaFfiGprP(rt)))) {
      return xaDwaFfiScanLoads(s, off, al_wrap((p - 4n)), cons(cons(p1, rt), acc));
    } else if (((hi === 4248830944n) && al_truthy(xaDwaFfiFprP(rt)))) {
      return xaDwaFfiScanLoads(s, off, al_wrap((p - 4n)), cons(cons(p1, al_wrap((64n + rt))), acc));
    } else {
      return acc;
    }
  }
}

/** Emit `DW_CFA_offset` (reg < 64) or `DW_CFA_offset_extended` (reg >= 64) onto reversed `ops`. */
export function xaDwaFfiEmitOff(r: unknown, slot: unknown, ops: unknown): unknown {
  const f = al_wrap(al_div(slot, 8n));
  if ((r < 64n)) {
    return xaDwcUleb(f, cons((128n | r), ops));
  } else {
    return xaDwcUleb(f, xaDwcUleb(r, cons(5n, ops)));
  }
}

/** Emit `DW_CFA_restore` (reg < 64) or `DW_CFA_restore_extended` (reg >= 64) onto reversed `ops`. */
export function xaDwaFfiEmitRes(r: unknown, ops: unknown): unknown {
  if ((r < 64n)) {
    return cons((192n | r), ops);
  } else {
    return xaDwcUleb(r, cons(6n, ops));
  }
}

/** Emit save rows `(off . (dwreg . slot))` onto `(loc . ops)`. */
export function xaDwaFfiEmitSaves(saves: unknown, loc: unknown, ops: unknown): unknown {
  if ((saves === null)) {
    return cons(loc, ops);
  } else {
    const sv = head(saves);
    const p = head(sv);
    const ops1 = xaDwaFfiEmitOff(head(tail(sv)), tail(tail(sv)), xaDwcEmitAdvance((al_wrap((p - loc)) >> 2n), ops));
    return xaDwaFfiEmitSaves(tail(saves), p, ops1);
  }
}

/** Emit restore rows `(off . dwreg)` onto `(loc . ops)`. */
export function xaDwaFfiEmitLoads(loads: unknown, loc: unknown, ops: unknown): unknown {
  if ((loads === null)) {
    return cons(loc, ops);
  } else {
    const ld = head(loads);
    const p = head(ld);
    const ops1 = xaDwaFfiEmitRes(tail(ld), xaDwcEmitAdvance((al_wrap((p - loc)) >> 2n), ops));
    return xaDwaFfiEmitLoads(tail(loads), p, ops1);
  }
}

/** Reversed CFI instructions for an AArch64 `export-c` / `ffi-callback` wrapper `[off, off+fnlen)`, or nil if not one. */
export function xaDwaFfiFnOps(s: unknown, off: unknown, fnlen: unknown): unknown {
  if (((fnlen < 96n) || (!((fnlen & 3n) === 0n)))) {
    return null;
  } else {
    const pro = xaDwaFfiFindPro(s, off, fnlen, 0n);
    if ((pro === null)) {
      return null;
    } else {
      const p0 = al_at(pro, 0n);
      const fsz = al_at(pro, 1n);
      const saves = al_at(pro, 2n);
      const addP = al_wrap((fnlen - 8n));
      const wAdd = xaDwaWord(s, al_wrap((off + addP)));
      const wRet = xaDwaWord(s, al_wrap((off + al_wrap((fnlen - 4n)))));
      const epiOk = (
        al_bool((wRet === 3596551104n)) &&
        (al_bool(((wAdd & 4286579711n) === 2432697343n)) && al_bool((xaDwaAddsubImm(wAdd) === fsz)))
      );
      const loads = (al_truthy(epiOk) ? xaDwaFfiScanLoads(s, off, al_wrap((addP - 4n)), null) : null);
      if ((loads === null)) {
        return null;
      } else {
        const p1 = al_wrap((p0 + 4n));
        const o0 = xaDwcUleb(fsz, cons(14n, xaDwcEmitAdvance((p1 >> 2n), null)));
        const r1 = xaDwaFfiEmitSaves(saves, p1, o0);
        const pEnd = al_wrap((addP + 4n));
        if ((head(head(loads)) < head(r1))) {
          return null;
        } else {
          const r2 = xaDwaFfiEmitLoads(loads, head(r1), tail(r1));
          if ((pEnd < head(r2))) {
            return null;
          } else {
            return xaDwcUleb(0n, cons(14n, xaDwcEmitAdvance((al_wrap((pEnd - head(r2))) >> 2n), tail(r2))));
          }
        }
      }
    }
  }
}

/**
 * Final link of every AArch64 static ELF: an ordinary build gets `xa-be-a64-link-runtime-packed` unchanged; a module
 * flagged `:dbg` gets `#(xa-dwarf-capture parts funs ftypes dbg-ctx)` instead, matching the x86-64 finisher's shape.
 */
export function xaDwarfA64Link(cmod: unknown, codeChunks: unknown, rtData: unknown, udata: unknown, jitNoteP: unknown): unknown {
  if ((xaCmodXcmdbg(cmod) === null)) {
    return xaBeA64LinkRuntimePacked(codeChunks, rtData, udata, jitNoteP);
  } else {
    return [
      sym("xa-dwarf-capture"),
      xaBeA64LinkRuntimeParts(codeChunks, rtData, udata, jitNoteP),
      xaCmodXcmfuns(cmod),
      (() => {
        const tt = xaCmodTyptbl(cmod);
        if (pairp(tt)) {
          return head(tt);
        } else {
          return null;
        }
      })(),
      xaCmodXcmdbg(cmod)
    ];
  }
}

/**
 * `-g` twin of `xa-compile-air-a64-to-elf-full-prof`: compiles exactly as it does with the module flagged `:dbg`, then
 * appends DWARF 4 debug info, statement lines, formal parameters, AArch64 CFI (including callee-saved x19..x28) and a
 * symbol table to the unchanged image (`dbg` as for `xa-compile-air-m4b-elf-dbg`). Returns the finished ELF bytes.
 */
/** @caps (!jit !io !fs-ro !try) */
export function xaCompileAirA64ElfDbg(forms: unknown, capsStr: unknown, shk: unknown, prof: unknown, pure: unknown, o2: unknown, contracts: unknown, traceFn: unknown, dbg: unknown): unknown {
  const cmod0 = xaBeA64CmodWithDotprod(
    xaBeA64CmodWithLse(
      xaAirPrepCmodOpts(forms, capsStr, shk, prof, pure, o2, contracts, traceFn, true),
      xaBeA64CliLseP()
    ),
    xaBeA64CliDotprodP()
  );
  const cap = xaBeA64BuildElfFromCmod(xaCmodUpd(cmod0, _dbg, xaDwsCtx(nth(1n, dbg))), prof);
  if ((vecp(cap) && al_eq(al_at(cap, 0n), sym("xa-dwarf-capture")))) {
    return xaDwarfElfFromCapture(cap, dbg, true);
  } else {
    throw new Error("-g: internal error: the AArch64 pipeline dropped the debug-info request");
  }
}

