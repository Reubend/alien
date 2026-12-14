// [Alien pure view (ts) | 196 fns, 0 structs | 0 effectful]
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
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** List of x86-64 register names, labels, or symbol strings. */
export type XaBeX64StrList = readonly string[];

/** List of 64-bit integer register IDs, offsets, or immediates for x86-64 codegen. */
export type XaBeX64I64List = readonly bigint[];

/** Pair of 64-bit integers representing x86-64 offsets, bounds, or register pairs. */
export type XaBeX64I64Pair = [bigint, bigint];

/** Map from integer vreg or slot indices to 64-bit stack frame offsets. */
export type XaBeX64SlotMap = ReadonlyMap<bigint, bigint>;

/** Association list pairing physical register names with saved stack offsets. */
export type XaBeX64RegOffList = readonly [string, bigint][];

/** Generic association list mapping keys of type `k` to values of type `v`. */
export type XaBeX64Alist<K, V> = readonly [K, V][];

/**
 * Check whether a signed integer fits in Alien's 61-bit tagged fixnum range
 * ([-2^60, 2^60 - 1]) so immediate constants can avoid heap bigint boxing.
 */
export function xaBeX64FixnumFits(n: unknown): unknown {
  return (al_bool((n >= -1152921504606846976n)) && al_bool((n <= 1152921504606846975n)));
}

/**
 * Check whether a signed integer fits in x86-64's sign-extended imm32/disp32
 * encoding window ([-2^31, 2^31 - 1]) for compact ALU and memory forms.
 */
export function xaBeX64I32Fits(n: unknown): unknown {
  return (al_bool((n >= -2147483648n)) && al_bool((n <= 2147483647n)));
}

/**
 * Round a non-negative byte size up to the next multiple of the alignment
 * boundary for stack frames, SIMD spill slots, and static data objects.
 */
export function xaBeX64AlignUp(n: bigint, align: bigint): bigint {
  if (((align <= 1n) || (n <= 0n))) {
    if ((n < 0n)) {
      return 0n;
    } else {
      return n;
    }
  } else {
    const rem = al_mod(n, align);
    if ((rem === 0n)) {
      return n;
    } else {
      return al_wrap((n + al_wrap((align - rem))));
    }
  }
}

/** Return the larger of two fixnums; used when sizing per-function staging slots. */
export function xaBeX64Max2(a: bigint, b: bigint): bigint {
  if ((a >= b)) {
    return a;
  } else {
    return b;
  }
}

/**
 * Structural membership predicate over a list; used to avoid forbidden scratch
 * registers when picking temporary GPRs or XMM registers.
 */
export function xaBeX64InListP<A>(x: A, xs: readonly A[]): boolean {
  if ((xs === null)) {
    return null;
  } else if (al_equal(x, head(xs))) {
    return true;
  } else {
    return xaBeX64InListP(x, tail(xs));
  }
}

/** Tail-recursive accumulator that joins diagnostic items with "; " separators. */
export function xaBeX64JoinErrsLoop(errs: unknown, acc: unknown): unknown {
  if ((errs === null)) {
    return acc;
  } else if (pairp(errs)) {
    const s = (stringp(head(errs)) ? head(errs) : formatSexp(head(errs)));
    return xaBeX64JoinErrsLoop(tail(errs), (al_equal(acc, "") ? s : xaCat3(acc, "; ", s)));
  } else {
    if (stringp(errs)) {
      return errs;
    } else {
      return formatSexp(errs);
    }
  }
}

/** Format a list of verification or checker error objects into one diagnostic string. */
export function xaBeX64JoinErrs(errs: unknown): unknown {
  return xaBeX64JoinErrsLoop(errs, "");
}

/** Convert an ASCII code point for '0'-'9', 'a'-'f', or 'A'-'F' to 0..15, or -1. */
export function xaBeX64HexDigit(cc: bigint): bigint {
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
export function xaBeX64ParseHexLoop(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const d = xaBeX64HexDigit(al_at(s, i));
    if ((d < 0n)) {
      return acc;
    } else {
      return xaBeX64ParseHexLoop(s, al_wrap((i + 1n)), n, ((acc * 16n) + d));
    }
  }
}

/** Reinterpret an unsigned 64-bit integer above INT64_MAX as a signed two's-complement i64. */
export function xaBeX64U64ToI64(u: unknown): unknown {
  if ((u > 9223372036854775807n)) {
    return (u - 18446744073709551616n);
  } else {
    return u;
  }
}

/** Parse a "0x..." hex float bit-pattern literal into a signed 64-bit bit pattern. */
export function xaBeX64ParseHexI64(s: unknown): unknown {
  return xaBeX64U64ToI64(xaBeX64ParseHexLoop(s, 2n, al_len(s), 0n));
}

/**
 * Map symbolic IEEE-754 special float literals (+inf, -inf, nan) to their
 * signed 64-bit bit patterns for static f64 boxing and immediate loads.
 */
export function xaBeX64FloatSpecialBits(s: unknown): unknown {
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
export function xaBeX64NormQvalPushVec(v: unknown, i: unknown, n: unknown, stk: unknown): unknown {
  if ((i < 0n)) {
    return stk;
  } else {
    return xaBeX64NormQvalPushVec(v, al_wrap((i - 1n)), n, cons([sym("eval"), al_vec_ref(v, i)], stk));
  }
}

/** Convert a compile-time map literal into an association list for quote serialization. */
export function xaBeX64NormQvalMapAlist<Tk, Tv>(ks: readonly Tk[], m: ReadonlyMap<Tk, Tv>, acc: XaBeX64Alist<Tk, Tv>): XaBeX64Alist<Tk, Tv> {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const k = head(ks);
    return xaBeX64NormQvalMapAlist(tail(ks), m, cons(cons(k, (m.get(k) ?? null)), acc));
  }
}

/**
 * Iterative stack machine that rewrites maps and vectors inside quoted AIR data
 * into tagged __xa_map_lit / __xa_vec_lit lists consumable by xa-cmod-add-quote.
 */
export function xaBeX64NormQvalLoop(stk: unknown, valstk: unknown): unknown {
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
        const alist = xaBeX64NormQvalMapAlist(mapKeys(x), x, null);
        return xaBeX64NormQvalLoop(cons([sym("eval"), alist], cons([sym("mkmap")], rem)), valstk);
      } else if (vecp(x)) {
        const n = al_len(x);
        return xaBeX64NormQvalLoop(xaBeX64NormQvalPushVec(x, al_wrap((n - 1n)), n, cons([sym("mkvec"), n], rem)), valstk);
      } else if (pairp(x)) {
        return xaBeX64NormQvalLoop(cons([sym("eval"), head(x)], cons([sym("eval"), tail(x)], cons([sym("mkcons")], rem))), valstk);
      } else {
        return xaBeX64NormQvalLoop(rem, cons(x, valstk));
      }
    } else if (al_eq(tag, sym("mkcons"))) {
      const d = head(valstk);
      const a = head(tail(valstk));
      return xaBeX64NormQvalLoop(rem, cons(cons(a, d), tail(tail(valstk))));
    } else if (al_eq(tag, sym("mkmap"))) {
      return xaBeX64NormQvalLoop(rem, cons(cons(sym("__xa_map_lit"), head(valstk)), tail(valstk)));
    } else if (al_eq(tag, sym("mkvec"))) {
      return xaBeX64NormQvalTake(nth(1n, cmd), rem, valstk, null);
    } else {
      return xaBeX64NormQvalLoop(rem, valstk);
    }
  }
}

/** Pop k normalized elements off the value stack and wrap them in a __xa_vec_lit form. */
export function xaBeX64NormQvalTake(k: unknown, rem: unknown, valstk: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return xaBeX64NormQvalLoop(rem, cons(cons(sym("__xa_vec_lit"), acc), valstk));
  } else {
    return xaBeX64NormQvalTake(al_wrap((k - 1n)), rem, tail(valstk), cons(head(valstk), acc));
  }
}

/** Normalize a quoted constant datum (pairs, vectors, maps) for module quote interning. */
export function xaBeX64NormQval(x: unknown): unknown {
  return xaBeX64NormQvalLoop([[sym("eval"), x]], null);
}

/** Resolve an AIR function name to its x86-64 code label, defaulting to "xfn_<name>". */
export function xaBeX64FnLbl(fname: unknown, fnLblMap: unknown): unknown {
  const h = ((fnLblMap === null) ? null : (fnLblMap.get(fname) ?? null));
  if ((h === null)) {
    return ("xfn_" + fname);
  } else {
    return nth(0n, h);
  }
}

/**
 * Resolve a function or __xa_b_ builtin name to its static closure label, keeping
 * builtin closure lookup immune to user-function label map hijacking.
 */
export function xaBeX64CloLbl(fname: unknown, fnLblMap: unknown): unknown {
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

/** Look up a compiled function's declared fixed arity in the function label table, or -1. */
export function xaBeX64FnArity(fname: unknown, fnLblMap: unknown): unknown {
  const h = ((fnLblMap === null) ? null : (fnLblMap.get(fname) ?? null));
  if ((h === null)) {
    return -1n;
  } else {
    return nth(2n, h);
  }
}

/**
 * Return all 25 caller-saved x86-64 registers (9 GPRs + 16 XMMs) clobbered
 * across C/runtime ABI calls.
 */
export function xaBeX64CClobbers(): XaBeX64StrList {
  return [
    "rax",
    "rcx",
    "rdx",
    "rsi",
    "rdi",
    "r8",
    "r9",
    "r10",
    "r11",
    "xmm0",
    "xmm1",
    "xmm2",
    "xmm3",
    "xmm4",
    "xmm5",
    "xmm6",
    "xmm7",
    "xmm8",
    "xmm9",
    "xmm10",
    "xmm11",
    "xmm12",
    "xmm13",
    "xmm14",
    "xmm15"
  ];
}

/**
 * Identify runtime entry points that use the variadic (argc, argv_ptr) ABI
 * instead of fixed SysV argument registers (O(1) char-bucketed dispatch).
 */
export function xaBeX64RtVariadicP(rtName: string): boolean {
  if (((al_len(rtName) < 8n) || (!(al_at(rtName, 3n) === 98n)) || (!(al_at(rtName, 4n) === 95n)))) {
    return null;
  } else {
    switch (al_at(rtName, 5n)) {
      case 97n:
      {
        return (
          al_equal(rtName, "rt_b_append") ||
          (al_equal(rtName, "rt_b_apply") || al_equal(rtName, "rt_b_add"))
        );
      }
      case 101n:
      {
        return al_equal(rtName, "rt_b_error");
      }
      case 102n:
      {
        return (al_equal(rtName, "rt_b_funcall") || al_equal(rtName, "rt_b_fx_sub_v"));
      }
      case 108n:
      {
        return al_equal(rtName, "rt_b_list");
      }
      case 109n:
      {
        return (al_equal(rtName, "rt_b_mul") || al_equal(rtName, "rt_b_map_new"));
      }
      case 112n:
      {
        return (al_equal(rtName, "rt_b_print") || al_equal(rtName, "rt_b_print_err"));
      }
      case 115n:
      {
        return (al_equal(rtName, "rt_b_string_append") || al_equal(rtName, "rt_b_sub"));
      }
      case 118n:
      {
        return al_equal(rtName, "rt_b_vec");
      }
      case 120n:
      {
        return (
          al_equal(rtName, "rt_b_xa_jit_sandbox") ||
          (
            al_equal(rtName, "rt_b_xa_jit_sandbox_stats") ||
            al_equal(rtName, "rt_b_xa_jit_sandbox_isolated")
          )
        );
      }
      default:
      {
        return null;
      }
    }
  }
}

/** Classify x86-64 non-allocating FFI runtime helpers: shared portable FFI nogc leaves plus the 3 x86-64 BMI2 leaves. */
// local
function xaBeX64FfiNogcP(nm: unknown): unknown {
  return al_or(
    xaAirFfiNogcP(nm),
    () => (
      al_equal(nm, "rt_ffi_bmi2_probe") ||
      (al_equal(nm, "rt_ffi_leb128_dec_bmi2") || al_equal(nm, "rt_ffi_leb128_enc_bmi2"))
    )
  );
}

/**
 * Whitelist runtime routines proven not to trigger GC so call.rt sites can omit
 * safepoint flags and avoid forcing a counted GC frame (O(1) char-bucketed dispatch).
 */
export function xaBeX64RtNogcP(rtName: string): boolean {
  if ((al_len(rtName) < 6n)) {
    return null;
  } else if ((al_equal(rtName, "rt_w1d_in_nursery") ||
    al_equal(rtName, "rt_w1d_vec_writable") ||
    al_equal(rtName, "rt_w1d_hash_seed") ||
    al_equal(rtName, "rt_err_i32_rng") ||
    al_equal(rtName, "rt_err_u8_rng"))) {
    return true;
  } else if (al_truthy(xaBeX64FpxSoftNogcP(rtName))) {
    return true;
  } else if (al_truthy(xaWordRtNogcP(rtName))) {
    return true;
  } else if (((al_at(rtName, 3n) === 98n) && (al_at(rtName, 4n) === 95n))) {
    switch (al_at(rtName, 5n)) {
      case 98n:
      {
        return (
          al_equal(rtName, "rt_b_bytes_byte") ||
          (
            al_equal(rtName, "rt_b_bytes_u32_at") ||
            (
              al_equal(rtName, "rt_b_bytes_find_byte") ||
              (
                al_equal(rtName, "rt_b_bytes_find_non_ascii") ||
                (
                  al_equal(rtName, "rt_b_bytes_skip_ws") ||
                  (
                    al_equal(rtName, "rt_b_bytes_find_html_special") ||
                    (
                      al_equal(rtName, "rt_b_bytes_find_byte_in") ||
                      (
                        al_equal(rtName, "rt_b_bytes_scan_atom") ||
                        (
                          al_equal(rtName, "rt_b_bytes_find_json_special") ||
                          al_equal(rtName, "rt_b_bytes_skip_json_ws")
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
        return (al_equal(rtName, "rt_b_char_code") || al_equal(rtName, "rt_b_char_code_at"));
      }
      case 101n:
      {
        return (al_equal(rtName, "rt_b_eq") || al_equal(rtName, "rt_b_equal"));
      }
      case 102n:
      {
        return (
          al_equal(rtName, "rt_b_fx_add") ||
          (
            al_equal(rtName, "rt_b_fx_sub") ||
            (
              al_equal(rtName, "rt_b_fx_mul") ||
              (
                al_equal(rtName, "rt_b_fx_div") ||
                (
                  al_equal(rtName, "rt_b_fx_mod") ||
                  (
                    al_equal(rtName, "rt_b_fx_lt") ||
                    (
                      al_equal(rtName, "rt_b_fx_gt") ||
                      (
                        al_equal(rtName, "rt_b_fx_le") ||
                        (
                          al_equal(rtName, "rt_b_fx_ge") ||
                          (
                            al_equal(rtName, "rt_b_fx_eq") ||
                            (
                              al_equal(rtName, "rt_b_fxand") ||
                              (
                                al_equal(rtName, "rt_b_fxor") ||
                                (
                                  al_equal(rtName, "rt_b_fxxor") ||
                                  (
                                    al_equal(rtName, "rt_b_fxshl") ||
                                    (
                                      al_equal(rtName, "rt_b_fxshr") ||
                                      (
                                        al_equal(rtName, "rt_b_fx_sub_v") ||
                                        (
                                          al_equal(rtName, "rt_b_functionp") ||
                                          (
                                            al_equal(rtName, "rt_b_futurep") ||
                                            (
                                              al_equal(rtName, "rt_b_f64p") ||
                                              (
                                                al_equal(rtName, "rt_b_f64_vecp") ||
                                                (
                                                  al_equal(rtName, "rt_b_f32_vecp") ||
                                                  (
                                                    al_equal(rtName, "rt_b_f64_vec_len") ||
                                                    (
                                                      al_equal(rtName, "rt_b_f32_vec_len") ||
                                                      (
                                                        al_equal(rtName, "rt_b_f64_lt") ||
                                                        (
                                                          al_equal(rtName, "rt_b_f64_gt") ||
                                                          (
                                                            al_equal(rtName, "rt_b_f64_eq") ||
                                                            (al_equal(rtName, "rt_b_f64_vec_sum_u") || al_equal(rtName, "rt_b_f64_vec_dot_u"))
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
      case 103n:
      {
        return (al_equal(rtName, "rt_b_gt") || al_equal(rtName, "rt_b_ge"));
      }
      case 105n:
      {
        return (
          al_equal(rtName, "rt_b_i64_vecp") ||
          (
            al_equal(rtName, "rt_b_i32_vecp") ||
            (
              al_equal(rtName, "rt_b_i64_vec_len") ||
              (al_equal(rtName, "rt_b_i32_vec_len") || al_equal(rtName, "rt_b_i32_vec_ref"))
            )
          )
        );
      }
      case 108n:
      {
        return (
          al_equal(rtName, "rt_b_len") ||
          (
            al_equal(rtName, "rt_b_length") ||
            (al_equal(rtName, "rt_b_lt") || al_equal(rtName, "rt_b_le"))
          )
        );
      }
      case 109n:
      {
        return (
          al_equal(rtName, "rt_b_map_get") ||
          (
            al_equal(rtName, "rt_b_map_has") ||
            (
              al_equal(rtName, "rt_b_map_len") ||
              (
                al_equal(rtName, "rt_b_mapp") ||
                (
                  al_equal(rtName, "rt_b_map_get_raw") ||
                  (
                    al_equal(rtName, "rt_b_map_has_raw") ||
                    (
                      al_equal(rtName, "rt_b_map_get_sym_raw") ||
                      (
                        al_equal(rtName, "rt_b_map_has_sym_raw") ||
                        (al_equal(rtName, "rt_b_map_get_id_sub") || al_equal(rtName, "rt_b_map_get_str_sub"))
                      )
                    )
                  )
                )
              )
            )
          )
        );
      }
      case 110n:
      {
        return (
          al_equal(rtName, "rt_b_null") ||
          (
            al_equal(rtName, "rt_b_not") ||
            (
              al_equal(rtName, "rt_b_numberp") ||
              (al_equal(rtName, "rt_b_num_eq") || al_equal(rtName, "rt_b_nth"))
            )
          )
        );
      }
      case 112n:
      {
        return (al_equal(rtName, "rt_b_pairp") || al_equal(rtName, "rt_b_pidp"));
      }
      case 114n:
      {
        return (
          al_equal(rtName, "rt_b_recv_stash_take") ||
          (al_equal(rtName, "rt_b_recv_stash_put") || al_equal(rtName, "rt_b_recv_deadline"))
        );
      }
      case 115n:
      {
        return (
          al_equal(rtName, "rt_b_symbolp") ||
          (
            al_equal(rtName, "rt_b_stringp") ||
            (
              al_equal(rtName, "rt_b_slicep") ||
              (
                al_equal(rtName, "rt_b_string_length") ||
                (
                  al_equal(rtName, "rt_b_slice_len") ||
                  (
                    al_equal(rtName, "rt_b_string_eq_at") ||
                    (
                      al_equal(rtName, "rt_b_string_find") ||
                      (
                        al_equal(rtName, "rt_b_slice_ref") ||
                        (
                          al_equal(rtName, "rt_b_slice_eq") ||
                          (al_equal(rtName, "rt_b_shm_ring_attach") || al_equal(rtName, "rt_b_shm_ring_close"))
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
      case 117n:
      {
        return (
          al_equal(rtName, "rt_b_u8_vecp") ||
          (
            al_equal(rtName, "rt_b_u8_vec_len") ||
            (
              al_equal(rtName, "rt_b_u8_vec_ref") ||
              (
                al_equal(rtName, "rt_b_u8_vec_find") ||
                (al_equal(rtName, "rt_b_u8_vec_sum") || al_equal(rtName, "rt_b_unix_close"))
              )
            )
          )
        );
      }
      case 118n:
      {
        return (al_equal(rtName, "rt_b_vecp") || al_equal(rtName, "rt_b_vec_len"));
      }
      default:
      {
        return null;
      }
    }
  } else {
    switch (al_at(rtName, 3n)) {
      case 97n:
      {
        return (
          al_equal(rtName, "rt_arena_enter") ||
          (
            al_equal(rtName, "rt_arena_exit_mv") ||
            (al_equal(rtName, "rt_arena_unwind_to") || al_equal(rtName, "rt_arena_unwind_to_depth"))
          )
        );
      }
      case 98n:
      {
        return al_equal(rtName, "rt_big_cmp_abs");
      }
      case 99n:
      {
        return (
          al_equal(rtName, "rt_cmp") ||
          (al_equal(rtName, "rt_cmp_i") || al_equal(rtName, "rt_crc32c_hw"))
        );
      }
      case 101n:
      {
        return (al_equal(rtName, "rt_equal_bool") || al_equal(rtName, "rt_el_core"));
      }
      case 102n:
      {
        return (
          al_equal(rtName, "rt_f64_unbox")
            ? true
            : (
              al_equal(rtName, "rt_f64_from_i64_u")
                ? true
                : (
                  al_equal(rtName, "rt_f64_both")
                    ? true
                    : (al_equal(rtName, "rt_fatal_str") ? true : xaBeX64FfiNogcP(rtName))
                )
            )
        );
      }
      case 109n:
      {
        return al_equal(rtName, "rt_map_get_str_range");
      }
      case 114n:
      {
        return (al_equal(rtName, "rt_rem_slot") || al_equal(rtName, "rt_ryu_ent_mv"));
      }
      case 115n:
      {
        return (
          al_equal(rtName, "rt_slice_chk") ||
          (
            al_equal(rtName, "rt_str_range_eq") ||
            (al_equal(rtName, "rt_sha256_blocks_shani") || al_equal(rtName, "rt_sha1_blocks_shani"))
          )
        );
      }
      case 118n:
      {
        return (al_equal(rtName, "rt_val_to_i64") || al_equal(rtName, "rt_val_to_raw_i64"));
      }
      case 120n:
      {
        return (
          al_equal(rtName, "rt_x64_detect_avx2_fma") ||
          (
            al_equal(rtName, "rt_x64_detect_avx512vl_dq") ||
            (al_equal(rtName, "rt_x64_detect_sse41") || al_equal(rtName, "rt_x64_detect_sha_ni"))
          )
        );
      }
      default:
      {
        return null;
      }
    }
  }
}

/** `rt_b_*` arity-lookup helper for the low char buckets 'a'..'i' (handles 'a','b','c','e','f','g','h','i'). */
export function xaBeX64RtFixedArityBLo(rtName: unknown, c5: unknown): unknown {
  switch (c5) {
    case 97n:
    {
      if ((al_equal(rtName, "rt_b_at") ||
        al_equal(rtName, "rt_b_assoc") ||
        al_equal(rtName, "rt_b_append_file"))) {
        return 2n;
      } else {
        return -1n;
      }
    }
    case 98n:
    {
      if ((al_equal(rtName, "rt_b_bytes_byte") ||
        al_equal(rtName, "rt_b_bytes_u32") ||
        al_equal(rtName, "rt_b_bytes_u64") ||
        al_equal(rtName, "rt_b_bytes_concat"))) {
        return 1n;
      } else if ((al_equal(rtName, "rt_b_bytes_u32_at") ||
        al_equal(rtName, "rt_b_bytes_u64_at") ||
        al_equal(rtName, "rt_b_bytes_i64_at") ||
        al_equal(rtName, "rt_b_bytes_skip_ws") ||
        al_equal(rtName, "rt_b_bytes_find_non_ascii") ||
        al_equal(rtName, "rt_b_bytes_find_html_special") ||
        al_equal(rtName, "rt_b_bytes_scan_atom"))) {
        return 2n;
      } else if ((al_equal(rtName, "rt_b_bytes_patch_u32") ||
        al_equal(rtName, "rt_b_bytes_write_file") ||
        al_equal(rtName, "rt_b_bytes_find_byte"))) {
        return 3n;
      } else {
        return -1n;
      }
    }
    case 99n:
    {
      if (al_equal(rtName, "rt_b_cons")) {
        return 2n;
      } else if ((al_equal(rtName, "rt_b_car") ||
        al_equal(rtName, "rt_b_cdr") ||
        al_equal(rtName, "rt_b_cadr") ||
        al_equal(rtName, "rt_b_cddr") ||
        al_equal(rtName, "rt_b_caar") ||
        al_equal(rtName, "rt_b_cdar") ||
        al_equal(rtName, "rt_b_char_code"))) {
        return 1n;
      } else if (al_equal(rtName, "rt_b_char_code_at")) {
        return 2n;
      } else if (al_equal(rtName, "rt_b_cli_args")) {
        return 0n;
      } else {
        return -1n;
      }
    }
    case 101n:
    {
      if ((al_equal(rtName, "rt_b_eq") || al_equal(rtName, "rt_b_equal") || al_equal(rtName, "rt_b_elt"))) {
        return 2n;
      } else {
        return -1n;
      }
    }
    case 102n:
    {
      if ((al_equal(rtName, "rt_b_fx_add") ||
        al_equal(rtName, "rt_b_fx_sub") ||
        al_equal(rtName, "rt_b_fx_mul") ||
        al_equal(rtName, "rt_b_fx_div") ||
        al_equal(rtName, "rt_b_fx_mod") ||
        al_equal(rtName, "rt_b_fx_lt") ||
        al_equal(rtName, "rt_b_fx_gt") ||
        al_equal(rtName, "rt_b_fx_le") ||
        al_equal(rtName, "rt_b_fx_ge") ||
        al_equal(rtName, "rt_b_fx_eq") ||
        al_equal(rtName, "rt_b_fxand") ||
        al_equal(rtName, "rt_b_fxor") ||
        al_equal(rtName, "rt_b_fxxor") ||
        al_equal(rtName, "rt_b_fxshl") ||
        al_equal(rtName, "rt_b_fxshr") ||
        al_equal(rtName, "rt_b_f64_add") ||
        al_equal(rtName, "rt_b_f64_sub") ||
        al_equal(rtName, "rt_b_f64_mul") ||
        al_equal(rtName, "rt_b_f64_div") ||
        al_equal(rtName, "rt_b_f64_lt") ||
        al_equal(rtName, "rt_b_f64_gt") ||
        al_equal(rtName, "rt_b_f64_eq") ||
        al_equal(rtName, "rt_b_f64_vec_ref") ||
        al_equal(rtName, "rt_b_f64_vec_dot") ||
        al_equal(rtName, "rt_b_f64_vec_dot_u") ||
        al_equal(rtName, "rt_b_f64_vec_add") ||
        al_equal(rtName, "rt_b_f64_vec_mul") ||
        al_equal(rtName, "rt_b_f64_vec_scale") ||
        al_equal(rtName, "rt_b_f32_vec_make") ||
        al_equal(rtName, "rt_b_f32_vec_ref") ||
        al_equal(rtName, "rt_b_f32_vec_dot") ||
        al_equal(rtName, "rt_b_f32_vec_add") ||
        al_equal(rtName, "rt_b_f32_vec_scale"))) {
        return 2n;
      } else if ((al_equal(rtName, "rt_b_functionp") ||
        al_equal(rtName, "rt_b_futurep") ||
        al_equal(rtName, "rt_b_f64p") ||
        al_equal(rtName, "rt_b_f64_vecp") ||
        al_equal(rtName, "rt_b_f32_vecp") ||
        al_equal(rtName, "rt_b_f64") ||
        al_equal(rtName, "rt_b_f64_i64") ||
        al_equal(rtName, "rt_b_f64_to_int") ||
        al_equal(rtName, "rt_b_f64_to_str") ||
        al_equal(rtName, "rt_b_f64_sqrt") ||
        al_equal(rtName, "rt_b_f64_floor") ||
        al_equal(rtName, "rt_b_f64_ceil") ||
        al_equal(rtName, "rt_b_f64_trunc") ||
        al_equal(rtName, "rt_b_format_sexp") ||
        al_equal(rtName, "rt_b_format_program") ||
        al_equal(rtName, "rt_b_force") ||
        al_equal(rtName, "rt_b_future") ||
        al_equal(rtName, "rt_b_f64_vec_from_list") ||
        al_equal(rtName, "rt_b_f64_vec_len") ||
        al_equal(rtName, "rt_b_f64_vec_sum") ||
        al_equal(rtName, "rt_b_f64_vec_sum_u") ||
        al_equal(rtName, "rt_b_f64_vec_scale_u") ||
        al_equal(rtName, "rt_b_f32_vec_from_list") ||
        al_equal(rtName, "rt_b_f32_vec_len") ||
        al_equal(rtName, "rt_b_f32_vec_sum"))) {
        return 1n;
      } else if (al_equal(rtName, "rt_b_f64_vec_axpy_u")) {
        return 2n;
      } else if ((al_equal(rtName, "rt_b_f64_vec_axpy") ||
        al_equal(rtName, "rt_b_f64_vec_set") ||
        al_equal(rtName, "rt_b_f32_vec_set"))) {
        return 3n;
      } else {
        return -1n;
      }
    }
    case 103n:
    {
      if ((al_equal(rtName, "rt_b_gt") || al_equal(rtName, "rt_b_ge"))) {
        return 2n;
      } else {
        return -1n;
      }
    }
    case 104n:
    {
      if (al_equal(rtName, "rt_b_hmac_sha256")) {
        return 2n;
      } else {
        return -1n;
      }
    }
    case 105n:
    {
      if ((al_equal(rtName, "rt_b_int") ||
        al_equal(rtName, "rt_b_i64_vecp") ||
        al_equal(rtName, "rt_b_i32_vecp") ||
        al_equal(rtName, "rt_b_i64_vec_from_list") ||
        al_equal(rtName, "rt_b_i64_vec_len") ||
        al_equal(rtName, "rt_b_i64_vec_sum") ||
        al_equal(rtName, "rt_b_i32_vec_from_list") ||
        al_equal(rtName, "rt_b_i32_vec_len") ||
        al_equal(rtName, "rt_b_i32_vec_sum"))) {
        return 1n;
      } else if ((al_equal(rtName, "rt_b_i64_vec_make") ||
        al_equal(rtName, "rt_b_i64_vec_ref") ||
        al_equal(rtName, "rt_b_i32_vec_make") ||
        al_equal(rtName, "rt_b_i32_vec_ref") ||
        al_equal(rtName, "rt_b_i32_vec_add") ||
        al_equal(rtName, "rt_b_i32_vec_dot"))) {
        return 2n;
      } else if ((al_equal(rtName, "rt_b_i64_vec_set") || al_equal(rtName, "rt_b_i32_vec_set"))) {
        return 3n;
      } else {
        return -1n;
      }
    }
    default:
    {
      return -1n;
    }
  }
}

/** `rt_b_*` arity-lookup helper for the high char buckets 'l'..'x' (handles 'l','m','n','p','r','s','u','v','w','x'). */
export function xaBeX64RtFixedArityBHi(rtName: unknown, c5: unknown): unknown {
  switch (c5) {
    case 108n:
    {
      if ((al_equal(rtName, "rt_b_len") || al_equal(rtName, "rt_b_length"))) {
        return 1n;
      } else if ((al_equal(rtName, "rt_b_lt") || al_equal(rtName, "rt_b_le"))) {
        return 2n;
      } else {
        return -1n;
      }
    }
    case 109n:
    {
      if ((al_equal(rtName, "rt_b_map_get") ||
        al_equal(rtName, "rt_b_map_has") ||
        al_equal(rtName, "rt_b_map_del") ||
        al_equal(rtName, "rt_b_map_get_raw") ||
        al_equal(rtName, "rt_b_map_has_raw") ||
        al_equal(rtName, "rt_b_map_get_sym_raw") ||
        al_equal(rtName, "rt_b_map_has_sym_raw") ||
        al_equal(rtName, "rt_b_map_merge") ||
        al_equal(rtName, "rt_b_member") ||
        al_equal(rtName, "rt_b_make_pid"))) {
        return 2n;
      } else if ((al_equal(rtName, "rt_b_map_put") ||
        al_equal(rtName, "rt_b_map_fold") ||
        al_equal(rtName, "rt_b_map_get_id_sub") ||
        al_equal(rtName, "rt_b_map_get_str_sub"))) {
        return 3n;
      } else if ((al_equal(rtName, "rt_b_mapp") ||
        al_equal(rtName, "rt_b_map_len") ||
        al_equal(rtName, "rt_b_map_keys") ||
        al_equal(rtName, "rt_b_map_from_pairs") ||
        al_equal(rtName, "rt_b_mmap_file") ||
        al_equal(rtName, "rt_b_monitor"))) {
        return 1n;
      } else if (al_equal(rtName, "rt_b_make_map")) {
        return 0n;
      } else {
        return -1n;
      }
    }
    case 110n:
    {
      if (al_equal(rtName, "rt_b_nth")) {
        return 2n;
      } else if ((al_equal(rtName, "rt_b_null") ||
        al_equal(rtName, "rt_b_not") ||
        al_equal(rtName, "rt_b_numberp") ||
        al_equal(rtName, "rt_b_number_to_string"))) {
        return 1n;
      } else if ((al_equal(rtName, "rt_b_num_eq") || al_equal(rtName, "rt_b_node_listen"))) {
        return 2n;
      } else if (al_equal(rtName, "rt_b_node_connect")) {
        return 3n;
      } else {
        return -1n;
      }
    }
    case 112n:
    {
      if ((al_equal(rtName, "rt_b_pairp") ||
        al_equal(rtName, "rt_b_pidp") ||
        al_equal(rtName, "rt_b_parse_lisp") ||
        al_equal(rtName, "rt_b_par_run") ||
        al_equal(rtName, "rt_b_print_str") ||
        al_equal(rtName, "rt_b_print_err_str") ||
        al_equal(rtName, "rt_b_proc_spawn") ||
        al_equal(rtName, "rt_b_proc_read_line") ||
        al_equal(rtName, "rt_b_proc_wait"))) {
        return 1n;
      } else if ((al_equal(rtName, "rt_b_pmap") ||
        al_equal(rtName, "rt_b_pmap_vec") ||
        al_equal(rtName, "rt_b_proc_write"))) {
        return 2n;
      } else if (al_equal(rtName, "rt_b_put")) {
        return 3n;
      } else if (al_equal(rtName, "rt_b_pfold")) {
        return 4n;
      } else {
        return -1n;
      }
    }
    case 114n:
    {
      if ((al_equal(rtName, "rt_b_reverse") ||
        al_equal(rtName, "rt_b_read_file") ||
        al_equal(rtName, "rt_b_recv_timeout") ||
        al_equal(rtName, "rt_b_recv_deadline") ||
        al_equal(rtName, "rt_b_recv_mbox_raw") ||
        al_equal(rtName, "rt_b_recv_stash_put"))) {
        return 1n;
      } else if ((al_equal(rtName, "rt_b_read_line") ||
        al_equal(rtName, "rt_b_recv") ||
        al_equal(rtName, "rt_b_recv_stash_take"))) {
        return 0n;
      } else {
        return -1n;
      }
    }
    case 115n:
    {
      if ((al_equal(rtName, "rt_b_symbolp") ||
        al_equal(rtName, "rt_b_stringp") ||
        al_equal(rtName, "rt_b_slicep") ||
        al_equal(rtName, "rt_b_string_length") ||
        al_equal(rtName, "rt_b_slice_len") ||
        al_equal(rtName, "rt_b_str") ||
        al_equal(rtName, "rt_b_sym") ||
        al_equal(rtName, "rt_b_string_downcase") ||
        al_equal(rtName, "rt_b_string_to_symbol") ||
        al_equal(rtName, "rt_b_symbol_to_string") ||
        al_equal(rtName, "rt_b_string_to_number") ||
        al_equal(rtName, "rt_b_sha256") ||
        al_equal(rtName, "rt_b_sys_stat") ||
        al_equal(rtName, "rt_b_sys_lstat") ||
        al_equal(rtName, "rt_b_sys_readlink") ||
        al_equal(rtName, "rt_b_sys_mkdir") ||
        al_equal(rtName, "rt_b_sys_unlink") ||
        al_equal(rtName, "rt_b_sys_readdir") ||
        al_equal(rtName, "rt_b_sys_random_bytes") ||
        al_equal(rtName, "rt_b_slice_to_string") ||
        al_equal(rtName, "rt_b_slice_to_symbol") ||
        al_equal(rtName, "rt_b_shm_ring_attach") ||
        al_equal(rtName, "rt_b_shm_ring_close"))) {
        return 1n;
      } else if ((al_equal(rtName, "rt_b_string_ref") ||
        al_equal(rtName, "rt_b_string_join") ||
        al_equal(rtName, "rt_b_spawn") ||
        al_equal(rtName, "rt_b_send") ||
        al_equal(rtName, "rt_b_sys_rename") ||
        al_equal(rtName, "rt_b_sys_exec") ||
        al_equal(rtName, "rt_b_sys_fd_read_bytes") ||
        al_equal(rtName, "rt_b_slice_ref") ||
        al_equal(rtName, "rt_b_slice_eq"))) {
        return 2n;
      } else if ((al_equal(rtName, "rt_b_substring") ||
        al_equal(rtName, "rt_b_string_eq_at") ||
        al_equal(rtName, "rt_b_string_find") ||
        al_equal(rtName, "rt_b_slice") ||
        al_equal(rtName, "rt_b_shm_ring_call") ||
        al_equal(rtName, "rt_b_sys_fd_read_ptr") ||
        al_equal(rtName, "rt_b_sys_fd_read_exact_ptr") ||
        al_equal(rtName, "rt_b_sys_fd_write_ptr"))) {
        return 3n;
      } else if (al_equal(rtName, "rt_b_sys_fd_write_bytes")) {
        return 4n;
      } else if ((al_equal(rtName, "rt_b_sys_argv") ||
        al_equal(rtName, "rt_b_sys_time_ns") ||
        al_equal(rtName, "rt_b_sys_wall_seconds") ||
        al_equal(rtName, "rt_b_sys_getcwd") ||
        al_equal(rtName, "rt_b_self"))) {
        return 0n;
      } else {
        return -1n;
      }
    }
    case 117n:
    {
      if ((al_equal(rtName, "rt_b_unix_listen") ||
        al_equal(rtName, "rt_b_unix_accept") ||
        al_equal(rtName, "rt_b_unix_connect") ||
        al_equal(rtName, "rt_b_unix_read_line") ||
        al_equal(rtName, "rt_b_unix_close") ||
        al_equal(rtName, "rt_b_u8_vecp") ||
        al_equal(rtName, "rt_b_u8_vec_from_list") ||
        al_equal(rtName, "rt_b_u8_vec_len") ||
        al_equal(rtName, "rt_b_u8_vec_sum"))) {
        return 1n;
      } else if ((al_equal(rtName, "rt_b_unix_write") ||
        al_equal(rtName, "rt_b_u8_vec_make") ||
        al_equal(rtName, "rt_b_u8_vec_ref"))) {
        return 2n;
      } else if ((al_equal(rtName, "rt_b_unix_read_line_bounded") ||
        al_equal(rtName, "rt_b_unix_write_bounded") ||
        al_equal(rtName, "rt_b_u8_vec_set") ||
        al_equal(rtName, "rt_b_u8_vec_find"))) {
        return 3n;
      } else {
        return -1n;
      }
    }
    case 118n:
    {
      if (al_equal(rtName, "rt_b_vec_ref")) {
        return 2n;
      } else if ((al_equal(rtName, "rt_b_vecp") || al_equal(rtName, "rt_b_vec_len"))) {
        return 1n;
      } else if (al_equal(rtName, "rt_b_vec_set")) {
        return 3n;
      } else {
        return -1n;
      }
    }
    case 119n:
    {
      if (al_equal(rtName, "rt_b_write_stdout")) {
        return 1n;
      } else if ((al_equal(rtName, "rt_b_write_file") || al_equal(rtName, "rt_b_write_elf_raw"))) {
        return 2n;
      } else {
        return -1n;
      }
    }
    case 120n:
    {
      if (al_equal(rtName, "rt_b_xa_try")) {
        return 1n;
      } else if (al_equal(rtName, "rt_b_xa_jit_call")) {
        return 3n;
      } else {
        return -1n;
      }
    }
    default:
    {
      return -1n;
    }
  }
}

/**
 * Fast O(1) char-bucketed arity lookup for `rt_b_*` fixed-arity runtime helpers (returns -1 if unknown).
 * Dispatches to -lo (buckets 'a'..'i') or -hi (buckets 'l'..'x') to stay under the 150-LOC fn cap.
 */
export function xaBeX64RtFixedArityB(rtName: unknown): unknown {
  const c5 = al_at(rtName, 5n);
  if ((c5 < 108n)) {
    return xaBeX64RtFixedArityBLo(rtName, c5);
  } else {
    return xaBeX64RtFixedArityBHi(rtName, c5);
  }
}

/** Lookup table for fixed-arity runtime helpers (O(1) char-bucketed dispatch; returns -1 if unknown). */
export function xaBeX64RtFixedArity1(rtName: unknown): unknown {
  if ((al_len(rtName) < 6n)) {
    return -1n;
  } else if (al_truthy(xaWordRtArity2P(rtName))) {
    return 2n;
  } else if (al_truthy(xaWordRtArity1P(rtName))) {
    return 1n;
  } else if (al_truthy(xaWordRtArity4P(rtName))) {
    return 4n;
  } else if (al_truthy(xaWordRtArity3P(rtName))) {
    return 3n;
  } else if (al_truthy(xaWordRtArity5P(rtName))) {
    return 5n;
  } else if (al_truthy(xaWordRtArity6P(rtName))) {
    return 6n;
  } else if (al_truthy(xaWordRtArity7P(rtName))) {
    return 7n;
  } else if (al_truthy(xaWordRtArity8P(rtName))) {
    return 8n;
  } else if (al_truthy(xaWordRtArity9P(rtName))) {
    return 9n;
  } else if (((al_at(rtName, 3n) === 98n) && (al_at(rtName, 4n) === 95n))) {
    return xaBeX64RtFixedArityB(rtName);
  } else {
    return xaBeX64RtFixedArity2(rtName);
  }
}

/** Lookup table for non-`rt_b_*` fixed-arity runtime helpers, or -1 if unknown. */
export function xaBeX64RtFixedArity2(rtName: unknown): unknown {
  switch (al_at(rtName, 3n)) {
    case 97n:
    {
      if (al_equal(rtName, "rt_alloc")) {
        return 1n;
      } else if ((al_equal(rtName, "rt_add2") || al_equal(rtName, "rt_add2_fold"))) {
        return 2n;
      } else if (al_equal(rtName, "rt_alloc_clo")) {
        return 4n;
      } else if ((al_equal(rtName, "rt_arena_enter") || al_equal(rtName, "rt_arena_exit_mv"))) {
        return 0n;
      } else if (al_equal(rtName, "rt_arena_exit")) {
        return 1n;
      } else if ((al_equal(rtName, "rt_arena_unwind_to") || al_equal(rtName, "rt_arena_unwind_to_depth"))) {
        return 2n;
      } else {
        return -1n;
      }
    }
    case 99n:
    {
      if ((al_equal(rtName, "rt_cmp") ||
        al_equal(rtName, "rt_cmp_i") ||
        al_equal(rtName, "rt_cstr_to_num") ||
        al_equal(rtName, "rt_call_clo_vec"))) {
        return 2n;
      } else if ((al_equal(rtName, "rt_call_clo") || al_equal(rtName, "rt_crc32c_hw"))) {
        return 3n;
      } else if (al_equal(rtName, "rt_clone_thread")) {
        return 4n;
      } else {
        return -1n;
      }
    }
    case 100n:
    {
      if (al_equal(rtName, "rt_div2")) {
        return 2n;
      } else {
        return -1n;
      }
    }
    case 101n:
    {
      if (al_equal(rtName, "rt_equal_bool")) {
        return 2n;
      } else if ((al_equal(rtName, "rt_err_i32_rng") || al_equal(rtName, "rt_err_u8_rng"))) {
        return 0n;
      } else {
        return -1n;
      }
    }
    case 102n:
    {
      if (al_equal(rtName, "rt_ffi_state_get")) {
        return 0n;
      } else if ((al_equal(rtName, "rt_f64_unbox") ||
        al_equal(rtName, "rt_f64_from_i64_u") ||
        al_equal(rtName, "rt_f64_box") ||
        al_equal(rtName, "rt_f64_box_slow") ||
        al_equal(rtName, "rt_f64_to_str_raw") ||
        al_equal(rtName, "rt_fbip_reverse") ||
        al_equal(rtName, "rt_ffi_alloc_buf") ||
        al_equal(rtName, "rt_ffi_state_set") ||
        al_equal(rtName, "rt_ffi_secret_alloc") ||
        al_equal(rtName, "rt_ffi_handle_new") ||
        al_equal(rtName, "rt_ffi_handle_get") ||
        al_equal(rtName, "rt_ffi_handle_take") ||
        al_equal(rtName, "rt_ffi_handle_poison") ||
        al_equal(rtName, "rt_ffi_handle_free") ||
        al_equal(rtName, "rt_ffi_handle_valid_p") ||
        al_equal(rtName, "rt_ffi_bmi2_probe"))) {
        return 1n;
      } else if ((al_equal(rtName, "rt_ffi_free_buf") ||
        al_equal(rtName, "rt_ffi_zeroize") ||
        al_equal(rtName, "rt_ffi_cbytes_to_val") ||
        al_equal(rtName, "rt_ffi_cmutbytes_to_val") ||
        al_equal(rtName, "rt_ffi_handle_set") ||
        al_equal(rtName, "rt_ffi_handle_put"))) {
        return 2n;
      } else if ((al_equal(rtName, "rt_fbip_vec_set") ||
        al_equal(rtName, "rt_fbip_map_put") ||
        al_equal(rtName, "rt_fbip_ffi_read_f64_vec_into") ||
        al_equal(rtName, "rt_ffi_f64_dot_ptr_u"))) {
        return 3n;
      } else if (al_equal(rtName, "rt_fbip_f64_vec_axpy_u")) {
        return 2n;
      } else if ((al_equal(rtName, "rt_ffi_leb128_dec_bmi2") || al_equal(rtName, "rt_ffi_leb128_enc_bmi2"))) {
        return 5n;
      } else {
        return -1n;
      }
    }
    case 105n:
    {
      if (al_equal(rtName, "rt_i64_to_val")) {
        return 1n;
      } else {
        return -1n;
      }
    }
    case 106n:
    {
      if (al_equal(rtName, "rt_jit_invoke_tramp")) {
        return 7n;
      } else {
        return -1n;
      }
    }
    case 109n:
    {
      if ((al_equal(rtName, "rt_mul2") || al_equal(rtName, "rt_mod2") || al_equal(rtName, "rt_mul2_fold"))) {
        return 2n;
      } else if (al_equal(rtName, "rt_map_get_str_range")) {
        return 4n;
      } else {
        return -1n;
      }
    }
    case 110n:
    {
      if (al_equal(rtName, "rt_neg")) {
        return 1n;
      } else {
        return -1n;
      }
    }
    case 112n:
    {
      if ((al_equal(rtName, "rt_prim_oob") || al_equal(rtName, "rt_prim_oob_val"))) {
        return 0n;
      } else {
        return -1n;
      }
    }
    case 114n:
    {
      if (al_equal(rtName, "rt_rem_slot")) {
        return 2n;
      } else {
        return -1n;
      }
    }
    case 115n:
    {
      if ((al_equal(rtName, "rt_sub2") ||
        al_equal(rtName, "rt_str_append2") ||
        al_equal(rtName, "rt_sub2_fold"))) {
        return 2n;
      } else if (al_equal(rtName, "rt_sb_longjmp")) {
        return 1n;
      } else if ((al_equal(rtName, "rt_slice_chk") ||
        al_equal(rtName, "rt_str_range_to_str") ||
        al_equal(rtName, "rt_str_range_to_sym") ||
        al_equal(rtName, "rt_sha256_blocks_shani") ||
        al_equal(rtName, "rt_sha1_blocks_shani"))) {
        return 3n;
      } else if (al_equal(rtName, "rt_str_range_eq")) {
        return 4n;
      } else {
        return -1n;
      }
    }
    case 117n:
    {
      if ((al_equal(rtName, "rt_unwind_return") || al_equal(rtName, "rt_u64_to_val"))) {
        return 1n;
      } else {
        return -1n;
      }
    }
    case 118n:
    {
      if ((al_equal(rtName, "rt_val_to_i64") || al_equal(rtName, "rt_val_to_raw_i64"))) {
        return 1n;
      } else if ((al_equal(rtName, "rt_vref_f64s") || al_equal(rtName, "rt_vref_i64s"))) {
        return 2n;
      } else {
        return -1n;
      }
    }
    case 120n:
    {
      if ((al_equal(rtName, "rt_x64_detect_avx2_fma") ||
        al_equal(rtName, "rt_x64_detect_avx512vl_dq") ||
        al_equal(rtName, "rt_x64_detect_sse41") ||
        al_equal(rtName, "rt_x64_detect_sha_ni"))) {
        return 0n;
      } else {
        return -1n;
      }
    }
    default:
    {
      return -1n;
    }
  }
}

/**
 * Build the runtime ABI descriptor (name, arity, variadic-p, gc-p, clobbers, kind)
 * driving MIR safepoint flags and call.rt / tailcall.rt lowering.
 */
export function xaBeX64RtAbi(rtName: unknown): unknown {
  const varP = xaBeX64RtVariadicP(rtName);
  const arity = (al_truthy(varP) ? -1n : xaBeX64RtFixedArity1(rtName));
  const gcP = al_bool((!al_truthy(xaBeX64RtNogcP(rtName))));
  const clobs = xaBeX64CClobbers();
  const kind = (al_truthy(varP) ? sym("variadic") : sym("fixed"));
  return [rtName, arity, varP, gcP, clobs, kind];
}

/** Map an x86-64 GPR name ("rax".."r15") to its hardware encoding index 0..15, or -1. */
export function xaBeX64GprId(rname: unknown): unknown {
  if ((!stringp(rname))) {
    return -1n;
  } else {
    const n = al_len(rname);
    if ((n === 3n)) {
      if ((!(al_at(rname, 0n) === 114n))) {
        return -1n;
      } else {
        switch (al_at(rname, 1n)) {
          case 97n:
          {
            if ((al_at(rname, 2n) === 120n)) {
              return 0n;
            } else {
              return -1n;
            }
          }
          case 99n:
          {
            if ((al_at(rname, 2n) === 120n)) {
              return 1n;
            } else {
              return -1n;
            }
          }
          case 100n:
          {
            switch (al_at(rname, 2n)) {
              case 120n:
              {
                return 2n;
              }
              case 105n:
              {
                return 7n;
              }
              default:
              {
                return -1n;
              }
            }
          }
          case 98n:
          {
            switch (al_at(rname, 2n)) {
              case 120n:
              {
                return 3n;
              }
              case 112n:
              {
                return 5n;
              }
              default:
              {
                return -1n;
              }
            }
          }
          case 115n:
          {
            switch (al_at(rname, 2n)) {
              case 112n:
              {
                return 4n;
              }
              case 105n:
              {
                return 6n;
              }
              default:
              {
                return -1n;
              }
            }
          }
          case 49n:
          {
            const c2 = al_at(rname, 2n);
            if (((c2 >= 48n) && (c2 <= 53n))) {
              return al_wrap((10n + al_wrap((c2 - 48n))));
            } else {
              return -1n;
            }
          }
          default:
          {
            return -1n;
          }
        }
      }
    } else if ((n === 2n)) {
      if ((!(al_at(rname, 0n) === 114n))) {
        return -1n;
      } else {
        switch (al_at(rname, 1n)) {
          case 56n:
          {
            return 8n;
          }
          case 57n:
          {
            return 9n;
          }
          default:
          {
            return -1n;
          }
        }
      }
    } else {
      return -1n;
    }
  }
}

/** Map an x86-64 XMM register name ("xmm0".."xmm15") to its index 0..15, or -1. */
export function xaBeX64XmmId(rname: unknown): unknown {
  if ((!stringp(rname))) {
    return -1n;
  } else {
    const n = al_len(rname);
    if (((n === 4n) &&
      (al_at(rname, 0n) === 120n) &&
      (al_at(rname, 1n) === 109n) &&
      (al_at(rname, 2n) === 109n))) {
      const c3 = al_at(rname, 3n);
      if (((c3 >= 48n) && (c3 <= 57n))) {
        return al_wrap((c3 - 48n));
      } else {
        return -1n;
      }
    } else if (((n === 5n) &&
      (al_at(rname, 0n) === 120n) &&
      (al_at(rname, 1n) === 109n) &&
      (al_at(rname, 2n) === 109n) &&
      (al_at(rname, 3n) === 49n))) {
      const c4 = al_at(rname, 4n);
      if (((c4 >= 48n) && (c4 <= 53n))) {
        return al_wrap((10n + al_wrap((c4 - 48n))));
      } else {
        return -1n;
      }
    } else {
      return -1n;
    }
  }
}

/**
 * Parse a 256-bit "ymmN" edge-copy location name (tagged by `xa-be-x64-ymm-loc` for 32-byte vector vregs) to its
 * register id, or -1.
 */
export function xaBeX64YmmId(rname: unknown): unknown {
  if ((!stringp(rname))) {
    return -1n;
  } else {
    const n = al_len(rname);
    if (((n === 4n) &&
      (al_at(rname, 0n) === 121n) &&
      (al_at(rname, 1n) === 109n) &&
      (al_at(rname, 2n) === 109n))) {
      const c3 = al_at(rname, 3n);
      if (((c3 >= 48n) && (c3 <= 57n))) {
        return al_wrap((c3 - 48n));
      } else {
        return -1n;
      }
    } else if (((n === 5n) &&
      (al_at(rname, 0n) === 121n) &&
      (al_at(rname, 1n) === 109n) &&
      (al_at(rname, 2n) === 109n) &&
      (al_at(rname, 3n) === 49n))) {
      const c4 = al_at(rname, 4n);
      if (((c4 >= 48n) && (c4 <= 53n))) {
        return al_wrap((10n + al_wrap((c4 - 48n))));
      } else {
        return -1n;
      }
    } else {
      return -1n;
    }
  }
}

/**
 * Retag an XMM register location of a 32-byte vector vreg as "ymmN" so parallel copies move all 256 bits; a
 * 256-bit vector is never spilled (its 16-byte slots cannot hold it), so any other location fails closed.
 */
export function xaBeX64YmmLoc(loc: unknown): unknown {
  const xid = xaBeX64XmmId(loc);
  if ((xid >= 0n)) {
    return ("ymm" + al_str(xid));
  } else {
    throw new Error(("x64 SIMD: 256-bit vector not register-resident at a block edge: " + formatSexp(loc)));
  }
}

/**
 * Frame descriptor:
 * (vec 'x64-frame counted-p frameless-p n-gc-ra max-stage-slots n-tot
 *      stage-start saved-roots-regs saved-raw-offs raw-off-map
 *      tmp0-off tmp1-off tmp2-off tmp3-off raw-sub total-frame-bytes vrep-m has-simd live-m
 *      prof-fid prof-off alloca-base alloca-map
 *      pos-after-prof top-used xloc-map fscan-fl tier2-out-bytes [xmm15-scratch-p])
 * Frame accessor: whether the prologue emits a GC-scanned counted slot header.
 */
export function xaBeX64FrCountedP(fr: unknown): unknown {
  return al_vec_ref(fr, 1n);
}

/** Frame accessor: whether the function omits push rbp / mov rbp, rsp completely. */
export function xaBeX64FrFramelessP(fr: unknown): unknown {
  return al_vec_ref(fr, 2n);
}

/** Frame accessor: count of RA-assigned GC spill slots plus saved callee-root slots. */
export function xaBeX64FrNGcRa(fr: unknown): unknown {
  return al_vec_ref(fr, 3n);
}

/** Frame accessor: peak GC-rooted call/closure/arena staging slots needed in this function. */
export function xaBeX64FrMaxStage(fr: unknown): unknown {
  return al_vec_ref(fr, 4n);
}

/** Frame accessor: total GC-scanned qwords pushed below rbp (RA GC slots + staging slots). */
export function xaBeX64FrNTot(fr: unknown): unknown {
  return al_vec_ref(fr, 5n);
}

/** Frame accessor: starting GC-slot index of the reusable call/closure staging area. */
export function xaBeX64FrStageStart(fr: unknown): unknown {
  return al_vec_ref(fr, 6n);
}

/** Frame accessor: ordered list of callee-saved root GPR names preserved across the call. */
export function xaBeX64FrSavedRoots(fr: unknown): unknown {
  return al_vec_ref(fr, 7n);
}

/** Frame accessor: (reg . rbp-disp) pairs for saving callee-saved roots in uncounted frames. */
export function xaBeX64FrSavedRawOffs(fr: unknown): unknown {
  return al_vec_ref(fr, 8n);
}

/** Frame accessor: map from RA raw/SIMD spill slot index to negative rbp byte displacement. */
export function xaBeX64FrRawMap(fr: unknown): unknown {
  return al_vec_ref(fr, 9n);
}

/** Frame accessor: rbp offset of 16B-aligned backend scratch region tmp0. */
export function xaBeX64FrTmp0(fr: unknown): unknown {
  return al_vec_ref(fr, 10n);
}

/** Frame accessor: rbp offset of 16B-aligned backend scratch region tmp1. */
export function xaBeX64FrTmp1(fr: unknown): unknown {
  return al_vec_ref(fr, 11n);
}

/** Frame accessor: rbp offset of 16B-aligned backend scratch region tmp2. */
export function xaBeX64FrTmp2(fr: unknown): unknown {
  return al_vec_ref(fr, 12n);
}

/** Frame accessor: rbp offset of 16B-aligned backend scratch region tmp3. */
export function xaBeX64FrTmp3(fr: unknown): unknown {
  return al_vec_ref(fr, 13n);
}

/** Frame accessor: bytes to subtract from rsp below the pushed GC header+slots. */
export function xaBeX64FrRawSub(fr: unknown): unknown {
  return al_vec_ref(fr, 14n);
}

/** Frame accessor: total 16B-aligned frame bytes allocated below saved rbp. */
export function xaBeX64FrTotBytes(fr: unknown): unknown {
  return al_vec_ref(fr, 15n);
}

/**
 * Frame accessor: vreg id -> normalized representation (e.g. "simd", "f64", "val"), the MIR bridge's vector indexed by
 * vreg id or a map; read it through xa-air-ra-vrep-get.
 */
export function xaBeX64FrVrepM(fr: unknown): unknown {
  return al_vec_ref(fr, 16n);
}

/** Frame accessor: whether any vreg uses 128-bit SIMD, forcing 16-byte XMM save/restore. */
export function xaBeX64FrHasSimd(fr: unknown): unknown {
  return al_vec_ref(fr, 17n);
}

/** Frame accessor: set of vreg ids with non-negative live intervals (filters dead defs/params). */
export function xaBeX64FrLiveM(fr: unknown): unknown {
  return al_vec_ref(fr, 18n);
}

/** Frame accessor: numeric profiler function id from (prof-fid N), or nil when unprofiled. */
export function xaBeX64FrProfFid(fr: unknown): unknown {
  return al_vec_ref(fr, 19n);
}

/** Frame accessor: rbp offset of the 8-byte RDTSC entry timestamp slot when profiling is enabled. */
export function xaBeX64FrProfOff(fr: unknown): unknown {
  return al_vec_ref(fr, 20n);
}

/** Frame accessor: lowest negative rbp displacement anchoring l.alloca raw stack buffers. */
export function xaBeX64FrAllocaBase(fr: unknown): unknown {
  return al_vec_ref(fr, 21n);
}

/** Frame accessor: map from l.alloca destination vreg name to byte offset from alloca-base. */
export function xaBeX64FrAllocaMap(fr: unknown): unknown {
  return al_vec_ref(fr, 22n);
}

/** Frame accessor: frame byte offset immediately after the optional profiler timestamp slot. */
export function xaBeX64FrPosAfterProf(fr: unknown): unknown {
  return al_vec_ref(fr, 23n);
}

/** Frame accessor: total bytes occupied by GC header and slots above the raw frame area. */
export function xaBeX64FrTopUsed(fr: unknown): unknown {
  return al_vec_ref(fr, 24n);
}

/**
 * Frame accessor: pre-resolved concrete x86-64 operands, a vector indexed by vreg id (xa-be-x64-build-xloc-vec) or an
 * AIR vreg name -> operand map; read them through xa-be-x64-vreg-loc.
 */
export function xaBeX64FrXlocMap(fr: unknown): unknown {
  return al_vec_ref(fr, 25n);
}

/**
 * Frame accessor: bytes of the Tier-2 outgoing argument area reserved below the frame (0 for hand-built frames), so
 * frame trimming and compaction never shrink it.
 */
export function xaBeX64FrTier2OutBytes(fr: unknown): unknown {
  if ((al_len(fr) > 27n)) {
    return al_vec_ref(fr, 27n);
  } else {
    return 0n;
  }
}

/** Test whether an AIR attribute list carries a truthy boolean flag (bare or (key val)). */
export function xaBeX64AttrFlagP(attrs: unknown, key: unknown): unknown {
  const h = xaAirVGetAttr(attrs, key);
  if ((h === null)) {
    return xaAirVHasAttrP(attrs, key);
  } else {
    return al_bool((!(tail(h) === null)));
  }
}

/**
 * True when operand `op` is a vreg defined by `l.shl x k` with a constant 3 <= k < 64: its low three bits are
 * already zero, so an `l.fix.word` tag mask on it is a no-op.
 */
export function xaBeX64OpShl3P(op: unknown, airFn: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(op), sym("var"))))) {
    return null;
  } else {
    const ve = xaAirVValEntry(xaAirVOpArg1(op), xaAirFnValtbl(airFn));
    if (((ve === null) ||
      (!(al_equal(al_str(nth(5n, ve)), "l.shl"))) ||
      (!(numberp(nth(3n, ve)))) ||
      (!(numberp(nth(4n, ve)))) ||
      (nth(3n, ve) < 0n) ||
      (nth(4n, ve) < 0n) ||
      (nth(3n, ve) >= xaAirVNblks(xaAirFnBlocks(airFn))))) {
      return null;
    } else {
      const blk = xaAirVBlkAt(xaAirFnBlocks(airFn), nth(3n, ve));
      const insts = xaAirBlkInsts(blk);
      const dins = ((nth(4n, ve) < xaAirVNinsts(insts)) ? xaAirVInstAt(insts, nth(4n, ve)) : null);
      const dds = ((dins === null) ? null : xaAirInstDsts(dins));
      const a = ((dins === null) ? null : xaAirInstArgs(dins));
      return (
        al_bool((!(dins === null))) &&
        (
          al_equal(al_str(xaAirInstOp(dins)), "l.shl") &&
          (
            pairp(dds) &&
            (
              al_bool((tail(dds) === null)) &&
              (
                al_equal(xaAirVDstName(head(dds)), xaAirVOpArg1(op)) &&
                (
                  al_equal(al_str(xaAirVDstType(head(dds))), "i64") &&
                  (
                    pairp(a) &&
                    (
                      pairp(tail(a)) &&
                      (
                        al_eq(xaAirVOpTag(nth(1n, a)), sym("imm-i")) &&
                        (
                          numberp(xaAirVOpArg1(nth(1n, a))) &&
                          (al_bool((xaAirVOpArg1(nth(1n, a)) >= 3n)) && al_bool((xaAirVOpArg1(nth(1n, a)) < 64n)))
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
  }
}

/** Verify all switch arm keys are fixnum-sized integers and find their [min, max] bounds. */
export function xaBeX64SwitchJtblScan(arms: unknown, scrutValP: unknown, mn: unknown, mx: unknown, n: unknown): unknown {
  if ((arms === null)) {
    return [n, mn, mx];
  } else {
    const key = xaAirVOpArg1(head(arms));
    if (((!numberp(key)) || f64p(key) || (!al_truthy(xaBeX64FixnumFits(key))))) {
      return null;
    } else {
      const nmn = (((mn === null) || (key < mn)) ? key : mn);
      const nmx = (((mx === null) || (key > mx)) ? key : mx);
      return xaBeX64SwitchJtblScan(tail(arms), scrutValP, nmn, nmx, al_wrap((n + 1n)));
    }
  }
}

/** Jump-table metadata of a switch in air-fn, or nil for a small switch of a `leaf-nojt` clone (compare chain instead). */
export function xaBeX64SwitchJtblInfoFn(airFn: unknown, args: unknown, valtbl: unknown): unknown {
  return xaBeLeafNojtJinfo(xaBeLeafNojtP(airFn), xaBeX64SwitchJtblInfo(args, valtbl));
}

/**
 * Decide whether a switch terminator qualifies for dense jump-table lowering
 * (>=4 integer arms, span <= 256, density <= 2*n + 8) and extract its dispatch descriptor.
 */
export function xaBeX64SwitchJtblInfo(args: unknown, valtbl: unknown): unknown {
  if ((!pairp(args))) {
    return null;
  } else {
    const opScrut = head(args);
    const sty = xaAirVOpType(opScrut, valtbl);
    const scrutValP = xaAirVTypeIsP(sty, "val");
    const revRest = reverse(tail(args));
    const defBref = head(revRest);
    const arms = reverse(tail(revRest));
    const sc = xaBeX64SwitchJtblScan(arms, scrutValP, null, null, 0n);
    if ((sc === null)) {
      return null;
    } else {
      const n = nth(0n, sc);
      const mn = nth(1n, sc);
      const mx = nth(2n, sc);
      const span = ((mx - mn) + 1n);
      if (((n >= 4n) && (span > 0n) && (span <= 256n) && (span <= (al_wrap((2n * n)) + 8n)))) {
        return [opScrut, scrutValP, mn, span, arms, defBref];
      } else {
        return null;
      }
    }
  }
}

/**
 * Survey raw spill slots and SIMD reps together. Cache each assigned location in reverse vreg order,
 * using RA's dense allocation when available and its id-keyed map for the unchecked/legacy path.
 */
// local
function xaBeX64ScanRawSlots(vregs: unknown, i: unknown, n: unknown, locMap: unknown, locVec: unknown, simdM: unknown, maxIdx: unknown, hasSimd: unknown, locs: unknown): unknown {
  if ((i >= n)) {
    return [simdM, maxIdx, locs, hasSimd];
  } else {
    const vr = al_vec_ref(vregs, i);
    const simdP = al_equal(xaAirRaVregRep(vr), "simd");
    const loc = (al_truthy(locVec) ? al_vec_ref(locVec, i) : (locMap.get(xaAirRaVregId(vr)) ?? null));
    if (al_truthy(xaAirRaRawSlotP(loc))) {
      const sidx = nth(1n, loc);
      const nmax = ((sidx > maxIdx) ? sidx : maxIdx);
      const nsm = (al_truthy(simdP) ? mapPut(simdM, sidx, true) : simdM);
      return xaBeX64ScanRawSlots(vregs, al_wrap((i + 1n)), n, locMap, locVec, nsm, nmax, (al_truthy(hasSimd) ? hasSimd : simdP), cons(loc, locs));
    } else {
      return xaBeX64ScanRawSlots(vregs, al_wrap((i + 1n)), n, locMap, locVec, simdM, maxIdx, (al_truthy(hasSimd) ? hasSimd : simdP), cons(loc, locs));
    }
  }
}

/** Partition raw spill slot indices 0..max into 16-byte SIMD slots and 8-byte scalar slots. */
export function xaBeX64SplitRawSlots(i: bigint, maxIdx: bigint, simdM: unknown, s16Acc: XaBeX64I64List, s8Acc: XaBeX64I64List): [XaBeX64I64List, XaBeX64I64List] {
  if ((i > maxIdx)) {
    return cons(reverse(s16Acc), reverse(s8Acc));
  } else if (simdM.has(i)) {
    return xaBeX64SplitRawSlots(al_wrap((i + 1n)), maxIdx, simdM, cons(i, s16Acc), s8Acc);
  } else {
    return xaBeX64SplitRawSlots(al_wrap((i + 1n)), maxIdx, simdM, s16Acc, cons(i, s8Acc));
  }
}

/** Assign 16-byte-aligned negative rbp offsets to each SIMD raw spill slot. */
export function xaBeX64Map16bSlots(slots: XaBeX64I64List, basePos: bigint, m: XaBeX64SlotMap): XaBeX64SlotMap {
  if ((slots === null)) {
    return m;
  } else {
    const npos = al_wrap((basePos + 16n));
    return xaBeX64Map16bSlots(tail(slots), npos, mapPut(m, head(slots), al_wrap((0n - npos))));
  }
}

/** Assign 8-byte negative rbp offsets to each scalar raw spill slot. */
export function xaBeX64Map8bSlots(slots: XaBeX64I64List, basePos: bigint, m: XaBeX64SlotMap): XaBeX64SlotMap {
  if ((slots === null)) {
    return m;
  } else {
    const npos = al_wrap((basePos + 8n));
    return xaBeX64Map8bSlots(tail(slots), npos, mapPut(m, head(slots), al_wrap((0n - npos))));
  }
}

/** Unwrap RA saved-root entries into a plain list of callee-saved GPR names. */
export function xaBeX64ExtractRootRegs(savedRoots: unknown, acc: XaBeX64StrList): XaBeX64StrList {
  if ((savedRoots === null)) {
    return reverse(acc);
  } else {
    const it = head(savedRoots);
    const r = (pairp(it) ? tail(it) : it);
    return xaBeX64ExtractRootRegs(tail(savedRoots), cons(r, acc));
  }
}

/** Assign 8-byte negative rbp save offsets for callee-saved roots in uncounted frames. */
export function xaBeX64MapSavedRegs(regs: XaBeX64StrList, basePos: bigint, acc: XaBeX64RegOffList): XaBeX64RegOffList {
  if ((regs === null)) {
    return reverse(acc);
  } else {
    const npos = al_wrap((basePos + 8n));
    return xaBeX64MapSavedRegs(tail(regs), npos, cons(cons(head(regs), al_wrap((0n - npos))), acc));
  }
}

/** Scan uncounted `(reg-name . rbp-off)` pairs to collect qword slot indices `q12`/`q13` (`(-off)/8` in 2..6). */
// local
function xaBeX64NhrHdrScan(pairs: unknown, q12: unknown, q13: unknown): unknown {
  if ((pairs === null)) {
    if (((q12 === 0n) && (q13 === 0n))) {
      return 0n;
    } else {
      return (1515870720n | (al_wrap((q12 << 4n)) | q13));
    }
  } else {
    const p = head(pairs);
    const rn = head(p);
    const q = (al_wrap((0n - tail(p))) >> 3n);
    if (al_equal(rn, "r12")) {
      if (((q >= 2n) && (q <= 6n))) {
        return xaBeX64NhrHdrScan(tail(pairs), q, q13);
      } else {
        throw new Error("x64: r12 save slot out of compact no-heap-regs range");
      }
    } else if (al_equal(rn, "r13")) {
      if (((q >= 2n) && (q <= 6n))) {
        return xaBeX64NhrHdrScan(tail(pairs), q12, q);
      } else {
        throw new Error("x64: r13 save slot out of compact no-heap-regs range");
      }
    } else {
      return xaBeX64NhrHdrScan(tail(pairs), q12, q13);
    }
  }
}

/**
 * Compute the uncounted `[rbp - 8]` header immediate: `0` normally, or `0x5A5A5A00 | (q12 << 4) | q13` when `r12`/`r13`
 * are saved (skipped by GC since `>= 65536`; walked and cleared by `rt_restore_heap_regs` on error traps).
 */
export function xaBeX64NhrHdrTag(savedRawOffs: unknown): unknown {
  return xaBeX64NhrHdrScan(savedRawOffs, 0n, 0n);
}

/** True when a register name list contains either nursery heap register (`r12` or `r13`). */
// local
function xaBeX64HasHeapRegP(regs: unknown): unknown {
  if ((regs === null)) {
    return null;
  } else if ((al_equal(head(regs), "r12") || al_equal(head(regs), "r13"))) {
    return true;
  } else {
    return xaBeX64HasHeapRegP(tail(regs));
  }
}

/** Count GPR versus FP/SIMD function parameters to detect SysV register overflow (>6 GPR or >8 XMM). */
export function xaBeX64CountParamsKinds(params: unknown, gcnt: bigint, fcnt: bigint): XaBeX64I64Pair {
  if ((params === null)) {
    return cons(gcnt, fcnt);
  } else {
    const pty = xaAirVParamType(head(params));
    const rk = xaAirRaRepKind(xaAirRaNormRep(((pty === null) ? "val" : pty)));
    if ((al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")))) {
      return xaBeX64CountParamsKinds(tail(params), gcnt, al_wrap((fcnt + 1n)));
    } else {
      return xaBeX64CountParamsKinds(tail(params), al_wrap((gcnt + 1n)), fcnt);
    }
  }
}

/** Count GPR versus FP/SIMD call arguments to detect extra-arg staging needs. */
export function xaBeX64CountArgsKinds(args: unknown, gcnt: bigint, fcnt: bigint, valtbl: unknown): XaBeX64I64Pair {
  if ((args === null)) {
    return cons(gcnt, fcnt);
  } else {
    const oty = xaAirVOpType(head(args), valtbl);
    const rk = xaAirRaRepKind(xaAirRaNormRep(((oty === null) ? "val" : oty)));
    if ((al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")))) {
      return xaBeX64CountArgsKinds(tail(args), gcnt, al_wrap((fcnt + 1n)), valtbl);
    } else {
      return xaBeX64CountArgsKinds(tail(args), al_wrap((gcnt + 1n)), fcnt, valtbl);
    }
  }
}

/** Return true if a call's arguments exceed x86-64's 6 GPR or 8 XMM argument registers. */
export function xaBeX64ExtraArgsNeedP(args: unknown, valtbl: unknown): unknown {
  const kc = xaBeX64CountArgsKinds(args, 0n, 0n, valtbl);
  return (al_bool((head(kc) > 6n)) || al_bool((tail(kc) > 8n)));
}

/** Check whether a resolved parallel-copy sequence touches frame-relative scratch slots. */
export function xaBeX64MovsNeedTmpP(movs: unknown): unknown {
  if ((movs === null)) {
    return null;
  } else if (al_truthy((() => {
    const d = nth(1n, head(movs));
    const s = nth(2n, head(movs));
    return (
      (
        pairp(d) &&
        (
          al_eq(head(d), sym("scratch-slot")) ||
          (
            al_eq(head(d), sym("fp-tmp")) ||
            (
              al_eq(head(d), sym("fp-tmp2")) ||
              (
                al_eq(head(d), sym("simd-tmp")) ||
                (al_eq(head(d), sym("simd-tmp2")) || al_eq(head(d), sym("ymm-tmp")))
              )
            )
          )
        )
      ) ||
      (
        pairp(s) &&
        (
          al_eq(head(s), sym("scratch-slot")) ||
          (
            al_eq(head(s), sym("fp-tmp")) ||
            (
              al_eq(head(s), sym("fp-tmp2")) ||
              (
                al_eq(head(s), sym("simd-tmp")) ||
                (al_eq(head(s), sym("simd-tmp2")) || al_eq(head(s), sym("ymm-tmp")))
              )
            )
          )
        )
      )
    );
  })())) {
    return true;
  } else {
    return xaBeX64MovsNeedTmpP(tail(movs));
  }
}

/** Check whether any RA-generated parallel copy in the function requires frame scratch slots. */
export function xaBeX64ParcopiesNeedTmpP(pcs: unknown): unknown {
  if ((pcs === null)) {
    return null;
  } else if (al_truthy(xaBeX64MovsNeedTmpP(nth(2n, head(pcs))))) {
    return true;
  } else {
    return xaBeX64ParcopiesNeedTmpP(tail(pcs));
  }
}

/**
 * Scan all blocks to determine if any instruction or terminator can invoke a runtime/callee
 * (disqualifying frameless leaf emission).
 */
export function xaBeX64FnHasAnyCallP(blks: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const blk = xaAirVBlkAt(blks, i);
    const insts = xaAirBlkInsts(blk);
    const ni = xaAirVNinsts(insts);
    const term = xaAirBlkTerm(blk);
    const tmOp = ((term === null) ? "" : al_str(xaAirTermOp(term)));
    if ((al_truthy(xaBeX64InstsHaveCallP(insts, 0n, ni)) ||
      al_equal(tmOp, "tailcall.clo") ||
      al_equal(tmOp, "tailcall.rt") ||
      al_equal(tmOp, "h.catch-ret") ||
      (al_equal(tmOp, "trap") &&
        pairp(xaAirTermArgs(term)) &&
        al_equal(al_str(xaAirVOpArg1(head(xaAirTermArgs(term)))), "user")))) {
      return true;
    } else {
      return xaBeX64FnHasAnyCallP(blks, al_wrap((i + 1n)), n);
    }
  }
}

/** Check whether a block's instruction vector contains any call, allocation, WB, arena, catch, or memset op. */
export function xaBeX64InstsHaveCallP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    if ((al_equal(op, "call") ||
      al_equal(op, "call.u") ||
      al_equal(op, "call.clo") ||
      al_equal(op, "call.rt") ||
      al_equal(op, "call.ext") ||
      al_equal(op, "call.ext.raw") ||
      al_equal(op, "h.mv.call") ||
      al_equal(op, "l.alloc") ||
      al_equal(op, "l.alloc.fill") ||
      al_equal(op, "l.store.wb") ||
      al_equal(op, "h.arena.enter") ||
      al_equal(op, "h.arena.exit") ||
      al_equal(op, "h.catch.enter") ||
      al_equal(op, "l.memset") ||
      (al_equal(op, "h.clo.new") && (xaListLen(args) > 1n)))) {
      return true;
    } else {
      return xaBeX64InstsHaveCallP(insts, al_wrap((i + 1n)), n);
    }
  }
}

/**
 * Compute how many GC-rooted staging qwords one instruction needs across a safepoint
 * (closure/variadic argv, multi-value arena exit, closure env capture, or alloc.fill).
 */
export function xaBeX64InstStageNeed(ins: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  const dsts = xaAirInstDsts(ins);
  if ((al_equal(op, "call.clo") || al_equal(op, "h.mv.call"))) {
    return xaBeX64Max2(0n, al_wrap((xaListLen(args) - 1n)));
  } else if (al_equal(op, "call.rt")) {
    const rtName = xaAirVCalleeName(args);
    if ((stringp(rtName) && al_truthy(xaBeX64RtVariadicP(rtName)))) {
      return xaBeX64Max2(0n, al_wrap((xaListLen(args) - 1n)));
    } else {
      return 0n;
    }
  } else if (al_equal(op, "h.arena.exit")) {
    if ((xaListLen(dsts) > 1n)) {
      return xaListLen(args);
    } else {
      return 0n;
    }
  } else if ((al_equal(op, "h.clo.new") && (xaListLen(args) > 1n))) {
    return xaListLen(args);
  } else if (al_equal(op, "l.alloc.fill")) {
    return 1n;
  } else {
    return 0n;
  }
}

/** Compute GC-rooted staging qwords required by tailcall.clo, variadic tailcall.rt, or user trap. */
export function xaBeX64TermStageNeed(term: unknown): unknown {
  if ((term === null)) {
    return 0n;
  } else {
    const op = al_str(xaAirTermOp(term));
    const args = xaAirTermArgs(term);
    if (al_equal(op, "tailcall.clo")) {
      return xaBeX64Max2(0n, al_wrap((xaListLen(args) - 1n)));
    } else if (al_equal(op, "tailcall.rt")) {
      const rtName = xaAirVCalleeName(args);
      if ((stringp(rtName) && al_truthy(xaBeX64RtVariadicP(rtName)))) {
        return xaBeX64Max2(0n, al_wrap((xaListLen(args) - 1n)));
      } else {
        return 0n;
      }
    } else if (al_equal(op, "trap")) {
      if ((pairp(args) && al_equal(al_str(xaAirVOpArg1(head(args))), "user"))) {
        return xaBeX64Max2(0n, al_wrap((xaListLen(args) - 1n)));
      } else {
        return 0n;
      }
    } else {
      return 0n;
    }
  }
}

/** Compute the maximum staging slot requirement across a single block's instructions. */
export function xaBeX64BlkMaxStage(insts: unknown, i: unknown, n: unknown, mx: unknown): unknown {
  if ((i >= n)) {
    return mx;
  } else {
    const need = xaBeX64InstStageNeed(xaAirVInstAt(insts, i));
    return xaBeX64BlkMaxStage(insts, al_wrap((i + 1n)), n, xaBeX64Max2(mx, need));
  }
}

/**
 * True when `l.cpu.has` arguments `args` name `avx2-fma`, which lowers to one load of a cached runtime flag (no CPUID,
 * so no fixed-register clobbers and no rbx save slot).
 */
export function xaBeX64CpuHasFlagP(args: unknown): unknown {
  return (
    pairp(args)
      ? (
        pairp(head(args))
          ? (
            stringp(xaAirVOpArg1(head(args)))
              ? (() => {
                const f = stringDowncase(xaAirVOpArg1(head(args)));
                return (al_equal(f, "avx2-fma") || (al_equal(f, "f16c") || al_equal(f, "sse41")));
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** Conservatively detect instructions whose lowering may spill a register to [rbp+tmp0..tmp3]. */
export function xaBeX64InstMayUseTmpP(ins: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  return (
    al_equal(op, "l.bswap") ||
    (
      al_equal(op, "l.rotr32") ||
      (
        (al_equal(op, "l.cpu.has") && al_bool((!al_truthy(xaBeX64CpuHasFlagP(xaAirInstArgs(ins)))))) ||
        (
          al_equal(op, "l.fence") ||
          (
            al_equal(op, "l.sys") ||
            (
              al_equal(op, "l.xchg") ||
              (
                al_equal(op, "l.xadd") ||
                (
                  al_equal(op, "l.cas") ||
                  (
                    al_equal(op, "l.fma") ||
                    (
                      al_equal(op, "l.fmsub") ||
                      (
                        al_equal(op, "l.fsqrt") ||
                        (
                          al_equal(op, "l.ffloor") ||
                          (
                            al_equal(op, "l.fceil") ||
                            (
                              al_equal(op, "l.ftrunc") ||
                              (
                                al_equal(op, "l.fadd") ||
                                (
                                  al_equal(op, "l.fsub") ||
                                  (
                                    al_equal(op, "l.fmul") ||
                                    (
                                      al_equal(op, "l.fdiv") ||
                                      (
                                        al_equal(op, "l.fmin") ||
                                        (
                                          al_equal(op, "l.fmax") ||
                                          (
                                            al_equal(op, "l.fcmp") ||
                                            (
                                              al_equal(op, "l.cvt.i64.f64") ||
                                              (
                                                al_equal(op, "l.cvt.f64.i64") ||
                                                (
                                                  al_equal(op, "l.cvt.f32.f64") ||
                                                  (
                                                    al_equal(op, "l.cvt.f64.f32") ||
                                                    (
                                                      al_equal(op, "l.add.ovf") ||
                                                      (
                                                        al_equal(op, "l.sub.ovf") ||
                                                        (
                                                          al_equal(op, "l.mul.ovf") ||
                                                          (
                                                            al_equal(op, "l.add.c") ||
                                                            (
                                                              al_equal(op, "l.sub.c") ||
                                                              (
                                                                al_equal(op, "l.load") ||
                                                                (
                                                                  al_equal(op, "l.load.imm") ||
                                                                  (
                                                                    al_equal(op, "l.load.vol") ||
                                                                    (
                                                                      al_equal(op, "l.load.acq") ||
                                                                      (
                                                                        al_equal(op, "l.load.sc") ||
                                                                        (
                                                                          al_equal(op, "l.loadx") ||
                                                                          (
                                                                            al_equal(op, "l.store") ||
                                                                            (
                                                                              al_equal(op, "l.store.vol") ||
                                                                              (
                                                                                al_equal(op, "l.store.rel") ||
                                                                                (
                                                                                  al_equal(op, "l.store.sc") ||
                                                                                  (
                                                                                    al_equal(op, "l.storex") ||
                                                                                    (
                                                                                      al_equal(op, "l.tc.load") ||
                                                                                      (
                                                                                        al_equal(op, "l.tc.store") ||
                                                                                        (
                                                                                          al_equal(op, "v.load") ||
                                                                                          (
                                                                                            al_equal(op, "v.store") ||
                                                                                            (
                                                                                              al_equal(op, "v.add") ||
                                                                                              (
                                                                                                al_equal(op, "v.mul") ||
                                                                                                (
                                                                                                  al_equal(op, "v.min") ||
                                                                                                  (
                                                                                                    al_equal(op, "v.max") ||
                                                                                                    (
                                                                                                      al_equal(op, "v.div") ||
                                                                                                      (
                                                                                                        al_equal(op, "v.sqrt") ||
                                                                                                        (
                                                                                                          al_equal(op, "v.fma") ||
                                                                                                          (
                                                                                                            al_equal(op, "v.cmpeq") ||
                                                                                                            (
                                                                                                              al_equal(op, "v.cmpgt") ||
                                                                                                              (
                                                                                                                al_equal(op, "v.movemask") ||
                                                                                                                (
                                                                                                                  al_equal(op, "v.broadcast") ||
                                                                                                                  (
                                                                                                                    al_equal(op, "v.pack") ||
                                                                                                                    (
                                                                                                                      al_equal(op, "v.packh") ||
                                                                                                                      (
                                                                                                                        al_equal(op, "v.reduce") ||
                                                                                                                        (
                                                                                                                          al_equal(op, "l.eq") ||
                                                                                                                          (
                                                                                                                            al_equal(op, "l.ne") ||
                                                                                                                            (
                                                                                                                              al_equal(op, "l.lt") ||
                                                                                                                              (
                                                                                                                                al_equal(op, "l.le") ||
                                                                                                                                (
                                                                                                                                  al_equal(op, "l.gt") ||
                                                                                                                                  (
                                                                                                                                    al_equal(op, "l.ge") ||
                                                                                                                                    (
                                                                                                                                      al_equal(op, "l.ult") ||
                                                                                                                                      (al_equal(op, "l.ule") || (al_equal(op, "l.ugt") || al_equal(op, "l.uge")))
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
 * Conservatively detect terminators (multi-arg tailcalls, jump-table switches, MV ret)
 * that may require rbp-relative scratch slots.
 */
export function xaBeX64TermMayUseTmpP(tm: unknown, valtbl: unknown, nojt: unknown): unknown {
  if ((tm === null)) {
    return null;
  } else {
    const op = al_str(xaAirTermOp(tm));
    const args = xaAirTermArgs(tm);
    return al_or(
      (
        (al_equal(op, "tailcall") || al_equal(op, "tailcall.u") || al_equal(op, "tailcall.rt"))
          ? (
            pairp(args)
              ? (() => {
                const kc = xaBeX64CountArgsKinds(tail(args), 0n, 0n, valtbl);
                return (al_bool((head(kc) > 6n)) || al_bool((tail(kc) >= 2n)));
              })()
              : null
          )
          : null
      ),
      () => (
        (
          al_equal(op, "switch") &&
          (
            pairp(args) &&
            (
              al_bool((!(al_eq(xaAirVOpTag(head(args)), sym("var"))))) ||
              al_bool((!(xaBeLeafNojtJinfo(nojt, xaBeX64SwitchJtblInfo(args, valtbl)) === null)))
            )
          )
        ) ||
        (al_equal(op, "ret") && al_bool((xaListLen(args) > 1n)))
      )
    );
  }
}

/** Check whether any instruction in a block may use frame scratch slots. */
export function xaBeX64BlkUsesTmpP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaBeX64InstMayUseTmpP(xaAirVInstAt(insts, i)))) {
    return true;
  } else {
    return xaBeX64BlkUsesTmpP(insts, al_wrap((i + 1n)), n);
  }
}

/**
 * Check whether any block or terminator in a function may require rbp-relative scratch slots (nojt: a `leaf-nojt` fn,
 * whose small switches lower without jump tables; see xa-be-x64-switch-jtbl-info-fn).
 */
export function xaBeX64FnUsesTmpP(blks: unknown, i: unknown, n: unknown, valtbl: unknown, nojt: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const blk = xaAirVBlkAt(blks, i);
    const insts = xaAirBlkInsts(blk);
    if ((al_truthy(xaBeX64BlkUsesTmpP(insts, 0n, xaAirVNinsts(insts))) ||
      al_truthy(xaBeX64TermMayUseTmpP(xaAirBlkTerm(blk), valtbl, nojt)))) {
      return true;
    } else {
      return xaBeX64FnUsesTmpP(blks, al_wrap((i + 1n)), n, valtbl, nojt);
    }
  }
}

/** Compute the peak GC-rooted staging slot count across all blocks and terminators of a function. */
export function xaBeX64FnMaxStage(blks: unknown, i: unknown, n: unknown, mx: unknown): unknown {
  if ((i >= n)) {
    return mx;
  } else {
    const blk = xaAirVBlkAt(blks, i);
    const insts = xaAirBlkInsts(blk);
    const m1 = xaBeX64BlkMaxStage(insts, 0n, xaAirVNinsts(insts), mx);
    const m2 = xaBeX64TermStageNeed(xaAirBlkTerm(blk));
    return xaBeX64FnMaxStage(blks, al_wrap((i + 1n)), n, xaBeX64Max2(m1, m2));
  }
}

/**
 * Single-pass scan for (cons max-stage flags) over a block's instructions;
 * flags bits: 1=has-call, 2=has-alloca, 4=has-fp-get, 8=has-switch.
 */
export function xaBeX64ScanBlkFrame(insts: unknown, i: unknown, n: unknown, mx: unknown, fl: unknown): unknown {
  if ((i >= n)) {
    return cons(mx, fl);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : (symbolp(op0) ? symbolToString(op0) : al_str(op0)));
    const c0 = ((al_len(op) > 0n) ? al_at(op, 0n) : 0n);
    if ((c0 === 108n)) {
      const c2 = ((al_len(op) > 2n) ? al_at(op, 2n) : 0n);
      if ((c2 === 97n)) {
        if (al_equal(op, "l.alloc.fill")) {
          return xaBeX64ScanBlkFrame(insts, al_wrap((i + 1n)), n, xaBeX64Max2(mx, 1n), (fl | 1n));
        } else if (al_equal(op, "l.alloc")) {
          return xaBeX64ScanBlkFrame(insts, al_wrap((i + 1n)), n, mx, (fl | 1n));
        } else if (al_equal(op, "l.alloca")) {
          return xaBeX64ScanBlkFrame(insts, al_wrap((i + 1n)), n, mx, (fl | 2n));
        } else {
          return xaBeX64ScanBlkFrame(insts, al_wrap((i + 1n)), n, mx, fl);
        }
      } else if (((c2 === 115n) && al_equal(op, "l.store.wb"))) {
        return xaBeX64ScanBlkFrame(insts, al_wrap((i + 1n)), n, mx, (fl | 1n));
      } else if (((c2 === 109n) && al_equal(op, "l.memset"))) {
        return xaBeX64ScanBlkFrame(insts, al_wrap((i + 1n)), n, mx, (fl | 1n));
      } else if (((c2 === 102n) && al_equal(op, "l.fp.get"))) {
        return xaBeX64ScanBlkFrame(insts, al_wrap((i + 1n)), n, mx, (fl | 4n));
      } else {
        return xaBeX64ScanBlkFrame(insts, al_wrap((i + 1n)), n, mx, fl);
      }
    } else if ((c0 === 99n)) {
      const need = (al_equal(op, "call.clo") ? xaBeX64Max2(0n, al_wrap((xaListLen(xaAirInstArgs(ins)) - 1n))) : (al_equal(op, "call.rt") ? (() => {
        const args = xaAirInstArgs(ins);
        const rtName = xaAirVCalleeName(args);
        if ((stringp(rtName) && al_truthy(xaBeX64RtVariadicP(rtName)))) {
          return xaBeX64Max2(0n, al_wrap((xaListLen(args) - 1n)));
        } else {
          return 0n;
        }
      })() : 0n));
      return xaBeX64ScanBlkFrame(insts, al_wrap((i + 1n)), n, xaBeX64Max2(mx, need), (fl | 1n));
    } else if ((c0 === 104n)) {
      if (al_equal(op, "h.mv.call")) {
        const need = xaBeX64Max2(0n, al_wrap((xaListLen(xaAirInstArgs(ins)) - 1n)));
        return xaBeX64ScanBlkFrame(insts, al_wrap((i + 1n)), n, xaBeX64Max2(mx, need), (fl | 1n));
      } else if (al_equal(op, "h.arena.exit")) {
        const need = ((xaListLen(xaAirInstDsts(ins)) > 1n) ? xaListLen(xaAirInstArgs(ins)) : 0n);
        return xaBeX64ScanBlkFrame(insts, al_wrap((i + 1n)), n, xaBeX64Max2(mx, need), (fl | 1n));
      } else if (al_equal(op, "h.clo.new")) {
        const na = xaListLen(xaAirInstArgs(ins));
        if ((na > 1n)) {
          return xaBeX64ScanBlkFrame(insts, al_wrap((i + 1n)), n, xaBeX64Max2(mx, na), (fl | 1n));
        } else {
          return xaBeX64ScanBlkFrame(insts, al_wrap((i + 1n)), n, mx, fl);
        }
      } else if ((al_equal(op, "h.arena.enter") || al_equal(op, "h.catch.enter"))) {
        return xaBeX64ScanBlkFrame(insts, al_wrap((i + 1n)), n, mx, (fl | 1n));
      } else {
        return xaBeX64ScanBlkFrame(insts, al_wrap((i + 1n)), n, mx, fl);
      }
    } else {
      return xaBeX64ScanBlkFrame(insts, al_wrap((i + 1n)), n, mx, fl);
    }
  }
}

/** Single-pass function scan returning (cons max-stage flags) with bits 1=call, 2=alloca, 4=fp.get, 8=switch. */
export function xaBeX64ScanFnFrame(blks: unknown, i: unknown, n: unknown, mx: unknown, fl: unknown): unknown {
  if ((i >= n)) {
    return cons(mx, fl);
  } else {
    const blk = xaAirVBlkAt(blks, i);
    const insts = xaAirBlkInsts(blk);
    const r1 = xaBeX64ScanBlkFrame(insts, 0n, xaAirVNinsts(insts), mx, fl);
    const mx1 = head(r1);
    const fl1 = tail(r1);
    const term = xaAirBlkTerm(blk);
    if ((term === null)) {
      return xaBeX64ScanFnFrame(blks, al_wrap((i + 1n)), n, mx1, fl1);
    } else {
      const tmOp0 = xaAirTermOp(term);
      const tmOp = (stringp(tmOp0) ? tmOp0 : (symbolp(tmOp0) ? symbolToString(tmOp0) : al_str(tmOp0)));
      const c0 = ((al_len(tmOp) > 0n) ? al_at(tmOp, 0n) : 0n);
      if ((c0 === 116n)) {
        const targs = xaAirTermArgs(term);
        const tneed = xaBeX64TermStageNeed(term);
        const thc = (
          al_equal(tmOp, "tailcall.clo") ||
          (
            al_equal(tmOp, "tailcall.rt") ||
            (
              al_equal(tmOp, "trap") &&
              (pairp(targs) && al_equal(al_str(xaAirVOpArg1(head(targs))), "user"))
            )
          )
        );
        const tdtc = (al_equal(tmOp, "tailcall") || al_equal(tmOp, "tailcall.u"));
        const fl2 = (al_truthy(thc) ? (fl1 | 1n) : fl1);
        const fl3 = (al_truthy(tdtc) ? (fl2 | 16n) : fl2);
        return xaBeX64ScanFnFrame(blks, al_wrap((i + 1n)), n, xaBeX64Max2(mx1, tneed), fl3);
      } else if (((c0 === 115n) && al_equal(tmOp, "switch"))) {
        return xaBeX64ScanFnFrame(blks, al_wrap((i + 1n)), n, mx1, (fl1 | 8n));
      } else if (((c0 === 104n) && al_equal(tmOp, "h.catch-ret"))) {
        return xaBeX64ScanFnFrame(blks, al_wrap((i + 1n)), n, mx1, (fl1 | 1n));
      } else {
        return xaBeX64ScanFnFrame(blks, al_wrap((i + 1n)), n, mx1, fl1);
      }
    }
  }
}

/**
 * Concrete x86-64 operand of RA location `loc` for vreg record `vr` (nil when it has none here, so
 * `xa-be-x64-vreg-loc` falls back to its checked slow path).
 */
export function xaBeX64XlocOfLoc(loc: unknown, vr: unknown, rmap1: unknown, tmp0: unknown, tmp1: unknown): unknown {
  if (stringp(loc)) {
    const gid = xaBeX64GprId(loc);
    if ((gid >= 0n)) {
      return cons(sym("gpr"), gid);
    } else {
      const xid = xaBeX64XmmId(loc);
      if ((xid >= 0n)) {
        return cons(sym("xmm"), xid);
      } else {
        return null;
      }
    }
  } else if (pairp(loc)) {
    const tag = head(loc);
    if (al_eq(tag, sym("gc-slot"))) {
      return cons(sym("mem"), al_wrap((-16n - al_wrap((8n * nth(1n, loc))))));
    } else if (al_eq(tag, sym("raw-slot"))) {
      const off = (rmap1.get(nth(1n, loc)) ?? null);
      if ((off === null)) {
        return null;
      } else {
        return cons((al_equal(xaAirRaVregRep(vr), "simd") ? sym("mem-simd") : sym("mem")), off);
      }
    } else if (al_eq(tag, sym("simd-slot"))) {
      const off = (rmap1.get(nth(1n, loc)) ?? null);
      if ((off === null)) {
        return null;
      } else {
        return cons(sym("mem-simd"), off);
      }
    } else if (al_eq(tag, sym("scratch-slot"))) {
      return cons(sym("mem"), tmp0);
    } else if (al_eq(tag, sym("fp-tmp"))) {
      return cons(sym("mem-16tmp"), tmp0);
    } else if (al_eq(tag, sym("fp-tmp2"))) {
      return cons(sym("mem-16tmp"), tmp1);
    } else if (al_eq(tag, sym("simd-tmp"))) {
      return cons(sym("mem-simd"), tmp0);
    } else if (al_eq(tag, sym("simd-tmp2"))) {
      return cons(sym("mem-simd"), tmp1);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Pre-resolve every allocated vreg's concrete x86-64 operand into a single `vname -> xloc` map once per function
 * (the fallback form of `xa-be-x64-build-xloc-vec` for vreg tables whose ids are not their indices).
 */
export function xaBeX64BuildXlocMap(vregs: unknown, i: unknown, n: unknown, locMap: unknown, rmap1: unknown, tmp0: unknown, tmp1: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const vr = al_vec_ref(vregs, i);
    const vid = xaAirRaVregId(vr);
    const loc = (locMap.get(vid) ?? null);
    if ((loc === null)) {
      return xaBeX64BuildXlocMap(vregs, al_wrap((i + 1n)), n, locMap, rmap1, tmp0, tmp1, acc);
    } else {
      const xloc = xaBeX64XlocOfLoc(loc, vr, rmap1, tmp0, tmp1);
      const nacc = ((xloc === null) ? acc : mapPut(acc, xaAirRaVregName(vr), xloc));
      return xaBeX64BuildXlocMap(vregs, al_wrap((i + 1n)), n, locMap, rmap1, tmp0, tmp1, nacc);
    }
  }
}

/**
 * Resolve the reverse-order allocation list into forward vreg order without a list reversal.
 * Sparse vreg ids keep the existing name-keyed fallback.
 */
// local
function xaBeX64BuildXlocVec(vregs: unknown, i: unknown, locs: unknown, rmap1: unknown, tmp0: unknown, tmp1: unknown, acc: unknown): unknown {
  if ((i < 0n)) {
    return xaAirListToVec(acc);
  } else {
    const vr = al_vec_ref(vregs, i);
    const vid = xaAirRaVregId(vr);
    if ((!(numberp(vid) && (vid === i)))) {
      return null;
    } else {
      const loc = head(locs);
      return xaBeX64BuildXlocVec(vregs, al_wrap((i - 1n)), tail(locs), rmap1, tmp0, tmp1, cons(((loc === null) ? null : xaBeX64XlocOfLoc(loc, vr, rmap1, tmp0, tmp1)), acc));
    }
  }
}

/**
 * Compute the complete x86-64 stack frame layout (counted vs uncounted vs frameless,
 * GC header/slots, 16B SIMD + 8B raw spill offsets, tmp0..tmp3, prof slot, and l.alloca area).
 */
export function xaBeX64BuildFrameOpts(airFn: unknown, mfn: unknown, raRes: unknown, vrepM: unknown, framelessMode: unknown): unknown {
  const blks = xaAirFnBlocks(airFn);
  const nb = xaAirVNblks(blks);
  const valtbl = xaAirFnValtbl(airFn);
  const vregs = xaAirRaMfnVregs(mfn);
  const nv = al_len(vregs);
  const locMap = xaAirRaResLocMap(raRes);
  const raCounted = xaAirRaResCountedP(raRes);
  const raNgc = xaAirRaResNGcSlots(raRes);
  const fscan = xaBeX64ScanFnFrame(blks, 0n, nb, 0n, 0n);
  const maxStage = head(fscan);
  const fscanFl = tail(fscan);
  const hasCall = al_bool((!((fscanFl & 1n) === 0n)));
  const liveM = xaBeX64LiveVids(xaAirRaIvinfoIvs(xaAirRaResIvinfo(raRes)), nv);
  const pcTmp = xaBeX64ParcopiesNeedTmpP(xaAirRaResParcopies(raRes));
  const savedRoots = xaBeX64ExtractRootRegs(xaAirRaResSavedRoots(raRes), null);
  const kRoots = xaListLen(savedRoots);
  const effCounted = (al_truthy(raCounted) ? raCounted : al_bool((maxStage > 0n)));
  const _nhrChk = (
    (al_truthy(effCounted) && al_truthy(xaBeX64HasHeapRegP(savedRoots)))
      ? (() => { throw new Error("x64: r12/r13 cannot be allocated in a counted GC frame"); })()
      : null
  );
  const effNgcRa = (al_truthy(effCounted) ? (al_truthy(raCounted) ? raNgc : kRoots) : 0n);
  const nTot = (al_truthy(effCounted) ? al_wrap((effNgcRa + maxStage)) : 0n);
  const stageStart = effNgcRa;
  const rscan = xaBeX64ScanRawSlots(vregs, 0n, nv, locMap, xaAirRaResLocVec(raRes), new Map(), -1n, null, null);
  const hasSimd = al_vec_ref(rscan, 3n);
  const simdM = al_vec_ref(rscan, 0n);
  const maxRawIdx = xaBeX64PlanMaxRaw(xaAirRaResSavePlan(raRes), al_vec_ref(rscan, 1n));
  const hasRaw = al_bool((maxRawIdx >= 0n));
  const profH = xaAirVGetAttr(xaAirFnAttrs(airFn), "prof-fid");
  const profFid = (((!(profH === null)) && numberp(tail(profH))) ? tail(profH) : null);
  const allocaScan = (((fscanFl & 2n) === 0n) ? cons(0n, new Map()) : xaAirRaScanAllocas(airFn));
  const totalAllocaBytes = head(allocaScan);
  const allocaOffsMap = tail(allocaScan);
  const hasAlloca = al_bool((totalAllocaBytes > 0n));
  const hasMvExtras = al_bool((xaListLen(xaAirFnRets(airFn)) > 4n));
  const isrP = xaAirVHasAttrP(xaAirFnAttrs(airFn), "isr");
  const t2Out = xaBeX64Tier2OutBytes(airFn);
  const canFramelessBase = (
    al_bool((!al_truthy(effCounted))) &&
    (
      al_bool((t2Out === 0n)) &&
      (
        al_bool((!al_truthy(xaBeX64Tier2InP(airFn)))) &&
        (
          al_bool((!al_truthy(isrP))) &&
          (
            al_bool((!al_truthy(hasCall))) &&
            (
              al_bool((savedRoots === null)) &&
              (
                al_bool((!al_truthy(hasRaw))) &&
                (
                  al_bool((profFid === null)) &&
                  (al_bool((!al_truthy(hasAlloca))) && al_bool((!al_truthy(hasMvExtras))))
                )
              )
            )
          )
        )
      )
    )
  );
  const framelessP = (al_eq(framelessMode, sym("force-frame")) ? null : (al_eq(framelessMode, sym("try-frameless")) ? (al_truthy(canFramelessBase) ? al_bool((!al_truthy(pcTmp))) : null) : (
    al_truthy(canFramelessBase)
      ? (
        (!al_truthy(pcTmp))
          ? (
            (!al_truthy(hasSimd))
              ? (
                al_truthy((() => {
                  const pk = xaBeX64CountParamsKinds(xaAirFnParams(airFn), 0n, 0n);
                  return (al_bool((head(pk) <= 6n)) && al_bool((tail(pk) < 2n)));
                })())
                  ? al_bool((!(al_truthy(xaBeX64FnUsesTmpP(blks, 0n, nb, valtbl, xaBeLeafNojtP(airFn))))))
                  : null
              )
              : null
          )
          : null
      )
      : null
  )));
  const rsplit = (al_truthy(hasRaw) ? xaBeX64SplitRawSlots(0n, maxRawIdx, simdM, null, null) : cons(null, null));
  const s16 = rsplit[0];
  const s8 = rsplit[1];
  const n16 = xaListLen(s16);
  const n8 = xaListLen(s8);
  const topUsed = al_wrap((8n * al_wrap((1n + nTot))));
  const savedRawRegs = (al_truthy(effCounted) ? null : (al_truthy(isrP) ? xaAppendFast(savedRoots, ["rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "r11"]) : savedRoots));
  const nSavedRaw = xaListLen(savedRawRegs);
  const savedRawOffs = xaBeX64MapSavedRegs(savedRawRegs, topUsed, null);
  const posAfterSaved = al_wrap((topUsed + al_wrap((8n * nSavedRaw))));
  const posAfter16 = (
    (n16 > 0n)
      ? (() => {
        const first16 = xaBeX64AlignUp(posAfterSaved, 16n);
        return al_wrap((first16 + al_wrap((16n * n16))));
      })()
      : posAfterSaved
  );
  const rmap0 = (
    (n16 > 0n)
      ? xaBeX64Map16bSlots(s16, xaBeX64AlignUp(posAfterSaved, 16n), new Map())
      : new Map()
  );
  const rmap1 = xaBeX64Map8bSlots(s8, posAfter16, rmap0);
  const posAfter8 = al_wrap((posAfter16 + al_wrap((8n * n8))));
  const profOff = ((profFid === null) ? 0n : al_wrap((0n - al_wrap((posAfter8 + 8n)))));
  const posAfterProf = ((profFid === null) ? posAfter8 : al_wrap((posAfter8 + 8n)));
  const tmpBase = xaBeX64AlignUp(posAfterProf, 16n);
  const tmp0Off = al_wrap((0n - al_wrap((tmpBase + 16n))));
  const tmp1Off = al_wrap((0n - al_wrap((tmpBase + 32n))));
  const tmp2Off = al_wrap((0n - al_wrap((tmpBase + 48n))));
  const tmp3Off = al_wrap((0n - al_wrap((tmpBase + 64n))));
  const allocaStartPos = xaBeX64AlignUp(al_wrap((tmpBase + 64n)), 16n);
  const allocaEndPos = xaBeX64AlignUp(al_wrap((allocaStartPos + totalAllocaBytes)), 16n);
  const allocaBaseRbpOff = (al_truthy(hasAlloca) ? al_wrap((0n - allocaEndPos)) : 0n);
  const totalBelow = (al_truthy(framelessP) ? 0n : (al_truthy(hasAlloca) ? al_wrap((allocaEndPos + t2Out)) : al_wrap((xaBeX64AlignUp(al_wrap((tmpBase + 64n)), 16n) + t2Out))));
  const rawSub = (al_truthy(framelessP) ? 0n : al_wrap((totalBelow - topUsed)));
  const xlocV = xaBeX64BuildXlocVec(vregs, al_wrap((nv - 1n)), al_vec_ref(rscan, 2n), rmap1, tmp0Off, tmp1Off, null);
  const xlocMap = (
    (xlocV === null)
      ? xaBeX64BuildXlocMap(vregs, 0n, nv, locMap, rmap1, tmp0Off, tmp1Off, new Map())
      : xlocV
  );
  return [
    sym("x64-frame"),
    effCounted,
    framelessP,
    effNgcRa,
    maxStage,
    nTot,
    stageStart,
    savedRoots,
    savedRawOffs,
    rmap1,
    tmp0Off,
    tmp1Off,
    tmp2Off,
    tmp3Off,
    rawSub,
    totalBelow,
    vrepM,
    hasSimd,
    liveM,
    profFid,
    profOff,
    allocaBaseRbpOff,
    allocaOffsMap,
    posAfterProf,
    topUsed,
    xlocMap,
    fscanFl,
    t2Out
  ];
}

/** Build the default x86-64 frame descriptor using conservative frameless eligibility. */
export function xaBeX64BuildFrame(airFn: unknown, mfn: unknown, raRes: unknown, vrepM: unknown): unknown {
  return xaBeX64BuildFrameOpts(airFn, mfn, raRes, vrepM, null);
}

/**
 * Convert RA loc -> concrete x64 operand:
 * (cons 'gpr id) | (cons 'xmm id) | (cons 'mem off) | (cons 'mem-simd off) | (cons 'mem-16tmp off)
 */
export function xaBeX64ResolveLocTyped(loc: unknown, simdP: unknown, fr: unknown): unknown {
  if (stringp(loc)) {
    const gid = xaBeX64GprId(loc);
    if ((gid >= 0n)) {
      return cons(sym("gpr"), gid);
    } else {
      const xid = xaBeX64XmmId(loc);
      if ((xid >= 0n)) {
        return cons(sym("xmm"), xid);
      } else {
        const yid = xaBeX64YmmId(loc);
        if ((yid >= 0n)) {
          return cons(sym("ymm"), yid);
        } else {
          throw new Error(("Unknown x64 register: " + loc));
        }
      }
    }
  } else if (pairp(loc)) {
    const tag = head(loc);
    if (al_eq(tag, sym("gc-slot"))) {
      return cons(sym("mem"), al_wrap((-16n - al_wrap((8n * nth(1n, loc))))));
    } else if (al_eq(tag, sym("raw-slot"))) {
      const off = (xaBeX64FrRawMap(fr).get(nth(1n, loc)) ?? null);
      if ((off === null)) {
        throw new Error(("Missing raw-slot offset: " + al_str(nth(1n, loc))));
      } else {
        return cons((al_truthy(simdP) ? sym("mem-simd") : sym("mem")), off);
      }
    } else if (al_eq(tag, sym("simd-slot"))) {
      const off = (xaBeX64FrRawMap(fr).get(nth(1n, loc)) ?? null);
      if ((off === null)) {
        throw new Error(("Missing simd-slot offset: " + al_str(nth(1n, loc))));
      } else {
        return cons(sym("mem-simd"), off);
      }
    } else if (al_eq(tag, sym("scratch-slot"))) {
      return cons(sym("mem"), xaBeX64FrTmp0(fr));
    } else if (al_eq(tag, sym("fp-tmp"))) {
      return cons(sym("mem-16tmp"), xaBeX64FrTmp0(fr));
    } else if (al_eq(tag, sym("fp-tmp2"))) {
      return cons(sym("mem-16tmp"), xaBeX64FrTmp1(fr));
    } else if (al_eq(tag, sym("simd-tmp"))) {
      return cons(sym("mem-simd"), xaBeX64FrTmp0(fr));
    } else if (al_eq(tag, sym("simd-tmp2"))) {
      return cons(sym("mem-simd"), xaBeX64FrTmp1(fr));
    } else if (al_eq(tag, sym("ymm-tmp"))) {
      return cons(sym("mem-ymm"), xaBeX64FrTmp3(fr));
    } else {
      throw new Error(("Unsupported loc: " + formatSexp(loc)));
    }
  } else {
    throw new Error(("Invalid loc: " + formatSexp(loc)));
  }
}

/** Resolve an RA location to a non-SIMD concrete x86-64 operand (gpr, xmm, or rbp-relative mem). */
export function xaBeX64ResolveLoc(loc: unknown, fr: unknown): unknown {
  return xaBeX64ResolveLocTyped(loc, null, fr);
}

/** Compute the rbp displacement for counted GC slot s: -16 - 8*s (below saved rbp and slot-count header). */
export function xaBeX64GcSlotOff(s: unknown): unknown {
  return al_wrap((-16n - al_wrap((8n * s))));
}

/** Compute the rbp displacement for reusable GC staging slot idx. */
export function xaBeX64StageSlotOff(fr: unknown, idx: unknown): unknown {
  return xaBeX64GcSlotOff(al_wrap((xaBeX64FrStageStart(fr) + idx)));
}

/** Return the lowest rbp displacement of a reversed-order staged argv array so [argv + 8*j] ascends. */
export function xaBeX64StageArgvOff(fr: unknown, argc: unknown): unknown {
  return xaBeX64GcSlotOff(al_wrap((xaBeX64FrStageStart(fr) + al_wrap((argc - 1n)))));
}

/**
 * State threaded through codegen:
 * (list acc cold-acc cmod)
 * Prepend one x86-64 IR instruction onto the hot code accumulator in codegen state.
 */
export function xaBeX64Emit(ins: unknown, st: unknown): unknown {
  return cons(cons(ins, head(st)), tail(st));
}

/** Prepend `ins` onto the hot code accumulator only when `p` holds (an optional step of an `->>` emission chain). */
export function xaBeX64EmitIf(p: unknown, ins: unknown, st: unknown): unknown {
  if (al_truthy(p)) {
    return xaBeX64Emit(ins, st);
  } else {
    return st;
  }
}

/** Prepend one x86-64 IR instruction onto the out-of-line cold code accumulator. */
export function xaBeX64EmitCold(ins: unknown, st: unknown): unknown {
  return [nth(0n, st), cons(ins, nth(1n, st)), nth(2n, st)];
}

/** Allocate a fresh local code label from the module state while preserving accumulators. */
export function xaBeX64NewLbl(pfx: unknown, st: unknown): unknown {
  const lp = xaCmodLabel(pfx, nth(2n, st));
  return cons(head(lp), [nth(0n, st), nth(1n, st), tail(lp)]);
}

/** Extract the hardware GPR id (0..15) from a resolved operand, or -1 if memory/XMM. */
export function xaBeX64OpGprId(xloc: unknown): unknown {
  if ((pairp(xloc) && al_eq(head(xloc), sym("gpr")))) {
    return tail(xloc);
  } else {
    return -1n;
  }
}

/** Extract the hardware XMM id (0..15) from a resolved operand, or -1 if memory/GPR. */
export function xaBeX64OpXmmId(xloc: unknown): unknown {
  if ((pairp(xloc) && al_eq(head(xloc), sym("xmm")))) {
    return tail(xloc);
  } else {
    return -1n;
  }
}

/** Return the first candidate register id not present in the forbidden set. */
export function xaBeX64PickTempLoop(cands: XaBeX64I64List, forbid: XaBeX64I64List): bigint {
  if ((cands === null)) {
    return 0n;
  } else if (al_truthy(xaBeX64InListP(head(cands), forbid))) {
    return xaBeX64PickTempLoop(tail(cands), forbid);
  } else {
    return head(cands);
  }
}

/** Pick a temporary GPR outside the forbidden list (preferring caller-saved regs) for save/restore use. */
export function xaBeX64PickGprTemp(forbid: XaBeX64I64List): bigint {
  return xaBeX64PickTempLoop([0n, 1n, 2n, 6n, 7n, 8n, 9n, 10n], forbid);
}

/**
 * Pick a temporary XMM register outside the forbidden list from frame fr's candidate list: `(15 14 0 1 2 3)` for every
 * frame except a Win64 leaf frame, whose list `(5 4 3 2 1 0)` (frame slot 29) keeps every pick volatile, so no Win64 leaf
 * lowering ever names xmm6..xmm15 (docs/ALIEN-LEAF-CABI-DESIGN.md Section 3.6).
 */
export function xaBeX64PickXmmTemp(fr: unknown, forbid: XaBeX64I64List): bigint {
  return xaBeX64PickTempLoop(xaBeX64FrXmmCands(fr), forbid);
}

/** XMM temporary candidate list of frame fr (slot 29 when present, else the shared `(15 14 0 1 2 3)`). */
export function xaBeX64FrXmmCands(fr: unknown): XaBeX64I64List {
  if ((vecp(fr) && (al_len(fr) > 29n) && pairp(al_vec_ref(fr, 29n)))) {
    return al_vec_ref(fr, 29n);
  } else {
    return [15n, 14n, 0n, 1n, 2n, 3n];
  }
}

/** Frame fr with slot 29 set to the XMM temporary candidate list cands (fr unchanged when cands is nil). */
export function xaBeX64FrWithXmmCands(fr: unknown, cands: unknown): unknown {
  if (((cands === null) || (!(al_len(fr) === 29n)))) {
    return fr;
  } else {
    return xaAirListToVec(append(xaBeX64VecToList(fr), [cands]));
  }
}

/**
 * Emit a move loading a resolved GPR, any rbp-relative slot (8 bytes), or XMM operand into a target GPR; a dead
 * (nil) location is a no-op and any other location fails closed.
 */
export function xaBeX64LoadGpr(xloc: unknown, reg: unknown, st: unknown): unknown {
  const tag = (pairp(xloc) ? head(xloc) : null);
  const val = (pairp(xloc) ? tail(xloc) : null);
  if (al_eq(tag, sym("gpr"))) {
    if ((val === reg)) {
      return st;
    } else {
      return xaBeX64Emit([1n, reg, val], st);
    }
  } else if ((al_eq(tag, sym("mem")) ||
    al_eq(tag, sym("mem-simd")) ||
    al_eq(tag, sym("mem-16tmp")) ||
    al_eq(tag, sym("mem-ymm")))) {
    return xaBeX64Emit([2n, reg, 5n, val], st);
  } else if (al_eq(tag, sym("xmm"))) {
    return xaBeX64Emit([80n, reg, val], st);
  } else if ((tag === null)) {
    return st;
  } else {
    throw new Error(("x64: GPR load from unsupported location " + formatSexp(xloc)));
  }
}

/**
 * Emit a move storing a GPR value into a resolved GPR, any rbp-relative slot (8 bytes), or XMM operand; a dead
 * (nil) location is a no-op and any other location fails closed.
 */
export function xaBeX64StoreGpr(xloc: unknown, reg: unknown, st: unknown): unknown {
  const tag = (pairp(xloc) ? head(xloc) : null);
  const val = (pairp(xloc) ? tail(xloc) : null);
  if (al_eq(tag, sym("gpr"))) {
    if ((val === reg)) {
      return st;
    } else {
      return xaBeX64Emit([1n, val, reg], st);
    }
  } else if ((al_eq(tag, sym("mem")) ||
    al_eq(tag, sym("mem-simd")) ||
    al_eq(tag, sym("mem-16tmp")) ||
    al_eq(tag, sym("mem-ymm")))) {
    return xaBeX64Emit([3n, 5n, val, reg], st);
  } else if (al_eq(tag, sym("xmm"))) {
    return xaBeX64Emit([79n, val, reg], st);
  } else if ((tag === null)) {
    return st;
  } else {
    throw new Error(("x64: GPR store to unsupported location " + formatSexp(xloc)));
  }
}

/**
 * Load a resolved operand into an XMM register, copying all 128 bits with a register `movdqa` when the function
 * uses SIMD (movsd only copies the low 64 bits; a stack round trip would sit on every loop-carried vector).
 */
export function xaBeX64LoadXmm(xloc: unknown, xreg: unknown, fr: unknown, st: unknown): unknown {
  const tag = head(xloc);
  const val = tail(xloc);
  if (al_eq(tag, sym("xmm"))) {
    if ((val === xreg)) {
      return st;
    } else if (al_truthy(xaBeX64FrHasSimd(fr))) {
      return xaBeX64Emit([152n, xreg, val], st);
    } else {
      return xaBeX64Emit([94n, xreg, val], st);
    }
  } else if (al_eq(tag, sym("mem"))) {
    return xaBeX64Emit([95n, xreg, 5n, val], st);
  } else if ((al_eq(tag, sym("mem-simd")) || al_eq(tag, sym("mem-16tmp")))) {
    return xaBeX64Emit([97n, xreg, 5n, val], st);
  } else if (al_eq(tag, sym("gpr"))) {
    return xaBeX64Emit([79n, xreg, val], st);
  } else if ((al_eq(tag, sym("ymm")) || al_eq(tag, sym("mem-ymm")))) {
    throw new Error(("x64 SIMD: 128-bit load from a 256-bit location " + formatSexp(xloc)));
  } else {
    return st;
  }
}

/** Construct a width-appropriate XMM save instruction (movups if SIMD is active, else movsd). */
export function xaBeX64XmmSaveIns(fr: unknown, base: unknown, disp: unknown, xreg: unknown): unknown {
  return [(al_truthy(xaBeX64FrHasSimd(fr)) ? 98n : 96n), base, disp, xreg];
}

/** Construct a width-appropriate XMM restore instruction (movups if SIMD is active, else movsd). */
export function xaBeX64XmmRestIns(fr: unknown, xreg: unknown, base: unknown, disp: unknown): unknown {
  return [(al_truthy(xaBeX64FrHasSimd(fr)) ? 97n : 95n), xreg, base, disp];
}

/**
 * True when XMM `x` is the target's reserved FP scratch (`xmm15` on SysV and Android x86-64: the allocator never
 * assigns it and no caller expects it preserved), so a lowering temporary there needs no save or restore.
 */
export function xaBeX64XmmFreeP(fr: unknown, x: unknown): unknown {
  return (
    al_bool((x === 15n)) &&
    (al_bool((al_len(fr) > 28n)) && al_bool((!(al_vec_ref(fr, 28n) === null))))
  );
}

/** Save XMM temporary `x` to `[base + disp]` before a lowering clobbers it, unless it is the free FP scratch. */
export function xaBeX64EmitXmmTmpSave(fr: unknown, base: unknown, disp: unknown, x: unknown, st: unknown): unknown {
  if (al_truthy(xaBeX64XmmFreeP(fr, x))) {
    return st;
  } else {
    return xaBeX64Emit(xaBeX64XmmSaveIns(fr, base, disp, x), st);
  }
}

/** Restore XMM temporary `x` from `[base + disp]` after a lowering clobbered it, unless it is the free FP scratch. */
export function xaBeX64EmitXmmTmpRest(fr: unknown, x: unknown, base: unknown, disp: unknown, st: unknown): unknown {
  if (al_truthy(xaBeX64XmmFreeP(fr, x))) {
    return st;
  } else {
    return xaBeX64Emit(xaBeX64XmmRestIns(fr, x, base, disp), st);
  }
}

/** Save XMM temporary `x` with explicit store opcode `op` (96 movsd, 98 movupd) unless it is the free FP scratch. */
export function xaBeX64EmitXmmTmpSaveOp(fr: unknown, op: unknown, disp: unknown, x: unknown, st: unknown): unknown {
  if (al_truthy(xaBeX64XmmFreeP(fr, x))) {
    return st;
  } else {
    return xaBeX64Emit([op, 5n, disp, x], st);
  }
}

/** Restore XMM temporary `x` with explicit load opcode `op` (95 movsd, 97 movupd) unless it is the free FP scratch. */
export function xaBeX64EmitXmmTmpRestOp(fr: unknown, op: unknown, x: unknown, disp: unknown, st: unknown): unknown {
  if (al_truthy(xaBeX64XmmFreeP(fr, x))) {
    return st;
  } else {
    return xaBeX64Emit([op, x, 5n, disp], st);
  }
}

/**
 * Frame `fr` extended with slot 28: whether the RA target reserves `xmm15` as the free FP scratch (shorter
 * hand-built frames are first padded with a nil `fscan-fl` and a 0 Tier-2 outgoing area).
 */
export function xaBeX64FrWithScratch(fr: unknown, target: unknown): unknown {
  if ((al_len(fr) > 28n)) {
    return fr;
  } else {
    const pad = ((al_len(fr) === 26n) ? [null, 0n] : ((al_len(fr) === 27n) ? [0n] : null));
    return xaAirListToVec(append(xaBeX64VecToList(fr), append(pad, [xaAirRaTgtIsReservedP(target, "xmm15")])));
  }
}

/** Store an XMM register into a resolved destination, preserving 128-bit SIMD lanes when active. */
export function xaBeX64StoreXmm(xloc: unknown, xreg: unknown, fr: unknown, st: unknown): unknown {
  const tag = head(xloc);
  const val = tail(xloc);
  if (al_eq(tag, sym("xmm"))) {
    if ((val === xreg)) {
      return st;
    } else if (al_truthy(xaBeX64FrHasSimd(fr))) {
      const tmp3 = xaBeX64FrTmp3(fr);
      const __th_1 = st;
      const __th_2 = xaBeX64Emit([98n, 5n, tmp3, xreg], __th_1);
      return xaBeX64Emit([97n, val, 5n, tmp3], __th_2);
    } else {
      return xaBeX64Emit([94n, val, xreg], st);
    }
  } else if (al_eq(tag, sym("mem"))) {
    return xaBeX64Emit([96n, 5n, val, xreg], st);
  } else if ((al_eq(tag, sym("mem-simd")) || al_eq(tag, sym("mem-16tmp")))) {
    return xaBeX64Emit([98n, 5n, val, xreg], st);
  } else if (al_eq(tag, sym("gpr"))) {
    return xaBeX64Emit([80n, val, xreg], st);
  } else if ((al_eq(tag, sym("ymm")) || al_eq(tag, sym("mem-ymm")))) {
    throw new Error(("x64 SIMD: 128-bit store to a 256-bit location " + formatSexp(xloc)));
  } else {
    return st;
  }
}

/** Narrow a widened 256-bit location to its 128-bit view: `ymm` -> `xmm` register, `mem-ymm` temp -> `mem-simd`. */
export function xaBeX64NarrowXloc(xloc: unknown): unknown {
  if (al_eq(head(xloc), sym("ymm"))) {
    return cons(sym("xmm"), tail(xloc));
  } else if (al_eq(head(xloc), sym("mem-ymm"))) {
    return cons(sym("mem-simd"), tail(xloc));
  } else {
    return xloc;
  }
}

/**
 * Emit a move between any two resolved x86-64 locations, routing mem-to-mem copies through
 * unallocated scratch r11 (two 8-byte moves for 16-byte SIMD slots). 256-bit `ymm` registers move to each other
 * (`vmovapd`) and to the 32-byte `mem-ymm` cycle temp (`vmovupd`); any other `ymm`/`mem-ymm` move is narrowed.
 */
export function xaBeX64MovXloc(dstXloc: unknown, srcXloc: unknown, fr: unknown, st: unknown): unknown {
  if (al_equal(dstXloc, srcXloc)) {
    return st;
  } else {
    const dt = head(dstXloc);
    const dv = tail(dstXloc);
    const sT = head(srcXloc);
    const sv = tail(srcXloc);
    if ((al_eq(dt, sym("ymm")) ||
      al_eq(sT, sym("ymm")) ||
      al_eq(dt, sym("mem-ymm")) ||
      al_eq(sT, sym("mem-ymm")))) {
      if ((al_eq(dt, sym("ymm")) && al_eq(sT, sym("ymm")))) {
        return xaBeX64Emit([164n, dv, sv], st);
      } else if ((al_eq(dt, sym("ymm")) && al_eq(sT, sym("mem-ymm")))) {
        return xaBeX64Emit([106n, dv, 5n, sv], st);
      } else if ((al_eq(dt, sym("mem-ymm")) && al_eq(sT, sym("ymm")))) {
        return xaBeX64Emit([107n, 5n, dv, sv], st);
      } else if ((al_eq(dt, sym("mem-ymm")) && al_eq(sT, sym("mem-ymm")))) {
        throw new Error("x64 SIMD: 256-bit cycle temp copied onto itself");
      } else {
        return xaBeX64MovXloc(xaBeX64NarrowXloc(dstXloc), xaBeX64NarrowXloc(srcXloc), fr, st);
      }
    } else if (al_eq(dt, sym("gpr"))) {
      return xaBeX64LoadGpr(srcXloc, dv, st);
    } else if (al_eq(sT, sym("gpr"))) {
      return xaBeX64StoreGpr(dstXloc, sv, st);
    } else if (al_eq(dt, sym("xmm"))) {
      return xaBeX64LoadXmm(srcXloc, dv, fr, st);
    } else if (al_eq(sT, sym("xmm"))) {
      return xaBeX64StoreXmm(dstXloc, sv, fr, st);
    } else if (((al_eq(dt, sym("mem-simd")) || al_eq(dt, sym("mem-16tmp"))) &&
      (al_eq(sT, sym("mem-simd")) || al_eq(sT, sym("mem-16tmp"))))) {
      const __th_1 = st;
      const __th_2 = xaBeX64Emit([2n, 11n, 5n, sv], __th_1);
      const __th_3 = xaBeX64Emit([3n, 5n, dv, 11n], __th_2);
      const __th_4 = xaBeX64Emit([2n, 11n, 5n, al_wrap((sv + 8n))], __th_3);
      return xaBeX64Emit([3n, 5n, al_wrap((dv + 8n)), 11n], __th_4);
    } else {
      const __th_1 = st;
      const __th_2 = xaBeX64Emit([2n, 11n, 5n, sv], __th_1);
      return xaBeX64Emit([3n, 5n, dv, 11n], __th_2);
    }
  }
}

/** Lower a cycle-free sequence of RA parallel-copy moves into concrete x86-64 instructions. */
export function xaBeX64EmitParcopyMovs(movs: unknown, fr: unknown, st: unknown): unknown {
  if ((movs === null)) {
    return st;
  } else {
    const m = head(movs);
    const dloc = xaBeX64ResolveLoc(nth(1n, m), fr);
    const sloc = xaBeX64ResolveLoc(nth(2n, m), fr);
    return xaBeX64EmitParcopyMovs(tail(movs), fr, xaBeX64MovXloc(dloc, sloc, fr, st));
  }
}

/** Allocate a parallel-safe, unique static data label prefixed with the module's object prefix. */
export function xaBeX64NewDataLbl(pfx: unknown, st: unknown): unknown {
  const lp = xaCmodNextId(nth(2n, st));
  const cm1 = tail(lp);
  return cons(xaObjSym(pfx, head(lp), cm1), [nth(0n, st), nth(1n, st), cm1]);
}

/**
 * Emit an 8B-aligned immutable static f64 heap box (header 4312 + raw bits) in .data
 * and load its tag-5 pointer into reg.
 */
export function xaBeX64EmitStaticF64Box(bits: unknown, reg: unknown, st: unknown): unknown {
  const lp = xaBeX64NewDataLbl("xbx_df64_", st);
  const lbl = head(lp);
  const st1 = tail(lp);
  const __th_1 = (() => {
    const __th_1 = nth(2n, st1);
    const __th_2 = xaCmodEmitData([50n], __th_1);
    const __th_3 = xaCmodEmitData([0n, lbl], __th_2);
    const __th_4 = xaCmodEmitData([46n, 4312n], __th_3);
    return xaCmodEmitData([46n, bits], __th_4);
  })();
  const __th_2 = [nth(0n, st1), nth(1n, st1), __th_1];
  const __th_3 = xaBeX64Emit([15n, reg, lbl], __th_2);
  return xaBeX64Emit([11n, reg, 5n], __th_3);
}

/**
 * Append a raw string .data record: 8-aligned label, the bytes, then 1..8 NULs so it stays NUL-terminated AND ends
 * 8-aligned. Records after it assume an aligned start (a static closure at an odd address tags as 5, "Not callable").
 */
export function xaBeX64EmitRawStrData(lbl: unknown, payload: unknown, cm: unknown): unknown {
  const n = al_len(payload);
  const __th_1 = cm;
  const __th_2 = xaCmodEmitData([50n], __th_1);
  const __th_3 = xaCmodEmitData([0n, lbl], __th_2);
  const __th_4 = xaCmodEmitData([48n, payload], __th_3);
  return xaCmodEmitData([49n, al_wrap((xaBeX64AlignUp(al_wrap((n + 1n)), 8n) - n))], __th_4);
}

/**
 * Self-test helper: a (data "rs" "raw" s) operand of every length n..0, materialized by xa-be-x64-load-const-reg and laid
 * out from an odd offset, must get an 8-aligned label and >= 1 NUL, and end 8-aligned.
 */
export function xaBeX64RawStrAlignOkP(n: unknown): unknown {
  if ((n < 0n)) {
    return true;
  } else {
    const dm = mapPut(new Map(), "rs", ["raw", al_sub("0123456789abcdefghijklmnopqrstuvwxyz", 0n, n)]);
    const st = xaBeX64LoadConstReg([sym("imm-data"), "rs"], 0n, null, dm, [null, null, xaCmodNew()]);
    const items = reverse(xaCmodXcmdata(nth(2n, st)));
    const p1 = xaPass1Loop(items, 3n, 0n, null);
    const li = nth(1n, items);
    if (((head(li) === 0n) &&
      (xaLookupLabel(nth(1n, li), tail(p1)) === 8n) &&
      (head(p1) === al_wrap((8n + xaBeX64AlignUp(al_wrap((n + 1n)), 8n)))))) {
      return xaBeX64RawStrAlignOkP(al_wrap((n - 1n)));
    } else {
      return null;
    }
  }
}

/**
 * Self-test helper: an xa-rt-data-bclo static closure record laid out from an odd offset must self-align to 8 (its
 * tagged value is address + 4) and span exactly 40 bytes.
 */
export function xaBeX64BcloAlignOkP(): unknown {
  const p1 = xaPass1Loop(reverse(xaRtDataBclo("c", "f", 1n, null)), 3n, 0n, null);
  return (al_bool((xaLookupLabel("c", tail(p1)) === 8n)) && al_bool((head(p1) === 48n)));
}

/** Pack a list of byte values little-endian into 64-bit data words in the module data section. */
export function xaBeX64EmitByteListData(xs: unknown, cm: unknown): unknown {
  if ((xs === null)) {
    return cm;
  } else {
    const b0 = (head(xs) & 255n);
    const r1 = tail(xs);
    const b1 = (pairp(r1) ? (head(r1) & 255n) : 0n);
    const r2 = (pairp(r1) ? tail(r1) : null);
    const b2 = (pairp(r2) ? (head(r2) & 255n) : 0n);
    const r3 = (pairp(r2) ? tail(r2) : null);
    const b3 = (pairp(r3) ? (head(r3) & 255n) : 0n);
    const r4 = (pairp(r3) ? tail(r3) : null);
    const b4 = (pairp(r4) ? (head(r4) & 255n) : 0n);
    const r5 = (pairp(r4) ? tail(r4) : null);
    const b5 = (pairp(r5) ? (head(r5) & 255n) : 0n);
    const r6 = (pairp(r5) ? tail(r5) : null);
    const b6 = (pairp(r6) ? (head(r6) & 255n) : 0n);
    const r7 = (pairp(r6) ? tail(r6) : null);
    const b7 = (pairp(r7) ? (head(r7) & 255n) : 0n);
    const rest = (pairp(r7) ? tail(r7) : null);
    const lo32 = (b0 + ((b1 * 256n) + ((b2 * 65536n) + (b3 * 16777216n))));
    const hi32 = (b4 + ((b5 * 256n) + ((b6 * 65536n) + (b7 * 16777216n))));
    const qw = xaBeX64U64ToI64((lo32 + (hi32 * 4294967296n)));
    return xaBeX64EmitByteListData(rest, xaCmodEmitData([46n, qw], cm));
  }
}

/** Emit a sequence of 64-bit integer words into the module data section. */
export function xaBeX64EmitI64ListData(xs: unknown, cm: unknown): unknown {
  if ((xs === null)) {
    return cm;
  } else {
    return xaBeX64EmitI64ListData(tail(xs), xaCmodEmitData([46n, head(xs)], cm));
  }
}

/** Pack pairs of 32-bit integers little-endian into 64-bit words in the module data section. */
export function xaBeX64EmitI32ListData(xs: unknown, cm: unknown): unknown {
  if ((xs === null)) {
    return cm;
  } else {
    const w0 = al_mod((head(xs) + 4294967296n), 4294967296n);
    const w1 = (pairp(tail(xs)) ? al_mod((head(tail(xs)) + 4294967296n), 4294967296n) : 0n);
    const rest = (pairp(tail(xs)) ? tail(tail(xs)) : null);
    const qw = xaBeX64U64ToI64((w0 + (w1 * 4294967296n)));
    return xaBeX64EmitI32ListData(rest, xaCmodEmitData([46n, qw], cm));
  }
}

/** Tail-recursively convert a vector slice to a list. */
export function xaBeX64VecToListLoop<A>(v: readonly A[], i: bigint, n: bigint, acc: readonly A[]): readonly A[] {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaBeX64VecToListLoop(v, al_wrap((i + 1n)), n, cons(al_vec_ref(v, i), acc));
  }
}

/** Normalize a compile-time vector or list datum into a plain list for static data emission. */
export function xaBeX64VecToList(v: unknown): unknown {
  if (vecp(v)) {
    return xaBeX64VecToListLoop(v, 0n, al_len(v), null);
  } else {
    return v;
  }
}

/** Load constant operand into GPR `reg`, updating `cmod` in `st` */
export function xaBeX64LoadConstReg(op: unknown, reg: unknown, boxIntP: unknown, dataMap: unknown, st: unknown): unknown {
  const tag = xaAirVOpTag(op);
  const a1 = xaAirVOpArg1(op);
  if (al_eq(tag, sym("imm-nil"))) {
    return xaBeX64Emit([4n, reg, 7n], st);
  } else if (al_eq(tag, sym("imm-t"))) {
    return xaBeX64Emit([16n, reg, "rt_val_t"], st);
  } else if (al_eq(tag, sym("imm-i"))) {
    if (al_truthy(boxIntP)) {
      if (al_truthy(xaBeX64FixnumFits(a1))) {
        return xaBeX64Emit([4n, reg, (a1 * 8n)], st);
      } else {
        const pair = xaCmodInternBig(numberToString(a1), nth(2n, st));
        const lbl = xaObjSym("xbig_", head(pair), tail(pair));
        const st1 = [nth(0n, st), nth(1n, st), tail(pair)];
        return xaBeX64Emit([16n, reg, lbl], st1);
      }
    } else {
      return xaBeX64Emit([4n, reg, a1], st);
    }
  } else if (al_eq(tag, sym("imm-sym"))) {
    const low = stringDowncase(a1);
    if (al_equal(low, "t")) {
      return xaBeX64Emit([16n, reg, "rt_val_t"], st);
    } else {
      const pair = xaCmodInternSym(low, nth(2n, st));
      const lbl = xaObjSym("xsym_", head(pair), tail(pair));
      const st1 = [nth(0n, st), nth(1n, st), tail(pair)];
      return xaBeX64Emit([16n, reg, lbl], st1);
    }
  } else if (al_eq(tag, sym("imm-str"))) {
    if ((al_len(a1) === 0n)) {
      return xaBeX64Emit([16n, reg, "rt_val_empty_str"], st);
    } else {
      const pair = xaCmodInternStr(a1, nth(2n, st));
      const lbl = xaObjSym("xstr_", head(pair), tail(pair));
      const st1 = [nth(0n, st), nth(1n, st), tail(pair)];
      const __th_1 = st1;
      const __th_2 = xaBeX64Emit([15n, reg, lbl], __th_1);
      return xaBeX64Emit([11n, reg, 2n], __th_2);
    }
  } else if (al_eq(tag, sym("imm-f"))) {
    const spbits = xaBeX64FloatSpecialBits(a1);
    if ((!(spbits === null))) {
      if (al_truthy(boxIntP)) {
        return xaBeX64EmitStaticF64Box(spbits, reg, st);
      } else {
        return xaBeX64Emit([4n, reg, spbits], st);
      }
    } else if (al_truthy(xaAirHexImmP(a1))) {
      const hbits = xaBeX64ParseHexI64(a1);
      if (al_truthy(boxIntP)) {
        return xaBeX64EmitStaticF64Box(hbits, reg, st);
      } else {
        return xaBeX64Emit([4n, reg, hbits], st);
      }
    } else {
      const fv = f64(a1);
      const pair = xaCmodAddQuote(fv, nth(2n, st));
      const lbl = xaObjSym("xq_", head(pair), tail(pair));
      const st1 = [nth(0n, st), nth(1n, st), tail(pair)];
      if (al_truthy(boxIntP)) {
        return xaBeX64Emit([16n, reg, lbl], st1);
      } else {
        const __th_1 = st1;
        const __th_2 = xaBeX64Emit([16n, reg, lbl], __th_1);
        return xaBeX64Emit([2n, reg, reg, 3n], __th_2);
      }
    }
  } else if (al_eq(tag, sym("imm-data"))) {
    const entry = ((dataMap === null) ? null : (dataMap.get(a1) ?? null));
    if ((entry === null)) {
      return xaBeX64Emit([4n, reg, 7n], st);
    } else {
      const kind = nth(0n, entry);
      const payload = nth(1n, entry);
      if (al_equal(kind, "string")) {
        return xaBeX64LoadConstReg([sym("imm-str"), payload], reg, boxIntP, dataMap, st);
      } else if (al_equal(kind, "bytes")) {
        if (stringp(payload)) {
          return xaBeX64LoadConstReg([sym("imm-str"), payload], reg, boxIntP, dataMap, st);
        } else {
          const lp = xaBeX64NewDataLbl("xbx_db_", st);
          const lbl = head(lp);
          const st1 = tail(lp);
          const bs = xaBeX64VecToList(payload);
          const n = xaListLen(bs);
          const aligned = xaBeX64AlignUp((17n + n), 8n);
          const hdr = (16n + (aligned * 256n));
          const cm0 = (() => {
            const __th_1 = nth(2n, st1);
            const __th_2 = xaCmodEmitData([50n], __th_1);
            const __th_3 = xaCmodEmitData([0n, lbl], __th_2);
            const __th_4 = xaCmodEmitData([46n, hdr], __th_3);
            const __th_5 = xaCmodEmitData([46n, n], __th_4);
            return xaBeX64EmitByteListData(bs, __th_5);
          })();
          const cm1 = ((al_mod(n, 8n) === 0n) ? xaCmodEmitData([46n, 0n], cm0) : cm0);
          const __th_1 = [nth(0n, st1), nth(1n, st1), cm1];
          const __th_2 = xaBeX64Emit([15n, reg, lbl], __th_1);
          return xaBeX64Emit([11n, reg, 2n], __th_2);
        }
      } else if (al_equal(kind, "raw")) {
        if (numberp(payload)) {
          return xaBeX64Emit([4n, reg, payload], st);
        } else if (stringp(payload)) {
          const lp = xaBeX64NewDataLbl("xbx_dr_", st);
          const lbl = head(lp);
          const st1 = tail(lp);
          const cm1 = xaBeX64EmitRawStrData(lbl, payload, nth(2n, st1));
          return xaBeX64Emit([15n, reg, lbl], [nth(0n, st1), nth(1n, st1), cm1]);
        } else if ((pairp(payload) || vecp(payload))) {
          const lp = xaBeX64NewDataLbl("xbx_dr_", st);
          const lbl = head(lp);
          const st1 = tail(lp);
          const bs = xaBeX64VecToList(payload);
          const cm1 = xaBeX64EmitByteListData(bs, xaCmodEmitData([0n, lbl], xaCmodEmitData([50n], nth(2n, st1))));
          return xaBeX64Emit([15n, reg, lbl], [nth(0n, st1), nth(1n, st1), cm1]);
        } else {
          return xaBeX64Emit([4n, reg, 0n], st);
        }
      } else if (al_equal(kind, "symbol")) {
        return xaBeX64LoadConstReg([sym("imm-sym"), al_str(payload)], reg, boxIntP, dataMap, st);
      } else if (al_equal(kind, "bigint")) {
        const dec = (stringp(payload) ? payload : numberToString(payload));
        const pair = xaCmodInternBig(dec, nth(2n, st));
        const lbl = xaObjSym("xbig_", head(pair), tail(pair));
        const st1 = [nth(0n, st), nth(1n, st), tail(pair)];
        return xaBeX64Emit([16n, reg, lbl], st1);
      } else if (al_equal(kind, "f64")) {
        const s = (f64p(payload) ? f64ToStr(payload) : al_str(payload));
        if ((f64p(payload) && (xaBeX64FloatSpecialBits(s) === null))) {
          const pair = xaBeX64DataQuote(kind, a1, payload, nth(2n, st));
          const lbl = xaObjSym("xq_", head(pair), tail(pair));
          const st1 = [nth(0n, st), nth(1n, st), tail(pair)];
          if (al_truthy(boxIntP)) {
            return xaBeX64Emit([16n, reg, lbl], st1);
          } else {
            const __th_1 = st1;
            const __th_2 = xaBeX64Emit([16n, reg, lbl], __th_1);
            return xaBeX64Emit([2n, reg, reg, 3n], __th_2);
          }
        } else {
          return xaBeX64LoadConstReg([sym("imm-f"), s], reg, boxIntP, dataMap, st);
        }
      } else if ((al_equal(kind, "u8-vec") || al_equal(kind, "i32-vec") || al_equal(kind, "i64-vec"))) {
        const lp = xaBeX64NewDataLbl("xbx_dtv_", st);
        const lbl = head(lp);
        const st1 = tail(lp);
        const xs = ((payload === null) ? null : xaBeX64VecToList(payload));
        const n = xaListLen(xs);
        const knum = (al_equal(kind, "u8-vec") ? 248n : (al_equal(kind, "i32-vec") ? 184n : 136n));
        const eb = (al_equal(kind, "u8-vec") ? 1n : (al_equal(kind, "i32-vec") ? 4n : 8n));
        const aligned = xaBeX64AlignUp((16n + (n * eb)), 8n);
        const hdr = (knum + (aligned * 256n));
        const cm1 = (() => {
          const __th_1 = nth(2n, st1);
          const __th_2 = xaCmodEmitData([50n], __th_1);
          const __th_3 = xaCmodEmitData([0n, lbl], __th_2);
          const __th_4 = xaCmodEmitData([46n, hdr], __th_3);
          return xaCmodEmitData([46n, n], __th_4);
        })();
        const __th_1 = (al_equal(kind, "u8-vec") ? xaBeX64EmitByteListData(xs, cm1) : (al_equal(kind, "i32-vec") ? xaBeX64EmitI32ListData(xs, cm1) : xaBeX64EmitI64ListData(xs, cm1)));
        const __th_2 = [nth(0n, st1), nth(1n, st1), __th_1];
        const __th_3 = xaBeX64Emit([15n, reg, lbl], __th_2);
        return xaBeX64Emit([11n, reg, 5n], __th_3);
      } else if ((al_equal(kind, "pair") || al_equal(kind, "vec") || al_equal(kind, "map"))) {
        const cm = nth(2n, st);
        const pair = xaBeX64DataQuote(kind, a1, payload, cm);
        const lbl = xaObjSym("xq_", head(pair), tail(pair));
        const st1 = [nth(0n, st), nth(1n, st), tail(pair)];
        return xaBeX64Emit([16n, reg, lbl], st1);
      } else {
        return xaBeX64Emit([4n, reg, 7n], st);
      }
    }
  } else {
    return xaBeX64Emit([4n, reg, 7n], st);
  }
}

/**
 * Look up an AIR vreg's pre-resolved concrete x86-64 operand in O(1) (frame slot 25: the vreg-id-indexed vector of
 * `xa-be-x64-build-xloc-vec`, or a `vname -> xloc` map), falling back to exact error diagnostics on a miss.
 */
export function xaBeX64VregLoc(vname: unknown, locMap: unknown, vmap: unknown, fr: unknown): unknown {
  const xm = al_at(fr, 25n);
  if (vecp(xm)) {
    const vid = xaAirRaVmapGet(vmap, vname);
    const xloc = ((numberp(vid) && (vid >= 0n) && (vid < al_len(xm))) ? al_vec_ref(xm, vid) : null);
    if ((xloc === null)) {
      return xaBeX64VregLocSlow(vname, vid, locMap, fr);
    } else {
      return xloc;
    }
  } else {
    const xloc = (xm.get(vname) ?? null);
    if ((xloc === null)) {
      return xaBeX64VregLocSlow(vname, xaAirRaVmapGet(vmap, vname), locMap, fr);
    } else {
      return xloc;
    }
  }
}

/** Checked resolution of a vreg (`vid`: its id, nil when unknown) with no pre-resolved operand. */
export function xaBeX64VregLocSlow(vname: unknown, vid: unknown, locMap: unknown, fr: unknown): unknown {
  if ((vid === null)) {
    throw new Error(("Unknown AIR vreg: " + vname));
  } else {
    const loc = (locMap.get(vid) ?? null);
    if ((loc === null)) {
      throw new Error(("Unallocated AIR vreg: " + vname));
    } else if (stringp(loc)) {
      const gid = xaBeX64GprId(loc);
      if ((gid >= 0n)) {
        return cons(sym("gpr"), gid);
      } else {
        const xid = xaBeX64XmmId(loc);
        if ((xid >= 0n)) {
          return cons(sym("xmm"), xid);
        } else {
          throw new Error(("Unknown x64 register: " + loc));
        }
      }
    } else {
      const rep = xaAirRaVrepGet(xaBeX64FrVrepM(fr), vid);
      const simdP = (al_bool((!(rep === null))) && al_equal(rep, "simd"));
      return xaBeX64ResolveLocTyped(loc, simdP, fr);
    }
  }
}

/** Load either a vreg or a constant AIR operand into a target GPR. */
export function xaBeX64LoadOpGpr(op: unknown, reg: unknown, locMap: unknown, vmap: unknown, fr: unknown, boxIntP: unknown, dataMap: unknown, st: unknown): unknown {
  if (al_eq(xaAirVOpTag(op), sym("var"))) {
    return xaBeX64LoadGpr(xaBeX64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr), reg, st);
  } else {
    return xaBeX64LoadConstReg(op, reg, boxIntP, dataMap, st);
  }
}

/** Load a vreg or constant AIR operand into an XMM register (routing immediates via r11 + movq). */
export function xaBeX64LoadOpXmm(op: unknown, xreg: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const tag = xaAirVOpTag(op);
  if (al_eq(tag, sym("var"))) {
    return xaBeX64LoadXmm(xaBeX64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr), xreg, fr, st);
  } else {
    const __th_1 = st;
    const __th_2 = xaBeX64LoadConstReg(op, 11n, null, dataMap, __th_1);
    return xaBeX64Emit([79n, xreg, 11n], __th_2);
  }
}

/** Extract a sign-extended imm32 value for direct mov qword [mem], imm32 stores, or nil if unencodable. */
export function xaBeX64ConstI32IfOk(op: unknown, boxIntP: unknown, dataMap: unknown): unknown {
  const tag = xaAirVOpTag(op);
  const a1 = xaAirVOpArg1(op);
  if (al_eq(tag, sym("imm-nil"))) {
    return 7n;
  } else if (al_eq(tag, sym("imm-i"))) {
    if (al_truthy(boxIntP)) {
      if (al_truthy(xaBeX64FixnumFits(a1))) {
        const v = (a1 * 8n);
        if (al_truthy(xaBeX64I32Fits(v))) {
          return v;
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else if (al_truthy(xaBeX64I32Fits(a1))) {
      return a1;
    } else {
      return null;
    }
  } else if (al_eq(tag, sym("imm-data"))) {
    const entry = ((dataMap === null) ? null : (dataMap.get(a1) ?? null));
    if (((!(entry === null)) &&
      al_equal(nth(0n, entry), "raw") &&
      numberp(nth(1n, entry)) &&
      al_truthy(xaBeX64I32Fits(nth(1n, entry))))) {
      return nth(1n, entry);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Materialize a constant AIR operand directly into a GPR or memory slot (using mov-mi64 when imm32 fits). */
export function xaBeX64StoreConstXloc(dstXloc: unknown, op: unknown, boxIntP: unknown, dataMap: unknown, st: unknown): unknown {
  if (al_eq(head(dstXloc), sym("gpr"))) {
    return xaBeX64LoadConstReg(op, tail(dstXloc), boxIntP, dataMap, st);
  } else {
    const imm32 = (al_eq(head(dstXloc), sym("mem")) ? xaBeX64ConstI32IfOk(op, boxIntP, dataMap) : null);
    if ((!(imm32 === null))) {
      return xaBeX64Emit([142n, 5n, tail(dstXloc), imm32], st);
    } else {
      const __th_1 = st;
      const __th_2 = xaBeX64LoadConstReg(op, 11n, boxIntP, dataMap, __th_1);
      return xaBeX64StoreGpr(dstXloc, 11n, __th_2);
    }
  }
}

/** Move any AIR operand (vreg or constant) into any resolved destination (GPR, XMM, or memory). */
export function xaBeX64MoveOpToXloc(dstXloc: unknown, op: unknown, locMap: unknown, vmap: unknown, fr: unknown, boxIntP: unknown, dataMap: unknown, st: unknown): unknown {
  if (al_eq(xaAirVOpTag(op), sym("var"))) {
    const sloc = xaBeX64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr);
    return xaBeX64MovXloc(dstXloc, sloc, fr, st);
  } else if (al_eq(head(dstXloc), sym("xmm"))) {
    return xaBeX64LoadOpXmm(op, tail(dstXloc), locMap, vmap, fr, dataMap, st);
  } else {
    return xaBeX64StoreConstXloc(dstXloc, op, boxIntP, dataMap, st);
  }
}

/**
 * Decode low-level MIR constraints once: low 3 bits are the fixed-use family,
 * 8 prefers tying the result to input zero, and 16/32 fix result zero to rax/rdx.
 */
// local
function xaBeX64MirLConstraints(op: unknown, c2: unknown): unknown {
  switch (c2) {
    case 97n:
    {
      if ((al_equal(op, "l.add") ||
        al_equal(op, "l.and") ||
        al_equal(op, "l.add.ovf") ||
        al_equal(op, "l.add.c"))) {
        return 8n;
      } else {
        return 0n;
      }
    }
    case 115n:
    {
      if (al_equal(op, "l.sdiv")) {
        return 17n;
      } else if (al_equal(op, "l.srem")) {
        return 33n;
      } else if (al_equal(op, "l.sys")) {
        return 21n;
      } else if ((al_equal(op, "l.shl") || al_equal(op, "l.shr") || al_equal(op, "l.sar"))) {
        return 10n;
      } else if ((al_equal(op, "l.sub") || al_equal(op, "l.sub.ovf") || al_equal(op, "l.sub.c"))) {
        return 8n;
      } else {
        return 0n;
      }
    }
    case 117n:
    {
      if (al_equal(op, "l.udiv")) {
        return 17n;
      } else if ((al_equal(op, "l.urem") || al_equal(op, "l.umulh"))) {
        return 33n;
      } else {
        return 0n;
      }
    }
    case 109n:
    {
      if (al_equal(op, "l.mulh")) {
        return 33n;
      } else if (al_equal(op, "l.memcpy")) {
        return 4n;
      } else {
        return 0n;
      }
    }
    case 99n:
    {
      if (al_equal(op, "l.cas")) {
        return 19n;
      } else if (al_equal(op, "l.cycles")) {
        return 16n;
      } else {
        return 0n;
      }
    }
    case 111n:
    {
      if (al_equal(op, "l.or")) {
        return 8n;
      } else {
        return 0n;
      }
    }
    case 120n:
    {
      if (al_equal(op, "l.xor")) {
        return 8n;
      } else {
        return 0n;
      }
    }
    case 102n:
    {
      if ((al_equal(op, "l.fadd") ||
        al_equal(op, "l.fsub") ||
        al_equal(op, "l.fmul") ||
        al_equal(op, "l.fdiv") ||
        al_equal(op, "l.fmin") ||
        al_equal(op, "l.fmax"))) {
        return 8n;
      } else {
        return 0n;
      }
    }
    case 112n:
    {
      if (al_equal(op, "l.ptr.add")) {
        return 8n;
      } else {
        return 0n;
      }
    }
    default:
    {
      return 0n;
    }
  }
}

/**
 * Cache the ABI register lists and GPR count for a fixed call or return's operand walk, plus the layout `lay` (call
 * or function layout, nil for today's convention) at element 6 and `ret-p` (read FP results, not arguments) at 7.
 */
// local
function xaBeX64MirCallUseCfg(target: unknown, retP: unknown, lay: unknown): unknown {
  const regs = (al_truthy(retP) ? xaAirRaTgtRets(target) : xaAirRaTgtArgs(target));
  return [0n, regs, xaAirRaTgtFp(target), true, 2n, xaListLen(regs), lay, retP];
}

/**
 * Fast path when an instruction has NO fixed-register operand constraints (90%+ of MIR instructions).
 * When `has-fp-p` is nil, skips `vrep-m` lookup and 3 string comparisons per operand.
 */
export function xaBeX64MirAddUsesNofixedInt(rawArgs: unknown, vmap: unknown, acc: unknown): unknown {
  if ((rawArgs === null)) {
    return reverse(acc);
  } else {
    const a = head(rawArgs);
    if ((!(al_eq(xaAirVOpTag(a), sym("var"))))) {
      return xaBeX64MirAddUsesNofixedInt(tail(rawArgs), vmap, acc);
    } else {
      const vid = xaAirRaVmapGet(vmap, xaAirVOpArg1(a));
      if ((vid === null)) {
        return xaBeX64MirAddUsesNofixedInt(tail(rawArgs), vmap, acc);
      } else {
        return xaBeX64MirAddUsesNofixedInt(tail(rawArgs), vmap, cons(xaAirRaMkUse(vid, sym("any")), acc));
      }
    }
  }
}

/** Fast path when an instruction has NO fixed-register operand constraints in a function with FP/SIMD vregs. */
export function xaBeX64MirAddUsesNofixed(rawArgs: unknown, vmap: unknown, vrepM: unknown, acc: unknown): unknown {
  if ((rawArgs === null)) {
    return reverse(acc);
  } else {
    const a = head(rawArgs);
    if ((!(al_eq(xaAirVOpTag(a), sym("var"))))) {
      return xaBeX64MirAddUsesNofixed(tail(rawArgs), vmap, vrepM, acc);
    } else {
      const vid = xaAirRaVmapGet(vmap, xaAirVOpArg1(a));
      if ((vid === null)) {
        return xaBeX64MirAddUsesNofixed(tail(rawArgs), vmap, vrepM, acc);
      } else {
        const rep0 = xaAirRaVrepGet(vrepM, vid);
        const con = (
          ((!(rep0 === null)) &&
            (al_equal(rep0, "f64") || al_equal(rep0, "f32") || al_equal(rep0, "simd")))
            ? sym("fp")
            : sym("any")
        );
        return xaBeX64MirAddUsesNofixed(tail(rawArgs), vmap, vrepM, cons(xaAirRaMkUse(vid, con), acc));
      }
    }
  }
}

/** Detect whether any vreg in the function has FP or SIMD representation so integer-only functions skip vrep-m lookups. */
export function xaBeX64VregsHasFpP(vregs: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const rep = xaAirRaVregRep(al_vec_ref(vregs, i));
    if ((al_equal(rep, "f64") || al_equal(rep, "f32") || al_equal(rep, "simd"))) {
      return true;
    } else {
      return xaBeX64VregsHasFpP(vregs, al_wrap((i + 1n)), n);
    }
  }
}

/**
 * Translate AIR operand uses into MIR RA use constraints (SysV call/ret regs, rax for div/mulh/cas,
 * rcx for shifts, rdi/rsi/rdx for memcpy, Linux syscall regs), relaxing duplicate fixed uses of one vreg.
 */
export function xaBeX64MirAddUsesRaw(rawArgs: unknown, rawIdx: unknown, vmap: unknown, vrepM: unknown, ucfg: unknown, gidx: unknown, fidx: unknown, fixedSeen: unknown, acc: unknown): unknown {
  if ((rawArgs === null)) {
    return reverse(acc);
  } else {
    const a = head(rawArgs);
    if ((!(al_eq(xaAirVOpTag(a), sym("var"))))) {
      return xaBeX64MirAddUsesRaw(tail(rawArgs), al_wrap((rawIdx + 1n)), vmap, vrepM, ucfg, gidx, fidx, fixedSeen, acc);
    } else {
      const vid = xaAirRaVmapGet(vmap, xaAirVOpArg1(a));
      if ((vid === null)) {
        return xaBeX64MirAddUsesRaw(tail(rawArgs), al_wrap((rawIdx + 1n)), vmap, vrepM, ucfg, gidx, fidx, fixedSeen, acc);
      } else {
        const rep0 = ((vrepM === null) ? null : xaAirRaVrepGet(vrepM, vid));
        const fpOrSimd = (
          al_bool((!(rep0 === null))) &&
          (al_equal(rep0, "f64") || (al_equal(rep0, "f32") || al_equal(rep0, "simd")))
        );
        const ukind = nth(0n, ucfg);
        const targs = nth(1n, ucfg);
        const tfp = nth(2n, ucfg);
        const fixedCallP = nth(3n, ucfg);
        const casOldIdx = nth(4n, ucfg);
        const nTargs = nth(5n, ucfg);
        const conRaw = (al_truthy(fixedCallP) ? (al_truthy(fpOrSimd) ? (
          al_truthy((
            al_truthy(nth(7n, ucfg))
              ? xaAirIntFpRetRegP(nth(6n, ucfg), fidx)
              : xaAirIntFpArgRegP(nth(6n, ucfg), fidx)
          ))
            ? [sym("fixed"), nth(fidx, tfp)]
            : sym("fp")
        ) : ((gidx < nTargs) ? [sym("fixed"), nth(gidx, targs)] : sym("any"))) : (((ukind === 1n) && (rawIdx === 0n)) ? [sym("fixed"), "rax"] : (((ukind === 2n) && (rawIdx === 1n)) ? [sym("fixed"), "rcx"] : (((ukind === 3n) && (rawIdx === casOldIdx)) ? [sym("fixed"), "rax"] : (((ukind === 4n) && (rawIdx === 0n)) ? [sym("fixed"), "rdi"] : (((ukind === 4n) && (rawIdx === 1n)) ? [sym("fixed"), "rsi"] : (((ukind === 4n) && (rawIdx === 2n)) ? [sym("fixed"), "rdx"] : (((ukind === 5n) && (rawIdx < 7n)) ? [sym("fixed"), nth(rawIdx, ["rax", "rdi", "rsi", "rdx", "r10", "r8", "r9"])] : (al_truthy(fpOrSimd) ? sym("fp") : sym("any"))))))))));
        const isFixed = (pairp(conRaw) && al_eq(head(conRaw), sym("fixed")));
        const dupFixed = (al_truthy(isFixed) ? (al_bool((!(fixedSeen === null))) && al_bool(fixedSeen.has(vid))) : null);
        const con = (al_truthy(dupFixed) ? (al_truthy(fpOrSimd) ? sym("fp") : sym("any")) : conRaw);
        const fseen1 = (
          (al_truthy(isFixed) && (!al_truthy(dupFixed)))
            ? mapPut(((fixedSeen === null) ? new Map() : fixedSeen), vid, true)
            : fixedSeen
        );
        const gidx1 = ((al_truthy(fixedCallP) && (!al_truthy(fpOrSimd))) ? al_wrap((gidx + 1n)) : gidx);
        const fidx1 = ((al_truthy(fixedCallP) && al_truthy(fpOrSimd)) ? al_wrap((fidx + 1n)) : fidx);
        return xaBeX64MirAddUsesRaw(tail(rawArgs), al_wrap((rawIdx + 1n)), vmap, vrepM, ucfg, gidx1, fidx1, fseen1, cons(xaAirRaMkUse(vid, con), acc));
      }
    }
  }
}

/**
 * Use index the destination of a SIMD op prefers to share (RA `tied` hint), or nil: `v.fma` accumulates into its
 * addend (vfmadd231 dst = a*b + dst), 128-bit `v.add`/`v.mul`/`v.div`/`v.cmpeq` are 2-address SSE (dst op= src),
 * and a `v.extract`/`v.widen`/`v.sqrt` reusing its dying source register needs no copy.
 */
export function xaBeX64MirVTieIdx(opstr: unknown, rawArgs: unknown, dsts: unknown): unknown {
  if (al_equal(opstr, "v.fma")) {
    if (((xaListLen(rawArgs) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, rawArgs)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, rawArgs)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, rawArgs)), sym("var")))) {
      return 2n;
    } else {
      return null;
    }
  } else if ((al_equal(opstr, "v.add") ||
    al_equal(opstr, "v.sub") ||
    al_equal(opstr, "v.mul") ||
    al_equal(opstr, "v.min") ||
    al_equal(opstr, "v.max") ||
    al_equal(opstr, "v.cmpeq") ||
    al_equal(opstr, "v.cmpgt") ||
    al_equal(opstr, "v.or") ||
    al_equal(opstr, "v.and") ||
    al_equal(opstr, "v.xor") ||
    al_equal(opstr, "v.div"))) {
    if ((pairp(rawArgs) &&
      al_eq(xaAirVOpTag(head(rawArgs)), sym("var")) &&
      pairp(dsts) &&
      (xaAirTypeBytes(xaAirVDstType(head(dsts))) <= 16n))) {
      return 0n;
    } else {
      return null;
    }
  } else if ((al_equal(opstr, "v.extract") ||
    al_equal(opstr, "v.widen") ||
    al_equal(opstr, "v.sqrt") ||
    al_equal(opstr, "v.pack") ||
    al_equal(opstr, "v.packh"))) {
    const src = (
      (pairp(rawArgs) && al_eq(xaAirVOpTag(head(rawArgs)), sym("imm-type")))
        ? tail(rawArgs)
        : rawArgs
    );
    if ((pairp(src) && al_eq(xaAirVOpTag(head(src)), sym("var")))) {
      return 0n;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Fast-path def list builder for integer/val-only functions (no FP/SIMD vregs, skips vrep-m lookups). */
export function xaBeX64MirBuildDefsInt(dvids: unknown, idx: unknown, fixed0: unknown, trets: unknown, nTrets: unknown, callOrRet: unknown, tied0Ok: unknown, gidx: unknown, acc: unknown): unknown {
  if ((dvids === null)) {
    return reverse(acc);
  } else {
    const vid = head(dvids);
    const con = (((idx === 0n) && (!(fixed0 === null))) ? [sym("fixed"), fixed0] : (((idx === 0n) && al_truthy(tied0Ok)) ? [sym("tied"), (numberp(tied0Ok) ? tied0Ok : 0n)] : (al_truthy(callOrRet) ? ((gidx < nTrets) ? [sym("fixed"), nth(gidx, trets)] : sym("any")) : sym("any"))));
    const gidx1 = (al_truthy(callOrRet) ? al_wrap((gidx + 1n)) : gidx);
    return xaBeX64MirBuildDefsInt(tail(dvids), al_wrap((idx + 1n)), fixed0, trets, nTrets, callOrRet, tied0Ok, gidx1, cons(xaAirRaMkDef(vid, con), acc));
  }
}

/** Attach x86-64 RA definition constraints across both GPR and FP/SIMD vregs. */
export function xaBeX64MirBuildDefsLoop(dvids: unknown, idx: unknown, vrepM: unknown, fixed0: unknown, trets: unknown, nTrets: unknown, tfp: unknown, callOrRet: unknown, tied0Ok: unknown, gidx: unknown, fidx: unknown, acc: unknown, lay: unknown): unknown {
  if ((vrepM === null)) {
    return xaBeX64MirBuildDefsInt(dvids, idx, fixed0, trets, nTrets, callOrRet, tied0Ok, gidx, acc);
  } else if ((dvids === null)) {
    return reverse(acc);
  } else {
    const vid = head(dvids);
    const rep0 = xaAirRaVrepGet(vrepM, vid);
    const fpOrSimd = (
      al_bool((!(rep0 === null))) &&
      (al_equal(rep0, "f64") || (al_equal(rep0, "f32") || al_equal(rep0, "simd")))
    );
    const con = (((idx === 0n) && (!(fixed0 === null))) ? [sym("fixed"), fixed0] : (((idx === 0n) && al_truthy(tied0Ok)) ? [sym("tied"), (numberp(tied0Ok) ? tied0Ok : 0n)] : (al_truthy(callOrRet) ? (al_truthy(fpOrSimd) ? (al_truthy(xaAirIntFpRetRegP(lay, fidx)) ? [sym("fixed"), nth(fidx, tfp)] : sym("fp")) : ((gidx < nTrets) ? [sym("fixed"), nth(gidx, trets)] : sym("any"))) : (al_truthy(fpOrSimd) ? sym("fp") : sym("any")))));
    const gidx1 = ((al_truthy(callOrRet) && (!al_truthy(fpOrSimd))) ? al_wrap((gidx + 1n)) : gidx);
    const fidx1 = ((al_truthy(callOrRet) && al_truthy(fpOrSimd)) ? al_wrap((fidx + 1n)) : fidx);
    return xaBeX64MirBuildDefsLoop(tail(dvids), al_wrap((idx + 1n)), vrepM, fixed0, trets, nTrets, tfp, callOrRet, tied0Ok, gidx1, fidx1, cons(xaAirRaMkDef(vid, con), acc), lay);
  }
}

/**
 * Attach result ABI constraints for calls (from the result half of the call's layout `lay`, nil for today's
 * convention), or default constraints for other non-l instructions.
 */
// local
function xaBeX64MirBuildCallDefs(dvids: unknown, vrepM: unknown, target: unknown, callP: unknown, lay: unknown): unknown {
  const trets = (al_truthy(callP) ? xaAirRaTgtRets(target) : null);
  return xaBeX64MirBuildDefsLoop(dvids, 0n, vrepM, null, trets, xaListLen(trets), (al_truthy(callP) ? xaAirRaTgtFp(target) : null), callP, null, 0n, 0n, null, lay);
}

/**
 * Lower one AIR instruction to an RA MIR instruction with exact safepoint/call/arena/catch
 * flags, hardware clobber sets, and fixed/tied operand constraints.
 */
export function xaBeX64MirInst(ins: unknown, vmap: unknown, vrepM: unknown, target: unknown, allCallerClobs: unknown): unknown {
  const op0 = xaAirInstOp(ins);
  const opstr = (stringp(op0) ? op0 : al_str(op0));
  const c0 = ((al_len(opstr) > 0n) ? al_at(opstr, 0n) : 0n);
  return xaBeX64MirInstOp(ins, opstr, c0, vmap, vrepM, target, allCallerClobs, null);
}

/** Returns the x86-64 register clobber list for an `l.*` op with decoded constraint mask `con` (shared by MIR lowering and LSR). */
export function xaBeX64MirLClobbersCon(opstr: unknown, c2: bigint, con: bigint, rawArgs: unknown, allCallerClobs: unknown): unknown {
  const ukind = (con & 7n);
  if (((c2 === 97n) && al_equal(opstr, "l.alloc"))) {
    return ["rax", "rcx"];
  } else if ((((c2 === 97n) && al_equal(opstr, "l.alloc.fill")) ||
    ((c2 === 115n) && al_equal(opstr, "l.store.wb")) ||
    ((c2 === 109n) && al_equal(opstr, "l.memset")))) {
    return allCallerClobs;
  } else if (((c2 === 105n) && al_equal(opstr, "l.isa"))) {
    return ["rax", "rcx", "rdx", "flags"];
  } else if (((c2 === 99n) && al_equal(opstr, "l.cpu.has") && (!al_truthy(xaBeX64CpuHasFlagP(rawArgs))))) {
    return ["rax", "rcx", "rdx"];
  } else if (((ukind === 1n) || (con === 16n))) {
    return ["rax", "rdx"];
  } else if (((ukind === 2n) &&
    pairp(tail(rawArgs)) &&
    (!(al_eq(xaAirVOpTag(head(tail(rawArgs))), sym("imm-i")))))) {
    return ["rcx"];
  } else if ((ukind === 3n)) {
    return ["rax"];
  } else if ((ukind === 4n)) {
    return ["rdi", "rsi", "rdx", "rcx"];
  } else if ((ukind === 5n)) {
    return ["rax", "rcx", "r11", "rdi", "rsi", "rdx", "r10", "r8", "r9"];
  } else {
    return null;
  }
}

/** Returns the x86-64 register clobber list for an `l.*` AIR-L instruction (delegates to `xa-be-x64-mir-l-clobbers-con`). */
export function xaBeX64MirLClobbers(opstr: unknown, c2: bigint, rawArgs: unknown, allCallerClobs: unknown): unknown {
  return xaBeX64MirLClobbersCon(opstr, c2, xaBeX64MirLConstraints(opstr, c2), rawArgs, allCallerClobs);
}

/** Lower an instruction using the opcode already decoded by the MIR block walk. */
// local
function xaBeX64MirInstOp(ins: unknown, opstr: unknown, c0: unknown, vmap: unknown, vrepM: unknown, target: unknown, allCallerClobs: unknown, nogcFns: unknown): unknown {
  const rawArgs = xaAirInstArgs(ins);
  const dsts = xaAirInstDsts(ins);
  const defVids = ((dsts === null) ? null : ((tail(dsts) === null) ? (() => {
    const dv = xaAirRaVmapGet(vmap, xaAirVDstName(head(dsts)));
    if ((dv === null)) {
      return null;
    } else {
      return [dv];
    }
  })() : xaAirRaBridgeDstVids(dsts, vmap, null)));
  if ((c0 === 108n)) {
    const c2 = ((al_len(opstr) > 2n) ? al_at(opstr, 2n) : 0n);
    const allocP = (al_bool((c2 === 97n)) && (al_equal(opstr, "l.alloc") || al_equal(opstr, "l.alloc.fill")));
    const coldAllocP = (al_truthy(allocP) ? al_equal(opstr, "l.alloc") : null);
    const flags = (al_truthy(coldAllocP) ? 257n : (al_truthy(allocP) ? 1n : 0n));
    const con = xaBeX64MirLConstraints(opstr, c2);
    const ukind = (con & 7n);
    const clobbers = xaBeX64MirLClobbersCon(opstr, c2, con, rawArgs, allCallerClobs);
    const uses = (
      (ukind === 0n)
        ? (
          (vrepM === null)
            ? xaBeX64MirAddUsesNofixedInt(rawArgs, vmap, null)
            : xaBeX64MirAddUsesNofixed(rawArgs, vmap, vrepM, null)
        )
        : (() => {
          const casOldIdx = (
            ((ukind === 3n) && pairp(rawArgs) && al_eq(xaAirVOpTag(head(rawArgs)), sym("imm-type")))
              ? 3n
              : 2n
          );
          return xaBeX64MirAddUsesRaw(rawArgs, 0n, vmap, vrepM, [ukind, null, null, null, casOldIdx, 0n], 0n, 0n, null, null);
        })()
    );
    const tied0Ok = (((con & 8n) === 8n) ? (pairp(uses) ? xaAirRaBridgeRawArg0VarP(rawArgs) : null) : null);
    const fixed0 = (() => {
      switch ((con & 48n)) {
        case 16n:
        {
          return "rax";
        }
        case 32n:
        {
          return "rdx";
        }
        default:
        {
          return null;
        }
      }
    })();
    const defs = ((defVids === null) ? null : (((c2 === 99n) && al_equal(opstr, "l.clo.self")) ? null : (((vrepM === null) && (tail(defVids) === null)) ? [
      xaAirRaMkDef(
        head(defVids),
        ((!(fixed0 === null)) ? [sym("fixed"), fixed0] : (al_truthy(tied0Ok) ? [sym("tied"), 0n] : sym("any")))
      )
    ] : xaBeX64MirBuildDefsLoop(defVids, 0n, vrepM, fixed0, null, 0n, null, null, tied0Ok, 0n, 0n, null, null))));
    return xaAirRaMkMinst(opstr, uses, defs, clobbers, flags);
  } else if ((c0 === 118n)) {
    const uses = xaBeX64MirAddUsesNofixed(rawArgs, vmap, vrepM, null);
    const tie = ((pairp(uses) && pairp(defVids)) ? xaBeX64MirVTieIdx(opstr, rawArgs, xaAirInstDsts(ins)) : null);
    const defs = (
      (defVids === null)
        ? null
        : xaBeX64MirBuildDefsLoop(defVids, 0n, vrepM, null, null, 0n, null, null, tie, 0n, 0n, null, null)
    );
    return xaAirRaMkMinst(opstr, uses, defs, null, 0n);
  } else {
    const attrs = xaAirInstAttrs(ins);
    const rtCallP = (al_bool((c0 === 99n)) && al_equal(opstr, "call.rt"));
    const extCallP = (al_bool((c0 === 99n)) && al_equal(opstr, "call.ext"));
    const extRawP = (al_bool((c0 === 99n)) && al_equal(opstr, "call.ext.raw"));
    const rtCallee = ((al_truthy(rtCallP) && pairp(rawArgs)) ? xaAirVCalleeName(rawArgs) : null);
    const seedP = (
      al_truthy(rtCallP)
        ? (
          al_equal(rtCallee, "rt_w1d_hash_seed") &&
          (al_bool((xaListLen(rawArgs) === 1n)) && al_bool((xaListLen(defVids) === 1n)))
        )
        : null
    );
    const inNursP = (
      al_truthy(rtCallP)
        ? (
          (al_equal(rtCallee, "rt_w1d_in_nursery") || al_equal(rtCallee, "rt_w1d_vec_writable")) &&
          (al_bool((xaListLen(rawArgs) === 2n)) && al_bool((xaListLen(defVids) === 1n)))
        )
        : null
    );
    const callP = ((al_truthy(inNursP) || al_truthy(seedP)) ? null : ((c0 === 99n) ? (
      al_equal(opstr, "call") ||
      (
        al_equal(opstr, "call.u") ||
        (
          al_equal(opstr, "call.clo") ||
          (al_equal(opstr, "call.rt") || (al_equal(opstr, "call.ext") || al_equal(opstr, "call.ext.raw")))
        )
      )
    ) : al_equal(opstr, "h.mv.call")));
    const cloCallP = (al_equal(opstr, "call.clo") || al_equal(opstr, "h.mv.call"));
    const rtGcP = ((rtCallee === null) ? true : al_bool((!al_truthy(xaBeX64RtNogcP(rtCallee)))));
    const nogcCallP = (
      al_truthy(extRawP)
        ? extRawP
        : al_or(
          (
            al_truthy(rtCallP)
              ? (
                al_truthy((
                  (!al_truthy(rtGcP))
                    ? true
                    : (
                      pairp(attrs)
                        ? (() => {
                          const ngAttr = xaAirVGetAttr(attrs, "nogc");
                          return (
                            al_bool((!(ngAttr === null))) &&
                            (
                              al_bool((!(tail(ngAttr) === null))) &&
                              al_bool(((tail(xaAirVAttrEffMask(attrs, 0n, null)) & 28n) === 0n))
                            )
                          );
                        })()
                        : null
                    )
                ))
                  ? (al_bool((attrs === null)) || al_bool((xaAirVHasAttrP(attrs, "safepoint") === null)))
                  : null
              )
              : null
          ),
          () => (
            al_truthy(nogcFns)
              ? (
                al_truthy(callP)
                  ? (
                    al_truthy(xaAirVCallOpP(opstr))
                      ? (
                        (!(al_truthy(xaAirVHasAttrP(attrs, "safepoint"))))
                          ? (() => {
                            const callee = xaAirVCalleeName(rawArgs);
                            return (al_truthy(callee) ? al_bool(nogcFns.has(callee)) : null);
                          })()
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          )
        )
    );
    const arenaEnterP = (al_bool((c0 === 104n)) && al_equal(opstr, "h.arena.enter"));
    const arenaExitP = (al_bool((c0 === 104n)) && al_equal(opstr, "h.arena.exit"));
    const catchEnterP = (al_bool((c0 === 104n)) && al_equal(opstr, "h.catch.enter"));
    const catchExitP = (al_bool((c0 === 104n)) && al_equal(opstr, "h.catch.exit"));
    const cloNewSpP = (al_bool((c0 === 104n)) && (al_equal(opstr, "h.clo.new") && al_bool((xaListLen(rawArgs) > 1n))));
    const safepointP = al_or(
      (al_truthy(callP) ? al_bool((!al_truthy(nogcCallP))) : null),
      () => (
        al_truthy(arenaExitP)
          ? arenaExitP
          : (
            al_truthy(catchEnterP)
              ? catchEnterP
              : (al_truthy(cloNewSpP) ? cloNewSpP : ((c0 === 104n) ? xaAirRaBridgeIsHGcOpP(opstr) : null))
          )
      )
    );
    const f0 = (al_truthy(safepointP) ? 1n : 0n);
    const f1 = (al_truthy(callP) ? (f0 | 2n) : f0);
    const f4 = (al_truthy(arenaEnterP) ? (f1 | 16n) : f1);
    const f5 = (al_truthy(arenaExitP) ? (f4 | 32n) : f4);
    const f6 = (al_truthy(catchEnterP) ? (f5 | 64n) : f5);
    const flags = (al_truthy(catchExitP) ? (f6 | 128n) : f6);
    const clobbers = (al_truthy(extCallP) ? append(allCallerClobs, xaAirRaTgtRoot(target)) : ((al_truthy(callP) || al_truthy(arenaExitP) || al_truthy(safepointP) || al_truthy(arenaEnterP)) ? allCallerClobs : (al_truthy(inNursP) ? ["r10", "flags"] : null)));
    const varRtP = (al_truthy(rtCallP) ? ((!(rtCallee === null)) ? xaBeX64RtVariadicP(rtCallee) : null) : null);
    const lay = (al_truthy(callP) ? xaAirIntCallLayout(ins, target) : null);
    const fixedCallP = (al_truthy(callP) ? (al_bool((!al_truthy(cloCallP))) && al_bool((!al_truthy(varRtP)))) : null);
    const useArgs = (
      (al_truthy(extCallP) || al_truthy(extRawP))
        ? ((pairp(rawArgs) && pairp(tail(rawArgs))) ? tail(tail(rawArgs)) : null)
        : rawArgs
    );
    const uses = (al_truthy(fixedCallP) ? (() => {
      const ucfg = xaBeX64MirCallUseCfg(target, null, lay);
      return xaBeX64MirAddUsesRaw(useArgs, 0n, vmap, vrepM, ucfg, 0n, 0n, null, null);
    })() : ((vrepM === null) ? xaBeX64MirAddUsesNofixedInt(useArgs, vmap, null) : xaBeX64MirAddUsesNofixed(useArgs, vmap, vrepM, null)));
    const defs = ((defVids === null) ? null : xaBeX64MirBuildCallDefs(defVids, vrepM, target, callP, lay));
    return xaAirRaMkMinst(opstr, uses, defs, clobbers, flags);
  }
}

/** Convert a block's AIR instructions into a list of RA MIR instructions. */
export function xaBeX64MirInstsLoop(insts: unknown, i: unknown, n: unknown, vmap: unknown, vrepM: unknown, target: unknown, allCallerClobs: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaBeX64MirInstsLoop(insts, al_wrap((i + 1n)), n, vmap, vrepM, target, allCallerClobs, cons(xaBeX64MirInst(xaAirVInstAt(insts, i), vmap, vrepM, target, allCallerClobs), acc));
  }
}

/**
 * Match adjacent fusible `(l.mul a b)` + `(l.umulh|l.mulh a b)` (same condition as `xa-be-x64-try-mul-mulh`) and
 * emit a 1-to-1 two-instruction MIR pair: `i` uses `(a, b)` and clobbers `rax`/`rdx` while `i+1` defines both
 * `lo` (any -> `%rax`) and `hi` (`fixed "rdx"`) with zero clobbers, so `lo` never steals a non-clobbered GPR.
 */
// local
function xaBeX64MirTryMulMulh(ins0: unknown, op0: unknown, ins1: unknown, vmap: unknown): unknown {
  const op1Raw = xaAirInstOp(ins1);
  const op1 = (stringp(op1Raw) ? op1Raw : al_str(op1Raw));
  const fwdP = (al_equal(op0, "l.mul") && (al_equal(op1, "l.umulh") || al_equal(op1, "l.mulh")));
  const revP = (
    al_bool((!al_truthy(fwdP))) &&
    (al_equal(op1, "l.mul") && (al_equal(op0, "l.umulh") || al_equal(op0, "l.mulh")))
  );
  if ((!(al_truthy(fwdP) || al_truthy(revP)))) {
    return null;
  } else {
    const d0s = xaAirInstDsts(ins0);
    const d1s = xaAirInstDsts(ins1);
    if ((!(pairp(d0s) &&
      (tail(d0s) === null) &&
      pairp(d1s) &&
      (tail(d1s) === null) &&
      al_truthy(xaBeX64W64P(al_str(xaAirVDstType(head(d0s))))) &&
      al_truthy(xaBeX64W64P(al_str(xaAirVDstType(head(d1s)))))))) {
      return null;
    } else {
      const a0s = xaAirInstArgs(ins0);
      const a1s = xaAirInstArgs(ins1);
      const x0 = nth(0n, a0s);
      const y0 = nth(1n, a0s);
      const x1 = nth(0n, a1s);
      const y1 = nth(1n, a1s);
      if ((!((al_equal(x0, x1) && al_equal(y0, y1)) || (al_equal(x0, y1) && al_equal(y0, x1))))) {
        return null;
      } else {
        const loD = (al_truthy(fwdP) ? head(d0s) : head(d1s));
        const hiD = (al_truthy(fwdP) ? head(d1s) : head(d0s));
        const loV = xaAirRaVmapGet(vmap, xaAirVDstName(loD));
        const hiV = xaAirRaVmapGet(vmap, xaAirVDstName(hiD));
        if (((loV === null) || (hiV === null) || (loV === hiV))) {
          return null;
        } else {
          const u0 = (
            al_eq(xaAirVOpTag(x0), sym("var"))
              ? (() => {
                const v = xaAirRaVmapGet(vmap, xaAirVOpArg1(x0));
                if ((v === null)) {
                  return null;
                } else {
                  return [xaAirRaMkUse(v, [sym("fixed"), "rax"])];
                }
              })()
              : null
          );
          const u1 = (
            al_eq(xaAirVOpTag(y0), sym("var"))
              ? (() => {
                const v = xaAirRaVmapGet(vmap, xaAirVOpArg1(y0));
                if ((v === null)) {
                  return u0;
                } else {
                  return xaAppendFast(u0, [xaAirRaMkUse(v, sym("any"))]);
                }
              })()
              : u0
          );
          const mi0 = xaAirRaMkMinst(op0, u1, null, ["rax", "rdx"], 0n);
          const mi1 = xaAirRaMkMinst(
            op1,
            null,
            [xaAirRaMkDef(loV, sym("any")), xaAirRaMkDef(hiV, [sym("fixed"), "rdx"])],
            null,
            0n
          );
          return cons(mi0, mi1);
        }
      }
    }
  }
}

/**
 * Collect closure-self vregs and per-block facts in the MIR walk, without rescanning AIR.
 * Bits 512 and 1024 flag h.case and cold blocks; bit 2048 suppresses cold-call inference at entry; bit 4096 keeps a
 * cold block's calls ordinary calls (xa-be-x64-cold-csp-ok-p); bit 8192 (a no-heap-regs target) makes only its nogc
 * calls cold safepoints: their saves use raw slots, so the frame stays uncounted for the `r12`/`r13` unlock.
 */
// local
function xaBeX64MirInstsRev(insts: unknown, i: unknown, n: unknown, vmap: unknown, vrepM: unknown, target: unknown, allCallerClobs: unknown, nogcFns: unknown, acc: unknown, fmask: unknown, cloRev: unknown): unknown {
  if ((i >= n)) {
    return [acc, fmask, cloRev];
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const c0 = ((al_len(op) > 0n) ? al_at(op, 0n) : 0n);
    const mm = (
      ((c0 === 108n) &&
        (al_wrap((i + 1n)) < n) &&
        (al_equal(op, "l.mul") || al_equal(op, "l.umulh") || al_equal(op, "l.mulh")))
        ? xaBeX64MirTryMulMulh(ins, op, xaAirVInstAt(insts, al_wrap((i + 1n))), vmap)
        : null
    );
    if ((!(mm === null))) {
      return xaBeX64MirInstsRev(insts, al_wrap((i + 2n)), n, vmap, vrepM, target, allCallerClobs, nogcFns, cons(tail(mm), cons(head(mm), acc)), fmask, cloRev);
    } else {
      const mi0 = xaBeX64MirInstOp(ins, op, c0, vmap, vrepM, target, allCallerClobs, nogcFns);
      const mi = (((fmask & 13312n) === 1024n) ? xaBeX64MirColdCall(op, mi0, null) : (((fmask & 13312n) === 9216n) ? xaBeX64MirColdCall(op, mi0, true) : mi0));
      const extra = (((c0 === 104n) && al_equal(op, "h.case")) ? 512n : (((c0 === 99n) &&
        ((fmask & 3072n) === 0n) &&
        (al_equal(op, "call.rt") || al_equal(op, "call") || al_equal(op, "call.u")) &&
        al_truthy(xaBeX64NoreturnRtP(xaAirVCalleeName(xaAirInstArgs(ins))))) ? 1024n : 0n));
      const clo1 = (
        ((c0 === 108n) && al_equal(op, "l.clo.self"))
          ? xaRevPrepend(xaAirRaBridgeDstVids(xaAirInstDsts(ins), vmap, null), cloRev)
          : cloRev
      );
      return xaBeX64MirInstsRev(insts, al_wrap((i + 1n)), n, vmap, vrepM, target, allCallerClobs, nogcFns, cons(mi, acc), (fmask | (xaAirRaMinstFlags(mi) | extra)), clo1);
    }
  }
}

/**
 * True when no block opens a catch region or an arena (`handler` block, `h.catch.enter`, `h.arena.enter`), so a
 * cold block's call may become a cold safepoint: an unwind into this frame would skip the reload after the call, and
 * the arena scrub plan does not cover the save slots.
 */
export function xaBeX64ColdCspOkP(blocks: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(xaAirVBlkAt(blocks, i)), "handler"))) {
    return null;
  } else if (al_truthy(xaBeX64InstsOpenRegionP(xaAirBlkInsts(xaAirVBlkAt(blocks, i)), 0n, xaAirVNinsts(xaAirBlkInsts(xaAirVBlkAt(blocks, i)))))) {
    return null;
  } else {
    return xaBeX64ColdCspOkP(blocks, al_wrap((i + 1n)), n);
  }
}

/** True when insts[i..n) holds an `h.catch.enter` or `h.arena.enter`. */
export function xaBeX64InstsOpenRegionP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const op = al_str(xaAirInstOp(xaAirVInstAt(insts, i)));
    return (al_equal(op, "h.catch.enter") || al_equal(op, "h.arena.enter"));
  })())) {
    return true;
  } else {
    return xaBeX64InstsOpenRegionP(insts, al_wrap((i + 1n)), n);
  }
}

/**
 * A call inside a cold block (a slow path) becomes a cold safepoint (MIR flag 256) without caller-saved clobbers: values
 * live across it keep their registers through the hot path, and the backend saves and reloads the caller-saved ones
 * around the call itself (RA save plan), instead of the allocator spilling them for their whole lifetime.
 */
export function xaBeX64MirColdCall(op: unknown, mi: unknown, nogcOnlyP: unknown): unknown {
  const fl = xaAirRaMinstFlags(mi);
  if (((!((fl & 2n) === 0n)) &&
    ((fl & 256n) === 0n) &&
    ((!al_truthy(nogcOnlyP)) || ((fl & 1n) === 0n)) &&
    (al_equal(op, "call.rt") ||
      al_equal(op, "call") ||
      al_equal(op, "call.u") ||
      al_equal(op, "call.clo")))) {
    return xaAirRaMkMinst(al_vec_ref(mi, 0n), al_vec_ref(mi, 1n), al_vec_ref(mi, 2n), null, (fl | 256n));
  } else {
    return mi;
  }
}

/**
 * True for verified noreturn runtime error routines (`rt_err_*` except returning `rt_err_i64_msg`, plus fatal/OOB traps);
 * used by both cold-block layout and post-RA deadness/peephole passes, so returning helpers must never match.
 */
export function xaBeX64NoreturnRtP(nm: unknown): unknown {
  return (
    stringp(nm)
      ? (
        (!(al_equal(nm, "rt_err_i64_msg")))
          ? al_or(
            ((al_len(nm) > 7n) ? stringEqAt(nm, 0n, "rt_err_") : null),
            () => (
              al_equal(nm, "rt_prim_oob") ||
              (
                al_equal(nm, "rt_prim_oob_val") ||
                (
                  al_equal(nm, "rt_div_zero") ||
                  (
                    al_equal(nm, "rt_fatal_str") ||
                    (
                      al_equal(nm, "rt_gc_oom") ||
                      (
                        al_equal(nm, "rt_sb_stack_err") ||
                        (al_equal(nm, "rt_b_error") || al_equal(nm, "rt_sandbox_fuel_err"))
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
  );
}

/**
 * Lower blocks and wire abnormal catch edges, then append all closure-self vregs to the entry parameters.
 * Frame-retaining tailcalls stay safepoints, even when no outgoing argument slots are required.
 */
// local
function xaBeX64MirBlocksLoop(blocks: unknown, i: unknown, n: unknown, bmap: unknown, bpvids: unknown, vmap: unknown, vrepM: unknown, abnEdgesM: unknown, target: unknown, allCallerClobs: unknown, nogcFns: unknown, cloRev: unknown, blkAcc: unknown, spP: unknown, catchP: unknown, cspOff: unknown, fnLay: unknown): unknown {
  if ((i >= n)) {
    const cloVids = reverse(cloRev);
    const blks = xaAirListToVec(reverse(blkAcc));
    const bs = (
      (cloVids === null)
        ? blks
        : (() => {
          const entry = al_vec_ref(blks, 0n);
          return vecSet(blks, 0n, vecSet(entry, 3n, xaAppendFast(xaAirRaMblkParams(entry), cloVids)));
        })()
    );
    return [bs, spP, catchP, cloVids];
  } else {
    const blk = xaAirVBlkAt(blocks, i);
    const bname = xaAirBlkName(blk);
    const battrs = xaAirBlkAttrs(blk);
    const insts = xaAirBlkInsts(blk);
    const ni = xaAirVNinsts(insts);
    const coldSeed = (cspOff | ((pairp(battrs) &&
      (al_truthy(xaAirVHasAttrP(battrs, "cold")) || al_truthy(xaAirVHasAttrP(battrs, "pwf-cold")))) ? 1024n : ((i === 0n) ? 2048n : 0n)));
    const handlerP = (pairp(battrs) ? xaAirVHasAttrP(battrs, "handler") : null);
    const params = al_vec_ref(bpvids, i);
    const miRes = xaBeX64MirInstsRev(insts, 0n, ni, vmap, vrepM, target, allCallerClobs, nogcFns, null, coldSeed, cloRev);
    const minstsRev = al_vec_ref(miRes, 0n);
    const bodyFmask = al_vec_ref(miRes, 1n);
    const coldP = al_bool((!((bodyFmask & 1024n) === 0n)));
    const tm = xaAirBlkTerm(blk);
    const tmOp0 = xaAirTermOp(tm);
    const tmOp = (stringp(tmOp0) ? tmOp0 : al_str(tmOp0));
    const tmArgs = xaAirTermArgs(tm);
    const tcallP = xaAirVTailcallOpP(tmOp);
    const cloTcallP = al_equal(tmOp, "tailcall.clo");
    const retP = al_equal(tmOp, "ret");
    const cretP = al_equal(tmOp, "h.catch-ret");
    const userTrapP = (
      al_equal(tmOp, "trap") &&
      (pairp(tmArgs) && al_equal(al_str(xaAirVOpArg1(head(tmArgs))), "user"))
    );
    const varTrtP = (
      al_equal(tmOp, "tailcall.rt")
        ? (pairp(tmArgs) ? xaBeX64RtVariadicP(xaAirVCalleeName(tmArgs)) : null)
        : null
    );
    const tmFixedCallP = (
      al_truthy((al_truthy(retP) ? retP : tcallP))
        ? (al_bool((!al_truthy(cloTcallP))) && al_bool((!al_truthy(varTrtP))))
        : null
    );
    const tmUses = (al_truthy(tmFixedCallP) ? (() => {
      const tmUcfg = xaBeX64MirCallUseCfg(target, retP, xaAirIntTermLayout(tm, tmOp, fnLay, target));
      return xaBeX64MirAddUsesRaw(tmArgs, 0n, vmap, vrepM, tmUcfg, 0n, 0n, null, null);
    })() : ((vrepM === null) ? xaBeX64MirAddUsesNofixedInt(tmArgs, vmap, null) : xaBeX64MirAddUsesNofixed(tmArgs, vmap, vrepM, null)));
    const retainingCallP = (al_truthy(cloTcallP) ? cloTcallP : varTrtP);
    const tmFlags = ((al_truthy(retainingCallP) ? 2n : 0n) | ((al_truthy(retainingCallP) || al_truthy(cretP) || al_truthy(userTrapP)) ? 1n : 0n));
    const tmMinst = xaAirRaMkMinst(tmOp, tmUses, null, null, tmFlags);
    const minsts = reverse(cons(tmMinst, minstsRev));
    const allFmask = (bodyFmask | tmFlags);
    const hcaseRefs = (
      ((bodyFmask & 512n) === 0n)
        ? cons(null, null)
        : xaAirRaBridgeHcaseRefsInsts(insts, 0n, ni, bmap, bpvids, vmap, null, null)
    );
    const trefs = xaAirRaBridgeBlkRefsLoop(tmArgs, bmap, bpvids, vmap, null, null);
    const abnSuccs = (abnEdgesM.get(i) ?? null);
    const normSuccs = xaAirRaIsetFromList(xaAppendFast(head(hcaseRefs), head(trefs)));
    const succs = ((abnSuccs === null) ? normSuccs : xaAirRaIsetUnion(abnSuccs, normSuccs));
    const ecs = xaAppendFast(tail(hcaseRefs), tail(trefs));
    const ceTargets = (
      (!((bodyFmask & 64n) === 0n))
        ? xaAirRaBridgeCatchEntersInsts(insts, 0n, ni, bmap, null)
        : null
    );
    const blkCatch = (al_truthy(handlerP) ? handlerP : ((!((allFmask & 192n) === 0n)) ? true : cretP));
    const blkSp = (al_truthy(blkCatch) ? blkCatch : al_bool((!((allFmask & 1n) === 0n))));
    const mblk = (
      (abnSuccs === null)
        ? xaAirRaMkMblkHc(i, bname, coldP, handlerP, params, minsts, succs, ecs, ceTargets)
        : xaAirRaMkMblkHca(i, bname, coldP, handlerP, params, minsts, succs, ecs, ceTargets, normSuccs)
    );
    return xaBeX64MirBlocksLoop(blocks, al_wrap((i + 1n)), n, bmap, bpvids, vmap, vrepM, abnEdgesM, target, allCallerClobs, nogcFns, al_vec_ref(miRes, 2n), cons(mblk, blkAcc), (al_truthy(spP) ? spP : blkSp), (al_truthy(catchP) ? catchP : blkCatch), cspOff, fnLay);
  }
}

/**
 * Build the x86-64 MIR function, vreg/block maps, representation map, and closure-self
 * vreg list needed to drive register allocation.
 */
export function xaBeX64BuildMirNogc(airFn: unknown, target: unknown, nogcFns: unknown): unknown {
  const blocks = xaAirFnBlocks(airFn);
  const nblks = xaAirVNblks(blocks);
  const valtbl = xaAirFnValtbl(airFn);
  const vars = xaAirVOrderedVars(airFn);
  const vr = xaAirRaBridgeVregsV(vars, valtbl);
  const vmap = nth(0n, vr);
  const vrepM = nth(1n, vr);
  const vregs = nth(2n, vr);
  const bi0 = xaAirFnBlkidx(airFn);
  const bmap = (
    (mapp(bi0) && (al_len(bi0) === nblks))
      ? bi0
      : xaAirRaBridgeBlkMapLoop(blocks, 0n, nblks, new Map())
  );
  const bpvids = xaAirRaBridgeBlkParamVidsLoop(blocks, 0n, nblks, vmap, null);
  const allCallerClobs = xaAirRaTgtAllCaller(target);
  const abnEdgesM = (
    ((nblks === 0n) || (!(al_truthy(xaAirRaBlocksHaveHandlerP(blocks, 0n, nblks)))))
      ? new Map()
      : xaAirRaBridgeCatchWl(
        xaAirRaQPush(0n, cons(null, null)),
        mapPut(new Map(), 0n, true),
        blocks,
        bmap,
        mapPut(new Map(), 0n, null),
        new Map()
      )
  );
  const mirVrepM = (al_truthy(xaBeX64VregsHasFpP(vregs, 0n, al_len(vregs))) ? vrepM : null);
  const cspOff = ((!(al_truthy(xaBeX64ColdCspOkP(blocks, 0n, nblks)))) ? 4096n : (al_truthy(xaAirRaTgtIsPinnedP(target, "r12")) ? 0n : 8192n));
  const bres = xaBeX64MirBlocksLoop(blocks, 0n, nblks, bmap, bpvids, vmap, mirVrepM, abnEdgesM, target, allCallerClobs, nogcFns, null, null, null, null, cspOff, xaAirIntFnLayout(airFn, target));
  return [
    xaAirRaMkMfn(
      xaAirFnName(airFn),
      vregs,
      nth(0n, bres),
      nth(1n, bres),
      nth(2n, bres),
      xaAirFnAttrs(airFn)
    ),
    vmap,
    vrepM,
    bmap,
    nth(3n, bres)
  ];
}

/** Build MIR for a single function without assuming anything about direct callees. */
export function xaBeX64BuildMir(airFn: unknown, target: unknown): unknown {
  return xaBeX64BuildMirNogc(airFn, target, null);
}

/** Map the only two reserved feature words to their cached-flag selectors. */
// local
function xaBeX64FpxFeature(label: unknown): unknown {
  if (al_equal(label, "rt_has_avx2_fma")) {
    return "avx2-fma";
  } else if (al_equal(label, "rt_has_f16c")) {
    return "f16c";
  } else if (al_equal(label, "rt_has_sse41")) {
    return "sse41";
  } else if (al_equal(label, "rt_has_avx512vl_dq")) {
    return "avx512vl-dq";
  } else {
    return null;
  }
}

/** Recover the SSA name of an operand, without mistaking a symbolic immediate for a use. */
export function xaBeX64FpxVar(op: unknown): unknown {
  if (al_eq(xaAirVOpTag(op), sym("var"))) {
    return xaAirVOpArg1(op);
  } else {
    return null;
  }
}

/** Index the two permitted intermediates in separate passes, allowing shared casts and loads after CSE. */
// local
function xaBeX64FpxChain(ins: unknown, phase: unknown, addrs: unknown, acc: unknown): unknown {
  const op = xaAirInstOp(ins);
  const args = xaAirInstArgs(ins);
  const ds = xaAirInstDsts(ins);
  const d = head(ds);
  const one = (pairp(ds) && (al_bool((tail(ds) === null)) && (pairp(args) && al_bool((tail(args) === null)))));
  const feature = ((phase === 0n) ? (
    (al_truthy(one) &&
      al_equal(op, "l.sym.addr") &&
      al_equal(xaAirVDstType(d), "i64") &&
      al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
      ? xaBeX64FpxFeature(xaAirVOpArg1(head(args)))
      : null
  ) : ((al_truthy(one) && al_equal(op, "l.i64.to.ptr") && al_equal(xaAirVDstType(d), "ptr")) ? xaSbGetVal(xaBeX64FpxVar(head(args)), addrs) : null));
  if (al_truthy(feature)) {
    return xaSbPut(xaAirVDstName(d), feature, acc);
  } else {
    return acc;
  }
}

/** Walk all definitions, including cold and unreachable blocks, so an invalid address use cannot survive selection. */
// local
function xaBeX64FpxChainWalk(bs: unknown, b: unknown, i: unknown, phase: unknown, addrs: unknown, acc: unknown): unknown {
  if ((b >= xaAirVNblks(bs))) {
    return acc;
  } else {
    const is = xaAirBlkInsts(xaAirVBlkAt(bs, b));
    if ((i >= xaAirVNinsts(is))) {
      return xaBeX64FpxChainWalk(bs, al_wrap((b + 1n)), 0n, phase, addrs, acc);
    } else {
      return xaBeX64FpxChainWalk(bs, b, al_wrap((i + 1n)), phase, addrs, xaBeX64FpxChain(xaAirVInstAt(is, i), phase, addrs, acc));
    }
  }
}

/** Reject any address/cast use outside the matching chain, including nested block arguments. */
// local
function xaBeX64FpxCheckUses(vars: unknown, except: unknown, addrs: unknown, casts: unknown): unknown {
  if ((vars === null)) {
    return true;
  } else if (((!(al_equal(head(vars), except))) &&
    (al_truthy(xaSbGetVal(head(vars), addrs)) || al_truthy(xaSbGetVal(head(vars), casts))))) {
    throw new Error("x64 FP feature flag address escapes its offset-zero i64 load");
  } else {
    return xaBeX64FpxCheckUses(tail(vars), except, addrs, casts);
  }
}

/** Reserved words may not be materialized by alternate symbolic address operands either. */
// local
function xaBeX64FpxCheckSymbols(args: unknown): unknown {
  if ((args === null)) {
    return true;
  } else {
    const a = head(args);
    const tag = xaAirVOpTag(a);
    if (((al_eq(tag, sym("imm-data")) || al_eq(tag, sym("imm-sym"))) &&
      al_truthy(xaBeX64FpxFeature(xaAirVOpArg1(a))))) {
      throw new Error("x64 FP feature word must be read through l.sym.addr / l.i64.to.ptr / l.load");
    } else if (al_eq(tag, sym("blk-ref"))) {
      return xaBeX64FpxCheckSymbols(xaAppendFast(xaAirVOpArg2(a), tail(args)));
    } else if (al_eq(tag, sym("sw-arm"))) {
      return xaBeX64FpxCheckSymbols(cons(xaAirVOpArg2(a), tail(args)));
    } else {
      return xaBeX64FpxCheckSymbols(tail(args));
    }
  }
}

/** Fold every checked read to the existing cached RIP-load selector and discard its address definitions. */
// local
function xaBeX64FpxFoldInst(ins: unknown, addrs: unknown, casts: unknown): unknown {
  const op = xaAirInstOp(ins);
  const a = xaAirInstArgs(ins);
  const ds = xaAirInstDsts(ins);
  const dn = (pairp(ds) ? xaAirVDstName(head(ds)) : null);
  const addr = (al_truthy(dn) ? xaSbGetVal(dn, addrs) : null);
  const cast = (al_truthy(dn) ? xaSbGetVal(dn, casts) : null);
  const base = xaBeX64FpxVar(nth(1n, a));
  const load = (
    al_equal(op, "l.load")
      ? (
        al_truthy(base)
          ? (
            al_equal(nth(0n, a), [sym("imm-type"), "i64"])
              ? (
                (xaListLen(a) === 3n)
                  ? (
                    al_equal(nth(2n, a), [sym("imm-i"), 0n])
                      ? (
                        (tail(ds) === null)
                          ? (al_equal(xaAirVDstType(head(ds)), "i64") ? xaSbGetVal(base, casts) : null)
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
  const _sym = (al_truthy(addr) ? true : xaBeX64FpxCheckSymbols(a));
  const _use = (
    al_truthy(addrs)
      ? xaBeX64FpxCheckUses(xaAirVInstVars(ins), (al_truthy(cast) ? xaBeX64FpxVar(head(a)) : (al_truthy(load) ? base : null)), addrs, casts)
      : true
  );
  if ((al_truthy(addr) || al_truthy(cast))) {
    return null;
  } else if (al_truthy(load)) {
    return xaAirMkInst(ds, "l.cpu.has", [[sym("imm-sym"), load]], null, xaAirInstSrc(ins), null);
  } else {
    return ins;
  }
}

/** Rewrite one instruction vector without retaining dead flag address vregs. */
// local
function xaBeX64FpxFoldInsts(is: unknown, i: unknown, addrs: unknown, casts: unknown, rev: unknown, changed: unknown): unknown {
  if ((i >= xaAirVNinsts(is))) {
    if (al_truthy(changed)) {
      return xaAirListToVec(reverse(rev));
    } else {
      return is;
    }
  } else {
    const old = xaAirVInstAt(is, i);
    const new_ = xaBeX64FpxFoldInst(old, addrs, casts);
    return xaBeX64FpxFoldInsts(is, al_wrap((i + 1n)), addrs, casts, ((al_truthy(addrs) && al_truthy(new_)) ? cons(new_, rev) : rev), (al_truthy(changed) ? changed : al_bool((!(al_eq(old, new_))))));
  }
}

/** Preserve block identity when nothing folded, but validate every terminator's value and symbolic operands. */
// local
function xaBeX64FpxFoldBlocks(bs: unknown, b: unknown, addrs: unknown, casts: unknown, rev: unknown, changed: unknown): unknown {
  if ((b >= xaAirVNblks(bs))) {
    if (al_truthy(changed)) {
      return xaAirListToVec(reverse(rev));
    } else {
      return null;
    }
  } else {
    const blk = xaAirVBlkAt(bs, b);
    const tm = xaAirBlkTerm(blk);
    const is = xaAirBlkInsts(blk);
    const _sym = xaBeX64FpxCheckSymbols(xaAirTermArgs(tm));
    const _use = (al_truthy(addrs) ? xaBeX64FpxCheckUses(xaAirVTermVars(tm), null, addrs, casts) : true);
    const out = xaBeX64FpxFoldInsts(is, 0n, addrs, casts, null, null);
    const same = al_eq(is, out);
    return xaBeX64FpxFoldBlocks(bs, al_wrap((b + 1n)), addrs, casts, (
      al_truthy(addrs)
        ? cons(
          (
            al_truthy(same)
              ? blk
              : xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), out, tm, xaAirBlkAttrs(blk))
          ),
          rev
        )
        : null
    ), (al_truthy(changed) ? changed : al_bool((!al_truthy(same)))));
  }
}

/** Share the same canonical interpretation of cached feature reads between analysis and code generation. */
export function xaBeX64FpxFold(fn: unknown): unknown {
  const bs = xaAirFnBlocks(fn);
  const a = xaBeX64FpxChainWalk(bs, 0n, 0n, 0n, null, null);
  const c = (al_truthy(a) ? xaBeX64FpxChainWalk(bs, 0n, 0n, 1n, a, null) : null);
  const out = xaBeX64FpxFoldBlocks(bs, 0n, a, c, null, null);
  if (al_truthy(out)) {
    return xaAirOptRebuildFn(fn, out);
  } else {
    return fn;
  }
}

/** Zero-alloc scan: true iff any non-entry block in `blks[i..n)` has the `"loop-header"` attribute. */
export function xaBeX64BlksHasLhP(blks: unknown, i: bigint, n: bigint): boolean {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const attrs = xaAirBlkAttrs(xaAirVBlkAt(blks, i));
    return (pairp(attrs) ? xaAirVHasAttrP(attrs, "loop-header") : null);
  })())) {
    return true;
  } else {
    return xaBeX64BlksHasLhP(blks, al_wrap((i + 1n)), n);
  }
}

/** Classify FP v.fma by result width; check opcode first so non-v.fma instructions skip destination unpacking. */
export function xaBeX64FpxWidth(ins: unknown): unknown {
  if ((!(al_equal(xaAirInstOp(ins), "v.fma")))) {
    return 0n;
  } else {
    const ty = xaAirVDstType(head(xaAirInstDsts(ins)));
    if ((al_truthy(xaAirVVecTypeP(ty)) && al_truthy(xaAirVFloatTypeP(nth(1n, ty))))) {
      return al_wrap(((al_equal(al_str(nth(1n, ty)), "f32") ? 4n : 8n) * nth(2n, ty)));
    } else {
      return 0n;
    }
  }
}

/** Identify native operations that require a backend-generated dispatch diamond. */
export function xaBeX64FpxMarker(op: unknown, width: unknown): unknown {
  if ((al_equal(op, "l.fma") || al_equal(op, "l.fmsub") || (width === 16n))) {
    return "fma3";
  } else if ((al_equal(op, "l.f16.widen") ||
    al_equal(op, "l.f16.narrow") ||
    al_equal(op, "v.f16.widen") ||
    al_equal(op, "v.f16.narrow"))) {
    return "f16c";
  } else if ((al_equal(op, "l.ffloor") || al_equal(op, "l.fceil") || al_equal(op, "l.ftrunc"))) {
    return "sse41";
  } else {
    return null;
  }
}

/** Allocate a name guaranteed not to collide with original SSA or block names. */
export function xaBeX64FpxFresh(prefix: unknown, n: unknown, fn: unknown): unknown {
  const s = (prefix + al_str(n));
  if ((al_truthy(xaSbGetVal(s, xaAirFnValtbl(fn))) || al_truthy(xaSbGetVal(s, xaAirFnBlkidx(fn))))) {
    return xaBeX64FpxFresh(prefix, al_wrap((n + 1n)), fn);
  } else {
    return cons(s, al_wrap((n + 1n)));
  }
}

/**
 * Emit a cold vector scratch sequence; wrappers overwrite the first 16 bytes, with the half selector kept immediate.
 * The result reloads through the buffer address the wrapper returns (`ret`), so no frame address lives across the call.
 */
export function xaBeX64FpxScratch(ins: unknown, ds: unknown, ptr: unknown, raw: unknown, ret: unknown, nm: unknown): unknown {
  const op = xaAirInstOp(ins);
  const args = xaAirInstArgs(ins);
  const w = al_equal(op, "v.f16.widen");
  const f = al_equal(op, "v.fma");
  const size = (al_truthy(w) ? 16n : (al_truthy(f) ? 48n : 32n));
  const ty = xaAirVDstType(head(ds));
  const stype = (al_truthy(f) ? ty : (al_truthy(w) ? [sym("vec"), "i16", 8n] : [sym("vec"), "f32", 4n]));
  const p = [sym("var"), ptr];
  const r = [sym("var"), raw];
  const mt = [sym("imm-type"), stype];
  return append(
    [
      xaAirMkInst([[ptr, "ptr"]], "l.alloca", [[sym("imm-i"), size]], null, null, null),
      xaAirMkInst(null, "v.store", [mt, p, [sym("imm-i"), 0n], head(args)], null, null, null)
    ],
    (
      al_truthy(w)
        ? null
        : [xaAirMkInst(null, "v.store", [mt, p, [sym("imm-i"), 16n], nth(1n, args)], null, null, null)]
    ),
    (
      al_truthy(f)
        ? [xaAirMkInst(null, "v.store", [mt, p, [sym("imm-i"), 32n], nth(2n, args)], null, null, null)]
        : null
    ),
    [
      xaAirMkInst([[raw, "i64"]], "l.ptr.to.i64", [p], null, null, null),
      xaAirMkInst(
        [[head(ret), "i64"]],
        "call.rt",
        cons([sym("imm-sym"), nm], (al_truthy(w) ? [r, nth(1n, args)] : [r])),
        null,
        xaAirInstSrc(ins),
        [["nogc", true]]
      ),
      xaAirMkInst([[tail(ret), "ptr"]], "l.i64.to.ptr", [[sym("var"), head(ret)]], null, null, null),
      xaAirMkInst(
        ds,
        "v.load",
        [[sym("imm-type"), ty], [sym("var"), tail(ret)], [sym("imm-i"), 0n]],
        null,
        null,
        null
      )
    ]
  );
}

/** Exact software helpers neither allocate nor use the moving heap. */
// local
function xaBeX64FpxSoftNogcP(nm: unknown): unknown {
  return (
    al_equal(nm, "rt_fma_soft_f64") ||
    (
      al_equal(nm, "rt_fma_soft_f32") ||
      (
        al_equal(nm, "rt_fmsub_soft_f64") ||
        (
          al_equal(nm, "rt_fmsub_soft_f32") ||
          (
            al_equal(nm, "rt_fma_soft_v2f64") ||
            (
              al_equal(nm, "rt_fma_soft_v4f32") ||
              (
                al_equal(nm, "rt_f16_to_f32") ||
                (
                  al_equal(nm, "rt_f32_to_f16") ||
                  (
                    al_equal(nm, "rt_f16_widen_v") ||
                    (
                      al_equal(nm, "rt_f16_narrow_v") ||
                      (
                        al_equal(nm, "rt_soft_f64_floor") ||
                        (
                          al_equal(nm, "rt_soft_f64_ceil") ||
                          (al_equal(nm, "rt_soft_f64_trunc") || al_equal(nm, "rt_soft_f64_round"))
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
 * Classify a redundant in-place `movsx-rr` `(145 w d d)` after a zero-extending producer or before a narrow
 * consumer (`bswap32`, `mov-rr32`, `and` mask, or dead-dst 32-bit SIB store): returns 'drop2 (drop `145` and the
 * redundant next zero-extend), 'drop1 (drop `145` alone), or nil.
 */
export function xaBeX64Peep145Skip(w: unknown, d: unknown, s: unknown, r1: unknown, acc: unknown, refM: unknown): unknown {
  if (((!(d === s)) || (r1 === null))) {
    return null;
  } else {
    const nx = head(r1);
    const nop = head(nx);
    const prev = (pairp(acc) ? head(acc) : null);
    const pop = (pairp(prev) ? head(prev) : -1n);
    if (((w === 32n) &&
      (nop === 56n) &&
      (nth(1n, nx) === d) &&
      (nth(2n, nx) === d) &&
      ((pop === 138n) || (pop === 135n) || (pop === 42n) || (pop === 247n)) &&
      (nth(1n, prev) === d))) {
      return sym("drop2");
    } else if (((w === 16n) &&
      (nop === 31n) &&
      (nth(1n, nx) === d) &&
      (nth(2n, nx) === 65535n) &&
      (pop === 35n) &&
      (nth(1n, prev) === d) &&
      (nth(2n, prev) === 16n) &&
      pairp(tail(acc)) &&
      al_equal(head(tail(acc)), [138n, d]) &&
      al_truthy(xaBeX64PeepFlagsDeadNextP(tail(r1), tail(refM), 16n)))) {
      return sym("drop2");
    } else if ((((w === 8n) && (nop === 31n) && (nth(1n, nx) === d) && (nth(2n, nx) === 255n)) ||
      ((w === 16n) && (nop === 31n) && (nth(1n, nx) === d) && (nth(2n, nx) === 65535n)) ||
      ((w === 32n) && (nop === 138n) && (nth(1n, nx) === d)) ||
      ((w === 32n) && (nop === 56n) && (nth(1n, nx) === d) && (nth(2n, nx) === d)) ||
      ((w === 32n) &&
        ((nop === 43n) || (nop === 248n)) &&
        (nth(3n, nx) === d) &&
        (!(nth(1n, nx) === d)) &&
        (!(nth(2n, nx) === d)) &&
        al_truthy(xaBeX64PeepDeadAfterP(d, tail(r1), 4n))))) {
      return sym("drop1");
    } else {
      return null;
    }
  }
}

/**
 * Emit flag-preserving `h2 = hi + phi + CF` via `adc-rr` (opcode 29) after `add` left CF live; returns updated state
 * or nil when both operands and destination are memory slots (falling back to regular lowering).
 */
// local
function xaBeX64EmitAdcPair(h2Xloc: unknown, hiXloc: unknown, phiXloc: unknown, st: unknown): unknown {
  const dg = xaBeX64OpGprId(h2Xloc);
  const hg = xaBeX64OpGprId(hiXloc);
  const pg = xaBeX64OpGprId(phiXloc);
  if (((dg >= 0n) && (dg === hg) && (pg >= 0n))) {
    return xaBeX64Emit([29n, dg, pg], st);
  } else if (((dg >= 0n) && (dg === hg))) {
    const __th_1 = st;
    const __th_2 = xaBeX64LoadGpr(phiXloc, 11n, __th_1);
    return xaBeX64Emit([29n, dg, 11n], __th_2);
  } else if (((dg >= 0n) && (dg === pg) && (hg >= 0n))) {
    return xaBeX64Emit([29n, dg, hg], st);
  } else if (((dg >= 0n) && (dg === pg))) {
    const __th_1 = st;
    const __th_2 = xaBeX64LoadGpr(hiXloc, 11n, __th_1);
    return xaBeX64Emit([29n, dg, 11n], __th_2);
  } else if (((dg >= 0n) && (pg >= 0n))) {
    const __th_1 = st;
    const __th_2 = xaBeX64LoadGpr(hiXloc, dg, __th_1);
    return xaBeX64Emit([29n, dg, pg], __th_2);
  } else if ((dg >= 0n)) {
    const __th_1 = st;
    const __th_2 = xaBeX64LoadGpr(hiXloc, dg, __th_1);
    const __th_3 = xaBeX64LoadGpr(phiXloc, 11n, __th_2);
    return xaBeX64Emit([29n, dg, 11n], __th_3);
  } else if ((pg >= 0n)) {
    const __th_1 = st;
    const __th_2 = xaBeX64LoadGpr(hiXloc, 11n, __th_1);
    const __th_3 = xaBeX64Emit([29n, 11n, pg], __th_2);
    return xaBeX64StoreGpr(h2Xloc, 11n, __th_3);
  } else if ((hg >= 0n)) {
    const __th_1 = st;
    const __th_2 = xaBeX64LoadGpr(phiXloc, 11n, __th_1);
    const __th_3 = xaBeX64Emit([29n, 11n, hg], __th_2);
    return xaBeX64StoreGpr(h2Xloc, 11n, __th_3);
  } else {
    return null;
  }
}

/** True when `xloc` is a resolved GPR or i32-displacement rbp-relative memory slot (mov-only, preserves RFLAGS). */
// local
function xaBeX64AddcXlocOkP(xloc: unknown): unknown {
  return (
    pairp(xloc)
      ? (
        al_eq(head(xloc), sym("gpr"))
          ? true
          : (al_eq(head(xloc), sym("mem")) ? xaBeX64I32Fits(tail(xloc)) : null)
      )
      : null
  );
}

/**
 * Fuse the 4-instruction 128-bit carry-add idiom (`l.add.c` + `l.zext` + `l.add hi phi` + `l.add h1 cz`) at `i..i+3`
 * into `add` + `adc` directly on CF without `setb`/`movzx`/`and`. Returns updated state or nil.
 */
export function xaBeX64TryAddcAdc(insts: unknown, i: unknown, n: unknown, ctx: unknown, st: unknown): unknown {
  if ((al_wrap((i + 3n)) >= n)) {
    return null;
  } else {
    const ins0 = xaAirVInstAt(insts, i);
    const ins1 = xaAirVInstAt(insts, al_wrap((i + 1n)));
    const ins2 = xaAirVInstAt(insts, al_wrap((i + 2n)));
    const ins3 = xaAirVInstAt(insts, al_wrap((i + 3n)));
    if ((!(al_equal(al_str(xaAirInstOp(ins0)), "l.add.c") &&
      al_equal(al_str(xaAirInstOp(ins1)), "l.zext") &&
      al_equal(al_str(xaAirInstOp(ins2)), "l.add") &&
      al_equal(al_str(xaAirInstOp(ins3)), "l.add")))) {
      return null;
    } else {
      const d0s = xaAirInstDsts(ins0);
      const d1s = xaAirInstDsts(ins1);
      const d2s = xaAirInstDsts(ins2);
      const d3s = xaAirInstDsts(ins3);
      const a0s = xaAirInstArgs(ins0);
      const a1s = xaAirInstArgs(ins1);
      const a2s = xaAirInstArgs(ins2);
      const a3s = xaAirInstArgs(ins3);
      if ((!(pairp(d0s) &&
        pairp(tail(d0s)) &&
        (tail(tail(d0s)) === null) &&
        pairp(d1s) &&
        (tail(d1s) === null) &&
        pairp(d2s) &&
        (tail(d2s) === null) &&
        pairp(d3s) &&
        (tail(d3s) === null) &&
        al_equal(al_str(xaAirVDstType(nth(0n, d0s))), "i64") &&
        al_equal(al_str(xaAirVDstType(nth(0n, d1s))), "i64") &&
        al_equal(al_str(xaAirVDstType(nth(0n, d2s))), "i64") &&
        al_equal(al_str(xaAirVDstType(nth(0n, d3s))), "i64") &&
        (xaListLen(a0s) === 2n) &&
        (xaListLen(a1s) === 2n) &&
        (xaListLen(a2s) === 2n) &&
        (xaListLen(a3s) === 2n)))) {
        return null;
      } else {
        const sn = xaAirVDstName(nth(0n, d0s));
        const cfn = xaAirVDstName(nth(1n, d0s));
        const czn = xaAirVDstName(nth(0n, d1s));
        const h1n = xaAirVDstName(nth(0n, d2s));
        const h2n = xaAirVDstName(nth(0n, d3s));
        const uc = al_at(ctx, 8n);
        const hi = nth(0n, a2s);
        const phi = nth(1n, a2s);
        const u30 = nth(0n, a3s);
        const u31 = nth(1n, a3s);
        if ((!(al_eq(xaAirVOpTag(nth(1n, a1s)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(1n, a1s)), cfn) &&
          (xaBeX64UseCnt(uc, cfn) === 1n) &&
          (xaBeX64UseCnt(uc, h1n) === 1n) &&
          (xaBeX64UseCnt(uc, czn) === 1n) &&
          al_eq(xaAirVOpTag(hi), sym("var")) &&
          al_eq(xaAirVOpTag(phi), sym("var")) &&
          (!(al_equal(xaAirVOpArg1(hi), sn))) &&
          (!(al_equal(xaAirVOpArg1(phi), sn))) &&
          (!(al_equal(xaAirVOpArg1(hi), czn))) &&
          (!(al_equal(xaAirVOpArg1(phi), czn))) &&
          ((al_eq(xaAirVOpTag(u30), sym("var")) &&
              al_equal(xaAirVOpArg1(u30), h1n) &&
              al_eq(xaAirVOpTag(u31), sym("var")) &&
              al_equal(xaAirVOpArg1(u31), czn)) ||
            (al_eq(xaAirVOpTag(u30), sym("var")) &&
              al_equal(xaAirVOpArg1(u30), czn) &&
              al_eq(xaAirVOpTag(u31), sym("var")) &&
              al_equal(xaAirVOpArg1(u31), h1n)))))) {
          return null;
        } else {
          const dataMap = al_at(ctx, 1n);
          const locMap = al_at(ctx, 2n);
          const vmap = al_at(ctx, 3n);
          const fr = al_at(ctx, 4n);
          const sXloc = xaBeX64VregLoc(sn, locMap, vmap, fr);
          const hiXloc = xaBeX64VregLoc(xaAirVOpArg1(hi), locMap, vmap, fr);
          const phiXloc = xaBeX64VregLoc(xaAirVOpArg1(phi), locMap, vmap, fr);
          const h2Xloc = xaBeX64VregLoc(h2n, locMap, vmap, fr);
          const dg = xaBeX64OpGprId(sXloc);
          const hg = xaBeX64OpGprId(hiXloc);
          const pg = xaBeX64OpGprId(phiXloc);
          const dg2 = xaBeX64OpGprId(h2Xloc);
          if (((!al_truthy(xaBeX64AddcXlocOkP(sXloc))) ||
            (!al_truthy(xaBeX64AddcXlocOkP(hiXloc))) ||
            (!al_truthy(xaBeX64AddcXlocOkP(phiXloc))) ||
            (!al_truthy(xaBeX64AddcXlocOkP(h2Xloc))) ||
            al_equal(sXloc, hiXloc) ||
            al_equal(sXloc, phiXloc) ||
            ((dg2 < 0n) && (hg < 0n) && (pg < 0n)))) {
            return null;
          } else {
            const opA0 = nth(0n, a0s);
            const opB0 = nth(1n, a0s);
            const ag = (
              al_eq(xaAirVOpTag(opA0), sym("var"))
                ? xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opA0), locMap, vmap, fr))
                : -1n
            );
            const bg = (
              al_eq(xaAirVOpTag(opB0), sym("var"))
                ? xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opB0), locMap, vmap, fr))
                : -1n
            );
            const sw = (al_bool((dg >= 0n)) && (al_bool((bg === dg)) && al_bool((!(ag === dg)))));
            const st1 = xaBeX64EmitAluOvfCore(
              23n,
              "b",
              sXloc,
              null,
              null,
              (al_truthy(sw) ? opB0 : opA0),
              (al_truthy(sw) ? opA0 : opB0),
              locMap,
              vmap,
              fr,
              dataMap,
              st
            );
            return xaBeX64EmitAdcPair(h2Xloc, hiXloc, phiXloc, st1);
          }
        }
      }
    }
  }
}

/** Straight-line GPR liveness proof supporting `add`/`sub`/`adc`/`sbb`/`and`/`or`/`xor`/`imul` and unreferenced labels. */
// local
function xaBeX64PeepDeadRrP(d: unknown, xs: unknown, refM: unknown, fuel: bigint): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((op === 0n)) {
      if (((!(refM === null)) && (!(head(refM).has(nth(1n, ins)))))) {
        return xaBeX64PeepDeadRrP(d, tail(xs), refM, fuel);
      } else {
        return null;
      }
    } else if (((op === 51n) || (op === 191n))) {
      return xaBeX64PeepDeadRrP(d, tail(xs), refM, fuel);
    } else if ((op === 21n)) {
      return xaBeX64PeepDeadAtRetP(d);
    } else if ((op === 4n)) {
      if ((head(tail(ins)) === d)) {
        return true;
      } else {
        return xaBeX64PeepDeadRrP(d, tail(xs), refM, al_wrap((fuel - 1n)));
      }
    } else if ((((op === 27n) || (op === 163n)) && (head(tail(ins)) === nth(2n, ins)))) {
      if ((head(tail(ins)) === d)) {
        return true;
      } else {
        return xaBeX64PeepDeadRrP(d, tail(xs), refM, al_wrap((fuel - 1n)));
      }
    } else if (((op === 1n) ||
      (op === 2n) ||
      (op === 14n) ||
      (op === 38n) ||
      (op === 135n) ||
      (op === 143n) ||
      (op === 245n) ||
      (op === 261n))) {
      if (((head(tail(ins)) === d) && (!(nth(2n, ins) === d)))) {
        return true;
      } else if ((nth(2n, ins) === d)) {
        return null;
      } else {
        return xaBeX64PeepDeadRrP(d, tail(xs), refM, al_wrap((fuel - 1n)));
      }
    } else if (((op === 40n) ||
      (op === 42n) ||
      (op === 44n) ||
      (op === 148n) ||
      (op === 187n) ||
      (op === 246n) ||
      (op === 247n))) {
      if (((head(tail(ins)) === d) && (!(nth(2n, ins) === d)) && (!(nth(3n, ins) === d)))) {
        return true;
      } else if (((nth(2n, ins) === d) || (nth(3n, ins) === d))) {
        return null;
      } else {
        return xaBeX64PeepDeadRrP(d, tail(xs), refM, al_wrap((fuel - 1n)));
      }
    } else if (((op === 22n) ||
      (op === 23n) ||
      (op === 24n) ||
      (op === 25n) ||
      (op === 26n) ||
      (op === 27n) ||
      (op === 28n) ||
      (op === 29n) ||
      (op === 30n) ||
      (op === 37n) ||
      (op === 263n))) {
      if (((head(tail(ins)) === d) || (nth(2n, ins) === d))) {
        return null;
      } else {
        return xaBeX64PeepDeadRrP(d, tail(xs), refM, al_wrap((fuel - 1n)));
      }
    } else if (((op === 10n) ||
      (op === 11n) ||
      (op === 12n) ||
      (op === 13n) ||
      (op === 31n) ||
      (op === 32n) ||
      (op === 33n) ||
      (op === 34n) ||
      (op === 35n) ||
      (op === 36n))) {
      if (((head(tail(ins)) === d) || (!(numberp(nth(2n, ins)))))) {
        return null;
      } else {
        return xaBeX64PeepDeadRrP(d, tail(xs), refM, al_wrap((fuel - 1n)));
      }
    } else if (((op === 39n) || (op === 136n) || (op === 144n) || (op === 3n))) {
      if (((head(tail(ins)) === d) || (nth(3n, ins) === d))) {
        return null;
      } else {
        return xaBeX64PeepDeadRrP(d, tail(xs), refM, al_wrap((fuel - 1n)));
      }
    } else {
      return null;
    }
  }
}

/**
 * Fold `(1 tmp dst) (1 dst src) (23/25/26/27/37 dst tmp)` -> `(op dst src)` when `tmp` is dead after the ALU op
 * (exact value and RFLAGS identity by commutativity of add/or/and/xor/imul). Returns rewritten instruction or nil.
 */
export function xaBeX64PeepTryCommSwap(tmp: unknown, dst: unknown, r1: unknown, refM: unknown): unknown {
  if (((tmp === 4n) ||
    (tmp === 5n) ||
    (dst === 4n) ||
    (dst === 5n) ||
    (tmp === dst) ||
    (!pairp(r1)) ||
    (!pairp(tail(r1))))) {
    return null;
  } else {
    const i1 = head(r1);
    const i2 = head(tail(r1));
    if (((head(i1) === 1n) &&
      (head(tail(i1)) === dst) &&
      al_truthy((() => {
        const src = nth(2n, i1);
        return (al_bool((!(src === dst))) && al_bool((!(src === tmp))));
      })()) &&
      al_truthy((() => {
        const op2 = head(i2);
        return (
          al_bool((op2 === 23n)) ||
          (
            al_bool((op2 === 25n)) ||
            (al_bool((op2 === 26n)) || (al_bool((op2 === 27n)) || al_bool((op2 === 37n))))
          )
        );
      })()) &&
      (head(tail(i2)) === dst) &&
      (nth(2n, i2) === tmp) &&
      al_truthy(xaBeX64PeepDeadRrP(tmp, tail(tail(r1)), refM, 12n)))) {
      return [head(i2), dst, nth(2n, i1)];
    } else {
      return null;
    }
  }
}

/** True when conditional-jump code `cc` reads only SF or ZF (never OF or CF), matching `add`/`sub` identically to `test r, r`. */
// local
function xaBeX64PpSfZfCcP(cc: unknown): unknown {
  return (al_equal(cc, "s") || (al_equal(cc, "ns") || (al_equal(cc, "e") || al_equal(cc, "ne"))));
}

/** Like `xa-be-x64-pp-flags-dead-p`, also counting `mul`/`imul` (`63`/`64`) as flag-clobbering and following `jmp` (`7`). */
// local
function xaBeX64PpFlagsDeadJmpP(xs: unknown, ltM: unknown, fuel: bigint): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 63n) || (op === 64n))) {
      return true;
    } else if ((op === 7n)) {
      return xaBeX64PpFlagsDeadJmpP((ltM.get(head(tail(ins))) ?? null), ltM, al_wrap((fuel - 1n)));
    } else if (al_truthy(xaBeX64PpFlagsDeadP([ins], 2n))) {
      return true;
    } else if (((op === 0n) ||
      (op === 1n) ||
      (op === 2n) ||
      (op === 3n) ||
      (op === 4n) ||
      (op === 14n) ||
      (op === 38n) ||
      (op === 39n) ||
      (op === 51n) ||
      (op === 186n) ||
      (op === 191n) ||
      (op === 148n))) {
      return xaBeX64PpFlagsDeadJmpP(tail(xs), ltM, al_wrap((fuel - 1n)));
    } else {
      return null;
    }
  }
}

/** Fuse `(lea/add/sub d d k) (test d d) (jcc s|ns|e|ne tgt)` into `(add/sub d k) (jcc tgt)` when flags die after `jcc`. */
// local
function xaBeX64PpAddJccLoop(xs: unknown, ltM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((((op === 11n) ||
        (op === 12n) ||
        ((op === 14n) &&
          (head(tail(ins)) === nth(2n, ins)) &&
          (!(nth(3n, ins) === 0n)) &&
          al_truthy(xaBeX64I32Fits(nth(3n, ins))))) &&
      al_truthy((() => {
        const d = head(tail(ins));
        return (
          (!(d === 4n))
            ? (
              (!(d === 5n))
                ? (
                  pairp(r1)
                    ? (
                      pairp(tail(r1))
                        ? (() => {
                          const i1 = head(r1);
                          const i2 = head(tail(r1));
                          return (
                            (head(i1) === 28n)
                              ? (
                                (head(tail(i1)) === d)
                                  ? (
                                    (nth(2n, i1) === d)
                                      ? (
                                        ((head(i2) === 5n) || (head(i2) === 6n))
                                          ? (
                                            al_truthy(xaBeX64PpSfZfCcP(head(tail(i2))))
                                              ? (
                                                al_truthy(xaBeX64PpFlagsDeadJmpP(tail(tail(r1)), ltM, 16n))
                                                  ? xaBeX64PpFlagsDeadJmpP((ltM.get(nth(2n, i2)) ?? null), ltM, 16n)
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
                        })()
                        : null
                    )
                    : null
                )
                : null
            )
            : null
        );
      })()))) {
      const d = head(tail(ins));
      const nins = ((op === 14n) ? [11n, d, nth(3n, ins)] : ins);
      return xaBeX64PpAddJccLoop(tail(tail(r1)), ltM, cons(head(tail(r1)), cons(nins, acc)));
    } else {
      return xaBeX64PpAddJccLoop(r1, ltM, cons(ins, acc));
    }
  }
}

/** Run the `lea/add/sub + test + js/jns/je/jne` flag-fusion pass over x86-64 MIR `ir`. */
export function xaBeX64PpAddJccPass(ir: unknown): unknown {
  if ((ir === null)) {
    return ir;
  } else {
    return xaBeX64PpAddJccLoop(ir, xaBeX64PpLblTails(ir, new Map()), null);
  }
}

