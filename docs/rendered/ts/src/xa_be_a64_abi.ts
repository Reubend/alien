// [Alien pure view (ts) | 214 fns, 0 structs | 0 effectful]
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

/** Return the 38 caller-saved AArch64 registers (x0..x15, d0..d7, d16..d29) clobbered across calls. */
export function xaBeA64CClobbers(): XaBeA64StrList {
  return [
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
  ];
}

/** Identify runtime functions using the variadic `(x0=argc, x1=argv_ptr)` ABI rather than fixed arg regs. */
export function xaBeA64RtVariadicP(rtName: string): boolean {
  switch (al_len(rtName)) {
    case 8n:
    {
      return (
        al_equal(rtName, "rt_b_vec") ||
        (al_equal(rtName, "rt_b_add") || (al_equal(rtName, "rt_b_sub") || al_equal(rtName, "rt_b_mul")))
      );
    }
    case 9n:
    {
      return al_equal(rtName, "rt_b_list");
    }
    case 10n:
    {
      return (
        al_equal(rtName, "rt_b_print") ||
        (al_equal(rtName, "rt_b_apply") || al_equal(rtName, "rt_b_error"))
      );
    }
    case 11n:
    {
      return al_equal(rtName, "rt_b_append");
    }
    case 12n:
    {
      return (al_equal(rtName, "rt_b_funcall") || al_equal(rtName, "rt_b_map_new"));
    }
    case 13n:
    {
      return al_equal(rtName, "rt_b_fx_sub_v");
    }
    case 14n:
    {
      return al_equal(rtName, "rt_b_print_err");
    }
    case 18n:
    {
      return al_equal(rtName, "rt_b_string_append");
    }
    case 19n:
    {
      return al_equal(rtName, "rt_b_xa_jit_sandbox");
    }
    case 25n:
    {
      return al_equal(rtName, "rt_b_xa_jit_sandbox_stats");
    }
    case 28n:
    {
      return al_equal(rtName, "rt_b_xa_jit_sandbox_isolated");
    }
    default:
    {
      return null;
    }
  }
}

/** Whitelist runtime helpers proven not to allocate or trigger GC so call.rt sites need no safepoint. */
export function xaBeA64RtNogcP(rtName: string): boolean {
  if ((al_truthy(xaWordRtNogcP(rtName)) || al_truthy(xaAirFfiNogcP(rtName)))) {
    return true;
  } else {
    switch (al_len(rtName)) {
      case 6n:
      {
        return al_equal(rtName, "rt_cmp");
      }
      case 7n:
      {
        return (
          al_equal(rtName, "rt_b_eq") ||
          (
            al_equal(rtName, "rt_b_lt") ||
            (al_equal(rtName, "rt_b_gt") || (al_equal(rtName, "rt_b_le") || al_equal(rtName, "rt_b_ge")))
          )
        );
      }
      case 8n:
      {
        return (
          al_equal(rtName, "rt_b_not") ||
          (al_equal(rtName, "rt_cmp_i") || (al_equal(rtName, "rt_b_len") || al_equal(rtName, "rt_b_nth")))
        );
      }
      case 9n:
      {
        return (
          al_equal(rtName, "rt_b_fxor") ||
          (
            al_equal(rtName, "rt_b_null") ||
            (
              al_equal(rtName, "rt_b_vecp") ||
              (
                al_equal(rtName, "rt_b_mapp") ||
                (al_equal(rtName, "rt_b_pidp") || al_equal(rtName, "rt_b_f64p"))
              )
            )
          )
        );
      }
      case 10n:
      {
        return (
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
                      al_equal(rtName, "rt_b_fxxor") ||
                      (
                        al_equal(rtName, "rt_b_fxshl") ||
                        (
                          al_equal(rtName, "rt_b_fxshr") ||
                          (
                            al_equal(rtName, "rt_b_pairp") ||
                            (al_equal(rtName, "rt_b_equal") || al_equal(rtName, "rt_el_core"))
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
      case 11n:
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
                    al_equal(rtName, "rt_b_slicep") ||
                    (
                      al_equal(rtName, "rt_b_length") ||
                      (
                        al_equal(rtName, "rt_b_f64_lt") ||
                        (
                          al_equal(rtName, "rt_b_f64_gt") ||
                          (
                            al_equal(rtName, "rt_b_f64_eq") ||
                            (
                              al_equal(rtName, "rt_rem_slot") ||
                              (al_equal(rtName, "rt_b_num_eq") || al_equal(rtName, "rt_f64_both"))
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
      case 12n:
      {
        return (
          al_equal(rtName, "rt_b_symbolp") ||
          (
            al_equal(rtName, "rt_b_stringp") ||
            (
              al_equal(rtName, "rt_b_numberp") ||
              (
                al_equal(rtName, "rt_b_futurep") ||
                (
                  al_equal(rtName, "rt_b_u8_vecp") ||
                  (
                    al_equal(rtName, "rt_b_vec_len") ||
                    (
                      al_equal(rtName, "rt_b_map_len") ||
                      (
                        al_equal(rtName, "rt_slice_chk") ||
                        (
                          al_equal(rtName, "rt_b_map_has") ||
                          (
                            al_equal(rtName, "rt_b_map_get") ||
                            (al_equal(rtName, "rt_f64_unbox") || al_equal(rtName, "rt_crc32c_hw"))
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
      case 13n:
      {
        return (
          al_equal(rtName, "rt_b_fx_sub_v") ||
          (
            al_equal(rtName, "rt_b_f64_vecp") ||
            (
              al_equal(rtName, "rt_b_i64_vecp") ||
              (
                al_equal(rtName, "rt_b_f32_vecp") ||
                (
                  al_equal(rtName, "rt_b_i32_vecp") ||
                  (
                    al_equal(rtName, "rt_equal_bool") ||
                    (
                      al_equal(rtName, "rt_b_slice_eq") ||
                      (
                        al_equal(rtName, "rt_val_to_i64") ||
                        (
                          al_equal(rtName, "rt_ryu_ent_mv") ||
                          (al_equal(rtName, "rt_ryu_format") || al_equal(rtName, "rt_err_u8_rng"))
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
      case 14n:
      {
        return (
          al_equal(rtName, "rt_b_functionp") ||
          (
            al_equal(rtName, "rt_b_slice_len") ||
            (
              al_equal(rtName, "rt_b_char_code") ||
              (
                al_equal(rtName, "rt_b_slice_ref") ||
                (
                  al_equal(rtName, "rt_arena_enter") ||
                  (al_equal(rtName, "rt_big_cmp_abs") || al_equal(rtName, "rt_err_i32_rng"))
                )
              )
            )
          )
        );
      }
      case 15n:
      {
        return (
          al_equal(rtName, "rt_b_u8_vec_len") ||
          (
            al_equal(rtName, "rt_b_u8_vec_ref") ||
            (
              al_equal(rtName, "rt_b_u8_vec_sum") ||
              (
                al_equal(rtName, "rt_str_range_eq") ||
                (al_equal(rtName, "rt_b_bytes_byte") || al_equal(rtName, "rt_b_unix_close"))
              )
            )
          )
        );
      }
      case 16n:
      {
        return (
          al_equal(rtName, "rt_b_f64_vec_len") ||
          (
            al_equal(rtName, "rt_b_i64_vec_len") ||
            (
              al_equal(rtName, "rt_b_f32_vec_len") ||
              (
                al_equal(rtName, "rt_b_i32_vec_len") ||
                (
                  al_equal(rtName, "rt_b_string_find") ||
                  (
                    al_equal(rtName, "rt_b_i32_vec_ref") ||
                    (
                      al_equal(rtName, "rt_b_u8_vec_find") ||
                      (
                        al_equal(rtName, "rt_b_map_get_raw") ||
                        (
                          al_equal(rtName, "rt_b_map_has_raw") ||
                          (al_equal(rtName, "rt_arena_exit_mv") || al_equal(rtName, "rt_w1d_hash_seed"))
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
      case 17n:
      {
        return (
          al_equal(rtName, "rt_b_char_code_at") ||
          (
            al_equal(rtName, "rt_b_string_eq_at") ||
            (
              al_equal(rtName, "rt_b_bytes_u32_at") ||
              (
                al_equal(rtName, "rt_val_to_raw_i64") ||
                (
                  al_equal(rtName, "rt_f64_from_i64_u") ||
                  (al_equal(rtName, "rt_w1d_in_nursery") || al_equal(rtName, "rt_ffi_memcpy_raw"))
                )
              )
            )
          )
        );
      }
      case 18n:
      {
        return (
          al_equal(rtName, "rt_b_string_length") ||
          (
            al_equal(rtName, "rt_b_bytes_skip_ws") ||
            (
              al_equal(rtName, "rt_arena_unwind_to") ||
              (
                al_equal(rtName, "rt_b_recv_deadline") ||
                (al_equal(rtName, "rt_b_f64_vec_sum_u") || al_equal(rtName, "rt_b_f64_vec_dot_u"))
              )
            )
          )
        );
      }
      case 19n:
      {
        return (
          al_equal(rtName, "rt_b_recv_stash_put") ||
          (
            al_equal(rtName, "rt_b_shm_ring_close") ||
            (al_equal(rtName, "rt_w1d_vec_writable") || al_equal(rtName, "rt_b_map_get_id_sub"))
          )
        );
      }
      case 20n:
      {
        return (
          al_equal(rtName, "rt_map_get_str_range") ||
          (
            al_equal(rtName, "rt_b_map_get_sym_raw") ||
            (
              al_equal(rtName, "rt_b_map_has_sym_raw") ||
              (
                al_equal(rtName, "rt_b_map_get_str_sub") ||
                (
                  al_equal(rtName, "rt_b_bytes_find_byte") ||
                  (
                    al_equal(rtName, "rt_b_recv_stash_take") ||
                    (al_equal(rtName, "rt_b_shm_ring_attach") || al_equal(rtName, "rt_sha1_blocks_shani"))
                  )
                )
              )
            )
          )
        );
      }
      case 22n:
      {
        return al_equal(rtName, "rt_sha256_blocks_shani");
      }
      case 24n:
      {
        return al_equal(rtName, "rt_arena_unwind_to_depth");
      }
      case 25n:
      {
        return al_equal(rtName, "rt_b_bytes_find_non_ascii");
      }
      case 28n:
      {
        return al_equal(rtName, "rt_b_bytes_find_html_special");
      }
      default:
      {
        return null;
      }
    }
  }
}

/** Length-bucketed O(1) lookup table for all fixed-arity AArch64 runtime helpers (0, 1, 2, 3, 4, or 7 args; -1 if unknown). */
export function xaBeA64RtFixedArity1(rtName: unknown): unknown {
  if (al_truthy(xaWordRtArity2P(rtName))) {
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
  } else {
    switch (al_len(rtName)) {
      case 6n:
      {
        if (al_equal(rtName, "rt_neg")) {
          return 1n;
        } else if (al_equal(rtName, "rt_cmp")) {
          return 2n;
        } else {
          return -1n;
        }
      }
      case 7n:
      {
        if ((al_equal(rtName, "rt_add2") ||
          al_equal(rtName, "rt_b_at") ||
          al_equal(rtName, "rt_b_eq") ||
          al_equal(rtName, "rt_b_ge") ||
          al_equal(rtName, "rt_b_gt") ||
          al_equal(rtName, "rt_b_le") ||
          al_equal(rtName, "rt_b_lt") ||
          al_equal(rtName, "rt_div2") ||
          al_equal(rtName, "rt_mod2") ||
          al_equal(rtName, "rt_mul2") ||
          al_equal(rtName, "rt_sub2"))) {
          return 2n;
        } else {
          return -1n;
        }
      }
      case 8n:
      {
        if ((al_equal(rtName, "rt_alloc") ||
          al_equal(rtName, "rt_b_car") ||
          al_equal(rtName, "rt_b_cdr") ||
          al_equal(rtName, "rt_b_f64") ||
          al_equal(rtName, "rt_b_int") ||
          al_equal(rtName, "rt_b_len") ||
          al_equal(rtName, "rt_b_not") ||
          al_equal(rtName, "rt_b_str") ||
          al_equal(rtName, "rt_b_sym"))) {
          return 1n;
        } else if ((al_equal(rtName, "rt_b_elt") || al_equal(rtName, "rt_b_nth") || al_equal(rtName, "rt_cmp_i"))) {
          return 2n;
        } else if (al_equal(rtName, "rt_b_put")) {
          return 3n;
        } else {
          return -1n;
        }
      }
      case 9n:
      {
        if ((al_equal(rtName, "rt_b_recv") || al_equal(rtName, "rt_b_self"))) {
          return 0n;
        } else if ((al_equal(rtName, "rt_b_caar") ||
          al_equal(rtName, "rt_b_cadr") ||
          al_equal(rtName, "rt_b_cdar") ||
          al_equal(rtName, "rt_b_cddr") ||
          al_equal(rtName, "rt_b_f64p") ||
          al_equal(rtName, "rt_b_mapp") ||
          al_equal(rtName, "rt_b_null") ||
          al_equal(rtName, "rt_b_pidp") ||
          al_equal(rtName, "rt_b_vecp"))) {
          return 1n;
        } else if ((al_equal(rtName, "rt_b_cons") ||
          al_equal(rtName, "rt_b_fxor") ||
          al_equal(rtName, "rt_b_pmap") ||
          al_equal(rtName, "rt_b_send"))) {
          return 2n;
        } else {
          return -1n;
        }
      }
      case 10n:
      {
        if ((al_equal(rtName, "rt_b_force") ||
          al_equal(rtName, "rt_b_pairp") ||
          al_equal(rtName, "rt_f64_box"))) {
          return 1n;
        } else if ((al_equal(rtName, "rt_b_assoc") ||
          al_equal(rtName, "rt_b_equal") ||
          al_equal(rtName, "rt_b_fx_eq") ||
          al_equal(rtName, "rt_b_fx_ge") ||
          al_equal(rtName, "rt_b_fx_gt") ||
          al_equal(rtName, "rt_b_fx_le") ||
          al_equal(rtName, "rt_b_fx_lt") ||
          al_equal(rtName, "rt_b_fxand") ||
          al_equal(rtName, "rt_b_fxshl") ||
          al_equal(rtName, "rt_b_fxshr") ||
          al_equal(rtName, "rt_b_fxxor") ||
          al_equal(rtName, "rt_b_spawn"))) {
          return 2n;
        } else if (al_equal(rtName, "rt_b_slice")) {
          return 3n;
        } else if (al_equal(rtName, "rt_b_pfold")) {
          return 4n;
        } else {
          return -1n;
        }
      }
      case 11n:
      {
        if ((al_equal(rtName, "rt_b_future") ||
          al_equal(rtName, "rt_b_length") ||
          al_equal(rtName, "rt_b_sha256") ||
          al_equal(rtName, "rt_b_slicep") ||
          al_equal(rtName, "rt_b_xa_try"))) {
          return 1n;
        } else if ((al_equal(rtName, "rt_b_f64_eq") ||
          al_equal(rtName, "rt_b_f64_gt") ||
          al_equal(rtName, "rt_b_f64_lt") ||
          al_equal(rtName, "rt_b_fx_add") ||
          al_equal(rtName, "rt_b_fx_div") ||
          al_equal(rtName, "rt_b_fx_mod") ||
          al_equal(rtName, "rt_b_fx_mul") ||
          al_equal(rtName, "rt_b_fx_sub") ||
          al_equal(rtName, "rt_b_member") ||
          al_equal(rtName, "rt_b_num_eq") ||
          al_equal(rtName, "rt_rem_slot"))) {
          return 2n;
        } else if (al_equal(rtName, "rt_call_clo")) {
          return 3n;
        } else {
          return -1n;
        }
      }
      case 12n:
      {
        if ((al_equal(rtName, "rt_b_f64_i64") ||
          al_equal(rtName, "rt_b_futurep") ||
          al_equal(rtName, "rt_b_map_len") ||
          al_equal(rtName, "rt_b_monitor") ||
          al_equal(rtName, "rt_b_numberp") ||
          al_equal(rtName, "rt_b_par_run") ||
          al_equal(rtName, "rt_b_reverse") ||
          al_equal(rtName, "rt_b_stringp") ||
          al_equal(rtName, "rt_b_symbolp") ||
          al_equal(rtName, "rt_b_u8_vecp") ||
          al_equal(rtName, "rt_b_vec_len") ||
          al_equal(rtName, "rt_f64_unbox"))) {
          return 1n;
        } else if ((al_equal(rtName, "rt_b_f64_add") ||
          al_equal(rtName, "rt_b_f64_div") ||
          al_equal(rtName, "rt_b_f64_mul") ||
          al_equal(rtName, "rt_b_f64_sub") ||
          al_equal(rtName, "rt_b_map_del") ||
          al_equal(rtName, "rt_b_map_get") ||
          al_equal(rtName, "rt_b_map_has") ||
          al_equal(rtName, "rt_b_vec_ref") ||
          al_equal(rtName, "rt_vref_f64s") ||
          al_equal(rtName, "rt_vref_i64s") ||
          al_equal(rtName, "rt_add2_fold") ||
          al_equal(rtName, "rt_sub2_fold") ||
          al_equal(rtName, "rt_mul2_fold"))) {
          return 2n;
        } else if ((al_equal(rtName, "rt_b_map_put") ||
          al_equal(rtName, "rt_b_vec_set") ||
          al_equal(rtName, "rt_slice_chk") ||
          al_equal(rtName, "rt_crc32c_hw"))) {
          return 3n;
        } else if (al_equal(rtName, "rt_alloc_clo")) {
          return 4n;
        } else {
          return -1n;
        }
      }
      case 13n:
      {
        if ((al_equal(rtName, "rt_b_cli_args") ||
          al_equal(rtName, "rt_b_make_map") ||
          al_equal(rtName, "rt_b_sys_argv") ||
          al_equal(rtName, "rt_err_u8_rng"))) {
          return 0n;
        } else if ((al_equal(rtName, "rt_arena_exit") ||
          al_equal(rtName, "rt_b_f32_vecp") ||
          al_equal(rtName, "rt_b_f64_sqrt") ||
          al_equal(rtName, "rt_b_f64_floor") ||
          al_equal(rtName, "rt_b_f64_ceil") ||
          al_equal(rtName, "rt_b_f64_trunc") ||
          al_equal(rtName, "rt_b_f64_vecp") ||
          al_equal(rtName, "rt_b_i32_vecp") ||
          al_equal(rtName, "rt_b_i64_vecp") ||
          al_equal(rtName, "rt_b_map_keys") ||
          al_equal(rtName, "rt_b_sys_stat") ||
          al_equal(rtName, "rt_i64_to_val") ||
          al_equal(rtName, "rt_sb_longjmp") ||
          al_equal(rtName, "rt_u64_to_val") ||
          al_equal(rtName, "rt_val_to_i64"))) {
          return 1n;
        } else if ((al_equal(rtName, "rt_b_make_pid") ||
          al_equal(rtName, "rt_b_pmap_vec") ||
          al_equal(rtName, "rt_b_slice_eq") ||
          al_equal(rtName, "rt_b_sys_exec") ||
          al_equal(rtName, "rt_equal_bool"))) {
          return 2n;
        } else if ((al_equal(rtName, "rt_b_map_fold") || al_equal(rtName, "rt_ryu_format"))) {
          return 3n;
        } else {
          return -1n;
        }
      }
      case 14n:
      {
        if ((al_equal(rtName, "rt_arena_enter") ||
          al_equal(rtName, "rt_b_read_line") ||
          al_equal(rtName, "rt_err_i32_rng"))) {
          return 0n;
        } else if ((al_equal(rtName, "rt_b_bytes_u32") ||
          al_equal(rtName, "rt_b_bytes_u64") ||
          al_equal(rtName, "rt_b_char_code") ||
          al_equal(rtName, "rt_b_functionp") ||
          al_equal(rtName, "rt_b_mmap_file") ||
          al_equal(rtName, "rt_b_print_str") ||
          al_equal(rtName, "rt_b_proc_wait") ||
          al_equal(rtName, "rt_b_read_file") ||
          al_equal(rtName, "rt_b_slice_len") ||
          al_equal(rtName, "rt_b_sys_lstat") ||
          al_equal(rtName, "rt_b_sys_mkdir"))) {
          return 1n;
        } else if ((al_equal(rtName, "rt_b_map_merge") ||
          al_equal(rtName, "rt_b_slice_ref") ||
          al_equal(rtName, "rt_cstr_to_num") ||
          al_equal(rtName, "rt_str_append2"))) {
          return 2n;
        } else if (al_equal(rtName, "rt_b_substring")) {
          return 3n;
        } else {
          return -1n;
        }
      }
      case 15n:
      {
        if (al_equal(rtName, "rt_b_sys_getcwd")) {
          return 0n;
        } else if ((al_equal(rtName, "rt_b_bytes_byte") ||
          al_equal(rtName, "rt_b_f64_to_int") ||
          al_equal(rtName, "rt_b_f64_to_str") ||
          al_equal(rtName, "rt_b_parse_lisp") ||
          al_equal(rtName, "rt_b_proc_spawn") ||
          al_equal(rtName, "rt_b_sys_unlink") ||
          al_equal(rtName, "rt_b_u8_vec_len") ||
          al_equal(rtName, "rt_b_u8_vec_sum") ||
          al_equal(rtName, "rt_b_unix_close") ||
          al_equal(rtName, "rt_f64_box_slow") ||
          al_equal(rtName, "rt_fbip_reverse"))) {
          return 1n;
        } else if ((al_equal(rtName, "rt_b_proc_write") ||
          al_equal(rtName, "rt_b_string_ref") ||
          al_equal(rtName, "rt_b_sys_rename") ||
          al_equal(rtName, "rt_b_u8_vec_ref") ||
          al_equal(rtName, "rt_b_unix_write") ||
          al_equal(rtName, "rt_b_write_file") ||
          al_equal(rtName, "rt_call_clo_vec"))) {
          return 2n;
        } else if ((al_equal(rtName, "rt_b_u8_vec_set") ||
          al_equal(rtName, "rt_fbip_map_put") ||
          al_equal(rtName, "rt_fbip_vec_set"))) {
          return 3n;
        } else if ((al_equal(rtName, "rt_clone_thread") || al_equal(rtName, "rt_str_range_eq"))) {
          return 4n;
        } else {
          return -1n;
        }
      }
      case 16n:
      {
        if ((al_equal(rtName, "rt_arena_exit_mv") ||
          al_equal(rtName, "rt_b_sys_time_ns") ||
          al_equal(rtName, "rt_ffi_state_get"))) {
          return 0n;
        } else if ((al_equal(rtName, "rt_b_f32_vec_len") ||
          al_equal(rtName, "rt_b_f32_vec_sum") ||
          al_equal(rtName, "rt_b_f64_vec_len") ||
          al_equal(rtName, "rt_b_f64_vec_sum") ||
          al_equal(rtName, "rt_b_format_sexp") ||
          al_equal(rtName, "rt_b_i32_vec_len") ||
          al_equal(rtName, "rt_b_i32_vec_sum") ||
          al_equal(rtName, "rt_b_i64_vec_len") ||
          al_equal(rtName, "rt_b_i64_vec_sum") ||
          al_equal(rtName, "rt_b_sys_readdir") ||
          al_equal(rtName, "rt_b_unix_accept") ||
          al_equal(rtName, "rt_b_unix_listen") ||
          al_equal(rtName, "rt_ffi_state_set") ||
          al_equal(rtName, "rt_unwind_return"))) {
          return 1n;
        } else if ((al_equal(rtName, "rt_b_append_file") ||
          al_equal(rtName, "rt_b_f32_vec_add") ||
          al_equal(rtName, "rt_b_f32_vec_dot") ||
          al_equal(rtName, "rt_b_f32_vec_ref") ||
          al_equal(rtName, "rt_b_f64_vec_add") ||
          al_equal(rtName, "rt_b_f64_vec_dot") ||
          al_equal(rtName, "rt_b_f64_vec_mul") ||
          al_equal(rtName, "rt_b_f64_vec_ref") ||
          al_equal(rtName, "rt_b_hmac_sha256") ||
          al_equal(rtName, "rt_b_i32_vec_add") ||
          al_equal(rtName, "rt_b_i32_vec_dot") ||
          al_equal(rtName, "rt_b_i32_vec_ref") ||
          al_equal(rtName, "rt_b_i64_vec_ref") ||
          al_equal(rtName, "rt_b_map_get_raw") ||
          al_equal(rtName, "rt_b_map_has_raw") ||
          al_equal(rtName, "rt_b_node_listen") ||
          al_equal(rtName, "rt_b_string_join") ||
          al_equal(rtName, "rt_b_u8_vec_make"))) {
          return 2n;
        } else if ((al_equal(rtName, "rt_b_f32_vec_set") ||
          al_equal(rtName, "rt_b_f64_vec_set") ||
          al_equal(rtName, "rt_b_i32_vec_set") ||
          al_equal(rtName, "rt_b_i64_vec_set") ||
          al_equal(rtName, "rt_b_string_find") ||
          al_equal(rtName, "rt_b_u8_vec_find") ||
          al_equal(rtName, "rt_b_xa_jit_call"))) {
          return 3n;
        } else {
          return -1n;
        }
      }
      default:
      {
        return xaBeA64RtFixedArity1G2(rtName);
      }
    }
  }
}

/**
 * Dispatch group 2 of `xa-be-a64-rt-fixed-arity-1` covering the `17` through `28` arms, split out to
 * respect the function size cap; it also holds the original fallback.
 */
// local
function xaBeA64RtFixedArity1G2(rtName: unknown): unknown {
  switch (al_len(rtName)) {
    case 17n:
    {
      if ((al_equal(rtName, "rt_b_bytes_concat") ||
        al_equal(rtName, "rt_b_recv_timeout") ||
        al_equal(rtName, "rt_b_sys_readlink") ||
        al_equal(rtName, "rt_b_unix_connect") ||
        al_equal(rtName, "rt_b_write_stdout") ||
        al_equal(rtName, "rt_f64_from_i64_u") ||
        al_equal(rtName, "rt_f64_to_str_raw") ||
        al_equal(rtName, "rt_ffi_handle_new") ||
        al_equal(rtName, "rt_ffi_handle_get") ||
        al_equal(rtName, "rt_val_to_raw_i64"))) {
        return 1n;
      } else if ((al_equal(rtName, "rt_b_bytes_i64_at") ||
        al_equal(rtName, "rt_b_bytes_u32_at") ||
        al_equal(rtName, "rt_b_bytes_u64_at") ||
        al_equal(rtName, "rt_b_char_code_at") ||
        al_equal(rtName, "rt_b_f32_vec_make") ||
        al_equal(rtName, "rt_b_i32_vec_make") ||
        al_equal(rtName, "rt_b_i64_vec_make") ||
        al_equal(rtName, "rt_ffi_handle_set") ||
        al_equal(rtName, "rt_ffi_handle_put"))) {
        return 2n;
      } else if ((al_equal(rtName, "rt_b_f64_vec_axpy") ||
        al_equal(rtName, "rt_b_node_connect") ||
        al_equal(rtName, "rt_b_string_eq_at"))) {
        return 3n;
      } else {
        return -1n;
      }
    }
    case 18n:
    {
      if ((al_equal(rtName, "rt_b_print_err_str") ||
        al_equal(rtName, "rt_b_recv_deadline") ||
        al_equal(rtName, "rt_b_recv_mbox_raw") ||
        al_equal(rtName, "rt_b_string_length") ||
        al_equal(rtName, "rt_b_f64_vec_sum_u") ||
        al_equal(rtName, "rt_ffi_handle_free") ||
        al_equal(rtName, "rt_ffi_handle_take"))) {
        return 1n;
      } else if ((al_equal(rtName, "rt_arena_unwind_to") ||
        al_equal(rtName, "rt_b_bytes_skip_ws") ||
        al_equal(rtName, "rt_b_f32_vec_scale") ||
        al_equal(rtName, "rt_b_f64_vec_scale") ||
        al_equal(rtName, "rt_b_write_elf_raw") ||
        al_equal(rtName, "rt_b_f64_vec_dot_u"))) {
        return 2n;
      } else if (al_equal(rtName, "rt_b_shm_ring_call")) {
        return 3n;
      } else {
        return -1n;
      }
    }
    case 19n:
    {
      if ((al_equal(rtName, "rt_b_format_program") ||
        al_equal(rtName, "rt_b_map_from_pairs") ||
        al_equal(rtName, "rt_b_proc_read_line") ||
        al_equal(rtName, "rt_b_recv_stash_put") ||
        al_equal(rtName, "rt_b_shm_ring_close") ||
        al_equal(rtName, "rt_b_unix_read_line"))) {
        return 1n;
      } else if ((al_equal(rtName, "rt_str_range_to_str") ||
        al_equal(rtName, "rt_str_range_to_sym") ||
        al_equal(rtName, "rt_b_map_get_id_sub"))) {
        return 3n;
      } else if (al_equal(rtName, "rt_jit_invoke_tramp")) {
        return 7n;
      } else if (al_equal(rtName, "rt_b_f64_vec_axpy_u")) {
        return 2n;
      } else {
        return -1n;
      }
    }
    case 20n:
    {
      if (al_equal(rtName, "rt_b_recv_stash_take")) {
        return 0n;
      } else if ((al_equal(rtName, "rt_b_shm_ring_attach") ||
        al_equal(rtName, "rt_b_slice_to_string") ||
        al_equal(rtName, "rt_b_slice_to_symbol") ||
        al_equal(rtName, "rt_b_string_downcase") ||
        al_equal(rtName, "rt_b_f64_vec_scale_u") ||
        al_equal(rtName, "rt_ffi_handle_poison"))) {
        return 1n;
      } else if ((al_equal(rtName, "rt_b_bytes_scan_atom") ||
        al_equal(rtName, "rt_b_map_get_sym_raw") ||
        al_equal(rtName, "rt_b_map_has_sym_raw") ||
        al_equal(rtName, "rt_ffi_cbytes_to_val"))) {
        return 2n;
      } else if ((al_equal(rtName, "rt_b_bytes_find_byte") ||
        al_equal(rtName, "rt_b_bytes_patch_u32") ||
        al_equal(rtName, "rt_b_map_get_str_sub") ||
        al_equal(rtName, "rt_ffi_f64_dot_ptr_u") ||
        al_equal(rtName, "rt_sha1_blocks_shani"))) {
        return 3n;
      } else if (al_equal(rtName, "rt_map_get_str_range")) {
        return 4n;
      } else {
        return -1n;
      }
    }
    case 21n:
    {
      if (al_equal(rtName, "rt_b_sys_wall_seconds")) {
        return 0n;
      } else if ((al_equal(rtName, "rt_b_number_to_string") ||
        al_equal(rtName, "rt_b_string_to_number") ||
        al_equal(rtName, "rt_b_string_to_symbol") ||
        al_equal(rtName, "rt_b_symbol_to_string") ||
        al_equal(rtName, "rt_b_u8_vec_from_list") ||
        al_equal(rtName, "rt_ffi_handle_valid_p"))) {
        return 1n;
      } else if (al_equal(rtName, "rt_b_bytes_write_file")) {
        return 3n;
      } else {
        return -1n;
      }
    }
    case 22n:
    {
      if ((al_equal(rtName, "rt_b_f32_vec_from_list") ||
        al_equal(rtName, "rt_b_f64_vec_from_list") ||
        al_equal(rtName, "rt_b_i32_vec_from_list") ||
        al_equal(rtName, "rt_b_i64_vec_from_list"))) {
        return 1n;
      } else if (al_equal(rtName, "rt_fbip_f64_vec_axpy_u")) {
        return 2n;
      } else if (al_equal(rtName, "rt_sha256_blocks_shani")) {
        return 3n;
      } else {
        return -1n;
      }
    }
    case 23n:
    {
      if (al_equal(rtName, "rt_b_unix_write_bounded")) {
        return 3n;
      } else if (al_equal(rtName, "rt_ffi_cmutbytes_to_val")) {
        return 2n;
      } else {
        return -1n;
      }
    }
    case 24n:
    {
      if (al_equal(rtName, "rt_arena_unwind_to_depth")) {
        return 2n;
      } else {
        return -1n;
      }
    }
    case 25n:
    {
      if (al_equal(rtName, "rt_b_bytes_find_non_ascii")) {
        return 2n;
      } else {
        return -1n;
      }
    }
    case 27n:
    {
      if (al_equal(rtName, "rt_b_unix_read_line_bounded")) {
        return 3n;
      } else {
        return -1n;
      }
    }
    case 28n:
    {
      if (al_equal(rtName, "rt_b_bytes_find_html_special")) {
        return 2n;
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

/** Legacy alias forwarding to O(1) length-bucketed `xa-be-a64-rt-fixed-arity-1`. */
export function xaBeA64RtFixedArity2(rtName: unknown): unknown {
  return xaBeA64RtFixedArity1(rtName);
}

/** Build the AArch64 runtime ABI descriptor `(name arity variadic-p gc-p clobbers kind)`. */
export function xaBeA64RtAbi(rtName: unknown): unknown {
  const varP = xaBeA64RtVariadicP(rtName);
  const arity = (al_truthy(varP) ? -1n : xaBeA64RtFixedArity1(rtName));
  const gcP = al_bool((!al_truthy(xaBeA64RtNogcP(rtName))));
  const clobs = xaBeA64CClobbers();
  const kind = (al_truthy(varP) ? sym("variadic") : sym("fixed"));
  return [rtName, arity, varP, gcP, clobs, kind];
}

/** Map an AArch64 GPR name (`"x0"`..`"x30"`, `"sp"`) to register number 0..31, or -1. */
export function xaBeA64GprId(rname: unknown): unknown {
  if ((!stringp(rname))) {
    return -1n;
  } else {
    const n = al_len(rname);
    if ((n === 2n)) {
      const c0 = al_at(rname, 0n);
      const c1 = al_at(rname, 1n);
      if (((c0 === 120n) && (c1 >= 48n) && (c1 <= 57n))) {
        return al_wrap((c1 - 48n));
      } else if (((c0 === 115n) && (c1 === 112n))) {
        return 31n;
      } else {
        return -1n;
      }
    } else if (((n === 3n) && (al_at(rname, 0n) === 120n))) {
      const c1 = al_at(rname, 1n);
      const c2 = al_at(rname, 2n);
      if (((c1 === 49n) && (c2 >= 48n) && (c2 <= 57n))) {
        return al_wrap((10n + al_wrap((c2 - 48n))));
      } else if (((c1 === 50n) && (c2 >= 48n) && (c2 <= 57n))) {
        return al_wrap((20n + al_wrap((c2 - 48n))));
      } else if (((c1 === 51n) && (c2 === 48n))) {
        return 30n;
      } else {
        return -1n;
      }
    } else {
      return -1n;
    }
  }
}

/** Map an AArch64 FP/SIMD register name (`"d0"`..`"d31"`) to register number 0..31, or -1. */
export function xaBeA64FprId(rname: unknown): unknown {
  if ((!stringp(rname))) {
    return -1n;
  } else {
    const n = al_len(rname);
    if (((n === 2n) && (al_at(rname, 0n) === 100n))) {
      const c1 = al_at(rname, 1n);
      if (((c1 >= 48n) && (c1 <= 57n))) {
        return al_wrap((c1 - 48n));
      } else {
        return -1n;
      }
    } else if (((n === 3n) && (al_at(rname, 0n) === 100n))) {
      const c1 = al_at(rname, 1n);
      const c2 = al_at(rname, 2n);
      if (((c1 === 49n) && (c2 >= 48n) && (c2 <= 57n))) {
        return al_wrap((10n + al_wrap((c2 - 48n))));
      } else if (((c1 === 50n) && (c2 >= 48n) && (c2 <= 57n))) {
        return al_wrap((20n + al_wrap((c2 - 48n))));
      } else if (((c1 === 51n) && ((c2 === 48n) || (c2 === 49n)))) {
        return al_wrap((30n + al_wrap((c2 - 48n))));
      } else {
        return -1n;
      }
    } else {
      return -1n;
    }
  }
}

/**
 * Frame descriptor (28-element vector, indices 0..27):
 * (vec 'a64-frame counted-p frameless-p n-gc-ra max-stage-slots n-tot
 *      stage-start saved-roots saved-raw-offs saved-rawsave-offs saved-fpsave-offs
 *      raw-off-map tmp0-off tmp1-off tmp2-off tmp3-off total-below vrep-m has-simd live-m
 *      prof-fid prof-off alloca-base alloca-map pos-after-prof xloc-map tier2-out-bytes csp-call-sites)
 * Frame accessor: whether the prologue writes a GC-scanned slot count at `[x29 - 8]`.
 */
export function xaBeA64FrCountedP(fr: unknown): unknown {
  return al_at(fr, 1n);
}

/** Frame accessor: whether the leaf function omits `stp x29, x30` and stack frame allocation. */
export function xaBeA64FrFramelessP(fr: unknown): unknown {
  return al_at(fr, 2n);
}

/** Frame accessor: number of RA-allocated GC spill slots plus saved callee-root slots. */
export function xaBeA64FrNGcRa(fr: unknown): unknown {
  return al_at(fr, 3n);
}

/** Frame accessor: peak GC-rooted staging slots needed for variadic/closure calls, closures, or arena exits. */
export function xaBeA64FrMaxStage(fr: unknown): unknown {
  return al_at(fr, 4n);
}

/** Frame accessor: total GC-scanned slots below `[x29 - 8]`, padded so `(1 + n-tot)` is even for 16B alignment. */
export function xaBeA64FrNTot(fr: unknown): unknown {
  return al_at(fr, 5n);
}

/** Frame accessor: starting GC-slot index of the reusable call/closure staging area. */
export function xaBeA64FrStageStart(fr: unknown): unknown {
  return al_at(fr, 6n);
}

/** Frame accessor: callee-saved GC-root GPR names (`x19..x22`) preserved by this function. */
export function xaBeA64FrSavedRoots(fr: unknown): unknown {
  return al_at(fr, 7n);
}

/** Frame accessor: `(reg . fp-off)` save offsets for callee-saved root GPRs in uncounted frames. */
export function xaBeA64FrSavedRawOffs(fr: unknown): unknown {
  return al_at(fr, 8n);
}

/** Frame accessor: `(reg . fp-off)` save offsets for raw callee-saved GPRs (`x23..x25`). */
export function xaBeA64FrSavedRawsave(fr: unknown): unknown {
  return al_at(fr, 9n);
}

/** Frame accessor: `(reg . fp-off)` save offsets for callee-saved FP registers (`d8..d15`). */
export function xaBeA64FrSavedFpsave(fr: unknown): unknown {
  return al_at(fr, 10n);
}

/** Frame accessor: map from RA raw/SIMD spill slot index to negative `x29` byte offset. */
export function xaBeA64FrRawMap(fr: unknown): unknown {
  return al_at(fr, 11n);
}

/** Frame accessor: negative `x29` offset of 16B-aligned backend scratch slot tmp0. */
export function xaBeA64FrTmp0(fr: unknown): unknown {
  return al_at(fr, 12n);
}

/** Frame accessor: negative `x29` offset of 16B-aligned backend scratch slot tmp1. */
export function xaBeA64FrTmp1(fr: unknown): unknown {
  return al_at(fr, 13n);
}

/** Frame accessor: negative `x29` offset of 16B-aligned backend scratch slot tmp2. */
export function xaBeA64FrTmp2(fr: unknown): unknown {
  return al_at(fr, 14n);
}

/** Frame accessor: negative `x29` offset of 16B-aligned backend scratch slot tmp3. */
export function xaBeA64FrTmp3(fr: unknown): unknown {
  return al_at(fr, 15n);
}

/** Frame accessor: total 16B-aligned bytes subtracted from `sp` below saved `(x29, x30)`. */
export function xaBeA64FrTotBelow(fr: unknown): unknown {
  return al_at(fr, 16n);
}

/** Frame accessor: map from vreg id to normalized representation (`"val"`, `"f64"`, `"simd"`, etc.). */
export function xaBeA64FrVrepM(fr: unknown): unknown {
  return al_at(fr, 17n);
}

/** Frame accessor: whether any vreg uses 128-bit SIMD, forcing 16-byte Q-register saves/moves. */
export function xaBeA64FrHasSimd(fr: unknown): unknown {
  return al_at(fr, 18n);
}

/** Frame accessor: lookup set of live vreg ids used to elide stores to dead parameters/destinations. */
export function xaBeA64FrLiveM(fr: unknown): unknown {
  return al_at(fr, 19n);
}

/** Frame accessor: profiler function id from `(prof-fid N)`, or nil when unprofiled. */
export function xaBeA64FrProfFid(fr: unknown): unknown {
  return al_at(fr, 20n);
}

/** Frame accessor: negative `x29` offset of the 8-byte `CNTVCT_EL0` entry timestamp slot. */
export function xaBeA64FrProfOff(fr: unknown): unknown {
  return al_at(fr, 21n);
}

/** Frame accessor: lowest negative `x29` offset anchoring `l.alloca` raw stack buffers. */
export function xaBeA64FrAllocaBase(fr: unknown): unknown {
  return al_at(fr, 22n);
}

/** Frame accessor: map from `l.alloca` destination vreg name to offset relative to `alloca-base`. */
export function xaBeA64FrAllocaMap(fr: unknown): unknown {
  return al_at(fr, 23n);
}

/** Frame accessor: byte offset below `x29` immediately after spills and optional profiler slot. */
export function xaBeA64FrPosAfterProf(fr: unknown): unknown {
  return al_at(fr, 24n);
}

/** Frame accessor: pre-resolved `vname -> xloc` operand map built once per function. */
export function xaBeA64FrXlocMap(fr: unknown): unknown {
  return al_at(fr, 25n);
}

/**
 * Frame accessor: bytes of the Tier-2 outgoing argument area reserved below the frame (0 for hand-built frames), so
 * frame trimming never shrinks it.
 */
export function xaBeA64FrTier2OutBytes(fr: unknown): unknown {
  if ((al_len(fr) > 26n)) {
    return al_at(fr, 26n);
  } else {
    return 0n;
  }
}

/**
 * Frame accessor: the cold-safepoint call sites `((ins . saves) ...)` of xa-be-a64-csp-call-sites (nil for hand-built
 * frames, which hold no cold-safepoint call).
 */
export function xaBeA64FrCspCallSites(fr: unknown): unknown {
  if ((al_len(fr) > 27n)) {
    return al_at(fr, 27n);
  } else {
    return null;
  }
}

/** Test whether an AIR attribute list has a truthy flag (bare attribute or `(key val)`). */
export function xaBeA64AttrFlagP(attrs: unknown, key: unknown): unknown {
  const h = xaAirVGetAttr(attrs, key);
  if ((h === null)) {
    return xaAirVHasAttrP(attrs, key);
  } else {
    return al_bool((!(tail(h) === null)));
  }
}

/** Validate that all switch arms have fixnum-sized integer keys and compute their `[min, max]` range. */
export function xaBeA64SwitchJtblScan(arms: unknown, mn: unknown, mx: unknown, n: unknown): unknown {
  if ((arms === null)) {
    return [n, mn, mx];
  } else {
    const key = xaAirVOpArg1(head(arms));
    if (((!numberp(key)) || f64p(key) || (!al_truthy(xaBeA64FixnumFits(key))))) {
      return null;
    } else {
      const nmn = (((mn === null) || (key < mn)) ? key : mn);
      const nmx = (((mx === null) || (key > mx)) ? key : mx);
      return xaBeA64SwitchJtblScan(tail(arms), nmn, nmx, al_wrap((n + 1n)));
    }
  }
}

/** Jump-table metadata of a switch in air-fn, or nil for a small switch of a `leaf-nojt` clone (compare chain instead). */
export function xaBeA64SwitchJtblInfoFn(airFn: unknown, args: unknown, valtbl: unknown): unknown {
  return xaBeLeafNojtJinfo(xaBeLeafNojtP(airFn), xaBeA64SwitchJtblInfo(args, valtbl));
}

/**
 * Check if a switch qualifies for dense jump-table dispatch (>=4 integer arms, span <= 256, dense)
 * and return its jump-table metadata.
 */
export function xaBeA64SwitchJtblInfo(args: unknown, valtbl: unknown): unknown {
  if ((!pairp(args))) {
    return null;
  } else {
    const opScrut = head(args);
    const sty = xaAirVOpType(opScrut, valtbl);
    const scrutValP = xaAirVTypeIsP(sty, "val");
    const revRest = reverse(tail(args));
    const defBref = head(revRest);
    const arms = reverse(tail(revRest));
    const sc = xaBeA64SwitchJtblScan(arms, null, null, 0n);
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

/** Find the maximum raw spill slot index across allocated vregs and mark which indices are 16B SIMD slots. */
export function xaBeA64ScanRawSlots(vregs: unknown, i: unknown, n: unknown, locMap: unknown, simdM: unknown, maxIdx: unknown): unknown {
  if ((i >= n)) {
    return cons(simdM, maxIdx);
  } else {
    const vr = al_vec_ref(vregs, i);
    const vid = xaAirRaVregId(vr);
    const rep = xaAirRaVregRep(vr);
    const loc = xaBeA64RaLoc(locMap, vid);
    if (((!(loc === null)) && al_truthy(xaAirRaRawSlotP(loc)))) {
      const sidx = nth(1n, loc);
      const nmax = ((sidx > maxIdx) ? sidx : maxIdx);
      const nsm = (al_equal(rep, "simd") ? mapPut(simdM, sidx, true) : simdM);
      return xaBeA64ScanRawSlots(vregs, al_wrap((i + 1n)), n, locMap, nsm, nmax);
    } else {
      return xaBeA64ScanRawSlots(vregs, al_wrap((i + 1n)), n, locMap, simdM, maxIdx);
    }
  }
}

/** Detect whether any MIR vreg has `"simd"` representation so FPR moves preserve all 128 bits. */
export function xaBeA64VregsHasSimdP(vregs: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_equal(xaAirRaVregRep(al_vec_ref(vregs, i)), "simd")) {
    return true;
  } else {
    return xaBeA64VregsHasSimdP(vregs, al_wrap((i + 1n)), n);
  }
}

/** Partition raw spill slot indices 0..max into 16-byte SIMD slots and 8-byte scalar slots. */
export function xaBeA64SplitRawSlots(i: bigint, maxIdx: bigint, simdM: unknown, s16Acc: XaBeA64I64List, s8Acc: XaBeA64I64List): [XaBeA64I64List, XaBeA64I64List] {
  if ((i > maxIdx)) {
    return cons(reverse(s16Acc), reverse(s8Acc));
  } else if (simdM.has(i)) {
    return xaBeA64SplitRawSlots(al_wrap((i + 1n)), maxIdx, simdM, cons(i, s16Acc), s8Acc);
  } else {
    return xaBeA64SplitRawSlots(al_wrap((i + 1n)), maxIdx, simdM, s16Acc, cons(i, s8Acc));
  }
}

/** Assign 16-byte-aligned negative `x29` offsets to SIMD spill slots. */
export function xaBeA64Map16bSlots(slots: XaBeA64I64List, basePos: bigint, m: XaBeA64SlotMap): XaBeA64SlotMap {
  if ((slots === null)) {
    return m;
  } else {
    const npos = al_wrap((basePos + 16n));
    return xaBeA64Map16bSlots(tail(slots), npos, mapPut(m, head(slots), al_wrap((0n - npos))));
  }
}

/** Assign 8-byte negative `x29` offsets to scalar raw spill slots. */
export function xaBeA64Map8bSlots(slots: XaBeA64I64List, basePos: bigint, m: XaBeA64SlotMap): XaBeA64SlotMap {
  if ((slots === null)) {
    return m;
  } else {
    const npos = al_wrap((basePos + 8n));
    return xaBeA64Map8bSlots(tail(slots), npos, mapPut(m, head(slots), al_wrap((0n - npos))));
  }
}

/** Extract callee-saved GC-root register names from RA's `saved-roots` descriptor list. */
export function xaBeA64ExtractRootRegs(savedRoots: unknown, acc: XaBeA64StrList): XaBeA64StrList {
  if ((savedRoots === null)) {
    return reverse(acc);
  } else {
    const it = head(savedRoots);
    const r = (pairp(it) ? tail(it) : it);
    return xaBeA64ExtractRootRegs(tail(savedRoots), cons(r, acc));
  }
}

/** Assign 8-byte negative `x29` save offsets to a list of callee-saved register names. */
export function xaBeA64MapSavedRegs(regs: XaBeA64StrList, basePos: bigint, acc: XaBeA64RegOffList): XaBeA64RegOffList {
  if ((regs === null)) {
    return reverse(acc);
  } else {
    const npos = al_wrap((basePos + 8n));
    return xaBeA64MapSavedRegs(tail(regs), npos, cons(cons(head(regs), al_wrap((0n - npos))), acc));
  }
}

/** Count GPR versus FP/SIMD function parameters. */
export function xaBeA64CountParamsKinds(params: unknown, gcnt: bigint, fcnt: bigint): XaBeA64I64Pair {
  if ((params === null)) {
    return cons(gcnt, fcnt);
  } else {
    const pty = xaAirVParamType(head(params));
    const rk = xaAirRaRepKind(xaAirRaNormRep(((pty === null) ? "val" : pty)));
    if ((al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")))) {
      return xaBeA64CountParamsKinds(tail(params), gcnt, al_wrap((fcnt + 1n)));
    } else {
      return xaBeA64CountParamsKinds(tail(params), al_wrap((gcnt + 1n)), fcnt);
    }
  }
}

/** Count GPR versus FP/SIMD arguments to detect register-ABI overflow (>8 GPR or >8 FPR). */
export function xaBeA64CountArgsKinds(args: unknown, gcnt: bigint, fcnt: bigint, valtbl: unknown): XaBeA64I64Pair {
  if ((args === null)) {
    return cons(gcnt, fcnt);
  } else {
    const oty = xaAirVOpType(head(args), valtbl);
    const rk = xaAirRaRepKind(xaAirRaNormRep(((oty === null) ? "val" : oty)));
    if ((al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")))) {
      return xaBeA64CountArgsKinds(tail(args), gcnt, al_wrap((fcnt + 1n)), valtbl);
    } else {
      return xaBeA64CountArgsKinds(tail(args), al_wrap((gcnt + 1n)), fcnt, valtbl);
    }
  }
}

/** Scan all blocks and terminators to determine if the function makes any call (disqualifying frameless leaves). */
export function xaBeA64FnHasAnyCallP(blks: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const blk = xaAirVBlkAt(blks, i);
    const insts = xaAirBlkInsts(blk);
    const ni = xaAirVNinsts(insts);
    const term = xaAirBlkTerm(blk);
    const tmOp = ((term === null) ? "" : al_str(xaAirTermOp(term)));
    if ((al_truthy(xaBeA64InstsHaveCallP(insts, 0n, ni)) ||
      al_equal(tmOp, "tailcall.clo") ||
      al_equal(tmOp, "tailcall.rt") ||
      al_equal(tmOp, "h.catch-ret") ||
      (al_equal(tmOp, "trap") &&
        pairp(xaAirTermArgs(term)) &&
        al_equal(al_str(xaAirVOpArg1(head(xaAirTermArgs(term)))), "user")))) {
      return true;
    } else {
      return xaBeA64FnHasAnyCallP(blks, al_wrap((i + 1n)), n);
    }
  }
}

/** Check whether a block contains any `call.ext.raw` instruction. */
export function xaBeA64BlkHasRawExtP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_equal(al_str(xaAirInstOp(xaAirVInstAt(insts, i))), "call.ext.raw")) {
    return true;
  } else {
    return xaBeA64BlkHasRawExtP(insts, al_wrap((i + 1n)), n);
  }
}

/** Check whether any block in `blks` contains `call.ext.raw`. */
export function xaBeA64BlksHaveRawExtP(blks: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blks, i));
    if (al_truthy(xaBeA64BlkHasRawExtP(insts, 0n, xaAirVNinsts(insts)))) {
      return true;
    } else {
      return xaBeA64BlksHaveRawExtP(blks, al_wrap((i + 1n)), n);
    }
  }
}

/**
 * Return true when `air-fn` runs without an Alien TC (`no-tc` attr or `noguard` + `call.ext.raw`),
 * so `ret` must never touch `[x28 + 224]`.
 */
export function xaBeA64FnNoTcP(airFn: unknown): unknown {
  const fattrs = xaAirFnAttrs(airFn);
  return al_or(
    xaAirVHasAttrP(fattrs, "no-tc"),
    () => (
      al_truthy(xaAirVHasAttrP(fattrs, "noguard"))
        ? (() => {
          const blks = xaAirFnBlocks(airFn);
          return xaBeA64BlksHaveRawExtP(blks, 0n, xaAirVNblks(blks));
        })()
        : null
    )
  );
}

/** Check whether a block contains any call, allocation, write barrier, arena, catch, or memset op. */
export function xaBeA64InstsHaveCallP(insts: unknown, i: unknown, n: unknown): unknown {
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
      return xaBeA64InstsHaveCallP(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** Compute peak GC-rooted staging slots required by one instruction across a safepoint. */
export function xaBeA64InstStageNeed(ins: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  const dsts = xaAirInstDsts(ins);
  if ((al_equal(op, "call.clo") || al_equal(op, "h.mv.call"))) {
    return xaBeA64Max2(0n, al_wrap((xaListLen(args) - 1n)));
  } else if (al_equal(op, "call.rt")) {
    const rtName = xaAirVCalleeName(args);
    if ((stringp(rtName) && al_truthy(xaBeA64RtVariadicP(rtName)))) {
      return xaBeA64Max2(0n, al_wrap((xaListLen(args) - 1n)));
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

/** Compute GC-rooted staging slots required by `tailcall.clo`, variadic `tailcall.rt`, or user `trap`. */
export function xaBeA64TermStageNeed(term: unknown): unknown {
  if ((term === null)) {
    return 0n;
  } else {
    const op = al_str(xaAirTermOp(term));
    const args = xaAirTermArgs(term);
    if (al_equal(op, "tailcall.clo")) {
      return xaBeA64Max2(0n, al_wrap((xaListLen(args) - 1n)));
    } else if (al_equal(op, "tailcall.rt")) {
      const rtName = xaAirVCalleeName(args);
      if ((stringp(rtName) && al_truthy(xaBeA64RtVariadicP(rtName)))) {
        return xaBeA64Max2(0n, al_wrap((xaListLen(args) - 1n)));
      } else {
        return 0n;
      }
    } else if (al_equal(op, "trap")) {
      if ((pairp(args) && al_equal(al_str(xaAirVOpArg1(head(args))), "user"))) {
        return xaBeA64Max2(0n, al_wrap((xaListLen(args) - 1n)));
      } else {
        return 0n;
      }
    } else {
      return 0n;
    }
  }
}

/** Compute the maximum staging slot requirement across a block's instructions. */
export function xaBeA64BlkMaxStage(insts: unknown, i: unknown, n: unknown, mx: unknown): unknown {
  if ((i >= n)) {
    return mx;
  } else {
    const need = xaBeA64InstStageNeed(xaAirVInstAt(insts, i));
    return xaBeA64BlkMaxStage(insts, al_wrap((i + 1n)), n, xaBeA64Max2(mx, need));
  }
}

/** Compute the peak GC-rooted staging slot count across all blocks and terminators of a function. */
export function xaBeA64FnMaxStage(blks: unknown, i: unknown, n: unknown, mx: unknown): unknown {
  if ((i >= n)) {
    return mx;
  } else {
    const blk = xaAirVBlkAt(blks, i);
    const insts = xaAirBlkInsts(blk);
    const m1 = xaBeA64BlkMaxStage(insts, 0n, xaAirVNinsts(insts), mx);
    const m2 = xaBeA64TermStageNeed(xaAirBlkTerm(blk));
    return xaBeA64FnMaxStage(blks, al_wrap((i + 1n)), n, xaBeA64Max2(m1, m2));
  }
}

/** Check whether a resolved parallel-copy move list references frame-relative scratch slots. */
export function xaBeA64MovsNeedTmpP(movs: unknown): unknown {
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
              (al_eq(head(d), sym("simd-tmp")) || al_eq(head(d), sym("simd-tmp2")))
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
              (al_eq(head(s), sym("simd-tmp")) || al_eq(head(s), sym("simd-tmp2")))
            )
          )
        )
      )
    );
  })())) {
    return true;
  } else {
    return xaBeA64MovsNeedTmpP(tail(movs));
  }
}

/** Check whether any RA parallel copy in the function requires frame scratch slots. */
export function xaBeA64ParcopiesNeedTmpP(pcs: unknown): unknown {
  if ((pcs === null)) {
    return null;
  } else if (al_truthy(xaBeA64MovsNeedTmpP(nth(2n, head(pcs))))) {
    return true;
  } else {
    return xaBeA64ParcopiesNeedTmpP(tail(pcs));
  }
}

/** Detect terminators (>8 GPR / >=2 FP tailcalls, jump-table switches, MV ret) that may need `x29` scratch slots. */
export function xaBeA64TermMayUseTmpP(tm: unknown, valtbl: unknown, nojt: unknown): unknown {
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
                const kc = xaBeA64CountArgsKinds(tail(args), 0n, 0n, valtbl);
                return (al_bool((head(kc) > 8n)) || al_bool((tail(kc) >= 2n)));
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
              al_bool((!(xaBeLeafNojtJinfo(nojt, xaBeA64SwitchJtblInfo(args, valtbl)) === null)))
            )
          )
        ) ||
        (al_equal(op, "ret") && al_bool((xaListLen(args) > 1n)))
      )
    );
  }
}

/** Check whether any block terminator in a function may require frame scratch slots (nojt: a `leaf-nojt` fn). */
export function xaBeA64FnUsesTmpP(blks: unknown, i: unknown, n: unknown, valtbl: unknown, nojt: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const blk = xaAirVBlkAt(blks, i);
    if (al_truthy(xaBeA64TermMayUseTmpP(xaAirBlkTerm(blk), valtbl, nojt))) {
      return true;
    } else {
      return xaBeA64FnUsesTmpP(blks, al_wrap((i + 1n)), n, valtbl, nojt);
    }
  }
}

/** Build a lookup set of vreg ids with valid live-interval starts (filtering unused params/defs). */
export function xaBeA64LiveVidsMap(ivs: unknown, m: unknown): unknown {
  if ((ivs === null)) {
    return m;
  } else {
    const iv = head(ivs);
    const s = xaAirRaIvStart(iv);
    return xaBeA64LiveVidsMap(tail(ivs), ((s >= 0n) ? mapPut(m, xaAirRaIvVid(iv), true) : m));
  }
}

/** Single-pass scan for `(list max-stage has-call has-sw has-fp)` over all A64 blocks/instructions. */
export function xaBeA64ScanBlkFrame(insts: unknown, i: unknown, n: unknown, mx: unknown, hc: unknown, hfp: unknown): unknown {
  if ((i >= n)) {
    return [mx, hc, hfp];
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = xaBeA64OpStr(xaAirInstOp(ins));
    const c0 = ((al_len(op) > 0n) ? al_at(op, 0n) : 0n);
    if ((c0 === 108n)) {
      const c2 = ((al_len(op) > 2n) ? al_at(op, 2n) : 0n);
      if (((c2 === 97n) && al_equal(op, "l.alloc"))) {
        return xaBeA64ScanBlkFrame(insts, al_wrap((i + 1n)), n, mx, true, hfp);
      } else if (((c2 === 97n) && al_equal(op, "l.alloc.fill"))) {
        return xaBeA64ScanBlkFrame(insts, al_wrap((i + 1n)), n, xaBeA64Max2(mx, 1n), true, hfp);
      } else if ((((c2 === 115n) && al_equal(op, "l.store.wb")) || ((c2 === 109n) && al_equal(op, "l.memset")))) {
        return xaBeA64ScanBlkFrame(insts, al_wrap((i + 1n)), n, mx, true, hfp);
      } else if (((c2 === 102n) && al_equal(op, "l.fp.get"))) {
        return xaBeA64ScanBlkFrame(insts, al_wrap((i + 1n)), n, mx, hc, true);
      } else {
        return xaBeA64ScanBlkFrame(insts, al_wrap((i + 1n)), n, mx, hc, hfp);
      }
    } else if ((c0 === 99n)) {
      if ((al_equal(op, "call") ||
        al_equal(op, "call.u") ||
        al_equal(op, "call.ext") ||
        al_equal(op, "call.ext.raw"))) {
        return xaBeA64ScanBlkFrame(insts, al_wrap((i + 1n)), n, mx, true, hfp);
      } else if (al_equal(op, "call.clo")) {
        const need = xaBeA64Max2(0n, al_wrap((xaListLen(xaAirInstArgs(ins)) - 1n)));
        return xaBeA64ScanBlkFrame(insts, al_wrap((i + 1n)), n, xaBeA64Max2(mx, need), true, hfp);
      } else if (al_equal(op, "call.rt")) {
        const args = xaAirInstArgs(ins);
        const rtName = xaAirVCalleeName(args);
        const need = (
          (stringp(rtName) && al_truthy(xaBeA64RtVariadicP(rtName)))
            ? xaBeA64Max2(0n, al_wrap((xaListLen(args) - 1n)))
            : 0n
        );
        return xaBeA64ScanBlkFrame(insts, al_wrap((i + 1n)), n, xaBeA64Max2(mx, need), true, hfp);
      } else {
        return xaBeA64ScanBlkFrame(insts, al_wrap((i + 1n)), n, mx, hc, hfp);
      }
    } else if ((c0 === 104n)) {
      if (al_equal(op, "h.mv.call")) {
        const need = xaBeA64Max2(0n, al_wrap((xaListLen(xaAirInstArgs(ins)) - 1n)));
        return xaBeA64ScanBlkFrame(insts, al_wrap((i + 1n)), n, xaBeA64Max2(mx, need), true, hfp);
      } else if (al_equal(op, "h.arena.exit")) {
        const need = ((xaListLen(xaAirInstDsts(ins)) > 1n) ? xaListLen(xaAirInstArgs(ins)) : 0n);
        return xaBeA64ScanBlkFrame(insts, al_wrap((i + 1n)), n, xaBeA64Max2(mx, need), true, hfp);
      } else if (al_equal(op, "h.clo.new")) {
        const na = xaListLen(xaAirInstArgs(ins));
        if ((na > 1n)) {
          return xaBeA64ScanBlkFrame(insts, al_wrap((i + 1n)), n, xaBeA64Max2(mx, na), true, hfp);
        } else {
          return xaBeA64ScanBlkFrame(insts, al_wrap((i + 1n)), n, mx, hc, hfp);
        }
      } else if ((al_equal(op, "h.arena.enter") || al_equal(op, "h.catch.enter"))) {
        return xaBeA64ScanBlkFrame(insts, al_wrap((i + 1n)), n, mx, true, hfp);
      } else {
        return xaBeA64ScanBlkFrame(insts, al_wrap((i + 1n)), n, mx, hc, hfp);
      }
    } else {
      return xaBeA64ScanBlkFrame(insts, al_wrap((i + 1n)), n, mx, hc, hfp);
    }
  }
}

/** Scan all blocks for peak staging slots, call presence, switch presence, and `l.fp.get` usage in one pass. */
export function xaBeA64ScanFnFrame(blks: unknown, i: unknown, n: unknown, mx: unknown, hc: unknown, hsw: unknown, hfp: unknown): unknown {
  if ((i >= n)) {
    return [mx, hc, hsw, hfp];
  } else {
    const blk = xaAirVBlkAt(blks, i);
    const insts = xaAirBlkInsts(blk);
    const r1 = xaBeA64ScanBlkFrame(insts, 0n, xaAirVNinsts(insts), mx, hc, hfp);
    const mx1 = nth(0n, r1);
    const hc1 = nth(1n, r1);
    const hfp1 = nth(2n, r1);
    const term = xaAirBlkTerm(blk);
    if ((term === null)) {
      return xaBeA64ScanFnFrame(blks, al_wrap((i + 1n)), n, mx1, hc1, hsw, hfp1);
    } else {
      const tmOp = xaBeA64OpStr(xaAirTermOp(term));
      if ((al_equal(tmOp, "tailcall.clo") || al_equal(tmOp, "tailcall.rt"))) {
        const tneed = xaBeA64TermStageNeed(term);
        return xaBeA64ScanFnFrame(blks, al_wrap((i + 1n)), n, xaBeA64Max2(mx1, tneed), true, hsw, hfp1);
      } else if (al_equal(tmOp, "trap")) {
        const targs = xaAirTermArgs(term);
        const userP = (pairp(targs) && al_equal(xaBeA64OpStr(xaAirVOpArg1(head(targs))), "user"));
        const tneed = (al_truthy(userP) ? xaBeA64Max2(0n, al_wrap((xaListLen(targs) - 1n))) : 0n);
        return xaBeA64ScanFnFrame(blks, al_wrap((i + 1n)), n, xaBeA64Max2(mx1, tneed), (al_truthy(hc1) ? hc1 : userP), hsw, hfp1);
      } else if (al_equal(tmOp, "h.catch-ret")) {
        return xaBeA64ScanFnFrame(blks, al_wrap((i + 1n)), n, mx1, true, hsw, hfp1);
      } else if (al_equal(tmOp, "switch")) {
        return xaBeA64ScanFnFrame(blks, al_wrap((i + 1n)), n, mx1, hc1, true, hfp1);
      } else {
        return xaBeA64ScanFnFrame(blks, al_wrap((i + 1n)), n, mx1, hc1, hsw, hfp1);
      }
    }
  }
}

/** Read a vreg's allocated location from the dense RA result, or a legacy fixture map. */
export function xaBeA64RaLoc(locs: unknown, vid: unknown): unknown {
  if (vecp(locs)) {
    if ((vid === null)) {
      return null;
    } else {
      return al_vec_ref(locs, vid);
    }
  } else {
    return (locs.get(vid) ?? null);
  }
}

/** Resolve static locations once in vreg order, including nil for unallocated registers. */
// local
function xaBeA64BuildXlocs(vregs: unknown, i: unknown, n: unknown, locs: unknown, fr: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const vr = al_vec_ref(vregs, i);
    const loc = xaBeA64RaLoc(locs, xaAirRaVregId(vr));
    const xloc = ((loc === null) ? null : xaBeA64ResolveLocTyped(loc, al_equal(xaAirRaVregRep(vr), "simd"), fr));
    return xaBeA64BuildXlocs(vregs, al_wrap((i + 1n)), n, locs, fr, cons(xloc, acc));
  }
}

/** Compute the complete 16B-aligned AArch64 stack frame layout using a precomputed `(max-stage has-call has-sw has-fp)` scan. */
export function xaBeA64BuildFrameWithScan(airFn: unknown, mfn: unknown, raRes: unknown, vrepM: unknown, fscan: unknown, forceFrameP: unknown): unknown {
  const blks = xaAirFnBlocks(airFn);
  const nb = xaAirVNblks(blks);
  const vregs = xaAirRaMfnVregs(mfn);
  const nv = al_len(vregs);
  const locMap = al_or(xaAirRaResLocVec(raRes), () => xaAirRaResLocMap(raRes));
  const raCounted = xaAirRaResCountedP(raRes);
  const raNgc = xaAirRaResNGcSlots(raRes);
  const fscan1 = ((fscan === null) ? xaBeA64ScanFnFrame(blks, 0n, nb, 0n, null, null, null) : fscan);
  const maxStage = nth(0n, fscan1);
  const hasCall = nth(1n, fscan1);
  const hasSimd = xaBeA64VregsHasSimdP(vregs, 0n, nv);
  const liveM = xaBeA64LiveVidsMap(xaAirRaIvinfoIvs(xaAirRaResIvinfo(raRes)), new Map());
  const savedRoots = xaBeA64ExtractRootRegs(xaAirRaResSavedRoots(raRes), null);
  const savedRawsave = xaAirRaResSavedRawsave(raRes);
  const savedFpsave = xaAirRaResSavedFpsave(raRes);
  const kRoots = xaListLen(savedRoots);
  const effCounted = (al_truthy(raCounted) ? raCounted : al_bool((maxStage > 0n)));
  const effNgcRa = (al_truthy(effCounted) ? (al_truthy(raCounted) ? raNgc : kRoots) : 0n);
  const nTot0 = (al_truthy(effCounted) ? al_wrap((effNgcRa + maxStage)) : 0n);
  const nTot = (
    (al_truthy(effCounted) && (al_mod(al_wrap((1n + nTot0)), 2n) === 1n))
      ? al_wrap((nTot0 + 1n))
      : nTot0
  );
  const stageStart = effNgcRa;
  const rscan = xaBeA64ScanRawSlots(vregs, 0n, nv, locMap, new Map(), -1n);
  const simdM = head(rscan);
  const maxRawIdx = xaBeA64PlanMaxRaw(xaAirRaResSavePlan(raRes), tail(rscan));
  const hasRaw = al_bool((maxRawIdx >= 0n));
  const profH = xaAirVGetAttr(xaAirFnAttrs(airFn), "prof-fid");
  const profFid = (((!(profH === null)) && numberp(tail(profH))) ? tail(profH) : null);
  const allocaScan = xaAirRaScanAllocas(airFn);
  const totalAllocaBytes = head(allocaScan);
  const allocaOffsMap = tail(allocaScan);
  const hasAlloca = al_bool((totalAllocaBytes > 0n));
  const isrP = xaAirVHasAttrP(xaAirFnAttrs(airFn), "isr");
  const t2Out = xaBeA64Tier2OutBytes(airFn);
  const canFramelessBase = (
    al_bool((!al_truthy(forceFrameP))) &&
    (
      al_bool((t2Out === 0n)) &&
      (
        al_bool((!al_truthy(xaBeA64Tier2InP(airFn)))) &&
        (
          al_bool((!al_truthy(effCounted))) &&
          (
            al_bool((!al_truthy(isrP))) &&
            (
              al_bool((!al_truthy(hasCall))) &&
              (
                al_bool((!al_truthy(hasSimd))) &&
                (
                  al_bool((savedRoots === null)) &&
                  (
                    al_bool((savedRawsave === null)) &&
                    (
                      al_bool((savedFpsave === null)) &&
                      (
                        al_bool((!al_truthy(hasRaw))) &&
                        (al_bool((profFid === null)) && al_bool((!al_truthy(hasAlloca))))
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
  const framelessP = (
    al_truthy(canFramelessBase)
      ? (
        al_bool((!al_truthy(xaBeA64ParcopiesNeedTmpP(xaAirRaResParcopies(raRes))))) &&
        al_bool((!(al_truthy(xaBeA64FnUsesTmpP(blks, 0n, nb, xaAirFnValtbl(airFn), xaBeLeafNojtP(airFn))))))
      )
      : null
  );
  const rsplit = (al_truthy(hasRaw) ? xaBeA64SplitRawSlots(0n, maxRawIdx, simdM, null, null) : cons(null, null));
  const s16 = rsplit[0];
  const s8 = rsplit[1];
  const n16 = xaListLen(s16);
  const n8 = xaListLen(s8);
  const topUsed = al_wrap((8n * al_wrap((1n + nTot))));
  const posAfter16 = (
    (n16 > 0n)
      ? (() => {
        const first16 = xaBeA64AlignUp(topUsed, 16n);
        return al_wrap((first16 + al_wrap((16n * n16))));
      })()
      : topUsed
  );
  const rmap0 = ((n16 > 0n) ? xaBeA64Map16bSlots(s16, xaBeA64AlignUp(topUsed, 16n), new Map()) : new Map());
  const savedRawRegs = (al_truthy(effCounted) ? null : (al_truthy(isrP) ? xaAppendFast(
    savedRoots,
    [
      "x16",
      "x17",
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
      "x15"
    ]
  ) : savedRoots));
  const savedRawOffs = xaBeA64MapSavedRegs(savedRawRegs, posAfter16, null);
  const posAfterRr = al_wrap((posAfter16 + al_wrap((8n * xaListLen(savedRawRegs)))));
  const savedRawsaveOffs = xaBeA64MapSavedRegs(savedRawsave, posAfterRr, null);
  const posAfterRs = al_wrap((posAfterRr + al_wrap((8n * xaListLen(savedRawsave)))));
  const savedFpsaveOffs = xaBeA64MapSavedRegs(savedFpsave, posAfterRs, null);
  const posAfterFs = al_wrap((posAfterRs + al_wrap((8n * xaListLen(savedFpsave)))));
  const rmap1 = xaBeA64Map8bSlots(s8, posAfterFs, rmap0);
  const posAfter8 = al_wrap((posAfterFs + al_wrap((8n * n8))));
  const profOff = ((profFid === null) ? 0n : al_wrap((0n - al_wrap((posAfter8 + 8n)))));
  const posAfterProf = ((profFid === null) ? posAfter8 : al_wrap((posAfter8 + 8n)));
  const tmpBase = xaBeA64AlignUp(posAfterProf, 16n);
  const tmp0Off = al_wrap((0n - al_wrap((tmpBase + 16n))));
  const tmp1Off = al_wrap((0n - al_wrap((tmpBase + 32n))));
  const tmp2Off = al_wrap((0n - al_wrap((tmpBase + 48n))));
  const tmp3Off = al_wrap((0n - al_wrap((tmpBase + 64n))));
  const allocaStartPos = xaBeA64AlignUp(al_wrap((tmpBase + 64n)), 16n);
  const allocaEndPos = xaBeA64AlignUp(al_wrap((allocaStartPos + totalAllocaBytes)), 16n);
  const allocaBaseFpOff = (al_truthy(hasAlloca) ? al_wrap((0n - allocaEndPos)) : 0n);
  const totalBelow = (al_truthy(framelessP) ? 0n : (al_truthy(hasAlloca) ? al_wrap((allocaEndPos + t2Out)) : al_wrap((xaBeA64AlignUp(al_wrap((tmpBase + 64n)), 16n) + t2Out))));
  const fr = [
    sym("a64-frame"),
    effCounted,
    framelessP,
    effNgcRa,
    maxStage,
    nTot,
    stageStart,
    savedRoots,
    savedRawOffs,
    savedRawsaveOffs,
    savedFpsaveOffs,
    rmap1,
    tmp0Off,
    tmp1Off,
    tmp2Off,
    tmp3Off,
    totalBelow,
    vrepM,
    hasSimd,
    liveM,
    profFid,
    profOff,
    allocaBaseFpOff,
    allocaOffsMap,
    posAfterProf,
    null,
    t2Out,
    xaBeA64CspCallSites(airFn, raRes)
  ];
  return mapPut(fr, 25n, xaBeA64BuildXlocs(vregs, 0n, nv, locMap, fr, null));
}

/**
 * Compute the complete 16B-aligned AArch64 stack frame layout: counted GC area, callee-saved
 * roots/raw/FP regs, 16B SIMD + 8B raw spill offsets, tmp0..tmp3, prof slot, and l.alloca area.
 */
export function xaBeA64BuildFrameOpts(airFn: unknown, mfn: unknown, raRes: unknown, vrepM: unknown, forceFrameP: unknown): unknown {
  return xaBeA64BuildFrameWithScan(airFn, mfn, raRes, vrepM, null, forceFrameP);
}

/** Build an AArch64 frame descriptor allowing optimistic frameless leaf emission. */
export function xaBeA64BuildFrame(airFn: unknown, mfn: unknown, raRes: unknown, vrepM: unknown): unknown {
  return xaBeA64BuildFrameOpts(airFn, mfn, raRes, vrepM, null);
}

/** Convert an RA location (reg name, gc-slot, raw/simd-slot, scratch/tmp) into a concrete AArch64 operand. */
export function xaBeA64ResolveLocTyped(loc: unknown, simdP: unknown, fr: unknown): unknown {
  if (stringp(loc)) {
    const gid = xaBeA64GprId(loc);
    if ((gid >= 0n)) {
      return cons(sym("gpr"), gid);
    } else {
      const fid = xaBeA64FprId(loc);
      if ((fid >= 0n)) {
        return cons(sym("fpr"), fid);
      } else {
        throw new Error(("Unknown A64 register: " + loc));
      }
    }
  } else if (pairp(loc)) {
    const tag = head(loc);
    if (al_eq(tag, sym("gc-slot"))) {
      return cons(sym("mem"), al_wrap((-16n - al_wrap((8n * nth(1n, loc))))));
    } else if (al_eq(tag, sym("raw-slot"))) {
      const off = (xaBeA64FrRawMap(fr).get(nth(1n, loc)) ?? null);
      if ((off === null)) {
        throw new Error(("Missing raw-slot offset: " + al_str(nth(1n, loc))));
      } else {
        return cons((al_truthy(simdP) ? sym("mem-simd") : sym("mem")), off);
      }
    } else if (al_eq(tag, sym("simd-slot"))) {
      const off = (xaBeA64FrRawMap(fr).get(nth(1n, loc)) ?? null);
      if ((off === null)) {
        throw new Error(("Missing simd-slot offset: " + al_str(nth(1n, loc))));
      } else {
        return cons(sym("mem-simd"), off);
      }
    } else if (al_eq(tag, sym("scratch-slot"))) {
      return cons(sym("mem"), xaBeA64FrTmp0(fr));
    } else if (al_eq(tag, sym("fp-tmp"))) {
      return cons(sym("mem-16tmp"), xaBeA64FrTmp0(fr));
    } else if (al_eq(tag, sym("fp-tmp2"))) {
      return cons(sym("mem-16tmp"), xaBeA64FrTmp1(fr));
    } else if (al_eq(tag, sym("simd-tmp"))) {
      return cons(sym("mem-simd"), xaBeA64FrTmp0(fr));
    } else if (al_eq(tag, sym("simd-tmp2"))) {
      return cons(sym("mem-simd"), xaBeA64FrTmp1(fr));
    } else {
      throw new Error(("Unsupported A64 loc: " + formatSexp(loc)));
    }
  } else {
    throw new Error(("Invalid A64 loc: " + formatSexp(loc)));
  }
}

/** Resolve an RA location to a non-SIMD concrete AArch64 operand. */
export function xaBeA64ResolveLoc(loc: unknown, fr: unknown): unknown {
  return xaBeA64ResolveLocTyped(loc, null, fr);
}

/** Compute the `x29` byte offset for counted GC slot `s`: `-16 - 8*s` (below `[x29 - 8]` slot count). */
export function xaBeA64GcSlotOff(s: unknown): unknown {
  return al_wrap((-16n - al_wrap((8n * s))));
}

/** Compute the `x29` byte offset for reusable GC staging slot `idx`. */
export function xaBeA64StageSlotOff(fr: unknown, idx: unknown): unknown {
  return xaBeA64GcSlotOff(al_wrap((xaBeA64FrStageStart(fr) + idx)));
}

/** Return the lowest `x29` offset of a reverse-staged argv array so `[argv + 8*j]` increases with `j`. */
export function xaBeA64StageArgvOff(fr: unknown, argc: unknown): unknown {
  return xaBeA64GcSlotOff(al_wrap((xaBeA64FrStageStart(fr) + al_wrap((argc - 1n)))));
}

/**
 * State threaded through codegen: (list acc cold-acc cmod)
 * Prepend one AArch64 IR instruction onto the hot code accumulator.
 */
export function xaBeA64Emit(ins: unknown, st: unknown): unknown {
  return cons(cons(ins, head(st)), tail(st));
}

/** Prepend one AArch64 IR instruction onto the out-of-line cold code accumulator. */
export function xaBeA64EmitCold(ins: unknown, st: unknown): unknown {
  const t1 = tail(st);
  return cons(head(st), cons(cons(ins, head(t1)), tail(t1)));
}

/** Allocate a fresh numeric/local code label from `cmod` while preserving codegen accumulators. */
export function xaBeA64NewLbl(pfx: unknown, st: unknown): unknown {
  const t1 = tail(st);
  const lp = xaCmodLabel(pfx, head(tail(t1)));
  return cons(head(lp), cons(head(st), cons(head(t1), cons(tail(lp), null))));
}

/** Allocate a unique parallel-safe static data label carrying the module's object prefix. */
export function xaBeA64NewDataLbl(pfx: unknown, st: unknown): unknown {
  const t1 = tail(st);
  const lp = xaCmodNextId(head(tail(t1)));
  const cm1 = tail(lp);
  return cons(xaObjSym(pfx, head(lp), cm1), cons(head(st), cons(head(t1), cons(cm1, null))));
}

/** Emit a 64-bit immediate load into `reg` directly onto codegen state. */
export function xaBeA64EmitImm64(reg: unknown, val: unknown, st: unknown): unknown {
  return cons(xaBeA64EmitImm64Onto(reg, val, head(st)), tail(st));
}

/** Emit `rd = rn + off` directly onto codegen state. */
export function xaBeA64EmitAddOff(rd: unknown, rn: unknown, off: unknown, tmp: unknown, st: unknown): unknown {
  return cons(xaBeA64EmitAddOffOnto(rd, rn, off, tmp, head(st)), tail(st));
}

/** Emit a typed load from `[rn + off]` directly onto codegen state. */
export function xaBeA64EmitLoadOff(wk: unknown, rt: unknown, rn: unknown, off: unknown, tmpHint: unknown, st: unknown): unknown {
  return cons(xaBeA64EmitLoadOffOnto(wk, rt, rn, off, tmpHint, head(st)), tail(st));
}

/** Emit a typed store to `[rn + off]` directly onto codegen state. */
export function xaBeA64EmitStoreOff(wk: unknown, rt: unknown, rn: unknown, off: unknown, tmpHint: unknown, st: unknown): unknown {
  return cons(xaBeA64EmitStoreOffOnto(wk, rt, rn, off, tmpHint, head(st)), tail(st));
}

/** Emit a logical bitmask operation (immediate or materialized via `tmp`) onto codegen state. */
export function xaBeA64EmitBitm(bmOp: unknown, rrOp: unknown, rd: unknown, rn: unknown, val: unknown, tmp: unknown, st: unknown): unknown {
  return cons(xaBeA64EmitBitmOpOnto(bmOp, rrOp, rd, rn, val, tmp, head(st)), tail(st));
}

/** Extract the GPR number (0..30) from a resolved operand, or -1 if memory/FPR. */
export function xaBeA64OpGprId(xloc: unknown): unknown {
  if ((pairp(xloc) && al_eq(head(xloc), sym("gpr")))) {
    return tail(xloc);
  } else {
    return -1n;
  }
}

/** Extract the FPR/SIMD register number (0..31) from a resolved operand, or -1 if memory/GPR. */
export function xaBeA64OpFprId(xloc: unknown): unknown {
  if ((pairp(xloc) && al_eq(head(xloc), sym("fpr")))) {
    return tail(xloc);
  } else {
    return -1n;
  }
}

/** Return the first candidate register id not in the forbidden list (defaulting to x8). */
export function xaBeA64PickTempLoop(cands: XaBeA64I64List, forbid: XaBeA64I64List): bigint {
  if ((cands === null)) {
    return 8n;
  } else if (al_truthy(xaBeA64InListP(head(cands), forbid))) {
    return xaBeA64PickTempLoop(tail(cands), forbid);
  } else {
    return head(cands);
  }
}

/** Scratch temps from caller-saved x8..x15, x0..x7 (never x16/x17/x18/x26..x31) */
export function xaBeA64PickGprTemp(forbid: XaBeA64I64List): bigint {
  return xaBeA64PickTempLoop([11n, 12n, 13n, 14n, 15n, 8n, 9n, 10n, 0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n], forbid);
}

/** Pick a temporary caller-saved FPR outside the forbidden list (preferring d29..d22, never d30/d31). */
export function xaBeA64PickFprTemp(forbid: XaBeA64I64List): bigint {
  return xaBeA64PickTempLoop([29n, 28n, 27n, 26n, 25n, 24n, 23n, 22n, 0n, 1n, 2n, 3n, 4n, 5n], forbid);
}

/**
 * Load a resolved GPR, any `x29`-relative slot (8 bytes, the low lane of a 16-byte `mem-simd`/`mem-16tmp` slot such as
 * a parcopy FP cycle temp), or FPR operand into GPR `reg`; a dead (nil) location is a no-op, anything else fails closed.
 */
export function xaBeA64LoadGpr(xloc: unknown, reg: unknown, st: unknown): unknown {
  const tag = head(xloc);
  const val = tail(xloc);
  if (al_eq(tag, sym("gpr"))) {
    if ((val === reg)) {
      return st;
    } else {
      return xaBeA64Emit([sym("mov-rr"), reg, val], st);
    }
  } else if ((al_eq(tag, sym("mem")) || al_eq(tag, sym("mem-simd")) || al_eq(tag, sym("mem-16tmp")))) {
    return xaBeA64EmitLoadOff(sym("x"), reg, 29n, val, ((reg === 17n) ? 16n : 17n), st);
  } else if (al_eq(tag, sym("fpr"))) {
    return xaBeA64Emit([sym("fmov-xd"), reg, val], st);
  } else if ((tag === null)) {
    return st;
  } else {
    throw new Error(("a64: GPR load from unsupported location " + formatSexp(xloc)));
  }
}

/**
 * Store GPR `reg` into a resolved GPR, any `x29`-relative slot (8 bytes, including `mem-simd`/`mem-16tmp`), or FPR,
 * preserving `x16` via a temporary stack push if storing `x17` to a deep frame offset; nil is a no-op, else fail closed.
 */
export function xaBeA64StoreGpr(xloc: unknown, reg: unknown, st: unknown): unknown {
  const tag = head(xloc);
  const val = tail(xloc);
  if (al_eq(tag, sym("gpr"))) {
    if ((val === reg)) {
      return st;
    } else {
      return xaBeA64Emit([sym("mov-rr"), val, reg], st);
    }
  } else if ((al_eq(tag, sym("mem")) || al_eq(tag, sym("mem-simd")) || al_eq(tag, sym("mem-16tmp")))) {
    if (((reg === 17n) && (!(al_truthy(xaBeA64OffDirectP(val, 8n)))))) {
      const __th_1 = st;
      const __th_2 = xaBeA64Emit([sym("sub-i"), 31n, 31n, 16n], __th_1);
      const __th_3 = xaBeA64Emit([sym("str-x"), 16n, 31n, 0n], __th_2);
      const __th_4 = xaBeA64EmitAddOff(16n, 29n, val, 16n, __th_3);
      const __th_5 = xaBeA64Emit([sym("str-x"), 17n, 16n, 0n], __th_4);
      const __th_6 = xaBeA64Emit([sym("ldr-x"), 16n, 31n, 0n], __th_5);
      return xaBeA64Emit([sym("add-i"), 31n, 31n, 16n], __th_6);
    } else {
      return xaBeA64EmitStoreOff(sym("x"), reg, 29n, val, ((reg === 17n) ? 16n : 17n), st);
    }
  } else if (al_eq(tag, sym("fpr"))) {
    return xaBeA64Emit([sym("fmov-dx"), val, reg], st);
  } else if ((tag === null)) {
    return st;
  } else {
    throw new Error(("a64: GPR store to unsupported location " + formatSexp(xloc)));
  }
}

/**
 * Load a resolved operand into FPR `freg`; FPR->FPR copies keep all 128 bits (`v-mov`) when SIMD is active. A dead
 * (nil) location is a no-op and any unknown location fails closed.
 */
export function xaBeA64LoadFpr(xloc: unknown, freg: unknown, fr: unknown, st: unknown): unknown {
  const tag = head(xloc);
  const val = tail(xloc);
  if (al_eq(tag, sym("fpr"))) {
    if ((val === freg)) {
      return st;
    } else if (al_truthy(xaBeA64FrHasSimd(fr))) {
      return xaBeA64Emit([sym("v-mov"), freg, val], st);
    } else {
      return xaBeA64Emit([sym("fmov-dd"), freg, val], st);
    }
  } else if (al_eq(tag, sym("mem"))) {
    return xaBeA64EmitLoadOff(sym("d"), freg, 29n, val, 17n, st);
  } else if ((al_eq(tag, sym("mem-simd")) || al_eq(tag, sym("mem-16tmp")))) {
    return xaBeA64EmitLoadOff(sym("q"), freg, 29n, val, 17n, st);
  } else if (al_eq(tag, sym("gpr"))) {
    return xaBeA64Emit([sym("fmov-dx"), freg, val], st);
  } else if ((tag === null)) {
    return st;
  } else {
    throw new Error(("a64: FPR load from unsupported location " + formatSexp(xloc)));
  }
}

/** Save an FPR to `[base + off]` using 16B `str-q`/`stur-q` when SIMD is active, else 8B `str-d`/`stur-d`. */
export function xaBeA64FprSaveSt(fr: unknown, base: unknown, off: unknown, freg: unknown, st: unknown): unknown {
  return xaBeA64EmitStoreOff((al_truthy(xaBeA64FrHasSimd(fr)) ? sym("q") : sym("d")), freg, base, off, 17n, st);
}

/** Restore an FPR from `[base + off]` using 16B `ldr-q`/`ldur-q` when SIMD is active, else 8B `ldr-d`/`ldur-d`. */
export function xaBeA64FprRestSt(fr: unknown, freg: unknown, base: unknown, off: unknown, st: unknown): unknown {
  return xaBeA64EmitLoadOff((al_truthy(xaBeA64FrHasSimd(fr)) ? sym("q") : sym("d")), freg, base, off, 17n, st);
}

/**
 * Store FPR `freg` into a resolved destination, preserving full 128-bit lanes when SIMD is active. A dead (nil)
 * location is a no-op and any unknown location fails closed.
 */
export function xaBeA64StoreFpr(xloc: unknown, freg: unknown, fr: unknown, st: unknown): unknown {
  const tag = head(xloc);
  const val = tail(xloc);
  if (al_eq(tag, sym("fpr"))) {
    if ((val === freg)) {
      return st;
    } else if (al_truthy(xaBeA64FrHasSimd(fr))) {
      return xaBeA64Emit([sym("v-mov"), val, freg], st);
    } else {
      return xaBeA64Emit([sym("fmov-dd"), val, freg], st);
    }
  } else if (al_eq(tag, sym("mem"))) {
    return xaBeA64EmitStoreOff(sym("d"), freg, 29n, val, 17n, st);
  } else if ((al_eq(tag, sym("mem-simd")) || al_eq(tag, sym("mem-16tmp")))) {
    return xaBeA64EmitStoreOff(sym("q"), freg, 29n, val, 17n, st);
  } else if (al_eq(tag, sym("gpr"))) {
    return xaBeA64Emit([sym("fmov-xd"), val, freg], st);
  } else if ((tag === null)) {
    return st;
  } else {
    throw new Error(("a64: FPR store to unsupported location " + formatSexp(xloc)));
  }
}

/**
 * Never clobbers x16 (parcopy cycle temp)!
 * Emit a move between any two resolved AArch64 locations (routing mem-to-mem via x17 or q30)
 * while strictly preserving parcopy cycle temporary `x16`.
 */
export function xaBeA64MovXloc(dstXloc: unknown, srcXloc: unknown, fr: unknown, st: unknown): unknown {
  if (al_equal(dstXloc, srcXloc)) {
    return st;
  } else {
    const dt = head(dstXloc);
    const dv = tail(dstXloc);
    const sT = head(srcXloc);
    const sv = tail(srcXloc);
    if (al_eq(dt, sym("gpr"))) {
      return xaBeA64LoadGpr(srcXloc, dv, st);
    } else if (al_eq(sT, sym("gpr"))) {
      return xaBeA64StoreGpr(dstXloc, sv, st);
    } else if (al_eq(dt, sym("fpr"))) {
      return xaBeA64LoadFpr(srcXloc, dv, fr, st);
    } else if (al_eq(sT, sym("fpr"))) {
      return xaBeA64StoreFpr(dstXloc, sv, fr, st);
    } else if (((al_eq(dt, sym("mem-simd")) || al_eq(dt, sym("mem-16tmp"))) &&
      (al_eq(sT, sym("mem-simd")) || al_eq(sT, sym("mem-16tmp"))))) {
      if ((al_truthy(xaBeA64OffDirectP(sv, 16n)) && al_truthy(xaBeA64OffDirectP(dv, 16n)))) {
        const __th_1 = st;
        const __th_2 = xaBeA64EmitLoadOff(sym("q"), 30n, 29n, sv, 17n, __th_1);
        return xaBeA64EmitStoreOff(sym("q"), 30n, 29n, dv, 17n, __th_2);
      } else {
        const __th_1 = st;
        const __th_2 = xaBeA64Emit([sym("sub-i"), 31n, 31n, 16n], __th_1);
        const __th_3 = xaBeA64Emit([sym("str-x"), 16n, 31n, 0n], __th_2);
        const __th_4 = xaBeA64EmitLoadOff(sym("q"), 30n, 29n, sv, 17n, __th_3);
        const __th_5 = xaBeA64EmitStoreOff(sym("q"), 30n, 29n, dv, 17n, __th_4);
        const __th_6 = xaBeA64Emit([sym("ldr-x"), 16n, 31n, 0n], __th_5);
        return xaBeA64Emit([sym("add-i"), 31n, 31n, 16n], __th_6);
      }
    } else {
      const st1 = xaBeA64EmitLoadOff(sym("x"), 17n, 29n, sv, 17n, st);
      if (al_truthy(xaBeA64OffDirectP(dv, 8n))) {
        return xaBeA64EmitStoreOff(sym("x"), 17n, 29n, dv, 17n, st1);
      } else {
        const __th_1 = st1;
        const __th_2 = xaBeA64Emit([sym("sub-i"), 31n, 31n, 16n], __th_1);
        const __th_3 = xaBeA64Emit([sym("str-x"), 16n, 31n, 0n], __th_2);
        const __th_4 = xaBeA64EmitAddOff(16n, 29n, dv, 16n, __th_3);
        const __th_5 = xaBeA64Emit([sym("str-x"), 17n, 16n, 0n], __th_4);
        const __th_6 = xaBeA64Emit([sym("ldr-x"), 16n, 31n, 0n], __th_5);
        return xaBeA64Emit([sym("add-i"), 31n, 31n, 16n], __th_6);
      }
    }
  }
}

/** Fast O(1) resolver for 0- and 1-move parallel copies, delegating 2+ moves to `xa-air-ra-resolve-parcopy`. */
export function xaBeA64ResolveParcopyFast(pairs: unknown): unknown {
  if ((pairs === null)) {
    return null;
  } else if ((tail(pairs) === null)) {
    const p = head(pairs);
    if (al_equal(head(p), tail(p))) {
      return null;
    } else {
      return [[sym("mov"), head(p), tail(p)]];
    }
  } else {
    return xaAirRaResolveParcopy(pairs, "x16");
  }
}

/** Lower a cycle-free RA parallel-copy move list into AArch64 instructions. */
export function xaBeA64EmitParcopyMovs(movs: unknown, fr: unknown, st: unknown): unknown {
  if ((movs === null)) {
    return st;
  } else {
    const m = head(movs);
    const dloc = xaBeA64ResolveLoc(nth(1n, m), fr);
    const sloc = xaBeA64ResolveLoc(nth(2n, m), fr);
    return xaBeA64EmitParcopyMovs(tail(movs), fr, xaBeA64MovXloc(dloc, sloc, fr, st));
  }
}

/** Emit an 8B-aligned immutable f64 heap box (header 4312 + bits) in `.data` and load its tag-5 pointer. */
export function xaBeA64EmitStaticF64Box(bits: unknown, reg: unknown, st: unknown): unknown {
  const lp = xaBeA64NewDataLbl("xba_df64_", st);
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
  return xaBeA64Emit([sym("adr-lbl-add"), reg, lbl, 5n], __th_2);
}

/**
 * Append a raw string .data record: 8-aligned label, the bytes, then 1..8 NULs so it stays NUL-terminated AND ends
 * 8-aligned. Records after it assume an aligned start (a static closure at an odd address tags as 5, "Not callable").
 */
export function xaBeA64EmitRawStrData(lbl: unknown, payload: unknown, cm: unknown): unknown {
  const n = al_len(payload);
  const __th_1 = cm;
  const __th_2 = xaCmodEmitData([50n], __th_1);
  const __th_3 = xaCmodEmitData([0n, lbl], __th_2);
  const __th_4 = xaCmodEmitData([48n, payload], __th_3);
  return xaCmodEmitData([49n, (xaBeA64AlignUp((n + 1n), 8n) - n)], __th_4);
}

/**
 * Self-test helper: a (data "rs" "raw" s) operand of every length n..0, materialized by xa-be-a64-load-const-reg and laid
 * out by the AArch64 data pipeline from an odd offset, must get an 8-aligned label and >= 1 NUL, and end 8-aligned.
 */
export function xaBeA64RawStrAlignOkP(n: unknown): unknown {
  if ((n < 0n)) {
    return true;
  } else {
    const dm = xaSbPut("rs", ["raw", al_sub("0123456789abcdefghijklmnopqrstuvwxyz", 0n, n)], new Map());
    const st = xaBeA64LoadConstReg([sym("imm-data"), "rs"], 0n, null, dm, [null, null, xaCmodNew()]);
    const forms = xaBeA64X86dataToA64Loop(reverse(xaCmodXcmdata(nth(2n, st))), null);
    const lay = xaBeA64LayoutLoop(forms, 3n, 0n, null, new Map());
    const li = nth(1n, forms);
    if ((al_eq(head(li), sym("lbl")) &&
      (xaBeA64LookupLbl(nth(1n, li), tail(lay), null) === 8n) &&
      (head(lay) === (8n + xaBeA64AlignUp((n + 1n), 8n))))) {
      return xaBeA64RawStrAlignOkP((n - 1n));
    } else {
      return null;
    }
  }
}

/**
 * Self-test helper: an xa-rt-data-bclo static closure record, converted and laid out like AArch64 .data from an odd
 * offset, must self-align to 8 (its tagged value is address + 4) and span exactly 40 bytes.
 */
export function xaBeA64BcloAlignOkP(): unknown {
  const lay = xaBeA64LayoutLoop(
    xaBeA64X86dataToA64Loop(reverse(xaRtDataBclo("c", "f", 1n, null)), null),
    3n,
    0n,
    null,
    new Map()
  );
  return (al_bool((xaBeA64LookupLbl("c", tail(lay), null) === 8n)) && al_bool((head(lay) === 48n)));
}

/** Pack a list of bytes little-endian into 64-bit data words in the module data section. */
export function xaBeA64EmitByteListData(xs: unknown, cm: unknown): unknown {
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
    const qw = xaBeA64U64ToI64((lo32 + (hi32 * 4294967296n)));
    return xaBeA64EmitByteListData(rest, xaCmodEmitData([46n, qw], cm));
  }
}

/** Emit a sequence of 64-bit integer words into the module data section. */
export function xaBeA64EmitI64ListData(xs: unknown, cm: unknown): unknown {
  if ((xs === null)) {
    return cm;
  } else {
    return xaBeA64EmitI64ListData(tail(xs), xaCmodEmitData([46n, head(xs)], cm));
  }
}

/** Pack pairs of 32-bit integers little-endian into 64-bit words in the module data section. */
export function xaBeA64EmitI32ListData(xs: unknown, cm: unknown): unknown {
  if ((xs === null)) {
    return cm;
  } else {
    const w0 = al_mod((head(xs) + 4294967296n), 4294967296n);
    const w1 = (pairp(tail(xs)) ? al_mod((head(tail(xs)) + 4294967296n), 4294967296n) : 0n);
    const rest = (pairp(tail(xs)) ? tail(tail(xs)) : null);
    const qw = xaBeA64U64ToI64((w0 + (w1 * 4294967296n)));
    return xaBeA64EmitI32ListData(rest, xaCmodEmitData([46n, qw], cm));
  }
}

/** Load constant operand into GPR `reg` (reg != x17 if cmod load/adr needed) */
export function xaBeA64LoadConstReg(op: unknown, reg: unknown, boxIntP: unknown, dataMap: unknown, st: unknown): unknown {
  const tag = xaAirVOpTag(op);
  const a1 = xaAirVOpArg1(op);
  if (al_eq(tag, sym("imm-nil"))) {
    return xaBeA64Emit([sym("movz"), reg, 7n, 0n], st);
  } else if (al_eq(tag, sym("imm-t"))) {
    return xaBeA64Emit([sym("adr-ldr-x"), reg, "rt_val_t"], st);
  } else if (al_eq(tag, sym("imm-i"))) {
    if (al_truthy(boxIntP)) {
      if (al_truthy(xaBeA64FixnumFits(a1))) {
        return xaBeA64EmitImm64(reg, (a1 * 8n), st);
      } else {
        const pair = xaCmodInternBig(numberToString(a1), nth(2n, st));
        const lbl = xaObjSym("xbig_", head(pair), tail(pair));
        const st1 = [nth(0n, st), nth(1n, st), tail(pair)];
        return xaBeA64Emit([sym("adr-ldr-x"), reg, lbl], st1);
      }
    } else {
      return xaBeA64EmitImm64(reg, a1, st);
    }
  } else if (al_eq(tag, sym("imm-sym"))) {
    const low = stringDowncase(a1);
    if (al_equal(low, "t")) {
      return xaBeA64Emit([sym("adr-ldr-x"), reg, "rt_val_t"], st);
    } else {
      const pair = xaCmodInternSym(low, nth(2n, st));
      const lbl = xaObjSym("xsym_", head(pair), tail(pair));
      const st1 = [nth(0n, st), nth(1n, st), tail(pair)];
      return xaBeA64Emit([sym("adr-ldr-x"), reg, lbl], st1);
    }
  } else if (al_eq(tag, sym("imm-str"))) {
    if ((al_len(a1) === 0n)) {
      return xaBeA64Emit([sym("adr-ldr-x"), reg, "rt_val_empty_str"], st);
    } else {
      const pair = xaCmodInternStr(a1, nth(2n, st));
      const lbl = xaObjSym("xstr_", head(pair), tail(pair));
      const st1 = [nth(0n, st), nth(1n, st), tail(pair)];
      return xaBeA64Emit([sym("adr-lbl-add"), reg, lbl, 2n], st1);
    }
  } else if (al_eq(tag, sym("imm-f"))) {
    const spbits = xaBeA64FloatSpecialBits(a1);
    if ((!(spbits === null))) {
      if (al_truthy(boxIntP)) {
        return xaBeA64EmitStaticF64Box(spbits, reg, st);
      } else {
        return xaBeA64EmitImm64(reg, spbits, st);
      }
    } else if (al_truthy(xaAirHexImmP(a1))) {
      const hbits = xaBeA64ParseHexI64(a1);
      if (al_truthy(boxIntP)) {
        return xaBeA64EmitStaticF64Box(hbits, reg, st);
      } else {
        return xaBeA64EmitImm64(reg, hbits, st);
      }
    } else {
      const bits = xaBeA64F64ToBits(f64(a1));
      if (al_truthy(boxIntP)) {
        return xaBeA64EmitStaticF64Box(bits, reg, st);
      } else {
        return xaBeA64EmitImm64(reg, bits, st);
      }
    }
  } else if (al_eq(tag, sym("imm-data"))) {
    const entry = ((dataMap === null) ? null : (dataMap.get(a1) ?? null));
    if ((entry === null)) {
      return xaBeA64Emit([sym("movz"), reg, 7n, 0n], st);
    } else {
      const kind = nth(0n, entry);
      const payload = nth(1n, entry);
      if (al_equal(kind, "string")) {
        return xaBeA64LoadConstReg([sym("imm-str"), payload], reg, boxIntP, dataMap, st);
      } else if (al_equal(kind, "bytes")) {
        if (stringp(payload)) {
          return xaBeA64LoadConstReg([sym("imm-str"), payload], reg, boxIntP, dataMap, st);
        } else {
          const lp = xaBeA64NewDataLbl("xba_db_", st);
          const lbl = head(lp);
          const st1 = tail(lp);
          const bs = xaBeA64VecToList(payload);
          const n = xaListLen(bs);
          const aligned = xaBeA64AlignUp((17n + n), 8n);
          const hdr = (16n + (aligned * 256n));
          const cm0 = (() => {
            const __th_1 = nth(2n, st1);
            const __th_2 = xaCmodEmitData([50n], __th_1);
            const __th_3 = xaCmodEmitData([0n, lbl], __th_2);
            const __th_4 = xaCmodEmitData([46n, hdr], __th_3);
            const __th_5 = xaCmodEmitData([46n, n], __th_4);
            return xaBeA64EmitByteListData(bs, __th_5);
          })();
          const cm1 = ((al_mod(n, 8n) === 0n) ? xaCmodEmitData([46n, 0n], cm0) : cm0);
          return xaBeA64Emit([sym("adr-lbl-add"), reg, lbl, 2n], [nth(0n, st1), nth(1n, st1), cm1]);
        }
      } else if (al_equal(kind, "raw")) {
        if (numberp(payload)) {
          return xaBeA64EmitImm64(reg, payload, st);
        } else if (stringp(payload)) {
          const lp = xaBeA64NewDataLbl("xba_dr_", st);
          const lbl = head(lp);
          const st1 = tail(lp);
          const cm1 = xaBeA64EmitRawStrData(lbl, payload, nth(2n, st1));
          return xaBeA64Emit([sym("adr-lbl"), reg, lbl], [nth(0n, st1), nth(1n, st1), cm1]);
        } else if ((pairp(payload) || vecp(payload))) {
          const lp = xaBeA64NewDataLbl("xba_dr_", st);
          const lbl = head(lp);
          const st1 = tail(lp);
          const bs = xaBeA64VecToList(payload);
          const cm1 = xaBeA64EmitByteListData(bs, xaCmodEmitData([0n, lbl], xaCmodEmitData([50n], nth(2n, st1))));
          return xaBeA64Emit([sym("adr-lbl"), reg, lbl], [nth(0n, st1), nth(1n, st1), cm1]);
        } else {
          return xaBeA64Emit([sym("movz"), reg, 0n, 0n], st);
        }
      } else if (al_equal(kind, "symbol")) {
        return xaBeA64LoadConstReg([sym("imm-sym"), al_str(payload)], reg, boxIntP, dataMap, st);
      } else if (al_equal(kind, "bigint")) {
        const dec = (stringp(payload) ? payload : numberToString(payload));
        const pair = xaCmodInternBig(dec, nth(2n, st));
        const lbl = xaObjSym("xbig_", head(pair), tail(pair));
        const st1 = [nth(0n, st), nth(1n, st), tail(pair)];
        return xaBeA64Emit([sym("adr-ldr-x"), reg, lbl], st1);
      } else if (al_equal(kind, "f64")) {
        const s = (f64p(payload) ? f64ToStr(payload) : al_str(payload));
        if ((al_truthy(boxIntP) && f64p(payload) && (xaBeA64FloatSpecialBits(s) === null))) {
          const pair = xaBeA64DataQuote(kind, a1, payload, nth(2n, st));
          const lbl = xaObjSym("xq_", head(pair), tail(pair));
          const st1 = [nth(0n, st), nth(1n, st), tail(pair)];
          return xaBeA64Emit([sym("adr-ldr-x"), reg, lbl], st1);
        } else {
          return xaBeA64LoadConstReg([sym("imm-f"), s], reg, boxIntP, dataMap, st);
        }
      } else if ((al_equal(kind, "u8-vec") || al_equal(kind, "i32-vec") || al_equal(kind, "i64-vec"))) {
        const lp = xaBeA64NewDataLbl("xba_dtv_", st);
        const lbl = head(lp);
        const st1 = tail(lp);
        const xs = ((payload === null) ? null : xaBeA64VecToList(payload));
        const n = xaListLen(xs);
        const knum = (al_equal(kind, "u8-vec") ? 248n : (al_equal(kind, "i32-vec") ? 184n : 136n));
        const eb = (al_equal(kind, "u8-vec") ? 1n : (al_equal(kind, "i32-vec") ? 4n : 8n));
        const aligned = xaBeA64AlignUp((16n + (n * eb)), 8n);
        const hdr = (knum + (aligned * 256n));
        const cm1 = (() => {
          const __th_1 = nth(2n, st1);
          const __th_2 = xaCmodEmitData([50n], __th_1);
          const __th_3 = xaCmodEmitData([0n, lbl], __th_2);
          const __th_4 = xaCmodEmitData([46n, hdr], __th_3);
          return xaCmodEmitData([46n, n], __th_4);
        })();
        const __th_1 = (al_equal(kind, "u8-vec") ? xaBeA64EmitByteListData(xs, cm1) : (al_equal(kind, "i32-vec") ? xaBeA64EmitI32ListData(xs, cm1) : xaBeA64EmitI64ListData(xs, cm1)));
        const __th_2 = [nth(0n, st1), nth(1n, st1), __th_1];
        return xaBeA64Emit([sym("adr-lbl-add"), reg, lbl, 5n], __th_2);
      } else if ((al_equal(kind, "pair") || al_equal(kind, "vec") || al_equal(kind, "map"))) {
        const cm = nth(2n, st);
        const pair = xaBeA64DataQuote(kind, a1, payload, cm);
        const lbl = xaObjSym("xq_", head(pair), tail(pair));
        const st1 = [nth(0n, st), nth(1n, st), tail(pair)];
        return xaBeA64Emit([sym("adr-ldr-x"), reg, lbl], st1);
      } else {
        return xaBeA64Emit([sym("movz"), reg, 7n, 0n], st);
      }
    }
  } else {
    return xaBeA64Emit([sym("movz"), reg, 7n, 0n], st);
  }
}

/** Look up an AIR vreg's concrete AArch64 operand by id, preserving missing-vreg diagnostics. */
export function xaBeA64VregLoc(vname: unknown, locMap: unknown, vmap: unknown, fr: unknown): unknown {
  const vid = xaAirRaVmapGet(vmap, vname);
  if ((vid === null)) {
    throw new Error(("Unknown AIR vreg: " + vname));
  } else {
    const tbl = al_at(fr, 25n);
    const xloc = (vecp(tbl) ? al_vec_ref(tbl, vid) : (tbl.get(vname) ?? null));
    if ((!(xloc === null))) {
      return xloc;
    } else {
      const loc = xaBeA64RaLoc(locMap, vid);
      if ((loc === null)) {
        throw new Error(("Unallocated AIR vreg: " + vname));
      } else {
        return xaBeA64ResolveLocTyped(loc, al_equal(xaAirRaVrepGet(xaBeA64FrVrepM(fr), vid), "simd"), fr);
      }
    }
  }
}

/** Load either a vreg or a constant AIR operand into target GPR `reg`. */
export function xaBeA64LoadOpGpr(op: unknown, reg: unknown, locMap: unknown, vmap: unknown, fr: unknown, boxIntP: unknown, dataMap: unknown, st: unknown): unknown {
  if (al_eq(xaAirVOpTag(op), sym("var"))) {
    return xaBeA64LoadGpr(xaBeA64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr), reg, st);
  } else {
    return xaBeA64LoadConstReg(op, reg, boxIntP, dataMap, st);
  }
}

/**
 * Load a vreg or constant AIR operand into FPR `freg`; f64 immediates take the shortest `movi`/`fmov #imm`/pool form and
 * other constants are staged through `tmp-gpr` (see `xa-be-a64-load-const-fpr`).
 */
export function xaBeA64LoadOpFprWithTmp(op: unknown, freg: unknown, tmpGpr: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const tag = xaAirVOpTag(op);
  if (al_eq(tag, sym("var"))) {
    return xaBeA64LoadFpr(xaBeA64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr), freg, fr, st);
  } else {
    return xaBeA64LoadConstFpr(op, freg, tmpGpr, dataMap, st);
  }
}

/** Load a vreg or constant AIR operand into FPR `freg` using default scratch `x16`. */
export function xaBeA64LoadOpFpr(op: unknown, freg: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  return xaBeA64LoadOpFprWithTmp(op, freg, 16n, locMap, vmap, fr, dataMap, st);
}

/** Materialize a constant AIR operand into a GPR or memory destination (routing mem stores through `x16`). */
export function xaBeA64StoreConstXloc(dstXloc: unknown, op: unknown, boxIntP: unknown, dataMap: unknown, st: unknown): unknown {
  if (al_eq(head(dstXloc), sym("gpr"))) {
    return xaBeA64LoadConstReg(op, tail(dstXloc), boxIntP, dataMap, st);
  } else {
    const __th_1 = st;
    const __th_2 = xaBeA64LoadConstReg(op, 16n, boxIntP, dataMap, __th_1);
    return xaBeA64StoreGpr(dstXloc, 16n, __th_2);
  }
}

/** Move any AIR operand (vreg or constant) into any resolved AArch64 destination. */
export function xaBeA64MoveOpToXloc(dstXloc: unknown, op: unknown, locMap: unknown, vmap: unknown, fr: unknown, boxIntP: unknown, dataMap: unknown, st: unknown): unknown {
  if (al_eq(xaAirVOpTag(op), sym("var"))) {
    const sloc = xaBeA64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr);
    return xaBeA64MovXloc(dstXloc, sloc, fr, st);
  } else if (al_eq(head(dstXloc), sym("fpr"))) {
    return xaBeA64LoadOpFpr(op, tail(dstXloc), locMap, vmap, fr, dataMap, st);
  } else {
    return xaBeA64StoreConstXloc(dstXloc, op, boxIntP, dataMap, st);
  }
}

/** Classify an AIR-L opcode's fixed AArch64 input register constraint family (0 none, 1 memcpy/memset, 2 l.sys). */
export function xaBeA64MirUseKind(opstr: unknown): unknown {
  const n = al_len(opstr);
  if (((n < 5n) || (!(al_at(opstr, 0n) === 108n)))) {
    return 0n;
  } else {
    switch (al_at(opstr, 2n)) {
      case 109n:
      {
        if ((al_equal(opstr, "l.memcpy") || al_equal(opstr, "l.memset"))) {
          return 1n;
        } else {
          return 0n;
        }
      }
      case 115n:
      {
        if (al_equal(opstr, "l.sys")) {
          return 2n;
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
}

/** Bundle per-instruction AArch64 RA use-constraint parameters (op name, arg/ret regs, FP regs, call flag). */
export function xaBeA64MirMkUseCfg(opstr: unknown, target: unknown, fixedCallP: unknown, retP: unknown, lay: unknown): unknown {
  const ukind = (al_truthy(fixedCallP) ? 0n : xaBeA64MirUseKind(opstr));
  const argRegs = (
    al_truthy(fixedCallP)
      ? (al_truthy(retP) ? xaAirRaTgtRets(target) : xaAirRaTgtArgs(target))
      : null
  );
  const nTargs = ((argRegs === null) ? 0n : xaListLen(argRegs));
  const tfp = (al_truthy(fixedCallP) ? xaAirRaTgtFp(target) : null);
  return [ukind, argRegs, tfp, fixedCallP, nTargs, lay, retP];
}

/** Fast O(1) first-byte check whether a normalized RA representation string is `"f64"`, `"f32"`, or `"simd"`. */
export function xaBeA64RepFpSimdP(rh: unknown): unknown {
  return (
    (!(rh === null))
      ? (() => {
        const c0 = al_at(rh, 0n);
        return (
          (al_bool((c0 === 102n)) && (al_equal(rh, "f64") || al_equal(rh, "f32"))) ||
          (al_bool((c0 === 115n)) && al_equal(rh, "simd"))
        );
      })()
      : null
  );
}

/** Fast-path operand use builder for integer/val-only functions (no FP/SIMD vregs, skips `vrep-m` lookups). */
// local
function xaBeA64MirAddUsesNofixedInt(rawArgs: unknown, vmap: unknown, acc: unknown): unknown {
  if ((rawArgs === null)) {
    return reverse(acc);
  } else {
    const a = head(rawArgs);
    if ((!(al_eq(xaAirVOpTag(a), sym("var"))))) {
      return xaBeA64MirAddUsesNofixedInt(tail(rawArgs), vmap, acc);
    } else {
      const vid = xaAirRaVmapGet(vmap, xaAirVOpArg1(a));
      if ((vid === null)) {
        return xaBeA64MirAddUsesNofixedInt(tail(rawArgs), vmap, acc);
      } else {
        return xaBeA64MirAddUsesNofixedInt(tail(rawArgs), vmap, cons(xaAirRaMkUse(vid, sym("any")), acc));
      }
    }
  }
}

/** Fast path translating AIR operand uses with no fixed-register constraints into `'any`/`'fp` MIR use descriptors. */
export function xaBeA64MirAddUsesNofixed(rawArgs: unknown, vmap: unknown, vrepM: unknown, acc: unknown): unknown {
  if ((vrepM === null)) {
    return xaBeA64MirAddUsesNofixedInt(rawArgs, vmap, acc);
  } else if ((rawArgs === null)) {
    return reverse(acc);
  } else {
    const a = head(rawArgs);
    if ((!(al_eq(xaAirVOpTag(a), sym("var"))))) {
      return xaBeA64MirAddUsesNofixed(tail(rawArgs), vmap, vrepM, acc);
    } else {
      const vid = xaAirRaVmapGet(vmap, xaAirVOpArg1(a));
      if ((vid === null)) {
        return xaBeA64MirAddUsesNofixed(tail(rawArgs), vmap, vrepM, acc);
      } else {
        const con = (al_truthy(xaBeA64RepFpSimdP(xaAirRaVrepGet(vrepM, vid))) ? sym("fp") : sym("any"));
        return xaBeA64MirAddUsesNofixed(tail(rawArgs), vmap, vrepM, cons(xaAirRaMkUse(vid, con), acc));
      }
    }
  }
}

/**
 * Translate AIR operand uses into AArch64 RA constraints (x0..x7 / d0..d7 for calls/rets,
 * x0..x2 for memcpy/memset, x8+x0..x5 for Linux AArch64 syscalls), relaxing duplicate fixed vreg uses.
 */
export function xaBeA64MirAddUsesRaw(rawArgs: unknown, rawIdx: unknown, vmap: unknown, vrepM: unknown, ucfg: unknown, gidx: unknown, fidx: unknown, fixedSeen: unknown, acc: unknown): unknown {
  if ((rawArgs === null)) {
    return reverse(acc);
  } else {
    const a = head(rawArgs);
    if ((!(al_eq(xaAirVOpTag(a), sym("var"))))) {
      return xaBeA64MirAddUsesRaw(tail(rawArgs), al_wrap((rawIdx + 1n)), vmap, vrepM, ucfg, gidx, fidx, fixedSeen, acc);
    } else {
      const vid = xaAirRaVmapGet(vmap, xaAirVOpArg1(a));
      if ((vid === null)) {
        return xaBeA64MirAddUsesRaw(tail(rawArgs), al_wrap((rawIdx + 1n)), vmap, vrepM, ucfg, gidx, fidx, fixedSeen, acc);
      } else {
        const fpOrSimd = ((!(vrepM === null)) ? xaBeA64RepFpSimdP(xaAirRaVrepGet(vrepM, vid)) : null);
        const ukind = nth(0n, ucfg);
        const targs = nth(1n, ucfg);
        const tfp = nth(2n, ucfg);
        const fixedCallP = nth(3n, ucfg);
        const nTargs = nth(4n, ucfg);
        const conRaw = (al_truthy(fixedCallP) ? (al_truthy(fpOrSimd) ? (
          al_truthy((
            al_truthy(nth(6n, ucfg))
              ? xaAirIntFpRetRegP(nth(5n, ucfg), fidx)
              : xaAirIntFpArgRegP(nth(5n, ucfg), fidx)
          ))
            ? [sym("fixed"), nth(fidx, tfp)]
            : sym("fp")
        ) : ((gidx < nTargs) ? [sym("fixed"), nth(gidx, targs)] : sym("any"))) : (((ukind === 1n) && (rawIdx < 3n)) ? [sym("fixed"), nth(rawIdx, ["x0", "x1", "x2"])] : (((ukind === 2n) && (rawIdx < 7n)) ? [sym("fixed"), nth(rawIdx, ["x8", "x0", "x1", "x2", "x3", "x4", "x5"])] : (al_truthy(fpOrSimd) ? sym("fp") : sym("any")))));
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
        return xaBeA64MirAddUsesRaw(tail(rawArgs), al_wrap((rawIdx + 1n)), vmap, vrepM, ucfg, gidx1, fidx1, fseen1, cons(xaAirRaMkUse(vid, con), acc));
      }
    }
  }
}

/** Attach AArch64 RA definition constraints (x0 for `l.sys`, x0..x7 / d0..d7 for calls/rets) to instruction defs. */
export function xaBeA64MirBuildDefsLoop(dvids: unknown, idx: unknown, vrepM: unknown, sysP: unknown, trets: unknown, nTrets: unknown, tfp: unknown, callOrRet: unknown, gidx: unknown, fidx: unknown, acc: unknown, lay: unknown): unknown {
  if ((dvids === null)) {
    return reverse(acc);
  } else {
    const vid = head(dvids);
    const fpOrSimd = ((!(vrepM === null)) ? xaBeA64RepFpSimdP(xaAirRaVrepGet(vrepM, vid)) : null);
    const con = (((idx === 0n) && al_truthy(sysP)) ? [sym("fixed"), "x0"] : (al_truthy(callOrRet) ? (al_truthy(fpOrSimd) ? (al_truthy(xaAirIntFpRetRegP(lay, fidx)) ? [sym("fixed"), nth(fidx, tfp)] : sym("fp")) : ((gidx < nTrets) ? [sym("fixed"), nth(gidx, trets)] : sym("any"))) : (al_truthy(fpOrSimd) ? sym("fp") : sym("any"))));
    const gidx1 = ((al_truthy(callOrRet) && (!al_truthy(fpOrSimd))) ? al_wrap((gidx + 1n)) : gidx);
    const fidx1 = ((al_truthy(callOrRet) && al_truthy(fpOrSimd)) ? al_wrap((fidx + 1n)) : fidx);
    return xaBeA64MirBuildDefsLoop(tail(dvids), al_wrap((idx + 1n)), vrepM, sysP, trets, nTrets, tfp, callOrRet, gidx1, fidx1, cons(xaAirRaMkDef(vid, con), acc), lay);
  }
}

/**
 * Build RA MIR definition constraints for an AArch64 instruction using its opcode and call/return ABI registers (the
 * result half of the call's layout `lay`, nil for today's convention).
 */
export function xaBeA64MirBuildDefs(dvids: unknown, idx: unknown, vrepM: unknown, opstr: unknown, target: unknown, callP: unknown, retP: unknown, gidx: unknown, fidx: unknown, acc: unknown, lay: unknown): unknown {
  const callOrRet = (al_truthy(callP) ? callP : retP);
  const sysP = (al_bool((!al_truthy(callOrRet))) && al_equal(opstr, "l.sys"));
  const trets = (al_truthy(callOrRet) ? xaAirRaTgtRets(target) : null);
  const nTrets = (al_truthy(callOrRet) ? xaListLen(trets) : 0n);
  const tfp = (al_truthy(callOrRet) ? xaAirRaTgtFp(target) : null);
  return xaBeA64MirBuildDefsLoop(dvids, idx, vrepM, sysP, trets, nTrets, tfp, callOrRet, gidx, fidx, acc, lay);
}

/** Check whether any vreg in a function carries an FP or SIMD representation so integer-only functions skip `vrep-m` lookups. */
// local
function xaBeA64VregsHasFpP(vregs: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaBeA64RepFpSimdP(al_vec_ref(al_vec_ref(vregs, i), 2n)))) {
    return true;
  } else {
    return xaBeA64VregsHasFpP(vregs, al_wrap((i + 1n)), n);
  }
}

/** Return true when plain `l.alloc` arguments qualify for the constant-size bump-pointer fast path. */
export function xaBeA64AllocConstFastP(args: unknown): unknown {
  if (((args === null) || (tail(args) === null))) {
    return null;
  } else {
    const opSz = nth(0n, args);
    const opHdr = nth(1n, args);
    const szImmP = (al_eq(xaAirVOpTag(opSz), sym("imm-i")) ? xaBeA64I32Fits(xaAirVOpArg1(opSz)) : null);
    const immRawSz = (al_truthy(szImmP) ? xaAirVOpArg1(opSz) : 0n);
    return (
      al_truthy(szImmP)
        ? (
          al_bool((immRawSz > 0n)) &&
          (
            al_bool((immRawSz <= 536870912n)) &&
            (al_bool((al_mod(immRawSz, 8n) === 0n)) && al_eq(xaAirVOpTag(opHdr), sym("imm-i")))
          )
        )
        : null
    );
  }
}

/** Lower one AIR instruction into an RA MIR instruction with safepoint/call/arena/catch flags and clobbers. */
export function xaBeA64MirInst(ins: unknown, vmap: unknown, vrepM: unknown, target: unknown, allCallerClobs: unknown): unknown {
  const opstr = xaBeA64OpStr(xaAirInstOp(ins));
  const c0 = ((al_len(opstr) > 0n) ? al_at(opstr, 0n) : 0n);
  return xaBeA64MirInstOp(ins, opstr, c0, vmap, vrepM, target, allCallerClobs);
}

/** Build MIR defs for a normal non-call non-syscall instruction without loop allocation on 0/1 integer defs. */
// local
function xaBeA64MirPlainDefs(defVids: unknown, vrepM: unknown): unknown {
  if ((defVids === null)) {
    return null;
  } else if (((vrepM === null) && (tail(defVids) === null))) {
    return [xaAirRaMkDef(head(defVids), sym("any"))];
  } else {
    return xaBeA64MirBuildDefsLoop(defVids, 0n, vrepM, null, null, 0n, null, null, 0n, 0n, null, null);
  }
}

/** Lower one AIR instruction using its already-decoded opcode string and leading byte without symbol interning. */
// local
function xaBeA64MirInstOp(ins: unknown, opstr: unknown, c0: unknown, vmap: unknown, vrepM: unknown, target: unknown, allCallerClobs: unknown): unknown {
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
    if (((c2 === 99n) && al_equal(opstr, "l.clo.self"))) {
      return xaAirRaMkMinst(opstr, xaBeA64MirAddUsesNofixed(rawArgs, vmap, vrepM, null), null, null, 0n);
    } else if (((c2 === 97n) && al_equal(opstr, "l.alloc"))) {
      const coldConstP = xaBeA64AllocConstFastP(rawArgs);
      const clobbers = (al_truthy(coldConstP) ? null : ["x0", "x1"]);
      const uses = xaBeA64MirAddUsesNofixed(rawArgs, vmap, vrepM, null);
      const defs = xaBeA64MirPlainDefs(defVids, vrepM);
      return xaAirRaMkMinst(opstr, uses, defs, clobbers, 257n);
    } else if (((c2 === 97n) && al_equal(opstr, "l.alloc.fill"))) {
      const uses = xaBeA64MirAddUsesNofixed(rawArgs, vmap, vrepM, null);
      const defs = xaBeA64MirPlainDefs(defVids, vrepM);
      return xaAirRaMkMinst(opstr, uses, defs, allCallerClobs, 1n);
    } else if (((c2 === 115n) && al_equal(opstr, "l.store.wb"))) {
      return xaAirRaMkMinst(
        opstr,
        xaBeA64MirAddUsesNofixed(rawArgs, vmap, vrepM, null),
        null,
        allCallerClobs,
        0n
      );
    } else if (((c2 === 109n) && (al_equal(opstr, "l.memcpy") || al_equal(opstr, "l.memset")))) {
      const uses = xaBeA64MirAddUsesRaw(rawArgs, 0n, vmap, vrepM, [1n, null, null, null, 0n], 0n, 0n, null, null);
      const clobbers = (al_equal(opstr, "l.memset") ? allCallerClobs : ["x0", "x1", "x2", "x3"]);
      return xaAirRaMkMinst(opstr, uses, null, clobbers, 0n);
    } else if (((c2 === 115n) && al_equal(opstr, "l.sys"))) {
      const uses = xaBeA64MirAddUsesRaw(rawArgs, 0n, vmap, vrepM, [2n, null, null, null, 0n], 0n, 0n, null, null);
      const defs = (
        (defVids === null)
          ? null
          : xaBeA64MirBuildDefsLoop(defVids, 0n, vrepM, true, null, 0n, null, null, 0n, 0n, null, null)
      );
      return xaAirRaMkMinst(opstr, uses, defs, ["x0", "x1", "x2", "x3", "x4", "x5", "x8"], 0n);
    } else if (((c2 === 105n) && al_equal(opstr, "l.isa"))) {
      const ka = xaAirVGetAttr(xaAirInstAttrs(ins), "isa");
      const kind = (((!(ka === null)) && stringp(tail(ka))) ? tail(ka) : "");
      const clobbers = ((al_equal(kind, "a64-hvc0") || al_equal(kind, "a64-smc0")) ? cons("flags", allCallerClobs) : ((al_equal(kind, "a64-rndr") || al_equal(kind, "a64-rndrrs")) ? ["flags"] : null));
      const uses = xaBeA64MirAddUsesNofixed(rawArgs, vmap, vrepM, null);
      const defs = xaBeA64MirPlainDefs(defVids, vrepM);
      return xaAirRaMkMinst(opstr, uses, defs, clobbers, 0n);
    } else {
      const uses = xaBeA64MirAddUsesNofixed(rawArgs, vmap, vrepM, null);
      const defs = xaBeA64MirPlainDefs(defVids, vrepM);
      return xaAirRaMkMinst(opstr, uses, defs, null, 0n);
    }
  } else if (((c0 === 118n) ||
    ((c0 === 104n) && (al_equal(opstr, "h.const") || al_equal(opstr, "h.refine"))))) {
    const uses = xaBeA64MirAddUsesNofixed(rawArgs, vmap, vrepM, null);
    const defs = xaBeA64MirPlainDefs(defVids, vrepM);
    return xaAirRaMkMinst(opstr, uses, defs, null, 0n);
  } else if (((c0 === 99n) && al_equal(opstr, "call.ext"))) {
    const cargs = ((pairp(rawArgs) && pairp(tail(rawArgs))) ? tail(tail(rawArgs)) : null);
    const uses = xaBeA64MirAddUsesNofixed(cargs, vmap, vrepM, null);
    const defs = (
      (defVids === null)
        ? null
        : xaBeA64MirBuildDefs(defVids, 0n, vrepM, opstr, target, true, null, 0n, 0n, null, null)
    );
    const clobs = xaAppendFast(allCallerClobs, xaAirRaTgtRoot(target));
    return xaAirRaMkMinst(opstr, uses, defs, clobs, 3n);
  } else if (((c0 === 99n) && al_equal(opstr, "call.ext.raw"))) {
    const cargs = ((pairp(rawArgs) && pairp(tail(rawArgs))) ? tail(tail(rawArgs)) : null);
    const uses = xaBeA64MirAddUsesNofixed(cargs, vmap, vrepM, null);
    const defs = (
      (defVids === null)
        ? null
        : xaBeA64MirBuildDefs(defVids, 0n, vrepM, opstr, target, true, null, 0n, 0n, null, null)
    );
    return xaAirRaMkMinst(opstr, uses, defs, allCallerClobs, 2n);
  } else {
    const attrs = xaAirInstAttrs(ins);
    const callP = (
      (c0 === 99n)
        ? (
          al_equal(opstr, "call") ||
          (al_equal(opstr, "call.u") || (al_equal(opstr, "call.clo") || al_equal(opstr, "call.rt")))
        )
        : al_equal(opstr, "h.mv.call")
    );
    const cloCallP = (al_equal(opstr, "call.clo") || al_equal(opstr, "h.mv.call"));
    const rtCallP = (al_bool((c0 === 99n)) && al_equal(opstr, "call.rt"));
    const rtCallee = ((al_truthy(rtCallP) && pairp(rawArgs)) ? xaAirVCalleeName(rawArgs) : null);
    const rtGcP = ((rtCallee === null) ? true : al_bool((!al_truthy(xaBeA64RtNogcP(rtCallee)))));
    const nogcCallP = (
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
    const clobbers = (
      (al_truthy(callP) || al_truthy(arenaExitP) || al_truthy(safepointP) || al_truthy(arenaEnterP))
        ? allCallerClobs
        : null
    );
    const varRtP = (al_truthy(rtCallP) ? ((!(rtCallee === null)) ? xaBeA64RtVariadicP(rtCallee) : null) : null);
    const lay = (al_truthy(callP) ? xaAirIntCallLayout(ins, target) : null);
    const fixedCallP = (al_truthy(callP) ? (al_bool((!al_truthy(cloCallP))) && al_bool((!al_truthy(varRtP)))) : null);
    const uses = (
      al_truthy(fixedCallP)
        ? (() => {
          const ucfg = xaBeA64MirMkUseCfg(opstr, target, true, null, lay);
          return xaBeA64MirAddUsesRaw(rawArgs, 0n, vmap, vrepM, ucfg, 0n, 0n, null, null);
        })()
        : xaBeA64MirAddUsesNofixed(rawArgs, vmap, vrepM, null)
    );
    const defs = (
      (defVids === null)
        ? null
        : xaBeA64MirBuildDefs(defVids, 0n, vrepM, opstr, target, callP, null, 0n, 0n, null, lay)
    );
    return xaAirRaMkMinst(opstr, uses, defs, clobbers, flags);
  }
}

/** Collect `l.clo.self` destination vreg ids in one block so closure-self is captured from `x9` at entry. */
export function xaBeA64CollectCloSelfInsts(insts: unknown, i: unknown, n: unknown, vmap: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = xaAirInstOp(ins);
    if ((al_eq(op, sym("l.clo.self")) || al_equal(op, "l.clo.self"))) {
      const dvids = xaAirRaBridgeDstVids(xaAirInstDsts(ins), vmap, null);
      return xaBeA64CollectCloSelfInsts(insts, al_wrap((i + 1n)), n, vmap, xaRevPrepend(dvids, acc));
    } else {
      return xaBeA64CollectCloSelfInsts(insts, al_wrap((i + 1n)), n, vmap, acc);
    }
  }
}

/** Scan all blocks for `l.clo.self` destinations to attach them to the entry block's live parameters. */
export function xaBeA64CollectCloSelfBlks(blocks: unknown, i: unknown, n: unknown, vmap: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const blk = xaAirVBlkAt(blocks, i);
    const insts = xaAirBlkInsts(blk);
    const acc1 = xaBeA64CollectCloSelfInsts(insts, 0n, xaAirVNinsts(insts), vmap, acc);
    return xaBeA64CollectCloSelfBlks(blocks, al_wrap((i + 1n)), n, vmap, acc1);
  }
}

/** Lower a block's AIR instructions into a list of RA MIR instructions. */
export function xaBeA64MirInstsLoop(insts: unknown, i: unknown, n: unknown, vmap: unknown, vrepM: unknown, target: unknown, allCallerClobs: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaBeA64MirInstsLoop(insts, al_wrap((i + 1n)), n, vmap, vrepM, target, allCallerClobs, cons(xaBeA64MirInst(xaAirVInstAt(insts, i), vmap, vrepM, target, allCallerClobs), acc));
  }
}

/**
 * Lower a block's AIR instructions into reversed RA MIR order while collecting flag bitmask (bit 512 for `h.case`)
 * and `l.clo.self` destination vreg ids in one pass.
 */
// local
function xaBeA64MirInstsRevCs(insts: unknown, i: unknown, n: unknown, vmap: unknown, vrepM: unknown, target: unknown, allCallerClobs: unknown, acc: unknown, fmask: unknown, csAcc: unknown): unknown {
  if ((i >= n)) {
    return [acc, fmask, csAcc];
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = xaBeA64OpStr(xaAirInstOp(ins));
    const c0 = ((al_len(op) > 0n) ? al_at(op, 0n) : 0n);
    const mi = xaBeA64MirInstOp(ins, op, c0, vmap, vrepM, target, allCallerClobs);
    const cs1 = (
      ((c0 === 108n) && (al_len(op) > 2n) && (al_at(op, 2n) === 99n) && al_equal(op, "l.clo.self"))
        ? xaRevPrepend(xaAirRaBridgeDstVids(xaAirInstDsts(ins), vmap, null), csAcc)
        : csAcc
    );
    const extra = (((c0 === 104n) && al_equal(op, "h.case")) ? 512n : 0n);
    return xaBeA64MirInstsRevCs(insts, al_wrap((i + 1n)), n, vmap, vrepM, target, allCallerClobs, cons(mi, acc), (fmask | (xaAirRaMinstFlags(mi) | extra)), cs1);
  }
}

/** Lower a block's AIR instructions into reversed RA MIR order while OR-ing their safepoint/call/catch flag bitmask. */
export function xaBeA64MirInstsRev(insts: unknown, i: unknown, n: unknown, vmap: unknown, vrepM: unknown, target: unknown, allCallerClobs: unknown, acc: unknown, fmask: unknown): unknown {
  const r = xaBeA64MirInstsRevCs(insts, i, n, vmap, vrepM, target, allCallerClobs, acc, fmask, null);
  return cons(head(r), head(tail(r)));
}

/**
 * Lower all AIR blocks and terminators into RA MIR blocks while collecting `l.clo.self` vreg ids,
 * `h.case` hints, frame-retaining tailcall safepoints, and abnormal catch edges in a single pass.
 */
// local
function xaBeA64MirBlocksLoopCs(blocks: unknown, i: unknown, n: unknown, bmap: unknown, bpvids: unknown, vmap: unknown, vrepM: unknown, abnEdgesM: unknown, target: unknown, allCallerClobs: unknown, blkAcc: unknown, spP: unknown, catchP: unknown, csAcc: unknown, fnLay: unknown): unknown {
  if ((i >= n)) {
    const csVids = ((csAcc === null) ? null : reverse(csAcc));
    const mblks0 = xaAirListToVec(reverse(blkAcc));
    const mblks = (
      (pairp(csVids) && (al_len(mblks0) > 0n))
        ? (() => {
          const b0 = al_vec_ref(mblks0, 0n);
          return mapPut(mblks0, 0n, mapPut(b0, 3n, xaAppendFast(al_vec_ref(b0, 3n), csVids)));
        })()
        : mblks0
    );
    return [mblks, spP, catchP, csVids];
  } else {
    const blk = xaAirVBlkAt(blocks, i);
    const bname = xaAirBlkName(blk);
    const battrs = xaAirBlkAttrs(blk);
    const coldP = (pairp(battrs) ? xaAirVHasAttrP(battrs, "cold") : null);
    const handlerP = (pairp(battrs) ? xaAirVHasAttrP(battrs, "handler") : null);
    const params = al_vec_ref(bpvids, i);
    const insts = xaAirBlkInsts(blk);
    const ni = xaAirVNinsts(insts);
    const miRes = xaBeA64MirInstsRevCs(insts, 0n, ni, vmap, vrepM, target, allCallerClobs, null, 0n, csAcc);
    const minstsRev = nth(0n, miRes);
    const bodyFmask = nth(1n, miRes);
    const csAcc1 = nth(2n, miRes);
    const tm = xaAirBlkTerm(blk);
    const tmOp = xaBeA64OpStr(xaAirTermOp(tm));
    const tmArgs = xaAirTermArgs(tm);
    const tcallP = xaAirVTailcallOpP(tmOp);
    const cloTcallP = al_equal(tmOp, "tailcall.clo");
    const retP = al_equal(tmOp, "ret");
    const cretP = al_equal(tmOp, "h.catch-ret");
    const userTrapP = (
      al_equal(tmOp, "trap") &&
      (pairp(tmArgs) && al_equal(xaBeA64OpStr(xaAirVOpArg1(head(tmArgs))), "user"))
    );
    const varTrtP = (
      al_equal(tmOp, "tailcall.rt")
        ? (pairp(tmArgs) ? xaBeA64RtVariadicP(xaAirVCalleeName(tmArgs)) : null)
        : null
    );
    const tmFixedCallP = (
      al_truthy((al_truthy(retP) ? retP : tcallP))
        ? (al_bool((!al_truthy(cloTcallP))) && al_bool((!al_truthy(varTrtP))))
        : null
    );
    const tmUses = (
      al_truthy(tmFixedCallP)
        ? (() => {
          const tmUcfg = xaBeA64MirMkUseCfg(tmOp, target, true, retP, xaAirIntTermLayout(tm, tmOp, fnLay, target));
          return xaBeA64MirAddUsesRaw(tmArgs, 0n, vmap, vrepM, tmUcfg, 0n, 0n, null, null);
        })()
        : xaBeA64MirAddUsesNofixed(tmArgs, vmap, vrepM, null)
    );
    const tmFlags = ((al_truthy(tcallP) ? 2n : 0n) | (
      (al_truthy(cloTcallP) || al_truthy(varTrtP) || al_truthy(cretP) || al_truthy(userTrapP))
        ? 1n
        : 0n
    ));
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
    const normSuccs = xaAirRaIsetFromList(((head(hcaseRefs) === null) ? head(trefs) : xaAppendFast(head(hcaseRefs), head(trefs))));
    const succs = ((abnSuccs === null) ? normSuccs : xaAirRaIsetUnion(abnSuccs, normSuccs));
    const ecs = ((tail(hcaseRefs) === null) ? tail(trefs) : xaAppendFast(tail(hcaseRefs), tail(trefs)));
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
    return xaBeA64MirBlocksLoopCs(blocks, al_wrap((i + 1n)), n, bmap, bpvids, vmap, vrepM, abnEdgesM, target, allCallerClobs, cons(mblk, blkAcc), (al_truthy(spP) ? spP : blkSp), (al_truthy(catchP) ? catchP : blkCatch), csAcc1, fnLay);
  }
}

/**
 * Lower all AIR blocks and terminators into RA MIR blocks, marking frame-retaining tailcalls
 * (`tailcall.clo`, variadic `tailcall.rt`) as safepoints and attaching abnormal catch edges.
 */
export function xaBeA64MirBlocksLoop(blocks: unknown, i: unknown, n: unknown, bmap: unknown, bpvids: unknown, vmap: unknown, vrepM: unknown, abnEdgesM: unknown, target: unknown, allCallerClobs: unknown, cloSelfVids: unknown, blkAcc: unknown, spP: unknown, catchP: unknown): unknown {
  const res = xaBeA64MirBlocksLoopCs(blocks, i, n, bmap, bpvids, vmap, vrepM, abnEdgesM, target, allCallerClobs, blkAcc, spP, catchP, null, null);
  const mblks0 = nth(0n, res);
  const mblks = (
    (pairp(cloSelfVids) && (nth(3n, res) === null) && (al_len(mblks0) > 0n))
      ? (() => {
        const b0 = al_vec_ref(mblks0, 0n);
        return mapPut(mblks0, 0n, mapPut(b0, 3n, xaAppendFast(al_vec_ref(b0, 3n), cloSelfVids)));
      })()
      : mblks0
  );
  return [mblks, nth(1n, res), nth(2n, res)];
}

/** Fast pre-check for any `handler` block so catch-reachability worklist is skipped in non-catching functions. */
export function xaBeA64AnyHandlerBlkP(blocks: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(xaAirVBlkAt(blocks, i)), "handler"))) {
    return true;
  } else {
    return xaBeA64AnyHandlerBlkP(blocks, al_wrap((i + 1n)), n);
  }
}

/** Read vreg use count from either a dense `(vmap . i64-vec)` pair or a legacy HAMT map (nil when 0/absent). */
export function xaBeA64UseCntGet(useCnt: unknown, vname: unknown): unknown {
  if (mapp(useCnt)) {
    return (useCnt.get(vname) ?? null);
  } else {
    const vid = xaAirRaVmapGet(head(useCnt), vname);
    if ((vid === null)) {
      return null;
    } else {
      const c = al_vec_ref(tail(useCnt), vid);
      if ((c > 0n)) {
        return c;
      } else {
        return null;
      }
    }
  }
}

/** Test whether `vname` has at least one recorded use in either a dense `(vmap . i64-vec)` pair or a legacy HAMT map. */
export function xaBeA64UseCntHas(useCnt: unknown, vname: unknown): unknown {
  if (mapp(useCnt)) {
    return al_bool(useCnt.has(vname));
  } else {
    const vid = xaAirRaVmapGet(head(useCnt), vname);
    return (al_bool((!(vid === null))) && al_bool((al_vec_ref(tail(useCnt), vid) > 0n)));
  }
}

/**
 * Single self-tail-recursive 6-arg scanner counting all vreg uses across all blocks directly into mutable `!i64-vec` `uvec`
 * (`binfo = (vec blks nb vmap)`, `iinfo = (cons insts ni)`). Zero HAMT allocations and zero cross-function `!i64-vec` calls.
 */
// local
/** @unique uvec: !i64-vec */
function xaBeA64CountFnUsesLoop(binfo: unknown, bi: unknown, iinfo: unknown, ii: unknown, ops: unknown, uvec: bigint[]): unknown {
  if (pairp(ops)) {
    const op = head(ops);
    const rest = tail(ops);
    const tag = xaAirVOpTag(op);
    if (al_eq(tag, sym("var"))) {
      const vid = xaAirRaVmapGet(al_at(binfo, 2n), xaAirVOpArg1(op));
      return xaBeA64CountFnUsesLoop(binfo, bi, iinfo, ii, rest, ((vid === null) ? uvec : i64VecSet(uvec, vid, al_wrap((al_vec_ref(uvec, vid) + 1n)))));
    } else if (al_eq(tag, sym("blk-ref"))) {
      const ba = xaAirVOpArg2(op);
      return xaBeA64CountFnUsesLoop(binfo, bi, iinfo, ii, ((ba === null) ? rest : xaAppendFast(ba, rest)), uvec);
    } else if (al_eq(tag, sym("sw-arm"))) {
      const ba = xaAirVOpArg2(xaAirVOpArg2(op));
      return xaBeA64CountFnUsesLoop(binfo, bi, iinfo, ii, ((ba === null) ? rest : xaAppendFast(ba, rest)), uvec);
    } else {
      return xaBeA64CountFnUsesLoop(binfo, bi, iinfo, ii, rest, uvec);
    }
  } else if (((!(iinfo === null)) && (ii < tail(iinfo)))) {
    return xaBeA64CountFnUsesLoop(binfo, bi, iinfo, al_wrap((ii + 1n)), xaAirInstArgs(xaAirVInstAt(head(iinfo), ii)), uvec);
  } else if ((!(iinfo === null))) {
    const tm = xaAirBlkTerm(xaAirVBlkAt(al_at(binfo, 0n), bi));
    return xaBeA64CountFnUsesLoop(binfo, al_wrap((bi + 1n)), null, 0n, ((tm === null) ? null : xaAirTermArgs(tm)), uvec);
  } else if ((bi < al_at(binfo, 1n))) {
    const blk = xaAirVBlkAt(al_at(binfo, 0n), bi);
    const insts = xaAirBlkInsts(blk);
    const ni = xaAirVNinsts(insts);
    if ((ni > 0n)) {
      return xaBeA64CountFnUsesLoop(binfo, bi, cons(insts, ni), 1n, xaAirInstArgs(xaAirVInstAt(insts, 0n)), uvec);
    } else {
      const tm = xaAirBlkTerm(blk);
      return xaBeA64CountFnUsesLoop(binfo, al_wrap((bi + 1n)), null, 0n, ((tm === null) ? null : xaAirTermArgs(tm)), uvec);
    }
  } else {
    return uvec;
  }
}

/** Accumulate per-vreg use counts across all blocks into a dense `!i64-vec` with zero HAMT allocations. */
export function xaBeA64CountFnUsesV(blks: unknown, nblks: unknown, vmap: unknown, nVregs: unknown): unknown {
  return xaBeA64CountFnUsesLoop([blks, nblks, vmap], 0n, null, 0n, null, new Array(al_idx(nVregs)).fill(0n));
}

/** Update fused `(mx hc hfp cmap)` scan tuple for one instruction during MIR lowering (zero allocation on plain ALU/mem ops). */
// local
function xaBeA64MirScanInst(ins: unknown, op: unknown, c0: unknown, valtbl: unknown, fnLblMap: unknown, sc: unknown): unknown {
  if ((c0 === 108n)) {
    const c2 = ((al_len(op) > 2n) ? al_at(op, 2n) : 0n);
    if (((c2 === 97n) && al_equal(op, "l.alloc"))) {
      return [nth(0n, sc), true, nth(2n, sc), xaBeA64CallUsePut(nth(3n, sc), "rt_alloc", 1n)];
    } else if (((c2 === 97n) && al_equal(op, "l.alloc.fill"))) {
      return [
        xaBeA64Max2(nth(0n, sc), 1n),
        true,
        nth(2n, sc),
        xaBeA64CallUsePut(xaBeA64CallUsePut(nth(3n, sc), "rt_alloc", 1n), "rt_rem_slot", 3n)
      ];
    } else if (((c2 === 115n) && al_equal(op, "l.store.wb"))) {
      return [nth(0n, sc), true, nth(2n, sc), xaBeA64CallUsePut(nth(3n, sc), "rt_rem_slot", 3n)];
    } else if (((c2 === 109n) && al_equal(op, "l.memset"))) {
      if (al_truthy(nth(1n, sc))) {
        return sc;
      } else {
        return [nth(0n, sc), true, nth(2n, sc), nth(3n, sc)];
      }
    } else if (((c2 === 102n) && al_equal(op, "l.fp.get"))) {
      if (al_truthy(nth(2n, sc))) {
        return sc;
      } else {
        return [nth(0n, sc), nth(1n, sc), true, nth(3n, sc)];
      }
    } else {
      return sc;
    }
  } else if ((c0 === 99n)) {
    const args = xaAirInstArgs(ins);
    if ((al_equal(op, "call") || al_equal(op, "call.u"))) {
      const flbl = xaBeA64FnLbl(xaAirVCalleeName(args), fnLblMap);
      return [
        nth(0n, sc),
        true,
        nth(2n, sc),
        xaBeA64CallUsePut(nth(3n, sc), flbl, xaBeA64ArgsGprMask(tail(args), valtbl))
      ];
    } else if ((al_equal(op, "call.ext") || al_equal(op, "call.ext.raw"))) {
      if (al_truthy(nth(1n, sc))) {
        return sc;
      } else {
        return [nth(0n, sc), true, nth(2n, sc), nth(3n, sc)];
      }
    } else if (al_equal(op, "call.rt")) {
      const rtName = xaAirVCalleeName(args);
      const varP = (stringp(rtName) ? xaBeA64RtVariadicP(rtName) : null);
      const need = (al_truthy(varP) ? xaBeA64Max2(0n, al_wrap((xaListLen(args) - 1n))) : 0n);
      const cm1 = (
        stringp(rtName)
          ? xaBeA64CallUsePut(
            nth(3n, sc),
            rtName,
            (al_truthy(varP) ? 3n : xaBeA64ArgsGprMask(tail(args), valtbl))
          )
          : nth(3n, sc)
      );
      return [xaBeA64Max2(nth(0n, sc), need), true, nth(2n, sc), cm1];
    } else if (al_equal(op, "call.clo")) {
      const need = xaBeA64Max2(0n, al_wrap((xaListLen(args) - 1n)));
      return [
        xaBeA64Max2(nth(0n, sc), need),
        true,
        nth(2n, sc),
        xaBeA64CallUsePut(nth(3n, sc), "rt_call_clo", 7n)
      ];
    } else {
      return sc;
    }
  } else if ((c0 === 104n)) {
    const args = xaAirInstArgs(ins);
    if (al_equal(op, "h.mv.call")) {
      const need = xaBeA64Max2(0n, al_wrap((xaListLen(args) - 1n)));
      return [
        xaBeA64Max2(nth(0n, sc), need),
        true,
        nth(2n, sc),
        xaBeA64CallUsePut(nth(3n, sc), "rt_call_clo", 7n)
      ];
    } else if (al_equal(op, "h.arena.enter")) {
      return [nth(0n, sc), true, nth(2n, sc), xaBeA64CallUsePut(nth(3n, sc), "rt_arena_enter", 0n)];
    } else if (al_equal(op, "h.arena.exit")) {
      const mvP = al_bool((xaListLen(xaAirInstDsts(ins)) > 1n));
      const need = (al_truthy(mvP) ? xaListLen(args) : 0n);
      return [
        xaBeA64Max2(nth(0n, sc), need),
        true,
        nth(2n, sc),
        xaBeA64CallUsePut(
          nth(3n, sc),
          (al_truthy(mvP) ? "rt_arena_exit_mv" : "rt_arena_exit"),
          (al_truthy(mvP) ? 0n : 1n)
        )
      ];
    } else if (al_equal(op, "h.clo.new")) {
      const na = xaListLen(args);
      if ((na > 1n)) {
        return [
          xaBeA64Max2(nth(0n, sc), na),
          true,
          nth(2n, sc),
          xaBeA64CallUsePut(xaBeA64CallUsePut(nth(3n, sc), "rt_alloc_clo", 15n), "rt_rem_slot", 3n)
        ];
      } else {
        return sc;
      }
    } else if (al_equal(op, "h.catch.enter")) {
      if (al_truthy(nth(1n, sc))) {
        return sc;
      } else {
        return [nth(0n, sc), true, nth(2n, sc), nth(3n, sc)];
      }
    } else {
      return sc;
    }
  } else {
    return sc;
  }
}

/**
 * Compact 7-arg fused MIR + frame/callee-mask instruction loop
 * (`menv = (vec blocks bmap bpvids vmap vrep-m abn target clobs valtbl fn-lbl-map nhr-m fn-lay csp-ok)`); bit 1024 of
 * the seed `fmask` marks a cold block whose safepoint calls become cold safepoints (xa-be-a64-mir-cold-call).
 */
// local
function xaBeA64MirInstsRevScan(insts: unknown, i: unknown, n: unknown, menv: unknown, acc: unknown, fmask: unknown, csSc: unknown): unknown {
  if ((i >= n)) {
    return [acc, fmask, head(csSc), tail(csSc)];
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = xaBeA64OpStr(xaAirInstOp(ins));
    const c0 = ((al_len(op) > 0n) ? al_at(op, 0n) : 0n);
    const vmap = al_at(menv, 3n);
    const mi0 = xaBeA64NhrDemoteCall(
      xaBeA64MirInstOp(ins, op, c0, vmap, al_at(menv, 4n), al_at(menv, 6n), al_at(menv, 7n)),
      ins,
      op,
      c0,
      al_at(menv, 10n)
    );
    const mi = (((fmask & 1024n) === 0n) ? mi0 : xaBeA64MirColdCall(op, mi0));
    const cs0 = head(csSc);
    const sc0 = tail(csSc);
    const cs1 = (
      ((c0 === 108n) && (al_len(op) > 2n) && (al_at(op, 2n) === 99n) && al_equal(op, "l.clo.self"))
        ? xaRevPrepend(xaAirRaBridgeDstVids(xaAirInstDsts(ins), vmap, null), cs0)
        : cs0
    );
    const sc1 = xaBeA64MirScanInst(ins, op, c0, al_at(menv, 8n), al_at(menv, 9n), sc0);
    const extra = (((c0 === 104n) && al_equal(op, "h.case")) ? 512n : 0n);
    return xaBeA64MirInstsRevScan(insts, al_wrap((i + 1n)), n, menv, cons(mi, acc), (fmask | (xaAirRaMinstFlags(mi) | extra)), ((al_eq(cs1, cs0) && al_eq(sc1, sc0)) ? csSc : cons(cs1, sc1)));
  }
}

/**
 * Compact 7-arg fused MIR + frame/callee-mask block loop skipping `blk-refs-loop` on non-CFG terminators.
 * `bflags`: bit 0 = `sp-p`, bit 1 = `catch-p`, bit 2 = `has-sw`.
 */
// local
function xaBeA64MirBlocksLoopScan(i: unknown, n: unknown, menv: unknown, blkAcc: unknown, bflags: unknown, csAcc: unknown, sc: unknown): unknown {
  if ((i >= n)) {
    const csVids = ((csAcc === null) ? null : reverse(csAcc));
    const mblks0 = xaAirListToVec(reverse(blkAcc));
    const mblks = (
      (pairp(csVids) && (al_len(mblks0) > 0n))
        ? (() => {
          const b0 = al_vec_ref(mblks0, 0n);
          return mapPut(mblks0, 0n, mapPut(b0, 3n, xaAppendFast(al_vec_ref(b0, 3n), csVids)));
        })()
        : mblks0
    );
    return [
      mblks,
      al_bool((!((bflags & 1n) === 0n))),
      al_bool((!((bflags & 2n) === 0n))),
      csVids,
      [nth(0n, sc), nth(1n, sc), al_bool((!((bflags & 4n) === 0n))), nth(2n, sc)],
      nth(3n, sc)
    ];
  } else {
    const blocks = al_at(menv, 0n);
    const bmap = al_at(menv, 1n);
    const bpvids = al_at(menv, 2n);
    const vmap = al_at(menv, 3n);
    const vrepM = al_at(menv, 4n);
    const abnEdgesM = al_at(menv, 5n);
    const target = al_at(menv, 6n);
    const valtbl = al_at(menv, 8n);
    const fnLblMap = al_at(menv, 9n);
    const blk = xaAirVBlkAt(blocks, i);
    const bname = xaAirBlkName(blk);
    const battrs = xaAirBlkAttrs(blk);
    const coldP = (pairp(battrs) ? xaAirVHasAttrP(battrs, "cold") : null);
    const handlerP = (pairp(battrs) ? xaAirVHasAttrP(battrs, "handler") : null);
    const params = al_vec_ref(bpvids, i);
    const insts = xaAirBlkInsts(blk);
    const ni = xaAirVNinsts(insts);
    const miRes = xaBeA64MirInstsRevScan(insts, 0n, ni, menv, null, ((al_truthy(coldP) && (al_len(menv) > 12n) && al_truthy(al_at(menv, 12n))) ? 1024n : 0n), cons(csAcc, sc));
    const minstsRev = nth(0n, miRes);
    const bodyFmask = nth(1n, miRes);
    const csAcc1 = nth(2n, miRes);
    const sc1 = nth(3n, miRes);
    const tm = xaAirBlkTerm(blk);
    const tmOp = xaBeA64OpStr(xaAirTermOp(tm));
    const tmArgs = xaAirTermArgs(tm);
    const tc0 = ((al_len(tmOp) > 0n) ? al_at(tmOp, 0n) : 0n);
    const tcallP = ((tc0 === 116n) ? xaAirVTailcallOpP(tmOp) : null);
    const cloTcallP = (al_truthy(tcallP) ? al_equal(tmOp, "tailcall.clo") : null);
    const retP = (al_bool((tc0 === 114n)) && al_equal(tmOp, "ret"));
    const cretP = (al_bool((tc0 === 104n)) && al_equal(tmOp, "h.catch-ret"));
    const userTrapP = (
      al_bool((tc0 === 116n)) &&
      (
        al_equal(tmOp, "trap") &&
        (pairp(tmArgs) && al_equal(xaBeA64OpStr(xaAirVOpArg1(head(tmArgs))), "user"))
      )
    );
    const varTrtP = (
      al_truthy(tcallP)
        ? (
          al_equal(tmOp, "tailcall.rt")
            ? (pairp(tmArgs) ? xaBeA64RtVariadicP(xaAirVCalleeName(tmArgs)) : null)
            : null
        )
        : null
    );
    const tmFixedCallP = (
      al_truthy((al_truthy(retP) ? retP : tcallP))
        ? (al_bool((!al_truthy(cloTcallP))) && al_bool((!al_truthy(varTrtP))))
        : null
    );
    const tmUses = (
      al_truthy(tmFixedCallP)
        ? (() => {
          const tmUcfg = xaBeA64MirMkUseCfg(tmOp, target, true, retP, xaAirIntTermLayout(tm, tmOp, al_at(menv, 11n), target));
          return xaBeA64MirAddUsesRaw(tmArgs, 0n, vmap, vrepM, tmUcfg, 0n, 0n, null, null);
        })()
        : xaBeA64MirAddUsesNofixed(tmArgs, vmap, vrepM, null)
    );
    const tmFlags = ((al_truthy(tcallP) ? 2n : 0n) | (
      (al_truthy(cloTcallP) || al_truthy(varTrtP) || al_truthy(cretP) || al_truthy(userTrapP))
        ? 1n
        : 0n
    ));
    const tmMinst = xaAirRaMkMinst(tmOp, tmUses, null, null, tmFlags);
    const minsts = reverse(cons(tmMinst, minstsRev));
    const allFmask = (bodyFmask | tmFlags);
    const hcaseRefs = (
      ((bodyFmask & 512n) === 0n)
        ? cons(null, null)
        : xaAirRaBridgeHcaseRefsInsts(insts, 0n, ni, bmap, bpvids, vmap, null, null)
    );
    const hasCfgP = (
      (al_bool((tc0 === 98n)) && al_equal(tmOp, "br")) ||
      (
        (al_bool((tc0 === 106n)) && al_equal(tmOp, "jump")) ||
        (al_bool((tc0 === 115n)) && al_equal(tmOp, "switch"))
      )
    );
    const trefs = (
      al_truthy(hasCfgP)
        ? xaAirRaBridgeBlkRefsLoop(tmArgs, bmap, bpvids, vmap, null, null)
        : cons(null, null)
    );
    const abnSuccs = (abnEdgesM.get(i) ?? null);
    const normSuccs = xaAirRaIsetFromList(((head(hcaseRefs) === null) ? head(trefs) : xaAppendFast(head(hcaseRefs), head(trefs))));
    const succs = ((abnSuccs === null) ? normSuccs : xaAirRaIsetUnion(abnSuccs, normSuccs));
    const ecs = ((tail(hcaseRefs) === null) ? tail(trefs) : xaAppendFast(tail(hcaseRefs), tail(trefs)));
    const ceTargets = (
      (!((bodyFmask & 64n) === 0n))
        ? xaAirRaBridgeCatchEntersInsts(insts, 0n, ni, bmap, null)
        : null
    );
    const blkCatch = (al_truthy(handlerP) ? handlerP : ((!((allFmask & 192n) === 0n)) ? true : cretP));
    const blkSp = (al_truthy(blkCatch) ? blkCatch : al_bool((!((allFmask & 1n) === 0n))));
    const isSw = (al_bool((tc0 === 115n)) && al_equal(tmOp, "switch"));
    const bf1 = (bflags | ((al_truthy(blkSp) ? 1n : 0n) | ((al_truthy(blkCatch) ? 2n : 0n) | (al_truthy(isSw) ? 4n : 0n))));
    const sc2 = (al_truthy(tcallP) ? ((al_equal(tmOp, "tailcall") || al_equal(tmOp, "tailcall.u")) ? (() => {
      const flbl = xaBeA64FnLbl(xaAirVCalleeName(tmArgs), fnLblMap);
      return [
        nth(0n, sc1),
        nth(1n, sc1),
        nth(2n, sc1),
        xaBeA64CallUsePut(nth(3n, sc1), flbl, xaBeA64ArgsGprMask(tail(tmArgs), valtbl))
      ];
    })() : (al_truthy(cloTcallP) ? (() => {
      const tneed = xaBeA64Max2(0n, al_wrap((xaListLen(tmArgs) - 1n)));
      return [
        xaBeA64Max2(nth(0n, sc1), tneed),
        true,
        nth(2n, sc1),
        xaBeA64CallUsePut(nth(3n, sc1), "rt_call_clo", 7n)
      ];
    })() : (al_equal(tmOp, "tailcall.rt") ? (() => {
      const rtName = xaAirVCalleeName(tmArgs);
      const tneed = (al_truthy(varTrtP) ? xaBeA64Max2(0n, al_wrap((xaListLen(tmArgs) - 1n))) : 0n);
      const cm2 = (
        stringp(rtName)
          ? xaBeA64CallUsePut(
            nth(3n, sc1),
            rtName,
            (al_truthy(varTrtP) ? 3n : xaBeA64ArgsGprMask(tail(tmArgs), valtbl))
          )
          : nth(3n, sc1)
      );
      return [xaBeA64Max2(nth(0n, sc1), tneed), true, nth(2n, sc1), cm2];
    })() : sc1))) : (al_truthy(userTrapP) ? (() => {
      const tneed = xaBeA64Max2(0n, al_wrap((xaListLen(tmArgs) - 1n)));
      return [
        xaBeA64Max2(nth(0n, sc1), tneed),
        true,
        nth(2n, sc1),
        xaBeA64CallUsePut(nth(3n, sc1), "rt_b_error", 3n)
      ];
    })() : (al_truthy(cretP) ? [nth(0n, sc1), true, nth(2n, sc1), xaBeA64CallUsePut(nth(3n, sc1), "rt_arena_unwind_to", 3n)] : sc1)));
    const mblk = (
      (abnSuccs === null)
        ? xaAirRaMkMblkHc(i, bname, coldP, handlerP, params, minsts, succs, ecs, ceTargets)
        : xaAirRaMkMblkHca(i, bname, coldP, handlerP, params, minsts, succs, ecs, ceTargets, normSuccs)
    );
    return xaBeA64MirBlocksLoopScan(al_wrap((i + 1n)), n, menv, cons(mblk, blkAcc), bf1, csAcc1, sc2);
  }
}

/** Build AArch64 MIR together with fused frame scan `(max-stage has-call has-sw has-fp)` and `call-use-m` in one pass. */
export function xaBeA64BuildMirWithScan(airFn: unknown, target: unknown, fnLblMap: unknown): unknown {
  return xaBeA64BuildMirWithScanNhr(airFn, target, fnLblMap, null);
}

/** `xa-be-a64-build-mir-with-scan` with an NHR callee map `nhr-m`: direct calls to its members are not GC safepoints. */
export function xaBeA64BuildMirWithScanNhr(airFn: unknown, target: unknown, fnLblMap: unknown, nhrM: unknown): unknown {
  return xaBeA64BuildMirWithScanNhrCsp(airFn, target, fnLblMap, nhrM, true);
}

/**
 * `xa-be-a64-build-mir-with-scan-nhr` whose cold-block calls become cold safepoints only when the compile mode admits
 * them (`csp-on`, xa-be-a64-csp-mode-ok-p) and the function passes xa-be-a64-cold-csp-ok-p.
 */
export function xaBeA64BuildMirWithScanNhrCsp(airFn: unknown, target: unknown, fnLblMap: unknown, nhrM: unknown, cspOn: unknown): unknown {
  const blocks = xaAirFnBlocks(airFn);
  const nblks = xaAirVNblks(blocks);
  const valtbl = xaAirFnValtbl(airFn);
  const vars = xaAirVOrderedVars(airFn);
  const vr = xaAirRaBridgeVregsV(vars, valtbl);
  const vmap = nth(0n, vr);
  const vrepM = nth(1n, vr);
  const vregs = nth(2n, vr);
  const bmap = xaAirRaBridgeBlkMapLoop(blocks, 0n, nblks, new Map());
  const bpvids = xaAirRaBridgeBlkParamVidsLoop(blocks, 0n, nblks, vmap, null);
  const abnEdgesM = (
    ((nblks === 0n) || (!(al_truthy(xaBeA64AnyHandlerBlkP(blocks, 0n, nblks)))))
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
  const allCallerClobs = xaAirRaTgtAllCaller(target);
  const mirVrepM = (al_truthy(xaBeA64VregsHasFpP(vregs, 0n, al_len(vregs))) ? vrepM : null);
  const menv = [
    blocks,
    bmap,
    bpvids,
    vmap,
    mirVrepM,
    abnEdgesM,
    target,
    allCallerClobs,
    valtbl,
    fnLblMap,
    nhrM,
    xaAirIntFnLayout(airFn, target),
    (al_truthy(cspOn) ? xaBeA64ColdCspOkP(airFn) : null)
  ];
  const bres = xaBeA64MirBlocksLoopScan(0n, nblks, menv, null, 0n, null, [0n, null, null, new Map()]);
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
    nth(3n, bres),
    nth(4n, bres),
    nth(5n, bres)
  ];
}

/** Build the AArch64 MIR function, vreg/block maps, representation map, and closure-self vregs for RA. */
export function xaBeA64BuildMir(airFn: unknown, target: unknown): unknown {
  const blocks = xaAirFnBlocks(airFn);
  const nblks = xaAirVNblks(blocks);
  const valtbl = xaAirFnValtbl(airFn);
  const vars = xaAirVOrderedVars(airFn);
  const vr = xaAirRaBridgeVregsV(vars, valtbl);
  const vmap = nth(0n, vr);
  const vrepM = nth(1n, vr);
  const vregs = nth(2n, vr);
  const bmap = xaAirRaBridgeBlkMapLoop(blocks, 0n, nblks, new Map());
  const bpvids = xaAirRaBridgeBlkParamVidsLoop(blocks, 0n, nblks, vmap, null);
  const abnEdgesM = (
    ((nblks === 0n) || (!(al_truthy(xaBeA64AnyHandlerBlkP(blocks, 0n, nblks)))))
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
  const allCallerClobs = xaAirRaTgtAllCaller(target);
  const mirVrepM = (al_truthy(xaBeA64VregsHasFpP(vregs, 0n, al_len(vregs))) ? vrepM : null);
  const bres = xaBeA64MirBlocksLoopCs(blocks, 0n, nblks, bmap, bpvids, vmap, mirVrepM, abnEdgesM, target, allCallerClobs, null, null, null, null, xaAirIntFnLayout(airFn, target));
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

/**
 * Lower one AIR `c` instruction (`call`, `call.u`, `call.rt`, `call.ext*`, `call.clo`). A cold-safepoint call (MIR flag
 * 256, bound to its RA save plan by xa-be-a64-csp-call-sites) is wrapped inline on the main stream: saves before the
 * argument staging, then the ordinary call and result capture, then reloads and the GC save-slot nil scrub.
 */
export function xaBeA64LowerInstOpC(ins: unknown, ctx: unknown, st: unknown, opstr: unknown, args: unknown, dsts: unknown, valtbl: unknown): unknown {
  const saves = xaBeA64CspSiteSaves(xaBeA64FrCspCallSites(al_at(ctx, 4n)), ins);
  if ((saves === null)) {
    return xaBeA64LowerCallCore(ins, ctx, st, opstr, args, dsts, valtbl);
  } else {
    const fr = al_at(ctx, 4n);
    const st1 = [xaBeA64EmitCspSavesColdOnto(saves, fr, nth(0n, st)), nth(1n, st), nth(2n, st)];
    const st2 = xaBeA64LowerCallCore(ins, ctx, st1, opstr, args, dsts, valtbl);
    const h1 = xaBeA64EmitCspReloadsColdOnto(saves, fr, nth(0n, st2));
    return [xaBeA64EmitCspScrubGcColdOnto(saves, fr, null, h1), nth(1n, st2), nth(2n, st2)];
  }
}

/**
 * Ordinary lowering of one AIR `c` instruction; direct calls stage arguments and receive results only through the
 * B-owned xa-be-a64-call-stage-args / xa-be-a64-call-recv protocol helpers.
 */
export function xaBeA64LowerCallCore(ins: unknown, ctx: unknown, st: unknown, opstr: unknown, args: unknown, dsts: unknown, valtbl: unknown): unknown {
  const fnLblMap = al_at(ctx, 0n);
  const dataMap = al_at(ctx, 1n);
  const locMap = al_at(ctx, 2n);
  const vmap = al_at(ctx, 3n);
  const fr = al_at(ctx, 4n);
  if ((al_equal(opstr, "call") || al_equal(opstr, "call.u"))) {
    const cname = xaAirVCalleeName(args);
    const flbl = xaBeA64FnLbl(cname, fnLblMap);
    const useCntM = al_at(ctx, 8n);
    const st0 = (
      al_truthy(xaBeA64DstsNeedMvP(dsts, useCntM, null))
        ? xaBeA64Emit([sym("str-x"), 31n, 28n, 224n], st)
        : st
    );
    const st1 = (() => {
      const __th_1 = st0;
      const __th_2 = xaBeA64CallStageArgs(ins, args, valtbl, locMap, vmap, fr, dataMap, __th_1);
      return xaBeA64Emit([sym("bl"), flbl], __th_2);
    })();
    return xaBeA64CallRecv(ins, dsts, locMap, vmap, fr, useCntM, st1);
  } else if (al_equal(opstr, "call.rt")) {
    return xaBeA64EmitCallRtEx(dsts, args, locMap, vmap, fr, valtbl, dataMap, al_at(ctx, 8n), st);
  } else if ((al_equal(opstr, "call.ext") || al_equal(opstr, "call.ext.raw"))) {
    const cmodC = ((al_len(ctx) > 13n) ? al_at(ctx, 13n) : null);
    const td = ((cmodC === null) ? null : xaCmodTargetDesc(cmodC));
    return xaBeA64EmitCallExt(
      al_equal(opstr, "call.ext.raw"),
      dsts,
      args,
      locMap,
      vmap,
      fr,
      valtbl,
      dataMap,
      cmodC,
      td,
      st
    );
  } else if (al_equal(opstr, "call.clo")) {
    return xaBeA64EmitCallCloEx(dsts, args, locMap, vmap, fr, valtbl, dataMap, al_at(ctx, 8n), st);
  } else {
    throw new Error(("Unsupported AIR-L instruction in xa_be_a64: " + opstr));
  }
}

/** True for an AIR opcode string A1 may turn into a cold safepoint call. */
export function xaBeA64CspCallOpP(op: unknown): unknown {
  return (al_equal(op, "call") || (al_equal(op, "call.u") || al_equal(op, "call.rt")));
}

/** True when instructions [i, n) open no catch or arena region (`h.catch.enter`, `h.arena.enter`, `h.arena.exit`). */
export function xaBeA64CspInstsOkP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if (al_truthy((() => {
    const op = xaBeA64OpStr(xaAirInstOp(xaAirVInstAt(insts, i)));
    return (
      al_equal(op, "h.catch.enter") ||
      (al_equal(op, "h.arena.enter") || al_equal(op, "h.arena.exit"))
    );
  })())) {
    return null;
  } else {
    return xaBeA64CspInstsOkP(insts, al_wrap((i + 1n)), n);
  }
}

/** True when blocks [i, n) hold no `handler` block and no catch or arena region. */
export function xaBeA64CspBlksOkP(blocks: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if (al_truthy((() => {
    const ba = xaAirBlkAttrs(xaAirVBlkAt(blocks, i));
    return (pairp(ba) ? xaAirVHasAttrP(ba, "handler") : null);
  })())) {
    return null;
  } else if ((!(al_truthy((() => {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blocks, i));
    return xaBeA64CspInstsOkP(insts, 0n, xaAirVNinsts(insts));
  })())))) {
    return null;
  } else {
    return xaBeA64CspBlksOkP(blocks, al_wrap((i + 1n)), n);
  }
}

/** Count the instructions of blocks [i, n) that are `eq` to `ins` (shared instruction objects bind ambiguously). */
export function xaBeA64CspCountEq(blocks: unknown, i: unknown, n: unknown, ins: unknown, k: unknown): unknown {
  if ((i >= n)) {
    return k;
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blocks, i));
    return xaBeA64CspCountEq(blocks, al_wrap((i + 1n)), n, ins, xaBeA64CspCountEqInsts(insts, 0n, xaAirVNinsts(insts), ins, k));
  }
}

/** Count the instructions of insts[i, n) that are `eq` to `ins`, added to `k`. */
export function xaBeA64CspCountEqInsts(insts: unknown, i: unknown, n: unknown, ins: unknown, k: unknown): unknown {
  if ((i >= n)) {
    return k;
  } else if (al_eq(xaAirVInstAt(insts, i), ins)) {
    return xaBeA64CspCountEqInsts(insts, al_wrap((i + 1n)), n, ins, al_wrap((k + 1n)));
  } else {
    return xaBeA64CspCountEqInsts(insts, al_wrap((i + 1n)), n, ins, k);
  }
}

/**
 * True when no candidate call in insts[i, n) (a cold block's instructions) is an instruction object shared with another
 * position of `blocks`; the emitter binds a call to its save plan by object identity, so sharing turns conversion off.
 */
export function xaBeA64CspColdUnsharedP(insts: unknown, i: unknown, n: unknown, blocks: unknown, nb: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if (al_truthy((() => {
    const ins = xaAirVInstAt(insts, i);
    return (
      al_truthy(xaBeA64CspCallOpP(xaBeA64OpStr(xaAirInstOp(ins))))
        ? al_bool((xaBeA64CspCountEq(blocks, 0n, nb, ins, 0n) > 1n))
        : null
    );
  })())) {
    return null;
  } else {
    return xaBeA64CspColdUnsharedP(insts, al_wrap((i + 1n)), n, blocks, nb);
  }
}

/** True when every cold block of [i, n) satisfies xa-be-a64-csp-cold-unshared-p. */
export function xaBeA64CspBlksUnsharedP(blocks: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if (al_truthy((() => {
    const blk = xaAirVBlkAt(blocks, i);
    return (
      pairp(xaAirBlkAttrs(blk))
        ? (
          al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold"))
            ? al_bool((!(al_truthy(xaBeA64CspColdUnsharedP(xaAirBlkInsts(blk), 0n, xaAirVNinsts(xaAirBlkInsts(blk)), blocks, n)))))
            : null
        )
        : null
    );
  })())) {
    return null;
  } else {
    return xaBeA64CspBlksUnsharedP(blocks, al_wrap((i + 1n)), n);
  }
}

/**
 * Function-level gate of A1 cold-safepoint calls: no handler, catch or arena region, no ISR or preemptive-ACR attribute,
 * and no cold candidate call sharing its instruction object with another position.
 */
export function xaBeA64ColdCspOkP(airFn: unknown): unknown {
  const attrs = xaAirFnAttrs(airFn);
  const blocks = xaAirFnBlocks(airFn);
  const nb = xaAirVNblks(blocks);
  return (
    (!(al_truthy(xaAirVHasAttrP(attrs, "isr"))))
      ? (
        (!(al_truthy(xaAirVHasAttrP(attrs, "acr-preempt"))))
          ? (al_truthy(xaBeA64CspBlksOkP(blocks, 0n, nb)) ? xaBeA64CspBlksUnsharedP(blocks, 0n, nb) : null)
          : null
      )
      : null
  );
}

/**
 * Compile-mode gate of A1 cold-safepoint calls: off for the O(N) fast allocator and sandboxed compiles (`fast-ra-p`,
 * the sandbox flag) and for every ACR compile (preemptive by its cflags, cooperative by the ACR builtin closure labels
 * xa-acr-rt-bclo-fn-lbls adds to its function label map), whose cold calls stay ordinary calls.
 */
export function xaBeA64CspModeOkP(cmod: unknown, fastRaP: unknown, fnLblMap: unknown): unknown {
  return al_bool((!(al_truthy(fastRaP) ||
    al_truthy(xaCmodSandboxP(cmod)) ||
    al_truthy(xaCmodAcrPreemptP(cmod)) ||
    ((!(fnLblMap === null)) &&
      (!numberp(fnLblMap)) &&
      (!((fnLblMap.get("__acr_b_self") ?? null) === null))))));
}

/**
 * Turn the MIR of a `call`, `call.u` or `call.rt` in a cold block into a cold safepoint (flag 256, no clobbers) when its
 * safepoint bit `1` survived NHR demotion and its call bit `2` is set; every other instruction is returned unchanged.
 */
export function xaBeA64MirColdCall(op: unknown, mi: unknown): unknown {
  const fl = xaAirRaMinstFlags(mi);
  if ((((fl & 259n) === 3n) && al_truthy(xaBeA64CspCallOpP(op)))) {
    return xaAirRaMkMinst(al_vec_ref(mi, 0n), al_vec_ref(mi, 1n), al_vec_ref(mi, 2n), null, (fl | 256n));
  } else {
    return mi;
  }
}

/** Save entries bound to the AIR call object `ins` in the frame's cold-safepoint call sites, or nil. */
export function xaBeA64CspSiteSaves(sites: unknown, ins: unknown): unknown {
  if ((sites === null)) {
    return null;
  } else if (al_eq(head(head(sites)), ins)) {
    return tail(head(sites));
  } else {
    return xaBeA64CspSiteSaves(tail(sites), ins);
  }
}

/**
 * Walk insts[i, n) of one block starting at linear position `bstart`: `(sites . bound)` with each call whose position
 * `bstart + 2*(i+1)` holds a plan entry in `pm` consed onto `sites`, and every bound position (call or `l.alloc`)
 * counted in `bound`.
 */
export function xaBeA64CspSitesInsts(insts: unknown, i: unknown, n: unknown, bstart: unknown, pm: unknown, sites: unknown, bound: unknown): unknown {
  if ((i >= n)) {
    return cons(sites, bound);
  } else {
    const ipos = al_wrap((bstart + al_wrap((2n * al_wrap((i + 1n))))));
    const saves = (pm.get(ipos) ?? null);
    if ((saves === null)) {
      return xaBeA64CspSitesInsts(insts, al_wrap((i + 1n)), n, bstart, pm, sites, bound);
    } else {
      const ins = xaAirVInstAt(insts, i);
      const op = xaBeA64OpStr(xaAirInstOp(ins));
      if (al_truthy(xaBeA64CspCallOpP(op))) {
        return xaBeA64CspSitesInsts(insts, al_wrap((i + 1n)), n, bstart, pm, cons(cons(ins, saves), sites), al_wrap((bound + 1n)));
      } else if (al_equal(op, "l.alloc")) {
        return xaBeA64CspSitesInsts(insts, al_wrap((i + 1n)), n, bstart, pm, sites, al_wrap((bound + 1n)));
      } else {
        return xaBeA64CspSitesInsts(insts, al_wrap((i + 1n)), n, bstart, pm, sites, bound);
      }
    }
  }
}

/** Walk blocks [i, n) with xa-be-a64-csp-sites-insts using the RA block spans `spans`. */
export function xaBeA64CspSitesBlks(blocks: unknown, i: unknown, n: unknown, spans: unknown, pm: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const bs = (spans.get(i) ?? null);
    const insts = xaAirBlkInsts(xaAirVBlkAt(blocks, i));
    return xaBeA64CspSitesBlks(blocks, al_wrap((i + 1n)), n, spans, pm, (
      (bs === null)
        ? acc
        : xaBeA64CspSitesInsts(insts, 0n, xaAirVNinsts(insts), head(bs), pm, head(acc), tail(acc))
    ));
  }
}

/**
 * Bind every cold-safepoint call of `air-fn` to its RA save entries: `((ins . saves) ...)`, nil without a save plan.
 * Fails the compile when a plan position names no `l.alloc` and no A1 call, so a plan can never be silently dropped.
 */
export function xaBeA64CspCallSites(airFn: unknown, raRes: unknown): unknown {
  const plan = xaAirRaResSavePlan(raRes);
  if ((plan === null)) {
    return null;
  } else {
    const pm = xaBeA64SavePlanMap(plan, new Map());
    const blocks = xaAirFnBlocks(airFn);
    const r = xaBeA64CspSitesBlks(blocks, 0n, xaAirVNblks(blocks), xaAirRaIvinfoBlkSpans(xaAirRaResIvinfo(raRes)), pm, cons(null, 0n));
    if ((tail(r) === al_len(pm))) {
      return head(r);
    } else {
      throw new Error(("A64 cold safepoint: save plan position bound to no l.alloc or call in " + xaAirFnName(airFn)));
    }
  }
}

/** Collect all rodata pool labels referenced by `adr-lbl`/`adrp`/`add-lo12` in AArch64 MIR `insts`. */
export function xaBeA64T2CollectRoLbls(insts: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return acc;
  } else {
    const ins = head(insts);
    const op = (pairp(ins) ? head(ins) : null);
    const lbl = (((al_eq(op, sym("adr-lbl")) || al_eq(op, sym("adrp"))) &&
      (xaListLen(ins) >= 3n) &&
      stringp(nth(2n, ins))) ? nth(2n, ins) : ((al_eq(op, sym("add-lo12")) && (xaListLen(ins) >= 4n) && stringp(nth(3n, ins))) ? nth(3n, ins) : null));
    return xaBeA64T2CollectRoLbls(tail(insts), (stringp(lbl) ? mapPut(acc, lbl, true) : acc));
  }
}

/** Scan reversed `xcmdata` for immutable 8B AArch64 pool entries `(50) (0 lbl) (46 bits)` whose `lbl` is in `want`. */
export function xaBeA64T2RodataScan(xs: unknown, want: unknown, seen: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    const d0 = head(xs);
    const r1 = tail(xs);
    if ((pairp(d0) &&
      al_eq(head(d0), 46n) &&
      numberp(head(tail(d0))) &&
      pairp(r1) &&
      pairp(head(r1)) &&
      al_eq(head(head(r1)), 0n) &&
      stringp(head(tail(head(r1)))) &&
      want.has(head(tail(head(r1)))) &&
      (!seen.has(head(tail(head(r1))))) &&
      pairp(tail(r1)) &&
      al_equal(head(tail(r1)), [50n]))) {
      const lbl = head(tail(head(r1)));
      const bits = head(tail(d0));
      const row = (" (" + (xaIrSexpEsc(lbl) + (" " + (al_str(bits) + ")"))));
      return xaBeA64T2RodataScan(tail(r1), want, mapPut(seen, lbl, true), (row + acc));
    } else {
      return xaBeA64T2RodataScan(r1, want, seen, acc);
    }
  }
}

/** Format optional ` (rodata (LBL BITS) ...)` evidence section for AArch64 rodata constants referenced in `ir-list`. */
export function xaBeA64T2FmtRodata(irList: unknown, xcmdata: unknown): unknown {
  if ((xcmdata === null)) {
    return "";
  } else {
    const want = xaBeA64T2CollectRoLbls(irList, new Map());
    if ((al_len(want) === 0n)) {
      return "";
    } else {
      const rows = xaBeA64T2RodataScan(xcmdata, want, new Map(), "");
      if (al_equal(rows, "")) {
        return "";
      } else {
        return (" (rodata" + (rows + ")"));
      }
    }
  }
}

/** Root symbol of AArch64 MIR dumps: the versioned `xa-air-a64-mir-dump-v2` whose entries carry mandatory evidence. */
export function xaBeA64MirDumpRoot(): unknown {
  return "xa-air-a64-mir-dump-v2";
}

/**
 * Text appended to one AArch64 dump entry for AIR function `afn`, MIR `ir-list` and `xcmdata`: combines the `csp-v1`
 * section with xa-be-a64-tier2-dump-ev and optional `(rodata ...)` for Tier-2 out-slot pool constants.
 */
export function xaBeA64MirDumpEvData(afn: unknown, irList: unknown, xcmdata: unknown): unknown {
  const t2 = ((afn === null) ? "" : xaBeA64Tier2DumpEv(afn, irList));
  const csp = xaBeA64CspEvText(xaAirListToVec(irList));
  const ro = (
    ((!(al_equal(t2, ""))) && (xaBeA64Tier2OutBytes(afn) > 0n))
      ? xaBeA64T2FmtRodata(irList, xcmdata)
      : ""
  );
  return (" (ev 1 " + (csp + (al_equal(t2, "") ? ")" : (" " + (t2 + (ro + ")"))))));
}

/** Text appended to one AArch64 dump entry for AIR function `afn` and its final MIR `ir-list` without rodata pool data. */
export function xaBeA64MirDumpEv(afn: unknown, irList: unknown): unknown {
  return xaBeA64MirDumpEvData(afn, irList, null);
}

/**
 * Header of a Typed Alien-S AArch64 MIR dump in `mode`: the versioned `-v2` root with no AIR-H and no AIR-L text (the
 * verified module `air-l` is a privileged Layer-0 module, which alien-ir-verify refuses to check as user AIR-L), so its
 * entries carry the AIR-free csp-v1 evidence (empty binding, no site).
 */
export function xaBeA64MirDumpHead(mode: unknown, airH: unknown, airL: unknown): unknown {
  return ("(xa-air-a64-mir-dump-v2 \"" + (mode + "\" nil nil\n"));
}

/** True for a machine instruction that ends a straight-line run: a label, branch, call, return or trap. */
export function xaBeA64CspEvCutP(ins: unknown): unknown {
  switch (head(ins)) {
    case sym("lbl"):
    case sym("b"):
    case sym("b-far"):
    case sym("bcond"):
    case sym("bcond-far"):
    case sym("cbz"):
    case sym("cbz-far"):
    case sym("cbnz"):
    case sym("cbnz-far"):
    case sym("tbz"):
    case sym("tbz-far"):
    case sym("tbnz"):
    case sym("tbnz-far"):
    case sym("ret"):
    case sym("br"):
    case sym("bl"):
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
}

/**
 * Noreturn routine set of the evidence (`bl` of one followed by `brk #0` is a `(rt trap)`): every `rt_err_*` except
 * returning `rt_err_i64_msg`, plus the bounds, divide, stack, fuel, capability, out-of-memory and fatal traps.
 */
export function xaBeA64CspEvNoreturnP(lbl: unknown): unknown {
  return (
    stringp(lbl)
      ? (
        (!(al_equal(lbl, "rt_err_i64_msg")))
          ? al_or(
            ((al_len(lbl) >= 7n) ? stringEqAt(lbl, 0n, "rt_err_") : null),
            () => (
              al_equal(lbl, "rt_prim_oob") ||
              (
                al_equal(lbl, "rt_prim_oob_val") ||
                (
                  al_equal(lbl, "rt_div_zero") ||
                  (
                    al_equal(lbl, "rt_sb_stack_err") ||
                    (
                      al_equal(lbl, "rt_sandbox_fuel_err") ||
                      (
                        al_equal(lbl, "rt_sb_cap_err") ||
                        (al_equal(lbl, "rt_gc_oom") || al_equal(lbl, "rt_fatal_str"))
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
 * Constant held by GPR `r` at index `k` from a `movz`/`movk` chain in v[i, k) of a prologue region (xzr is 0), or -1
 * when unknown; an `add`/`sub` into `r` forgets it.
 */
export function xaBeA64CspEvConst(v: unknown, i: unknown, k: unknown, r: unknown, acc: unknown): unknown {
  if ((r === 31n)) {
    return 0n;
  } else if ((i >= k)) {
    return acc;
  } else {
    const ins = al_at(v, i);
    return xaBeA64CspEvConst(v, al_wrap((i + 1n)), k, r, ((al_eq(head(ins), sym("movz")) && al_equal(nth(1n, ins), r)) ? al_wrap((nth(2n, ins) << (al_wrap((16n * nth(3n, ins))) & 63n))) : ((al_eq(head(ins), sym("movk")) && al_equal(nth(1n, ins), r) && (acc >= 0n)) ? (al_wrap((acc - (acc & al_wrap((65535n << (al_wrap((16n * nth(3n, ins))) & 63n)))))) | al_wrap((nth(2n, ins) << (al_wrap((16n * nth(3n, ins))) & 63n)))) : (((al_eq(head(ins), sym("add-i")) ||
        al_eq(head(ins), sym("sub-i")) ||
        al_eq(head(ins), sym("sub-i12"))) &&
      al_equal(nth(1n, ins), r)) ? -1n : acc))));
  }
}

/** Index of the first `(stp-pre 29 30 31 -2)` frame push in v[i, n), or -1. */
export function xaBeA64CspEvPush(v: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return -1n;
  } else if (al_equal(al_at(v, i), [sym("stp-pre"), 29n, 30n, 31n, -2n])) {
    return i;
  } else {
    return xaBeA64CspEvPush(v, al_wrap((i + 1n)), n);
  }
}

/** `(base lo . hi)` byte span of a store (stur/str x/d/w/h/b/s/q, stp-off, stp-d-off, stp-q-off), else nil. */
export function xaBeA64CspEvStSpan(ins: unknown): unknown {
  switch (head(ins)) {
    case sym("stur-x"):
    case sym("str-x"):
    case sym("stur-d"):
    case sym("str-d"):
    {
      return cons(nth(2n, ins), cons(nth(3n, ins), al_wrap((nth(3n, ins) + 8n))));
    }
    case sym("stur-w"):
    case sym("str-w"):
    case sym("stur-s"):
    case sym("str-s"):
    {
      return cons(nth(2n, ins), cons(nth(3n, ins), al_wrap((nth(3n, ins) + 4n))));
    }
    case sym("stur-h"):
    case sym("str-h"):
    {
      return cons(nth(2n, ins), cons(nth(3n, ins), al_wrap((nth(3n, ins) + 2n))));
    }
    case sym("stur-b"):
    case sym("str-b"):
    {
      return cons(nth(2n, ins), cons(nth(3n, ins), al_wrap((nth(3n, ins) + 1n))));
    }
    case sym("stur-q"):
    case sym("str-q"):
    {
      return cons(nth(2n, ins), cons(nth(3n, ins), al_wrap((nth(3n, ins) + 16n))));
    }
    case sym("stp-off"):
    case sym("stp-d-off"):
    {
      return cons(
        nth(3n, ins),
        cons(al_wrap((8n * nth(4n, ins))), al_wrap((al_wrap((8n * nth(4n, ins))) + 16n)))
      );
    }
    case sym("stp-q-off"):
    {
      return cons(
        nth(3n, ins),
        cons(al_wrap((16n * nth(4n, ins))), al_wrap((al_wrap((16n * nth(4n, ins))) + 32n)))
      );
    }
    default:
    {
      return null;
    }
  }
}

/** Association pair of key `k` in alist `xs`, or nil. */
export function xaBeA64CspEvAssq(k: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(head(xs)), k)) {
    return head(xs);
  } else {
    return xaBeA64CspEvAssq(k, tail(xs));
  }
}

/** `(lo . hi)` x29-relative span of store `ins` under the x29-derived address registers `xb`, or nil. */
export function xaBeA64CspEvFspan(ins: unknown, xb: unknown): unknown {
  const sp = xaBeA64CspEvStSpan(ins);
  const base = (pairp(sp) ? head(sp) : -1n);
  const hit = xaBeA64CspEvAssq(base, xb);
  const adj = (al_equal(base, 29n) ? 0n : (pairp(hit) ? tail(hit) : null));
  if ((adj === null)) {
    return null;
  } else {
    return cons(al_wrap((adj + head(tail(sp)))), al_wrap((adj + tail(tail(sp)))));
  }
}

/** `xb` without the entries of register `r` (order kept). */
export function xaBeA64CspEvXbDrop(r: unknown, xb: unknown): unknown {
  return xaBeA64CspEvXbDropAcc(r, xb, null);
}

/** Tail loop of xa-be-a64-csp-ev-xb-drop accumulating the kept entries in reverse on `acc`. */
export function xaBeA64CspEvXbDropAcc(r: unknown, xb: unknown, acc: unknown): unknown {
  if ((xb === null)) {
    return reverse(acc);
  } else if (al_equal(head(head(xb)), r)) {
    return xaBeA64CspEvXbDropAcc(r, tail(xb), acc);
  } else {
    return xaBeA64CspEvXbDropAcc(r, tail(xb), cons(head(xb), acc));
  }
}

/**
 * `xb` after a prologue-region instruction: `add-i`/`sub-i`/`add-i12`/`sub-i12 x16|x17, base, #imm` from x29 or a
 * recorded x16/x17 frame address record a frame address (`i12` forms shifted by 12); any other write of x16/x17
 * forgets one. alien-ir-verify tracks the same addresses.
 */
export function xaBeA64CspEvXbStep(ins: unknown, xb: unknown): unknown {
  const op = head(ins);
  const d = nth(1n, ins);
  const sc = ((al_eq(op, sym("add-i12")) || al_eq(op, sym("sub-i12"))) ? 4096n : 1n);
  const b = ((!(numberp(nth(2n, ins)))) ? null : ((nth(2n, ins) === 29n) ? 0n : (() => {
    const h = xaBeA64CspEvAssq(nth(2n, ins), xb);
    if (pairp(h)) {
      return tail(h);
    } else {
      return null;
    }
  })()));
  if ((!(al_equal(d, 16n) || al_equal(d, 17n)))) {
    return xb;
  } else if (((!(b === null)) && (al_eq(op, sym("add-i")) || al_eq(op, sym("add-i12"))))) {
    return cons(cons(d, al_wrap((b + al_wrap((sc * nth(3n, ins)))))), xaBeA64CspEvXbDrop(d, xb));
  } else if (((!(b === null)) && (al_eq(op, sym("sub-i")) || al_eq(op, sym("sub-i12"))))) {
    return cons(cons(d, al_wrap((b - al_wrap((sc * nth(3n, ins)))))), xaBeA64CspEvXbDrop(d, xb));
  } else if (pairp(xaBeA64CspEvStSpan(ins))) {
    return xb;
  } else {
    return xaBeA64CspEvXbDrop(d, xb);
  }
}

/** True when vector register `r` holds a nil vector at `j`: its last `v-dup-gpr` in v(p, j] reads a GPR holding 7. */
export function xaBeA64CspEvVnilP(v: unknown, p: unknown, j: unknown, r: unknown): unknown {
  if ((j <= p)) {
    return null;
  } else if (al_truthy((() => {
    const ins = al_at(v, j);
    return (al_eq(head(ins), sym("v-dup-gpr")) && al_equal(nth(2n, ins), r));
  })())) {
    return al_bool((xaBeA64CspEvConst(v, al_wrap((p + 1n)), j, nth(3n, al_at(v, j)), -1n) === 7n));
  } else {
    return xaBeA64CspEvVnilP(v, p, al_wrap((j - 1n)), r);
  }
}

/**
 * True when GPR `r` may source the prologue word at x29 offset `woff` (nil when unknown) at index `i` (push at `p`):
 * `xzr`, a callee-saved GPR `x19..x25`, or `x16`/`x17` holding nil (7), or any known constant for the header word.
 */
export function xaBeA64CspEvProSrcOk(v: unknown, p: unknown, i: unknown, r: unknown, woff: unknown): unknown {
  if ((!numberp(r))) {
    return null;
  } else if (((r === 31n) || ((r >= 19n) && (r <= 25n)))) {
    return true;
  } else if (((r === 16n) || (r === 17n))) {
    const c = xaBeA64CspEvConst(v, al_wrap((p + 1n)), i, r, -1n);
    if (al_equal(woff, -8n)) {
      return al_bool((c >= 0n));
    } else {
      return al_bool((c === 7n));
    }
  } else {
    return null;
  }
}

/** True for a callee-saved FP register `d8..d15`. */
export function xaBeA64CspEvFpsaveP(r: unknown): unknown {
  return (numberp(r) && (al_bool((r >= 8n)) && al_bool((r <= 15n))));
}

/**
 * True for a non-store instruction of the frame-setup sequence: frame pointer and stack adjustments, `x16`/`x17`
 * constants and frame addresses, and the nil vector.
 */
export function xaBeA64CspEvProOpP(ins: unknown): unknown {
  switch (head(ins)) {
    case sym("mov-rr"):
    {
      return al_equal(ins, [sym("mov-rr"), 29n, 31n]);
    }
    case sym("sub-i"):
    case sym("sub-i12"):
    {
      return (
        (al_equal(nth(1n, ins), 31n) && al_equal(nth(2n, ins), 31n)) ||
        ((al_equal(nth(1n, ins), 16n) || al_equal(nth(1n, ins), 17n)) && al_equal(nth(2n, ins), 29n))
      );
    }
    case sym("add-i"):
    {
      return ((al_equal(nth(1n, ins), 16n) || al_equal(nth(1n, ins), 17n)) && al_equal(nth(2n, ins), 29n));
    }
    case sym("sub-ext"):
    {
      return (al_equal(nth(1n, ins), 31n) && al_equal(nth(2n, ins), 31n));
    }
    case sym("movz"):
    case sym("movk"):
    {
      return (al_equal(nth(1n, ins), 16n) || al_equal(nth(1n, ins), 17n));
    }
    case sym("v-dup-gpr"):
    {
      return (al_equal(nth(3n, ins), 16n) || al_equal(nth(3n, ins), 17n));
    }
    default:
    {
      return null;
    }
  }
}

/**
 * True for the instruction at `i` of the prologue region of the push at `p` (`xb`: x29-derived address registers): a
 * frame-setup operation (xa-be-a64-csp-ev-pro-op-p), a frame store of prologue sources (xa-be-a64-csp-ev-pro-src-ok,
 * `d8..d15`, nil vectors) or the uncounted `stp Rt, xzr, [x29, #-16]` raw save. alien-ir-verify recognizes the same
 * region.
 */
export function xaBeA64CspEvProP(v: unknown, p: unknown, i: unknown, xb: unknown): unknown {
  const ins = al_at(v, i);
  const fs = xaBeA64CspEvFspan(ins, xb);
  const w0 = (pairp(fs) ? head(fs) : null);
  const w1 = (pairp(fs) ? al_wrap((head(fs) + 8n)) : null);
  switch (head(ins)) {
    case sym("stur-x"):
    case sym("str-x"):
    {
      return (pairp(fs) ? xaBeA64CspEvProSrcOk(v, p, i, nth(1n, ins), w0) : null);
    }
    case sym("stp-off"):
    {
      return (
        pairp(fs)
          ? (
            (al_equal(nth(2n, ins), 31n) && al_equal(nth(3n, ins), 29n) && al_equal(nth(4n, ins), -2n))
              ? true
              : (
                al_truthy(xaBeA64CspEvProSrcOk(v, p, i, nth(1n, ins), w0))
                  ? xaBeA64CspEvProSrcOk(v, p, i, nth(2n, ins), w1)
                  : null
              )
          )
          : null
      );
    }
    case sym("stur-d"):
    case sym("str-d"):
    {
      return (pairp(fs) ? xaBeA64CspEvFpsaveP(nth(1n, ins)) : null);
    }
    case sym("stp-d-off"):
    {
      return (
        pairp(fs)
          ? (al_truthy(xaBeA64CspEvFpsaveP(nth(1n, ins))) ? xaBeA64CspEvFpsaveP(nth(2n, ins)) : null)
          : null
      );
    }
    case sym("stur-q"):
    case sym("str-q"):
    {
      return (pairp(fs) ? xaBeA64CspEvVnilP(v, p, al_wrap((i - 1n)), nth(1n, ins)) : null);
    }
    case sym("stp-q-off"):
    {
      return (
        pairp(fs)
          ? (
            al_truthy(xaBeA64CspEvVnilP(v, p, al_wrap((i - 1n)), nth(1n, ins)))
              ? xaBeA64CspEvVnilP(v, p, al_wrap((i - 1n)), nth(2n, ins))
              : null
          )
          : null
      );
    }
    default:
    {
      return xaBeA64CspEvProOpP(ins);
    }
  }
}

/** First index at or after `i` outside the prologue region of the push at `p`, or n. */
export function xaBeA64CspEvProEnd(v: unknown, p: unknown, i: unknown, n: unknown, xb: unknown): unknown {
  if ((i >= n)) {
    return n;
  } else if (al_truthy(xaBeA64CspEvProP(v, p, i, xb))) {
    return xaBeA64CspEvProEnd(v, p, al_wrap((i + 1n)), n, xaBeA64CspEvXbStep(al_at(v, i), xb));
  } else {
    return i;
  }
}

/** Index of the count-header store (span covering `[x29 - 8, x29)`) in the region v[i, e), or -1. */
export function xaBeA64CspEvHdr(v: unknown, i: unknown, e: unknown, xb: unknown): unknown {
  if ((i >= e)) {
    return -1n;
  } else {
    const fs = xaBeA64CspEvFspan(al_at(v, i), xb);
    if ((pairp(fs) && (head(fs) < 0n) && (tail(fs) > -8n))) {
      return i;
    } else {
      return xaBeA64CspEvHdr(v, al_wrap((i + 1n)), e, xaBeA64CspEvXbStep(al_at(v, i), xb));
    }
  }
}

/** Index of the last store into `[x29 - 8*(N+1), x29)` in the region v[i, e), at least `last`. */
export function xaBeA64CspEvPend(v: unknown, i: unknown, e: unknown, nn: unknown, last: unknown, xb: unknown): unknown {
  if ((i >= e)) {
    return last;
  } else {
    const fs = xaBeA64CspEvFspan(al_at(v, i), xb);
    return xaBeA64CspEvPend(v, al_wrap((i + 1n)), e, nn, ((pairp(fs) && (head(fs) < 0n) && (tail(fs) > al_wrap((-8n * al_wrap((nn + 1n)))))) ? i : last), xaBeA64CspEvXbStep(al_at(v, i), xb));
  }
}

/**
 * Slot count written by the header store at `h` (push at `p`): the constant of `Rt2` of `stp Rt1, Rt2, [x29, #-16]`
 * or of `Rt` of `stur Rt, [x29, #-8]`, else 0.
 */
export function xaBeA64CspEvHdrCount(v: unknown, p: unknown, h: unknown): unknown {
  const ins = al_at(v, h);
  if ((al_eq(head(ins), sym("stp-off")) && al_equal(nth(3n, ins), 29n) && al_equal(nth(4n, ins), -2n))) {
    return xaBeA64CspEvConst(v, al_wrap((p + 1n)), h, nth(2n, ins), -1n);
  } else if ((al_eq(head(ins), sym("stur-x")) && al_equal(nth(2n, ins), 29n) && al_equal(nth(3n, ins), -8n))) {
    return xaBeA64CspEvConst(v, al_wrap((p + 1n)), h, nth(1n, ins), -1n);
  } else {
    return 0n;
  }
}

/**
 * `(N . PEND)` of the first counted prologue region of v[i, n) (from a frame push): the slot count its header writes
 * and the index of its last footprint store, or `(0 . -1)` when no region writes a count (frameless, uncounted, bare
 * trap pads).
 */
export function xaBeA64CspEvFrameFrom(v: unknown, i: unknown, n: unknown): unknown {
  const p = xaBeA64CspEvPush(v, i, n);
  const e = ((p < 0n) ? -1n : xaBeA64CspEvProEnd(v, p, al_wrap((p + 1n)), n, null));
  const h = ((p < 0n) ? -1n : xaBeA64CspEvHdr(v, al_wrap((p + 1n)), e, null));
  const nn = ((h < 0n) ? 0n : xaBeA64CspEvHdrCount(v, p, h));
  if ((p < 0n)) {
    return cons(0n, -1n);
  } else if ((nn > 0n)) {
    return cons(nn, xaBeA64CspEvPend(v, al_wrap((p + 1n)), e, nn, h, null));
  } else {
    return xaBeA64CspEvFrameFrom(v, al_wrap((p + 1n)), n);
  }
}

/** `(N . PEND)` of machine vector `v` (xa-be-a64-csp-ev-frame-from over the whole vector). */
export function xaBeA64CspEvFrame(v: unknown): unknown {
  return xaBeA64CspEvFrameFrom(v, 0n, al_len(v));
}

/** True when v[i, ...) reaches `ret` through straight-line code, with no label, call, trap or branch. */
export function xaBeA64CspEvRetAheadP(v: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_eq(head(al_at(v, i)), sym("ret"))) {
    return true;
  } else if (al_truthy(xaBeA64CspEvCutP(al_at(v, i)))) {
    return null;
  } else {
    return xaBeA64CspEvRetAheadP(v, al_wrap((i + 1n)), n);
  }
}

/**
 * True when the instructions after the `bl rt_b_error` at `k - 1` are the stage-slot scrub (`movz x16, #7`, X stores
 * of x16 to the frame, single, pair or through the far-offset `sub x17, x29, #k` address) followed by the exact
 * forwarding epilogue of xa-be-a64-emit-mv-fwd-epilogue (`ldr x16, [x28, #224]`, `cmp x16, x29`, `b.ne L`, the marker
 * forward, `L:`) and straight-line code to `ret`. alien-ir-verify applies the same rule.
 */
export function xaBeA64CspEvFwdP(v: unknown, k: unknown, n: unknown): unknown {
  const j = xaBeA64CspEvScrubEnd(v, k, n);
  return (
    (al_wrap((j + 5n)) < n)
      ? (
        al_equal(al_at(v, j), [sym("ldr-x"), 16n, 28n, 224n])
          ? (
            al_equal(al_at(v, al_wrap((j + 1n))), [sym("cmp-r"), 16n, 29n])
              ? (
                al_eq(head(al_at(v, al_wrap((j + 2n)))), sym("bcond"))
                  ? (
                    al_equal(nth(1n, al_at(v, al_wrap((j + 2n)))), "ne")
                      ? (
                        al_equal(al_at(v, al_wrap((j + 3n))), [sym("ldr-x"), 16n, 29n, 0n])
                          ? (
                            al_equal(al_at(v, al_wrap((j + 4n))), [sym("str-x"), 16n, 28n, 224n])
                              ? (
                                al_equal(al_at(v, al_wrap((j + 5n))), [sym("lbl"), nth(2n, al_at(v, al_wrap((j + 2n))))])
                                  ? xaBeA64CspEvRetAheadP(v, al_wrap((j + 6n)), n)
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

/** Index after the stage-slot scrub starting at `k` (xa-be-a64-csp-ev-fwd-p). */
export function xaBeA64CspEvScrubEnd(v: unknown, k: unknown, n: unknown): unknown {
  if ((k >= n)) {
    return k;
  } else {
    const ins = al_at(v, k);
    if (al_equal(ins, [sym("movz"), 16n, 7n, 0n])) {
      return xaBeA64CspEvScrubEnd(v, al_wrap((k + 1n)), n);
    } else if (((al_eq(head(ins), sym("stur-x")) || al_eq(head(ins), sym("str-x"))) &&
      al_equal(nth(1n, ins), 16n) &&
      al_equal(nth(2n, ins), 29n))) {
      return xaBeA64CspEvScrubEnd(v, al_wrap((k + 1n)), n);
    } else if ((al_eq(head(ins), sym("stp-off")) &&
      al_equal(nth(1n, ins), 16n) &&
      al_equal(nth(2n, ins), 16n) &&
      al_equal(nth(3n, ins), 29n))) {
      return xaBeA64CspEvScrubEnd(v, al_wrap((k + 1n)), n);
    } else if (((al_eq(head(ins), sym("sub-i")) || al_eq(head(ins), sym("sub-i12"))) &&
      al_equal(nth(1n, ins), 17n) &&
      al_equal(nth(2n, ins), 29n) &&
      (al_wrap((k + 1n)) < n) &&
      al_truthy((() => {
        const nx = al_at(v, al_wrap((k + 1n)));
        return (
          (al_eq(head(nx), sym("stur-x")) || al_eq(head(nx), sym("str-x"))) &&
          (al_equal(nth(1n, nx), 16n) && al_equal(nth(2n, nx), 17n))
        );
      })()))) {
      return xaBeA64CspEvScrubEnd(v, al_wrap((k + 2n)), n);
    } else {
      return k;
    }
  }
}

/**
 * Origin text of the call at index `k` of `v` (`n` instructions): `(rt trap)`, `(rt trap-user)`, `(rt alloc)`,
 * `(call "sym")` or `(icall)`.
 */
export function xaBeA64CspEvOrigin(v: unknown, k: unknown, n: unknown): unknown {
  const ins = al_at(v, k);
  const tgt = nth(1n, ins);
  if (al_eq(head(ins), sym("blr"))) {
    return "(icall)";
  } else if ((al_truthy(xaBeA64CspEvNoreturnP(tgt)) &&
    (al_wrap((k + 1n)) < n) &&
    al_eq(head(al_at(v, al_wrap((k + 1n)))), sym("brk")))) {
    return "(rt trap)";
  } else if ((al_equal(tgt, "rt_b_error") && al_truthy(xaBeA64CspEvFwdP(v, al_wrap((k + 1n)), n)))) {
    return "(rt trap-user)";
  } else if (al_equal(tgt, "rt_alloc")) {
    return "(rt alloc)";
  } else if (stringp(tgt)) {
    return ("(call " + (xaIrSexpEsc(tgt) + ")"));
  } else {
    return "(icall)";
  }
}

/** Text of the `(calls ...)` records of every `bl` / `blr` in v[i, n), accumulated in reverse on `acc`. */
export function xaBeA64CspEvCalls(v: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const op = head(al_at(v, i));
    if ((al_eq(op, sym("bl")) || al_eq(op, sym("blr")))) {
      const o = xaBeA64CspEvOrigin(v, i, n);
      return xaBeA64CspEvCalls(v, al_wrap((i + 1n)), n, cons(
        (" (" + (al_str(i) + (" " + (o + (al_truthy(stringEqAt(o, 0n, "(rt trap")) ? " 0)" : " 1)"))))),
        acc
      ));
    } else {
      return xaBeA64CspEvCalls(v, al_wrap((i + 1n)), n, acc);
    }
  }
}

/** True for a caller-saved register `(kind . id)` a save plan may hold (`x0..x15`, `d0..d7`, `d16..d31`). */
export function xaBeA64CspEvCsP(kind: unknown, r: unknown): unknown {
  return (
    numberp(r)
      ? (
        (r >= 0n)
          ? (
            al_eq(kind, sym("x"))
              ? al_bool((r <= 15n))
              : (al_bool((r <= 31n)) && (al_bool((r <= 7n)) || al_bool((r >= 16n))))
          )
          : null
      )
      : null
  );
}

/**
 * `xb` (x29-relative address registers) after `ins`: moves and immediate adds and subtracts from x29 or a recorded
 * register record an exact offset (`i12` forms shifted by 12), any other write of a register drops it, labels clear all.
 */
export function xaBeA64CspEvAxb(ins: unknown, xb: unknown): unknown {
  const op = head(ins);
  const d = nth(1n, ins);
  const b = (
    numberp(nth(2n, ins))
      ? (
        (nth(2n, ins) === 29n)
          ? 0n
          : (() => {
            const h = xaBeA64CspEvAssq(nth(2n, ins), xb);
            if (pairp(h)) {
              return tail(h);
            } else {
              return null;
            }
          })()
      )
      : null
  );
  const k = ((al_eq(op, sym("add-i12")) || al_eq(op, sym("sub-i12"))) ? al_wrap((nth(3n, ins) * 4096n)) : ((al_eq(op, sym("add-i")) || al_eq(op, sym("sub-i"))) ? nth(3n, ins) : 0n));
  if (al_eq(op, sym("lbl"))) {
    return null;
  } else if ((al_eq(op, sym("bl")) || al_eq(op, sym("blr")))) {
    return null;
  } else if ((numberp(d) &&
    (d < 29n) &&
    (!(b === null)) &&
    (al_eq(op, sym("mov-rr")) || al_eq(op, sym("add-i")) || al_eq(op, sym("add-i12"))))) {
    return cons(cons(d, al_wrap((b + k))), xaBeA64CspEvXbDrop(d, xb));
  } else if ((numberp(d) &&
    (d < 29n) &&
    (!(b === null)) &&
    (al_eq(op, sym("sub-i")) || al_eq(op, sym("sub-i12"))))) {
    return cons(cons(d, al_wrap((b - k))), xaBeA64CspEvXbDrop(d, xb));
  } else if ((numberp(d) && pairp(xaBeA64CspEvAssq(d, xb)) && (!pairp(xaBeA64CspEvStSpan(ins))))) {
    return xaBeA64CspEvXbDrop(d, xb);
  } else {
    return xb;
  }
}

/**
 * Frame span vectors `(vec stores loads)` of v[j, n): `stores[j] = (lo . hi)` and `loads[j] = (off . width)` for the
 * frame accesses through x29 or an adjacent x29-relative address register (alien-ir-verify recognizes the same spans).
 */
export function xaBeA64CspEvSpans(v: unknown, j: unknown, n: unknown, xb: unknown, sa: unknown, la: unknown): unknown {
  if ((j >= n)) {
    return [xaAirListToVec(reverse(sa)), xaAirListToVec(reverse(la))];
  } else {
    const ins = al_at(v, j);
    const ss = xaBeA64CspEvStSpan(ins);
    const sb = (
      pairp(ss)
        ? (
          al_equal(head(ss), 29n)
            ? 0n
            : (() => {
              const h = xaBeA64CspEvAssq(head(ss), xb);
              if (pairp(h)) {
                return tail(h);
              } else {
                return null;
              }
            })()
        )
        : null
    );
    const ls = xaBeA64CspEvLdSpan(ins);
    const lb = (
      pairp(ls)
        ? (
          al_equal(head(ls), 29n)
            ? 0n
            : (() => {
              const h = xaBeA64CspEvAssq(head(ls), xb);
              if (pairp(h)) {
                return tail(h);
              } else {
                return null;
              }
            })()
        )
        : null
    );
    return xaBeA64CspEvSpans(v, al_wrap((j + 1n)), n, xaBeA64CspEvAxb(ins, xb), cons(
      ((sb === null) ? null : cons(al_wrap((sb + head(tail(ss)))), al_wrap((sb + tail(tail(ss)))))),
      sa
    ), cons(((lb === null) ? null : cons(al_wrap((lb + head(tail(ls)))), tail(tail(ls)))), la));
  }
}

/**
 * True for a multi-value receiver label or branch to one (`.Lmvsng_`, `.Lmvdon_`, `.Lmv8n_`), which a site scan walks
 * across.
 */
export function xaBeA64CspEvMvCutP(ins: unknown): unknown {
  const l = (al_eq(head(ins), sym("lbl")) ? nth(1n, ins) : ((al_eq(head(ins), sym("b")) || al_eq(head(ins), sym("b-far"))) ? nth(1n, ins) : ((al_eq(head(ins), sym("bcond")) || al_eq(head(ins), sym("bcond-far"))) ? nth(2n, ins) : null)));
  return (
    stringp(l)
      ? al_or(
        stringEqAt(l, 0n, ".Lmvsng_"),
        () => al_or(stringEqAt(l, 0n, ".Lmvdon_"), () => stringEqAt(l, 0n, ".Lmv8n_"))
      )
      : null
  );
}

/** True for an instruction that ends a site scan (a cut other than a multi-value receiver label or branch). */
export function xaBeA64CspEvScutP(ins: unknown): unknown {
  return (al_truthy(xaBeA64CspEvCutP(ins)) ? al_bool((!al_truthy(xaBeA64CspEvMvCutP(ins)))) : null);
}

/**
 * Entries `((kind id off) ...)` of the caller-saved registers that the 8-byte frame access at `j` stores (`ld-p` nil)
 * or loads (`ld-p` t), from the span vectors `sp`: X and D singles and pairs.
 */
export function xaBeA64CspEvAccEnts(v: unknown, sp: unknown, j: unknown, ldP: unknown): unknown {
  const ins = al_at(v, j);
  const op = head(ins);
  const s = al_vec_ref(al_vec_ref(sp, (al_truthy(ldP) ? 1n : 0n)), j);
  const xs = (al_truthy(ldP) ? [sym("ldur-x"), sym("ldr-x")] : [sym("stur-x"), sym("str-x")]);
  const ds = (al_truthy(ldP) ? [sym("ldur-d"), sym("ldr-d")] : [sym("stur-d"), sym("str-d")]);
  const kind = (al_truthy(member(op, xs)) ? sym("x") : (al_truthy(member(op, ds)) ? sym("d") : (al_eq(op, (al_truthy(ldP) ? sym("ldp-off") : sym("stp-off"))) ? sym("xp") : (al_eq(op, (al_truthy(ldP) ? sym("ldp-d-off") : sym("stp-d-off"))) ? sym("dp") : null))));
  if (((kind === null) || (!pairp(s)))) {
    return null;
  } else if ((al_eq(kind, sym("x")) || al_eq(kind, sym("d")))) {
    if (al_truthy(xaBeA64CspEvCsP(kind, nth(1n, ins)))) {
      return [[kind, nth(1n, ins), head(s)]];
    } else {
      return null;
    }
  } else {
    const k = (al_eq(kind, sym("xp")) ? sym("x") : sym("d"));
    const e1 = (al_truthy(xaBeA64CspEvCsP(k, nth(1n, ins))) ? [[k, nth(1n, ins), head(s)]] : null);
    if (al_truthy(xaBeA64CspEvCsP(k, nth(2n, ins)))) {
      return cons([k, nth(2n, ins), al_wrap((head(s) + 8n))], e1);
    } else {
      return e1;
    }
  }
}

/** Saved entries of v[i, k), accumulated on `acc`. */
export function xaBeA64CspEvSaves(v: unknown, sp: unknown, i: unknown, k: unknown, acc: unknown): unknown {
  if ((i >= k)) {
    return acc;
  } else {
    return xaBeA64CspEvSaves(v, sp, al_wrap((i + 1n)), k, xaAppendFast(xaBeA64CspEvAccEnts(v, sp, i, null), acc));
  }
}

/** First index of the site scan containing `k` (just after the previous site cut). */
export function xaBeA64CspEvRunStart(v: unknown, k: unknown): unknown {
  if (((k < 0n) || al_truthy(xaBeA64CspEvScutP(al_at(v, k))))) {
    return al_wrap((k + 1n));
  } else {
    return xaBeA64CspEvRunStart(v, al_wrap((k - 1n)));
  }
}

/** True when the span `s` (`(lo . hi)`, or `(off . width)` when `w-p`) overlaps the word `[off, off + 8)`. */
export function xaBeA64CspEvSpHitsP(s: unknown, off: unknown, wP: unknown): unknown {
  return (
    pairp(s) &&
    (
      al_bool((head(s) < al_wrap((off + 8n)))) &&
      al_bool(((al_truthy(wP) ? al_wrap((head(s) + tail(s))) : tail(s)) > off))
    )
  );
}

/** `(base off . width)` of an immediate-offset load (single, pair, acquire), else nil. */
export function xaBeA64CspEvLdSpan(ins: unknown): unknown {
  switch (head(ins)) {
    case sym("ldr-x"):
    case sym("ldur-x"):
    case sym("ldr-d"):
    case sym("ldur-d"):
    {
      return cons(nth(2n, ins), cons(nth(3n, ins), 8n));
    }
    case sym("ldr-w"):
    case sym("ldur-w"):
    case sym("ldrsw-x"):
    case sym("ldursw-x"):
    case sym("ldr-s"):
    case sym("ldur-s"):
    {
      return cons(nth(2n, ins), cons(nth(3n, ins), 4n));
    }
    case sym("ldr-h"):
    case sym("ldur-h"):
    case sym("ldrsh-x"):
    case sym("ldursh-x"):
    {
      return cons(nth(2n, ins), cons(nth(3n, ins), 2n));
    }
    case sym("ldr-b"):
    case sym("ldur-b"):
    case sym("ldrsb-x"):
    case sym("ldursb-x"):
    {
      return cons(nth(2n, ins), cons(nth(3n, ins), 1n));
    }
    case sym("ldr-q"):
    case sym("ldur-q"):
    {
      return cons(nth(2n, ins), cons(nth(3n, ins), 16n));
    }
    case sym("ldp-off"):
    case sym("ldp-d-off"):
    {
      return cons(nth(3n, ins), cons(al_wrap((8n * nth(4n, ins))), 16n));
    }
    case sym("ldp-q-off"):
    {
      return cons(nth(3n, ins), cons(al_wrap((16n * nth(4n, ins))), 32n));
    }
    default:
    {
      return null;
    }
  }
}

/** Register stored to the frame word `off` by the X store at `j` (single or either half of a pair), or -1. */
export function xaBeA64CspEvWordSrc(v: unknown, sp: unknown, j: unknown, off: unknown): unknown {
  const ins = al_at(v, j);
  const s = al_vec_ref(al_vec_ref(sp, 0n), j);
  if ((!pairp(s))) {
    return -1n;
  } else if (((al_eq(head(ins), sym("stur-x")) || al_eq(head(ins), sym("str-x"))) && (head(s) === off))) {
    return nth(1n, ins);
  } else if ((al_eq(head(ins), sym("stp-off")) && (head(s) === off))) {
    return nth(1n, ins);
  } else if ((al_eq(head(ins), sym("stp-off")) && (al_wrap((head(s) + 8n)) === off))) {
    return nth(2n, ins);
  } else {
    return -1n;
  }
}

/** Index of the last store to the word `off` in v[s, j], or -1. */
export function xaBeA64CspEvLastStore(sp: unknown, j: unknown, s: unknown, off: unknown): unknown {
  if ((j < s)) {
    return -1n;
  } else if (al_truthy(xaBeA64CspEvSpHitsP(al_vec_ref(al_vec_ref(sp, 0n), j), off, null))) {
    return j;
  } else {
    return xaBeA64CspEvLastStore(sp, al_wrap((j - 1n)), s, off);
  }
}

/** True when no load in v[i, k) reads the word `off`. */
export function xaBeA64CspEvNoLoadP(sp: unknown, i: unknown, k: unknown, off: unknown): unknown {
  if ((i >= k)) {
    return true;
  } else if (al_truthy(xaBeA64CspEvSpHitsP(al_vec_ref(al_vec_ref(sp, 1n), i), off, true))) {
    return null;
  } else {
    return xaBeA64CspEvNoLoadP(sp, al_wrap((i + 1n)), k, off);
  }
}

/** Index of the first instruction from `j` in its site scan that loads (`any-p`) or stores the word `off`, or -1. */
export function xaBeA64CspEvFirstTouch(v: unknown, sp: unknown, j: unknown, n: unknown, off: unknown, anyP: unknown): unknown {
  if (((j >= n) || al_truthy(xaBeA64CspEvScutP(al_at(v, j))))) {
    return -1n;
  } else if (((al_truthy(anyP) &&
      al_truthy(xaBeA64CspEvSpHitsP(al_vec_ref(al_vec_ref(sp, 1n), j), off, true))) ||
    al_truthy(xaBeA64CspEvSpHitsP(al_vec_ref(al_vec_ref(sp, 0n), j), off, null)))) {
    return j;
  } else {
    return xaBeA64CspEvFirstTouch(v, sp, al_wrap((j + 1n)), n, off, anyP);
  }
}

/**
 * True when entry `e` = `(kind id off)` is a cold-safepoint save of the `bl` at `k` (run start `s`): its word's last
 * store before the call is the save and no load reads it before the call, the first access after the call is the
 * reload, and (GC slot, `gc-p`) the first store after the reload is the nil scrub from `x16` / `x17`.
 */
export function xaBeA64CspEvSiteP(v: unknown, sp: unknown, k: unknown, s: unknown, n: unknown, e: unknown, gcP: unknown): unknown {
  const off = nth(2n, e);
  const si = xaBeA64CspEvLastStore(sp, al_wrap((k - 1n)), s, off);
  const ri = (
    ((si >= 0n) &&
      al_truthy(member(e, xaBeA64CspEvAccEnts(v, sp, si, null))) &&
      al_truthy(xaBeA64CspEvNoLoadP(sp, al_wrap((si + 1n)), k, off)))
      ? xaBeA64CspEvFirstTouch(v, sp, al_wrap((k + 1n)), n, off, true)
      : -1n
  );
  const ok = ((ri >= 0n) ? member(e, xaBeA64CspEvAccEnts(v, sp, ri, true)) : null);
  const sc = (
    (al_truthy(ok) && al_truthy(gcP))
      ? xaBeA64CspEvFirstTouch(v, sp, al_wrap((ri + 1n)), n, off, null)
      : 0n
  );
  if ((!al_truthy(ok))) {
    return null;
  } else if ((!al_truthy(gcP))) {
    return true;
  } else if ((sc < 0n)) {
    return null;
  } else {
    const r = xaBeA64CspEvWordSrc(v, sp, sc, off);
    return (
      (al_equal(r, 16n) || al_equal(r, 17n))
        ? xaBeA64CspEvNilSrcP(v, al_wrap((sc - 1n)), k, r)
        : null
    );
  }
}

/**
 * True when GPR `r` holds nil at the scrub store after `lo` (the call): scanning back from `j`, a `(movz r 7 0)` comes before any
 * instruction other than a store or an address computation into another register that names `r` (a syntactic rule
 * alien-ir-verify applies identically).
 */
export function xaBeA64CspEvNilSrcP(v: unknown, j: unknown, lo: unknown, r: unknown): unknown {
  if ((j <= lo)) {
    return null;
  } else if (al_equal(al_at(v, j), [sym("movz"), r, 7n, 0n])) {
    return true;
  } else if (pairp(xaBeA64CspEvStSpan(al_at(v, j)))) {
    return xaBeA64CspEvNilSrcP(v, al_wrap((j - 1n)), lo, r);
  } else if (al_equal(nth(1n, al_at(v, j)), r)) {
    return null;
  } else {
    return xaBeA64CspEvNilSrcP(v, al_wrap((j - 1n)), lo, r);
  }
}

/** Class of a plan entry `(kind id off)`: `fp` for a D register, `val` for a counted GC slot word, `raw` otherwise. */
export function xaBeA64CspEvClass(e: unknown, nn: unknown): unknown {
  if (al_eq(nth(0n, e), sym("d"))) {
    return "fp";
  } else if (((nn > 0n) && (nth(2n, e) <= -16n) && (nth(2n, e) >= al_wrap((-8n * al_wrap((nn + 1n))))))) {
    return "val";
  } else {
    return "raw";
  }
}

/** Plan entries of the saved entries `ss` of the `bl` at `k` (run start `s`) that are cold-safepoint saves, deduplicated. */
export function xaBeA64CspEvPlan(ss: unknown, v: unknown, sp: unknown, k: unknown, s: unknown, n: unknown, nn: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return acc;
  } else {
    const e = head(ss);
    return xaBeA64CspEvPlan(tail(ss), v, sp, k, s, n, nn, (
      ((!(al_truthy(member(e, acc)))) &&
        al_truthy(xaBeA64CspEvSiteP(v, sp, k, s, n, e, al_equal(xaBeA64CspEvClass(e, nn), "val"))))
        ? cons(e, acc)
        : acc
    ));
  }
}

/** Text of plan entries `es`, accumulated on `acc`. */
export function xaBeA64CspEvPlanText(es: unknown, nn: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return acc;
  } else {
    const e = head(es);
    return xaBeA64CspEvPlanText(tail(es), nn, cons(
      (" (\"" + (al_str(nth(0n, e)) + (al_str(nth(1n, e)) + ("\" " + (xaBeA64CspEvClass(e, nn) + (" " + (al_str(nth(2n, e)) + ")"))))))),
      acc
    ));
  }
}

/**
 * Text of the `(site ...)` records of every `bl` in v[i, n) outside `skip` (the ordinary AIR calls, whose frame
 * stores and loads are spills) with a non-empty recognized save plan, on `acc`.
 */
export function xaBeA64CspEvSites(v: unknown, sp: unknown, i: unknown, n: unknown, nn: unknown, acc: unknown, skip: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else if ((al_eq(head(al_at(v, i)), sym("bl")) && (!skip.has(i)))) {
    const s = xaBeA64CspEvRunStart(v, al_wrap((i - 1n)));
    const pl = xaBeA64CspEvPlan(xaBeA64CspEvSaves(v, sp, s, i, null), v, sp, i, s, n, nn, null);
    return xaBeA64CspEvSites(v, sp, al_wrap((i + 1n)), n, nn, (
      (pl === null)
        ? acc
        : cons(
          (" (site " + (al_str(i) + (" (plan" + (xaJoinRev(xaBeA64CspEvPlanText(pl, nn, null)) + "))")))),
          acc
        )
    ), skip);
  } else {
    return xaBeA64CspEvSites(v, sp, al_wrap((i + 1n)), n, nn, acc, skip);
  }
}

/** Full `(csp-v1 ...)` section text of one machine vector `v`. */
export function xaBeA64CspEvText(v: unknown): unknown {
  const n = al_len(v);
  const fp = xaBeA64CspEvFrame(v);
  const calls = xaBeA64CspEvCalls(v, 0n, n, null);
  const sites = xaBeA64CspEvSites(v, xaBeA64CspEvSpans(v, 0n, n, null, null, null), 0n, n, head(fp), null, new Map());
  return ("(csp-v1 " + (al_str(head(fp)) + (" " + (al_str(tail(fp)) + (" (imap) (def) (use) (calls" + (xaJoinRev(calls) + (")" + (xaJoinRev(sites) + ")"))))))));
}

