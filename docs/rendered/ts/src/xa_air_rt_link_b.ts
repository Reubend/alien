// [Alien pure view (ts) | 95 fns, 0 structs | 0 effectful]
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
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Accumulate upper capability bits (raws, pvec, map, pfold, pmapv, pmap, jit-sb, cli-gen) for symbol `nm`. */
// local
function xaAirRtDietRefBitsHi(nm: unknown, bits: unknown): unknown {
  const b8 = (
    (al_truthy(xaAirRtDietHasSubP(nm, "raws")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "f64_struct")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "i64_struct")))
      ? (bits | 256n)
      : bits
  );
  const b9 = (al_truthy(xaAirRtDietHasSubP(nm, "pvec")) ? (b8 | 512n) : b8);
  const b10 = (
    (al_truthy(xaAirRtDietHasSubP(nm, "map")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "hnode")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "parse_lisp")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "json")))
      ? (b9 | 1024n)
      : b9
  );
  const b11 = (
    (al_truthy(stringEqAt(nm, 0n, "rt_b_pfold")) ||
      al_truthy(stringEqAt(nm, 0n, "rt_clo_pfold")) ||
      al_equal(nm, "rt_acr_pfold"))
      ? (b10 | 2048n)
      : b10
  );
  const b12 = (
    (al_truthy(stringEqAt(nm, 0n, "rt_b_pmap_vec")) ||
      al_truthy(stringEqAt(nm, 0n, "rt_clo_pmap_vec")) ||
      al_equal(nm, "rt_acr_pmap_vec"))
      ? (b11 | 4096n)
      : b11
  );
  const b14 = (
    (al_truthy(xaAirRtDietHasSubP(nm, "xa_jit_sandbox")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "xa_jit_compile")) ||
      al_truthy(xaAirRtDietHasSubP(nm, "w2s_sb_common")) ||
      al_equal(nm, "rt_sandbox_worker_main") ||
      al_truthy(stringEqAt(nm, 0n, "rt_b_node_")) ||
      al_truthy(stringEqAt(nm, 0n, "rt_clo_node_")) ||
      al_truthy(stringEqAt(nm, 0n, "rt_acr_node_")) ||
      al_truthy(stringEqAt(nm, 0n, "rt_b_recv")) ||
      al_truthy(stringEqAt(nm, 0n, "rt_clo_recv")) ||
      al_truthy(stringEqAt(nm, 0n, "rt_acr_recv")) ||
      al_equal(nm, "rt_w2p_dec_val") ||
      al_equal(nm, "rt_wire_decode"))
      ? (b12 | 16384n)
      : b12
  );
  if (al_equal(nm, "rt_cli_validate_flags")) {
    return (b14 | 32768n);
  } else {
    return b14;
  }
}

/** Scan runtime symbol list `refs` into the closed-world diet capability bitmask `bits`. */
// local
function xaAirRtDietScanBits(refs: unknown, bits: unknown): unknown {
  if ((refs === null)) {
    return bits;
  } else {
    const nm = head(refs);
    return xaAirRtDietScanBits(tail(refs), (stringp(nm) ? xaAirRtDietRefBitsHi(nm, xaAirRtDietRefBitsLo(nm, bits)) : bits));
  }
}

/** Allowlist of user runtime calls proven not to allocate compound values or need generic formatting/symbol interning. */
// local
function xaAirRtCliMinURefOkP(nm: unknown): unknown {
  return (
    al_bool((!stringp(nm))) ||
    (
      al_equal(nm, "rt_b_print_str") ||
      (
        al_equal(nm, "rt_b_print_err_str") ||
        (
          al_equal(nm, "rt_b_write_stdout") ||
          (
            al_equal(nm, "rt_b_null") ||
            (
              al_equal(nm, "rt_b_not") ||
              (
                al_equal(nm, "rt_b_eq") ||
                (
                  al_equal(nm, "rt_div_zero") ||
                  (
                    al_equal(nm, "rt_prim_oob") ||
                    (
                      al_equal(nm, "rt_sb_stack_err") ||
                      (
                        al_equal(nm, "rt_err_type") ||
                        (
                          al_equal(nm, "rt_err_i64_val") ||
                          (
                            al_equal(nm, "rt_err_not_num") ||
                            (
                              al_equal(nm, "rt_err_pair") ||
                              (
                                al_equal(nm, "rt_err_arity") ||
                                (
                                  al_equal(nm, "rt_err_notfn") ||
                                  (
                                    al_equal(nm, "rt_b_fx_add") ||
                                    (
                                      al_equal(nm, "rt_b_fx_sub") ||
                                      (
                                        al_equal(nm, "rt_b_fx_mul") ||
                                        (
                                          al_equal(nm, "rt_b_fx_div") ||
                                          (
                                            al_equal(nm, "rt_b_fx_mod") ||
                                            (
                                              al_equal(nm, "rt_b_fx_lt") ||
                                              (
                                                al_equal(nm, "rt_b_fx_gt") ||
                                                (
                                                  al_equal(nm, "rt_b_fx_le") ||
                                                  (
                                                    al_equal(nm, "rt_b_fx_ge") ||
                                                    (
                                                      al_equal(nm, "rt_b_fx_eq") ||
                                                      (
                                                        al_equal(nm, "rt_b_fxand") ||
                                                        (
                                                          al_equal(nm, "rt_b_fxor") ||
                                                          (
                                                            al_equal(nm, "rt_b_fxxor") ||
                                                            (
                                                              al_equal(nm, "rt_b_fxshl") ||
                                                              (
                                                                al_equal(nm, "rt_b_fxshr") ||
                                                                (
                                                                  al_equal(nm, "rt_b_string_length") ||
                                                                  (
                                                                    al_equal(nm, "rt_b_char_code_at") ||
                                                                    (
                                                                      al_equal(nm, "rt_b_string_eq_at") ||
                                                                      (
                                                                        al_equal(nm, "rt_b_string_find") ||
                                                                        (al_equal(nm, "rt_write_all") || al_equal(nm, "rt_write_cstr"))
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

/** True when every symbol in `u-refs` belongs to the minimal custom-CLI allowlist. */
// local
function xaAirRtCliMinURefsOkP(refs: unknown): unknown {
  if ((refs === null)) {
    return true;
  } else if (al_truthy(xaAirRtCliMinURefOkP(head(refs)))) {
    return xaAirRtCliMinURefsOkP(tail(refs));
  } else {
    return null;
  }
}

/** Append closed-world subtype and pool-kind aliases whose capability bit is clear in `bits` onto `acc`. */
// local
function xaAirRtAppendSubElfAlts(bits: unknown, acc: unknown): unknown {
  const a0 = (
    ((bits & 4n) === 0n)
      ? cons(
        cons("rt_b_f64_vec_set", "rt_lib_free_perm_slabs"),
        cons(
          cons("rt_b_f64_vec_ref", "rt_lib_free_perm_slabs"),
          cons(cons("rt_b_f64_vec_len", "rt_lib_free_perm_slabs"), acc)
        )
      )
      : acc
  );
  const a1 = (
    ((bits & 8n) === 0n)
      ? cons(
        cons("rt_b_f32_vec_set", "rt_lib_release_msgs"),
        cons(
          cons("rt_b_f32_vec_ref", "rt_lib_release_msgs"),
          cons(cons("rt_b_f32_vec_len", "rt_lib_release_msgs"), a0)
        )
      )
      : a0
  );
  const a2 = (
    ((bits & 16n) === 0n)
      ? cons(
        cons("rt_b_i64_vec_set", "rt_lib_free_orphans_raw"),
        cons(
          cons("rt_b_i64_vec_ref", "rt_lib_free_orphans_raw"),
          cons(cons("rt_b_i64_vec_len", "rt_lib_free_orphans_raw"), a1)
        )
      )
      : a1
  );
  const a3 = (
    ((bits & 32n) === 0n)
      ? cons(
        cons("rt_b_i32_vec_set", "rt_lib_wake_actors"),
        cons(
          cons("rt_b_i32_vec_ref", "rt_lib_wake_actors"),
          cons(cons("rt_b_i32_vec_len", "rt_lib_wake_actors"), a2)
        )
      )
      : a2
  );
  const a4 = (
    ((bits & 64n) === 0n)
      ? cons(
        cons("rt_b_u8_vec_set", "rt_lib_evict_handshakes"),
        cons(
          cons("rt_b_u8_vec_ref", "rt_lib_evict_handshakes"),
          cons(cons("rt_b_u8_vec_len", "rt_lib_evict_handshakes"), a3)
        )
      )
      : a3
  );
  const a5 = (
    ((bits & 128n) === 0n)
      ? cons(
        cons("rt_b_slice_ref", "rt_lib_reap_all"),
        cons(
          cons("rt_b_slice_to_string", "rt_lib_reap_all"),
          cons(cons("rt_b_slice_to_symbol", "rt_lib_reap_all"), a4)
        )
      )
      : a4
  );
  const a6 = (
    ((bits & 256n) === 0n)
      ? cons(
        cons("rt_w1d_raws_at", "rt_lib_stop_pool"),
        cons(cons("rt_w1d_eq_cross_struct", "rt_lib_stop_pool"), a5)
      )
      : a5
  );
  const a7 = (
    ((bits & 512n) === 0n)
      ? cons(
        cons("rt_b_pvec_get", "rt_lib_thr_key_set"),
        cons(
          cons("rt_b_pvec_set", "rt_lib_thr_key_set"),
          cons(cons("rt_b_pvec_len", "rt_lib_thr_key_set"), a6)
        )
      )
      : a6
  );
  const a8 = (
    ((bits & 1024n) === 0n)
      ? cons(
        cons("rt_w1d_map_put_unchecked", "rt_lib_thr_key_clear"),
        cons(
          cons("rt_w1d_hnode_eq", "rt_lib_thr_key_clear"),
          cons(cons("rt_w1d_hash_hnode", "rt_lib_thr_key_clear"), a7)
        )
      )
      : a7
  );
  const a9 = (((bits & 2048n) === 0n) ? cons(cons("rt_w2p_pfold_chunk_entry", "rt_lib_attach_tc"), a8) : a8);
  if (((bits & 4096n) === 0n)) {
    return cons(cons("rt_w2p_pmap_chunk_entry", "rt_lib_thread_detach"), a9);
  } else {
    return a9;
  }
}

/** True when any symbol in `refs` invokes `xa-try` (`rt_b_xa_try` / `rt_clo_xa_try`). */
export function xaAirRtRefsUseTryP(refs: unknown): unknown {
  if ((refs === null)) {
    return null;
  } else if (al_truthy((() => {
    const nm = head(refs);
    return (stringp(nm) && (al_equal(nm, "rt_b_xa_try") || al_equal(nm, "rt_clo_xa_try")));
  })())) {
    return true;
  } else {
    return xaAirRtRefsUseTryP(tail(refs));
  }
}

/** True when any symbol in `refs` interns or decodes symbols beyond static `t`. */
export function xaAirRtRefsUseSymP(refs: unknown): unknown {
  if ((refs === null)) {
    return null;
  } else if (al_truthy((() => {
    const nm = head(refs);
    return (
      stringp(nm) &&
      (
        al_equal(nm, "rt_intern_buf") ||
        (
          al_equal(nm, "rt_intern_buf_ptr") ||
          (
            al_equal(nm, "rt_b_string_to_symbol") ||
            (
              al_equal(nm, "rt_clo_string_to_symbol") ||
              (
                al_equal(nm, "rt_b_sym") ||
                (
                  al_equal(nm, "rt_clo_sym") ||
                  (
                    al_equal(nm, "rt_b_slice_to_symbol") ||
                    (
                      al_equal(nm, "rt_clo_slice_to_symbol") ||
                      (
                        al_equal(nm, "rt_str_range_to_sym") ||
                        (
                          al_equal(nm, "rt_b_parse_lisp") ||
                          (
                            al_equal(nm, "rt_clo_parse_lisp") ||
                            (al_equal(nm, "rt_cli_aln_file_arg") || al_equal(nm, "rt_cli_aln_manifest"))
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
  })())) {
    return true;
  } else {
    return xaAirRtRefsUseSymP(tail(refs));
  }
}

/** Append closed-world generic-CLI zero-arity and scalar-result aliases onto `acc`. */
// local
function xaAirRtAppendCliZeroAlts(uAll: unknown, cmod: unknown, cliMainP: unknown, allZeroP: unknown, hasReplP: unknown, scalarP: unknown, cliArgsP: unknown, ubits: unknown, acc: unknown): unknown {
  const a0 = (
    (al_truthy(cliMainP) || al_truthy(hasReplP))
      ? acc
      : cons(cons("rt_cli_run_repl", "rt_err_arity"), acc)
  );
  const a1 = (
    (al_truthy(cliMainP) || (!al_truthy(allZeroP)))
      ? a0
      : (() => {
        const b0 = cons(
          cons("rt_cli_file_arg", "rt_err_arity"),
          cons(
            cons("rt_cli_aln_file_arg", "rt_err_arity"),
            cons(cons("rt_cli_aln_manifest", "rt_err_arity"), a0)
          )
        );
        const parseOff = al_bool((!(al_truthy(xaAirRtInListP("rt_b_parse_lisp", uAll)))));
        const consOff = (
          al_truthy(scalarP)
            ? (al_bool((!al_truthy(cliArgsP))) && al_bool((!(al_truthy(xaAirRtInListP("rt_b_cons", uAll))))))
            : null
        );
        const cstrNoop = (
          al_truthy(consOff)
            ? (
              al_bool((!(al_truthy(xaAirRtInListP("rt_b_sys_argv", uAll))))) &&
              al_bool((!(al_truthy(xaAirRtInListP("rt_w1s_str_from_cstr", uAll)))))
            )
            : null
        );
        const b1 = (
          al_truthy(parseOff)
            ? cons(
              cons(
                "rt_b_parse_lisp",
                (al_truthy(cstrNoop) ? "rt_cli_parse_zero_args_cstr" : "rt_cli_parse_zero_args")
              ),
              cons(cons("rt_cli_args_list", "rt_cli_noop_id"), b0)
            )
            : b0
        );
        const cstrOff = (
          al_bool((!(al_truthy(xaAirRtInListP("rt_cstr_to_num", uAll))))) &&
          (al_bool((cmod === null)) || al_bool((xaCmodXcmbigord(cmod) === null)))
        );
        const b2 = (al_truthy(cstrOff) ? cons(cons("rt_cstr_to_num", "rt_err_arity"), b1) : b1);
        const s2nOff = (
          al_truthy(cstrOff)
            ? (
              al_truthy(parseOff)
                ? (
                  al_bool(((ubits & 1n) === 0n)) &&
                  (
                    al_bool((!(al_truthy(xaAirRtInListP("rt_b_string_to_number", uAll))))) &&
                    al_bool((!(al_truthy(xaAirRtInListP("rt_b_int", uAll)))))
                  )
                )
                : null
            )
            : null
        );
        const b2b = (al_truthy(s2nOff) ? cons(cons("rt_b_string_to_number", "rt_err_arity"), b2) : b2);
        const b3 = (al_truthy(consOff) ? cons(cons("rt_b_cons", "rt_err_arity"), b2b) : b2b);
        const b4 = (al_truthy(cstrNoop) ? cons(cons("rt_w1s_str_from_cstr", "rt_cli_noop_id"), b3) : b3);
        const b5 = (
          (al_truthy(scalarP) && (!(al_truthy(xaAirRtInListP("rt_b_reverse", uAll)))))
            ? cons(cons("rt_b_reverse", "rt_cli_noop_id"), b4)
            : b4
        );
        const b6 = (
          (al_truthy(scalarP) && (!(al_truthy(xaAirRtInListP("rt_b_car", uAll)))))
            ? cons(cons("rt_b_car", "rt_err_arity"), b5)
            : b5
        );
        if ((al_truthy(scalarP) && (!(al_truthy(xaAirRtInListP("rt_b_cdr", uAll)))))) {
          return cons(cons("rt_b_cdr", "rt_err_arity"), b6);
        } else {
          return b6;
        }
      })()
  );
  if (((!al_truthy(cliMainP)) && al_truthy(allZeroP) && al_truthy(scalarP))) {
    return cons(cons("rt_cli_emit_result", "rt_cli_emit_result_scalar"), a1);
  } else {
    return a1;
  }
}

/** Build the compact standalone ELF alias list with full module/export/profile context (`u-all` = user+bclo+init refs). */
export function xaAirRtCompactElfAltsExt(uRefs: unknown, uAll: unknown, extraRoots: unknown, daemonP: unknown, cmod: unknown, cliMainP: unknown, allZeroP: unknown, hasReplP: unknown): unknown {
  const uBoth = xaAppendFast(uRefs, uAll);
  const parP = al_or(xaAirRtRefsUseParP(uBoth), () => xaAirRtRefsUseParP(extraRoots));
  const tryP = (al_truthy(parP) ? parP : xaAirRtRefsUseTryP(uBoth));
  const cloP = (al_truthy(parP) ? parP : (al_truthy(tryP) ? tryP : xaAirRtRefsUseCloP(uBoth)));
  const arenaP = (al_truthy(parP) ? parP : xaAirRtRefsUseArenaP(uBoth));
  const cliArgsP = al_or(xaAirRtInListP("rt_b_cli_args", uBoth), () => xaAirRtInListP("rt_clo_cli_args", uBoth));
  const allZeroEff = (
    al_truthy(allZeroP)
      ? al_bool((!(al_truthy(xaAirRtInListP("rt_w2s_jit_cli_exec", extraRoots)))))
      : null
  );
  const a0 = xaAirRtStandaloneJitAlts();
  const a1 = (al_truthy(parP) ? a0 : cons(cons("rt_sb_unlock_locks", "rt_sb_unlock_locks_nopar"), a0));
  const a2 = ((al_truthy(parP) ||
    al_truthy(xaAirRtRefsUseApplyP(uBoth)) ||
    al_truthy(xaAirRtRefsUseApplyP(extraRoots))) ? a1 : (((!al_truthy(cliMainP)) && al_truthy(allZeroP)) ? cons(cons("rt_apply_list", "rt_apply_list_zero"), a1) : cons(cons("rt_apply_list", "rt_apply_list_plain"), a1)));
  const a3 = (al_truthy(daemonP) ? a2 : cons(cons("rt_cli_run_comp_daemon", "rt_cli_no_comp_daemon"), a2));
  const a3b = (
    ((!(cmod === null)) && (xaCmodXcmprof(cmod) === null))
      ? cons(cons("rt_print_profile", "rt_print_profile_empty"), a3)
      : a3
  );
  const a3c = (al_truthy(cloP) ? a3b : cons(cons("rt_err_arity_clo", "rt_err_arity"), a3b));
  const a3d = (al_truthy(tryP) ? a3c : cons(cons("rt_fatal_str", "rt_fatal_str_plain"), a3c));
  const ubits = xaAirRtDietScanBits(uBoth, 0n);
  const noConsts = (
    al_bool((!(cmod === null))) &&
    (
      al_bool((xaCmodXcmsymord(cmod) === null)) &&
      (al_bool((xaCmodXcmbigord(cmod) === null)) && al_bool((xaCmodXcmquos(cmod) === null)))
    )
  );
  const scalarP = (
    (!al_truthy(parP))
      ? (
        (!al_truthy(tryP))
          ? (
            (!al_truthy(cloP))
              ? (
                (!al_truthy(arenaP))
                  ? (
                    al_truthy(noConsts)
                      ? (
                        ((ubits & 16383n) === 0n)
                          ? (((ubits & 16384n) === 0n) ? xaAirRtCliMinURefsOkP(uBoth) : null)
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
  const a3e = xaAirRtAppendCliZeroAlts(uBoth, cmod, cliMainP, allZeroEff, hasReplP, scalarP, cliArgsP, ubits, a3d);
  const noSymP = (
    (!al_truthy(parP))
      ? (
        (!al_truthy(tryP))
          ? (
            al_truthy((al_truthy(cliMainP) ? cliMainP : allZeroEff))
              ? (
                al_bool((!(cmod === null))) &&
                (al_bool((xaCmodXcmsymord(cmod) === null)) && al_bool((!al_truthy(xaAirRtRefsUseSymP(uBoth)))))
              )
              : null
          )
          : null
      )
      : null
  );
  const a3f = (
    al_truthy(noSymP)
      ? cons(
        cons("rt_intern_buf", "rt_intern_t_only"),
        cons(cons("rt_w1s_gc_sweep_syms_2gen", "rt_freeze_noop"), a3e)
      )
      : a3e
  );
  const a3g = ((al_truthy(parP) || (!al_truthy(noConsts))) ? a3f : (al_truthy(scalarP) ? cons(cons("rt_freeze_const_globals", "rt_freeze_noop"), a3f) : cons(cons("rt_freeze_const_globals", "rt_freeze_soft_init"), a3f)));
  const bits = (
    ((!al_truthy(cliMainP)) && (!al_truthy(allZeroP)))
      ? xaAirRtDietScanBits(extraRoots, ubits)
      : ubits
  );
  if ((!((bits & 16384n) === 0n))) {
    return a3g;
  } else {
    const a4 = (((bits & 1n) === 0n) ? xaAppendFast(xaAirRtNoFltElfAlts(), a3g) : a3g);
    const a5 = (((bits & 2n) === 0n) ? xaAppendFast(xaAirRtNoFutElfAlts(), a4) : a4);
    const a6 = xaAirRtAppendSubElfAlts(bits, a5);
    if (((!al_truthy(arenaP)) &&
      (!al_truthy(parP)) &&
      (!al_truthy(tryP)) &&
      al_truthy(scalarP) &&
      (al_truthy(cliMainP) || al_truthy(allZeroEff)))) {
      return xaAppendFast(xaAirRtCliMinElfAlts(), a6);
    } else {
      return a6;
    }
  }
}

/** Build the compact standalone ELF alias list (legacy 3-arg wrapper). */
export function xaAirRtCompactElfAlts(uRefs: unknown, extraRoots: unknown, daemonP: unknown): unknown {
  return xaAirRtCompactElfAltsExt(uRefs, null, extraRoots, daemonP, null, null, null, true);
}

/**
 * Append closed-world subtype and pool-kind aliases onto `acc` for relocatable `.o`/`.obj` builds (routes dead
 * branches directly to `rt_err_type` rather than static-only `rt_lib_*` stubs).
 */
// local
function xaAirRtAppendSubObjAlts(bits: unknown, acc: unknown): unknown {
  const a0 = (
    ((bits & 4n) === 0n)
      ? cons(
        cons("rt_b_f64_vec_set", "rt_err_type"),
        cons(cons("rt_b_f64_vec_ref", "rt_err_type"), cons(cons("rt_b_f64_vec_len", "rt_err_type"), acc))
      )
      : acc
  );
  const a1 = (
    ((bits & 8n) === 0n)
      ? cons(
        cons("rt_b_f32_vec_set", "rt_err_type"),
        cons(cons("rt_b_f32_vec_ref", "rt_err_type"), cons(cons("rt_b_f32_vec_len", "rt_err_type"), a0))
      )
      : a0
  );
  const a2 = (
    ((bits & 16n) === 0n)
      ? cons(
        cons("rt_b_i64_vec_set", "rt_err_type"),
        cons(cons("rt_b_i64_vec_ref", "rt_err_type"), cons(cons("rt_b_i64_vec_len", "rt_err_type"), a1))
      )
      : a1
  );
  const a3 = (
    ((bits & 32n) === 0n)
      ? cons(
        cons("rt_b_i32_vec_set", "rt_err_type"),
        cons(cons("rt_b_i32_vec_ref", "rt_err_type"), cons(cons("rt_b_i32_vec_len", "rt_err_type"), a2))
      )
      : a2
  );
  const a4 = (
    ((bits & 64n) === 0n)
      ? cons(
        cons("rt_b_u8_vec_set", "rt_err_type"),
        cons(cons("rt_b_u8_vec_ref", "rt_err_type"), cons(cons("rt_b_u8_vec_len", "rt_err_type"), a3))
      )
      : a3
  );
  const a5 = (
    ((bits & 128n) === 0n)
      ? cons(
        cons("rt_b_slice_ref", "rt_err_type"),
        cons(
          cons("rt_b_slice_to_string", "rt_err_type"),
          cons(cons("rt_b_slice_to_symbol", "rt_err_type"), a4)
        )
      )
      : a4
  );
  const a6 = (
    ((bits & 256n) === 0n)
      ? cons(cons("rt_w1d_raws_at", "rt_err_type"), cons(cons("rt_w1d_eq_cross_struct", "rt_err_type"), a5))
      : a5
  );
  const a7 = (
    ((bits & 512n) === 0n)
      ? cons(
        cons("rt_b_pvec_get", "rt_err_type"),
        cons(cons("rt_b_pvec_set", "rt_err_type"), cons(cons("rt_b_pvec_len", "rt_err_type"), a6))
      )
      : a6
  );
  const a8 = (
    ((bits & 1024n) === 0n)
      ? cons(
        cons("rt_w1d_map_put_unchecked", "rt_err_type"),
        cons(cons("rt_w1d_hnode_eq", "rt_err_type"), cons(cons("rt_w1d_hash_hnode", "rt_err_type"), a7))
      )
      : a7
  );
  const a9 = (((bits & 2048n) === 0n) ? cons(cons("rt_w2p_pfold_chunk_entry", "rt_err_type"), a8) : a8);
  if (((bits & 4096n) === 0n)) {
    return cons(cons("rt_w2p_pmap_chunk_entry", "rt_err_type"), a9);
  } else {
    return a9;
  }
}

/** True when any symbol in `refs` enters an arena (`rt_arena_enter`). */
// local
function xaAirRtRefsUseArenaP(refs: unknown): unknown {
  if ((refs === null)) {
    return null;
  } else if (al_equal(head(refs), "rt_arena_enter")) {
    return true;
  } else {
    return xaAirRtRefsUseArenaP(tail(refs));
  }
}

/** Build closed-world compact aliases for relocatable `.o`/Mach-O/Win64 `.obj` objects with module context. */
export function xaAirRtCompactObjAltsExt(uRefs: unknown, extraRoots: unknown, libP: unknown, hasFfi: unknown, allValP: unknown, ffiFltP: unknown, cmod: unknown): unknown {
  const parP = al_or(xaAirRtRefsUseParP(uRefs), () => xaAirRtRefsUseParP(extraRoots));
  const tryP = (
    al_truthy(parP)
      ? parP
      : al_or(xaAirRtRefsUseTryP(uRefs), () => xaAirRtRefsUseTryP(extraRoots))
  );
  const cloP = (
    al_truthy(parP)
      ? parP
      : (
        al_truthy(tryP)
          ? tryP
          : al_or(xaAirRtRefsUseCloP(uRefs), () => xaAirRtRefsUseCloP(extraRoots))
      )
  );
  const arenaP = (
    al_truthy(parP)
      ? parP
      : al_or(xaAirRtRefsUseArenaP(uRefs), () => xaAirRtRefsUseArenaP(extraRoots))
  );
  const a0 = xaAppendFast(
    xaAirRtStandaloneJitAlts(),
    xaAppendFast(
      xaAirRtNonjitSbAlts(),
      [cons("rt_ffi_sb_cap_val", "rt_err_type"), cons("rt_ffi_sb_cap_i64", "rt_err_type")]
    )
  );
  const a1a = (
    al_truthy(parP)
      ? a0
      : xaAppendFast(
        [
          cons("rt_w2p_poa_drop", "rt_lib_stop_threads_nopar"),
          cons("rt_w2p_sbin_drop", "rt_w1s_los_drop"),
          cons("rt_w2p_sbin_release_all_tc", "rt_w1s_los_release_all_tc"),
          cons("rt_w2p_sym_young_clear", "rt_lib_stop_threads_nopar")
        ],
        xaAppendFast(xaAirRtCompactNoparAlts(), a0)
      )
  );
  const a1 = (
    (!al_truthy(libP))
      ? a1a
      : xaAppendFast(
        [
          cons("rt_w1s_compile_run_p", "rt_lib_stop_threads_nopar"),
          cons("rt_w1s_helper_spawn", "rt_lib_stop_threads_nopar"),
          cons("rt_w1s_env_flag1", "rt_lib_stop_threads_nopar"),
          cons("rt_w1s_env_old_va_cap", "rt_lib_stop_threads_nopar")
        ],
        a1a
      )
  );
  const i64ErrP = al_or(
    xaAirRtInListP("rt_err_i64_val", uRefs),
    () => xaAirRtInListP("rt_err_i64_val", extraRoots)
  );
  const a2 = (al_truthy(cloP) ? a1 : cons(cons("rt_err_arity_clo", "rt_err_arity"), a1));
  const a2a = (al_truthy(i64ErrP) ? a2 : cons(cons("rt_err_i64_msg", "rt_err_type"), a2));
  const a2b = (
    al_truthy(arenaP)
      ? a2a
      : xaAppendFast(
        [
          cons("rt_arena_unwind_to", "rt_aot_jit_unwind"),
          cons("rt_arena_unwind_to_depth", "rt_aot_jit_unwind"),
          cons("rt_w1s_sync_arenas", "rt_aot_jit_unwind"),
          cons("rt_w1s_arena_grow", "rt_lib_stop_threads_nopar")
        ],
        a2a
      )
  );
  const a2c = (
    (al_truthy(libP) || al_truthy(hasFfi) || al_truthy(parP) || al_truthy(tryP))
      ? a2b
      : cons(cons("rt_fatal_str", "rt_fatal_str_plain"), a2b)
  );
  const noConsts = (
    al_bool((!(cmod === null))) &&
    (
      al_bool((xaCmodXcmsymord(cmod) === null)) &&
      (al_bool((xaCmodXcmbigord(cmod) === null)) && al_bool((xaCmodXcmquos(cmod) === null)))
    )
  );
  const noSymP = (
    al_bool((!al_truthy(parP))) &&
    (
      al_bool((!al_truthy(tryP))) &&
      (
        al_bool((!al_truthy(allValP))) &&
        (
          al_bool((!(cmod === null))) &&
          (
            al_bool((xaCmodXcmsymord(cmod) === null)) &&
            (
              al_bool((!al_truthy(xaAirRtRefsUseSymP(uRefs)))) &&
              al_bool((!al_truthy(xaAirRtRefsUseSymP(extraRoots))))
            )
          )
        )
      )
    )
  );
  const a2d = (
    al_truthy(noSymP)
      ? cons(
        cons("rt_intern_buf", "rt_intern_t_only"),
        cons(cons("rt_w1s_gc_sweep_syms_2gen", "rt_freeze_noop"), a2c)
      )
      : a2c
  );
  const bits0 = xaAirRtDietScanBits(extraRoots, xaAirRtDietScanBits(uRefs, 0n));
  const bits = (al_truthy(ffiFltP) ? (bits0 | 1n) : bits0);
  const noAllocP = (
    al_truthy(noConsts)
      ? (
        (!al_truthy(parP))
          ? (
            (!al_truthy(tryP))
              ? (
                (!al_truthy(cloP))
                  ? (
                    (!al_truthy(arenaP))
                      ? (
                        (!al_truthy(allValP))
                          ? (
                            (!al_truthy(ffiFltP))
                              ? (((bits0 & 16383n) === 0n) ? xaAirRtCliMinURefsOkP(uRefs) : null)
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
  const noFrzP = (
    (!al_truthy(parP))
      ? (
        al_truthy(noConsts)
          ? (
            (!al_truthy(libP))
              ? true
              : (al_truthy(noSymP) ? al_bool((xaCmodXcmtops(cmod) === null)) : null)
          )
          : null
      )
      : null
  );
  const a2e = ((!al_truthy(noFrzP)) ? a2d : (al_truthy(noAllocP) ? cons(cons("rt_freeze_const_globals", "rt_freeze_noop"), a2d) : cons(cons("rt_freeze_const_globals", "rt_freeze_soft_init"), a2d)));
  if ((!((bits & 16384n) === 0n))) {
    return a2e;
  } else {
    const a3 = (((bits & 2n) === 0n) ? xaAppendFast(xaAirRtNoFutElfAlts(), a2e) : a2e);
    if (al_truthy(allValP)) {
      return a3;
    } else {
      const a4 = (((bits & 1n) === 0n) ? xaAppendFast(xaAirRtNoFltElfAlts(), a3) : a3);
      return xaAirRtAppendSubObjAlts(bits, a4);
    }
  }
}

/** Build closed-world compact aliases for relocatable `.o`/Mach-O/Win64 `.obj` objects (legacy 5-arg wrapper). */
export function xaAirRtCompactObjAlts(uRefs: unknown, extraRoots: unknown, libP: unknown, allValP: unknown, ffiFltP: unknown): unknown {
  return xaAirRtCompactObjAltsExt(uRefs, extraRoots, libP, libP, allValP, ffiFltP, null);
}

/** Combined compact alternative list (JIT + no-par + non-JIT sandbox + no-closure-call arity stub) for object backends. */
export function xaAirRtCompactAllAlts(): unknown {
  return cons(
    cons("rt_err_arity_clo", "rt_err_arity"),
    xaAppendFast(
      xaAirRtStandaloneJitAlts(),
      xaAppendFast(xaAirRtCompactNoparAlts(), xaAppendFast(xaAirRtNonjitSbAlts(), xaAirRtNoFutElfAlts()))
    )
  );
}

/** True when a runtime symbol name can invoke a closure indirectly through `rt_call_clo` / `rt_call_clo_vec`. */
// local
function xaAirRtRefUsesCloP(nm: unknown): unknown {
  return (
    stringp(nm)
      ? (
        al_equal(nm, "rt_call_clo")
          ? true
          : (
            al_equal(nm, "rt_call_clo_vec")
              ? true
              : (
                al_equal(nm, "rt_b_apply")
                  ? true
                  : (
                    al_equal(nm, "rt_b_funcall")
                      ? true
                      : (
                        al_equal(nm, "rt_b_xa_try")
                          ? true
                          : (
                            al_equal(nm, "rt_b_map_fold")
                              ? true
                              : (al_equal(nm, "rt_b_pvec_fold") ? true : xaAirRtRefUsesParP(nm))
                          )
                      )
                  )
              )
          )
      )
      : null
  );
}

/** True when any symbol in `refs` can invoke a closure indirectly. */
// local
function xaAirRtRefsUseCloP(refs: unknown): unknown {
  if ((refs === null)) {
    return null;
  } else if (al_truthy(xaAirRtRefUsesCloP(head(refs)))) {
    return true;
  } else {
    return xaAirRtRefsUseCloP(tail(refs));
  }
}

/** True when a runtime symbol name can initialize or spawn actors, nodes, futures, work-steal pool workers, or ACR threads. */
// local
function xaAirRtRefUsesParP(nm: unknown): unknown {
  return (
    stringp(nm)
      ? al_or(
        stringEqAt(nm, 0n, "rt_b_spawn"),
        () => al_or(
          stringEqAt(nm, 0n, "rt_b_send"),
          () => al_or(
            stringEqAt(nm, 0n, "rt_b_recv"),
            () => al_or(
              stringEqAt(nm, 0n, "rt_b_self"),
              () => al_or(
                stringEqAt(nm, 0n, "rt_b_monitor"),
                () => al_or(
                  stringEqAt(nm, 0n, "rt_b_node_"),
                  () => al_or(
                    stringEqAt(nm, 0n, "rt_b_par_"),
                    () => al_or(
                      stringEqAt(nm, 0n, "rt_b_pmap"),
                      () => al_or(
                        stringEqAt(nm, 0n, "rt_b_pfold"),
                        () => al_or(
                          stringEqAt(nm, 0n, "rt_b_future"),
                          () => al_or(
                            stringEqAt(nm, 0n, "rt_b_force"),
                            () => al_or(
                              stringEqAt(nm, 0n, "rt_b_make_pid"),
                              () => al_or(
                                stringEqAt(nm, 0n, "rt_acr_"),
                                () => al_or(
                                  stringEqAt(nm, 0n, "rt_pal_thread_"),
                                  () => (al_equal(nm, "rt_w2p_enter_multicore") || al_equal(nm, "rt_w2p_pool_init"))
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
  );
}

/** True when any symbol in `refs` can spawn runtime concurrency threads (actors, nodes, futures, or pool). */
export function xaAirRtRefsUseParP(refs: unknown): unknown {
  if ((refs === null)) {
    return null;
  } else if (al_truthy(xaAirRtRefUsesParP(head(refs)))) {
    return true;
  } else {
    return xaAirRtRefsUseParP(tail(refs));
  }
}

/** True when any `(orig . alt)` edge in `alts` targets routine `tgt`. */
// local
function xaAirRtAltsHasTargetP(alts: unknown, tgt: unknown): unknown {
  if ((alts === null)) {
    return null;
  } else if (al_equal(tail(head(alts)), tgt)) {
    return true;
  } else {
    return xaAirRtAltsHasTargetP(tail(alts), tgt);
  }
}

/** Apply raw alias edges onto `(recs . aliases)` without adding implicit non-JIT defaults. */
// local
function xaAirRtApplyAliasEdges(alts: unknown, recs: unknown, aliases: unknown): unknown {
  if ((alts === null)) {
    return cons(recs, aliases);
  } else {
    const edge = head(alts);
    return xaAirRtApplyAliasEdges(tail(alts), ((recs === null) ? null : mapDel(recs, head(edge))), xaSbPut(head(edge), tail(edge), aliases));
  }
}

/**
 * Override old entry names for the runtime dependency walk. When `alts` is non-nil (any non-JIT standalone or
 * compact object build), also installs the unconditional non-JIT sandbox-mode-2 aliases and (when no-par is active)
 * `rt_w1s_fut_weak_sweep -> rt_lib_actor_detach_nopar` so wave preparation and selection stay identical.
 */
export function xaAirRtStandaloneJitAliases(alts: unknown, recs: unknown, aliases: unknown): unknown {
  if ((alts === null)) {
    return cons(recs, aliases);
  } else {
    const base = xaAirRtNonjitSbAlts();
    const base1 = (
      al_truthy(xaAirRtAltsHasTargetP(alts, "rt_sb_unlock_locks_nopar"))
        ? cons(cons("rt_w1s_fut_weak_sweep", "rt_lib_actor_detach_nopar"), base)
        : base
    );
    const p0 = xaAirRtApplyAliasEdges(base1, recs, aliases);
    return xaAirRtApplyAliasEdges(alts, head(p0), tail(p0));
  }
}

/**
 * Select reachable raw routines. A non-nil link mode also trims portable data; `compact` selects no-JIT
 * alternatives, and `compact-lib` (or `(compact-lib . alts)`) additionally drops unused error/arena/concurrency roots
 * for `--lib` objects. Always preserve complete signatures and the original ABI labels.
 */
export function xaAirRtShakenRawFromRefsOpts(target: unknown, uRefs: unknown, extraRoots: unknown, linkMode: unknown, index: unknown): unknown {
  const forms = xaAirRtFullMergedFormsFor(target);
  const maps = xaAirRtRawBuildMapsAndLbls(forms, new Map(), new Map(), xaAirRtDefaultSigs(), null, new Map());
  const bodyM = nth(0n, maps);
  const aliasM0 = nth(1n, maps);
  const sigs = nth(2n, maps);
  const errRoots = nth(3n, maps);
  const lblMap = xaAirRtAddTrampLbls(nth(4n, maps));
  const clP = (
    al_eq(linkMode, sym("compact-lib")) ||
    (pairp(linkMode) && al_eq(head(linkMode), sym("compact-lib")))
  );
  const cmpP = (
    al_truthy(clP)
      ? clP
      : (al_eq(linkMode, sym("compact")) || (pairp(linkMode) && al_eq(head(linkMode), sym("compact"))))
  );
  const clCloP = (al_truthy(clP) ? al_or(xaAirRtRefsUseCloP(uRefs), () => xaAirRtRefsUseCloP(extraRoots)) : null);
  const coreRoots = (al_truthy(clP) ? (
    al_truthy(clCloP)
      ? cons("rt_err_arity_clo", xaAirRtCompactLibCoreRoots())
      : xaAirRtCompactLibCoreRoots()
  ) : (al_truthy(cmpP) ? xaAirRtCompactCoreRoots() : xaAirRtShakeCoreRoots()));
  const wl0 = (
    al_truthy(cmpP)
      ? xaRevPrepend(coreRoots, xaRevPrepend(extraRoots, uRefs))
      : xaRevPrepend(errRoots, xaRevPrepend(coreRoots, xaRevPrepend(extraRoots, uRefs)))
  );
  const alts = ((pairp(linkMode) &&
    (al_eq(head(linkMode), sym("compact")) || al_eq(head(linkMode), sym("compact-lib")))) ? tail(linkMode) : (al_truthy(clP) ? (() => {
    const a0 = (
      (al_truthy(xaAirRtRefsUseParP(uRefs)) || al_truthy(xaAirRtRefsUseParP(extraRoots)))
        ? xaAirRtStandaloneJitAlts()
        : xaAppendFast(xaAirRtStandaloneJitAlts(), xaAirRtCompactNoparAlts())
    );
    if (al_truthy(clCloP)) {
      return a0;
    } else {
      return cons(cons("rt_err_arity_clo", "rt_err_arity"), a0);
    }
  })() : (al_eq(linkMode, sym("compact")) ? (
    (al_truthy(xaAirRtRefsUseParP(uRefs)) || al_truthy(xaAirRtRefsUseParP(extraRoots)))
      ? xaAirRtStandaloneJitAlts()
      : xaAppendFast(xaAirRtStandaloneJitAlts(), xaAirRtCompactNoparAlts())
  ) : null)));
  const aliasM = ((alts === null) ? aliasM0 : tail(xaAirRtStandaloneJitAliases(alts, null, aliasM0)));
  const bcloTbl = xaAirRtBcloTable();
  const visited = (
    al_truthy(linkMode)
      ? xaAirRtRawWorklistIndexed(wl0, new Map(), aliasM, bodyM, target, bcloTbl, index)
      : xaAirRtRawWorklist(wl0, new Map(), aliasM, bodyM, target, bcloTbl)
  );
  const keptForms0 = xaAirRtRawFilterForms(forms, visited, null);
  const keptForms = (
    al_truthy(xaAirRtStaticTargetP(target))
      ? xaAirRtDropPalData(
        keptForms0,
        xaAirRtPalDataLabelSet(xaAirRtPalData(), new Map()),
        al_bool((!(xaSbGet("rt_ffi_trap_msg", visited) === null))),
        null
      )
      : keptForms0
  );
  const dr = xaAirRtSplitModItems(keptForms, null, null);
  return [
    (al_truthy(linkMode) ? xaAirRtRawLiveData(head(dr), visited, null) : head(dr)),
    tail(dr),
    sigs,
    lblMap,
    visited
  ];
}

/** Pre-shakes raw merged runtime routines before lowering with an explicit `link-mode`, returning (rt-mod . full-lbl-map). */
export function xaAirRtShakenModFromRefsMode(target: unknown, uRefs: unknown, extraRoots: unknown, fixEffP: unknown, linkMode: unknown): unknown {
  const raw = xaAirRtShakenRawFromRefsOpts(target, uRefs, extraRoots, linkMode, null);
  const fns0 = xaAirRtLowerRoutines(nth(1n, raw), target, nth(2n, raw));
  const fns = (al_truthy(fixEffP) ? xaAirLFixEffectsOpts(fns0, true) : fns0);
  return cons(xaAirMkMod("xa_rt_full", nth(0n, raw), fns, ["privileged"]), nth(3n, raw));
}

/** Pre-shakes raw merged runtime routines before lowering to skip dead routines, returning (rt-mod . full-lbl-map). */
export function xaAirRtShakenModFromRefsOpts(target: unknown, uRefs: unknown, extraRoots: unknown, fixEffP: unknown): unknown {
  return xaAirRtShakenModFromRefsMode(target, uRefs, extraRoots, fixEffP, null);
}

/** Split the target's complete runtime without lowering it, including its platform-specific stubs. */
export function xaAirRtFullRawAndLblMapFor(target: unknown): unknown {
  const forms = xaAirRtFullMergedFormsFor(target);
  const sigs = xaAirRtScanModSigs(forms, xaAirRtDefaultSigs());
  const dr = xaAirRtSplitModItems(forms, null, null);
  return [head(dr), tail(dr), sigs, xaAirRtAddTrampLbls(xaAirRtHdrLblLoop(forms, new Map()))];
}

/** Select the x86-64 SysV raw runtime for the template generator and stock x86-64 linker. */
export function xaAirRtFullRawAndLblMap(): unknown {
  return xaAirRtFullRawAndLblMapFor("x86-64");
}

/** Analyze feature preconditions over the entire x86-64 runtime, never an individually compiled routine. */
export function xaAirRtFpreTable(): unknown {
  return xaBeX64FpxPreconds(head(xaAirRtFullModAndLblMap("x86-64")));
}

/** Give raw backend regression fixtures the same exact numeric leaves as the production runtime. */
export function xaAirRtLinkFixture(user: unknown): unknown {
  const rt = xaAirRtFullModAndLblMap("x86-64");
  const fns = xaAirModFuncs(head(rt));
  const maps = xaAirRtShakeBuildRtMaps(fns, new Map(), new Map(), null);
  const roots = xaAirRtShakeScanModFns(xaAirModFuncs(user), null);
  const live = xaAirRtShakeWorklist(roots, new Map(), nth(1n, maps), head(maps));
  const kept = xaAirLFixEffectsOpts(xaAirRtShakeFilterFns(fns, live, null), true);
  return cons(
    xaAirMkMod(
      xaAirModName(user),
      xaAirModData(user),
      xaAppendFast(xaAirModFuncs(user), kept),
      xaAirModAttrs(user)
    ),
    tail(rt)
  );
}

/** Builds a name -> t membership map over raw (routine ...) forms (stands in for lowered-function lookups). */
export function xaAirRtRformNamesMap(rforms: unknown, m: unknown): unknown {
  if ((rforms === null)) {
    return m;
  } else {
    const nm = xaAirRtRoutineName(head(rforms));
    return xaAirRtRformNamesMap(tail(rforms), (stringp(nm) ? xaSbPut(nm, true, m) : m));
  }
}

/**
 * Returns one lowered function's distinct builtin-closure labels in first-occurrence order (per-function slice
 * of `xa-air-rt-collect-fns-bclos`, so parallel workers can scan their own functions).
 */
export function xaAirRtFnBcloList(fn: unknown, tbl: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  return reverse(tail(xaAirRtCollectBlksBclos(blks, 0n, xaAirVNblks(blks), tbl, new Map(), null)));
}

/** Per-function builtin-closure label lists for a lowered function list (module order). */
export function xaAirRtFnsBcloLists(fns: unknown, tbl: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirRtFnsBcloLists(tail(fns), tbl, cons(xaAirRtFnBcloList(head(fns), tbl), acc));
  }
}

/** Appends the not-yet-seen labels of one ordered label list onto a (seen . acc-rev) accumulator pair. */
export function xaAirRtMergeBcloList(xs: unknown, seen: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(seen, acc);
  } else if (al_truthy(xaSbHasP(head(xs), seen))) {
    return xaAirRtMergeBcloList(tail(xs), seen, acc);
  } else {
    return xaAirRtMergeBcloList(tail(xs), xaSbPut(head(xs), true, seen), cons(head(xs), acc));
  }
}

/**
 * Folds per-function builtin-closure lists (in module function order) into a global (seen . acc-rev) pair,
 * matching a sequential `xa-air-rt-collect-fns-bclos` scan of the same functions.
 */
export function xaAirRtMergeFnBcloLists(lists: unknown, seen: unknown, acc: unknown): unknown {
  if ((lists === null)) {
    return cons(seen, acc);
  } else {
    const m = xaAirRtMergeBcloList(head(lists), seen, acc);
    return xaAirRtMergeFnBcloLists(tail(lists), head(m), tail(m));
  }
}

/**
 * Same result as `xa-air-rt-collect-bclo-refs` for a runtime module whose functions were scanned per function
 * (`fn-lists`, module order) instead of materialized: then data, `cmod` data and `cmod` quotes are scanned.
 */
export function xaAirRtBcloRefsFromFnLists(fnLists: unknown, data: unknown, cmod: unknown, tbl: unknown): unknown {
  const r0 = xaAirRtMergeFnBcloLists(fnLists, new Map(), null);
  const r1 = xaAirRtScanSexpBclos(data, tbl, head(r0), tail(r0));
  const r2 = ((cmod === null) ? r1 : xaAirRtScanSexpBclos(xaCmodXcmdata(cmod), tbl, head(r1), tail(r1)));
  const r3 = ((cmod === null) ? r2 : xaAirRtScanSexpBclos(xaCmodXcmquos(cmod), tbl, head(r2), tail(r2)));
  return reverse(tail(r3));
}

/** Pre-shakes and lowers the portable runtime from a user AIR module's references with explicit link mode. */
export function xaAirRtShakenModAndLblMapMode(target: unknown, userLmod: unknown, extraRoots: unknown, fixEffP: unknown, linkMode: unknown): unknown {
  const uRefs = ((userLmod === null) ? null : xaAirRtShakeScanModFns(xaAirModFuncs(userLmod), null));
  return xaAirRtShakenModFromRefsMode(target, uRefs, extraRoots, fixEffP, linkMode);
}

/** Pre-shakes and lowers the portable runtime from a user AIR module's references with optional effect fixup. */
export function xaAirRtShakenModAndLblMapOpts(target: unknown, userLmod: unknown, extraRoots: unknown, fixEffP: unknown): unknown {
  return xaAirRtShakenModAndLblMapMode(target, userLmod, extraRoots, fixEffP, null);
}

/** Pre-shakes and lowers the portable runtime (without effect fixup) together with its full label map. */
export function xaAirRtShakenModAndLblMap(target: unknown, userLmod: unknown, extraRoots: unknown): unknown {
  return xaAirRtShakenModAndLblMapOpts(target, userLmod, extraRoots, null);
}

/** Returns only the pre-shaken lowered AIR runtime module for a user program and extra roots. */
export function xaAirRtShakenMod(target: unknown, userLmod: unknown, extraRoots: unknown): unknown {
  return head(xaAirRtShakenModAndLblMapOpts(target, userLmod, extraRoots, null));
}

/** Deduplicates runtime symbol names while preserving stable export order for the JIT symbol table. */
export function xaAirRtJitSymsDedup(xs: unknown, seen: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const s = head(xs);
    if ((stringp(s) && (xaSbGet(s, seen) === null))) {
      return xaAirRtJitSymsDedup(tail(xs), xaSbPut(s, true, seen), cons(s, acc));
    } else {
      return xaAirRtJitSymsDedup(tail(xs), seen, acc);
    }
  }
}

/**
 * Emits rt_tail_guard_chk, the standalone return-value check of the x86-64 tail guard: rax = return value
 * (preserved), r11 = guard code (0..21); clears gs:224 (MV marker) and clobbers only r10/r11.
 */
// local
function xaAirRtEmitTailGuardChkX64Onto(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("rt_tail_guard_chk"),
    movGsi64(224n, 0n),
    cmpRi(11n, 0n),
    jcc("e", ".Lrt_tg_ok"),
    cmpRi(11n, 1n),
    jcc("ne", ".Lrt_tg_c6"),
    testRi(0n, 7n),
    jcc("e", ".Lrt_tg_ok"),
    movRr(7n, 0n),
    movRr(6n, 0n),
    jmp("rt_err_i64_val"),
    label(".Lrt_tg_c6"),
    cmpRi(11n, 6n),
    jcc("ne", ".Lrt_tg_c17"),
    cmpRi(0n, 7n),
    jcc("e", ".Lrt_tg_ok"),
    movRr(10n, 0n),
    andRi(10n, 7n),
    cmpRi(10n, 1n),
    jcc("e", ".Lrt_tg_ok"),
    jmp("rt_err_type"),
    label(".Lrt_tg_c17"),
    cmpRi(11n, 17n),
    jcc("ne", ".Lrt_tg_c7"),
    movRr(10n, 0n),
    andRi(10n, 7n),
    cmpRi(10n, 0n),
    jcc("e", ".Lrt_tg_ok"),
    cmpRi(10n, 6n),
    jcc("e", ".Lrt_tg_ok"),
    cmpRi(10n, 5n),
    jcc("ne", "rt_err_type"),
    movRm(10n, 0n, -5n),
    andRi(10n, 248n),
    cmpRi(10n, 216n),
    jcc("e", ".Lrt_tg_ok"),
    jmp("rt_err_type"),
    label(".Lrt_tg_c7"),
    cmpRi(11n, 7n),
    jcc("ne", ".Lrt_tg_tags"),
    movRr(10n, 0n),
    andRi(10n, 7n),
    cmpRi(10n, 5n),
    jcc("ne", "rt_err_type"),
    movRm(10n, 0n, -5n),
    andRi(10n, 248n),
    cmpRi(10n, 104n),
    jcc("e", ".Lrt_tg_ok"),
    cmpRi(10n, 120n),
    jcc("e", ".Lrt_tg_ok"),
    cmpRi(10n, 152n),
    jcc("e", ".Lrt_tg_ok"),
    jmp("rt_err_type"),
    label(".Lrt_tg_tags"),
    movRr(10n, 0n),
    andRi(10n, 7n),
    cmpRi(11n, 3n),
    jcc("ne", ".Lrt_tg_t4"),
    cmpRi(10n, 2n),
    jcc("e", ".Lrt_tg_ok"),
    jmp("rt_err_type"),
    label(".Lrt_tg_t4"),
    cmpRi(11n, 4n),
    jcc("ne", ".Lrt_tg_t5"),
    cmpRi(10n, 3n),
    jcc("e", ".Lrt_tg_ok"),
    jmp("rt_err_type"),
    label(".Lrt_tg_t5"),
    cmpRi(11n, 5n),
    jcc("ne", ".Lrt_tg_t9"),
    cmpRi(10n, 1n),
    jcc("e", ".Lrt_tg_ok"),
    jmp("rt_err_type"),
    label(".Lrt_tg_t9"),
    cmpRi(11n, 9n),
    jcc("ne", ".Lrt_tg_t18"),
    cmpRi(10n, 4n),
    jcc("e", ".Lrt_tg_ok"),
    jmp("rt_err_type"),
    label(".Lrt_tg_t18"),
    cmpRi(11n, 18n),
    jcc("ne", ".Lrt_tg_sub"),
    cmpRi(10n, 6n),
    jcc("e", ".Lrt_tg_ok"),
    jmp("rt_err_type"),
    label(".Lrt_tg_sub"),
    cmpRi(10n, 5n),
    jcc("ne", "rt_err_type"),
    movRm(10n, 0n, -5n),
    andRi(10n, 248n),
    cmpRi(11n, 2n),
    jcc("ne", ".Lrt_tg_s8"),
    cmpRi(10n, 216n),
    jcc("e", ".Lrt_tg_ok"),
    jmp("rt_err_type"),
    label(".Lrt_tg_s8"),
    cmpRi(11n, 8n),
    jcc("ne", ".Lrt_tg_s10"),
    cmpRi(10n, 168n),
    jcc("e", ".Lrt_tg_ok"),
    jmp("rt_err_type"),
    label(".Lrt_tg_s10"),
    cmpRi(11n, 10n),
    jcc("ne", ".Lrt_tg_s11"),
    cmpRi(10n, 200n),
    jcc("e", ".Lrt_tg_ok"),
    jmp("rt_err_type"),
    label(".Lrt_tg_s11"),
    cmpRi(11n, 11n),
    jcc("ne", ".Lrt_tg_s12"),
    cmpRi(10n, 72n),
    jcc("e", ".Lrt_tg_ok"),
    jmp("rt_err_type"),
    label(".Lrt_tg_s12"),
    cmpRi(11n, 12n),
    jcc("ne", ".Lrt_tg_s13"),
    cmpRi(10n, 136n),
    jcc("e", ".Lrt_tg_ok"),
    jmp("rt_err_type"),
    label(".Lrt_tg_s13"),
    cmpRi(11n, 13n),
    jcc("ne", ".Lrt_tg_s14"),
    cmpRi(10n, 56n),
    jcc("e", ".Lrt_tg_ok"),
    jmp("rt_err_type"),
    label(".Lrt_tg_s14"),
    cmpRi(11n, 14n),
    jcc("ne", ".Lrt_tg_s15"),
    cmpRi(10n, 88n),
    jcc("e", ".Lrt_tg_ok"),
    jmp("rt_err_type"),
    label(".Lrt_tg_s15"),
    cmpRi(11n, 15n),
    jcc("ne", ".Lrt_tg_s16"),
    cmpRi(10n, 184n),
    jcc("e", ".Lrt_tg_ok"),
    jmp("rt_err_type"),
    label(".Lrt_tg_s16"),
    cmpRi(11n, 16n),
    jcc("ne", ".Lrt_tg_s19"),
    cmpRi(10n, 248n),
    jcc("e", ".Lrt_tg_ok"),
    jmp("rt_err_type"),
    label(".Lrt_tg_s19"),
    cmpRi(11n, 19n),
    jcc("ne", ".Lrt_tg_s20"),
    cmpRi(10n, 176n),
    jcc("e", ".Lrt_tg_ok"),
    jmp("rt_err_type"),
    label(".Lrt_tg_s20"),
    cmpRi(11n, 20n),
    jcc("ne", ".Lrt_tg_s21"),
    cmpRi(10n, 120n),
    jcc("e", ".Lrt_tg_ok"),
    jmp("rt_err_type"),
    label(".Lrt_tg_s21"),
    cmpRi(11n, 21n),
    jcc("ne", ".Lrt_tg_s22"),
    cmpRi(10n, 152n),
    jcc("e", ".Lrt_tg_ok"),
    jmp("rt_err_type"),
    label(".Lrt_tg_s22"),
    cmpRi(11n, 22n),
    jcc("ne", ".Lrt_tg_s23"),
    cmpRi(10n, 64n),
    jcc("e", ".Lrt_tg_ok"),
    jmp("rt_err_type"),
    label(".Lrt_tg_s23"),
    cmpRi(11n, 23n),
    jcc("ne", "rt_err_type"),
    cmpRi(10n, 96n),
    jcc("e", ".Lrt_tg_ok"),
    jmp("rt_err_type"),
    label(".Lrt_tg_ok"),
    ret()
  );
}

/**
 * Emits the x86-64 O(1)-stack return-guard and MV-truncation trampoline (`rt_tail_guard`, `rt_tail_guard_ret`,
 * `rt_tail_guard_chk`) onto an xa-asm accumulator.
 * Entry (via jmp after caller epilogue): rdi..r9 = args 0..5, r10 = clo, r11 = target code addr,
 * rax = guard code (0 = MV truncation only, 1..23 = primitive type guard + MV truncation).
 * Pushes at most one 0-GC-slot frame ([rbp-8] = 0, [rbp-16] = 49-bit exact-order guard state):
 *   bits  2..23: mask_B  (non-fix guards inner to the most recent fix guard)
 *   bit   24   : has_fix (whether code 1 / i64 guard is active)
 *   bits 25..48: mask_A  (non-fix guards outer to the most recent fix guard, shifted by 25)
 */
export function xaAirRtEmitTailGuardX64Onto(acc: unknown): unknown {
  return xaAsm(
    acc,
    label("rt_tail_guard"),
    push(0n),
    push(1n),
    push(7n),
    leaRip(7n, "rt_tail_guard_ret"),
    movRm(1n, 4n, 24n),
    cmpRr(1n, 7n),
    jcc("ne", ".Lrt_tg_push_new"),
    cmpRi(0n, 0n),
    jcc("e", ".Lrt_tg_go"),
    cmpRi(0n, 1n),
    jcc("ne", ".Lrt_tg_upd_b"),
    movRm(1n, 4n, 32n),
    movRr(7n, 1n),
    andRi(7n, 16777212n),
    shlRi(7n, 25n),
    andRi(1n, -16777216n),
    orRr(1n, 7n),
    orRi(1n, 16777216n),
    movMr(4n, 32n, 1n),
    jmp(".Lrt_tg_go"),
    label(".Lrt_tg_upd_b"),
    movRr(1n, 0n),
    movRi(7n, 1n),
    shlRcl(7n),
    movRm(1n, 4n, 32n),
    orRr(1n, 7n),
    movMr(4n, 32n, 1n),
    label(".Lrt_tg_go"),
    pop(7n),
    pop(1n),
    pop(0n),
    jmpR(11n),
    label(".Lrt_tg_push_new"),
    cmpRi(0n, 0n),
    jcc("e", ".Lrt_tg_push"),
    cmpRi(0n, 1n),
    jcc("ne", ".Lrt_tg_init_b"),
    movRi(0n, 16777216n),
    jmp(".Lrt_tg_push"),
    label(".Lrt_tg_init_b"),
    movRr(1n, 0n),
    movRi(0n, 1n),
    shlRcl(0n),
    label(".Lrt_tg_push"),
    pop(7n),
    pop(1n),
    addRi(4n, 8n),
    push(5n),
    movRr(5n, 4n),
    pushI(0n),
    push(0n),
    callR(11n),
    label("rt_tail_guard_ret"),
    movRm(11n, 5n, -16n),
    andRi(11n, 16777212n),
    call(".Lrt_tg_chk_mask"),
    movRm(11n, 5n, -16n),
    testRi(11n, 16777216n),
    jcc("e", ".Lrt_tg_p3"),
    movRi(11n, 1n),
    call("rt_tail_guard_chk"),
    label(".Lrt_tg_p3"),
    movRm(11n, 5n, -16n),
    shrRi(11n, 25n),
    call(".Lrt_tg_chk_mask"),
    movGsi64(224n, 0n),
    movRr(4n, 5n),
    pop(5n),
    ret(),
    label(".Lrt_tg_chk_mask"),
    cmpRi(11n, 0n),
    jcc("e", ".Lrt_tg_cm_done"),
    push(11n),
    bsfRr(11n, 11n),
    call("rt_tail_guard_chk"),
    pop(11n),
    leaRm(10n, 11n, -1n),
    andRr(11n, 10n),
    jmp(".Lrt_tg_chk_mask"),
    label(".Lrt_tg_cm_done"),
    ret(),
    xaAirRtEmitTailGuardChkX64Onto
  );
}

/**
 * Raw-pointer FD builtins (`sys-fd-read-ptr`, `sys-fd-read-exact-ptr`, `sys-fd-write-ptr`, which need `io` + `ffi`):
 * their entry routines and builtin closures.
 */
export function xaAirRtRawFdPtrSymP(s: unknown): unknown {
  return (
    al_equal(s, "rt_b_sys_fd_read_ptr") ||
    (
      al_equal(s, "rt_b_sys_fd_read_exact_ptr") ||
      (
        al_equal(s, "rt_b_sys_fd_write_ptr") ||
        (
          al_equal(s, "rt_clo_sys_fd_read_ptr") ||
          (al_equal(s, "rt_clo_sys_fd_read_exact_ptr") || al_equal(s, "rt_clo_sys_fd_write_ptr"))
        )
      )
    )
  );
}

/**
 * Predicate excluding --lib/PAL/FFI routines from the static zero-libc ELF64 JIT symbol table. JIT units, Tier-1
 * sandboxes included, are never granted `ffi`, so nothing that touches raw memory is linkable from one: `rt_ffi_*`,
 * the in-place `rt_fbip_ffi_*`, the `rt_clo_ffi_*` builtin closures and the raw-pointer `sys-fd-*-ptr` symbols.
 */
export function xaAirRtJitSkipKeyP(s: unknown): unknown {
  return (
    stringp(s)
      ? (
        ((al_len(s) >= 7n) && al_equal(al_sub(s, 0n, 7n), "rt_lib_"))
          ? true
          : (
            ((al_len(s) >= 7n) && al_equal(al_sub(s, 0n, 7n), "rt_pal_"))
              ? true
              : (
                ((al_len(s) >= 7n) && al_equal(al_sub(s, 0n, 7n), "rt_ffi_"))
                  ? true
                  : (
                    ((al_len(s) >= 12n) && al_equal(al_sub(s, 0n, 12n), "rt_fbip_ffi_"))
                      ? true
                      : (
                        ((al_len(s) >= 11n) && al_equal(al_sub(s, 0n, 11n), "rt_clo_ffi_"))
                          ? true
                          : al_or(xaAirRtRawFdPtrSymP(s), () => al_equal(s, "rt_init_main_tc"))
                      )
                  )
              )
          )
      )
      : null
  );
}

/** Tail-recursively filters out --lib/PAL/FFI symbols from the static JIT symbol list. */
export function xaAirRtJitFilterKeys(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const x = head(xs);
    return xaAirRtJitFilterKeys(tail(xs), (al_truthy(xaAirRtJitSkipKeyP(x)) ? acc : cons(x, acc)));
  }
}

/**
 * Builds the complete exported JIT symbol list (runtime functions, trampolines, BSS globals, and rt_clo_* closures);
 * every source passes the skip filter, so no hand-assembled leaf or RW global in a raw-memory namespace is exported.
 */
export function xaAirRtJitSymsFrom(lmap: unknown): unknown {
  const bclo = xaAirRtBcloTable();
  const tramps = [
    "_start",
    "rt_gc_entry",
    "rt_x64_wr_slow",
    "rt_call_clo",
    "rt_call_clo_vec",
    "rt_tail_guard",
    "rt_tail_guard_chk",
    "rt_b_xa_try",
    "rt_unwind_return",
    "rt_bad_ret",
    "rt_try_catch",
    "rt_clone_thread",
    "rt_jit_invoke_tramp",
    "rt_sb_longjmp",
    "rt_sha256_blocks_shani",
    "rt_crc32c_hw",
    "rt_x64_detect_avx2_fma",
    "rt_x64_detect_avx512vl_dq",
    "rt_x64_detect_sse41",
    "rt_x64_detect_sha_ni",
    "rt_aead_hw_probe",
    "rt_aead_aes128_ecb_hw",
    "rt_aead_aes_ecb_hw",
    "rt_aead_aes128_cbcmac_hw",
    "rt_aead_aes128_ctr_hw",
    "rt_aead_aes128_gcm_hw",
    "rt_aead_aes256_gcm_hw",
    "rt_aead_chacha20_avx2",
    "rt_aead_chacha20_avx512",
    "rt_aead_aes256_gcm_siv_hw",
    "rt_argon2_fill_block_avx512",
    "rt_argon2_fill_block_avx2",
    "rt_sha512_hw_probe",
    "rt_sha512_blocks_hw",
    "rt_sha512_blocks_avx512",
    "rt_pqc_hw_probe",
    "rt_keccak4x_hw",
    "rt_keccak1x_hw",
    "rt_keccak1x_avx512",
    "rt_keccak1x_absorb_avx512",
    "rt_ntt_avx2",
    "rt_pqmul_avx2",
    "rt_ecc_hw_probe",
    "rt_fe25519_mul_hw",
    "rt_fe25519_sq_hw",
    "rt_p256_mont_mul_hw",
    "rt_p256_mont_sq_hw",
    "rt_fe25519_add_hw",
    "rt_fe25519_sub_hw",
    "rt_p256_add_hw",
    "rt_p256_sub_hw",
    "rt_p256_dbl_hw",
    "rt_p256_madd_hw",
    "rt_fe25519_ed_dbl_hw",
    "rt_fe25519_ed_add_hw",
    "rt_ecc_lookup_hw",
    "rt_p384_mont_mul_hw",
    "rt_p384_mont_sq_hw",
    "rt_p384_add_hw",
    "rt_p384_sub_hw",
    "rt_p384_lookup_hw",
    "rt_modexp_hw_probe",
    "rt_mont_mul_hw",
    "rt_mont_sqr_hw",
    "rt_mont_gather_hw",
    "rt_mont_rmodn_hw",
    "rt_cons_slow",
    "rt_f64_xmm0_to_int",
    "rt_bytes_notstr",
    "rt_err_i64_r0",
    "rt_err_i64_r1",
    "rt_err_i64_r2",
    "rt_err_i64_r3",
    "rt_err_i64_r4",
    "rt_err_i64_r5",
    "rt_err_i64_r6",
    "rt_err_i64_r7",
    "rt_err_i64_r8",
    "rt_err_i64_r9",
    "rt_err_i64_r10",
    "rt_err_i64_r11",
    "rt_err_i64_r12",
    "rt_err_i64_r13",
    "rt_err_i64_r14",
    "rt_err_i64_r15"
  ];
  const globals = [
    "xa_bss_base",
    "rt_static_roots_start",
    "rt_val_t",
    "rt_val_empty_str",
    "rt_user_cli_list",
    "rt_cli_call_args",
    "rt_static_roots_end",
    "rt_str_empty",
    "rt_jit_symtab",
    "rt_opt_sbworker",
    "rt_dyn_roots_head",
    "rt_mut_roots_head",
    "rt_const_roots_head",
    "rt_arena_stack",
    "rt_rem_head",
    "rt_arena_epoch_gen",
    "rt_cli_argc",
    "rt_cli_argv",
    "rt_cli_envp",
    "rt_main_stk_limit",
    "rt_const_frozen",
    "rt_perm_lock",
    "rt_perm_ptr",
    "rt_perm_end",
    "rt_sym_lock",
    "rt_sym_buckets",
    "rt_hash_seed",
    "rt_semi_size",
    "rt_multicore_active",
    "rt_weak_swept",
    "rt_node_id",
    "rt_next_local_id",
    "rt_ffi_handle_next_gen",
    "rt_actor_lock",
    "rt_actor_buckets",
    "rt_mon_fl_lock",
    "rt_mon_freelist",
    "rt_msg_slab_lock",
    "rt_msg_slab_head",
    "rt_msg_slab_cnt",
    "rt_xf_blk_lock",
    "rt_xf_blk_head",
    "rt_xf_blk_cnt",
    "rt_dead_thr_lock",
    "rt_dead_thr_head",
    "rt_pool_lock",
    "rt_pool_inited",
    "rt_pool_nworkers",
    "rt_pool_wake_seq",
    "rt_pool_l0_lock",
    "rt_pool_l0_job",
    "rt_pool_l0_gen",
    "rt_pool_l0_done",
    "rt_pool_l0_scratch",
    "rt_pool_l0_inline_job",
    "rt_pool_l1_lock",
    "rt_pool_l1_job",
    "rt_pool_l1_done",
    "rt_pool_l1_helpers",
    "rt_pool_l1_inline_job",
    "rt_pool_fut_lock",
    "rt_pool_fut_ring",
    "rt_pool_fut_head",
    "rt_pool_fut_tail",
    "rt_peer_lock",
    "rt_peer_buckets",
    "rt_listen_fd",
    "rt_listen_port",
    "rt_tcp_conn_cnt",
    "rt_remote_pend",
    "rt_cpend_next",
    "rt_conn_pend",
    "rt_hs_next",
    "rt_hs_slots",
    "rt_ux_fd_lock",
    "rt_ux_fd_generation",
    "rt_unix_fd_tab",
    "rt_shm_generation",
    "rt_shm_tab",
    "rt_proc_lock",
    "rt_proc_generation",
    "rt_rl_stdin_poison",
    "rt_media_hw_flags",
    "rt_proc_tab",
    "rt_has_avx2_fma",
    "rt_has_f16c",
    "rt_has_sse41",
    "rt_has_avx512vl_dq",
    "rt_has_sha_ni",
    "rt_has_sse42",
    "rt_mmap_tab",
    "rt_uring_tab",
    "rt_slab_pool"
  ];
  const all = xaAppendFast(mapKeys(lmap), xaAppendFast(tramps, xaAppendFast(globals, mapKeys(bclo))));
  return xaAirRtJitSymsDedup(xaAirRtJitFilterKeys(all, null), new Map(), null);
}

/** Returns the full deduplicated JIT runtime symbol table derived from the full merged label map. */
export function xaAirRtJitSyms(): unknown {
  return xaAirRtJitSymsFrom(xaAirRtFullFnLblMap());
}

/** Exclude closed-entry x64 routines from the JIT address table; only guarded runtime callers may reach them. */
export function xaAirRtJitSymsX64(lmap: unknown, p: unknown): unknown {
  return xaAirRtJitDropFpre(xaAirRtJitSymsFrom(lmap), p, null);
}

/** Preserve export ordering while omitting entries that depend on an incoming feature proof. */
// local
function xaAirRtJitDropFpre(names: unknown, p: unknown, rev: unknown): unknown {
  if ((names === null)) {
    return reverse(rev);
  } else {
    const nm = head(names);
    return xaAirRtJitDropFpre(tail(names), p, (al_truthy(xaSbGetVal(nm, p)) ? rev : cons(nm, rev)));
  }
}

/** Tests whether a symbol references any JIT or sandbox runtime entry point or closure. */
export function xaAirRtJitRefP(sym_2: unknown): unknown {
  return (
    al_equal(sym_2, "rt_b_xa_jit_call") ||
    (
      al_equal(sym_2, "rt_b_xa_jit_sandbox") ||
      (
        al_equal(sym_2, "rt_b_xa_jit_sandbox_stats") ||
        (
          al_equal(sym_2, "rt_b_xa_jit_sandbox_isolated") ||
          (
            al_equal(sym_2, "rt_build_jit_symalist") ||
            (
              al_equal(sym_2, "rt_clo_xa_jit_call") ||
              (
                al_equal(sym_2, "rt_clo_xa_jit_sandbox") ||
                (
                  al_equal(sym_2, "rt_clo_xa_jit_sandbox_stats") ||
                  al_equal(sym_2, "rt_clo_xa_jit_sandbox_isolated")
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Reports whether any symbol in a reference list invokes JIT or sandbox runtime support. */
export function xaAirRtAnyJitRefP(refs: unknown): unknown {
  if ((refs === null)) {
    return null;
  } else if (al_truthy(xaAirRtJitRefP(head(refs)))) {
    return true;
  } else {
    return xaAirRtAnyJitRefP(tail(refs));
  }
}

/** Tests whether a compiled module defines a JIT compiler entry function (xa-jit-compile*). */
export function xaAirRtJitFnNameP(nm: unknown): unknown {
  return (
    al_equal(nm, "xa-jit-compile") ||
    (
      al_equal(nm, "xa-jit-compile-sandbox") ||
      (al_equal(nm, "xa_jit_compile") || al_equal(nm, "xa_jit_compile_sandbox"))
    )
  );
}

/** Reports whether any function in a module is a JIT compiler entry point. */
export function xaAirRtAnyJitFnP(fns: unknown): unknown {
  if ((fns === null)) {
    return null;
  } else if (al_truthy(xaAirRtJitFnNameP(xaAirFnName(head(fns))))) {
    return true;
  } else {
    return xaAirRtAnyJitFnP(tail(fns));
  }
}

/** Determines whether a lowered module requires the full JIT symbol table and unshaken runtime exports. */
export function xaAirRtModUsesJitP(lmod: unknown): unknown {
  if ((lmod === null)) {
    return null;
  } else {
    return al_or(
      xaAirRtAnyJitFnP(xaAirModFuncs(lmod)),
      () => al_or(
        xaAirRtAnyJitRefP(xaAirRtShakeScanModFns(xaAirModFuncs(lmod), null)),
        () => xaAirRtAnyJitRefP(xaAirRtCollectBcloRefs(lmod, null))
      )
    );
  }
}

/** Filters candidate JIT symbol names to those actually defined in the linked symbol map. */
export function xaAirRtFilterDefinedSyms(syms: unknown, defMap: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return reverse(acc);
  } else {
    const s = head(syms);
    return xaAirRtFilterDefinedSyms(tail(syms), defMap, ((xaSbGet(s, defMap) === null) ? acc : cons(s, acc)));
  }
}

/** Builds a name-presence map from a list of AIR functions for subset parity assertions. */
export function xaAirRtFnNamesMap(fns: unknown, m: unknown): unknown {
  if ((fns === null)) {
    return m;
  } else {
    return xaAirRtFnNamesMap(tail(fns), xaSbPut(xaAirFnName(head(fns)), true, m));
  }
}

/** Checks that every function in a list is present in a target name map. */
export function xaAirRtFnSubsetP(fns: unknown, targetM: unknown): unknown {
  if ((fns === null)) {
    return true;
  } else if ((xaSbGet(xaAirFnName(head(fns)), targetM) === null)) {
    return null;
  } else {
    return xaAirRtFnSubsetP(tail(fns), targetM);
  }
}

/**
 * True when IR instructions a, b are `(15 r lbl)` (lea-rip) then `(71 360 r)`: lbl becomes the gs:[360] landing pad
 * that rt_sb_longjmp jumps to.
 */
export function xaAirRtM4bPadPairP(a: unknown, b: unknown): unknown {
  return (
    pairp(a) &&
    (
      pairp(b) &&
      (
        al_equal(head(a), 15n) &&
        (al_equal(head(b), 71n) && (al_equal(nth(1n, b), 360n) && al_equal(nth(2n, b), nth(1n, a))))
      )
    )
  );
}

/** Collects, in order, every rt_sb_longjmp landing-pad label the M4b x86-64 trampoline IR xs publishes in gs:[360]. */
export function xaAirRtM4bUnwindPads(xs: unknown, acc: unknown): unknown {
  if (((xs === null) || (tail(xs) === null))) {
    return reverse(acc);
  } else if (al_truthy(xaAirRtM4bPadPairP(head(xs), head(tail(xs))))) {
    return xaAirRtM4bUnwindPads(tail(tail(xs)), cons(nth(2n, head(xs)), acc));
  } else {
    return xaAirRtM4bUnwindPads(tail(xs), acc);
  }
}

/** Returns the IR instructions after the label `(0 lbl)` in xs, or nil when xs never defines lbl. */
export function xaAirRtM4bAfterLabel(xs: unknown, lbl: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((pairp(head(xs)) && al_equal(head(head(xs)), 0n) && al_equal(nth(1n, head(xs)), lbl))) {
    return tail(xs);
  } else {
    return xaAirRtM4bAfterLabel(tail(xs), lbl);
  }
}

/**
 * True when the straight-line prefix xs of a landing pad (up to its first label, branch, call, ret or jmp-r) reloads
 * each GC-root callee-saved register rbx/r14/r15 from an rbp frame slot (`(2 reg 5 off)`) and keeps it; flags r3/r14/r15
 * record the reloads seen so far, and a later mov-rr / mov-ri / gs load into that register clears its flag.
 */
export function xaAirRtM4bPadReloadsP(xs: unknown, r3: unknown, r14: unknown, r15: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : -1n);
    const stop = (
      al_equal(op, 0n) ||
      (
        al_equal(op, 5n) ||
        (al_equal(op, 7n) || (al_equal(op, 9n) || (al_equal(op, 21n) || al_equal(op, 60n))))
      )
    );
    const ld = (al_equal(op, 2n) && al_equal(nth(2n, ins), 5n));
    const wr = (al_equal(op, 1n) || (al_equal(op, 4n) || al_equal(op, 70n)));
    const dst = ((al_truthy(ld) || al_truthy(wr)) ? nth(1n, ins) : -1n);
    if (al_truthy(stop)) {
      return (al_truthy(r3) ? (al_truthy(r14) ? r15 : null) : null);
    } else {
      return xaAirRtM4bPadReloadsP(tail(xs), (al_equal(dst, 3n) ? ld : r3), (al_equal(dst, 14n) ? ld : r14), (al_equal(dst, 15n) ? ld : r15));
    }
  }
}

/**
 * Returns the landing pads in lbls whose straight-line prefix in the trampoline IR ir reaches a call (or any branch)
 * before reloading rbx/r14/r15 from the counted frame. rt_sb_longjmp restores the entry-time TC+376..392 copies,
 * which no GC updates, and rt_gc_entry pushes those registers as roots.
 */
export function xaAirRtM4bStalePads(ir: unknown, lbls: unknown, acc: unknown): unknown {
  if ((lbls === null)) {
    return reverse(acc);
  } else {
    return xaAirRtM4bStalePads(ir, tail(lbls), (
      al_truthy(xaAirRtM4bPadReloadsP(xaAirRtM4bAfterLabel(ir, head(lbls)), null, null, null))
        ? acc
        : cons(head(lbls), acc)
    ));
  }
}

/** True when the string s is an element of the list xs. */
export function xaAirRtM4bStrInP(s: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), s)) {
    return true;
  } else {
    return xaAirRtM4bStrInP(s, tail(xs));
  }
}

/**
 * Verifies the full M4b merged runtime on x86-64 and aarch64, label-map parity, pre-shaken vs post-shaken soundness,
 * that every x86-64 rt_sb_longjmp landing pad reloads its GC-updated rbx/r14/r15 before any call, that the JIT
 * symbol list exports no raw-memory, --lib or PAL symbol, and that the BMI2 probe matches its ALIEN_NO_BMI2 key.
 */
export function xaAirRtM4bSelftest(): unknown {
  const mX64 = xaAirRtFullMod("x86-64");
  const mA64 = xaAirRtFullMod("aarch64");
  const vx64 = xaAirVerifyModOpts(mX64, true);
  const va64 = xaAirVerifyModOpts(mA64, true);
  const e0 = (
    al_truthy(head(vx64))
      ? null
      : cons(("x64 full verify failed: " + al_str(nth(1n, vx64))), null)
  );
  const e1 = (al_truthy(head(va64)) ? e0 : cons(("a64 full verify failed: " + al_str(nth(1n, va64))), e0));
  const lmap = xaAirRtFullFnLblMap();
  const loweredLmap = xaAirRtAddTrampLbls(xaAirRtBuildFnLblLoop(xaAirModFuncs(mX64), new Map()));
  const e2 = (
    (al_equal(lmap, loweredLmap) &&
      al_equal(tail(xaSbGet("rt_b_sha256", lmap)), ["rt_b_sha256", null, 1n]) &&
      al_equal(tail(xaSbGet("rt_b_hmac_sha256", lmap)), ["rt_b_hmac_sha256", null, 2n]) &&
      al_equal(tail(xaSbGet("rt_b_funcall", lmap)), ["rt_b_funcall", null, -1n]) &&
      al_equal(tail(xaSbGet("rt_b_apply", lmap)), ["rt_b_apply", null, -1n]) &&
      al_equal(tail(xaSbGet("rt_b_xa_jit_sandbox", lmap)), ["rt_b_xa_jit_sandbox", null, -1n]) &&
      al_equal(tail(xaSbGet("rt_clone_thread", lmap)), ["rt_clone_thread", null, 4n]) &&
      al_equal(tail(xaSbGet("rt_jit_invoke_tramp", lmap)), ["rt_jit_invoke_tramp", null, 7n]) &&
      al_equal(tail(xaSbGet("rt_call_clo_vec", lmap)), ["rt_call_clo_vec", null, 2n]) &&
      al_equal(tail(xaSbGet("rt_lib_run_init_on_tc", lmap)), ["rt_lib_run_init_on_tc", null, 1n]) &&
      al_equal(tail(xaSbGet("xa_init_program", lmap)), ["xa_init_program", null, 0n]) &&
      al_equal(tail(xaSbGet("rt_aead_hw_probe", lmap)), ["rt_aead_hw_probe", null, 1n]) &&
      al_equal(tail(xaSbGet("rt_aead_aes128_ecb_hw", lmap)), ["rt_aead_aes128_ecb_hw", null, 1n]) &&
      al_equal(tail(xaSbGet("rt_aead_aes128_gcm_hw", lmap)), ["rt_aead_aes128_gcm_hw", null, 1n]) &&
      al_equal(tail(xaSbGet("rt_aead_aes256_gcm_hw", lmap)), ["rt_aead_aes256_gcm_hw", null, 1n]) &&
      al_equal(tail(xaSbGet("rt_aead_chacha20_avx2", lmap)), ["rt_aead_chacha20_avx2", null, 1n]))
      ? e1
      : cons("full fn-lbl-map check failed", e1)
  );
  const shkX64 = xaAirRtShakeMod(null, mX64, null);
  const shkPrX64 = xaAirRtShakenModAndLblMapOpts("x86-64", null, null, true);
  const shknX64 = head(shkPrX64);
  const shkA64 = xaAirRtShakeMod(null, mA64, null);
  const shknA64 = head(xaAirRtShakenModAndLblMapOpts("aarch64", null, null, true));
  const vshkX64 = xaAirVerifyModOpts(shknX64, true);
  const vshkA64 = xaAirVerifyModOpts(shknA64, true);
  const e3 = (
    (al_truthy(head(vshkX64)) &&
      al_truthy(head(vshkA64)) &&
      al_equal(tail(shkPrX64), lmap) &&
      al_truthy(xaAirRtFnSubsetP(xaAirModFuncs(shkX64), xaAirRtFnNamesMap(xaAirModFuncs(shknX64), new Map()))) &&
      al_truthy(xaAirRtFnSubsetP(xaAirModFuncs(shkA64), xaAirRtFnNamesMap(xaAirModFuncs(shknA64), new Map()))))
      ? e2
      : cons("shaken-mod parity/verify failed", e2)
  );
  const trampIr = xaAirM4bTrampolineIr();
  const pads = xaAirRtM4bUnwindPads(trampIr, null);
  const stale = xaAirRtM4bStalePads(trampIr, pads, null);
  const e4 = ((!(al_truthy(xaAirRtM4bStrInP("rt_sb_catch", pads)) &&
    al_truthy(xaAirRtM4bStrInP("rt_try_catch", pads)))) ? cons(("m4b unwind landing pads not found: " + al_str(pads)), e3) : ((stale === null) ? e3 : cons(("m4b unwind landing pads use stale TC+376..392 rbx/r14/r15: " + al_str(stale)), e3)));
  const leaks = xaAirRtJitRawLeaks(xaAirRtJitSymsFrom(lmap), null);
  const e5a = (
    (leaks === null)
      ? e4
      : cons(("rt_jit_symtab exports raw-memory/--lib/PAL symbols: " + al_str(leaks)), e4)
  );
  const probe = [
    "rt_b_sys_fd_pread_ptr",
    "rt_clo_sys_fd_writev_ptr",
    "rt_clo_pal_mmap",
    "rt_fbip_lib_init",
    "rt_w1x_ffi_peek",
    "rt_b_sys_fd_read",
    "rt_w1s_mmap_anon",
    "rt_calibrate_ptr"
  ];
  const plk = xaAirRtJitRawLeaks(probe, null);
  const e5 = (
    al_equal(plk, [
      "rt_b_sys_fd_pread_ptr",
      "rt_clo_sys_fd_writev_ptr",
      "rt_clo_pal_mmap",
      "rt_fbip_lib_init",
      "rt_w1x_ffi_peek"
    ])
      ? e5a
      : cons(("xa-air-rt-jit-raw-leaks misses Phase 23 raw-symbol shapes: " + al_str(plk)), e5a)
  );
  const bkey = xaRtBmi2ProbeKey(xaRtFfiBmi2X64Ir(), 0n, null, 0n);
  const e6 = (
    al_equal(bkey, "ALIEN_NO_BMI2=")
      ? e5
      : cons(("rt_ffi_bmi2_probe env key is not ALIEN_NO_BMI2=: " + al_str(bkey)), e5)
  );
  if ((e6 === null)) {
    return [true, "xa-air-rt-m4b-selftest", xaListLen(xaAirModFuncs(mX64))];
  } else {
    return [null, "xa-air-rt-m4b-selftest", reverse(e6)];
  }
}

/** JIT-exported names (in order) that `xa-air-rt-jit-raw-leak-p` flags; nil when `rt_jit_symtab` is clean. */
export function xaAirRtJitRawLeaks(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const s = head(xs);
    return xaAirRtJitRawLeaks(tail(xs), (al_truthy(xaAirRtJitRawLeakP(s)) ? cons(s, acc) : acc));
  }
}

/**
 * Whether JIT-exported name `s` reaches raw-memory, --lib or PAL code: a skip-listed name, any name containing the
 * `_ffi_`, `_pal_` or `_lib_` marker (escaped namespaces such as `rt_fbip_ffi_*` or `rt_clo_pal_*` carry them too), or
 * any raw-pointer FD routine or closure `rt_{b,clo}_sys_fd_*_ptr` (the Phase 23 opus_r16 jit_symtab scan's pattern).
 */
export function xaAirRtJitRawLeakP(s: unknown): unknown {
  return al_or(
    xaAirRtJitSkipKeyP(s),
    () => (
      stringp(s) &&
      (
        al_bool((stringFind(s, "_ffi_", 0n) >= 0n)) ||
        (
          al_bool((stringFind(s, "_pal_", 0n) >= 0n)) ||
          (
            al_bool((stringFind(s, "_lib_", 0n) >= 0n)) ||
            (
              (
                al_bool((stringFind(s, "rt_b_sys_fd_", 0n) === 0n)) ||
                al_bool((stringFind(s, "rt_clo_sys_fd_", 0n) === 0n))
              ) &&
              (
                al_bool((al_len(s) >= 4n)) &&
                al_equal(al_sub(s, al_wrap((al_len(s) - 4n)), al_len(s)), "_ptr")
              )
            )
          )
        )
      )
    )
  );
}

/** Asserts that every GC/allocator routine carries noguard and never declares a GC-traced val SSA slot. */
export function xaAirRtCheckGcNogcSlots(fns: unknown, names: unknown, errs: unknown): unknown {
  if ((names === null)) {
    return errs;
  } else {
    const nm = head(names);
    const fn = xaAirRtFindFn(fns, nm);
    if ((fn === null)) {
      return xaAirRtCheckGcNogcSlots(fns, tail(names), cons(("missing GC fn: " + nm), errs));
    } else {
      const hasVal = xaAirRtValtblHasValP(xaAirFnValord(fn), xaAirFnValtbl(fn));
      const hasNg = xaAirVHasAttrP(xaAirFnAttrs(fn), "noguard");
      const e1 = (al_truthy(hasVal) ? cons(("GC fn uses val type (N>0): " + nm), errs) : errs);
      const e2 = (al_truthy(hasNg) ? e1 : cons(("GC fn missing noguard: " + nm), e1));
      return xaAirRtCheckGcNogcSlots(fns, tail(names), e2);
    }
  }
}

/** Finds a lowered AIR function by exact string name in a module's function list. */
export function xaAirRtFindFn(fns: unknown, nm: unknown): unknown {
  if ((fns === null)) {
    return null;
  } else if (al_equal(xaAirFnName(head(fns)), nm)) {
    return head(fns);
  } else {
    return xaAirRtFindFn(tail(fns), nm);
  }
}

/** Checks whether a lowered function's SSA value table contains any GC-traced "val"-typed slot. */
export function xaAirRtValtblHasValP(vord: unknown, valtbl: unknown): unknown {
  if ((vord === null)) {
    return null;
  } else {
    const e = xaSbGet(head(vord), valtbl);
    const ty = ((e === null) ? null : nth(1n, tail(e)));
    if ((stringp(ty) && al_equal(ty, "val"))) {
      return true;
    } else {
      return xaAirRtValtblHasValP(tail(vord), valtbl);
    }
  }
}

/** Checks whether any instruction in a block issues a direct call to a named target routine. */
export function xaAirRtInstsCallP(insts: unknown, i: unknown, n: unknown, target: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = xaAirInstOp(ins);
    const args = xaAirInstArgs(ins);
    if ((al_equal(op, "call") && pairp(args) && al_equal(head(args), [sym("imm-sym"), target]))) {
      return true;
    } else {
      return xaAirRtInstsCallP(insts, al_wrap((i + 1n)), n, target);
    }
  }
}

/** Checks whether any block in a function calls or tailcalls a named target routine. */
export function xaAirRtBlksCallP(blocks: unknown, b: unknown, nb: unknown, target: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = xaAirVBlkAt(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const targs = ((tm === null) ? null : xaAirTermArgs(tm));
    if ((al_truthy(xaAirRtInstsCallP(insts, 0n, xaAirVNinsts(insts), target)) ||
      ((!(tm === null)) &&
        al_equal(xaAirTermOp(tm), "tailcall") &&
        pairp(targs) &&
        al_equal(head(targs), [sym("imm-sym"), target])))) {
      return true;
    } else {
      return xaAirRtBlksCallP(blocks, al_wrap((b + 1n)), nb, target);
    }
  }
}

/** Reports whether a lowered AIR function directly calls or tailcalls a given target symbol. */
export function xaAirRtFnCallsP(fn: unknown, target: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  return xaAirRtBlksCallP(blocks, 0n, xaAirVNblks(blocks), target);
}

/** Returns the first non-void return operand found across a function's basic blocks. */
export function xaAirRtBlksRetOp(blocks: unknown, b: unknown, nb: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = xaAirVBlkAt(blocks, b);
    const tm = xaAirBlkTerm(blk);
    const targs = ((tm === null) ? null : xaAirTermArgs(tm));
    if (((!(tm === null)) && al_equal(xaAirTermOp(tm), "ret") && pairp(targs))) {
      return head(targs);
    } else {
      return xaAirRtBlksRetOp(blocks, al_wrap((b + 1n)), nb);
    }
  }
}

/** Extracts the return operand of a single-return test function for selftest assertions. */
export function xaAirRtFnRetOp(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  return xaAirRtBlksRetOp(blocks, 0n, xaAirVNblks(blocks));
}

/**
 * Selftest probe: lowers a one-routine module returning (arch-id) for the named target descriptor and reports
 * whether it folded to the constant want (1 for AArch64 targets, 0 for x86-64).
 */
export function xaAirRtSelftestArchTdP(tname: unknown, want: unknown): unknown {
  const m = xaAirRtLowerModGroups(
    "m4b_arch_td",
    xaTgtLookup(tname),
    null,
    [[[sym("routine"), "f_arch_td", null, sym("->"), [sym("i64")], [sym("ret"), [sym("arch-id")]]]]]
  );
  const f = xaAirRtFindFn(xaAirModFuncs(m), "f_arch_td");
  return (al_bool((!(f === null))) && al_equal(xaAirRtFnRetOp(f), [sym("imm-i"), want]));
}

/**
 * Selftest group: verifies both core modules, their x86-64 print/parse roundtrip, the noguard GC slot
 * invariant and the function-label map entries; returns the reversed error list.
 */
// local
function xaAirRtSelftestCoreChecks(mX64: unknown, mA64: unknown): unknown {
  const vx64 = xaAirVerifyModOpts(mX64, true);
  const va64 = xaAirVerifyModOpts(mA64, true);
  const e0 = (al_truthy(head(vx64)) ? null : cons(("x64 verify failed: " + al_str(nth(1n, vx64))), null));
  const e1 = (al_truthy(head(va64)) ? e0 : cons(("a64 verify failed: " + al_str(nth(1n, va64))), e0));
  const px64 = xaAirParseStr(xaAirPrintMod(mX64));
  const e2 = (al_truthy(head(px64)) ? e1 : cons(("x64 print/parse failed: " + al_str(tail(px64))), e1));
  const e3 = xaAirRtCheckGcNogcSlots(xaAirModFuncs(mX64), [
    "rt_alloc",
    "rt_alloc_slow",
    "rt_gc_copy",
    "rt_gc_scan_range",
    "rt_gc_scan_obj",
    "rt_gc_sweep_syms",
    "rt_gc_run",
    "rt_gc_grow_for"
  ], e2);
  const lmap = xaAirRtCoreFnLblMap();
  const e4 = (
    (al_equal(tail(xaSbGet("rt_b_cons", lmap)), ["rt_b_cons", null, 2n]) &&
      al_equal(tail(xaSbGet("rt_b_vec", lmap)), ["rt_b_vec", null, -1n]) &&
      al_equal(tail(xaSbGet("rt_b_not", lmap)), ["rt_b_not", null, 1n]) &&
      al_equal(tail(xaSbGet("rt_intern_buf", lmap)), ["rt_intern_buf", null, 2n]) &&
      al_equal(tail(xaSbGet("rt_err_type", lmap)), ["rt_err_type", null, 0n]))
      ? e3
      : cons("fn-lbl-map check failed", e3)
  );
  return e4;
}

/** Selftest group: lowers target-specific impl with break, continue and shadowing for AArch64 and verifies it. */
// local
function xaAirRtSelftestImplCheck(e4: unknown): unknown {
  const tmod = xaAirRtLowerMod(
    "t_impl",
    [
      [
        sym("routine"),
        "f_impl",
        [[sym("n"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
          sym("let"),
          [[sym("sum"), sym("i64"), 0n], [sym("i"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("n")],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
            [sym("let"), [[sym("i"), sym("i64"), 99n]], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]],
            [sym("if"), [sym("=="), sym("i"), 2n], [sym("continue")]],
            [sym("if"), [sym(">"), sym("i"), 5n], [sym("break")]],
            [
              sym("impl"),
              [sym("x86-64"), [sym("set!"), sym("sum"), [sym("+"), sym("sum"), sym("i")]]],
              [sym("aarch64"), [sym("set!"), sym("sum"), [sym("+"), sym("sum"), [sym("*"), sym("i"), 2n]]]],
              [sym("portable"), [sym("set!"), sym("sum"), [sym("+"), sym("sum"), sym("i")]]]
            ]
          ],
          [sym("ret"), sym("sum")]
        ]
      ]
    ],
    "aarch64"
  );
  const vt = xaAirVerifyModOpts(tmod, true);
  const e5 = (al_truthy(head(vt)) ? e4 : cons(("t_impl verify failed: " + al_str(nth(1n, vt))), e4));
  return e5;
}

/** Selftest group: the rt_gc_grow_for gc_entry and equal-branch set! regressions. */
// local
function xaAirRtSelftestGrowEqset(mX64: unknown, mA64: unknown, e5: unknown): unknown {
  const growX64 = xaAirRtFindFn(xaAirModFuncs(mX64), "rt_gc_grow_for");
  const growA64 = xaAirRtFindFn(xaAirModFuncs(mA64), "rt_gc_grow_for");
  const e6 = (
    ((!(growX64 === null)) &&
      (!(growA64 === null)) &&
      al_truthy(xaAirRtFnCallsP(growX64, "rt_gc_entry")) &&
      (!(al_truthy(xaAirRtFnCallsP(growX64, "rt_gc_run")))) &&
      al_truthy(xaAirRtFnCallsP(growA64, "rt_gc_entry")) &&
      (!(al_truthy(xaAirRtFnCallsP(growA64, "rt_gc_run")))))
      ? e5
      : cons("rt_gc_grow_for gc_entry check failed", e5)
  );
  const eqsetMod = xaAirRtLowerMod(
    "t_eq_set",
    [
      [
        sym("routine"),
        "f_eq_set",
        [[sym("c"), sym("i64")], [sym("y"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [
          sym("let"),
          [[sym("x"), sym("i64"), 10n]],
          [
            sym("if"),
            [sym("!="), sym("c"), 0n],
            [sym("set!"), sym("x"), sym("y")],
            [sym("set!"), sym("x"), sym("y")]
          ],
          [sym("ret"), sym("x")]
        ]
      ]
    ],
    "x86-64"
  );
  const veq = xaAirVerifyModOpts(eqsetMod, true);
  const eqsetFn = xaAirRtFindFn(xaAirModFuncs(eqsetMod), "f_eq_set");
  const e7 = (
    (al_truthy(head(veq)) &&
      (!(eqsetFn === null)) &&
      al_equal(xaAirRtFnRetOp(eqsetFn), [sym("var"), "y"]))
      ? e6
      : cons("t_eq_set check failed", e6)
  );
  return e7;
}

/**
 * Selftest fixture: the M4b Alien-S v2 frontend data form and routines (memory, float, bit, atomic and
 * closure ops) lowered for both targets by xa-air-rt-selftest-m4b-checks.
 */
// local
function xaAirRtSelftestM4bForms(): unknown {
  return [
    [sym("data"), "d_m4b", "string", "m4b"],
    [sym("routine"), "f_arch", null, sym("->"), [sym("i64")], [sym("ret"), 999n]],
    [
      sym("routine"),
      "f_mem_jit",
      null,
      sym("->"),
      [sym("i64")],
      [
        sym("let"),
        [[sym("p"), sym("ptr"), [sym("alloca"), 64n]]],
        [sym("icache-flush"), [sym("ptr->i64"), sym("p")], 64n],
        [sym("ret"), [sym("ptr->i64"), sym("p")]]
      ]
    ],
    [
      sym("routine"),
      "f_float",
      [[sym("x"), sym("i64")], [sym("a"), sym("f64")], [sym("b"), sym("f64")]],
      sym("->"),
      [sym("i64")],
      [
        sym("let*"),
        [
          [
            sym("c"),
            sym("f64"),
            [
              sym("fadd"),
              [sym("fsub"), [sym("fmul"), sym("a"), sym("b")], [sym("fdiv"), sym("a"), [sym("f"), 2.0]]],
              [sym("fsqrt"), [sym("f"), 9.0]]
            ]
          ],
          [sym("cf"), sym("f64"), [sym("fma"), sym("a"), sym("b"), sym("c")]],
          [sym("d"), sym("f64"), [sym("fadd"), sym("cf"), [sym("i64->f64"), sym("x")]]],
          [sym("f32a"), sym("f32"), [sym("f64->f32"), sym("a")]],
          [sym("f32b"), sym("f32"), [sym("f64->f32"), sym("b")]],
          [
            sym("f32c"),
            sym("f32"),
            [
              sym("f32-fma"),
              sym("f32a"),
              sym("f32b"),
              [
                sym("f32-add"),
                [sym("f32-sub"), sym("f32a"), sym("f32b")],
                [sym("f32-mul"), sym("f32a"), [sym("f32-div"), sym("f32b"), [sym("f64->f32"), [sym("f"), 2.0]]]]
              ]
            ]
          ],
          [sym("d2"), sym("f64"), [sym("fadd"), sym("d"), [sym("f32->f64"), sym("f32c")]]],
          [
            sym("ok"),
            sym("b1"),
            [
              sym("and"),
              [sym("f=="), sym("d2"), sym("d2")],
              [sym("f!="), sym("d2"), [sym("f"), 0.0]],
              [sym("f<"), [sym("f"), 1.0], [sym("f"), 2.0]],
              [sym("f<="), [sym("f"), 1.0], [sym("f"), 1.0]],
              [sym("f>"), [sym("f"), 2.0], [sym("f"), 1.0]],
              [sym("f>="), [sym("f"), 2.0], [sym("f"), 2.0]],
              [sym("f-ord"), sym("d2"), sym("d2")]
            ]
          ],
          [sym("b64"), sym("i64"), [sym("f64->bits"), [sym("bits->f64"), [sym("f64->bits"), sym("d2")]]]],
          [sym("b32"), sym("i32"), [sym("f32->bits"), [sym("bits->f32"), [sym("f32->bits"), sym("f32c")]]]]
        ],
        [
          sym("ret"),
          [
            sym("+"),
            [sym("f64->i64"), sym("d2")],
            sym("b64"),
            [sym("zext"), sym("i64"), sym("b32")],
            [sym("if"), sym("ok"), 1n, 0n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "f_bits",
      [[sym("x"), sym("i64")], [sym("y"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [
        sym("let*"),
        [
          [sym("p"), sym("i64"), [sym("popcnt"), sym("x")]],
          [sym("l"), sym("i64"), [sym("clz"), sym("x")]],
          [sym("tz"), sym("i64"), [sym("ctz"), sym("x")]],
          [sym("sw"), sym("i32"), [sym("bswap32"), [sym("trunc"), sym("i32"), sym("x")]]],
          [sym("r1"), sym("i64"), [sym("rotr32"), sym("x"), 7n]],
          [sym("r2"), sym("i32"), [sym("rotr32"), sym("sw"), 5n]],
          [sym("mh"), sym("i64"), [sym("mulh"), sym("x"), sym("y")]],
          [sym("umh"), sym("i64"), [sym("umulh"), sym("x"), sym("y")]],
          [sym("cy"), sym("i64"), [sym("cycles")]]
        ],
        [
          sym("ret"),
          [
            sym("+"),
            sym("p"),
            sym("l"),
            sym("tz"),
            [sym("zext"), sym("i64"), sym("sw")],
            sym("r1"),
            [sym("zext"), sym("i64"), sym("r2")],
            sym("mh"),
            sym("umh"),
            sym("cy")
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "f_atomics",
      [[sym("x"), sym("i64")], [sym("y"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [
        sym("let"),
        [
          [sym("p"), sym("ptr"), [sym("alloca"), 64n]],
          [sym("acc"), sym("i64"), 0n],
          [sym("i"), sym("i64"), 0n]
        ],
        [sym("store-rel"), sym("i64"), sym("p"), 0n, 10n],
        [
          sym("let"),
          [
            [sym("la"), sym("i64"), [sym("load-acq"), sym("i64"), sym("p"), 0n]],
            [sym("lv"), sym("i64"), [sym("load-vol"), sym("i64"), sym("p"), 0n]],
            [sym("xa"), sym("i64"), [sym("xadd"), sym("i64"), sym("p"), 0n, 5n]],
            [sym("xx"), sym("i64"), [sym("xchg"), sym("i64"), sym("p"), 0n, 20n]]
          ],
          [sym("fence")],
          [sym("spin-hint")],
          [
            sym("while"),
            [sym("<"), sym("i"), 2n],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
            [
              sym("let-mv"),
              [[sym("s"), sym("i64")], [sym("ov1"), sym("b1")]],
              [sym("add-ovf"), sym("x"), sym("y")],
              [
                sym("let-mv"),
                [[sym("d"), sym("i64")], [sym("ov2"), sym("b1")]],
                [sym("sub-ovf"), sym("s"), sym("y")],
                [
                  sym("let-mv"),
                  [[sym("m"), sym("i64")], [sym("ov3"), sym("b1")]],
                  [sym("mul-ovf"), sym("d"), sym("y")],
                  [
                    sym("let-mv"),
                    [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                    [sym("cas"), sym("i64"), sym("p"), 0n, 20n, 30n],
                    [
                      sym("set!"),
                      sym("acc"),
                      [
                        sym("+"),
                        sym("acc"),
                        sym("m"),
                        sym("old"),
                        [sym("if"), [sym("and"), sym("ov1"), sym("ov2"), sym("ov3"), sym("ok")], 1n, 0n]
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("ret"), [sym("+"), sym("acc"), sym("la"), sym("lv"), sym("xa"), sym("xx")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "f_clo",
      [[sym("c"), sym("val")], [sym("a"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("self"), sym("val"), [sym("clo-self")]],
          [sym("r"), sym("val"), [sym("call-clo"), sym("c"), sym("self"), sym("a")]]
        ],
        [sym("tailcall-clo"), sym("c"), sym("r")]
      ]
    ]
  ];
}

/**
 * Selftest group: lowers the M4b fixture merged with an override group on both targets and checks
 * verification, routine merging and (arch-id) folding.
 */
// local
function xaAirRtSelftestM4bChecks(e7: unknown): unknown {
  const m4bFormsA = xaAirRtSelftestM4bForms();
  const m4bData = [head(m4bFormsA)];
  const m4bR1 = tail(m4bFormsA);
  const m4bR2 = [
    [sym("routine"), "f_arch", null, sym("->"), [sym("i64")], [sym("ret"), [sym("arch-id")]]],
    [sym("routine"), "f_merged_new", null, sym("->"), [sym("i64")], [sym("ret"), 77n]]
  ];
  const m4bX64 = xaAirRtLowerModGroups("m4b_test", "x86-64", m4bData, [m4bR1, m4bR2]);
  const m4bA64 = xaAirRtLowerModGroups("m4b_test", "aarch64", m4bData, [m4bR1, m4bR2]);
  const vm4bX64 = xaAirVerifyModOpts(m4bX64, true);
  const vm4bA64 = xaAirVerifyModOpts(m4bA64, true);
  const e8 = (
    al_truthy(head(vm4bX64))
      ? e7
      : cons(("m4b x64 verify failed: " + al_str(nth(1n, vm4bX64))), e7)
  );
  const e9 = (
    al_truthy(head(vm4bA64))
      ? e8
      : cons(("m4b a64 verify failed: " + al_str(nth(1n, vm4bA64))), e8)
  );
  const archX64 = xaAirRtFindFn(xaAirModFuncs(m4bX64), "f_arch");
  const archA64 = xaAirRtFindFn(xaAirModFuncs(m4bA64), "f_arch");
  const newX64 = xaAirRtFindFn(xaAirModFuncs(m4bX64), "f_merged_new");
  const e10 = (
    (al_equal(xaListLen(xaAirModFuncs(m4bX64)), 7n) &&
      (!(archX64 === null)) &&
      (!(archA64 === null)) &&
      (!(newX64 === null)) &&
      al_equal(xaAirRtFnRetOp(archX64), [sym("imm-i"), 0n]) &&
      al_equal(xaAirRtFnRetOp(archA64), [sym("imm-i"), 1n]) &&
      al_equal(xaAirRtFnRetOp(newX64), [sym("imm-i"), 77n]))
      ? e9
      : cons("m4b merge/arch-id check failed", e9)
  );
  return e10;
}

/** Selftest group: the non-b1 select regression, indexed routine-merge order and target-descriptor (arch-id). */
// local
function xaAirRtSelftestMiscChecks(e10: unknown): unknown {
  const badSelMod = xaAirRtLowerMod(
    "t_bad_sel",
    [
      [
        sym("routine"),
        "f_bad_sel",
        [[sym("x"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("ret"), [sym("select"), sym("x"), 1n, 0n]]
      ]
    ],
    "x86-64"
  );
  const vbadSel = xaAirVerifyModOpts(badSelMod, true);
  const e11 = (
    (head(vbadSel) === null)
      ? e10
      : cons("non-b1 (select x 1 0) unexpectedly passed verification", e10)
  );
  const merged = xaAirRtMergeRoutineGroups(
    [
      null,
      [[sym("routine"), "b", 1n], [sym("routine"), sym("a"), 2n], "b", null, [sym("routine"), "b", 3n]],
      [
        [sym("routine"), "c", 4n],
        [sym("routine"), sym("b"), 5n],
        [sym("extra"), sym("form")],
        [sym("routine"), "c", 6n]
      ]
    ],
    null
  );
  const e12 = (
    al_equal(merged, [
      [sym("routine"), sym("b"), 5n],
      [sym("routine"), sym("a"), 2n],
      "b",
      null,
      [sym("routine"), "c", 6n],
      [sym("extra"), sym("form")]
    ])
      ? e11
      : cons("indexed runtime merge changed declaration order or override semantics", e11)
  );
  const e13 = (
    (al_truthy(xaAirRtSelftestArchTdP("aarch64-apple-darwin", 1n)) &&
      al_truthy(xaAirRtSelftestArchTdP("aarch64-apple-ios", 1n)) &&
      al_truthy(xaAirRtSelftestArchTdP("aarch64-linux-android", 1n)) &&
      al_truthy(xaAirRtSelftestArchTdP("aarch64-linux", 1n)) &&
      al_truthy(xaAirRtSelftestArchTdP("x86-64-linux-android", 0n)) &&
      al_truthy(xaAirRtSelftestArchTdP("x86-64-linux", 0n)))
      ? e12
      : cons("(arch-id) ignored the ISA of a target descriptor", e12)
  );
  return e13;
}

/** Self-test suite verifying M4a core and M4b Alien-S v2 lowering, print/parse roundtrip, noguard GC invariants, and regressions. */
export function xaAirRtSelftest(): unknown {
  const mX64 = xaAirRtCoreMod("x86-64");
  const mA64 = xaAirRtCoreMod("aarch64");
  const e13 = (() => {
    const __th_1 = xaAirRtSelftestCoreChecks(mX64, mA64);
    const __th_2 = xaAirRtSelftestImplCheck(__th_1);
    const __th_3 = xaAirRtSelftestGrowEqset(mX64, mA64, __th_2);
    const __th_4 = xaAirRtSelftestM4bChecks(__th_3);
    return xaAirRtSelftestMiscChecks(__th_4);
  })();
  if ((e13 === null)) {
    return [true, "xa-air-rt-selftest", xaListLen(xaAirModFuncs(mX64))];
  } else {
    return [null, "xa-air-rt-selftest", reverse(e13)];
  }
}

/** Index each named routine once: keep its first position and last definition, and retain unnamed forms in place. */
export function xaAirRtIndexRoutineGroups(groups: unknown, forms: unknown, byName: unknown, order: unknown): unknown {
  if ((!(forms === null))) {
    const f = head(forms);
    const nm = xaAirRtRoutineName(f);
    if (stringp(nm)) {
      const order1 = (byName.has(nm) ? order : cons(nm, order));
      return xaAirRtIndexRoutineGroups(groups, tail(forms), mapPut(byName, nm, f), order1);
    } else {
      return xaAirRtIndexRoutineGroups(groups, tail(forms), byName, cons(cons(null, f), order));
    }
  } else if ((groups === null)) {
    return cons(byName, order);
  } else {
    return xaAirRtIndexRoutineGroups(tail(groups), head(groups), byName, order);
  }
}

/** Resolve names in declaration order without rescanning earlier waves; boxed unnamed forms bypass lookup. */
export function xaAirRtEmitRoutineGroups(order: unknown, byName: unknown, acc: unknown): unknown {
  if ((order === null)) {
    return acc;
  } else {
    const item = head(order);
    const form = (stringp(item) ? (byName.get(item) ?? null) : tail(item));
    return xaAirRtEmitRoutineGroups(tail(order), byName, cons(form, acc));
  }
}

/** Merge raw runtime waves from an empty base in one index pass and one emission pass. */
export function xaAirRtMergeRoutineGroupsIndexed(groups: unknown): unknown {
  const indexed = xaAirRtIndexRoutineGroups(groups, null, new Map(), null);
  return xaAirRtEmitRoutineGroups(tail(indexed), head(indexed), null);
}

/** Pre-shake raw merged runtime routines for backends that need all portable data records. */
export function xaAirRtShakenRawFromRefs(target: unknown, uRefs: unknown, extraRoots: unknown): unknown {
  return xaAirRtShakenRawFromRefsOpts(target, uRefs, extraRoots, null, null);
}

/** Compute raw runtime reachability, also recording references to non-routine labels for static-data liveness. */
export function xaAirRtRawWorklistIndexed(wl: unknown, visited: unknown, aliasM: unknown, bodyM: unknown, target: unknown, bcloTbl: unknown, index: unknown): unknown {
  if ((wl === null)) {
    return visited;
  } else {
    const sym_2 = head(wl);
    const rest = tail(wl);
    const canon = (stringp(sym_2) ? xaSbGetVal(sym_2, aliasM) : null);
    const key = ((canon === null) ? sym_2 : canon);
    if (((!stringp(key)) || al_truthy(xaSbHasP(key, visited)))) {
      return xaAirRtRawWorklistIndexed(rest, visited, aliasM, bodyM, target, bcloTbl, index);
    } else {
      const visited1 = xaSbPut(key, true, visited);
      const deps = ((canon === null) ? null : xaAirM4bTmplDeps(index, canon, rest));
      const next = ((canon === null) ? (() => {
        const clo = (
          ((al_len(key) >= 7n) && al_equal(al_sub(key, 0n, 7n), "rt_clo_"))
            ? xaSbGetVal(key, bcloTbl)
            : null
        );
        if ((clo === null)) {
          return xaAirRtTrampDeps(key, rest);
        } else {
          return cons(head(clo), rest);
        }
      })() : (al_truthy(deps) ? tail(deps) : xaAirRtRawScanBody(xaSbGetVal(canon, bodyM), target, bcloTbl, rest)));
      return xaAirRtRawWorklistIndexed(next, visited1, aliasM, bodyM, target, bcloTbl, index);
    }
  }
}

/** Filter portable data by label; only data referenced by a kept routine needs eager interning in a static ELF. */
export function xaAirRtRawLiveData(data: unknown, visited: unknown, acc: unknown): unknown {
  if ((data === null)) {
    return reverse(acc);
  } else {
    const item = head(data);
    return xaAirRtRawLiveData(tail(data), visited, (al_truthy(xaSbHasP(head(item), visited)) ? cons(item, acc) : acc));
  }
}

/**
 * Parse only the portable data a static ELF interns eagerly, straight from the flattened data forms: PAL-only labels
 * (pal-m) and labels the reachability walk never recorded are dropped before parsing, keeping the merged order.
 * Keep live data forms in `visited` while skipping unconditionally dropped PAL labels (`pal-m`) and
 * gating `rt_d_ffi_*` diagnostic strings on `rt_ffi_trap_msg` reachability (matching `xa-air-rt-drop-pal-data`).
 */
export function xaAirRtLiveDataForms(forms: unknown, palM: unknown, visited: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    const lbl = ((pairp(f) && pairp(tail(f))) ? head(tail(f)) : null);
    if ((stringp(lbl) &&
      (al_truthy(xaSbHasP(lbl, palM)) ||
        (!(al_truthy(xaSbHasP(lbl, visited)))) ||
        (al_truthy(xaAirRtPalFfiStrP(lbl)) && (!(al_truthy(xaSbHasP("rt_ffi_trap_msg", visited)))))))) {
      return xaAirRtLiveDataForms(tail(forms), palM, visited, acc);
    } else {
      const dr = xaAirParseData(f);
      if (al_truthy(xaAirErrP(dr))) {
        throw new Error(tail(dr));
      } else if ((al_truthy(xaSbHasP(head(tail(dr)), visited)) &&
        ((!al_truthy(xaAirRtPalFfiStrP(head(tail(dr))))) ||
          al_truthy(xaSbHasP("rt_ffi_trap_msg", visited))))) {
        return xaAirRtLiveDataForms(tail(forms), palM, visited, cons(tail(dr), acc));
      } else {
        return xaAirRtLiveDataForms(tail(forms), palM, visited, acc);
      }
    }
  }
}

/**
 * The program-independent half of `xa-air-rt-live-data-forms` (a fused wave computes it on a worker): every portable
 * data form but the PAL-only ones (pal-m), parsed, each paired with the builtin-closure labels a scan of the record
 * finds, in scan order. Returns ((label kind payload) . closures) pairs in merged order.
 */
export function xaAirRtStaticDataItems(forms: unknown, palM: unknown, tbl: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    const lbl = ((pairp(f) && pairp(tail(f))) ? head(tail(f)) : null);
    if ((stringp(lbl) && al_truthy(xaSbHasP(lbl, palM)))) {
      return xaAirRtStaticDataItems(tail(forms), palM, tbl, acc);
    } else {
      const dr = xaAirParseData(f);
      if (al_truthy(xaAirErrP(dr))) {
        throw new Error(tail(dr));
      } else {
        return xaAirRtStaticDataItems(tail(forms), palM, tbl, cons(cons(tail(dr), reverse(tail(xaAirRtScanSexpBclos([tail(dr)], tbl, new Map(), null)))), acc));
      }
    }
  }
}

/**
 * Keep the `xa-air-rt-static-data-items` records whose label the reachability walk recorded (gating `rt_d_ffi_*`
 * strings on `rt_ffi_trap_msg` reachability), in order. Returns (records . per-record-closure-lists).
 */
export function xaAirRtLiveDataItems(items: unknown, visited: unknown, acc: unknown, bacc: unknown): unknown {
  if ((items === null)) {
    return cons(reverse(acc), reverse(bacc));
  } else {
    const it = head(items);
    const lbl = head(head(it));
    if ((al_truthy(xaSbHasP(lbl, visited)) &&
      ((!al_truthy(xaAirRtPalFfiStrP(lbl))) || al_truthy(xaSbHasP("rt_ffi_trap_msg", visited))))) {
      return xaAirRtLiveDataItems(tail(items), visited, cons(head(it), acc), cons(tail(it), bacc));
    } else {
      return xaAirRtLiveDataItems(tail(items), visited, acc, bacc);
    }
  }
}

/**
 * `xa-air-rt-bclo-refs-from-fn-lists` without a module, for data records whose closures were scanned per record
 * (`data-lists`, in record order): the same first-occurrence merge without walking the payloads again.
 */
export function xaAirRtBcloRefsFromLists(fnLists: unknown, dataLists: unknown): unknown {
  const r0 = xaAirRtMergeFnBcloLists(fnLists, new Map(), null);
  const r1 = xaAirRtMergeFnBcloLists(dataLists, head(r0), tail(r0));
  return reverse(tail(r1));
}

/** Map routine names (a template-selected runtime carries names) back to their merged raw forms; forms pass through. */
export function xaAirRtNamedForms(rforms: unknown): unknown {
  if (((rforms === null) || (!stringp(head(rforms))))) {
    return rforms;
  } else {
    return xaAirRtNamesToForms(rforms, xaAirRtIndexFormsByName(xaAirRtFullMergedForms(), new Map()), null);
  }
}

/** Index the merged raw routine forms by routine name. */
export function xaAirRtIndexFormsByName(forms: unknown, m: unknown): unknown {
  if ((forms === null)) {
    return m;
  } else {
    const nm = xaAirRtRoutineName(head(forms));
    return xaAirRtIndexFormsByName(tail(forms), (stringp(nm) ? xaSbPut(nm, head(forms), m) : m));
  }
}

/** Look every name up in the form index, raising on a name that is not a runtime routine. */
export function xaAirRtNamesToForms(names: unknown, m: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    const f = xaSbGetVal(head(names), m);
    if ((f === null)) {
      throw new Error(("xa-air-rt: unknown runtime routine " + head(names)));
    } else {
      return xaAirRtNamesToForms(tail(names), m, cons(f, acc));
    }
  }
}

