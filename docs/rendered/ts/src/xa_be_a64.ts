// [Alien pure view (ts) | 133 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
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
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** List of AArch64 register names, labels, or symbol strings. */
export type XaBeA64StrList = readonly string[];

/** List of 64-bit integer register IDs, offsets, or immediates for AArch64 codegen. */
export type XaBeA64I64List = readonly bigint[];

/** Pair of 64-bit integers representing AArch64 offsets, bounds, or register pairs. */
export type XaBeA64I64Pair = [bigint, bigint];

/** Map from integer vreg or slot indices to 64-bit stack frame offsets. */
export type XaBeA64SlotMap = ReadonlyMap<bigint, bigint>;

/** Association list pairing physical register names with saved stack offsets. */
export type XaBeA64RegOffList = readonly [string, bigint][];

/** List of integer register-ID pairs used for AArch64 `stp`/`ldp` pair grouping. */
export type XaBeA64RegPairList = readonly [bigint, bigint][];

/** Generic association list mapping keys of type `k` to values of type `v`. */
export type XaBeA64Alist<K, V> = readonly [K, V][];

/**
 * Check whether a signed integer fits in Alien's 61-bit tagged fixnum range
 * ([-2^60, 2^60 - 1]) so immediate constants avoid heap bigint boxing.
 */
export function xaBeA64FixnumFits(n: unknown): unknown {
  return (al_bool((n >= -1152921504606846976n)) && al_bool((n <= 1152921504606846975n)));
}

/** Check whether a signed integer fits in signed 32-bit range ([-2^31, 2^31 - 1]). */
export function xaBeA64I32Fits(n: unknown): unknown {
  return (al_bool((n >= -2147483648n)) && al_bool((n <= 2147483647n)));
}

/**
 * Round a non-negative integer up to the next multiple of `align` (used for
 * 16B stack frames, 64KiB ELF segments, and static data object alignment).
 */
export function xaBeA64AlignUp(n: bigint, align: bigint): bigint {
  if (((align <= 1n) || (n <= 0n))) {
    if ((n < 0n)) {
      return 0n;
    } else {
      return n;
    }
  } else {
    const rem = al_mod(n, align);
    if (al_equal(rem, 0n)) {
      return n;
    } else {
      return (n + (align - rem));
    }
  }
}

/** Return the larger of two fixnums; used to compute peak frame staging slots. */
export function xaBeA64Max2(a: bigint, b: bigint): bigint {
  if ((a >= b)) {
    return a;
  } else {
    return b;
  }
}

/** Fast O(1) AIR opcode symbol extractor avoiding string allocation when already a symbol. */
export function xaBeA64OpSym(op: unknown): unknown {
  if (symbolp(op)) {
    return op;
  } else if (stringp(op)) {
    return stringToSymbol(op);
  } else {
    return stringToSymbol(al_str(op));
  }
}

/** Fast AIR opcode string extractor using zero-alloc `symbol-to-string` when already a symbol. */
export function xaBeA64OpStr(op: unknown): unknown {
  if (stringp(op)) {
    return op;
  } else if (symbolp(op)) {
    return symbolToString(op);
  } else {
    return al_str(op);
  }
}

/** Structural list membership predicate used for forbidden-register filtering and selftests. */
export function xaBeA64InListP<A>(x: A, xs: readonly A[]): boolean {
  if ((xs === null)) {
    return null;
  } else if (al_equal(x, head(xs))) {
    return true;
  } else {
    return xaBeA64InListP(x, tail(xs));
  }
}

/** Tail-recursive helper concatenating diagnostic entries with "; " separators. */
export function xaBeA64JoinErrsLoop(errs: unknown, acc: unknown): unknown {
  if ((errs === null)) {
    return acc;
  } else if (pairp(errs)) {
    const s = (stringp(head(errs)) ? head(errs) : formatSexp(head(errs)));
    return xaBeA64JoinErrsLoop(tail(errs), (al_equal(acc, "") ? s : xaCat3(acc, "; ", s)));
  } else {
    if (stringp(errs)) {
      return errs;
    } else {
      return formatSexp(errs);
    }
  }
}

/** Format a list of verifier or IR-checker error values into a single message string. */
export function xaBeA64JoinErrs(errs: unknown): unknown {
  return xaBeA64JoinErrsLoop(errs, "");
}

/** Decode an ASCII hex character ('0'-'9', 'a'-'f', 'A'-'F') to 0..15, or -1. */
export function xaBeA64HexDigit(cc: bigint): bigint {
  if (((cc >= 48n) && (cc <= 57n))) {
    return al_wrap((cc - 48n));
  } else if (((cc >= 97n) && (cc <= 102n))) {
    return al_wrap((10n + al_wrap((cc - 97n))));
  } else if (((cc >= 65n) && (cc <= 70n))) {
    return al_wrap((10n + al_wrap((cc - 65n))));
  } else {
    return -1n;
  }
}

/** Tail-recursively parse hexadecimal digits into an unsigned integer accumulator. */
export function xaBeA64ParseHexLoop(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const d = xaBeA64HexDigit(al_at(s, i));
    if ((d < 0n)) {
      return acc;
    } else {
      return xaBeA64ParseHexLoop(s, al_wrap((i + 1n)), n, ((acc * 16n) + d));
    }
  }
}

/** Reinterpret an unsigned 64-bit value above INT64_MAX as a signed two's-complement i64. */
export function xaBeA64U64ToI64(u: unknown): unknown {
  if ((u > 9223372036854775807n)) {
    return (u - 18446744073709551616n);
  } else {
    return u;
  }
}

/** Parse a "0x..." float bit-pattern literal into a signed 64-bit integer. */
export function xaBeA64ParseHexI64(s: unknown): unknown {
  return xaBeA64U64ToI64(xaBeA64ParseHexLoop(s, 2n, al_len(s), 0n));
}

/** Map symbolic IEEE-754 special literals (+inf, -inf, nan) to their signed 64-bit encodings. */
export function xaBeA64FloatSpecialBits(s: unknown): unknown {
  const low = stringDowncase(s);
  if ((al_equal(low, "inf") || al_equal(low, "+inf"))) {
    return 9218868437227405312n;
  } else if (al_equal(low, "-inf")) {
    return -4503599627370496n;
  } else if (al_equal(low, "nan")) {
    return 9221120237041090560n;
  } else {
    return null;
  }
}

/** Push vector elements in reverse index order onto the quote-normalizer work stack. */
export function xaBeA64NormQvalPushVec(v: unknown, i: unknown, n: unknown, stk: unknown): unknown {
  if ((i < 0n)) {
    return stk;
  } else {
    return xaBeA64NormQvalPushVec(v, al_wrap((i - 1n)), n, cons([sym("eval"), al_vec_ref(v, i)], stk));
  }
}

/** Convert a compile-time map literal into an association list for quote initialization. */
export function xaBeA64NormQvalMapAlist<Tk, Tv>(ks: readonly Tk[], m: ReadonlyMap<Tk, Tv>, acc: XaBeA64Alist<Tk, Tv>): XaBeA64Alist<Tk, Tv> {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const k = head(ks);
    return xaBeA64NormQvalMapAlist(tail(ks), m, cons(cons(k, (m.get(k) ?? null)), acc));
  }
}

/**
 * Iterative stack machine rewriting nested vectors and maps in quoted AIR data
 * into tagged __xa_vec_lit / __xa_map_lit lists for module quote interning.
 */
export function xaBeA64NormQvalLoop(stk: unknown, valstk: unknown): unknown {
  if ((stk === null)) {
    if (pairp(valstk)) {
      return head(valstk);
    } else {
      return null;
    }
  } else {
    const cmd = head(stk);
    const rem = tail(stk);
    const tag = head(cmd);
    if (al_eq(tag, sym("eval"))) {
      const x = nth(1n, cmd);
      if (mapp(x)) {
        const alist = xaBeA64NormQvalMapAlist(mapKeys(x), x, null);
        return xaBeA64NormQvalLoop(cons([sym("eval"), alist], cons([sym("mkmap")], rem)), valstk);
      } else if (vecp(x)) {
        const n = al_len(x);
        return xaBeA64NormQvalLoop(xaBeA64NormQvalPushVec(x, al_wrap((n - 1n)), n, cons([sym("mkvec"), n], rem)), valstk);
      } else if (pairp(x)) {
        return xaBeA64NormQvalLoop(cons([sym("eval"), head(x)], cons([sym("eval"), tail(x)], cons([sym("mkcons")], rem))), valstk);
      } else {
        return xaBeA64NormQvalLoop(rem, cons(x, valstk));
      }
    } else if (al_eq(tag, sym("mkcons"))) {
      const d = head(valstk);
      const a = head(tail(valstk));
      return xaBeA64NormQvalLoop(rem, cons(cons(a, d), tail(tail(valstk))));
    } else if (al_eq(tag, sym("mkmap"))) {
      return xaBeA64NormQvalLoop(rem, cons(cons(sym("__xa_map_lit"), head(valstk)), tail(valstk)));
    } else if (al_eq(tag, sym("mkvec"))) {
      return xaBeA64NormQvalTake(nth(1n, cmd), rem, valstk, null);
    } else {
      return xaBeA64NormQvalLoop(rem, valstk);
    }
  }
}

/** Pop k normalized elements from the value stack and wrap them in a __xa_vec_lit list. */
export function xaBeA64NormQvalTake(k: unknown, rem: unknown, valstk: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return xaBeA64NormQvalLoop(rem, cons(cons(sym("__xa_vec_lit"), acc), valstk));
  } else {
    return xaBeA64NormQvalTake(al_wrap((k - 1n)), rem, tail(valstk), cons(head(valstk), acc));
  }
}

/** Normalize a quoted constant datum so xa-cmod-add-quote and init-qval can serialize it. */
export function xaBeA64NormQval(x: unknown): unknown {
  return xaBeA64NormQvalLoop([[sym("eval"), x]], null);
}

/** Resolve an AIR function name to its AArch64 code label, defaulting to "xfn_<name>". */
export function xaBeA64FnLbl(fname: unknown, fnLblMap: unknown): unknown {
  const h = ((fnLblMap === null) ? null : (fnLblMap.get(fname) ?? null));
  if ((h === null)) {
    return ("xfn_" + fname);
  } else {
    return nth(0n, h);
  }
}

/**
 * Resolve a function or __xa_b_ builtin name to its static closure label, keeping
 * builtin closures protected from user function-map overrides.
 */
export function xaBeA64CloLbl(fname: unknown, fnLblMap: unknown): unknown {
  if (((al_len(fname) >= 7n) && al_equal(al_sub(fname, 0n, 7n), "__xa_b_"))) {
    const bi = xaBuiltinInfo(al_sub(fname, 7n, al_len(fname)));
    if ((!(bi === null))) {
      return nth(2n, bi);
    } else {
      return null;
    }
  } else {
    const h = ((fnLblMap === null) ? null : (fnLblMap.get(fname) ?? null));
    if ((!(h === null))) {
      return nth(1n, h);
    } else {
      const bi = xaBuiltinInfo(fname);
      if ((!(bi === null))) {
        return nth(2n, bi);
      } else {
        return ("xclo_" + fname);
      }
    }
  }
}

/** Look up a compiled function's declared fixed arity in the label map, or -1. */
export function xaBeA64FnArity(fname: unknown, fnLblMap: unknown): unknown {
  const h = ((fnLblMap === null) ? null : (fnLblMap.get(fname) ?? null));
  if ((h === null)) {
    return -1n;
  } else {
    return nth(2n, h);
  }
}

/** Tail-recursively copy elements of a vector into a list. */
export function xaBeA64VecToListLoop<A>(v: readonly A[], i: bigint, n: bigint, acc: readonly A[]): readonly A[] {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaBeA64VecToListLoop(v, al_wrap((i + 1n)), n, cons(al_vec_ref(v, i), acc));
  }
}

/** Convert a vector datum into a list (passing lists through unchanged) for data emission. */
export function xaBeA64VecToList(v: unknown): unknown {
  if (vecp(v)) {
    return xaBeA64VecToListLoop(v, 0n, al_len(v), null);
  } else {
    return v;
  }
}

/** Map AArch64 (and x86-alias) condition code strings or 4-bit integers to ARMv8 cond nibble 0..15. */
export function xaBeA64CcCode(cc: unknown): unknown {
  if ((al_equal(cc, "eq") || al_equal(cc, "e"))) {
    return 0n;
  } else if (al_equal(cc, "ne")) {
    return 1n;
  } else if ((al_equal(cc, "cs") || al_equal(cc, "hs") || al_equal(cc, "ae"))) {
    return 2n;
  } else if ((al_equal(cc, "cc") || al_equal(cc, "lo") || al_equal(cc, "b"))) {
    return 3n;
  } else if ((al_equal(cc, "mi") || al_equal(cc, "s"))) {
    return 4n;
  } else if ((al_equal(cc, "pl") || al_equal(cc, "ns"))) {
    return 5n;
  } else if ((al_equal(cc, "vs") || al_equal(cc, "o"))) {
    return 6n;
  } else if ((al_equal(cc, "vc") || al_equal(cc, "no"))) {
    return 7n;
  } else if ((al_equal(cc, "hi") || al_equal(cc, "a"))) {
    return 8n;
  } else if ((al_equal(cc, "ls") || al_equal(cc, "be"))) {
    return 9n;
  } else if (al_equal(cc, "ge")) {
    return 10n;
  } else if ((al_equal(cc, "lt") || al_equal(cc, "l"))) {
    return 11n;
  } else if ((al_equal(cc, "gt") || al_equal(cc, "g"))) {
    return 12n;
  } else if (al_equal(cc, "le")) {
    return 13n;
  } else if (al_equal(cc, "al")) {
    return 14n;
  } else if (al_equal(cc, "nv")) {
    return 15n;
  } else if (numberp(cc)) {
    return (cc & 15n);
  } else {
    throw new Error(("Unknown AArch64 cond: " + al_str(cc)));
  }
}

/** Return the inverted ARMv8 condition mnemonic (used for fallthrough branches and far-branch widening). */
export function xaBeA64InvertCc(cc: unknown): unknown {
  switch (xaBeA64CcCode(cc)) {
    case 0n:
    {
      return "ne";
    }
    case 1n:
    {
      return "eq";
    }
    case 2n:
    {
      return "cc";
    }
    case 3n:
    {
      return "cs";
    }
    case 4n:
    {
      return "pl";
    }
    case 5n:
    {
      return "mi";
    }
    case 6n:
    {
      return "vc";
    }
    case 7n:
    {
      return "vs";
    }
    case 8n:
    {
      return "ls";
    }
    case 9n:
    {
      return "hi";
    }
    case 10n:
    {
      return "lt";
    }
    case 11n:
    {
      return "ge";
    }
    case 12n:
    {
      return "le";
    }
    case 13n:
    {
      return "gt";
    }
    case 14n:
    {
      return "nv";
    }
    case 15n:
    {
      return "al";
    }
    default:
    {
      return "ne";
    }
  }
}

/** Raise a formatted AArch64 encoder bounds error out-of-line so hot `chk-*` validators stay small enough to inline. */
// local
function xaBeA64ChkErr(pfx: unknown, what: unknown, v: unknown): unknown {
  throw new Error((pfx + (what + (": " + al_str(v)))));
}

/** Validate that a hardware register index is an integer in 0..31 before bit-packing. */
export function xaBeA64ChkReg31(r: unknown, what: unknown): unknown {
  if ((numberp(r) && (!f64p(r)) && (r >= 0n) && (r <= 31n))) {
    return r;
  } else {
    return xaBeA64ChkErr("Invalid AArch64 register for ", what, r);
  }
}

/** Bounds-check an unsigned immediate field against [0, max] during instruction encoding. */
export function xaBeA64ChkU(v: unknown, max_2: unknown, what: unknown): unknown {
  if ((numberp(v) && (v >= 0n) && (v <= max_2))) {
    return v;
  } else {
    return xaBeA64ChkErr("Invalid AArch64 ", what, v);
  }
}

/** Bounds-check a signed immediate field against [lo, hi] during instruction encoding. */
export function xaBeA64ChkS(v: unknown, lo: unknown, hi: unknown, what: unknown): unknown {
  if ((numberp(v) && (v >= lo) && (v <= hi))) {
    return v;
  } else {
    return xaBeA64ChkErr("Invalid AArch64 ", what, v);
  }
}

/** Mask an encoded AArch64 instruction word to 32 unsigned bits. */
export function xaBeA64U32(w: unknown): unknown {
  return (w & 4294967295n);
}

/** Encode a 64-bit move-wide instruction (MOVZ/MOVK/MOVN) with imm16 and 16-bit lane shift hw (0..3). */
export function xaBeA64MovwWord(base: unknown, rd: unknown, imm16: unknown, hw: unknown): unknown {
  return xaBeA64U32((base | (al_wrap((xaBeA64ChkU(hw, 3n, "movw hw") << 21n)) | (al_wrap((xaBeA64ChkU(imm16, 65535n, "movw imm16") << 5n)) | xaBeA64ChkReg31(rd, "movw rd")))));
}

/** Encode a standard 3-register ARMv8 data-processing/FP instruction word (rd, rn, rm). */
export function xaBeA64Dproc2Word(base: unknown, rd: unknown, rn: unknown, rm: unknown): unknown {
  return xaBeA64U32((base | (al_wrap((xaBeA64ChkReg31(rm, "rm") << 16n)) | (al_wrap((xaBeA64ChkReg31(rn, "rn") << 5n)) | xaBeA64ChkReg31(rd, "rd")))));
}

/** Encode a shifted 3-register ARMv8 ALU/logical instruction word (rd, rn, rm, shift 0..63). */
export function xaBeA64Dproc2ShWord(base: unknown, rd: unknown, rn: unknown, rm: unknown, sh: unknown): unknown {
  return xaBeA64U32((xaBeA64Dproc2Word(base, rd, rn, rm) | al_wrap((xaBeA64ChkU(sh, 63n, "shift") << 10n))));
}

/** Encode a 4-register ARMv8 multiply-accumulate instruction word (MADD/MSUB/FMADD: rd, rn, rm, ra). */
export function xaBeA64Dproc3Word(base: unknown, rd: unknown, rn: unknown, rm: unknown, ra: unknown): unknown {
  return xaBeA64U32((base | (al_wrap((xaBeA64ChkReg31(rm, "rm") << 16n)) | (al_wrap((xaBeA64ChkReg31(ra, "ra") << 10n)) | (al_wrap((xaBeA64ChkReg31(rn, "rn") << 5n)) | xaBeA64ChkReg31(rd, "rd"))))));
}

/** Encode an ARMv8 12-bit unsigned immediate ALU/load-store word (rd, rn, imm12). */
export function xaBeA64Imm12Word(base: unknown, rd: unknown, rn: unknown, imm12: unknown): unknown {
  return xaBeA64U32((base | (al_wrap((xaBeA64ChkU(imm12, 4095n, "imm12") << 10n)) | (al_wrap((xaBeA64ChkReg31(rn, "rn") << 5n)) | xaBeA64ChkReg31(rd, "rd")))));
}

/** Encode an ARMv8 logical-immediate or bitfield instruction word (N, immr, imms, rn, rd). */
export function xaBeA64BitmWord(base: unknown, rd: unknown, rn: unknown, n: unknown, immr: unknown, imms: unknown): unknown {
  return xaBeA64U32((base | (al_wrap(((n & 1n) << 22n)) | (al_wrap((xaBeA64ChkU(immr, 63n, "immr") << 16n)) | (al_wrap((xaBeA64ChkU(imms, 63n, "imms") << 10n)) | (al_wrap((xaBeA64ChkReg31(rn, "rn") << 5n)) | xaBeA64ChkReg31(rd, "rd")))))));
}

/** Encode an ARMv8 unscaled load/store (LDUR* /STUR*) with 9-bit signed byte offset [-256, 255]. */
export function xaBeA64LdstUnscaledWord(base: unknown, rt: unknown, rn: unknown, simm9: unknown): unknown {
  const s = xaBeA64ChkS(simm9, -256n, 255n, "simm9");
  return xaBeA64U32((base | (al_wrap(((s & 511n) << 12n)) | (al_wrap((xaBeA64ChkReg31(rn, "rn") << 5n)) | xaBeA64ChkReg31(rt, "rt")))));
}

/** Encode an ARMv8 register-offset load/store `[Xn, Xm, LSL #scale]` with S-bit scaling toggle (0 or 1, else raises). */
export function xaBeA64LdstRegWord(base: unknown, rt: unknown, rn: unknown, rm: unknown, sbit: unknown): unknown {
  return xaBeA64U32((base | (al_wrap((xaBeA64ChkReg31(rm, "rm") << 16n)) | (al_wrap((xaBeA64ChkU(sbit, 1n, "ldst-reg S bit") << 12n)) | (al_wrap((xaBeA64ChkReg31(rn, "rn") << 5n)) | xaBeA64ChkReg31(rt, "rt"))))));
}

/** Encode an ARMv8 unsigned scaled-offset load/store (LDR* /STR*), verifying alignment and imm12 range via bit-shifts. */
export function xaBeA64LdstScaledWord(base: unknown, rt: unknown, rn: unknown, off: unknown, scale: unknown): unknown {
  const lg = (() => {
    switch (scale) {
      case 1n:
      {
        return 0n;
      }
      case 2n:
      {
        return 1n;
      }
      case 4n:
      {
        return 2n;
      }
      case 8n:
      {
        return 3n;
      }
      case 16n:
      {
        return 4n;
      }
      default:
      {
        return -1n;
      }
    }
  })();
  const u = xaBeA64ChkU(off, ((lg >= 0n) ? al_wrap((4095n << (lg & 63n))) : (4095n * scale)), "scaled offset");
  if ((lg >= 0n)) {
    if ((!((u & al_wrap((scale - 1n))) === 0n))) {
      throw new Error(("Unaligned scaled offset: " + al_str(off)));
    } else {
      return xaBeA64Imm12Word(base, rt, rn, (u >> (lg & 63n)));
    }
  } else if ((!(al_mod(u, scale) === 0n))) {
    throw new Error(("Unaligned scaled offset: " + al_str(off)));
  } else {
    return xaBeA64Imm12Word(base, rt, rn, al_div(u, scale));
  }
}

/** Encode an ARMv8 64-bit register-pair load/store (STP/LDP pre, post, or signed offset) with simm7. */
export function xaBeA64PairWord(base: unknown, rt1: unknown, rt2: unknown, rn: unknown, simm7: unknown): unknown {
  const s = xaBeA64ChkS(simm7, -64n, 63n, "pair simm7");
  return xaBeA64U32((base | (al_wrap(((s & 127n) << 15n)) | (al_wrap((xaBeA64ChkReg31(rt2, "rt2") << 10n)) | (al_wrap((xaBeA64ChkReg31(rn, "rn") << 5n)) | xaBeA64ChkReg31(rt1, "rt1"))))));
}

/**
 * NEON (AdvSIMD) integer arrangement bits Q<<30 | size<<22 for `b8 b16 h4 h8 s2 s4 d2`; `d2-ok` is nil for the
 * ops that reserve 64-bit lanes (MUL, MLA). Raises on any other arrangement.
 */
export function xaBeA64VArrBits(arr: unknown, d2Ok: unknown): unknown {
  switch (arr) {
    case sym("b8"):
    {
      return 0n;
    }
    case sym("b16"):
    {
      return 1073741824n;
    }
    case sym("h4"):
    {
      return 4194304n;
    }
    case sym("h8"):
    {
      return 1077936128n;
    }
    case sym("s2"):
    {
      return 8388608n;
    }
    case sym("s4"):
    {
      return 1082130432n;
    }
    case sym("d2"):
    {
      if (al_truthy(d2Ok)) {
        return 1086324736n;
      } else {
        throw new Error("Invalid AArch64 NEON arrangement d2 for this op");
      }
    }
    default:
    {
      throw new Error(("Invalid AArch64 NEON arrangement: " + al_str(arr)));
    }
  }
}

/** NEON floating-point arrangement bits Q<<30 | sz<<22 for `s2 s4 d2` (bit 23 belongs to the FP opcode). */
export function xaBeA64VFpArrBits(arr: unknown): unknown {
  switch (arr) {
    case sym("s2"):
    {
      return 0n;
    }
    case sym("s4"):
    {
      return 1073741824n;
    }
    case sym("d2"):
    {
      return 1077936128n;
    }
    default:
    {
      throw new Error(("Invalid AArch64 NEON FP arrangement: " + al_str(arr)));
    }
  }
}

/** Element width in bits of a NEON arrangement symbol. */
export function xaBeA64VArrEbits(arr: unknown): unknown {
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
      throw new Error(("Invalid AArch64 NEON arrangement: " + al_str(arr)));
    }
  }
}

/** NEON across-lanes (ADDV/SMINV/SMAXV) arrangement bits: as xa-be-a64-v-arr-bits minus the reserved s2 and d2. */
export function xaBeA64VAcrossBits(arr: unknown): unknown {
  if (al_eq(arr, sym("s2"))) {
    throw new Error("Invalid AArch64 NEON across-lanes arrangement s2");
  } else {
    return xaBeA64VArrBits(arr, null);
  }
}

/**
 * Encode a NEON shift-by-immediate (USHR/USRA): immh:immb = 2*esize - shift for a shift of 1..esize bits; only
 * the Q bit of the arrangement is used (immh carries the element size).
 */
export function xaBeA64VShrWord(base: unknown, arr: unknown, rd: unknown, rn: unknown, sh: unknown): unknown {
  const eb = xaBeA64VArrEbits(arr);
  const s = xaBeA64ChkS(sh, 1n, eb, "NEON shift");
  const qbit = (xaBeA64VArrBits(arr, true) & 1073741824n);
  return xaBeA64Dproc2Word(((base | qbit) | al_wrap((al_wrap((al_wrap((2n * eb)) - s)) << 16n))), rd, rn, 0n);
}

/**
 * imm5 field of a NEON element copy (DUP/UMOV/SMOV): index << (log2(bytes) + 1) | 1 << log2(bytes), the index
 * ranging over one 128-bit register.
 */
export function xaBeA64VImm5(ebits: unknown, idx: unknown): unknown {
  const lg = (() => {
    switch (ebits) {
      case 8n:
      {
        return 0n;
      }
      case 16n:
      {
        return 1n;
      }
      case 32n:
      {
        return 2n;
      }
      case 64n:
      {
        return 3n;
      }
      default:
      {
        throw new Error("Invalid AArch64 NEON element width");
      }
    }
  })();
  return (al_wrap((xaBeA64ChkU(idx, al_wrap(((16n >> (lg & 63n)) - 1n)), "NEON lane index") << (al_wrap((lg + 1n)) & 63n))) | al_wrap((1n << (lg & 63n))));
}

/** Encode a NEON element copy word: base | imm5<<16 | Rn<<5 | Rd (imm5 occupies the 3-register Rm field). */
export function xaBeA64VCopyWord(base: unknown, ebits: unknown, rd: unknown, rn: unknown, idx: unknown): unknown {
  return xaBeA64Dproc2Word(base, rd, rn, xaBeA64VImm5(ebits, idx));
}

/** Look up a label's resolved virtual address in the assembler symbol table, enforcing code-label checks. */
export function xaBeA64LookupLbl(name: unknown, lbls: unknown, codeP: unknown): unknown {
  const info = ((lbls === null) ? null : (lbls.get(name) ?? null));
  if ((info === null)) {
    throw new Error(("Unknown AArch64 label: " + al_str(name)));
  } else if (pairp(info)) {
    if ((al_truthy(codeP) && (tail(info) === null))) {
      throw new Error(("AArch64 code label required: " + al_str(name)));
    } else {
      return head(info);
    }
  } else {
    return info;
  }
}

/** Encode a 2-instruction `ADRP rd, page; ADD rd, rd, #pageoff` PC-relative address sequence (±4 GiB). */
export function xaBeA64AdrpWordsAddr(rd: unknown, tgtVaddr: unknown, pcVaddr: unknown): unknown {
  const pcPage = (pcVaddr >> 12n);
  const tgtPage = (tgtVaddr >> 12n);
  const imm21 = (tgtPage - pcPage);
  const _chk = xaBeA64ChkS(imm21, -1048576n, 1048575n, "adrp imm21");
  const immlo = (imm21 & 3n);
  const immhi = ((imm21 >> 2n) & 524287n);
  const w0 = xaBeA64U32((2415919104n | (al_wrap((immlo << 29n)) | (al_wrap((immhi << 5n)) | xaBeA64ChkReg31(rd, "adrp rd")))));
  const __th_1 = (tgtVaddr & 4095n);
  const __th_2 = xaBeA64Imm12Word(2432696320n, rd, rd, __th_1);
  return cons(w0, __th_2);
}

/** Resolve a label address and encode its 2-word ADRP+ADD sequence relative to pc-vaddr. */
export function xaBeA64AdrpWords(rd: unknown, lbl: unknown, pcVaddr: unknown, lbls: unknown): unknown {
  return xaBeA64AdrpWordsAddr(rd, xaBeA64LookupLbl(lbl, lbls, null), pcVaddr);
}

/** Encode a 2-word `ADRP rd, page; ADD rd, rd, #(pageoff + addend)` for an 8B-aligned label and tag addend in 0..7. */
export function xaBeA64AdrpAddWordsAddr(rd: unknown, tgtVaddr: unknown, addend: unknown, pcVaddr: unknown): unknown {
  const _a = xaBeA64ChkU(addend, 7n, "adrp addend");
  const _al = (
    ((tgtVaddr & 7n) === 0n)
      ? true
      : (() => { throw new Error("Unaligned AArch64 adr-lbl-add target"); })()
  );
  const _r = (
    (numberp(rd) && (!f64p(rd)) && (rd >= 0n) && (rd <= 30n))
      ? rd
      : (() => { throw new Error(("Invalid AArch64 adr-lbl-add rd: " + al_str(rd))); })()
  );
  const pcPage = (pcVaddr >> 12n);
  const tgtPage = (tgtVaddr >> 12n);
  const imm21 = (tgtPage - pcPage);
  const _chk = xaBeA64ChkS(imm21, -1048576n, 1048575n, "adrp imm21");
  const immlo = (imm21 & 3n);
  const immhi = ((imm21 >> 2n) & 524287n);
  const w0 = xaBeA64U32((2415919104n | (al_wrap((immlo << 29n)) | (al_wrap((immhi << 5n)) | rd))));
  const w1 = xaBeA64Imm12Word(2432696320n, rd, rd, al_wrap(((tgtVaddr & 4095n) + addend)));
  return cons(w0, w1);
}

/** Resolve a label and encode its 2-word `ADRP + ADD #(pageoff + addend)` tagged-address sequence. */
export function xaBeA64AdrpAddWords(rd: unknown, lbl: unknown, addend: unknown, pcVaddr: unknown, lbls: unknown): unknown {
  return xaBeA64AdrpAddWordsAddr(rd, xaBeA64LookupLbl(lbl, lbls, null), addend, pcVaddr);
}

/** Encode a 2-word `ADRP rt, page; LDR rt, [rt, #pageoff]` for an 8B-aligned global label. */
export function xaBeA64AdrpLdrWordsAddr(rt: unknown, tgtVaddr: unknown, pcVaddr: unknown): unknown {
  const _al = (
    ((tgtVaddr & 7n) === 0n)
      ? true
      : (() => { throw new Error("Unaligned AArch64 adr-ldr-x target"); })()
  );
  const _r = (
    (numberp(rt) && (!f64p(rt)) && (rt >= 0n) && (rt <= 30n))
      ? rt
      : (() => { throw new Error(("Invalid AArch64 adr-ldr-x rt: " + al_str(rt))); })()
  );
  const pcPage = (pcVaddr >> 12n);
  const tgtPage = (tgtVaddr >> 12n);
  const imm21 = (tgtPage - pcPage);
  const _chk = xaBeA64ChkS(imm21, -1048576n, 1048575n, "adrp imm21");
  const immlo = (imm21 & 3n);
  const immhi = ((imm21 >> 2n) & 524287n);
  const w0 = xaBeA64U32((2415919104n | (al_wrap((immlo << 29n)) | (al_wrap((immhi << 5n)) | rt))));
  const w1 = xaBeA64LdstScaledWord(4181721088n, rt, rt, (tgtVaddr & 4095n), 8n);
  return cons(w0, w1);
}

/** Resolve an 8B-aligned label and encode its 2-word `ADRP + LDR` global load sequence. */
export function xaBeA64AdrpLdrWords(rt: unknown, lbl: unknown, pcVaddr: unknown, lbls: unknown): unknown {
  return xaBeA64AdrpLdrWordsAddr(rt, xaBeA64LookupLbl(lbl, lbls, null), pcVaddr);
}

/** Encode a 2-word `ADRP rd, page; STR rt, [rd, #pageoff]` for an 8B-aligned global label (`rt != rd`). */
export function xaBeA64AdrpStrWordsAddr(rt: unknown, rd: unknown, tgtVaddr: unknown, pcVaddr: unknown): unknown {
  const _al = (
    ((tgtVaddr & 7n) === 0n)
      ? true
      : (() => { throw new Error("Unaligned AArch64 adr-str-x target"); })()
  );
  const _r = (
    (numberp(rd) && (!f64p(rd)) && (rd >= 0n) && (rd <= 30n) && (!(al_equal(rt, rd))))
      ? rd
      : (() => { throw new Error(("Invalid AArch64 adr-str-x rd: " + al_str(rd))); })()
  );
  const pcPage = (pcVaddr >> 12n);
  const tgtPage = (tgtVaddr >> 12n);
  const imm21 = (tgtPage - pcPage);
  const _chk = xaBeA64ChkS(imm21, -1048576n, 1048575n, "adrp imm21");
  const immlo = (imm21 & 3n);
  const immhi = ((imm21 >> 2n) & 524287n);
  const w0 = xaBeA64U32((2415919104n | (al_wrap((immlo << 29n)) | (al_wrap((immhi << 5n)) | rd))));
  const w1 = xaBeA64LdstScaledWord(4177526784n, rt, rd, (tgtVaddr & 4095n), 8n);
  return cons(w0, w1);
}

/** Resolve an 8B-aligned label and encode its 2-word `ADRP + STR` global store sequence. */
export function xaBeA64AdrpStrWords(rt: unknown, rd: unknown, lbl: unknown, pcVaddr: unknown, lbls: unknown): unknown {
  return xaBeA64AdrpStrWordsAddr(rt, rd, xaBeA64LookupLbl(lbl, lbls, null), pcVaddr);
}

/** Encode an unconditional PC-relative branch (`B`/`BL`) from a 4-byte-aligned ±128 MiB byte delta. */
export function xaBeA64BranchDeltaWord(base: unknown, delta: unknown, lbl: unknown): unknown {
  if (((delta >= -134217728n) && (delta < 134217728n) && ((delta & 3n) === 0n))) {
    return xaBeA64U32((base | ((delta >> 2n) & 67108863n)));
  } else {
    throw new Error(("AArch64 branch target out of ±128MiB range: " + al_str(lbl)));
  }
}

/** Resolve a code label and encode a PC-relative `B` or `BL` instruction word. */
export function xaBeA64BranchWord(base: unknown, lbl: unknown, pcVaddr: unknown, lbls: unknown): unknown {
  const tgt = xaBeA64LookupLbl(lbl, lbls, true);
  return xaBeA64BranchDeltaWord(base, (tgt - pcVaddr), lbl);
}

/** Encode `B.<cond> label` within ARMv8's ±1 MiB signed imm19 branch range. */
export function xaBeA64BcondWord(cc: unknown, lbl: unknown, pcVaddr: unknown, lbls: unknown): unknown {
  const tgt = xaBeA64LookupLbl(lbl, lbls, true);
  const delta = (tgt - pcVaddr);
  const code = xaBeA64CcCode(cc);
  if (((delta >= -1048576n) && (delta < 1048576n) && ((delta & 3n) === 0n))) {
    return xaBeA64U32((1409286144n | (al_wrap((((delta >> 2n) & 524287n) << 5n)) | code)));
  } else {
    throw new Error(("AArch64 b.cond target out of ±1MiB range: " + al_str(lbl)));
  }
}

/**
 * Encode a widened 8-byte conditional branch (`B.!cond +8; B label`, or `B label; NOP` for AL/NV)
 * to reach targets beyond ±1 MiB up to ±128 MiB.
 */
export function xaBeA64BcondFarWords(cc: unknown, lbl: unknown, pcVaddr: unknown, lbls: unknown): unknown {
  const c = xaBeA64CcCode(cc);
  if ((c >= 14n)) {
    return cons(xaBeA64BranchWord(335544320n, lbl, pcVaddr, lbls), 3573751839n);
  } else {
    const inv = xaBeA64CcCode(xaBeA64InvertCc(cc));
    const w0 = xaBeA64U32((1409286144n | (al_wrap((2n << 5n)) | inv)));
    const w1 = xaBeA64BranchWord(335544320n, lbl, (pcVaddr + 4n), lbls);
    return cons(w0, w1);
  }
}

/** Encode `CBZ`/`CBNZ Xt, label` within ARMv8's ±1 MiB signed imm19 range. */
export function xaBeA64CbzWord(isNz: unknown, rt: unknown, lbl: unknown, pcVaddr: unknown, lbls: unknown): unknown {
  const tgt = xaBeA64LookupLbl(lbl, lbls, true);
  const delta = (tgt - pcVaddr);
  const base = (al_truthy(isNz) ? 3036676096n : 3019898880n);
  const r = xaBeA64ChkReg31(rt, "cbz rt");
  if (((delta >= -1048576n) && (delta < 1048576n) && ((delta & 3n) === 0n))) {
    return xaBeA64U32((base | (al_wrap((((delta >> 2n) & 524287n) << 5n)) | r)));
  } else {
    throw new Error(("AArch64 cbz/cbnz target out of ±1MiB range: " + al_str(lbl)));
  }
}

/** Encode a widened 8-byte `CB(N)Z Xt, +8; B label` branch for targets beyond ±1 MiB. */
export function xaBeA64CbzFarWords(isNz: unknown, rt: unknown, lbl: unknown, pcVaddr: unknown, lbls: unknown): unknown {
  const invBase = (al_truthy(isNz) ? 3019898880n : 3036676096n);
  const r = xaBeA64ChkReg31(rt, "cbz rt");
  const w0 = xaBeA64U32((invBase | (al_wrap((2n << 5n)) | r)));
  const w1 = xaBeA64BranchWord(335544320n, lbl, (pcVaddr + 4n), lbls);
  return cons(w0, w1);
}

/** Encode `TBZ`/`TBNZ Xt, #bit, label` within ARMv8's ±32 KiB signed imm14 range. */
export function xaBeA64TbzWord(isNz: unknown, rt: unknown, bit: unknown, lbl: unknown, pcVaddr: unknown, lbls: unknown): unknown {
  const tgt = xaBeA64LookupLbl(lbl, lbls, true);
  const delta = (tgt - pcVaddr);
  const base = (al_truthy(isNz) ? 922746880n : 905969664n);
  const b = xaBeA64ChkU(bit, 63n, "tbz bit");
  const b5 = (b >> 5n);
  const b40 = (b & 31n);
  const r = xaBeA64ChkReg31(rt, "tbz rt");
  if (((delta >= -32768n) && (delta < 32768n) && ((delta & 3n) === 0n))) {
    return xaBeA64U32((base | (al_wrap((b5 << 31n)) | (al_wrap((b40 << 19n)) | (al_wrap((((delta >> 2n) & 16383n) << 5n)) | r)))));
  } else {
    throw new Error(("AArch64 tbz/tbnz target out of ±32KiB range: " + al_str(lbl)));
  }
}

/** Encode a widened 8-byte `TB(N)Z Xt, #bit, +8; B label` branch for targets beyond ±32 KiB. */
export function xaBeA64TbzFarWords(isNz: unknown, rt: unknown, bit: unknown, lbl: unknown, pcVaddr: unknown, lbls: unknown): unknown {
  const invBase = (al_truthy(isNz) ? 905969664n : 922746880n);
  const b = xaBeA64ChkU(bit, 63n, "tbz bit");
  const b5 = (b >> 5n);
  const b40 = (b & 31n);
  const r = xaBeA64ChkReg31(rt, "tbz rt");
  const w0 = xaBeA64U32((invBase | (al_wrap((b5 << 31n)) | (al_wrap((b40 << 19n)) | (al_wrap((2n << 5n)) | r)))));
  const w1 = xaBeA64BranchWord(335544320n, lbl, (pcVaddr + 4n), lbls);
  return cons(w0, w1);
}

/** Assemble one symbolic AArch64 IR instruction into its 32-bit little-endian ARMv8-A machine word. */
export function xaBeA64InstWord(ins: unknown, pcVaddr: unknown, lbls: unknown): unknown {
  const op = head(ins);
  const args = tail(ins);
  const a1 = (pairp(args) ? head(args) : null);
  const r1 = (pairp(args) ? tail(args) : null);
  const a2 = (pairp(r1) ? head(r1) : null);
  const r2 = (pairp(r1) ? tail(r1) : null);
  const a3 = (pairp(r2) ? head(r2) : null);
  const r3 = (pairp(r2) ? tail(r2) : null);
  const a4 = (pairp(r3) ? head(r3) : null);
  switch (op) {
    case sym("movz"):
    {
      return xaBeA64MovwWord(3531603968n, a1, a2, a3);
    }
    case sym("movk"):
    {
      return xaBeA64MovwWord(4068474880n, a1, a2, a3);
    }
    case sym("movn"):
    {
      return xaBeA64MovwWord(2457862144n, a1, a2, a3);
    }
    case sym("mov-rr"):
    {
      if (((a1 === 31n) || (a2 === 31n))) {
        return xaBeA64Imm12Word(2432696320n, a1, a2, 0n);
      } else {
        return xaBeA64Dproc2Word(2852126720n, a1, 31n, a2);
      }
    }
    case sym("add-r"):
    {
      return xaBeA64Dproc2Word(2332033024n, a1, a2, a3);
    }
    case sym("adds-r"):
    {
      return xaBeA64Dproc2Word(2868903936n, a1, a2, a3);
    }
    case sym("sub-r"):
    {
      return xaBeA64Dproc2Word(3405774848n, a1, a2, a3);
    }
    case sym("subs-r"):
    {
      return xaBeA64Dproc2Word(3942645760n, a1, a2, a3);
    }
    case sym("add-r-lsl"):
    {
      return xaBeA64Dproc2ShWord(2332033024n, a1, a2, a3, a4);
    }
    case sym("add-r-lsr"):
    {
      return xaBeA64Dproc2ShWord(2336227328n, a1, a2, a3, a4);
    }
    case sym("add-r-asr"):
    {
      return xaBeA64Dproc2ShWord(2340421632n, a1, a2, a3, a4);
    }
    case sym("sub-r-lsl"):
    {
      return xaBeA64Dproc2ShWord(3405774848n, a1, a2, a3, a4);
    }
    case sym("sub-r-lsr"):
    {
      return xaBeA64Dproc2ShWord(3409969152n, a1, a2, a3, a4);
    }
    case sym("sub-r-asr"):
    {
      return xaBeA64Dproc2ShWord(3414163456n, a1, a2, a3, a4);
    }
    case sym("and-r-lsl"):
    {
      return xaBeA64Dproc2ShWord(2315255808n, a1, a2, a3, a4);
    }
    case sym("and-r-lsr"):
    {
      return xaBeA64Dproc2ShWord(2319450112n, a1, a2, a3, a4);
    }
    case sym("and-r-asr"):
    {
      return xaBeA64Dproc2ShWord(2323644416n, a1, a2, a3, a4);
    }
    case sym("orr-r-lsl"):
    {
      return xaBeA64Dproc2ShWord(2852126720n, a1, a2, a3, a4);
    }
    case sym("orr-r-lsr"):
    {
      return xaBeA64Dproc2ShWord(2856321024n, a1, a2, a3, a4);
    }
    case sym("orr-r-asr"):
    {
      return xaBeA64Dproc2ShWord(2860515328n, a1, a2, a3, a4);
    }
    case sym("eor-r-lsl"):
    {
      return xaBeA64Dproc2ShWord(3388997632n, a1, a2, a3, a4);
    }
    case sym("eor-r-lsr"):
    {
      return xaBeA64Dproc2ShWord(3393191936n, a1, a2, a3, a4);
    }
    case sym("eor-r-asr"):
    {
      return xaBeA64Dproc2ShWord(3397386240n, a1, a2, a3, a4);
    }
    case sym("add-ext"):
    {
      return xaBeA64Dproc2Word(2334154752n, a1, a2, a3);
    }
    case sym("sub-ext"):
    {
      return xaBeA64Dproc2Word(3407896576n, a1, a2, a3);
    }
    case sym("cmp-sp"):
    {
      return xaBeA64Dproc2Word(3944767488n, 31n, a1, a2);
    }
    case sym("add-i"):
    {
      return xaBeA64Imm12Word(2432696320n, a1, a2, a3);
    }
    case sym("add-i12"):
    {
      return xaBeA64Imm12Word(2436890624n, a1, a2, a3);
    }
    case sym("sub-i"):
    {
      return xaBeA64Imm12Word(3506438144n, a1, a2, a3);
    }
    case sym("sub-i12"):
    {
      return xaBeA64Imm12Word(3510632448n, a1, a2, a3);
    }
    case sym("adds-i"):
    {
      return xaBeA64Imm12Word(2969567232n, a1, a2, a3);
    }
    case sym("adds-i12"):
    {
      return xaBeA64Imm12Word(2973761536n, a1, a2, a3);
    }
    case sym("subs-i"):
    {
      return xaBeA64Imm12Word(4043309056n, a1, a2, a3);
    }
    case sym("subs-i12"):
    {
      return xaBeA64Imm12Word(4047503360n, a1, a2, a3);
    }
    case sym("cmp-r"):
    {
      return xaBeA64Dproc2Word(3942645760n, 31n, a1, a2);
    }
    case sym("cmp-r-lsl"):
    {
      return xaBeA64Dproc2ShWord(3942645760n, 31n, a1, a2, a3);
    }
    case sym("cmp-r-lsr"):
    {
      return xaBeA64Dproc2ShWord(3946840064n, 31n, a1, a2, a3);
    }
    case sym("cmp-r-asr"):
    {
      return xaBeA64Dproc2ShWord(3951034368n, 31n, a1, a2, a3);
    }
    case sym("cmp-i"):
    {
      return xaBeA64Imm12Word(4043309056n, 31n, a1, a2);
    }
    case sym("ccmp-i"):
    {
      const rn = xaBeA64ChkReg31(a1, "ccmp rn");
      const imm5 = xaBeA64ChkU(a2, 31n, "ccmp imm5");
      const nzcv = xaBeA64ChkU(a3, 15n, "ccmp nzcv");
      const cc = xaBeA64CcCode(a4);
      return xaBeA64U32((4198500352n | (al_wrap((imm5 << 16n)) | (al_wrap((cc << 12n)) | (al_wrap((rn << 5n)) | nzcv)))));
    }
    case sym("cmp-i12"):
    {
      return xaBeA64Imm12Word(4047503360n, 31n, a1, a2);
    }
    case sym("cmn-i"):
    {
      return xaBeA64Imm12Word(2969567232n, 31n, a1, a2);
    }
    case sym("cmn-i12"):
    {
      return xaBeA64Imm12Word(2973761536n, 31n, a1, a2);
    }
    case sym("cmp-r-asr63"):
    {
      return xaBeA64Dproc2Word(3951098880n, 31n, a1, a2);
    }
    case sym("and-r"):
    {
      return xaBeA64Dproc2Word(2315255808n, a1, a2, a3);
    }
    case sym("bic-r"):
    {
      return xaBeA64Dproc2Word(2317352960n, a1, a2, a3);
    }
    case sym("orr-r"):
    {
      return xaBeA64Dproc2Word(2852126720n, a1, a2, a3);
    }
    case sym("eor-r"):
    {
      return xaBeA64Dproc2Word(3388997632n, a1, a2, a3);
    }
    case sym("orn-r"):
    {
      return xaBeA64Dproc2Word(2854223872n, a1, a2, a3);
    }
    case sym("mvn-r"):
    {
      return xaBeA64Dproc2Word(2854223872n, a1, 31n, a2);
    }
    case sym("tst-r"):
    {
      return xaBeA64Dproc2Word(3925868544n, 31n, a1, a2);
    }
    case sym("tst-r-lsl"):
    {
      return xaBeA64Dproc2ShWord(3925868544n, 31n, a1, a2, a3);
    }
    case sym("tst-r-lsr"):
    {
      return xaBeA64Dproc2ShWord(3930062848n, 31n, a1, a2, a3);
    }
    case sym("tst-r-asr"):
    {
      return xaBeA64Dproc2ShWord(3934257152n, 31n, a1, a2, a3);
    }
    case sym("neg-r"):
    {
      return xaBeA64Dproc2Word(3405774848n, a1, 31n, a2);
    }
    case sym("and-bm"):
    {
      return xaBeA64BitmWord(2449473536n, a1, a2, 1n, a3, a4);
    }
    case sym("orr-bm"):
    {
      return xaBeA64BitmWord(2986344448n, a1, a2, 1n, a3, a4);
    }
    case sym("eor-bm"):
    {
      return xaBeA64BitmWord(3523215360n, a1, a2, 1n, a3, a4);
    }
    case sym("tst-bm"):
    {
      return xaBeA64BitmWord(4060086272n, 31n, a1, 1n, a2, a3);
    }
    case sym("and-bm0"):
    {
      return xaBeA64BitmWord(2449473536n, a1, a2, 0n, a3, a4);
    }
    case sym("orr-bm0"):
    {
      return xaBeA64BitmWord(2986344448n, a1, a2, 0n, a3, a4);
    }
    case sym("eor-bm0"):
    {
      return xaBeA64BitmWord(3523215360n, a1, a2, 0n, a3, a4);
    }
    case sym("tst-bm0"):
    {
      return xaBeA64BitmWord(4060086272n, 31n, a1, 0n, a2, a3);
    }
    case sym("mul"):
    {
      return xaBeA64Dproc2Word(2600500224n, a1, a2, a3);
    }
    case sym("madd"):
    {
      return xaBeA64Dproc3Word(2600468480n, a1, a2, a3, a4);
    }
    case sym("msub"):
    {
      return xaBeA64Dproc3Word(2600501248n, a1, a2, a3, a4);
    }
    case sym("smulh"):
    {
      return xaBeA64Dproc2Word(2604694528n, a1, a2, a3);
    }
    case sym("umulh"):
    {
      return xaBeA64Dproc2Word(2613083136n, a1, a2, a3);
    }
    case sym("sdiv"):
    {
      return xaBeA64Dproc2Word(2596277248n, a1, a2, a3);
    }
    case sym("udiv"):
    {
      return xaBeA64Dproc2Word(2596276224n, a1, a2, a3);
    }
    case sym("udiv32"):
    {
      return xaBeA64Dproc2Word(448792576n, a1, a2, a3);
    }
    case sym("lslv"):
    {
      return xaBeA64Dproc2Word(2596282368n, a1, a2, a3);
    }
    case sym("lsrv"):
    {
      return xaBeA64Dproc2Word(2596283392n, a1, a2, a3);
    }
    case sym("asrv"):
    {
      return xaBeA64Dproc2Word(2596284416n, a1, a2, a3);
    }
    case sym("rorv"):
    {
      return xaBeA64Dproc2Word(2596285440n, a1, a2, a3);
    }
    case sym("rorv32"):
    {
      return xaBeA64Dproc2Word(448801792n, a1, a2, a3);
    }
    case sym("ror-i32"):
    {
      const sh = xaBeA64ChkU(a3, 31n, "ror-i32");
      return xaBeA64U32((327155712n | (al_wrap((xaBeA64ChkReg31(a2, "rn") << 16n)) | (al_wrap((sh << 10n)) | (al_wrap((a2 << 5n)) | xaBeA64ChkReg31(a1, "rd"))))));
    }
    case sym("ror-i64"):
    {
      const sh = xaBeA64ChkU(a3, 63n, "ror-i64");
      return xaBeA64U32((2478833664n | (al_wrap((xaBeA64ChkReg31(a2, "rn") << 16n)) | (al_wrap((sh << 10n)) | (al_wrap((a2 << 5n)) | xaBeA64ChkReg31(a1, "rd"))))));
    }
    case sym("ubfm"):
    {
      return xaBeA64BitmWord(3544186880n, a1, a2, 1n, a3, a4);
    }
    case sym("sbfm"):
    {
      return xaBeA64BitmWord(2470445056n, a1, a2, 1n, a3, a4);
    }
    case sym("clz"):
    {
      return xaBeA64Dproc2Word(3670020096n, a1, a2, 0n);
    }
    case sym("rbit"):
    {
      return xaBeA64Dproc2Word(3670016000n, a1, a2, 0n);
    }
    case sym("rev"):
    {
      return xaBeA64Dproc2Word(3670019072n, a1, a2, 0n);
    }
    case sym("rev32"):
    {
      return xaBeA64Dproc2Word(1522534400n, a1, a2, 0n);
    }
    case sym("csel"):
    {
      return xaBeA64U32((xaBeA64Dproc2Word(2592079872n, a1, a2, a3) | al_wrap((xaBeA64CcCode(a4) << 12n))));
    }
    case sym("csinc"):
    {
      return xaBeA64U32((xaBeA64Dproc2Word(2592080896n, a1, a2, a3) | al_wrap((xaBeA64CcCode(a4) << 12n))));
    }
    case sym("csinv"):
    {
      return xaBeA64U32((xaBeA64Dproc2Word(3665821696n, a1, a2, a3) | al_wrap((xaBeA64CcCode(a4) << 12n))));
    }
    case sym("csneg"):
    {
      return xaBeA64U32((xaBeA64Dproc2Word(3665822720n, a1, a2, a3) | al_wrap((xaBeA64CcCode(a4) << 12n))));
    }
    case sym("cset"):
    {
      const inv = (xaBeA64CcCode(a2) ^ 1n);
      return xaBeA64U32((xaBeA64Dproc2Word(2592080896n, a1, 31n, 31n) | al_wrap((inv << 12n))));
    }
    case sym("ldur-x"):
    {
      return xaBeA64LdstUnscaledWord(4164943872n, a1, a2, a3);
    }
    case sym("stur-x"):
    {
      return xaBeA64LdstUnscaledWord(4160749568n, a1, a2, a3);
    }
    case sym("ldur-w"):
    {
      return xaBeA64LdstUnscaledWord(3091202048n, a1, a2, a3);
    }
    case sym("stur-w"):
    {
      return xaBeA64LdstUnscaledWord(3087007744n, a1, a2, a3);
    }
    case sym("ldursw-x"):
    {
      return xaBeA64LdstUnscaledWord(3095396352n, a1, a2, a3);
    }
    default:
    {
      return xaBeA64InstWordG2(pcVaddr, lbls, op, a1, a2, a3, a4);
    }
  }
}

/** Encodes AArch64 system, exception, cache-maintenance, and sysreg instructions into 32-bit machine words. */
// local
function xaBeA64SysWord(op: unknown, a1: unknown, a2: unknown): unknown {
  switch (op) {
    case sym("svc"):
    {
      return xaBeA64U32((3556769793n | al_wrap((xaBeA64ChkU(a1, 65535n, "svc") << 5n))));
    }
    case sym("hvc"):
    {
      return xaBeA64U32((3556769794n | al_wrap((xaBeA64ChkU(a1, 65535n, "hvc") << 5n))));
    }
    case sym("smc"):
    {
      return xaBeA64U32((3556769795n | al_wrap((xaBeA64ChkU(a1, 65535n, "smc") << 5n))));
    }
    case sym("brk"):
    {
      return xaBeA64U32((3558866944n | al_wrap((xaBeA64ChkU(a1, 65535n, "brk") << 5n))));
    }
    case sym("dc-cvau"):
    {
      return xaBeA64U32((3574299424n | xaBeA64ChkReg31(a1, "dc-cvau")));
    }
    case sym("dc-cvac"):
    {
      return xaBeA64U32((3574299168n | xaBeA64ChkReg31(a1, "dc-cvac")));
    }
    case sym("dc-civac"):
    {
      return xaBeA64U32((3574300192n | xaBeA64ChkReg31(a1, "dc-civac")));
    }
    case sym("dc-ivac"):
    {
      return xaBeA64U32((3574101536n | xaBeA64ChkReg31(a1, "dc-ivac")));
    }
    case sym("ic-ivau"):
    {
      return xaBeA64U32((3574297888n | xaBeA64ChkReg31(a1, "ic-ivau")));
    }
    case sym("mrs-ctr-el0"):
    {
      return xaBeA64U32((3577413664n | xaBeA64ChkReg31(a1, "mrs-ctr-el0")));
    }
    case sym("msr-tpidr"):
    {
      return xaBeA64U32((3575369792n | xaBeA64ChkReg31(a1, "msr")));
    }
    case sym("mrs-tpidr"):
    {
      return xaBeA64U32((3577466944n | xaBeA64ChkReg31(a1, "mrs")));
    }
    case sym("mrs-cntvct"):
    {
      return xaBeA64U32((3577471040n | xaBeA64ChkReg31(a1, "cntvct")));
    }
    case sym("mrs-sysreg"):
    {
      return xaBeA64U32((3576692736n | (al_wrap((xaBeA64ChkU(a2, 32767n, "mrs-sysreg") << 5n)) | xaBeA64ChkReg31(a1, "mrs-sysreg"))));
    }
    default:
    {
      return xaBeA64U32((3574595584n | (al_wrap((xaBeA64ChkU(a2, 32767n, "msr-sysreg") << 5n)) | xaBeA64ChkReg31(a1, "msr-sysreg"))));
    }
  }
}

/**
 * Dispatch group 2 of `xa-be-a64-inst-word` covering the `ldur-h` through `v-fmul` arms, split out to
 * respect the function size cap; unmatched keys fall through to `xa-be-a64-inst-word-g3`.
 */
// local
function xaBeA64InstWordG2(pcVaddr: unknown, lbls: unknown, op: unknown, a1: unknown, a2: unknown, a3: unknown, a4: unknown): unknown {
  switch (op) {
    case sym("ldur-h"):
    {
      return xaBeA64LdstUnscaledWord(2017460224n, a1, a2, a3);
    }
    case sym("stur-h"):
    {
      return xaBeA64LdstUnscaledWord(2013265920n, a1, a2, a3);
    }
    case sym("ldursh-x"):
    {
      return xaBeA64LdstUnscaledWord(2021654528n, a1, a2, a3);
    }
    case sym("ldur-b"):
    {
      return xaBeA64LdstUnscaledWord(943718400n, a1, a2, a3);
    }
    case sym("stur-b"):
    {
      return xaBeA64LdstUnscaledWord(939524096n, a1, a2, a3);
    }
    case sym("ldursb-x"):
    {
      return xaBeA64LdstUnscaledWord(947912704n, a1, a2, a3);
    }
    case sym("ldur-d"):
    {
      return xaBeA64LdstUnscaledWord(4232052736n, a1, a2, a3);
    }
    case sym("stur-d"):
    {
      return xaBeA64LdstUnscaledWord(4227858432n, a1, a2, a3);
    }
    case sym("ldur-s"):
    {
      return xaBeA64LdstUnscaledWord(3158310912n, a1, a2, a3);
    }
    case sym("stur-s"):
    {
      return xaBeA64LdstUnscaledWord(3154116608n, a1, a2, a3);
    }
    case sym("ldur-q"):
    {
      return xaBeA64LdstUnscaledWord(1019215872n, a1, a2, a3);
    }
    case sym("stur-q"):
    {
      return xaBeA64LdstUnscaledWord(1015021568n, a1, a2, a3);
    }
    case sym("ldr-x"):
    {
      return xaBeA64LdstScaledWord(4181721088n, a1, a2, a3, 8n);
    }
    case sym("str-x"):
    {
      return xaBeA64LdstScaledWord(4177526784n, a1, a2, a3, 8n);
    }
    case sym("ldr-w"):
    {
      return xaBeA64LdstScaledWord(3107979264n, a1, a2, a3, 4n);
    }
    case sym("str-w"):
    {
      return xaBeA64LdstScaledWord(3103784960n, a1, a2, a3, 4n);
    }
    case sym("ldrsw-x"):
    {
      return xaBeA64LdstScaledWord(3112173568n, a1, a2, a3, 4n);
    }
    case sym("ldr-h"):
    {
      return xaBeA64LdstScaledWord(2034237440n, a1, a2, a3, 2n);
    }
    case sym("str-h"):
    {
      return xaBeA64LdstScaledWord(2030043136n, a1, a2, a3, 2n);
    }
    case sym("ldrsh-x"):
    {
      return xaBeA64LdstScaledWord(2038431744n, a1, a2, a3, 2n);
    }
    case sym("ldr-b"):
    {
      return xaBeA64LdstScaledWord(960495616n, a1, a2, a3, 1n);
    }
    case sym("str-b"):
    {
      return xaBeA64LdstScaledWord(956301312n, a1, a2, a3, 1n);
    }
    case sym("ldrsb-x"):
    {
      return xaBeA64LdstScaledWord(964689920n, a1, a2, a3, 1n);
    }
    case sym("ldr-d"):
    {
      return xaBeA64LdstScaledWord(4248829952n, a1, a2, a3, 8n);
    }
    case sym("str-d"):
    {
      return xaBeA64LdstScaledWord(4244635648n, a1, a2, a3, 8n);
    }
    case sym("ldr-s"):
    {
      return xaBeA64LdstScaledWord(3175088128n, a1, a2, a3, 4n);
    }
    case sym("str-s"):
    {
      return xaBeA64LdstScaledWord(3170893824n, a1, a2, a3, 4n);
    }
    case sym("ldr-q"):
    {
      return xaBeA64LdstScaledWord(1035993088n, a1, a2, a3, 16n);
    }
    case sym("str-q"):
    {
      return xaBeA64LdstScaledWord(1031798784n, a1, a2, a3, 16n);
    }
    case sym("ldr-rx"):
    {
      return xaBeA64LdstRegWord(4167067648n, a1, a2, a3, a4);
    }
    case sym("str-rx"):
    {
      return xaBeA64LdstRegWord(4162873344n, a1, a2, a3, a4);
    }
    case sym("ldr-rw"):
    {
      return xaBeA64LdstRegWord(3093325824n, a1, a2, a3, a4);
    }
    case sym("str-rw"):
    {
      return xaBeA64LdstRegWord(3089131520n, a1, a2, a3, a4);
    }
    case sym("ldrsw-rx"):
    {
      return xaBeA64LdstRegWord(3097520128n, a1, a2, a3, a4);
    }
    case sym("ldr-rh"):
    {
      return xaBeA64LdstRegWord(2019584000n, a1, a2, a3, a4);
    }
    case sym("str-rh"):
    {
      return xaBeA64LdstRegWord(2015389696n, a1, a2, a3, a4);
    }
    case sym("ldrsh-rx"):
    {
      return xaBeA64LdstRegWord(2023778304n, a1, a2, a3, a4);
    }
    case sym("ldr-rb"):
    {
      return xaBeA64LdstRegWord(945842176n, a1, a2, a3, a4);
    }
    case sym("str-rb"):
    {
      return xaBeA64LdstRegWord(941647872n, a1, a2, a3, a4);
    }
    case sym("ldrsb-rx"):
    {
      return xaBeA64LdstRegWord(950036480n, a1, a2, a3, a4);
    }
    case sym("ldr-rd"):
    {
      return xaBeA64LdstRegWord(4234176512n, a1, a2, a3, a4);
    }
    case sym("str-rd"):
    {
      return xaBeA64LdstRegWord(4229982208n, a1, a2, a3, a4);
    }
    case sym("ldr-rs"):
    {
      return xaBeA64LdstRegWord(3160434688n, a1, a2, a3, a4);
    }
    case sym("str-rs"):
    {
      return xaBeA64LdstRegWord(3156240384n, a1, a2, a3, a4);
    }
    case sym("stp-pre"):
    {
      return xaBeA64PairWord(2843738112n, a1, a2, a3, a4);
    }
    case sym("ldp-post"):
    {
      return xaBeA64PairWord(2831155200n, a1, a2, a3, a4);
    }
    case sym("stp-off"):
    {
      return xaBeA64PairWord(2835349504n, a1, a2, a3, a4);
    }
    case sym("ldp-off"):
    {
      return xaBeA64PairWord(2839543808n, a1, a2, a3, a4);
    }
    case sym("stp-d-off"):
    {
      return xaBeA64PairWord(1828716544n, a1, a2, a3, a4);
    }
    case sym("ldp-d-off"):
    {
      return xaBeA64PairWord(1832910848n, a1, a2, a3, a4);
    }
    case sym("stp-q-off"):
    {
      return xaBeA64PairWord(2902458368n, a1, a2, a3, a4);
    }
    case sym("ldp-q-off"):
    {
      return xaBeA64PairWord(2906652672n, a1, a2, a3, a4);
    }
    case sym("ldar-x"):
    {
      return xaBeA64Dproc2Word(3370122240n, a1, a2, 0n);
    }
    case sym("stlr-x"):
    {
      return xaBeA64Dproc2Word(3365927936n, a1, a2, 0n);
    }
    case sym("ldaxr-x"):
    {
      return xaBeA64Dproc2Word(3361733632n, a1, a2, 0n);
    }
    case sym("stlxr-x"):
    {
      return xaBeA64Dproc2Word(3355507712n, a2, a3, a1);
    }
    case sym("ldar-w"):
    {
      return xaBeA64Dproc2Word(2296380416n, a1, a2, 0n);
    }
    case sym("stlr-w"):
    {
      return xaBeA64Dproc2Word(2292186112n, a1, a2, 0n);
    }
    case sym("ldaxr-w"):
    {
      return xaBeA64Dproc2Word(2287991808n, a1, a2, 0n);
    }
    case sym("stlxr-w"):
    {
      return xaBeA64Dproc2Word(2281765888n, a2, a3, a1);
    }
    case sym("ldar-h"):
    {
      return xaBeA64Dproc2Word(1222638592n, a1, a2, 0n);
    }
    case sym("stlr-h"):
    {
      return xaBeA64Dproc2Word(1218444288n, a1, a2, 0n);
    }
    case sym("ldaxr-h"):
    {
      return xaBeA64Dproc2Word(1214249984n, a1, a2, 0n);
    }
    case sym("stlxr-h"):
    {
      return xaBeA64Dproc2Word(1208024064n, a2, a3, a1);
    }
    case sym("ldar-b"):
    {
      return xaBeA64Dproc2Word(148896768n, a1, a2, 0n);
    }
    case sym("stlr-b"):
    {
      return xaBeA64Dproc2Word(144702464n, a1, a2, 0n);
    }
    case sym("ldaxr-b"):
    {
      return xaBeA64Dproc2Word(140508160n, a1, a2, 0n);
    }
    case sym("stlxr-b"):
    {
      return xaBeA64Dproc2Word(134282240n, a2, a3, a1);
    }
    case sym("dmb-oshld"):
    {
      return 3573756351n;
    }
    case sym("dmb-osh"):
    {
      return 3573756863n;
    }
    case sym("dmb-ishld"):
    {
      return 3573758399n;
    }
    case sym("dmb-ish"):
    {
      return 3573758911n;
    }
    case sym("dsb-ish"):
    {
      return 3573758879n;
    }
    case sym("dsb-ishst"):
    {
      return 3573758623n;
    }
    case sym("dsb-sy"):
    {
      return 3573759903n;
    }
    case sym("isb"):
    {
      return 3573759967n;
    }
    case sym("wfi"):
    {
      return 3573751935n;
    }
    case sym("yield"):
    {
      return 3573751871n;
    }
    case sym("clrex"):
    {
      return 3573759839n;
    }
    case sym("b"):
    {
      return xaBeA64BranchWord(335544320n, a1, pcVaddr, lbls);
    }
    case sym("bl"):
    {
      return xaBeA64BranchWord(2483027968n, a1, pcVaddr, lbls);
    }
    case sym("bcond"):
    {
      return xaBeA64BcondWord(a1, a2, pcVaddr, lbls);
    }
    case sym("cbz"):
    {
      return xaBeA64CbzWord(null, a1, a2, pcVaddr, lbls);
    }
    case sym("cbnz"):
    {
      return xaBeA64CbzWord(true, a1, a2, pcVaddr, lbls);
    }
    case sym("tbz"):
    {
      return xaBeA64TbzWord(null, a1, a2, a3, pcVaddr, lbls);
    }
    case sym("tbnz"):
    {
      return xaBeA64TbzWord(true, a1, a2, a3, pcVaddr, lbls);
    }
    case sym("br"):
    {
      return xaBeA64Dproc2Word(3592355840n, 0n, a1, 0n);
    }
    case sym("blr"):
    {
      return xaBeA64Dproc2Word(3594452992n, 0n, a1, 0n);
    }
    case sym("ret"):
    {
      return 3596551104n;
    }
    case sym("svc"):
    case sym("hvc"):
    case sym("smc"):
    case sym("brk"):
    case sym("dc-cvau"):
    case sym("dc-cvac"):
    case sym("dc-civac"):
    case sym("dc-ivac"):
    case sym("ic-ivau"):
    case sym("mrs-ctr-el0"):
    case sym("msr-tpidr"):
    case sym("mrs-tpidr"):
    case sym("mrs-cntvct"):
    case sym("mrs-sysreg"):
    case sym("msr-sysreg"):
    {
      return xaBeA64SysWord(op, a1, a2);
    }
    case sym("nop"):
    {
      return 3573751839n;
    }
    case sym("fadd-d"):
    {
      return xaBeA64Dproc2Word(509618176n, a1, a2, a3);
    }
    case sym("fsub-d"):
    {
      return xaBeA64Dproc2Word(509622272n, a1, a2, a3);
    }
    case sym("fmul-d"):
    {
      return xaBeA64Dproc2Word(509609984n, a1, a2, a3);
    }
    case sym("fdiv-d"):
    {
      return xaBeA64Dproc2Word(509614080n, a1, a2, a3);
    }
    case sym("fsqrt-d"):
    {
      return xaBeA64Dproc2Word(509722624n, a1, a2, 0n);
    }
    case sym("frintm-d"):
    {
      return xaBeA64Dproc2Word(509952000n, a1, a2, 0n);
    }
    case sym("frintp-d"):
    {
      return xaBeA64Dproc2Word(509919232n, a1, a2, 0n);
    }
    case sym("frintz-d"):
    {
      return xaBeA64Dproc2Word(509984768n, a1, a2, 0n);
    }
    case sym("fmadd-d"):
    {
      return xaBeA64Dproc3Word(524288000n, a1, a2, a3, a4);
    }
    case sym("fcmp-d"):
    {
      return xaBeA64Dproc2Word(509616128n, 0n, a1, a2);
    }
    case sym("fcsel-d"):
    {
      return xaBeA64U32((xaBeA64Dproc2Word(509611008n, a1, a2, a3) | al_wrap((xaBeA64CcCode(a4) << 12n))));
    }
    case sym("fmov-dd"):
    {
      return xaBeA64Dproc2Word(509624320n, a1, a2, 0n);
    }
    case sym("fmov-dx"):
    {
      return xaBeA64Dproc2Word(2657550336n, a1, a2, 0n);
    }
    case sym("fmov-xd"):
    {
      return xaBeA64Dproc2Word(2657484800n, a1, a2, 0n);
    }
    case sym("scvtf-dx"):
    {
      return xaBeA64Dproc2Word(2657222656n, a1, a2, 0n);
    }
    case sym("fcvtzs-xd"):
    {
      return xaBeA64Dproc2Word(2658664448n, a1, a2, 0n);
    }
    case sym("fadd-s"):
    {
      return xaBeA64Dproc2Word(505423872n, a1, a2, a3);
    }
    case sym("fsub-s"):
    {
      return xaBeA64Dproc2Word(505427968n, a1, a2, a3);
    }
    case sym("fmul-s"):
    {
      return xaBeA64Dproc2Word(505415680n, a1, a2, a3);
    }
    case sym("fdiv-s"):
    {
      return xaBeA64Dproc2Word(505419776n, a1, a2, a3);
    }
    case sym("fsqrt-s"):
    {
      return xaBeA64Dproc2Word(505528320n, a1, a2, 0n);
    }
    case sym("fmadd-s"):
    {
      return xaBeA64Dproc3Word(520093696n, a1, a2, a3, a4);
    }
    case sym("fcmp-s"):
    {
      return xaBeA64Dproc2Word(505421824n, 0n, a1, a2);
    }
    case sym("fmov-ss"):
    {
      return xaBeA64Dproc2Word(505430016n, a1, a2, 0n);
    }
    case sym("fmov-sx"):
    {
      return xaBeA64Dproc2Word(505872384n, a1, a2, 0n);
    }
    case sym("fmov-xs"):
    {
      return xaBeA64Dproc2Word(505806848n, a1, a2, 0n);
    }
    case sym("fcvt-ds"):
    {
      return xaBeA64Dproc2Word(505593856n, a1, a2, 0n);
    }
    case sym("fcvt-sd"):
    {
      return xaBeA64Dproc2Word(509755392n, a1, a2, 0n);
    }
    case sym("cnt-8b"):
    {
      return xaBeA64Dproc2Word(237000704n, a1, a2, 0n);
    }
    case sym("addv-8b"):
    {
      return xaBeA64Dproc2Word(238139392n, a1, a2, 0n);
    }
    case sym("v-add"):
    {
      return xaBeA64Dproc2Word((237011968n | xaBeA64VArrBits(a1, true)), a2, a3, a4);
    }
    case sym("v-sub"):
    {
      return xaBeA64Dproc2Word((773882880n | xaBeA64VArrBits(a1, true)), a2, a3, a4);
    }
    case sym("v-mul"):
    {
      return xaBeA64Dproc2Word((237018112n | xaBeA64VArrBits(a1, null)), a2, a3, a4);
    }
    case sym("v-mla"):
    {
      return xaBeA64Dproc2Word((237016064n | xaBeA64VArrBits(a1, null)), a2, a3, a4);
    }
    case sym("v-smin"):
    {
      return xaBeA64Dproc2Word((237005824n | xaBeA64VArrBits(a1, null)), a2, a3, a4);
    }
    case sym("v-smax"):
    {
      return xaBeA64Dproc2Word((237003776n | xaBeA64VArrBits(a1, null)), a2, a3, a4);
    }
    case sym("v-cmeq"):
    {
      return xaBeA64Dproc2Word((773884928n | xaBeA64VArrBits(a1, true)), a2, a3, a4);
    }
    case sym("v-fadd"):
    {
      return xaBeA64Dproc2Word((237032448n | xaBeA64VFpArrBits(a1)), a2, a3, a4);
    }
    case sym("v-fsub"):
    {
      return xaBeA64Dproc2Word((245421056n | xaBeA64VFpArrBits(a1)), a2, a3, a4);
    }
    case sym("v-fmul"):
    {
      return xaBeA64Dproc2Word((773905408n | xaBeA64VFpArrBits(a1)), a2, a3, a4);
    }
    default:
    {
      return xaBeA64InstWordG3(op, a1, a2, a3, a4);
    }
  }
}

/**
 * Dispatch group 3 of `xa-be-a64-inst-word` covering the `v-fmla` through `str-rq` arms, split out to
 * respect the function size cap; it also holds the original fallback.
 */
// local
function xaBeA64InstWordG3(op: unknown, a1: unknown, a2: unknown, a3: unknown, a4: unknown): unknown {
  switch (op) {
    case sym("v-fmla"):
    {
      return xaBeA64Dproc2Word((237030400n | xaBeA64VFpArrBits(a1)), a2, a3, a4);
    }
    case sym("v-fmls"):
    {
      return xaBeA64Dproc2Word((245419008n | xaBeA64VFpArrBits(a1)), a2, a3, a4);
    }
    case sym("v-fcmeq"):
    {
      return xaBeA64Dproc2Word((237036544n | xaBeA64VFpArrBits(a1)), a2, a3, a4);
    }
    case sym("v-cmgt"):
    {
      return xaBeA64Dproc2Word((236991488n | xaBeA64VArrBits(a1, true)), a2, a3, a4);
    }
    case sym("v-fcmgt"):
    {
      return xaBeA64Dproc2Word((782296064n | xaBeA64VFpArrBits(a1)), a2, a3, a4);
    }
    case sym("v-fdiv"):
    {
      return xaBeA64Dproc2Word((773913600n | xaBeA64VFpArrBits(a1)), a2, a3, a4);
    }
    case sym("v-fsqrt"):
    {
      return xaBeA64Dproc2Word((782366720n | xaBeA64VFpArrBits(a1)), a2, a3, 0n);
    }
    case sym("v-orr"):
    {
      return xaBeA64Dproc2Word((245373952n | (() => {
        switch (a1) {
          case sym("b8"):
          {
            return 0n;
          }
          case sym("b16"):
          {
            return 1073741824n;
          }
          default:
          {
            throw new Error("Invalid AArch64 NEON orr arrangement");
          }
        }
      })()), a2, a3, a4);
    }
    case sym("v-and"):
    {
      return xaBeA64Dproc2Word((236985344n | (() => {
        switch (a1) {
          case sym("b8"):
          {
            return 0n;
          }
          case sym("b16"):
          {
            return 1073741824n;
          }
          default:
          {
            throw new Error("Invalid AArch64 NEON and arrangement");
          }
        }
      })()), a2, a3, a4);
    }
    case sym("v-bsl"):
    {
      return xaBeA64Dproc2Word((778050560n | (() => {
        switch (a1) {
          case sym("b8"):
          {
            return 0n;
          }
          case sym("b16"):
          {
            return 1073741824n;
          }
          default:
          {
            throw new Error("Invalid AArch64 NEON bsl arrangement");
          }
        }
      })()), a2, a3, a4);
    }
    case sym("v-eor"):
    {
      if (numberp(a1)) {
        return xaBeA64Dproc2Word(1847598080n, a1, a2, a3);
      } else {
        return xaBeA64Dproc2Word((773856256n | (() => {
          switch (a1) {
            case sym("b8"):
            {
              return 0n;
            }
            case sym("b16"):
            {
              return 1073741824n;
            }
            default:
            {
              throw new Error("Invalid AArch64 NEON eor arrangement");
            }
          }
        })()), a2, a3, a4);
      }
    }
    case sym("v-mov"):
    {
      return xaBeA64Dproc2Word(1319115776n, a1, a2, a2);
    }
    case sym("v-fcvtl"):
    {
      return xaBeA64Dproc2Word(241268736n, a1, a2, 0n);
    }
    case sym("v-fcvtl2"):
    {
      return xaBeA64Dproc2Word(1315010560n, a1, a2, 0n);
    }
    case sym("v-sxtl"):
    {
      return xaBeA64Dproc2Word(253797376n, a1, a2, 0n);
    }
    case sym("v-ushr"):
    {
      return xaBeA64VShrWord(788530176n, a1, a2, a3, a4);
    }
    case sym("v-usra"):
    {
      return xaBeA64VShrWord(788534272n, a1, a2, a3, a4);
    }
    case sym("v-addv"):
    {
      return xaBeA64Dproc2Word((238139392n | xaBeA64VAcrossBits(a1)), a2, a3, 0n);
    }
    case sym("v-sminv"):
    {
      return xaBeA64Dproc2Word((238135296n | xaBeA64VAcrossBits(a1)), a2, a3, 0n);
    }
    case sym("v-smaxv"):
    {
      return xaBeA64Dproc2Word((238069760n | xaBeA64VAcrossBits(a1)), a2, a3, 0n);
    }
    case sym("v-addp-d"):
    {
      return xaBeA64Dproc2Word(1592899584n, a1, a2, 0n);
    }
    case sym("v-faddp-d"):
    {
      return xaBeA64Dproc2Word(2121324544n, a1, a2, 0n);
    }
    case sym("v-dup-gpr"):
    {
      const ab = xaBeA64VArrBits(a1, true);
      return xaBeA64VCopyWord((234884096n | (ab & 1073741824n)), xaBeA64VArrEbits(a1), a2, a3, 0n);
    }
    case sym("v-dup-elt"):
    {
      const ab = xaBeA64VArrBits(a1, true);
      return xaBeA64VCopyWord((234882048n | (ab & 1073741824n)), xaBeA64VArrEbits(a1), a2, a3, a4);
    }
    case sym("v-dup-s"):
    {
      return xaBeA64VCopyWord(1577059328n, 32n, a1, a2, a3);
    }
    case sym("v-dup-d"):
    {
      return xaBeA64VCopyWord(1577059328n, 64n, a1, a2, a3);
    }
    case sym("v-umov-b"):
    {
      return xaBeA64VCopyWord(234896384n, 8n, a1, a2, a3);
    }
    case sym("v-umov-h"):
    {
      return xaBeA64VCopyWord(234896384n, 16n, a1, a2, a3);
    }
    case sym("v-umov-s"):
    {
      return xaBeA64VCopyWord(234896384n, 32n, a1, a2, a3);
    }
    case sym("v-umov-d"):
    {
      return xaBeA64VCopyWord(1308638208n, 64n, a1, a2, a3);
    }
    case sym("v-smov-b"):
    {
      return xaBeA64VCopyWord(1308634112n, 8n, a1, a2, a3);
    }
    case sym("v-smov-h"):
    {
      return xaBeA64VCopyWord(1308634112n, 16n, a1, a2, a3);
    }
    case sym("v-smov-s"):
    {
      return xaBeA64VCopyWord(1308634112n, 32n, a1, a2, a3);
    }
    case sym("v-movi0"):
    {
      return xaBeA64U32((1862329344n | xaBeA64ChkReg31(a1, "rd")));
    }
    case sym("fmov-di"):
    {
      return xaBeA64U32((509612032n | (al_wrap((xaBeA64ChkU(a2, 255n, "fmov imm8") << 13n)) | xaBeA64ChkReg31(a1, "rd"))));
    }
    case sym("ldr-rq"):
    {
      return xaBeA64LdstRegWord(1021339648n, a1, a2, a3, a4);
    }
    case sym("str-rq"):
    {
      return xaBeA64LdstRegWord(1017145344n, a1, a2, a3, a4);
    }
    case sym("casal-x"):
    {
      return xaBeA64Dproc2Word(3370187776n, a2, a3, a1);
    }
    case sym("casal-w"):
    {
      return xaBeA64Dproc2Word(2296445952n, a2, a3, a1);
    }
    case sym("casal-h"):
    {
      return xaBeA64Dproc2Word(1222704128n, a2, a3, a1);
    }
    case sym("casal-b"):
    {
      return xaBeA64Dproc2Word(148962304n, a2, a3, a1);
    }
    case sym("ldaddal-x"):
    {
      return xaBeA64Dproc2Word(4175429632n, a2, a3, a1);
    }
    case sym("ldaddal-w"):
    {
      return xaBeA64Dproc2Word(3101687808n, a2, a3, a1);
    }
    case sym("ldaddal-h"):
    {
      return xaBeA64Dproc2Word(2027945984n, a2, a3, a1);
    }
    case sym("ldaddal-b"):
    {
      return xaBeA64Dproc2Word(954204160n, a2, a3, a1);
    }
    case sym("swpal-x"):
    {
      return xaBeA64Dproc2Word(4175462400n, a2, a3, a1);
    }
    case sym("swpal-w"):
    {
      return xaBeA64Dproc2Word(3101720576n, a2, a3, a1);
    }
    case sym("swpal-h"):
    {
      return xaBeA64Dproc2Word(2027978752n, a2, a3, a1);
    }
    case sym("swpal-b"):
    {
      return xaBeA64Dproc2Word(954236928n, a2, a3, a1);
    }
    case sym("ldsetal-x"):
    {
      return xaBeA64Dproc2Word(4175441920n, a2, a3, a1);
    }
    case sym("ldsetal-w"):
    {
      return xaBeA64Dproc2Word(3101700096n, a2, a3, a1);
    }
    case sym("ldclral-x"):
    {
      return xaBeA64Dproc2Word(4175433728n, a2, a3, a1);
    }
    case sym("ldclral-w"):
    {
      return xaBeA64Dproc2Word(3101691904n, a2, a3, a1);
    }
    case sym("fmsub-d"):
    {
      return xaBeA64Dproc3Word(524320768n, a1, a2, a3, a4);
    }
    case sym("fmsub-s"):
    {
      return xaBeA64Dproc3Word(520126464n, a1, a2, a3, a4);
    }
    case sym("crc32cb"):
    {
      return xaBeA64Dproc2Word(448811008n, a1, a2, a3);
    }
    case sym("crc32ch"):
    {
      return xaBeA64Dproc2Word(448812032n, a1, a2, a3);
    }
    case sym("crc32cw"):
    {
      return xaBeA64Dproc2Word(448813056n, a1, a2, a3);
    }
    case sym("crc32cx"):
    {
      return xaBeA64Dproc2Word(2596297728n, a1, a2, a3);
    }
    case sym("v-rev32"):
    {
      return xaBeA64Dproc2Word(1847592960n, a1, a2, 0n);
    }
    case sym("v-sha1c"):
    {
      return xaBeA64Dproc2Word(1577058304n, a1, a2, a3);
    }
    case sym("v-sha1p"):
    {
      return xaBeA64Dproc2Word(1577062400n, a1, a2, a3);
    }
    case sym("v-sha1m"):
    {
      return xaBeA64Dproc2Word(1577066496n, a1, a2, a3);
    }
    case sym("v-sha1su0"):
    {
      return xaBeA64Dproc2Word(1577070592n, a1, a2, a3);
    }
    case sym("v-sha1h"):
    {
      return xaBeA64Dproc2Word(1579681792n, a1, a2, 0n);
    }
    case sym("v-sha1su1"):
    {
      return xaBeA64Dproc2Word(1579685888n, a1, a2, 0n);
    }
    case sym("v-sha256h"):
    {
      return xaBeA64Dproc2Word(1577074688n, a1, a2, a3);
    }
    case sym("v-sha256h2"):
    {
      return xaBeA64Dproc2Word(1577078784n, a1, a2, a3);
    }
    case sym("v-sha256su0"):
    {
      return xaBeA64Dproc2Word(1579689984n, a1, a2, 0n);
    }
    case sym("v-sha256su1"):
    {
      return xaBeA64Dproc2Word(1577082880n, a1, a2, a3);
    }
    case sym("v-aese"):
    {
      return xaBeA64Dproc2Word(1311262720n, a1, a2, 0n);
    }
    case sym("v-aesd"):
    {
      return xaBeA64Dproc2Word(1311266816n, a1, a2, 0n);
    }
    case sym("v-aesmc"):
    {
      return xaBeA64Dproc2Word(1311270912n, a1, a2, 0n);
    }
    case sym("v-aesimc"):
    {
      return xaBeA64Dproc2Word(1311275008n, a1, a2, 0n);
    }
    case sym("v-pmull"):
    {
      return xaBeA64Dproc2Word(249618432n, a1, a2, a3);
    }
    case sym("v-pmull2"):
    {
      return xaBeA64Dproc2Word(1323360256n, a1, a2, a3);
    }
    case sym("v-ext"):
    {
      return xaBeA64Dproc2Word((1845493760n | al_wrap((xaBeA64ChkU(a4, 15n, "ext imm4") << 11n))), a1, a2, a3);
    }
    case sym("v-rbit"):
    {
      return xaBeA64Dproc2Word(1851807744n, a1, a2, 0n);
    }
    case sym("v-zip1-d"):
    {
      return xaBeA64Dproc2Word(1321220096n, a1, a2, a3);
    }
    case sym("v-ins-s"):
    {
      return xaBeA64VCopyWord(1308630016n, 32n, a1, a2, a3);
    }
    case sym("v-sha512h"):
    {
      return xaBeA64Dproc2Word(3462430720n, a1, a2, a3);
    }
    case sym("v-sha512h2"):
    {
      return xaBeA64Dproc2Word(3462431744n, a1, a2, a3);
    }
    case sym("v-sha512su1"):
    {
      return xaBeA64Dproc2Word(3462432768n, a1, a2, a3);
    }
    case sym("v-sha512su0"):
    {
      return xaBeA64Dproc2Word(3468722176n, a1, a2, 0n);
    }
    case sym("v-rev64"):
    {
      return xaBeA64Dproc2Word(1310722048n, a1, a2, 0n);
    }
    case sym("v-eor3"):
    {
      return xaBeA64Dproc3Word(3456106496n, a1, a2, a3, a4);
    }
    case sym("v-bcax"):
    {
      return xaBeA64Dproc3Word(3458203648n, a1, a2, a3, a4);
    }
    case sym("v-rax1"):
    {
      return xaBeA64Dproc2Word(3462433792n, a1, a2, a3);
    }
    case sym("v-xar"):
    {
      return xaBeA64Dproc2ShWord(3464495104n, a1, a2, a3, a4);
    }
    case sym("v-rev32-h"):
    {
      return xaBeA64Dproc2Word(1851787264n, a1, a2, 0n);
    }
    case sym("v-shl-s4"):
    {
      return xaBeA64Dproc2Word((1325421568n | al_wrap(((32n + xaBeA64ChkU(a3, 31n, "shl imm")) << 16n))), a1, a2, 0n);
    }
    case sym("v-sri-s4"):
    {
      return xaBeA64Dproc2Word((1862288384n | al_wrap(((64n - xaBeA64ChkU(a3, 32n, "sri imm")) << 16n))), a1, a2, 0n);
    }
    case sym("v-zip1-s4"):
    {
      return xaBeA64Dproc2Word(1317025792n, a1, a2, a3);
    }
    case sym("v-zip2-s4"):
    {
      return xaBeA64Dproc2Word(1317042176n, a1, a2, a3);
    }
    case sym("v-zip2-d"):
    {
      return xaBeA64Dproc2Word(1321236480n, a1, a2, a3);
    }
    case sym("adcs"):
    {
      return xaBeA64Dproc2Word(3120562176n, a1, a2, a3);
    }
    case sym("adc"):
    {
      return xaBeA64Dproc2Word(2583691264n, a1, a2, a3);
    }
    default:
    {
      return xaBeA64InstWordPq(op, a1, a2, a3, a4);
    }
  }
}

/** Extended integer NEON and binary16 conversion encodings. */
// local
function xaBeA64InstWordPq(op: unknown, a1: unknown, a2: unknown, a3: unknown, a4: unknown): unknown {
  switch (op) {
    case sym("v-uzp1-s4"):
    {
      return xaBeA64Dproc2Word(1317017600n, a1, a2, a3);
    }
    case sym("v-rev64-s4"):
    {
      return xaBeA64Dproc2Word(1319110656n, a1, a2, 0n);
    }
    case sym("v-addp-s4"):
    {
      return xaBeA64Dproc2Word(1319156736n, a1, a2, a3);
    }
    case sym("v-sdot-s4"):
    {
      return xaBeA64Dproc2Word(1317049344n, a1, a2, a3);
    }
    case sym("v-umull-s2"):
    {
      return xaBeA64Dproc2Word(782286848n, a1, a2, a3);
    }
    case sym("v-smull-s2"):
    {
      return xaBeA64Dproc2Word(245415936n, a1, a2, a3);
    }
    case sym("v-smull-s4"):
    {
      return xaBeA64Dproc2Word(241221632n, a1, a2, a3);
    }
    case sym("v-smull2-s4"):
    {
      return xaBeA64Dproc2Word(1314963456n, a1, a2, a3);
    }
    case sym("v-smull-h8"):
    {
      return xaBeA64Dproc2Word(237027328n, a1, a2, a3);
    }
    case sym("v-smull2-h8"):
    {
      return xaBeA64Dproc2Word(1310769152n, a1, a2, a3);
    }
    case sym("v-saddlp-s4"):
    {
      return xaBeA64Dproc2Word(1314924544n, a1, a2, 0n);
    }
    case sym("fcvt-sh"):
    {
      return xaBeA64Dproc2Word(518144000n, a1, a2, 0n);
    }
    case sym("fcvt-hs"):
    {
      return xaBeA64Dproc2Word(505659392n, a1, a2, 0n);
    }
    case sym("v-fcvtl-h"):
    {
      return xaBeA64Dproc2Word(237074432n, a1, a2, 0n);
    }
    case sym("v-fcvtl2-h"):
    {
      return xaBeA64Dproc2Word(1310816256n, a1, a2, 0n);
    }
    case sym("v-fcvtn-h"):
    {
      return xaBeA64Dproc2Word(237070336n, a1, a2, 0n);
    }
    case sym("v-fcvtn2-h"):
    {
      return xaBeA64Dproc2Word(1310812160n, a1, a2, 0n);
    }
    case sym("v-shll-s2"):
    {
      return xaBeA64Dproc2Word(782317568n, a1, a2, 0n);
    }
    case sym("v-sshr"):
    {
      return xaBeA64VShrWord(251659264n, a1, a2, a3, a4);
    }
    case sym("v-shl-d2"):
    {
      return xaBeA64Dproc2Word((1329615872n | al_wrap((xaBeA64ChkU(a3, 63n, "shl imm") << 16n))), a1, a2, 0n);
    }
    case sym("v-shl-s2"):
    {
      return xaBeA64Dproc2Word((253776896n | al_wrap((xaBeA64ChkU(a3, 31n, "shl imm") << 16n))), a1, a2, 0n);
    }
    case sym("raw-u32"):
    {
      return a1;
    }
    default:
    {
      throw new Error(("Unknown AArch64 opcode: " + al_str(op)));
    }
  }
}

/** Split a 64-bit integer into its four 16-bit unsigned halfwords (hw0..hw3) for MOVZ/MOVN/MOVK synthesis. */
export function xaBeA64U64Chunks(n: unknown): unknown {
  const w0 = al_mod(n, 65536n);
  const q0 = al_div((n - w0), 65536n);
  const w1 = al_mod(q0, 65536n);
  const q1 = al_div((q0 - w1), 65536n);
  const w2 = al_mod(q1, 65536n);
  const q2 = al_div((q1 - w2), 65536n);
  const w3 = al_mod(q2, 65536n);
  return [w0, w1, w2, w3];
}

/** Count how many 16-bit chunks equal 0 or 0xffff to choose the shorter MOVZ vs MOVN immediate sequence. */
export function xaBeA64CountEq(xs: XaBeA64I64List, v: bigint, acc: bigint): bigint {
  if ((xs === null)) {
    return acc;
  } else {
    return xaBeA64CountEq(tail(xs), v, ((head(xs) === v) ? al_wrap((acc + 1n)) : acc));
  }
}

/** Emit minimal MOVZ/MOVN + MOVK instructions skipping all-zero (or all-one) 16-bit halfwords. */
export function xaBeA64EmitImm64MovkLoop(rd: unknown, chunks: unknown, hw: unknown, started: unknown, invP: unknown, acc: unknown): unknown {
  if ((chunks === null)) {
    return acc;
  } else {
    const w = head(chunks);
    const skip = (al_truthy(invP) ? al_bool((w === 65535n)) : al_bool((w === 0n)));
    if (al_truthy(skip)) {
      return xaBeA64EmitImm64MovkLoop(rd, tail(chunks), al_wrap((hw + 1n)), started, invP, acc);
    } else {
      const ins = (al_truthy(started) ? [sym("movk"), rd, w, hw] : (al_truthy(invP) ? [sym("movn"), rd, (w ^ 65535n), hw] : [sym("movz"), rd, w, hw]));
      return xaBeA64EmitImm64MovkLoop(rd, tail(chunks), al_wrap((hw + 1n)), true, invP, cons(ins, acc));
    }
  }
}

/**
 * Materialize any 64-bit constant into `rd` using fast fixnum MOVZ/MOVN, 1-word logical-immediate ORR when encodable,
 * else the shortest MOVZ/MOVN + MOVK sequence.
 */
export function xaBeA64EmitImm64Onto(rd: unknown, val: unknown, acc: unknown): unknown {
  if (((val >= 0n) && (val <= 65535n))) {
    return cons([sym("movz"), rd, val, 0n], acc);
  } else if (((val < 0n) && (val >= -65536n))) {
    return cons([sym("movn"), rd, al_wrap((-1n - val)), 0n], acc);
  } else {
    const cs = xaBeA64U64Chunks(val);
    const n0 = xaBeA64CountEq(cs, 0n, 0n);
    const nf = xaBeA64CountEq(cs, 65535n, 0n);
    if ((n0 === 4n)) {
      return cons([sym("movz"), rd, 0n, 0n], acc);
    } else if ((nf === 4n)) {
      return cons([sym("movn"), rd, 0n, 0n], acc);
    } else if (((rd < 31n) && (n0 < 3n) && (nf < 3n))) {
      const bm = xaBeA64EncodeBitmask(val);
      if ((!(bm === null))) {
        return cons(
          [((nth(0n, bm) === 1n) ? sym("orr-bm") : sym("orr-bm0")), rd, 31n, nth(1n, bm), nth(2n, bm)],
          acc
        );
      } else if ((nf > n0)) {
        return xaBeA64EmitImm64MovkLoop(rd, cs, 0n, null, true, acc);
      } else {
        return xaBeA64EmitImm64MovkLoop(rd, cs, 0n, null, null, acc);
      }
    } else if ((nf > n0)) {
      return xaBeA64EmitImm64MovkLoop(rd, cs, 0n, null, true, acc);
    } else {
      return xaBeA64EmitImm64MovkLoop(rd, cs, 0n, null, null, acc);
    }
  }
}

/** Fast fixnum trailing-zero scanner for positive 32-bit masks (zero BigInt allocations). */
export function xaBeA64FxCtzShift(w: unknown, r: unknown): unknown {
  if (((w & 1n) === 1n)) {
    return cons(r, w);
  } else {
    return xaBeA64FxCtzShift((w >> 1n), al_wrap((r + 1n)));
  }
}

/** Fast fixnum bit-length counter for all-ones positive fixnum `(1<<k)-1`. */
export function xaBeA64FxOnesLen(w: unknown, acc: unknown): unknown {
  if ((w === 0n)) {
    return acc;
  } else {
    return xaBeA64FxOnesLen((w >> 1n), al_wrap((acc + 1n)));
  }
}

/** Fast N=1 bitmask encoder for positive 32-bit integers (`0 < u < 2^32`) using pure fixnum ops. */
export function xaBeA64EncodeBmU32(u: unknown): unknown {
  const p = xaBeA64FxCtzShift(u, 0n);
  const r = head(p);
  const s = tail(p);
  if (((s & al_wrap((s + 1n))) === 0n)) {
    return [1n, (al_wrap((64n - r)) & 63n), al_wrap((xaBeA64FxOnesLen(s, 0n) - 1n))];
  } else {
    return null;
  }
}

/** Fast N=1 bitmask encoder for negative 32-bit integers (`-2^32 <= val <= -2`) via `inv = -1 - val`. */
export function xaBeA64EncodeBmNeg32(val: unknown): unknown {
  const inv = al_wrap((-1n - val));
  const p = xaBeA64FxCtzShift(inv, 0n);
  const r0 = head(p);
  const s0 = tail(p);
  if (((s0 & al_wrap((s0 + 1n))) === 0n)) {
    const k0 = xaBeA64FxOnesLen(s0, 0n);
    const k = al_wrap((64n - k0));
    const r = (al_wrap((r0 + k0)) & 63n);
    return [1n, (al_wrap((64n - r)) & 63n), al_wrap((k - 1n))];
  } else {
    return null;
  }
}

/**
 * Bitmask encoder: returns (list n immr imms) for N=1 (64b) and N=0 (32/16/8/4/2b) or nil
 * Find the lowest set bit position `r` and shifted remainder of a candidate bitmask pattern.
 */
export function xaBeA64BitmaskMatchLoop(w: unknown, r: unknown): unknown {
  if ((r >= 64n)) {
    return null;
  } else {
    const lsb = al_mod(w, 2n);
    const next = al_div((w - lsb), 2n);
    if ((lsb === 1n)) {
      return cons(r, w);
    } else {
      return xaBeA64BitmaskMatchLoop(next, al_wrap((r + 1n)));
    }
  }
}

/** Verify that a shifted value consists solely of a contiguous run of 1-bits and return its length, or nil. */
export function xaBeA64CountOnesU64(w: unknown, acc: unknown): unknown {
  if (al_equal(w, 0n)) {
    return acc;
  } else {
    const b = al_mod(w, 2n);
    if ((b === 0n)) {
      return null;
    } else {
      return xaBeA64CountOnesU64(al_div((w - 1n), 2n), al_wrap((acc + 1n)));
    }
  }
}

/** Attempt ARMv8 N=0 repeating sub-element bitmask encoding (element width 2/4/8/16/32 bits). */
export function xaBeA64EncodeBitmaskSubOne(u: unknown, esize: unknown, mode: unknown, mult: unknown): unknown {
  const pat = al_mod(u, mode);
  if (((pat === 0n) || (pat === al_wrap((mode - 1n))) || (!(al_equal(u, (pat * mult)))))) {
    return null;
  } else {
    const emask = al_wrap((mode - 1n));
    if (((pat & 1n) === 0n)) {
      const m = xaBeA64BitmaskMatchLoop(pat, 0n);
      const r = head(m);
      const k = xaBeA64CountOnesU64(tail(m), 0n);
      if (((!(k === null)) && (k >= 1n) && (k < esize))) {
        return [
          0n,
          (al_wrap((esize - r)) & al_wrap((esize - 1n))),
          al_wrap((al_wrap((64n - al_wrap((2n * esize)))) + al_wrap((k - 1n))))
        ];
      } else {
        return null;
      }
    } else {
      const invP = al_wrap((emask - pat));
      const m = xaBeA64BitmaskMatchLoop(invP, 0n);
      const r0 = head(m);
      const k0 = xaBeA64CountOnesU64(tail(m), 0n);
      if (((!(k0 === null)) && (k0 >= 1n) && (k0 < esize))) {
        const k = al_wrap((esize - k0));
        const r = (al_wrap((r0 + k0)) & al_wrap((esize - 1n)));
        return [
          0n,
          (al_wrap((esize - r)) & al_wrap((esize - 1n))),
          al_wrap((al_wrap((64n - al_wrap((2n * esize)))) + al_wrap((k - 1n))))
        ];
      } else {
        return null;
      }
    }
  }
}

/** Search ARMv8 sub-64-bit repeating element widths (32..2) for a valid N=0 logical immediate encoding. */
export function xaBeA64EncodeBitmaskSub(u: unknown, esizes: unknown): unknown {
  if ((esizes === null)) {
    return null;
  } else {
    const e = head(esizes);
    const mode = (() => {
      switch (e) {
        case 32n:
        {
          return 4294967296n;
        }
        case 16n:
        {
          return 65536n;
        }
        case 8n:
        {
          return 256n;
        }
        case 4n:
        {
          return 16n;
        }
        default:
        {
          return 4n;
        }
      }
    })();
    const mult = (() => {
      switch (e) {
        case 32n:
        {
          return 4294967297n;
        }
        case 16n:
        {
          return 281479271743489n;
        }
        case 8n:
        {
          return 72340172838076673n;
        }
        case 4n:
        {
          return 1229782938247303441n;
        }
        default:
        {
          return 6148914691236517205n;
        }
      }
    })();
    const hit = xaBeA64EncodeBitmaskSubOne(u, e, mode, mult);
    if ((!(hit === null))) {
      return hit;
    } else {
      return xaBeA64EncodeBitmaskSub(u, tail(esizes));
    }
  }
}

/** Encode a 64-bit integer as an ARMv8 logical bitmask immediate `(N immr imms)` for AND/ORR/EOR/TST, or nil. */
export function xaBeA64EncodeBitmask(val: unknown): unknown {
  if (al_equal(val, 7n)) {
    return [1n, 0n, 2n];
  } else if (al_equal(val, -8n)) {
    return [1n, 61n, 60n];
  } else if (al_equal(val, 248n)) {
    return [1n, 61n, 4n];
  } else if (al_equal(val, 255n)) {
    return [1n, 0n, 7n];
  } else if (al_equal(val, 1n)) {
    return [1n, 0n, 0n];
  } else if (al_equal(val, 3n)) {
    return [1n, 0n, 1n];
  } else if (al_equal(val, 15n)) {
    return [1n, 0n, 3n];
  } else if (al_equal(val, 31n)) {
    return [1n, 0n, 4n];
  } else if (al_equal(val, 63n)) {
    return [1n, 0n, 5n];
  } else if (al_equal(val, 127n)) {
    return [1n, 0n, 6n];
  } else if (al_equal(val, 65535n)) {
    return [1n, 0n, 15n];
  } else if (al_equal(val, 4294967295n)) {
    return [1n, 0n, 31n];
  } else if (al_equal(val, -16n)) {
    return [1n, 60n, 59n];
  } else if (al_equal(val, -4096n)) {
    return [1n, 52n, 51n];
  } else if ((al_equal(val, 0n) || al_equal(val, -1n))) {
    return null;
  } else if (((val > 0n) && (val < 4294967296n))) {
    return xaBeA64EncodeBmU32(val);
  } else if (((val < -1n) && (val >= -4294967296n))) {
    return xaBeA64EncodeBmNeg32(val);
  } else {
    const u = al_mod(val, 18446744073709551616n);
    if ((al_equal(u, 0n) || al_equal(u, 18446744073709551615n))) {
      return null;
    } else {
      const invU = (18446744073709551615n - u);
      const lo1 = al_mod(u, 2n);
      const n1 = (
        (lo1 === 0n)
          ? (() => {
            const m = xaBeA64BitmaskMatchLoop(u, 0n);
            const r = head(m);
            const k = xaBeA64CountOnesU64(tail(m), 0n);
            if (((!(k === null)) && (k >= 1n) && (k <= 63n))) {
              return [1n, (al_wrap((64n - r)) & 63n), al_wrap((k - 1n))];
            } else {
              return null;
            }
          })()
          : (() => {
            const m = xaBeA64BitmaskMatchLoop(invU, 0n);
            const r0 = head(m);
            const k0 = xaBeA64CountOnesU64(tail(m), 0n);
            if (((!(k0 === null)) && (k0 >= 1n) && (k0 <= 63n))) {
              const k = al_wrap((64n - k0));
              const r = al_mod(al_wrap((r0 + k0)), 64n);
              return [1n, (al_wrap((64n - r)) & 63n), al_wrap((k - 1n))];
            } else {
              return null;
            }
          })()
      );
      if ((!(n1 === null))) {
        return n1;
      } else {
        return xaBeA64EncodeBitmaskSub(u, [32n, 16n, 8n, 4n, 2n]);
      }
    }
  }
}

/** Convert an N=1 bitmask opcode (`and-bm`/`orr-bm`/`eor-bm`/`tst-bm`) to its N=0 (`*-bm0`) variant. */
export function xaBeA64Bm0Op(bmOp: unknown): unknown {
  switch (bmOp) {
    case sym("and-bm"):
    {
      return sym("and-bm0");
    }
    case sym("orr-bm"):
    {
      return sym("orr-bm0");
    }
    case sym("eor-bm"):
    {
      return sym("eor-bm0");
    }
    case sym("tst-bm"):
    {
      return sym("tst-bm0");
    }
    default:
    {
      return bmOp;
    }
  }
}

/** Emit a single-instruction logical immediate when the mask encodes cleanly, else materialize via `tmp`. */
export function xaBeA64EmitBitmOpOnto(bmOp: unknown, rrOp: unknown, rd: unknown, rn: unknown, val: unknown, tmp: unknown, acc: unknown): unknown {
  const bm = xaBeA64EncodeBitmask(val);
  if ((!(bm === null))) {
    const op = ((nth(0n, bm) === 1n) ? bmOp : xaBeA64Bm0Op(bmOp));
    return cons([op, rd, rn, nth(1n, bm), nth(2n, bm)], acc);
  } else {
    const __th_1 = acc;
    const __th_2 = xaBeA64EmitImm64Onto(tmp, val, __th_1);
    return cons([rrOp, rd, rn, tmp], __th_2);
  }
}

/** Emit `rd = rn + off` using ADD/SUB imm12, shifted imm12 (<<12), 2-step 24-bit imm, or imm64 + ADD/ADD-EXT. */
export function xaBeA64EmitAddOffOnto(rd: unknown, rn: unknown, off: unknown, tmp: unknown, acc: unknown): unknown {
  if (al_equal(off, 0n)) {
    if ((rd === rn)) {
      return acc;
    } else {
      return cons([sym("mov-rr"), rd, rn], acc);
    }
  } else if (((off > 0n) && (off <= 4095n))) {
    return cons([sym("add-i"), rd, rn, off], acc);
  } else if (((off < 0n) && (off >= -4095n))) {
    return cons([sym("sub-i"), rd, rn, (0n - off)], acc);
  } else if (((off > 0n) && (off <= 16773120n) && (al_mod(off, 4096n) === 0n))) {
    return cons([sym("add-i12"), rd, rn, al_div(off, 4096n)], acc);
  } else if (((off < 0n) && (off >= -16773120n) && (al_mod((0n - off), 4096n) === 0n))) {
    return cons([sym("sub-i12"), rd, rn, al_div((0n - off), 4096n)], acc);
  } else if (((off > 0n) && (off <= 16777215n))) {
    const hi = al_div(off, 4096n);
    const lo = (off & 4095n);
    const __th_1 = acc;
    const __th_2 = cons([sym("add-i12"), rd, rn, hi], __th_1);
    return cons([sym("add-i"), rd, rd, lo], __th_2);
  } else if (((off < 0n) && (off >= -16777215n))) {
    const a = (0n - off);
    const hi = al_div(a, 4096n);
    const lo = (a & 4095n);
    const __th_1 = acc;
    const __th_2 = cons([sym("sub-i12"), rd, rn, hi], __th_1);
    return cons([sym("sub-i"), rd, rd, lo], __th_2);
  } else {
    const treg = (((rd === rn) || (rd === 31n)) ? tmp : rd);
    const __th_1 = acc;
    const __th_2 = xaBeA64EmitImm64Onto(treg, off, __th_1);
    return cons([(((rd === 31n) || (rn === 31n)) ? sym("add-ext") : sym("add-r")), rd, rn, treg], __th_2);
  }
}

/**
 * Smart load/store with arbitrary offset:
 * `width-kind`: 'x 'w 'sw 'h 'sh 'b 'sb 'd 's 'q
 * Map a width-kind symbol (`x/w/sw/h/sh/b/sb/d/s/q`) to its unscaled LDUR* mnemonic.
 */
export function xaBeA64LdUnscaledOp(wk: unknown): unknown {
  switch (wk) {
    case sym("x"):
    {
      return sym("ldur-x");
    }
    case sym("w"):
    {
      return sym("ldur-w");
    }
    case sym("sw"):
    {
      return sym("ldursw-x");
    }
    case sym("h"):
    {
      return sym("ldur-h");
    }
    case sym("sh"):
    {
      return sym("ldursh-x");
    }
    case sym("b"):
    {
      return sym("ldur-b");
    }
    case sym("sb"):
    {
      return sym("ldursb-x");
    }
    case sym("d"):
    {
      return sym("ldur-d");
    }
    case sym("s"):
    {
      return sym("ldur-s");
    }
    case sym("q"):
    {
      return sym("ldur-q");
    }
    default:
    {
      return sym("ldur-x");
    }
  }
}

/** Map a width-kind symbol (`x/w/h/b/d/s/q`) to its unscaled STUR* mnemonic. */
export function xaBeA64StUnscaledOp(wk: unknown): unknown {
  switch (wk) {
    case sym("x"):
    {
      return sym("stur-x");
    }
    case sym("w"):
    {
      return sym("stur-w");
    }
    case sym("h"):
    {
      return sym("stur-h");
    }
    case sym("b"):
    {
      return sym("stur-b");
    }
    case sym("d"):
    {
      return sym("stur-d");
    }
    case sym("s"):
    {
      return sym("stur-s");
    }
    case sym("q"):
    {
      return sym("stur-q");
    }
    default:
    {
      return sym("stur-x");
    }
  }
}

/** Map a width-kind symbol (`x/w/sw/h/sh/b/sb/d/s/q`) to its scaled unsigned-offset LDR* mnemonic. */
export function xaBeA64LdScaledOp(wk: unknown): unknown {
  switch (wk) {
    case sym("x"):
    {
      return sym("ldr-x");
    }
    case sym("w"):
    {
      return sym("ldr-w");
    }
    case sym("sw"):
    {
      return sym("ldrsw-x");
    }
    case sym("h"):
    {
      return sym("ldr-h");
    }
    case sym("sh"):
    {
      return sym("ldrsh-x");
    }
    case sym("b"):
    {
      return sym("ldr-b");
    }
    case sym("sb"):
    {
      return sym("ldrsb-x");
    }
    case sym("d"):
    {
      return sym("ldr-d");
    }
    case sym("s"):
    {
      return sym("ldr-s");
    }
    case sym("q"):
    {
      return sym("ldr-q");
    }
    default:
    {
      return sym("ldr-x");
    }
  }
}

/** Map a width-kind symbol (`x/w/h/b/d/s/q`) to its scaled unsigned-offset STR* mnemonic. */
export function xaBeA64StScaledOp(wk: unknown): unknown {
  switch (wk) {
    case sym("x"):
    {
      return sym("str-x");
    }
    case sym("w"):
    {
      return sym("str-w");
    }
    case sym("h"):
    {
      return sym("str-h");
    }
    case sym("b"):
    {
      return sym("str-b");
    }
    case sym("d"):
    {
      return sym("str-d");
    }
    case sym("s"):
    {
      return sym("str-s");
    }
    case sym("q"):
    {
      return sym("str-q");
    }
    default:
    {
      return sym("str-x");
    }
  }
}

/** Return the natural byte alignment/scale (1, 2, 4, 8, or 16) for a load/store width-kind. */
export function xaBeA64WkScale(wk: unknown): unknown {
  switch (wk) {
    case sym("x"):
    case sym("d"):
    {
      return 8n;
    }
    case sym("w"):
    case sym("sw"):
    case sym("s"):
    {
      return 4n;
    }
    case sym("h"):
    case sym("sh"):
    {
      return 2n;
    }
    case sym("b"):
    case sym("sb"):
    {
      return 1n;
    }
    case sym("q"):
    {
      return 16n;
    }
    default:
    {
      return 8n;
    }
  }
}

/** Test whether an offset fits directly in either LDUR/STUR simm9 [-256, 255] or scaled imm12. */
export function xaBeA64OffDirectP(off: unknown, scale: unknown): unknown {
  return (
    (al_bool((off >= -256n)) && al_bool((off <= 255n))) ||
    (
      al_bool((off >= 0n)) &&
      (al_bool((off <= (4095n * scale))) && al_equal(al_mod(off, scale), 0n))
    )
  );
}

/** Emit a load from `[rn + off]` using LDUR/LDR, 2-insn `add-i12/sub-i12 + mem` for 24-bit offsets, else addr + LDR. */
export function xaBeA64EmitLoadOffOnto(wk: unknown, rt: unknown, rn: unknown, off: unknown, tmpHint: unknown, acc: unknown): unknown {
  const scale = xaBeA64WkScale(wk);
  if (((off >= -256n) && (off <= 255n))) {
    return cons([xaBeA64LdUnscaledOp(wk), rt, rn, off], acc);
  } else if (((off >= 0n) && (off <= (4095n * scale)) && al_equal(al_mod(off, scale), 0n))) {
    return cons([xaBeA64LdScaledOp(wk), rt, rn, off], acc);
  } else {
    const isFp = (al_eq(wk, sym("d")) || (al_eq(wk, sym("s")) || al_eq(wk, sym("q"))));
    const areg = ((!al_truthy(isFp)) ? (((rt >= 0n) && (rt <= 30n) && (!(rt === rn))) ? rt : tmpHint) : tmpHint);
    if (((off > 0n) && (off <= 16777215n))) {
      const hi = al_div(off, 4096n);
      const lo = (off & 4095n);
      if ((al_mod(lo, scale) === 0n)) {
        const __th_1 = acc;
        const __th_2 = cons([sym("add-i12"), areg, rn, hi], __th_1);
        return cons([xaBeA64LdScaledOp(wk), rt, areg, lo], __th_2);
      } else if ((lo <= 255n)) {
        const __th_1 = acc;
        const __th_2 = cons([sym("add-i12"), areg, rn, hi], __th_1);
        return cons([xaBeA64LdUnscaledOp(wk), rt, areg, lo], __th_2);
      } else {
        const acc1 = xaBeA64EmitAddOffOnto(areg, rn, off, ((areg === 17n) ? 16n : 17n), acc);
        return cons([xaBeA64LdScaledOp(wk), rt, areg, 0n], acc1);
      }
    } else if (((off < -256n) &&
      (off >= -16777215n) &&
      (al_div((0n - off), 4096n) > 0n) &&
      (((0n - off) & 4095n) <= 256n))) {
      const a = (0n - off);
      const hi = al_div(a, 4096n);
      const lo = (a & 4095n);
      const __th_1 = acc;
      const __th_2 = cons([sym("sub-i12"), areg, rn, hi], __th_1);
      return cons([xaBeA64LdUnscaledOp(wk), rt, areg, al_wrap((0n - lo))], __th_2);
    } else {
      const acc1 = xaBeA64EmitAddOffOnto(areg, rn, off, ((areg === 17n) ? 16n : 17n), acc);
      return cons([xaBeA64LdScaledOp(wk), rt, areg, 0n], acc1);
    }
  }
}

/**
 * Emit a store to `[rn + off]` using STUR/STR, 2-insn `add-i12/sub-i12 + mem` for 24-bit offsets, else addr + STR
 * (preserving live `rt`/`rn` and adjusting `off` by +16 if an emergency stack push is needed when `rn == sp`).
 */
export function xaBeA64EmitStoreOffOnto(wk: unknown, rt: unknown, rn: unknown, off: unknown, tmpHint: unknown, acc: unknown): unknown {
  const scale = xaBeA64WkScale(wk);
  if (((off >= -256n) && (off <= 255n))) {
    return cons([xaBeA64StUnscaledOp(wk), rt, rn, off], acc);
  } else if (((off >= 0n) && (off <= (4095n * scale)) && al_equal(al_mod(off, scale), 0n))) {
    return cons([xaBeA64StScaledOp(wk), rt, rn, off], acc);
  } else {
    const isFp = (al_eq(wk, sym("d")) || (al_eq(wk, sym("s")) || al_eq(wk, sym("q"))));
    const cand = (((!al_truthy(isFp)) && (tmpHint === rt)) ? ((tmpHint === 17n) ? 16n : 17n) : tmpHint);
    const areg = ((cand === rn) ? ((cand === 17n) ? 16n : 17n) : cand);
    if ((((!al_truthy(isFp)) && (areg === rt)) || (areg === rn))) {
      const sreg = (((!(rt === 15n)) && (!(rn === 15n))) ? 15n : (((!(rt === 14n)) && (!(rn === 14n))) ? 14n : 13n));
      const __th_1 = acc;
      const __th_2 = cons([sym("sub-i"), 31n, 31n, 16n], __th_1);
      const __th_3 = cons([sym("str-x"), sreg, 31n, 0n], __th_2);
      const __th_4 = xaBeA64EmitAddOffOnto(sreg, rn, ((rn === 31n) ? al_wrap((off + 16n)) : off), sreg, __th_3);
      const __th_5 = cons([xaBeA64StScaledOp(wk), rt, sreg, 0n], __th_4);
      const __th_6 = cons([sym("ldr-x"), sreg, 31n, 0n], __th_5);
      return cons([sym("add-i"), 31n, 31n, 16n], __th_6);
    } else if (((off > 0n) && (off <= 16777215n))) {
      const hi = al_div(off, 4096n);
      const lo = (off & 4095n);
      if ((al_mod(lo, scale) === 0n)) {
        const __th_1 = acc;
        const __th_2 = cons([sym("add-i12"), areg, rn, hi], __th_1);
        return cons([xaBeA64StScaledOp(wk), rt, areg, lo], __th_2);
      } else if ((lo <= 255n)) {
        const __th_1 = acc;
        const __th_2 = cons([sym("add-i12"), areg, rn, hi], __th_1);
        return cons([xaBeA64StUnscaledOp(wk), rt, areg, lo], __th_2);
      } else {
        const acc1 = xaBeA64EmitAddOffOnto(areg, rn, off, ((areg === 17n) ? 16n : 17n), acc);
        return cons([xaBeA64StScaledOp(wk), rt, areg, 0n], acc1);
      }
    } else if (((off < -256n) &&
      (off >= -16777215n) &&
      (al_div((0n - off), 4096n) > 0n) &&
      (((0n - off) & 4095n) <= 256n))) {
      const a = (0n - off);
      const hi = al_div(a, 4096n);
      const lo = (a & 4095n);
      const __th_1 = acc;
      const __th_2 = cons([sym("sub-i12"), areg, rn, hi], __th_1);
      return cons([xaBeA64StUnscaledOp(wk), rt, areg, al_wrap((0n - lo))], __th_2);
    } else {
      const acc1 = xaBeA64EmitAddOffOnto(areg, rn, off, ((areg === 17n) ? 16n : 17n), acc);
      return cons([xaBeA64StScaledOp(wk), rt, areg, 0n], acc1);
    }
  }
}

/** Compute the byte padding needed to advance `pos` to the next multiple of power-of-2 `align` (or general `align`). */
export function xaBeA64AlignPad(pos: unknown, align: unknown): unknown {
  const rem = (((align & al_wrap((align - 1n))) === 0n) ? (pos & al_wrap((align - 1n))) : al_mod(pos, align));
  if ((rem === 0n)) {
    return 0n;
  } else {
    return al_wrap((align - rem));
  }
}

/** Test whether an assembler form is a data/directive item rather than an executable instruction. */
export function xaBeA64DataFormP(op: unknown): unknown {
  return (
    al_eq(op, sym("lbl")) ||
    (
      al_eq(op, sym("align8")) ||
      (
        al_eq(op, sym("align16")) ||
        (
          al_eq(op, sym("align32")) ||
          (
            al_eq(op, sym("u64")) ||
            (
              al_eq(op, sym("u64-lbl")) ||
              (al_eq(op, sym("addr")) || (al_eq(op, sym("bytes")) || al_eq(op, sym("zeros"))))
            )
          )
        )
      )
    )
  );
}

/** Push `n` AArch64 `nop` (`0xd503201f`) 4-byte chunks onto `acc` (in reverse order). */
// local
function xaBeA64PushNopsEnc(n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaBeA64PushNopsEnc(al_wrap((n - 1n)), cons(xaPkU32(3573751839n), acc));
  }
}

/** Bind queued label names to a virtual address and code/data flag, rejecting duplicate definitions. */
export function xaBeA64BindPending(pending: unknown, vaddr: unknown, codeP: unknown, lbls: unknown): unknown {
  if ((pending === null)) {
    return lbls;
  } else {
    const nm = head(pending);
    if (lbls.has(nm)) {
      throw new Error(("Duplicate AArch64 label: " + al_str(nm)));
    } else {
      return xaBeA64BindPending(tail(pending), vaddr, codeP, mapPut(lbls, nm, cons(vaddr, codeP)));
    }
  }
}

/** Return the encoded byte length of one AArch64 instruction, far-branch pair (8B), or data directive. */
export function xaBeA64FormSize(form: unknown, pos: unknown): unknown {
  const op = head(form);
  switch (op) {
    case sym("lbl"):
    {
      return 0n;
    }
    case sym("align8"):
    {
      return xaBeA64AlignPad(pos, 8n);
    }
    case sym("align16"):
    {
      return xaBeA64AlignPad(pos, 16n);
    }
    case sym("align32"):
    {
      return xaBeA64AlignPad(pos, 32n);
    }
    case sym("u64"):
    case sym("u64-lbl"):
    case sym("addr"):
    {
      return 8n;
    }
    case sym("bytes"):
    {
      return al_len(nth(1n, form));
    }
    case sym("zeros"):
    {
      const cnt = nth(1n, form);
      if ((cnt > 0n)) {
        return cnt;
      } else {
        return 0n;
      }
    }
    case sym("adr-lbl"):
    case sym("adr-lbl-add"):
    case sym("adr-ldr-x"):
    case sym("adr-str-x"):
    case sym("adrp-lbl"):
    case sym("adrp-add-lbl"):
    case sym("adrp-ldr-lbl"):
    case sym("adrp-str-lbl"):
    case sym("adr-ldr-w"):
    case sym("adr-ldr-h"):
    case sym("adr-ldr-b"):
    case sym("adr-str-w"):
    case sym("adr-str-h"):
    case sym("adr-str-b"):
    case sym("bcond-far"):
    case sym("cbz-far"):
    case sym("cbnz-far"):
    case sym("tbz-far"):
    case sym("tbnz-far"):
    {
      return 8n;
    }
    case sym("qs-chk"):
    {
      return 12n;
    }
    default:
    {
      return 4n;
    }
  }
}

/** Pass-1 layout walk assigning virtual addresses to all labels and checking 4-byte instruction alignment. */
export function xaBeA64LayoutLoop(forms: unknown, pos: unknown, vbase: unknown, pending: unknown, lbls: unknown): unknown {
  if ((forms === null)) {
    return cons(pos, ((pending === null) ? lbls : xaBeA64BindPending(pending, (vbase + pos), null, lbls)));
  } else {
    const form = head(forms);
    const op = head(form);
    switch (op) {
      case sym("lbl"):
      {
        return xaBeA64LayoutLoop(tail(forms), pos, vbase, cons(head(tail(form)), pending), lbls);
      }
      case sym("align8"):
      case sym("align16"):
      case sym("align32"):
      {
        const pad = xaBeA64AlignPad(pos, (al_eq(op, sym("align32")) ? 32n : (al_eq(op, sym("align16")) ? 16n : 8n)));
        return xaBeA64LayoutLoop(tail(forms), al_wrap((pos + pad)), vbase, pending, lbls);
      }
      case sym("u64"):
      case sym("u64-lbl"):
      case sym("addr"):
      case sym("bytes"):
      case sym("zeros"):
      {
        const sz = xaBeA64FormSize(form, pos);
        return xaBeA64LayoutLoop(tail(forms), al_wrap((pos + sz)), vbase, null, ((pending === null) ? lbls : xaBeA64BindPending(pending, (vbase + pos), null, lbls)));
      }
      default:
      {
        if ((!((pos & 3n) === 0n))) {
          throw new Error(("Unaligned AArch64 instruction at " + al_str(pos)));
        } else {
          const sz = (() => {
            switch (op) {
              case sym("adr-lbl"):
              case sym("adr-lbl-add"):
              case sym("adr-ldr-x"):
              case sym("adr-str-x"):
              case sym("adrp-lbl"):
              case sym("adrp-add-lbl"):
              case sym("adrp-ldr-lbl"):
              case sym("adrp-str-lbl"):
              case sym("adr-ldr-w"):
              case sym("adr-ldr-h"):
              case sym("adr-ldr-b"):
              case sym("adr-str-w"):
              case sym("adr-str-h"):
              case sym("adr-str-b"):
              case sym("bcond-far"):
              case sym("cbz-far"):
              case sym("cbnz-far"):
              case sym("tbz-far"):
              case sym("tbnz-far"):
              {
                return 8n;
              }
              default:
              {
                return 4n;
              }
            }
          })();
          return xaBeA64LayoutLoop(tail(forms), al_wrap((pos + sz)), vbase, null, ((pending === null) ? lbls : xaBeA64BindPending(pending, (vbase + pos), true, lbls)));
        }
      }
    }
  }
}

/** Rewrite out-of-range conditional branches (`bcond`/`cbz`/`cbnz` > ±1 MiB, `tbz`/`tbnz` > ±32 KiB) to `*-far`. */
export function xaBeA64WidenBcondLoop(forms: unknown, pos: unknown, vbase: unknown, lbls: unknown, changed: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return cons(changed, reverse(acc));
  } else {
    const form = head(forms);
    const op = head(form);
    const sz = xaBeA64FormSize(form, pos);
    if ((al_eq(op, sym("bcond")) || al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz")))) {
      const tgt = xaBeA64LookupLbl(nth(2n, form), lbls, true);
      const delta = (tgt - (vbase + pos));
      if (((delta < -1048576n) || (delta >= 1048576n))) {
        const farOp = (() => {
          switch (op) {
            case sym("bcond"):
            {
              return sym("bcond-far");
            }
            case sym("cbz"):
            {
              return sym("cbz-far");
            }
            default:
            {
              return sym("cbnz-far");
            }
          }
        })();
        return xaBeA64WidenBcondLoop(tail(forms), (pos + sz), vbase, lbls, true, cons([farOp, nth(1n, form), nth(2n, form)], acc));
      } else {
        return xaBeA64WidenBcondLoop(tail(forms), (pos + sz), vbase, lbls, changed, cons(form, acc));
      }
    } else if ((al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz")))) {
      const tgt = xaBeA64LookupLbl(nth(3n, form), lbls, true);
      const delta = (tgt - (vbase + pos));
      if (((delta < -32768n) || (delta >= 32768n))) {
        const farOp = (al_eq(op, sym("tbz")) ? sym("tbz-far") : sym("tbnz-far"));
        return xaBeA64WidenBcondLoop(tail(forms), (pos + sz), vbase, lbls, true, cons([farOp, nth(1n, form), nth(2n, form), nth(3n, form)], acc));
      } else {
        return xaBeA64WidenBcondLoop(tail(forms), (pos + sz), vbase, lbls, changed, cons(form, acc));
      }
    } else {
      return xaBeA64WidenBcondLoop(tail(forms), (pos + sz), vbase, lbls, changed, cons(form, acc));
    }
  }
}

/** Fast check for any `tbz`/`tbnz` exceeding ±32 KiB when total code span is between 32 KiB and 1 MiB. */
export function xaBeA64HasOobTbzP(forms: unknown, pos: unknown, vbase: unknown, lbls: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else {
    const form = head(forms);
    const op = head(form);
    const sz = xaBeA64FormSize(form, pos);
    if (((al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))) &&
      al_truthy((() => {
        const delta = (xaBeA64LookupLbl(nth(3n, form), lbls, true) - (vbase + pos));
        return (al_bool((delta < -32768n)) || al_bool((delta >= 32768n)));
      })()))) {
      return true;
    } else {
      return xaBeA64HasOobTbzP(tail(forms), (pos + sz), vbase, lbls);
    }
  }
}

/** Iterate layout and conditional-branch widening until all branch displacements fit their instruction ranges. */
export function xaBeA64LayoutCodeFixpoint(forms: unknown, startPos: unknown, vbase: unknown): unknown {
  const lay = xaBeA64LayoutLoop(forms, startPos, vbase, null, new Map());
  const span = (head(lay) - startPos);
  if ((span < 32768n)) {
    return [head(lay), tail(lay), forms];
  } else if (((span < 1048576n) && (!(al_truthy(xaBeA64HasOobTbzP(forms, startPos, vbase, tail(lay))))))) {
    return [head(lay), tail(lay), forms];
  } else {
    const wr = xaBeA64WidenBcondLoop(forms, startPos, vbase, tail(lay), null, null);
    if (al_truthy(head(wr))) {
      return xaBeA64LayoutCodeFixpoint(tail(wr), startPos, vbase);
    } else {
      return [head(lay), tail(lay), forms];
    }
  }
}

/**
 * Pass-2 encoder converting laid-out code (`code-p = t`) or data (`code-p = nil`) forms into little-endian chunks.
 * Emits AArch64 `nop` (`0xd503201f`) padding for `align32` in code, and zero bytes in data.
 */
export function xaBeA64EncodeLoopEx(forms: unknown, pos: unknown, vbase: unknown, lbls: unknown, codeP: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const form = head(forms);
    const op = head(form);
    switch (op) {
      case sym("lbl"):
      {
        return xaBeA64EncodeLoopEx(tail(forms), pos, vbase, lbls, codeP, acc);
      }
      case sym("align8"):
      case sym("align16"):
      case sym("align32"):
      {
        const pad = xaBeA64AlignPad(pos, (al_eq(op, sym("align32")) ? 32n : (al_eq(op, sym("align16")) ? 16n : 8n)));
        return xaBeA64EncodeLoopEx(tail(forms), (pos + pad), vbase, lbls, codeP, (
          (al_truthy(codeP) && al_eq(op, sym("align32")) && ((pad & 3n) === 0n))
            ? xaBeA64PushNopsEnc((pad >> 2n), acc)
            : xaPushZerosRaw(pad, acc)
        ));
      }
      case sym("zeros"):
      {
        const cnt = nth(1n, form);
        if ((cnt > 0n)) {
          return xaBeA64EncodeLoopEx(tail(forms), (pos + cnt), vbase, lbls, codeP, xaPushZerosRaw(cnt, acc));
        } else {
          return xaBeA64EncodeLoopEx(tail(forms), pos, vbase, lbls, codeP, acc);
        }
      }
      case sym("bytes"):
      {
        const s = nth(1n, form);
        return xaBeA64EncodeLoopEx(tail(forms), (pos + al_len(s)), vbase, lbls, codeP, xaPushAsciiRaw(s, acc));
      }
      case sym("u64"):
      {
        return xaBeA64EncodeLoopEx(tail(forms), (pos + 8n), vbase, lbls, codeP, xaPushU64Raw(nth(1n, form), acc));
      }
      case sym("u64-lbl"):
      case sym("addr"):
      {
        const tgt = xaBeA64LookupLbl(nth(1n, form), lbls, null);
        const addend = ((xaListLen(form) >= 3n) ? nth(2n, form) : 0n);
        return xaBeA64EncodeLoopEx(tail(forms), (pos + 8n), vbase, lbls, codeP, xaPushU64Raw((tgt + addend), acc));
      }
      case sym("adr-lbl"):
      {
        const ws = xaBeA64AdrpWords(nth(1n, form), nth(2n, form), (vbase + pos), lbls);
        return xaBeA64EncodeLoopEx(tail(forms), (pos + 8n), vbase, lbls, codeP, cons(xaPkU32(tail(ws)), cons(xaPkU32(head(ws)), acc)));
      }
      case sym("adr-lbl-add"):
      {
        const ws = xaBeA64AdrpAddWords(nth(1n, form), nth(2n, form), nth(3n, form), (vbase + pos), lbls);
        return xaBeA64EncodeLoopEx(tail(forms), (pos + 8n), vbase, lbls, codeP, cons(xaPkU32(tail(ws)), cons(xaPkU32(head(ws)), acc)));
      }
      case sym("adr-ldr-x"):
      {
        const ws = xaBeA64AdrpLdrWords(nth(1n, form), nth(2n, form), (vbase + pos), lbls);
        return xaBeA64EncodeLoopEx(tail(forms), (pos + 8n), vbase, lbls, codeP, cons(xaPkU32(tail(ws)), cons(xaPkU32(head(ws)), acc)));
      }
      case sym("adr-str-x"):
      {
        const ws = xaBeA64AdrpStrWords(nth(1n, form), nth(2n, form), nth(3n, form), (vbase + pos), lbls);
        return xaBeA64EncodeLoopEx(tail(forms), (pos + 8n), vbase, lbls, codeP, cons(xaPkU32(tail(ws)), cons(xaPkU32(head(ws)), acc)));
      }
      case sym("bcond-far"):
      {
        const ws = xaBeA64BcondFarWords(nth(1n, form), nth(2n, form), (vbase + pos), lbls);
        return xaBeA64EncodeLoopEx(tail(forms), (pos + 8n), vbase, lbls, codeP, cons(xaPkU32(tail(ws)), cons(xaPkU32(head(ws)), acc)));
      }
      case sym("cbz-far"):
      case sym("cbnz-far"):
      {
        const ws = xaBeA64CbzFarWords(al_eq(op, sym("cbnz-far")), nth(1n, form), nth(2n, form), (vbase + pos), lbls);
        return xaBeA64EncodeLoopEx(tail(forms), (pos + 8n), vbase, lbls, codeP, cons(xaPkU32(tail(ws)), cons(xaPkU32(head(ws)), acc)));
      }
      case sym("tbz-far"):
      case sym("tbnz-far"):
      {
        const ws = xaBeA64TbzFarWords(al_eq(op, sym("tbnz-far")), nth(1n, form), nth(2n, form), nth(3n, form), (vbase + pos), lbls);
        return xaBeA64EncodeLoopEx(tail(forms), (pos + 8n), vbase, lbls, codeP, cons(xaPkU32(tail(ws)), cons(xaPkU32(head(ws)), acc)));
      }
      default:
      {
        const w = xaBeA64InstWord(form, (vbase + pos), lbls);
        return xaBeA64EncodeLoopEx(tail(forms), (pos + 4n), vbase, lbls, codeP, cons(xaPkU32(w), acc));
      }
    }
  }
}

/** Pass-2 code encoder converting laid-out code forms into packed little-endian byte chunks. */
export function xaBeA64EncodeLoop(forms: unknown, pos: unknown, vbase: unknown, lbls: unknown, acc: unknown): unknown {
  return xaBeA64EncodeLoopEx(forms, pos, vbase, lbls, true, acc);
}

/** Emit the 64-byte ELF64 executable header for Linux AArch64 (`e_machine = EM_AARCH64 = 183`). */
export function xaBeA64PushEhdr(entry: unknown, phnum: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons(xaPk4(127n, 69n, 76n, 70n), __th_1);
  const __th_3 = cons(xaPk4(2n, 1n, 1n, 0n), __th_2);
  const __th_4 = cons(-8n, __th_3);
  const __th_5 = cons(xaPk4(2n, 0n, 183n, 0n), __th_4);
  const __th_6 = cons(xaPk4(1n, 0n, 0n, 0n), __th_5);
  const __th_7 = xaPushU64Raw(entry, __th_6);
  const __th_8 = xaPushU64Raw(64n, __th_7);
  const __th_9 = cons(-12n, __th_8);
  const __th_10 = cons(xaPk4(64n, 0n, 56n, 0n), __th_9);
  const __th_11 = cons(xaPkU32(phnum), __th_10);
  return cons(-4n, __th_11);
}

/** Emit one 56-byte `PT_LOAD` ELF64 program header describing an RX code or RW data+bss segment. */
export function xaBeA64PushPhdr(flags: unknown, off: unknown, vaddr: unknown, filesz: unknown, memsz: unknown, align: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons(xaPkU32(1n), __th_1);
  const __th_3 = cons(xaPkU32(flags), __th_2);
  const __th_4 = xaPushU64Raw(off, __th_3);
  const __th_5 = xaPushU64Raw(vaddr, __th_4);
  const __th_6 = xaPushU64Raw(vaddr, __th_5);
  const __th_7 = xaPushU64Raw(filesz, __th_6);
  const __th_8 = xaPushU64Raw(memsz, __th_7);
  return xaPushU64Raw(align, __th_8);
}

/**
 * File offset and virtual address of the RW data segment behind `code-end` code bytes, as (offset . vaddr). The
 * offset is only 16-byte aligned, so no zero padding fills the file up to a 64 KiB boundary; the address keeps
 * it congruent modulo the 64 KiB maximum page size and starts past the code segment's last 64 KiB page, so
 * 4/16/64 KiB page kernels and qemu-aarch64 map the two segments without overlap.
 */
export function xaBeA64DataSegLayout(codeEnd: bigint, vbase: bigint): unknown {
  const off = xaBeA64AlignUp(codeEnd, 16n);
  return cons(off, ((vbase + xaBeA64AlignUp(codeEnd, 65536n)) + (off & 65535n)));
}

/**
 * Two-segment static Linux AArch64 ELF64 writer:
 * Segment 0 (RX): ELF header + 2 Phdrs (176B) + 16B zero pad (32B aligned, 0x4000c0) + code-forms
 * Segment 1 (RW): data-forms + bss, unpadded in the file and 64 KiB page-congruent in memory
 */
export function xaBeA64EmitElf(codeForms: unknown, dataForms: unknown, bssSize: unknown): unknown {
  const vbase = 4194304n;
  const codeOff = xaElfCodeOff();
  const cinfo = xaBeA64LayoutCodeFixpoint(codeForms, codeOff, vbase);
  const codeEnd = nth(0n, cinfo);
  const tbl1 = nth(1n, cinfo);
  const wcode = nth(2n, cinfo);
  const dseg = xaBeA64DataSegLayout(codeEnd, vbase);
  const dataOff = head(dseg);
  const dataVaddr = tail(dseg);
  const dlay = xaBeA64LayoutLoop(dataForms, 0n, dataVaddr, null, tbl1);
  const dataSz = head(dlay);
  const tbl2 = tail(dlay);
  const bssPad = xaBeA64AlignPad(dataSz, 8n);
  const bssVaddr = ((dataVaddr + dataSz) + bssPad);
  const tbl3 = mapPut(tbl2, "xa_bss_base", cons(bssVaddr, null));
  const entry = xaBeA64LookupLbl("_start", tbl3, true);
  const dmemsz = ((dataSz + bssPad) + bssSize);
  const r0 = xaBeA64PushEhdr(entry, 2n, null);
  const r1 = xaBeA64PushPhdr(5n, 0n, vbase, codeEnd, codeEnd, 65536n, r0);
  const r2 = xaBeA64PushPhdr(6n, dataOff, dataVaddr, dataSz, dmemsz, 65536n, r1);
  const r2p = xaPushZerosRaw(xaElfHdrPad(codeOff, 176n), r2);
  const r3 = xaBeA64EncodeLoop(wcode, codeOff, vbase, tbl3, r2p);
  const gap = (dataOff - codeEnd);
  const r4 = xaPushZerosRaw(gap, r3);
  const r5 = xaBeA64EncodeLoopEx(dataForms, 0n, dataVaddr, tbl3, null, r4);
  const totBytes = (dataOff + dataSz);
  return cons(totBytes, reverse(r5));
}

/** Push one packed instruction word onto the reversed chunk list shared with the x86-64 encoder. */
// local
function xaBeA64ObjPushU32(w: unknown, acc: unknown): unknown {
  return cons(xaPkU32(w), acc);
}

/** Keep the existing modulo-2^64 encoding of arbitrary integer data words. */
// local
function xaBeA64ObjPushU64(v: unknown, acc: unknown): unknown {
  const u = ((v < 0n) ? (v + 18446744073709551616n) : v);
  const lo = al_mod(u, 4294967296n);
  const hi = al_mod(al_div(u, 4294967296n), 4294967296n);
  return xaBeA64ObjPushU32(hi, xaBeA64ObjPushU32(lo, acc));
}

/** Query an option from an opts map or alist, returning `default` when absent. */
export function xaBeA64ObjOpt(opts: unknown, key: unknown, default_: unknown): unknown {
  if ((opts === null)) {
    return default_;
  } else if (pairp(opts)) {
    const h = head(opts);
    if ((pairp(h) && (al_equal(head(h), key) || al_equal(al_str(head(h)), al_str(key))))) {
      return tail(h);
    } else {
      return xaBeA64ObjOpt(tail(opts), key, default_);
    }
  } else {
    const v = (opts.get(key) ?? null);
    if ((v === null)) {
      return default_;
    } else {
      return v;
    }
  }
}

/** Build a name -> t membership map from a list of external symbol name strings. */
export function xaBeA64ObjExtSet(exts: unknown, m: unknown): unknown {
  if ((exts === null)) {
    return m;
  } else {
    return xaBeA64ObjExtSet(tail(exts), mapPut(m, head(exts), true));
  }
}

/** Build a name -> offset map for extra .bss labels supplied via opts. */
export function xaBeA64ObjBssMap(pairs: unknown, m: unknown): unknown {
  if ((pairs === null)) {
    return m;
  } else {
    const p = head(pairs);
    return xaBeA64ObjBssMap(tail(pairs), mapPut(m, head(p), tail(p)));
  }
}

/** Classify a symbolic relocation target into its section/binding kind (text, data, bss, or ext). */
export function xaBeA64ObjSymKind(name: unknown, textLbls: unknown, dataLbls: unknown, bssLbls: unknown, extSet: unknown): unknown {
  if (((!(textLbls === null)) && textLbls.has(name))) {
    return sym("text");
  } else if (((!(dataLbls === null)) && dataLbls.has(name))) {
    return sym("data");
  } else if (((!(bssLbls === null)) && bssLbls.has(name))) {
    return sym("bss");
  } else if (((!(extSet === null)) && extSet.has(name))) {
    return sym("ext");
  } else {
    throw new Error(("xa-be-a64-emit-obj-bundle: unresolved symbol: " + al_str(name)));
  }
}

/** Select the AArch64 scaled LDR/STR base opcode and relocation kind for a bit width (8, 16, 32, or 64). */
export function xaBeA64ObjLdstInfo(isStore: unknown, width: unknown): unknown {
  switch (width) {
    case 64n:
    {
      return cons((al_truthy(isStore) ? 4177526784n : 4181721088n), sym("a64-ldst64-lo12"));
    }
    case 32n:
    {
      return cons((al_truthy(isStore) ? 3103784960n : 3107979264n), sym("a64-ldst32-lo12"));
    }
    case 16n:
    {
      return cons((al_truthy(isStore) ? 2030043136n : 2034237440n), sym("a64-ldst16-lo12"));
    }
    case 8n:
    {
      return cons((al_truthy(isStore) ? 956301312n : 960495616n), sym("a64-ldst8-lo12"));
    }
    default:
    {
      throw new Error(("xa-be-a64-emit-obj-bundle: unsupported ldst width: " + al_str(width)));
    }
  }
}

/** Collect ordered label definitions from a code or data form list into ObjBundle local-def records. */
export function xaBeA64ObjCollectDefs(forms: unknown, sec: unknown, lbls: unknown, kind: unknown, seen: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const form = head(forms);
    if ((pairp(form) && al_eq(head(form), sym("lbl")))) {
      const nm = nth(1n, form);
      if (((!stringp(nm)) || seen.has(nm))) {
        return xaBeA64ObjCollectDefs(tail(forms), sec, lbls, kind, seen, acc);
      } else {
        const info = (lbls.get(nm) ?? null);
        const off = (pairp(info) ? head(info) : info);
        return xaBeA64ObjCollectDefs(tail(forms), sec, lbls, kind, mapPut(seen, nm, true), cons(xaObjMkSym(nm, sec, off, 0n, kind), acc));
      }
    } else {
      return xaBeA64ObjCollectDefs(tail(forms), sec, lbls, kind, seen, acc);
    }
  }
}

/** Collect .bss local-def records from (name . off) pairs plus xa_bss_base. */
export function xaBeA64ObjCollectBssDefs(pairs: unknown, seen: unknown, acc: unknown): unknown {
  if ((pairs === null)) {
    return reverse(acc);
  } else {
    const p = head(pairs);
    const nm = head(p);
    const off = tail(p);
    if (seen.has(nm)) {
      return xaBeA64ObjCollectBssDefs(tail(pairs), seen, acc);
    } else {
      return xaBeA64ObjCollectBssDefs(tail(pairs), mapPut(seen, nm, true), cons(xaObjMkSym(nm, sym("bss"), off, 0n, sym("obj")), acc));
    }
  }
}

/** Resolve user-supplied global-defs entries (5-tuple, (c-name . lbl-name), or string) to ObjBundle sym records. */
export function xaBeA64ObjResolveGlobals(gdefs: unknown, textLbls: unknown, dataLbls: unknown, bssLbls: unknown, acc: unknown): unknown {
  if ((gdefs === null)) {
    return reverse(acc);
  } else {
    const g = head(gdefs);
    if ((pairp(g) && (xaListLen(g) >= 5n) && numberp(xaObjSymOff(g)))) {
      return xaBeA64ObjResolveGlobals(tail(gdefs), textLbls, dataLbls, bssLbls, cons(g, acc));
    } else {
      const cname = (stringp(g) ? g : ((pairp(g) && (xaListLen(g) >= 5n)) ? xaObjSymName(g) : (pairp(g) ? head(g) : (() => { throw new Error("xa-be-a64-emit-obj-bundle: invalid global-def"); })())));
      const lname = (stringp(g) ? g : ((pairp(g) && (xaListLen(g) >= 5n)) ? (stringp(xaObjSymOff(g)) ? xaObjSymOff(g) : cname) : (pairp(g) ? tail(g) : cname)));
      const sym_2 = (textLbls.has(lname) ? xaObjMkSym(cname, sym("text"), head((textLbls.get(lname) ?? null)), 0n, sym("func")) : (dataLbls.has(lname) ? xaObjMkSym(cname, sym("data"), head((dataLbls.get(lname) ?? null)), 0n, sym("obj")) : (bssLbls.has(lname) ? xaObjMkSym(cname, sym("bss"), (bssLbls.get(lname) ?? null), 0n, sym("obj")) : (() => { throw new Error(("xa-be-a64-emit-obj-bundle: global symbol not defined: " + al_str(lname))); })())));
      return xaBeA64ObjResolveGlobals(tail(gdefs), textLbls, dataLbls, bssLbls, cons(sym_2, acc));
    }
  }
}

/**
 * Encode relocatable .text forms, resolving intra-.text branches directly and collecting relocations.
 * Compact 6-arg inner loop encoding relocatable .text forms using packed `oenv = (vec text-lbls data-lbls bss-lbls apple-p)`
 * and `ext-st = (cons ext-set exts-acc)` so loop state stays in registers on x86-64.
 */
// local
function xaBeA64ObjEncodeCodeLoop(forms: unknown, pos: unknown, oenv: unknown, bytesAcc: unknown, trelsAcc: unknown, extSt: unknown): unknown {
  if ((forms === null)) {
    return [xaObjChunksStr(bytesAcc), reverse(trelsAcc), reverse(tail(extSt))];
  } else {
    const form = head(forms);
    const op = head(form);
    const textLbls = al_vec_ref(oenv, 0n);
    if ((al_truthy(al_vec_ref(oenv, 3n)) && al_eq(op, sym("svc")))) {
      throw new Error("Apple targets forbid raw Linux svc instruction");
    } else {
      switch (op) {
        case sym("lbl"):
        {
          return xaBeA64ObjEncodeCodeLoop(tail(forms), pos, oenv, bytesAcc, trelsAcc, extSt);
        }
        case sym("align8"):
        case sym("align16"):
        case sym("align32"):
        {
          const pad = xaBeA64AlignPad(pos, (al_eq(op, sym("align32")) ? 32n : (al_eq(op, sym("align16")) ? 16n : 8n)));
          return xaBeA64ObjEncodeCodeLoop(tail(forms), al_wrap((pos + pad)), oenv, (
            (al_eq(op, sym("align32")) && ((pad & 3n) === 0n))
              ? xaBeA64PushNopsEnc((pad >> 2n), bytesAcc)
              : xaPushZerosRaw(pad, bytesAcc)
          ), trelsAcc, extSt);
        }
        case sym("zeros"):
        {
          const cnt = head(tail(form));
          if ((cnt > 0n)) {
            return xaBeA64ObjEncodeCodeLoop(tail(forms), al_wrap((pos + cnt)), oenv, xaPushZerosRaw(cnt, bytesAcc), trelsAcc, extSt);
          } else {
            return xaBeA64ObjEncodeCodeLoop(tail(forms), pos, oenv, bytesAcc, trelsAcc, extSt);
          }
        }
        case sym("bytes"):
        {
          const s = head(tail(form));
          return xaBeA64ObjEncodeCodeLoop(tail(forms), al_wrap((pos + al_len(s))), oenv, xaPushAsciiRaw(s, bytesAcc), trelsAcc, extSt);
        }
        case sym("u64"):
        {
          return xaBeA64ObjEncodeCodeLoop(tail(forms), al_wrap((pos + 8n)), oenv, xaBeA64ObjPushU64(head(tail(form)), bytesAcc), trelsAcc, extSt);
        }
        case sym("bl"):
        case sym("b"):
        {
          const lbl = head(tail(form));
          if (textLbls.has(lbl)) {
            const w = xaBeA64InstWord(form, pos, textLbls);
            return xaBeA64ObjEncodeCodeLoop(tail(forms), al_wrap((pos + 4n)), oenv, xaBeA64ObjPushU32(w, bytesAcc), trelsAcc, extSt);
          } else {
            const w = (al_eq(op, sym("bl")) ? 2483027968n : 335544320n);
            const rk = (al_eq(op, sym("bl")) ? sym("a64-call26") : sym("a64-jump26"));
            const tr = xaObjMkTreloc(pos, rk, sym("ext"), lbl, 0n, al_wrap((pos + 4n)));
            const extSet = head(extSt);
            const extsAcc = tail(extSt);
            const extSt1 = (extSet.has(lbl) ? extSt : cons(mapPut(extSet, lbl, true), cons(lbl, extsAcc)));
            return xaBeA64ObjEncodeCodeLoop(tail(forms), al_wrap((pos + 4n)), oenv, xaBeA64ObjPushU32(w, bytesAcc), cons(tr, trelsAcc), extSt1);
          }
        }
        case sym("adr-lbl"):
        case sym("adrp-lbl"):
        case sym("adr-lbl-add"):
        case sym("adrp-add-lbl"):
        {
          const rd = xaBeA64ChkReg31(head(tail(form)), "adrp rd");
          const lbl = nth(2n, form);
          const addend = (pairp(tail(tail(tail(form)))) ? nth(3n, form) : 0n);
          const sk = xaBeA64ObjSymKind(lbl, textLbls, al_vec_ref(oenv, 1n), al_vec_ref(oenv, 2n), head(extSt));
          const w0 = xaBeA64U32((2415919104n | rd));
          const w1 = xaBeA64Imm12Word(2432696320n, rd, rd, 0n);
          const tr0 = xaObjMkTreloc(pos, sym("a64-adrp"), sk, lbl, addend, al_wrap((pos + 4n)));
          const tr1 = xaObjMkTreloc(al_wrap((pos + 4n)), sym("a64-add-lo12"), sk, lbl, addend, al_wrap((pos + 8n)));
          return xaBeA64ObjEncodeCodeLoop(tail(forms), al_wrap((pos + 8n)), oenv, xaBeA64ObjPushU32(w1, xaBeA64ObjPushU32(w0, bytesAcc)), cons(tr1, cons(tr0, trelsAcc)), extSt);
        }
        case sym("adr-ldr-x"):
        case sym("adr-ldr-w"):
        case sym("adr-ldr-h"):
        case sym("adr-ldr-b"):
        case sym("adrp-ldr-lbl"):
        {
          const rt = xaBeA64ChkReg31(head(tail(form)), "adrp-ldr rt");
          const lbl = nth(2n, form);
          const width = (al_eq(op, sym("adr-ldr-x")) ? 64n : (al_eq(op, sym("adr-ldr-w")) ? 32n : (al_eq(op, sym("adr-ldr-h")) ? 16n : (al_eq(op, sym("adr-ldr-b")) ? 8n : (pairp(tail(tail(tail(form)))) ? nth(3n, form) : 64n)))));
          const addend = ((al_eq(op, sym("adrp-ldr-lbl")) && (xaListLen(form) >= 5n)) ? nth(4n, form) : 0n);
          const li = xaBeA64ObjLdstInfo(null, width);
          const sk = xaBeA64ObjSymKind(lbl, textLbls, al_vec_ref(oenv, 1n), al_vec_ref(oenv, 2n), head(extSt));
          const w0 = xaBeA64U32((2415919104n | rt));
          const w1 = xaBeA64LdstScaledWord(head(li), rt, rt, 0n, (width >> 3n));
          const tr0 = xaObjMkTreloc(pos, sym("a64-adrp"), sk, lbl, addend, al_wrap((pos + 4n)));
          const tr1 = xaObjMkTreloc(al_wrap((pos + 4n)), tail(li), sk, lbl, addend, al_wrap((pos + 8n)));
          return xaBeA64ObjEncodeCodeLoop(tail(forms), al_wrap((pos + 8n)), oenv, xaBeA64ObjPushU32(w1, xaBeA64ObjPushU32(w0, bytesAcc)), cons(tr1, cons(tr0, trelsAcc)), extSt);
        }
        case sym("adr-str-x"):
        case sym("adr-str-w"):
        case sym("adr-str-h"):
        case sym("adr-str-b"):
        case sym("adrp-str-lbl"):
        {
          const rt = xaBeA64ChkReg31(head(tail(form)), "adrp-str rt");
          const rd = xaBeA64ChkReg31(nth(2n, form), "adrp-str rd");
          const lbl = nth(3n, form);
          const width = (al_eq(op, sym("adr-str-x")) ? 64n : (al_eq(op, sym("adr-str-w")) ? 32n : (al_eq(op, sym("adr-str-h")) ? 16n : (al_eq(op, sym("adr-str-b")) ? 8n : ((xaListLen(form) >= 5n) ? nth(4n, form) : 64n)))));
          const addend = ((al_eq(op, sym("adrp-str-lbl")) && (xaListLen(form) >= 6n)) ? nth(5n, form) : 0n);
          const li = xaBeA64ObjLdstInfo(true, width);
          const sk = xaBeA64ObjSymKind(lbl, textLbls, al_vec_ref(oenv, 1n), al_vec_ref(oenv, 2n), head(extSt));
          const w0 = xaBeA64U32((2415919104n | rd));
          const w1 = xaBeA64LdstScaledWord(head(li), rt, rd, 0n, (width >> 3n));
          const tr0 = xaObjMkTreloc(pos, sym("a64-adrp"), sk, lbl, addend, al_wrap((pos + 4n)));
          const tr1 = xaObjMkTreloc(al_wrap((pos + 4n)), tail(li), sk, lbl, addend, al_wrap((pos + 8n)));
          return xaBeA64ObjEncodeCodeLoop(tail(forms), al_wrap((pos + 8n)), oenv, xaBeA64ObjPushU32(w1, xaBeA64ObjPushU32(w0, bytesAcc)), cons(tr1, cons(tr0, trelsAcc)), extSt);
        }
        case sym("bcond-far"):
        {
          const ws = xaBeA64BcondFarWords(head(tail(form)), nth(2n, form), pos, textLbls);
          return xaBeA64ObjEncodeCodeLoop(tail(forms), al_wrap((pos + 8n)), oenv, xaBeA64ObjPushU32(tail(ws), xaBeA64ObjPushU32(head(ws), bytesAcc)), trelsAcc, extSt);
        }
        case sym("cbz-far"):
        case sym("cbnz-far"):
        {
          const ws = xaBeA64CbzFarWords(al_eq(op, sym("cbnz-far")), head(tail(form)), nth(2n, form), pos, textLbls);
          return xaBeA64ObjEncodeCodeLoop(tail(forms), al_wrap((pos + 8n)), oenv, xaBeA64ObjPushU32(tail(ws), xaBeA64ObjPushU32(head(ws), bytesAcc)), trelsAcc, extSt);
        }
        case sym("tbz-far"):
        case sym("tbnz-far"):
        {
          const ws = xaBeA64TbzFarWords(al_eq(op, sym("tbnz-far")), head(tail(form)), nth(2n, form), nth(3n, form), pos, textLbls);
          return xaBeA64ObjEncodeCodeLoop(tail(forms), al_wrap((pos + 8n)), oenv, xaBeA64ObjPushU32(tail(ws), xaBeA64ObjPushU32(head(ws), bytesAcc)), trelsAcc, extSt);
        }
        default:
        {
          const w = xaBeA64InstWord(form, pos, textLbls);
          return xaBeA64ObjEncodeCodeLoop(tail(forms), al_wrap((pos + 4n)), oenv, xaBeA64ObjPushU32(w, bytesAcc), trelsAcc, extSt);
        }
      }
    }
  }
}

/** Encode relocatable .text forms into bytes, AArch64 relocations, and discovered external symbols (enforcing Apple zero-svc). */
export function xaBeA64ObjEncodeCode(forms: unknown, pos: unknown, textLbls: unknown, dataLbls: unknown, bssLbls: unknown, extSet: unknown, appleP: unknown, bytesAcc: unknown, trelsAcc: unknown, extsAcc: unknown): unknown {
  return xaBeA64ObjEncodeCodeLoop(forms, pos, [textLbls, dataLbls, bssLbls, appleP], bytesAcc, trelsAcc, cons(extSet, extsAcc));
}

/** Encode relocatable .data forms into bytes and collect 64-bit pointer relocations for u64-lbl/addr. */
export function xaBeA64ObjEncodeData(forms: unknown, pos: unknown, textLbls: unknown, dataLbls: unknown, bssLbls: unknown, extSet: unknown, bytesAcc: unknown, drelsAcc: unknown): unknown {
  if ((forms === null)) {
    return cons(xaObjChunksStr(bytesAcc), reverse(drelsAcc));
  } else {
    const form = head(forms);
    const op = head(form);
    switch (op) {
      case sym("lbl"):
      {
        return xaBeA64ObjEncodeData(tail(forms), pos, textLbls, dataLbls, bssLbls, extSet, bytesAcc, drelsAcc);
      }
      case sym("align8"):
      case sym("align16"):
      case sym("align32"):
      {
        const pad = xaBeA64AlignPad(pos, (al_eq(op, sym("align32")) ? 32n : (al_eq(op, sym("align16")) ? 16n : 8n)));
        return xaBeA64ObjEncodeData(tail(forms), al_wrap((pos + pad)), textLbls, dataLbls, bssLbls, extSet, xaPushZerosRaw(pad, bytesAcc), drelsAcc);
      }
      case sym("zeros"):
      {
        const cnt = nth(1n, form);
        if ((cnt > 0n)) {
          return xaBeA64ObjEncodeData(tail(forms), al_wrap((pos + cnt)), textLbls, dataLbls, bssLbls, extSet, xaPushZerosRaw(cnt, bytesAcc), drelsAcc);
        } else {
          return xaBeA64ObjEncodeData(tail(forms), pos, textLbls, dataLbls, bssLbls, extSet, bytesAcc, drelsAcc);
        }
      }
      case sym("bytes"):
      {
        const s = nth(1n, form);
        return xaBeA64ObjEncodeData(tail(forms), al_wrap((pos + al_len(s))), textLbls, dataLbls, bssLbls, extSet, xaPushAsciiRaw(s, bytesAcc), drelsAcc);
      }
      case sym("u64"):
      {
        const v = nth(1n, form);
        if (stringp(v)) {
          const sk = xaBeA64ObjSymKind(v, textLbls, dataLbls, bssLbls, extSet);
          const dr = xaObjMkDreloc(pos, sk, v, 0n);
          return xaBeA64ObjEncodeData(tail(forms), al_wrap((pos + 8n)), textLbls, dataLbls, bssLbls, extSet, xaPushZerosRaw(8n, bytesAcc), cons(dr, drelsAcc));
        } else {
          return xaBeA64ObjEncodeData(tail(forms), al_wrap((pos + 8n)), textLbls, dataLbls, bssLbls, extSet, xaBeA64ObjPushU64(v, bytesAcc), drelsAcc);
        }
      }
      case sym("u64-lbl"):
      case sym("addr"):
      {
        const lbl = nth(1n, form);
        const addend = ((xaListLen(form) >= 3n) ? nth(2n, form) : 0n);
        const sk = xaBeA64ObjSymKind(lbl, textLbls, dataLbls, bssLbls, extSet);
        const dr = xaObjMkDreloc(pos, sk, lbl, addend);
        return xaBeA64ObjEncodeData(tail(forms), al_wrap((pos + 8n)), textLbls, dataLbls, bssLbls, extSet, xaPushZerosRaw(8n, bytesAcc), cons(dr, drelsAcc));
      }
      default:
      {
        throw new Error(("xa-be-a64-emit-obj-bundle: unsupported .data form: " + al_str(op)));
      }
    }
  }
}

/** Build a map of static quote IDs from `(qid . datum)` list `sq` for O(1) filtering. */
// local
function xaBeA64QsQidSet(sq: unknown, m: unknown): unknown {
  if ((sq === null)) {
    return m;
  } else {
    return xaBeA64QsQidSet(tail(sq), mapPut(m, head(head(sq)), true));
  }
}

/**
 * Append one field unpack of AArch64 `xa_qs_fix` onto reversed IR `acc`: load u32 `[x7+src-off]`,
 * decode tag 1 (DAG cell), 2 (source slot deref), 4 (static string), or sign-extended small fixnum / nil (7),
 * and store the 64-bit value at `[x2+dst-off]`.
 */
// local
function xaBeA64QsFixFieldIr(srcOff: unknown, dstOff: unknown, sfx: unknown, acc: unknown): unknown {
  const la = (".Lxa_qs_fa" + sfx);
  const lb = (".Lxa_qs_fb" + sfx);
  const lc = (".Lxa_qs_fc" + sfx);
  const le = (".Lxa_qs_fe" + sfx);
  return xaRevPrepend(
    [
      [sym("ldr-w"), 0n, 7n, srcOff],
      [sym("and-bm"), 9n, 0n, 0n, 2n],
      [sym("cmp-i"), 9n, 1n],
      [sym("bcond"), "ne", la],
      [sym("ubfm"), 0n, 0n, 3n, 63n],
      [sym("add-r-lsl"), 0n, 0n, 0n, 1n],
      [sym("add-r-lsl"), 0n, 6n, 0n, 3n],
      [sym("add-i"), 0n, 0n, 1n],
      [sym("b"), le],
      [sym("lbl"), la],
      [sym("cmp-i"), 9n, 2n],
      [sym("bcond"), "ne", lb],
      [sym("ubfm"), 0n, 0n, 3n, 63n],
      [sym("ldr-rx"), 0n, 8n, 0n, 1n],
      [sym("ldr-x"), 0n, 0n, 0n],
      [sym("b"), le],
      [sym("lbl"), lb],
      [sym("cmp-i"), 9n, 4n],
      [sym("bcond"), "ne", lc],
      [sym("ubfm"), 0n, 0n, 3n, 63n],
      [sym("ldr-rx"), 0n, 8n, 0n, 1n],
      [sym("add-i"), 0n, 0n, 2n],
      [sym("b"), le],
      [sym("lbl"), lc],
      [sym("sbfm"), 0n, 0n, 0n, 31n],
      [sym("lbl"), le],
      [sym("str-x"), 0n, 2n, dstOff]
    ],
    acc
  );
}

/**
 * Self-contained AArch64 `xa_qs_chk` / `xa_qs_fix` routines (forward IR). Fast path uses acquire `ldar` on
 * `[xa_qs_state]` without touching NZCV; slow path preserves x0..x10, x16..x17, x29..x30, and NZCV, takes the
 * ARMv8.0 LL/SC spin lock at `[xa_qs_state+8]`, unpacks `xqp_all` into `.bss` `xa_qs_cells`, fills every `xq_*`
 * root slot, and publishes `[xa_qs_state] = 1` with release `stlr`.
 */
export function xaBeA64QsRoutinesIr(): unknown {
  const __th_1 = null;
  const __th_2 = xaRevPrepend(
    [
      [sym("lbl"), "xa_qs_chk"],
      [sym("stp-pre"), 16n, 17n, 31n, -2n],
      [sym("adr-lbl"), 16n, "xa_qs_state"],
      [sym("ldar-x"), 17n, 16n],
      [sym("cbz"), 17n, ".Lxa_qs_slow"],
      [sym("ldp-post"), 16n, 17n, 31n, 2n],
      [sym("ret")],
      [sym("lbl"), ".Lxa_qs_slow"],
      [sym("sub-i"), 31n, 31n, 112n],
      [sym("stp-off"), 0n, 1n, 31n, 0n],
      [sym("stp-off"), 2n, 3n, 31n, 2n],
      [sym("stp-off"), 4n, 5n, 31n, 4n],
      [sym("stp-off"), 6n, 7n, 31n, 6n],
      [sym("stp-off"), 8n, 9n, 31n, 8n],
      [sym("mrs-sysreg"), 17n, 23056n],
      [sym("stp-off"), 10n, 17n, 31n, 10n],
      [sym("stp-off"), 29n, 30n, 31n, 12n],
      [sym("mov-rr"), 3n, 16n],
      [sym("add-i"), 4n, 3n, 8n],
      [sym("movz"), 5n, 1n, 0n],
      [sym("lbl"), ".Lxa_qs_retry"],
      [sym("ldar-x"), 0n, 3n],
      [sym("cbnz"), 0n, ".Lxa_qs_out"],
      [sym("ldaxr-x"), 0n, 4n],
      [sym("cbnz"), 0n, ".Lxa_qs_spin"],
      [sym("stlxr-x"), 1n, 5n, 4n],
      [sym("cbnz"), 1n, ".Lxa_qs_spin"],
      [sym("ldar-x"), 0n, 3n],
      [sym("cbnz"), 0n, ".Lxa_qs_unlock"],
      [sym("bl"), "xa_qs_fix"],
      [sym("stlr-x"), 5n, 3n],
      [sym("lbl"), ".Lxa_qs_unlock"],
      [sym("movz"), 0n, 0n, 0n],
      [sym("stlr-x"), 0n, 4n],
      [sym("b"), ".Lxa_qs_out"],
      [sym("lbl"), ".Lxa_qs_spin"],
      [sym("clrex")],
      [sym("yield")],
      [sym("b"), ".Lxa_qs_retry"],
      [sym("lbl"), ".Lxa_qs_out"],
      [sym("ldp-off"), 29n, 30n, 31n, 12n],
      [sym("ldp-off"), 10n, 17n, 31n, 10n],
      [sym("msr-sysreg"), 17n, 23056n],
      [sym("ldp-off"), 8n, 9n, 31n, 8n],
      [sym("ldp-off"), 6n, 7n, 31n, 6n],
      [sym("ldp-off"), 4n, 5n, 31n, 4n],
      [sym("ldp-off"), 2n, 3n, 31n, 2n],
      [sym("ldp-off"), 0n, 1n, 31n, 0n],
      [sym("add-i"), 31n, 31n, 112n],
      [sym("ldp-post"), 16n, 17n, 31n, 2n],
      [sym("ret")],
      [sym("lbl"), "xa_qs_fix"],
      [sym("adr-lbl"), 6n, "xa_qs_cells"],
      [sym("mov-rr"), 2n, 6n],
      [sym("adr-lbl"), 7n, "xqp_all"],
      [sym("ldr-x"), 1n, 3n, 24n],
      [sym("adr-lbl"), 8n, "xa_qs_src"],
      [sym("movz"), 10n, 6152n, 0n],
      [sym("lbl"), ".Lxa_qs_cell"],
      [sym("cbz"), 1n, ".Lxa_qs_roots"],
      [sym("str-x"), 10n, 2n, 0n]
    ],
    __th_1
  );
  const __th_3 = xaBeA64QsFixFieldIr(0n, 8n, "a", __th_2);
  const __th_4 = xaBeA64QsFixFieldIr(4n, 16n, "d", __th_3);
  const __th_5 = xaRevPrepend(
    [
      [sym("add-i"), 7n, 7n, 8n],
      [sym("add-i"), 2n, 2n, 24n],
      [sym("sub-i"), 1n, 1n, 1n],
      [sym("b"), ".Lxa_qs_cell"],
      [sym("lbl"), ".Lxa_qs_roots"],
      [sym("adr-lbl"), 7n, "xa_qs_roots"],
      [sym("ldr-x"), 1n, 3n, 32n],
      [sym("lbl"), ".Lxa_qs_rloop"],
      [sym("cbz"), 1n, ".Lxa_qs_done"],
      [sym("ldr-x"), 0n, 7n, 0n],
      [sym("add-r"), 0n, 0n, 6n],
      [sym("ldr-x"), 9n, 7n, 8n],
      [sym("str-x"), 0n, 9n, 0n],
      [sym("add-i"), 7n, 7n, 16n],
      [sym("sub-i"), 1n, 1n, 1n],
      [sym("b"), ".Lxa_qs_rloop"],
      [sym("lbl"), ".Lxa_qs_done"],
      [sym("ret")]
    ],
    __th_4
  );
  return reverse(__th_5);
}

/** Collect the set of static quote slot labels (`xq_<qid>`) listed in `xa_qs_roots` of AArch64 `data-forms`. */
export function xaBeA64QsRootsSet(dataForms: unknown, inRoots: unknown, m: unknown): unknown {
  if ((dataForms === null)) {
    return m;
  } else {
    const f = head(dataForms);
    const op = (pairp(f) ? head(f) : null);
    if (al_eq(op, sym("lbl"))) {
      const nm = nth(1n, f);
      if (al_equal(nm, "xa_qs_roots")) {
        return xaBeA64QsRootsSet(tail(dataForms), true, m);
      } else if (al_truthy(inRoots)) {
        return m;
      } else {
        return xaBeA64QsRootsSet(tail(dataForms), null, m);
      }
    } else if ((al_truthy(inRoots) &&
      (al_eq(op, sym("addr")) || al_eq(op, sym("u64-lbl"))) &&
      stringp(nth(1n, f)))) {
      return xaBeA64QsRootsSet(tail(dataForms), true, mapPut(m, nth(1n, f), true));
    } else {
      return xaBeA64QsRootsSet(tail(dataForms), inRoots, m);
    }
  }
}

/** Shift `(label . offset)` BSS pairs by `base`, prepending onto `acc`. */
export function xaBeA64QsShiftBssPairs(pairs: unknown, base: unknown, acc: unknown): unknown {
  if ((pairs === null)) {
    return acc;
  } else {
    const p = head(pairs);
    return xaBeA64QsShiftBssPairs(tail(pairs), base, cons(cons(head(p), al_wrap((base + tail(p)))), acc));
  }
}

/** True when any string operand in `ops` is a static quote slot in `qs-set`. */
// local
function xaBeA64QsOpsInSetP(ops: unknown, qsSet: unknown): unknown {
  if ((!pairp(ops))) {
    return null;
  } else if ((stringp(head(ops)) && qsSet.has(head(ops)))) {
    return true;
  } else {
    return xaBeA64QsOpsInSetP(tail(ops), qsSet);
  }
}

/**
 * Guard every `(adr-ldr-x reg lbl)` targeting a static quote slot in `qs-set` with a register/flag-preserving
 * `stp x29, x30; bl xa_qs_chk; ldp x29, x30` prefix for relocatable object bundles; fail closed on other refs.
 */
// local
function xaBeA64QsRewriteObjCode(forms: unknown, qsSet: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    if ((pairp(f) && al_eq(head(f), sym("adr-ldr-x")) && qsSet.has(nth(2n, f)))) {
      return xaBeA64QsRewriteObjCode(tail(forms), qsSet, cons(
        f,
        cons(
          [sym("ldp-post"), 29n, 30n, 31n, 2n],
          cons([sym("bl"), "xa_qs_chk"], cons([sym("stp-pre"), 29n, 30n, 31n, -2n], acc))
        )
      ));
    } else if ((pairp(f) && (!(al_eq(head(f), sym("lbl")))) && al_truthy(xaBeA64QsOpsInSetP(tail(f), qsSet)))) {
      throw new Error(("xa-be-a64-qs-rewrite-obj-code: unguarded static quote op: " + al_str(head(f))));
    } else {
      return xaBeA64QsRewriteObjCode(tail(forms), qsSet, cons(f, acc));
    }
  }
}

/** Synthesize module init IR under `initlbl` building all quotes eagerly (used by XAO, JIT, and sandbox builds). */
export function xaBeA64InitProgramIrAs(initlbl: unknown, allowskip: unknown, cmod: unknown, topFn: unknown, fnLblMap: unknown): unknown {
  return xaBeA64InitProgramCore(initlbl, allowskip, cmod, reverse(xaCmodXcmquos(cmod)), topFn, fnLblMap);
}

/** Dispatch `xa_init_program` to the lazy global static-quote DAG builder when non-sandbox static quotes exist. */
export function xaBeA64InitProgramQsDispatch(cmod: unknown, topFn: unknown, fnLblMap: unknown): unknown {
  const sq = (al_truthy(xaCmodSandboxP(cmod)) ? null : xaQsStaticQuos(reverse(xaCmodXcmquos(cmod)), null));
  if ((sq === null)) {
    return xaBeA64InitProgramIrAs("xa_init_program", true, cmod, topFn, fnLblMap);
  } else {
    return xaBeA64InitProgramQs(cmod, sq, topFn, fnLblMap);
  }
}

/**
 * Build `xa_init_program` plus lazy global-DAG static quote data (`xqp_all`, `.bss` `xa_qs_cells`) and AArch64
 * unpack routines (`xa_qs_chk`, `xa_qs_fix`), keeping only eager quotes in `xa_init_program`.
 */
export function xaBeA64InitProgramQs(cmod: unknown, sq: unknown, topFn: unknown, fnLblMap: unknown): unknown {
  const st0 = [cmod, new Map(), null, 0n, new Map(), null, 0n, new Map(), new Map(), null, 0n];
  const ir = xaQsImagesLoop(sq, null, st0);
  const st1 = al_at(ir, 1n);
  const qmod1 = al_at(st1, 0n);
  const ncells = al_at(st1, 10n);
  const packed = bytesConcat(reverse(al_at(st1, 9n)));
  const eager = xaQsEagerQuos(reverse(xaCmodXcmquos(qmod1)), xaBeA64QsQidSet(sq, new Map()), null);
  const ipr = xaBeA64InitProgramCore("xa_init_program", true, qmod1, eager, topFn, fnLblMap);
  const mod1 = head(ipr);
  const qsData = xaQsData(al_at(ir, 0n), al_at(st1, 5n), reverse(al_at(st1, 2n)), packed, ncells, mod1);
  const mod2 = xaBeA64CmodSetData(mod1, xaRevPrepend(qsData, xaCmodXcmdata(mod1)));
  return cons(mod2, xaAppendFast(tail(ipr), xaBeA64QsRoutinesIr()));
}

/** Collect relocatable AArch64 code/data/bss forms into a unified ObjBundle feeding both ELF64 and Mach-O emitters. */
export function xaBeA64EmitObjBundle(codeForms0: unknown, dataForms0: unknown, bssSize0: unknown, globalDefs: unknown, extSyms: unknown, tgtDesc: unknown, opts: unknown): unknown {
  const dsplit = xaRtBssSplit(dataForms0, sym("lbl"), sym("zeros"));
  const dataForms = head(dsplit);
  const ubssSz = head(tail(dsplit));
  const ubssBase = ((ubssSz > 0n) ? xaBeA64AlignUp(bssSize0, 16n) : bssSize0);
  const bssSize = al_wrap((ubssBase + ubssSz));
  const qsSet = xaBeA64QsRootsSet(dataForms, null, new Map());
  const codeForms = ((al_len(qsSet) > 0n) ? xaBeA64QsRewriteObjCode(codeForms0, qsSet, null) : codeForms0);
  const cinfo = xaBeA64LayoutCodeFixpoint(codeForms, 0n, 0n);
  const textLbls = nth(1n, cinfo);
  const wcode = nth(2n, cinfo);
  const dlay = xaBeA64LayoutLoop(dataForms, 0n, 0n, null, new Map());
  const dataLbls = tail(dlay);
  const extraBss0 = xaBeA64ObjOpt(opts, sym("bss-lbls"), null);
  const extraBss = ((ubssSz > 0n) ? xaBeA64QsShiftBssPairs(tail(tail(dsplit)), ubssBase, extraBss0) : extraBss0);
  const bssPairs = cons(cons("xa_bss_base", 0n), extraBss);
  const bssLbls = xaBeA64ObjBssMap(bssPairs, new Map());
  const extSet0 = xaBeA64ObjExtSet(extSyms, new Map());
  const appleP = ((!(tgtDesc === null)) ? xaTgtAppleP(tgtDesc) : null);
  const cres = xaBeA64ObjEncodeCode(wcode, 0n, textLbls, dataLbls, bssLbls, extSet0, appleP, null, null, extSyms);
  const textBytes = nth(0n, cres);
  const allExts = nth(2n, cres);
  const dres = xaBeA64ObjEncodeData(dataForms, 0n, textLbls, dataLbls, bssLbls, extSet0, null, null);
  const dataBytes = head(dres);
  const tmap = xaObjMapNumTrelocs(nth(1n, cres), textLbls, dataLbls, new Map(), null, null);
  const dmap = xaObjMapNumDrelocs(tail(dres), textLbls, dataLbls, nth(2n, tmap), nth(1n, tmap), null);
  const textRelocs = nth(0n, tmap);
  const dataRelocs = nth(0n, dmap);
  const tDefs = xaBeA64ObjCollectDefs(wcode, sym("text"), textLbls, sym("func"), new Map(), null);
  const dDefs = xaBeA64ObjCollectDefs(dataForms, sym("data"), dataLbls, sym("obj"), new Map(), null);
  const bDefs = xaBeA64ObjCollectBssDefs(bssPairs, new Map(), null);
  const localDefs = xaAppendFast(tDefs, xaAppendFast(dDefs, xaAppendFast(bDefs, reverse(nth(1n, dmap)))));
  const resolvedGlobals = xaBeA64ObjResolveGlobals(globalDefs, textLbls, dataLbls, bssLbls, null);
  const os = xaTgtOs(tgtDesc);
  const objFmt = xaTgtObjFmt(tgtDesc);
  const libP = xaBeA64ObjOpt(opts, sym("lib-p"), null);
  const libPfx = xaBeA64ObjOpt(opts, sym("lib-pfx"), "");
  const minos = xaBeA64ObjOpt(opts, sym("minos"), 0n);
  const sdk = xaBeA64ObjOpt(opts, sym("sdk"), 0n);
  return xaObjMkBundle(
    "aarch64",
    os,
    objFmt,
    libP,
    libPfx,
    minos,
    sdk,
    textBytes,
    dataBytes,
    bssSize,
    textRelocs,
    dataRelocs,
    localDefs,
    resolvedGlobals,
    allExts
  );
}

