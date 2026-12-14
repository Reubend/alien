# [Alien pure view (python) | 95 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Accumulate upper capability bits (raws, pvec, map, pfold, pmapv, pmap, jit-sb, cli-gen) for symbol `nm`.
# local
def xa_air_rt_diet_ref_bits_hi(nm, bits):
    b8 = (
        (bits | 256)
        if (al_truthy(xa_air_rt_diet_has_sub_p(nm, "raws")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "f64_struct")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "i64_struct")))
        else bits
    )
    b9 = ((b8 | 512) if al_truthy(xa_air_rt_diet_has_sub_p(nm, "pvec")) else b8)
    b10 = (
        (b9 | 1024)
        if (al_truthy(xa_air_rt_diet_has_sub_p(nm, "map")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "hnode")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "parse_lisp")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "json")))
        else b9
    )
    b11 = (
        (b10 | 2048)
        if (al_truthy(string_eq_at(nm, 0, "rt_b_pfold")) or
            al_truthy(string_eq_at(nm, 0, "rt_clo_pfold")) or
            al_equal(nm, "rt_acr_pfold"))
        else b10
    )
    b12 = (
        (b11 | 4096)
        if (al_truthy(string_eq_at(nm, 0, "rt_b_pmap_vec")) or
            al_truthy(string_eq_at(nm, 0, "rt_clo_pmap_vec")) or
            al_equal(nm, "rt_acr_pmap_vec"))
        else b11
    )
    b14 = (
        (b12 | 16384)
        if (al_truthy(xa_air_rt_diet_has_sub_p(nm, "xa_jit_sandbox")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "xa_jit_compile")) or
            al_truthy(xa_air_rt_diet_has_sub_p(nm, "w2s_sb_common")) or
            al_equal(nm, "rt_sandbox_worker_main") or
            al_truthy(string_eq_at(nm, 0, "rt_b_node_")) or
            al_truthy(string_eq_at(nm, 0, "rt_clo_node_")) or
            al_truthy(string_eq_at(nm, 0, "rt_acr_node_")) or
            al_truthy(string_eq_at(nm, 0, "rt_b_recv")) or
            al_truthy(string_eq_at(nm, 0, "rt_clo_recv")) or
            al_truthy(string_eq_at(nm, 0, "rt_acr_recv")) or
            al_equal(nm, "rt_w2p_dec_val") or
            al_equal(nm, "rt_wire_decode"))
        else b12
    )
    if al_equal(nm, "rt_cli_validate_flags"):
        return (b14 | 32768)
    else:
        return b14

# Scan runtime symbol list `refs` into the closed-world diet capability bitmask `bits`.
# local
def xa_air_rt_diet_scan_bits(refs, bits):
    if (refs is None):
        return bits
    else:
        nm = head(refs)
        return xa_air_rt_diet_scan_bits(tail(refs), (xa_air_rt_diet_ref_bits_hi(nm, xa_air_rt_diet_ref_bits_lo(nm, bits)) if stringp(nm) else bits))

# Allowlist of user runtime calls proven not to allocate compound values or need generic formatting/symbol interning.
# local
def xa_air_rt_cli_min_u_ref_ok_p(nm):
    return (
        al_bool((not stringp(nm))) or
        (
            al_equal(nm, "rt_b_print_str") or
            (
                al_equal(nm, "rt_b_print_err_str") or
                (
                    al_equal(nm, "rt_b_write_stdout") or
                    (
                        al_equal(nm, "rt_b_null") or
                        (
                            al_equal(nm, "rt_b_not") or
                            (
                                al_equal(nm, "rt_b_eq") or
                                (
                                    al_equal(nm, "rt_div_zero") or
                                    (
                                        al_equal(nm, "rt_prim_oob") or
                                        (
                                            al_equal(nm, "rt_sb_stack_err") or
                                            (
                                                al_equal(nm, "rt_err_type") or
                                                (
                                                    al_equal(nm, "rt_err_i64_val") or
                                                    (
                                                        al_equal(nm, "rt_err_not_num") or
                                                        (
                                                            al_equal(nm, "rt_err_pair") or
                                                            (
                                                                al_equal(nm, "rt_err_arity") or
                                                                (
                                                                    al_equal(nm, "rt_err_notfn") or
                                                                    (
                                                                        al_equal(nm, "rt_b_fx_add") or
                                                                        (
                                                                            al_equal(nm, "rt_b_fx_sub") or
                                                                            (
                                                                                al_equal(nm, "rt_b_fx_mul") or
                                                                                (
                                                                                    al_equal(nm, "rt_b_fx_div") or
                                                                                    (
                                                                                        al_equal(nm, "rt_b_fx_mod") or
                                                                                        (
                                                                                            al_equal(nm, "rt_b_fx_lt") or
                                                                                            (
                                                                                                al_equal(nm, "rt_b_fx_gt") or
                                                                                                (
                                                                                                    al_equal(nm, "rt_b_fx_le") or
                                                                                                    (
                                                                                                        al_equal(nm, "rt_b_fx_ge") or
                                                                                                        (
                                                                                                            al_equal(nm, "rt_b_fx_eq") or
                                                                                                            (
                                                                                                                al_equal(nm, "rt_b_fxand") or
                                                                                                                (
                                                                                                                    al_equal(nm, "rt_b_fxor") or
                                                                                                                    (
                                                                                                                        al_equal(nm, "rt_b_fxxor") or
                                                                                                                        (
                                                                                                                            al_equal(nm, "rt_b_fxshl") or
                                                                                                                            (
                                                                                                                                al_equal(nm, "rt_b_fxshr") or
                                                                                                                                (
                                                                                                                                    al_equal(nm, "rt_b_string_length") or
                                                                                                                                    (
                                                                                                                                        al_equal(nm, "rt_b_char_code_at") or
                                                                                                                                        (
                                                                                                                                            al_equal(nm, "rt_b_string_eq_at") or
                                                                                                                                            (
                                                                                                                                                al_equal(nm, "rt_b_string_find") or
                                                                                                                                                (al_equal(nm, "rt_write_all") or al_equal(nm, "rt_write_cstr"))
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

# True when every symbol in `u-refs` belongs to the minimal custom-CLI allowlist.
# local
def xa_air_rt_cli_min_u_refs_ok_p(refs):
    if (refs is None):
        return True
    elif al_truthy(xa_air_rt_cli_min_u_ref_ok_p(head(refs))):
        return xa_air_rt_cli_min_u_refs_ok_p(tail(refs))
    else:
        return None

# Append closed-world subtype and pool-kind aliases whose capability bit is clear in `bits` onto `acc`.
# local
def xa_air_rt_append_sub_elf_alts(bits, acc):
    a0 = (
        cons(
            cons("rt_b_f64_vec_set", "rt_lib_free_perm_slabs"),
            cons(
                cons("rt_b_f64_vec_ref", "rt_lib_free_perm_slabs"),
                cons(cons("rt_b_f64_vec_len", "rt_lib_free_perm_slabs"), acc)
            )
        )
        if al_num_eq((bits & 4), 0)
        else acc
    )
    a1 = (
        cons(
            cons("rt_b_f32_vec_set", "rt_lib_release_msgs"),
            cons(
                cons("rt_b_f32_vec_ref", "rt_lib_release_msgs"),
                cons(cons("rt_b_f32_vec_len", "rt_lib_release_msgs"), a0)
            )
        )
        if al_num_eq((bits & 8), 0)
        else a0
    )
    a2 = (
        cons(
            cons("rt_b_i64_vec_set", "rt_lib_free_orphans_raw"),
            cons(
                cons("rt_b_i64_vec_ref", "rt_lib_free_orphans_raw"),
                cons(cons("rt_b_i64_vec_len", "rt_lib_free_orphans_raw"), a1)
            )
        )
        if al_num_eq((bits & 16), 0)
        else a1
    )
    a3 = (
        cons(
            cons("rt_b_i32_vec_set", "rt_lib_wake_actors"),
            cons(
                cons("rt_b_i32_vec_ref", "rt_lib_wake_actors"),
                cons(cons("rt_b_i32_vec_len", "rt_lib_wake_actors"), a2)
            )
        )
        if al_num_eq((bits & 32), 0)
        else a2
    )
    a4 = (
        cons(
            cons("rt_b_u8_vec_set", "rt_lib_evict_handshakes"),
            cons(
                cons("rt_b_u8_vec_ref", "rt_lib_evict_handshakes"),
                cons(cons("rt_b_u8_vec_len", "rt_lib_evict_handshakes"), a3)
            )
        )
        if al_num_eq((bits & 64), 0)
        else a3
    )
    a5 = (
        cons(
            cons("rt_b_slice_ref", "rt_lib_reap_all"),
            cons(
                cons("rt_b_slice_to_string", "rt_lib_reap_all"),
                cons(cons("rt_b_slice_to_symbol", "rt_lib_reap_all"), a4)
            )
        )
        if al_num_eq((bits & 128), 0)
        else a4
    )
    a6 = (
        cons(
            cons("rt_w1d_raws_at", "rt_lib_stop_pool"),
            cons(cons("rt_w1d_eq_cross_struct", "rt_lib_stop_pool"), a5)
        )
        if al_num_eq((bits & 256), 0)
        else a5
    )
    a7 = (
        cons(
            cons("rt_b_pvec_get", "rt_lib_thr_key_set"),
            cons(
                cons("rt_b_pvec_set", "rt_lib_thr_key_set"),
                cons(cons("rt_b_pvec_len", "rt_lib_thr_key_set"), a6)
            )
        )
        if al_num_eq((bits & 512), 0)
        else a6
    )
    a8 = (
        cons(
            cons("rt_w1d_map_put_unchecked", "rt_lib_thr_key_clear"),
            cons(
                cons("rt_w1d_hnode_eq", "rt_lib_thr_key_clear"),
                cons(cons("rt_w1d_hash_hnode", "rt_lib_thr_key_clear"), a7)
            )
        )
        if al_num_eq((bits & 1024), 0)
        else a7
    )
    a9 = (
        cons(cons("rt_w2p_pfold_chunk_entry", "rt_lib_attach_tc"), a8)
        if al_num_eq((bits & 2048), 0)
        else a8
    )
    if al_num_eq((bits & 4096), 0):
        return cons(cons("rt_w2p_pmap_chunk_entry", "rt_lib_thread_detach"), a9)
    else:
        return a9

# True when any symbol in `refs` invokes `xa-try` (`rt_b_xa_try` / `rt_clo_xa_try`).
def xa_air_rt_refs_use_try_p(refs):
    if (refs is None):
        return None
    elif al_truthy((
        lambda nm:
            (stringp(nm) and (al_equal(nm, "rt_b_xa_try") or al_equal(nm, "rt_clo_xa_try")))
    )(head(refs))):
        return True
    else:
        return xa_air_rt_refs_use_try_p(tail(refs))

# True when any symbol in `refs` interns or decodes symbols beyond static `t`.
def xa_air_rt_refs_use_sym_p(refs):
    if (refs is None):
        return None
    elif al_truthy((
        lambda nm:
            (
                stringp(nm) and
                (
                    al_equal(nm, "rt_intern_buf") or
                    (
                        al_equal(nm, "rt_intern_buf_ptr") or
                        (
                            al_equal(nm, "rt_b_string_to_symbol") or
                            (
                                al_equal(nm, "rt_clo_string_to_symbol") or
                                (
                                    al_equal(nm, "rt_b_sym") or
                                    (
                                        al_equal(nm, "rt_clo_sym") or
                                        (
                                            al_equal(nm, "rt_b_slice_to_symbol") or
                                            (
                                                al_equal(nm, "rt_clo_slice_to_symbol") or
                                                (
                                                    al_equal(nm, "rt_str_range_to_sym") or
                                                    (
                                                        al_equal(nm, "rt_b_parse_lisp") or
                                                        (
                                                            al_equal(nm, "rt_clo_parse_lisp") or
                                                            (al_equal(nm, "rt_cli_aln_file_arg") or al_equal(nm, "rt_cli_aln_manifest"))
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
    )(head(refs))):
        return True
    else:
        return xa_air_rt_refs_use_sym_p(tail(refs))

# Append closed-world generic-CLI zero-arity and scalar-result aliases onto `acc`.
# local
def xa_air_rt_append_cli_zero_alts(u_all, cmod, cli_main_p, all_zero_p, has_repl_p, scalar_p, cli_args_p, ubits, acc):
    a0 = (
        acc
        if (al_truthy(cli_main_p) or al_truthy(has_repl_p))
        else cons(cons("rt_cli_run_repl", "rt_err_arity"), acc)
    )
    a1 = (
        a0
        if (al_truthy(cli_main_p) or (not al_truthy(all_zero_p)))
        else (
            lambda b0:
                (
                    lambda parse_off:
                        (
                            lambda cons_off:
                                (
                                    lambda cstr_noop:
                                        (
                                            lambda b1:
                                                (
                                                    lambda cstr_off:
                                                        (
                                                            lambda b2:
                                                                (
                                                                    lambda s2n_off:
                                                                        (
                                                                            lambda b2b:
                                                                                (
                                                                                    lambda b3:
                                                                                        (
                                                                                            lambda b4:
                                                                                                (
                                                                                                    lambda b5:
                                                                                                        (
                                                                                                            lambda b6:
                                                                                                                (
                                                                                                                    cons(cons("rt_b_cdr", "rt_err_arity"), b6)
                                                                                                                    if (al_truthy(scalar_p) and (not al_truthy(xa_air_rt_in_list_p("rt_b_cdr", u_all))))
                                                                                                                    else b6
                                                                                                                )
                                                                                                        )((
                                                                                                                cons(cons("rt_b_car", "rt_err_arity"), b5)
                                                                                                                if (al_truthy(scalar_p) and (not al_truthy(xa_air_rt_in_list_p("rt_b_car", u_all))))
                                                                                                                else b5
                                                                                                            ))
                                                                                                )((
                                                                                                        cons(cons("rt_b_reverse", "rt_cli_noop_id"), b4)
                                                                                                        if (al_truthy(scalar_p) and (not al_truthy(xa_air_rt_in_list_p("rt_b_reverse", u_all))))
                                                                                                        else b4
                                                                                                    ))
                                                                                        )((cons(cons("rt_w1s_str_from_cstr", "rt_cli_noop_id"), b3) if al_truthy(cstr_noop) else b3))
                                                                                )((cons(cons("rt_b_cons", "rt_err_arity"), b2b) if al_truthy(cons_off) else b2b))
                                                                        )((cons(cons("rt_b_string_to_number", "rt_err_arity"), b2) if al_truthy(s2n_off) else b2))
                                                                )((
                                                                        (
                                                                            (
                                                                                al_bool(al_num_eq((ubits & 1), 0)) and
                                                                                (
                                                                                    al_bool((not al_truthy(xa_air_rt_in_list_p("rt_b_string_to_number", u_all)))) and
                                                                                    al_bool((not al_truthy(xa_air_rt_in_list_p("rt_b_int", u_all))))
                                                                                )
                                                                            )
                                                                            if al_truthy(parse_off)
                                                                            else None
                                                                        )
                                                                        if al_truthy(cstr_off)
                                                                        else None
                                                                    ))
                                                        )((cons(cons("rt_cstr_to_num", "rt_err_arity"), b1) if al_truthy(cstr_off) else b1))
                                                )((
                                                        al_bool((not al_truthy(xa_air_rt_in_list_p("rt_cstr_to_num", u_all)))) and
                                                        (al_bool((cmod is None)) or al_bool((xa_cmod_xcmbigord(cmod) is None)))
                                                    ))
                                        )((
                                                cons(
                                                    cons(
                                                        "rt_b_parse_lisp",
                                                        ("rt_cli_parse_zero_args_cstr" if al_truthy(cstr_noop) else "rt_cli_parse_zero_args")
                                                    ),
                                                    cons(cons("rt_cli_args_list", "rt_cli_noop_id"), b0)
                                                )
                                                if al_truthy(parse_off)
                                                else b0
                                            ))
                                )((
                                        (
                                            al_bool((not al_truthy(xa_air_rt_in_list_p("rt_b_sys_argv", u_all)))) and
                                            al_bool((not al_truthy(xa_air_rt_in_list_p("rt_w1s_str_from_cstr", u_all))))
                                        )
                                        if al_truthy(cons_off)
                                        else None
                                    ))
                        )((
                                (
                                    al_bool((not al_truthy(cli_args_p))) and
                                    al_bool((not al_truthy(xa_air_rt_in_list_p("rt_b_cons", u_all))))
                                )
                                if al_truthy(scalar_p)
                                else None
                            ))
                )(al_bool((not al_truthy(xa_air_rt_in_list_p("rt_b_parse_lisp", u_all)))))
        )(cons(
                cons("rt_cli_file_arg", "rt_err_arity"),
                cons(
                    cons("rt_cli_aln_file_arg", "rt_err_arity"),
                    cons(cons("rt_cli_aln_manifest", "rt_err_arity"), a0)
                )
            ))
    )
    if ((not al_truthy(cli_main_p)) and al_truthy(all_zero_p) and al_truthy(scalar_p)):
        return cons(cons("rt_cli_emit_result", "rt_cli_emit_result_scalar"), a1)
    else:
        return a1

# Build the compact standalone ELF alias list with full module/export/profile context (`u-all` = user+bclo+init refs).
def xa_air_rt_compact_elf_alts_ext(u_refs, u_all, extra_roots, daemon_p, cmod, cli_main_p, all_zero_p, has_repl_p):
    u_both = xa_append_fast(u_refs, u_all)
    par_p = al_or(xa_air_rt_refs_use_par_p(u_both), lambda: xa_air_rt_refs_use_par_p(extra_roots))
    try_p = (par_p if al_truthy(par_p) else xa_air_rt_refs_use_try_p(u_both))
    clo_p = (
        par_p
        if al_truthy(par_p)
        else (try_p if al_truthy(try_p) else xa_air_rt_refs_use_clo_p(u_both))
    )
    arena_p = (par_p if al_truthy(par_p) else xa_air_rt_refs_use_arena_p(u_both))
    cli_args_p = al_or(
        xa_air_rt_in_list_p("rt_b_cli_args", u_both),
        lambda: xa_air_rt_in_list_p("rt_clo_cli_args", u_both)
    )
    all_zero_eff = (
        al_bool((not al_truthy(xa_air_rt_in_list_p("rt_w2s_jit_cli_exec", extra_roots))))
        if al_truthy(all_zero_p)
        else None
    )
    a0 = xa_air_rt_standalone_jit_alts()
    a1 = (a0 if al_truthy(par_p) else cons(cons("rt_sb_unlock_locks", "rt_sb_unlock_locks_nopar"), a0))
    a2 = (a1 if (al_truthy(par_p) or
        al_truthy(xa_air_rt_refs_use_apply_p(u_both)) or
        al_truthy(xa_air_rt_refs_use_apply_p(extra_roots))) else (cons(cons("rt_apply_list", "rt_apply_list_zero"), a1) if ((not al_truthy(cli_main_p)) and al_truthy(all_zero_p)) else cons(cons("rt_apply_list", "rt_apply_list_plain"), a1)))
    a3 = (
        a2
        if al_truthy(daemon_p)
        else cons(cons("rt_cli_run_comp_daemon", "rt_cli_no_comp_daemon"), a2)
    )
    a3b = (
        cons(cons("rt_print_profile", "rt_print_profile_empty"), a3)
        if ((not (cmod is None)) and (xa_cmod_xcmprof(cmod) is None))
        else a3
    )
    a3c = (a3b if al_truthy(clo_p) else cons(cons("rt_err_arity_clo", "rt_err_arity"), a3b))
    a3d = (a3c if al_truthy(try_p) else cons(cons("rt_fatal_str", "rt_fatal_str_plain"), a3c))
    ubits = xa_air_rt_diet_scan_bits(u_both, 0)
    no_consts = (
        al_bool((not (cmod is None))) and
        (
            al_bool((xa_cmod_xcmsymord(cmod) is None)) and
            (al_bool((xa_cmod_xcmbigord(cmod) is None)) and al_bool((xa_cmod_xcmquos(cmod) is None)))
        )
    )
    scalar_p = (
        (
            (
                (
                    (
                        (
                            (xa_air_rt_cli_min_u_refs_ok_p(u_both) if al_num_eq((ubits & 16384), 0) else None)
                            if al_num_eq((ubits & 16383), 0)
                            else None
                        )
                        if al_truthy(no_consts)
                        else None
                    )
                    if (not al_truthy(arena_p))
                    else None
                )
                if (not al_truthy(clo_p))
                else None
            )
            if (not al_truthy(try_p))
            else None
        )
        if (not al_truthy(par_p))
        else None
    )
    a3e = xa_air_rt_append_cli_zero_alts(u_both, cmod, cli_main_p, all_zero_eff, has_repl_p, scalar_p, cli_args_p, ubits, a3d)
    no_sym_p = (
        (
            (
                (
                    al_bool((not (cmod is None))) and
                    (
                        al_bool((xa_cmod_xcmsymord(cmod) is None)) and
                        al_bool((not al_truthy(xa_air_rt_refs_use_sym_p(u_both))))
                    )
                )
                if al_truthy((cli_main_p if al_truthy(cli_main_p) else all_zero_eff))
                else None
            )
            if (not al_truthy(try_p))
            else None
        )
        if (not al_truthy(par_p))
        else None
    )
    a3f = (
        cons(
            cons("rt_intern_buf", "rt_intern_t_only"),
            cons(cons("rt_w1s_gc_sweep_syms_2gen", "rt_freeze_noop"), a3e)
        )
        if al_truthy(no_sym_p)
        else a3e
    )
    a3g = (a3f if (al_truthy(par_p) or (not al_truthy(no_consts))) else (cons(cons("rt_freeze_const_globals", "rt_freeze_noop"), a3f) if al_truthy(scalar_p) else cons(cons("rt_freeze_const_globals", "rt_freeze_soft_init"), a3f)))
    bits = (
        xa_air_rt_diet_scan_bits(extra_roots, ubits)
        if ((not al_truthy(cli_main_p)) and (not al_truthy(all_zero_p)))
        else ubits
    )
    if (not al_num_eq((bits & 16384), 0)):
        return a3g
    else:
        a4 = (xa_append_fast(xa_air_rt_no_flt_elf_alts(), a3g) if al_num_eq((bits & 1), 0) else a3g)
        a5 = (xa_append_fast(xa_air_rt_no_fut_elf_alts(), a4) if al_num_eq((bits & 2), 0) else a4)
        a6 = xa_air_rt_append_sub_elf_alts(bits, a5)
        if ((not al_truthy(arena_p)) and
            (not al_truthy(par_p)) and
            (not al_truthy(try_p)) and
            al_truthy(scalar_p) and
            (al_truthy(cli_main_p) or al_truthy(all_zero_eff))):
            return xa_append_fast(xa_air_rt_cli_min_elf_alts(), a6)
        else:
            return a6

# Build the compact standalone ELF alias list (legacy 3-arg wrapper).
def xa_air_rt_compact_elf_alts(u_refs, extra_roots, daemon_p):
    return xa_air_rt_compact_elf_alts_ext(u_refs, None, extra_roots, daemon_p, None, None, None, True)

# Append closed-world subtype and pool-kind aliases onto `acc` for relocatable `.o`/`.obj` builds (routes dead
# branches directly to `rt_err_type` rather than static-only `rt_lib_*` stubs).
# local
def xa_air_rt_append_sub_obj_alts(bits, acc):
    a0 = (
        cons(
            cons("rt_b_f64_vec_set", "rt_err_type"),
            cons(cons("rt_b_f64_vec_ref", "rt_err_type"), cons(cons("rt_b_f64_vec_len", "rt_err_type"), acc))
        )
        if al_num_eq((bits & 4), 0)
        else acc
    )
    a1 = (
        cons(
            cons("rt_b_f32_vec_set", "rt_err_type"),
            cons(cons("rt_b_f32_vec_ref", "rt_err_type"), cons(cons("rt_b_f32_vec_len", "rt_err_type"), a0))
        )
        if al_num_eq((bits & 8), 0)
        else a0
    )
    a2 = (
        cons(
            cons("rt_b_i64_vec_set", "rt_err_type"),
            cons(cons("rt_b_i64_vec_ref", "rt_err_type"), cons(cons("rt_b_i64_vec_len", "rt_err_type"), a1))
        )
        if al_num_eq((bits & 16), 0)
        else a1
    )
    a3 = (
        cons(
            cons("rt_b_i32_vec_set", "rt_err_type"),
            cons(cons("rt_b_i32_vec_ref", "rt_err_type"), cons(cons("rt_b_i32_vec_len", "rt_err_type"), a2))
        )
        if al_num_eq((bits & 32), 0)
        else a2
    )
    a4 = (
        cons(
            cons("rt_b_u8_vec_set", "rt_err_type"),
            cons(cons("rt_b_u8_vec_ref", "rt_err_type"), cons(cons("rt_b_u8_vec_len", "rt_err_type"), a3))
        )
        if al_num_eq((bits & 64), 0)
        else a3
    )
    a5 = (
        cons(
            cons("rt_b_slice_ref", "rt_err_type"),
            cons(
                cons("rt_b_slice_to_string", "rt_err_type"),
                cons(cons("rt_b_slice_to_symbol", "rt_err_type"), a4)
            )
        )
        if al_num_eq((bits & 128), 0)
        else a4
    )
    a6 = (
        cons(cons("rt_w1d_raws_at", "rt_err_type"), cons(cons("rt_w1d_eq_cross_struct", "rt_err_type"), a5))
        if al_num_eq((bits & 256), 0)
        else a5
    )
    a7 = (
        cons(
            cons("rt_b_pvec_get", "rt_err_type"),
            cons(cons("rt_b_pvec_set", "rt_err_type"), cons(cons("rt_b_pvec_len", "rt_err_type"), a6))
        )
        if al_num_eq((bits & 512), 0)
        else a6
    )
    a8 = (
        cons(
            cons("rt_w1d_map_put_unchecked", "rt_err_type"),
            cons(cons("rt_w1d_hnode_eq", "rt_err_type"), cons(cons("rt_w1d_hash_hnode", "rt_err_type"), a7))
        )
        if al_num_eq((bits & 1024), 0)
        else a7
    )
    a9 = (
        cons(cons("rt_w2p_pfold_chunk_entry", "rt_err_type"), a8)
        if al_num_eq((bits & 2048), 0)
        else a8
    )
    if al_num_eq((bits & 4096), 0):
        return cons(cons("rt_w2p_pmap_chunk_entry", "rt_err_type"), a9)
    else:
        return a9

# True when any symbol in `refs` enters an arena (`rt_arena_enter`).
# local
def xa_air_rt_refs_use_arena_p(refs):
    if (refs is None):
        return None
    elif al_equal(head(refs), "rt_arena_enter"):
        return True
    else:
        return xa_air_rt_refs_use_arena_p(tail(refs))

# Build closed-world compact aliases for relocatable `.o`/Mach-O/Win64 `.obj` objects with module context.
def xa_air_rt_compact_obj_alts_ext(u_refs, extra_roots, lib_p, has_ffi, all_val_p, ffi_flt_p, cmod):
    par_p = al_or(xa_air_rt_refs_use_par_p(u_refs), lambda: xa_air_rt_refs_use_par_p(extra_roots))
    try_p = (
        par_p
        if al_truthy(par_p)
        else al_or(xa_air_rt_refs_use_try_p(u_refs), lambda: xa_air_rt_refs_use_try_p(extra_roots))
    )
    clo_p = (
        par_p
        if al_truthy(par_p)
        else (
            try_p
            if al_truthy(try_p)
            else al_or(xa_air_rt_refs_use_clo_p(u_refs), lambda: xa_air_rt_refs_use_clo_p(extra_roots))
        )
    )
    arena_p = (
        par_p
        if al_truthy(par_p)
        else al_or(xa_air_rt_refs_use_arena_p(u_refs), lambda: xa_air_rt_refs_use_arena_p(extra_roots))
    )
    a0 = xa_append_fast(
        xa_air_rt_standalone_jit_alts(),
        xa_append_fast(
            xa_air_rt_nonjit_sb_alts(),
            [cons("rt_ffi_sb_cap_val", "rt_err_type"), cons("rt_ffi_sb_cap_i64", "rt_err_type")]
        )
    )
    a1a = (
        a0
        if al_truthy(par_p)
        else xa_append_fast(
            [
                cons("rt_w2p_poa_drop", "rt_lib_stop_threads_nopar"),
                cons("rt_w2p_sbin_drop", "rt_w1s_los_drop"),
                cons("rt_w2p_sbin_release_all_tc", "rt_w1s_los_release_all_tc"),
                cons("rt_w2p_sym_young_clear", "rt_lib_stop_threads_nopar")
            ],
            xa_append_fast(xa_air_rt_compact_nopar_alts(), a0)
        )
    )
    a1 = (
        a1a
        if (not al_truthy(lib_p))
        else xa_append_fast(
            [
                cons("rt_w1s_compile_run_p", "rt_lib_stop_threads_nopar"),
                cons("rt_w1s_helper_spawn", "rt_lib_stop_threads_nopar"),
                cons("rt_w1s_env_flag1", "rt_lib_stop_threads_nopar"),
                cons("rt_w1s_env_old_va_cap", "rt_lib_stop_threads_nopar")
            ],
            a1a
        )
    )
    i64_err_p = al_or(
        xa_air_rt_in_list_p("rt_err_i64_val", u_refs),
        lambda: xa_air_rt_in_list_p("rt_err_i64_val", extra_roots)
    )
    a2 = (a1 if al_truthy(clo_p) else cons(cons("rt_err_arity_clo", "rt_err_arity"), a1))
    a2a = (a2 if al_truthy(i64_err_p) else cons(cons("rt_err_i64_msg", "rt_err_type"), a2))
    a2b = (
        a2a
        if al_truthy(arena_p)
        else xa_append_fast(
            [
                cons("rt_arena_unwind_to", "rt_aot_jit_unwind"),
                cons("rt_arena_unwind_to_depth", "rt_aot_jit_unwind"),
                cons("rt_w1s_sync_arenas", "rt_aot_jit_unwind"),
                cons("rt_w1s_arena_grow", "rt_lib_stop_threads_nopar")
            ],
            a2a
        )
    )
    a2c = (
        a2b
        if (al_truthy(lib_p) or al_truthy(has_ffi) or al_truthy(par_p) or al_truthy(try_p))
        else cons(cons("rt_fatal_str", "rt_fatal_str_plain"), a2b)
    )
    no_consts = (
        al_bool((not (cmod is None))) and
        (
            al_bool((xa_cmod_xcmsymord(cmod) is None)) and
            (al_bool((xa_cmod_xcmbigord(cmod) is None)) and al_bool((xa_cmod_xcmquos(cmod) is None)))
        )
    )
    no_sym_p = (
        al_bool((not al_truthy(par_p))) and
        (
            al_bool((not al_truthy(try_p))) and
            (
                al_bool((not al_truthy(all_val_p))) and
                (
                    al_bool((not (cmod is None))) and
                    (
                        al_bool((xa_cmod_xcmsymord(cmod) is None)) and
                        (
                            al_bool((not al_truthy(xa_air_rt_refs_use_sym_p(u_refs)))) and
                            al_bool((not al_truthy(xa_air_rt_refs_use_sym_p(extra_roots))))
                        )
                    )
                )
            )
        )
    )
    a2d = (
        cons(
            cons("rt_intern_buf", "rt_intern_t_only"),
            cons(cons("rt_w1s_gc_sweep_syms_2gen", "rt_freeze_noop"), a2c)
        )
        if al_truthy(no_sym_p)
        else a2c
    )
    bits0 = xa_air_rt_diet_scan_bits(extra_roots, xa_air_rt_diet_scan_bits(u_refs, 0))
    bits = ((bits0 | 1) if al_truthy(ffi_flt_p) else bits0)
    no_alloc_p = (
        (
            (
                (
                    (
                        (
                            (
                                (xa_air_rt_cli_min_u_refs_ok_p(u_refs) if al_num_eq((bits0 & 16383), 0) else None)
                                if (not al_truthy(ffi_flt_p))
                                else None
                            )
                            if (not al_truthy(all_val_p))
                            else None
                        )
                        if (not al_truthy(arena_p))
                        else None
                    )
                    if (not al_truthy(clo_p))
                    else None
                )
                if (not al_truthy(try_p))
                else None
            )
            if (not al_truthy(par_p))
            else None
        )
        if al_truthy(no_consts)
        else None
    )
    no_frz_p = (
        (
            (
                True
                if (not al_truthy(lib_p))
                else (al_bool((xa_cmod_xcmtops(cmod) is None)) if al_truthy(no_sym_p) else None)
            )
            if al_truthy(no_consts)
            else None
        )
        if (not al_truthy(par_p))
        else None
    )
    a2e = (a2d if (not al_truthy(no_frz_p)) else (cons(cons("rt_freeze_const_globals", "rt_freeze_noop"), a2d) if al_truthy(no_alloc_p) else cons(cons("rt_freeze_const_globals", "rt_freeze_soft_init"), a2d)))
    if (not al_num_eq((bits & 16384), 0)):
        return a2e
    else:
        a3 = (xa_append_fast(xa_air_rt_no_fut_elf_alts(), a2e) if al_num_eq((bits & 2), 0) else a2e)
        if al_truthy(all_val_p):
            return a3
        else:
            a4 = (xa_append_fast(xa_air_rt_no_flt_elf_alts(), a3) if al_num_eq((bits & 1), 0) else a3)
            return xa_air_rt_append_sub_obj_alts(bits, a4)

# Build closed-world compact aliases for relocatable `.o`/Mach-O/Win64 `.obj` objects (legacy 5-arg wrapper).
def xa_air_rt_compact_obj_alts(u_refs, extra_roots, lib_p, all_val_p, ffi_flt_p):
    return xa_air_rt_compact_obj_alts_ext(u_refs, extra_roots, lib_p, lib_p, all_val_p, ffi_flt_p, None)

# Combined compact alternative list (JIT + no-par + non-JIT sandbox + no-closure-call arity stub) for object backends.
def xa_air_rt_compact_all_alts():
    return cons(
        cons("rt_err_arity_clo", "rt_err_arity"),
        xa_append_fast(
            xa_air_rt_standalone_jit_alts(),
            xa_append_fast(
                xa_air_rt_compact_nopar_alts(),
                xa_append_fast(xa_air_rt_nonjit_sb_alts(), xa_air_rt_no_fut_elf_alts())
            )
        )
    )

# True when a runtime symbol name can invoke a closure indirectly through `rt_call_clo` / `rt_call_clo_vec`.
# local
def xa_air_rt_ref_uses_clo_p(nm):
    return (
        (
            True
            if al_equal(nm, "rt_call_clo")
            else (
                True
                if al_equal(nm, "rt_call_clo_vec")
                else (
                    True
                    if al_equal(nm, "rt_b_apply")
                    else (
                        True
                        if al_equal(nm, "rt_b_funcall")
                        else (
                            True
                            if al_equal(nm, "rt_b_xa_try")
                            else (
                                True
                                if al_equal(nm, "rt_b_map_fold")
                                else (True if al_equal(nm, "rt_b_pvec_fold") else xa_air_rt_ref_uses_par_p(nm))
                            )
                        )
                    )
                )
            )
        )
        if stringp(nm)
        else None
    )

# True when any symbol in `refs` can invoke a closure indirectly.
# local
def xa_air_rt_refs_use_clo_p(refs):
    if (refs is None):
        return None
    elif al_truthy(xa_air_rt_ref_uses_clo_p(head(refs))):
        return True
    else:
        return xa_air_rt_refs_use_clo_p(tail(refs))

# True when a runtime symbol name can initialize or spawn actors, nodes, futures, work-steal pool workers, or ACR threads.
# local
def xa_air_rt_ref_uses_par_p(nm):
    return (
        al_or(
            string_eq_at(nm, 0, "rt_b_spawn"),
            lambda: al_or(
                string_eq_at(nm, 0, "rt_b_send"),
                lambda: al_or(
                    string_eq_at(nm, 0, "rt_b_recv"),
                    lambda: al_or(
                        string_eq_at(nm, 0, "rt_b_self"),
                        lambda: al_or(
                            string_eq_at(nm, 0, "rt_b_monitor"),
                            lambda: al_or(
                                string_eq_at(nm, 0, "rt_b_node_"),
                                lambda: al_or(
                                    string_eq_at(nm, 0, "rt_b_par_"),
                                    lambda: al_or(
                                        string_eq_at(nm, 0, "rt_b_pmap"),
                                        lambda: al_or(
                                            string_eq_at(nm, 0, "rt_b_pfold"),
                                            lambda: al_or(
                                                string_eq_at(nm, 0, "rt_b_future"),
                                                lambda: al_or(
                                                    string_eq_at(nm, 0, "rt_b_force"),
                                                    lambda: al_or(
                                                        string_eq_at(nm, 0, "rt_b_make_pid"),
                                                        lambda: al_or(
                                                            string_eq_at(nm, 0, "rt_acr_"),
                                                            lambda: al_or(
                                                                string_eq_at(nm, 0, "rt_pal_thread_"),
                                                                lambda: (al_equal(nm, "rt_w2p_enter_multicore") or al_equal(nm, "rt_w2p_pool_init"))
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
        if stringp(nm)
        else None
    )

# True when any symbol in `refs` can spawn runtime concurrency threads (actors, nodes, futures, or pool).
def xa_air_rt_refs_use_par_p(refs):
    if (refs is None):
        return None
    elif al_truthy(xa_air_rt_ref_uses_par_p(head(refs))):
        return True
    else:
        return xa_air_rt_refs_use_par_p(tail(refs))

# True when any `(orig . alt)` edge in `alts` targets routine `tgt`.
# local
def xa_air_rt_alts_has_target_p(alts, tgt):
    if (alts is None):
        return None
    elif al_equal(tail(head(alts)), tgt):
        return True
    else:
        return xa_air_rt_alts_has_target_p(tail(alts), tgt)

# Apply raw alias edges onto `(recs . aliases)` without adding implicit non-JIT defaults.
# local
def xa_air_rt_apply_alias_edges(alts, recs, aliases):
    if (alts is None):
        return cons(recs, aliases)
    else:
        edge = head(alts)
        return xa_air_rt_apply_alias_edges(tail(alts), (None if (recs is None) else map_del(recs, head(edge))), xa_sb_put(head(edge), tail(edge), aliases))

# Override old entry names for the runtime dependency walk. When `alts` is non-nil (any non-JIT standalone or
# compact object build), also installs the unconditional non-JIT sandbox-mode-2 aliases and (when no-par is active)
# `rt_w1s_fut_weak_sweep -> rt_lib_actor_detach_nopar` so wave preparation and selection stay identical.
def xa_air_rt_standalone_jit_aliases(alts, recs, aliases):
    if (alts is None):
        return cons(recs, aliases)
    else:
        base = xa_air_rt_nonjit_sb_alts()
        base1 = (
            cons(cons("rt_w1s_fut_weak_sweep", "rt_lib_actor_detach_nopar"), base)
            if al_truthy(xa_air_rt_alts_has_target_p(alts, "rt_sb_unlock_locks_nopar"))
            else base
        )
        p0 = xa_air_rt_apply_alias_edges(base1, recs, aliases)
        return xa_air_rt_apply_alias_edges(alts, head(p0), tail(p0))

# Select reachable raw routines. A non-nil link mode also trims portable data; `compact` selects no-JIT
# alternatives, and `compact-lib` (or `(compact-lib . alts)`) additionally drops unused error/arena/concurrency roots
# for `--lib` objects. Always preserve complete signatures and the original ABI labels.
def xa_air_rt_shaken_raw_from_refs_opts(target, u_refs, extra_roots, link_mode, index):
    forms = xa_air_rt_full_merged_forms_for(target)
    maps = xa_air_rt_raw_build_maps_and_lbls(forms, {}, {}, xa_air_rt_default_sigs(), None, {})
    body_m = nth(0, maps)
    alias_m0 = nth(1, maps)
    sigs = nth(2, maps)
    err_roots = nth(3, maps)
    lbl_map = xa_air_rt_add_tramp_lbls(nth(4, maps))
    cl_p = (
        al_eq(link_mode, sym("compact-lib")) or
        (pairp(link_mode) and al_eq(head(link_mode), sym("compact-lib")))
    )
    cmp_p = (
        cl_p
        if al_truthy(cl_p)
        else (
            al_eq(link_mode, sym("compact")) or
            (pairp(link_mode) and al_eq(head(link_mode), sym("compact")))
        )
    )
    cl_clo_p = (
        al_or(xa_air_rt_refs_use_clo_p(u_refs), lambda: xa_air_rt_refs_use_clo_p(extra_roots))
        if al_truthy(cl_p)
        else None
    )
    core_roots = ((
        cons("rt_err_arity_clo", xa_air_rt_compact_lib_core_roots())
        if al_truthy(cl_clo_p)
        else xa_air_rt_compact_lib_core_roots()
    ) if al_truthy(cl_p) else (xa_air_rt_compact_core_roots() if al_truthy(cmp_p) else xa_air_rt_shake_core_roots()))
    wl0 = (
        xa_rev_prepend(core_roots, xa_rev_prepend(extra_roots, u_refs))
        if al_truthy(cmp_p)
        else xa_rev_prepend(err_roots, xa_rev_prepend(core_roots, xa_rev_prepend(extra_roots, u_refs)))
    )
    alts = (tail(link_mode) if (pairp(link_mode) and
        (al_eq(head(link_mode), sym("compact")) or al_eq(head(link_mode), sym("compact-lib")))) else ((
        lambda a0:
            (a0 if al_truthy(cl_clo_p) else cons(cons("rt_err_arity_clo", "rt_err_arity"), a0))
    )((
            xa_air_rt_standalone_jit_alts()
            if (al_truthy(xa_air_rt_refs_use_par_p(u_refs)) or
                al_truthy(xa_air_rt_refs_use_par_p(extra_roots)))
            else xa_append_fast(xa_air_rt_standalone_jit_alts(), xa_air_rt_compact_nopar_alts())
        )) if al_truthy(cl_p) else ((
        xa_air_rt_standalone_jit_alts()
        if (al_truthy(xa_air_rt_refs_use_par_p(u_refs)) or
            al_truthy(xa_air_rt_refs_use_par_p(extra_roots)))
        else xa_append_fast(xa_air_rt_standalone_jit_alts(), xa_air_rt_compact_nopar_alts())
    ) if al_eq(link_mode, sym("compact")) else None)))
    alias_m = (alias_m0 if (alts is None) else tail(xa_air_rt_standalone_jit_aliases(alts, None, alias_m0)))
    bclo_tbl = xa_air_rt_bclo_table()
    visited = (
        xa_air_rt_raw_worklist_indexed(wl0, {}, alias_m, body_m, target, bclo_tbl, index)
        if al_truthy(link_mode)
        else xa_air_rt_raw_worklist(wl0, {}, alias_m, body_m, target, bclo_tbl)
    )
    kept_forms0 = xa_air_rt_raw_filter_forms(forms, visited, None)
    kept_forms = (
        xa_air_rt_drop_pal_data(
            kept_forms0,
            xa_air_rt_pal_data_label_set(xa_air_rt_pal_data(), {}),
            al_bool((not (xa_sb_get("rt_ffi_trap_msg", visited) is None))),
            None
        )
        if al_truthy(xa_air_rt_static_target_p(target))
        else kept_forms0
    )
    dr = xa_air_rt_split_mod_items(kept_forms, None, None)
    return [
        (xa_air_rt_raw_live_data(head(dr), visited, None) if al_truthy(link_mode) else head(dr)),
        tail(dr),
        sigs,
        lbl_map,
        visited
    ]

# Pre-shakes raw merged runtime routines before lowering with an explicit `link-mode`, returning (rt-mod . full-lbl-map).
def xa_air_rt_shaken_mod_from_refs_mode(target, u_refs, extra_roots, fix_eff_p, link_mode):
    raw = xa_air_rt_shaken_raw_from_refs_opts(target, u_refs, extra_roots, link_mode, None)
    fns0 = xa_air_rt_lower_routines(nth(1, raw), target, nth(2, raw))
    fns = (xa_air_l_fix_effects_opts(fns0, True) if al_truthy(fix_eff_p) else fns0)
    return cons(xa_air_mk_mod("xa_rt_full", nth(0, raw), fns, ["privileged"]), nth(3, raw))

# Pre-shakes raw merged runtime routines before lowering to skip dead routines, returning (rt-mod . full-lbl-map).
def xa_air_rt_shaken_mod_from_refs_opts(target, u_refs, extra_roots, fix_eff_p):
    return xa_air_rt_shaken_mod_from_refs_mode(target, u_refs, extra_roots, fix_eff_p, None)

# Split the target's complete runtime without lowering it, including its platform-specific stubs.
def xa_air_rt_full_raw_and_lbl_map_for(target):
    forms = xa_air_rt_full_merged_forms_for(target)
    sigs = xa_air_rt_scan_mod_sigs(forms, xa_air_rt_default_sigs())
    dr = xa_air_rt_split_mod_items(forms, None, None)
    return [head(dr), tail(dr), sigs, xa_air_rt_add_tramp_lbls(xa_air_rt_hdr_lbl_loop(forms, {}))]

# Select the x86-64 SysV raw runtime for the template generator and stock x86-64 linker.
def xa_air_rt_full_raw_and_lbl_map():
    return xa_air_rt_full_raw_and_lbl_map_for("x86-64")

# Analyze feature preconditions over the entire x86-64 runtime, never an individually compiled routine.
def xa_air_rt_fpre_table():
    return xa_be_x64_fpx_preconds(head(xa_air_rt_full_mod_and_lbl_map("x86-64")))

# Give raw backend regression fixtures the same exact numeric leaves as the production runtime.
def xa_air_rt_link_fixture(user):
    rt = xa_air_rt_full_mod_and_lbl_map("x86-64")
    fns = xa_air_mod_funcs(head(rt))
    maps = xa_air_rt_shake_build_rt_maps(fns, {}, {}, None)
    roots = xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(user), None)
    live = xa_air_rt_shake_worklist(roots, {}, nth(1, maps), head(maps))
    kept = xa_air_l_fix_effects_opts(xa_air_rt_shake_filter_fns(fns, live, None), True)
    return cons(
        xa_air_mk_mod(
            xa_air_mod_name(user),
            xa_air_mod_data(user),
            xa_append_fast(xa_air_mod_funcs(user), kept),
            xa_air_mod_attrs(user)
        ),
        tail(rt)
    )

# Builds a name -> t membership map over raw (routine ...) forms (stands in for lowered-function lookups).
def xa_air_rt_rform_names_map(rforms, m):
    if (rforms is None):
        return m
    else:
        nm = xa_air_rt_routine_name(head(rforms))
        return xa_air_rt_rform_names_map(tail(rforms), (xa_sb_put(nm, True, m) if stringp(nm) else m))

# Returns one lowered function's distinct builtin-closure labels in first-occurrence order (per-function slice
# of `xa-air-rt-collect-fns-bclos`, so parallel workers can scan their own functions).
def xa_air_rt_fn_bclo_list(fn, tbl):
    blks = xa_air_fn_blocks(fn)
    return reverse(tail(xa_air_rt_collect_blks_bclos(blks, 0, xa_air_v_nblks(blks), tbl, {}, None)))

# Per-function builtin-closure label lists for a lowered function list (module order).
def xa_air_rt_fns_bclo_lists(fns, tbl, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_rt_fns_bclo_lists(tail(fns), tbl, cons(xa_air_rt_fn_bclo_list(head(fns), tbl), acc))

# Appends the not-yet-seen labels of one ordered label list onto a (seen . acc-rev) accumulator pair.
def xa_air_rt_merge_bclo_list(xs, seen, acc):
    if (xs is None):
        return cons(seen, acc)
    elif al_truthy(xa_sb_has_p(head(xs), seen)):
        return xa_air_rt_merge_bclo_list(tail(xs), seen, acc)
    else:
        return xa_air_rt_merge_bclo_list(tail(xs), xa_sb_put(head(xs), True, seen), cons(head(xs), acc))

# Folds per-function builtin-closure lists (in module function order) into a global (seen . acc-rev) pair,
# matching a sequential `xa-air-rt-collect-fns-bclos` scan of the same functions.
def xa_air_rt_merge_fn_bclo_lists(lists, seen, acc):
    if (lists is None):
        return cons(seen, acc)
    else:
        m = xa_air_rt_merge_bclo_list(head(lists), seen, acc)
        return xa_air_rt_merge_fn_bclo_lists(tail(lists), head(m), tail(m))

# Same result as `xa-air-rt-collect-bclo-refs` for a runtime module whose functions were scanned per function
# (`fn-lists`, module order) instead of materialized: then data, `cmod` data and `cmod` quotes are scanned.
def xa_air_rt_bclo_refs_from_fn_lists(fn_lists, data, cmod, tbl):
    r0 = xa_air_rt_merge_fn_bclo_lists(fn_lists, {}, None)
    r1 = xa_air_rt_scan_sexp_bclos(data, tbl, head(r0), tail(r0))
    r2 = (
        r1
        if (cmod is None)
        else xa_air_rt_scan_sexp_bclos(xa_cmod_xcmdata(cmod), tbl, head(r1), tail(r1))
    )
    r3 = (
        r2
        if (cmod is None)
        else xa_air_rt_scan_sexp_bclos(xa_cmod_xcmquos(cmod), tbl, head(r2), tail(r2))
    )
    return reverse(tail(r3))

# Pre-shakes and lowers the portable runtime from a user AIR module's references with explicit link mode.
def xa_air_rt_shaken_mod_and_lbl_map_mode(target, user_lmod, extra_roots, fix_eff_p, link_mode):
    u_refs = (
        None
        if (user_lmod is None)
        else xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(user_lmod), None)
    )
    return xa_air_rt_shaken_mod_from_refs_mode(target, u_refs, extra_roots, fix_eff_p, link_mode)

# Pre-shakes and lowers the portable runtime from a user AIR module's references with optional effect fixup.
def xa_air_rt_shaken_mod_and_lbl_map_opts(target, user_lmod, extra_roots, fix_eff_p):
    return xa_air_rt_shaken_mod_and_lbl_map_mode(target, user_lmod, extra_roots, fix_eff_p, None)

# Pre-shakes and lowers the portable runtime (without effect fixup) together with its full label map.
def xa_air_rt_shaken_mod_and_lbl_map(target, user_lmod, extra_roots):
    return xa_air_rt_shaken_mod_and_lbl_map_opts(target, user_lmod, extra_roots, None)

# Returns only the pre-shaken lowered AIR runtime module for a user program and extra roots.
def xa_air_rt_shaken_mod(target, user_lmod, extra_roots):
    return head(xa_air_rt_shaken_mod_and_lbl_map_opts(target, user_lmod, extra_roots, None))

# Deduplicates runtime symbol names while preserving stable export order for the JIT symbol table.
def xa_air_rt_jit_syms_dedup(xs, seen, acc):
    if (xs is None):
        return reverse(acc)
    else:
        s = head(xs)
        if (stringp(s) and (xa_sb_get(s, seen) is None)):
            return xa_air_rt_jit_syms_dedup(tail(xs), xa_sb_put(s, True, seen), cons(s, acc))
        else:
            return xa_air_rt_jit_syms_dedup(tail(xs), seen, acc)

# Emits rt_tail_guard_chk, the standalone return-value check of the x86-64 tail guard: rax = return value
# (preserved), r11 = guard code (0..21); clears gs:224 (MV marker) and clobbers only r10/r11.
# local
def xa_air_rt_emit_tail_guard_chk_x64_onto(acc):
    return xa_asm(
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

# Emits the x86-64 O(1)-stack return-guard and MV-truncation trampoline (`rt_tail_guard`, `rt_tail_guard_ret`,
# `rt_tail_guard_chk`) onto an xa-asm accumulator.
# Entry (via jmp after caller epilogue): rdi..r9 = args 0..5, r10 = clo, r11 = target code addr,
# rax = guard code (0 = MV truncation only, 1..23 = primitive type guard + MV truncation).
# Pushes at most one 0-GC-slot frame ([rbp-8] = 0, [rbp-16] = 49-bit exact-order guard state):
#   bits  2..23: mask_B  (non-fix guards inner to the most recent fix guard)
#   bit   24   : has_fix (whether code 1 / i64 guard is active)
#   bits 25..48: mask_A  (non-fix guards outer to the most recent fix guard, shifted by 25)
def xa_air_rt_emit_tail_guard_x64_onto(acc):
    return xa_asm(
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

# Raw-pointer FD builtins (`sys-fd-read-ptr`, `sys-fd-read-exact-ptr`, `sys-fd-write-ptr`, which need `io` + `ffi`):
# their entry routines and builtin closures.
def xa_air_rt_raw_fd_ptr_sym_p(s):
    return (
        al_equal(s, "rt_b_sys_fd_read_ptr") or
        (
            al_equal(s, "rt_b_sys_fd_read_exact_ptr") or
            (
                al_equal(s, "rt_b_sys_fd_write_ptr") or
                (
                    al_equal(s, "rt_clo_sys_fd_read_ptr") or
                    (al_equal(s, "rt_clo_sys_fd_read_exact_ptr") or al_equal(s, "rt_clo_sys_fd_write_ptr"))
                )
            )
        )
    )

# Predicate excluding --lib/PAL/FFI routines from the static zero-libc ELF64 JIT symbol table. JIT units, Tier-1
# sandboxes included, are never granted `ffi`, so nothing that touches raw memory is linkable from one: `rt_ffi_*`,
# the in-place `rt_fbip_ffi_*`, the `rt_clo_ffi_*` builtin closures and the raw-pointer `sys-fd-*-ptr` symbols.
def xa_air_rt_jit_skip_key_p(s):
    return (
        (
            True
            if ((al_len(s) >= 7) and al_equal(al_sub(s, 0, 7), "rt_lib_"))
            else (
                True
                if ((al_len(s) >= 7) and al_equal(al_sub(s, 0, 7), "rt_pal_"))
                else (
                    True
                    if ((al_len(s) >= 7) and al_equal(al_sub(s, 0, 7), "rt_ffi_"))
                    else (
                        True
                        if ((al_len(s) >= 12) and al_equal(al_sub(s, 0, 12), "rt_fbip_ffi_"))
                        else (
                            True
                            if ((al_len(s) >= 11) and al_equal(al_sub(s, 0, 11), "rt_clo_ffi_"))
                            else al_or(xa_air_rt_raw_fd_ptr_sym_p(s), lambda: al_equal(s, "rt_init_main_tc"))
                        )
                    )
                )
            )
        )
        if stringp(s)
        else None
    )

# Tail-recursively filters out --lib/PAL/FFI symbols from the static JIT symbol list.
def xa_air_rt_jit_filter_keys(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        x = head(xs)
        return xa_air_rt_jit_filter_keys(tail(xs), (acc if al_truthy(xa_air_rt_jit_skip_key_p(x)) else cons(x, acc)))

# Builds the complete exported JIT symbol list (runtime functions, trampolines, BSS globals, and rt_clo_* closures);
# every source passes the skip filter, so no hand-assembled leaf or RW global in a raw-memory namespace is exported.
def xa_air_rt_jit_syms_from(lmap):
    bclo = xa_air_rt_bclo_table()
    tramps = [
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
    ]
    globals = [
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
    ]
    all = xa_append_fast(map_keys(lmap), xa_append_fast(tramps, xa_append_fast(globals, map_keys(bclo))))
    return xa_air_rt_jit_syms_dedup(xa_air_rt_jit_filter_keys(all, None), {}, None)

# Returns the full deduplicated JIT runtime symbol table derived from the full merged label map.
def xa_air_rt_jit_syms():
    return xa_air_rt_jit_syms_from(xa_air_rt_full_fn_lbl_map())

# Exclude closed-entry x64 routines from the JIT address table; only guarded runtime callers may reach them.
def xa_air_rt_jit_syms_x64(lmap, p):
    return xa_air_rt_jit_drop_fpre(xa_air_rt_jit_syms_from(lmap), p, None)

# Preserve export ordering while omitting entries that depend on an incoming feature proof.
# local
def xa_air_rt_jit_drop_fpre(names, p, rev):
    if (names is None):
        return reverse(rev)
    else:
        nm = head(names)
        return xa_air_rt_jit_drop_fpre(tail(names), p, (rev if al_truthy(xa_sb_get_val(nm, p)) else cons(nm, rev)))

# Tests whether a symbol references any JIT or sandbox runtime entry point or closure.
def xa_air_rt_jit_ref_p(sym_2):
    return (
        al_equal(sym_2, "rt_b_xa_jit_call") or
        (
            al_equal(sym_2, "rt_b_xa_jit_sandbox") or
            (
                al_equal(sym_2, "rt_b_xa_jit_sandbox_stats") or
                (
                    al_equal(sym_2, "rt_b_xa_jit_sandbox_isolated") or
                    (
                        al_equal(sym_2, "rt_build_jit_symalist") or
                        (
                            al_equal(sym_2, "rt_clo_xa_jit_call") or
                            (
                                al_equal(sym_2, "rt_clo_xa_jit_sandbox") or
                                (
                                    al_equal(sym_2, "rt_clo_xa_jit_sandbox_stats") or
                                    al_equal(sym_2, "rt_clo_xa_jit_sandbox_isolated")
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Reports whether any symbol in a reference list invokes JIT or sandbox runtime support.
def xa_air_rt_any_jit_ref_p(refs):
    if (refs is None):
        return None
    elif al_truthy(xa_air_rt_jit_ref_p(head(refs))):
        return True
    else:
        return xa_air_rt_any_jit_ref_p(tail(refs))

# Tests whether a compiled module defines a JIT compiler entry function (xa-jit-compile*).
def xa_air_rt_jit_fn_name_p(nm):
    return (
        al_equal(nm, "xa-jit-compile") or
        (
            al_equal(nm, "xa-jit-compile-sandbox") or
            (al_equal(nm, "xa_jit_compile") or al_equal(nm, "xa_jit_compile_sandbox"))
        )
    )

# Reports whether any function in a module is a JIT compiler entry point.
def xa_air_rt_any_jit_fn_p(fns):
    if (fns is None):
        return None
    elif al_truthy(xa_air_rt_jit_fn_name_p(xa_air_fn_name(head(fns)))):
        return True
    else:
        return xa_air_rt_any_jit_fn_p(tail(fns))

# Determines whether a lowered module requires the full JIT symbol table and unshaken runtime exports.
def xa_air_rt_mod_uses_jit_p(lmod):
    if (lmod is None):
        return None
    else:
        return al_or(
            xa_air_rt_any_jit_fn_p(xa_air_mod_funcs(lmod)),
            lambda: al_or(
                xa_air_rt_any_jit_ref_p(xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(lmod), None)),
                lambda: xa_air_rt_any_jit_ref_p(xa_air_rt_collect_bclo_refs(lmod, None))
            )
        )

# Filters candidate JIT symbol names to those actually defined in the linked symbol map.
def xa_air_rt_filter_defined_syms(syms, def_map, acc):
    if (syms is None):
        return reverse(acc)
    else:
        s = head(syms)
        return xa_air_rt_filter_defined_syms(tail(syms), def_map, (acc if (xa_sb_get(s, def_map) is None) else cons(s, acc)))

# Builds a name-presence map from a list of AIR functions for subset parity assertions.
def xa_air_rt_fn_names_map(fns, m):
    if (fns is None):
        return m
    else:
        return xa_air_rt_fn_names_map(tail(fns), xa_sb_put(xa_air_fn_name(head(fns)), True, m))

# Checks that every function in a list is present in a target name map.
def xa_air_rt_fn_subset_p(fns, target_m):
    if (fns is None):
        return True
    elif (xa_sb_get(xa_air_fn_name(head(fns)), target_m) is None):
        return None
    else:
        return xa_air_rt_fn_subset_p(tail(fns), target_m)

# True when IR instructions a, b are `(15 r lbl)` (lea-rip) then `(71 360 r)`: lbl becomes the gs:[360] landing pad
# that rt_sb_longjmp jumps to.
def xa_air_rt_m4b_pad_pair_p(a, b):
    return (
        pairp(a) and
        (
            pairp(b) and
            (
                al_equal(head(a), 15) and
                (al_equal(head(b), 71) and (al_equal(nth(1, b), 360) and al_equal(nth(2, b), nth(1, a))))
            )
        )
    )

# Collects, in order, every rt_sb_longjmp landing-pad label the M4b x86-64 trampoline IR xs publishes in gs:[360].
def xa_air_rt_m4b_unwind_pads(xs, acc):
    if ((xs is None) or (tail(xs) is None)):
        return reverse(acc)
    elif al_truthy(xa_air_rt_m4b_pad_pair_p(head(xs), head(tail(xs)))):
        return xa_air_rt_m4b_unwind_pads(tail(tail(xs)), cons(nth(2, head(xs)), acc))
    else:
        return xa_air_rt_m4b_unwind_pads(tail(xs), acc)

# Returns the IR instructions after the label `(0 lbl)` in xs, or nil when xs never defines lbl.
def xa_air_rt_m4b_after_label(xs, lbl):
    if (xs is None):
        return None
    elif (pairp(head(xs)) and al_equal(head(head(xs)), 0) and al_equal(nth(1, head(xs)), lbl)):
        return tail(xs)
    else:
        return xa_air_rt_m4b_after_label(tail(xs), lbl)

# True when the straight-line prefix xs of a landing pad (up to its first label, branch, call, ret or jmp-r) reloads
# each GC-root callee-saved register rbx/r14/r15 from an rbp frame slot (`(2 reg 5 off)`) and keeps it; flags r3/r14/r15
# record the reloads seen so far, and a later mov-rr / mov-ri / gs load into that register clears its flag.
def xa_air_rt_m4b_pad_reloads_p(xs, r3, r14, r15):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else -1)
        stop = (
            al_equal(op, 0) or
            (
                al_equal(op, 5) or
                (al_equal(op, 7) or (al_equal(op, 9) or (al_equal(op, 21) or al_equal(op, 60))))
            )
        )
        ld = (al_equal(op, 2) and al_equal(nth(2, ins), 5))
        wr = (al_equal(op, 1) or (al_equal(op, 4) or al_equal(op, 70)))
        dst = (nth(1, ins) if (al_truthy(ld) or al_truthy(wr)) else -1)
        if al_truthy(stop):
            return ((r15 if al_truthy(r14) else None) if al_truthy(r3) else None)
        else:
            return xa_air_rt_m4b_pad_reloads_p(tail(xs), (ld if al_equal(dst, 3) else r3), (ld if al_equal(dst, 14) else r14), (ld if al_equal(dst, 15) else r15))

# Returns the landing pads in lbls whose straight-line prefix in the trampoline IR ir reaches a call (or any branch)
# before reloading rbx/r14/r15 from the counted frame. rt_sb_longjmp restores the entry-time TC+376..392 copies,
# which no GC updates, and rt_gc_entry pushes those registers as roots.
def xa_air_rt_m4b_stale_pads(ir, lbls, acc):
    if (lbls is None):
        return reverse(acc)
    else:
        return xa_air_rt_m4b_stale_pads(ir, tail(lbls), (
            acc
            if al_truthy(xa_air_rt_m4b_pad_reloads_p(xa_air_rt_m4b_after_label(ir, head(lbls)), None, None, None))
            else cons(head(lbls), acc)
        ))

# True when the string s is an element of the list xs.
def xa_air_rt_m4b_str_in_p(s, xs):
    if (xs is None):
        return None
    elif al_equal(head(xs), s):
        return True
    else:
        return xa_air_rt_m4b_str_in_p(s, tail(xs))

# Verifies the full M4b merged runtime on x86-64 and aarch64, label-map parity, pre-shaken vs post-shaken soundness,
# that every x86-64 rt_sb_longjmp landing pad reloads its GC-updated rbx/r14/r15 before any call, that the JIT
# symbol list exports no raw-memory, --lib or PAL symbol, and that the BMI2 probe matches its ALIEN_NO_BMI2 key.
def xa_air_rt_m4b_selftest():
    m_x64 = xa_air_rt_full_mod("x86-64")
    m_a64 = xa_air_rt_full_mod("aarch64")
    vx64 = xa_air_verify_mod_opts(m_x64, True)
    va64 = xa_air_verify_mod_opts(m_a64, True)
    e0 = (
        None
        if al_truthy(head(vx64))
        else cons(("x64 full verify failed: " + str(nth(1, vx64))), None)
    )
    e1 = (e0 if al_truthy(head(va64)) else cons(("a64 full verify failed: " + str(nth(1, va64))), e0))
    lmap = xa_air_rt_full_fn_lbl_map()
    lowered_lmap = xa_air_rt_add_tramp_lbls(xa_air_rt_build_fn_lbl_loop(xa_air_mod_funcs(m_x64), {}))
    e2 = (
        e1
        if (al_equal(lmap, lowered_lmap) and
            al_equal(tail(xa_sb_get("rt_b_sha256", lmap)), ["rt_b_sha256", None, 1]) and
            al_equal(tail(xa_sb_get("rt_b_hmac_sha256", lmap)), ["rt_b_hmac_sha256", None, 2]) and
            al_equal(tail(xa_sb_get("rt_b_funcall", lmap)), ["rt_b_funcall", None, -1]) and
            al_equal(tail(xa_sb_get("rt_b_apply", lmap)), ["rt_b_apply", None, -1]) and
            al_equal(tail(xa_sb_get("rt_b_xa_jit_sandbox", lmap)), ["rt_b_xa_jit_sandbox", None, -1]) and
            al_equal(tail(xa_sb_get("rt_clone_thread", lmap)), ["rt_clone_thread", None, 4]) and
            al_equal(tail(xa_sb_get("rt_jit_invoke_tramp", lmap)), ["rt_jit_invoke_tramp", None, 7]) and
            al_equal(tail(xa_sb_get("rt_call_clo_vec", lmap)), ["rt_call_clo_vec", None, 2]) and
            al_equal(tail(xa_sb_get("rt_lib_run_init_on_tc", lmap)), ["rt_lib_run_init_on_tc", None, 1]) and
            al_equal(tail(xa_sb_get("xa_init_program", lmap)), ["xa_init_program", None, 0]) and
            al_equal(tail(xa_sb_get("rt_aead_hw_probe", lmap)), ["rt_aead_hw_probe", None, 1]) and
            al_equal(tail(xa_sb_get("rt_aead_aes128_ecb_hw", lmap)), ["rt_aead_aes128_ecb_hw", None, 1]) and
            al_equal(tail(xa_sb_get("rt_aead_aes128_gcm_hw", lmap)), ["rt_aead_aes128_gcm_hw", None, 1]) and
            al_equal(tail(xa_sb_get("rt_aead_aes256_gcm_hw", lmap)), ["rt_aead_aes256_gcm_hw", None, 1]) and
            al_equal(tail(xa_sb_get("rt_aead_chacha20_avx2", lmap)), ["rt_aead_chacha20_avx2", None, 1]))
        else cons("full fn-lbl-map check failed", e1)
    )
    shk_x64 = xa_air_rt_shake_mod(None, m_x64, None)
    shk_pr_x64 = xa_air_rt_shaken_mod_and_lbl_map_opts("x86-64", None, None, True)
    shkn_x64 = head(shk_pr_x64)
    shk_a64 = xa_air_rt_shake_mod(None, m_a64, None)
    shkn_a64 = head(xa_air_rt_shaken_mod_and_lbl_map_opts("aarch64", None, None, True))
    vshk_x64 = xa_air_verify_mod_opts(shkn_x64, True)
    vshk_a64 = xa_air_verify_mod_opts(shkn_a64, True)
    e3 = (
        e2
        if (al_truthy(head(vshk_x64)) and
            al_truthy(head(vshk_a64)) and
            al_equal(tail(shk_pr_x64), lmap) and
            al_truthy(xa_air_rt_fn_subset_p(xa_air_mod_funcs(shk_x64), xa_air_rt_fn_names_map(xa_air_mod_funcs(shkn_x64), {}))) and
            al_truthy(xa_air_rt_fn_subset_p(xa_air_mod_funcs(shk_a64), xa_air_rt_fn_names_map(xa_air_mod_funcs(shkn_a64), {}))))
        else cons("shaken-mod parity/verify failed", e2)
    )
    tramp_ir = xa_air_m4b_trampoline_ir()
    pads = xa_air_rt_m4b_unwind_pads(tramp_ir, None)
    stale = xa_air_rt_m4b_stale_pads(tramp_ir, pads, None)
    e4 = (cons(("m4b unwind landing pads not found: " + str(pads)), e3) if (not (al_truthy(xa_air_rt_m4b_str_in_p("rt_sb_catch", pads)) and
        al_truthy(xa_air_rt_m4b_str_in_p("rt_try_catch", pads)))) else (e3 if (stale is None) else cons(("m4b unwind landing pads use stale TC+376..392 rbx/r14/r15: " + str(stale)), e3)))
    leaks = xa_air_rt_jit_raw_leaks(xa_air_rt_jit_syms_from(lmap), None)
    e5a = (
        e4
        if (leaks is None)
        else cons(("rt_jit_symtab exports raw-memory/--lib/PAL symbols: " + str(leaks)), e4)
    )
    probe = [
        "rt_b_sys_fd_pread_ptr",
        "rt_clo_sys_fd_writev_ptr",
        "rt_clo_pal_mmap",
        "rt_fbip_lib_init",
        "rt_w1x_ffi_peek",
        "rt_b_sys_fd_read",
        "rt_w1s_mmap_anon",
        "rt_calibrate_ptr"
    ]
    plk = xa_air_rt_jit_raw_leaks(probe, None)
    e5 = (
        e5a
        if al_equal(plk, [
            "rt_b_sys_fd_pread_ptr",
            "rt_clo_sys_fd_writev_ptr",
            "rt_clo_pal_mmap",
            "rt_fbip_lib_init",
            "rt_w1x_ffi_peek"
        ])
        else cons(("xa-air-rt-jit-raw-leaks misses Phase 23 raw-symbol shapes: " + str(plk)), e5a)
    )
    bkey = xa_rt_bmi2_probe_key(xa_rt_ffi_bmi2_x64_ir(), 0, None, 0)
    e6 = (
        e5
        if al_equal(bkey, "ALIEN_NO_BMI2=")
        else cons(("rt_ffi_bmi2_probe env key is not ALIEN_NO_BMI2=: " + str(bkey)), e5)
    )
    if (e6 is None):
        return [True, "xa-air-rt-m4b-selftest", xa_list_len(xa_air_mod_funcs(m_x64))]
    else:
        return [None, "xa-air-rt-m4b-selftest", reverse(e6)]

# JIT-exported names (in order) that `xa-air-rt-jit-raw-leak-p` flags; nil when `rt_jit_symtab` is clean.
def xa_air_rt_jit_raw_leaks(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        s = head(xs)
        return xa_air_rt_jit_raw_leaks(tail(xs), (cons(s, acc) if al_truthy(xa_air_rt_jit_raw_leak_p(s)) else acc))

# Whether JIT-exported name `s` reaches raw-memory, --lib or PAL code: a skip-listed name, any name containing the
# `_ffi_`, `_pal_` or `_lib_` marker (escaped namespaces such as `rt_fbip_ffi_*` or `rt_clo_pal_*` carry them too), or
# any raw-pointer FD routine or closure `rt_{b,clo}_sys_fd_*_ptr` (the Phase 23 opus_r16 jit_symtab scan's pattern).
def xa_air_rt_jit_raw_leak_p(s):
    return al_or(
        xa_air_rt_jit_skip_key_p(s),
        lambda: (
            stringp(s) and
            (
                al_bool((string_find(s, "_ffi_", 0) >= 0)) or
                (
                    al_bool((string_find(s, "_pal_", 0) >= 0)) or
                    (
                        al_bool((string_find(s, "_lib_", 0) >= 0)) or
                        (
                            (
                                al_bool(al_num_eq(string_find(s, "rt_b_sys_fd_", 0), 0)) or
                                al_bool(al_num_eq(string_find(s, "rt_clo_sys_fd_", 0), 0))
                            ) and
                            (al_bool((al_len(s) >= 4)) and al_equal(al_sub(s, al_wrap((al_len(s) - 4)), al_len(s)), "_ptr"))
                        )
                    )
                )
            )
        )
    )

# Asserts that every GC/allocator routine carries noguard and never declares a GC-traced val SSA slot.
def xa_air_rt_check_gc_nogc_slots(fns, names, errs):
    if (names is None):
        return errs
    else:
        nm = head(names)
        fn = xa_air_rt_find_fn(fns, nm)
        if (fn is None):
            return xa_air_rt_check_gc_nogc_slots(fns, tail(names), cons(("missing GC fn: " + nm), errs))
        else:
            has_val = xa_air_rt_valtbl_has_val_p(xa_air_fn_valord(fn), xa_air_fn_valtbl(fn))
            has_ng = xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "noguard")
            e1 = (cons(("GC fn uses val type (N>0): " + nm), errs) if al_truthy(has_val) else errs)
            e2 = (e1 if al_truthy(has_ng) else cons(("GC fn missing noguard: " + nm), e1))
            return xa_air_rt_check_gc_nogc_slots(fns, tail(names), e2)

# Finds a lowered AIR function by exact string name in a module's function list.
def xa_air_rt_find_fn(fns, nm):
    if (fns is None):
        return None
    elif al_equal(xa_air_fn_name(head(fns)), nm):
        return head(fns)
    else:
        return xa_air_rt_find_fn(tail(fns), nm)

# Checks whether a lowered function's SSA value table contains any GC-traced "val"-typed slot.
def xa_air_rt_valtbl_has_val_p(vord, valtbl):
    if (vord is None):
        return None
    else:
        e = xa_sb_get(head(vord), valtbl)
        ty = (None if (e is None) else nth(1, tail(e)))
        if (stringp(ty) and al_equal(ty, "val")):
            return True
        else:
            return xa_air_rt_valtbl_has_val_p(tail(vord), valtbl)

# Checks whether any instruction in a block issues a direct call to a named target routine.
def xa_air_rt_insts_call_p(insts, i, n, target):
    if (i >= n):
        return None
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = xa_air_inst_op(ins)
        args = xa_air_inst_args(ins)
        if (al_equal(op, "call") and pairp(args) and al_equal(head(args), [sym("imm-sym"), target])):
            return True
        else:
            return xa_air_rt_insts_call_p(insts, al_wrap((i + 1)), n, target)

# Checks whether any block in a function calls or tailcalls a named target routine.
def xa_air_rt_blks_call_p(blocks, b, nb, target):
    if (b >= nb):
        return None
    else:
        blk = xa_air_v_blk_at(blocks, b)
        insts = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        targs = (None if (tm is None) else xa_air_term_args(tm))
        if (al_truthy(xa_air_rt_insts_call_p(insts, 0, xa_air_v_ninsts(insts), target)) or
            ((not (tm is None)) and
                al_equal(xa_air_term_op(tm), "tailcall") and
                pairp(targs) and
                al_equal(head(targs), [sym("imm-sym"), target]))):
            return True
        else:
            return xa_air_rt_blks_call_p(blocks, al_wrap((b + 1)), nb, target)

# Reports whether a lowered AIR function directly calls or tailcalls a given target symbol.
def xa_air_rt_fn_calls_p(fn, target):
    blocks = xa_air_fn_blocks(fn)
    return xa_air_rt_blks_call_p(blocks, 0, xa_air_v_nblks(blocks), target)

# Returns the first non-void return operand found across a function's basic blocks.
def xa_air_rt_blks_ret_op(blocks, b, nb):
    if (b >= nb):
        return None
    else:
        blk = xa_air_v_blk_at(blocks, b)
        tm = xa_air_blk_term(blk)
        targs = (None if (tm is None) else xa_air_term_args(tm))
        if ((not (tm is None)) and al_equal(xa_air_term_op(tm), "ret") and pairp(targs)):
            return head(targs)
        else:
            return xa_air_rt_blks_ret_op(blocks, al_wrap((b + 1)), nb)

# Extracts the return operand of a single-return test function for selftest assertions.
def xa_air_rt_fn_ret_op(fn):
    blocks = xa_air_fn_blocks(fn)
    return xa_air_rt_blks_ret_op(blocks, 0, xa_air_v_nblks(blocks))

# Selftest probe: lowers a one-routine module returning (arch-id) for the named target descriptor and reports
# whether it folded to the constant want (1 for AArch64 targets, 0 for x86-64).
def xa_air_rt_selftest_arch_td_p(tname, want):
    m = xa_air_rt_lower_mod_groups(
        "m4b_arch_td",
        xa_tgt_lookup(tname),
        None,
        [[[sym("routine"), "f_arch_td", None, sym("->"), [sym("i64")], [sym("ret"), [sym("arch-id")]]]]]
    )
    f = xa_air_rt_find_fn(xa_air_mod_funcs(m), "f_arch_td")
    return (al_bool((not (f is None))) and al_equal(xa_air_rt_fn_ret_op(f), [sym("imm-i"), want]))

# Selftest group: verifies both core modules, their x86-64 print/parse roundtrip, the noguard GC slot
# invariant and the function-label map entries; returns the reversed error list.
# local
def xa_air_rt_selftest_core_checks(m_x64, m_a64):
    vx64 = xa_air_verify_mod_opts(m_x64, True)
    va64 = xa_air_verify_mod_opts(m_a64, True)
    e0 = (None if al_truthy(head(vx64)) else cons(("x64 verify failed: " + str(nth(1, vx64))), None))
    e1 = (e0 if al_truthy(head(va64)) else cons(("a64 verify failed: " + str(nth(1, va64))), e0))
    px64 = xa_air_parse_str(xa_air_print_mod(m_x64))
    e2 = (e1 if al_truthy(head(px64)) else cons(("x64 print/parse failed: " + str(tail(px64))), e1))
    e3 = xa_air_rt_check_gc_nogc_slots(xa_air_mod_funcs(m_x64), [
        "rt_alloc",
        "rt_alloc_slow",
        "rt_gc_copy",
        "rt_gc_scan_range",
        "rt_gc_scan_obj",
        "rt_gc_sweep_syms",
        "rt_gc_run",
        "rt_gc_grow_for"
    ], e2)
    lmap = xa_air_rt_core_fn_lbl_map()
    e4 = (
        e3
        if (al_equal(tail(xa_sb_get("rt_b_cons", lmap)), ["rt_b_cons", None, 2]) and
            al_equal(tail(xa_sb_get("rt_b_vec", lmap)), ["rt_b_vec", None, -1]) and
            al_equal(tail(xa_sb_get("rt_b_not", lmap)), ["rt_b_not", None, 1]) and
            al_equal(tail(xa_sb_get("rt_intern_buf", lmap)), ["rt_intern_buf", None, 2]) and
            al_equal(tail(xa_sb_get("rt_err_type", lmap)), ["rt_err_type", None, 0]))
        else cons("fn-lbl-map check failed", e3)
    )
    return e4

# Selftest group: lowers target-specific impl with break, continue and shadowing for AArch64 and verifies it.
# local
def xa_air_rt_selftest_impl_check(e4):
    tmod = xa_air_rt_lower_mod(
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
                    [[sym("sum"), sym("i64"), 0], [sym("i"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("n")],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                        [sym("let"), [[sym("i"), sym("i64"), 99]], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]],
                        [sym("if"), [sym("=="), sym("i"), 2], [sym("continue")]],
                        [sym("if"), [sym(">"), sym("i"), 5], [sym("break")]],
                        [
                            sym("impl"),
                            [sym("x86-64"), [sym("set!"), sym("sum"), [sym("+"), sym("sum"), sym("i")]]],
                            [sym("aarch64"), [sym("set!"), sym("sum"), [sym("+"), sym("sum"), [sym("*"), sym("i"), 2]]]],
                            [sym("portable"), [sym("set!"), sym("sum"), [sym("+"), sym("sum"), sym("i")]]]
                        ]
                    ],
                    [sym("ret"), sym("sum")]
                ]
            ]
        ],
        "aarch64"
    )
    vt = xa_air_verify_mod_opts(tmod, True)
    e5 = (e4 if al_truthy(head(vt)) else cons(("t_impl verify failed: " + str(nth(1, vt))), e4))
    return e5

# Selftest group: the rt_gc_grow_for gc_entry and equal-branch set! regressions.
# local
def xa_air_rt_selftest_grow_eqset(m_x64, m_a64, e5):
    grow_x64 = xa_air_rt_find_fn(xa_air_mod_funcs(m_x64), "rt_gc_grow_for")
    grow_a64 = xa_air_rt_find_fn(xa_air_mod_funcs(m_a64), "rt_gc_grow_for")
    e6 = (
        e5
        if ((not (grow_x64 is None)) and
            (not (grow_a64 is None)) and
            al_truthy(xa_air_rt_fn_calls_p(grow_x64, "rt_gc_entry")) and
            (not al_truthy(xa_air_rt_fn_calls_p(grow_x64, "rt_gc_run"))) and
            al_truthy(xa_air_rt_fn_calls_p(grow_a64, "rt_gc_entry")) and
            (not al_truthy(xa_air_rt_fn_calls_p(grow_a64, "rt_gc_run"))))
        else cons("rt_gc_grow_for gc_entry check failed", e5)
    )
    eqset_mod = xa_air_rt_lower_mod(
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
                    [[sym("x"), sym("i64"), 10]],
                    [
                        sym("if"),
                        [sym("!="), sym("c"), 0],
                        [sym("set!"), sym("x"), sym("y")],
                        [sym("set!"), sym("x"), sym("y")]
                    ],
                    [sym("ret"), sym("x")]
                ]
            ]
        ],
        "x86-64"
    )
    veq = xa_air_verify_mod_opts(eqset_mod, True)
    eqset_fn = xa_air_rt_find_fn(xa_air_mod_funcs(eqset_mod), "f_eq_set")
    e7 = (
        e6
        if (al_truthy(head(veq)) and
            (not (eqset_fn is None)) and
            al_equal(xa_air_rt_fn_ret_op(eqset_fn), [sym("var"), "y"]))
        else cons("t_eq_set check failed", e6)
    )
    return e7

# Selftest fixture: the M4b Alien-S v2 frontend data form and routines (memory, float, bit, atomic and
# closure ops) lowered for both targets by xa-air-rt-selftest-m4b-checks.
# local
def xa_air_rt_selftest_m4b_forms():
    return [
        [sym("data"), "d_m4b", "string", "m4b"],
        [sym("routine"), "f_arch", None, sym("->"), [sym("i64")], [sym("ret"), 999]],
        [
            sym("routine"),
            "f_mem_jit",
            None,
            sym("->"),
            [sym("i64")],
            [
                sym("let"),
                [[sym("p"), sym("ptr"), [sym("alloca"), 64]]],
                [sym("icache-flush"), [sym("ptr->i64"), sym("p")], 64],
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
                        [sym("if"), sym("ok"), 1, 0]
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
                    [sym("r1"), sym("i64"), [sym("rotr32"), sym("x"), 7]],
                    [sym("r2"), sym("i32"), [sym("rotr32"), sym("sw"), 5]],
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
                    [sym("p"), sym("ptr"), [sym("alloca"), 64]],
                    [sym("acc"), sym("i64"), 0],
                    [sym("i"), sym("i64"), 0]
                ],
                [sym("store-rel"), sym("i64"), sym("p"), 0, 10],
                [
                    sym("let"),
                    [
                        [sym("la"), sym("i64"), [sym("load-acq"), sym("i64"), sym("p"), 0]],
                        [sym("lv"), sym("i64"), [sym("load-vol"), sym("i64"), sym("p"), 0]],
                        [sym("xa"), sym("i64"), [sym("xadd"), sym("i64"), sym("p"), 0, 5]],
                        [sym("xx"), sym("i64"), [sym("xchg"), sym("i64"), sym("p"), 0, 20]]
                    ],
                    [sym("fence")],
                    [sym("spin-hint")],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), 2],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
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
                                        [sym("cas"), sym("i64"), sym("p"), 0, 20, 30],
                                        [
                                            sym("set!"),
                                            sym("acc"),
                                            [
                                                sym("+"),
                                                sym("acc"),
                                                sym("m"),
                                                sym("old"),
                                                [sym("if"), [sym("and"), sym("ov1"), sym("ov2"), sym("ov3"), sym("ok")], 1, 0]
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
    ]

# Selftest group: lowers the M4b fixture merged with an override group on both targets and checks
# verification, routine merging and (arch-id) folding.
# local
def xa_air_rt_selftest_m4b_checks(e7):
    m4b_forms_a = xa_air_rt_selftest_m4b_forms()
    m4b_data = [head(m4b_forms_a)]
    m4b_r1 = tail(m4b_forms_a)
    m4b_r2 = [
        [sym("routine"), "f_arch", None, sym("->"), [sym("i64")], [sym("ret"), [sym("arch-id")]]],
        [sym("routine"), "f_merged_new", None, sym("->"), [sym("i64")], [sym("ret"), 77]]
    ]
    m4b_x64 = xa_air_rt_lower_mod_groups("m4b_test", "x86-64", m4b_data, [m4b_r1, m4b_r2])
    m4b_a64 = xa_air_rt_lower_mod_groups("m4b_test", "aarch64", m4b_data, [m4b_r1, m4b_r2])
    vm4b_x64 = xa_air_verify_mod_opts(m4b_x64, True)
    vm4b_a64 = xa_air_verify_mod_opts(m4b_a64, True)
    e8 = (
        e7
        if al_truthy(head(vm4b_x64))
        else cons(("m4b x64 verify failed: " + str(nth(1, vm4b_x64))), e7)
    )
    e9 = (
        e8
        if al_truthy(head(vm4b_a64))
        else cons(("m4b a64 verify failed: " + str(nth(1, vm4b_a64))), e8)
    )
    arch_x64 = xa_air_rt_find_fn(xa_air_mod_funcs(m4b_x64), "f_arch")
    arch_a64 = xa_air_rt_find_fn(xa_air_mod_funcs(m4b_a64), "f_arch")
    new_x64 = xa_air_rt_find_fn(xa_air_mod_funcs(m4b_x64), "f_merged_new")
    e10 = (
        e9
        if (al_equal(xa_list_len(xa_air_mod_funcs(m4b_x64)), 7) and
            (not (arch_x64 is None)) and
            (not (arch_a64 is None)) and
            (not (new_x64 is None)) and
            al_equal(xa_air_rt_fn_ret_op(arch_x64), [sym("imm-i"), 0]) and
            al_equal(xa_air_rt_fn_ret_op(arch_a64), [sym("imm-i"), 1]) and
            al_equal(xa_air_rt_fn_ret_op(new_x64), [sym("imm-i"), 77]))
        else cons("m4b merge/arch-id check failed", e9)
    )
    return e10

# Selftest group: the non-b1 select regression, indexed routine-merge order and target-descriptor (arch-id).
# local
def xa_air_rt_selftest_misc_checks(e10):
    bad_sel_mod = xa_air_rt_lower_mod(
        "t_bad_sel",
        [
            [
                sym("routine"),
                "f_bad_sel",
                [[sym("x"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("ret"), [sym("select"), sym("x"), 1, 0]]
            ]
        ],
        "x86-64"
    )
    vbad_sel = xa_air_verify_mod_opts(bad_sel_mod, True)
    e11 = (
        e10
        if (head(vbad_sel) is None)
        else cons("non-b1 (select x 1 0) unexpectedly passed verification", e10)
    )
    merged = xa_air_rt_merge_routine_groups(
        [
            None,
            [[sym("routine"), "b", 1], [sym("routine"), sym("a"), 2], "b", None, [sym("routine"), "b", 3]],
            [
                [sym("routine"), "c", 4],
                [sym("routine"), sym("b"), 5],
                [sym("extra"), sym("form")],
                [sym("routine"), "c", 6]
            ]
        ],
        None
    )
    e12 = (
        e11
        if al_equal(merged, [
            [sym("routine"), sym("b"), 5],
            [sym("routine"), sym("a"), 2],
            "b",
            None,
            [sym("routine"), "c", 6],
            [sym("extra"), sym("form")]
        ])
        else cons("indexed runtime merge changed declaration order or override semantics", e11)
    )
    e13 = (
        e12
        if (al_truthy(xa_air_rt_selftest_arch_td_p("aarch64-apple-darwin", 1)) and
            al_truthy(xa_air_rt_selftest_arch_td_p("aarch64-apple-ios", 1)) and
            al_truthy(xa_air_rt_selftest_arch_td_p("aarch64-linux-android", 1)) and
            al_truthy(xa_air_rt_selftest_arch_td_p("aarch64-linux", 1)) and
            al_truthy(xa_air_rt_selftest_arch_td_p("x86-64-linux-android", 0)) and
            al_truthy(xa_air_rt_selftest_arch_td_p("x86-64-linux", 0)))
        else cons("(arch-id) ignored the ISA of a target descriptor", e12)
    )
    return e13

# Self-test suite verifying M4a core and M4b Alien-S v2 lowering, print/parse roundtrip, noguard GC invariants, and regressions.
def xa_air_rt_selftest():
    m_x64 = xa_air_rt_core_mod("x86-64")
    m_a64 = xa_air_rt_core_mod("aarch64")
    e13 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (lambda __th_4: xa_air_rt_selftest_misc_checks(__th_4))(xa_air_rt_selftest_m4b_checks(__th_3))
                    )(xa_air_rt_selftest_grow_eqset(m_x64, m_a64, __th_2))
            )(xa_air_rt_selftest_impl_check(__th_1))
    )(xa_air_rt_selftest_core_checks(m_x64, m_a64))
    if (e13 is None):
        return [True, "xa-air-rt-selftest", xa_list_len(xa_air_mod_funcs(m_x64))]
    else:
        return [None, "xa-air-rt-selftest", reverse(e13)]

# Index each named routine once: keep its first position and last definition, and retain unnamed forms in place.
def xa_air_rt_index_routine_groups(groups, forms, by_name, order):
    if (not (forms is None)):
        f = head(forms)
        nm = xa_air_rt_routine_name(f)
        if stringp(nm):
            order1 = (order if (nm in by_name) else cons(nm, order))
            return xa_air_rt_index_routine_groups(groups, tail(forms), map_put(by_name, nm, f), order1)
        else:
            return xa_air_rt_index_routine_groups(groups, tail(forms), by_name, cons(cons(None, f), order))
    elif (groups is None):
        return cons(by_name, order)
    else:
        return xa_air_rt_index_routine_groups(tail(groups), head(groups), by_name, order)

# Resolve names in declaration order without rescanning earlier waves; boxed unnamed forms bypass lookup.
def xa_air_rt_emit_routine_groups(order, by_name, acc):
    if (order is None):
        return acc
    else:
        item = head(order)
        form = (by_name.get(item) if stringp(item) else tail(item))
        return xa_air_rt_emit_routine_groups(tail(order), by_name, cons(form, acc))

# Merge raw runtime waves from an empty base in one index pass and one emission pass.
def xa_air_rt_merge_routine_groups_indexed(groups):
    indexed = xa_air_rt_index_routine_groups(groups, None, {}, None)
    return xa_air_rt_emit_routine_groups(tail(indexed), head(indexed), None)

# Pre-shake raw merged runtime routines for backends that need all portable data records.
def xa_air_rt_shaken_raw_from_refs(target, u_refs, extra_roots):
    return xa_air_rt_shaken_raw_from_refs_opts(target, u_refs, extra_roots, None, None)

# Compute raw runtime reachability, also recording references to non-routine labels for static-data liveness.
def xa_air_rt_raw_worklist_indexed(wl, visited, alias_m, body_m, target, bclo_tbl, index):
    if (wl is None):
        return visited
    else:
        sym_2 = head(wl)
        rest = tail(wl)
        canon = (xa_sb_get_val(sym_2, alias_m) if stringp(sym_2) else None)
        key = (sym_2 if (canon is None) else canon)
        if ((not stringp(key)) or al_truthy(xa_sb_has_p(key, visited))):
            return xa_air_rt_raw_worklist_indexed(rest, visited, alias_m, body_m, target, bclo_tbl, index)
        else:
            visited1 = xa_sb_put(key, True, visited)
            deps = (None if (canon is None) else xa_air_m4b_tmpl_deps(index, canon, rest))
            next = ((
                lambda clo:
                    (xa_air_rt_tramp_deps(key, rest) if (clo is None) else cons(head(clo), rest))
            )((
                    xa_sb_get_val(key, bclo_tbl)
                    if ((al_len(key) >= 7) and al_equal(al_sub(key, 0, 7), "rt_clo_"))
                    else None
                )) if (canon is None) else (tail(deps) if al_truthy(deps) else xa_air_rt_raw_scan_body(xa_sb_get_val(canon, body_m), target, bclo_tbl, rest)))
            return xa_air_rt_raw_worklist_indexed(next, visited1, alias_m, body_m, target, bclo_tbl, index)

# Filter portable data by label; only data referenced by a kept routine needs eager interning in a static ELF.
def xa_air_rt_raw_live_data(data, visited, acc):
    if (data is None):
        return reverse(acc)
    else:
        item = head(data)
        return xa_air_rt_raw_live_data(tail(data), visited, (cons(item, acc) if al_truthy(xa_sb_has_p(head(item), visited)) else acc))

# Parse only the portable data a static ELF interns eagerly, straight from the flattened data forms: PAL-only labels
# (pal-m) and labels the reachability walk never recorded are dropped before parsing, keeping the merged order.
# Keep live data forms in `visited` while skipping unconditionally dropped PAL labels (`pal-m`) and
# gating `rt_d_ffi_*` diagnostic strings on `rt_ffi_trap_msg` reachability (matching `xa-air-rt-drop-pal-data`).
def xa_air_rt_live_data_forms(forms, pal_m, visited, acc):
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        lbl = (head(tail(f)) if (pairp(f) and pairp(tail(f))) else None)
        if (stringp(lbl) and
            (al_truthy(xa_sb_has_p(lbl, pal_m)) or
                (not al_truthy(xa_sb_has_p(lbl, visited))) or
                (al_truthy(xa_air_rt_pal_ffi_str_p(lbl)) and
                    (not al_truthy(xa_sb_has_p("rt_ffi_trap_msg", visited)))))):
            return xa_air_rt_live_data_forms(tail(forms), pal_m, visited, acc)
        else:
            dr = xa_air_parse_data(f)
            if al_truthy(xa_air_err_p(dr)):
                raise RuntimeError(tail(dr))
            elif (al_truthy(xa_sb_has_p(head(tail(dr)), visited)) and
                ((not al_truthy(xa_air_rt_pal_ffi_str_p(head(tail(dr))))) or
                    al_truthy(xa_sb_has_p("rt_ffi_trap_msg", visited)))):
                return xa_air_rt_live_data_forms(tail(forms), pal_m, visited, cons(tail(dr), acc))
            else:
                return xa_air_rt_live_data_forms(tail(forms), pal_m, visited, acc)

# The program-independent half of `xa-air-rt-live-data-forms` (a fused wave computes it on a worker): every portable
# data form but the PAL-only ones (pal-m), parsed, each paired with the builtin-closure labels a scan of the record
# finds, in scan order. Returns ((label kind payload) . closures) pairs in merged order.
def xa_air_rt_static_data_items(forms, pal_m, tbl, acc):
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        lbl = (head(tail(f)) if (pairp(f) and pairp(tail(f))) else None)
        if (stringp(lbl) and al_truthy(xa_sb_has_p(lbl, pal_m))):
            return xa_air_rt_static_data_items(tail(forms), pal_m, tbl, acc)
        else:
            dr = xa_air_parse_data(f)
            if al_truthy(xa_air_err_p(dr)):
                raise RuntimeError(tail(dr))
            else:
                return xa_air_rt_static_data_items(tail(forms), pal_m, tbl, cons(cons(tail(dr), reverse(tail(xa_air_rt_scan_sexp_bclos([tail(dr)], tbl, {}, None)))), acc))

# Keep the `xa-air-rt-static-data-items` records whose label the reachability walk recorded (gating `rt_d_ffi_*`
# strings on `rt_ffi_trap_msg` reachability), in order. Returns (records . per-record-closure-lists).
def xa_air_rt_live_data_items(items, visited, acc, bacc):
    if (items is None):
        return cons(reverse(acc), reverse(bacc))
    else:
        it = head(items)
        lbl = head(head(it))
        if (al_truthy(xa_sb_has_p(lbl, visited)) and
            ((not al_truthy(xa_air_rt_pal_ffi_str_p(lbl))) or
                al_truthy(xa_sb_has_p("rt_ffi_trap_msg", visited)))):
            return xa_air_rt_live_data_items(tail(items), visited, cons(head(it), acc), cons(tail(it), bacc))
        else:
            return xa_air_rt_live_data_items(tail(items), visited, acc, bacc)

# `xa-air-rt-bclo-refs-from-fn-lists` without a module, for data records whose closures were scanned per record
# (`data-lists`, in record order): the same first-occurrence merge without walking the payloads again.
def xa_air_rt_bclo_refs_from_lists(fn_lists, data_lists):
    r0 = xa_air_rt_merge_fn_bclo_lists(fn_lists, {}, None)
    r1 = xa_air_rt_merge_fn_bclo_lists(data_lists, head(r0), tail(r0))
    return reverse(tail(r1))

# Map routine names (a template-selected runtime carries names) back to their merged raw forms; forms pass through.
def xa_air_rt_named_forms(rforms):
    if ((rforms is None) or (not stringp(head(rforms)))):
        return rforms
    else:
        return xa_air_rt_names_to_forms(rforms, xa_air_rt_index_forms_by_name(xa_air_rt_full_merged_forms(), {}), None)

# Index the merged raw routine forms by routine name.
def xa_air_rt_index_forms_by_name(forms, m):
    if (forms is None):
        return m
    else:
        nm = xa_air_rt_routine_name(head(forms))
        return xa_air_rt_index_forms_by_name(tail(forms), (xa_sb_put(nm, head(forms), m) if stringp(nm) else m))

# Look every name up in the form index, raising on a name that is not a runtime routine.
def xa_air_rt_names_to_forms(names, m, acc):
    if (names is None):
        return reverse(acc)
    else:
        f = xa_sb_get_val(head(names), m)
        if (f is None):
            raise RuntimeError(("xa-air-rt: unknown runtime routine " + head(names)))
        else:
            return xa_air_rt_names_to_forms(tail(names), m, cons(f, acc))

