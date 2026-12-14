% [Alien pure view (erlang) | 165 fns, 0 structs | 9 effectful]
-module(alien_mod).
-export([xa_be_a64_trampoline_ir/0, xa_be_a64_tramp_catch_only_ir/0, xa_be_a64_tramp_core_ir_shaken/5, xa_be_a64_trampoline_ir_shaken_ext/12, xa_be_a64_trampoline_ir_shaken/3, xa_be_a64_trampoline_ir_opts/1, xa_be_a64_init_syms_loop/3, xa_be_a64_init_bigs_loop/3, xa_be_a64_q_list_split/2, xa_be_a64_f64_two64/0, xa_be_a64_f64_ldexp/2, xa_be_a64_f64_scale_step/4, xa_be_a64_f64_to_bits/1, xa_be_a64_q_init_vec_loop/6, xa_be_a64_init_qvec_heap/6, xa_be_a64_q_init_vec_heap_loop/7, xa_be_a64_q_init_list_loop/6, xa_be_a64_init_qmap/5, xa_be_a64_init_qlist/5, xa_be_a64_init_qval/5, xa_be_a64_init_quotes_loop/4, xa_be_a64_init_program_core/6, xa_be_a64_init_program_ir/3, xa_be_a64_shake_add_clo_ref/2, xa_be_a64_shake_fn_refs_inst/2, xa_be_a64_shake_fn_refs_term/2, xa_be_a64_shake_scan_insts/4, xa_be_a64_shake_scan_blks/4, xa_be_a64_shake_scan_mod_fns/2, xa_be_a64_shake_reg_aliases/3, xa_be_a64_shake_build_rt_maps/4, xa_be_a64_shake_worklist/4, xa_be_a64_shake_filter_fns/3, xa_be_a64_shake_rt_fns/3, xa_be_a64_collect_bclo_flbls/3, xa_be_a64_merge_bclos_loop/3, xa_be_a64_merge_bclos/2, xa_be_a64_collect_lbls_into/2, xa_be_a64_extra_roots/3, xa_be_a64_unused_jit_cli_stubs/1, xa_be_a64_collect_sdefs_into/2, xa_be_a64_collect_chunks_lbls/2, xa_be_a64_finish_elf_from_user_opts/8, xa_be_a64_finish_elf_from_user/7, xa_be_a64_merge_top_fused/3, xa_be_a64_build_elf_from_air_opts/8, xa_be_a64_build_elf_from_cmod/2, xa_be_a64_cmod_with_tgt/1, xa_be_a64_build_elf_from_cmod_tgt/2, xa_be_a64_build_elf_from_air/5, xa_be_a64_compile_elf_packed/1, xa_be_a64_compile_elf_eval/1, xa_be_a64_compile_to_elf_file/2, xa_be_a64_jit_ext_tbl/2, xa_be_a64_jit_lookup_ext/2, xa_be_a64_jit_emit_mov64_onto/3, xa_be_a64_jit_add_veneer/5, xa_be_a64_jit_rewrite_code/7, xa_be_a64_jit_rewrite_data/4, xa_be_a64_emit_jit/4, xa_be_a64_data_quote/4, xa_be_a64_compile_jit_from_cmod/3, xa_be_a64_compile_jit/3, xa_be_a64_compile_jit_sandbox/4, xa_be_a64_xao_widen_ext_bcond/3, xa_be_a64_enc_text_xao_bcond_far/6, xa_be_a64_enc_text_xao_cbz_far/7, xa_be_a64_enc_text_xao_tbz_far/8, xa_be_a64_enc_text_xao_loop/6, xa_be_a64_enc_text_xao_chs/1, xa_be_a64_enc_text_xao/1, xa_be_a64_enc_text_xao_bin/1, xa_be_a64_enc_data_xao_loop/5, xa_be_a64_enc_data_xao/1, xa_be_a64_enc_data_xao_bin/1, xa_be_a64_tramp_save_regs/3, xa_be_a64_tramp_load_regs/3, xa_be_a64_tramp_reg_pairs/4, xa_be_a64_tramp_save_tc_loop/3, xa_be_a64_tramp_restore_tc_loop/3, xa_be_a64_tramp_tc_specs/0, xa_be_a64_tramp_init_gc_slots/3, xa_be_a64_tramp_marshal_args_cls/5, xa_be_a64_tramp_load_alien_args/3, xa_be_a64_tramp_marshal_ret/3, xa_be_a64_tramp_err_ret/3, xa_be_a64_tramp_zero_ret/2, xa_be_a64_tramp_sa_tc_onto/3, xa_be_a64_tramp_clear_err_onto/5, xa_be_a64_emit_c_tramp_core_lse_err_opt/9, xa_be_a64_emit_c_tramp_core_lse_err/8, xa_be_a64_emit_c_tramp_core_lse/7, xa_be_a64_leaf_sig_ok_2/4, xa_be_a64_leaf_sig_ok_p/3, xa_be_a64_leaf_air_ok_p/3, xa_be_a64_leaf_fix_regs/3, xa_be_a64_leaf_stack_tail/1, xa_be_a64_leaf_strip_head/3, xa_be_a64_leaf_labels/4, xa_be_a64_leaf_cc_mask/1, xa_be_a64_leaf_read_p/3, xa_be_a64_leaf_reads_p/4, xa_be_a64_leaf_transfer/8, xa_be_a64_leaf_fpr_ok_p/1, xa_be_a64_leaf_fread_p/2, xa_be_a64_leaf_freads_p/3, xa_be_a64_leaf_ftransfer/9, xa_be_a64_leaf_mins/2, xa_be_a64_leaf_branch_pos/1, xa_be_a64_leaf_mir_ok_p/5, xa_be_a64_leaf_label/2, xa_be_a64_leaf_emit/7, xa_be_a64_leaf_strip_mv/2, xa_be_a64_leaf_strip_dbg/2, xa_be_a64_leaf_clone_fp/7, xa_be_a64_leaf_clone/6, xa_be_a64_leaf_check_args/4, xa_be_a64_leaf_tag_args/3, xa_be_a64_leaf_entry/4, xa_be_a64_leaf_entry_tags/5, xa_be_a64_leaf_first_lbl/1, xa_be_a64_leaf_index/3, xa_be_a64_leaf_clone_try_tags/3, xa_be_a64_leaf_clone_try/3, xa_be_a64_leaf_tramp_td/5, xa_be_a64_leaf_tramp/4, xa_be_a64_leaf_st_ir/1, xa_be_a64_leaf_st_mir/2, xa_be_a64_leaf_st_air/3, xa_be_a64_leaf_selftest/0, xa_a64_media_leaf_ir/2]).

%% Concatenate all hand-written AArch64 startup, GC, closure, thread, try/catch, and sandbox trampolines.
xa_be_a64_trampoline_ir() ->
    xa_be_a64_trampoline_ir_opts(nil).

%% Slice `xa-be-a64-tramp-core-ir` down to only the live trampoline sections (`rt_call_clo` always kept for `.La_cclo_regs`).
% local
xa_be_a64_slice_core_loop(Ir, GcP, TguardP, CvecP, CloneP, StripCloneP, Keep, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Ir),
            case ((is_list(Ins) andalso Ins =/= []) andalso (al_car(Ins) =:= lbl)) of
                true ->
                    Nm = al_nth(1, Ins),
                    case (Nm =:= "rt_gc_entry") of
                        true -> xa_be_a64_slice_core_loop(
                            al_cdr(Ir),
                            GcP,
                            TguardP,
                            CvecP,
                            CloneP,
                            StripCloneP,
                            GcP,
                            case al_truthy(GcP) of
                                true -> al_cons(Ins, Acc);
                                false -> Acc
                            end
                        );
                        false -> case (Nm =:= "rt_call_clo") of
                            true -> xa_be_a64_slice_core_loop(
                                al_cdr(Ir),
                                GcP,
                                TguardP,
                                CvecP,
                                CloneP,
                                StripCloneP,
                                true,
                                al_cons(Ins, Acc)
                            );
                            false -> case (Nm =:= "rt_tail_guard") of
                                true -> xa_be_a64_slice_core_loop(
                                    al_cdr(Ir),
                                    GcP,
                                    TguardP,
                                    CvecP,
                                    CloneP,
                                    StripCloneP,
                                    TguardP,
                                    case al_truthy(TguardP) of
                                        true -> al_cons(Ins, Acc);
                                        false -> Acc
                                    end
                                );
                                false -> case (Nm =:= "rt_call_clo_vec") of
                                    true -> xa_be_a64_slice_core_loop(
                                        al_cdr(Ir),
                                        GcP,
                                        TguardP,
                                        CvecP,
                                        CloneP,
                                        StripCloneP,
                                        CvecP,
                                        case al_truthy(CvecP) of
                                            true -> al_cons(Ins, Acc);
                                            false -> Acc
                                        end
                                    );
                                    false -> case (Nm =:= "rt_clone_thread") of
                                        true -> case (not al_truthy(CloneP)) of
                                            true -> lists:reverse(Acc);
                                            false -> case al_truthy(StripCloneP) of
                                                true -> lists:reverse([[ret] | [[movn, 0, 0, 0] | al_cons(Ins, Acc)]]);
                                                false -> xa_be_a64_slice_core_loop(
                                                    al_cdr(Ir),
                                                    GcP,
                                                    TguardP,
                                                    CvecP,
                                                    CloneP,
                                                    StripCloneP,
                                                    true,
                                                    al_cons(Ins, Acc)
                                                )
                                            end
                                        end;
                                        false -> xa_be_a64_slice_core_loop(
                                            al_cdr(Ir),
                                            GcP,
                                            TguardP,
                                            CvecP,
                                            CloneP,
                                            StripCloneP,
                                            Keep,
                                            case al_truthy(Keep) of
                                                true -> al_cons(Ins, Acc);
                                                false -> Acc
                                            end
                                        )
                                    end
                                end
                            end
                        end
                    end;
                false ->
                    xa_be_a64_slice_core_loop(
                        al_cdr(Ir),
                        GcP,
                        TguardP,
                        CvecP,
                        CloneP,
                        StripCloneP,
                        Keep,
                        case al_truthy(Keep) of
                            true -> al_cons(Ins, Acc);
                            false -> Acc
                        end
                    )
            end
    end.

%% Drop leading AArch64 IR forms until `(lbl start-lbl)` is reached.
% local
xa_be_a64_drop_until_lbl(Ir, StartLbl) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ir)) andalso
            (al_car(al_car(Ir)) =:= lbl) andalso
            (al_nth(1, al_car(Ir)) =:= StartLbl)) of
            true -> Ir;
            false -> xa_be_a64_drop_until_lbl(al_cdr(Ir), StartLbl)
        end
    end.

%% Emit only AArch64 `rt_bad_ret` and `rt_unwind_return` (without `rt_b_xa_try`), saving ~1.2 KB on `--lib` objects.
xa_be_a64_tramp_catch_only_ir() ->
    xa_be_a64_drop_until_lbl(xa_be_a64_tramp_try_ir_c(), "rt_bad_ret").

%% Emit shaken AArch64 core trampolines (`rt_gc_entry`, `rt_call_clo`, `rt_tail_guard`, `rt_call_clo_vec`, `rt_clone_thread`).
xa_be_a64_tramp_core_ir_shaken(GcP, TguardP, CvecP, CloneP, StripCloneP) ->
    xa_be_a64_slice_core_loop(
        xa_be_a64_tramp_core_ir(),
        GcP,
        TguardP,
        CvecP,
        CloneP,
        StripCloneP,
        true,
        nil
    ).

%% Assemble shaken AArch64 static-ELF trampolines omitting dead GC, try/unwind, clone, tail-guard, dashdash, and sandbox paths.
xa_be_a64_trampoline_ir_shaken_ext(CliMainP, DdP, GcP, TryP, CatchP, CloneP, SbljP, FullSbP, TguardP, CvecP, ShaniP, Crc32cP) ->
    xa_append_fast(
        xa_be_a64_tramp_start_ir_opts_dd(CliMainP, DdP),
        xa_append_fast(
            xa_be_a64_tramp_core_ir_shaken(GcP, TguardP, CvecP, CloneP, nil),
            xa_append_fast(
                case al_truthy(TryP) of
                    true -> xa_be_a64_tramp_try_ir();
                    false -> case al_truthy(CatchP) of
                        true -> xa_be_a64_tramp_catch_only_ir();
                        false -> nil
                    end
                end,
                case al_truthy(FullSbP) of
                    true -> xa_be_a64_tramp_sb_ir_opts(ShaniP, Crc32cP);
                    false -> xa_be_a64_tramp_sb_raw_ir(SbljP, ShaniP, Crc32cP, true)
                end
            )
        )
    ).

%% Share the low-level runtime trampolines while selecting the appropriate ELF startup dispatcher and optional HW leaves.
xa_be_a64_trampoline_ir_shaken(CliMainP, ShaniP, Crc32cP) ->
    xa_be_a64_trampoline_ir_shaken_ext(
        CliMainP,
        true,
        true,
        true,
        nil,
        true,
        true,
        true,
        true,
        true,
        ShaniP,
        Crc32cP
    ).

%% Share the low-level runtime trampolines while selecting the appropriate ELF startup dispatcher.
xa_be_a64_trampoline_ir_opts(CliMainP) ->
    xa_be_a64_trampoline_ir_shaken(CliMainP, true, true).

%% Pure AArch64 initializer helpers (syms, bigs, quotes) without x86 codegen
%% Emit startup code interning every static symbol literal via `rt_intern_buf` into its `xsym_*` global.
xa_be_a64_init_syms_loop(Symord, Cmod, Acc) ->
    case (Symord =:= nil orelse Symord =:= []) of
        true -> Acc;
        false ->
            Ent = al_car(Symord),
            Sid = al_car(Ent),
            Nm = al_cdr(Ent),
            Slbl = xa_obj_sym("xsym_", Sid, Cmod),
            Nlbl = xa_obj_sym("xsymn_", Sid, Cmod),
            _Th1 = Acc,
            _Th2 = al_cons(['adr-lbl', 0, Nlbl], _Th1),
            _Th3 = xa_be_a64_emit_imm64_onto(1, al_len(Nm), _Th2),
            _Th4 = al_cons([bl, "rt_intern_buf"], _Th3),
            _Th5 = al_cons(['adr-str-x', 0, 16, Slbl], _Th4),
            xa_be_a64_init_syms_loop(al_cdr(Symord), Cmod, _Th5)
    end.

%% Emit startup code parsing every static bigint decimal literal via `rt_cstr_to_num` into its `xbig_*` global.
xa_be_a64_init_bigs_loop(Bigord, Cmod, Acc) ->
    case (Bigord =:= nil orelse Bigord =:= []) of
        true -> Acc;
        false ->
            Ent = al_car(Bigord),
            Bid = al_car(Ent),
            Dec = al_cdr(Ent),
            Blbl = xa_obj_sym("xbig_", Bid, Cmod),
            Nlbl = xa_obj_sym("xbign_", Bid, Cmod),
            _Th1 = Acc,
            _Th2 = al_cons(['adr-lbl', 0, Nlbl], _Th1),
            _Th3 = xa_be_a64_emit_imm64_onto(1, al_len(Dec), _Th2),
            _Th4 = al_cons([bl, "rt_cstr_to_num"], _Th3),
            _Th5 = al_cons(['adr-str-x', 0, 16, Blbl], _Th4),
            xa_be_a64_init_bigs_loop(al_cdr(Bigord), Cmod, _Th5)
    end.

%% Split a quoted list into reversed head elements and tail (stopping before `__xa_vec_lit`/`__xa_map_lit` markers).
xa_be_a64_q_list_split(Xs, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> al_cons(Acc, Xs);
        false -> case (is_atom(al_car(Xs)) andalso
            ((al_str(al_car(Xs)) =:= "__xa_vec_lit") orelse (al_str(al_car(Xs)) =:= "__xa_map_lit"))) of
            true -> al_cons(Acc, Xs);
            false -> xa_be_a64_q_list_split(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Return `2^64` as an f64 constant for pure-Lisp IEEE-754 exponent scaling.
xa_be_a64_f64_two64() ->
    (4294967296.0 * 4294967296.0).

%% Multiply an f64 by `2^k` in 64-bit and 1-bit steps without relying on C `libm` `ldexp`.
xa_be_a64_f64_ldexp(X, K) ->
    case (K =:= 0) of
        true -> X;
        false -> case (K >= 64) of
            true -> xa_be_a64_f64_ldexp((X * xa_be_a64_f64_two64()), al_wrap((K - 64)));
            false -> case (K >= 1) of
                true -> xa_be_a64_f64_ldexp((X * 2.0), al_wrap((K - 1)));
                false -> case (K =< -64) of
                    true -> xa_be_a64_f64_ldexp((X / xa_be_a64_f64_two64()), al_wrap((K + 64)));
                    false -> xa_be_a64_f64_ldexp((X / 2.0), al_wrap((K + 1)))
                end
            end
        end
    end.

%% Normalize a positive normal f64 into `[2^52, 2^53)` while tracking its biased IEEE-754 exponent.
xa_be_a64_f64_scale_step(Ax, E, Lo, Hi) ->
    case (Ax < Lo) of
        true -> xa_be_a64_f64_scale_step((Ax * 2.0), al_wrap((E - 1)), Lo, Hi);
        false -> case (not (Ax < Hi)) of
            true -> xa_be_a64_f64_scale_step((Ax / 2.0), al_wrap((E + 1)), Lo, Hi);
            false -> al_cons(Ax, E)
        end
    end.

%% Pure-Lisp IEEE-754 binary64 serializer converting an f64 (including NaN, ±inf, -0.0, subnormals) to signed i64 bits.
xa_be_a64_f64_to_bits(X) ->
    case (not (X == X)) of
        true -> 9221120237041090560;
        false -> case (X == al_f64("inf")) of
            true -> 9218868437227405312;
            false -> case (X == al_f64("-inf")) of
                true -> -4503599627370496;
                false -> case (X == 0.0) of
                    true -> case ((1.0 / X) < 0.0) of
                        true -> xa_be_a64_u64_to_i64(9223372036854775808);
                        false -> 0
                    end;
                    false -> Sign = case (X < 0.0) of
                        true -> 1;
                        false -> 0
                    end,
                    Ax = case (Sign =:= 1) of
                        true -> (X * -1.0);
                        false -> X
                    end,
                    P52 = 4503599627370496,
                    MinNorm = xa_be_a64_f64_ldexp(1.0, -1022),
                    SignBit = case (Sign =:= 1) of
                        true -> 9223372036854775808;
                        false -> 0
                    end,
                    case (Ax < MinNorm) of
                        true -> xa_be_a64_u64_to_i64((SignBit + trunc(xa_be_a64_f64_ldexp(Ax, 1074))));
                        false ->
                            Lo = al_f64(P52),
                            Hi = al_f64((P52 * 2)),
                            Sc = xa_be_a64_f64_scale_step(Ax, 1075, Lo, Hi),
                            Mant = trunc(al_car(Sc)),
                            Exp = al_cdr(Sc),
                            Frac = (Mant - P52),
                            xa_be_a64_u64_to_i64((SignBit + ((Exp * P52) + Frac)))
                    end
                end
            end
        end
    end.

%% Emit startup code evaluating each element of a quoted vector into reverse-ordered GC slots.
xa_be_a64_q_init_vec_loop(Elems, Slot, SubSlot, MaxSlot, Cmod, Acc) ->
    case (Elems =:= nil orelse Elems =:= []) of
        true -> [MaxSlot, Cmod, Acc];
        false ->
            R0 = xa_be_a64_init_qval(al_car(Elems), SubSlot, MaxSlot, Cmod, Acc),
            M1 = al_nth(0, R0),
            Cm1 = al_nth(1, R0),
            A1 = al_nth(2, R0),
            Off = xa_be_a64_gc_slot_off(Slot),
            A2 = xa_be_a64_emit_store_off_onto(x, 0, 29, Off, 17, A1),
            xa_be_a64_q_init_vec_loop(al_cdr(Elems), al_wrap((Slot - 1)), SubSlot, M1, Cm1, A2)
    end.

%% Emit startup code building a quoted vector literal too wide for init-frame staging (`xa-init-qvec-staged-p`) in
%% place: `rt_w2p_alloc_vec_nil` allocates it nil-filled into GC slot `next-slot`, then each element, built above
%% that slot, is stored through the `rt_rem_slot` barrier at the vector's current (reloaded) address. Leaves it in x0.
xa_be_a64_init_qvec_heap(Elems, N, NextSlot, MaxSlot, Cmod, Acc) ->
    Voff = xa_be_a64_gc_slot_off(NextSlot),
    A1 = begin
        _Th1 = Acc,
        _Th2 = xa_be_a64_emit_imm64_onto(0, N, _Th1),
        _Th3 = al_cons([bl, "rt_w2p_alloc_vec_nil"], _Th2),
        xa_be_a64_emit_store_off_onto(x, 0, 29, Voff, 17, _Th3)
    end,
    Rv = xa_be_a64_q_init_vec_heap_loop(
        Elems,
        0,
        Voff,
        al_wrap((NextSlot + 1)),
        xa_be_a64_max2(MaxSlot, al_wrap((NextSlot + 1))),
        Cmod,
        A1
    ),
    [al_nth(0, Rv), al_nth(1, Rv), xa_be_a64_emit_load_off_onto(x, 0, 29, Voff, 17, al_nth(2, Rv))].

%% Emit startup code storing quoted vector elements `i..` into the heap vector rooted at `[x29+voff]`: build the element
%% into x0 (nested data uses slots from `sub-slot`), move it to x1, point x0 at element `i` of the reloaded vector
%% (tagged address + 16 - 5 + 8i) and call `rt_rem_slot`, which stores it and records an old-to-young slot.
xa_be_a64_q_init_vec_heap_loop(Elems, I, Voff, SubSlot, MaxSlot, Cmod, Acc) ->
    case (Elems =:= nil orelse Elems =:= []) of
        true -> [MaxSlot, Cmod, Acc];
        false ->
            R0 = xa_be_a64_init_qval(al_car(Elems), SubSlot, MaxSlot, Cmod, Acc),
            A1 = begin
                _Th1 = al_nth(2, R0),
                _Th2 = al_cons(['mov-rr', 1, 0], _Th1),
                _Th3 = xa_be_a64_emit_load_off_onto(x, 0, 29, Voff, 17, _Th2),
                _Th4 = xa_be_a64_emit_add_off_onto(0, 0, al_wrap((11 + al_wrap((8 * I)))), 17, _Th3),
                al_cons([bl, "rt_rem_slot"], _Th4)
            end,
            xa_be_a64_q_init_vec_heap_loop(
                al_cdr(Elems),
                al_wrap((I + 1)),
                Voff,
                SubSlot,
                al_nth(0, R0),
                al_nth(1, R0),
                A1
            )
    end.

%% Emit startup code building a quoted cons list right-to-left via `rt_b_cons` with GC-rooted tail.
xa_be_a64_q_init_list_loop(Revs, Stail, Slot, MaxSlot, Cmod, Acc) ->
    case (Revs =:= nil orelse Revs =:= []) of
        true -> [MaxSlot, Cmod, Acc];
        false ->
            R0 = xa_be_a64_init_qval(al_car(Revs), Slot, MaxSlot, Cmod, Acc),
            M1 = al_nth(0, R0),
            Cm1 = al_nth(1, R0),
            A1 = al_nth(2, R0),
            Toff = xa_be_a64_gc_slot_off(Stail),
            A2 = xa_be_a64_emit_load_off_onto(x, 1, 29, Toff, 17, A1),
            A3 = al_cons([bl, "rt_b_cons"], A2),
            case al_null(al_cdr(Revs)) of
                true -> [M1, Cm1, A3];
                false ->
                    A4 = xa_be_a64_emit_store_off_onto(x, 0, 29, Toff, 17, A3),
                    xa_be_a64_q_init_list_loop(al_cdr(Revs), Stail, Slot, M1, Cm1, A4)
            end
    end.

%% Emit startup code constructing a quoted map literal from its pair alist via `rt_b_map_from_pairs`.
xa_be_a64_init_qmap(Qv, NextSlot, MaxSlot, Cmod, Acc) ->
    R0 = xa_be_a64_init_qval(al_cdr(Qv), NextSlot, MaxSlot, Cmod, Acc),
    [al_nth(0, R0), al_nth(1, R0), al_cons([bl, "rt_b_map_from_pairs"], al_nth(2, R0))].

%% Emit startup code constructing a quoted proper or dotted list in GC-rooted initializer slots.
xa_be_a64_init_qlist(Qv, NextSlot, MaxSlot, Cmod, Acc) ->
    Sp = xa_be_a64_q_list_split(Qv, nil),
    Revs = al_car(Sp),
    Tail = al_cdr(Sp),
    case ((Tail =:= nil orelse Tail =:= []) andalso
        (is_list(Revs) andalso Revs =/= []) andalso
        (not al_pairp(al_car(Revs)))) of
        true ->
            R0 = xa_be_a64_init_qval(al_car(Revs), NextSlot, MaxSlot, Cmod, Acc),
            M1 = al_nth(0, R0),
            Cm1 = al_nth(1, R0),
            A1 = [[bl, "rt_b_cons"] | al_cons([movz, 1, 7, 0], al_nth(2, R0))],
            case al_null(al_cdr(Revs)) of
                true -> [M1, Cm1, A1];
                false ->
                    M2 = xa_be_a64_max2(M1, al_wrap((NextSlot + 1))),
                    Toff = xa_be_a64_gc_slot_off(NextSlot),
                    A2 = xa_be_a64_emit_store_off_onto(x, 0, 29, Toff, 17, A1),
                    xa_be_a64_q_init_list_loop(al_cdr(Revs), NextSlot, al_wrap((NextSlot + 1)), M2, Cm1, A2)
            end;
        false ->
            M0 = xa_be_a64_max2(MaxSlot, al_wrap((NextSlot + 1))),
            Rt = xa_be_a64_init_qval(Tail, al_wrap((NextSlot + 1)), M0, Cmod, Acc),
            Toff_1 = xa_be_a64_gc_slot_off(NextSlot),
            A1_1 = xa_be_a64_emit_store_off_onto(x, 0, 29, Toff_1, 17, al_nth(2, Rt)),
            xa_be_a64_q_init_list_loop(
                Revs,
                NextSlot,
                al_wrap((NextSlot + 1)),
                al_nth(0, Rt),
                al_nth(1, Rt),
                A1_1
            )
    end.

%% Emit pure AArch64 startup IR materializing any quoted datum (nil, f64, fixnum/bigint, string, sym, vec, map, pair).
xa_be_a64_init_qval(Qv, NextSlot, MaxSlot, Cmod, Acc) ->
    case (Qv =:= nil orelse Qv =:= []) of
        true -> [MaxSlot, Cmod, al_cons([movz, 0, 7, 0], Acc)];
        false -> case is_float(Qv) of
            true -> Bits = xa_be_a64_f64_to_bits(Qv),
            Lp = xa_cmod_next_id(Cmod),
            Cm0 = al_cdr(Lp),
            Lbl = xa_obj_sym("xba_df64_", al_car(Lp), Cm0),
            Cm1 = begin
                _Th1 = Cm0,
                _Th2 = xa_cmod_emit_data([50], _Th1),
                _Th3 = xa_cmod_emit_data([0, Lbl], _Th2),
                _Th4 = xa_cmod_emit_data([46, 4312], _Th3),
                xa_cmod_emit_data([46, Bits], _Th4)
            end,
            [MaxSlot, Cm1, al_cons(['adr-lbl-add', 0, Lbl, 5], Acc)];
            false -> case is_number(Qv) of
                true -> case al_truthy(xa_be_a64_fixnum_fits(Qv)) of
                    true -> [MaxSlot, Cmod, xa_be_a64_emit_imm64_onto(0, (Qv * 8), Acc)];
                    false ->
                        Pr = xa_cmod_intern_big(al_str(Qv), Cmod),
                        Cm1_1 = al_cdr(Pr),
                        Lbl_1 = xa_obj_sym("xbig_", al_car(Pr), Cm1_1),
                        [MaxSlot, Cm1_1, al_cons(['adr-ldr-x', 0, Lbl_1], Acc)]
                end;
                false -> case is_list(Qv) of
                    true -> case (al_len(Qv) =:= 0) of
                        true -> [MaxSlot, Cmod, al_cons(['adr-ldr-x', 0, "rt_val_empty_str"], Acc)];
                        false ->
                            Pr_1 = xa_cmod_intern_str(Qv, Cmod),
                            Cm1_2 = al_cdr(Pr_1),
                            Lbl_2 = xa_obj_sym("xstr_", al_car(Pr_1), Cm1_2),
                            [MaxSlot, Cm1_2, al_cons(['adr-lbl-add', 0, Lbl_2, 2], Acc)]
                    end;
                    false -> case is_atom(Qv) of
                        true -> Low = string:lowercase(al_str(Qv)),
                        case (Low =:= "t") of
                            true -> [MaxSlot, Cmod, al_cons(['adr-ldr-x', 0, "rt_val_t"], Acc)];
                            false ->
                                Pr_2 = xa_cmod_intern_sym(Low, Cmod),
                                Cm1_3 = al_cdr(Pr_2),
                                Lbl_3 = xa_obj_sym("xsym_", al_car(Pr_2), Cm1_3),
                                [MaxSlot, Cm1_3, al_cons(['adr-ldr-x', 0, Lbl_3], Acc)]
                        end;
                        false -> case (not (is_list(Qv) andalso Qv =/= [])) of
                            true -> error(("Unsupported A64 quoted literal: " ++ format_sexp(Qv)));
                            false -> case (is_atom(al_car(Qv)) andalso (al_str(al_car(Qv)) =:= "__xa_vec_lit")) of
                                true -> Elems = al_cdr(Qv),
                                N = xa_list_len(Elems),
                                case (N =:= 0) of
                                    true -> [
                                        MaxSlot,
                                        Cmod,
                                        begin
                                            _Th1_1 = Acc,
                                            _Th2_1 = al_cons([movz, 0, 0, 0], _Th1_1),
                                            _Th3_1 = al_cons([movz, 1, 0, 0], _Th2_1),
                                            al_cons([bl, "rt_b_vec"], _Th3_1)
                                        end
                                    ];
                                    false -> case (not al_truthy(xa_init_qvec_staged_p(NextSlot, N))) of
                                        true -> xa_be_a64_init_qvec_heap(Elems, N, NextSlot, MaxSlot, Cmod, Acc);
                                        false -> SubSlot = al_wrap((NextSlot + N)),
                                        Topsl = al_wrap((SubSlot - 1)),
                                        M1 = xa_be_a64_max2(MaxSlot, SubSlot),
                                        Rv = xa_be_a64_q_init_vec_loop(Elems, Topsl, SubSlot, M1, Cmod, Acc),
                                        Toff = xa_be_a64_gc_slot_off(Topsl),
                                        _Th1_2 = Rv,
                                        _Th2_2 = al_nth(2, _Th1_2),
                                        _Th3_2 = xa_be_a64_emit_imm64_onto(0, N, _Th2_2),
                                        _Th4_1 = xa_be_a64_emit_add_off_onto(1, 29, Toff, 17, _Th3_2),
                                        _Th5 = al_cons([bl, "rt_b_vec"], _Th4_1),
                                        [al_nth(0, Rv), al_nth(1, Rv), _Th5]
                                    end
                                end;
                                false -> case (is_atom(al_car(Qv)) andalso (al_str(al_car(Qv)) =:= "__xa_map_lit")) of
                                    true -> xa_be_a64_init_qmap(Qv, NextSlot, MaxSlot, Cmod, Acc);
                                    false -> xa_be_a64_init_qlist(Qv, NextSlot, MaxSlot, Cmod, Acc)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Emit startup code initializing every `xq_*` quoted constant global while tracking peak GC slot depth.
xa_be_a64_init_quotes_loop(Quos, MaxSlot, Cmod, Acc) ->
    case (Quos =:= nil orelse Quos =:= []) of
        true -> [MaxSlot, Cmod, Acc];
        false ->
            Ent = al_car(Quos),
            Qid = al_car(Ent),
            Qv = al_cdr(Ent),
            R0 = xa_be_a64_init_qval(Qv, 0, MaxSlot, Cmod, Acc),
            M1 = al_nth(0, R0),
            Cm1 = al_nth(1, R0),
            Qlbl = xa_obj_sym("xq_", Qid, Cm1),
            _Th1 = al_cons(['adr-str-x', 0, 16, Qlbl], al_nth(2, R0)),
            xa_be_a64_init_quotes_loop(al_cdr(Quos), M1, Cm1, _Th1)
    end.

%% Synthesize module init IR under `initlbl` over emission-ordered eager quotes `rquos` (counted GC frame,
%% symbol/bigint/quote init, optional sandbox guard, XAO top-split, or JIT/AOT constant freeze); callers pass
%% all quotes via `xa-be-a64-init-program-ir-as` or eager-only quotes via `xa-be-a64-init-program-qs`.
xa_be_a64_init_program_core(Initlbl, Allowskip, Cmod, Rquos, TopFn, FnLblMap) ->
    Qr = xa_be_a64_init_quotes_loop(Rquos, 0, Cmod, nil),
    Nq0 = al_nth(0, Qr),
    Cmod1 = al_nth(1, Qr),
    QuocodeRev = al_nth(2, Qr),
    Nslots = xa_frame_slots_check(
        case (al_mod(al_wrap((1 + Nq0)), 2) =:= 1) of
            true -> al_wrap((Nq0 + 1));
            false -> Nq0
        end
    ),
    TotBelow = al_wrap((8 * al_wrap((1 + Nslots)))),
    SbP = xa_cmod_sandbox_p(Cmod1),
    _SbFchk = case (al_truthy(SbP) andalso (TotBelow > 32768)) of
        true -> error("Sandbox frame size limit exceeded");
        false -> true
    end,
    SymbigRev = begin
        _Th1 = nil,
        _Th2 = xa_be_a64_init_syms_loop(lists:reverse(xa_cmod_xcmsymord(Cmod1)), Cmod1, _Th1),
        xa_be_a64_init_bigs_loop(lists:reverse(xa_cmod_xcmbigord(Cmod1)), Cmod1, _Th2)
    end,
    St0 = [nil, nil, Cmod1],
    St0a = xa_be_a64_emit([lbl, Initlbl], St0),
    St0b = case (al_truthy(SbP) orelse (Allowskip =:= nil orelse Allowskip =:= [])) of
        true ->
            StG = xa_be_a64_emit_stack_guard(al_wrap((TotBelow + 16)), St0a),
            case al_truthy(SbP) of
                true -> xa_be_a64_emit_sb_fuel(StG);
                false -> StG
            end;
        false -> St0a
    end,
    St1 = begin
        _Th1_1 = St0b,
        _Th2_1 = xa_be_a64_emit(['stp-pre', 29, 30, 31, -2], _Th1_1),
        _Th3 = xa_be_a64_emit(['mov-rr', 29, 31], _Th2_1),
        _Th4 = xa_be_a64_sub_sp(TotBelow, _Th3),
        _Th5 = xa_be_a64_emit_imm64(16, Nslots, _Th4),
        _Th6 = xa_be_a64_emit(['stur-x', 16, 29, -8], _Th5),
        _Th7 = xa_be_a64_emit([movz, 16, 7, 0], _Th6),
        xa_be_a64_init_nil_slots_loop(0, Nslots, _Th7)
    end,
    St2 = [
        xa_rev_prepend(lists:reverse(QuocodeRev), xa_rev_prepend(lists:reverse(SymbigRev), al_nth(0, St1))),
        nil,
        al_nth(2, St1)
    ],
    SplitXao = case al_truthy(Allowskip) of
        true ->
            ((SbP =:= nil orelse SbP =:= []) andalso (not (Initlbl =:= "xa_init_program")));
        false -> nil
    end,
    HasTop = ((not al_null(xa_cmod_xcmtops(Cmod1))) orelse
        ((not (FnLblMap =:= nil orelse FnLblMap =:= [])) andalso maps:is_key(TopFn, FnLblMap))),
    SkipLbl = case (al_len(xa_cmod_xcmobjpfx(Cmod1)) =:= 0) of
        true -> ".La_skip_top";
        false -> (".La_skip_top_" ++ xa_cmod_xcmobjpfx(Cmod1))
    end,
    St4 = case al_truthy(SplitXao) of
        true ->
            StEnd = begin
                _Th1_2 = St2,
                _Th2_2 = xa_be_a64_emit(['mov-rr', 31, 29], _Th1_2),
                _Th3_1 = xa_be_a64_emit(['ldp-post', 29, 30, 31, 2], _Th2_2),
                xa_be_a64_emit([ret], _Th3_1)
            end,
            case al_truthy(HasTop) of
                true ->
                    _Th1_3 = StEnd,
                    _Th2_3 = xa_be_a64_emit([lbl, ("xa_top_" ++ xa_cmod_xcmobjpfx(Cmod1))], _Th1_3),
                    _Th3_2 = xa_be_a64_emit(['stp-pre', 29, 30, 31, -2], _Th2_3),
                    _Th4_1 = xa_be_a64_emit(['mov-rr', 29, 31], _Th3_2),
                    _Th5_1 = xa_be_a64_emit(['sub-i', 31, 31, 16], _Th4_1),
                    _Th6_1 = xa_be_a64_emit([movz, 16, 0, 0], _Th5_1),
                    _Th7_1 = xa_be_a64_emit(['stur-x', 16, 29, -8], _Th6_1),
                    _Th8 = xa_be_a64_emit(['adr-lbl', 16, "rt_opt_sbworker"], _Th7_1),
                    _Th9 = xa_be_a64_emit(['ldr-x', 16, 16, 0], _Th8),
                    _Th10 = xa_be_a64_emit(['cmp-i', 16, 0], _Th9),
                    _Th11 = xa_be_a64_emit([bcond, "ne", SkipLbl], _Th10),
                    _Th12 = xa_be_a64_emit([bl, xa_be_a64_fn_lbl(TopFn, FnLblMap)], _Th11),
                    _Th13 = xa_be_a64_emit([lbl, SkipLbl], _Th12),
                    _Th14 = xa_be_a64_emit(['mov-rr', 31, 29], _Th13),
                    _Th15 = xa_be_a64_emit(['ldp-post', 29, 30, 31, 2], _Th14),
                    xa_be_a64_emit([ret], _Th15);
                false -> StEnd
            end;
        false ->
            St2b = case (al_truthy(Allowskip) andalso
                (SbP =:= nil orelse SbP =:= []) andalso
                (Initlbl =:= "xa_init_program")) of
                true -> xa_be_a64_emit([bl, "rt_freeze_const_globals"], St2);
                false -> case ((Allowskip =:= nil orelse Allowskip =:= []) andalso (SbP =:= nil orelse SbP =:= [])) of
                    true -> xa_be_a64_emit([bl, "rt_w2s_jit_init_freeze"], St2);
                    false -> St2
                end
            end,
            St3 = case al_truthy(HasTop) of
                true ->
                    case (al_truthy(Allowskip) andalso (SbP =:= nil orelse SbP =:= [])) of
                        true ->
                            _Th1_4 = St2b,
                            _Th2_4 = xa_be_a64_emit(['adr-lbl', 16, "rt_opt_sbworker"], _Th1_4),
                            _Th3_3 = xa_be_a64_emit(['ldr-x', 16, 16, 0], _Th2_4),
                            _Th4_2 = xa_be_a64_emit(['cmp-i', 16, 0], _Th3_3),
                            _Th5_2 = xa_be_a64_emit([bcond, "ne", SkipLbl], _Th4_2),
                            _Th6_2 = xa_be_a64_emit([bl, xa_be_a64_fn_lbl(TopFn, FnLblMap)], _Th5_2),
                            xa_be_a64_emit([lbl, SkipLbl], _Th6_2);
                        false -> xa_be_a64_emit([bl, xa_be_a64_fn_lbl(TopFn, FnLblMap)], St2b)
                    end;
                false -> St2b
            end,
            _Th1_5 = St3,
            _Th2_5 = xa_be_a64_emit(['mov-rr', 31, 29], _Th1_5),
            _Th3_4 = xa_be_a64_emit(['ldp-post', 29, 30, 31, 2], _Th2_5),
            xa_be_a64_emit([ret], _Th3_4)
    end,
    al_cons(al_nth(2, St4), lists:reverse(al_nth(0, St4))).

%% Synthesize the standard `xa_init_program` initializer (offloading static pair quotes into the lazy global DAG).
xa_be_a64_init_program_ir(Cmod, TopFn, FnLblMap) ->
    xa_be_a64_init_program_qs_dispatch(Cmod, TopFn, FnLblMap).

%% Demand-driven runtime call-graph shaker: keeps only rt-mod functions reachable from
%% user-lmod + extra-roots + core GC/error/string/symbol runtime routines.
%% Resolve a `h.clo.new` target (including `__xa_b_*` builtins) into its runtime function and closure labels for shaking.
xa_be_a64_shake_add_clo_ref(Cname, Acc) ->
    Subnm = case ((al_len(Cname) >= 7) andalso (al_sub(Cname, 0, 7) =:= "__xa_b_")) of
        true -> al_sub(Cname, 7, al_len(Cname));
        false -> Cname
    end,
    Bi = xa_builtin_info(Subnm),
    case (Bi =:= nil orelse Bi =:= []) of
        true -> al_cons(Cname, Acc);
        false -> [al_nth(1, Bi) | al_cons(al_nth(2, Bi), Acc)]
    end.

%% Extract all runtime symbol references implied by one AIR instruction (calls, closures, allocs, traps, ryu).
xa_be_a64_shake_fn_refs_inst(Ins, Acc) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    case ((Op =:= "call") orelse (Op =:= "call.u") orelse (Op =:= "call.rt")) of
        true -> Cn = xa_air_v_callee_name(Args),
        case (Cn =:= "rt_f64_to_str_raw") of
            true -> ["rt_ryu_format" | al_cons(Cn, Acc)];
            false -> al_cons(Cn, Acc)
        end;
        false -> case (Op =:= "l.sym.addr") of
            true -> al_cons(al_str(xa_air_v_op_arg1(al_nth(0, Args))), Acc);
            false -> case (Op =:= "h.clo.new") of
                true -> Acc1 = case (xa_list_len(Args) > 1) of
                    true -> ["rt_alloc_clo" | al_cons("rt_rem_slot", Acc)];
                    false -> Acc
                end,
                xa_be_a64_shake_add_clo_ref(xa_air_v_callee_name(Args), Acc1);
                false -> case (Op =:= "h.const") of
                    true -> case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                        true -> al_cons(al_str(xa_air_v_op_arg1(al_car(Args))), Acc);
                        false -> Acc
                    end;
                    false -> case (Op =:= "h.arena.enter") of
                        true -> al_cons("rt_arena_enter", Acc);
                        false -> case (Op =:= "h.arena.exit") of
                            true -> ["rt_arena_exit" | al_cons("rt_arena_exit_mv", Acc)];
                            false -> case (Op =:= "h.catch.enter") of
                                true -> al_cons("rt_err_catch_depth", Acc);
                                false -> case ((Op =:= "call.clo") orelse (Op =:= "h.mv.call")) of
                                    true -> al_cons("rt_call_clo", Acc);
                                    false -> case ((Op =:= "l.alloc") orelse (Op =:= "l.alloc.fill")) of
                                        true -> ["rt_alloc" | ["rt_alloc_slow" | al_cons("rt_rem_slot", Acc)]];
                                        false -> case (Op =:= "l.store.wb") of
                                            true -> al_cons("rt_rem_slot", Acc);
                                            false -> case ((Op =:= "l.sdiv") orelse (Op =:= "l.udiv") orelse (Op =:= "l.srem") orelse (Op =:= "l.urem")) of
                                                true -> al_cons("rt_div_zero", Acc);
                                                false -> Acc
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Extract all runtime symbol references implied by one AIR terminator (tailcalls, catch-ret, traps, unreachable).
xa_be_a64_shake_fn_refs_term(Tm, Acc) ->
    case (Tm =:= nil orelse Tm =:= []) of
        true -> Acc;
        false ->
            Op = al_str(xa_air_term_op(Tm)),
            Args = xa_air_term_args(Tm),
            case ((Op =:= "tailcall") orelse (Op =:= "tailcall.u") orelse (Op =:= "tailcall.rt")) of
                true -> Cn = xa_air_v_callee_name(Args),
                case (Cn =:= "rt_f64_to_str_raw") of
                    true -> ["rt_ryu_format" | al_cons(Cn, Acc)];
                    false -> al_cons(Cn, Acc)
                end;
                false -> case (Op =:= "tailcall.clo") of
                    true -> al_cons("rt_call_clo", Acc);
                    false -> case (Op =:= "h.catch-ret") of
                        true -> ["rt_arena_unwind_to" | al_cons("rt_unwind_return", Acc)];
                        false -> case (Op =:= "trap") of
                            true -> case (is_list(Args) andalso Args =/= []) of
                                true ->
                                    Kind = al_str(xa_air_v_op_arg1(al_car(Args))),
                                    al_cons(case (Kind =:= "user") of
    true -> "rt_b_error";
    false -> xa_be_a64_trap_label(Kind)
end, Acc);
                                false -> Acc
                            end;
                            false -> case (Op =:= "unreachable") of
                                true -> al_cons("rt_err_type", Acc);
                                false -> Acc
                            end
                        end
                    end
                end
            end
    end.

%% Scan all instructions in a block and accumulate referenced runtime symbols.
xa_be_a64_shake_scan_insts(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_be_a64_shake_scan_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                xa_be_a64_shake_fn_refs_inst(xa_air_v_inst_at(Insts, I), Acc)
            )
    end.

%% Scan all blocks and terminators of a function to gather outgoing runtime symbol references.
xa_be_a64_shake_scan_blks(Blks, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            Insts = xa_air_blk_insts(Blk),
            _Th1 = Acc,
            _Th2 = xa_be_a64_shake_scan_insts(Insts, 0, xa_air_v_ninsts(Insts), _Th1),
            _Th3 = xa_be_a64_shake_fn_refs_term(xa_air_blk_term(Blk), _Th2),
            xa_be_a64_shake_scan_blks(Blks, al_wrap((I + 1)), N, _Th3)
    end.

%% Collect all runtime symbol references across every function in a module.
xa_be_a64_shake_scan_mod_fns(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            xa_be_a64_shake_scan_mod_fns(
                al_cdr(Fns),
                xa_be_a64_shake_scan_blks(
                    xa_air_fn_blocks(al_car(Fns)),
                    0,
                    xa_air_v_nblks(xa_air_fn_blocks(al_car(Fns))),
                    Acc
                )
            )
    end.

%% Map each `(entry ...)` alias of a runtime function back to its canonical function name.
xa_be_a64_shake_reg_aliases(Aliases, Canon, AliasM) ->
    case (Aliases =:= nil orelse Aliases =:= []) of
        true -> AliasM;
        false -> xa_be_a64_shake_reg_aliases(al_cdr(Aliases), Canon, al_put(AliasM, al_car(Aliases), Canon))
    end.

%% Index runtime functions by name and entry alias, and collect all `rt_err_*` handlers as permanent roots.
xa_be_a64_shake_build_rt_maps(Fns, FnM, AliasM, AlwaysAcc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> [FnM, AliasM, AlwaysAcc];
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            Aliases = xa_be_a64_fn_entry_aliases(xa_air_fn_attrs(Fn), nil),
            FnM1 = al_put(FnM, Nm, Fn),
            AliasM1 = xa_be_a64_shake_reg_aliases(Aliases, Nm, al_put(AliasM, Nm, Nm)),
            Alw1 = case ((al_len(Nm) >= 7) andalso (al_sub(Nm, 0, 7) =:= "rt_err_")) of
                true -> al_cons(Nm, AlwaysAcc);
                false -> AlwaysAcc
            end,
            xa_be_a64_shake_build_rt_maps(al_cdr(Fns), FnM1, AliasM1, Alw1)
    end.

%% BFS/worklist reachability closure over runtime functions starting from user/core/extra roots.
xa_be_a64_shake_worklist(Wl, Visited, AliasM, FnM) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Visited;
        false ->
            Sym = al_car(Wl),
            Rest = al_cdr(Wl),
            Cname = case is_list(Sym) of
                true -> maps:get(Sym, AliasM, nil);
                false -> nil
            end,
            case (Cname =:= nil orelse Cname =:= []) of
                true -> xa_be_a64_shake_worklist(Rest, Visited, AliasM, FnM);
                false -> case maps:is_key(Cname, Visited) of
                    true -> xa_be_a64_shake_worklist(Rest, Visited, AliasM, FnM);
                    false -> Visited1 = al_put(Visited, Cname, true),
                    Fn = maps:get(Cname, FnM, nil),
                    Blks = case (Fn =:= nil orelse Fn =:= []) of
                        true -> nil;
                        false -> xa_air_fn_blocks(Fn)
                    end,
                    Refs = case (Blks =:= nil orelse Blks =:= []) of
                        true -> nil;
                        false -> xa_be_a64_shake_scan_blks(Blks, 0, xa_air_v_nblks(Blks), nil)
                    end,
                    xa_be_a64_shake_worklist(xa_rev_prepend(Refs, Rest), Visited1, AliasM, FnM)
                end
            end
    end.

%% Filter a runtime module's function list down to those marked reachable in `visited`.
xa_be_a64_shake_filter_fns(Fns, Visited, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            xa_be_a64_shake_filter_fns(
                al_cdr(Fns),
                Visited,
                case maps:is_key(xa_air_fn_name(Fn), Visited) of
                    true -> al_cons(Fn, Acc);
                    false -> Acc
                end
            )
    end.

%% Tree-shake the AArch64 AIR runtime module, retaining only functions reachable from user code and core roots.
xa_be_a64_shake_rt_fns(UserLmod, RtMod, ExtraRoots) ->
    RtFns = xa_air_mod_funcs(RtMod),
    Maps = xa_be_a64_shake_build_rt_maps(RtFns, #{}, #{}, nil),
    FnM = al_nth(0, Maps),
    AliasM = al_nth(1, Maps),
    ErrRoots = al_nth(2, Maps),
    CoreRoots = [
        "rt_alloc_slow",
        "rt_gc_run",
        "rt_gc_copy",
        "rt_gc_scan_obj",
        "rt_gc_scan_range",
        "rt_gc_sweep_syms",
        "rt_gc_grow_for",
        "rt_intern_buf",
        "rt_b_string_to_symbol",
        "rt_str_alloc",
        "rt_sb_stack_err",
        "rt_div_zero",
        "rt_prim_oob",
        "rt_b_error",
        "rt_fatal_str",
        "rt_err_notfn",
        "rt_err_arity",
        "rt_err_arity_clo",
        "rt_err_type",
        "rt_err_i64_val",
        "rt_err_catch_depth"
    ],
    URefs = xa_be_a64_shake_scan_mod_fns(xa_air_mod_funcs(UserLmod), nil),
    Wl0 = xa_rev_prepend(ErrRoots, xa_rev_prepend(CoreRoots, xa_rev_prepend(ExtraRoots, URefs))),
    Visited = xa_be_a64_shake_worklist(Wl0, #{}, AliasM, FnM),
    KeptFns = xa_be_a64_shake_filter_fns(RtFns, Visited, nil),
    xa_air_mk_mod(xa_air_mod_name(RtMod), xa_air_mod_data(RtMod), KeptFns, xa_air_mod_attrs(RtMod)).

%% Map referenced builtin closure labels to their underlying runtime implementation function labels.
xa_be_a64_collect_bclo_flbls(Refs, BcloTbl, Acc) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> Acc;
        false ->
            Ent = maps:get(al_car(Refs), BcloTbl, nil),
            case (Ent =:= nil orelse Ent =:= []) of
                true -> xa_be_a64_collect_bclo_flbls(al_cdr(Refs), BcloTbl, Acc);
                false -> xa_be_a64_collect_bclo_flbls(al_cdr(Refs), BcloTbl, al_cons(al_nth(0, Ent), Acc))
            end
    end.

%% Deduplicate a list of builtin closure labels while preserving first-seen order.
xa_be_a64_merge_bclos_loop(Xs, Seen, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            X = al_car(Xs),
            case (not maps:is_key(X, Seen)) of
                true -> xa_be_a64_merge_bclos_loop(al_cdr(Xs), al_put(Seen, X, true), al_cons(X, Acc));
                false -> xa_be_a64_merge_bclos_loop(al_cdr(Xs), Seen, Acc)
            end
    end.

%% Union and deduplicate two lists of referenced builtin closure labels.
xa_be_a64_merge_bclos(A, B) ->
    xa_be_a64_merge_bclos_loop(xa_append_fast(A, B), #{}, nil).

%% Insert every `'lbl` definition from an AArch64 code/data form list into a symbol set.
xa_be_a64_collect_lbls_into(Forms, Tbl) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Tbl;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= lbl) andalso (not al_null(al_nth(1, F)))) of
                true -> xa_be_a64_collect_lbls_into(al_cdr(Forms), al_put(Tbl, al_nth(1, F), true));
                false -> xa_be_a64_collect_lbls_into(al_cdr(Forms), Tbl)
            end
    end.

%% Assemble the required runtime shaker roots for `_start`/trampolines, builtin closures, quotes/bigints, and optional JIT
%% (`rt_w2p_alloc_vec_nil` and `rt_rem_slot` build a quoted vector too wide for init-frame staging in place).
xa_be_a64_extra_roots(Cmod0c, BcloFlbls, UsesJitP) ->
    xa_be_a64_extra_roots_opts(Cmod0c, BcloFlbls, UsesJitP, nil).

%% Remove only generic CLI roots, keeping the original order and preserving independent closure roots.
% local
xa_be_a64_custom_cli_roots(Roots, Generic, Acc) ->
    case (Roots =:= nil orelse Roots =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Root = al_car(Roots),
            xa_be_a64_custom_cli_roots(
                al_cdr(Roots),
                Generic,
                case al_truthy(xa_be_a64_in_list_p(Root, Generic)) of
                    true -> Acc;
                    false -> al_cons(Root, Acc)
                end
            )
    end.

%% Keep generic CLI roots for general-purpose and ACR dispatchers, not for proven custom CLI ELFs.
% local
xa_be_a64_extra_roots_opts(Cmod0c, BcloFlbls, UsesJitP, CliMainP) ->
    Startup = [
        "rt_gc_run",
        "rt_intern_buf",
        "rt_err_notfn",
        "rt_err_arity",
        "rt_err_arity_clo",
        "rt_err_type",
        "rt_err_i64_val",
        "rt_err_catch_depth",
        "rt_err_not_vec",
        "rt_fatal_str",
        "rt_b_vec",
        "rt_rem_slot",
        "rt_arena_unwind_to",
        "rt_arena_unwind_to_depth",
        "rt_sigaction_ign_pipe",
        "rt_init_main_stk",
        "rt_w1s_init_heap",
        "rt_freeze_const_globals",
        "rt_find_export",
        "rt_b_format_sexp",
        "rt_write_cstr",
        "rt_b_string_to_number",
        "rt_w1s_str_from_cstr",
        "rt_b_cons",
        "rt_b_reverse",
        "rt_b_parse_lisp",
        "rt_cli_args_list",
        "rt_b_car",
        "rt_b_cdr",
        "rt_apply_list",
        "rt_sb_stack_err",
        "rt_cli_file_arg",
        "rt_cli_aln_file_arg",
        "rt_cli_aln_manifest",
        "rt_cli_env_telemetry",
        "rt_cli_validate_flags",
        "rt_cli_run_repl",
        "rt_cli_run_comp_daemon",
        "rt_cli_emit_result",
        "rt_print_profile"
    ],
    BaseRoots = case al_truthy(CliMainP) of
        true -> xa_be_a64_custom_cli_roots(Startup, al_cons("rt_b_cdr", xa_air_m4b_generic_cli_roots()), nil);
        false -> Startup
    end,
    JitRoots = case al_truthy(UsesJitP) of
        true -> ["rt_sandbox_worker_main" | ["rt_w2s_jit_cli_exec" | al_cons("rt_w2s_jit_cli_cleanup", BaseRoots)]];
        false -> BaseRoots
    end,
    R0 = xa_rev_prepend(BcloFlbls, JitRoots),
    R1 = case al_null(xa_cmod_xcmbigord(Cmod0c)) of
        true -> R0;
        false -> al_cons("rt_cstr_to_num", R0)
    end,
    R2 = xa_air_rt_scan_quos_roots(xa_cmod_xcmquos(Cmod0c), nil, R1),
    R2.

%% Build compact AArch64 ELF shaker roots plus exact user+init+bclo list `u-all`, returning `(roots . u-all)`.
% local
xa_be_a64_extra_roots_compact(Cmod0c, URefs, BcloRefs0, BcloFlbls, UsesJitP, CliMainP) ->
    DdP = case xa_air_rt_in_list_p("rt_b_cli_args", URefs) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_rt_in_list_p("rt_clo_cli_args", BcloRefs0)
    end,
    InitQ = xa_air_rt_scan_quos_roots(
        xa_cmod_xcmquos(Cmod0c),
        nil,
        case al_null(xa_cmod_xcmbigord(Cmod0c)) of
            true -> nil;
            false -> ["rt_cstr_to_num"]
        end
    ),
    UAll = xa_append_fast(BcloFlbls, InitQ),
    Sb = xa_air_m4b_static_rt_roots_compact(DdP),
    Gen = ["rt_b_string_to_number" | ["rt_b_car" | al_cons("rt_b_cdr", xa_air_m4b_generic_cli_roots())]],
    R0 = case al_truthy(CliMainP) of
        true -> Sb;
        false -> xa_rev_prepend(Gen, Sb)
    end,
    R1 = case al_truthy(UsesJitP) of
        true -> ["rt_sandbox_worker_main" | ["rt_w2s_jit_cli_exec" | al_cons("rt_w2s_jit_cli_cleanup", R0)]];
        false -> R0
    end,
    al_cons(xa_rev_prepend(UAll, R1), UAll).

%% Emit minimal exit/ret/branch stubs for shaken-out JIT/CLI/alias entries referenced in `ref-m` (nil = emit all).
% local
xa_be_a64_unused_jit_cli_stubs_live(RtMod, RefM) ->
    Fns = xa_air_mod_funcs(RtMod),
    S0 = case (al_null(xa_air_rt_find_fn(Fns, "rt_sandbox_worker_main")) andalso
        ((RefM =:= nil orelse RefM =:= []) orelse
            al_truthy(xa_sb_has_p("rt_sandbox_worker_main", RefM)))) of
        true -> [[lbl, "rt_sandbox_worker_main"], [movz, 0, 1, 0], [movz, 8, 94, 0], [svc, 0]];
        false -> nil
    end,
    S1 = case (al_null(xa_air_rt_find_fn(Fns, "rt_w2s_jit_cli_exec")) andalso
        al_null(xa_air_rt_find_fn(Fns, "rt_aot_jit_cli_exec")) andalso
        ((RefM =:= nil orelse RefM =:= []) orelse al_truthy(xa_sb_has_p("rt_w2s_jit_cli_exec", RefM)))) of
        true -> [[lbl, "rt_w2s_jit_cli_exec"] | [[movz, 0, 1, 0] | [[movz, 8, 94, 0] | al_cons([svc, 0], S0)]]];
        false -> S0
    end,
    S2 = case (al_null(xa_air_rt_find_fn(Fns, "rt_w2s_jit_cli_cleanup")) andalso
        ((RefM =:= nil orelse RefM =:= []) orelse
            al_truthy(xa_sb_has_p("rt_w2s_jit_cli_cleanup", RefM)))) of
        true -> [[lbl, "rt_w2s_jit_cli_cleanup"] | al_cons([ret], S1)];
        false -> S1
    end,
    Alts = xa_append_fast(xa_air_rt_standalone_jit_alts(), xa_air_rt_zero_stub_alts()),
    xa_be_a64_standalone_jit_stubs_live(Alts, Fns, RefM, #{}, S2).

%% Emit minimal exit/ret stubs for `rt_sandbox_worker_main` / `rt_w2s_jit_cli_*` when JIT was shaken out.
xa_be_a64_unused_jit_cli_stubs(RtMod) ->
    xa_be_a64_unused_jit_cli_stubs_live(RtMod, nil).

%% Collect all string relocation target labels from one AArch64 chunk relocation list `rels` into `m`.
% local
xa_be_a64_collect_rels_lbls(Rels, M) ->
    case (Rels =:= nil orelse Rels =:= []) of
        true -> M;
        false ->
            Lbl = al_nth(2, al_car(Rels)),
            xa_be_a64_collect_rels_lbls(
                al_cdr(Rels),
                case is_list(Lbl) of
                    true -> xa_sb_put(Lbl, true, M);
                    false -> M
                end
            )
    end.

%% Collect all string relocation target labels across packed AArch64 code chunks `chunks` into `m`.
% local
xa_be_a64_collect_chunks_rel_lbls(Chunks, M) ->
    case (Chunks =:= nil orelse Chunks =:= []) of
        true -> M;
        false ->
            xa_be_a64_collect_chunks_rel_lbls(
                al_cdr(Chunks),
                xa_be_a64_collect_rels_lbls(al_nth(2, al_car(Chunks)), M)
            )
    end.

%% Collect all string target labels referenced by `(addr lbl)` entries in AArch64 user data `udata` into `m`.
% local
xa_be_a64_collect_udata_lbls(Udata, M) ->
    case (Udata =:= nil orelse Udata =:= []) of
        true -> M;
        false ->
            It = al_car(Udata),
            case ((is_list(It) andalso It =/= []) andalso (al_car(It) =:= addr) andalso is_list(al_nth(1, It))) of
                true -> xa_be_a64_collect_udata_lbls(al_cdr(Udata), xa_sb_put(al_nth(1, It), true, M));
                false -> xa_be_a64_collect_udata_lbls(al_cdr(Udata), M)
            end
    end.

%% True when AArch64 runtime `.data` label `nm` must be retained for `live-lbls`.
% local
xa_be_a64_rt_data_keep_lbl_p(Nm, LiveLbls) ->
    case xa_sb_has_p(Nm, LiveLbls) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_rt_bss_buffer_p(Nm) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    ((Nm =:= "rt_jit_symtab") orelse ((al_len(Nm) >= 7) andalso (al_sub(Nm, 0, 7) =:= "rt_clo_")))
            end
    end.

%% Merge an incoming AArch64 alignment directive `it` onto `pend-align`, keeping `'align16` over `'align8`.
% local
xa_be_a64_merge_align(PendAlign, It) ->
    case ((not (PendAlign =:= nil orelse PendAlign =:= [])) andalso (al_car(PendAlign) =:= align16)) of
        true -> PendAlign;
        false -> It
    end.

%% Shake canonical AArch64 runtime `.data` directives `xs` against referenced label map `live-lbls`, always preserving
%% the GC root range (`a64_static_roots_start`/`rt_static_roots_start..rt_static_roots_end`), the 416-byte `--gc-size`
%% anchor block (`rt_cli_argc..rt_peer_lock`), `rt_clo_*` closures, and `rt_jit_symtab`.
% local
xa_be_a64_shake_rt_data_loop(Xs, LiveLbls, Pin, Keep, PendAlign, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Xs),
            Op = case (is_list(It) andalso It =/= []) of
                true -> al_car(It);
                false -> nil
            end,
            case ((Op =:= align8) orelse (Op =:= align16)) of
                true -> case (not (Pin =:= nil orelse Pin =:= [])) of
                    true -> xa_be_a64_shake_rt_data_loop(al_cdr(Xs), LiveLbls, Pin, Keep, nil, al_cons(It, Acc));
                    false ->
                        xa_be_a64_shake_rt_data_loop(
                            al_cdr(Xs),
                            LiveLbls,
                            nil,
                            Keep,
                            xa_be_a64_merge_align(PendAlign, It),
                            Acc
                        )
                end;
                false -> case (Op =:= lbl) of
                    true -> Nm = al_nth(1, It),
                    AccA = case (PendAlign =:= nil orelse PendAlign =:= []) of
                        true -> Acc;
                        false -> al_cons(PendAlign, Acc)
                    end,
                    case (Pin =:= roots) of
                        true -> case (Nm =:= "rt_static_roots_end") of
                            true -> xa_be_a64_shake_rt_data_loop(al_cdr(Xs), LiveLbls, nil, nil, nil, al_cons(It, AccA));
                            false -> xa_be_a64_shake_rt_data_loop(al_cdr(Xs), LiveLbls, roots, true, nil, al_cons(It, AccA))
                        end;
                        false -> case (Pin =:= semi) of
                            true -> case (Nm =:= "rt_peer_lock") of
                                true -> xa_be_a64_shake_rt_data_loop(al_cdr(Xs), LiveLbls, nil, true, nil, al_cons(It, AccA));
                                false -> xa_be_a64_shake_rt_data_loop(al_cdr(Xs), LiveLbls, semi, true, nil, al_cons(It, AccA))
                            end;
                            false -> case ((Nm =:= "a64_static_roots_start") orelse (Nm =:= "rt_static_roots_start")) of
                                true -> xa_be_a64_shake_rt_data_loop(al_cdr(Xs), LiveLbls, roots, true, nil, al_cons(It, AccA));
                                false -> case (Nm =:= "rt_cli_argc") of
                                    true -> xa_be_a64_shake_rt_data_loop(al_cdr(Xs), LiveLbls, semi, true, nil, al_cons(It, AccA));
                                    false -> case al_truthy(xa_be_a64_rt_data_keep_lbl_p(Nm, LiveLbls)) of
                                        true -> xa_be_a64_shake_rt_data_loop(al_cdr(Xs), LiveLbls, nil, true, nil, al_cons(It, AccA));
                                        false -> xa_be_a64_shake_rt_data_loop(al_cdr(Xs), LiveLbls, nil, nil, nil, Acc)
                                    end
                                end
                            end
                        end
                    end;
                    false -> case al_truthy(Keep) of
                        true -> xa_be_a64_shake_rt_data_loop(al_cdr(Xs), LiveLbls, Pin, true, PendAlign, al_cons(It, Acc));
                        false -> xa_be_a64_shake_rt_data_loop(al_cdr(Xs), LiveLbls, Pin, nil, PendAlign, Acc)
                    end
                end
            end
    end.

%% Assemble AArch64 static runtime `.data` shaken directly by referenced label map `live-lbls` (full layout for JIT hosts).
% local
xa_be_a64_rt_data_shaken(BcloRefs, JitSyms, LiveLbls) ->
    Base = xa_be_a64_rt_data_for_opts(BcloRefs, JitSyms),
    case ((not (JitSyms =:= nil orelse JitSyms =:= [])) orelse (LiveLbls =:= nil orelse LiveLbls =:= [])) of
        true -> Base;
        false -> xa_be_a64_shake_rt_data_loop(Base, LiveLbls, nil, nil, nil, nil)
    end.

%% Route original ABI entries to retained standalone alternatives when absent from `fns` and referenced in `ref-m`.
% local
xa_be_a64_standalone_jit_stubs_live(Alts, Fns, RefM, Seen, Acc) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> Acc;
        false ->
            Edge = al_car(Alts),
            Orig = al_car(Edge),
            Alt = al_cdr(Edge),
            EmitP = case (not al_truthy(xa_sb_has_p(Orig, Seen))) of
                true ->
                    case ((RefM =:= nil orelse RefM =:= []) orelse al_truthy(xa_sb_has_p(Orig, RefM))) of
                        true ->
                            case al_truthy(xa_air_rt_find_fn(Fns, Alt)) of
                                true ->
                                    (not al_truthy(xa_air_rt_find_fn(Fns, Orig)));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Next = case al_truthy(EmitP) of
                true -> [[lbl, Orig] | al_cons([b, Alt], Acc)];
                false -> Acc
            end,
            Seen1 = case al_truthy(EmitP) of
                true -> xa_sb_put(Orig, true, Seen);
                false -> Seen
            end,
            xa_be_a64_standalone_jit_stubs_live(al_cdr(Alts), Fns, RefM, Seen1, Next)
    end.

%% Route the original ABI entries to retained standalone alternatives when the original entry is absent from `fns`.
% local
xa_be_a64_standalone_jit_stubs(Alts, Fns, Acc) ->
    xa_be_a64_standalone_jit_stubs_live(Alts, Fns, nil, #{}, Acc).

%% Insert a chunk's string symbol definitions into a defined-label lookup set.
xa_be_a64_collect_sdefs_into(Sdefs, Tbl) ->
    case (Sdefs =:= nil orelse Sdefs =:= []) of
        true -> Tbl;
        false -> xa_be_a64_collect_sdefs_into(al_cdr(Sdefs), al_put(Tbl, al_car(al_car(Sdefs)), true))
    end.

%% Gather all string symbol definitions across a list of packed code chunks.
xa_be_a64_collect_chunks_lbls(Chunks, Tbl) ->
    case (Chunks =:= nil orelse Chunks =:= []) of
        true -> Tbl;
        false ->
            xa_be_a64_collect_chunks_lbls(
                al_cdr(Chunks),
                xa_be_a64_collect_sdefs_into(al_nth(3, al_car(Chunks)), Tbl)
            )
    end.

%% Route original ABI entries to retained standalone alternatives using O(1) membership map `names-m` and `ref-m`.
% local
xa_be_a64_standalone_jit_stubs_live_m(Alts, NamesM, RefM, Seen, Acc) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> Acc;
        false ->
            Edge = al_car(Alts),
            Orig = al_car(Edge),
            Alt = al_cdr(Edge),
            EmitP = case (not al_truthy(xa_sb_has_p(Orig, Seen))) of
                true ->
                    case ((RefM =:= nil orelse RefM =:= []) orelse al_truthy(xa_sb_has_p(Orig, RefM))) of
                        true ->
                            case al_truthy(xa_sb_has_p(Alt, NamesM)) of
                                true ->
                                    (not al_truthy(xa_sb_has_p(Orig, NamesM)));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Next = case al_truthy(EmitP) of
                true -> [[lbl, Orig] | al_cons([b, Alt], Acc)];
                false -> Acc
            end,
            Seen1 = case al_truthy(EmitP) of
                true -> xa_sb_put(Orig, true, Seen);
                false -> Seen
            end,
            xa_be_a64_standalone_jit_stubs_live_m(al_cdr(Alts), NamesM, RefM, Seen1, Next)
    end.

%% Unused JIT CLI stubs and standalone forwarding stubs from O(1) kept-routine map `names-m`, filtered by `ref-m`.
% local
xa_be_a64_unused_jit_cli_stubs_live_m(NamesM, RefM) ->
    S0 = case ((not al_truthy(xa_sb_has_p("rt_sandbox_worker_main", NamesM))) andalso
        ((RefM =:= nil orelse RefM =:= []) orelse
            al_truthy(xa_sb_has_p("rt_sandbox_worker_main", RefM)))) of
        true -> [[lbl, "rt_sandbox_worker_main"], [movz, 0, 1, 0], [movz, 8, 94, 0], [svc, 0]];
        false -> nil
    end,
    S1 = case ((not al_truthy(xa_sb_has_p("rt_w2s_jit_cli_exec", NamesM))) andalso
        (not al_truthy(xa_sb_has_p("rt_aot_jit_cli_exec", NamesM))) andalso
        ((RefM =:= nil orelse RefM =:= []) orelse al_truthy(xa_sb_has_p("rt_w2s_jit_cli_exec", RefM)))) of
        true -> [[lbl, "rt_w2s_jit_cli_exec"] | [[movz, 0, 1, 0] | [[movz, 8, 94, 0] | al_cons([svc, 0], S0)]]];
        false -> S0
    end,
    S2 = case ((not al_truthy(xa_sb_has_p("rt_w2s_jit_cli_cleanup", NamesM))) andalso
        ((RefM =:= nil orelse RefM =:= []) orelse
            al_truthy(xa_sb_has_p("rt_w2s_jit_cli_cleanup", RefM)))) of
        true -> [[lbl, "rt_w2s_jit_cli_cleanup"] | al_cons([ret], S1)];
        false -> S1
    end,
    Alts = xa_append_fast(xa_air_rt_standalone_jit_alts(), xa_air_rt_zero_stub_alts()),
    xa_be_a64_standalone_jit_stubs_live_m(Alts, NamesM, RefM, #{}, S2).

%% Filter label list `ks` to those registered in builtin closure table `bclo-tbl`.
% local
xa_be_a64_bclo_filter(Ks, BcloTbl, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xa_be_a64_bclo_filter(
                al_cdr(Ks),
                BcloTbl,
                case al_truthy(xa_sb_has_p(al_car(Ks), BcloTbl)) of
                    true -> al_cons(al_car(Ks), Acc);
                    false -> Acc
                end
            )
    end.

%% Insert each builtin closure's target function label from `bclo-refs` via `bclo-tbl` into label map `m`.
% local
xa_be_a64_add_bclo_flbls(BcloRefs, BcloTbl, M) ->
    case (BcloRefs =:= nil orelse BcloRefs =:= []) of
        true -> M;
        false ->
            Ent = xa_sb_get_val(al_car(BcloRefs), BcloTbl),
            xa_be_a64_add_bclo_flbls(
                al_cdr(BcloRefs),
                BcloTbl,
                case (is_list(Ent) andalso Ent =/= []) of
                    true -> xa_sb_put(al_car(Ent), true, M);
                    false -> M
                end
            )
    end.

%% Compile the shaken runtime, synthesize `xa_init_program` and JIT symtab, and link user+runtime+top chunks into ELF64.
xa_be_a64_finish_elf_from_user_opts(UChunks, TopChunks, Cmod0c, UsesJitP, BcloRefs0, RtPr, TopFn, FnLblMap0) ->
    BcloTbl = xa_air_rt_bclo_table(),
    RawP = ((is_list(RtPr) andalso RtPr =/= []) andalso
        al_pairp(al_cdr(RtPr)) andalso
        al_pairp(al_cdr(al_cdr(RtPr)))),
    RtMod = case al_truthy(RawP) of
        true -> nil;
        false -> al_car(RtPr)
    end,
    RtFnLblMap = case al_truthy(RawP) of
        true -> al_nth(3, RtPr);
        false -> al_cdr(RtPr)
    end,
    RtModData = case al_truthy(RawP) of
        true -> al_car(RtPr);
        false -> xa_air_mod_data(RtMod)
    end,
    RtDm = xa_be_a64_build_data_map_loop(RtModData, #{}),
    Cmod0p = xa_air_preintern_data_loop(RtModData, Cmod0c),
    RtRes = case al_truthy(RawP) of
        true -> xa_be_a64_compile_full_rt_packed(al_nth(1, RtPr), al_nth(2, RtPr), RtFnLblMap, RtDm, Cmod0p);
        false -> xa_be_a64_compile_mod_packed_par(xa_air_mod_funcs(RtMod), RtFnLblMap, RtDm, Cmod0p, nil, nil)
    end,
    RtPl = case al_truthy(xa_air_err_p(RtRes)) of
        true -> error(al_cdr(RtRes));
        false -> al_cdr(RtRes)
    end,
    RtChunks = al_nth(0, RtPl),
    Cmod1 = xa_be_a64_cmod_reset_code(al_nth(1, RtPl)),
    Ipr = xa_be_a64_init_program_ir(Cmod1, TopFn, FnLblMap0),
    Modf = al_car(Ipr),
    InitIr = al_cdr(Ipr),
    Udata = xa_be_a64_x86data_to_a64_loop(xa_build_user_data_pooled(Modf), nil),
    RtNamesM = case ((not al_truthy(UsesJitP)) andalso al_truthy(RawP)) of
        true -> xa_air_rt_rform_names_map(al_nth(1, RtPr), #{});
        false -> nil
    end,
    CliMainP = case (not al_truthy(UsesJitP)) of true -> xa_air_m4b_main_export_p(Cmod0c); false -> nil end,
    RtRefs0 = case al_truthy(UsesJitP) of
        true -> nil;
        false ->
            _Th1 = xa_be_a64_collect_chunks_rel_lbls(UChunks, #{}),
            _Th2 = xa_be_a64_collect_chunks_rel_lbls(TopChunks, _Th1),
            _Th3 = xa_be_a64_collect_chunks_rel_lbls(RtChunks, _Th2),
            _Th4 = xa_obj_a64_collect_ref_lbls(InitIr, _Th3),
            xa_be_a64_collect_udata_lbls(Udata, _Th4)
    end,
    BcloRefsF = case al_truthy(UsesJitP) of
        true -> maps:keys(BcloTbl);
        false -> case al_truthy(RawP) of
            true -> xa_be_a64_merge_bclos(
                BcloRefs0,
                xa_be_a64_merge_bclos(
                    xa_be_a64_bclo_filter(maps:keys(RtRefs0), BcloTbl, nil),
                    xa_air_rt_bclo_refs_from_fn_lists(nil, RtModData, Modf, BcloTbl)
                )
            );
            false -> xa_be_a64_merge_bclos(
                xa_be_a64_merge_bclos(BcloRefs0, xa_air_rt_collect_bclo_refs(RtMod, Cmod0c)),
                xa_air_rt_collect_bclo_refs(nil, Modf)
            )
        end
    end,
    RtRefs = case al_truthy(UsesJitP) of
        true -> nil;
        false -> xa_be_a64_add_bclo_flbls(BcloRefsF, BcloTbl, RtRefs0)
    end,
    ShaniP = case UsesJitP of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_sb_has_p("rt_sha256_blocks_shani", RtRefs)
    end,
    Crc32cP = case UsesJitP of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            xa_sb_has_p("rt_crc32c_hw", RtRefs)
    end,
    GcP = case UsesJitP of
        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
        _ ->
            case xa_sb_has_p("rt_gc_entry", RtRefs) of
                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                _ ->
                    case al_truthy(RawP) of
                        true -> xa_sb_has_p("rt_gc_run", RtNamesM);
                        false -> (not al_null(xa_air_rt_find_fn(xa_air_mod_funcs(RtMod), "rt_gc_run")))
                    end
            end
    end,
    TryP = case UsesJitP of
        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
        _ ->
            case xa_sb_has_p("rt_b_xa_try", RtRefs) of
                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                _ ->
                    xa_sb_has_p("rt_try_catch", RtRefs)
            end
    end,
    CatchP = case (not al_truthy(TryP)) of
        true ->
            case xa_sb_has_p("rt_catch_barrier", RtRefs) of
                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                _ ->
                    case xa_sb_has_p("rt_unwind_return", RtRefs) of
                        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                        _ ->
                            xa_sb_has_p("rt_bad_ret", RtRefs)
                    end
            end;
        false -> nil
    end,
    CloneP = case UsesJitP of
        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
        _ ->
            xa_sb_has_p("rt_clone_thread", RtRefs)
    end,
    SbljP = case UsesJitP of
        AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
        _ ->
            case TryP of
                AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                _ ->
                    case xa_sb_has_p("rt_sb_longjmp", RtRefs) of
                        AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                        _ ->
                            xa_sb_has_p("rt_jit_invoke_tramp", RtRefs)
                    end
            end
    end,
    TguardP = case UsesJitP of
        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
        _ ->
            case xa_sb_has_p("rt_tail_guard", RtRefs) of
                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                _ ->
                    xa_sb_has_p("rt_tail_guard_chk", RtRefs)
            end
    end,
    CvecP = case UsesJitP of
        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
        _ ->
            xa_sb_has_p("rt_call_clo_vec", RtRefs)
    end,
    DdP = case UsesJitP of
        AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
        _ ->
            case case al_truthy(RawP) of
                true -> xa_sb_has_p("rt_b_cli_args", RtNamesM);
                false -> (not al_null(xa_air_rt_find_fn(xa_air_mod_funcs(RtMod), "rt_b_cli_args")))
            end of
                AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                _ ->
                    xa_air_rt_in_list_p("rt_clo_cli_args", BcloRefsF)
            end
    end,
    TrampOnly = xa_be_a64_trampoline_ir_shaken_ext(
        CliMainP,
        DdP,
        GcP,
        TryP,
        CatchP,
        CloneP,
        SbljP,
        UsesJitP,
        TguardP,
        CvecP,
        ShaniP,
        Crc32cP
    ),
    StubRefs = case al_truthy(UsesJitP) of
        true -> nil;
        false -> xa_obj_a64_collect_ref_lbls(TrampOnly, RtRefs)
    end,
    JitStubs = case al_truthy(UsesJitP) of
        true -> nil;
        false -> case al_truthy(RawP) of
            true -> xa_be_a64_unused_jit_cli_stubs_live_m(RtNamesM, StubRefs);
            false -> xa_be_a64_unused_jit_cli_stubs_live(RtMod, StubRefs)
        end
    end,
    PfxIr = xa_append_fast(TrampOnly, JitStubs),
    PfxChunk = xa_be_a64_stream_finish_chunk(xa_be_a64_stream_add_fn_ir(PfxIr, 0, xa_be_a64_stream_new(0, nil))),
    InitChunk = xa_be_a64_stream_finish_chunk(xa_be_a64_stream_add_fn_ir(InitIr, 0, xa_be_a64_stream_new(0, nil))),
    JitSyms = case al_truthy(UsesJitP) of
        true ->
            RtData0 = xa_be_a64_rt_data_for_opts(BcloRefsF, nil),
            DefLbls = begin
                _Th1_1 = al_put(#{}, "xa_bss_base", true),
                _Th2_1 = xa_be_a64_collect_sdefs_into(al_nth(3, PfxChunk), _Th1_1),
                _Th3_1 = xa_be_a64_collect_chunks_lbls(RtChunks, _Th2_1),
                xa_be_a64_collect_lbls_into(RtData0, _Th3_1)
            end,
            xa_air_rt_filter_defined_syms(xa_air_rt_jit_syms_from(RtFnLblMap), DefLbls, nil);
        false -> nil
    end,
    CodeChunks = al_cons(PfxChunk, xa_append_fast(RtChunks, xa_append_fast(UChunks, al_cons(InitChunk, TopChunks)))),
    LiveLbls = case al_truthy(UsesJitP) of
        true -> nil;
        false -> xa_be_a64_collect_chunks_rel_lbls([PfxChunk, InitChunk], RtRefs)
    end,
    RtData = xa_be_a64_rt_data_shaken(BcloRefsF, JitSyms, LiveLbls),
    JitNoteP = case al_truthy(UsesJitP) of
        true ->
            xa_str_in_list_p("xa-jit-compile", xa_export_names_for(Modf));
        false -> nil
    end,
    xa_dwarf_a64_link(Modf, CodeChunks, RtData, Udata, JitNoteP).

%% Link compiled user chunks into an AArch64 ELF64 binary with no separate post-init top chunks.
xa_be_a64_finish_elf_from_user(UChunks, Cmod0c, UsesJitP, BcloRefs0, RtPr, TopFn, FnLblMap0) ->
    xa_be_a64_finish_elf_from_user_opts(
        UChunks,
        nil,
        Cmod0c,
        UsesJitP,
        BcloRefs0,
        RtPr,
        TopFn,
        FnLblMap0
    ).

%% Merge the top-init fused worker result into the main AArch64 fused payload while keeping its code chunks separate.
xa_be_a64_merge_top_fused(TopRes, Mpl, NewId) ->
    case (TopRes =:= nil orelse TopRes =:= []) of
        true -> [nil, al_nth(1, Mpl), al_nth(2, Mpl), al_nth(3, Mpl), al_nth(4, Mpl)];
        false -> case al_truthy(xa_air_err_p(TopRes)) of
            true -> error(al_cdr(TopRes));
            false -> Cmod = al_nth(1, Mpl),
            M2 = xa_be_a64_par_merge_fused_res(
                al_vec([TopRes]),
                0,
                1,
                Cmod,
                NewId,
                nil,
                lists:reverse(al_nth(2, Mpl)),
                al_nth(3, Mpl),
                al_nth(4, Mpl),
                xa_cmod_xcmsyms(Cmod),
                xa_cmod_xcmsymord(Cmod),
                xa_cmod_xcmstrs(Cmod),
                xa_cmod_xcmstrord(Cmod),
                xa_cmod_xcmbigs(Cmod),
                xa_cmod_xcmbigord(Cmod),
                xa_cmod_xcmquos(Cmod),
                xa_cmod_xcmdata(Cmod)
            ),
            case al_truthy(xa_air_err_p(M2)) of
                true -> error(al_cdr(M2));
                false -> al_cdr(M2)
            end
        end
    end.

%% Select the full raw runtime for JIT, or compactly shake with full module/export/profile context,
%% returning raw `(rt-data rforms sigs lbl-map)` so workers lower and compile in one fused parallel wave.
% local
xa_be_a64_elf_rt_plan_ext(UsesJitP, Refs, UAll, Roots, BcloRefs, Cmod, CliMainP, DaemonP) ->
    case al_truthy(UsesJitP) of
        true -> xa_air_rt_full_raw_and_lbl_map_for("aarch64");
        false ->
            ExtraRoots = case al_truthy(CliMainP) of
                true -> Roots;
                false -> xa_air_m4b_unbacked_jit_roots(Refs, BcloRefs, Roots, true)
            end,
            AllZeroP = case (not al_truthy(CliMainP)) of true -> xa_air_m4b_exports_all_zero_p(Cmod); false -> nil end,
            HasReplP = case (not al_truthy(CliMainP)) of
                true ->
                    xa_air_m4b_exports_has_repl_step_p(Cmod);
                false -> nil
            end,
            Alts = xa_air_rt_compact_elf_alts_ext(Refs, UAll, ExtraRoots, DaemonP, Cmod, CliMainP, AllZeroP, HasReplP),
            LinkMode = al_cons(compact, Alts),
            Raw = xa_air_rt_shaken_raw_from_refs_opts("aarch64", Refs, ExtraRoots, LinkMode, nil),
            Names = xa_air_rt_rform_names_map(al_nth(1, Raw), #{}),
            case (al_truthy(xa_sb_has_p("rt_b_xa_jit_sandbox_isolated", Names)) andalso
                (not al_truthy(xa_sb_has_p("rt_sandbox_worker_main", Names)))) of
                true ->
                    xa_air_rt_shaken_raw_from_refs_opts(
                        "aarch64",
                        Refs,
                        al_cons("rt_sandbox_worker_main", ExtraRoots),
                        LinkMode,
                        nil
                    );
                false -> Raw
            end
    end.

%% Select the full raw runtime for JIT. Otherwise trim routines and data, preserving the diagnostics
%% of unbacked JIT calls and adding a worker entry only if its launching routine is reachable.
% local
xa_be_a64_elf_rt_plan(UsesJitP, Refs, Roots, BcloRefs, DaemonP) ->
    xa_be_a64_elf_rt_plan_ext(UsesJitP, Refs, nil, Roots, BcloRefs, nil, nil, DaemonP).

%% End-to-end Linux AArch64 static ELF64 compiler from Alien AST forms (fused parallel pipeline for >=64 defs)
%% honoring `--profile` (per-function fids, no inlining), `--check-contracts`, and `--trace`.
% !caps: (!jit !io !try)
xa_be_a64_build_elf_from_air_opts(Forms, CapsStr, Shk, Prof, Pure, O2, Contracts, TraceFn) ->
    xa_be_a64_build_elf_from_cmod(
        xa_be_a64_cmod_with_dotprod(
            xa_be_a64_cmod_with_lse(
                xa_air_prep_cmod_opts(Forms, CapsStr, Shk, Prof, Pure, O2, Contracts, TraceFn, true),
                xa_be_a64_cli_lse_p()
            ),
            xa_be_a64_cli_dotprod_p()
        ),
        Prof
    ).

%% Compile the prepared module `cmod` (profiling with `prof`) into a Linux AArch64 static ELF64 image, through the
%% fused parallel pipeline for >=64 definitions.
% !caps: (!jit !io !try)
xa_be_a64_build_elf_from_cmod(Cmod, Prof) ->
    xa_be_a64_build_elf_from_cmod_tgt(xa_be_a64_cmod_with_tgt(Cmod), Prof).

%% `cmod` naming the AArch64 Linux target when its options name none, so target checks made while lowering (such as
%% the raw `f64` argument register budget of xa-air-l-rcc-fp-cap) see the ISA being compiled.
xa_be_a64_cmod_with_tgt(Cmod) ->
    Mo = xa_cmod_mt_opts(Cmod),
    case ((is_list(Mo) andalso Mo =/= []) andalso (not al_null(al_nth(0, Mo)))) of
        true -> Cmod;
        false ->
            xa_cmod_set_cflags(
                Cmod,
                xa_cflags_with_mt(
                    xa_cmod_cflags(Cmod),
                    al_cons(xa_tgt_lookup("aarch64-linux"), case (is_list(Mo) andalso Mo =/= []) of
                        true -> al_cdr(Mo);
                        false -> [nil, nil, "", 0, 0]
                    end)
                )
            )
    end.

%% Worker of `xa-be-a64-build-elf-from-cmod` on a module that names its target.
% !caps: (!jit !io !try)
xa_be_a64_build_elf_from_cmod_tgt(Cmod0, Prof) ->
    VerifyIr = xa_cli_verify_ir_p(),
    TopFn = xa_air_pick_top_fn(xa_cmod_xcmfuns(Cmod0), 0),
    NF0 = al_wrap((xa_list_len(xa_cmod_xcmfunord(Cmod0)) + xa_list_len(xa_cmod_xcmtops(Cmod0)))),
    FnLblMap0 = xa_air_build_fn_lbl_map(Cmod0, TopFn),
    Sb = xa_cmod_sandbox_p(Cmod0),
    BcloTbl = xa_air_rt_bclo_table(),
    case ((not (Prof =:= o0)) andalso
        (VerifyIr =:= nil orelse VerifyIr =:= []) andalso
        (Sb =:= nil orelse Sb =:= []) andalso
        (NF0 >= 64) andalso
        al_null(xa_air_wproof_module_proposals_p(Cmod0))) of
        true ->
            Sr = xa_air_l_scan_cmod(Cmod0, TopFn, nil),
            case al_truthy(xa_air_err_p(Sr)) of
                true -> error(al_cdr(Sr));
                false ->
                    FnLblMapp = xa_air_add_scan_def_lbls(Sr, FnLblMap0),
                    FnSigs = al_nth(0, al_cdr(Sr)),
                    DSp = xa_air_split_top_defs(al_nth(1, al_cdr(Sr)), TopFn, nil, nil),
                    Defs = al_car(DSp),
                    TopDefs = al_cdr(DSp),
                    NDefs = xa_list_len(Defs),
                    Nworkers = case (NF0 >= 160) of
                        true -> 8;
                        false -> 4
                    end,
                    Qd = al_div(NDefs, Nworkers),
                    Rd = al_mod(NDefs, Nworkers),
                    Cmodp = xa_par_preintern_loop(
                        xa_cmod_xcmtops(Cmod0),
                        xa_par_preintern_defuns(xa_cmod_xcmfunord(Cmod0), Cmod0)
                    ),
                    Cmodw = xa_be_a64_cmod_chunk_init(Cmodp, 0),
                    Id0 = xa_cmod_xcmid(Cmodp),
                    SvM = xa_be_a64_compute_ast_sv_lbls(Defs, FnSigs, FnLblMapp),
                    Tasks = xa_be_a64_split_fused_chunks_loop(
                        Defs,
                        0,
                        Nworkers,
                        Qd,
                        Rd,
                        Id0,
                        Cmodw,
                        FnSigs,
                        FnLblMapp,
                        TopFn,
                        Prof,
                        SvM,
                        nil
                    ),
                    ResVec = pmap_vec('xa-be-a64-par-fused-chunk', Tasks),
                    TopRes = case (TopDefs =:= nil orelse TopDefs =:= []) of
                        true -> nil;
                        false ->
                            xa_be_a64_par_fused_chunk(
                                [
                                    Nworkers,
                                    (Id0 + ((Nworkers + 1) * 10000000)),
                                    ((Nworkers + 1) * 1000000),
                                    TopDefs,
                                    Cmodw,
                                    FnSigs,
                                    FnLblMapp,
                                    TopFn,
                                    Prof,
                                    SvM
                                ]
                            )
                    end,
                    NewId = (Id0 + ((Nworkers + 2) * 10000000)),
                    Mres = xa_be_a64_par_merge_fused_res(
                        ResVec,
                        0,
                        Nworkers,
                        Cmodp,
                        NewId,
                        nil,
                        nil,
                        nil,
                        nil,
                        xa_cmod_xcmsyms(Cmodp),
                        xa_cmod_xcmsymord(Cmodp),
                        xa_cmod_xcmstrs(Cmodp),
                        xa_cmod_xcmstrord(Cmodp),
                        xa_cmod_xcmbigs(Cmodp),
                        xa_cmod_xcmbigord(Cmodp),
                        xa_cmod_xcmquos(Cmodp),
                        xa_cmod_xcmdata(Cmodp)
                    ),
                    Mpl0 = case al_truthy(xa_air_err_p(Mres)) of
                        true -> error(al_cdr(Mres));
                        false -> al_cdr(Mres)
                    end,
                    Mpl = xa_be_a64_merge_top_fused(TopRes, Mpl0, NewId),
                    UChunks = al_nth(0, Mpl0),
                    TopChunks = al_nth(0, Mpl),
                    Cmod0c = al_nth(1, Mpl),
                    URefs = al_nth(2, Mpl),
                    BcloRefs0 = al_nth(3, Mpl),
                    UsesJitP = al_nth(4, Mpl),
                    BcloFlbls = xa_be_a64_collect_bclo_flbls(BcloRefs0, BcloTbl, nil),
                    CliMainP = xa_air_m4b_main_export_p(Cmod0c),
                    ErPr = xa_be_a64_extra_roots_compact(Cmod0c, URefs, BcloRefs0, BcloFlbls, UsesJitP, CliMainP),
                    RtPr = xa_be_a64_elf_rt_plan_ext(
                        UsesJitP,
                        URefs,
                        al_cdr(ErPr),
                        al_car(ErPr),
                        BcloRefs0,
                        Cmod0c,
                        CliMainP,
                        xa_air_m4b_daemon_export_p(Cmod0c)
                    ),
                    xa_be_a64_finish_elf_from_user_opts(
                        UChunks,
                        TopChunks,
                        Cmod0c,
                        UsesJitP,
                        BcloRefs0,
                        RtPr,
                        TopFn,
                        FnLblMapp
                    )
            end;
        false ->
            Lr = xa_air_l_lower_mod_cmod_opts(Cmod0, TopFn, ["module", true, nil]),
            Hmod0 = case al_truthy(xa_air_err_p(Lr)) of
                true -> error(al_cdr(Lr));
                false -> al_cdr(Lr)
            end,
            Hmod = xa_obj_add_fn_attr_mod(Hmod0, "tgt-a64"),
            ModData = xa_air_mod_data(Hmod),
            DataMap = xa_be_a64_build_data_map_loop(ModData, #{}),
            O0P = (Prof =:= o0),
            ProfReal = case al_truthy(O0P) of
                true -> nil;
                false -> Prof
            end,
            NoInl = case O0P of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((not (ProfReal =:= nil orelse ProfReal =:= [])) orelse (not al_null(xa_cmod_trace_fn(Cmod0))))
            end,
            Lmod = xa_air_opt_compile_hmod_opts(O0P, Hmod, NoInl),
            _Verify = case al_truthy(VerifyIr) of
                true -> xa_air_m4b_verify_user(Lmod);
                false -> true
            end,
            Lfuncs0 = xa_air_mod_funcs(Lmod),
            FnLblMap = xa_air_reg_lifted_lams_loop(Lfuncs0, FnLblMap0, 0),
            LamDacc = xa_air_emit_lam_clos_loop(Lfuncs0, FnLblMap, TopFn, xa_cmod_xcmfuns(Cmod0), xa_cmod_xcmdata(Cmod0)),
            Cmod0b = xa_be_a64_cmod_set_data(Cmod0, LamDacc),
            Cmod0p = xa_air_preintern_data_loop(ModData, Cmod0b),
            Lfuncs = case (ProfReal =:= nil orelse ProfReal =:= []) of
                true -> Lfuncs0;
                false -> xa_air_attach_prof_fids_loop(Lfuncs0, xa_cmod_xcmfuns(Cmod0p), TopFn, nil)
            end,
            FSp = xa_air_split_top_fn(Lfuncs, TopFn, xa_cmod_xcmfuns(Cmod0p), nil, nil),
            UNhr = xa_be_a64_user_nhr_fns(al_car(FSp), Cmod0p),
            URes = xa_be_a64_compile_mod_packed_par_nhr(al_car(FSp), FnLblMap, DataMap, Cmod0p, nil, VerifyIr, UNhr),
            UPl = case al_truthy(xa_air_err_p(URes)) of
                true -> error(al_cdr(URes));
                false -> al_cdr(URes)
            end,
            UChunks_1 = al_nth(0, UPl),
            Cmod0c1 = al_nth(1, UPl),
            TRes = case al_null(al_cdr(FSp)) of
                true -> xa_air_ok([nil, Cmod0c1]);
                false -> xa_be_a64_compile_mod_packed_par_nhr(al_cdr(FSp), FnLblMap, DataMap, Cmod0c1, nil, VerifyIr, UNhr)
            end,
            TPl = case al_truthy(xa_air_err_p(TRes)) of
                true -> error(al_cdr(TRes));
                false -> al_cdr(TRes)
            end,
            TopChunks_1 = al_nth(0, TPl),
            Cmod0c_1 = al_nth(1, TPl),
            BcloRefs0_1 = xa_air_rt_collect_bclo_refs(Lmod, Cmod0c_1),
            Refs = xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(Lmod), nil),
            UsesJitP_1 = case xa_air_rt_any_jit_fn_p(xa_air_mod_funcs(Lmod)) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_air_m4b_any_full_runtime_ref_p(Refs) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xa_air_m4b_any_full_runtime_ref_p(BcloRefs0_1)
                    end
            end,
            BcloFlbls_1 = xa_be_a64_collect_bclo_flbls(BcloRefs0_1, BcloTbl, nil),
            CliMainP_1 = xa_air_m4b_main_export_p(Cmod0c_1),
            ErPr_1 = xa_be_a64_extra_roots_compact(Cmod0c_1, Refs, BcloRefs0_1, BcloFlbls_1, UsesJitP_1, CliMainP_1),
            RtPr_1 = xa_be_a64_elf_rt_plan_ext(
                UsesJitP_1,
                Refs,
                al_cdr(ErPr_1),
                al_car(ErPr_1),
                BcloRefs0_1,
                Cmod0c_1,
                CliMainP_1,
                xa_air_m4b_daemon_export_p(Cmod0c_1)
            ),
            xa_be_a64_finish_elf_from_user_opts(
                UChunks_1,
                TopChunks_1,
                Cmod0c_1,
                UsesJitP_1,
                BcloRefs0_1,
                RtPr_1,
                TopFn,
                FnLblMap
            )
    end.

%% Default-option AArch64 AIR ELF64 build (no profiling, contracts, or tracing).
% !caps: (!jit !io !try)
xa_be_a64_build_elf_from_air(Forms, CapsStr, Shk, Pure, O2) ->
    xa_be_a64_build_elf_from_air_opts(Forms, CapsStr, Shk, nil, Pure, O2, nil, nil).

%% Compile Alien AST forms to a packed Linux AArch64 ELF64 image with default full-caps, shaken, pure settings.
% !caps: (!jit !io !try)
xa_be_a64_compile_elf_packed(Forms) ->
    xa_be_a64_build_elf_from_air(Forms, "all", true, true, nil).

%% Compile the trusted `tools/xa_eval_ext.aln` evaluator into a packed Linux AArch64 ELF64 binary with the host actor
%% stash ops (`__xa_recv_stash_take` / `__xa_recv_stash_put`) admitted; every other source keeps rejecting them.
% !caps: (!jit !io !try)
xa_be_a64_compile_elf_eval(Forms) ->
    TcMode = case al_truthy(xa_cli_no_typecheck_p()) of
        true -> true;
        false -> case al_truthy(xa_cli_strict_types_p()) of
            true -> strict;
            false -> nil
        end
    end,
    xa_be_a64_build_elf_from_cmod(
        xa_be_a64_cmod_with_dotprod(
            xa_be_a64_cmod_with_lse(
                xa_air_prep_cmod_core(Forms, "all", true, nil, true, nil, nil, nil, true, TcMode, nil, true, nil),
                xa_be_a64_cli_lse_p()
            ),
            xa_be_a64_cli_dotprod_p()
        ),
        nil
    ).

%% Read an `.aln` source file, compile it to a standalone Linux AArch64 ELF64 binary, and write it to disk.
% !caps: (!jit !fs !io !try)
xa_be_a64_compile_to_elf_file(AlnPath, OutElfPath) ->
    Src = read_file(AlnPath),
    Forms = xa_std_parse_lisp(Src),
    Packed = xa_be_a64_build_elf_from_air(Forms, "all", true, true, nil),
    xa_write_elf_raw(OutElfPath, Packed).

%% Build a fast lookup map from host runtime symbol names to absolute 64-bit addresses for JIT linking.
xa_be_a64_jit_ext_tbl(Symalist, Tbl) ->
    case (Symalist =:= nil orelse Symalist =:= []) of
        true -> Tbl;
        false ->
            Ent = al_car(Symalist),
            xa_be_a64_jit_ext_tbl(al_cdr(Symalist), al_put(Tbl, al_car(Ent), al_cdr(Ent)))
    end.

%% Look up an external host runtime symbol address in `ext-tbl`, erroring if unresolved.
xa_be_a64_jit_lookup_ext(Sym, ExtTbl) ->
    Hit = maps:get(Sym, ExtTbl, nil),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> error(("Unknown AArch64 JIT symbol: " ++ al_str(Sym)));
        false -> Hit
    end.

%% Emit a fixed `movz`/`movk` sequence materializing a 48/64-bit absolute host address into `rd`.
xa_be_a64_jit_emit_mov64_onto(Rd, Addr, Acc) ->
    W0 = (Addr band 65535),
    W1 = ((Addr bsr 16) band 65535),
    W2 = ((Addr bsr 32) band 65535),
    W3 = ((Addr bsr 48) band 65535),
    A1 = begin
        _Th1 = Acc,
        _Th2 = al_cons([movz, Rd, W0, 0], _Th1),
        _Th3 = al_cons([movk, Rd, W1, 1], _Th2),
        al_cons([movk, Rd, W2, 2], _Th3)
    end,
    case (W3 =:= 0) of
        true -> A1;
        false -> al_cons([movk, Rd, W3, 3], A1)
    end.

%% Deduplicate and append a `movz/movk x16, #addr; br x16` trampoline veneer for out-of-range JIT calls/branches.
xa_be_a64_jit_add_veneer(Sym, ExtTbl, NextId, VenMap, VenRev) ->
    Hit = maps:get(Sym, VenMap, nil),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> [Hit, NextId, VenMap, VenRev];
        false ->
            Addr = xa_be_a64_jit_lookup_ext(Sym, ExtTbl),
            Vlbl = (".Ljit_ven_" ++ al_str(NextId)),
            Vforms = xa_be_a64_jit_emit_mov64_onto(16, Addr, [[lbl, Vlbl]]),
            Vforms2 = al_cons([br, 16], Vforms),
            [Vlbl, al_wrap((NextId + 1)), al_put(VenMap, Sym, Vlbl), xa_append_fast(Vforms2, VenRev)]
    end.

%% Rewrite external branches in JIT code to target local veneers and external `adr-lbl` to absolute 64-bit loads.
xa_be_a64_jit_rewrite_code(Forms, LocalLbls, ExtTbl, NextId, VenMap, VenRev, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> xa_append_fast(lists:reverse(Acc), lists:reverse(VenRev));
        false ->
            Ins = al_car(Forms),
            Op = al_car(Ins),
            case (((Op =:= bl) orelse (Op =:= b)) andalso (not maps:is_key(al_nth(1, Ins), LocalLbls))) of
                true -> Vr = xa_be_a64_jit_add_veneer(al_nth(1, Ins), ExtTbl, NextId, VenMap, VenRev),
                xa_be_a64_jit_rewrite_code(
                    al_cdr(Forms),
                    LocalLbls,
                    ExtTbl,
                    al_nth(1, Vr),
                    al_nth(2, Vr),
                    al_nth(3, Vr),
                    al_cons([Op, al_nth(0, Vr)], Acc)
                );
                false -> case (((Op =:= bcond) orelse
                        (Op =:= 'bcond-far') orelse
                        (Op =:= cbz) orelse
                        (Op =:= cbnz) orelse
                        (Op =:= 'cbz-far') orelse
                        (Op =:= 'cbnz-far')) andalso
                    (not maps:is_key(al_nth(2, Ins), LocalLbls))) of
                    true -> Vr_1 = xa_be_a64_jit_add_veneer(al_nth(2, Ins), ExtTbl, NextId, VenMap, VenRev),
                    xa_be_a64_jit_rewrite_code(
                        al_cdr(Forms),
                        LocalLbls,
                        ExtTbl,
                        al_nth(1, Vr_1),
                        al_nth(2, Vr_1),
                        al_nth(3, Vr_1),
                        al_cons([Op, al_nth(1, Ins), al_nth(0, Vr_1)], Acc)
                    );
                    false -> case (((Op =:= tbz) orelse (Op =:= tbnz) orelse (Op =:= 'tbz-far') orelse (Op =:= 'tbnz-far')) andalso
                        (not maps:is_key(al_nth(3, Ins), LocalLbls))) of
                        true -> Vr_2 = xa_be_a64_jit_add_veneer(al_nth(3, Ins), ExtTbl, NextId, VenMap, VenRev),
                        xa_be_a64_jit_rewrite_code(
                            al_cdr(Forms),
                            LocalLbls,
                            ExtTbl,
                            al_nth(1, Vr_2),
                            al_nth(2, Vr_2),
                            al_nth(3, Vr_2),
                            al_cons([Op, al_nth(1, Ins), al_nth(2, Ins), al_nth(0, Vr_2)], Acc)
                        );
                        false -> case ((Op =:= 'adr-lbl') andalso (not maps:is_key(al_nth(2, Ins), LocalLbls))) of
                            true -> Addr = xa_be_a64_jit_lookup_ext(al_nth(2, Ins), ExtTbl),
                            Acc1 = xa_be_a64_jit_emit_mov64_onto(al_nth(1, Ins), Addr, Acc),
                            xa_be_a64_jit_rewrite_code(al_cdr(Forms), LocalLbls, ExtTbl, NextId, VenMap, VenRev, Acc1);
                            false -> case ((Op =:= 'adr-lbl-add') andalso (not maps:is_key(al_nth(2, Ins), LocalLbls))) of
                                true -> Addr_1 = (xa_be_a64_jit_lookup_ext(al_nth(2, Ins), ExtTbl) + al_nth(3, Ins)),
                                Acc1_1 = xa_be_a64_jit_emit_mov64_onto(al_nth(1, Ins), Addr_1, Acc),
                                xa_be_a64_jit_rewrite_code(al_cdr(Forms), LocalLbls, ExtTbl, NextId, VenMap, VenRev, Acc1_1);
                                false -> case ((Op =:= 'adr-ldr-x') andalso (not maps:is_key(al_nth(2, Ins), LocalLbls))) of
                                    true -> Rt = al_nth(1, Ins),
                                    Addr_2 = xa_be_a64_jit_lookup_ext(al_nth(2, Ins), ExtTbl),
                                    Acc1_2 = al_cons(['ldr-x', Rt, Rt, 0], xa_be_a64_jit_emit_mov64_onto(Rt, Addr_2, Acc)),
                                    xa_be_a64_jit_rewrite_code(al_cdr(Forms), LocalLbls, ExtTbl, NextId, VenMap, VenRev, Acc1_2);
                                    false -> case ((Op =:= 'adr-str-x') andalso (not maps:is_key(al_nth(3, Ins), LocalLbls))) of
                                        true -> Rt_1 = al_nth(1, Ins),
                                        Rd = al_nth(2, Ins),
                                        Addr_3 = xa_be_a64_jit_lookup_ext(al_nth(3, Ins), ExtTbl),
                                        Acc1_3 = al_cons(['str-x', Rt_1, Rd, 0], xa_be_a64_jit_emit_mov64_onto(Rd, Addr_3, Acc)),
                                        xa_be_a64_jit_rewrite_code(al_cdr(Forms), LocalLbls, ExtTbl, NextId, VenMap, VenRev, Acc1_3);
                                        false -> xa_be_a64_jit_rewrite_code(
                                            al_cdr(Forms),
                                            LocalLbls,
                                            ExtTbl,
                                            NextId,
                                            VenMap,
                                            VenRev,
                                            al_cons(Ins, Acc)
                                        )
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Resolve external `addr`/`u64-lbl` relocations in JIT data forms to absolute `u64` host addresses.
xa_be_a64_jit_rewrite_data(Forms, LocalLbls, ExtTbl, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Form = al_car(Forms),
            Op = al_car(Form),
            case (((Op =:= addr) orelse (Op =:= 'u64-lbl')) andalso
                (not maps:is_key(al_nth(1, Form), LocalLbls))) of
                true ->
                    Addr = xa_be_a64_jit_lookup_ext(al_nth(1, Form), ExtTbl),
                    Addend = case (xa_list_len(Form) >= 3) of
                        true -> al_nth(2, Form);
                        false -> 0
                    end,
                    xa_be_a64_jit_rewrite_data(al_cdr(Forms), LocalLbls, ExtTbl, al_cons([u64, (Addr + Addend)], Acc));
                false -> xa_be_a64_jit_rewrite_data(al_cdr(Forms), LocalLbls, ExtTbl, al_cons(Form, Acc))
            end
    end.

%% Assemble and relocate AArch64 code and data into an in-process W^X JIT image at `jitvbase`
%% (64KiB-aligned RX code + RW data, returning entry/export/global addresses and packed bytes).
xa_be_a64_emit_jit(CodeForms, DataForms, ExtTbl, Jitvbase) ->
    LocalLbls = xa_be_a64_collect_lbls_into(DataForms, xa_be_a64_collect_lbls_into(CodeForms, #{})),
    CodeForms2 = xa_be_a64_jit_rewrite_code(CodeForms, LocalLbls, ExtTbl, 0, #{}, nil, nil),
    DataForms2 = xa_be_a64_jit_rewrite_data(DataForms, LocalLbls, ExtTbl, nil),
    Cinfo = xa_be_a64_layout_code_fixpoint(CodeForms2, 0, Jitvbase),
    Codeend = al_nth(0, Cinfo),
    Tbl1 = al_nth(1, Cinfo),
    Wcode = al_nth(2, Cinfo),
    Dataoff = xa_be_a64_align_up(Codeend, 65536),
    Datavaddr = (Jitvbase + Dataoff),
    Dlay = xa_be_a64_layout_loop(DataForms2, 0, Datavaddr, nil, Tbl1),
    Datasz = al_car(Dlay),
    Tbl2 = al_cdr(Dlay),
    Initaddr = xa_be_a64_lookup_lbl("xa_init_program", Tbl2, true),
    Expaddr = xa_be_a64_lookup_lbl("xa_exports_table", Tbl2, nil),
    Gsaddr = xa_be_a64_lookup_lbl("xa_user_globals_start", Tbl2, nil),
    Geaddr = xa_be_a64_lookup_lbl("xa_user_globals_end", Tbl2, nil),
    R1 = xa_be_a64_encode_loop(Wcode, 0, Jitvbase, Tbl2, nil),
    Padlen = (Dataoff - Codeend),
    R2 = xa_push_zeros_raw(Padlen, R1),
    R3 = xa_be_a64_encode_loop_ex(DataForms2, 0, Datavaddr, Tbl2, nil, R2),
    Chunks = lists:reverse(R3),
    Totbytes = (Dataoff + Datasz),
    [Totbytes, Dataoff, Initaddr, Expaddr, Gsaddr, Geaddr, Chunks].

%% `(qid . cm)` for the quote of data label `lbl`: one shared quote per `vec` or finite `f64` label so out-of-line
%% and every inlined `h.const` load the same `eq`-identical object; `pair`/`map` data get one per reference.
xa_be_a64_data_quote(Kind, Lbl, Payload, Cm) ->
    case ((Kind =:= "vec") orelse
        ((Kind =:= "f64") andalso
            is_float(Payload) andalso
            al_null(xa_be_a64_float_special_bits(al_str(Payload))))) of
        true ->
            Hit = xa_cmod_quote_lbl_get(Lbl, Payload, Cm),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_cmod_add_quote_lbl(Lbl, Payload, xa_be_a64_norm_qval(Payload), Cm);
                false -> al_cons(Hit, Cm)
            end;
        false -> xa_cmod_add_quote(xa_be_a64_norm_qval(Payload), Cm)
    end.

%% Lower a prepared `cmod` through AIR to AArch64 IR and emit a relocated in-process W^X JIT image.
xa_be_a64_compile_jit_from_cmod(Cmod0, Symalist, Jitvbase) ->
    TopFn = xa_air_pick_top_fn(xa_cmod_xcmfuns(Cmod0), 0),
    FnLblMap0 = xa_air_build_fn_lbl_map(Cmod0, TopFn),
    Lr = xa_air_l_lower_mod_cmod_opts(Cmod0, TopFn, ["jit", true, nil]),
    Hmod = case al_truthy(xa_air_err_p(Lr)) of
        true -> error(al_cdr(Lr));
        false -> al_cdr(Lr)
    end,
    ModData = xa_air_mod_data(Hmod),
    DataMap = xa_be_a64_build_data_map_loop(ModData, #{}),
    Sb = xa_cmod_sandbox_p(Cmod0),
    Lmod = case al_truthy(Sb) of
        true -> xa_air_opt_verify_hmod(true, Hmod);
        false -> xa_air_opt_compile_hmod(nil, Hmod)
    end,
    Lfuncs = xa_air_mod_funcs(Lmod),
    FnLblMap = xa_air_reg_lifted_lams_loop(Lfuncs, FnLblMap0, 0),
    LamDacc = xa_air_emit_lam_clos_loop(Lfuncs, FnLblMap, TopFn, xa_cmod_xcmfuns(Cmod0), xa_cmod_xcmdata(Cmod0)),
    Cmod0b = xa_be_a64_cmod_set_data(Cmod0, LamDacc),
    FSp = xa_air_split_top_fn(Lfuncs, TopFn, xa_cmod_xcmfuns(Cmod0b), nil, nil),
    URes = case al_truthy(Sb) of
        true -> xa_be_a64_compile_mod_loop_opts(al_car(FSp), FnLblMap, DataMap, Cmod0b, nil, true, nil);
        false -> xa_be_a64_compile_mod_par(al_car(FSp), FnLblMap, DataMap, Cmod0b, nil, nil)
    end,
    UPl = case al_truthy(xa_air_err_p(URes)) of
        true -> error(al_cdr(URes));
        false -> al_cdr(URes)
    end,
    UIrs = al_nth(0, UPl),
    Cmod0c1 = xa_be_a64_cmod_reset_code(al_nth(1, UPl)),
    TRes = case al_null(al_cdr(FSp)) of
        true -> xa_air_ok([nil, Cmod0c1]);
        false -> case al_truthy(Sb) of
            true -> xa_be_a64_compile_mod_loop_opts(al_cdr(FSp), FnLblMap, DataMap, Cmod0c1, nil, true, nil);
            false -> xa_be_a64_compile_mod_par(al_cdr(FSp), FnLblMap, DataMap, Cmod0c1, nil, nil)
        end
    end,
    TPl = case al_truthy(xa_air_err_p(TRes)) of
        true -> error(al_cdr(TRes));
        false -> al_cdr(TRes)
    end,
    TopIrs = al_nth(0, TPl),
    Cmod0c = xa_be_a64_cmod_reset_code(al_nth(1, TPl)),
    Ipr = xa_be_a64_init_program_ir_as("xa_init_program", nil, Cmod0c, TopFn, FnLblMap),
    Modf = al_car(Ipr),
    InitIr = al_cdr(Ipr),
    CodeForms = lists:reverse(xa_be_a64_flatten_irs(TopIrs, xa_rev_prepend(InitIr, xa_be_a64_flatten_irs(UIrs, nil)))),
    Udata = xa_be_a64_x86data_to_a64_loop(xa_build_user_data(Modf), nil),
    ExtTbl = xa_be_a64_jit_ext_tbl(Symalist, #{}),
    xa_be_a64_emit_jit(CodeForms, Udata, ExtTbl, Jitvbase).

%% Compile raw Alien AST forms (with macro/std expansion and type inference) into an in-process AArch64 JIT image.
%% The scan takes the already expanded forms as is, like the x86-64 JIT (no second macro expansion).
% !caps: (!jit !io !try)
xa_be_a64_compile_jit(Forms, Symalist, Jitvbase) ->
    Upm = xa_expand_user_macros_pm(Forms, nil, nil),
    Uforms = al_car(Upm),
    Mforms = xa_mod_localize_gen_privs(
        xa_prep_forms_with(
            Uforms,
            case xa_forms_use_std_p([Uforms]) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_rest_apply_plp_p(Uforms)
            end
        ),
        al_cdr(Upm)
    ),
    NoTc = xa_cli_no_typecheck_p(),
    StrictTc = xa_cli_strict_types_p(),
    Mod0a = xa_cmod_new(),
    Mod0 = case (al_truthy(NoTc) orelse al_truthy(StrictTc)) of
        true -> xa_cmod_set_o2(Mod0a, [nil, nil, nil, xa_cflags_with_tc(nil, NoTc, StrictTc)]);
        false -> Mod0a
    end,
    Mod1r = xa_scan_top_loop_pre(Mforms, Mod0),
    _Ffi = xa_ffi_validate_mod(Mod1r),
    Mod1 = xa_rstl_lower_cmod(Mod1r),
    Mod1s = xa_shake_mod(xa_check_unique_mod(xa_check_fn_caps_mod(xa_check_jit_export_uniq(Mod1), nil)), nil),
    Mod1f = xa_infer_fixparams(Mod1s),
    Mod1ty = xa_infer_types_mod(Mod1f),
    xa_be_a64_compile_jit_from_cmod(Mod1ty, Symalist, Jitvbase).

%% Validate AST depth/purity/capabilities and compile untrusted forms into a fuel-checked AArch64 sandbox JIT image.
%% Macros expand once, under the node budget, and the scan takes that output as is (as on x86-64); the defmacro
%% expander's scratch unit compiles only the functions its walker and user macros reach (`xa-umac-scratch-shake`) and
%% calls shadowed builtins from its generated code by their `__xa_b_` aliases (`xa-umac-shield-forms`).
% !caps: !io
xa_be_a64_compile_jit_sandbox(Forms0, Symalist, Jitvbase, Caps) ->
    Forms = xa_norm_vec_lits(Forms0),
    Mscratch = xa_macro_scratch_caps_p(Caps),
    _Dchk = case al_truthy(Mscratch) of
        true -> true;
        false -> xa_sbx_check_depth(Forms)
    end,
    _Chk = xa_check_no_internal_ops(Forms),
    _Pchk = xa_check_pure_syntax(Forms),
    _Sbok = case al_truthy(Mscratch) of
        true -> true;
        false -> xa_sb_validate_ast(Forms)
    end,
    _Nchk = xa_mod_chk_nested_modimp(Forms),
    Mforms = case al_truthy(xa_mod_has_forms_p(Forms)) of
        true -> xa_expand_modules(Forms);
        false -> Forms
    end,
    _Nomac = case al_truthy(xa_umac_has_defmacro_p(Mforms)) of
        true -> error("defmacro is not supported inside xa-jit-sandbox; pre-expand macros first");
        false -> true
    end,
    Expanded = xa_expand_macros_lim(
        Mforms,
        case al_truthy(Mscratch) of
            true -> 0;
            false -> 20000
        end
    ),
    _Dchk2 = case al_truthy(Mscratch) of
        true -> true;
        false -> xa_sbx_check_depth(Expanded)
    end,
    _Nstd = xa_sb_check_no_std_redef(Expanded),
    Snames = xa_prep_shadow_names(Expanded, nil),
    Uforms = case (al_truthy(Mscratch) andalso (not (Snames =:= nil orelse Snames =:= []))) of
        true -> xa_umac_shield_forms(Expanded, Snames);
        false -> Expanded
    end,
    Stdforms = xa_prep_std_forms_sn(Snames),
    Pforms = xa_append_fast(Stdforms, Uforms),
    Cspec = xa_sandbox_caps_spec(Caps),
    Cf = xa_cflags_with_tc(
        [nil, Cspec, true],
        xa_cli_no_typecheck_direct_p(),
        xa_cli_strict_types_direct_p()
    ),
    Mod0a = xa_cmod_new(),
    Mod0 = xa_cmod_with_v(
        Mod0a,
        al_put(al_put(al_cdr(al_cdr(al_cdr(Mod0a))), 20, true), 21, [nil, nil, nil, Cf])
    ),
    Mod1 = xa_rstl_lower_cmod(xa_scan_top_loop_pre(Pforms, Mod0)),
    Mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(xa_check_jit_export_uniq(Mod1), true)),
    Mod1s = case al_truthy(Mscratch) of
        true -> xa_umac_scratch_shake(Mod1u, Uforms, Stdforms);
        false -> xa_shake_mod(Mod1u, nil)
    end,
    Mod1c = xa_check_caps_mod(xa_check_fn_caps_mod(Mod1s, true)),
    Mod1f = xa_infer_fixparams(Mod1c),
    Mod1ty = xa_infer_types_mod(Mod1f),
    xa_be_a64_compile_jit_from_cmod(Mod1ty, Symalist, Jitvbase).

%% Pre-widen conditional branches targeting external symbols to `*-far` and expand fused `adr-*` ops
%% so XAO1 only emits standard 26-bit branch and `TEXT_REL_A64_ADR21` relocations.
xa_be_a64_xao_widen_ext_bcond(Forms, LocalLbls, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Forms),
            Op = al_car(Ins),
            case (Op =:= 'adr-lbl-add') of
                true -> xa_be_a64_xao_widen_ext_bcond(
                    al_cdr(Forms),
                    LocalLbls,
                    [['add-i', al_nth(1, Ins), al_nth(1, Ins), al_nth(3, Ins)] | al_cons(['adr-lbl', al_nth(1, Ins), al_nth(2, Ins)], Acc)]
                );
                false -> case (Op =:= 'adr-ldr-x') of
                    true -> xa_be_a64_xao_widen_ext_bcond(
                        al_cdr(Forms),
                        LocalLbls,
                        [['ldr-x', al_nth(1, Ins), al_nth(1, Ins), 0] | al_cons(['adr-lbl', al_nth(1, Ins), al_nth(2, Ins)], Acc)]
                    );
                    false -> case (Op =:= 'adr-str-x') of
                        true -> xa_be_a64_xao_widen_ext_bcond(
                            al_cdr(Forms),
                            LocalLbls,
                            [['str-x', al_nth(1, Ins), al_nth(2, Ins), 0] | al_cons(['adr-lbl', al_nth(2, Ins), al_nth(3, Ins)], Acc)]
                        );
                        false -> Nins = case (((Op =:= bcond) orelse (Op =:= cbz) orelse (Op =:= cbnz)) andalso
                            (not maps:is_key(al_nth(2, Ins), LocalLbls))) of
                            true -> [
                                case Op of
                                    bcond -> 'bcond-far';
                                    cbz -> 'cbz-far';
                                    _ -> 'cbnz-far'
                                end,
                                al_nth(1, Ins),
                                al_nth(2, Ins)
                            ];
                            false -> case (((Op =:= tbz) orelse (Op =:= tbnz)) andalso (not maps:is_key(al_nth(3, Ins), LocalLbls))) of
                                true -> [
                                    case (Op =:= tbz) of
                                        true -> 'tbz-far';
                                        false -> 'tbnz-far'
                                    end,
                                    al_nth(1, Ins),
                                    al_nth(2, Ins),
                                    al_nth(3, Ins)
                                ];
                                false -> Ins
                            end
                        end,
                        xa_be_a64_xao_widen_ext_bcond(al_cdr(Forms), LocalLbls, al_cons(Nins, Acc))
                    end
                end
            end
    end.

%% Encode `bcond-far` for XAO1 `.text`, emitting a `TEXT_REL_A64_JUMP26` relocation when the target is external.
xa_be_a64_enc_text_xao_bcond_far(Cc, Sym, Pos, Tbl, Chs, Rels) ->
    case maps:is_key(Sym, Tbl) of
        true ->
            Ws = xa_be_a64_bcond_far_words(Cc, Sym, Pos, Tbl),
            [[xa_pk_u32(al_cdr(Ws)) | al_cons(xa_pk_u32(al_car(Ws)), Chs)], Rels];
        false ->
            C = xa_be_a64_cc_code(Cc),
            case (C >= 14) of
                true -> [
                    [xa_pk_u32(3573751839) | al_cons(xa_pk_u32(335544320), Chs)],
                    al_cons(["TEXT_REL_A64_JUMP26", Pos, Sym], Rels)
                ];
                false -> Inv = xa_be_a64_cc_code(xa_be_a64_invert_cc(Cc)),
                W0 = xa_be_a64_u32((1409286144 bor (al_wrap((2 bsl 5)) bor Inv))),
                [
                    [xa_pk_u32(335544320) | al_cons(xa_pk_u32(W0), Chs)],
                    al_cons(["TEXT_REL_A64_JUMP26", (Pos + 4), Sym], Rels)
                ]
            end
    end.

%% Encode `cbz-far`/`cbnz-far` for XAO1 `.text`, emitting a `TEXT_REL_A64_JUMP26` relocation when external.
xa_be_a64_enc_text_xao_cbz_far(IsNz, Rt, Sym, Pos, Tbl, Chs, Rels) ->
    case maps:is_key(Sym, Tbl) of
        true ->
            Ws = xa_be_a64_cbz_far_words(IsNz, Rt, Sym, Pos, Tbl),
            [[xa_pk_u32(al_cdr(Ws)) | al_cons(xa_pk_u32(al_car(Ws)), Chs)], Rels];
        false ->
            InvBase = case al_truthy(IsNz) of
                true -> 3019898880;
                false -> 3036676096
            end,
            R = xa_be_a64_chk_reg31(Rt, "cbz rt"),
            W0 = xa_be_a64_u32((InvBase bor (al_wrap((2 bsl 5)) bor R))),
            [
                [xa_pk_u32(335544320) | al_cons(xa_pk_u32(W0), Chs)],
                al_cons(["TEXT_REL_A64_JUMP26", (Pos + 4), Sym], Rels)
            ]
    end.

%% Encode `tbz-far`/`tbnz-far` for XAO1 `.text`, emitting a `TEXT_REL_A64_JUMP26` relocation when external.
xa_be_a64_enc_text_xao_tbz_far(IsNz, Rt, Bit, Sym, Pos, Tbl, Chs, Rels) ->
    case maps:is_key(Sym, Tbl) of
        true ->
            Ws = xa_be_a64_tbz_far_words(IsNz, Rt, Bit, Sym, Pos, Tbl),
            [[xa_pk_u32(al_cdr(Ws)) | al_cons(xa_pk_u32(al_car(Ws)), Chs)], Rels];
        false ->
            InvBase = case al_truthy(IsNz) of
                true -> 905969664;
                false -> 922746880
            end,
            B = xa_be_a64_chk_u(Bit, 63, "tbz bit"),
            B5 = (B bsr 5),
            B40 = (B band 31),
            R = xa_be_a64_chk_reg31(Rt, "tbz rt"),
            W0 = xa_be_a64_u32((InvBase bor (al_wrap((B5 bsl 31)) bor (al_wrap((B40 bsl 19)) bor (al_wrap((2 bsl 5)) bor R))))),
            [
                [xa_pk_u32(335544320) | al_cons(xa_pk_u32(W0), Chs)],
                al_cons(["TEXT_REL_A64_JUMP26", (Pos + 4), Sym], Rels)
            ]
    end.

%% Encode AArch64 code forms into XAO1 `.text` chunks, collecting string symbol defs and CALL26/JUMP26/ADR21 relocs.
xa_be_a64_enc_text_xao_loop(Forms, Pos, Tbl, Chs, Defs, Rels) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> [Pos, lists:reverse(Chs), lists:reverse(Defs), lists:reverse(Rels)];
        false ->
            Ins = al_car(Forms),
            Op = al_car(Ins),
            Rem = al_cdr(Forms),
            case (Op =:= lbl) of
                true -> Nm = al_nth(1, Ins),
                xa_be_a64_enc_text_xao_loop(
                    Rem,
                    Pos,
                    Tbl,
                    Chs,
                    case is_list(Nm) of
                        true -> al_cons(al_cons(Nm, Pos), Defs);
                        false -> Defs
                    end,
                    Rels
                );
                false -> case ((Op =:= bl) andalso (not maps:is_key(al_nth(1, Ins), Tbl))) of
                    true -> xa_be_a64_enc_text_xao_loop(
                        Rem,
                        (Pos + 4),
                        Tbl,
                        al_cons(xa_pk_u32(2483027968), Chs),
                        Defs,
                        al_cons(["TEXT_REL_A64_CALL26", Pos, al_nth(1, Ins)], Rels)
                    );
                    false -> case ((Op =:= b) andalso (not maps:is_key(al_nth(1, Ins), Tbl))) of
                        true -> xa_be_a64_enc_text_xao_loop(
                            Rem,
                            (Pos + 4),
                            Tbl,
                            al_cons(xa_pk_u32(335544320), Chs),
                            Defs,
                            al_cons(["TEXT_REL_A64_JUMP26", Pos, al_nth(1, Ins)], Rels)
                        );
                        false -> case (Op =:= 'adr-lbl') of
                            true -> Rd = al_nth(1, Ins),
                            W0 = xa_be_a64_u32((2415919104 bor xa_be_a64_chk_reg31(Rd, "adrp rd"))),
                            W1 = xa_be_a64_imm12_word(2432696320, Rd, Rd, 0),
                            xa_be_a64_enc_text_xao_loop(
                                Rem,
                                (Pos + 8),
                                Tbl,
                                [xa_pk_u32(W1) | al_cons(xa_pk_u32(W0), Chs)],
                                Defs,
                                al_cons(["TEXT_REL_A64_ADR21", Pos, al_nth(2, Ins)], Rels)
                            );
                            false -> case (Op =:= 'bcond-far') of
                                true -> R = xa_be_a64_enc_text_xao_bcond_far(al_nth(1, Ins), al_nth(2, Ins), Pos, Tbl, Chs, Rels),
                                xa_be_a64_enc_text_xao_loop(Rem, (Pos + 8), Tbl, al_nth(0, R), Defs, al_nth(1, R));
                                false -> case ((Op =:= 'cbz-far') orelse (Op =:= 'cbnz-far')) of
                                    true -> R_1 = xa_be_a64_enc_text_xao_cbz_far(
                                        (Op =:= 'cbnz-far'),
                                        al_nth(1, Ins),
                                        al_nth(2, Ins),
                                        Pos,
                                        Tbl,
                                        Chs,
                                        Rels
                                    ),
                                    xa_be_a64_enc_text_xao_loop(Rem, (Pos + 8), Tbl, al_nth(0, R_1), Defs, al_nth(1, R_1));
                                    false -> case ((Op =:= 'tbz-far') orelse (Op =:= 'tbnz-far')) of
                                        true -> R_2 = xa_be_a64_enc_text_xao_tbz_far(
                                            (Op =:= 'tbnz-far'),
                                            al_nth(1, Ins),
                                            al_nth(2, Ins),
                                            al_nth(3, Ins),
                                            Pos,
                                            Tbl,
                                            Chs,
                                            Rels
                                        ),
                                        xa_be_a64_enc_text_xao_loop(Rem, (Pos + 8), Tbl, al_nth(0, R_2), Defs, al_nth(1, R_2));
                                        false -> case (((Op =:= bcond) orelse (Op =:= cbz) orelse (Op =:= cbnz)) andalso
                                            (not maps:is_key(al_nth(2, Ins), Tbl))) of
                                            true -> error(("AArch64 XAO1 conditional branch to external symbol: " ++ al_str(al_nth(2, Ins))));
                                            false -> case (((Op =:= tbz) orelse (Op =:= tbnz)) andalso (not maps:is_key(al_nth(3, Ins), Tbl))) of
                                                true -> error(("AArch64 XAO1 tbz/tbnz branch to external symbol: " ++ al_str(al_nth(3, Ins))));
                                                false -> W = xa_be_a64_inst_word(Ins, Pos, Tbl),
                                                xa_be_a64_enc_text_xao_loop(Rem, (Pos + 4), Tbl, al_cons(xa_pk_u32(W), Chs), Defs, Rels)
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Lay out and encode an AArch64 code stream into raw XAO1 `.text` chunks, symbol defs, and relocations.
xa_be_a64_enc_text_xao_chs(CodeForms) ->
    LocalLbls = xa_be_a64_collect_lbls_into(CodeForms, #{}),
    Forms0 = xa_be_a64_xao_widen_ext_bcond(CodeForms, LocalLbls, nil),
    Cinfo = xa_be_a64_layout_code_fixpoint(Forms0, 0, 0),
    Tbl = al_nth(1, Cinfo),
    Wcode = al_nth(2, Cinfo),
    xa_be_a64_enc_text_xao_loop(Wcode, 0, Tbl, nil, nil, nil).

%% Encode AArch64 code forms into a hex-string XAO1 `.text` payload for text-based object files.
xa_be_a64_enc_text_xao(CodeForms) ->
    R = xa_be_a64_enc_text_xao_chs(CodeForms),
    [al_nth(0, R), xa_chunks_to_hex_loop(al_nth(1, R), nil), al_nth(2, R), al_nth(3, R)].

%% Encode AArch64 code forms into a binary-bytes XAO1 `.text` payload.
xa_be_a64_enc_text_xao_bin(CodeForms) ->
    R = xa_be_a64_enc_text_xao_chs(CodeForms),
    [al_nth(0, R), xa_chunks_to_bytes(al_nth(1, R)), al_nth(2, R), al_nth(3, R)].

%% Encode AArch64 data forms into XAO1 `.data` chunks, emitting 64-bit `CDATA_REL64` relocations for symbol addresses.
xa_be_a64_enc_data_xao_loop(Forms, Pos, Chs, Defs, Rel64s) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> [Pos, lists:reverse(Chs), lists:reverse(Defs), lists:reverse(Rel64s)];
        false ->
            Form = al_car(Forms),
            Op = al_car(Form),
            Rem = al_cdr(Forms),
            case Op of
                lbl -> Nm = al_nth(1, Form),
                xa_be_a64_enc_data_xao_loop(
                    Rem,
                    Pos,
                    Chs,
                    case is_list(Nm) of
                        true -> al_cons(al_cons(Nm, Pos), Defs);
                        false -> Defs
                    end,
                    Rel64s
                );
                AlCase_1 when AlCase_1 =:= align8; AlCase_1 =:= align16; AlCase_1 =:= align32 -> Pad = xa_be_a64_align_pad(
                    Pos,
                    case (Op =:= align32) of
                        true -> 32;
                        false -> case (Op =:= align16) of
                            true -> 16;
                            false -> 8
                        end
                    end
                ),
                xa_be_a64_enc_data_xao_loop(Rem, (Pos + Pad), xa_push_zeros_raw(Pad, Chs), Defs, Rel64s);
                zeros -> Cnt = al_nth(1, Form),
                case (Cnt > 0) of
                    true -> xa_be_a64_enc_data_xao_loop(Rem, (Pos + Cnt), xa_push_zeros_raw(Cnt, Chs), Defs, Rel64s);
                    false -> xa_be_a64_enc_data_xao_loop(Rem, Pos, Chs, Defs, Rel64s)
                end;
                bytes -> S = al_nth(1, Form),
                xa_be_a64_enc_data_xao_loop(Rem, (Pos + al_len(S)), xa_push_ascii_raw(S, Chs), Defs, Rel64s);
                u64 -> xa_be_a64_enc_data_xao_loop(Rem, (Pos + 8), xa_push_u64_raw(al_nth(1, Form), Chs), Defs, Rel64s);
                AlCase_2 when AlCase_2 =:= addr; AlCase_2 =:= 'u64-lbl' -> case ((xa_list_len(Form) >= 3) andalso (not (al_nth(2, Form) =:= 0))) of
                    true -> error(("AArch64 XAO1 CDATA_REL64 does not support non-zero addend for: " ++ al_nth(1, Form)));
                    false ->
                        xa_be_a64_enc_data_xao_loop(
                            Rem,
                            (Pos + 8),
                            xa_push_zeros_raw(8, Chs),
                            Defs,
                            al_cons(al_cons(Pos, al_nth(1, Form)), Rel64s)
                        )
                end;
                _ -> error(("Unsupported AArch64 XAO1 data form: " ++ al_str(Op)))
            end
    end.

%% Encode AArch64 data forms into a hex-string XAO1 `.data` payload.
xa_be_a64_enc_data_xao(DataForms) ->
    R = xa_be_a64_enc_data_xao_loop(DataForms, 0, nil, nil, nil),
    [al_nth(0, R), xa_chunks_to_hex_loop(al_nth(1, R), nil), al_nth(2, R), al_nth(3, R)].

%% Encode AArch64 data forms into a binary-bytes XAO1 `.data` payload.
xa_be_a64_enc_data_xao_bin(DataForms) ->
    R = xa_be_a64_enc_data_xao_loop(DataForms, 0, nil, nil, nil),
    [al_nth(0, R), xa_chunks_to_bytes(al_nth(1, R)), al_nth(2, R), al_nth(3, R)].

%% Save a list of (reg . sp-off) pairs to the stack using `wk` ('x or 'd), pairing adjacent 8B-aligned slots into `stp`.
xa_be_a64_tramp_save_regs(Wk, Pairs, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Acc;
        false -> case (al_pairp(al_cdr(Pairs)) andalso
            ((Wk =:= x) orelse (Wk =:= d)) andalso
            al_truthy(begin
                P0 = al_car(Pairs),
                P1 = al_car(al_cdr(Pairs)),
                O0 = al_cdr(P0),
                O1 = al_cdr(P1),
                ((O1 =:= al_wrap((O0 + 8))) andalso
                    ((O0 band 7) =:= 0) andalso
                    (O0 >= -512) andalso
                    (O0 =< 504))
            end)) of
            true -> P0_1 = al_car(Pairs),
            P1_1 = al_car(al_cdr(Pairs)),
            Op = case (Wk =:= x) of
                true -> 'stp-off';
                false -> 'stp-d-off'
            end,
            xa_be_a64_tramp_save_regs(
                Wk,
                al_cdr(al_cdr(Pairs)),
                al_cons([Op, al_car(P0_1), al_car(P1_1), 31, (al_cdr(P0_1) bsr 3)], Acc)
            );
            false -> P = al_car(Pairs),
            xa_be_a64_tramp_save_regs(
                Wk,
                al_cdr(Pairs),
                xa_be_a64_emit_store_off_onto(Wk, al_car(P), 31, al_cdr(P), 17, Acc)
            )
        end
    end.

%% Restore a list of (reg . sp-off) pairs from the stack using `wk` ('x or 'd), pairing adjacent 8B-aligned slots into `ldp`.
xa_be_a64_tramp_load_regs(Wk, Pairs, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Acc;
        false -> case (al_pairp(al_cdr(Pairs)) andalso
            ((Wk =:= x) orelse (Wk =:= d)) andalso
            al_truthy(begin
                P0 = al_car(Pairs),
                P1 = al_car(al_cdr(Pairs)),
                O0 = al_cdr(P0),
                O1 = al_cdr(P1),
                ((O1 =:= al_wrap((O0 + 8))) andalso
                    ((O0 band 7) =:= 0) andalso
                    (O0 >= -512) andalso
                    (O0 =< 504) andalso
                    (not (al_car(P0) =:= al_car(P1))))
            end)) of
            true -> P0_1 = al_car(Pairs),
            P1_1 = al_car(al_cdr(Pairs)),
            Op = case (Wk =:= x) of
                true -> 'ldp-off';
                false -> 'ldp-d-off'
            end,
            xa_be_a64_tramp_load_regs(
                Wk,
                al_cdr(al_cdr(Pairs)),
                al_cons([Op, al_car(P0_1), al_car(P1_1), 31, (al_cdr(P0_1) bsr 3)], Acc)
            );
            false -> P = al_car(Pairs),
            xa_be_a64_tramp_load_regs(
                Wk,
                al_cdr(Pairs),
                xa_be_a64_emit_load_off_onto(Wk, al_car(P), 31, al_cdr(P), 17, Acc)
            )
        end
    end.

%% Build (reg . off) pairs for a contiguous range of registers starting at `base-off`.
xa_be_a64_tramp_reg_pairs(RStart, REnd, BaseOff, Acc) ->
    case (RStart > REnd) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_a64_tramp_reg_pairs(
                al_wrap((RStart + 1)),
                REnd,
                al_wrap((BaseOff + 8)),
                al_cons(al_cons(RStart, BaseOff), Acc)
            )
    end.

%% Emit save of the 15 reentrant TC slots onto `[sp + base + 288..]`, leaving TC+368 (orig_hl) untouched.
xa_be_a64_tramp_save_tc_loop(Specs, Base, Acc) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> Acc;
        false ->
            Sp = al_car(Specs),
            TcOff = al_nth(0, Sp),
            StOff = al_wrap((Base + al_nth(1, Sp))),
            ResetVal = al_nth(2, Sp),
            A1 = xa_be_a64_emit_load_off_onto(x, 16, 28, TcOff, 17, Acc),
            A2 = xa_be_a64_emit_store_off_onto(x, 16, 31, StOff, 17, A1),
            A3 = case (ResetVal =:= nil orelse ResetVal =:= []) of
                true -> A2;
                false ->
                    A2b = xa_be_a64_emit_imm64_onto(16, ResetVal, A2),
                    xa_be_a64_emit_store_off_onto(x, 16, 28, TcOff, 17, A2b)
            end,
            xa_be_a64_tramp_save_tc_loop(al_cdr(Specs), Base, A3)
    end.

%% Restore the 15 saved reentrant TC slots from `[sp + base + 288..]`.
xa_be_a64_tramp_restore_tc_loop(Specs, Base, Acc) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> Acc;
        false ->
            Sp = al_car(Specs),
            TcOff = al_nth(0, Sp),
            StOff = al_wrap((Base + al_nth(1, Sp))),
            _Th1 = Acc,
            _Th2 = xa_be_a64_emit_load_off_onto(x, 16, 31, StOff, 17, _Th1),
            _Th3 = xa_be_a64_emit_store_off_onto(x, 16, 28, TcOff, 17, _Th2),
            xa_be_a64_tramp_restore_tc_loop(al_cdr(Specs), Base, _Th3)
    end.

%% Return the canonical 15-entry reentrant TC save/restore specification (tc-off frame-rel-off reset-or-nil).
%% catch-top (208) is saved but never zeroed: the trampoline pushes a barrier record above the outer records instead.
xa_be_a64_tramp_tc_specs() ->
    [
        [208, 288, nil],
        [63392, 296, 0],
        [320, 304, 3],
        [504, 312, nil],
        [344, 320, nil],
        [352, 328, nil],
        [360, 336, nil],
        [376, 344, nil],
        [384, 352, nil],
        [392, 360, nil],
        [65496, 368, nil],
        [200, 376, 0],
        [216, 384, nil],
        [224, 392, nil],
        [70064, 400, nil]
    ].

%% Initialize `m` counted GC slots `[x29 - 16 - 8*i]` to tagged nil (7) before any safepoint.
xa_be_a64_tramp_init_gc_slots(I, M, Acc) ->
    case (I >= M) of
        true -> Acc;
        false ->
            Off = al_wrap((-16 - al_wrap((I * 8)))),
            xa_be_a64_tramp_init_gc_slots(
                al_wrap((I + 1)),
                M,
                xa_be_a64_emit_store_off_onto(x, 16, 29, Off, 17, Acc)
            )
    end.

%% Compute stack-relative source offset for one AArch64 classified sub-slot `(cls . slot)`.
% local
xa_be_a64_tramp_sub_src_off(Pair, Base, FrameSz) ->
    case (al_car(Pair) =:= "gpr") of
        true -> al_wrap((Base + al_wrap((160 + al_wrap((al_cdr(Pair) * 8))))));
        false -> al_wrap((FrameSz + al_cdr(Pair)))
    end.

%% Marshal incoming C arguments (0..16 params, registers + stack slots) into Alien `val`s in counted GC slots.
xa_be_a64_tramp_marshal_args_cls(Params, ClsList, Base, FrameSz, Acc) ->
    case ((Params =:= nil orelse Params =:= []) orelse (ClsList =:= nil orelse ClsList =:= [])) of
        true -> Acc;
        false ->
            P = al_car(Params),
            Fty = xa_be_a64_ffi_param_ty(P),
            E = al_car(ClsList),
            Idx = al_nth(0, E),
            Cls = al_nth(1, E),
            Slot = al_nth(2, E),
            SlotOff = al_wrap((-16 - al_wrap((Idx * 8)))),
            SrcOff = case (Cls =:= "cbytes") of
                true -> 0;
                false -> case (Cls =:= "gpr") of
                    true -> al_wrap((Base + al_wrap((160 + al_wrap((Slot * 8))))));
                    false -> case (Cls =:= "fpr") of
                        true -> al_wrap((Base + al_wrap((224 + al_wrap((Slot * 8))))));
                        false -> al_wrap((FrameSz + Slot))
                    end
                end
            end,
            case (Fty =:= "i64") of
                true -> _Th1 = Acc,
                _Th2 = xa_be_a64_emit_load_off_onto(x, 0, 31, SrcOff, 17, _Th1),
                _Th3 = al_cons([bl, "rt_ffi_i64_to_val"], _Th2),
                _Th4 = xa_be_a64_emit_store_off_onto(x, 0, 29, SlotOff, 17, _Th3),
                xa_be_a64_tramp_marshal_args_cls(al_cdr(Params), al_cdr(ClsList), Base, FrameSz, _Th4);
                false -> case ((Fty =:= "u64") orelse (Fty =:= "c-ptr") orelse al_truthy(xa_ffi_c_fn_ty_p(Fty))) of
                    true -> _Th1_1 = Acc,
                    _Th2_1 = xa_be_a64_emit_load_off_onto(x, 0, 31, SrcOff, 17, _Th1_1),
                    _Th3_1 = al_cons([bl, "rt_ffi_u64_to_val"], _Th2_1),
                    _Th4_1 = xa_be_a64_emit_store_off_onto(x, 0, 29, SlotOff, 17, _Th3_1),
                    xa_be_a64_tramp_marshal_args_cls(al_cdr(Params), al_cdr(ClsList), Base, FrameSz, _Th4_1);
                    false -> case (Fty =:= "i32") of
                        true -> _Th1_2 = Acc,
                        _Th2_2 = xa_be_a64_emit_load_off_onto(sw, 0, 31, SrcOff, 17, _Th1_2),
                        _Th3_2 = al_cons([ubfm, 0, 0, 61, 60], _Th2_2),
                        _Th4_2 = xa_be_a64_emit_store_off_onto(x, 0, 29, SlotOff, 17, _Th3_2),
                        xa_be_a64_tramp_marshal_args_cls(al_cdr(Params), al_cdr(ClsList), Base, FrameSz, _Th4_2);
                        false -> case (Fty =:= "u32") of
                            true -> _Th1_3 = Acc,
                            _Th2_3 = xa_be_a64_emit_load_off_onto(w, 0, 31, SrcOff, 17, _Th1_3),
                            _Th3_3 = al_cons([ubfm, 0, 0, 61, 60], _Th2_3),
                            _Th4_3 = xa_be_a64_emit_store_off_onto(x, 0, 29, SlotOff, 17, _Th3_3),
                            xa_be_a64_tramp_marshal_args_cls(al_cdr(Params), al_cdr(ClsList), Base, FrameSz, _Th4_3);
                            false -> case (Fty =:= "bool") of
                                true -> _Th1_4 = Acc,
                                _Th2_4 = xa_be_a64_emit_load_off_onto(b, 0, 31, SrcOff, 17, _Th1_4),
                                _Th3_4 = al_cons(['adr-ldr-x', 16, "rt_val_t"], _Th2_4),
                                _Th4_4 = al_cons([movz, 17, 7, 0], _Th3_4),
                                _Th5 = al_cons(['cmp-i', 0, 0], _Th4_4),
                                _Th6 = al_cons([csel, 0, 16, 17, "ne"], _Th5),
                                _Th7 = xa_be_a64_emit_store_off_onto(x, 0, 29, SlotOff, 17, _Th6),
                                xa_be_a64_tramp_marshal_args_cls(al_cdr(Params), al_cdr(ClsList), Base, FrameSz, _Th7);
                                false -> case (Fty =:= "f64") of
                                    true -> _Th1_5 = Acc,
                                    _Th2_5 = xa_be_a64_emit_load_off_onto(d, 0, 31, SrcOff, 17, _Th1_5),
                                    _Th3_5 = al_cons([bl, "rt_ffi_box_f64"], _Th2_5),
                                    _Th4_5 = xa_be_a64_emit_store_off_onto(x, 0, 29, SlotOff, 17, _Th3_5),
                                    xa_be_a64_tramp_marshal_args_cls(al_cdr(Params), al_cdr(ClsList), Base, FrameSz, _Th4_5);
                                    false -> case (Fty =:= "f32") of
                                        true -> _Th1_6 = Acc,
                                        _Th2_6 = xa_be_a64_emit_load_off_onto(s, 0, 31, SrcOff, 17, _Th1_6),
                                        _Th3_6 = al_cons(['fcvt-ds', 0, 0], _Th2_6),
                                        _Th4_6 = al_cons([bl, "rt_ffi_box_f64"], _Th3_6),
                                        _Th5_1 = xa_be_a64_emit_store_off_onto(x, 0, 29, SlotOff, 17, _Th4_6),
                                        xa_be_a64_tramp_marshal_args_cls(al_cdr(Params), al_cdr(ClsList), Base, FrameSz, _Th5_1);
                                        false -> case (Fty =:= "c-str") of
                                            true -> _Th1_7 = Acc,
                                            _Th2_7 = xa_be_a64_emit_load_off_onto(x, 0, 31, SrcOff, 17, _Th1_7),
                                            _Th3_7 = al_cons([bl, "rt_ffi_cstr_to_val"], _Th2_7),
                                            _Th4_7 = xa_be_a64_emit_store_off_onto(x, 0, 29, SlotOff, 17, _Th3_7),
                                            xa_be_a64_tramp_marshal_args_cls(al_cdr(Params), al_cdr(ClsList), Base, FrameSz, _Th4_7);
                                            false -> case ((Fty =:= "c-bytes") orelse (Fty =:= "c-mut-bytes")) of
                                                true -> POff = xa_be_a64_tramp_sub_src_off(al_nth(2, E), Base, FrameSz),
                                                LOff = xa_be_a64_tramp_sub_src_off(al_nth(3, E), Base, FrameSz),
                                                RtFn = case (Fty =:= "c-mut-bytes") of
                                                    true -> "rt_ffi_cmutbytes_to_val";
                                                    false -> "rt_ffi_cbytes_to_val"
                                                end,
                                                _Th1_8 = Acc,
                                                _Th2_8 = xa_be_a64_emit_load_off_onto(x, 0, 31, POff, 17, _Th1_8),
                                                _Th3_8 = xa_be_a64_emit_load_off_onto(x, 1, 31, LOff, 17, _Th2_8),
                                                _Th4_8 = al_cons([bl, RtFn], _Th3_8),
                                                _Th5_2 = xa_be_a64_emit_store_off_onto(x, 0, 29, SlotOff, 17, _Th4_8),
                                                xa_be_a64_tramp_marshal_args_cls(al_cdr(Params), al_cdr(ClsList), Base, FrameSz, _Th5_2);
                                                false -> error(("xa-be-a64-emit-export-c-tramp: unsupported FFI param type: " ++ al_str(Fty)))
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Reload marshaled Alien `val`s from counted GC slots into `x0..x7` (and `[x28 + 512..]` if >8 args).
xa_be_a64_tramp_load_alien_args(I, M, Acc) ->
    case (I >= M) of
        true ->
            case (M > 8) of
                true ->
                    A1 = xa_be_a64_emit_imm64_onto(16, al_wrap((M - 8)), Acc),
                    xa_be_a64_emit_store_off_onto(x, 16, 28, 200, 17, A1);
                false -> Acc
            end;
        false ->
            SlotOff = al_wrap((-16 - al_wrap((I * 8)))),
            case (I < 8) of
                true ->
                    xa_be_a64_tramp_load_alien_args(
                        al_wrap((I + 1)),
                        M,
                        xa_be_a64_emit_load_off_onto(x, I, 29, SlotOff, 17, Acc)
                    );
                false ->
                    ExOff = al_wrap((512 + al_wrap((al_wrap((I - 8)) * 8)))),
                    _Th1 = Acc,
                    _Th2 = xa_be_a64_emit_load_off_onto(x, 16, 29, SlotOff, 17, _Th1),
                    _Th3 = xa_be_a64_emit_store_off_onto(x, 16, 28, ExOff, 17, _Th2),
                    xa_be_a64_tramp_load_alien_args(al_wrap((I + 1)), M, _Th3)
            end
    end.

%% Marshal an Alien return `val` in `x0` to C ABI (`x0`, `d0`, `s0`, or void) and save across cleanup.
xa_be_a64_tramp_marshal_ret(RetTy, RetOff, Acc) ->
    case (RetTy =:= "void") of
        true -> Acc;
        false -> case (RetTy =:= "i64") of
            true -> xa_be_a64_emit_store_off_onto(x, 0, 31, RetOff, 17, al_cons([bl, "rt_ffi_val_to_i64"], Acc));
            false -> case ((RetTy =:= "u64") orelse (RetTy =:= "c-ptr")) of
                true -> xa_be_a64_emit_store_off_onto(x, 0, 31, RetOff, 17, al_cons([bl, "rt_ffi_val_to_u64"], Acc));
                false -> case (RetTy =:= "i32") of
                    true -> xa_be_a64_emit_store_off_onto(x, 0, 31, RetOff, 17, al_cons([bl, "rt_ffi_val_to_i32"], Acc));
                    false -> case (RetTy =:= "u32") of
                        true -> xa_be_a64_emit_store_off_onto(x, 0, 31, RetOff, 17, al_cons([bl, "rt_ffi_val_to_u32"], Acc));
                        false -> case (RetTy =:= "bool") of
                            true -> _Th1 = Acc,
                            _Th2 = al_cons(['cmp-i', 0, 7], _Th1),
                            _Th3 = al_cons([cset, 0, "ne"], _Th2),
                            xa_be_a64_emit_store_off_onto(x, 0, 31, RetOff, 17, _Th3);
                            false -> case (RetTy =:= "f64") of
                                true -> xa_be_a64_emit_store_off_onto(d, 0, 31, RetOff, 17, al_cons([bl, "rt_ffi_val_to_f64"], Acc));
                                false -> case (RetTy =:= "f32") of
                                    true -> _Th1_1 = Acc,
                                    _Th2_1 = al_cons([bl, "rt_ffi_val_to_f64"], _Th1_1),
                                    _Th3_1 = al_cons(['fcvt-sd', 0, 0], _Th2_1),
                                    xa_be_a64_emit_store_off_onto(s, 0, 31, RetOff, 17, _Th3_1);
                                    false -> error(("xa-be-a64-emit-export-c-tramp: unsupported FFI return type: " ++ al_str(RetTy)))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Emit the C-ABI error return sentinel in `x0` (or `d0` for `f32`/`f64`); `on-err=0` keeps `movz x0, #0` byte-identical.
xa_be_a64_tramp_err_ret(RetTy, OnErr, Acc) ->
    case (RetTy =:= "void") of
        true -> Acc;
        false -> case ((RetTy =:= "f64") orelse (RetTy =:= "f32")) of
            true -> al_cons(['fmov-dx', 0, 31], Acc);
            false -> case ((OnErr =:= nil orelse OnErr =:= []) orelse (OnErr =:= 0)) of
                true -> al_cons([movz, 0, 0, 0], Acc);
                false -> xa_be_a64_emit_imm64_onto(0, OnErr, Acc)
            end
        end
    end.

%% Emit zero/0.0 error sentinel in C ABI return register (`x0` or `d0`).
xa_be_a64_tramp_zero_ret(RetTy, Acc) ->
    xa_be_a64_tramp_err_ret(RetTy, 0, Acc).

%% Standalone TC acquisition onto acc: x0 = rt_sa_main_tc only when sp lies inside the registered main-thread stack
%% [TC[504] - 64 KiB, rt_sa_main_sp_hi), else branch to fail-lbl (never trusts the caller's callee-saved x28).
xa_be_a64_tramp_sa_tc_onto(CSym, FailLbl, Acc) ->
    OkLbl = (".Ltramp_saok_" ++ CSym),
    _Th1 = Acc,
    _Th2 = al_cons(['adr-ldr-x', 0, "rt_sa_main_tc"], _Th1),
    _Th3 = al_cons([cbz, 0, FailLbl], _Th2),
    _Th4 = al_cons(['adr-ldr-x', 17, "rt_sa_main_sp_hi"], _Th3),
    _Th5 = al_cons(['add-i', 16, 31, 0], _Th4),
    _Th6 = al_cons(['cmp-r', 16, 17], _Th5),
    _Th7 = al_cons([bcond, "hs", FailLbl], _Th6),
    _Th8 = al_cons(['ldr-x', 17, 0, 504], _Th7),
    _Th9 = al_cons([movz, 9, 1, 1], _Th8),
    _Th10 = al_cons(['cmp-r', 17, 9], _Th9),
    _Th11 = al_cons([bcond, "lo", OkLbl], _Th10),
    _Th12 = al_cons(['sub-r', 17, 17, 9], _Th11),
    _Th13 = al_cons(['cmp-r', 16, 17], _Th12),
    _Th14 = al_cons([bcond, "lo", FailLbl], _Th13),
    al_cons([lbl, OkLbl], _Th14).

%% Clear the TC's pending error and release-decrement the aggregate only on its 1 -> 0 transition.
%% Uses ARMv8.1-A `ldaddal-x` when `lse-p` is set, else baseline ARMv8.0 exclusives.
xa_be_a64_tramp_clear_err_onto(LibP, LseP, Done, Retry, Acc) ->
    case (not al_truthy(LibP)) of
        true -> xa_be_a64_emit_store_off_onto(x, 31, 28, 70048, 17, Acc);
        false ->
            A0 = begin
                _Th1 = Acc,
                _Th2 = xa_be_a64_emit_load_off_onto(x, 16, 28, 70048, 17, _Th1),
                _Th3 = al_cons([cbz, 16, Done], _Th2),
                _Th4 = xa_be_a64_emit_store_off_onto(x, 31, 28, 70048, 17, _Th3),
                al_cons(['adr-lbl', 17, "rt_lib_err_active"], _Th4)
            end,
            case al_truthy(LseP) of
                true ->
                    _Th1_1 = A0,
                    _Th2_1 = al_cons([movn, 16, 0, 0], _Th1_1),
                    _Th3_1 = al_cons(['ldaddal-x', 16, 31, 17], _Th2_1),
                    al_cons([lbl, Done], _Th3_1);
                false ->
                    _Th1_2 = A0,
                    _Th2_2 = al_cons([lbl, Retry], _Th1_2),
                    _Th3_2 = al_cons(['ldaxr-x', 16, 17], _Th2_2),
                    _Th4_1 = al_cons(['sub-i', 16, 16, 1], _Th3_2),
                    _Th5 = al_cons(['stlxr-x', 9, 16, 17], _Th4_1),
                    _Th6 = al_cons([cbnz, 9, Retry], _Th5),
                    al_cons([lbl, Done], _Th6)
            end
    end.

%% Collect bitmasks `(gmask . fmask)` of incoming GPR (`x0..x7`) and FPR (`d0..d7`) register lanes used by `cls-list`.
% local
xa_be_a64_tramp_lane_masks(ClsList, Gm, Fm) ->
    case (ClsList =:= nil orelse ClsList =:= []) of
        true -> al_cons(Gm, Fm);
        false ->
            E = al_car(ClsList),
            Cls = al_nth(1, E),
            case (Cls =:= "gpr") of
                true -> xa_be_a64_tramp_lane_masks(al_cdr(ClsList), (Gm bor al_wrap((1 bsl (al_nth(2, E) band 63)))), Fm);
                false -> case (Cls =:= "fpr") of
                    true -> xa_be_a64_tramp_lane_masks(al_cdr(ClsList), Gm, (Fm bor al_wrap((1 bsl (al_nth(2, E) band 63)))));
                    false -> case (Cls =:= "cbytes") of
                        true -> P0 = al_nth(2, E),
                        P1 = al_nth(3, E),
                        Gm1 = case (al_car(P0) =:= "gpr") of
                            true -> (Gm bor al_wrap((1 bsl (al_cdr(P0) band 63))));
                            false -> Gm
                        end,
                        Gm2 = case (al_car(P1) =:= "gpr") of
                            true -> (Gm1 bor al_wrap((1 bsl (al_cdr(P1) band 63))));
                            false -> Gm1
                        end,
                        xa_be_a64_tramp_lane_masks(al_cdr(ClsList), Gm2, Fm);
                        false -> xa_be_a64_tramp_lane_masks(al_cdr(ClsList), Gm, Fm)
                    end
                end
            end
    end.

%% Expand register bitmask `mask` (bits 0..7) into ascending `(reg . base-off + reg*8)` staging pairs.
% local
xa_be_a64_tramp_mask_pairs(Mask, R, BaseOff, Acc) ->
    case (R > 7) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_a64_tramp_mask_pairs(
                Mask,
                al_wrap((R + 1)),
                BaseOff,
                case (not ((Mask band al_wrap((1 bsl (R band 63)))) =:= 0)) of
                    true -> al_cons(al_cons(R, al_wrap((BaseOff + al_wrap((R * 8))))), Acc);
                    false -> Acc
                end
            )
    end.

%% Emit AArch64 fast (4-slot, TC[70040]==TC[70072]==TC[70064]==0) vs reentrant (15-slot) TC entry and catch barrier.
% local
xa_be_a64_tramp_entry_onto(CSym, TcSpecs, Base, ReentOff, LibP, TgtDesc, LseP, OutP, Acc) ->
    ReentIn = (".Ltramp_rin_" ++ CSym),
    BodyLbl = (".Ltramp_body_" ++ CSym),
    CatchF = (".Ltramp_catf_" ++ CSym),
    CatchR = (".Ltramp_catr_" ++ CSym),
    CbZero = (".Ltramp_cbz_" ++ CSym),
    CbNj = (".Ltramp_cbn_" ++ CSym),
    CbPush = (".Ltramp_cbp_" ++ CSym),
    AF = begin
        _Th1 = Acc,
        _Th2 = xa_be_a64_emit_load_off_onto(x, 9, 28, 70040, 17, _Th1),
        _Th3 = xa_be_a64_emit_load_off_onto(x, 10, 28, 70072, 17, _Th2),
        _Th4 = al_cons(['orr-r', 9, 9, 10], _Th3),
        _Th5 = xa_be_a64_emit_load_off_onto(x, 10, 28, 70064, 17, _Th4),
        _Th6 = al_cons(['orr-r', 9, 9, 10], _Th5),
        _Th7 = al_cons([cbnz, 9, ReentIn], _Th6),
        _Th8 = xa_be_a64_emit_store_off_onto(x, 31, 31, ReentOff, 17, _Th7),
        _Th9 = al_cons([movz, 16, 1, 0], _Th8),
        _Th10 = xa_be_a64_emit_store_off_onto(x, 16, 28, 70040, 17, _Th9),
        _Th11 = xa_be_a64_emit_load_off_onto(x, 16, 28, 320, 17, _Th10),
        _Th12 = xa_be_a64_emit_store_off_onto(x, 16, 31, al_wrap((Base + 304)), 17, _Th11),
        _Th13 = xa_be_a64_emit_load_off_onto(x, 16, 28, 504, 17, _Th12),
        _Th14 = xa_be_a64_emit_store_off_onto(x, 16, 31, al_wrap((Base + 312)), 17, _Th13),
        _Th15 = xa_be_a64_emit_load_off_onto(x, 16, 28, 65496, 17, _Th14),
        _Th16 = xa_be_a64_emit_store_off_onto(x, 16, 31, al_wrap((Base + 368)), 17, _Th15),
        _Th17 = xa_be_a64_emit_load_off_onto(x, 16, 28, 216, 17, _Th16),
        _Th18 = xa_be_a64_emit_store_off_onto(x, 16, 31, al_wrap((Base + 384)), 17, _Th17),
        _Th19 = xa_be_a64_emit_store_off_onto(x, 29, 28, 344, 17, _Th18),
        _Th20 = al_cons(['add-i', 16, 31, 0], _Th19),
        _Th21 = xa_be_a64_emit_store_off_onto(x, 16, 28, 352, 17, _Th20),
        _Th22 = al_cons(['adr-lbl', 16, CatchF], _Th21),
        _Th23 = xa_be_a64_emit_store_off_onto(x, 16, 28, 360, 17, _Th22),
        _Th24 = al_cons(['add-i12', 10, 28, 2], _Th23),
        _Th25 = al_cons(['add-i', 10, 10, 512], _Th24),
        _Th26 = al_cons(['str-x', 31, 10, 0], _Th25),
        _Th27 = al_cons(['str-x', 29, 10, 8], _Th26),
        _Th28 = al_cons(['add-i', 16, 31, 0], _Th27),
        _Th29 = al_cons(['str-x', 16, 10, 16], _Th28),
        _Th30 = al_cons(['adr-lbl', 16, "rt_bad_ret"], _Th29),
        _Th31 = al_cons(['str-x', 16, 10, 24], _Th30),
        _Th32 = al_cons(['str-x', 10, 28, 208], _Th31),
        _Th33 = al_cons([b, BodyLbl], _Th32),
        _Th34 = al_cons([lbl, ReentIn], _Th33),
        _Th35 = al_cons([movz, 16, 1, 0], _Th34),
        _Th36 = xa_be_a64_emit_store_off_onto(x, 16, 31, ReentOff, 17, _Th35),
        _Th37 = xa_be_a64_tramp_save_tc_opt(TcSpecs, Base, OutP, _Th36),
        _Th38 = xa_be_a64_emit_load_off_onto(x, 16, 28, 70040, 17, _Th37),
        _Th39 = al_cons(['add-i', 16, 16, 1], _Th38),
        xa_be_a64_emit_store_off_onto(x, 16, 28, 70040, 17, _Th39)
    end,
    _Th1_1 = AF,
    _Th2_1 = xa_be_a64_emit_store_off_onto(x, 29, 28, 344, 17, _Th1_1),
    _Th3_1 = al_cons(['add-i', 16, 31, 0], _Th2_1),
    _Th4_1 = xa_be_a64_emit_store_off_onto(x, 16, 28, 352, 17, _Th3_1),
    _Th5_1 = al_cons(['adr-lbl', 16, CatchR], _Th4_1),
    _Th6_1 = xa_be_a64_emit_store_off_onto(x, 16, 28, 360, 17, _Th5_1),
    _Th7_1 = al_cons(['ldr-x', 9, 28, 208], _Th6_1),
    _Th8_1 = al_cons(['cmp-i', 9, 0], _Th7_1),
    _Th9_1 = al_cons([bcond, "eq", CbZero], _Th8_1),
    _Th10_1 = al_cons(['add-i', 10, 9, 32], _Th9_1),
    _Th11_1 = al_cons(['add-i12', 11, 28, 15], _Th10_1),
    _Th12_1 = al_cons(['add-i', 11, 11, 1952], _Th11_1),
    _Th13_1 = al_cons(['cmp-r', 10, 11], _Th12_1),
    _Th14_1 = al_cons([bcond, "ne", CbNj], _Th13_1),
    _Th15_1 = al_cons(['add-i12', 10, 28, 16], _Th14_1),
    _Th16_1 = al_cons(['add-i', 10, 10, 1088], _Th15_1),
    _Th17_1 = al_cons([b, CbPush], _Th16_1),
    _Th18_1 = al_cons([lbl, CbNj], _Th17_1),
    _Th19_1 = al_cons(['add-i12', 11, 28, 17], _Th18_1),
    _Th20_1 = al_cons(['cmp-r', 10, 11], _Th19_1),
    _Th21_1 = al_cons([
    case (al_truthy(LibP) andalso (not al_truthy(xa_obj_leaf_short_catch_p(TgtDesc)))) of
        true -> 'bcond-far';
        false -> bcond
    end,
    "cs",
    "rt_err_catch_depth"
], _Th20_1),
    _Th22_1 = al_cons([b, CbPush], _Th21_1),
    _Th23_1 = al_cons([lbl, CbZero], _Th22_1),
    _Th24_1 = al_cons(['add-i12', 10, 28, 2], _Th23_1),
    _Th25_1 = al_cons(['add-i', 10, 10, 512], _Th24_1),
    _Th26_1 = al_cons([lbl, CbPush], _Th25_1),
    _Th27_1 = al_cons(['str-x', 9, 10, 0], _Th26_1),
    _Th28_1 = al_cons(['str-x', 29, 10, 8], _Th27_1),
    _Th29_1 = al_cons(['add-i', 16, 31, 0], _Th28_1),
    _Th30_1 = al_cons(['str-x', 16, 10, 16], _Th29_1),
    _Th31_1 = al_cons(['adr-lbl', 16, "rt_bad_ret"], _Th30_1),
    _Th32_1 = al_cons(['str-x', 16, 10, 24], _Th31_1),
    _Th33_1 = al_cons(['str-x', 10, 28, 208], _Th32_1),
    _Th34_1 = al_cons([lbl, BodyLbl], _Th33_1),
    xa_be_a64_tramp_clear_err_onto(
        LibP,
        LseP,
        (".Ltramp_clre_" ++ CSym),
        (".Ltramp_retre_" ++ CSym),
        _Th34_1
    ).

%% Emit AArch64 normal-return TC restoration with inline TC[70064] cleanup guards (4-slot fast vs 15-slot reentrant).
% local
xa_be_a64_tramp_exit_onto(CSym, TcSpecs, Base, ReentOff, LibP, LseP, OutP, Acc) ->
    ReentEx = (".Ltramp_rex_" ++ CSym),
    ClnF = (".Ltramp_clnf_" ++ CSym),
    ClnR = (".Ltramp_clnr_" ++ CSym),
    EpiOk = (".Ltramp_epok_" ++ CSym),
    _Th1 = Acc,
    _Th2 = xa_be_a64_emit_load_off_onto(x, 16, 31, ReentOff, 17, _Th1),
    _Th3 = al_cons([cbnz, 16, ReentEx], _Th2),
    _Th4 = xa_be_a64_emit_load_off_onto(x, 16, 28, 70064, 17, _Th3),
    _Th5 = al_cons([cbz, 16, ClnF], _Th4),
    _Th6 = al_cons([movz, 0, 0, 0], _Th5),
    _Th7 = al_cons([bl, "rt_ffi_cleanup_unwind"], _Th6),
    _Th8 = al_cons([lbl, ClnF], _Th7),
    _Th9 = xa_be_a64_emit_store_off_onto(x, 31, 28, 208, 17, _Th8),
    _Th10 = xa_be_a64_emit_store_off_onto(x, 31, 28, 200, 17, _Th9),
    _Th11 = xa_be_a64_emit_store_off_onto(x, 31, 28, 224, 17, _Th10),
    _Th12 = xa_be_a64_emit_load_off_onto(x, 16, 31, al_wrap((Base + 304)), 17, _Th11),
    _Th13 = xa_be_a64_emit_store_off_onto(x, 16, 28, 320, 17, _Th12),
    _Th14 = xa_be_a64_emit_load_off_onto(x, 16, 31, al_wrap((Base + 312)), 17, _Th13),
    _Th15 = xa_be_a64_emit_store_off_onto(x, 16, 28, 504, 17, _Th14),
    _Th16 = xa_be_a64_emit_load_off_onto(x, 16, 31, al_wrap((Base + 368)), 17, _Th15),
    _Th17 = xa_be_a64_emit_store_off_onto(x, 16, 28, 65496, 17, _Th16),
    _Th18 = xa_be_a64_emit_load_off_onto(x, 16, 31, al_wrap((Base + 384)), 17, _Th17),
    _Th19 = xa_be_a64_emit_store_off_onto(x, 16, 28, 216, 17, _Th18),
    _Th20 = xa_be_a64_emit_store_off_onto(x, 31, 28, 70040, 17, _Th19),
    _Th21 = al_cons([b, EpiOk], _Th20),
    _Th22 = al_cons([lbl, ReentEx], _Th21),
    _Th23 = xa_be_a64_emit_load_off_onto(x, 0, 31, al_wrap((Base + 400)), 17, _Th22),
    _Th24 = xa_be_a64_emit_load_off_onto(x, 16, 28, 70064, 17, _Th23),
    _Th25 = al_cons(['cmp-r', 16, 0], _Th24),
    _Th26 = al_cons([bcond, "eq", ClnR], _Th25),
    _Th27 = al_cons([bl, "rt_ffi_cleanup_unwind"], _Th26),
    _Th28 = al_cons([lbl, ClnR], _Th27),
    _Th29 = xa_be_a64_tramp_rest_tc_opt(TcSpecs, Base, OutP, _Th28),
    _Th30 = xa_be_a64_emit_load_off_onto(x, 16, 28, 70040, 17, _Th29),
    _Th31 = al_cons(['sub-i', 16, 16, 1], _Th30),
    _Th32 = xa_be_a64_emit_store_off_onto(x, 16, 28, 70040, 17, _Th31),
    _Th33 = al_cons([lbl, EpiOk], _Th32),
    _Th34 = xa_be_a64_tramp_clear_err_onto(
        LibP,
        LseP,
        (".Ltramp_clrx_" ++ CSym),
        (".Ltramp_retrx_" ++ CSym),
        _Th33
    ),
    _Th35 = xa_be_a64_emit_store_off_onto(x, 27, 28, 70016, 17, _Th34),
    xa_be_a64_emit_store_off_onto(x, 26, 28, 70024, 17, _Th35).

%% Emit AArch64 nogc fast and reentrant catch handlers (never restores staged incoming volatile lanes).
% local
xa_be_a64_tramp_catch_onto(CSym, TcSpecs, Base, RetTy, OnErr, OutP, EpiLbl, Acc) ->
    CatchF = (".Ltramp_catf_" ++ CSym),
    CatchR = (".Ltramp_catr_" ++ CSym),
    _Th1 = Acc,
    _Th2 = al_cons([lbl, CatchF], _Th1),
    _Th3 = al_cons([movz, 19, 7, 0], _Th2),
    _Th4 = al_cons([movz, 20, 7, 0], _Th3),
    _Th5 = al_cons([movz, 21, 7, 0], _Th4),
    _Th6 = al_cons([movz, 22, 7, 0], _Th5),
    _Th7 = xa_be_a64_emit_load_off_onto(x, 29, 28, 344, 17, _Th6),
    _Th8 = xa_be_a64_emit_load_off_onto(x, 16, 28, 352, 17, _Th7),
    _Th9 = al_cons(['add-i', 31, 16, 0], _Th8),
    _Th10 = al_cons([bl, "rt_ffi_set_last_err_val"], _Th9),
    _Th11 = xa_be_a64_emit_load_off_onto(x, 0, 31, al_wrap((Base + 368)), 17, _Th10),
    _Th12 = al_cons([movz, 1, 1, 0], _Th11),
    _Th13 = al_cons([bl, "rt_arena_unwind_to_depth"], _Th12),
    _Th14 = al_cons([movz, 0, 0, 0], _Th13),
    _Th15 = al_cons([bl, "rt_ffi_cleanup_unwind"], _Th14),
    _Th16 = xa_be_a64_emit_store_off_onto(x, 31, 28, 208, 17, _Th15),
    _Th17 = xa_be_a64_emit_store_off_onto(x, 31, 28, 63392, 17, _Th16),
    _Th18 = xa_be_a64_emit_store_off_onto(x, 31, 28, 200, 17, _Th17),
    _Th19 = xa_be_a64_emit_store_off_onto(x, 31, 28, 224, 17, _Th18),
    _Th20 = xa_be_a64_emit_load_off_onto(x, 16, 31, al_wrap((Base + 304)), 17, _Th19),
    _Th21 = xa_be_a64_emit_store_off_onto(x, 16, 28, 320, 17, _Th20),
    _Th22 = xa_be_a64_emit_load_off_onto(x, 16, 31, al_wrap((Base + 312)), 17, _Th21),
    _Th23 = xa_be_a64_emit_store_off_onto(x, 16, 28, 504, 17, _Th22),
    _Th24 = xa_be_a64_emit_load_off_onto(x, 16, 31, al_wrap((Base + 368)), 17, _Th23),
    _Th25 = xa_be_a64_emit_store_off_onto(x, 16, 28, 65496, 17, _Th24),
    _Th26 = xa_be_a64_emit_load_off_onto(x, 16, 31, al_wrap((Base + 384)), 17, _Th25),
    _Th27 = xa_be_a64_emit_store_off_onto(x, 16, 28, 216, 17, _Th26),
    _Th28 = xa_be_a64_emit_store_off_onto(x, 27, 28, 70016, 17, _Th27),
    _Th29 = xa_be_a64_emit_store_off_onto(x, 26, 28, 70024, 17, _Th28),
    _Th30 = xa_be_a64_emit_store_off_onto(x, 31, 28, 70040, 17, _Th29),
    _Th31 = xa_be_a64_tramp_err_ret(RetTy, OnErr, _Th30),
    _Th32 = al_cons([b, EpiLbl], _Th31),
    _Th33 = al_cons([lbl, CatchR], _Th32),
    _Th34 = al_cons([movz, 19, 7, 0], _Th33),
    _Th35 = al_cons([movz, 20, 7, 0], _Th34),
    _Th36 = al_cons([movz, 21, 7, 0], _Th35),
    _Th37 = al_cons([movz, 22, 7, 0], _Th36),
    _Th38 = xa_be_a64_emit_load_off_onto(x, 29, 28, 344, 17, _Th37),
    _Th39 = xa_be_a64_emit_load_off_onto(x, 16, 28, 352, 17, _Th38),
    _Th40 = al_cons(['add-i', 31, 16, 0], _Th39),
    _Th41 = al_cons([bl, "rt_ffi_set_last_err_val"], _Th40),
    _Th42 = xa_be_a64_emit_load_off_onto(x, 0, 31, al_wrap((Base + 368)), 17, _Th41),
    _Th43 = al_cons([movz, 1, 1, 0], _Th42),
    _Th44 = al_cons([bl, "rt_arena_unwind_to_depth"], _Th43),
    _Th45 = xa_be_a64_emit_load_off_onto(x, 0, 31, al_wrap((Base + 400)), 17, _Th44),
    _Th46 = al_cons([bl, "rt_ffi_cleanup_unwind"], _Th45),
    _Th47 = xa_be_a64_tramp_rest_tc_opt(TcSpecs, Base, OutP, _Th46),
    _Th48 = al_cons([movz, 16, 1, 0], _Th47),
    _Th49 = xa_be_a64_emit_store_off_onto(x, 16, 28, 70048, 17, _Th48),
    _Th50 = xa_be_a64_emit_store_off_onto(x, 27, 28, 70016, 17, _Th49),
    _Th51 = xa_be_a64_emit_store_off_onto(x, 26, 28, 70024, 17, _Th50),
    _Th52 = xa_be_a64_emit_load_off_onto(x, 16, 28, 70040, 17, _Th51),
    _Th53 = al_cons(['sub-i', 16, 16, 1], _Th52),
    _Th54 = xa_be_a64_emit_store_off_onto(x, 16, 28, 70040, 17, _Th53),
    _Th55 = xa_be_a64_tramp_err_ret(RetTy, OnErr, _Th54),
    al_cons([b, EpiLbl], _Th55).

%% Emit an AArch64 C-ABI entry trampoline (shared by export-c and static ffi-callback thunks) for 0..16 params,
%% with explicit `lse-p`, `:on-error` sentinel `on-err`, optional outlined TC helpers (`out-p`), classified-lane
%% incoming argument staging, 4-slot fast path (TC[70040]==TC[70072]==TC[70064]==0), and inline TC[70064] guards.
xa_be_a64_emit_c_tramp_core_lse_err_opt(CSym, AlienFn, Params, RetTy, LibP, TgtDesc, LseP, OnErr, OutP) ->
    M = xa_list_len(Params),
    ClsList = xa_be_a64_classify_args(Params, TgtDesc, 0),
    GcBytes = xa_be_a64_align_up(al_wrap((al_wrap((M + 3)) * 8)), 16),
    TrampFpOff = al_wrap((GcBytes - 16)),
    Base = GcBytes,
    FrameSz = al_wrap((Base + 432)),
    RetOff = al_wrap((Base + 408)),
    ReentOff = al_wrap((Base + 416)),
    FailLbl = (".Ltramp_fail_" ++ CSym),
    EpiLbl = (".Ltramp_epi_" ++ CSym),
    CGprs = xa_append_fast(
        [al_cons(29, Base), al_cons(30, al_wrap((Base + 8)))],
        xa_be_a64_tramp_reg_pairs(19, 28, al_wrap((Base + 16)), nil)
    ),
    CFprs = xa_be_a64_tramp_reg_pairs(8, 15, al_wrap((Base + 96)), nil),
    Lmasks = xa_be_a64_tramp_lane_masks(ClsList, 0, 0),
    InGprs = xa_be_a64_tramp_mask_pairs(al_car(Lmasks), 0, al_wrap((Base + 160)), nil),
    InFprs = xa_be_a64_tramp_mask_pairs(al_cdr(Lmasks), 0, al_wrap((Base + 224)), nil),
    TcSpecs = xa_be_a64_tramp_tc_specs(),
    A0 = [[lbl, CSym]],
    A1 = xa_be_a64_emit_add_off_onto(31, 31, al_wrap((0 - FrameSz)), 17, A0),
    A2 = xa_be_a64_tramp_save_regs(x, CGprs, A1),
    A3 = xa_be_a64_tramp_save_regs(d, CFprs, A2),
    A4 = xa_be_a64_tramp_save_regs(x, InGprs, A3),
    A5 = xa_be_a64_tramp_save_regs(d, InFprs, A4),
    A5b = case al_truthy(LibP) of
        true -> al_cons([bl, "rt_lib_attach_tc"], A5);
        false -> xa_be_a64_tramp_sa_tc_onto(CSym, FailLbl, A5)
    end,
    A6 = begin
        _Th1 = A5b,
        _Th2 = al_cons([cbz, 0, FailLbl], _Th1),
        _Th3 = al_cons(['mov-rr', 28, 0], _Th2),
        _Th4 = xa_be_a64_emit_load_off_onto(x, 27, 28, 70016, 17, _Th3),
        xa_be_a64_emit_load_off_onto(x, 26, 28, 70024, 17, _Th4)
    end,
    A8 = begin
        _Th1_1 = A6,
        _Th2_1 = xa_be_a64_emit_add_off_onto(29, 31, TrampFpOff, 17, _Th1_1),
        _Th3_1 = al_cons(['str-x', 31, 29, 0], _Th2_1),
        _Th4_1 = xa_be_a64_emit_imm64_onto(16, M, _Th3_1),
        _Th5 = al_cons(['stur-x', 16, 29, -8], _Th4_1),
        _Th6 = al_cons([movz, 16, 7, 0], _Th5),
        _Th7 = xa_be_a64_tramp_init_gc_slots(0, M, _Th6),
        _Th8 = al_cons([movz, 19, 7, 0], _Th7),
        _Th9 = al_cons([movz, 20, 7, 0], _Th8),
        _Th10 = al_cons([movz, 21, 7, 0], _Th9),
        al_cons([movz, 22, 7, 0], _Th10)
    end,
    A9 = xa_be_a64_tramp_entry_onto(CSym, TcSpecs, Base, ReentOff, LibP, TgtDesc, LseP, OutP, A8),
    A10 = begin
        _Th1_2 = A9,
        _Th2_2 = xa_be_a64_tramp_marshal_args_cls(Params, ClsList, Base, FrameSz, _Th1_2),
        _Th3_2 = xa_be_a64_tramp_load_alien_args(0, M, _Th2_2),
        _Th4_2 = al_cons([bl, AlienFn], _Th3_2),
        xa_be_a64_tramp_marshal_ret(RetTy, RetOff, _Th4_2)
    end,
    A11 = xa_be_a64_tramp_exit_onto(CSym, TcSpecs, Base, ReentOff, LibP, LseP, OutP, A10),
    A12 = case (RetTy =:= "void") of
        true -> A11;
        false -> case (RetTy =:= "f64") of
            true -> xa_be_a64_emit_load_off_onto(d, 0, 31, RetOff, 17, A11);
            false -> case (RetTy =:= "f32") of
                true -> xa_be_a64_emit_load_off_onto(s, 0, 31, RetOff, 17, A11);
                false -> xa_be_a64_emit_load_off_onto(x, 0, 31, RetOff, 17, A11)
            end
        end
    end,
    A13 = al_cons([b, EpiLbl], A12),
    A14 = xa_be_a64_tramp_catch_onto(CSym, TcSpecs, Base, RetTy, OnErr, OutP, EpiLbl, A13),
    A15 = begin
        _Th1_3 = A14,
        _Th2_3 = al_cons([lbl, FailLbl], _Th1_3),
        _Th3_3 = xa_be_a64_tramp_err_ret(RetTy, OnErr, _Th2_3),
        _Th4_3 = al_cons([lbl, EpiLbl], _Th3_3),
        _Th5_1 = xa_be_a64_tramp_load_regs(d, CFprs, _Th4_3),
        _Th6_1 = xa_be_a64_tramp_load_regs(x, CGprs, _Th5_1),
        _Th7_1 = xa_be_a64_emit_add_off_onto(31, 31, FrameSz, 17, _Th6_1),
        al_cons([ret], _Th7_1)
    end,
    lists:reverse(A15).

%% Emit a self-contained AArch64 C-ABI entry trampoline with explicit `lse-p` and `:on-error` sentinel `on-err`.
xa_be_a64_emit_c_tramp_core_lse_err(CSym, AlienFn, Params, RetTy, LibP, TgtDesc, LseP, OnErr) ->
    xa_be_a64_emit_c_tramp_core_lse_err_opt(
        CSym,
        AlienFn,
        Params,
        RetTy,
        LibP,
        TgtDesc,
        LseP,
        OnErr,
        nil
    ).

%% Emit an AArch64 C-ABI entry trampoline with explicit `lse-p` and default zero error sentinel.
xa_be_a64_emit_c_tramp_core_lse(CSym, AlienFn, Params, RetTy, LibP, TgtDesc, LseP) ->
    xa_be_a64_emit_c_tramp_core_lse_err(CSym, AlienFn, Params, RetTy, LibP, TgtDesc, LseP, 0).

%% Qualify AAPCS64 register-only FFI signatures: <= 8 GPR (int/ptr/bool) and <= 8 FPR (`f64`) params,
%% returning `i64`/`int`/`bool`/`void`/`f64`.
xa_be_a64_leaf_sig_ok_2(Params, RetTy, Ng, Nf) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> xa_be_a64_in_list_p(RetTy, ["i64", "int", "bool", "void", "f64"]);
        false ->
            Fty = xa_be_x64_param_fty(al_car(Params)),
            case (Fty =:= "f64") of
                true -> case (Nf < 8) of
                    true ->
                        xa_be_a64_leaf_sig_ok_2(al_cdr(Params), RetTy, Ng, al_wrap((Nf + 1)));
                    false -> nil
                end;
                false -> case (al_truthy(xa_be_x64_leaf_int_fty_p(Fty)) orelse (Fty =:= "bool")) of
                    true -> case (Ng < 8) of
                        true ->
                            xa_be_a64_leaf_sig_ok_2(al_cdr(Params), RetTy, al_wrap((Ng + 1)), Nf);
                        false -> nil
                    end;
                    false -> nil
                end
            end
    end.

%% Qualify AAPCS64 register-only FFI signatures starting from GPR count `n` and 0 FPRs.
xa_be_a64_leaf_sig_ok_p(Params, RetTy, N) ->
    xa_be_a64_leaf_sig_ok_2(Params, RetTy, N, 0).

%% Share the architecture-independent AIR-L proof with x64: strict val/SSA
%% shape, scalar allowlist, unique blocks and a greatest fixpoint for fixnum returns.
xa_be_a64_leaf_air_ok_p(Fn, Params, RetTy) ->
    case al_truthy(xa_be_a64_leaf_sig_ok_p(Params, RetTy, 0)) of
        true ->
            xa_be_x64_leaf_air_ok_p(Fn, Params, RetTy);
        false -> nil
    end.

%% Record which GPR argument registers the C entry will initialize to tagged fixnums (skipping `f64` params).
xa_be_a64_leaf_fix_regs(Params, I, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            Fty = xa_be_x64_param_fty(al_car(Params)),
            case (Fty =:= "f64") of
                true -> xa_be_a64_leaf_fix_regs(al_cdr(Params), I, Acc);
                false -> case al_truthy(xa_be_leaf_tagged_fty_p(Fty)) of
                    true -> xa_be_a64_leaf_fix_regs(al_cdr(Params), al_wrap((I + 1)), al_cons(I, Acc));
                    false -> xa_be_a64_leaf_fix_regs(al_cdr(Params), al_wrap((I + 1)), Acc)
                end
            end
    end.

%% Identify the only removable stack check: the canonical frameless check, at
%% entry. A sized guard, or this sequence anywhere else, remains a proof failure.
xa_be_a64_leaf_stack_tail(Xs) ->
    case ((al_car(Xs) =:= ['ldr-x', 16, 28, 504]) andalso
        (al_nth(1, Xs) =:= ['cmp-sp', 31, 16]) andalso
        (al_nth(2, Xs) =:= [bcond, "ls", "rt_sb_stack_err"])) of
        true -> al_cdr(al_cdr(al_cdr(Xs)));
        false -> Xs
    end.

%% Remove only entry tag-check branches on proven fixnum arguments/copies.
%% Do not carry facts beyond the straight-line prefix. The MIR walk below
%% starts with *no* valid NZCV or scratch values, including any from a removed guard.
xa_be_a64_leaf_strip_head(Xs, Fixr, Acc) ->
    Ins = al_car(Xs),
    Op = al_car(Ins),
    R = al_nth(1, Ins),
    Next = al_nth(1, Xs),
    case ((Op =:= 'tst-bm') andalso
        (Ins =:= ['tst-bm', R, 0, 2]) andalso
        al_truthy(xa_be_a64_in_list_p(R, Fixr)) andalso
        (al_car(Next) =:= bcond) andalso
        (al_nth(1, Next) =:= "ne")) of
        true -> xa_be_a64_leaf_strip_head(al_cdr(al_cdr(Xs)), Fixr, Acc);
        false -> case (Op =:= 'mov-rr') of
            true -> New = xa_be_x64_leaf_drop_reg(R, Fixr, nil),
            xa_be_a64_leaf_strip_head(
                al_cdr(Xs),
                case al_truthy(xa_be_a64_in_list_p(al_nth(2, Ins), Fixr)) of
                    true -> al_cons(R, New);
                    false -> New
                end,
                al_cons(Ins, Acc)
            );
            false -> xa_rev_prepend(Acc, Xs)
        end
    end.

%% Index actual branch targets and reject duplicate label spellings even when
%% their underlying IR atoms differ. The removed function entry is never a target.
xa_be_a64_leaf_labels(Xs, I, Lm, Spellings) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Lm;
        false -> case (al_car(al_car(Xs)) =:= lbl) of
            true -> L = al_nth(1, al_car(Xs)),
            S = al_str(L),
            case ((L =:= nil orelse L =:= []) orelse
                maps:is_key(S, Spellings) orelse
                (not (al_car(Xs) =:= [lbl, L]))) of
                true -> fail;
                false -> xa_be_a64_leaf_labels(al_cdr(Xs), al_wrap((I + 1)), al_put(Lm, L, I), al_put(Spellings, S, true))
            end;
            false -> xa_be_a64_leaf_labels(al_cdr(Xs), al_wrap((I + 1)), Lm, Spellings)
        end
    end.

%% Map A64 condition codes to the NZCV bits they can observe (bits 23..20).
%% Treat unsupported conditions as proof failures, not as flag-preserving ops.
xa_be_a64_leaf_cc_mask(Cc) ->
    case ((Cc =:= "eq") orelse (Cc =:= "ne")) of
        true -> 4194304;
        false -> case al_truthy(xa_be_a64_in_list_p(Cc, ["cs", "hs", "cc", "lo"])) of
            true -> 2097152;
            false -> case ((Cc =:= "mi") orelse (Cc =:= "pl")) of
                true -> 8388608;
                false -> case ((Cc =:= "vs") orelse (Cc =:= "vc")) of
                    true -> 1048576;
                    false -> case ((Cc =:= "hi") orelse (Cc =:= "ls")) of
                        true -> 6291456;
                        false -> case ((Cc =:= "ge") orelse (Cc =:= "lt")) of
                            true -> 9437184;
                            false -> case ((Cc =:= "gt") orelse (Cc =:= "le")) of
                                true -> 13631488;
                                false -> -1
                            end
                        end
                    end
                end
            end
        end
    end.

%% Prove a read uses an initialized x0..x17, or the zero register only in an
%% encoding field that cannot denote SP. A64 position 31 is not uniformly XZR.
xa_be_a64_leaf_read_p(R, Defs, ZrP) ->
    case case al_truthy(ZrP) of true -> (R =:= 31); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (is_number(R) andalso
                (R >= 0) andalso
                (R =< 17) andalso
                (not ((Defs band al_wrap((1 bsl (R band 63)))) =:= 0)))
    end.

%% Check the read operands of a whitelist entry, each identified by MIR position.
xa_be_a64_leaf_reads_p(Ins, Positions, Defs, ZrP) ->
    case (Positions =:= nil orelse Positions =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(xa_be_a64_leaf_read_p(al_nth(al_car(Positions), Ins), Defs, ZrP)) of
                true ->
                    xa_be_a64_leaf_reads_p(Ins, al_cdr(Positions), Defs, ZrP);
                false -> nil
            end
    end.

%% Check one opcode's exact shape and operand positions, and generate its
%% definite writes. Reading flags is checked before, never after, defining them.
xa_be_a64_leaf_transfer(Ins, Defs, Arity, Reads, ZrP, WriteP, CcPos, FlagsDef) ->
    Dst = al_nth(1, Ins),
    Cc = case al_truthy(CcPos) of
        true -> xa_be_a64_leaf_cc_mask(al_nth(CcPos, Ins));
        false -> 0
    end,
    case ((xa_list_len(Ins) =:= Arity) andalso
        ((not al_truthy(WriteP)) orelse (is_number(Dst) andalso (Dst >= 0) andalso (Dst =< 17))) andalso
        (Cc >= 0) andalso
        ((Cc band Defs) =:= Cc) andalso
        al_truthy(xa_be_a64_leaf_reads_p(Ins, Reads, Defs, ZrP))) of
        true ->
            (Defs bor al_wrap((FlagsDef + case al_truthy(WriteP) of
    true -> al_wrap((1 bsl (Dst band 63)));
    false -> 0
end)));
        false -> fail
    end.

%% True when `r` is an AAPCS64 caller-saved volatile FPR (`d0..d7` or `d16..d31`; `d8..d15` are callee-saved).
xa_be_a64_leaf_fpr_ok_p(R) ->
    (is_number(R) andalso (((R >= 0) andalso (R =< 7)) orelse ((R >= 16) andalso (R =< 31)))).

%% Prove an FPR read uses an initialized volatile `d0..d7` or `d16..d31` (tracked in bits 24..55 of `defs`).
xa_be_a64_leaf_fread_p(R, Defs) ->
    case al_truthy(xa_be_a64_leaf_fpr_ok_p(R)) of
        true ->
            (not ((Defs band al_wrap((1 bsl (al_wrap((24 + R)) band 63)))) =:= 0));
        false -> nil
    end.

%% Tail-recursively check FPR read operands at MIR positions `positions`.
xa_be_a64_leaf_freads_p(Ins, Positions, Defs) ->
    case (Positions =:= nil orelse Positions =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_a64_leaf_fread_p(al_nth(al_car(Positions), Ins), Defs)) of
            true -> xa_be_a64_leaf_freads_p(Ins, al_cdr(Positions), Defs);
            false -> nil
        end
    end.

%% Check one scalar FP MIR instruction's shape, GPR/FPR reads, condition code, and definite GPR/FPR/NZCV writes.
xa_be_a64_leaf_ftransfer(Ins, Defs, Arity, Greads, Freads, ZrP, Wkind, CcPos, FlagsDef) ->
    Dst = al_nth(1, Ins),
    Cc = case al_truthy(CcPos) of
        true -> xa_be_a64_leaf_cc_mask(al_nth(CcPos, Ins));
        false -> 0
    end,
    WOk = case (Wkind =:= nil orelse Wkind =:= []) of
        true -> true;
        false -> case (Wkind =:= fpr) of
            true -> xa_be_a64_leaf_fpr_ok_p(Dst);
            false -> (is_number(Dst) andalso (Dst >= 0) andalso (Dst =< 17))
        end
    end,
    WBit = case (Wkind =:= nil orelse Wkind =:= []) of
        true -> 0;
        false -> case (Wkind =:= fpr) of
            true -> al_wrap((1 bsl (al_wrap((24 + Dst)) band 63)));
            false -> al_wrap((1 bsl (Dst band 63)))
        end
    end,
    case ((xa_list_len(Ins) =:= Arity) andalso
        al_truthy(WOk) andalso
        (Cc >= 0) andalso
        ((Cc band Defs) =:= Cc) andalso
        al_truthy(xa_be_a64_leaf_reads_p(Ins, Greads, Defs, ZrP)) andalso
        al_truthy(xa_be_a64_leaf_freads_p(Ins, Freads, Defs))) of
        true -> (Defs bor al_wrap((FlagsDef + WBit)));
        false -> fail
    end.

%% MIR allowlist, with explicit architectural read/write fields. No framing,
%% SP, platform register x18, TC, callee-saved GPR/FPR (`x19..x30`, `d8..d15`),
%% memory (except `rt_val_t`), call, indirect control flow, division, or syscall.
xa_be_a64_leaf_mins(Ins, Defs) ->
    case al_car(Ins) of
        lbl -> Defs;
        AlCase_1 when AlCase_1 =:= nop; AlCase_1 =:= ret -> xa_be_a64_leaf_transfer(Ins, Defs, 1, nil, nil, nil, nil, 0);
        b -> xa_be_a64_leaf_transfer(Ins, Defs, 2, nil, nil, nil, nil, 0);
        AlCase_2 when AlCase_2 =:= bcond; AlCase_2 =:= 'bcond-far' -> xa_be_a64_leaf_transfer(Ins, Defs, 3, nil, nil, nil, 1, 0);
        AlCase_3 when AlCase_3 =:= cbz; AlCase_3 =:= cbnz; AlCase_3 =:= 'cbz-far'; AlCase_3 =:= 'cbnz-far' -> xa_be_a64_leaf_transfer(Ins, Defs, 3, [1], nil, nil, nil, 0);
        AlCase_4 when AlCase_4 =:= tbz; AlCase_4 =:= tbnz; AlCase_4 =:= 'tbz-far'; AlCase_4 =:= 'tbnz-far' -> xa_be_a64_leaf_transfer(Ins, Defs, 4, [1], nil, nil, nil, 0);
        AlCase_5 when AlCase_5 =:= movz; AlCase_5 =:= movn -> xa_be_a64_leaf_transfer(Ins, Defs, 4, nil, nil, true, nil, 0);
        movk -> xa_be_a64_leaf_transfer(Ins, Defs, 4, [1], nil, true, nil, 0);
        AlCase_6 when AlCase_6 =:= 'mov-rr'; AlCase_6 =:= 'neg-r'; AlCase_6 =:= 'mvn-r'; AlCase_6 =:= clz; AlCase_6 =:= rbit; AlCase_6 =:= rev; AlCase_6 =:= rev32 -> xa_be_a64_leaf_transfer(Ins, Defs, 3, [2], nil, true, nil, 0);
        AlCase_7 when AlCase_7 =:= 'add-i'; AlCase_7 =:= 'sub-i'; AlCase_7 =:= 'add-i12'; AlCase_7 =:= 'sub-i12'; AlCase_7 =:= 'ror-i32' -> xa_be_a64_leaf_transfer(Ins, Defs, 4, [2], nil, true, nil, 0);
        AlCase_8 when AlCase_8 =:= ubfm; AlCase_8 =:= sbfm; AlCase_8 =:= 'and-bm'; AlCase_8 =:= 'orr-bm'; AlCase_8 =:= 'eor-bm'; AlCase_8 =:= 'and-bm0'; AlCase_8 =:= 'orr-bm0'; AlCase_8 =:= 'eor-bm0' -> xa_be_a64_leaf_transfer(Ins, Defs, 5, [2], nil, true, nil, 0);
        AlCase_9 when AlCase_9 =:= 'add-r'; AlCase_9 =:= 'sub-r'; AlCase_9 =:= 'and-r'; AlCase_9 =:= 'bic-r'; AlCase_9 =:= 'orr-r'; AlCase_9 =:= 'orn-r'; AlCase_9 =:= 'eor-r'; AlCase_9 =:= mul; AlCase_9 =:= smulh; AlCase_9 =:= umulh; AlCase_9 =:= lslv; AlCase_9 =:= lsrv; AlCase_9 =:= asrv; AlCase_9 =:= rorv; AlCase_9 =:= rorv32 -> xa_be_a64_leaf_transfer(Ins, Defs, 4, [2, 3], true, true, nil, 0);
        AlCase_10 when AlCase_10 =:= madd; AlCase_10 =:= msub -> xa_be_a64_leaf_transfer(Ins, Defs, 5, [2, 3, 4], true, true, nil, 0);
        AlCase_11 when AlCase_11 =:= 'add-r-lsl'; AlCase_11 =:= 'add-r-lsr'; AlCase_11 =:= 'add-r-asr'; AlCase_11 =:= 'sub-r-lsl'; AlCase_11 =:= 'sub-r-lsr'; AlCase_11 =:= 'sub-r-asr'; AlCase_11 =:= 'and-r-lsl'; AlCase_11 =:= 'and-r-lsr'; AlCase_11 =:= 'and-r-asr'; AlCase_11 =:= 'orr-r-lsl'; AlCase_11 =:= 'orr-r-lsr'; AlCase_11 =:= 'orr-r-asr'; AlCase_11 =:= 'eor-r-lsl'; AlCase_11 =:= 'eor-r-lsr'; AlCase_11 =:= 'eor-r-asr' -> xa_be_a64_leaf_transfer(Ins, Defs, 5, [2, 3], true, true, nil, 0);
        AlCase_12 when AlCase_12 =:= 'adds-r'; AlCase_12 =:= 'subs-r' -> xa_be_a64_leaf_transfer(Ins, Defs, 4, [2, 3], true, true, nil, 15728640);
        AlCase_13 when AlCase_13 =:= 'adds-i'; AlCase_13 =:= 'subs-i'; AlCase_13 =:= 'adds-i12'; AlCase_13 =:= 'subs-i12' -> xa_be_a64_leaf_transfer(Ins, Defs, 4, [2], nil, true, nil, 15728640);
        AlCase_14 when AlCase_14 =:= 'cmp-i'; AlCase_14 =:= 'cmn-i'; AlCase_14 =:= 'cmp-i12'; AlCase_14 =:= 'cmn-i12'; AlCase_14 =:= 'tst-bm'; AlCase_14 =:= 'tst-bm0' -> xa_be_a64_leaf_transfer(
            Ins,
            Defs,
            case al_truthy(xa_be_a64_in_list_p(al_car(Ins), ['tst-bm', 'tst-bm0'])) of
                true -> 4;
                false -> 3
            end,
            [1],
            nil,
            nil,
            nil,
            15728640
        );
        AlCase_15 when AlCase_15 =:= 'cmp-r'; AlCase_15 =:= 'cmp-r-asr63'; AlCase_15 =:= 'tst-r' -> xa_be_a64_leaf_transfer(Ins, Defs, 3, [1, 2], true, nil, nil, 15728640);
        AlCase_16 when AlCase_16 =:= 'cmp-r-lsl'; AlCase_16 =:= 'cmp-r-lsr'; AlCase_16 =:= 'cmp-r-asr'; AlCase_16 =:= 'tst-r-lsl'; AlCase_16 =:= 'tst-r-lsr'; AlCase_16 =:= 'tst-r-asr' -> xa_be_a64_leaf_transfer(Ins, Defs, 4, [1, 2], true, nil, nil, 15728640);
        'ccmp-i' -> xa_be_a64_leaf_transfer(Ins, Defs, 5, [1], true, nil, 4, 15728640);
        AlCase_17 when AlCase_17 =:= csel; AlCase_17 =:= csinc; AlCase_17 =:= csinv; AlCase_17 =:= csneg -> xa_be_a64_leaf_transfer(Ins, Defs, 5, [2, 3], true, true, 4, 0);
        cset -> xa_be_a64_leaf_transfer(Ins, Defs, 3, nil, nil, true, 2, 0);
        'adr-ldr-x' -> case (al_nth(2, Ins) =:= "rt_val_t") of
            true -> xa_be_a64_leaf_transfer(Ins, Defs, 3, nil, nil, true, nil, 0);
            false -> fail
        end;
        AlCase_18 when AlCase_18 =:= 'fadd-d'; AlCase_18 =:= 'fsub-d'; AlCase_18 =:= 'fmul-d'; AlCase_18 =:= 'fdiv-d' -> xa_be_a64_leaf_ftransfer(Ins, Defs, 4, nil, [2, 3], nil, fpr, nil, 0);
        AlCase_19 when AlCase_19 =:= 'fsqrt-d'; AlCase_19 =:= 'frintm-d'; AlCase_19 =:= 'frintp-d'; AlCase_19 =:= 'frintz-d'; AlCase_19 =:= 'fmov-dd' -> xa_be_a64_leaf_ftransfer(Ins, Defs, 3, nil, [2], nil, fpr, nil, 0);
        AlCase_20 when AlCase_20 =:= 'fmadd-d'; AlCase_20 =:= 'fmsub-d' -> xa_be_a64_leaf_ftransfer(Ins, Defs, 5, nil, [2, 3, 4], nil, fpr, nil, 0);
        AlCase_21 when AlCase_21 =:= 'fmov-dx'; AlCase_21 =:= 'scvtf-dx' -> xa_be_a64_leaf_ftransfer(Ins, Defs, 3, [2], nil, true, fpr, nil, 0);
        'fmov-xd' -> xa_be_a64_leaf_ftransfer(Ins, Defs, 3, nil, [2], nil, gpr, nil, 0);
        'fcmp-d' -> xa_be_a64_leaf_ftransfer(Ins, Defs, 3, nil, [1, 2], nil, nil, nil, 15728640);
        'fcsel-d' -> xa_be_a64_leaf_ftransfer(Ins, Defs, 5, nil, [2, 3], nil, fpr, 4, 0);
        _ -> fail
    end.

%% Locate the direct branch label; all other instructions fall through or return.
xa_be_a64_leaf_branch_pos(Op) ->
    case Op of
        b -> 1;
        AlCase_1 when AlCase_1 =:= bcond; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= cbz; AlCase_1 =:= cbnz; AlCase_1 =:= 'cbz-far'; AlCase_1 =:= 'cbnz-far' -> 2;
        AlCase_2 when AlCase_2 =:= tbz; AlCase_2 =:= tbnz; AlCase_2 =:= 'tbz-far'; AlCase_2 =:= 'tbnz-far' -> 3;
        _ -> nil
    end.

%% Prove reachable instructions and join their definitely initialized GPRs and
%% individual NZCV bits by intersection. Flags and scratch cannot come from C,
%% a removed check, or only one predecessor. Back edges must satisfy the same
%% proof; a branch outside the clone or a reachable falloff fails closed.
xa_be_a64_leaf_mir_ok_p(Code, Labels, Wl, Seen, RetTy) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Seen;
        false ->
            Pc = al_car(al_car(Wl)),
            Incoming = al_cdr(al_car(Wl)),
            Old = maps:get(Pc, Seen, nil),
            Defs = case (Old =:= nil orelse Old =:= []) of
                true -> Incoming;
                false -> (Old band Incoming)
            end,
            case ((Pc =:= nil orelse Pc =:= []) orelse (Pc >= al_len(Code))) of
                true -> fail;
                false -> case (Defs =:= Old) of
                    true -> xa_be_a64_leaf_mir_ok_p(Code, Labels, al_cdr(Wl), Seen, RetTy);
                    false -> Ins = al_at(Code, Pc),
                    Op = al_car(Ins),
                    Dst = xa_be_a64_leaf_branch_pos(Op),
                    Next = xa_be_a64_leaf_mins(Ins, Defs),
                    Target = case al_truthy(Dst) of
                        true -> maps:get(al_nth(Dst, Ins), Labels, nil);
                        false -> nil
                    end,
                    Seen1 = al_put(Seen, Pc, Defs),
                    case ((Next =:= fail) orelse (al_truthy(Dst) andalso (Target =:= nil orelse Target =:= []))) of
                        true -> fail;
                        false -> case (Op =:= ret) of
                            true -> case al_truthy(case (RetTy =:= "void") of
                                true -> true;
                                false -> case (RetTy =:= "f64") of
                                    true -> xa_be_a64_leaf_fread_p(0, Defs);
                                    false -> xa_be_a64_leaf_read_p(0, Defs, nil)
                                end
                            end) of
                                true -> xa_be_a64_leaf_mir_ok_p(Code, Labels, al_cdr(Wl), Seen1, RetTy);
                                false -> fail
                            end;
                            false -> xa_be_a64_leaf_mir_ok_p(
                                Code,
                                Labels,
                                begin
                                    Fall = case (Op =:= b) of
                                        true -> al_cdr(Wl);
                                        false -> al_cons(al_cons(al_wrap((Pc + 1)), Next), al_cdr(Wl))
                                    end,
                                    case al_truthy(Dst) of
                                        true -> al_cons(al_cons(Target, Next), Fall);
                                        false -> Fall
                                    end
                                end,
                                Seen1,
                                RetTy
                            )
                        end
                    end
                end
            end
    end.

%% Allocate private labels by instruction index, independent of source spelling.
xa_be_a64_leaf_label(Pfx, Pc) ->
    (Pfx ++ al_str(Pc)).

%% Copy only verified instructions. Short local branches are in range by the
%% clone size cap; no linker veneers or encoder scratch operands are needed.
xa_be_a64_leaf_emit(Code, I, Labels, Seen, Pfx, RetTy, Acc) ->
    case (I >= al_len(Code)) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_at(Code, I),
            Op = al_car(Ins),
            Pos = xa_be_a64_leaf_branch_pos(Op),
            L = case al_truthy(Pos) of
                true -> xa_be_a64_leaf_label(Pfx, maps:get(al_nth(Pos, Ins), Labels, nil));
                false -> nil
            end,
            A = case (not maps:is_key(I, Seen)) of
                true -> Acc;
                false -> case (Op =:= lbl) of
                    true -> al_cons([lbl, xa_be_a64_leaf_label(Pfx, I)], Acc);
                    false -> case (Op =:= b) of
                        true -> al_cons([b, L], Acc);
                        false -> case al_truthy(xa_be_a64_in_list_p(Op, [bcond, 'bcond-far', cbz, cbnz, 'cbz-far', 'cbnz-far'])) of
                            true -> al_cons([
    case Op of
        'bcond-far' -> bcond;
        'cbz-far' -> cbz;
        'cbnz-far' -> cbnz;
        _ -> Op
    end,
    al_nth(1, Ins),
    L
], Acc);
                            false -> case (not (Pos =:= nil orelse Pos =:= [])) of
                                true -> al_cons([
    case al_truthy(xa_be_a64_in_list_p(Op, [tbz, 'tbz-far'])) of
        true -> tbz;
        false -> tbnz
    end,
    al_nth(1, Ins),
    al_nth(2, Ins),
    L
], Acc);
                                false -> case (Op =:= ret) of
                                    true -> al_cons(Ins, case ((RetTy =:= "i64") orelse (RetTy =:= "int")) of
    true -> al_cons([sbfm, 0, 0, 3, 63], Acc);
    false -> case (RetTy =:= "bool") of
        true -> [[cset, 0, "ne"] | al_cons(['cmp-i', 0, 7], Acc)];
        false -> Acc
    end
end);
                                    false -> al_cons(Ins, Acc)
                                end
                            end
                        end
                    end
                end
            end,
            xa_be_a64_leaf_emit(Code, al_wrap((I + 1)), Labels, Seen, Pfx, RetTy, A)
    end.

%% Omit only the exact single-value return bookkeeping, which the C ABI cannot
%% observe. Its reads and all other TC stores remain forbidden.
xa_be_a64_leaf_strip_mv(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Xs) =:= ['str-x', 31, 28, 224]) of
            true -> xa_be_a64_leaf_strip_mv(al_cdr(Xs), Acc);
            false -> xa_be_a64_leaf_strip_mv(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Drop zero-byte `-g` DWARF statement/marker labels (`xdbg_*`) before cloning so
%% `-g` and non-`-g` builds produce byte-identical leaf clones (any branch to a
%% stripped label fails closed in `xa-be-a64-leaf-mir-ok-p`).
xa_be_a64_leaf_strip_dbg(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Xs)) andalso
            (al_car(al_car(Xs)) =:= lbl) andalso
            is_list(al_nth(1, al_car(Xs))) andalso
            al_truthy(xa_dw_prefix_p(al_nth(1, al_car(Xs)), "xdbg_"))) of
            true -> xa_be_a64_leaf_strip_dbg(al_cdr(Xs), Acc);
            false -> xa_be_a64_leaf_strip_dbg(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Verify and clone the compiled body with `ngpr` GPR and `nfpr` FPR inputs, or decline cleanly.
xa_be_a64_leaf_clone_fp(Ir, Flbl, CSym, Fixr, Ngpr, Nfpr, RetTy) ->
    Rest = case ((is_list(Ir) andalso Ir =/= []) andalso (al_car(Ir) =:= [lbl, Flbl])) of
        true -> xa_be_a64_leaf_strip_dbg(al_cdr(Ir), nil);
        false -> fail
    end,
    case ((not (Rest =:= fail)) andalso (xa_list_len(Rest) =< 2048)) of
        true ->
            Body = xa_be_a64_leaf_strip_head(xa_be_a64_leaf_strip_mv(xa_be_a64_leaf_stack_tail(Rest), nil), Fixr, nil),
            Labels = xa_be_a64_leaf_labels(Body, 0, #{}, al_put(#{}, al_str(Flbl), true)),
            Code = xa_air_list_to_vec(Body),
            InitDefs = (al_wrap((al_wrap((1 bsl (Ngpr band 63))) - 1)) bor al_wrap((al_wrap((al_wrap((1 bsl (Nfpr band 63))) - 1)) bsl 24))),
            Seen = case (Labels =:= fail) of
                true -> fail;
                false -> xa_be_a64_leaf_mir_ok_p(Code, Labels, [al_cons(0, InitDefs)], #{}, RetTy)
            end,
            case (Seen =:= fail) of
                true -> nil;
                false ->
                    xa_be_a64_leaf_emit(
                        Code,
                        0,
                        Labels,
                        Seen,
                        (".Llf_a64_" ++ al_str(al_len(CSym)) ++ "_" ++ CSym ++ "_"),
                        RetTy,
                        [[lbl, (".Lleaf_a64_" ++ CSym)]]
                    )
            end;
        false -> nil
    end.

%% Verify and clone an integer/bool compiled body (zero FPR inputs) or decline without changing the export.
xa_be_a64_leaf_clone(Ir, Flbl, CSym, Fixr, Nargs, RetTy) ->
    xa_be_a64_leaf_clone_fp(Ir, Flbl, CSym, Fixr, Nargs, 0, RetTy).

%% Reject out-of-range integer/pointer args before touching any incoming C
%% register (`f64` params stay in `d0..d7` without advancing GPR index `i`).
xa_be_a64_leaf_check_args(Ps, I, Slow, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            Fty = xa_be_x64_param_fty(al_car(Ps)),
            case (Fty =:= "f64") of
                true -> xa_be_a64_leaf_check_args(al_cdr(Ps), I, Slow, Acc);
                false ->
                    A = case ((Fty =:= "i64") orelse (Fty =:= "int")) of
                        true -> [[bcond, "ne", Slow] | [['cmp-r', I, 9] | al_cons([sbfm, 9, I, 0, 60], Acc)]];
                        false -> case ((Fty =:= "u64") orelse (Fty =:= "c-ptr") orelse (Fty =:= "leaf-ptr56")) of
                            true -> [[cbnz, 9, Slow] | al_cons([
    ubfm,
    9,
    I,
    case (Fty =:= "leaf-ptr56") of
        true -> 56;
        false -> 60
    end,
    63
], Acc)];
                            false -> Acc
                        end
                    end,
                    xa_be_a64_leaf_check_args(al_cdr(Ps), al_wrap((I + 1)), Slow, A)
            end
    end.

%% Tag the integer/bool scalars after the last possible fallback (`f64` params stay raw in `d0..d7`).
xa_be_a64_leaf_tag_args(Ps, I, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            Fty = xa_be_x64_param_fty(al_car(Ps)),
            case (Fty =:= "f64") of
                true -> xa_be_a64_leaf_tag_args(al_cdr(Ps), I, Acc);
                false ->
                    A = case (Fty =:= "bool") of
                        true -> _Th1 = Acc,
                        _Th2 = al_cons(['adr-ldr-x', 9, "rt_val_t"], _Th1),
                        _Th3 = al_cons([movz, 10, 7, 0], _Th2),
                        _Th4 = al_cons(['tst-bm', I, 0, 7], _Th3),
                        al_cons([csel, I, 9, 10, "ne"], _Th4);
                        false -> case (Fty =:= "i32") of
                            true -> [[ubfm, I, I, 61, 60] | al_cons([sbfm, I, I, 0, 31], Acc)];
                            false -> case (Fty =:= "u32") of
                                true -> al_cons([ubfm, I, I, 61, 31], Acc);
                                false -> case (Fty =:= "leaf-raw64") of
                                    true -> Acc;
                                    false -> case (Fty =:= "leaf-rawbool") of
                                        true -> [[cset, I, "ne"] | al_cons(['tst-bm', I, 0, 7], Acc)];
                                        false -> al_cons([ubfm, I, I, 61, 60], Acc)
                                    end
                                end
                            end
                        end
                    end,
                    xa_be_a64_leaf_tag_args(al_cdr(Ps), al_wrap((I + 1)), A)
            end
    end.

%% Acquire publication of the lifecycle state before observing library globals.
%% All fallback branches precede argument changes; the original C ABI frame and
%% argument registers are untouched. Use direct page relocations to local data.
xa_be_a64_leaf_entry(CSym, Params, Clone, General) ->
    xa_be_a64_leaf_entry_tags(CSym, Params, Clone, General, nil).

%% Tag-aware AArch64 leaf entry: representation tags (nil for the int-only paths) pick each argument's check/packing.
xa_be_a64_leaf_entry_tags(CSym, Params0, Clone, General, Tags) ->
    Params = xa_be_leaf_entry_params(Params0, Tags),
    Slow = xa_be_leaf_slow_lbl(CSym),
    Guards = begin
        _Th1 = [[lbl, CSym]],
        _Th2 = al_cons(['adr-lbl', 9, "rt_lib_init_state"], _Th1),
        _Th3 = al_cons(['ldar-x', 9, 9], _Th2),
        _Th4 = al_cons(['cmp-i', 9, 1], _Th3),
        _Th5 = al_cons([bcond, "ne", Slow], _Th4),
        _Th6 = al_cons(['adr-lbl', 9, "rt_lib_err_active"], _Th5),
        _Th7 = al_cons(['ldar-x', 9, 9], _Th6),
        _Th8 = al_cons([cbnz, 9, Slow], _Th7),
        _Th9 = al_cons(['adr-lbl', 9, "rt_lib_init_errbuf"], _Th8),
        _Th10 = al_cons(['ldar-b', 9, 9], _Th9),
        al_cons([cbnz, 9, Slow], _Th10)
    end,
    Entry = xa_be_a64_leaf_tag_args(Params, 0, xa_be_a64_leaf_check_args(Params, 0, Slow, Guards)),
    xa_rev_prepend(
        Entry,
        al_cons([lbl, xa_be_leaf_fast_lbl(CSym)], xa_append_fast(Clone, al_cons([lbl, Slow], al_cdr(General))))
    ).

%% Leading entry label of compiled AArch64 IR list `ir` (skipping any leading alignment directives before `('lbl l)`).
xa_be_a64_leaf_first_lbl(Ir) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ir)) andalso
            (al_car(al_car(Ir)) =:= lbl) andalso
            is_list(al_nth(1, al_car(Ir)))) of
            true -> al_nth(1, al_car(Ir));
            false -> case (al_pairp(al_car(Ir)) andalso
                al_truthy(xa_be_x64_leaf_in_p(al_car(al_car(Ir)), [align, align8, align16, align32, p2align]))) of
                true -> xa_be_a64_leaf_first_lbl(al_cdr(Ir));
                false -> nil
            end
        end
    end.

%% Pair each AIR function with its emitted AArch64 body, keyed by the backend
%% entry label so the C declaration cannot pick a different implementation.
xa_be_a64_leaf_index(Funcs, Irs, Idx) ->
    case ((Funcs =:= nil orelse Funcs =:= []) orelse (Irs =:= nil orelse Irs =:= [])) of
        true -> Idx;
        false ->
            Ir = al_car(Irs),
            L = xa_be_a64_leaf_first_lbl(Ir),
            xa_be_a64_leaf_index(
                al_cdr(Funcs),
                al_cdr(Irs),
                case is_list(L) of
                    true ->
                        al_put(Idx, L, case maps:is_key(L, Idx) of
                    true -> nil;
                    false -> al_cons(al_car(Funcs), Ir)
                end);
                    false -> Idx
                end
            )
    end.

%% Build the verified AArch64 register-only leaf body clone of export d (target label flbl) from idx as
%% `(clone . tags)` (tags nil for the int-only path), or nil. Unified clones holding a `(trap "leaf_bail")` decline:
%% lowering it needs the explicit internal clone context of the framed Tier-2 codegen (Section 3.5).
xa_be_a64_leaf_clone_try_tags(D, Flbl, Idx) ->
    Hit = case (Idx =:= nil orelse Idx =:= []) of
        true -> nil;
        false -> maps:get(Flbl, Idx, nil)
    end,
    CSym = xa_ffi_exp_c_sym(D),
    Ps = xa_ffi_exp_params(D),
    Rt = al_str(xa_ffi_exp_ret(D)),
    HasF64 = case (Rt =:= "f64") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_be_leaf_has_f64_p(Ps)
    end,
    OkHdr = case (is_list(Hit) andalso Hit =/= []) of
        true ->
            case al_truthy(xa_be_a64_leaf_sig_ok_p(Ps, Rt, 0)) of
                true ->
                    (string:lowercase(al_str(xa_air_fn_name(al_car(Hit)))) =:= string:lowercase(al_str(xa_ffi_exp_alien_fn(D))));
                false -> nil
            end;
        false -> nil
    end,
    case (not al_truthy(OkHdr)) of
        true -> nil;
        false -> case al_truthy(HasF64) of
            true -> U = xa_be_leaf_unbox_air_tags(al_car(Hit), Ps, Rt),
            Cl = case ((U =:= nil orelse U =:= []) orelse al_truthy(xa_be_leaf_fn_has_bail_p(al_car(U)))) of
                true -> nil;
                false -> xa_be_a64_leaf_compile_clone_tags(al_car(U), Flbl, CSym, Ps, al_cdr(U))
            end,
            case (Cl =:= nil orelse Cl =:= []) of
                true -> nil;
                false -> al_cons(Cl, al_cdr(U))
            end;
            false -> case al_truthy(xa_be_x64_leaf_air_ok_p(al_car(Hit), Ps, Rt)) of
                true -> Cl_1 = xa_be_a64_leaf_clone(
                    al_cdr(Hit),
                    Flbl,
                    CSym,
                    xa_be_a64_leaf_fix_regs(Ps, 0, nil),
                    xa_list_len(Ps),
                    Rt
                ),
                case (Cl_1 =:= nil orelse Cl_1 =:= []) of
                    true -> nil;
                    false -> [Cl_1]
                end;
                false -> nil
            end
        end
    end.

%% Legacy clone entry for the shared freestanding trampoline (packs arguments without representation tags).
xa_be_a64_leaf_clone_try(D, Flbl, Idx) ->
    R = xa_be_a64_leaf_clone_try_tags(D, Flbl, Idx),
    case ((is_list(R) andalso R =/= []) andalso al_truthy(xa_be_leaf_legacy_tags_p(al_cdr(R)))) of
        true -> al_car(R);
        false -> nil
    end.

%% Keep the ordinary trampoline unless both independent proofs pass (target-aware entry for Wave 4A-3).
xa_be_a64_leaf_tramp_td(D, Flbl, Idx, General, Td) ->
    xa_be_a64_leaf_tramp3_try_td(D, Flbl, Idx, General, Td).

%% Legacy 4-arg entry defaulting target descriptor to aarch64-linux.
xa_be_a64_leaf_tramp(D, Flbl, Idx, General) ->
    xa_be_a64_leaf_tramp_td(D, Flbl, Idx, General, nil).

%% Common entry shape for MIR mutation cases, with a genuinely dead failure block.
xa_be_a64_leaf_st_ir(Mid) ->
    xa_append_fast(
        [
            [lbl, "f"],
            ['ldr-x', 16, 28, 504],
            ['cmp-sp', 31, 16],
            [bcond, "ls", "rt_sb_stack_err"],
            ['tst-bm', 0, 0, 2],
            [bcond, "ne", 91]
        ],
        xa_append_fast(Mid, [[lbl, 91], ['stp-pre', 29, 30, 31, -2], [bl, "rt_err_i64_val"], [brk, 0]])
    ).

%% Assert a table of expected clone decisions without ever assembling illicit IR.
xa_be_a64_leaf_st_mir(Cases, N) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> N;
        false ->
            Row = al_car(Cases),
            Body = al_nth(2, Row),
            Ir = case (al_car(al_car(Body)) =:= lbl) of
                true -> Body;
                false -> xa_be_a64_leaf_st_ir(Body)
            end,
            Out = xa_be_a64_leaf_clone(Ir, "f", "test", [0], 2, "i64"),
            Ok = (not (Out =:= nil orelse Out =:= [])),
            case (Ok =:= al_nth(1, Row)) of
                true -> xa_be_a64_leaf_st_mir(al_cdr(Cases), al_wrap((N + 1)));
                false -> error(("A64 leaf MIR selftest: " ++ al_str(al_car(Row)) ++ " got " ++ al_str(Out)))
            end
    end.

%% Parse an AIR-L mutation with the native reader and apply the A64 proof.
xa_be_a64_leaf_st_air(Source, Params, Rt) ->
    Pr = xa_air_parse_str(Source),
    case al_truthy(xa_air_err_p(Pr)) of
        true -> error(("A64 leaf AIR selftest parse failed: " ++ al_str(al_cdr(Pr))));
        false -> xa_be_a64_leaf_air_ok_p(al_car(xa_air_mod_funcs(al_cdr(Pr))), Params, Rt)
    end.

%% Exercise invalid ABI reads, frame and memory effects, label collisions, and
%% stale NZCV/scratch across branches, as well as the shared AIR fixnum proof.
xa_be_a64_leaf_selftest() ->
    Nm = xa_be_a64_leaf_st_mir(
        [
            [add, true, [['add-i', 0, 0, 8], ['str-x', 31, 28, 224], [ret]]],
            [ret, true, [[ret]]],
            ['safe-t-load', true, [['adr-ldr-x', 0, "rt_val_t"], [ret]]],
            ['wrong-pc-load', nil, [['adr-ldr-x', 0, "some_data"], [ret]]],
            ['other-t-load', nil, [['adrp-ldr-lbl', 0, "rt_val_t", 64, 1], [ret]]],
            [call, nil, [[bl, "rt_f"], [ret]]],
            [blr, nil, [[blr, 0], [ret]]],
            [indirect, nil, [[br, 0]]],
            [syscall, nil, [[svc, 0], [ret]]],
            [break, nil, [[brk, 0]]],
            [divide, nil, [[udiv, 0, 0, 1], [ret]]],
            ['fp-ok', true, [['fmov-dx', 0, 1], ['fadd-d', 0, 0, 0], ['fmov-xd', 0, 0], [ret]]],
            ['fp-callee-save', nil, [['fmov-dx', 8, 1], [ret]]],
            ['fp-uninit', nil, [['fadd-d', 0, 0, 1], [ret]]],
            ['fp-mem', nil, [['ldr-d', 0, 1, 0], [ret]]],
            [tls, nil, [['mrs-tpidr', 0], [ret]]],
            [store, nil, [['str-x', 0, 1, 0], [ret]]],
            [load, nil, [['ldr-x', 0, 1, 0], [ret]]],
            [atomic, nil, [['ldar-x', 0, 1], [ret]]],
            ['mv-load', nil, [['ldr-x', 0, 28, 224], [ret]]],
            ['mv-write', nil, [['str-x', 0, 28, 224], [ret]]],
            ['callee-save', nil, [['mov-rr', 19, 0], [ret]]],
            ['callee-read', nil, [['mov-rr', 0, 27], [ret]]],
            [tc, nil, [['mov-rr', 0, 28], [ret]]],
            [x18, nil, [['mov-rr', 0, 18], [ret]]],
            ['x18-write', nil, [[movz, 18, 0, 0], [ret]]],
            [x29, nil, [['mov-rr', 0, 29], [ret]]],
            [x30, nil, [['mov-rr', 0, 30], [ret]]],
            ['sp-src', nil, [['add-i', 0, 31, 0], [ret]]],
            ['sp-dst', nil, [['sub-i', 31, 0, 0], [ret]]],
            ['sp-cmp', nil, [['cmp-i', 31, 0], [ret]]],
            ['zr-select', true, [['cmp-i', 0, 0], [csel, 0, 1, 31, "ne"], [ret]]],
            ['stack-scratch-read', nil, [['mov-rr', 0, 16], [ret]]],
            ['ip1-read', nil, [['mov-rr', 0, 17], [ret]]],
            ['ip0-defined', true, [['adr-ldr-x', 16, "rt_val_t"], ['mov-rr', 0, 16], [ret]]],
            ['ip1-defined', true, [[movz, 17, 8, 0], ['add-r', 0, 0, 17], [ret]]],
            ['caller-scratch-read', nil, [['mov-rr', 0, 9], [ret]]],
            ['partial-write', nil, [[movk, 2, 12, 0], ['mov-rr', 0, 2], [ret]]],
            ['scratch-defined', true, [[movz, 9, 12, 0], [movk, 9, 4, 16], ['mov-rr', 0, 9], [ret]]],
            ['scratch-join', nil, [[cbz, 0, 10], [movz, 9, 12, 0], [lbl, 10], ['mov-rr', 0, 9], [ret]]],
            ['flags-label', nil, [['mov-rr', 1, 0], [lbl, 2], [cset, 0, "eq"], [ret]]],
            ['flags-shift', nil, [[ubfm, 0, 0, 61, 60], [cset, 0, "cs"], [ret]]],
            ['flags-carry', nil, [['add-i', 1, 0, 8], [csel, 0, 0, 1, "cs"], [ret]]],
            ['flags-nv', nil, [[cset, 0, "ge"], [ret]]],
            ['flags-v', nil, [[cset, 0, "vs"], [ret]]],
            ['flags-jump', nil, [[b, 2], [lbl, 2], [csinc, 0, 0, 1, "le"], [ret]]],
            ['flags-cbz-taken', nil, [[cbz, 0, 2], [ret], [lbl, 2], [cset, 0, "hi"], [ret]]],
            ['flags-tbz-fallthrough', nil, [[tbz, 0, 0, 2], [cset, 0, "ls"], [ret], [lbl, 2], [ret]]],
            ['flags-join', nil, [[cbnz, 0, 2], ['cmp-i', 0, 0], [lbl, 2], [cset, 0, "ne"], [ret]]],
            ['flags-loop', nil, [[nop], [lbl, 2], [cset, 0, "mi"], ['cmp-i', 0, 0], [b, 2]]],
            ['flags-branch', nil, [[bcond, "ne", 2], [ret], [lbl, 2], [ret]]],
            ['flags-ccmp', nil, [['ccmp-i', 0, 0, 4, "eq"], [ret]]],
            [
                'flags-new',
                true,
                [['cmp-i', 0, 0], [b, 2], [lbl, 2], ['ccmp-i', 1, 0, 4, "eq"], [cset, 0, "vs"], [ret]]
            ],
            ['tst-defines-cv', true, [['tst-bm', 0, 0, 1], [cset, 0, "hs"], [ret]]],
            ['reach-trap', nil, [[cbz, 0, 91], [ret]]],
            ['branch-ext', nil, [[b, "elsewhere"]]],
            ['branch-entry', nil, [[b, "f"]]],
            ['branch-entry-alias', nil, [[b, f]]],
            ['branch-missing', nil, [[tbz, 0, 0, 77], [ret]]],
            ['branch-local', true, [['tbnz-far', 0, 63, 2], [ret], [lbl, 2], ['neg-r', 0, 0], [ret]]],
            [loop, true, [[nop], [lbl, "loop"], ['sub-i', 0, 0, 1], [cbnz, 0, "loop"], [ret]]],
            ['dup-label', nil, [[ret], [lbl, 91], [ret]]],
            ['dup-spelling', nil, [[ret], [lbl, "91"], [ret]]],
            ['dup-entry', nil, [[ret], [lbl, f], [ret]]],
            ['wrong-entry', nil, [[lbl, "g"], [ret]]],
            ['no-return', nil, [[lbl, "f"], [movz, 0, 0, 0]]],
            [
                'flag-after-stack',
                nil,
                [
                    [lbl, "f"],
                    ['ldr-x', 16, 28, 504],
                    ['cmp-sp', 31, 16],
                    [bcond, "ls", "rt_sb_stack_err"],
                    [cset, 0, "eq"],
                    [ret]
                ]
            ],
            [
                'stack-late',
                nil,
                [
                    [lbl, "f"],
                    ['mov-rr', 0, 1],
                    ['ldr-x', 16, 28, 504],
                    ['cmp-sp', 31, 16],
                    [bcond, "ls", "rt_sb_stack_err"],
                    [ret]
                ]
            ],
            [
                'tag-copy',
                true,
                [[lbl, "f"], ['mov-rr', 1, 0], ['tst-bm', 1, 0, 2], [bcond, "ne", 91], [ret], [lbl, 91], [brk, 0]]
            ],
            [
                'tag-killed',
                nil,
                [[lbl, "f"], ['mov-rr', 0, 1], ['tst-bm', 0, 0, 2], [bcond, "ne", 91], [ret], [lbl, 91], [brk, 0]]
            ],
            [
                'tag-late',
                nil,
                [[lbl, "f"], [lbl, 2], ['tst-bm', 0, 0, 2], [bcond, "ne", 91], [ret], [lbl, 91], [brk, 0]]
            ],
            [
                'tag-other-mask',
                nil,
                [[lbl, "f"], ['tst-bm', 0, 0, 3], [bcond, "ne", 91], [ret], [lbl, 91], [brk, 0]]
            ],
            [
                'dbg-labels-transparent',
                true,
                [
                    [lbl, "f"],
                    [lbl, "xdbg_f_0"],
                    ['ldr-x', 16, 28, 504],
                    ['cmp-sp', 31, 16],
                    [bcond, "ls", "rt_sb_stack_err"],
                    [lbl, "xdbg_f_1"],
                    ['tst-bm', 0, 0, 2],
                    [bcond, "ne", 91],
                    ['add-i', 0, 0, 8],
                    [ret],
                    [lbl, 91],
                    [brk, 0]
                ]
            ],
            ['dbg-branch-fails', nil, [[lbl, "f"], [lbl, "xdbg_f_0"], [b, "xdbg_f_0"]]]
        ],
        0
    ),
    Ip = [["x" | "i64"]],
    Bp = [["x" | "bool"]],
    Ii = [["n" | "i64"], ["a" | "i64"]],
    Ib = [["n" | "i64"], ["a" | "bool"]],
    Id = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (ret x))))",
    Retnil = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (v val) (h.const nil)) (ret v))))",
    Loop = xa_be_x64_leaf_st_loop_src("(jump hd n2 ba)", "n a"),
    Na = xa_be_x64_leaf_st_loop(
        [
            ["A-id", xa_be_a64_leaf_st_air(Id, Ip, "i64"), true],
            ["A-bool", xa_be_a64_leaf_st_air(Id, Bp, "bool"), true],
            ["A-bool-not-fix", xa_be_a64_leaf_st_air(Id, Bp, "i64"), nil],
            ["A-nil-not-fix", xa_be_a64_leaf_st_air(Retnil, Ip, "i64"), nil],
            ["A-nil-void", xa_be_a64_leaf_st_air(Retnil, Ip, "void"), true],
            ["A-loop-fix", xa_be_a64_leaf_st_air(Loop, Ii, "i64"), true],
            ["A-loop-unproven", xa_be_a64_leaf_st_air(Loop, Ib, "i64"), nil],
            [
                "A-unboxed",
                xa_be_a64_leaf_st_air(
                    "(air-module m (func f ((x i64)) -> (i64) (block entry ((x i64)) (ret x))))",
                    Ip,
                    "i64"
                ),
                nil
            ],
            ["A-duplicate-block", xa_be_a64_leaf_air_ok_p(xa_be_x64_leaf_st_dup_blk_fn(), Ip, "i64"), nil],
            ["A-duplicate-ssa", xa_be_a64_leaf_air_ok_p(xa_be_x64_leaf_st_redef_fn(), Ip, "i64"), nil],
            [
                "A-eight-parameters",
                xa_be_a64_leaf_sig_ok_p(
                    [al_car(Ip), al_car(Ip), al_car(Ip), al_car(Ip), al_car(Ip), al_car(Ip), al_car(Ip), al_car(Ip)],
                    "i64",
                    0
                ),
                true
            ],
            ["A-stack-parameter", xa_be_a64_leaf_sig_ok_p(Ip, "i64", 8), nil],
            ["A-range-checked-return", xa_be_a64_leaf_sig_ok_p(Ip, "u32", 0), nil],
            ["A-f64-parameter", xa_be_a64_leaf_sig_ok_p([["x" | "f64"]], "f64", 0), true],
            ["A-f32-parameter", xa_be_a64_leaf_sig_ok_p([["x" | "f32"]], "void", 0), nil]
        ],
        0
    ),
    ("OK " ++ al_str(al_wrap((Nm + Na)))).

%% Load a 128-bit constant `{lo, hi}` into vector register `vd` using scratch `x9`, `x10`, `v23`.
% local
xa_a64md_load_q(Acc, Vd, Lo, Hi) ->
    _Th1 = xa_be_a64_emit_imm64_onto(9, Lo, Acc),
    _Th2 = xa_be_a64_emit_imm64_onto(10, Hi, _Th1),
    _Th3 = al_cons(['fmov-dx', Vd, 9], _Th2),
    _Th4 = al_cons(['fmov-dx', 23, 10], _Th3),
    al_cons(['v-zip1-d', Vd, Vd, 23], _Th4).

%% Store little-endian 32-bit words `ws` onto `[sp + off]` using scratch `x12`.
% local
xa_a64md_stack_u32s(Acc, Ws, Off) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> Acc;
        false ->
            xa_a64md_stack_u32s(
                al_cons(['str-w', 12, 31, Off], xa_be_a64_emit_imm64_onto(12, al_car(Ws), Acc)),
                al_cdr(Ws),
                (Off + 4)
            )
    end.

%% Emit `rt_media_hw_probe(x0=envp) -> x0`: checks `ALIEN_NO_HW_MEDIA=1` and Linux `AT_HWCAP` bits 1 (ASIMD -> 5)
%% and 4 (PMULL -> 7); returns 1 when envp is null or disabled.
% local
xa_a64md_probe_ir(Lbl) ->
    A0 = xa_a64md_stack_u32s(
        [['sub-i', 31, 31, 32] | [[lbl, Lbl]]],
        [1162431553, 1330536270, 1599555679, 1229210957, 3226945],
        0
    ),
    lists:reverse(begin
    _Th1 = A0,
    _Th2 = al_cons(['mov-rr', 9, 0], _Th1),
    _Th3 = al_cons([movz, 0, 1, 0], _Th2),
    _Th4 = al_cons([cbz, 9, ".La_md_ret"], _Th3),
    _Th5 = al_cons([lbl, ".La_md_env"], _Th4),
    _Th6 = al_cons(['ldr-x', 10, 9, 0], _Th5),
    _Th7 = al_cons(['add-i', 9, 9, 8], _Th6),
    _Th8 = al_cons([cbz, 10, ".La_md_aux"], _Th7),
    _Th9 = al_cons([movz, 11, 0, 0], _Th8),
    _Th10 = al_cons([lbl, ".La_md_cmp"], _Th9),
    _Th11 = al_cons(['ldr-b', 12, 10, 0], _Th10),
    _Th12 = al_cons(['ldr-rb', 13, 31, 11, 0], _Th11),
    _Th13 = al_cons(['cmp-r', 12, 13], _Th12),
    _Th14 = al_cons([bcond, "ne", ".La_md_env"], _Th13),
    _Th15 = al_cons([cbz, 13, ".La_md_ret"], _Th14),
    _Th16 = al_cons(['add-i', 10, 10, 1], _Th15),
    _Th17 = al_cons(['add-i', 11, 11, 1], _Th16),
    _Th18 = al_cons(['cmp-i', 11, 20], _Th17),
    _Th19 = al_cons([bcond, "lo", ".La_md_cmp"], _Th18),
    _Th20 = al_cons([b, ".La_md_ret"], _Th19),
    _Th21 = al_cons([lbl, ".La_md_aux"], _Th20),
    _Th22 = al_cons(['ldr-x', 10, 9, 0], _Th21),
    _Th23 = al_cons(['ldr-x', 11, 9, 8], _Th22),
    _Th24 = al_cons(['add-i', 9, 9, 16], _Th23),
    _Th25 = al_cons([cbz, 10, ".La_md_ret"], _Th24),
    _Th26 = al_cons(['cmp-i', 10, 16], _Th25),
    _Th27 = al_cons([bcond, "ne", ".La_md_aux"], _Th26),
    _Th28 = al_cons([tbz, 11, 1, ".La_md_ret"], _Th27),
    _Th29 = al_cons([movz, 0, 5, 0], _Th28),
    _Th30 = al_cons([tbz, 11, 4, ".La_md_ret"], _Th29),
    _Th31 = al_cons([movz, 0, 7, 0], _Th30),
    _Th32 = al_cons([lbl, ".La_md_ret"], _Th31),
    _Th33 = al_cons(['add-i', 31, 31, 32], _Th32),
    _Th34 = al_cons(['str-x', 31, 28, 224], _Th33),
    al_cons([ret], _Th34)
end).

%% Fold one 128-bit PMULL accumulator `v` by key `kv` (`{k_lo, k_hi}`) and XOR with `[x1 + off]`.
% local
xa_a64md_crc_fold_mem(Acc, V, Kv, Off) ->
    _Th1 = Acc,
    _Th2 = al_cons(['v-pmull', 4, V, Kv], _Th1),
    _Th3 = al_cons(['v-pmull2', 6, V, Kv], _Th2),
    _Th4 = al_cons(['ldr-q', 7, 1, Off], _Th3),
    _Th5 = al_cons(['v-eor', V, 4, 6], _Th4),
    al_cons(['v-eor', V, V, 7], _Th5).

%% Fold 128-bit accumulator `src` into `dst` using key `kv` (`{rk3, rk4}`).
% local
xa_a64md_crc_fold_reg(Acc, Src, Dst, Kv) ->
    _Th1 = Acc,
    _Th2 = al_cons(['v-pmull', 4, Src, Kv], _Th1),
    _Th3 = al_cons(['v-pmull2', 7, Src, Kv], _Th2),
    _Th4 = al_cons(['v-eor', Dst, Dst, 4], _Th3),
    al_cons(['v-eor', Dst, Dst, 7], _Th4).

%% Emit `rt_crc32_ieee_hw(x0=seed_u32, x1=ptr, x2=len16, x3=mode) -> x0=crc_u32` (len16 >= 16, multiple of 16).
%% 4-way 64-byte PMULL/PMULL2 folding (>= 64B) or short 16-byte fold (16..48B) + Barrett reduction for IEEE 0xEDB88320.
% local
xa_a64md_crc32_ieee_ir(Lbl) ->
    A0 = begin
        _Th1 = [[lbl, Lbl]],
        _Th2 = al_cons(['cmp-i', 2, 64], _Th1),
        _Th3 = al_cons([bcond, "lo", ".La_crc_short"], _Th2),
        _Th4 = al_cons(['ldr-q', 0, 1, 0], _Th3),
        _Th5 = al_cons(['ldr-q', 1, 1, 16], _Th4),
        _Th6 = al_cons(['ldr-q', 2, 1, 32], _Th5),
        _Th7 = al_cons(['ldr-q', 3, 1, 48], _Th6),
        _Th8 = al_cons(['mvn-r', 0, 0], _Th7),
        _Th9 = al_cons([ubfm, 0, 0, 0, 31], _Th8),
        _Th10 = al_cons(['fmov-dx', 4, 0], _Th9),
        _Th11 = al_cons(['v-eor', 0, 0, 4], _Th10),
        _Th12 = al_cons(['add-i', 1, 1, 64], _Th11),
        _Th13 = al_cons(['sub-i', 2, 2, 64], _Th12),
        _Th14 = al_cons(['cmp-i', 2, 64], _Th13),
        al_cons([bcond, "lo", ".La_crc_f4"], _Th14)
    end,
    A1 = al_cons([lbl, ".La_crc_lp64"], xa_a64md_load_q(A0, 5, 5708721108, 7631803798)),
    A2 = xa_a64md_crc_fold_mem(
        xa_a64md_crc_fold_mem(xa_a64md_crc_fold_mem(xa_a64md_crc_fold_mem(A1, 0, 5, 0), 1, 5, 16), 2, 5, 32),
        3,
        5,
        48
    ),
    A3 = xa_a64md_load_q(
        begin
            _Th1_1 = A2,
            _Th2_1 = al_cons(['add-i', 1, 1, 64], _Th1_1),
            _Th3_1 = al_cons(['sub-i', 2, 2, 64], _Th2_1),
            _Th4_1 = al_cons(['cmp-i', 2, 64], _Th3_1),
            _Th5_1 = al_cons([bcond, "hs", ".La_crc_lp64"], _Th4_1),
            al_cons([lbl, ".La_crc_f4"], _Th5_1)
        end,
        6,
        6259578832,
        3433693342
    ),
    A4 = xa_a64md_crc_fold_reg(xa_a64md_crc_fold_reg(xa_a64md_crc_fold_reg(A3, 0, 1, 6), 1, 2, 6), 2, 3, 6),
    A4s = xa_a64md_load_q(
        begin
            _Th1_2 = A4,
            _Th2_2 = al_cons([b, ".La_crc_lp16"], _Th1_2),
            _Th3_2 = al_cons([lbl, ".La_crc_short"], _Th2_2),
            _Th4_2 = al_cons(['ldr-q', 3, 1, 0], _Th3_2),
            _Th5_2 = al_cons(['mvn-r', 0, 0], _Th4_2),
            _Th6_1 = al_cons([ubfm, 0, 0, 0, 31], _Th5_2),
            _Th7_1 = al_cons(['fmov-dx', 4, 0], _Th6_1),
            _Th8_1 = al_cons(['v-eor', 3, 3, 4], _Th7_1),
            _Th9_1 = al_cons(['add-i', 1, 1, 16], _Th8_1),
            al_cons(['sub-i', 2, 2, 16], _Th9_1)
        end,
        6,
        6259578832,
        3433693342
    ),
    A5 = begin
        _Th1_3 = al_cons([lbl, ".La_crc_lp16"], A4s),
        _Th2_3 = al_cons(['cmp-i', 2, 16], _Th1_3),
        _Th3_3 = al_cons([bcond, "lo", ".La_crc_red"], _Th2_3),
        _Th4_3 = al_cons(['v-pmull', 4, 3, 6], _Th3_3),
        _Th5_3 = al_cons(['v-pmull2', 7, 3, 6], _Th4_3),
        _Th6_2 = al_cons(['ldr-q', 16, 1, 0], _Th5_3),
        _Th7_2 = al_cons(['v-eor', 3, 4, 7], _Th6_2),
        _Th8_2 = al_cons(['v-eor', 3, 3, 16], _Th7_2),
        _Th9_2 = al_cons(['add-i', 1, 1, 16], _Th8_2),
        _Th10_1 = al_cons(['sub-i', 2, 2, 16], _Th9_2),
        _Th11_1 = al_cons([b, ".La_crc_lp16"], _Th10_1),
        _Th12_1 = al_cons([lbl, ".La_crc_red"], _Th11_1),
        _Th13_1 = al_cons(['v-movi0', 17], _Th12_1),
        _Th14_1 = al_cons(['v-ext', 4, 3, 17, 8], _Th13_1),
        _Th15 = al_cons(['v-ext', 18, 6, 17, 8], _Th14_1),
        _Th16 = al_cons(['v-pmull', 3, 3, 18], _Th15),
        al_cons(['v-eor', 3, 3, 4], _Th16)
    end,
    A6 = xa_a64md_load_q(xa_a64md_load_q(A5, 5, 5969371428, 0), 19, 4294967295, 0),
    A7 = begin
        _Th1_4 = A6,
        _Th2_4 = al_cons(['v-ext', 4, 3, 17, 4], _Th1_4),
        _Th3_4 = al_cons(['v-and', b16, 3, 3, 19], _Th2_4),
        _Th4_4 = al_cons(['v-pmull', 3, 3, 5], _Th3_4),
        al_cons(['v-eor', 3, 3, 4], _Th4_4)
    end,
    A8 = xa_a64md_load_q(xa_a64md_load_q(A7, 5, 8439010881, 0), 6, 7976584769, 0),
    lists:reverse(begin
    _Th1_5 = A8,
    _Th2_5 = al_cons(['v-mov', 4, 3], _Th1_5),
    _Th3_5 = al_cons(['v-and', b16, 3, 3, 19], _Th2_5),
    _Th4_5 = al_cons(['v-pmull', 3, 3, 5], _Th3_5),
    _Th5_4 = al_cons(['v-and', b16, 3, 3, 19], _Th4_5),
    _Th6_3 = al_cons(['v-pmull', 3, 3, 6], _Th5_4),
    _Th7_3 = al_cons(['v-eor', 3, 3, 4], _Th6_3),
    _Th8_3 = al_cons(['v-umov-d', 0, 3, 0], _Th7_3),
    _Th9_3 = al_cons([ubfm, 0, 0, 32, 63], _Th8_3),
    _Th10_2 = al_cons(['mvn-r', 0, 0], _Th9_3),
    _Th11_2 = al_cons([ubfm, 0, 0, 0, 31], _Th10_2),
    _Th12_2 = al_cons(['str-x', 31, 28, 224], _Th11_2),
    al_cons([ret], _Th12_2)
end).

%% Emit `rt_adler32_hw(x0=state_u32, x1=ptr, x2=len16, x3=mode) -> x0=state_u32` (len16 >= 16, multiple of 16).
%% Baseline ARMv8.0 NEON 16B/iter loop (caller-saved v0..v7, v16..v23 only; max chunk 128*16 = 2048 B).
% local
xa_a64md_adler32_ir(Lbl) ->
    A0 = xa_a64md_load_q([[lbl, Lbl]], 4, 71777214294589695, 71777214294589695),
    A1 = xa_a64md_load_q(A0, 5, 2814801307631632, 562967133683720),
    A2 = xa_a64md_load_q(A1, 6, 2533322035888143, 281487861940231),
    lists:reverse(begin
    _Th1 = A2,
    _Th2 = al_cons([ubfm, 4, 0, 0, 15], _Th1),
    _Th3 = al_cons([ubfm, 5, 0, 16, 31], _Th2),
    _Th4 = al_cons([movz, 8, 65521, 0], _Th3),
    _Th5 = al_cons([lbl, ".La_adl_out"], _Th4),
    _Th6 = al_cons([ubfm, 6, 2, 4, 63], _Th5),
    _Th7 = al_cons(['cmp-i', 6, 128], _Th6),
    _Th8 = al_cons([bcond, "ls", ".La_adl_k"], _Th7),
    _Th9 = al_cons([movz, 6, 128, 0], _Th8),
    _Th10 = al_cons([lbl, ".La_adl_k"], _Th9),
    _Th11 = al_cons([movz, 7, 16, 0], _Th10),
    _Th12 = al_cons([mul, 7, 6, 7], _Th11),
    _Th13 = al_cons(['sub-r', 2, 2, 7], _Th12),
    _Th14 = al_cons(['fmov-dx', 0, 4], _Th13),
    _Th15 = al_cons(['fmov-dx', 1, 5], _Th14),
    _Th16 = al_cons(['v-movi0', 2], _Th15),
    _Th17 = al_cons([lbl, ".La_adl_in"], _Th16),
    _Th18 = al_cons(['ldr-q', 3, 1, 0], _Th17),
    _Th19 = al_cons(['v-add', s4, 2, 2, 0], _Th18),
    _Th20 = al_cons(['v-and', b16, 7, 3, 4], _Th19),
    _Th21 = al_cons(['v-ushr', h8, 16, 3, 8], _Th20),
    _Th22 = al_cons(['v-add', h8, 17, 7, 16], _Th21),
    _Th23 = al_cons(['v-saddlp-s4', 17, 17], _Th22),
    _Th24 = al_cons(['v-add', s4, 0, 0, 17], _Th23),
    _Th25 = al_cons(['v-mul', h8, 18, 7, 5], _Th24),
    _Th26 = al_cons(['v-mla', h8, 18, 16, 6], _Th25),
    _Th27 = al_cons(['v-saddlp-s4', 18, 18], _Th26),
    _Th28 = al_cons(['v-add', s4, 1, 1, 18], _Th27),
    _Th29 = al_cons(['add-i', 1, 1, 16], _Th28),
    _Th30 = al_cons(['sub-i', 6, 6, 1], _Th29),
    _Th31 = al_cons([cbnz, 6, ".La_adl_in"], _Th30),
    _Th32 = al_cons(['v-shl-s4', 2, 2, 4], _Th31),
    _Th33 = al_cons(['v-add', s4, 1, 1, 2], _Th32),
    _Th34 = al_cons(['v-addv', s4, 0, 0], _Th33),
    _Th35 = al_cons(['v-umov-s', 4, 0, 0], _Th34),
    _Th36 = al_cons(['v-addv', s4, 1, 1], _Th35),
    _Th37 = al_cons(['v-umov-s', 5, 1, 0], _Th36),
    _Th38 = al_cons([udiv, 9, 4, 8], _Th37),
    _Th39 = al_cons([msub, 4, 9, 8, 4], _Th38),
    _Th40 = al_cons([udiv, 9, 5, 8], _Th39),
    _Th41 = al_cons([msub, 5, 9, 8, 5], _Th40),
    _Th42 = al_cons([cbnz, 2, ".La_adl_out"], _Th41),
    _Th43 = al_cons([movz, 9, 1, 1], _Th42),
    _Th44 = al_cons([madd, 0, 5, 9, 4], _Th43),
    _Th45 = al_cons(['str-x', 31, 28, 224], _Th44),
    al_cons([ret], _Th45)
end).

%% Dispatch hand-assembled AArch64 `a64-media-hw` checksum leaves by routine name.
xa_a64_media_leaf_ir(Fname, Lbl) ->
    R4 = xa_a64_r4_media_leaf_ir(Fname, Lbl),
    case (not (R4 =:= nil orelse R4 =:= [])) of
        true -> R4;
        false -> case (Fname =:= "rt_media_hw_probe") of
            true -> xa_a64md_probe_ir(Lbl);
            false -> case (Fname =:= "rt_crc32_ieee_hw") of
                true -> xa_a64md_crc32_ieee_ir(Lbl);
                false -> case (Fname =:= "rt_adler32_hw") of
                    true -> xa_a64md_adler32_ir(Lbl);
                    false -> error(("xa-a64-media-leaf-ir: unknown a64-media-hw leaf " ++ Fname))
                end
            end
        end
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_div(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    Q = A div B,
    case (A rem B =/= 0) andalso ((A < 0) =/= (B < 0)) of
        true -> Q - 1;
        false -> Q
    end;
al_div(A, B) when is_float(A), is_float(B) ->
    A / B.

al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    M = A rem B,
    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of
        true -> M + B;
        false -> M
    end.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_vec(Xs) -> {al_vec, Xs}.

al_at(nil, _) -> nil;
al_at({al_vec, L}, I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L);
al_at(L, I) when is_list(L) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L).

al_put(M, K, V) when is_map(M) -> maps:put(K, V, M);
al_put({al_vec, L}, I, V) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    {Prefix, [_ | Suffix]} = lists:split(K, L),
    {al_vec, Prefix ++ [V | Suffix]}.

al_len(nil) -> 0;
al_len({al_vec, L}) -> length(L);
al_len(M) when is_map(M) -> map_size(M);
al_len(L) when is_list(L) -> length(L);
al_len(B) when is_binary(B) -> byte_size(B).

al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};
al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).

al_nth(I, L) when is_list(L), I >= 0 ->
    case I < length(L) of
        true -> lists:nth(I + 1, L);
        false -> nil
    end;
al_nth(_, _) -> nil.

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_str(X) when is_integer(X) -> integer_to_list(X);
al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);
al_str(X) when is_atom(X) -> atom_to_list(X);
al_str(X) when is_list(X) -> X;
al_str(X) -> lists:flatten(io_lib:format("~p", [X])).

al_int(X) when is_integer(X) -> X;
al_int(X) when is_float(X) -> trunc(X);
al_int(S) when is_list(S) ->
    case string:to_integer(string:trim(S, leading)) of
        {N, _} when is_integer(N) -> N;
        _ -> 0
    end.

al_f64(X) when is_float(X) -> X;
al_f64(X) when is_integer(X) ->
    try float(X)
    catch
        error:badarg -> case X < 0 of true -> al_neg_inf; false -> al_inf end;
        error:badarith -> case X < 0 of true -> al_neg_inf; false -> al_inf end
    end;
al_f64(S) when is_list(S) ->
    case string:to_float(S) of
        {F, _} when is_float(F) -> F;
        _ -> al_f64(al_int(S))
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

