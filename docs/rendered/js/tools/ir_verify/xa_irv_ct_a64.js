// [Alien pure view (js) | 84 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a, b) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
const al_eq = (a, b) => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a, b) { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s) { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out = [];
  for (const ch of s) {
    const c = ch.codePointAt(0);
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i) { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v, i) { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_mod(a, b) { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** True when r is an encodable AArch64 register index in 0..31. */
/** @returns {boolean} */
function xcaRegOkP(r) {
  return (al_truthy(fixnump(r)) ? (al_bool((r >= 0n)) && al_bool((r <= 31n))) : null);
}

/** True when k is a fixnum in [lo, hi]. */
/** @param {bigint} lo @param {bigint} hi @returns {boolean} */
function xcaImmOkP(k, lo, hi) {
  return (al_truthy(fixnump(k)) ? (al_bool((k >= lo)) && al_bool((k <= hi))) : null);
}

/** Value of operand register r where 31 encodes xzr. */
/** @param {bigint} r */
function xcaRz(st, r) {
  if ((r === 31n)) {
    return xctConst(0n);
  } else {
    return xcbReg(st, r);
  }
}

/** Write register r (31 = xzr, discarded) with a value number. */
/** @param {bigint} r */
function xcaWz(st, r, av, vn) {
  if ((r === 31n)) {
    return st;
  } else {
    return xcbSetVn(st, r, av, vn);
  }
}

/** Current sp offset relative to the entry sp, or nil when untracked. */
function xcaSp(st) {
  return xctSo(xcbReg(st, 31n));
}

/** Key of vector register n. */
/** @param {bigint} n @returns {bigint} */
function xcaV(n) {
  return al_wrap((32n + n));
}

/** Abstract value of the thread control block pointer held in x28 (position 0 tracks offsets added to it). */
function xcaTcAv() {
  return xctWithPo(xctMk(null, 0n, 0n, null, null, mapPut(new Map(), "tcb", true), null), 0n);
}

/** Exact thread-control-block byte offset of base value b plus disp, or nil when b is not the TCB pointer. */
/** @param {bigint} disp */
function xcaTcOff(b, disp) {
  const rs = xctRs(b);
  if (((!(rs === null)) &&
    rs.has("tcb") &&
    (xavListLen(mapKeys(rs)) === 1n) &&
    numberp(xctPo(b)) &&
    (xctSo(b) === null))) {
    return xcbFxAdd(xctPo(b), disp);
  } else {
    return null;
  }
}

/** Canonical x86-64 condition name for an AArch64 condition after a compare (al is kept as "al"). */
/** @param {string} cc @returns {string} */
function xcaCc(cc) {
  if (al_equal(cc, "eq")) {
    return "e";
  } else if ((al_equal(cc, "cs") || al_equal(cc, "hs"))) {
    return "ae";
  } else if ((al_equal(cc, "cc") || al_equal(cc, "lo"))) {
    return "b";
  } else if (al_equal(cc, "mi")) {
    return "s";
  } else if (al_equal(cc, "pl")) {
    return "ns";
  } else if (al_equal(cc, "vs")) {
    return "o";
  } else if (al_equal(cc, "vc")) {
    return "no";
  } else if (al_equal(cc, "hi")) {
    return "a";
  } else if (al_equal(cc, "ls")) {
    return "be";
  } else if (al_equal(cc, "lt")) {
    return "l";
  } else if (al_equal(cc, "gt")) {
    return "g";
  } else {
    return cc;
  }
}

/** Decide AArch64 condition cc from the current flags source: 1 always, 0 never, -1 data dependent. */
/** @param {string} cc @returns {bigint} */
function xcaDecide(cc, src) {
  const k = xcaCc(cc);
  if ((al_equal(k, "al") || al_equal(k, "nv"))) {
    return 1n;
  } else if ((pairp(src) && al_equal(head(src), "nzcv"))) {
    return xcaNzcvDecide(cc, nth(1n, src));
  } else {
    return xcbDecide(k, src);
  }
}

/** Flags source of a logical result r (ands/tst set C = V = 0, so only Z is decided). */
function xcaLogicSrc(r) {
  if ((al_truthy(xctKnownP(r)) && (xctKo(r) === 0n))) {
    return ["zf", 1n];
  } else if ((!(xctKo(r) === 0n))) {
    return ["zf", 0n];
  } else {
    return null;
  }
}

/** Element size of a logical immediate (N, imms): 64 when N = 1, else 32/16/8/4/2 from the leading ones of imms. */
/** @param {bigint} n @param {bigint} imms @returns {bigint} */
function xcaBmEsize(n, imms) {
  if ((n === 1n)) {
    return 64n;
  } else if (((imms & 32n) === 0n)) {
    return 32n;
  } else if (((imms & 16n) === 0n)) {
    return 16n;
  } else if (((imms & 8n) === 0n)) {
    return 8n;
  } else if (((imms & 4n) === 0n)) {
    return 4n;
  } else {
    return 2n;
  }
}

/** Bit i (0..63) of the decoded logical immediate (N, immr, imms): an element of S+1 ones rotated right by R. */
/** @param {bigint} n @param {bigint} immr @param {bigint} imms @param {bigint} i @returns {boolean} */
function xcaBmBit(n, immr, imms, i) {
  const e = xcaBmEsize(n, imms);
  const m = al_wrap((e - 1n));
  const j = (i & m);
  return al_bool(((al_wrap((j + (immr & m))) & m) <= (imms & m)));
}

/** Low-16-bit pattern of the logical immediate from bit i (accumulated into acc). */
/** @param {bigint} n @param {bigint} immr @param {bigint} imms @param {bigint} i @param {bigint} acc @returns {bigint} */
function xcaBmLo(n, immr, imms, i, acc) {
  if ((i >= 16n)) {
    return acc;
  } else {
    return xcaBmLo(n, immr, imms, al_wrap((i + 1n)), (al_truthy(xcaBmBit(n, immr, imms, i)) ? (acc | al_wrap((1n << (i & 63n)))) : acc));
  }
}

/** True when any bit i..hi of the logical immediate is set. */
/** @param {bigint} n @param {bigint} immr @param {bigint} imms @param {bigint} i @param {bigint} hi @returns {boolean} */
function xcaBmAny(n, immr, imms, i, hi) {
  if ((i > hi)) {
    return null;
  } else if (al_truthy(xcaBmBit(n, immr, imms, i))) {
    return true;
  } else {
    return xcaBmAny(n, immr, imms, al_wrap((i + 1n)), hi);
  }
}

/**
 * Public abstract value of a logical immediate: exact low 16 bits, hz when bits 16..63 are clear, a fixnum when bits
 * 60..63 agree, nn when bit 63 is clear.
 */
/** @param {bigint} n @param {bigint} immr @param {bigint} imms */
function xcaBmAv(n, immr, imms) {
  const lo = xcaBmLo(n, immr, imms, 0n, 0n);
  const hz = al_bool((!(al_truthy(xcaBmAny(n, immr, imms, 16n, 63n)))));
  const top = xcaBmBit(n, immr, imms, 63n);
  const fx_2 = (
    al_truthy(hz)
      ? hz
      : (
        al_eq(top, xcaBmBit(n, immr, imms, 62n)) &&
        (al_eq(top, xcaBmBit(n, immr, imms, 61n)) && al_eq(top, xcaBmBit(n, immr, imms, 60n)))
      )
  );
  const v = xctMk(null, (lo ^ 65535n), lo, hz, fx_2, null, null);
  if ((al_truthy(hz) || (!(al_truthy(xcaBmBit(n, immr, imms, 63n)))))) {
    return xctWithNn(v);
  } else {
    return v;
  }
}

/** 2^(16*hw) for a wide-move halfword index. */
/** @param {bigint} hw @returns {bigint} */
function xcaPow16(hw) {
  if ((hw === 0n)) {
    return 1n;
  } else if ((hw === 1n)) {
    return 65536n;
  } else if ((hw === 2n)) {
    return 4294967296n;
  } else {
    return 281474976710656n;
  }
}

/**
 * movk into bits 48..63 with imm: the low 16 bits of old are kept, and imm alone fixes the sign and magnitude class, so
 * the result is a fixnum when bits 60..63 all agree (imm <= 0x0fff or imm >= 0xf000) and non-negative when bit 63
 * is clear.
 */
/** @param {bigint} imm */
function xcaMovkTop(old, imm) {
  const r = xctMk(
    xctS(old),
    xctKz(old),
    xctKo(old),
    null,
    (al_bool((imm <= 4095n)) || al_bool((imm >= 61440n))),
    null,
    null
  );
  if ((imm <= 32767n)) {
    return xctWithNn(r);
  } else {
    return r;
  }
}

/**
 * Public value of a wide constant u (any integer, read as the signed 64-bit register value it denotes): exact when
 * that value is a fixnum, else only its low 16 bits lo.
 */
/** @param {bigint} lo */
function xcaWideAv(u, lo) {
  const w = xcaWrap64(u);
  if (al_truthy(xctFixP(w))) {
    return xctConst(w);
  } else {
    return xctMk(null, (lo ^ 65535n), lo, null, null, null, null);
  }
}

/** The signed 64-bit two's-complement value of the integer u (e.g. a movn result -1 - imm * 2^(16 hw)). */
function xcaWrap64(u) {
  const m = al_mod(u, 18446744073709551616n);
  if ((m >= 9223372036854775808n)) {
    return (m - 18446744073709551616n);
  } else {
    return m;
  }
}

/**
 * Carry the pointer provenance of source a onto a partial rewrite r (movk, sbfm): a stack pointer whose offset is
 * lost becomes unattributed, and the exact offset positions are dropped (a TCB pointer then fails closed).
 */
function xcaKeepRs(r, a) {
  const rs = xctMemRs(a);
  if ((rs === null)) {
    return r;
  } else {
    return xctWithPo(xctWithRs(r, rs, null), null);
  }
}

/** movz / movn / movk rd, imm, lsl #16*hw. */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcaStepMovw(c, st, ins, idx) {
  const op = head(ins);
  const d = nth(1n, ins);
  const imm = nth(2n, ins);
  const hw = nth(3n, ins);
  if ((!((xavListLen(ins) === 4n) &&
    al_truthy(xcaRegOkP(d)) &&
    al_truthy(xcaImmOkP(imm, 0n, 65535n)) &&
    al_truthy(xcaImmOkP(hw, 0n, 3n))))) {
    return [xctViol(
      c,
      (xcbWhere(c, idx) + ": invalid AArch64 register or wide-move operand in " + al_str(op) + " (fail closed)")
    ), st, 3n, null];
  } else {
    const u = (imm * xcaPow16(hw));
    const old = xcaRz(st, d);
    const r = (al_eq(op, sym("movz")) ? xcaWideAv(u, ((hw === 0n) ? imm : 0n)) : (al_eq(op, sym("movn")) ? xcaWideAv((-1n - u), ((hw === 0n) ? (imm ^ 65535n) : 65535n)) : (((hw === 0n) && al_truthy(xctHz(old))) ? xcaKeepRs(xctConst(imm), old) : ((hw === 0n) ? xcaKeepRs(xctMk(xctS(old), (imm ^ 65535n), imm, null, null, null, null), old) : (al_truthy(xctKnownP(old)) ? xcaKeepRs(xcaWideAv((xctKo(old) + u), xctKo(old)), old) : ((hw === 3n) ? xcaKeepRs(xcaMovkTop(old, imm), old) : xcaKeepRs(xctMk(xctS(old), xctKz(old), xctKo(old), null, null, null, null), old)))))));
    return [c, xcaWz(st, d, r, xcbFresh(idx)), 0n, null];
  }
}

/**
 * Apply a constant shift kind ("lsl" / "lsr" / "asr") by k to av; a known small constant stays an exact constant. A
 * shifted stack address loses its offset, so its region set becomes unattributed (xct-mem-rs).
 */
/** @param {string} kind @param {bigint} k */
function xcaShiftAv(av, kind, k) {
  if ((k === 0n)) {
    return av;
  } else if ((al_truthy(xctKnownP(av)) && al_equal(kind, "lsl") && (al_wrap((k + 16n)) < 60n))) {
    return xctWithRs(xctConst(al_wrap((xctKo(av) << (k & 63n)))), xctMemRs(av), null);
  } else if ((al_truthy(xctKnownP(av)) && (!(al_equal(kind, "lsl"))))) {
    return xctWithRs(xctConst((xctKo(av) >> (k & 63n))), xctMemRs(av), null);
  } else if (al_equal(kind, "lsl")) {
    return xctShlK(av, k);
  } else if (al_equal(kind, "lsr")) {
    return xctWithNn(xctShrK(av, k, null));
  } else {
    return xctShrK(av, k, true);
  }
}

/** Shift kind of a shifted-register mnemonic suffix, or nil for the plain register form. */
/** @returns {unknown} */
function xcaShKind(op) {
  const s = al_str(op);
  if (al_truthy(xavStrEndsWithP(s, "-lsl"))) {
    return "lsl";
  } else if (al_truthy(xavStrEndsWithP(s, "-lsr"))) {
    return "lsr";
  } else if (al_truthy(xavStrEndsWithP(s, "-asr"))) {
    return "asr";
  } else {
    return null;
  }
}

/** Result of a two-operand integer op family (add/sub/and/bic/orr/orn/eor) on abstract values a and b. */
/** @param {string} fam */
function xcaAlu2(fam, a, b) {
  if (al_equal(fam, "add")) {
    return xctAddsub(a, b, null);
  } else if (al_equal(fam, "sub")) {
    return xctAddsub(a, b, true);
  } else if (al_equal(fam, "and")) {
    return xctAnd(a, b);
  } else if (al_equal(fam, "bic")) {
    return xctAnd(a, xctNot(b));
  } else if (al_equal(fam, "orr")) {
    return xctOr(a, b);
  } else if (al_equal(fam, "orn")) {
    return xctOr(a, xctNot(b));
  } else {
    return xctXor(a, b);
  }
}

/** Operation family of a register ALU mnemonic. */
/** @returns {string} */
function xcaAluFam(op) {
  const s = al_str(op);
  if (al_truthy(xavStrStartsWithP(s, "adds"))) {
    return "add";
  } else if (al_truthy(xavStrStartsWithP(s, "add"))) {
    return "add";
  } else if (al_truthy(xavStrStartsWithP(s, "subs"))) {
    return "sub";
  } else if (al_truthy(xavStrStartsWithP(s, "sub"))) {
    return "sub";
  } else if (al_truthy(xavStrStartsWithP(s, "and"))) {
    return "and";
  } else if (al_truthy(xavStrStartsWithP(s, "bic"))) {
    return "bic";
  } else if (al_truthy(xavStrStartsWithP(s, "orr"))) {
    return "orr";
  } else if (al_truthy(xavStrStartsWithP(s, "orn"))) {
    return "orn";
  } else {
    return "eor";
  }
}

/**
 * Register ALU forms (add/sub/adds/subs/and/bic/orr/orn/eor, shifted forms, add-ext/sub-ext, mvn, neg). x - x and
 * x ^ x are public zeros; adds/subs set the flags (subs with compare semantics).
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcaStepAlu(c, st, ins, idx) {
  const op = head(ins);
  const d = nth(1n, ins);
  const unary = (al_eq(op, sym("mvn-r")) || al_eq(op, sym("neg-r")));
  const ext = (al_eq(op, sym("add-ext")) || al_eq(op, sym("sub-ext")));
  const n = (al_truthy(unary) ? 31n : nth(2n, ins));
  const m = (al_truthy(unary) ? nth(2n, ins) : nth(3n, ins));
  const kind = xcaShKind(op);
  const ok = (
    (xavListLen(ins) === (al_truthy(unary) ? 3n : ((!(kind === null)) ? 5n : 4n)))
      ? (
        al_truthy(xcaRegOkP(d))
          ? (
            al_truthy(xcaRegOkP(n))
              ? (al_truthy(xcaRegOkP(m)) ? ((kind === null) ? true : xcaImmOkP(nth(4n, ins), 0n, 63n)) : null)
              : null
          )
          : null
      )
      : null
  );
  if ((!al_truthy(ok))) {
    return [xctViol(
      c,
      (xcbWhere(c, idx) + ": invalid AArch64 register or shift operand in " + al_str(op) + " (fail closed)")
    ), st, 3n, null];
  } else {
    const fam = (al_eq(op, sym("mvn-r")) ? "orn" : (al_eq(op, sym("neg-r")) ? "sub" : xcaAluFam(op)));
    const a = (al_truthy(ext) ? xcbReg(st, n) : xcaRz(st, n));
    const b = ((kind === null) ? xcaRz(st, m) : xcaShiftAv(xcaRz(st, m), kind, nth(4n, ins)));
    const same = (
      al_bool((kind === null)) &&
      (
        al_bool((!al_truthy(ext))) &&
        (
          al_bool((!al_truthy(unary))) &&
          (
            al_bool((n === m)) &&
            (al_bool((!(n === 31n))) && (al_equal(fam, "sub") || al_equal(fam, "eor")))
          )
        )
      )
    );
    const r = (al_truthy(same) ? xctConst(0n) : xcaAlu2(fam, a, b));
    const st1 = ((al_truthy(ext) && (d === 31n)) ? xcbSet(st, 31n, r) : xcaWz(st, d, r, xcbFresh(idx)));
    if (al_eq(op, sym("subs-r"))) {
      const va0 = (((n === 31n) || (d === n)) ? null : xcbVn(st, n));
      const needVn = (al_bool((!(n === 31n))) && (al_bool((!(d === n))) && al_bool((va0 === null))));
      const va = (al_truthy(needVn) ? ("n" + al_str(idx)) : va0);
      const st2 = (al_truthy(needVn) ? xcbSetVn(st1, n, a, va) : st1);
      return [c, xcbSetFlagsXk(
        st2,
        al_or(xctS(a), () => xctS(b)),
        xcbCmpSrc(a, b, same),
        ((va === null) ? null : cons(va, xcbBnd(b))),
        xcbSmallK(b)
      ), 0n, null];
    } else if (al_eq(op, sym("adds-r"))) {
      return [c, xcbSetFlags(st1, al_or(xctS(a), () => xctS(b)), xcbArithSrc(r)), 0n, null];
    } else {
      return [c, st1, 0n, null];
    }
  }
}

/**
 * Immediate add/sub (rn and rd 31 = sp; the flag-setting forms write xzr), with exact stack-offset tracking
 * and strict AArch64 0..4095 imm12 and 0..31 register validation before scaling or negation.
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcaStepAddi(c, st, ins, idx) {
  const op = head(ins);
  const s = al_str(op);
  const d = nth(1n, ins);
  const rn = nth(2n, ins);
  const imm = nth(3n, ins);
  if ((!((xavListLen(ins) === 4n) &&
    al_truthy(xcaRegOkP(d)) &&
    al_truthy(xcaRegOkP(rn)) &&
    al_truthy(xcaImmOkP(imm, 0n, 4095n))))) {
    return [xctViol(
      c,
      (xcbWhere(c, idx) + ": invalid register or imm12 out of AArch64 0..4095 range in " + s + " (fail closed)")
    ), st, 3n, null];
  } else {
    const fl = (
      al_eq(op, sym("adds-i")) ||
      (al_eq(op, sym("adds-i12")) || (al_eq(op, sym("subs-i")) || al_eq(op, sym("subs-i12"))))
    );
    const subP = xavStrStartsWithP(s, "sub");
    const k0 = (al_truthy(xavStrEndsWithP(s, "12")) ? al_wrap((imm * 4096n)) : imm);
    const k = (al_truthy(subP) ? al_wrap((0n - k0)) : k0);
    const a = xcbReg(st, rn);
    const b = xctConst(k0);
    const iv = (c.get("iv") ?? null);
    const nx = ((al_wrap((idx + 1n)) < al_len(iv)) ? al_at(iv, al_wrap((idx + 1n))) : null);
    const deferAl = (
      al_truthy(xavStrEndsWithP(s, "12"))
        ? (
          pairp(nx)
            ? (
              (xavListLen(nx) === 4n)
                ? (
                  al_truthy(al_or(
                    (al_truthy(subP) ? al_eq(head(nx), sym("sub-i")) : null),
                    () => (al_bool((!al_truthy(subP))) && al_eq(head(nx), sym("add-i")))
                  ))
                    ? (al_equal(nth(1n, nx), d) && al_equal(nth(2n, nx), d))
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    const [c2, alv] = ((al_truthy(fl) || (d === 31n) || al_truthy(deferAl)) ? [c, null] : xcbTryAllocaMat(c, a, k));
    if ((!(alv === null))) {
      return [c2, xcbSetVn(st, d, alv, xcbFresh(idx)), 0n, null];
    } else {
      const r = xcbSoImm(xctAddsub(a, b, subP), a, k);
      if (((!al_truthy(fl)) && (d === 31n) && (!(xctSo(a) === null)) && (xctSo(r) === null))) {
        return [xctViol(c, (xcbWhere(c, idx) + ": sp arithmetic offset overflow (fail closed)")), st, 3n, null];
      } else {
        const st1 = (al_truthy(fl) ? xcaWz(st, d, r, xcbFresh(idx)) : ((d === 31n) ? xcbSet(st, 31n, r) : xcbOffVn(xcbSetVn(st, d, r, xcbFresh(idx)), ((rn === 31n) ? null : xcbVn(st, rn)), k, idx)));
        if (al_truthy(fl)) {
          const va0 = (((rn === 31n) || (d === rn)) ? null : xcbVn(st, rn));
          const needVn = (
            al_truthy(subP)
              ? (al_bool((!(rn === 31n))) && (al_bool((!(d === rn))) && al_bool((va0 === null))))
              : null
          );
          const va = (al_truthy(needVn) ? ("n" + al_str(idx)) : va0);
          const st2 = (al_truthy(needVn) ? xcbSetVn(st1, rn, a, va) : st1);
          return [c, xcbSetFlagsXk(
            st2,
            xctS(a),
            (al_truthy(subP) ? xcbCmpSrc(a, b, null) : xcbArithSrc(r)),
            ((al_truthy(subP) && (!(va === null))) ? cons(va, xcbBnd(b)) : null),
            (al_truthy(subP) ? xcbSmallK(b) : null)
          ), 0n, null];
        } else {
          return [c, st1, 0n, null];
        }
      }
    }
  }
}

/**
 * Logical immediates (and/orr/eor with N = 1 or the replicated N = 0 forms). Rd = 31 encodes sp here, so such a
 * write replaces the stack pointer with an untracked value (fail closed on later stack accesses).
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcaStepBm(c, st, ins, idx) {
  const op = head(ins);
  const s = al_str(op);
  const d = nth(1n, ins);
  const rn = nth(2n, ins);
  const immr = nth(3n, ins);
  const imms = nth(4n, ins);
  if ((!((xavListLen(ins) === 5n) &&
    al_truthy(xcaRegOkP(d)) &&
    al_truthy(xcaRegOkP(rn)) &&
    al_truthy(xcaImmOkP(immr, 0n, 63n)) &&
    al_truthy(xcaImmOkP(imms, 0n, 63n))))) {
    return [xctViol(
      c,
      (xcbWhere(c, idx) + ": invalid AArch64 logical bitmask operand in " + s + " (fail closed)")
    ), st, 3n, null];
  } else {
    const n = (al_truthy(xavStrEndsWithP(s, "0")) ? 0n : 1n);
    const mask = xcaBmAv(n, immr, imms);
    const a = xcaRz(st, rn);
    const r = (al_truthy(xavStrStartsWithP(s, "and")) ? xctAnd(a, mask) : (al_truthy(xavStrStartsWithP(s, "orr")) ? xctOr(a, mask) : xctXor(a, mask)));
    return [c, (
      (d === 31n)
        ? xcbSet(st, 31n, xctWithRs(r, xctRs(r), null))
        : xcbSetVn(st, d, r, xcbFresh(idx))
    ), 0n, null];
  }
}

/**
 * ubfm/sbfm: lsr/asr/lsl aliases are exact shifts (with the block-local (asr (lsl x 3) 3) == x identity and
 * non-wrapping public pure-scalar source VN minting for lsl #3 UB back-propagation), ubfx and ubfiz are masks plus
 * shifts, sign extensions keep their low known bits, and other bitfields are plain data flow.
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcaStepBfm(c, st, ins, idx) {
  const sg = al_eq(head(ins), sym("sbfm"));
  const d = nth(1n, ins);
  const s = nth(2n, ins);
  const immr = nth(3n, ins);
  const imms = nth(4n, ins);
  if ((!((xavListLen(ins) === 5n) &&
    al_truthy(xcaRegOkP(d)) &&
    al_truthy(xcaRegOkP(s)) &&
    al_truthy(xcaImmOkP(immr, 0n, 63n)) &&
    al_truthy(xcaImmOkP(imms, 0n, 63n))))) {
    return [xctViol(
      c,
      (xcbWhere(c, idx) + ": invalid AArch64 bitfield operand in " + al_str(head(ins)) + " (fail closed)")
    ), st, 3n, null];
  } else {
    const a = xcaRz(st, s);
    const vn0 = ((s === 31n) ? null : xcbVn(st, s));
    const lslK = (
      ((!al_truthy(sg)) && (imms < 63n) && (al_wrap((imms + 1n)) === immr))
        ? al_wrap((64n - immr))
        : -1n
    );
    const mint = (
      (lslK === 3n)
        ? (
          (vn0 === null)
            ? (
              (!(s === 31n))
                ? (
                  (!(d === 31n))
                    ? (
                      (!(d === s))
                        ? (
                          al_truthy(xctNn(a))
                            ? (al_truthy(xctFx(a)) ? ((!al_truthy(xctS(a))) ? xctScalarP(a) : null) : null)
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
    const vn = (al_truthy(mint) ? ("s" + al_str(idx)) : vn0);
    const st0 = (al_truthy(mint) ? xcbSetVn(st, s, a, vn) : st);
    const orig = (
      (al_truthy(sg) && (imms === 63n) && (immr === 3n) && (!(vn === null)))
        ? ((al_at(st0, 3n)).get(("h" + al_str(vn))) ?? null)
        : null
    );
    const nvn = ((orig === null) ? xcbFresh(idx) : orig);
    const r = (((imms === 63n) && al_truthy(sg)) ? xctShrK(a, immr, true) : ((imms === 63n) ? xcaShiftAv(a, "lsr", immr) : ((lslK >= 0n) ? xctShlK(a, lslK) : (al_truthy(sg) ? xcaSext(a, immr, imms) : ((imms >= immr) ? xcaUbfx(xcaShiftAv(a, "lsr", immr), al_wrap((al_wrap((imms - immr)) + 1n))) : xctShlK(xcaUbfx(a, al_wrap((imms + 1n))), al_wrap((64n - immr))))))));
    const st1 = xcaWz(st0, d, r, nvn);
    return [c, (
      ((lslK === 3n) && al_truthy(xctFx(a)) && (!(vn === null)) && (!(d === 31n)))
        ? xcbSetSh3(st1, nvn, vn)
        : st1
    ), 0n, null];
  }
}

/**
 * Keep the low w bits of a (ubfx / uxtb / uxth / uxtw): non-negative, and a fixnum when w <= 60; a stack address
 * loses its offset (xct-mem-rs).
 */
/** @param {bigint} w */
function xcaUbfx(a, w) {
  const r = ((w <= 16n) ? xctAnd(a, xctConst(al_wrap((al_wrap((1n << (w & 63n))) - 1n)))) : xctMk(xctS(a), xctKz(a), xctKo(a), null, al_bool((w <= 60n)), xctMemRs(a), null));
  return xctWithNn(r);
}

/**
 * Signed bitfield extract: sxtb/sxth/sxtw (immr = 0) keep the low imms+1 known bits; the result of a field no wider
 * than 61 bits is a fixnum (a signed 61-bit field spans exactly the fixnum range).
 */
/** @param {bigint} immr @param {bigint} imms */
function xcaSext(a, immr, imms) {
  const w = al_wrap((al_wrap((imms - immr)) + 1n));
  const fx_2 = (al_bool((imms >= immr)) && al_bool((w <= 61n)));
  if ((immr === 0n)) {
    const m = ((w >= 16n) ? 65535n : al_wrap((al_wrap((1n << (w & 63n))) - 1n)));
    return xcaKeepRs(xctMk(xctS(a), (xctKz(a) & m), (xctKo(a) & m), null, fx_2, null, null), a);
  } else {
    return xcaKeepRs(xctMk(xctS(a), 0n, 0n, null, fx_2, null, null), a);
  }
}

/** Constant rotates (ror-i32 zero-extends), bit reversal, byte reversal and count-leading-zeros: data flow. */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcaStepBits(c, st, ins, idx) {
  const op = head(ins);
  const d = nth(1n, ins);
  const s = nth(2n, ins);
  const rot = (al_eq(op, sym("ror-i32")) || al_eq(op, sym("ror-i64")));
  const lim = (al_eq(op, sym("ror-i32")) ? 31n : 63n);
  if ((!(al_truthy(xcaRegOkP(d)) &&
    al_truthy(xcaRegOkP(s)) &&
    al_truthy((
      al_truthy(rot)
        ? ((xavListLen(ins) === 4n) ? xcaImmOkP(nth(3n, ins), 0n, lim) : null)
        : al_bool((xavListLen(ins) === 3n))
    ))))) {
    return [xctViol(
      c,
      (xcbWhere(c, idx) + ": invalid AArch64 register or rotate operand in " + al_str(op) + " (fail closed)")
    ), st, 3n, null];
  } else {
    const a = xcaRz(st, s);
    const r = (al_eq(op, sym("clz")) ? xctMk(xctS(a), 65408n, 0n, true, true, null, null) : ((al_eq(op, sym("ror-i32")) || al_eq(op, sym("rev32"))) ? xctZext(xctData([a]), 32n) : xctData([a])));
    return [c, xcaWz(st, d, r, xcbFresh(idx)), 0n, null];
  }
}

/** Record block-local fixnum*k (0..8) multiply tag so smulh+mul+cmp-r-asr63 proves no signed 64-bit overflow. */
/** @param {bigint} rn @param {bigint} rm */
function xcaMulFixTag(st, rn, a, rm, b) {
  const vn = ((rn === 31n) ? null : xcbVn(st, rn));
  const vm = ((rm === 31n) ? null : xcbVn(st, rm));
  if (((!(vn === null)) && al_truthy(xctFixMulNoOvfP(a, b)))) {
    return [vn, xctKo(b)];
  } else if (((!(vm === null)) && al_truthy(xctFixMulNoOvfP(b, a)))) {
    return [vm, xctKo(a)];
  } else {
    return null;
  }
}

/**
 * Multiply, multiply-add/sub, high multiplies (constant time on AArch64), divisions (a sink on secrets), variable
 * shifts and rotates (a secret count is a sink, matching the x86-64 cl rule) and CRC32C (data flow).
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcaStepMul(c, st, ins, idx) {
  const op = head(ins);
  const d = nth(1n, ins);
  const rn = nth(2n, ins);
  const rm = nth(3n, ins);
  const m4 = (al_eq(op, sym("madd")) || al_eq(op, sym("msub")));
  if ((!(al_truthy(xcaRegOkP(d)) &&
    al_truthy(xcaRegOkP(rn)) &&
    al_truthy(xcaRegOkP(rm)) &&
    al_truthy((
      al_truthy(m4)
        ? ((xavListLen(ins) === 5n) ? xcaRegOkP(nth(4n, ins)) : null)
        : al_bool((xavListLen(ins) === 4n))
    ))))) {
    return [xctViol(
      c,
      (xcbWhere(c, idx) + ": invalid AArch64 register operand in " + al_str(op) + " (fail closed)")
    ), st, 3n, null];
  } else {
    const a = xcaRz(st, rn);
    const b = xcaRz(st, rm);
    const acc = (al_truthy(m4) ? xcaRz(st, nth(4n, ins)) : null);
    const div = (al_eq(op, sym("sdiv")) || (al_eq(op, sym("udiv")) || al_eq(op, sym("udiv32"))));
    const vsh = (
      al_eq(op, sym("lslv")) ||
      (
        al_eq(op, sym("lsrv")) ||
        (al_eq(op, sym("asrv")) || (al_eq(op, sym("rorv")) || al_eq(op, sym("rorv32"))))
      )
    );
    const c1 = ((al_truthy(div) && (al_truthy(xctS(a)) || al_truthy(xctS(b)))) ? xctViol(c, (xcbWhere(c, idx) + ": secret operand to variable-latency " + al_str(op))) : ((al_truthy(vsh) && al_truthy(xctS(b))) ? xctViol(c, (xcbWhere(c, idx) + ": secret variable shift count in " + al_str(op))) : c));
    const ftag = ((al_eq(op, sym("mul")) || al_eq(op, sym("smulh"))) ? xcaMulFixTag(st, rn, a, rm, b) : null);
    const r = (al_eq(op, sym("mul")) ? ((al_truthy(xctKnownP(b)) && (xctKo(b) === 8n)) ? xctShlK(a, 3n) : ((al_truthy(xctKnownP(a)) && (xctKo(a) === 8n)) ? xctShlK(b, 3n) : xctMul(a, b))) : (al_eq(op, sym("madd")) ? xctAddsub(acc, xctMul(a, b), null) : (al_eq(op, sym("msub")) ? xctAddsub(acc, xctMul(a, b), true) : ((al_truthy(vsh) && al_truthy(xctKnownP(b))) ? xcaVshiftK(op, a, (xctKo(b) & (al_eq(op, sym("rorv32")) ? 31n : 63n))) : ((al_eq(op, sym("asrv")) && al_truthy(xctFx(a))) ? mapPut(xctData([a, b]), 4n, true) : ((al_eq(op, sym("udiv32")) ||
      al_eq(op, sym("rorv32")) ||
      al_truthy(xavStrStartsWithP(al_str(op), "crc32c"))) ? xctZext(xctData([a, b]), 32n) : xctData([a, b])))))));
    const nvn = xcbFresh(idx);
    const st1 = xcaWz(st, d, r, nvn);
    const st2 = (
      ((!(ftag === null)) && (!(d === 31n)))
        ? [
          al_at(st1, 0n),
          al_at(st1, 1n),
          al_at(st1, 2n),
          mapPut(al_at(st1, 3n), ((al_eq(op, sym("smulh")) ? "mh" : "ml") + al_str(nvn)), ftag)
        ]
        : st1
    );
    return [c1, st2, 0n, null];
  }
}

/** A variable shift whose count is a known constant k. */
/** @param {bigint} k */
function xcaVshiftK(op, a, k) {
  if (al_eq(op, sym("lslv"))) {
    return xcaShiftAv(a, "lsl", k);
  } else if (al_eq(op, sym("lsrv"))) {
    return xcaShiftAv(a, "lsr", k);
  } else if (al_eq(op, sym("asrv"))) {
    return xcaShiftAv(a, "asr", k);
  } else if (al_eq(op, sym("rorv32"))) {
    return xctZext(xctData([a]), 32n);
  } else {
    return xctData([a]);
  }
}

/** Register moves: mov-rr with operand 31 moves to or from sp; pure public scalar copies mint a block-local VN if absent. */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcaStepMov(c, st, ins, idx) {
  const d = nth(1n, ins);
  const s = nth(2n, ins);
  if ((!((xavListLen(ins) === 3n) && al_truthy(xcaRegOkP(d)) && al_truthy(xcaRegOkP(s))))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": invalid AArch64 register operand in mov-rr (fail closed)")), st, 3n, null];
  } else if ((d === 31n)) {
    return [c, xcbSet(st, 31n, xcbReg(st, s)), 0n, null];
  } else if (((s === 27n) && al_truthy(xctHpRegP(xcbReg(st, 27n))))) {
    const [c2, st2] = xcbHpCopy(c, st, d, 27n, idx);
    return [c2, st2, 0n, null];
  } else {
    const v = xcbReg(st, s);
    const vn0 = xcbVn(st, s);
    const mint = (
      (vn0 === null)
        ? (
          (!(d === s))
            ? (
              (!(s === 31n))
                ? ((!al_truthy(xctHpRegP(v))) ? ((!al_truthy(xctS(v))) ? xctScalarP(v) : null) : null)
                : null
            )
            : null
        )
        : null
    );
    const vn = (al_truthy(mint) ? xcbFresh(idx) : vn0);
    const st0 = (al_truthy(mint) ? xcbSetVn(st, s, v, vn) : st);
    return [c, xcbSetVn(st0, d, v, vn), 0n, null];
  }
}

/** Validate AArch64 cmp/cmn/tst/ccmp operand registers and encodable immediate ranges; returns nil or diagnostic suffix. */
/** @param {readonly unknown[]} ins @returns {(string | null)} */
function xcaCmpOpErr(op, ins) {
  const al = xavListLen(ins);
  const n = nth(1n, ins);
  const kind = xcaShKind(op);
  if ((!al_truthy(xcaRegOkP(n)))) {
    return "invalid AArch64 register in compare (fail closed)";
  } else if ((al_eq(op, sym("cmp-i")) ||
    al_eq(op, sym("cmp-i12")) ||
    al_eq(op, sym("cmn-i")) ||
    al_eq(op, sym("cmn-i12")))) {
    if (((al === 3n) && al_truthy(xcaImmOkP(nth(2n, ins), 0n, 4095n)))) {
      return null;
    } else {
      return "compare immediate out of AArch64 0..4095 range (fail closed)";
    }
  } else if (al_eq(op, sym("ccmp-i"))) {
    if (((al === 5n) &&
      al_truthy(xcaImmOkP(nth(2n, ins), 0n, 31n)) &&
      al_truthy(xcaImmOkP(nth(3n, ins), 0n, 15n)) &&
      stringp(nth(4n, ins)))) {
      return null;
    } else {
      return "invalid AArch64 ccmp-i operand (fail closed)";
    }
  } else if ((al_eq(op, sym("tst-bm")) || al_eq(op, sym("tst-bm0")))) {
    if (((al === 4n) &&
      al_truthy(xcaImmOkP(nth(2n, ins), 0n, 63n)) &&
      al_truthy(xcaImmOkP(nth(3n, ins), 0n, 63n)))) {
      return null;
    } else {
      return "invalid AArch64 tst-bm operand (fail closed)";
    }
  } else if ((!(kind === null))) {
    if (((al === 4n) &&
      al_truthy(xcaRegOkP(nth(2n, ins))) &&
      al_truthy(xcaImmOkP(nth(3n, ins), 0n, 63n)))) {
      return null;
    } else {
      return "invalid AArch64 shifted compare operand (fail closed)";
    }
  } else if ((!((al === 3n) && al_truthy(xcaRegOkP(nth(2n, ins)))))) {
    return "invalid AArch64 register in compare (fail closed)";
  } else {
    return null;
  }
}

/**
 * cmp/cmn/tst (register, shifted, immediate, sp, bitmask) and ccmp: flags only. The compare (asr (lsl x 3) 3)
 * == x of a fixnum range check is decided through the block-local identity map.
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcaStepCmp(c, st, ins, idx) {
  const op = head(ins);
  const cerr = xcaCmpOpErr(op, ins);
  if ((!(cerr === null))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": " + cerr)), st, 3n, null];
  } else {
    const s = al_str(op);
    const immP = (
      al_eq(op, sym("cmp-i")) ||
      (
        al_eq(op, sym("cmp-i12")) ||
        (al_eq(op, sym("cmn-i")) || (al_eq(op, sym("cmn-i12")) || al_eq(op, sym("ccmp-i"))))
      )
    );
    const bmP = (al_eq(op, sym("tst-bm")) || al_eq(op, sym("tst-bm0")));
    const n = nth(1n, ins);
    const spN = (
      al_truthy((al_truthy(immP) ? immP : al_eq(op, sym("cmp-sp"))))
        ? al_bool((!(al_eq(op, sym("ccmp-i")))))
        : null
    );
    const a = (al_truthy(spN) ? xcbReg(st, n) : xcaRz(st, n));
    const kind = (al_eq(op, sym("cmp-r-asr63")) ? "asr" : xcaShKind(op));
    const k = (al_eq(op, sym("cmp-r-asr63")) ? 63n : ((kind === null) ? 0n : nth(3n, ins)));
    const b = (al_truthy(xavStrEndsWithP(s, "12")) ? xctConst(al_wrap((nth(2n, ins) * 4096n))) : (al_truthy(immP) ? xctConst(nth(2n, ins)) : (al_truthy(bmP) ? xcaBmAv((al_eq(op, sym("tst-bm0")) ? 0n : 1n), nth(2n, ins), nth(3n, ins)) : xcaShiftAv(xcaRz(st, nth(2n, ins)), ((kind === null) ? "lsl" : kind), k))));
    const va = (((n === 31n) && (!al_truthy(spN))) ? null : xcbVn(st, n));
    const vm = ((al_truthy(immP) || al_truthy(bmP) || (nth(2n, ins) === 31n)) ? null : xcbVn(st, nth(2n, ins)));
    const sh3 = (
      al_equal(kind, "asr") &&
      (
        al_bool((k === 3n)) &&
        (
          al_bool((!(vm === null))) &&
          (al_bool((!(va === null))) && al_equal(((al_at(st, 3n)).get(("h" + al_str(vm))) ?? null), va))
        )
      )
    );
    const mh = (
      (al_eq(op, sym("cmp-r-asr63")) && (!(va === null)))
        ? ((al_at(st, 3n)).get(("mh" + al_str(va))) ?? null)
        : null
    );
    const ml = (
      (al_eq(op, sym("cmp-r-asr63")) && (!(vm === null)))
        ? ((al_at(st, 3n)).get(("ml" + al_str(vm))) ?? null)
        : null
    );
    const movf = (al_bool((!(mh === null))) && al_equal(mh, ml));
    const same = (
      al_truthy(sh3)
        ? sh3
        : (
          al_truthy(movf)
            ? movf
            : (
              (
                al_bool((!al_truthy(immP))) &&
                (
                  al_bool((!al_truthy(bmP))) &&
                  (al_bool((kind === null)) && (al_bool((n === nth(2n, ins))) && al_bool((!(n === 31n)))))
                )
              ) ||
              (al_bool((kind === null)) && (al_bool((!(va === null))) && al_equal(va, vm)))
            )
        )
    );
    const fs = al_or(xctS(a), () => xctS(b));
    if (al_eq(op, sym("ccmp-i"))) {
      return xcaStepCcmp(c, st, ins, a, b, same, fs);
    } else if ((al_eq(op, sym("cmn-i")) || al_eq(op, sym("cmn-i12")))) {
      return [c, xcbSetFlags(st, fs, xcbArithSrc(xctAddsub(a, b, null))), 0n, null];
    } else if (al_truthy(xavStrStartsWithP(s, "tst"))) {
      return [c, xcbSetFlags(st, fs, xcaLogicSrc((al_truthy(same) ? a : xctAnd(a, b)))), 0n, null];
    } else {
      const needVn = (al_bool((va === null)) && al_bool((!(n === 31n))));
      const va1 = (al_truthy(needVn) ? xcbFresh(idx) : va);
      const st1 = (al_truthy(needVn) ? xcbSetVn(st, n, a, va1) : st);
      return [c, xcbSetFlagsXk(
        st1,
        fs,
        xcbCmpSrc(a, b, same),
        ((va1 === null) ? null : cons(va1, xcbBnd(b))),
        xcbSmallK(b)
      ), 0n, null];
    }
  }
}

/**
 * ccmp-i rn #imm #nzcv cond: when cond is decided on the current flags the result is either the compare of rn with
 * imm or the constant NZCV nibble (both carry only their own taint); an undecided cond joins both and the flags taint.
 */
/** @param {XaiCfgMap} c @param {boolean} same @param {boolean} fs */
function xcaStepCcmp(c, st, ins, a, b, same, fs) {
  const fl = xcbFlags(st);
  const dec = xcaDecide(nth(4n, ins), al_at(fl, 1n));
  if ((dec === 1n)) {
    return [c, xcbSetFlags(st, fs, xcbCmpSrc(a, b, same)), 0n, null];
  } else if ((dec === 0n)) {
    return [c, xcbSetFlags(st, null, ["nzcv", nth(3n, ins)]), 0n, null];
  } else {
    return [c, xcbSetFlags(st, (al_truthy(fs) ? fs : al_at(fl, 0n)), null), 0n, null];
  }
}

/**
 * Decision of AArch64 condition cc on the constant flags nibble nz (N = 8, Z = 4, C = 2, V = 1): 1, 0, or -1 when
 * cc is not a condition name.
 */
/** @param {string} cc @param {bigint} nz @returns {bigint} */
function xcaNzcvDecide(cc, nz) {
  const n = al_bool(((nz & 8n) === 8n));
  const z = al_bool(((nz & 4n) === 4n));
  const cf = al_bool(((nz & 2n) === 2n));
  const v = al_bool(((nz & 1n) === 1n));
  const r = (al_equal(cc, "eq") ? z : (al_equal(cc, "ne") ? al_bool((!al_truthy(z))) : ((al_equal(cc, "cs") || al_equal(cc, "hs")) ? cf : ((al_equal(cc, "cc") || al_equal(cc, "lo")) ? al_bool((!al_truthy(cf))) : (al_equal(cc, "mi") ? n : (al_equal(cc, "pl") ? al_bool((!al_truthy(n))) : (al_equal(cc, "vs") ? v : (al_equal(cc, "vc") ? al_bool((!al_truthy(v))) : (al_equal(cc, "hi") ? (al_truthy(cf) ? al_bool((!al_truthy(z))) : null) : (al_equal(cc, "ls") ? ((!al_truthy(cf)) ? true : z) : (al_equal(cc, "ge") ? al_eq(n, v) : (al_equal(cc, "lt") ? al_bool((!(al_eq(n, v)))) : (al_equal(cc, "gt") ? (al_bool((!al_truthy(z))) && al_eq(n, v)) : (al_equal(cc, "le") ? (al_truthy(z) ? z : al_bool((!(al_eq(n, v))))) : ((al_equal(cc, "al") || al_equal(cc, "nv")) ? true : sym("unk"))))))))))))))));
  if (al_eq(r, sym("unk"))) {
    return -1n;
  } else if (al_truthy(r)) {
    return 1n;
  } else {
    return 0n;
  }
}

/** csel/csinc/csinv/csneg and cset: constant-time selects whose result joins both arms and the flags taint. */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcaStepCsel(c, st, ins, idx) {
  const op = head(ins);
  const d = nth(1n, ins);
  const csetP = al_eq(op, sym("cset"));
  const cc = (al_truthy(csetP) ? nth(2n, ins) : nth(4n, ins));
  const ok = (
    al_truthy(xcaRegOkP(d))
      ? (
        stringp(cc)
          ? (
            al_truthy(csetP)
              ? al_bool((xavListLen(ins) === 3n))
              : (
                (xavListLen(ins) === 5n)
                  ? (al_truthy(xcaRegOkP(nth(2n, ins))) ? xcaRegOkP(nth(3n, ins)) : null)
                  : null
              )
          )
          : null
      )
      : null
  );
  if ((!al_truthy(ok))) {
    return [xctViol(
      c,
      (xcbWhere(c, idx) + ": invalid AArch64 select operand in " + al_str(op) + " (fail closed)")
    ), st, 3n, null];
  } else {
    const fl = xcbFlags(st);
    const fs = al_at(fl, 0n);
    const dec = xcaDecide(cc, al_at(fl, 1n));
    const a = (al_truthy(csetP) ? xctConst(1n) : xcaRz(st, nth(2n, ins)));
    const m = (al_truthy(csetP) ? xctConst(0n) : xcaRz(st, nth(3n, ins)));
    const b = (al_eq(op, sym("csinc")) ? xctAddsub(m, xctConst(1n), null) : (al_eq(op, sym("csinv")) ? xctNot(m) : (al_eq(op, sym("csneg")) ? xctAddsub(xctConst(0n), m, true) : m)));
    const r = ((dec === 1n) ? a : ((dec === 0n) ? b : (al_truthy(csetP) ? xctMk(fs, 65534n, 0n, true, true, null, null) : (() => {
      const j = xctJoin(a, b);
      return xctWithS(j, al_or(xctS(j), () => fs));
    })())));
    return [c, xcaWz(st, d, r, xcbFresh(idx)), 0n, null];
  }
}

/** Access shape of a single-register load/store mnemonic: (list width signed-p vector-p) or nil. */
/** @returns {unknown} */
function xcaMemShape(op) {
  const s = al_str(op);
  if ((al_truthy(xavStrEndsWithP(s, "sw-x")) || al_truthy(xavStrEndsWithP(s, "sw-rx")))) {
    return [4n, true, null];
  } else if ((al_truthy(xavStrEndsWithP(s, "sh-x")) || al_truthy(xavStrEndsWithP(s, "sh-rx")))) {
    return [2n, true, null];
  } else if ((al_truthy(xavStrEndsWithP(s, "sb-x")) || al_truthy(xavStrEndsWithP(s, "sb-rx")))) {
    return [1n, true, null];
  } else if ((al_truthy(xavStrEndsWithP(s, "-x")) || al_truthy(xavStrEndsWithP(s, "-rx")))) {
    return [8n, null, null];
  } else if ((al_truthy(xavStrEndsWithP(s, "-w")) || al_truthy(xavStrEndsWithP(s, "-rw")))) {
    return [4n, null, null];
  } else if ((al_truthy(xavStrEndsWithP(s, "-h")) || al_truthy(xavStrEndsWithP(s, "-rh")))) {
    return [2n, null, null];
  } else if ((al_truthy(xavStrEndsWithP(s, "-b")) || al_truthy(xavStrEndsWithP(s, "-rb")))) {
    return [1n, null, null];
  } else if ((al_truthy(xavStrEndsWithP(s, "-d")) || al_truthy(xavStrEndsWithP(s, "-rd")))) {
    return [8n, null, true];
  } else if ((al_truthy(xavStrEndsWithP(s, "-s")) || al_truthy(xavStrEndsWithP(s, "-rs")))) {
    return [4n, null, true];
  } else if ((al_truthy(xavStrEndsWithP(s, "-q")) || al_truthy(xavStrEndsWithP(s, "-rq")))) {
    return [16n, null, true];
  } else {
    return null;
  }
}

/** Register key of transfer register rt for a GPR (31 = xzr) or vector access. */
/** @param {bigint} rt @param {boolean} vecP @returns {bigint} */
function xcaRtKey(rt, vecP) {
  if (al_truthy(vecP)) {
    return xcaV(rt);
  } else {
    return rt;
  }
}

/** Value stored from transfer register rt. */
/** @param {bigint} rt @param {boolean} vecP */
function xcaStVal(st, rt, vecP) {
  if (al_truthy(vecP)) {
    return xcbReg(st, xcaV(rt));
  } else {
    return xcaRz(st, rt);
  }
}

/**
 * Load w bytes into key dst from [b + ix*sc + disp] (ix -1 = none) as dynamic value number vn, routing x28-relative
 * accesses to the TCB map.
 */
/** @param {XaiCfgMap} c @param {bigint} idx @param {bigint} dst @param {bigint} b @param {bigint} ix @param {bigint} sc @param {bigint} disp @param {bigint} w @param {boolean} signedP @param {string} vn */
function xcaLd(c, st, idx, dst, b, ix, sc, disp, w, signedP, vn) {
  const tco = ((ix < 0n) ? xcaTcOff(xcbReg(st, b), disp) : null);
  if ((!(tco === null))) {
    const [c1, v] = xcbTcLoadW(c, st, tco, w, signedP, xcbWhere(c, idx));
    return [xcbAddrCheck(c1, st, b, ix, idx), ((dst === 31n) ? st : xcbSetVn(st, dst, v, vn)), 0n, null];
  } else {
    const [c2, av] = xcbLoadSc(c, st, b, ix, sc, disp, w, signedP, idx);
    return [c2, ((dst === 31n) ? st : ((dst < 31n) ? xcbBindStackLdVn(c2, st, dst, b, ix, disp, w, av, vn) : xcbSetVn(st, dst, av, vn))), 0n, null];
  }
}

/**
 * An exact TCB slot value joined with the taint the "tcb" region record collected from stores through TCB pointers
 * (read raw here: xct-rg-get reads the region as fully secret) and with sticky "unkst" for unattributed secret
 * stores, so the "gs" map and region store never disagree or launder an unattributed secret store through TCB.
 */
/** @param {XaiCfgMap} c */
function xcaTcRegionJoin(c, v) {
  const r = ((c.get("store") ?? null).get("tcb") ?? null);
  if ((al_truthy((c.get("unkst") ?? null)) ||
    ((!(r === null)) && (!(al_or(al_at(r, 0n), () => al_at(r, 1n)) === null))))) {
    return xctJoin(v, xctMk(true, 0n, 0n, null, null, null, null));
  } else {
    return v;
  }
}

/** True when base value b may point into the thread control block. */
/** @returns {boolean} */
function xcaTcP(b) {
  const rs = xctRs(b);
  return (al_bool((!(rs === null))) && al_bool(rs.has("tcb")));
}

/**
 * Store w bytes of v to [b + ix*sc + disp]. Any store through a pointer that may reach the thread control block
 * (exact, indexed via either base or index reg, computed or joined) passes the TCB sink check (xcb-tc-store-check: a
 * secret value is a sink unless it is an exact 8-byte write of a tagged fixnum or of a public pointer into a GC-scanned
 * value slot, whose region taint the slot carries back to its reader as a GC frame slot would; a stack address only
 * as the multi-value marker; never over the self-pointer word); exact offsets update "gs" and the path-tracked slots,
 * and any other offset may land anywhere, so xcb-store treats it as an unattributed store.
 */
/** @param {XaiCfgMap} c @param {bigint} idx @param {bigint} b @param {bigint} ix @param {bigint} sc @param {bigint} disp @param {bigint} w */
function xcaSt(c, st, idx, b, ix, sc, disp, w, v) {
  const base = xcbReg(st, b);
  const tco = ((ix < 0n) ? xcaTcOff(base, disp) : null);
  const tcP = al_or(xcaTcP(base), () => ((ix >= 0n) ? xcaTcP(xcbReg(st, ix)) : null));
  const c1 = (al_truthy(tcP) ? xcbTcStoreCheck(c, tco, w, v, xcbWhere(c, idx)) : c);
  if ((!(tco === null))) {
    const c2 = xcbAddrCheck(c1, st, b, ix, idx);
    return [xcbTcGsStore(c2, tco, w, v), xcbTcStorePath(st, tco, w, v), 0n, null];
  } else {
    const [c2, st2] = xcbStoreSc(c1, st, b, ix, sc, disp, w, v, idx);
    return [c2, (al_truthy(tcP) ? xcbDropTc(st2) : st2), 0n, null];
  }
}

/** True when single-register AArch64 memory mnemonic string s is a register-offset form (ldr-r* / str-r*). */
/** @param {string} s @returns {boolean} */
function xcaRegMemP(s) {
  return al_or(
    xavStrEndsWithP(s, "-rx"),
    () => al_or(
      xavStrEndsWithP(s, "-rw"),
      () => al_or(
        xavStrEndsWithP(s, "-rh"),
        () => al_or(
          xavStrEndsWithP(s, "-rb"),
          () => al_or(
            xavStrEndsWithP(s, "-rd"),
            () => al_or(xavStrEndsWithP(s, "-rs"), () => xavStrEndsWithP(s, "-rq"))
          )
        )
      )
    )
  );
}

/** Validate AArch64 single-register memory operands (registers 0..31 and encodable offset/shift); nil or diagnostic suffix. */
/** @param {string} s @param {bigint} w @param {readonly unknown[]} ins @returns {(string | null)} */
function xcaMemOpErr(s, w, ins) {
  const al = xavListLen(ins);
  const rt = nth(1n, ins);
  const b = nth(2n, ins);
  const regP = xcaRegMemP(s);
  const acq = al_or(xavStrStartsWithP(s, "ldar"), () => xavStrStartsWithP(s, "stlr"));
  const unsc = al_or(xavStrStartsWithP(s, "ldur"), () => xavStrStartsWithP(s, "stur"));
  if (((!al_truthy(xcaRegOkP(rt))) || (!al_truthy(xcaRegOkP(b))))) {
    return "invalid AArch64 register in memory operand (fail closed)";
  } else if (al_truthy(acq)) {
    if ((al === 3n)) {
      return null;
    } else {
      return "malformed AArch64 acquire/release memory operand (fail closed)";
    }
  } else if (al_truthy(regP)) {
    if (((al === 5n) &&
      al_truthy(xcaRegOkP(nth(3n, ins))) &&
      al_truthy(xcaImmOkP(nth(4n, ins), 0n, 1n)))) {
      return null;
    } else {
      return "invalid AArch64 register-offset memory operand (fail closed)";
    }
  } else if (al_truthy(unsc)) {
    if (((al === 4n) && al_truthy(xcaImmOkP(nth(3n, ins), -256n, 255n)))) {
      return null;
    } else {
      return "unscaled memory offset out of AArch64 -256..255 simm9 range (fail closed)";
    }
  } else if ((!((al === 4n) &&
    al_truthy(xcaImmOkP(nth(3n, ins), 0n, al_wrap((4095n * w)))) &&
    (al_mod(nth(3n, ins), w) === 0n)))) {
    return "scaled memory offset out of AArch64 range or unaligned (fail closed)";
  } else {
    return null;
  }
}

/**
 * Single-register loads and stores: unscaled (ldur/stur), scaled (ldr/str byte offset), register offset
 * (ldr-r* /str-r*, index 31 = xzr, shift 1 scales index by access width w) and acquire/release (ldar/stlr at [rn]).
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcaStepMem(c, st, ins, idx) {
  const op = head(ins);
  const s = al_str(op);
  const sh = xcaMemShape(op);
  const w = nth(0n, sh);
  const merr = xcaMemOpErr(s, w, ins);
  if ((!(merr === null))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": " + merr)), xcbDropSv(st), 3n, null];
  } else {
    const vecP = nth(2n, sh);
    const rt = nth(1n, ins);
    const b = nth(2n, ins);
    const regP = xcaRegMemP(s);
    const acq = al_or(xavStrStartsWithP(s, "ldar"), () => xavStrStartsWithP(s, "stlr"));
    const ix = ((al_truthy(regP) && (!(nth(3n, ins) === 31n))) ? nth(3n, ins) : -1n);
    const sc = ((al_truthy(regP) && (ix >= 0n) && (nth(4n, ins) === 1n)) ? w : 1n);
    const disp = (al_truthy(regP) ? 0n : (al_truthy(acq) ? 0n : nth(3n, ins)));
    const loadP = xavStrStartsWithP(s, "ld");
    if (al_truthy(loadP)) {
      const jtlbl = (
        (al_eq(op, sym("ldr-rx")) && (sc === 8n) && (ix >= 0n) && (!(rt === 31n)))
          ? xcbJtblLoadLbl(c, st, b, ix)
          : null
      );
      const [c2, st2, ctl, tgt] = xcaLd(c, st, idx, xcaRtKey(rt, vecP), b, ix, sc, disp, w, nth(1n, sh), xcbFresh(idx));
      return [c2, ((jtlbl === null) ? st2 : xcbMarkJtt(st2, rt, jtlbl)), ctl, tgt];
    } else {
      return xcaSt(c, st, idx, b, ix, sc, disp, w, xcaStVal(st, rt, vecP));
    }
  }
}

/** Register pairs: ldp/stp with signed imm7 (-64..63) scaled by register size, stp-pre / ldp-post with writeback. */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcaStepPair(c, st, ins, idx) {
  const op = head(ins);
  const s = al_str(op);
  const w = (al_truthy(xavStrStartsWithP(s, "ldp-q")) ? 16n : (al_truthy(xavStrStartsWithP(s, "stp-q")) ? 16n : 8n));
  const vecP = al_or(xavStrEndsWithP(s, "-d-off"), () => xavStrEndsWithP(s, "-q-off"));
  const r1 = nth(1n, ins);
  const r2 = nth(2n, ins);
  const b = nth(3n, ins);
  const imm7 = nth(4n, ins);
  const ldpP = xavStrStartsWithP(s, "ldp");
  if ((!((xavListLen(ins) === 5n) &&
    al_truthy(xcaRegOkP(r1)) &&
    al_truthy(xcaRegOkP(r2)) &&
    al_truthy(xcaRegOkP(b)) &&
    al_truthy(xcaImmOkP(imm7, -64n, 63n))))) {
    return [xctViol(
      c,
      (xcbWhere(c, idx) + ": invalid register or imm7 out of AArch64 -64..63 range in " + s + " (fail closed)")
    ), xcbDropSv(st), 3n, null];
  } else if ((al_truthy(ldpP) && (r1 === r2))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": AArch64 ldp destination registers must differ (fail closed)")), st, 3n, null];
  } else if ((al_eq(op, sym("ldp-post")) && (!(b === 31n)) && ((r1 === b) || (r2 === b)))) {
    return [xctViol(
      c,
      (xcbWhere(c, idx) + ": AArch64 ldp-post writeback base cannot alias destination (fail closed)")
    ), st, 3n, null];
  } else {
    const off = al_wrap((imm7 * w));
    if (al_eq(op, sym("stp-pre"))) {
      const bv = xcbReg(st, b);
      const nbv = xcbSoImm(xctAddsub(bv, xctConst(off), null), bv, off);
      if (((!(xctSo(bv) === null)) && (xctSo(nbv) === null))) {
        return [xctViol(c, (xcbWhere(c, idx) + ": stp-pre stack offset overflow (fail closed)")), xcbDropSv(st), 3n, null];
      } else {
        const st1 = xcbSet(st, b, nbv);
        const [c1, st2, k1, t1] = xcaSt(c, st1, idx, b, -1n, 1n, 0n, 8n, xcaRz(st, r1));
        return xcaSt(c1, st2, idx, b, -1n, 1n, 8n, 8n, xcaRz(st, r2));
      }
    } else if (al_eq(op, sym("ldp-post"))) {
      const [c1, st1] = xcaLdPair(c, st, idx, r1, r2, b, 0n, 8n);
      const bv = xcbReg(st1, b);
      const nbv = xcbSoImm(xctAddsub(bv, xctConst(off), null), bv, off);
      if (((!(xctSo(bv) === null)) && (xctSo(nbv) === null))) {
        return [xctViol(c1, (xcbWhere(c, idx) + ": ldp-post stack offset overflow (fail closed)")), xcbDropSv(st1), 3n, null];
      } else {
        return [c1, xcbSet(st1, b, nbv), 0n, null];
      }
    } else if (al_truthy(xavStrStartsWithP(s, "stp"))) {
      const [c1, st1, k1, t1] = xcaSt(c, st, idx, b, -1n, 1n, off, w, xcaStVal(st, r1, vecP));
      return xcaSt(c1, st1, idx, b, -1n, 1n, al_wrap((off + w)), w, xcaStVal(st, r2, vecP));
    } else {
      const [c1, st1] = xcaLdPair(c, st, idx, xcaRtKey(r1, vecP), xcaRtKey(r2, vecP), b, off, w);
      return [c1, st1, 0n, null];
    }
  }
}

/**
 * Load a register pair from [b + off] and [b + off + w], both addressed through the base value before the pair
 * writes it, with distinct value numbers for the two loaded words: (values c st).
 */
/** @param {XaiCfgMap} c @param {bigint} idx @param {bigint} k1 @param {bigint} k2 @param {bigint} b @param {bigint} off @param {bigint} w */
function xcaLdPair(c, st, idx, k1, k2, b, off, w) {
  const [c1, st1, x1, y1] = xcaLd(c, st, idx, k1, b, -1n, 1n, off, w, null, xcbFresh(idx));
  const [c2, st2, x2, y2] = xcaLd(c1, st, idx, k2, b, -1n, 1n, al_wrap((off + w)), w, null, (xcbFresh(idx) + "p"));
  return [c2, ((k1 === 31n) ? st2 : xcbSetVn(st2, k1, xcbReg(st1, k1), xcbVn(st1, k1)))];
}

/** PC-relative address materialization and literal-pool style global loads/stores. */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcaStepAdr(c, st, ins, idx) {
  const op = head(ins);
  const al = xavListLen(ins);
  const r1 = nth(1n, ins);
  const lbl = nth(2n, ins);
  const ok = ((al_eq(op, sym("adr-lbl")) || al_eq(op, sym("adr-ldr-x"))) ? ((al === 3n) ? (al_truthy(xcaRegOkP(r1)) ? al_bool((!(lbl === null))) : null) : null) : (al_eq(op, sym("adr-lbl-add")) ? (
    (al === 4n)
      ? (al_truthy(xcaRegOkP(r1)) ? ((!(lbl === null)) ? xcaImmOkP(nth(3n, ins), 0n, 7n) : null) : null)
      : null
  ) : (
    (al === 4n)
      ? (
        al_truthy(xcaRegOkP(r1))
          ? (al_truthy(xcaRegOkP(nth(2n, ins))) ? al_bool((!(nth(3n, ins) === null))) : null)
          : null
      )
      : null
  )));
  if ((!al_truthy(ok))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": invalid AArch64 operand in " + al_str(op) + " (fail closed)")), st, 3n, null];
  } else {
    const codeP = al_or(xavA64LocalLblP(lbl), () => al_bool((!stringp(lbl))));
    const p = (al_truthy(codeP) ? xctPub() : xctPtrAv(("g:" + al_str(lbl)), "obj"));
    if (al_eq(op, sym("adr-lbl"))) {
      const st1 = xcaWz(st, r1, p, xcbFresh(idx));
      return [c, (((!(r1 === 31n)) && al_truthy(xcbFnHasJtblP(c, lbl))) ? xcbMarkJtb(st1, r1, lbl) : st1), 0n, null];
    } else if (al_eq(op, sym("adr-lbl-add"))) {
      return [c, xcaWz(st, r1, xctAddsub(p, xctConst(nth(3n, ins)), null), xcbFresh(idx)), 0n, null];
    } else if (al_eq(op, sym("adr-ldr-x"))) {
      return [c, xcaWz(st, r1, xctCellLoadAv(c, lbl), xcbFresh(idx)), 0n, null];
    } else {
      const lbl3 = nth(3n, ins);
      return [xctRgWriteLoop(c, [("g:" + al_str(lbl3))], null, xctStoreTaint(c, xcaRz(st, r1)), null), xcaWz(st, nth(2n, ins), xctPtrAv(("g:" + al_str(lbl3)), "obj"), null), 0n, null];
    }
  }
}

/** Floating-point scalar/vector mnemonics (variable latency on subnormals and division: a sink on secrets). */
/** @returns {boolean} */
function xcaFloatOpP(op) {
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
    case sym("fcmp-d"):
    case sym("scvtf-dx"):
    case sym("fcvtzs-xd"):
    case sym("fadd-s"):
    case sym("fsub-s"):
    case sym("fmul-s"):
    case sym("fdiv-s"):
    case sym("fsqrt-s"):
    case sym("fmadd-s"):
    case sym("fmsub-s"):
    case sym("fcmp-s"):
    case sym("fcvt-ds"):
    case sym("fcvt-sd"):
    case sym("fcvt-sh"):
    case sym("fcvt-hs"):
    case sym("v-fadd"):
    case sym("v-fsub"):
    case sym("v-fmul"):
    case sym("v-fdiv"):
    case sym("v-fsqrt"):
    case sym("v-fmla"):
    case sym("v-fmls"):
    case sym("v-fcmeq"):
    case sym("v-fcmgt"):
    case sym("v-fcvtl"):
    case sym("v-fcvtl2"):
    case sym("v-fcvtl-h"):
    case sym("v-fcvtl2-h"):
    case sym("v-fcvtn-h"):
    case sym("v-fcvtn2-h"):
    case sym("v-faddp-d"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** True when arr is an encodable AArch64 NEON arrangement for opcode op. */
/** @returns {boolean} */
function xcaVArrP(op, arr) {
  switch (op) {
    case sym("v-fmls"):
    {
      return (al_eq(arr, sym("s4")) || al_eq(arr, sym("d2")));
    }
    case sym("v-fadd"):
    case sym("v-fsub"):
    case sym("v-fmul"):
    case sym("v-fdiv"):
    case sym("v-fsqrt"):
    case sym("v-fmla"):
    case sym("v-fcmeq"):
    case sym("v-fcmgt"):
    {
      return (al_eq(arr, sym("s2")) || (al_eq(arr, sym("s4")) || al_eq(arr, sym("d2"))));
    }
    case sym("v-mul"):
    case sym("v-mla"):
    case sym("v-smin"):
    case sym("v-smax"):
    {
      return (
        al_eq(arr, sym("b8")) ||
        (
          al_eq(arr, sym("b16")) ||
          (
            al_eq(arr, sym("h4")) ||
            (al_eq(arr, sym("h8")) || (al_eq(arr, sym("s2")) || al_eq(arr, sym("s4"))))
          )
        )
      );
    }
    case sym("v-addv"):
    case sym("v-sminv"):
    case sym("v-smaxv"):
    {
      return (
        al_eq(arr, sym("b8")) ||
        (
          al_eq(arr, sym("b16")) ||
          (al_eq(arr, sym("h4")) || (al_eq(arr, sym("h8")) || al_eq(arr, sym("s4"))))
        )
      );
    }
    case sym("v-orr"):
    case sym("v-and"):
    case sym("v-eor"):
    case sym("v-bsl"):
    {
      return (al_eq(arr, sym("b8")) || al_eq(arr, sym("b16")));
    }
    default:
    {
      return (
        al_eq(arr, sym("b8")) ||
        (
          al_eq(arr, sym("b16")) ||
          (
            al_eq(arr, sym("h4")) ||
            (
              al_eq(arr, sym("h8")) ||
              (al_eq(arr, sym("s2")) || (al_eq(arr, sym("s4")) || al_eq(arr, sym("d2"))))
            )
          )
        )
      );
    }
  }
}

/** Element bit-width of a NEON arrangement symbol, or 0 if invalid. */
/** @returns {bigint} */
function xcaVEbits(arr) {
  switch (arr) {
    case sym("b8"):
    case sym("b16"):
    {
      return 8n;
    }
    case sym("h4"):
    case sym("h8"):
    {
      return 16n;
    }
    case sym("s2"):
    case sym("s4"):
    {
      return 32n;
    }
    case sym("d2"):
    {
      return 64n;
    }
    default:
    {
      return 0n;
    }
  }
}

/** True when idx is a valid lane index for an ebits-bit element in a 128-bit NEON register. */
/** @param {bigint} ebits @returns {boolean} */
function xcaVLaneP(ebits, idx) {
  return xcaImmOkP(idx, 0n, (() => {
    switch (ebits) {
      case 8n:
      {
        return 15n;
      }
      case 16n:
      {
        return 7n;
      }
      case 32n:
      {
        return 3n;
      }
      case 64n:
      {
        return 1n;
      }
      default:
      {
        return -1n;
      }
    }
  })());
}

/** Validate exact arity, 0..31 vector/GPR register indices, arrangements, and shift/lane bounds for every FP/SIMD op. */
/** @param {readonly unknown[]} ins @returns {(string | null)} */
function xcaSimdOpErr(op, ins) {
  const al = xavListLen(ins);
  const a1 = nth(1n, ins);
  const a2 = nth(2n, ins);
  const a3 = nth(3n, ins);
  const a4 = nth(4n, ins);
  const ok = (() => {
    switch (op) {
      case sym("v-movi0"):
      {
        return ((al === 2n) ? xcaRegOkP(a1) : null);
      }
      case sym("fmov-dd"):
      case sym("fmov-ss"):
      case sym("fmov-dx"):
      case sym("fmov-sx"):
      case sym("fmov-xd"):
      case sym("fmov-xs"):
      case sym("scvtf-dx"):
      case sym("fcvtzs-xd"):
      case sym("fsqrt-d"):
      case sym("frintm-d"):
      case sym("frintp-d"):
      case sym("frintz-d"):
      case sym("fsqrt-s"):
      case sym("fcvt-ds"):
      case sym("fcvt-sd"):
      case sym("fcvt-sh"):
      case sym("fcvt-hs"):
      case sym("fcmp-d"):
      case sym("fcmp-s"):
      case sym("cnt-8b"):
      case sym("addv-8b"):
      case sym("v-mov"):
      case sym("v-fcvtl"):
      case sym("v-fcvtl2"):
      case sym("v-fcvtl-h"):
      case sym("v-fcvtl2-h"):
      case sym("v-fcvtn-h"):
      case sym("v-fcvtn2-h"):
      case sym("v-sxtl"):
      case sym("v-addp-d"):
      case sym("v-faddp-d"):
      case sym("v-rev32"):
      case sym("v-sha1h"):
      case sym("v-sha1su1"):
      case sym("v-sha256su0"):
      case sym("v-saddlp-s4"):
      {
        return ((al === 3n) ? (al_truthy(xcaRegOkP(a1)) ? xcaRegOkP(a2) : null) : null);
      }
      case sym("fadd-d"):
      case sym("fsub-d"):
      case sym("fmul-d"):
      case sym("fdiv-d"):
      case sym("fadd-s"):
      case sym("fsub-s"):
      case sym("fmul-s"):
      case sym("fdiv-s"):
      case sym("v-sha1c"):
      case sym("v-sha1p"):
      case sym("v-sha1m"):
      case sym("v-sha1su0"):
      case sym("v-sha256h"):
      case sym("v-sha256h2"):
      case sym("v-sha256su1"):
      case sym("v-sdot-s4"):
      case sym("v-smull-h8"):
      case sym("v-smull2-h8"):
      case sym("v-smull-s4"):
      case sym("v-smull2-s4"):
      case sym("v-addp-s4"):
      case sym("v-zip1-d"):
      {
        return (
          (al === 4n)
            ? (al_truthy(xcaRegOkP(a1)) ? (al_truthy(xcaRegOkP(a2)) ? xcaRegOkP(a3) : null) : null)
            : null
        );
      }
      case sym("fmadd-d"):
      case sym("fmsub-d"):
      case sym("fmadd-s"):
      case sym("fmsub-s"):
      {
        return (
          (al === 5n)
            ? (
              al_truthy(xcaRegOkP(a1))
                ? (al_truthy(xcaRegOkP(a2)) ? (al_truthy(xcaRegOkP(a3)) ? xcaRegOkP(a4) : null) : null)
                : null
            )
            : null
        );
      }
      case sym("v-eor"):
      {
        return al_or(
          (
            (al === 4n)
              ? (al_truthy(xcaRegOkP(a1)) ? (al_truthy(xcaRegOkP(a2)) ? xcaRegOkP(a3) : null) : null)
              : null
          ),
          () => (
            (al === 5n)
              ? (
                al_truthy(xcaVArrP(op, a1))
                  ? (al_truthy(xcaRegOkP(a2)) ? (al_truthy(xcaRegOkP(a3)) ? xcaRegOkP(a4) : null) : null)
                  : null
              )
              : null
          )
        );
      }
      case sym("v-add"):
      case sym("v-sub"):
      case sym("v-mul"):
      case sym("v-mla"):
      case sym("v-smin"):
      case sym("v-smax"):
      case sym("v-cmeq"):
      case sym("v-cmgt"):
      case sym("v-orr"):
      case sym("v-and"):
      case sym("v-bsl"):
      case sym("v-fadd"):
      case sym("v-fsub"):
      case sym("v-fmul"):
      case sym("v-fdiv"):
      case sym("v-fmla"):
      case sym("v-fmls"):
      case sym("v-fcmeq"):
      case sym("v-fcmgt"):
      {
        return (
          (al === 5n)
            ? (
              al_truthy(xcaVArrP(op, a1))
                ? (al_truthy(xcaRegOkP(a2)) ? (al_truthy(xcaRegOkP(a3)) ? xcaRegOkP(a4) : null) : null)
                : null
            )
            : null
        );
      }
      case sym("v-addv"):
      case sym("v-sminv"):
      case sym("v-smaxv"):
      case sym("v-dup-gpr"):
      case sym("v-fsqrt"):
      {
        return (
          (al === 4n)
            ? (al_truthy(xcaVArrP(op, a1)) ? (al_truthy(xcaRegOkP(a2)) ? xcaRegOkP(a3) : null) : null)
            : null
        );
      }
      case sym("v-ushr"):
      case sym("v-usra"):
      {
        return (
          (al === 5n)
            ? (
              al_truthy(xcaVArrP(op, a1))
                ? (
                  al_truthy(xcaRegOkP(a2))
                    ? (al_truthy(xcaRegOkP(a3)) ? xcaImmOkP(a4, 1n, xcaVEbits(a1)) : null)
                    : null
                )
                : null
            )
            : null
        );
      }
      case sym("v-dup-elt"):
      {
        return (
          (al === 5n)
            ? (
              al_truthy(xcaVArrP(op, a1))
                ? (
                  al_truthy(xcaRegOkP(a2))
                    ? (al_truthy(xcaRegOkP(a3)) ? xcaVLaneP(xcaVEbits(a1), a4) : null)
                    : null
                )
                : null
            )
            : null
        );
      }
      case sym("v-dup-s"):
      case sym("v-dup-d"):
      case sym("v-umov-b"):
      case sym("v-umov-h"):
      case sym("v-umov-s"):
      case sym("v-umov-d"):
      case sym("v-smov-b"):
      case sym("v-smov-h"):
      case sym("v-smov-s"):
      {
        const eb = (() => {
          switch (op) {
            case sym("v-umov-b"):
            case sym("v-smov-b"):
            {
              return 8n;
            }
            case sym("v-umov-h"):
            case sym("v-smov-h"):
            {
              return 16n;
            }
            case sym("v-dup-s"):
            case sym("v-umov-s"):
            case sym("v-smov-s"):
            {
              return 32n;
            }
            default:
            {
              return 64n;
            }
          }
        })();
        return (
          (al === 4n)
            ? (al_truthy(xcaRegOkP(a1)) ? (al_truthy(xcaRegOkP(a2)) ? xcaVLaneP(eb, a3) : null) : null)
            : null
        );
      }
      default:
      {
        return null;
      }
    }
  })();
  if (al_truthy(ok)) {
    return null;
  } else {
    return ("invalid AArch64 FP/SIMD operand in " + al_str(op) + " (fail closed)");
  }
}

/**
 * Source register keys read by an FP/SIMD instruction (destination included when it accumulates or `v-fcvtn2-h`
 * inserts into it). v-eor has 5-operand (arr vd vn vm) and 4-operand 16B forms; either reads exactly vn and vm.
 */
/** @param {readonly unknown[]} ins @returns {readonly unknown[]} */
function xcaSimdSrcs(ins) {
  const op = head(ins);
  switch (op) {
    case sym("v-eor"):
    {
      if ((xavListLen(ins) === 4n)) {
        return [xcaV(nth(2n, ins)), xcaV(nth(3n, ins))];
      } else {
        return [xcaV(nth(3n, ins)), xcaV(nth(4n, ins))];
      }
    }
    case sym("v-add"):
    case sym("v-sub"):
    case sym("v-mul"):
    case sym("v-smin"):
    case sym("v-smax"):
    case sym("v-cmeq"):
    case sym("v-cmgt"):
    case sym("v-orr"):
    case sym("v-and"):
    case sym("v-fadd"):
    case sym("v-fsub"):
    case sym("v-fmul"):
    case sym("v-fdiv"):
    case sym("v-fcmeq"):
    case sym("v-fcmgt"):
    {
      return [xcaV(nth(3n, ins)), xcaV(nth(4n, ins))];
    }
    case sym("v-mla"):
    case sym("v-fmla"):
    case sym("v-fmls"):
    case sym("v-bsl"):
    {
      return [xcaV(nth(2n, ins)), xcaV(nth(3n, ins)), xcaV(nth(4n, ins))];
    }
    case sym("v-ushr"):
    case sym("v-addv"):
    case sym("v-sminv"):
    case sym("v-smaxv"):
    case sym("v-dup-elt"):
    case sym("v-fsqrt"):
    {
      return [xcaV(nth(3n, ins))];
    }
    case sym("v-usra"):
    {
      return [xcaV(nth(2n, ins)), xcaV(nth(3n, ins))];
    }
    case sym("v-dup-gpr"):
    {
      return [nth(3n, ins)];
    }
    case sym("v-sha1c"):
    case sym("v-sha1p"):
    case sym("v-sha1m"):
    case sym("v-sha1su0"):
    case sym("v-sha256h"):
    case sym("v-sha256h2"):
    case sym("v-sha256su1"):
    case sym("v-sdot-s4"):
    {
      return [xcaV(nth(1n, ins)), xcaV(nth(2n, ins)), xcaV(nth(3n, ins))];
    }
    case sym("v-sha1su1"):
    case sym("v-sha256su0"):
    case sym("v-fcvtn2-h"):
    {
      return [xcaV(nth(1n, ins)), xcaV(nth(2n, ins))];
    }
    case sym("fadd-d"):
    case sym("fsub-d"):
    case sym("fmul-d"):
    case sym("fdiv-d"):
    case sym("fadd-s"):
    case sym("fsub-s"):
    case sym("fmul-s"):
    case sym("fdiv-s"):
    case sym("v-smull-h8"):
    case sym("v-smull2-h8"):
    case sym("v-smull-s4"):
    case sym("v-smull2-s4"):
    case sym("v-addp-s4"):
    case sym("v-zip1-d"):
    {
      return [xcaV(nth(2n, ins)), xcaV(nth(3n, ins))];
    }
    case sym("fmadd-d"):
    case sym("fmsub-d"):
    case sym("fmadd-s"):
    case sym("fmsub-s"):
    {
      return [xcaV(nth(2n, ins)), xcaV(nth(3n, ins)), xcaV(nth(4n, ins))];
    }
    case sym("fcmp-d"):
    case sym("fcmp-s"):
    {
      return [xcaV(nth(1n, ins)), xcaV(nth(2n, ins))];
    }
    case sym("fmov-dx"):
    case sym("fmov-sx"):
    case sym("scvtf-dx"):
    {
      return [nth(2n, ins)];
    }
    case sym("v-movi0"):
    {
      return null;
    }
    default:
    {
      return [xcaV(nth(2n, ins))];
    }
  }
}

/** Destination key of an FP/SIMD instruction (GPR for fmov-xd/fmov-xs/fcvtzs-xd/umov/smov), or -1 for fcmp. */
/** @param {readonly unknown[]} ins @returns {bigint} */
function xcaSimdDst(ins) {
  const op = head(ins);
  switch (op) {
    case sym("v-eor"):
    {
      return xcaV(nth(((xavListLen(ins) === 4n) ? 1n : 2n), ins));
    }
    case sym("fcmp-d"):
    case sym("fcmp-s"):
    {
      return -1n;
    }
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
      return nth(1n, ins);
    }
    case sym("v-add"):
    case sym("v-sub"):
    case sym("v-mul"):
    case sym("v-mla"):
    case sym("v-smin"):
    case sym("v-smax"):
    case sym("v-cmeq"):
    case sym("v-cmgt"):
    case sym("v-orr"):
    case sym("v-and"):
    case sym("v-bsl"):
    case sym("v-fadd"):
    case sym("v-fsub"):
    case sym("v-fmul"):
    case sym("v-fmla"):
    case sym("v-fmls"):
    case sym("v-fcmeq"):
    case sym("v-fcmgt"):
    case sym("v-ushr"):
    case sym("v-usra"):
    case sym("v-addv"):
    case sym("v-sminv"):
    case sym("v-smaxv"):
    case sym("v-dup-gpr"):
    case sym("v-dup-elt"):
    case sym("v-fdiv"):
    case sym("v-fsqrt"):
    {
      return xcaV(nth(2n, ins));
    }
    default:
    {
      return xcaV(nth(1n, ins));
    }
  }
}

/**
 * FP/SIMD transfer: integer SIMD and register moves are data flow (xzr reads as zero for fmov from a GPR);
 * floating-point arithmetic, compares and conversions on secrets are sinks; fcmp writes the flags.
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcaStepSimd(c, st, ins, idx) {
  const op = head(ins);
  const serr = xcaSimdOpErr(op, ins);
  if ((!(serr === null))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": " + serr)), st, 3n, null];
  } else {
    const avs = xavListFold(
      ((acc, k) => {
        return cons(((k < 32n) ? xcaRz(st, k) : xcbReg(st, k)), acc);
      }),
      null,
      xcaSimdSrcs(ins)
    );
    const r0 = ((avs === null) ? xctConst(0n) : xctData(avs));
    const r = ((al_eq(op, sym("v-mov")) ||
      al_eq(op, sym("fmov-dd")) ||
      al_eq(op, sym("fmov-dx")) ||
      al_eq(op, sym("fmov-xd"))) ? ((avs === null) ? r0 : head(avs)) : ((al_eq(op, sym("fmov-xs")) ||
      al_eq(op, sym("v-umov-b")) ||
      al_eq(op, sym("v-umov-h")) ||
      al_eq(op, sym("v-umov-s"))) ? xctZext(r0, 32n) : r0));
    const c1 = (
      (al_truthy(xcaFloatOpP(op)) && al_truthy(xctS(r0)))
        ? xctViol(c, (xcbWhere(c, idx) + ": secret operand to floating-point MIR opcode " + al_str(op)))
        : c
    );
    const d = xcaSimdDst(ins);
    if ((d < 0n)) {
      return [c1, xcbSetFlags(st, xctS(r0), null), 0n, null];
    } else {
      return [c1, xcaWz(st, d, r, xcbFresh(idx)), 0n, null];
    }
  }
}

/** Argument registers of the AArch64 runtime helper ABI (x0..x7). */
/** @returns {readonly unknown[]} */
function xcaArgAvs(st) {
  return [
    xcbReg(st, 0n),
    xcbReg(st, 1n),
    xcbReg(st, 2n),
    xcbReg(st, 3n),
    xcbReg(st, 4n),
    xcbReg(st, 5n),
    xcbReg(st, 6n),
    xcbReg(st, 7n)
  ];
}

/** State after a runtime helper call: x0..x17, x30 and every vector register become fail-closed top. */
/** @param {bigint} k */
function xcaClobber(st, k) {
  if ((k >= 64n)) {
    return st;
  } else if (((k <= 17n) || (k === 30n) || (k >= 32n))) {
    return xcaClobber(xcbSet(st, k, xctTop()), al_wrap((k + 1n)));
  } else {
    return xcaClobber(st, al_wrap((k + 1n)));
  }
}

/** Audited runtime helper call: (values c st-after-or-nil). Unaudited helpers fail closed (no blind whitelist). */
/** @param {XaiCfgMap} c @param {string} name @param {bigint} idx */
function xcaRtCall(c, st, name, idx) {
  const where = xcbWhere(c, idx);
  const baseArgs = xcaArgAvs(st);
  const site = ((c.get("fn") ?? null) + "@" + al_str(idx));
  const [c1, args] = (() => {
  const nex = xcbRtExtraArgN(name, "a64");
  if ((nex > 0n)) {
    return xcbRtLoadExtra(c, st, 0n, nex, where, baseArgs);
  } else {
    return [c, baseArgs];
  }
})();
  const [c2, r, handled] = xctRtApply(c1, name, args, site, where);
  if ((!al_truthy(handled))) {
    return [xctViol(c2, (where + ": call to unaudited runtime helper " + name + " (fail closed)")), null];
  } else if ((r === null)) {
    return [c2, null];
  } else {
    const [c3, st3] = xcbRtUnkWrite(c2, xcaClobber(st, 0n), name, args, where);
    const [c4, st4, r4] = xcbRtConsume(c3, st3, name, args, r, site, where);
    return [c4, xcbDropSv(
      xcbKillBelowSp(
        xcbDropTcWords(xcbSetFlags(xcbSet(xcbSet(st4, 0n, r4), 30n, xctPub()), true, null)),
        xcaSp(st4)
      )
    )];
  }
}

/** bl: module function (callee entry sp = caller sp, x30 = public return address), audited helper, or fail closed. */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcaStepCall(c, st, ins, idx) {
  const tgt = nth(1n, ins);
  const sp = xcaSp(st);
  if ((sp === null)) {
    return [xctViol(c, (xcbWhere(c, idx) + ": call with untracked stack pointer")), st, 3n, null];
  } else if ((sp > 0n)) {
    return [xctViol(c, (xcbWhere(c, idx) + ": call with stack pointer above entry frame (fail closed)")), st, 3n, null];
  } else if ((stringp(tgt) && (c.get("mfns") ?? null).has(tgt))) {
    const [c2, st2] = xcbUserCall(c, xcbSet(st, 30n, xctPub()), tgt, sp, null, idx);
    if ((st2 === null)) {
      return [c2, st, 3n, null];
    } else {
      return [c2, xcbSet(st2, 30n, xctPub()), 0n, null];
    }
  } else if ((stringp(tgt) && al_truthy(xcbRtTargetP(c, tgt)))) {
    const [c2, st2] = xcaRtCall(c, st, tgt, idx);
    if ((st2 === null)) {
      return [c2, st, 3n, null];
    } else {
      return [c2, st2, 0n, null];
    }
  } else if ((stringp(tgt) &&
    al_truthy((c.get("rt-mode") ?? null)) &&
    (al_equal(tgt, "getenv") || al_equal(tgt, "getauxval")))) {
    const [c2, st2] = xcbRtExtCall(c, st, tgt, idx, true);
    if ((st2 === null)) {
      return [c2, st, 3n, null];
    } else {
      return [c2, st2, 0n, null];
    }
  } else {
    return [xctViol(c, (xcbWhere(c, idx) + ": call to unknown target " + al_str(tgt) + " (fail closed)")), st, 3n, null];
  }
}

/**
 * Tail transfer to an external label (b / conditional branch to xfn_N or rt_x): the callee's exit is this function's
 * exit. Returning transfers require a public balanced stack pointer (sp == 0) and a public link register x30
 * (matching ret); noreturn abort traps permit an active private frame (sp <= 0) while still rejecting an untracked,
 * secret, or above-entry stack pointer.
 */
/** @param {XaiCfgMap} c @param {string} tgt @param {bigint} idx */
function xcaTail(c, st, tgt, idx) {
  const spv = xcbReg(st, 31n);
  const sp = xctSo(spv);
  const mfnP = al_bool((c.get("mfns") ?? null).has(tgt));
  const abortP = xcbRtAbortTgtP(c, tgt);
  if (((sp === null) || al_truthy(xctS(spv)))) {
    return xctViol(
      c,
      (xcbWhere(c, idx) + ": tail transfer with untracked or secret stack pointer (fail closed)")
    );
  } else if ((sp > 0n)) {
    return xctViol(
      c,
      (xcbWhere(c, idx) + ": tail transfer with stack pointer above entry frame (fail closed)")
    );
  } else if (((!al_truthy(abortP)) && (!(sp === 0n)))) {
    return xctViol(c, (xcbWhere(c, idx) + ": tail transfer with unbalanced stack pointer (fail closed)"));
  } else if (((!al_truthy(abortP)) && al_truthy(xctS(xcaRz(st, 30n))))) {
    return xctViol(c, (xcbWhere(c, idx) + ": tail transfer on secret link register x30"));
  } else if (al_truthy(mfnP)) {
    const [c2, ex] = xcbUserCall(c, st, tgt, sp, true, idx);
    return xcbAddExit(c2, ex);
  } else if (al_truthy(xcbRtTargetP(c, tgt))) {
    const [c2, st2] = xcaRtCall(c, st, tgt, idx);
    return xcbAddExit(c2, st2);
  } else {
    return xctViol(c, (xcbWhere(c, idx) + ": jump to unknown target " + al_str(tgt) + " (fail closed)"));
  }
}

/**
 * True when the instructions from i form a declassified result-selection tail: constant/register/stack moves, constant
 * data loads, frame teardown, public TCB zero stores and a ret (following local jumps), with no data-dependent access (depth-bounded).
 */
/** @param {XaiCfgMap} c @param {bigint} i @param {bigint} n @returns {boolean} */
function xcaPureTailP(c, i, n) {
  const iv = (c.get("iv") ?? null);
  const ins = ((i < al_len(iv)) ? al_at(iv, i) : null);
  const al = ((ins === null) ? -1n : xavListLen(ins));
  const op = ((al >= 1n) ? head(ins) : null);
  if (((ins === null) || (al < 1n) || (n > 32n))) {
    return null;
  } else if (al_eq(op, sym("ret"))) {
    return al_bool((al === 1n));
  } else if (al_truthy((() => {
    switch (op) {
      case sym("lbl"):
      case sym("movz"):
      case sym("movn"):
      case sym("mov-rr"):
      case sym("ldp-post"):
      case sym("nop"):
      case sym("adr-ldr-x"):
      case sym("adr-lbl"):
      case sym("adr-lbl-add"):
      {
        return true;
      }
      default:
      {
        return null;
      }
    }
  })())) {
    return xcaPureTailP(c, al_wrap((i + 1n)), al_wrap((n + 1n)));
  } else if (((al_eq(op, sym("ldur-x")) || al_eq(op, sym("ldr-x"))) &&
    (al === 4n) &&
    (al_equal(nth(2n, ins), 29n) || al_equal(nth(2n, ins), 31n)))) {
    return xcaPureTailP(c, al_wrap((i + 1n)), al_wrap((n + 1n)));
  } else if ((al_eq(op, sym("ldp-off")) &&
    (al === 5n) &&
    (al_equal(nth(3n, ins), 29n) || al_equal(nth(3n, ins), 31n)))) {
    return xcaPureTailP(c, al_wrap((i + 1n)), al_wrap((n + 1n)));
  } else if ((al_eq(op, sym("str-x")) &&
    (al === 4n) &&
    al_equal(nth(1n, ins), 31n) &&
    al_equal(nth(2n, ins), 28n))) {
    return xcaPureTailP(c, al_wrap((i + 1n)), al_wrap((n + 1n)));
  } else if ((al_eq(op, sym("b")) && (al === 2n) && al_truthy(xcbLocalTgtP(c, nth(1n, ins))))) {
    return xcaPureTailP(c, ((c.get("lmap") ?? null).get(nth(1n, ins)) ?? null), al_wrap((n + 1n)));
  } else {
    return null;
  }
}

/** Control result of a conditional branch given its decision (local edge or external tail/trap via xca-tail). */
/** @param {XaiCfgMap} c @param {bigint} idx @param {bigint} dec */
function xcaCondOut(c, sts, idx, dec, tgt) {
  const local = xcbLocalTgtP(c, tgt);
  const st = head(sts);
  if ((dec === 0n)) {
    return [c, st, 0n, null];
  } else if ((al_truthy(local) && (dec === 1n))) {
    return [c, tail(sts), 2n, ((c.get("lmap") ?? null).get(tgt) ?? null)];
  } else if (al_truthy(local)) {
    return [xcbPropagate(c, ((c.get("lmap") ?? null).get(tgt) ?? null), tail(sts)), st, 0n, null];
  } else if (stringp(tgt)) {
    return [xcaTail(c, tail(sts), tgt, idx), st, ((dec === 1n) ? 3n : 0n), null];
  } else {
    return [xctViol(c, (xcbWhere(c, idx) + ": branch to unknown label " + al_str(tgt))), st, 3n, null];
  }
}

/** Decision of cbz/cbnz (zero test) or tbz/tbnz (bit test) on abstract value v: 1 taken, 0 not taken, -1 unknown. */
/** @param {bigint} bit @returns {bigint} */
function xcaTestDecide(op, v, bit) {
  const z = ((al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz"))) ? ((al_truthy(xctKnownP(v)) && (xctKo(v) === 0n)) ? 1n : ((!(xctKo(v) === 0n)) ? 0n : -1n)) : ((bit < 16n) ? ((((xctKz(v) >> (bit & 63n)) & 1n) === 1n) ? 1n : ((((xctKo(v) >> (bit & 63n)) & 1n) === 1n) ? 0n : -1n)) : (al_truthy(xctHz(v)) ? 1n : -1n)));
  if ((z < 0n)) {
    return -1n;
  } else if ((al_eq(op, sym("cbz")) || al_eq(op, sym("tbz")))) {
    return z;
  } else {
    return al_wrap((1n - z));
  }
}

/**
 * Conditional branches (b.cond, cbz/cbnz, tbz/tbnz): decided conditions prune an edge; an undecided secret condition
 * is a sink unless the function result is declassified and both successors are pure result-selection tails.
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcaStepCond(c, st, ins, idx) {
  const op = head(ins);
  const al = xavListLen(ins);
  const bc = al_eq(op, sym("bcond"));
  const tb = (al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz")));
  const ok = (al_truthy(bc) ? (al_bool((al === 3n)) && (stringp(nth(1n, ins)) && al_bool((!(nth(2n, ins) === null))))) : (al_truthy(tb) ? (
    (al === 4n)
      ? (
        al_truthy(xcaRegOkP(nth(1n, ins)))
          ? (al_truthy(xcaImmOkP(nth(2n, ins), 0n, 63n)) ? al_bool((!(nth(3n, ins) === null))) : null)
          : null
      )
      : null
  ) : (
    (al === 3n)
      ? (al_truthy(xcaRegOkP(nth(1n, ins))) ? al_bool((!(nth(2n, ins) === null))) : null)
      : null
  )));
  if ((!al_truthy(ok))) {
    return [xctViol(
      c,
      (xcbWhere(c, idx) + ": invalid AArch64 branch operand in " + al_str(op) + " (fail closed)")
    ), st, 3n, null];
  } else {
    const fl = xcbFlags(st);
    const v = (al_truthy(bc) ? null : xcaRz(st, nth(1n, ins)));
    const dec = (
      al_truthy(bc)
        ? xcaDecide(nth(1n, ins), al_at(fl, 1n))
        : xcaTestDecide(op, v, (al_truthy(tb) ? nth(2n, ins) : 0n))
    );
    const tgt = nth((al_truthy(tb) ? 3n : 2n), ins);
    const secret = (al_truthy(bc) ? al_at(fl, 0n) : xctS(v));
    const local = xcbLocalTgtP(c, tgt);
    const sel = (
      al_truthy(local)
        ? (
          al_truthy(xctDeclassP(c, (c.get("fnname") ?? null)))
            ? (
              al_truthy(xcaPureTailP(c, ((c.get("lmap") ?? null).get(tgt) ?? null), 0n))
                ? xcaPureTailP(c, al_wrap((idx + 1n)), 0n)
                : null
            )
            : null
        )
        : null
    );
    const c1 = (((dec >= 0n) || (!al_truthy(secret)) || al_truthy(sel)) ? c : (al_truthy(bc) ? xctViol(
      c,
      (xcbWhere(c, idx) + ": b." + al_str(nth(1n, ins)) + " on secret NZCV flags (secret branch)")
    ) : xctViol(
      c,
      (xcbWhere(c, idx) + ": " + al_str(op) + " on secret register x" + al_str(nth(1n, ins)) + " (secret branch)")
    )));
    const sg = (
      (!al_truthy(secret))
        ? (
          al_truthy(tb)
            ? (al_bool((nth(2n, ins) === 63n)) && al_bool((!(xcbVn(st, nth(1n, ins)) === null))))
            : null
        )
        : null
    );
    const sp = xcaSp(st);
    const sts = (al_truthy(bc) ? xcbEdgeStates(st, sp, xcaCc(nth(1n, ins)), fl) : ((al_truthy(sg) && al_eq(op, sym("tbnz"))) ? cons(xcbSgnRefine(st, sp, xcbVn(st, nth(1n, ins))), st) : (al_truthy(sg) ? cons(st, xcbSgnRefine(st, sp, xcbVn(st, nth(1n, ins)))) : cons(st, st))));
    return xcaCondOut(c1, sts, idx, dec, tgt);
  }
}

/**
 * Unconditional and indirect transfers: b (local or tail), ret (balanced sp), br through a public register to every
 * target of the function's jump-table manifest, blr and secret targets (fail closed), brk (trap stop).
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcaStepJmp(c, st, ins, idx) {
  const op = head(ins);
  const al = xavListLen(ins);
  if (al_eq(op, sym("ret"))) {
    if ((!(al === 1n))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": malformed AArch64 ret instruction (fail closed)")), st, 3n, null];
    } else if (al_truthy(xctS(xcaRz(st, 30n)))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": ret on secret link register x30")), st, 3n, null];
    } else if (((!(xcaSp(st) === null)) && (xcaSp(st) === 0n))) {
      return [xcbAddExit(c, st), st, 3n, null];
    } else {
      return [xctViol(c, (xcbWhere(c, idx) + ": ret with unbalanced or untracked stack (fail closed)")), st, 3n, null];
    }
  } else if (al_eq(op, sym("b"))) {
    const tgt = nth(1n, ins);
    if ((!((al === 2n) && (!(tgt === null))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": malformed AArch64 b instruction (fail closed)")), st, 3n, null];
    } else if (al_truthy(xcbLocalTgtP(c, tgt))) {
      return [c, st, 2n, ((c.get("lmap") ?? null).get(tgt) ?? null)];
    } else if (stringp(tgt)) {
      return [xcaTail(c, st, tgt, idx), st, 3n, null];
    } else {
      return [xctViol(c, (xcbWhere(c, idx) + ": jump to unknown target " + al_str(tgt) + " (fail closed)")), st, 3n, null];
    }
  } else if (al_eq(op, sym("brk"))) {
    if (((al === 2n) && al_truthy(xcaImmOkP(nth(1n, ins), 0n, 65535n)))) {
      return [c, st, 3n, null];
    } else {
      return [xctViol(c, (xcbWhere(c, idx) + ": malformed AArch64 brk instruction (fail closed)")), st, 3n, null];
    }
  } else if ((al_eq(op, sym("br")) || al_eq(op, sym("blr")))) {
    if ((!((al === 2n) && al_truthy(xcaRegOkP(nth(1n, ins)))))) {
      return [xctViol(
        c,
        (xcbWhere(c, idx) + ": invalid AArch64 target register in " + al_str(op) + " (fail closed)")
      ), st, 3n, null];
    } else if (al_truthy(xctS(xcaRz(st, nth(1n, ins))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": indirect " + al_str(op) + " on secret target register")), st, 3n, null];
    } else if (al_eq(op, sym("blr"))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": indirect blr (unaudited control transfer, fail closed)")), st, 3n, null];
    } else {
      const tlbl = xcbJttOf(st, nth(1n, ins));
      const js = (
        ((tlbl === null) ||
          al_truthy((c.get("unkwr") ?? null)) ||
          (c.get("store") ?? null).has(("g:" + tlbl)))
          ? null
          : xcbJtblIdxsFor(c, tlbl)
      );
      if ((al_eq(js, sym("bad")) || (js === null))) {
        return [xctViol(c, (xcbWhere(c, idx) + ": indirect br without audited jump table (fail closed)")), st, 3n, null];
      } else {
        return [xavListFold(
          ((acc, j) => {
            return xcbPropagate(acc, j, st);
          }),
          c,
          js
        ), st, 3n, null];
      }
    }
  } else {
    return [xctViol(c, (xcbWhere(c, idx) + ": malformed branch")), st, 3n, null];
  }
}

/**
 * Dispatch one AArch64 MIR instruction: (values c st ctl tgt) as in xcb-step. Unmodeled opcodes fail closed, and so
 * does any write that changes x28: the runtime reaches its thread control block through x28 (compiled code never
 * writes it), so a helper called after a rewrite would read and write thread state the model never sees.
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcaStep(c, st, ins, idx) {
  const [c2, st2, ctl, tgt] = xcaStepOp(c, st, ins, idx);
  if (((st2 === null) || al_truthy(xctSameP(xcbReg(st, 28n), xcbReg(st2, 28n))))) {
    return [c2, st2, ctl, tgt];
  } else {
    return [xctViol(c2, (xcbWhere(c, idx) + ": write to the TCB register x28 (fail closed)")), st2, ctl, tgt];
  }
}

/** Per-opcode dispatch of xca-step. */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcaStepOp(c, st, ins, idx) {
  const op = ((xavListLen(ins) >= 1n) ? head(ins) : null);
  if ((!symbolp(op))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": malformed AArch64 MIR instruction")), st, 3n, null];
  } else if (al_eq(op, sym("align32"))) {
    if (((idx === 0n) && (xavListLen(ins) === 1n))) {
      return [c, st, 0n, null];
    } else {
      return [xctViol(c, (xcbWhere(c, idx) + ": invalid AArch64 align32 placement or arity (fail closed)")), st, 3n, null];
    }
  } else if (al_truthy(xcaNopP(op))) {
    return [c, st, 0n, null];
  } else if (al_truthy(xcaAluOpP(op))) {
    return xcaStepAlu(c, st, ins, idx);
  } else if (al_truthy(xcaAddiOpP(op))) {
    return xcaStepAddi(c, st, ins, idx);
  } else if (al_truthy((() => {
    switch (op) {
      case sym("and-bm"):
      case sym("orr-bm"):
      case sym("eor-bm"):
      case sym("and-bm0"):
      case sym("orr-bm0"):
      case sym("eor-bm0"):
      {
        return true;
      }
      default:
      {
        return null;
      }
    }
  })())) {
    return xcaStepBm(c, st, ins, idx);
  } else if (al_truthy((() => {
    switch (op) {
      case sym("movz"):
      case sym("movn"):
      case sym("movk"):
      {
        return true;
      }
      default:
      {
        return null;
      }
    }
  })())) {
    return xcaStepMovw(c, st, ins, idx);
  } else if (al_eq(op, sym("mov-rr"))) {
    return xcaStepMov(c, st, ins, idx);
  } else if ((al_eq(op, sym("ubfm")) || al_eq(op, sym("sbfm")))) {
    return xcaStepBfm(c, st, ins, idx);
  } else if (al_truthy((() => {
    switch (op) {
      case sym("ror-i32"):
      case sym("ror-i64"):
      case sym("clz"):
      case sym("rbit"):
      case sym("rev"):
      case sym("rev32"):
      {
        return true;
      }
      default:
      {
        return null;
      }
    }
  })())) {
    return xcaStepBits(c, st, ins, idx);
  } else if (al_truthy(xcaMulOpP(op))) {
    return xcaStepMul(c, st, ins, idx);
  } else if (al_truthy(xcaCmpOpP(op))) {
    return xcaStepCmp(c, st, ins, idx);
  } else if (al_truthy((() => {
    switch (op) {
      case sym("csel"):
      case sym("csinc"):
      case sym("csinv"):
      case sym("csneg"):
      case sym("cset"):
      {
        return true;
      }
      default:
      {
        return null;
      }
    }
  })())) {
    return xcaStepCsel(c, st, ins, idx);
  } else if (al_truthy(xcaMemOpP(op))) {
    return xcaStepMem(c, st, ins, idx);
  } else if (al_truthy((() => {
    switch (op) {
      case sym("stp-pre"):
      case sym("ldp-post"):
      case sym("stp-off"):
      case sym("ldp-off"):
      case sym("stp-d-off"):
      case sym("ldp-d-off"):
      case sym("stp-q-off"):
      case sym("ldp-q-off"):
      {
        return true;
      }
      default:
      {
        return null;
      }
    }
  })())) {
    return xcaStepPair(c, st, ins, idx);
  } else if (al_truthy((() => {
    switch (op) {
      case sym("adr-lbl"):
      case sym("adr-lbl-add"):
      case sym("adr-ldr-x"):
      case sym("adr-str-x"):
      {
        return true;
      }
      default:
      {
        return null;
      }
    }
  })())) {
    return xcaStepAdr(c, st, ins, idx);
  } else if (al_eq(op, sym("bl"))) {
    return xcaStepCall(c, st, ins, idx);
  } else if (al_truthy((() => {
    switch (op) {
      case sym("bcond"):
      case sym("cbz"):
      case sym("cbnz"):
      case sym("tbz"):
      case sym("tbnz"):
      {
        return true;
      }
      default:
      {
        return null;
      }
    }
  })())) {
    return xcaStepCond(c, st, ins, idx);
  } else if (al_truthy((() => {
    switch (op) {
      case sym("b"):
      case sym("ret"):
      case sym("br"):
      case sym("blr"):
      case sym("brk"):
      {
        return true;
      }
      default:
      {
        return null;
      }
    }
  })())) {
    return xcaStepJmp(c, st, ins, idx);
  } else if (al_truthy(xcaSimdOpP(op))) {
    return xcaStepSimd(c, st, ins, idx);
  } else {
    return [xctViol(c, (xcbWhere(c, idx) + ": unmodeled AArch64 MIR opcode " + al_str(op) + " (fail closed)")), st, 3n, null];
  }
}

/** Barriers, hints, entry alignment and labels: no data or control effect on the taint state. */
/** @returns {boolean} */
function xcaNopP(op) {
  switch (op) {
    case sym("lbl"):
    case sym("nop"):
    case sym("align32"):
    case sym("dmb-ish"):
    case sym("dmb-ishld"):
    case sym("dmb-oshld"):
    case sym("dmb-osh"):
    case sym("dsb-ish"):
    case sym("dsb-sy"):
    case sym("isb"):
    case sym("yield"):
    case sym("clrex"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Register ALU mnemonics handled by xca-step-alu. */
/** @returns {boolean} */
function xcaAluOpP(op) {
  switch (op) {
    case sym("add-r"):
    case sym("adds-r"):
    case sym("sub-r"):
    case sym("subs-r"):
    case sym("and-r"):
    case sym("bic-r"):
    case sym("orr-r"):
    case sym("eor-r"):
    case sym("orn-r"):
    case sym("mvn-r"):
    case sym("neg-r"):
    case sym("add-ext"):
    case sym("sub-ext"):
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
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Immediate add/sub mnemonics handled by xca-step-addi. */
/** @returns {boolean} */
function xcaAddiOpP(op) {
  switch (op) {
    case sym("add-i"):
    case sym("add-i12"):
    case sym("sub-i"):
    case sym("sub-i12"):
    case sym("adds-i"):
    case sym("adds-i12"):
    case sym("subs-i"):
    case sym("subs-i12"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Multiply/divide/variable-shift/CRC mnemonics handled by xca-step-mul. */
/** @returns {boolean} */
function xcaMulOpP(op) {
  switch (op) {
    case sym("mul"):
    case sym("madd"):
    case sym("msub"):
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
    case sym("crc32cb"):
    case sym("crc32ch"):
    case sym("crc32cw"):
    case sym("crc32cx"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Compare/test mnemonics handled by xca-step-cmp. */
/** @returns {boolean} */
function xcaCmpOpP(op) {
  switch (op) {
    case sym("cmp-i"):
    case sym("cmp-i12"):
    case sym("cmn-i"):
    case sym("cmn-i12"):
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
    case sym("tst-bm"):
    case sym("tst-bm0"):
    case sym("ccmp-i"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Single-register load/store mnemonics handled by xca-step-mem (exclusive and LSE atomics are not modeled). */
/** @returns {boolean} */
function xcaMemOpP(op) {
  switch (op) {
    case sym("ldur-x"):
    case sym("stur-x"):
    case sym("ldur-w"):
    case sym("stur-w"):
    case sym("ldursw-x"):
    case sym("ldur-h"):
    case sym("stur-h"):
    case sym("ldursh-x"):
    case sym("ldur-b"):
    case sym("stur-b"):
    case sym("ldursb-x"):
    case sym("ldur-d"):
    case sym("stur-d"):
    case sym("ldur-s"):
    case sym("stur-s"):
    case sym("ldur-q"):
    case sym("stur-q"):
    case sym("ldr-x"):
    case sym("str-x"):
    case sym("ldr-w"):
    case sym("str-w"):
    case sym("ldrsw-x"):
    case sym("ldr-h"):
    case sym("str-h"):
    case sym("ldrsh-x"):
    case sym("ldr-b"):
    case sym("str-b"):
    case sym("ldrsb-x"):
    case sym("ldr-d"):
    case sym("str-d"):
    case sym("ldr-s"):
    case sym("str-s"):
    case sym("ldr-q"):
    case sym("str-q"):
    case sym("ldr-rx"):
    case sym("str-rx"):
    case sym("ldr-rw"):
    case sym("str-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rh"):
    case sym("str-rh"):
    case sym("ldrsh-rx"):
    case sym("ldr-rb"):
    case sym("str-rb"):
    case sym("ldrsb-rx"):
    case sym("ldr-rd"):
    case sym("str-rd"):
    case sym("ldr-rs"):
    case sym("str-rs"):
    case sym("ldr-rq"):
    case sym("str-rq"):
    case sym("ldar-x"):
    case sym("stlr-x"):
    case sym("ldar-w"):
    case sym("stlr-w"):
    case sym("ldar-h"):
    case sym("stlr-h"):
    case sym("ldar-b"):
    case sym("stlr-b"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** FP/SIMD mnemonics handled by xca-step-simd. */
/** @returns {boolean} */
function xcaSimdOpP(op) {
  return al_or(
    xcaFloatOpP(op),
    () => (() => {
      switch (op) {
        case sym("fmov-dd"):
        case sym("fmov-dx"):
        case sym("fmov-xd"):
        case sym("fmov-ss"):
        case sym("fmov-sx"):
        case sym("fmov-xs"):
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
        case sym("v-orr"):
        case sym("v-and"):
        case sym("v-eor"):
        case sym("v-bsl"):
        case sym("v-mov"):
        case sym("v-sxtl"):
        case sym("v-ushr"):
        case sym("v-usra"):
        case sym("v-addv"):
        case sym("v-sminv"):
        case sym("v-smaxv"):
        case sym("v-addp-d"):
        case sym("v-dup-gpr"):
        case sym("v-dup-elt"):
        case sym("v-dup-s"):
        case sym("v-dup-d"):
        case sym("v-movi0"):
        case sym("v-umov-b"):
        case sym("v-umov-h"):
        case sym("v-umov-s"):
        case sym("v-umov-d"):
        case sym("v-smov-b"):
        case sym("v-smov-h"):
        case sym("v-smov-s"):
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
        case sym("v-sdot-s4"):
        case sym("v-smull-h8"):
        case sym("v-smull2-h8"):
        case sym("v-smull-s4"):
        case sym("v-smull2-s4"):
        case sym("v-addp-s4"):
        case sym("v-saddlp-s4"):
        case sym("v-zip1-d"):
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })()
  );
}

/**
 * Entry register file: integer arguments in x0..x7 and FP arguments in v0..v7 (keys 32..39) according to AIR-L
 * parameter types (positional GPRs when ps is nil); x28 is TC, x27 is pinned heap, sp at offset 0, caller-owned
 * NZCV flags start secret/undefined, "tcself" ([x28, #0] holds the TCB address) and an empty "sbfree" set.
 */
/** @param {readonly unknown[]} avs */
function xcaEntryState(avs, ps) {
  const regs = xcaEntryPubLoop(0n, new Map());
  const regs2 = xcbBindTypedArgs(
    regs,
    [0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n],
    [32n, 33n, 34n, 35n, 36n, 37n, 38n, 39n],
    ps,
    avs
  );
  return [
    mapPut(mapPut(mapPut(mapPut(mapPut(regs2, 27n, xctHpEntryAv()), 28n, xcaTcAv()), 31n, xctMk(null, 0n, 0n, null, null, null, 0n)), "tcself", xcaTcAv()), "sbfree", xcbSbfree0()),
    [true, null, null],
    new Map(),
    new Map()
  ];
}

/** Public values for register keys k..63. */
/** @param {bigint} k @param {XctAmap} m @returns {XctAmap} */
function xcaEntryPubLoop(k, m) {
  if ((k >= 64n)) {
    return m;
  } else {
    return xcaEntryPubLoop(al_wrap((k + 1n)), mapPut(m, k, xctPub()));
  }
}

