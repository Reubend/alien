// [Alien pure view (ts) | 72 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** True when string s starts with prefix p. */
export function xaBeLeafMdPrefixP(s: unknown, p: unknown): unknown {
  return (stringp(s) ? ((al_len(s) >= al_len(p)) ? stringEqAt(s, 0n, p) : null) : null);
}

/** Label of a label instruction (x86-64 `(0 l)`, AArch64 `(lbl l)`), or nil. */
export function xaBeLeafMdLbl(ins: unknown, isa: unknown): unknown {
  if ((pairp(ins) && al_equal(head(ins), (al_equal(isa, "x86-64") ? 0n : sym("lbl"))))) {
    return nth(1n, ins);
  } else {
    return null;
  }
}

/**
 * Collect `(c-sym . fast-insts)` for every `xa_lf_fast_<c-sym>` body of code (instructions after the fast label up to
 * the `xa_lf_slow_<c-sym>` label).
 */
export function xaBeLeafMdBodies(code: unknown, isa: unknown, acc: unknown): unknown {
  if ((code === null)) {
    return reverse(acc);
  } else {
    const l = xaBeLeafMdLbl(head(code), isa);
    if (al_truthy(xaBeLeafMdPrefixP(l, "xa_lf_fast_"))) {
      const c = al_sub(l, 11n, al_len(l));
      const r = xaBeLeafMdUntil(tail(code), isa, xaBeLeafSlowLbl(c), null);
      return xaBeLeafMdBodies(tail(r), isa, ((head(r) === null) ? acc : cons(cons(c, head(r)), acc)));
    } else {
      return xaBeLeafMdBodies(tail(code), isa, acc);
    }
  }
}

/** `(insts . rest)`: the instructions of xs before label stop (insts nil when stop never appears). */
export function xaBeLeafMdUntil(xs: unknown, isa: unknown, stop: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(null, null);
  } else if (al_equal(xaBeLeafMdLbl(head(xs), isa), stop)) {
    return cons(reverse(acc), xs);
  } else {
    return xaBeLeafMdUntil(tail(xs), isa, stop, cons(head(xs), acc));
  }
}

/** Instructions of xs after label l (nil when absent). */
export function xaBeLeafMdAfter(xs: unknown, isa: unknown, l: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(xaBeLeafMdLbl(head(xs), isa), l)) {
    return tail(xs);
  } else {
    return xaBeLeafMdAfter(tail(xs), isa, l);
  }
}

/** x86-64 save slots `(kind reg off)` read from the bailout stub's restores (`mov r, [rbp+off]` / `movsd x, [rbp+off]`). */
export function xaBeX64LeafMdRestores(xs: unknown, acc: unknown): unknown {
  if ((pairp(xs) && al_equal(head(head(xs)), 2n) && al_equal(nth(2n, head(xs)), 5n))) {
    return xaBeX64LeafMdRestores(tail(xs), cons([sym("g"), nth(1n, head(xs)), nth(3n, head(xs))], acc));
  } else if ((pairp(xs) && al_equal(head(head(xs)), 95n) && al_equal(nth(2n, head(xs)), 5n))) {
    return xaBeX64LeafMdRestores(tail(xs), cons([sym("f"), nth(1n, head(xs)), nth(3n, head(xs))], acc));
  } else {
    return reverse(acc);
  }
}

/** AArch64 save slots read from the bailout stub's `ldur-x` / `ldur-d` restores via x29. */
export function xaBeA64LeafMdRestores(xs: unknown, acc: unknown): unknown {
  if ((pairp(xs) && al_eq(head(head(xs)), sym("ldur-x")) && al_equal(nth(2n, head(xs)), 29n))) {
    return xaBeA64LeafMdRestores(tail(xs), cons([sym("g"), nth(1n, head(xs)), nth(3n, head(xs))], acc));
  } else if ((pairp(xs) && al_eq(head(head(xs)), sym("ldur-d")) && al_equal(nth(2n, head(xs)), 29n))) {
    return xaBeA64LeafMdRestores(tail(xs), cons([sym("f"), nth(1n, head(xs)), nth(3n, head(xs))], acc));
  } else {
    return reverse(acc);
  }
}

/** x86-64 pushes after `push rbp; mov rbp, rsp` (callee-saved set in push order). */
export function xaBeX64LeafMdPushes(xs: unknown, acc: unknown): unknown {
  if ((pairp(xs) && al_equal(head(head(xs)), 18n))) {
    return xaBeX64LeafMdPushes(tail(xs), cons(nth(1n, head(xs)), acc));
  } else {
    return reverse(acc);
  }
}

/** AArch64 callee-saved registers of the `stp-off r1 r2 29 k` pairs after the allocation (an xzr partner skipped). */
export function xaBeA64LeafMdPairs(xs: unknown, acc: unknown): unknown {
  if ((pairp(xs) && al_eq(head(head(xs)), sym("stp-off")) && al_equal(nth(3n, head(xs)), 29n))) {
    return xaBeA64LeafMdPairs(tail(xs), (() => {
      const a1 = cons(nth(1n, head(xs)), acc);
      if (al_equal(nth(2n, head(xs)), 31n)) {
        return a1;
      } else {
        return cons(nth(2n, head(xs)), a1);
      }
    })());
  } else {
    return reverse(acc);
  }
}

/**
 * Recover and check the descriptor of a fast body: `#(desc tier)` or nil. The descriptor is rebuilt from the
 * canonical prologue / stub, regenerated by the template emitter and compared exactly, and checked by
 * `xa-be-leaf-desc-ok-p`.
 */
export function xaBeLeafMdDesc(insts: unknown, cSym: unknown, isa: unknown, abi: unknown): unknown {
  const bail = xaBeLeafBailLbl(cSym);
  const stub = xaBeLeafMdAfter(insts, isa, bail);
  const tier = (al_truthy(xaBeLeafMdHasLblP(insts, isa, bail)) ? 2n : 1n);
  const x64P = al_equal(isa, "x86-64");
  if ((al_truthy(x64P) && (!(al_equal(head(insts), [18n, 5n]))))) {
    return [xaBeLeafFramelessDesc(isa, abi), tier];
  } else if (((!al_truthy(x64P)) && (!(al_equal(head(insts), [sym("stp-pre"), 29n, 30n, 31n, -2n]))))) {
    return [xaBeLeafFramelessDesc(isa, abi), tier];
  } else {
    const saves = (
      (tier === 2n)
        ? (al_truthy(x64P) ? xaBeX64LeafMdRestores(stub, null) : xaBeA64LeafMdRestores(stub, null))
        : null
    );
    const a64SubP = (
      (!al_truthy(x64P))
        ? (() => {
          const si = xaBeLeafMdNth(insts, 2n);
          return (
            pairp(si) &&
            (al_eq(head(si), sym("sub-i")) && (al_equal(nth(1n, si), 31n) && al_equal(nth(2n, si), 31n)))
          );
        })()
        : null
    );
    const cs = (
      al_truthy(x64P)
        ? xaBeX64LeafMdPushes(tail(tail(insts)), null)
        : xaBeA64LeafMdPairs((al_truthy(a64SubP) ? tail(tail(tail(insts))) : tail(tail(insts))), null)
    );
    const k = xaListLen(cs);
    const subIns = (al_truthy(x64P) ? xaBeLeafMdNth(insts, al_wrap((2n + k))) : xaBeLeafMdNth(insts, 2n));
    const n = ((al_truthy(x64P) &&
      pairp(subIns) &&
      al_equal(head(subIns), 12n) &&
      al_equal(nth(1n, subIns), 4n)) ? nth(2n, subIns) : (al_truthy(x64P) ? 0n : (al_truthy(a64SubP) ? nth(3n, subIns) : 0n)));
    const d = xaBeLeafMkDesc(isa, abi, true, al_bool((tier === 2n)), cs, n, saves);
    const pro = (al_truthy(x64P) ? xaBeX64LeafPrologue(d) : xaBeA64LeafPrologue(d));
    if (((n >= 0n) && al_truthy(xaBeLeafMdStartsP(insts, pro)) && al_truthy(xaBeLeafDescOkP(d, tier)))) {
      return [d, tier];
    } else {
      return null;
    }
  }
}

/** True when label l is defined in xs. */
export function xaBeLeafMdHasLblP(xs: unknown, isa: unknown, l: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(xaBeLeafMdLbl(head(xs), isa), l)) {
    return true;
  } else {
    return xaBeLeafMdHasLblP(tail(xs), isa, l);
  }
}

/** Element i of xs, or nil. */
export function xaBeLeafMdNth(xs: unknown, i: unknown): unknown {
  if ((i < xaListLen(xs))) {
    return nth(i, xs);
  } else {
    return null;
  }
}

/** True when list xs begins with list p. */
export function xaBeLeafMdStartsP(xs: unknown, p: unknown): unknown {
  if ((p === null)) {
    return true;
  } else if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), head(p))) {
    return xaBeLeafMdStartsP(tail(xs), tail(p));
  } else {
    return null;
  }
}

/** Byte size of instruction ins at absolute text offset pos. */
export function xaBeLeafMdSize(ins: unknown, pos: unknown, isa: unknown): unknown {
  if (al_equal(isa, "x86-64")) {
    return xaInstSizeOpts(ins, pos, null);
  } else {
    return xaBeA64FormSize(ins, pos);
  }
}

/** Vector of the end offset (relative to base) of every instruction of xs, starting at absolute offset base. */
export function xaBeLeafMdEnds(xs: unknown, isa: unknown, base: unknown, pos: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const np = al_wrap((pos + xaBeLeafMdSize(head(xs), pos, isa)));
    return xaBeLeafMdEnds(tail(xs), isa, base, np, cons(al_wrap((np - base)), acc));
  }
}

/**
 * Number of prologue instructions that change the CFA or save a nonvolatile: x86-64 `push rbp`, `mov rbp, rsp`,
 * the k pushes and the allocation when n > 0; AArch64 `stp x29, x30`, `mov x29, sp`, optional `sub sp`, and pairs.
 */
export function xaBeLeafMdNpro(d: unknown): unknown {
  const k = xaListLen(xaBeLeafDescCs(d));
  const allocP = al_bool((xaBeLeafDescN(d) > 0n));
  if ((!al_truthy(xaBeLeafDescFramedP(d)))) {
    return 0n;
  } else if (al_equal(xaBeLeafDescIsa(d), "x86-64")) {
    return al_wrap((2n + al_wrap((k + (al_truthy(allocP) ? 1n : 0n)))));
  } else {
    return al_wrap((2n + al_wrap(((al_truthy(allocP) ? 1n : 0n) + (al_wrap((k + 1n)) >> 1n)))));
  }
}

/** Epilogue instruction count before the tail (x86-64 `[add] pops pop-rbp`; AArch64 `ldp pairs, mov sp, ldp-post`). */
export function xaBeLeafMdEpiN(d: unknown): unknown {
  const k = xaListLen(xaBeLeafDescCs(d));
  if (al_equal(xaBeLeafDescIsa(d), "x86-64")) {
    return al_wrap((k + ((xaBeLeafDescN(d) > 0n) ? 2n : 1n)));
  } else {
    return al_wrap(((al_wrap((k + 1n)) >> 1n) + 2n));
  }
}

/** Epilogues `(kind start ends)` of the code vector: one per `ret` or bailout jump to slow (framed bodies only). */
export function xaBeLeafMdEpis(code: unknown, ends: unknown, i: unknown, d: unknown, slow: unknown, acc: unknown): unknown {
  if ((i >= al_len(code))) {
    return reverse(acc);
  } else {
    const ins = al_vec_ref(code, i);
    const isa = xaBeLeafDescIsa(d);
    const retP = al_equal(ins, (al_equal(isa, "x86-64") ? [21n] : [sym("ret")]));
    const bailP = al_equal(ins, (al_equal(isa, "x86-64") ? [7n, slow] : [sym("b"), slow]));
    const m = xaBeLeafMdEpiN(d);
    if (((al_truthy(retP) || al_truthy(bailP)) && (i >= m))) {
      return xaBeLeafMdEpis(code, ends, al_wrap((i + 1n)), d, slow, cons(
        [
          (al_truthy(retP) ? 0n : 1n),
          ((al_wrap((i - m)) > 0n) ? al_vec_ref(ends, al_wrap((al_wrap((i - m)) - 1n))) : 0n),
          xaBeLeafMdSlice(ends, al_wrap((i - m)), al_wrap((i + 1n)), null)
        ],
        acc
      ));
    } else {
      return xaBeLeafMdEpis(code, ends, al_wrap((i + 1n)), d, slow, acc);
    }
  }
}

/** Elements [i, j) of vector v as a list. */
export function xaBeLeafMdSlice(v: unknown, i: unknown, j: unknown, acc: unknown): unknown {
  if ((i >= j)) {
    return reverse(acc);
  } else {
    return xaBeLeafMdSlice(v, al_wrap((i + 1n)), j, cons(al_vec_ref(v, i), acc));
  }
}

/** Offset of the text symbol named nm among ObjBundle symbol records defs, or -1. */
export function xaBeLeafMdOff(defs: unknown, nm: unknown): unknown {
  if ((defs === null)) {
    return -1n;
  } else if ((al_equal(xaObjSymName(head(defs)), nm) && al_eq(xaObjSymSec(head(defs)), sym("text")))) {
    return xaObjSymOff(head(defs));
  } else {
    return xaBeLeafMdOff(tail(defs), nm);
  }
}

/** Smallest offset > off of a non-dot text symbol of defs (the next owner), else lim. */
export function xaBeLeafMdNext(defs: unknown, off: unknown, lim: unknown): unknown {
  if ((defs === null)) {
    return lim;
  } else if (al_truthy((() => {
    const d = head(defs);
    return (
      al_eq(xaObjSymSec(d), sym("text")) &&
      (
        al_bool((xaObjSymOff(d) > off)) &&
        (
          al_bool((xaObjSymOff(d) < lim)) &&
          (stringp(xaObjSymName(d)) && al_bool((!al_truthy(xaObjDotLblP(xaObjSymName(d))))))
        )
      )
    );
  })())) {
    return xaBeLeafMdNext(tail(defs), off, xaObjSymOff(head(defs)));
  } else {
    return xaBeLeafMdNext(tail(defs), off, lim);
  }
}

/**
 * x86-64 instruction end offsets (relative to fast-off) of every MIR instruction of insts, read from the ENCODED
 * bytes of text (the assembler may shorten branches, so MIR sizes are not used): each non-label instruction consumes
 * one decoded instruction, alignment padding consumes decoded NOPs up to the next 16-byte boundary, labels are empty.
 * Returns the vector of ends, or nil unless the walk ends exactly at slow-off.
 */
export function xaBeLeafMdX64Ends(insts: unknown, text: unknown, pos: unknown, fastOff: unknown, slowOff: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    if ((pos === slowOff)) {
      return xaAirListToVec(reverse(acc));
    } else {
      return null;
    }
  } else {
    const op = head(head(insts));
    if (al_equal(op, 0n)) {
      return xaBeLeafMdX64Ends(tail(insts), text, pos, fastOff, slowOff, cons(al_wrap((pos - fastOff)), acc));
    } else if ((al_equal(op, 51n) || al_equal(op, 191n))) {
      const np = xaBeLeafMdX64Pad(text, pos, slowOff);
      if ((np < 0n)) {
        return null;
      } else {
        return xaBeLeafMdX64Ends(tail(insts), text, np, fastOff, slowOff, cons(al_wrap((np - fastOff)), acc));
      }
    } else {
      const n = ((pos < slowOff) ? xaDwcPkLen(xaDwcDecode(text, pos, slowOff)) : 0n);
      if ((n <= 0n)) {
        return null;
      } else {
        return xaBeLeafMdX64Ends(tail(insts), text, al_wrap((pos + n)), fastOff, slowOff, cons(al_wrap((al_wrap((pos + n)) - fastOff)), acc));
      }
    }
  }
}

/** Skip decoded padding instructions from pos to the next 16-byte boundary (-1 when it overshoots the range). */
export function xaBeLeafMdX64Pad(text: unknown, pos: unknown, lim: unknown): unknown {
  if (((pos & 15n) === 0n)) {
    return pos;
  } else if ((pos >= lim)) {
    return -1n;
  } else {
    const n = xaDwcPkLen(xaDwcDecode(text, pos, lim));
    if ((n <= 0n)) {
      return -1n;
    } else {
      return xaBeLeafMdX64Pad(text, al_wrap((pos + n)), lim);
    }
  }
}

/** One record `#(c-sym c-off fast-off slow-off slow-end isa abi tier desc pro-ends epis)` or nil. */
export function xaBeLeafMdRecord(cSym: unknown, insts: unknown, defs: unknown, textSz: unknown, isa: unknown, abi: unknown, text: unknown): unknown {
  const cOff = xaBeLeafMdOff(defs, cSym);
  const fastOff = xaBeLeafMdOff(defs, xaBeLeafFastLbl(cSym));
  const slowOff = xaBeLeafMdOff(defs, xaBeLeafSlowLbl(cSym));
  const dt = (
    ((cOff < 0n) || (fastOff < 0n) || (slowOff < 0n) || (insts === null))
      ? null
      : xaBeLeafMdDesc(insts, cSym, isa, abi)
  );
  if ((dt === null)) {
    return null;
  } else {
    const d = al_vec_ref(dt, 0n);
    const code = xaAirListToVec(insts);
    const ends = (
      al_equal(isa, "x86-64")
        ? xaBeLeafMdX64Ends(insts, text, fastOff, fastOff, slowOff, null)
        : xaBeLeafMdEnds(insts, isa, fastOff, fastOff, null)
    );
    const total = ((vecp(ends) && (al_len(ends) > 0n)) ? al_vec_ref(ends, al_wrap((al_len(ends) - 1n))) : -1n);
    if (((ends === null) || (!(al_wrap((fastOff + total)) === slowOff)) || (cOff > fastOff))) {
      return null;
    } else {
      return [
        cSym,
        cOff,
        fastOff,
        slowOff,
        xaBeLeafMdNext(defs, slowOff, textSz),
        isa,
        abi,
        al_vec_ref(dt, 1n),
        d,
        xaBeLeafMdSlice(ends, 0n, xaBeLeafMdNpro(d), null),
        (
          al_truthy(xaBeLeafDescFramedP(d))
            ? xaBeLeafMdEpis(code, ends, 0n, d, xaBeLeafSlowLbl(cSym), null)
            : null
        )
      ];
    }
  }
}

/** Records of every fast body of code in a bundle (isa "x86-64" or "aarch64"). */
export function xaBeLeafMdRecords(bodies: unknown, defs: unknown, textSz: unknown, isa: unknown, abi: unknown, text: unknown, acc: unknown): unknown {
  if ((bodies === null)) {
    return reverse(acc);
  } else {
    const r = xaBeLeafMdRecord(head(head(bodies)), tail(head(bodies)), defs, textSz, isa, abi, text);
    return xaBeLeafMdRecords(tail(bodies), defs, textSz, isa, abi, text, ((r === null) ? acc : cons(r, acc)));
  }
}

/** Byte length of an ObjBundle text payload. */
export function xaBeLeafMdTextLen(p: unknown): unknown {
  if (stringp(p)) {
    return al_len(p);
  } else {
    return xaObjElfPayloadLen(p);
  }
}

/**
 * Attach the leaf metadata of the final code: ObjBundle field 16 gets the Section 6.3 gate payload (one record per
 * export of exps, see `src/xa_be_leaf_meta.aln`) and field 17 the per-PC unwind descriptors of the accepted fast
 * bodies (read only by the `-g` post-passes). A bundle with neither is returned unchanged, so its bytes do not change.
 */
export function xaObjLeafAttach(bundle: unknown, code: unknown, isa: unknown, exps: unknown): unknown {
  const bodies = xaBeLeafMdBodies(code, isa, null);
  const abi = ((!(al_equal(isa, "x86-64"))) ? "aapcs64" : (al_equal(xaObjBFmt(bundle), "coff64") ? "win64" : "sysv"));
  const recs = (
    (bodies === null)
      ? null
      : xaBeLeafMdRecords(bodies, xaAppendFast(xaObjBLocals(bundle), xaObjBGlobals(bundle)), xaBeLeafMdTextLen(xaObjBText(bundle)), isa, abi, (al_equal(isa, "x86-64") ? xaObjElfPayloadStr(xaObjBText(bundle)) : ""), null)
  );
  const unw = ((recs === null) ? null : xaBeLeafMdEncode(recs));
  const gate = xaBeLeafGmPayload(bundle, code, isa, exps);
  if (((unw === null) && (gate === null))) {
    return bundle;
  } else {
    return xaBeLeafGmSet(bundle, gate, unw);
  }
}

/** List xs with element n replaced by v. */
export function xaBeLeafMdSetNth(xs: unknown, n: unknown, v: unknown, i: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaBeLeafMdSetNth(tail(xs), n, v, al_wrap((i + 1n)), cons(((i === n) ? v : head(xs)), acc));
  }
}

/** The leaf metadata bytes of a bundle (field 16), or nil. */
export function xaObjBLeafMeta(b: unknown): unknown {
  if ((xaListLen(b) > 16n)) {
    const m = nth(16n, b);
    if ((stringp(m) && (al_len(m) > 0n))) {
      return m;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Push the little-endian bytes of v (n bytes) onto reversed byte list acc. */
export function xaBeLeafMdU(v: unknown, n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaBeLeafMdU((v >> 8n), al_wrap((n - 1n)), cons((v & 255n), acc));
  }
}

/** Push a list of u16 values. */
export function xaBeLeafMdU16s(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaBeLeafMdU16s(tail(xs), xaBeLeafMdU(head(xs), 2n, acc));
  }
}

/** Push the bytes of string s. */
export function xaBeLeafMdStr(s: unknown, i: unknown, acc: unknown): unknown {
  if ((i >= al_len(s))) {
    return acc;
  } else {
    return xaBeLeafMdStr(s, al_wrap((i + 1n)), cons(al_at(s, i), acc));
  }
}

/** Push zero padding until the byte count n is a multiple of 4. */
export function xaBeLeafMdPad4(n: unknown, acc: unknown): unknown {
  if (((n & 3n) === 0n)) {
    return acc;
  } else {
    return xaBeLeafMdPad4(al_wrap((n + 1n)), cons(0n, acc));
  }
}

/** Encode one record onto reversed acc. */
export function xaBeLeafMdEncRec(r: unknown, acc: unknown): unknown {
  const d = al_vec_ref(r, 8n);
  const cs = xaBeLeafDescCs(d);
  const sv = xaBeLeafDescSaves(d);
  const pro = al_vec_ref(r, 9n);
  const epis = al_vec_ref(r, 10n);
  const fl = ((al_truthy(xaBeLeafDescFramedP(d)) ? 1n : 0n) | ((al_truthy(xaBeLeafDescRawP(d)) ? 2n : 0n) | ((al_vec_ref(r, 7n) === 2n) ? 4n : 0n)));
  const __th_1 = (() => {
    const __th_1 = acc;
    const __th_2 = xaBeLeafMdU(al_vec_ref(r, 1n), 4n, __th_1);
    const __th_3 = xaBeLeafMdU(al_vec_ref(r, 2n), 4n, __th_2);
    const __th_4 = xaBeLeafMdU(al_vec_ref(r, 3n), 4n, __th_3);
    const __th_5 = xaBeLeafMdU(al_vec_ref(r, 4n), 4n, __th_4);
    const __th_6 = cons((al_equal(al_vec_ref(r, 5n), "x86-64") ? 1n : 2n), __th_5);
    const __th_7 = cons(
      (al_equal(al_vec_ref(r, 6n), "win64") ? 2n : (al_equal(al_vec_ref(r, 6n), "aapcs64") ? 3n : 1n)),
      __th_6
    );
    const __th_8 = cons(al_vec_ref(r, 7n), __th_7);
    const __th_9 = cons(fl, __th_8);
    const __th_10 = xaBeLeafMdU(xaBeLeafDescN(d), 4n, __th_9);
    const __th_11 = cons(xaListLen(cs), __th_10);
    const __th_12 = cons(xaListLen(sv), __th_11);
    const __th_13 = cons(xaListLen(pro), __th_12);
    const __th_14 = cons(xaListLen(epis), __th_13);
    const __th_15 = xaBeLeafMdU(al_len(al_vec_ref(r, 0n)), 2n, __th_14);
    return xaBeLeafMdStr(al_vec_ref(r, 0n), 0n, __th_15);
  })();
  const __th_2 = xaBeLeafMdEncBytes(cs, __th_1);
  const __th_3 = xaBeLeafMdEncSaves(sv, __th_2);
  const __th_4 = xaBeLeafMdU16s(pro, __th_3);
  return xaBeLeafMdEncEpis(epis, __th_4);
}

export function xaBeLeafMdEncBytes(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaBeLeafMdEncBytes(tail(xs), cons(head(xs), acc));
  }
}

export function xaBeLeafMdEncSaves(sv: unknown, acc: unknown): unknown {
  if ((sv === null)) {
    return acc;
  } else {
    return xaBeLeafMdEncSaves(tail(sv), xaBeLeafMdU((nth(2n, head(sv)) & 65535n), 2n, cons(nth(1n, head(sv)), cons((al_eq(nth(0n, head(sv)), sym("g")) ? 0n : 1n), acc))));
  }
}

export function xaBeLeafMdEncEpis(es: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return acc;
  } else {
    const e = head(es);
    return xaBeLeafMdEncEpis(tail(es), xaBeLeafMdU16s(nth(2n, e), xaBeLeafMdU(nth(1n, e), 2n, cons(xaListLen(nth(2n, e)), cons(nth(0n, e), acc)))));
  }
}

/** Encode records as the metadata desc bytes (header + records + padding). */
export function xaBeLeafMdEncode(recs: unknown): unknown {
  const body = xaBeLeafMdEncRecs(recs, xaBeLeafMdU(xaListLen(recs), 4n, xaBeLeafMdU(1n, 4n, null)));
  const padded = xaBeLeafMdPad4(xaListLen(body), body);
  return xaDwcBytes(padded);
}

export function xaBeLeafMdEncRecs(rs: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return acc;
  } else {
    return xaBeLeafMdEncRecs(tail(rs), xaBeLeafMdEncRec(head(rs), acc));
  }
}

/** Little-endian unsigned n-byte read of string s at off. */
export function xaBeLeafMdRd(s: unknown, off: unknown, n: unknown): unknown {
  return xaBeLeafMdRdLoop(s, off, al_wrap((n - 1n)), 0n);
}

export function xaBeLeafMdRdLoop(s: unknown, off: unknown, i: unknown, acc: unknown): unknown {
  if ((i < 0n)) {
    return acc;
  } else {
    return xaBeLeafMdRdLoop(s, off, al_wrap((i - 1n)), (al_wrap((acc << 8n)) | al_at(s, al_wrap((off + i)))));
  }
}

/**
 * Decode metadata desc bytes into records `#(name c-off fast-off slow-off slow-end isa abi tier flags n cs saves pro
 * epis)` (cs a list, saves `(kind reg off)`, pro a list of ends, epis `(kind start ends)`), or nil when malformed.
 */
export function xaBeLeafMdDecode(s: unknown): unknown {
  if (((!stringp(s)) || (al_len(s) < 8n) || (!(xaBeLeafMdRd(s, 0n, 4n) === 1n)))) {
    return null;
  } else {
    return xaBeLeafMdDecRecs(s, 8n, xaBeLeafMdRd(s, 4n, 4n), null);
  }
}

export function xaBeLeafMdDecRecs(s: unknown, p: unknown, k: unknown, acc: unknown): unknown {
  const sz = al_len(s);
  if ((k <= 0n)) {
    return reverse(acc);
  } else if ((al_wrap((p + 30n)) > sz)) {
    return null;
  } else {
    const ncs = al_at(s, al_wrap((p + 24n)));
    const nsv = al_at(s, al_wrap((p + 25n)));
    const npro = al_at(s, al_wrap((p + 26n)));
    const nepi = al_at(s, al_wrap((p + 27n)));
    const nl = xaBeLeafMdRd(s, al_wrap((p + 28n)), 2n);
    const q0 = al_wrap((p + 30n));
    const q1 = al_wrap((q0 + nl));
    const q2 = al_wrap((q1 + ncs));
    const q3 = al_wrap((q2 + al_wrap((4n * nsv))));
    const q4 = al_wrap((q3 + al_wrap((2n * npro))));
    if ((q4 > sz)) {
      return null;
    } else {
      const er = xaBeLeafMdDecEpis(s, q4, nepi, sz, null);
      if (al_eq(er, sym("bad"))) {
        return null;
      } else {
        return xaBeLeafMdDecRecs(s, tail(er), al_wrap((k - 1n)), cons(
          [
            al_sub(s, q0, q1),
            xaBeLeafMdRd(s, p, 4n),
            xaBeLeafMdRd(s, al_wrap((p + 4n)), 4n),
            xaBeLeafMdRd(s, al_wrap((p + 8n)), 4n),
            xaBeLeafMdRd(s, al_wrap((p + 12n)), 4n),
            ((al_at(s, al_wrap((p + 16n))) === 1n) ? "x86-64" : "aarch64"),
            al_at(s, al_wrap((p + 17n))),
            al_at(s, al_wrap((p + 18n))),
            al_at(s, al_wrap((p + 19n))),
            xaBeLeafMdRd(s, al_wrap((p + 20n)), 4n),
            xaBeLeafMdDecBytes(s, q1, ncs, null),
            xaBeLeafMdDecSaves(s, q2, nsv, null),
            xaBeLeafMdDecU16s(s, q3, npro, null),
            head(er)
          ],
          acc
        ));
      }
    }
  }
}

export function xaBeLeafMdDecBytes(s: unknown, p: unknown, n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return reverse(acc);
  } else {
    return xaBeLeafMdDecBytes(s, al_wrap((p + 1n)), al_wrap((n - 1n)), cons(al_at(s, p), acc));
  }
}

export function xaBeLeafMdDecU16s(s: unknown, p: unknown, n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return reverse(acc);
  } else {
    return xaBeLeafMdDecU16s(s, al_wrap((p + 2n)), al_wrap((n - 1n)), cons(xaBeLeafMdRd(s, p, 2n), acc));
  }
}

export function xaBeLeafMdDecSaves(s: unknown, p: unknown, n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return reverse(acc);
  } else {
    const o = xaBeLeafMdRd(s, al_wrap((p + 2n)), 2n);
    return xaBeLeafMdDecSaves(s, al_wrap((p + 4n)), al_wrap((n - 1n)), cons(
      [
        ((al_at(s, p) === 0n) ? sym("g") : sym("f")),
        al_at(s, al_wrap((p + 1n))),
        ((o >= 32768n) ? al_wrap((o - 65536n)) : o)
      ],
      acc
    ));
  }
}

export function xaBeLeafMdDecEpis(s: unknown, p: unknown, n: unknown, sz: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return cons(reverse(acc), p);
  } else if ((al_wrap((p + 4n)) > sz)) {
    return sym("bad");
  } else {
    const m = al_at(s, al_wrap((p + 1n)));
    const nxt = al_wrap((al_wrap((p + 4n)) + al_wrap((2n * m))));
    if ((nxt > sz)) {
      return sym("bad");
    } else {
      return xaBeLeafMdDecEpis(s, nxt, al_wrap((n - 1n)), sz, cons(
        [
          al_at(s, p),
          xaBeLeafMdRd(s, al_wrap((p + 2n)), 2n),
          xaBeLeafMdDecU16s(s, al_wrap((p + 4n)), m, null)
        ],
        acc
      ));
    }
  }
}

/** DWARF register number of x86-64 register id r (Alien ids rax rcx rdx rbx rsp rbp rsi rdi r8..r15). */
export function xaBeLeafCfiX64Dw(r: unknown): unknown {
  if ((r < 8n)) {
    return nth(r, [0n, 2n, 1n, 3n, 7n, 6n, 4n, 5n]);
  } else {
    return r;
  }
}

/** Push a ULEB128 value onto the reversed op list. */
export function xaBeLeafCfiUleb(v: unknown, acc: unknown): unknown {
  return xaDwcUleb(v, acc);
}

/** `DW_CFA_same_value r` (0x08) for each register of rs. */
export function xaBeLeafCfiSame(rs: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return acc;
  } else {
    return xaBeLeafCfiSame(tail(rs), xaBeLeafCfiUleb(head(rs), cons(8n, acc)));
  }
}

/** `DW_CFA_offset r, f` (0x80 | r) with factored offset f. */
export function xaBeLeafCfiOff(r: unknown, f: unknown, acc: unknown): unknown {
  return xaBeLeafCfiUleb(f, cons((128n | r), acc));
}

/** Advance from loc to pc (code units of `unit` bytes): `(new-loc . acc)`. */
export function xaBeLeafCfiAdv(loc: unknown, pc: unknown, unit: unknown, acc: unknown): unknown {
  if ((pc <= loc)) {
    return cons(loc, acc);
  } else {
    return cons(pc, xaDwcEmitAdvance(al_div(al_wrap((pc - loc)), unit), acc));
  }
}

/**
 * Reversed CFI ops of a decoded record (see `xa-be-leaf-md-decode`): a frameless body keeps the CIE rule (one
 * `DW_CFA_nop`); a framed body gets the initial same_value rows, per-prologue rows and per-epilogue rows.
 */
export function xaBeLeafCfiOps(r: unknown): unknown {
  if (((al_vec_ref(r, 8n) & 1n) === 0n)) {
    return [0n];
  } else if (al_equal(al_vec_ref(r, 5n), "x86-64")) {
    return xaBeLeafCfiX64(r);
  } else {
    return xaBeLeafCfiA64(r);
  }
}

/**
 * x86-64: initial same_value rbp + <cs>; after `push rbp`: def_cfa_offset 16, offset rbp at CFA-16; after
 * `mov rbp, rsp`: def_cfa_register rbp; after each `push <cs_i>` (1-based i): offset <cs_i> at CFA-(16+8i).
 */
export function xaBeLeafCfiX64(r: unknown): unknown {
  const cs = xaBeLeafCfiX64Dws(al_vec_ref(r, 10n), null);
  const pro = al_vec_ref(r, 12n);
  const a0 = xaBeLeafCfiSame(cons(6n, cs), null);
  const s1 = xaBeLeafCfiAdv(0n, nth(0n, pro), 1n, a0);
  const a1 = xaBeLeafCfiOff(6n, 2n, xaBeLeafCfiUleb(16n, cons(14n, tail(s1))));
  const s2 = xaBeLeafCfiAdv(head(s1), nth(1n, pro), 1n, a1);
  const a2 = xaBeLeafCfiUleb(6n, cons(13n, tail(s2)));
  const s3 = xaBeLeafCfiX64Pushes(cs, tail(tail(pro)), 3n, head(s2), a2);
  return tail(xaBeLeafCfiX64Epis(al_vec_ref(r, 13n), cs, head(s3), tail(s3)));
}

export function xaBeLeafCfiX64Dws(rs: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return reverse(acc);
  } else {
    return xaBeLeafCfiX64Dws(tail(rs), cons(xaBeLeafCfiX64Dw(head(rs)), acc));
  }
}

export function xaBeLeafCfiX64Pushes(cs: unknown, pro: unknown, f: unknown, loc: unknown, acc: unknown): unknown {
  if (((cs === null) || (pro === null))) {
    return cons(loc, acc);
  } else {
    const s = xaBeLeafCfiAdv(loc, head(pro), 1n, acc);
    return xaBeLeafCfiX64Pushes(tail(cs), tail(pro), al_wrap((f + 1n)), head(s), xaBeLeafCfiOff(head(cs), f, tail(s)));
  }
}

/**
 * x86-64 epilogues: remember_state at the start; after `add rsp, N` no change; after each `pop <cs>` same_value;
 * after `pop rbp` def_cfa rsp+8 and same_value rbp; restore_state after the `ret` / `jmp xa_lf_slow_<c-sym>`.
 */
export function xaBeLeafCfiX64Epis(es: unknown, cs: unknown, loc: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return cons(loc, acc);
  } else {
    const e = head(es);
    const ends = nth(2n, e);
    const m = xaListLen(ends);
    const s0 = xaBeLeafCfiAdv(loc, nth(1n, e), 1n, acc);
    const nalloc = al_wrap((al_wrap((m - 2n)) - xaListLen(cs)));
    const s1 = xaBeLeafCfiX64Pops(reverse(cs), xaBeLeafMdDrop(ends, nalloc), head(s0), cons(10n, tail(s0)));
    const pr = head(xaBeLeafMdDrop(ends, al_wrap((nalloc + xaListLen(cs)))));
    const s2 = xaBeLeafCfiAdv(head(s1), pr, 1n, tail(s1));
    const a2 = xaBeLeafCfiSame([6n], xaBeLeafCfiUleb(8n, xaBeLeafCfiUleb(7n, cons(12n, tail(s2)))));
    const s3 = xaBeLeafCfiAdv(head(s2), nth(al_wrap((m - 1n)), ends), 1n, a2);
    return xaBeLeafCfiX64Epis(tail(es), cs, head(s3), cons(11n, tail(s3)));
  }
}

export function xaBeLeafCfiX64Pops(rs: unknown, ends: unknown, loc: unknown, acc: unknown): unknown {
  if (((rs === null) || (ends === null))) {
    return cons(loc, acc);
  } else {
    const s = xaBeLeafCfiAdv(loc, head(ends), 1n, acc);
    return xaBeLeafCfiX64Pops(tail(rs), tail(ends), head(s), xaBeLeafCfiSame([head(rs)], tail(s)));
  }
}

/** The list xs without its first n elements. */
export function xaBeLeafMdDrop(xs: unknown, n: unknown): unknown {
  if (((xs === null) || (n <= 0n))) {
    return xs;
  } else {
    return xaBeLeafMdDrop(tail(xs), al_wrap((n - 1n)));
  }
}

/**
 * AArch64: initial same_value x29, x30, <cs>; after `stp x29, x30, [sp, #-16]!`: def_cfa_offset 16, offset x29 at
 * CFA-16, x30 at CFA-8; after `mov x29, sp`: def_cfa_register x29; after pair j (`[x29, #-16(j+1)]`): offsets of its
 * registers at CFA-(32+16j) and CFA-(24+16j) (an xzr partner gets no row).
 */
export function xaBeLeafCfiA64(r: unknown): unknown {
  const cs = al_vec_ref(r, 10n);
  const pro = al_vec_ref(r, 12n);
  const a0 = xaBeLeafCfiSame(cons(29n, cons(30n, cs)), null);
  const s1 = xaBeLeafCfiAdv(0n, nth(0n, pro), 4n, a0);
  const a1 = xaBeLeafCfiOff(30n, 1n, xaBeLeafCfiOff(29n, 2n, xaBeLeafCfiUleb(16n, cons(14n, tail(s1)))));
  const s2 = xaBeLeafCfiAdv(head(s1), nth(1n, pro), 4n, a1);
  const a2 = xaBeLeafCfiUleb(29n, cons(13n, tail(s2)));
  const s3 = xaBeLeafCfiA64Pairs(cs, xaBeLeafMdDrop(pro, ((al_vec_ref(r, 9n) > 0n) ? 3n : 2n)), 4n, head(s2), a2);
  return tail(xaBeLeafCfiA64Epis(al_vec_ref(r, 13n), cs, head(s3), tail(s3)));
}

export function xaBeLeafCfiA64Pairs(cs: unknown, pro: unknown, f: unknown, loc: unknown, acc: unknown): unknown {
  if (((cs === null) || (pro === null))) {
    return cons(loc, acc);
  } else {
    const s = xaBeLeafCfiAdv(loc, head(pro), 4n, acc);
    const a1 = xaBeLeafCfiOff(head(cs), f, tail(s));
    const a2 = (pairp(tail(cs)) ? xaBeLeafCfiOff(head(tail(cs)), al_wrap((f - 1n)), a1) : a1);
    return xaBeLeafCfiA64Pairs((pairp(tail(cs)) ? tail(tail(cs)) : null), tail(pro), al_wrap((f + 2n)), head(s), a2);
  }
}

/**
 * AArch64 epilogues: remember_state; after each `ldp` pair same_value for its registers; after `mov sp, x29`
 * def_cfa sp+16; after `ldp x29, x30, [sp], #16` def_cfa_offset 0 + same_value x29 + same_value x30; restore_state
 * after the `ret` / `b xa_lf_slow_<c-sym>` (an advance past that 4-byte instruction precedes it).
 */
export function xaBeLeafCfiA64Epis(es: unknown, cs: unknown, loc: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return cons(loc, acc);
  } else {
    const e = head(es);
    const ends = nth(2n, e);
    const m = xaListLen(ends);
    const np = (al_wrap((xaListLen(cs) + 1n)) >> 1n);
    const s0 = xaBeLeafCfiAdv(loc, nth(1n, e), 4n, acc);
    const s1 = xaBeLeafCfiA64Lpairs(cs, ends, head(s0), cons(10n, tail(s0)));
    const s2 = xaBeLeafCfiAdv(head(s1), nth(np, ends), 4n, tail(s1));
    const a2 = xaBeLeafCfiUleb(16n, xaBeLeafCfiUleb(31n, cons(12n, tail(s2))));
    const s3 = xaBeLeafCfiAdv(head(s2), nth(al_wrap((np + 1n)), ends), 4n, a2);
    const a3 = xaBeLeafCfiSame([29n, 30n], xaBeLeafCfiUleb(0n, cons(14n, tail(s3))));
    const s4 = xaBeLeafCfiAdv(head(s3), nth(al_wrap((m - 1n)), ends), 4n, a3);
    return xaBeLeafCfiA64Epis(tail(es), cs, head(s4), cons(11n, tail(s4)));
  }
}

export function xaBeLeafCfiA64Lpairs(cs: unknown, ends: unknown, loc: unknown, acc: unknown): unknown {
  if (((cs === null) || (ends === null))) {
    return cons(loc, acc);
  } else {
    const s = xaBeLeafCfiAdv(loc, head(ends), 4n, acc);
    return xaBeLeafCfiA64Lpairs((pairp(tail(cs)) ? tail(tail(cs)) : null), tail(ends), head(s), xaBeLeafCfiSame((pairp(tail(cs)) ? [head(cs), head(tail(cs))] : [head(cs)]), tail(s)));
  }
}

/**
 * Replace the CFI seed of every function record `(off len seed)` that starts a fast body of recs with that body's
 * descriptor-driven op list, and of every record that starts its frameless `c-sym` guard with the fast body's initial
 * `DW_CFA_same_value` rows (Section 3.6: the guard writes none of the tracked registers; Sol R1 B2), both consumed by
 * `xa-dw-fn-ops` for `.debug_frame` and `.eh_frame` alike; other functions keep their seed.
 */
export function xaBeLeafCfiFuncs(cf: unknown, recs: unknown, acc: unknown): unknown {
  if ((cf === null)) {
    return reverse(acc);
  } else {
    const f = head(cf);
    const r = xaBeLeafCfiFind(recs, nth(0n, f), 2n);
    const g = xaBeLeafCfiFind(recs, nth(0n, f), 1n);
    return xaBeLeafCfiFuncs(tail(cf), recs, cons(
      ((al_truthy(r) && (nth(1n, f) === al_wrap((al_vec_ref(r, 3n) - al_vec_ref(r, 2n))))) ? [nth(0n, f), nth(1n, f), xaBeLeafCfiOps(r)] : ((al_truthy(g) && (nth(1n, f) === al_wrap((al_vec_ref(g, 2n) - al_vec_ref(g, 1n))))) ? [nth(0n, f), nth(1n, f), xaBeLeafCfiGuardOps(g)] : f)),
      acc
    ));
  }
}

export function xaBeLeafCfiFind(recs: unknown, off: unknown, k: unknown): unknown {
  if ((recs === null)) {
    return null;
  } else if ((al_vec_ref(head(recs), k) === off)) {
    return head(recs);
  } else {
    return xaBeLeafCfiFind(tail(recs), off, k);
  }
}

/**
 * Reversed CFI ops of the frameless `c-sym` guard of record r: the initial `DW_CFA_same_value` rows of its framed fast
 * body (x86-64 rbp and every `<cs_i>`, AArch64 x29, x30 and every `<cs_i>`), or the CIE rule for a frameless fast body.
 */
export function xaBeLeafCfiGuardOps(r: unknown): unknown {
  if (((al_vec_ref(r, 8n) & 1n) === 0n)) {
    return [0n];
  } else if (al_equal(al_vec_ref(r, 5n), "x86-64")) {
    return xaBeLeafCfiSame(cons(6n, xaBeLeafCfiX64Dws(al_vec_ref(r, 10n), null)), null);
  } else {
    return xaBeLeafCfiSame(cons(29n, cons(30n, al_vec_ref(r, 10n))), null);
  }
}

/**
 * ELF note of the gate payload desc: namesz 6 ("Alien\0" padded to 8), descsz, type 1 (`NT_ALIEN_LEAF`), then the
 * desc padded with zero bytes to a multiple of 4 (the padding lies outside descsz).
 */
export function xaObjLeafElfNote(desc: unknown): unknown {
  const acc = xaBeLeafMdStr("Alien", 0n, xaBeLeafMdU(1n, 4n, xaBeLeafMdU(al_len(desc), 4n, xaBeLeafMdU(6n, 4n, null))));
  const hdr = xaDwcBytes(cons(0n, cons(0n, cons(0n, acc))));
  return bytesConcat([hdr, desc, xaDwcBytes(xaBeLeafMdPad4(al_len(desc), null))]);
}

/**
 * COFF metadata section record `(name data patches relocs flags)` appended LAST after any DWARF sections:
 * IMAGE_SCN_CNT_INITIALIZED_DATA | LNK_REMOVE | ALIGN_4BYTES | MEM_DISCARDABLE | MEM_READ (0x42300840), never loaded.
 */
export function xaObjLeafCoffDsecs(bundle: unknown, dsecs: unknown): unknown {
  const m = xaObjBLeafMeta(bundle);
  if ((m === null)) {
    return dsecs;
  } else {
    return xaAppendFast(dsecs, [[".alienlf", m, new Map(), null, 1110444096n]]);
  }
}

/** Push the ELF section header of the optional `.note.alien.leaf` section (SHT_NOTE, no flags, align 4) onto acc. */
export function xaBeLeafElfNoteShdr(note: unknown, nm: unknown, off: unknown, acc: unknown): unknown {
  if ((note === null)) {
    return acc;
  } else {
    return xaObjElfPushShdr(nm, 7n, 0n, 0n, off, al_len(note), 0n, 0n, 4n, 0n, acc);
  }
}

/** The elements of xs that are not nil (in order). */
export function xaBeLeafDropNils(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((head(xs) === null)) {
    return xaBeLeafDropNils(tail(xs), acc);
  } else {
    return xaBeLeafDropNils(tail(xs), cons(head(xs), acc));
  }
}

/** The desc bytes of an ELF `NT_ALIEN_LEAF` note section payload (12-byte header, 8-byte "Alien" name), or nil. */
export function xaBeLeafNoteDesc(s: unknown): unknown {
  if (((!stringp(s)) || (al_len(s) < 20n) || (!(xaBeLeafMdRd(s, 0n, 4n) === 6n)))) {
    return null;
  } else {
    const n = xaBeLeafMdRd(s, 4n, 4n);
    if ((al_wrap((20n + n)) > al_len(s))) {
      return null;
    } else {
      return al_sub(s, 20n, al_wrap((20n + n)));
    }
  }
}

/**
 * Decoded per-PC unwind records carried in slot 4 of a `-g` post-pass `extra` vector (ObjBundle field 17; the
 * object's metadata section holds only the Section 6.3 gate payload), or nil.
 */
export function xaBeLeafExtraRecs(extra: unknown): unknown {
  if ((vecp(extra) && (al_len(extra) > 4n) && stringp(al_vec_ref(extra, 4n)))) {
    return xaBeLeafMdDecode(al_vec_ref(extra, 4n));
  } else {
    return null;
  }
}

