// [Alien pure view (ts) | 254 fns, 0 structs | 0 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Container kind of an inline FBIP slow-path routine (the cold callee of a fused update site), else nil. */
export function xaAirPwfRtKind(rtn: unknown): unknown {
  if ((!stringp(rtn))) {
    return null;
  } else if (al_equal(rtn, "rt_fbip_i64_vec_set")) {
    return sym("i64");
  } else if (al_equal(rtn, "rt_fbip_f64_vec_set")) {
    return sym("f64");
  } else if (al_equal(rtn, "rt_fbip_i32_vec_set")) {
    return sym("i32");
  } else if (al_equal(rtn, "rt_fbip_f32_vec_set")) {
    return sym("f32");
  } else if ((al_equal(rtn, "rt_fbip_u8_vec_set") ||
    al_equal(rtn, "rt_fbip_u8_vec_set_u16") ||
    al_equal(rtn, "rt_fbip_u8_vec_set_u32") ||
    al_equal(rtn, "rt_fbip_u8_vec_set_u56"))) {
    return sym("u8");
  } else if (al_truthy(stringEqAt(rtn, 0n, "rt_fbip_strbuf_push_"))) {
    return sym("strbuf");
  } else {
    return null;
  }
}

/** Header subtag (`header & 248`) of a container kind. */
export function xaAirPwfSubtag(k: unknown): unknown {
  if (al_eq(k, sym("f64"))) {
    return 56n;
  } else if (al_eq(k, sym("f32"))) {
    return 88n;
  } else if (al_eq(k, sym("i64"))) {
    return 136n;
  } else if (al_eq(k, sym("i32"))) {
    return 184n;
  } else if (al_eq(k, sym("u8"))) {
    return 248n;
  } else if (al_eq(k, sym("strbuf"))) {
    return 208n;
  } else {
    return -1n;
  }
}

/** Opcode string of an instruction (ops may be strings or symbols). */
export function xaAirPwfOp(ins: unknown): unknown {
  const o = xaAirInstOp(ins);
  if (stringp(o)) {
    return o;
  } else {
    return al_str(o);
  }
}

/** Single destination name of an instruction, else nil. */
export function xaAirPwfDst(ins: unknown): unknown {
  const ds = xaAirInstDsts(ins);
  if ((pairp(ds) && (tail(ds) === null))) {
    return xaAirVDstName(head(ds));
  } else {
    return null;
  }
}

/** SSA name of a `var` operand, else nil. */
export function xaAirPwfVar(op: unknown): unknown {
  if (al_eq(xaAirVOpTag(op), sym("var"))) {
    return xaAirVOpArg1(op);
  } else {
    return null;
  }
}

/** Strictly read-only pure/load op allowlist for `ro-fns` (zero stores, atomics, calls, allocs, or TC writes). */
export function xaAirPwfRoOpP(op: unknown): unknown {
  return (
    al_equal(op, "h.const")
      ? true
      : (
        al_equal(op, "h.refine")
          ? true
          : (
            al_equal(op, "l.add")
              ? true
              : (
                al_equal(op, "l.sub")
                  ? true
                  : (
                    al_equal(op, "l.mul")
                      ? true
                      : (
                        al_equal(op, "l.and")
                          ? true
                          : (
                            al_equal(op, "l.or")
                              ? true
                              : (
                                al_equal(op, "l.xor")
                                  ? true
                                  : (
                                    al_equal(op, "l.shl")
                                      ? true
                                      : (
                                        al_equal(op, "l.shr")
                                          ? true
                                          : (
                                            al_equal(op, "l.sar")
                                              ? true
                                              : (
                                                al_equal(op, "l.neg")
                                                  ? true
                                                  : (
                                                    al_equal(op, "l.not")
                                                      ? true
                                                      : (
                                                        al_equal(op, "l.add.ovf")
                                                          ? true
                                                          : (
                                                            al_equal(op, "l.sub.ovf")
                                                              ? true
                                                              : (
                                                                al_equal(op, "l.mul.ovf")
                                                                  ? true
                                                                  : (
                                                                    al_equal(op, "l.add.c")
                                                                      ? true
                                                                      : (
                                                                        al_equal(op, "l.sub.c")
                                                                          ? true
                                                                          : (
                                                                            al_equal(op, "l.mulh")
                                                                              ? true
                                                                              : (
                                                                                al_equal(op, "l.umulh")
                                                                                  ? true
                                                                                  : (
                                                                                    al_equal(op, "l.sdiv")
                                                                                      ? true
                                                                                      : (
                                                                                        al_equal(op, "l.srem")
                                                                                          ? true
                                                                                          : (
                                                                                            al_equal(op, "l.udiv")
                                                                                              ? true
                                                                                              : (
                                                                                                al_equal(op, "l.urem")
                                                                                                  ? true
                                                                                                  : (
                                                                                                    al_equal(op, "l.eq")
                                                                                                      ? true
                                                                                                      : (
                                                                                                        al_equal(op, "l.ne")
                                                                                                          ? true
                                                                                                          : (
                                                                                                            al_equal(op, "l.lt")
                                                                                                              ? true
                                                                                                              : (
                                                                                                                al_equal(op, "l.le")
                                                                                                                  ? true
                                                                                                                  : (
                                                                                                                    al_equal(op, "l.gt")
                                                                                                                      ? true
                                                                                                                      : (
                                                                                                                        al_equal(op, "l.ge")
                                                                                                                          ? true
                                                                                                                          : (
                                                                                                                            al_equal(op, "l.ult")
                                                                                                                              ? true
                                                                                                                              : (
                                                                                                                                al_equal(op, "l.ule")
                                                                                                                                  ? true
                                                                                                                                  : (
                                                                                                                                    al_equal(op, "l.ugt")
                                                                                                                                      ? true
                                                                                                                                      : (
                                                                                                                                        al_equal(op, "l.uge")
                                                                                                                                          ? true
                                                                                                                                          : (
                                                                                                                                            al_equal(op, "l.select")
                                                                                                                                              ? true
                                                                                                                                              : (
                                                                                                                                                al_equal(op, "l.copy")
                                                                                                                                                  ? true
                                                                                                                                                  : (
                                                                                                                                                    al_equal(op, "l.load")
                                                                                                                                                      ? true
                                                                                                                                                      : (
                                                                                                                                                        al_equal(op, "l.loadx")
                                                                                                                                                          ? true
                                                                                                                                                          : (
                                                                                                                                                            al_equal(op, "l.load.imm")
                                                                                                                                                              ? true
                                                                                                                                                              : (
                                                                                                                                                                al_equal(op, "l.tc.load")
                                                                                                                                                                  ? true
                                                                                                                                                                  : (
                                                                                                                                                                    al_equal(op, "l.cpu.has")
                                                                                                                                                                      ? true
                                                                                                                                                                      : (
                                                                                                                                                                        al_equal(op, "l.fix.word")
                                                                                                                                                                          ? true
                                                                                                                                                                          : (
                                                                                                                                                                            al_equal(op, "l.val.bits")
                                                                                                                                                                              ? true
                                                                                                                                                                              : (
                                                                                                                                                                                al_equal(op, "l.tag")
                                                                                                                                                                                  ? true
                                                                                                                                                                                  : (
                                                                                                                                                                                    al_equal(op, "l.untag")
                                                                                                                                                                                      ? true
                                                                                                                                                                                      : (
                                                                                                                                                                                        al_equal(op, "l.i64.to.ptr")
                                                                                                                                                                                          ? true
                                                                                                                                                                                          : (
                                                                                                                                                                                            al_equal(op, "l.ptr.to.i64")
                                                                                                                                                                                              ? true
                                                                                                                                                                                              : (
                                                                                                                                                                                                al_equal(op, "l.ptr.add")
                                                                                                                                                                                                  ? true
                                                                                                                                                                                                  : (
                                                                                                                                                                                                    al_equal(op, "l.trunc")
                                                                                                                                                                                                      ? true
                                                                                                                                                                                                      : (
                                                                                                                                                                                                        al_equal(op, "l.zext")
                                                                                                                                                                                                          ? true
                                                                                                                                                                                                          : (
                                                                                                                                                                                                            al_equal(op, "l.sext")
                                                                                                                                                                                                              ? true
                                                                                                                                                                                                              : (
                                                                                                                                                                                                                al_equal(op, "l.fadd")
                                                                                                                                                                                                                  ? true
                                                                                                                                                                                                                  : (
                                                                                                                                                                                                                    al_equal(op, "l.fsub")
                                                                                                                                                                                                                      ? true
                                                                                                                                                                                                                      : (
                                                                                                                                                                                                                        al_equal(op, "l.fmul")
                                                                                                                                                                                                                          ? true
                                                                                                                                                                                                                          : (
                                                                                                                                                                                                                            al_equal(op, "l.fdiv")
                                                                                                                                                                                                                              ? true
                                                                                                                                                                                                                              : (
                                                                                                                                                                                                                                al_equal(op, "l.fsqrt")
                                                                                                                                                                                                                                  ? true
                                                                                                                                                                                                                                  : (
                                                                                                                                                                                                                                    al_equal(op, "l.ffloor")
                                                                                                                                                                                                                                      ? true
                                                                                                                                                                                                                                      : (
                                                                                                                                                                                                                                        al_equal(op, "l.fceil")
                                                                                                                                                                                                                                          ? true
                                                                                                                                                                                                                                          : (
                                                                                                                                                                                                                                            al_equal(op, "l.ftrunc")
                                                                                                                                                                                                                                              ? true
                                                                                                                                                                                                                                              : (
                                                                                                                                                                                                                                                al_equal(op, "l.fma")
                                                                                                                                                                                                                                                  ? true
                                                                                                                                                                                                                                                  : (
                                                                                                                                                                                                                                                    al_equal(op, "l.fmsub")
                                                                                                                                                                                                                                                      ? true
                                                                                                                                                                                                                                                      : (
                                                                                                                                                                                                                                                        al_equal(op, "l.fmin")
                                                                                                                                                                                                                                                          ? true
                                                                                                                                                                                                                                                          : (
                                                                                                                                                                                                                                                            al_equal(op, "l.fmax")
                                                                                                                                                                                                                                                              ? true
                                                                                                                                                                                                                                                              : (
                                                                                                                                                                                                                                                                al_equal(op, "l.fcmp")
                                                                                                                                                                                                                                                                  ? true
                                                                                                                                                                                                                                                                  : (
                                                                                                                                                                                                                                                                    al_equal(op, "l.cvt.i64.f64")
                                                                                                                                                                                                                                                                      ? true
                                                                                                                                                                                                                                                                      : (
                                                                                                                                                                                                                                                                        al_equal(op, "l.cvt.f64.i64")
                                                                                                                                                                                                                                                                          ? true
                                                                                                                                                                                                                                                                          : (
                                                                                                                                                                                                                                                                            al_equal(op, "l.cvt.f32.f64")
                                                                                                                                                                                                                                                                              ? true
                                                                                                                                                                                                                                                                              : (
                                                                                                                                                                                                                                                                                al_equal(op, "l.cvt.f64.f32")
                                                                                                                                                                                                                                                                                  ? true
                                                                                                                                                                                                                                                                                  : (
                                                                                                                                                                                                                                                                                    al_equal(op, "l.bitcast")
                                                                                                                                                                                                                                                                                      ? true
                                                                                                                                                                                                                                                                                      : (
                                                                                                                                                                                                                                                                                        al_equal(op, "l.bits.f64")
                                                                                                                                                                                                                                                                                          ? true
                                                                                                                                                                                                                                                                                          : (
                                                                                                                                                                                                                                                                                            al_equal(op, "l.f64.bits")
                                                                                                                                                                                                                                                                                              ? true
                                                                                                                                                                                                                                                                                              : (
                                                                                                                                                                                                                                                                                                al_equal(op, "l.clz")
                                                                                                                                                                                                                                                                                                  ? true
                                                                                                                                                                                                                                                                                                  : (
                                                                                                                                                                                                                                                                                                    al_equal(op, "l.ctz")
                                                                                                                                                                                                                                                                                                      ? true
                                                                                                                                                                                                                                                                                                      : (
                                                                                                                                                                                                                                                                                                        al_equal(op, "l.popcnt")
                                                                                                                                                                                                                                                                                                          ? true
                                                                                                                                                                                                                                                                                                          : (
                                                                                                                                                                                                                                                                                                            al_equal(op, "l.bswap")
                                                                                                                                                                                                                                                                                                              ? true
                                                                                                                                                                                                                                                                                                              : (
                                                                                                                                                                                                                                                                                                                al_equal(op, "l.rotr32")
                                                                                                                                                                                                                                                                                                                  ? true
                                                                                                                                                                                                                                                                                                                  : (
                                                                                                                                                                                                                                                                                                                    al_equal(op, "l.nop")
                                                                                                                                                                                                                                                                                                                      ? true
                                                                                                                                                                                                                                                                                                                      : (
                                                                                                                                                                                                                                                                                                                        (al_len(op) >= 2n)
                                                                                                                                                                                                                                                                                                                          ? (
                                                                                                                                                                                                                                                                                                                            al_truthy(stringEqAt(op, 0n, "v."))
                                                                                                                                                                                                                                                                                                                              ? (
                                                                                                                                                                                                                                                                                                                                al_equal(op, "v.load") ||
                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                  al_equal(op, "v.add") ||
                                                                                                                                                                                                                                                                                                                                  (
                                                                                                                                                                                                                                                                                                                                    al_equal(op, "v.sub") ||
                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                      al_equal(op, "v.mul") ||
                                                                                                                                                                                                                                                                                                                                      (
                                                                                                                                                                                                                                                                                                                                        al_equal(op, "v.div") ||
                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.sqrt") ||
                                                                                                                                                                                                                                                                                                                                          (
                                                                                                                                                                                                                                                                                                                                            al_equal(op, "v.min") ||
                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                              al_equal(op, "v.max") ||
                                                                                                                                                                                                                                                                                                                                              (
                                                                                                                                                                                                                                                                                                                                                al_equal(op, "v.or") ||
                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                  al_equal(op, "v.and") ||
                                                                                                                                                                                                                                                                                                                                                  (
                                                                                                                                                                                                                                                                                                                                                    al_equal(op, "v.xor") ||
                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                      al_equal(op, "v.fma") ||
                                                                                                                                                                                                                                                                                                                                                      (
                                                                                                                                                                                                                                                                                                                                                        al_equal(op, "v.sdot") ||
                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.f16.widen") ||
                                                                                                                                                                                                                                                                                                                                                          (
                                                                                                                                                                                                                                                                                                                                                            al_equal(op, "v.f16.narrow") ||
                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                              al_equal(op, "v.broadcast") ||
                                                                                                                                                                                                                                                                                                                                                              (
                                                                                                                                                                                                                                                                                                                                                                al_equal(op, "v.pack") ||
                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                  al_equal(op, "v.packh") ||
                                                                                                                                                                                                                                                                                                                                                                  (
                                                                                                                                                                                                                                                                                                                                                                    al_equal(op, "v.cmpeq") ||
                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                      al_equal(op, "v.cmpgt") ||
                                                                                                                                                                                                                                                                                                                                                                      (
                                                                                                                                                                                                                                                                                                                                                                        al_equal(op, "v.movemask") ||
                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                          al_equal(op, "v.reduce") ||
                                                                                                                                                                                                                                                                                                                                                                          (al_equal(op, "v.widen") || (al_equal(op, "v.extract") || al_equal(op, "v.zeroupper")))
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
                                                                                                                                                                                                                                                                                                                              : null
                                                                                                                                                                                                                                                                                                                          )
                                                                                                                                                                                                                                                                                                                          : null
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

/**
 * Instructions that leave every proof intact: pure value computation, loads (including thread-context reads),
 * plain stores and the inline ownership probes. Nothing here calls, allocates, reaches a GC safepoint, changes the
 * thread context or an arena, or returns abnormally except by a noreturn trap.
 */
export function xaAirPwfSafeOpP(op: unknown): unknown {
  return al_or(
    xaAirPwfRoOpP(op),
    () => (al_equal(op, "l.store") || (al_equal(op, "l.storex") || al_equal(op, "v.store")))
  );
}

/** True when instruction `ins` keeps every proof: an allowlisted op, or one of the inline TC-window probes. */
export function xaAirPwfSafeInstP(ins: unknown): unknown {
  const op = xaAirPwfOp(ins);
  if (al_equal(op, "call.rt")) {
    const rtn = xaAirVCalleeName(xaAirInstArgs(ins));
    const na = xaListLen(xaAirInstArgs(ins));
    return (
      (al_bool((na === 1n)) && al_equal(rtn, "rt_w1d_hash_seed")) ||
      (
        (
          al_bool((na === 2n)) &&
          (
            al_equal(rtn, "rt_w1d_vec_writable") ||
            (
              al_equal(rtn, "rt_w1d_in_nursery") ||
              (
                al_equal(rtn, "rt_b_i64_vec_len") ||
                (
                  al_equal(rtn, "rt_b_i32_vec_len") ||
                  (
                    al_equal(rtn, "rt_b_f64_vec_len") ||
                    (al_equal(rtn, "rt_b_f32_vec_len") || al_equal(rtn, "rt_b_u8_vec_len"))
                  )
                )
              )
            )
          )
        ) ||
        (
          al_bool((na === 3n)) &&
          (al_equal(rtn, "rt_b_i32_vec_ref") || al_equal(rtn, "rt_b_u8_vec_ref"))
        )
      )
    );
  } else {
    return xaAirPwfSafeOpP(op);
  }
}

/**
 * Count every `var` use in an operand worklist `stk` into map `m` (nested block-reference arguments, switch arms
 * and any other list form included, so a count is never low).
 */
export function xaAirPwfUseStk(stk: unknown, m: unknown): unknown {
  if ((stk === null)) {
    return m;
  } else {
    const o = head(stk);
    if ((!pairp(o))) {
      return xaAirPwfUseStk(tail(stk), m);
    } else if ((al_eq(head(o), sym("var")) && pairp(tail(o)))) {
      return xaAirPwfUseStk(tail(stk), xaObjWasmPpInc(m, nth(1n, o)));
    } else {
      return xaAirPwfUseStk(xaAppendFast(o, tail(stk)), m);
    }
  }
}

/** Use counts of the instructions `i..n-1` of one block into map `m`. */
export function xaAirPwfUseInsts(insts: unknown, i: unknown, n: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    return xaAirPwfUseInsts(insts, al_wrap((i + 1n)), n, xaAirPwfUseStk(xaAirInstArgs(xaAirVInstAt(insts, i)), m));
  }
}

/** Use counts (instruction and terminator operands) of the blocks `b..nb-1` into map `m`. */
export function xaAirPwfUses(blocks: unknown, b: unknown, nb: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const m1 = xaAirPwfUseInsts(insts, 0n, xaAirVNinsts(insts), m);
    const term = xaAirBlkTerm(blk);
    return xaAirPwfUses(blocks, al_wrap((b + 1n)), nb, ((term === null) ? m1 : xaAirPwfUseStk(xaAirTermArgs(term), m1)));
  }
}

/** Map every instruction destination of the blocks `b..nb-1` to `(block-index . instruction)`. */
export function xaAirPwfDefs(blocks: unknown, b: unknown, nb: unknown, insts: unknown, i: unknown, m: unknown): unknown {
  if ((i < xaAirVNinsts(insts))) {
    const ins = xaAirVInstAt(insts, i);
    const d = xaAirPwfDst(ins);
    return xaAirPwfDefs(blocks, b, nb, insts, al_wrap((i + 1n)), ((d === null) ? m : mapPut(m, d, cons(al_wrap((b - 1n)), ins))));
  } else if ((b >= nb)) {
    return m;
  } else {
    return xaAirPwfDefs(blocks, al_wrap((b + 1n)), nb, xaAirBlkInsts(al_vec_ref(blocks, b)), 0n, m);
  }
}

/** Defining instruction of the SSA name in operand `op` when its opcode is `want`, else nil. */
export function xaAirPwfDefOf(op: unknown, want: unknown, defs: unknown): unknown {
  const n = xaAirPwfVar(op);
  const d = ((n === null) ? null : (defs.get(n) ?? null));
  if ((pairp(d) && al_equal(xaAirPwfOp(tail(d)), want))) {
    return tail(d);
  } else {
    return null;
  }
}

/**
 * Record every `blk-ref` target named anywhere in operand worklist `stk` as irregular (reached by a transfer this
 * pass does not model, so it never carries a proof).
 */
export function xaAirPwfIrrStk(stk: unknown, blkidx: unknown, m: unknown): unknown {
  if ((stk === null)) {
    return m;
  } else {
    const o = head(stk);
    if ((!pairp(o))) {
      return xaAirPwfIrrStk(tail(stk), blkidx, m);
    } else if (al_eq(head(o), sym("blk-ref"))) {
      const t0 = (blkidx.get(xaAirVOpArg1(o)) ?? null);
      return xaAirPwfIrrStk(cons(nth(2n, o), tail(stk)), blkidx, ((t0 === null) ? m : mapPut(m, t0, true)));
    } else {
      return xaAirPwfIrrStk(xaAppendFast(o, tail(stk)), blkidx, m);
    }
  }
}

/** Regular `jump`/`br` edges of block `b` as `(target-index arm args)` (arm 0 = jump, 1/2 = br true/false), or nil. */
export function xaAirPwfEdges(term: unknown, b: unknown, blkidx: unknown): unknown {
  const top = ((term === null) ? "" : al_str(xaAirTermOp(term)));
  const targs = ((term === null) ? null : xaAirTermArgs(term));
  if ((al_equal(top, "jump") &&
    pairp(targs) &&
    (tail(targs) === null) &&
    al_eq(xaAirVOpTag(head(targs)), sym("blk-ref")))) {
    return [[(blkidx.get(xaAirVOpArg1(head(targs))) ?? null), 0n, xaAirVOpArg2(head(targs))]];
  } else if ((al_equal(top, "br") &&
    (xaListLen(targs) === 3n) &&
    al_eq(xaAirVOpTag(nth(1n, targs)), sym("blk-ref")) &&
    al_eq(xaAirVOpTag(nth(2n, targs)), sym("blk-ref")))) {
    return [
      [(blkidx.get(xaAirVOpArg1(nth(1n, targs))) ?? null), 1n, xaAirVOpArg2(nth(1n, targs))],
      [(blkidx.get(xaAirVOpArg1(nth(2n, targs))) ?? null), 2n, xaAirVOpArg2(nth(2n, targs))]
    ];
  } else {
    return null;
  }
}

/** Add the regular in-edges of block `b` (`edges`) to predecessor map `pm` (target -> list of `(pred arm args)`). */
export function xaAirPwfAddPreds(edges: unknown, b: unknown, pm: unknown): unknown {
  if ((edges === null)) {
    return pm;
  } else {
    const e = head(edges);
    const tg = nth(0n, e);
    const old = (pm.get(tg) ?? null);
    return xaAirPwfAddPreds(tail(edges), b, (
      (tg === null)
        ? pm
        : mapPut(pm, tg, cons([b, nth(1n, e), nth(2n, e)], ((old === null) ? null : old)))
    ));
  }
}

/**
 * Edges of a `switch` terminator `term` as `(target-index arm args)`, one per `sw-arm` and one for the default in
 * operand order (arms 3, 4, ..., so a switch edge is never a site's in-place arm 1), or nil when an operand after the
 * scrutinee is not a `sw-arm` or `blk-ref` of a known block.
 */
export function xaAirPwfSwEdges(term: unknown, blkidx: unknown): unknown {
  if (((!(term === null)) &&
    al_equal(al_str(xaAirTermOp(term)), "switch") &&
    pairp(xaAirTermArgs(term)))) {
    return xaAirPwfSwOps(tail(xaAirTermArgs(term)), 3n, blkidx, null);
  } else {
    return null;
  }
}

/** Switch edges of the target operands `ops`, numbered from arm `k` (see xa-air-pwf-sw-edges). */
export function xaAirPwfSwOps(ops: unknown, k: unknown, blkidx: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const o = head(ops);
    const r = ((!pairp(o)) ? null : (al_eq(xaAirVOpTag(o), sym("blk-ref")) ? o : ((al_eq(xaAirVOpTag(o), sym("sw-arm")) &&
      pairp(tail(o)) &&
      pairp(tail(tail(o))) &&
      pairp(nth(2n, o)) &&
      al_eq(xaAirVOpTag(nth(2n, o)), sym("blk-ref"))) ? nth(2n, o) : null)));
    const tg = ((r === null) ? null : (blkidx.get(xaAirVOpArg1(r)) ?? null));
    if ((tg === null)) {
      return null;
    } else {
      return xaAirPwfSwOps(tail(ops), al_wrap((k + 1n)), blkidx, cons([tg, k, xaAirVOpArg2(r)], acc));
    }
  }
}

/** True when some in-edge of `es` is a switch edge (arm 3 or more). */
export function xaAirPwfSwInP(es: unknown): unknown {
  if ((es === null)) {
    return null;
  } else if ((nth(1n, head(es)) >= 3n)) {
    return true;
  } else {
    return xaAirPwfSwInP(tail(es));
  }
}

/** True when every in-edge of `es` is a switch edge from block `s`. */
export function xaAirPwfOneSwP(es: unknown, s: unknown): unknown {
  if ((es === null)) {
    return true;
  } else if (((nth(0n, head(es)) === s) && (nth(1n, head(es)) >= 3n))) {
    return xaAirPwfOneSwP(tail(es), s);
  } else {
    return null;
  }
}

/**
 * Irregular set `irr` with each block of `ks` (predecessor map `pm`) that a switch edge enters added, unless all its
 * in-edges are switch edges of one block and it has no parameters. Such a target sees only that block's exit state on
 * every in-edge, so its join never makes a flag and the rewrite never has to touch a `switch` terminator.
 */
export function xaAirPwfSwIrr(ks: unknown, pm: unknown, blocks: unknown, irr: unknown): unknown {
  if ((ks === null)) {
    return irr;
  } else {
    const es = (pm.get(head(ks)) ?? null);
    return xaAirPwfSwIrr(tail(ks), pm, blocks, (
      (al_truthy(xaAirPwfSwInP(es)) &&
        (!((xaAirBlkParams(al_vec_ref(blocks, head(ks))) === null) &&
          al_truthy(xaAirPwfOneSwP(es, nth(0n, head(es)))))))
        ? mapPut(irr, head(ks), true)
        : irr
    ));
  }
}

/**
 * Predecessor map and irregular-target set of the blocks `b..nb-1`: `(preds . irregular)`. Instruction operands that
 * name blocks (case dispatch, catch entry) and terminators other than `jump`, `br` and `switch` make their targets
 * irregular, and so does a switch edge into a block with parameters or another predecessor (xa-air-pwf-sw-irr).
 */
export function xaAirPwfCfg(blocks: unknown, b: unknown, nb: unknown, blkidx: unknown, pm: unknown, irr: unknown): unknown {
  if ((b >= nb)) {
    return cons(pm, xaAirPwfSwIrr(mapKeys(pm), pm, blocks, irr));
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const edges = xaAirPwfEdges(term, b, blkidx);
    const sw = (((term === null) || pairp(edges)) ? null : xaAirPwfSwEdges(term, blkidx));
    const irr1 = xaAirPwfIrrInsts(insts, 0n, xaAirVNinsts(insts), blkidx, irr);
    const irr2 = (
      ((term === null) || pairp(edges) || pairp(sw))
        ? irr1
        : xaAirPwfIrrStk(xaAirTermArgs(term), blkidx, irr1)
    );
    return xaAirPwfCfg(blocks, al_wrap((b + 1n)), nb, blkidx, xaAirPwfAddPreds((pairp(edges) ? edges : sw), b, pm), irr2);
  }
}

/** Irregular targets named by the instruction operands `i..n-1` of one block. */
export function xaAirPwfIrrInsts(insts: unknown, i: unknown, n: unknown, blkidx: unknown, irr: unknown): unknown {
  if ((i >= n)) {
    return irr;
  } else {
    return xaAirPwfIrrInsts(insts, al_wrap((i + 1n)), n, blkidx, xaAirPwfIrrStk(xaAirInstArgs(xaAirVInstAt(insts, i)), blkidx, irr));
  }
}

/** The only `(pred arm args)` in-edge of block `b`, else nil. */
export function xaAirPwfSolePred(preds: unknown, b: unknown): unknown {
  const ps = (preds.get(b) ?? null);
  if ((pairp(ps) && (tail(ps) === null))) {
    return head(ps);
  } else {
    return null;
  }
}

/**
 * Condition SSA name of block `blk`'s `br` when its true arm and its false arm (to block `fname`) carry no
 * arguments, else nil.
 */
export function xaAirPwfBrCond(blk: unknown, fname: unknown): unknown {
  const term = xaAirBlkTerm(blk);
  const targs = ((term === null) ? null : xaAirTermArgs(term));
  if (((!(term === null)) &&
    al_equal(al_str(xaAirTermOp(term)), "br") &&
    (xaListLen(targs) === 3n) &&
    al_eq(xaAirVOpTag(nth(1n, targs)), sym("blk-ref")) &&
    al_eq(xaAirVOpTag(nth(2n, targs)), sym("blk-ref")) &&
    (xaAirVOpArg2(nth(1n, targs)) === null) &&
    (xaAirVOpArg2(nth(2n, targs)) === null) &&
    al_equal(xaAirVOpArg1(nth(2n, targs)), fname))) {
    return xaAirPwfVar(nth(0n, targs));
  } else {
    return null;
  }
}

/** True when block `blk` ends in the update's `sandbox != 2` check: `br (l.ne (l.tc.load sandbox) 2) _ FAIL`. */
export function xaAirPwfSbCheckP(blk: unknown, fname: unknown, defs: unknown): unknown {
  const c = xaAirPwfBrCond(blk, fname);
  const ne = ((c === null) ? null : xaAirPwfDefOf([sym("var"), c], "l.ne", defs));
  const nargs = ((ne === null) ? null : xaAirInstArgs(ne));
  const ld = (
    ((xaListLen(nargs) === 2n) && al_truthy(xaAirOptLicmSinkImmIsP(nth(1n, nargs), 2n)))
      ? xaAirPwfDefOf(nth(0n, nargs), "l.tc.load", defs)
      : null
  );
  const largs = ((ld === null) ? null : xaAirInstArgs(ld));
  return (
    al_bool((xaListLen(largs) === 2n)) &&
    (
      al_eq(xaAirVOpTag(nth(0n, largs)), sym("imm-type")) &&
      (
        al_equal(al_str(xaAirVOpArg1(nth(0n, largs))), "i64") &&
        (
          al_eq(xaAirVOpTag(nth(1n, largs)), sym("imm-sym")) &&
          al_equal(al_str(xaAirVOpArg1(nth(1n, largs))), "sandbox")
        )
      )
    )
  );
}

/**
 * True when block `blk` is one of the two subtag guards on `v` of `xa-air-h2l-emit-subtag-guard`, branching to FAIL
 * otherwise: `which` 'tag is `((l.val.bits v) & 7) == 5`, 'sub is `((l.load i64 v -5) & 248) == want`.
 */
export function xaAirPwfGuardP(blk: unknown, fname: unknown, v: unknown, which: unknown, want: unknown, defs: unknown): unknown {
  const c = xaAirPwfBrCond(blk, fname);
  const eqIns = ((c === null) ? null : xaAirPwfDefOf([sym("var"), c], "l.eq", defs));
  const eargs = ((eqIns === null) ? null : xaAirInstArgs(eqIns));
  const andIns = (
    ((xaListLen(eargs) === 2n) && al_truthy(xaAirOptLicmSinkImmIsP(nth(1n, eargs), want)))
      ? xaAirPwfDefOf(nth(0n, eargs), "l.and", defs)
      : null
  );
  const aargs = ((andIns === null) ? null : xaAirInstArgs(andIns));
  const src = (
    ((xaListLen(aargs) === 2n) &&
      al_truthy(xaAirOptLicmSinkImmIsP(nth(1n, aargs), (al_eq(which, sym("tag")) ? 7n : 248n))))
      ? xaAirPwfDefOf(nth(0n, aargs), (al_eq(which, sym("tag")) ? "l.val.bits" : "l.load"), defs)
      : null
  );
  const sargs = ((src === null) ? null : xaAirInstArgs(src));
  if ((src === null)) {
    return null;
  } else if (al_eq(which, sym("tag"))) {
    return al_equal(xaAirPwfVar(nth(0n, sargs)), v);
  } else {
    return (
      (xaListLen(sargs) === 3n)
        ? (al_equal(xaAirPwfVar(nth(1n, sargs)), v) ? xaAirOptLicmSinkImmIsP(nth(2n, sargs), -5n) : null)
        : null
    );
  }
}

/** Container kind of the update whose cold block `blk` calls an inline FBIP routine on `v`, else nil. */
export function xaAirPwfFailKind(insts: unknown, i: unknown, n: unknown, v: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const args = xaAirInstArgs(ins);
    const k = (al_equal(xaAirPwfOp(ins), "call.rt") ? xaAirPwfRtKind(xaAirVCalleeName(args)) : null);
    if (((!(k === null)) && pairp(tail(args)) && al_equal(xaAirPwfVar(nth(1n, args)), v))) {
      return k;
    } else {
      return xaAirPwfFailKind(insts, al_wrap((i + 1n)), n, v);
    }
  }
}

/** Pure guard computations the rewrite may skip (it never skips a store, call or trapping op). */
export function xaAirPwfSkipOpP(ins: unknown): unknown {
  const op = xaAirPwfOp(ins);
  return (
    al_equal(op, "l.val.bits") ||
    (
      al_equal(op, "l.and") ||
      (
        al_equal(op, "l.eq") ||
        (
          al_equal(op, "l.ne") ||
          (
            al_equal(op, "l.load") ||
            (
              al_equal(op, "l.sub") ||
              (
                al_equal(op, "h.const") ||
                (
                  al_equal(op, "call.rt") &&
                  al_equal(xaAirVCalleeName(xaAirInstArgs(ins)), "rt_w1d_vec_writable")
                )
              )
            )
          )
        )
      )
    )
  );
}

/**
 * True when every instruction `i..n-1` of a skipped block is a pure guard computation whose value is used only
 * inside the skipped blocks (`uses` counts the whole function, `lu` the skipped blocks).
 */
export function xaAirPwfSkipInstsOkP(insts: unknown, i: unknown, n: unknown, uses: unknown, lu: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const d = xaAirPwfDst(ins);
    return (
      al_truthy(xaAirPwfSkipOpP(ins))
        ? (
          (!(d === null))
            ? (
              al_equal((uses.get(d) ?? null), (lu.get(d) ?? null))
                ? xaAirPwfSkipInstsOkP(insts, al_wrap((i + 1n)), n, uses, lu)
                : null
            )
            : null
        )
        : null
    );
  }
}

/** Use counts restricted to the blocks `bs` (instructions and terminators). */
export function xaAirPwfLocalUses(blocks: unknown, bs: unknown, m: unknown): unknown {
  if ((bs === null)) {
    return m;
  } else {
    const blk = al_vec_ref(blocks, head(bs));
    const insts = xaAirBlkInsts(blk);
    const m1 = xaAirPwfUseInsts(insts, 0n, xaAirVNinsts(insts), m);
    return xaAirPwfLocalUses(blocks, tail(bs), xaAirPwfUseStk(xaAirTermArgs(xaAirBlkTerm(blk)), m1));
  }
}

/** True when every block of `bs` passes `xa-air-pwf-skip-insts-ok-p`. */
export function xaAirPwfSkipOkP(blocks: unknown, bs: unknown, uses: unknown, lu: unknown): unknown {
  if ((bs === null)) {
    return true;
  } else if (al_truthy((() => {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, head(bs)));
    return xaAirPwfSkipInstsOkP(insts, 0n, xaAirVNinsts(insts), uses, lu);
  })())) {
    return xaAirPwfSkipOkP(blocks, tail(bs), uses, lu);
  } else {
    return null;
  }
}

/**
 * Walk back from the probe block W through its subtag guards on `v` (when present) to the block H whose `br` checks
 * `sandbox != 2`: every hop is a sole in-edge on a guard's true arm and every false arm reaches FAIL. Returns the
 * site `(h w p f v kind guards)` when the skipped blocks are clean, else nil.
 */
export function xaAirPwfSiteH(blocks: unknown, w: unknown, p: unknown, f: unknown, v: unknown, kind: unknown, preds: unknown, defs: unknown, uses: unknown): unknown {
  const fname = xaAirBlkName(al_vec_ref(blocks, f));
  const e1 = xaAirPwfSolePred(preds, w);
  const x = ((pairp(e1) && (nth(1n, e1) === 1n)) ? nth(0n, e1) : null);
  const subP = (
    (!(x === null))
      ? xaAirPwfGuardP(al_vec_ref(blocks, x), fname, v, sym("sub"), xaAirPwfSubtag(kind), defs)
      : null
  );
  const e2 = (al_truthy(subP) ? xaAirPwfSolePred(preds, x) : null);
  const g1 = (
    (pairp(e2) &&
      (nth(1n, e2) === 1n) &&
      al_truthy(xaAirPwfGuardP(al_vec_ref(blocks, nth(0n, e2)), fname, v, sym("tag"), 5n, defs)))
      ? nth(0n, e2)
      : null
  );
  const e3 = ((g1 === null) ? null : xaAirPwfSolePred(preds, g1));
  const h = ((x === null) ? null : ((!al_truthy(subP)) ? (al_truthy(xaAirPwfSbCheckP(al_vec_ref(blocks, x), fname, defs)) ? x : null) : ((pairp(e3) &&
    (nth(1n, e3) === 1n) &&
    al_truthy(xaAirPwfSbCheckP(al_vec_ref(blocks, nth(0n, e3)), fname, defs))) ? nth(0n, e3) : null)));
  const guards = (al_truthy(subP) ? [g1, x] : null);
  const skip = cons(w, guards);
  if (((!(h === null)) &&
    (!(h === w)) &&
    (!(h === p)) &&
    al_truthy(xaAirPwfSkipOkP(blocks, skip, uses, xaAirPwfLocalUses(blocks, skip, new Map()))))) {
    return [h, w, p, f, v, kind, guards];
  } else {
    return null;
  }
}

/**
 * Update site whose ownership probe ends block `w`: its last two instructions are `own = rt_w1d_vec_writable(obj)`,
 * `c = own != 0` and its `br c P FAIL` reaches the in-place block P (W its sole predecessor) and the cold FAIL block
 * that calls the update's FBIP routine on the same container. Returns the site record, else nil.
 */
export function xaAirPwfSite(blocks: unknown, w: unknown, preds: unknown, defs: unknown, uses: unknown, blkidx: unknown): unknown {
  const blk = al_vec_ref(blocks, w);
  const insts = xaAirBlkInsts(blk);
  const ni = xaAirVNinsts(insts);
  const term = xaAirBlkTerm(blk);
  const targs = ((term === null) ? null : xaAirTermArgs(term));
  const brP = (
    al_bool((ni >= 2n)) &&
    (
      al_equal(al_str(xaAirTermOp(term)), "br") &&
      (
        al_bool((xaListLen(targs) === 3n)) &&
        (
          al_eq(xaAirVOpTag(nth(1n, targs)), sym("blk-ref")) &&
          al_eq(xaAirVOpTag(nth(2n, targs)), sym("blk-ref"))
        )
      )
    )
  );
  const ownIns = (al_truthy(brP) ? xaAirVInstAt(insts, al_wrap((ni - 2n))) : null);
  const tstIns = (al_truthy(brP) ? xaAirVInstAt(insts, al_wrap((ni - 1n))) : null);
  const oargs = (al_truthy(brP) ? xaAirInstArgs(ownIns) : null);
  const targs2 = (al_truthy(brP) ? xaAirInstArgs(tstIns) : null);
  const probeP = (
    al_truthy(brP)
      ? (
        al_equal(xaAirPwfOp(ownIns), "call.rt")
          ? (
            (xaListLen(oargs) === 2n)
              ? (
                al_equal(xaAirVCalleeName(oargs), "rt_w1d_vec_writable")
                  ? (
                    al_equal(xaAirPwfOp(tstIns), "l.ne")
                      ? (
                        (xaListLen(targs2) === 2n)
                          ? (
                            al_equal(xaAirPwfVar(nth(0n, targs2)), xaAirPwfDst(ownIns))
                              ? (
                                al_truthy(xaAirOptLicmSinkImmIsP(nth(1n, targs2), 0n))
                                  ? al_equal(xaAirPwfVar(nth(0n, targs)), xaAirPwfDst(tstIns))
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
  const subIns = (al_truthy(probeP) ? xaAirPwfDefOf(nth(1n, oargs), "l.sub", defs) : null);
  const sargs = ((subIns === null) ? null : xaAirInstArgs(subIns));
  const vbIns = (
    ((xaListLen(sargs) === 2n) && al_truthy(xaAirOptLicmSinkImmIsP(nth(1n, sargs), 5n)))
      ? xaAirPwfDefOf(nth(0n, sargs), "l.val.bits", defs)
      : null
  );
  const v = ((vbIns === null) ? null : xaAirPwfVar(head(xaAirInstArgs(vbIns))));
  const p = ((v === null) ? null : (blkidx.get(xaAirVOpArg1(nth(1n, targs))) ?? null));
  const f = ((v === null) ? null : (blkidx.get(xaAirVOpArg1(nth(2n, targs))) ?? null));
  const fins = ((f === null) ? null : xaAirBlkInsts(al_vec_ref(blocks, f)));
  const kind = ((f === null) ? null : xaAirPwfFailKind(fins, 0n, xaAirVNinsts(fins), v));
  const pe = ((kind === null) ? null : xaAirPwfSolePred(preds, p));
  if ((pairp(pe) &&
    (nth(0n, pe) === w) &&
    (!(p === f)) &&
    (xaAirVOpArg2(nth(1n, targs)) === null) &&
    (xaAirVOpArg2(nth(2n, targs)) === null) &&
    (xaAirBlkParams(al_vec_ref(blocks, p)) === null))) {
    return xaAirPwfSiteH(blocks, w, p, f, v, kind, preds, defs, uses);
  } else {
    return null;
  }
}

/** Update sites of the blocks `b..nb-1` (see `xa-air-pwf-site`). */
export function xaAirPwfSites(blocks: unknown, b: unknown, nb: unknown, preds: unknown, defs: unknown, uses: unknown, blkidx: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const s = xaAirPwfSite(blocks, b, preds, defs, uses, blkidx);
    return xaAirPwfSites(blocks, al_wrap((b + 1n)), nb, preds, defs, uses, blkidx, ((s === null) ? acc : cons(s, acc)));
  }
}

/** True when some block of `b..nb-1` ends with an ownership probe and its test (the cheap pre-screen). */
export function xaAirPwfAnyProbeP(blocks: unknown, b: unknown, nb: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    const n = xaAirVNinsts(insts);
    const ins = ((n >= 2n) ? xaAirVInstAt(insts, al_wrap((n - 2n))) : null);
    if (((!(ins === null)) &&
      al_equal(xaAirPwfOp(ins), "call.rt") &&
      al_equal(xaAirVCalleeName(xaAirInstArgs(ins)), "rt_w1d_vec_writable"))) {
      return true;
    } else {
      return xaAirPwfAnyProbeP(blocks, al_wrap((b + 1n)), nb);
    }
  }
}

/**
 * True when instruction `ins` keeps every proof: an allowlisted op, an inline TC-window probe, or a direct
 * call to a strictly read-only zero-store zero-alloc leaf function in `ro-fns` (which cannot alter sandbox,
 * arena depth, GC state, or any object header/address).
 */
export function xaAirPwfSafeInstRoP(ins: unknown, roFns: unknown): unknown {
  const op = xaAirPwfOp(ins);
  if ((al_equal(op, "call") && (!(roFns === null)))) {
    const args = xaAirInstArgs(ins);
    return (
      pairp(args) &&
      (
        al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
        al_bool(roFns.has(al_str(xaAirVOpArg1(head(args)))))
      )
    );
  } else {
    return xaAirPwfSafeInstP(ins);
  }
}

/** Collect module functions that are transitively strictly read-only zero-store zero-alloc (`ro-fns`). */
export function xaAirPwfRoFns(fns: unknown, acc: unknown): unknown {
  const _ = acc;
  return xaAirPwfRoFnsGfp(fns);
}

/**
 * Exit proofs of a block from its entry proofs: any instruction outside the allowlist drops them all (proofs are only
 * ever added on edges, so the walk can stop there), and an allowlisted one drops any proof of the name it defines.
 */
export function xaAirPwfXfer(insts: unknown, i: unknown, n: unknown, st: unknown, roFns: unknown): unknown {
  if ((i >= n)) {
    return st;
  } else if (al_truthy(xaAirPwfSafeInstRoP(xaAirVInstAt(insts, i), roFns))) {
    return xaAirPwfXfer(insts, al_wrap((i + 1n)), n, xaAirPwfKill(st, xaAirPwfDst(xaAirVInstAt(insts, i))), roFns);
  } else {
    return new Map();
  }
}

/** Proofs `st` without any proof of the SSA name `k` (a name being bound anew). */
export function xaAirPwfKill(st: unknown, k: unknown): unknown {
  if (((!(k === null)) && st.has(k))) {
    return mapDel(st, k);
  } else {
    return st;
  }
}

/**
 * Proofs on the in-edge `(pred arm args)`: the predecessor's exit proofs, plus the site container proven of its kind
 * on the in-place (true) arm of a site's probe block.
 */
export function xaAirPwfEdgeSt(e: unknown, exits: unknown, wsite: unknown): unknown {
  const p = nth(0n, e);
  const st = (exits.get(p) ?? null);
  const site = (wsite.get(p) ?? null);
  if ((st === null)) {
    return new Map();
  } else if ((pairp(site) && (nth(1n, e) === 1n))) {
    return mapPut(st, nth(4n, site), cons(nth(5n, site), true));
  } else {
    return st;
  }
}

/** Edge states of the in-edges `es`, in order. */
export function xaAirPwfEdgeSts(es: unknown, exits: unknown, wsite: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return reverse(acc);
  } else {
    return xaAirPwfEdgeSts(tail(es), exits, wsite, cons(xaAirPwfEdgeSt(head(es), exits, wsite), acc));
  }
}

/** True when every edge state of `sts` maps key `k` to proof `pv`. */
export function xaAirPwfAllSameP(sts: unknown, k: unknown, pv: unknown): unknown {
  if ((sts === null)) {
    return true;
  } else if (al_equal((head(sts).get(k) ?? null), pv)) {
    return xaAirPwfAllSameP(tail(sts), k, pv);
  } else {
    return null;
  }
}

/** Keys of `ks` whose proof in `st0` is identical in every other edge state `sts`, added to `acc`. */
export function xaAirPwfMeetKeys(ks: unknown, st0: unknown, sts: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    return xaAirPwfMeetKeys(tail(ks), st0, sts, (
      al_truthy(xaAirPwfAllSameP(sts, k, (st0.get(k) ?? null)))
        ? mapPut(acc, k, (st0.get(k) ?? null))
        : acc
    ));
  }
}

/**
 * Proof on in-edge `e` (edge state `st`) of the join value `j`: argument `j` of the edge for a parameter index (only
 * `var` arguments carry one), the value itself for an SSA name that flows into the join unchanged.
 */
export function xaAirPwfArgProof(e: unknown, j: unknown, st: unknown): unknown {
  if (stringp(j)) {
    return (st.get(j) ?? null);
  } else {
    const a = nth(j, nth(2n, e));
    if (al_eq(xaAirVOpTag(a), sym("var"))) {
      return (st.get(xaAirVOpArg1(a)) ?? null);
    } else {
      return null;
    }
  }
}

/**
 * Mode of a join value (`xa-air-pwf-arg-proof`) from its per-edge proofs: `(yes kind)` when proven of one kind on every edge,
 * `(flag kind)` when proven or flagged of one kind on some edges, else nil.
 */
export function xaAirPwfParamMode(es: unknown, sts: unknown, j: unknown, kind: unknown, allYes: unknown, any: unknown): unknown {
  if ((es === null)) {
    if ((al_truthy(any) && al_truthy(allYes))) {
      return [sym("yes"), kind];
    } else if (al_truthy(any)) {
      return [sym("flag"), kind];
    } else {
      return null;
    }
  } else {
    const pf = xaAirPwfArgProof(head(es), j, head(sts));
    if ((pf === null)) {
      return xaAirPwfParamMode(tail(es), tail(sts), j, kind, null, any);
    } else if ((al_truthy(any) && (!(al_eq(head(pf), kind))))) {
      return null;
    } else {
      return xaAirPwfParamMode(tail(es), tail(sts), j, head(pf), (al_truthy(allYes) ? al_eq(tail(pf), true) : null), true);
    }
  }
}

/**
 * Edge arguments `((edge-key . operand) ...)` of a new flag for join value `j` of kind `kind`: 1 when the edge proves
 * the container, the incoming flag when it flags it, else 0.
 */
export function xaAirPwfFlagArgs(es: unknown, sts: unknown, j: unknown, kind: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return acc;
  } else {
    const e = head(es);
    const pf = xaAirPwfArgProof(e, j, head(sts));
    const op = (((pf === null) || (!(al_eq(head(pf), kind)))) ? [sym("imm-i"), 0n] : (al_eq(tail(pf), true) ? [sym("imm-i"), 1n] : [sym("var"), tail(pf)]));
    return xaAirPwfFlagArgs(tail(es), tail(sts), j, kind, cons(cons(xaAirPwfEkey(nth(0n, e), nth(1n, e)), op), acc));
  }
}

/** Edge key of arm `arm` (0 jump, 1/2 br true/false) of block `p`. */
export function xaAirPwfEkey(p: unknown, arm: unknown): unknown {
  return (al_str(p) + (":" + al_str(arm)));
}

/**
 * Fresh name `pfx<n>` unused by the function's value table and block index; `fl` is `(n flags valtbl blkidx memo)`.
 * Returns `(name . fl)`.
 */
export function xaAirPwfFresh(pfx: unknown, fl: unknown): unknown {
  const nm = (pfx + al_str(nth(0n, fl)));
  const fl1 = cons(al_wrap((nth(0n, fl) + 1n)), tail(fl));
  if (((!(((nth(2n, fl)).get(nm) ?? null) === null)) || (!(((nth(3n, fl)).get(nm) ?? null) === null)))) {
    return xaAirPwfFresh(pfx, fl1);
  } else {
    return cons(nm, fl1);
  }
}

/**
 * Mode `mode` of a join value at a cycle header (`hdr`), where every proof becomes a flag: `(yes kind)` turns into
 * `(flag kind)`, so xa-air-pwf-uncarry-fn can always revoke it.
 */
export function xaAirPwfHdrMode(mode: unknown, hdr: unknown): unknown {
  if ((al_truthy(hdr) && pairp(mode) && al_eq(head(mode), sym("yes")))) {
    return [sym("flag"), nth(1n, mode)];
  } else {
    return mode;
  }
}

/**
 * Proofs of the parameters `params` (from index `j`) of join `b` added to `st`, creating flags as needed: `(st . fl)`.
 * A parameter without a proof on every edge loses any proof of its name (it is bound anew here).
 */
export function xaAirPwfJoinParams(b: unknown, params: unknown, j: unknown, es: unknown, sts: unknown, st: unknown, fl: unknown, hdr: unknown): unknown {
  if ((params === null)) {
    return cons(st, fl);
  } else {
    const q = head(params);
    const mode = (
      al_equal(al_str(xaAirVParamType(q)), "val")
        ? xaAirPwfHdrMode(xaAirPwfParamMode(es, sts, j, null, true, null), hdr)
        : null
    );
    if ((mode === null)) {
      return xaAirPwfJoinParams(b, tail(params), al_wrap((j + 1n)), es, sts, xaAirPwfKill(st, xaAirVParamName(q)), fl, hdr);
    } else if (al_eq(head(mode), sym("yes"))) {
      return xaAirPwfJoinParams(b, tail(params), al_wrap((j + 1n)), es, sts, mapPut(st, xaAirVParamName(q), cons(nth(1n, mode), true)), fl, hdr);
    } else {
      const nf = xaAirPwfNewFlag(b, j, mode, es, sts, fl);
      return xaAirPwfJoinParams(b, tail(params), al_wrap((j + 1n)), es, sts, mapPut(st, xaAirVParamName(q), cons(nth(1n, mode), head(nf))), tail(nf), hdr);
    }
  }
}

/**
 * New flag for join value `j` (parameter index or SSA name) of block `b` in mode `mode`: `(name . fl)`. The name is
 * memoized by block and join value, so both walks name the flag of one join alike.
 */
export function xaAirPwfNewFlag(b: unknown, j: unknown, mode: unknown, es: unknown, sts: unknown, fl: unknown): unknown {
  const key = (al_str(b) + (stringp(j) ? (" v" + j) : (" p" + al_str(j))));
  const old = ((nth(4n, fl)).get(key) ?? null);
  const nr = ((old === null) ? xaAirPwfFresh("pwf_", fl) : cons(old, fl));
  const fl1 = tail(nr);
  const rec = [head(nr), b, nth(1n, mode), xaAirPwfFlagArgs(es, sts, j, nth(1n, mode), null)];
  return cons(
    head(nr),
    [
      nth(0n, fl1),
      cons(rec, nth(1n, fl1)),
      nth(2n, fl1),
      nth(3n, fl1),
      mapPut(nth(4n, fl1), key, head(nr))
    ]
  );
}

/**
 * Proofs of the values `ks` that reach join `b` unchanged but with differing proofs on its edges (any proof at a
 * cycle header `hdr`), added to `st`: a value proven or flagged with one kind on some edges gets a fresh flag.
 * Returns `(st . fl)`.
 */
export function xaAirPwfJoinVals(b: unknown, ks: unknown, es: unknown, sts: unknown, st: unknown, fl: unknown, hdr: unknown): unknown {
  if ((ks === null)) {
    return cons(st, fl);
  } else {
    const mode = xaAirPwfHdrMode(xaAirPwfParamMode(es, sts, head(ks), null, true, null), hdr);
    if ((pairp(mode) && al_eq(head(mode), sym("flag")))) {
      const nf = xaAirPwfNewFlag(b, head(ks), mode, es, sts, fl);
      return xaAirPwfJoinVals(b, tail(ks), es, sts, mapPut(st, head(ks), cons(nth(1n, mode), head(nf))), tail(nf), hdr);
    } else {
      return xaAirPwfJoinVals(b, tail(ks), es, sts, st, fl, hdr);
    }
  }
}

/** Keys of the edge states `sts` missing from `base` (the values whose proofs differ between the edges). */
export function xaAirPwfCandKeys(sts: unknown, base: unknown, acc: unknown): unknown {
  if ((sts === null)) {
    return acc;
  } else {
    return xaAirPwfCandKeys(tail(sts), base, xaAirOptLicmOptionalLoop(mapKeys(head(sts)), base, acc));
  }
}

/**
 * Entry proofs of the non-barrier join `b` (in-edges `es`) and the flags it creates: `(st . fl)`. A value proven
 * identically on every edge keeps its proof; one proven or flagged on only some edges, and every container
 * parameter with a proof on some edge, gets a flag instead. At a cycle header (`hdr`, the second walk's dominance
 * data) every proof is a flag, since a back edge's state is the first walk's exit state of its source block, and only
 * a value defined in a block that strictly dominates `b` keeps one: a parameter of `b` is bound anew by each edge and
 * a value defined inside the cycle is defined anew on each trip, so their back-edge proofs describe stale values.
 */
export function xaAirPwfJoin(b: unknown, params: unknown, es: unknown, exits: unknown, wsite: unknown, fl: unknown, hdr: unknown): unknown {
  const sts = xaAirPwfEdgeSts(es, exits, wsite, null);
  const st0 = head(sts);
  const base = (al_truthy(hdr) ? new Map() : xaAirPwfMeetKeys(mapKeys(st0), st0, tail(sts), new Map()));
  const ks = mapKeys(xaAirPwfCandKeys(sts, base, new Map()));
  const vr = xaAirPwfJoinVals(b, (al_truthy(hdr) ? xaAirPwfOuterKeys(ks, b, hdr, null) : ks), es, sts, base, fl, hdr);
  return xaAirPwfJoinParams(b, params, 0n, es, sts, head(vr), tail(vr), hdr);
}

/**
 * The names of `ks` defined in a block that strictly dominates block `b` (`dom` = `(def-blocks . idom)`), consed onto
 * `acc`.
 */
export function xaAirPwfOuterKeys(ks: unknown, b: unknown, dom: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else if (al_truthy((() => {
    const db = (head(dom).get(head(ks)) ?? null);
    return ((!(db === null)) ? ((!(db === b)) ? xaAirVDomP(db, b, tail(dom)) : null) : null);
  })())) {
    return xaAirPwfOuterKeys(tail(ks), b, dom, cons(head(ks), acc));
  } else {
    return xaAirPwfOuterKeys(tail(ks), b, dom, acc);
  }
}

/** Map from every SSA name of the blocks `b..nb-1` (block parameters and instruction destinations) to its block. */
export function xaAirPwfDefBlks(blocks: unknown, b: unknown, nb: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const blk = al_vec_ref(blocks, b);
    return xaAirPwfDefBlks(blocks, al_wrap((b + 1n)), nb, xaAirPwfDefInsts(xaAirBlkInsts(blk), 0n, b, xaAirOptJtParamsPut(xaAirBlkParams(blk), b, m)));
  }
}

/** Map `m` with the destination of each instruction of `insts` (from index `i`) mapped to block `b`. */
export function xaAirPwfDefInsts(insts: unknown, i: unknown, b: unknown, m: unknown): unknown {
  if ((i >= xaAirVNinsts(insts))) {
    return m;
  } else {
    const d = xaAirPwfDst(xaAirVInstAt(insts, i));
    return xaAirPwfDefInsts(insts, al_wrap((i + 1n)), b, ((d === null) ? m : mapPut(m, d, b)));
  }
}

/** Map from block index to the list of its predecessor blocks, from the in-edge map `preds` over the blocks `ks`. */
export function xaAirPwfPredBlks(ks: unknown, preds: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    return xaAirPwfPredBlks(tail(ks), preds, mapPut(m, head(ks), xaFfiCstrUcLbls((preds.get(head(ks)) ?? null), null)));
  }
}

/** Dominance data of the second walk: `(def-blocks . idom)` over the reverse post-order `rr` (`(rpo . ranks)`). */
export function xaAirPwfDomInfo(rr: unknown, blocks: unknown, nb: unknown, preds: unknown): unknown {
  return cons(
    xaAirPwfDefBlks(blocks, 0n, nb, new Map()),
    xaAirVComputeIdomLoop(
      head(rr),
      xaAirPwfPredBlks(mapKeys(preds), preds, new Map()),
      mapPut(new Map(), 0n, 0n),
      xaAirOptRnMap(head(rr), tail(rr))
    )
  );
}

/**
 * True when some in-edge of `es` comes from a block that is unreachable or not strictly earlier in reverse
 * post-order than the block of rank `rb` (a retreating edge into a cycle header).
 */
export function xaAirPwfRetreatP(es: unknown, rb: unknown, rn: unknown): unknown {
  if ((es === null)) {
    return null;
  } else if (al_truthy((() => {
    const rp = xaAirOptRnGet(rn, nth(0n, head(es)));
    return (al_bool((rp === null)) || (al_bool((rb === null)) || al_bool((rp >= rb))));
  })())) {
    return true;
  } else {
    return xaAirPwfRetreatP(tail(es), rb, rn);
  }
}

/** True when some in-edge of `es` comes from a block with no reverse post-order rank (unreachable from the entry). */
export function xaAirPwfUnreachP(es: unknown, rn: unknown): unknown {
  if ((es === null)) {
    return null;
  } else if ((xaAirOptRnGet(rn, nth(0n, head(es))) === null)) {
    return true;
  } else {
    return xaAirPwfUnreachP(tail(es), rn);
  }
}

/**
 * Barrier blocks start with no proofs: the entry, exception handlers, targets of unmodelled transfers and blocks
 * with an unreachable predecessor (cycle headers only in the first walk, see xa-air-pwf-walk).
 */
export function xaAirPwfBarrierP(b: unknown, blk: unknown, es: unknown, irr: unknown, rn: unknown): unknown {
  return (
    (b === 0n)
      ? true
      : (
        (es === null)
          ? true
          : (
            irr.has(b)
              ? true
              : al_or(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"), () => xaAirPwfUnreachP(es, rn))
          )
      )
  );
}

/** Count of GPR-class header parameters in `ps` (excluding FP/SIMD parameters `f64`/`f32`/`(vec ...)`). */
// local
function xaAirPwfGpCnt(ps: unknown, n: bigint): bigint {
  if ((ps === null)) {
    return n;
  } else {
    const ty = xaAirVParamType(head(ps));
    return xaAirPwfGpCnt(tail(ps), (
      (pairp(ty) || al_equal(al_str(ty), "f64") || al_equal(al_str(ty), "f32"))
        ? n
        : al_wrap((n + 1n))
    ));
  }
}

/** True when parameter list `ps` carries at least one packed-vector container (`u8/i32/i64/f64/f32-vec`). */
// local
function xaAirPwfHasPvecP(ps: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if (al_truthy((() => {
    const p = head(ps);
    return (pairp(tail(tail(p))) ? xaAirOptLicmPvecKindP(nth(2n, p)) : null);
  })())) {
    return true;
  } else {
    return xaAirPwfHasPvecP(tail(ps));
  }
}

/**
 * True when the second/third walks may carry proofs into cycle header `blk` (block `b`): up to 6 total params, or
 * outside writable-versioned pairs up to 9 GPR params (up to 12 GPR params for packed-vector loops), or a header of
 * `ev` (xa-air-pwf-every-hdrs: an update runs on every trip). Keeps 10+ GPR rare-flush strbuf encoders spill-free
 * while hoisting writability checks out of wide packed-vector fill/encode loops even with non-writing back-edges.
 */
export function xaAirPwfCarryOkP(blk: unknown, b: unknown, es: unknown, blocks: unknown, ev: unknown): unknown {
  const ps = xaAirBlkParams(blk);
  const np = xaListLen(ps);
  if ((np <= 6n)) {
    return true;
  } else if (ev.has(b)) {
    return true;
  } else if (al_truthy(xaAirPwfVersionedP(blk, es, blocks))) {
    return null;
  } else {
    const ngp = xaAirPwfGpCnt(ps, 0n);
    return ((ngp <= 9n) ? true : ((ngp <= 12n) ? xaAirPwfHasPvecP(ps) : null));
  }
}

/** Source blocks of the retreating in-edges of `es` into the block of rank `rb` (its latches), consed onto `acc`. */
export function xaAirPwfLatches(es: unknown, rb: unknown, rn: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return acc;
  } else {
    const rp = xaAirOptRnGet(rn, nth(0n, head(es)));
    return xaAirPwfLatches(tail(es), rb, rn, (((rp === null) || (rb === null) || (rp >= rb)) ? cons(nth(0n, head(es)), acc) : acc));
  }
}

/** Successor map (block -> list) of the modelled edges of the predecessor map `preds` over its target blocks `ks`. */
export function xaAirPwfSuccMap(ks: unknown, preds: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    return xaAirPwfSuccMap(tail(ks), preds, xaAirPwfSuccAdd((preds.get(head(ks)) ?? null), head(ks), m));
  }
}

/** Map `m` with block `tg` added to the successor list of the source of each in-edge of `es`. */
export function xaAirPwfSuccAdd(es: unknown, tg: unknown, m: unknown): unknown {
  if ((es === null)) {
    return m;
  } else {
    const old = (m.get(nth(0n, head(es))) ?? null);
    return xaAirPwfSuccAdd(tail(es), tg, mapPut(m, nth(0n, head(es)), cons(tg, ((old === null) ? null : old))));
  }
}

/**
 * True when a walk over `succ` from the worklist `wl` reaches a latch of the set `ls` without passing a site check
 * block of the set `hs` or the header `b`: some trip of `b`'s cycle then runs no update. `seen` holds visited blocks.
 */
export function xaAirPwfAvoidP(wl: unknown, b: unknown, hs: unknown, ls: unknown, succ: unknown, seen: unknown): unknown {
  if ((wl === null)) {
    return null;
  } else {
    const x = head(wl);
    if ((hs.has(x) || seen.has(x))) {
      return xaAirPwfAvoidP(tail(wl), b, hs, ls, succ, seen);
    } else if (ls.has(x)) {
      return true;
    } else if ((x === b)) {
      return xaAirPwfAvoidP(tail(wl), b, hs, ls, succ, seen);
    } else {
      return xaAirPwfAvoidP(xaRevPrepend((succ.get(x) ?? null), tail(wl)), b, hs, ls, succ, mapPut(seen, x, true));
    }
  }
}

/** True when some in-edge of `es` comes from a writable-versioning dispatch block (`lv-wdisp`). */
export function xaAirPwfDispInP(es: unknown, blocks: unknown): unknown {
  if ((es === null)) {
    return null;
  } else if (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, nth(0n, head(es)))), "lv-wdisp"))) {
    return true;
  } else {
    return xaAirPwfDispInP(tail(es), blocks);
  }
}

/**
 * True when cycle header `blk` (in-edges `es`) heads a loop of a writable-versioned pair (xa-air-opt-loop-bce-apply):
 * the forced fast clone (`lv-wfh`) or the original loop its `lv-wdisp` dispatch falls back to. The clone runs without
 * checks, and a flag carried by the rarely run original only adds register pressure to the function it shares.
 */
export function xaAirPwfVersionedP(blk: unknown, es: unknown, blocks: unknown): unknown {
  return al_or(xaAirVHasAttrP(xaAirBlkAttrs(blk), "lv-wfh"), () => xaAirPwfDispInP(es, blocks));
}

/**
 * Set of the cycle headers of `rpo` with more than six parameters, outside writable-versioned pairs, whose every trip
 * runs an update site's checks (no path from the header to a latch avoids the check blocks `hs`, xa-air-pwf-avoid-p),
 * added to `acc`.
 */
export function xaAirPwfEveryHdrs(rpo: unknown, blocks: unknown, preds: unknown, rn: unknown, hs: unknown, succ: unknown, acc: unknown): unknown {
  if ((rpo === null)) {
    return acc;
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blocks, b);
    const es = (preds.get(b) ?? null);
    const rb = xaAirOptRnGet(rn, b);
    return xaAirPwfEveryHdrs(tail(rpo), blocks, preds, rn, hs, succ, (
      ((xaListLen(xaAirBlkParams(blk)) > 6n) &&
        pairp(es) &&
        al_truthy(xaAirPwfRetreatP(es, rb, rn)) &&
        (!(al_truthy(xaAirPwfVersionedP(blk, es, blocks)))) &&
        (hs.has(b) ||
          (!(al_truthy(xaAirPwfAvoidP((succ.get(b) ?? null), b, hs, xaObjX64StrSet(xaAirPwfLatches(es, rb, rn, null), new Map()), succ, new Map()))))))
        ? mapPut(acc, b, true)
        : acc
    ));
  }
}

/**
 * Forward proof walk over the blocks of `rpo` (reverse post-order): `(exits fl hdrs)`, `exits` mapping each walked
 * block to the proofs at the end of its instructions and `hdrs` the cycle headers that may carry proofs. The first
 * walk (`pass2` nil) starts every cycle header empty; the second (`pass2` its dominance data, see
 * xa-air-pwf-dom-info) joins those of `hdrs` (xa-air-pwf-carry-ok-p over the wide headers `ev`), with the first walk's
 * exits seeded into `exits` (every block's own entry is rewritten before a later block reads it, so only back edges see
 * a seeded state).
 */
export function xaAirPwfWalk(rpo: unknown, blocks: unknown, preds: unknown, irr: unknown, rn: unknown, wsite: unknown, exits: unknown, fl: unknown, pass2: unknown, hdrs: unknown, ev: unknown, roFns: unknown): unknown {
  if ((rpo === null)) {
    return [exits, fl, hdrs];
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blocks, b);
    const es = (preds.get(b) ?? null);
    const hard = xaAirPwfBarrierP(b, blk, es, irr, rn);
    const cyc = ((!al_truthy(hard)) ? xaAirPwfRetreatP(es, xaAirOptRnGet(rn, b), rn) : null);
    const carry = (al_truthy(cyc) ? xaAirPwfCarryOkP(blk, b, es, blocks, ev) : null);
    const jr = (
      (al_truthy(hard) || (al_truthy(cyc) && (!(al_truthy(pass2) && al_truthy(carry)))))
        ? cons(new Map(), fl)
        : xaAirPwfJoin(b, xaAirBlkParams(blk), es, exits, wsite, fl, (al_truthy(cyc) ? pass2 : null))
    );
    const insts = xaAirBlkInsts(blk);
    const st = xaAirPwfXfer(insts, 0n, xaAirVNinsts(insts), head(jr), roFns);
    return xaAirPwfWalk(tail(rpo), blocks, preds, irr, rn, wsite, mapPut(exits, b, st), tail(jr), pass2, (al_truthy(carry) ? mapPut(hdrs, b, true) : hdrs), ev, roFns);
  }
}

/**
 * Rewrite decisions `(site . proof)` of the sites whose container is proven of the site's kind at the end of their
 * check block H: proof t (H's checks are redundant) or the flag that proves it.
 */
export function xaAirPwfDecide(sites: unknown, exits: unknown, acc: unknown): unknown {
  if ((sites === null)) {
    return acc;
  } else {
    const s = head(sites);
    const st = (exits.get(nth(0n, s)) ?? null);
    const pf = ((st === null) ? null : (st.get(nth(4n, s)) ?? null));
    return xaAirPwfDecide(tail(sites), exits, ((pairp(pf) && al_eq(head(pf), nth(5n, s))) ? cons(cons(s, tail(pf)), acc) : acc));
  }
}

/** Map from probe block index to its site. */
export function xaAirPwfWsite(sites: unknown, m: unknown): unknown {
  if ((sites === null)) {
    return m;
  } else {
    return xaAirPwfWsite(tail(sites), mapPut(m, nth(1n, head(sites)), head(sites)));
  }
}

/** Flag names the decisions test, consed onto `acc`. */
export function xaAirPwfDecFlags(decs: unknown, acc: unknown): unknown {
  if ((decs === null)) {
    return acc;
  } else if (stringp(tail(head(decs)))) {
    return xaAirPwfDecFlags(tail(decs), cons(tail(head(decs)), acc));
  } else {
    return xaAirPwfDecFlags(tail(decs), acc);
  }
}

/** Incoming flags forwarded by the edge arguments `args`, consed onto `acc`. */
export function xaAirPwfArgFlags(args: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return acc;
  } else {
    const o = tail(head(args));
    return xaAirPwfArgFlags(tail(args), (al_eq(xaAirVOpTag(o), sym("var")) ? cons(xaAirVOpArg1(o), acc) : acc));
  }
}

/** Close the flags of `work` over the incoming flags their edge arguments forward: map name -> t. */
export function xaAirPwfNeed(work: unknown, fm: unknown, need: unknown): unknown {
  if ((work === null)) {
    return need;
  } else if (need.has(head(work))) {
    return xaAirPwfNeed(tail(work), fm, need);
  } else {
    return xaAirPwfNeed(xaAirPwfArgFlags(nth(3n, (fm.get(head(work)) ?? null)), tail(work)), fm, mapPut(need, head(work), true));
  }
}

/** Needed flag records grouped by their join block: map block -> records (one fixed order for params and arguments). */
export function xaAirPwfBflags(recs: unknown, need: unknown, m: unknown): unknown {
  if ((recs === null)) {
    return m;
  } else if (need.has(nth(0n, head(recs)))) {
    const r = head(recs);
    const old = (m.get(nth(1n, r)) ?? null);
    return xaAirPwfBflags(tail(recs), need, mapPut(m, nth(1n, r), cons(r, ((old === null) ? null : old))));
  } else {
    return xaAirPwfBflags(tail(recs), need, m);
  }
}

/** Flag arguments of the records `recs` on the edge `key` (0 when the edge was not recorded). */
export function xaAirPwfRecArgs(recs: unknown, key: unknown, acc: unknown): unknown {
  if ((recs === null)) {
    return reverse(acc);
  } else {
    const a = xaAirH2lTrapFind(key, nth(3n, head(recs)));
    return xaAirPwfRecArgs(tail(recs), key, cons(((a === null) ? [sym("imm-i"), 0n] : tail(a)), acc));
  }
}

/** Block reference `ref` (arm `arm` of block `p`) with the flag arguments of its target appended. */
export function xaAirPwfRefArgs(ref: unknown, p: unknown, arm: unknown, blkidx: unknown, bflags: unknown): unknown {
  const tg = (blkidx.get(xaAirVOpArg1(ref)) ?? null);
  const recs = ((tg === null) ? null : (bflags.get(tg) ?? null));
  if ((recs === null)) {
    return ref;
  } else {
    return [
      sym("blk-ref"),
      xaAirVOpArg1(ref),
      xaAppendFast(xaAirVOpArg2(ref), xaAirPwfRecArgs(recs, xaAirPwfEkey(p, arm), null))
    ];
  }
}

/**
 * Block `p` with flag arguments on its `jump`/`br` edges and flag parameters for its own needed flags. A cycle
 * header of the second walk (`hdrs`) also names each of its flags in a `pwfc-<flag>` attribute for
 * xa-air-pwf-uncarry-fn.
 */
export function xaAirPwfRwBlock(blk: unknown, p: unknown, blkidx: unknown, bflags: unknown, hdrs: unknown): unknown {
  const term = xaAirBlkTerm(blk);
  const targs = ((term === null) ? null : xaAirTermArgs(term));
  const top = ((term === null) ? "" : al_str(xaAirTermOp(term)));
  const regP = pairp(xaAirPwfEdges(term, p, blkidx));
  const nargs = ((!al_truthy(regP)) ? targs : (al_equal(top, "jump") ? [xaAirPwfRefArgs(head(targs), p, 0n, blkidx, bflags)] : [
    head(targs),
    xaAirPwfRefArgs(nth(1n, targs), p, 1n, blkidx, bflags),
    xaAirPwfRefArgs(nth(2n, targs), p, 2n, blkidx, bflags)
  ]));
  const recs = (bflags.get(p) ?? null);
  const params = (
    (recs === null)
      ? xaAirBlkParams(blk)
      : xaAppendFast(xaAirBlkParams(blk), xaAirPwfFlagParams(recs, null))
  );
  if (((recs === null) && al_equal(nargs, targs))) {
    return blk;
  } else {
    return xaAirMkBlk(
      xaAirBlkId(blk),
      xaAirBlkName(blk),
      params,
      xaAirBlkInsts(blk),
      (
        al_truthy(regP)
          ? xaAirMkTerm(xaAirTermOp(term), nargs, xaAirTermSrc(term), xaAirTermAttrs(term))
          : term
      ),
      (hdrs.has(p) ? xaAirPwfCarryAttrs(recs, xaAirBlkAttrs(blk)) : xaAirBlkAttrs(blk))
    );
  }
}

/** Block attributes `attrs` with a `pwfc-<flag>` entry for each flag record of `recs`. */
export function xaAirPwfCarryAttrs(recs: unknown, attrs: unknown): unknown {
  if ((recs === null)) {
    return attrs;
  } else {
    return xaAirPwfCarryAttrs(tail(recs), cons(("pwfc-" + nth(0n, head(recs))), attrs));
  }
}

/** i64 flag parameters of the records `recs`. */
export function xaAirPwfFlagParams(recs: unknown, acc: unknown): unknown {
  if ((recs === null)) {
    return reverse(acc);
  } else {
    return xaAirPwfFlagParams(tail(recs), cons([nth(0n, head(recs)), "i64", null], acc));
  }
}

/** Rewrite the blocks `b..nb-1` (`xa-air-pwf-rw-block`) into a list. */
export function xaAirPwfRwBlocks(blocks: unknown, b: unknown, nb: unknown, blkidx: unknown, bflags: unknown, hdrs: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return reverse(acc);
  } else {
    return xaAirPwfRwBlocks(blocks, al_wrap((b + 1n)), nb, blkidx, bflags, hdrs, cons(xaAirPwfRwBlock(al_vec_ref(blocks, b), b, blkidx, bflags, hdrs), acc));
  }
}

/** Instructions `i..n-1` of `insts` followed by the list `tail`, as a vector. */
export function xaAirPwfTake(insts: unknown, i: unknown, n: unknown, tail_2: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(xaRevPrepend(acc, tail_2));
  } else {
    return xaAirPwfTake(insts, al_wrap((i + 1n)), n, tail_2, cons(xaAirVInstAt(insts, i), acc));
  }
}

/**
 * Number of trailing instructions of H that form its single-use sandbox check (`s = tc.load sandbox; c = s != 2`,
 * or just `c`): those move into the check block H2 (or die with H's checks).
 */
export function xaAirPwfSbTail(insts: unknown, c: unknown, uses: unknown): unknown {
  const n = xaAirVNinsts(insts);
  const last = ((n > 0n) ? xaAirVInstAt(insts, al_wrap((n - 1n))) : null);
  const cP = (
    al_bool((!(last === null))) &&
    (al_equal(xaAirPwfDst(last), c) && al_equal((uses.get(c) ?? null), 1n))
  );
  const prev = ((al_truthy(cP) && (n > 1n)) ? xaAirVInstAt(insts, al_wrap((n - 2n))) : null);
  const s = ((prev === null) ? null : xaAirPwfDst(prev));
  if ((!al_truthy(cP))) {
    return 0n;
  } else if (((!(s === null)) &&
    al_equal(xaAirPwfOp(prev), "l.tc.load") &&
    al_equal((uses.get(s) ?? null), 1n) &&
    al_equal(xaAirPwfVar(head(xaAirInstArgs(last))), s))) {
    return 2n;
  } else {
    return 1n;
  }
}

/**
 * Block `blk` with `"pwf-cold"` prepended to its attributes when not already present (layout-only hint for RA; leaves
 * AIR-L `"cold"` queries in `loop_slp` untouched).
 */
export function xaAirPwfMarkCold(blk: unknown): unknown {
  const at = xaAirBlkAttrs(blk);
  if (al_truthy(xaAirVHasAttrP(at, "pwf-cold"))) {
    return blk;
  } else {
    return xaAirMkBlk(
      xaAirBlkId(blk),
      xaAirBlkName(blk),
      xaAirBlkParams(blk),
      xaAirBlkInsts(blk),
      xaAirBlkTerm(blk),
      cons("pwf-cold", at)
    );
  }
}

/** Mark every block id in `bs` (a flagged site's private probe/guard chain) as `"pwf-cold"` in `hmap`. */
export function xaAirPwfColdIds(bs: unknown, bv: unknown, hmap: unknown): unknown {
  if ((bs === null)) {
    return hmap;
  } else {
    const id = head(bs);
    const cur = (hmap.get(id) ?? null);
    return xaAirPwfColdIds(tail(bs), bv, mapPut(hmap, id, xaAirPwfMarkCold(((cur === null) ? al_vec_ref(bv, id) : cur))));
  }
}

/**
 * Apply one decision to its check block H (read from the rewritten blocks `bv`): H's checks become
 * `br (flag == 0) H2 P` (P on the false arm, so the proven path is the fall-through) with the new block H2 (block
 * index `nid`, marked `"pwf-cold"` so RA sinks all rare check diamonds off the hot fall-through) holding H's sandbox
 * check and original terminator, or a plain `jump P` for a proof t. Returns `(fl new-h h2-or-nil)`.
 */
export function xaAirPwfRwSite(dec: unknown, bv: unknown, uses: unknown, fl: unknown, nid: unknown): unknown {
  const s = head(dec);
  const h = nth(0n, s);
  const hb = al_vec_ref(bv, h);
  const insts = xaAirBlkInsts(hb);
  const n = xaAirVNinsts(insts);
  const term = xaAirBlkTerm(hb);
  const k = xaAirPwfSbTail(insts, xaAirPwfVar(head(xaAirTermArgs(term))), uses);
  const pref = [sym("blk-ref"), xaAirBlkName(al_vec_ref(bv, nth(2n, s))), null];
  if (al_eq(tail(dec), true)) {
    return [
      fl,
      xaAirMkBlk(
        h,
        xaAirBlkName(hb),
        xaAirBlkParams(hb),
        xaAirPwfTake(insts, 0n, al_wrap((n - k)), null, null),
        xaAirMkTerm("jump", [pref], xaAirTermSrc(term), null),
        xaAirBlkAttrs(hb)
      ),
      null
    ];
  } else {
    const tr = xaAirPwfFresh("pwt_", fl);
    const br = xaAirPwfFresh("pwfb_", tail(tr));
    const tst = xaAirMkInst(
      [[head(tr), "b1"]],
      "l.eq",
      [[sym("var"), tail(dec)], [sym("imm-i"), 0n]],
      null,
      null,
      null
    );
    return [
      tail(br),
      xaAirMkBlk(
        h,
        xaAirBlkName(hb),
        xaAirBlkParams(hb),
        xaAirPwfTake(insts, 0n, al_wrap((n - k)), [tst], null),
        xaAirMkTerm(
          "br",
          [[sym("var"), head(tr)], [sym("blk-ref"), head(br), null], pref],
          xaAirTermSrc(term),
          null
        ),
        xaAirBlkAttrs(hb)
      ),
      xaAirMkBlk(
        nid,
        head(br),
        null,
        xaAirPwfTake(insts, al_wrap((n - k)), n, null, null),
        term,
        ["pwf-cold"]
      )
    ];
  }
}

/**
 * Apply every decision: `(fl hmap extra)` with `hmap` mapping each check block index (and flagged sites' private
 * probe/guard blocks, marked `"pwf-cold"`) to its new block and `extra` the new H2 blocks (reverse order, indices from `nid`).
 */
export function xaAirPwfRwSites(decs: unknown, bv: unknown, uses: unknown, fl: unknown, hmap: unknown, extra: unknown, nid: unknown): unknown {
  if ((decs === null)) {
    return [fl, hmap, extra];
  } else {
    const dec = head(decs);
    const s = head(dec);
    const r = xaAirPwfRwSite(dec, bv, uses, fl, nid);
    const hm1 = mapPut(hmap, nth(0n, s), nth(1n, r));
    const hm2 = ((nth(2n, r) === null) ? hm1 : xaAirPwfColdIds(cons(nth(1n, s), nth(6n, s)), bv, hm1));
    return xaAirPwfRwSites(tail(decs), bv, uses, nth(0n, r), hm2, ((nth(2n, r) === null) ? extra : cons(nth(2n, r), extra)), ((nth(2n, r) === null) ? nid : al_wrap((nid + 1n))));
  }
}

/** Final block list: each block of `bv` (or its rewritten check block from `hmap`) followed by the new H2 blocks. */
export function xaAirPwfAssemble(bv: unknown, i: unknown, nb: unknown, hmap: unknown, extra: unknown, acc: unknown): unknown {
  if ((i >= nb)) {
    return xaAirListToVec(xaRevPrepend(acc, reverse(extra)));
  } else {
    const nbk = (hmap.get(i) ?? null);
    return xaAirPwfAssemble(bv, al_wrap((i + 1n)), nb, hmap, extra, cons(((nbk === null) ? al_vec_ref(bv, i) : nbk), acc));
  }
}

/**
 * Three-walk proof pass: walk 1 treats cycle headers as barriers (discovering proofs established inside loops);
 * walk 2 seeds walk 1's exits to create loop-carried header flags `pwf_H` and propagate them along safe non-writing
 * paths; walk 3 seeds walk 2's exits with the same flag-name memo so safe non-writing back-edges preserve `pwf_H`
 * instead of resetting it to 0 (any unsafe op still kills proofs to 0). Returns `(exits fl hdrs)`.
 */
export function xaAirPwfWalks(rr: unknown, blocks: unknown, preds: unknown, irr: unknown, wsite: unknown, fl0: unknown, sites: unknown, roFns: unknown): unknown {
  const ev = xaAirPwfEveryHdrs(head(rr), blocks, preds, tail(rr), xaAirSroaDefsDsts(sites, new Map()), xaAirPwfSuccMap(mapKeys(preds), preds, new Map()), new Map());
  const w1 = xaAirPwfWalk(head(rr), blocks, preds, irr, tail(rr), wsite, new Map(), fl0, null, new Map(), ev, roFns);
  if ((al_len(nth(2n, w1)) === 0n)) {
    return w1;
  } else {
    const dom = xaAirPwfDomInfo(rr, blocks, al_len(blocks), preds);
    const fl1 = nth(1n, w1);
    const w2 = xaAirPwfWalk(head(rr), blocks, preds, irr, tail(rr), wsite, nth(0n, w1), [nth(0n, fl1), null, nth(2n, fl1), nth(3n, fl1), nth(4n, fl1)], dom, new Map(), ev, roFns);
    const fl2 = nth(1n, w2);
    if ((nth(1n, fl2) === null)) {
      return w2;
    } else {
      return xaAirPwfWalk(head(rr), blocks, preds, irr, tail(rr), wsite, nth(0n, w2), [nth(0n, fl2), null, nth(2n, fl2), nth(3n, fl2), nth(4n, fl2)], dom, new Map(), ev, roFns);
    }
  }
}

/**
 * Flag records `recs` with every forwarded incoming flag that no record of `names` defines replaced by 0 (a
 * first-walk flag that the second walk did not recreate; a 0 always runs the checks).
 */
export function xaAirPwfSanitize(recs: unknown, names: unknown, acc: unknown): unknown {
  if ((recs === null)) {
    return reverse(acc);
  } else {
    const r = head(recs);
    return xaAirPwfSanitize(tail(recs), names, cons([nth(0n, r), nth(1n, r), nth(2n, r), xaAirPwfSanitizeArgs(nth(3n, r), names, null)], acc));
  }
}

/** Edge arguments `args` of one flag record with undefined incoming flags replaced by 0. */
export function xaAirPwfSanitizeArgs(args: unknown, names: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    const o = tail(head(args));
    return xaAirPwfSanitizeArgs(tail(args), names, cons(
      (
        (al_eq(xaAirVOpTag(o), sym("var")) && (!names.has(xaAirVOpArg1(o))))
          ? cons(head(head(args)), [sym("imm-i"), 0n])
          : head(args)
      ),
      acc
    ));
  }
}

/**
 * Run the pass on a function that has at least one ownership probe: first fuse straight-line store chains, then
 * run site discovery, proof walks, decisions, needed flags and the rewrite (followed by CFG cleanup when needed).
 */
export function xaAirPwfRun(fn: unknown, blocks: unknown, nb: unknown, roFns: unknown): unknown {
  const blkidx0 = xaAirFnBlkidx(fn);
  const cfg0 = xaAirPwfCfg(blocks, 0n, nb, blkidx0, new Map(), new Map());
  const preds0 = head(cfg0);
  const defs0 = xaAirPwfDefs(blocks, 0n, nb, null, 0n, new Map());
  const uses0 = xaAirPwfUses(blocks, 0n, nb, new Map());
  const sites0 = xaAirPwfSites(blocks, 0n, nb, preds0, defs0, uses0, blkidx0, null);
  const fnC = (
    ((xaListLen(sites0) >= 2n) &&
      (!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "opt-size")))) &&
      (!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "wasm-compact")))))
      ? xaAirPwfFuseChains(fn, blocks, nb, blkidx0, preds0, tail(cfg0), uses0, sites0)
      : fn
  );
  const fused = al_bool((!(al_eq(fnC, fn))));
  const fn_2 = fnC;
  const blocks_2 = (al_truthy(fused) ? xaAirFnBlocks(fn_2) : blocks);
  const nb_2 = (al_truthy(fused) ? al_len(blocks_2) : nb);
  const blkidx = (al_truthy(fused) ? xaAirFnBlkidx(fn_2) : blkidx0);
  const cfg = (al_truthy(fused) ? xaAirPwfCfg(blocks_2, 0n, nb_2, blkidx, new Map(), new Map()) : cfg0);
  const preds = head(cfg);
  const defs = (al_truthy(fused) ? xaAirPwfDefs(blocks_2, 0n, nb_2, null, 0n, new Map()) : defs0);
  const uses = (al_truthy(fused) ? xaAirPwfUses(blocks_2, 0n, nb_2, new Map()) : uses0);
  const sites = (al_truthy(fused) ? xaAirPwfSites(blocks_2, 0n, nb_2, preds, defs, uses, blkidx, null) : sites0);
  const rr = ((sites === null) ? null : xaAirOptBlksRpo(blocks_2, blkidx));
  const wr = (
    (sites === null)
      ? null
      : xaAirPwfWalks(rr, blocks_2, preds, tail(cfg), xaAirPwfWsite(sites, new Map()), [0n, null, xaAirFnValtbl(fn_2), blkidx, new Map()], sites, roFns)
  );
  const decs = ((wr === null) ? null : xaAirPwfDecide(sites, nth(0n, wr), null));
  if ((decs === null)) {
    return fn_2;
  } else {
    const fl = nth(1n, wr);
    const fm = xaObjX64SymMap(nth(1n, fl), new Map());
    const recs = xaAirPwfSanitize(nth(1n, fl), fm, null);
    const need = xaAirPwfNeed(xaAirPwfDecFlags(decs, null), xaObjX64SymMap(recs, new Map()), new Map());
    const bv = xaAirListToVec(xaAirPwfRwBlocks(blocks_2, 0n, nb_2, blkidx, xaAirPwfBflags(recs, need, new Map()), nth(2n, wr), null));
    const sr = xaAirPwfRwSites(decs, bv, uses, fl, new Map(), null, nb_2);
    const fn1 = xaAirOptRebuildFn(fn_2, xaAirPwfAssemble(bv, 0n, nb_2, nth(1n, sr), nth(2n, sr), null));
    if (al_truthy(xaAirPwfAnyElimP(decs))) {
      return xaAirOptLCfgDce(fn1);
    } else {
      return fn1;
    }
  }
}

/** True when some decision is a proof t (a site whose checks the rewrite bypasses entirely). */
export function xaAirPwfAnyElimP(decs: unknown): unknown {
  if ((decs === null)) {
    return null;
  } else if (al_eq(tail(head(decs)), true)) {
    return true;
  } else {
    return xaAirPwfAnyElimP(tail(decs));
  }
}

/**
 * Thread writable-container proofs between the chained inline FBIP updates of AIR-L function `fn` (see the module
 * header), preserving proofs across calls to read-only leaves. The module pipeline schedules loop passes afterward.
 */
export function xaAirOptPwfFnRo(fn: unknown, roFns: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = (vecp(blocks) ? al_len(blocks) : 0n);
  if (((nb < 4n) || (!(al_truthy(xaAirPwfAnyProbeP(blocks, 0n, nb)))))) {
    return fn;
  } else if ((!(al_truthy(xaAirPwfEntryLoopP(blocks, 0n, nb, xaAirBlkName(al_vec_ref(blocks, 0n))))))) {
    return xaAirPwfRun(fn, blocks, nb, roFns);
  } else {
    const fn1 = xaAirOptRebuildFn(
      fn,
      xaAirListToVec(
        xaAirOptLicmEntryPre(
          xaAirOptLicmVecToList(blocks, al_wrap((nb - 1n)), null),
          null,
          xaAirFnBlkidx(fn),
          xaAirFnValtbl(fn)
        )
      )
    );
    const b1 = xaAirFnBlocks(fn1);
    const fn2 = xaAirPwfRun(fn1, b1, al_len(b1), roFns);
    if (al_eq(fn2, fn1)) {
      return fn;
    } else {
      return fn2;
    }
  }
}

/** Apply writable-check elision without assuming any read-only callees. */
export function xaAirOptPwfFn(fn: unknown): unknown {
  return xaAirOptPwfFnRo(fn, null);
}

/** True when the terminator of some block of `b..nb-1` names the entry block `ename` (a loop through the entry). */
export function xaAirPwfEntryLoopP(blocks: unknown, b: unknown, nb: unknown, ename: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy((() => {
    const term = xaAirBlkTerm(al_vec_ref(blocks, b));
    return ((!(term === null)) ? xaAirPwfNamesBlkP(xaAirTermArgs(term), ename) : null);
  })())) {
    return true;
  } else {
    return xaAirPwfEntryLoopP(blocks, al_wrap((b + 1n)), nb, ename);
  }
}

/** True when some `blk-ref` operand of `ops` (including `sw-arm` targets) names `bname`. */
export function xaAirPwfNamesBlkP(ops: unknown, bname: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else if ((pairp(head(ops)) &&
    al_eq(xaAirVOpTag(head(ops)), sym("blk-ref")) &&
    al_equal(xaAirVOpArg1(head(ops)), bname))) {
    return true;
  } else if ((pairp(head(ops)) &&
    al_eq(xaAirVOpTag(head(ops)), sym("sw-arm")) &&
    pairp(tail(head(ops))) &&
    pairp(tail(tail(head(ops)))) &&
    pairp(nth(2n, head(ops))) &&
    al_eq(xaAirVOpTag(nth(2n, head(ops))), sym("blk-ref")) &&
    al_equal(xaAirVOpArg1(nth(2n, head(ops))), bname))) {
    return true;
  } else {
    return xaAirPwfNamesBlkP(tail(ops), bname);
  }
}

/**
 * `(cm . dead)` over the blocks `b..nb-1`: `cm` maps each block name with `pwfc-` flags to the set of their parameter
 * indices, `dead` is the set of those flag names.
 */
export function xaAirPwfCarryMap(blocks: unknown, b: unknown, nb: unknown, cm: unknown, dead: unknown): unknown {
  if ((b >= nb)) {
    return cons(cm, dead);
  } else {
    const blk = al_vec_ref(blocks, b);
    const names = xaAirPwfCarryNames(xaAirBlkAttrs(blk), new Map());
    if ((al_len(names) === 0n)) {
      return xaAirPwfCarryMap(blocks, al_wrap((b + 1n)), nb, cm, dead);
    } else {
      return xaAirPwfCarryMap(blocks, al_wrap((b + 1n)), nb, mapPut(cm, xaAirBlkName(blk), xaAirPwfCarryIdx(xaAirBlkParams(blk), 0n, names, new Map())), xaObjX64StrSet(mapKeys(names), dead));
    }
  }
}

/** Set of the flag names that the `pwfc-` attributes of `attrs` name. */
export function xaAirPwfCarryNames(attrs: unknown, acc: unknown): unknown {
  if ((attrs === null)) {
    return acc;
  } else if ((stringp(head(attrs)) && al_truthy(stringEqAt(head(attrs), 0n, "pwfc-")))) {
    return xaAirPwfCarryNames(tail(attrs), mapPut(acc, al_sub(head(attrs), 5n, al_len(head(attrs))), true));
  } else {
    return xaAirPwfCarryNames(tail(attrs), acc);
  }
}

/** Set of the indices (from `j`) of the parameters of `params` named in `names`. */
export function xaAirPwfCarryIdx(params: unknown, j: unknown, names: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    return xaAirPwfCarryIdx(tail(params), al_wrap((j + 1n)), names, (names.has(xaAirVParamName(head(params))) ? mapPut(acc, j, true) : acc));
  }
}

/** The elements of `xs` (from index `j`) whose indices are not in the set `ix`. */
export function xaAirPwfDropIdx(xs: unknown, j: unknown, ix: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaAirPwfDropIdx(tail(xs), al_wrap((j + 1n)), ix, (ix.has(j) ? acc : cons(head(xs), acc)));
  }
}

/** Terminator operands `targs` with the flag arguments of every edge into a flagged header (`cm`) dropped. */
export function xaAirPwfUncarryTargs(targs: unknown, cm: unknown, acc: unknown): unknown {
  if ((targs === null)) {
    return reverse(acc);
  } else {
    const o = head(targs);
    const ix = ((pairp(o) && al_eq(xaAirVOpTag(o), sym("blk-ref"))) ? (cm.get(xaAirVOpArg1(o)) ?? null) : null);
    return xaAirPwfUncarryTargs(tail(targs), cm, cons(
      (
        (ix === null)
          ? o
          : [sym("blk-ref"), xaAirVOpArg1(o), xaAirPwfDropIdx(xaAirVOpArg2(o), 0n, ix, null)]
      ),
      acc
    ));
  }
}

/**
 * Instructions of a block whose terminator `br c T F` tests `c = (l.eq 0 0)`, a revoked flag's site test: the
 * test's definition dropped when it is `c`'s only use, else unchanged (`(insts . jump-p)`).
 */
export function xaAirPwfUncarryTest(insts: unknown, term: unknown, uses: unknown): unknown {
  const n = xaAirVNinsts(insts);
  const last = ((n > 0n) ? xaAirVInstAt(insts, al_wrap((n - 1n))) : null);
  const targs = ((term === null) ? null : xaAirTermArgs(term));
  const c = (
    ((!(term === null)) && al_equal(al_str(xaAirTermOp(term)), "br") && (xaListLen(targs) === 3n))
      ? xaAirPwfVar(head(targs))
      : null
  );
  const largs = ((last === null) ? null : xaAirInstArgs(last));
  if (((!(c === null)) &&
    al_equal(xaAirPwfDst(last), c) &&
    al_equal(xaAirPwfOp(last), "l.eq") &&
    al_equal((uses.get(c) ?? null), 1n) &&
    (xaListLen(largs) === 2n) &&
    al_truthy(xaAirOptLicmSinkImmIsP(nth(0n, largs), 0n)) &&
    al_truthy(xaAirOptLicmSinkImmIsP(nth(1n, largs), 0n)))) {
    return cons(xaAirPwfTake(insts, 0n, al_wrap((n - 1n)), null, null), true);
  } else {
    return cons(insts, null);
  }
}

/**
 * The blocks `b..nb-1` of `bv` (flag substitution already applied) without the flag parameters of the headers in
 * `cm`, without their in-edge flag arguments, and with each site test on a revoked flag folded to a jump to its
 * check block, as a list.
 */
export function xaAirPwfUncarryBlocks(bv: unknown, b: unknown, nb: unknown, cm: unknown, uses: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return reverse(acc);
  } else {
    const blk = al_vec_ref(bv, b);
    const term = xaAirBlkTerm(blk);
    const ix = (cm.get(xaAirBlkName(blk)) ?? null);
    const tr = xaAirPwfUncarryTest(xaAirBlkInsts(blk), term, uses);
    const nterm = ((term === null) ? term : (al_truthy(tail(tr)) ? xaAirMkTerm("jump", [nth(1n, xaAirTermArgs(term))], xaAirTermSrc(term), null) : xaAirMkTerm(
      xaAirTermOp(term),
      xaAirPwfUncarryTargs(xaAirTermArgs(term), cm, null),
      xaAirTermSrc(term),
      xaAirTermAttrs(term)
    )));
    return xaAirPwfUncarryBlocks(bv, al_wrap((b + 1n)), nb, cm, uses, cons(
      xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        ((ix === null) ? xaAirBlkParams(blk) : xaAirPwfDropIdx(xaAirBlkParams(blk), 0n, ix, null)),
        head(tr),
        nterm,
        xaAirBlkAttrs(blk)
      ),
      acc
    ));
  }
}

/** Substitution map that replaces each flag name of `ns` by the immediate 0. */
export function xaAirPwfZeroSubst(ns: unknown, m: unknown): unknown {
  if ((ns === null)) {
    return m;
  } else {
    return xaAirPwfZeroSubst(tail(ns), mapPut(m, head(ns), [sym("imm-i"), 0n]));
  }
}

/**
 * Revoke every loop-carried writable flag of AIR-L function `fn`: the `pwfc-` flag parameters of each cycle header
 * are removed with their edge arguments, every use becomes 0 and each site test on one jumps to its full checks,
 * which then run on every iteration. The ACR pass calls this before it puts a preemption poll, a GC safepoint that
 * may move or retire a container, at every cycle header.
 */
export function xaAirPwfUncarryFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = (vecp(blocks) ? al_len(blocks) : 0n);
  const cd = xaAirPwfCarryMap(blocks, 0n, nb, new Map(), new Map());
  if ((al_len(head(cd)) === 0n)) {
    return fn;
  } else {
    const bv = xaAirOptApplySubstBlks(blocks, 0n, nb, xaAirPwfZeroSubst(mapKeys(tail(cd)), new Map()), null);
    const uses = xaAirPwfUses(bv, 0n, nb, new Map());
    return xaAirOptRebuildFn(fn, xaAirListToVec(xaAirPwfUncarryBlocks(bv, 0n, nb, head(cd), uses, null)));
  }
}

/** True when AIR-H instruction `ins` is a freeze site (a call of `rt_fbip_strbuf_to_str` on one variable). */
export function xaAirSbfSiteP(ins: unknown): unknown {
  const args = xaAirInstArgs(ins);
  return (
    al_equal(xaAirPwfOp(ins), "call.rt") &&
    (
      al_bool((xaListLen(args) === 2n)) &&
      (
        al_equal(xaAirVCalleeName(args), "rt_fbip_strbuf_to_str") &&
        al_eq(xaAirVOpTag(nth(1n, args)), sym("var"))
      )
    )
  );
}

/** True when some instruction of the blocks `b..nb-1` (from instruction `i` of block `b`) is a freeze site. */
export function xaAirSbfAnyP(blocks: unknown, b: unknown, nb: unknown, i: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else if ((i >= xaAirVNinsts(xaAirBlkInsts(al_vec_ref(blocks, b))))) {
    return xaAirSbfAnyP(blocks, al_wrap((b + 1n)), nb, 0n);
  } else if (al_truthy(xaAirSbfSiteP(xaAirVInstAt(xaAirBlkInsts(al_vec_ref(blocks, b)), i)))) {
    return true;
  } else {
    return xaAirSbfAnyP(blocks, b, nb, al_wrap((i + 1n)));
  }
}

/**
 * Operands whose value instruction `ins` may return: the operand of a check, a refinement or a copy, both arms of a
 * select, and the builder of a builder routine (an append or clear returns its builder when it reuses it in place;
 * `strbuf-new` takes a capacity, not a builder, and always returns a fresh one).
 */
export function xaAirSbfAliasOps(ins: unknown): unknown {
  const op = xaAirPwfOp(ins);
  const args = xaAirInstArgs(ins);
  const rtn = ((al_equal(op, "call.rt") && pairp(tail(args))) ? xaAirVCalleeName(args) : null);
  if ((al_equal(op, "h.check") || al_equal(op, "h.refine") || al_equal(op, "l.copy"))) {
    return args;
  } else if ((al_equal(op, "h.select") || al_equal(op, "l.select"))) {
    return tail(args);
  } else if (((!(rtn === null)) && (!(al_equal(rtn, "rt_b_strbuf_new"))) && al_truthy(xaWordStrbufRtP(rtn)))) {
    return [nth(1n, args)];
  } else {
    return null;
  }
}

/** True when the SSA name `m` is a variable operand of `ops` (at any depth). */
export function xaAirSbfNamesP(m: unknown, ops: unknown): unknown {
  return xaAirH2lBceMemP(m, xaAirSbfVars(ops, null));
}

/** Key of parameter `j` of block `b` in the incoming-argument map. */
export function xaAirSbfPkey(b: unknown, j: unknown): unknown {
  return (al_str(b) + (" " + al_str(j)));
}

/** Map `m` with use record `u` added to the list of SSA name `n`. */
export function xaAirSbfAdd(m: unknown, n: unknown, u: unknown): unknown {
  const old = (m.get(n) ?? null);
  return mapPut(m, n, cons(u, ((old === null) ? null : old)));
}

/** True when operand worklist `stk` contains a block reference at any depth. */
export function xaAirSbfBlkrefP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((!pairp(head(stk)))) {
    return xaAirSbfBlkrefP(tail(stk));
  } else if (al_eq(head(head(stk)), sym("blk-ref"))) {
    return true;
  } else {
    return xaAirSbfBlkrefP(xaAppendFast(head(stk), tail(stk)));
  }
}

/** Use records `(b pos kind x)` of every `var` (at any depth) of operand worklist `stk` into map `m`. */
export function xaAirSbfUseStk(stk: unknown, b: unknown, pos: unknown, kind: unknown, x: unknown, m: unknown): unknown {
  if ((stk === null)) {
    return m;
  } else {
    const o = head(stk);
    if ((!pairp(o))) {
      return xaAirSbfUseStk(tail(stk), b, pos, kind, x, m);
    } else if ((al_eq(head(o), sym("var")) && pairp(tail(o)))) {
      return xaAirSbfUseStk(tail(stk), b, pos, kind, x, xaAirSbfAdd(m, nth(1n, o), [b, pos, kind, x]));
    } else {
      return xaAirSbfUseStk(xaAppendFast(o, tail(stk)), b, pos, kind, x, m);
    }
  }
}

/** Variable names (at any depth) of operand worklist `stk`, consed onto `acc`. */
export function xaAirSbfVars(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const o = head(stk);
    if ((!pairp(o))) {
      return xaAirSbfVars(tail(stk), acc);
    } else if ((al_eq(head(o), sym("var")) && pairp(tail(o)))) {
      return xaAirSbfVars(tail(stk), cons(nth(1n, o), acc));
    } else {
      return xaAirSbfVars(xaAppendFast(o, tail(stk)), acc);
    }
  }
}

/**
 * Scan state `(defs uses pin)` with the arguments `args` (from index `j`) of an edge into block index `tg`: each
 * variable gets an 'arg use `(tg . j)` and joins the incoming list of that parameter.
 */
export function xaAirSbfArgUses(args: unknown, j: unknown, tg: unknown, b: unknown, pos: unknown, sc: unknown): unknown {
  if ((args === null)) {
    return sc;
  } else {
    const a = head(args);
    return xaAirSbfArgUses(tail(args), al_wrap((j + 1n)), tg, b, pos, (
      al_eq(xaAirVOpTag(a), sym("var"))
        ? [
          nth(0n, sc),
          xaAirSbfAdd(nth(1n, sc), xaAirVOpArg1(a), [b, pos, sym("arg"), cons(tg, j)]),
          xaAirSbfAdd(nth(2n, sc), xaAirSbfPkey(tg, j), xaAirVOpArg1(a))
        ]
        : sc
    ));
  }
}

/**
 * Scan state with the terminator operands `targs` of block `b`: jump and br targets bind arguments, and any other
 * operand is an opaque use.
 */
export function xaAirSbfTermUses(targs: unknown, b: unknown, pos: unknown, blkidx: unknown, sc: unknown): unknown {
  if ((targs === null)) {
    return sc;
  } else {
    const o = head(targs);
    const tg = (
      (pairp(o) && al_eq(xaAirVOpTag(o), sym("blk-ref")))
        ? (blkidx.get(xaAirVOpArg1(o)) ?? null)
        : null
    );
    return xaAirSbfTermUses(tail(targs), b, pos, blkidx, (
      (tg === null)
        ? [nth(0n, sc), xaAirSbfUseStk([o], b, pos, sym("opaque"), null, nth(1n, sc)), nth(2n, sc)]
        : xaAirSbfArgUses(xaAirVOpArg2(o), 0n, tg, b, pos, sc)
    ));
  }
}

/** Definition records `(b -1 nil j)` of the parameters `ps` (from index `j`) of block `b` into map `m`. */
export function xaAirSbfParamDefs(ps: unknown, j: unknown, b: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    return xaAirSbfParamDefs(tail(ps), al_wrap((j + 1n)), b, mapPut(m, xaAirVParamName(head(ps)), [b, -1n, null, j]));
  }
}

/**
 * Scan state with the instructions `i..n-1` of block `b`: definitions `(b i ins)` and their operand uses ('inst,
 * or 'opaque for an instruction that names a block).
 */
export function xaAirSbfScanInsts(insts: unknown, i: unknown, n: unknown, b: unknown, sc: unknown): unknown {
  if ((i >= n)) {
    return sc;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const args = xaAirInstArgs(ins);
    const d = xaAirPwfDst(ins);
    return xaAirSbfScanInsts(insts, al_wrap((i + 1n)), n, b, [
      ((d === null) ? nth(0n, sc) : mapPut(nth(0n, sc), d, [b, i, ins])),
      xaAirSbfUseStk(args, b, i, (al_truthy(xaAirSbfBlkrefP(args)) ? sym("opaque") : sym("inst")), ins, nth(1n, sc)),
      nth(2n, sc)
    ]);
  }
}

/** Scan state `(defs uses pin)` of the blocks `b..nb-1`; terminator uses sit at position `ninsts`. */
export function xaAirSbfScan(blocks: unknown, b: unknown, nb: unknown, blkidx: unknown, sc: unknown): unknown {
  if ((b >= nb)) {
    return sc;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const n = xaAirVNinsts(insts);
    const sc1 = xaAirSbfScanInsts(insts, 0n, n, b, [xaAirSbfParamDefs(xaAirBlkParams(blk), 0n, b, nth(0n, sc)), nth(1n, sc), nth(2n, sc)]);
    const term = xaAirBlkTerm(blk);
    return xaAirSbfScan(blocks, al_wrap((b + 1n)), nb, blkidx, ((term === null) ? sc1 : xaAirSbfTermUses(xaAirTermArgs(term), b, n, blkidx, sc1)));
  }
}

/**
 * Names the definition record `d` aliases: the alias operands of its instruction (xa-air-sbf-alias-ops), or every
 * argument passed to a block parameter.
 */
export function xaAirSbfDefLinks(d: unknown, pin: unknown): unknown {
  if ((d === null)) {
    return null;
  } else if ((nth(1n, d) === -1n)) {
    return (pin.get(xaAirSbfPkey(nth(0n, d), nth(3n, d))) ?? null);
  } else {
    return xaAirSbfVars(xaAirSbfAliasOps(nth(2n, d)), null);
  }
}

/**
 * Names the use records `us` of the SSA name `m` alias (the destination of an instruction that may return `m`, the
 * parameter a block argument binds), consed onto `acc`.
 */
export function xaAirSbfUseLinks(m: unknown, us: unknown, blocks: unknown, acc: unknown): unknown {
  if ((us === null)) {
    return acc;
  } else {
    const u = head(us);
    const k = nth(2n, u);
    const p = (
      al_eq(k, sym("arg"))
        ? nth(tail(nth(3n, u)), xaAirBlkParams(al_vec_ref(blocks, head(nth(3n, u)))))
        : null
    );
    const nm = (al_eq(k, sym("arg")) ? ((p === null) ? null : xaAirVParamName(p)) : ((al_eq(k, sym("inst")) && al_truthy(xaAirSbfNamesP(m, xaAirSbfAliasOps(nth(3n, u))))) ? xaAirPwfDst(nth(3n, u)) : null));
    return xaAirSbfUseLinks(m, tail(us), blocks, ((nm === null) ? acc : cons(nm, acc)));
  }
}

/** Class `cls` (name -> t) closed over the worklist `wl` (see xa-air-sbf-def-links and xa-air-sbf-use-links). */
export function xaAirSbfClass(wl: unknown, cls: unknown, defs: unknown, uses: unknown, pin: unknown, blocks: unknown): unknown {
  if ((wl === null)) {
    return cls;
  } else if (cls.has(head(wl))) {
    return xaAirSbfClass(tail(wl), cls, defs, uses, pin, blocks);
  } else {
    const m = head(wl);
    return xaAirSbfClass(xaAppendFast(
      xaAirSbfDefLinks((defs.get(m) ?? null), pin),
      xaAirSbfUseLinks(m, (uses.get(m) ?? null), blocks, tail(wl))
    ), mapPut(cls, m, true), defs, uses, pin, blocks);
  }
}

/**
 * True when every occurrence of SSA name `m` among call arguments `xs` (starting at 0-based index `j`) sits in a
 * direct `(var m)` operand whose bit is set in borrow mask `bm` (guaranteed non-escaping by `xa_comp_borrow.aln`).
 */
export function xaAirSbfBorrowArgsOkP(m: unknown, xs: unknown, j: unknown, bm: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else {
    const a = head(xs);
    if ((pairp(a) && al_eq(head(a), sym("var")) && pairp(tail(a)) && (tail(tail(a)) === null))) {
      if (al_equal(nth(1n, a), m)) {
        return (
          (j < 60n)
            ? (
              (!((bm & al_wrap((1n << (j & 63n)))) === 0n))
                ? xaAirSbfBorrowArgsOkP(m, tail(xs), al_wrap((j + 1n)), bm)
                : null
            )
            : null
        );
      } else {
        return xaAirSbfBorrowArgsOkP(m, tail(xs), al_wrap((j + 1n)), bm);
      }
    } else if (al_truthy(xaAirSbfNamesP(m, [a]))) {
      return null;
    } else {
      return xaAirSbfBorrowArgsOkP(m, tail(xs), al_wrap((j + 1n)), bm);
    }
  }
}

/**
 * True when `ins` is a direct `call` carrying a verified `(attr bmask B)` and every occurrence of `m` in its
 * operands is lent to a proven `&` borrow slot (never a non-borrowing sibling argument or callee).
 */
export function xaAirSbfBorrowCallP(m: unknown, ins: unknown): unknown {
  if ((!(al_equal(xaAirPwfOp(ins), "call")))) {
    return null;
  } else {
    const bh = xaAirVGetAttr(xaAirInstAttrs(ins), "bmask");
    const args = xaAirInstArgs(ins);
    return (
      pairp(bh)
        ? (
          numberp(tail(bh))
            ? (
              (tail(bh) > 0n)
                ? (
                  pairp(args)
                    ? (
                      (!(al_truthy(xaAirSbfNamesP(m, [head(args)]))))
                        ? xaAirSbfBorrowArgsOkP(m, tail(args), 0n, tail(bh))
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

/**
 * True when the use record `u` of the class member `m` neither extends the class (a block argument, an alias
 * operand) nor only reads its value (the builder length, predicate, both to-str calls, identity/nil tests, or a
 * verified `&` borrow slot of a direct `call`).
 */
export function xaAirSbfEscapeP(m: unknown, u: unknown): unknown {
  const k = nth(2n, u);
  if (al_eq(k, sym("arg"))) {
    return null;
  } else if ((!(al_eq(k, sym("inst"))))) {
    return true;
  } else {
    const ins = nth(3n, u);
    const op = xaAirPwfOp(ins);
    const rtn = (al_equal(op, "call.rt") ? xaAirVCalleeName(xaAirInstArgs(ins)) : null);
    return al_bool((!(al_truthy(xaAirSbfNamesP(m, xaAirSbfAliasOps(ins))) ||
      al_equal(op, "h.is") ||
      al_equal(op, "h.eq") ||
      al_equal(op, "h.null") ||
      al_equal(rtn, "rt_b_strbuf_len") ||
      al_equal(rtn, "rt_b_strbufp") ||
      al_equal(rtn, "rt_b_strbuf_to_str") ||
      al_equal(rtn, "rt_fbip_strbuf_to_str") ||
      al_truthy(xaAirSbfBorrowCallP(m, ins)))));
  }
}

/** True when some use record of `us` (the uses of class member `m`) escapes. */
export function xaAirSbfAnyEscapeP(m: unknown, us: unknown): unknown {
  if ((us === null)) {
    return null;
  } else if (al_truthy(xaAirSbfEscapeP(m, head(us)))) {
    return true;
  } else {
    return xaAirSbfAnyEscapeP(m, tail(us));
  }
}

/** True when some use record of `us` lies in block `x` after position `pos` (-2: anywhere in the block). */
export function xaAirSbfUseInP(us: unknown, x: unknown, pos: unknown): unknown {
  if ((us === null)) {
    return null;
  } else if (((nth(0n, head(us)) === x) && (nth(1n, head(us)) > pos))) {
    return true;
  } else {
    return xaAirSbfUseInP(tail(us), x, pos);
  }
}

/** Block indices of `xs` not in the set `seen`, consed onto `acc`. */
export function xaAirSbfUnseen(xs: unknown, seen: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else if (seen.has(head(xs))) {
    return xaAirSbfUnseen(tail(xs), seen, acc);
  } else {
    return xaAirSbfUnseen(tail(xs), mapPut(seen, head(xs), true), cons(head(xs), acc));
  }
}

/**
 * True when a use of `us` is reachable along the blocks of worklist `wl` before the path enters block `db` (the
 * value's definition block, nil when unknown); `seen` holds the blocks already queued.
 */
export function xaAirSbfReachP(wl: unknown, db: unknown, us: unknown, succ: unknown, seen: unknown): unknown {
  if ((wl === null)) {
    return null;
  } else {
    const x = head(wl);
    if (((!(db === null)) && (x === db))) {
      return xaAirSbfReachP(tail(wl), db, us, succ, seen);
    } else if (al_truthy(xaAirSbfUseInP(us, x, -2n))) {
      return true;
    } else {
      const nx = xaAirSbfUnseen((succ.get(x) ?? null), seen, null);
      return xaAirSbfReachP(xaAppendFast(nx, tail(wl)), db, us, succ, xaObjX64StrSet(nx, seen));
    }
  }
}

/**
 * True when class member `m` may be used after the freeze site at instruction `si` of block `sb`: a later use in
 * that block (unless `m` is only defined there after the site), or a use reachable from the block's successors.
 */
export function xaAirSbfLiveAfterP(m: unknown, sb: unknown, si: unknown, defs: unknown, uses: unknown, succ: unknown): unknown {
  const d = (defs.get(m) ?? null);
  const db = ((d === null) ? null : nth(0n, d));
  const us = (uses.get(m) ?? null);
  if (((!(db === null)) && (db === sb) && (nth(1n, d) > si))) {
    return null;
  } else if (al_truthy(xaAirSbfUseInP(us, sb, si))) {
    return true;
  } else {
    const s0 = (succ.get(sb) ?? null);
    return xaAirSbfReachP(s0, db, us, succ, xaObjX64StrSet(s0, new Map()));
  }
}

/** True when no member of `ms` escapes or is live after the freeze site at instruction `i` of block `b`. */
export function xaAirSbfMembersOkP(ms: unknown, b: unknown, i: unknown, defs: unknown, uses: unknown, succ: unknown): unknown {
  if ((ms === null)) {
    return true;
  } else if (al_truthy(xaAirSbfAnyEscapeP(head(ms), (uses.get(head(ms)) ?? null)))) {
    return null;
  } else if (al_truthy(xaAirSbfLiveAfterP(head(ms), b, i, defs, uses, succ))) {
    return null;
  } else {
    return xaAirSbfMembersOkP(tail(ms), b, i, defs, uses, succ);
  }
}

/**
 * Successor map (block index -> list) of the blocks `b..nb-1`: every block an instruction or the terminator names,
 * plus each handler block of `hl` (an exception may reach a handler from anywhere).
 */
export function xaAirSbfSucc(blocks: unknown, b: unknown, nb: unknown, blkidx: unknown, hl: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const r0 = xaAirPwfIrrInsts(insts, 0n, xaAirVNinsts(insts), blkidx, new Map());
    const r1 = ((term === null) ? r0 : xaAirPwfIrrStk(xaAirTermArgs(term), blkidx, r0));
    return xaAirSbfSucc(blocks, al_wrap((b + 1n)), nb, blkidx, hl, mapPut(m, b, xaAppendFast(hl, mapKeys(r1))));
  }
}

/** Indices of the handler blocks of `b..nb-1`, consed onto `acc`. */
export function xaAirSbfHandlers(blocks: unknown, b: unknown, nb: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else if (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, b)), "handler"))) {
    return xaAirSbfHandlers(blocks, al_wrap((b + 1n)), nb, cons(b, acc));
  } else {
    return xaAirSbfHandlers(blocks, al_wrap((b + 1n)), nb, acc);
  }
}

/**
 * Demoted site set ("b i" -> t) of the freeze sites among the instructions of the blocks `b..nb-1` (from
 * instruction `i`) that fail xa-air-sbf-members-ok-p.
 */
export function xaAirSbfDemote(blocks: unknown, b: unknown, nb: unknown, i: unknown, sc: unknown, succ: unknown, dem: unknown): unknown {
  if ((b >= nb)) {
    return dem;
  } else if ((i >= xaAirVNinsts(xaAirBlkInsts(al_vec_ref(blocks, b))))) {
    return xaAirSbfDemote(blocks, al_wrap((b + 1n)), nb, 0n, sc, succ, dem);
  } else {
    const ins = xaAirVInstAt(xaAirBlkInsts(al_vec_ref(blocks, b)), i);
    return xaAirSbfDemote(blocks, b, nb, al_wrap((i + 1n)), sc, succ, (
      (al_truthy(xaAirSbfSiteP(ins)) &&
        (!(al_truthy(xaAirSbfMembersOkP(mapKeys(xaAirSbfClass([xaAirVOpArg1(nth(1n, xaAirInstArgs(ins)))], new Map(), nth(0n, sc), nth(1n, sc), nth(2n, sc), blocks)), b, i, nth(0n, sc), nth(1n, sc), succ)))))
        ? mapPut(dem, xaAirSbfPkey(b, i), true)
        : dem
    ));
  }
}

/**
 * The instructions `i..n-1` of block `b` (list `acc` reversed in front) with every demoted site calling the copying
 * `rt_b_strbuf_to_str`, as a vector.
 */
export function xaAirSbfRwInsts(insts: unknown, i: unknown, n: unknown, b: unknown, dem: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = xaAirVInstAt(insts, i);
    return xaAirSbfRwInsts(insts, al_wrap((i + 1n)), n, b, dem, cons(
      (
        dem.has(xaAirSbfPkey(b, i))
          ? xaAirMkInst(
            xaAirInstDsts(ins),
            xaAirInstOp(ins),
            cons([sym("imm-sym"), "rt_b_strbuf_to_str"], tail(xaAirInstArgs(ins))),
            xaAirInstFacts(ins),
            xaAirInstSrc(ins),
            xaAirInstAttrs(ins)
          )
          : ins
      ),
      acc
    ));
  }
}

/** The blocks `b..nb-1` with their demoted sites rewritten (xa-air-sbf-rw-insts), as a list. */
export function xaAirSbfRwBlocks(blocks: unknown, b: unknown, nb: unknown, dem: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return reverse(acc);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    return xaAirSbfRwBlocks(blocks, al_wrap((b + 1n)), nb, dem, cons(
      xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        xaAirSbfRwInsts(insts, 0n, xaAirVNinsts(insts), b, dem, null),
        xaAirBlkTerm(blk),
        xaAirBlkAttrs(blk)
      ),
      acc
    ));
  }
}

/**
 * Check every freeze site of AIR-H function `fn` (see the section header): a site that fails calls the copying
 * `rt_b_strbuf_to_str` instead. A function without a site is returned unchanged after one scan.
 */
export function xaAirSbfFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = (vecp(blocks) ? al_len(blocks) : 0n);
  if ((!(al_truthy(xaAirSbfAnyP(blocks, 0n, nb, 0n))))) {
    return fn;
  } else {
    const blkidx = xaAirFnBlkidx(fn);
    const sc = xaAirSbfScan(blocks, 0n, nb, blkidx, [new Map(), new Map(), new Map()]);
    const succ = xaAirSbfSucc(blocks, 0n, nb, blkidx, xaAirSbfHandlers(blocks, 0n, nb, null), new Map());
    const dem = xaAirSbfDemote(blocks, 0n, nb, 0n, sc, succ, new Map());
    if ((al_len(dem) === 0n)) {
      return fn;
    } else {
      return xaAirOptRebuildFn(fn, xaAirListToVec(xaAirSbfRwBlocks(blocks, 0n, nb, dem, null)));
    }
  }
}

/**
 * Occurrences of the names of want among the edge arguments args of block b into block tgt (from position k),
 * prepended to acc as `(name b (tgt . position))`.
 */
export function xaAirPwfMemoOccArgs(args: unknown, b: bigint, tgt: unknown, k: bigint, want: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return acc;
  } else if ((pairp(head(args)) && al_eq(head(head(args)), sym("var")) && want.has(nth(1n, head(args))))) {
    return xaAirPwfMemoOccArgs(tail(args), b, tgt, al_wrap((k + 1n)), want, cons([nth(1n, head(args)), b, cons(tgt, k)], acc));
  } else {
    return xaAirPwfMemoOccArgs(tail(args), b, tgt, al_wrap((k + 1n)), want, acc);
  }
}

/**
 * Occurrences of the names of want among operands ops of block b, prepended to acc as `(name b where)`: where is
 * the instruction index, `(target . position)` for an edge argument, -1 for another terminator operand and -2 for a
 * parameter fact.
 */
export function xaAirPwfMemoOccOps(ops: unknown, b: bigint, where: unknown, want: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return acc;
  } else {
    const op = head(ops);
    if ((!pairp(op))) {
      return xaAirPwfMemoOccOps(tail(ops), b, where, want, acc);
    } else if (al_eq(head(op), sym("var"))) {
      return xaAirPwfMemoOccOps(tail(ops), b, where, want, (want.has(nth(1n, op)) ? cons([nth(1n, op), b, where], acc) : acc));
    } else if (al_eq(head(op), sym("blk-ref"))) {
      return xaAirPwfMemoOccOps(tail(ops), b, where, want, xaAirPwfMemoOccArgs(nth(2n, op), b, nth(1n, op), 0n, want, acc));
    } else if (al_eq(head(op), sym("sw-arm"))) {
      return xaAirPwfMemoOccOps(cons(nth(2n, op), tail(ops)), b, where, want, acc);
    } else {
      return xaAirPwfMemoOccOps(tail(ops), b, where, want, acc);
    }
  }
}

/** xa-air-pwf-memo-occ-ops over the operands and `len-of` facts of insts[i..n) of block b. */
export function xaAirPwfMemoOccInsts(insts: readonly unknown[], i: bigint, n: bigint, b: bigint, want: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(insts, i);
    return xaAirPwfMemoOccInsts(insts, al_wrap((i + 1n)), n, b, want, xaAirPwfMemoOccOps(xaAirOptLicmSinkFactOps(xaAirInstFacts(ins), xaAirInstArgs(ins)), b, i, want, acc));
  }
}

/** Every occurrence (xa-air-pwf-memo-occ-ops) of the names of want in blocks[b..nb), as a name -> list map. */
export function xaAirPwfMemoOcc(blocks: readonly unknown[], b: bigint, nb: bigint, want: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirPwfMemoGroup(acc, new Map());
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const a1 = xaAirPwfMemoOccOps(xaAirOptLicmSinkPfactOps(xaAirBlkParams(blk), null), b, -2n, want, acc);
    const a2 = xaAirPwfMemoOccInsts(insts, 0n, al_len(insts), b, want, a1);
    return xaAirPwfMemoOcc(blocks, al_wrap((b + 1n)), nb, want, ((term === null) ? a2 : xaAirPwfMemoOccOps(xaAirTermArgs(term), b, -1n, want, a2)));
  }
}

/** Groups occurrence records by name. */
export function xaAirPwfMemoGroup(os: unknown, acc: unknown): unknown {
  if ((os === null)) {
    return acc;
  } else {
    return xaAirPwfMemoGroup(tail(os), mapPut(acc, head(head(os)), cons(head(os), (acc.get(head(head(os))) ?? null))));
  }
}

/** Position of the parameter named v in the parameter list ps (from k), or -1. */
export function xaAirPwfMemoPpos(ps: unknown, v: unknown, k: bigint): bigint {
  if ((ps === null)) {
    return -1n;
  } else if (al_equal(xaAirVParamName(head(ps)), v)) {
    return k;
  } else {
    return xaAirPwfMemoPpos(tail(ps), v, al_wrap((k + 1n)));
  }
}

/** True when instruction ins is `(l.val.bits m)`, with m its only operand. */
export function xaAirPwfMemoBitsOfP(ins: unknown, m: unknown): unknown {
  const args = xaAirInstArgs(ins);
  return (
    al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.val.bits")
      ? (pairp(args) ? ((tail(args) === null) ? xaAirOptLicmSinkVarIsP(head(args), m) : null) : null)
      : null
  );
}

/**
 * Classifies the occurrences os of memo parameter m (position k of the block named hn): `(x w keeps)` with x the block
 * of its single nil test `(= (W i64) (l.val.bits m))` (w = its index) and keeps the occurrences outside the test and
 * the self edges (into hn at k); nil when m has a second test or a parameter-fact read.
 */
export function xaAirPwfMemoClassify(os: unknown, m: unknown, hn: unknown, k: bigint, blocks: readonly unknown[], st: unknown): unknown {
  if ((os === null)) {
    return st;
  } else {
    const o = head(os);
    const where = nth(2n, o);
    if ((pairp(where) && al_equal(head(where), hn) && (tail(where) === k))) {
      return xaAirPwfMemoClassify(tail(os), m, hn, k, blocks, st);
    } else if ((numberp(where) &&
      (where >= 0n) &&
      (nth(0n, st) < 0n) &&
      al_truthy(xaAirPwfMemoBitsOfP(al_vec_ref(xaAirBlkInsts(al_vec_ref(blocks, nth(1n, o))), where), m)))) {
      return xaAirPwfMemoClassify(tail(os), m, hn, k, blocks, [nth(1n, o), where, nth(2n, st)]);
    } else if ((numberp(where) && (where === -2n))) {
      return null;
    } else {
      return xaAirPwfMemoClassify(tail(os), m, hn, k, blocks, [nth(0n, st), nth(1n, st), cons(o, nth(2n, st))]);
    }
  }
}

/**
 * Raw parameter position of the pure memo parameter at position k of header block h (see the section header), or -1.
 * The memo m is pure when it has no parameter fact (nil must fit it), it is read only by one nil test (see
 * xa-air-pwf-memo-test-pos) and by the not-nil arm of that test, and every edge passing it back into h passes the raw
 * parameter unchanged too (xa-air-pwf-memo-pairs-ok-p).
 */
export function xaAirPwfMemoRawPos(h: bigint, k: bigint, blocks: readonly unknown[], blkidx: unknown, unsafe: unknown): bigint {
  const hb = al_vec_ref(blocks, h);
  const ps = xaAirBlkParams(hb);
  const m = (
    ((k < xaListLen(ps)) && (xaAirVParamFacts(nth(k, ps)) === null))
      ? xaAirVParamName(nth(k, ps))
      : null
  );
  const cl = (
    (m === null)
      ? null
      : xaAirPwfMemoClassify(((xaAirPwfMemoOcc(blocks, 0n, al_len(blocks), mapPut(new Map(), m, true), null)).get(m) ?? null), m, xaAirBlkName(hb), k, blocks, [-1n, -1n, null])
  );
  const pr = (
    ((cl === null) || (nth(0n, cl) < 0n) || (nth(2n, cl) === null) || pairp(tail(nth(2n, cl))))
      ? -1n
      : xaAirPwfMemoTestPos(nth(0n, cl), nth(1n, cl), head(nth(2n, cl)), m, ps, blocks, blkidx, unsafe)
  );
  if (((pr >= 0n) &&
    al_truthy(xaAirPwfMemoPairsOkP(blocks, 0n, al_len(blocks), xaAirBlkName(hb), k, pr, m, xaAirVParamName(nth(pr, ps)))))) {
    return pr;
  } else {
    return -1n;
  }
}

/**
 * True when every edge into the block named hn that passes the memo m at position k also passes the raw parameter
 * rn at position pr, checked over the terminators of blocks[b..nb): the memo then always boxes the current raw value,
 * or is nil.
 */
export function xaAirPwfMemoPairsOkP(blocks: readonly unknown[], b: bigint, nb: bigint, hn: unknown, k: bigint, pr: bigint, m: unknown, rn: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else if (al_truthy((() => {
    const term = xaAirBlkTerm(al_vec_ref(blocks, b));
    return (
      al_bool((!(term === null))) &&
      al_bool((!(al_truthy(xaAirPwfMemoPairsOpsP(xaAirTermArgs(term), hn, k, pr, m, rn)))))
    );
  })())) {
    return null;
  } else {
    return xaAirPwfMemoPairsOkP(blocks, al_wrap((b + 1n)), nb, hn, k, pr, m, rn);
  }
}

/** xa-air-pwf-memo-pairs-ok-p over the terminator operands ops (`blk-ref` targets, alone or in a `sw-arm`). */
export function xaAirPwfMemoPairsOpsP(ops: unknown, hn: unknown, k: bigint, pr: bigint, m: unknown, rn: unknown): unknown {
  if ((ops === null)) {
    return true;
  } else {
    const op = head(ops);
    const br = (al_eq(xaAirVOpTag(op), sym("blk-ref")) ? op : ((al_eq(xaAirVOpTag(op), sym("sw-arm")) && al_eq(xaAirVOpTag(nth(2n, op)), sym("blk-ref"))) ? nth(2n, op) : null));
    const args = (((!(br === null)) && al_equal(nth(1n, br), hn)) ? nth(2n, br) : null);
    return (
      al_truthy((
        (args === null)
          ? true
          : (
            (!(al_truthy(xaAirOptLicmSinkVarIsP(nth(k, args), m))))
              ? true
              : xaAirOptLicmSinkVarIsP(nth(pr, args), rn)
          )
      ))
        ? xaAirPwfMemoPairsOpsP(tail(ops), hn, k, pr, m, rn)
        : null
    );
  }
}

/**
 * Raw parameter position for the nil test at index w of block x and the single other read kp of the memo m: the test
 * is `(= (W i64) (l.val.bits m))`, `(= (C b1) (l.eq W (i 7)))` and the terminator `br C T F` of x (W and C read
 * nowhere else), x lies off every cycle (it runs at most once per call), and the arms qualify
 * (xa-air-pwf-memo-arms); else -1.
 */
export function xaAirPwfMemoTestPos(x: bigint, w: bigint, kp: unknown, m: unknown, ps: unknown, blocks: readonly unknown[], blkidx: unknown, unsafe: unknown): bigint {
  const xb = al_vec_ref(blocks, x);
  const insts = xaAirBlkInsts(xb);
  const wn = xaAirVDstName(xaAirOptLicmSinkDst(al_vec_ref(insts, w)));
  const term = xaAirBlkTerm(xb);
  const targs = ((term === null) ? null : xaAirTermArgs(term));
  const cn = (
    ((!(wn === null)) && (xaListLen(targs) === 3n) && al_eq(xaAirVOpTag(head(targs)), sym("var")))
      ? nth(1n, head(targs))
      : null
  );
  const ow = (
    (cn === null)
      ? null
      : xaAirPwfMemoOcc(blocks, 0n, al_len(blocks), mapPut(mapPut(new Map(), wn, true), cn, true), null)
  );
  if (((cn === null) || (!(al_equal(al_str(xaAirTermOp(term)), "br"))))) {
    return -1n;
  } else if ((!(al_truthy(xaAirPwfMemoEq7P((ow.get(wn) ?? null), wn, cn, insts, x))))) {
    return -1n;
  } else if ((!((xaListLen((ow.get(cn) ?? null)) === 1n) && al_equal(nth(2n, head((ow.get(cn) ?? null))), -1n)))) {
    return -1n;
  } else if (al_truthy(xaAirOptLicmSinkCycP(xaAirOptBlkSuccsOpt(xb, blkidx, null), x, -1n, new Map(), blocks, blkidx))) {
    return -1n;
  } else {
    return xaAirPwfMemoArms(nth(1n, targs), nth(2n, targs), kp, m, ps, x, blocks, blkidx, unsafe);
  }
}

/** True when the only read of wn (occurrences os) is `(= (C b1) (l.eq wn (i 7)))` in block x, C named cn. */
export function xaAirPwfMemoEq7P(os: unknown, wn: unknown, cn: unknown, insts: readonly unknown[], x: bigint): unknown {
  const o = ((xaListLen(os) === 1n) ? head(os) : null);
  const i = (((!(o === null)) && (nth(1n, o) === x) && numberp(nth(2n, o))) ? nth(2n, o) : -1n);
  const ins = ((i >= 0n) ? al_vec_ref(insts, i) : null);
  const ds = ((ins === null) ? null : xaAirOptLicmSinkDst(ins));
  const args = ((ds === null) ? null : xaAirInstArgs(ins));
  return (
    (!(ds === null))
      ? (
        al_equal(xaAirVDstName(ds), cn)
          ? (
            al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.eq")
              ? (
                (xaListLen(args) === 2n)
                  ? (
                    al_truthy(xaAirOptLicmSinkVarIsP(head(args), wn))
                      ? xaAirOptLicmSinkImmIsP(nth(1n, args), 7n)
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
 * Raw parameter position for the arms of the nil test in block x: the nil arm tr (a `blk-ref` without arguments)
 * holds exactly the box triple of a raw `f64` parameter of the header (ps; its position is the result), runs its
 * allocation where no raw pointer bits are live (it is not in the set unsafe) and joins the not-nil arm fr like m's
 * other read kp does (xa-air-pwf-memo-join-p); else -1.
 */
export function xaAirPwfMemoArms(tr: unknown, fr: unknown, kp: unknown, m: unknown, ps: unknown, x: bigint, blocks: readonly unknown[], blkidx: unknown, unsafe: unknown): bigint {
  const t0 = (
    (al_eq(xaAirVOpTag(tr), sym("blk-ref")) && (nth(2n, tr) === null))
      ? (blkidx.get(nth(1n, tr)) ?? null)
      : null
  );
  const ti = (((t0 === null) || unsafe.has(t0)) ? null : t0);
  const fi = (al_eq(xaAirVOpTag(fr), sym("blk-ref")) ? (blkidx.get(nth(1n, fr)) ?? null) : null);
  const tb = ((ti === null) ? null : al_vec_ref(blocks, ti));
  const tis = ((tb === null) ? null : xaAirBlkInsts(tb));
  const bx = (((!(tis === null)) && (al_len(tis) === 3n)) ? xaAirOptLicmSinkBoxAt(tis, 0n, 3n) : null);
  const xv = ((bx === null) ? null : nth(3n, xaAirInstArgs(al_vec_ref(tis, 1n))));
  const pr = (al_eq(xaAirVOpTag(xv), sym("var")) ? xaAirPwfMemoPpos(ps, nth(1n, xv), 0n) : -1n);
  if (((pr >= 0n) &&
    (!(fi === null)) &&
    al_equal(al_str(xaAirVParamType(nth(pr, ps))), "f64") &&
    al_truthy(xaAirPwfMemoJoinP(xaAirBlkTerm(tb), head(bx), fr, fi, kp, m, x, blocks)))) {
    return pr;
  } else {
    return -1n;
  }
}

/**
 * True when the nil arm's terminator tterm joins the not-nil arm fr (block fi) as m's other read kp does: either kp
 * is m passed at position q of x's edge into fr and tterm jumps to fr with the same arguments but the box r at q, or
 * kp is `ret m`, the whole of fr (entered from x without arguments), and tterm returns r.
 */
export function xaAirPwfMemoJoinP(tterm: unknown, r: unknown, fr: unknown, fi: bigint, kp: unknown, m: unknown, x: bigint, blocks: readonly unknown[]): unknown {
  const where = nth(2n, kp);
  const top = ((tterm === null) ? "" : al_str(xaAirTermOp(tterm)));
  const targs = ((tterm === null) ? null : xaAirTermArgs(tterm));
  const fb = al_vec_ref(blocks, fi);
  const fterm = xaAirBlkTerm(fb);
  const fargs = ((fterm === null) ? null : xaAirTermArgs(fterm));
  if ((pairp(where) &&
    (nth(1n, kp) === x) &&
    al_equal(head(where), nth(1n, fr)) &&
    al_equal(top, "jump") &&
    (xaListLen(targs) === 1n) &&
    al_eq(xaAirVOpTag(head(targs)), sym("blk-ref")) &&
    al_equal(nth(1n, head(targs)), nth(1n, fr)))) {
    return xaAirPwfMemoSameArgs(nth(2n, fr), nth(2n, head(targs)), tail(where), 0n, m, r);
  } else if ((al_equal(where, -1n) &&
    (nth(1n, kp) === fi) &&
    (nth(2n, fr) === null) &&
    al_equal(top, "ret") &&
    (xaListLen(targs) === 1n) &&
    al_truthy(xaAirOptLicmSinkVarIsP(head(targs), r)))) {
    return (
      (al_len(xaAirBlkInsts(fb)) === 0n)
        ? (
          al_equal(al_str(xaAirTermOp(fterm)), "ret")
            ? ((xaListLen(fargs) === 1n) ? xaAirOptLicmSinkVarIsP(head(fargs), m) : null)
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/**
 * True when the edge argument lists xs (of the test block) and ys (of the nil arm) agree everywhere but at position
 * q (counting from k), where xs passes m and ys passes r.
 */
export function xaAirPwfMemoSameArgs(xs: unknown, ys: unknown, q: bigint, k: bigint, m: unknown, r: unknown): unknown {
  if (((xs === null) && (ys === null))) {
    return true;
  } else if (((xs === null) || (ys === null))) {
    return null;
  } else if ((k === q)) {
    return (
      al_truthy(xaAirOptLicmSinkVarIsP(head(xs), m))
        ? (
          al_truthy(xaAirOptLicmSinkVarIsP(head(ys), r))
            ? xaAirPwfMemoSameArgs(tail(xs), tail(ys), q, al_wrap((k + 1n)), m, r)
            : null
        )
        : null
    );
  } else {
    return (
      al_equal(head(xs), head(ys))
        ? xaAirPwfMemoSameArgs(tail(xs), tail(ys), q, al_wrap((k + 1n)), m, r)
        : null
    );
  }
}

/** True when every occurrence among os that lies in block b or s is an edge argument into block hn at position k. */
export function xaAirPwfMemoOnlyP(os: unknown, b: bigint, s: bigint, hn: unknown, k: bigint): unknown {
  if ((os === null)) {
    return true;
  } else if (((!(nth(1n, head(os)) === b)) && (!(nth(1n, head(os)) === s)))) {
    return xaAirPwfMemoOnlyP(tail(os), b, s, hn, k);
  } else if (al_truthy((() => {
    const w = nth(2n, head(os));
    return (pairp(w) && (al_equal(head(w), hn) && al_bool((tail(w) === k))));
  })())) {
    return xaAirPwfMemoOnlyP(tail(os), b, s, hn, k);
  } else {
    return null;
  }
}

/** Set of the blocks of the occurrence records os. */
export function xaAirPwfMemoBlks(os: unknown, acc: unknown): unknown {
  if ((os === null)) {
    return acc;
  } else {
    return xaAirPwfMemoBlks(tail(os), mapPut(acc, nth(1n, head(os)), true));
  }
}

/**
 * True when a walk over successors from the blocks wl reaches a block of the set us without entering block b: the box
 * defined in b (read in us) is then still live where the walk starts (the header), so a nil memo there could give
 * one value two boxes. A path through b meets a fresh definition of the box instead.
 */
export function xaAirPwfMemoLiveP(wl: unknown, b: bigint, us: unknown, seen: unknown, blocks: readonly unknown[], blkidx: unknown): unknown {
  if ((wl === null)) {
    return null;
  } else if (((head(wl) === b) || seen.has(head(wl)))) {
    return xaAirPwfMemoLiveP(tail(wl), b, us, seen, blocks, blkidx);
  } else if (us.has(head(wl))) {
    return true;
  } else {
    return xaAirPwfMemoLiveP(xaRevPrepend(xaAirOptBlkSuccsOpt(al_vec_ref(blocks, head(wl)), blkidx, null), tail(wl)), b, us, mapPut(seen, head(wl), true), blocks, blkidx);
  }
}

/** True when block b is the only predecessor in the list ps. */
export function xaAirPwfMemoSolePredP(ps: unknown, b: bigint): unknown {
  if ((ps === null)) {
    return true;
  } else if ((head(ps) === b)) {
    return xaAirPwfMemoSolePredP(tail(ps), b);
  } else {
    return null;
  }
}

/**
 * Memo-nil edges of box candidate c among its occurrences os (all occurrences: oc): `(s hn k r xr pr)` for each edge
 * argument r of block s at position k into block hn whose parameter there is a pure memo pairing the raw position pr
 * (cache mc: "h:k" -> pr), when s is r's block or its single successor, r has no other read in either, and r is dead
 * at hn (xa-air-pwf-memo-live-p). Prepended to acc; returns `(acc . mc)`.
 */
export function xaAirPwfMemoCand(c: unknown, os: unknown, oc: unknown, blocks: readonly unknown[], blkidx: unknown, preds: unknown, mc: unknown, unsafe: unknown, acc: unknown): unknown {
  if ((os === null)) {
    return cons(acc, mc);
  } else {
    const where = nth(2n, head(os));
    const s = nth(1n, head(os));
    const h = (pairp(where) ? (blkidx.get(head(where)) ?? null) : null);
    const key = ((h === null) ? "" : (numberToString(h) + (":" + numberToString(tail(where)))));
    const pr = ((h === null) ? -1n : (mc.has(key) ? (mc.get(key) ?? null) : xaAirPwfMemoRawPos(h, tail(where), blocks, blkidx, unsafe)));
    const xop = nth(
      3n,
      xaAirInstArgs(al_vec_ref(xaAirBlkInsts(al_vec_ref(blocks, nth(2n, c))), al_wrap((nth(3n, c) + 1n))))
    );
    const xr = (al_eq(xaAirVOpTag(xop), sym("var")) ? nth(1n, xop) : null);
    const ok = (
      (pr >= 0n)
        ? (
          (!(xr === null))
            ? (
              al_truthy((
                (s === nth(2n, c))
                  ? true
                  : (
                    pairp((preds.get(s) ?? null))
                      ? xaAirPwfMemoSolePredP((preds.get(s) ?? null), nth(2n, c))
                      : null
                  )
              ))
                ? (
                  al_truthy(xaAirPwfMemoOnlyP((oc.get(nth(0n, c)) ?? null), nth(2n, c), s, head(where), tail(where)))
                    ? al_bool((!(al_truthy(xaAirPwfMemoLiveP([h], nth(2n, c), xaAirPwfMemoBlks((oc.get(nth(0n, c)) ?? null), new Map()), new Map(), blocks, blkidx)))))
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    return xaAirPwfMemoCand(c, tail(os), oc, blocks, blkidx, preds, ((h === null) ? mc : mapPut(mc, key, pr)), unsafe, (al_truthy(ok) ? cons([s, head(where), tail(where), nth(0n, c), xr, pr], acc) : acc));
  }
}

/** Memo-nil plan over the candidates: block -> list of its edges `(s hn k r xr pr)` (xa-air-pwf-memo-cand). */
export function xaAirPwfMemoPlan(cands: unknown, oc: unknown, blocks: readonly unknown[], blkidx: unknown, preds: unknown, mc: unknown, unsafe: unknown, acc: unknown): unknown {
  if ((cands === null)) {
    return acc;
  } else {
    const r = xaAirPwfMemoCand(head(cands), (oc.get(nth(0n, head(cands))) ?? null), oc, blocks, blkidx, preds, mc, unsafe, null);
    return xaAirPwfMemoPlan(tail(cands), oc, blocks, blkidx, preds, tail(r), unsafe, xaAirPwfMemoGroup(head(r), acc));
  }
}

/** args with position k replaced by v (from position i). */
export function xaAirPwfMemoSetNth(args: unknown, k: bigint, v: unknown, i: bigint, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else if ((i === k)) {
    return xaAirPwfMemoSetNth(tail(args), k, v, al_wrap((i + 1n)), cons(v, acc));
  } else {
    return xaAirPwfMemoSetNth(tail(args), k, v, al_wrap((i + 1n)), cons(head(args), acc));
  }
}

/**
 * Edge arguments args into block hn with each memo-nil edge of es that matches (its box at k, its raw value at pr)
 * passing the nil constant nv at k.
 */
export function xaAirPwfMemoRwArgs(hn: unknown, args: unknown, es: unknown, nv: unknown): unknown {
  if ((es === null)) {
    return args;
  } else if (al_truthy((() => {
    const e = head(es);
    return (
      al_equal(nth(1n, e), hn)
        ? (
          al_truthy(xaAirOptLicmSinkVarIsP(nth(nth(2n, e), args), nth(3n, e)))
            ? xaAirOptLicmSinkVarIsP(nth(nth(5n, e), args), nth(4n, e))
            : null
        )
        : null
    );
  })())) {
    return xaAirPwfMemoRwArgs(hn, xaAirPwfMemoSetNth(args, nth(2n, head(es)), [sym("var"), nv], 0n, null), tail(es), nv);
  } else {
    return xaAirPwfMemoRwArgs(hn, args, tail(es), nv);
  }
}

/**
 * Terminator operand op with the memo-nil edges es applied: a `blk-ref` (alone or as a `sw-arm` target) gets its
 * arguments rewritten (xa-air-pwf-memo-rw-args); any other operand is returned as is.
 */
export function xaAirPwfMemoRwOp(op: unknown, es: unknown, nv: unknown): unknown {
  if (al_eq(xaAirVOpTag(op), sym("blk-ref"))) {
    return [sym("blk-ref"), nth(1n, op), xaAirPwfMemoRwArgs(nth(1n, op), nth(2n, op), es, nv)];
  } else if ((al_eq(xaAirVOpTag(op), sym("sw-arm")) && al_eq(xaAirVOpTag(nth(2n, op)), sym("blk-ref")))) {
    const br = nth(2n, op);
    return [
      sym("sw-arm"),
      nth(1n, op),
      [sym("blk-ref"), nth(1n, br), xaAirPwfMemoRwArgs(nth(1n, br), nth(2n, br), es, nv)]
    ];
  } else {
    return op;
  }
}

/** Terminator operands ops with the memo-nil edges es applied (xa-air-pwf-memo-rw-op). */
export function xaAirPwfMemoRwOps(ops: unknown, es: unknown, nv: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    return xaAirPwfMemoRwOps(tail(ops), es, nv, cons(xaAirPwfMemoRwOp(head(ops), es, nv), acc));
  }
}

/**
 * Applies the memo-nil plan to blocks[b..nb): each planned block ends with a fresh `(h.const nil)` that its edges pass
 * (names from id, kept clear of valtbl). Returns the new block vector.
 */
export function xaAirPwfMemoApply(blocks: readonly unknown[], b: bigint, nb: bigint, plan: unknown, valtbl: unknown, id: bigint, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const es = (plan.get(b) ?? null);
    if ((es === null)) {
      return xaAirPwfMemoApply(blocks, al_wrap((b + 1n)), nb, plan, valtbl, id, cons(blk, acc));
    } else {
      const fr = xaAirOptFreshVar("kn_", id, valtbl);
      const insts = xaAirBlkInsts(blk);
      const term = xaAirBlkTerm(blk);
      const nc = xaAirMkInst([[head(fr), "val"]], "h.const", [[sym("imm-nil")]], [["tag", 7n]], null, null);
      const ninsts = xaAirListToVec(xaAppendFast(xaAirOptLicmVecToList(insts, al_wrap((al_len(insts) - 1n)), null), [nc]));
      const nterm = xaAirMkTerm(
        xaAirTermOp(term),
        xaAirPwfMemoRwOps(xaAirTermArgs(term), es, head(fr), null),
        xaAirTermSrc(term),
        xaAirTermAttrs(term)
      );
      return xaAirPwfMemoApply(blocks, al_wrap((b + 1n)), nb, plan, valtbl, tail(fr), cons(
        xaAirMkBlk(
          xaAirBlkId(blk),
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          ninsts,
          nterm,
          xaAirBlkAttrs(blk)
        ),
        acc
      ));
    }
  }
}

/**
 * Blocks with the memo-nil edges of the candidates applied (see the section header), or blocks itself; no re-boxing
 * site may sit in a block of the set unsafe (xa-air-pwf-gc-unsafe).
 */
export function xaAirPwfMemoRun(blocks: readonly unknown[], nb: bigint, cands: unknown, blkidx: unknown, valtbl: unknown, unsafe: unknown): unknown {
  const oc = xaAirPwfMemoOcc(blocks, 0n, nb, xaAirSroaDefsDsts(cands, new Map()), null);
  const plan = xaAirPwfMemoPlan(cands, oc, blocks, blkidx, nth(0n, xaAirOptBlksPri(blocks, blkidx)), new Map(), unsafe, new Map());
  if ((al_len(plan) === 0n)) {
    return blocks;
  } else {
    return xaAirPwfMemoApply(blocks, 0n, nb, plan, valtbl, 0n, null);
  }
}

/**
 * True when a value of type ty is raw bits that a moving GC does not update: anything but `val` (rooted), `b1` and
 * `ptr` (which never crosses a block, rule P1).
 */
export function xaAirPwfGcRawTyP(ty: unknown): unknown {
  const s = al_str(ty);
  return al_bool((!(al_equal(s, "val") || al_equal(s, "b1") || al_equal(s, "ptr"))));
}

/** True when an operand is an immediate within the low 3 tag bits (0..7). */
export function xaAirPwfGcLowImmP(op: unknown): unknown {
  return (
    al_eq(xaAirVOpTag(op), sym("imm-i")) &&
    (
      numberp(xaAirVOpArg1(op)) &&
      (al_bool((xaAirVOpArg1(op) >= 0n)) && al_bool((xaAirVOpArg1(op) <= 7n)))
    )
  );
}

/**
 * True when instruction ins (opcode opstr) yields pointer bits: `l.val.bits` of a `val` not proven a non-pointer (by
 * its facts in valtbl or a definition in the set np), `l.ptr.to.i64`, the heap pointer or limit, or any other non-load
 * instruction with a tainted operand (set tm), except `(l.and w m)` with 0 <= m <= 7: an object moves to another
 * 8-aligned address, so its tag bits stay.
 */
export function xaAirPwfGcTaintsP(ins: unknown, opstr: unknown, tm: unknown, np: unknown, valtbl: unknown): unknown {
  const args = xaAirInstArgs(ins);
  if (al_equal(opstr, "l.val.bits")) {
    const a = (pairp(args) ? head(args) : null);
    return (
      al_eq(xaAirVOpTag(a), sym("var")) &&
      (
        al_bool((!np.has(xaAirVOpArg1(a)))) &&
        al_bool((!(al_truthy(xaAirOptLicmNonptrFactsP(xaAirOptLicmFactsOf(xaAirVOpArg1(a), valtbl))))))
      )
    );
  } else if ((al_equal(opstr, "l.ptr.to.i64") || al_equal(opstr, "l.hp.get") || al_equal(opstr, "l.hl.get"))) {
    return true;
  } else if ((al_truthy(stringEqAt(opstr, 0n, "l.load")) || al_equal(opstr, "l.tc.load"))) {
    return null;
  } else if ((al_equal(opstr, "l.and") &&
    pairp(args) &&
    pairp(tail(args)) &&
    (al_truthy(xaAirPwfGcLowImmP(head(args))) || al_truthy(xaAirPwfGcLowImmP(nth(1n, args)))))) {
    return null;
  } else {
    return xaAirLR1wAnyTaintedP(args, tm);
  }
}

/** tm with every raw-typed destination of ds added. */
export function xaAirPwfGcTaintDsts(ds: unknown, tm: unknown): unknown {
  if ((ds === null)) {
    return tm;
  } else if (al_truthy(xaAirPwfGcRawTyP(xaAirVParamType(head(ds))))) {
    return xaAirPwfGcTaintDsts(tail(ds), mapPut(tm, xaAirVDstName(head(ds)), true));
  } else {
    return xaAirPwfGcTaintDsts(tail(ds), tm);
  }
}

/** Taint of the instructions insts[i..n) (see xa-air-pwf-gc-taints-p), added to tm. */
export function xaAirPwfGcTaintInsts(insts: readonly unknown[], i: bigint, n: bigint, tm: unknown, np: unknown, valtbl: unknown): unknown {
  if ((i >= n)) {
    return tm;
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    return xaAirPwfGcTaintInsts(insts, al_wrap((i + 1n)), n, (
      (pairp(ds) &&
        al_truthy(xaAirPwfGcTaintsP(ins, xaAirOptLicmOpstr(xaAirInstOp(ins)), tm, np, valtbl)))
        ? xaAirPwfGcTaintDsts(ds, tm)
        : tm
    ), np, valtbl);
  }
}

/** tm with each raw-typed parameter of ps added whose edge argument (args, in order) is tainted. */
export function xaAirPwfGcTaintParams(ps: unknown, args: unknown, tm: unknown): unknown {
  if (((ps === null) || (args === null))) {
    return tm;
  } else if ((al_truthy(xaAirPwfGcRawTyP(xaAirVParamType(head(ps)))) &&
    al_truthy(xaAirLR1wTaintedOpP(head(args), tm)))) {
    return xaAirPwfGcTaintParams(tail(ps), tail(args), mapPut(tm, xaAirVParamName(head(ps)), true));
  } else {
    return xaAirPwfGcTaintParams(tail(ps), tail(args), tm);
  }
}

/** Taint of the block parameters fed by the edges among terminator operands ops (`blk-ref` and `sw-arm` targets). */
export function xaAirPwfGcTaintEdges(ops: unknown, tm: unknown, blocks: readonly unknown[], blkidx: unknown): unknown {
  if ((ops === null)) {
    return tm;
  } else {
    const op = head(ops);
    if (al_eq(xaAirVOpTag(op), sym("blk-ref"))) {
      const bi = (blkidx.get(nth(1n, op)) ?? null);
      return xaAirPwfGcTaintEdges(tail(ops), (
        (bi === null)
          ? tm
          : xaAirPwfGcTaintParams(xaAirBlkParams(al_vec_ref(blocks, bi)), nth(2n, op), tm)
      ), blocks, blkidx);
    } else if (al_eq(xaAirVOpTag(op), sym("sw-arm"))) {
      return xaAirPwfGcTaintEdges(cons(nth(2n, op), tail(ops)), tm, blocks, blkidx);
    } else {
      return xaAirPwfGcTaintEdges(tail(ops), tm, blocks, blkidx);
    }
  }
}

/** Set of the `val`s that non-pointer instructions (xa-air-opt-licm-nonptr-def-p) define in insts[i..n), added to acc. */
export function xaAirPwfGcNpInsts(insts: readonly unknown[], i: bigint, n: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirOptLicmSinkDst(ins);
    return xaAirPwfGcNpInsts(insts, al_wrap((i + 1n)), n, (
      ((!(ds === null)) &&
        al_truthy(xaAirOptLicmNonptrDefP(xaAirOptLicmOpstr(xaAirInstOp(ins)), xaAirInstArgs(ins))))
        ? mapPut(acc, xaAirVDstName(ds), true)
        : acc
    ));
  }
}

/** xa-air-pwf-gc-np-insts over blocks[b..nb). */
export function xaAirPwfGcNpBlks(blocks: readonly unknown[], b: bigint, nb: bigint, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirPwfGcNpBlks(blocks, al_wrap((b + 1n)), nb, xaAirPwfGcNpInsts(insts, 0n, al_len(insts), acc));
  }
}

/** One taint round over blocks[b..nb): instructions in order, then the edges into block parameters. */
export function xaAirPwfGcTaintBlks(blocks: readonly unknown[], b: bigint, nb: bigint, tm: unknown, np: unknown, valtbl: unknown, blkidx: unknown): unknown {
  if ((b >= nb)) {
    return tm;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const tm1 = xaAirPwfGcTaintInsts(insts, 0n, al_len(insts), tm, np, valtbl);
    const term = xaAirBlkTerm(blk);
    return xaAirPwfGcTaintBlks(blocks, al_wrap((b + 1n)), nb, ((term === null) ? tm1 : xaAirPwfGcTaintEdges(xaAirTermArgs(term), tm1, blocks, blkidx)), np, valtbl, blkidx);
  }
}

/**
 * Taint set of a function: the raw values that may hold moving-GC pointer bits, a fixpoint of
 * xa-air-pwf-gc-taint-blks (the set only grows); np is xa-air-pwf-gc-np-blks of the whole function.
 */
export function xaAirPwfGcTaint(blocks: readonly unknown[], nb: bigint, np: unknown, valtbl: unknown, blkidx: unknown, tm: unknown): unknown {
  const tm1 = xaAirPwfGcTaintBlks(blocks, 0n, nb, tm, np, valtbl, blkidx);
  if ((al_len(tm1) === al_len(tm))) {
    return tm1;
  } else {
    return xaAirPwfGcTaint(blocks, nb, np, valtbl, blkidx, tm1);
  }
}

/** Tainted operands among ops (edge arguments included) that the set def does not hold, added to the set acc. */
export function xaAirPwfGcExposedOps(ops: unknown, tm: unknown, def: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return acc;
  } else {
    const op = head(ops);
    if ((!pairp(op))) {
      return xaAirPwfGcExposedOps(tail(ops), tm, def, acc);
    } else if (al_eq(head(op), sym("var"))) {
      return xaAirPwfGcExposedOps(tail(ops), tm, def, ((tm.has(nth(1n, op)) && (!(def.has(nth(1n, op))))) ? mapPut(acc, nth(1n, op), true) : acc));
    } else if (al_eq(head(op), sym("blk-ref"))) {
      return xaAirPwfGcExposedOps(xaRevPrepend(nth(2n, op), tail(ops)), tm, def, acc);
    } else if (al_eq(head(op), sym("sw-arm"))) {
      return xaAirPwfGcExposedOps(cons(nth(2n, op), tail(ops)), tm, def, acc);
    } else {
      return xaAirPwfGcExposedOps(tail(ops), tm, def, acc);
    }
  }
}

/** Set of the destination names of ds added to acc. */
export function xaAirPwfGcDefDsts(ds: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return acc;
  } else {
    return xaAirPwfGcDefDsts(tail(ds), mapPut(acc, xaAirVDstName(head(ds)), true));
  }
}

/**
 * `(ub . db)` of a block from insts[i..n) and its terminator term: ub the tainted values it reads before any
 * definition in the block (its parameters count as read), db the names its instructions define.
 */
export function xaAirPwfGcUbdb(insts: readonly unknown[], i: bigint, n: bigint, term: unknown, tm: unknown, ub: unknown, db: unknown): unknown {
  if ((i >= n)) {
    return cons(((term === null) ? ub : xaAirPwfGcExposedOps(xaAirTermArgs(term), tm, db, ub)), db);
  } else {
    const ins = al_vec_ref(insts, i);
    return xaAirPwfGcUbdb(insts, al_wrap((i + 1n)), n, term, tm, xaAirPwfGcExposedOps(xaAirInstArgs(ins), tm, db, ub), xaAirPwfGcDefDsts(xaAirInstDsts(ins), db));
  }
}

/** Union of the live-in sets lin of the blocks of the successor list ss, added to acc. */
export function xaAirPwfGcOut(ss: unknown, lin: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return acc;
  } else {
    const s = (lin.get(head(ss)) ?? null);
    return xaAirPwfGcOut(tail(ss), lin, ((s === null) ? acc : xaAirOptLicmOptionalLoop(mapKeys(s), new Map(), acc)));
  }
}

/**
 * Tainted values live at the top of block b, after its parameters: ub(b) and the values live out of b that b does
 * not define (ubdm: block -> `(ub . db)`, lin: block -> live-in set).
 */
export function xaAirPwfGcTop(b: bigint, blocks: readonly unknown[], blkidx: unknown, ubdm: unknown, lin: unknown): unknown {
  const ud = (ubdm.get(b) ?? null);
  return xaAirOptLicmOptionalLoop(
    mapKeys(xaAirPwfGcOut(xaAirOptBlkSuccsOpt(al_vec_ref(blocks, b), blkidx, null), lin, new Map())),
    tail(ud),
    head(ud)
  );
}

/**
 * One backward liveness round over the block list ord; returns `(lin . changed)`. A block's live-in set is its top
 * set (xa-air-pwf-gc-top) without its own parameters; the sets only grow.
 */
export function xaAirPwfGcLiveRound(ord: unknown, blocks: readonly unknown[], blkidx: unknown, ubdm: unknown, lin: unknown, changed: unknown): unknown {
  if ((ord === null)) {
    return cons(lin, changed);
  } else {
    const b = head(ord);
    const top = xaAirPwfGcTop(b, blocks, blkidx, ubdm, lin);
    const in_ = xaAirOptLicmOptionalLoop(
      mapKeys(top),
      xaBeLeafNnzPmap(xaAirBlkParams(al_vec_ref(blocks, b)), new Map()),
      new Map()
    );
    const old = (lin.get(b) ?? null);
    if ((al_len(in_) > ((old === null) ? 0n : al_len(old)))) {
      return xaAirPwfGcLiveRound(tail(ord), blocks, blkidx, ubdm, mapPut(lin, b, in_), true);
    } else {
      return xaAirPwfGcLiveRound(tail(ord), blocks, blkidx, ubdm, lin, changed);
    }
  }
}

/** Fixpoint of xa-air-pwf-gc-live-round. */
export function xaAirPwfGcLiveFix(ord: unknown, blocks: readonly unknown[], blkidx: unknown, ubdm: unknown, lin: unknown): unknown {
  const r = xaAirPwfGcLiveRound(ord, blocks, blkidx, ubdm, lin, null);
  if (al_truthy(tail(r))) {
    return xaAirPwfGcLiveFix(ord, blocks, blkidx, ubdm, head(r));
  } else {
    return head(r);
  }
}

/** Block -> `(ub . db)` map (xa-air-pwf-gc-ubdb) of the blocks of the list ord. */
export function xaAirPwfGcUbdm(ord: unknown, blocks: readonly unknown[], tm: unknown, acc: unknown): unknown {
  if ((ord === null)) {
    return acc;
  } else {
    const blk = al_vec_ref(blocks, head(ord));
    const insts = xaAirBlkInsts(blk);
    return xaAirPwfGcUbdm(tail(ord), blocks, tm, mapPut(acc, head(ord), xaAirPwfGcUbdb(insts, 0n, al_len(insts), xaAirBlkTerm(blk), tm, new Map(), new Map())));
  }
}

/** Set of the blocks of ord whose top (xa-air-pwf-gc-top) holds a live tainted value, added to acc. */
export function xaAirPwfGcUnsafeSet(ord: unknown, blocks: readonly unknown[], blkidx: unknown, ubdm: unknown, lin: unknown, acc: unknown): unknown {
  if ((ord === null)) {
    return acc;
  } else {
    return xaAirPwfGcUnsafeSet(tail(ord), blocks, blkidx, ubdm, lin, (
      (al_len(xaAirPwfGcTop(head(ord), blocks, blkidx, ubdm, lin)) > 0n)
        ? mapPut(acc, head(ord), true)
        : acc
    ));
  }
}

/**
 * Blocks where a new allocation at the top would be a safepoint crossed by raw pointer bits (taint set tm): after a
 * moving GC there, such a value would still hold the object's old address. rpo is the reachable block order.
 */
export function xaAirPwfGcUnsafe(rpo: unknown, blocks: readonly unknown[], blkidx: unknown, tm: unknown): unknown {
  const ord = reverse(rpo);
  const ubdm = xaAirPwfGcUbdm(ord, blocks, tm, new Map());
  return xaAirPwfGcUnsafeSet(ord, blocks, blkidx, ubdm, xaAirPwfGcLiveFix(ord, blocks, blkidx, ubdm, new Map()), new Map());
}

/**
 * Wrapping-safe signed 64-bit interval addition or subtraction of two known intervals `(lo . hi)`, else nil.
 * Pre-checks all bounds against `[-2^63, 2^63-1]` before adding/subtracting and enforces `lo <= hi`.
 */
export function xaAirOptLDpSrngBinop(subP: unknown, ra: unknown, rb: unknown): unknown {
  if (((ra === null) ||
    (rb === null) ||
    (head(ra) === null) ||
    (tail(ra) === null) ||
    (head(rb) === null) ||
    (tail(rb) === null))) {
    return null;
  } else {
    const alo = head(ra);
    const ahi = tail(ra);
    const blo = head(rb);
    const bhi = tail(rb);
    if ((!(al_truthy(xaAirOptKbWordP(alo)) &&
      al_truthy(xaAirOptKbWordP(ahi)) &&
      (alo <= ahi) &&
      al_truthy(xaAirOptKbWordP(blo)) &&
      al_truthy(xaAirOptKbWordP(bhi)) &&
      (blo <= bhi)))) {
      return null;
    } else if (al_truthy(subP)) {
      if ((((bhi <= 0n) || (alo >= (-9223372036854775808n + bhi))) &&
        ((blo >= 0n) || (ahi <= (9223372036854775807n + blo))))) {
        const lo = (alo - bhi);
        const hi = (ahi - blo);
        if (((lo <= hi) && (lo >= -9223372036854775808n) && (hi <= 9223372036854775807n))) {
          return cons(lo, hi);
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else if ((((blo >= 0n) || (alo >= (-9223372036854775808n - blo))) &&
      ((bhi <= 0n) || (ahi <= (9223372036854775807n - bhi))))) {
      const lo = (alo + blo);
      const hi = (ahi + bhi);
      if (((lo <= hi) && (lo >= -9223372036854775808n) && (hi <= 9223372036854775807n))) {
        return cons(lo, hi);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Binds `i64` block parameter names in `params` to their edge argument intervals evaluated under `srng0`. */
export function xaAirOptLDpBindParams(params: unknown, eargs: unknown, srng0: unknown, srng: unknown): unknown {
  if (((params === null) || (eargs === null))) {
    return srng;
  } else {
    const p = head(params);
    const pn = xaAirVParamName(p);
    const ty = al_str(xaAirVParamType(p));
    const r = (al_equal(ty, "i64") ? xaAirOptLDpOpSrng(head(eargs), srng0) : null);
    const s1 = ((r === null) ? (srng.has(pn) ? mapDel(srng, pn) : srng) : mapPut(srng, pn, r));
    return xaAirOptLDpBindParams(tail(params), tail(eargs), srng0, s1);
  }
}

/** Computes the interval hull of two `(lo . hi)` intervals (nil = unbounded endpoint or top). */
// local
function xaAirOptLDpRngHull(r1: unknown, r2: unknown): unknown {
  if (((r1 === null) || (r2 === null))) {
    return null;
  } else {
    const l1 = head(r1);
    const h1 = tail(r1);
    const l2 = head(r2);
    const h2 = tail(r2);
    const lo = (((l1 === null) || (l2 === null)) ? null : ((l1 < l2) ? l1 : l2));
    const hi = (((h1 === null) || (h2 === null)) ? null : ((h1 > h2) ? h1 : h2));
    if (((lo === null) && (hi === null))) {
      return null;
    } else {
      return cons(lo, hi);
    }
  }
}

/** Tail-recursive key walk joining two `srng` interval maps into their sound intersection hull. */
// local
function xaAirOptLDpSrngJoinLoop(ks: unknown, s1: unknown, s2: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const h = (s2.has(k) ? xaAirOptLDpRngHull((s1.get(k) ?? null), (s2.get(k) ?? null)) : null);
    return xaAirOptLDpSrngJoinLoop(tail(ks), s1, s2, ((h === null) ? acc : mapPut(acc, k, h)));
  }
}

/** Sound interval-map join across two predecessor CFG edges. */
// local
function xaAirOptLDpSrngJoin(s1: unknown, s2: unknown): unknown {
  if (al_eq(s1, s2)) {
    return s1;
  } else if (((al_len(s1) === 0n) || (al_len(s2) === 0n))) {
    return new Map();
  } else if ((al_len(s1) <= al_len(s2))) {
    return xaAirOptLDpSrngJoinLoop(mapKeys(s1), s1, s2, new Map());
  } else {
    return xaAirOptLDpSrngJoinLoop(mapKeys(s2), s2, s1, new Map());
  }
}

/** Collects all backedge predecessors of `tid` (predecessors other than `from-b`). */
export function xaAirOptLDpBackPreds(ps: unknown, fromB: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else if ((head(ps) === fromB)) {
    return xaAirOptLDpBackPreds(tail(ps), fromB, acc);
  } else {
    return xaAirOptLDpBackPreds(tail(ps), fromB, cons(head(ps), acc));
  }
}

/** True when `blk` has only `jump`/`br`/`ret`/`trap`/`unreachable` terminators and zero `h.case`/`h.catch.enter` ops. */
// local
function xaAirOptLDpLoopBlkOkP(blk: unknown): unknown {
  const tm = xaAirBlkTerm(blk);
  const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
  return (
    (al_equal(top, "jump") ||
      al_equal(top, "br") ||
      al_equal(top, "ret") ||
      al_equal(top, "trap") ||
      al_equal(top, "unreachable"))
      ? xaAirOptSuNoAbnInstsP(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)))
      : null
  );
}

/** Backward BFS from backedge predecessors `wl` to collect a bounded natural loop body (<= 32 blocks) dominated by `tid`. */
// local
function xaAirOptLDpCollectBfs(wl: unknown, tid: unknown, predsM: unknown, idom: unknown, blocks: unknown, rpoPos: unknown, body: unknown): unknown {
  if ((wl === null)) {
    return body;
  } else {
    const b = head(wl);
    if (body.has(b)) {
      return xaAirOptLDpCollectBfs(tail(wl), tid, predsM, idom, blocks, rpoPos, body);
    } else if (((al_len(body) >= 32n) ||
      (xaAirOptRnGet(rpoPos, b) === null) ||
      (!(al_truthy(xaAirVDomP(tid, b, idom)))) ||
      (!(al_truthy(xaAirOptLDpLoopBlkOkP(al_vec_ref(blocks, b))))))) {
      return null;
    } else {
      const ps = ((b === tid) ? null : (predsM.get(b) ?? null));
      return xaAirOptLDpCollectBfs(append(ps, tail(wl)), tid, predsM, idom, blocks, rpoPos, mapPut(body, b, true));
    }
  }
}

/** Inserts block id `b` into ascending `rpo-pos`-sorted list `xs`. */
// local
function xaAirOptLDpInsRpo(b: unknown, xs: unknown, rpoPos: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(cons(b, acc));
  } else {
    const rb = xaAirOptRnGet(rpoPos, b);
    const rx = xaAirOptRnGet(rpoPos, head(xs));
    if (((!(rb === null)) && (!(rx === null)) && (rb < rx))) {
      return xaRevPrepend(acc, cons(b, xs));
    } else {
      return xaAirOptLDpInsRpo(b, tail(xs), rpoPos, cons(head(xs), acc));
    }
  }
}

/** Sorts block IDs `ks` in ascending RPO rank order. */
// local
function xaAirOptLDpSortRpo(ks: unknown, rpoPos: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaAirOptLDpSortRpo(tail(ks), rpoPos, xaAirOptLDpInsRpo(head(ks), acc, rpoPos, null));
  }
}

/** Returns the sole `blk-ref` to `tname` in block `bid`'s `jump`/`br` terminator, or nil if absent or ambiguous. */
// local
function xaAirOptLDpSoleBref(bid: unknown, tname: unknown, blocks: unknown): unknown {
  const tm = xaAirBlkTerm(al_vec_ref(blocks, bid));
  const op = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
  const args = ((tm === null) ? null : xaAirTermArgs(tm));
  if ((al_equal(op, "jump") &&
    pairp(args) &&
    al_eq(xaAirVOpTag(head(args)), sym("blk-ref")) &&
    al_equal(xaAirVOpArg1(head(args)), tname))) {
    return head(args);
  } else if ((al_equal(op, "br") && pairp(args) && pairp(tail(args)) && pairp(tail(tail(args))))) {
    const t1 = nth(1n, args);
    const f1 = nth(2n, args);
    const mt = (al_eq(xaAirVOpTag(t1), sym("blk-ref")) && al_equal(xaAirVOpArg1(t1), tname));
    const mf = (al_eq(xaAirVOpTag(f1), sym("blk-ref")) && al_equal(xaAirVOpArg1(f1), tname));
    if ((al_truthy(mt) && (!al_truthy(mf)))) {
      return t1;
    } else if ((al_truthy(mf) && (!al_truthy(mt)))) {
      return f1;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Finds the defining `(op a b)` comparison for SSA name `cname` in `blk` (or fallback `cmp-m`), else nil. */
// local
function xaAirOptLDpFindCmpLoop(insts: readonly unknown[], i: bigint, cname: unknown): unknown {
  if ((i < 0n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    if ((pairp(ds) && (tail(ds) === null) && al_equal(xaAirVDstName(head(ds)), cname))) {
      const op = al_str(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      if ((al_truthy(xaAirOptLCmpOpP(op)) && pairp(as) && pairp(tail(as)))) {
        return [op, head(as), nth(1n, as)];
      } else {
        return null;
      }
    } else {
      return xaAirOptLDpFindCmpLoop(insts, al_wrap((i - 1n)), cname);
    }
  }
}

/** Returns constant step `K > 0` (<= 1048576) if `arg` is `(l.add p K)` defined in `blk`, else nil. */
// local
function xaAirOptLDpFindStepLoop(insts: readonly unknown[], i: bigint, vn: unknown, pn: unknown): unknown {
  if ((i < 0n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    if ((pairp(ds) && (tail(ds) === null) && al_equal(xaAirVDstName(head(ds)), vn))) {
      const op = al_str(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      if ((al_equal(op, "l.add") && pairp(as) && pairp(tail(as)))) {
        const a = head(as);
        const b = nth(1n, as);
        if ((al_eq(xaAirVOpTag(a), sym("var")) &&
          al_equal(xaAirVOpArg1(a), pn) &&
          al_eq(xaAirVOpTag(b), sym("imm-i")) &&
          numberp(xaAirVOpArg1(b)) &&
          (!f64p(xaAirVOpArg1(b))) &&
          (xaAirVOpArg1(b) > 0n) &&
          (xaAirVOpArg1(b) <= 1048576n))) {
          return xaAirVOpArg1(b);
        } else if ((al_eq(xaAirVOpTag(b), sym("var")) &&
          al_equal(xaAirVOpArg1(b), pn) &&
          al_eq(xaAirVOpTag(a), sym("imm-i")) &&
          numberp(xaAirVOpArg1(a)) &&
          (!f64p(xaAirVOpArg1(a))) &&
          (xaAirVOpArg1(a) > 0n) &&
          (xaAirVOpArg1(a) <= 1048576n))) {
          return xaAirVOpArg1(a);
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else {
      return xaAirOptLDpFindStepLoop(insts, al_wrap((i - 1n)), vn, pn);
    }
  }
}

/** Derives a candidate upper bound for `pn` on backedge `bp -> tid` (from `bp`'s own branch guard or `tid`'s header guard). */
// local
function xaAirOptLDpBeCandHi(bp: unknown, tid: unknown, tname: unknown, pn: unknown, k: unknown, bodySet: unknown, baseSrng: unknown, cmpM: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown): unknown {
  const bblk = al_vec_ref(blocks, bp);
  const tm = xaAirBlkTerm(bblk);
  const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
  const targs = ((tm === null) ? null : xaAirTermArgs(tm));
  const bref = xaAirOptLDpSoleBref(bp, tname, blocks);
  const ea = ((bref === null) ? null : xaAirVOpArg2(bref));
  const ba = ((pairp(ea) && (k < xaListLen(ea))) ? nth(k, ea) : null);
  const bav = (((!(ba === null)) && al_eq(xaAirVOpTag(ba), sym("var"))) ? xaAirVOpArg1(ba) : null);
  const bi = xaAirBlkInsts(bblk);
  if ((bav === null)) {
    return null;
  } else if ((al_equal(top, "br") && al_eq(xaAirVOpTag(head(targs)), sym("var")))) {
    const cn = xaAirVOpArg1(head(targs));
    const ci0 = xaAirOptLDpFindCmpLoop(bi, al_wrap((al_len(bi) - 1n)), cn);
    const ci = ((ci0 === null) ? (cmpM.get(cn) ?? null) : ci0);
    const pol = al_equal(xaAirVOpArg1(nth(1n, targs)), tname);
    const sr1 = (pairp(ci) ? xaAirOptLDpSrngEdge(ci, pol, valtbl, baseSrng) : null);
    const r = ((sr1 === null) ? null : (sr1.get(bav) ?? null));
    if ((pairp(r) && (!(tail(r) === null)))) {
      return tail(r);
    } else {
      return null;
    }
  } else {
    const step = xaAirOptLDpFindStepLoop(bi, al_wrap((al_len(bi) - 1n)), bav, pn);
    const hblk = al_vec_ref(blocks, tid);
    const htm = xaAirBlkTerm(hblk);
    const htargs = (((!(htm === null)) && al_equal(al_str(xaAirTermOp(htm)), "br")) ? xaAirTermArgs(htm) : null);
    if (((step === null) || (htargs === null) || (!(al_eq(xaAirVOpTag(head(htargs)), sym("var")))))) {
      return null;
    } else {
      const hcn = xaAirVOpArg1(head(htargs));
      const hi = xaAirBlkInsts(hblk);
      const hci0 = xaAirOptLDpFindCmpLoop(hi, al_wrap((al_len(hi) - 1n)), hcn);
      const hci = ((hci0 === null) ? (cmpM.get(hcn) ?? null) : hci0);
      const tid1 = (blkidx.get(xaAirVOpArg1(nth(1n, htargs))) ?? null);
      const fid1 = (blkidx.get(xaAirVOpArg1(nth(2n, htargs))) ?? null);
      const inT = (al_bool((!(tid1 === null))) && al_bool(bodySet.has(tid1)));
      const inF = (al_bool((!(fid1 === null))) && al_bool(bodySet.has(fid1)));
      if (((hci === null) || al_eq(inT, inF))) {
        return null;
      } else {
        const sr1 = xaAirOptLDpSrngEdge(hci, inT, valtbl, baseSrng);
        const r = (sr1.get(pn) ?? null);
        if ((pairp(r) && (!(tail(r) === null)) && (tail(r) <= (4611686018427387903n - step)))) {
          return (tail(r) + step);
        } else {
          return null;
        }
      }
    }
  }
}

/** Computes the max candidate upper bound across all backedges `bps` for param `pn` (nil if any backedge has none). */
// local
function xaAirOptLDpAllBeHi(bps: unknown, tid: unknown, tname: unknown, pn: unknown, k: unknown, bodySet: unknown, baseSrng: unknown, cmpM: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, cur: unknown): unknown {
  if ((bps === null)) {
    return cur;
  } else {
    const h = xaAirOptLDpBeCandHi(head(bps), tid, tname, pn, k, bodySet, baseSrng, cmpM, blocks, blkidx, valtbl);
    if (((h === null) || (h > 4611686018427387903n))) {
      return null;
    } else {
      return xaAirOptLDpAllBeHi(tail(bps), tid, tname, pn, k, bodySet, baseSrng, cmpM, blocks, blkidx, valtbl, ((h > cur) ? h : cur));
    }
  }
}

/** Builds candidate `(elo . H)` intervals for `i64` loop params of `tid` with non-negative entry bounds. */
// local
function xaAirOptLDpCandParams(params: unknown, eargs: unknown, k: bigint, tid: unknown, tname: unknown, bps: unknown, bodySet: unknown, baseSrng: unknown, cmpM: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, acc: unknown): unknown {
  if (((params === null) || (eargs === null))) {
    return acc;
  } else {
    const p = head(params);
    const pn = xaAirVParamName(p);
    const ty = al_str(xaAirVParamType(p));
    const er = (al_equal(ty, "i64") ? xaAirOptLDpOpSrng(head(eargs), baseSrng) : null);
    const h = (
      (pairp(er) &&
        (!(head(er) === null)) &&
        (head(er) >= 0n) &&
        (!(tail(er) === null)) &&
        (tail(er) <= 4611686018427387903n))
        ? xaAirOptLDpAllBeHi(bps, tid, tname, pn, k, bodySet, baseSrng, cmpM, blocks, blkidx, valtbl, tail(er))
        : null
    );
    return xaAirOptLDpCandParams(tail(params), tail(eargs), al_wrap((k + 1n)), tid, tname, bps, bodySet, baseSrng, cmpM, blocks, blkidx, valtbl, ((h === null) ? acc : mapPut(acc, pn, cons(head(er), h))));
  }
}

/** Steps `srng` and `cmp-m` across all instructions of one block inside loop-IV post-fixpoint verification. */
// local
function xaAirOptLDpVfyInsts(insts: readonly unknown[], i: bigint, n: bigint, srng: unknown, cmpM: unknown, valtbl: unknown): unknown {
  if ((i >= n)) {
    return cons(srng, cmpM);
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const attrs = xaAirInstAttrs(ins);
    if ((pairp(ds) && (tail(ds) === null) && (attrs === null))) {
      const d0 = xaAirVDstName(head(ds));
      const dty = al_str(xaAirVParamType(head(ds)));
      const op = al_str(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      const sr1 = (al_equal(dty, "i64") ? xaAirOptLDpSrngInst(d0, op, as, valtbl, srng) : srng);
      const cm1 = (
        (al_equal(dty, "b1") &&
          al_truthy(xaAirOptLCmpOpP(op)) &&
          pairp(as) &&
          pairp(tail(as)) &&
          al_truthy(xaAirOptLDpI64OpP(head(as), valtbl)) &&
          al_truthy(xaAirOptLDpI64OpP(nth(1n, as), valtbl)))
          ? mapPut(cmpM, d0, [op, head(as), nth(1n, as)])
          : cmpM
      );
      return xaAirOptLDpVfyInsts(insts, al_wrap((i + 1n)), n, sr1, cm1, valtbl);
    } else {
      return xaAirOptLDpVfyInsts(insts, al_wrap((i + 1n)), n, srng, cmpM, valtbl);
    }
  }
}

/** Checks every candidate param `(pn . (elo . H))` in `cand-m` against backedge args `ea` under `esrng`, updating `ok-m`. */
// local
function xaAirOptLDpVfyBe(params: unknown, ea: unknown, candM: unknown, esrng: unknown, okM: unknown): unknown {
  if (((params === null) || (ea === null))) {
    return okM;
  } else {
    const pn = xaAirVParamName(head(params));
    const want = (candM.get(pn) ?? null);
    const ok1 = (
      ((want === null) || (!(al_truthy((okM.get(pn) ?? null)))))
        ? okM
        : (() => {
          const got = xaAirOptLDpOpSrng(head(ea), esrng);
          if ((pairp(got) &&
            (!(head(got) === null)) &&
            (!(tail(got) === null)) &&
            (head(got) >= head(want)) &&
            (tail(got) <= tail(want)))) {
            return okM;
          } else {
            return mapPut(okM, pn, null);
          }
        })()
    );
    return xaAirOptLDpVfyBe(tail(params), tail(ea), candM, esrng, ok1);
  }
}

/** True when block `b` has a predecessor inside `body-set` with `rpo-pos[p] >= rpo-pos[b]` (nested loop header). */
// local
function xaAirOptLDpNestedHdrP(ps: unknown, b: unknown, bodySet: unknown, rpoPos: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if ((bodySet.has(head(ps)) &&
    al_truthy((() => {
      const rp = xaAirOptRnGet(rpoPos, head(ps));
      const rb = xaAirOptRnGet(rpoPos, b);
      return (al_bool((!(rp === null))) && (al_bool((!(rb === null))) && al_bool((rp >= rb))));
    })()))) {
    return true;
  } else {
    return xaAirOptLDpNestedHdrP(tail(ps), b, bodySet, rpoPos);
  }
}

/** Finds the unique non-backedge entry pred of nested header `b` inside `body-set`, or nil. */
// local
function xaAirOptLDpNestedEntry(ps: unknown, b: unknown, bodySet: unknown, rpoPos: unknown, found: unknown): unknown {
  if ((ps === null)) {
    return found;
  } else {
    const p = head(ps);
    const rp = xaAirOptRnGet(rpoPos, p);
    const rb = xaAirOptRnGet(rpoPos, b);
    if (((!(rp === null)) && (!(rb === null)) && (rp < rb))) {
      if (((found === null) && bodySet.has(p))) {
        return xaAirOptLDpNestedEntry(tail(ps), b, bodySet, rpoPos, p);
      } else {
        return null;
      }
    } else {
      return xaAirOptLDpNestedEntry(tail(ps), b, bodySet, rpoPos, found);
    }
  }
}

/** Pushes one active edge `(bref, esrng)` during loop-IV verification (checking backedges to `tid`, joining body targets). */
// local
function xaAirOptLDpVfyEdge(bref: unknown, esrng: unknown, tid: unknown, params: unknown, candM: unknown, bodySet: unknown, nestM: unknown, cfg: unknown, inM: unknown, okM: unknown): unknown {
  const blocks = al_at(cfg, 0n);
  const blkidx = al_at(cfg, 1n);
  const s = (
    (pairp(bref) && al_eq(xaAirVOpTag(bref), sym("blk-ref")))
      ? (blkidx.get(xaAirVOpArg1(bref)) ?? null)
      : null
  );
  if ((s === null)) {
    return cons(inM, okM);
  } else if ((s === tid)) {
    return cons(inM, xaAirOptLDpVfyBe(params, xaAirVOpArg2(bref), candM, esrng, okM));
  } else if ((!bodySet.has(s))) {
    return cons(inM, okM);
  } else {
    const sblk = al_vec_ref(blocks, s);
    const es1 = (
      nestM.has(s)
        ? xaAirOptLSbposDelParams(xaAirBlkParams(sblk), esrng)
        : xaAirOptLDpBindParams(xaAirBlkParams(sblk), xaAirVOpArg2(bref), esrng, esrng)
    );
    const old = (inM.get(s) ?? null);
    const jn = ((old === null) ? es1 : xaAirOptLDpSrngJoin(old, es1));
    return cons(mapPut(inM, s, jn), okM);
  }
}

/** Walks blocks `rpo` in RPO order to verify candidate invariants `cand-m` across all reachable loop backedges. */
// local
function xaAirOptLDpVfyWalk(rpo: unknown, tid: unknown, params: unknown, candM: unknown, bodySet: unknown, nestM: unknown, cfg: unknown, inM: unknown, cmpM: unknown, okM: unknown, depth: bigint): unknown {
  if ((rpo === null)) {
    return okM;
  } else {
    const b = head(rpo);
    const blocks = al_at(cfg, 0n);
    const predsM = al_at(cfg, 3n);
    const idom = al_at(cfg, 4n);
    const valtbl = al_at(cfg, 5n);
    const rpoPos = al_at(cfg, 6n);
    const sb0 = (inM.get(b) ?? null);
    if ((sb0 === null)) {
      return xaAirOptLDpVfyWalk(tail(rpo), tid, params, candM, bodySet, nestM, cfg, inM, cmpM, okM, depth);
    } else {
      const blk = al_vec_ref(blocks, b);
      const sb = (
        ((!(b === tid)) && nestM.has(b) && (depth > 0n))
          ? (() => {
            const ep = xaAirOptLDpNestedEntry((predsM.get(b) ?? null), b, bodySet, rpoPos, null);
            if (((!(ep === null)) && al_truthy(xaAirOptLDpLoopEntryP(ep, b, predsM, idom)))) {
              return xaAirOptLDpLoopSrngRec(ep, b, cfg, sb0, cmpM, al_wrap((depth - 1n)));
            } else {
              return sb0;
            }
          })()
          : sb0
      );
      const ir = xaAirOptLDpVfyInsts(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), sb, cmpM, valtbl);
      const sb1 = head(ir);
      const cm1 = tail(ir);
      const tm = xaAirBlkTerm(blk);
      const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
      const targs = ((tm === null) ? null : xaAirTermArgs(tm));
      if ((al_equal(top, "jump") && pairp(targs))) {
        const r = xaAirOptLDpVfyEdge(head(targs), sb1, tid, params, candM, bodySet, nestM, cfg, inM, okM);
        return xaAirOptLDpVfyWalk(tail(rpo), tid, params, candM, bodySet, nestM, cfg, head(r), cm1, tail(r), depth);
      } else if ((al_equal(top, "br") &&
        pairp(targs) &&
        pairp(tail(targs)) &&
        pairp(tail(tail(targs))) &&
        al_eq(xaAirVOpTag(head(targs)), sym("var")))) {
        const ci = (cm1.get(xaAirVOpArg1(head(targs))) ?? null);
        const ev = (pairp(ci) ? xaAirOptLDpEvalSrngCmp(head(ci), nth(1n, ci), nth(2n, ci), sb1) : null);
        const srt = (pairp(ci) ? xaAirOptLDpSrngEdge(ci, true, valtbl, sb1) : sb1);
        const srf = (pairp(ci) ? xaAirOptLDpSrngEdge(ci, null, valtbl, sb1) : sb1);
        const r1 = (
          al_eq(ev, sym("false"))
            ? cons(inM, okM)
            : xaAirOptLDpVfyEdge(nth(1n, targs), srt, tid, params, candM, bodySet, nestM, cfg, inM, okM)
        );
        const r2 = (
          al_eq(ev, sym("true"))
            ? r1
            : xaAirOptLDpVfyEdge(nth(2n, targs), srf, tid, params, candM, bodySet, nestM, cfg, head(r1), tail(r1))
        );
        return xaAirOptLDpVfyWalk(tail(rpo), tid, params, candM, bodySet, nestM, cfg, head(r2), cm1, tail(r2), depth);
      } else {
        return xaAirOptLDpVfyWalk(tail(rpo), tid, params, candM, bodySet, nestM, cfg, inM, cm1, okM, depth);
      }
    }
  }
}

/** True when every backward/self edge `(p -> b)` in `body-set \ {tid}` satisfies `b dom p` (strictly reducible body). */
// local
function xaAirOptLDpReduciblePredsP(ps: unknown, b: unknown, rb: unknown, bodySet: unknown, rpoPos: unknown, idom: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else {
    const p = head(ps);
    const rp = xaAirOptRnGet(rpoPos, p);
    if (((rp === null) || (!bodySet.has(p)) || ((rp >= rb) && (!(al_truthy(xaAirVDomP(b, p, idom))))))) {
      return null;
    } else {
      return xaAirOptLDpReduciblePredsP(tail(ps), b, rb, bodySet, rpoPos, idom);
    }
  }
}

/** Verifies strict reducibility across every non-header block in `loop-rpo` so one RPO pass is sound. */
// local
function xaAirOptLDpReducibleP(rpo: unknown, tid: unknown, predsM: unknown, bodySet: unknown, rpoPos: unknown, idom: unknown): unknown {
  if ((rpo === null)) {
    return true;
  } else if ((head(rpo) === tid)) {
    return xaAirOptLDpReducibleP(tail(rpo), tid, predsM, bodySet, rpoPos, idom);
  } else {
    const b = head(rpo);
    const rb = xaAirOptRnGet(rpoPos, b);
    if (((!(rb === null)) &&
      al_truthy(xaAirOptLDpReduciblePredsP((predsM.get(b) ?? null), b, rb, bodySet, rpoPos, idom)))) {
      return xaAirOptLDpReducibleP(tail(rpo), tid, predsM, bodySet, rpoPos, idom);
    } else {
      return null;
    }
  }
}

/** Builds the set of nested loop headers inside `body-set` (excluding `tid` itself). */
// local
function xaAirOptLDpNestMap(rpo: unknown, tid: unknown, predsM: unknown, bodySet: unknown, rpoPos: unknown, acc: unknown): unknown {
  if ((rpo === null)) {
    return acc;
  } else {
    const b = head(rpo);
    return xaAirOptLDpNestMap(tail(rpo), tid, predsM, bodySet, rpoPos, (
      ((!(b === tid)) &&
        al_truthy(xaAirOptLDpNestedHdrP((predsM.get(b) ?? null), b, bodySet, rpoPos)))
        ? mapPut(acc, b, true)
        : acc
    ));
  }
}

/** Installs all `(k . v)` entries of `cand-m` into `srng` and initializes `ok-m` to all `t`. */
// local
function xaAirOptLDpSeedCand(ks: unknown, candM: unknown, srng: unknown, okM: unknown): unknown {
  if ((ks === null)) {
    return cons(srng, okM);
  } else {
    const k = head(ks);
    return xaAirOptLDpSeedCand(tail(ks), candM, mapPut(srng, k, (candM.get(k) ?? null)), mapPut(okM, k, true));
  }
}

/** Filters `cand-m` to only the keys that stayed `t` in `ok-m`. */
// local
function xaAirOptLDpKeepOk(ks: unknown, candM: unknown, okM: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    return xaAirOptLDpKeepOk(tail(ks), candM, okM, (al_truthy((okM.get(k) ?? null)) ? mapPut(acc, k, (candM.get(k) ?? null)) : acc));
  }
}

/** Verifies candidate loop-IV invariants `cand-m` by Tarski post-fixpoint check (re-verifying on partial failure). */
// local
function xaAirOptLDpVfyFix(tid: unknown, params: unknown, loopRpo: unknown, bodySet: unknown, nestM: unknown, baseSrng: unknown, candM: unknown, cmpM: unknown, cfg: unknown, depth: bigint): unknown {
  if ((al_len(candM) === 0n)) {
    return baseSrng;
  } else {
    const seeded = xaAirOptLDpSeedCand(mapKeys(candM), candM, baseSrng, new Map());
    const srHdr = head(seeded);
    const ok0 = tail(seeded);
    const ok1 = xaAirOptLDpVfyWalk(loopRpo, tid, params, candM, bodySet, nestM, cfg, mapPut(new Map(), tid, srHdr), cmpM, ok0, depth);
    const kept = xaAirOptLDpKeepOk(mapKeys(candM), candM, ok1, new Map());
    if ((al_len(kept) === al_len(candM))) {
      return srHdr;
    } else {
      return xaAirOptLDpVfyFix(tid, params, loopRpo, bodySet, nestM, baseSrng, kept, cmpM, cfg, depth);
    }
  }
}

/** Recursive bounded-depth prover for natural-loop header `tid` entered from `from-b`; returns updated `srng`. */
// local
function xaAirOptLDpLoopSrngRec(fromB: unknown, tid: unknown, cfg: unknown, srng: unknown, cmpM: unknown, depth: bigint): unknown {
  const blocks = al_at(cfg, 0n);
  const blkidx = al_at(cfg, 1n);
  const predCnt = al_at(cfg, 2n);
  const predsM = al_at(cfg, 3n);
  const idom = al_at(cfg, 4n);
  const valtbl = al_at(cfg, 5n);
  const rpoPos = al_at(cfg, 6n);
  const hblk = al_vec_ref(blocks, tid);
  const tname = xaAirBlkName(hblk);
  const params = xaAirBlkParams(hblk);
  const base = xaAirOptLSbposDelParams(params, srng);
  const allPs = (predsM.get(tid) ?? null);
  const bps = xaAirOptLDpBackPreds(allPs, fromB, null);
  const pc = (predCnt.get(tid) ?? null);
  const ebref = (
    (pairp(params) && pairp(bps) && (!(pc === null)) && (pc === xaListLen(allPs)))
      ? xaAirOptLDpSoleBref(fromB, tname, blocks)
      : null
  );
  if ((ebref === null)) {
    return base;
  } else {
    const bodySet = xaAirOptLDpCollectBfs(bps, tid, predsM, idom, blocks, rpoPos, mapPut(new Map(), tid, true));
    if (((bodySet === null) || (!al_truthy(xaAirOptLDpLoopBlkOkP(hblk))))) {
      return base;
    } else {
      const candM = xaAirOptLDpCandParams(params, xaAirVOpArg2(ebref), 0n, tid, tname, bps, bodySet, base, cmpM, blocks, blkidx, valtbl, new Map());
      if ((al_len(candM) === 0n)) {
        return base;
      } else {
        const loopRpo = xaAirOptLDpSortRpo(mapKeys(bodySet), rpoPos, null);
        if ((!(al_truthy(xaAirOptLDpReducibleP(loopRpo, tid, predsM, bodySet, rpoPos, idom))))) {
          return base;
        } else {
          const nestM = xaAirOptLDpNestMap(loopRpo, tid, predsM, bodySet, rpoPos, new Map());
          return xaAirOptLDpVfyFix(tid, params, loopRpo, bodySet, nestM, base, candM, cmpM, cfg, depth);
        }
      }
    }
  }
}

/** Entry point called by `xa-air-opt-l-dp-push-edge` to seed proven inductive `i64` IV intervals at natural loop `tid`. */
export function xaAirOptLDpLoopSrng(fromB: unknown, tid: unknown, cfg: unknown, srng: unknown, cmpM: unknown): unknown {
  return xaAirOptLDpLoopSrngRec(fromB, tid, cfg, srng, cmpM, 2n);
}

/** Collect Alien function names targeted by `(export-c ...)` declarations into `acc` set. */
// local
function xaAirLExpcFnSet(exps: unknown, acc: unknown): unknown {
  if ((exps === null)) {
    return acc;
  } else {
    return xaAirLExpcFnSet(tail(exps), mapPut(acc, stringDowncase(al_str(xaFfiExpAlienFn(head(exps)))), true));
  }
}

/** Build lowercased set of Alien function names targeted by static `ffi-callback` declarations. */
// local
function xaAirLCbFnSet(names: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    return xaAirLCbFnSet(tail(names), mapPut(acc, stringDowncase(al_str(head(names))), true));
  }
}

/**
 * Attach `"mod-local"` to strictly private `def-` AIR functions (not entry, not hook, not `(export ...)`,
 * not `(export-c ...)`, not an `ffi-callback` target) so AIR-L may propagate closed-world call-site ranges.
 */
// local
function xaAirLTagModLocalsLoop(fns: unknown, locals: unknown, exports: unknown, expcM: unknown, cbSet: unknown, tfn: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    const nm = al_str(xaAirFnName(fn));
    const dnm = stringDowncase(nm);
    const attrs = xaAirFnAttrs(fn);
    const ok = (
      al_truthy(xaSbGetVal(nm, locals))
        ? (
          al_bool((!(al_equal(nm, tfn)))) &&
          (
            al_bool((!al_truthy(xaAirLCwHookNameP(nm)))) &&
            (
              al_bool((!(al_truthy(xaSbHasP(nm, exports))))) &&
              (
                al_bool((!expcM.has(dnm))) &&
                (
                  al_bool((!cbSet.has(dnm))) &&
                  (
                    al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "entry"))))) &&
                    (
                      al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "ffi-export"))))) &&
                      al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "mod-local")))))
                    )
                  )
                )
              )
            )
          )
        )
        : null
    );
    const nfn = (
      al_truthy(ok)
        ? xaAirMkFn(
          xaAirFnName(fn),
          xaAirFnParams(fn),
          xaAirFnRets(fn),
          xaAirFnEffects(fn),
          xaAirFnCaps(fn),
          xaAirFnBlocks(fn),
          xaAirFnValtbl(fn),
          xaAirFnValord(fn),
          xaAirFnBlkidx(fn),
          cons("mod-local", attrs)
        )
        : fn
    );
    return xaAirLTagModLocalsLoop(tail(fns), locals, exports, expcM, cbSet, tfn, cons(nfn, acc));
  }
}

/** Tag strictly private `def-` AIR functions in `fns` with `"mod-local"` for closed-world seeding. */
export function xaAirLTagModLocals(fns: unknown, cmod: unknown, tfn: unknown, cbMap: unknown): unknown {
  const locals = xaCmodXcmlocals(cmod);
  const exports = xaAirLCwExportSet(xaCmodXcmexports(cmod), new Map());
  const expcM = xaAirLExpcFnSet(tail(xaFfiCollectDecls(xaCmodXcmtops(cmod))), new Map());
  const cbSet = xaAirLCbFnSet(xaObjCbFnNames(xaFfiCollectCallbacks(cmod), null), new Map());
  return xaAirLTagModLocalsLoop(fns, locals, exports, expcM, cbSet, tfn, null);
}

/** Mark any `imm-sym` (and its checked wproof partner, if a worker symbol) in operand worklist `stk` as escaped. */
export function xaAirOptKdMarkEscOps(stk: unknown, escM: unknown): unknown {
  if ((stk === null)) {
    return escM;
  } else {
    const a = head(stk);
    const r = tail(stk);
    const tg = xaAirVOpTag(a);
    if (al_eq(tg, sym("imm-sym"))) {
      const s = al_str(xaAirVOpArg1(a));
      const pt = xaAirWproofPartner(s);
      const e1 = mapPut(escM, s, true);
      return xaAirOptKdMarkEscOps(r, ((pt === null) ? e1 : mapPut(e1, pt, true)));
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirOptKdMarkEscOps(xaAppendFast(xaAirVOpArg2(a), r), escM);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirOptKdMarkEscOps(cons(nth(2n, a), r), escM);
    } else {
      return xaAirOptKdMarkEscOps(r, escM);
    }
  }
}

/** Collect constant integer values defined locally in a caller block (respecting destination width and l.fix.word tag masking). */
export function xaAirOptKdCallerConsts(insts: readonly unknown[], i: bigint, n: bigint, cm: unknown): unknown {
  if ((i >= n)) {
    return cm;
  } else {
    const ins = al_vec_ref(insts, i);
    const dsts = xaAirInstDsts(ins);
    const dn = ((pairp(dsts) && (tail(dsts) === null)) ? xaAirVDstName(head(dsts)) : null);
    const dty = ((dn === null) ? "" : al_str(xaAirVParamType(head(dsts))));
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const tag0P = xaAirOptKdAttrTrueP(xaAirInstAttrs(ins), "tag0");
    const ncm = ((dn === null) ? cm : ((al_equal(op, "h.const") &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("imm-i")) &&
      al_truthy(xaAirLFixnumFits(xaAirVOpArg1(head(args))))) ? (() => {
      const w = (8n * xaAirVOpArg1(head(args)));
      return mapPut(cm, dn, cons(w, w));
    })() : ((al_equal(op, "l.add") &&
      al_equal(dty, "i64") &&
      pairp(args) &&
      pairp(tail(args)) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-i")) &&
      al_equal(nth(1n, args), [sym("imm-i"), 0n])) ? (() => {
      const w = xaAirOptKbWrap(xaAirVOpArg1(nth(0n, args)));
      return mapPut(cm, dn, cons(w, w));
    })() : ((al_equal(op, "l.fix.word") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-i"))) ? (() => {
      const w0 = xaAirOptKbWrap(xaAirVOpArg1(head(args)));
      const w = (al_truthy(tag0P) ? w0 : xaAirOptKbAnd(w0, -8n));
      return mapPut(cm, dn, cons(w, w));
    })() : ((al_equal(op, "l.fix.word") &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("var")) &&
      cm.has(xaAirVOpArg1(head(args)))) ? (() => {
      const r = (cm.get(xaAirVOpArg1(head(args))) ?? null);
      if (al_truthy(tag0P)) {
        return mapPut(cm, dn, r);
      } else if ((pairp(r) && (head(r) === tail(r)))) {
        const w = xaAirOptKbAnd(head(r), -8n);
        return mapPut(cm, dn, cons(w, w));
      } else {
        return cm;
      }
    })() : (((al_equal(op, "l.val.bits") || al_equal(op, "h.refine")) &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("var")) &&
      cm.has(xaAirVOpArg1(head(args)))) ? mapPut(cm, dn, (cm.get(xaAirVOpArg1(head(args))) ?? null)) : (al_equal(op, "call.rt") ? xaWordKdCallerU64Const(dn, args, cm) : cm)))))));
    return xaAirOptKdCallerConsts(insts, al_wrap((i + 1n)), n, ncm);
  }
}

/** Resolve call argument operands under `cm` into a list of intervals (nil per unknown slot). */
export function xaAirOptKdEvalCargs(args: unknown, cm: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    const a = head(args);
    const tg = xaAirVOpTag(a);
    const r = (al_eq(tg, sym("var")) ? (cm.get(xaAirVOpArg1(a)) ?? null) : (al_eq(tg, sym("imm-i")) ? (() => {
      const w = xaAirOptKbWrap(xaAirVOpArg1(a));
      return cons(w, w);
    })() : null));
    return xaAirOptKdEvalCargs(tail(args), cm, cons(r, acc));
  }
}

/** Join two equal-length interval lists elementwise. */
export function xaAirOptKdJoinTuples(a: unknown, b: unknown, acc: unknown): unknown {
  if (((a === null) || (b === null))) {
    return reverse(acc);
  } else {
    const x = head(a);
    const y = head(b);
    const j = (
      ((x === null) || (y === null))
        ? null
        : cons(((head(x) < head(y)) ? head(x) : head(y)), ((tail(x) > tail(y)) ? tail(x) : tail(y)))
    );
    return xaAirOptKdJoinTuples(tail(a), tail(b), cons(j, acc));
  }
}

/** Record one direct call's evaluated arg tuple `tup` into `seed-m` under `tgt`. */
export function xaAirOptKdAddOne(tgt: unknown, tup: unknown, seedM: unknown): unknown {
  if ((!seedM.has(tgt))) {
    return mapPut(seedM, tgt, tup);
  } else {
    const old = (seedM.get(tgt) ?? null);
    if (((!(al_eq(old, sym("bad")))) && (xaListLen(old) === xaListLen(tup)))) {
      return mapPut(seedM, tgt, xaAirOptKdJoinTuples(old, tup, null));
    } else {
      return mapPut(seedM, tgt, sym("bad"));
    }
  }
}

/** Record one external direct call to `tgt` (and its checked wproof fallback partner, if `tgt` is a worker symbol). */
export function xaAirOptKdAddSeed(tgt: unknown, tup: unknown, seedM: unknown): unknown {
  const sm1 = xaAirOptKdAddOne(tgt, tup, seedM);
  const pt = xaAirWproofPartner(tgt);
  if ((pt === null)) {
    return sm1;
  } else {
    return xaAirOptKdAddOne(pt, tup, sm1);
  }
}

/** Scan instructions of caller `self` for escapes and ALL direct calls (including self-calls, which are fresh activations). */
// local
function xaAirOptKdScanCallInsts(insts: readonly unknown[], i: bigint, n: bigint, self: unknown, cm: unknown, escM: unknown, seedM: unknown): unknown {
  if ((i >= n)) {
    return cons(escM, seedM);
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    if ((al_equal(op, "call") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))) {
      return xaAirOptKdScanCallInsts(insts, al_wrap((i + 1n)), n, self, cm, xaAirOptKdMarkEscOps(tail(args), escM), xaAirOptKdAddSeed(al_str(xaAirVOpArg1(head(args))), xaAirOptKdEvalCargs(tail(args), cm, null), seedM));
    } else {
      return xaAirOptKdScanCallInsts(insts, al_wrap((i + 1n)), n, self, cm, xaAirOptKdMarkEscOps(args, escM), seedM);
    }
  }
}

/** Scan blocks `b..nb-1` of caller `self` for escapes and direct calls/tailcalls into `mod-local` callees. */
// local
function xaAirOptKdScanCallBlks(blocks: readonly unknown[], b: bigint, nb: bigint, self: unknown, cm: unknown, escM: unknown, seedM: unknown): unknown {
  if ((b >= nb)) {
    return cons(escM, seedM);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const cm1 = xaAirOptKdCallerConsts(insts, 0n, al_len(insts), cm);
    const ir = xaAirOptKdScanCallInsts(insts, 0n, al_len(insts), self, cm1, escM, seedM);
    const term = xaAirBlkTerm(blk);
    const top = ((term === null) ? "" : al_str(xaAirTermOp(term)));
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    if ((al_equal(top, "tailcall") && pairp(targs) && al_eq(xaAirVOpTag(head(targs)), sym("imm-sym")))) {
      return xaAirOptKdScanCallBlks(blocks, al_wrap((b + 1n)), nb, self, cm1, xaAirOptKdMarkEscOps(tail(targs), head(ir)), xaAirOptKdAddSeed(al_str(xaAirVOpArg1(head(targs))), xaAirOptKdEvalCargs(tail(targs), cm1, null), tail(ir)));
    } else {
      return xaAirOptKdScanCallBlks(blocks, al_wrap((b + 1n)), nb, self, cm1, xaAirOptKdMarkEscOps(targs, head(ir)), tail(ir));
    }
  }
}

/** Scan all module functions `fns` for escapes and call-site constant seeds. */
// local
function xaAirOptKdScanFns(fns: unknown, escM: unknown, seedM: unknown): unknown {
  if ((fns === null)) {
    return cons(escM, seedM);
  } else {
    const fn = head(fns);
    const blks = xaAirFnBlocks(fn);
    const r = xaAirOptKdScanCallBlks(blks, 0n, al_len(blks), al_str(xaAirFnName(fn)), new Map(), escM, seedM);
    return xaAirOptKdScanFns(tail(fns), head(r), tail(r));
  }
}

/** Tail-recursively mark any `(sym name)` or `(imm-sym name)` inside module `data` records as escaped. */
export function xaAirOptKdScanDataStk(stk: unknown, escM: unknown): unknown {
  if ((stk === null)) {
    return escM;
  } else {
    const x = head(stk);
    const r = tail(stk);
    if ((!pairp(x))) {
      return xaAirOptKdScanDataStk(r, escM);
    } else if (((al_eq(head(x), sym("sym")) || al_eq(head(x), sym("imm-sym"))) && pairp(tail(x)))) {
      return xaAirOptKdScanDataStk(r, mapPut(escM, al_str(head(tail(x))), true));
    } else {
      return xaAirOptKdScanDataStk(cons(head(x), cons(tail(x), r)), escM);
    }
  }
}

/** True when `fn` is an eligible non-entry, non-FFI `mod-local` candidate for KD seeding. */
export function xaAirOptKdModLocalOkP(fn: unknown): unknown {
  const a = xaAirFnAttrs(fn);
  return (
    al_truthy(xaAirVHasAttrP(a, "mod-local"))
      ? (
        al_bool((!(al_truthy(xaAirVHasAttrP(a, "entry"))))) &&
        al_bool((!(al_truthy(xaAirVHasAttrP(a, "ffi-export")))))
      )
      : null
  );
}

/** Apply `xa-air-opt-kd-apply-one` across a list of AIR-L functions `fns`. */
// local
function xaAirOptKdApplyModFns(fns: unknown, kdCtx: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirOptKdApplyModFns(tail(fns), kdCtx, cons(xaAirOptKdApplyOne(head(fns), kdCtx), acc));
  }
}

/**
 * Collect `(esc-m . seed-m)` for closed-world `mod-local` functions once across a module's functions + data,
 * attaching AIR-H relational `(prng . lsub)` IPA seeds under `'__hrel_ipa__` in `esc-m` when `fns` are AIR-H.
 */
export function xaAirOptKdCollectSeeds(fns: unknown, data: unknown): unknown {
  const sr = xaAirOptKdScanFns(fns, xaAirOptKdScanDataStk(data, new Map()), new Map());
  const hr = xaAirIpaHrelMod(fns, data);
  if ((hr === null)) {
    return sr;
  } else {
    return cons(mapPut(head(sr), sym("__hrel_ipa__"), hr), tail(sr));
  }
}

/** Return base function name only when `fn` is a compiler-generated `<base>__pwf` PTW twin (verified via `ipa-owner`), else `nm`. */
// local
function xaAirOptKdPwfOwner(fn: unknown, nm: unknown): unknown {
  const n = al_len(nm);
  if (((n > 5n) && al_truthy(stringEqAt(nm, al_wrap((n - 5n)), "__pwf")))) {
    const base = al_sub(nm, 0n, al_wrap((n - 5n)));
    if (al_equal(xaAirVGetAttr(xaAirFnAttrs(fn), "ipa-owner"), cons(true, base))) {
      return base;
    } else {
      return nm;
    }
  } else {
    return nm;
  }
}

/** Apply `xa-air-opt-kd-fn-seeded` (plus singleton-fix stamp and AIR-H relational/range seeds if present) to one AIR-L function `fn`. */
export function xaAirOptKdApplyOne(fn: unknown, kdCtx: unknown): unknown {
  if ((kdCtx === null)) {
    return fn;
  } else {
    const nm = al_str(xaAirFnName(fn));
    const bnm = xaAirOptKdPwfOwner(fn, nm);
    const okEsc = (al_bool((!head(kdCtx).has(nm))) && al_bool((!head(kdCtx).has(bnm))));
    const okMl = (al_truthy(okEsc) ? xaAirOptKdModLocalOkP(fn) : null);
    const fn1 = (
      ((!al_truthy(okMl)) || (al_len(tail(kdCtx)) === 0n) || (!tail(kdCtx).has(nm)))
        ? fn
        : (() => {
          const tup = (tail(kdCtx).get(nm) ?? null);
          if ((pairp(tup) &&
            (xaListLen(tup) === xaListLen(xaAirFnParams(fn))) &&
            al_truthy(xaAirLHasNonnilP(tup)))) {
            const f0 = xaAirOptKdFnSeeded(fn, tup);
            if (al_eq(f0, fn)) {
              return fn;
            } else {
              return xaAirOptKdStampFixFn(f0, tup);
            }
          } else {
            return fn;
          }
        })()
    );
    const hr = (al_truthy(okMl) ? (head(kdCtx).get(sym("__hrel_ipa__")) ?? null) : null);
    if ((hr === null)) {
      return fn1;
    } else {
      return xaAirIpaHrelApplyOne(fn1, bnm, hr);
    }
  }
}

/** Module-level pass: propagate closed-world external call-site constant ranges into non-escaping `mod-local` functions. */
export function xaAirOptKdModPass(fns: unknown, data: unknown): unknown {
  const sr = xaAirOptKdCollectSeeds(fns, data);
  if ((al_len(tail(sr)) === 0n)) {
    return fns;
  } else {
    return xaAirOptKdApplyModFns(fns, sr, null);
  }
}

/** Meet two relational `len-sub` entries `(s_idx . K)` (`nil` = top, `'bot` = conflict). */
// local
function xaAirIpaLsubMeet(old: unknown, new_: unknown): unknown {
  if ((old === null)) {
    return new_;
  } else if ((al_eq(old, sym("bot")) || al_eq(new_, sym("bot")))) {
    return sym("bot");
  } else if ((pairp(old) && pairp(new_) && (head(old) === head(new_)))) {
    return cons(head(old), ((tail(old) < tail(new_)) ? tail(old) : tail(new_)));
  } else {
    return sym("bot");
  }
}

/** Find arg index `si` in `args` whose `ref:` root in `st` equals `rv`, or -1. */
// local
function xaAirIpaLsubFindRef(args: unknown, si: bigint, rv: unknown, st: unknown): unknown {
  if ((args === null)) {
    return -1n;
  } else if ((al_eq(xaAirVOpTag(head(args)), sym("var")) &&
    al_equal(xaAirOptDpRefGet(xaAirVOpArg1(head(args)), st), rv))) {
    return si;
  } else {
    return xaAirIpaLsubFindRef(tail(args), al_wrap((si + 1n)), rv, st);
  }
}

/** Merge one call/tailcall site's `lbv:` bounds into candidate `tgt` (and its wproof partner if any). */
// local
function xaAirIpaLsubMergeArgs(tgt: unknown, allArgs: unknown, rem: unknown, j: bigint, st: unknown, nrel: unknown, chg: unknown): unknown {
  if ((rem === null)) {
    return cons(nrel, chg);
  } else {
    const a = head(rem);
    const k = (tgt + ":" + al_str(j));
    const old = (nrel.get(k) ?? null);
    const lbv = (al_eq(xaAirVOpTag(a), sym("var")) ? (st.get(("lbv:" + xaAirVOpArg1(a))) ?? null) : null);
    const si = (pairp(lbv) ? xaAirIpaLsubFindRef(allArgs, 0n, head(lbv), st) : -1n);
    const nv = (
      al_eq(lbv, sym("top"))
        ? old
        : xaAirIpaLsubMeet(old, ((si >= 0n) ? cons(si, tail(lbv)) : sym("bot")))
    );
    const c1 = al_bool((!(al_equal(old, nv))));
    return xaAirIpaLsubMergeArgs(tgt, allArgs, tail(rem), al_wrap((j + 1n)), st, (al_truthy(c1) ? mapPut(nrel, k, nv) : nrel), (al_truthy(chg) ? chg : c1));
  }
}

/** Public site merger for relational `len-sub` IPA (`xa-air-ipa-lsub-mod` and `xa-air-ipa-hrel-mod`). */
export function xaAirIpaLsubSite(tgt: unknown, args: unknown, cands: unknown, st: unknown, nrel: unknown, chg: unknown): unknown {
  const r1 = (cands.has(tgt) ? xaAirIpaLsubMergeArgs(tgt, args, args, 0n, st, nrel, chg) : cons(nrel, chg));
  const pt = xaAirWproofPartner(tgt);
  if (((!(pt === null)) && cands.has(pt))) {
    return xaAirIpaLsubMergeArgs(pt, args, args, 0n, st, head(r1), tail(r1));
  } else {
    return r1;
  }
}

/** Seed block-0 `lbv:` entries for candidate `fn` from `rel-m` (`top-p` seeds unseen fixnum params as `'top` during fixpoint). */
export function xaAirIpaLsubSeedPs(nm: unknown, ps: unknown, j: bigint, allPs: unknown, relM: unknown, topP: unknown, st: unknown): unknown {
  if ((ps === null)) {
    return st;
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    const v = (relM.get((nm + ":" + al_str(j))) ?? null);
    const fixP = xaAirVHasFactP(xaAirVParamFacts(p), "fix");
    const sp = (
      (al_truthy(fixP) && pairp(v) && (head(v) >= 0n) && (head(v) < xaListLen(allPs)))
        ? nth(head(v), allPs)
        : null
    );
    const ok = (
      (!(sp === null))
        ? (() => {
          const sfs = xaAirVParamFacts(sp);
          return al_or(xaAirOptLicmStrKindP(sfs), () => xaAirOptLicmPvecKindP(sfs));
        })()
        : null
    );
    const st1 = (al_truthy(ok) ? mapPut(st, ("lbv:" + pn), cons(xaAirVParamName(sp), tail(v))) : ((al_truthy(topP) && al_truthy(fixP) && (v === null)) ? mapPut(st, ("lbv:" + pn), sym("top")) : st));
    return xaAirIpaLsubSeedPs(nm, tail(ps), al_wrap((j + 1n)), allPs, relM, topP, st1);
  }
}

/** Transfer instructions of one block for relational `len-sub` IPA. */
// local
function xaAirIpaLsubInsts(insts: unknown, i: bigint, n: bigint, valtbl: unknown, cands: unknown, st: unknown, nrel: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [st, nrel, chg];
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    const one = (pairp(dsts) && al_bool((tail(dsts) === null)));
    const d0 = (al_truthy(one) ? xaAirVDstName(head(dsts)) : null);
    const dty = (al_truthy(one) ? al_str(xaAirVParamType(head(dsts))) : "");
    const st1 = ((!al_truthy(one)) ? st : ((al_equal(op, "h.refine") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("var"))) ? (() => {
      const av = xaAirVOpArg1(head(args));
      const s1 = mapPut(st, ("ref:" + d0), xaAirOptDpRefGet(av, st));
      const lb = (st.get(("lbv:" + av)) ?? null);
      if ((lb === null)) {
        return s1;
      } else {
        return mapPut(s1, ("lbv:" + d0), lb);
      }
    })() : xaAirOptDpTrackRel(d0, dty, op, args, valtbl, st)));
    const mr = (
      ((al_equal(op, "call") || al_equal(op, "call.u")) &&
        pairp(args) &&
        al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
        ? xaAirIpaLsubSite(al_str(xaAirVOpArg1(head(args))), tail(args), cands, st1, nrel, chg)
        : cons(nrel, chg)
    );
    return xaAirIpaLsubInsts(insts, al_wrap((i + 1n)), n, valtbl, cands, st1, head(mr), tail(mr));
  }
}

/** Whole-module relational `len-sub` IPA fixpoint (`lim <= len(s) - K`, `0 <= K <= 64`) over non-escaping `cands`. */
export function xaAirIpaLsubMod(fns: unknown, pris: unknown, cands: unknown): unknown {
  return xaAirIpaLsubFp(fns, pris, cands, new Map(), 0n);
}

/** Iterates AIR-L inter-procedural `len(s) - K` relational fixpoint (fail-closed at 12 rounds). */
// local
function xaAirIpaLsubFp(fns: unknown, pris: unknown, cands: unknown, relM: unknown, rnd: bigint): unknown {
  if ((rnd >= 12n)) {
    return new Map();
  } else {
    const r = xaAirIpaLsubRound(fns, pris, cands, relM, relM, null);
    if (al_truthy(tail(r))) {
      return xaAirIpaLsubFp(fns, pris, cands, head(r), al_wrap((rnd + 1n)));
    } else {
      return head(r);
    }
  }
}

/** Runs one whole-module AIR-L `len(s) - K` propagation round across all functions. */
// local
function xaAirIpaLsubRound(fns: unknown, pris: unknown, cands: unknown, relM: unknown, nrel: unknown, chg: unknown): unknown {
  if ((fns === null)) {
    return cons(nrel, chg);
  } else {
    const fn = head(fns);
    const pi = (pris.get(al_str(xaAirFnName(fn))) ?? null);
    const blks = xaAirFnBlocks(fn);
    const pc = (
      (pi === null)
        ? null
        : xaAirOptLDpPredCounts(blks, 0n, al_len(blks), xaAirFnBlkidx(fn), new Map())
    );
    const r = (
      (pi === null)
        ? cons(nrel, chg)
        : xaAirIpaLsubRpo(fn, nth(0n, pi), pi, pc, cands, relM, new Map(), nrel, chg)
    );
    return xaAirIpaLsubRound(tail(fns), pris, cands, relM, head(r), tail(r));
  }
}

/** Merges any terminator edges (`jump`/`br`/`switch`) targeting block 0 (`b0n`) into `rel-m` for candidate `nm`. */
// local
function xaAirIpaLsubB0Ops(ops: unknown, nm: unknown, b0n: unknown, cands: unknown, st: unknown, nrel: unknown, chg: unknown): unknown {
  if ((ops === null)) {
    return cons(nrel, chg);
  } else {
    const op = head(ops);
    const tg = xaAirVOpTag(op);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(al_str(xaAirVOpArg1(op)), b0n))) {
      const r = xaAirIpaLsubSite(nm, xaAirVOpArg2(op), cands, st, nrel, chg);
      return xaAirIpaLsubB0Ops(tail(ops), nm, b0n, cands, st, head(r), tail(r));
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirIpaLsubB0Ops(cons(nth(2n, op), tail(ops)), nm, b0n, cands, st, nrel, chg);
    } else {
      return xaAirIpaLsubB0Ops(tail(ops), nm, b0n, cands, st, nrel, chg);
    }
  }
}

/** Propagates `len(s) - K` relational facts across one function's RPO blocks, call sites, and block-0 back-edges. */
// local
function xaAirIpaLsubRpo(fn: unknown, rpo: unknown, pi: unknown, predCnt: unknown, cands: unknown, relM: unknown, exM: unknown, nrel: unknown, chg: unknown): unknown {
  if ((rpo === null)) {
    return cons(nrel, chg);
  } else {
    const b = head(rpo);
    const blks = xaAirFnBlocks(fn);
    const blk = al_vec_ref(blks, b);
    const bn = al_str(xaAirBlkName(blk));
    const b0n = al_str(xaAirBlkName(al_vec_ref(blks, 0n)));
    const idom = nth(1n, pi);
    const beM = nth(2n, pi);
    const it = nth(3n, pi);
    const nm = al_str(xaAirFnName(fn));
    const bad = al_or(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"), () => al_bool(it.has(bn)));
    const d = (((b > 0n) && (!al_truthy(bad))) ? (idom.get(b) ?? null) : null);
    const st0 = (al_truthy(bad) ? new Map() : ((b === 0n) ? (
      cands.has(nm)
        ? xaAirIpaLsubSeedPs(nm, xaAirBlkParams(blk), 0n, xaAirBlkParams(blk), relM, true, new Map())
        : new Map()
    ) : ((d === null) ? new Map() : (() => {
      const dst = (() => {
        const v = (exM.get(d) ?? null);
        if ((v === null)) {
          return new Map();
        } else {
          return v;
        }
      })();
      const bps = xaAirBlkParams(blk);
      const ea = (pairp(bps) ? xaAirOptDpPredEargs(d, bn, blks) : null);
      const aps = (pairp(ea) ? xaAirIpaLsubPreds(blks, 0n, al_len(blks), bn, null) : null);
      const pcOk = (pairp(aps) && al_equal((predCnt.get(b) ?? null), xaListLen(aps)));
      if ((pairp(ea) && al_truthy(pcOk) && (tail(aps) === null))) {
        return xaAirOptDpBindRel(bps, ea, 0n, null, bn, blks, dst, dst);
      } else if ((pairp(ea) &&
        al_truthy(pcOk) &&
        beM.has(b) &&
        al_truthy(xaAirOptLDpAllEntryOrBeP(aps, d, b, idom)))) {
        return xaAirOptDpBindRel(bps, ea, 0n, xaAirOptLDpBackPreds(aps, d, null), bn, blks, dst, dst);
      } else {
        return dst;
      }
    })())));
    const ir = xaAirIpaLsubInsts(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), xaAirFnValtbl(fn), cands, st0, nrel, chg);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    const mr = (((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
      pairp(tas) &&
      al_eq(xaAirVOpTag(head(tas)), sym("imm-sym"))) ? xaAirIpaLsubSite(al_str(xaAirVOpArg1(head(tas))), tail(tas), cands, nth(0n, ir), nth(1n, ir), nth(2n, ir)) : ((cands.has(nm) && (al_equal(top, "jump") || al_equal(top, "br") || al_equal(top, "switch"))) ? xaAirIpaLsubB0Ops(tas, nm, b0n, cands, nth(0n, ir), nth(1n, ir), nth(2n, ir)) : cons(nth(1n, ir), nth(2n, ir))));
    return xaAirIpaLsubRpo(fn, tail(rpo), pi, predCnt, cands, relM, mapPut(exM, b, nth(0n, ir)), head(mr), tail(mr));
  }
}

/** Builds block predecessor-count map for single-predecessor relational inheritance. */
// local
function xaAirIpaLsubPreds(blks: unknown, b: bigint, nb: bigint, bn: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    return xaAirIpaLsubPreds(blks, al_wrap((b + 1n)), nb, bn, ((xaAirOptDpPredEargs(b, bn, blks) === null) ? acc : cons(b, acc)));
  }
}

