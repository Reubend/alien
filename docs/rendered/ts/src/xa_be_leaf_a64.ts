// [Alien pure view (ts) | 88 fns, 0 structs | 0 effectful]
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

/** Allowed GPR mask: x0..x17 always, x19..x27 when cs-p; never x18 (platform), x28 (TC), x29/x30, sp. */
export function xaBeA64LeafGmask(csP: unknown): unknown {
  return (262143n | (al_truthy(csP) ? 267911168n : 0n));
}

/** Allowed FPR mask: the AAPCS64 volatile d0..d7 and d16..d31 (d8..d15 strictly forbidden). */
export function xaBeA64LeafFmask(): unknown {
  return 4294902015n;
}

/** NZCV bits a condition code observes (4-bit form of `xa-be-a64-leaf-cc-mask`), -1 for an unsupported code. */
export function xaBeA64LeafCc4(cc: unknown): unknown {
  const m = xaBeA64LeafCcMask(cc);
  if ((m < 0n)) {
    return -1n;
  } else {
    return (m >> 20n);
  }
}

/** True when GPR read r is defined in g (x31 only where zr-p: the encoding field means XZR, never SP). */
export function xaBeA64LeafGreadP(r: unknown, g: unknown, zrP: unknown): unknown {
  return al_or(
    (al_truthy(zrP) ? al_equal(r, 31n) : null),
    () => (
      numberp(r) &&
      (
        al_bool((r >= 0n)) &&
        (al_bool((r <= 30n)) && al_bool((!((g & al_wrap((1n << (r & 63n)))) === 0n))))
      )
    )
  );
}

/** True when every GPR read of ins at positions ps is defined. */
export function xaBeA64LeafGreadsP(ins: unknown, ps: unknown, g: unknown, zrP: unknown): unknown {
  return (
    (ps === null)
      ? true
      : (
        al_truthy(xaBeA64LeafGreadP(nth(head(ps), ins), g, zrP))
          ? xaBeA64LeafGreadsP(ins, tail(ps), g, zrP)
          : null
      )
  );
}

/** True when every FPR read of ins at positions ps is an allowed, defined register. */
export function xaBeA64LeafFreadsOkP(ins: unknown, ps: unknown, f: unknown): unknown {
  return (
    (ps === null)
      ? true
      : (() => {
        const r = nth(head(ps), ins);
        return (
          numberp(r)
            ? (
              (r >= 0n)
                ? (
                  (r <= 31n)
                    ? (
                      (!((f & al_wrap((1n << (r & 63n)))) === 0n))
                        ? (
                          (!((xaBeA64LeafFmask() & al_wrap((1n << (r & 63n)))) === 0n))
                            ? xaBeA64LeafFreadsOkP(ins, tail(ps), f)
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
  );
}

/**
 * One checked transfer: exact arity, reads defined (gr GPR positions, fr FPR positions), condition code at cc-pos
 * reading only defined NZCV bits, then the writes: wk 'g (GPR at position 1, allowed by amask), 'f (FPR at 1),
 * 'gg (GPRs at 1 and 2, distinct), or nil; flags-def sets NZCV bits. Returns the new state or 'fail.
 */
export function xaBeA64LeafXfer(ins: unknown, s: unknown, arity: unknown, gr: unknown, fr: unknown, zrP: unknown, wk: unknown, ccPos: unknown, flagsDef: unknown, amask: unknown): unknown {
  const g = al_vec_ref(s, 0n);
  const f = al_vec_ref(s, 1n);
  const n = al_vec_ref(s, 2n);
  const cc = (al_truthy(ccPos) ? xaBeA64LeafCc4(nth(ccPos, ins)) : 0n);
  const d1 = nth(1n, ins);
  const d2 = nth(2n, ins);
  const gok = xaBeA64LeafGwOkP(d1, amask);
  if (((xaListLen(ins) === arity) &&
    (cc >= 0n) &&
    ((cc & n) === cc) &&
    al_truthy(xaBeA64LeafGreadsP(ins, gr, g, zrP)) &&
    al_truthy(xaBeA64LeafFreadsOkP(ins, fr, f)) &&
    al_truthy(((wk === null) ? true : (al_eq(wk, sym("g")) ? gok : (al_eq(wk, sym("f")) ? (
      numberp(d1) &&
      (
        al_bool((d1 >= 0n)) &&
        (
          al_bool((d1 <= 31n)) &&
          al_bool((!((xaBeA64LeafFmask() & al_wrap((1n << (d1 & 63n)))) === 0n)))
        )
      )
    ) : (
      al_truthy(gok)
        ? (al_truthy(xaBeA64LeafGwOkP(d2, amask)) ? al_bool((!(al_equal(d1, d2)))) : null)
        : null
    ))))))) {
    return [
      (al_eq(wk, sym("g")) ? (g | al_wrap((1n << (d1 & 63n)))) : (al_eq(wk, sym("gg")) ? ((g | al_wrap((1n << (d1 & 63n)))) | al_wrap((1n << (d2 & 63n)))) : g)),
      (al_eq(wk, sym("f")) ? (f | al_wrap((1n << (d1 & 63n)))) : f),
      (n | flagsDef)
    ];
  } else {
    return sym("fail");
  }
}

/** True when r is an allowed GPR destination under amask. */
export function xaBeA64LeafGwOkP(r: unknown, amask: unknown): unknown {
  return (
    numberp(r) &&
    (
      al_bool((r >= 0n)) &&
      (al_bool((r <= 30n)) && al_bool((!((amask & al_wrap((1n << (r & 63n)))) === 0n))))
    )
  );
}

/** True when base register r of a memory form is an allowed, defined GPR (never sp / x29 / xzr). */
export function xaBeA64LeafBaseOkP(r: unknown, s: unknown, amask: unknown): unknown {
  return (al_truthy(xaBeA64LeafGwOkP(r, amask)) ? xaBeA64LeafGreadP(r, al_vec_ref(s, 0n), null) : null);
}

/**
 * Transfer of ins under the leaf allowlist (register-only integer / scalar FP forms of `xa-be-a64-leaf-mins`, plus
 * sdiv/udiv, plus private negative `[x29, #off]` RA spills and Wave 4A-3 read-only `[x29, #16+slot]` caller-stack
 * loads when carried in mode mo `#(mem-p spill-lo spill-hi stk-desc)`, plus foreign memory when mem-p); 'fail closes.
 */
export function xaBeA64LeafUMins(ins: unknown, s: unknown, amask: unknown, mo: unknown): unknown {
  const memP = (vecp(mo) ? al_vec_ref(mo, 0n) : mo);
  switch (head(ins)) {
    case sym("lbl"):
    {
      return s;
    }
    case sym("nop"):
    case sym("ret"):
    {
      return xaBeA64LeafXfer(ins, s, 1n, null, null, null, null, null, 0n, amask);
    }
    case sym("b"):
    {
      return xaBeA64LeafXfer(ins, s, 2n, null, null, null, null, null, 0n, amask);
    }
    case sym("bcond"):
    case sym("bcond-far"):
    {
      return xaBeA64LeafXfer(ins, s, 3n, null, null, null, null, 1n, 0n, amask);
    }
    case sym("cbz"):
    case sym("cbnz"):
    case sym("cbz-far"):
    case sym("cbnz-far"):
    {
      return xaBeA64LeafXfer(ins, s, 3n, [1n], null, null, null, null, 0n, amask);
    }
    case sym("tbz"):
    case sym("tbnz"):
    case sym("tbz-far"):
    case sym("tbnz-far"):
    {
      return xaBeA64LeafXfer(ins, s, 4n, [1n], null, null, null, null, 0n, amask);
    }
    case sym("movz"):
    case sym("movn"):
    {
      return xaBeA64LeafXfer(ins, s, 4n, null, null, null, sym("g"), null, 0n, amask);
    }
    case sym("movk"):
    {
      return xaBeA64LeafXfer(ins, s, 4n, [1n], null, null, sym("g"), null, 0n, amask);
    }
    case sym("mov-rr"):
    case sym("neg-r"):
    case sym("mvn-r"):
    case sym("clz"):
    case sym("rbit"):
    case sym("rev"):
    case sym("rev32"):
    {
      return xaBeA64LeafXfer(ins, s, 3n, [2n], null, null, sym("g"), null, 0n, amask);
    }
    case sym("add-i"):
    case sym("sub-i"):
    case sym("add-i12"):
    case sym("sub-i12"):
    case sym("ror-i32"):
    case sym("ror-i64"):
    {
      return xaBeA64LeafXfer(ins, s, 4n, [2n], null, null, sym("g"), null, 0n, amask);
    }
    case sym("ubfm"):
    case sym("sbfm"):
    {
      return xaBeA64LeafXfer(ins, s, 5n, [2n], null, null, sym("g"), null, 0n, amask);
    }
    case sym("and-bm"):
    case sym("orr-bm"):
    case sym("eor-bm"):
    case sym("and-bm0"):
    case sym("orr-bm0"):
    case sym("eor-bm0"):
    {
      return xaBeA64LeafXfer(ins, s, 5n, [2n], null, true, sym("g"), null, 0n, amask);
    }
    case sym("add-r"):
    case sym("sub-r"):
    case sym("and-r"):
    case sym("bic-r"):
    case sym("orr-r"):
    case sym("orn-r"):
    case sym("eor-r"):
    case sym("mul"):
    case sym("smulh"):
    case sym("umulh"):
    case sym("lslv"):
    case sym("lsrv"):
    case sym("asrv"):
    case sym("rorv"):
    case sym("rorv32"):
    {
      return xaBeA64LeafXfer(ins, s, 4n, [2n, 3n], null, true, sym("g"), null, 0n, amask);
    }
    case sym("sdiv"):
    case sym("udiv"):
    {
      return xaBeA64LeafXfer(ins, s, (al_truthy(xaBeLeafDivTagP(nth(4n, ins))) ? 5n : 4n), [2n, 3n], null, true, sym("g"), null, 0n, amask);
    }
    case sym("madd"):
    case sym("msub"):
    {
      return xaBeA64LeafXfer(ins, s, 5n, [2n, 3n, 4n], null, true, sym("g"), null, 0n, amask);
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
    {
      return xaBeA64LeafXfer(ins, s, 5n, [2n, 3n], null, true, sym("g"), null, 0n, amask);
    }
    case sym("adds-r"):
    case sym("subs-r"):
    {
      return xaBeA64LeafXfer(ins, s, 4n, [2n, 3n], null, true, sym("g"), null, 15n, amask);
    }
    case sym("adds-i"):
    case sym("subs-i"):
    case sym("adds-i12"):
    case sym("subs-i12"):
    {
      return xaBeA64LeafXfer(ins, s, 4n, [2n], null, null, sym("g"), null, 15n, amask);
    }
    case sym("cmp-i"):
    case sym("cmn-i"):
    case sym("cmp-i12"):
    case sym("cmn-i12"):
    {
      return xaBeA64LeafXfer(ins, s, 3n, [1n], null, null, null, null, 15n, amask);
    }
    case sym("tst-bm"):
    case sym("tst-bm0"):
    {
      return xaBeA64LeafXfer(ins, s, 4n, [1n], null, null, null, null, 15n, amask);
    }
    case sym("cmp-r"):
    case sym("cmp-r-asr63"):
    case sym("tst-r"):
    {
      return xaBeA64LeafXfer(ins, s, 3n, [1n, 2n], null, true, null, null, 15n, amask);
    }
    case sym("cmp-r-lsl"):
    case sym("cmp-r-lsr"):
    case sym("cmp-r-asr"):
    case sym("tst-r-lsl"):
    case sym("tst-r-lsr"):
    case sym("tst-r-asr"):
    {
      return xaBeA64LeafXfer(ins, s, 4n, [1n, 2n], null, true, null, null, 15n, amask);
    }
    case sym("ccmp-i"):
    {
      return xaBeA64LeafXfer(ins, s, 5n, [1n], null, true, null, 4n, 15n, amask);
    }
    case sym("csel"):
    case sym("csinc"):
    case sym("csinv"):
    case sym("csneg"):
    {
      return xaBeA64LeafXfer(ins, s, 5n, [2n, 3n], null, true, sym("g"), 4n, 0n, amask);
    }
    case sym("cset"):
    {
      return xaBeA64LeafXfer(ins, s, 3n, null, null, null, sym("g"), 2n, 0n, amask);
    }
    case sym("adr-ldr-x"):
    {
      if (al_equal(nth(2n, ins), "rt_val_t")) {
        return xaBeA64LeafXfer(ins, s, 3n, null, null, null, sym("g"), null, 0n, amask);
      } else {
        return sym("fail");
      }
    }
    case sym("fadd-d"):
    case sym("fsub-d"):
    case sym("fmul-d"):
    case sym("fdiv-d"):
    {
      return xaBeA64LeafXfer(ins, s, 4n, null, [2n, 3n], null, sym("f"), null, 0n, amask);
    }
    case sym("fsqrt-d"):
    case sym("frintm-d"):
    case sym("frintp-d"):
    case sym("frintz-d"):
    case sym("fmov-dd"):
    case sym("fcvt-ds"):
    case sym("fcvt-sd"):
    {
      return xaBeA64LeafXfer(ins, s, 3n, null, [2n], null, sym("f"), null, 0n, amask);
    }
    case sym("fmadd-d"):
    case sym("fmsub-d"):
    {
      return xaBeA64LeafXfer(ins, s, 5n, null, [2n, 3n, 4n], null, sym("f"), null, 0n, amask);
    }
    case sym("fmov-dx"):
    case sym("scvtf-dx"):
    {
      return xaBeA64LeafXfer(ins, s, 3n, [2n], null, true, sym("f"), null, 0n, amask);
    }
    case sym("fmov-xd"):
    {
      return xaBeA64LeafXfer(ins, s, 3n, null, [2n], null, sym("g"), null, 0n, amask);
    }
    case sym("fcmp-d"):
    {
      return xaBeA64LeafXfer(ins, s, 3n, null, [1n, 2n], null, null, null, 15n, amask);
    }
    case sym("fcsel-d"):
    {
      return xaBeA64LeafXfer(ins, s, 5n, null, [2n, 3n], null, sym("f"), 4n, 0n, amask);
    }
    default:
    {
      const fpx = xaBeA64LeafFpXfer(ins, s, amask, mo);
      if ((!(al_eq(fpx, sym("none"))))) {
        return fpx;
      } else if (al_truthy(memP)) {
        return xaBeA64LeafUMem(ins, s, amask);
      } else {
        return sym("fail");
      }
    }
  }
}

/**
 * Handle `[x29, #off]` private RA spill slots (negative, inside `[lo, hi)`) and Wave 4A-3 read-only caller-stack loads
 * `[x29, #16 + slot]` (positive, declared in `stk-desc`); returns `'none` when ins does not use base x29.
 */
export function xaBeA64LeafFpXfer(ins: unknown, s: unknown, amask: unknown, mo: unknown): unknown {
  const op = head(ins);
  if ((!(vecp(mo) && (xaListLen(ins) === 4n) && al_equal(nth(2n, ins), 29n) && numberp(nth(3n, ins))))) {
    return sym("none");
  } else {
    const off = nth(3n, ins);
    if ((off < 0n)) {
      if ((((off & 7n) === 0n) &&
        (off >= al_vec_ref(mo, 1n)) &&
        (al_wrap((off + 8n)) <= al_vec_ref(mo, 2n)))) {
        switch (op) {
          case sym("ldur-x"):
          {
            return xaBeA64LeafXfer(ins, s, 4n, null, null, null, sym("g"), null, 0n, amask);
          }
          case sym("stur-x"):
          {
            return xaBeA64LeafXfer(ins, s, 4n, [1n], null, true, null, null, 0n, amask);
          }
          case sym("ldur-d"):
          {
            return xaBeA64LeafXfer(ins, s, 4n, null, null, null, sym("f"), null, 0n, amask);
          }
          case sym("stur-d"):
          {
            return xaBeA64LeafXfer(ins, s, 4n, null, [1n], null, null, null, 0n, amask);
          }
          default:
          {
            return sym("fail");
          }
        }
      } else {
        return sym("fail");
      }
    } else if (((off >= 16n) && (al_len(mo) > 3n) && pairp(al_vec_ref(mo, 3n)))) {
      const e = xaBeLeafStkEntry(al_vec_ref(mo, 3n), off);
      if (((e === null) ||
        al_eq(nth(3n, e), sym("dead")) ||
        (!(al_truthy(xaBeA64LeafScaledOkP(off, nth(2n, e))))))) {
        return sym("fail");
      } else {
        const tg = nth(1n, e);
        const h = nth(3n, e);
        if (al_equal(tg, "raw-f64")) {
          if ((pairp(h) && al_eq(head(h), sym("mem")))) {
            if ((al_eq(op, sym("ldr-x")) && al_equal(nth(1n, ins), 16n))) {
              return xaBeA64LeafXfer(ins, s, 4n, null, null, null, sym("g"), null, 0n, amask);
            } else {
              return sym("fail");
            }
          } else if (al_eq(op, sym("ldr-d"))) {
            return xaBeA64LeafXfer(ins, s, 4n, null, null, null, sym("f"), null, 0n, amask);
          } else {
            return sym("fail");
          }
        } else if ((al_equal(tg, "raw-i32") && al_eq(op, sym("ldrsw-x")))) {
          return xaBeA64LeafXfer(ins, s, 4n, null, null, null, sym("g"), null, 0n, amask);
        } else if ((al_equal(tg, "raw-u32") && al_eq(op, sym("ldr-w")))) {
          return xaBeA64LeafXfer(ins, s, 4n, null, null, null, sym("g"), null, 0n, amask);
        } else if ((al_equal(tg, "raw-bool") && al_eq(op, sym("ldr-b")))) {
          return xaBeA64LeafXfer(ins, s, 4n, null, null, null, sym("g"), null, 0n, amask);
        } else if ((al_truthy(member(tg, ["raw-u64-mod", "tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-ptr56"])) &&
          al_eq(op, sym("ldr-x")))) {
          return xaBeA64LeafXfer(ins, s, 4n, null, null, null, sym("g"), null, 0n, amask);
        } else {
          return sym("fail");
        }
      }
    } else {
      return sym("fail");
    }
  }
}

/** Byte width of a scaled / unscaled load or store opcode, or 0. */
export function xaBeA64LeafLdstSize(op: unknown): unknown {
  switch (op) {
    case sym("ldr-x"):
    case sym("str-x"):
    case sym("ldur-x"):
    case sym("stur-x"):
    case sym("ldr-d"):
    case sym("str-d"):
    case sym("ldur-d"):
    case sym("stur-d"):
    case sym("ldr-rx"):
    case sym("str-rx"):
    case sym("ldr-rd"):
    case sym("str-rd"):
    {
      return 8n;
    }
    case sym("ldr-w"):
    case sym("str-w"):
    case sym("ldrsw-x"):
    case sym("ldur-w"):
    case sym("stur-w"):
    case sym("ldursw-x"):
    case sym("ldr-s"):
    case sym("str-s"):
    case sym("ldur-s"):
    case sym("stur-s"):
    case sym("ldr-rw"):
    case sym("str-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rs"):
    case sym("str-rs"):
    {
      return 4n;
    }
    case sym("ldr-h"):
    case sym("str-h"):
    case sym("ldrsh-x"):
    case sym("ldur-h"):
    case sym("stur-h"):
    case sym("ldursh-x"):
    case sym("ldr-rh"):
    case sym("str-rh"):
    case sym("ldrsh-rx"):
    {
      return 2n;
    }
    case sym("ldr-b"):
    case sym("str-b"):
    case sym("ldrsb-x"):
    case sym("ldur-b"):
    case sym("stur-b"):
    case sym("ldursb-x"):
    case sym("ldr-rb"):
    case sym("str-rb"):
    case sym("ldrsb-rx"):
    {
      return 1n;
    }
    default:
    {
      return 0n;
    }
  }
}

/**
 * Foreign-memory half of the catalogue: scaled unsigned-offset, unscaled simm9 and register-offset GPR / D / S loads
 * and stores, ldp-off / stp-off pair copies, with the base an allowed defined GPR (never sp / x29 / xzr).
 */
export function xaBeA64LeafUMem(ins: unknown, s: unknown, amask: unknown): unknown {
  const op = head(ins);
  const sz = xaBeA64LeafLdstSize(op);
  const off = nth(3n, ins);
  if (al_truthy(xaBeX64LeafInP(
    op,
    [
      sym("ldr-x"),
      sym("ldr-w"),
      sym("ldrsw-x"),
      sym("ldr-h"),
      sym("ldrsh-x"),
      sym("ldr-b"),
      sym("ldrsb-x")
    ]
  ))) {
    if ((al_truthy(xaBeA64LeafBaseOkP(nth(2n, ins), s, amask)) &&
      al_truthy(xaBeA64LeafScaledOkP(off, sz)))) {
      return xaBeA64LeafXfer(ins, s, 4n, null, null, null, sym("g"), null, 0n, amask);
    } else {
      return sym("fail");
    }
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
      sym("ldur-x"),
      sym("ldur-w"),
      sym("ldursw-x"),
      sym("ldur-h"),
      sym("ldursh-x"),
      sym("ldur-b"),
      sym("ldursb-x")
    ]
  ))) {
    if ((al_truthy(xaBeA64LeafBaseOkP(nth(2n, ins), s, amask)) && al_truthy(xaBeA64LeafSimm9P(off)))) {
      return xaBeA64LeafXfer(ins, s, 4n, null, null, null, sym("g"), null, 0n, amask);
    } else {
      return sym("fail");
    }
  } else if (al_truthy(xaBeX64LeafInP(op, [sym("str-x"), sym("str-w"), sym("str-h"), sym("str-b")]))) {
    if ((al_truthy(xaBeA64LeafBaseOkP(nth(2n, ins), s, amask)) &&
      al_truthy(xaBeA64LeafScaledOkP(off, sz)))) {
      return xaBeA64LeafXfer(ins, s, 4n, [1n], null, true, null, null, 0n, amask);
    } else {
      return sym("fail");
    }
  } else if (al_truthy(xaBeX64LeafInP(op, [sym("stur-x"), sym("stur-w"), sym("stur-h"), sym("stur-b")]))) {
    if ((al_truthy(xaBeA64LeafBaseOkP(nth(2n, ins), s, amask)) && al_truthy(xaBeA64LeafSimm9P(off)))) {
      return xaBeA64LeafXfer(ins, s, 4n, [1n], null, true, null, null, 0n, amask);
    } else {
      return sym("fail");
    }
  } else if (al_truthy(xaBeX64LeafInP(op, [sym("ldr-d"), sym("ldr-s"), sym("ldur-d"), sym("ldur-s")]))) {
    if ((al_truthy(xaBeA64LeafBaseOkP(nth(2n, ins), s, amask)) &&
      al_truthy((
        al_truthy(xaBeX64LeafInP(op, [sym("ldr-d"), sym("ldr-s")]))
          ? xaBeA64LeafScaledOkP(off, sz)
          : xaBeA64LeafSimm9P(off)
      )))) {
      return xaBeA64LeafXfer(ins, s, 4n, null, null, null, sym("f"), null, 0n, amask);
    } else {
      return sym("fail");
    }
  } else if (al_truthy(xaBeX64LeafInP(op, [sym("str-d"), sym("str-s"), sym("stur-d"), sym("stur-s")]))) {
    if ((al_truthy(xaBeA64LeafBaseOkP(nth(2n, ins), s, amask)) &&
      al_truthy((
        al_truthy(xaBeX64LeafInP(op, [sym("str-d"), sym("str-s")]))
          ? xaBeA64LeafScaledOkP(off, sz)
          : xaBeA64LeafSimm9P(off)
      )))) {
      return xaBeA64LeafXfer(ins, s, 4n, null, [1n], null, null, null, 0n, amask);
    } else {
      return sym("fail");
    }
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
      sym("ldr-rx"),
      sym("ldr-rw"),
      sym("ldr-rh"),
      sym("ldr-rb"),
      sym("ldrsw-rx"),
      sym("ldrsh-rx"),
      sym("ldrsb-rx")
    ]
  ))) {
    if ((al_truthy(xaBeA64LeafBaseOkP(nth(2n, ins), s, amask)) &&
      al_truthy(xaBeA64LeafBaseOkP(nth(3n, ins), s, amask)) &&
      al_truthy(xaBeX64LeafInP(nth(4n, ins), [0n, 1n])))) {
      return xaBeA64LeafXfer(ins, s, 5n, null, null, null, sym("g"), null, 0n, amask);
    } else {
      return sym("fail");
    }
  } else if (al_truthy(xaBeX64LeafInP(op, [sym("str-rx"), sym("str-rw"), sym("str-rh"), sym("str-rb")]))) {
    if ((al_truthy(xaBeA64LeafBaseOkP(nth(2n, ins), s, amask)) &&
      al_truthy(xaBeA64LeafBaseOkP(nth(3n, ins), s, amask)) &&
      al_truthy(xaBeX64LeafInP(nth(4n, ins), [0n, 1n])))) {
      return xaBeA64LeafXfer(ins, s, 5n, [1n], null, true, null, null, 0n, amask);
    } else {
      return sym("fail");
    }
  } else if (al_truthy(xaBeX64LeafInP(op, [sym("ldr-rd"), sym("ldr-rs")]))) {
    if ((al_truthy(xaBeA64LeafBaseOkP(nth(2n, ins), s, amask)) &&
      al_truthy(xaBeA64LeafBaseOkP(nth(3n, ins), s, amask)) &&
      al_truthy(xaBeX64LeafInP(nth(4n, ins), [0n, 1n])))) {
      return xaBeA64LeafXfer(ins, s, 5n, null, null, null, sym("f"), null, 0n, amask);
    } else {
      return sym("fail");
    }
  } else if (al_truthy(xaBeX64LeafInP(op, [sym("str-rd"), sym("str-rs")]))) {
    if ((al_truthy(xaBeA64LeafBaseOkP(nth(2n, ins), s, amask)) &&
      al_truthy(xaBeA64LeafBaseOkP(nth(3n, ins), s, amask)) &&
      al_truthy(xaBeX64LeafInP(nth(4n, ins), [0n, 1n])))) {
      return xaBeA64LeafXfer(ins, s, 5n, null, [1n], null, null, null, 0n, amask);
    } else {
      return sym("fail");
    }
  } else if (al_eq(op, sym("ldp-off"))) {
    if ((al_truthy(xaBeA64LeafBaseOkP(nth(3n, ins), s, amask)) &&
      al_truthy(xaBeA64LeafImm7P(nth(4n, ins))))) {
      return xaBeA64LeafXfer(ins, s, 5n, null, null, null, sym("gg"), null, 0n, amask);
    } else {
      return sym("fail");
    }
  } else if (al_eq(op, sym("stp-off"))) {
    if ((al_truthy(xaBeA64LeafBaseOkP(nth(3n, ins), s, amask)) &&
      al_truthy(xaBeA64LeafImm7P(nth(4n, ins))))) {
      return xaBeA64LeafXfer(ins, s, 5n, [1n, 2n], null, true, null, null, 0n, amask);
    } else {
      return sym("fail");
    }
  } else {
    return sym("fail");
  }
}

/** True when off is an aligned scaled unsigned imm12 byte offset for an access of sz bytes. */
export function xaBeA64LeafScaledOkP(off: unknown, sz: unknown): unknown {
  return (
    numberp(off) &&
    (
      al_bool((sz > 0n)) &&
      (
        al_bool((off >= 0n)) &&
        (al_bool((al_mod(off, sz) === 0n)) && al_bool((off <= al_wrap((4095n * sz)))))
      )
    )
  );
}

/** True when off fits the unscaled simm9 range [-256, 255]. */
export function xaBeA64LeafSimm9P(off: unknown): unknown {
  return (numberp(off) && (al_bool((off >= -256n)) && al_bool((off <= 255n))));
}

/** True when k fits a pair simm7 (scaled by 8): [-64, 63]. */
export function xaBeA64LeafImm7P(k: unknown): unknown {
  return (numberp(k) && (al_bool((k >= -64n)) && al_bool((k <= 63n))));
}

/** True when two split states are equal component by component. */
export function xaBeA64LeafStEqP(a: unknown, b: unknown): unknown {
  return (
    al_bool((al_vec_ref(a, 0n) === al_vec_ref(b, 0n))) &&
    (
      al_bool((al_vec_ref(a, 1n) === al_vec_ref(b, 1n))) &&
      al_bool((al_vec_ref(a, 2n) === al_vec_ref(b, 2n)))
    )
  );
}

/** Join two states by intersection (a value or flag is defined only when defined on every incoming path). */
export function xaBeA64LeafMeet(a: unknown, b: unknown): unknown {
  return [
    (al_vec_ref(a, 0n) & al_vec_ref(b, 0n)),
    (al_vec_ref(a, 1n) & al_vec_ref(b, 1n)),
    (al_vec_ref(a, 2n) & al_vec_ref(b, 2n))
  ];
}

/**
 * Prove every reachable instruction (worklist of (pc . state), seen: pc -> joined state). A branch to bail is an
 * exit; any other branch must name a clone label; `ret` needs the return register defined (d0 for an `f64`
 * clone, x0 otherwise); a reachable fall-off fails. Returns seen or 'fail.
 */
export function xaBeA64LeafUWalk(code: unknown, labels: unknown, wl: unknown, seen: unknown, retTy: unknown, bail: unknown, amask: unknown, memP: unknown): unknown {
  if ((wl === null)) {
    return seen;
  } else {
    const pc = head(head(wl));
    const incoming = tail(head(wl));
    const old = (seen.get(pc) ?? null);
    const s = ((old === null) ? incoming : xaBeA64LeafMeet(old, incoming));
    if (((pc === null) || (pc >= al_len(code)))) {
      return sym("fail");
    } else if (((!(old === null)) && al_truthy(xaBeA64LeafStEqP(s, old)))) {
      return xaBeA64LeafUWalk(code, labels, tail(wl), seen, retTy, bail, amask, memP);
    } else {
      const ins = al_at(code, pc);
      const op = head(ins);
      const bp = xaBeA64LeafBranchPos(op);
      const lbl = (al_truthy(bp) ? nth(bp, ins) : null);
      const bailP = (al_truthy(bp) ? al_equal(lbl, bail) : null);
      const next = xaBeA64LeafUMins(ins, s, amask, memP);
      const target = ((al_truthy(bp) && (!al_truthy(bailP))) ? (labels.get(lbl) ?? null) : null);
      const seen1 = mapPut(seen, pc, s);
      if ((al_eq(next, sym("fail")) || (al_truthy(bp) && (!al_truthy(bailP)) && (target === null)))) {
        return sym("fail");
      } else if (al_eq(op, sym("ret"))) {
        if (al_truthy((
          al_equal(retTy, "f64")
            ? xaBeA64LeafFreadsOkP([sym("ret"), 0n], [1n], al_vec_ref(s, 1n))
            : xaBeA64LeafGreadP(0n, al_vec_ref(s, 0n), null)
        ))) {
          return xaBeA64LeafUWalk(code, labels, tail(wl), seen1, retTy, bail, amask, memP);
        } else {
          return sym("fail");
        }
      } else {
        return xaBeA64LeafUWalk(code, labels, (() => {
          const fall = (al_eq(op, sym("b")) ? tail(wl) : cons(cons(al_wrap((pc + 1n)), next), tail(wl)));
          if ((al_truthy(bp) && (!al_truthy(bailP)))) {
            return cons(cons(target, next), fall);
          } else {
            return fall;
          }
        })(), seen1, retTy, bail, amask, memP);
      }
    }
  }
}

/**
 * Copy the swept (reachable) instructions with private index labels; far branch forms become near (the clone is
 * capped at 2048 instructions), a branch to the bailout label keeps it.
 */
export function xaBeA64LeafUEmit(code: unknown, i: unknown, labels: unknown, seen: unknown, pfx: unknown, bail: unknown, acc: unknown): unknown {
  if ((i >= al_len(code))) {
    return reverse(acc);
  } else {
    const ins = al_at(code, i);
    const op = head(ins);
    const pos = xaBeA64LeafBranchPos(op);
    const raw = (al_truthy(pos) ? nth(pos, ins) : null);
    const l = ((pos === null) ? null : (al_equal(raw, bail) ? bail : xaBeA64LeafLabel(pfx, (labels.get(raw) ?? null))));
    const a = ((!seen.has(i)) ? acc : (al_eq(op, sym("lbl")) ? cons([sym("lbl"), xaBeA64LeafLabel(pfx, i)], acc) : (al_eq(op, sym("b")) ? cons([sym("b"), l], acc) : (al_truthy(xaBeA64InListP(
      op,
      [sym("bcond"), sym("bcond-far"), sym("cbz"), sym("cbnz"), sym("cbz-far"), sym("cbnz-far")]
    )) ? cons(
      [
        (() => {
          switch (op) {
            case sym("bcond-far"):
            {
              return sym("bcond");
            }
            case sym("cbz-far"):
            {
              return sym("cbz");
            }
            case sym("cbnz-far"):
            {
              return sym("cbnz");
            }
            default:
            {
              return op;
            }
          }
        })(),
        nth(1n, ins),
        l
      ],
      acc
    ) : ((!(pos === null)) ? cons(
      [
        (al_truthy(xaBeA64InListP(op, [sym("tbz"), sym("tbz-far")])) ? sym("tbz") : sym("tbnz")),
        nth(1n, ins),
        nth(2n, ins),
        l
      ],
      acc
    ) : cons(ins, acc))))));
    return xaBeA64LeafUEmit(code, al_wrap((i + 1n)), labels, seen, pfx, bail, a);
  }
}

/** GPRs instruction ins writes (position 1 for every GPR-writing catalogue form, positions 1 and 2 for ldp-off). */
export function xaBeA64LeafGw(ins: unknown): unknown {
  const op = head(ins);
  if (al_eq(op, sym("ldp-off"))) {
    return [nth(1n, ins), nth(2n, ins)];
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
      sym("movz"),
      sym("movn"),
      sym("movk"),
      sym("mov-rr"),
      sym("neg-r"),
      sym("mvn-r"),
      sym("clz"),
      sym("rbit"),
      sym("rev"),
      sym("rev32"),
      sym("add-i"),
      sym("sub-i"),
      sym("add-i12"),
      sym("sub-i12"),
      sym("ror-i32"),
      sym("ror-i64"),
      sym("ubfm"),
      sym("sbfm"),
      sym("and-bm"),
      sym("orr-bm"),
      sym("eor-bm"),
      sym("and-bm0"),
      sym("orr-bm0"),
      sym("eor-bm0"),
      sym("add-r"),
      sym("sub-r"),
      sym("and-r"),
      sym("bic-r"),
      sym("orr-r"),
      sym("orn-r"),
      sym("eor-r"),
      sym("mul"),
      sym("smulh"),
      sym("umulh"),
      sym("lslv"),
      sym("lsrv"),
      sym("asrv"),
      sym("rorv"),
      sym("rorv32"),
      sym("sdiv"),
      sym("udiv"),
      sym("madd"),
      sym("msub"),
      sym("add-r-lsl"),
      sym("add-r-lsr"),
      sym("add-r-asr"),
      sym("sub-r-lsl"),
      sym("sub-r-lsr"),
      sym("sub-r-asr"),
      sym("and-r-lsl"),
      sym("and-r-lsr"),
      sym("and-r-asr"),
      sym("orr-r-lsl"),
      sym("orr-r-lsr"),
      sym("orr-r-asr"),
      sym("eor-r-lsl"),
      sym("eor-r-lsr"),
      sym("eor-r-asr"),
      sym("adds-r"),
      sym("subs-r"),
      sym("adds-i"),
      sym("subs-i"),
      sym("adds-i12"),
      sym("subs-i12"),
      sym("csel"),
      sym("csinc"),
      sym("csinv"),
      sym("csneg"),
      sym("cset"),
      sym("adr-ldr-x"),
      sym("fmov-xd"),
      sym("ldr-x"),
      sym("ldr-w"),
      sym("ldrsw-x"),
      sym("ldr-h"),
      sym("ldrsh-x"),
      sym("ldr-b"),
      sym("ldrsb-x"),
      sym("ldur-x"),
      sym("ldur-w"),
      sym("ldursw-x"),
      sym("ldur-h"),
      sym("ldursh-x"),
      sym("ldur-b"),
      sym("ldursb-x"),
      sym("ldr-rx"),
      sym("ldr-rw"),
      sym("ldr-rh"),
      sym("ldr-rb"),
      sym("ldrsw-rx"),
      sym("ldrsh-rx"),
      sym("ldrsb-rx")
    ]
  ))) {
    return [nth(1n, ins)];
  } else {
    return null;
  }
}

/** Union mask of the GPRs written by xs. */
export function xaBeA64LeafGwMask(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaBeA64LeafGwMask(tail(xs), xaBeA64LeafOrRegs(xaBeA64LeafGw(head(xs)), acc));
  }
}

export function xaBeA64LeafOrRegs(rs: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return acc;
  } else {
    return xaBeA64LeafOrRegs(tail(rs), (numberp(head(rs)) ? (acc | al_wrap((1n << (head(rs) & 63n)))) : acc));
  }
}

/**
 * Strip the RA-emitted frame of a framed AArch64 clone body: `stp-pre 29 30 31 -2; mov-rr 29 31; [sub-i 31 31 S];
 * [stur-x 31 29 -8]` at entry and `mov-rr 31 29; ldp-post 29 30 31 2; ret` -> `ret` at every exit. Scans actual
 * negative `[x29, #off]` spill accesses to compute `#(body h spill-bytes)` (`h = 8`, `spill-bytes = -8 - min-neg`
 * when negative slots exist, else `h = 0, spill-bytes = 0`), or `'fail`.
 */
export function xaBeA64LeafRaUnframe(xs: unknown): unknown {
  if ((!(pairp(xs) && al_equal(head(xs), [sym("stp-pre"), 29n, 30n, 31n, -2n])))) {
    return [xs, 0n, 0n];
  } else if ((!(pairp(tail(xs)) && al_equal(nth(1n, xs), [sym("mov-rr"), 29n, 31n])))) {
    return sym("fail");
  } else {
    const r1 = tail(tail(xs));
    const s = (
      (pairp(r1) &&
        pairp(head(r1)) &&
        al_eq(head(head(r1)), sym("sub-i")) &&
        al_equal(nth(1n, head(r1)), 31n) &&
        al_equal(nth(2n, head(r1)), 31n) &&
        numberp(nth(3n, head(r1))))
        ? nth(3n, head(r1))
        : 0n
    );
    const r2 = ((s > 0n) ? tail(r1) : r1);
    const r3 = ((pairp(r2) && al_equal(head(r2), [sym("stur-x"), 31n, 29n, -8n])) ? tail(r2) : r2);
    const body = xaBeA64LeafUnframeExits(r3, null);
    const mneg = xaBeA64LeafMinNegFp(body, 0n);
    if (((!((s & 15n) === 0n)) || (s > 2048n) || al_eq(mneg, sym("bad")))) {
      return sym("fail");
    } else if ((mneg < 0n)) {
      return [body, 8n, al_wrap((-8n - mneg))];
    } else {
      return [body, 0n, 0n];
    }
  }
}

/** Replace every `mov-rr 31 29; ldp-post 29 30 31 2; ret` exit with plain `(ret)`. */
export function xaBeA64LeafUnframeExits(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((al_equal(head(xs), [sym("mov-rr"), 31n, 29n]) &&
    pairp(tail(xs)) &&
    al_equal(nth(1n, xs), [sym("ldp-post"), 29n, 30n, 31n, 2n]) &&
    pairp(tail(tail(xs))) &&
    al_equal(nth(2n, xs), [sym("ret")]))) {
    return xaBeA64LeafUnframeExits(tail(tail(tail(xs))), cons([sym("ret")], acc));
  } else {
    return xaBeA64LeafUnframeExits(tail(xs), cons(head(xs), acc));
  }
}

/** Minimum negative `[x29, #off]` offset used in xs (0 if none, `'bad` on misaligned or header slot `-8`). */
export function xaBeA64LeafMinNegFp(xs: unknown, mn: unknown): unknown {
  if ((xs === null)) {
    return mn;
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : null);
    if ((al_truthy(xaBeX64LeafInP(op, [sym("ldur-x"), sym("stur-x"), sym("ldur-d"), sym("stur-d")])) &&
      al_equal(nth(2n, ins), 29n) &&
      numberp(nth(3n, ins)) &&
      (nth(3n, ins) < 0n))) {
      const off = nth(3n, ins);
      if (((!((off & 7n) === 0n)) || (off > -16n) || (off < -256n))) {
        return sym("bad");
      } else {
        return xaBeA64LeafMinNegFp(tail(xs), ((off < mn) ? off : mn));
      }
    } else {
      return xaBeA64LeafMinNegFp(tail(xs), mn);
    }
  }
}

/** Remap ONLY negative private `[x29, #off]` RA spill slots by `delta`; positive `[x29, #16+slot]` loads stay intact. */
export function xaBeA64LeafRemapSpills(xs: unknown, delta: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : null);
    return xaBeA64LeafRemapSpills(tail(xs), delta, cons(
      (
        (al_truthy(xaBeX64LeafInP(op, [sym("ldur-x"), sym("stur-x"), sym("ldur-d"), sym("stur-d")])) &&
          al_equal(nth(2n, ins), 29n) &&
          numberp(nth(3n, ins)) &&
          (nth(3n, ins) < 0n))
          ? [op, nth(1n, ins), 29n, al_wrap((nth(3n, ins) + delta))]
          : ins
      ),
      acc
    ));
  }
}

/** True when AArch64 MIR list xs references private slot `[x29, #off]`. */
export function xaBeA64LeafUsesFpOffP(xs: unknown, off: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy((() => {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : null);
    return (
      al_truthy(xaBeX64LeafInP(op, [sym("ldur-x"), sym("stur-x"), sym("ldur-d"), sym("stur-d")]))
        ? (al_equal(nth(2n, ins), 29n) && al_equal(nth(3n, ins), off))
        : null
    );
  })())) {
    return true;
  } else {
    return xaBeA64LeafUsesFpOffP(tail(xs), off);
  }
}

/**
 * AArch64 MIR clone of a unified leaf body with optional RA spill unframing and Wave 4A-3 `stk-desc`:
 * returns `#(body tier used-cs spill h)` or nil.
 */
export function xaBeA64LeafCloneUEx(ir: unknown, flbl: unknown, cSym: unknown, fixr: unknown, ngpr: unknown, nfpr: unknown, retTy: unknown, csP: unknown, memP: unknown, spillP: unknown, stkDesc: unknown): unknown {
  const bail = xaBeLeafBailLbl(cSym);
  const stkP = pairp(stkDesc);
  const rest0 = (
    (pairp(ir) && al_equal(head(ir), [sym("lbl"), flbl]))
      ? xaBeA64LeafStripDbg(tail(ir), null)
      : sym("fail")
  );
  const bodyRaw = (
    (al_eq(rest0, sym("fail")) || (xaListLen(rest0) > 2048n))
      ? sym("fail")
      : xaBeA64LeafStripMv(xaBeA64LeafStackTail(rest0), null)
  );
  const uf = (al_eq(bodyRaw, sym("fail")) ? sym("fail") : ((al_truthy(spillP) || al_truthy(stkP)) ? xaBeA64LeafRaUnframe(bodyRaw) : [bodyRaw, 0n, 0n]));
  const rest = (al_eq(uf, sym("fail")) ? sym("fail") : al_vec_ref(uf, 0n));
  if (al_eq(rest, sym("fail"))) {
    return null;
  } else {
    const body = xaBeA64LeafStripHead(rest, fixr, null);
    const labels = xaBeA64LeafLabels(body, 0n, new Map(), mapPut(mapPut(new Map(), al_str(flbl), true), bail, true));
    const code = xaAirListToVec(body);
    const amask = xaBeA64LeafGmask(csP);
    const mo = (
      ((al_vec_ref(uf, 2n) > 0n) || al_truthy(stkP))
        ? [
          memP,
          al_wrap((0n - al_wrap((al_vec_ref(uf, 1n) + al_vec_ref(uf, 2n))))),
          al_wrap((0n - al_vec_ref(uf, 1n))),
          stkDesc
        ]
        : memP
    );
    const init = [al_wrap((al_wrap((1n << (ngpr & 63n))) - 1n)), al_wrap((al_wrap((1n << (nfpr & 63n))) - 1n)), 0n];
    const seen = (
      al_eq(labels, sym("fail"))
        ? sym("fail")
        : xaBeA64LeafUWalk(code, labels, [cons(0n, init)], new Map(), retTy, bail, amask, mo)
    );
    if (al_eq(seen, sym("fail"))) {
      return null;
    } else {
      const out = xaBeA64LeafUEmit(code, 0n, labels, seen, (".Llf_a64_" + al_str(al_len(cSym)) + "_" + cSym + "_"), bail, [[sym("lbl"), (".Lleaf_a64_" + cSym)]]);
      const mneg = (al_truthy(stkP) ? xaBeA64LeafMinNegFp(out, 0n) : 0n);
      const spill1 = ((!al_truthy(stkP)) ? al_vec_ref(uf, 2n) : ((numberp(mneg) && (mneg < 0n)) ? al_wrap((-8n - mneg)) : 0n));
      const h1 = ((!al_truthy(stkP)) ? al_vec_ref(uf, 1n) : ((numberp(mneg) && (mneg < 0n)) ? 8n : 0n));
      if ((al_eq(mneg, sym("bad")) || ((!al_truthy(spillP)) && (spill1 > 0n)))) {
        return null;
      } else {
        return [
          out,
          ((xaBeA64LeafBailRefs(out, bail, 0n) > 0n) ? 2n : 1n),
          xaBeLeafUsedCs([19n, 20n, 21n, 22n, 23n, 24n, 25n, 26n, 27n], xaBeA64LeafGwMask(out, 0n), null),
          spill1,
          h1
        ];
      }
    }
  }
}

/** Number of branches to the bailout label left in an AArch64 swept stream. */
export function xaBeA64LeafBailRefs(xs: unknown, bail: unknown, n: unknown): unknown {
  if ((xs === null)) {
    return n;
  } else if (al_equal(xaBeLeafMirBrLbl(head(xs), "aarch64"), bail)) {
    return xaBeA64LeafBailRefs(tail(xs), bail, al_wrap((n + 1n)));
  } else {
    return xaBeA64LeafBailRefs(tail(xs), bail, n);
  }
}

/** True when AArch64 MIR ins may write GPR r (unknown opcodes write everything). */
export function xaBeA64LeafWritesP(ins: unknown, r: unknown): unknown {
  const op = head(ins);
  if (al_truthy(xaBeX64LeafInP(
    op,
    [
      sym("lbl"),
      sym("nop"),
      sym("ret"),
      sym("b"),
      sym("bcond"),
      sym("cbz"),
      sym("cbnz"),
      sym("tbz"),
      sym("tbnz"),
      sym("cmp-i"),
      sym("cmn-i"),
      sym("cmp-i12"),
      sym("cmn-i12"),
      sym("tst-bm"),
      sym("tst-bm0"),
      sym("cmp-r"),
      sym("cmp-r-asr63"),
      sym("tst-r"),
      sym("cmp-r-lsl"),
      sym("cmp-r-lsr"),
      sym("cmp-r-asr"),
      sym("tst-r-lsl"),
      sym("tst-r-lsr"),
      sym("tst-r-asr"),
      sym("ccmp-i"),
      sym("fcmp-d"),
      sym("str-x"),
      sym("str-w"),
      sym("str-h"),
      sym("str-b"),
      sym("stur-x"),
      sym("stur-w"),
      sym("stur-h"),
      sym("stur-b"),
      sym("str-d"),
      sym("str-s"),
      sym("stur-d"),
      sym("stur-s"),
      sym("str-rx"),
      sym("str-rw"),
      sym("str-rh"),
      sym("str-rb"),
      sym("str-rd"),
      sym("str-rs"),
      sym("stp-off"),
      sym("fadd-d"),
      sym("fsub-d"),
      sym("fmul-d"),
      sym("fdiv-d"),
      sym("fsqrt-d"),
      sym("frintm-d"),
      sym("frintp-d"),
      sym("frintz-d"),
      sym("fmov-dd"),
      sym("fcvt-ds"),
      sym("fcvt-sd"),
      sym("fmadd-d"),
      sym("fmsub-d"),
      sym("fmov-dx"),
      sym("scvtf-dx"),
      sym("fcsel-d"),
      sym("ldr-d"),
      sym("ldr-s"),
      sym("ldur-d"),
      sym("ldur-s"),
      sym("ldr-rd"),
      sym("ldr-rs")
    ]
  ))) {
    return null;
  } else if (pairp(xaBeA64LeafGw(ins))) {
    return xaBeX64LeafInP(r, xaBeA64LeafGw(ins));
  } else {
    return true;
  }
}

/**
 * The 64-bit word the materialization chain ending at index p leaves in cur: a `movz` / `movn` followed by `movk`
 * writes evaluated exactly in program order (each `movk` replaces its whole halfword, so `movz x2, #1; movk x2, #0`
 * is 0; Sol R1 B1), or the decoded logical immediate of `orr cur, xzr, #bitmask`. nil when the chain is broken by any
 * other write to cur, a label, or the clone entry.
 */
export function xaBeA64LeafImmWord(code: unknown, p: unknown, cur: unknown, ks: unknown): unknown {
  if ((p < 0n)) {
    return null;
  } else {
    const ins = al_vec_ref(code, p);
    const op = head(ins);
    if (al_eq(op, sym("lbl"))) {
      return null;
    } else if ((!(al_truthy(xaBeA64LeafWritesP(ins, cur))))) {
      return xaBeA64LeafImmWord(code, al_wrap((p - 1n)), cur, ks);
    } else if ((al_eq(op, sym("movk")) && al_equal(nth(1n, ins), cur) && al_truthy(xaBeA64LeafHwOkP(ins)))) {
      return xaBeA64LeafImmWord(code, al_wrap((p - 1n)), cur, cons(ins, ks));
    } else if ((al_truthy(xaBeX64LeafInP(op, [sym("movz"), sym("movn")])) &&
      al_equal(nth(1n, ins), cur) &&
      al_truthy(xaBeA64LeafHwOkP(ins)))) {
      return xaBeA64LeafMovkApply(ks, (() => {
        const v = (nth(2n, ins) * xaBeLeafIvPow2(al_wrap((16n * nth(3n, ins)))));
        if (al_eq(op, sym("movz"))) {
          return v;
        } else {
          return (xaBeLeafIvUmax() - v);
        }
      })());
    } else if (((ks === null) &&
      al_truthy(xaBeX64LeafInP(op, [sym("orr-bm"), sym("orr-bm0")])) &&
      al_equal(nth(1n, ins), cur) &&
      al_equal(nth(2n, ins), 31n))) {
      return xaBeA64LeafBmWord((al_eq(op, sym("orr-bm")) ? 1n : 0n), nth(3n, ins), nth(4n, ins));
    } else {
      return null;
    }
  }
}

export function xaBeA64LeafHwOkP(ins: unknown): unknown {
  return (
    al_bool((xaListLen(ins) === 4n)) &&
    (
      numberp(nth(2n, ins)) &&
      (
        al_bool((nth(2n, ins) >= 0n)) &&
        (
          al_bool((nth(2n, ins) <= 65535n)) &&
          (numberp(nth(3n, ins)) && (al_bool((nth(3n, ins) >= 0n)) && al_bool((nth(3n, ins) <= 3n))))
        )
      )
    )
  );
}

export function xaBeA64LeafMovkApply(ks: unknown, v: unknown): unknown {
  if ((ks === null)) {
    return v;
  } else {
    const sc = xaBeLeafIvPow2(al_wrap((16n * nth(3n, head(ks)))));
    const old = al_mod(xaBeLeafIvFdiv(v, sc), 65536n);
    return xaBeA64LeafMovkApply(tail(ks), ((v - (old * sc)) + (nth(2n, head(ks)) * sc)));
  }
}

/** Decoded 64-bit AArch64 logical immediate (DecodeBitMasks with sf = 1) of fields n, immr, imms, or nil when reserved. */
export function xaBeA64LeafBmWord(n: unknown, immr: unknown, imms: unknown): unknown {
  if ((!(numberp(immr) &&
    numberp(imms) &&
    (immr >= 0n) &&
    (immr <= 63n) &&
    (imms >= 0n) &&
    (imms <= 63n)))) {
    return null;
  } else {
    const len_2 = xaBeA64LeafHibit((al_wrap((n << 6n)) | (imms ^ 63n)), 6n);
    if ((len_2 < 1n)) {
      return null;
    } else {
      const es = al_wrap((1n << (len_2 & 63n)));
      const lv = al_wrap((es - 1n));
      const sv = (imms & lv);
      const r = (immr & lv);
      if ((sv === lv)) {
        return null;
      } else {
        const w = (xaBeLeafIvPow2(al_wrap((sv + 1n))) - 1n);
        const m = (xaBeLeafIvPow2(es) - 1n);
        const e = al_mod((xaBeLeafIvFdiv(w, xaBeLeafIvPow2(r)) + (w * xaBeLeafIvPow2(al_wrap((es - r))))), (m + 1n));
        return xaBeA64LeafBmRep(e, es, 0n, 0n);
      }
    }
  }
}

export function xaBeA64LeafHibit(v: unknown, k: unknown): unknown {
  if ((k < 0n)) {
    return -1n;
  } else if ((!((v & al_wrap((1n << (k & 63n)))) === 0n))) {
    return k;
  } else {
    return xaBeA64LeafHibit(v, al_wrap((k - 1n)));
  }
}

export function xaBeA64LeafBmRep(e: unknown, es: unknown, sh: unknown, acc: unknown): unknown {
  if ((sh >= 64n)) {
    return acc;
  } else {
    return xaBeA64LeafBmRep(e, es, al_wrap((sh + es)), (acc + (e * xaBeLeafIvPow2(sh))));
  }
}

/** True when x names an ordinary AArch64 GPR x0..x30 (register 31 is SP or XZR by encoding: never a chain link). */
export function xaBeA64LeafGprP(x: unknown): unknown {
  return (numberp(x) && (al_bool((x >= 0n)) && al_bool((x <= 30n))));
}

/** Inverse AArch64 condition code ("" for unknown). */
export function xaBeA64LeafInvCc(cc: unknown): unknown {
  if (al_equal(cc, "eq")) {
    return "ne";
  } else if (al_equal(cc, "ne")) {
    return "eq";
  } else if (al_equal(cc, "gt")) {
    return "le";
  } else if (al_equal(cc, "le")) {
    return "gt";
  } else if (al_equal(cc, "ge")) {
    return "lt";
  } else if (al_equal(cc, "lt")) {
    return "ge";
  } else if (al_equal(cc, "hi")) {
    return "ls";
  } else if (al_equal(cc, "ls")) {
    return "hi";
  } else if (al_equal(cc, "hs")) {
    return "lo";
  } else if (al_equal(cc, "lo")) {
    return "hs";
  } else if (al_equal(cc, "cs")) {
    return "cc";
  } else if (al_equal(cc, "cc")) {
    return "cs";
  } else {
    return "";
  }
}

/**
 * True when AArch64 ordinary GPRs a and b (x0..x30, never reg 31 SP/XZR) hold the same value just after index p:
 * equal, or a straight-line `mov-rr a b` / `mov-rr b a` reached with zero intervening labels or writes to either.
 */
export function xaBeA64LeafSameValP(code: unknown, p: unknown, a: unknown, b: unknown): unknown {
  if ((!(al_truthy(xaBeA64LeafGprP(a)) && al_truthy(xaBeA64LeafGprP(b))))) {
    return null;
  } else if (al_equal(a, b)) {
    return true;
  } else if ((p < 0n)) {
    return null;
  } else {
    const ins = al_vec_ref(code, p);
    if (al_eq(head(ins), sym("lbl"))) {
      return null;
    } else if ((al_equal(ins, [sym("mov-rr"), a, b]) || al_equal(ins, [sym("mov-rr"), b, a]))) {
      return true;
    } else if ((al_truthy(xaBeA64LeafWritesP(ins, a)) || al_truthy(xaBeA64LeafWritesP(ins, b)))) {
      return null;
    } else {
      return xaBeA64LeafSameValP(code, al_wrap((p - 1n)), a, b);
    }
  }
}

/** True when no instruction in index range [lo, hi) writes AArch64 GPR r. */
export function xaBeA64LeafNoWriteIn(code: unknown, lo: unknown, hi: unknown, r: unknown): unknown {
  if ((lo >= hi)) {
    return true;
  } else if (al_truthy(xaBeA64LeafWritesP(al_vec_ref(code, lo), r))) {
    return null;
  } else {
    return xaBeA64LeafNoWriteIn(code, al_wrap((lo + 1n)), hi, r);
  }
}

/**
 * Reaching straight-line NZCV-defining instruction `(q . ins)` strictly before index p with ZERO intervening labels,
 * branches, or NZCV writers, or nil.
 */
export function xaBeA64LeafReachNzcvAny(code: unknown, p: unknown): unknown {
  return xaBeA64LeafRnaLoop(code, al_wrap((p - 1n)));
}

export function xaBeA64LeafRnaLoop(code: unknown, q: unknown): unknown {
  if ((q < 0n)) {
    return null;
  } else {
    const ins = al_vec_ref(code, q);
    const op = head(ins);
    if ((al_eq(op, sym("lbl")) ||
      al_eq(op, sym("ret")) ||
      (!(xaBeLeafMirBrLbl(ins, "aarch64") === null)))) {
      return null;
    } else if (al_truthy(xaBeA64LeafNzcvMayWriteP(ins))) {
      return cons(q, ins);
    } else {
      return xaBeA64LeafRnaLoop(code, al_wrap((q - 1n)));
    }
  }
}

/** True when 4-bit NZCV immediate `nzcv` (N=8, Z=4, C=2, V=1) satisfies AArch64 condition code `cc`. */
export function xaBeA64LeafNzcvSatP(nzcv: unknown, cc: unknown): unknown {
  const n = al_bool((!((nzcv & 8n) === 0n)));
  const z = al_bool((!((nzcv & 4n) === 0n)));
  const c = al_bool((!((nzcv & 2n) === 0n)));
  const v = al_bool((!((nzcv & 1n) === 0n)));
  if (al_equal(cc, "eq")) {
    return z;
  } else if (al_equal(cc, "ne")) {
    return al_bool((!al_truthy(z)));
  } else if (al_equal(cc, "le")) {
    return (al_truthy(z) ? z : al_bool((!(al_eq(n, v)))));
  } else if (al_equal(cc, "gt")) {
    return (al_bool((!al_truthy(z))) && al_eq(n, v));
  } else if (al_equal(cc, "lt")) {
    return al_bool((!(al_eq(n, v))));
  } else if (al_equal(cc, "ge")) {
    return al_eq(n, v);
  } else if (al_equal(cc, "ls")) {
    return ((!al_truthy(c)) ? true : z);
  } else if (al_equal(cc, "hi")) {
    return (al_truthy(c) ? al_bool((!al_truthy(z))) : null);
  } else if ((al_equal(cc, "lo") || al_equal(cc, "cc"))) {
    return al_bool((!al_truthy(c)));
  } else if ((al_equal(cc, "hs") || al_equal(cc, "cs"))) {
    return c;
  } else {
    return null;
  }
}

/** Extract the tested ordinary GPR (x0..x30, never reg 31 SP/XZR) of an AArch64 compare instruction `ti` (or nil). */
export function xaBeA64LeafCmpReg(ti: unknown): unknown {
  const op = (pairp(ti) ? head(ti) : null);
  const r = (al_truthy(xaBeX64LeafInP(op, [sym("cmp-i"), sym("cmp-i12"), sym("cmn-i"), sym("cmn-i12"), sym("ccmp-i")])) ? nth(1n, ti) : ((al_eq(op, sym("cmp-r")) && al_equal(nth(2n, ti), 31n)) ? nth(1n, ti) : ((al_eq(op, sym("cmp-r")) && al_equal(nth(1n, ti), 31n)) ? nth(2n, ti) : null)));
  if (al_truthy(xaBeA64LeafGprP(r))) {
    return r;
  } else {
    return null;
  }
}

/**
 * True when reaching NZCV chain ending before `p` under condition `cc` (satisfied when `taken-p`, else falsified)
 * proves 64-bit `cur != 0` at `p`: handles direct `cmp-i`/`cmn-i`/`cmp-r xzr` (with straight-line copy alias via
 * `same-val-p`) AND peephole-fused `ccmp-i` chains (`cmp x0, #0; ccmp x1, #0, #4, gt; b.le exit` -> on fallthrough,
 * `nzcv=4` satisfies `"le"`, proving BOTH `x1 > 0` AND `gt` held on `cmp x0, #0` -> `x0 > 0`).
 */
export function xaBeA64LeafNzAtP(code: unknown, p: unknown, cc: unknown, takenP: unknown, cur: unknown, fuel: unknown): unknown {
  if ((fuel <= 0n)) {
    return null;
  } else {
    const rf = xaBeA64LeafReachNzcvAny(code, p);
    const q = (al_truthy(rf) ? head(rf) : -1n);
    const ti = (al_truthy(rf) ? tail(rf) : null);
    const op = (al_truthy(ti) ? head(ti) : null);
    if ((ti === null)) {
      return null;
    } else if ((al_eq(op, sym("ccmp-i")) &&
      (xaListLen(ti) === 5n) &&
      al_truthy(xaBeA64LeafGprP(nth(1n, ti))) &&
      numberp(nth(2n, ti)) &&
      (nth(2n, ti) >= 0n) &&
      (nth(2n, ti) <= 31n) &&
      numberp(nth(3n, ti)) &&
      (nth(3n, ti) >= 0n) &&
      (nth(3n, ti) <= 15n) &&
      stringp(nth(4n, ti)))) {
      const r2 = nth(1n, ti);
      const imm2 = nth(2n, ti);
      const nzcv = nth(3n, ti);
      const cc1 = nth(4n, ti);
      const sat = xaBeA64LeafNzcvSatP(nzcv, cc);
      if ((al_truthy(xaBeX64LeafInP(cc, ["eq", "ne", "le", "gt", "lt", "ge", "ls", "hi", "lo", "cc", "hs", "cs"])) &&
        al_eq(sat, al_bool((!al_truthy(takenP)))))) {
        return al_or(
          (
            al_truthy(xaBeA64LeafNoWriteIn(code, al_wrap((q + 1n)), p, r2))
              ? (
                al_truthy(xaBeA64LeafNzBcondP([sym("cmp-i"), r2, imm2], cc, takenP, r2))
                  ? xaBeA64LeafSameValP(code, al_wrap((p - 1n)), r2, cur)
                  : null
              )
              : null
          ),
          () => (
            al_truthy(xaBeA64LeafNoWriteIn(code, al_wrap((q + 1n)), p, cur))
              ? xaBeA64LeafNzAtP(code, q, cc1, true, cur, al_wrap((fuel - 1n)))
              : null
          )
        );
      } else {
        return null;
      }
    } else {
      const tr = xaBeA64LeafCmpReg(ti);
      return (
        al_truthy(tr)
          ? (
            al_truthy(xaBeA64LeafNoWriteIn(code, al_wrap((q + 1n)), p, tr))
              ? (
                al_truthy(xaBeA64LeafNzBcondP(ti, cc, takenP, tr))
                  ? xaBeA64LeafSameValP(code, al_wrap((p - 1n)), tr, cur)
                  : null
              )
              : null
          )
          : null
      );
    }
  }
}

/**
 * True when AArch64 `test-ins` feeding `bcond cc` (taken when `taken-p`, else fallthrough) proves 64-bit `cur != 0`:
 * `cmp-i`/`cmp-i12`/`cmp-r cur xzr`, `cmn-i`/`cmn-i12` (comparing against negative immediate), or `cmp-r xzr cur`.
 */
export function xaBeA64LeafNzBcondP(testIns: unknown, cc: unknown, takenP: unknown, cur: unknown): unknown {
  if ((testIns === null)) {
    return null;
  } else {
    const ecc = (al_truthy(takenP) ? cc : xaBeA64LeafInvCc(cc));
    const op = head(testIns);
    if (((al_eq(op, sym("cmp-i")) &&
        al_equal(nth(1n, testIns), cur) &&
        numberp(nth(2n, testIns)) &&
        (nth(2n, testIns) >= 0n) &&
        (nth(2n, testIns) <= 4095n)) ||
      (al_eq(op, sym("cmp-i12")) &&
        al_equal(nth(1n, testIns), cur) &&
        numberp(nth(2n, testIns)) &&
        (nth(2n, testIns) >= 1n) &&
        (nth(2n, testIns) <= 4095n)) ||
      (al_eq(op, sym("cmp-r")) && al_equal(nth(1n, testIns), cur) && al_equal(nth(2n, testIns), 31n)))) {
      const c = (al_eq(op, sym("cmp-r")) ? 0n : (al_eq(op, sym("cmp-i12")) ? al_wrap((nth(2n, testIns) * 4096n)) : nth(2n, testIns)));
      if (al_equal(ecc, "ne")) {
        return al_bool((c === 0n));
      } else if ((al_equal(ecc, "gt") || al_equal(ecc, "hi"))) {
        return al_bool((c >= 0n));
      } else if ((al_equal(ecc, "ge") || al_equal(ecc, "hs") || al_equal(ecc, "cs"))) {
        return al_bool((c >= 1n));
      } else if (al_equal(ecc, "lt")) {
        return al_bool((c === 0n));
      } else {
        return null;
      }
    } else if ((al_truthy(xaBeX64LeafInP(op, [sym("cmn-i"), sym("cmn-i12")])) &&
      al_equal(nth(1n, testIns), cur) &&
      numberp(nth(2n, testIns)) &&
      (nth(2n, testIns) >= 1n) &&
      (nth(2n, testIns) <= 4095n))) {
      return (al_equal(ecc, "le") || al_equal(ecc, "lt"));
    } else if ((al_eq(op, sym("cmp-r")) && al_equal(nth(1n, testIns), 31n) && al_equal(nth(2n, testIns), cur))) {
      return xaBeX64LeafInP(ecc, ["ne", "gt", "lt", "lo", "cc"]);
    } else {
      return null;
    }
  }
}

/**
 * W1/W2 backward walk for the divisor of ONE AArch64 MIR division under that division's own witness w (Section 3.4
 * (a)/(d); Sol R2-H1). W1 `('w1 . u)`: every path must reach a materialization whose exact 64-bit word is u (a
 * `movz`/`movn` + `movk` chain or an `orr` bitmask with xzr; copy links only), never a zero test. W2: every path must
 * reach a zero or ordered nonzero test whose nonzero edge leads to the division (`cbz`/`cbnz`, `tbz`/`tbnz` bit 63,
 * or reaching `cmp-i`/`cmn-i`/`cmp-r xzr`/`ccmp-i` chain + `bcond`, with straight-line copy alias), never a constant.
 * True when AArch64 instruction ins writes private frame slot `[x29 + off]` (or an unknown x29/sp store).
 */
export function xaBeA64LeafSlotWrittenP(ins: unknown, off: unknown): unknown {
  const op = head(ins);
  return (
    al_truthy(xaBeX64LeafInP(
      op,
      [
        sym("stur-x"),
        sym("stur-w"),
        sym("stur-h"),
        sym("stur-b"),
        sym("stur-d"),
        sym("stur-s"),
        sym("str-x"),
        sym("str-w"),
        sym("str-h"),
        sym("str-b"),
        sym("str-d"),
        sym("str-s"),
        sym("stp-off")
      ]
    ))
      ? (
        (
          al_equal(nth(2n, ins), 29n) &&
          (
            numberp(nth(3n, ins)) &&
            (al_bool((nth(3n, ins) < al_wrap((off + 8n)))) && al_bool((off < al_wrap((nth(3n, ins) + 8n)))))
          )
        ) ||
        al_bool((!(al_truthy(xaBeX64LeafInP(op, [sym("stur-x"), sym("stur-d")])))))
      )
      : null
  );
}

export function xaBeA64LeafWwalk(code: unknown, preds: unknown, p: unknown, cur: unknown, sarP: unknown, w: unknown, zin: unknown, seen: unknown, fuel: unknown): unknown {
  if (((p < 0n) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = al_vec_ref(code, p);
    const op = head(ins);
    if (al_eq(op, sym("lbl"))) {
      const l = nth(1n, ins);
      const prev = (seen.has(l) ? (seen.get(l) ?? null) : null);
      const st = cons(cur, sarP);
      if (al_truthy(member(st, prev))) {
        return true;
      } else if (((p === 0n) || ((!preds.has(l)) && (xaBeLeafMirFallPred(code, p, "aarch64") < 0n)))) {
        return null;
      } else {
        return xaBeA64LeafWpreds(code, preds, (preds.has(l) ? (preds.get(l) ?? null) : null), xaBeLeafMirFallPred(code, p, "aarch64"), cur, sarP, w, zin, mapPut(seen, l, cons(st, prev)), al_wrap((fuel - 1n)));
      }
    } else if ((cur < 0n)) {
      if ((al_eq(op, sym("stur-x")) &&
        al_equal(nth(2n, ins), 29n) &&
        al_equal(nth(3n, ins), cur) &&
        al_truthy(xaBeA64LeafGprP(nth(1n, ins))))) {
        return xaBeA64LeafWwalk(code, preds, al_wrap((p - 1n)), nth(1n, ins), sarP, w, zin, seen, al_wrap((fuel - 1n)));
      } else if (al_truthy(xaBeA64LeafSlotWrittenP(ins, cur))) {
        return null;
      } else {
        return xaBeA64LeafWwalk(code, preds, al_wrap((p - 1n)), cur, sarP, w, zin, seen, al_wrap((fuel - 1n)));
      }
    } else if ((al_truthy(xaBeLeafW2P(w)) &&
      al_eq(op, sym("cbz")) &&
      al_truthy(xaBeA64LeafSameValP(code, al_wrap((p - 1n)), nth(1n, ins), cur)))) {
      return true;
    } else if ((al_truthy(xaBeLeafW2P(w)) &&
      al_eq(op, sym("tbz")) &&
      al_equal(nth(2n, ins), 63n) &&
      al_truthy(xaBeA64LeafSameValP(code, al_wrap((p - 1n)), nth(1n, ins), cur)))) {
      return true;
    } else if ((al_truthy(xaBeLeafW2P(w)) &&
      al_eq(op, sym("bcond")) &&
      al_truthy(xaBeA64LeafNzAtP(code, p, nth(1n, ins), null, cur, 8n)))) {
      return true;
    } else if ((al_eq(op, sym("cbnz")) && al_equal(nth(1n, ins), cur))) {
      return null;
    } else if ((!(al_truthy(xaBeA64LeafWritesP(ins, cur))))) {
      return xaBeA64LeafWwalk(code, preds, al_wrap((p - 1n)), cur, sarP, w, zin, seen, al_wrap((fuel - 1n)));
    } else if ((al_eq(op, sym("mov-rr")) && al_truthy(xaBeA64LeafGprP(nth(2n, ins))))) {
      return xaBeA64LeafWwalk(code, preds, al_wrap((p - 1n)), nth(2n, ins), sarP, w, zin, seen, al_wrap((fuel - 1n)));
    } else if ((al_eq(op, sym("ldur-x")) &&
      al_equal(nth(2n, ins), 29n) &&
      numberp(nth(3n, ins)) &&
      (nth(3n, ins) < 0n))) {
      return xaBeA64LeafWwalk(code, preds, al_wrap((p - 1n)), nth(3n, ins), sarP, w, zin, seen, al_wrap((fuel - 1n)));
    } else if ((al_eq(op, sym("sbfm")) &&
      al_equal(nth(3n, ins), 3n) &&
      al_equal(nth(4n, ins), 63n) &&
      (!al_truthy(sarP)) &&
      al_truthy(xaBeLeafSarOkP(w)) &&
      al_truthy(xaBeA64LeafGprP(nth(2n, ins))) &&
      al_truthy(xaBeA64LeafZwalk(code, preds, al_wrap((p - 1n)), nth(2n, ins), zin, new Map(), 256n)))) {
      return xaBeA64LeafWwalk(code, preds, al_wrap((p - 1n)), nth(2n, ins), true, w, zin, seen, al_wrap((fuel - 1n)));
    } else if (al_truthy(sarP)) {
      return null;
    } else if (al_truthy(xaBeX64LeafInP(op, [sym("movz"), sym("movn"), sym("movk"), sym("orr-bm"), sym("orr-bm0")]))) {
      return xaBeLeafW1WordOkP(xaBeA64LeafImmWord(code, p, cur, null), w);
    } else {
      return null;
    }
  }
}

/**
 * Every predecessor of a label must reach a witness: under W2 a `cbnz cur`, `tbnz cur #63`, or reaching nonzero
 * `bcond` / `ccmp-i` chain edge is one; a `cbz cur` or zero-test `b.eq` edge into the label is rejected; other
 * branches (and, under W1, every zero-test edge) and the fallthrough continue the walk.
 */
export function xaBeA64LeafWpreds(code: unknown, preds: unknown, js: unknown, fp: unknown, cur: unknown, sarP: unknown, w: unknown, zin: unknown, seen: unknown, fuel: unknown): unknown {
  if ((js === null)) {
    if ((fp >= 0n)) {
      return xaBeA64LeafWwalk(code, preds, fp, cur, sarP, w, zin, seen, fuel);
    } else {
      return true;
    }
  } else {
    const j = head(js);
    const b = al_vec_ref(code, j);
    const rf = (((cur >= 0n) && al_eq(head(b), sym("bcond"))) ? xaBeA64LeafReachNzcvAny(code, j) : null);
    const ti = (al_truthy(rf) ? tail(rf) : null);
    return (
      al_truthy((((cur >= 0n) &&
        al_truthy(xaBeLeafW2P(w)) &&
        al_eq(head(b), sym("cbnz")) &&
        al_truthy(xaBeA64LeafSameValP(code, al_wrap((j - 1n)), nth(1n, b), cur))) ? true : (((cur >= 0n) &&
        al_truthy(xaBeLeafW2P(w)) &&
        al_eq(head(b), sym("tbnz")) &&
        al_equal(nth(2n, b), 63n) &&
        al_truthy(xaBeA64LeafSameValP(code, al_wrap((j - 1n)), nth(1n, b), cur))) ? true : (((cur >= 0n) &&
        al_truthy(xaBeLeafW2P(w)) &&
        al_eq(head(b), sym("bcond")) &&
        al_truthy(xaBeA64LeafNzAtP(code, j, nth(1n, b), true, cur, 8n))) ? true : (((cur >= 0n) && al_eq(head(b), sym("cbz")) && al_equal(nth(1n, b), cur)) ? null : (((cur >= 0n) &&
        al_eq(head(b), sym("bcond")) &&
        al_equal(nth(1n, b), "eq") &&
        ((ti === null) ||
          al_eq(head(ti), sym("ccmp-i")) ||
          al_equal(ti, [sym("cmp-i"), cur, 0n]) ||
          al_equal(ti, [sym("cmp-r"), cur, 31n]) ||
          al_equal(ti, [sym("cmp-r"), 31n, cur]))) ? null : xaBeA64LeafWwalk(code, preds, al_wrap((j - 1n)), cur, sarP, w, zin, seen, fuel)))))))
        ? xaBeA64LeafWpreds(code, preds, tail(js), fp, cur, sarP, w, zin, seen, fuel)
        : null
    );
  }
}

/**
 * MIR low3-zero proof for the AArch64 `asr #3` link (Sol R2-H1): true when GPR r holds a word whose low 3 bits are zero
 * just after index p on EVERY path. Seeds: the clone entry (index 0, never a branch target) holds a tagged word in exactly
 * the entry registers zin (packed by `lsl #3`), `lsl #sh` (`ubfm d, s, (imms + 1) mod 64, imms`) with sh = 63 - imms >= 3,
 * and a materialized word divisible by 8. Transfers: `mov-rr`, `lsl` by a smaller count, `neg`, `and` with a Z operand or a
 * bitmask divisible by 8, `add`/`sub` of an immediate divisible by 8 (any `add-i12`/`sub-i12`), `add`/`sub`/`orr`/`eor` of Z
 * operands (a shifted second operand counts as Z for a shift >= 3), `mul` with a Z factor. Anything else fails closed.
 */
export function xaBeA64LeafZwalk(code: unknown, preds: unknown, p: unknown, r: unknown, zin: unknown, seen: unknown, fuel: unknown): unknown {
  if (((p < 0n) || (fuel <= 0n) || (!al_truthy(xaBeA64LeafGprP(r))))) {
    return null;
  } else {
    const ins = al_vec_ref(code, p);
    const op = head(ins);
    if (al_eq(op, sym("lbl"))) {
      const l = nth(1n, ins);
      const prev = (seen.has(l) ? (seen.get(l) ?? null) : null);
      const fp = xaBeLeafMirFallPred(code, p, "aarch64");
      if (al_truthy(member(r, prev))) {
        return true;
      } else if ((p === 0n)) {
        return ((!preds.has(l)) ? xaBeX64LeafInP(r, zin) : null);
      } else if (((!preds.has(l)) && (fp < 0n))) {
        return null;
      } else {
        return xaBeA64LeafZpreds(code, preds, (preds.has(l) ? (preds.get(l) ?? null) : null), fp, r, zin, mapPut(seen, l, cons(r, prev)), al_wrap((fuel - 1n)));
      }
    } else if ((!(al_truthy(xaBeA64LeafWritesP(ins, r))))) {
      return xaBeA64LeafZwalk(code, preds, al_wrap((p - 1n)), r, zin, seen, al_wrap((fuel - 1n)));
    } else if ((!(al_equal(nth(1n, ins), r)))) {
      return null;
    } else {
      return xaBeA64LeafZdef(code, preds, p, ins, op, r, zin, seen, al_wrap((fuel - 1n)), (fuel >> 1n));
    }
  }
}

export function xaBeA64LeafZpreds(code: unknown, preds: unknown, js: unknown, fp: unknown, r: unknown, zin: unknown, seen: unknown, fuel: unknown): unknown {
  if ((js === null)) {
    return ((fp < 0n) ? true : xaBeA64LeafZwalk(code, preds, fp, r, zin, seen, fuel));
  } else {
    return (
      al_truthy(xaBeA64LeafZwalk(code, preds, head(js), r, zin, seen, fuel))
        ? xaBeA64LeafZpreds(code, preds, tail(js), fp, r, zin, seen, fuel)
        : null
    );
  }
}

/**
 * Low3-zero transfer of the AArch64 instruction ins at index p writing r (its destination); a binary operation splits
 * the fuel h between its two operand walks.
 */
export function xaBeA64LeafZdef(code: unknown, preds: unknown, p: unknown, ins: unknown, op: unknown, r: unknown, zin: unknown, seen: unknown, f1: unknown, h: unknown): unknown {
  const a = nth(2n, ins);
  const b = nth(3n, ins);
  const q = al_wrap((p - 1n));
  if (al_eq(op, sym("mov-rr"))) {
    return xaBeA64LeafZwalk(code, preds, q, a, zin, seen, f1);
  } else if (al_truthy(xaBeX64LeafInP(op, [sym("movz"), sym("movn"), sym("movk"), sym("orr-bm"), sym("orr-bm0")]))) {
    const v = xaBeA64LeafImmWord(code, p, r, null);
    return (numberp(v) && al_bool((al_mod(v, 8n) === 0n)));
  } else if (al_eq(op, sym("ubfm"))) {
    return (
      numberp(b)
        ? (
          numberp(nth(4n, ins))
            ? (
              (b === (al_wrap((nth(4n, ins) + 1n)) & 63n))
                ? (
                  (al_wrap((63n - nth(4n, ins))) >= 3n)
                    ? true
                    : xaBeA64LeafZwalk(code, preds, q, a, zin, seen, f1)
                )
                : null
            )
            : null
        )
        : null
    );
  } else if (al_eq(op, sym("neg-r"))) {
    return xaBeA64LeafZwalk(code, preds, q, a, zin, seen, f1);
  } else if (al_truthy(xaBeX64LeafInP(op, [sym("and-bm"), sym("and-bm0")]))) {
    const v = xaBeA64LeafBmWord((al_eq(op, sym("and-bm")) ? 1n : 0n), b, nth(4n, ins));
    return (
      (numberp(v) && (al_mod(v, 8n) === 0n))
        ? true
        : xaBeA64LeafZwalk(code, preds, q, a, zin, seen, f1)
    );
  } else if (al_truthy(xaBeX64LeafInP(op, [sym("add-i"), sym("sub-i")]))) {
    return (
      numberp(b)
        ? ((al_mod(b, 8n) === 0n) ? xaBeA64LeafZwalk(code, preds, q, a, zin, seen, f1) : null)
        : null
    );
  } else if (al_truthy(xaBeX64LeafInP(op, [sym("add-i12"), sym("sub-i12")]))) {
    return xaBeA64LeafZwalk(code, preds, q, a, zin, seen, f1);
  } else if (al_truthy(xaBeX64LeafInP(op, [sym("and-r"), sym("mul")]))) {
    return al_or(
      xaBeA64LeafZwalk(code, preds, q, a, zin, seen, h),
      () => xaBeA64LeafZwalk(code, preds, q, b, zin, seen, h)
    );
  } else if (al_truthy(xaBeX64LeafInP(op, [sym("add-r"), sym("sub-r"), sym("orr-r"), sym("eor-r")]))) {
    return (
      al_truthy(xaBeA64LeafZwalk(code, preds, q, a, zin, seen, h))
        ? xaBeA64LeafZwalk(code, preds, q, b, zin, seen, h)
        : null
    );
  } else if (al_eq(op, sym("csel"))) {
    return (
      al_truthy((al_equal(a, 31n) ? true : xaBeA64LeafZwalk(code, preds, q, a, zin, seen, h)))
        ? (al_equal(b, 31n) ? true : xaBeA64LeafZwalk(code, preds, q, b, zin, seen, h))
        : null
    );
  } else if (al_truthy(xaBeX64LeafInP(op, [sym("add-r-lsl"), sym("sub-r-lsl"), sym("orr-r-lsl"), sym("eor-r-lsl")]))) {
    return (
      numberp(nth(4n, ins))
        ? (
          al_truthy(xaBeA64LeafZwalk(code, preds, q, a, zin, seen, h))
            ? ((nth(4n, ins) >= 3n) ? true : xaBeA64LeafZwalk(code, preds, q, b, zin, seen, h))
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/**
 * Operand binding (Section 3.4 (a); Sol R2-H1): true when register r holds, just after index p on EVERY path, the value
 * of the AIR operand location loc recorded in the division's identity tag: `(imm . u)` a materialization of the exact
 * word u reached through `mov-rr` copies; `(gpr . g)` a `mov-rr` copy chain that reads g, or copies its value into g, at a
 * point after which g is never rewritten on the way to the division. Any other write of the chain, a revisited label, or
 * the entry fails.
 */
export function xaBeA64LeafBindP(code: unknown, preds: unknown, p: unknown, r: unknown, loc: unknown): unknown {
  return (
    pairp(loc)
      ? (
        al_truthy(xaBeX64LeafInP(head(loc), [sym("imm"), sym("gpr")]))
          ? (
            numberp(tail(loc))
              ? (
                al_truthy(xaBeA64LeafGprP(r))
                  ? xaBeA64LeafBwalk(code, preds, p, r, loc, null, new Map(), 512n)
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

export function xaBeA64LeafBwalk(code: unknown, preds: unknown, p: unknown, cur: unknown, loc: unknown, dirty: unknown, seen: unknown, fuel: unknown): unknown {
  if ((al_eq(head(loc), sym("gpr")) && al_equal(cur, tail(loc)) && (!al_truthy(dirty)))) {
    return true;
  } else if (((p < 0n) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = al_vec_ref(code, p);
    const op = head(ins);
    if (al_eq(op, sym("lbl"))) {
      const l = nth(1n, ins);
      const fp = xaBeLeafMirFallPred(code, p, "aarch64");
      if ((seen.has(l) || (p === 0n) || ((!preds.has(l)) && (fp < 0n)))) {
        return null;
      } else {
        return xaBeA64LeafBpreds(code, preds, (preds.has(l) ? (preds.get(l) ?? null) : null), fp, cur, loc, dirty, mapPut(seen, l, true), al_wrap((fuel - 1n)));
      }
    } else if (((!al_truthy(dirty)) &&
      al_eq(head(loc), sym("gpr")) &&
      al_equal(ins, [sym("mov-rr"), tail(loc), cur]))) {
      return true;
    } else if ((!(al_truthy(xaBeA64LeafWritesP(ins, cur))))) {
      return xaBeA64LeafBwalk(code, preds, al_wrap((p - 1n)), cur, loc, (
        al_truthy(dirty)
          ? dirty
          : (al_eq(head(loc), sym("gpr")) ? xaBeA64LeafWritesP(ins, tail(loc)) : null)
      ), seen, al_wrap((fuel - 1n)));
    } else if ((al_eq(op, sym("mov-rr")) && al_truthy(xaBeA64LeafGprP(nth(2n, ins))))) {
      return xaBeA64LeafBwalk(code, preds, al_wrap((p - 1n)), nth(2n, ins), loc, dirty, seen, al_wrap((fuel - 1n)));
    } else if ((al_eq(head(loc), sym("imm")) &&
      al_truthy(xaBeX64LeafInP(op, [sym("movz"), sym("movn"), sym("movk"), sym("orr-bm"), sym("orr-bm0")])))) {
      const v = xaBeA64LeafImmWord(code, p, cur, null);
      return (numberp(v) && al_bool((v === tail(loc))));
    } else {
      return null;
    }
  }
}

export function xaBeA64LeafBpreds(code: unknown, preds: unknown, js: unknown, fp: unknown, cur: unknown, loc: unknown, dirty: unknown, seen: unknown, fuel: unknown): unknown {
  if ((js === null)) {
    return ((fp < 0n) ? true : xaBeA64LeafBwalk(code, preds, fp, cur, loc, dirty, seen, fuel));
  } else {
    return (
      al_truthy(xaBeA64LeafBwalk(code, preds, head(js), cur, loc, dirty, seen, fuel))
        ? xaBeA64LeafBpreds(code, preds, tail(js), fp, cur, loc, dirty, seen, fuel)
        : null
    );
  }
}

/**
 * Check every sdiv/udiv of the swept AArch64 clone (Sol R2-H1) against the validator's per-division witness table wits
 * (`(name kind . val)` records), with zin the tagged entry registers: every division must carry the identity tag
 * `(xa-div name aloc bloc)` and name a distinct AIR division whose own record is W1 or W2 (never `'none`); its dividend
 * and divisor registers must be bound to that division's AIR operand locations; and the divisor must satisfy exactly
 * that witness. `udiv32` and `bl rt_div_zero` never pass the allowlist.
 */
export function xaBeA64LeafDivOkP(body: unknown, wits: unknown, zin: unknown): unknown {
  const code = xaAirListToVec(body);
  return xaBeA64LeafDivScan(code, xaBeLeafMirPreds(code, 0n, "aarch64", new Map()), 0n, wits, zin, new Map());
}

export function xaBeA64LeafDivScan(code: unknown, preds: unknown, i: unknown, wits: unknown, zin: unknown, done: unknown): unknown {
  if ((i >= al_len(code))) {
    return true;
  } else {
    const ins = al_vec_ref(code, i);
    if (al_eq(head(ins), sym("udiv32"))) {
      return null;
    } else if (al_truthy(xaBeX64LeafInP(head(ins), [sym("sdiv"), sym("udiv")]))) {
      const tag = ((xaListLen(ins) === 5n) ? nth(4n, ins) : null);
      const nm = (al_truthy(xaBeLeafDivTagP(tag)) ? nth(1n, tag) : null);
      const w = ((al_truthy(nm) && (!done.has(nm))) ? xaBeLeafWitOf(wits, nm) : null);
      return (
        al_truthy(w)
          ? (
            al_truthy(xaBeA64LeafGprP(nth(2n, ins)))
              ? (
                al_truthy(xaBeA64LeafGprP(nth(3n, ins)))
                  ? (
                    al_truthy(xaBeA64LeafBindP(code, preds, al_wrap((i - 1n)), nth(2n, ins), nth(2n, tag)))
                      ? (
                        al_truthy(xaBeA64LeafBindP(code, preds, al_wrap((i - 1n)), nth(3n, ins), nth(3n, tag)))
                          ? (
                            al_truthy(xaBeA64LeafWwalk(code, preds, al_wrap((i - 1n)), nth(3n, ins), null, w, zin, new Map(), 512n))
                              ? xaBeA64LeafDivScan(code, preds, al_wrap((i + 1n)), wits, zin, mapPut(done, nm, true))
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
    } else {
      return xaBeA64LeafDivScan(code, preds, al_wrap((i + 1n)), wits, zin, done);
    }
  }
}

/** Raw-argument registers `(kind . reg)` of params on AArch64: x0..x7 and d0..d7 in classification order. */
export function xaBeA64LeafArgRegs(params: unknown, gi: unknown, fi: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return reverse(acc);
  } else if (al_equal(xaBeX64ParamFty(head(params)), "f64")) {
    return xaBeA64LeafArgRegs(tail(params), gi, al_wrap((fi + 1n)), cons(cons(sym("f"), fi), acc));
  } else {
    return xaBeA64LeafArgRegs(tail(params), al_wrap((gi + 1n)), fi, cons(cons(sym("g"), gi), acc));
  }
}

/**
 * Callee-saved pair stores (store-p) or loads via [x29, #-16*(i+1)]: `stp/ldp <cs_2i>, <cs_2i+1>`, the trailing odd
 * register paired with xzr (MIR register 31).
 */
export function xaBeA64LeafCsPairs(cs: unknown, storeP: unknown, off: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return reverse(acc);
  } else {
    const r2 = (pairp(tail(cs)) ? head(tail(cs)) : 31n);
    return xaBeA64LeafCsPairs((pairp(tail(cs)) ? tail(tail(cs)) : null), storeP, al_wrap((off - 16n)), cons(
      [
        (al_truthy(storeP) ? sym("stp-off") : sym("ldp-off")),
        head(cs),
        r2,
        29n,
        al_div(al_wrap((off - 16n)), 8n)
      ],
      acc
    ));
  }
}

/** Raw-argument slot stores (`stur-x`/`stur-d`) or reloads (`ldur-x`/`ldur-d`) via [x29, #off]. */
export function xaBeA64LeafSlotMoves(saves: unknown, storeP: unknown, acc: unknown): unknown {
  if ((saves === null)) {
    return reverse(acc);
  } else {
    const s = head(saves);
    const gP = al_eq(nth(0n, s), sym("g"));
    return xaBeA64LeafSlotMoves(tail(saves), storeP, cons(
      [
        ((al_truthy(storeP) && al_truthy(gP)) ? sym("stur-x") : (al_truthy(storeP) ? sym("stur-d") : (al_truthy(gP) ? sym("ldur-x") : sym("ldur-d")))),
        nth(1n, s),
        29n,
        nth(2n, s)
      ],
      acc
    ));
  }
}

/**
 * Framed prologue: allocate first when N > 0 (omit redundant `sub sp, sp, #0`), then save every callee-saved pair
 * and the Tier-2 raw arguments above the new sp.
 */
export function xaBeA64LeafPrologue(d: unknown): unknown {
  const n = xaBeLeafDescN(d);
  return xaAppendFast(
    (
      (n > 0n)
        ? [[sym("stp-pre"), 29n, 30n, 31n, -2n], [sym("mov-rr"), 29n, 31n], [sym("sub-i"), 31n, 31n, n]]
        : [[sym("stp-pre"), 29n, 30n, 31n, -2n], [sym("mov-rr"), 29n, 31n]]
    ),
    xaAppendFast(
      xaBeA64LeafCsPairs(xaBeLeafDescCs(d), true, 0n, null),
      (al_truthy(xaBeLeafDescRawP(d)) ? xaBeA64LeafSlotMoves(xaBeLeafDescSaves(d), true, null) : null)
    )
  );
}

/** Framed epilogue ending in tail: `ldp <cs>` pairs, `mov sp, x29; ldp x29, x30, [sp], #16; tail`. */
export function xaBeA64LeafEpilogue(d: unknown, tail_2: unknown): unknown {
  return xaAppendFast(
    xaBeA64LeafCsPairs(xaBeLeafDescCs(d), null, 0n, null),
    [[sym("mov-rr"), 31n, 29n], [sym("ldp-post"), 29n, 30n, 31n, 2n], tail_2]
  );
}

/** Tier-2 bailout stub: restore the raw arguments (all above sp), the epilogue, `b xa_lf_slow_<c-sym>`. */
export function xaBeA64LeafBailStub(d: unknown, cSym: unknown): unknown {
  return cons(
    [sym("lbl"), xaBeLeafBailLbl(cSym)],
    xaAppendFast(
      xaBeA64LeafSlotMoves(xaBeLeafDescSaves(d), null, null),
      xaBeA64LeafEpilogue(d, [sym("b"), xaBeLeafSlowLbl(cSym)])
    )
  );
}

/** Replace every `ret` of a framed clone body with the epilogue. */
export function xaBeA64LeafFrameRets(body: unknown, d: unknown, acc: unknown): unknown {
  if ((body === null)) {
    return reverse(acc);
  } else if ((al_truthy(xaBeLeafDescFramedP(d)) && al_equal(head(body), [sym("ret")]))) {
    return xaBeA64LeafFrameRets(tail(body), d, xaRevPrepend(xaBeA64LeafEpilogue(d, [sym("ret")]), acc));
  } else {
    return xaBeA64LeafFrameRets(tail(body), d, cons(head(body), acc));
  }
}

/** The complete `xa_lf_fast_<c-sym>` body (label, prologue, raw-entry packing, clone, Tier-2 stub). */
export function xaBeA64LeafFastBody(cSym: unknown, body: unknown, d: unknown, tier: unknown, pack: unknown): unknown {
  return cons(
    [sym("lbl"), xaBeLeafFastLbl(cSym)],
    xaAppendFast(
      (al_truthy(xaBeLeafDescFramedP(d)) ? xaBeA64LeafPrologue(d) : null),
      xaAppendFast(
        pack,
        xaAppendFast(
          xaBeA64LeafFrameRets(body, d, null),
          ((tier === 2n) ? xaBeA64LeafBailStub(d, cSym) : null)
        )
      )
    )
  );
}

/**
 * Final-stream structural check: exact prologue; every `ret` / `b xa_lf_slow_<c-sym>` right after the exact
 * epilogue; bailout label defined iff Tier 2; branches resolve; every restore reads above sp (all [x29, #-off]).
 */
export function xaBeA64LeafFinalOkP(fast: unknown, d: unknown, tier: unknown, cSym: unknown): unknown {
  const code = xaAirListToVec(fast);
  const lbls = xaBeLeafMirLabels(code, 0n, sym("lbl"), new Map());
  const slow = xaBeLeafSlowLbl(cSym);
  const epiN = al_wrap(((al_wrap((xaListLen(xaBeLeafDescCs(d)) + 1n)) >> 1n) + 2n));
  return (
    al_equal(al_vec_ref(code, 0n), [sym("lbl"), xaBeLeafFastLbl(cSym)])
      ? (
        al_truthy(xaBeLeafMirCapOkP(fast, 0n))
          ? (
            al_truthy(xaBeLeafPrefixEqP(code, 1n, (al_truthy(xaBeLeafDescFramedP(d)) ? xaBeA64LeafPrologue(d) : null)))
              ? (
                al_truthy((
                  (tier === 2n)
                    ? al_bool(lbls.has(xaBeLeafBailLbl(cSym)))
                    : al_bool((!lbls.has(xaBeLeafBailLbl(cSym))))
                ))
                  ? xaBeA64LeafFinalScan(code, 0n, lbls, d, epiN, slow)
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

export function xaBeA64LeafFinalScan(code: unknown, i: unknown, lbls: unknown, d: unknown, epiN: unknown, slow: unknown): unknown {
  if ((i >= al_len(code))) {
    return true;
  } else {
    const ins = al_vec_ref(code, i);
    const l = xaBeLeafMirBrLbl(ins, "aarch64");
    const tailP = (al_eq(head(ins), sym("ret")) || (al_eq(head(ins), sym("b")) && al_equal(l, slow)));
    return (
      ((l === null) || lbls.has(l) || (al_equal(l, slow) && al_eq(head(ins), sym("b"))))
        ? (
          al_truthy((
            (al_truthy(xaBeLeafDescFramedP(d)) && al_truthy(tailP))
              ? ((i >= epiN) ? xaBeLeafPrefixEqP(code, al_wrap((i - epiN)), xaBeA64LeafEpilogue(d, ins)) : null)
              : al_bool((!(al_eq(head(ins), sym("b")) && al_equal(l, slow))))
          ))
            ? xaBeA64LeafFinalScan(code, al_wrap((i + 1n)), lbls, d, epiN, slow)
            : null
        )
        : null
    );
  }
}

/**
 * Wave 4A-3 `"leaf-c-abi"` entry parameter split on AArch64 driven by `xa-be-a64-classify-args`:
 * returns `(list reg-pairs stk-loads)` where each `stk-loads` item is `(list slot sz tag loc)`.
 */
export function xaBeA64LeafCabiSplit(params: unknown, clsList: unknown, tags: unknown, locMap: unknown, vmap: unknown, liveM: unknown, regPairs: unknown, stkLoads: unknown): unknown {
  if (((params === null) || (clsList === null) || (tags === null))) {
    return [reverse(regPairs), reverse(stkLoads)];
  } else {
    const p = head(params);
    const e = head(clsList);
    const tg = head(tags);
    const cls = nth(1n, e);
    const slot = nth(2n, e);
    const sz = nth(3n, e);
    const vh = xaAirRaVmapGet(vmap, xaAirVParamName(p));
    const vid = ((vh === null) ? -1n : vh);
    const loc = (((vid >= 0n) && liveM.has(vid)) ? xaBeA64RaLoc(locMap, vid) : null);
    if (al_equal(cls, "gpr")) {
      return xaBeA64LeafCabiSplit(tail(params), tail(clsList), tail(tags), locMap, vmap, liveM, (
        (loc === null)
          ? regPairs
          : cons(cons(loc, nth(slot, ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"])), regPairs)
      ), stkLoads);
    } else if (al_equal(cls, "fpr")) {
      return xaBeA64LeafCabiSplit(tail(params), tail(clsList), tail(tags), locMap, vmap, liveM, (
        (loc === null)
          ? regPairs
          : cons(cons(loc, nth(slot, ["d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"])), regPairs)
      ), stkLoads);
    } else if (al_equal(cls, "stack")) {
      return xaBeA64LeafCabiSplit(tail(params), tail(clsList), tail(tags), locMap, vmap, liveM, regPairs, ((loc === null) ? stkLoads : cons([slot, sz, tg, loc], stkLoads)));
    } else {
      throw new Error(("A64 leaf-c-abi: unexpected arg class: " + al_str(cls)));
    }
  }
}

/** Emit read-only per-tag caller-stack loads `[x29, #16 + slot]` for Wave 4A-3 `"leaf-c-abi"` (Sections 3.4, 3.8). */
export function xaBeA64LeafCabiLoadStk(stkLoads: unknown, fr: unknown, st: unknown): unknown {
  if ((stkLoads === null)) {
    return st;
  } else {
    const it = head(stkLoads);
    const slot = nth(0n, it);
    const tg = nth(2n, it);
    const xloc = xaBeA64ResolveLoc(nth(3n, it), fr);
    const disp = al_wrap((16n + slot));
    const gprP = al_eq(head(xloc), sym("gpr"));
    const fprP = al_eq(head(xloc), sym("fpr"));
    const r = (al_truthy(gprP) ? tail(xloc) : 16n);
    const st1 = (al_equal(tg, "raw-f64") ? (
      al_truthy(fprP)
        ? xaBeA64Emit([sym("ldr-d"), tail(xloc), 29n, disp], st)
        : (() => {
          const __th_1 = st;
          const __th_2 = xaBeA64Emit([sym("ldr-x"), 16n, 29n, disp], __th_1);
          return xaBeA64StoreGpr(xloc, 16n, __th_2);
        })()
    ) : (al_equal(tg, "raw-i32") ? (() => {
      const s0 = (() => {
        const __th_1 = st;
        const __th_2 = xaBeA64Emit([sym("ldrsw-x"), r, 29n, disp], __th_1);
        return xaBeA64Emit([sym("ubfm"), r, r, 61n, 60n], __th_2);
      })();
      if (al_truthy(gprP)) {
        return s0;
      } else {
        return xaBeA64StoreGpr(xloc, 16n, s0);
      }
    })() : (al_equal(tg, "raw-u32") ? (() => {
      const s0 = (() => {
        const __th_1 = st;
        const __th_2 = xaBeA64Emit([sym("ldr-w"), r, 29n, disp], __th_1);
        return xaBeA64Emit([sym("ubfm"), r, r, 61n, 60n], __th_2);
      })();
      if (al_truthy(gprP)) {
        return s0;
      } else {
        return xaBeA64StoreGpr(xloc, 16n, s0);
      }
    })() : (al_equal(tg, "raw-bool") ? (() => {
      const s0 = (() => {
        const __th_1 = st;
        const __th_2 = xaBeA64Emit([sym("ldr-b"), r, 29n, disp], __th_1);
        const __th_3 = xaBeA64Emit([sym("tst-bm"), r, 0n, 7n], __th_2);
        return xaBeA64Emit([sym("cset"), r, "ne"], __th_3);
      })();
      if (al_truthy(gprP)) {
        return s0;
      } else {
        return xaBeA64StoreGpr(xloc, 16n, s0);
      }
    })() : ((al_equal(tg, "raw-u64-mod") || al_equal(tg, "raw-ptr56")) ? (() => {
      const s0 = xaBeA64Emit([sym("ldr-x"), r, 29n, disp], st);
      if (al_truthy(gprP)) {
        return s0;
      } else {
        return xaBeA64StoreGpr(xloc, 16n, s0);
      }
    })() : (() => {
      const s0 = (() => {
        const __th_1 = st;
        const __th_2 = xaBeA64Emit([sym("ldr-x"), r, 29n, disp], __th_1);
        return xaBeA64Emit([sym("ubfm"), r, r, 61n, 60n], __th_2);
      })();
      if (al_truthy(gprP)) {
        return s0;
      } else {
        return xaBeA64StoreGpr(xloc, 16n, s0);
      }
    })())))));
    return xaBeA64LeafCabiLoadStk(tail(stkLoads), fr, st1);
  }
}

/** Emit AArch64 `"leaf-c-abi"` entry parameter copies: register parcopy first, then read-only `[x29, #16 + slot]` loads. */
export function xaBeA64EmitEntryParamsLeafCAbi(airFn: unknown, raRes: unknown, locMap: unknown, vmap: unknown, fr: unknown, target: unknown, cloSelfVids: unknown, plan: unknown, st: unknown): unknown {
  const params = xaAirFnParams(airFn);
  const liveM = xaBeA64FrLiveM(fr);
  const sp = xaBeA64LeafCabiSplit(params, al_vec_ref(plan, 1n), al_vec_ref(plan, 2n), locMap, vmap, liveM, null, null);
  const regPairs = xaAppendFast(nth(0n, sp), xaBeA64CloSelfPairs(cloSelfVids, locMap, liveM, null));
  const movs = xaBeA64ResolveParcopyFast(regPairs);
  if ((pairp(movs) && al_eq(head(movs), sym("err")))) {
    throw new Error(("A64 leaf-c-abi parcopy error: " + nth(1n, movs)));
  } else {
    const __th_1 = st;
    const __th_2 = xaBeA64EmitParcopyMovs(movs, fr, __th_1);
    return xaBeA64LeafCabiLoadStk(nth(1n, sp), fr, __th_2);
  }
}

/**
 * Build the initial AArch64 caller-stack descriptor `(disp tag sz home)` from exact RA locations
 * (`'dead`, `(gpr . id)`, `(fpr . id)`, or `(mem . ra-off)`; never erased to `'reg`).
 */
export function xaBeA64LeafParamHomes(airFn: unknown, plan: unknown, locMap: unknown, vmap: unknown, fr: unknown): unknown {
  return xaBeA64LeafParamHomesLoop(xaAirFnParams(airFn), al_vec_ref(plan, 1n), al_vec_ref(plan, 2n), locMap, vmap, xaBeA64FrLiveM(fr), fr, null);
}

export function xaBeA64LeafParamHomesLoop(params: unknown, clsList: unknown, tags: unknown, locMap: unknown, vmap: unknown, liveM: unknown, fr: unknown, acc: unknown): unknown {
  if (((params === null) || (clsList === null) || (tags === null))) {
    return reverse(acc);
  } else {
    const e = head(clsList);
    const tg = head(tags);
    if ((!(al_equal(nth(1n, e), "stack")))) {
      return xaBeA64LeafParamHomesLoop(tail(params), tail(clsList), tail(tags), locMap, vmap, liveM, fr, acc);
    } else {
      const vh = xaAirRaVmapGet(vmap, xaAirVParamName(head(params)));
      const vid = ((vh === null) ? -1n : vh);
      const loc = (((vid >= 0n) && liveM.has(vid)) ? xaBeA64RaLoc(locMap, vid) : null);
      const xloc = ((loc === null) ? null : xaBeA64ResolveLoc(loc, fr));
      const home = ((xloc === null) ? sym("dead") : (al_eq(head(xloc), sym("mem")) ? cons(sym("mem"), tail(xloc)) : (al_eq(head(xloc), sym("gpr")) ? cons(sym("gpr"), tail(xloc)) : (al_eq(head(xloc), sym("fpr")) ? cons(sym("fpr"), tail(xloc)) : sym("bad")))));
      return xaBeA64LeafParamHomesLoop(tail(params), tail(clsList), tail(tags), locMap, vmap, liveM, fr, cons([al_wrap((16n + nth(2n, e))), tg, nth(3n, e), home], acc));
    }
  }
}

/** Raw-argument register list `(kind . reg)` for AArch64 Tier-2 `arg_save`, driven by `cls-list` (skips `"stack"`). */
export function xaBeA64LeafArgRegsCls(clsList: unknown, acc: unknown): unknown {
  if ((clsList === null)) {
    return reverse(acc);
  } else {
    const e = head(clsList);
    const cls = nth(1n, e);
    const slot = nth(2n, e);
    return xaBeA64LeafArgRegsCls(tail(clsList), (al_equal(cls, "gpr") ? cons(cons(sym("g"), slot), acc) : (al_equal(cls, "fpr") ? cons(cons(sym("f"), slot), acc) : acc)));
  }
}

/** Register-passed tagged fixnum GPRs from `cls-list` and `tags` on AArch64 (skips `"fpr"` and `"stack"`). */
export function xaBeA64LeafFixRegsCls(clsList: unknown, tags: unknown, acc: unknown): unknown {
  if (((clsList === null) || (tags === null))) {
    return acc;
  } else {
    const e = head(clsList);
    const tg = head(tags);
    return xaBeA64LeafFixRegsCls(tail(clsList), tail(tags), (
      (al_equal(nth(1n, e), "gpr") &&
        al_truthy(member(tg, ["tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-i32", "raw-u32"])))
        ? cons(nth(2n, e), acc)
        : acc
    ));
  }
}

/**
 * Classifier-driven AArch64 `c-sym` entry checks (register GPRs and read-only `[sp, #slot]` stack args) onto
 * reversed `acc`, branching to `slow` before touching any C argument register or `sp`.
 */
export function xaBeA64LeafCheckCls(clsList: unknown, tags: unknown, slow: unknown, acc: unknown): unknown {
  if (((clsList === null) || (tags === null))) {
    return acc;
  } else {
    const e = head(clsList);
    const cls = nth(1n, e);
    const slot = nth(2n, e);
    const tg = head(tags);
    const a1 = (al_equal(cls, "gpr") ? (al_equal(tg, "tagged-61-signed") ? (() => {
      const __th_1 = acc;
      const __th_2 = cons([sym("sbfm"), 9n, slot, 0n, 60n], __th_1);
      const __th_3 = cons([sym("cmp-r"), slot, 9n], __th_2);
      return cons([sym("bcond"), "ne", slow], __th_3);
    })() : ((al_equal(tg, "tagged-60-unsigned") ||
      al_equal(tg, "tagged-56-ptr") ||
      al_equal(tg, "raw-ptr56")) ? (() => {
      const __th_1 = acc;
      const __th_2 = cons([sym("ubfm"), 9n, slot, (al_equal(tg, "tagged-60-unsigned") ? 60n : 56n), 63n], __th_1);
      return cons([sym("cbnz"), 9n, slow], __th_2);
    })() : acc)) : (al_equal(cls, "stack") ? (al_equal(tg, "tagged-61-signed") ? (() => {
      const __th_1 = acc;
      const __th_2 = cons([sym("ldr-x"), 9n, 31n, slot], __th_1);
      const __th_3 = cons([sym("sbfm"), 10n, 9n, 0n, 60n], __th_2);
      const __th_4 = cons([sym("cmp-r"), 9n, 10n], __th_3);
      return cons([sym("bcond"), "ne", slow], __th_4);
    })() : ((al_equal(tg, "tagged-60-unsigned") ||
      al_equal(tg, "tagged-56-ptr") ||
      al_equal(tg, "raw-ptr56")) ? (() => {
      const __th_1 = acc;
      const __th_2 = cons([sym("ldr-x"), 9n, 31n, slot], __th_1);
      const __th_3 = cons([sym("ubfm"), 9n, 9n, (al_equal(tg, "tagged-60-unsigned") ? 60n : 56n), 63n], __th_2);
      return cons([sym("cbnz"), 9n, slow], __th_3);
    })() : acc)) : acc));
    return xaBeA64LeafCheckCls(tail(clsList), tail(tags), slow, a1);
  }
}

/** Classifier-driven in-place register tagging on AArch64 (tags `"gpr"` regs in place; `"fpr"` and `"stack"` untouched). */
export function xaBeA64LeafTagCls(clsList: unknown, tags: unknown, acc: unknown): unknown {
  if (((clsList === null) || (tags === null))) {
    return acc;
  } else {
    const e = head(clsList);
    const tg = head(tags);
    const a1 = (
      (!(al_equal(nth(1n, e), "gpr")))
        ? acc
        : (() => {
          const i = nth(2n, e);
          if ((al_equal(tg, "tagged-61-signed") ||
            al_equal(tg, "tagged-60-unsigned") ||
            al_equal(tg, "tagged-56-ptr"))) {
            return cons([sym("ubfm"), i, i, 61n, 60n], acc);
          } else if ((al_equal(tg, "raw-u64-mod") || al_equal(tg, "raw-ptr56"))) {
            return acc;
          } else if (al_equal(tg, "raw-i32")) {
            const __th_1 = acc;
            const __th_2 = cons([sym("sbfm"), i, i, 0n, 31n], __th_1);
            return cons([sym("ubfm"), i, i, 61n, 60n], __th_2);
          } else if (al_equal(tg, "raw-u32")) {
            return cons([sym("ubfm"), i, i, 61n, 31n], acc);
          } else if (al_equal(tg, "raw-bool")) {
            const __th_1 = acc;
            const __th_2 = cons([sym("tst-bm"), i, 0n, 7n], __th_1);
            return cons([sym("cset"), i, "ne"], __th_2);
          } else {
            return acc;
          }
        })()
    );
    return xaBeA64LeafTagCls(tail(clsList), tail(tags), a1);
  }
}

/** Framed AArch64 RA target: x0..x15 first, then x19..x27 as allocatable scratch (the template saves the ones used). */
export function xaBeA64LeafRaTgtCs(): unknown {
  return xaAirRaMkTarget(
    "aarch64",
    null,
    null,
    [
      "x0",
      "x1",
      "x2",
      "x3",
      "x4",
      "x5",
      "x6",
      "x7",
      "x8",
      "x9",
      "x10",
      "x11",
      "x12",
      "x13",
      "x14",
      "x15",
      "x19",
      "x20",
      "x21",
      "x22",
      "x23",
      "x24",
      "x25",
      "x26",
      "x27"
    ],
    [
      "d0",
      "d1",
      "d2",
      "d3",
      "d4",
      "d5",
      "d6",
      "d7",
      "d16",
      "d17",
      "d18",
      "d19",
      "d20",
      "d21",
      "d22",
      "d23",
      "d24",
      "d25",
      "d26",
      "d27",
      "d28",
      "d29"
    ],
    null,
    ["x18", "x28", "x29", "x30", "sp", "d8", "d9", "d10", "d11", "d12", "d13", "d14", "d15"],
    ["x16", "x17"],
    16n,
    ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"],
    ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"]
  );
}

/** Compile lfn for AArch64 under the explicit clone context of c-sym with optional `"leaf-c-abi"` plan: `(cons ir homes)` or nil. */
export function xaBeA64LeafUCompilePlan(lfn: unknown, flbl: unknown, cSym: unknown, raTgt: unknown, plan: unknown): unknown {
  const fm = mapPut(new Map(), xaAirFnName(lfn), [flbl, ""]);
  const cr = xaBeA64CompileFnWithTgtSvNhr(
    xaBeLeafNojtFn(lfn, true),
    fm,
    xaBeLeafCtxDataMap(cSym, plan),
    xaCmodNew(),
    null,
    true,
    raTgt,
    new Map(),
    null
  );
  if ((al_truthy(xaAirErrP(cr)) || (!(xaCmodXcmdata(nth(1n, tail(cr))) === null)))) {
    return null;
  } else {
    const meta = nth(2n, tail(cr));
    const homes = ((pairp(meta) && (xaListLen(meta) > 4n)) ? nth(4n, meta) : null);
    return cons(nth(0n, tail(cr)), homes);
  }
}

/**
 * Clone + independent MIR checks: division witness proof FIRST (proving zero divide-by-zero), then prefix
 * classification for Tier 2 (verified non-trapping sdiv/udiv stay replayable in PRE).
 * Returns `#(body tier used-cs spill h stk-desc div-ok)` with every division identity tag stripped, or nil.
 */
export function xaBeA64LeafUCloneCheckedEx(irH: unknown, flbl: unknown, cSym: unknown, fixr: unknown, ngpr: unknown, nfpr: unknown, retTy: unknown, csP: unknown, memP: unknown, spillP: unknown, wits: unknown): unknown {
  const ir = (pairp(irH) ? head(irH) : null);
  const homes = (pairp(irH) ? tail(irH) : null);
  const r = (
    (ir === null)
      ? null
      : xaBeA64LeafCloneUEx(ir, flbl, cSym, fixr, ngpr, nfpr, retTy, csP, memP, spillP, homes)
  );
  const divOk = ((!(r === null)) ? xaBeA64LeafDivOkP(al_vec_ref(r, 0n), wits, fixr) : null);
  if ((al_truthy(divOk) &&
    (pairp(homes) ||
      (al_vec_ref(r, 1n) === 1n) ||
      al_truthy(xaBeLeafPrefixOkEx2P(
        xaAirListToVec(al_vec_ref(r, 0n)),
        "aarch64",
        xaBeLeafBailLbl(cSym),
        null,
        -256n,
        0n,
        null,
        true
      ))))) {
    return [
      xaBeLeafStripDivTags(al_vec_ref(r, 0n), null),
      al_vec_ref(r, 1n),
      al_vec_ref(r, 2n),
      al_vec_ref(r, 3n),
      al_vec_ref(r, 4n),
      homes,
      true
    ];
  } else {
    return null;
  }
}

/**
 * Unified AArch64 signature gate (Sections 3.1, 3.8): admits register-only signatures AND framed C-stack
 * signatures up to 16 total parameters via `xa-be-a64-classify-args`.
 */
export function xaBeA64LeafUSigP(ps: unknown, rt: unknown): unknown {
  return (
    al_truthy(xaBeX64LeafInP(rt, ["i64", "int", "u64", "i32", "u32", "bool", "void", "f64"]))
      ? (
        al_truthy(xaBeLeafCParamsOkP(ps))
          ? al_or(xaBeA64LeafSigOk2(ps, "i64", 0n, 0n), () => al_bool((xaListLen(ps) <= 16n)))
          : null
      )
      : null
  );
}

/** Unified AArch64 leaf of export d for target td (Linux, Android, Apple Darwin/iOS): `#(leaf-clone fast desc tier tags cls-list)` or nil. */
export function xaBeA64LeafUTryTd(d: unknown, flbl: unknown, idx: unknown, td: unknown): unknown {
  const r = xaBeA64LeafUTryTdOpt(d, flbl, idx, td, true);
  if (((head(r) === null) && al_truthy(tail(r)))) {
    return head(xaBeA64LeafUTryTdOpt(d, flbl, idx, td, null));
  } else {
    return head(r);
  }
}

/**
 * One driver attempt with the untagging passes enabled only when untag-p: `(clone-or-nil . retry-p)`, retry-p true
 * when the unified clone carries untagging steps (`xa-be-leaf-unbox-air-wits-mod-data-opt`), so any backend decline of
 * such a clone is retried without the untagging passes.
 */
export function xaBeA64LeafUTryTdOpt(d: unknown, flbl: unknown, idx: unknown, td: unknown, untagP: unknown): unknown {
  const hit = ((idx === null) ? null : (idx.get(flbl) ?? null));
  const cSym = xaFfiExpCSym(d);
  const ps = xaFfiExpParams(d);
  const rt = al_str(xaFfiExpRet(d));
  const ok = (
    pairp(hit)
      ? (
        al_truthy(xaBeA64LeafUSigP(ps, rt))
          ? al_equal(stringDowncase(al_str(xaAirFnName(head(hit)))), stringDowncase(al_str(xaFfiExpAlienFn(d))))
          : null
      )
      : null
  );
  const clsList = (al_truthy(ok) ? xaBeA64ClassifyArgs(ps, td, 0n) : null);
  const hasStkP = (al_truthy(ok) ? xaBeLeafClsHasStackP(clsList) : null);
  const u = (
    (al_truthy(ok) && ((!al_truthy(hasStkP)) || (xaListLen(ps) <= 16n)))
      ? xaBeLeafUnboxAirWitsModDataOpt(
        head(hit),
        (al_truthy(xaBeLeafFnHasCallsP(head(hit))) ? xaBeLeafIdxFnMap(idx) : null),
        ps,
        rt,
        xaBeLeafIdxModData(idx),
        untagP
      )
      : null
  );
  return cons(
    (
      (u === null)
        ? null
        : (() => {
          const lfn = nth(0n, u);
          const tags = nth(1n, u);
          const wits = nth(2n, u);
          const fplan = [sym("leaf-c-abi"), clsList, tags, ((td === null) ? xaTgtLookup("aarch64-linux") : td)];
          const plan = (al_truthy(hasStkP) ? fplan : null);
          const eps = xaBeLeafEntryParams(ps, tags);
          const fixr = (
            al_truthy(hasStkP)
              ? xaBeA64LeafFixRegsCls(clsList, tags, null)
              : xaBeA64LeafFixRegs(eps, 0n, null)
          );
          const rc = (al_truthy(hasStkP) ? xaBeLeafClsRegCounts(clsList, 0n, 0n) : xaBeLeafCountRegs(ps, 0n, 0n));
          const rty = xaBeLeafCloneRetTy(lfn);
          const memP = xaBeLeafMemOkP(lfn, tags);
          const r0 = xaBeA64LeafUCloneCheckedEx(xaBeA64LeafUCompilePlan(lfn, flbl, cSym, xaBeA64LeafRaTgt(), plan), flbl, cSym, fixr, head(rc), tail(rc), rty, null, memP, null, wits);
          const r1 = (
            (r0 === null)
              ? xaBeA64LeafUCloneCheckedEx(xaBeA64LeafUCompilePlan(lfn, flbl, cSym, xaBeA64LeafRaTgtCs(), fplan), flbl, cSym, fixr, head(rc), tail(rc), rty, true, memP, true, wits)
              : r0
          );
          const r = (
            (r1 === null)
              ? xaBeA64LeafUCloneCheckedEx(xaBeA64LeafUCompilePlan(lfn, flbl, cSym, xaBeA64LeafRaTgt(), fplan), flbl, cSym, fixr, head(rc), tail(rc), rty, null, memP, true, wits)
              : r1
          );
          if ((r === null)) {
            return null;
          } else {
            return xaBeA64LeafUAssemble(cSym, ps, r, tags, (al_truthy(hasStkP) ? clsList : null));
          }
        })()
    ),
    (pairp(u) ? nth(3n, u) : null)
  );
}

/** Build the AArch64 descriptor, remap negative spills, verify caller-stack prefix rules, and check the final stream. */
export function xaBeA64LeafUAssemble(cSym: unknown, ps: unknown, r: unknown, tags: unknown, stkCls: unknown): unknown {
  const tier = al_vec_ref(r, 1n);
  const rawP = al_bool((tier === 2n));
  const hasStkP = al_bool((!(stkCls === null)));
  const eps = xaBeLeafEntryParams(ps, tags);
  const args = (
    al_truthy(hasStkP)
      ? xaBeA64LeafArgRegsCls(stkCls, null)
      : xaBeA64LeafArgRegs(ps, 0n, 0n, null)
  );
  const cs = al_vec_ref(r, 2n);
  const spill = al_vec_ref(r, 3n);
  const h = al_vec_ref(r, 4n);
  const desc = xaBeA64LeafMkDescEx(cs, rawP, args, spill, hasStkP);
  const csBytes = al_wrap((16n * (al_wrap((xaListLen(cs) + 1n)) >> 1n)));
  const ns = xaListLen(xaBeLeafDescSaves(desc));
  const delta = al_wrap((h - al_wrap((csBytes + al_wrap((8n * ns))))));
  const body0 = al_vec_ref(r, 0n);
  const body1 = ((spill > 0n) ? xaBeA64LeafRemapSpills(body0, delta, null) : body0);
  const stkDesc = (
    al_truthy(hasStkP)
      ? xaBeLeafRemapStkDescBodyEx(
        al_vec_ref(r, 5n),
        delta,
        body0,
        "aarch64",
        16n,
        (al_truthy(rawP) ? xaBeLeafBailLbl(cSym) : null)
      )
      : null
  );
  const flo = al_wrap((0n - xaBeLeafDescN(desc)));
  const fhi = al_wrap((0n - al_wrap((csBytes + al_wrap((8n * ns))))));
  const divOk = ((al_len(r) > 6n) ? al_vec_ref(r, 6n) : null);
  const stkOk = (
    (!al_truthy(hasStkP))
      ? true
      : (
        al_truthy(xaBeLeafDescFramedP(desc))
          ? (
            al_truthy(xaBeLeafStkDescMatchesClsP(stkDesc, stkCls, tags))
              ? xaBeLeafPrefixOkEx2P(
                xaAirListToVec(body1),
                "aarch64",
                (al_truthy(rawP) ? xaBeLeafBailLbl(cSym) : null),
                stkDesc,
                flo,
                fhi,
                null,
                divOk
              )
              : null
          )
          : null
      )
  );
  const pack = ((!al_truthy(rawP)) ? null : (al_truthy(hasStkP) ? reverse(xaBeA64LeafTagCls(stkCls, tags, null)) : reverse(xaBeA64LeafTagArgs(eps, 0n, null))));
  const fast = xaBeA64LeafFastBody(cSym, body1, desc, tier, pack);
  if ((al_truthy(stkOk) &&
    al_truthy(xaBeLeafDescOkP(desc, tier)) &&
    al_truthy(xaBeA64LeafFinalOkP(fast, desc, tier, cSym)) &&
    (al_wrap((0n - xaBeLeafDescN(desc))) >= -256n))) {
    return [sym("leaf-clone"), fast, desc, tier, tags, stkCls];
  } else {
    return null;
  }
}

/**
 * Three-symbol AArch64 leaf (Section 3.6): `c-sym` (acquire loads of the lifecycle globals and the per-tag entry
 * checks branching to `xa_lf_slow_<c-sym>` before touching any argument register; Tier 1 then packs), the fast body,
 * and the general trampoline relabelled `xa_lf_slow_<c-sym>`.
 */
export function xaBeA64LeafEmitTramp3(cSym: unknown, params0: unknown, cl: unknown, general: unknown): unknown {
  const tags = al_vec_ref(cl, 4n);
  const stkCls = ((al_len(cl) > 5n) ? al_vec_ref(cl, 5n) : null);
  const params = xaBeLeafEntryParams(params0, tags);
  const slow = xaBeLeafSlowLbl(cSym);
  const guards = (() => {
    const __th_1 = [[sym("lbl"), cSym]];
    const __th_2 = cons([sym("adr-lbl"), 9n, "rt_lib_init_state"], __th_1);
    const __th_3 = cons([sym("ldar-x"), 9n, 9n], __th_2);
    const __th_4 = cons([sym("cmp-i"), 9n, 1n], __th_3);
    const __th_5 = cons([sym("bcond"), "ne", slow], __th_4);
    const __th_6 = cons([sym("adr-lbl"), 9n, "rt_lib_err_active"], __th_5);
    const __th_7 = cons([sym("ldar-x"), 9n, 9n], __th_6);
    const __th_8 = cons([sym("cbnz"), 9n, slow], __th_7);
    const __th_9 = cons([sym("adr-lbl"), 9n, "rt_lib_init_errbuf"], __th_8);
    const __th_10 = cons([sym("ldar-b"), 9n, 9n], __th_9);
    return cons([sym("cbnz"), 9n, slow], __th_10);
  })();
  const chk = (
    (!(stkCls === null))
      ? xaBeA64LeafCheckCls(stkCls, tags, slow, guards)
      : xaBeA64LeafCheckArgs(params, 0n, slow, guards)
  );
  const entry = (al_truthy(xaBeLeafDescRawP(al_vec_ref(cl, 2n))) ? chk : ((!(stkCls === null)) ? xaBeA64LeafTagCls(stkCls, tags, chk) : xaBeA64LeafTagArgs(params, 0n, chk)));
  return xaRevPrepend(entry, xaAppendFast(al_vec_ref(cl, 1n), cons([sym("lbl"), slow], tail(general))));
}

/**
 * Build the AArch64 `xa_lf_fast_<c-sym>` MIR body for a zero-copy crypto leaf (`rt-zc-sym`, `nparams` 4/6/12):
 * frameless 1-instruction tail branch for 4/6-arg hashes; canonical 96B framed stack-arg packer for 12-arg AEAD.
 */
// local
function xaBeA64LeafZcFastBody(cSym: unknown, rtZcSym: unknown, nparams: unknown): unknown {
  if ((nparams <= 6n)) {
    return [[sym("lbl"), xaBeLeafFastLbl(cSym)], [sym("b"), rtZcSym]];
  } else {
    const d = xaBeLeafMkDesc("aarch64", "aapcs64", true, null, null, 96n, null);
    return cons(
      [sym("lbl"), xaBeLeafFastLbl(cSym)],
      xaAppendFast(
        xaBeA64LeafPrologue(d),
        xaAppendFast(
          [
            [sym("stp-off"), 0n, 1n, 31n, 0n],
            [sym("stp-off"), 2n, 3n, 31n, 2n],
            [sym("stp-off"), 4n, 5n, 31n, 4n],
            [sym("stp-off"), 6n, 7n, 31n, 6n],
            [sym("ldp-off"), 9n, 10n, 29n, 2n],
            [sym("ldp-off"), 11n, 12n, 29n, 4n],
            [sym("stp-off"), 9n, 10n, 31n, 8n],
            [sym("stp-off"), 11n, 12n, 31n, 10n],
            [sym("mov-rr"), 0n, 31n],
            [sym("bl"), rtZcSym]
          ],
          xaBeA64LeafEpilogue(d, [sym("ret")])
        )
      )
    );
  }
}

/**
 * Emit the 3-symbol TC-free AArch64 leaf trampoline (Linux/Android/Apple) for a zero-copy crypto forwarder export `d`,
 * or keep `general` unchanged when `d` does not match.
 */
// local
function xaBeA64LeafZcTrampTry(d: unknown, flbl: unknown, idx: unknown, general: unknown): unknown {
  const m = xaBeLeafZcCryptoMatch(d, flbl, idx);
  if ((m === null)) {
    return general;
  } else {
    const cSym = xaFfiExpCSym(d);
    const slow = xaBeLeafSlowLbl(cSym);
    const guards = (() => {
      const __th_1 = [[sym("lbl"), cSym]];
      const __th_2 = cons([sym("adr-lbl"), 9n, "rt_lib_init_state"], __th_1);
      const __th_3 = cons([sym("ldar-x"), 9n, 9n], __th_2);
      const __th_4 = cons([sym("cmp-i"), 9n, 1n], __th_3);
      const __th_5 = cons([sym("bcond"), "ne", slow], __th_4);
      const __th_6 = cons([sym("adr-lbl"), 9n, "rt_lib_err_active"], __th_5);
      const __th_7 = cons([sym("ldar-x"), 9n, 9n], __th_6);
      const __th_8 = cons([sym("cbnz"), 9n, slow], __th_7);
      const __th_9 = cons([sym("adr-lbl"), 9n, "rt_lib_init_errbuf"], __th_8);
      const __th_10 = cons([sym("ldar-b"), 9n, 9n], __th_9);
      return cons([sym("cbnz"), 9n, slow], __th_10);
    })();
    const fast = xaBeA64LeafZcFastBody(cSym, head(m), tail(m));
    return xaRevPrepend(guards, xaAppendFast(fast, cons([sym("lbl"), slow], tail(general))));
  }
}

/** Target-aware AArch64 leaf dispatcher (Wave 4A-3: passes td to `xa-be-a64-classify-args` for Apple packed slots). */
export function xaBeA64LeafTramp3TryTd(d: unknown, flbl: unknown, idx: unknown, general: unknown, td: unknown): unknown {
  const ok = (pairp(general) && al_equal(head(general), [sym("lbl"), xaFfiExpCSym(d)]));
  const u = (
    (pairp(general) && al_equal(head(general), [sym("lbl"), xaFfiExpCSym(d)]))
      ? xaBeA64LeafUTryTd(d, flbl, idx, td)
      : null
  );
  if ((!(u === null))) {
    return xaBeA64LeafEmitTramp3(xaFfiExpCSym(d), xaFfiExpParams(d), u, general);
  } else if (al_truthy(ok)) {
    return xaBeA64LeafZcTrampTry(d, flbl, idx, general);
  } else {
    return general;
  }
}

