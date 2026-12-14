// [Alien pure view (rust) | 95 fns, 0 structs | 0 effectful]
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Accumulate upper capability bits (raws, pvec, map, pfold, pmapv, pmap, jit-sb, cli-gen) for symbol `nm`.
// local
fn xa_air_rt_diet_ref_bits_hi(nm: Val, bits: Val) -> Val {
    let b8 = if (al_truthy(&(xa_air_rt_diet_has_sub_p(nm, "raws"))) ||
            al_truthy(&(xa_air_rt_diet_has_sub_p(nm, "f64_struct"))) ||
            al_truthy(&(xa_air_rt_diet_has_sub_p(nm, "i64_struct")))) {
        (bits | 256)
    } else {
        bits
    };
    let b9 = (if al_truthy(&(xa_air_rt_diet_has_sub_p(nm, "pvec"))) { (b8 | 512) } else { b8 });
    let b10 = if (al_truthy(&(xa_air_rt_diet_has_sub_p(nm, "map"))) ||
            al_truthy(&(xa_air_rt_diet_has_sub_p(nm, "hnode"))) ||
            al_truthy(&(xa_air_rt_diet_has_sub_p(nm, "parse_lisp"))) ||
            al_truthy(&(xa_air_rt_diet_has_sub_p(nm, "json")))) {
        (b9 | 1024)
    } else {
        b9
    };
    let b11 = if (al_truthy(&(string_eq_at(nm, 0, "rt_b_pfold"))) ||
            al_truthy(&(string_eq_at(nm, 0, "rt_clo_pfold"))) ||
            (nm == "rt_acr_pfold")) {
        (b10 | 2048)
    } else {
        b10
    };
    let b12 = if (al_truthy(&(string_eq_at(nm, 0, "rt_b_pmap_vec"))) ||
            al_truthy(&(string_eq_at(nm, 0, "rt_clo_pmap_vec"))) ||
            (nm == "rt_acr_pmap_vec")) {
        (b11 | 4096)
    } else {
        b11
    };
    let b14 = if (al_truthy(&(xa_air_rt_diet_has_sub_p(nm, "xa_jit_sandbox"))) ||
            al_truthy(&(xa_air_rt_diet_has_sub_p(nm, "xa_jit_compile"))) ||
            al_truthy(&(xa_air_rt_diet_has_sub_p(nm, "w2s_sb_common"))) ||
            (nm == "rt_sandbox_worker_main") ||
            al_truthy(&(string_eq_at(nm, 0, "rt_b_node_"))) ||
            al_truthy(&(string_eq_at(nm, 0, "rt_clo_node_"))) ||
            al_truthy(&(string_eq_at(nm, 0, "rt_acr_node_"))) ||
            al_truthy(&(string_eq_at(nm, 0, "rt_b_recv"))) ||
            al_truthy(&(string_eq_at(nm, 0, "rt_clo_recv"))) ||
            al_truthy(&(string_eq_at(nm, 0, "rt_acr_recv"))) ||
            (nm == "rt_w2p_dec_val") ||
            (nm == "rt_wire_decode")) {
        (b12 | 16384)
    } else {
        b12
    };
    if (nm == "rt_cli_validate_flags") {
        (b14 | 32768)
    } else {
        b14
    }
}

/// Scan runtime symbol list `refs` into the closed-world diet capability bitmask `bits`.
// local
fn xa_air_rt_diet_scan_bits(refs: Val, bits: Val) -> Val {
    if refs.is_none() {
        bits
    } else {
        let nm = head(refs);
        xa_air_rt_diet_scan_bits(tail(refs), if stringp(nm) {
            xa_air_rt_diet_ref_bits_hi(nm, xa_air_rt_diet_ref_bits_lo(nm, bits))
        } else {
            bits
        })
    }
}

/// Allowlist of user runtime calls proven not to allocate compound values or need generic formatting/symbol interning.
// local
fn xa_air_rt_cli_min_u_ref_ok_p(nm: Val) -> Val {
    (
        (!stringp(nm)) ||
        (
            (nm == "rt_b_print_str") ||
            (
                (nm == "rt_b_print_err_str") ||
                (
                    (nm == "rt_b_write_stdout") ||
                    (
                        (nm == "rt_b_null") ||
                        (
                            (nm == "rt_b_not") ||
                            (
                                (nm == "rt_b_eq") ||
                                (
                                    (nm == "rt_div_zero") ||
                                    (
                                        (nm == "rt_prim_oob") ||
                                        (
                                            (nm == "rt_sb_stack_err") ||
                                            (
                                                (nm == "rt_err_type") ||
                                                (
                                                    (nm == "rt_err_i64_val") ||
                                                    (
                                                        (nm == "rt_err_not_num") ||
                                                        (
                                                            (nm == "rt_err_pair") ||
                                                            (
                                                                (nm == "rt_err_arity") ||
                                                                (
                                                                    (nm == "rt_err_notfn") ||
                                                                    (
                                                                        (nm == "rt_b_fx_add") ||
                                                                        (
                                                                            (nm == "rt_b_fx_sub") ||
                                                                            (
                                                                                (nm == "rt_b_fx_mul") ||
                                                                                (
                                                                                    (nm == "rt_b_fx_div") ||
                                                                                    (
                                                                                        (nm == "rt_b_fx_mod") ||
                                                                                        (
                                                                                            (nm == "rt_b_fx_lt") ||
                                                                                            (
                                                                                                (nm == "rt_b_fx_gt") ||
                                                                                                (
                                                                                                    (nm == "rt_b_fx_le") ||
                                                                                                    (
                                                                                                        (nm == "rt_b_fx_ge") ||
                                                                                                        (
                                                                                                            (nm == "rt_b_fx_eq") ||
                                                                                                            (
                                                                                                                (nm == "rt_b_fxand") ||
                                                                                                                (
                                                                                                                    (nm == "rt_b_fxor") ||
                                                                                                                    (
                                                                                                                        (nm == "rt_b_fxxor") ||
                                                                                                                        (
                                                                                                                            (nm == "rt_b_fxshl") ||
                                                                                                                            (
                                                                                                                                (nm == "rt_b_fxshr") ||
                                                                                                                                (
                                                                                                                                    (nm == "rt_b_string_length") ||
                                                                                                                                    (
                                                                                                                                        (nm == "rt_b_char_code_at") ||
                                                                                                                                        (
                                                                                                                                            (nm == "rt_b_string_eq_at") ||
                                                                                                                                            ((nm == "rt_b_string_find") || ((nm == "rt_write_all") || (nm == "rt_write_cstr")))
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
}

/// True when every symbol in `u-refs` belongs to the minimal custom-CLI allowlist.
// local
fn xa_air_rt_cli_min_u_refs_ok_p(refs: Val) -> Val {
    if refs.is_none() {
        true
    } else if al_truthy(&(xa_air_rt_cli_min_u_ref_ok_p(head(refs)))) {
        xa_air_rt_cli_min_u_refs_ok_p(tail(refs))
    } else {
        None
    }
}

/// Append closed-world subtype and pool-kind aliases whose capability bit is clear in `bits` onto `acc`.
// local
fn xa_air_rt_append_sub_elf_alts(bits: Val, acc: Val) -> Val {
    let a0 = if ((bits & 4) == 0) {
        cons(
            cons("rt_b_f64_vec_set", "rt_lib_free_perm_slabs"),
            cons(
                cons("rt_b_f64_vec_ref", "rt_lib_free_perm_slabs"),
                cons(cons("rt_b_f64_vec_len", "rt_lib_free_perm_slabs"), acc)
            )
        )
    } else {
        acc
    };
    let a1 = if ((bits & 8) == 0) {
        cons(
            cons("rt_b_f32_vec_set", "rt_lib_release_msgs"),
            cons(
                cons("rt_b_f32_vec_ref", "rt_lib_release_msgs"),
                cons(cons("rt_b_f32_vec_len", "rt_lib_release_msgs"), a0)
            )
        )
    } else {
        a0
    };
    let a2 = if ((bits & 16) == 0) {
        cons(
            cons("rt_b_i64_vec_set", "rt_lib_free_orphans_raw"),
            cons(
                cons("rt_b_i64_vec_ref", "rt_lib_free_orphans_raw"),
                cons(cons("rt_b_i64_vec_len", "rt_lib_free_orphans_raw"), a1)
            )
        )
    } else {
        a1
    };
    let a3 = if ((bits & 32) == 0) {
        cons(
            cons("rt_b_i32_vec_set", "rt_lib_wake_actors"),
            cons(
                cons("rt_b_i32_vec_ref", "rt_lib_wake_actors"),
                cons(cons("rt_b_i32_vec_len", "rt_lib_wake_actors"), a2)
            )
        )
    } else {
        a2
    };
    let a4 = if ((bits & 64) == 0) {
        cons(
            cons("rt_b_u8_vec_set", "rt_lib_evict_handshakes"),
            cons(
                cons("rt_b_u8_vec_ref", "rt_lib_evict_handshakes"),
                cons(cons("rt_b_u8_vec_len", "rt_lib_evict_handshakes"), a3)
            )
        )
    } else {
        a3
    };
    let a5 = if ((bits & 128) == 0) {
        cons(
            cons("rt_b_slice_ref", "rt_lib_reap_all"),
            cons(
                cons("rt_b_slice_to_string", "rt_lib_reap_all"),
                cons(cons("rt_b_slice_to_symbol", "rt_lib_reap_all"), a4)
            )
        )
    } else {
        a4
    };
    let a6 = if ((bits & 256) == 0) {
        cons(
            cons("rt_w1d_raws_at", "rt_lib_stop_pool"),
            cons(cons("rt_w1d_eq_cross_struct", "rt_lib_stop_pool"), a5)
        )
    } else {
        a5
    };
    let a7 = if ((bits & 512) == 0) {
        cons(
            cons("rt_b_pvec_get", "rt_lib_thr_key_set"),
            cons(
                cons("rt_b_pvec_set", "rt_lib_thr_key_set"),
                cons(cons("rt_b_pvec_len", "rt_lib_thr_key_set"), a6)
            )
        )
    } else {
        a6
    };
    let a8 = if ((bits & 1024) == 0) {
        cons(
            cons("rt_w1d_map_put_unchecked", "rt_lib_thr_key_clear"),
            cons(
                cons("rt_w1d_hnode_eq", "rt_lib_thr_key_clear"),
                cons(cons("rt_w1d_hash_hnode", "rt_lib_thr_key_clear"), a7)
            )
        )
    } else {
        a7
    };
    let a9 = if ((bits & 2048) == 0) {
        cons(cons("rt_w2p_pfold_chunk_entry", "rt_lib_attach_tc"), a8)
    } else {
        a8
    };
    if ((bits & 4096) == 0) {
        cons(cons("rt_w2p_pmap_chunk_entry", "rt_lib_thread_detach"), a9)
    } else {
        a9
    }
}

/// True when any symbol in `refs` invokes `xa-try` (`rt_b_xa_try` / `rt_clo_xa_try`).
pub fn xa_air_rt_refs_use_try_p(refs: Val) -> Val {
    if refs.is_none() {
        None
    } else if al_truthy(&({
        let nm = head(refs);
        (stringp(nm) && ((nm == "rt_b_xa_try") || (nm == "rt_clo_xa_try")))
    })) {
        true
    } else {
        xa_air_rt_refs_use_try_p(tail(refs))
    }
}

/// True when any symbol in `refs` interns or decodes symbols beyond static `t`.
pub fn xa_air_rt_refs_use_sym_p(refs: Val) -> Val {
    if refs.is_none() {
        None
    } else if al_truthy(&({
        let nm = head(refs);
        (
            stringp(nm) &&
            (
                (nm == "rt_intern_buf") ||
                (
                    (nm == "rt_intern_buf_ptr") ||
                    (
                        (nm == "rt_b_string_to_symbol") ||
                        (
                            (nm == "rt_clo_string_to_symbol") ||
                            (
                                (nm == "rt_b_sym") ||
                                (
                                    (nm == "rt_clo_sym") ||
                                    (
                                        (nm == "rt_b_slice_to_symbol") ||
                                        (
                                            (nm == "rt_clo_slice_to_symbol") ||
                                            (
                                                (nm == "rt_str_range_to_sym") ||
                                                (
                                                    (nm == "rt_b_parse_lisp") ||
                                                    (
                                                        (nm == "rt_clo_parse_lisp") ||
                                                        ((nm == "rt_cli_aln_file_arg") || (nm == "rt_cli_aln_manifest"))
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
    })) {
        true
    } else {
        xa_air_rt_refs_use_sym_p(tail(refs))
    }
}

/// Append closed-world generic-CLI zero-arity and scalar-result aliases onto `acc`.
// local
fn xa_air_rt_append_cli_zero_alts(u_all: Val, cmod: Val, cli_main_p: Val, all_zero_p: Val, has_repl_p: Val, scalar_p: Val, cli_args_p: Val, ubits: Val, acc: Val) -> Val {
    let a0 = if (al_truthy(&(cli_main_p)) || al_truthy(&(has_repl_p))) {
        acc
    } else {
        cons(cons("rt_cli_run_repl", "rt_err_arity"), acc)
    };
    let a1 = if (al_truthy(&(cli_main_p)) || (!al_truthy(&(all_zero_p)))) {
        a0
    } else {
        {
            let b0 = cons(
                cons("rt_cli_file_arg", "rt_err_arity"),
                cons(
                    cons("rt_cli_aln_file_arg", "rt_err_arity"),
                    cons(cons("rt_cli_aln_manifest", "rt_err_arity"), a0)
                )
            );
            let parse_off = (!(al_truthy(&(xa_air_rt_in_list_p("rt_b_parse_lisp", u_all)))));
            let cons_off = if al_truthy(&(scalar_p)) {
                ((!al_truthy(&(cli_args_p))) && (!(al_truthy(&(xa_air_rt_in_list_p("rt_b_cons", u_all))))))
            } else {
                None
            };
            let cstr_noop = if al_truthy(&(cons_off)) {
                (
                    (!(al_truthy(&(xa_air_rt_in_list_p("rt_b_sys_argv", u_all))))) &&
                    (!(al_truthy(&(xa_air_rt_in_list_p("rt_w1s_str_from_cstr", u_all)))))
                )
            } else {
                None
            };
            let b1 = if al_truthy(&(parse_off)) {
                cons(
                    cons(
                        "rt_b_parse_lisp",
                        (if al_truthy(&(cstr_noop)) { "rt_cli_parse_zero_args_cstr" } else { "rt_cli_parse_zero_args" })
                    ),
                    cons(cons("rt_cli_args_list", "rt_cli_noop_id"), b0)
                )
            } else {
                b0
            };
            let cstr_off = (
                (!(al_truthy(&(xa_air_rt_in_list_p("rt_cstr_to_num", u_all))))) &&
                (cmod.is_none() || xa_cmod_xcmbigord(cmod).is_none())
            );
            let b2 = (if al_truthy(&(cstr_off)) { cons(cons("rt_cstr_to_num", "rt_err_arity"), b1) } else { b1 });
            let s2n_off = if al_truthy(&(cstr_off)) {
                if al_truthy(&(parse_off)) {
                    (
                        ((ubits & 1) == 0) &&
                        (
                            (!(al_truthy(&(xa_air_rt_in_list_p("rt_b_string_to_number", u_all))))) &&
                            (!(al_truthy(&(xa_air_rt_in_list_p("rt_b_int", u_all)))))
                        )
                    )
                } else {
                    None
                }
            } else {
                None
            };
            let b2b = if al_truthy(&(s2n_off)) {
                cons(cons("rt_b_string_to_number", "rt_err_arity"), b2)
            } else {
                b2
            };
            let b3 = (if al_truthy(&(cons_off)) { cons(cons("rt_b_cons", "rt_err_arity"), b2b) } else { b2b });
            let b4 = if al_truthy(&(cstr_noop)) {
                cons(cons("rt_w1s_str_from_cstr", "rt_cli_noop_id"), b3)
            } else {
                b3
            };
            let b5 = if (al_truthy(&(scalar_p)) && (!(al_truthy(&(xa_air_rt_in_list_p("rt_b_reverse", u_all)))))) {
                cons(cons("rt_b_reverse", "rt_cli_noop_id"), b4)
            } else {
                b4
            };
            let b6 = if (al_truthy(&(scalar_p)) && (!(al_truthy(&(xa_air_rt_in_list_p("rt_b_car", u_all)))))) {
                cons(cons("rt_b_car", "rt_err_arity"), b5)
            } else {
                b5
            };
            if (al_truthy(&(scalar_p)) && (!(al_truthy(&(xa_air_rt_in_list_p("rt_b_cdr", u_all)))))) {
                cons(cons("rt_b_cdr", "rt_err_arity"), b6)
            } else {
                b6
            }
        }
    };
    if ((!al_truthy(&(cli_main_p))) && al_truthy(&(all_zero_p)) && al_truthy(&(scalar_p))) {
        cons(cons("rt_cli_emit_result", "rt_cli_emit_result_scalar"), a1)
    } else {
        a1
    }
}

/// Build the compact standalone ELF alias list with full module/export/profile context (`u-all` = user+bclo+init refs).
pub fn xa_air_rt_compact_elf_alts_ext(u_refs: Val, u_all: Val, extra_roots: Val, daemon_p: Val, cmod: Val, cli_main_p: Val, all_zero_p: Val, has_repl_p: Val) -> Val {
    let u_both = xa_append_fast(u_refs, u_all);
    let par_p = al_or(xa_air_rt_refs_use_par_p(u_both), || xa_air_rt_refs_use_par_p(extra_roots));
    let try_p = (if al_truthy(&(par_p)) { par_p } else { xa_air_rt_refs_use_try_p(u_both) });
    let clo_p = if al_truthy(&(par_p)) {
        par_p
    } else {
        (if al_truthy(&(try_p)) { try_p } else { xa_air_rt_refs_use_clo_p(u_both) })
    };
    let arena_p = (if al_truthy(&(par_p)) { par_p } else { xa_air_rt_refs_use_arena_p(u_both) });
    let cli_args_p = al_or(
        xa_air_rt_in_list_p("rt_b_cli_args", u_both),
        || xa_air_rt_in_list_p("rt_clo_cli_args", u_both)
    );
    let all_zero_eff = if al_truthy(&(all_zero_p)) {
        (!(al_truthy(&(xa_air_rt_in_list_p("rt_w2s_jit_cli_exec", extra_roots)))))
    } else {
        None
    };
    let a0 = xa_air_rt_standalone_jit_alts();
    let a1 = if al_truthy(&(par_p)) {
        a0
    } else {
        cons(cons("rt_sb_unlock_locks", "rt_sb_unlock_locks_nopar"), a0)
    };
    let a2 = (if (al_truthy(&(par_p)) ||
        al_truthy(&(xa_air_rt_refs_use_apply_p(u_both))) ||
        al_truthy(&(xa_air_rt_refs_use_apply_p(extra_roots)))) { a1 } else { (if ((!al_truthy(&(cli_main_p))) && al_truthy(&(all_zero_p))) { cons(cons("rt_apply_list", "rt_apply_list_zero"), a1) } else { cons(cons("rt_apply_list", "rt_apply_list_plain"), a1) }) });
    let a3 = if al_truthy(&(daemon_p)) {
        a2
    } else {
        cons(cons("rt_cli_run_comp_daemon", "rt_cli_no_comp_daemon"), a2)
    };
    let a3b = if ((!cmod.is_none()) && xa_cmod_xcmprof(cmod).is_none()) {
        cons(cons("rt_print_profile", "rt_print_profile_empty"), a3)
    } else {
        a3
    };
    let a3c = (if al_truthy(&(clo_p)) { a3b } else { cons(cons("rt_err_arity_clo", "rt_err_arity"), a3b) });
    let a3d = (if al_truthy(&(try_p)) { a3c } else { cons(cons("rt_fatal_str", "rt_fatal_str_plain"), a3c) });
    let ubits = xa_air_rt_diet_scan_bits(u_both, 0);
    let no_consts = (
        (!cmod.is_none()) &&
        (
            xa_cmod_xcmsymord(cmod).is_none() &&
            (xa_cmod_xcmbigord(cmod).is_none() && xa_cmod_xcmquos(cmod).is_none())
        )
    );
    let scalar_p = if (!al_truthy(&(par_p))) {
        if (!al_truthy(&(try_p))) {
            if (!al_truthy(&(clo_p))) {
                if (!al_truthy(&(arena_p))) {
                    if al_truthy(&(no_consts)) {
                        if ((ubits & 16383) == 0) {
                            (if ((ubits & 16384) == 0) { xa_air_rt_cli_min_u_refs_ok_p(u_both) } else { None })
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let a3e = xa_air_rt_append_cli_zero_alts(u_both, cmod, cli_main_p, all_zero_eff, has_repl_p, scalar_p, cli_args_p, ubits, a3d);
    let no_sym_p = if (!al_truthy(&(par_p))) {
        if (!al_truthy(&(try_p))) {
            if al_truthy(&((if al_truthy(&(cli_main_p)) { cli_main_p } else { all_zero_eff }))) {
                (
                    (!cmod.is_none()) &&
                    (xa_cmod_xcmsymord(cmod).is_none() && (!al_truthy(&(xa_air_rt_refs_use_sym_p(u_both)))))
                )
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let a3f = if al_truthy(&(no_sym_p)) {
        cons(
            cons("rt_intern_buf", "rt_intern_t_only"),
            cons(cons("rt_w1s_gc_sweep_syms_2gen", "rt_freeze_noop"), a3e)
        )
    } else {
        a3e
    };
    let a3g = (if (al_truthy(&(par_p)) || (!al_truthy(&(no_consts)))) { a3f } else { (if al_truthy(&(scalar_p)) { cons(cons("rt_freeze_const_globals", "rt_freeze_noop"), a3f) } else { cons(cons("rt_freeze_const_globals", "rt_freeze_soft_init"), a3f) }) });
    let bits = if ((!al_truthy(&(cli_main_p))) && (!al_truthy(&(all_zero_p)))) {
        xa_air_rt_diet_scan_bits(extra_roots, ubits)
    } else {
        ubits
    };
    if (!((bits & 16384) == 0)) {
        a3g
    } else {
        let a4 = (if ((bits & 1) == 0) { xa_append_fast(xa_air_rt_no_flt_elf_alts(), a3g) } else { a3g });
        let a5 = (if ((bits & 2) == 0) { xa_append_fast(xa_air_rt_no_fut_elf_alts(), a4) } else { a4 });
        let a6 = xa_air_rt_append_sub_elf_alts(bits, a5);
        if ((!al_truthy(&(arena_p))) &&
            (!al_truthy(&(par_p))) &&
            (!al_truthy(&(try_p))) &&
            al_truthy(&(scalar_p)) &&
            (al_truthy(&(cli_main_p)) || al_truthy(&(all_zero_eff)))) {
            xa_append_fast(xa_air_rt_cli_min_elf_alts(), a6)
        } else {
            a6
        }
    }
}

/// Build the compact standalone ELF alias list (legacy 3-arg wrapper).
pub fn xa_air_rt_compact_elf_alts(u_refs: Val, extra_roots: Val, daemon_p: Val) -> Val {
    xa_air_rt_compact_elf_alts_ext(u_refs, None, extra_roots, daemon_p, None, None, None, true)
}

/// Append closed-world subtype and pool-kind aliases onto `acc` for relocatable `.o`/`.obj` builds (routes dead
/// branches directly to `rt_err_type` rather than static-only `rt_lib_*` stubs).
// local
fn xa_air_rt_append_sub_obj_alts(bits: Val, acc: Val) -> Val {
    let a0 = if ((bits & 4) == 0) {
        cons(
            cons("rt_b_f64_vec_set", "rt_err_type"),
            cons(cons("rt_b_f64_vec_ref", "rt_err_type"), cons(cons("rt_b_f64_vec_len", "rt_err_type"), acc))
        )
    } else {
        acc
    };
    let a1 = if ((bits & 8) == 0) {
        cons(
            cons("rt_b_f32_vec_set", "rt_err_type"),
            cons(cons("rt_b_f32_vec_ref", "rt_err_type"), cons(cons("rt_b_f32_vec_len", "rt_err_type"), a0))
        )
    } else {
        a0
    };
    let a2 = if ((bits & 16) == 0) {
        cons(
            cons("rt_b_i64_vec_set", "rt_err_type"),
            cons(cons("rt_b_i64_vec_ref", "rt_err_type"), cons(cons("rt_b_i64_vec_len", "rt_err_type"), a1))
        )
    } else {
        a1
    };
    let a3 = if ((bits & 32) == 0) {
        cons(
            cons("rt_b_i32_vec_set", "rt_err_type"),
            cons(cons("rt_b_i32_vec_ref", "rt_err_type"), cons(cons("rt_b_i32_vec_len", "rt_err_type"), a2))
        )
    } else {
        a2
    };
    let a4 = if ((bits & 64) == 0) {
        cons(
            cons("rt_b_u8_vec_set", "rt_err_type"),
            cons(cons("rt_b_u8_vec_ref", "rt_err_type"), cons(cons("rt_b_u8_vec_len", "rt_err_type"), a3))
        )
    } else {
        a3
    };
    let a5 = if ((bits & 128) == 0) {
        cons(
            cons("rt_b_slice_ref", "rt_err_type"),
            cons(
                cons("rt_b_slice_to_string", "rt_err_type"),
                cons(cons("rt_b_slice_to_symbol", "rt_err_type"), a4)
            )
        )
    } else {
        a4
    };
    let a6 = if ((bits & 256) == 0) {
        cons(cons("rt_w1d_raws_at", "rt_err_type"), cons(cons("rt_w1d_eq_cross_struct", "rt_err_type"), a5))
    } else {
        a5
    };
    let a7 = if ((bits & 512) == 0) {
        cons(
            cons("rt_b_pvec_get", "rt_err_type"),
            cons(cons("rt_b_pvec_set", "rt_err_type"), cons(cons("rt_b_pvec_len", "rt_err_type"), a6))
        )
    } else {
        a6
    };
    let a8 = if ((bits & 1024) == 0) {
        cons(
            cons("rt_w1d_map_put_unchecked", "rt_err_type"),
            cons(cons("rt_w1d_hnode_eq", "rt_err_type"), cons(cons("rt_w1d_hash_hnode", "rt_err_type"), a7))
        )
    } else {
        a7
    };
    let a9 = if ((bits & 2048) == 0) {
        cons(cons("rt_w2p_pfold_chunk_entry", "rt_err_type"), a8)
    } else {
        a8
    };
    if ((bits & 4096) == 0) {
        cons(cons("rt_w2p_pmap_chunk_entry", "rt_err_type"), a9)
    } else {
        a9
    }
}

/// True when any symbol in `refs` enters an arena (`rt_arena_enter`).
// local
fn xa_air_rt_refs_use_arena_p(refs: Val) -> Val {
    if refs.is_none() {
        None
    } else if (head(refs) == "rt_arena_enter") {
        true
    } else {
        xa_air_rt_refs_use_arena_p(tail(refs))
    }
}

/// Build closed-world compact aliases for relocatable `.o`/Mach-O/Win64 `.obj` objects with module context.
pub fn xa_air_rt_compact_obj_alts_ext(u_refs: Val, extra_roots: Val, lib_p: Val, has_ffi: Val, all_val_p: Val, ffi_flt_p: Val, cmod: Val) -> Val {
    let par_p = al_or(xa_air_rt_refs_use_par_p(u_refs), || xa_air_rt_refs_use_par_p(extra_roots));
    let try_p = if al_truthy(&(par_p)) {
        par_p
    } else {
        al_or(xa_air_rt_refs_use_try_p(u_refs), || xa_air_rt_refs_use_try_p(extra_roots))
    };
    let clo_p = if al_truthy(&(par_p)) {
        par_p
    } else {
        if al_truthy(&(try_p)) {
            try_p
        } else {
            al_or(xa_air_rt_refs_use_clo_p(u_refs), || xa_air_rt_refs_use_clo_p(extra_roots))
        }
    };
    let arena_p = if al_truthy(&(par_p)) {
        par_p
    } else {
        al_or(xa_air_rt_refs_use_arena_p(u_refs), || xa_air_rt_refs_use_arena_p(extra_roots))
    };
    let a0 = xa_append_fast(
        xa_air_rt_standalone_jit_alts(),
        xa_append_fast(
            xa_air_rt_nonjit_sb_alts(),
            vec![cons("rt_ffi_sb_cap_val", "rt_err_type"), cons("rt_ffi_sb_cap_i64", "rt_err_type")]
        )
    );
    let a1a = if al_truthy(&(par_p)) {
        a0
    } else {
        xa_append_fast(
            vec![
                cons("rt_w2p_poa_drop", "rt_lib_stop_threads_nopar"),
                cons("rt_w2p_sbin_drop", "rt_w1s_los_drop"),
                cons("rt_w2p_sbin_release_all_tc", "rt_w1s_los_release_all_tc"),
                cons("rt_w2p_sym_young_clear", "rt_lib_stop_threads_nopar")
            ],
            xa_append_fast(xa_air_rt_compact_nopar_alts(), a0)
        )
    };
    let a1 = if (!al_truthy(&(lib_p))) {
        a1a
    } else {
        xa_append_fast(
            vec![
                cons("rt_w1s_compile_run_p", "rt_lib_stop_threads_nopar"),
                cons("rt_w1s_helper_spawn", "rt_lib_stop_threads_nopar"),
                cons("rt_w1s_env_flag1", "rt_lib_stop_threads_nopar"),
                cons("rt_w1s_env_old_va_cap", "rt_lib_stop_threads_nopar")
            ],
            a1a
        )
    };
    let i64_err_p = al_or(
        xa_air_rt_in_list_p("rt_err_i64_val", u_refs),
        || xa_air_rt_in_list_p("rt_err_i64_val", extra_roots)
    );
    let a2 = (if al_truthy(&(clo_p)) { a1 } else { cons(cons("rt_err_arity_clo", "rt_err_arity"), a1) });
    let a2a = (if al_truthy(&(i64_err_p)) { a2 } else { cons(cons("rt_err_i64_msg", "rt_err_type"), a2) });
    let a2b = if al_truthy(&(arena_p)) {
        a2a
    } else {
        xa_append_fast(
            vec![
                cons("rt_arena_unwind_to", "rt_aot_jit_unwind"),
                cons("rt_arena_unwind_to_depth", "rt_aot_jit_unwind"),
                cons("rt_w1s_sync_arenas", "rt_aot_jit_unwind"),
                cons("rt_w1s_arena_grow", "rt_lib_stop_threads_nopar")
            ],
            a2a
        )
    };
    let a2c = if (al_truthy(&(lib_p)) || al_truthy(&(has_ffi)) || al_truthy(&(par_p)) || al_truthy(&(try_p))) {
        a2b
    } else {
        cons(cons("rt_fatal_str", "rt_fatal_str_plain"), a2b)
    };
    let no_consts = (
        (!cmod.is_none()) &&
        (
            xa_cmod_xcmsymord(cmod).is_none() &&
            (xa_cmod_xcmbigord(cmod).is_none() && xa_cmod_xcmquos(cmod).is_none())
        )
    );
    let no_sym_p = (
        (!al_truthy(&(par_p))) &&
        (
            (!al_truthy(&(try_p))) &&
            (
                (!al_truthy(&(all_val_p))) &&
                (
                    (!cmod.is_none()) &&
                    (
                        xa_cmod_xcmsymord(cmod).is_none() &&
                        (
                            (!al_truthy(&(xa_air_rt_refs_use_sym_p(u_refs)))) &&
                            (!al_truthy(&(xa_air_rt_refs_use_sym_p(extra_roots))))
                        )
                    )
                )
            )
        )
    );
    let a2d = if al_truthy(&(no_sym_p)) {
        cons(
            cons("rt_intern_buf", "rt_intern_t_only"),
            cons(cons("rt_w1s_gc_sweep_syms_2gen", "rt_freeze_noop"), a2c)
        )
    } else {
        a2c
    };
    let bits0 = xa_air_rt_diet_scan_bits(extra_roots, xa_air_rt_diet_scan_bits(u_refs, 0));
    let bits = (if al_truthy(&(ffi_flt_p)) { (bits0 | 1) } else { bits0 });
    let no_alloc_p = if al_truthy(&(no_consts)) {
        if (!al_truthy(&(par_p))) {
            if (!al_truthy(&(try_p))) {
                if (!al_truthy(&(clo_p))) {
                    if (!al_truthy(&(arena_p))) {
                        if (!al_truthy(&(all_val_p))) {
                            if (!al_truthy(&(ffi_flt_p))) {
                                (if ((bits0 & 16383) == 0) { xa_air_rt_cli_min_u_refs_ok_p(u_refs) } else { None })
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let no_frz_p = if (!al_truthy(&(par_p))) {
        if al_truthy(&(no_consts)) {
            if (!al_truthy(&(lib_p))) {
                true
            } else {
                (if al_truthy(&(no_sym_p)) { xa_cmod_xcmtops(cmod).is_none() } else { None })
            }
        } else {
            None
        }
    } else {
        None
    };
    let a2e = (if (!al_truthy(&(no_frz_p))) { a2d } else { (if al_truthy(&(no_alloc_p)) { cons(cons("rt_freeze_const_globals", "rt_freeze_noop"), a2d) } else { cons(cons("rt_freeze_const_globals", "rt_freeze_soft_init"), a2d) }) });
    if (!((bits & 16384) == 0)) {
        a2e
    } else {
        let a3 = (if ((bits & 2) == 0) { xa_append_fast(xa_air_rt_no_fut_elf_alts(), a2e) } else { a2e });
        if al_truthy(&(all_val_p)) {
            a3
        } else {
            let a4 = (if ((bits & 1) == 0) { xa_append_fast(xa_air_rt_no_flt_elf_alts(), a3) } else { a3 });
            xa_air_rt_append_sub_obj_alts(bits, a4)
        }
    }
}

/// Build closed-world compact aliases for relocatable `.o`/Mach-O/Win64 `.obj` objects (legacy 5-arg wrapper).
pub fn xa_air_rt_compact_obj_alts(u_refs: Val, extra_roots: Val, lib_p: Val, all_val_p: Val, ffi_flt_p: Val) -> Val {
    xa_air_rt_compact_obj_alts_ext(u_refs, extra_roots, lib_p, lib_p, all_val_p, ffi_flt_p, None)
}

/// Combined compact alternative list (JIT + no-par + non-JIT sandbox + no-closure-call arity stub) for object backends.
pub fn xa_air_rt_compact_all_alts() -> Val {
    cons(
        cons("rt_err_arity_clo", "rt_err_arity"),
        xa_append_fast(
            xa_air_rt_standalone_jit_alts(),
            xa_append_fast(
                xa_air_rt_compact_nopar_alts(),
                xa_append_fast(xa_air_rt_nonjit_sb_alts(), xa_air_rt_no_fut_elf_alts())
            )
        )
    )
}

/// True when a runtime symbol name can invoke a closure indirectly through `rt_call_clo` / `rt_call_clo_vec`.
// local
fn xa_air_rt_ref_uses_clo_p(nm: Val) -> Val {
    if stringp(nm) {
        if (nm == "rt_call_clo") {
            true
        } else {
            if (nm == "rt_call_clo_vec") {
                true
            } else {
                if (nm == "rt_b_apply") {
                    true
                } else {
                    if (nm == "rt_b_funcall") {
                        true
                    } else {
                        if (nm == "rt_b_xa_try") {
                            true
                        } else {
                            if (nm == "rt_b_map_fold") {
                                true
                            } else {
                                (if (nm == "rt_b_pvec_fold") { true } else { xa_air_rt_ref_uses_par_p(nm) })
                            }
                        }
                    }
                }
            }
        }
    } else {
        None
    }
}

/// True when any symbol in `refs` can invoke a closure indirectly.
// local
fn xa_air_rt_refs_use_clo_p(refs: Val) -> Val {
    if refs.is_none() {
        None
    } else if al_truthy(&(xa_air_rt_ref_uses_clo_p(head(refs)))) {
        true
    } else {
        xa_air_rt_refs_use_clo_p(tail(refs))
    }
}

/// True when a runtime symbol name can initialize or spawn actors, nodes, futures, work-steal pool workers, or ACR threads.
// local
fn xa_air_rt_ref_uses_par_p(nm: Val) -> Val {
    if stringp(nm) {
        al_or(
            string_eq_at(nm, 0, "rt_b_spawn"),
            || al_or(
                string_eq_at(nm, 0, "rt_b_send"),
                || al_or(
                    string_eq_at(nm, 0, "rt_b_recv"),
                    || al_or(
                        string_eq_at(nm, 0, "rt_b_self"),
                        || al_or(
                            string_eq_at(nm, 0, "rt_b_monitor"),
                            || al_or(
                                string_eq_at(nm, 0, "rt_b_node_"),
                                || al_or(
                                    string_eq_at(nm, 0, "rt_b_par_"),
                                    || al_or(
                                        string_eq_at(nm, 0, "rt_b_pmap"),
                                        || al_or(
                                            string_eq_at(nm, 0, "rt_b_pfold"),
                                            || al_or(
                                                string_eq_at(nm, 0, "rt_b_future"),
                                                || al_or(
                                                    string_eq_at(nm, 0, "rt_b_force"),
                                                    || al_or(
                                                        string_eq_at(nm, 0, "rt_b_make_pid"),
                                                        || al_or(
                                                            string_eq_at(nm, 0, "rt_acr_"),
                                                            || al_or(
                                                                string_eq_at(nm, 0, "rt_pal_thread_"),
                                                                || ((nm == "rt_w2p_enter_multicore") || (nm == "rt_w2p_pool_init"))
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
    } else {
        None
    }
}

/// True when any symbol in `refs` can spawn runtime concurrency threads (actors, nodes, futures, or pool).
pub fn xa_air_rt_refs_use_par_p(refs: Val) -> Val {
    if refs.is_none() {
        None
    } else if al_truthy(&(xa_air_rt_ref_uses_par_p(head(refs)))) {
        true
    } else {
        xa_air_rt_refs_use_par_p(tail(refs))
    }
}

/// True when any `(orig . alt)` edge in `alts` targets routine `tgt`.
// local
fn xa_air_rt_alts_has_target_p(alts: Val, tgt: Val) -> Val {
    if alts.is_none() {
        None
    } else if (tail(head(alts)) == tgt) {
        true
    } else {
        xa_air_rt_alts_has_target_p(tail(alts), tgt)
    }
}

/// Apply raw alias edges onto `(recs . aliases)` without adding implicit non-JIT defaults.
// local
fn xa_air_rt_apply_alias_edges(alts: Val, recs: Val, aliases: Val) -> Val {
    if alts.is_none() {
        cons(recs, aliases)
    } else {
        let edge = head(alts);
        xa_air_rt_apply_alias_edges(tail(alts), (if recs.is_none() { None } else { map_del(recs, head(edge)) }), xa_sb_put(head(edge), tail(edge), aliases))
    }
}

/// Override old entry names for the runtime dependency walk. When `alts` is non-nil (any non-JIT standalone or
/// compact object build), also installs the unconditional non-JIT sandbox-mode-2 aliases and (when no-par is active)
/// `rt_w1s_fut_weak_sweep -> rt_lib_actor_detach_nopar` so wave preparation and selection stay identical.
pub fn xa_air_rt_standalone_jit_aliases(alts: Val, recs: Val, aliases: Val) -> Val {
    if alts.is_none() {
        cons(recs, aliases)
    } else {
        let base = xa_air_rt_nonjit_sb_alts();
        let base1 = if al_truthy(&(xa_air_rt_alts_has_target_p(alts, "rt_sb_unlock_locks_nopar"))) {
            cons(cons("rt_w1s_fut_weak_sweep", "rt_lib_actor_detach_nopar"), base)
        } else {
            base
        };
        let p0 = xa_air_rt_apply_alias_edges(base1, recs, aliases);
        xa_air_rt_apply_alias_edges(alts, head(p0), tail(p0))
    }
}

/// Select reachable raw routines. A non-nil link mode also trims portable data; `compact` selects no-JIT
/// alternatives, and `compact-lib` (or `(compact-lib . alts)`) additionally drops unused error/arena/concurrency roots
/// for `--lib` objects. Always preserve complete signatures and the original ABI labels.
pub fn xa_air_rt_shaken_raw_from_refs_opts(target: Val, u_refs: Val, extra_roots: Val, link_mode: Val, index: Val) -> Val {
    let forms = xa_air_rt_full_merged_forms_for(target);
    let maps = xa_air_rt_raw_build_maps_and_lbls(
        forms,
        HashMap::new(),
        HashMap::new(),
        xa_air_rt_default_sigs(),
        None,
        HashMap::new()
    );
    let body_m = nth(0, maps);
    let alias_m0 = nth(1, maps);
    let sigs = nth(2, maps);
    let err_roots = nth(3, maps);
    let lbl_map = xa_air_rt_add_tramp_lbls(nth(4, maps));
    let cl_p = (
        al_eq(link_mode, sym("compact-lib")) ||
        (pairp(link_mode) && al_eq(head(link_mode), sym("compact-lib")))
    );
    let cmp_p = if al_truthy(&(cl_p)) {
        cl_p
    } else {
        (
            al_eq(link_mode, sym("compact")) ||
            (pairp(link_mode) && al_eq(head(link_mode), sym("compact")))
        )
    };
    let cl_clo_p = if al_truthy(&(cl_p)) {
        al_or(xa_air_rt_refs_use_clo_p(u_refs), || xa_air_rt_refs_use_clo_p(extra_roots))
    } else {
        None
    };
    let core_roots = (if al_truthy(&(cl_p)) { if al_truthy(&(cl_clo_p)) {
        cons("rt_err_arity_clo", xa_air_rt_compact_lib_core_roots())
    } else {
        xa_air_rt_compact_lib_core_roots()
    } } else { (if al_truthy(&(cmp_p)) { xa_air_rt_compact_core_roots() } else { xa_air_rt_shake_core_roots() }) });
    let wl0 = if al_truthy(&(cmp_p)) {
        xa_rev_prepend(core_roots, xa_rev_prepend(extra_roots, u_refs))
    } else {
        xa_rev_prepend(err_roots, xa_rev_prepend(core_roots, xa_rev_prepend(extra_roots, u_refs)))
    };
    let alts = (if (pairp(link_mode) &&
        (al_eq(head(link_mode), sym("compact")) || al_eq(head(link_mode), sym("compact-lib")))) { tail(link_mode) } else { (if al_truthy(&(cl_p)) { {
        let a0 = if (al_truthy(&(xa_air_rt_refs_use_par_p(u_refs))) ||
                al_truthy(&(xa_air_rt_refs_use_par_p(extra_roots)))) {
            xa_air_rt_standalone_jit_alts()
        } else {
            xa_append_fast(xa_air_rt_standalone_jit_alts(), xa_air_rt_compact_nopar_alts())
        };
        if al_truthy(&(cl_clo_p)) {
            a0
        } else {
            cons(cons("rt_err_arity_clo", "rt_err_arity"), a0)
        }
    } } else { (if al_eq(link_mode, sym("compact")) { if (al_truthy(&(xa_air_rt_refs_use_par_p(u_refs))) ||
            al_truthy(&(xa_air_rt_refs_use_par_p(extra_roots)))) {
        xa_air_rt_standalone_jit_alts()
    } else {
        xa_append_fast(xa_air_rt_standalone_jit_alts(), xa_air_rt_compact_nopar_alts())
    } } else { None }) }) });
    let alias_m = if alts.is_none() {
        alias_m0
    } else {
        tail(xa_air_rt_standalone_jit_aliases(alts, None, alias_m0))
    };
    let bclo_tbl = xa_air_rt_bclo_table();
    let visited = if al_truthy(&(link_mode)) {
        xa_air_rt_raw_worklist_indexed(wl0, HashMap::new(), alias_m, body_m, target, bclo_tbl, index)
    } else {
        xa_air_rt_raw_worklist(wl0, HashMap::new(), alias_m, body_m, target, bclo_tbl)
    };
    let kept_forms0 = xa_air_rt_raw_filter_forms(forms, visited, None);
    let kept_forms = if al_truthy(&(xa_air_rt_static_target_p(target))) {
        xa_air_rt_drop_pal_data(
            kept_forms0,
            xa_air_rt_pal_data_label_set(xa_air_rt_pal_data(), HashMap::new()),
            (!((xa_sb_get("rt_ffi_trap_msg", visited)).is_none())),
            None
        )
    } else {
        kept_forms0
    };
    let dr = xa_air_rt_split_mod_items(kept_forms, None, None);
    vec![
        if al_truthy(&(link_mode)) {
            xa_air_rt_raw_live_data(head(dr), visited, None)
        } else {
            head(dr)
        },
        tail(dr),
        sigs,
        lbl_map,
        visited
    ]
}

/// Pre-shakes raw merged runtime routines before lowering with an explicit `link-mode`, returning (rt-mod . full-lbl-map).
pub fn xa_air_rt_shaken_mod_from_refs_mode(target: Val, u_refs: Val, extra_roots: Val, fix_eff_p: Val, link_mode: Val) -> Val {
    let raw = xa_air_rt_shaken_raw_from_refs_opts(target, u_refs, extra_roots, link_mode, None);
    let fns0 = xa_air_rt_lower_routines(nth(1, raw), target, nth(2, raw));
    let fns = (if al_truthy(&(fix_eff_p)) { xa_air_l_fix_effects_opts(fns0, true) } else { fns0 });
    cons(xa_air_mk_mod("xa_rt_full", nth(0, raw), fns, vec!["privileged"]), nth(3, raw))
}

/// Pre-shakes raw merged runtime routines before lowering to skip dead routines, returning (rt-mod . full-lbl-map).
pub fn xa_air_rt_shaken_mod_from_refs_opts(target: Val, u_refs: Val, extra_roots: Val, fix_eff_p: Val) -> Val {
    xa_air_rt_shaken_mod_from_refs_mode(target, u_refs, extra_roots, fix_eff_p, None)
}

/// Split the target's complete runtime without lowering it, including its platform-specific stubs.
pub fn xa_air_rt_full_raw_and_lbl_map_for(target: Val) -> Val {
    let forms = xa_air_rt_full_merged_forms_for(target);
    let sigs = xa_air_rt_scan_mod_sigs(forms, xa_air_rt_default_sigs());
    let dr = xa_air_rt_split_mod_items(forms, None, None);
    vec![
        head(dr),
        tail(dr),
        sigs,
        xa_air_rt_add_tramp_lbls(xa_air_rt_hdr_lbl_loop(forms, HashMap::new()))
    ]
}

/// Select the x86-64 SysV raw runtime for the template generator and stock x86-64 linker.
pub fn xa_air_rt_full_raw_and_lbl_map() -> Val {
    xa_air_rt_full_raw_and_lbl_map_for("x86-64")
}

/// Analyze feature preconditions over the entire x86-64 runtime, never an individually compiled routine.
pub fn xa_air_rt_fpre_table() -> Val {
    xa_be_x64_fpx_preconds(head(xa_air_rt_full_mod_and_lbl_map("x86-64")))
}

/// Give raw backend regression fixtures the same exact numeric leaves as the production runtime.
pub fn xa_air_rt_link_fixture(user: Val) -> Val {
    let rt = xa_air_rt_full_mod_and_lbl_map("x86-64");
    let fns = xa_air_mod_funcs(head(rt));
    let maps = xa_air_rt_shake_build_rt_maps(fns, HashMap::new(), HashMap::new(), None);
    let roots = xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(user), None);
    let live = xa_air_rt_shake_worklist(roots, HashMap::new(), nth(1, maps), head(maps));
    let kept = xa_air_l_fix_effects_opts(xa_air_rt_shake_filter_fns(fns, live, None), true);
    cons(
        xa_air_mk_mod(
            xa_air_mod_name(user),
            xa_air_mod_data(user),
            xa_append_fast(xa_air_mod_funcs(user), kept),
            xa_air_mod_attrs(user)
        ),
        tail(rt)
    )
}

/// Builds a name -> t membership map over raw (routine ...) forms (stands in for lowered-function lookups).
pub fn xa_air_rt_rform_names_map(rforms: Val, m: Val) -> Val {
    if rforms.is_none() {
        m
    } else {
        let nm = xa_air_rt_routine_name(head(rforms));
        xa_air_rt_rform_names_map(tail(rforms), (if stringp(nm) { xa_sb_put(nm, true, m) } else { m }))
    }
}

/// Returns one lowered function's distinct builtin-closure labels in first-occurrence order (per-function slice
/// of `xa-air-rt-collect-fns-bclos`, so parallel workers can scan their own functions).
pub fn xa_air_rt_fn_bclo_list(fn_: Val, tbl: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    reverse(tail(xa_air_rt_collect_blks_bclos(blks, 0, xa_air_v_nblks(blks), tbl, HashMap::new(), None)))
}

/// Per-function builtin-closure label lists for a lowered function list (module order).
pub fn xa_air_rt_fns_bclo_lists(fns: Val, tbl: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_rt_fns_bclo_lists(tail(fns), tbl, cons(xa_air_rt_fn_bclo_list(head(fns), tbl), acc))
    }
}

/// Appends the not-yet-seen labels of one ordered label list onto a (seen . acc-rev) accumulator pair.
pub fn xa_air_rt_merge_bclo_list(xs: Val, seen: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(seen, acc)
    } else if al_truthy(&(xa_sb_has_p(head(xs), seen))) {
        xa_air_rt_merge_bclo_list(tail(xs), seen, acc)
    } else {
        xa_air_rt_merge_bclo_list(tail(xs), xa_sb_put(head(xs), true, seen), cons(head(xs), acc))
    }
}

/// Folds per-function builtin-closure lists (in module function order) into a global (seen . acc-rev) pair,
/// matching a sequential `xa-air-rt-collect-fns-bclos` scan of the same functions.
pub fn xa_air_rt_merge_fn_bclo_lists(lists: Val, seen: Val, acc: Val) -> Val {
    if lists.is_none() {
        cons(seen, acc)
    } else {
        let m = xa_air_rt_merge_bclo_list(head(lists), seen, acc);
        xa_air_rt_merge_fn_bclo_lists(tail(lists), head(m), tail(m))
    }
}

/// Same result as `xa-air-rt-collect-bclo-refs` for a runtime module whose functions were scanned per function
/// (`fn-lists`, module order) instead of materialized: then data, `cmod` data and `cmod` quotes are scanned.
pub fn xa_air_rt_bclo_refs_from_fn_lists(fn_lists: Val, data: Val, cmod: Val, tbl: Val) -> Val {
    let r0 = xa_air_rt_merge_fn_bclo_lists(fn_lists, HashMap::new(), None);
    let r1 = xa_air_rt_scan_sexp_bclos(data, tbl, head(r0), tail(r0));
    let r2 = if cmod.is_none() {
        r1
    } else {
        xa_air_rt_scan_sexp_bclos(xa_cmod_xcmdata(cmod), tbl, head(r1), tail(r1))
    };
    let r3 = if cmod.is_none() {
        r2
    } else {
        xa_air_rt_scan_sexp_bclos(xa_cmod_xcmquos(cmod), tbl, head(r2), tail(r2))
    };
    reverse(tail(r3))
}

/// Pre-shakes and lowers the portable runtime from a user AIR module's references with explicit link mode.
pub fn xa_air_rt_shaken_mod_and_lbl_map_mode(target: Val, user_lmod: Val, extra_roots: Val, fix_eff_p: Val, link_mode: Val) -> Val {
    let u_refs = if user_lmod.is_none() {
        None
    } else {
        xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(user_lmod), None)
    };
    xa_air_rt_shaken_mod_from_refs_mode(target, u_refs, extra_roots, fix_eff_p, link_mode)
}

/// Pre-shakes and lowers the portable runtime from a user AIR module's references with optional effect fixup.
pub fn xa_air_rt_shaken_mod_and_lbl_map_opts(target: Val, user_lmod: Val, extra_roots: Val, fix_eff_p: Val) -> Val {
    xa_air_rt_shaken_mod_and_lbl_map_mode(target, user_lmod, extra_roots, fix_eff_p, None)
}

/// Pre-shakes and lowers the portable runtime (without effect fixup) together with its full label map.
pub fn xa_air_rt_shaken_mod_and_lbl_map(target: Val, user_lmod: Val, extra_roots: Val) -> Val {
    xa_air_rt_shaken_mod_and_lbl_map_opts(target, user_lmod, extra_roots, None)
}

/// Returns only the pre-shaken lowered AIR runtime module for a user program and extra roots.
pub fn xa_air_rt_shaken_mod(target: Val, user_lmod: Val, extra_roots: Val) -> Val {
    head(xa_air_rt_shaken_mod_and_lbl_map_opts(target, user_lmod, extra_roots, None))
}

/// Deduplicates runtime symbol names while preserving stable export order for the JIT symbol table.
pub fn xa_air_rt_jit_syms_dedup(xs: Val, seen: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let s = head(xs);
        if (stringp(s) && (xa_sb_get(s, seen)).is_none()) {
            xa_air_rt_jit_syms_dedup(tail(xs), xa_sb_put(s, true, seen), cons(s, acc))
        } else {
            xa_air_rt_jit_syms_dedup(tail(xs), seen, acc)
        }
    }
}

/// Emits rt_tail_guard_chk, the standalone return-value check of the x86-64 tail guard: rax = return value
/// (preserved), r11 = guard code (0..21); clears gs:224 (MV marker) and clobbers only r10/r11.
// local
fn xa_air_rt_emit_tail_guard_chk_x64_onto(acc: Val) -> Val {
    xa_asm(
        acc,
        label("rt_tail_guard_chk"),
        mov_gsi64(224, 0),
        cmp_ri(11, 0),
        jcc("e", ".Lrt_tg_ok"),
        cmp_ri(11, 1),
        jcc("ne", ".Lrt_tg_c6"),
        test_ri(0, 7),
        jcc("e", ".Lrt_tg_ok"),
        mov_rr(7, 0),
        mov_rr(6, 0),
        jmp("rt_err_i64_val"),
        label(".Lrt_tg_c6"),
        cmp_ri(11, 6),
        jcc("ne", ".Lrt_tg_c17"),
        cmp_ri(0, 7),
        jcc("e", ".Lrt_tg_ok"),
        mov_rr(10, 0),
        and_ri(10, 7),
        cmp_ri(10, 1),
        jcc("e", ".Lrt_tg_ok"),
        jmp("rt_err_type"),
        label(".Lrt_tg_c17"),
        cmp_ri(11, 17),
        jcc("ne", ".Lrt_tg_c7"),
        mov_rr(10, 0),
        and_ri(10, 7),
        cmp_ri(10, 0),
        jcc("e", ".Lrt_tg_ok"),
        cmp_ri(10, 6),
        jcc("e", ".Lrt_tg_ok"),
        cmp_ri(10, 5),
        jcc("ne", "rt_err_type"),
        mov_rm(10, 0, -5),
        and_ri(10, 248),
        cmp_ri(10, 216),
        jcc("e", ".Lrt_tg_ok"),
        jmp("rt_err_type"),
        label(".Lrt_tg_c7"),
        cmp_ri(11, 7),
        jcc("ne", ".Lrt_tg_tags"),
        mov_rr(10, 0),
        and_ri(10, 7),
        cmp_ri(10, 5),
        jcc("ne", "rt_err_type"),
        mov_rm(10, 0, -5),
        and_ri(10, 248),
        cmp_ri(10, 104),
        jcc("e", ".Lrt_tg_ok"),
        cmp_ri(10, 120),
        jcc("e", ".Lrt_tg_ok"),
        cmp_ri(10, 152),
        jcc("e", ".Lrt_tg_ok"),
        jmp("rt_err_type"),
        label(".Lrt_tg_tags"),
        mov_rr(10, 0),
        and_ri(10, 7),
        cmp_ri(11, 3),
        jcc("ne", ".Lrt_tg_t4"),
        cmp_ri(10, 2),
        jcc("e", ".Lrt_tg_ok"),
        jmp("rt_err_type"),
        label(".Lrt_tg_t4"),
        cmp_ri(11, 4),
        jcc("ne", ".Lrt_tg_t5"),
        cmp_ri(10, 3),
        jcc("e", ".Lrt_tg_ok"),
        jmp("rt_err_type"),
        label(".Lrt_tg_t5"),
        cmp_ri(11, 5),
        jcc("ne", ".Lrt_tg_t9"),
        cmp_ri(10, 1),
        jcc("e", ".Lrt_tg_ok"),
        jmp("rt_err_type"),
        label(".Lrt_tg_t9"),
        cmp_ri(11, 9),
        jcc("ne", ".Lrt_tg_t18"),
        cmp_ri(10, 4),
        jcc("e", ".Lrt_tg_ok"),
        jmp("rt_err_type"),
        label(".Lrt_tg_t18"),
        cmp_ri(11, 18),
        jcc("ne", ".Lrt_tg_sub"),
        cmp_ri(10, 6),
        jcc("e", ".Lrt_tg_ok"),
        jmp("rt_err_type"),
        label(".Lrt_tg_sub"),
        cmp_ri(10, 5),
        jcc("ne", "rt_err_type"),
        mov_rm(10, 0, -5),
        and_ri(10, 248),
        cmp_ri(11, 2),
        jcc("ne", ".Lrt_tg_s8"),
        cmp_ri(10, 216),
        jcc("e", ".Lrt_tg_ok"),
        jmp("rt_err_type"),
        label(".Lrt_tg_s8"),
        cmp_ri(11, 8),
        jcc("ne", ".Lrt_tg_s10"),
        cmp_ri(10, 168),
        jcc("e", ".Lrt_tg_ok"),
        jmp("rt_err_type"),
        label(".Lrt_tg_s10"),
        cmp_ri(11, 10),
        jcc("ne", ".Lrt_tg_s11"),
        cmp_ri(10, 200),
        jcc("e", ".Lrt_tg_ok"),
        jmp("rt_err_type"),
        label(".Lrt_tg_s11"),
        cmp_ri(11, 11),
        jcc("ne", ".Lrt_tg_s12"),
        cmp_ri(10, 72),
        jcc("e", ".Lrt_tg_ok"),
        jmp("rt_err_type"),
        label(".Lrt_tg_s12"),
        cmp_ri(11, 12),
        jcc("ne", ".Lrt_tg_s13"),
        cmp_ri(10, 136),
        jcc("e", ".Lrt_tg_ok"),
        jmp("rt_err_type"),
        label(".Lrt_tg_s13"),
        cmp_ri(11, 13),
        jcc("ne", ".Lrt_tg_s14"),
        cmp_ri(10, 56),
        jcc("e", ".Lrt_tg_ok"),
        jmp("rt_err_type"),
        label(".Lrt_tg_s14"),
        cmp_ri(11, 14),
        jcc("ne", ".Lrt_tg_s15"),
        cmp_ri(10, 88),
        jcc("e", ".Lrt_tg_ok"),
        jmp("rt_err_type"),
        label(".Lrt_tg_s15"),
        cmp_ri(11, 15),
        jcc("ne", ".Lrt_tg_s16"),
        cmp_ri(10, 184),
        jcc("e", ".Lrt_tg_ok"),
        jmp("rt_err_type"),
        label(".Lrt_tg_s16"),
        cmp_ri(11, 16),
        jcc("ne", ".Lrt_tg_s19"),
        cmp_ri(10, 248),
        jcc("e", ".Lrt_tg_ok"),
        jmp("rt_err_type"),
        label(".Lrt_tg_s19"),
        cmp_ri(11, 19),
        jcc("ne", ".Lrt_tg_s20"),
        cmp_ri(10, 176),
        jcc("e", ".Lrt_tg_ok"),
        jmp("rt_err_type"),
        label(".Lrt_tg_s20"),
        cmp_ri(11, 20),
        jcc("ne", ".Lrt_tg_s21"),
        cmp_ri(10, 120),
        jcc("e", ".Lrt_tg_ok"),
        jmp("rt_err_type"),
        label(".Lrt_tg_s21"),
        cmp_ri(11, 21),
        jcc("ne", ".Lrt_tg_s22"),
        cmp_ri(10, 152),
        jcc("e", ".Lrt_tg_ok"),
        jmp("rt_err_type"),
        label(".Lrt_tg_s22"),
        cmp_ri(11, 22),
        jcc("ne", ".Lrt_tg_s23"),
        cmp_ri(10, 64),
        jcc("e", ".Lrt_tg_ok"),
        jmp("rt_err_type"),
        label(".Lrt_tg_s23"),
        cmp_ri(11, 23),
        jcc("ne", "rt_err_type"),
        cmp_ri(10, 96),
        jcc("e", ".Lrt_tg_ok"),
        jmp("rt_err_type"),
        label(".Lrt_tg_ok"),
        ret()
    )
}

/// Emits the x86-64 O(1)-stack return-guard and MV-truncation trampoline (`rt_tail_guard`, `rt_tail_guard_ret`,
/// `rt_tail_guard_chk`) onto an xa-asm accumulator.
/// Entry (via jmp after caller epilogue): rdi..r9 = args 0..5, r10 = clo, r11 = target code addr,
/// rax = guard code (0 = MV truncation only, 1..23 = primitive type guard + MV truncation).
/// Pushes at most one 0-GC-slot frame ([rbp-8] = 0, [rbp-16] = 49-bit exact-order guard state):
///   bits  2..23: mask_B  (non-fix guards inner to the most recent fix guard)
///   bit   24   : has_fix (whether code 1 / i64 guard is active)
///   bits 25..48: mask_A  (non-fix guards outer to the most recent fix guard, shifted by 25)
pub fn xa_air_rt_emit_tail_guard_x64_onto(acc: Val) -> Val {
    xa_asm(
        acc,
        label("rt_tail_guard"),
        push(0),
        push(1),
        push(7),
        lea_rip(7, "rt_tail_guard_ret"),
        mov_rm(1, 4, 24),
        cmp_rr(1, 7),
        jcc("ne", ".Lrt_tg_push_new"),
        cmp_ri(0, 0),
        jcc("e", ".Lrt_tg_go"),
        cmp_ri(0, 1),
        jcc("ne", ".Lrt_tg_upd_b"),
        mov_rm(1, 4, 32),
        mov_rr(7, 1),
        and_ri(7, 16777212),
        shl_ri(7, 25),
        and_ri(1, -16777216),
        or_rr(1, 7),
        or_ri(1, 16777216),
        mov_mr(4, 32, 1),
        jmp(".Lrt_tg_go"),
        label(".Lrt_tg_upd_b"),
        mov_rr(1, 0),
        mov_ri(7, 1),
        shl_rcl(7),
        mov_rm(1, 4, 32),
        or_rr(1, 7),
        mov_mr(4, 32, 1),
        label(".Lrt_tg_go"),
        pop(7),
        pop(1),
        pop(0),
        jmp_r(11),
        label(".Lrt_tg_push_new"),
        cmp_ri(0, 0),
        jcc("e", ".Lrt_tg_push"),
        cmp_ri(0, 1),
        jcc("ne", ".Lrt_tg_init_b"),
        mov_ri(0, 16777216),
        jmp(".Lrt_tg_push"),
        label(".Lrt_tg_init_b"),
        mov_rr(1, 0),
        mov_ri(0, 1),
        shl_rcl(0),
        label(".Lrt_tg_push"),
        pop(7),
        pop(1),
        add_ri(4, 8),
        push(5),
        mov_rr(5, 4),
        push_i(0),
        push(0),
        call_r(11),
        label("rt_tail_guard_ret"),
        mov_rm(11, 5, -16),
        and_ri(11, 16777212),
        call(".Lrt_tg_chk_mask"),
        mov_rm(11, 5, -16),
        test_ri(11, 16777216),
        jcc("e", ".Lrt_tg_p3"),
        mov_ri(11, 1),
        call("rt_tail_guard_chk"),
        label(".Lrt_tg_p3"),
        mov_rm(11, 5, -16),
        shr_ri(11, 25),
        call(".Lrt_tg_chk_mask"),
        mov_gsi64(224, 0),
        mov_rr(4, 5),
        pop(5),
        ret(),
        label(".Lrt_tg_chk_mask"),
        cmp_ri(11, 0),
        jcc("e", ".Lrt_tg_cm_done"),
        push(11),
        bsf_rr(11, 11),
        call("rt_tail_guard_chk"),
        pop(11),
        lea_rm(10, 11, -1),
        and_rr(11, 10),
        jmp(".Lrt_tg_chk_mask"),
        label(".Lrt_tg_cm_done"),
        ret(),
        xa_air_rt_emit_tail_guard_chk_x64_onto
    )
}

/// Raw-pointer FD builtins (`sys-fd-read-ptr`, `sys-fd-read-exact-ptr`, `sys-fd-write-ptr`, which need `io` + `ffi`):
/// their entry routines and builtin closures.
pub fn xa_air_rt_raw_fd_ptr_sym_p(s: Val) -> Val {
    (
        (s == "rt_b_sys_fd_read_ptr") ||
        (
            (s == "rt_b_sys_fd_read_exact_ptr") ||
            (
                (s == "rt_b_sys_fd_write_ptr") ||
                (
                    (s == "rt_clo_sys_fd_read_ptr") ||
                    ((s == "rt_clo_sys_fd_read_exact_ptr") || (s == "rt_clo_sys_fd_write_ptr"))
                )
            )
        )
    )
}

/// Predicate excluding --lib/PAL/FFI routines from the static zero-libc ELF64 JIT symbol table. JIT units, Tier-1
/// sandboxes included, are never granted `ffi`, so nothing that touches raw memory is linkable from one: `rt_ffi_*`,
/// the in-place `rt_fbip_ffi_*`, the `rt_clo_ffi_*` builtin closures and the raw-pointer `sys-fd-*-ptr` symbols.
pub fn xa_air_rt_jit_skip_key_p(s: Val) -> Val {
    if stringp(s) {
        if ((s.len() >= 7) &&
                ((&s[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_lib_")) {
            true
        } else {
            if ((s.len() >= 7) &&
                    ((&s[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_pal_")) {
                true
            } else {
                if ((s.len() >= 7) &&
                        ((&s[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_ffi_")) {
                    true
                } else {
                    if ((s.len() >= 12) &&
                            ((&s[0..12] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_fbip_ffi_")) {
                        true
                    } else {
                        if ((s.len() >= 11) &&
                                ((&s[0..11] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_clo_ffi_")) {
                            true
                        } else {
                            al_or(xa_air_rt_raw_fd_ptr_sym_p(s), || (s == "rt_init_main_tc"))
                        }
                    }
                }
            }
        }
    } else {
        None
    }
}

/// Tail-recursively filters out --lib/PAL/FFI symbols from the static JIT symbol list.
pub fn xa_air_rt_jit_filter_keys(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let x = head(xs);
        xa_air_rt_jit_filter_keys(tail(xs), (if al_truthy(&(xa_air_rt_jit_skip_key_p(x))) { acc } else { cons(x, acc) }))
    }
}

/// Builds the complete exported JIT symbol list (runtime functions, trampolines, BSS globals, and rt_clo_* closures);
/// every source passes the skip filter, so no hand-assembled leaf or RW global in a raw-memory namespace is exported.
pub fn xa_air_rt_jit_syms_from(lmap: Val) -> Val {
    let bclo = xa_air_rt_bclo_table();
    let tramps = vec![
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
    let globals = vec![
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
    let all = xa_append_fast(map_keys(lmap), xa_append_fast(tramps, xa_append_fast(globals, map_keys(bclo))));
    xa_air_rt_jit_syms_dedup(xa_air_rt_jit_filter_keys(all, None), HashMap::new(), None)
}

/// Returns the full deduplicated JIT runtime symbol table derived from the full merged label map.
pub fn xa_air_rt_jit_syms() -> Val {
    xa_air_rt_jit_syms_from(xa_air_rt_full_fn_lbl_map())
}

/// Exclude closed-entry x64 routines from the JIT address table; only guarded runtime callers may reach them.
pub fn xa_air_rt_jit_syms_x64(lmap: Val, p: Val) -> Val {
    xa_air_rt_jit_drop_fpre(xa_air_rt_jit_syms_from(lmap), p, None)
}

/// Preserve export ordering while omitting entries that depend on an incoming feature proof.
// local
fn xa_air_rt_jit_drop_fpre(names: Val, p: Val, rev: Val) -> Val {
    if names.is_none() {
        reverse(rev)
    } else {
        let nm = head(names);
        xa_air_rt_jit_drop_fpre(tail(names), p, (if al_truthy(&(xa_sb_get_val(nm, p))) { rev } else { cons(nm, rev) }))
    }
}

/// Tests whether a symbol references any JIT or sandbox runtime entry point or closure.
pub fn xa_air_rt_jit_ref_p(sym_2: Val) -> Val {
    (
        (sym_2 == "rt_b_xa_jit_call") ||
        (
            (sym_2 == "rt_b_xa_jit_sandbox") ||
            (
                (sym_2 == "rt_b_xa_jit_sandbox_stats") ||
                (
                    (sym_2 == "rt_b_xa_jit_sandbox_isolated") ||
                    (
                        (sym_2 == "rt_build_jit_symalist") ||
                        (
                            (sym_2 == "rt_clo_xa_jit_call") ||
                            (
                                (sym_2 == "rt_clo_xa_jit_sandbox") ||
                                ((sym_2 == "rt_clo_xa_jit_sandbox_stats") || (sym_2 == "rt_clo_xa_jit_sandbox_isolated"))
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Reports whether any symbol in a reference list invokes JIT or sandbox runtime support.
pub fn xa_air_rt_any_jit_ref_p(refs: Val) -> Val {
    if refs.is_none() {
        None
    } else if al_truthy(&(xa_air_rt_jit_ref_p(head(refs)))) {
        true
    } else {
        xa_air_rt_any_jit_ref_p(tail(refs))
    }
}

/// Tests whether a compiled module defines a JIT compiler entry function (xa-jit-compile*).
pub fn xa_air_rt_jit_fn_name_p(nm: Val) -> Val {
    (
        (nm == "xa-jit-compile") ||
        (
            (nm == "xa-jit-compile-sandbox") ||
            ((nm == "xa_jit_compile") || (nm == "xa_jit_compile_sandbox"))
        )
    )
}

/// Reports whether any function in a module is a JIT compiler entry point.
pub fn xa_air_rt_any_jit_fn_p(fns: Val) -> Val {
    if fns.is_none() {
        None
    } else if al_truthy(&(xa_air_rt_jit_fn_name_p(xa_air_fn_name(head(fns))))) {
        true
    } else {
        xa_air_rt_any_jit_fn_p(tail(fns))
    }
}

/// Determines whether a lowered module requires the full JIT symbol table and unshaken runtime exports.
pub fn xa_air_rt_mod_uses_jit_p(lmod: Val) -> Val {
    if lmod.is_none() {
        None
    } else {
        al_or(
            xa_air_rt_any_jit_fn_p(xa_air_mod_funcs(lmod)),
            || al_or(
                xa_air_rt_any_jit_ref_p(xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(lmod), None)),
                || xa_air_rt_any_jit_ref_p(xa_air_rt_collect_bclo_refs(lmod, None))
            )
        )
    }
}

/// Filters candidate JIT symbol names to those actually defined in the linked symbol map.
pub fn xa_air_rt_filter_defined_syms(syms: Val, def_map: Val, acc: Val) -> Val {
    if syms.is_none() {
        reverse(acc)
    } else {
        let s = head(syms);
        xa_air_rt_filter_defined_syms(tail(syms), def_map, (if (xa_sb_get(s, def_map)).is_none() { acc } else { cons(s, acc) }))
    }
}

/// Builds a name-presence map from a list of AIR functions for subset parity assertions.
pub fn xa_air_rt_fn_names_map(fns: Val, m: Val) -> Val {
    if fns.is_none() {
        m
    } else {
        xa_air_rt_fn_names_map(tail(fns), xa_sb_put(xa_air_fn_name(head(fns)), true, m))
    }
}

/// Checks that every function in a list is present in a target name map.
pub fn xa_air_rt_fn_subset_p(fns: Val, target_m: Val) -> Val {
    if fns.is_none() {
        true
    } else if (xa_sb_get(xa_air_fn_name(head(fns)), target_m)).is_none() {
        None
    } else {
        xa_air_rt_fn_subset_p(tail(fns), target_m)
    }
}

/// True when IR instructions a, b are `(15 r lbl)` (lea-rip) then `(71 360 r)`: lbl becomes the gs:[360] landing pad
/// that rt_sb_longjmp jumps to.
pub fn xa_air_rt_m4b_pad_pair_p(a: Val, b: Val) -> Val {
    (
        pairp(a) &&
        (
            pairp(b) &&
            ((head(a) == 15) && ((head(b) == 71) && ((nth(1, b) == 360) && (nth(2, b) == nth(1, a)))))
        )
    )
}

/// Collects, in order, every rt_sb_longjmp landing-pad label the M4b x86-64 trampoline IR xs publishes in gs:[360].
pub fn xa_air_rt_m4b_unwind_pads(xs: Val, acc: Val) -> Val {
    if (xs.is_none() || tail(xs).is_none()) {
        reverse(acc)
    } else if al_truthy(&(xa_air_rt_m4b_pad_pair_p(head(xs), head(tail(xs))))) {
        xa_air_rt_m4b_unwind_pads(tail(tail(xs)), cons(nth(2, head(xs)), acc))
    } else {
        xa_air_rt_m4b_unwind_pads(tail(xs), acc)
    }
}

/// Returns the IR instructions after the label `(0 lbl)` in xs, or nil when xs never defines lbl.
pub fn xa_air_rt_m4b_after_label(xs: Val, lbl: Val) -> Val {
    if xs.is_none() {
        None
    } else if (pairp(head(xs)) && (head(head(xs)) == 0) && (nth(1, head(xs)) == lbl)) {
        tail(xs)
    } else {
        xa_air_rt_m4b_after_label(tail(xs), lbl)
    }
}

/// True when the straight-line prefix xs of a landing pad (up to its first label, branch, call, ret or jmp-r) reloads
/// each GC-root callee-saved register rbx/r14/r15 from an rbp frame slot (`(2 reg 5 off)`) and keeps it; flags r3/r14/r15
/// record the reloads seen so far, and a later mov-rr / mov-ri / gs load into that register clears its flag.
pub fn xa_air_rt_m4b_pad_reloads_p(xs: Val, r3: Val, r14: Val, r15: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { -1 });
        let stop = ((op == 0) || ((op == 5) || ((op == 7) || ((op == 9) || ((op == 21) || (op == 60))))));
        let ld = ((op == 2) && (nth(2, ins) == 5));
        let wr = ((op == 1) || ((op == 4) || (op == 70)));
        let dst = (if (al_truthy(&(ld)) || al_truthy(&(wr))) { nth(1, ins) } else { -1 });
        if al_truthy(&(stop)) {
            (if al_truthy(&(r3)) { (if al_truthy(&(r14)) { r15 } else { None }) } else { None })
        } else {
            xa_air_rt_m4b_pad_reloads_p(tail(xs), (if (dst == 3) { ld } else { r3 }), (if (dst == 14) { ld } else { r14 }), (if (dst == 15) { ld } else { r15 }))
        }
    }
}

/// Returns the landing pads in lbls whose straight-line prefix in the trampoline IR ir reaches a call (or any branch)
/// before reloading rbx/r14/r15 from the counted frame. rt_sb_longjmp restores the entry-time TC+376..392 copies,
/// which no GC updates, and rt_gc_entry pushes those registers as roots.
pub fn xa_air_rt_m4b_stale_pads(ir: Val, lbls: Val, acc: Val) -> Val {
    if lbls.is_none() {
        reverse(acc)
    } else {
        xa_air_rt_m4b_stale_pads(ir, tail(lbls), if al_truthy(&(xa_air_rt_m4b_pad_reloads_p(xa_air_rt_m4b_after_label(ir, head(lbls)), None, None, None))) {
            acc
        } else {
            cons(head(lbls), acc)
        })
    }
}

/// True when the string s is an element of the list xs.
pub fn xa_air_rt_m4b_str_in_p(s: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(xs) == s) {
        true
    } else {
        xa_air_rt_m4b_str_in_p(s, tail(xs))
    }
}

/// Verifies the full M4b merged runtime on x86-64 and aarch64, label-map parity, pre-shaken vs post-shaken soundness,
/// that every x86-64 rt_sb_longjmp landing pad reloads its GC-updated rbx/r14/r15 before any call, that the JIT
/// symbol list exports no raw-memory, --lib or PAL symbol, and that the BMI2 probe matches its ALIEN_NO_BMI2 key.
pub fn xa_air_rt_m4b_selftest() -> Val {
    let m_x64 = xa_air_rt_full_mod("x86-64");
    let m_a64 = xa_air_rt_full_mod("aarch64");
    let vx64 = xa_air_verify_mod_opts(m_x64, true);
    let va64 = xa_air_verify_mod_opts(m_a64, true);
    let e0 = if al_truthy(&(head(vx64))) {
        None
    } else {
        cons(concat("x64 full verify failed: ", (nth(1, vx64)).to_string()), None)
    };
    let e1 = if al_truthy(&(head(va64))) {
        e0
    } else {
        cons(concat("a64 full verify failed: ", (nth(1, va64)).to_string()), e0)
    };
    let lmap = xa_air_rt_full_fn_lbl_map();
    let lowered_lmap = xa_air_rt_add_tramp_lbls(xa_air_rt_build_fn_lbl_loop(xa_air_mod_funcs(m_x64), HashMap::new()));
    let e2 = if ((lmap == lowered_lmap) &&
            (tail(xa_sb_get("rt_b_sha256", lmap)) == vec!["rt_b_sha256", None, 1]) &&
            (tail(xa_sb_get("rt_b_hmac_sha256", lmap)) == vec!["rt_b_hmac_sha256", None, 2]) &&
            (tail(xa_sb_get("rt_b_funcall", lmap)) == vec!["rt_b_funcall", None, -1]) &&
            (tail(xa_sb_get("rt_b_apply", lmap)) == vec!["rt_b_apply", None, -1]) &&
            (tail(xa_sb_get("rt_b_xa_jit_sandbox", lmap)) == vec!["rt_b_xa_jit_sandbox", None, -1]) &&
            (tail(xa_sb_get("rt_clone_thread", lmap)) == vec!["rt_clone_thread", None, 4]) &&
            (tail(xa_sb_get("rt_jit_invoke_tramp", lmap)) == vec!["rt_jit_invoke_tramp", None, 7]) &&
            (tail(xa_sb_get("rt_call_clo_vec", lmap)) == vec!["rt_call_clo_vec", None, 2]) &&
            (tail(xa_sb_get("rt_lib_run_init_on_tc", lmap)) == vec!["rt_lib_run_init_on_tc", None, 1]) &&
            (tail(xa_sb_get("xa_init_program", lmap)) == vec!["xa_init_program", None, 0]) &&
            (tail(xa_sb_get("rt_aead_hw_probe", lmap)) == vec!["rt_aead_hw_probe", None, 1]) &&
            (tail(xa_sb_get("rt_aead_aes128_ecb_hw", lmap)) == vec!["rt_aead_aes128_ecb_hw", None, 1]) &&
            (tail(xa_sb_get("rt_aead_aes128_gcm_hw", lmap)) == vec!["rt_aead_aes128_gcm_hw", None, 1]) &&
            (tail(xa_sb_get("rt_aead_aes256_gcm_hw", lmap)) == vec!["rt_aead_aes256_gcm_hw", None, 1]) &&
            (tail(xa_sb_get("rt_aead_chacha20_avx2", lmap)) == vec!["rt_aead_chacha20_avx2", None, 1])) {
        e1
    } else {
        cons("full fn-lbl-map check failed", e1)
    };
    let shk_x64 = xa_air_rt_shake_mod(None, m_x64, None);
    let shk_pr_x64 = xa_air_rt_shaken_mod_and_lbl_map_opts("x86-64", None, None, true);
    let shkn_x64 = head(shk_pr_x64);
    let shk_a64 = xa_air_rt_shake_mod(None, m_a64, None);
    let shkn_a64 = head(xa_air_rt_shaken_mod_and_lbl_map_opts("aarch64", None, None, true));
    let vshk_x64 = xa_air_verify_mod_opts(shkn_x64, true);
    let vshk_a64 = xa_air_verify_mod_opts(shkn_a64, true);
    let e3 = if (al_truthy(&(head(vshk_x64))) &&
            al_truthy(&(head(vshk_a64))) &&
            (tail(shk_pr_x64) == lmap) &&
            al_truthy(&(xa_air_rt_fn_subset_p(xa_air_mod_funcs(shk_x64), xa_air_rt_fn_names_map(xa_air_mod_funcs(shkn_x64), HashMap::new())))) &&
            al_truthy(&(xa_air_rt_fn_subset_p(xa_air_mod_funcs(shk_a64), xa_air_rt_fn_names_map(xa_air_mod_funcs(shkn_a64), HashMap::new()))))) {
        e2
    } else {
        cons("shaken-mod parity/verify failed", e2)
    };
    let tramp_ir = xa_air_m4b_trampoline_ir();
    let pads = xa_air_rt_m4b_unwind_pads(tramp_ir, None);
    let stale = xa_air_rt_m4b_stale_pads(tramp_ir, pads, None);
    let e4 = (if (!(al_truthy(&(xa_air_rt_m4b_str_in_p("rt_sb_catch", pads))) &&
        al_truthy(&(xa_air_rt_m4b_str_in_p("rt_try_catch", pads))))) { cons(concat("m4b unwind landing pads not found: ", pads.to_string()), e3) } else { (if stale.is_none() { e3 } else { cons(concat("m4b unwind landing pads use stale TC+376..392 rbx/r14/r15: ", stale.to_string()), e3) }) });
    let leaks = xa_air_rt_jit_raw_leaks(xa_air_rt_jit_syms_from(lmap), None);
    let e5a = if leaks.is_none() {
        e4
    } else {
        cons(concat("rt_jit_symtab exports raw-memory/--lib/PAL symbols: ", leaks.to_string()), e4)
    };
    let probe = vec![
        "rt_b_sys_fd_pread_ptr",
        "rt_clo_sys_fd_writev_ptr",
        "rt_clo_pal_mmap",
        "rt_fbip_lib_init",
        "rt_w1x_ffi_peek",
        "rt_b_sys_fd_read",
        "rt_w1s_mmap_anon",
        "rt_calibrate_ptr"
    ];
    let plk = xa_air_rt_jit_raw_leaks(probe, None);
    let e5 = if (plk == vec![
            "rt_b_sys_fd_pread_ptr",
            "rt_clo_sys_fd_writev_ptr",
            "rt_clo_pal_mmap",
            "rt_fbip_lib_init",
            "rt_w1x_ffi_peek"
        ]) {
        e5a
    } else {
        cons(concat("xa-air-rt-jit-raw-leaks misses Phase 23 raw-symbol shapes: ", plk.to_string()), e5a)
    };
    let bkey = xa_rt_bmi2_probe_key(xa_rt_ffi_bmi2_x64_ir(), 0, None, 0);
    let e6 = if (bkey == "ALIEN_NO_BMI2=") {
        e5
    } else {
        cons(concat("rt_ffi_bmi2_probe env key is not ALIEN_NO_BMI2=: ", bkey.to_string()), e5)
    };
    if e6.is_none() {
        vec![true, "xa-air-rt-m4b-selftest", xa_list_len(xa_air_mod_funcs(m_x64))]
    } else {
        vec![None, "xa-air-rt-m4b-selftest", reverse(e6)]
    }
}

/// JIT-exported names (in order) that `xa-air-rt-jit-raw-leak-p` flags; nil when `rt_jit_symtab` is clean.
pub fn xa_air_rt_jit_raw_leaks(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let s = head(xs);
        xa_air_rt_jit_raw_leaks(tail(xs), (if al_truthy(&(xa_air_rt_jit_raw_leak_p(s))) { cons(s, acc) } else { acc }))
    }
}

/// Whether JIT-exported name `s` reaches raw-memory, --lib or PAL code: a skip-listed name, any name containing the
/// `_ffi_`, `_pal_` or `_lib_` marker (escaped namespaces such as `rt_fbip_ffi_*` or `rt_clo_pal_*` carry them too), or
/// any raw-pointer FD routine or closure `rt_{b,clo}_sys_fd_*_ptr` (the Phase 23 opus_r16 jit_symtab scan's pattern).
pub fn xa_air_rt_jit_raw_leak_p(s: Val) -> Val {
    al_or(
        xa_air_rt_jit_skip_key_p(s),
        || (
            stringp(s) &&
            (
                (string_find(s, "_ffi_", 0) >= 0) ||
                (
                    (string_find(s, "_pal_", 0) >= 0) ||
                    (
                        (string_find(s, "_lib_", 0) >= 0) ||
                        (
                            ((string_find(s, "rt_b_sys_fd_", 0) == 0) || (string_find(s, "rt_clo_sys_fd_", 0) == 0)) &&
                            (
                                (s.len() >= 4) &&
                                ((&s[al_wrap((s.len() - 4))..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "_ptr")
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Asserts that every GC/allocator routine carries noguard and never declares a GC-traced val SSA slot.
pub fn xa_air_rt_check_gc_nogc_slots(fns: Val, names: Val, errs: Val) -> Val {
    if names.is_none() {
        errs
    } else {
        let nm = head(names);
        let fn_ = xa_air_rt_find_fn(fns, nm);
        if fn_.is_none() {
            xa_air_rt_check_gc_nogc_slots(fns, tail(names), cons(concat("missing GC fn: ", nm), errs))
        } else {
            let has_val = xa_air_rt_valtbl_has_val_p(xa_air_fn_valord(fn_), xa_air_fn_valtbl(fn_));
            let has_ng = xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "noguard");
            let e1 = if al_truthy(&(has_val)) {
                cons(concat("GC fn uses val type (N>0): ", nm), errs)
            } else {
                errs
            };
            let e2 = (if al_truthy(&(has_ng)) { e1 } else { cons(concat("GC fn missing noguard: ", nm), e1) });
            xa_air_rt_check_gc_nogc_slots(fns, tail(names), e2)
        }
    }
}

/// Finds a lowered AIR function by exact string name in a module's function list.
pub fn xa_air_rt_find_fn(fns: Val, nm: Val) -> Val {
    if fns.is_none() {
        None
    } else if (xa_air_fn_name(head(fns)) == nm) {
        head(fns)
    } else {
        xa_air_rt_find_fn(tail(fns), nm)
    }
}

/// Checks whether a lowered function's SSA value table contains any GC-traced "val"-typed slot.
pub fn xa_air_rt_valtbl_has_val_p(vord: Val, valtbl: Val) -> Val {
    if vord.is_none() {
        None
    } else {
        let e = xa_sb_get(head(vord), valtbl);
        let ty = (if e.is_none() { None } else { nth(1, tail(e)) });
        if (stringp(ty) && (ty == "val")) {
            true
        } else {
            xa_air_rt_valtbl_has_val_p(tail(vord), valtbl)
        }
    }
}

/// Checks whether any instruction in a block issues a direct call to a named target routine.
pub fn xa_air_rt_insts_call_p(insts: Val, i: Val, n: Val, target: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins);
        let args = xa_air_inst_args(ins);
        if ((op == "call") && pairp(args) && (head(args) == vec![sym("imm-sym"), target])) {
            true
        } else {
            xa_air_rt_insts_call_p(insts, al_wrap((i + 1)), n, target)
        }
    }
}

/// Checks whether any block in a function calls or tailcalls a named target routine.
pub fn xa_air_rt_blks_call_p(blocks: Val, b: Val, nb: Val, target: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = xa_air_v_blk_at(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        if (al_truthy(&(xa_air_rt_insts_call_p(insts, 0, xa_air_v_ninsts(insts), target))) ||
            ((!tm.is_none()) &&
                (xa_air_term_op(tm) == "tailcall") &&
                pairp(targs) &&
                (head(targs) == vec![sym("imm-sym"), target]))) {
            true
        } else {
            xa_air_rt_blks_call_p(blocks, al_wrap((b + 1)), nb, target)
        }
    }
}

/// Reports whether a lowered AIR function directly calls or tailcalls a given target symbol.
pub fn xa_air_rt_fn_calls_p(fn_: Val, target: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    xa_air_rt_blks_call_p(blocks, 0, xa_air_v_nblks(blocks), target)
}

/// Returns the first non-void return operand found across a function's basic blocks.
pub fn xa_air_rt_blks_ret_op(blocks: Val, b: Val, nb: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = xa_air_v_blk_at(blocks, b);
        let tm = xa_air_blk_term(blk);
        let targs = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        if ((!tm.is_none()) && (xa_air_term_op(tm) == "ret") && pairp(targs)) {
            head(targs)
        } else {
            xa_air_rt_blks_ret_op(blocks, al_wrap((b + 1)), nb)
        }
    }
}

/// Extracts the return operand of a single-return test function for selftest assertions.
pub fn xa_air_rt_fn_ret_op(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    xa_air_rt_blks_ret_op(blocks, 0, xa_air_v_nblks(blocks))
}

/// Selftest probe: lowers a one-routine module returning (arch-id) for the named target descriptor and reports
/// whether it folded to the constant want (1 for AArch64 targets, 0 for x86-64).
pub fn xa_air_rt_selftest_arch_td_p(tname: Val, want: Val) -> Val {
    let m = xa_air_rt_lower_mod_groups(
        "m4b_arch_td",
        xa_tgt_lookup(tname),
        None,
        vec![
            vec![
                vec![
                    sym("routine"),
                    "f_arch_td",
                    None,
                    sym("->"),
                    vec![sym("i64")],
                    vec![sym("ret"), vec![sym("arch-id")]]
                ]
            ]
        ]
    );
    let f = xa_air_rt_find_fn(xa_air_mod_funcs(m), "f_arch_td");
    ((!f.is_none()) && (xa_air_rt_fn_ret_op(f) == vec![sym("imm-i"), want]))
}

/// Selftest group: verifies both core modules, their x86-64 print/parse roundtrip, the noguard GC slot
/// invariant and the function-label map entries; returns the reversed error list.
// local
fn xa_air_rt_selftest_core_checks(m_x64: Val, m_a64: Val) -> Val {
    let vx64 = xa_air_verify_mod_opts(m_x64, true);
    let va64 = xa_air_verify_mod_opts(m_a64, true);
    let e0 = if al_truthy(&(head(vx64))) {
        None
    } else {
        cons(concat("x64 verify failed: ", (nth(1, vx64)).to_string()), None)
    };
    let e1 = if al_truthy(&(head(va64))) {
        e0
    } else {
        cons(concat("a64 verify failed: ", (nth(1, va64)).to_string()), e0)
    };
    let px64 = xa_air_parse_str(xa_air_print_mod(m_x64));
    let e2 = if al_truthy(&(head(px64))) {
        e1
    } else {
        cons(concat("x64 print/parse failed: ", tail(px64).to_string()), e1)
    };
    let e3 = xa_air_rt_check_gc_nogc_slots(xa_air_mod_funcs(m_x64), vec![
        "rt_alloc",
        "rt_alloc_slow",
        "rt_gc_copy",
        "rt_gc_scan_range",
        "rt_gc_scan_obj",
        "rt_gc_sweep_syms",
        "rt_gc_run",
        "rt_gc_grow_for"
    ], e2);
    let lmap = xa_air_rt_core_fn_lbl_map();
    let e4 = if ((tail(xa_sb_get("rt_b_cons", lmap)) == vec!["rt_b_cons", None, 2]) &&
            (tail(xa_sb_get("rt_b_vec", lmap)) == vec!["rt_b_vec", None, -1]) &&
            (tail(xa_sb_get("rt_b_not", lmap)) == vec!["rt_b_not", None, 1]) &&
            (tail(xa_sb_get("rt_intern_buf", lmap)) == vec!["rt_intern_buf", None, 2]) &&
            (tail(xa_sb_get("rt_err_type", lmap)) == vec!["rt_err_type", None, 0])) {
        e3
    } else {
        cons("fn-lbl-map check failed", e3)
    };
    e4
}

/// Selftest group: lowers target-specific impl with break, continue and shadowing for AArch64 and verifies it.
// local
fn xa_air_rt_selftest_impl_check(e4: Val) -> Val {
    let tmod = xa_air_rt_lower_mod(
        "t_impl",
        vec![
            vec![
                sym("routine"),
                "f_impl",
                vec![vec![sym("n"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let"),
                    vec![vec![sym("sum"), sym("i64"), 0], vec![sym("i"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("n")],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                        vec![
                            sym("let"),
                            vec![vec![sym("i"), sym("i64"), 99]],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("i"), 2], vec![sym("continue")]],
                        vec![sym("if"), vec![sym(">"), sym("i"), 5], vec![sym("break")]],
                        vec![
                            sym("impl"),
                            vec![sym("x86-64"), vec![sym("set!"), sym("sum"), vec![sym("+"), sym("sum"), sym("i")]]],
                            vec![
                                sym("aarch64"),
                                vec![sym("set!"), sym("sum"), vec![sym("+"), sym("sum"), vec![sym("*"), sym("i"), 2]]]
                            ],
                            vec![sym("portable"), vec![sym("set!"), sym("sum"), vec![sym("+"), sym("sum"), sym("i")]]]
                        ]
                    ],
                    vec![sym("ret"), sym("sum")]
                ]
            ]
        ],
        "aarch64"
    );
    let vt = xa_air_verify_mod_opts(tmod, true);
    let e5 = if al_truthy(&(head(vt))) {
        e4
    } else {
        cons(concat("t_impl verify failed: ", (nth(1, vt)).to_string()), e4)
    };
    e5
}

/// Selftest group: the rt_gc_grow_for gc_entry and equal-branch set! regressions.
// local
fn xa_air_rt_selftest_grow_eqset(m_x64: Val, m_a64: Val, e5: Val) -> Val {
    let grow_x64 = xa_air_rt_find_fn(xa_air_mod_funcs(m_x64), "rt_gc_grow_for");
    let grow_a64 = xa_air_rt_find_fn(xa_air_mod_funcs(m_a64), "rt_gc_grow_for");
    let e6 = if ((!grow_x64.is_none()) &&
            (!grow_a64.is_none()) &&
            al_truthy(&(xa_air_rt_fn_calls_p(grow_x64, "rt_gc_entry"))) &&
            (!(al_truthy(&(xa_air_rt_fn_calls_p(grow_x64, "rt_gc_run"))))) &&
            al_truthy(&(xa_air_rt_fn_calls_p(grow_a64, "rt_gc_entry"))) &&
            (!(al_truthy(&(xa_air_rt_fn_calls_p(grow_a64, "rt_gc_run")))))) {
        e5
    } else {
        cons("rt_gc_grow_for gc_entry check failed", e5)
    };
    let eqset_mod = xa_air_rt_lower_mod(
        "t_eq_set",
        vec![
            vec![
                sym("routine"),
                "f_eq_set",
                vec![vec![sym("c"), sym("i64")], vec![sym("y"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![
                    sym("let"),
                    vec![vec![sym("x"), sym("i64"), 10]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("c"), 0],
                        vec![sym("set!"), sym("x"), sym("y")],
                        vec![sym("set!"), sym("x"), sym("y")]
                    ],
                    vec![sym("ret"), sym("x")]
                ]
            ]
        ],
        "x86-64"
    );
    let veq = xa_air_verify_mod_opts(eqset_mod, true);
    let eqset_fn = xa_air_rt_find_fn(xa_air_mod_funcs(eqset_mod), "f_eq_set");
    let e7 = if (al_truthy(&(head(veq))) &&
            (!eqset_fn.is_none()) &&
            (xa_air_rt_fn_ret_op(eqset_fn) == vec![sym("var"), "y"])) {
        e6
    } else {
        cons("t_eq_set check failed", e6)
    };
    e7
}

/// Selftest fixture: the M4b Alien-S v2 frontend data form and routines (memory, float, bit, atomic and
/// closure ops) lowered for both targets by xa-air-rt-selftest-m4b-checks.
// local
fn xa_air_rt_selftest_m4b_forms() -> Val {
    vec![
        vec![sym("data"), "d_m4b", "string", "m4b"],
        vec![sym("routine"), "f_arch", None, sym("->"), vec![sym("i64")], vec![sym("ret"), 999]],
        vec![
            sym("routine"),
            "f_mem_jit",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let"),
                vec![vec![sym("p"), sym("ptr"), vec![sym("alloca"), 64]]],
                vec![sym("icache-flush"), vec![sym("ptr->i64"), sym("p")], 64],
                vec![sym("ret"), vec![sym("ptr->i64"), sym("p")]]
            ]
        ],
        vec![
            sym("routine"),
            "f_float",
            vec![vec![sym("x"), sym("i64")], vec![sym("a"), sym("f64")], vec![sym("b"), sym("f64")]],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("c"),
                        sym("f64"),
                        vec![
                            sym("fadd"),
                            vec![
                                sym("fsub"),
                                vec![sym("fmul"), sym("a"), sym("b")],
                                vec![sym("fdiv"), sym("a"), vec![sym("f"), 2.0]]
                            ],
                            vec![sym("fsqrt"), vec![sym("f"), 9.0]]
                        ]
                    ],
                    vec![sym("cf"), sym("f64"), vec![sym("fma"), sym("a"), sym("b"), sym("c")]],
                    vec![sym("d"), sym("f64"), vec![sym("fadd"), sym("cf"), vec![sym("i64->f64"), sym("x")]]],
                    vec![sym("f32a"), sym("f32"), vec![sym("f64->f32"), sym("a")]],
                    vec![sym("f32b"), sym("f32"), vec![sym("f64->f32"), sym("b")]],
                    vec![
                        sym("f32c"),
                        sym("f32"),
                        vec![
                            sym("f32-fma"),
                            sym("f32a"),
                            sym("f32b"),
                            vec![
                                sym("f32-add"),
                                vec![sym("f32-sub"), sym("f32a"), sym("f32b")],
                                vec![
                                    sym("f32-mul"),
                                    sym("f32a"),
                                    vec![sym("f32-div"), sym("f32b"), vec![sym("f64->f32"), vec![sym("f"), 2.0]]]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("d2"), sym("f64"), vec![sym("fadd"), sym("d"), vec![sym("f32->f64"), sym("f32c")]]],
                    vec![
                        sym("ok"),
                        sym("b1"),
                        vec![
                            sym("and"),
                            vec![sym("f=="), sym("d2"), sym("d2")],
                            vec![sym("f!="), sym("d2"), vec![sym("f"), 0.0]],
                            vec![sym("f<"), vec![sym("f"), 1.0], vec![sym("f"), 2.0]],
                            vec![sym("f<="), vec![sym("f"), 1.0], vec![sym("f"), 1.0]],
                            vec![sym("f>"), vec![sym("f"), 2.0], vec![sym("f"), 1.0]],
                            vec![sym("f>="), vec![sym("f"), 2.0], vec![sym("f"), 2.0]],
                            vec![sym("f-ord"), sym("d2"), sym("d2")]
                        ]
                    ],
                    vec![
                        sym("b64"),
                        sym("i64"),
                        vec![sym("f64->bits"), vec![sym("bits->f64"), vec![sym("f64->bits"), sym("d2")]]]
                    ],
                    vec![
                        sym("b32"),
                        sym("i32"),
                        vec![sym("f32->bits"), vec![sym("bits->f32"), vec![sym("f32->bits"), sym("f32c")]]]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("+"),
                        vec![sym("f64->i64"), sym("d2")],
                        sym("b64"),
                        vec![sym("zext"), sym("i64"), sym("b32")],
                        vec![sym("if"), sym("ok"), 1, 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "f_bits",
            vec![vec![sym("x"), sym("i64")], vec![sym("y"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("popcnt"), sym("x")]],
                    vec![sym("l"), sym("i64"), vec![sym("clz"), sym("x")]],
                    vec![sym("tz"), sym("i64"), vec![sym("ctz"), sym("x")]],
                    vec![sym("sw"), sym("i32"), vec![sym("bswap32"), vec![sym("trunc"), sym("i32"), sym("x")]]],
                    vec![sym("r1"), sym("i64"), vec![sym("rotr32"), sym("x"), 7]],
                    vec![sym("r2"), sym("i32"), vec![sym("rotr32"), sym("sw"), 5]],
                    vec![sym("mh"), sym("i64"), vec![sym("mulh"), sym("x"), sym("y")]],
                    vec![sym("umh"), sym("i64"), vec![sym("umulh"), sym("x"), sym("y")]],
                    vec![sym("cy"), sym("i64"), vec![sym("cycles")]]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("+"),
                        sym("p"),
                        sym("l"),
                        sym("tz"),
                        vec![sym("zext"), sym("i64"), sym("sw")],
                        sym("r1"),
                        vec![sym("zext"), sym("i64"), sym("r2")],
                        sym("mh"),
                        sym("umh"),
                        sym("cy")
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "f_atomics",
            vec![vec![sym("x"), sym("i64")], vec![sym("y"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let"),
                vec![
                    vec![sym("p"), sym("ptr"), vec![sym("alloca"), 64]],
                    vec![sym("acc"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![sym("store-rel"), sym("i64"), sym("p"), 0, 10],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("la"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("p"), 0]],
                        vec![sym("lv"), sym("i64"), vec![sym("load-vol"), sym("i64"), sym("p"), 0]],
                        vec![sym("xa"), sym("i64"), vec![sym("xadd"), sym("i64"), sym("p"), 0, 5]],
                        vec![sym("xx"), sym("i64"), vec![sym("xchg"), sym("i64"), sym("p"), 0, 20]]
                    ],
                    vec![sym("fence")],
                    vec![sym("spin-hint")],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), 2],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("s"), sym("i64")], vec![sym("ov1"), sym("b1")]],
                            vec![sym("add-ovf"), sym("x"), sym("y")],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("d"), sym("i64")], vec![sym("ov2"), sym("b1")]],
                                vec![sym("sub-ovf"), sym("s"), sym("y")],
                                vec![
                                    sym("let-mv"),
                                    vec![vec![sym("m"), sym("i64")], vec![sym("ov3"), sym("b1")]],
                                    vec![sym("mul-ovf"), sym("d"), sym("y")],
                                    vec![
                                        sym("let-mv"),
                                        vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                        vec![sym("cas"), sym("i64"), sym("p"), 0, 20, 30],
                                        vec![
                                            sym("set!"),
                                            sym("acc"),
                                            vec![
                                                sym("+"),
                                                sym("acc"),
                                                sym("m"),
                                                sym("old"),
                                                vec![sym("if"), vec![sym("and"), sym("ov1"), sym("ov2"), sym("ov3"), sym("ok")], 1, 0]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("+"), sym("acc"), sym("la"), sym("lv"), sym("xa"), sym("xx")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "f_clo",
            vec![vec![sym("c"), sym("val")], vec![sym("a"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("self"), sym("val"), vec![sym("clo-self")]],
                    vec![sym("r"), sym("val"), vec![sym("call-clo"), sym("c"), sym("self"), sym("a")]]
                ],
                vec![sym("tailcall-clo"), sym("c"), sym("r")]
            ]
        ]
    ]
}

/// Selftest group: lowers the M4b fixture merged with an override group on both targets and checks
/// verification, routine merging and (arch-id) folding.
// local
fn xa_air_rt_selftest_m4b_checks(e7: Val) -> Val {
    let m4b_forms_a = xa_air_rt_selftest_m4b_forms();
    let m4b_data = vec![head(m4b_forms_a)];
    let m4b_r1 = tail(m4b_forms_a);
    let m4b_r2 = vec![
        vec![
            sym("routine"),
            "f_arch",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("ret"), vec![sym("arch-id")]]
        ],
        vec![sym("routine"), "f_merged_new", None, sym("->"), vec![sym("i64")], vec![sym("ret"), 77]]
    ];
    let m4b_x64 = xa_air_rt_lower_mod_groups("m4b_test", "x86-64", m4b_data, vec![m4b_r1, m4b_r2]);
    let m4b_a64 = xa_air_rt_lower_mod_groups("m4b_test", "aarch64", m4b_data, vec![m4b_r1, m4b_r2]);
    let vm4b_x64 = xa_air_verify_mod_opts(m4b_x64, true);
    let vm4b_a64 = xa_air_verify_mod_opts(m4b_a64, true);
    let e8 = if al_truthy(&(head(vm4b_x64))) {
        e7
    } else {
        cons(concat("m4b x64 verify failed: ", (nth(1, vm4b_x64)).to_string()), e7)
    };
    let e9 = if al_truthy(&(head(vm4b_a64))) {
        e8
    } else {
        cons(concat("m4b a64 verify failed: ", (nth(1, vm4b_a64)).to_string()), e8)
    };
    let arch_x64 = xa_air_rt_find_fn(xa_air_mod_funcs(m4b_x64), "f_arch");
    let arch_a64 = xa_air_rt_find_fn(xa_air_mod_funcs(m4b_a64), "f_arch");
    let new_x64 = xa_air_rt_find_fn(xa_air_mod_funcs(m4b_x64), "f_merged_new");
    let e10 = if ((xa_list_len(xa_air_mod_funcs(m4b_x64)) == 7) &&
            (!arch_x64.is_none()) &&
            (!arch_a64.is_none()) &&
            (!new_x64.is_none()) &&
            (xa_air_rt_fn_ret_op(arch_x64) == vec![sym("imm-i"), 0]) &&
            (xa_air_rt_fn_ret_op(arch_a64) == vec![sym("imm-i"), 1]) &&
            (xa_air_rt_fn_ret_op(new_x64) == vec![sym("imm-i"), 77])) {
        e9
    } else {
        cons("m4b merge/arch-id check failed", e9)
    };
    e10
}

/// Selftest group: the non-b1 select regression, indexed routine-merge order and target-descriptor (arch-id).
// local
fn xa_air_rt_selftest_misc_checks(e10: Val) -> Val {
    let bad_sel_mod = xa_air_rt_lower_mod(
        "t_bad_sel",
        vec![
            vec![
                sym("routine"),
                "f_bad_sel",
                vec![vec![sym("x"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("ret"), vec![sym("select"), sym("x"), 1, 0]]
            ]
        ],
        "x86-64"
    );
    let vbad_sel = xa_air_verify_mod_opts(bad_sel_mod, true);
    let e11 = if head(vbad_sel).is_none() {
        e10
    } else {
        cons("non-b1 (select x 1 0) unexpectedly passed verification", e10)
    };
    let merged = xa_air_rt_merge_routine_groups(
        vec![
            None,
            vec![
                vec![sym("routine"), "b", 1],
                vec![sym("routine"), sym("a"), 2],
                "b",
                None,
                vec![sym("routine"), "b", 3]
            ],
            vec![
                vec![sym("routine"), "c", 4],
                vec![sym("routine"), sym("b"), 5],
                vec![sym("extra"), sym("form")],
                vec![sym("routine"), "c", 6]
            ]
        ],
        None
    );
    let e12 = if (merged == vec![
            vec![sym("routine"), sym("b"), 5],
            vec![sym("routine"), sym("a"), 2],
            "b",
            None,
            vec![sym("routine"), "c", 6],
            vec![sym("extra"), sym("form")]
        ]) {
        e11
    } else {
        cons("indexed runtime merge changed declaration order or override semantics", e11)
    };
    let e13 = if (al_truthy(&(xa_air_rt_selftest_arch_td_p("aarch64-apple-darwin", 1))) &&
            al_truthy(&(xa_air_rt_selftest_arch_td_p("aarch64-apple-ios", 1))) &&
            al_truthy(&(xa_air_rt_selftest_arch_td_p("aarch64-linux-android", 1))) &&
            al_truthy(&(xa_air_rt_selftest_arch_td_p("aarch64-linux", 1))) &&
            al_truthy(&(xa_air_rt_selftest_arch_td_p("x86-64-linux-android", 0))) &&
            al_truthy(&(xa_air_rt_selftest_arch_td_p("x86-64-linux", 0)))) {
        e12
    } else {
        cons("(arch-id) ignored the ISA of a target descriptor", e12)
    };
    e13
}

/// Self-test suite verifying M4a core and M4b Alien-S v2 lowering, print/parse roundtrip, noguard GC invariants, and regressions.
pub fn xa_air_rt_selftest() -> Val {
    let m_x64 = xa_air_rt_core_mod("x86-64");
    let m_a64 = xa_air_rt_core_mod("aarch64");
    let e13 = {
        let __th_1 = xa_air_rt_selftest_core_checks(m_x64, m_a64);
        let __th_2 = xa_air_rt_selftest_impl_check(__th_1);
        let __th_3 = xa_air_rt_selftest_grow_eqset(m_x64, m_a64, __th_2);
        let __th_4 = xa_air_rt_selftest_m4b_checks(__th_3);
        xa_air_rt_selftest_misc_checks(__th_4)
    };
    if e13.is_none() {
        vec![true, "xa-air-rt-selftest", xa_list_len(xa_air_mod_funcs(m_x64))]
    } else {
        vec![None, "xa-air-rt-selftest", reverse(e13)]
    }
}

/// Index each named routine once: keep its first position and last definition, and retain unnamed forms in place.
pub fn xa_air_rt_index_routine_groups(groups: Val, forms: Val, by_name: Val, order: Val) -> Val {
    if (!forms.is_none()) {
        let f = head(forms);
        let nm = xa_air_rt_routine_name(f);
        if stringp(nm) {
            let order1 = (if by_name.contains_key(nm) { order } else { cons(nm, order) });
            xa_air_rt_index_routine_groups(groups, tail(forms), map_put(by_name, nm, f), order1)
        } else {
            xa_air_rt_index_routine_groups(groups, tail(forms), by_name, cons(cons(None, f), order))
        }
    } else if groups.is_none() {
        cons(by_name, order)
    } else {
        xa_air_rt_index_routine_groups(tail(groups), head(groups), by_name, order)
    }
}

/// Resolve names in declaration order without rescanning earlier waves; boxed unnamed forms bypass lookup.
pub fn xa_air_rt_emit_routine_groups(order: Val, by_name: Val, acc: Val) -> Val {
    if order.is_none() {
        acc
    } else {
        let item = head(order);
        let form = (if stringp(item) { by_name.get(item) } else { tail(item) });
        xa_air_rt_emit_routine_groups(tail(order), by_name, cons(form, acc))
    }
}

/// Merge raw runtime waves from an empty base in one index pass and one emission pass.
pub fn xa_air_rt_merge_routine_groups_indexed(groups: Val) -> Val {
    let indexed = xa_air_rt_index_routine_groups(groups, None, HashMap::new(), None);
    xa_air_rt_emit_routine_groups(tail(indexed), head(indexed), None)
}

/// Pre-shake raw merged runtime routines for backends that need all portable data records.
pub fn xa_air_rt_shaken_raw_from_refs(target: Val, u_refs: Val, extra_roots: Val) -> Val {
    xa_air_rt_shaken_raw_from_refs_opts(target, u_refs, extra_roots, None, None)
}

/// Compute raw runtime reachability, also recording references to non-routine labels for static-data liveness.
pub fn xa_air_rt_raw_worklist_indexed(wl: Val, visited: Val, alias_m: Val, body_m: Val, target: Val, bclo_tbl: Val, index: Val) -> Val {
    if wl.is_none() {
        visited
    } else {
        let sym_2 = head(wl);
        let rest = tail(wl);
        let canon = (if stringp(sym_2) { xa_sb_get_val(sym_2, alias_m) } else { None });
        let key = (if canon.is_none() { sym_2 } else { canon });
        if ((!stringp(key)) || al_truthy(&(xa_sb_has_p(key, visited)))) {
            xa_air_rt_raw_worklist_indexed(rest, visited, alias_m, body_m, target, bclo_tbl, index)
        } else {
            let visited1 = xa_sb_put(key, true, visited);
            let deps = (if canon.is_none() { None } else { xa_air_m4b_tmpl_deps(index, canon, rest) });
            let next = (if canon.is_none() { {
                let clo = if ((key.len() >= 7) &&
                        ((&key[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_clo_")) {
                    xa_sb_get_val(key, bclo_tbl)
                } else {
                    None
                };
                if clo.is_none() {
                    xa_air_rt_tramp_deps(key, rest)
                } else {
                    cons(head(clo), rest)
                }
            } } else { (if al_truthy(&(deps)) { tail(deps) } else { xa_air_rt_raw_scan_body(xa_sb_get_val(canon, body_m), target, bclo_tbl, rest) }) });
            xa_air_rt_raw_worklist_indexed(next, visited1, alias_m, body_m, target, bclo_tbl, index)
        }
    }
}

/// Filter portable data by label; only data referenced by a kept routine needs eager interning in a static ELF.
pub fn xa_air_rt_raw_live_data(data: Val, visited: Val, acc: Val) -> Val {
    if data.is_none() {
        reverse(acc)
    } else {
        let item = head(data);
        xa_air_rt_raw_live_data(tail(data), visited, (if al_truthy(&(xa_sb_has_p(head(item), visited))) { cons(item, acc) } else { acc }))
    }
}

/// Parse only the portable data a static ELF interns eagerly, straight from the flattened data forms: PAL-only labels
/// (pal-m) and labels the reachability walk never recorded are dropped before parsing, keeping the merged order.
/// Keep live data forms in `visited` while skipping unconditionally dropped PAL labels (`pal-m`) and
/// gating `rt_d_ffi_*` diagnostic strings on `rt_ffi_trap_msg` reachability (matching `xa-air-rt-drop-pal-data`).
pub fn xa_air_rt_live_data_forms(forms: Val, pal_m: Val, visited: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        let lbl = (if (pairp(f) && pairp(tail(f))) { head(tail(f)) } else { None });
        if (stringp(lbl) &&
            (al_truthy(&(xa_sb_has_p(lbl, pal_m))) ||
                (!(al_truthy(&(xa_sb_has_p(lbl, visited))))) ||
                (al_truthy(&(xa_air_rt_pal_ffi_str_p(lbl))) &&
                    (!(al_truthy(&(xa_sb_has_p("rt_ffi_trap_msg", visited)))))))) {
            xa_air_rt_live_data_forms(tail(forms), pal_m, visited, acc)
        } else {
            let dr = xa_air_parse_data(f);
            if al_truthy(&(xa_air_err_p(dr))) {
                panic!("{}", tail(dr));
            } else if (al_truthy(&(xa_sb_has_p(head(tail(dr)), visited))) &&
                ((!al_truthy(&(xa_air_rt_pal_ffi_str_p(head(tail(dr)))))) ||
                    al_truthy(&(xa_sb_has_p("rt_ffi_trap_msg", visited))))) {
                xa_air_rt_live_data_forms(tail(forms), pal_m, visited, cons(tail(dr), acc))
            } else {
                xa_air_rt_live_data_forms(tail(forms), pal_m, visited, acc)
            }
        }
    }
}

/// The program-independent half of `xa-air-rt-live-data-forms` (a fused wave computes it on a worker): every portable
/// data form but the PAL-only ones (pal-m), parsed, each paired with the builtin-closure labels a scan of the record
/// finds, in scan order. Returns ((label kind payload) . closures) pairs in merged order.
pub fn xa_air_rt_static_data_items(forms: Val, pal_m: Val, tbl: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        let lbl = (if (pairp(f) && pairp(tail(f))) { head(tail(f)) } else { None });
        if (stringp(lbl) && al_truthy(&(xa_sb_has_p(lbl, pal_m)))) {
            xa_air_rt_static_data_items(tail(forms), pal_m, tbl, acc)
        } else {
            let dr = xa_air_parse_data(f);
            if al_truthy(&(xa_air_err_p(dr))) {
                panic!("{}", tail(dr));
            } else {
                xa_air_rt_static_data_items(tail(forms), pal_m, tbl, cons(
                    cons(tail(dr), reverse(tail(xa_air_rt_scan_sexp_bclos(vec![tail(dr)], tbl, HashMap::new(), None)))),
                    acc
                ))
            }
        }
    }
}

/// Keep the `xa-air-rt-static-data-items` records whose label the reachability walk recorded (gating `rt_d_ffi_*`
/// strings on `rt_ffi_trap_msg` reachability), in order. Returns (records . per-record-closure-lists).
pub fn xa_air_rt_live_data_items(items: Val, visited: Val, acc: Val, bacc: Val) -> Val {
    if items.is_none() {
        cons(reverse(acc), reverse(bacc))
    } else {
        let it = head(items);
        let lbl = head(head(it));
        if (al_truthy(&(xa_sb_has_p(lbl, visited))) &&
            ((!al_truthy(&(xa_air_rt_pal_ffi_str_p(lbl)))) ||
                al_truthy(&(xa_sb_has_p("rt_ffi_trap_msg", visited))))) {
            xa_air_rt_live_data_items(tail(items), visited, cons(head(it), acc), cons(tail(it), bacc))
        } else {
            xa_air_rt_live_data_items(tail(items), visited, acc, bacc)
        }
    }
}

/// `xa-air-rt-bclo-refs-from-fn-lists` without a module, for data records whose closures were scanned per record
/// (`data-lists`, in record order): the same first-occurrence merge without walking the payloads again.
pub fn xa_air_rt_bclo_refs_from_lists(fn_lists: Val, data_lists: Val) -> Val {
    let r0 = xa_air_rt_merge_fn_bclo_lists(fn_lists, HashMap::new(), None);
    let r1 = xa_air_rt_merge_fn_bclo_lists(data_lists, head(r0), tail(r0));
    reverse(tail(r1))
}

/// Map routine names (a template-selected runtime carries names) back to their merged raw forms; forms pass through.
pub fn xa_air_rt_named_forms(rforms: Val) -> Val {
    if (rforms.is_none() || (!stringp(head(rforms)))) {
        rforms
    } else {
        xa_air_rt_names_to_forms(rforms, xa_air_rt_index_forms_by_name(xa_air_rt_full_merged_forms(), HashMap::new()), None)
    }
}

/// Index the merged raw routine forms by routine name.
pub fn xa_air_rt_index_forms_by_name(forms: Val, m: Val) -> Val {
    if forms.is_none() {
        m
    } else {
        let nm = xa_air_rt_routine_name(head(forms));
        xa_air_rt_index_forms_by_name(tail(forms), (if stringp(nm) { xa_sb_put(nm, head(forms), m) } else { m }))
    }
}

/// Look every name up in the form index, raising on a name that is not a runtime routine.
pub fn xa_air_rt_names_to_forms(names: Val, m: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let f = xa_sb_get_val(head(names), m);
        if f.is_none() {
            panic!("{}", concat("xa-air-rt: unknown runtime routine ", head(names)));
        } else {
            xa_air_rt_names_to_forms(tail(names), m, cons(f, acc))
        }
    }
}

