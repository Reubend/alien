// [Alien pure view (ts) | 46 fns, 0 structs | 0 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Bytes of the x86-64 `xa-push-nops-raw` fill of length n as a string (packed entries: count in bits 56..63, bytes
 * little-endian below).
 */
export function xaBeLeafGmNops(n: unknown): unknown {
  return xaDwcBytes(xaBeLeafGmUnpack(reverse(xaPushNopsRaw(n, null)), null));
}

/** Reversed byte list of packed fill entries pks pushed onto acc. */
export function xaBeLeafGmUnpack(pks: unknown, acc: unknown): unknown {
  if ((pks === null)) {
    return acc;
  } else {
    return xaBeLeafGmUnpack(tail(pks), xaBeLeafGmUnpack1((head(pks) & 72057594037927935n), (head(pks) >> 56n), acc));
  }
}

/** Push the low cnt bytes of v (little-endian) onto reversed acc. */
export function xaBeLeafGmUnpack1(v: unknown, cnt: unknown, acc: unknown): unknown {
  if ((cnt <= 0n)) {
    return acc;
  } else {
    return xaBeLeafGmUnpack1((v >> 8n), al_wrap((cnt - 1n)), cons((v & 255n), acc));
  }
}

/** Round p up to a multiple of a. */
export function xaBeLeafGmUp(p: unknown, a: unknown): unknown {
  return al_wrap((al_div(al_wrap((p + al_wrap((a - 1n)))), a) * a));
}

/** True when bytes [p, b) of text are all zero. */
export function xaBeLeafGmZerosP(text: unknown, p: unknown, b: unknown): unknown {
  if ((p >= b)) {
    return true;
  } else if ((al_at(text, p) === 0n)) {
    return xaBeLeafGmZerosP(text, al_wrap((p + 1n)), b);
  } else {
    return null;
  }
}

/**
 * True when bytes [p, b) of text are exactly an x86-64 alignment fill for position p: `align16` / `align32` NOPs, or
 * `align8` zero bytes. A zero-length gap is fill.
 */
export function xaBeLeafGmX64FillP(text: unknown, p: unknown, b: unknown): unknown {
  return (
    (p === b)
      ? true
      : (
        (((xaBeLeafGmUp(p, 16n) === b) || (xaBeLeafGmUp(p, 32n) === b)) &&
          al_equal(al_sub(text, p, b), xaBeLeafGmNops(al_wrap((b - p)))))
          ? true
          : ((xaBeLeafGmUp(p, 8n) === b) ? xaBeLeafGmZerosP(text, p, b) : null)
      )
  );
}

/** Little-endian u32 of text at p. */
export function xaBeLeafGmW(text: unknown, p: unknown): unknown {
  return xaBeLeafMdRd(text, p, 4n);
}

/** True when words [p, b) are all `nop` (0xd503201f). */
export function xaBeLeafGmNopwP(text: unknown, p: unknown, b: unknown): unknown {
  if ((p >= b)) {
    return true;
  } else if ((xaBeLeafGmW(text, p) === 3573751839n)) {
    return xaBeLeafGmNopwP(text, al_wrap((p + 4n)), b);
  } else {
    return null;
  }
}

/**
 * True when words [p, b) are exactly an AArch64 alignment fill for position p: `align32` `nop` words, or
 * `align8` / `align16` zero words. A zero-length gap is fill.
 */
export function xaBeLeafGmA64FillP(text: unknown, p: unknown, b: unknown): unknown {
  return (
    (p === b)
      ? true
      : al_or(
        ((xaBeLeafGmUp(p, 32n) === b) ? xaBeLeafGmNopwP(text, p, b) : null),
        () => (
          ((xaBeLeafGmUp(p, 8n) === b) || (xaBeLeafGmUp(p, 16n) === b))
            ? xaBeLeafGmZerosP(text, p, b)
            : null
        )
      )
  );
}

/**
 * Instruction boundaries of text from start up to b (ascending, start first), or nil unless the decode lands
 * exactly on b. x86-64 uses the table-driven length decoder; AArch64 is one 4-byte word per instruction.
 */
export function xaBeLeafGmBounds(text: unknown, isa: unknown, p: unknown, b: unknown, acc: unknown): unknown {
  if ((p === b)) {
    return reverse(cons(p, acc));
  } else if ((p > b)) {
    return null;
  } else if (al_equal(isa, "x86-64")) {
    const n = xaDwcPkLen(xaDwcDecode(text, p, b));
    if ((n <= 0n)) {
      return null;
    } else {
      return xaBeLeafGmBounds(text, isa, al_wrap((p + n)), b, cons(p, acc));
    }
  } else {
    return xaBeLeafGmBounds(text, isa, al_wrap((p + 4n)), b, cons(p, acc));
  }
}

/**
 * End of the body starting at start whose owner range stops at b: the first instruction boundary whose tail to b is
 * exactly alignment fill, or -1 when no boundary qualifies or the decode does not land on b.
 */
export function xaBeLeafGmEnd(text: unknown, isa: unknown, start: unknown, b: unknown): unknown {
  if (((start < 0n) || (start > b) || (b > al_len(text)))) {
    return -1n;
  } else {
    return xaBeLeafGmFirstFill(text, isa, xaBeLeafGmBounds(text, isa, start, b, null), b);
  }
}

export function xaBeLeafGmFirstFill(text: unknown, isa: unknown, bs: unknown, b: unknown): unknown {
  if ((bs === null)) {
    return -1n;
  } else if (al_truthy((
    al_equal(isa, "x86-64")
      ? xaBeLeafGmX64FillP(text, head(bs), b)
      : xaBeLeafGmA64FillP(text, head(bs), b)
  ))) {
    return head(bs);
  } else {
    return xaBeLeafGmFirstFill(text, isa, tail(bs), b);
  }
}

/** Offset of the global text symbol named nm, or -1. */
export function xaBeLeafGmGoff(globals: unknown, nm: unknown): unknown {
  return xaBeLeafMdOff(globals, nm);
}

/**
 * Tier of export c-sym from the final code: 0 when no `xa_lf_fast_<c-sym>` body exists, 2 when its body binds the
 * bailout label, else 1.
 */
export function xaBeLeafGmTier(bodies: unknown, cSym: unknown, isa: unknown): unknown {
  const b = xaBeLeafGmBody(bodies, cSym);
  if ((b === null)) {
    return 0n;
  } else if (al_truthy(xaBeLeafMdHasLblP(tail(b), isa, xaBeLeafBailLbl(cSym)))) {
    return 2n;
  } else {
    return 1n;
  }
}

/** The `(c-sym . insts)` entry of bodies for c-sym, or nil. */
export function xaBeLeafGmBody(bodies: unknown, cSym: unknown): unknown {
  if ((bodies === null)) {
    return null;
  } else if (al_equal(head(head(bodies)), cSym)) {
    return head(bodies);
  } else {
    return xaBeLeafGmBody(tail(bodies), cSym);
  }
}

/**
 * One record `#(name tier c-off c-len fast-off fast-len slow-off slow-len)` for export c-sym, or nil when an extent
 * cannot be derived exactly (the gate then reports the missing record).
 */
export function xaBeLeafGmRecord(cSym: unknown, tier: unknown, defs: unknown, globals: unknown, text: unknown, isa: unknown): unknown {
  const tsz = al_len(text);
  const cOff = xaBeLeafGmGoff(globals, cSym);
  const fOff = ((tier > 0n) ? xaBeLeafMdOff(defs, xaBeLeafFastLbl(cSym)) : 0n);
  const sOff = ((tier > 0n) ? xaBeLeafMdOff(defs, xaBeLeafSlowLbl(cSym)) : 0n);
  if ((cOff < 0n)) {
    return null;
  } else if ((tier === 0n)) {
    const ce = xaBeLeafGmEnd(text, isa, cOff, xaBeLeafMdNext(defs, cOff, tsz));
    if ((ce <= cOff)) {
      return null;
    } else {
      return [cSym, 0n, cOff, al_wrap((ce - cOff)), 0n, 0n, 0n, 0n];
    }
  } else if (((fOff <= cOff) || (sOff <= fOff))) {
    return null;
  } else {
    const ce = xaBeLeafGmEnd(text, isa, cOff, fOff);
    const fe = xaBeLeafGmEnd(text, isa, fOff, sOff);
    const se = xaBeLeafGmEnd(text, isa, sOff, xaBeLeafMdNext(defs, sOff, tsz));
    if (((ce <= cOff) ||
      (fe <= fOff) ||
      (se <= sOff) ||
      (!(xaBeLeafMdNext(defs, cOff, tsz) === fOff)) ||
      (!(xaBeLeafMdNext(defs, fOff, tsz) === sOff)))) {
      return null;
    } else {
      return [cSym, tier, cOff, al_wrap((ce - cOff)), fOff, al_wrap((fe - fOff)), sOff, al_wrap((se - sOff))];
    }
  }
}

/** Records of every export of exps (nil records dropped), sorted by c_off. */
export function xaBeLeafGmRecords(exps: unknown, bodies: unknown, defs: unknown, globals: unknown, text: unknown, isa: unknown, acc: unknown): unknown {
  if ((exps === null)) {
    return xaBeLeafGmSort(acc);
  } else {
    const c = head(exps);
    const r = xaBeLeafGmRecord(c, xaBeLeafGmTier(bodies, c, isa), defs, globals, text, isa);
    return xaBeLeafGmRecords(tail(exps), bodies, defs, globals, text, isa, ((r === null) ? acc : cons(r, acc)));
  }
}

/** Insertion sort of records by c_off. */
export function xaBeLeafGmSort(rs: unknown): unknown {
  return xaBeLeafGmSortLoop(rs, null);
}

export function xaBeLeafGmSortLoop(rs: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return acc;
  } else {
    return xaBeLeafGmSortLoop(tail(rs), xaBeLeafGmIns(head(rs), acc, null));
  }
}

export function xaBeLeafGmIns(r: unknown, xs: unknown, pre: unknown): unknown {
  if ((xs === null)) {
    return xaRevPrepend(pre, [r]);
  } else if ((al_vec_ref(r, 2n) <= al_vec_ref(head(xs), 2n))) {
    return xaRevPrepend(pre, cons(r, xs));
  } else {
    return xaBeLeafGmIns(r, tail(xs), cons(head(xs), pre));
  }
}

/** Export C symbols of a lifecycle-carrying global list gdefs (the `--lib` lifecycle names of lib-pfx removed). */
export function xaBeLeafGmExports(gdefs: unknown, libP: unknown, libPfx: unknown): unknown {
  if ((!al_truthy(libP))) {
    return null;
  } else {
    return xaBeLeafGmMinus(gdefs, xaFfiLifecycleNames(libPfx), null);
  }
}

export function xaBeLeafGmMinus(xs: unknown, drop: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (al_truthy(xaBeLeafGmInP(head(xs), drop))) {
    return xaBeLeafGmMinus(tail(xs), drop, acc);
  } else {
    return xaBeLeafGmMinus(tail(xs), drop, cons(head(xs), acc));
  }
}

/** True when string x equals some element of xs. */
export function xaBeLeafGmInP(x: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(x, head(xs))) {
    return true;
  } else {
    return xaBeLeafGmInP(x, tail(xs));
  }
}

/** Encode records as the section payload: header, 40-byte records, string table (exact size, no padding). */
export function xaBeLeafGmEncode(recs: unknown): unknown {
  const __th_1 = xaBeLeafMdU(xaListLen(recs), 4n, xaBeLeafMdU(1n, 4n, xaBeLeafMdStr("ALNLEAF1", 0n, null)));
  const __th_2 = xaBeLeafGmEncRecs(recs, 0n, __th_1);
  const __th_3 = xaBeLeafGmEncStrs(recs, __th_2);
  return xaDwcBytes(__th_3);
}

export function xaBeLeafGmEncRecs(rs: unknown, noff: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return acc;
  } else {
    const r = head(rs);
    return xaBeLeafGmEncRecs(tail(rs), al_wrap((noff + al_wrap((al_len(al_vec_ref(r, 0n)) + 1n)))), (() => {
      const __th_1 = acc;
      const __th_2 = xaBeLeafMdU(noff, 4n, __th_1);
      const __th_3 = xaBeLeafMdU(al_vec_ref(r, 1n), 4n, __th_2);
      const __th_4 = xaBeLeafMdU(1n, 4n, __th_3);
      const __th_5 = xaBeLeafMdU(0n, 4n, __th_4);
      const __th_6 = xaBeLeafMdU(al_vec_ref(r, 2n), 4n, __th_5);
      const __th_7 = xaBeLeafMdU(al_vec_ref(r, 3n), 4n, __th_6);
      const __th_8 = xaBeLeafMdU(al_vec_ref(r, 4n), 4n, __th_7);
      const __th_9 = xaBeLeafMdU(al_vec_ref(r, 5n), 4n, __th_8);
      const __th_10 = xaBeLeafMdU(al_vec_ref(r, 6n), 4n, __th_9);
      return xaBeLeafMdU(al_vec_ref(r, 7n), 4n, __th_10);
    })());
  }
}

export function xaBeLeafGmEncStrs(rs: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return acc;
  } else {
    return xaBeLeafGmEncStrs(tail(rs), cons(0n, xaBeLeafMdStr(al_vec_ref(head(rs), 0n), 0n, acc)));
  }
}

/** NUL-terminated string of s at p (stopping at lim), or nil when unterminated. */
export function xaBeLeafGmCstr(s: unknown, p: unknown, lim: unknown): unknown {
  const e = xaBeLeafGmNul(s, p, lim);
  if ((e < 0n)) {
    return null;
  } else {
    return al_sub(s, p, e);
  }
}

export function xaBeLeafGmNul(s: unknown, p: unknown, lim: unknown): unknown {
  if ((p >= lim)) {
    return -1n;
  } else if ((al_at(s, p) === 0n)) {
    return p;
  } else {
    return xaBeLeafGmNul(s, al_wrap((p + 1n)), lim);
  }
}

/**
 * Decode a section payload into records `#(name tier sec c-off c-len fast-off fast-len slow-off slow-len)`, or nil
 * when the shape is malformed: magic, version 1, exact size `16 + 40n + strtab` (the string table ends with NUL),
 * in-range unique names, sorted disjoint in-record ranges, the tier and zero-field rules, text_sec_idx 1, reserved 0.
 */
export function xaBeLeafGmDecode(s: unknown): unknown {
  if (((!stringp(s)) ||
    (al_len(s) < 16n) ||
    (!(al_equal(al_sub(s, 0n, 8n), "ALNLEAF1"))) ||
    (!(xaBeLeafMdRd(s, 8n, 4n) === 1n)))) {
    return null;
  } else {
    const n = xaBeLeafMdRd(s, 12n, 4n);
    const sb = al_wrap((16n + al_wrap((40n * n))));
    const sz = al_len(s);
    if (((sb > sz) ||
      ((n > 0n) && ((sb === sz) || (!(al_at(s, al_wrap((sz - 1n))) === 0n)))) ||
      ((n === 0n) && (!(sb === sz))))) {
      return null;
    } else {
      const rs = xaBeLeafGmDecRecs(s, 16n, n, sb, sz, null);
      if (((!(al_eq(rs, sym("bad")))) && al_truthy(xaBeLeafGmShapeOkP(rs, -1n, null)))) {
        return rs;
      } else {
        return null;
      }
    }
  }
}

export function xaBeLeafGmDecRecs(s: unknown, p: unknown, k: unknown, sb: unknown, sz: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return reverse(acc);
  } else {
    const no = xaBeLeafGmF(s, p, 0n);
    const nm = ((al_wrap((sb + no)) < sz) ? xaBeLeafGmCstr(s, al_wrap((sb + no)), sz) : null);
    if (((nm === null) ||
      (al_len(nm) === 0n) ||
      (!(xaBeLeafGmF(s, p, 2n) === 1n)) ||
      (!(xaBeLeafGmF(s, p, 3n) === 0n)))) {
      return sym("bad");
    } else {
      return xaBeLeafGmDecRecs(s, al_wrap((p + 40n)), al_wrap((k - 1n)), sb, sz, cons(
        [
          nm,
          xaBeLeafGmF(s, p, 1n),
          1n,
          xaBeLeafGmF(s, p, 4n),
          xaBeLeafGmF(s, p, 5n),
          xaBeLeafGmF(s, p, 6n),
          xaBeLeafGmF(s, p, 7n),
          xaBeLeafGmF(s, p, 8n),
          xaBeLeafGmF(s, p, 9n)
        ],
        acc
      ));
    }
  }
}

/** Field i (u32) of the 40-byte record at p. */
export function xaBeLeafGmF(s: unknown, p: unknown, i: unknown): unknown {
  return xaBeLeafMdRd(s, al_wrap((p + al_wrap((4n * i)))), 4n);
}

/**
 * True when decoded records rs obey the tier / zero-field rules, are sorted with disjoint in-record ranges, and have
 * unique names (prev-end the end of the previous record's last range, names the names seen).
 */
export function xaBeLeafGmShapeOkP(rs: unknown, prevEnd: unknown, names: unknown): unknown {
  if ((rs === null)) {
    return true;
  } else {
    const r = head(rs);
    const tier = al_vec_ref(r, 1n);
    const c0 = al_vec_ref(r, 3n);
    const cl = al_vec_ref(r, 4n);
    const f0 = al_vec_ref(r, 5n);
    const fl = al_vec_ref(r, 6n);
    const s0 = al_vec_ref(r, 7n);
    const sl = al_vec_ref(r, 8n);
    const ok = ((tier === 0n) ? (
      al_bool((cl > 0n)) &&
      (
        al_bool((f0 === 0n)) &&
        (al_bool((fl === 0n)) && (al_bool((s0 === 0n)) && al_bool((sl === 0n))))
      )
    ) : (((tier === 1n) || (tier === 2n)) ? (
      al_bool((cl > 0n)) &&
      (
        al_bool((fl > 0n)) &&
        (
          al_bool((sl > 0n)) &&
          (al_bool((al_wrap((c0 + cl)) <= f0)) && al_bool((al_wrap((f0 + fl)) <= s0)))
        )
      )
    ) : null));
    const end = ((tier === 0n) ? al_wrap((c0 + cl)) : al_wrap((s0 + sl)));
    return (
      al_truthy(ok)
        ? (
          (c0 >= prevEnd)
            ? (
              (!(al_truthy(xaBeLeafGmInP(al_vec_ref(r, 0n), names))))
                ? xaBeLeafGmShapeOkP(tail(rs), end, cons(al_vec_ref(r, 0n), names))
                : null
            )
            : null
        )
        : null
    );
  }
}

/**
 * Gate payload of a final bundle: one record per export of exps, or nil when exps is empty (non-`--lib` objects and
 * libraries without `export-c` stay byte-identical).
 */
export function xaBeLeafGmPayload(bundle: unknown, code: unknown, isa: unknown, exps: unknown): unknown {
  if ((exps === null)) {
    return null;
  } else {
    const locals = xaObjBLocals(bundle);
    const globals = xaObjBGlobals(bundle);
    const text = xaObjElfPayloadStr(xaObjBText(bundle));
    const bodies = xaBeLeafMdBodies(code, isa, null);
    return xaBeLeafGmEncode(xaBeLeafGmRecords(exps, bodies, xaAppendFast(locals, globals), globals, text, isa, null));
  }
}

/** The per-PC unwind descriptor bytes of a bundle (field 17, consumed only by the `-g` post-passes), or nil. */
export function xaObjBLeafUnw(b: unknown): unknown {
  if ((xaListLen(b) > 17n)) {
    const m = nth(17n, b);
    if ((stringp(m) && (al_len(m) > 0n))) {
      return m;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Bundle b padded with nils to at least 18 fields, with field 16 set to gate and field 17 to unw. */
export function xaBeLeafGmSet(b: unknown, gate: unknown, unw: unknown): unknown {
  const n = xaListLen(b);
  return xaBeLeafMdSetNth(
    xaBeLeafMdSetNth(
      ((n < 18n) ? xaAppendFast(b, xaBeLeafGmNils(al_wrap((18n - n)), null)) : b),
      16n,
      gate,
      0n,
      null
    ),
    17n,
    unw,
    0n,
    null
  );
}

export function xaBeLeafGmNils(k: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return acc;
  } else {
    return xaBeLeafGmNils(al_wrap((k - 1n)), cons(null, acc));
  }
}

/**
 * Target descriptor td with the twin mode of opts (`"leaf-twin"`: 'elf or 'manifest) recorded in slot 9 (slot 8,
 * the `-g` description, padded with nil when absent); td unchanged without the flag. Apple targets only.
 */
export function xaObjLeafTwinTd(td: unknown, opts: unknown): unknown {
  const m = (opts.get("leaf-twin") ?? null);
  const k = (al_truthy((opts.get("leaf-test-short-catch") ?? null)) ? [sym("short-catch")] : null);
  if (((m === null) && (k === null))) {
    return td;
  } else if (((!(m === null)) && (!al_truthy(xaTgtAppleP(td))))) {
    throw new Error("--leaf-twin-elf / --leaf-twin-manifest require an Apple Mach-O target");
  } else if ((xaListLen(td) >= 9n)) {
    return xaAppendFast(td, cons(m, k));
  } else {
    return xaAppendFast(td, cons(null, cons(m, k)));
  }
}

/**
 * True when descriptor td carries the harness-only Test #12 knob (slot 10, set only by `xa-be-leaf-st-obj-cli-short-catch`,
 * never by a CLI flag) that leaves the AArch64 `--lib` general trampoline's catch-depth check as the short
 * `(bcond "cs" "rt_err_catch_depth")` for the re-emitted two-export Apple negative control (Sections 3.6, 5.2).
 */
export function xaObjLeafShortCatchP(td: unknown): unknown {
  return (pairp(td) && (al_bool((xaListLen(td) > 10n)) && al_eq(nth(10n, td), sym("short-catch"))));
}

/** Twin mode of a target descriptor ('elf, 'manifest, or nil). */
export function xaObjLeafTwinMode(td: unknown): unknown {
  if ((pairp(td) && (xaListLen(td) > 9n))) {
    return nth(9n, td);
  } else {
    return null;
  }
}

/** The Apple object bytes of pruned bundle pb: the Mach-O object, or in twin mode the ELF twin or the manifest text. */
export function xaObjLeafAppleEmit(pb: unknown, td: unknown): unknown {
  const m = xaObjLeafTwinMode(td);
  if (al_eq(m, sym("elf"))) {
    return xaObjElfEmit(pb);
  } else if (al_eq(m, sym("manifest"))) {
    return xaObjLeafManifest(pb);
  } else {
    return xaObjMachoEmit(pb);
  }
}

/** True when b is a twin output (ELF bytes or manifest text), which the Mach-O `-g` post-pass leaves unchanged. */
export function xaObjLeafTwinBytesP(b: unknown): unknown {
  return (
    stringp(b) &&
    (
      al_bool((al_len(b) >= 4n)) &&
      (
        al_equal(al_sub(b, 0n, 4n), xaDwcBytes([70n, 76n, 69n, 127n])) ||
        al_equal(al_sub(b, 0n, 4n), "(ali")
      )
    )
  );
}

/**
 * Manifest text of bundle b: `(alien-leaf-manifest 1 (locals ...) (globals ...) (exts ...) (trelocs ...))`, each
 * symbol `("name" sec off kind)` and each relocation `(off kind skind "name" addend)`.
 */
export function xaObjLeafManifest(b: unknown): unknown {
  return bytesConcat(
    [
      "(alien-leaf-manifest 1\n (locals",
      xaObjLeafMfSyms(xaObjBLocals(b), null),
      ")\n (globals",
      xaObjLeafMfSyms(xaObjBGlobals(b), null),
      ")\n (exts",
      xaObjLeafMfStrs(xaObjBExts(b), null),
      ")\n (trelocs",
      xaObjLeafMfRels(xaObjBTrelocs(b), null),
      "))\n"
    ]
  );
}

export function xaObjLeafMfQ(s: unknown): unknown {
  return ("\"" + al_str(s) + "\"");
}

export function xaObjLeafMfSyms(ss: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const s = head(ss);
    return xaObjLeafMfSyms(tail(ss), cons(
      ("\n  (" + xaObjLeafMfQ(xaObjSymName(s)) + " " + al_str(xaObjSymSec(s)) + " " + al_str(xaObjSymOff(s)) + " " + (() => {
        const k = xaObjSymKind(s);
        if ((k === null)) {
          return "none";
        } else {
          return al_str(k);
        }
      })() + ")"),
      acc
    ));
  }
}

export function xaObjLeafMfStrs(ss: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xaObjLeafMfStrs(tail(ss), cons((" " + xaObjLeafMfQ(head(ss))), acc));
  }
}

export function xaObjLeafMfRels(rs: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const r = head(rs);
    return xaObjLeafMfRels(tail(rs), cons(
      ("\n  (" + al_str(xaObjTrOff(r)) + " " + al_str(xaObjTrKind(r)) + " " + al_str(xaObjTrSkind(r)) + " " + xaObjLeafMfQ(xaObjLblName(xaObjTrSname(r))) + " " + al_str(xaObjTrAddend(r)) + ")"),
      acc
    ));
  }
}

