// [Alien pure view (ts) | 213 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }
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

/** Matches an `i8` load index as unit-stride `(cons 'zero nil)` or offset `(cons 'tag off)` / `(cons 'raw off)`. */
export function xaAirOptLvU8IdxOff(idx: unknown, lp: unknown, iv: unknown, fx: unknown): unknown {
  const pn = al_vec_ref(iv, 1n);
  const pval = al_vec_ref(iv, 2n);
  const op = xaAirOptLoopDefOp(idx, fx);
  const args = xaAirOptLoopDefArgs(idx, fx);
  if (al_truthy(xaAirOptLoopUP(idx, pn, pval, fx))) {
    return cons(sym("zero"), null);
  } else if ((al_truthy(pval) &&
    al_equal(op, "l.sar") &&
    (xaListLen(args) === 2n) &&
    al_equal(xaAirOptLoopImm(nth(1n, args)), 3n) &&
    al_equal(xaAirOptLoopDefOp(nth(0n, args), fx), "l.add"))) {
    const aa = xaAirOptLoopDefArgs(nth(0n, args), fx);
    if ((al_truthy(xaAirOptLoopXP(nth(0n, aa), pn, true, fx)) &&
      al_truthy(xaAirOptLoopInvI64P(nth(1n, aa), lp, fx)))) {
      return cons(sym("tag"), nth(1n, aa));
    } else if ((al_truthy(xaAirOptLoopXP(nth(1n, aa), pn, true, fx)) &&
      al_truthy(xaAirOptLoopInvI64P(nth(0n, aa), lp, fx)))) {
      return cons(sym("tag"), nth(0n, aa));
    } else {
      return null;
    }
  } else if ((al_equal(op, "l.add") && (xaListLen(args) === 2n))) {
    if ((al_truthy(xaAirOptLoopUP(nth(0n, args), pn, pval, fx)) &&
      al_truthy(xaAirOptLoopInvI64P(nth(1n, args), lp, fx)))) {
      return cons(sym("raw"), nth(1n, args));
    } else if ((al_truthy(xaAirOptLoopUP(nth(1n, args), pn, pval, fx)) &&
      al_truthy(xaAirOptLoopInvI64P(nth(0n, args), lp, fx)))) {
      return cons(sym("raw"), nth(0n, args));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Matches `(l.loadx (type i8) base idx 1 11)` from invariant `u8-vec` with unit-stride or offset index. */
export function xaAirOptLvU8LoadxOff(a: unknown, lp: unknown, iv: unknown, fx: unknown): unknown {
  const ins = (al_truthy(xaAirOptLicmVarP(a)) ? xaAirOptLoopDef(nth(1n, a), fx) : null);
  const args = (
    ((!(ins === null)) && al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.loadx"))
      ? xaAirInstArgs(ins)
      : null
  );
  const io = (
    ((xaListLen(args) === 5n) &&
      pairp(nth(0n, args)) &&
      al_eq(head(nth(0n, args)), sym("imm-type")) &&
      al_equal(al_str(nth(1n, nth(0n, args))), "i8") &&
      al_equal(xaAirOptLoopImm(nth(3n, args)), 1n) &&
      al_equal(xaAirOptLoopImm(nth(4n, args)), 11n) &&
      al_truthy(xaAirOptLicmVarP(nth(1n, args))) &&
      al_truthy(xaAirOptLoopKindP(xaAirOptLicmFactsOf(nth(1n, nth(1n, args)), al_vec_ref(fx, 2n)), "u8-vec")) &&
      al_truthy(xaAirOptLoopInvP(nth(1n, args), lp, fx)))
      ? xaAirOptLvU8IdxOff(nth(2n, args), lp, iv, fx)
      : null
  );
  if ((io === null)) {
    return null;
  } else {
    return cons(nth(1n, args), io);
  }
}

/** Matches `(l.zext i64 ld)` (untagged) or `(l.shl (l.zext i64 ld) 3)` (tagged) over `u8-vec`: `(base . off)` or nil. */
export function xaAirOptLvU8ZextOff(a: unknown, tagP: unknown, lp: unknown, iv: unknown, fx: unknown): unknown {
  const op = xaAirOptLoopDefOp(a, fx);
  const args = xaAirOptLoopDefArgs(a, fx);
  const z = ((!al_truthy(tagP)) ? a : ((al_equal(op, "l.shl") &&
    (xaListLen(args) === 2n) &&
    al_equal(xaAirOptLoopImm(nth(1n, args)), 3n)) ? nth(0n, args) : null));
  const za = (
    ((!(z === null)) && al_equal(xaAirOptLoopDefOp(z, fx), "l.zext"))
      ? xaAirOptLoopDefArgs(z, fx)
      : null
  );
  if ((pairp(za) && (xaListLen(za) === 2n))) {
    return xaAirOptLvU8LoadxOff(nth(1n, za), lp, iv, fx);
  } else {
    return null;
  }
}

/** Matches a signed byte `s8` or masked u7 (`b & m`, `0 <= m <= 127`) `u8-vec` operand: `(list kind base off mask)`. */
export function xaAirOptLvS8Term(a: unknown, tagP: unknown, lp: unknown, iv: unknown, fx: unknown): unknown {
  const op = xaAirOptLoopDefOp(a, fx);
  const args = xaAirOptLoopDefArgs(a, fx);
  const bias = (al_truthy(tagP) ? 1024n : 128n);
  const a0 = (pairp(args) ? nth(0n, args) : null);
  const a1 = ((xaListLen(args) >= 2n) ? nth(1n, args) : null);
  const k1 = ((a1 === null) ? null : xaAirOptLoopImm(a1));
  if (((!al_truthy(tagP)) && al_equal(op, "l.sar") && al_equal(k1, 3n))) {
    return xaAirOptLvS8Term(a0, true, lp, iv, fx);
  } else if ((al_truthy(tagP) && al_equal(op, "l.shl") && al_equal(k1, 3n))) {
    return xaAirOptLvS8Term(a0, null, lp, iv, fx);
  } else if ((al_equal(op, "l.sub") && al_equal(k1, bias) && al_equal(xaAirOptLoopDefOp(a0, fx), "l.xor"))) {
    const xa = xaAirOptLoopDefArgs(a0, fx);
    const y = (al_equal(xaAirOptLoopImm(nth(1n, xa)), bias) ? nth(0n, xa) : (al_equal(xaAirOptLoopImm(nth(0n, xa)), bias) ? nth(1n, xa) : null));
    const ld = ((y === null) ? null : xaAirOptLvU8ZextOff(y, tagP, lp, iv, fx));
    if ((ld === null)) {
      return null;
    } else {
      return [sym("s8"), head(ld), tail(ld), null];
    }
  } else if (((!al_truthy(tagP)) && al_equal(op, "l.sext") && (xaListLen(args) === 2n))) {
    const ld = xaAirOptLvU8LoadxOff(a1, lp, iv, fx);
    if ((ld === null)) {
      return null;
    } else {
      return [sym("s8"), head(ld), tail(ld), null];
    }
  } else if (((!al_truthy(tagP)) &&
    al_equal(op, "l.sar") &&
    al_equal(k1, 56n) &&
    al_equal(xaAirOptLoopDefOp(a0, fx), "l.shl") &&
    al_equal(xaAirOptLoopImm(nth(1n, xaAirOptLoopDefArgs(a0, fx))), 56n))) {
    const ld = xaAirOptLvU8ZextOff(nth(0n, xaAirOptLoopDefArgs(a0, fx)), null, lp, iv, fx);
    if ((ld === null)) {
      return null;
    } else {
      return [sym("s8"), head(ld), tail(ld), null];
    }
  } else if ((al_equal(op, "l.and") && (xaListLen(args) === 2n))) {
    const k = (numberp(k1) ? k1 : xaAirOptLoopImm(a0));
    const y = (numberp(k1) ? a0 : a1);
    const m = ((!numberp(k)) ? -1n : (al_truthy(tagP) ? (((k & 7n) === 0n) ? (k >> 3n) : -1n) : k));
    const ld = (((m >= 0n) && (m <= 127n)) ? xaAirOptLvU8ZextOff(y, tagP, lp, iv, fx) : null);
    if ((ld === null)) {
      return null;
    } else {
      return [sym("mask"), head(ld), tail(ld), m];
    }
  } else {
    return null;
  }
}

/** Matches `l.mul` operands `ma` of a Family-4 dot loop as signed-byte / masked-u7 `v.sdot` terms. */
export function xaAirOptLvMatchU8Mul(ma: unknown, k: unknown, aval: unknown, lp: unknown, iv: unknown, fx: unknown): unknown {
  const s0 = xaAirOptLvS8Term(nth(0n, ma), null, lp, iv, fx);
  const s1 = ((s0 === null) ? null : xaAirOptLvS8Term(nth(1n, ma), aval, lp, iv, fx));
  const t0 = (
    (al_truthy(aval) && ((s0 === null) || (s1 === null)))
      ? xaAirOptLvS8Term(nth(0n, ma), true, lp, iv, fx)
      : null
  );
  const t1 = ((t0 === null) ? null : xaAirOptLvS8Term(nth(1n, ma), null, lp, iv, fx));
  if (((!(s0 === null)) && (!(s1 === null)))) {
    return [sym("u8sdot"), s0, s1, k, aval];
  } else if (((!(t0 === null)) && (!(t1 === null)))) {
    return [sym("u8sdot"), t0, t1, k, aval];
  } else {
    return null;
  }
}

/** Emits overflow-free sum `(mo + hi)` and `(mo + lo)` bounds checks for an offset-indexed `u8-vec` term. */
export function xaAirOptLvU8ChkOff(mb: unknown, os: unknown, pr: unknown, b0: unknown, lm1: unknown, iv: unknown, lp: unknown, fx: unknown, am: unknown, ms: unknown): unknown {
  const mo = xaAirOptLoopMat(tail(os), lp, fx, am, ms, 0n);
  if ((mo === null)) {
    return null;
  } else {
    const tagP = al_eq(head(os), sym("tag"));
    const u0 = (
      ((!al_truthy(tagP)) && al_truthy(al_vec_ref(iv, 2n)))
        ? xaAirOptLoopEmit(tail(mo), "lv_u0", "i64", "l.sar", [b0, [sym("imm-i"), 3n]], fx)
        : cons(b0, tail(mo))
    );
    const loR = xaAirOptLoopEmit2(tail(u0), "lv_ol", "i64", "lv_ov0", "b1", "l.add.ovf", [head(mo), head(u0)], fx);
    const hiR = xaAirOptLoopEmit2(
      nth(2n, loR),
      "lv_oh",
      "i64",
      "lv_ov1",
      "b1",
      "l.add.ovf",
      [head(mo), (al_truthy(tagP) ? lm1 : al_vec_ref(pr, 3n))],
      fx
    );
    const z0 = xaAirOptLoopEmit(
      nth(2n, hiR),
      "lv_z0",
      "i64",
      "l.zext",
      [[sym("imm-type"), "i64"], nth(1n, loR)],
      fx
    );
    const z1 = xaAirOptLoopEmit(tail(z0), "lv_z1", "i64", "l.zext", [[sym("imm-type"), "i64"], nth(1n, hiR)], fx);
    const zo = xaAirOptLoopEmit(tail(z1), "lv_zo", "i64", "l.or", [head(z0), head(z1)], fx);
    const cOv = xaAirOptLoopEmit(tail(zo), "lv_no", "b1", "l.eq", [head(zo), [sym("imm-i"), 0n]], fx);
    const ilo = (
      al_truthy(tagP)
        ? xaAirOptLoopEmit(tail(cOv), "lv_il", "i64", "l.sar", [nth(0n, loR), [sym("imm-i"), 3n]], fx)
        : cons(nth(0n, loR), tail(cOv))
    );
    const ihi = (
      al_truthy(tagP)
        ? xaAirOptLoopEmit(tail(ilo), "lv_ih", "i64", "l.sar", [nth(0n, hiR), [sym("imm-i"), 3n]], fx)
        : cons(nth(0n, hiR), tail(ilo))
    );
    const cGe = xaAirOptLoopEmit(tail(ihi), "lv_ge", "b1", "l.ge", [head(ilo), [sym("imm-i"), 0n]], fx);
    const cLt = xaAirOptLvChkLen(mb, 3n, head(ihi), tail(cGe), fx);
    const ob = (
      al_truthy(tagP)
        ? xaAirOptLoopEmit(tail(cLt), "lv_ou", "i64", "l.sar", [head(mo), [sym("imm-i"), 3n]], fx)
        : cons(head(mo), tail(cLt))
    );
    const boff = xaAirOptLoopEmit(tail(ob), "lv_bo", "i64", "l.add", [head(ob), [sym("imm-i"), 11n]], fx);
    const cs0 = [head(cOv), head(cGe), head(cLt)];
    if (al_truthy(tagP)) {
      const al = xaAirOptLoopEmit(tail(boff), "lv_oa", "i64", "l.and", [head(mo), [sym("imm-i"), 7n]], fx);
      const cAl = xaAirOptLoopEmit(tail(al), "lv_oc", "b1", "l.eq", [head(al), [sym("imm-i"), 0n]], fx);
      return [head(boff), cons(head(cAl), cs0), tail(cAl)];
    } else {
      return [head(boff), cs0, tail(boff)];
    }
  }
}

/** Materializes base, preheader bounds/overflow guards, byte offset and optional mask broadcast for one `v.sdot` term. */
export function xaAirOptLvU8ChkTerm(term: unknown, pr: unknown, b0: unknown, lm1: unknown, iv: unknown, lp: unknown, fx: unknown, am: unknown, ms: unknown): unknown {
  const mb = xaAirOptLoopMat(nth(1n, term), lp, fx, am, ms, 0n);
  const os = nth(2n, term);
  const vbty = [sym("vec"), "i8", 16n];
  const prep = ((mb === null) ? null : (al_eq(head(os), sym("zero")) ? (() => {
    const cl = xaAirOptLvChkLen(head(mb), 3n, al_vec_ref(pr, 3n), tail(mb), fx);
    return [null, [head(cl)], tail(cl)];
  })() : xaAirOptLvU8ChkOff(head(mb), os, pr, b0, lm1, iv, lp, fx, am, tail(mb))));
  if ((prep === null)) {
    return null;
  } else if (al_eq(head(term), sym("mask"))) {
    const vm = xaAirOptLoopEmit(
      nth(2n, prep),
      "lv_vm",
      vbty,
      "v.broadcast",
      [[sym("imm-type"), vbty], [sym("imm-i"), nth(3n, term)]],
      fx
    );
    return [head(mb), nth(0n, prep), head(vm), nth(1n, prep), tail(vm)];
  } else {
    return [head(mb), nth(0n, prep), null, nth(1n, prep), nth(2n, prep)];
  }
}

/** Checks `b0 >= 0`, `(b0 & 7) == 0`, and `tc <= max_tc`, then builds the 16-wide `v.sdot` loop: `(fn . vhdr)` or nil. */
export function xaAirOptLvEmitU8Sdot(fn: unknown, fx: unknown, lp: unknown, iv: unknown, spec: unknown): unknown {
  const dk = xaAirOptLoopDisp(lp, fx, new Map());
  const am = al_vec_ref(dk, 2n);
  const pr = xaAirOptLvPreRange(lp, iv, fx, dk, 16n);
  const b0 = ((pr === null) ? null : xaAirOptLoopB0(iv, dk, al_vec_ref(pr, 4n), fx));
  const lm1 = (
    (b0 === null)
      ? null
      : xaAirOptLoopEmit(tail(b0), "lv_lm", "i64", "l.sub", [al_vec_ref(pr, 2n), [sym("imm-i"), 1n]], fx)
  );
  const tc = (
    (lm1 === null)
      ? null
      : xaAirOptLoopEmit(tail(lm1), "lv_tc", "i64", "l.sub", [al_vec_ref(pr, 2n), head(b0)], fx)
  );
  const cTc = (
    (tc === null)
      ? null
      : xaAirOptLoopEmit(
        tail(tc),
        "lv_cm",
        "b1",
        "l.le",
        [head(tc), [sym("imm-i"), (al_truthy(al_vec_ref(iv, 2n)) ? 4194176n : 524272n)]],
        fx
      )
  );
  const cAl = ((cTc === null) ? null : (al_truthy(al_vec_ref(iv, 2n)) ? (() => {
    const ba = xaAirOptLoopEmit(tail(cTc), "lv_ba", "i64", "l.and", [head(b0), [sym("imm-i"), 7n]], fx);
    return xaAirOptLoopEmit(tail(ba), "lv_bc", "b1", "l.eq", [head(ba), [sym("imm-i"), 0n]], fx);
  })() : cons(null, tail(cTc))));
  const ta = (
    (cAl === null)
      ? null
      : xaAirOptLvU8ChkTerm(al_vec_ref(spec, 1n), pr, head(b0), head(lm1), iv, lp, fx, am, tail(cAl))
  );
  const tb = (
    (ta === null)
      ? null
      : xaAirOptLvU8ChkTerm(al_vec_ref(spec, 2n), pr, head(b0), head(lm1), iv, lp, fx, am, nth(4n, ta))
  );
  if ((tb === null)) {
    return null;
  } else {
    const vty = [sym("vec"), "i32", 4n];
    const vz = xaAirOptLoopEmit(
      nth(4n, tb),
      "lv_vz",
      vty,
      "v.broadcast",
      [[sym("imm-type"), vty], [sym("imm-i"), 0n]],
      fx
    );
    const cs0 = append(nth(3n, ta), append(nth(3n, tb), cons(head(cTc), al_vec_ref(pr, 0n))));
    const all = xaAirOptLoopAll(((head(cAl) === null) ? cs0 : cons(head(cAl), cs0)), tail(vz), fx);
    const tk0 = al_vec_ref(tail(all), 1n);
    const vbNm = xaAirOptLoopFreshBlk(al_vec_ref(lp, 5n), "_vb", 0n, al_vec_ref(fx, 1n), tk0);
    const veNm = xaAirOptLoopFreshBlk(al_vec_ref(lp, 5n), "_ve", 0n, al_vec_ref(fx, 1n), mapPut(tk0, vbNm, true));
    const tk1 = mapPut(mapPut(tk0, vbNm, true), veNm, true);
    const vaN = xaAirOptLicmFresh("lv_va", "_", 0n, al_vec_ref(fx, 2n), tk1);
    const vh = xaAirOptLvMkVhdr(lp, iv, fx, al_vec_ref(pr, 1n), [[vaN, vty]], vbNm, veNm, mapPut(tk1, vaN, true));
    const vbody = xaAirOptLvU8SdotBody(vbNm, nth(1n, vh), nth(2n, vh), nth(3n, vh), nth(4n, vh), ta, tb, iv, fx, nth(5n, vh));
    const dps = xaAirOptLoopParamVars(al_vec_ref(dk, 1n), null);
    const dterm = xaAirMkTerm(
      "br",
      [
        head(all),
        [sym("blk-ref"), nth(1n, vh), append(dps, [head(vz)])],
        [sym("blk-ref"), al_vec_ref(lp, 5n), dps]
      ],
      null,
      null
    );
    return cons(
      xaAirOptLoopAssemble(
        fn,
        fx,
        lp,
        new Map(),
        [
          xaAirOptLoopDispBlk(dk, tail(all), dterm),
          nth(0n, vh),
          head(vbody),
          xaAirOptLvU8SdotExit(veNm, lp, spec, fx, tail(vbody))
        ],
        al_vec_ref(dk, 0n)
      ),
      nth(1n, vh)
    );
  }
}

/** Builds the 16-wide `v.sdot` loop body block: returns `(blk . taken)`. */
export function xaAirOptLvU8SdotBody(vbNm: unknown, vhNm: unknown, hvars: unknown, evars: unknown, xv: unknown, ta: unknown, tb: unknown, iv: unknown, fx: unknown, taken: unknown): unknown {
  const vbty = [sym("vec"), "i8", 16n];
  const vty = [sym("vec"), "i32", 4n];
  const ms0 = xaAirOptLoopMs(taken);
  const u = (
    al_truthy(al_vec_ref(iv, 2n))
      ? xaAirOptLoopEmit(ms0, "lv_vu", "i64", "l.sar", [xv, [sym("imm-i"), 3n]], fx)
      : cons(xv, ms0)
  );
  const oa = xaAirOptLoopEmit(
    tail(u),
    "lv_oa",
    "i64",
    "l.add",
    [head(u), ((nth(1n, ta) === null) ? [sym("imm-i"), 11n] : nth(1n, ta))],
    fx
  );
  const ob = (
    ((nth(1n, ta) === null) && (nth(1n, tb) === null))
      ? oa
      : xaAirOptLoopEmit(
        tail(oa),
        "lv_ob",
        "i64",
        "l.add",
        [head(u), ((nth(1n, tb) === null) ? [sym("imm-i"), 11n] : nth(1n, tb))],
        fx
      )
  );
  const la0 = xaAirOptLoopEmit(
    tail(ob),
    "lv_la",
    vbty,
    "v.load",
    [[sym("imm-type"), vbty], nth(0n, ta), head(oa)],
    fx
  );
  const la = (
    (nth(2n, ta) === null)
      ? la0
      : xaAirOptLoopEmit(tail(la0), "lv_ma", vbty, "v.and", [head(la0), nth(2n, ta)], fx)
  );
  const lb0 = xaAirOptLoopEmit(
    tail(la),
    "lv_lb",
    vbty,
    "v.load",
    [[sym("imm-type"), vbty], nth(0n, tb), head(ob)],
    fx
  );
  const lb = (
    (nth(2n, tb) === null)
      ? lb0
      : xaAirOptLoopEmit(tail(lb0), "lv_mb", vbty, "v.and", [head(lb0), nth(2n, tb)], fx)
  );
  const va2 = xaAirOptLoopEmit(tail(lb), "lv_vd", vty, "v.sdot", [nth(0n, evars), head(la), head(lb)], fx);
  const in_ = xaAirOptLvStepIv(xv, iv, 16n, tail(va2), fx);
  const blk = xaAirMkBlk(
    -1n,
    vbNm,
    null,
    xaAirListToVec(reverse(al_vec_ref(tail(in_), 0n))),
    xaAirOptLoopJump(
      [
        sym("blk-ref"),
        vhNm,
        append(xaAirOptLvSetNth(hvars, al_vec_ref(iv, 0n), head(in_), 0n, null), [head(va2)])
      ]
    ),
    null
  );
  return cons(blk, al_vec_ref(tail(in_), 1n));
}

/** Builds the `v.sdot` horizontal reduction exit block jumping to the scalar remainder loop. */
export function xaAirOptLvU8SdotExit(veNm: unknown, lp: unknown, spec: unknown, fx: unknown, taken: unknown): unknown {
  const vty = [sym("vec"), "i32", 4n];
  const hps = xaAirBlkParams(al_vec_ref(al_vec_ref(fx, 0n), al_vec_ref(lp, 0n)));
  const r = xaAirOptLoopNameVals(hps, fx, new Map(), taken);
  const eps0 = xaAirOptLoopRenParams(hps, head(r), null);
  const hvs = xaAirOptLoopParamVars(eps0, null);
  const vaN = xaAirOptLicmFresh("lv_ea", "_", 0n, al_vec_ref(fx, 2n), tail(r));
  const sm = xaAirOptLvRed4I32([sym("var"), vaN], "l.add", xaAirOptLoopMs(mapPut(tail(r), vaN, true)), fx);
  const aidx = al_vec_ref(spec, 3n);
  const comb = xaAirOptLvAddAcc(head(sm), nth(aidx, hvs), al_vec_ref(spec, 4n), tail(sm), fx);
  return xaAirMkBlk(
    -1n,
    veNm,
    append(eps0, [[vaN, vty]]),
    xaAirListToVec(reverse(al_vec_ref(tail(comb), 0n))),
    xaAirOptLoopJump([sym("blk-ref"), al_vec_ref(lp, 5n), xaAirOptLvSetNth(hvs, aidx, head(comb), 0n, null)]),
    null
  );
}

/** True when `op` with `attrs` is a plain non-safepoint memory store that cannot allocate, move objects, or run GC. */
export function xaAirOptGvnStoreOnlyP(op: unknown, attrs: unknown): unknown {
  return (
    al_bool((!al_truthy(xaAirOptGvnSpecialAttrsP(attrs)))) &&
    (al_equal(op, "l.store") || (al_equal(op, "l.storex") || al_equal(op, "v.store")))
  );
}

/** True when GVN key `k` remains valid across a plain non-safepoint store. */
// local
function xaAirOptGvnStoreKeepP(k: unknown, valtbl: unknown): unknown {
  if ((!al_truthy(xaAirOptGvnKeyMemP(k)))) {
    return true;
  } else if (((al_len(k) > 17n) && al_truthy(stringEqAt(k, 0n, "l.load:var:6:i64:")))) {
    return xaAirOptLicmStrKindP(xaAirVValFacts(al_sub(k, 17n, al_len(k)), valtbl));
  } else if (((al_len(k) > 17n) && al_truthy(stringEqAt(k, 0n, "l.load:var:3:i64:")))) {
    return xaAirOptLicmPvecKindP(xaAirVValFacts(al_sub(k, 17n, al_len(k)), valtbl));
  } else {
    return null;
  }
}

/** True when every key of `ks` survives a plain store, letting the caller reuse `av` without allocation. */
// local
function xaAirOptGvnStoreAllP(ks: unknown, valtbl: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if (al_truthy(xaAirOptGvnStoreKeepP(head(ks), valtbl))) {
    return xaAirOptGvnStoreAllP(tail(ks), valtbl);
  } else {
    return null;
  }
}

/** Rebuilds a GVN pmap keeping only keys that survive a plain non-safepoint store. */
// local
function xaAirOptGvnStoreRebuild(ks: unknown, src: unknown, valtbl: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const keep = xaAirOptGvnStoreKeepP(k, valtbl);
    return xaAirOptGvnStoreRebuild(tail(ks), src, valtbl, (al_truthy(keep) ? xaAirOptPmapPut(acc, k, (src.get(k) ?? null)) : acc));
  }
}

/** Handles a GVN barrier in `xa-air-opt-gvn-insts`. */
export function xaAirOptGvnOnBarrier(op: unknown, attrs: unknown, av: unknown, vctx: unknown, valtbl: unknown): unknown {
  if (((!(vctx === null)) && al_truthy(xaAirOptGvnStoreOnlyP(op, attrs)))) {
    const m = al_vec_ref(av, 0n);
    const ks = mapKeys(m);
    if (al_truthy(xaAirOptGvnStoreAllP(ks, valtbl))) {
      return av;
    } else {
      const pm = xaAirOptGvnStoreRebuild(ks, m, valtbl, xaAirOptPmapEmpty());
      return [al_vec_ref(pm, 0n), al_vec_ref(pm, 1n), al_vec_ref(pm, 2n), xaAirOptGvnAvSafe(av)];
    }
  } else {
    return xaAirOptGvnFilterPure(av);
  }
}

/** Extracts `(root-var . delta)` when `ins` is `(= (d i64) (l.add/l.sub (var x) (imm-i k)))` with `x : i64`, flattening `add-m`. */
// local
function xaAirOptLIdxAddEntry(op: unknown, args: unknown, addM: unknown, valtbl: unknown): unknown {
  if ((!(pairp(args) && pairp(tail(args)) && (tail(tail(args)) === null)))) {
    return null;
  } else {
    const a0 = nth(0n, args);
    const a1 = nth(1n, args);
    const t0 = xaAirVOpTag(a0);
    const t1 = xaAirVOpTag(a1);
    const pair = ((al_equal(op, "l.add") && al_eq(t0, sym("var")) && al_eq(t1, sym("imm-i"))) ? cons(xaAirVOpArg1(a0), xaAirVOpArg1(a1)) : ((al_equal(op, "l.add") && al_eq(t0, sym("imm-i")) && al_eq(t1, sym("var"))) ? cons(xaAirVOpArg1(a1), xaAirVOpArg1(a0)) : ((al_equal(op, "l.sub") && al_eq(t0, sym("var")) && al_eq(t1, sym("imm-i"))) ? (() => {
      const k = xaAirVOpArg1(a1);
      if ((numberp(k) && (!f64p(k)) && al_truthy(xaAirLFixnumFits(k)))) {
        return cons(xaAirVOpArg1(a0), (0n - k));
      } else {
        return null;
      }
    })() : null)));
    if (((pair === null) ||
      (!numberp(tail(pair))) ||
      f64p(tail(pair)) ||
      (!al_truthy(xaAirLFixnumFits(tail(pair)))) ||
      (!(al_truthy(xaAirVTypeIsP(xaAirVValType(head(pair), valtbl), "i64")))))) {
      return null;
    } else {
      const prev = (addM.get(head(pair)) ?? null);
      if (((prev === null) || al_eq(head(prev), sym("shl")))) {
        return pair;
      } else {
        const sum_2 = (tail(prev) + tail(pair));
        if (al_truthy(xaAirLFixnumFits(sum_2))) {
          return cons(head(prev), sum_2);
        } else {
          return pair;
        }
      }
    }
  }
}

/** Returns native scaled-index byte scale `4` (`i32`, `k=2`) or `8` (`i64`/`val`/`ptr`/`f64`, `k=3`) for `(l.shl x k)`, else 0. */
// local
function xaAirOptLIdxShlScale(tyop: unknown, k: bigint): bigint {
  const ts = al_str(xaAirVOpArg1(tyop));
  if (((k === 2n) && al_equal(ts, "i32"))) {
    return 4n;
  } else if (((k === 3n) &&
    (al_equal(ts, "i64") || al_equal(ts, "val") || al_equal(ts, "ptr") || al_equal(ts, "f64")))) {
    return 8n;
  } else {
    return 0n;
  }
}

/** Folds `(l.loadx (type T) base (l.add x k) sc [d])` into `(l.loadx (type T) base x sc (d + k*sc))` when disp is 0.. */
// local
function xaAirOptLIdxFoldLoadx(ins: unknown, args: unknown, addM: unknown): unknown {
  const n = xaListLen(args);
  if (((n < 4n) ||
    (n > 5n) ||
    (!(al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-type")))) ||
    (!(al_eq(xaAirVOpTag(nth(2n, args)), sym("var")))) ||
    (!(al_eq(xaAirVOpTag(nth(3n, args)), sym("imm-i")))))) {
    return null;
  } else {
    const hit = (addM.get(xaAirVOpArg1(nth(2n, args))) ?? null);
    const sc = xaAirVOpArg1(nth(3n, args));
    const d = ((n === 4n) ? 0n : (al_eq(xaAirVOpTag(nth(4n, args)), sym("imm-i")) ? xaAirVOpArg1(nth(4n, args)) : null));
    if (((hit === null) ||
      (d === null) ||
      (!numberp(sc)) ||
      f64p(sc) ||
      (!al_truthy(xaAirLFixnumFits(sc))) ||
      (!numberp(d)) ||
      f64p(d))) {
      return null;
    } else if (al_eq(head(hit), sym("shl"))) {
      const nsc = ((sc === 1n) ? xaAirOptLIdxShlScale(nth(0n, args), nth(2n, hit)) : 0n);
      if ((nsc > 0n)) {
        return xaAirMkInst(
          xaAirInstDsts(ins),
          "l.loadx",
          (
            (n === 5n)
              ? [nth(0n, args), nth(1n, args), [sym("var"), nth(1n, hit)], [sym("imm-i"), nsc], nth(4n, args)]
              : [nth(0n, args), nth(1n, args), [sym("var"), nth(1n, hit)], [sym("imm-i"), nsc]]
          ),
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        );
      } else {
        return null;
      }
    } else if ((!((sc === 1n) || (sc === 2n) || (sc === 4n) || (sc === 8n)))) {
      return null;
    } else {
      const nd = (d + (tail(hit) * sc));
      if (((nd >= 0n) && (nd <= 4095n))) {
        return xaAirMkInst(
          xaAirInstDsts(ins),
          "l.loadx",
          [nth(0n, args), nth(1n, args), [sym("var"), head(hit)], nth(3n, args), [sym("imm-i"), nd]],
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        );
      } else {
        return null;
      }
    }
  }
}

/** Folds `(l.storex (type T) base (l.add x k) sc [d] val)` into `(l.storex (type T) base x sc (d + k*sc) val)`. */
// local
function xaAirOptLIdxFoldStorex(ins: unknown, args: unknown, addM: unknown): unknown {
  const n = xaListLen(args);
  if (((n < 5n) ||
    (n > 6n) ||
    (!(al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-type")))) ||
    (!(al_eq(xaAirVOpTag(nth(2n, args)), sym("var")))) ||
    (!(al_eq(xaAirVOpTag(nth(3n, args)), sym("imm-i")))))) {
    return null;
  } else {
    const hit = (addM.get(xaAirVOpArg1(nth(2n, args))) ?? null);
    const sc = xaAirVOpArg1(nth(3n, args));
    const d = ((n === 5n) ? 0n : (al_eq(xaAirVOpTag(nth(4n, args)), sym("imm-i")) ? xaAirVOpArg1(nth(4n, args)) : null));
    const vop = ((n === 6n) ? nth(5n, args) : nth(4n, args));
    if (((hit === null) ||
      al_eq(head(hit), sym("shl")) ||
      (d === null) ||
      (!numberp(sc)) ||
      f64p(sc) ||
      (!al_truthy(xaAirLFixnumFits(sc))) ||
      (!numberp(d)) ||
      f64p(d) ||
      (!((sc === 1n) || (sc === 2n) || (sc === 4n) || (sc === 8n))))) {
      return null;
    } else {
      const nd = (d + (tail(hit) * sc));
      if (((nd >= 0n) && (nd <= 4095n))) {
        return xaAirMkInst(
          null,
          "l.storex",
          [nth(0n, args), nth(1n, args), [sym("var"), head(hit)], nth(3n, args), [sym("imm-i"), nd], vop],
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        );
      } else {
        return null;
      }
    }
  }
}

/** Rewrites one block's indexed loads and stores without crossing any safepoint barrier. */
// local
function xaAirOptLIdxInsts(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, addM: unknown, sar3M: unknown, bsarM: unknown, safeM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts), chg);
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const attrs = xaAirInstAttrs(ins);
    const dsts = xaAirInstDsts(ins);
    const rw0 = ((al_len(addM) === 0n) ? null : (al_equal(op, "l.loadx") ? xaAirOptLIdxFoldLoadx(ins, args, addM) : (al_equal(op, "l.storex") ? xaAirOptLIdxFoldStorex(ins, args, addM) : null)));
    const sr = (
      ((rw0 === null) &&
        (al_len(sar3M) > 0n) &&
        (al_equal(op, "l.loadx") || al_equal(op, "l.storex")))
        ? xaAirOptLIdxFoldSar3(ins, op, args, sar3M, bsarM, safeM, valtbl)
        : cons(null, bsarM)
    );
    const rw = ((rw0 === null) ? head(sr) : rw0);
    const bsar1 = tail(sr);
    const ins1 = ((rw === null) ? ins : rw);
    const chg1 = (al_truthy(chg) ? chg : al_bool((!(rw === null))));
    const nacc = (al_truthy(chg) ? cons(ins1, acc) : ((!(rw === null)) ? cons(ins1, xaAirOptGvnPrefix(insts, 0n, i, null)) : null));
    const isBar = (
      al_equal(op, "h.arena.exit")
        ? true
        : (
          al_truthy(xaAirOptGvnBarrierP(op, attrs))
            ? al_bool((!(al_truthy(xaAirOptGvnStoreOnlyP(op, attrs)))))
            : null
        )
    );
    const nadd = (al_truthy(isBar) ? new Map() : (((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      pairp(dsts) &&
      (tail(dsts) === null) &&
      al_equal(xaAirVDstType(head(dsts)), "i64")) ? (() => {
      const e = xaAirOptLIdxAddEntry(op, args, addM, valtbl);
      if ((e === null)) {
        return addM;
      } else {
        return mapPut(addM, xaAirVDstName(head(dsts)), e);
      }
    })() : ((al_equal(op, "l.shl") &&
      (attrs === null) &&
      pairp(dsts) &&
      (tail(dsts) === null) &&
      al_equal(xaAirVDstType(head(dsts)), "i64") &&
      pairp(args) &&
      pairp(tail(args)) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
      al_truthy(xaAirVTypeIsP(xaAirVValType(xaAirVOpArg1(nth(0n, args)), valtbl), "i64")) &&
      al_truthy((() => {
        const k = xaAirVOpArg1(nth(1n, args));
        return (numberp(k) && (al_bool((!f64p(k))) && (al_bool((k === 2n)) || al_bool((k === 3n)))));
      })())) ? mapPut(addM, xaAirVDstName(head(dsts)), [sym("shl"), xaAirVOpArg1(nth(0n, args)), xaAirVOpArg1(nth(1n, args))]) : addM)));
    const nsar3 = (al_truthy(isBar) ? new Map() : ((al_equal(op, "l.sar") &&
      pairp(dsts) &&
      (tail(dsts) === null) &&
      al_equal(xaAirVDstType(head(dsts)), "i64")) ? (() => {
      const se = xaAirOptLIdxSar3Entry(args, addM, valtbl);
      if ((se === null)) {
        return sar3M;
      } else {
        return mapPut(sar3M, xaAirVDstName(head(dsts)), se);
      }
    })() : sar3M));
    const nsafe = xaAirOptLIdxSafeTrack(op, args, dsts, safeM, valtbl);
    const nbsar = (al_truthy(isBar) ? new Map() : bsar1);
    return xaAirOptLIdxInsts(insts, al_wrap((i + 1n)), n, valtbl, nadd, nsar3, nbsar, nsafe, nacc, chg1);
  }
}

/** Applies `xa-air-opt-l-idx-insts` and `xa-air-opt-l-sink-cmp-sel` across blocks `b..nb-1`, returning `(blocks . changed)`. */
// local
function xaAirOptLIdxBlks(blocks: readonly unknown[], b: bigint, nb: bigint, valtbl: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blocks), chg);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const r0 = xaAirOptLIdxInsts(insts, 0n, al_len(insts), valtbl, new Map(), new Map(), new Map(), new Map(), null, null);
    const r1 = xaAirOptLSinkCmpSel(head(r0), 0n, al_len(head(r0)), null, null);
    const bchg = al_or(tail(r0), () => tail(r1));
    const nblk = (
      al_truthy(bchg)
        ? xaAirMkBlk(
          xaAirBlkId(blk),
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          head(r1),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        )
        : blk
    );
    return xaAirOptLIdxBlks(blocks, al_wrap((b + 1n)), nb, valtbl, cons(nblk, acc), (al_truthy(chg) ? chg : bchg));
  }
}

/** Post-loop `-O2` pass folding intra-block `(l.add x k)` offsets directly into `l.loadx`/`l.storex` displacements. */
export function xaAirOptLIdxDispFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const r = xaAirOptLIdxBlks(blocks, 0n, al_len(blocks), xaAirFnValtbl(fn), null, null);
    if ((!al_truthy(tail(r)))) {
      return fn;
    } else {
      return xaAirOptDceFn(xaAirOptRebuildFnBi(fn, head(r), xaAirFnBlkidx(fn)));
    }
  }
}

/** True when `insts[i..n)` contains an overflow-checked arithmetic op (`l.add.ovf`, `l.sub.ovf`. */
// local
function xaAirOptLHasOvfP(insts: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const op = xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(insts, i)));
    if ((al_equal(op, "l.add.ovf") || al_equal(op, "l.sub.ovf") || al_equal(op, "l.mul.ovf"))) {
      return true;
    } else {
      return xaAirOptLHasOvfP(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** Canonical string representation of one scalar operand (`var` or `imm-i`) for intra-block CSE keys, else nil. */
// local
function xaAirOptLOvfOpStr(opnd: unknown): unknown {
  const tg = xaAirVOpTag(opnd);
  if (al_eq(tg, sym("var"))) {
    const vn = xaAirVOpArg1(opnd);
    return ("v" + al_str(al_len(vn)) + ":" + vn);
  } else if (al_eq(tg, sym("imm-i"))) {
    return ("i:" + al_str(xaAirVOpArg1(opnd)));
  } else if (al_eq(tg, sym("imm-type"))) {
    return ("t:" + al_str(xaAirVOpArg1(opnd)));
  } else {
    return null;
  }
}

/** Lexicographic `a > b` over strings in pure Stage-0 Lisp for canonicalizing commutative CSE keys. */
// local
function xaAirOptLOvfStrGtLoop(a: string, b: string, i: bigint, na: bigint, nb: bigint): boolean {
  if ((i >= na)) {
    return null;
  } else if ((i >= nb)) {
    return true;
  } else {
    const ca = al_at(a, i);
    const cb = al_at(b, i);
    if ((ca > cb)) {
      return true;
    } else if ((ca < cb)) {
      return null;
    } else {
      return xaAirOptLOvfStrGtLoop(a, b, al_wrap((i + 1n)), na, nb);
    }
  }
}

/** Builds a canonical key for a 1- or 2-arg pure op, ordering commutative operands lexicographically. */
// local
function xaAirOptLOvfKey(op: unknown, args: unknown, commP: unknown): unknown {
  if ((!pairp(args))) {
    return null;
  } else if ((tail(args) === null)) {
    const s0 = xaAirOptLOvfOpStr(head(args));
    if ((s0 === null)) {
      return null;
    } else {
      return (op + "|" + s0);
    }
  } else if ((tail(tail(args)) === null)) {
    const s0 = xaAirOptLOvfOpStr(nth(0n, args));
    const s1 = xaAirOptLOvfOpStr(nth(1n, args));
    if (((s0 === null) || (s1 === null))) {
      return null;
    } else if ((al_truthy(commP) && al_truthy(xaAirOptLOvfStrGtLoop(s0, s1, 0n, al_len(s0), al_len(s1))))) {
      return (op + "|" + s1 + "|" + s0);
    } else {
      return (op + "|" + s0 + "|" + s1);
    }
  } else {
    return null;
  }
}

/** Merges two small variable sets (maps `v -> t`) up to cap 48 for `l.and`/`l.or` idempotence tracking. */
// local
function xaAirOptLOvfSetMerge(ks: unknown, m: unknown, cap: unknown): unknown {
  if (((ks === null) || (al_len(m) >= cap))) {
    return m;
  } else {
    return xaAirOptLOvfSetMerge(tail(ks), mapPut(m, head(ks), true), cap);
  }
}

/** Returns the combined operand set of `(op va vb)` for associative/idempotent `l.and` or `l.or`. */
// local
function xaAirOptLOvfChainSet(va: unknown, vb: unknown, cm: unknown): unknown {
  const sa = (cm.get(va) ?? null);
  const sb = (cm.get(vb) ?? null);
  const m0 = mapPut(mapPut(((sa === null) ? new Map() : sa), va, true), vb, true);
  if ((sb === null)) {
    return m0;
  } else {
    return xaAirOptLOvfSetMerge(mapKeys(sb), m0, 48n);
  }
}

/** Checks whether `(l.and va vb)` or `(l.or va vb)` is redundant with a same-typed operand already folded into the chain. */
// local
function xaAirOptLOvfIdemp(a0: unknown, a1: unknown, d0ty: unknown, cm: unknown, valtbl: unknown): unknown {
  if ((al_eq(xaAirVOpTag(a0), sym("var")) && al_eq(xaAirVOpTag(a1), sym("var")))) {
    const va = xaAirVOpArg1(a0);
    const vb = xaAirVOpArg1(a1);
    const sa = (cm.get(va) ?? null);
    const sb = (cm.get(vb) ?? null);
    const r = (al_equal(va, vb) ? a0 : (((!(sa === null)) && sa.has(vb)) ? a0 : (((!(sb === null)) && sb.has(va)) ? a1 : null)));
    if (((!(r === null)) && al_truthy(xaAirTypeEqP(d0ty, xaAirVValType(xaAirVOpArg1(r), valtbl))))) {
      return r;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Classifies pure 1-result ops eligible for intra-block CSE alongside `*.ovf` dispatch deduplication. */
// local
function xaAirOptLOvfPureComm(op: unknown): unknown {
  if ((al_equal(op, "l.add") ||
    al_equal(op, "l.mul") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne"))) {
    return sym("comm");
  } else if ((al_equal(op, "l.zext") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge") ||
    al_equal(op, "l.ult") ||
    al_equal(op, "l.ule") ||
    al_equal(op, "l.ugt") ||
    al_equal(op, "l.uge") ||
    al_equal(op, "l.sar") ||
    al_equal(op, "l.shl"))) {
    return sym("ord");
  } else {
    return null;
  }
}

/** Deduplicates 2-result `*.ovf`, 1-result pure ops, and redundant `l.and`/`l.or` chain ops inside one block. */
// local
function xaAirOptLOvfInsts(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, subst: unknown, ovfM: unknown, pureM: unknown, andM: unknown, orM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts), subst, chg];
  } else {
    const orig = al_vec_ref(insts, i);
    const ins = ((al_len(subst) === 0n) ? orig : xaAirOptSubstInst(orig, subst));
    const subChg = al_bool((!(al_eq(ins, orig))));
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    const facts = xaAirInstFacts(ins);
    const attrs = xaAirInstAttrs(ins);
    const naccKeep = (al_truthy(chg) ? cons(ins, acc) : (al_truthy(subChg) ? cons(ins, xaAirOptGvnPrefix(insts, 0n, i, null)) : null));
    const chgKeep = (al_truthy(chg) ? chg : subChg);
    if ((al_equal(op, "h.arena.exit") ||
      (al_truthy(xaAirOptGvnBarrierP(op, attrs)) && (!(al_truthy(xaAirOptGvnStoreOnlyP(op, attrs))))))) {
      return xaAirOptLOvfInsts(insts, al_wrap((i + 1n)), n, valtbl, subst, new Map(), new Map(), new Map(), new Map(), naccKeep, chgKeep);
    } else if (((attrs === null) &&
      (al_equal(op, "l.add.ovf") || al_equal(op, "l.sub.ovf") || al_equal(op, "l.mul.ovf")) &&
      pairp(dsts) &&
      pairp(tail(dsts)) &&
      (tail(tail(dsts)) === null))) {
      const k = xaAirOptLOvfKey(op, args, al_bool((!(al_equal(op, "l.sub.ovf")))));
      const hit = ((k === null) ? null : (ovfM.get(k) ?? null));
      const d0 = xaAirVDstName(nth(0n, dsts));
      const d1 = xaAirVDstName(nth(1n, dsts));
      if (((!(hit === null)) && ((facts === null) || al_equal(facts, nth(2n, hit))))) {
        return xaAirOptLOvfInsts(insts, al_wrap((i + 1n)), n, valtbl, mapPut(mapPut(subst, d0, [sym("var"), nth(0n, hit)]), d1, [sym("var"), nth(1n, hit)]), ovfM, pureM, andM, orM, (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null)), true);
      } else {
        return xaAirOptLOvfInsts(insts, al_wrap((i + 1n)), n, valtbl, subst, (((k === null) || (!(hit === null))) ? ovfM : mapPut(ovfM, k, [d0, d1, facts])), pureM, andM, orM, naccKeep, chgKeep);
      }
    } else if (((attrs === null) && pairp(dsts) && (tail(dsts) === null))) {
      const d0 = xaAirVDstName(head(dsts));
      const d0ty = xaAirVDstType(head(dsts));
      const isAnd = (al_equal(op, "l.and") && (pairp(args) && pairp(tail(args))));
      const isOr = (al_equal(op, "l.or") && (pairp(args) && pairp(tail(args))));
      const idemp = ((!(facts === null)) ? null : (al_truthy(isAnd) ? xaAirOptLOvfIdemp(nth(0n, args), nth(1n, args), d0ty, andM, valtbl) : (al_truthy(isOr) ? xaAirOptLOvfIdemp(nth(0n, args), nth(1n, args), d0ty, orM, valtbl) : null)));
      const pk = ((!(idemp === null)) ? null : xaAirOptLOvfPureComm(op));
      const k0 = ((pk === null) ? null : xaAirOptLOvfKey(op, args, al_eq(pk, sym("comm"))));
      const k = ((k0 === null) ? null : (al_str(d0ty) + "|" + k0));
      const hit = ((k === null) ? null : (pureM.get(k) ?? null));
      if ((!(idemp === null))) {
        return xaAirOptLOvfInsts(insts, al_wrap((i + 1n)), n, valtbl, mapPut(subst, d0, idemp), ovfM, pureM, andM, orM, (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null)), true);
      } else if (((!(hit === null)) &&
        al_truthy(xaAirTypeEqP(d0ty, nth(1n, hit))) &&
        ((facts === null) || al_equal(facts, nth(2n, hit))))) {
        return xaAirOptLOvfInsts(insts, al_wrap((i + 1n)), n, valtbl, mapPut(subst, d0, [sym("var"), nth(0n, hit)]), ovfM, pureM, andM, orM, (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null)), true);
      } else {
        const npure = (((k === null) || (!(hit === null))) ? pureM : mapPut(pureM, k, [d0, d0ty, facts]));
        const vvSame = (
          al_truthy((al_truthy(isAnd) ? isAnd : isOr))
            ? (
              al_eq(xaAirVOpTag(nth(0n, args)), sym("var"))
                ? (
                  al_eq(xaAirVOpTag(nth(1n, args)), sym("var"))
                    ? (
                      al_truthy(xaAirTypeEqP(d0ty, xaAirVValType(xaAirVOpArg1(nth(0n, args)), valtbl)))
                        ? xaAirTypeEqP(d0ty, xaAirVValType(xaAirVOpArg1(nth(1n, args)), valtbl))
                        : null
                    )
                    : null
                )
                : null
            )
            : null
        );
        const nand = (
          (al_truthy(isAnd) && al_truthy(vvSame))
            ? mapPut(andM, d0, xaAirOptLOvfChainSet(xaAirVOpArg1(nth(0n, args)), xaAirVOpArg1(nth(1n, args)), andM))
            : andM
        );
        const nor = (
          (al_truthy(isOr) && al_truthy(vvSame))
            ? mapPut(orM, d0, xaAirOptLOvfChainSet(xaAirVOpArg1(nth(0n, args)), xaAirVOpArg1(nth(1n, args)), orM))
            : orM
        );
        return xaAirOptLOvfInsts(insts, al_wrap((i + 1n)), n, valtbl, subst, ovfM, npure, nand, nor, naccKeep, chgKeep);
      }
    } else {
      return xaAirOptLOvfInsts(insts, al_wrap((i + 1n)), n, valtbl, subst, ovfM, pureM, andM, orM, naccKeep, chgKeep);
    }
  }
}

/** Walks blocks `b..nb-1`, running `xa-air-opt-l-ovf-insts` on any block that contains a `*.ovf` instruction. */
// local
function xaAirOptLOvfBlks(blocks: readonly unknown[], b: bigint, nb: bigint, valtbl: unknown, gsubst: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blocks), gsubst, chg];
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const ni = al_len(insts);
    if ((!(al_truthy(xaAirOptLHasOvfP(insts, 0n, ni))))) {
      return xaAirOptLOvfBlks(blocks, al_wrap((b + 1n)), nb, valtbl, gsubst, cons(blk, acc), chg);
    } else {
      const r = xaAirOptLOvfInsts(insts, 0n, ni, valtbl, gsubst, new Map(), new Map(), new Map(), new Map(), null, null);
      const nsubst = nth(1n, r);
      const term0 = xaAirBlkTerm(blk);
      const nterm = ((al_len(nsubst) === 0n) ? term0 : xaAirOptSubstTerm(term0, nsubst));
      const bchg = al_or(nth(2n, r), () => al_bool((!(al_eq(nterm, term0)))));
      const nblk = (
        al_truthy(bchg)
          ? xaAirMkBlk(
            xaAirBlkId(blk),
            xaAirBlkName(blk),
            xaAirBlkParams(blk),
            nth(0n, r),
            nterm,
            xaAirBlkAttrs(blk)
          )
          : blk
      );
      return xaAirOptLOvfBlks(blocks, al_wrap((b + 1n)), nb, valtbl, nsubst, cons(nblk, acc), (al_truthy(chg) ? chg : bchg));
    }
  }
}

/** Post-loop `-O2` pass deduplicating 2-result `*.ovf` arithmetic and redundant `l.and`/`l.or` chains in dispatch blocks. */
export function xaAirOptLOvfCseFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const r = xaAirOptLOvfBlks(blocks, 0n, nb, xaAirFnValtbl(fn), new Map(), null, null);
    if ((!(al_truthy(nth(2n, r))))) {
      return fn;
    } else {
      const b1 = nth(0n, r);
      const gs = nth(1n, r);
      const b2 = ((al_len(gs) > 0n) ? xaAirOptApplySubstBlks(b1, 0n, nb, gs, null) : b1);
      return xaAirOptDceFn(xaAirOptRebuildFnBi(fn, b2, xaAirFnBlkidx(fn)));
    }
  }
}

/** True when any block of `blocks[b..nb)` contains an `l.fcmp` instruction (fast gate. */
// local
function xaAirOptLFabsHasFcmpP(blocks: readonly unknown[], b: bigint, nb: bigint): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    if (al_truthy(xaAirOptLFabsInstsFcmpP(insts, 0n, al_len(insts)))) {
      return true;
    } else {
      return xaAirOptLFabsHasFcmpP(blocks, al_wrap((b + 1n)), nb);
    }
  }
}

/** True when `insts[i..n)` contains an `l.fcmp` instruction. */
// local
function xaAirOptLFabsInstsFcmpP(insts: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_equal(xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(insts, i))), "l.fcmp")) {
    return true;
  } else {
    return xaAirOptLFabsInstsFcmpP(insts, al_wrap((i + 1n)), n);
  }
}

/** True when `op` is a `var` defined by `(l.bitcast (type f64) (i 0))` (exact IEEE-754 +0.0). */
// local
function xaAirOptLFabsZeroP(op: unknown, valtbl: unknown, blocks: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(op), sym("var"))))) {
    return null;
  } else {
    const ins = xaAirOptLKgfDef(xaAirVOpArg1(op), valtbl, blocks);
    return (
      (!(ins === null))
        ? (
          al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.bitcast")
            ? (() => {
              const as = xaAirInstArgs(ins);
              return (
                pairp(as) &&
                (
                  pairp(tail(as)) &&
                  (
                    al_bool((tail(tail(as)) === null)) &&
                    (
                      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
                      (
                        al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "f64") &&
                        (al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(1n, as)), 0n))
                      )
                    )
                  )
                )
              );
            })()
            : null
        )
        : null
    );
  }
}

/** Returns `(x-var z-var)` when `ins` is `(= (c b1) (l.fcmp (sym pred) (var x) (var z)))` with `z == +0.0`. */
// local
function xaAirOptLFabsMatchCmp(ins: unknown, pred: unknown, valtbl: unknown, blocks: unknown): unknown {
  if (((ins === null) || (!(al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.fcmp"))))) {
    return null;
  } else {
    const as = xaAirInstArgs(ins);
    if ((pairp(as) &&
      pairp(tail(as)) &&
      pairp(tail(tail(as))) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-sym")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), pred) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_truthy(xaAirOptLFabsZeroP(nth(2n, as), valtbl, blocks)))) {
      return cons(xaAirVOpArg1(nth(1n, as)), xaAirVOpArg1(nth(2n, as)));
    } else {
      return null;
    }
  }
}

/** True when `ins` is `(= (nx f64) (l.fsub (var z) (var x)))`, returning `nx` or nil. */
// local
function xaAirOptLFabsFsubDst(ins: unknown, x: unknown, z: unknown): unknown {
  if (((ins === null) || (!(al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.fsub"))))) {
    return null;
  } else {
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    if ((pairp(ds) &&
      (tail(ds) === null) &&
      pairp(as) &&
      pairp(tail(as)) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), z) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), x))) {
      return xaAirVDstName(head(ds));
    } else {
      return null;
    }
  }
}

/** True when `ins` is `(= (nv val) (h.const nil))`, returning `nv` or nil. */
// local
function xaAirOptLFabsNilDst(ins: unknown): unknown {
  if (((ins === null) || (!(al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "h.const"))))) {
    return null;
  } else {
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    if ((pairp(ds) && (tail(ds) === null) && pairp(as) && al_eq(xaAirVOpTag(head(as)), sym("imm-nil")))) {
      return xaAirVDstName(head(ds));
    } else {
      return null;
    }
  }
}

/** Returns index where `xs` equals `(var vx)` and `ys` equals `(var vy)` with all other elements equal, else -1. */
// local
function xaAirOptLFabsDiffPos(xs: unknown, ys: unknown, vx: unknown, vy: unknown, i: bigint, pos: bigint): bigint {
  if (((xs === null) && (ys === null))) {
    return pos;
  } else if (((xs === null) || (ys === null))) {
    return -1n;
  } else if (al_equal(head(xs), head(ys))) {
    return xaAirOptLFabsDiffPos(tail(xs), tail(ys), vx, vy, al_wrap((i + 1n)), pos);
  } else if (((pos < 0n) && al_equal(head(xs), [sym("var"), vx]) && al_equal(head(ys), [sym("var"), vy]))) {
    return xaAirOptLFabsDiffPos(tail(xs), tail(ys), vx, vy, al_wrap((i + 1n)), i);
  } else {
    return -1n;
  }
}

/** Replaces element `pos` of list `xs` with `nv`. */
// local
function xaAirOptLFabsSetNth(xs: unknown, pos: bigint, nv: unknown, i: bigint, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaAirOptLFabsSetNth(tail(xs), pos, nv, al_wrap((i + 1n)), cons(((i === pos) ? nv : head(xs)), acc));
  }
}

/** True when operand list `ops` references variable `vn` (directly, not inside blk-refs). */
// local
function xaAirOptLFabsOpsHasP(ops: unknown, vn: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(ops)), sym("var")) && al_equal(xaAirVOpArg1(head(ops)), vn))) {
    return true;
  } else {
    return xaAirOptLFabsOpsHasP(tail(ops), vn);
  }
}

/** Collects target block parameter names that receive `vn` across `blk-ref` args in `ops`, or `'bad` on non-f64/other use. */
// local
function xaAirOptLFabsBrefTargets(bargs: unknown, params: unknown, vn: unknown, acc: unknown): unknown {
  if (((bargs === null) || (params === null))) {
    return acc;
  } else if ((al_eq(xaAirVOpTag(head(bargs)), sym("var")) && al_equal(xaAirVOpArg1(head(bargs)), vn))) {
    if (al_equal(xaAirVParamType(head(params)), "f64")) {
      return xaAirOptLFabsBrefTargets(tail(bargs), tail(params), vn, cons(xaAirVParamName(head(params)), acc));
    } else {
      return sym("bad");
    }
  } else {
    return xaAirOptLFabsBrefTargets(tail(bargs), tail(params), vn, acc);
  }
}

/** Walks `insts[i..n)` checking that every use of `vn` is an `l.fcmp` instruction. */
// local
function xaAirOptLFabsInstsFcmpOnlyP(insts: readonly unknown[], i: bigint, n: bigint, vn: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    if ((al_truthy(xaAirOptLFabsOpsHasP(xaAirInstArgs(ins), vn)) && (!(al_equal(op, "l.fcmp"))))) {
      return null;
    } else {
      return xaAirOptLFabsInstsFcmpOnlyP(insts, al_wrap((i + 1n)), n, vn);
    }
  }
}

/** Checks terminator uses of `vn` in block `blk`, pushing receiving `f64` block params onto `wl`, or returning `'bad`. */
// local
function xaAirOptLFabsTermFlow(term: unknown, vn: unknown, blocks: unknown, blkidx: unknown, wl: unknown): unknown {
  if ((term === null)) {
    return wl;
  } else {
    const op = xaAirOptLicmOpstr(xaAirTermOp(term));
    const args = xaAirTermArgs(term);
    if ((al_equal(op, "jump") || al_equal(op, "br"))) {
      return xaAirOptLFabsTermBrefs(args, vn, blocks, blkidx, wl);
    } else if (al_truthy(xaAirOptLicmStrInP(vn, xaAirOptLicmTermVars(args, null)))) {
      return sym("bad");
    } else {
      return wl;
    }
  }
}

/** Walks `blk-ref` operands of a `jump`/`br` terminator collecting `f64` params receiving `vn`. */
// local
function xaAirOptLFabsTermBrefs(args: unknown, vn: unknown, blocks: unknown, blkidx: unknown, wl: unknown): unknown {
  if ((args === null)) {
    return wl;
  } else if (al_eq(xaAirVOpTag(head(args)), sym("blk-ref"))) {
    const tid = (blkidx.get(xaAirVOpArg1(head(args))) ?? null);
    const tblk = ((tid === null) ? null : al_vec_ref(blocks, tid));
    const r = (
      (tblk === null)
        ? sym("bad")
        : xaAirOptLFabsBrefTargets(xaAirVOpArg2(head(args)), xaAirBlkParams(tblk), vn, wl)
    );
    if (al_eq(r, sym("bad"))) {
      return sym("bad");
    } else {
      return xaAirOptLFabsTermBrefs(tail(args), vn, blocks, blkidx, r);
    }
  } else if ((al_eq(xaAirVOpTag(head(args)), sym("var")) && al_equal(xaAirVOpArg1(head(args)), vn))) {
    return sym("bad");
  } else {
    return xaAirOptLFabsTermBrefs(tail(args), vn, blocks, blkidx, wl);
  }
}

/** Scans all blocks `b..nb-1` checking that `vn` only feeds `l.fcmp` and `f64` block params (returning new `wl` or `'bad`). */
// local
function xaAirOptLFabsScanOne(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, vn: unknown, wl: unknown): unknown {
  if ((b >= nb)) {
    return wl;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    if ((!(al_truthy(xaAirOptLFabsInstsFcmpOnlyP(insts, 0n, al_len(insts), vn))))) {
      return sym("bad");
    } else {
      const wl1 = xaAirOptLFabsTermFlow(xaAirBlkTerm(blk), vn, blocks, blkidx, wl);
      if (al_eq(wl1, sym("bad"))) {
        return sym("bad");
      } else {
        return xaAirOptLFabsScanOne(blocks, al_wrap((b + 1n)), nb, blkidx, vn, wl1);
      }
    }
  }
}

/** True when `vn` (and every `f64` block parameter it flows into) is ONLY ever used by `l.fcmp` (bit-exact for -0.0 & -NaN). */
// local
function xaAirOptLFabsFcmpOnlyP(wl: unknown, seen: unknown, blocks: unknown, blkidx: unknown, fuel: bigint): unknown {
  if ((wl === null)) {
    return true;
  } else if ((fuel <= 0n)) {
    return null;
  } else if (seen.has(head(wl))) {
    return xaAirOptLFabsFcmpOnlyP(tail(wl), seen, blocks, blkidx, fuel);
  } else {
    const r = xaAirOptLFabsScanOne(blocks, 0n, al_len(blocks), blkidx, head(wl), tail(wl));
    if (al_eq(r, sym("bad"))) {
      return null;
    } else {
      return xaAirOptLFabsFcmpOnlyP(r, mapPut(seen, head(wl), true), blocks, blkidx, al_wrap((fuel - 1n)));
    }
  }
}

/** True when `cvar` in `blk` is an ordered `l.fcmp` (`olt`/`ole`/`ogt`/`oge`/`oeq`) involving `vn` (so NaN is always false). */
// local
function xaAirOptLFabsOrdCmpP(blk: unknown, cvar: unknown, vn: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  const ci = xaAirOptLFmmDef(insts, al_wrap((al_len(insts) - 1n)), cvar);
  if (((ci === null) || (!(al_equal(xaAirOptLicmOpstr(xaAirInstOp(ci)), "l.fcmp"))))) {
    return null;
  } else {
    const as = xaAirInstArgs(ci);
    const pr = (
      (pairp(as) && al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-sym")))
        ? al_str(xaAirVOpArg1(nth(0n, as)))
        : ""
    );
    return (
      (
        al_equal(pr, "ogt") ||
        (al_equal(pr, "oge") || (al_equal(pr, "olt") || (al_equal(pr, "ole") || al_equal(pr, "oeq"))))
      ) &&
      (al_equal(nth(1n, as), [sym("var"), vn]) || al_equal(nth(2n, as), [sym("var"), vn]))
    );
  }
}

/** True when every use of `vn` in blocks `b..nb-1` is `l.fcmp` or on the TRUE arm of an ordered `l.fcmp` of `vn`. */
// local
function xaAirOptLFabsNoNanBlksP(blocks: readonly unknown[], b: bigint, nb: bigint, vn: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    if ((!(al_truthy(xaAirOptLFabsInstsFcmpOnlyP(insts, 0n, al_len(insts), vn))))) {
      return null;
    } else {
      const op = ((term === null) ? "" : xaAirOptLicmOpstr(xaAirTermOp(term)));
      const as = ((term === null) ? null : xaAirTermArgs(term));
      const ok = ((term === null) ? true : ((al_equal(op, "br") &&
        (xaListLen(as) === 3n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("blk-ref")) &&
        al_eq(xaAirVOpTag(nth(2n, as)), sym("blk-ref"))) ? (() => {
        const inT = xaAirOptLFabsOpsHasP(xaAirVOpArg2(nth(1n, as)), vn);
        const inF = xaAirOptLFabsOpsHasP(xaAirVOpArg2(nth(2n, as)), vn);
        return (
          (!al_truthy(inF))
            ? ((!al_truthy(inT)) ? true : xaAirOptLFabsOrdCmpP(blk, xaAirVOpArg1(nth(0n, as)), vn))
            : null
        );
      })() : al_bool((!(al_truthy(xaAirOptLicmStrInP(vn, xaAirOptLicmTermVars(as, null))))))));
      if (al_truthy(ok)) {
        return xaAirOptLFabsNoNanBlksP(blocks, al_wrap((b + 1n)), nb, vn);
      } else {
        return null;
      }
    }
  }
}

/** True when `b1` is the exact 3-inst f64-boxing return block storing companion `fvar`. */
// local
function xaAirOptLFabsBoxRetP(b1: unknown, fvar: unknown): unknown {
  const ins = xaAirBlkInsts(b1);
  const tm = xaAirBlkTerm(b1);
  if ((!((al_len(ins) === 3n) &&
    (!(tm === null)) &&
    al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "ret")))) {
    return null;
  } else {
    const i0 = al_vec_ref(ins, 0n);
    const i1 = al_vec_ref(ins, 1n);
    const i2 = al_vec_ref(ins, 2n);
    const p0 = xaAirSroaDst1(i0);
    const r2 = xaAirSroaDst1(i2);
    return (
      (!(p0 === null))
        ? (
          (!(r2 === null))
            ? (
              al_equal(xaAirOptLicmOpstr(xaAirInstOp(i0)), "l.alloc")
                ? (
                  al_equal(xaAirInstArgs(i0), [[sym("imm-i"), 16n], [sym("imm-i"), 4312n]])
                    ? (
                      al_equal(xaAirOptLicmOpstr(xaAirInstOp(i1)), "l.store")
                        ? (
                          al_truthy((() => {
                            const a1 = xaAirInstArgs(i1);
                            return (
                              al_bool((xaListLen(a1) === 4n)) &&
                              (
                                al_eq(xaAirVOpTag(nth(0n, a1)), sym("imm-type")) &&
                                (
                                  al_equal(al_str(xaAirVOpArg1(nth(0n, a1))), "f64") &&
                                  (
                                    al_equal(nth(1n, a1), [sym("var"), p0]) &&
                                    (al_equal(nth(2n, a1), [sym("imm-i"), 8n]) && al_equal(nth(3n, a1), [sym("var"), fvar]))
                                  )
                                )
                              )
                            );
                          })())
                            ? (
                              al_equal(xaAirOptLicmOpstr(xaAirInstOp(i2)), "l.tag") &&
                              (
                                al_equal(xaAirInstArgs(i2), [[sym("var"), p0], [sym("imm-i"), 5n]]) &&
                                al_equal(xaAirTermArgs(tm), [[sym("var"), r2]])
                              )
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
}

/** True when `blk` is a shadow-box nil-check block. */
// local
function xaAirOptLFabsNilCheckBlkP(blk: unknown, fvar: unknown, sb: unknown, blocks: unknown, blkidx: unknown, predCnt: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  const ni = al_len(insts);
  const term = xaAirBlkTerm(blk);
  if ((!((ni === 2n) && (!(term === null)) && al_equal(xaAirOptLicmOpstr(xaAirTermOp(term)), "br")))) {
    return null;
  } else {
    const i0 = al_vec_ref(insts, 0n);
    const i1 = al_vec_ref(insts, 1n);
    const d0 = xaAirSroaDst1(i0);
    const d1 = xaAirSroaDst1(i1);
    const ta = xaAirTermArgs(term);
    const t1 = (
      ((xaListLen(ta) === 3n) &&
        al_eq(xaAirVOpTag(nth(1n, ta)), sym("blk-ref")) &&
        (xaAirVOpArg2(nth(1n, ta)) === null))
        ? (blkidx.get(xaAirVOpArg1(nth(1n, ta))) ?? null)
        : null
    );
    const t2 = (
      ((xaListLen(ta) === 3n) &&
        al_eq(xaAirVOpTag(nth(2n, ta)), sym("blk-ref")) &&
        (xaAirVOpArg2(nth(2n, ta)) === null))
        ? (blkidx.get(xaAirVOpArg1(nth(2n, ta))) ?? null)
        : null
    );
    return (
      al_equal(xaAirOptLicmOpstr(xaAirInstOp(i0)), "l.val.bits")
        ? (
          al_equal(xaAirInstArgs(i0), [[sym("var"), sb]])
            ? (
              al_equal(xaAirOptLicmOpstr(xaAirInstOp(i1)), "l.eq")
                ? (
                  al_equal(xaAirInstArgs(i1), [[sym("var"), d0], [sym("imm-i"), 7n]])
                    ? (
                      al_equal(nth(0n, ta), [sym("var"), d1])
                        ? (
                          (!(t1 === null))
                            ? (
                              (!(t2 === null))
                                ? (
                                  al_equal((predCnt.get(t2) ?? null), 1n)
                                    ? (() => {
                                      const b1 = al_vec_ref(blocks, t1);
                                      const b2 = al_vec_ref(blocks, t2);
                                      const tm2 = xaAirBlkTerm(b2);
                                      return (
                                        (al_len(xaAirBlkInsts(b2)) === 0n)
                                          ? (
                                            (!(tm2 === null))
                                              ? (
                                                al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm2)), "ret")
                                                  ? (al_equal(xaAirTermArgs(tm2), [[sym("var"), sb]]) ? xaAirOptLFabsBoxRetP(b1, fvar) : null)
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
    );
  }
}

/** True when `blk` is a bare `(ret sb)` block entered solely as the non-nil return arm of a verified nil-check block. */
// local
function xaAirOptLFabsSbRetBlkP(blk: unknown, fvar: unknown, sb: unknown, blocks: unknown, blkidx: unknown, predCnt: unknown): unknown {
  const tm = xaAirBlkTerm(blk);
  return (
    (al_len(xaAirBlkInsts(blk)) === 0n)
      ? (
        (!(tm === null))
          ? (
            al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "ret")
              ? (
                al_equal(xaAirTermArgs(tm), [[sym("var"), sb]])
                  ? xaAirOptLFabsAnyNilCheckForP(blocks, 0n, al_len(blocks), xaAirBlkName(blk), fvar, sb, blkidx, predCnt)
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** True when some block. */
// local
function xaAirOptLFabsAnyNilCheckForP(blocks: readonly unknown[], b: bigint, nb: bigint, rname: unknown, fvar: unknown, sb: unknown, blkidx: unknown, predCnt: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    const ta = (
      ((!(tm === null)) && al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br"))
        ? xaAirTermArgs(tm)
        : null
    );
    if (((xaListLen(ta) === 3n) &&
      al_eq(xaAirVOpTag(nth(2n, ta)), sym("blk-ref")) &&
      al_equal(xaAirVOpArg1(nth(2n, ta)), rname) &&
      al_truthy(xaAirOptLFabsNilCheckBlkP(blk, fvar, sb, blocks, blkidx, predCnt)))) {
      return true;
    } else {
      return xaAirOptLFabsAnyNilCheckForP(blocks, al_wrap((b + 1n)), nb, rname, fvar, sb, blkidx, predCnt);
    }
  }
}

/** Collects paired `(f64-param . val-param)` targets receiving `(fvar . sb)` across `blk-ref`s, or `'bad` on any other use. */
// local
function xaAirOptLFabsSbScan(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, predCnt: unknown, fvar: unknown, sb: unknown, wl: unknown): unknown {
  if ((b >= nb)) {
    return wl;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const ni = al_len(insts);
    const usedI = xaAirOptLFabsInstsHasP(insts, 0n, ni, sb);
    if ((al_truthy(usedI) &&
      (!(al_truthy(xaAirOptLFabsNilCheckBlkP(blk, fvar, sb, blocks, blkidx, predCnt)))))) {
      return sym("bad");
    } else if (al_truthy(usedI)) {
      return xaAirOptLFabsSbScan(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt, fvar, sb, wl);
    } else if (al_truthy(xaAirOptLFabsSbRetBlkP(blk, fvar, sb, blocks, blkidx, predCnt))) {
      return xaAirOptLFabsSbScan(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt, fvar, sb, wl);
    } else {
      const term = xaAirBlkTerm(blk);
      const op = ((term === null) ? "" : xaAirOptLicmOpstr(xaAirTermOp(term)));
      const as = ((term === null) ? null : xaAirTermArgs(term));
      if (((term === null) || al_equal(op, "jump") || al_equal(op, "br"))) {
        const wl1 = xaAirOptLFabsSbBrefs(as, fvar, sb, blocks, blkidx, wl);
        if (al_eq(wl1, sym("bad"))) {
          return sym("bad");
        } else {
          return xaAirOptLFabsSbScan(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt, fvar, sb, wl1);
        }
      } else if (al_truthy(xaAirOptLicmStrInP(sb, xaAirOptLicmTermVars(as, null)))) {
        return sym("bad");
      } else {
        return xaAirOptLFabsSbScan(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt, fvar, sb, wl);
      }
    }
  }
}

/** True when any instruction. */
// local
function xaAirOptLFabsInstsHasP(insts: readonly unknown[], i: bigint, n: bigint, vn: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaAirOptLFabsOpsHasP(xaAirInstArgs(al_vec_ref(insts, i)), vn))) {
    return true;
  } else {
    return xaAirOptLFabsInstsHasP(insts, al_wrap((i + 1n)), n, vn);
  }
}

/** Finds an `f64` block parameter receiving `(var fvar)` on an edge, else nil. */
// local
function xaAirOptLFabsFindFparam(bargs: unknown, params: unknown, fvar: unknown): unknown {
  if (((bargs === null) || (params === null))) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(bargs)), sym("var")) &&
    al_equal(xaAirVOpArg1(head(bargs)), fvar) &&
    al_equal(xaAirVParamType(head(params)), "f64"))) {
    return xaAirVParamName(head(params));
  } else {
    return xaAirOptLFabsFindFparam(tail(bargs), tail(params), fvar);
  }
}

/** Collects paired `(f64 . val)` block params receiving `(fvar . sb)` across `blk-ref` operands. */
// local
function xaAirOptLFabsSbBrefs(args: unknown, fvar: unknown, sb: unknown, blocks: unknown, blkidx: unknown, wl: unknown): unknown {
  if ((args === null)) {
    return wl;
  } else if (al_eq(xaAirVOpTag(head(args)), sym("blk-ref"))) {
    const tid = (blkidx.get(xaAirVOpArg1(head(args))) ?? null);
    const tblk = ((tid === null) ? null : al_vec_ref(blocks, tid));
    const bargs = xaAirVOpArg2(head(args));
    const ps = ((tblk === null) ? null : xaAirBlkParams(tblk));
    const pf = ((tblk === null) ? null : xaAirOptLFabsFindFparam(bargs, ps, fvar));
    const r = ((tblk === null) ? sym("bad") : xaAirOptLFabsSbParams(bargs, ps, sb, pf, wl));
    if (al_eq(r, sym("bad"))) {
      return sym("bad");
    } else {
      return xaAirOptLFabsSbBrefs(tail(args), fvar, sb, blocks, blkidx, r);
    }
  } else if ((al_eq(xaAirVOpTag(head(args)), sym("var")) && al_equal(xaAirVOpArg1(head(args)), sb))) {
    return sym("bad");
  } else {
    return xaAirOptLFabsSbBrefs(tail(args), fvar, sb, blocks, blkidx, wl);
  }
}

/** Collects paired `(pf . val-param)` entries for every `val` param receiving `sb` in one edge argument list. */
// local
function xaAirOptLFabsSbParams(bargs: unknown, params: unknown, sb: unknown, pf: unknown, wl: unknown): unknown {
  if (((bargs === null) || (params === null))) {
    return wl;
  } else if ((al_eq(xaAirVOpTag(head(bargs)), sym("var")) && al_equal(xaAirVOpArg1(head(bargs)), sb))) {
    if (((!(pf === null)) && al_equal(xaAirVParamType(head(params)), "val"))) {
      return xaAirOptLFabsSbParams(tail(bargs), tail(params), sb, pf, cons(cons(pf, xaAirVParamName(head(params))), wl));
    } else {
      return sym("bad");
    }
  } else {
    return xaAirOptLFabsSbParams(tail(bargs), tail(params), sb, pf, wl);
  }
}

/** True when every `(fvar . sb)` pair is strictly a shadow-box phi only checked against `nil` before boxing `fvar`. */
// local
function xaAirOptLFabsShadowNilP(wl: unknown, seen: unknown, blocks: unknown, blkidx: unknown, predCnt: unknown, fuel: bigint): unknown {
  if ((wl === null)) {
    return true;
  } else if ((fuel <= 0n)) {
    return null;
  } else {
    const it = head(wl);
    const fv = head(it);
    const sb = tail(it);
    const sk = (fv + "|" + sb);
    if (seen.has(sk)) {
      return xaAirOptLFabsShadowNilP(tail(wl), seen, blocks, blkidx, predCnt, fuel);
    } else {
      const r = xaAirOptLFabsSbScan(blocks, 0n, al_len(blocks), blkidx, predCnt, fv, sb, tail(wl));
      if (al_eq(r, sym("bad"))) {
        return null;
      } else {
        return xaAirOptLFabsShadowNilP(r, mapPut(seen, sk, true), blocks, blkidx, predCnt, al_wrap((fuel - 1n)));
      }
    }
  }
}

/** Matches Pattern A (2-arm `x < 0 ? 0 - x : x` with `fcmp`-only uses) or Pattern B. */
// local
function xaAirOptLFabsMatch(blk: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, predCnt: unknown): unknown {
  const term = xaAirBlkTerm(blk);
  const ta = (
    ((!(term === null)) && al_equal(xaAirOptLicmOpstr(xaAirTermOp(term)), "br"))
      ? xaAirTermArgs(term)
      : null
  );
  const cvar = (
    ((xaListLen(ta) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, ta)), sym("blk-ref")) &&
      al_eq(xaAirVOpTag(nth(2n, ta)), sym("blk-ref")))
      ? xaAirVOpArg1(nth(0n, ta))
      : null
  );
  const insts = xaAirBlkInsts(blk);
  const ci = ((cvar === null) ? null : xaAirOptLFmmDef(insts, al_wrap((al_len(insts) - 1n)), cvar));
  const xz = xaAirOptLFabsMatchCmp(ci, "olt", valtbl, blocks);
  const tref = ((xz === null) ? null : nth(1n, ta));
  const fref = ((xz === null) ? null : nth(2n, ta));
  const tid = (
    ((!(tref === null)) && (xaAirVOpArg2(tref) === null))
      ? (blkidx.get(xaAirVOpArg1(tref)) ?? null)
      : null
  );
  const tblk = (
    ((!(tid === null)) &&
      (!(tid === xaAirBlkId(blk))) &&
      al_equal((predCnt.get(tid) ?? null), 1n) &&
      (xaAirBlkParams(al_vec_ref(blocks, tid)) === null))
      ? al_vec_ref(blocks, tid)
      : null
  );
  if ((tblk === null)) {
    return null;
  } else {
    const x = head(xz);
    const z = tail(xz);
    const tins = xaAirBlkInsts(tblk);
    const tni = al_len(tins);
    const ttm = xaAirBlkTerm(tblk);
    const tjump = (
      al_bool((!(ttm === null))) &&
      (
        al_equal(xaAirOptLicmOpstr(xaAirTermOp(ttm)), "jump") &&
        (pairp(xaAirTermArgs(ttm)) && al_eq(xaAirVOpTag(head(xaAirTermArgs(ttm))), sym("blk-ref")))
      )
    );
    const tjref = (al_truthy(tjump) ? head(xaAirTermArgs(ttm)) : null);
    const nx = (
      (al_truthy(tjump) && (tni >= 1n) && (tni <= 2n))
        ? xaAirOptLFabsFsubDst(al_vec_ref(tins, 0n), x, z)
        : null
    );
    if ((nx === null)) {
      return null;
    } else if (((tni === 1n) && al_equal(xaAirVOpArg1(tjref), xaAirVOpArg1(fref)))) {
      const pos = xaAirOptLFabsDiffPos(xaAirVOpArg2(tjref), xaAirVOpArg2(fref), nx, x, 0n, -1n);
      const jid = ((pos >= 0n) ? (blkidx.get(xaAirVOpArg1(tjref)) ?? null) : null);
      const jp = ((jid === null) ? null : nth(pos, xaAirBlkParams(al_vec_ref(blocks, jid))));
      if (((!(jp === null)) &&
        al_equal(xaAirVParamType(jp), "f64") &&
        al_truthy(xaAirOptLFabsFcmpOnlyP([xaAirVParamName(jp)], new Map(), blocks, blkidx, 64n)))) {
        return [sym("a"), x, xaAirVOpArg1(tjref), xaAirVOpArg2(fref), pos];
      } else {
        return null;
      }
    } else if ((xaAirVOpArg2(fref) === null)) {
      return xaAirOptLFabsMatchB(xaAirBlkId(blk), tid, x, z, nx, tins, tni, tjref, fref, blocks, blkidx, valtbl, predCnt);
    } else {
      return null;
    }
  }
}

/** True when `zblk`'s 1-inst shadow-box value `zb` is either `(h.const nil)` or a proven `+0.0` `(h.const (data ...))`. */
// local
function xaAirOptLFabsZboxOkP(zblk: unknown, zargs: unknown): unknown {
  if ((!(pairp(zargs) &&
    pairp(tail(zargs)) &&
    (tail(tail(zargs)) === null) &&
    al_eq(xaAirVOpTag(nth(1n, zargs)), sym("var"))))) {
    return null;
  } else {
    const zins = xaAirBlkInsts(zblk);
    const zni = al_len(zins);
    const zbv = xaAirVOpArg1(nth(1n, zargs));
    if ((!(zni === 1n))) {
      return null;
    } else {
      const i0 = al_vec_ref(zins, 0n);
      const as = xaAirInstArgs(i0);
      return (
        al_equal(xaAirSroaDst1(i0), zbv)
          ? (
            al_equal(xaAirOptLicmOpstr(xaAirInstOp(i0)), "h.const")
              ? (
                pairp(as)
                  ? (
                    al_eq(xaAirVOpTag(head(as)), sym("imm-nil"))
                      ? true
                      : (
                        al_eq(xaAirVOpTag(head(as)), sym("imm-data"))
                          ? xaAirVHasAttrP(xaAirInstAttrs(i0), "f64-zero")
                          : null
                      )
                  )
                  : null
              )
              : null
          )
          : null
      );
    }
  }
}

/** Matches Pattern B (`els_blk` testing `x == 0.0` -> `zero_blk` -> `J`) and checks NaN non-escape + shadow box. */
// local
function xaAirOptLFabsMatchB(bid: bigint, tid: bigint, x: unknown, z: unknown, nx: unknown, tins: readonly unknown[], tni: bigint, tjref: unknown, fref: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, predCnt: unknown): unknown {
  const fid = (blkidx.get(xaAirVOpArg1(fref)) ?? null);
  const fblk = (
    ((!(fid === null)) &&
      (!(fid === bid)) &&
      (!(fid === tid)) &&
      al_equal((predCnt.get(fid) ?? null), 1n) &&
      (xaAirBlkParams(al_vec_ref(blocks, fid)) === null))
      ? al_vec_ref(blocks, fid)
      : null
  );
  const fins = ((fblk === null) ? null : xaAirBlkInsts(fblk));
  const fni = ((fins === null) ? 0n : al_len(fins));
  const ftm = ((fblk === null) ? null : xaAirBlkTerm(fblk));
  const fta = (
    ((!(ftm === null)) && al_equal(xaAirOptLicmOpstr(xaAirTermOp(ftm)), "br"))
      ? xaAirTermArgs(ftm)
      : null
  );
  const eqXz = (
    ((fni >= 1n) &&
      (fni <= 2n) &&
      (xaListLen(fta) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, fta)), sym("var")))
      ? xaAirOptLFabsMatchCmp(al_vec_ref(fins, 0n), "oeq", valtbl, blocks)
      : null
  );
  const c2v = ((eqXz === null) ? null : xaAirSroaDst1(al_vec_ref(fins, 0n)));
  const zref = (
    ((!(c2v === null)) &&
      al_equal(xaAirVOpArg1(nth(0n, fta)), c2v) &&
      al_equal(head(eqXz), x) &&
      al_equal(tail(eqXz), z) &&
      al_eq(xaAirVOpTag(nth(1n, fta)), sym("blk-ref")) &&
      (xaAirVOpArg2(nth(1n, fta)) === null) &&
      al_eq(xaAirVOpTag(nth(2n, fta)), sym("blk-ref")))
      ? nth(1n, fta)
      : null
  );
  const jnm = xaAirVOpArg1(tjref);
  const zid = (
    ((!(zref === null)) && al_equal(xaAirVOpArg1(nth(2n, fta)), jnm))
      ? (blkidx.get(xaAirVOpArg1(zref)) ?? null)
      : null
  );
  const zblk = (
    ((!(zid === null)) &&
      (!(zid === bid)) &&
      (!(zid === tid)) &&
      (!(zid === fid)) &&
      al_equal((predCnt.get(zid) ?? null), 1n) &&
      (xaAirBlkParams(al_vec_ref(blocks, zid)) === null))
      ? al_vec_ref(blocks, zid)
      : null
  );
  const ztm = ((zblk === null) ? null : xaAirBlkTerm(zblk));
  const zjref = (
    ((!(ztm === null)) &&
      al_equal(xaAirOptLicmOpstr(xaAirTermOp(ztm)), "jump") &&
      pairp(xaAirTermArgs(ztm)) &&
      al_eq(xaAirVOpTag(head(xaAirTermArgs(ztm))), sym("blk-ref")))
      ? head(xaAirTermArgs(ztm))
      : null
  );
  const jid = (((!(zjref === null)) && al_equal(xaAirVOpArg1(zjref), jnm)) ? (blkidx.get(jnm) ?? null) : null);
  const jps = ((jid === null) ? null : xaAirBlkParams(al_vec_ref(blocks, jid)));
  if ((jps === null)) {
    return null;
  } else if (((tni === 1n) &&
    (fni === 1n) &&
    (al_len(xaAirBlkInsts(zblk)) === 0n) &&
    (xaListLen(jps) === 1n) &&
    al_equal(xaAirVParamType(head(jps)), "f64") &&
    al_equal(xaAirVOpArg2(tjref), [[sym("var"), nx]]) &&
    al_equal(xaAirVOpArg2(nth(2n, fta)), [[sym("var"), x]]) &&
    al_equal(xaAirVOpArg2(zjref), [[sym("var"), z]]) &&
    al_truthy(xaAirOptLFabsNoNanBlksP(blocks, 0n, al_len(blocks), xaAirVParamName(head(jps)))))) {
    return [sym("b1"), x, jnm, null, 0n];
  } else if (((tni === 2n) &&
    (fni === 2n) &&
    (al_len(xaAirBlkInsts(zblk)) === 1n) &&
    (xaListLen(jps) === 2n) &&
    al_equal(xaAirVParamType(nth(0n, jps)), "f64") &&
    al_equal(xaAirVParamType(nth(1n, jps)), "val") &&
    al_truthy((() => {
      const tn = xaAirOptLFabsNilDst(al_vec_ref(tins, 1n));
      const fn = xaAirOptLFabsNilDst(al_vec_ref(fins, 1n));
      return (
        (!(tn === null))
          ? (
            (!(fn === null))
              ? (
                al_equal(xaAirVOpArg2(tjref), [[sym("var"), nx], [sym("var"), tn]])
                  ? (
                    al_equal(xaAirVOpArg2(nth(2n, fta)), [[sym("var"), x], [sym("var"), fn]])
                      ? (
                        pairp(xaAirVOpArg2(zjref))
                          ? (
                            al_equal(head(xaAirVOpArg2(zjref)), [sym("var"), z])
                              ? xaAirOptLFabsZboxOkP(zblk, xaAirVOpArg2(zjref))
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
    })()) &&
    al_truthy(xaAirOptLFabsNoNanBlksP(blocks, 0n, al_len(blocks), xaAirVParamName(nth(0n, jps)))) &&
    al_truthy(xaAirOptLFabsShadowNilP([cons(xaAirVParamName(nth(0n, jps)), xaAirVParamName(nth(1n, jps)))], new Map(), blocks, blkidx, predCnt, 64n)))) {
    return [sym("b2"), x, jnm, null, 0n];
  } else {
    return null;
  }
}

/** Emits branchless sign-bit clear (`l.bitcast i64`, `l.and 0x7fffffffffffffff`, `l.bitcast f64`) on block `blk`. */
// local
function xaAirOptLFabsRewrite(blk: unknown, m: unknown, valtbl: unknown, taken: unknown): unknown {
  const kind = nth(0n, m);
  const x = nth(1n, m);
  const jnm = nth(2n, m);
  const vi = xaAirOptLicmFresh("fa_i", "_", 0n, valtbl, taken);
  const t1 = mapPut(taken, vi, true);
  const va = xaAirOptLicmFresh("fa_a", "_", 0n, valtbl, t1);
  const t2 = mapPut(t1, va, true);
  const vr = xaAirOptLicmFresh("fa_r", "_", 0n, valtbl, t2);
  const t3 = mapPut(t2, vr, true);
  const vn = (al_eq(kind, sym("b2")) ? xaAirOptLicmFresh("fa_n", "_", 0n, valtbl, t3) : null);
  const t4 = ((vn === null) ? t3 : mapPut(t3, vn, true));
  const i1 = xaAirMkInst(
    [[vi, "i64"]],
    "l.bitcast",
    [[sym("imm-type"), "i64"], [sym("var"), x]],
    null,
    null,
    null
  );
  const i2 = xaAirMkInst(
    [[va, "i64"]],
    "l.and",
    [[sym("var"), vi], [sym("imm-i"), 9223372036854775807n]],
    null,
    null,
    null
  );
  const i3 = xaAirMkInst(
    [[vr, "f64"]],
    "l.bitcast",
    [[sym("imm-type"), "f64"], [sym("var"), va]],
    null,
    null,
    null
  );
  const added = (
    (vn === null)
      ? [i1, i2, i3]
      : [i1, i2, i3, xaAirMkInst([[vn, "val"]], "h.const", [[sym("imm-nil")]], null, null, null)]
  );
  const jargs = (al_eq(kind, sym("a")) ? xaAirOptLFabsSetNth(nth(3n, m), nth(4n, m), [sym("var"), vr], 0n, null) : (al_eq(kind, sym("b1")) ? [[sym("var"), vr]] : [[sym("var"), vr], [sym("var"), vn]]));
  const insts = xaAirBlkInsts(blk);
  const nblk = xaAirMkBlk(
    xaAirBlkId(blk),
    xaAirBlkName(blk),
    xaAirBlkParams(blk),
    xaAirOptLicmVecAppend(insts, 0n, al_len(insts), added, null),
    xaAirMkTerm("jump", [[sym("blk-ref"), jnm, jargs]], null, null),
    xaAirBlkAttrs(blk)
  );
  return cons(nblk, t4);
}

/** Scans blocks `b..nb-1` rewriting every verified branchless `f64-abs` diamond. */
// local
function xaAirOptLFabsScan(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, valtbl: unknown, predCnt: unknown, taken: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blocks), chg);
  } else {
    const blk = al_vec_ref(blocks, b);
    const m = xaAirOptLFabsMatch(blk, blocks, blkidx, valtbl, predCnt);
    if ((m === null)) {
      return xaAirOptLFabsScan(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, predCnt, taken, cons(blk, acc), chg);
    } else {
      const rw = xaAirOptLFabsRewrite(blk, m, valtbl, taken);
      return xaAirOptLFabsScan(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, predCnt, tail(rw), cons(head(rw), acc), true);
    }
  }
}

/** Counts incoming CFG edges per block id across. */
// local
/** @unique pm: !map, -> !map */
function xaAirOptLFabsCountPreds(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, pm: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((b >= nb)) {
    return pm;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blocks, b));
    return xaAirOptLFabsCountPreds(blocks, al_wrap((b + 1n)), nb, blkidx, ((tm === null) ? pm : xaAirOptLDpCountOps(xaAirTermArgs(tm), blkidx, pm)));
  }
}

/** `-O2` branchless `f64-abs` lowering. */
export function xaAirOptLFabsFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  if (((nb < 3n) ||
    (!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)) ||
    al_truthy(xaAirOptRpoHasHcaseP(xaAirOptLicmIota(0n, nb, null), blocks)) ||
    (!(al_truthy(xaAirOptLFabsHasFcmpP(blocks, 0n, nb)))))) {
    return fn;
  } else {
    const blkidx = xaAirFnBlkidx(fn);
    const valtbl = xaAirFnValtbl(fn);
    const pc = xaAirOptLFabsCountPreds(blocks, 0n, nb, blkidx, new Map());
    const r = xaAirOptLFabsScan(blocks, 0n, nb, blkidx, valtbl, pc, new Map(), null, null);
    if ((!al_truthy(tail(r)))) {
      return fn;
    } else {
      return xaAirOptDceFn(xaAirOptPruneUnreachable(xaAirOptRebuildFn(fn, head(r))));
    }
  }
}

/** Matches a 2-instruction upper-bound check block. */
// local
function xaAirOptLUbndMatchB2(blk: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  const tm = xaAirBlkTerm(blk);
  if ((!((xaAirBlkParams(blk) === null) &&
    (al_len(insts) === 2n) &&
    (!(tm === null)) &&
    al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br")))) {
    return null;
  } else {
    const i0 = al_vec_ref(insts, 0n);
    const i1 = al_vec_ref(insts, 1n);
    const ik = xaAirSroaDst1(i0);
    const c2 = xaAirSroaDst1(i1);
    const a0 = xaAirInstArgs(i0);
    const a1 = xaAirInstArgs(i1);
    const ta = xaAirTermArgs(tm);
    if ((!((!(ik === null)) &&
      (!(c2 === null)) &&
      (xaAirInstAttrs(i0) === null) &&
      (xaAirInstAttrs(i1) === null) &&
      al_equal(xaAirOptLicmOpstr(xaAirInstOp(i0)), "l.add") &&
      al_equal(xaAirOptLicmOpstr(xaAirInstOp(i1)), "l.ult") &&
      (xaListLen(a0) === 2n) &&
      (xaListLen(a1) === 2n) &&
      (xaListLen(ta) === 3n) &&
      al_equal(nth(0n, ta), [sym("var"), c2]) &&
      al_eq(xaAirVOpTag(nth(1n, ta)), sym("blk-ref")) &&
      al_eq(xaAirVOpTag(nth(2n, ta)), sym("blk-ref")) &&
      al_equal(nth(0n, a1), [sym("var"), ik]) &&
      al_eq(xaAirVOpTag(nth(1n, a1)), sym("var"))))) {
      return null;
    } else {
      const p0 = nth(0n, a0);
      const p1 = nth(1n, a0);
      const ivk = ((al_eq(xaAirVOpTag(p0), sym("var")) && al_eq(xaAirVOpTag(p1), sym("imm-i"))) ? cons(xaAirVOpArg1(p0), xaAirVOpArg1(p1)) : ((al_eq(xaAirVOpTag(p0), sym("imm-i")) && al_eq(xaAirVOpTag(p1), sym("var"))) ? cons(xaAirVOpArg1(p1), xaAirVOpArg1(p0)) : null));
      if (((!(ivk === null)) &&
        numberp(tail(ivk)) &&
        (!f64p(tail(ivk))) &&
        al_truthy(xaAirLFixnumFits(tail(ivk))) &&
        (tail(ivk) >= 1n) &&
        (tail(ivk) <= 64n))) {
        return [head(ivk), tail(ivk), xaAirVOpArg1(nth(1n, a1)), ik, c2, nth(1n, ta), nth(2n, ta)];
      } else {
        return null;
      }
    }
  }
}

/** Fast scan: true when any block. */
// local
function xaAirOptLUbndHasCandP(blocks: readonly unknown[], b: bigint, nb: bigint): unknown {
  if ((b >= nb)) {
    return null;
  } else if ((!(xaAirOptLUbndMatchB2(al_vec_ref(blocks, b)) === null))) {
    return true;
  } else {
    return xaAirOptLUbndHasCandP(blocks, al_wrap((b + 1n)), nb);
  }
}

/** Runs the KB abstract walk on `fn` and returns its `av-m` map (`var -> (src s m lo hi)`). */
// local
function xaAirOptLRunKbAv(blocks: unknown, blkidx: unknown, valtbl: unknown): unknown {
  const rr = xaAirOptBlksRpoOpt(blocks, blkidx, null);
  const rpo = head(rr);
  const rn = tail(rr);
  const backM = xaAirOptKbBack(rpo, blocks, rn, blkidx, new Map());
  const wr = xaAirOptKbWalk(
    rpo,
    blocks,
    blkidx,
    rn,
    valtbl,
    new Map(),
    new Map(),
    new Map(),
    new Map(),
    new Map(),
    backM,
    new Map(),
    null
  );
  return head(wr);
}

/** Returns a proven non-negative upper bound `<= max-hi` from KB abstract value `(src s m lo hi)`, using. */
// local
function xaAirOptLKbNonnegHi(av: unknown, maxHi: unknown): unknown {
  if ((av === null)) {
    return null;
  } else {
    const m = nth(2n, av);
    const lo0 = nth(3n, av);
    const hi0 = nth(4n, av);
    const mOk = (numberp(m) && (al_bool((!f64p(m))) && al_bool((m >= 0n))));
    const loOk = (numberp(lo0) && al_bool((!f64p(lo0))));
    const hiOk = (numberp(hi0) && al_bool((!f64p(hi0))));
    const lo = ((al_truthy(loOk) && (lo0 >= 0n)) ? lo0 : (al_truthy(mOk) ? 0n : null));
    const hi = ((al_truthy(hiOk) && al_truthy(mOk)) ? ((hi0 < m) ? hi0 : m) : (al_truthy(hiOk) ? hi0 : (al_truthy(mOk) ? m : null)));
    if (((!(lo === null)) && (!(hi === null)) && (lo >= 0n) && (hi >= lo) && (hi <= maxHi))) {
      return hi;
    } else {
      return null;
    }
  }
}

/** Scans blocks `b..nb-1` fusing redundant `br (l.ult idx slen) B2 Trap` + `B2: br (l.ult (idx+K) slen) B_load Trap`. */
// local
function xaAirOptLUbndScan(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, valtbl: unknown, predCnt: unknown, avM: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blocks), chg);
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    const ta = (
      ((!(tm === null)) && al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br"))
        ? xaAirTermArgs(tm)
        : null
    );
    const b2id = (
      ((xaListLen(ta) === 3n) &&
        al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, ta)), sym("blk-ref")) &&
        (xaAirVOpArg2(nth(1n, ta)) === null) &&
        al_eq(xaAirVOpTag(nth(2n, ta)), sym("blk-ref")))
        ? (blkidx.get(xaAirVOpArg1(nth(1n, ta))) ?? null)
        : null
    );
    const b2 = (
      ((!(b2id === null)) && (!(b2id === b)) && al_equal((predCnt.get(b2id) ?? null), 1n))
        ? al_vec_ref(blocks, b2id)
        : null
    );
    const m2 = ((b2 === null) ? null : xaAirOptLUbndMatchB2(b2));
    const insts = xaAirBlkInsts(blk);
    const c1i = ((m2 === null) ? null : xaAirOptLFmmDefInst(xaAirVOpArg1(nth(0n, ta)), blocks, valtbl));
    const ok = (
      al_bool((!(m2 === null))) &&
      (
        al_bool((!(c1i === null))) &&
        (
          al_bool((xaAirInstAttrs(c1i) === null)) &&
          (
            al_equal(xaAirOptLicmOpstr(xaAirInstOp(c1i)), "l.ult") &&
            (
              al_equal(xaAirInstArgs(c1i), [[sym("var"), nth(0n, m2)], [sym("var"), nth(2n, m2)]]) &&
              (
                al_equal(nth(6n, m2), nth(2n, ta)) &&
                (
                  al_bool((!(xaAirOptLKbNonnegHi((avM.get(nth(0n, m2)) ?? null), 4611686018427387903n) === null))) &&
                  al_bool((!(al_truthy(xaAirOptLUbndUsedOutsideP(blocks, 0n, nb, b2id, nth(3n, m2), nth(4n, m2))))))
                )
              )
            )
          )
        )
      )
    );
    if ((!al_truthy(ok))) {
      return xaAirOptLUbndScan(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, predCnt, avM, cons(blk, acc), chg);
    } else {
      const b2i = xaAirBlkInsts(b2);
      const nblk = xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        xaAirOptLicmVecAppend(insts, 0n, al_len(insts), [al_vec_ref(b2i, 0n), al_vec_ref(b2i, 1n)], null),
        xaAirBlkTerm(b2),
        xaAirBlkAttrs(blk)
      );
      return xaAirOptLUbndScan(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, predCnt, avM, cons(nblk, acc), true);
    }
  }
}

/** True when either `v1` or `v2` (defined in block `skip-b`) is referenced in any other block. */
// local
function xaAirOptLUbndUsedOutsideP(blocks: readonly unknown[], b: bigint, nb: bigint, skipB: bigint, v1: unknown, v2: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else if ((b === skipB)) {
    return xaAirOptLUbndUsedOutsideP(blocks, al_wrap((b + 1n)), nb, skipB, v1, v2);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const ni = al_len(insts);
    const tm = xaAirBlkTerm(blk);
    const tvs = ((tm === null) ? null : xaAirOptLicmTermVars(xaAirTermArgs(tm), null));
    if ((al_truthy(xaAirOptLFabsInstsHasP(insts, 0n, ni, v1)) ||
      al_truthy(xaAirOptLFabsInstsHasP(insts, 0n, ni, v2)) ||
      al_truthy(xaAirOptLicmStrInP(v1, tvs)) ||
      al_truthy(xaAirOptLicmStrInP(v2, tvs)))) {
      return true;
    } else {
      return xaAirOptLUbndUsedOutsideP(blocks, al_wrap((b + 1n)), nb, skipB, v1, v2);
    }
  }
}

/** `-O2` KnownBits double-bounds-check fusion. */
export function xaAirOptLUbndFuseFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  if (((nb < 3n) ||
    (nb > 1500n) ||
    (!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)) ||
    al_truthy(xaAirOptRpoHasHcaseP(xaAirOptLicmIota(0n, nb, null), blocks)) ||
    (!(al_truthy(xaAirOptLUbndHasCandP(blocks, 0n, nb)))))) {
    return fn;
  } else {
    const blkidx = xaAirFnBlkidx(fn);
    const valtbl = xaAirFnValtbl(fn);
    const avM = xaAirOptLRunKbAv(blocks, blkidx, valtbl);
    const pc = xaAirOptLFabsCountPreds(blocks, 0n, nb, blkidx, new Map());
    const r = xaAirOptLUbndScan(blocks, 0n, nb, blkidx, valtbl, pc, avM, null, null);
    if ((!al_truthy(tail(r)))) {
      return fn;
    } else {
      return xaAirOptDceFn(xaAirOptPruneUnreachable(xaAirOptRebuildFn(fn, head(r))));
    }
  }
}

/** True when variable `v` is loop-invariant for header `h`. */
// local
function xaAirOptLLutInvVarP(v: unknown, h: bigint, body: unknown, largs: unknown, fx: unknown): unknown {
  const db = xaAirOptLoopDblk(v, fx);
  if ((db === null)) {
    return null;
  } else if ((!body.has(db))) {
    return true;
  } else if ((db === h)) {
    const pi = xaAirOptBwPidx(xaAirBlkParams(al_vec_ref(al_vec_ref(fx, 0n), h)), v, 0n);
    return ((!(pi === null)) ? (pairp(largs) ? xaAirOptLicmAllPassP(largs, pi, v) : null) : null);
  } else {
    return null;
  }
}

/** Matches `len-op` as a direct `l.load` of an immutable string (`'str6`) or packed-vector (`'pvec3`) length word. */
// local
function xaAirOptLLutLoadSpec(lenOp: unknown, h: bigint, body: unknown, largs: unknown, fx: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(lenOp), sym("var"))))) {
    return null;
  } else {
    const valtbl = al_vec_ref(fx, 2n);
    const ins = xaAirOptLoopDef(xaAirVOpArg1(lenOp), fx);
    const op = ((ins === null) ? "" : xaAirOptLicmOpstr(xaAirInstOp(ins)));
    const as = ((ins === null) ? null : xaAirInstArgs(ins));
    if ((al_equal(op, "l.load") &&
      (xaListLen(as) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, as))), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")))) {
      const v = xaAirVOpArg1(nth(1n, as));
      const off = xaAirVOpArg1(nth(2n, as));
      const fs = xaAirVValFacts(v, valtbl);
      if ((!(al_truthy(xaAirOptLLutInvVarP(v, h, body, largs, fx))))) {
        return null;
      } else if ((al_equal(off, 6n) && al_truthy(xaAirOptLicmStrKindP(fs)))) {
        return cons(v, sym("str6"));
      } else if ((al_equal(off, 3n) && al_truthy(xaAirOptLicmPvecKindP(fs)))) {
        return cons(v, sym("pvec3"));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Matches `len-op` as an immutable length word of a loop-invariant string (`'str6`), packed vec (`'pvec3`). */
// local
function xaAirOptLLutLenSpec(lenOp: unknown, h: bigint, body: unknown, largs: unknown, fx: unknown): unknown {
  const direct = xaAirOptLLutLoadSpec(lenOp, h, body, largs, fx);
  if ((!(direct === null))) {
    return direct;
  } else if ((!(al_eq(xaAirVOpTag(lenOp), sym("var"))))) {
    return null;
  } else {
    const ins = xaAirOptLoopDef(xaAirVOpArg1(lenOp), fx);
    const op = ((ins === null) ? "" : xaAirOptLicmOpstr(xaAirInstOp(ins)));
    const as = ((ins === null) ? null : xaAirInstArgs(ins));
    if ((al_equal(op, "l.shl") && (xaListLen(as) === 2n) && al_equal(nth(1n, as), [sym("imm-i"), 3n]))) {
      const sub = xaAirOptLLutLoadSpec(nth(0n, as), h, body, largs, fx);
      if (((!(sub === null)) && al_eq(tail(sub), sym("pvec3")))) {
        return cons(head(sub), sym("pvec3s"));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Computes KnownBits upper bound `hi >= 0` for index operand `idx-op` (including `(l.add X K)` over KB-bounded `X`). */
// local
function xaAirOptLLutIdxHi(idxOp: unknown, avM: unknown, fx: unknown, maxHi: bigint): unknown {
  if ((!(al_eq(xaAirVOpTag(idxOp), sym("var"))))) {
    return null;
  } else {
    const vn = xaAirVOpArg1(idxOp);
    const h0 = xaAirOptLKbNonnegHi((avM.get(vn) ?? null), maxHi);
    if ((!(h0 === null))) {
      return h0;
    } else {
      const ins = xaAirOptLoopDef(vn, fx);
      const op = ((ins === null) ? "" : xaAirOptLicmOpstr(xaAirInstOp(ins)));
      const as = ((ins === null) ? null : xaAirInstArgs(ins));
      if ((al_equal(op, "l.add") && (xaListLen(as) === 2n))) {
        const p0 = nth(0n, as);
        const p1 = nth(1n, as);
        const vk = ((al_eq(xaAirVOpTag(p0), sym("var")) && al_eq(xaAirVOpTag(p1), sym("imm-i"))) ? cons(xaAirVOpArg1(p0), xaAirVOpArg1(p1)) : ((al_eq(xaAirVOpTag(p0), sym("imm-i")) && al_eq(xaAirVOpTag(p1), sym("var"))) ? cons(xaAirVOpArg1(p1), xaAirVOpArg1(p0)) : null));
        const hx = (
          ((!(vk === null)) &&
            numberp(tail(vk)) &&
            (!f64p(tail(vk))) &&
            al_truthy(xaAirLFixnumFits(tail(vk))) &&
            (tail(vk) >= 0n) &&
            (tail(vk) <= 65536n))
            ? xaAirOptLKbNonnegHi((avM.get(head(vk)) ?? null), maxHi)
            : null
        );
        if (((!(hx === null)) && ((hx + tail(vk)) <= maxHi))) {
          return (hx + tail(vk));
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }
}

/** Collects KnownBits-bounded LUT bounds-check blocks in `bids` grouped by `container|form -> (v form umax bids)`. */
// local
function xaAirOptLLutCollect(bids: unknown, h: bigint, body: unknown, largs: unknown, fx: unknown, avM: unknown, grp: unknown): unknown {
  if ((bids === null)) {
    return grp;
  } else {
    const b = head(bids);
    const blk = al_vec_ref(al_vec_ref(fx, 0n), b);
    const tm = xaAirBlkTerm(blk);
    const ta = (
      ((!(tm === null)) && al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br"))
        ? xaAirTermArgs(tm)
        : null
    );
    const ci = (
      ((xaListLen(ta) === 3n) &&
        al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, ta)), sym("blk-ref")) &&
        al_eq(xaAirVOpTag(nth(2n, ta)), sym("blk-ref")) &&
        (!(al_equal(xaAirVOpArg1(nth(1n, ta)), xaAirVOpArg1(nth(2n, ta))))))
        ? xaAirOptLoopDef(xaAirVOpArg1(nth(0n, ta)), fx)
        : null
    );
    const cas = (
      ((!(ci === null)) &&
        (xaAirInstAttrs(ci) === null) &&
        al_equal(xaAirOptLicmOpstr(xaAirInstOp(ci)), "l.ult"))
        ? xaAirInstArgs(ci)
        : null
    );
    const ls = ((xaListLen(cas) === 2n) ? xaAirOptLLutLenSpec(nth(1n, cas), h, body, largs, fx) : null);
    const hi = (
      (ls === null)
        ? null
        : xaAirOptLLutIdxHi(nth(0n, cas), avM, fx, (al_eq(tail(ls), sym("pvec3s")) ? 8388608n : 1048576n))
    );
    if ((hi === null)) {
      return xaAirOptLLutCollect(tail(bids), h, body, largs, fx, avM, grp);
    } else {
      const gk = (head(ls) + "|" + al_str(tail(ls)));
      const old = (grp.get(gk) ?? null);
      const ne = (
        (old === null)
          ? [head(ls), tail(ls), hi, [b]]
          : [head(ls), tail(ls), ((hi > nth(2n, old)) ? hi : nth(2n, old)), cons(b, nth(3n, old))]
      );
      return xaAirOptLLutCollect(tail(bids), h, body, largs, fx, avM, mapPut(grp, gk, ne));
    }
  }
}

/** Versions one natural loop header `h` for KnownBits-bounded LUT bounds checks, returning `new-fn` or nil. */
// local
function xaAirOptLLutTryHdr(h: unknown, fn: unknown, fx: unknown, avM: unknown): unknown {
  const blocks = al_vec_ref(fx, 0n);
  const predsM = al_vec_ref(fx, 3n);
  const latches = ((al_vec_ref(fx, 6n)).get(h) ?? null);
  const body = xaAirOptLicmBodyWl(latches, mapPut(new Map(), h, true), predsM, al_vec_ref(fx, 7n));
  const bids = xaAirOptLicmBodyOrder(al_vec_ref(fx, 4n), body, null);
  const outs = xaAirOptLicmOutsidePreds((predsM.get(h) ?? null), body, null);
  const hname = xaAirBlkName(al_vec_ref(blocks, h));
  const pre = ((pairp(outs) && (tail(outs) === null)) ? head(outs) : null);
  if (((pre === null) || (xaListLen(bids) > 160n) || (stringFind(hname, "_lut", 0n) >= 0n))) {
    return null;
  } else {
    const lp = [h, body, bids, head(latches), pre, hname, null, null];
    const rg = xaAirOptLoopRegion(lp, fx);
    const defs = xaAirOptLoopDefs(tail(rg), blocks, new Map());
    const outUs = mapKeys(xaAirOptLoopOutUses(blocks, 0n, al_len(blocks), head(rg), defs, new Map()));
    if ((!(outUs === null))) {
      return null;
    } else {
      const largs = xaAirOptLicmEdgeArgs(latches, blocks, hname, null);
      const grp = xaAirOptLLutCollect(bids, h, body, largs, fx, avM, new Map());
      const gs = xaAirOptLLutPickGroups(mapKeys(grp), grp, null, 0n, 0n);
      if ((gs === null)) {
        return null;
      } else {
        const ckBids = xaAirOptLLutAllBids(gs, null);
        const dk = xaAirOptLoopDisp(lp, fx, new Map());
        const am = al_vec_ref(dk, 2n);
        const ms0 = xaAirOptLoopMs(al_vec_ref(dk, 3n));
        const ok = xaAirOptLLutEmitConds(gs, am, ms0, null, fx);
        const cl = xaAirOptLoopClone(
          xaAirOptLoopCurBlks(tail(rg), new Map(), blocks, null),
          fx,
          "_lut",
          al_vec_ref(tail(ok), 1n)
        );
        const bmap = al_vec_ref(cl, 1n);
        const cblks = xaAirOptLoopForce(al_vec_ref(cl, 0n), ckBids, blocks, bmap, 1n);
        const fh = (bmap.get(hname) ?? null);
        const dps = xaAirOptLoopParamVars(al_vec_ref(dk, 1n), null);
        const dterm = xaAirMkTerm("br", [head(ok), [sym("blk-ref"), fh, dps], [sym("blk-ref"), hname, dps]], null, null);
        const dblk = xaAirOptLoopDispBlk(dk, tail(ok), dterm);
        const nfn = xaAirOptLoopAssemble(fn, fx, lp, new Map(), cons(dblk, cblks), al_vec_ref(dk, 0n));
        if (al_truthy(xaAirOptLoopFnOkP(nfn))) {
          return nfn;
        } else {
          return null;
        }
      }
    }
  }
}

/** Walks loop headers trying LUT versioning; canonicalizes an entry header (block 0) on demand. */
// local
function xaAirOptLLutLoopHdrs(hdrs: unknown, fn: unknown, fx: unknown, avM: unknown): unknown {
  if ((hdrs === null)) {
    return null;
  } else {
    const h = head(hdrs);
    if ((h === 0n)) {
      const fn1 = xaAirOptLoopCanonEntry(fn, fx);
      const fx1 = xaAirOptLoopFcx(fn1);
      if ((fx1 === null)) {
        return null;
      } else {
        const av1 = xaAirOptLRunKbAv(al_vec_ref(fx1, 0n), al_vec_ref(fx1, 1n), al_vec_ref(fx1, 2n));
        const r = xaAirOptLLutTryHdr(1n, fn1, fx1, av1);
        if ((!(r === null))) {
          return r;
        } else {
          return xaAirOptLLutLoopHdrs(tail(hdrs), fn, fx, avM);
        }
      }
    } else {
      const r = xaAirOptLLutTryHdr(h, fn, fx, avM);
      if ((!(r === null))) {
        return r;
      } else {
        return xaAirOptLLutLoopHdrs(tail(hdrs), fn, fx, avM);
      }
    }
  }
}

/** `-O2` KnownBits-bounded LUT loop versioning. */
export function xaAirOptLLutBceFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const blkidx = xaAirFnBlkidx(fn);
  if (((nb < 3n) ||
    (nb > 250n) ||
    (blkidx === null) ||
    (!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    (!(al_truthy(xaAirOptLicmHasRetreatP(blocks, 0n, nb, blkidx)))) ||
    al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)) ||
    al_truthy(xaAirOptRpoHasHcaseP(xaAirOptLicmIota(0n, nb, null), blocks)) ||
    (!(al_truthy(xaAirOptBwHasChecksP(blocks, 0n, 3n)))))) {
    return fn;
  } else {
    const fx = xaAirOptLoopFcx(fn);
    if ((fx === null)) {
      return fn;
    } else {
      const avM = xaAirOptLRunKbAv(al_vec_ref(fx, 0n), al_vec_ref(fx, 1n), al_vec_ref(fx, 2n));
      const hdrs = xaAirOptLicmHeaders(al_vec_ref(fx, 4n), al_vec_ref(fx, 6n), null);
      const r = xaAirOptLLutLoopHdrs(hdrs, fn, fx, avM);
      if ((r === null)) {
        return fn;
      } else {
        return xaAirOptLFnCore(r);
      }
    }
  }
}

/** Pre-loop `-O2` AIR-L passes (branchless `f64-abs`, KB double-bounds-check fusion, KB LUT loop versioning). */
export function xaAirOptLO2Pre(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return xaAirOptLLutBceFn(xaAirOptLUbndFuseFn(xaAirOptLFabsFn(fn)));
  }
}

/** Post-loop `-O2` AIR-L passes (shift-through-bitwise factoring, 2-result `*.ovf` CSE, `l.loadx`/`l.storex` disp fold). */
export function xaAirOptLO2Post(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    return xaAirOptLDemandedMaskFn(xaAirOptLIdxDispFn(xaAirOptLOvfCseFn(xaAirOptLShlFactorFn(xaAirOptLNormIdxFn(fn)))));
  }
}

/** Extracts a single verified scalar/container fact ("fix" or (kind K)) from a `ret` operand, else nil. */
// local
function xaAirOptHMvOpFact(opnd: unknown, valtbl: unknown): unknown {
  const tag = xaAirVOpTag(opnd);
  if (al_eq(tag, sym("imm-i"))) {
    const v = xaAirVOpArg1(opnd);
    if ((numberp(v) && (!f64p(v)) && al_truthy(xaAirLFixnumFits(v)))) {
      return "fix";
    } else {
      return null;
    }
  } else if ((al_eq(tag, sym("imm-sym")) || al_eq(tag, sym("imm-t")))) {
    return ["kind", "symbol"];
  } else if (al_eq(tag, sym("var"))) {
    return xaAirOptHMvPickFact(xaAirVValFacts(xaAirVOpArg1(opnd), valtbl));
  } else {
    return null;
  }
}

/** Picks "fix" or a concrete container `(kind K)` from a verified AIR fact list, else nil. */
// local
function xaAirOptHMvPickFact(fl: unknown): unknown {
  if ((fl === null)) {
    return null;
  } else if (al_equal(head(fl), "fix")) {
    return "fix";
  } else if ((pairp(head(fl)) &&
    al_equal(head(head(fl)), "kind") &&
    pairp(tail(head(fl))) &&
    al_truthy(xaAirOptLicmStrInP(
      nth(1n, head(fl)),
      [
        "string",
        "map",
        "vec",
        "f64-vec",
        "i64-vec",
        "i32-vec",
        "f32-vec",
        "u8-vec",
        "strbuf",
        "pair",
        "symbol"
      ]
    )))) {
    return head(fl);
  } else {
    return xaAirOptHMvPickFact(tail(fl));
  }
}

/** Lattice meet of two slot facts ('top = seed, nil = unknown, else exact fact match). */
// local
function xaAirOptHMvMeet1(a: unknown, b: unknown): unknown {
  if (al_eq(a, sym("top"))) {
    return b;
  } else if (al_eq(b, sym("top"))) {
    return a;
  } else if (((a === null) || (b === null))) {
    return null;
  } else if (al_equal(a, b)) {
    return a;
  } else {
    return null;
  }
}

/** Elementwise meet of two equal-length slot fact lists. */
// local
function xaAirOptHMvMeet(xs: unknown, ys: unknown, acc: unknown): unknown {
  if (((xs === null) || (ys === null))) {
    return reverse(acc);
  } else {
    return xaAirOptHMvMeet(tail(xs), tail(ys), cons(xaAirOptHMvMeet1(head(xs), head(ys)), acc));
  }
}

/** Extracts per-slot facts for a `ret` operand list of length `nrets`. */
// local
function xaAirOptHMvRetArgs(args: unknown, valtbl: unknown, i: bigint, nrets: bigint, acc: unknown): unknown {
  if ((i >= nrets)) {
    return reverse(acc);
  } else {
    const a = ((i < xaListLen(args)) ? nth(i, args) : null);
    return xaAirOptHMvRetArgs(args, valtbl, al_wrap((i + 1n)), nrets, cons(((a === null) ? null : xaAirOptHMvOpFact(a, valtbl)), acc));
  }
}

/** Per-slot facts for one returning terminator (`ret` or direct `tailcall`/`tailcall.u`), else nil. */
// local
function xaAirOptHMvTermFacts(term: unknown, valtbl: unknown, fm: unknown, nrets: bigint): unknown {
  const op = al_str(xaAirTermOp(term));
  const args = xaAirTermArgs(term);
  if (al_equal(op, "ret")) {
    return xaAirOptHMvRetArgs(args, valtbl, 0n, nrets, null);
  } else if ((al_equal(op, "tailcall") || al_equal(op, "tailcall.u"))) {
    const cn = (
      (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
        ? al_str(xaAirVOpArg1(head(args)))
        : null
    );
    const entry = ((cn === null) ? null : (fm.get(cn) ?? null));
    if (((!(entry === null)) && (xaListLen(entry) === nrets))) {
      return entry;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Visits blocks `b..nb-1` of one function meeting per-slot facts across returning exits (`trap` never returns). */
// local
function xaAirOptHMvVisitBlks(blocks: readonly unknown[], b: bigint, nb: bigint, valtbl: unknown, fm: unknown, nrets: bigint, acc: unknown): unknown {
  if ((b >= nb)) {
    if ((acc === null)) {
      return xaAirOptHMkbs(nrets, null, null);
    } else {
      return acc;
    }
  } else {
    const term = xaAirBlkTerm(al_vec_ref(blocks, b));
    const op = ((term === null) ? null : al_str(xaAirTermOp(term)));
    if (((op === null) ||
      al_equal(op, "jump") ||
      al_equal(op, "br") ||
      al_equal(op, "switch") ||
      al_equal(op, "trap"))) {
      return xaAirOptHMvVisitBlks(blocks, al_wrap((b + 1n)), nb, valtbl, fm, nrets, acc);
    } else if ((al_equal(op, "ret") || al_equal(op, "tailcall") || al_equal(op, "tailcall.u"))) {
      const this_ = xaAirOptHMvTermFacts(term, valtbl, fm, nrets);
      const this2 = ((this_ === null) ? xaAirOptHMkbs(nrets, null, null) : this_);
      const nacc = ((acc === null) ? this2 : xaAirOptHMvMeet(acc, this2, null));
      return xaAirOptHMvVisitBlks(blocks, al_wrap((b + 1n)), nb, valtbl, fm, nrets, nacc);
    } else {
      return xaAirOptHMkbs(nrets, null, null);
    }
  }
}

/** Seeds GFP map with `'top` per slot for every local multi-value function lacking `dynamic-ret`. */
// local
/** @unique acc: !map, -> !map */
function xaAirOptHMvInit(funcs: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((funcs === null)) {
    return acc;
  } else {
    const fn = head(funcs);
    const nrets = xaListLen(xaAirFnRets(fn));
    return xaAirOptHMvInit(tail(funcs), (
      ((nrets >= 2n) && (!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "dynamic-ret")))))
        ? mapPut(acc, xaAirFnName(fn), xaAirOptHMkbs(nrets, sym("top"), null))
        : acc
    ));
  }
}

/** One GFP iteration over multi-value functions `funcs`. */
// local
/** @unique acc: !map */
function xaAirOptHMvIter(funcs: unknown, acc: ReadonlyMap<unknown, unknown>, chg: unknown, prev: unknown): unknown {
  if ((funcs === null)) {
    return cons(acc, chg);
  } else {
    const fn = head(funcs);
    const name = xaAirFnName(fn);
    const nrets = xaListLen(xaAirFnRets(fn));
    if ((!prev.has(name))) {
      return xaAirOptHMvIter(tail(funcs), acc, chg, prev);
    } else {
      const blks = xaAirFnBlocks(fn);
      const bs = xaAirOptHMvVisitBlks(blks, 0n, al_len(blks), xaAirFnValtbl(fn), prev, nrets, null);
      return xaAirOptHMvIter(tail(funcs), mapPut(acc, name, bs), (al_truthy(chg) ? chg : al_bool((!(al_equal((prev.get(name) ?? null), bs))))), prev);
    }
  }
}

/** Replaces any unconverged `'top` slot with nil and reports whether any slot holds a concrete fact. */
// local
function xaAirOptHMvCleanSlots(xs: unknown, acc: unknown, any: unknown): unknown {
  if ((xs === null)) {
    if (al_truthy(any)) {
      return reverse(acc);
    } else {
      return null;
    }
  } else {
    const v = (al_eq(head(xs), sym("top")) ? null : head(xs));
    return xaAirOptHMvCleanSlots(tail(xs), cons(v, acc), (al_truthy(any) ? any : al_bool((!(v === null)))));
  }
}

/** Filters converged GFP map `m` to entries with at least one proven slot fact. */
// local
/** @unique acc: !map, -> !map */
function xaAirOptHMvPrune(ks: unknown, m: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((ks === null)) {
    return acc;
  } else {
    const cs = xaAirOptHMvCleanSlots((m.get(head(ks)) ?? null), null, null);
    return xaAirOptHMvPrune(tail(ks), m, ((cs === null) ? acc : mapPut(acc, head(ks), cs)));
  }
}

/** Bounded GFP (<=8 sweeps) computing verified per-slot return facts for local multi-value functions. */
// local
function xaAirOptHMvFp(funcs: unknown, prev: unknown, iter: bigint): unknown {
  if ((iter >= 8n)) {
    return null;
  } else {
    const r = xaAirOptHMvIter(funcs, new Map(), null, prev);
    if ((!al_truthy(tail(r)))) {
      const p = xaAirOptHMvPrune(mapKeys(head(r)), head(r), new Map());
      if ((al_len(p) > 0n)) {
        return p;
      } else {
        return null;
      }
    } else {
      return xaAirOptHMvFp(funcs, head(r), al_wrap((iter + 1n)));
    }
  }
}

/** Attaches `-O2` multi-value return-slot facts onto `literals` under key `'mv-fix-m` when `loop-opt` fns exist. */
export function xaAirOptHMvAttachLiterals(literals: unknown, funcs: unknown): unknown {
  if ((!al_truthy(xaAirOptParAnyLoopOptP(funcs)))) {
    return literals;
  } else {
    const init = xaAirOptHMvInit(funcs, new Map());
    if ((al_len(init) === 0n)) {
      return literals;
    } else {
      const mvM = xaAirOptHMvFp(funcs, init, 0n);
      if ((mvM === null)) {
        return literals;
      } else {
        return mapPut(((literals === null) ? new Map() : literals), sym("mv-fix-m"), mvM);
      }
    }
  }
}

/** True when `insts[i..n)` contains a direct multi-value `call` targeting a callee in `mv-m`. */
// local
function xaAirOptHMvInstsHasCallP(insts: readonly unknown[], i: bigint, n: bigint, mvM: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirInstOp(ins);
    const opstr = (stringp(op) ? op : al_str(op));
    const dsts = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    if ((al_equal(opstr, "call") &&
      pairp(dsts) &&
      pairp(tail(dsts)) &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
      (!(al_truthy(xaAirVHasAttrP(xaAirInstAttrs(ins), "ret-guard")))) &&
      mvM.has(al_str(xaAirVOpArg1(head(args)))))) {
      return true;
    } else {
      return xaAirOptHMvInstsHasCallP(insts, al_wrap((i + 1n)), n, mvM);
    }
  }
}

/** True when any block in `blocks[b..nb)` calls a multi-value callee in `mv-m`. */
// local
function xaAirOptHMvBlksHasCallP(blocks: readonly unknown[], b: bigint, nb: bigint, mvM: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    if (al_truthy(xaAirOptHMvInstsHasCallP(insts, 0n, al_len(insts), mvM))) {
      return true;
    } else {
      return xaAirOptHMvBlksHasCallP(blocks, al_wrap((b + 1n)), nb, mvM);
    }
  }
}

/** Applies multi-value return-slot fact narrowing to every `loop-opt` caller in `funcs` with a call into `mv-m`. */
// local
function xaAirOptHMvStampLoop(funcs: unknown, orig: unknown, mvM: unknown, acc: unknown, chg: unknown): unknown {
  if ((funcs === null)) {
    if (al_truthy(chg)) {
      return reverse(acc);
    } else {
      return orig;
    }
  } else {
    const fn = head(funcs);
    const blks = xaAirFnBlocks(fn);
    const hit = (
      al_truthy(xaAirOptLicmTagP(xaAirFnAttrs(fn), "loop-opt"))
        ? (
          (!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "h-final"))))
            ? xaAirOptHMvBlksHasCallP(blks, 0n, al_len(blks), mvM)
            : null
        )
        : null
    );
    if ((!al_truthy(hit))) {
      return xaAirOptHMvStampLoop(tail(funcs), orig, mvM, cons(fn, acc), chg);
    } else {
      const pt = xaAirOptHPassthruCore(blks);
      const fr = xaAirOptHFactsWithRpoMv(head(pt), xaAirFnBlkidx(fn), mvM);
      const fchg = al_or(tail(pt), () => nth(1n, fr));
      const nfn = (al_truthy(fchg) ? xaAirOptRebuildFn(fn, nth(0n, fr)) : fn);
      return xaAirOptHMvStampLoop(tail(funcs), orig, mvM, cons(nfn, acc), (al_truthy(chg) ? chg : fchg));
    }
  }
}

/** Runs intra-function AIR-H fact narrowing on multi-value candidate callees in `init` so `h.fx.*` results. */
// local
function xaAirOptHMvPrefactLoop(funcs: unknown, orig: unknown, init: unknown, acc: unknown, chg: unknown): unknown {
  if ((funcs === null)) {
    if (al_truthy(chg)) {
      return reverse(acc);
    } else {
      return orig;
    }
  } else {
    const fn = head(funcs);
    const hit = (
      init.has(xaAirFnName(fn))
        ? (
          al_truthy(xaAirOptLicmTagP(xaAirFnAttrs(fn), "loop-opt"))
            ? al_bool((!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "h-final")))))
            : null
        )
        : null
    );
    if ((!al_truthy(hit))) {
      return xaAirOptHMvPrefactLoop(tail(funcs), orig, init, cons(fn, acc), chg);
    } else {
      const pt = xaAirOptHPassthruCore(xaAirFnBlocks(fn));
      const fr = xaAirOptHFactsWithRpoMv(head(pt), xaAirFnBlkidx(fn), null);
      const fchg = al_or(tail(pt), () => nth(1n, fr));
      const nfn = (al_truthy(fchg) ? xaAirOptRebuildFn(fn, nth(0n, fr)) : fn);
      return xaAirOptHMvPrefactLoop(tail(funcs), orig, init, cons(nfn, acc), (al_truthy(chg) ? chg : fchg));
    }
  }
}

/** Module-level `-O2` multi-value return-slot fact propagation for native pipelines. */
export function xaAirOptHMvStampFns(funcs: unknown): unknown {
  if ((!al_truthy(xaAirOptParAnyLoopOptP(funcs)))) {
    return funcs;
  } else {
    const init = xaAirOptHMvInit(funcs, new Map());
    if ((al_len(init) === 0n)) {
      return funcs;
    } else {
      const funcs1 = xaAirOptHMvPrefactLoop(funcs, funcs, init, null, null);
      const mvM = xaAirOptHMvFp(funcs1, init, 0n);
      if ((mvM === null)) {
        return funcs1;
      } else {
        return xaAirOptHMvStampLoop(funcs1, funcs1, mvM, null, null);
      }
    }
  }
}

/** Extracts the module multi-value return-slot fact map for `fn` when `fn` carries `loop-opt`, else nil. */
export function xaAirOptHMvMapOf(fn: unknown, literals: unknown): unknown {
  if (((!(literals === null)) && al_truthy(xaAirOptLicmTagP(xaAirFnAttrs(fn), "loop-opt")))) {
    return (literals.get(sym("mv-fix-m")) ?? null);
  } else {
    return null;
  }
}

/** Seeds `fm` with verified per-slot facts for `val` destinations of a direct multi-value `call`. */
export function xaAirOptHMvSeedLoop(dsts: unknown, fs: unknown, fm: unknown): unknown {
  if (((dsts === null) || (fs === null))) {
    return fm;
  } else {
    const d = head(dsts);
    const f = head(fs);
    const nfm = (
      ((!(f === null)) && al_equal(xaAirVDstType(d), "val"))
        ? xaAirOptFmapAdd(fm, xaAirVDstName(d), f)
        : fm
    );
    return xaAirOptHMvSeedLoop(tail(dsts), tail(fs), nfm);
  }
}

/** Enriches `fm` with verified return-slot facts when `opstr` is a direct multi-value `call` in `mv-m`. */
export function xaAirOptHMvSeedFm(opstr: unknown, dsts: unknown, args: unknown, attrs: unknown, mvM: unknown, fm: unknown): unknown {
  if (((!(mvM === null)) &&
    al_equal(opstr, "call") &&
    pairp(dsts) &&
    pairp(tail(dsts)) &&
    pairp(args) &&
    al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
    (!(al_truthy(xaAirVHasAttrP(attrs, "ret-guard")))))) {
    const fs = (mvM.get(al_str(xaAirVOpArg1(head(args)))) ?? null);
    if ((pairp(fs) && (xaListLen(fs) === xaListLen(dsts)))) {
      return xaAirOptHMvSeedLoop(dsts, fs, fm);
    } else {
      return fm;
    }
  } else {
    return fm;
  }
}

/** Rewrite `(l.sar (l.add x (i 8*k)) (i 3))` -> `(l.add idx0 (i k))` inside one block when `x` is proven. */
// local
function xaWordLFoldSarInsts(insts: readonly unknown[], i: bigint, n: bigint, xnm: unknown, maxC: bigint, idx0: unknown, addM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts), idx0, addM, chg];
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const dsts = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    const dn = (
      (pairp(dsts) && (tail(dsts) === null) && al_equal(al_str(xaAirVDstType(head(dsts))), "i64"))
        ? xaAirVDstName(head(dsts))
        : null
    );
    if (((!(dn === null)) &&
      al_equal(op, "l.sar") &&
      (xaListLen(args) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) &&
      al_equal(nth(1n, args), [sym("imm-i"), 3n]))) {
      const sn = xaAirVOpArg1(nth(0n, args));
      if (al_equal(sn, xnm)) {
        return xaWordLFoldSarInsts(insts, al_wrap((i + 1n)), n, xnm, maxC, ((idx0 === null) ? dn : idx0), addM, cons(ins, acc), chg);
      } else if (((!(idx0 === null)) && addM.has(sn))) {
        const nins = xaAirMkInst(
          dsts,
          "l.add",
          [[sym("var"), idx0], [sym("imm-i"), al_div((addM.get(sn) ?? null), 8n)]],
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        );
        return xaWordLFoldSarInsts(insts, al_wrap((i + 1n)), n, xnm, maxC, idx0, addM, cons(nins, acc), true);
      } else {
        return xaWordLFoldSarInsts(insts, al_wrap((i + 1n)), n, xnm, maxC, idx0, addM, cons(ins, acc), chg);
      }
    } else if (((!(dn === null)) &&
      al_equal(op, "l.add") &&
      (xaListLen(args) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, args)), xnm) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")))) {
      const c = xaAirVOpArg1(nth(1n, args));
      if ((numberp(c) && (!f64p(c)) && (c > 0n) && (c <= maxC) && (al_mod(c, 8n) === 0n))) {
        return xaWordLFoldSarInsts(insts, al_wrap((i + 1n)), n, xnm, maxC, idx0, mapPut(addM, dn, c), cons(ins, acc), chg);
      } else {
        return xaWordLFoldSarInsts(insts, al_wrap((i + 1n)), n, xnm, maxC, idx0, addM, cons(ins, acc), chg);
      }
    } else {
      return xaWordLFoldSarInsts(insts, al_wrap((i + 1n)), n, xnm, maxC, idx0, addM, cons(ins, acc), chg);
    }
  }
}

/** Unroll factor of a canonical call/store/trap-free loop. */
export function xaWordLoopUnrollFactor(bids: unknown, blocks: unknown, n: bigint, sum_2: unknown, lp: unknown, fx: unknown): unknown {
  const nb = xaListLen(bids);
  if (((nb > 4n) ||
    al_truthy(nth(0n, sum_2)) ||
    al_truthy(nth(1n, sum_2)) ||
    al_truthy(nth(2n, sum_2)))) {
    return 0n;
  } else if ((!(al_truthy(xaAirOptLoopNoColdP(bids, blocks))))) {
    return 0n;
  } else if ((!(al_truthy(xaAirOptLoopClosedP(bids, al_vec_ref(lp, 0n), al_vec_ref(lp, 1n), blocks, al_vec_ref(fx, 1n)))))) {
    return 0n;
  } else if (((n <= 10n) || ((nb <= 2n) && (n <= 12n)))) {
    return 4n;
  } else if (((n <= 16n) || ((nb <= 2n) && (n <= 36n)))) {
    return 2n;
  } else {
    return 0n;
  }
}

/** Walk single-predecessor unrolled chain starting at `b`, folding `(l.sar (l.add x 8*m) 3)` for `0 < 8*m <= max-c`. */
// local
function xaWordLUnrollSarChain(b: unknown, blocks: unknown, blkidx: unknown, inCnt: unknown, xnm: unknown, maxC: bigint, idx0: unknown, addM: unknown, bm: unknown, chg: unknown): unknown {
  const blk = al_vec_ref(blocks, b);
  const insts = xaAirBlkInsts(blk);
  const r = xaWordLFoldSarInsts(insts, 0n, al_len(insts), xnm, maxC, idx0, addM, null, null);
  const nbm = (
    al_truthy(nth(3n, r))
      ? mapPut(bm, b, xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        nth(0n, r),
        xaAirBlkTerm(blk),
        xaAirBlkAttrs(blk)
      ))
      : bm
  );
  const term = xaAirBlkTerm(blk);
  const nxt = (
    ((!(term === null)) &&
      al_equal(al_str(xaAirTermOp(term)), "jump") &&
      pairp(xaAirTermArgs(term)) &&
      al_eq(xaAirVOpTag(head(xaAirTermArgs(term))), sym("blk-ref")))
      ? (blkidx.get(xaAirVOpArg1(head(xaAirTermArgs(term)))) ?? null)
      : null
  );
  if ((numberp(nxt) && (!(nxt === b)) && al_equal((inCnt.get(nxt) ?? null), 1n) && (!nbm.has(nxt)))) {
    return xaWordLUnrollSarChain(nxt, blocks, blkidx, inCnt, xnm, maxC, nth(1n, r), nth(2n, r), nbm, (al_truthy(chg) ? chg : nth(3n, r)));
  } else {
    return cons(nbm, (al_truthy(chg) ? chg : nth(3n, r)));
  }
}

/** Scan `blocks` for unroll-guard `lv_lm = l.sub lim k` definitions (`var -> (lim k)`) and block in-degrees. */
// local
function xaWordLUnrollScanLm(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, lmM: unknown, inCnt: unknown): unknown {
  if ((b >= nb)) {
    return cons(lmM, inCnt);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const lm1 = xaWordLUnrollScanLmInsts(insts, 0n, al_len(insts), lmM);
    const term = xaAirBlkTerm(blk);
    const ic1 = ((term === null) ? inCnt : xaWordLUnrollIncRefs(xaAirTermArgs(term), blkidx, inCnt));
    return xaWordLUnrollScanLm(blocks, al_wrap((b + 1n)), nb, blkidx, lm1, ic1);
  }
}

/** Collect `lv_lm = l.sub lim k` instructions (positive 8-aligned `k`) inside one block. */
// local
function xaWordLUnrollScanLmInsts(insts: readonly unknown[], i: bigint, n: bigint, lmM: unknown): unknown {
  if ((i >= n)) {
    return lmM;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const dsts = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    if ((al_equal(op, "l.sub") &&
      pairp(dsts) &&
      (tail(dsts) === null) &&
      (xaListLen(args) === 2n) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
      al_truthy((() => {
        const c = xaAirVOpArg1(nth(1n, args));
        return (numberp(c) && (al_bool((!f64p(c))) && (al_bool((c > 0n)) && al_bool((al_mod(c, 8n) === 0n)))));
      })()))) {
      return xaWordLUnrollScanLmInsts(insts, al_wrap((i + 1n)), n, mapPut(lmM, xaAirVDstName(head(dsts)), [nth(0n, args), xaAirVOpArg1(nth(1n, args))]));
    } else {
      return xaWordLUnrollScanLmInsts(insts, al_wrap((i + 1n)), n, lmM);
    }
  }
}

/** Increment target block in-degree counts across a terminator's operand list (including `sw-arm` nested `blk-ref`s). */
// local
function xaWordLUnrollIncRefs(ops: unknown, blkidx: unknown, inCnt: unknown): unknown {
  if ((ops === null)) {
    return inCnt;
  } else {
    const a = head(ops);
    if ((pairp(a) && al_eq(head(a), sym("blk-ref")))) {
      const id = (blkidx.get(nth(1n, a)) ?? null);
      if (numberp(id)) {
        return xaWordLUnrollIncRefs(tail(ops), blkidx, mapPut(inCnt, id, al_wrap(((inCnt.has(id) ? (inCnt.get(id) ?? null) : 0n) + 1n))));
      } else {
        return xaWordLUnrollIncRefs(tail(ops), blkidx, inCnt);
      }
    } else if ((pairp(a) && al_eq(head(a), sym("sw-arm")) && pairp(tail(a)) && pairp(tail(tail(a))))) {
      return xaWordLUnrollIncRefs(cons(nth(2n, a), tail(ops)), blkidx, inCnt);
    } else {
      return xaWordLUnrollIncRefs(tail(ops), blkidx, inCnt);
    }
  }
}

/** True when `cur` (the true target of `br (l.lt lv_lm lim)`) exclusively dominates `tgt` via single-pred `jump`. */
// local
function xaWordLUnrollGuardReachesP(cur: unknown, tgt: unknown, tbid: unknown, blocks: unknown, blkidx: unknown, inCnt: unknown, fuel: bigint): unknown {
  if ((cur === tgt)) {
    const inc = (inCnt.get(tgt) ?? null);
    return (
      al_equal(inc, 1n) ||
      (
        al_equal(inc, 2n) &&
        (
          numberp(tbid) &&
          (
            al_bool((!(tbid === tgt))) &&
            al_bool((!(xaWordLoopPairChain(tbid, blocks, blkidx, inCnt, xaAirBlkName(al_vec_ref(blocks, tgt)), null, new Map(), 8n) === null)))
          )
        )
      )
    );
  } else if (((fuel <= 0n) || (!(al_equal((inCnt.get(cur) ?? null), 1n))))) {
    return null;
  } else {
    const bt = xaAirBlkTerm(al_vec_ref(blocks, cur));
    const bref = (
      ((!(bt === null)) &&
        al_equal(al_str(xaAirTermOp(bt)), "jump") &&
        pairp(xaAirTermArgs(bt)) &&
        al_eq(xaAirVOpTag(head(xaAirTermArgs(bt))), sym("blk-ref")))
        ? head(xaAirTermArgs(bt))
        : null
    );
    const nxt = ((bref === null) ? null : (blkidx.get(xaAirVOpArg1(bref)) ?? null));
    if ((numberp(nxt) && (!(nxt === cur)))) {
      return xaWordLUnrollGuardReachesP(nxt, tgt, tbid, blocks, blkidx, inCnt, al_wrap((fuel - 1n)));
    } else {
      return null;
    }
  }
}

/** Find the instruction defining single destination `vn` inside. */
// local
function xaWordLFindDef(insts: readonly unknown[], i: bigint, n: bigint, vn: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    if ((pairp(ds) && (tail(ds) === null) && al_equal(xaAirVDstName(head(ds)), vn))) {
      return ins;
    } else {
      return xaWordLFindDef(insts, al_wrap((i + 1n)), n, vn);
    }
  }
}

/** Fold `(l.sar (l.add x 8*m) 3)` along every unrolled body guarded by `br (l.lt x lv_lm) T ...` with non-underflowing `lv_lm`. */
// local
function xaWordLUnrollSarLoop(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, lmM: unknown, okLm: unknown, inCnt: unknown, bm: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons(bm, chg);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const ni = al_len(insts);
    const term = xaAirBlkTerm(blk);
    if (((ni > 0n) &&
      (!(term === null)) &&
      al_equal(al_str(xaAirTermOp(term)), "br") &&
      (xaListLen(xaAirTermArgs(term)) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, xaAirTermArgs(term))), sym("var")))) {
      const targs = xaAirTermArgs(term);
      const last = xaWordLFindDef(insts, 0n, ni, xaAirVOpArg1(nth(0n, targs)));
      const lop = ((last === null) ? "" : al_str(xaAirInstOp(last)));
      const largs = ((last === null) ? null : xaAirInstArgs(last));
      const tref = nth(1n, targs);
      const tbid = (al_eq(xaAirVOpTag(tref), sym("blk-ref")) ? (blkidx.get(xaAirVOpArg1(tref)) ?? null) : null);
      const okTbid = (
        (al_equal(lop, "l.lt") &&
          (xaListLen(largs) === 2n) &&
          al_eq(xaAirVOpTag(nth(1n, largs)), sym("var")))
          ? (okLm.get(xaAirVOpArg1(nth(1n, largs))) ?? null)
          : null
      );
      if ((numberp(okTbid) &&
        al_eq(xaAirVOpTag(nth(0n, largs)), sym("var")) &&
        numberp(tbid) &&
        al_equal((inCnt.get(tbid) ?? null), 1n) &&
        al_truthy(xaWordLUnrollGuardReachesP(okTbid, b, tbid, blocks, blkidx, inCnt, 8n)))) {
        const k = nth(1n, (lmM.get(xaAirVOpArg1(nth(1n, largs))) ?? null));
        const cr = xaWordLUnrollSarChain(tbid, blocks, blkidx, inCnt, xaAirVOpArg1(nth(0n, largs)), k, null, new Map(), bm, chg);
        return xaWordLUnrollSarLoop(blocks, al_wrap((b + 1n)), nb, blkidx, lmM, okLm, inCnt, head(cr), tail(cr));
      } else {
        return xaWordLUnrollSarLoop(blocks, al_wrap((b + 1n)), nb, blkidx, lmM, okLm, inCnt, bm, chg);
      }
    } else {
      return xaWordLUnrollSarLoop(blocks, al_wrap((b + 1n)), nb, blkidx, lmM, okLm, inCnt, bm, chg);
    }
  }
}

/** Collect `lv_lm -> true_target_bid` for `lv_lm` variables guarded by `br (l.lt lv_lm lim) T F`. */
// local
function xaWordLUnrollOkLm(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, lmM: unknown, okM: unknown): unknown {
  if ((b >= nb)) {
    return okM;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const ni = al_len(insts);
    const term = xaAirBlkTerm(blk);
    if (((ni > 0n) &&
      (!(term === null)) &&
      al_equal(al_str(xaAirTermOp(term)), "br") &&
      (xaListLen(xaAirTermArgs(term)) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, xaAirTermArgs(term))), sym("var")))) {
      const targs = xaAirTermArgs(term);
      const last = xaWordLFindDef(insts, 0n, ni, xaAirVOpArg1(nth(0n, targs)));
      const largs = ((last === null) ? null : xaAirInstArgs(last));
      const tref = nth(1n, targs);
      const tbid = (al_eq(xaAirVOpTag(tref), sym("blk-ref")) ? (blkidx.get(xaAirVOpArg1(tref)) ?? null) : null);
      if ((numberp(tbid) &&
        (!(last === null)) &&
        al_equal(al_str(xaAirInstOp(last)), "l.lt") &&
        (xaListLen(largs) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, largs)), sym("var")) &&
        al_truthy((() => {
          const ent = (lmM.get(xaAirVOpArg1(nth(0n, largs))) ?? null);
          return (al_bool((!(ent === null))) && al_equal(nth(0n, ent), nth(1n, largs)));
        })()))) {
        return xaWordLUnrollOkLm(blocks, al_wrap((b + 1n)), nb, blkidx, lmM, mapPut(okM, xaAirVOpArg1(nth(0n, largs)), tbid));
      } else {
        return xaWordLUnrollOkLm(blocks, al_wrap((b + 1n)), nb, blkidx, lmM, okM);
      }
    } else {
      return xaWordLUnrollOkLm(blocks, al_wrap((b + 1n)), nb, blkidx, lmM, okM);
    }
  }
}

/** Fold unroll-guarded `(l.sar (l.add x 8*m) 3)` chains across `fn`, returning the rebuilt function or `fn`. */
// local
function xaWordLUnrollSarFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const blkidx = xaAirFnBlkidx(fn);
  const sc = xaWordLUnrollScanLm(blocks, 0n, nb, blkidx, new Map(), mapPut(new Map(), 0n, 1n));
  const lmM = head(sc);
  if ((al_len(lmM) === 0n)) {
    return fn;
  } else {
    const okLm = xaWordLUnrollOkLm(blocks, 0n, nb, blkidx, lmM, new Map());
    if ((al_len(okLm) === 0n)) {
      return fn;
    } else {
      const r = xaWordLUnrollSarLoop(blocks, 0n, nb, blkidx, lmM, okLm, tail(sc), new Map(), null);
      if (al_truthy(tail(r))) {
        return xaAirOptRebuildFn(fn, xaAirOptHMergeBlks(blocks, 0n, nb, head(r), null));
      } else {
        return fn;
      }
    }
  }
}

/** Scan one block's instructions for `l.val.bits`, `l.add lim c` + `l.gt lc lim` guard facts, and conjunction propagation. */
// local
function xaWordLBceScanInsts(insts: readonly unknown[], i: bigint, n: bigint, vbM: unknown, addM: unknown, gtM: unknown): unknown {
  if ((i >= n)) {
    return [vbM, addM, gtM];
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const dsts = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    const dn = ((pairp(dsts) && (tail(dsts) === null)) ? xaAirVDstName(head(dsts)) : null);
    if ((dn === null)) {
      return xaWordLBceScanInsts(insts, al_wrap((i + 1n)), n, vbM, addM, gtM);
    } else if ((al_equal(op, "l.val.bits") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("var")))) {
      return xaWordLBceScanInsts(insts, al_wrap((i + 1n)), n, mapPut(vbM, dn, xaAirVOpArg1(head(args))), addM, gtM);
    } else if ((al_equal(op, "l.add") &&
      (xaListLen(args) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")))) {
      const c = xaAirVOpArg1(nth(1n, args));
      if ((numberp(c) && (!f64p(c)) && (c > 0n) && (al_mod(c, 8n) === 0n))) {
        return xaWordLBceScanInsts(insts, al_wrap((i + 1n)), n, vbM, mapPut(addM, dn, cons(xaAirVOpArg1(nth(0n, args)), c)), gtM);
      } else {
        return xaWordLBceScanInsts(insts, al_wrap((i + 1n)), n, vbM, addM, gtM);
      }
    } else if ((al_equal(op, "l.gt") &&
      (xaListLen(args) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("var")))) {
      const ad = (addM.get(xaAirVOpArg1(nth(0n, args))) ?? null);
      if ((pairp(ad) && al_equal(head(ad), xaAirVOpArg1(nth(1n, args))))) {
        return xaWordLBceScanInsts(insts, al_wrap((i + 1n)), n, vbM, addM, mapPut(gtM, dn, ad));
      } else {
        return xaWordLBceScanInsts(insts, al_wrap((i + 1n)), n, vbM, addM, gtM);
      }
    } else if ((al_equal(op, "l.and") && (xaListLen(args) === 2n))) {
      const g0 = (
        al_eq(xaAirVOpTag(nth(0n, args)), sym("var"))
          ? (gtM.get(xaAirVOpArg1(nth(0n, args))) ?? null)
          : null
      );
      const g1 = (
        al_eq(xaAirVOpTag(nth(1n, args)), sym("var"))
          ? (gtM.get(xaAirVOpArg1(nth(1n, args))) ?? null)
          : null
      );
      return xaWordLBceScanInsts(insts, al_wrap((i + 1n)), n, vbM, addM, ((!(g0 === null)) ? mapPut(gtM, dn, g0) : ((!(g1 === null)) ? mapPut(gtM, dn, g1) : gtM)));
    } else if ((
      (
        al_equal(op, "l.zext") &&
        (al_bool((xaListLen(args) === 2n)) && al_eq(xaAirVOpTag(nth(1n, args)), sym("var")))
      ) ||
      (
        al_equal(op, "l.ne") &&
        (
          al_bool((xaListLen(args) === 2n)) &&
          (al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) && al_equal(nth(1n, args), [sym("imm-i"), 0n]))
        )
      )
    )) {
      const sv = xaAirVOpArg1((al_equal(op, "l.zext") ? nth(1n, args) : nth(0n, args)));
      const g0 = (gtM.get(sv) ?? null);
      return xaWordLBceScanInsts(insts, al_wrap((i + 1n)), n, vbM, addM, ((g0 === null) ? gtM : mapPut(gtM, dn, g0)));
    } else {
      return xaWordLBceScanInsts(insts, al_wrap((i + 1n)), n, vbM, addM, gtM);
    }
  }
}

/** Scan all blocks for `vb-m`, `gt-m`, and block in-degrees. */
// local
function xaWordLBceScanBlks(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, vbM: unknown, addM: unknown, gtM: unknown, inCnt: unknown): unknown {
  if ((b >= nb)) {
    return [vbM, gtM, inCnt];
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const r = xaWordLBceScanInsts(insts, 0n, al_len(insts), vbM, addM, gtM);
    const term = xaAirBlkTerm(blk);
    const ic1 = ((term === null) ? inCnt : xaWordLUnrollIncRefs(xaAirTermArgs(term), blkidx, inCnt));
    return xaWordLBceScanBlks(blocks, al_wrap((b + 1n)), nb, blkidx, nth(0n, r), nth(1n, r), nth(2n, r), ic1);
  }
}

/** Find 0-based parameter index of `pname` in `params`, or -1. */
// local
function xaWordLBceParamIdx(params: unknown, pname: unknown, k: bigint): unknown {
  if ((params === null)) {
    return -1n;
  } else if (al_equal(xaAirVParamName(head(params)), pname)) {
    return k;
  } else {
    return xaWordLBceParamIdx(tail(params), pname, al_wrap((k + 1n)));
  }
}

/** True when `lim2` matches `lim-v` directly, via the same `fix` `val`, or via a loop-invariant header parameter. */
// local
function xaWordLBceLimEqP(lim2: unknown, limV: unknown, vbM: unknown, hblk: unknown, dArgs: unknown, bArgs: unknown, valtbl: unknown, blocks: unknown): unknown {
  if (al_equal(lim2, limV)) {
    return true;
  } else if ((vbM.has(lim2) && vbM.has(limV))) {
    const s1 = (vbM.get(limV) ?? null);
    const s2 = (vbM.get(lim2) ?? null);
    if ((al_equal(s1, s2) && al_truthy(xaAirOptLValHasFixP([sym("var"), s2], valtbl, blocks)))) {
      return true;
    } else {
      const k = xaWordLBceParamIdx(xaAirBlkParams(hblk), s2, 0n);
      return (
        (k >= 0n)
          ? (
            (k < xaListLen(dArgs))
              ? (
                (k < xaListLen(bArgs))
                  ? (
                    al_equal(nth(k, dArgs), [sym("var"), s1])
                      ? (
                        al_equal(nth(k, bArgs), [sym("var"), s2])
                          ? xaAirOptLValHasFixP([sym("var"), s1], valtbl, blocks)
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
  } else {
    return null;
  }
}

/** Check whether header `hblk` branches on `x < lim` (`l.ge` false-edge or `l.lt` true-edge), returning. */
// local
function xaWordLBceHdrMatch(hblk: unknown, blkidx: unknown): unknown {
  const insts = xaAirBlkInsts(hblk);
  const ni = al_len(insts);
  const term = xaAirBlkTerm(hblk);
  if (((ni <= 0n) ||
    (term === null) ||
    (!(al_equal(al_str(xaAirTermOp(term)), "br"))) ||
    (!(xaListLen(xaAirTermArgs(term)) === 3n)))) {
    return null;
  } else {
    const last = al_vec_ref(insts, al_wrap((ni - 1n)));
    const lop = al_str(xaAirInstOp(last));
    const largs = xaAirInstArgs(last);
    const ldsts = xaAirInstDsts(last);
    const targs = xaAirTermArgs(term);
    if ((!((al_equal(lop, "l.ge") || al_equal(lop, "l.lt")) &&
      pairp(ldsts) &&
      (xaListLen(largs) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, targs)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, targs)), xaAirVDstName(head(ldsts))) &&
      al_eq(xaAirVOpTag(nth(0n, largs)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, largs)), sym("var"))))) {
      return null;
    } else {
      const bref = (al_equal(lop, "l.ge") ? nth(2n, targs) : nth(1n, targs));
      const bid = (al_eq(xaAirVOpTag(bref), sym("blk-ref")) ? (blkidx.get(xaAirVOpArg1(bref)) ?? null) : null);
      if (numberp(bid)) {
        return [xaAirVOpArg1(nth(0n, largs)), bid, xaAirVOpArg1(nth(1n, largs))];
      } else {
        return null;
      }
    }
  }
}

/** Fold `(l.sar (l.add x 8*k) 3)` in merged BCE fast loops whose dispatch verified `lim + c > lim`. */
// local
function xaWordLBceSarLoop(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, valtbl: unknown, vbM: unknown, gtM: unknown, inCnt: unknown, bm: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons(bm, chg);
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    if (((!(term === null)) &&
      al_equal(al_str(xaAirTermOp(term)), "br") &&
      (xaListLen(targs) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, targs)), sym("var")) &&
      gtM.has(xaAirVOpArg1(nth(0n, targs))) &&
      al_eq(xaAirVOpTag(nth(1n, targs)), sym("blk-ref")) &&
      al_eq(xaAirVOpTag(nth(2n, targs)), sym("blk-ref")))) {
      const gc = (gtM.get(xaAirVOpArg1(nth(0n, targs))) ?? null);
      const hnm = xaAirVOpArg1(nth(1n, targs));
      const hid = (blkidx.get(hnm) ?? null);
      const hblk = (
        (numberp(hid) &&
          (!(hid === b)) &&
          (!(al_equal(hnm, xaAirVOpArg1(nth(2n, targs))))) &&
          al_equal((inCnt.get(hid) ?? null), 2n))
          ? al_vec_ref(blocks, hid)
          : null
      );
      const hm = ((hblk === null) ? null : xaWordLBceHdrMatch(hblk, blkidx));
      const bid = (pairp(hm) ? nth(1n, hm) : null);
      const bblk = (
        (numberp(bid) && (!(bid === b)) && (!(bid === hid)) && al_equal((inCnt.get(bid) ?? null), 1n))
          ? al_vec_ref(blocks, bid)
          : null
      );
      const bt = ((bblk === null) ? null : xaAirBlkTerm(bblk));
      const bref = (
        ((!(bt === null)) &&
          al_equal(al_str(xaAirTermOp(bt)), "jump") &&
          pairp(xaAirTermArgs(bt)) &&
          al_eq(xaAirVOpTag(head(xaAirTermArgs(bt))), sym("blk-ref")) &&
          al_equal(xaAirVOpArg1(head(xaAirTermArgs(bt))), hnm))
          ? head(xaAirTermArgs(bt))
          : null
      );
      const limOk = (
        (!(bref === null))
          ? xaWordLBceLimEqP(nth(2n, hm), head(gc), vbM, hblk, xaAirVOpArg2(nth(1n, targs)), xaAirVOpArg2(bref), valtbl, blocks)
          : null
      );
      if ((!al_truthy(limOk))) {
        return xaWordLBceSarLoop(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, vbM, gtM, inCnt, bm, chg);
      } else {
        const bi = xaAirBlkInsts(bblk);
        const r = xaWordLFoldSarInsts(bi, 0n, al_len(bi), nth(0n, hm), tail(gc), null, new Map(), null, null);
        if (al_truthy(nth(3n, r))) {
          return xaWordLBceSarLoop(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, vbM, gtM, inCnt, mapPut(bm, bid, xaAirMkBlk(
            xaAirBlkId(bblk),
            xaAirBlkName(bblk),
            xaAirBlkParams(bblk),
            nth(0n, r),
            bt,
            xaAirBlkAttrs(bblk)
          )), true);
        } else {
          return xaWordLBceSarLoop(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, vbM, gtM, inCnt, bm, chg);
        }
      }
    } else {
      return xaWordLBceSarLoop(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, vbM, gtM, inCnt, bm, chg);
    }
  }
}

/** Post-BCE sar-offset fold: runs after `fn-core` merges BCE clone blocks so all `l.val.bits i` are deduplicated. */
export function xaWordLBceSarFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const blkidx = xaAirFnBlkidx(fn);
  const sc = xaWordLBceScanBlks(blocks, 0n, nb, blkidx, new Map(), new Map(), new Map(), mapPut(new Map(), 0n, 1n));
  if ((al_len(nth(1n, sc)) === 0n)) {
    return fn;
  } else {
    const r = xaWordLBceSarLoop(blocks, 0n, nb, blkidx, xaAirFnValtbl(fn), nth(0n, sc), nth(1n, sc), nth(2n, sc), new Map(), null);
    if (al_truthy(tail(r))) {
      return xaAirOptRebuildFn(fn, xaAirOptHMergeBlks(blocks, 0n, nb, head(r), null));
    } else {
      return fn;
    }
  }
}

/** Post-loop-pass cleanup. */
// local
function xaWordLoopPostIter(fn: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const f1 = xaAirOptLFnCore(fn);
    const f2 = xaWordLUnrollSarFn(f1);
    if ((al_eq(f1, fn) && al_eq(f2, f1))) {
      return f2;
    } else {
      return xaWordLoopPostIter(f2, al_wrap((rem - 1n)));
    }
  }
}

/** Strip `(range ...)` facts from non-entry unrolled copy block parameters (`j >= 1`) so single-pred CFG. */
// local
function xaWordLoopStripRangeFacts(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else if ((pairp(head(fs)) && al_equal(al_str(head(head(fs))), "range"))) {
    return xaWordLoopStripRangeFacts(tail(fs), acc);
  } else {
    return xaWordLoopStripRangeFacts(tail(fs), cons(head(fs), acc));
  }
}

/** Apply `xa-word-loop-strip-range-facts` across every parameter in list `ps`. */
export function xaWordLoopStripRangeParams(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const fs = xaAirVParamFacts(p);
    const nfs = ((fs === null) ? null : xaWordLoopStripRangeFacts(fs, null));
    const np = (
      (nfs === null)
        ? [xaAirVParamName(p), xaAirVParamType(p)]
        : [xaAirVParamName(p), xaAirVParamType(p), nfs]
    );
    return xaWordLoopStripRangeParams(tail(ps), cons(np, acc));
  }
}

/** Count occurrences of `(var vn)` across. */
// local
function xaWordLoopCountVarUses(insts: readonly unknown[], i: bigint, n: bigint, vn: unknown, cnt: bigint, last: bigint): unknown {
  if ((i >= n)) {
    return cons(cnt, last);
  } else if (al_truthy(xaWordLOpsHasVarP(xaAirInstArgs(al_vec_ref(insts, i)), vn))) {
    return xaWordLoopCountVarUses(insts, al_wrap((i + 1n)), n, vn, al_wrap((cnt + 1n)), i);
  } else {
    return xaWordLoopCountVarUses(insts, al_wrap((i + 1n)), n, vn, cnt, last);
  }
}

/** Substitute `(var old-vn)` -> `(var new-vn)` in operand list `ops`. */
// local
function xaWordLoopSubstOne(ops: unknown, oldVn: unknown, newVn: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const a = head(ops);
    return xaWordLoopSubstOne(tail(ops), oldVn, newVn, cons(
      (
        (al_eq(xaAirVOpTag(a), sym("var")) && al_equal(xaAirVOpArg1(a), oldVn))
          ? [sym("var"), newVn]
          : a
      ),
      acc
    ));
  }
}

/** Rebuild `insts[i..n)` inserting `(=)` immediately before index `k` and replacing `old-vn` at `k`. */
// local
function xaWordLoopInsertRemat(insts: readonly unknown[], i: bigint, n: bigint, k: bigint, p: unknown, oldVn: unknown, rn: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(insts, i);
    if ((i === k)) {
      const ri = xaAirMkInst([[rn, "i64"]], "l.val.bits", [[sym("var"), p]], null, null, null);
      const ni = xaAirMkInst(
        xaAirInstDsts(ins),
        xaAirInstOp(ins),
        xaWordLoopSubstOne(xaAirInstArgs(ins), oldVn, rn, null),
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      return xaWordLoopInsertRemat(insts, al_wrap((i + 1n)), n, k, p, oldVn, rn, cons(ni, cons(ri, acc)));
    } else {
      return xaWordLoopInsertRemat(insts, al_wrap((i + 1n)), n, k, p, oldVn, rn, cons(ins, acc));
    }
  }
}

/** Follow a single-predecessor unconditional-jump chain from `cur` back to header `hnm` (up to `fuel` hops). */
// local
function xaWordLoopRematChain(cur: unknown, blocks: unknown, blkidx: unknown, inCnt: unknown, hnm: unknown, lx: unknown, tot: bigint, fuel: bigint): unknown {
  if (((fuel <= 0n) || (!(al_equal((inCnt.get(cur) ?? null), 1n))))) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, cur);
    const bi = xaAirBlkInsts(blk);
    const bni = al_len(bi);
    const ntot = al_wrap((tot + bni));
    const bt = xaAirBlkTerm(blk);
    const bref = (
      ((!(bt === null)) &&
        al_equal(al_str(xaAirTermOp(bt)), "jump") &&
        pairp(xaAirTermArgs(bt)) &&
        al_eq(xaAirVOpTag(head(xaAirTermArgs(bt))), sym("blk-ref")))
        ? head(xaAirTermArgs(bt))
        : null
    );
    if ((bref === null)) {
      return null;
    } else {
      const tnm = xaAirVOpArg1(bref);
      const u = xaWordLoopCountVarUses(bi, 0n, bni, lx, 0n, -1n);
      const inTerm = xaWordLOpsHasVarP(xaAirVOpArg2(bref), lx);
      if (al_truthy(inTerm)) {
        return null;
      } else if (al_equal(tnm, hnm)) {
        if (((ntot >= 10n) && (head(u) === 1n))) {
          return [cur, tail(u), ntot];
        } else {
          return null;
        }
      } else if ((head(u) > 0n)) {
        return null;
      } else {
        const nxt = (blkidx.get(tnm) ?? null);
        if ((numberp(nxt) && (!(nxt === cur)))) {
          return xaWordLoopRematChain(nxt, blocks, blkidx, inCnt, hnm, lx, ntot, al_wrap((fuel - 1n)));
        } else {
          return null;
        }
      }
    }
  }
}

/** Rematerialize header `(l.val.bits fix_param)` at the bottom IV increment of long call-free unrolled loop chains. */
// local
function xaWordLoopRematIvLoop(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, valtbl: unknown, inCnt: unknown, bm: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons(bm, chg);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const ni = al_len(insts);
    const term = xaAirBlkTerm(blk);
    if (((ni >= 2n) &&
      (!(term === null)) &&
      al_equal(al_str(xaAirTermOp(term)), "br") &&
      (xaListLen(xaAirTermArgs(term)) === 3n))) {
      const i0 = al_vec_ref(insts, 0n);
      const op0 = al_str(xaAirInstOp(i0));
      const d0s = xaAirInstDsts(i0);
      const a0s = xaAirInstArgs(i0);
      const tref = nth(1n, xaAirTermArgs(term));
      const tbid = (al_eq(xaAirVOpTag(tref), sym("blk-ref")) ? (blkidx.get(xaAirVOpArg1(tref)) ?? null) : null);
      if ((numberp(tbid) &&
        (!(tbid === b)) &&
        al_equal(op0, "l.val.bits") &&
        pairp(d0s) &&
        (tail(d0s) === null) &&
        pairp(a0s) &&
        al_eq(xaAirVOpTag(head(a0s)), sym("var")) &&
        al_truthy(xaAirOptLValHasFixP(head(a0s), valtbl, blocks)))) {
        const lx = xaAirVDstName(head(d0s));
        const pv = xaAirVOpArg1(head(a0s));
        const ch = xaWordLoopRematChain(tbid, blocks, blkidx, inCnt, xaAirBlkName(blk), lx, 0n, 8n);
        if (((!(ch === null)) && (!(bm.has(nth(0n, ch)))))) {
          const lbid = nth(0n, ch);
          const lblk = al_vec_ref(blocks, lbid);
          const bi = xaAirBlkInsts(lblk);
          const rn = xaAirOptLicmFresh(lx, "_rm", 0n, valtbl, new Map());
          const nbi = xaWordLoopInsertRemat(bi, 0n, al_len(bi), nth(1n, ch), pv, lx, rn, null);
          return xaWordLoopRematIvLoop(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, inCnt, mapPut(bm, lbid, xaAirMkBlk(
            xaAirBlkId(lblk),
            xaAirBlkName(lblk),
            xaAirBlkParams(lblk),
            nbi,
            xaAirBlkTerm(lblk),
            xaAirBlkAttrs(lblk)
          )), true);
        } else {
          return xaWordLoopRematIvLoop(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, inCnt, bm, chg);
        }
      } else {
        return xaWordLoopRematIvLoop(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, inCnt, bm, chg);
      }
    } else {
      return xaWordLoopRematIvLoop(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, inCnt, bm, chg);
    }
  }
}

/** Function-level driver rematerializing header `(l.val.bits fix_param)` at unrolled loop latches. */
// local
function xaWordLoopRematIvFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const blkidx = xaAirFnBlkidx(fn);
  const sc = xaWordLUnrollScanLm(blocks, 0n, nb, blkidx, new Map(), mapPut(new Map(), 0n, 1n));
  const r = xaWordLoopRematIvLoop(blocks, 0n, nb, blkidx, xaAirFnValtbl(fn), tail(sc), new Map(), null);
  if (al_truthy(tail(r))) {
    return xaAirOptRebuildFn(fn, xaAirOptHMergeBlks(blocks, 0n, nb, head(r), null));
  } else {
    return fn;
  }
}

/** Collect distinct non-imm32 `imm-i` constants across. */
// local
function xaWordLoopImm64Insts(insts: readonly unknown[], i: bigint, n: bigint, cm: unknown): unknown {
  if ((i >= n)) {
    return cm;
  } else {
    const ins = al_vec_ref(insts, i);
    const args = xaAirInstArgs(ins);
    const cm1 = (
      (pairp(args) &&
        pairp(tail(args)) &&
        al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
        al_truthy((() => {
          const c = xaAirVOpArg1(nth(1n, args));
          return (numberp(c) && (al_bool((!f64p(c))) && al_bool((!al_truthy(xaAirOptKbImm32P(c))))));
        })()))
        ? mapPut(cm, numberToString(xaAirVOpArg1(nth(1n, args))), true)
        : cm
    );
    return xaWordLoopImm64Insts(insts, al_wrap((i + 1n)), n, cm1);
  }
}

/** Collect single-predecessor unrolled chain block IDs starting at `cur` ending at backedge to `hnm`, plus distinct imm64s. */
// local
function xaWordLoopPairChain(cur: unknown, blocks: unknown, blkidx: unknown, inCnt: unknown, hnm: unknown, acc: unknown, cm: unknown, fuel: bigint): unknown {
  if (((fuel <= 0n) || (!(al_equal((inCnt.get(cur) ?? null), 1n))))) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, cur);
    const bi = xaAirBlkInsts(blk);
    const cm1 = xaWordLoopImm64Insts(bi, 0n, al_len(bi), cm);
    const acc1 = cons(cur, acc);
    const bt = xaAirBlkTerm(blk);
    const bref = (
      ((!(bt === null)) &&
        al_equal(al_str(xaAirTermOp(bt)), "jump") &&
        pairp(xaAirTermArgs(bt)) &&
        al_eq(xaAirVOpTag(head(xaAirTermArgs(bt))), sym("blk-ref")))
        ? head(xaAirTermArgs(bt))
        : null
    );
    if ((bref === null)) {
      return null;
    } else {
      const tnm = xaAirVOpArg1(bref);
      if (al_equal(tnm, hnm)) {
        return cons(reverse(acc1), cm1);
      } else {
        const nxt = (blkidx.get(tnm) ?? null);
        if ((numberp(nxt) && (!(nxt === cur)))) {
          return xaWordLoopPairChain(nxt, blocks, blkidx, inCnt, hnm, acc1, cm1, al_wrap((fuel - 1n)));
        } else {
          return null;
        }
      }
    }
  }
}

/** Pair consecutive 64-bit constant stride additions `a1 = a0 + K; a2 = a1 + K` into `a2 = a0 + 2*K` across. */
// local
function xaWordLoopPairAddInsts(insts: readonly unknown[], i: bigint, n: bigint, akM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts), akM, chg];
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    if ((al_equal(op, "l.add") &&
      pairp(ds) &&
      (tail(ds) === null) &&
      al_equal(al_str(xaAirVDstType(head(ds))), "i64") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")))) {
      const dn = xaAirVDstName(head(ds));
      const sn = xaAirVOpArg1(nth(0n, as));
      const k = xaAirVOpArg1(nth(1n, as));
      if (((!numberp(k)) || f64p(k) || al_truthy(xaAirOptKbImm32P(k)))) {
        return xaWordLoopPairAddInsts(insts, al_wrap((i + 1n)), n, akM, cons(ins, acc), chg);
      } else {
        const prev = (akM.get(sn) ?? null);
        if ((pairp(prev) && (tail(prev) === k))) {
          const s0 = (k + k);
          const k2 = ((s0 < -9223372036854775808n) ? (s0 + 18446744073709551616n) : ((s0 > 9223372036854775807n) ? (s0 - 18446744073709551616n) : s0));
          const nins = xaAirMkInst(
            ds,
            "l.add",
            [[sym("var"), head(prev)], [sym("imm-i"), k2]],
            xaAirInstFacts(ins),
            xaAirInstSrc(ins),
            xaAirInstAttrs(ins)
          );
          return xaWordLoopPairAddInsts(insts, al_wrap((i + 1n)), n, akM, cons(nins, acc), true);
        } else {
          return xaWordLoopPairAddInsts(insts, al_wrap((i + 1n)), n, mapPut(akM, dn, cons(sn, k)), cons(ins, acc), chg);
        }
      }
    } else {
      return xaWordLoopPairAddInsts(insts, al_wrap((i + 1n)), n, akM, cons(ins, acc), chg);
    }
  }
}

/** Walk chain blocks `bids`, applying 2-step `add K` pairing across consecutive unrolled copies. */
// local
function xaWordLoopPairAddBlks(bids: unknown, blocks: unknown, akM: unknown, bm: unknown, chg: unknown): unknown {
  if ((bids === null)) {
    return cons(bm, chg);
  } else {
    const bid = head(bids);
    const blk = al_vec_ref(blocks, bid);
    const bi = xaAirBlkInsts(blk);
    const r = xaWordLoopPairAddInsts(bi, 0n, al_len(bi), akM, null, null);
    const nbm = (
      al_truthy(nth(2n, r))
        ? mapPut(bm, bid, xaAirMkBlk(
          xaAirBlkId(blk),
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          nth(0n, r),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        ))
        : bm
    );
    return xaWordLoopPairAddBlks(tail(bids), blocks, nth(1n, r), nbm, (al_truthy(chg) ? chg : nth(2n, r)));
  }
}

/** Apply 2-step `add K` pairing across unrolled loop chains that hold <= 2 distinct non-imm32 constants (no register spill). */
// local
function xaWordLoopPairAddLoop(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, inCnt: unknown, bm: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons(bm, chg);
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    if (((!(term === null)) &&
      al_equal(al_str(xaAirTermOp(term)), "br") &&
      (xaListLen(xaAirTermArgs(term)) === 3n))) {
      const tref = nth(1n, xaAirTermArgs(term));
      const tbid = (al_eq(xaAirVOpTag(tref), sym("blk-ref")) ? (blkidx.get(xaAirVOpArg1(tref)) ?? null) : null);
      const ch = (
        (numberp(tbid) && (!(tbid === b)))
          ? xaWordLoopPairChain(tbid, blocks, blkidx, inCnt, xaAirBlkName(blk), null, new Map(), 8n)
          : null
      );
      if ((pairp(ch) && (xaListLen(head(ch)) >= 2n) && (al_len(tail(ch)) <= 2n))) {
        const pr = xaWordLoopPairAddBlks(head(ch), blocks, new Map(), bm, chg);
        return xaWordLoopPairAddLoop(blocks, al_wrap((b + 1n)), nb, blkidx, inCnt, head(pr), tail(pr));
      } else {
        return xaWordLoopPairAddLoop(blocks, al_wrap((b + 1n)), nb, blkidx, inCnt, bm, chg);
      }
    } else {
      return xaWordLoopPairAddLoop(blocks, al_wrap((b + 1n)), nb, blkidx, inCnt, bm, chg);
    }
  }
}

/** Function-level driver pairing consecutive 64-bit constant stride additions across unrolled loop chains. */
// local
function xaWordLoopPairAddKFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const blkidx = xaAirFnBlkidx(fn);
  const sc = xaWordLUnrollScanLm(blocks, 0n, nb, blkidx, new Map(), mapPut(new Map(), 0n, 1n));
  const r = xaWordLoopPairAddLoop(blocks, 0n, nb, blkidx, tail(sc), new Map(), null);
  if (al_truthy(tail(r))) {
    return xaAirOptRebuildFn(fn, xaAirOptHMergeBlks(blocks, 0n, nb, head(r), null));
  } else {
    return fn;
  }
}

/** Collect constant tagged fixnum definitions (`l.fix.word (i c0)` or `h.const (i k)`) into map `vname -> raw_bits`. */
// local
function xaWordZivFixConstsInsts(insts: readonly unknown[], i: bigint, n: bigint, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    const m1 = ((al_equal(op, "l.fix.word") &&
      pairp(ds) &&
      (tail(ds) === null) &&
      pairp(as) &&
      (tail(as) === null) &&
      al_eq(xaAirVOpTag(head(as)), sym("imm-i"))) ? (() => {
      const c = xaAirVOpArg1(head(as));
      if ((numberp(c) && (!f64p(c)) && (c >= 0n) && (c <= 1152921504606846968n) && ((c & 7n) === 0n))) {
        return mapPut(m, xaAirVDstName(head(ds)), c);
      } else {
        return m;
      }
    })() : ((al_equal(op, "h.const") &&
      pairp(ds) &&
      (tail(ds) === null) &&
      pairp(as) &&
      (tail(as) === null) &&
      al_eq(xaAirVOpTag(head(as)), sym("imm-i"))) ? (() => {
      const k = xaAirVOpArg1(head(as));
      if ((numberp(k) && (!f64p(k)) && (k >= 0n) && (k <= 144115188075855871n))) {
        return mapPut(m, xaAirVDstName(head(ds)), al_wrap((k * 8n)));
      } else {
        return m;
      }
    })() : m));
    return xaWordZivFixConstsInsts(insts, al_wrap((i + 1n)), n, m1);
  }
}

/** Collect constant non-negative fixnum definitions across all blocks `b..nb-1`. */
// local
function xaWordZivFixConsts(blocks: readonly unknown[], b: bigint, nb: bigint, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const bi = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaWordZivFixConsts(blocks, al_wrap((b + 1n)), nb, xaWordZivFixConstsInsts(bi, 0n, al_len(bi), m));
  }
}

/** True when any operand in `ops` (including `blk-ref` and `sw-arm` argument lists) references a var in `ban-m`. */
// local
function xaWordZivOpsRefP(ops: unknown, banM: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else {
    const op = head(ops);
    const tg = xaAirVOpTag(op);
    if ((al_eq(tg, sym("var")) && banM.has(xaAirVOpArg1(op)))) {
      return true;
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaWordZivOpsRefP(xaAppendFast(xaAirVOpArg2(op), tail(ops)), banM);
    } else if ((al_eq(tg, sym("sw-arm")) && pairp(tail(op)) && pairp(tail(tail(op))))) {
      return xaWordZivOpsRefP(cons(nth(2n, op), tail(ops)), banM);
    } else {
      return xaWordZivOpsRefP(tail(ops), banM);
    }
  }
}

/** True when any block in `blocks` outside `skip-m` mentions any var in `ban-m`. */
// local
function xaWordZivOtherRefP(blocks: readonly unknown[], b: bigint, nb: bigint, skipM: unknown, banM: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else if (skipM.has(b)) {
    return xaWordZivOtherRefP(blocks, al_wrap((b + 1n)), nb, skipM, banM);
  } else {
    const blk = al_vec_ref(blocks, b);
    const bi = xaAirBlkInsts(blk);
    const ni = al_len(bi);
    const bt = xaAirBlkTerm(blk);
    if ((al_truthy(xaWordZivInstsRefP(bi, 0n, ni, banM)) ||
      ((!(bt === null)) && al_truthy(xaWordZivOpsRefP(xaAirTermArgs(bt), banM))))) {
      return true;
    } else {
      return xaWordZivOtherRefP(blocks, al_wrap((b + 1n)), nb, skipM, banM);
    }
  }
}

/** True when any instruction. */
// local
function xaWordZivInstsRefP(insts: readonly unknown[], i: bigint, n: bigint, banM: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaWordZivOpsRefP(xaAirInstArgs(al_vec_ref(insts, i)), banM))) {
    return true;
  } else {
    return xaWordZivInstsRefP(insts, al_wrap((i + 1n)), n, banM);
  }
}

/** Locate and extract the pure IV increment sequence `(val.bits i_p)? + (l.add ib step) + (l.fix.word ib_next)`. */
// local
function xaWordZivSplitLatch(insts: readonly unknown[], i: bigint, n: bigint, ip: unknown, ib: unknown, inext: unknown, remV: unknown, addV: unknown, step: unknown, seenFix: unknown, oth: unknown, ivs: unknown): unknown {
  if ((i >= n)) {
    if ((al_truthy(seenFix) && numberp(step) && (step > 0n) && (!(addV === null)) && pairp(ivs))) {
      const ban = mapPut(mapPut(mapPut(mapPut(((remV === null) ? new Map() : mapPut(new Map(), remV, true)), ip, true), ib, true), addV, true), inext, true);
      const ov = xaAirListToVec(reverse(oth));
      if (al_truthy(xaWordZivInstsRefP(ov, 0n, al_len(ov), ban))) {
        return null;
      } else {
        return [ov, reverse(ivs), step, ban];
      }
    } else {
      return null;
    }
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    const dn = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    if ((al_equal(op, "l.val.bits") &&
      (!(dn === null)) &&
      (remV === null) &&
      pairp(as) &&
      (tail(as) === null) &&
      al_eq(xaAirVOpTag(head(as)), sym("var")) &&
      al_equal(xaAirVOpArg1(head(as)), ip))) {
      return xaWordZivSplitLatch(insts, al_wrap((i + 1n)), n, ip, ib, inext, dn, addV, step, seenFix, oth, cons(ins, ivs));
    } else if ((al_equal(op, "l.add") &&
      (!(dn === null)) &&
      (addV === null) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      (al_equal(xaAirVOpArg1(nth(0n, as)), ib) ||
        ((!(remV === null)) && al_equal(xaAirVOpArg1(nth(0n, as)), remV))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")))) {
      const st = xaAirVOpArg1(nth(1n, as));
      if ((numberp(st) && (!f64p(st)) && (st >= 8n) && (st <= 1048576n) && ((st & 7n) === 0n))) {
        return xaWordZivSplitLatch(insts, al_wrap((i + 1n)), n, ip, ib, inext, remV, dn, st, seenFix, oth, cons(ins, ivs));
      } else {
        return null;
      }
    } else if (((!al_truthy(seenFix)) &&
      al_equal(op, "l.fix.word") &&
      al_equal(dn, inext) &&
      (!(addV === null)) &&
      pairp(as) &&
      (tail(as) === null) &&
      al_eq(xaAirVOpTag(head(as)), sym("var")) &&
      al_equal(xaAirVOpArg1(head(as)), addV) &&
      al_truthy(xaAirOptKdAttrTrueP(xaAirInstAttrs(ins), "tag0")))) {
      return xaWordZivSplitLatch(insts, al_wrap((i + 1n)), n, ip, ib, inext, remV, addV, step, true, oth, cons(ins, ivs));
    } else {
      return xaWordZivSplitLatch(insts, al_wrap((i + 1n)), n, ip, ib, inext, remV, addV, step, seenFix, cons(ins, oth), ivs);
    }
  }
}

/** Find the index of parameter `nm` in `params`, or -1. */
// local
function xaWordZivParamIdx(params: unknown, nm: unknown, idx: bigint): unknown {
  if ((params === null)) {
    return -1n;
  } else if (al_equal(xaAirVParamName(head(params)), nm)) {
    return idx;
  } else {
    return xaWordZivParamIdx(tail(params), nm, al_wrap((idx + 1n)));
  }
}

/** Replace element `idx` in list `xs` with `val`. */
// local
function xaWordZivListSet(xs: unknown, idx: bigint, val: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((idx === 0n)) {
    return xaRevPrepend(acc, cons(val, tail(xs)));
  } else {
    return xaWordZivListSet(tail(xs), al_wrap((idx - 1n)), val, cons(head(xs), acc));
  }
}

/** Replace every `(var old)` in `ops` with `(var new)`. */
// local
function xaWordZivSubstOps(ops: unknown, old: unknown, new_: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const o = head(ops);
    return xaWordZivSubstOps(tail(ops), old, new_, cons(
      ((al_eq(xaAirVOpTag(o), sym("var")) && al_equal(xaAirVOpArg1(o), old)) ? [sym("var"), new_] : o),
      acc
    ));
  }
}

/** Retain only the `"fix"` fact from fact list `fs` (dropping stale `(range ...)`, `"nonzero"`, etc.). */
// local
function xaWordZivKeepFixFacts(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else if (((!pairp(head(fs))) && al_equal(al_str(head(fs)), "fix"))) {
    return xaWordZivKeepFixFacts(tail(fs), cons(head(fs), acc));
  } else {
    return xaWordZivKeepFixFacts(tail(fs), acc);
  }
}

/** Replace parameter `pidx` facts with `"fix"`-only facts, leaving all other parameters unchanged. */
// local
function xaWordZivStripParamRange(params: unknown, pidx: bigint, acc: unknown): unknown {
  if ((params === null)) {
    return reverse(acc);
  } else {
    const p = head(params);
    const np = (
      (pidx === 0n)
        ? (() => {
          const nfs = xaWordZivKeepFixFacts(xaAirVParamFacts(p), null);
          if ((nfs === null)) {
            return [xaAirVParamName(p), xaAirVParamType(p)];
          } else {
            return [xaAirVParamName(p), xaAirVParamType(p), nfs];
          }
        })()
        : p
    );
    return xaWordZivStripParamRange(tail(params), al_wrap((pidx - 1n)), cons(np, acc));
  }
}

/** Clear stale value facts on shifted IV instructions in `xs`. */
// local
function xaWordZivStripInstsFacts(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    return xaWordZivStripInstsFacts(tail(xs), cons(
      xaAirMkInst(
        xaAirInstDsts(ins),
        xaAirInstOp(ins),
        xaAirInstArgs(ins),
        null,
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      ),
      acc
    ));
  }
}

/** Find the unique non-latch preheader block `pbid` jumping directly to `hnm` (returns `pbid` or -1). */
// local
function xaWordZivFindPre(blocks: readonly unknown[], b: bigint, nb: bigint, hnm: unknown, lbid: unknown, found: unknown): unknown {
  if ((b >= nb)) {
    return found;
  } else if ((b === lbid)) {
    return xaWordZivFindPre(blocks, al_wrap((b + 1n)), nb, hnm, lbid, found);
  } else {
    const bt = xaAirBlkTerm(al_vec_ref(blocks, b));
    const hit = (
      al_bool((!(bt === null))) &&
      (
        al_equal(al_str(xaAirTermOp(bt)), "jump") &&
        (
          pairp(xaAirTermArgs(bt)) &&
          (
            al_eq(xaAirVOpTag(head(xaAirTermArgs(bt))), sym("blk-ref")) &&
            al_equal(xaAirVOpArg1(head(xaAirTermArgs(bt))), hnm)
          )
        )
      )
    );
    if (al_truthy(hit)) {
      if ((found >= 0n)) {
        return -1n;
      } else {
        return xaWordZivFindPre(blocks, al_wrap((b + 1n)), nb, hnm, lbid, b);
      }
    } else {
      return xaWordZivFindPre(blocks, al_wrap((b + 1n)), nb, hnm, lbid, found);
    }
  }
}

/** Last element of a non-empty list. */
// local
function xaWordZivLast(xs: unknown): unknown {
  if ((tail(xs) === null)) {
    return head(xs);
  } else {
    return xaWordZivLast(tail(xs));
  }
}

/** Convert vector slice. */
// local
function xaWordZivV2l(v: readonly unknown[], i: bigint, n: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaWordZivV2l(v, al_wrap((i + 1n)), n, cons(al_vec_ref(v, i), acc));
  }
}

/** Build the transformed preheader, header, latch, and optional exit trampoline for a matched zero-IV loop. */
// local
function xaWordLoopZeroIvBuild(blocks: unknown, nb: unknown, hbid: unknown, pbid: unknown, lbid: unknown, hblk: unknown, pblk: unknown, lblk: unknown, ip: unknown, pidx: unknown, c0: unknown, lim: unknown, d1: unknown, i0: unknown, i1: unknown, ta: unknown, tref: unknown, fref: unknown, pargs: unknown, sp: unknown, valtbl: unknown, blkidx: unknown, bm: unknown, extra: unknown, used: unknown): unknown {
  const sfx = ("_" + numberToString(hbid));
  const hnm = xaAirBlkName(hblk);
  const ht = xaAirBlkTerm(hblk);
  const pt = xaAirBlkTerm(pblk);
  const lt = xaAirBlkTerm(lblk);
  const vn = xaAirOptLicmFresh("_ziv_v", sfx, 0n, valtbl, used);
  const u1 = mapPut(used, vn, true);
  const vIns = xaAirMkInst(
    [[vn, "val"]],
    "l.fix.word",
    [[sym("imm-i"), al_wrap((c0 - lim))]],
    null,
    null,
    [["tag0", true]]
  );
  const pi = xaAirBlkInsts(pblk);
  const npi = xaAirListToVec(xaAppendFast(xaWordZivV2l(pi, 0n, al_len(pi), null), [vIns]));
  const npt = xaAirMkTerm(
    "jump",
    [[sym("blk-ref"), hnm, xaWordZivListSet(pargs, pidx, [sym("var"), vn], null)]],
    xaAirTermSrc(pt),
    xaAirTermAttrs(pt)
  );
  const npblk = xaAirMkBlk(
    xaAirBlkId(pblk),
    xaAirBlkName(pblk),
    xaAirBlkParams(pblk),
    npi,
    npt,
    xaAirBlkAttrs(pblk)
  );
  const ib = xaAirVDstName(head(xaAirInstDsts(i0)));
  const ni0 = xaAirMkInst(
    xaAirInstDsts(i0),
    xaAirInstOp(i0),
    xaAirInstArgs(i0),
    null,
    xaAirInstSrc(i0),
    xaAirInstAttrs(i0)
  );
  const nhi = [
    ni0,
    xaAirMkInst(
      d1,
      "l.lt",
      [[sym("var"), ib], [sym("imm-i"), 0n]],
      null,
      xaAirInstSrc(i1),
      xaAirInstAttrs(i1)
    )
  ];
  const fargs = xaAirVOpArg2(fref);
  const needEx = xaWordZivOpsRefP(fargs, mapPut(new Map(), ip, true));
  const exNm = (al_truthy(needEx) ? xaAirOptLicmFresh("_ziv_ex", sfx, 0n, blkidx, u1) : "");
  const u2 = (al_truthy(needEx) ? mapPut(u1, exNm, true) : u1);
  const xb = (al_truthy(needEx) ? xaAirOptLicmFresh("_ziv_xb", sfx, 0n, valtbl, u2) : "");
  const u3 = (al_truthy(needEx) ? mapPut(u2, xb, true) : u2);
  const xr = (al_truthy(needEx) ? xaAirOptLicmFresh("_ziv_xr", sfx, 0n, valtbl, u3) : "");
  const u4 = (al_truthy(needEx) ? mapPut(u3, xr, true) : u3);
  const xv = (al_truthy(needEx) ? xaAirOptLicmFresh("_ziv_xv", sfx, 0n, valtbl, u4) : "");
  const u5 = (al_truthy(needEx) ? mapPut(u4, xv, true) : u4);
  const exBlk = (
    al_truthy(needEx)
      ? (() => {
        const ei0 = xaAirMkInst([[xb, "i64"]], "l.val.bits", [[sym("var"), ip]], null, null, null);
        const ei1 = xaAirMkInst([[xr, "i64"]], "l.add", [[sym("var"), xb], [sym("imm-i"), lim]], null, null, null);
        const ei2 = xaAirMkInst([[xv, "val"]], "l.fix.word", [[sym("var"), xr]], null, null, [["tag0", true]]);
        const et = xaAirMkTerm(
          "jump",
          [[sym("blk-ref"), xaAirVOpArg1(fref), xaWordZivSubstOps(fargs, ip, xv, null)]],
          null,
          null
        );
        return xaAirMkBlk(al_wrap((nb + xaListLen(extra))), exNm, null, [ei0, ei1, ei2], et, ["cold"]);
      })()
      : null
  );
  const nht = (
    al_truthy(needEx)
      ? xaAirMkTerm(
        "br",
        [nth(0n, ta), tref, [sym("blk-ref"), exNm, null]],
        xaAirTermSrc(ht),
        xaAirTermAttrs(ht)
      )
      : ht
  );
  const nhblk = xaAirMkBlk(
    xaAirBlkId(hblk),
    hnm,
    xaWordZivStripParamRange(xaAirBlkParams(hblk), pidx, null),
    nhi,
    nht,
    xaAirBlkAttrs(hblk)
  );
  const ov = nth(0n, sp);
  const nli = xaAirListToVec(xaAppendFast(xaWordZivV2l(ov, 0n, al_len(ov), null), xaWordZivStripInstsFacts(nth(1n, sp), null)));
  const nlblk = xaAirMkBlk(xaAirBlkId(lblk), xaAirBlkName(lblk), xaAirBlkParams(lblk), nli, lt, xaAirBlkAttrs(lblk));
  const bm1 = mapPut(mapPut(mapPut(bm, pbid, npblk), hbid, nhblk), lbid, nlblk);
  return [bm1, ((exBlk === null) ? extra : cons(exBlk, extra)), u5];
}

/** Shift pure trip-counter loop IVs. */
// local
function xaWordLoopZeroIvTry(blocks: readonly unknown[], nb: bigint, hbid: bigint, blkidx: unknown, valtbl: unknown, inCnt: unknown, fconsts: unknown, bm: unknown, extra: unknown, used: unknown): unknown {
  const hblk = al_vec_ref(blocks, hbid);
  const hnm = xaAirBlkName(hblk);
  const hi = xaAirBlkInsts(hblk);
  const ht = xaAirBlkTerm(hblk);
  if ((!((hbid > 0n) &&
    al_equal((inCnt.get(hbid) ?? null), 2n) &&
    (al_len(hi) === 2n) &&
    (!(ht === null)) &&
    al_equal(al_str(xaAirTermOp(ht)), "br") &&
    (xaListLen(xaAirTermArgs(ht)) === 3n)))) {
    return null;
  } else {
    const i0 = al_vec_ref(hi, 0n);
    const i1 = al_vec_ref(hi, 1n);
    const d0 = xaAirInstDsts(i0);
    const a0 = xaAirInstArgs(i0);
    const d1 = xaAirInstDsts(i1);
    const a1 = xaAirInstArgs(i1);
    const ta = xaAirTermArgs(ht);
    const tref = nth(1n, ta);
    const fref = nth(2n, ta);
    if ((!(al_equal(al_str(xaAirInstOp(i0)), "l.val.bits") &&
      pairp(d0) &&
      (tail(d0) === null) &&
      pairp(a0) &&
      (tail(a0) === null) &&
      al_eq(xaAirVOpTag(head(a0)), sym("var")) &&
      al_equal(al_str(xaAirInstOp(i1)), "l.lt") &&
      pairp(d1) &&
      (tail(d1) === null) &&
      (xaListLen(a1) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, a1)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, a1)), xaAirVDstName(head(d0))) &&
      al_eq(xaAirVOpTag(nth(1n, a1)), sym("imm-i")) &&
      al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, ta)), xaAirVDstName(head(d1))) &&
      al_eq(xaAirVOpTag(tref), sym("blk-ref")) &&
      (xaAirVOpArg2(tref) === null) &&
      al_eq(xaAirVOpTag(fref), sym("blk-ref"))))) {
      return null;
    } else {
      const ip = xaAirVOpArg1(head(a0));
      const ib = xaAirVDstName(head(d0));
      const lim = xaAirVOpArg1(nth(1n, a1));
      const pidx = xaWordZivParamIdx(xaAirBlkParams(hblk), ip, 0n);
      const tbid = (blkidx.get(xaAirVOpArg1(tref)) ?? null);
      if ((!(numberp(lim) &&
        (!f64p(lim)) &&
        (lim >= 8n) &&
        (lim <= 1152921504606846968n) &&
        ((lim & 7n) === 0n) &&
        (pidx >= 0n) &&
        al_equal(al_str(xaAirVParamType(nth(pidx, xaAirBlkParams(hblk)))), "val") &&
        numberp(tbid) &&
        (!(tbid === hbid))))) {
        return null;
      } else {
        const ch = xaWordLoopPairChain(tbid, blocks, blkidx, inCnt, hnm, null, new Map(), 8n);
        if (((ch === null) || (head(ch) === null))) {
          return null;
        } else {
          const cids = head(ch);
          const lbid = xaWordZivLast(cids);
          const pbid = xaWordZivFindPre(blocks, 0n, nb, hnm, lbid, -1n);
          if (((pbid < 0n) || bm.has(pbid) || bm.has(hbid) || bm.has(lbid))) {
            return null;
          } else {
            const pblk = al_vec_ref(blocks, pbid);
            const pt = xaAirBlkTerm(pblk);
            const pargs = xaAirVOpArg2(head(xaAirTermArgs(pt)));
            const initOp = nth(pidx, pargs);
            const c0 = (al_eq(xaAirVOpTag(initOp), sym("var")) ? (fconsts.get(xaAirVOpArg1(initOp)) ?? null) : null);
            const lblk = al_vec_ref(blocks, lbid);
            const lt = xaAirBlkTerm(lblk);
            const largs = xaAirVOpArg2(head(xaAirTermArgs(lt)));
            const nextOp = nth(pidx, largs);
            if ((!(numberp(c0) && al_eq(xaAirVOpTag(nextOp), sym("var"))))) {
              return null;
            } else {
              const inext = xaAirVOpArg1(nextOp);
              const sp = xaWordZivSplitLatch(xaAirBlkInsts(lblk), 0n, al_len(xaAirBlkInsts(lblk)), ip, ib, inext, null, null, 0n, null, null, null);
              const skipM = mapPut(mapPut(new Map(), hbid, true), lbid, true);
              if (((sp === null) ||
                al_truthy(xaWordZivOtherRefP(blocks, 0n, nb, skipM, nth(3n, sp))) ||
                al_truthy(xaWordZivOpsRefP(xaAirVOpArg2(fref), mapPut(new Map(), ib, true))) ||
                al_truthy(xaWordZivOpsRefP(xaWordZivListSet(largs, pidx, [sym("imm-i"), 0n], null), nth(3n, sp))))) {
                return null;
              } else {
                return xaWordLoopZeroIvBuild(blocks, nb, hbid, pbid, lbid, hblk, pblk, lblk, ip, pidx, c0, lim, d1, i0, i1, ta, tref, fref, pargs, sp, valtbl, blkidx, bm, extra, used);
              }
            }
          }
        }
      }
    }
  }
}

/** Scan blocks `b..nb-1`, shifting eligible pure counted-loop IVs to zero-based `rem = i - L`. */
// local
function xaWordLoopZeroIvScan(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, valtbl: unknown, inCnt: unknown, fconsts: unknown, bm: unknown, extra: unknown, used: unknown): unknown {
  if ((b >= nb)) {
    return cons(bm, extra);
  } else {
    const r = xaWordLoopZeroIvTry(blocks, nb, b, blkidx, valtbl, inCnt, fconsts, bm, extra, used);
    if ((r === null)) {
      return xaWordLoopZeroIvScan(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, inCnt, fconsts, bm, extra, used);
    } else {
      return xaWordLoopZeroIvScan(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, inCnt, fconsts, nth(0n, r), nth(1n, r), nth(2n, r));
    }
  }
}

/** Function-level driver applying zero-based trip-counter IV shifting across `fn`. */
// local
function xaWordLoopZeroIvFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const blkidx = xaAirFnBlkidx(fn);
  const valtbl = xaAirFnValtbl(fn);
  const sc = xaWordLUnrollScanLm(blocks, 0n, nb, blkidx, new Map(), mapPut(new Map(), 0n, 1n));
  const fc = xaWordZivFixConsts(blocks, 0n, nb, new Map());
  const r = xaWordLoopZeroIvScan(blocks, 0n, nb, blkidx, valtbl, tail(sc), fc, new Map(), null, new Map());
  if ((al_len(head(r)) === 0n)) {
    return fn;
  } else {
    const bl0 = xaAirOptHMergeBlks(blocks, 0n, nb, head(r), null);
    const bl1 = (
      (tail(r) === null)
        ? bl0
        : xaAirListToVec(xaAppendFast(xaWordZivV2l(bl0, 0n, al_len(bl0), null), reverse(tail(r))))
    );
    return xaAirOptRebuildFn(fn, bl1);
  }
}

/** Public post-loop-pass cleanup driver called at the end of `xa-air-opt-loop-fn`, verified by `xa-air-opt-loop-fn-ok-p`. */
export function xaWordLoopPostOpt(fn: unknown): unknown {
  const out = xaWordLoopZeroIvFn(xaWordLoopRematIvFn(xaAirOptLicmFn(xaWordLoopPairAddKFn(xaWordLoopPostIter(fn, 4n)))));
  if (al_truthy(xaAirOptLoopFnOkP(out))) {
    return out;
  } else {
    return fn;
  }
}

/** Helper for `xa-word-loop-post-selftest`: parse one single-function AIR-L module, run `fn-op`, and return printed IR. */
// local
function xaWordLoopStRun(src: unknown, useBce: unknown): unknown {
  const pr = xaAirParseStr(src);
  if ((!al_truthy(head(pr)))) {
    return "";
  } else {
    const fn0 = head(xaAirModFuncs(tail(pr)));
    const out = (al_truthy(useBce) ? xaWordLBceSarFn(fn0) : xaWordLoopPostOpt(fn0));
    return xaAirPrintFn(out);
  }
}

/** Soundness self-test for zero-IV, unroll/BCE sar folding (`in-cnt[0] = 1`, `seen-fix`, `largs` ban) and `mv-exact`. */
export function xaWordLoopPostSelftest(): unknown {
  const z1 = xaWordLoopStRun("(air-module m (func f ((i val (fix)) (m i64)) -> (i64) (attrs (effects div) loop-opt)\n                  (block entry ((i val (fix)) (m i64)) (= (ib i64) (l.val.bits i)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (= (inext val) (l.fix.word ib2) (attr tag0 t))\n                    (= (m2 i64) (l.add m (i 1))) (jump entry inext m2))\n                  (block done () (= (c2 b1) (l.eq m (i 0))) (br c2 pre retblk))\n                  (block pre () (= (z val) (h.const (i 0)) (facts fix)) (jump entry z (i 1)))\n                  (block retblk () (ret m))))", null);
  const z2 = xaWordLoopStRun("(air-module m (func f () -> (i64) (attrs (effects div) loop-opt)\n                  (block entry () (= (z val) (h.const (i 0)) (facts fix)) (jump hdr z (i 0)))\n                  (block hdr ((ip val (fix)) (k i64)) (= (ib i64) (l.val.bits ip)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (= (inext val) (l.fix.word ib2) (attr tag0 t)) (jump hdr inext ib2))\n                  (block done () (ret k))))", null);
  const z3 = xaWordLoopStRun("(air-module m (func f () -> (i64) (attrs (effects div) loop-opt)\n                  (block entry () (= (z val) (h.const (i 0)) (facts fix)) (= (c1 val) (h.const (i 10)) (facts fix)) (jump hdr z (i 0)))\n                  (block hdr ((ip val (fix)) (k i64)) (= (ib i64) (l.val.bits ip)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (jump hdr c1 ib2))\n                  (block done () (ret k))))", null);
  const zp = xaWordLoopStRun("(air-module m (func f () -> (i64) (attrs (effects div) loop-opt)\n                  (block entry () (= (z val) (h.const (i 0)) (facts fix)) (jump hdr z (i 1)))\n                  (block hdr ((ip val (fix)) (acc i64)) (= (ib i64) (l.val.bits ip)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (= (inext val) (l.fix.word ib2) (attr tag0 t))\n                    (= (acc2 i64) (l.add acc (i 13))) (jump hdr inext acc2))\n                  (block done () (ret acc))))", null);
  const u1 = xaWordLoopStRun("(air-module m (func f ((lim i64) (x i64)) -> (i64) (attrs (effects div) loop-opt)\n                  (block entry ((lim i64) (x i64)) (= (lv i64) (l.sub lim (i 16))) (= (c b1) (l.lt x lv)) (br c body done))\n                  (block body () (= (i0 i64) (l.sar x (i 3))) (= (x16 i64) (l.add x (i 16))) (= (i1 i64) (l.sar x16 (i 3)))\n                    (= (d i64) (l.sub i1 i0)) (= (g b1) (l.lt lv lim)) (br g (entry lim d) (done2 d)))\n                  (block done () (ret (i 0))) (block done2 ((r i64)) (ret r))))", null);
  const b1 = xaWordLoopStRun("(air-module m (func f ((lim i64) (x i64)) -> (i64) (attrs (effects div) loop-opt)\n                  (block entry ((lim i64) (x i64)) (= (c b1) (l.lt x lim)) (br c body done))\n                  (block body () (= (i0 i64) (l.sar x (i 3))) (= (x16 i64) (l.add x (i 16))) (= (i1 i64) (l.sar x16 (i 3)))\n                    (= (d i64) (l.sub i1 i0)) (jump entry lim d))\n                  (block done () (= (lc i64) (l.add lim (i 16))) (= (g b1) (l.gt lc lim)) (br g (entry lim x) retblk))\n                  (block retblk () (ret x))))", true);
  const mp = xaAirParseStr("(air-module m\n                  (func g ((x val)) -> (val val) (attrs noinline (effects div))\n                    (block entry ((x val)) (= (c val) (h.const (i 1))) (ret x c)))\n                  (func mid ((x val)) -> (val val) (attrs (effects div))\n                    (block entry ((x val)) (= (k b1) (h.null? x)) (br k fast slow))\n                    (block fast () (= (c val) (h.const (i 2))) (ret x c))\n                    (block slow () (tailcall (sym g) x)))\n                  (func top ((x val)) -> (val) (attrs (effects div))\n                    (block entry ((x val)) (= ((a val) (b val)) (call (sym mid) x) (attr mv-exact t)) (ret b))))");
  const mo = (al_truthy(head(mp)) ? xaAirOptHMod(tail(mp)) : cons(null, null));
  const mt = (al_truthy(head(mo)) ? xaAirPrintFn(nth(2n, xaAirModFuncs(tail(mo)))) : "");
  return (
    al_bool((stringFind(z1, "(l.lt ib (i 80))", 0n) >= 0n)) &&
    (
      al_bool((stringFind(z2, "(l.lt ib (i 80))", 0n) >= 0n)) &&
      (
        al_bool((stringFind(z3, "(l.lt ib (i 80))", 0n) >= 0n)) &&
        (
          al_bool((stringFind(zp, "(l.lt ib (i 0))", 0n) >= 0n)) &&
          (
            al_bool((stringFind(u1, "(l.sar x16 (i 3))", 0n) >= 0n)) &&
            (
              al_bool((stringFind(b1, "(l.sar x16 (i 3))", 0n) >= 0n)) &&
              (
                al_bool((stringFind(mt, "(call (sym g)", 0n) >= 0n)) &&
                al_bool((stringFind(mt, "(attr mv-exact t)", 0n) >= 0n))
              )
            )
          )
        )
      )
    )
  );
}

/** True when a static `f64` data payload represents exact IEEE-754 `+0.0` (never `-0.0` or non-zero). */
// local
function xaAirOptHF64PosZeroP(payload: unknown): unknown {
  if (f64p(payload)) {
    return (al_bool((payload === 0.0)) && al_equal(f64ToStr(payload), "0.0"));
  } else if (stringp(payload)) {
    return (al_equal(payload, "0.0") || (al_equal(payload, "0") || al_equal(payload, "+0.0")));
  } else {
    return null;
  }
}

/** Records extra static-data metadata (`literal-vecs` and exact `+0.0` `f64-zeros`) into `data-kinds`. */
// local
function xaAirOptHDkExtra(next: unknown, acc: unknown, name: unknown, kind: unknown, payload: unknown): unknown {
  if ((al_equal(kind, "vec") && vecp(payload))) {
    const old = (acc.get(sym("literal-vecs")) ?? null);
    return mapPut(next, sym("literal-vecs"), mapPut(((old === null) ? new Map() : old), name, payload));
  } else if ((al_equal(kind, "f64") && al_truthy(xaAirOptHF64PosZeroP(payload)))) {
    const old = (acc.get(sym("f64-zeros")) ?? null);
    return mapPut(next, sym("f64-zeros"), mapPut(((old === null) ? new Map() : old), name, true));
  } else {
    return next;
  }
}

/** Indexes static data kinds for cloning, boxed literal payloads, `+0.0` labels, and symbol escapes (`'data-esc`). */
export function xaAirOptHInlineBuildDataKinds(dataList: unknown, acc: unknown): unknown {
  if ((dataList === null)) {
    return acc;
  } else {
    const d = head(dataList);
    const name = al_str(nth(0n, d));
    const kind = al_str(nth(1n, d));
    const payload = nth(2n, d);
    const acc0 = (
      ((acc.get(sym("data-esc")) ?? null) === null)
        ? mapPut(acc, sym("data-esc"), xaAirIpa2ScanData(dataList, new Map()))
        : acc
    );
    const next = mapPut(acc0, name, kind);
    return xaAirOptHInlineBuildDataKinds(tail(dataList), xaAirOptHDkExtra(next, acc0, name, kind, payload));
  }
}

/** Stamps `(attr f64-zero t)` onto `(h.const (data lbl))` instructions whose label is in `f0m`. */
// local
function xaAirOptHStampF0Insts(insts: readonly unknown[], i: bigint, n: bigint, f0m: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts), chg);
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirInstOp(ins);
    const opstr = (stringp(op) ? op : al_str(op));
    const args = xaAirInstArgs(ins);
    const attrs = xaAirInstAttrs(ins);
    const hit = (
      al_equal(opstr, "h.const") &&
      (
        pairp(args) &&
        (
          al_eq(xaAirVOpTag(head(args)), sym("imm-data")) &&
          (
            al_bool(f0m.has(al_str(xaAirVOpArg1(head(args))))) &&
            al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "f64-zero")))))
          )
        )
      )
    );
    const ins1 = (
      al_truthy(hit)
        ? xaAirMkInst(
          xaAirInstDsts(ins),
          op,
          args,
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          cons(["f64-zero", true], attrs)
        )
        : ins
    );
    const nacc = (al_truthy(chg) ? cons(ins1, acc) : (al_truthy(hit) ? cons(ins1, xaAirOptGvnPrefix(insts, 0n, i, null)) : null));
    return xaAirOptHStampF0Insts(insts, al_wrap((i + 1n)), n, f0m, nacc, (al_truthy(chg) ? chg : hit));
  }
}

/** Applies `xa-air-opt-h-stamp-f0-insts` across blocks `b..nb-1`, returning `(blocks . changed)`. */
// local
function xaAirOptHStampF0Blks(blocks: readonly unknown[], b: bigint, nb: bigint, f0m: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blocks), chg);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const r = xaAirOptHStampF0Insts(insts, 0n, al_len(insts), f0m, null, null);
    const nblk = (
      al_truthy(tail(r))
        ? xaAirMkBlk(
          xaAirBlkId(blk),
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          head(r),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        )
        : blk
    );
    return xaAirOptHStampF0Blks(blocks, al_wrap((b + 1n)), nb, f0m, cons(nblk, acc), (al_truthy(chg) ? chg : tail(r)));
  }
}

/** Stamps verified `+0.0` data attributes on `loop-opt` functions for branchless `fabs` shadow-box soundness. */
// local
function xaAirOptHStampF0Fns(funcs: unknown, orig: unknown, f0m: unknown, acc: unknown, chg: unknown): unknown {
  if ((funcs === null)) {
    if (al_truthy(chg)) {
      return reverse(acc);
    } else {
      return orig;
    }
  } else {
    const fn = head(funcs);
    const ok = (
      al_truthy(xaAirOptLicmTagP(xaAirFnAttrs(fn), "loop-opt"))
        ? al_bool((!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "h-final")))))
        : null
    );
    const r = (
      al_truthy(ok)
        ? xaAirOptHStampF0Blks(xaAirFnBlocks(fn), 0n, al_len(xaAirFnBlocks(fn)), f0m, null, null)
        : null
    );
    const fchg = ((!(r === null)) ? tail(r) : null);
    const nfn = (al_truthy(fchg) ? xaAirOptRebuildFnBi(fn, head(r), xaAirFnBlkidx(fn)) : fn);
    return xaAirOptHStampF0Fns(tail(funcs), orig, f0m, cons(nfn, acc), (al_truthy(chg) ? chg : fchg));
  }
}

/** Runs `-O2` multi-value return-slot fact stamping and exact `+0.0` `f64` data tagging with zero `-O1` allocation. */
export function xaAirOptHMvStampFnsDk(funcs: unknown, dataKinds: unknown): unknown {
  if ((!al_truthy(xaAirOptParAnyLoopOptP(funcs)))) {
    return funcs;
  } else {
    const f1 = xaAirOptHMvStampFns(funcs);
    const f0m = (mapp(dataKinds) ? (dataKinds.get(sym("f64-zeros")) ?? null) : null);
    if (((f0m === null) || (al_len(f0m) === 0n))) {
      return f1;
    } else {
      return xaAirOptHStampF0Fns(f1, f1, f0m, null, null);
    }
  }
}

/** ---------------------------------------------------------------------------- Bit-Exact `(l.sar x (i 3))`. */
export function xaAirS3InstUw(op: unknown, as: unknown, uwM: unknown, valtbl: unknown): bigint {
  if ((al_equal(op, "l.ctz") || al_equal(op, "l.clz") || al_equal(op, "l.popcnt"))) {
    return 7n;
  } else if ((al_equal(op, "l.zext") &&
    pairp(as) &&
    pairp(tail(as)) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
    const st = xaAirVValType(xaAirVOpArg1(nth(1n, as)), valtbl);
    if (al_truthy(xaAirVTypeIsP(st, "i8"))) {
      return 8n;
    } else if (al_truthy(xaAirVTypeIsP(st, "i16"))) {
      return 16n;
    } else if (al_truthy(xaAirVTypeIsP(st, "i32"))) {
      return 32n;
    } else {
      return 64n;
    }
  } else if ((al_equal(op, "l.shr") &&
    pairp(as) &&
    pairp(tail(as)) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")))) {
    const k = xaAirVOpArg1(nth(1n, as));
    if ((al_truthy(xaAirS3FixnumP(k)) && (k >= 1n) && (k <= 63n))) {
      return al_wrap((64n - k));
    } else {
      return 64n;
    }
  } else if ((al_equal(op, "l.and") &&
    pairp(as) &&
    pairp(tail(as)) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")))) {
    const m = xaAirVOpArg1(nth(1n, as));
    if (((!numberp(m)) || f64p(m) || (m < 0n))) {
      return 64n;
    } else if ((m <= 255n)) {
      return 8n;
    } else if ((m <= 65535n)) {
      return 16n;
    } else if ((m <= 4294967295n)) {
      return 32n;
    } else if ((m <= 1152921504606846975n)) {
      return 60n;
    } else {
      return 64n;
    }
  } else if (((al_equal(op, "l.or") || al_equal(op, "l.xor")) &&
    pairp(as) &&
    pairp(tail(as)) &&
    al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
    const u0 = (uwM.get(xaAirVOpArg1(nth(0n, as))) ?? null);
    const u1 = (uwM.get(xaAirVOpArg1(nth(1n, as))) ?? null);
    const w0 = (((!(u0 === null)) && (u0 >= 0n) && (u0 <= 64n)) ? u0 : 64n);
    const w1 = (((!(u1 === null)) && (u1 >= 0n) && (u1 <= 64n)) ? u1 : 64n);
    if ((w0 > w1)) {
      return w0;
    } else {
      return w1;
    }
  } else if ((al_equal(op, "l.shl") &&
    pairp(as) &&
    pairp(tail(as)) &&
    al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")))) {
    const k = xaAirVOpArg1(nth(1n, as));
    const u0 = (uwM.get(xaAirVOpArg1(nth(0n, as))) ?? null);
    const w0 = (((!(u0 === null)) && (u0 >= 0n) && (u0 <= 64n)) ? u0 : 64n);
    if ((al_truthy(xaAirS3FixnumP(k)) && (k >= 0n) && (k <= 63n) && (al_wrap((w0 + k)) < 64n))) {
      return al_wrap((w0 + k));
    } else {
      return 64n;
    }
  } else {
    return 64n;
  }
}

/** True when `(l.sar (l.shl v (i 3)) (i 3)) === v` for all values of `v` (signed or unsigned <= 60 bits). */
export function xaAirS3Fits60P(v: unknown, defM: unknown, uwM: unknown, valtbl: unknown): unknown {
  const u = (uwM.get(v) ?? null);
  return (
    ((!(u === null)) && (u >= 0n) && (u <= 60n))
      ? true
      : (() => {
        const ins = (defM.get(v) ?? null);
        if ((ins === null)) {
          return null;
        } else {
          const op = al_str(xaAirInstOp(ins));
          const as = xaAirInstArgs(ins);
          return al_or(
            (
              al_equal(op, "l.sext")
                ? (
                  pairp(as)
                    ? (
                      pairp(tail(as))
                        ? (
                          al_eq(xaAirVOpTag(nth(1n, as)), sym("var"))
                            ? (() => {
                              const st = xaAirVValType(xaAirVOpArg1(nth(1n, as)), valtbl);
                              return al_or(
                                xaAirVTypeIsP(st, "i32"),
                                () => al_or(xaAirVTypeIsP(st, "i16"), () => xaAirVTypeIsP(st, "i8"))
                              );
                            })()
                            : null
                        )
                        : null
                    )
                    : null
                )
                : null
            ),
            () => (
              al_equal(op, "l.sar")
                ? (
                  pairp(as)
                    ? (
                      pairp(tail(as))
                        ? (
                          al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i"))
                            ? (() => {
                              const k = xaAirVOpArg1(nth(1n, as));
                              return (al_truthy(xaAirS3FixnumP(k)) ? (al_bool((k >= 3n)) && al_bool((k <= 63n))) : null);
                            })()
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
      })()
  );
}

/** Rewrite `(l.sar v (i 3))` in one block using intra-block `def-m`/`uw-m`. */
export function xaAirS3TryRw(v: unknown, defM: unknown, uwM: unknown, valtbl: unknown): unknown {
  const ins = (defM.get(v) ?? null);
  if ((ins === null)) {
    return null;
  } else {
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if ((al_equal(op, "l.shl") &&
      pairp(as) &&
      pairp(tail(as)) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")))) {
      const x = xaAirVOpArg1(nth(0n, as));
      const k = xaAirVOpArg1(nth(1n, as));
      const ux = (uwM.get(x) ?? null);
      const wx = (((!(ux === null)) && (ux >= 0n) && (ux <= 64n)) ? ux : 64n);
      if ((al_equal(k, 3n) && al_truthy(xaAirS3Fits60P(x, defM, uwM, valtbl)))) {
        return [sym("copy"), x];
      } else if ((al_truthy(xaAirS3FixnumP(k)) && (k > 3n) && (k <= 60n) && (al_wrap((wx + k)) <= 63n))) {
        return [sym("shl"), x, al_wrap((k - 3n))];
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

// local
function xaAirS3RwInsts(insts: readonly unknown[], i: bigint, n: bigint, defM: unknown, uwM: unknown, valtbl: unknown, pfx: unknown, subM: unknown, taken: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts), chg, taken, subM];
  } else {
    const orig = al_vec_ref(insts, i);
    const ins = (
      (al_len(subM) === 0n)
        ? orig
        : xaAirMkInst(
          xaAirInstDsts(orig),
          xaAirInstOp(orig),
          xaAirOptSubstOps(xaAirInstArgs(orig), subM, null),
          xaAirInstFacts(orig),
          xaAirInstSrc(orig),
          xaAirInstAttrs(orig)
        )
    );
    const subC = (al_truthy(chg) ? chg : al_bool((!(al_eq(orig, ins)))));
    const op = al_str(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    const one = (
      pairp(ds) &&
      (al_bool((tail(ds) === null)) && al_equal(al_str(xaAirVDstType(head(ds))), "i64"))
    );
    const d0 = (al_truthy(one) ? xaAirVDstName(head(ds)) : null);
    const isSar3 = (
      al_truthy(one)
        ? (
          al_equal(op, "l.sar") &&
          (
            pairp(as) &&
            (
              pairp(tail(as)) &&
              (
                al_bool((tail(tail(as)) === null)) &&
                (
                  al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
                  (al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(1n, as)), 3n))
                )
              )
            )
          )
        )
        : null
    );
    const r0 = (al_truthy(isSar3) ? xaAirS3TryOp(nth(0n, as), defM, uwM, valtbl, 2n) : null);
    const baseAcc = (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null));
    const cr = (
      (!(r0 === null))
        ? null
        : xaAirS3TryCmp(ins, op, ds, as, defM, uwM, valtbl, (pfx + numberToString(i)), taken, baseAcc)
    );
    if (((!(r0 === null)) && al_eq(head(r0), sym("copy")))) {
      const xn = nth(1n, r0);
      const nins = xaAirMkInst(
        ds,
        "l.add",
        [[sym("var"), xn], [sym("imm-i"), 0n]],
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      const ux = (uwM.get(xn) ?? null);
      return xaAirS3RwInsts(insts, al_wrap((i + 1n)), n, mapPut(defM, d0, nins), ((ux === null) ? uwM : mapPut(uwM, d0, ux)), valtbl, pfx, mapPut(subM, d0, [sym("var"), xn]), taken, cons(nins, baseAcc), true);
    } else if (((!(r0 === null)) && al_eq(head(r0), sym("shl")))) {
      const nins = xaAirMkInst(
        ds,
        "l.shl",
        [[sym("var"), nth(1n, r0)], [sym("imm-i"), nth(2n, r0)]],
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      const nw = xaAirS3InstUw("l.shl", xaAirInstArgs(nins), uwM, valtbl);
      return xaAirS3RwInsts(insts, al_wrap((i + 1n)), n, mapPut(defM, d0, nins), ((nw < 64n) ? mapPut(uwM, d0, nw) : uwM), valtbl, pfx, subM, taken, cons(nins, baseAcc), true);
    } else if (((!(r0 === null)) && al_eq(head(r0), sym("bw")))) {
      const ipfx = (pfx + numberToString(i));
      const ea = xaAirS3EmitR(nth(2n, r0), (ipfx + "a"), valtbl, taken, baseAcc);
      const eb = xaAirS3EmitR(nth(3n, r0), (ipfx + "b"), valtbl, nth(2n, ea), nth(1n, ea));
      const nins = xaAirMkInst(
        ds,
        nth(1n, r0),
        [nth(0n, ea), nth(0n, eb)],
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      return xaAirS3RwInsts(insts, al_wrap((i + 1n)), n, mapPut(defM, d0, nins), uwM, valtbl, pfx, subM, nth(2n, eb), cons(nins, nth(1n, eb)), true);
    } else if ((!(cr === null))) {
      return xaAirS3RwInsts(insts, al_wrap((i + 1n)), n, defM, uwM, valtbl, pfx, subM, nth(1n, cr), nth(0n, cr), true);
    } else {
      return xaAirS3RwInsts(insts, al_wrap((i + 1n)), n, defM, uwM, valtbl, pfx, subM, taken, (al_truthy(chg) ? cons(ins, acc) : (al_truthy(subC) ? cons(ins, baseAcc) : null)), subC);
    }
  }
}

// local
function xaAirS3RwBlks(blocks: readonly unknown[], b: bigint, nb: bigint, defM: unknown, uwM: unknown, valtbl: unknown, taken: unknown, subM: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blocks), chg, subM];
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const r = xaAirS3RwInsts(insts, 0n, al_len(insts), defM, uwM, valtbl, ("_s3_" + numberToString(b) + "_"), subM, taken, null, null);
    const tm0 = xaAirBlkTerm(blk);
    const sm1 = nth(3n, r);
    const tm1 = (
      ((tm0 === null) || (al_len(sm1) === 0n))
        ? tm0
        : xaAirMkTerm(
          xaAirTermOp(tm0),
          xaAirOptSubstOps(xaAirTermArgs(tm0), sm1, null),
          xaAirTermSrc(tm0),
          xaAirTermAttrs(tm0)
        )
    );
    const bchg = al_or(nth(1n, r), () => al_bool((!(al_eq(tm0, tm1)))));
    const nblk = (
      al_truthy(bchg)
        ? xaAirMkBlk(
          xaAirBlkId(blk),
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          nth(0n, r),
          tm1,
          xaAirBlkAttrs(blk)
        )
        : blk
    );
    return xaAirS3RwBlks(blocks, al_wrap((b + 1n)), nb, defM, uwM, valtbl, nth(2n, r), sm1, cons(nblk, acc), (al_truthy(chg) ? chg : bchg));
  }
}

/** Public entry: Bit-exact cross-block `(l.sar x 3)` / `l.cmp (l.shl x 3)` cancel + BCE pair merge + raw IV unbox. */
export function xaAirOptSar3CancelFn(fn0: unknown): unknown {
  const fn = xaAirOptUnboxSarFn(xaAirOptBcePairFn(fn0));
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const vt = xaAirFnValtbl(fn);
    const defM = xaAirS3CollectDefs(blocks, 0n, nb, new Map());
    const uwM = xaAirS3PropUw(blocks, 3n, new Map(), vt);
    const r = xaAirS3RwBlks(blocks, 0n, nb, defM, uwM, vt, new Map(), new Map(), null, null);
    if ((!(al_truthy(nth(1n, r))))) {
      return fn;
    } else {
      const blks1 = nth(0n, r);
      const sm = nth(2n, r);
      const blks2 = ((al_len(sm) === 0n) ? blks1 : xaAirOptApplySubstBlks(blks1, 0n, nb, sm, null));
      return xaAirOptDceFn(xaAirOptRebuildFnBi(fn, blks2, xaAirFnBlkidx(fn)));
    }
  }
}

/** Match an `i32` min/max `l.select` node (`tag-p = nil`, untagged `i64`), returning `('mm vop A B)` or nil. */
export function xaAirOptLvMmtI32Sel(b: unknown, d: bigint, lp: unknown, iv: unknown, fx: unknown): unknown {
  const sa = (
    ((d > 0n) && al_equal(xaAirOptLoopDefOp(b, fx), "l.select"))
      ? xaAirOptLoopDefArgs(b, fx)
      : null
  );
  const cm = ((xaListLen(sa) === 3n) ? xaAirOptLvMmtCmp(nth(0n, sa), fx) : null);
  const c0 = ((cm === null) ? null : nth(1n, cm));
  const c1 = ((cm === null) ? null : nth(2n, cm));
  const ta = ((cm === null) ? null : nth(1n, sa));
  const fa = ((cm === null) ? null : nth(2n, sa));
  const ct = ((cm === null) ? null : (al_truthy(xaAirOptLvMmtSelSameP(ta, c0, lp, fx)) ? c0 : (al_truthy(xaAirOptLvMmtSelSameP(ta, c1, lp, fx)) ? c1 : null)));
  const cf = ((ct === null) ? null : (al_truthy(xaAirOptLvMmtSelSameP(fa, c0, lp, fx)) ? c0 : (al_truthy(xaAirOptLvMmtSelSameP(fa, c1, lp, fx)) ? c1 : null)));
  const dir = (
    ((cf === null) || al_equal(ct, cf))
      ? null
      : xaAirOptLvMmDir(nth(0n, cm), c0, c1, ct, cf, true)
  );
  const na = ((dir === null) ? null : xaAirOptLvMmtI32(ta, al_wrap((d - 1n)), null, lp, iv, fx));
  const nb = ((na === null) ? null : xaAirOptLvMmtI32(fa, al_wrap((d - 1n)), null, lp, iv, fx));
  if ((nb === null)) {
    return null;
  } else {
    return [sym("mm"), head(dir), na, nb];
  }
}

/** `('mm vop A B)` of an `i32` diamond dm (children resolved by xa-air-opt-lv-mmt-i32 at depth d - 1), or nil. */
export function xaAirOptLvMmtI32Dm(dm: unknown, d: bigint, lp: unknown, iv: unknown, fx: unknown): unknown {
  const ct = xaAirOptLvMmtCorr(nth(3n, dm), nth(1n, dm), nth(2n, dm), fx);
  const cf = xaAirOptLvMmtCorr(nth(4n, dm), nth(1n, dm), nth(2n, dm), fx);
  const dir = (
    ((ct === null) || (cf === null) || al_equal(ct, cf))
      ? null
      : xaAirOptLvMmDir(nth(0n, dm), nth(1n, dm), nth(2n, dm), ct, cf, true)
  );
  const na = ((dir === null) ? null : xaAirOptLvMmtI32(ct, al_wrap((d - 1n)), true, lp, iv, fx));
  const nb = ((na === null) ? null : xaAirOptLvMmtI32(cf, al_wrap((d - 1n)), true, lp, iv, fx));
  if ((nb === null)) {
    return null;
  } else {
    return [sym("mm"), head(dir), na, nb];
  }
}

/** True when `bid` is a 3-inst `f64` rebox block of `anm` jumping to `jnm` with the fresh box, or returning it if `jnm` nil. */
// local
function xaAirOptLvMvBoxBlkP(bid: unknown, anm: unknown, jnm: unknown, blocks: unknown): unknown {
  const blk = (numberp(bid) ? al_vec_ref(blocks, bid) : null);
  const ins = ((blk === null) ? null : xaAirBlkInsts(blk));
  const term = ((blk === null) ? null : xaAirBlkTerm(blk));
  const p = (
    ((!(ins === null)) && (al_len(ins) === 3n))
      ? [sym("var"), nth(0n, head(xaAirInstDsts(al_vec_ref(ins, 0n))))]
      : null
  );
  const sa = ((p === null) ? null : xaAirInstArgs(al_vec_ref(ins, 1n)));
  const bx = ((p === null) ? null : [sym("var"), nth(0n, head(xaAirInstDsts(al_vec_ref(ins, 2n))))]);
  const top = ((term === null) ? "" : xaAirOptLicmOpstr(xaAirTermOp(term)));
  const tas = ((term === null) ? null : xaAirTermArgs(term));
  return (
    (!(p === null))
      ? (
        (xaAirBlkParams(blk) === null)
          ? (
            al_equal(xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(ins, 0n))), "l.alloc")
              ? (
                al_equal(xaAirInstArgs(al_vec_ref(ins, 0n)), [[sym("imm-i"), 16n], [sym("imm-i"), 4312n]])
                  ? (
                    al_equal(xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(ins, 1n))), "l.store")
                      ? (
                        (xaListLen(sa) === 4n)
                          ? (
                            pairp(nth(0n, sa))
                              ? (
                                al_equal(al_str(nth(1n, nth(0n, sa))), "f64")
                                  ? (
                                    al_equal(nth(1n, sa), p)
                                      ? (
                                        al_equal(xaAirOptLoopImm(nth(2n, sa)), 8n)
                                          ? (
                                            al_equal(nth(3n, sa), [sym("var"), anm])
                                              ? (
                                                al_equal(xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(ins, 2n))), "l.tag")
                                                  ? (
                                                    al_equal(xaAirInstArgs(al_vec_ref(ins, 2n)), [p, [sym("imm-i"), 5n]])
                                                      ? (
                                                        (jnm === null)
                                                          ? (al_equal(top, "ret") && al_equal(tas, [bx]))
                                                          : (
                                                            al_equal(top, "jump")
                                                              ? (
                                                                (xaListLen(tas) === 1n)
                                                                  ? (
                                                                    al_truthy(xaAirOptLoopRefP(head(tas)))
                                                                      ? (al_equal(nth(1n, head(tas)), jnm) && al_equal(nth(2n, head(tas)), [bx]))
                                                                      : null
                                                                  )
                                                                  : null
                                                              )
                                                              : null
                                                          )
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
      )
      : null
  );
}

/** Walk a `raw-mv` exit chain from block `bid` collecting `(c-name . u-name)` pairs into `acc` (depth <= 6); else nil. */
// local
function xaAirOptLvMvExitWalk(bid: unknown, blocks: unknown, blkidx: unknown, hps: unknown, d: bigint, acc: unknown): unknown {
  const blk = ((numberp(bid) && (d <= 6n)) ? al_vec_ref(blocks, bid) : null);
  const ins = ((blk === null) ? null : xaAirBlkInsts(blk));
  const term = ((blk === null) ? null : xaAirBlkTerm(blk));
  const top = ((term === null) ? "" : xaAirOptLicmOpstr(xaAirTermOp(term)));
  const ta = ((term === null) ? null : xaAirTermArgs(term));
  if ((blk === null)) {
    return null;
  } else if (((al_len(ins) === 0n) && al_equal(top, "ret"))) {
    return acc;
  } else if (((al_len(ins) === 2n) &&
    al_equal(top, "br") &&
    (xaListLen(ta) === 3n) &&
    al_equal(xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(ins, 0n))), "l.val.bits") &&
    al_equal(xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(ins, 1n))), "l.eq") &&
    al_truthy(xaAirOptLicmVarP(head(xaAirInstArgs(al_vec_ref(ins, 0n))))) &&
    al_equal(xaAirInstArgs(al_vec_ref(ins, 1n)), [[sym("var"), nth(0n, head(xaAirInstDsts(al_vec_ref(ins, 0n))))], [sym("imm-i"), 7n]]) &&
    al_equal(nth(0n, ta), [sym("var"), nth(0n, head(xaAirInstDsts(al_vec_ref(ins, 1n))))]) &&
    al_truthy(xaAirOptLoopRefP(nth(1n, ta))) &&
    al_truthy(xaAirOptLoopRefP(nth(2n, ta))) &&
    (nth(2n, nth(1n, ta)) === null))) {
    const cnm = nth(1n, head(xaAirInstArgs(al_vec_ref(ins, 0n))));
    const bbid = (blkidx.get(nth(1n, nth(1n, ta))) ?? null);
    const jnm = nth(1n, nth(2n, ta));
    const jbid = (blkidx.get(jnm) ?? null);
    const jargs = nth(2n, nth(2n, ta));
    const bblk = (numberp(bbid) ? al_vec_ref(blocks, bbid) : null);
    const bins = ((bblk === null) ? null : xaAirBlkInsts(bblk));
    const uop = (
      ((!(bins === null)) && (al_len(bins) === 3n))
        ? nth(3n, xaAirInstArgs(al_vec_ref(bins, 1n)))
        : null
    );
    const unm = (al_truthy(xaAirOptLicmVarP(uop)) ? nth(1n, uop) : null);
    if (((unm === null) || (!numberp(jbid)))) {
      return null;
    } else if ((al_equal(jargs, [[sym("var"), cnm]]) &&
      (xaListLen(xaAirBlkParams(al_vec_ref(blocks, jbid))) === 1n) &&
      al_truthy(xaAirOptLvMvBoxBlkP(bbid, unm, jnm, blocks)))) {
      return xaAirOptLvMvExitWalk(jbid, blocks, blkidx, hps, al_wrap((d + 1n)), cons(cons(cnm, unm), acc));
    } else if (((jargs === null) &&
      al_truthy(xaAirOptLvRetBlkP(jbid, [sym("var"), cnm], blocks)) &&
      al_truthy(xaAirOptLvMvBoxBlkP(bbid, unm, null, blocks)))) {
      return cons(cons(cnm, unm), acc);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Count operand occurrences of `cv` across blocks OUTSIDE `body` set. */
// local
function xaAirOptLvOutUses(blocks: unknown, b: bigint, nb: bigint, body: unknown, cv: unknown, acc: bigint): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    return xaAirOptLvOutUses(blocks, al_wrap((b + 1n)), nb, body, cv, (
      body.has(b)
        ? acc
        : xaAirOptLvTermUses(
          ((term === null) ? null : xaAirTermArgs(term)),
          cv,
          xaAirOptLvInstUses(insts, 0n, al_len(insts), cv, acc)
        )
    ));
  }
}

/** Validate `(cnm . unm)` pairs from exit walk against header params and preheader entry: map `cidx -> uidx`. */
// local
function xaAirOptLvMvCacheVal(prs: unknown, hps: unknown, lp: unknown, iv: unknown, fx: unknown, m: unknown): unknown {
  if ((prs === null)) {
    return m;
  } else {
    const cnm = head(head(prs));
    const unm = tail(head(prs));
    const cidx = xaAirOptLoopParamIdx(hps, cnm, 0n);
    const uidx = xaAirOptLoopParamIdx(hps, unm, 0n);
    const blocks = al_vec_ref(fx, 0n);
    const nb = al_len(blocks);
    const pc = ((cidx >= 0n) ? nth(cidx, al_vec_ref(lp, 7n)) : null);
    const pu = ((uidx >= 0n) ? nth(uidx, al_vec_ref(lp, 7n)) : null);
    const la = ((pu === null) ? null : xaAirOptLoopDefArgs(pu, fx));
    const preOk = (
      (al_equal(xaAirOptLoopDefOp(pc, fx), "h.const") &&
        al_equal(xaAirOptLoopDefArgs(pc, fx), [[sym("imm-nil")]]))
        ? true
        : (
          al_truthy(xaAirOptLicmVarP(pc))
            ? (
              al_equal(xaAirOptLoopDefOp(pu, fx), "l.load") &&
              (
                al_bool((xaListLen(la) === 3n)) &&
                (
                  pairp(nth(0n, la)) &&
                  (
                    al_equal(al_str(nth(1n, nth(0n, la))), "f64") &&
                    (al_equal(nth(1n, la), pc) && al_equal(xaAirOptLoopImm(nth(2n, la)), 3n))
                  )
                )
              )
            )
            : null
        )
    );
    const ivIdx = ((iv === null) ? -1n : al_vec_ref(iv, 0n));
    const outU = (
      ((cidx >= 0n) &&
        (uidx >= 0n) &&
        (!(cidx === ivIdx)) &&
        (!(uidx === ivIdx)) &&
        al_equal(nth(1n, nth(cidx, hps)), "val") &&
        al_equal(nth(1n, nth(uidx, hps)), "f64") &&
        al_truthy(preOk))
        ? xaAirOptLvOutUses(blocks, 0n, nb, al_vec_ref(lp, 1n), [sym("var"), cnm], 0n)
        : -1n
    );
    return xaAirOptLvMvCacheVal(tail(prs), hps, lp, iv, fx, ((outU === 2n) ? mapPut(m, cidx, uidx) : m));
  }
}

/** Extract the exit `blk-ref` of header `H` (from `iv` if given, else the `br` arm outside `lp`'s body set). */
// local
function xaAirOptLvMvEref(lp: unknown, iv: unknown, fx: unknown): unknown {
  if ((!(iv === null))) {
    return al_vec_ref(iv, 7n);
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(al_vec_ref(fx, 0n), al_vec_ref(lp, 0n)));
    const ta = (
      ((!(tm === null)) && al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br"))
        ? xaAirTermArgs(tm)
        : null
    );
    const r1 = ((xaListLen(ta) === 3n) ? nth(1n, ta) : null);
    const r2 = ((xaListLen(ta) === 3n) ? nth(2n, ta) : null);
    const b1 = (al_truthy(xaAirOptLoopRefP(r1)) ? ((al_vec_ref(fx, 1n)).get(nth(1n, r1)) ?? null) : null);
    const b2 = (al_truthy(xaAirOptLoopRefP(r2)) ? ((al_vec_ref(fx, 1n)).get(nth(1n, r2)) ?? null) : null);
    if ((numberp(b1) && (!((al_vec_ref(lp, 1n)).has(b1))))) {
      return r1;
    } else if ((numberp(b2) && (!((al_vec_ref(lp, 1n)).has(b2))))) {
      return r2;
    } else {
      return null;
    }
  }
}

/** Proven lazy-rebox `f64` cache map `cidx -> uidx` of loop `lp` (supports 1..6 `(values f64 ...)` exit chains). */
export function xaAirOptLvMvCacheMap(lp: unknown, iv: unknown, fx: unknown): unknown {
  const eref = xaAirOptLvMvEref(lp, iv, fx);
  const eb = (
    ((!(eref === null)) && (nth(2n, eref) === null))
      ? ((al_vec_ref(fx, 1n)).get(nth(1n, eref)) ?? null)
      : null
  );
  const hps = xaAirBlkParams(al_vec_ref(al_vec_ref(fx, 0n), al_vec_ref(lp, 0n)));
  const eblk = (numberp(eb) ? al_vec_ref(al_vec_ref(fx, 0n), eb) : null);
  const prs = (
    ((!(eblk === null)) && (xaAirBlkParams(eblk) === null))
      ? xaAirOptLvMvExitWalk(eb, al_vec_ref(fx, 0n), al_vec_ref(fx, 1n), hps, 0n, null)
      : null
  );
  return xaAirOptLvMvCacheVal(prs, hps, lp, iv, fx, new Map());
}

/** True when every attr in `ats` is an `alloc-batch-*` hint safe to strip when a batch member is deleted. */
// local
function xaAirOptLvAllocAttrsOkP(ats: unknown): unknown {
  if ((ats === null)) {
    return true;
  } else if ((pairp(head(ats)) &&
    al_truthy((() => {
      const k = al_str(head(head(ats)));
      return (al_equal(k, "alloc-batch-total") || al_equal(k, "alloc-batch-member"));
    })()))) {
    return xaAirOptLvAllocAttrsOkP(tail(ats));
  } else {
    return null;
  }
}

/** Strip `alloc-batch-*` attrs from `ats` so surviving `l.alloc`s in the block keep standalone heap-limit checks. */
// local
function xaAirOptLvStripBatch(ats: unknown, acc: unknown): unknown {
  if ((ats === null)) {
    return reverse(acc);
  } else if ((pairp(head(ats)) &&
    al_truthy((() => {
      const k = al_str(head(head(ats)));
      return (al_equal(k, "alloc-batch-total") || al_equal(k, "alloc-batch-member"));
    })()))) {
    return xaAirOptLvStripBatch(tail(ats), acc);
  } else {
    return xaAirOptLvStripBatch(tail(ats), cons(head(ats), acc));
  }
}

/** Match a fresh 16-byte `f64` box `(alloc 16 4312; store f64 +8 fv; tag 5)` defining `rnm`: `(list pnm fv bid)` or nil. */
// local
function xaAirOptLvBoxTriple(rnm: unknown, lp: unknown, fx: unknown): unknown {
  const blocks = al_vec_ref(fx, 0n);
  const nb = al_len(blocks);
  const tins = xaAirOptLoopDef(rnm, fx);
  const ta = (
    ((!(tins === null)) && al_equal(xaAirOptLicmOpstr(xaAirInstOp(tins)), "l.tag"))
      ? xaAirInstArgs(tins)
      : null
  );
  const pnm = (
    ((xaListLen(ta) === 2n) &&
      al_truthy(xaAirOptLicmVarP(nth(0n, ta))) &&
      al_equal(xaAirOptLoopImm(nth(1n, ta)), 5n))
      ? nth(1n, nth(0n, ta))
      : null
  );
  const ains = ((pnm === null) ? null : xaAirOptLoopDef(pnm, fx));
  const asite = ((pnm === null) ? null : xaAirOptLicmSite(pnm, al_vec_ref(fx, 2n), blocks));
  const tsite = ((pnm === null) ? null : xaAirOptLicmSite(rnm, al_vec_ref(fx, 2n), blocks));
  if ((!((!(ains === null)) &&
    pairp(asite) &&
    pairp(tsite) &&
    (nth(0n, asite) === nth(0n, tsite)) &&
    (al_vec_ref(lp, 1n)).has(nth(0n, asite)) &&
    al_truthy(xaAirOptLvAllocAttrsOkP(xaAirInstAttrs(ains))) &&
    al_equal(xaAirOptLicmOpstr(xaAirInstOp(ains)), "l.alloc") &&
    al_equal(xaAirInstArgs(ains), [[sym("imm-i"), 16n], [sym("imm-i"), 4312n]]) &&
    (xaAirOptLvVarUses(blocks, 0n, nb, [sym("var"), pnm], 0n) === 2n)))) {
    return null;
  } else {
    const fv = xaAirOptLvBoxFindSt(xaAirBlkInsts(al_vec_ref(blocks, nth(0n, asite))), 0n, pnm);
    if ((fv === null)) {
      return null;
    } else {
      return [pnm, fv, nth(0n, asite)];
    }
  }
}

/** Find `(l.store (type f64) (var pnm) (i 8) fv)` in `insts[i..)` returning `fv` (var of type `f64`), else nil. */
// local
function xaAirOptLvBoxFindSt(insts: unknown, i: bigint, pnm: unknown): unknown {
  if ((i >= al_len(insts))) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const sa = xaAirInstArgs(ins);
    if ((al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.store") &&
      (xaListLen(sa) === 4n) &&
      pairp(nth(0n, sa)) &&
      al_equal(al_str(nth(1n, nth(0n, sa))), "f64") &&
      al_equal(nth(1n, sa), [sym("var"), pnm]) &&
      al_equal(xaAirOptLoopImm(nth(2n, sa)), 8n) &&
      al_truthy(xaAirOptLicmVarP(nth(3n, sa))))) {
      return nth(3n, sa);
    } else {
      return xaAirOptLvBoxFindSt(insts, al_wrap((i + 1n)), pnm);
    }
  }
}

/** True when no instruction or block param in `blocks[b..nb)` holds a fact naming any var in `drop-m`. */
// local
function xaAirOptLvFactsCleanP(blocks: unknown, b: bigint, nb: bigint, dropM: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    return (
      al_truthy(xaAirOptLvPfactsCleanP(xaAirBlkParams(blk), dropM))
        ? (
          al_truthy(xaAirOptLvIfactsCleanP(iv, 0n, al_len(iv), dropM))
            ? xaAirOptLvFactsCleanP(blocks, al_wrap((b + 1n)), nb, dropM)
            : null
        )
        : null
    );
  }
}

/** True when no param fact in `ps` references a var in `drop-m`. */
// local
function xaAirOptLvPfactsCleanP(ps: unknown, dropM: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else {
    return (
      al_truthy(xaAirOptLvFlistCleanP(xaAirVParamFacts(head(ps)), dropM))
        ? xaAirOptLvPfactsCleanP(tail(ps), dropM)
        : null
    );
  }
}

/** True when no instruction fact in `iv[i..n)` references a var in `drop-m`. */
// local
function xaAirOptLvIfactsCleanP(iv: unknown, i: bigint, n: bigint, dropM: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    return (
      al_truthy(xaAirOptLvFlistCleanP(xaAirInstFacts(al_vec_ref(iv, i)), dropM))
        ? xaAirOptLvIfactsCleanP(iv, al_wrap((i + 1n)), n, dropM)
        : null
    );
  }
}

/** True when no compound fact in `fs` (e.g. `(len-of v)`) names a var in `drop-m`. */
// local
function xaAirOptLvFlistCleanP(fs: unknown, dropM: unknown): unknown {
  if ((fs === null)) {
    return true;
  } else if ((pairp(head(fs)) &&
    pairp(tail(head(fs))) &&
    stringp(nth(1n, head(fs))) &&
    dropM.has(nth(1n, head(fs))))) {
    return null;
  } else {
    return xaAirOptLvFlistCleanP(tail(fs), dropM);
  }
}

/** Collect all `(l.load (type f64) (var bp) (i 3))` dst names in `blocks[b..nb)` into `lm`; nil if any has facts/attrs. */
// local
function xaAirOptLvF64Lds(blocks: unknown, b: bigint, nb: bigint, bp: unknown, lm: unknown): unknown {
  if ((b >= nb)) {
    return lm;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blocks, b));
    const r = xaAirOptLvF64LdsI(iv, 0n, al_len(iv), bp, lm);
    if ((r === null)) {
      return null;
    } else {
      return xaAirOptLvF64Lds(blocks, al_wrap((b + 1n)), nb, bp, r);
    }
  }
}

/** Scan `iv[i..n)` for `(l.load (type f64) (var bp) (i 3))` instructions, adding dst names to `lm`. */
// local
function xaAirOptLvF64LdsI(iv: unknown, i: bigint, n: bigint, bp: unknown, lm: unknown): unknown {
  if ((i >= n)) {
    return lm;
  } else {
    const ins = al_vec_ref(iv, i);
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    if ((al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.load") &&
      (xaListLen(as) === 3n) &&
      pairp(nth(0n, as)) &&
      al_equal(al_str(nth(1n, nth(0n, as))), "f64") &&
      al_equal(nth(1n, as), [sym("var"), bp]) &&
      al_equal(xaAirOptLoopImm(nth(2n, as)), 3n) &&
      pairp(ds) &&
      (tail(ds) === null))) {
      if (((!(xaAirInstFacts(ins) === null)) || (!(xaAirInstAttrs(ins) === null)))) {
        return null;
      } else {
        return xaAirOptLvF64LdsI(iv, al_wrap((i + 1n)), n, bp, mapPut(lm, nth(0n, head(ds)), true));
      }
    } else {
      return xaAirOptLvF64LdsI(iv, al_wrap((i + 1n)), n, bp, lm);
    }
  }
}

/** Drop instructions whose dst is in `dd` or which are `(l.store ... (var pnm) ...)` from `iv[i..n)`. */
// local
function xaAirOptLvUnboxDropI(iv: unknown, i: bigint, n: bigint, dd: unknown, pnm: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(iv, i);
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    const iop = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const dropP = (
      (pairp(ds) && al_bool(dd.has(nth(0n, head(ds))))) ||
      (
        al_bool((!(pnm === null))) &&
        (
          al_equal(iop, "l.store") &&
          (al_bool((xaListLen(as) === 4n)) && al_equal(nth(1n, as), [sym("var"), pnm]))
        )
      )
    );
    const ins2 = (
      ((!al_truthy(dropP)) && al_equal(iop, "l.alloc") && pairp(xaAirInstAttrs(ins)))
        ? xaAirMkInst(
          ds,
          xaAirInstOp(ins),
          as,
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirOptLvStripBatch(xaAirInstAttrs(ins), null)
        )
        : ins
    );
    return xaAirOptLvUnboxDropI(iv, al_wrap((i + 1n)), n, dd, pnm, (al_truthy(dropP) ? acc : cons(ins2, acc)));
  }
}

/** Rewrite terminator args `as`, replacing arg `k` of any `blk-ref` targeting `hnm` with `nv`. */
// local
function xaAirOptLvUnboxRwTa(as: unknown, hnm: unknown, k: bigint, nv: unknown, acc: unknown): unknown {
  if ((as === null)) {
    return reverse(acc);
  } else {
    const a = head(as);
    return xaAirOptLvUnboxRwTa(tail(as), hnm, k, nv, cons(
      (
        (al_truthy(xaAirOptLoopRefP(a)) && al_equal(nth(1n, a), hnm))
          ? [sym("blk-ref"), hnm, xaAirOptLvSetNth(nth(2n, a), k, nv, 0n, null)]
          : a
      ),
      acc
    ));
  }
}

/** Replace operand `oldv` with `newv` in a flat operand list `as`. */
// local
function xaAirOptLvUnboxRwRet(as: unknown, oldv: unknown, newv: unknown, acc: unknown): unknown {
  if ((as === null)) {
    return reverse(acc);
  } else {
    return xaAirOptLvUnboxRwRet(tail(as), oldv, newv, cons((al_equal(head(as), oldv) ? newv : head(as)), acc));
  }
}

/** Find single external `ret` block id returning `(var bp)` once: returns `bid` or `-1` (none) or `-2` (multiple). */
// local
function xaAirOptLvUnboxFindRet(blocks: unknown, b: bigint, nb: bigint, body: unknown, bp: unknown, found: bigint): unknown {
  if ((b >= nb)) {
    return found;
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    const cnt = (
      ((!body.has(b)) && (!(tm === null)) && al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "ret"))
        ? xaAirOptLvFlatUses(xaAirTermArgs(tm), [sym("var"), bp], 0n)
        : 0n
    );
    if ((cnt === 0n)) {
      return xaAirOptLvUnboxFindRet(blocks, al_wrap((b + 1n)), nb, body, bp, found);
    } else if (((cnt === 1n) && (found < 0n))) {
      return xaAirOptLvUnboxFindRet(blocks, al_wrap((b + 1n)), nb, body, bp, b);
    } else {
      return -2n;
    }
  }
}

/** Rewrite one block for Pattern 1A boxed-`f64` unboxing (`info = #(hb pb lb rb k hnm bp bpu inu rbp rbx pa fv dd pnm)`). */
// local
function xaAirOptLvUnbox1aBlk(blk: unknown, b: bigint, info: unknown): unknown {
  const hb = al_vec_ref(info, 0n);
  const pb = al_vec_ref(info, 1n);
  const lb = al_vec_ref(info, 2n);
  const rb = al_vec_ref(info, 3n);
  const k = al_vec_ref(info, 4n);
  const hnm = al_vec_ref(info, 5n);
  const bp = al_vec_ref(info, 6n);
  const bpu = al_vec_ref(info, 7n);
  const inu = al_vec_ref(info, 8n);
  const rbp = al_vec_ref(info, 9n);
  const rbx = al_vec_ref(info, 10n);
  const ps = (
    (b === hb)
      ? xaAirOptLvSetNth(xaAirBlkParams(blk), k, [bpu, "f64", null], 0n, null)
      : xaAirBlkParams(blk)
  );
  const iv0 = xaAirOptLvUnboxDropI(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), al_vec_ref(info, 13n), al_vec_ref(info, 14n), null);
  const iv = ((b === pb) ? xaAirOptLicmVecAppend(
    iv0,
    0n,
    al_len(iv0),
    [
      xaAirMkInst(
        [[inu, "f64"]],
        "l.load",
        [[sym("imm-type"), "f64"], al_vec_ref(info, 11n), [sym("imm-i"), 3n]],
        null,
        null,
        null
      )
    ],
    null
  ) : (((rb >= 0n) && (b === rb)) ? xaAirOptLicmVecAppend(
    iv0,
    0n,
    al_len(iv0),
    [
      xaAirMkInst(
        [[rbp, "ptr"]],
        "l.alloc",
        [[sym("imm-i"), 16n], [sym("imm-i"), 4312n]],
        null,
        null,
        null
      ),
      xaAirMkInst(
        null,
        "l.store",
        [[sym("imm-type"), "f64"], [sym("var"), rbp], [sym("imm-i"), 8n], [sym("var"), bpu]],
        null,
        null,
        null
      ),
      xaAirMkInst([[rbx, "val"]], "l.tag", [[sym("var"), rbp], [sym("imm-i"), 5n]], null, null, null)
    ],
    null
  ) : iv0));
  const tm0 = xaAirBlkTerm(blk);
  const ta = ((tm0 === null) ? null : xaAirTermArgs(tm0));
  const tm = (((b === pb) && (!(tm0 === null))) ? xaAirMkTerm(
    xaAirTermOp(tm0),
    xaAirOptLvUnboxRwTa(ta, hnm, k, [sym("var"), inu], null),
    xaAirTermSrc(tm0),
    xaAirTermAttrs(tm0)
  ) : (((b === lb) && pairp(ta) && al_truthy(xaAirOptLoopRefP(head(ta)))) ? xaAirOptLoopJump([sym("blk-ref"), hnm, xaAirOptLvSetNth(nth(2n, head(ta)), k, al_vec_ref(info, 12n), 0n, null)]) : (((rb >= 0n) && (b === rb) && (!(tm0 === null))) ? xaAirMkTerm(
    "ret",
    xaAirOptLvUnboxRwRet(ta, [sym("var"), bp], [sym("var"), rbx], null),
    xaAirTermSrc(tm0),
    xaAirTermAttrs(tm0)
  ) : tm0)));
  return xaAirMkBlk(b, xaAirBlkName(blk), ps, iv, tm, xaAirBlkAttrs(blk));
}

/** Try Pattern 1A unboxing on header param `k` of canonical loop `lp` (`jump` or `br` preheader; optional exit `ret` rebox). */
// local
function xaAirOptLvUnbox1aParam(fn: unknown, fx: unknown, lp: unknown, hps: unknown, k: bigint): unknown {
  if ((hps === null)) {
    return null;
  } else {
    const p = head(hps);
    const bp = nth(0n, p);
    const pre = al_vec_ref(lp, 4n);
    const blocks = al_vec_ref(fx, 0n);
    const nb = al_len(blocks);
    const pblk = (numberp(pre) ? al_vec_ref(blocks, pre) : null);
    const ptm = ((pblk === null) ? null : xaAirBlkTerm(pblk));
    const ptop = ((ptm === null) ? "" : xaAirOptLicmOpstr(xaAirTermOp(ptm)));
    const preArg = nth(k, al_vec_ref(lp, 7n));
    const latArg = nth(k, al_vec_ref(lp, 6n));
    const rnm = (al_truthy(xaAirOptLicmVarP(latArg)) ? nth(1n, latArg) : null);
    const ok0 = (
      al_equal(nth(1n, p), "val")
        ? (
          (al_equal(ptop, "jump") || al_equal(ptop, "br"))
            ? (
              al_truthy(xaAirOptLicmVarP(preArg))
                ? (
                  (!(rnm === null))
                    ? (
                      al_truthy(xaAirOptLoopKindP(xaAirOptLicmFactsOf(nth(1n, preArg), al_vec_ref(fx, 2n)), "f64"))
                        ? al_bool((xaAirOptLvVarUses(blocks, 0n, nb, [sym("var"), rnm], 0n) === 1n))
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
    const bt = (al_truthy(ok0) ? xaAirOptLvBoxTriple(rnm, lp, fx) : null);
    const lds = ((bt === null) ? null : xaAirOptLvF64Lds(blocks, 0n, nb, bp, new Map()));
    const rb = ((lds === null) ? -2n : xaAirOptLvUnboxFindRet(blocks, 0n, nb, al_vec_ref(lp, 1n), bp, -1n));
    const rbOk = (
      (rb < 0n)
        ? true
        : (
          al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(al_vec_ref(blocks, al_vec_ref(lp, 0n))), "lv-bce-fh"))
            ? xaAirOptLvClosedOrTrapP(
              al_vec_ref(lp, 2n),
              al_vec_ref(lp, 0n),
              al_vec_ref(lp, 1n),
              blocks,
              al_vec_ref(fx, 1n)
            )
            : null
        )
    );
    const ok = (
      (!(lds === null))
        ? (
          (al_len(lds) > 0n)
            ? (
              (!(rb === -2n))
                ? (
                  al_truthy(rbOk)
                    ? (
                      (al_wrap((al_len(lds) + ((rb >= 0n) ? 1n : 0n))) === xaAirOptLvVarUses(blocks, 0n, nb, [sym("var"), bp], 0n))
                        ? (
                          al_equal(xaAirOptLicmTypeOf(nth(1n, nth(1n, bt)), al_vec_ref(fx, 2n)), "f64")
                            ? xaAirOptLvFactsCleanP(blocks, 0n, nb, mapPut(mapPut(mapPut(new Map(), bp, true), rnm, true), nth(0n, bt), true))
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
    if ((!al_truthy(ok))) {
      return xaAirOptLvUnbox1aParam(fn, fx, lp, tail(hps), al_wrap((k + 1n)));
    } else {
      const vt = al_vec_ref(fx, 2n);
      const bpu = xaAirOptLicmFresh("lv_uf", "_", k, vt, new Map());
      const t1 = mapPut(new Map(), bpu, true);
      const inu = xaAirOptLicmFresh("lv_ui", "_", k, vt, t1);
      const t2 = mapPut(t1, inu, true);
      const rbp = xaAirOptLicmFresh("lv_up", "_", k, vt, t2);
      const rbx = xaAirOptLicmFresh("lv_ub", "_", k, vt, mapPut(t2, rbp, true));
      const dd = mapPut(mapPut(lds, nth(0n, bt), true), rnm, true);
      const sm = xaAirOptLvUnboxSm(mapKeys(lds), [sym("var"), bpu], new Map());
      const info = [
        al_vec_ref(lp, 0n),
        pre,
        al_vec_ref(lp, 3n),
        rb,
        k,
        al_vec_ref(lp, 5n),
        bp,
        bpu,
        inu,
        rbp,
        rbx,
        preArg,
        nth(1n, bt),
        dd,
        nth(0n, bt)
      ];
      const blks1 = xaAirOptLvUnbox1aBlks(blocks, 0n, nb, info, null);
      const blks2 = xaAirOptApplySubstBlks(blks1, 0n, nb, sm, null);
      const nfn = xaAirOptRebuildFn(fn, blks2);
      if (al_truthy(xaAirOptLoopFnOkP(nfn))) {
        return nfn;
      } else {
        return null;
      }
    }
  }
}

/** Build substitution map mapping every key in `ks` to `v`. */
// local
function xaAirOptLvUnboxSm(ks: unknown, v: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    return xaAirOptLvUnboxSm(tail(ks), v, mapPut(m, head(ks), v));
  }
}

/** Map `xa-air-opt-lv-unbox-1a-blk` over `blocks[b..nb)`. */
// local
function xaAirOptLvUnbox1aBlks(blocks: unknown, b: bigint, nb: bigint, info: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirOptLvUnbox1aBlks(blocks, al_wrap((b + 1n)), nb, info, cons(xaAirOptLvUnbox1aBlk(al_vec_ref(blocks, b), b, info), acc));
  }
}

/** Count `(l.select c rnm cnm)` uses of `rnm = box(fv)` matching `unm`'s update in `lset`. */
// local
function xaAirOptLv1bSelCnt(blocks: unknown, b: bigint, nb: bigint, rnm: unknown, fv: unknown, lset: unknown, fx: unknown, cnt: bigint): unknown {
  if ((b >= nb)) {
    return cnt;
  } else {
    const iv = xaAirBlkInsts(al_vec_ref(blocks, b));
    const c1 = xaAirOptLv1bSelI(iv, 0n, al_len(iv), rnm, fv, lset, fx, cnt);
    return xaAirOptLv1bSelCnt(blocks, al_wrap((b + 1n)), nb, rnm, fv, lset, fx, c1);
  }
}

/** Scan `iv[i..n)` for `l.select` instructions whose dst is in `lset` and whose condition/value match `unm`'s latch arg. */
// local
function xaAirOptLv1bSelI(iv: unknown, i: bigint, n: bigint, rnm: unknown, fv: unknown, lset: unknown, fx: unknown, cnt: bigint): unknown {
  if ((i >= n)) {
    return cnt;
  } else {
    const ins = al_vec_ref(iv, i);
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    const dn = ((pairp(ds) && (tail(ds) === null)) ? nth(0n, head(ds)) : null);
    const ent = (
      ((!(dn === null)) &&
        lset.has(dn) &&
        al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.select") &&
        (xaListLen(as) === 3n))
        ? (lset.get(dn) ?? null)
        : null
    );
    const rt = (
      pairp(ent) &&
      (al_equal(nth(1n, as), [sym("var"), rnm]) && al_equal(nth(2n, as), [sym("var"), nth(0n, ent)]))
    );
    const rf = (
      pairp(ent) &&
      (al_equal(nth(2n, as), [sym("var"), rnm]) && al_equal(nth(1n, as), [sym("var"), nth(0n, ent)]))
    );
    const hit = (
      al_truthy((al_truthy(rt) ? rt : rf))
        ? xaAirOptLvCacheSelMatchP(nth(0n, as), rt, fv, nth(1n, ent), nth(2n, ent), fx)
        : null
    );
    return xaAirOptLv1bSelI(iv, al_wrap((i + 1n)), n, rnm, fv, lset, fx, (al_truthy(hit) ? al_wrap((cnt + 1n)) : cnt));
  }
}

/** Build map `lnm -> (cnm unm ula)` of single-use cache latch vars whose cache param `cnm` has only 3 total uses. */
// local
function xaAirOptLv1bSets(cks: unknown, cm: unknown, hps: unknown, lp: unknown, blocks: unknown, nb: unknown, lset: unknown): unknown {
  if ((cks === null)) {
    return lset;
  } else {
    const ci = head(cks);
    const cnm = nth(0n, nth(ci, hps));
    const ui = (cm.get(ci) ?? null);
    const la = nth(ci, al_vec_ref(lp, 6n));
    const lnm = (al_truthy(xaAirOptLicmVarP(la)) ? nth(1n, la) : null);
    const l1 = (
      ((!(lnm === null)) &&
        (xaAirOptLvVarUses(blocks, 0n, nb, la, 0n) === 1n) &&
        (xaAirOptLvVarUses(blocks, 0n, nb, [sym("var"), cnm], 0n) === 3n))
        ? mapPut(lset, lnm, [cnm, nth(0n, nth(ui, hps)), nth(ui, al_vec_ref(lp, 6n))])
        : lset
    );
    return xaAirOptLv1bSets(tail(cks), cm, hps, lp, blocks, nb, l1);
  }
}

/** Try Pattern 1B lazy-cache `l.alloc` elimination on body blocks `bids` of loop `lp`: returns rewritten `fn` or nil. */
// local
function xaAirOptLvUnbox1bBids(bids: unknown, fn: unknown, fx: unknown, lp: unknown, lset: unknown): unknown {
  if ((bids === null)) {
    return null;
  } else {
    const bid = head(bids);
    const blk = al_vec_ref(al_vec_ref(fx, 0n), bid);
    const hit = xaAirOptLvUnbox1bScan(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), lp, fx, lset);
    if ((hit === null)) {
      return xaAirOptLvUnbox1bBids(tail(bids), fn, fx, lp, lset);
    } else {
      const pnm = nth(0n, hit);
      const rnm = nth(1n, hit);
      const blocks = al_vec_ref(fx, 0n);
      const nb = al_len(blocks);
      const nln = xaAirOptLicmFresh("lv_cn", "_", 0n, al_vec_ref(fx, 2n), new Map());
      const dd = mapPut(mapPut(new Map(), pnm, true), rnm, true);
      const blks1 = xaAirOptLvUnbox1bBlks(blocks, 0n, nb, bid, nln, dd, pnm, null);
      const blks2 = xaAirOptApplySubstBlks(blks1, 0n, nb, mapPut(new Map(), rnm, [sym("var"), nln]), null);
      const nfn = xaAirOptRebuildFn(fn, blks2);
      if (al_truthy(xaAirOptLoopFnOkP(nfn))) {
        return nfn;
      } else {
        return null;
      }
    }
  }
}

/** Find a fresh `f64` box `rnm` in `iv[i..n)` used only in a matching cache-update `l.select`: `(list pnm rnm)` or nil. */
// local
function xaAirOptLvUnbox1bScan(iv: unknown, i: bigint, n: bigint, lp: unknown, fx: unknown, lset: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const ds = xaAirInstDsts(ins);
    const rnm = (
      (pairp(ds) && (tail(ds) === null) && al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.tag"))
        ? nth(0n, head(ds))
        : null
    );
    const bt = ((rnm === null) ? null : xaAirOptLvBoxTriple(rnm, lp, fx));
    const blocks = al_vec_ref(fx, 0n);
    const nb = al_len(blocks);
    const tu = ((bt === null) ? 0n : xaAirOptLvVarUses(blocks, 0n, nb, [sym("var"), rnm], 0n));
    const su = ((tu === 1n) ? xaAirOptLv1bSelCnt(blocks, 0n, nb, rnm, nth(1n, bt), lset, fx, 0n) : -1n);
    if (((tu === 1n) &&
      (tu === su) &&
      al_truthy(xaAirOptLvFactsCleanP(blocks, 0n, nb, mapPut(mapPut(new Map(), nth(0n, bt), true), rnm, true))))) {
      return [nth(0n, bt), rnm];
    } else {
      return xaAirOptLvUnbox1bScan(iv, al_wrap((i + 1n)), n, lp, fx, lset);
    }
  }
}

/** Drop dead box triple and prepend `(= (nln val) (h.const nil))` into block `tbid` across `blocks[b..nb)`. */
// local
function xaAirOptLvUnbox1bBlks(blocks: unknown, b: bigint, nb: bigint, tbid: bigint, nln: unknown, dd: unknown, pnm: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv0 = xaAirOptLvUnboxDropI(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), dd, pnm, null);
    const iv = (
      (b === tbid)
        ? xaAirListToVec(
          cons(
            xaAirMkInst([[nln, "val"]], "h.const", [[sym("imm-nil")]], null, null, null),
            xaAirOptLvVecToList(iv0, 0n, al_len(iv0), null)
          )
        )
        : iv0
    );
    return xaAirOptLvUnbox1bBlks(blocks, al_wrap((b + 1n)), nb, tbid, nln, dd, pnm, cons(
      xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), iv, xaAirBlkTerm(blk), xaAirBlkAttrs(blk)),
      acc
    ));
  }
}

/** Convert instruction vector `iv[i..n)` to a list. */
// local
function xaAirOptLvVecToList(iv: unknown, i: bigint, n: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaAirOptLvVecToList(iv, al_wrap((i + 1n)), n, cons(al_vec_ref(iv, i), acc));
  }
}

/** Try Pattern 1A or 1B unboxing across loop headers `hdrs`: returns rewritten `fn` or nil. */
// local
function xaAirOptLvUnboxHdrs(hdrs: unknown, fn: unknown, fx: unknown): unknown {
  if ((hdrs === null)) {
    return null;
  } else {
    const lp = xaAirOptLoopRec(head(hdrs), fx);
    const iv = ((lp === null) ? null : xaAirOptLoopIv(lp, fx));
    const hps = ((lp === null) ? null : xaAirBlkParams(al_vec_ref(al_vec_ref(fx, 0n), al_vec_ref(lp, 0n))));
    const r1 = ((lp === null) ? null : xaAirOptLvUnbox1aParam(fn, fx, lp, hps, 0n));
    if ((!(r1 === null))) {
      return r1;
    } else {
      const cm = ((lp === null) ? new Map() : xaAirOptLvMvCacheMap(lp, iv, fx));
      const lset = (
        (al_len(cm) === 0n)
          ? null
          : xaAirOptLv1bSets(mapKeys(cm), cm, hps, lp, al_vec_ref(fx, 0n), al_len(al_vec_ref(fx, 0n)), new Map())
      );
      const r2 = (
        ((lset === null) || (al_len(lset) === 0n))
          ? null
          : xaAirOptLvUnbox1bBids(al_vec_ref(lp, 2n), fn, fx, lp, lset)
      );
      if ((!(r2 === null))) {
        return r2;
      } else {
        return xaAirOptLvUnboxHdrs(tail(hdrs), fn, fx);
      }
    }
  }
}

/** Unbox loop-carried boxed-`f64` accumulators (Pattern 1A) and `raw-mv` lazy-cache boxes (Pattern 1B), up to `rem` rounds. */
export function xaAirOptLvUnboxF64Fn(fn: unknown, rem: bigint): unknown {
  const fx = (((rem <= 0n) || (al_len(xaAirFnBlocks(fn)) > 400n)) ? null : xaAirOptLoopFcx(fn));
  if ((fx === null)) {
    return fn;
  } else {
    const nfn = xaAirOptLvUnboxHdrs(xaAirOptLicmHeaders(al_vec_ref(fx, 4n), al_vec_ref(fx, 6n), null), fn, fx);
    if ((nfn === null)) {
      return fn;
    } else {
      return xaAirOptLvUnboxF64Fn(nfn, al_wrap((rem - 1n)));
    }
  }
}

/** Sum invariant offset list `invs` via `l.add.ovf`: returns `(list mo ovfs ms)` or nil. */
export function xaAirOptLvFrSumInvs(invs: unknown, lp: unknown, fx: unknown, am: unknown, ms: unknown, cur: unknown, ovfs: unknown): unknown {
  if ((invs === null)) {
    return [cur, ovfs, ms];
  } else {
    const m = xaAirOptLoopMat(head(invs), lp, fx, am, ms, 0n);
    if ((m === null)) {
      return null;
    } else if ((cur === null)) {
      return xaAirOptLvFrSumInvs(tail(invs), lp, fx, am, tail(m), head(m), ovfs);
    } else {
      const ad = xaAirOptLoopEmit2(tail(m), "lv_mo", "i64", "lv_mv", "b1", "l.add.ovf", [cur, head(m)], fx);
      return xaAirOptLvFrSumInvs(tail(invs), lp, fx, am, nth(2n, ad), nth(0n, ad), cons(nth(1n, ad), ovfs));
    }
  }
}

/** Emit bounds/overflow guards for each load `(base . invs)` in `lds`: `(list conds lmap ms)` or nil. */
export function xaAirOptLvFrChkLds(lds: unknown, x0: unknown, hlim: unknown, iv: unknown, lp: unknown, fx: unknown, am: unknown, conds: unknown, lmap: unknown, ms: unknown): unknown {
  if ((lds === null)) {
    return [conds, lmap, ms];
  } else {
    const lk = head(lds);
    const mb = xaAirOptLoopMat(head(lk), lp, fx, am, ms, 0n);
    const pval = al_vec_ref(iv, 2n);
    if ((mb === null)) {
      return null;
    } else {
      const ln = xaAirOptLoopEmit(
        tail(mb),
        "lv_ln",
        "i64",
        "l.load",
        [[sym("imm-type"), "i64"], head(mb), [sym("imm-i"), 3n]],
        fx
      );
      const lm = (
        al_truthy(pval)
          ? xaAirOptLoopEmit(tail(ln), "lv_l8", "i64", "l.shl", [head(ln), [sym("imm-i"), 3n]], fx)
          : ln
      );
      if ((tail(lk) === null)) {
        const c0 = xaAirOptLoopEmit(tail(lm), "lv_g0", "b1", "l.ge", [x0, [sym("imm-i"), 0n]], fx);
        const c1 = xaAirOptLoopEmit(tail(c0), "lv_lt", "b1", "l.lt", [hlim, head(lm)], fx);
        return xaAirOptLvFrChkLds(tail(lds), x0, hlim, iv, lp, fx, am, cons(head(c1), cons(head(c0), conds)), mapPut(lmap, al_str(lk), cons(head(mb), null)), tail(c1));
      } else {
        const sm = xaAirOptLvFrSumInvs(tail(lk), lp, fx, am, tail(lm), null, null);
        if ((sm === null)) {
          return null;
        } else {
          const mo = nth(0n, sm);
          const lo = xaAirOptLoopEmit2(nth(2n, sm), "lv_lo", "i64", "lv_o0", "b1", "l.add.ovf", [mo, x0], fx);
          const hi = xaAirOptLoopEmit2(nth(2n, lo), "lv_hi", "i64", "lv_o1", "b1", "l.add.ovf", [mo, hlim], fx);
          const ovfs = cons(nth(1n, hi), cons(nth(1n, lo), nth(1n, sm)));
          const nf = xaAirOptLvUNoflags(ovfs, nth(2n, hi), fx, conds);
          const c0 = xaAirOptLoopEmit(tail(nf), "lv_g0", "b1", "l.ge", [nth(0n, lo), [sym("imm-i"), 0n]], fx);
          const c1 = xaAirOptLoopEmit(tail(c0), "lv_lt", "b1", "l.lt", [nth(0n, hi), head(lm)], fx);
          const al = (
            al_truthy(pval)
              ? (() => {
                const an = xaAirOptLoopEmit(tail(c1), "lv_an", "i64", "l.and", [nth(0n, lo), [sym("imm-i"), 7n]], fx);
                const az = xaAirOptLoopEmit(tail(an), "lv_az", "b1", "l.eq", [head(an), [sym("imm-i"), 0n]], fx);
                return cons(cons(head(az), cons(head(c1), cons(head(c0), head(nf)))), tail(az));
              })()
              : cons(cons(head(c1), cons(head(c0), head(nf))), tail(c1))
          );
          const mob = (
            al_truthy(pval)
              ? cons(mo, tail(al))
              : xaAirOptLoopEmit(tail(al), "lv_mb", "i64", "l.shl", [mo, [sym("imm-i"), 3n]], fx)
          );
          return xaAirOptLvFrChkLds(tail(lds), x0, hlim, iv, lp, fx, am, head(al), mapPut(lmap, al_str(lk), cons(head(mb), head(mob))), tail(mob));
        }
      }
    }
  }
}

/** Materialize & broadcast invariant `f64` scalar leaves `scs` into `smap` at `(vec f64 2)`: `(smap . ms)` or nil. */
export function xaAirOptLvFrBcast(scs: unknown, vty: unknown, lp: unknown, fx: unknown, am: unknown, smap: unknown, ms: unknown): unknown {
  if ((scs === null)) {
    return cons(smap, ms);
  } else {
    const sc = head(scs);
    const m = (
      (al_equal(xaAirOptLoopDefOp(sc, fx), "l.bitcast") &&
        (xaListLen(xaAirOptLoopDefArgs(sc, fx)) === 2n) &&
        numberp(xaAirOptLoopImm(nth(1n, xaAirOptLoopDefArgs(sc, fx)))))
        ? xaAirOptLoopEmit(ms, "lv_kf", "f64", "l.bitcast", xaAirOptLoopDefArgs(sc, fx), fx)
        : xaAirOptLoopMat(sc, lp, fx, am, ms, 0n)
    );
    if ((m === null)) {
      return null;
    } else {
      const vb = xaAirOptLoopEmit(tail(m), "lv_vs", vty, "v.broadcast", [[sym("imm-type"), vty], head(m)], fx);
      return xaAirOptLvFrBcast(tail(scs), vty, lp, fx, am, mapPut(smap, al_str(sc), head(vb)), tail(vb));
    }
  }
}

/** Finds the unique non-IV header parameter index modified on the latch edge of `lp`, or -1. */
// local
function xaAirOptLvBeqSelAidx(hps: unknown, j: bigint, ivIdx: bigint, largs: unknown, found: bigint): bigint {
  if ((hps === null)) {
    return found;
  } else if (((j === ivIdx) || al_equal(head(largs), [sym("var"), nth(0n, head(hps))]))) {
    return xaAirOptLvBeqSelAidx(tail(hps), al_wrap((j + 1n)), ivIdx, tail(largs), found);
  } else if ((found >= 0n)) {
    return -1n;
  } else {
    return xaAirOptLvBeqSelAidx(tail(hps), al_wrap((j + 1n)), ivIdx, tail(largs), j);
  }
}

/** Recognizes a 2-block if-converted (`l.select`) byte-equal-count loop: returns `#(src tgt tagged-cmp off loff acc-idx acc-val)` or nil. */
export function xaAirOptLvMatchBeqSel(lp: unknown, iv: unknown, fx: unknown, tblk: unknown, tterm: unknown): unknown {
  const hps = xaAirBlkParams(al_vec_ref(al_vec_ref(fx, 0n), al_vec_ref(lp, 0n)));
  const aidx = (
    ((!(tblk === null)) &&
      al_truthy(xaAirOptLvPureBlkP(tblk)) &&
      (!(tterm === null)) &&
      al_equal(xaAirOptLicmOpstr(xaAirTermOp(tterm)), "jump") &&
      al_equal(xaAirOptLvMemCounts(xaAirBlkInsts(tblk), 0n, al_len(xaAirBlkInsts(tblk)), 0n, 0n), cons(1n, 0n)))
      ? xaAirOptLvBeqSelAidx(hps, 0n, al_vec_ref(iv, 0n), al_vec_ref(lp, 6n), -1n)
      : -1n
  );
  if ((aidx < 0n)) {
    return null;
  } else {
    const hp = nth(aidx, hps);
    const anm = nth(0n, hp);
    const aty = nth(1n, hp);
    const aval = al_equal(aty, "val");
    const la = nth(aidx, al_vec_ref(lp, 6n));
    const sa = (al_equal(xaAirOptLoopDefOp(la, fx), "l.select") ? xaAirOptLoopDefArgs(la, fx) : null);
    const cop = ((pairp(sa) && (xaListLen(sa) === 3n)) ? xaAirOptLoopDefOp(nth(0n, sa), fx) : "");
    const inc = ((al_equal(cop, "l.eq") && al_equal(nth(2n, sa), [sym("var"), anm])) ? nth(1n, sa) : ((al_equal(cop, "l.ne") && al_equal(nth(1n, sa), [sym("var"), anm])) ? nth(2n, sa) : null));
    const eqa = ((inc === null) ? null : xaAirOptLoopDefArgs(nth(0n, sa), fx));
    const ok2 = (pairp(eqa) && al_bool((xaListLen(eqa) === 2n)));
    const b0 = (al_truthy(ok2) ? xaAirOptLvByteOp(nth(0n, eqa), "u8-vec", 11n, lp, iv, fx) : null);
    const b1 = (
      (al_truthy(ok2) && (b0 === null))
        ? xaAirOptLvByteOp(nth(0n, eqa), "string", 14n, lp, iv, fx)
        : null
    );
    const b2 = (
      (al_truthy(ok2) && (b0 === null) && (b1 === null))
        ? xaAirOptLvByteOp(nth(1n, eqa), "u8-vec", 11n, lp, iv, fx)
        : null
    );
    const b3 = (
      (al_truthy(ok2) && (b0 === null) && (b1 === null) && (b2 === null))
        ? xaAirOptLvByteOp(nth(1n, eqa), "string", 14n, lp, iv, fx)
        : null
    );
    const bt = ((!(b0 === null)) ? b0 : ((!(b1 === null)) ? b1 : ((!(b2 === null)) ? b2 : b3)));
    const strP = (al_bool((!(b1 === null))) || al_bool((!(b3 === null))));
    const tgt = (((!(b0 === null)) || (!(b1 === null))) ? nth(1n, eqa) : nth(0n, eqa));
    if (((!(bt === null)) &&
      al_truthy(xaAirOptLoopInvI64P(tgt, lp, fx)) &&
      (al_equal(aty, "i64") || (al_truthy(aval) && al_truthy(xaAirOptLoopFixParamP(anm, lp, fx)))) &&
      al_equal(xaAirOptLoopPlainStep(inc, anm, aval, fx), (al_truthy(aval) ? 8n : 1n)))) {
      return [head(bt), tgt, tail(bt), (al_truthy(strP) ? 14n : 11n), (al_truthy(strP) ? 6n : 3n), aidx, aval];
    } else {
      return null;
    }
  }
}

