// [Alien pure view (ts) | 270 fns, 0 structs | 0 effectful]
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

/** Element kind name string for packed vector kind tag ('f64 'f32 'i64 'i32 'u8). */
export function xaAirH2lTvecKindStr(ek: unknown): unknown {
  if (al_eq(ek, sym("f64"))) {
    return "f64-vec";
  } else if (al_eq(ek, sym("f32"))) {
    return "f32-vec";
  } else if (al_eq(ek, sym("i64"))) {
    return "i64-vec";
  } else if (al_eq(ek, sym("i32"))) {
    return "i32-vec";
  } else if (al_eq(ek, sym("u8"))) {
    return "u8-vec";
  } else {
    return null;
  }
}

/** Packed vector runtime subtag for element kind tag ('f64 'f32 'i64 'i32 'u8). */
export function xaAirH2lTvecSubtag(ek: unknown): unknown {
  if (al_eq(ek, sym("f64"))) {
    return 56n;
  } else if (al_eq(ek, sym("f32"))) {
    return 88n;
  } else if (al_eq(ek, sym("i64"))) {
    return 136n;
  } else if (al_eq(ek, sym("i32"))) {
    return 184n;
  } else if (al_eq(ek, sym("u8"))) {
    return 248n;
  } else {
    return 0n;
  }
}

/** Packed vector element byte stride for element kind tag ('f64 'f32 'i64 'i32 'u8). */
export function xaAirH2lTvecScale(ek: unknown): unknown {
  if ((al_eq(ek, sym("f64")) || al_eq(ek, sym("i64")))) {
    return 8n;
  } else if ((al_eq(ek, sym("f32")) || al_eq(ek, sym("i32")))) {
    return 4n;
  } else {
    return 1n;
  }
}

/** Packed vector raw AIR element type string for element kind tag ('f64 'f32 'i64 'i32 'u8). */
export function xaAirH2lTvecEty(ek: unknown): unknown {
  if (al_eq(ek, sym("f64"))) {
    return "f64";
  } else if (al_eq(ek, sym("f32"))) {
    return "f32";
  } else if (al_eq(ek, sym("i64"))) {
    return "i64";
  } else if (al_eq(ek, sym("i32"))) {
    return "i32";
  } else {
    return "i8";
  }
}

/** True when element kind tag produces a boxed/unboxed f64 result ('f64 or 'f32). */
export function xaAirH2lTvecFloatP(ek: unknown): unknown {
  return (al_eq(ek, sym("f64")) || al_eq(ek, sym("f32")));
}

/** Packed vector kind tag for certified affine FBIP setter routine name, else nil. */
export function xaAirH2lPackedSetKind(cname: unknown): unknown {
  if (al_equal(cname, "rt_fbip_i64_vec_set")) {
    return sym("i64");
  } else if (al_equal(cname, "rt_fbip_f64_vec_set")) {
    return sym("f64");
  } else if (al_equal(cname, "rt_fbip_i32_vec_set")) {
    return sym("i32");
  } else if (al_equal(cname, "rt_fbip_f32_vec_set")) {
    return sym("f32");
  } else if (al_equal(cname, "rt_fbip_u8_vec_set")) {
    return sym("u8");
  } else {
    return null;
  }
}

/** Packed vector kind name for explicit `rt_b_*_vec_len` routine name, else nil. */
export function xaAirH2lTvecLenKind(cname: unknown): unknown {
  if (al_equal(cname, "rt_b_i64_vec_len")) {
    return "i64-vec";
  } else if (al_equal(cname, "rt_b_f64_vec_len")) {
    return "f64-vec";
  } else if (al_equal(cname, "rt_b_i32_vec_len")) {
    return "i32-vec";
  } else if (al_equal(cname, "rt_b_f32_vec_len")) {
    return "f32-vec";
  } else if (al_equal(cname, "rt_b_u8_vec_len")) {
    return "u8-vec";
  } else {
    return null;
  }
}

/**
 * Typed element read lowered by `xa-air-h2l-emit-tvec-ref`: 'f64/'f32/'i64/'i32/'u8 for an explicit
 * typed vector reader or `at` on a vector of known typed-vector kind, else nil.
 */
export function xaAirH2lTvecRefKind(cname: unknown, args: unknown, origArgs: unknown, dsts: unknown, attrs: unknown, kmap: unknown, valtbl: unknown): unknown {
  if ((!((al_equal(cname, "rt_b_at") ||
      al_equal(cname, "rt_b_f64_vec_ref") ||
      al_equal(cname, "rt_b_i64_vec_ref") ||
      al_equal(cname, "rt_b_i32_vec_ref") ||
      al_equal(cname, "rt_b_f32_vec_ref") ||
      al_equal(cname, "rt_b_u8_vec_ref")) &&
    (xaListLen(args) === 3n) &&
    pairp(dsts) &&
    (tail(dsts) === null) &&
    (!(nth(0n, head(dsts)) === null)) &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
    al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
    al_equal(xaAirVOpType(nth(2n, args), valtbl), "val")))) {
    return null;
  } else if (al_equal(cname, "rt_b_f64_vec_ref")) {
    return sym("f64");
  } else if (al_equal(cname, "rt_b_f32_vec_ref")) {
    return sym("f32");
  } else if (al_equal(cname, "rt_b_i64_vec_ref")) {
    return sym("i64");
  } else if (al_equal(cname, "rt_b_i32_vec_ref")) {
    return sym("i32");
  } else if (al_equal(cname, "rt_b_u8_vec_ref")) {
    return sym("u8");
  } else {
    const ak1h = xaAirVGetAttr(attrs, "k1");
    const ak1 = ((ak1h === null) ? null : tail(ak1h));
    if (al_truthy(xaAirH2lArgKindP(1n, ak1, origArgs, args, kmap, "f64-vec"))) {
      return sym("f64");
    } else if (al_truthy(xaAirH2lArgKindP(1n, ak1, origArgs, args, kmap, "f32-vec"))) {
      return sym("f32");
    } else if (al_truthy(xaAirH2lArgKindP(1n, ak1, origArgs, args, kmap, "i64-vec"))) {
      return sym("i64");
    } else if (al_truthy(xaAirH2lArgKindP(1n, ak1, origArgs, args, kmap, "i32-vec"))) {
      return sym("i32");
    } else if (al_truthy(xaAirH2lArgKindP(1n, ak1, origArgs, args, kmap, "u8-vec"))) {
      return sym("u8");
    } else {
      return null;
    }
  }
}

/**
 * True for 8-byte lanes (f64/i64 and boxed `vec` slots): a tagged fixnum index's raw bits (`i << 3`) are already the
 * lane's byte offset, so the read indexes with scale 1 and needs no untagging `l.sar`.
 */
export function xaAirH2lTvecBitsIdxP(ek: unknown): unknown {
  return al_bool((xaAirH2lTvecScale(ek) === 8n));
}

/**
 * Emit the raw element load (constant offset or indexed SIB) for a packed typed vector read; an 8-byte lane takes
 * `ui-op` as the tagged index bits (byte offset, scale 1), narrower lanes the untagged index.
 */
// local
function xaAirH2lTvecLoadRaw(ek: unknown, xOp: unknown, uiOp: unknown, constK: unknown, st: unknown): unknown {
  const ety = xaAirH2lTvecEty(ek);
  const sc = xaAirH2lTvecScale(ek);
  if ((!(constK === null))) {
    return xaAirH2lEmitFresh(
      ety,
      "l.load",
      [[sym("imm-type"), ety], xOp, [sym("imm-i"), al_wrap((11n + al_wrap((sc * constK))))]],
      st
    );
  } else {
    return xaAirH2lEmitFresh(
      ety,
      "l.loadx",
      [[sym("imm-type"), ety], xOp, uiOp, [sym("imm-i"), ((sc === 8n) ? 1n : sc)], [sym("imm-i"), 11n]],
      st
    );
  }
}

/**
 * Lower an element read of a packed typed vector inline: fixnum index, unsigned bounds check
 * against count at +3, raw element load at +11. Float elements ('f64/'f32) join unboxed into
 * `f64-unbox-map`; narrow integers ('i32/'u8) sign/zero-extend directly to fixnums without an
 * overflow branch.
 */
export function xaAirH2lEmitTvecRef(ek: unknown, rtn: unknown, xOp: unknown, iOp: unknown, known: unknown, constK: unknown, knownFix: unknown, inb: unknown, dst: unknown, facts: unknown, attrs: unknown, st: unknown): unknown {
  if ((al_truthy(inb) &&
    al_truthy(known) &&
    (!(constK === null)) &&
    ((!(al_eq(ek, sym("i64")))) || al_truthy(xaSbHasP(dst, xaAirH2lStElideu64(st)))))) {
    const er = xaAirH2lTvecLoadRaw(ek, xOp, null, constK, st);
    if (al_eq(ek, sym("i64"))) {
      return xaWordU64PutMap(dst, head(er), true, tail(er));
    } else if (al_eq(ek, sym("f64"))) {
      return tail(xaAirH2lBoxF64To(head(er), dst, facts, attrs, tail(er)));
    } else if (al_eq(ek, sym("f32"))) {
      const wr = xaAirH2lEmitFresh("f64", "l.cvt.f64.f32", [[sym("var"), head(er)]], tail(er));
      return tail(xaAirH2lBoxF64To(head(wr), dst, facts, attrs, tail(wr)));
    } else {
      const extop = (al_eq(ek, sym("u8")) ? "l.zext" : "l.sext");
      const xr = xaAirH2lEmitFresh("i64", extop, [[sym("imm-type"), "i64"], [sym("var"), head(er)]], tail(er));
      const sr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(xr)], [sym("imm-i"), 3n]], tail(xr));
      return xaAirH2lEmitDst(dst, "val", "l.fix.word", [[sym("var"), head(sr)]], [["tag0", true]], tail(sr));
    }
  } else {
    return xaAirH2lEmitTvecRefChk(ek, rtn, xOp, iOp, known, constK, knownFix, inb, dst, facts, attrs, st);
  }
}

/** Finish the checked element read once the raw lane value `er` has been loaded. */
// local
function xaAirH2lTvecRefFinish(ek: unknown, rtn: unknown, xOp: unknown, iOp: unknown, er: unknown, sblk: unknown, jblk: unknown, src: unknown, dst: unknown, facts: unknown, attrs: unknown, st: unknown): unknown {
  if (al_truthy(xaAirH2lTvecFloatP(ek))) {
    const fr = (
      al_eq(ek, sym("f32"))
        ? xaAirH2lEmitFresh("f64", "l.cvt.f64.f32", [[sym("var"), head(er)]], st)
        : cons(head(er), st)
    );
    const st4 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(fr)], src), tail(fr));
    const st5 = xaAirH2lOpenBlk(sblk, null, ["cold"], st4);
    const svr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), rtn], xOp, iOp], st5);
    const uvr = xaAirH2lEmitFresh(
      "f64",
      "call.rt",
      [[sym("imm-sym"), "rt_f64_unbox"], [sym("var"), head(svr)]],
      tail(svr)
    );
    const st6 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(uvr)], src), tail(uvr));
    const fvr = xaAirH2lFreshVal(st6);
    const st7 = xaAirH2lOpenBlk(jblk, [[head(fvr), "f64", null]], null, tail(fvr));
    return tail(xaAirH2lBoxF64To(head(fvr), dst, facts, attrs, st7));
  } else if ((al_eq(ek, sym("i32")) || al_eq(ek, sym("u8")))) {
    const extop = (al_eq(ek, sym("u8")) ? "l.zext" : "l.sext");
    const xr = xaAirH2lEmitFresh("i64", extop, [[sym("imm-type"), "i64"], [sym("var"), head(er)]], st);
    const sxr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(xr)], [sym("imm-i"), 3n]], tail(xr));
    const fwr = xaAirH2lEmitFreshAttrs("val", "l.fix.word", [[sym("var"), head(sxr)]], [["tag0", true]], tail(sxr));
    const st5 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(fwr)], src), tail(fwr));
    const st6 = xaAirH2lOpenBlk(sblk, null, ["cold"], st5);
    const svr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), rtn], xOp, iOp], st6);
    const st7 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(svr)], src), tail(svr));
    return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, st7);
  } else {
    const sxv = xaAirH2lFreshVal(st);
    const ovv = xaAirH2lFreshVal(tail(sxv));
    const s1 = xaAirH2lEmit(
      [[head(sxv), "i64"], [head(ovv), "b1"]],
      "l.mul.ovf",
      [[sym("var"), head(er)], [sym("imm-i"), 8n]],
      null,
      tail(ovv)
    );
    const bro = xaAirH2lFreshBlk(s1);
    const st4 = (() => {
      const __th_1 = tail(bro);
      const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(ovv), sblk, null, head(bro), null, src), __th_1);
      return xaAirH2lOpenBlk(head(bro), null, null, __th_2);
    })();
    const fwr = xaAirH2lEmitFreshAttrs("val", "l.fix.word", [[sym("var"), head(sxv)]], [["tag0", true]], st4);
    const st5 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(fwr)], src), tail(fwr));
    const st6 = xaAirH2lOpenBlk(sblk, null, ["cold"], st5);
    const svr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), rtn], xOp, iOp], st6);
    const st7 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(jblk, [head(svr)], src), tail(svr));
    return xaAirH2lOpenBlk(jblk, [[dst, "val", null]], null, st7);
  }
}

/**
 * Emit the checked form of a typed element read (`xa-air-h2l-emit-tvec-ref`), skipping the bounds comparison when
 * `inb` proves the constant index in range; a read whose every failing check raises takes the call-free trap form.
 */
export function xaAirH2lEmitTvecRefChk(ek: unknown, rtn: unknown, xOp: unknown, iOp: unknown, known: unknown, constK: unknown, knownFix: unknown, inb: unknown, dst: unknown, facts: unknown, attrs: unknown, st: unknown): unknown {
  if (al_truthy(xaAirH2lTvecTrapP(ek, rtn, known, attrs, dst, st))) {
    return xaAirH2lEmitTvecRefTrap(ek, rtn, xOp, iOp, known, constK, knownFix, inb, dst, facts, attrs, st);
  } else {
    return xaAirH2lEmitTvecRefJoin(ek, rtn, xOp, iOp, known, constK, knownFix, inb, dst, facts, attrs, st);
  }
}

/**
 * True when every failing check of a typed element read raises (an explicit `rt_b_*_vec_ref`, or `at` on a proven
 * receiver) and no lane needs a returning call: an i64 lane outside the fixnum range boxes through `rtn` unless
 * `fxuse` proves an `h.fx.*` consumer or `elide-u64` elides the box for a `u64` consumer.
 */
// local
function xaAirH2lTvecTrapP(ek: unknown, rtn: unknown, known: unknown, attrs: unknown, dst: unknown, st: unknown): unknown {
  return (
    al_truthy((
      (!(al_eq(ek, sym("i64"))))
        ? true
        : ((!(xaAirVGetAttr(attrs, "fxuse") === null)) ? true : xaSbHasP(dst, xaAirH2lStElideu64(st)))
    ))
      ? (al_truthy(known) ? known : al_bool((!(al_equal(rtn, "rt_b_at")))))
      : null
  );
}

/**
 * Typed element read whose slow path only raises: a bad index reaches the shared `bounds` trap (the readers' own
 * error), a negative one is rebased in a cold block, and a wrong receiver re-runs `rtn` in a never-returning block.
 * An `inb` of `'var` (a variable index the vector shape facts proved within `[0, count)`) drops only the bounds
 * comparison: the receiver and fixnum index checks stay.
 */
export function xaAirH2lEmitTvecRefTrap(ek: unknown, rtn: unknown, xOp: unknown, iOp: unknown, known: unknown, constK: unknown, knownFix: unknown, inb: unknown, dst: unknown, facts: unknown, attrs: unknown, st: unknown): unknown {
  const src = xaAirH2lStSrc(st);
  const brg = xaAirH2lFreshBlk(st);
  const gblk = head(brg);
  const bce = al_or(
    (al_truthy(inb) ? al_bool((!(constK === null))) : null),
    () => (al_eq(inb, sym("var")) ? knownFix : null)
  );
  const brt = (al_truthy(bce) ? cons(null, tail(brg)) : xaAirH2lEnsureTypeTrapBlk("bounds", src, tail(brg)));
  const tblk = head(brt);
  const st1 = (
    al_truthy(known)
      ? tail(brt)
      : xaAirH2lEmitSubtagGuard(xOp, xaAirH2lTvecSubtag(ek), gblk, src, tail(brt))
  );
  const st2 = (
    ((!(constK === null)) || al_truthy(knownFix))
      ? st1
      : xaAirH2lEmitFixGuard(iOp, tblk, src, st1)
  );
  const cr = (((constK === null) && al_eq(inb, sym("var"))) ? xaAirH2lTvecVidxInb(ek, iOp, src, st2) : ((constK === null) ? xaAirH2lTvecVidxChk(ek, xOp, iOp, tblk, src, st2) : ((!al_truthy(inb)) ? xaAirH2lTvecCidxChk(constK, xOp, tblk, src, st2) : (al_truthy(known) ? null : (() => {
    const brl = xaAirH2lFreshBlk(st2);
    return cons(head(brl), cons(null, xaAirH2lCloseBlk(xaAirH2lJumpTerm(head(brl), null, src), tail(brl))));
  })()))));
  const st3 = (
    (cr === null)
      ? st2
      : (() => {
        const s0 = (
          al_truthy(bce)
            ? tail(tail(cr))
            : xaAirH2lFinishLocalTrapBlk("bounds", tblk, src, tail(tail(cr)))
        );
        const s1 = (al_truthy(known) ? s0 : xaAirH2lTvecEmitTrapBlk(gblk, rtn, xOp, iOp, src, s0));
        return xaAirH2lOpenBlk(head(cr), ((nth(1n, cr) === null) ? null : [[nth(1n, cr), "i64", null]]), null, s1);
      })()
  );
  const uiOp = (((!(cr === null)) && (!(nth(1n, cr) === null))) ? [sym("var"), nth(1n, cr)] : null);
  const er = xaAirH2lTvecLoadRaw(ek, xOp, uiOp, constK, st3);
  return xaAirH2lTvecRefFinishTr(ek, er, dst, facts, attrs, tail(er));
}

/**
 * Bounds check of a variable fixnum index: below the count, or negative and rebased by `+ n` in a cold block, it
 * enters the load block, else the `bounds` trap `tblk`. An 8-byte lane compares the tagged bits against `n << 3` and
 * passes them on as the byte offset. Leaves no block open; returns `(load-blk index-param . st)`.
 */
// local
function xaAirH2lTvecVidxChk(ek: unknown, xOp: unknown, iOp: unknown, tblk: unknown, src: unknown, st: unknown): unknown {
  const bitsP = xaAirH2lTvecBitsIdxP(ek);
  const wir = xaAirH2lEmitFresh("i64", "l.val.bits", [iOp], st);
  const sr = (
    al_truthy(bitsP)
      ? wir
      : xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(wir)], [sym("imm-i"), 3n]], tail(wir))
  );
  const lr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], xOp, [sym("imm-i"), 3n]], tail(sr));
  const l8r = (
    al_truthy(bitsP)
      ? xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(lr)], [sym("imm-i"), 3n]], tail(lr))
      : lr
  );
  const cr = xaAirH2lEmitFresh("b1", "l.ult", [[sym("var"), head(sr)], [sym("var"), head(l8r)]], tail(l8r));
  const brl = xaAirH2lFreshBlk(tail(cr));
  const brn = xaAirH2lFreshBlk(tail(brl));
  const st1 = (() => {
    const __th_1 = tail(brn);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(cr), head(brl), [head(sr)], head(brn), null, src), __th_1);
    return xaAirH2lOpenBlk(head(brn), null, ["cold"], __th_2);
  })();
  const ur = (
    al_truthy(bitsP)
      ? xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(wir)], [sym("imm-i"), 3n]], st1)
      : cons(head(sr), st1)
  );
  const ar = xaAirH2lEmitFresh("i64", "l.add", [[sym("var"), head(ur)], [sym("var"), head(lr)]], tail(ur));
  const c2r = xaAirH2lEmitFresh("b1", "l.ult", [[sym("var"), head(ar)], [sym("var"), head(lr)]], tail(ar));
  const pxr = (
    al_truthy(bitsP)
      ? xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(ar)], [sym("imm-i"), 3n]], tail(c2r))
      : cons(head(ar), tail(c2r))
  );
  const st2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(c2r), head(brl), [head(pxr)], tblk, null, src), tail(pxr));
  const pr = xaAirH2lFreshVal(st2);
  return cons(head(brl), cons(head(pr), tail(pr)));
}

/**
 * Variable fixnum index proven within `[0, count)`: enter the load block with no comparison, passing the tagged bits
 * for an 8-byte lane (already the byte offset) or the untagged index otherwise. Leaves no block open; returns
 * `(load-blk index-param . st)` like `xa-air-h2l-tvec-vidx-chk`.
 */
// local
function xaAirH2lTvecVidxInb(ek: unknown, iOp: unknown, src: unknown, st: unknown): unknown {
  const wir = xaAirH2lEmitFresh("i64", "l.val.bits", [iOp], st);
  const sr = (
    al_truthy(xaAirH2lTvecBitsIdxP(ek))
      ? wir
      : xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(wir)], [sym("imm-i"), 3n]], tail(wir))
  );
  const brl = xaAirH2lFreshBlk(tail(sr));
  const st1 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(head(brl), [head(sr)], src), tail(brl));
  const pr = xaAirH2lFreshVal(st1);
  return cons(head(brl), cons(head(pr), tail(pr)));
}

/**
 * Bounds check of a constant non-negative index (past the count it branches to `tblk`). Leaves no block open;
 * returns `(load-blk nil . st)`.
 */
// local
function xaAirH2lTvecCidxChk(constK: unknown, xOp: unknown, tblk: unknown, src: unknown, st: unknown): unknown {
  const lr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], xOp, [sym("imm-i"), 3n]], st);
  const cr = xaAirH2lEmitFresh("b1", "l.ult", [[sym("imm-i"), constK], [sym("var"), head(lr)]], tail(lr));
  const brl = xaAirH2lFreshBlk(tail(cr));
  return cons(
    head(brl),
    cons(null, xaAirH2lCloseBlk(xaAirH2lBrTerm(head(cr), head(brl), null, tblk, null, src), tail(brl)))
  );
}

/** Cold block `tblk` of a failed receiver guard: `rtn` on the original operands raises the exact type error. */
// local
function xaAirH2lTvecEmitTrapBlk(tblk: unknown, rtn: unknown, xOp: unknown, iOp: unknown, src: unknown, st: unknown): unknown {
  return xaAirH2lCloseTrapCall(rtn, xOp, iOp, src, xaAirH2lOpenBlk(tblk, null, ["cold"], st));
}

/**
 * Close the open cold block with `rtn x i`, a runtime reader call on operands it rejects (it raises and never
 * returns), then `unreachable`. Shared by the typed-vector and string reads.
 */
export function xaAirH2lCloseTrapCall(rtn: unknown, xOp: unknown, iOp: unknown, src: unknown, st: unknown): unknown {
  const cr = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), rtn], xOp, iOp], st);
  return xaAirH2lCloseBlk(xaAirMkTerm("unreachable", null, src, null), tail(cr));
}

/**
 * Finish a trap-form read in its load block: floats join the unboxed-f64 map, i32/u8 lanes become `tag0`
 * fixnums directly in `dst`, and fixnum-consumed i64 lanes check 61-bit range with `l.mul.ovf` and trap `int`.
 */
// local
function xaAirH2lTvecRefFinishTr(ek: unknown, er: unknown, dst: unknown, facts: unknown, attrs: unknown, st: unknown): unknown {
  if (al_eq(ek, sym("f64"))) {
    return tail(xaAirH2lBoxF64To(head(er), dst, facts, attrs, st));
  } else if (al_eq(ek, sym("f32"))) {
    const wr = xaAirH2lEmitFresh("f64", "l.cvt.f64.f32", [[sym("var"), head(er)]], st);
    return tail(xaAirH2lBoxF64To(head(wr), dst, facts, attrs, tail(wr)));
  } else if ((al_eq(ek, sym("i64")) && al_truthy(xaSbHasP(dst, xaAirH2lStElideu64(st))))) {
    return xaWordU64PutMap(dst, head(er), true, st);
  } else if (al_eq(ek, sym("i64"))) {
    const src = xaAirH2lStSrc(st);
    const brt = xaAirH2lEnsureTypeTrapBlk("int", src, st);
    const itblk = head(brt);
    const sxv = xaAirH2lFreshVal(tail(brt));
    const ovv = xaAirH2lFreshVal(tail(sxv));
    const s1 = xaAirH2lEmit(
      [[head(sxv), "i64"], [head(ovv), "b1"]],
      "l.mul.ovf",
      [[sym("var"), head(er)], [sym("imm-i"), 8n]],
      null,
      tail(ovv)
    );
    const bro = xaAirH2lFreshBlk(s1);
    const s2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(ovv), itblk, null, head(bro), null, src), tail(bro));
    const s3 = xaAirH2lFinishLocalTrapBlk("int", itblk, src, s2);
    const s4 = xaAirH2lOpenBlk(head(bro), null, null, s3);
    const s5 = xaAirH2lEmitDst(dst, "val", "l.fix.word", [[sym("var"), head(sxv)]], [["tag0", true]], s4);
    return xaAirH2lStSetKinds(s5, xaSbPut(dst, "fix", xaAirH2lStKmap(s5)), xaAirH2lStDkmap(s5));
  } else {
    const xr = xaAirH2lEmitFresh(
      "i64",
      (al_eq(ek, sym("u8")) ? "l.zext" : "l.sext"),
      [[sym("imm-type"), "i64"], [sym("var"), head(er)]],
      st
    );
    const sr = xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(xr)], [sym("imm-i"), 3n]], tail(xr));
    return xaAirH2lEmitDst(dst, "val", "l.fix.word", [[sym("var"), head(sr)]], [["tag0", true]], tail(sr));
  }
}

/**
 * Checked typed element read whose slow path may return (an i64 lane, or `at` on an unproven receiver): every
 * failing check calls `rtn` in one cold block that rejoins the fast path's result.
 */
export function xaAirH2lEmitTvecRefJoin(ek: unknown, rtn: unknown, xOp: unknown, iOp: unknown, known: unknown, constK: unknown, knownFix: unknown, inb: unknown, dst: unknown, facts: unknown, attrs: unknown, st: unknown): unknown {
  const src = xaAirH2lStSrc(st);
  const brs = xaAirH2lFreshBlk(st);
  const sblk = head(brs);
  const brj = xaAirH2lFreshBlk(tail(brs));
  const jblk = head(brj);
  const st1 = (
    al_truthy(known)
      ? tail(brj)
      : xaAirH2lEmitSubtagGuard(xOp, xaAirH2lTvecSubtag(ek), sblk, src, tail(brj))
  );
  const st2 = (
    ((!(constK === null)) || al_truthy(knownFix))
      ? st1
      : xaAirH2lEmitFixGuard(iOp, sblk, src, st1)
  );
  const bitsP = ((constK === null) ? xaAirH2lTvecBitsIdxP(ek) : null);
  const uir = (
    (!(constK === null))
      ? cons([sym("imm-i"), constK], st2)
      : (() => {
        const wir = xaAirH2lEmitFresh("i64", "l.val.bits", [iOp], st2);
        const sr = (
          al_truthy(bitsP)
            ? wir
            : xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(wir)], [sym("imm-i"), 3n]], tail(wir))
        );
        return cons([sym("var"), head(sr)], tail(sr));
      })()
  );
  const uiOp = head(uir);
  const bce = al_or((al_truthy(inb) ? al_bool((!(constK === null))) : null), () => al_eq(inb, sym("var")));
  const st3 = (
    al_truthy(bce)
      ? tail(uir)
      : (() => {
        const lr0 = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], xOp, [sym("imm-i"), 3n]], tail(uir));
        const lr = (
          al_truthy(bitsP)
            ? xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(lr0)], [sym("imm-i"), 3n]], tail(lr0))
            : lr0
        );
        const bndr = xaAirH2lEmitFresh("b1", "l.ult", [uiOp, [sym("var"), head(lr)]], tail(lr));
        const brf = xaAirH2lFreshBlk(tail(bndr));
        const __th_1 = tail(brf);
        const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(bndr), head(brf), null, sblk, null, src), __th_1);
        return xaAirH2lOpenBlk(head(brf), null, null, __th_2);
      })()
  );
  const er = xaAirH2lTvecLoadRaw(ek, xOp, uiOp, constK, st3);
  return xaAirH2lTvecRefFinish(ek, rtn, xOp, iOp, er, sblk, jblk, src, dst, facts, attrs, tail(er));
}

/**
 * Unbox/validate lane value `x` for packed setter of kind `ek` and emit `l.storex`. For 8-byte lanes (`f64`/`i64`),
 * `i-var` holds the tagged fixnum bits (byte offset, scale 1) matching `xa-air-h2l-tvec-load-raw`.
 */
// local
function xaAirH2lEmitPackedSetStore(ek: unknown, v: unknown, iVar: unknown, x: unknown, knownX: unknown, fail: unknown, src: unknown, st: unknown): unknown {
  const ty = xaAirH2lTvecEty(ek);
  const sc0 = xaAirH2lTvecScale(ek);
  const sc = ((sc0 === 8n) ? 1n : sc0);
  if (al_truthy(xaAirH2lTvecFloatP(ek))) {
    const fr = xaAirH2lUnboxF64Chk(x, knownX, fail, src, st);
    const lane = (
      al_eq(ek, sym("f32"))
        ? xaAirH2lEmitFresh("f32", "l.cvt.f32.f64", [[sym("var"), head(fr)]], tail(fr))
        : fr
    );
    return xaAirH2lEmitFacts(
      null,
      "l.storex",
      [
        [sym("imm-type"), ty],
        v,
        [sym("var"), iVar],
        [sym("imm-i"), sc],
        [sym("imm-i"), 11n],
        [sym("var"), head(lane)]
      ],
      null,
      null,
      tail(lane)
    );
  } else if ((al_eq(ek, sym("i64")) &&
    al_eq(xaAirVOpTag(x), sym("var")) &&
    al_truthy(xaSbHasP(xaAirVOpArg1(x), xaAirH2lStElideu64(st))) &&
    (!(xaWordU64LookupSigned(x, st) === null)))) {
    return xaAirH2lEmitFacts(
      null,
      "l.storex",
      [
        [sym("imm-type"), ty],
        v,
        [sym("var"), iVar],
        [sym("imm-i"), sc],
        [sym("imm-i"), 11n],
        [sym("var"), xaWordU64LookupSigned(x, st)]
      ],
      null,
      null,
      st
    );
  } else {
    const s6 = (al_truthy(knownX) ? st : xaAirH2lEmitFixGuard(x, fail, src, st));
    const xw = xaAirH2lEmitFresh("i64", "l.val.bits", [x], s6);
    const raw = xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(xw)], [sym("imm-i"), 3n]], tail(xw));
    const lane = (al_eq(ek, sym("u8")) ? (() => {
      const ok = xaAirH2lGuard("l.ule", [[sym("var"), head(raw)], [sym("imm-i"), 255n]], fail, src, tail(raw));
      return xaAirH2lEmitFresh("i8", "l.trunc", [[sym("imm-type"), "i8"], [sym("var"), head(raw)]], ok);
    })() : (al_eq(ek, sym("i32")) ? (() => {
      const __th_1 = xaAirH2lGuard("l.ge", [[sym("var"), head(raw)], [sym("imm-i"), -2147483648n]], fail, src, tail(raw));
      const __th_2 = xaAirH2lGuard("l.le", [[sym("var"), head(raw)], [sym("imm-i"), 2147483647n]], fail, src, __th_1);
      return xaAirH2lEmitFresh("i32", "l.trunc", [[sym("imm-type"), "i32"], [sym("var"), head(raw)]], __th_2);
    })() : raw));
    return xaAirH2lEmitFacts(
      null,
      "l.storex",
      [
        [sym("imm-type"), ty],
        v,
        [sym("var"), iVar],
        [sym("imm-i"), sc],
        [sym("imm-i"), 11n],
        [sym("var"), head(lane)]
      ],
      null,
      null,
      tail(lane)
    );
  }
}

/**
 * Inline certified affine packed vector setters (`rt_fbip_{i64,f64,i32,f32,u8}_vec_set`).
 * Checks sandbox != 2, subtag (skipped if `known-v`), in-place ownership via `rt_w1d_vec_writable` (the nursery or
 * current arena, or old space outside arenas: the exact test the FBIP routines apply, so large vectors stay inline;
 * expanded inline on x86-64, zero privileged TC slot reads in user AIR!), non-negative in-bounds fixnum index, and raw
 * lane value (consuming `f64-unbox-map` directly for f64/f32 so box allocation is elided). For 8-byte lanes (`i64`/`f64`),
 * checks the tagged fixnum bits directly against `len << 3` and stores with scale 1, sharing the exact bounds expression
 * and byte offset with `i64-vec-ref`/`f64-vec-ref`. Cold slow path re-boxes elided f64 if needed and delegates to the
 * full FBIP routine for frozen/sandboxed/negative-index/fixnum-to-f64/error cases.
 */
export function xaAirH2lEmitPackedSet(ek: unknown, args: unknown, knownV: unknown, knownI: unknown, knownX: unknown, dst: unknown, st: unknown): unknown {
  const v = nth(1n, args);
  const idx = nth(2n, args);
  const x = nth(3n, args);
  const uvX = (al_truthy(xaAirH2lTvecFloatP(ek)) ? xaAirH2lLookupUnboxedF64(x, st) : null);
  const u64X = (
    (al_eq(ek, sym("i64")) &&
      al_eq(xaAirVOpTag(x), sym("var")) &&
      al_truthy(xaSbHasP(xaAirVOpArg1(x), xaAirH2lStElideu64(st))))
      ? xaWordU64LookupSigned(x, st)
      : null
  );
  const bitsP = xaAirH2lTvecBitsIdxP(ek);
  const src = xaAirH2lStSrc(st);
  const slow = xaAirH2lFreshBlk(st);
  const fail = head(slow);
  const join = xaAirH2lFreshBlk(tail(slow));
  const sb = xaAirH2lEmitFresh(
    "i64",
    "l.tc.load",
    [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]],
    tail(join)
  );
  const s0 = xaAirH2lGuard("l.ne", [[sym("var"), head(sb)], [sym("imm-i"), 2n]], fail, src, tail(sb));
  const s1 = (al_truthy(knownV) ? s0 : xaAirH2lEmitSubtagGuard(v, xaAirH2lTvecSubtag(ek), fail, src, s0));
  const vw = xaAirH2lEmitFresh("i64", "l.val.bits", [v], s1);
  const obj = xaAirH2lEmitFresh("i64", "l.sub", [[sym("var"), head(vw)], [sym("imm-i"), 5n]], tail(vw));
  const owner = xaAirH2lEmitFresh(
    "i64",
    "call.rt",
    [[sym("imm-sym"), "rt_w1d_vec_writable"], [sym("var"), head(obj)]],
    tail(obj)
  );
  const s3 = xaAirH2lGuard("l.ne", [[sym("var"), head(owner)], [sym("imm-i"), 0n]], fail, src, tail(owner));
  const s4 = (al_truthy(knownI) ? s3 : xaAirH2lEmitFixGuard(idx, fail, src, s3));
  const iw = xaAirH2lEmitFresh("i64", "l.val.bits", [idx], s4);
  const i = (
    al_truthy(bitsP)
      ? iw
      : xaAirH2lEmitFresh("i64", "l.sar", [[sym("var"), head(iw)], [sym("imm-i"), 3n]], tail(iw))
  );
  const lenr0 = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], v, [sym("imm-i"), 3n]], tail(i));
  const lenr = (
    al_truthy(bitsP)
      ? xaAirH2lEmitFresh("i64", "l.shl", [[sym("var"), head(lenr0)], [sym("imm-i"), 3n]], tail(lenr0))
      : lenr0
  );
  const s5 = xaAirH2lGuard("l.ult", [[sym("var"), head(i)], [sym("var"), head(lenr)]], fail, src, tail(lenr));
  const s7 = xaAirH2lEmitPackedSetStore(ek, v, head(i), x, (al_truthy(knownX) ? knownX : al_bool((!(uvX === null)))), fail, src, s5);
  const s8 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(head(join), [xaAirVOpArg1(v)], src), s7);
  const s9 = xaAirH2lOpenBlk(fail, null, ["cold"], s8);
  const ret = ((!(uvX === null)) ? (() => {
    const bx = xaAirH2lBoxF64To(uvX, null, null, null, s9);
    return xaAirH2lEmitFresh("val", "call.rt", [nth(0n, args), v, idx, [sym("var"), head(bx)]], tail(bx));
  })() : ((!(u64X === null)) ? (() => {
    const bx = xaAirH2lEmitFresh("val", "call.rt", [[sym("imm-sym"), "rt_w1d_i64_to_val"], [sym("var"), u64X]], s9);
    return xaAirH2lEmitFresh("val", "call.rt", [nth(0n, args), v, idx, [sym("var"), head(bx)]], tail(bx));
  })() : xaAirH2lEmitFresh("val", "call.rt", args, s9)));
  const s10 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(head(join), [head(ret)], src), tail(ret));
  return xaAirH2lOpenBlk(head(join), [[dst, "val", null]], null, s10);
}

/** Reserved data-kinds key of the certificate table (a leading space keeps it apart from every legal data name). */
export function xaAirWproofTblKey(): unknown {
  return " wproof";
}

/** Certificate table (function name -> entry) that `data-kinds` carries, or nil when the module has none. */
export function xaAirWproofTbl(dk: unknown): unknown {
  if ((dk === null)) {
    return null;
  } else {
    return xaSbGetVal(xaAirWproofTblKey(), dk);
  }
}

/** Name of the guard-free twin of function `nm`. */
export function xaAirWproofTwinName(nm: unknown): unknown {
  return ("__air_u_" + nm);
}

/** True for a worker symbol only a certified direct call may name: a twin (`__air_u_`) or an unchecked f64 worker. */
export function xaAirWproofWorkerSymP(s: unknown): unknown {
  return (
    stringp(s)
      ? al_or(stringEqAt(s, 0n, "__air_u_"), () => stringEqAt(s, 0n, "__air_lamu_"))
      : null
  );
}

/**
 * Checked same-rep partner of worker symbol `s` (a twin's `<name>`, the raw-only `__air_lam_<name>_f64` of an
 * unchecked f64 worker), else nil.
 */
export function xaAirWproofPartner(s: unknown): unknown {
  if ((!stringp(s))) {
    return null;
  } else if (al_truthy(stringEqAt(s, 0n, "__air_u_"))) {
    return al_sub(s, 8n, al_len(s));
  } else if (al_truthy(stringEqAt(s, 0n, "__air_lamu_"))) {
    return ("__air_lam_" + al_sub(s, 11n, al_len(s)));
  } else {
    return null;
  }
}

/** True when `n` is a canonical constant `K` the schema and the Pillar C arithmetic bound both accept. */
export function xaAirWproofKOkP(n: unknown): unknown {
  return xaAirLinOkP(n);
}

/** True when `c` is a peer coefficient `1 <= C <= 2^16`. */
export function xaAirWproofCOkP(c: unknown): unknown {
  return (al_truthy(xaAirLinOkP(c)) ? (al_bool((c >= 1n)) && al_bool((c <= 65536n))) : null);
}

/**
 * Insert `(k . c)` into the index-sorted term list `ts` (merging an equal index, dropping a zero sum); `acc` holds
 * the passed smaller terms in reverse.
 */
export function xaAirWproofInsTerm(k: unknown, c: unknown, ts: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return xaRevPrepend(acc, [cons(k, c)]);
  } else if ((head(head(ts)) === k)) {
    const nc = (c + tail(head(ts)));
    if ((nc === 0n)) {
      return xaRevPrepend(acc, tail(ts));
    } else {
      return xaRevPrepend(acc, cons(cons(k, nc), tail(ts)));
    }
  } else if ((k < head(head(ts)))) {
    return xaRevPrepend(acc, cons(cons(k, c), ts));
  } else {
    return xaAirWproofInsTerm(k, c, tail(ts), cons(head(ts), acc));
  }
}

/**
 * Terms `ts` renamed through `ren` (root -> index; nil keeps indices) and sorted, or 'bad for an unmapped root or a
 * coefficient outside the Pillar C bound.
 */
export function xaAirWproofCanonLoop(ts: unknown, ren: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return acc;
  } else {
    const k0 = head(head(ts));
    const k = ((ren === null) ? k0 : xaSbGetVal(k0, ren));
    const c = tail(head(ts));
    if (((!numberp(k)) || (!al_truthy(xaAirLinOkP(c))))) {
      return sym("bad");
    } else {
      return xaAirWproofCanonLoop(tail(ts), ren, xaAirWproofInsTerm(k, c, acc, null));
    }
  }
}

/**
 * Pillar C canonical form of normal form `e` (`(c0 . ((root . c) ...))`) after renaming roots through the peer map
 * `ren` and sorting the terms by index: nil when a root has no peer or a constant or coefficient leaves the
 * xa-air-lin-ok-p bound. Two facts are equal exactly when their canonical forms are `equal`.
 */
export function xaAirWproofLinCanon(e: unknown, ren: unknown): unknown {
  if (((e === null) || (!al_truthy(xaAirLinOkP(head(e)))))) {
    return null;
  } else {
    const ts = xaAirWproofCanonLoop(tail(e), ren, null);
    if (al_eq(ts, sym("bad"))) {
      return null;
    } else {
      return cons(head(e), ts);
    }
  }
}

/** Coefficient of `root` in the Pillar C term list `ts`, 0 when absent. */
export function xaAirWproofCoef(root: unknown, ts: unknown): unknown {
  if ((ts === null)) {
    return 0n;
  } else if (al_equal(head(head(ts)), root)) {
    return tail(head(ts));
  } else {
    return xaAirWproofCoef(root, tail(ts));
  }
}

/**
 * Peer terms of `len(r) = sign*(rest)` for the solved position `i`: each other root of `ts` mapped to its argument
 * position through `pos` with coefficient `sign*c` (which must be a valid peer coefficient), sorted; 'bad otherwise.
 */
export function xaAirWproofSolveTerms(ts: unknown, r: unknown, sign: unknown, pos: unknown, i: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return acc;
  } else if (al_equal(head(head(ts)), r)) {
    return xaAirWproofSolveTerms(tail(ts), r, sign, pos, i, acc);
  } else {
    const j = xaSbGetVal(head(head(ts)), pos);
    const c = (sign * tail(head(ts)));
    if (((!numberp(j)) || (j === i) || (!al_truthy(xaAirWproofCOkP(c))))) {
      return sym("bad");
    } else {
      return xaAirWproofSolveTerms(tail(ts), r, sign, pos, i, xaAirWproofInsTerm(j, c, acc, null));
    }
  }
}

/**
 * Fact `(i . (K . terms))` the exact relation `d = 0` (a normal form over length roots) gives the parameter at
 * position `i` whose argument root is `r`, peers mapped through `pos` (root -> first position): solvable only when
 * `r` has coefficient +-1, every peer coefficient is in `1 .. 2^16`, at most 4 peers, and `K >= 0` without peers.
 */
export function xaAirWproofSolveAt(d: unknown, r: unknown, i: unknown, pos: unknown): unknown {
  const a = xaAirWproofCoef(r, tail(d));
  if ((!((a === 1n) || (a === -1n)))) {
    return null;
  } else {
    const sign = ((a === 1n) ? -1n : 1n);
    const k = (sign * head(d));
    const cn = xaAirWproofSolveTerms(tail(d), r, sign, pos, i, null);
    if (al_eq(cn, sym("bad"))) {
      return null;
    } else if ((!al_truthy(xaAirWproofKOkP(k)))) {
      return null;
    } else if (((cn === null) && (k < 0n))) {
      return null;
    } else if ((xaListLen(cn) > 4n)) {
      return null;
    } else {
      return cons(i, cons(k, cn));
    }
  }
}

/** Member test of a canonical `(I . canon)` fact in `fs`. */
export function xaAirWproofFactMemP(f: unknown, fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if (al_equal(head(fs), f)) {
    return true;
  } else {
    return xaAirWproofFactMemP(f, tail(fs));
  }
}

/** Facts of `a` that `b` also holds, in `a`'s order. */
export function xaAirWproofFactsAnd(a: unknown, b: unknown, acc: unknown): unknown {
  if ((a === null)) {
    return reverse(acc);
  } else if (al_truthy(xaAirWproofFactMemP(head(a), b))) {
    return xaAirWproofFactsAnd(tail(a), b, cons(head(a), acc));
  } else {
    return xaAirWproofFactsAnd(tail(a), b, acc);
  }
}

/** True when every fact of `need` is in `have`. */
export function xaAirWproofFactsSubP(need: unknown, have: unknown): unknown {
  if ((need === null)) {
    return true;
  } else if (al_truthy(xaAirWproofFactMemP(head(need), have))) {
    return xaAirWproofFactsSubP(tail(need), have);
  } else {
    return null;
  }
}

/** `fs` with each fact of `xs` it lacks appended (at most 16 facts are kept). */
export function xaAirWproofFactsUnion(fs: unknown, xs: unknown): unknown {
  if (((xs === null) || (xaListLen(fs) >= 16n))) {
    return fs;
  } else if (al_truthy(xaAirWproofFactMemP(head(xs), fs))) {
    return xaAirWproofFactsUnion(fs, tail(xs));
  } else {
    return xaAirWproofFactsUnion(xaAppendFast(fs, [head(xs)]), tail(xs));
  }
}

/** Map from each argument root of `roots` (a list, position order) to its first position. */
export function xaAirWproofPosMap(roots: unknown, i: unknown, acc: unknown): unknown {
  if ((roots === null)) {
    return acc;
  } else if ((stringp(head(roots)) && (!(al_truthy(xaSbHasP(head(roots), acc)))))) {
    return xaAirWproofPosMap(tail(roots), al_wrap((i + 1n)), xaSbPut(head(roots), i, acc));
  } else {
    return xaAirWproofPosMap(tail(roots), al_wrap((i + 1n)), acc);
  }
}

/** Facts the relation `d = 0` gives every argument position `i..` of `rs` (remaining roots), consed onto `acc`. */
export function xaAirWproofSolveRel(d: unknown, rs: unknown, i: unknown, pos: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return acc;
  } else {
    const f = (stringp(head(rs)) ? xaAirWproofSolveAt(d, head(rs), i, pos) : null);
    return xaAirWproofSolveRel(d, tail(rs), al_wrap((i + 1n)), pos, (((f === null) || al_truthy(xaAirWproofFactMemP(f, acc))) ? acc : cons(f, acc)));
  }
}

/** Facts every relation of `rels` gives the argument roots `roots` of one site. */
export function xaAirWproofSolveRels(rels: unknown, roots: unknown, pos: unknown, acc: unknown): unknown {
  if ((rels === null)) {
    return reverse(acc);
  } else {
    return xaAirWproofSolveRels(tail(rels), roots, pos, xaAirWproofSolveRel(head(rels), roots, 0n, pos, acc));
  }
}

/** True when the relations `d1 = 0` and `d2 = 0` are the same equation (`d1 = d2` or `d1 = -d2` exactly). */
export function xaAirWproofRelEqP(d1: unknown, d2: unknown): unknown {
  if (((d1 === null) || (d2 === null))) {
    return null;
  } else {
    const a = xaAirLinSub(d1, d2, 0n);
    const b = xaAirLinSub(d1, xaAirLinSub(cons(0n, null), d2, 0n), 0n);
    return (
      (pairp(a) && (al_bool((head(a) === 0n)) && al_bool((tail(a) === null)))) ||
      (pairp(b) && (al_bool((head(b) === 0n)) && al_bool((tail(b) === null))))
    );
  }
}

/** Member test of relation `d` in `ds` (as the same equation). */
export function xaAirWproofRelMemP(d: unknown, ds: unknown): unknown {
  if ((ds === null)) {
    return null;
  } else if (al_truthy(xaAirWproofRelEqP(d, head(ds)))) {
    return true;
  } else {
    return xaAirWproofRelMemP(d, tail(ds));
  }
}

/** Relations of `a` that `b` also holds. */
export function xaAirWproofRelsAnd(a: unknown, b: unknown, acc: unknown): unknown {
  if ((a === null)) {
    return reverse(acc);
  } else if (al_truthy(xaAirWproofRelMemP(head(a), b))) {
    return xaAirWproofRelsAnd(tail(a), b, cons(head(a), acc));
  } else {
    return xaAirWproofRelsAnd(tail(a), b, acc);
  }
}

/** `a` with each relation of `xs` it lacks appended, keeping at most 16 relations. */
export function xaAirWproofRelsUnion(a: unknown, xs: unknown): unknown {
  if (((xs === null) || (xaListLen(a) >= 16n))) {
    return a;
  } else if (((head(xs) === null) || (tail(head(xs)) === null) || al_truthy(xaAirWproofRelMemP(head(xs), a)))) {
    return xaAirWproofRelsUnion(a, tail(xs));
  } else {
    return xaAirWproofRelsUnion(xaAppendFast(a, [head(xs)]), tail(xs));
  }
}

/**
 * Named fact of canonical form `cn`: `("len-lin" K (C peer) ...)`, peers named through parameter list `ps`, or
 * `("shape" S)` for a `shape` fact.
 */
export function xaAirWproofNamedFact(cn: unknown, ps: unknown): unknown {
  if (al_truthy(xaAirWproofShapeP(cn))) {
    return ["shape", nth(1n, cn)];
  } else {
    return cons("len-lin", cons(head(cn), xaAirWproofNamedTerms(tail(cn), ps, null)));
  }
}

/** `(C name)` peer terms of canonical terms `ts`, named through parameter list `ps`. */
export function xaAirWproofNamedTerms(ts: unknown, ps: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return reverse(acc);
  } else {
    return xaAirWproofNamedTerms(tail(ts), ps, cons([tail(head(ts)), xaAirVParamName(nth(head(head(ts)), ps))], acc));
  }
}

/** Refine/check substitution of the instructions `i..n-1` (`h.refine` and `h.check` results map to their source). */
export function xaAirWproofSubstInsts(insts: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    const src = ((al_equal(op, "h.refine") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("var"))) ? xaAirVOpArg1(head(args)) : ((al_equal(op, "h.check") &&
      pairp(args) &&
      pairp(tail(args)) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("var"))) ? xaAirVOpArg1(nth(1n, args)) : null));
    return xaAirWproofSubstInsts(insts, al_wrap((i + 1n)), n, (
      (stringp(src) && pairp(dsts) && (tail(dsts) === null))
        ? xaSbPut(head(head(dsts)), src, acc)
        : acc
    ));
  }
}

/** Length-read map of the instructions `i..n-1`: result name -> `(root . kind)` by H2L's own read classification. */
export function xaAirWproofLenofInsts(insts: unknown, i: unknown, n: unknown, subst: unknown, valtbl: unknown, blocks: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(insts, i);
    const desc = xaAirH2lVsDesc(al_str(xaAirInstOp(ins)), ins, subst, valtbl, blocks);
    const kt = ((desc === null) ? null : xaAirH2lVsTagKt(head(desc)));
    return xaAirWproofLenofInsts(insts, al_wrap((i + 1n)), n, subst, valtbl, blocks, ((kt === null) ? acc : xaSbPut(head(head(xaAirInstDsts(ins))), cons(nth(1n, desc), kt), acc)));
  }
}

/** `subst` over every block of `blocks` from index `b` (no length-read scan). */
// local
function xaAirWproofScanSubstBlks(blocks: unknown, b: unknown, nb: unknown, subst: unknown): unknown {
  if ((b >= nb)) {
    return subst;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirWproofScanSubstBlks(blocks, al_wrap((b + 1n)), nb, xaAirWproofSubstInsts(insts, 0n, al_len(insts), subst));
  }
}

/** `lenof` over every block of `blocks` from index `b` using precomputed substitution `subst`. */
// local
function xaAirWproofScanLenofBlks(blocks: unknown, b: unknown, nb: unknown, valtbl: unknown, subst: unknown, lenof: unknown): unknown {
  if ((b >= nb)) {
    return lenof;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirWproofScanLenofBlks(blocks, al_wrap((b + 1n)), nb, valtbl, subst, xaAirWproofLenofInsts(insts, 0n, al_len(insts), subst, valtbl, blocks, lenof));
  }
}

/**
 * Analysis record `(vec fn blocks valtbl subst lenof preds rpo idom ctx ws succs dag-rnv)` of an AIR-H function; the
 * substitution, length map, dense successor vector, and DAG rank vector are computed once before any query.
 */
export function xaAirWproofHInfo(fn: unknown): unknown {
  return xaAirWproofHInfoOpts(fn, true, true);
}

/** Exact Pillar C normal form of AIR-H operand `op` in the function of analysis record `fi`, or nil. */
export function xaAirWproofHEval(fi: unknown, op: unknown): unknown {
  return xaAirLinEvalStk(
    [[1n, op, 0n]],
    0n,
    null,
    0n,
    al_vec_ref(fi, 3n),
    al_vec_ref(fi, 2n),
    al_vec_ref(fi, 1n),
    al_vec_ref(fi, 4n)
  );
}

/** True for a runtime routine that writes no heap memory a witness depends on (the ACR poll `rt_acr_poll` only yields). */
export function xaAirWproofSafeRtP(cn: unknown): unknown {
  return (
    al_equal(cn, "rt_b_len")
      ? true
      : al_or(
        xaAirH2lVsTlenRtP(cn),
        () => (
          al_equal(cn, "rt_b_add")
            ? true
            : (
              al_equal(cn, "rt_b_sub")
                ? true
                : (
                  al_equal(cn, "rt_b_mul")
                    ? true
                    : (
                      al_equal(cn, "rt_b_num_eq")
                        ? true
                        : (
                          al_equal(cn, "rt_b_lt")
                            ? true
                            : (
                              al_equal(cn, "rt_b_le")
                                ? true
                                : (
                                  al_equal(cn, "rt_b_gt")
                                    ? true
                                    : (
                                      al_equal(cn, "rt_b_ge")
                                        ? true
                                        : (
                                          al_equal(cn, "rt_b_at")
                                            ? true
                                            : al_or(
                                              xaAirH2lVsTrefRtP(cn),
                                              () => al_or(
                                                xaAirWproofMakeRtP(cn),
                                                () => (
                                                  al_equal(cn, "rt_add2") ||
                                                  (
                                                    al_equal(cn, "rt_sub2") ||
                                                    (
                                                      al_equal(cn, "rt_mul2") ||
                                                      (
                                                        al_equal(cn, "rt_b_vec_ref") ||
                                                        (
                                                          al_equal(cn, "rt_b_f64_add") ||
                                                          (
                                                            al_equal(cn, "rt_b_f64_sub") ||
                                                            (al_equal(cn, "rt_b_f64_mul") || (al_equal(cn, "rt_b_f64_div") || al_equal(cn, "rt_acr_poll")))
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

/** True for a packed or plain vector constructor routine whose result has exactly its first argument's length. */
export function xaAirWproofMakeRtP(cn: unknown): unknown {
  return (
    al_equal(cn, "rt_b_f64_vec_make") ||
    (
      al_equal(cn, "rt_b_i64_vec_make") ||
      (
        al_equal(cn, "rt_b_f32_vec_make") ||
        (al_equal(cn, "rt_b_i32_vec_make") || al_equal(cn, "rt_b_u8_vec_make"))
      )
    )
  );
}

/**
 * True when AIR-H or AIR-L instruction `ins` cannot invalidate a length relation: no direct, closure or unknown
 * runtime call, no FBIP reuse, and no heap `write` in its op-table effect mask.
 */
export function xaAirWproofSafeInstP(ins: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  const info = xaAirOpInfo(op);
  if (al_equal(op, "call.rt")) {
    return (
      pairp(args)
        ? (
          al_eq(xaAirVOpTag(head(args)), sym("imm-sym"))
            ? xaAirWproofSafeRtP(al_str(xaAirVOpArg1(head(args))))
            : null
        )
        : null
    );
  } else if ((al_equal(op, "call") ||
    al_equal(op, "call.u") ||
    al_equal(op, "call.clo") ||
    al_equal(op, "call.ext") ||
    al_equal(op, "h.mv.call"))) {
    return null;
  } else if ((info === null)) {
    return null;
  } else if ((!(numberp(nth(4n, info))))) {
    return null;
  } else {
    return al_bool(((nth(4n, info) & 2n) === 0n));
  }
}

/** True when instructions `i..n-1` are all kill-free. */
export function xaAirWproofSafeInstsP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(xaAirWproofSafeInstP(al_vec_ref(insts, i)))) {
    return xaAirWproofSafeInstsP(insts, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/**
 * Relations that `br` condition `c-op` having value `truth` establishes on AIR-H: a true `h.num.eq A B` gives the
 * exact `eval(A) - eval(B) = 0` when both sides normalize (exact promoting arithmetic only; `h.fx.*`, `h.eq` and
 * ordered comparisons give none).
 */
export function xaAirWproofHCondRels(fi: unknown, cOp: unknown, truth: unknown): unknown {
  const ins = (
    (al_truthy(truth) && al_eq(xaAirVOpTag(cOp), sym("var")))
      ? xaAirH2lVsDefInst(xaAirVOpArg1(cOp), al_vec_ref(fi, 2n), al_vec_ref(fi, 1n))
      : null
  );
  if (((ins === null) ||
    (!(al_equal(al_str(xaAirInstOp(ins)), "h.num.eq"))) ||
    (!(xaListLen(xaAirInstArgs(ins)) === 2n)))) {
    return null;
  } else {
    const ea = xaAirWproofHEval(fi, nth(0n, xaAirInstArgs(ins)));
    const eb = ((ea === null) ? null : xaAirWproofHEval(fi, nth(1n, xaAirInstArgs(ins))));
    const d = ((eb === null) ? null : xaAirLinSub(ea, eb, 0n));
    if ((pairp(d) && pairp(tail(d)))) {
      return [d];
    } else {
      return null;
    }
  }
}

/**
 * Truth value the edge from `br` terminator arguments `targs` into the block named `bname` gives the condition:
 * 't on the true target only, 'f on the false target only, else nil.
 */
export function xaAirWproofEdgeTruth(targs: unknown, bname: unknown): unknown {
  if (((!(xaListLen(targs) === 3n)) ||
    (!(al_eq(xaAirVOpTag(nth(1n, targs)), sym("blk-ref")))) ||
    (!(al_eq(xaAirVOpTag(nth(2n, targs)), sym("blk-ref")))))) {
    return null;
  } else {
    const tn = nth(1n, nth(1n, targs));
    const fname = nth(1n, nth(2n, targs));
    if ((al_equal(tn, bname) && (!(al_equal(fname, bname))))) {
      return true;
    } else if ((al_equal(fname, bname) && (!(al_equal(tn, bname))))) {
      return sym("f");
    } else {
      return null;
    }
  }
}

/**
 * Relations the edge from block `p` into block `x` establishes (its `br` condition), read by the AIR-L patterns when
 * `lvl` is set and by the AIR-H `h.num.eq` reader otherwise; none unless every witness origin of the condition (its
 * length reads and their operands) reaches the branch kill-free, so a length read before a kill is never current.
 */
export function xaAirWproofEdgeRels(fi: unknown, p: unknown, x: unknown, lvl: unknown): unknown {
  const blocks = al_vec_ref(fi, 1n);
  const term = xaAirBlkTerm(al_vec_ref(blocks, p));
  const targs = ((term === null) ? null : xaAirTermArgs(term));
  const tr = (
    ((!(term === null)) && al_equal(al_str(xaAirTermOp(term)), "br"))
      ? xaAirWproofEdgeTruth(targs, xaAirBlkName(al_vec_ref(blocks, x)))
      : null
  );
  const rs = ((tr === null) ? null : (al_truthy(lvl) ? xaAirWproofLCondRels(fi, nth(0n, targs), al_eq(tr, true)) : xaAirWproofHCondRels(fi, nth(0n, targs), al_eq(tr, true))));
  if ((pairp(rs) && al_truthy(xaAirWproofOpsKfP(fi, lvl, [nth(0n, targs)], p, -1n)))) {
    return rs;
  } else {
    return null;
  }
}

/**
 * Entry relations of block `x` from its predecessors `ps` given the entry relations `ins` (block -> list) of the
 * blocks already walked; 'none when a predecessor is not walked yet (a back edge), else the intersection over every
 * predecessor edge of `in(p)` plus the relation its branch establishes, both dropped when `p` holds a kill (the
 * compared lengths may change before the branch).
 */
export function xaAirWproofPredsRels(fi: unknown, ps: unknown, x: unknown, ins: unknown, lvl: unknown, acc: unknown, first: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    const p = head(ps);
    if ((!ins.has(p))) {
      return sym("none");
    } else {
      const blk = al_vec_ref(al_vec_ref(fi, 1n), p);
      const insts = xaAirBlkInsts(blk);
      const safe = xaAirWproofSafeInstsP(insts, 0n, al_len(insts));
      const out = (
        al_truthy(safe)
          ? xaAirWproofRelsUnion((ins.get(p) ?? null), xaAirWproofEdgeRels(fi, p, x, lvl))
          : null
      );
      return xaAirWproofPredsRels(fi, tail(ps), x, ins, lvl, (al_truthy(first) ? out : xaAirWproofRelsAnd(acc, out, null)), null);
    }
  }
}

/**
 * Forward dataflow over the reverse postorder `rpo`: entry relations of every reached block (`in`, block -> list);
 * the entry block and a block entered by an unwalked back edge start with none.
 */
export function xaAirWproofRelsWalk(fi: unknown, rpo: unknown, lvl: unknown, ins: unknown): unknown {
  if ((rpo === null)) {
    return ins;
  } else {
    const x = head(rpo);
    const ps = ((al_vec_ref(fi, 5n)).get(x) ?? null);
    const r = (((x === 0n) || (ps === null)) ? null : xaAirWproofPredsRels(fi, ps, x, ins, lvl, null, true));
    return xaAirWproofRelsWalk(fi, tail(rpo), lvl, mapPut(ins, x, (al_eq(r, sym("none")) ? null : r)));
  }
}

/**
 * W1 relation of the value `r` an AIR-H constructor defines: `len(r) = eval(N)` for `*-vec-make N fill`, `len(r) = k`
 * for a `k`-element `h.vec.new`; nil otherwise.
 */
export function xaAirWproofHCtorRel(fi: unknown, r: unknown): unknown {
  const ins = xaAirH2lVsDefInst(r, al_vec_ref(fi, 2n), al_vec_ref(fi, 1n));
  const op = ((ins === null) ? "" : al_str(xaAirInstOp(ins)));
  const args = ((ins === null) ? null : xaAirInstArgs(ins));
  if (al_equal(op, "h.vec.new")) {
    return cons((0n - xaListLen(args)), [cons(r, 1n)]);
  } else if ((al_equal(op, "call.rt") &&
    (xaListLen(args) === 3n) &&
    al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
    al_truthy(xaAirWproofMakeRtP(al_str(xaAirVOpArg1(head(args))))))) {
    const en = xaAirWproofHEval(fi, nth(1n, args));
    if ((en === null)) {
      return null;
    } else {
      return xaAirLinSub(cons(0n, [cons(r, 1n)]), en, 0n);
    }
  } else {
    return null;
  }
}

/**
 * W1 relations of every argument root of `roots` whose constructor and length operands reach the site before
 * instruction `i` of block `b` kill-free.
 */
export function xaAirWproofCtorRels(fi: unknown, roots: unknown, lvl: unknown, b: unknown, i: unknown, acc: unknown): unknown {
  if ((roots === null)) {
    return acc;
  } else {
    const d0 = ((!stringp(head(roots))) ? null : (al_truthy(lvl) ? xaAirWproofLCtorRel(fi, head(roots)) : xaAirWproofHCtorRel(fi, head(roots))));
    const d = (
      (pairp(d0) && al_truthy(xaAirWproofOpsKfP(fi, lvl, [[sym("var"), head(roots)]], b, i)))
        ? d0
        : null
    );
    return xaAirWproofCtorRels(fi, tail(roots), lvl, b, i, ((d === null) ? acc : xaAirWproofRelsUnion(acc, [d])));
  }
}

/** Argument roots of call operands `args` (position order): the substituted SSA name of a `var`, else nil. */
export function xaAirWproofArgRoots(args: unknown, subst: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    return xaAirWproofArgRoots(tail(args), subst, cons(xaAirH2lVsRoot(head(args), subst), acc));
  }
}

/**
 * W1/W2 facts at the call in block `b` before instruction `i` (`-1` for terminator), skipping `shape-raw` when
 * `need-shape-p` is nil (the callee has no struct shape needs).
 */
// local
function xaAirWproofSiteFactsOpt(fi: unknown, b: unknown, i: unknown, args: unknown, ins: unknown, lvl: unknown, needShapeP: unknown): unknown {
  const insts = xaAirBlkInsts(al_vec_ref(al_vec_ref(fi, 1n), b));
  const upto = ((i < 0n) ? al_len(insts) : i);
  const roots = xaAirWproofArgRoots(args, al_vec_ref(fi, 3n), null);
  const pos = xaAirWproofPosMap(roots, 0n, new Map());
  const r0 = (al_truthy(xaAirWproofSafeInstsP(insts, 0n, upto)) ? (ins.get(b) ?? null) : null);
  const rels = xaAirWproofCtorRels(fi, roots, lvl, b, i, r0);
  const base = xaAirWproofSolveRels(rels, roots, pos, null);
  if (al_truthy(needShapeP)) {
    return xaAirWproofShapeRaw(fi, roots, lvl, b, i, 0n, base);
  } else {
    return base;
  }
}

/**
 * W1/W2 facts at the call in block `b` whose instructions before position `i` (all of them for a terminator, `i` =
 * -1) must be kill-free, with argument operands `args`, given the entry relations `ins` of the walk: the solved
 * `len-lin` facts and, per argument, the raw `shape` atoms its constructor and dominating guards establish.
 */
export function xaAirWproofSiteFacts(fi: unknown, b: unknown, i: unknown, args: unknown, ins: unknown, lvl: unknown): unknown {
  return xaAirWproofSiteFactsOpt(fi, b, i, args, ins, lvl, true);
}

/** Scan `insts[i..n)` collecting module call sites and witness-source bitmask (1: `h.num.eq`, 2: len ctor, 4: callee in `nm`). */
// local
function xaAirWproofInstSitesFl(insts: unknown, i: bigint, n: bigint, b: bigint, names: unknown, nm: unknown, acc: unknown, fl: bigint): unknown {
  if ((i >= n)) {
    return cons(acc, fl);
  } else {
    const ins = al_vec_ref(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const args = xaAirInstArgs(ins);
    const cn = ((al_equal(op, "call") || al_equal(op, "call.u")) ? xaAirVCalleeName(args) : null);
    const hit = (
      stringp(cn)
        ? (al_truthy(xaSbHasP(cn, names)) ? al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) : null)
        : null
    );
    const f1 = (al_equal(op, "h.num.eq") ? (fl | 1n) : ((al_equal(op, "h.vec.new") ||
      (al_equal(op, "call.rt") &&
        pairp(args) &&
        al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
        al_truthy(xaAirWproofMakeRtP(al_str(xaAirVOpArg1(head(args))))))) ? (fl | 2n) : fl));
    const f2 = ((al_truthy(hit) && ((f1 & 4n) === 0n) && (!((nm.get(cn) ?? null) === null))) ? (f1 | 4n) : f1);
    return xaAirWproofInstSitesFl(insts, al_wrap((i + 1n)), n, b, names, nm, (al_truthy(hit) ? cons([b, i, cn, tail(args)], acc) : acc), f2);
  }
}

/** Scan blocks `b..nb-1` collecting `(sites . flags)` in one pass for `xa-air-wproof-fn-sites`. */
// local
function xaAirWproofBlkSitesFl(blocks: unknown, b: bigint, nb: bigint, names: unknown, nm: unknown, acc: unknown, fl: bigint): unknown {
  if ((b >= nb)) {
    return cons(reverse(acc), fl);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const r = xaAirWproofInstSitesFl(insts, 0n, al_len(insts), b, names, nm, acc, fl);
    const a1 = head(r);
    const f1 = tail(r);
    const term = xaAirBlkTerm(blk);
    const top = (
      (term === null)
        ? ""
        : (() => {
          const o = xaAirTermOp(term);
          if (stringp(o)) {
            return o;
          } else {
            return al_str(o);
          }
        })()
    );
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    const cn = ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) ? xaAirVCalleeName(targs) : null);
    const hit = (
      stringp(cn)
        ? (al_truthy(xaSbHasP(cn, names)) ? al_eq(xaAirVOpTag(head(targs)), sym("imm-sym")) : null)
        : null
    );
    const f2 = ((al_truthy(hit) && ((f1 & 4n) === 0n) && (!((nm.get(cn) ?? null) === null))) ? (f1 | 4n) : f1);
    return xaAirWproofBlkSitesFl(blocks, al_wrap((b + 1n)), nb, names, nm, (al_truthy(hit) ? cons([b, -1n, cn, tail(targs)], a1) : a1), f2);
  }
}

/** Attach nil facts to every site in `ss` when the caller has neither W1/W2 length sources nor any shape-needing callee. */
// local
function xaAirWproofNilSites(ss: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return reverse(acc);
  } else {
    const s = head(ss);
    return xaAirWproofNilSites(tail(ss), cons([al_vec_ref(s, 0n), al_vec_ref(s, 1n), al_vec_ref(s, 2n), al_vec_ref(s, 3n), null], acc));
  }
}

/**
 * Sites of one function with their W1/W2 facts: `(vec b i callee args facts)`; `nm` maps a callee to the `shape`
 * facts its struct guards need (xa-air-wproof-shape-needs).
 */
export function xaAirWproofFnSites(fn: unknown, names: unknown, nm: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const sr = xaAirWproofBlkSitesFl(blocks, 0n, al_len(blocks), names, nm, null, 0n);
  const ss = head(sr);
  const fl = tail(sr);
  if ((ss === null)) {
    return null;
  } else if ((fl === 0n)) {
    return xaAirWproofNilSites(ss, null);
  } else {
    const hasEq = al_bool((!((fl & 1n) === 0n)));
    const hasLen = al_bool((!((fl & 3n) === 0n)));
    const hasSh = al_bool((!((fl & 4n) === 0n)));
    const fi = xaAirWproofHInfoOpts(fn, hasEq, hasSh);
    const ins = (al_truthy(hasEq) ? xaAirWproofRelsWalk(fi, al_vec_ref(fi, 6n), null, new Map()) : new Map());
    return xaAirWproofSitesFactsFl(fi, ss, ins, nm, hasLen, null);
  }
}

/**
 * Attach the W1/W2 facts of each site of `ss`, skipping length solving when `has-len` is nil and skipping `shape-raw`
 * when the callee declares no struct shape needs in `nm`.
 */
// local
function xaAirWproofSitesFactsFl(fi: unknown, ss: unknown, ins: unknown, nm: unknown, hasLen: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return reverse(acc);
  } else {
    const s = head(ss);
    const cneeds = (nm.get(al_vec_ref(s, 2n)) ?? null);
    const fs = (al_truthy(hasLen) ? xaAirWproofSiteFactsOpt(fi, al_vec_ref(s, 0n), al_vec_ref(s, 1n), al_vec_ref(s, 3n), ins, null, al_bool((!(cneeds === null)))) : ((cneeds === null) ? null : xaAirWproofShapeRaw(
      fi,
      xaAirWproofArgRoots(al_vec_ref(s, 3n), al_vec_ref(fi, 3n), null),
      null,
      al_vec_ref(s, 0n),
      al_vec_ref(s, 1n),
      0n,
      null
    )));
    return xaAirWproofSitesFactsFl(fi, tail(ss), ins, nm, hasLen, cons(
      [
        al_vec_ref(s, 0n),
        al_vec_ref(s, 1n),
        al_vec_ref(s, 2n),
        al_vec_ref(s, 3n),
        ((cneeds === null) ? fs : xaAirWproofFactsUnion(fs, xaAirWproofShapeUp(cneeds, fs, null)))
      ],
      acc
    ));
  }
}

/**
 * Candidate entry facts per callee: the intersection of the facts of every site that witnesses at least one, over
 * the site lists `sl` (`(caller . sites)`), into `em` (callee -> facts).
 */
export function xaAirWproofEntryFacts(sl: unknown, em: unknown): unknown {
  if ((sl === null)) {
    return em;
  } else {
    return xaAirWproofEntryFacts(tail(sl), xaAirWproofEntrySites(tail(head(sl)), em));
  }
}

/** Fold the sites `ss` of one caller into the candidate entry-fact map `em`. */
export function xaAirWproofEntrySites(ss: unknown, em: unknown): unknown {
  if ((ss === null)) {
    return em;
  } else {
    const s = head(ss);
    const f = al_vec_ref(s, 2n);
    const fs = xaAirWproofCooked(al_vec_ref(s, 4n), null);
    const cur = (em.get(f) ?? null);
    return xaAirWproofEntrySites(tail(ss), ((fs === null) ? em : ((cur === null) ? mapPut(em, f, cons(sym("set"), fs)) : mapPut(em, f, cons(sym("set"), xaAirWproofFactsAnd(tail(cur), fs, null))))));
  }
}

/**
 * True when argument `j` of every edge into block 0 (the loop back edges of a self-tail-recursive body) is the
 * block-0 parameter `pn` itself, so an entry fact on it holds on every iteration.
 */
export function xaAirWproofBackIdP(blocks: unknown, b: unknown, nb: unknown, bname: unknown, j: unknown, pn: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const term = xaAirBlkTerm(al_vec_ref(blocks, b));
    const eds = ((term === null) ? null : xaAirWproofEdgesTo(xaAirTermArgs(term), bname, null));
    if (al_truthy(xaAirWproofArgsIdP(eds, j, pn))) {
      return xaAirWproofBackIdP(blocks, al_wrap((b + 1n)), nb, bname, j, pn);
    } else {
      return null;
    }
  }
}

/** Argument lists of the `blk-ref` operands of `ops` (switch arms included) that target the block named `bname`. */
export function xaAirWproofEdgesTo(ops: unknown, bname: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return acc;
  } else {
    const o = head(ops);
    if ((al_eq(xaAirVOpTag(o), sym("blk-ref")) && al_equal(nth(1n, o), bname))) {
      return xaAirWproofEdgesTo(tail(ops), bname, cons(nth(2n, o), acc));
    } else if ((pairp(o) && al_eq(head(o), sym("sw-arm")))) {
      return xaAirWproofEdgesTo(cons(nth(2n, o), tail(ops)), bname, acc);
    } else {
      return xaAirWproofEdgesTo(tail(ops), bname, acc);
    }
  }
}

/** True when argument `j` of every argument list of `eds` is the variable `pn`. */
export function xaAirWproofArgsIdP(eds: unknown, j: unknown, pn: unknown): unknown {
  if ((eds === null)) {
    return true;
  } else if (((j < xaListLen(head(eds))) &&
    al_eq(xaAirVOpTag(nth(j, head(eds))), sym("var")) &&
    al_equal(xaAirVOpArg1(nth(j, head(eds))), pn))) {
    return xaAirWproofArgsIdP(tail(eds), j, pn);
  } else {
    return null;
  }
}

/**
 * True when fact `(I . (K . terms))` (or a `shape` fact on `I`) fits callee `fn`: every named position is a `val`
 * entry parameter that each back edge into block 0 passes unchanged.
 */
export function xaAirWproofFactFitsP(f: unknown, fn: unknown): unknown {
  return xaAirWproofIdxsFitP((
    al_truthy(xaAirWproofShapeP(tail(f)))
      ? [head(f)]
      : cons(head(f), xaAirWproofTermIdxs(tail(tail(f)), null))
  ), fn);
}

/** Indices of canonical terms `ts`. */
export function xaAirWproofTermIdxs(ts: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return reverse(acc);
  } else {
    return xaAirWproofTermIdxs(tail(ts), cons(head(head(ts)), acc));
  }
}

/** True when every index of `js` names a `val` block-0 parameter of `fn` that block 0's back edges keep. */
export function xaAirWproofIdxsFitP(js: unknown, fn: unknown): unknown {
  if ((js === null)) {
    return true;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const b0 = al_vec_ref(blocks, 0n);
    const ps = xaAirBlkParams(b0);
    const j = head(js);
    const p = ((j < xaListLen(ps)) ? nth(j, ps) : null);
    return (
      (!(p === null))
        ? (
          (xaListLen(ps) === xaListLen(xaAirFnParams(fn)))
            ? (
              al_equal(al_str(xaAirVParamType(p)), "val")
                ? (
                  al_equal(xaAirVParamName(p), xaAirVParamName(nth(j, xaAirFnParams(fn))))
                    ? (
                      al_truthy(xaAirWproofBackIdP(blocks, 0n, al_len(blocks), xaAirBlkName(b0), j, xaAirVParamName(p)))
                        ? xaAirWproofIdxsFitP(tail(js), fn)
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

/** Facts of `fs` that fit callee `fn`. */
export function xaAirWproofFitFacts(fs: unknown, fn: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else if (al_truthy(xaAirWproofFactFitsP(head(fs), fn))) {
    return xaAirWproofFitFacts(tail(fs), fn, cons(head(fs), acc));
  } else {
    return xaAirWproofFitFacts(tail(fs), fn, acc);
  }
}

/**
 * Twin of AIR-H function `fn` with entry facts `efs`: `__air_u_<name>`, the same body, parameters and reps, no external
 * entry attributes, the `ipa-owner` of `<name>` (backtraces) and `(wproof-body twin (entry (I . canon) ...))`.
 */
export function xaAirWproofMkTwin(fn: unknown, efs: unknown): unknown {
  const attrs = xaAirIpaTwinAttrs(xaAirFnAttrs(fn));
  return xaAirMkFn(
    xaAirWproofTwinName(xaAirFnName(fn)),
    xaAirFnParams(fn),
    xaAirFnRets(fn),
    xaAirFnEffects(fn),
    xaAirFnCaps(fn),
    xaAirFnBlocks(fn),
    xaAirFnValtbl(fn),
    xaAirFnValord(fn),
    xaAirFnBlkidx(fn),
    cons(
      ["wproof-body", ["twin", cons("entry", efs)]],
      cons(["ipa-owner", xaAirIpaOriginName(fn)], attrs)
    )
  );
}

/** Entry facts `(I . canon)` of a twin function (its `wproof-body` attribute), nil for any other function. */
export function xaAirWproofTwinFacts(fn: unknown): unknown {
  const a = xaAirVGetAttr(xaAirFnAttrs(fn), "wproof-body");
  if ((pairp(a) && pairp(tail(a)) && al_equal(head(tail(a)), "twin") && pairp(tail(tail(a))))) {
    return tail(nth(1n, tail(a)));
  } else {
    return null;
  }
}

/** Total instruction count of a lowered function (the twin trial metric). */
export function xaAirWproofNinsts(fn: unknown): unknown {
  return xaAirWproofNinstsLoop(xaAirFnBlocks(fn), 0n, 0n);
}

/** Instruction count of blocks `b..`. */
export function xaAirWproofNinstsLoop(blocks: unknown, b: unknown, acc: unknown): unknown {
  if ((b >= al_len(blocks))) {
    return acc;
  } else {
    return xaAirWproofNinstsLoop(blocks, al_wrap((b + 1n)), al_wrap((acc + al_len(xaAirBlkInsts(al_vec_ref(blocks, b))))));
  }
}

/**
 * Table entry `(vec role fp facts sites owner)`: `role` 'twin, 'base or 'seen, `fp` the pinned AIR-H text (nil when
 * nothing relies on the body), `facts` a twin's entry facts, `sites` (`"b:i"` -> `(target wits)`), `owner` the twin
 * of a base or the base of a twin.
 */
export function xaAirWproofEntry(role: unknown, fn: unknown, facts: unknown, sites: unknown, owner: unknown): unknown {
  return [
    role,
    ((al_eq(role, sym("twin")) || pairp(sites) || stringp(owner)) ? xaAirPrintFn(fn) : null),
    facts,
    sites,
    owner
  ];
}

/**
 * True when the guard-free twin of callee `fn` (entry facts `efs`) lowers to fewer AIR-L instructions than `fn` (after
 * the AIR-L cleanup core when a `shape` fact folds guard branches, whose dead blocks only that cleanup removes).
 */
export function xaAirWproofTrialP(fn: unknown, efs: unknown, dk: unknown): unknown {
  const tw = xaAirWproofMkTwin(fn, efs);
  const tbl = xaSbPut(
    xaAirFnName(tw),
    xaAirWproofEntry(sym("twin"), tw, efs, null, xaAirFnName(fn)),
    xaSbPut(xaAirFnName(fn), xaAirWproofEntry(sym("seen"), fn, null, null, null), new Map())
  );
  const dk1 = xaSbPut(xaAirWproofTblKey(), tbl, dk);
  const sh = xaAirWproofAnyShapeP(efs);
  const l0 = xaAirH2lFnWithData(fn, dk1);
  const l1 = xaAirH2lFnWithData(tw, dk1);
  if (al_truthy(sh)) {
    return al_bool((xaAirWproofNinsts(xaAirOptLFnCore(l1)) < xaAirWproofNinsts(xaAirOptLFnCore(l0))));
  } else {
    return al_bool((xaAirWproofNinsts(l1) < xaAirWproofNinsts(l0)));
  }
}

/**
 * True for a twin candidate: an `-O2` (`loop-opt`) function with a loop header or a direct user call (a recursion),
 * the kernels whose repeated checks a certified entry fact can remove (straight-line leaves and `-O1` code keep a
 * single checked body).
 */
export function xaAirWproofLoopKernelP(fn: unknown): unknown {
  return (
    al_truthy(xaAirOptLicmTagP(xaAirFnAttrs(fn), "loop-opt"))
      ? xaAirWproofHasLoopP(xaAirFnBlocks(fn), 0n)
      : null
  );
}

/** True when a block of `blocks` from index `b` carries the `loop-header` attribute or a direct `call`. */
export function xaAirWproofHasLoopP(blocks: unknown, b: unknown): unknown {
  if ((b >= al_len(blocks))) {
    return null;
  } else if (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, b)), "loop-header"))) {
    return true;
  } else if (al_truthy(xaAirWproofHasCallP(xaAirBlkInsts(al_vec_ref(blocks, b)), 0n))) {
    return true;
  } else {
    return xaAirWproofHasLoopP(blocks, al_wrap((b + 1n)));
  }
}

/** True when an instruction of `insts` from index `i` is a direct `call`. */
export function xaAirWproofHasCallP(insts: unknown, i: unknown): unknown {
  if ((i >= al_len(insts))) {
    return null;
  } else if (al_equal(al_str(xaAirInstOp(al_vec_ref(insts, i))), "call")) {
    return true;
  } else {
    return xaAirWproofHasCallP(insts, al_wrap((i + 1n)));
  }
}

/**
 * Twins worth building: callee -> entry facts, for each loop-kernel candidate of `ks` whose fitting facts are
 * non-empty, whose twin name is free, and whose trial removes code.
 */
export function xaAirWproofPickTwins(ks: unknown, em: unknown, fm: unknown, dk: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const f = head(ks);
    const fn = (fm.get(f) ?? null);
    const efs = (
      ((fn === null) ||
        al_truthy(xaSbHasP(xaAirWproofTwinName(f), fm)) ||
        (!al_truthy(xaAirWproofLoopKernelP(fn))))
        ? null
        : xaAirWproofFitFacts(tail((em.get(f) ?? null)), fn, null)
    );
    return xaAirWproofPickTwins(tail(ks), em, fm, dk, ((pairp(efs) && al_truthy(xaAirWproofTrialP(fn, efs, dk))) ? mapPut(acc, f, efs) : acc));
  }
}

/**
 * W3 facts a twin body with entry facts `gefs` forwards at a site: for each entry fact of a caller parameter passed
 * unchanged at callee position `I`, the same relation with every caller peer mapped to the callee position that
 * receives it (`pos`), and a `shape` fact as it is; a fact whose peer reaches no position is not forwarded.
 */
export function xaAirWproofW3Facts(gefs: unknown, cps: unknown, roots: unknown, pos: unknown, acc: unknown): unknown {
  if ((gefs === null)) {
    return acc;
  } else {
    const gf = head(gefs);
    const pn = xaAirVParamName(nth(head(gf), cps));
    const i = (stringp(pn) ? xaSbGetVal(pn, pos) : null);
    const sh = xaAirWproofShapeP(tail(gf));
    const ren = (
      (numberp(i) && (!al_truthy(sh)))
        ? xaAirWproofPeerRen(tail(tail(gf)), cps, pos, new Map())
        : null
    );
    const cn = ((ren === null) ? null : xaAirWproofLinCanon(cons(head(tail(gf)), tail(tail(gf))), ren));
    const f = ((al_truthy(sh) && numberp(i)) ? cons(i, tail(gf)) : ((pairp(cn) && al_truthy(xaAirWproofTermIdxFreeP(tail(cn), i))) ? cons(i, cn) : null));
    return xaAirWproofW3Facts(tail(gefs), cps, roots, pos, (((f === null) || al_truthy(xaAirWproofFactMemP(f, acc))) ? acc : cons(f, acc)));
  }
}

/** Peer renaming (caller parameter index -> callee position) of canonical terms `ts`, nil when a peer is not passed. */
export function xaAirWproofPeerRen(ts: unknown, cps: unknown, pos: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return acc;
  } else {
    const pn = xaAirVParamName(nth(head(head(ts)), cps));
    const j = (stringp(pn) ? xaSbGetVal(pn, pos) : null);
    if (numberp(j)) {
      return xaAirWproofPeerRen(tail(ts), cps, pos, mapPut(acc, head(head(ts)), j));
    } else {
      return null;
    }
  }
}

/** True when no term of `ts` names position `i`. */
export function xaAirWproofTermIdxFreeP(ts: unknown, i: unknown): unknown {
  if ((ts === null)) {
    return true;
  } else if ((head(head(ts)) === i)) {
    return null;
  } else {
    return xaAirWproofTermIdxFreeP(tail(ts), i);
  }
}

/** Site key of block `b` and instruction index `i` (-1 for the terminator). */
export function xaAirWproofSiteKey(b: unknown, i: unknown): unknown {
  return (al_str(b) + (":" + al_str(i)));
}

/** True when `fs` already holds at least one raw `("shape" "*" ...)` site atom set. */
// local
function xaAirWproofHasRawShapeP(fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if ((al_truthy(xaAirWproofShapeP(tail(head(fs)))) && al_equal(nth(1n, tail(head(fs))), "*"))) {
    return true;
  } else {
    return xaAirWproofHasRawShapeP(tail(fs));
  }
}

/** True when any site in `ss` calls a callee present in twin map `tw`. */
// local
function xaAirWproofSitesHitTwP(ss: unknown, tw: unknown): unknown {
  if ((ss === null)) {
    return null;
  } else if (tw.has(al_vec_ref(head(ss), 2n))) {
    return true;
  } else {
    return xaAirWproofSitesHitTwP(tail(ss), tw);
  }
}

/**
 * Retargeted sites of one body: map `"b:i"` -> `(twin wits)` for each site of `ss` whose callee has a twin
 * (`tw`: callee -> entry facts) and whose witnessed facts (W1/W2, plus the W3 facts of a twin body with entry facts
 * `gefs` and parameters `cps`, only when the entry reaches the site kill-free in the twin's record `fi`) contain every entry fact of that
 * twin, a `shape` entry fact by containment of its atoms.
 */
export function xaAirWproofRetarget(ss: unknown, tw: unknown, gefs: unknown, cps: unknown, subst: unknown, fi: unknown, acc: unknown): unknown {
  return xaAirWproofRetargetFnOpt(ss, tw, gefs, cps, subst, fi, null, acc);
}

/** `xa-air-wproof-retarget` with lazy `shape-raw` fallback via `fn` if a W3 twin carries a shape fact for a non-`nm` callee. */
// local
function xaAirWproofRetargetFnOpt(ss: unknown, tw: unknown, gefs: unknown, cps: unknown, subst: unknown, fi: unknown, fn: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return acc;
  } else {
    const s = head(ss);
    const efs = (tw.get(al_vec_ref(s, 2n)) ?? null);
    if ((efs === null)) {
      return xaAirWproofRetargetFnOpt(tail(ss), tw, gefs, cps, subst, fi, fn, acc);
    } else {
      const roots = xaAirWproofArgRoots(al_vec_ref(s, 3n), subst, null);
      const w3 = (
        ((gefs === null) ||
          (!(al_truthy(xaAirWproofKfP(fi, new Map(), 0n, -1n, al_vec_ref(s, 0n), al_vec_ref(s, 1n))))))
          ? null
          : xaAirWproofW3Facts(gefs, cps, roots, xaAirWproofPosMap(roots, 0n, new Map()), null)
      );
      const sfs0 = al_vec_ref(s, 4n);
      const sfs = (
        ((!(fn === null)) &&
          al_truthy(xaAirWproofAnyShapeP(efs)) &&
          (!al_truthy(xaAirWproofHasRawShapeP(sfs0))))
          ? xaAirWproofShapeRaw(
            ((fi === null) ? xaAirWproofHInfo(fn) : fi),
            roots,
            null,
            al_vec_ref(s, 0n),
            al_vec_ref(s, 1n),
            0n,
            sfs0
          )
          : sfs0
      );
      const sfs1 = (
        ((gefs === null) && al_truthy(xaAirWproofAnyShapeP(efs)))
          ? xaAirWproofFactsUnion(sfs, xaAirWproofShapeUp(efs, sfs, null))
          : sfs
      );
      const have0 = xaAirWproofFactsUnion(sfs1, w3);
      const have = xaAirWproofFactsUnion(have0, xaAirWproofShapeUp(efs, have0, null));
      return xaAirWproofRetargetFnOpt(tail(ss), tw, gefs, cps, subst, fi, fn, (
        al_truthy(xaAirWproofFactsSubP(efs, have))
          ? mapPut(acc, xaAirWproofSiteKey(al_vec_ref(s, 0n), al_vec_ref(s, 1n)), [xaAirWproofTwinName(al_vec_ref(s, 2n)), xaAirWproofWits(efs, sfs1, null)])
          : acc
      ));
    }
  }
}

/** Witness entries `(I KIND FACT)` of entry facts `efs` (`w12` when a constructor or guard proved it, else `w3`). */
export function xaAirWproofWits(efs: unknown, w12: unknown, acc: unknown): unknown {
  if ((efs === null)) {
    return reverse(acc);
  } else {
    return xaAirWproofWits(tail(efs), w12, cons(
      [head(head(efs)), (al_truthy(xaAirWproofFactMemP(head(efs), w12)) ? "w12" : "w3"), tail(head(efs))],
      acc
    ));
  }
}

/**
 * Retarget maps of every body: base `f` -> map, and twin `__air_u_f` -> map for the twins in `tw`, skipping callers with
 * no call targeting `tw`.
 */
export function xaAirWproofAllSites(sl: unknown, fm: unknown, tw: unknown, acc: unknown): unknown {
  if ((sl === null)) {
    return acc;
  } else {
    const f = head(head(sl));
    const ss = tail(head(sl));
    if ((!(al_truthy(xaAirWproofSitesHitTwP(ss, tw))))) {
      return xaAirWproofAllSites(tail(sl), fm, tw, acc);
    } else {
      const fn = (fm.get(f) ?? null);
      const subst = xaAirWproofSubstOf(fn);
      const gefs = (tw.get(f) ?? null);
      const bm = xaAirWproofRetargetFnOpt(ss, tw, null, null, subst, null, fn, new Map());
      const a1 = ((al_len(bm) > 0n) ? mapPut(acc, f, bm) : acc);
      return xaAirWproofAllSites(tail(sl), fm, tw, (
        (gefs === null)
          ? a1
          : (() => {
            const tm = xaAirWproofRetargetFnOpt(ss, tw, gefs, xaAirFnParams(fn), subst, xaAirWproofHInfo(fn), fn, new Map());
            if ((al_len(tm) > 0n)) {
              return mapPut(a1, xaAirWproofTwinName(f), tm);
            } else {
              return a1;
            }
          })()
      ));
    }
  }
}

/**
 * Refine/check substitution of AIR-H or AIR-L function `fn`, extended with its copy parameters
 * (xa-air-wproof-param-alias).
 */
export function xaAirWproofSubstOf(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const s0 = xaAirWproofScanSubstBlks(blocks, 0n, nb, new Map());
  return xaAirWproofParamAlias(blocks, 1n, nb, xaAirWproofLEdges(blocks, 0n, nb, new Map()), s0);
}

/**
 * `subst` extended, for blocks `b..nb-1` in order, with every parameter that each incoming edge binds to one same
 * root (edges passing the parameter itself, the back edges of a loop that keeps it, are ignored): such a parameter
 * always holds that root's value (a `body_0` copy of an entry parameter, say).
 */
export function xaAirWproofParamAlias(blocks: unknown, b: unknown, nb: unknown, eds: unknown, subst: unknown): unknown {
  if ((b >= nb)) {
    return subst;
  } else {
    const blk = al_vec_ref(blocks, b);
    const es = xaSbGetVal(xaAirBlkName(blk), eds);
    return xaAirWproofParamAlias(blocks, al_wrap((b + 1n)), nb, eds, ((es === null) ? subst : xaAirWproofAliasPs(xaAirBlkParams(blk), 0n, es, subst)));
  }
}

/** Alias the parameters `ps` (position `j` on) whose incoming arguments over edges `es` resolve to one root. */
export function xaAirWproofAliasPs(ps: unknown, j: unknown, es: unknown, subst: unknown): unknown {
  if ((ps === null)) {
    return subst;
  } else {
    const pn = xaAirVParamName(head(ps));
    const r = (stringp(pn) ? xaAirWproofAliasRoot(es, j, pn, subst, null) : null);
    return xaAirWproofAliasPs(tail(ps), al_wrap((j + 1n)), es, (stringp(r) ? xaSbPut(pn, r, subst) : subst));
  }
}

/** The one root argument `j` of every edge of `es` resolves to (ignoring edges that pass `pn` itself), else nil. */
export function xaAirWproofAliasRoot(es: unknown, j: unknown, pn: unknown, subst: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return acc;
  } else {
    const args = tail(head(es));
    const a = ((j < xaListLen(args)) ? nth(j, args) : null);
    const r = (al_eq(xaAirVOpTag(a), sym("var")) ? xaAirH2lResolveVar(xaAirVOpArg1(a), subst, 0n) : null);
    if ((!stringp(r))) {
      return null;
    } else if (al_equal(r, pn)) {
      return xaAirWproofAliasRoot(tail(es), j, pn, subst, acc);
    } else if (((acc === null) || al_equal(r, acc))) {
      return xaAirWproofAliasRoot(tail(es), j, pn, subst, r);
    } else {
      return null;
    }
  }
}

/** Twins (callee names) that retargeted sites of the bodies `ks` (`sm`: body -> retarget map) enter, added to `acc`. */
export function xaAirWproofTargets(ks: unknown, sm: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const m = (sm.get(head(ks)) ?? null);
    return xaAirWproofTargets(tail(ks), sm, ((m === null) ? acc : xaAirWproofMapTargets(mapKeys(m), m, acc)));
  }
}

/** Twin targets of the retarget map `m` (keys `ks`), added to `acc`. */
export function xaAirWproofMapTargets(ks: unknown, m: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaAirWproofMapTargets(tail(ks), m, mapPut(acc, head((m.get(head(ks)) ?? null)), true));
  }
}

/** Least set of live twins: those a checked body enters, then those a live twin's body enters, until stable. */
export function xaAirWproofLive(baseKs: unknown, sm: unknown, live: unknown): unknown {
  const nl = xaAirWproofTargets(xaAirWproofLiveBodies(mapKeys(live), null), sm, xaAirWproofTargets(baseKs, sm, new Map()));
  if ((al_len(nl) === al_len(live))) {
    return live;
  } else {
    return xaAirWproofLive(baseKs, sm, nl);
  }
}

/** Twin names of `ks` as body keys. */
export function xaAirWproofLiveBodies(ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaAirWproofLiveBodies(tail(ks), cons(head(ks), acc));
  }
}

/** Output function list (the live twins after every original function) and certificate table over `fns`. */
export function xaAirWproofAssemble(fns: unknown, tw: unknown, sm: unknown, live: unknown, accf: unknown, tbl: unknown): unknown {
  if ((fns === null)) {
    return cons(xaAppendFast(reverse(accf), xaAirWproofTwinsOf(reverse(accf), tw, live, null)), tbl);
  } else {
    const fn = head(fns);
    const f = xaAirFnName(fn);
    const tn = xaAirWproofTwinName(f);
    const hasTw = xaSbHasP(tn, live);
    const bs = (sm.get(f) ?? null);
    const role = ((al_truthy(hasTw) || ((!(bs === null)) && (al_len(bs) > 0n))) ? sym("base") : sym("seen"));
    const t1 = xaSbPut(
      f,
      xaAirWproofEntry(role, fn, null, (((!(bs === null)) && (al_len(bs) > 0n)) ? bs : null), (al_truthy(hasTw) ? tn : null)),
      tbl
    );
    if ((!al_truthy(hasTw))) {
      return xaAirWproofAssemble(tail(fns), tw, sm, live, cons(fn, accf), t1);
    } else {
      const twn = xaAirWproofMkTwin(fn, (tw.get(f) ?? null));
      const ts = (sm.get(tn) ?? null);
      return xaAirWproofAssemble(tail(fns), tw, sm, live, cons(fn, accf), xaSbPut(
        tn,
        xaAirWproofEntry(sym("twin"), twn, (tw.get(f) ?? null), (((!(ts === null)) && (al_len(ts) > 0n)) ? ts : null), f),
        t1
      ));
    }
  }
}

/**
 * Candidate entry facts (callee -> `('set . facts)`) of callees without a twin, from the sites of the caller bodies
 * in `sl` that have a twin in `tw` (facts witnessed there by W1/W2 or forwarded by W3).
 */
export function xaAirWproofW3Cands(sl: unknown, fm: unknown, tw: unknown, em: unknown, nm: unknown): unknown {
  if ((sl === null)) {
    return em;
  } else {
    const g = head(head(sl));
    const gefs = (tw.get(g) ?? null);
    const fn = (fm.get(g) ?? null);
    return xaAirWproofW3Cands(tail(sl), fm, tw, (
      (gefs === null)
        ? em
        : xaAirWproofW3CandSites(tail(head(sl)), tw, gefs, xaAirFnParams(fn), xaAirWproofHInfo(fn), em, nm)
    ), nm);
  }
}

/**
 * Fold the sites `ss` of one twin body (entry facts `gefs`, parameters `cps`, analysis record `fi`) into the W3
 * candidate map `em`; W3 counts only at a site the entry reaches kill-free, and `shape` facts are matched against the
 * callee's needs (`nm`).
 */
export function xaAirWproofW3CandSites(ss: unknown, tw: unknown, gefs: unknown, cps: unknown, fi: unknown, em: unknown, nm: unknown): unknown {
  if ((ss === null)) {
    return em;
  } else {
    const s = head(ss);
    const f = al_vec_ref(s, 2n);
    const roots = xaAirWproofArgRoots(al_vec_ref(s, 3n), al_vec_ref(fi, 3n), null);
    const w3 = (
      al_truthy(xaAirWproofKfP(fi, new Map(), 0n, -1n, al_vec_ref(s, 0n), al_vec_ref(s, 1n)))
        ? xaAirWproofW3Facts(gefs, cps, roots, xaAirWproofPosMap(roots, 0n, new Map()), null)
        : null
    );
    const h0 = xaAirWproofFactsUnion(al_vec_ref(s, 4n), w3);
    const have = (
      ((tw.get(f) ?? null) === null)
        ? xaAirWproofCooked(xaAirWproofFactsUnion(h0, xaAirWproofShapeUp((nm.get(f) ?? null), h0, null)), null)
        : null
    );
    const cur = (em.get(f) ?? null);
    return xaAirWproofW3CandSites(tail(ss), tw, gefs, cps, fi, ((have === null) ? em : ((cur === null) ? mapPut(em, f, cons(sym("set"), have)) : mapPut(em, f, cons(sym("set"), xaAirWproofFactsAnd(tail(cur), have, null))))), nm);
  }
}

/**
 * Live twins of the bases among `fns`, in module order (appended after every original function, so lifted-lambda
 * numbering and `-g` names of the original functions do not move).
 */
export function xaAirWproofTwinsOf(fns: unknown, tw: unknown, live: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else if (al_truthy(xaSbHasP(xaAirWproofTwinName(xaAirFnName(head(fns))), live))) {
    return xaAirWproofTwinsOf(tail(fns), tw, live, cons(xaAirWproofMkTwin(head(fns), (tw.get(xaAirFnName(head(fns))) ?? null)), acc));
  } else {
    return xaAirWproofTwinsOf(tail(fns), tw, live, acc);
  }
}

/**
 * Site lists `(caller . sites-with-facts)` of every function of `fns` (module function names `names`, callee `shape`
 * needs `nm`).
 */
export function xaAirWproofSiteLists(fns: unknown, names: unknown, nm: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirWproofSiteLists(tail(fns), names, nm, cons(cons(xaAirFnName(head(fns)), xaAirWproofFnSites(head(fns), names, nm)), acc));
  }
}

/** Mark an optimized AIR-H function final (`h-final`), so the per-function pipeline lowers exactly the certified text. */
export function xaAirWproofMarkFinal(fn: unknown): unknown {
  if (al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "h-final"))) {
    return fn;
  } else {
    return xaAirMkFn(
      xaAirFnName(fn),
      xaAirFnParams(fn),
      xaAirFnRets(fn),
      xaAirFnEffects(fn),
      xaAirFnCaps(fn),
      xaAirFnBlocks(fn),
      xaAirFnValtbl(fn),
      xaAirFnValord(fn),
      xaAirFnBlkidx(fn),
      cons("h-final", xaAirFnAttrs(fn))
    );
  }
}

/** Optimize and finalize the functions of one task `(fns . data-kinds)` in order. */
export function xaAirWproofFinalChunk(task: unknown): unknown {
  return xaAirWproofFinalLoop(head(task), tail(task), null);
}

/** Final AIR-H of each function of `fns` (`xa-air-opt-h-fn-dk`, then `h-final`), in order. */
export function xaAirWproofFinalLoop(fns: unknown, dk: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirWproofFinalLoop(tail(fns), dk, cons(xaAirWproofMarkFinal(xaAirOptHFnDk(head(fns), dk)), acc));
  }
}

/**
 * W3 rounds starting from Stage-A `sl-w` and `tw0`, computing site lists only for twins not already in `sl-w`.
 * When `k` hits 0, still populate `sl` for any twins newly picked in the final round so their call sites retarget.
 */
// local
function xaAirWproofW3RoundsInc(sl: unknown, slM: unknown, fm: unknown, dk: unknown, tw: unknown, k: unknown, nm: unknown): unknown {
  const sl1 = xaAirWproofSlAddTwins(mapKeys(tw), fm, nm, slM, sl);
  if ((k <= 0n)) {
    return cons(tw, sl1);
  } else {
    const slM1 = xaAirWproofSlKeys(sl1, new Map());
    const em = xaAirWproofW3Cands(sl1, fm, tw, new Map(), nm);
    const ntw = ((al_len(em) === 0n) ? tw : xaAirWproofPickTwins(mapKeys(em), em, fm, dk, tw));
    if ((al_len(ntw) === al_len(tw))) {
      return cons(tw, sl1);
    } else {
      return xaAirWproofW3RoundsInc(sl1, slM1, fm, dk, ntw, al_wrap((k - 1n)), nm);
    }
  }
}

/**
 * Two-stage lazy certifier: finalizes only potential witness callers and struct-guard functions first, then only
 * candidate loop-kernel callees in `em`, reusing Stage-A `nm`, `sl-w`, and `tw0` if any twin survives trial.
 */
// local
function xaAirWproofCertifyCore(fns: unknown, dataKinds: unknown, keepFin: unknown): unknown {
  const fm0 = xaAirWproofFnMapU(fns, new Map());
  const sfsM = xaAirWproofStructSet(fns, new Map());
  const hasSt = al_bool((al_len(sfsM) > 0n));
  const sp = xaAirWproofStageASplit(fns, fm0, sfsM, hasSt, null, null, null);
  const stg = nth(0n, sp);
  const wcs = nth(1n, sp);
  const sfs = nth(2n, sp);
  if ((wcs === null)) {
    return cons(fns, dataKinds);
  } else {
    const finM0 = xaAirWproofFinalHMap(stg, dataKinds, new Map());
    const nm = (
      (sfs === null)
        ? new Map()
        : xaAirWproofNeedsMap(xaAirWproofLookupFns(sfs, finM0, null), new Map())
    );
    const slW = xaAirWproofSiteLists(xaAirWproofLookupFns(wcs, finM0, null), fm0, nm, null);
    const em = xaAirWproofEntryFacts(slW, new Map());
    if ((al_len(em) === 0n)) {
      return cons((al_truthy(keepFin) ? xaAirWproofMergeFinal(fns, finM0, null) : fns), dataKinds);
    } else {
      const eks = xaAirWproofFreeKeys(mapKeys(em), fm0, null);
      const pc = xaAirWproofPickCands(eks, fm0, finM0, null);
      const finM1 = ((pc === null) ? finM0 : xaAirWproofFinalHMap(pc, dataKinds, finM0));
      const tw0 = xaAirWproofPickTwins(eks, em, finM1, dataKinds, new Map());
      if ((al_len(tw0) === 0n)) {
        return cons((al_truthy(keepFin) ? xaAirWproofMergeFinal(fns, finM1, null) : fns), dataKinds);
      } else {
        const rest = xaAirWproofUnfinalized(fns, finM1, null);
        const finM2 = ((rest === null) ? finM1 : xaAirWproofFinalHMap(rest, dataKinds, finM1));
        const fns1 = xaAirWproofMergeFinal(fns, finM2, null);
        const wr = xaAirWproofW3RoundsInc(slW, xaAirWproofSlKeys(slW, new Map()), finM2, dataKinds, tw0, 4n, nm);
        const tw = head(wr);
        const sl = xaAirWproofSlAddExtraShape(fns1, finM2, nm, tw, sfsM, tail(wr));
        const sm = xaAirWproofAllSites(sl, finM2, tw, new Map());
        const live = xaAirWproofLive(mapKeys(finM2), sm, new Map());
        if ((al_len(live) === 0n)) {
          return cons((al_truthy(keepFin) ? fns1 : fns), dataKinds);
        } else {
          const r = xaAirWproofAssemble(fns1, tw, sm, live, null, new Map());
          return cons(head(r), xaSbPut(xaAirWproofTblKey(), tail(r), dataKinds));
        }
      }
    }
  }
}

/**
 * Module-wide certifier on final AIR-H, run before any chunk split, slice split or LPT partition: `(fns . data-kinds)`
 * with the live twins inserted and the certificate table under the reserved data-kinds key. A module without a
 * certifiable site, or whose analysis keeps no twin, comes back unchanged (byte identity).
 */
export function xaAirWproofCertifyFns(fns: unknown, dataKinds: unknown): unknown {
  return xaAirWproofCertifyCore(fns, dataKinds, null);
}

/**
 * Optimizing-pipeline certifier: identical to xa-air-wproof-certify-fns, except when no twin survives it retains any
 * already-finalized `h-final` functions so the caller skips re-running `xa-air-opt-h-fn-dk` on them.
 */
export function xaAirWproofCertifyFnsOpt(fns: unknown, dataKinds: unknown): unknown {
  return xaAirWproofCertifyCore(fns, dataKinds, true);
}

/** True for a W13-C claim fact the gate strips from parameters (`len-lin`, `shape`, the internal `cert` wrapper). */
export function xaAirWproofClaimP(f: unknown): unknown {
  return (
    pairp(f)
      ? (() => {
        const h = al_str(head(f));
        return (al_equal(h, "len-lin") || (al_equal(h, "shape") || al_equal(h, "cert")));
      })()
      : null
  );
}

/** True when some parameter of `ps` carries a claim fact. */
export function xaAirWproofParamsClaimP(ps: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if (al_truthy(xaAirWproofFactsClaimP(xaAirVParamFacts(head(ps))))) {
    return true;
  } else {
    return xaAirWproofParamsClaimP(tail(ps));
  }
}

/** True when the fact list `fs` holds a claim fact. */
export function xaAirWproofFactsClaimP(fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if (al_truthy(xaAirWproofClaimP(head(fs)))) {
    return true;
  } else {
    return xaAirWproofFactsClaimP(tail(fs));
  }
}

/** Fact list `fs` without claim facts. */
export function xaAirWproofStripFacts(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else if (al_truthy(xaAirWproofClaimP(head(fs)))) {
    return xaAirWproofStripFacts(tail(fs), acc);
  } else {
    return xaAirWproofStripFacts(tail(fs), cons(head(fs), acc));
  }
}

/**
 * Parameters `ps` (index `i` on) without claim facts, each `(I . canon)` of `efs` at its index added as a
 * `("cert" FACT)` wrapper named through the parameter list `all`.
 */
export function xaAirWproofReparam(ps: unknown, i: unknown, efs: unknown, all: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const fs0 = xaAirWproofStripFacts(xaAirVParamFacts(p), null);
    const fs = xaAirWproofCertFacts(efs, i, all, fs0);
    return xaAirWproofReparam(tail(ps), al_wrap((i + 1n)), efs, all, cons(((fs === null) ? [nth(0n, p), nth(1n, p)] : [nth(0n, p), nth(1n, p), fs]), acc));
  }
}

/** Fact list `fs` plus the `cert` wrapper of every entry fact of `efs` on parameter index `i`. */
export function xaAirWproofCertFacts(efs: unknown, i: unknown, all: unknown, fs: unknown): unknown {
  if ((efs === null)) {
    return fs;
  } else if ((head(head(efs)) === i)) {
    return xaAirWproofCertFacts(tail(efs), i, all, xaAppendFast(fs, [["cert", xaAirWproofNamedFact(tail(head(efs)), all)]]));
  } else {
    return xaAirWproofCertFacts(tail(efs), i, all, fs);
  }
}

/** Attribute list `attrs` without the internal `h-final` marker. */
export function xaAirWproofDropFinal(attrs: unknown, acc: unknown): unknown {
  if ((attrs === null)) {
    return reverse(acc);
  } else if (al_equal(al_str(head(attrs)), "h-final")) {
    return xaAirWproofDropFinal(tail(attrs), acc);
  } else {
    return xaAirWproofDropFinal(tail(attrs), cons(head(attrs), acc));
  }
}

/**
 * `fn` with parameter claims removed (and `efs` seeded as `cert` facts on the function and block-0 parameters) and
 * without `h-final`; `fn` itself when nothing changes.
 */
export function xaAirWproofReshape(fn: unknown, efs: unknown): unknown {
  const attrs = xaAirFnAttrs(fn);
  const hf = xaAirVHasAttrP(attrs, "h-final");
  const blocks = xaAirFnBlocks(fn);
  const b0 = ((al_len(blocks) > 0n) ? al_vec_ref(blocks, 0n) : null);
  const cp = (
    pairp(efs)
      ? true
      : al_or(
        xaAirWproofParamsClaimP(xaAirFnParams(fn)),
        () => ((!(b0 === null)) ? xaAirWproofParamsClaimP(xaAirBlkParams(b0)) : null)
      )
  );
  if ((!(al_truthy(hf) || al_truthy(cp)))) {
    return fn;
  } else {
    const ps = xaAirFnParams(fn);
    const nps = (al_truthy(cp) ? xaAirWproofReparam(ps, 0n, efs, ps, null) : ps);
    const nb0 = (
      ((!al_truthy(cp)) || (b0 === null))
        ? b0
        : xaAirMkBlk(
          xaAirBlkId(b0),
          xaAirBlkName(b0),
          xaAirWproofReparam(xaAirBlkParams(b0), 0n, efs, ps, null),
          xaAirBlkInsts(b0),
          xaAirBlkTerm(b0),
          xaAirBlkAttrs(b0)
        )
    );
    const nblocks = (al_eq(nb0, b0) ? blocks : xaAirWproofVecWith(blocks, 0n, nb0));
    return xaAirMkFn(
      xaAirFnName(fn),
      nps,
      xaAirFnRets(fn),
      xaAirFnEffects(fn),
      xaAirFnCaps(fn),
      nblocks,
      xaAirFnValtbl(fn),
      xaAirFnValord(fn),
      xaAirFnBlkidx(fn),
      xaAirWproofDropFinal(attrs, null)
    );
  }
}

/**
 * Parameters `ps` without W13-C claim facts (C-F2: no `cert`, `len-lin` or `shape` fact reaches AIR-L); `ps` itself
 * when none carries one.
 */
export function xaAirWproofStripPs(ps: unknown): unknown {
  if (al_truthy(xaAirWproofParamsClaimP(ps))) {
    return xaAirWproofReparam(ps, 0n, null, ps, null);
  } else {
    return ps;
  }
}

/**
 * Raw H2L blocks `(name params insts term attrs)` with claim facts (C-F2) stripped from their parameters and from
 * their instructions' facts.
 */
export function xaAirWproofStripRaw(blks: unknown): unknown {
  if (al_truthy(xaAirWproofRawClaimP(blks))) {
    return xaAirWproofStripRawLoop(blks, null);
  } else {
    return blks;
  }
}

/** True when a raw block of `blks` has a parameter or an instruction with a claim fact. */
export function xaAirWproofRawClaimP(blks: unknown): unknown {
  if ((blks === null)) {
    return null;
  } else if ((al_truthy(xaAirWproofParamsClaimP(nth(1n, head(blks)))) ||
    al_truthy(xaAirWproofInstsClaimP(nth(2n, head(blks)))))) {
    return true;
  } else {
    return xaAirWproofRawClaimP(tail(blks));
  }
}

/** True when an instruction of the list `xs` carries a claim fact. */
export function xaAirWproofInstsClaimP(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xaAirWproofFactsClaimP(xaAirInstFacts(head(xs))))) {
    return true;
  } else {
    return xaAirWproofInstsClaimP(tail(xs));
  }
}

/** Instruction list `xs` with claim facts removed from every instruction. */
export function xaAirWproofStripInsts(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    const x = head(xs);
    return xaAirWproofStripInsts(tail(xs), cons(
      (
        al_truthy(xaAirWproofFactsClaimP(xaAirInstFacts(x)))
          ? xaAirMkInst(
            xaAirInstDsts(x),
            xaAirInstOp(x),
            xaAirInstArgs(x),
            xaAirWproofStripFacts(xaAirInstFacts(x), null),
            xaAirInstSrc(x),
            xaAirInstAttrs(x)
          )
          : x
      ),
      acc
    ));
  }
}

/** Strip loop of xa-air-wproof-strip-raw. */
export function xaAirWproofStripRawLoop(blks: unknown, acc: unknown): unknown {
  if ((blks === null)) {
    return reverse(acc);
  } else {
    const b = head(blks);
    return xaAirWproofStripRawLoop(tail(blks), cons(
      [
        nth(0n, b),
        xaAirWproofStripPs(nth(1n, b)),
        (
          al_truthy(xaAirWproofInstsClaimP(nth(2n, b)))
            ? xaAirWproofStripInsts(nth(2n, b), null)
            : nth(2n, b)
        ),
        nth(3n, b),
        nth(4n, b)
      ],
      acc
    ));
  }
}

/** Copy of vector `v` with slot `i` replaced by `x`. */
export function xaAirWproofVecWith(v: unknown, i: unknown, x: unknown): unknown {
  return xaAirListToVec(xaAirWproofVecWithLoop(v, al_wrap((al_len(v) - 1n)), i, x, null));
}

/** Slots `0..k` of `v` as a list, slot `i` replaced by `x`. */
export function xaAirWproofVecWithLoop(v: unknown, k: unknown, i: unknown, x: unknown, acc: unknown): unknown {
  if ((k < 0n)) {
    return acc;
  } else {
    return xaAirWproofVecWithLoop(v, al_wrap((k - 1n)), i, x, cons(((k === i) ? x : al_vec_ref(v, k)), acc));
  }
}

/** True when a call or tailcall of `fn` names a twin of `tbl` or, with `bases`, a function the table gave a twin. */
export function xaAirWproofRefsCertP(fn: unknown, tbl: unknown, bases: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  return xaAirWproofRefsBlks(blocks, 0n, al_len(blocks), tbl, bases);
}

/** Scan of blocks `b..nb-1` for `xa-air-wproof-refs-cert-p`. */
export function xaAirWproofRefsBlks(blocks: unknown, b: unknown, nb: unknown, tbl: unknown, bases: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const insts = xaAirBlkInsts(blk);
    return al_or(
      (
        (!(term === null))
          ? xaAirWproofCertCalleeP(xaAirVCalleeName(xaAirTermArgs(term)), tbl, bases)
          : null
      ),
      () => al_or(
        xaAirWproofRefsInsts(insts, 0n, al_len(insts), tbl, bases),
        () => xaAirWproofRefsBlks(blocks, al_wrap((b + 1n)), nb, tbl, bases)
      )
    );
  }
}

/** Scan of instructions `i..n-1` for `xa-air-wproof-refs-cert-p`. */
export function xaAirWproofRefsInsts(insts: unknown, i: unknown, n: unknown, tbl: unknown, bases: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const isv = vecp(ins);
    const o0 = (al_truthy(isv) ? al_vec_ref(ins, 2n) : xaAirInstOp(ins));
    const o = (stringp(o0) ? o0 : al_str(o0));
    if (((al_equal(o, "call") || al_equal(o, "call.u")) &&
      al_truthy(xaAirWproofCertCalleeP(xaAirVCalleeName((al_truthy(isv) ? al_vec_ref(ins, 3n) : xaAirInstArgs(ins))), tbl, bases)))) {
      return true;
    } else {
      return xaAirWproofRefsInsts(insts, al_wrap((i + 1n)), n, tbl, bases);
    }
  }
}

/**
 * True when callee name `cn` is a twin of the table `tbl` or, with `bases`, a base the table gave a twin. A user
 * function whose name merely looks like a worker (`__air_u_x`) is an ordinary table entry and neither.
 */
export function xaAirWproofCertCalleeP(cn: unknown, tbl: unknown, bases: unknown): unknown {
  if (((!stringp(cn)) ||
    ((bases === null) &&
      (!((al_len(cn) >= 8n) && (al_at(cn, 0n) === 95n) && al_truthy(stringEqAt(cn, 0n, "__air_u_"))))))) {
    return null;
  } else {
    const e = xaSbGetVal(cn, tbl);
    return (
      (!(e === null))
        ? (
          al_eq(al_vec_ref(e, 0n), sym("twin"))
            ? true
            : (
              al_truthy(bases)
                ? (al_eq(al_vec_ref(e, 0n), sym("base")) && stringp(al_vec_ref(e, 4n)))
                : null
            )
        )
        : null
    );
  }
}

/**
 * First step of the H2L funnel (xa-air-h2l-fn-with-data): with no certificate table every claim is inert and no site
 * is retargeted; with an entry whose pinned text differs from `fn`, or with no entry while `fn` calls a certified
 * function or a twin (or a body certified with no retargeted site now names a twin), compilation stops (`wproof: <fn>
 * changed after certification`); otherwise a twin gets its entry facts as `cert` facts and its certified struct
 * guards folded (xa-air-l-worker-drop-guards), and every certified site of `fn` is retargeted with its clause.
 */
export function xaAirWproofGate(fn: unknown, dataMap: unknown): unknown {
  const tbl = xaAirWproofTbl(dataMap);
  if ((tbl === null)) {
    return xaAirWproofReshape(fn, null);
  } else {
    const nm = xaAirFnName(fn);
    const e = xaSbGetVal(nm, tbl);
    if ((((e === null) && al_truthy(xaAirWproofRefsCertP(fn, tbl, true))) ||
      ((!(e === null)) &&
        stringp(al_vec_ref(e, 1n)) &&
        (!(al_equal(al_vec_ref(e, 1n), xaAirPrintFn(fn))))) ||
      ((!(e === null)) &&
        al_eq(al_vec_ref(e, 0n), sym("seen")) &&
        al_truthy(xaAirWproofRefsCertP(fn, tbl, null))))) {
      throw new Error(("wproof: " + (nm + " changed after certification")));
    } else if ((e === null)) {
      return xaAirWproofReshape(fn, null);
    } else {
      const twP = al_eq(al_vec_ref(e, 0n), sym("twin"));
      const f0 = xaAirWproofReshape(fn, (al_truthy(twP) ? al_vec_ref(e, 2n) : null));
      const f1 = (al_truthy(twP) ? xaAirLWorkerDropGuards(f0) : f0);
      if ((al_vec_ref(e, 3n) === null)) {
        return f1;
      } else {
        return xaAirWproofRetargetFn(f1, al_vec_ref(e, 3n));
      }
    }
  }
}

/**
 * `fn` with every site of the retarget map `sm` calling its twin and carrying the `(wproof ID (ops ...) (wit ...))`
 * clause (an in-memory `wproof` attribute; no parser accepts it), and the function attribute `(wproof-calls T ...)`
 * naming those twins, so AIR-L revalidation knows which callees are workers.
 */
export function xaAirWproofRetargetFn(fn: unknown, sm: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  return xaAirMkFn(
    xaAirFnName(fn),
    xaAirFnParams(fn),
    xaAirFnRets(fn),
    xaAirFnEffects(fn),
    xaAirFnCaps(fn),
    xaAirListToVec(xaAirWproofRtBlks(blocks, 0n, al_len(blocks), xaAirFnName(fn), sm, null)),
    xaAirFnValtbl(fn),
    xaAirFnValord(fn),
    xaAirFnBlkidx(fn),
    cons(
      cons("wproof-calls", mapKeys(xaAirWproofMapTargets(mapKeys(sm), sm, new Map()))),
      xaAirFnAttrs(fn)
    )
  );
}

/** Retargeted copies of blocks `b..nb-1`. */
export function xaAirWproofRtBlks(blocks: unknown, b: unknown, nb: unknown, fname: unknown, sm: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return reverse(acc);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const te = ((term === null) ? null : (sm.get(xaAirWproofSiteKey(b, -1n)) ?? null));
    const nterm = (
      (te === null)
        ? term
        : xaAirMkTerm(
          xaAirTermOp(term),
          xaAirWproofRtArgs(xaAirTermArgs(term), te),
          xaAirTermSrc(term),
          xaAppendFast(
            xaAirTermAttrs(term),
            [xaAirWproofClause(fname, xaAirWproofSiteKey(b, -1n), xaAirTermArgs(term), te)]
          )
        )
    );
    return xaAirWproofRtBlks(blocks, al_wrap((b + 1n)), nb, fname, sm, cons(
      xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        xaAirListToVec(xaAirWproofRtInsts(insts, 0n, al_len(insts), b, fname, sm, null)),
        nterm,
        xaAirBlkAttrs(blk)
      ),
      acc
    ));
  }
}

/** Retargeted copies of instructions `i..n-1` of block `b`. */
export function xaAirWproofRtInsts(insts: unknown, i: unknown, n: unknown, b: unknown, fname: unknown, sm: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const ins = al_vec_ref(insts, i);
    const k = xaAirWproofSiteKey(b, i);
    const se = (sm.get(k) ?? null);
    return xaAirWproofRtInsts(insts, al_wrap((i + 1n)), n, b, fname, sm, cons(
      (
        (se === null)
          ? ins
          : xaAirMkInst(
            xaAirInstDsts(ins),
            xaAirInstOp(ins),
            xaAirWproofRtArgs(xaAirInstArgs(ins), se),
            xaAirInstFacts(ins),
            xaAirInstSrc(ins),
            xaAppendFast(xaAirInstAttrs(ins), [xaAirWproofClause(fname, k, xaAirInstArgs(ins), se)])
          )
      ),
      acc
    ));
  }
}

/** Call operands `args` with the callee replaced by the twin of site entry `se`. */
export function xaAirWproofRtArgs(args: unknown, se: unknown): unknown {
  return cons([xaAirVOpTag(head(args)), head(se)], tail(args));
}

/** The `("wproof" (ID ("ops" V ...) ("wit" (I KIND FACT) ...)))` attribute of a retargeted site. */
export function xaAirWproofClause(fname: unknown, key: unknown, args: unknown, se: unknown): unknown {
  return [
    "wproof",
    [(fname + ("@" + key)), cons("ops", xaAirWproofOpNames(tail(args), null)), cons("wit", nth(1n, se))]
  ];
}

/** SSA names of the `var` operands of `args` (nil for any other operand). */
export function xaAirWproofOpNames(args: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    return xaAirWproofOpNames(tail(args), cons((al_eq(xaAirVOpTag(head(args)), sym("var")) ? xaAirVOpArg1(head(args)) : null), acc));
  }
}

/** `(C name)` peer terms of a named `len-lin` fact as a Pillar C term list over parameter names, starting from `ts`. */
export function xaAirWproofSeedTerms(xs: unknown, ts: unknown): unknown {
  if (al_eq(ts, sym("bad"))) {
    return sym("bad");
  } else if ((xs === null)) {
    return ts;
  } else if ((!(pairp(head(xs)) && numberp(nth(0n, head(xs))) && stringp(nth(1n, head(xs)))))) {
    return sym("bad");
  } else {
    return xaAirWproofSeedTerms(tail(xs), xaAirLinAddTerm(nth(1n, head(xs)), (0n - nth(0n, head(xs))), ts, null));
  }
}

/**
 * H2L consumer of a certified entry fact (`(cert FACT)` on parameter `pn`): seeds the H2L-local Pillar C bound state
 * exactly as a true `h.num.eq` guard does (both differences through xa-air-lin-record-ge), and an exact length for a
 * peer-free fact; anything else leaves `ml` unchanged.
 */
export function xaAirWproofSeedCert(pn: unknown, f: unknown, ml: unknown): unknown {
  if ((!(pairp(f) &&
    al_equal(head(f), "len-lin") &&
    pairp(tail(f)) &&
    numberp(nth(1n, f)) &&
    stringp(pn)))) {
    return ml;
  } else {
    const k = nth(1n, f);
    const ts = xaAirWproofSeedTerms(tail(tail(f)), [cons(pn, 1n)]);
    const d1 = (al_eq(ts, sym("bad")) ? null : cons((0n - k), ts));
    const d2 = ((d1 === null) ? null : xaAirLinSub(cons(0n, null), d1, 0n));
    const ml1 = ((d2 === null) ? ml : xaAirLinRecordGe(d2, xaAirLinRecordGe(d1, ml)));
    if (((tail(tail(f)) === null) && (k >= 0n) && al_truthy(xaAirLinOkP(k)))) {
      return xaAirH2lVsSetExact(pn, "gen", k, xaAirH2lVsRaise(pn, k, ml1));
    } else {
      return ml1;
    }
  }
}

/** Value paired with `k` in the association list `al`, else nil. */
export function xaAirWproofAssoc(k: unknown, al: unknown): unknown {
  if ((al === null)) {
    return null;
  } else if (al_equal(head(head(al)), k)) {
    return tail(head(al));
  } else {
    return xaAirWproofAssoc(k, tail(al));
  }
}

/** Record `len(p) >= len(q) + c` (`c >= 1`) under ` lin+:q` for the offset-aware bound of xa-air-wproof-lin-add-off. */
export function xaAirWproofLinPutOff(p: unknown, q: unknown, c: unknown, ml: unknown): unknown {
  if (((p === null) || (q === null) || al_equal(p, q) || (!al_truthy(xaAirLinOkP(c))) || (c < 1n))) {
    return ml;
  } else {
    const k = (" lin+:" + q);
    const cur = xaSbGetVal(k, ml);
    const old = xaAirWproofAssoc(p, cur);
    if (((numberp(old) && (old >= c)) || (xaListLen(cur) >= 16n))) {
      return ml;
    } else {
      return xaSbPut(k, cons(cons(p, c), cur), ml);
    }
  }
}

/**
 * Offset-aware bound of `d = x + k` (`1 <= k <= 1024`, either operand order): for every `s` with `x < len(s)` and
 * every recorded `len(p) >= len(s) + c` with `c >= k`, record `d < len(p)`; the sum neither wraps nor goes negative.
 */
export function xaAirWproofLinAddOff(op: unknown, ins: unknown, subst: unknown, valtbl: unknown, blocks: unknown, ml: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const dsts = xaAirInstDsts(ins);
  if ((!((al_equal(op, "h.fx.add") || al_equal(op, "h.add")) &&
    (xaListLen(args) === 2n) &&
    pairp(dsts) &&
    (tail(dsts) === null)))) {
    return ml;
  } else {
    const kb = xaAirH2lBceConst(nth(1n, args), valtbl, blocks);
    const k = ((kb === null) ? xaAirH2lBceConst(nth(0n, args), valtbl, blocks) : kb);
    const x = ((kb === null) ? nth(1n, args) : nth(0n, args));
    const xr = xaAirH2lVsRoot(x, subst);
    const bs = ((xr === null) ? null : xaSbGetVal(("B|" + xr), ml));
    if (((k === null) ||
      (k < 1n) ||
      (k > 1024n) ||
      (bs === null) ||
      (xaSbGetVal(("Z|" + head(head(dsts))), ml) === null))) {
      return ml;
    } else {
      return xaAirWproofOffUb(head(head(dsts)), k, bs, ml);
    }
  }
}

/** Record `d < len(p)` for each `len(p) >= len(s) + c` (`c >= k`) of every `s` of `bs`. */
export function xaAirWproofOffUb(d: unknown, k: unknown, bs: unknown, ml: unknown): unknown {
  if ((bs === null)) {
    return ml;
  } else {
    return xaAirWproofOffUb(d, k, tail(bs), xaAirWproofOffUbOne(d, k, xaSbGetVal((" lin+:" + head(bs)), ml), ml));
  }
}

/** Record `d < len(p)` for each `(p . c)` of `ents` with `c >= k`. */
export function xaAirWproofOffUbOne(d: unknown, k: unknown, ents: unknown, ml: unknown): unknown {
  if ((ents === null)) {
    return ml;
  } else if ((tail(head(ents)) >= k)) {
    return xaAirWproofOffUbOne(d, k, tail(ents), xaAirH2lBceAddUb(d, head(head(ents)), ml));
  } else {
    return xaAirWproofOffUbOne(d, k, tail(ents), ml);
  }
}

/** Vector-family header subtags (plain vector and the packed families), whose count word sits at +3. */
export function xaAirWproofVecSubtagP(k: unknown): unknown {
  return (
    numberp(k) &&
    (
      al_bool((k === 104n)) ||
      (
        al_bool((k === 56n)) ||
        (
          al_bool((k === 88n)) ||
          (al_bool((k === 136n)) || (al_bool((k === 184n)) || al_bool((k === 248n))))
        )
      )
    )
  );
}

/** Block-parameter definitions (name -> `(block . position)`) of blocks `b..nb-1` using in-place `!map`. */
/** @unique acc: !map, -> !map */
export function xaAirWproofLPdefs(blocks: unknown, b: unknown, nb: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((b >= nb)) {
    return acc;
  } else {
    return xaAirWproofLPdefs(blocks, al_wrap((b + 1n)), nb, xaAirWproofLPdefPs(xaAirBlkParams(al_vec_ref(blocks, b)), b, 0n, acc));
  }
}

/** Definitions of the parameters `ps` (position `j` on) of block `b`. */
/** @unique acc: !map, -> !map */
export function xaAirWproofLPdefPs(ps: unknown, b: unknown, j: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((ps === null)) {
    return acc;
  } else {
    return xaAirWproofLPdefPs(tail(ps), b, al_wrap((j + 1n)), mapPut(acc, xaAirVParamName(head(ps)), cons(b, j)));
  }
}

/** Incoming edges (block name -> list of `(pred . args)`) of blocks `b..nb-1` using in-place `!map`. */
/** @unique acc: !map, -> !map */
export function xaAirWproofLEdges(blocks: unknown, b: unknown, nb: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((b >= nb)) {
    return acc;
  } else {
    const term = xaAirBlkTerm(al_vec_ref(blocks, b));
    return xaAirWproofLEdges(blocks, al_wrap((b + 1n)), nb, ((term === null) ? acc : xaAirWproofLEdgeOps(xaAirTermArgs(term), b, acc)));
  }
}

/** Record the `blk-ref` operands of `ops` (switch arms included) as incoming edges from block `b`. */
/** @unique acc: !map, -> !map */
export function xaAirWproofLEdgeOps(ops: unknown, b: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((ops === null)) {
    return acc;
  } else {
    const o = head(ops);
    if (al_eq(xaAirVOpTag(o), sym("blk-ref"))) {
      const k = nth(1n, o);
      return xaAirWproofLEdgeOps(tail(ops), b, mapPut(acc, k, cons(cons(b, nth(2n, o)), (acc.get(k) ?? null))));
    } else if ((pairp(o) && al_eq(head(o), sym("sw-arm")))) {
      return xaAirWproofLEdgeOps(cons(nth(2n, o), tail(ops)), b, acc);
    } else {
      return xaAirWproofLEdgeOps(tail(ops), b, acc);
    }
  }
}

/** AIR-L analysis record: as xa-air-wproof-h-info, with slot 4 holding `(pdefs . edges)` instead of a length map. */
export function xaAirWproofLInfo(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const cr = xaAirOptBlksPri(blocks, xaAirFnBlkidx(fn));
  const preds = nth(0n, cr);
  const rpo = nth(1n, cr);
  const sm = xaAirWproofSuccsV(preds, 0n, nb, xaAirMkVecFill(nb, null));
  const dagRnv = (
    (nb <= xaAirOptDenseCap())
      ? (() => {
        const rnv = xaAirOptRpoRank(rpo, nb);
        if (al_truthy(xaAirWproofDagP(sm, rnv, 0n, nb))) {
          return rnv;
        } else {
          return null;
        }
      })()
      : null
  );
  return [
    fn,
    blocks,
    xaAirFnValtbl(fn),
    xaAirWproofSubstOf(fn),
    cons(xaAirWproofLPdefs(blocks, 0n, nb, new Map()), xaAirWproofLEdges(blocks, 0n, nb, new Map())),
    preds,
    rpo,
    nth(2n, cr),
    -1n,
    new Map(),
    sm,
    dagRnv
  ];
}

/** Copy of AIR-L analysis record `fi` whose context block (slot 8, where a value word is used) is `b`. */
export function xaAirWproofFiAt(fi: unknown, b: unknown): unknown {
  return [
    al_vec_ref(fi, 0n),
    al_vec_ref(fi, 1n),
    al_vec_ref(fi, 2n),
    al_vec_ref(fi, 3n),
    al_vec_ref(fi, 4n),
    al_vec_ref(fi, 5n),
    al_vec_ref(fi, 6n),
    al_vec_ref(fi, 7n),
    b,
    al_vec_ref(fi, 9n),
    ((al_len(fi) > 10n) ? al_vec_ref(fi, 10n) : null),
    ((al_len(fi) > 11n) ? al_vec_ref(fi, 11n) : null)
  ];
}

/** Copy of AIR-L analysis record `fi` with the worker set (slot 9) `ws`. */
export function xaAirWproofFiWs(fi: unknown, ws: unknown): unknown {
  return [
    al_vec_ref(fi, 0n),
    al_vec_ref(fi, 1n),
    al_vec_ref(fi, 2n),
    al_vec_ref(fi, 3n),
    al_vec_ref(fi, 4n),
    al_vec_ref(fi, 5n),
    al_vec_ref(fi, 6n),
    al_vec_ref(fi, 7n),
    al_vec_ref(fi, 8n),
    ws,
    ((al_len(fi) > 10n) ? al_vec_ref(fi, 10n) : null),
    ((al_len(fi) > 11n) ? al_vec_ref(fi, 11n) : null)
  ];
}

/**
 * True when the value `v` is a fixnum on entry to block `b`: some block on its dominator chain is entered only
 * through the true edge of `l.eq (l.and W 7) 0` where `W` is `v`'s value word (or an `l.or` of it with another word).
 */
export function xaAirWproofLTag0P(fi: unknown, v: unknown, b: unknown, steps: unknown): unknown {
  if (((!numberp(b)) || (b < 0n) || (steps <= 0n))) {
    return null;
  } else {
    const ps = ((al_vec_ref(fi, 5n)).get(b) ?? null);
    if ((pairp(ps) && (tail(ps) === null) && al_truthy(xaAirWproofLTag0EdgeP(fi, head(ps), b, v)))) {
      return true;
    } else if ((b === 0n)) {
      return null;
    } else {
      const d = ((al_vec_ref(fi, 7n)).get(b) ?? null);
      if (((d === null) || (d === b))) {
        return null;
      } else {
        return xaAirWproofLTag0P(fi, v, d, al_wrap((steps - 1n)));
      }
    }
  }
}

/** True when the edge `p -> b` is the true edge of a fixnum tag test of `v`'s value word. */
export function xaAirWproofLTag0EdgeP(fi: unknown, p: unknown, b: unknown, v: unknown): unknown {
  const term = xaAirBlkTerm(al_vec_ref(al_vec_ref(fi, 1n), p));
  const targs = ((term === null) ? null : xaAirTermArgs(term));
  const tr = (
    ((!(term === null)) && al_equal(al_str(xaAirTermOp(term)), "br"))
      ? xaAirWproofEdgeTruth(targs, xaAirBlkName(al_vec_ref(al_vec_ref(fi, 1n), b)))
      : null
  );
  const c = (al_eq(tr, true) ? xaAirWproofLDef(fi, nth(0n, targs)) : null);
  const ca = ((c === null) ? null : xaAirInstArgs(c));
  const a = (
    ((!(c === null)) &&
      al_equal(al_str(xaAirInstOp(c)), "l.eq") &&
      (xaListLen(ca) === 2n) &&
      al_truthy(xaAirWproofImmP(nth(1n, ca), 0n)))
      ? xaAirWproofLDef(fi, nth(0n, ca))
      : null
  );
  const w = (
    ((!(a === null)) &&
      al_equal(al_str(xaAirInstOp(a)), "l.and") &&
      al_truthy(xaAirWproofImmP(nth(1n, xaAirInstArgs(a)), 7n)))
      ? xaAirWproofLDef(fi, nth(0n, xaAirInstArgs(a)))
      : null
  );
  const vr = xaAirH2lVsRoot(v, al_vec_ref(fi, 3n));
  if ((w === null)) {
    return null;
  } else if (al_equal(al_str(xaAirInstOp(w)), "l.val.bits")) {
    return al_equal(xaAirH2lVsRoot(head(xaAirInstArgs(w)), al_vec_ref(fi, 3n)), vr);
  } else if (al_equal(al_str(xaAirInstOp(w)), "l.or")) {
    return xaAirWproofLBitsOfP(fi, xaAirInstArgs(w), vr);
  } else {
    return null;
  }
}

/** True when one of the operands `ops` is the value word of root `vr`. */
export function xaAirWproofLBitsOfP(fi: unknown, ops: unknown, vr: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else if (al_truthy((() => {
    const d = xaAirWproofLDef(fi, head(ops));
    return (
      al_bool((!(d === null))) &&
      (
        al_equal(al_str(xaAirInstOp(d)), "l.val.bits") &&
        al_equal(xaAirH2lVsRoot(head(xaAirInstArgs(d)), al_vec_ref(fi, 3n)), vr)
      )
    );
  })())) {
    return true;
  } else {
    return xaAirWproofLBitsOfP(fi, tail(ops), vr);
  }
}

/** Defining instruction of the root of AIR-L operand `op`, or nil (parameters, immediates). */
export function xaAirWproofLDef(fi: unknown, op: unknown): unknown {
  const r = xaAirH2lVsRoot(op, al_vec_ref(fi, 3n));
  if ((r === null)) {
    return null;
  } else {
    return xaAirH2lVsDefInst(r, al_vec_ref(fi, 2n), al_vec_ref(fi, 1n));
  }
}

/** Call target of `call.rt` instruction `ins`, else nil. */
export function xaAirWproofRtName(ins: unknown): unknown {
  const args = ((ins === null) ? null : xaAirInstArgs(ins));
  if (((!(ins === null)) &&
    al_equal(al_str(xaAirInstOp(ins)), "call.rt") &&
    pairp(args) &&
    al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))) {
    return al_str(xaAirVOpArg1(head(args)));
  } else {
    return null;
  }
}

/** True for an immediate operand `(i k)` with value `k`. */
export function xaAirWproofImmP(op: unknown, k: unknown): unknown {
  return (
    al_eq(xaAirVOpTag(op), sym("imm-i")) &&
    (numberp(xaAirVOpArg1(op)) && al_bool((xaAirVOpArg1(op) === k)))
  );
}

/** Index of the block that defines root `r` of an AIR-L value, else -1. */
export function xaAirWproofLDefBlk(fi: unknown, r: unknown): unknown {
  const ve = xaAirVValEntry(r, al_vec_ref(fi, 2n));
  const vb = (pairp(ve) ? nth(3n, ve) : null);
  if (numberp(vb)) {
    return vb;
  } else {
    return -1n;
  }
}

/**
 * True when the value `x` is proven a vector-family object on entry to block `b`: some block on its dominator chain
 * is entered only through the true edge of `l.eq (l.and (l.load X -5) 248) SUB` with a vector subtag `SUB`.
 */
export function xaAirWproofLVecP(fi: unknown, x: unknown, b: unknown, steps: unknown): unknown {
  if (((b < 0n) || (steps <= 0n))) {
    return null;
  } else {
    const ps = ((al_vec_ref(fi, 5n)).get(b) ?? null);
    const hit = (pairp(ps) ? ((tail(ps) === null) ? xaAirWproofLSubtagEdgeP(fi, head(ps), b, x) : null) : null);
    if (al_truthy(hit)) {
      return true;
    } else if ((b === 0n)) {
      return null;
    } else {
      const d = ((al_vec_ref(fi, 7n)).get(b) ?? null);
      if (((d === null) || (d === b))) {
        return null;
      } else {
        return xaAirWproofLVecP(fi, x, d, al_wrap((steps - 1n)));
      }
    }
  }
}

/**
 * True when root `x` carries a compiler-proven vector-family kind fact (a parameter or value fact H2L and the
 * closed-world analysis maintain; no AIR-L pass weakens it), so its count word at +3 is its length.
 */
export function xaAirWproofLVecKindP(fi: unknown, x: unknown): unknown {
  const fs = xaAirVValFacts(x, al_vec_ref(fi, 2n));
  return al_or(
    xaAirH2lBceMemFactP(["kind", "vec"], fs),
    () => al_or(
      xaAirH2lBceMemFactP(["kind", "f64-vec"], fs),
      () => al_or(
        xaAirH2lBceMemFactP(["kind", "i64-vec"], fs),
        () => al_or(
          xaAirH2lBceMemFactP(["kind", "f32-vec"], fs),
          () => al_or(
            xaAirH2lBceMemFactP(["kind", "i32-vec"], fs),
            () => xaAirH2lBceMemFactP(["kind", "u8-vec"], fs)
          )
        )
      )
    )
  );
}

/** True when the edge `p -> b` is the true edge of a vector subtag test of `x`. */
export function xaAirWproofLSubtagEdgeP(fi: unknown, p: unknown, b: unknown, x: unknown): unknown {
  const term = xaAirBlkTerm(al_vec_ref(al_vec_ref(fi, 1n), p));
  const targs = ((term === null) ? null : xaAirTermArgs(term));
  const tr = (
    ((!(term === null)) && al_equal(al_str(xaAirTermOp(term)), "br"))
      ? xaAirWproofEdgeTruth(targs, xaAirBlkName(al_vec_ref(al_vec_ref(fi, 1n), b)))
      : null
  );
  const c = (al_eq(tr, true) ? xaAirWproofLDef(fi, nth(0n, targs)) : null);
  const ca = ((c === null) ? null : xaAirInstArgs(c));
  const a = (
    ((!(c === null)) &&
      al_equal(al_str(xaAirInstOp(c)), "l.eq") &&
      (xaListLen(ca) === 2n) &&
      al_eq(xaAirVOpTag(nth(1n, ca)), sym("imm-i")) &&
      al_truthy(xaAirWproofVecSubtagP(xaAirVOpArg1(nth(1n, ca)))))
      ? xaAirWproofLDef(fi, nth(0n, ca))
      : null
  );
  const h = (
    ((!(a === null)) &&
      al_equal(al_str(xaAirInstOp(a)), "l.and") &&
      al_truthy(xaAirWproofImmP(nth(1n, xaAirInstArgs(a)), 248n)))
      ? xaAirWproofLDef(fi, nth(0n, xaAirInstArgs(a)))
      : null
  );
  return (
    (!(h === null))
      ? (
        al_equal(al_str(xaAirInstOp(h)), "l.load")
          ? (
            (xaListLen(xaAirInstArgs(h)) === 3n)
              ? (
                al_truthy(xaAirWproofImmP(nth(2n, xaAirInstArgs(h)), -5n))
                  ? al_equal(xaAirH2lVsRoot(nth(1n, xaAirInstArgs(h)), al_vec_ref(fi, 3n)), x)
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
 * True when AIR-L value operand `op` is a fixnum by construction: a length routine result, an integer constant, an
 * `l.fix.word`, a value H2L tagged `fix`, or a join parameter every incoming argument of which is one of those.
 */
export function xaAirWproofLFixP(fi: unknown, op: unknown): unknown {
  const ins = xaAirWproofLDef(fi, op);
  const r = xaAirH2lVsRoot(op, al_vec_ref(fi, 3n));
  if ((!(ins === null))) {
    return xaAirWproofLFixDefP(ins);
  } else {
    const pd = ((r === null) ? null : xaSbGetVal(r, head(al_vec_ref(fi, 4n))));
    const eds = (
      (pd === null)
        ? null
        : xaSbGetVal(xaAirBlkName(al_vec_ref(al_vec_ref(fi, 1n), head(pd))), tail(al_vec_ref(fi, 4n)))
    );
    return (pairp(eds) ? ((!(head(pd) === 0n)) ? xaAirWproofLFixEdsP(fi, eds, tail(pd)) : null) : null);
  }
}

/** True when argument `j` of every incoming edge of `eds` has a fixnum-producing definition. */
export function xaAirWproofLFixEdsP(fi: unknown, eds: unknown, j: unknown): unknown {
  if ((eds === null)) {
    return true;
  } else if (al_truthy((() => {
    const args = tail(head(eds));
    return (
      (j < xaListLen(args))
        ? (() => {
          const d = xaAirWproofLDef(fi, nth(j, args));
          return ((!(d === null)) ? xaAirWproofLFixDefP(d) : null);
        })()
        : null
    );
  })())) {
    return xaAirWproofLFixEdsP(fi, tail(eds), j);
  } else {
    return null;
  }
}

/** True when AIR-L instruction `ins` always defines a fixnum (see xa-air-wproof-l-fix-p). */
export function xaAirWproofLFixDefP(ins: unknown): unknown {
  const o = al_str(xaAirInstOp(ins));
  const cn = xaAirWproofRtName(ins);
  return (
    al_equal(o, "l.fix.word")
      ? true
      : (
        (al_equal(o, "h.const") && al_eq(xaAirVOpTag(head(xaAirInstArgs(ins))), sym("imm-i")))
          ? true
          : al_or(
            (stringp(cn) ? (al_equal(cn, "rt_b_len") ? true : xaAirH2lVsTlenRtP(cn)) : null),
            () => xaAirVHasFactP(xaAirInstFacts(ins), "fix")
          )
      )
  );
}

/**
 * True when block `b` (where the result of the checked `l.{add,sub,mul}.ovf` instruction `ovf` is used) is dominated
 * by that operation's no-overflow (false) flag edge: some block on `b`'s dominator chain is entered only through it.
 */
export function xaAirWproofLNoovfP(fi: unknown, ovf: unknown, b: unknown): unknown {
  const fl = nth(1n, xaAirInstDsts(ovf));
  return (pairp(fl) ? xaAirWproofLNoovfAt(fi, head(fl), b, 64n) : null);
}

/** Dominator walk of xa-air-wproof-l-noovf-p for flag name `flag` from block `b`. */
export function xaAirWproofLNoovfAt(fi: unknown, flag: unknown, b: unknown, steps: unknown): unknown {
  if (((!numberp(b)) || (b < 0n) || (steps <= 0n))) {
    return null;
  } else {
    const ps = ((al_vec_ref(fi, 5n)).get(b) ?? null);
    if ((pairp(ps) && (tail(ps) === null) && al_truthy(xaAirWproofLFalseEdgeP(fi, head(ps), b, flag)))) {
      return true;
    } else if ((b === 0n)) {
      return null;
    } else {
      const d = ((al_vec_ref(fi, 7n)).get(b) ?? null);
      if (((d === null) || (d === b))) {
        return null;
      } else {
        return xaAirWproofLNoovfAt(fi, flag, d, al_wrap((steps - 1n)));
      }
    }
  }
}

/** True when the edge `p -> b` is the false edge of a `br` on the variable `flag`. */
export function xaAirWproofLFalseEdgeP(fi: unknown, p: unknown, b: unknown, flag: unknown): unknown {
  const term = xaAirBlkTerm(al_vec_ref(al_vec_ref(fi, 1n), p));
  const targs = ((term === null) ? null : xaAirTermArgs(term));
  return (
    al_bool((!(term === null))) &&
    (
      al_equal(al_str(xaAirTermOp(term)), "br") &&
      (
        al_eq(xaAirWproofEdgeTruth(targs, xaAirBlkName(al_vec_ref(al_vec_ref(fi, 1n), b))), sym("f")) &&
        (al_eq(xaAirVOpTag(nth(0n, targs)), sym("var")) && al_equal(xaAirVOpArg1(nth(0n, targs)), flag))
      )
    )
  );
}

/** Linear sum `ea + s*eb` of two normal forms (`s` = 1 or -1), nil past the Pillar C bound. */
export function xaAirWproofNfAdd(ea: unknown, eb: unknown, s: unknown): unknown {
  if (((ea === null) || (eb === null))) {
    return null;
  } else if ((s === 1n)) {
    return xaAirLinSub(ea, xaAirLinSub(cons(0n, null), eb, 0n), 0n);
  } else {
    return xaAirLinSub(ea, eb, 0n);
  }
}

/** Normal form `k * e`, nil past the bound. */
export function xaAirWproofNfScale(e: unknown, k: unknown, acc: unknown): unknown {
  if ((e === null)) {
    return null;
  } else {
    return xaAirWproofNfScaleTs(tail(e), k, (k * head(e)), null);
  }
}

/** Scale loop of xa-air-wproof-nf-scale over terms `ts`. */
export function xaAirWproofNfScaleTs(ts: unknown, k: unknown, c0: unknown, acc: unknown): unknown {
  if ((!al_truthy(xaAirLinOkP(c0)))) {
    return null;
  } else if ((ts === null)) {
    return cons(c0, reverse(acc));
  } else if ((!(al_truthy(xaAirLinOkP((k * tail(head(ts)))))))) {
    return null;
  } else {
    return xaAirWproofNfScaleTs(tail(ts), k, c0, cons(cons(head(head(ts)), (k * tail(head(ts)))), acc));
  }
}

/**
 * Exact normal form of the AIR-L `val` operand `op` (a fixnum value over length roots), or nil; `fuel` bounds the
 * definition chain (joins evaluate every incoming argument and must agree).
 */
export function xaAirWproofLEval(fi: unknown, op: unknown, fuel: unknown): unknown {
  const r = xaAirH2lVsRoot(op, al_vec_ref(fi, 3n));
  const ins = (
    ((r === null) || (fuel <= 0n))
      ? null
      : xaAirH2lVsDefInst(r, al_vec_ref(fi, 2n), al_vec_ref(fi, 1n))
  );
  const o = ((ins === null) ? "" : al_str(xaAirInstOp(ins)));
  const args = ((ins === null) ? null : xaAirInstArgs(ins));
  const cn = xaAirWproofRtName(ins);
  if (((r === null) || (fuel <= 0n))) {
    return null;
  } else if ((ins === null)) {
    return xaAirWproofLEvalParam(fi, r, fuel);
  } else if ((al_equal(o, "h.const") &&
    al_eq(xaAirVOpTag(head(args)), sym("imm-i")) &&
    al_truthy(xaAirLinOkP(xaAirVOpArg1(head(args)))))) {
    return cons(xaAirVOpArg1(head(args)), null);
  } else if ((stringp(cn) &&
    (al_equal(cn, "rt_b_len") || al_truthy(xaAirH2lVsTlenRtP(cn))) &&
    (xaListLen(args) === 2n))) {
    const x = xaAirH2lVsRoot(nth(1n, args), al_vec_ref(fi, 3n));
    if ((x === null)) {
      return null;
    } else {
      return cons(0n, [cons(x, 1n)]);
    }
  } else if ((stringp(cn) &&
    (xaListLen(args) === 3n) &&
    (al_equal(cn, "rt_add2") || al_equal(cn, "rt_b_add")))) {
    return xaAirWproofNfAdd(xaAirWproofLEv(fi, nth(1n, args), fuel), xaAirWproofLEv(fi, nth(2n, args), fuel), 1n);
  } else if ((stringp(cn) &&
    (xaListLen(args) === 3n) &&
    (al_equal(cn, "rt_sub2") || al_equal(cn, "rt_b_sub")))) {
    return xaAirWproofNfAdd(xaAirWproofLEv(fi, nth(1n, args), fuel), xaAirWproofLEv(fi, nth(2n, args), fuel), -1n);
  } else if ((stringp(cn) &&
    (xaListLen(args) === 3n) &&
    (al_equal(cn, "rt_mul2") || al_equal(cn, "rt_b_mul")))) {
    return xaAirWproofLEvalMul(fi, nth(1n, args), nth(2n, args), fuel);
  } else if ((al_equal(o, "h.refine") && pairp(args))) {
    return xaAirWproofLEv(fi, head(args), fuel);
  } else if (al_equal(o, "l.fix.word")) {
    const e = xaAirWproofLIeval(xaAirWproofFiAt(fi, xaAirWproofLDefBlk(fi, r)), head(args), al_wrap((fuel - 1n)));
    if ((pairp(e) && (head(e) === 8n))) {
      return tail(e);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Sub-evaluation step of xa-air-wproof-l-eval with one unit of fuel spent (keeps the walk tail-call shaped). */
export function xaAirWproofLEv(fi: unknown, op: unknown, fuel: unknown): unknown {
  return xaAirWproofLEval(fi, op, al_wrap((fuel - 1n)));
}

/** Sub-evaluation step of xa-air-wproof-l-ieval with one unit of fuel spent. */
export function xaAirWproofLIev(fi: unknown, op: unknown, fuel: unknown): unknown {
  return xaAirWproofLIeval(fi, op, al_wrap((fuel - 1n)));
}

/** Normal form of a multiplication by an integer constant (either operand order), or nil. */
export function xaAirWproofLEvalMul(fi: unknown, a: unknown, b: unknown, fuel: unknown): unknown {
  const ea = xaAirWproofLEval(fi, a, al_wrap((fuel - 1n)));
  const eb = xaAirWproofLEval(fi, b, al_wrap((fuel - 1n)));
  if (((ea === null) || (eb === null))) {
    return null;
  } else if ((tail(ea) === null)) {
    return xaAirWproofNfScale(eb, head(ea), null);
  } else if ((tail(eb) === null)) {
    return xaAirWproofNfScale(ea, head(eb), null);
  } else {
    return null;
  }
}

/** Normal form of block parameter `r`: every incoming edge's argument at its position evaluates to one equal form. */
export function xaAirWproofLEvalParam(fi: unknown, r: unknown, fuel: unknown): unknown {
  const pd = xaSbGetVal(r, head(al_vec_ref(fi, 4n)));
  const eds = (
    (pd === null)
      ? null
      : xaSbGetVal(xaAirBlkName(al_vec_ref(al_vec_ref(fi, 1n), head(pd))), tail(al_vec_ref(fi, 4n)))
  );
  if (((eds === null) || (head(pd) === 0n))) {
    return null;
  } else {
    return xaAirWproofLEvalEds(fi, eds, tail(pd), fuel, null, true);
  }
}

/** Common normal form of argument `j` over incoming edges `eds`, or nil when one differs or does not evaluate. */
export function xaAirWproofLEvalEds(fi: unknown, eds: unknown, j: unknown, fuel: unknown, acc: unknown, first: unknown): unknown {
  if ((eds === null)) {
    return acc;
  } else {
    const args = tail(head(eds));
    const e = ((j < xaListLen(args)) ? xaAirWproofLEval(fi, nth(j, args), al_wrap((fuel - 1n))) : null);
    if ((e === null)) {
      return null;
    } else if ((al_truthy(first) || al_equal(e, acc))) {
      return xaAirWproofLEvalEds(fi, tail(eds), j, fuel, e, null);
    } else if (al_truthy((() => {
      const d = xaAirLinSub(e, acc, 0n);
      return (pairp(d) && (al_bool((head(d) === 0n)) && al_bool((tail(d) === null))));
    })())) {
      return xaAirWproofLEvalEds(fi, tail(eds), j, fuel, acc, null);
    } else {
      return null;
    }
  }
}

/**
 * `(scale . form)` of the raw AIR-L `i64` operand `op`, whose value is `scale * form` (scale 8 for fixnum value words,
 * 1 for raw counts), or nil. A checked `*.ovf` result counts only where its no-overflow edge dominates the context
 * block (slot 8), and `l.shl 3` only over a small form that cannot wrap.
 */
export function xaAirWproofLIeval(fi: unknown, op: unknown, fuel: unknown): unknown {
  const ins = ((fuel <= 0n) ? null : xaAirWproofLDef(fi, op));
  const o = ((ins === null) ? "" : al_str(xaAirInstOp(ins)));
  const args = ((ins === null) ? null : xaAirInstArgs(ins));
  if ((ins === null)) {
    return null;
  } else if (((al_equal(o, "l.add.ovf") || al_equal(o, "l.sub.ovf") || al_equal(o, "l.mul.ovf")) &&
    (!(al_truthy(xaAirWproofLNoovfP(fi, ins, al_vec_ref(fi, 8n))))))) {
    return null;
  } else if (al_equal(o, "l.val.bits")) {
    if ((al_truthy(xaAirWproofLFixP(fi, head(args))) ||
      al_truthy(xaAirWproofLTag0P(fi, head(args), al_vec_ref(fi, 8n), 64n)))) {
      const e = xaAirWproofLEval(fi, head(args), al_wrap((fuel - 1n)));
      if ((e === null)) {
        return null;
      } else {
        return cons(8n, e);
      }
    } else {
      return null;
    }
  } else if ((al_equal(o, "l.load") &&
    (xaListLen(args) === 3n) &&
    al_truthy(xaAirWproofImmP(nth(2n, args), 3n)))) {
    const x = xaAirH2lVsRoot(nth(1n, args), al_vec_ref(fi, 3n));
    if (((!(x === null)) &&
      (al_truthy(xaAirWproofLVecKindP(fi, x)) ||
        al_truthy(xaAirWproofLVecP(fi, x, xaAirWproofLDefBlk(fi, head(head(xaAirInstDsts(ins)))), 64n))))) {
      return cons(1n, cons(0n, [cons(x, 1n)]));
    } else {
      return null;
    }
  } else if ((al_equal(o, "l.shl") && al_truthy(xaAirWproofImmP(nth(1n, args), 3n)))) {
    const e = xaAirWproofLIev(fi, head(args), fuel);
    if ((pairp(e) && (head(e) === 1n) && al_truthy(xaAirWproofSmallNfP(tail(e))))) {
      return cons(8n, tail(e));
    } else {
      return null;
    }
  } else if ((al_equal(o, "l.sar") && al_truthy(xaAirWproofImmP(nth(1n, args), 3n)))) {
    const e = xaAirWproofLIev(fi, head(args), fuel);
    if ((pairp(e) && (head(e) === 8n))) {
      return cons(1n, tail(e));
    } else {
      return null;
    }
  } else if ((al_equal(o, "l.add.ovf") || al_equal(o, "l.sub.ovf") || al_equal(o, "l.add"))) {
    return xaAirWproofLIevalAdd(fi, o, args, fuel);
  } else if (al_equal(o, "l.mul.ovf")) {
    return xaAirWproofLIevalMul(fi, args, fuel);
  } else {
    return null;
  }
}

/**
 * `(scale . form)` of an AIR-L integer add or subtract: both operands at one scale, or an immediate (either order for
 * an add) divisible by the scale; a wrapping `l.add` only over small length forms (no `i64` wrap is possible).
 */
export function xaAirWproofLIevalAdd(fi: unknown, o: unknown, args0: unknown, fuel: unknown): unknown {
  const args = (
    ((!(al_equal(o, "l.sub.ovf"))) && al_eq(xaAirVOpTag(nth(0n, args0)), sym("imm-i")))
      ? [nth(1n, args0), nth(0n, args0)]
      : args0
  );
  const ea = xaAirWproofLIeval(fi, nth(0n, args), al_wrap((fuel - 1n)));
  const b = nth(1n, args);
  const eb = ((ea === null) ? null : (al_eq(xaAirVOpTag(b), sym("imm-i")) ? (() => {
    const m = xaAirVOpArg1(b);
    if ((numberp(m) &&
      (al_mod(m, head(ea)) === 0n) &&
      al_truthy(xaAirLinOkP(al_wrap(al_div(m, head(ea))))))) {
      return cons(head(ea), cons(al_wrap(al_div(m, head(ea))), null));
    } else {
      return null;
    }
  })() : xaAirWproofLIeval(fi, b, al_wrap((fuel - 1n)))));
  const s = (al_equal(o, "l.sub.ovf") ? -1n : 1n);
  const sum_2 = (((eb === null) || (!(head(ea) === head(eb)))) ? null : xaAirWproofNfAdd(tail(ea), tail(eb), s));
  if ((sum_2 === null)) {
    return null;
  } else if ((al_equal(o, "l.add") && (!al_truthy(xaAirWproofSmallNfP(sum_2))))) {
    return null;
  } else {
    return cons(head(ea), sum_2);
  }
}

/**
 * `(scale . form)` of a checked AIR-L multiply by an immediate (either order): `m * scale * form`, at scale 8 when that
 * factor is a multiple of 8, else at scale 1.
 */
export function xaAirWproofLIevalMul(fi: unknown, args: unknown, fuel: unknown): unknown {
  const a = nth(0n, args);
  const b = nth(1n, args);
  const immA = al_eq(xaAirVOpTag(a), sym("imm-i"));
  const m = (al_truthy(immA) ? xaAirVOpArg1(a) : (al_eq(xaAirVOpTag(b), sym("imm-i")) ? xaAirVOpArg1(b) : null));
  const e = (numberp(m) ? xaAirWproofLIev(fi, (al_truthy(immA) ? b : a), fuel) : null);
  const f = ((e === null) ? 0n : (m * head(e)));
  if (((e === null) || (!al_truthy(xaAirLinOkP(f))))) {
    return null;
  } else if ((al_mod(f, 8n) === 0n)) {
    const x = xaAirWproofNfScale(tail(e), al_wrap(al_div(f, 8n)), null);
    if ((x === null)) {
      return null;
    } else {
      return cons(8n, x);
    }
  } else {
    const x = xaAirWproofNfScale(tail(e), f, null);
    if ((x === null)) {
      return null;
    } else {
      return cons(1n, x);
    }
  }
}

/**
 * True for a normal form whose raw `i64` sum of two or `l.shl 3` scaling cannot wrap: at most 4 terms, coefficient
 * magnitudes summing to at most 1024, and a Pillar C bounded constant (lengths stay below 2^48, value below 2^59).
 */
export function xaAirWproofSmallNfP(e: unknown): unknown {
  return (
    (xaListLen(tail(e)) <= 4n)
      ? (al_truthy(xaAirLinOkP(head(e))) ? al_bool((xaAirWproofSmallTsP(tail(e), 0n) <= 1024n)) : null)
      : null
  );
}

/** Sum of the coefficient magnitudes of `ts` (from `acc`). */
export function xaAirWproofSmallTsP(ts: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return acc;
  } else {
    return xaAirWproofSmallTsP(tail(ts), (acc + ((tail(head(ts)) < 0n) ? (0n - tail(head(ts))) : tail(head(ts)))));
  }
}

/** Relations the AIR-L condition `c-op` having value `truth` establishes (the H2L lowering patterns of `h.num.eq`). */
export function xaAirWproofLCondRels(fi: unknown, cOp: unknown, truth: unknown): unknown {
  const ins = xaAirWproofLDef(fi, cOp);
  const r = ((ins === null) ? xaAirH2lVsRoot(cOp, al_vec_ref(fi, 3n)) : null);
  if (((ins === null) && stringp(r))) {
    return xaAirWproofLJoinRels(fi, r, truth);
  } else {
    return xaAirWproofLCmpRels(fi, ins, truth);
  }
}

/** Relations of a `b1` join parameter `r`: those every incoming argument establishes with value `truth`. */
export function xaAirWproofLJoinRels(fi: unknown, r: unknown, truth: unknown): unknown {
  const pd = xaSbGetVal(r, head(al_vec_ref(fi, 4n)));
  const eds = (
    (pd === null)
      ? null
      : xaSbGetVal(xaAirBlkName(al_vec_ref(al_vec_ref(fi, 1n), head(pd))), tail(al_vec_ref(fi, 4n)))
  );
  if ((eds === null)) {
    return null;
  } else {
    return xaAirWproofLJoinEds(fi, eds, tail(pd), truth, null, true);
  }
}

/** Intersection over incoming edges `eds` of the relations their argument `j` establishes. */
export function xaAirWproofLJoinEds(fi: unknown, eds: unknown, j: unknown, truth: unknown, acc: unknown, first: unknown): unknown {
  if ((eds === null)) {
    return acc;
  } else {
    const args = tail(head(eds));
    const rs = (
      (j < xaListLen(args))
        ? xaAirWproofLCmpRels(fi, xaAirWproofLDef(fi, nth(j, args)), truth)
        : null
    );
    if ((rs === null)) {
      return null;
    } else {
      return xaAirWproofLJoinEds(fi, tail(eds), j, truth, (al_truthy(first) ? rs : xaAirWproofRelsAnd(acc, rs, null)), null);
    }
  }
}

/** Relations of one AIR-L comparison instruction `ins` with value `truth`. */
export function xaAirWproofLCmpRels(fi0: unknown, ins: unknown, truth: unknown): unknown {
  const fi = (
    (ins === null)
      ? fi0
      : xaAirWproofFiAt(fi0, xaAirWproofLDefBlk(fi0, head(head(xaAirInstDsts(ins)))))
  );
  const o = ((ins === null) ? "" : al_str(xaAirInstOp(ins)));
  const args = ((ins === null) ? null : xaAirInstArgs(ins));
  const a = ((xaListLen(args) === 2n) ? xaAirWproofLDef(fi, nth(0n, args)) : null);
  const b = ((xaListLen(args) === 2n) ? xaAirWproofLDef(fi, nth(1n, args)) : null);
  if ((!(xaListLen(args) === 2n))) {
    return null;
  } else if ((al_equal(o, "l.eq") &&
    al_truthy(truth) &&
    (!(a === null)) &&
    (!(b === null)) &&
    al_equal(al_str(xaAirInstOp(a)), "l.val.bits") &&
    al_equal(al_str(xaAirInstOp(b)), "l.val.bits"))) {
    return xaAirWproofLDiffRel(xaAirWproofLEval(fi, head(xaAirInstArgs(a)), 32n), xaAirWproofLEval(fi, head(xaAirInstArgs(b)), 32n));
  } else if ((al_equal(o, "l.eq") && al_truthy(truth))) {
    const ea = xaAirWproofLIeval(fi, nth(0n, args), 32n);
    const eb = xaAirWproofLIeval(fi, nth(1n, args), 32n);
    if ((pairp(ea) && pairp(eb) && (head(ea) === head(eb)))) {
      return xaAirWproofLDiffRel(tail(ea), tail(eb));
    } else {
      return null;
    }
  } else if ((((al_equal(o, "l.ne") && al_truthy(truth)) || (al_equal(o, "l.eq") && (!al_truthy(truth)))) &&
    al_truthy(xaAirWproofImmP(nth(1n, args), 7n)) &&
    (!(a === null)) &&
    al_equal(al_str(xaAirInstOp(a)), "l.val.bits"))) {
    const q = xaAirWproofLDef(fi, head(xaAirInstArgs(a)));
    const qa = ((q === null) ? null : xaAirInstArgs(q));
    if ((al_equal(xaAirWproofRtName(q), "rt_b_num_eq") && (xaListLen(qa) === 3n))) {
      return xaAirWproofLDiffRel(xaAirWproofLEval(fi, nth(1n, qa), 32n), xaAirWproofLEval(fi, nth(2n, qa), 32n));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** `(list ea - eb)` when both forms exist and the difference has a length term, else nil. */
export function xaAirWproofLDiffRel(ea: unknown, eb: unknown): unknown {
  const d = (((ea === null) || (eb === null)) ? null : xaAirLinSub(ea, eb, 0n));
  if ((pairp(d) && pairp(tail(d)))) {
    return [d];
  } else {
    return null;
  }
}

/**
 * W1 relation of the AIR-L value `r` defined by a surviving `*-vec-make N fill` (`len(r) = eval(N)`), or by the
 * lowered `h.vec.new` (a plain vector `l.alloc` with subtag 104 whose count word holds `k`: `len(r) = k`), else nil.
 */
export function xaAirWproofLCtorRel(fi: unknown, r: unknown): unknown {
  const ins = xaAirH2lVsDefInst(r, al_vec_ref(fi, 2n), al_vec_ref(fi, 1n));
  const cn = xaAirWproofRtName(ins);
  const args = ((ins === null) ? null : xaAirInstArgs(ins));
  const k = (
    ((!(ins === null)) && al_equal(al_str(xaAirInstOp(ins)), "l.tag"))
      ? xaAirWproofVecCount(xaAirWproofObjAtoms(fi, r))
      : null
  );
  if (numberp(k)) {
    return cons((0n - k), [cons(r, 1n)]);
  } else if ((stringp(cn) && al_truthy(xaAirWproofMakeRtP(cn)) && (xaListLen(args) === 3n))) {
    const en = xaAirWproofLEval(fi, nth(1n, args), 32n);
    if ((en === null)) {
      return null;
    } else {
      return xaAirLinSub(cons(0n, [cons(r, 1n)]), en, 0n);
    }
  } else {
    return null;
  }
}

/** `(t . clause)` of the `wproof` attribute in an instruction or terminator attribute list, else nil. */
export function xaAirWproofClauseOf(attrs: unknown): unknown {
  return xaAirVGetAttr(attrs, "wproof");
}

/** Attribute list `attrs` without its `wproof` clause. */
export function xaAirWproofDropClause(attrs: unknown, acc: unknown): unknown {
  if ((attrs === null)) {
    return reverse(acc);
  } else if ((pairp(head(attrs)) && al_equal(al_str(head(head(attrs))), "wproof"))) {
    return xaAirWproofDropClause(tail(attrs), acc);
  } else {
    return xaAirWproofDropClause(tail(attrs), cons(head(attrs), acc));
  }
}

/** Entry facts `(I . canon)` that the witness list `wits` (`(I KIND FACT)`) claims. */
export function xaAirWproofWitFacts(wits: unknown, acc: unknown): unknown {
  if ((wits === null)) {
    return reverse(acc);
  } else {
    const w = head(wits);
    if ((pairp(w) && numberp(nth(0n, w)) && pairp(tail(w)) && pairp(tail(tail(w))) && pairp(nth(2n, w)))) {
      return xaAirWproofWitFacts(tail(wits), cons(cons(nth(0n, w), nth(2n, w)), acc));
    } else {
      return xaAirWproofWitFacts(tail(wits), cons(sym("bad"), acc));
    }
  }
}

/**
 * True when the site in block `b` (instruction `i`, -1 for the terminator) of the AIR-L function of record `fi`, with
 * call operands `args` and `wproof` clause `cl`, re-derives every claimed fact from the final AIR-L: W1/W2 relations
 * through xa-air-wproof-site-facts (a `shape` fact by containment of its atoms), and W3 only from the entry facts of a
 * `(wproof-body twin ...)` function whose parameters block 0 never rebinds and whose entry reaches the site kill-free.
 */
export function xaAirWproofLSiteOkP(fi: unknown, b: unknown, i: unknown, args: unknown, cl: unknown, ins: unknown): unknown {
  const wits = ((pairp(cl) && pairp(tail(cl)) && pairp(nth(2n, cl))) ? tail(nth(2n, cl)) : null);
  const need = xaAirWproofWitFacts(wits, null);
  const fn = al_vec_ref(fi, 0n);
  if (((need === null) || al_truthy(xaAirWproofFactMemP(sym("bad"), need)))) {
    return null;
  } else {
    const w12 = xaAirWproofSiteFacts(fi, b, i, args, ins, true);
    const gefs = xaAirWproofFitFacts(xaAirWproofTwinFacts(fn), fn, null);
    const roots = ((gefs === null) ? null : xaAirWproofArgRoots(args, al_vec_ref(fi, 3n), null));
    const w3 = (
      ((gefs === null) || (!(al_truthy(xaAirWproofKfP(fi, new Map(), 0n, -1n, b, i)))))
        ? null
        : xaAirWproofW3Facts(gefs, xaAirFnParams(fn), roots, xaAirWproofPosMap(roots, 0n, new Map()), null)
    );
    const have = xaAirWproofFactsUnion(w12, w3);
    return xaAirWproofFactsSubP(need, xaAirWproofFactsUnion(have, xaAirWproofShapeUp(need, have, null)));
  }
}

/**
 * Checked operands, callee and attributes of one AIR-L call site `(callee-op args attrs)`: unchanged when its clause
 * re-derives (operand names refreshed in `ops`), else demoted to the checked same-rep partner without a clause;
 * `strict` collects an error instead of demoting. Returns `(vec args attrs err)`.
 */
export function xaAirWproofLSite(fi: unknown, b: unknown, i: unknown, args: unknown, attrs: unknown, ins: unknown, strict: unknown): unknown {
  const cn = xaAirVCalleeName(args);
  const cl = xaAirWproofClauseOf(attrs);
  const fname = xaAirFnName(al_vec_ref(fi, 0n));
  const ok = (pairp(cl) ? xaAirWproofLSiteOkP(fi, b, i, tail(args), tail(cl), ins) : null);
  const pt = xaAirWproofPartner(cn);
  if (al_truthy(ok)) {
    return [
      args,
      xaAppendFast(
        xaAirWproofDropClause(attrs, null),
        [["wproof", [head(tail(cl)), cons("ops", xaAirWproofOpNames(tail(args), null)), nth(2n, tail(cl))]]]
      ),
      null
    ];
  } else if (al_truthy(strict)) {
    return [
      args,
      attrs,
      ("[AIR verify] " + (fname + (": call of worker " + (cn + " without a valid (wproof ...) witness (C-U1/C-U2)"))))
    ];
  } else if ((pt === null)) {
    throw new Error(("wproof: no same-rep demotion target for " + fname));
  } else {
    return [cons([xaAirVOpTag(head(args)), pt], tail(args)), xaAirWproofDropClause(attrs, null), null];
  }
}

/**
 * True when operands `args` of opcode `op` are a direct call of a worker in `ws` (the twins the gate retargeted this
 * function to, plus every module twin for the backstop); a merely worker-named user function is never a worker.
 */
export function xaAirWproofWorkerCallP(op: unknown, args: unknown, ws: unknown): unknown {
  return (
    (al_equal(op, "call") ||
      al_equal(op, "call.u") ||
      al_equal(op, "tailcall") ||
      al_equal(op, "tailcall.u"))
      ? (
        pairp(args)
          ? (al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) ? xaSbHasP(xaAirVCalleeName(args), ws) : null)
          : null
      )
      : null
  );
}

/** Worker set of function `fn`: the targets its `wproof-calls` attribute names, added to `acc`. */
export function xaAirWproofFnWorkers(fn: unknown, acc: unknown): unknown {
  return xaAirWproofNamesSet(xaAirWproofCallsOf(fn), acc);
}

/** Names of the `wproof-calls` attribute of `fn`. */
export function xaAirWproofCallsOf(fn: unknown): unknown {
  return xaAirWproofAttrTail(xaAirFnAttrs(fn), "wproof-calls");
}

/** Tail (after the key) of the first list attribute `(key ...)` of `attrs`, else nil. */
export function xaAirWproofAttrTail(attrs: unknown, k: unknown): unknown {
  if ((attrs === null)) {
    return null;
  } else if ((pairp(head(attrs)) && al_equal(al_str(head(head(attrs))), k))) {
    return tail(head(attrs));
  } else {
    return xaAirWproofAttrTail(tail(attrs), k);
  }
}

/** Set `acc` with every string of `xs` added. */
export function xaAirWproofNamesSet(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaAirWproofNamesSet(tail(xs), (stringp(head(xs)) ? xaSbPut(head(xs), true, acc) : acc));
  }
}

/** True when some instruction or terminator of `fn` calls a worker of `ws` or carries a `wproof` clause. */
export function xaAirWproofLHasSitesP(fn: unknown, ws: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  return xaAirWproofLHasBlks(blocks, 0n, al_len(blocks), ws);
}

/** Scan of blocks `b..nb-1` for xa-air-wproof-l-has-sites-p. */
export function xaAirWproofLHasBlks(blocks: unknown, b: unknown, nb: unknown, ws: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const insts = xaAirBlkInsts(blk);
    return al_or(
      (
        (!(term === null))
          ? al_or(
            xaAirWproofWorkerCallP(al_str(xaAirTermOp(term)), xaAirTermArgs(term), ws),
            () => pairp(xaAirWproofClauseOf(xaAirTermAttrs(term)))
          )
          : null
      ),
      () => al_or(
        xaAirWproofLHasInsts(insts, 0n, al_len(insts), ws),
        () => xaAirWproofLHasBlks(blocks, al_wrap((b + 1n)), nb, ws)
      )
    );
  }
}

/** Scan of instructions `i..n-1` for xa-air-wproof-l-has-sites-p. */
export function xaAirWproofLHasInsts(insts: unknown, i: unknown, n: unknown, ws: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const ins = al_vec_ref(insts, i);
    return al_or(
      xaAirWproofWorkerCallP(al_str(xaAirInstOp(ins)), xaAirInstArgs(ins), ws),
      () => pairp(xaAirWproofClauseOf(xaAirInstAttrs(ins)))
    );
  })())) {
    return true;
  } else {
    return xaAirWproofLHasInsts(insts, al_wrap((i + 1n)), n, ws);
  }
}

/** Checked copies of instructions `i..n-1` of block `b`: `(insts . errs)`. */
export function xaAirWproofLInsts(fi: unknown, insts: unknown, i: unknown, n: unknown, b: unknown, ins: unknown, strict: unknown, acc: unknown, errs: unknown): unknown {
  if ((i >= n)) {
    return cons(reverse(acc), errs);
  } else {
    const x = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(x));
    const args = xaAirInstArgs(x);
    const site = al_or(
      xaAirWproofWorkerCallP(op, args, al_vec_ref(fi, 9n)),
      () => pairp(xaAirWproofClauseOf(xaAirInstAttrs(x)))
    );
    const r = (al_truthy(site) ? xaAirWproofLSite(fi, b, i, args, xaAirInstAttrs(x), ins, strict) : null);
    return xaAirWproofLInsts(fi, insts, al_wrap((i + 1n)), n, b, ins, strict, cons(
      (
        (r === null)
          ? x
          : xaAirMkInst(
            xaAirInstDsts(x),
            xaAirInstOp(x),
            al_vec_ref(r, 0n),
            xaAirInstFacts(x),
            xaAirInstSrc(x),
            al_vec_ref(r, 1n)
          )
      ),
      acc
    ), (((!(r === null)) && stringp(al_vec_ref(r, 2n))) ? cons(al_vec_ref(r, 2n), errs) : errs));
  }
}

/** Checked copies of blocks `b..nb-1`: `(blocks . errs)`. */
export function xaAirWproofLBlks(fi: unknown, b: unknown, nb: unknown, ins: unknown, strict: unknown, acc: unknown, errs: unknown): unknown {
  if ((b >= nb)) {
    return cons(reverse(acc), errs);
  } else {
    const blk = al_vec_ref(al_vec_ref(fi, 1n), b);
    const insts = xaAirBlkInsts(blk);
    const ir = xaAirWproofLInsts(fi, insts, 0n, al_len(insts), b, ins, strict, null, errs);
    const term = xaAirBlkTerm(blk);
    const top = ((term === null) ? "" : al_str(xaAirTermOp(term)));
    const tsite = (
      (!(term === null))
        ? al_or(
          xaAirWproofWorkerCallP(top, xaAirTermArgs(term), al_vec_ref(fi, 9n)),
          () => pairp(xaAirWproofClauseOf(xaAirTermAttrs(term)))
        )
        : null
    );
    const tr = (
      al_truthy(tsite)
        ? xaAirWproofLSite(fi, b, -1n, xaAirTermArgs(term), xaAirTermAttrs(term), ins, strict)
        : null
    );
    const nterm = (
      (tr === null)
        ? term
        : xaAirMkTerm(xaAirTermOp(term), al_vec_ref(tr, 0n), xaAirTermSrc(term), al_vec_ref(tr, 1n))
    );
    return xaAirWproofLBlks(fi, al_wrap((b + 1n)), nb, ins, strict, cons(
      xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        xaAirListToVec(head(ir)),
        nterm,
        xaAirBlkAttrs(blk)
      ),
      acc
    ), (
      ((!(tr === null)) && stringp(al_vec_ref(tr, 2n)))
        ? cons(al_vec_ref(tr, 2n), tail(ir))
        : tail(ir)
    ));
  }
}

/**
 * `(fn' . errs)` after re-deriving every `wproof` site of AIR-L function `fn` whose callee is in the worker set `ws`
 * or that carries a clause (demoting, or with `strict` reporting).
 */
export function xaAirWproofLRun(fn: unknown, strict: unknown, ws: unknown): unknown {
  if ((!(al_truthy(xaAirWproofLHasSitesP(fn, ws))))) {
    return cons(fn, null);
  } else {
    const fi = xaAirWproofFiWs(xaAirWproofLInfo(fn), ws);
    const ins = xaAirWproofRelsWalk(fi, al_vec_ref(fi, 6n), true, new Map());
    const r = xaAirWproofLBlks(fi, 0n, al_len(al_vec_ref(fi, 1n)), ins, strict, null, null);
    return cons(
      xaAirMkFn(
        xaAirFnName(fn),
        xaAirFnParams(fn),
        xaAirFnRets(fn),
        xaAirFnEffects(fn),
        xaAirFnCaps(fn),
        xaAirListToVec(head(r)),
        xaAirFnValtbl(fn),
        xaAirFnValord(fn),
        xaAirFnBlkidx(fn),
        xaAirFnAttrs(fn)
      ),
      tail(r)
    );
  }
}

/**
 * AIR-L revalidation, the last step of `xa-air-opt-l-fn`: a `wproof` site whose witness no longer re-derives is
 * demoted to its checked same-rep partner (`<name>` for `__air_u_<name>`); a function without sites is unchanged.
 */
export function xaAirWproofLCheck(lfn: unknown): unknown {
  return head(xaAirWproofLRun(lfn, null, xaAirWproofFnWorkers(lfn, new Map())));
}

/** Symbol operands of `ops` naming a worker of `ws` outside the callee position (C-U2), as errors consed onto `acc`. */
export function xaAirWproofU2Ops(ops: unknown, fname: unknown, ws: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return acc;
  } else {
    const o = head(ops);
    return xaAirWproofU2Ops(tail(ops), fname, ws, (
      (pairp(o) &&
        (al_eq(head(o), sym("imm-sym")) || al_eq(head(o), sym("imm-str"))) &&
        al_truthy(xaSbHasP(al_str(nth(1n, o)), ws)))
        ? cons(
          ("[AIR verify] " + (fname + (": worker " + (al_str(nth(1n, o)) + " referenced outside a direct call (C-U2)")))),
          acc
        )
        : acc
    ));
  }
}

/** C-U2 errors of blocks `b..nb-1`: a worker of `ws` named by any operand other than a direct call's callee. */
export function xaAirWproofU2Blks(blocks: unknown, b: unknown, nb: unknown, fname: unknown, ws: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const a1 = (
      (term === null)
        ? acc
        : xaAirWproofU2Ops((
          al_truthy(xaAirWproofWorkerCallP(al_str(xaAirTermOp(term)), xaAirTermArgs(term), ws))
            ? tail(xaAirTermArgs(term))
            : xaAirTermArgs(term)
        ), fname, ws, acc)
    );
    return xaAirWproofU2Blks(blocks, al_wrap((b + 1n)), nb, fname, ws, xaAirWproofU2Insts(xaAirBlkInsts(blk), 0n, fname, ws, a1));
  }
}

/** C-U2 errors of instructions `i..`. */
export function xaAirWproofU2Insts(insts: unknown, i: unknown, fname: unknown, ws: unknown, acc: unknown): unknown {
  if ((i >= al_len(insts))) {
    return acc;
  } else {
    const x = al_vec_ref(insts, i);
    const args = xaAirInstArgs(x);
    return xaAirWproofU2Insts(insts, al_wrap((i + 1n)), fname, ws, xaAirWproofU2Ops((al_truthy(xaAirWproofWorkerCallP(al_str(xaAirInstOp(x)), args, ws)) ? tail(args) : args), fname, ws, acc));
  }
}

/**
 * Verifier backstop over a module's functions `fns` (C-U1, C-U2, C-F1..C-F3, C-N1) given the module's twins `tm`:
 * every call of a worker (a module twin or a target the function's `wproof-calls` names) must re-derive its `wproof`
 * clause (rejecting instead of demoting), no operand names a worker outside a direct call, and the claim facts obey
 * xa-air-wproof-fact-errs; errors are consed onto `errs`.
 */
export function xaAirWproofVerifyFns(fns: unknown, tm: unknown, errs: unknown): unknown {
  if ((fns === null)) {
    return errs;
  } else {
    const fn = head(fns);
    const blocks = xaAirFnBlocks(fn);
    const fname = al_str(xaAirFnName(fn));
    const ws = xaAirWproofFnWorkers(fn, tm);
    const e1 = (
      (vecp(blocks) && al_truthy(xaAirWproofLHasSitesP(fn, ws)))
        ? xaAppendFast(tail(xaAirWproofLRun(fn, true, ws)), errs)
        : errs
    );
    const e2 = (vecp(blocks) ? xaAirWproofU2Blks(blocks, 0n, al_len(blocks), fname, ws, e1) : e1);
    const e3 = (
      al_truthy(xaAirWproofCertLeftP(xaAirFnParams(fn)))
        ? cons(("[AIR verify] " + (fname + ": internal (cert ...) fact on a parameter (C-F2)")), e2)
        : e2
    );
    const e4 = (vecp(blocks) ? xaAirWproofFactErrs(fn, fname, e3) : e3);
    return xaAirWproofVerifyFns(tail(fns), tm, e4);
  }
}

/** Map of every twin of `fns` (name -> its `wproof-body` entry facts). */
export function xaAirWproofTwinMap(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const efs = xaAirWproofTwinFacts(head(fns));
    return xaAirWproofTwinMap(tail(fns), ((efs === null) ? acc : xaSbPut(xaAirFnName(head(fns)), efs, acc)));
  }
}

/**
 * Errors for the sites among `ops`-carrying instructions `xs` (instructions or terminators as `(op args attrs)`)
 * whose clause facts differ from the entry list of the twin they enter (`tm`).
 */
export function xaAirWproofXchk(xs: unknown, tm: unknown, fname: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    const x = head(xs);
    const cl = xaAirWproofClauseOf(nth(2n, x));
    const cn = xaAirVCalleeName(nth(1n, x));
    const want = (stringp(cn) ? xaSbGetVal(cn, tm) : null);
    const have = (
      (pairp(cl) && pairp(tail(cl)) && pairp(tail(tail(cl))) && pairp(nth(2n, tail(cl))))
        ? xaAirWproofWitFacts(tail(nth(2n, tail(cl))), null)
        : null
    );
    return xaAirWproofXchk(tail(xs), tm, fname, (
      (pairp(cl) &&
        pairp(want) &&
        (!(al_truthy(xaAirWproofFactsSubP(want, have)) && al_truthy(xaAirWproofFactsSubP(have, want)))))
        ? cons(
          ("[AIR verify] " + (fname + (": wproof site of " + (cn + " does not match its twin entry facts")))),
          acc
        )
        : acc
    ));
  }
}

/** `(op args attrs)` triples of every instruction and terminator of blocks `b..nb-1`. */
export function xaAirWproofTriples(blocks: unknown, b: unknown, nb: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const a1 = (
      (term === null)
        ? acc
        : cons([xaAirTermOp(term), xaAirTermArgs(term), xaAirTermAttrs(term)], acc)
    );
    return xaAirWproofTriples(blocks, al_wrap((b + 1n)), nb, xaAirWproofTriplesInsts(xaAirBlkInsts(blk), 0n, a1));
  }
}

/** Triples of instructions `i..`. */
export function xaAirWproofTriplesInsts(insts: unknown, i: unknown, acc: unknown): unknown {
  if ((i >= al_len(insts))) {
    return acc;
  } else {
    const x = al_vec_ref(insts, i);
    return xaAirWproofTriplesInsts(insts, al_wrap((i + 1n)), cons([xaAirInstOp(x), xaAirInstArgs(x), xaAirInstAttrs(x)], acc));
  }
}

/**
 * Module backstop: xa-air-wproof-verify-fns over `fns`, plus every `wproof` site's facts against the entry list of the
 * twin it enters (a twin whose entry list claims a fact one of its sites does not witness is rejected).
 */
export function xaAirWproofVerifyMod(fns: unknown, errs: unknown): unknown {
  const tm = xaAirWproofTwinMap(fns, new Map());
  return xaAirWproofVerifyXmod(fns, tm, xaAirWproofVerifyFns(fns, tm, errs));
}

/** Cross-check loop of xa-air-wproof-verify-mod. */
export function xaAirWproofVerifyXmod(fns: unknown, tm: unknown, errs: unknown): unknown {
  if (((fns === null) || (al_len(tm) === 0n))) {
    return errs;
  } else {
    const blocks = xaAirFnBlocks(head(fns));
    return xaAirWproofVerifyXmod(tail(fns), tm, (
      vecp(blocks)
        ? xaAirWproofXchk(xaAirWproofTriples(blocks, 0n, al_len(blocks), null), tm, al_str(xaAirFnName(head(fns))), errs)
        : errs
    ));
  }
}

/** True when a parameter of `ps` carries an internal `cert` wrapper. */
export function xaAirWproofCertLeftP(ps: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if (al_truthy(xaAirWproofCertInP(xaAirVParamFacts(head(ps))))) {
    return true;
  } else {
    return xaAirWproofCertLeftP(tail(ps));
  }
}

/** True when the fact list `fs` holds a `cert` wrapper. */
export function xaAirWproofCertInP(fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if ((pairp(head(fs)) && al_equal(al_str(head(head(fs))), "cert"))) {
    return true;
  } else {
    return xaAirWproofCertInP(tail(fs));
  }
}

/**
 * True when instruction `i` of `insts` cannot kill a witness whose operand chain holds the roots of `own`: a safe
 * instruction (xa-air-wproof-safe-inst-p), or a store into a still-unescaped fresh allocation outside that chain.
 */
export function xaAirWproofKfInstP(fi: unknown, own: unknown, insts: unknown, i: unknown): unknown {
  const ins = al_vec_ref(insts, i);
  const args = xaAirInstArgs(ins);
  const b = (
    (al_equal(al_str(xaAirInstOp(ins)), "l.store") && pairp(args) && pairp(tail(args)))
      ? xaAirH2lVsRoot(nth(1n, args), al_vec_ref(fi, 3n))
      : null
  );
  const ve = (((b === null) || own.has(b)) ? null : xaAirVValEntry(b, al_vec_ref(fi, 2n)));
  const d = (pairp(ve) ? xaAirH2lVsDefInst(b, al_vec_ref(fi, 2n), al_vec_ref(fi, 1n)) : null);
  const o = ((d === null) ? "" : al_str(xaAirInstOp(d)));
  return al_or(
    xaAirWproofSafeInstP(ins),
    () => (
      (al_equal(o, "l.alloc") || al_equal(o, "l.alloc.fill"))
        ? (
          al_truthy(xaAirWproofDstsHaveP(xaAirInstDsts(d), b))
            ? (
              al_eq(xaAirBlkInsts(al_vec_ref(al_vec_ref(fi, 1n), nth(3n, ve))), insts)
                ? ((nth(4n, ve) < i) ? xaAirWproofNoescP(fi, b, insts, al_wrap((nth(4n, ve) + 1n)), i) : null)
                : null
            )
            : null
        )
        : null
    )
  );
}

/**
 * True when instructions `k..i` of `insts` use the allocation `b` only as an `l.store` base: no tag, call, stored
 * value, address arithmetic or other alias of it exists yet, so a store into it cannot reach a witnessed value.
 */
export function xaAirWproofNoescP(fi: unknown, b: unknown, insts: unknown, k: unknown, i: unknown): unknown {
  const x = ((k > i) ? null : al_vec_ref(insts, k));
  const as = ((x === null) ? null : xaAirInstArgs(x));
  const st = (
    al_bool((!(x === null))) &&
    (al_equal(al_str(xaAirInstOp(x)), "l.store") && (pairp(as) && pairp(tail(as))))
  );
  if ((x === null)) {
    return true;
  } else if (al_truthy(xaAirWproofEscP((al_truthy(st) ? cons(head(as), tail(tail(as))) : as), b, al_vec_ref(fi, 3n)))) {
    return null;
  } else {
    return xaAirWproofNoescP(fi, b, insts, al_wrap((k + 1n)), i);
  }
}

/** True when an operand of `ops` (nested lists included) is a variable whose root is `b`. */
export function xaAirWproofEscP(ops: unknown, b: unknown, subst: unknown): unknown {
  if ((!pairp(ops))) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(ops)), sym("var")) && al_equal(xaAirH2lVsRoot(head(ops), subst), b))) {
    return true;
  } else if ((pairp(head(ops)) && (!(al_eq(xaAirVOpTag(head(ops)), sym("var")))))) {
    return xaAirWproofEscP(append(head(ops), tail(ops)), b, subst);
  } else {
    return xaAirWproofEscP(tail(ops), b, subst);
  }
}

/** True when instructions `i..n-1` of `insts` are kill-free for the chain `own`. */
export function xaAirWproofKfInstsP(fi: unknown, own: unknown, insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(xaAirWproofKfInstP(fi, own, insts, i))) {
    return xaAirWproofKfInstsP(fi, own, insts, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/** Adds block `x` as a successor of each predecessor in `ps` inside dense `!vec` `sm`. */
// local
/** @unique sm: !vec, -> !vec */
function xaAirWproofSuccAddV(ps: unknown, x: bigint, sm: readonly unknown[]): readonly unknown[] {
  if ((ps === null)) {
    return sm;
  } else {
    const p = head(ps);
    return xaAirWproofSuccAddV(tail(ps), x, vecSet(sm, p, cons(x, al_vec_ref(sm, p))));
  }
}

/** Builds a dense successor vector (length `nb`) once from predecessor map `preds`. */
// local
/** @unique sm: !vec, -> !vec */
function xaAirWproofSuccsV(preds: unknown, b: bigint, nb: bigint, sm: readonly unknown[]): readonly unknown[] {
  if ((b >= nb)) {
    return sm;
  } else {
    return xaAirWproofSuccsV(preds, al_wrap((b + 1n)), nb, xaAirWproofSuccAddV((preds.get(b) ?? null), b, sm));
  }
}

/** Dense `!i64-vec` forward reachability marking `seen` on push so each block enters `work` at most once. */
// local
/** @unique seen: !i64-vec */
function xaAirWproofReachVPush(ns: unknown, work: unknown, nbr: readonly unknown[], seen: bigint[], acc: unknown): unknown {
  if (pairp(ns)) {
    const y = head(ns);
    if ((al_vec_ref(seen, y) === 0n)) {
      return xaAirWproofReachVPush(tail(ns), cons(y, work), nbr, i64VecSet(seen, y, 1n), cons(y, acc));
    } else {
      return xaAirWproofReachVPush(tail(ns), work, nbr, seen, acc);
    }
  } else if ((work === null)) {
    return cons(seen, acc);
  } else {
    return xaAirWproofReachVPush(al_vec_ref(nbr, head(work)), tail(work), nbr, seen, acc);
  }
}

/** Dense `!i64-vec` forward reachability from `work` through neighbor vector `nbr`; returns `(seen-vec . visited-list)`. */
// local
/** @unique seen: !i64-vec */
function xaAirWproofReachV(work: unknown, nbr: readonly unknown[], seen: bigint[], acc: unknown): unknown {
  return xaAirWproofReachVPush(work, null, nbr, seen, acc);
}

/** Dense `!i64-vec` backward reachability marking `seen` on push through predecessor map `nbr`. */
// local
/** @unique seen: !i64-vec, -> !i64-vec */
function xaAirWproofReachMPush(ns: unknown, work: unknown, nbr: unknown, seen: bigint[]): bigint[] {
  if (pairp(ns)) {
    const y = head(ns);
    if ((al_vec_ref(seen, y) === 0n)) {
      return xaAirWproofReachMPush(tail(ns), cons(y, work), nbr, i64VecSet(seen, y, 1n));
    } else {
      return xaAirWproofReachMPush(tail(ns), work, nbr, seen);
    }
  } else if ((work === null)) {
    return seen;
  } else {
    return xaAirWproofReachMPush((nbr.get(head(work)) ?? null), tail(work), nbr, seen);
  }
}

/** Dense `!i64-vec` backward reachability from `work` through predecessor map `nbr`. */
// local
/** @unique seen: !i64-vec, -> !i64-vec */
function xaAirWproofReachM(work: unknown, nbr: unknown, seen: bigint[]): bigint[] {
  return xaAirWproofReachMPush(work, null, nbr, seen);
}

/** True when every block of `ks` that can also reach the target (dense `bk` vector) is kill-free as a whole. */
// local
function xaAirWproofMidKfV(fi: unknown, own: unknown, ks: unknown, bk: bigint[]): unknown {
  if ((ks === null)) {
    return true;
  } else if (((!(al_vec_ref(bk, head(ks)) === 0n)) &&
    al_truthy((() => {
      const is = xaAirBlkInsts(al_vec_ref(al_vec_ref(fi, 1n), head(ks)));
      return al_bool((!(al_truthy(xaAirWproofKfInstsP(fi, own, is, 0n, al_len(is))))));
    })()))) {
    return null;
  } else {
    return xaAirWproofMidKfV(fi, own, tail(ks), bk);
  }
}

/**
 * True when no instruction that may kill a witness with chain `own` lies on any path from just after instruction `j`
 * of block `q` (-1: the block start) to just before instruction `upto` of block `p` (-1: its terminator); false when
 * no such path exists. Blocks on a path through a cycle are checked whole.
 */
export function xaAirWproofKfP(fi: unknown, own: unknown, q: unknown, j: unknown, p: unknown, upto: unknown): unknown {
  const blocks = al_vec_ref(fi, 1n);
  const nb = al_len(blocks);
  const qis = xaAirBlkInsts(al_vec_ref(blocks, q));
  const pis = xaAirBlkInsts(al_vec_ref(blocks, p));
  const pn = ((upto < 0n) ? al_len(pis) : upto);
  const direct = (al_bool((q === p)) && al_bool((j < pn)));
  if ((al_truthy(direct) && (!(al_truthy(xaAirWproofKfInstsP(fi, own, qis, al_wrap((j + 1n)), pn)))))) {
    return null;
  } else {
    const dr = ((al_len(fi) > 11n) ? al_vec_ref(fi, 11n) : null);
    if (((!(dr === null)) && (al_vec_ref(dr, q) >= 0n) && (al_vec_ref(dr, q) >= al_vec_ref(dr, p)))) {
      return direct;
    } else {
      const sm = (
        ((al_len(fi) > 10n) && vecp(al_vec_ref(fi, 10n)))
          ? al_vec_ref(fi, 10n)
          : xaAirWproofSuccsV(al_vec_ref(fi, 5n), 0n, nb, xaAirMkVecFill(nb, null))
      );
      const qsuccs = al_vec_ref(sm, q);
      if ((qsuccs === null)) {
        return direct;
      } else {
        const fwr = xaAirWproofReachV(qsuccs, sm, new Array(al_idx(nb)).fill(0n), null);
        const around = al_bool((!(al_vec_ref(head(fwr), p) === 0n)));
        if ((!al_truthy(around))) {
          return direct;
        } else {
          return (
            al_truthy(xaAirWproofKfInstsP(fi, own, qis, al_wrap((j + 1n)), al_len(qis)))
              ? (
                al_truthy(xaAirWproofKfInstsP(fi, own, pis, 0n, pn))
                  ? xaAirWproofMidKfV(fi, own, tail(fwr), xaAirWproofReachM(((al_vec_ref(fi, 5n)).get(p) ?? null), al_vec_ref(fi, 5n), new Array(al_idx(nb)).fill(0n)))
                  : null
              )
              : null
          );
        }
      }
    }
  }
}

/**
 * `(positions . own)` of the witness origins in the operand chains of `ops`: the `(b . i)` of every defining
 * non-`h.const` instruction (through refine/check substitution, operands and AIR-L join arguments), `own` the roots
 * seen; `l.tag X 5` owns `X` without walking its construction stores. 'bad past `fuel` or for an unknown position.
 */
export function xaAirWproofAnchors(fi: unknown, lvl: unknown, ops: unknown, fuel: unknown, own: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return cons(acc, own);
  } else if ((fuel <= 0n)) {
    return sym("bad");
  } else {
    const r = (
      al_eq(xaAirVOpTag(head(ops)), sym("var"))
        ? xaAirH2lVsRoot(head(ops), al_vec_ref(fi, 3n))
        : null
    );
    if (((r === null) || own.has(r))) {
      return xaAirWproofAnchors(fi, lvl, tail(ops), fuel, own, acc);
    } else {
      const ins = xaAirH2lVsDefInst(r, al_vec_ref(fi, 2n), al_vec_ref(fi, 1n));
      const o = ((ins === null) ? "" : al_str(xaAirInstOp(ins)));
      const pos = (((ins === null) || al_equal(o, "h.const")) ? null : xaAirWproofDefPos(fi, r));
      const tagX = (al_equal(o, "l.tag") ? xaAirH2lVsRoot(head(xaAirInstArgs(ins)), al_vec_ref(fi, 3n)) : null);
      const more = (stringp(tagX) ? null : ((!(ins === null)) ? xaAirInstArgs(ins) : (al_truthy(lvl) ? xaAirWproofJoinArgs(fi, r) : null)));
      if (((!(ins === null)) && (!(al_equal(o, "h.const"))) && (pos === null))) {
        return sym("bad");
      } else {
        return xaAirWproofAnchors(fi, lvl, xaAppendFast(more, tail(ops)), al_wrap((fuel - 1n)), mapPut((stringp(tagX) ? mapPut(own, tagX, true) : own), r, true), ((pos === null) ? acc : cons(pos, acc)));
      }
    }
  }
}

/** Incoming arguments of AIR-L join parameter `r` over every edge (none for an entry or unknown parameter). */
export function xaAirWproofJoinArgs(fi: unknown, r: unknown): unknown {
  const pd = xaSbGetVal(r, head(al_vec_ref(fi, 4n)));
  const eds = (
    ((pd === null) || (head(pd) === 0n))
      ? null
      : xaSbGetVal(xaAirBlkName(al_vec_ref(al_vec_ref(fi, 1n), head(pd))), tail(al_vec_ref(fi, 4n)))
  );
  return xaAirWproofNthArgs(eds, tail(pd), null);
}

/** Argument `j` of each edge `(pred . args)` of `eds`. */
export function xaAirWproofNthArgs(eds: unknown, j: unknown, acc: unknown): unknown {
  if ((eds === null)) {
    return acc;
  } else if ((j < xaListLen(tail(head(eds))))) {
    return xaAirWproofNthArgs(tail(eds), j, cons(nth(j, tail(head(eds))), acc));
  } else {
    return xaAirWproofNthArgs(tail(eds), j, acc);
  }
}

/** `(b . i)` of the instruction defining root `r`, else nil (O(1) via `valtbl` index with scan fallback). */
export function xaAirWproofDefPos(fi: unknown, r: unknown): unknown {
  const ve = xaAirVValEntry(r, al_vec_ref(fi, 2n));
  const blocks = al_vec_ref(fi, 1n);
  const b = ((pairp(ve) && numberp(nth(3n, ve))) ? nth(3n, ve) : -1n);
  if (((b < 0n) || (b >= al_len(blocks)))) {
    return null;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    const vi = (pairp(ve) ? nth(3n, (pairp(ve) ? tail(ve) : null)) : null);
    if ((numberp(vi) &&
      (vi >= 0n) &&
      (vi < al_len(insts)) &&
      al_truthy(xaAirWproofDstsHaveP(xaAirInstDsts(al_vec_ref(insts, vi)), r)))) {
      return cons(b, vi);
    } else {
      const i = xaAirWproofDstIdx(insts, 0n, r);
      if ((i < 0n)) {
        return null;
      } else {
        return cons(b, i);
      }
    }
  }
}

/** Index of the instruction of `insts` (from `i`) that defines `r`, else -1. */
export function xaAirWproofDstIdx(insts: unknown, i: unknown, r: unknown): unknown {
  if ((i >= al_len(insts))) {
    return -1n;
  } else if (al_truthy(xaAirWproofDstsHaveP(xaAirInstDsts(al_vec_ref(insts, i)), r))) {
    return i;
  } else {
    return xaAirWproofDstIdx(insts, al_wrap((i + 1n)), r);
  }
}

/** True when the destination list `ds` names `r`. */
export function xaAirWproofDstsHaveP(ds: unknown, r: unknown): unknown {
  if ((ds === null)) {
    return null;
  } else if ((pairp(head(ds)) && al_equal(head(head(ds)), r))) {
    return true;
  } else {
    return xaAirWproofDstsHaveP(tail(ds), r);
  }
}

/**
 * True when every witness origin of the operand chains of `ops` reaches the point before instruction `i` of block `b`
 * (-1: its terminator) along kill-free paths only.
 */
export function xaAirWproofOpsKfP(fi: unknown, lvl: unknown, ops: unknown, b: unknown, i: unknown): unknown {
  const a = xaAirWproofAnchors(fi, lvl, ops, 64n, new Map(), null);
  return ((!(al_eq(a, sym("bad")))) ? xaAirWproofPossKfP(fi, tail(a), head(a), b, i) : null);
}

/** True when each origin `(q . j)` of `as` reaches the target kill-free. */
export function xaAirWproofPossKfP(fi: unknown, own: unknown, as: unknown, b: unknown, i: unknown): unknown {
  if ((as === null)) {
    return true;
  } else if (al_truthy(xaAirWproofKfP(fi, own, head(head(as)), tail(head(as)), b, i))) {
    return xaAirWproofPossKfP(fi, own, tail(as), b, i);
  } else {
    return null;
  }
}

/** True for a canonical `shape` fact (the other canonical facts are `len-lin` forms `(K . terms)`). */
export function xaAirWproofShapeP(cn: unknown): unknown {
  return (pairp(cn) && al_equal(head(cn), "shape"));
}

/** True when one fact `(I . canon)` of `fs` is a `shape` fact. */
export function xaAirWproofAnyShapeP(fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if (al_truthy(xaAirWproofShapeP(tail(head(fs))))) {
    return true;
  } else {
    return xaAirWproofAnyShapeP(tail(fs));
  }
}

/** Facts of `fs` without the raw `("shape" "*" ...)` site atom sets. */
export function xaAirWproofCooked(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else if ((al_truthy(xaAirWproofShapeP(tail(head(fs)))) && al_equal(nth(1n, tail(head(fs))), "*"))) {
    return xaAirWproofCooked(tail(fs), acc);
  } else {
    return xaAirWproofCooked(tail(fs), cons(head(fs), acc));
  }
}

/** Atom `"w:O:K:V"` of the word at tagged offset `o`. */
export function xaAirWproofWAtom(o: unknown, k: unknown, v: unknown): unknown {
  return ("w:" + (al_str(o) + (":" + (k + (":" + v)))));
}

/** Struct symbol a constant operand names (`h.const (sym S)`, through `l.val.bits` on AIR-L), else nil. */
export function xaAirWproofSymOf(fi: unknown, op: unknown): unknown {
  const d = (al_eq(xaAirVOpTag(op), sym("var")) ? xaAirWproofLDef(fi, op) : null);
  const o = ((d === null) ? "" : al_str(xaAirInstOp(d)));
  const a = ((d === null) ? null : head(xaAirInstArgs(d)));
  if ((al_equal(o, "h.const") && al_eq(xaAirVOpTag(a), sym("imm-sym")))) {
    return al_str(xaAirVOpArg1(a));
  } else if (al_equal(o, "l.val.bits")) {
    return xaAirWproofSymOf(fi, a);
  } else {
    return null;
  }
}

/** Integer a constant operand names (an immediate or `h.const (i K)`), else nil. */
export function xaAirWproofIntOf(fi: unknown, op: unknown): unknown {
  const d = (al_eq(xaAirVOpTag(op), sym("var")) ? xaAirWproofLDef(fi, op) : null);
  const a = (((!(d === null)) && al_equal(al_str(xaAirInstOp(d)), "h.const")) ? head(xaAirInstArgs(d)) : op);
  if ((al_eq(xaAirVOpTag(a), sym("imm-i")) && numberp(xaAirVOpArg1(a)))) {
    return xaAirVOpArg1(a);
  } else {
    return null;
  }
}

/**
 * Layout atoms the constructor of root `r` establishes: an AIR-H `h.vec.new` (a struct is a vector whose slot 0 is its
 * symbol) or a fresh `l.alloc` that `l.tag X 5` tags, with its header word and the constant words stored into it
 * before tagging; nil otherwise.
 */
export function xaAirWproofObjAtoms(fi: unknown, r: unknown): unknown {
  const ins = xaAirH2lVsDefInst(r, al_vec_ref(fi, 2n), al_vec_ref(fi, 1n));
  const o = ((ins === null) ? "" : al_str(xaAirInstOp(ins)));
  const args = ((ins === null) ? null : xaAirInstArgs(ins));
  if (al_equal(o, "h.vec.new")) {
    const s = (pairp(args) ? xaAirWproofSymOf(fi, head(args)) : null);
    return cons(
      "tag5",
      cons(
        "sub:104",
        cons(
          xaAirWproofWAtom(3n, "i", al_str(xaListLen(args))),
          (stringp(s) ? [xaAirWproofWAtom(11n, "s", s)] : null)
        )
      )
    );
  } else if ((al_equal(o, "l.tag") &&
    (xaListLen(args) === 2n) &&
    al_truthy(xaAirWproofImmP(nth(1n, args), 5n)))) {
    return xaAirWproofAllocAtoms(fi, r, head(args));
  } else {
    return null;
  }
}

/**
 * Atoms of the tagged allocation `xop` that `l.tag` defines as `r`: the `l.alloc (i SIZE) (i HDR)` in the same block
 * and every store into it between the allocation and the tag; nil when the pointer escapes before the tag.
 */
export function xaAirWproofAllocAtoms(fi: unknown, r: unknown, xop: unknown): unknown {
  const x = (al_eq(xaAirVOpTag(xop), sym("var")) ? xaAirVOpArg1(xop) : null);
  const ap = ((x === null) ? null : xaAirWproofDefPos(fi, x));
  const tp = xaAirWproofDefPos(fi, r);
  const insts = ((ap === null) ? null : xaAirBlkInsts(al_vec_ref(al_vec_ref(fi, 1n), head(ap))));
  const a = ((ap === null) ? null : al_vec_ref(insts, tail(ap)));
  const aa = ((a === null) ? null : xaAirInstArgs(a));
  if (((a === null) ||
    (tp === null) ||
    (!(head(ap) === head(tp))) ||
    (!(al_equal(al_str(xaAirInstOp(a)), "l.alloc"))) ||
    (!(xaListLen(aa) === 2n)) ||
    (!(al_eq(xaAirVOpTag(nth(1n, aa)), sym("imm-i")))))) {
    return null;
  } else {
    const h = xaAirVOpArg1(nth(1n, aa));
    return xaAirWproofStoreAtoms(fi, insts, al_wrap((tail(ap) + 1n)), tail(tp), x, ["tag5", ("sub:" + al_str((h & 248n))), ("hsz:" + al_str((h >> 8n)))]);
  }
}

/**
 * Atoms `acc` updated by the instructions `i..n-1` before the tag of allocation `x`: a constant store at a fixed
 * offset sets that word's atom, any other store there clears it, and any other use of `x` (an escape) gives nil.
 */
export function xaAirWproofStoreAtoms(fi: unknown, insts: unknown, i: unknown, n: unknown, x: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(insts, i);
    const args = xaAirInstArgs(ins);
    const st = (
      al_equal(al_str(xaAirInstOp(ins)), "l.store") &&
      (
        al_bool((xaListLen(args) === 4n)) &&
        (al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) && al_equal(xaAirVOpArg1(nth(1n, args)), x))
      )
    );
    if ((al_truthy(st) && al_eq(xaAirVOpTag(nth(2n, args)), sym("imm-i")))) {
      const o = al_wrap((xaAirVOpArg1(nth(2n, args)) - 5n));
      const kept = xaAirWproofDropPfx(acc, ("w:" + (al_str(o) + ":")), null);
      const iv = xaAirWproofIntOf(fi, nth(3n, args));
      const sv = xaAirWproofSymOf(fi, nth(3n, args));
      const at = ((numberp(iv) && al_eq(xaAirVOpTag(nth(3n, args)), sym("imm-i"))) ? xaAirWproofWAtom(o, "i", al_str(iv)) : (stringp(sv) ? xaAirWproofWAtom(o, "s", sv) : null));
      return xaAirWproofStoreAtoms(fi, insts, al_wrap((i + 1n)), n, x, ((at === null) ? kept : cons(at, kept)));
    } else if (al_truthy(xaAirWproofUsesP(args, x))) {
      return null;
    } else {
      return xaAirWproofStoreAtoms(fi, insts, al_wrap((i + 1n)), n, x, acc);
    }
  }
}

/** Atoms of `as` that do not start with `pfx`. */
export function xaAirWproofDropPfx(as: unknown, pfx: unknown, acc: unknown): unknown {
  if ((as === null)) {
    return reverse(acc);
  } else if (al_truthy(stringEqAt(head(as), 0n, pfx))) {
    return xaAirWproofDropPfx(tail(as), pfx, acc);
  } else {
    return xaAirWproofDropPfx(tail(as), pfx, cons(head(as), acc));
  }
}

/** True when an operand of `args` is the variable `x`. */
export function xaAirWproofUsesP(args: unknown, x: unknown): unknown {
  if ((args === null)) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(args)), sym("var")) && al_equal(xaAirVOpArg1(head(args)), x))) {
    return true;
  } else {
    return xaAirWproofUsesP(tail(args), x);
  }
}

/** Element count `k` of a plain vector whose atoms `as` hold subtag 104 and the count word `w:3:i:k`, else nil. */
export function xaAirWproofVecCount(as: unknown): unknown {
  const c = xaAirWproofAtomTail(as, "w:3:i:");
  const n = ((stringp(c) && al_truthy(xaAirWproofAtomMemP("sub:104", as))) ? stringToNumber(c) : null);
  if ((numberp(n) && (!f64p(n)) && (n >= 0n) && al_truthy(xaAirLinOkP(n)))) {
    return n;
  } else {
    return null;
  }
}

/** Tail after `pfx` of the first atom of `as` starting with it, else nil. */
export function xaAirWproofAtomTail(as: unknown, pfx: unknown): unknown {
  if ((as === null)) {
    return null;
  } else if (al_truthy(stringEqAt(head(as), 0n, pfx))) {
    return al_sub(head(as), al_len(pfx), al_len(head(as)));
  } else {
    return xaAirWproofAtomTail(tail(as), pfx);
  }
}

/** Member test of atom `a` in `as`. */
export function xaAirWproofAtomMemP(a: unknown, as: unknown): unknown {
  if ((as === null)) {
    return null;
  } else if (al_equal(head(as), a)) {
    return true;
  } else {
    return xaAirWproofAtomMemP(a, tail(as));
  }
}

/** True when every atom of `as` is in `bs`. */
export function xaAirWproofAtomsSubP(as: unknown, bs: unknown): unknown {
  if ((as === null)) {
    return true;
  } else if (al_truthy(xaAirWproofAtomMemP(head(as), bs))) {
    return xaAirWproofAtomsSubP(tail(as), bs);
  } else {
    return null;
  }
}

/** `acc` with every atom of `as` it lacks appended. */
export function xaAirWproofAtomsUnion(acc: unknown, as: unknown): unknown {
  if ((as === null)) {
    return acc;
  } else if (al_truthy(xaAirWproofAtomMemP(head(as), acc))) {
    return xaAirWproofAtomsUnion(acc, tail(as));
  } else {
    return xaAirWproofAtomsUnion(xaAppendFast(acc, [head(as)]), tail(as));
  }
}

/**
 * Atoms of branch condition `c-op` on root `r` when true (AIR-H and AIR-L guards: `h.is` kinds, the tag, header subtag
 * and size tests, the vector count, a slot word against a struct symbol); nil otherwise. `h.is (kind vec)` also admits
 * raw structs (subtags 120, 152), so as a witness (`wit`) it gives only `tag5`; to fold or as a need it adds `sub:104`.
 */
export function xaAirWproofCondAtoms(fi: unknown, cOp: unknown, r: unknown, wit: unknown): unknown {
  const ins = xaAirWproofLDef(fi, cOp);
  const o = ((ins === null) ? "" : al_str(xaAirInstOp(ins)));
  const args = ((ins === null) ? null : xaAirInstArgs(ins));
  if ((!(xaListLen(args) === 2n))) {
    return null;
  } else if (al_equal(o, "h.is")) {
    const k = (al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-kind")) ? al_str(xaAirVOpArg1(nth(0n, args))) : "");
    if ((!(al_equal(xaAirH2lVsRoot(nth(1n, args), al_vec_ref(fi, 3n)), r)))) {
      return null;
    } else if (al_equal(k, "vec")) {
      if (al_truthy(wit)) {
        return ["tag5"];
      } else {
        return ["tag5", "sub:104"];
      }
    } else if (al_equal(k, "raw-f64-struct")) {
      return ["tag5", "sub:120"];
    } else {
      return null;
    }
  } else if ((al_equal(o, "l.eq") || al_equal(o, "h.fx.eq") || al_equal(o, "h.eq"))) {
    const a = xaAirWproofEqAtom(fi, nth(0n, args), nth(1n, args), r);
    if (stringp(a)) {
      return [a];
    } else if (stringp(xaAirWproofEqAtom(fi, nth(1n, args), nth(0n, args), r))) {
      return [xaAirWproofEqAtom(fi, nth(1n, args), nth(0n, args), r)];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Atom of the equality `probe = konst` on root `r` (see xa-air-wproof-cond-atoms), else nil. */
export function xaAirWproofEqAtom(fi: unknown, probe: unknown, konst: unknown, r: unknown): unknown {
  const pr = xaAirWproofProbe(fi, probe, r);
  const k = ((pr === null) ? null : xaAirWproofIntOf(fi, konst));
  const sy = ((pr === null) ? null : xaAirWproofSymOf(fi, konst));
  if ((pr === null)) {
    return null;
  } else if ((al_equal(head(pr), "tag") && numberp(k) && (k === 5n))) {
    return "tag5";
  } else if ((al_equal(head(pr), "sub") && numberp(k))) {
    return ("sub:" + al_str(k));
  } else if ((al_equal(head(pr), "hsz") && numberp(k))) {
    return ("hsz:" + al_str(k));
  } else if ((al_equal(head(pr), "cnt8") && numberp(k) && ((k & 7n) === 0n))) {
    return xaAirWproofWAtom(3n, "i", al_str((k >> 3n)));
  } else if ((al_equal(head(pr), "cnt") && numberp(k))) {
    return xaAirWproofWAtom(3n, "i", al_str(k));
  } else if ((al_equal(head(pr), "w") && stringp(sy))) {
    return xaAirWproofWAtom(nth(1n, pr), "s", sy);
  } else {
    return null;
  }
}

/** Probe shape of operand `op` on root `r`: `("tag")`, `("sub")`, `("hsz")`, `("cnt8")`, `("cnt")` or `("w" O)`. */
export function xaAirWproofProbe(fi: unknown, op: unknown, r: unknown): unknown {
  const d = xaAirWproofLDef(fi, op);
  const o = ((d === null) ? "" : al_str(xaAirInstOp(d)));
  const as = ((d === null) ? null : xaAirInstArgs(d));
  const h = ((xaListLen(as) === 2n) ? xaAirWproofLDef(fi, nth(0n, as)) : null);
  const ho = ((h === null) ? "" : al_str(xaAirInstOp(h)));
  if ((d === null)) {
    return null;
  } else if ((al_equal(o, "h.vec.len") && al_equal(xaAirH2lVsRoot(head(as), al_vec_ref(fi, 3n)), r))) {
    return ["cnt"];
  } else if ((al_equal(o, "h.vec.ref") &&
    (xaListLen(as) === 2n) &&
    al_equal(xaAirH2lVsRoot(head(as), al_vec_ref(fi, 3n)), r) &&
    al_equal(xaAirWproofIntOf(fi, nth(1n, as)), 0n))) {
    return ["w", 11n];
  } else if (al_equal(o, "l.load")) {
    if (al_truthy(xaAirWproofLoadOfP(fi, d, r))) {
      return ["w", xaAirVOpArg1(nth(2n, as))];
    } else {
      return null;
    }
  } else if (al_equal(o, "l.val.bits")) {
    const q = xaAirWproofLDef(fi, head(as));
    if (((!(q === null)) && al_truthy(xaAirWproofLoadOfP(fi, q, r)))) {
      return ["w", xaAirVOpArg1(nth(2n, xaAirInstArgs(q)))];
    } else {
      return null;
    }
  } else if ((h === null)) {
    return null;
  } else if ((al_equal(o, "l.and") &&
    al_truthy(xaAirWproofImmP(nth(1n, as), 7n)) &&
    al_equal(ho, "l.val.bits") &&
    al_equal(xaAirH2lVsRoot(head(xaAirInstArgs(h)), al_vec_ref(fi, 3n)), r))) {
    return ["tag"];
  } else if ((!(al_equal(ho, "l.load") && al_truthy(xaAirWproofLoadOfP(fi, h, r))))) {
    return null;
  } else if ((al_equal(o, "l.and") &&
    al_truthy(xaAirWproofImmP(nth(1n, as), 248n)) &&
    al_truthy(xaAirWproofImmP(nth(2n, xaAirInstArgs(h)), -5n)))) {
    return ["sub"];
  } else if ((al_equal(o, "l.shr") &&
    al_truthy(xaAirWproofImmP(nth(1n, as), 8n)) &&
    al_truthy(xaAirWproofImmP(nth(2n, xaAirInstArgs(h)), -5n)))) {
    return ["hsz"];
  } else if ((al_equal(o, "l.shl") &&
    al_truthy(xaAirWproofImmP(nth(1n, as), 3n)) &&
    al_truthy(xaAirWproofImmP(nth(2n, xaAirInstArgs(h)), 3n)))) {
    return ["cnt8"];
  } else {
    return null;
  }
}

