% [Alien pure view (erlang) | 134 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_a64_save_regs_onto_gc/3, xa_be_a64_init_nil_slots_loop/3, xa_be_a64_init_nil_quads/3, xa_be_a64_init_nil_slots_reg/4, xa_be_a64_init_nil_slots/3, xa_be_a64_root_reg_offs/3, xa_be_a64_save_raw_pairs/3, xa_be_a64_restore_roots_counted/3, xa_be_a64_restore_raw_pairs/3, xa_be_a64_emit_prof_entry/2, xa_be_a64_emit_prof_exit/2, xa_be_a64_collect_entry_names/2, xa_be_a64_fn_entry_aliases/2, xa_be_a64_emit_entry_aliases/2, xa_be_a64_sub_sp/2, xa_be_a64_emit_sb_fuel/1, xa_be_a64_emit_stack_guard/2, xa_be_a64_emit_prologue_opts/5, xa_be_a64_emit_epilogue/2, xa_be_a64_extra_arg_slot_ok_p/2, xa_be_a64_entry_param_split/10, xa_be_a64_load_extra_params_loop/3, xa_be_a64_load_extra_params/4, xa_be_a64_clo_self_pairs/4, xa_be_a64_emit_entry_params/8, xa_be_a64_emit_entry_params_dm/9, xa_be_a64_wrap_reg_width/4, xa_be_a64_imm_pow2_k/1, xa_be_a64_emit_alu_gpr/11, xa_be_a64_emit_alu_ovf_core/11, xa_be_a64_swap_cc/1, xa_be_a64_cmp_imm_fits_p/1, xa_be_a64_mk_cmp_imm/2, xa_be_a64_emit_cmp_flags_cc/9, xa_be_a64_emit_cmp_flags/8, xa_be_a64_emit_cmp_b1/9, xa_be_a64_emit_shift/10, xa_be_a64_emit_divrem/11, xa_be_a64_emit_addr_add/8, xa_be_a64_load_from_mem/6, xa_be_a64_reg_ok_p/1, xa_be_a64_emit_regoff_load/8, xa_be_a64_emit_load_ex/10, xa_be_a64_emit_load/9, xa_be_a64_load_op_fpr_typed_with_tmp/9, xa_be_a64_load_op_fpr_typed/8, xa_be_a64_store_to_mem/10, xa_be_a64_emit_store/7, xa_be_a64_emit_idx_addr/10, xa_be_a64_zero_disp_p/1, xa_be_a64_disp_imm/1, xa_be_a64_imm_scale/1, xa_be_a64_reg_off_regs_ok_p/2, xa_be_a64_mty_access_size/1, xa_be_a64_emit_loadx_ex/9, xa_be_a64_emit_loadx/8, xa_be_a64_emit_storex/7, xa_be_a64_emit_store_wb/6, xa_be_a64_save_plan_map/2, xa_be_a64_csp_saves/2, xa_be_a64_pairs_max_raw/2, xa_be_a64_plan_max_raw/2, xa_be_a64_emit_csp_saves_cold_onto/3, xa_be_a64_emit_csp_reloads_cold_onto/3, xa_be_a64_emit_csp_scrub_gc_cold_onto/4, xa_be_a64_emit_csp_saves_cold/3, xa_be_a64_emit_csp_restores_cold/3, xa_be_a64_emit_alloc_const_fast/8, xa_be_a64_emit_alloc/11, xa_be_a64_emit_fill_clo_env/4, xa_be_a64_stage_args_loop/8, xa_be_a64_stage_argv_loop/8, xa_be_a64_scrub_stage_slots_loop/4, xa_be_a64_scrub_stage_slots/3, xa_be_a64_emit_clo_new/8, xa_be_a64_split_call_args/10, xa_be_a64_store_extra_call_args_loop/7, xa_be_a64_store_extra_call_args/7, xa_be_a64_load_imm_call_args/6, xa_be_a64_emit_fixed_args_setup/8, xa_be_a64_mv_reg_for_idx/1, xa_be_a64_emit_recv_fill_nil_xlocs/3, xa_be_a64_mv_build_parcopy_1to7/4, xa_be_a64_any_live_in_n_p/2, xa_be_a64_clamp_mv_regs_loop/4, xa_be_a64_mv_off_ok_p/1, xa_be_a64_fp_ret_count_ok_p/1, xa_be_a64_emit_recv_mv_extra_8plus/5, xa_be_a64_drop_first_n/2, xa_be_a64_dsts_need_mv_p/3, xa_be_a64_emit_mv_gpr_recv_core/6, xa_be_a64_vname_live_p/3, xa_be_a64_split_recv_dsts_ex/10, xa_be_a64_split_recv_dsts/9, xa_be_a64_emit_fminmax/9, xa_be_a64_emit_recv_results_ex/6, xa_be_a64_emit_recv_results/5, xa_be_a64_emit_argv_ptr/4, xa_be_a64_args_all_gpr_p/2, xa_be_a64_emit_call_clo_ex/9, xa_be_a64_emit_call_clo/8, xa_be_a64_emit_call_rt_ex/9, xa_be_a64_emit_call_rt/8, xa_be_a64_call_stage_args/8, xa_be_a64_call_recv/7, xa_be_a64_tier2_max_insts/5, xa_be_a64_tier2_max_blks/5, xa_be_a64_tier2_out_bytes/1, xa_be_a64_ir_has_tier2_in_p/1, xa_be_a64_tier2_in_p/1, xa_be_a64_entry_split_v2/11, xa_be_a64_load_tier2_params/3, xa_be_a64_emit_entry_params_v2/8, xa_be_a64_split_call_args_lay/11, xa_be_a64_store_tier2_args/6, xa_be_a64_emit_abi_args_setup/10, xa_be_a64_raw_mv_gpr_pairs/4, xa_be_a64_emit_recv_raw_mv/6, xa_be_a64_t2_scan_entry/5, xa_be_a64_t2_scan_calls/4, xa_be_a64_tier2_dump_ev/2, xa_be_a64_lower_isa/8]).

%% Save callee-saved root GPRs into counted GC slots, pairing adjacent slots into `stp-off` when in simm7 range.
xa_be_a64_save_regs_onto_gc(Regs, Idx, St) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> St;
        false ->
            Rid0 = xa_be_a64_gpr_id(al_car(Regs)),
            Off0 = xa_be_a64_gc_slot_off(Idx),
            case al_pairp(al_cdr(Regs)) of
                true ->
                    Rid1 = xa_be_a64_gpr_id(al_car(al_cdr(Regs))),
                    Off1 = xa_be_a64_gc_slot_off(al_wrap((Idx + 1))),
                    case ((Off1 >= -512) andalso (Off1 =< 504) andalso ((Off1 band 7) =:= 0)) of
                        true ->
                            xa_be_a64_save_regs_onto_gc(
                                al_cdr(al_cdr(Regs)),
                                al_wrap((Idx + 2)),
                                xa_be_a64_emit(['stp-off', Rid1, Rid0, 29, al_div(Off1, 8)], St)
                            );
                        false ->
                            xa_be_a64_save_regs_onto_gc(
                                al_cdr(Regs),
                                al_wrap((Idx + 1)),
                                xa_be_a64_emit_store_off(x, Rid0, 29, Off0, 17, St)
                            )
                    end;
                false ->
                    xa_be_a64_save_regs_onto_gc(
                        al_cdr(Regs),
                        al_wrap((Idx + 1)),
                        xa_be_a64_emit_store_off(x, Rid0, 29, Off0, 17, St)
                    )
            end
    end.

%% Zero-initialize remaining counted GC slots with tagged nil in `nreg` (`16` or `17`), pairing adjacent stores via `stp-off`.
% local
xa_be_a64_init_nil_slots_loop_reg(Nreg, Idx, Lim, St) ->
    case (Idx >= Lim) of
        true -> St;
        false -> case (al_wrap((Idx + 1)) < Lim) of
            true -> Off1 = xa_be_a64_gc_slot_off(al_wrap((Idx + 1))),
            case ((Off1 >= -512) andalso (Off1 =< 504) andalso ((Off1 band 7) =:= 0)) of
                true ->
                    xa_be_a64_init_nil_slots_loop_reg(
                        Nreg,
                        al_wrap((Idx + 2)),
                        Lim,
                        xa_be_a64_emit(['stp-off', Nreg, Nreg, 29, (Off1 bsr 3)], St)
                    );
                false ->
                    xa_be_a64_init_nil_slots_loop_reg(
                        Nreg,
                        al_wrap((Idx + 1)),
                        Lim,
                        xa_be_a64_emit_store_off(
                            x,
                            Nreg,
                            29,
                            xa_be_a64_gc_slot_off(Idx),
                            case (Nreg =:= 17) of
                                true -> 16;
                                false -> 17
                            end,
                            St
                        )
                    )
            end;
            false -> xa_be_a64_init_nil_slots_loop_reg(
                Nreg,
                al_wrap((Idx + 1)),
                Lim,
                xa_be_a64_emit_store_off(
                    x,
                    Nreg,
                    29,
                    xa_be_a64_gc_slot_off(Idx),
                    case (Nreg =:= 17) of
                        true -> 16;
                        false -> 17
                    end,
                    St
                )
            )
        end
    end.

%% Zero-initialize remaining counted GC slots with tagged nil (`x16 = 7`), pairing adjacent stores via `stp-off`.
xa_be_a64_init_nil_slots_loop(Idx, Lim, St) ->
    xa_be_a64_init_nil_slots_loop_reg(16, Idx, Lim, St).

%% Fill aligned runs of four counted root slots with one pair of 128-bit nil vectors.
xa_be_a64_init_nil_quads(Idx, End, St) ->
    case (Idx >= End) of
        true -> St;
        false ->
            Off = xa_be_a64_gc_slot_off(al_wrap((Idx + 3))),
            xa_be_a64_init_nil_quads(
                al_wrap((Idx + 4)),
                End,
                xa_be_a64_emit(['stp-q-off', 31, 31, 29, (Off bsr 4)], St)
            )
    end.

%% Fill counted GC slots `idx..lim-1` from tagged-nil GPR `nreg` (`16` or `17`), using 128-bit `stp-q` for >=8 aligned slots.
xa_be_a64_init_nil_slots_reg(Nreg, Idx, Lim, St) ->
    Start = case ((Idx band 1) =:= 0) of
        true -> al_wrap((Idx + 1));
        false -> Idx
    end,
    Bound = case (Lim < 127) of
        true -> Lim;
        false -> 127
    end,
    N = al_wrap((Bound - Start)),
    case (N < 8) of
        true -> xa_be_a64_init_nil_slots_loop_reg(Nreg, Idx, Lim, St);
        false ->
            End = al_wrap((Start + (N band -4))),
            _Th1 = St,
            _Th2 = xa_be_a64_init_nil_slots_loop_reg(Nreg, Idx, Start, _Th1),
            _Th3 = xa_be_a64_emit(['v-dup-gpr', d2, 31, Nreg], _Th2),
            _Th4 = xa_be_a64_init_nil_quads(Start, End, _Th3),
            xa_be_a64_init_nil_slots_loop_reg(Nreg, End, Lim, _Th4)
    end.

%% Use the reserved v31 scratch only in entry initialization, where no SIMD operands are live in it.
%% Retain the scalar path unless at least two aligned quads fit the pair store's signed imm7.
xa_be_a64_init_nil_slots(Idx, Lim, St) ->
    xa_be_a64_init_nil_slots_reg(16, Idx, Lim, St).

%% Pair each callee-saved root GPR with its counted GC slot offset (`-16, -24, ...`).
xa_be_a64_root_reg_offs(Regs, Idx, Acc) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_a64_root_reg_offs(
                al_cdr(Regs),
                al_wrap((Idx + 1)),
                al_cons(al_cons(al_car(Regs), xa_be_a64_gc_slot_off(Idx)), Acc)
            )
    end.

%% Save raw callee-saved GPRs or FPRs to their frame slots, pairing adjacent GPR/FP slots into `stp-off`/`stp-d-off`.
xa_be_a64_save_raw_pairs(Wk, Pairs, St) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> St;
        false ->
            P0 = al_car(Pairs),
            R0 = case (Wk =:= d) of
                true -> xa_be_a64_fpr_id(al_car(P0));
                false -> xa_be_a64_gpr_id(al_car(P0))
            end,
            Off0 = al_cdr(P0),
            case (((Wk =:= x) orelse (Wk =:= d)) andalso al_pairp(al_cdr(Pairs))) of
                true ->
                    P1 = al_car(al_cdr(Pairs)),
                    R1 = case (Wk =:= d) of
                        true -> xa_be_a64_fpr_id(al_car(P1));
                        false -> xa_be_a64_gpr_id(al_car(P1))
                    end,
                    Off1 = al_cdr(P1),
                    Pop = case (Wk =:= d) of
                        true -> 'stp-d-off';
                        false -> 'stp-off'
                    end,
                    case ((Off1 =:= al_wrap((Off0 - 8))) andalso
                        (Off1 >= -512) andalso
                        (Off1 =< 504) andalso
                        ((Off1 band 7) =:= 0)) of
                        true ->
                            xa_be_a64_save_raw_pairs(
                                Wk,
                                al_cdr(al_cdr(Pairs)),
                                xa_be_a64_emit([Pop, R1, R0, 29, al_div(Off1, 8)], St)
                            );
                        false -> xa_be_a64_save_raw_pairs(Wk, al_cdr(Pairs), xa_be_a64_emit_store_off(Wk, R0, 29, Off0, 17, St))
                    end;
                false -> xa_be_a64_save_raw_pairs(Wk, al_cdr(Pairs), xa_be_a64_emit_store_off(Wk, R0, 29, Off0, 17, St))
            end
    end.

%% Restore callee-saved root GPRs from counted GC slots, pairing adjacent loads into `ldp-off` when safe.
xa_be_a64_restore_roots_counted(Regs, Idx, St) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> St;
        false ->
            Rid0 = xa_be_a64_gpr_id(al_car(Regs)),
            Off0 = xa_be_a64_gc_slot_off(Idx),
            case al_pairp(al_cdr(Regs)) of
                true ->
                    Rid1 = xa_be_a64_gpr_id(al_car(al_cdr(Regs))),
                    Off1 = xa_be_a64_gc_slot_off(al_wrap((Idx + 1))),
                    case ((not (Rid0 =:= Rid1)) andalso
                        (Off1 >= -512) andalso
                        (Off1 =< 504) andalso
                        ((Off1 band 7) =:= 0)) of
                        true ->
                            xa_be_a64_restore_roots_counted(
                                al_cdr(al_cdr(Regs)),
                                al_wrap((Idx + 2)),
                                xa_be_a64_emit(['ldp-off', Rid1, Rid0, 29, al_div(Off1, 8)], St)
                            );
                        false ->
                            xa_be_a64_restore_roots_counted(
                                al_cdr(Regs),
                                al_wrap((Idx + 1)),
                                xa_be_a64_emit_load_off(x, Rid0, 29, Off0, 17, St)
                            )
                    end;
                false ->
                    xa_be_a64_restore_roots_counted(
                        al_cdr(Regs),
                        al_wrap((Idx + 1)),
                        xa_be_a64_emit_load_off(x, Rid0, 29, Off0, 17, St)
                    )
            end
    end.

%% Restore raw callee-saved GPRs or FPRs from their frame slots, pairing adjacent GPR/FP loads via `ldp-off`/`ldp-d-off`.
xa_be_a64_restore_raw_pairs(Wk, Pairs, St) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> St;
        false ->
            P0 = al_car(Pairs),
            R0 = case (Wk =:= d) of
                true -> xa_be_a64_fpr_id(al_car(P0));
                false -> xa_be_a64_gpr_id(al_car(P0))
            end,
            Off0 = al_cdr(P0),
            case (((Wk =:= x) orelse (Wk =:= d)) andalso al_pairp(al_cdr(Pairs))) of
                true ->
                    P1 = al_car(al_cdr(Pairs)),
                    R1 = case (Wk =:= d) of
                        true -> xa_be_a64_fpr_id(al_car(P1));
                        false -> xa_be_a64_gpr_id(al_car(P1))
                    end,
                    Off1 = al_cdr(P1),
                    Pop = case (Wk =:= d) of
                        true -> 'ldp-d-off';
                        false -> 'ldp-off'
                    end,
                    case ((not (R0 =:= R1)) andalso
                        (Off1 =:= al_wrap((Off0 - 8))) andalso
                        (Off1 >= -512) andalso
                        (Off1 =< 504) andalso
                        ((Off1 band 7) =:= 0)) of
                        true ->
                            xa_be_a64_restore_raw_pairs(
                                Wk,
                                al_cdr(al_cdr(Pairs)),
                                xa_be_a64_emit([Pop, R1, R0, 29, al_div(Off1, 8)], St)
                            );
                        false -> xa_be_a64_restore_raw_pairs(Wk, al_cdr(Pairs), xa_be_a64_emit_load_off(Wk, R0, 29, Off0, 17, St))
                    end;
                false -> xa_be_a64_restore_raw_pairs(Wk, al_cdr(Pairs), xa_be_a64_emit_load_off(Wk, R0, 29, Off0, 17, St))
            end
    end.

%% When `(prof-fid N)` is set, increment `xpc_N_c` and record entry `CNTVCT_EL0` counter in the frame.
xa_be_a64_emit_prof_entry(Fr, St) ->
    Fid = xa_be_a64_fr_prof_fid(Fr),
    case (Fid =:= nil orelse Fid =:= []) of
        true -> St;
        false ->
            Clbl = ("xpc_" ++ al_str(Fid) ++ "_c"),
            Poff = xa_be_a64_fr_prof_off(Fr),
            _Th1 = St,
            _Th2 = xa_be_a64_emit(['adr-lbl', 16, Clbl], _Th1),
            _Th3 = xa_be_a64_emit(['ldr-x', 17, 16, 0], _Th2),
            _Th4 = xa_be_a64_emit(['add-i', 17, 17, 1], _Th3),
            _Th5 = xa_be_a64_emit(['str-x', 17, 16, 0], _Th4),
            _Th6 = xa_be_a64_emit(['mrs-cntvct', 16], _Th5),
            xa_be_a64_emit_store_off(x, 16, 29, Poff, 17, _Th6)
    end.

%% When `(prof-fid N)` is set, add elapsed `CNTVCT_EL0` ticks since entry into `xpc_N_t`.
xa_be_a64_emit_prof_exit(Fr, St) ->
    Fid = xa_be_a64_fr_prof_fid(Fr),
    case (Fid =:= nil orelse Fid =:= []) of
        true -> St;
        false ->
            Tlbl = ("xpc_" ++ al_str(Fid) ++ "_t"),
            Poff = xa_be_a64_fr_prof_off(Fr),
            T0 = xa_be_a64_pick_gpr_temp(nil),
            _Th1 = St,
            _Th2 = xa_be_a64_emit(['sub-i', 31, 31, 16], _Th1),
            _Th3 = xa_be_a64_emit(['str-x', T0, 31, 0], _Th2),
            _Th4 = xa_be_a64_emit(['mrs-cntvct', 16], _Th3),
            _Th5 = xa_be_a64_emit_load_off(x, T0, 29, Poff, 17, _Th4),
            _Th6 = xa_be_a64_emit(['sub-r', 16, 16, T0], _Th5),
            _Th7 = xa_be_a64_emit(['adr-lbl', T0, Tlbl], _Th6),
            _Th8 = xa_be_a64_emit(['ldr-x', 17, T0, 0], _Th7),
            _Th9 = xa_be_a64_emit(['add-r', 16, 16, 17], _Th8),
            _Th10 = xa_be_a64_emit(['str-x', 16, T0, 0], _Th9),
            _Th11 = xa_be_a64_emit(['ldr-x', T0, 31, 0], _Th10),
            xa_be_a64_emit(['add-i', 31, 31, 16], _Th11)
    end.

%% Flatten string/symbol/list entry alias specs into assembly label names.
xa_be_a64_collect_entry_names(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            X = al_car(Xs),
            case is_list(X) of
                true -> xa_be_a64_collect_entry_names(al_cdr(Xs), al_cons(X, Acc));
                false -> case is_atom(X) of
                    true -> xa_be_a64_collect_entry_names(al_cdr(Xs), al_cons(al_str(X), Acc));
                    false -> case (is_list(X) andalso X =/= []) of
                        true -> case al_truthy(xa_air_proper_list_p(X)) of
                            true -> xa_be_a64_collect_entry_names(xa_append_fast(X, al_cdr(Xs)), Acc);
                            false -> xa_be_a64_collect_entry_names(al_cdr(Xs), Acc)
                        end;
                        false -> xa_be_a64_collect_entry_names(al_cdr(Xs), Acc)
                    end
                end
            end
    end.

%% Extract additional public entry labels declared via `(entry ...)` function attributes.
xa_be_a64_fn_entry_aliases(Attrs, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Attrs),
            case ((is_list(It) andalso It =/= []) andalso
                (al_str(al_car(It)) =:= "entry") andalso
                al_pairp(al_cdr(It))) of
                true -> xa_be_a64_fn_entry_aliases(al_cdr(Attrs), xa_be_a64_collect_entry_names(al_cdr(It), Acc));
                false -> xa_be_a64_fn_entry_aliases(al_cdr(Attrs), Acc)
            end
    end.

%% Emit label definitions for all extra function entry aliases.
xa_be_a64_emit_entry_aliases(Aliases, St) ->
    case (Aliases =:= nil orelse Aliases =:= []) of
        true -> St;
        false -> xa_be_a64_emit_entry_aliases(al_cdr(Aliases), xa_be_a64_emit([lbl, al_car(Aliases)], St))
    end.

%% Emit `sp -= nbytes` using imm12, shifted imm12 (`sub-i12`), 2-step 24-bit imm, or `imm64 + sub-ext` for large frames.
xa_be_a64_sub_sp(Nbytes, St) ->
    case (Nbytes =< 0) of
        true -> St;
        false -> case (Nbytes =< 4095) of
            true -> xa_be_a64_emit(['sub-i', 31, 31, Nbytes], St);
            false -> case ((Nbytes =< 16773120) andalso (al_mod(Nbytes, 4096) =:= 0)) of
                true -> xa_be_a64_emit(['sub-i12', 31, 31, al_div(Nbytes, 4096)], St);
                false -> case (Nbytes =< 16777215) of
                    true -> _Th1 = St,
                    _Th2 = xa_be_a64_emit(['sub-i12', 31, 31, al_div(Nbytes, 4096)], _Th1),
                    xa_be_a64_emit(['sub-i', 31, 31, (Nbytes band 4095)], _Th2);
                    false -> _Th1_1 = St,
                    _Th2_1 = xa_be_a64_emit_imm64(16, Nbytes, _Th1_1),
                    xa_be_a64_emit(['sub-ext', 31, 31, 16], _Th2_1)
                end
            end
        end
    end.

%% Emit a sandbox fuel decrement on `[x28 + 328]`, trapping to `rt_sandbox_fuel_err` when negative.
xa_be_a64_emit_sb_fuel(St) ->
    _Th1 = St,
    _Th2 = xa_be_a64_emit(['ldr-x', 16, 28, 328], _Th1),
    _Th3 = xa_be_a64_emit(['subs-i', 16, 16, 1], _Th2),
    _Th4 = xa_be_a64_emit(['str-x', 16, 28, 328], _Th3),
    xa_be_a64_emit([bcond, "lt", "rt_sandbox_fuel_err"], _Th4).

%% Emit the `[x28 + 504]` entry stack guard; frames larger than 4 KiB add `frame-bytes` to the limit
%% with unsigned-wrap trapping so a large `sub sp` cannot jump into or past a guard page.
xa_be_a64_emit_stack_guard(FrameBytes, St) ->
    case (FrameBytes =< 4096) of
        true ->
            _Th1 = St,
            _Th2 = xa_be_a64_emit(['ldr-x', 16, 28, 504], _Th1),
            _Th3 = xa_be_a64_emit(['cmp-sp', 31, 16], _Th2),
            xa_be_a64_emit([bcond, "ls", "rt_sb_stack_err"], _Th3);
        false ->
            Lr = xa_be_a64_new_lbl(".Lsg_", St),
            Lok = al_car(Lr),
            _Th1_1 = al_cdr(Lr),
            _Th2_1 = xa_be_a64_emit(['ldr-x', 16, 28, 504], _Th1_1),
            _Th3_1 = xa_be_a64_emit([cbz, 16, Lok], _Th2_1),
            _Th4 = xa_be_a64_emit_imm64(17, FrameBytes, _Th3_1),
            _Th5 = xa_be_a64_emit(['adds-r', 16, 16, 17], _Th4),
            _Th6 = xa_be_a64_emit([bcond, "cs", "rt_sb_stack_err"], _Th5),
            _Th7 = xa_be_a64_emit(['cmp-sp', 31, 16], _Th6),
            _Th8 = xa_be_a64_emit([bcond, "ls", "rt_sb_stack_err"], _Th7),
            xa_be_a64_emit([lbl, Lok], _Th8)
    end.

%% Emit counted-frame `[x29 - 8]` GC header, saved callee-saved root registers, and nil-initialized GC slots
%% using 16-byte-aligned `stp` pairs so `[x29 - 8]` pairs with slot 0 and any odd trailing root pairs with nil.
% local
xa_be_a64_save_counted_gc(SavedRoots, KRoots, NTot, St) ->
    case (KRoots =:= 0) of
        true -> case (NTot =:= 7) of
            true ->
                _Th1 = St,
                _Th2 = xa_be_a64_emit([movz, 16, 7, 0], _Th1),
                _Th3 = xa_be_a64_emit(['stp-off', 16, 16, 29, -2], _Th2),
                xa_be_a64_init_nil_slots(1, 7, _Th3);
            false ->
                _Th1_1 = St,
                _Th2_1 = xa_be_a64_emit_imm64(16, NTot, _Th1_1),
                _Th3_1 = xa_be_a64_emit([movz, 17, 7, 0], _Th2_1),
                _Th4 = xa_be_a64_emit(['stp-off', 17, 16, 29, -2], _Th3_1),
                xa_be_a64_init_nil_slots_reg(17, 1, NTot, _Th4)
        end;
        false -> Rid0 = xa_be_a64_gpr_id(al_car(SavedRoots)),
        S0 = begin
            _Th1_2 = St,
            _Th2_2 = xa_be_a64_emit_imm64(16, NTot, _Th1_2),
            xa_be_a64_emit(['stp-off', Rid0, 16, 29, -2], _Th2_2)
        end,
        Rem = al_cdr(SavedRoots),
        case ((KRoots band 1) =:= 1) of
            true ->
                S1 = xa_be_a64_save_regs_onto_gc(Rem, 1, S0),
                case (NTot =:= KRoots) of
                    true -> S1;
                    false ->
                        S2 = case (NTot =:= 7) of
                            true -> S1;
                            false -> xa_be_a64_emit([movz, 16, 7, 0], S1)
                        end,
                        xa_be_a64_init_nil_slots(KRoots, NTot, S2)
                end;
            false ->
                S1_1 = case (KRoots =:= 4) of
                    true ->
                        xa_be_a64_emit(
                            ['stp-off', xa_be_a64_gpr_id(al_car(al_cdr(Rem))), xa_be_a64_gpr_id(al_car(Rem)), 29, -4],
                            S0
                        );
                    false -> S0
                end,
                Rlast = case (KRoots =:= 4) of
                    true -> al_nth(2, Rem);
                    false -> al_car(Rem)
                end,
                _Th1_3 = case (NTot =:= 7) of
                    true -> S1_1;
                    false -> xa_be_a64_emit([movz, 16, 7, 0], S1_1)
                end,
                _Th2_3 = xa_be_a64_emit(['stp-off', 16, xa_be_a64_gpr_id(Rlast), 29, al_wrap((-2 - KRoots))], _Th1_3),
                xa_be_a64_init_nil_slots(al_wrap((KRoots + 1)), NTot, _Th2_3)
        end
    end.

%% Emit AArch64 function prologue: entry label(s), `[x28 + 504]` stack guard, optional sandbox fuel check,
%% counted/uncounted/frameless `stp x29, x30` setup, `[x29 - 8]` GC header, callee saves, and profiler hook.
%% A counted frame whose GC slot count the GC walkers could not scan fails the compile (`xa-frame-slots-check`).
xa_be_a64_emit_prologue_opts(FnLbl, Aliases, NoguardP, Fr, St) ->
    CountedP = xa_be_a64_fr_counted_p(Fr),
    FramelessP = xa_be_a64_fr_frameless_p(Fr),
    NTot = xa_be_a64_fr_n_tot(Fr),
    SavedRoots = xa_be_a64_fr_saved_roots(Fr),
    KRoots = xa_list_len(SavedRoots),
    TotBelow = xa_be_a64_fr_tot_below(Fr),
    SbP = case (not al_truthy(NoguardP)) of true -> xa_cmod_sandbox_p(al_nth(2, St)); false -> nil end,
    _SbFchk = case (al_truthy(SbP) andalso (TotBelow > 32768)) of
        true -> error("Sandbox frame size limit exceeded");
        false -> true
    end,
    _GcFchk = case al_truthy(CountedP) of
        true -> xa_frame_slots_check(NTot);
        false -> 0
    end,
    St0 = xa_be_a64_emit_entry_aliases(Aliases, xa_be_a64_emit([lbl, FnLbl], St)),
    St1a = case al_truthy(NoguardP) of
        true -> St0;
        false ->
            xa_be_a64_emit_stack_guard(
                case al_truthy(FramelessP) of
                    true -> 0;
                    false -> al_wrap((TotBelow + 16))
                end,
                St0
            )
    end,
    St1 = case al_truthy(SbP) of
        true -> xa_be_a64_emit_sb_fuel(St1a);
        false -> St1a
    end,
    case al_truthy(FramelessP) of
        true -> St1;
        false ->
            St2a = begin
                _Th1 = St1,
                _Th2 = xa_be_a64_emit(['stp-pre', 29, 30, 31, -2], _Th1),
                _Th3 = xa_be_a64_emit(['mov-rr', 29, 31], _Th2),
                xa_be_a64_sub_sp(TotBelow, _Th3)
            end,
            St3 = case al_truthy(CountedP) of
                true ->
                    _Th1_1 = St2a,
                    _Th2_1 = xa_be_a64_save_counted_gc(SavedRoots, KRoots, NTot, _Th1_1),
                    xa_be_a64_save_raw_pairs(x, xa_be_a64_fr_saved_rawsave(Fr), _Th2_1);
                false ->
                    AllX = xa_append_fast(xa_be_a64_fr_saved_raw_offs(Fr), xa_be_a64_fr_saved_rawsave(Fr)),
                    case ((is_list(AllX) andalso AllX =/= []) andalso
                        (al_cdr(al_car(AllX)) =:= -16) andalso
                        ((xa_list_len(AllX) band 1) =:= 1)) of
                        true ->
                            S2 = xa_be_a64_emit(['stp-off', xa_be_a64_gpr_id(al_car(al_car(AllX))), 31, 29, -2], St2a),
                            xa_be_a64_save_raw_pairs(x, al_cdr(AllX), S2);
                        false -> xa_be_a64_save_raw_pairs(x, AllX, xa_be_a64_emit(['stur-x', 31, 29, -8], St2a))
                    end
            end,
            _Th1_2 = St3,
            _Th2_2 = xa_be_a64_save_raw_pairs(d, xa_be_a64_fr_saved_fpsave(Fr), _Th1_2),
            xa_be_a64_emit_prof_entry(Fr, _Th2_2)
    end.

%% Restore callee-saved GC/raw/FP registers and tear down the AArch64 frame (`mov sp, x29; ldp x29, x30`).
xa_be_a64_emit_epilogue(Fr, St) ->
    case al_truthy(xa_be_a64_fr_frameless_p(Fr)) of
        true -> St;
        false ->
            GprPairs = xa_append_fast(
                case al_truthy(xa_be_a64_fr_counted_p(Fr)) of
                    true -> xa_be_a64_root_reg_offs(xa_be_a64_fr_saved_roots(Fr), 0, nil);
                    false -> xa_be_a64_fr_saved_raw_offs(Fr)
                end,
                xa_be_a64_fr_saved_rawsave(Fr)
            ),
            _Th1 = St,
            _Th2 = xa_be_a64_restore_raw_pairs(x, GprPairs, _Th1),
            _Th3 = xa_be_a64_restore_raw_pairs(d, xa_be_a64_fr_saved_fpsave(Fr), _Th2),
            _Th4 = xa_be_a64_emit(['mov-rr', 31, 29], _Th3),
            xa_be_a64_emit(['ldp-post', 29, 30, 31, 2], _Th4)
    end.

%% Bounds-check an overflow parameter/argument slot against the 1024-qword `[x28 + 512..]` buffer.
xa_be_a64_extra_arg_slot_ok_p(Eidx, Rk) ->
    Nq = case (Rk =:= simd) of
        true -> 2;
        false -> 1
    end,
    (al_wrap((Eidx + Nq)) =< 1024).

%% Split incoming parameters into AAPCS64 register parcopy pairs (8 GPR, 8 FPR) and `[x28 + 512..]` overflow loads.
xa_be_a64_entry_param_split(Params, Gidx, Fidx, Eidx, LocMap, Vmap, LiveM, Target, RegPairs, Extras) ->
    case (Params =:= nil orelse Params =:= []) of
        true ->
            case (Eidx > 1024) of
                true -> error(("A64 entry extra-args overflow: max 1024 qwords, got " ++ al_str(Eidx)));
                false -> [lists:reverse(RegPairs), lists:reverse(Extras), (Eidx > 0)]
            end;
        false ->
            P = al_car(Params),
            Pname = xa_air_v_param_name(P),
            Pty = xa_air_v_param_type(P),
            Rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(Pty)),
            FpOrSimd = ((Rk =:= fp) orelse (Rk =:= simd)),
            SimdP = (Rk =:= simd),
            Vh = xa_air_ra_vmap_get(Vmap, Pname),
            Vid = case (Vh =:= nil orelse Vh =:= []) of
                true -> -1;
                false -> Vh
            end,
            LiveP = ((Vid >= 0) andalso maps:is_key(Vid, LiveM)),
            LocRaw = case (not al_truthy(LiveP)) of
                true -> nil;
                false -> xa_be_a64_ra_loc(LocMap, Vid)
            end,
            Loc = case ((not (LocRaw =:= nil orelse LocRaw =:= [])) andalso
                al_truthy(SimdP) andalso
                al_truthy(xa_air_ra_raw_slot_p(LocRaw))) of
                true -> ['simd-slot', al_nth(1, LocRaw)];
                false -> LocRaw
            end,
            Targs = xa_air_ra_tgt_args(Target),
            Tfp = xa_air_ra_tgt_fp(Target),
            case al_truthy(FpOrSimd) of
                true -> case al_truthy(xa_air_int_fp_arg_reg_p(nil, Fidx)) of
                    true -> xa_be_a64_entry_param_split(
                        al_cdr(Params),
                        Gidx,
                        al_wrap((Fidx + 1)),
                        Eidx,
                        LocMap,
                        Vmap,
                        LiveM,
                        Target,
                        case (Loc =:= nil orelse Loc =:= []) of
                            true -> RegPairs;
                            false -> al_cons(al_cons(Loc, al_nth(Fidx, Tfp)), RegPairs)
                        end,
                        Extras
                    );
                    false -> NextEidx = al_wrap((Eidx + case al_truthy(SimdP) of
    true -> 2;
    false -> 1
end)),
                    case (not al_truthy(xa_be_a64_extra_arg_slot_ok_p(Eidx, Rk))) of
                        true -> error(("A64 entry extra-args overflow at slot " ++ al_str(Eidx)));
                        false ->
                            xa_be_a64_entry_param_split(
                                al_cdr(Params),
                                Gidx,
                                al_wrap((Fidx + 1)),
                                NextEidx,
                                LocMap,
                                Vmap,
                                LiveM,
                                Target,
                                RegPairs,
                                case (Loc =:= nil orelse Loc =:= []) of
                                    true -> Extras;
                                    false -> al_cons([Eidx, Rk, Loc], Extras)
                                end
                            )
                    end
                end;
                false -> case (Gidx < 8) of
                    true -> xa_be_a64_entry_param_split(
                        al_cdr(Params),
                        al_wrap((Gidx + 1)),
                        Fidx,
                        Eidx,
                        LocMap,
                        Vmap,
                        LiveM,
                        Target,
                        case (Loc =:= nil orelse Loc =:= []) of
                            true -> RegPairs;
                            false -> al_cons(al_cons(Loc, al_nth(Gidx, Targs)), RegPairs)
                        end,
                        Extras
                    );
                    false -> case (not al_truthy(xa_be_a64_extra_arg_slot_ok_p(Eidx, gpr))) of
                        true -> error(("A64 entry extra-args overflow at slot " ++ al_str(Eidx)));
                        false ->
                            xa_be_a64_entry_param_split(
                                al_cdr(Params),
                                al_wrap((Gidx + 1)),
                                Fidx,
                                al_wrap((Eidx + 1)),
                                LocMap,
                                Vmap,
                                LiveM,
                                Target,
                                RegPairs,
                                case (Loc =:= nil orelse Loc =:= []) of
                                    true -> Extras;
                                    false -> al_cons([Eidx, Rk, Loc], Extras)
                                end
                            )
                    end
                end
            end
    end.

%% Load each overflow parameter from `[x28 + 512 + 8*eidx]` into its allocated GPR, FPR, or stack slot.
xa_be_a64_load_extra_params_loop(Extras, Fr, St) ->
    case (Extras =:= nil orelse Extras =:= []) of
        true -> St;
        false ->
            It = al_car(Extras),
            Eidx = al_nth(0, It),
            Rk = al_nth(1, It),
            _Chk = case al_truthy(xa_be_a64_extra_arg_slot_ok_p(Eidx, Rk)) of
                true -> nil;
                false -> error(("A64 callee extra-args overflow at slot " ++ al_str(Eidx)))
            end,
            Xloc = xa_be_a64_resolve_loc_typed(al_nth(2, It), (Rk =:= simd), Fr),
            Off = al_wrap((512 + al_wrap((8 * Eidx)))),
            St1 = case (Rk =:= simd) of
                true -> case (al_car(Xloc) =:= fpr) of
                    true -> xa_be_a64_emit_load_off(q, al_cdr(Xloc), 28, Off, 17, St);
                    false ->
                        _Th1 = St,
                        _Th2 = xa_be_a64_emit_load_off(q, 30, 28, Off, 17, _Th1),
                        xa_be_a64_store_fpr(Xloc, 30, Fr, _Th2)
                end;
                false -> case (Rk =:= fp) of
                    true -> case (al_car(Xloc) =:= fpr) of
                        true -> xa_be_a64_emit_load_off(d, al_cdr(Xloc), 28, Off, 17, St);
                        false ->
                            _Th1_1 = St,
                            _Th2_1 = xa_be_a64_emit_load_off(x, 16, 28, Off, 17, _Th1_1),
                            xa_be_a64_store_gpr(Xloc, 16, _Th2_1)
                    end;
                    false -> case (al_car(Xloc) =:= gpr) of
                        true -> xa_be_a64_emit_load_off(x, al_cdr(Xloc), 28, Off, 17, St);
                        false -> _Th1_2 = St,
                        _Th2_2 = xa_be_a64_emit_load_off(x, 16, 28, Off, 17, _Th1_2),
                        xa_be_a64_store_gpr(Xloc, 16, _Th2_2)
                    end
                end
            end,
            xa_be_a64_load_extra_params_loop(al_cdr(Extras), Fr, St1)
    end.

%% Load overflow parameters (>8 GPR / >8 FPR) and clear `[x28 + 200]` (`extra-argc`) via XZR store.
xa_be_a64_load_extra_params(HasExtraP, Extras, Fr, St) ->
    case (not al_truthy(HasExtraP)) of
        true -> St;
        false ->
            _Th1 = St,
            _Th2 = xa_be_a64_load_extra_params_loop(Extras, Fr, _Th1),
            xa_be_a64_emit(['str-x', 31, 28, 200], _Th2)
    end.

%% Build entry parcopy pairs capturing closure-self from `x9` for live `l.clo.self` vregs.
xa_be_a64_clo_self_pairs(Vids, LocMap, LiveM, Acc) ->
    case (Vids =:= nil orelse Vids =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Vid = al_car(Vids),
            LiveP = maps:is_key(Vid, LiveM),
            Lh = case al_truthy(LiveP) of
                true -> xa_be_a64_ra_loc(LocMap, Vid);
                false -> nil
            end,
            xa_be_a64_clo_self_pairs(
                al_cdr(Vids),
                LocMap,
                LiveM,
                case (Lh =:= nil orelse Lh =:= []) of
                    true -> Acc;
                    false -> al_cons(al_cons(Lh, "x9"), Acc)
                end
            )
    end.

%% Resolve and emit cycle-free entry parameter and `x9` closure-self copies plus overflow parameter loads.
xa_be_a64_emit_entry_params(AirFn, RaRes, LocMap, Vmap, Fr, Target, CloSelfVids, St) ->
    case al_truthy(xa_air_int_fn_v2_p(AirFn)) of
        true -> xa_be_a64_emit_entry_params_v2(AirFn, RaRes, LocMap, Vmap, Fr, Target, CloSelfVids, St);
        false ->
            Params = xa_air_fn_params(AirFn),
            LiveM = xa_be_a64_fr_live_m(Fr),
            Sp = xa_be_a64_entry_param_split(Params, 0, 0, 0, LocMap, Vmap, LiveM, Target, nil, nil),
            CloPairs = xa_be_a64_clo_self_pairs(CloSelfVids, LocMap, LiveM, nil),
            RegPairs = xa_append_fast(al_nth(0, Sp), CloPairs),
            Extras = al_nth(1, Sp),
            HasExtraP = al_nth(2, Sp),
            Movs = xa_be_a64_resolve_parcopy_fast(RegPairs),
            case ((is_list(Movs) andalso Movs =/= []) andalso (al_car(Movs) =:= err)) of
                true -> error(("A64 entry parcopy error: " ++ al_nth(1, Movs)));
                false ->
                    St1 = xa_be_a64_emit_parcopy_movs(Movs, Fr, St),
                    xa_be_a64_load_extra_params(HasExtraP, Extras, Fr, St1)
            end
    end.

%% Dispatch AArch64 entry parameter emission, honoring Wave 4A-3 `"leaf-c-abi"` classifier plans in `data-map`.
xa_be_a64_emit_entry_params_dm(AirFn, RaRes, LocMap, Vmap, Fr, Target, CloSelfVids, DataMap, St) ->
    Plan = xa_be_leaf_c_abi_plan(DataMap),
    case (not (Plan =:= nil orelse Plan =:= [])) of
        true ->
            xa_be_a64_emit_entry_params_leaf_c_abi(
                AirFn,
                RaRes,
                LocMap,
                Vmap,
                Fr,
                Target,
                CloSelfVids,
                Plan,
                St
            );
        false -> xa_be_a64_emit_entry_params(AirFn, RaRes, LocMap, Vmap, Fr, Target, CloSelfVids, St)
    end.

%% Width wrapping on GPR
%% Narrow and sign- or zero-extend a GPR via `sbfm`/`ubfm`/`and-bm` for i8, i16, i32, and b1 widths.
xa_be_a64_wrap_reg_width(Reg, Wty, SignedP, St) ->
    case (Wty =:= "i8") of
        true -> xa_be_a64_emit(
            [
                case al_truthy(SignedP) of
                    true -> sbfm;
                    false -> ubfm
                end,
                Reg,
                Reg,
                0,
                7
            ],
            St
        );
        false -> case (Wty =:= "i16") of
            true -> xa_be_a64_emit(
                [
                    case al_truthy(SignedP) of
                        true -> sbfm;
                        false -> ubfm
                    end,
                    Reg,
                    Reg,
                    0,
                    15
                ],
                St
            );
            false -> case (Wty =:= "i32") of
                true -> xa_be_a64_emit(
                    [
                        case al_truthy(SignedP) of
                            true -> sbfm;
                            false -> ubfm
                        end,
                        Reg,
                        Reg,
                        0,
                        31
                    ],
                    St
                );
                false -> case (Wty =:= "b1") of
                    true -> xa_be_a64_emit(['and-bm', Reg, Reg, 0, 0], St);
                    false -> St
                end
            end
        end
    end.

%% Return `k` in `1..59` when fixnum `v` equals `2^k`, else `-1`.
% local
% -spec xa_be_a64_pow2_shift_loop(integer(), integer()) -> integer().
xa_be_a64_pow2_shift_loop(V, K) ->
    case (V =:= 1) of
        true -> K;
        false -> case (K >= 59) of
            true -> -1;
            false -> xa_be_a64_pow2_shift_loop((V bsr 1), al_wrap((K + 1)))
        end
    end.

%% Return exact shift count `k` in `1..59` when integer `c` is an exact power of two `2^k`, else `-1`.
% -spec xa_be_a64_imm_pow2_k(any()) -> integer().
xa_be_a64_imm_pow2_k(C) ->
    case (is_number(C) andalso
        (not is_float(C)) andalso
        (C >= 2) andalso
        (C =< 576460752303423488) andalso
        ((C band al_wrap((C - 1))) =:= 0)) of
        true -> xa_be_a64_pow2_shift_loop(C, 0);
        false -> -1
    end.

%% Emit a single-instruction ARMv8 strength-reduced multiply by `imm` (`0`, `±1`, `2^k`, `2^k+1`, `1-2^k`), or return nil.
% local
xa_be_a64_try_mul_imm(RD, Ra, Imm, St) ->
    case (Imm =:= 0) of
        true -> xa_be_a64_emit([movz, RD, 0, 0], St);
        false -> case (Imm =:= 1) of
            true -> case (RD =:= Ra) of
                true -> St;
                false -> xa_be_a64_emit(['mov-rr', RD, Ra], St)
            end;
            false -> case (Imm =:= -1) of
                true -> xa_be_a64_emit(['neg-r', RD, Ra], St);
                false -> K0 = xa_be_a64_imm_pow2_k(Imm),
                case (K0 > 0) of
                    true -> xa_be_a64_emit([ubfm, RD, Ra, al_wrap((64 - K0)), al_wrap((63 - K0))], St);
                    false ->
                        K1 = case (Imm > 2) of
                            true -> xa_be_a64_imm_pow2_k((Imm - 1));
                            false -> -1
                        end,
                        case (K1 > 0) of
                            true -> xa_be_a64_emit(['add-r-lsl', RD, Ra, Ra, K1], St);
                            false ->
                                K2 = case (Imm < -1) of
                                    true -> xa_be_a64_imm_pow2_k((1 - Imm));
                                    false -> -1
                                end,
                                case (K2 > 0) of
                                    true -> xa_be_a64_emit(['sub-r-lsl', RD, Ra, Ra, K2], St);
                                    false -> nil
                                end
                        end
                end
            end
        end
    end.

%% Emit 2-instruction 24-bit `add-i12 + add-i` / `sub-i12 + sub-i` when `|imm|` in `(65535, 16777215]` avoids 3-insn `movz+movk+add`.
% local
xa_be_a64_try_addsub24(Kind, RD, Ra, Imm, St) ->
    NegP = (Imm < 0),
    Mag = case al_truthy(NegP) of
        true -> (0 - Imm);
        false -> Imm
    end,
    case ((Mag > 65535) andalso (Mag =< 16777215) andalso (not (al_mod(Mag, 4096) =:= 0))) of
        true ->
            SubP = case (Kind =:= add) of
                true -> NegP;
                false -> (not al_truthy(NegP))
            end,
            Hi = al_div(Mag, 4096),
            Lo = al_mod(Mag, 4096),
            _Th1 = St,
            _Th2 = xa_be_a64_emit(
                [
                    case al_truthy(SubP) of
                        true -> 'sub-i12';
                        false -> 'add-i12'
                    end,
                    RD,
                    Ra,
                    Hi
                ],
                _Th1
            ),
            xa_be_a64_emit(
                [
                    case al_truthy(SubP) of
                        true -> 'sub-i';
                        false -> 'add-i'
                    end,
                    RD,
                    RD,
                    Lo
                ],
                _Th2
            );
        false -> nil
    end.

%% Helper for 3-address GPR ALU
%% Lower 3-address GPR ALU ops (`l.add/sub/mul/and/or/xor`), exploiting commuted immediates,
%% 12-bit/shifted/24-bit ADD/SUB immediates, 1-insn MUL strength reduction, and ARMv8 bitmask encodings.
xa_be_a64_emit_alu_gpr(RrOp, Kind, DstXloc, OpA, OpB, Dty, LocMap, Vmap, Fr, DataMap, St) ->
    SwapP = ((xa_air_v_op_tag(OpA) =:= 'imm-i') andalso
        (not (xa_air_v_op_tag(OpB) =:= 'imm-i')) andalso
        ((Kind =:= add) orelse
            (Kind =:= mul) orelse
            (Kind =:= 'and') orelse
            (Kind =:= 'or') orelse
            (Kind =:= 'xor'))),
    Lhs = case al_truthy(SwapP) of
        true -> OpB;
        false -> OpA
    end,
    Rhs = case al_truthy(SwapP) of
        true -> OpA;
        false -> OpB
    end,
    LVarP = (xa_air_v_op_tag(Lhs) =:= var),
    RVarP = (xa_air_v_op_tag(Rhs) =:= var),
    LXloc = case al_truthy(LVarP) of
        true -> xa_be_a64_vreg_loc(xa_air_v_op_arg1(Lhs), LocMap, Vmap, Fr);
        false -> nil
    end,
    RXloc = case al_truthy(RVarP) of
        true -> xa_be_a64_vreg_loc(xa_air_v_op_arg1(Rhs), LocMap, Vmap, Fr);
        false -> nil
    end,
    Dg = xa_be_a64_op_gpr_id(DstXloc),
    Lg = case al_truthy(LVarP) of
        true -> xa_be_a64_op_gpr_id(LXloc);
        false -> -1
    end,
    Rg = case al_truthy(RVarP) of
        true -> xa_be_a64_op_gpr_id(RXloc);
        false -> -1
    end,
    RImmP = (xa_air_v_op_tag(Rhs) =:= 'imm-i'),
    RImm = case al_truthy(RImmP) of
        true -> xa_air_v_op_arg1(Rhs);
        false -> 0
    end,
    IsAddsub = ((Kind =:= add) orelse (Kind =:= sub)),
    AsImm = case (not (al_truthy(RImmP) andalso al_truthy(IsAddsub))) of
        true -> nil;
        false -> case ((RImm >= 0) andalso (RImm =< 4095)) of
            true -> al_cons(case (Kind =:= add) of
    true -> 'add-i';
    false -> 'sub-i'
end, RImm);
            false -> case ((RImm < 0) andalso (RImm >= -4095)) of
                true -> al_cons(case (Kind =:= add) of
    true -> 'sub-i';
    false -> 'add-i'
end, (0 - RImm));
                false -> case ((RImm > 0) andalso (RImm =< 16773120) andalso (al_mod(RImm, 4096) =:= 0)) of
                    true -> al_cons(case (Kind =:= add) of
    true -> 'add-i12';
    false -> 'sub-i12'
end, al_div(RImm, 4096));
                    false -> case ((RImm < 0) andalso (RImm >= -16773120) andalso (al_mod((0 - RImm), 4096) =:= 0)) of
                        true -> al_cons(case (Kind =:= add) of
    true -> 'sub-i12';
    false -> 'add-i12'
end, al_div((0 - RImm), 4096));
                        false -> nil
                    end
                end
            end
        end
    end,
    Bm = case (al_truthy(RImmP) andalso ((Kind =:= 'and') orelse (Kind =:= 'or') orelse (Kind =:= 'xor'))) of
        true -> xa_be_a64_encode_bitmask(RImm);
        false -> nil
    end,
    RD = case (Dg >= 0) of
        true -> Dg;
        false -> 16
    end,
    case ((Kind =:= sub) andalso
        (xa_air_v_op_tag(Lhs) =:= 'imm-i') andalso
        (xa_air_v_op_arg1(Lhs) =:= 0)) of
        true -> Rb = case (Rg >= 0) of
            true -> Rg;
            false -> RD
        end,
        _Th1 = case (Rg >= 0) of
            true -> St;
            false -> xa_be_a64_load_op_gpr(Rhs, RD, LocMap, Vmap, Fr, nil, DataMap, St)
        end,
        _Th2 = xa_be_a64_emit(['neg-r', RD, Rb], _Th1),
        _Th3 = xa_be_a64_wrap_reg_width(RD, Dty, true, _Th2),
        xa_be_a64_store_gpr(DstXloc, RD, _Th3);
        false -> case ((Kind =:= 'xor') andalso al_truthy(RImmP) andalso (RImm =:= -1)) of
            true -> Ra = case (Lg >= 0) of
                true -> Lg;
                false -> 16
            end,
            _Th1_1 = case (Lg >= 0) of
                true -> St;
                false -> xa_be_a64_load_op_gpr(Lhs, Ra, LocMap, Vmap, Fr, nil, DataMap, St)
            end,
            _Th2_1 = xa_be_a64_emit(['mvn-r', RD, Ra], _Th1_1),
            _Th3_1 = xa_be_a64_wrap_reg_width(RD, Dty, true, _Th2_1),
            xa_be_a64_store_gpr(DstXloc, RD, _Th3_1);
            false -> case (al_truthy(IsAddsub) andalso
                al_truthy(RImmP) andalso
                (RImm =:= 0) andalso
                (not ((Dty =:= "i8") orelse (Dty =:= "i16") orelse (Dty =:= "i32") orelse (Dty =:= "b1")))) of
                true -> xa_be_a64_move_op_to_xloc(DstXloc, Lhs, LocMap, Vmap, Fr, nil, DataMap, St);
                false -> case (not (AsImm =:= nil orelse AsImm =:= [])) of
                    true -> Ra_1 = case (Lg >= 0) of
                        true -> Lg;
                        false -> 16
                    end,
                    _Th1_2 = case (Lg >= 0) of
                        true -> St;
                        false -> xa_be_a64_load_op_gpr(Lhs, Ra_1, LocMap, Vmap, Fr, nil, DataMap, St)
                    end,
                    _Th2_2 = xa_be_a64_emit([al_car(AsImm), RD, Ra_1, al_cdr(AsImm)], _Th1_2),
                    _Th3_2 = xa_be_a64_wrap_reg_width(RD, Dty, true, _Th2_2),
                    xa_be_a64_store_gpr(DstXloc, RD, _Th3_2);
                    false -> case (al_truthy(IsAddsub) andalso
                        al_truthy(RImmP) andalso
                        al_truthy(begin
                            Mag = case (RImm < 0) of
                                true -> (0 - RImm);
                                false -> RImm
                            end,
                            ((Mag >= 65536) andalso (Mag =< 16777215) andalso (not (al_mod(Mag, 4096) =:= 0)))
                        end)) of
                        true -> Ra_2 = case (Lg >= 0) of
                            true -> Lg;
                            false -> 16
                        end,
                        S0 = case (Lg >= 0) of
                            true -> St;
                            false -> xa_be_a64_load_op_gpr(Lhs, Ra_2, LocMap, Vmap, Fr, nil, DataMap, St)
                        end,
                        _Th1_3 = xa_be_a64_try_addsub24(Kind, RD, Ra_2, RImm, S0),
                        _Th2_3 = xa_be_a64_wrap_reg_width(RD, Dty, true, _Th1_3),
                        xa_be_a64_store_gpr(DstXloc, RD, _Th2_3);
                        false -> case ((Kind =:= mul) andalso al_truthy(RImmP) andalso (RImm =:= 0)) of
                            true -> _Th1_4 = St,
                            _Th2_4 = xa_be_a64_emit([movz, RD, 0, 0], _Th1_4),
                            _Th3_3 = xa_be_a64_wrap_reg_width(RD, Dty, true, _Th2_4),
                            xa_be_a64_store_gpr(DstXloc, RD, _Th3_3);
                            false -> case ((Kind =:= mul) andalso
                                al_truthy(RImmP) andalso
                                al_truthy(begin
                                    Ra_3 = case (Lg >= 0) of
                                        true -> Lg;
                                        false -> 16
                                    end,
                                    _Th1_5 = case (Lg >= 0) of
                                        true -> St;
                                        false -> xa_be_a64_load_op_gpr(Lhs, Ra_3, LocMap, Vmap, Fr, nil, DataMap, St)
                                    end,
                                    _Th2_5 = xa_be_a64_try_mul_imm(RD, Ra_3, RImm, _Th1_5),
                                    _Th3_4 = (_Th2_5 =:= nil orelse _Th2_5 =:= []),
                                    (not al_truthy(_Th3_4))
                                end)) of
                                true -> Ra_4 = case (Lg >= 0) of
                                    true -> Lg;
                                    false -> 16
                                end,
                                S0_1 = case (Lg >= 0) of
                                    true -> St;
                                    false -> xa_be_a64_load_op_gpr(Lhs, Ra_4, LocMap, Vmap, Fr, nil, DataMap, St)
                                end,
                                _Th1_6 = xa_be_a64_try_mul_imm(RD, Ra_4, RImm, S0_1),
                                _Th2_6 = xa_be_a64_wrap_reg_width(RD, Dty, true, _Th1_6),
                                xa_be_a64_store_gpr(DstXloc, RD, _Th2_6);
                                false -> case (not (Bm =:= nil orelse Bm =:= [])) of
                                    true -> Ra_5 = case (Lg >= 0) of
                                        true -> Lg;
                                        false -> 16
                                    end,
                                    BaseBm = case Kind of
                                        'and' -> 'and-bm';
                                        'or' -> 'orr-bm';
                                        _ -> 'eor-bm'
                                    end,
                                    BmOp = case (al_nth(0, Bm) =:= 1) of
                                        true -> BaseBm;
                                        false -> xa_be_a64_bm0_op(BaseBm)
                                    end,
                                    _Th1_7 = case (Lg >= 0) of
                                        true -> St;
                                        false -> xa_be_a64_load_op_gpr(Lhs, Ra_5, LocMap, Vmap, Fr, nil, DataMap, St)
                                    end,
                                    _Th2_7 = xa_be_a64_emit([BmOp, RD, Ra_5, al_nth(1, Bm), al_nth(2, Bm)], _Th1_7),
                                    _Th3_5 = xa_be_a64_wrap_reg_width(RD, Dty, true, _Th2_7),
                                    xa_be_a64_store_gpr(DstXloc, RD, _Th3_5);
                                    false -> case ((Lg >= 0) andalso (Rg >= 0)) of
                                        true -> _Th1_8 = St,
                                        _Th2_8 = xa_be_a64_emit([RrOp, RD, Lg, Rg], _Th1_8),
                                        _Th3_6 = xa_be_a64_wrap_reg_width(RD, Dty, true, _Th2_8),
                                        xa_be_a64_store_gpr(DstXloc, RD, _Th3_6);
                                        false -> case (Lg >= 0) of
                                            true -> _Th1_9 = St,
                                            _Th2_9 = xa_be_a64_load_op_gpr(Rhs, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_9),
                                            _Th3_7 = xa_be_a64_emit([RrOp, RD, Lg, 16], _Th2_9),
                                            _Th4 = xa_be_a64_wrap_reg_width(RD, Dty, true, _Th3_7),
                                            xa_be_a64_store_gpr(DstXloc, RD, _Th4);
                                            false -> case (Rg >= 0) of
                                                true -> _Th1_10 = St,
                                                _Th2_10 = xa_be_a64_load_op_gpr(Lhs, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_10),
                                                _Th3_8 = xa_be_a64_emit([RrOp, RD, 16, Rg], _Th2_10),
                                                _Th4_1 = xa_be_a64_wrap_reg_width(RD, Dty, true, _Th3_8),
                                                xa_be_a64_store_gpr(DstXloc, RD, _Th4_1);
                                                false -> _Th1_11 = St,
                                                _Th2_11 = xa_be_a64_load_op_gpr(Lhs, 17, LocMap, Vmap, Fr, nil, DataMap, _Th1_11),
                                                _Th3_9 = xa_be_a64_load_op_gpr(Rhs, 16, LocMap, Vmap, Fr, nil, DataMap, _Th2_11),
                                                _Th4_2 = xa_be_a64_emit([RrOp, RD, 17, 16], _Th3_9),
                                                _Th5 = xa_be_a64_wrap_reg_width(RD, Dty, true, _Th4_2),
                                                xa_be_a64_store_gpr(DstXloc, RD, _Th5)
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

%% Overflow & Carry arithmetic: sets res_dst and NZCV; optionally materializes flag_dst
xa_be_a64_emit_alu_ovf_core(OpKind, DRes, DFlag, MatFlagP, OpA, OpB, LocMap, Vmap, Fr, DataMap, St) ->
    Dg = xa_be_a64_op_gpr_id(DRes),
    Fg = case al_truthy(MatFlagP) of
        true -> xa_be_a64_op_gpr_id(DFlag);
        false -> 0
    end,
    IsMul = (OpKind =:= 'mul-ovf'),
    CommP = case (al_truthy(IsMul) orelse (OpKind =:= 'add-ovf') orelse (OpKind =:= 'add-c')) of
        true ->
            ((xa_air_v_op_tag(OpA) =:= 'imm-i') andalso (not (xa_air_v_op_tag(OpB) =:= 'imm-i')));
        false -> nil
    end,
    Lhs = case al_truthy(CommP) of
        true -> OpB;
        false -> OpA
    end,
    Rhs = case al_truthy(CommP) of
        true -> OpA;
        false -> OpB
    end,
    AVarP = (xa_air_v_op_tag(Lhs) =:= var),
    BVarP = (xa_air_v_op_tag(Rhs) =:= var),
    AXloc = case al_truthy(AVarP) of
        true -> xa_be_a64_vreg_loc(xa_air_v_op_arg1(Lhs), LocMap, Vmap, Fr);
        false -> nil
    end,
    BXloc = case al_truthy(BVarP) of
        true -> xa_be_a64_vreg_loc(xa_air_v_op_arg1(Rhs), LocMap, Vmap, Fr);
        false -> nil
    end,
    Ag = case al_truthy(AVarP) of
        true -> xa_be_a64_op_gpr_id(AXloc);
        false -> -1
    end,
    Bg = case al_truthy(BVarP) of
        true -> xa_be_a64_op_gpr_id(BXloc);
        false -> -1
    end,
    Cc = case OpKind of
        AlCase_1 when AlCase_1 =:= 'add-ovf'; AlCase_1 =:= 'sub-ovf' -> "vs";
        'add-c' -> "cs";
        'sub-c' -> "cc";
        _ -> "ne"
    end,
    case (not al_truthy(IsMul)) of
        true ->
            IsAdd = ((OpKind =:= 'add-ovf') orelse (OpKind =:= 'add-c')),
            IsOvf = ((OpKind =:= 'add-ovf') orelse (OpKind =:= 'sub-ovf')),
            BImmP = (xa_air_v_op_tag(Rhs) =:= 'imm-i'),
            BImm = case al_truthy(BImmP) of
                true -> xa_air_v_op_arg1(Rhs);
                false -> 0
            end,
            ImmPair = case (not al_truthy(BImmP)) of
                true -> nil;
                false -> case ((BImm >= 0) andalso (BImm =< 4095)) of
                    true -> al_cons(case al_truthy(IsAdd) of
    true -> 'adds-i';
    false -> 'subs-i'
end, BImm);
                    false -> case (al_truthy(IsOvf) andalso (BImm < 0) andalso (BImm >= -4095)) of
                        true -> al_cons(case (OpKind =:= 'add-ovf') of
    true -> 'subs-i';
    false -> 'adds-i'
end, (0 - BImm));
                        false -> case ((BImm > 0) andalso (BImm =< 16773120) andalso (al_mod(BImm, 4096) =:= 0)) of
                            true -> al_cons(case al_truthy(IsAdd) of
    true -> 'adds-i12';
    false -> 'subs-i12'
end, al_div(BImm, 4096));
                            false -> case (al_truthy(IsOvf) andalso
                                (BImm < 0) andalso
                                (BImm >= -16773120) andalso
                                (al_mod((0 - BImm), 4096) =:= 0)) of
                                true -> al_cons(case (OpKind =:= 'add-ovf') of
    true -> 'subs-i12';
    false -> 'adds-i12'
end, al_div((0 - BImm), 4096));
                                false -> nil
                            end
                        end
                    end
                end
            end,
            RrOp = case al_truthy(IsAdd) of
                true -> 'adds-r';
                false -> 'subs-r'
            end,
            RRes = case (Dg >= 0) of
                true -> Dg;
                false -> 16
            end,
            St1 = case (not (ImmPair =:= nil orelse ImmPair =:= [])) of
                true -> Ra = case (Ag >= 0) of
                    true -> Ag;
                    false -> 16
                end,
                _Th1 = case (Ag >= 0) of
                    true -> St;
                    false -> xa_be_a64_load_op_gpr(Lhs, Ra, LocMap, Vmap, Fr, nil, DataMap, St)
                end,
                xa_be_a64_emit([al_car(ImmPair), RRes, Ra, al_cdr(ImmPair)], _Th1);
                false -> case ((Ag >= 0) andalso (Bg >= 0)) of
                    true -> xa_be_a64_emit([RrOp, RRes, Ag, Bg], St);
                    false -> case (Ag >= 0) of
                        true -> _Th1_1 = St,
                        _Th2 = xa_be_a64_load_op_gpr(Rhs, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                        xa_be_a64_emit([RrOp, RRes, Ag, 16], _Th2);
                        false -> case (Bg >= 0) of
                            true -> _Th1_2 = St,
                            _Th2_1 = xa_be_a64_load_op_gpr(Lhs, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
                            xa_be_a64_emit([RrOp, RRes, 16, Bg], _Th2_1);
                            false -> _Th1_3 = St,
                            _Th2_2 = xa_be_a64_load_op_gpr(Lhs, 17, LocMap, Vmap, Fr, nil, DataMap, _Th1_3),
                            _Th3 = xa_be_a64_load_op_gpr(Rhs, 16, LocMap, Vmap, Fr, nil, DataMap, _Th2_2),
                            xa_be_a64_emit([RrOp, RRes, 17, 16], _Th3)
                        end
                    end
                end
            end,
            St2 = case (Dg < 0) of
                true -> xa_be_a64_store_gpr(DRes, RRes, St1);
                false -> St1
            end,
            St3 = case (not al_truthy(MatFlagP)) of
                true -> St2;
                false ->
                    RFlg = case (Fg >= 0) of
                        true -> Fg;
                        false -> 16
                    end,
                    _Th1_4 = St2,
                    _Th2_3 = xa_be_a64_emit([cset, RFlg, Cc], _Th1_4),
                    xa_be_a64_store_gpr(DFlag, RFlg, _Th2_3)
            end,
            al_cons(Cc, St3);
        false ->
            xa_be_a64_emit_mul_ovf_core(
                DRes,
                DFlag,
                MatFlagP,
                Dg,
                Fg,
                Lhs,
                Rhs,
                Ag,
                Bg,
                LocMap,
                Vmap,
                Fr,
                DataMap,
                St
            )
    end.

%% Reverse an AArch64 condition code for swapped comparison operands (`a < b` -> `b > a`), or nil if unknown.
xa_be_a64_swap_cc(Cc) ->
    case (Cc =:= "eq") of
        true -> "eq";
        false -> case (Cc =:= "ne") of
            true -> "ne";
            false -> case (Cc =:= "lt") of
                true -> "gt";
                false -> case (Cc =:= "gt") of
                    true -> "lt";
                    false -> case (Cc =:= "le") of
                        true -> "ge";
                        false -> case (Cc =:= "ge") of
                            true -> "le";
                            false -> case ((Cc =:= "lo") orelse (Cc =:= "cc")) of
                                true -> "hi";
                                false -> case (Cc =:= "hi") of
                                    true -> "lo";
                                    false -> case (Cc =:= "ls") of
                                        true -> "hs";
                                        false -> case ((Cc =:= "hs") orelse (Cc =:= "cs")) of
                                            true -> "ls";
                                            false -> nil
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

%% Check whether an integer immediate encodes directly in a single `cmp-i`/`cmn-i`/`cmp-i12`/`cmn-i12` instruction.
xa_be_a64_cmp_imm_fits_p(V) ->
    (is_number(V) andalso
        (not is_float(V)) andalso
        (((V >= -4095) andalso (V =< 4095)) orelse
            ((V >= -16773120) andalso
                (V =< 16773120) andalso
                (al_mod(case (V < 0) of
                    true -> (0 - V);
                    false -> V
                end, 4096) =:= 0)))).

%% Emit a single-instruction `cmp-i`/`cmn-i`/`cmp-i12`/`cmn-i12` comparing GPR `rn` with immediate `v`, or nil.
xa_be_a64_mk_cmp_imm(Rn, V) ->
    case ((V >= 0) andalso (V =< 4095)) of
        true -> ['cmp-i', Rn, V];
        false -> case ((V < 0) andalso (V >= -4095)) of
            true -> ['cmn-i', Rn, (0 - V)];
            false -> case ((V > 0) andalso (V =< 16773120) andalso (al_mod(V, 4096) =:= 0)) of
                true -> ['cmp-i12', Rn, al_div(V, 4096)];
                false -> case ((V < 0) andalso (V >= -16773120) andalso (al_mod((0 - V), 4096) =:= 0)) of
                    true -> ['cmn-i12', Rn, al_div((0 - V), 4096)];
                    false -> nil
                end
            end
        end
    end.

%% Emit comparison flags for `op-a0` vs `op-b0`, commuting an immediate LHS with swapped condition `cc0`.
xa_be_a64_emit_cmp_flags_cc(Cc0, Forbid, OpA0, OpB0, LocMap, Vmap, Fr, DataMap, St) ->
    AImm0 = case (xa_air_v_op_tag(OpA0) =:= 'imm-i') of
        true -> xa_air_v_op_arg1(OpA0);
        false -> nil
    end,
    SwapCc = case ((not (Cc0 =:= nil orelse Cc0 =:= [])) andalso
        (not (AImm0 =:= nil orelse AImm0 =:= [])) andalso
        al_truthy(xa_be_a64_cmp_imm_fits_p(AImm0)) andalso
        (xa_air_v_op_tag(OpB0) =:= var)) of
        true -> xa_be_a64_swap_cc(Cc0);
        false -> nil
    end,
    Cc = case (SwapCc =:= nil orelse SwapCc =:= []) of
        true -> Cc0;
        false -> SwapCc
    end,
    OpA = case (SwapCc =:= nil orelse SwapCc =:= []) of
        true -> OpA0;
        false -> OpB0
    end,
    OpB = case (SwapCc =:= nil orelse SwapCc =:= []) of
        true -> OpB0;
        false -> OpA0
    end,
    St1 = xa_be_a64_emit_cmp_flags(Forbid, OpA, OpB, LocMap, Vmap, Fr, DataMap, St),
    al_cons(Cc, St1).

%% Emit an integer comparison (`cmp-i`/`cmn-i`/`cmp-i12`/`cmn-i12`, or `cmp-r`) into NZCV flags without clobbering live vregs.
xa_be_a64_emit_cmp_flags(Forbid, OpA, OpB, LocMap, Vmap, Fr, DataMap, St) ->
    AVarP = (xa_air_v_op_tag(OpA) =:= var),
    BVarP = (xa_air_v_op_tag(OpB) =:= var),
    AXloc = case al_truthy(AVarP) of
        true -> xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpA), LocMap, Vmap, Fr);
        false -> nil
    end,
    BXloc = case al_truthy(BVarP) of
        true -> xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpB), LocMap, Vmap, Fr);
        false -> nil
    end,
    Ag = case al_truthy(AVarP) of
        true -> xa_be_a64_op_gpr_id(AXloc);
        false -> -1
    end,
    Bg = case al_truthy(BVarP) of
        true -> xa_be_a64_op_gpr_id(BXloc);
        false -> -1
    end,
    BImmP = (xa_air_v_op_tag(OpB) =:= 'imm-i'),
    BImm = case al_truthy(BImmP) of
        true -> xa_air_v_op_arg1(OpB);
        false -> 0
    end,
    CImm = case (al_truthy(BImmP) andalso is_number(BImm) andalso (not is_float(BImm))) of
        true ->
            xa_be_a64_mk_cmp_imm(
                case (Ag >= 0) of
                    true -> Ag;
                    false -> 16
                end,
                BImm
            );
        false -> nil
    end,
    case ((Ag >= 0) andalso (not (CImm =:= nil orelse CImm =:= []))) of
        true -> xa_be_a64_emit(CImm, St);
        false -> case ((Ag >= 0) andalso (Bg >= 0)) of
            true -> xa_be_a64_emit(['cmp-r', Ag, Bg], St);
            false -> case (Ag >= 0) of
                true -> _Th1 = St,
                _Th2 = xa_be_a64_load_op_gpr(OpB, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1),
                xa_be_a64_emit(['cmp-r', Ag, 16], _Th2);
                false -> case (not (CImm =:= nil orelse CImm =:= [])) of
                    true -> _Th1_1 = St,
                    _Th2_1 = xa_be_a64_load_op_gpr(OpA, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                    xa_be_a64_emit(CImm, _Th2_1);
                    false -> case (Bg >= 0) of
                        true -> _Th1_2 = St,
                        _Th2_2 = xa_be_a64_load_op_gpr(OpA, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
                        xa_be_a64_emit(['cmp-r', 16, Bg], _Th2_2);
                        false -> _Th1_3 = St,
                        _Th2_3 = xa_be_a64_load_op_gpr(OpA, 17, LocMap, Vmap, Fr, nil, DataMap, _Th1_3),
                        _Th3 = xa_be_a64_load_op_gpr(OpB, 16, LocMap, Vmap, Fr, nil, DataMap, _Th2_3),
                        xa_be_a64_emit(['cmp-r', 17, 16], _Th3)
                    end
                end
            end
        end
    end.

%% Emit an integer comparison and materialize a 0/1 boolean via `cset`.
xa_be_a64_emit_cmp_b1(Cc, DXloc, OpA, OpB, LocMap, Vmap, Fr, DataMap, St) ->
    Dg = xa_be_a64_op_gpr_id(DXloc),
    Cres = xa_be_a64_emit_cmp_flags_cc(
        Cc,
        case (Dg >= 0) of
            true -> [Dg];
            false -> nil
        end,
        OpA,
        OpB,
        LocMap,
        Vmap,
        Fr,
        DataMap,
        St
    ),
    EffCc = al_car(Cres),
    St1 = al_cdr(Cres),
    RD = case (Dg >= 0) of
        true -> Dg;
        false -> 16
    end,
    _Th1 = St1,
    _Th2 = xa_be_a64_emit([cset, RD, EffCc], _Th1),
    xa_be_a64_store_gpr(DXloc, RD, _Th2).

%% Lower shifts with direct GPR sources when no input width normalization is needed.
xa_be_a64_emit_shift(Skind, Dty, DstXloc, OpA, OpB, LocMap, Vmap, Fr, DataMap, St) ->
    Dg = xa_be_a64_op_gpr_id(DstXloc),
    RD = case (Dg >= 0) of
        true -> Dg;
        false -> 16
    end,
    IsShr = (Skind =:= "shr"),
    IsSar = (Skind =:= "sar"),
    Sub64Rshift = case (al_truthy(IsShr) orelse al_truthy(IsSar)) of
        true ->
            ((Dty =:= "i8") orelse (Dty =:= "i16") orelse (Dty =:= "i32"));
        false -> nil
    end,
    AVarP = (xa_air_v_op_tag(OpA) =:= var),
    BVarP = (xa_air_v_op_tag(OpB) =:= var),
    Ag = case al_truthy(AVarP) of
        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpA), LocMap, Vmap, Fr));
        false -> -1
    end,
    Bg = case al_truthy(BVarP) of
        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpB), LocMap, Vmap, Fr));
        false -> -1
    end,
    case (xa_air_v_op_tag(OpB) =:= 'imm-i') of
        true ->
            Cnt = al_mod(xa_air_v_op_arg1(OpB), 64),
            Direct = ((Ag >= 0) andalso (not al_truthy(Sub64Rshift)) andalso (Cnt > 0)),
            Ra = case al_truthy(Direct) of
                true -> Ag;
                false -> RD
            end,
            S0 = case al_truthy(Direct) of
                true -> St;
                false -> xa_be_a64_load_op_gpr(OpA, RD, LocMap, Vmap, Fr, nil, DataMap, St)
            end,
            S1 = case al_truthy(Sub64Rshift) of
                true -> xa_be_a64_wrap_reg_width(RD, Dty, IsSar, S0);
                false -> S0
            end,
            S2 = case (Cnt =:= 0) of
                true -> S1;
                false -> case (Skind =:= "shl") of
                    true -> xa_be_a64_emit([ubfm, RD, Ra, al_wrap((64 - Cnt)), al_wrap((63 - Cnt))], S1);
                    false -> case al_truthy(IsShr) of
                        true -> xa_be_a64_emit([ubfm, RD, Ra, Cnt, 63], S1);
                        false -> xa_be_a64_emit([sbfm, RD, Ra, Cnt, 63], S1)
                    end
                end
            end,
            _Th1 = S2,
            _Th2 = xa_be_a64_wrap_reg_width(RD, Dty, true, _Th1),
            xa_be_a64_store_gpr(DstXloc, RD, _Th2);
        false ->
            Vop = case (Skind =:= "shl") of
                true -> lslv;
                false -> case al_truthy(IsShr) of
                    true -> lsrv;
                    false -> asrv
                end
            end,
            Rb = case (Bg >= 0) of
                true -> Bg;
                false -> 17
            end,
            S0_1 = case (Bg < 0) of
                true -> xa_be_a64_load_op_gpr(OpB, 17, LocMap, Vmap, Fr, nil, DataMap, St);
                false -> St
            end,
            Ra_1 = case al_truthy(Sub64Rshift) of
                true -> 16;
                false -> case (Ag >= 0) of
                    true -> Ag;
                    false -> 16
                end
            end,
            S1_1 = case al_truthy(Sub64Rshift) of
                true -> _Th1_1 = S0_1,
                _Th2_1 = xa_be_a64_load_op_gpr(OpA, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                xa_be_a64_wrap_reg_width(16, Dty, IsSar, _Th2_1);
                false -> case (Ag < 0) of
                    true -> xa_be_a64_load_op_gpr(OpA, 16, LocMap, Vmap, Fr, nil, DataMap, S0_1);
                    false -> S0_1
                end
            end,
            S2_1 = begin
                _Th1_2 = S1_1,
                _Th2_2 = xa_be_a64_emit([Vop, RD, Ra_1, Rb], _Th1_2),
                xa_be_a64_wrap_reg_width(RD, Dty, true, _Th2_2)
            end,
            xa_be_a64_store_gpr(DstXloc, RD, S2_1)
    end.

%% Signed/unsigned div/rem (AArch64 sdiv handles INT64_MIN/-1 -> INT64_MIN directly; guards div0 unless `(attr nz t)`).
%% Uses 32-bit `udiv32` when `(attr u32 t)` proves both operands fit in [0, 2^32-1], and stages constant operands
%% in scratch `x16`/`x17` when `not rem-p` to avoid spilling live allocated GPRs.
xa_be_a64_emit_divrem(Opstr, D0Ty, DstXloc, OpA, OpB, Attrs, LocMap, Vmap, Fr, DataMap, St) ->
    SignedP = ((Opstr =:= "l.sdiv") orelse (Opstr =:= "l.srem")),
    RemP = ((Opstr =:= "l.srem") orelse (Opstr =:= "l.urem")),
    NzP = xa_be_a64_attr_flag_p(Attrs, "nz"),
    U32P = case (not al_truthy(SignedP)) of
        true ->
            case (not al_truthy(RemP)) of
                true ->
                    case (al_str(D0Ty) =:= "i64") of true -> xa_be_a64_attr_flag_p(Attrs, "u32"); false -> nil end;
                false -> nil
            end;
        false -> nil
    end,
    Wty = al_str(D0Ty),
    Sub64P = ((Wty =:= "i8") orelse (Wty =:= "i16") orelse (Wty =:= "i32")),
    Dg = xa_be_a64_op_gpr_id(DstXloc),
    Ag = case (xa_air_v_op_tag(OpA) =:= var) of
        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpA), LocMap, Vmap, Fr));
        false -> -1
    end,
    Bg = case (xa_air_v_op_tag(OpB) =:= var) of
        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpB), LocMap, Vmap, Fr));
        false -> -1
    end,
    AConstP = (xa_air_v_op_tag(OpA) =:= 'imm-i'),
    BConstP = (xa_air_v_op_tag(OpB) =:= 'imm-i'),
    Forb = begin
        F0 = case (Dg >= 0) of
            true -> [Dg];
            false -> nil
        end,
        F1 = case (Ag >= 0) of
            true -> al_cons(Ag, F0);
            false -> F0
        end,
        case (Bg >= 0) of
            true -> al_cons(Bg, F1);
            false -> F1
        end
    end,
    T0 = xa_be_a64_pick_gpr_temp(Forb),
    T1 = xa_be_a64_pick_gpr_temp(al_cons(T0, Forb)),
    Tmp0 = xa_be_a64_fr_tmp0(Fr),
    Tmp1 = xa_be_a64_fr_tmp1(Fr),
    UseS16A = case (not al_truthy(RemP)) of
        true ->
            case (not al_truthy(Sub64P)) of
                true ->
                    case (Ag < 0) of true -> AConstP; false -> nil end;
                false -> nil
            end;
        false -> nil
    end,
    UseS17B = case (not al_truthy(RemP)) of
        true ->
            case (not al_truthy(Sub64P)) of
                true ->
                    case (Bg < 0) of true -> BConstP; false -> nil end;
                false -> nil
            end;
        false -> nil
    end,
    Ra = case ((Ag >= 0) andalso (not al_truthy(Sub64P))) of
        true -> Ag;
        false -> case al_truthy(UseS16A) of
            true -> 16;
            false -> T0
        end
    end,
    Rb = case ((Bg >= 0) andalso (not al_truthy(Sub64P))) of
        true -> Bg;
        false -> case al_truthy(UseS17B) of
            true -> 17;
            false -> T1
        end
    end,
    SaveT0 = ((not (Ra =:= Ag)) andalso (not al_truthy(UseS16A))),
    SaveT1 = ((not (Rb =:= Bg)) andalso (not al_truthy(UseS17B))),
    LoadA = (not (Ra =:= Ag)),
    LoadB = (not (Rb =:= Bg)),
    RD = case (Dg >= 0) of
        true -> Dg;
        false -> 16
    end,
    S0 = case al_truthy(SaveT0) of
        true -> xa_be_a64_emit_store_off(x, Ra, 29, Tmp0, 17, St);
        false -> St
    end,
    S1 = case al_truthy(SaveT1) of
        true -> xa_be_a64_emit_store_off(x, Rb, 29, Tmp1, 17, S0);
        false -> S0
    end,
    S2 = case al_truthy(LoadA) of
        true ->
            _Th1 = S1,
            _Th2 = xa_be_a64_load_op_gpr(OpA, Ra, LocMap, Vmap, Fr, nil, DataMap, _Th1),
            xa_be_a64_wrap_reg_width(Ra, Wty, SignedP, _Th2);
        false -> S1
    end,
    S3 = case al_truthy(LoadB) of
        true ->
            _Th1_1 = S2,
            _Th2_1 = xa_be_a64_load_op_gpr(OpB, Rb, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
            xa_be_a64_wrap_reg_width(Rb, Wty, SignedP, _Th2_1);
        false -> S2
    end,
    DivOp = case al_truthy(SignedP) of
        true -> sdiv;
        false -> case al_truthy(U32P) of
            true -> udiv32;
            false -> udiv
        end
    end,
    S4 = case al_truthy(NzP) of
        true -> S3;
        false ->
            LzR = xa_be_a64_new_lbl(".La_divz_", S3),
            Ldivz = al_car(LzR),
            _Th1_2 = al_cdr(LzR),
            _Th2_2 = xa_be_a64_emit([cbz, Rb, Ldivz], _Th1_2),
            _Th3 = xa_be_a64_emit_cold([lbl, Ldivz], _Th2_2),
            xa_be_a64_emit_trap_call_cold("rt_div_zero", Fr, _Th3)
    end,
    S5 = case al_truthy(RemP) of
        true ->
            _Th1_3 = S4,
            _Th2_3 = xa_be_a64_emit([DivOp, 16, Ra, Rb], _Th1_3),
            xa_be_a64_emit([msub, RD, 16, Rb, Ra], _Th2_3);
        false -> xa_be_a64_emit([DivOp, RD, Ra, Rb], S4)
    end,
    S6 = xa_be_a64_wrap_reg_width(RD, Wty, true, S5),
    S7 = case (al_truthy(SaveT1) andalso (not (Rb =:= RD))) of
        true -> xa_be_a64_emit_load_off(x, Rb, 29, Tmp1, 17, S6);
        false -> S6
    end,
    S8 = case (al_truthy(SaveT0) andalso (not (Ra =:= RD))) of
        true -> xa_be_a64_emit_load_off(x, Ra, 29, Tmp0, 17, S7);
        false -> S7
    end,
    xa_be_a64_store_gpr(DstXloc, RD, S8).

%% Compute effective address (base + off) into `addr-reg` (never clobbers addr-reg before reading base/off)
xa_be_a64_emit_addr_add(AddrReg, OpBase, OpOff, LocMap, Vmap, Fr, DataMap, St) ->
    BVarP = (xa_air_v_op_tag(OpBase) =:= var),
    BXloc = case al_truthy(BVarP) of
        true -> xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpBase), LocMap, Vmap, Fr);
        false -> nil
    end,
    Bg = case al_truthy(BVarP) of
        true -> xa_be_a64_op_gpr_id(BXloc);
        false -> -1
    end,
    OffImmP = (xa_air_v_op_tag(OpOff) =:= 'imm-i'),
    ImmOff = case al_truthy(OffImmP) of
        true -> xa_air_v_op_arg1(OpOff);
        false -> 0
    end,
    case ((Bg >= 0) andalso al_truthy(OffImmP)) of
        true -> xa_be_a64_emit_add_off(
            AddrReg,
            Bg,
            ImmOff,
            case (AddrReg =:= 17) of
                true -> 16;
                false -> 17
            end,
            St
        );
        false -> case al_truthy(OffImmP) of
            true -> _Th1 = St,
            _Th2 = xa_be_a64_load_op_gpr(OpBase, AddrReg, LocMap, Vmap, Fr, nil, DataMap, _Th1),
            xa_be_a64_emit_add_off(
                AddrReg,
                AddrReg,
                ImmOff,
                case (AddrReg =:= 17) of
                    true -> 16;
                    false -> 17
                end,
                _Th2
            );
            false -> OVarP = (xa_air_v_op_tag(OpOff) =:= var),
            Og = case al_truthy(OVarP) of
                true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpOff), LocMap, Vmap, Fr));
                false -> -1
            end,
            case (al_truthy(OVarP) andalso (Og >= 0) andalso (not (Og =:= AddrReg))) of
                true -> _Th1_1 = St,
                _Th2_1 = xa_be_a64_load_op_gpr(OpBase, AddrReg, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                xa_be_a64_emit(['add-r', AddrReg, AddrReg, Og], _Th2_1);
                false -> case (not (AddrReg =:= 17)) of
                    true -> _Th1_2 = St,
                    _Th2_2 = xa_be_a64_load_op_gpr(OpOff, 17, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
                    _Th3 = xa_be_a64_load_op_gpr(OpBase, AddrReg, LocMap, Vmap, Fr, nil, DataMap, _Th2_2),
                    xa_be_a64_emit(['add-r', AddrReg, AddrReg, 17], _Th3);
                    false -> T0 = xa_be_a64_pick_gpr_temp(
                        case (Bg >= 0) of
                            true -> [AddrReg, Bg];
                            false -> [AddrReg]
                        end
                    ),
                    Tmp2 = xa_be_a64_fr_tmp2(Fr),
                    _Th1_3 = St,
                    _Th2_3 = xa_be_a64_emit_store_off(x, T0, 29, Tmp2, 17, _Th1_3),
                    _Th3_1 = xa_be_a64_load_op_gpr(OpOff, T0, LocMap, Vmap, Fr, nil, DataMap, _Th2_3),
                    _Th4 = xa_be_a64_load_op_gpr(OpBase, AddrReg, LocMap, Vmap, Fr, nil, DataMap, _Th3_1),
                    _Th5 = xa_be_a64_emit(['add-r', AddrReg, AddrReg, T0], _Th4),
                    xa_be_a64_emit_load_off(x, T0, 29, Tmp2, 17, _Th5)
                end
            end
        end
    end.

%% Load a typed value (f64/f32/b1/i8/i16/i32/i64/val) from `[base + disp]` with sign extension or b1 normalization.
xa_be_a64_load_from_mem(DstXloc, Ty, BaseReg, Disp, Fr, St) ->
    case (Ty =:= "f64") of
        true -> Dx = xa_be_a64_op_fpr_id(DstXloc),
        case (Dx >= 0) of
            true -> xa_be_a64_emit_load_off(d, Dx, BaseReg, Disp, 17, St);
            false ->
                _Th1 = St,
                _Th2 = xa_be_a64_emit_load_off(x, 16, BaseReg, Disp, 17, _Th1),
                xa_be_a64_store_gpr(DstXloc, 16, _Th2)
        end;
        false -> case (Ty =:= "f32") of
            true -> Dx_1 = xa_be_a64_op_fpr_id(DstXloc),
            case (Dx_1 >= 0) of
                true -> xa_be_a64_emit_load_off(s, Dx_1, BaseReg, Disp, 17, St);
                false ->
                    _Th1_1 = St,
                    _Th2_1 = xa_be_a64_emit_load_off(w, 16, BaseReg, Disp, 17, _Th1_1),
                    xa_be_a64_store_gpr(DstXloc, 16, _Th2_1)
            end;
            false -> case (Ty =:= "b1") of
                true -> Dg = xa_be_a64_op_gpr_id(DstXloc),
                Rd = case (Dg >= 0) of
                    true -> Dg;
                    false -> 16
                end,
                _Th1_2 = St,
                _Th2_2 = xa_be_a64_emit_load_off(b, Rd, BaseReg, Disp, 17, _Th1_2),
                _Th3 = xa_be_a64_emit(['cmp-i', Rd, 0], _Th2_2),
                _Th4 = xa_be_a64_emit([cset, Rd, "ne"], _Th3),
                xa_be_a64_store_gpr(DstXloc, Rd, _Th4);
                false -> case ((Ty =:= "i8") orelse (Ty =:= "i16") orelse (Ty =:= "i32")) of
                    true -> Dg_1 = xa_be_a64_op_gpr_id(DstXloc),
                    Rd_1 = case (Dg_1 >= 0) of
                        true -> Dg_1;
                        false -> 16
                    end,
                    Wk = case (Ty =:= "i8") of
                        true -> sb;
                        false -> case (Ty =:= "i16") of
                            true -> sh;
                            false -> sw
                        end
                    end,
                    _Th1_3 = St,
                    _Th2_3 = xa_be_a64_emit_load_off(Wk, Rd_1, BaseReg, Disp, 17, _Th1_3),
                    xa_be_a64_store_gpr(DstXloc, Rd_1, _Th2_3);
                    false -> Dg_2 = xa_be_a64_op_gpr_id(DstXloc),
                    Rd_2 = case (Dg_2 >= 0) of
                        true -> Dg_2;
                        false -> 16
                    end,
                    _Th1_4 = St,
                    _Th2_4 = xa_be_a64_emit_load_off(x, Rd_2, BaseReg, Disp, 17, _Th1_4),
                    xa_be_a64_store_gpr(DstXloc, Rd_2, _Th2_4)
                end
            end
        end
    end.

%% Verify one GPR id is a valid non-scratch register (`0..30` excluding `x16`/`x17`) for register-offset loads/stores.
xa_be_a64_reg_ok_p(R) ->
    ((R >= 0) andalso (R =< 30) andalso (not (R =:= 16)) andalso (not (R =:= 17))).

%% Emit one register-offset load `[base, idx, LSL #scale]` into `dst-xloc` (supporting GPR, FP, b1, and signed/unsigned widths).
xa_be_a64_emit_regoff_load(DstXloc, Mty, ZextP, Base, Idx, Sbit, Fr, St) ->
    case ((Mty =:= "f64") orelse (Mty =:= "f32")) of
        true -> Dx = xa_be_a64_op_fpr_id(DstXloc),
        Fop = case (Mty =:= "f64") of
            true -> 'ldr-rd';
            false -> 'ldr-rs'
        end,
        Gop = case (Mty =:= "f64") of
            true -> 'ldr-rx';
            false -> 'ldr-rw'
        end,
        case (Dx >= 0) of
            true -> xa_be_a64_emit([Fop, Dx, Base, Idx, Sbit], St);
            false ->
                _Th1 = St,
                _Th2 = xa_be_a64_emit([Gop, 16, Base, Idx, Sbit], _Th1),
                xa_be_a64_store_gpr(DstXloc, 16, _Th2)
        end;
        false -> case (Mty =:= "b1") of
            true -> Dg = xa_be_a64_op_gpr_id(DstXloc),
            Rd = case (Dg >= 0) of
                true -> Dg;
                false -> 16
            end,
            _Th1_1 = St,
            _Th2_1 = xa_be_a64_emit(['ldr-rb', Rd, Base, Idx, 0], _Th1_1),
            _Th3 = xa_be_a64_emit(['cmp-i', Rd, 0], _Th2_1),
            _Th4 = xa_be_a64_emit([cset, Rd, "ne"], _Th3),
            xa_be_a64_store_gpr(DstXloc, Rd, _Th4);
            false -> Dg_1 = xa_be_a64_op_gpr_id(DstXloc),
            Rd_1 = case (Dg_1 >= 0) of
                true -> Dg_1;
                false -> 16
            end,
            Lop = case (Mty =:= "i8") of
                true -> case al_truthy(ZextP) of
                    true -> 'ldr-rb';
                    false -> 'ldrsb-rx'
                end;
                false -> case (Mty =:= "i16") of
                    true -> case al_truthy(ZextP) of
                        true -> 'ldr-rh';
                        false -> 'ldrsh-rx'
                    end;
                    false -> case (Mty =:= "i32") of
                        true -> case al_truthy(ZextP) of
                            true -> 'ldr-rw';
                            false -> 'ldrsw-rx'
                        end;
                        false -> 'ldr-rx'
                    end
                end
            end,
            _Th1_2 = St,
            _Th2_2 = xa_be_a64_emit([Lop, Rd_1, Base, Idx, Sbit], _Th1_2),
            xa_be_a64_store_gpr(DstXloc, Rd_1, _Th2_2)
        end
    end.

%% Lower `l.load*`: emits zero-offset `ldar-*` for acquire/SC atomics, direct `[base + disp]`, register-offset `[base, off]`
%% (even when one of `base`/`off` is spilled, loading into `x16`), or general computed address.
xa_be_a64_emit_load_ex(DstXloc, Args, Dty, AtomP, ZextP, LocMap, Vmap, Fr, DataMap, St) ->
    HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
    Mty = al_str(case al_truthy(HasTy) of
    true -> xa_air_v_op_arg1(al_car(Args));
    false -> Dty
end),
    Rem = case al_truthy(HasTy) of
        true -> al_cdr(Args);
        false -> Args
    end,
    OpBase = al_nth(0, Rem),
    OpOff = al_nth(1, Rem),
    BVarP = (xa_air_v_op_tag(OpBase) =:= var),
    BXloc = case al_truthy(BVarP) of
        true -> xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpBase), LocMap, Vmap, Fr);
        false -> nil
    end,
    Bg = case al_truthy(BVarP) of
        true -> xa_be_a64_op_gpr_id(BXloc);
        false -> -1
    end,
    OffImmP = (xa_air_v_op_tag(OpOff) =:= 'imm-i'),
    OVarP = (xa_air_v_op_tag(OpOff) =:= var),
    Og = case al_truthy(OVarP) of
        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpOff), LocMap, Vmap, Fr));
        false -> -1
    end,
    case al_truthy(AtomP) of
        true -> Dg = xa_be_a64_op_gpr_id(DstXloc),
        Rd = case (Dg >= 0) of
            true -> Dg;
            false -> 16
        end,
        LdarOp = case ((Mty =:= "b1") orelse (Mty =:= "i8")) of
            true -> 'ldar-b';
            false -> case (Mty =:= "i16") of
                true -> 'ldar-h';
                false -> case ((Mty =:= "i32") orelse (Mty =:= "f32")) of
                    true -> 'ldar-w';
                    false -> 'ldar-x'
                end
            end
        end,
        S1 = begin
            _Th1 = St,
            _Th2 = xa_be_a64_emit_addr_add(16, OpBase, OpOff, LocMap, Vmap, Fr, DataMap, _Th1),
            xa_be_a64_emit([LdarOp, Rd, 16], _Th2)
        end,
        S2 = case (Mty =:= "b1") of
            true -> _Th1_1 = S1,
            _Th2_1 = xa_be_a64_emit(['cmp-i', Rd, 0], _Th1_1),
            xa_be_a64_emit([cset, Rd, "ne"], _Th2_1);
            false -> case ((not al_truthy(ZextP)) andalso ((Mty =:= "i8") orelse (Mty =:= "i16") orelse (Mty =:= "i32"))) of
                true -> xa_be_a64_wrap_reg_width(Rd, Mty, true, S1);
                false -> S1
            end
        end,
        xa_be_a64_store_gpr(DstXloc, Rd, S2);
        false -> case ((Bg >= 0) andalso al_truthy(OffImmP)) of
            true -> Disp = xa_air_v_op_arg1(OpOff),
            case (al_truthy(ZextP) andalso ((Mty =:= "i8") orelse (Mty =:= "i16") orelse (Mty =:= "i32"))) of
                true ->
                    Dg_1 = xa_be_a64_op_gpr_id(DstXloc),
                    Rd_1 = case (Dg_1 >= 0) of
                        true -> Dg_1;
                        false -> 16
                    end,
                    Wk = case (Mty =:= "i8") of
                        true -> b;
                        false -> case (Mty =:= "i16") of
                            true -> h;
                            false -> w
                        end
                    end,
                    _Th1_2 = St,
                    _Th2_2 = xa_be_a64_emit_load_off(Wk, Rd_1, Bg, Disp, 17, _Th1_2),
                    xa_be_a64_store_gpr(DstXloc, Rd_1, _Th2_2);
                false -> xa_be_a64_load_from_mem(DstXloc, Mty, Bg, Disp, Fr, St)
            end;
            false -> case al_truthy(OffImmP) of
                true -> Disp_1 = xa_air_v_op_arg1(OpOff),
                S1_1 = xa_be_a64_load_op_gpr(OpBase, 16, LocMap, Vmap, Fr, nil, DataMap, St),
                case (al_truthy(ZextP) andalso ((Mty =:= "i8") orelse (Mty =:= "i16") orelse (Mty =:= "i32"))) of
                    true ->
                        Dg_2 = xa_be_a64_op_gpr_id(DstXloc),
                        Rd_2 = case (Dg_2 >= 0) of
                            true -> Dg_2;
                            false -> 16
                        end,
                        Wk_1 = case (Mty =:= "i8") of
                            true -> b;
                            false -> case (Mty =:= "i16") of
                                true -> h;
                                false -> w
                            end
                        end,
                        _Th1_3 = S1_1,
                        _Th2_3 = xa_be_a64_emit_load_off(Wk_1, Rd_2, 16, Disp_1, 17, _Th1_3),
                        xa_be_a64_store_gpr(DstXloc, Rd_2, _Th2_3);
                    false -> xa_be_a64_load_from_mem(DstXloc, Mty, 16, Disp_1, Fr, S1_1)
                end;
                false -> case al_truthy(xa_be_a64_reg_off_regs_ok_p(Bg, Og)) of
                    true -> xa_be_a64_emit_regoff_load(DstXloc, Mty, ZextP, Bg, Og, 0, Fr, St);
                    false -> case al_truthy(xa_be_a64_reg_ok_p(Og)) of
                        true -> _Th1_4 = St,
                        _Th2_4 = xa_be_a64_load_op_gpr(OpBase, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_4),
                        xa_be_a64_emit_regoff_load(DstXloc, Mty, ZextP, 16, Og, 0, Fr, _Th2_4);
                        false -> case al_truthy(xa_be_a64_reg_ok_p(Bg)) of
                            true -> _Th1_5 = St,
                            _Th2_5 = xa_be_a64_load_op_gpr(OpOff, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_5),
                            xa_be_a64_emit_regoff_load(DstXloc, Mty, ZextP, Bg, 16, 0, Fr, _Th2_5);
                            false -> S1_2 = xa_be_a64_emit_addr_add(16, OpBase, OpOff, LocMap, Vmap, Fr, DataMap, St),
                            case (al_truthy(ZextP) andalso ((Mty =:= "i8") orelse (Mty =:= "i16") orelse (Mty =:= "i32"))) of
                                true ->
                                    Dg_3 = xa_be_a64_op_gpr_id(DstXloc),
                                    Rd_3 = case (Dg_3 >= 0) of
                                        true -> Dg_3;
                                        false -> 16
                                    end,
                                    Wk_2 = case (Mty =:= "i8") of
                                        true -> b;
                                        false -> case (Mty =:= "i16") of
                                            true -> h;
                                            false -> w
                                        end
                                    end,
                                    _Th1_6 = S1_2,
                                    _Th2_6 = xa_be_a64_emit_load_off(Wk_2, Rd_3, 16, 0, 17, _Th1_6),
                                    xa_be_a64_store_gpr(DstXloc, Rd_3, _Th2_6);
                                false -> xa_be_a64_load_from_mem(DstXloc, Mty, 16, 0, Fr, S1_2)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Lower `l.load*` without forced zero-extension via `xa-be-a64-emit-load-ex`.
xa_be_a64_emit_load(DstXloc, Args, Dty, AtomP, LocMap, Vmap, Fr, DataMap, St) ->
    xa_be_a64_emit_load_ex(DstXloc, Args, Dty, AtomP, nil, LocMap, Vmap, Fr, DataMap, St).

%% Load an operand into an FPR using `tmp-gpr` for constants, narrowing f64 immediates via `fcvt-sd` for f32.
xa_be_a64_load_op_fpr_typed_with_tmp(Op, Ety, Freg, TmpGpr, LocMap, Vmap, Fr, DataMap, St) ->
    St1 = xa_be_a64_load_op_fpr_with_tmp(Op, Freg, TmpGpr, LocMap, Vmap, Fr, DataMap, St),
    case ((Ety =:= "f32") andalso (not (xa_air_v_op_tag(Op) =:= var))) of
        true -> xa_be_a64_emit(['fcvt-sd', Freg, Freg], St1);
        false -> St1
    end.

%% Load an operand into an FPR with f32 immediate narrowing, using default scratch `x16`.
xa_be_a64_load_op_fpr_typed(Op, Ety, Freg, LocMap, Vmap, Fr, DataMap, St) ->
    xa_be_a64_load_op_fpr_typed_with_tmp(Op, Ety, Freg, 16, LocMap, Vmap, Fr, DataMap, St).

%% Store a typed value to `[base + disp]`, emitting `stlr-*` for release/SC atomics without clobbering `base`.
xa_be_a64_store_to_mem(Ty, BaseReg, Disp, OpVal, AtomP, LocMap, Vmap, Fr, DataMap, St) ->
    VVarP = (xa_air_v_op_tag(OpVal) =:= var),
    VXloc = case al_truthy(VVarP) of
        true -> xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpVal), LocMap, Vmap, Fr);
        false -> nil
    end,
    Vg = case al_truthy(VVarP) of
        true -> xa_be_a64_op_gpr_id(VXloc);
        false -> -1
    end,
    Vx = case al_truthy(VVarP) of
        true -> xa_be_a64_op_fpr_id(VXloc);
        false -> -1
    end,
    Ctmp = case (BaseReg =:= 16) of
        true -> 17;
        false -> 16
    end,
    case al_truthy(AtomP) of
        true -> Areg = case (BaseReg =:= 17) of
            true -> 16;
            false -> 17
        end,
        StlrOp = case ((Ty =:= "b1") orelse (Ty =:= "i8")) of
            true -> 'stlr-b';
            false -> case (Ty =:= "i16") of
                true -> 'stlr-h';
                false -> case ((Ty =:= "i32") orelse (Ty =:= "f32")) of
                    true -> 'stlr-w';
                    false -> 'stlr-x'
                end
            end
        end,
        PlainIntP = ((not (Ty =:= "b1")) andalso (not (Ty =:= "f32")) andalso (not (Ty =:= "f64"))),
        Imm0P = case al_truthy(PlainIntP) of
            true ->
                ((xa_air_v_op_tag(OpVal) =:= 'imm-i') andalso (xa_air_v_op_arg1(OpVal) =:= 0));
            false -> nil
        end,
        case (al_truthy(PlainIntP) andalso ((Vg >= 0) orelse al_truthy(Imm0P))) of
            true -> Vreg = case (Vg >= 0) of
                true -> Vg;
                false -> 31
            end,
            case (Disp =:= 0) of
                true -> xa_be_a64_emit([StlrOp, Vreg, BaseReg], St);
                false ->
                    _Th1 = St,
                    _Th2 = xa_be_a64_emit_add_off(
                        Areg,
                        BaseReg,
                        Disp,
                        case (Areg =:= 17) of
                            true -> 16;
                            false -> 17
                        end,
                        _Th1
                    ),
                    xa_be_a64_emit([StlrOp, Vreg, Areg], _Th2)
            end;
            false -> case (al_truthy(PlainIntP) andalso (Disp =:= 0)) of
                true -> Vreg_1 = case (BaseReg =:= 16) of
                    true -> 17;
                    false -> 16
                end,
                _Th1_1 = St,
                _Th2_1 = xa_be_a64_load_op_gpr(OpVal, Vreg_1, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                xa_be_a64_emit([StlrOp, Vreg_1, BaseReg], _Th2_1);
                false -> case (al_truthy(PlainIntP) andalso
                    (not (BaseReg =:= 16)) andalso
                    (not (BaseReg =:= 17)) andalso
                    (Disp >= -4095) andalso
                    (Disp =< 4095)) of
                    true -> _Th1_2 = St,
                    _Th2_2 = xa_be_a64_load_op_gpr(OpVal, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
                    _Th3 = xa_be_a64_emit_add_off(17, BaseReg, Disp, 17, _Th2_2),
                    xa_be_a64_emit([StlrOp, 16, 17], _Th3);
                    false -> T0 = xa_be_a64_pick_gpr_temp([BaseReg]),
                    Tmp1 = xa_be_a64_fr_tmp1(Fr),
                    S0 = xa_be_a64_emit_store_off(x, T0, 29, Tmp1, 17, St),
                    S1 = case (Ty =:= "f32") of
                        true -> _Th1_3 = S0,
                        _Th2_3 = xa_be_a64_load_op_fpr_typed_with_tmp(OpVal, "f32", 30, Ctmp, LocMap, Vmap, Fr, DataMap, _Th1_3),
                        xa_be_a64_emit(['fmov-xs', T0, 30], _Th2_3);
                        false -> case (Ty =:= "f64") of
                            true -> _Th1_4 = S0,
                            _Th2_4 = xa_be_a64_load_op_fpr_with_tmp(OpVal, 30, Ctmp, LocMap, Vmap, Fr, DataMap, _Th1_4),
                            xa_be_a64_emit(['fmov-xd', T0, 30], _Th2_4);
                            false -> xa_be_a64_load_op_gpr(OpVal, T0, LocMap, Vmap, Fr, nil, DataMap, S0)
                        end
                    end,
                    S2 = case (Ty =:= "b1") of
                        true ->
                            _Th1_5 = S1,
                            _Th2_5 = xa_be_a64_emit(['cmp-i', T0, 0], _Th1_5),
                            xa_be_a64_emit([cset, T0, "ne"], _Th2_5);
                        false -> S1
                    end,
                    _Th1_6 = S2,
                    _Th2_6 = xa_be_a64_emit_add_off(
                        Areg,
                        BaseReg,
                        Disp,
                        case (Areg =:= 17) of
                            true -> 16;
                            false -> 17
                        end,
                        _Th1_6
                    ),
                    _Th3_1 = xa_be_a64_emit([StlrOp, T0, Areg], _Th2_6),
                    xa_be_a64_emit_load_off(x, T0, 29, Tmp1, 17, _Th3_1)
                end
            end
        end;
        false -> case (Ty =:= "f64") of
            true -> case (Vx >= 0) of
                true ->
                    xa_be_a64_emit_store_off(
                        d,
                        Vx,
                        BaseReg,
                        Disp,
                        case (BaseReg =:= 17) of
                            true -> 16;
                            false -> 17
                        end,
                        St
                    );
                false ->
                    _Th1_7 = St,
                    _Th2_7 = xa_be_a64_load_op_fpr_with_tmp(OpVal, 30, Ctmp, LocMap, Vmap, Fr, DataMap, _Th1_7),
                    xa_be_a64_emit_store_off(
                        d,
                        30,
                        BaseReg,
                        Disp,
                        case (BaseReg =:= 17) of
                            true -> 16;
                            false -> 17
                        end,
                        _Th2_7
                    )
            end;
            false -> case (Ty =:= "f32") of
                true -> case (Vx >= 0) of
                    true ->
                        xa_be_a64_emit_store_off(
                            s,
                            Vx,
                            BaseReg,
                            Disp,
                            case (BaseReg =:= 17) of
                                true -> 16;
                                false -> 17
                            end,
                            St
                        );
                    false ->
                        _Th1_8 = St,
                        _Th2_8 = xa_be_a64_load_op_fpr_typed_with_tmp(OpVal, "f32", 30, Ctmp, LocMap, Vmap, Fr, DataMap, _Th1_8),
                        xa_be_a64_emit_store_off(
                            s,
                            30,
                            BaseReg,
                            Disp,
                            case (BaseReg =:= 17) of
                                true -> 16;
                                false -> 17
                            end,
                            _Th2_8
                        )
                end;
                false -> case (Ty =:= "b1") of
                    true -> Th = case (BaseReg =:= 17) of
                        true -> 16;
                        false -> 17
                    end,
                    case (not (BaseReg =:= 16)) of
                        true -> _Th1_9 = St,
                        _Th2_9 = xa_be_a64_load_op_gpr(OpVal, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_9),
                        _Th3_2 = xa_be_a64_emit(['cmp-i', 16, 0], _Th2_9),
                        _Th4 = xa_be_a64_emit([cset, 16, "ne"], _Th3_2),
                        xa_be_a64_emit_store_off(b, 16, BaseReg, Disp, 17, _Th4);
                        false -> case al_truthy(xa_be_a64_off_direct_p(Disp, 1)) of
                            true -> _Th1_10 = St,
                            _Th2_10 = xa_be_a64_load_op_gpr(OpVal, 17, LocMap, Vmap, Fr, nil, DataMap, _Th1_10),
                            _Th3_3 = xa_be_a64_emit(['cmp-i', 17, 0], _Th2_10),
                            _Th4_1 = xa_be_a64_emit([cset, 17, "ne"], _Th3_3),
                            xa_be_a64_emit_store_off(b, 17, BaseReg, Disp, 17, _Th4_1);
                            false -> T0_1 = xa_be_a64_pick_gpr_temp([BaseReg]),
                            Tmp1_1 = xa_be_a64_fr_tmp1(Fr),
                            _Th1_11 = St,
                            _Th2_11 = xa_be_a64_emit_store_off(x, T0_1, 29, Tmp1_1, 17, _Th1_11),
                            _Th3_4 = xa_be_a64_load_op_gpr(OpVal, T0_1, LocMap, Vmap, Fr, nil, DataMap, _Th2_11),
                            _Th4_2 = xa_be_a64_emit(['cmp-i', T0_1, 0], _Th3_4),
                            _Th5 = xa_be_a64_emit([cset, T0_1, "ne"], _Th4_2),
                            _Th6 = xa_be_a64_emit_store_off(b, T0_1, BaseReg, Disp, Th, _Th5),
                            xa_be_a64_emit_load_off(x, T0_1, 29, Tmp1_1, 17, _Th6)
                        end
                    end;
                    false -> Wk = case (Ty =:= "i8") of
                        true -> b;
                        false -> case (Ty =:= "i16") of
                            true -> h;
                            false -> case (Ty =:= "i32") of
                                true -> w;
                                false -> x
                            end
                        end
                    end,
                    Th_1 = case (BaseReg =:= 17) of
                        true -> 16;
                        false -> 17
                    end,
                    case (Vg >= 0) of
                        true -> xa_be_a64_emit_store_off(Wk, Vg, BaseReg, Disp, Th_1, St);
                        false -> case ((xa_air_v_op_tag(OpVal) =:= 'imm-i') andalso (xa_air_v_op_arg1(OpVal) =:= 0)) of
                            true -> xa_be_a64_emit_store_off(Wk, 31, BaseReg, Disp, Th_1, St);
                            false -> case (not (BaseReg =:= 16)) of
                                true -> _Th1_12 = St,
                                _Th2_12 = xa_be_a64_load_op_gpr(OpVal, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_12),
                                xa_be_a64_emit_store_off(Wk, 16, BaseReg, Disp, 17, _Th2_12);
                                false -> case al_truthy(xa_be_a64_off_direct_p(Disp, xa_be_a64_wk_scale(Wk))) of
                                    true -> _Th1_13 = St,
                                    _Th2_13 = xa_be_a64_load_op_gpr(OpVal, 17, LocMap, Vmap, Fr, nil, DataMap, _Th1_13),
                                    xa_be_a64_emit_store_off(Wk, 17, BaseReg, Disp, 17, _Th2_13);
                                    false -> T0_2 = xa_be_a64_pick_gpr_temp([BaseReg]),
                                    Tmp1_2 = xa_be_a64_fr_tmp1(Fr),
                                    _Th1_14 = St,
                                    _Th2_14 = xa_be_a64_emit_store_off(x, T0_2, 29, Tmp1_2, 17, _Th1_14),
                                    _Th3_5 = xa_be_a64_load_op_gpr(OpVal, T0_2, LocMap, Vmap, Fr, nil, DataMap, _Th2_14),
                                    _Th4_3 = xa_be_a64_emit_store_off(Wk, T0_2, BaseReg, Disp, Th_1, _Th3_5),
                                    xa_be_a64_emit_load_off(x, T0_2, 29, Tmp1_2, 17, _Th4_3)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Lower `l.store` / `l.store.vol` / `l.store.rel` / `l.store.sc` via direct `[base + disp]` or computed address in `x16`.
xa_be_a64_emit_store(Args, AtomP, LocMap, Vmap, Fr, DataMap, St) ->
    HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
    Rem = case al_truthy(HasTy) of
        true -> al_cdr(Args);
        false -> Args
    end,
    OpBase = al_nth(0, Rem),
    OpOff = al_nth(1, Rem),
    OpVal = al_nth(2, Rem),
    Mty = al_str(case al_truthy(HasTy) of
    true -> xa_air_v_op_arg1(al_car(Args));
    false -> case (xa_air_v_op_tag(OpVal) =:= var) of
        true -> case maps:is_key(xa_air_v_op_arg1(OpVal), Vmap) of
            true -> "val";
            false -> "i64"
        end;
        false -> "i64"
    end
end),
    BVarP = (xa_air_v_op_tag(OpBase) =:= var),
    BXloc = case al_truthy(BVarP) of
        true -> xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpBase), LocMap, Vmap, Fr);
        false -> nil
    end,
    Bg = case al_truthy(BVarP) of
        true -> xa_be_a64_op_gpr_id(BXloc);
        false -> -1
    end,
    OffImmP = (xa_air_v_op_tag(OpOff) =:= 'imm-i'),
    OVarP = (xa_air_v_op_tag(OpOff) =:= var),
    Og = case al_truthy(OVarP) of
        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpOff), LocMap, Vmap, Fr));
        false -> -1
    end,
    case ((Bg >= 0) andalso al_truthy(OffImmP) andalso (not al_truthy(AtomP))) of
        true -> xa_be_a64_store_to_mem(Mty, Bg, xa_air_v_op_arg1(OpOff), OpVal, nil, LocMap, Vmap, Fr, DataMap, St);
        false -> case (al_truthy(OffImmP) andalso (not al_truthy(AtomP))) of
            true -> _Th1 = St,
            _Th2 = xa_be_a64_load_op_gpr(OpBase, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1),
            xa_be_a64_store_to_mem(
                Mty,
                16,
                xa_air_v_op_arg1(OpOff),
                OpVal,
                nil,
                LocMap,
                Vmap,
                Fr,
                DataMap,
                _Th2
            );
            false -> case ((not al_truthy(AtomP)) andalso
                (not (Mty =:= "b1")) andalso
                (not (Mty =:= "f64")) andalso
                (not (Mty =:= "f32")) andalso
                (al_truthy(xa_be_a64_reg_ok_p(Bg)) orelse al_truthy(xa_be_a64_reg_ok_p(Og)))) of
                true -> VVarP = (xa_air_v_op_tag(OpVal) =:= var),
                Vg = case al_truthy(VVarP) of
                    true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpVal), LocMap, Vmap, Fr));
                    false -> -1
                end,
                ZP = ((xa_air_v_op_tag(OpVal) =:= 'imm-i') andalso (xa_air_v_op_arg1(OpVal) =:= 0)),
                Sop = case (Mty =:= "i8") of
                    true -> 'str-rb';
                    false -> case (Mty =:= "i16") of
                        true -> 'str-rh';
                        false -> case (Mty =:= "i32") of
                            true -> 'str-rw';
                            false -> 'str-rx'
                        end
                    end
                end,
                case al_truthy(xa_be_a64_reg_off_regs_ok_p(Bg, Og)) of
                    true -> case (Vg >= 0) of
                        true -> xa_be_a64_emit([Sop, Vg, Bg, Og, 0], St);
                        false -> case al_truthy(ZP) of
                            true -> xa_be_a64_emit([Sop, 31, Bg, Og, 0], St);
                            false -> _Th1_1 = St,
                            _Th2_1 = xa_be_a64_load_op_gpr(OpVal, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                            xa_be_a64_emit([Sop, 16, Bg, Og, 0], _Th2_1)
                        end
                    end;
                    false -> case (al_truthy(xa_be_a64_reg_ok_p(Og)) andalso
                        (al_truthy(xa_be_a64_reg_ok_p(Vg)) orelse al_truthy(ZP))) of
                        true -> _Th1_2 = St,
                        _Th2_2 = xa_be_a64_load_op_gpr(OpBase, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
                        xa_be_a64_emit(
                            [
                                Sop,
                                case al_truthy(ZP) of
                                    true -> 31;
                                    false -> Vg
                                end,
                                16,
                                Og,
                                0
                            ],
                            _Th2_2
                        );
                        false -> case (al_truthy(xa_be_a64_reg_ok_p(Bg)) andalso
                            (al_truthy(xa_be_a64_reg_ok_p(Vg)) orelse al_truthy(ZP))) of
                            true -> _Th1_3 = St,
                            _Th2_3 = xa_be_a64_load_op_gpr(OpOff, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_3),
                            xa_be_a64_emit(
                                [
                                    Sop,
                                    case al_truthy(ZP) of
                                        true -> 31;
                                        false -> Vg
                                    end,
                                    Bg,
                                    16,
                                    0
                                ],
                                _Th2_3
                            );
                            false -> _Th1_4 = St,
                            _Th2_4 = xa_be_a64_emit_addr_add(16, OpBase, OpOff, LocMap, Vmap, Fr, DataMap, _Th1_4),
                            xa_be_a64_store_to_mem(Mty, 16, 0, OpVal, nil, LocMap, Vmap, Fr, DataMap, _Th2_4)
                        end
                    end
                end;
                false -> _Th1_5 = St,
                _Th2_5 = xa_be_a64_emit_addr_add(16, OpBase, OpOff, LocMap, Vmap, Fr, DataMap, _Th1_5),
                xa_be_a64_store_to_mem(Mty, 16, 0, OpVal, AtomP, LocMap, Vmap, Fr, DataMap, _Th2_5)
            end
        end
    end.

%% Compute indexed byte address `base + idx * scale + disp` into `areg` without clobbering live vregs.
xa_be_a64_emit_idx_addr(Areg, OpBase, OpIdx, OpSc, OpDisp, LocMap, Vmap, Fr, DataMap, St) ->
    BVarP = (xa_air_v_op_tag(OpBase) =:= var),
    Bg = case al_truthy(BVarP) of
        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpBase), LocMap, Vmap, Fr));
        false -> -1
    end,
    Ig = case (xa_air_v_op_tag(OpIdx) =:= var) of
        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpIdx), LocMap, Vmap, Fr));
        false -> -1
    end,
    ScVarP = ((not (OpSc =:= nil orelse OpSc =:= [])) andalso (xa_air_v_op_tag(OpSc) =:= var)),
    Sg = case al_truthy(ScVarP) of
        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpSc), LocMap, Vmap, Fr));
        false -> -1
    end,
    DispVarP = ((not (OpDisp =:= nil orelse OpDisp =:= [])) andalso (xa_air_v_op_tag(OpDisp) =:= var)),
    Dg = case al_truthy(DispVarP) of
        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpDisp), LocMap, Vmap, Fr));
        false -> -1
    end,
    ScImmP = ((not (OpSc =:= nil orelse OpSc =:= [])) andalso (xa_air_v_op_tag(OpSc) =:= 'imm-i')),
    ScVal = case (OpSc =:= nil orelse OpSc =:= []) of
        true -> 8;
        false -> case al_truthy(ScImmP) of
            true -> xa_air_v_op_arg1(OpSc);
            false -> -1
        end
    end,
    DispImmP = ((OpDisp =:= nil orelse OpDisp =:= []) orelse (xa_air_v_op_tag(OpDisp) =:= 'imm-i')),
    DispVal = case ((not (OpDisp =:= nil orelse OpDisp =:= [])) andalso al_truthy(DispImmP)) of
        true -> xa_air_v_op_arg1(OpDisp);
        false -> 0
    end,
    Sh = case (ScVal =:= 1) of
        true -> 0;
        false -> case (ScVal =:= 2) of
            true -> 1;
            false -> case (ScVal =:= 4) of
                true -> 2;
                false -> case (ScVal =:= 8) of
                    true -> 3;
                    false -> -1
                end
            end
        end
    end,
    case ((not (Areg =:= 17)) andalso al_truthy(DispImmP) andalso (Sh >= 0)) of
        true ->
            Ri = case ((Ig >= 0) andalso (not (Ig =:= Areg))) of
                true -> Ig;
                false -> 17
            end,
            S0 = case (Ri =:= 17) of
                true -> xa_be_a64_load_op_gpr(OpIdx, 17, LocMap, Vmap, Fr, nil, DataMap, St);
                false -> St
            end,
            Rb = case ((Bg >= 0) andalso (not (Bg =:= Areg))) of
                true -> Bg;
                false -> Areg
            end,
            S1 = case (Rb =:= Areg) of
                true -> xa_be_a64_load_op_gpr(OpBase, Areg, LocMap, Vmap, Fr, nil, DataMap, S0);
                false -> S0
            end,
            S2 = case (Sh =:= 0) of
                true -> xa_be_a64_emit(['add-r', Areg, Rb, Ri], S1);
                false -> xa_be_a64_emit(['add-r-lsl', Areg, Rb, Ri, Sh], S1)
            end,
            case (not (DispVal =:= 0)) of
                true -> xa_be_a64_emit_add_off(Areg, Areg, DispVal, 17, S2);
                false -> S2
            end;
        false ->
            Forb0 = case (Bg >= 0) of
                true -> [Areg, Bg];
                false -> [Areg]
            end,
            Forb1 = case (Sg >= 0) of
                true -> al_cons(Sg, Forb0);
                false -> Forb0
            end,
            Forb = case (Dg >= 0) of
                true -> al_cons(Dg, Forb1);
                false -> Forb1
            end,
            T0 = xa_be_a64_pick_gpr_temp(Forb),
            Tmp1 = xa_be_a64_fr_tmp1(Fr),
            S0_1 = xa_be_a64_emit_store_off(x, T0, 29, Tmp1, 17, St),
            S1_1 = xa_be_a64_load_op_gpr(OpIdx, T0, LocMap, Vmap, Fr, nil, DataMap, S0_1),
            S2_1 = case (ScVal =:= 1) of
                true -> S1_1;
                false -> case (ScVal =:= 2) of
                    true -> xa_be_a64_emit([ubfm, T0, T0, 63, 62], S1_1);
                    false -> case (ScVal =:= 4) of
                        true -> xa_be_a64_emit([ubfm, T0, T0, 62, 61], S1_1);
                        false -> case (ScVal =:= 8) of
                            true -> xa_be_a64_emit([ubfm, T0, T0, 61, 60], S1_1);
                            false -> case (ScVal >= 0) of
                                true -> _Th1 = S1_1,
                                _Th2 = xa_be_a64_emit_imm64(17, ScVal, _Th1),
                                xa_be_a64_emit([mul, T0, T0, 17], _Th2);
                                false -> _Th1_1 = S1_1,
                                _Th2_1 = xa_be_a64_load_op_gpr(OpSc, 17, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                                xa_be_a64_emit([mul, T0, T0, 17], _Th2_1)
                            end
                        end
                    end
                end
            end,
            S3 = case ((not (OpDisp =:= nil orelse OpDisp =:= [])) andalso (not al_truthy(DispImmP))) of
                true ->
                    _Th1_2 = S2_1,
                    _Th2_2 = xa_be_a64_load_op_gpr(OpDisp, 17, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
                    xa_be_a64_emit(['add-r', T0, T0, 17], _Th2_2);
                false -> S2_1
            end,
            S4 = begin
                _Th1_3 = S3,
                _Th2_3 = xa_be_a64_load_op_gpr(OpBase, Areg, LocMap, Vmap, Fr, nil, DataMap, _Th1_3),
                xa_be_a64_emit(['add-r', Areg, Areg, T0], _Th2_3)
            end,
            S5 = case (al_truthy(DispImmP) andalso (not (DispVal =:= 0))) of
                true -> xa_be_a64_emit_add_off(Areg, Areg, DispVal, 17, S4);
                false -> S4
            end,
            xa_be_a64_emit_load_off(x, T0, 29, Tmp1, 17, S5)
    end.

%% Test whether an optional indexed-memory displacement operand is absent or immediate zero.
xa_be_a64_zero_disp_p(OpDisp) ->
    ((OpDisp =:= nil orelse OpDisp =:= []) orelse
        ((xa_air_v_op_tag(OpDisp) =:= 'imm-i') andalso (xa_air_v_op_arg1(OpDisp) =:= 0))).

%% Extract an i32-bounded immediate displacement for indexed addressing, or nil if dynamic.
xa_be_a64_disp_imm(OpDisp) ->
    case (OpDisp =:= nil orelse OpDisp =:= []) of
        true -> 0;
        false -> case ((xa_air_v_op_tag(OpDisp) =:= 'imm-i') andalso
            al_truthy(xa_be_a64_i32_fits(xa_air_v_op_arg1(OpDisp)))) of
            true -> xa_air_v_op_arg1(OpDisp);
            false -> nil
        end
    end.

%% Extract an immediate index scale factor (defaulting to 8 when omitted), or -1 if dynamic.
xa_be_a64_imm_scale(OpSc) ->
    case (OpSc =:= nil orelse OpSc =:= []) of
        true -> 8;
        false -> case (xa_air_v_op_tag(OpSc) =:= 'imm-i') of
            true -> xa_air_v_op_arg1(OpSc);
            false -> -1
        end
    end.

%% Verify base and index GPRs are valid non-scratch registers (0..30 excluding x16/x17) for register-offset loads/stores.
xa_be_a64_reg_off_regs_ok_p(Bg, Ig) ->
    ((Bg >= 0) andalso
        (Bg =< 30) andalso
        (not (Bg =:= 16)) andalso
        (not (Bg =:= 17)) andalso
        (Ig >= 0) andalso
        (Ig =< 30) andalso
        (not (Ig =:= 16)) andalso
        (not (Ig =:= 17))).

%% Return the natural byte width (1, 2, 4, or 8) of an AIR scalar memory type.
xa_be_a64_mty_access_size(Mty) ->
    case ((Mty =:= "f64") orelse (Mty =:= "i64") orelse (Mty =:= "val") orelse (Mty =:= "ptr")) of
        true -> 8;
        false -> case ((Mty =:= "f32") orelse (Mty =:= "i32")) of
            true -> 4;
            false -> case (Mty =:= "i16") of
                true -> 2;
                false -> case ((Mty =:= "i8") orelse (Mty =:= "b1")) of
                    true -> 1;
                    false -> 8
                end
            end
        end
    end.

%% Lower `l.loadx` using native AArch64 `[Xn, Xm, LSL #scale]` register-offset loads when scale is 1 or access-size,
%% including when either `base` or `idx` is spilled (loaded into `x16` without `tmp1` spill/reload).
xa_be_a64_emit_loadx_ex(DstXloc, Args, Dty, ZextP, LocMap, Vmap, Fr, DataMap, St) ->
    HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
    Mty = al_str(case al_truthy(HasTy) of
    true -> xa_air_v_op_arg1(al_car(Args));
    false -> Dty
end),
    Rem = case al_truthy(HasTy) of
        true -> al_cdr(Args);
        false -> Args
    end,
    OpBase = al_nth(0, Rem),
    OpIdx = al_nth(1, Rem),
    Nrem = xa_list_len(Rem),
    OpSc = case (Nrem >= 3) of
        true -> al_nth(2, Rem);
        false -> nil
    end,
    OpDisp = case (Nrem >= 4) of
        true -> al_nth(3, Rem);
        false -> nil
    end,
    Bg = case (xa_air_v_op_tag(OpBase) =:= var) of
        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpBase), LocMap, Vmap, Fr));
        false -> -1
    end,
    Ig = case (xa_air_v_op_tag(OpIdx) =:= var) of
        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpIdx), LocMap, Vmap, Fr));
        false -> -1
    end,
    ScVal = xa_be_a64_imm_scale(OpSc),
    Asz = xa_be_a64_mty_access_size(Mty),
    DispVal = xa_be_a64_disp_imm(OpDisp),
    ScOk = ((not (DispVal =:= nil orelse DispVal =:= [])) andalso ((ScVal =:= 1) orelse (ScVal =:= Asz))),
    Sbit = case (ScVal =:= 1) of
        true -> 0;
        false -> 1
    end,
    case (al_truthy(ScOk) andalso al_truthy(xa_be_a64_reg_off_regs_ok_p(Bg, Ig))) of
        true -> HasDisp = (not (DispVal =:= 0)),
        Base = case al_truthy(HasDisp) of
            true -> 16;
            false -> Bg
        end,
        St0 = case al_truthy(HasDisp) of
            true -> xa_be_a64_emit_add_off(16, Bg, DispVal, 17, St);
            false -> St
        end,
        xa_be_a64_emit_regoff_load(DstXloc, Mty, ZextP, Base, Ig, Sbit, Fr, St0);
        false -> case (al_truthy(ScOk) andalso al_truthy(xa_be_a64_reg_ok_p(Ig))) of
            true -> St0_1 = xa_be_a64_load_op_gpr(OpBase, 16, LocMap, Vmap, Fr, nil, DataMap, St),
            St1 = case (not (DispVal =:= 0)) of
                true -> xa_be_a64_emit_add_off(16, 16, DispVal, 17, St0_1);
                false -> St0_1
            end,
            xa_be_a64_emit_regoff_load(DstXloc, Mty, ZextP, 16, Ig, Sbit, Fr, St1);
            false -> case (al_truthy(ScOk) andalso (DispVal =:= 0) andalso al_truthy(xa_be_a64_reg_ok_p(Bg))) of
                true -> _Th1 = St,
                _Th2 = xa_be_a64_load_op_gpr(OpIdx, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1),
                xa_be_a64_emit_regoff_load(DstXloc, Mty, ZextP, Bg, 16, Sbit, Fr, _Th2);
                false -> S1 = xa_be_a64_emit_idx_addr(16, OpBase, OpIdx, OpSc, OpDisp, LocMap, Vmap, Fr, DataMap, St),
                case (al_truthy(ZextP) andalso ((Mty =:= "i8") orelse (Mty =:= "i16") orelse (Mty =:= "i32"))) of
                    true ->
                        Dg = xa_be_a64_op_gpr_id(DstXloc),
                        Rd = case (Dg >= 0) of
                            true -> Dg;
                            false -> 16
                        end,
                        Wk = case (Mty =:= "i8") of
                            true -> b;
                            false -> case (Mty =:= "i16") of
                                true -> h;
                                false -> w
                            end
                        end,
                        _Th1_1 = S1,
                        _Th2_1 = xa_be_a64_emit_load_off(Wk, Rd, 16, 0, 17, _Th1_1),
                        xa_be_a64_store_gpr(DstXloc, Rd, _Th2_1);
                    false -> xa_be_a64_load_from_mem(DstXloc, Mty, 16, 0, Fr, S1)
                end
            end
        end
    end.

%% Lower indexed `l.loadx` without forced zero-extension via `xa-be-a64-emit-loadx-ex`.
xa_be_a64_emit_loadx(DstXloc, Args, Dty, LocMap, Vmap, Fr, DataMap, St) ->
    xa_be_a64_emit_loadx_ex(DstXloc, Args, Dty, nil, LocMap, Vmap, Fr, DataMap, St).

%% Lower `l.storex` using native AArch64 `[Xn, Xm, LSL #scale]` register-offset stores when scale is 1 or access-size,
%% including when either `base` or `idx` is spilled and the stored value is already in a register or zero.
xa_be_a64_emit_storex(Args, Valtbl, LocMap, Vmap, Fr, DataMap, St) ->
    HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
    Rem = case al_truthy(HasTy) of
        true -> al_cdr(Args);
        false -> Args
    end,
    OpBase = al_nth(0, Rem),
    OpIdx = al_nth(1, Rem),
    Nrem = xa_list_len(Rem),
    OpVal = al_car(lists:reverse(Rem)),
    Vty = xa_air_v_op_type(OpVal, Valtbl),
    Mty = al_str(case al_truthy(HasTy) of
    true -> xa_air_v_op_arg1(al_car(Args));
    false -> case (not (Vty =:= nil orelse Vty =:= [])) of
        true -> Vty;
        false -> "i64"
    end
end),
    OpSc = case (Nrem >= 4) of
        true -> al_nth(2, Rem);
        false -> nil
    end,
    OpDisp = case (Nrem >= 5) of
        true -> al_nth(3, Rem);
        false -> nil
    end,
    Bg = case (xa_air_v_op_tag(OpBase) =:= var) of
        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpBase), LocMap, Vmap, Fr));
        false -> -1
    end,
    Ig = case (xa_air_v_op_tag(OpIdx) =:= var) of
        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpIdx), LocMap, Vmap, Fr));
        false -> -1
    end,
    ScVal = xa_be_a64_imm_scale(OpSc),
    Asz = xa_be_a64_mty_access_size(Mty),
    DispVal = xa_be_a64_disp_imm(OpDisp),
    ScOk = ((not (DispVal =:= nil orelse DispVal =:= [])) andalso ((ScVal =:= 1) orelse (ScVal =:= Asz))),
    Sbit = case (ScVal =:= 1) of
        true -> 0;
        false -> 1
    end,
    VVarP = (xa_air_v_op_tag(OpVal) =:= var),
    VXloc = case al_truthy(VVarP) of
        true -> xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpVal), LocMap, Vmap, Fr);
        false -> nil
    end,
    Vg = case al_truthy(VVarP) of
        true -> xa_be_a64_op_gpr_id(VXloc);
        false -> -1
    end,
    Vx = case al_truthy(VVarP) of
        true -> xa_be_a64_op_fpr_id(VXloc);
        false -> -1
    end,
    ZP = ((xa_air_v_op_tag(OpVal) =:= 'imm-i') andalso (xa_air_v_op_arg1(OpVal) =:= 0)),
    case (al_truthy(ScOk) andalso al_truthy(xa_be_a64_reg_off_regs_ok_p(Bg, Ig))) of
        true -> HasDisp = (not (DispVal =:= 0)),
        Base = case al_truthy(HasDisp) of
            true -> 16;
            false -> Bg
        end,
        Vtmp = case al_truthy(HasDisp) of
            true -> 17;
            false -> 16
        end,
        case ((Mty =:= "f64") orelse (Mty =:= "f32")) of
            true -> Fop = case (Mty =:= "f64") of
                true -> 'str-rd';
                false -> 'str-rs'
            end,
            case (Vx >= 0) of
                true ->
                    St0 = case al_truthy(HasDisp) of
                        true -> xa_be_a64_emit_add_off(16, Bg, DispVal, 17, St);
                        false -> St
                    end,
                    xa_be_a64_emit([Fop, Vx, Base, Ig, Sbit], St0);
                false ->
                    St0_1 = xa_be_a64_load_op_fpr_typed_with_tmp(OpVal, Mty, 30, 16, LocMap, Vmap, Fr, DataMap, St),
                    _Th1 = case al_truthy(HasDisp) of
                        true -> xa_be_a64_emit_add_off(16, Bg, DispVal, 17, St0_1);
                        false -> St0_1
                    end,
                    xa_be_a64_emit([Fop, 30, Base, Ig, Sbit], _Th1)
            end;
            false -> case (Mty =:= "b1") of
                true -> St0_2 = begin
                    _Th1_1 = St,
                    _Th2 = xa_be_a64_load_op_gpr(OpVal, Vtmp, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                    _Th3 = xa_be_a64_emit(['cmp-i', Vtmp, 0], _Th2),
                    xa_be_a64_emit([cset, Vtmp, "ne"], _Th3)
                end,
                _Th1_2 = case al_truthy(HasDisp) of
                    true -> xa_be_a64_emit_add_off(16, Bg, DispVal, 17, St0_2);
                    false -> St0_2
                end,
                xa_be_a64_emit(['str-rb', Vtmp, Base, Ig, 0], _Th1_2);
                false -> Sop = case (Mty =:= "i8") of
                    true -> 'str-rb';
                    false -> case (Mty =:= "i16") of
                        true -> 'str-rh';
                        false -> case (Mty =:= "i32") of
                            true -> 'str-rw';
                            false -> 'str-rx'
                        end
                    end
                end,
                case (Vg >= 0) of
                    true -> St0_3 = case al_truthy(HasDisp) of
                        true -> xa_be_a64_emit_add_off(16, Bg, DispVal, 17, St);
                        false -> St
                    end,
                    xa_be_a64_emit([Sop, Vg, Base, Ig, Sbit], St0_3);
                    false -> case al_truthy(ZP) of
                        true -> St0_4 = case al_truthy(HasDisp) of
                            true -> xa_be_a64_emit_add_off(16, Bg, DispVal, 17, St);
                            false -> St
                        end,
                        xa_be_a64_emit([Sop, 31, Base, Ig, Sbit], St0_4);
                        false -> St0_5 = xa_be_a64_load_op_gpr(OpVal, Vtmp, LocMap, Vmap, Fr, nil, DataMap, St),
                        _Th1_3 = case al_truthy(HasDisp) of
                            true -> xa_be_a64_emit_add_off(16, Bg, DispVal, 17, St0_5);
                            false -> St0_5
                        end,
                        xa_be_a64_emit([Sop, Vtmp, Base, Ig, Sbit], _Th1_3)
                    end
                end
            end
        end;
        false -> case (al_truthy(ScOk) andalso
            al_truthy(xa_be_a64_reg_ok_p(Ig)) andalso
            ((((Mty =:= "f64") orelse (Mty =:= "f32")) andalso (Vx >= 0)) orelse
                ((not (Mty =:= "b1")) andalso
                    (not (Mty =:= "f64")) andalso
                    (not (Mty =:= "f32")) andalso
                    (al_truthy(xa_be_a64_reg_ok_p(Vg)) orelse al_truthy(ZP))))) of
            true -> St0_6 = xa_be_a64_load_op_gpr(OpBase, 16, LocMap, Vmap, Fr, nil, DataMap, St),
            St1 = case (not (DispVal =:= 0)) of
                true -> xa_be_a64_emit_add_off(16, 16, DispVal, 17, St0_6);
                false -> St0_6
            end,
            case ((Mty =:= "f64") orelse (Mty =:= "f32")) of
                true ->
                    xa_be_a64_emit(
                        [
                            case (Mty =:= "f64") of
                                true -> 'str-rd';
                                false -> 'str-rs'
                            end,
                            Vx,
                            16,
                            Ig,
                            Sbit
                        ],
                        St1
                    );
                false ->
                    Sop_1 = case (Mty =:= "i8") of
                        true -> 'str-rb';
                        false -> case (Mty =:= "i16") of
                            true -> 'str-rh';
                            false -> case (Mty =:= "i32") of
                                true -> 'str-rw';
                                false -> 'str-rx'
                            end
                        end
                    end,
                    xa_be_a64_emit(
                        [
                            Sop_1,
                            case al_truthy(ZP) of
                                true -> 31;
                                false -> Vg
                            end,
                            16,
                            Ig,
                            Sbit
                        ],
                        St1
                    )
            end;
            false -> case (al_truthy(ScOk) andalso
                (DispVal =:= 0) andalso
                al_truthy(xa_be_a64_reg_ok_p(Bg)) andalso
                ((((Mty =:= "f64") orelse (Mty =:= "f32")) andalso (Vx >= 0)) orelse
                    ((not (Mty =:= "b1")) andalso
                        (not (Mty =:= "f64")) andalso
                        (not (Mty =:= "f32")) andalso
                        (al_truthy(xa_be_a64_reg_ok_p(Vg)) orelse al_truthy(ZP))))) of
                true -> St0_7 = xa_be_a64_load_op_gpr(OpIdx, 16, LocMap, Vmap, Fr, nil, DataMap, St),
                case ((Mty =:= "f64") orelse (Mty =:= "f32")) of
                    true ->
                        xa_be_a64_emit(
                            [
                                case (Mty =:= "f64") of
                                    true -> 'str-rd';
                                    false -> 'str-rs'
                                end,
                                Vx,
                                Bg,
                                16,
                                Sbit
                            ],
                            St0_7
                        );
                    false ->
                        Sop_2 = case (Mty =:= "i8") of
                            true -> 'str-rb';
                            false -> case (Mty =:= "i16") of
                                true -> 'str-rh';
                                false -> case (Mty =:= "i32") of
                                    true -> 'str-rw';
                                    false -> 'str-rx'
                                end
                            end
                        end,
                        xa_be_a64_emit(
                            [
                                Sop_2,
                                case al_truthy(ZP) of
                                    true -> 31;
                                    false -> Vg
                                end,
                                Bg,
                                16,
                                Sbit
                            ],
                            St0_7
                        )
                end;
                false -> _Th1_4 = St,
                _Th2_1 = xa_be_a64_emit_idx_addr(16, OpBase, OpIdx, OpSc, OpDisp, LocMap, Vmap, Fr, DataMap, _Th1_4),
                xa_be_a64_store_to_mem(Mty, 16, 0, OpVal, nil, LocMap, Vmap, Fr, DataMap, _Th2_1)
            end
        end
    end.

%% Lower `l.store.wb`: write slot, fast-skip fixnums/nil and nursery-only writes when no arena is active,
%% and call `rt_rem_slot` only for old-gen or arena-active pointer writes.
xa_be_a64_emit_store_wb(Args, LocMap, Vmap, Fr, DataMap, St) ->
    HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
    Rem = case al_truthy(HasTy) of
        true -> al_cdr(Args);
        false -> Args
    end,
    OpBase = al_nth(0, Rem),
    OpOff = al_nth(1, Rem),
    OpVal = al_nth(2, Rem),
    VVarP = (xa_air_v_op_tag(OpVal) =:= var),
    Vg = case al_truthy(VVarP) of
        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpVal), LocMap, Vmap, Fr));
        false -> -1
    end,
    Tmp0 = xa_be_a64_fr_tmp0(Fr),
    LskipR = xa_be_a64_new_lbl(".Lwbs_", St),
    Lskip = al_car(LskipR),
    LcallR = xa_be_a64_new_lbl(".Lwbc_", al_cdr(LskipR)),
    Lcall = al_car(LcallR),
    St1 = case (Vg =:= 0) of
        true ->
            _Th1 = al_cdr(LcallR),
            _Th2 = xa_be_a64_emit_store_off(x, 0, 29, Tmp0, 17, _Th1),
            _Th3 = xa_be_a64_emit_addr_add(0, OpBase, OpOff, LocMap, Vmap, Fr, DataMap, _Th2),
            xa_be_a64_emit_load_off(x, 1, 29, Tmp0, 17, _Th3);
        false ->
            _Th1_1 = al_cdr(LcallR),
            _Th2_1 = xa_be_a64_emit_addr_add(0, OpBase, OpOff, LocMap, Vmap, Fr, DataMap, _Th1_1),
            xa_be_a64_load_op_gpr(OpVal, 1, LocMap, Vmap, Fr, nil, DataMap, _Th2_1)
    end,
    _Th1_2 = St1,
    _Th2_2 = xa_be_a64_emit(['str-x', 1, 0, 0], _Th1_2),
    _Th3_1 = xa_be_a64_emit(['tst-bm', 1, 0, 2], _Th2_2),
    _Th4 = xa_be_a64_emit([bcond, "eq", Lskip], _Th3_1),
    _Th5 = xa_be_a64_emit(['cmp-i', 1, 7], _Th4),
    _Th6 = xa_be_a64_emit([bcond, "eq", Lskip], _Th5),
    _Th7 = xa_be_a64_emit(['ldr-x', 16, 28, 16], _Th6),
    _Th8 = xa_be_a64_emit(['sub-r', 16, 0, 16], _Th7),
    _Th9 = xa_be_a64_emit(['ldr-x', 17, 28, 32], _Th8),
    _Th10 = xa_be_a64_emit(['cmp-r', 16, 17], _Th9),
    _Th11 = xa_be_a64_emit([bcond, "cs", Lcall], _Th10),
    _Th12 = xa_be_a64_emit_load_off(x, 16, 28, 65496, 17, _Th11),
    _Th13 = xa_be_a64_emit([cbnz, 16, Lcall], _Th12),
    _Th14 = xa_be_a64_emit([lbl, Lskip], _Th13),
    _Th15 = xa_be_a64_emit_cold([lbl, Lcall], _Th14),
    _Th16 = xa_be_a64_emit_cold([bl, "rt_rem_slot"], _Th15),
    xa_be_a64_emit_cold([b, Lskip], _Th16).

%% Index the RA cold-safepoint save plan by linear instruction position.
xa_be_a64_save_plan_map(Plan, M) ->
    case (Plan =:= nil orelse Plan =:= []) of
        true -> M;
        false -> xa_be_a64_save_plan_map(al_cdr(Plan), al_put(M, al_car(al_car(Plan)), al_cdr(al_car(Plan))))
    end.

%% Look up RA cold-safepoint save entries `((reg save-loc rk) ...)` for linear position `ipos`, or nil.
xa_be_a64_csp_saves(Ctx, Ipos) ->
    case (al_len(Ctx) > 10) of
        true -> maps:get(Ipos, al_at(Ctx, 10), nil);
        false -> nil
    end.

%% Find the highest raw save slot index across one cold-safepoint position's save entries, at least `mx`.
xa_be_a64_pairs_max_raw(Pairs, Mx) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Mx;
        false -> case al_truthy(xa_air_ra_raw_slot_p(al_nth(1, al_car(Pairs)))) of
            true -> xa_be_a64_pairs_max_raw(al_cdr(Pairs), xa_be_a64_max2(Mx, al_nth(1, al_nth(1, al_car(Pairs)))));
            false -> xa_be_a64_pairs_max_raw(al_cdr(Pairs), Mx)
        end
    end.

%% Find the highest raw save slot index in a cold-safepoint save plan, at least `mx`.
xa_be_a64_plan_max_raw(Plan, Mx) ->
    case (Plan =:= nil orelse Plan =:= []) of
        true -> Mx;
        false -> xa_be_a64_plan_max_raw(al_cdr(Plan), xa_be_a64_pairs_max_raw(al_cdr(al_car(Plan)), Mx))
    end.

%% Emit cold-path stores saving every caller-saved register live across a cold safepoint into its save slot.
xa_be_a64_emit_csp_saves_cold_onto(Saves, Fr, ColdAcc) ->
    case (Saves =:= nil orelse Saves =:= []) of
        true -> ColdAcc;
        false ->
            Sv = al_car(Saves),
            Rx = xa_be_a64_resolve_loc(al_nth(0, Sv), Fr),
            Sx = xa_be_a64_resolve_loc(al_nth(1, Sv), Fr),
            Wk = case (al_car(Rx) =:= fpr) of
                true -> d;
                false -> x
            end,
            xa_be_a64_emit_csp_saves_cold_onto(
                al_cdr(Saves),
                Fr,
                xa_be_a64_emit_store_off_onto(Wk, al_cdr(Rx), 29, al_cdr(Sx), 17, ColdAcc)
            )
    end.

%% Emit cold-path reloads restoring every caller-saved register after a cold-safepoint slow call.
xa_be_a64_emit_csp_reloads_cold_onto(Saves, Fr, ColdAcc) ->
    case (Saves =:= nil orelse Saves =:= []) of
        true -> ColdAcc;
        false ->
            Sv = al_car(Saves),
            Rx = xa_be_a64_resolve_loc(al_nth(0, Sv), Fr),
            Sx = xa_be_a64_resolve_loc(al_nth(1, Sv), Fr),
            Wk = case (al_car(Rx) =:= fpr) of
                true -> d;
                false -> x
            end,
            xa_be_a64_emit_csp_reloads_cold_onto(
                al_cdr(Saves),
                Fr,
                xa_be_a64_emit_load_off_onto(Wk, al_cdr(Rx), 29, al_cdr(Sx), 17, ColdAcc)
            )
    end.

%% Reset every counted GC save slot in `saves` to tagged nil (7) on the cold path so no stale root outlives the call.
xa_be_a64_emit_csp_scrub_gc_cold_onto(Saves, Fr, NilLoaded, ColdAcc) ->
    case (Saves =:= nil orelse Saves =:= []) of
        true -> ColdAcc;
        false ->
            Sv = al_car(Saves),
            Sl = al_nth(1, Sv),
            case (not al_truthy(xa_air_ra_gc_slot_p(Sl))) of
                true -> xa_be_a64_emit_csp_scrub_gc_cold_onto(al_cdr(Saves), Fr, NilLoaded, ColdAcc);
                false ->
                    Off = al_cdr(xa_be_a64_resolve_loc(Sl, Fr)),
                    C0 = case al_truthy(NilLoaded) of
                        true -> ColdAcc;
                        false -> al_cons([movz, 16, 7, 0], ColdAcc)
                    end,
                    C1 = xa_be_a64_emit_store_off_onto(x, 16, 29, Off, 17, C0),
                    KeepNil = ((Off >= -16777215) andalso (Off =< 16777215)),
                    xa_be_a64_emit_csp_scrub_gc_cold_onto(al_cdr(Saves), Fr, KeepNil, C1)
            end
    end.

%% Emit cold-path saves for a cold safepoint onto codegen state.
xa_be_a64_emit_csp_saves_cold(Saves, Fr, St) ->
    case (Saves =:= nil orelse Saves =:= []) of
        true -> St;
        false -> [al_nth(0, St), xa_be_a64_emit_csp_saves_cold_onto(Saves, Fr, al_nth(1, St)), al_nth(2, St)]
    end.

%% Emit cold-path reloads followed by GC-save-slot nil scrubbing onto codegen state.
xa_be_a64_emit_csp_restores_cold(Saves, Fr, St) ->
    case (Saves =:= nil orelse Saves =:= []) of
        true -> St;
        false ->
            C1 = xa_be_a64_emit_csp_reloads_cold_onto(Saves, Fr, al_nth(1, St)),
            C2 = xa_be_a64_emit_csp_scrub_gc_cold_onto(Saves, Fr, nil, C1),
            [al_nth(0, St), C2, al_nth(2, St)]
    end.

%% Emit fast bump-pointer allocation (`x27`/`x26`) for constant 8B-aligned sizes, supporting batched
%% nursery checks (`alloc-batch-total` / `alloc-batch-member`) and cold-safepoint `rt_alloc` fallback.
xa_be_a64_emit_alloc_const_fast(DstXloc, N, Ntot, Hdr, BatchMemberP, Saves, Fr, St) ->
    Dg = xa_be_a64_op_gpr_id(DstXloc),
    RDst = case (Dg >= 0) of
        true -> Dg;
        false -> 17
    end,
    case al_truthy(BatchMemberP) of
        true ->
            _Th1 = St,
            _Th2 = xa_be_a64_emit(['mov-rr', RDst, 27], _Th1),
            _Th3 = xa_be_a64_emit_add_off(27, 27, N, 16, _Th2),
            _Th4 = xa_be_a64_emit_imm64(16, Hdr, _Th3),
            _Th5 = xa_be_a64_emit(['str-x', 16, RDst, 0], _Th4),
            xa_be_a64_store_gpr(DstXloc, RDst, _Th5);
        false ->
            LslowR = xa_be_a64_new_lbl(".Lalslow_", St),
            Lslow = al_car(LslowR),
            LdoneR = xa_be_a64_new_lbl(".Laldon_", al_cdr(LslowR)),
            Ldone = al_car(LdoneR),
            St1a = begin
                _Th1_1 = al_cdr(LdoneR),
                _Th2_1 = xa_be_a64_emit_add_off(16, 27, Ntot, 17, _Th1_1),
                _Th3_1 = xa_be_a64_emit(['cmp-r', 16, 26], _Th2_1),
                _Th4_1 = xa_be_a64_emit([bcond, "hi", Lslow], _Th3_1),
                xa_be_a64_emit(['mov-rr', RDst, 27], _Th4_1)
            end,
            St1 = case (Ntot =:= N) of
                true -> xa_be_a64_emit(['mov-rr', 27, 16], St1a);
                false -> xa_be_a64_emit_add_off(27, 27, N, 16, St1a)
            end,
            St2 = begin
                _Th1_2 = St1,
                _Th2_2 = xa_be_a64_emit_cold([lbl, Lslow], _Th1_2),
                xa_be_a64_emit_csp_saves_cold(Saves, Fr, _Th2_2)
            end,
            St2b = [al_nth(0, St2), xa_be_a64_emit_imm64_onto(0, Ntot, al_nth(1, St2)), al_nth(2, St2)],
            St2c = xa_be_a64_emit_cold([bl, "rt_alloc"], St2b),
            St3 = case (Ntot > N) of
                true ->
                    C3 = xa_be_a64_emit_add_off_onto(27, 0, N, 17, al_nth(1, St2c)),
                    [al_nth(0, St2c), C3, al_nth(2, St2c)];
                false -> St2c
            end,
            case (Dg >= 0) of
                true ->
                    St4 = case (Dg =:= 0) of
                        true -> St3;
                        false -> xa_be_a64_emit_cold(['mov-rr', Dg, 0], St3)
                    end,
                    St5 = begin
                        _Th1_3 = St4,
                        _Th2_3 = xa_be_a64_emit_csp_restores_cold(Saves, Fr, _Th1_3),
                        _Th3_2 = xa_be_a64_emit_cold([b, Ldone], _Th2_3),
                        _Th4_2 = xa_be_a64_emit([lbl, Ldone], _Th3_2),
                        _Th5_1 = xa_be_a64_emit_imm64(16, Hdr, _Th4_2),
                        xa_be_a64_emit(['str-x', 16, Dg, 0], _Th5_1)
                    end,
                    St5;
                false ->
                    CHdr = begin
                        _Th1_4 = al_nth(1, St3),
                        _Th2_4 = xa_be_a64_emit_imm64_onto(16, Hdr, _Th1_4),
                        al_cons(['str-x', 16, 0, 0], _Th2_4)
                    end,
                    CSt = case (DstXloc =:= nil orelse DstXloc =:= []) of
                        true -> CHdr;
                        false -> case (al_car(DstXloc) =:= mem) of
                            true -> xa_be_a64_emit_store_off_onto(x, 0, 29, al_cdr(DstXloc), 17, CHdr);
                            false -> case (al_car(DstXloc) =:= fpr) of
                                true -> al_cons(['fmov-dx', al_cdr(DstXloc), 0], CHdr);
                                false -> CHdr
                            end
                        end
                    end,
                    St4_1 = begin
                        _Th1_5 = [al_nth(0, St3), CSt, al_nth(2, St3)],
                        _Th2_5 = xa_be_a64_emit_csp_restores_cold(Saves, Fr, _Th1_5),
                        xa_be_a64_emit_cold([b, Ldone], _Th2_5)
                    end,
                    _Th1_6 = St4_1,
                    _Th2_6 = xa_be_a64_emit_imm64(16, Hdr, _Th1_6),
                    _Th3_3 = xa_be_a64_emit(['str-x', 16, 17, 0], _Th2_6),
                    _Th4_3 = xa_be_a64_store_gpr(DstXloc, 17, _Th3_3),
                    xa_be_a64_emit([lbl, Ldone], _Th4_3)
            end
    end.

%% Lower `l.alloc` and `l.alloc.fill`: const bump fast path or dynamic bounds/alignment check,
%% cold `rt_alloc` slow path (with cold-safepoint saves/restores for `l.alloc`), fill loop, and write barrier.
xa_be_a64_emit_alloc(DstXloc, Args, Attrs, FillP, Valtbl, LocMap, Vmap, Fr, DataMap, Saves, St) ->
    OpSz = al_nth(0, Args),
    OpHdr = al_nth(1, Args),
    SzImmP = case (xa_air_v_op_tag(OpSz) =:= 'imm-i') of
        true ->
            xa_be_a64_i32_fits(xa_air_v_op_arg1(OpSz));
        false -> nil
    end,
    ImmRawSz = case al_truthy(SzImmP) of
        true -> xa_air_v_op_arg1(OpSz);
        false -> 0
    end,
    ImmOob = case al_truthy(SzImmP) of
        true ->
            ((ImmRawSz < 0) orelse (ImmRawSz > 536870912));
        false -> nil
    end,
    ImmEffSz = case (al_truthy(SzImmP) andalso (not al_truthy(ImmOob))) of
        true ->
            A = xa_be_a64_align_up(ImmRawSz, 8),
            case (A < 8) of
                true -> 8;
                false -> A
            end;
        false -> 0
    end,
    ConstFastP = case (not al_truthy(FillP)) of true -> xa_be_a64_alloc_const_fast_p(Args); false -> nil end,
    case al_truthy(ConstFastP) of
        true -> xa_be_a64_emit_alloc_const(DstXloc, Attrs, Fr, Saves, St, OpHdr, ImmEffSz);
        false ->
            xa_be_a64_emit_alloc_dyn(
                DstXloc,
                Args,
                FillP,
                Valtbl,
                LocMap,
                Vmap,
                Fr,
                DataMap,
                Saves,
                St,
                OpSz,
                OpHdr,
                SzImmP,
                ImmOob,
                ImmEffSz
            )
    end.

%% Lower an `l.alloc` whose constant size takes the bump fast path, honoring `alloc-batch-total` batching hints.
% local
xa_be_a64_emit_alloc_const(DstXloc, Attrs, Fr, Saves, St, OpHdr, ImmEffSz) ->
    BatchMemberP = xa_be_a64_attr_flag_p(Attrs, "alloc-batch-member"),
    BtH = xa_air_v_get_attr(Attrs, "alloc-batch-total"),
    Ntot = case ((not (BtH =:= nil orelse BtH =:= [])) andalso
        is_number(al_cdr(BtH)) andalso
        (al_cdr(BtH) >= ImmEffSz) andalso
        (al_cdr(BtH) =< 32768)) of
        true -> al_cdr(BtH);
        false -> ImmEffSz
    end,
    xa_be_a64_emit_alloc_const_fast(
        DstXloc,
        ImmEffSz,
        Ntot,
        xa_air_v_op_arg1(OpHdr),
        BatchMemberP,
        Saves,
        Fr,
        St
    ).

%% Lower a dynamic or `l.alloc.fill` allocation: bounds/alignment check, cold `rt_alloc` slow path with cold-safepoint
%% saves/restores, then the fill loop (via `xa-be-a64-emit-alloc-fill-loop`) or the plain result store.
% local
xa_be_a64_emit_alloc_dyn(DstXloc, Args, FillP, Valtbl, LocMap, Vmap, Fr, DataMap, Saves, St, OpSz, OpHdr, SzImmP, ImmOob, ImmEffSz) ->
    OpFill = case al_truthy(FillP) of
        true -> al_nth(2, Args);
        false -> nil
    end,
    ValFillP = case al_truthy(FillP) of
        true ->
            begin
                Ft = xa_air_v_op_tag(OpFill),
                case (Ft =:= var) of
                    true ->
                        Fty = xa_air_v_op_type(OpFill, Valtbl),
                        ((Fty =:= nil orelse Fty =:= []) orelse (al_str(Fty) =:= "val"));
                    false ->
                        ((Ft =:= 'imm-nil') orelse
                            (Ft =:= 'imm-t') orelse
                            (Ft =:= 'imm-sym') orelse
                            (Ft =:= 'imm-str') orelse
                            (Ft =:= 'imm-data') orelse
                            (Ft =:= 'imm-quote'))
                end
            end;
        false -> nil
    end,
    LslowR = xa_be_a64_new_lbl(".Lalslow_", St),
    Lslow = al_car(LslowR),
    LdoneR = xa_be_a64_new_lbl(".Laldon_", al_cdr(LslowR)),
    Ldone = al_car(LdoneR),
    Tmp0 = xa_be_a64_fr_tmp0(Fr),
    Tmp1 = xa_be_a64_fr_tmp1(Fr),
    Tmp2 = xa_be_a64_fr_tmp2(Fr),
    Tmp3 = xa_be_a64_fr_tmp3(Fr),
    FillStageOff = xa_be_a64_stage_slot_off(Fr, 0),
    FillSlot = case al_truthy(ValFillP) of
        true -> FillStageOff;
        false -> Tmp2
    end,
    St1 = begin
        _Th1 = al_cdr(LdoneR),
        _Th2 = xa_be_a64_load_op_gpr(OpSz, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1),
        _Th3 = xa_be_a64_emit_store_off(x, 16, 29, Tmp0, 17, _Th2),
        _Th4 = xa_be_a64_load_op_gpr(OpHdr, 16, LocMap, Vmap, Fr, nil, DataMap, _Th3),
        xa_be_a64_emit_store_off(x, 16, 29, Tmp1, 17, _Th4)
    end,
    St2a = case al_truthy(FillP) of
        true ->
            _Th1_1 = St1,
            _Th2_1 = xa_be_a64_load_op_gpr(OpFill, 16, LocMap, Vmap, Fr, ValFillP, DataMap, _Th1_1),
            xa_be_a64_emit_store_off(x, 16, 29, FillSlot, 17, _Th2_1);
        false -> St1
    end,
    St2 = begin
        _Th1_2 = St2a,
        _Th2_2 = xa_be_a64_emit_load_off(x, 0, 29, Tmp0, 17, _Th1_2),
        xa_be_a64_emit_load_off(x, 1, 29, Tmp1, 17, _Th2_2)
    end,
    St3 = case al_truthy(ImmOob) of
        true -> xa_be_a64_emit([b, Lslow], St2);
        false -> case al_truthy(SzImmP) of
            true -> _Th1_3 = St2,
            _Th2_3 = xa_be_a64_emit_imm64(16, ImmEffSz, _Th1_3),
            _Th3_1 = xa_be_a64_emit_store_off(x, 16, 29, Tmp0, 17, _Th2_3),
            xa_be_a64_emit_add_off(16, 27, ImmEffSz, 17, _Th3_1);
            false -> LnzR = xa_be_a64_new_lbl(".Laln0_", St2),
            Lnz = al_car(LnzR),
            _Th1_4 = al_cdr(LnzR),
            _Th2_4 = xa_be_a64_emit_imm64(16, 536870912, _Th1_4),
            _Th3_2 = xa_be_a64_emit(['cmp-r', 0, 16], _Th2_4),
            _Th4_1 = xa_be_a64_emit([bcond, "hi", Lslow], _Th3_2),
            _Th5 = xa_be_a64_emit(['cmp-i', 0, 0], _Th4_1),
            _Th6 = xa_be_a64_emit([bcond, "gt", Lnz], _Th5),
            _Th7 = xa_be_a64_emit([movz, 0, 8, 0], _Th6),
            _Th8 = xa_be_a64_emit([lbl, Lnz], _Th7),
            _Th9 = xa_be_a64_emit(['add-i', 0, 0, 7], _Th8),
            _Th10 = xa_be_a64_emit_bitm('and-bm', 'and-r', 0, 0, -8, 16, _Th9),
            _Th11 = xa_be_a64_emit_store_off(x, 0, 29, Tmp0, 17, _Th10),
            xa_be_a64_emit(['add-r', 16, 27, 0], _Th11)
        end
    end,
    St4 = case al_truthy(ImmOob) of
        true -> St3;
        false ->
            _Th1_5 = St3,
            _Th2_5 = xa_be_a64_emit(['cmp-r', 16, 26], _Th1_5),
            _Th3_3 = xa_be_a64_emit([bcond, "hi", Lslow], _Th2_5),
            _Th4_2 = xa_be_a64_emit(['mov-rr', 0, 27], _Th3_3),
            _Th5_1 = xa_be_a64_emit(['mov-rr', 27, 16], _Th4_2),
            xa_be_a64_emit(['str-x', 1, 0, 0], _Th5_1)
    end,
    St5a = begin
        _Th1_6 = St4,
        _Th2_6 = xa_be_a64_emit_cold([lbl, Lslow], _Th1_6),
        xa_be_a64_emit_csp_saves_cold(Saves, Fr, _Th2_6)
    end,
    St5b = begin
        _Th1_7 = [
            al_nth(0, St5a),
            xa_be_a64_emit_load_off_onto(x, 0, 29, Tmp0, 17, al_nth(1, St5a)),
            al_nth(2, St5a)
        ],
        _Th2_7 = xa_be_a64_emit_cold([bl, "rt_alloc"], _Th1_7),
        xa_be_a64_emit_csp_restores_cold(Saves, Fr, _Th2_7)
    end,
    CBody2 = begin
        L1 = xa_be_a64_emit_load_off_onto(x, 1, 29, Tmp1, 17, al_nth(1, St5b)),
        L2 = al_cons(['str-x', 1, 0, 0], L1),
        L3 = al_cons([b, Ldone], L2),
        L3
    end,
    St5 = [al_nth(0, St5b), CBody2, al_nth(2, St5b)],
    St6 = xa_be_a64_emit([lbl, Ldone], St5),
    case (not al_truthy(FillP)) of
        true -> xa_be_a64_store_gpr(DstXloc, 0, St6);
        false ->
            xa_be_a64_emit_alloc_fill_loop(
                DstXloc,
                OpHdr,
                ValFillP,
                Tmp0,
                Tmp1,
                Tmp2,
                Tmp3,
                FillStageOff,
                FillSlot,
                St6
            )
    end.

%% Emit the `l.alloc.fill` loop that stores the fill value into every payload word, plus the write-barrier pass
%% for heap-valued fills, then store the result.
% local
xa_be_a64_emit_alloc_fill_loop(DstXloc, OpHdr, ValFillP, Tmp0, Tmp1, Tmp2, Tmp3, FillStageOff, FillSlot, St6) ->
    LloopR = xa_be_a64_new_lbl(".Lalfill_", St6),
    Lloop = al_car(LloopR),
    LfendR = xa_be_a64_new_lbl(".Lalfdn_", al_cdr(LloopR)),
    Lfend = al_car(LfendR),
    St7 = begin
        _Th1 = al_cdr(LfendR),
        _Th2 = xa_be_a64_emit_load_off(x, 1, 29, Tmp0, 17, _Th1),
        _Th3 = xa_be_a64_emit_load_off(x, 2, 29, FillSlot, 17, _Th2),
        _Th4 = xa_be_a64_emit(['add-i', 3, 0, 8], _Th3),
        _Th5 = xa_be_a64_emit(['add-r', 4, 0, 1], _Th4),
        _Th6 = xa_be_a64_emit([lbl, Lloop], _Th5),
        _Th7 = xa_be_a64_emit(['cmp-r', 3, 4], _Th6),
        _Th8 = xa_be_a64_emit([bcond, "cs", Lfend], _Th7),
        _Th9 = xa_be_a64_emit(['str-x', 2, 3, 0], _Th8),
        _Th10 = xa_be_a64_emit(['add-i', 3, 3, 8], _Th9),
        _Th11 = xa_be_a64_emit([b, Lloop], _Th10),
        xa_be_a64_emit([lbl, Lfend], _Th11)
    end,
    case ((not al_truthy(ValFillP)) orelse
        ((xa_air_v_op_tag(OpHdr) =:= 'imm-i') andalso
            (not al_truthy(xa_air_v_hdr_kind_has_val_p(al_mod(xa_air_v_op_arg1(OpHdr), 256)))))) of
        true -> xa_be_a64_store_gpr(DstXloc, 0, St7);
        false ->
            LwbR = xa_be_a64_new_lbl(".Lalwb_", St7),
            Lwb = al_car(LwbR),
            LwbnR = xa_be_a64_new_lbl(".Lalwbn_", al_cdr(LwbR)),
            Lwbn = al_car(LwbnR),
            LwbdnR = xa_be_a64_new_lbl(".Lalwbdn_", al_cdr(LwbnR)),
            Lwbdn = al_car(LwbdnR),
            LskipR = xa_be_a64_new_lbl(".Lalwbsk_", al_cdr(LwbdnR)),
            Lskip = al_car(LskipR),
            WbStart = case ((xa_air_v_op_tag(OpHdr) =:= 'imm-i') andalso (al_mod(xa_air_v_op_arg1(OpHdr), 256) == 104)) of
                true -> 16;
                false -> 8
            end,
            St8 = begin
                _Th1_1 = al_cdr(LskipR),
                _Th2_1 = xa_be_a64_emit(['tst-bm', 2, 0, 2], _Th1_1),
                _Th3_1 = xa_be_a64_emit([bcond, "eq", Lskip], _Th2_1),
                _Th4_1 = xa_be_a64_emit(['cmp-i', 2, 7], _Th3_1),
                _Th5_1 = xa_be_a64_emit([bcond, "eq", Lskip], _Th4_1),
                _Th6_1 = xa_be_a64_emit(['ldr-x', 5, 28, 16], _Th5_1),
                _Th7_1 = xa_be_a64_emit(['sub-r', 16, 0, 5], _Th6_1),
                _Th8_1 = xa_be_a64_emit(['ldr-x', 5, 28, 32], _Th7_1),
                _Th9_1 = xa_be_a64_emit(['cmp-r', 16, 5], _Th8_1),
                _Th10_1 = xa_be_a64_emit([bcond, "cs", Lwb], _Th9_1),
                _Th11_1 = xa_be_a64_emit_load_off(x, 16, 28, 65496, 17, _Th10_1),
                _Th12 = xa_be_a64_emit([cbnz, 16, Lwb], _Th11_1),
                _Th13 = xa_be_a64_emit([b, Lskip], _Th12),
                _Th14 = xa_be_a64_emit([lbl, Lwb], _Th13),
                _Th15 = xa_be_a64_emit_store_off(x, 0, 29, Tmp1, 17, _Th14),
                _Th16 = xa_be_a64_emit(['add-i', 3, 0, WbStart], _Th15),
                _Th17 = xa_be_a64_emit_store_off(x, 3, 29, Tmp2, 17, _Th16),
                _Th18 = xa_be_a64_emit_store_off(x, 4, 29, Tmp3, 17, _Th17),
                _Th19 = xa_be_a64_emit([lbl, Lwbn], _Th18),
                _Th20 = xa_be_a64_emit_load_off(x, 3, 29, Tmp2, 17, _Th19),
                _Th21 = xa_be_a64_emit_load_off(x, 4, 29, Tmp3, 17, _Th20),
                _Th22 = xa_be_a64_emit(['cmp-r', 3, 4], _Th21),
                _Th23 = xa_be_a64_emit([bcond, "cs", Lwbdn], _Th22),
                _Th24 = xa_be_a64_emit(['mov-rr', 0, 3], _Th23),
                _Th25 = xa_be_a64_emit_load_off(x, 1, 29, FillStageOff, 17, _Th24),
                _Th26 = xa_be_a64_emit([bl, "rt_rem_slot"], _Th25),
                _Th27 = xa_be_a64_emit_load_off(x, 3, 29, Tmp2, 17, _Th26),
                _Th28 = xa_be_a64_emit(['add-i', 3, 3, 8], _Th27),
                _Th29 = xa_be_a64_emit_store_off(x, 3, 29, Tmp2, 17, _Th28),
                _Th30 = xa_be_a64_emit([b, Lwbn], _Th29),
                _Th31 = xa_be_a64_emit([lbl, Lwbdn], _Th30),
                _Th32 = xa_be_a64_emit_load_off(x, 0, 29, Tmp1, 17, _Th31),
                _Th33 = xa_be_a64_emit([lbl, Lskip], _Th32),
                _Th34 = xa_be_a64_emit([movz, 16, 7, 0], _Th33),
                xa_be_a64_emit_store_off(x, 16, 29, FillStageOff, 17, _Th34)
            end,
            xa_be_a64_store_gpr(DstXloc, 0, St8)
    end.

%% Initialize captured environment slots of a newly allocated closure via `rt_rem_slot` write barriers.
xa_be_a64_emit_fill_clo_env(Envs, Idx, Fr, St) ->
    case (Envs =:= nil orelse Envs =:= []) of
        true -> St;
        false ->
            CloOff = xa_be_a64_stage_slot_off(Fr, 0),
            EnvOff = xa_be_a64_stage_slot_off(Fr, al_wrap((Idx + 1))),
            SlotOff = al_wrap((36 + al_wrap((8 * Idx)))),
            xa_be_a64_emit_fill_clo_env(
                al_cdr(Envs),
                al_wrap((Idx + 1)),
                Fr,
                begin
                    _Th1 = St,
                    _Th2 = xa_be_a64_emit_load_off(x, 0, 29, CloOff, 17, _Th1),
                    _Th3 = xa_be_a64_emit_add_off(0, 0, SlotOff, 17, _Th2),
                    _Th4 = xa_be_a64_emit_load_off(x, 1, 29, EnvOff, 17, _Th3),
                    xa_be_a64_emit([bl, "rt_rem_slot"], _Th4)
                end
            )
    end.

%% Store operands sequentially into GC-rooted staging slots across a safepoint.
xa_be_a64_stage_args_loop(Args, Idx, BaseSlot, LocMap, Vmap, Fr, DataMap, St) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> St;
        false ->
            Off = xa_be_a64_gc_slot_off(al_wrap((BaseSlot + Idx))),
            xa_be_a64_stage_args_loop(
                al_cdr(Args),
                al_wrap((Idx + 1)),
                BaseSlot,
                LocMap,
                Vmap,
                Fr,
                DataMap,
                xa_be_a64_move_op_to_xloc(al_cons(mem, Off), al_car(Args), LocMap, Vmap, Fr, nil, DataMap, St)
            )
    end.

%% Stage variadic/closure arguments in reverse GC-slot order so `[argv_ptr + 8*j]` ascends with `j`.
xa_be_a64_stage_argv_loop(Args, J, Argc, Fr, LocMap, Vmap, DataMap, St) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> St;
        false ->
            Off = xa_be_a64_gc_slot_off(al_wrap((xa_be_a64_fr_stage_start(Fr) + al_wrap((al_wrap((Argc - 1)) - J))))),
            xa_be_a64_stage_argv_loop(
                al_cdr(Args),
                al_wrap((J + 1)),
                Argc,
                Fr,
                LocMap,
                Vmap,
                DataMap,
                xa_be_a64_move_op_to_xloc(al_cons(mem, Off), al_car(Args), LocMap, Vmap, Fr, nil, DataMap, St)
            )
    end.

%% Tail-recursively overwrite staged GC slots with tagged nil (`x16 = 7`), pairing adjacent slots into `stp-off` when in range.
xa_be_a64_scrub_stage_slots_loop(Idx, Cnt, Fr, St) ->
    case (Idx >= Cnt) of
        true -> St;
        false ->
            Off = xa_be_a64_stage_slot_off(Fr, Idx),
            case ((al_wrap((Idx + 1)) < Cnt) andalso
                (al_wrap((Off - 8)) >= -512) andalso
                (al_wrap((Off - 8)) =< 504) andalso
                (al_mod(Off, 8) =:= 0)) of
                true ->
                    xa_be_a64_scrub_stage_slots_loop(
                        al_wrap((Idx + 2)),
                        Cnt,
                        Fr,
                        xa_be_a64_emit(['stp-off', 16, 16, 29, al_div(al_wrap((Off - 8)), 8)], St)
                    );
                false ->
                    xa_be_a64_scrub_stage_slots_loop(
                        al_wrap((Idx + 1)),
                        Cnt,
                        Fr,
                        xa_be_a64_emit_store_off(x, 16, 29, Off, 17, St)
                    )
            end
    end.

%% Scrub used GC staging slots back to tagged nil after a call so dead pointers are not retained.
xa_be_a64_scrub_stage_slots(Cnt, Fr, St) ->
    case (Cnt =< 0) of
        true -> St;
        false ->
            St1 = xa_be_a64_emit([movz, 16, 7, 0], St),
            xa_be_a64_scrub_stage_slots_loop(0, Cnt, Fr, St1)
    end.

%% Lower `h.clo.new`: load static tag-4 closure pointer when 0 captures, else stage captures,
%% call `rt_alloc_clo`, populate env slots with write barriers, and scrub staging slots.
xa_be_a64_emit_clo_new(DstXloc, Args, FnLblMap, LocMap, Vmap, Fr, DataMap, St) ->
    Fname = xa_air_v_callee_name(Args),
    Envs = al_cdr(Args),
    Nenv = xa_list_len(Envs),
    case (Nenv =:= 0) of
        true ->
            Clbl = xa_be_a64_clo_lbl(Fname, FnLblMap),
            case (Clbl =:= nil orelse Clbl =:= []) of
                true -> error(("Unknown builtin closure: " ++ Fname));
                false ->
                    RD = case (xa_be_a64_op_gpr_id(DstXloc) >= 0) of
                        true -> xa_be_a64_op_gpr_id(DstXloc);
                        false -> 16
                    end,
                    _Th1 = St,
                    _Th2 = xa_be_a64_emit(['adr-lbl-add', RD, Clbl, 4], _Th1),
                    xa_be_a64_store_gpr(DstXloc, RD, _Th2)
            end;
        false ->
            Flbl = xa_be_a64_fn_lbl(Fname, FnLblMap),
            Fh = case (FnLblMap =:= nil orelse FnLblMap =:= []) of
                true -> nil;
                false -> maps:get(Fname, FnLblMap, nil)
            end,
            Arity = case (Fh =:= nil orelse Fh =:= []) of
                true -> 0;
                false -> al_nth(2, Fh)
            end,
            CloOff = xa_be_a64_stage_slot_off(Fr, 0),
            St1 = xa_be_a64_stage_args_loop(Envs, 1, xa_be_a64_fr_stage_start(Fr), LocMap, Vmap, Fr, DataMap, St),
            _Th1_2 = begin
                _Th1_1 = St1,
                _Th2_1 = xa_be_a64_emit(['adr-lbl', 0, Flbl], _Th1_1),
                _Th3 = xa_be_a64_emit_imm64(1, Arity, _Th2_1),
                _Th4 = xa_be_a64_emit_imm64(2, Nenv, _Th3),
                _Th5 = xa_be_a64_emit([movz, 3, 7, 0], _Th4),
                _Th6 = xa_be_a64_emit([bl, "rt_alloc_clo"], _Th5),
                xa_be_a64_emit_store_off(x, 0, 29, CloOff, 17, _Th6)
            end,
            _Th2_2 = xa_be_a64_emit_fill_clo_env(Envs, 0, Fr, _Th1_2),
            _Th3_1 = xa_be_a64_load_gpr(al_cons(mem, CloOff), 0, _Th2_2),
            _Th4_1 = xa_be_a64_scrub_stage_slots(al_wrap((1 + Nenv)), Fr, _Th3_1),
            xa_be_a64_store_gpr(DstXloc, 0, _Th4_1)
    end.

%% Direct fixed-arg call setup (a0..a7 -> x0..x7, d0..d7, overflow -> [x28 + 512..])
xa_be_a64_split_call_args(Args, Gidx, Fidx, Eidx, Vmap, Valtbl, LocMap, RegPairs, ImmRegs, Extras) ->
    case (Args =:= nil orelse Args =:= []) of
        true ->
            case (Eidx > 1024) of
                true -> error(("A64 call extra-args overflow: max 1024 qwords, got " ++ al_str(Eidx)));
                false -> [lists:reverse(RegPairs), lists:reverse(ImmRegs), lists:reverse(Extras), Eidx]
            end;
        false ->
            Op = al_car(Args),
            Tag = xa_air_v_op_tag(Op),
            Oty = xa_air_v_op_type(Op, Valtbl),
            Rk = xa_air_ra_rep_kind(
                xa_air_ra_norm_rep(
                    case (Oty =:= nil orelse Oty =:= []) of
                        true -> "val";
                        false -> Oty
                    end
                )
            ),
            FpOrSimd = ((Rk =:= fp) orelse (Rk =:= simd)),
            SimdP = (Rk =:= simd),
            Targs = ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"],
            Tfp = ["d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"],
            case al_truthy(FpOrSimd) of
                true -> case al_truthy(xa_air_int_fp_arg_reg_p(nil, Fidx)) of
                    true -> DstReg = al_nth(Fidx, Tfp),
                    case (Tag =:= var) of
                        true ->
                            Loc0 = xa_be_a64_ra_loc(LocMap, xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(Op))),
                            Loc = case (al_truthy(SimdP) andalso al_truthy(xa_air_ra_raw_slot_p(Loc0))) of
                                true -> ['simd-slot', al_nth(1, Loc0)];
                                false -> Loc0
                            end,
                            xa_be_a64_split_call_args(
                                al_cdr(Args),
                                Gidx,
                                al_wrap((Fidx + 1)),
                                Eidx,
                                Vmap,
                                Valtbl,
                                LocMap,
                                al_cons(al_cons(DstReg, Loc), RegPairs),
                                ImmRegs,
                                Extras
                            );
                        false ->
                            xa_be_a64_split_call_args(
                                al_cdr(Args),
                                Gidx,
                                al_wrap((Fidx + 1)),
                                Eidx,
                                Vmap,
                                Valtbl,
                                LocMap,
                                RegPairs,
                                al_cons(al_cons(DstReg, Op), ImmRegs),
                                Extras
                            )
                    end;
                    false -> case (not al_truthy(xa_be_a64_extra_arg_slot_ok_p(Eidx, Rk))) of
                        true -> error(("A64 call extra-args overflow at slot " ++ al_str(Eidx)));
                        false -> xa_be_a64_split_call_args(
                            al_cdr(Args),
                            Gidx,
                            al_wrap((Fidx + 1)),
                            al_wrap((Eidx + case al_truthy(SimdP) of
                                true -> 2;
                                false -> 1
                            end)),
                            Vmap,
                            Valtbl,
                            LocMap,
                            RegPairs,
                            ImmRegs,
                            al_cons([Eidx, Rk, Op], Extras)
                        )
                    end
                end;
                false -> case (Gidx < 8) of
                    true -> DstReg_1 = al_nth(Gidx, Targs),
                    case (Tag =:= var) of
                        true ->
                            Loc_1 = xa_be_a64_ra_loc(LocMap, xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(Op))),
                            xa_be_a64_split_call_args(
                                al_cdr(Args),
                                al_wrap((Gidx + 1)),
                                Fidx,
                                Eidx,
                                Vmap,
                                Valtbl,
                                LocMap,
                                al_cons(al_cons(DstReg_1, Loc_1), RegPairs),
                                ImmRegs,
                                Extras
                            );
                        false ->
                            xa_be_a64_split_call_args(
                                al_cdr(Args),
                                al_wrap((Gidx + 1)),
                                Fidx,
                                Eidx,
                                Vmap,
                                Valtbl,
                                LocMap,
                                RegPairs,
                                al_cons(al_cons(DstReg_1, Op), ImmRegs),
                                Extras
                            )
                    end;
                    false -> case (not al_truthy(xa_be_a64_extra_arg_slot_ok_p(Eidx, gpr))) of
                        true -> error(("A64 call extra-args overflow at slot " ++ al_str(Eidx)));
                        false ->
                            xa_be_a64_split_call_args(
                                al_cdr(Args),
                                al_wrap((Gidx + 1)),
                                Fidx,
                                al_wrap((Eidx + 1)),
                                Vmap,
                                Valtbl,
                                LocMap,
                                RegPairs,
                                ImmRegs,
                                al_cons([Eidx, gpr, Op], Extras)
                            )
                    end
                end
            end
    end.

%% Store each overflow call argument (>8 GPR / >8 FPR) directly into `[x28 + 512 + 8*eidx]` via `xzr`, live regs, or `x16`.
xa_be_a64_store_extra_call_args_loop(Extras, LastC, LocMap, Vmap, Fr, DataMap, St) ->
    case (Extras =:= nil orelse Extras =:= []) of
        true -> St;
        false ->
            It = al_car(Extras),
            Eidx = al_nth(0, It),
            Rk = al_nth(1, It),
            _Chk = case al_truthy(xa_be_a64_extra_arg_slot_ok_p(Eidx, Rk)) of
                true -> nil;
                false -> error(("A64 call extra-args overflow at slot " ++ al_str(Eidx)))
            end,
            Op = al_nth(2, It),
            Off = al_wrap((512 + al_wrap((8 * Eidx)))),
            Tag = xa_air_v_op_tag(Op),
            case ((Rk =:= simd) orelse (Rk =:= fp)) of
                true -> Wk = case (Rk =:= simd) of
                    true -> q;
                    false -> d
                end,
                Xl = case (Tag =:= var) of
                    true -> xa_be_a64_vreg_loc(xa_air_v_op_arg1(Op), LocMap, Vmap, Fr);
                    false -> nil
                end,
                Fid = case ((is_list(Xl) andalso Xl =/= []) andalso (al_car(Xl) =:= fpr)) of
                    true -> al_cdr(Xl);
                    false -> -1
                end,
                St1 = case (Fid >= 0) of
                    true -> xa_be_a64_emit_store_off(Wk, Fid, 28, Off, 17, St);
                    false ->
                        _Th1 = St,
                        _Th2 = xa_be_a64_load_op_fpr(Op, 30, LocMap, Vmap, Fr, DataMap, _Th1),
                        xa_be_a64_emit_store_off(Wk, 30, 28, Off, 17, _Th2)
                end,
                xa_be_a64_store_extra_call_args_loop(
                    al_cdr(Extras),
                    case (Fid >= 0) of
                        true -> LastC;
                        false -> nil
                    end,
                    LocMap,
                    Vmap,
                    Fr,
                    DataMap,
                    St1
                );
                false -> case ((Tag =:= 'imm-i') andalso (xa_air_v_op_arg1(Op) =:= 0)) of
                    true -> xa_be_a64_store_extra_call_args_loop(
                        al_cdr(Extras),
                        LastC,
                        LocMap,
                        Vmap,
                        Fr,
                        DataMap,
                        xa_be_a64_emit_store_off(x, 31, 28, Off, 17, St)
                    );
                    false -> case (Tag =:= 'imm-i') of
                        true -> Iv = xa_air_v_op_arg1(Op),
                        _Th1_1 = case (LastC =:= Iv) of
                            true -> St;
                            false -> xa_be_a64_load_const_reg(Op, 16, nil, DataMap, St)
                        end,
                        _Th2_1 = xa_be_a64_emit_store_off(x, 16, 28, Off, 17, _Th1_1),
                        xa_be_a64_store_extra_call_args_loop(al_cdr(Extras), Iv, LocMap, Vmap, Fr, DataMap, _Th2_1);
                        false -> case (Tag =:= var) of
                            true -> Xl_1 = xa_be_a64_vreg_loc(xa_air_v_op_arg1(Op), LocMap, Vmap, Fr),
                            Gid = case ((is_list(Xl_1) andalso Xl_1 =/= []) andalso
                                (al_car(Xl_1) =:= gpr) andalso
                                (not (al_cdr(Xl_1) =:= 16)) andalso
                                (not (al_cdr(Xl_1) =:= 17))) of
                                true -> al_cdr(Xl_1);
                                false -> -1
                            end,
                            St1_1 = case (Gid >= 0) of
                                true -> xa_be_a64_emit_store_off(x, Gid, 28, Off, 17, St);
                                false ->
                                    _Th1_2 = St,
                                    _Th2_2 = xa_be_a64_load_gpr(Xl_1, 16, _Th1_2),
                                    xa_be_a64_emit_store_off(x, 16, 28, Off, 17, _Th2_2)
                            end,
                            xa_be_a64_store_extra_call_args_loop(
                                al_cdr(Extras),
                                case (Gid >= 0) of
                                    true -> LastC;
                                    false -> nil
                                end,
                                LocMap,
                                Vmap,
                                Fr,
                                DataMap,
                                St1_1
                            );
                            false -> St1_2 = begin
                                _Th1_3 = St,
                                _Th2_3 = xa_be_a64_load_op_gpr(Op, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_3),
                                xa_be_a64_emit_store_off(x, 16, 28, Off, 17, _Th2_3)
                            end,
                            xa_be_a64_store_extra_call_args_loop(al_cdr(Extras), nil, LocMap, Vmap, Fr, DataMap, St1_2)
                        end
                    end
                end
            end
    end.

%% Spill overflow call arguments into `[x28 + 512..]` and store the qword count in `[x28 + 200]`.
xa_be_a64_store_extra_call_args(Extras, NQwords, LocMap, Vmap, Fr, DataMap, St) ->
    case (Extras =:= nil orelse Extras =:= []) of
        true -> St;
        false ->
            _Th1 = St,
            _Th2 = xa_be_a64_store_extra_call_args_loop(Extras, nil, LocMap, Vmap, Fr, DataMap, _Th1),
            _Th3 = xa_be_a64_emit_imm64(16, NQwords, _Th2),
            xa_be_a64_emit(['str-x', 16, 28, 200], _Th3)
    end.

%% Load immediate GPR and FPR call arguments after register-to-register parcopies finish.
xa_be_a64_load_imm_call_args(ImmRegs, LocMap, Vmap, Fr, DataMap, St) ->
    case (ImmRegs =:= nil orelse ImmRegs =:= []) of
        true -> St;
        false ->
            It = al_car(ImmRegs),
            Rname = al_car(It),
            Op = al_cdr(It),
            Gid = xa_be_a64_gpr_id(Rname),
            case (Gid >= 0) of
                true ->
                    xa_be_a64_load_imm_call_args(
                        al_cdr(ImmRegs),
                        LocMap,
                        Vmap,
                        Fr,
                        DataMap,
                        xa_be_a64_load_const_reg(Op, Gid, nil, DataMap, St)
                    );
                false ->
                    Fid = xa_be_a64_fpr_id(Rname),
                    xa_be_a64_load_imm_call_args(
                        al_cdr(ImmRegs),
                        LocMap,
                        Vmap,
                        Fr,
                        DataMap,
                        xa_be_a64_load_op_fpr(Op, Fid, LocMap, Vmap, Fr, DataMap, St)
                    )
            end
    end.

%% Prepare arguments for a fixed-arity direct call: overflow args to `[x28 + 512..]`,
%% cycle-free parcopy into `x0..x7` / `d0..d7`, then immediate loads.
xa_be_a64_emit_fixed_args_setup(Args, ExtraPairs, Valtbl, LocMap, Vmap, Fr, DataMap, St) ->
    Sp = xa_be_a64_split_call_args(Args, 0, 0, 0, Vmap, Valtbl, LocMap, nil, nil, nil),
    RegPairs = xa_append_fast(al_nth(0, Sp), ExtraPairs),
    ImmRegs = al_nth(1, Sp),
    Extras = al_nth(2, Sp),
    NQwords = al_nth(3, Sp),
    St1 = xa_be_a64_store_extra_call_args(Extras, NQwords, LocMap, Vmap, Fr, DataMap, St),
    Movs = xa_be_a64_resolve_parcopy_fast(RegPairs),
    case ((is_list(Movs) andalso Movs =/= []) andalso (al_car(Movs) =:= err)) of
        true -> error(("A64 call parcopy error: " ++ al_nth(1, Movs)));
        false ->
            _Th1 = St1,
            _Th2 = xa_be_a64_emit_parcopy_movs(Movs, Fr, _Th1),
            xa_be_a64_load_imm_call_args(ImmRegs, LocMap, Vmap, Fr, DataMap, _Th2)
    end.

%% MV Return / Receive (MV_REG_COUNT = 8 -> x0..x7; overflow 8+ in [x28 + 232..])
%% Map multi-value return index 0..7 to its AAPCS64 return GPR (`"x0"`..`"x7"`).
xa_be_a64_mv_reg_for_idx(I) ->
    case I of
        0 -> "x0";
        1 -> "x1";
        2 -> "x2";
        3 -> "x3";
        4 -> "x4";
        5 -> "x5";
        6 -> "x6";
        7 -> "x7";
        _ -> nil
    end.

%% Fill live secondary multi-value destinations with tagged nil when the callee returned a single value.
xa_be_a64_emit_recv_fill_nil_xlocs(Xlocs, Lives, St) ->
    case ((Xlocs =:= nil orelse Xlocs =:= []) orelse (Lives =:= nil orelse Lives =:= [])) of
        true -> St;
        false ->
            xa_be_a64_emit_recv_fill_nil_xlocs(
                al_cdr(Xlocs),
                al_cdr(Lives),
                case al_truthy(al_car(Lives)) of
                    true -> xa_be_a64_store_const_xloc(al_car(Xlocs), ['imm-nil'], nil, nil, St);
                    false -> St
                end
            )
    end.

%% Build parcopy pairs moving secondary return values (`x1..x7`) into live destination locations.
xa_be_a64_mv_build_parcopy_1to7(RawLocs, Lives, Idx, Acc) ->
    case ((RawLocs =:= nil orelse RawLocs =:= []) orelse
        (Lives =:= nil orelse Lives =:= []) orelse
        (Idx >= 8)) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(al_car(Lives)) of
            true -> xa_be_a64_mv_build_parcopy_1to7(
                al_cdr(RawLocs),
                al_cdr(Lives),
                al_wrap((Idx + 1)),
                al_cons(al_cons(al_car(RawLocs), xa_be_a64_mv_reg_for_idx(Idx)), Acc)
            );
            false -> xa_be_a64_mv_build_parcopy_1to7(al_cdr(RawLocs), al_cdr(Lives), al_wrap((Idx + 1)), Acc)
        end
    end.

%% Check whether any live flag in `lives` is truthy within the first `cnt` entries.
xa_be_a64_any_live_in_n_p(Lives, Cnt) ->
    case ((Lives =:= nil orelse Lives =:= []) orelse (Cnt =< 0)) of
        true -> nil;
        false -> case al_truthy(al_car(Lives)) of
            true -> true;
            false -> xa_be_a64_any_live_in_n_p(al_cdr(Lives), al_wrap((Cnt - 1)))
        end
    end.

%% Clamp live secondary return registers (`x1..x{max-reg}`) to tagged nil (`x16 = 7`) using `csel` against `mv-count`.
xa_be_a64_clamp_mv_regs_loop(Idx, MaxReg, Lives, St) ->
    case ((Idx > MaxReg) orelse (Lives =:= nil orelse Lives =:= [])) of
        true -> St;
        false ->
            xa_be_a64_clamp_mv_regs_loop(
                al_wrap((Idx + 1)),
                MaxReg,
                al_cdr(Lives),
                case al_truthy(al_car(Lives)) of
                    true ->
                        _Th1 = St,
                        _Th2 = xa_be_a64_emit(['cmp-i', 17, Idx], _Th1),
                        xa_be_a64_emit([csel, Idx, Idx, 16, "gt"], _Th2);
                    false -> St
                end
            )
    end.

%% Bounds-check multi-value return index >=8 against the 4-qword thread-context mv-roots area (TC 232..263).
xa_be_a64_mv_off_ok_p(Idx) ->
    (al_wrap((232 + al_wrap((8 * al_wrap((Idx - 8)))))) < 264).

%% Verify FP/SIMD return count fits within `d0..d7` (max 8 registers).
xa_be_a64_fp_ret_count_ok_p(N) ->
    (N =< 8).

%% Receive multi-value return slots 8..11 from `[x28 + 232..256]`, clamping missing values to nil via `mv-count`.
xa_be_a64_emit_recv_mv_extra_8plus(Xlocs, Lives, Idx, Fr, St) ->
    case ((Xlocs =:= nil orelse Xlocs =:= []) orelse (Lives =:= nil orelse Lives =:= [])) of
        true -> St;
        false -> case (not al_truthy(xa_be_a64_mv_off_ok_p(Idx))) of
            true -> error(("A64 MV recv overflow: mv-roots max 4 qwords (TC 232..263), got idx " ++ al_str(Idx)));
            false -> case (not al_truthy(al_car(Lives))) of
                true -> xa_be_a64_emit_recv_mv_extra_8plus(al_cdr(Xlocs), al_cdr(Lives), al_wrap((Idx + 1)), Fr, St);
                false -> Xloc = al_car(Xlocs),
                Tmp1 = xa_be_a64_fr_tmp1(Fr),
                TcOff = al_wrap((232 + al_wrap((8 * al_wrap((Idx - 8)))))),
                LnilR = xa_be_a64_new_lbl(".Lmv8n_", St),
                Lnil = al_car(LnilR),
                LdoneR = xa_be_a64_new_lbl(".Lmv8d_", al_cdr(LnilR)),
                Ldone = al_car(LdoneR),
                St1 = begin
                    _Th1 = al_cdr(LdoneR),
                    _Th2 = xa_be_a64_emit_load_off(x, 16, 29, Tmp1, 17, _Th1),
                    _Th3 = xa_be_a64_emit(['cmp-i', 16, Idx], _Th2),
                    xa_be_a64_emit([bcond, "le", Lnil], _Th3)
                end,
                St2 = case (al_car(Xloc) =:= gpr) of
                    true -> xa_be_a64_emit_load_off(x, al_cdr(Xloc), 28, TcOff, 17, St1);
                    false ->
                        _Th1_1 = St1,
                        _Th2_1 = xa_be_a64_emit_load_off(x, 16, 28, TcOff, 17, _Th1_1),
                        xa_be_a64_store_gpr(Xloc, 16, _Th2_1)
                end,
                St3 = begin
                    _Th1_2 = St2,
                    _Th2_2 = xa_be_a64_emit([b, Ldone], _Th1_2),
                    _Th3_1 = xa_be_a64_emit([lbl, Lnil], _Th2_2),
                    _Th4 = xa_be_a64_store_const_xloc(Xloc, ['imm-nil'], nil, nil, _Th3_1),
                    xa_be_a64_emit([lbl, Ldone], _Th4)
                end,
                xa_be_a64_emit_recv_mv_extra_8plus(al_cdr(Xlocs), al_cdr(Lives), al_wrap((Idx + 1)), Fr, St3)
            end
        end
    end.

%% Skip the first `n` elements of a list (used to slice return destinations 8+).
xa_be_a64_drop_first_n(Xs, N) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (N =< 0)) of
        true -> Xs;
        false -> xa_be_a64_drop_first_n(al_cdr(Xs), al_wrap((N - 1)))
    end.

%% Return true when `dsts` has any used GPR destination beyond the first GPR return lane (requiring full MV receive).
xa_be_a64_dsts_need_mv_p(Dsts, UseCntM, SeenG0) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> nil;
        false ->
            D = al_car(Dsts),
            Rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(xa_air_v_dst_type(D))),
            case ((Rk =:= fp) orelse (Rk =:= simd)) of
                true -> xa_be_a64_dsts_need_mv_p(al_cdr(Dsts), UseCntM, SeenG0);
                false -> case (not al_truthy(SeenG0)) of
                    true -> xa_be_a64_dsts_need_mv_p(al_cdr(Dsts), UseCntM, true);
                    false -> case ((UseCntM =:= nil orelse UseCntM =:= []) orelse
                        al_truthy(xa_be_a64_use_cnt_has(UseCntM, xa_air_v_dst_name(D)))) of
                        true -> true;
                        false -> xa_be_a64_dsts_need_mv_p(al_cdr(Dsts), UseCntM, true)
                    end
                end
            end
    end.

%% Clamp live secondary return registers (`x1..x{max-reg}`) to tagged nil (`x16 = 7`) using a monotonic
%% `ccmp-i`/`csel` cascade: the first live lane tests `eq` (`mv_marker == x29`), and each later lane chains `gt`.
% local
xa_be_a64_clamp_mv_ccmp_loop(Idx, MaxReg, Lives, Cc, St) ->
    case ((Idx > MaxReg) orelse (Lives =:= nil orelse Lives =:= [])) of
        true -> St;
        false -> case al_truthy(al_car(Lives)) of
            true -> xa_be_a64_clamp_mv_ccmp_loop(
                al_wrap((Idx + 1)),
                MaxReg,
                al_cdr(Lives),
                "gt",
                begin
                    _Th1 = St,
                    _Th2 = xa_be_a64_emit(['ccmp-i', 17, Idx, 4, Cc], _Th1),
                    xa_be_a64_emit([csel, Idx, Idx, 16, "gt"], _Th2)
                end
            );
            false -> xa_be_a64_clamp_mv_ccmp_loop(al_wrap((Idx + 1)), MaxReg, al_cdr(Lives), Cc, St)
        end
    end.

%% Cycle-free multi-value GPR receiver shared by calls and catch handlers: checks `[x28+224] == x29`,
%% nil-clamps only live `x1..x{min(n-1,7)}` branchlessly via `ldp`+`ccmp-i`+`csel` (for `n <= 8`), runs unified
%% `x0..x7` parcopy (zero tmp0 spill), loads 8..11 if present, and clears marker.
%% When no lane beyond lane 0 is live and n <= 12 (so >12 lanes still hit the overflow error), emits only the lane-0 store + marker clear.
xa_be_a64_emit_mv_gpr_recv_core(RaLocs, Xlocs, LiveFlags, Fr, SkipClearMarkerP, St) ->
    N = xa_list_len(Xlocs),
    Xloc0 = al_car(Xlocs),
    Live0 = al_car(LiveFlags),
    MaxReg = case (N > 8) of
        true -> 7;
        false -> al_wrap((N - 1))
    end,
    Rest8 = xa_be_a64_drop_first_n(Xlocs, 8),
    Rest8L = xa_be_a64_drop_first_n(LiveFlags, 8),
    Need8plus = case (xa_list_len(Rest8) > 4) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_be_a64_any_live_in_n_p(Rest8L, 4)
    end,
    NeedClamp = xa_be_a64_any_live_in_n_p(al_cdr(LiveFlags), MaxReg),
    case ((not al_truthy(NeedClamp)) andalso (not al_truthy(Need8plus))) of
        true -> St1 = case al_truthy(Live0) of
            true -> xa_be_a64_store_gpr(Xloc0, 0, St);
            false -> St
        end,
        case al_truthy(SkipClearMarkerP) of
            true -> St1;
            false -> xa_be_a64_emit(['str-x', 31, 28, 224], St1)
        end;
        false -> case (not al_truthy(Need8plus)) of
            true -> Pairs07 = xa_be_a64_mv_build_parcopy_1to7(RaLocs, LiveFlags, 0, nil),
            Movs07 = xa_be_a64_resolve_parcopy_fast(Pairs07),
            St1_1 = begin
                _Th1 = St,
                _Th2 = xa_be_a64_emit(['ldp-off', 17, 16, 28, 27], _Th1),
                _Th3 = xa_be_a64_emit(['cmp-r', 16, 29], _Th2),
                _Th4 = xa_be_a64_emit([movz, 16, 7, 0], _Th3),
                xa_be_a64_clamp_mv_ccmp_loop(1, MaxReg, al_cdr(LiveFlags), "eq", _Th4)
            end,
            St2 = case ((is_list(Movs07) andalso Movs07 =/= []) andalso (al_car(Movs07) =:= err)) of
                true -> error(("A64 MV recv parcopy error: " ++ al_nth(1, Movs07)));
                false -> xa_be_a64_emit_parcopy_movs(Movs07, Fr, St1_1)
            end,
            case al_truthy(SkipClearMarkerP) of
                true -> St2;
                false -> xa_be_a64_emit(['str-x', 31, 28, 224], St2)
            end;
            false -> LsngR = xa_be_a64_new_lbl(".Lmvsng_", St),
            Lsng = al_car(LsngR),
            LdoneR = xa_be_a64_new_lbl(".Lmvdon_", al_cdr(LsngR)),
            Ldone = al_car(LdoneR),
            Tmp1 = xa_be_a64_fr_tmp1(Fr),
            Pairs07_1 = xa_be_a64_mv_build_parcopy_1to7(RaLocs, LiveFlags, 0, nil),
            Movs07_1 = xa_be_a64_resolve_parcopy_fast(Pairs07_1),
            St1a = begin
                _Th1_1 = al_cdr(LdoneR),
                _Th2_1 = xa_be_a64_emit(['ldr-x', 16, 28, 224], _Th1_1),
                _Th3_1 = xa_be_a64_emit(['cmp-r', 16, 29], _Th2_1),
                xa_be_a64_emit([bcond, "ne", Lsng], _Th3_1)
            end,
            St1b = xa_be_a64_emit(['ldr-x', 17, 28, 216], St1a),
            St1c = xa_be_a64_emit_store_off(x, 17, 29, Tmp1, 17, St1b),
            St1_2 = case al_truthy(NeedClamp) of
                true ->
                    _Th1_2 = St1c,
                    _Th2_2 = xa_be_a64_emit([movz, 16, 7, 0], _Th1_2),
                    xa_be_a64_clamp_mv_regs_loop(1, MaxReg, al_cdr(LiveFlags), _Th2_2);
                false -> St1c
            end,
            St2_1 = case ((is_list(Movs07_1) andalso Movs07_1 =/= []) andalso (al_car(Movs07_1) =:= err)) of
                true -> error(("A64 MV recv parcopy error: " ++ al_nth(1, Movs07_1)));
                false -> xa_be_a64_emit_parcopy_movs(Movs07_1, Fr, St1_2)
            end,
            St3 = xa_be_a64_emit_recv_mv_extra_8plus(Rest8, Rest8L, 8, Fr, St2_1),
            St5 = begin
                _Th1_3 = St3,
                _Th2_3 = xa_be_a64_emit([b, Ldone], _Th1_3),
                xa_be_a64_emit([lbl, Lsng], _Th2_3)
            end,
            St6 = case al_truthy(Live0) of
                true -> xa_be_a64_store_gpr(Xloc0, 0, St5);
                false -> St5
            end,
            St7 = begin
                _Th1_4 = St6,
                _Th2_4 = xa_be_a64_emit_recv_fill_nil_xlocs(al_cdr(Xlocs), al_cdr(LiveFlags), _Th1_4),
                xa_be_a64_emit([lbl, Ldone], _Th2_4)
            end,
            case al_truthy(SkipClearMarkerP) of
                true -> St7;
                false -> xa_be_a64_emit(['str-x', 31, 28, 224], St7)
            end
        end
    end.

%% Check whether a named vreg is live according to RA intervals.
xa_be_a64_vname_live_p(Vname, Vmap, LiveM) ->
    Vid = xa_air_ra_vmap_get(Vmap, Vname),
    ((not (Vid =:= nil orelse Vid =:= [])) andalso maps:is_key(Vid, LiveM)).

%% Partition call return destinations into GPR return lanes and `d0..d7` FP/SIMD parcopy pairs,
%% marking zero-use destinations dead when `use-cnt-m` is supplied.
xa_be_a64_split_recv_dsts_ex(Dsts, LocMap, Vmap, Fr, UseCntM, Fidx, GprRa, GprXl, GprLive, FpPairs) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> [lists:reverse(GprRa), lists:reverse(GprXl), lists:reverse(GprLive), lists:reverse(FpPairs)];
        false ->
            D = al_car(Dsts),
            Dname = xa_air_v_dst_name(D),
            Dty = xa_air_v_dst_type(D),
            Rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(Dty)),
            FpOrSimd = ((Rk =:= fp) orelse (Rk =:= simd)),
            Vid = xa_air_ra_vmap_get(Vmap, Dname),
            LiveP = case maps:is_key(Vid, xa_be_a64_fr_live_m(Fr)) of
                true ->
                    case (UseCntM =:= nil orelse UseCntM =:= []) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_be_a64_use_cnt_has(UseCntM, Dname)
                    end;
                false -> nil
            end,
            Loc0 = xa_be_a64_ra_loc(LocMap, Vid),
            Loc = case ((Rk =:= simd) andalso al_truthy(xa_air_ra_raw_slot_p(Loc0))) of
                true -> ['simd-slot', al_nth(1, Loc0)];
                false -> Loc0
            end,
            Tfp = ["d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"],
            case al_truthy(FpOrSimd) of
                true ->
                    case (not al_truthy(xa_be_a64_fp_ret_count_ok_p(al_wrap((Fidx + 1))))) of
                        true -> error(("A64 recv FP overflow: max 8 FP/SIMD return regs, got idx " ++ al_str(Fidx)));
                        false ->
                            Np = case al_truthy(LiveP) of
                                true -> al_cons(al_cons(Loc, al_nth(Fidx, Tfp)), FpPairs);
                                false -> FpPairs
                            end,
                            xa_be_a64_split_recv_dsts_ex(
                                al_cdr(Dsts),
                                LocMap,
                                Vmap,
                                Fr,
                                UseCntM,
                                al_wrap((Fidx + 1)),
                                GprRa,
                                GprXl,
                                GprLive,
                                Np
                            )
                    end;
                false ->
                    xa_be_a64_split_recv_dsts_ex(
                        al_cdr(Dsts),
                        LocMap,
                        Vmap,
                        Fr,
                        UseCntM,
                        Fidx,
                        al_cons(Loc, GprRa),
                        al_cons(xa_be_a64_resolve_loc(Loc, Fr), GprXl),
                        al_cons(LiveP, GprLive),
                        FpPairs
                    )
            end
    end.

%% Partition call return destinations into GPR return lanes and `d0..d7` FP/SIMD parcopy pairs.
xa_be_a64_split_recv_dsts(Dsts, LocMap, Vmap, Fr, Fidx, GprRa, GprXl, GprLive, FpPairs) ->
    xa_be_a64_split_recv_dsts_ex(Dsts, LocMap, Vmap, Fr, nil, Fidx, GprRa, GprXl, GprLive, FpPairs).

%% `l.fmin` / `l.fmax` (exact `(a < b) ? a : b` / `(a > b) ? a : b`, the select xa-air-opt-l-fminmax-fn fuses) as
%% `fcmp a, b` + `fcsel d, a, b, mi|gt`: an unordered compare sets NZCV to 0011, so `mi` (N) is the ordered less-than
%% and `gt` (Z=0 and N=V) the ordered greater-than, each picking `b` on NaN and on equal (signed-zero) operands
%% exactly as x86-64 minsd/maxsd. Operands outside an FPR use the d30/d31 scratch pair.
xa_be_a64_emit_fminmax(Opstr, DstXloc, OpA, OpB, LocMap, Vmap, Fr, DataMap, St) ->
    Dx = xa_be_a64_op_fpr_id(DstXloc),
    Ax = xa_be_a64_op_fpr_reg(OpA, LocMap, Vmap, Fr),
    Bx = xa_be_a64_op_fpr_reg(OpB, LocMap, Vmap, Fr),
    RD = case (Dx >= 0) of
        true -> Dx;
        false -> 30
    end,
    Ra = case (Ax >= 0) of
        true -> Ax;
        false -> 30
    end,
    Rb = case (Bx >= 0) of
        true -> Bx;
        false -> 31
    end,
    S0 = case (Ax >= 0) of
        true -> St;
        false -> xa_be_a64_load_op_fpr_typed(OpA, "f64", Ra, LocMap, Vmap, Fr, DataMap, St)
    end,
    S1 = case (Bx >= 0) of
        true -> S0;
        false -> xa_be_a64_load_op_fpr_typed(OpB, "f64", Rb, LocMap, Vmap, Fr, DataMap, S0)
    end,
    _Th1 = S1,
    _Th2 = xa_be_a64_emit(['fcmp-d', Ra, Rb], _Th1),
    _Th3 = xa_be_a64_emit(
        [
            'fcsel-d',
            RD,
            Ra,
            Rb,
            case (Opstr =:= "l.fmin") of
                true -> "mi";
                false -> "gt"
            end
        ],
        _Th2
    ),
    xa_be_a64_store_fpr(DstXloc, RD, Fr, _Th3).

%% Lower single- or multi-value call return reception across FPR and GPR/TC lanes, skipping unused MV lanes.
xa_be_a64_emit_recv_results_ex(Dsts, LocMap, Vmap, Fr, UseCntM, St) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> St;
        false ->
            Sp = xa_be_a64_split_recv_dsts_ex(Dsts, LocMap, Vmap, Fr, UseCntM, 0, nil, nil, nil, nil),
            GprRa = al_nth(0, Sp),
            GprXl = al_nth(1, Sp),
            GprLive = al_nth(2, Sp),
            FpPairs = al_nth(3, Sp),
            FpMovs = xa_be_a64_resolve_parcopy_fast(FpPairs),
            St1 = case ((is_list(FpMovs) andalso FpMovs =/= []) andalso (al_car(FpMovs) =:= err)) of
                true -> error(("A64 recv FP parcopy error: " ++ al_nth(1, FpMovs)));
                false -> xa_be_a64_emit_parcopy_movs(FpMovs, Fr, St)
            end,
            Ng = xa_list_len(GprXl),
            case (Ng =:= 0) of
                true -> St1;
                false -> case (Ng =:= 1) of
                    true -> case al_truthy(al_car(GprLive)) of
                        true -> xa_be_a64_store_gpr(al_car(GprXl), 0, St1);
                        false -> St1
                    end;
                    false -> xa_be_a64_emit_mv_gpr_recv_core(GprRa, GprXl, GprLive, Fr, nil, St1)
                end
            end
    end.

%% Lower single- or multi-value call return reception across both FPR and GPR/TC return lanes.
xa_be_a64_emit_recv_results(Dsts, LocMap, Vmap, Fr, St) ->
    xa_be_a64_emit_recv_results_ex(Dsts, LocMap, Vmap, Fr, nil, St).

%% Compute the base pointer to GC-staged argv slots (or 0 when `argc == 0`) into `reg`.
xa_be_a64_emit_argv_ptr(Reg, Argc, Fr, St) ->
    case (Argc =:= 0) of
        true -> xa_be_a64_emit([movz, Reg, 0, 0], St);
        false -> xa_be_a64_emit_add_off(Reg, 29, xa_be_a64_stage_argv_off(Fr, Argc), 17, St)
    end.

%% Check whether all closure-call arguments are GPR/val (eligible for the inline direct `blr` fast path).
xa_be_a64_args_all_gpr_p(Args, Valtbl) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false ->
            Oty = xa_air_v_op_type(al_car(Args), Valtbl),
            Rk = xa_air_ra_rep_kind(
                xa_air_ra_norm_rep(
                    case (Oty =:= nil orelse Oty =:= []) of
                        true -> "val";
                        false -> Oty
                    end
                )
            ),
            case ((Rk =:= fp) orelse (Rk =:= simd)) of
                true -> nil;
                false -> xa_be_a64_args_all_gpr_p(al_cdr(Args), Valtbl)
            end
    end.

%% Stage already-materialized AAPCS64 argument registers `x0..x(argc-1)` into GC staging slots for the `call.clo` slow path.
% local
xa_be_a64_stage_argv_regs_loop(J, Argc, Fr, St) ->
    case (J >= Argc) of
        true -> St;
        false ->
            Off = xa_be_a64_gc_slot_off(al_wrap((xa_be_a64_fr_stage_start(Fr) + al_wrap((al_wrap((Argc - 1)) - J))))),
            xa_be_a64_stage_argv_regs_loop(
                al_wrap((J + 1)),
                Argc,
                Fr,
                xa_be_a64_emit_store_off(x, J, 29, Off, 17, St)
            )
    end.

%% Lower `call.clo` / `h.mv.call`: inline tag-4 + arity check with direct `blr` for <=8 GPR args,
%% falling back to GC-staged argv + `rt_call_clo` for variadic, mismatched, or multi-value calls.
xa_be_a64_emit_call_clo_ex(Dsts, Args, LocMap, Vmap, Fr, Valtbl, DataMap, UseCntM, St) ->
    OpClo = al_car(Args),
    Cargs = al_cdr(Args),
    Argc = xa_list_len(Cargs),
    case ((Argc =< 8) andalso
        (xa_list_len(Dsts) =< 1) andalso
        al_truthy(xa_be_a64_args_all_gpr_p(Cargs, Valtbl))) of
        true ->
            LslowR = xa_be_a64_new_lbl(".Lccslw_", St),
            Lslow = al_car(LslowR),
            LdoneR = xa_be_a64_new_lbl(".Lccdn_", al_cdr(LslowR)),
            Ldone = al_car(LdoneR),
            St0 = al_cdr(LdoneR),
            CloPair = case (xa_air_v_op_tag(OpClo) =:= var) of
                true -> [al_cons("x9", xa_be_a64_ra_loc(LocMap, xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(OpClo))))];
                false -> nil
            end,
            St1 = xa_be_a64_emit_fixed_args_setup(Cargs, CloPair, Valtbl, LocMap, Vmap, Fr, DataMap, St0),
            St2 = case (xa_air_v_op_tag(OpClo) =:= var) of
                true -> St1;
                false -> xa_be_a64_load_op_gpr(OpClo, 9, LocMap, Vmap, Fr, nil, DataMap, St1)
            end,
            St3a = begin
                _Th1 = St2,
                _Th2 = xa_be_a64_emit(['and-bm', 17, 9, 0, 2], _Th1),
                _Th3 = xa_be_a64_emit(['cmp-i', 17, 4], _Th2),
                _Th4 = xa_be_a64_emit([bcond, "ne", Lslow], _Th3),
                xa_be_a64_emit(['ldur-x', 17, 9, 12], _Th4)
            end,
            St3 = case (Argc =:= 0) of
                true -> xa_be_a64_emit([cbnz, 17, Lslow], St3a);
                false ->
                    _Th1_1 = St3a,
                    _Th2_1 = xa_be_a64_emit(['cmp-i', 17, Argc], _Th1_1),
                    xa_be_a64_emit([bcond, "ne", Lslow], _Th2_1)
            end,
            St4 = begin
                _Th1_2 = St3,
                _Th2_2 = xa_be_a64_emit(['ldur-x', 16, 9, 4], _Th1_2),
                _Th3_1 = xa_be_a64_emit([blr, 16], _Th2_2),
                xa_be_a64_emit([lbl, Ldone], _Th3_1)
            end,
            St5a = xa_be_a64_stage_argv_regs_loop(
                0,
                Argc,
                Fr,
                [al_cons([lbl, Lslow], al_nth(1, St4)), al_nth(0, St4), al_nth(2, St4)]
            ),
            St5b = begin
                _Th1_3 = St5a,
                _Th2_3 = xa_be_a64_emit(['mov-rr', 0, 9], _Th1_3),
                _Th3_2 = xa_be_a64_emit_imm64(1, Argc, _Th2_3),
                _Th4_1 = xa_be_a64_emit_argv_ptr(2, Argc, Fr, _Th3_2),
                _Th5 = xa_be_a64_emit([bl, "rt_call_clo"], _Th4_1),
                _Th6 = xa_be_a64_scrub_stage_slots(Argc, Fr, _Th5),
                xa_be_a64_emit([b, Ldone], _Th6)
            end,
            St5 = [al_nth(1, St5b), al_nth(0, St5b), al_nth(2, St5b)],
            xa_be_a64_emit_recv_results_ex(Dsts, LocMap, Vmap, Fr, UseCntM, St5);
        false ->
            St0_1 = case al_truthy(xa_be_a64_dsts_need_mv_p(Dsts, UseCntM, nil)) of
                true -> xa_be_a64_emit(['str-x', 31, 28, 224], St);
                false -> St
            end,
            St1_1 = xa_be_a64_stage_argv_loop(Cargs, 0, Argc, Fr, LocMap, Vmap, DataMap, St0_1),
            St2_1 = xa_be_a64_load_op_gpr(OpClo, 0, LocMap, Vmap, Fr, nil, DataMap, St1_1),
            _Th1_5 = begin
                _Th1_4 = St2_1,
                _Th2_4 = xa_be_a64_emit_imm64(1, Argc, _Th1_4),
                _Th3_3 = xa_be_a64_emit_argv_ptr(2, Argc, Fr, _Th2_4),
                xa_be_a64_emit([bl, "rt_call_clo"], _Th3_3)
            end,
            _Th2_5 = xa_be_a64_scrub_stage_slots(Argc, Fr, _Th1_5),
            xa_be_a64_emit_recv_results_ex(Dsts, LocMap, Vmap, Fr, UseCntM, _Th2_5)
    end.

%% Lower `call.clo` / `h.mv.call` using conservative full-MV reception when use counts are absent.
xa_be_a64_emit_call_clo(Dsts, Args, LocMap, Vmap, Fr, Valtbl, DataMap, St) ->
    xa_be_a64_emit_call_clo_ex(Dsts, Args, LocMap, Vmap, Fr, Valtbl, DataMap, nil, St).

%% Lower `call.rt` via GC-staged `(argc, argv)` for variadic runtime entries or fixed AAPCS64 register setup.
xa_be_a64_emit_call_rt_ex(Dsts, Args, LocMap, Vmap, Fr, Valtbl, DataMap, UseCntM, St) ->
    RtName = xa_air_v_callee_name(Args),
    Cargs = al_cdr(Args),
    VarP = xa_be_a64_rt_variadic_p(RtName),
    St0 = case al_truthy(xa_be_a64_dsts_need_mv_p(Dsts, UseCntM, nil)) of
        true -> xa_be_a64_emit(['str-x', 31, 28, 224], St);
        false -> St
    end,
    case al_truthy(VarP) of
        true ->
            Argc = xa_list_len(Cargs),
            St1 = xa_be_a64_stage_argv_loop(Cargs, 0, Argc, Fr, LocMap, Vmap, DataMap, St0),
            _Th1_1 = begin
                _Th1 = St1,
                _Th2 = xa_be_a64_emit_imm64(0, Argc, _Th1),
                _Th3 = xa_be_a64_emit_argv_ptr(1, Argc, Fr, _Th2),
                xa_be_a64_emit([bl, RtName], _Th3)
            end,
            _Th2_1 = xa_be_a64_scrub_stage_slots(Argc, Fr, _Th1_1),
            xa_be_a64_emit_recv_results_ex(Dsts, LocMap, Vmap, Fr, UseCntM, _Th2_1);
        false ->
            St1_1 = begin
                _Th1_2 = St0,
                _Th2_2 = xa_be_a64_emit_fixed_args_setup(Cargs, nil, Valtbl, LocMap, Vmap, Fr, DataMap, _Th1_2),
                xa_be_a64_emit([bl, RtName], _Th2_2)
            end,
            xa_be_a64_emit_recv_results_ex(Dsts, LocMap, Vmap, Fr, UseCntM, St1_1)
    end.

%% Lower `call.rt` using conservative full-MV reception when use counts are absent.
xa_be_a64_emit_call_rt(Dsts, Args, LocMap, Vmap, Fr, Valtbl, DataMap, St) ->
    xa_be_a64_emit_call_rt_ex(Dsts, Args, LocMap, Vmap, Fr, Valtbl, DataMap, nil, St).

%% Stage the arguments of a direct `call` / `call.u` instruction `ins` (operands `args`, callee first) into
%% `x0..x7` / `d0..d7` (+ Tier-1 `d16..d23` / Tier-2 `[sp + 8*j]` when `ins` carries `(attr abi ...)`).
xa_be_a64_call_stage_args(Ins, Args, Valtbl, LocMap, Vmap, Fr, DataMap, St) ->
    Lay = xa_air_int_call_layout(Ins, xa_air_ra_target_a64()),
    case (Lay =:= nil orelse Lay =:= []) of
        true -> xa_be_a64_emit_fixed_args_setup(al_cdr(Args), nil, Valtbl, LocMap, Vmap, Fr, DataMap, St);
        false -> xa_be_a64_emit_abi_args_setup(Lay, al_cdr(Args), nil, Valtbl, LocMap, Vmap, Fr, DataMap, nil, St)
    end.

%% Receive the results `dsts` of a direct call instruction `ins` from their ABI registers (direct parcopy for `raw-mv`).
xa_be_a64_call_recv(Ins, Dsts, LocMap, Vmap, Fr, UseCntM, St) ->
    case al_truthy(xa_air_int_call_raw_mv_p(Ins)) of
        true -> xa_be_a64_emit_recv_raw_mv(Dsts, LocMap, Vmap, Fr, UseCntM, St);
        false -> xa_be_a64_emit_recv_results_ex(Dsts, LocMap, Vmap, Fr, UseCntM, St)
    end.

%% Maximum Tier-2 outgoing slot count across all instructions of block `insts` from `i` to `n`.
xa_be_a64_tier2_max_insts(Insts, I, N, Tgt, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            M = case ((Op =:= "call") orelse (Op =:= "call.u")) of
                true -> xa_air_int_tier2_count(xa_air_int_call_layout(Ins, Tgt));
                false -> 0
            end,
            xa_be_a64_tier2_max_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Tgt,
                case (M > Acc) of
                    true -> M;
                    false -> Acc
                end
            )
    end.

%% Maximum Tier-2 outgoing slot count across all blocks of `blks` from `b` to `nb`.
xa_be_a64_tier2_max_blks(Blks, B, Nb, Tgt, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Insts = xa_air_blk_insts(al_at(Blks, B)),
            Acc1 = xa_be_a64_tier2_max_insts(Insts, 0, al_len(Insts), Tgt, Acc),
            xa_be_a64_tier2_max_blks(Blks, al_wrap((B + 1)), Nb, Tgt, Acc1)
    end.

%% Bytes of the outgoing Tier-2 argument area reserved at the bottom of the frame of AIR function `x`: the 16-byte
%% rounded maximum over its Tier-2 call sites, stored in the frame record (`fr-tier2-out-bytes`).
xa_be_a64_tier2_out_bytes(X) ->
    case (not ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= 'air-fn'))) of
        true -> 0;
        false ->
            Blks = xa_air_fn_blocks(X),
            xa_air_int_tier2_bytes(xa_be_a64_tier2_max_blks(Blks, 0, al_len(Blks), xa_air_ra_target_a64(), 0))
    end.

%% True when AArch64 MIR list `xs` loads any incoming Tier-2 parameter from `[x29 + disp]` (`disp >= 16`).
xa_be_a64_ir_has_tier2_in_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case (((Op =:= 'ldr-d') orelse (Op =:= 'ldr-x')) andalso
                al_pairp(al_cdr(al_cdr(al_cdr(Ins)))) andalso
                (al_nth(2, Ins) =:= 29) andalso
                (al_nth(3, Ins) >= 16)) of
                true -> true;
                false -> case (((Op =:= 'ldp-d-off') orelse (Op =:= 'ldp-off')) andalso
                    al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(Ins))))) andalso
                    (al_nth(3, Ins) =:= 29) andalso
                    (al_nth(4, Ins) >= 2)) of
                    true -> true;
                    false -> xa_be_a64_ir_has_tier2_in_p(al_cdr(Xs))
                end
            end
    end.

%% True when `x` (an AIR function or its MIR list) has incoming Tier-2 parameters and so must stay framed.
xa_be_a64_tier2_in_p(X) ->
    case ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= 'air-fn')) of
        true -> (xa_air_int_tier2_count(xa_air_int_fn_layout(X, xa_air_ra_target_a64())) > 0);
        false -> case (is_list(X) andalso X =/= []) of
            true -> xa_be_a64_ir_has_tier2_in_p(X);
            false -> nil
        end
    end.

%% Split AArch64 entry parameters under a `raw-f64-v2` layout `lay` into `(reg-pairs extras has-extra-p t2-loads)`.
xa_be_a64_entry_split_v2(Params, Pos, Lay, LocMap, Vmap, LiveM, Target, RegPairs, Extras, T2Loads, HasEx) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> [lists:reverse(RegPairs), lists:reverse(Extras), HasEx, lists:reverse(T2Loads)];
        false ->
            P = al_car(Params),
            Pname = xa_air_v_param_name(P),
            Vid0 = xa_air_ra_vmap_get(Vmap, Pname),
            Vid = case (Vid0 =:= nil orelse Vid0 =:= []) of
                true -> -1;
                false -> Vid0
            end,
            LiveP = ((Vid >= 0) andalso maps:is_key(Vid, LiveM)),
            Loc = case al_truthy(LiveP) of
                true -> xa_be_a64_ra_loc(LocMap, Vid);
                false -> nil
            end,
            Slot = xa_air_int_arg_slot(Lay, Pos),
            Kind = al_car(Slot),
            Targs = xa_air_ra_tgt_args(Target),
            case (Kind =:= gpr) of
                true -> xa_be_a64_entry_split_v2(
                    al_cdr(Params),
                    al_wrap((Pos + 1)),
                    Lay,
                    LocMap,
                    Vmap,
                    LiveM,
                    Target,
                    case (Loc =:= nil orelse Loc =:= []) of
                        true -> RegPairs;
                        false -> al_cons(al_cons(Loc, al_nth(al_nth(1, Slot), Targs)), RegPairs)
                    end,
                    Extras,
                    T2Loads,
                    HasEx
                );
                false -> case (Kind =:= fp) of
                    true -> xa_be_a64_entry_split_v2(
                        al_cdr(Params),
                        al_wrap((Pos + 1)),
                        Lay,
                        LocMap,
                        Vmap,
                        LiveM,
                        Target,
                        case (Loc =:= nil orelse Loc =:= []) of
                            true -> RegPairs;
                            false -> al_cons(al_cons(Loc, al_nth(1, Slot)), RegPairs)
                        end,
                        Extras,
                        T2Loads,
                        HasEx
                    );
                    false -> case (Kind =:= tier2) of
                        true -> xa_be_a64_entry_split_v2(
                            al_cdr(Params),
                            al_wrap((Pos + 1)),
                            Lay,
                            LocMap,
                            Vmap,
                            LiveM,
                            Target,
                            RegPairs,
                            Extras,
                            case (Loc =:= nil orelse Loc =:= []) of
                                true -> T2Loads;
                                false -> al_cons(al_cons(al_nth(1, Slot), Loc), T2Loads)
                            end,
                            HasEx
                        );
                        false -> case (Kind =:= extra) of
                            true -> xa_be_a64_entry_split_v2(
                                al_cdr(Params),
                                al_wrap((Pos + 1)),
                                Lay,
                                LocMap,
                                Vmap,
                                LiveM,
                                Target,
                                RegPairs,
                                case (Loc =:= nil orelse Loc =:= []) of
                                    true -> Extras;
                                    false -> al_cons([al_nth(1, Slot), al_nth(2, Slot), Loc], Extras)
                                end,
                                T2Loads,
                                true
                            );
                            false -> xa_be_a64_entry_split_v2(
                                al_cdr(Params),
                                al_wrap((Pos + 1)),
                                Lay,
                                LocMap,
                                Vmap,
                                LiveM,
                                Target,
                                RegPairs,
                                Extras,
                                T2Loads,
                                HasEx
                            )
                        end
                    end
                end
            end
    end.

%% Emit loads for incoming Tier-2 stack parameters from `[x29 + 16 + 8*j]` into their AArch64 RA locations.
xa_be_a64_load_tier2_params(T2Loads, Fr, St) ->
    case (T2Loads =:= nil orelse T2Loads =:= []) of
        true -> St;
        false ->
            It = al_car(T2Loads),
            J = al_car(It),
            Xloc = xa_be_a64_resolve_loc(al_cdr(It), Fr),
            Disp = al_wrap((16 + al_wrap((8 * J)))),
            St1 = case (al_car(Xloc) =:= fpr) of
                true -> xa_be_a64_emit(['ldr-d', al_cdr(Xloc), 29, Disp], St);
                false -> case (al_car(Xloc) =:= gpr) of
                    true -> xa_be_a64_emit(['ldr-x', al_cdr(Xloc), 29, Disp], St);
                    false -> _Th1 = St,
                    _Th2 = xa_be_a64_emit(['ldr-x', 16, 29, Disp], _Th1),
                    xa_be_a64_store_gpr(Xloc, 16, _Th2)
                end
            end,
            xa_be_a64_load_tier2_params(al_cdr(T2Loads), Fr, St1)
    end.

%% Emit entry parameter copies for an AArch64 `raw-f64-v2` function (Tier-1 `d16..d23` + Tier-2 `[x29 + 16 + 8*j]`).
xa_be_a64_emit_entry_params_v2(AirFn, RaRes, LocMap, Vmap, Fr, Target, CloSelfVids, St) ->
    Params = xa_air_fn_params(AirFn),
    LiveM = xa_be_a64_fr_live_m(Fr),
    Lay = xa_air_int_fn_layout(AirFn, Target),
    Sp = xa_be_a64_entry_split_v2(Params, 0, Lay, LocMap, Vmap, LiveM, Target, nil, nil, nil, nil),
    CloPairs = xa_be_a64_clo_self_pairs(CloSelfVids, LocMap, LiveM, nil),
    RegPairs = xa_append_fast(al_nth(0, Sp), CloPairs),
    Extras = al_nth(1, Sp),
    HasExtraP = al_nth(2, Sp),
    T2Loads = al_nth(3, Sp),
    Movs = xa_be_a64_resolve_parcopy_fast(RegPairs),
    case ((is_list(Movs) andalso Movs =/= []) andalso (al_car(Movs) =:= err)) of
        true -> error(("A64 entry v2 parcopy error: " ++ al_nth(1, Movs)));
        false ->
            _Th1 = St,
            _Th2 = xa_be_a64_emit_parcopy_movs(Movs, Fr, _Th1),
            _Th3 = xa_be_a64_load_extra_params(HasExtraP, Extras, Fr, _Th2),
            xa_be_a64_load_tier2_params(T2Loads, Fr, _Th3)
    end.

%% Split AArch64 call arguments `args` under layout `lay` into `(reg-pairs imm-regs extras max-e t2-stores)`.
xa_be_a64_split_call_args_lay(Args, Pos, Lay, Vmap, LocMap, Target, RegPairs, ImmRegs, Extras, MaxE, T2Stores) ->
    case (Args =:= nil orelse Args =:= []) of
        true ->
            [
                lists:reverse(RegPairs),
                lists:reverse(ImmRegs),
                lists:reverse(Extras),
                MaxE,
                lists:reverse(T2Stores)
            ];
        false ->
            Op = al_car(Args),
            Tag = xa_air_v_op_tag(Op),
            Slot = xa_air_int_arg_slot(Lay, Pos),
            Kind = al_car(Slot),
            Targs = xa_air_ra_tgt_args(Target),
            case ((Kind =:= gpr) orelse (Kind =:= fp)) of
                true -> DstReg = case (Kind =:= gpr) of
                    true -> al_nth(al_nth(1, Slot), Targs);
                    false -> al_nth(1, Slot)
                end,
                case (Tag =:= var) of
                    true ->
                        Loc = xa_be_a64_ra_loc(LocMap, xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(Op))),
                        xa_be_a64_split_call_args_lay(
                            al_cdr(Args),
                            al_wrap((Pos + 1)),
                            Lay,
                            Vmap,
                            LocMap,
                            Target,
                            al_cons(al_cons(DstReg, Loc), RegPairs),
                            ImmRegs,
                            Extras,
                            MaxE,
                            T2Stores
                        );
                    false ->
                        xa_be_a64_split_call_args_lay(
                            al_cdr(Args),
                            al_wrap((Pos + 1)),
                            Lay,
                            Vmap,
                            LocMap,
                            Target,
                            RegPairs,
                            al_cons(al_cons(DstReg, Op), ImmRegs),
                            Extras,
                            MaxE,
                            T2Stores
                        )
                end;
                false -> case (Kind =:= tier2) of
                    true -> xa_be_a64_split_call_args_lay(
                        al_cdr(Args),
                        al_wrap((Pos + 1)),
                        Lay,
                        Vmap,
                        LocMap,
                        Target,
                        RegPairs,
                        ImmRegs,
                        Extras,
                        MaxE,
                        al_cons(al_cons(al_nth(1, Slot), Op), T2Stores)
                    );
                    false -> case (Kind =:= extra) of
                        true -> Ei = al_nth(1, Slot),
                        Rk = al_nth(2, Slot),
                        Ne = al_wrap((Ei + case (Rk =:= simd) of
    true -> 2;
    false -> 1
end)),
                        xa_be_a64_split_call_args_lay(
                            al_cdr(Args),
                            al_wrap((Pos + 1)),
                            Lay,
                            Vmap,
                            LocMap,
                            Target,
                            RegPairs,
                            ImmRegs,
                            al_cons([Ei, Rk, Op], Extras),
                            case (Ne > MaxE) of
                                true -> Ne;
                                false -> MaxE
                            end,
                            T2Stores
                        );
                        false -> xa_be_a64_split_call_args_lay(
                            al_cdr(Args),
                            al_wrap((Pos + 1)),
                            Lay,
                            Vmap,
                            LocMap,
                            Target,
                            RegPairs,
                            ImmRegs,
                            Extras,
                            MaxE,
                            T2Stores
                        )
                    end
                end
            end
    end.

%% Store AArch64 Tier-2 call arguments into `[sp + 8*j]` using only `x16` (before Tier-1/ABI register parcopy).
xa_be_a64_store_tier2_args(T2Stores, LocMap, Vmap, Fr, DataMap, St) ->
    case (T2Stores =:= nil orelse T2Stores =:= []) of
        true -> St;
        false ->
            It = al_car(T2Stores),
            J = al_car(It),
            Op = al_cdr(It),
            Disp = al_wrap((8 * J)),
            VarP = (xa_air_v_op_tag(Op) =:= var),
            Xloc = case al_truthy(VarP) of
                true -> xa_be_a64_vreg_loc(xa_air_v_op_arg1(Op), LocMap, Vmap, Fr);
                false -> nil
            end,
            St1 = case (al_truthy(VarP) andalso (al_car(Xloc) =:= fpr)) of
                true -> xa_be_a64_emit(['str-d', al_cdr(Xloc), 31, Disp], St);
                false -> case (al_truthy(VarP) andalso (al_car(Xloc) =:= mem)) of
                    true -> _Th1 = St,
                    _Th2 = xa_be_a64_emit_load_off(x, 16, 29, al_cdr(Xloc), 17, _Th1),
                    xa_be_a64_emit(['str-x', 16, 31, Disp], _Th2);
                    false -> case (al_truthy(VarP) andalso (al_car(Xloc) =:= gpr)) of
                        true -> xa_be_a64_emit(['str-x', al_cdr(Xloc), 31, Disp], St);
                        false -> _Th1_1 = St,
                        _Th2_1 = xa_be_a64_load_op_gpr(Op, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                        xa_be_a64_emit(['str-x', 16, 31, Disp], _Th2_1)
                    end
                end
            end,
            xa_be_a64_store_tier2_args(al_cdr(T2Stores), LocMap, Vmap, Fr, DataMap, St1)
    end.

%% Set up AArch64 arguments under layout `lay`: extras -> Tier-2 `[sp + 8*j]` -> register parcopy -> immediates.
xa_be_a64_emit_abi_args_setup(Lay, Args, ExtraPairs, Valtbl, LocMap, Vmap, Fr, DataMap, IsTailP, St) ->
    _Chk = case (al_truthy(IsTailP) andalso (xa_air_int_tier2_count(Lay) > 0)) of
        true -> error("A64 Tier-2 tailcall is forbidden (must demote)");
        false -> nil
    end,
    Target = xa_air_ra_target_a64(),
    Sp = xa_be_a64_split_call_args_lay(Args, 0, Lay, Vmap, LocMap, Target, nil, nil, nil, 0, nil),
    RegPairs = xa_append_fast(al_nth(0, Sp), ExtraPairs),
    ImmRegs = al_nth(1, Sp),
    Extras = al_nth(2, Sp),
    NQwords = al_nth(3, Sp),
    T2Stores = al_nth(4, Sp),
    St1 = begin
        _Th1 = St,
        _Th2 = xa_be_a64_store_extra_call_args(Extras, NQwords, LocMap, Vmap, Fr, DataMap, _Th1),
        xa_be_a64_store_tier2_args(T2Stores, LocMap, Vmap, Fr, DataMap, _Th2)
    end,
    Movs = xa_be_a64_resolve_parcopy_fast(RegPairs),
    case ((is_list(Movs) andalso Movs =/= []) andalso (al_car(Movs) =:= err)) of
        true -> error(("A64 ABI call parcopy error: " ++ al_nth(1, Movs)));
        false ->
            _Th1_1 = St1,
            _Th2_1 = xa_be_a64_emit_parcopy_movs(Movs, Fr, _Th1_1),
            xa_be_a64_load_imm_call_args(ImmRegs, LocMap, Vmap, Fr, DataMap, _Th2_1)
    end.

%% Build parcopy pairs for direct `raw-mv` GPR results (`x0..x7`, no marker check, no nil clamp, no mv-roots).
xa_be_a64_raw_mv_gpr_pairs(RaLocs, Lives, Idx, Acc) ->
    case ((RaLocs =:= nil orelse RaLocs =:= []) orelse (Lives =:= nil orelse Lives =:= [])) of
        true -> lists:reverse(Acc);
        false -> case (Idx >= 8) of
            true -> error(("A64 raw-mv GPR recv overflow: max 8 regs, got idx " ++ al_str(Idx)));
            false -> case al_truthy(al_car(Lives)) of
                true -> xa_be_a64_raw_mv_gpr_pairs(
                    al_cdr(RaLocs),
                    al_cdr(Lives),
                    al_wrap((Idx + 1)),
                    al_cons(al_cons(al_car(RaLocs), ("x" ++ al_str(Idx))), Acc)
                );
                false -> xa_be_a64_raw_mv_gpr_pairs(al_cdr(RaLocs), al_cdr(Lives), al_wrap((Idx + 1)), Acc)
            end
        end
    end.

%% Receive `raw-mv` call results directly from `d0..d7` and `x0..x7` via parallel copies (zero TC access).
xa_be_a64_emit_recv_raw_mv(Dsts, LocMap, Vmap, Fr, UseCntM, St) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> St;
        false ->
            Sp = xa_be_a64_split_recv_dsts_ex(Dsts, LocMap, Vmap, Fr, UseCntM, 0, nil, nil, nil, nil),
            GprRa = al_nth(0, Sp),
            GprLive = al_nth(2, Sp),
            FpPairs = al_nth(3, Sp),
            FpMovs = xa_be_a64_resolve_parcopy_fast(FpPairs),
            St1 = case ((is_list(FpMovs) andalso FpMovs =/= []) andalso (al_car(FpMovs) =:= err)) of
                true -> error(("A64 raw-mv recv FP parcopy error: " ++ al_nth(1, FpMovs)));
                false -> xa_be_a64_emit_parcopy_movs(FpMovs, Fr, St)
            end,
            GprPairs = xa_be_a64_raw_mv_gpr_pairs(GprRa, GprLive, 0, nil),
            GprMovs = xa_be_a64_resolve_parcopy_fast(GprPairs),
            case ((is_list(GprMovs) andalso GprMovs =/= []) andalso (al_car(GprMovs) =:= err)) of
                true -> error(("A64 raw-mv recv GPR parcopy error: " ++ al_nth(1, GprMovs)));
                false -> xa_be_a64_emit_parcopy_movs(GprMovs, Fr, St1)
            end
    end.

%% Scan AArch64 MIR `ir-list` before the first call for `[x29 + 16 + 8*j]` Tier-2 entry loads (single or paired).
xa_be_a64_t2_scan_entry(Xs, Idx, Start, End, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [Start, End, lists:reverse(Acc)];
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case ((Op =:= bl) orelse (Op =:= blr)) of
                true -> [Start, End, lists:reverse(Acc)];
                false -> case (((Op =:= 'ldr-d') orelse (Op =:= 'ldr-x')) andalso
                    al_pairp(al_cdr(al_cdr(al_cdr(Ins)))) andalso
                    (al_nth(2, Ins) =:= 29) andalso
                    (al_nth(3, Ins) >= 16) andalso
                    (al_mod(al_wrap((al_nth(3, Ins) - 16)), 8) =:= 0)) of
                    true -> J = al_wrap(al_div(al_wrap((al_nth(3, Ins) - 16)), 8)),
                    xa_be_a64_t2_scan_entry(
                        al_cdr(Xs),
                        al_wrap((Idx + 1)),
                        case (Start < 0) of
                            true -> Idx;
                            false -> Start
                        end,
                        al_wrap((Idx + 1)),
                        al_cons([J, Idx, al_nth(1, Ins)], Acc)
                    );
                    false -> case (((Op =:= 'ldp-d-off') orelse (Op =:= 'ldp-off')) andalso
                        al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(Ins))))) andalso
                        (al_nth(3, Ins) =:= 29) andalso
                        (al_nth(4, Ins) >= 2)) of
                        true -> J_1 = al_wrap((al_nth(4, Ins) - 2)),
                        xa_be_a64_t2_scan_entry(
                            al_cdr(Xs),
                            al_wrap((Idx + 1)),
                            case (Start < 0) of
                                true -> Idx;
                                false -> Start
                            end,
                            al_wrap((Idx + 1)),
                            [[al_wrap((J_1 + 1)), Idx, al_nth(2, Ins)] | al_cons([J_1, Idx, al_nth(1, Ins)], Acc)]
                        );
                        false -> xa_be_a64_t2_scan_entry(al_cdr(Xs), al_wrap((Idx + 1)), Start, End, Acc)
                    end
                end
            end
    end.

%% Scan AArch64 MIR `ir-list` for Tier-2 call sites: `(bl-idx callee (j store-idx) ...)` (single or paired stores).
xa_be_a64_t2_scan_calls(Xs, Idx, CurStores, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case (((Op =:= 'str-d') orelse (Op =:= 'str-x')) andalso
                al_pairp(al_cdr(al_cdr(al_cdr(Ins)))) andalso
                (al_nth(2, Ins) =:= 31) andalso
                (al_nth(3, Ins) >= 0) andalso
                (al_mod(al_nth(3, Ins), 8) =:= 0)) of
                true -> J = al_wrap(al_div(al_nth(3, Ins), 8)),
                xa_be_a64_t2_scan_calls(al_cdr(Xs), al_wrap((Idx + 1)), al_cons(al_cons(J, Idx), CurStores), Acc);
                false -> case (((Op =:= 'stp-d-off') orelse (Op =:= 'stp-off')) andalso
                    al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(Ins))))) andalso
                    (al_nth(3, Ins) =:= 31) andalso
                    (al_nth(4, Ins) >= 0)) of
                    true -> J_1 = al_nth(4, Ins),
                    xa_be_a64_t2_scan_calls(
                        al_cdr(Xs),
                        al_wrap((Idx + 1)),
                        [al_cons(al_wrap((J_1 + 1)), Idx) | al_cons(al_cons(J_1, Idx), CurStores)],
                        Acc
                    );
                    false -> case ((Op =:= bl) andalso al_pairp(al_cdr(Ins))) of
                        true -> xa_be_a64_t2_scan_calls(
                            al_cdr(Xs),
                            al_wrap((Idx + 1)),
                            nil,
                            case (CurStores =:= nil orelse CurStores =:= []) of
                                true -> Acc;
                                false -> al_cons([Idx, al_str(al_nth(1, Ins)), lists:reverse(CurStores)], Acc)
                            end
                        );
                        false -> case ((Op =:= lbl) orelse
                            (Op =:= b) orelse
                            (Op =:= bcond) orelse
                            (Op =:= cbz) orelse
                            (Op =:= cbnz) orelse
                            (Op =:= blr) orelse
                            (Op =:= ret) orelse
                            (((Op =:= 'sub-i') orelse
                                    (Op =:= 'add-i') orelse
                                    (Op =:= 'sub-r') orelse
                                    (Op =:= 'add-r') orelse
                                    (Op =:= 'mov-rr')) andalso
                                al_pairp(al_cdr(Ins)) andalso
                                (al_nth(1, Ins) =:= 31))) of
                            true -> xa_be_a64_t2_scan_calls(al_cdr(Xs), al_wrap((Idx + 1)), nil, Acc);
                            false -> xa_be_a64_t2_scan_calls(al_cdr(Xs), al_wrap((Idx + 1)), CurStores, Acc)
                        end
                    end
                end
            end
    end.

%% Text of the `(air-fn ...) (tier2-v1 ...)` sections of one AArch64 dump entry for AIR function `afn` and `ir-list`.
xa_be_a64_tier2_dump_ev(Afn, IrList) ->
    Tgt = xa_air_ra_target_a64(),
    Ob = xa_be_a64_tier2_out_bytes(Afn),
    MIn = xa_air_int_tier2_count(xa_air_int_fn_layout(Afn, Tgt)),
    Ec = case (MIn > 0) of
        true -> xa_be_a64_t2_scan_entry(IrList, 0, -1, 0, nil);
        false -> [0, 0, nil]
    end,
    Cs = case (Ob > 0) of
        true -> xa_be_a64_t2_scan_calls(IrList, 0, nil, nil);
        false -> nil
    end,
    AfnSec = ("(air-fn " ++ (xa_ir_sexp_esc(xa_air_fn_name(Afn)) ++ ") ")),
    (AfnSec ++ xa_be_t2_fmt_section(Afn, Tgt, Ob, Ec, Cs)).

%% Resolves the `i`-th destination `xloc` of a multi-dst AArch64 `l.isa` instruction.
% local
xa_be_a64_isa_dst_xloc(Dsts, I, LocMap, Vmap, Fr) ->
    xa_be_a64_vreg_loc(xa_air_v_dst_name(al_nth(I, Dsts)), LocMap, Vmap, Fr).

%% Lowers AArch64 `hvc #0` / `smc #0` (SMCCC `x0..x3` -> `x0..x3`) using frame temp slots to avoid overlaps.
% local
xa_be_a64_lower_isa_smccc(Op, Dsts, Args, LocMap, Vmap, Fr, DataMap, St) ->
    D0 = xa_be_a64_isa_dst_xloc(Dsts, 0, LocMap, Vmap, Fr),
    D1 = xa_be_a64_isa_dst_xloc(Dsts, 1, LocMap, Vmap, Fr),
    D2 = xa_be_a64_isa_dst_xloc(Dsts, 2, LocMap, Vmap, Fr),
    D3 = xa_be_a64_isa_dst_xloc(Dsts, 3, LocMap, Vmap, Fr),
    T0 = xa_be_a64_fr_tmp0(Fr),
    T1 = xa_be_a64_fr_tmp1(Fr),
    T2 = xa_be_a64_fr_tmp2(Fr),
    T3 = xa_be_a64_fr_tmp3(Fr),
    _Th1 = St,
    _Th2 = xa_be_a64_load_op_gpr(al_nth(0, Args), 16, LocMap, Vmap, Fr, nil, DataMap, _Th1),
    _Th3 = xa_be_a64_emit_store_off(x, 16, 29, T0, 17, _Th2),
    _Th4 = xa_be_a64_load_op_gpr(al_nth(1, Args), 16, LocMap, Vmap, Fr, nil, DataMap, _Th3),
    _Th5 = xa_be_a64_emit_store_off(x, 16, 29, T1, 17, _Th4),
    _Th6 = xa_be_a64_load_op_gpr(al_nth(2, Args), 16, LocMap, Vmap, Fr, nil, DataMap, _Th5),
    _Th7 = xa_be_a64_emit_store_off(x, 16, 29, T2, 17, _Th6),
    _Th8 = xa_be_a64_load_op_gpr(al_nth(3, Args), 16, LocMap, Vmap, Fr, nil, DataMap, _Th7),
    _Th9 = xa_be_a64_emit_store_off(x, 16, 29, T3, 17, _Th8),
    _Th10 = xa_be_a64_emit_load_off(x, 0, 29, T0, 17, _Th9),
    _Th11 = xa_be_a64_emit_load_off(x, 1, 29, T1, 17, _Th10),
    _Th12 = xa_be_a64_emit_load_off(x, 2, 29, T2, 17, _Th11),
    _Th13 = xa_be_a64_emit_load_off(x, 3, 29, T3, 17, _Th12),
    _Th14 = xa_be_a64_emit([Op, 0], _Th13),
    _Th15 = xa_be_a64_emit_store_off(x, 0, 29, T0, 17, _Th14),
    _Th16 = xa_be_a64_emit_store_off(x, 1, 29, T1, 17, _Th15),
    _Th17 = xa_be_a64_emit_store_off(x, 2, 29, T2, 17, _Th16),
    _Th18 = xa_be_a64_emit_store_off(x, 3, 29, T3, 17, _Th17),
    _Th19 = xa_be_a64_emit_load_off(x, 16, 29, T0, 17, _Th18),
    _Th20 = xa_be_a64_store_gpr(D0, 16, _Th19),
    _Th21 = xa_be_a64_emit_load_off(x, 16, 29, T1, 17, _Th20),
    _Th22 = xa_be_a64_store_gpr(D1, 16, _Th21),
    _Th23 = xa_be_a64_emit_load_off(x, 16, 29, T2, 17, _Th22),
    _Th24 = xa_be_a64_store_gpr(D2, 16, _Th23),
    _Th25 = xa_be_a64_emit_load_off(x, 16, 29, T3, 17, _Th24),
    xa_be_a64_store_gpr(D3, 16, _Th25).

%% Lowers privileged & ISA AArch64 `l.isa` instructions (`mrs`/`msr`, `rndr`/`rndrrs`, `hvc0`/`smc0`, `wfi`,
%% cache maintenance by VA, and explicit barriers); fails closed on non-AArch64 or disallowed sysregs.
xa_be_a64_lower_isa(Ins, Dsts, Args, LocMap, Vmap, Fr, DataMap, St) ->
    Attrs = xa_air_inst_attrs(Ins),
    Ka = xa_air_v_get_attr(Attrs, "isa"),
    Kind = case ((not (Ka =:= nil orelse Ka =:= [])) andalso is_list(al_cdr(Ka))) of
        true -> al_cdr(Ka);
        false -> ""
    end,
    case (Kind =:= "a64-mrs") of
        true -> Sa = xa_air_v_get_attr(Attrs, "sysreg"),
        Sname = case ((not (Sa =:= nil orelse Sa =:= [])) andalso is_list(al_cdr(Sa))) of
            true -> al_cdr(Sa);
            false -> ""
        end,
        Sinfo = xa_air_a64_sysreg_info(Sname),
        _Ok = case ((not (Sinfo =:= nil orelse Sinfo =:= [])) andalso (not (al_nth(1, Sinfo) =:= "wo"))) of
            true -> true;
            false -> error(("xa_be_a64: disallowed mrs sysreg " ++ Sname))
        end,
        D0 = xa_be_a64_isa_dst_xloc(Dsts, 0, LocMap, Vmap, Fr),
        _Th1 = St,
        _Th2 = xa_be_a64_emit(['mrs-sysreg', 16, al_nth(0, Sinfo)], _Th1),
        xa_be_a64_store_gpr(D0, 16, _Th2);
        false -> case (Kind =:= "a64-msr") of
            true -> Sa_1 = xa_air_v_get_attr(Attrs, "sysreg"),
            Sname_1 = case ((not (Sa_1 =:= nil orelse Sa_1 =:= [])) andalso is_list(al_cdr(Sa_1))) of
                true -> al_cdr(Sa_1);
                false -> ""
            end,
            Sinfo_1 = xa_air_a64_sysreg_info(Sname_1),
            _Ok_1 = case ((not (Sinfo_1 =:= nil orelse Sinfo_1 =:= [])) andalso (not (al_nth(1, Sinfo_1) =:= "ro"))) of
                true -> true;
                false -> error(("xa_be_a64: disallowed msr sysreg " ++ Sname_1))
            end,
            _Th1_1 = St,
            _Th2_1 = xa_be_a64_load_op_gpr(al_nth(0, Args), 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
            xa_be_a64_emit(['msr-sysreg', 16, al_nth(0, Sinfo_1)], _Th2_1);
            false -> case ((Kind =:= "a64-rndr") orelse (Kind =:= "a64-rndrrs")) of
                true -> D0_1 = xa_be_a64_isa_dst_xloc(Dsts, 0, LocMap, Vmap, Fr),
                D1 = xa_be_a64_isa_dst_xloc(Dsts, 1, LocMap, Vmap, Fr),
                Enc = case (Kind =:= "a64-rndr") of
                    true -> 22816;
                    false -> 22817
                end,
                _Th1_2 = St,
                _Th2_2 = xa_be_a64_emit(['mrs-sysreg', 16, Enc], _Th1_2),
                _Th3 = xa_be_a64_emit([cset, 17, "ne"], _Th2_2),
                _Th4 = xa_be_a64_store_gpr(D1, 17, _Th3),
                xa_be_a64_store_gpr(D0_1, 16, _Th4);
                false -> case (Kind =:= "a64-hvc0") of
                    true -> xa_be_a64_lower_isa_smccc(hvc, Dsts, Args, LocMap, Vmap, Fr, DataMap, St);
                    false -> case (Kind =:= "a64-smc0") of
                        true -> xa_be_a64_lower_isa_smccc(smc, Dsts, Args, LocMap, Vmap, Fr, DataMap, St);
                        false -> case (Kind =:= "a64-wfi") of
                            true -> xa_be_a64_emit([wfi], St);
                            false -> case (Kind =:= "a64-dsb-sy") of
                                true -> xa_be_a64_emit(['dsb-sy'], St);
                                false -> case (Kind =:= "a64-dsb-ish") of
                                    true -> xa_be_a64_emit(['dsb-ish'], St);
                                    false -> case (Kind =:= "a64-dsb-ishst") of
                                        true -> xa_be_a64_emit(['dsb-ishst'], St);
                                        false -> case (Kind =:= "a64-isb") of
                                            true -> xa_be_a64_emit([isb], St);
                                            false -> case ((Kind =:= "a64-dc-cvac") orelse
                                                (Kind =:= "a64-dc-civac") orelse
                                                (Kind =:= "a64-dc-ivac") orelse
                                                (Kind =:= "a64-ic-ivau")) of
                                                true -> Mop = case (Kind =:= "a64-dc-cvac") of
                                                    true -> 'dc-cvac';
                                                    false -> case (Kind =:= "a64-dc-civac") of
                                                        true -> 'dc-civac';
                                                        false -> case (Kind =:= "a64-dc-ivac") of
                                                            true -> 'dc-ivac';
                                                            false -> 'ic-ivau'
                                                        end
                                                    end
                                                end,
                                                _Th1_3 = St,
                                                _Th2_3 = xa_be_a64_load_op_gpr(al_nth(0, Args), 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_3),
                                                xa_be_a64_emit([Mop, 16], _Th2_3);
                                                false -> error(("xa_be_a64: unsupported or wrong-arch l.isa kind: " ++ Kind))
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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

