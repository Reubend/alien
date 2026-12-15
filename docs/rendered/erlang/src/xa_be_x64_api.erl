% [Alien pure view (erlang) | 194 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_x64_sh_mov_info/1, xa_be_x64_sh_stub/5, xa_be_x64_sh_overlap_p/3, xa_be_x64_sh_slot_touch/3, xa_be_x64_sh_pause_exit_p/2, xa_be_x64_sh_exit_ok_p/3, xa_be_x64_sh_path_body/3, xa_be_x64_sh_moves_dead_p/7, xa_be_x64_sh_gc_lo/2, xa_be_x64_sh_find_push/3, xa_be_x64_sh_hdr_written_p/3, xa_be_x64_sh_flag_src_mask/1, xa_be_x64_sh_hot_arm_p/2, xa_be_x64_sh_cc_class/1, xa_be_x64_sh_moves_wmask/2, xa_be_x64_sh_locs/2, xa_be_x64_sh_has_sete_p/3, xa_be_x64_sh_moves_reg_store_p/1, xa_be_x64_sh_moves_read_reg_p/1, xa_be_x64_sh_reg_killed_p/4, xa_be_x64_sh_srcs_killed_p/4, xa_be_x64_sh_guard_hazard_p/4, xa_be_x64_sh_first_lbl/3, xa_be_x64_sh_collect/10, xa_be_x64_sh_apply/6, xa_be_x64_sh_maps/3, xa_be_x64_sh_moves_safe_p/2, xa_be_x64_sh_stub_list_p/2, xa_be_x64_stub_hoist/4, xa_be_x64_stub_hoist_run/3, xa_be_x64_jrf_fact/3, xa_be_x64_jrf_all_p/2, xa_be_x64_jrf_rw/5, xa_be_x64_jrf_run_lbls/3, xa_be_x64_jrf_term_p/1, xa_be_x64_jrf_label_facts/3, xa_be_x64_jrf_any_bad_p/1, xa_be_x64_join_reload_fwd/1, xa_be_x64_rtc_ins3_p/4, xa_be_x64_rtc_mv_clear_p/1, xa_be_x64_rtc_epi/3, xa_be_x64_steady_prescan/5, xa_be_x64_sh_rbp_escape_p/1, xa_be_x64_steady_peep/6, xa_be_x64_tco_rt_ok_p/1, xa_be_x64_rt_tailcall_any_p/1, xa_be_x64_rt_tailcall/2, xa_be_x64_gs_grow_p/1, xa_be_x64_gs_pushes/4, xa_be_x64_gs_clobber_ok_p/4, xa_be_x64_gs_local_clobber/6, xa_be_x64_gs_rebuild/5, xa_be_x64_gs_precheck/1, xa_be_x64_gs_has_push_p/1, xa_be_x64_gs_push_rbp_p/1, xa_be_x64_gs_fast_guard_p/3, xa_be_x64_gs_skip_lbls/3, xa_be_x64_guard_sink/2, xa_be_x64_gs_traps_only_p/1, xa_be_x64_fgs_trap_frame_p/1, xa_be_x64_gs_sink_list/3, xa_be_x64_guard_sink_cfg/1, xa_be_x64_nz_ctz_map/1, xa_be_x64_nz_ctz_p/2, xa_be_x64_rmw_map/2, xa_be_x64_rmw_alu_p/1, xa_be_x64_rmw_entry/2, xa_be_x64_rmw_near_p/5, xa_be_x64_emit_rmw/3, xa_be_x64_pred_sets/5, xa_be_x64_pred_add/3, xa_be_x64_ft_align_m/4, xa_be_x64_ft_align_loop/4, xa_be_x64_emit_fn_body_sv_td/20, xa_be_x64_gcd_split/6, xa_be_x64_gcd_skip_nils/3, xa_be_x64_gcd_noreturn_lbl_p/1, xa_be_x64_gcd_mark_traps/3, xa_be_x64_gcd_has_hot_plan_p/2, xa_be_x64_gcd_hot_blks/11, xa_be_x64_gcd_has_back_p/3, xa_be_x64_gcd_seed_back/5, xa_be_x64_gcd_succ_in_loop_p/3, xa_be_x64_gcd_loop_sweep/6, xa_be_x64_gcd_loop_fix/5, xa_be_x64_gcd_max_loop_plan/5, xa_be_x64_gcd_safe_floor/5, xa_be_x64_gcd_filter_plan/4, xa_be_x64_gcd/5, xa_be_x64_gcd_cold_idx/3, xa_be_x64_gcd_set_count/4, xa_be_x64_crf_self_nogc_ok_p/4, xa_be_x64_pp_hoist_bt_mask_ex/3, xa_be_x64_pp_hoist_bt_mask/2, xa_be_x64_pp_dm120_lbl_map/2, xa_be_x64_pp_csf_frame_split_p/2, xa_be_x64_pp_cmov_stlf_fwd/3, xa_be_x64_pp_reloc_bridge/1, xa_be_x64_pp_demote_movsxd_rx32/2, xa_be_x64_pp_thread_cmp_jmp/1, xa_be_x64_pp_abl_scan/4, xa_be_x64_pp_align_back_loops_ex/2, xa_be_x64_pp_align_back_loops/1]).

%% Classify a hoistable stub move as `(list kind dst read-key)`: kind 'reg (GPR destination) or 'slot (8-byte
%% `[rbp + off]` destination below the GC count header), read-key the GPR id or slot offset it reads (nil for an
%% immediate). Only non-faulting, flag-free moves qualify; anything else is nil.
xa_be_x64_sh_mov_info(Ins) ->
    Op = al_car(Ins),
    case Op of
        1 -> D = al_nth(1, Ins),
        S = al_nth(2, Ins),
        case ((D =:= 4) orelse
            (D =:= 5) orelse
            (D =:= 12) orelse
            (D =:= 13) orelse
            (D =:= S) orelse
            (S =:= 4) orelse
            (S =:= 5)) of
            true -> nil;
            false -> [reg, D, S]
        end;
        2 -> D_1 = al_nth(1, Ins),
        Off = al_nth(3, Ins),
        case ((al_nth(2, Ins) =:= 5) andalso
            (Off < -8) andalso
            ((Off band 7) =:= 0) andalso
            (not (D_1 =:= 4)) andalso
            (not (D_1 =:= 5)) andalso
            (not (D_1 =:= 12)) andalso
            (not (D_1 =:= 13))) of
            true -> [reg, D_1, Off];
            false -> nil
        end;
        3 -> Off_1 = al_nth(2, Ins),
        S_1 = al_nth(3, Ins),
        case ((al_nth(1, Ins) =:= 5) andalso
            (Off_1 < -8) andalso
            ((Off_1 band 7) =:= 0) andalso
            (not (S_1 =:= 4)) andalso
            (not (S_1 =:= 5))) of
            true -> [slot, Off_1, S_1];
            false -> nil
        end;
        4 -> D_2 = al_nth(1, Ins),
        case ((D_2 =:= 4) orelse (D_2 =:= 5) orelse (D_2 =:= 12) orelse (D_2 =:= 13)) of
            true -> nil;
            false -> [reg, D_2, nil]
        end;
        142 -> Off_2 = al_nth(2, Ins),
        case ((al_nth(1, Ins) =:= 5) andalso (Off_2 < -8) andalso ((Off_2 band 7) =:= 0)) of
            true -> [slot, Off_2, nil];
            false -> nil
        end;
        _ -> nil
    end.

%% Return `(cons moves lt)` when the instructions from index `i` are 1..2 hoistable moves then `(7 lt)` to a local
%% label, else nil.
xa_be_x64_sh_stub(Iv, I, N, K, Acc) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            Op = al_car(Ins),
            case (Op =:= 7) of
                true -> Lt = al_nth(1, Ins),
                case ((K > 0) andalso al_truthy(xa_be_x64_peep_local_lbl_p(Lt))) of
                    true -> al_cons(lists:reverse(Acc), Lt);
                    false -> nil
                end;
                false -> case (K >= 2) of
                    true -> nil;
                    false -> case al_null(xa_be_x64_sh_mov_info(Ins)) of
                        true -> nil;
                        false -> xa_be_x64_sh_stub(Iv, al_wrap((I + 1)), N, al_wrap((K + 1)), al_cons(Ins, Acc))
                    end
                end
            end
    end.

%% True when the access `[disp, disp + w)` overlaps the 8-byte slot at `off`.
xa_be_x64_sh_overlap_p(Disp, W, Off) ->
    ((Disp < al_wrap((Off + 8))) andalso (al_wrap((Disp + W)) > Off)).

%% Classify how `ins` touches the 8-byte frame slot `[rbp + off]`: 'kill (exact full overwrite, or the frame teardown
%% `mov rsp, rbp` after which no slot is read), 'use (any read, partial or wide overlap, rbp-based address escape or
%% copy, rbp as a SIB base or index, indirect call, arena call, or, when `groot` marks a counted GC-root slot, any
%% call: every call is a GC safepoint that scans counted slots), or nil (no interaction).
xa_be_x64_sh_slot_touch(Ins, Off, Groot) ->
    Op = al_car(Ins),
    case Op of
        1 -> case (not (al_nth(2, Ins) =:= 5)) of
            true -> nil;
            false -> case (al_nth(1, Ins) =:= 4) of
                true -> kill;
                false -> use
            end
        end;
        AlCase_1 when AlCase_1 =:= 3; AlCase_1 =:= 142 -> case (al_nth(1, Ins) =:= 5) of
            true ->
                D = al_nth(2, Ins),
                case (D =:= Off) of
                    true -> kill;
                    false -> case al_truthy(xa_be_x64_sh_overlap_p(D, 8, Off)) of
                        true -> use;
                        false -> nil
                    end
                end;
            false -> nil
        end;
        AlCase_2 when AlCase_2 =:= 39; AlCase_2 =:= 136; AlCase_2 =:= 144; AlCase_2 =:= 96; AlCase_2 =:= 115; AlCase_2 =:= 98; AlCase_2 =:= 151; AlCase_2 =:= 107; AlCase_2 =:= 122; AlCase_2 =:= 128 -> case ((al_nth(1, Ins) =:= 5) andalso al_truthy(xa_be_x64_sh_overlap_p(al_nth(2, Ins), 32, Off))) of
            true -> use;
            false -> nil
        end;
        AlCase_3 when AlCase_3 =:= 2; AlCase_3 =:= 38; AlCase_3 =:= 135; AlCase_3 =:= 143; AlCase_3 =:= 245; AlCase_3 =:= 261; AlCase_3 =:= 95; AlCase_3 =:= 114; AlCase_3 =:= 81; AlCase_3 =:= 97; AlCase_3 =:= 111; AlCase_3 =:= 126; AlCase_3 =:= 134; AlCase_3 =:= 171; AlCase_3 =:= 106; AlCase_3 =:= 121; AlCase_3 =:= 127 -> case ((al_nth(2, Ins) =:= 5) andalso al_truthy(xa_be_x64_sh_overlap_p(al_nth(3, Ins), 32, Off))) of
            true -> use;
            false -> nil
        end;
        14 -> case (al_nth(2, Ins) =:= 5) of
            true -> use;
            false -> nil
        end;
        AlCase_4 when AlCase_4 =:= 148; AlCase_4 =:= 40; AlCase_4 =:= 42; AlCase_4 =:= 44; AlCase_4 =:= 187; AlCase_4 =:= 196; AlCase_4 =:= 197; AlCase_4 =:= 210; AlCase_4 =:= 120; AlCase_4 =:= 246; AlCase_4 =:= 247 -> case ((al_nth(2, Ins) =:= 5) orelse (al_nth(3, Ins) =:= 5)) of
            true -> use;
            false -> nil
        end;
        AlCase_5 when AlCase_5 =:= 41; AlCase_5 =:= 43; AlCase_5 =:= 45; AlCase_5 =:= 188; AlCase_5 =:= 190; AlCase_5 =:= 211; AlCase_5 =:= 248 -> case ((al_nth(1, Ins) =:= 5) orelse (al_nth(2, Ins) =:= 5)) of
            true -> use;
            false -> nil
        end;
        AlCase_6 when AlCase_6 =:= 72; AlCase_6 =:= 73; AlCase_6 =:= 74 -> case (al_nth(1, Ins) =:= 5) of
            true -> use;
            false -> nil
        end;
        9 -> Tgt = al_nth(1, Ins),
        case (al_truthy(Groot) orelse (not is_list(Tgt)) orelse (string_find(Tgt, "arena", 0) >= 0)) of
            true -> use;
            false -> nil
        end;
        AlCase_7 when AlCase_7 =:= 54; AlCase_7 =:= 55; AlCase_7 =:= 59; AlCase_7 =:= 243; AlCase_7 =:= 244 -> use;
        _ -> nil
    end.

%% True when the `pause` at index `i` is the unreachable tail of a noreturn trap call (any other `pause`, such as a
%% spin-wait hint, falls through like an ordinary instruction).
xa_be_x64_sh_pause_exit_p(Iv, I) ->
    case (I > 0) of
        true ->
            begin
                P = al_at(Iv, al_wrap((I - 1))),
                case (al_car(P) =:= 9) of true -> xa_be_x64_gcd_noreturn_lbl_p(al_nth(1, P)); false -> nil end
            end;
        false -> nil
    end.

%% At a function exit or noreturn transfer reading GPR mask `mask`, a raw slot is dead and a register is dead unless
%% read; a counted GC-root slot ('groot) is not, since the frame may still be scanned (only the teardown kills it).
xa_be_x64_sh_exit_ok_p(Kind, Dst, Mask) ->
    case (Kind =:= slot) of
        true -> true;
        false -> case (Kind =:= groot) of
            true -> nil;
            false -> ((Mask band al_wrap((1 bsl (Dst band 63)))) =:= 0)
        end
    end.

%% Pop the next unvisited path start from `wl` and walk it, or succeed when every path is proven.
% local
% !unique: Seen: !map
% -spec xa_be_x64_sh_dead_p(any(), any(), any(), any(), any(), any(), any(), map(), any()) -> any().
xa_be_x64_sh_dead_p(Iv, N, LblPos, Kind, Dst, CallArityM, Wl, Seen, Budget) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Wl), Seen) of
            true -> xa_be_x64_sh_dead_p(Iv, N, LblPos, Kind, Dst, CallArityM, al_cdr(Wl), Seen, Budget);
            false -> xa_be_x64_sh_dead_walk(
                Iv,
                N,
                LblPos,
                Kind,
                Dst,
                CallArityM,
                xa_be_x64_sh_path_body(Iv, N, al_car(Wl)),
                al_cdr(Wl),
                al_put(Seen, al_car(Wl), true),
                Budget
            )
        end
    end.

%% First instruction index of a path starting at `s`: a path start at a label (already marked covered) begins at the
%% instruction after it.
xa_be_x64_sh_path_body(Iv, N, S) ->
    case ((S < N) andalso (al_car(al_at(Iv, S)) =:= 0)) of
        true -> al_wrap((S + 1));
        false -> S
    end.

%% Forward walk from index `i` proving that location `dst` ('reg GPR id or 'slot rbp offset) is overwritten before any
%% read on every path or the function exits; local branch targets join the worklist `wl`. The shared instruction
%% budget, unknown transfers and missing labels fail closed (nil).
% local
% !unique: Seen: !map
% -spec xa_be_x64_sh_dead_walk(any(), any(), any(), any(), any(), any(), any(), any(), map(), any()) -> any().
xa_be_x64_sh_dead_walk(Iv, N, LblPos, Kind, Dst, CallArityM, I, Wl, Seen, Budget) ->
    case ((Budget =< 0) orelse (I >= N)) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            Op = al_car(Ins),
            B1 = al_wrap((Budget - 1)),
            case Op of
                0 -> case maps:is_key(I, Seen) of
                    true -> xa_be_x64_sh_dead_p(Iv, N, LblPos, Kind, Dst, CallArityM, Wl, Seen, B1);
                    false ->
                        xa_be_x64_sh_dead_walk(
                            Iv,
                            N,
                            LblPos,
                            Kind,
                            Dst,
                            CallArityM,
                            al_wrap((I + 1)),
                            Wl,
                            al_put(Seen, I, true),
                            B1
                        )
                end;
                AlCase_1 when AlCase_1 =:= 51; AlCase_1 =:= 191; AlCase_1 =:= 267 -> xa_be_x64_sh_dead_walk(Iv, N, LblPos, Kind, Dst, CallArityM, al_wrap((I + 1)), Wl, Seen, B1);
                AlCase_2 when AlCase_2 =:= 5; AlCase_2 =:= 6 -> Tgt = al_nth(2, Ins),
                Ti = maps:get(Tgt, LblPos, nil),
                case (not (Ti =:= nil orelse Ti =:= [])) of
                    true -> xa_be_x64_sh_dead_walk(
                        Iv,
                        N,
                        LblPos,
                        Kind,
                        Dst,
                        CallArityM,
                        al_wrap((I + 1)),
                        al_cons(Ti, Wl),
                        Seen,
                        B1
                    );
                    false -> case al_truthy(xa_be_x64_peep_local_lbl_p(Tgt)) of
                        true -> nil;
                        false -> case (((Kind =:= slot) orelse (Kind =:= groot)) andalso (not (Tgt =:= "rt_sb_stack_err"))) of
                            true -> nil;
                            false -> case al_truthy(xa_be_x64_sh_exit_ok_p(
                                Kind,
                                Dst,
                                case (Tgt =:= "rt_sb_stack_err") of
                                    true -> 12336;
                                    false -> 65535
                                end
                            )) of
                                true -> xa_be_x64_sh_dead_walk(Iv, N, LblPos, Kind, Dst, CallArityM, al_wrap((I + 1)), Wl, Seen, B1);
                                false -> nil
                            end
                        end
                    end
                end;
                AlCase_3 when AlCase_3 =:= 7; AlCase_3 =:= 8 -> Tgt_1 = al_nth(1, Ins),
                Ti_1 = maps:get(Tgt_1, LblPos, nil),
                case (not (Ti_1 =:= nil orelse Ti_1 =:= [])) of
                    true -> xa_be_x64_sh_dead_p(Iv, N, LblPos, Kind, Dst, CallArityM, al_cons(Ti_1, Wl), Seen, B1);
                    false -> case al_truthy(xa_be_x64_peep_local_lbl_p(Tgt_1)) of
                        true -> nil;
                        false -> case al_truthy(xa_be_x64_sh_exit_ok_p(Kind, Dst, (49160 bor xa_be_x64_lv_call_use_mask(Tgt_1, CallArityM)))) of
                            true -> xa_be_x64_sh_dead_p(Iv, N, LblPos, Kind, Dst, CallArityM, Wl, Seen, B1);
                            false -> nil
                        end
                    end
                end;
                21 -> case ((Kind =:= groot) orelse al_truthy(xa_be_x64_sh_exit_ok_p(Kind, Dst, 61759))) of
                    true -> xa_be_x64_sh_dead_p(Iv, N, LblPos, Kind, Dst, CallArityM, Wl, Seen, B1);
                    false -> nil
                end;
                60 -> nil;
                75 -> case al_truthy(xa_be_x64_sh_pause_exit_p(Iv, I)) of
                    true -> xa_be_x64_sh_dead_p(Iv, N, LblPos, Kind, Dst, CallArityM, Wl, Seen, B1);
                    false -> xa_be_x64_sh_dead_walk(Iv, N, LblPos, Kind, Dst, CallArityM, al_wrap((I + 1)), Wl, Seen, B1)
                end;
                _ -> case ((Kind =:= slot) orelse (Kind =:= groot)) of
                    true ->
                        Tc = xa_be_x64_sh_slot_touch(Ins, Dst, (Kind =:= groot)),
                        case (Tc =:= use) of
                            true -> nil;
                            false -> case (Tc =:= kill) of
                                true -> xa_be_x64_sh_dead_p(Iv, N, LblPos, Kind, Dst, CallArityM, Wl, Seen, B1);
                                false -> xa_be_x64_sh_dead_walk(Iv, N, LblPos, Kind, Dst, CallArityM, al_wrap((I + 1)), Wl, Seen, B1)
                            end
                        end;
                    false ->
                        Bit = al_wrap((1 bsl (Dst band 63))),
                        U = xa_be_x64_lv_step(Ins, 0, nil, nil, CallArityM, 61759),
                        A = xa_be_x64_lv_step(Ins, 131071, nil, nil, CallArityM, 61759),
                        case (not ((U band Bit) =:= 0)) of
                            true -> nil;
                            false -> case ((A band Bit) =:= 0) of
                                true -> xa_be_x64_sh_dead_p(Iv, N, LblPos, Kind, Dst, CallArityM, Wl, Seen, B1);
                                false -> xa_be_x64_sh_dead_walk(Iv, N, LblPos, Kind, Dst, CallArityM, al_wrap((I + 1)), Wl, Seen, B1)
                            end
                        end
                end
            end
    end.

%% True when every destination of `moves` is dead at instruction index `start`; slot destinations at or above `gc-lo`
%% (the counted GC-root region) are walked as 'groot.
xa_be_x64_sh_moves_dead_p(Moves, Iv, N, LblPos, Start, CallArityM, GcLo) ->
    case (Moves =:= nil orelse Moves =:= []) of
        true -> true;
        false ->
            Mi = xa_be_x64_sh_mov_info(al_car(Moves)),
            K0 = al_car(Mi),
            K = case ((K0 =:= slot) andalso (al_nth(1, Mi) >= GcLo)) of
                true -> groot;
                false -> K0
            end,
            case al_truthy(xa_be_x64_sh_dead_p(Iv, N, LblPos, K, al_nth(1, Mi), CallArityM, [Start], #{}, 96)) of
                true ->
                    xa_be_x64_sh_moves_dead_p(al_cdr(Moves), Iv, N, LblPos, Start, CallArityM, GcLo);
                false -> nil
            end
    end.

%% Lowest offset of the counted GC-root slot region `[rbp - 8 * (count + 1), rbp - 16]` of a framed function, read from
%% its prologue `push rbp; mov rbp, rsp; push count`; fail-closed (every slot counted) when no such prologue is found or
%% the count header `[rbp - 8]` is ever written.
xa_be_x64_sh_gc_lo(Iv, N) ->
    Pidx = xa_be_x64_sh_find_push(
        Iv,
        0,
        case (N < 16) of
            true -> N;
            false -> 16
        end
    ),
    case ((Pidx < 0) orelse
        (al_wrap((Pidx + 2)) >= N) orelse
        (not al_truthy(xa_be_x64_rtc_ins3_p(al_at(Iv, al_wrap((Pidx + 1))), 1, 5, 4))) orelse
        (not (al_car(al_at(Iv, al_wrap((Pidx + 2)))) =:= 20)) orelse
        (not is_number(al_nth(1, al_at(Iv, al_wrap((Pidx + 2)))))) orelse
        (al_nth(1, al_at(Iv, al_wrap((Pidx + 2)))) < 0) orelse
        al_truthy(xa_be_x64_sh_hdr_written_p(Iv, al_wrap((Pidx + 3)), N))) of
        true -> -1000000000;
        false -> al_wrap((-8 - al_wrap((8 * al_nth(1, al_at(Iv, al_wrap((Pidx + 2))))))))
    end.

%% Index of the first frame push `push rbp` in `iv` before index `lim`, or -1.
xa_be_x64_sh_find_push(Iv, I, Lim) ->
    case (I >= Lim) of
        true -> -1;
        false -> case al_truthy(xa_be_x64_gs_push_rbp_p(al_at(Iv, I))) of
            true -> I;
            false -> xa_be_x64_sh_find_push(Iv, al_wrap((I + 1)), Lim)
        end
    end.

%% True when some instruction from index `i` stores to (any byte of) the count header `[rbp - 8]`.
xa_be_x64_sh_hdr_written_p(Iv, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            Ins = al_at(Iv, I),
            case al_car(Ins) of
                AlCase_1 when AlCase_1 =:= 3; AlCase_1 =:= 142; AlCase_1 =:= 39; AlCase_1 =:= 136; AlCase_1 =:= 144; AlCase_1 =:= 96; AlCase_1 =:= 115; AlCase_1 =:= 98; AlCase_1 =:= 151; AlCase_1 =:= 107; AlCase_1 =:= 122; AlCase_1 =:= 128 -> case (al_nth(1, Ins) =:= 5) of
                    true ->
                        xa_be_x64_sh_overlap_p(al_nth(2, Ins), 32, -8);
                    false -> nil
                end;
                _ -> nil
            end
        end) of
            true -> true;
            false -> xa_be_x64_sh_hdr_written_p(Iv, al_wrap((I + 1)), N)
        end
    end.

%% GPR read mask of a cmp/test flag setter (ops 10/13 read one register, 22/28 two), or -1 for any other op.
xa_be_x64_sh_flag_src_mask(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 10; AlCase_1 =:= 13 -> al_wrap((1 bsl (al_nth(1, Ins) band 63)));
        AlCase_2 when AlCase_2 =:= 22; AlCase_2 =:= 28 -> (al_wrap((1 bsl (al_nth(1, Ins) band 63))) bor al_wrap((1 bsl (al_nth(2, Ins) band 63))));
        _ -> -1
    end.

%% Static branch prediction for hoisting: true when the `jcc cc` after flag setter `fs` is predicted taken. Against a
%% constant (`cmp-ri`) or zero (`test r, r`), equality is predicted false (`ne` taken) and signed orderings taken; a
%% tag/bit-mask test is predicted clean (`e` taken, `ne` not); sign/overflow traps are predicted clear. Register
%% pair equality/ordering and unsigned range checks have no prior and are never hoisted.
xa_be_x64_sh_hot_arm_p(Fs, Cc) ->
    Op = al_car(Fs),
    ZeroTest = ((Op =:= 28) andalso (al_nth(1, Fs) =:= al_nth(2, Fs))),
    MaskTest = ((Op =:= 13) orelse ((Op =:= 28) andalso (not al_truthy(ZeroTest)))),
    VsConst = case (Op =:= 10) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> ZeroTest end,
    K = xa_be_x64_sh_cc_class(Cc),
    case (K =:= 4) of
        true -> true;
        false -> case al_truthy(MaskTest) of
            true -> (K =:= 1);
            false -> case (not al_truthy(VsConst)) of
                true -> nil;
                false -> ((K =:= 2) orelse (K =:= 3))
            end
        end
    end.

%% Classify a condition-code string by its bytes: 1 `e`, 2 `ne`, 3 signed ordering (`g`/`ge`/`l`/`le`), 4 `ns`/`no`,
%% 0 anything else.
xa_be_x64_sh_cc_class(Cc) ->
    N = al_len(Cc),
    case (N =:= 1) of
        true -> C0 = al_at(Cc, 0),
        case (C0 =:= 101) of
            true -> 1;
            false -> case ((C0 =:= 103) orelse (C0 =:= 108)) of
                true -> 3;
                false -> 0
            end
        end;
        false -> case (N =:= 2) of
            true -> C0_1 = al_at(Cc, 0),
            C1 = al_at(Cc, 1),
            case ((C0_1 =:= 110) andalso (C1 =:= 101)) of
                true -> 2;
                false -> case (((C0_1 =:= 103) orelse (C0_1 =:= 108)) andalso (C1 =:= 101)) of
                    true -> 3;
                    false -> case ((C0_1 =:= 110) andalso ((C1 =:= 115) orelse (C1 =:= 111))) of
                        true -> 4;
                        false -> 0
                    end
                end
            end;
            false -> 0
        end
    end.

%% GPR write mask of hoistable `moves`.
xa_be_x64_sh_moves_wmask(Moves, Acc) ->
    case (Moves =:= nil orelse Moves =:= []) of
        true -> Acc;
        false ->
            Mi = xa_be_x64_sh_mov_info(al_car(Moves)),
            xa_be_x64_sh_moves_wmask(
                al_cdr(Moves),
                case (al_car(Mi) =:= reg) of
                    true -> (Acc bor al_wrap((1 bsl (al_nth(1, Mi) band 63))));
                    false -> Acc
                end
            )
    end.

%% Location keys (GPR ids 0..15 and negative slot offsets) that `moves` read or write, prepended onto `acc`.
xa_be_x64_sh_locs(Moves, Acc) ->
    case (Moves =:= nil orelse Moves =:= []) of
        true -> Acc;
        false ->
            Mi = xa_be_x64_sh_mov_info(al_car(Moves)),
            A1 = al_cons(al_nth(1, Mi), Acc),
            xa_be_x64_sh_locs(
                al_cdr(Moves),
                case al_null(al_nth(2, Mi)) of
                    true -> A1;
                    false -> al_cons(al_nth(2, Mi), A1)
                end
            )
    end.

%% Map each local label to its instruction index.
% local
% !unique: M: !map
% -spec xa_be_x64_sh_lbl_pos(any(), any(), any(), map()) -> map().
xa_be_x64_sh_lbl_pos(Iv, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Iv, I),
            xa_be_x64_sh_lbl_pos(
                Iv,
                al_wrap((I + 1)),
                N,
                case ((al_car(Ins) =:= 0) andalso al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins)))) of
                    true -> al_put(M, al_nth(1, Ins), I);
                    false -> M
                end
            )
    end.

%% Map every label defined in `iv` from index `i` onward (both local labels and non-local intra-function labels such as
%% switch `xjta_*` / `xjtd_*` blocks) so CFG walks never mistake an internal target for an external exit.
% local
% !unique: M: !map
% -spec xa_be_x64_sh_body_lbl_pos(any(), any(), any(), map()) -> map().
xa_be_x64_sh_body_lbl_pos(Iv, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Iv, I),
            xa_be_x64_sh_body_lbl_pos(
                Iv,
                al_wrap((I + 1)),
                N,
                case (al_car(Ins) =:= 0) of
                    true -> al_put(M, al_nth(1, Ins), I);
                    false -> M
                end
            )
    end.

%% True when `iv` from index `i` contains `(140 "e" _)` (`sete`), the idiom that can seed fixnum-flag implications.
xa_be_x64_sh_has_sete_p(Iv, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            Ins = al_at(Iv, I),
            ((al_car(Ins) =:= 140) andalso (al_nth(1, Ins) =:= "e"))
        end) of
            true -> true;
            false -> xa_be_x64_sh_has_sete_p(Iv, al_wrap((I + 1)), N)
        end
    end.

%% True when any move in `moves` stores a register into a frame slot (`mov [rbp + off], r`): alien-ir-verify carries
%% fixnum provenance ('fx) through every aligned rbp slot, counted GC root or raw area alike, and a reload restores
%% it, so such a store must stay below the fixnum-proving `test r, 7`.
xa_be_x64_sh_moves_reg_store_p(Moves) ->
    case (Moves =:= nil orelse Moves =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Ins = al_car(Moves),
            ((al_car(Ins) =:= 3) andalso (al_nth(1, Ins) =:= 5))
        end) of
            true -> true;
            false -> xa_be_x64_sh_moves_reg_store_p(al_cdr(Moves))
        end
    end.

%% True when any move in `moves` copies or stores a register (`mov-rr` / `mov-mr`): only those can read the witness
%% register an implied `test f, f` guard proves, since a slot load or an immediate never reads a register.
xa_be_x64_sh_moves_read_reg_p(Moves) ->
    case (Moves =:= nil orelse Moves =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Op = al_car(al_car(Moves)),
            ((Op =:= 1) orelse (Op =:= 3))
        end) of
            true -> true;
            false -> xa_be_x64_sh_moves_read_reg_p(al_cdr(Moves))
        end
    end.

%% True when the straight-line code from index `i` back toward the block start definitely writes register `r` (a
%% plain move, load, lea, cmov or ALU write) or calls out before reaching any `(141 f)` that could complete a `sete`
%% idiom for flag `f`: alien-ir-verify kills an implication `(f . w)` on every write of `f` or `w` and on every call,
%% so with `r` = `f`, or `r` = a would-be witness `w`, no implied proof through it reaches the following `test f, f`.
%% A label, a transfer or `(141 f)` ends the scan with nil (an implication may reach the test).
xa_be_x64_sh_reg_killed_p(Iv, I, R, F) ->
    case (I < 0) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            Op = al_car(Ins),
            case ((Op =:= 0) orelse
                (Op =:= 5) orelse
                (Op =:= 6) orelse
                (Op =:= 7) orelse
                (Op =:= 8) orelse
                (Op =:= 21) orelse
                (Op =:= 60)) of
                true -> nil;
                false -> case (Op =:= 141) of
                    true -> case (al_nth(1, Ins) =:= F) of
                        true -> nil;
                        false -> xa_be_x64_sh_reg_killed_p(Iv, al_wrap((I - 1)), R, F)
                    end;
                    false -> case ((Op =:= 9) orelse (Op =:= 59)) of
                        true -> true;
                        false -> case ((Op =:= 76) andalso (al_nth(2, Ins) =:= R)) of
                            true -> true;
                            false -> case (((Op =:= 1) orelse
                                    (Op =:= 2) orelse
                                    (Op =:= 4) orelse
                                    (Op =:= 14) orelse
                                    (Op =:= 11) orelse
                                    (Op =:= 12) orelse
                                    (Op =:= 23) orelse
                                    (Op =:= 24) orelse
                                    (Op =:= 25) orelse
                                    (Op =:= 26) orelse
                                    (Op =:= 27) orelse
                                    (Op =:= 31) orelse
                                    (Op =:= 32) orelse
                                    (Op =:= 33) orelse
                                    (Op =:= 34) orelse
                                    (Op =:= 35) orelse
                                    (Op =:= 36) orelse
                                    (Op =:= 37)) andalso
                                (al_nth(1, Ins) =:= R)) of
                                true -> true;
                                false -> xa_be_x64_sh_reg_killed_p(Iv, al_wrap((I - 1)), R, F)
                            end
                        end
                    end
                end
            end
    end.

%% True when every register a `mov-rr` / `mov-mr` in `moves` reads is killed before the flag test at `fi`
%% (xa-be-x64-sh-reg-killed-p), so none of them can be the witness of an implied proof on flag `f`.
xa_be_x64_sh_srcs_killed_p(Moves, Iv, Fi, F) ->
    case (Moves =:= nil orelse Moves =:= []) of
        true -> true;
        false -> case al_truthy(begin
            Ins = al_car(Moves),
            Op = al_car(Ins),
            (((Op =:= 1) orelse (Op =:= 3)) andalso
                (not al_truthy(xa_be_x64_sh_reg_killed_p(
                    Iv,
                    al_wrap((Fi - 1)),
                    case (Op =:= 1) of
                        true -> al_nth(2, Ins);
                        false -> al_nth(3, Ins)
                    end,
                    F
                ))))
        end) of
            true -> nil;
            false -> xa_be_x64_sh_srcs_killed_p(al_cdr(Moves), Iv, Fi, F)
        end
    end.

%% True when inserting `moves` before flag setter `iv[fi]` would split a multi-instruction fixnum guard (`or + test 7`,
%% `mov-rm + test 7`, `and 7 + test/cmp 0`), move a register store above a fixnum-proving `test r, 7`, or move a
%% register copy/store above the `test f, f; jne` of a function holding the `sete` idiom when an implied fixnum proof
%% may reach it through a register the move reads: only the `ne` edge carries one (alien-ir-verify
%% xav-impl-guard-edge; `je` is never a hot arm of `test f, f`), and none survives an in-block write of `f` or of the
%% witness (xa-be-x64-sh-reg-killed-p).
xa_be_x64_sh_guard_hazard_p(Iv, Fi, Moves, HasSeteP) ->
    Fs = al_at(Iv, Fi),
    Op = al_car(Fs),
    Prev = case (Fi > 0) of
        true -> al_at(Iv, al_wrap((Fi - 1)));
        false -> nil
    end,
    Pop = case (Prev =:= nil orelse Prev =:= []) of
        true -> -1;
        false -> al_car(Prev)
    end,
    case ((Op =:= 13) andalso (al_nth(2, Fs) =:= 7)) of
        true -> case ((Pop =:= 25) andalso (al_nth(1, Prev) =:= al_nth(1, Fs))) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case ((Pop =:= 2) andalso (al_nth(1, Prev) =:= al_nth(1, Fs)) andalso (al_nth(2, Prev) =:= 5)) of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        xa_be_x64_sh_moves_reg_store_p(Moves)
                end
        end;
        false -> case (((Op =:= 28) andalso (al_nth(1, Fs) =:= al_nth(2, Fs))) orelse
            ((Op =:= 10) andalso (al_nth(2, Fs) =:= 0))) of
            true -> case ((Pop =:= 31) andalso (al_nth(1, Prev) =:= al_nth(1, Fs)) andalso (al_nth(2, Prev) =:= 7)) of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    case al_truthy(HasSeteP) of
                        true ->
                            case (Op =:= 28) of
                                true ->
                                    case (al_nth(1, al_at(Iv, al_wrap((Fi + 1)))) =:= "ne") of
                                        true ->
                                            case al_truthy(xa_be_x64_sh_moves_read_reg_p(Moves)) of
                                                true ->
                                                    ((not al_truthy(xa_be_x64_sh_reg_killed_p(Iv, al_wrap((Fi - 1)), al_nth(1, Fs), al_nth(1, Fs)))) andalso
                                                        (not al_truthy(xa_be_x64_sh_srcs_killed_p(Moves, Iv, Fi, al_nth(1, Fs)))));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
            end;
            false -> nil
        end
    end.

%% Index of the first local label after the entry label (the end of the straight-line entry prefix), or `n`.
xa_be_x64_sh_first_lbl(Iv, I, N) ->
    case (I >= N) of
        true -> N;
        false -> case ((al_car(al_at(Iv, I)) =:= 0) andalso
            al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, al_at(Iv, I))))) of
            true -> I;
            false -> xa_be_x64_sh_first_lbl(Iv, al_wrap((I + 1)), N)
        end
    end.

%% Collect rewrites `(list flag-idx jcc-idx moves lt)` for every `cmp/test; (5 cc Ls)` past the entry prefix whose
%% stub moves leave the flag setter's inputs intact, preserve fixnum-guard R1 patterns, and are dead on fall-through.
%% A candidate touching a location an earlier accepted candidate touches is skipped, so rewrites stay independent.
xa_be_x64_sh_collect(Iv, I, N, LblPos, CallArityM, SafeMin, GcLo, HasSeteP, Touched, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_at(Iv, I),
            case ((al_car(Ins) =:= 5) andalso al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(2, Ins)))) of
                true ->
                    Fs = al_at(Iv, al_wrap((I - 1))),
                    Fm = case al_truthy(xa_be_x64_sh_hot_arm_p(Fs, al_nth(1, Ins))) of
                        true -> xa_be_x64_sh_flag_src_mask(Fs);
                        false -> -1
                    end,
                    Si = case (Fm < 0) of
                        true -> nil;
                        false -> maps:get(al_nth(2, Ins), LblPos, nil)
                    end,
                    Sb = case (Si =:= nil orelse Si =:= []) of
                        true -> nil;
                        false -> xa_be_x64_sh_stub(Iv, al_wrap((Si + 1)), N, 0, nil)
                    end,
                    Ks = case (Sb =:= nil orelse Sb =:= []) of
                        true -> nil;
                        false -> xa_be_x64_sh_locs(al_car(Sb), nil)
                    end,
                    case ((not (Sb =:= nil orelse Sb =:= [])) andalso
                        (not (al_cdr(Sb) =:= al_nth(2, Ins))) andalso
                        (not al_null(maps:get(al_cdr(Sb), LblPos, nil))) andalso
                        ((Fm band xa_be_x64_sh_moves_wmask(al_car(Sb), 0)) =:= 0) andalso
                        al_truthy(xa_be_x64_sh_moves_safe_p(al_car(Sb), SafeMin)) andalso
                        (not al_truthy(xa_be_x64_sh_guard_hazard_p(Iv, al_wrap((I - 1)), al_car(Sb), HasSeteP))) andalso
                        (not al_truthy(xa_air_sroa_any_in_p(Ks, Touched))) andalso
                        al_truthy(xa_be_x64_sh_moves_dead_p(al_car(Sb), Iv, N, LblPos, al_wrap((I + 1)), CallArityM, GcLo))) of
                        true ->
                            xa_be_x64_sh_collect(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                LblPos,
                                CallArityM,
                                SafeMin,
                                GcLo,
                                HasSeteP,
                                xa_obj_x64_str_set(Ks, Touched),
                                al_cons([al_wrap((I - 1)), I, al_car(Sb), al_cdr(Sb)], Acc)
                            );
                        false ->
                            xa_be_x64_sh_collect(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                LblPos,
                                CallArityM,
                                SafeMin,
                                GcLo,
                                HasSeteP,
                                Touched,
                                Acc
                            )
                    end;
                false ->
                    xa_be_x64_sh_collect(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        LblPos,
                        CallArityM,
                        SafeMin,
                        GcLo,
                        HasSeteP,
                        Touched,
                        Acc
                    )
            end
    end.

%% Rebuild the IR inserting each candidate's moves before its flag setter (`ins-m`) and retargeting its branch (`tgt-m`).
xa_be_x64_sh_apply(Iv, I, N, InsM, TgtM, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_at(Iv, I),
            Pre = maps:get(I, InsM, nil),
            Acc1 = case (Pre =:= nil orelse Pre =:= []) of
                true -> Acc;
                false -> xa_rev_prepend(Pre, Acc)
            end,
            Nt = maps:get(I, TgtM, nil),
            xa_be_x64_sh_apply(
                Iv,
                al_wrap((I + 1)),
                N,
                InsM,
                TgtM,
                al_cons(case (Nt =:= nil orelse Nt =:= []) of
                    true -> Ins;
                    false -> [5, al_nth(1, Ins), Nt]
                end, Acc1)
            )
    end.

%% Index candidate rewrites as `(cons flag-idx -> moves, jcc-idx -> lt)` maps.
xa_be_x64_sh_maps(Cands, InsM, TgtM) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> al_cons(InsM, TgtM);
        false ->
            C = al_car(Cands),
            xa_be_x64_sh_maps(
                al_cdr(Cands),
                al_put(InsM, al_nth(0, C), al_nth(2, C)),
                al_put(TgtM, al_nth(1, C), al_nth(3, C))
            )
    end.

%% True when every slot destination among `moves` lies at or above `safe-min` (slots below it may be aliased).
xa_be_x64_sh_moves_safe_p(Moves, SafeMin) ->
    case (Moves =:= nil orelse Moves =:= []) of
        true -> true;
        false -> case al_truthy(begin
            Mi = xa_be_x64_sh_mov_info(al_car(Moves)),
            ((al_car(Mi) =:= slot) andalso (al_nth(1, Mi) < SafeMin))
        end) of
            true -> nil;
            false -> xa_be_x64_sh_moves_safe_p(al_cdr(Moves), SafeMin)
        end
    end.

%% True when the stub starting after a label at `xs` is 1..2 hoistable moves then a jump to a local label.
xa_be_x64_sh_stub_list_p(Xs, K) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Xs)) =:= 7) of
            true -> case (K > 0) of true -> xa_be_x64_peep_local_lbl_p(al_nth(1, al_car(Xs))); false -> nil end;
            false -> case (K >= 2) of
                true -> nil;
                false -> case al_null(xa_be_x64_sh_mov_info(al_car(Xs))) of
                    true -> nil;
                    false -> xa_be_x64_sh_stub_list_p(al_cdr(Xs), al_wrap((K + 1)))
                end
            end
        end
    end.

%% Branch-site edge-stub hoisting over one function's IR; declined when the frame pointer escapes (`l.fp.get`), when
%% the function exits an arena or installs a catch handler, and for slot stores below `safe-min` (alloca region).
xa_be_x64_stub_hoist(Ir, HasFpGetP, CallArityM, SafeMin) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse al_truthy(HasFpGetP)) of
        true -> Ir;
        false ->
            Pf = xa_be_x64_steady_prescan(Ir, nil, nil, nil, 0),
            case (((Pf band 1) =:= 1) andalso ((Pf band 4) =:= 0)) of
                true -> xa_be_x64_stub_hoist_run(Ir, CallArityM, SafeMin);
                false -> Ir
            end
    end.

%% Stub-hoisting machinery for a function whose prechecks passed: label map, candidate collection, rewrite and
%% join-reload forwarding.
xa_be_x64_stub_hoist_run(Ir, CallArityM, SafeMin) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> Ir;
        false ->
            Iv = xa_air_list_to_vec(Ir),
            N = al_len(Iv),
            Body0 = xa_be_x64_gs_skip_lbls(Iv, 0, N),
            LblPos = xa_be_x64_sh_body_lbl_pos(Iv, Body0, N, #{}),
            Start = xa_be_x64_sh_first_lbl(Iv, 1, N),
            Cands = case (Start >= N) of
                true -> nil;
                false ->
                    xa_be_x64_sh_collect(
                        Iv,
                        al_wrap((Start + 1)),
                        N,
                        LblPos,
                        CallArityM,
                        SafeMin,
                        xa_be_x64_sh_gc_lo(Iv, N),
                        xa_be_x64_sh_has_sete_p(Iv, Body0, N),
                        #{},
                        nil
                    )
            end,
            case (Cands =:= nil orelse Cands =:= []) of
                true -> Ir;
                false ->
                    Ms = xa_be_x64_sh_maps(Cands, #{}, #{}),
                    xa_be_x64_join_reload_fwd(xa_be_x64_sh_apply(Iv, 0, N, al_car(Ms), al_cdr(Ms), nil))
            end
    end.

%% The register `r` with `[rbp + off] == r` guaranteed on the edge leaving index `j` (a store at `j`, or a store at
%% `j - 1` followed by a register-only cmp/test at `j`), or nil.
xa_be_x64_jrf_fact(Iv, J, Off) ->
    case (J < 0) of
        true -> nil;
        false ->
            Ins = al_at(Iv, J),
            case ((al_car(Ins) =:= 3) andalso (al_nth(1, Ins) =:= 5) andalso (al_nth(2, Ins) =:= Off)) of
                true -> al_nth(3, Ins);
                false -> case ((xa_be_x64_sh_flag_src_mask(Ins) >= 0) andalso (J > 0)) of
                    true -> P = al_at(Iv, al_wrap((J - 1))),
                    case ((al_car(P) =:= 3) andalso (al_nth(1, P) =:= 5) andalso (al_nth(2, P) =:= Off)) of
                        true -> al_nth(3, P);
                        false -> nil
                    end;
                    false -> nil
                end
            end
    end.

%% Collect, per local label, the list of predecessor facts for jumps (`r`, or 'bad), and mark labels whose address
%% escapes (RIP-relative use or data reference) as 'bad.
% local
% !unique: M: !map
% -spec xa_be_x64_jrf_preds(any(), any(), any(), any(), map()) -> map().
xa_be_x64_jrf_preds(Iv, I, N, LblPos, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Iv, I),
            Op = al_car(Ins),
            L = case ((Op =:= 5) orelse (Op =:= 6) orelse (Op =:= 15) orelse (Op =:= 16)) of
                true -> al_nth(2, Ins);
                false -> case ((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 17) orelse (Op =:= 47)) of
                    true -> al_nth(1, Ins);
                    false -> nil
                end
            end,
            case ((L =:= nil orelse L =:= []) orelse (not maps:is_key(L, LblPos))) of
                true -> xa_be_x64_jrf_preds(Iv, al_wrap((I + 1)), N, LblPos, M);
                false ->
                    Tgt = maps:get(L, LblPos, nil),
                    First = xa_be_x64_gs_skip_lbls(Iv, Tgt, N),
                    Ld = case (First < N) of
                        true -> al_at(Iv, First);
                        false -> nil
                    end,
                    Off = case ((is_list(Ld) andalso Ld =/= []) andalso (al_car(Ld) =:= 2) andalso (al_nth(2, Ld) =:= 5)) of
                        true -> al_nth(3, Ld);
                        false -> nil
                    end,
                    F = case (Off =:= nil orelse Off =:= []) of
                        true -> bad;
                        false -> case ((Op =:= 5) orelse (Op =:= 6) orelse (Op =:= 7) orelse (Op =:= 8)) of
                            true -> xa_be_x64_jrf_fact(Iv, al_wrap((I - 1)), Off);
                            false -> bad
                        end
                    end,
                    Old = maps:get(L, M, nil),
                    xa_be_x64_jrf_preds(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        LblPos,
                        al_put(M, L, al_cons(case (F =:= nil orelse F =:= []) of
                            true -> bad;
                            false -> F
                        end, case (Old =:= nil orelse Old =:= []) of
                            true -> nil;
                            false -> Old
                        end))
                    )
            end
    end.

%% True when every element of `fs` is the register `r`.
xa_be_x64_jrf_all_p(Fs, R) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> true;
        false -> case (al_car(Fs) =:= R) of
            true -> xa_be_x64_jrf_all_p(al_cdr(Fs), R);
            false -> nil
        end
    end.

%% Rewrite pass: for each label run starting a reload `(2 d 5 off)`, forward the agreed register when the fall-through
%% predecessor (if any) and every jump predecessor store the same register to the slot.
xa_be_x64_jrf_rw(Iv, I, N, Pm, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_at(Iv, I),
            case ((al_car(Ins) =:= 2) andalso
                (al_nth(2, Ins) =:= 5) andalso
                (I > 0) andalso
                (al_car(al_at(Iv, al_wrap((I - 1)))) =:= 0)) of
                true ->
                    Ls = xa_be_x64_jrf_run_lbls(Iv, al_wrap((I - 1)), nil),
                    Lstart = al_wrap((I - xa_list_len(Ls))),
                    Prev = case (Lstart > 0) of
                        true -> al_at(Iv, al_wrap((Lstart - 1)));
                        false -> nil
                    end,
                    Falls = ((is_list(Prev) andalso Prev =/= []) andalso (not al_truthy(xa_be_x64_jrf_term_p(Prev)))),
                    Ff = case al_truthy(Falls) of
                        true -> xa_be_x64_jrf_fact(Iv, al_wrap((Lstart - 1)), al_nth(3, Ins));
                        false -> nil
                    end,
                    Jf = xa_be_x64_jrf_label_facts(Ls, Pm, nil),
                    R = case (Jf =:= bad) of
                        true -> nil;
                        false -> case al_truthy(Falls) of
                            true -> Ff;
                            false -> case (is_list(Jf) andalso Jf =/= []) of
                                true -> al_car(Jf);
                                false -> nil
                            end
                        end
                    end,
                    case ((not (R =:= nil orelse R =:= [])) andalso
                        (not (Jf =:= bad)) andalso
                        al_truthy(xa_be_x64_jrf_all_p(Jf, R)) andalso
                        (not (R =:= 4)) andalso
                        (not (R =:= 5)) andalso
                        (not (R =:= 11))) of
                        true ->
                            xa_be_x64_jrf_rw(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                Pm,
                                case (R =:= al_nth(1, Ins)) of
                                    true -> Acc;
                                    false -> al_cons([1, al_nth(1, Ins), R], Acc)
                                end
                            );
                        false -> xa_be_x64_jrf_rw(Iv, al_wrap((I + 1)), N, Pm, al_cons(Ins, Acc))
                    end;
                false -> xa_be_x64_jrf_rw(Iv, al_wrap((I + 1)), N, Pm, al_cons(Ins, Acc))
            end
    end.

%% Labels of the run of consecutive label instructions ending at index `j` (scanning backwards).
xa_be_x64_jrf_run_lbls(Iv, J, Acc) ->
    case ((J >= 0) andalso (al_car(al_at(Iv, J)) =:= 0)) of
        true -> xa_be_x64_jrf_run_lbls(Iv, al_wrap((J - 1)), al_cons(al_nth(1, al_at(Iv, J)), Acc));
        false -> Acc
    end.

%% True when `ins` never falls through (unconditional jump, return or indirect jump). A `pause` is treated as
%% falling through, which only forgoes forwarding after an unreachable trap tail.
xa_be_x64_jrf_term_p(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 21; AlCase_1 =:= 60 -> true;
        _ -> nil
    end.

%% Concatenate the jump-predecessor facts of labels `ls`; 'bad when any label is non-local or has a bad fact.
xa_be_x64_jrf_label_facts(Ls, Pm, Acc) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> Acc;
        false -> case (not al_truthy(xa_be_x64_peep_local_lbl_p(al_car(Ls)))) of
            true -> bad;
            false -> Fs = maps:get(al_car(Ls), Pm, nil),
            case al_truthy(xa_be_x64_jrf_any_bad_p(Fs)) of
                true -> bad;
                false -> xa_be_x64_jrf_label_facts(al_cdr(Ls), Pm, xa_append_fast(Fs, Acc))
            end
        end
    end.

%% True when the fact list `fs` contains 'bad.
xa_be_x64_jrf_any_bad_p(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_car(Fs) =:= bad) of
            true -> true;
            false -> xa_be_x64_jrf_any_bad_p(al_cdr(Fs))
        end
    end.

%% Join-reload forwarding over a function's IR.
xa_be_x64_join_reload_fwd(Ir) ->
    Iv = xa_air_list_to_vec(Ir),
    N = al_len(Iv),
    LblPos = xa_be_x64_sh_lbl_pos(Iv, 0, N, #{}),
    Pm = xa_be_x64_jrf_preds(Iv, 0, N, LblPos, #{}),
    xa_be_x64_jrf_rw(Iv, 0, N, Pm, nil).

%% True when `ins` is the 3-field instruction `(op a b)` over fixnum operands (no generic list equality).
xa_be_x64_rtc_ins3_p(Ins, Op, A, B) ->
    ((al_car(Ins) =:= Op) andalso (al_nth(1, Ins) =:= A) andalso (al_nth(2, Ins) =:= B)).

%% True for the MV-marker clear `mov qword gs:[224], 0`.
xa_be_x64_rtc_mv_clear_p(Ins) ->
    ((al_car(Ins) =:= 150) andalso (al_nth(1, Ins) =:= 224) andalso (al_nth(2, Ins) =:= 0)).

%% Return the epilogue instructions starting `xs` (callee-saved restores from rbp slots, `mov rsp, rbp; pop rbp`)
%% when they end in `ret`, as `(cons epi-list rest-after-ret)`, else nil.
xa_be_x64_rtc_epi(Xs, K, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case ((K < 5) andalso
            (al_car(al_car(Xs)) =:= 2) andalso
            (al_nth(2, al_car(Xs)) =:= 5) andalso
            (al_nth(3, al_car(Xs)) < 0) andalso
            al_truthy(begin
                R = al_nth(1, al_car(Xs)),
                ((R =:= 3) orelse (R =:= 12) orelse (R =:= 13) orelse (R =:= 14) orelse (R =:= 15))
            end)) of
            true -> xa_be_x64_rtc_epi(al_cdr(Xs), al_wrap((K + 1)), al_cons(al_car(Xs), Acc));
            false -> case (al_truthy(xa_be_x64_rtc_ins3_p(al_car(Xs), 1, 4, 5)) andalso
                al_pairp(al_cdr(Xs)) andalso
                (al_car(al_nth(1, Xs)) =:= 19) andalso
                (al_nth(1, al_nth(1, Xs)) =:= 5) andalso
                al_pairp(al_cdr(al_cdr(Xs))) andalso
                (al_car(al_nth(2, Xs)) =:= 21)) of
                true -> al_cons(lists:reverse([[19, 5] | al_cons([1, 4, 5], Acc)]), al_cdr(al_cdr(al_cdr(Xs))));
                false -> nil
            end
        end
    end.

%% One combined list scan deciding the steady-state peephole passes for a function, returned as a bit mask:
%% 1 a stub-hoisting candidate (a predicted-taken `cmp/test; jcc` targets a hoistable stub), 2 a convertible runtime
%% call-then-return, 4 an arena call or catch-frame push (stub hoisting declined), 8 a frame-address escape (rbp-based
%% `lea`) or catch-frame push (tail-call conversion declined).
xa_be_x64_steady_prescan(Xs, Prev, Stubs, Jccs, Flags) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            case ((is_list(Jccs) andalso Jccs =/= []) andalso
                (is_list(Stubs) andalso Stubs =/= []) andalso
                al_truthy(xa_air_sroa_any_in_p(Jccs, xa_obj_x64_str_set(Stubs, #{})))) of
                true -> (Flags bor 1);
                false -> Flags
            end;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= 0) of
                true -> xa_be_x64_steady_prescan(
                    al_cdr(Xs),
                    Ins,
                    case (al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins))) andalso
                        al_truthy(xa_be_x64_sh_stub_list_p(al_cdr(Xs), 0))) of
                        true -> al_cons(al_nth(1, Ins), Stubs);
                        false -> Stubs
                    end,
                    Jccs,
                    Flags
                );
                false -> case (Op =:= 5) of
                    true -> xa_be_x64_steady_prescan(
                        al_cdr(Xs),
                        Ins,
                        Stubs,
                        case ((is_list(Prev) andalso Prev =/= []) andalso
                            (xa_be_x64_sh_flag_src_mask(Prev) >= 0) andalso
                            al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(2, Ins))) andalso
                            al_truthy(xa_be_x64_sh_hot_arm_p(Prev, al_nth(1, Ins)))) of
                            true -> al_cons(al_nth(2, Ins), Jccs);
                            false -> Jccs
                        end,
                        Flags
                    );
                    false -> case (Op =:= 9) of
                        true -> Tgt = al_nth(1, Ins),
                        F1 = case ((not is_list(Tgt)) orelse (not (string_find(Tgt, "arena", 0) < 0))) of
                            true -> (Flags bor 4);
                            false -> Flags
                        end,
                        F2 = case (((F1 band 2) =:= 0) andalso
                            al_truthy(xa_be_x64_tco_rt_ok_p(Tgt)) andalso
                            (not al_null(xa_be_x64_rtc_epi(
                                case (al_pairp(al_cdr(Xs)) andalso al_truthy(xa_be_x64_rtc_mv_clear_p(al_nth(1, Xs)))) of
                                    true -> al_cdr(al_cdr(Xs));
                                    false -> al_cdr(Xs)
                                end,
                                0,
                                nil
                            )))) of
                            true -> (F1 bor 2);
                            false -> F1
                        end,
                        xa_be_x64_steady_prescan(al_cdr(Xs), Ins, Stubs, Jccs, F2);
                        false -> case ((Op =:= 71) andalso (al_nth(1, Ins) =:= 208)) of
                            true -> xa_be_x64_steady_prescan(al_cdr(Xs), Ins, Stubs, Jccs, (Flags bor 12));
                            false -> case al_truthy(xa_be_x64_sh_rbp_escape_p(Ins)) of
                                true -> xa_be_x64_steady_prescan(al_cdr(Xs), Ins, Stubs, Jccs, (Flags bor 12));
                                false -> xa_be_x64_steady_prescan(al_cdr(Xs), Ins, Stubs, Jccs, Flags)
                            end
                        end
                    end
                end
            end
    end.

%% True when `ins` lets the frame address escape: an rbp-based `lea` (base or SIB index), a register copy of rbp other
%% than the teardown `mov rsp, rbp`, or rbp stored to memory or thread context.
xa_be_x64_sh_rbp_escape_p(Ins) ->
    case al_car(Ins) of
        14 -> (al_nth(2, Ins) =:= 5);
        148 -> ((al_nth(2, Ins) =:= 5) orelse (al_nth(3, Ins) =:= 5));
        1 -> ((al_nth(2, Ins) =:= 5) andalso (not (al_nth(1, Ins) =:= 4)));
        AlCase_1 when AlCase_1 =:= 3; AlCase_1 =:= 39; AlCase_1 =:= 41; AlCase_1 =:= 43; AlCase_1 =:= 45; AlCase_1 =:= 188; AlCase_1 =:= 190; AlCase_1 =:= 248; AlCase_1 =:= 72; AlCase_1 =:= 73; AlCase_1 =:= 74; AlCase_1 =:= 76; AlCase_1 =:= 136; AlCase_1 =:= 144; AlCase_1 =:= 145 -> (al_nth(3, Ins) =:= 5);
        AlCase_2 when AlCase_2 =:= 17; AlCase_2 =:= 56; AlCase_2 =:= 71; AlCase_2 =:= 79 -> (al_nth(2, Ins) =:= 5);
        _ -> nil
    end.

%% Run the steady-state peephole passes a prescan mask selected: stub hoisting (with join-reload forwarding), then
%% the runtime tail-call conversion. Declined wholesale when the frame pointer escapes (`l.fp.get`) and in sandbox or
%% module-less builds.
xa_be_x64_steady_peep(Ir, Fr, HasFpGetP, CallArityM, SafeMin, CmodOut) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse
        al_truthy(HasFpGetP) orelse
        (CmodOut =:= nil orelse CmodOut =:= []) orelse
        al_truthy(xa_cmod_sandbox_p(CmodOut))) of
        true -> Ir;
        false ->
            Pf = xa_be_x64_steady_prescan(Ir, nil, nil, nil, 0),
            Ir1 = case (((Pf band 1) =:= 1) andalso ((Pf band 4) =:= 0)) of
                true -> xa_be_x64_stub_hoist_run(Ir, CallArityM, SafeMin);
                false -> Ir
            end,
            case (((Pf band 2) =:= 2) andalso
                ((Pf band 8) =:= 0) andalso
                (not (xa_be_x64_fr_alloca_base(Fr) < 0)) andalso
                al_truthy(xa_be_x64_rt_tailcall_any_p(Ir1))) of
                true -> xa_be_x64_rt_tailcall(Ir1, nil);
                false -> Ir1
            end
    end.

%% Runtime helpers `xa-be-x64-rt-tailcall` may tail-jump to: single-value allocators whose only failure, out of
%% memory, is a fatal exit (shared with AArch64 TCO). Raising helpers (`rt_b_vec_ref`, `rt_add2`, ...)
%% stay calls so runtime backtraces preserve the calling frame.
xa_be_x64_tco_rt_ok_p(Lbl) ->
    (is_list(Lbl) andalso
        ((Lbl =:= "rt_alloc") orelse (Lbl =:= "rt_alloc_slow") orelse (Lbl =:= "rt_b_cons"))).

%% True when `xa-be-x64-rt-tailcall` would rewrite some call of `xs` (its first rewrite site is the first position
%% passing the same test), so a list without one is kept as is.
xa_be_x64_rt_tailcall_any_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Ins = al_car(Xs),
            case (al_car(Ins) =:= 9) of
                true ->
                    case al_truthy(xa_be_x64_tco_rt_ok_p(al_nth(1, Ins))) of
                        true ->
                            begin
                                R1 = case (al_pairp(al_cdr(Xs)) andalso al_truthy(xa_be_x64_rtc_mv_clear_p(al_nth(1, Xs)))) of
                                    true -> al_cdr(al_cdr(Xs));
                                    false -> al_cdr(Xs)
                                end,
                                (not al_null(xa_be_x64_rtc_epi(R1, 0, nil)))
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> true;
            false -> xa_be_x64_rt_tailcall_any_p(al_cdr(Xs))
        end
    end.

%% Rewrite every eligible runtime call-then-return into a tail jump.
xa_be_x64_rt_tailcall(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            case ((al_car(Ins) =:= 9) andalso al_truthy(xa_be_x64_tco_rt_ok_p(al_nth(1, Ins)))) of
                true ->
                    R1 = case (al_pairp(al_cdr(Xs)) andalso al_truthy(xa_be_x64_rtc_mv_clear_p(al_nth(1, Xs)))) of
                        true -> al_cdr(al_cdr(Xs));
                        false -> al_cdr(Xs)
                    end,
                    Ep = xa_be_x64_rtc_epi(R1, 0, nil),
                    case (Ep =:= nil orelse Ep =:= []) of
                        true -> xa_be_x64_rt_tailcall(al_cdr(Xs), al_cons(Ins, Acc));
                        false -> xa_be_x64_rt_tailcall(al_cdr(Ep), al_cons([7, al_nth(1, Ins)], xa_rev_prepend(al_car(Ep), Acc)))
                    end;
                false -> xa_be_x64_rt_tailcall(al_cdr(Xs), al_cons(Ins, Acc))
            end
    end.

%% True when `ins` may grow the stack: a call, push, push-imm, `sub rsp`, `add rsp` with a negative or unknown
%% immediate, or any other instruction writing rsp (fail closed).
xa_be_x64_gs_grow_p(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 9; AlCase_1 =:= 59; AlCase_1 =:= 18; AlCase_1 =:= 20 -> true;
        12 -> (al_nth(1, Ins) =:= 4);
        11 -> ((al_nth(1, Ins) =:= 4) andalso (not (is_number(al_nth(2, Ins)) andalso (al_nth(2, Ins) >= 0))));
        AlCase_2 when AlCase_2 =:= 72; AlCase_2 =:= 73 -> (al_nth(3, Ins) =:= 4);
        AlCase_3 when AlCase_3 =:= 76; AlCase_3 =:= 140; AlCase_3 =:= 145 -> (al_nth(2, Ins) =:= 4);
        AlCase_4 when AlCase_4 =:= 1; AlCase_4 =:= 2; AlCase_4 =:= 4; AlCase_4 =:= 14; AlCase_4 =:= 15; AlCase_4 =:= 16; AlCase_4 =:= 19; AlCase_4 =:= 23; AlCase_4 =:= 24; AlCase_4 =:= 25; AlCase_4 =:= 26; AlCase_4 =:= 27; AlCase_4 =:= 29; AlCase_4 =:= 30; AlCase_4 =:= 31; AlCase_4 =:= 32; AlCase_4 =:= 33; AlCase_4 =:= 34; AlCase_4 =:= 35; AlCase_4 =:= 36; AlCase_4 =:= 37; AlCase_4 =:= 38; AlCase_4 =:= 40; AlCase_4 =:= 42; AlCase_4 =:= 44; AlCase_4 =:= 187; AlCase_4 =:= 245; AlCase_4 =:= 246; AlCase_4 =:= 247; AlCase_4 =:= 56; AlCase_4 =:= 57; AlCase_4 =:= 58; AlCase_4 =:= 61; AlCase_4 =:= 62; AlCase_4 =:= 67; AlCase_4 =:= 69; AlCase_4 =:= 70; AlCase_4 =:= 77; AlCase_4 =:= 78; AlCase_4 =:= 189; AlCase_4 =:= 80; AlCase_4 =:= 84; AlCase_4 =:= 93; AlCase_4 =:= 120; AlCase_4 =:= 132; AlCase_4 =:= 135; AlCase_4 =:= 137; AlCase_4 =:= 183; AlCase_4 =:= 138; AlCase_4 =:= 207; AlCase_4 =:= 139; AlCase_4 =:= 141; AlCase_4 =:= 143; AlCase_4 =:= 148; AlCase_4 =:= 163; AlCase_4 =:= 177; AlCase_4 =:= 260; AlCase_4 =:= 261; AlCase_4 =:= 266; AlCase_4 =:= 271; AlCase_4 =:= 272 -> (al_nth(1, Ins) =:= 4);
        _ -> nil
    end.

%% Worklist walk over instruction indices reachable from the entry without crossing a frame push `(18 5)`: true when
%% none of them grows the stack and every transfer is understood (body labels, external error/tail exits, returns).
% local
% !unique: Seen: !map
% -spec xa_be_x64_gs_reach_ok_p(any(), any(), any(), any(), map(), any()) -> any().
xa_be_x64_gs_reach_ok_p(Iv, N, LblPos, Wl, Seen, Budget) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Wl), Seen) of
            true -> xa_be_x64_gs_reach_ok_p(Iv, N, LblPos, al_cdr(Wl), Seen, Budget);
            false -> xa_be_x64_gs_reach_walk(
                Iv,
                N,
                LblPos,
                xa_be_x64_sh_path_body(Iv, N, al_car(Wl)),
                al_cdr(Wl),
                al_put(Seen, al_car(Wl), true),
                Budget
            )
        end
    end.

%% Straight-line part of `xa-be-x64-gs-reach-ok-p` from index `i`; a label already covered ends the path.
% local
% !unique: Seen: !map
% -spec xa_be_x64_gs_reach_walk(any(), any(), any(), any(), any(), map(), any()) -> any().
xa_be_x64_gs_reach_walk(Iv, N, LblPos, I, Wl, Seen, Budget) ->
    case ((Budget =< 0) orelse (I >= N)) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            Op = al_car(Ins),
            B1 = al_wrap((Budget - 1)),
            case (Op =:= 0) of
                true -> case maps:is_key(I, Seen) of
                    true -> xa_be_x64_gs_reach_ok_p(Iv, N, LblPos, Wl, Seen, B1);
                    false -> xa_be_x64_gs_reach_walk(Iv, N, LblPos, al_wrap((I + 1)), Wl, al_put(Seen, I, true), B1)
                end;
                false -> case al_truthy(xa_be_x64_gs_push_rbp_p(Ins)) of
                    true -> xa_be_x64_gs_reach_ok_p(Iv, N, LblPos, Wl, Seen, B1);
                    false -> case al_truthy(xa_be_x64_gs_grow_p(Ins)) of
                        true -> nil;
                        false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                            true -> Tgt = al_nth(2, Ins),
                            Ti = maps:get(Tgt, LblPos, nil),
                            case (not (Ti =:= nil orelse Ti =:= [])) of
                                true -> xa_be_x64_gs_reach_walk(Iv, N, LblPos, al_wrap((I + 1)), al_cons(Ti, Wl), Seen, B1);
                                false -> case al_truthy(xa_be_x64_peep_local_lbl_p(Tgt)) of
                                    true -> nil;
                                    false -> xa_be_x64_gs_reach_walk(Iv, N, LblPos, al_wrap((I + 1)), Wl, Seen, B1)
                                end
                            end;
                            false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                                true -> Tgt_1 = al_nth(1, Ins),
                                Ti_1 = maps:get(Tgt_1, LblPos, nil),
                                case (not (Ti_1 =:= nil orelse Ti_1 =:= [])) of
                                    true -> xa_be_x64_gs_reach_ok_p(Iv, N, LblPos, al_cons(Ti_1, Wl), Seen, B1);
                                    false -> case al_truthy(xa_be_x64_peep_local_lbl_p(Tgt_1)) of
                                        true -> nil;
                                        false -> xa_be_x64_gs_reach_ok_p(Iv, N, LblPos, Wl, Seen, B1)
                                    end
                                end;
                                false -> case ((Op =:= 21) orelse ((Op =:= 75) andalso al_truthy(xa_be_x64_sh_pause_exit_p(Iv, I)))) of
                                    true -> xa_be_x64_gs_reach_ok_p(Iv, N, LblPos, Wl, Seen, B1);
                                    false -> case (Op =:= 60) of
                                        true -> nil;
                                        false -> xa_be_x64_gs_reach_walk(Iv, N, LblPos, al_wrap((I + 1)), Wl, Seen, B1)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Collect the indices of every frame push `(18 5)` in `iv`, requiring each to be followed by `mov rbp, rsp`;
%% returns -1 on a malformed frame push.
xa_be_x64_gs_pushes(Iv, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false -> case al_truthy(xa_be_x64_gs_push_rbp_p(al_at(Iv, I))) of
            true -> case ((al_wrap((I + 1)) < N) andalso
                al_truthy(xa_be_x64_rtc_ins3_p(al_at(Iv, al_wrap((I + 1))), 1, 5, 4))) of
                true -> xa_be_x64_gs_pushes(Iv, al_wrap((I + 1)), N, al_cons(I, Acc));
                false -> -1
            end;
            false -> xa_be_x64_gs_pushes(Iv, al_wrap((I + 1)), N, Acc)
        end
    end.

%% True when the flags register is dead at index `i`: every forward path rewrites RFLAGS before a conditional
%% branch, cmov, setcc or carry use reads them (bounded; unknown transfers fail closed).
% local
% !unique: Seen: !map
% -spec xa_be_x64_gs_flags_dead_p(any(), any(), any(), any(), map(), any()) -> any().
xa_be_x64_gs_flags_dead_p(Iv, N, LblPos, Wl, Seen, Budget) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Wl), Seen) of
            true -> xa_be_x64_gs_flags_dead_p(Iv, N, LblPos, al_cdr(Wl), Seen, Budget);
            false -> xa_be_x64_gs_flags_walk(
                Iv,
                N,
                LblPos,
                xa_be_x64_sh_path_body(Iv, N, al_car(Wl)),
                al_cdr(Wl),
                al_put(Seen, al_car(Wl), true),
                Budget
            )
        end
    end.

%% Straight-line part of `xa-be-x64-gs-flags-dead-p` from index `i`; a label already covered ends the path.
% local
% !unique: Seen: !map
% -spec xa_be_x64_gs_flags_walk(any(), any(), any(), any(), any(), map(), any()) -> any().
xa_be_x64_gs_flags_walk(Iv, N, LblPos, I, Wl, Seen, Budget) ->
    case ((Budget =< 0) orelse (I >= N)) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            Op = al_car(Ins),
            B1 = al_wrap((Budget - 1)),
            case (Op =:= 0) of
                true -> case maps:is_key(I, Seen) of
                    true -> xa_be_x64_gs_flags_dead_p(Iv, N, LblPos, Wl, Seen, B1);
                    false -> xa_be_x64_gs_flags_walk(Iv, N, LblPos, al_wrap((I + 1)), Wl, al_put(Seen, I, true), B1)
                end;
                false -> case ((Op =:= 51) orelse (Op =:= 191) orelse (Op =:= 267)) of
                    true -> xa_be_x64_gs_flags_walk(Iv, N, LblPos, al_wrap((I + 1)), Wl, Seen, B1);
                    false -> case ((Op =:= 5) orelse (Op =:= 6) orelse (Op =:= 60)) of
                        true -> nil;
                        false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                            true -> Tgt = al_nth(1, Ins),
                            Ti = maps:get(Tgt, LblPos, nil),
                            case (not (Ti =:= nil orelse Ti =:= [])) of
                                true -> xa_be_x64_gs_flags_dead_p(Iv, N, LblPos, al_cons(Ti, Wl), Seen, B1);
                                false -> case al_truthy(xa_be_x64_peep_local_lbl_p(Tgt)) of
                                    true -> nil;
                                    false -> xa_be_x64_gs_flags_dead_p(Iv, N, LblPos, Wl, Seen, B1)
                                end
                            end;
                            false -> case ((Op =:= 21) orelse ((Op =:= 75) andalso al_truthy(xa_be_x64_sh_pause_exit_p(Iv, I)))) of
                                true -> xa_be_x64_gs_flags_dead_p(Iv, N, LblPos, Wl, Seen, B1);
                                false -> U = xa_be_x64_lv_step(Ins, 0, nil, nil, nil, 61759),
                                A = xa_be_x64_lv_step(Ins, 131071, nil, nil, nil, 61759),
                                case (not ((U band 65536) =:= 0)) of
                                    true -> nil;
                                    false -> case ((A band 65536) =:= 0) of
                                        true -> xa_be_x64_gs_flags_dead_p(Iv, N, LblPos, Wl, Seen, B1);
                                        false -> xa_be_x64_gs_flags_walk(Iv, N, LblPos, al_wrap((I + 1)), Wl, Seen, B1)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% True when r11 and RFLAGS are dead at every frame-push index in `ps`.
xa_be_x64_gs_clobber_ok_p(Ps, Iv, N, LblPos) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false ->
            Lc = xa_be_x64_gs_local_clobber(Iv, al_car(Ps), N, nil, nil, 24),
            case (Lc =:= live) of
                true -> nil;
                false -> case ((not (Lc =:= dead)) andalso
                    (not al_truthy(xa_be_x64_sh_dead_p(Iv, N, LblPos, reg, 11, nil, [al_car(Ps)], #{}, 512)))) of
                    true -> nil;
                    false -> case ((not (Lc =:= dead)) andalso
                        (not al_truthy(xa_be_x64_gs_flags_dead_p(Iv, N, LblPos, [al_car(Ps)], #{}, 512)))) of
                        true -> nil;
                        false -> xa_be_x64_gs_clobber_ok_p(al_cdr(Ps), Iv, N, LblPos)
                    end
                end
            end
    end.

%% Straight-line r11/RFLAGS check from frame push index `i`: 'dead once both are written before any read, 'live on a
%% read first, 'unknown at control flow, a label or after `k` instructions (the caller then runs the CFG walks).
xa_be_x64_gs_local_clobber(Iv, I, N, R11Done, FlDone, K) ->
    case ((I >= N) orelse (K =< 0)) of
        true -> unknown;
        false ->
            Ins = al_at(Iv, I),
            Op = al_car(Ins),
            case al_truthy(case Op of
                AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 21; AlCase_1 =:= 51; AlCase_1 =:= 191; AlCase_1 =:= 267; AlCase_1 =:= 60; AlCase_1 =:= 75 -> true;
                _ -> nil
            end) of
                true -> unknown;
                false ->
                    U = xa_be_x64_lv_step(Ins, 0, nil, nil, nil, 61759),
                    A = xa_be_x64_lv_step(Ins, 131071, nil, nil, nil, 61759),
                    case ((not al_truthy(R11Done)) andalso (not ((U band 2048) =:= 0))) of
                        true -> live;
                        false -> case ((not al_truthy(FlDone)) andalso (not ((U band 65536) =:= 0))) of
                            true -> live;
                            false -> R1 = case R11Done of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    ((A band 2048) =:= 0)
                            end,
                            F1 = case FlDone of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    ((A band 65536) =:= 0)
                            end,
                            case (al_truthy(R1) andalso al_truthy(F1)) of
                                true -> dead;
                                false -> xa_be_x64_gs_local_clobber(Iv, al_wrap((I + 1)), N, R1, F1, al_wrap((K - 1)))
                            end
                        end
                    end
            end
    end.

%% Rebuild `iv` from index `i` (dropping the entry guard at `g0 .. g0 + 2`) with the fast guard before each frame push.
xa_be_x64_gs_rebuild(Iv, I, N, G0, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> case ((I >= G0) andalso (I < al_wrap((G0 + 3)))) of
            true -> xa_be_x64_gs_rebuild(Iv, al_wrap((I + 1)), N, G0, Acc);
            false -> case al_truthy(xa_be_x64_gs_push_rbp_p(al_at(Iv, I))) of
                true -> xa_be_x64_gs_rebuild(
                    Iv,
                    al_wrap((I + 1)),
                    N,
                    G0,
                    [al_at(Iv, I) | [[5, "be", "rt_sb_stack_err"] | [[22, 4, 11] | al_cons([70, 11, 504], Acc)]]]
                );
                false -> xa_be_x64_gs_rebuild(Iv, al_wrap((I + 1)), N, G0, al_cons(al_at(Iv, I), Acc))
            end
        end
    end.

%% Cheap list precheck for guard sinking: the entry labels are followed by the fast guard, something other than the
%% frame push comes next, and some frame push exists later.
xa_be_x64_gs_precheck(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Xs)) =:= 0) of
            true -> xa_be_x64_gs_precheck(al_cdr(Xs));
            false -> case al_pairp(al_cdr(Xs)) of
                true ->
                    case al_pairp(al_cdr(al_cdr(Xs))) of
                        true ->
                            case al_pairp(al_cdr(al_cdr(al_cdr(Xs)))) of
                                true ->
                                    case al_truthy(xa_be_x64_gs_fast_guard_p(al_car(Xs), al_nth(1, Xs), al_nth(2, Xs))) of
                                        true ->
                                            case (not al_truthy(xa_be_x64_gs_push_rbp_p(al_nth(3, Xs)))) of
                                                true ->
                                                    xa_be_x64_gs_has_push_p(al_cdr(al_cdr(al_cdr(Xs))));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% True when `xs` contains a frame push `(18 5)`.
xa_be_x64_gs_has_push_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_gs_push_rbp_p(al_car(Xs))) of
            true -> true;
            false -> xa_be_x64_gs_has_push_p(al_cdr(Xs))
        end
    end.

%% True for a frame push `push rbp` `(18 5)`.
xa_be_x64_gs_push_rbp_p(Ins) ->
    ((al_car(Ins) =:= 18) andalso (al_nth(1, Ins) =:= 5)).

%% True when `a b c` are the 3-instruction fast stack guard `mov r11, gs:[504]; cmp rsp, r11; jbe rt_sb_stack_err`.
xa_be_x64_gs_fast_guard_p(A, B, C) ->
    case al_truthy(xa_be_x64_rtc_ins3_p(A, 70, 11, 504)) of
        true ->
            case al_truthy(xa_be_x64_rtc_ins3_p(B, 22, 4, 11)) of
                true ->
                    ((al_car(C) =:= 5) andalso (al_nth(2, C) =:= "rt_sb_stack_err") andalso (al_nth(1, C) =:= "be"));
                false -> nil
            end;
        false -> nil
    end.

%% Index of the first non-label instruction of `iv` from `i`.
xa_be_x64_gs_skip_lbls(Iv, I, N) ->
    case ((I < N) andalso (al_car(al_at(Iv, I)) =:= 0)) of
        true -> xa_be_x64_gs_skip_lbls(Iv, al_wrap((I + 1)), N);
        false -> I
    end.

%% Sink a function's entry fast guard onto its frame pushes when that leaves some path guard-free (outside sandbox
%% builds); otherwise return `ir` unchanged.
xa_be_x64_guard_sink(Ir, Cmod) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse
        (Cmod =:= nil orelse Cmod =:= []) orelse
        al_truthy(xa_cmod_sandbox_p(Cmod)) orelse
        (not al_truthy(xa_be_x64_gs_precheck(Ir)))) of
        true -> Ir;
        false -> case al_truthy(xa_be_x64_gs_traps_only_p(Ir)) of
            true -> xa_be_x64_gs_sink_list(Ir, nil, nil);
            false -> xa_be_x64_guard_sink_cfg(Ir)
        end
    end.

%% True when every stack-growing instruction of `xs` sits inside a trap frame `push rbp; mov rbp, rsp; call trap;
%% pause` (a frameless function whose only growth is its noreturn trap paths): there r11 and RFLAGS are dead at the
%% frame push (the trap call clobbers both and never returns), so the guard moves without any CFG walk.
xa_be_x64_gs_traps_only_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_x64_gs_push_rbp_p(al_car(Xs))) of
            true -> case al_truthy(xa_be_x64_fgs_trap_frame_p(Xs)) of
                true ->
                    xa_be_x64_gs_traps_only_p(al_cdr(al_cdr(al_cdr(al_cdr(Xs)))));
                false -> nil
            end;
            false -> case al_truthy(xa_be_x64_gs_grow_p(al_car(Xs))) of
                true -> nil;
                false -> xa_be_x64_gs_traps_only_p(al_cdr(Xs))
            end
        end
    end.

%% True when `xs` starts with a trap frame `(18 5) (1 5 4) (9 trap) (75)` calling a noreturn runtime trap.
xa_be_x64_fgs_trap_frame_p(Xs) ->
    case al_pairp(al_cdr(Xs)) of
        true ->
            case al_truthy(xa_be_x64_rtc_ins3_p(al_nth(1, Xs), 1, 5, 4)) of
                true ->
                    case al_pairp(al_cdr(al_cdr(Xs))) of
                        true ->
                            case (al_car(al_nth(2, Xs)) =:= 9) of
                                true ->
                                    case al_truthy(xa_be_x64_gcd_noreturn_lbl_p(al_nth(1, al_nth(2, Xs)))) of
                                        true ->
                                            (al_pairp(al_cdr(al_cdr(al_cdr(Xs)))) andalso (al_car(al_nth(3, Xs)) =:= 75));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Rebuild list `xs` without its entry guard (the first one seen, after the entry labels) and with the fast guard in
%% front of every frame push, onto reversed `acc`.
xa_be_x64_gs_sink_list(Xs, Dropped, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((not al_truthy(Dropped)) andalso (al_car(al_car(Xs)) =:= 70)) of
            true -> xa_be_x64_gs_sink_list(al_cdr(al_cdr(al_cdr(Xs))), true, Acc);
            false -> case al_truthy(xa_be_x64_gs_push_rbp_p(al_car(Xs))) of
                true -> xa_be_x64_gs_sink_list(
                    al_cdr(Xs),
                    Dropped,
                    [al_car(Xs) | [[5, "be", "rt_sb_stack_err"] | [[22, 4, 11] | al_cons([70, 11, 504], Acc)]]]
                );
                false -> xa_be_x64_gs_sink_list(al_cdr(Xs), Dropped, al_cons(al_car(Xs), Acc))
            end
        end
    end.

%% Guard sinking for functions with framed regions: CFG walks prove that no stack growth is reachable before a frame
%% push and that r11 and RFLAGS are dead at every frame push.
xa_be_x64_guard_sink_cfg(Ir) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> Ir;
        false ->
            Iv = xa_air_list_to_vec(Ir),
            N = al_len(Iv),
            G0 = xa_be_x64_gs_skip_lbls(Iv, 0, N),
            case (not ((al_wrap((G0 + 3)) < N) andalso
                al_truthy(xa_be_x64_gs_fast_guard_p(al_at(Iv, G0), al_at(Iv, al_wrap((G0 + 1))), al_at(Iv, al_wrap((G0 + 2))))) andalso
                (not al_truthy(xa_be_x64_gs_push_rbp_p(al_at(Iv, al_wrap((G0 + 3)))))))) of
                true -> Ir;
                false ->
                    Ps = xa_be_x64_gs_pushes(Iv, al_wrap((G0 + 3)), N, nil),
                    case ((not (is_list(Ps) andalso Ps =/= [])) orelse (xa_list_len(Ps) > 64)) of
                        true -> Ir;
                        false ->
                            LblPos = xa_be_x64_sh_body_lbl_pos(Iv, al_wrap((G0 + 3)), N, #{}),
                            case (al_truthy(xa_be_x64_gs_reach_ok_p(Iv, N, LblPos, [al_wrap((G0 + 3))], #{}, 4096)) andalso
                                al_truthy(xa_be_x64_gs_clobber_ok_p(Ps, Iv, N, LblPos))) of
                                true -> xa_be_x64_gs_rebuild(Iv, 0, N, G0, nil);
                                false -> Ir
                            end
                    end
            end
    end.

%% Counts the `(blk-ref name ...)` operands naming each block anywhere in the worklist of operand trees, so a block
%% reached by any branch, switch arm or handler edge other than the one being examined is never treated as single-entry.
% local
xa_be_x64_nzc_refs(Stk, M) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> M;
        false -> case (not al_pairp(al_car(Stk))) of
            true -> xa_be_x64_nzc_refs(al_cdr(Stk), M);
            false -> case ((al_car(al_car(Stk)) =:= 'blk-ref') andalso al_pairp(al_cdr(al_car(Stk)))) of
                true -> Nm = al_nth(1, al_car(Stk)),
                xa_be_x64_nzc_refs(
                    al_cons(al_cdr(al_cdr(al_car(Stk))), al_cdr(Stk)),
                    al_put(M, Nm, al_wrap((case maps:is_key(Nm, M) of
                        true -> maps:get(Nm, M, nil);
                        false -> 0
                    end + 1)))
                );
                false -> xa_be_x64_nzc_refs([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], M)
            end
        end
    end.

%% Pushes every instruction's and terminator's args of blocks i..n-1 onto acc, the worklist xa-be-x64-nzc-refs scans.
% local
xa_be_x64_nzc_all_forms(Blks, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            B = xa_air_v_blk_at(Blks, I),
            Insts = xa_air_blk_insts(B),
            Tm = xa_air_blk_term(B),
            xa_be_x64_nzc_all_forms(
                Blks,
                al_wrap((I + 1)),
                N,
                xa_be_x64_nzc_insts_forms(
                    Insts,
                    0,
                    xa_air_v_ninsts(Insts),
                    case (Tm =:= nil orelse Tm =:= []) of
                        true -> Acc;
                        false -> al_cons(xa_air_term_args(Tm), Acc)
                    end
                )
            )
    end.

%% Pushes the operand lists of instructions i..n-1 of one block onto acc.
% local
xa_be_x64_nzc_insts_forms(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_be_x64_nzc_insts_forms(
                Insts,
                al_wrap((I + 1)),
                N,
                al_cons(xa_air_inst_args(xa_air_v_inst_at(Insts, I)), Acc)
            )
    end.

%% Maps every single-destination instruction's SSA name to that instruction (AIR-L defines each name once).
% local
xa_be_x64_nzc_defs(Blks, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blks, I)),
            xa_be_x64_nzc_defs(
                Blks,
                al_wrap((I + 1)),
                N,
                xa_be_x64_nzc_defs_insts(Insts, 0, xa_air_v_ninsts(Insts), M)
            )
    end.

%% Adds the single-destination definitions of instructions i..n-1 to m.
% local
xa_be_x64_nzc_defs_insts(Insts, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            xa_be_x64_nzc_defs_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                    true -> al_put(M, xa_air_v_dst_name(al_car(Ds)), Ins);
                    false -> M
                end
            )
    end.

%% Splits an `l.ne`/`l.eq` of an i64 variable and an integer immediate (either order) into (var-name . k), else nil.
% local
xa_be_x64_nzc_var_imm(Args, Valtbl) ->
    A = al_nth(0, Args),
    B = al_nth(1, Args),
    case ((xa_air_v_op_tag(A) =:= var) andalso
        (xa_air_v_op_tag(B) =:= 'imm-i') andalso
        (al_str(xa_air_v_op_type(A, Valtbl)) =:= "i64")) of
        true -> al_cons(xa_air_v_op_arg1(A), xa_air_v_op_arg1(B));
        false -> case ((xa_air_v_op_tag(B) =:= var) andalso
            (xa_air_v_op_tag(A) =:= 'imm-i') andalso
            (al_str(xa_air_v_op_type(B, Valtbl)) =:= "i64")) of
            true -> al_cons(xa_air_v_op_arg1(B), xa_air_v_op_arg1(A));
            false -> nil
        end
    end.

%% True when `v` is `(l.val.bits p)` of a proven fixnum `p` (low 3 bits zero, so `v != 0` iff `(v >> 3) != 0`).
% local
xa_be_x64_nzc_fix_bits_p(V, Defs, Valtbl) ->
    Vd = maps:get(V, Defs, nil),
    Vargs = case ((not (Vd =:= nil orelse Vd =:= [])) andalso (al_str(xa_air_inst_op(Vd)) =:= "l.val.bits")) of
        true -> xa_air_inst_args(Vd);
        false -> nil
    end,
    P = case ((is_list(Vargs) andalso Vargs =/= []) andalso (xa_air_v_op_tag(al_car(Vargs)) =:= var)) of
        true -> xa_air_v_op_arg1(al_car(Vargs));
        false -> nil
    end,
    Vt = case (P =:= nil orelse P =:= []) of
        true -> nil;
        false -> maps:get(P, Valtbl, nil)
    end,
    Fs = case (is_list(Vt) andalso Vt =/= []) of
        true -> al_nth(2, Vt);
        false -> nil
    end,
    Pd = case (P =:= nil orelse P =:= []) of
        true -> nil;
        false -> maps:get(P, Defs, nil)
    end,
    case (not (P =:= nil orelse P =:= [])) of
        true ->
            case xa_air_v_has_fact_p(Fs, "fix") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((not (Pd =:= nil orelse Pd =:= [])) andalso (al_str(xa_air_inst_op(Pd)) =:= "l.fix.word"))
            end;
        false -> nil
    end.

%% True when i64 instruction `ins` computes zero exactly when var v equals k: `v ^ k`, `v - k`, `v + (-k)`,
%% `~v` for k = -1, or `(l.sar v 3)` when `v-fix-p` proves low 3 bits of `v` zero (`k = 0`).
% local
xa_be_x64_nzc_diff_p(Ins, V, K, VFixP) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    A = al_nth(0, Args),
    B = al_nth(1, Args),
    AV = ((xa_air_v_op_tag(A) =:= var) andalso (xa_air_v_op_arg1(A) =:= V)),
    BV = ((xa_air_v_op_tag(B) =:= var) andalso (xa_air_v_op_arg1(B) =:= V)),
    AK = ((xa_air_v_op_tag(A) =:= 'imm-i') andalso (xa_air_v_op_arg1(A) == K)),
    BK = ((xa_air_v_op_tag(B) =:= 'imm-i') andalso (xa_air_v_op_arg1(B) == K)),
    case (not (al_str(xa_air_v_param_type(al_car(xa_air_inst_dsts(Ins)))) =:= "i64")) of
        true -> nil;
        false -> case (Op =:= "l.xor") of
            true -> case case al_truthy(AV) of true -> BK; false -> nil end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(BV) of true -> AK; false -> nil end
            end;
            false -> case (Op =:= "l.sub") of
                true -> case al_truthy(AV) of true -> BK; false -> nil end;
                false -> case (Op =:= "l.add") of
                    true -> case case al_truthy(AV) of
                        true ->
                            ((xa_air_v_op_tag(B) =:= 'imm-i') andalso ((xa_air_v_op_arg1(B) + K) == 0));
                        false -> nil
                    end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case al_truthy(BV) of
                                true ->
                                    ((xa_air_v_op_tag(A) =:= 'imm-i') andalso ((xa_air_v_op_arg1(A) + K) == 0));
                                false -> nil
                            end
                    end;
                    false -> case (Op =:= "l.not") of
                        true -> case al_truthy(AV) of true -> (K == -1); false -> nil end;
                        false -> case (Op =:= "l.sar") of
                            true -> case al_truthy(VFixP) of
                                true ->
                                    case al_truthy(AV) of
                                        true ->
                                            ((xa_air_v_op_tag(B) =:= 'imm-i') andalso (xa_air_v_op_arg1(B) == 3));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Scans the instructions of a single-entry block in which v != k holds, adding to res the destination of each i64
%% `l.ctz` whose operand is v (k = 0) or an earlier value of the block that is zero only when v = k.
% local
xa_be_x64_nzc_scan(Insts, I, N, V, K, VFixP, Nzs, Res) ->
    case (I >= N) of
        true -> Res;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            D = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> al_car(Ds);
                false -> nil
            end,
            Args = xa_air_inst_args(Ins),
            A = case (is_list(Args) andalso Args =/= []) of
                true -> al_car(Args);
                false -> nil
            end,
            case (D =:= nil orelse D =:= []) of
                true -> xa_be_x64_nzc_scan(Insts, al_wrap((I + 1)), N, V, K, VFixP, Nzs, Res);
                false -> case ((al_str(xa_air_inst_op(Ins)) =:= "l.ctz") andalso
                    (xa_air_v_op_tag(A) =:= var) andalso
                    (al_str(xa_air_v_param_type(D)) =:= "i64") andalso
                    maps:is_key(xa_air_v_op_arg1(A), Nzs)) of
                    true -> xa_be_x64_nzc_scan(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        V,
                        K,
                        VFixP,
                        Nzs,
                        al_put(Res, xa_air_v_dst_name(D), true)
                    );
                    false -> case al_truthy(xa_be_x64_nzc_diff_p(Ins, V, K, VFixP)) of
                        true -> xa_be_x64_nzc_scan(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            V,
                            K,
                            VFixP,
                            al_put(Nzs, xa_air_v_dst_name(D), true),
                            Res
                        );
                        false -> xa_be_x64_nzc_scan(Insts, al_wrap((I + 1)), N, V, K, VFixP, Nzs, Res)
                    end
                end
            end
    end.

%% For block i ending in `br c T F` with c = `v != k` (or `v == k`), scans the arm where v != k when that arm is not
%% the entry block, is not the other arm too, and has exactly one incoming reference (this branch).
% local
xa_be_x64_nzc_blk(Blks, I, Defs, Refs, Valtbl, Entry, Res) ->
    Tm = xa_air_blk_term(xa_air_v_blk_at(Blks, I)),
    Targs = case (not (Tm =:= nil orelse Tm =:= [])) of
        true -> xa_air_term_args(Tm);
        false -> nil
    end,
    C = case (is_list(Targs) andalso Targs =/= []) of
        true -> al_car(Targs);
        false -> nil
    end,
    Cdef = case ((not (Tm =:= nil orelse Tm =:= [])) andalso
        (al_str(xa_air_term_op(Tm)) =:= "br") andalso
        (xa_air_v_op_tag(C) =:= var) andalso
        maps:is_key(xa_air_v_op_arg1(C), Defs)) of
        true -> maps:get(xa_air_v_op_arg1(C), Defs, nil);
        false -> nil
    end,
    Cop = case (Cdef =:= nil orelse Cdef =:= []) of
        true -> "";
        false -> al_str(xa_air_inst_op(Cdef))
    end,
    Vk = case ((Cop =:= "l.ne") orelse (Cop =:= "l.eq")) of
        true -> xa_be_x64_nzc_var_imm(xa_air_inst_args(Cdef), Valtbl);
        false -> nil
    end,
    Tn = case (Vk =:= nil orelse Vk =:= []) of
        true -> nil;
        false -> xa_air_v_op_arg1(al_nth(1, Targs))
    end,
    Fn = case (Vk =:= nil orelse Vk =:= []) of
        true -> nil;
        false -> xa_air_v_op_arg1(al_nth(2, Targs))
    end,
    Sn = case (Cop =:= "l.ne") of
        true -> Tn;
        false -> Fn
    end,
    case ((Vk =:= nil orelse Vk =:= []) orelse
        (not is_list(Tn)) orelse
        (not is_list(Fn)) orelse
        (Tn =:= Fn) orelse
        (Sn =:= Entry) orelse
        (not maps:is_key(Sn, Refs)) orelse
        (not (maps:get(Sn, Refs, nil) =:= 1))) of
        true -> Res;
        false ->
            xa_be_x64_nzc_target(
                Blks,
                0,
                xa_air_v_nblks(Blks),
                Sn,
                al_car(Vk),
                al_cdr(Vk),
                case (al_cdr(Vk) == 0) of
                    true ->
                        xa_be_x64_nzc_fix_bits_p(al_car(Vk), Defs, Valtbl);
                    false -> nil
                end,
                Res
            )
    end.

%% Finds block sn and scans it with v != k known (an initial nonzero set {v} when k = 0).
% local
xa_be_x64_nzc_target(Blks, J, N, Sn, V, K, VFixP, Res) ->
    case (J >= N) of
        true -> Res;
        false -> case (xa_air_blk_name(xa_air_v_blk_at(Blks, J)) =:= Sn) of
            true -> Insts = xa_air_blk_insts(xa_air_v_blk_at(Blks, J)),
            xa_be_x64_nzc_scan(
                Insts,
                0,
                xa_air_v_ninsts(Insts),
                V,
                K,
                VFixP,
                case (K == 0) of
                    true -> al_put(#{}, V, true);
                    false -> #{}
                end,
                Res
            );
            false -> xa_be_x64_nzc_target(Blks, al_wrap((J + 1)), N, Sn, V, K, VFixP, Res)
        end
    end.

%% Applies xa-be-x64-nzc-blk to blocks i..n-1.
% local
xa_be_x64_nzc_blks(Blks, I, N, Defs, Refs, Valtbl, Entry, Res) ->
    case (I >= N) of
        true -> Res;
        false ->
            xa_be_x64_nzc_blks(
                Blks,
                al_wrap((I + 1)),
                N,
                Defs,
                Refs,
                Valtbl,
                Entry,
                xa_be_x64_nzc_blk(Blks, I, Defs, Refs, Valtbl, Entry, Res)
            )
    end.

%% True when some instruction of blocks i..n-1 is an `l.ctz` (so functions without one skip the analysis).
% local
xa_be_x64_nzc_has_ctz_p(Blks, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_nzc_insts_ctz_p(
            xa_air_blk_insts(xa_air_v_blk_at(Blks, I)),
            0,
            xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(Blks, I)))
        )) of
            true -> true;
            false -> xa_be_x64_nzc_has_ctz_p(Blks, al_wrap((I + 1)), N)
        end
    end.

%% True when one of instructions i..n-1 is an `l.ctz`.
% local
xa_be_x64_nzc_insts_ctz_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case (al_str(xa_air_inst_op(xa_air_v_inst_at(Insts, I))) =:= "l.ctz") of
            true -> true;
            false -> xa_be_x64_nzc_insts_ctz_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% Map of the `l.ctz` destinations whose i64 operand is nonzero on every path: the ctz sits in the sole successor
%% reached when a dominating `v != k` branch holds, and its operand is v (k = 0) or a value zero only at v = k.
%% Returns nil for functions without l.ctz. The x86-64 backend then emits a bare tzcnt (op 189).
xa_be_x64_nz_ctz_map(AirFn) ->
    Blks = xa_air_fn_blocks(AirFn),
    N = xa_air_v_nblks(Blks),
    case ((N =:= 0) orelse (not al_truthy(xa_be_x64_nzc_has_ctz_p(Blks, 0, N)))) of
        true -> nil;
        false ->
            Refs = xa_be_x64_nzc_refs(xa_be_x64_nzc_all_forms(Blks, 0, N, nil), #{}),
            Defs = xa_be_x64_nzc_defs(Blks, 0, N, #{}),
            xa_be_x64_nzc_blks(
                Blks,
                0,
                N,
                Defs,
                Refs,
                xa_air_fn_valtbl(AirFn),
                xa_air_blk_name(xa_air_v_blk_at(Blks, 0)),
                #{}
            )
    end.

%% True when ctx (slot 14, xa-be-x64-nz-ctz-map) proves the source of the `l.ctz` with destination d0 nonzero.
xa_be_x64_nz_ctz_p(Ctx, D0) ->
    M = case (al_len(Ctx) > 14) of
        true -> al_at(Ctx, 14);
        false -> nil
    end,
    ((not (M =:= nil orelse M =:= [])) andalso maps:is_key(xa_air_v_dst_name(D0), M)).

%% MIR ALU opcode (23 add, 24 sub, 25 or, 26 and, 27 xor) of an i64 combine whose one operand is var w (the left
%% one for sub), or 0.
% local
xa_be_x64_rmw_op(Ins, W) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    A = al_nth(0, Args),
    B = al_nth(1, Args),
    AW = ((xa_air_v_op_tag(A) =:= var) andalso (xa_air_v_op_arg1(A) =:= W)),
    BW = ((xa_air_v_op_tag(B) =:= var) andalso (xa_air_v_op_arg1(B) =:= W)),
    Code = case (Op =:= "l.add") of
        true -> 23;
        false -> case (Op =:= "l.sub") of
            true -> 24;
            false -> case (Op =:= "l.or") of
                true -> 25;
                false -> case (Op =:= "l.and") of
                    true -> 26;
                    false -> case (Op =:= "l.xor") of
                        true -> 27;
                        false -> 0
                    end
                end
            end
        end
    end,
    case ((Code =:= 0) orelse (al_truthy(AW) andalso al_truthy(BW))) of
        true -> 0;
        false -> case (Code =:= 24) of
            true -> case al_truthy(AW) of
                true -> 24;
                false -> 0
            end;
            false -> case (al_truthy(AW) orelse al_truthy(BW)) of
                true -> Code;
                false -> 0
            end
        end
    end.

%% True for the AIR-L ops that may sit between the fused load and its combine: register-only and unable to trap,
%% store or call, so delaying the load past them changes nothing.
% local
xa_be_x64_rmw_pure_p(Ins) ->
    xa_air_rt_in_list_p(
        al_str(xa_air_inst_op(Ins)),
        [
            "l.add",
            "l.sub",
            "l.mul",
            "l.and",
            "l.or",
            "l.xor",
            "l.shl",
            "l.shr",
            "l.sar",
            "l.not",
            "l.neg",
            "l.ctz",
            "l.clz",
            "l.popcnt",
            "l.eq",
            "l.ne",
            "l.lt",
            "l.le",
            "l.gt",
            "l.ge",
            "l.ult",
            "l.ule",
            "l.ugt",
            "l.uge",
            "l.zext",
            "l.sext",
            "l.trunc"
        ]
    ).

%% Index of the combine using w within the next `fuel` instructions after i (all pure until then), or -1.
% local
xa_be_x64_rmw_find_op(Insts, K, N, W, Fuel) ->
    case ((K >= N) orelse (Fuel =< 0)) of
        true -> -1;
        false -> case (xa_be_x64_rmw_op(xa_air_v_inst_at(Insts, K), W) > 0) of
            true -> K;
            false -> case al_truthy(xa_be_x64_rmw_pure_p(xa_air_v_inst_at(Insts, K))) of
                true -> xa_be_x64_rmw_find_op(Insts, al_wrap((K + 1)), N, W, al_wrap((Fuel - 1)));
                false -> -1
            end
        end
    end.

%% GPR of var operand o under the function's allocation, or -1 when it is not a register-resident var.
% local
xa_be_x64_rmw_gpr(O, Ctx) ->
    case (xa_air_v_op_tag(O) =:= var) of
        true -> xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(O), al_at(Ctx, 2), al_at(Ctx, 3), al_at(Ctx, 4)));
        false -> -1
    end.

%% True when `ins` is a plain i64 `l.load`/`l.store` whose first two non-type operands are vars named p and o.
% local
xa_be_x64_rmw_mem_p(Ins, Opname, P, O) ->
    Args = xa_air_inst_args(Ins),
    ((al_str(xa_air_inst_op(Ins)) =:= Opname) andalso
        (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type') andalso
        (al_str(xa_air_v_op_arg1(al_car(Args))) =:= "i64") andalso
        (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
        (xa_air_v_op_tag(al_nth(2, Args)) =:= var) andalso
        ((P =:= nil orelse P =:= []) orelse
            ((xa_air_v_op_arg1(al_nth(1, Args)) =:= P) andalso (xa_air_v_op_arg1(al_nth(2, Args)) =:= O)))).

%% Records one fusible triple starting at load index i of a block in m: the load and combine are skipped and the
%% store becomes `(op [b+i], x)`. Requires single-use i64 results, the combine directly before the store, the same
%% register-resident base/offset vars on both memory ops, and only pure ops between load and combine.
% local
xa_be_x64_rmw_at(Insts, I, N, Ctx, M) ->
    Ld = xa_air_v_inst_at(Insts, I),
    Ds = xa_air_inst_dsts(Ld),
    case (not ((is_list(Ds) andalso Ds =/= []) andalso
        al_null(al_cdr(Ds)) andalso
        (al_str(xa_air_v_param_type(al_car(Ds))) =:= "i64") andalso
        al_truthy(xa_be_x64_rmw_mem_p(Ld, "l.load", nil, nil)))) of
        true -> M;
        false ->
            W = xa_air_v_dst_name(al_car(Ds)),
            Args = xa_air_inst_args(Ld),
            P = xa_air_v_op_arg1(al_nth(1, Args)),
            O = xa_air_v_op_arg1(al_nth(2, Args)),
            K = case (xa_be_x64_use_cnt(al_at(Ctx, 8), W) =:= 1) of
                true -> xa_be_x64_rmw_find_op(Insts, al_wrap((I + 1)), N, W, 8);
                false -> -1
            end,
            A = case (K >= 0) of
                true -> xa_air_v_inst_at(Insts, K);
                false -> nil
            end,
            Ads = case (A =:= nil orelse A =:= []) of
                true -> nil;
                false -> xa_air_inst_dsts(A)
            end,
            Nw = case ((is_list(Ads) andalso Ads =/= []) andalso
                al_null(al_cdr(Ads)) andalso
                (al_str(xa_air_v_param_type(al_car(Ads))) =:= "i64")) of
                true -> xa_air_v_dst_name(al_car(Ads));
                false -> nil
            end,
            S = case ((not (Nw =:= nil orelse Nw =:= [])) andalso (al_wrap((K + 1)) < N)) of
                true -> xa_air_v_inst_at(Insts, al_wrap((K + 1)));
                false -> nil
            end,
            Sv = case (S =:= nil orelse S =:= []) of
                true -> nil;
                false -> al_nth(3, xa_air_inst_args(S))
            end,
            Bg = xa_be_x64_rmw_gpr(al_nth(1, Args), Ctx),
            Ig = xa_be_x64_rmw_gpr(al_nth(2, Args), Ctx),
            case (not ((not (S =:= nil orelse S =:= [])) andalso
                al_truthy(xa_be_x64_rmw_mem_p(S, "l.store", P, O)) andalso
                (xa_air_v_op_tag(Sv) =:= var) andalso
                (xa_air_v_op_arg1(Sv) =:= Nw) andalso
                (xa_be_x64_use_cnt(al_at(Ctx, 8), Nw) =:= 1) andalso
                (al_truthy(xa_be_x64_sib_regs_ok_p(Bg, Ig)) orelse al_truthy(xa_be_x64_sib_regs_ok_p(Ig, Bg))))) of
                true -> M;
                false ->
                    Aargs = xa_air_inst_args(A),
                    X = case ((xa_air_v_op_tag(al_car(Aargs)) =:= var) andalso (xa_air_v_op_arg1(al_car(Aargs)) =:= W)) of
                        true -> al_nth(1, Aargs);
                        false -> al_car(Aargs)
                    end,
                    Swap = (not al_truthy(xa_be_x64_sib_regs_ok_p(Bg, Ig))),
                    case (not ((xa_air_v_op_tag(X) =:= var) orelse
                        ((xa_air_v_op_tag(X) =:= 'imm-i') andalso al_truthy(xa_be_x64_i32_fits(xa_air_v_op_arg1(X)))))) of
                        true -> M;
                        false ->
                            al_put(al_put(al_put(M, ("s:" ++ W), true), ("s:" ++ Nw), true), ("r:" ++ Nw), [
    case al_truthy(Swap) of
        true -> Ig;
        false -> Bg
    end,
    case al_truthy(Swap) of
        true -> Bg;
        false -> Ig
    end,
    X,
    xa_be_x64_rmw_op(A, W)
])
                    end
            end
    end.

%% Scans instructions i..n-1 of one block for fusible read-modify-write triples.
% local
xa_be_x64_rmw_insts(Insts, I, N, Ctx, M) ->
    case (I >= N) of
        true -> M;
        false -> xa_be_x64_rmw_insts(Insts, al_wrap((I + 1)), N, Ctx, xa_be_x64_rmw_at(Insts, I, N, Ctx, M))
    end.

%% Scans blocks i..n-1.
% local
xa_be_x64_rmw_blks(Blks, I, N, Ctx, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blks, I)),
            xa_be_x64_rmw_blks(
                Blks,
                al_wrap((I + 1)),
                N,
                Ctx,
                xa_be_x64_rmw_insts(Insts, 0, xa_air_v_ninsts(Insts), Ctx, M)
            )
    end.

%% Map of the fused read-modify-write triples of a function (keys "s:<load or combine dst>" are skipped,
%% "r:<combine dst>" gives the store's `(base-gpr idx-gpr x-operand alu-op)`), or nil when there is none.
xa_be_x64_rmw_map(AirFn, Ctx) ->
    Blks = xa_air_fn_blocks(AirFn),
    M = xa_be_x64_rmw_blks(Blks, 0, xa_air_v_nblks(Blks), Ctx, #{}),
    case (al_len(M) =:= 0) of
        true -> nil;
        false -> M
    end.

%% True for the ALU opcodes a read-modify-write (190) may name.
xa_be_x64_rmw_alu_p(Op) ->
    (is_number(Op) andalso (not is_float(Op)) andalso (Op >= 23) andalso (Op =< 27)).

%% The fusion entry of AIR instruction ins (ctx slot 15): 'skip for a fused load or combine, the store's entry for a
%% fused store, else nil.
xa_be_x64_rmw_entry(Ctx, Ins) ->
    M = case (al_len(Ctx) > 15) of
        true -> al_at(Ctx, 15);
        false -> nil
    end,
    case (M =:= nil orelse M =:= []) of
        true -> nil;
        false ->
            Ds = xa_air_inst_dsts(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                maps:is_key(("s:" ++ xa_air_v_dst_name(al_car(Ds))), M)) of
                true -> skip;
                false -> case ((Ds =:= nil orelse Ds =:= []) andalso
                    (al_str(xa_air_inst_op(Ins)) =:= "l.store") andalso
                    al_pairp(al_cdr(al_cdr(al_cdr(xa_air_inst_args(Ins))))) andalso
                    (xa_air_v_op_tag(al_nth(3, xa_air_inst_args(Ins))) =:= var)) of
                    true -> maps:get(("r:" ++ xa_air_v_op_arg1(al_nth(3, xa_air_inst_args(Ins)))), M, nil);
                    false -> nil
                end
            end
    end.

%% True when one of instructions i..j-1 (below n) belongs to a fused read-modify-write triple, so no lookahead
%% fusion may consume it (its load or combine is skipped and its store reads the operands' registers).
xa_be_x64_rmw_near_p(Ctx, Insts, I, J, N) ->
    case ((I >= J) orelse (I >= N) orelse (not (al_len(Ctx) > 15)) orelse al_null(al_at(Ctx, 15))) of
        true -> nil;
        false -> case (not al_null(xa_be_x64_rmw_entry(Ctx, xa_air_v_inst_at(Insts, I)))) of
            true -> true;
            false -> xa_be_x64_rmw_near_p(Ctx, Insts, al_wrap((I + 1)), J, N)
        end
    end.

%% Emits a fused store `(190 b i x 0 op)`, loading an immediate or spilled combine operand into r11 first.
xa_be_x64_emit_rmw(E, Ctx, St) ->
    X = al_nth(2, E),
    Xg = xa_be_x64_rmw_gpr(X, Ctx),
    case (Xg >= 0) of
        true -> xa_be_x64_emit([190, al_nth(0, E), al_nth(1, E), Xg, 0, al_nth(3, E)], St);
        false ->
            _Th1 = St,
            _Th2 = xa_be_x64_load_op_gpr(X, 11, al_at(Ctx, 2), al_at(Ctx, 3), al_at(Ctx, 4), nil, al_at(Ctx, 1), _Th1),
            xa_be_x64_emit([190, al_nth(0, E), al_nth(1, E), 11, 0, al_nth(3, E)], _Th2)
    end.

%% Map each block id to the ids of its distinct CFG predecessors (terminator and `h.catch.enter` successors).
% !unique: Acc: !map, -> !map
% -spec xa_be_x64_pred_sets(any(), any(), any(), any(), map()) -> map().
xa_be_x64_pred_sets(Blks, B, Nb, Bmap, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            xa_be_x64_pred_sets(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Bmap,
                xa_be_x64_pred_add(B, xa_air_opt_blk_succs(xa_air_v_blk_at(Blks, B), Bmap), Acc)
            )
    end.

%% Record block `b` as a predecessor of every successor id in `ss`.
% !unique: Acc: !map, -> !map
% -spec xa_be_x64_pred_add(any(), any(), map()) -> map().
xa_be_x64_pred_add(B, Ss, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Acc;
        false ->
            xa_be_x64_pred_add(
                B,
                al_cdr(Ss),
                al_put(Acc, al_car(Ss), al_cons(B, maps:get(al_car(Ss), Acc, nil)))
            )
    end.

%% Layout align map with fallthrough-only blocks marked `'ft`; skipped when no non-entry block is a loop header.
xa_be_x64_ft_align_m(Ord, Blks, Bmap, AlignM) ->
    Nb = xa_air_v_nblks(Blks),
    case ((Nb =< 1) orelse (not al_truthy(xa_be_x64_blks_has_lh_p(Blks, 1, Nb)))) of
        true -> AlignM;
        false -> xa_be_x64_ft_align_loop(Ord, nil, xa_be_x64_pred_sets(Blks, 0, Nb, Bmap, #{}), AlignM)
    end.

%% Walk the layout order `ord` (previous block id `prev`) marking fallthrough-only blocks with no align record.
xa_be_x64_ft_align_loop(Ord, Prev, Pc, AlignM) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> AlignM;
        false ->
            Bid = al_car(Ord),
            Ps = case maps:is_key(Bid, Pc) of
                true -> maps:get(Bid, Pc, nil);
                false -> nil
            end,
            Ft = ((not (Prev =:= nil orelse Prev =:= [])) andalso
                (is_list(Ps) andalso Ps =/= []) andalso
                al_null(al_cdr(Ps)) andalso
                (al_car(Ps) =:= Prev) andalso
                ((AlignM =:= nil orelse AlignM =:= []) orelse (not maps:is_key(Bid, AlignM)))),
            xa_be_x64_ft_align_loop(
                al_cdr(Ord),
                Bid,
                Pc,
                case al_truthy(Ft) of
                    true ->
                        al_put(case (AlignM =:= nil orelse AlignM =:= []) of
                    true -> #{};
                    false -> AlignM
                end, Bid, ft);
                    false -> AlignM
                end
            )
    end.

%% Emit prologue, entry parameter setup, and lowered hot+cold blocks into one x86-64 IR instruction list with optional
%% `sv-m` and `td`, finishing with stack-guard sinking onto the function's frame pushes.
xa_be_x64_emit_fn_body_sv_td(AirLFn, RaRes, LocMap, Vmap, Fr, FnLblMap, DataMap, FnLbl, EntryAliases, NoguardP, BlkLblMap, Bmap, UseCntM, BjoinM, EmitOrd, Target, CloSelfVids, Cmod1, SvM, Td) ->
    Blks = xa_air_fn_blocks(AirLFn),
    FscanFl = case (al_len(Fr) > 26) of
        true -> al_at(Fr, 26);
        false -> nil
    end,
    HasSw = case (FscanFl =:= nil orelse FscanFl =:= []) of
        true -> al_car(xa_be_x64_fn_has_jtbl_or_fp_p(Blks, 0, xa_air_v_nblks(Blks), nil, nil));
        false -> (not ((FscanFl band 8) =:= 0))
    end,
    HasFpGet = case (FscanFl =:= nil orelse FscanFl =:= []) of
        true -> al_cdr(xa_be_x64_fn_has_jtbl_or_fp_p(Blks, 0, xa_air_v_nblks(Blks), nil, nil));
        false -> (not ((FscanFl band 4) =:= 0))
    end,
    JblRes = case al_truthy(HasSw) of
        true ->
            xa_be_x64_alloc_jtbl_blk_lbls(
                AirLFn,
                EmitOrd,
                Bmap,
                BjoinM,
                al_vec([
                    FnLblMap,
                    DataMap,
                    LocMap,
                    Vmap,
                    Fr,
                    RaRes,
                    BlkLblMap,
                    Bmap,
                    UseCntM,
                    BjoinM,
                    nil,
                    nil,
                    nil,
                    Td
                ]),
                Cmod1
            );
        false -> al_cons(nil, Cmod1)
    end,
    JtblBlkM = al_car(JblRes),
    Cmod2 = al_cdr(JblRes),
    Layout = xa_air_opt_loop_layout(EmitOrd, Blks, Bmap, nil, nil),
    Ctx0 = al_vec([
        FnLblMap,
        DataMap,
        LocMap,
        Vmap,
        Fr,
        RaRes,
        BlkLblMap,
        Bmap,
        UseCntM,
        BjoinM,
        xa_be_x64_ft_align_m(al_car(Layout), Blks, Bmap, al_cdr(Layout)),
        xa_be_leaf_ut_al_map(xa_air_ra_res_save_plan(RaRes), #{}),
        JtblBlkM,
        Td,
        xa_be_x64_nz_ctz_map(AirLFn),
        nil
    ]),
    Ctx = vec_set(Ctx0, 15, xa_be_x64_rmw_map(AirLFn, Ctx0)),
    St0 = [nil, nil, xa_dws_x64_reset(Cmod2)],
    St1 = xa_be_x64_emit_prologue_opts(FnLbl, EntryAliases, NoguardP, Fr, St0),
    St2 = xa_be_x64_emit_entry_params_dm(AirLFn, RaRes, LocMap, Vmap, Fr, Target, CloSelfVids, DataMap, St1),
    St3 = xa_be_x64_lower_blks_loop(al_car(Layout), AirLFn, Ctx, St2),
    DbgM = xa_dws_x64_map(St3),
    ColdIr = lists:reverse(al_nth(1, St3)),
    IrRaw = xa_rev_prepend(al_nth(0, St3), ColdIr),
    ColdFirst = case (ColdIr =:= nil orelse ColdIr =:= []) of
        true -> nil;
        false -> al_car(ColdIr)
    end,
    ColdSet0 = xa_be_x64_cold_lbl_set(al_car(Layout), Blks, BjoinM, BlkLblMap, nil),
    GcdColdM = case ((is_list(ColdFirst) andalso ColdFirst =/= []) andalso (al_car(ColdFirst) =:= 0)) of
        true ->
            al_put(case (ColdSet0 =:= nil orelse ColdSet0 =:= []) of
    true -> #{};
    false -> ColdSet0
end, al_nth(1, ColdFirst), true);
        false -> ColdSet0
    end,
    CallArM = case ((case (FscanFl =:= nil orelse FscanFl =:= []) of
        true -> 17;
        false -> FscanFl
    end band 17) =:= 0) of
        true -> nil;
        false -> xa_be_x64_collect_fn_arities(Blks, 0, xa_air_v_nblks(Blks), FnLblMap, #{})
    end,
    IsrP = xa_air_v_has_attr_p(xa_air_fn_attrs(AirLFn), "isr"),
    LeafCabiP = (not al_null(xa_be_leaf_ctx_of(DataMap))),
    MvRetP = (xa_be_x64_ret_gpr_count(xa_air_fn_rets(AirLFn), 0) >= 2),
    IrPeep = case al_truthy(IsrP) of
        true -> IrRaw;
        false ->
            xa_be_x64_peephole_sv_ex(
                IrRaw,
                Fr,
                HasSw,
                HasFpGet,
                Cmod1,
                al_nth(2, St3),
                ColdFirst,
                CallArM,
                SvM,
                MvRetP
            )
    end,
    IrRcs = case (al_truthy(IsrP) orelse al_truthy(LeafCabiP)) of
        true -> IrPeep;
        false -> xa_be_x64_remap_callee_saved_ex(IrPeep, Fr, CloSelfVids, HasFpGet, CallArM, MvRetP)
    end,
    IrGcd = case al_truthy(IsrP) of
        true -> xa_be_x64_trim_frame(IrRcs, Fr);
        false -> xa_be_x64_gcd(xa_be_x64_trim_frame(IrRcs, Fr), Fr, Cmod1, al_nth(2, St3), GcdColdM)
    end,
    CcwRes = case (al_truthy(IsrP) orelse al_truthy(LeafCabiP)) of
        true -> al_cons(IrGcd, al_nth(2, St3));
        false ->
            xa_be_x64_cold_call_wrap(
                IrGcd,
                AirLFn,
                Fr,
                GcdColdM,
                CloSelfVids,
                HasSw,
                HasFpGet,
                CallArM,
                al_nth(2, St3)
            )
    end,
    SwRes = case (al_truthy(IsrP) orelse al_truthy(LeafCabiP)) of
        true -> CcwRes;
        false -> xa_be_x64_shrink_wrap_ex(al_car(CcwRes), AirLFn, Fr, FnLbl, NoguardP, SvM, UseCntM, al_cdr(CcwRes))
    end,
    FxRes = xa_be_x64_fix_ext_jcc(al_car(SwRes), Fr, al_cdr(SwRes), (not (IrRcs =:= IrPeep))),
    IrDead0 = xa_be_x64_drop_dead_blks(al_car(FxRes), nil),
    IrDead = case (al_truthy(IsrP) orelse al_truthy(LeafCabiP)) of
        true -> IrDead0;
        false -> xa_be_x64_guard_sink(IrDead0, al_cdr(FxRes))
    end,
    IrClean0 = case (al_truthy(IsrP) orelse al_truthy(LeafCabiP)) of
        true -> IrDead;
        false ->
            xa_be_x64_compact_raw_frame_ex(
                IrDead,
                AirLFn,
                Fr,
                NoguardP,
                HasFpGet,
                ((not al_truthy(xa_tgt_win64_abi_p(Target))) andalso
                    (not al_truthy(xa_cmod_sandbox_p(al_cdr(FxRes)))))
            )
    end,
    IrClean = case (al_truthy(IsrP) orelse
        al_truthy(xa_cmod_sandbox_p(al_cdr(FxRes))) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(AirLFn), "ffi-export")) orelse
        (is_list(FnLbl) andalso (al_len(FnLbl) >= 3) andalso al_truthy(string_eq_at(FnLbl, 0, "rt_")))) of
        true -> IrClean0;
        false ->
            NoEh = (not al_truthy(xa_air_ra_blocks_have_handler_p(Blks, 0, xa_air_v_nblks(Blks)))),
            O2Reloc = case (al_truthy(NoEh) andalso al_truthy(xa_cmod_o2_p(Cmod1)) andalso (not al_truthy(LeafCabiP))) of
                true -> o2;
                false -> NoEh
            end,
            Rets = xa_air_fn_rets(AirLFn),
            Sr0 = case (not al_truthy(MvRetP)) of
                true ->
                    case (xa_list_len(Rets) =< 1) of
                        true ->
                            xa_air_v_has_attr_p(xa_air_fn_attrs(AirLFn), "sv-nomv");
                        false -> nil
                    end;
                false -> nil
            end,
            Sr = case (al_truthy(Sr0) andalso
                ((Rets =:= nil orelse Rets =:= []) orelse
                    ((not (al_str(al_car(Rets)) =:= "i128")) andalso (not (al_str(al_car(Rets)) =:= "u128"))))) of
                true -> sr1;
                false -> Sr0
            end,
            xa_be_x64_pp_r2_pass_ex4(
                IrClean0,
                Sr,
                case (not al_truthy(HasSw)) of true -> NoEh; false -> nil end,
                O2Reloc
            )
    end,
    xa_dws_x64_finish_fn(
        xa_be_x64_guard_sink(IrClean, al_cdr(FxRes)),
        DbgM,
        FnLbl,
        AirLFn,
        LocMap,
        Vmap,
        Fr,
        (not (IrRcs =:= IrPeep)),
        ((not al_truthy(xa_be_x64_fr_counted_p(Fr))) andalso
            (not al_truthy(xa_be_x64_fr_frameless_p(Fr))) andalso
            (not (IrClean0 =:= IrDead))),
        al_cdr(FxRes)
    ).

%% Split a counted frame's IR at the end of its prologue: entry labels, optional stack guard, push rbp,
%% mov rbp, rsp, push-i N-TOT, the saved-root pushes ROOTS, exactly N-TOT - |ROOTS| nil pushes, then an optional
%% sub rsp. Returns (reversed-prefix-with-push-i-of-|ROOTS| raw-sub rest), or nil for any other shape.
xa_be_x64_gcd_split(Xs, NTot, Roots, K, Phase, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            case Phase of
                0 -> case (al_car(Ins) =:= 0) of
                    true -> xa_be_x64_gcd_split(al_cdr(Xs), NTot, Roots, K, 0, al_cons(Ins, Acc));
                    false -> case (Ins =:= [70, 11, 504]) of
                        true -> xa_be_x64_gcd_split(al_cdr(Xs), NTot, Roots, K, 0, al_cons(Ins, Acc));
                        false -> case (Ins =:= [22, 4, 11]) of
                            true -> xa_be_x64_gcd_split(al_cdr(Xs), NTot, Roots, K, 0, al_cons(Ins, Acc));
                            false -> case (Ins =:= [5, "be", "rt_sb_stack_err"]) of
                                true -> xa_be_x64_gcd_split(al_cdr(Xs), NTot, Roots, K, 0, al_cons(Ins, Acc));
                                false -> case (Ins =:= [18, 5]) of
                                    true -> xa_be_x64_gcd_split(al_cdr(Xs), NTot, Roots, K, 1, al_cons(Ins, Acc));
                                    false -> nil
                                end
                            end
                        end
                    end
                end;
                1 -> case (Ins =:= [1, 5, 4]) of
                    true -> xa_be_x64_gcd_split(al_cdr(Xs), NTot, Roots, K, 2, al_cons(Ins, Acc));
                    false -> nil
                end;
                2 -> case (Ins =:= [20, NTot]) of
                    true -> xa_be_x64_gcd_split(al_cdr(Xs), NTot, Roots, K, 3, al_cons([20, K], Acc));
                    false -> nil
                end;
                3 -> case (not (Roots =:= nil orelse Roots =:= [])) of
                    true -> case (Ins =:= [18, xa_be_x64_gpr_id(al_car(Roots))]) of
                        true -> xa_be_x64_gcd_split(al_cdr(Xs), NTot, al_cdr(Roots), K, 3, al_cons(Ins, Acc));
                        false -> nil
                    end;
                    false -> xa_be_x64_gcd_skip_nils(Xs, al_wrap((NTot - K)), Acc)
                end;
                _ -> nil
            end
    end.

%% Drop exactly n nil pushes (push-i 7) and an optional following sub rsp (see xa-be-x64-gcd-split).
xa_be_x64_gcd_skip_nils(Xs, N, Acc) ->
    case (N > 0) of
        true -> case ((not (Xs =:= nil orelse Xs =:= [])) andalso (al_car(Xs) =:= [20, 7])) of
            true -> xa_be_x64_gcd_skip_nils(al_cdr(Xs), al_wrap((N - 1)), Acc);
            false -> nil
        end;
        false -> case ((not (Xs =:= nil orelse Xs =:= [])) andalso
            (al_car(al_car(Xs)) =:= 12) andalso
            (al_nth(1, al_car(Xs)) =:= 4) andalso
            is_number(al_nth(2, al_car(Xs)))) of
            true -> [Acc, al_nth(2, al_car(Xs)), al_cdr(Xs)];
            false -> [Acc, 0, Xs]
        end
    end.

%% True when `lbl` is a machine-checked fatal runtime trap emitted by `xa-be-x64-emit-trap-call*` or fuel tick
%% that never returns to the instruction after `call` (so the trailing `pause` is an unreachable exit for `xa-gcd-run`).
xa_be_x64_gcd_noreturn_lbl_p(Lbl) ->
    (is_list(Lbl) andalso
        (not (Lbl =:= "rt_err_i64_msg")) andalso
        (((al_len(Lbl) > 7) andalso (al_sub(Lbl, 0, 7) =:= "rt_err_")) orelse
            (Lbl =:= "rt_prim_oob") orelse
            (Lbl =:= "rt_prim_oob_val") orelse
            (Lbl =:= "rt_div_zero") orelse
            (Lbl =:= "rt_sb_cap_err") orelse
            (Lbl =:= "rt_sb_stack_err") orelse
            (Lbl =:= "rt_sandbox_fuel_err") orelse
            (Lbl =:= "rt_gc_oom") orelse
            (Lbl =:= "rt_fatal_str") orelse
            (Lbl =:= "rt_b_error"))).

%% Produce a 1-to-1 same-index shadow instruction list for `xa-gcd-run` where any `(75)` (`pause`) immediately after
%% a fatal trap call becomes `(46 0)` (an unreachable exit event in `xa-gcd-fwd`), preventing GC-slot liveness from
%% bleeding backward from unrelated cold blocks through `pause` to function entry.
xa_be_x64_gcd_mark_traps(Xs, PrevTrapP, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (al_truthy(PrevTrapP) andalso (Op =:= 75)) of
                true -> xa_be_x64_gcd_mark_traps(al_cdr(Xs), nil, al_cons([46, 0], Acc));
                false ->
                    xa_be_x64_gcd_mark_traps(
                        al_cdr(Xs),
                        case (Op =:= 9) of true -> xa_be_x64_gcd_noreturn_lbl_p(al_nth(1, Ins)); false -> nil end,
                        al_cons(Ins, Acc)
                    )
            end
    end.

%% True when any planned dynamic GC count store falls inside hot code (`idx < cold-idx`).
xa_be_x64_gcd_has_hot_plan_p(Plan, ColdIdx) ->
    case (Plan =:= nil orelse Plan =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Plan)) < ColdIdx) of
            true -> true;
            false -> xa_be_x64_gcd_has_hot_plan_p(al_cdr(Plan), ColdIdx)
        end
    end.

%% Split the hot prefix `0 .. cold-idx - 1` into basic blocks `(vec bid max-plan succs ft-p has-ind)`
%% and `lbl -> bid` map, recording the largest planned GC count store inside each hot block.
xa_be_x64_gcd_hot_blks(Xs, I, ColdIdx, Plan, Bid, CurMp, CurSucc, CurInd, HasIns, LblM, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (I >= ColdIdx)) of
        true -> Acc1 = case al_truthy(HasIns) of
            true -> al_cons(al_vec([Bid, CurMp, CurSucc, nil, CurInd]), Acc);
            false -> Acc
        end,
        al_cons(xa_air_list_to_vec(lists:reverse(Acc1)), LblM);
        false -> Ins = al_car(Xs),
        Op = al_car(Ins),
        PHit = ((is_list(Plan) andalso Plan =/= []) andalso (al_car(al_car(Plan)) =:= I)),
        Mp1 = case al_truthy(PHit) of
            true -> xa_be_x64_max2(CurMp, al_nth(2, al_car(Plan)));
            false -> CurMp
        end,
        Plan1 = case al_truthy(PHit) of
            true -> al_cdr(Plan);
            false -> Plan
        end,
        case (Op =:= 0) of
            true -> case (not al_truthy(HasIns)) of
                true ->
                    xa_be_x64_gcd_hot_blks(
                        al_cdr(Xs),
                        al_wrap((I + 1)),
                        ColdIdx,
                        Plan1,
                        Bid,
                        Mp1,
                        CurSucc,
                        CurInd,
                        nil,
                        al_put(LblM, al_nth(1, Ins), Bid),
                        Acc
                    );
                false ->
                    Nbid = al_wrap((Bid + 1)),
                    xa_be_x64_gcd_hot_blks(
                        al_cdr(Xs),
                        al_wrap((I + 1)),
                        ColdIdx,
                        Plan1,
                        Nbid,
                        0,
                        nil,
                        nil,
                        nil,
                        al_put(LblM, al_nth(1, Ins), Nbid),
                        al_cons(al_vec([Bid, CurMp, CurSucc, true, CurInd]), Acc)
                    )
            end;
            false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                true -> xa_be_x64_gcd_hot_blks(
                    al_cdr(Xs),
                    al_wrap((I + 1)),
                    ColdIdx,
                    Plan1,
                    Bid,
                    Mp1,
                    al_cons(al_nth(2, Ins), CurSucc),
                    CurInd,
                    true,
                    LblM,
                    Acc
                );
                false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                    true -> xa_be_x64_gcd_hot_blks(
                        al_cdr(Xs),
                        al_wrap((I + 1)),
                        ColdIdx,
                        Plan1,
                        al_wrap((Bid + 1)),
                        0,
                        nil,
                        nil,
                        nil,
                        LblM,
                        al_cons(al_vec([Bid, Mp1, al_cons(al_nth(1, Ins), CurSucc), nil, CurInd]), Acc)
                    );
                    false -> case ((Op =:= 21) orelse (Op =:= 46)) of
                        true -> xa_be_x64_gcd_hot_blks(
                            al_cdr(Xs),
                            al_wrap((I + 1)),
                            ColdIdx,
                            Plan1,
                            al_wrap((Bid + 1)),
                            0,
                            nil,
                            nil,
                            nil,
                            LblM,
                            al_cons(al_vec([Bid, Mp1, CurSucc, nil, CurInd]), Acc)
                        );
                        false -> case (Op =:= 60) of
                            true -> xa_be_x64_gcd_hot_blks(
                                al_cdr(Xs),
                                al_wrap((I + 1)),
                                ColdIdx,
                                Plan1,
                                al_wrap((Bid + 1)),
                                0,
                                nil,
                                nil,
                                nil,
                                LblM,
                                al_cons(al_vec([Bid, Mp1, CurSucc, nil, true]), Acc)
                            );
                            false -> xa_be_x64_gcd_hot_blks(
                                al_cdr(Xs),
                                al_wrap((I + 1)),
                                ColdIdx,
                                Plan1,
                                Bid,
                                Mp1,
                                CurSucc,
                                CurInd,
                                true,
                                LblM,
                                Acc
                            )
                        end
                    end
                end
            end
        end
    end.

%% Return true if any label in `succs` resolves in `lbl-m` to a hot block id `<= bid` (a hot back-edge).
xa_be_x64_gcd_has_back_p(Succs, Bid, LblM) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Tbid = maps:get(al_car(Succs), LblM, nil),
            ((not (Tbid =:= nil orelse Tbid =:= [])) andalso (Tbid =< Bid))
        end) of
            true -> true;
            false -> xa_be_x64_gcd_has_back_p(al_cdr(Succs), Bid, LblM)
        end
    end.

%% Seed `in-loop` with every hot block containing a direct hot back-edge (`tbid <= bid`).
xa_be_x64_gcd_seed_back(Blks, I, Nb, LblM, M) ->
    case (I >= Nb) of
        true -> M;
        false ->
            B = al_at(Blks, I),
            xa_be_x64_gcd_seed_back(
                Blks,
                al_wrap((I + 1)),
                Nb,
                LblM,
                case al_truthy(xa_be_x64_gcd_has_back_p(al_at(B, 2), I, LblM)) of
                    true -> al_put(M, I, true);
                    false -> M
                end
            )
    end.

%% Return true if any label in `succs` targets a block marked in `in-loop`.
xa_be_x64_gcd_succ_in_loop_p(Succs, LblM, InLoop) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Tbid = maps:get(al_car(Succs), LblM, nil),
            ((not (Tbid =:= nil orelse Tbid =:= [])) andalso maps:is_key(Tbid, InLoop))
        end) of
            true -> true;
            false -> xa_be_x64_gcd_succ_in_loop_p(al_cdr(Succs), LblM, InLoop)
        end
    end.

%% One backward sweep marking every hot block that can reach a hot back-edge (excluding indirect jump-table
%% dispatch targets whose arms exit without looping).
xa_be_x64_gcd_loop_sweep(Blks, I, Nb, LblM, InLoop, Chg) ->
    case (I < 0) of
        true -> al_cons(InLoop, Chg);
        false -> case maps:is_key(I, InLoop) of
            true -> xa_be_x64_gcd_loop_sweep(Blks, al_wrap((I - 1)), Nb, LblM, InLoop, Chg);
            false -> B = al_at(Blks, I),
            Reach = case case al_truthy(al_at(B, 3)) of
                true ->
                    ((al_wrap((I + 1)) < Nb) andalso maps:is_key(al_wrap((I + 1)), InLoop));
                false -> nil
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_be_x64_gcd_succ_in_loop_p(al_at(B, 2), LblM, InLoop)
            end,
            case al_truthy(Reach) of
                true -> xa_be_x64_gcd_loop_sweep(Blks, al_wrap((I - 1)), Nb, LblM, al_put(InLoop, I, true), true);
                false -> xa_be_x64_gcd_loop_sweep(Blks, al_wrap((I - 1)), Nb, LblM, InLoop, Chg)
            end
        end
    end.

%% Iterate backward hot-loop reachability to a fixed point (capped at 24 sweeps; returns nil on non-convergence).
xa_be_x64_gcd_loop_fix(Blks, Nb, LblM, InLoop, Iter) ->
    case (Iter >= 24) of
        true -> nil;
        false ->
            R = xa_be_x64_gcd_loop_sweep(Blks, al_wrap((Nb - 1)), Nb, LblM, InLoop, nil),
            case al_truthy(al_cdr(R)) of
                true -> xa_be_x64_gcd_loop_fix(Blks, Nb, LblM, al_car(R), al_wrap((Iter + 1)));
                false -> al_car(R)
            end
    end.

%% Raise floor `fl` to cover every planned GC count store that sits in a block reaching a hot loop back-edge.
xa_be_x64_gcd_max_loop_plan(Blks, I, Nb, InLoop, Fl) ->
    case (I >= Nb) of
        true -> Fl;
        false ->
            B = al_at(Blks, I),
            Mp = al_at(B, 1),
            xa_be_x64_gcd_max_loop_plan(
                Blks,
                al_wrap((I + 1)),
                Nb,
                InLoop,
                case ((Mp > Fl) andalso maps:is_key(I, InLoop)) of
                    true -> Mp;
                    false -> Fl
                end
            )
    end.

%% Compute a loop-safe prologue GC count floor so hot loops never execute per-iteration `[rbp-8]` count stores.
xa_be_x64_gcd_safe_floor(BodyGcd, ColdIdx, Plan, Fl, NTot) ->
    case (not al_truthy(xa_be_x64_gcd_has_hot_plan_p(Plan, ColdIdx))) of
        true -> Fl;
        false ->
            Hb = xa_be_x64_gcd_hot_blks(BodyGcd, 0, ColdIdx, Plan, 0, 0, nil, nil, nil, #{}, nil),
            Blks = al_car(Hb),
            LblM = al_cdr(Hb),
            Nb = al_len(Blks),
            Seed = xa_be_x64_gcd_seed_back(Blks, 0, Nb, LblM, #{}),
            case (al_len(Seed) =:= 0) of
                true -> Fl;
                false ->
                    InLoop = xa_be_x64_gcd_loop_fix(Blks, Nb, LblM, Seed, 0),
                    case (InLoop =:= nil orelse InLoop =:= []) of
                        true -> NTot;
                        false -> xa_be_x64_gcd_max_loop_plan(Blks, 0, Nb, InLoop, Fl)
                    end
            end
    end.

%% Filter a dynamic GC count plan for a raised prologue floor `fl2`, dropping entries already covered by `fl2`
%% and clearing fill bits for slots `< fl2` already nil-filled in the prologue.
xa_be_x64_gcd_filter_plan(Plan, Fl2, ClearM, Acc) ->
    case (Plan =:= nil orelse Plan =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Plan),
            Cnt = al_nth(2, P),
            case (Cnt =< Fl2) of
                true -> xa_be_x64_gcd_filter_plan(al_cdr(Plan), Fl2, ClearM, Acc);
                false ->
                    xa_be_x64_gcd_filter_plan(
                        al_cdr(Plan),
                        Fl2,
                        ClearM,
                        al_cons([al_nth(0, P), (al_nth(1, P) band ClearM), Cnt], Acc)
                    )
            end
    end.

%% Running GC slot counts for a counted -O2 frame (see xa-gcd-run): the prologue pushes the saved-root count instead
%% of n-tot and reserves the remaining GC slots without nil-filling them; count stores and nil fills precede the
%% safepoints that need them. Returns IR unchanged when the prologue has another shape or the pass declines.
xa_be_x64_gcd(Ir, Fr, CmodIn, CmodOut, ColdFirst) ->
    case ((not al_truthy(xa_be_x64_fr_counted_p(Fr))) orelse
        al_truthy(xa_be_x64_fr_frameless_p(Fr)) orelse
        (not al_truthy(xa_cmod_o2_p(CmodOut)))) of
        true -> Ir;
        false ->
            NTot = xa_be_x64_fr_n_tot(Fr),
            Roots = xa_be_x64_fr_saved_roots(Fr),
            K = xa_list_len(Roots),
            Sp = case (K < NTot) of
                true -> xa_be_x64_gcd_split(Ir, NTot, Roots, K, 0, nil);
                false -> nil
            end,
            BodyGcd = case (Sp =:= nil orelse Sp =:= []) of
                true -> nil;
                false -> xa_be_x64_gcd_mark_traps(al_nth(2, Sp), nil, nil)
            end,
            ColdIdx = case (Sp =:= nil orelse Sp =:= []) of
                true -> 1073741824;
                false -> xa_be_x64_gcd_cold_idx(al_nth(2, Sp), ColdFirst, 0)
            end,
            Dyn = case (Sp =:= nil orelse Sp =:= []) of
                true -> nil;
                false -> xa_gcd_run_ex([BodyGcd], NTot, K, xa_cmod_xcmdata(CmodOut), xa_cmod_xcmdata(CmodIn), #{}, ColdIdx)
            end,
            case (Dyn =:= nil orelse Dyn =:= []) of
                true -> Ir;
                false ->
                    Fl0 = al_nth(2, Dyn),
                    Plan0 = al_nth(1, Dyn),
                    Ekill = al_nth(3, Dyn),
                    Fl = xa_be_x64_gcd_safe_floor(BodyGcd, ColdIdx, Plan0, Fl0, NTot),
                    Init0 = al_car(Dyn),
                    Initm = case (Fl =:= Fl0) of
                        true -> Init0;
                        false -> (((xa_gcd_lowmask(Fl) band (Ekill bxor -1)) bor Init0) band (xa_gcd_lowmask(K) bxor -1))
                    end,
                    Fullm = (xa_gcd_lowmask(NTot) band (xa_gcd_lowmask(K) bxor -1)),
                    case ((Fl >= NTot) andalso (Initm =:= Fullm)) of
                        true -> Ir;
                        false ->
                            Plan = case (Fl >= NTot) of
                                true -> nil;
                                false -> case (Fl =:= Fl0) of
                                    true -> Plan0;
                                    false -> xa_be_x64_gcd_filter_plan(Plan0, Fl, (xa_gcd_lowmask(Fl) bxor -1), nil)
                                end
                            end,
                            Sub = al_wrap((al_wrap((8 * al_wrap((NTot - K)))) + al_nth(1, Sp))),
                            Pre = xa_be_x64_gcd_set_count(al_nth(0, Sp), K, Fl, nil),
                            Acc = case (Sub > 0) of
                                true -> al_cons([12, 4, Sub], Pre);
                                false -> Pre
                            end,
                            lists:reverse(xa_gcd_rewrite(al_nth(2, Sp), nil, 0, Plan, xa_gcd_emit_fills(Initm, 0, Acc)))
                    end
            end
    end.

%% Index in XS of the first label instruction matching COLD-SPEC (a single `(0 lbl)` instruction or a map of cold
%% label names -> t) that starts the out-of-line cold code, or a huge index when absent.
xa_be_x64_gcd_cold_idx(Xs, ColdSpec, I) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (ColdSpec =:= nil orelse ColdSpec =:= [])) of
        true -> 1073741824;
        false -> case (is_list(ColdSpec) andalso ColdSpec =/= []) of
            true -> case (not (al_car(ColdSpec) =:= 0)) of
                true -> 1073741824;
                false -> case ((al_car(al_car(Xs)) =:= 0) andalso (al_car(Xs) =:= ColdSpec)) of
                    true -> I;
                    false -> xa_be_x64_gcd_cold_idx(al_cdr(Xs), ColdSpec, al_wrap((I + 1)))
                end
            end;
            false -> case (al_len(ColdSpec) =:= 0) of
                true -> 1073741824;
                false -> case ((al_car(al_car(Xs)) =:= 0) andalso maps:is_key(al_nth(1, al_car(Xs)), ColdSpec)) of
                    true -> I;
                    false -> xa_be_x64_gcd_cold_idx(al_cdr(Xs), ColdSpec, al_wrap((I + 1)))
                end
            end
        end
    end.

%% Replace the prologue header push-i of the split prefix (a reversed list holding exactly one (20 k)) by the count
%% xa-gcd-run chose (k in running mode, the largest needed count in static mode).
xa_be_x64_gcd_set_count(Xs, K, C, Acc) ->
    case (K =:= C) of
        true -> Xs;
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> lists:reverse(Acc);
            false -> case (al_car(Xs) =:= [20, K]) of
                true -> xa_rev_prepend(Acc, al_cons([20, C], al_cdr(Xs)));
                false -> xa_be_x64_gcd_set_count(al_cdr(Xs), K, C, al_cons(al_car(Xs), Acc))
            end
        end
    end.

% local
% -spec xa_be_x64_pp_hbm_pro(any(), integer(), any(), any(), any(), any(), integer()) -> any().
xa_be_x64_pp_hbm_pro(Xs, St, RefM, Pfx, Sm, Cm, PwM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (St =:= 0) of
                true -> case (Op =:= 18) of
                    true -> case ((al_nth(1, Ins) =:= 5) andalso al_pairp(al_cdr(Xs)) andalso (al_car(al_cdr(Xs)) =:= [1, 5, 4])) of
                        true -> xa_be_x64_pp_hbm_pro(al_cdr(al_cdr(Xs)), 1, RefM, [[1, 5, 4] | al_cons(Ins, Pfx)], Sm, Cm, PwM);
                        false -> nil
                    end;
                    false -> case ((Op =:= 0) orelse
                        (Op =:= 51) orelse
                        (Op =:= 191) orelse
                        (Op =:= 267) orelse
                        (Op =:= 70) orelse
                        (Op =:= 22) orelse
                        (((Op =:= 5) orelse (Op =:= 6)) andalso
                            (not al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(2, Ins)))))) of
                        true -> xa_be_x64_pp_hbm_pro(al_cdr(Xs), 0, RefM, al_cons(Ins, Pfx), Sm, Cm, PwM);
                        false -> nil
                    end
                end;
                false -> case (St =:= 1) of
                    true -> case (((Op =:= 20) andalso
                            al_truthy(begin
                                V = al_nth(1, Ins),
                                ((V =:= 0) orelse (is_number(V) andalso (V >= 1515870800) andalso (V =< 1515870815)))
                            end)) orelse
                        ((Op =:= 12) andalso (al_nth(1, Ins) =:= 4))) of
                        true -> xa_be_x64_pp_hbm_pro(al_cdr(Xs), 1, RefM, al_cons(Ins, Pfx), Sm, Cm, PwM);
                        false -> case ((Op =:= 3) andalso
                            (al_nth(1, Ins) =:= 5) andalso
                            (al_nth(2, Ins) < 0) andalso
                            ((al_nth(3, Ins) =:= 3) orelse
                                (al_nth(3, Ins) =:= 12) orelse
                                (al_nth(3, Ins) =:= 13) orelse
                                (al_nth(3, Ins) =:= 14) orelse
                                (al_nth(3, Ins) =:= 15))) of
                            true -> xa_be_x64_pp_hbm_pro(
                                al_cdr(Xs),
                                2,
                                RefM,
                                al_cons(Ins, Pfx),
                                al_put(Sm, al_nth(3, Ins), al_nth(2, Ins)),
                                Cm,
                                PwM
                            );
                            false -> nil
                        end
                    end;
                    false -> case (St =:= 2) of
                        true -> case ((Op =:= 3) andalso
                            (al_nth(1, Ins) =:= 5) andalso
                            (al_nth(2, Ins) < 0) andalso
                            ((al_nth(3, Ins) =:= 3) orelse
                                (al_nth(3, Ins) =:= 12) orelse
                                (al_nth(3, Ins) =:= 13) orelse
                                (al_nth(3, Ins) =:= 14) orelse
                                (al_nth(3, Ins) =:= 15))) of
                            true -> xa_be_x64_pp_hbm_pro(
                                al_cdr(Xs),
                                2,
                                RefM,
                                al_cons(Ins, Pfx),
                                al_put(Sm, al_nth(3, Ins), al_nth(2, Ins)),
                                Cm,
                                PwM
                            );
                            false -> case ((Op =:= 51) orelse
                                (Op =:= 191) orelse
                                (Op =:= 267) orelse
                                ((Op =:= 0) andalso (not maps:is_key(al_nth(1, Ins), RefM)))) of
                                true -> xa_be_x64_pp_hbm_pro(al_cdr(Xs), 2, RefM, al_cons(Ins, Pfx), Sm, Cm, PwM);
                                false -> case ((Op =:= 1) andalso
                                    (not maps:is_key(al_nth(1, Ins), Sm)) andalso
                                    (not maps:is_key(al_nth(1, Ins), Cm)) andalso
                                    (not (al_nth(1, Ins) =:= 4)) andalso
                                    (not (al_nth(1, Ins) =:= 5))) of
                                    true -> xa_be_x64_pp_hbm_pro(
                                        al_cdr(Xs),
                                        2,
                                        RefM,
                                        al_cons(Ins, Pfx),
                                        Sm,
                                        Cm,
                                        (PwM bor al_wrap((1 bsl (al_nth(1, Ins) band 63))))
                                    );
                                    false -> case ((Op =:= 4) andalso
                                        al_truthy(begin
                                            R = al_nth(1, Ins),
                                            ((maps:is_key(R, Sm) orelse
                                                    (R =:= 0) orelse
                                                    (R =:= 1) orelse
                                                    (R =:= 2) orelse
                                                    (R =:= 8) orelse
                                                    (R =:= 9) orelse
                                                    (R =:= 10)) andalso
                                                (not maps:is_key(R, Cm)) andalso
                                                ((PwM band al_wrap((1 bsl (R band 63)))) =:= 0))
                                        end) andalso
                                        is_number(al_nth(2, Ins)) andalso
                                        (not (al_nth(2, Ins) =:= 0)) andalso
                                        al_truthy(xa_be_x64_i32_fits(al_nth(2, Ins)))) of
                                        true -> xa_be_x64_pp_hbm_pro(
                                            al_cdr(Xs),
                                            3,
                                            RefM,
                                            al_cons(Ins, Pfx),
                                            Sm,
                                            al_put(Cm, al_nth(1, Ins), al_nth(2, Ins)),
                                            PwM
                                        );
                                        false -> [Pfx, Sm, Xs, Cm, PwM]
                                    end
                                end
                            end
                        end;
                        false -> [Pfx, Sm, Xs, Cm, PwM]
                    end
                end
            end
    end.

%% Verified zero-arg `() -> ()` `(attrs noguard noreturn)` Alien runtime trap stubs in `src/xa_air_rt_core.aln` &
%% `src/xa_air_rt_w1_data.aln` (every one is `(tailcall "rt_fatal_str" (data "..."))` and never reads `%rax`!).
% local
% -spec xa_be_x64_pp_hbm_trap_sym_p(any()) -> boolean().
xa_be_x64_pp_hbm_trap_sym_p(Sym) ->
    (is_list(Sym) andalso
        ((Sym =:= "rt_err_i32_rng") orelse
            (Sym =:= "rt_err_u8_rng") orelse
            (Sym =:= "rt_prim_oob") orelse
            (Sym =:= "rt_div_zero") orelse
            (Sym =:= "rt_err_type") orelse
            (Sym =:= "rt_err_pair") orelse
            (Sym =:= "rt_err_not_num") orelse
            (Sym =:= "rt_err_arity") orelse
            (Sym =:= "rt_err_i64raw_ovf") orelse
            (Sym =:= "rt_sb_cap_err") orelse
            (Sym =:= "rt_sb_stack_err") orelse
            (Sym =:= "rt_sandbox_fuel_err") orelse
            (Sym =:= "rt_gc_oom") orelse
            (Sym =:= "rt_err_catch_depth"))).

%% True ONLY when `ins` is a verified zero-arg noreturn runtime trap call followed immediately by `op 75` (pause)
%% + label/end, OR by `(9 trap-sym) (75)` + label/end (`(unreachable)` after `rt_err_i32_rng`), ensuring a returning
%% user call can NEVER be exempted from `%rax` blocking!
% local
% -spec xa_be_x64_pp_hbm_trap_tail_p(any(), any()) -> boolean().
xa_be_x64_pp_hbm_trap_tail_p(Ins, R1) ->
    case al_truthy(xa_be_x64_pp_hbm_trap_sym_p(al_nth(1, Ins))) of
        true ->
            case (is_list(R1) andalso R1 =/= []) of
                true ->
                    case ((al_car(al_car(R1)) =:= 75) andalso
                        (al_null(al_cdr(R1)) orelse (al_car(al_car(al_cdr(R1))) =:= 0))) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (al_car(al_car(R1)) =:= 9) of
                                true ->
                                    case al_truthy(xa_be_x64_pp_hbm_trap_sym_p(al_nth(1, al_car(R1)))) of
                                        true ->
                                            (al_pairp(al_cdr(R1)) andalso
                                                (al_car(al_car(al_cdr(R1))) =:= 75) andalso
                                                (al_null(al_cdr(al_cdr(R1))) orelse (al_car(al_nth(2, R1)) =:= 0)));
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Advance past a verified canonical terminal epilogue ending in `(1 4 5) (19 5) (21)`.
% local
xa_be_x64_pp_hbm_skip_epi(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= [21]) of
            true -> al_cdr(Xs);
            false -> xa_be_x64_pp_hbm_skip_epi(al_cdr(Xs))
        end
    end.

%% Verify `xs` starting at a callee-saved restore `(2 r 5 sm[r])` is a genuine canonical terminal epilogue ending in `(21)`.
% local
% -spec xa_be_x64_pp_hbm_epi_p(any(), any(), integer()) -> boolean().
xa_be_x64_pp_hbm_epi_p(Xs, Sm, K) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (K > 8)) of
        true -> nil;
        false -> case ((al_car(Xs) =:= [1, 4, 5]) andalso
            al_pairp(al_cdr(Xs)) andalso
            (al_car(al_cdr(Xs)) =:= [19, 5]) andalso
            al_pairp(al_cdr(al_cdr(Xs))) andalso
            (al_nth(2, Xs) =:= [21])) of
            true -> true;
            false -> case al_truthy(begin
                Ins = al_car(Xs),
                ((al_car(Ins) =:= 2) andalso
                    (al_nth(2, Ins) =:= 5) andalso
                    maps:is_key(al_nth(1, Ins), Sm) andalso
                    (al_nth(3, Ins) =:= maps:get(al_nth(1, Ins), Sm, nil)))
            end) of
                true -> xa_be_x64_pp_hbm_epi_p(al_cdr(Xs), Sm, al_wrap((K + 1)));
                false -> nil
            end
        end
    end.

%% Exact intra-block backward liveness at the start of `xs` using precomputed exact CFG `live-in-m` (stops at first
%% label `(0 L)` or block terminator `5/6/7/8/21`, reading exact `live-in-m` at branch targets!). Returns live-in mask or -1.
% local
% -spec xa_be_x64_pp_hbm_blk_rev(any(), any(), any(), integer()) -> any().
xa_be_x64_pp_hbm_blk_rev(Xs, LblToBid, Acc, K) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (K =< 0)) of
        true -> nil;
        false -> Ins = al_car(Xs),
        Op = al_car(Ins),
        case ((Op =:= 0) andalso maps:is_key(al_nth(1, Ins), LblToBid)) of
            true -> al_cons(al_nth(1, Ins), Acc);
            false -> case (Op =:= 0) of
                true -> xa_be_x64_pp_hbm_blk_rev(al_cdr(Xs), LblToBid, Acc, al_wrap((K - 1)));
                false -> case ((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 21)) of
                    true -> [nil | al_cons(Ins, Acc)];
                    false -> xa_be_x64_pp_hbm_blk_rev(al_cdr(Xs), LblToBid, al_cons(Ins, Acc), al_wrap((K - 1)))
                end
            end
        end
    end.

% local
% -spec xa_be_x64_pp_hbm_step_rev(any(), integer(), any(), any(), integer()) -> integer().
xa_be_x64_pp_hbm_step_rev(Rev, Live, LblToBid, LiveInM, RetMask) ->
    case ((Rev =:= nil orelse Rev =:= []) orelse (Live < 0)) of
        true -> Live;
        false ->
            xa_be_x64_pp_hbm_step_rev(
                al_cdr(Rev),
                xa_be_x64_lv_step(al_car(Rev), Live, LblToBid, LiveInM, nil, RetMask),
                LblToBid,
                LiveInM,
                RetMask
            )
    end.

%% Exact live-in bitmask at the head of `xs` (returns -1 on bailout).
% local
% -spec xa_be_x64_pp_hbm_live_at(any(), any(), any(), integer()) -> integer().
xa_be_x64_pp_hbm_live_at(Xs, LblToBid, LiveInM, RetMask) ->
    Br = xa_be_x64_pp_hbm_blk_rev(Xs, LblToBid, nil, 256),
    case (Br =:= nil orelse Br =:= []) of
        true -> -1;
        false ->
            Nlbl = al_car(Br),
            Rev = al_cdr(Br),
            Seed = case (Nlbl =:= nil orelse Nlbl =:= []) of
                true -> 0;
                false -> xa_be_x64_lv_tgt_in(Nlbl, LblToBid, LiveInM)
            end,
            case (Seed < 0) of
                true -> -1;
                false -> xa_be_x64_pp_hbm_step_rev(Rev, Seed, LblToBid, LiveInM, RetMask)
            end
    end.

% local
% -spec xa_be_x64_pp_hbm_reg_dead_p(integer(), any(), any(), any(), integer()) -> boolean().
xa_be_x64_pp_hbm_reg_dead_p(R, Xs, LblToBid, LiveInM, RetMask) ->
    Lv = xa_be_x64_pp_hbm_live_at(Xs, LblToBid, LiveInM, RetMask),
    ((Lv >= 0) andalso ((Lv band al_wrap((1 bsl (R band 63)))) =:= 0)).

% local
% -spec xa_be_x64_pp_hbm_cread_p(any(), any(), integer(), any(), any(), integer()) -> integer().
xa_be_x64_pp_hbm_cread_p(Ins, R1, R, LblToBid, LiveInM, RetMask) ->
    Op = al_car(Ins),
    case ((Op =:= 1) andalso (al_nth(2, Ins) =:= R) andalso (not (al_nth(1, Ins) =:= R))) of
        true -> 0;
        false -> case ((Op =:= 145) andalso
            (al_nth(1, Ins) =:= 32) andalso
            (al_nth(3, Ins) =:= R) andalso
            (not (al_nth(2, Ins) =:= R))) of
            true -> 0;
            false -> case ((Op =:= 136) andalso
                (al_nth(3, Ins) =:= R) andalso
                (not (al_nth(1, Ins) =:= R)) andalso
                (not (al_nth(1, Ins) =:= 11)) andalso
                al_truthy(xa_be_x64_pp_hbm_reg_dead_p(11, R1, LblToBid, LiveInM, RetMask))) of
                true -> 1;
                false -> case ((Op =:= 43) andalso
                    (al_nth(3, Ins) =:= R) andalso
                    (not (al_nth(1, Ins) =:= R)) andalso
                    (not (al_nth(2, Ins) =:= R)) andalso
                    (not (al_nth(1, Ins) =:= 11)) andalso
                    (not (al_nth(2, Ins) =:= 11)) andalso
                    al_truthy(xa_be_x64_pp_hbm_reg_dead_p(11, R1, LblToBid, LiveInM, RetMask))) of
                    true -> 1;
                    false -> -1
                end
            end
        end
    end.

%% Check EVERY `cm` register touched by `gm` (never stopping at the first!) so multi-`cm` instructions update `bcm` & `rc` completely.
% local
% -spec xa_be_x64_pp_hbm_chk_cm(any(), any(), any(), integer(), any(), any(), any(), integer(), integer(), integer()) -> any().
xa_be_x64_pp_hbm_chk_cm(Rs, Ins, R1, Gm, Cm, LblToBid, LiveInM, RetMask, Bcm, Rc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> al_cons(Bcm, Rc);
        false ->
            R = al_car(Rs),
            case ((not maps:is_key(R, Cm)) orelse ((Gm band al_wrap((1 bsl (R band 63)))) =:= 0)) of
                true -> xa_be_x64_pp_hbm_chk_cm(al_cdr(Rs), Ins, R1, Gm, Cm, LblToBid, LiveInM, RetMask, Bcm, Rc);
                false ->
                    Ccost = xa_be_x64_pp_hbm_cread_p(Ins, R1, R, LblToBid, LiveInM, RetMask),
                    xa_be_x64_pp_hbm_chk_cm(
                        al_cdr(Rs),
                        Ins,
                        R1,
                        Gm,
                        Cm,
                        LblToBid,
                        LiveInM,
                        RetMask,
                        case (Ccost < 0) of
                            true -> (Bcm bor al_wrap((1 bsl (R band 63))));
                            false -> Bcm
                        end,
                        case (Ccost > 0) of
                            true -> al_wrap((Rc + Ccost));
                            false -> Rc
                        end
                    )
            end
    end.

% local
% -spec xa_be_x64_pp_hbm_scan(any(), any(), any(), any(), any(), integer(), integer(), integer(), integer(), any()) -> any().
xa_be_x64_pp_hbm_scan(Xs, Sm, Cm, LblToBid, LiveInM, RetMask, Um, Bcm, Rc, Km) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [Um, Km, Bcm, Rc];
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Op =:= 59) orelse (Op =:= 60) orelse (Op =:= 53) orelse (Op =:= 180)) of
                true -> nil;
                false -> case ((Op =:= 1) andalso
                    (al_nth(1, Ins) =:= 0) andalso
                    (not (al_nth(2, Ins) =:= 0)) andalso
                    al_truthy(xa_be_x64_pp_hbm_epi_p(R1, Sm, 0))) of
                    true -> Smask = al_wrap((1 bsl (al_nth(2, Ins) band 63))),
                    xa_be_x64_pp_hbm_scan(
                        xa_be_x64_pp_hbm_skip_epi(R1),
                        Sm,
                        Cm,
                        LblToBid,
                        LiveInM,
                        RetMask,
                        (Um bor Smask),
                        (Bcm bor Smask),
                        Rc,
                        Km
                    );
                    false -> case ((Op =:= 8) orelse
                        ((Op =:= 7) andalso (not al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins))))) orelse
                        (((Op =:= 5) orelse (Op =:= 6)) andalso
                            (not al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(2, Ins)))) andalso
                            (not al_truthy(xa_be_x64_pp_hbm_trap_sym_p(al_nth(2, Ins))))) orelse
                        (((Op =:= 71) orelse (Op =:= 150)) andalso
                            is_number(al_nth(1, Ins)) andalso
                            ((al_nth(1, Ins) =:= 208) orelse (al_nth(1, Ins) =:= 70016) orelse (al_nth(1, Ins) =:= 70024))) orelse
                        ((Op =:= 9) andalso (not al_truthy(xa_be_x64_pp_hbm_trap_tail_p(Ins, R1))))) of
                        true -> Rm = (1991 bor case (Op =:= 71) of
    true -> al_wrap((1 bsl (al_nth(2, Ins) band 63)));
    false -> 0
end),
                        xa_be_x64_pp_hbm_scan(R1, Sm, Cm, LblToBid, LiveInM, RetMask, (Um bor Rm), (Bcm bor Rm), Rc, Km);
                        false -> case (Op =:= 21) of
                            true -> xa_be_x64_pp_hbm_scan(R1, Sm, Cm, LblToBid, LiveInM, RetMask, (Um bor 1), (Bcm bor 1), Rc, Km);
                            false -> case ((Op =:= 0) orelse
                                (Op =:= 5) orelse
                                (Op =:= 6) orelse
                                (Op =:= 7) orelse
                                (Op =:= 9) orelse
                                (Op =:= 51) orelse
                                (Op =:= 75) orelse
                                (Op =:= 191) orelse
                                (Op =:= 267) orelse
                                ((Op =:= 19) andalso (al_nth(1, Ins) =:= 5))) of
                                true -> xa_be_x64_pp_hbm_scan(R1, Sm, Cm, LblToBid, LiveInM, RetMask, Um, Bcm, Rc, Km);
                                false -> case ((Op =:= 2) andalso
                                    (al_nth(2, Ins) =:= 5) andalso
                                    maps:is_key(al_nth(1, Ins), Sm) andalso
                                    (al_nth(3, Ins) =:= maps:get(al_nth(1, Ins), Sm, nil)) andalso
                                    al_truthy(xa_be_x64_pp_hbm_epi_p(Xs, Sm, 0))) of
                                    true -> xa_be_x64_pp_hbm_scan(R1, Sm, Cm, LblToBid, LiveInM, RetMask, Um, Bcm, Rc, Km);
                                    false -> Gm = xa_be_x64_ccw_ins_gpr_mask(Ins),
                                    case (Gm < 0) of
                                        true -> nil;
                                        false ->
                                            Um1 = (Um bor Gm),
                                            Cr = xa_be_x64_pp_hbm_chk_cm(
                                                [3, 14, 15, 12, 13, 0, 1, 2, 8, 9, 10],
                                                Ins,
                                                R1,
                                                Gm,
                                                Cm,
                                                LblToBid,
                                                LiveInM,
                                                RetMask,
                                                Bcm,
                                                Rc
                                            ),
                                            Km1 = case ((Op =:= 4) andalso
                                                is_number(al_nth(2, Ins)) andalso
                                                (not al_truthy(xa_be_x64_i32_fits(al_nth(2, Ins)))) andalso
                                                (is_list(R1) andalso R1 =/= []) andalso
                                                (al_car(al_car(R1)) =:= 263) andalso
                                                (al_nth(1, al_car(R1)) =:= al_nth(1, Ins)) andalso
                                                (not (al_nth(2, al_car(R1)) =:= al_nth(1, Ins))) andalso
                                                al_truthy(xa_be_x64_pp_hbm_reg_dead_p(al_nth(1, Ins), al_cdr(R1), LblToBid, LiveInM, RetMask))) of
                                                true ->
                                                    K = al_nth(2, Ins),
                                                    al_put(Km, K, al_wrap((case maps:is_key(K, Km) of
    true -> maps:get(K, Km, nil);
    false -> 0
end + 1)));
                                                false -> Km
                                            end,
                                            xa_be_x64_pp_hbm_scan(R1, Sm, Cm, LblToBid, LiveInM, RetMask, Um1, al_car(Cr), al_cdr(Cr), Km1)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

% local
% -spec xa_be_x64_pp_hbm_best_k(any(), any(), any(), integer()) -> any().
xa_be_x64_pp_hbm_best_k(Ks, Km, BestK, BestC) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true ->
            case (BestC >= 3) of
                true -> al_cons(BestK, BestC);
                false -> nil
            end;
        false ->
            K = al_car(Ks),
            C = maps:get(K, Km, nil),
            case (C > BestC) of
                true -> xa_be_x64_pp_hbm_best_k(al_cdr(Ks), Km, K, C);
                false -> xa_be_x64_pp_hbm_best_k(al_cdr(Ks), Km, BestK, BestC)
            end
    end.

% local
% -spec xa_be_x64_pp_hbm_pick_reg(any(), any(), integer()) -> integer().
xa_be_x64_pp_hbm_pick_reg(Cands, Sm, Um) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> -1;
        false -> case (maps:is_key(al_car(Cands), Sm) andalso
            ((Um band al_wrap((1 bsl (al_car(Cands) band 63)))) =:= 0)) of
            true -> al_car(Cands);
            false -> xa_be_x64_pp_hbm_pick_reg(al_cdr(Cands), Sm, Um)
        end
    end.

% local
% -spec xa_be_x64_pp_hbm_rw(any(), integer(), any(), any(), any(), any(), integer(), any()) -> any().
xa_be_x64_pp_hbm_rw(Xs, Kreg, Kv, Cval, LblToBid, LiveInM, RetMask, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((not (Cval =:= nil orelse Cval =:= [])) andalso
                (Op =:= 1) andalso
                (al_nth(2, Ins) =:= Kreg) andalso
                (not (al_nth(1, Ins) =:= Kreg))) of
                true -> xa_be_x64_pp_hbm_rw(
                    R1,
                    Kreg,
                    Kv,
                    Cval,
                    LblToBid,
                    LiveInM,
                    RetMask,
                    al_cons([4, al_nth(1, Ins), Cval], Acc)
                );
                false -> case ((not (Cval =:= nil orelse Cval =:= [])) andalso
                    (Op =:= 145) andalso
                    (al_nth(1, Ins) =:= 32) andalso
                    (al_nth(3, Ins) =:= Kreg) andalso
                    (not (al_nth(2, Ins) =:= Kreg))) of
                    true -> xa_be_x64_pp_hbm_rw(
                        R1,
                        Kreg,
                        Kv,
                        Cval,
                        LblToBid,
                        LiveInM,
                        RetMask,
                        al_cons([4, al_nth(2, Ins), Cval], Acc)
                    );
                    false -> case ((not (Cval =:= nil orelse Cval =:= [])) andalso (Op =:= 136) andalso (al_nth(3, Ins) =:= Kreg)) of
                        true -> xa_be_x64_pp_hbm_rw(
                            R1,
                            Kreg,
                            Kv,
                            Cval,
                            LblToBid,
                            LiveInM,
                            RetMask,
                            [[136, al_nth(1, Ins), al_nth(2, Ins), 11] | al_cons([4, 11, Cval], Acc)]
                        );
                        false -> case ((not (Cval =:= nil orelse Cval =:= [])) andalso (Op =:= 43) andalso (al_nth(3, Ins) =:= Kreg)) of
                            true -> St43 = case (xa_list_len(Ins) =:= 5) of
                                true -> [43, al_nth(1, Ins), al_nth(2, Ins), 11, al_nth(4, Ins)];
                                false -> [43, al_nth(1, Ins), al_nth(2, Ins), 11]
                            end,
                            xa_be_x64_pp_hbm_rw(
                                R1,
                                Kreg,
                                Kv,
                                Cval,
                                LblToBid,
                                LiveInM,
                                RetMask,
                                [St43 | al_cons([4, 11, Cval], Acc)]
                            );
                            false -> case ((Op =:= 4) andalso
                                (al_nth(2, Ins) =:= Kv) andalso
                                (is_list(R1) andalso R1 =/= []) andalso
                                (al_car(al_car(R1)) =:= 263) andalso
                                (al_nth(1, al_car(R1)) =:= al_nth(1, Ins)) andalso
                                (not (al_nth(2, al_car(R1)) =:= al_nth(1, Ins))) andalso
                                al_truthy(xa_be_x64_pp_hbm_reg_dead_p(al_nth(1, Ins), al_cdr(R1), LblToBid, LiveInM, RetMask))) of
                                true -> xa_be_x64_pp_hbm_rw(
                                    al_cdr(R1),
                                    Kreg,
                                    Kv,
                                    Cval,
                                    LblToBid,
                                    LiveInM,
                                    RetMask,
                                    al_cons([263, Kreg, al_nth(2, al_car(R1))], Acc)
                                );
                                false -> xa_be_x64_pp_hbm_rw(R1, Kreg, Kv, Cval, LblToBid, LiveInM, RetMask, al_cons(Ins, Acc))
                            end
                        end
                    end
                end
            end
    end.

% local
% -spec xa_be_x64_pp_hbm_replace_init(any(), integer(), any(), any()) -> any().
xa_be_x64_pp_hbm_replace_init(Pfx, Kreg, Kv, Cval) ->
    case ((not (Cval =:= nil orelse Cval =:= [])) andalso
        (is_list(Pfx) andalso Pfx =/= []) andalso
        (al_car(Pfx) =:= [4, Kreg, Cval])) of
        true -> al_cons([4, Kreg, Kv], al_cdr(Pfx));
        false -> al_cons([4, Kreg, Kv], Pfx)
    end.

% local
% -spec xa_be_x64_pp_hbm_has_bt_p(any()) -> boolean().
xa_be_x64_pp_hbm_has_bt_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Xs)) =:= 263) of
            true -> true;
            false -> xa_be_x64_pp_hbm_has_bt_p(al_cdr(Xs))
        end
    end.

%% Strict `mir-nhr`-aligned non-returning fatal trap allowlist (exact subset of `xav-amir-nhr-fatal-trap-p` and
%% `xa-be-x64-noreturn-rt-p`; excludes `rt_b_error`, `rt_err_user`, `rt_fatal_str`, and returning `rt_err_i64_msg`).
% local
% -spec xa_be_x64_crf_nhr_fatal_trap_p(string()) -> boolean().
xa_be_x64_crf_nhr_fatal_trap_p(Tgt) ->
    ((Tgt =:= "rt_prim_oob") orelse
        (Tgt =:= "rt_prim_oob_val") orelse
        (Tgt =:= "rt_div_zero") orelse
        (Tgt =:= "rt_gc_oom") orelse
        (Tgt =:= "rt_sb_stack_err") orelse
        (Tgt =:= "rt_sandbox_fuel_err") orelse
        (Tgt =:= "rt_err_pair") orelse
        (Tgt =:= "rt_err_pair_val") orelse
        (Tgt =:= "rt_err_not_num") orelse
        (Tgt =:= "rt_err_not_num_val") orelse
        (Tgt =:= "rt_err_not_str") orelse
        (Tgt =:= "rt_err_not_str_val") orelse
        (Tgt =:= "rt_err_not_vec") orelse
        (Tgt =:= "rt_err_arity") orelse
        (Tgt =:= "rt_err_notfn") orelse
        (Tgt =:= "rt_err_type") orelse
        (Tgt =:= "rt_err_type_val") orelse
        (Tgt =:= "rt_err_i64raw_ovf") orelse
        (Tgt =:= "rt_err_not_map") orelse
        (Tgt =:= "rt_err_not_slice") orelse
        (Tgt =:= "rt_err_i32_rng") orelse
        (Tgt =:= "rt_err_u8_rng") orelse
        (Tgt =:= "rt_err_depth") orelse
        (Tgt =:= "rt_err_str_big") orelse
        (Tgt =:= "rt_err_str_big_val") orelse
        (Tgt =:= "rt_err_i64_val") orelse
        (Tgt =:= "rt_err_expects") orelse
        (Tgt =:= "rt_err_arity_clo") orelse
        (Tgt =:= "rt_err_len_type") orelse
        (Tgt =:= "rt_err_vsz") orelse
        (Tgt =:= "rt_err_not_f64") orelse
        (Tgt =:= "rt_err_not_i64v") orelse
        (Tgt =:= "rt_err_not_f64v") orelse
        (Tgt =:= "rt_err_not_f32v") orelse
        (Tgt =:= "rt_err_not_i32v") orelse
        (Tgt =:= "rt_err_not_u8v") orelse
        (Tgt =:= "rt_err_f32add_len") orelse
        (Tgt =:= "rt_err_i32add_len") orelse
        (Tgt =:= "rt_err_nul") orelse
        (Tgt =:= "rt_err_io") orelse
        (Tgt =:= "rt_err_f64_int") orelse
        (Tgt =:= "rt_err_arena_depth") orelse
        (Tgt =:= "rt_err_catch_depth")).

%% True when `ir` satisfies `mir-nhr` self-recursive non-allocating rules: zero TC alloc/catch writes, zero `r12`/`r13`,
%% and every `(9 tgt)` call strictly targets `fn-lbl` or an audited `mir-nhr` fatal trap.
% local
% -spec xa_be_x64_crf_self_nogc_scan(any(), string()) -> boolean().
xa_be_x64_crf_self_nogc_scan(Xs, FnLbl) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 53) orelse
                (Op =:= 54) orelse
                (Op =:= 55) orelse
                (Op =:= 243) orelse
                (Op =:= 244) orelse
                (Op =:= 59) orelse
                (Op =:= 60) orelse
                (Op =:= 177) orelse
                (Op =:= 178)) of
                true -> nil;
                false -> case (((Op =:= 71) orelse (Op =:= 150)) andalso
                    is_number(al_nth(1, Ins)) andalso
                    ((al_nth(1, Ins) =:= 208) orelse (al_nth(1, Ins) =:= 70016) orelse (al_nth(1, Ins) =:= 70024))) of
                    true -> nil;
                    false -> case (Op =:= 9) of
                        true -> Tgt = al_nth(1, Ins),
                        case (is_list(Tgt) andalso ((Tgt =:= FnLbl) orelse al_truthy(xa_be_x64_crf_nhr_fatal_trap_p(Tgt)))) of
                            true -> xa_be_x64_crf_self_nogc_scan(al_cdr(Xs), FnLbl);
                            false -> nil
                        end;
                        false -> xa_be_x64_crf_self_nogc_scan(al_cdr(Xs), FnLbl)
                    end
                end
            end
    end.

%% Reachability walk checking that `want-epi` (`t` = post-prologue body, `nil` = pre-prologue shrink-wrap prefix)
%% reaches ONLY matching exits (matched epilogues iff `want-epi`, bare `(21)` iff `not want-epi`), never calls `(9 ...)`
%% before `(18 5)` (preserving 16-byte stack alignment), and never re-enters `(18 5)`.
% local
% -spec xa_be_x64_crf_exits_wl(any(), any(), any(), any(), any(), boolean(), integer()) -> boolean().
xa_be_x64_crf_exits_wl(Xs, Wl, Seen, Tails, Saves, WantEpi, Fuel) ->
    case (Fuel =< 0) of
        true -> nil;
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> case (Wl =:= nil orelse Wl =:= []) of
                true -> true;
                false -> xa_be_x64_crf_exits_wl(al_car(Wl), al_cdr(Wl), Seen, Tails, Saves, WantEpi, al_wrap((Fuel - 1)))
            end;
            false -> Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Ins =:= [18, 5]) of
                true -> case al_truthy(WantEpi) of
                    true -> nil;
                    false -> case (Wl =:= nil orelse Wl =:= []) of
                        true -> true;
                        false -> xa_be_x64_crf_exits_wl(al_car(Wl), al_cdr(Wl), Seen, Tails, Saves, WantEpi, al_wrap((Fuel - 1)))
                    end
                end;
                false -> case ((not al_truthy(WantEpi)) andalso (Op =:= 9)) of
                    true -> nil;
                    false -> case al_truthy(begin
                        Em = xa_be_x64_crf_match_epi(Xs, Saves),
                        (not (Em =:= nil orelse Em =:= []))
                    end) of
                        true -> case (not al_truthy(WantEpi)) of
                            true -> nil;
                            false -> case (Wl =:= nil orelse Wl =:= []) of
                                true -> true;
                                false -> xa_be_x64_crf_exits_wl(al_car(Wl), al_cdr(Wl), Seen, Tails, Saves, WantEpi, al_wrap((Fuel - 1)))
                            end
                        end;
                        false -> case (Op =:= 21) of
                            true -> case al_truthy(WantEpi) of
                                true -> nil;
                                false -> case (Wl =:= nil orelse Wl =:= []) of
                                    true -> true;
                                    false -> xa_be_x64_crf_exits_wl(al_car(Wl), al_cdr(Wl), Seen, Tails, Saves, WantEpi, al_wrap((Fuel - 1)))
                                end
                            end;
                            false -> case (((Op =:= 7) orelse (Op =:= 8)) andalso maps:is_key(al_nth(1, Ins), Tails)) of
                                true -> Lbl = al_nth(1, Ins),
                                case maps:is_key(Lbl, Seen) of
                                    true ->
                                        case (Wl =:= nil orelse Wl =:= []) of
                                            true -> true;
                                            false -> xa_be_x64_crf_exits_wl(al_car(Wl), al_cdr(Wl), Seen, Tails, Saves, WantEpi, al_wrap((Fuel - 1)))
                                        end;
                                    false ->
                                        xa_be_x64_crf_exits_wl(
                                            maps:get(Lbl, Tails, nil),
                                            Wl,
                                            al_put(Seen, Lbl, true),
                                            Tails,
                                            Saves,
                                            WantEpi,
                                            al_wrap((Fuel - 1))
                                        )
                                end;
                                false -> case ((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 75)) of
                                    true -> case (Wl =:= nil orelse Wl =:= []) of
                                        true -> true;
                                        false -> xa_be_x64_crf_exits_wl(al_car(Wl), al_cdr(Wl), Seen, Tails, Saves, WantEpi, al_wrap((Fuel - 1)))
                                    end;
                                    false -> case (((Op =:= 5) orelse (Op =:= 6)) andalso maps:is_key(al_nth(2, Ins), Tails)) of
                                        true -> Lbl_1 = al_nth(2, Ins),
                                        case maps:is_key(Lbl_1, Seen) of
                                            true -> xa_be_x64_crf_exits_wl(al_cdr(Xs), Wl, Seen, Tails, Saves, WantEpi, al_wrap((Fuel - 1)));
                                            false ->
                                                xa_be_x64_crf_exits_wl(
                                                    al_cdr(Xs),
                                                    al_cons(maps:get(Lbl_1, Tails, nil), Wl),
                                                    al_put(Seen, Lbl_1, true),
                                                    Tails,
                                                    Saves,
                                                    WantEpi,
                                                    al_wrap((Fuel - 1))
                                                )
                                        end;
                                        false -> case (Op =:= 0) of
                                            true -> Lbl_2 = al_nth(1, Ins),
                                            case maps:is_key(Lbl_2, Seen) of
                                                true ->
                                                    case (Wl =:= nil orelse Wl =:= []) of
                                                        true -> true;
                                                        false -> xa_be_x64_crf_exits_wl(al_car(Wl), al_cdr(Wl), Seen, Tails, Saves, WantEpi, al_wrap((Fuel - 1)))
                                                    end;
                                                false ->
                                                    xa_be_x64_crf_exits_wl(
                                                        al_cdr(Xs),
                                                        Wl,
                                                        al_put(Seen, Lbl_2, true),
                                                        Tails,
                                                        Saves,
                                                        WantEpi,
                                                        al_wrap((Fuel - 1))
                                                    )
                                            end;
                                            false -> xa_be_x64_crf_exits_wl(al_cdr(Xs), Wl, Seen, Tails, Saves, WantEpi, al_wrap((Fuel - 1)))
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

%% Find the instruction tail immediately after the matched prologue `(18 5) ...`, or nil.
% local
xa_be_x64_crf_after_pro(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= [18, 5]) of
            true -> Pm = xa_be_x64_crf_match_pro(Xs),
            case (Pm =:= nil orelse Pm =:= []) of
                true -> nil;
                false -> al_cdr(Pm)
            end;
            false -> xa_be_x64_crf_after_pro(al_cdr(Xs))
        end
    end.

%% True when `ir` is eligible for SysV self-recursive zero-alloc push/pop compaction (disjoint pre/post exits, no r12/r13).
% -spec xa_be_x64_crf_self_nogc_ok_p(any(), any(), integer(), any()) -> boolean().
xa_be_x64_crf_self_nogc_ok_p(Ir, Saves, UsedCs, HasTrapJmp) ->
    case (not al_truthy(HasTrapJmp)) of
        true ->
            case ((UsedCs band 12288) =:= 0) of
                true ->
                    case (not al_truthy(xa_be_x64_crf_has_heap_p(Saves))) of
                        true ->
                            case (is_list(Ir) andalso Ir =/= []) of
                                true ->
                                    case (al_car(al_car(Ir)) =:= 0) of
                                        true ->
                                            case is_list(al_nth(1, al_car(Ir))) of
                                                true ->
                                                    case al_truthy(xa_be_x64_crf_self_nogc_scan(Ir, al_nth(1, al_car(Ir)))) of
                                                        true ->
                                                            begin
                                                                After = xa_be_x64_crf_after_pro(Ir),
                                                                Tails = xa_be_x64_pp_lbl_tails(Ir, #{}),
                                                                case (not (After =:= nil orelse After =:= [])) of
                                                                    true ->
                                                                        case al_truthy(xa_be_x64_crf_exits_wl(Ir, nil, #{}, Tails, Saves, nil, 2048)) of
                                                                            true ->
                                                                                xa_be_x64_crf_exits_wl(After, nil, #{}, Tails, Saves, true, 2048);
                                                                            false -> nil
                                                                        end;
                                                                    false -> nil
                                                                end
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Run final x86-64 MIR polish passes (`inv-br` -> `hoist-bt-mask` -> `demote-movsxd-rx32` -> `reloc-bridge` -> `thread-cmp-jmp` -> `align-back-loops`).
xa_be_x64_pp_hoist_bt_mask_ex(Ir, NoMvRetP, RelocOkP) ->
    Ir0 = xa_be_x64_pp_inv_br_rw(Ir, nil),
    Hbm = case (not al_truthy(xa_be_x64_pp_hbm_has_bt_p(Ir0))) of
        true -> [Ir0];
        false ->
            RefM = xa_be_x64_collect_ref_lbls(Ir0, #{}),
            Pro = xa_be_x64_pp_hbm_pro(Ir0, 0, RefM, nil, #{}, #{}, 0),
            case (Pro =:= nil orelse Pro =:= []) of
                true -> [Ir0];
                false ->
                    Pfx = al_nth(0, Pro),
                    Sm = al_nth(1, Pro),
                    Rest = al_nth(2, Pro),
                    Cm = al_nth(3, Pro),
                    PwM = al_nth(4, Pro),
                    Sp = xa_be_x64_lv_split(Ir0, RefM, nil, 0, nil, nil, nil, (not al_truthy(NoMvRetP)), nil, #{}),
                    BlksRaw = al_nth(0, Sp),
                    LblToBid = al_nth(1, Sp),
                    RetMask = case al_truthy(al_nth(2, Sp)) of
                        true -> 61759;
                        false -> case (NoMvRetP =:= sr1) of
                            true -> 61497;
                            false -> 61501
                        end
                    end,
                    RetBlk = case al_truthy(al_nth(2, Sp)) of
                        true -> 263;
                        false -> case (NoMvRetP =:= sr1) of
                            true -> 0;
                            false -> 4
                        end
                    end,
                    Blks = case (BlksRaw =:= nil orelse BlksRaw =:= []) of
                        true -> nil;
                        false -> xa_be_x64_lv_prep_blks(BlksRaw, LblToBid, nil, RetMask, nil)
                    end,
                    LiveInM = case (Blks =:= nil orelse Blks =:= []) of
                        true -> nil;
                        false -> xa_be_x64_lv_solve(Blks, al_len(Blks))
                    end,
                    case (LiveInM =:= nil orelse LiveInM =:= []) of
                        true -> [Ir0];
                        false ->
                            Sc = xa_be_x64_pp_hbm_scan(Rest, Sm, Cm, LblToBid, LiveInM, RetMask, (PwM bor RetBlk), RetBlk, 0, #{}),
                            case ((Sc =:= nil orelse Sc =:= []) orelse (al_len(al_nth(1, Sc)) =:= 0)) of
                                true -> [Ir0 | [LblToBid, LiveInM, RetMask, -1]];
                                false ->
                                    Bk = xa_be_x64_pp_hbm_best_k(maps:keys(al_nth(1, Sc)), al_nth(1, Sc), nil, 0),
                                    Kv = case (Bk =:= nil orelse Bk =:= []) of
                                        true -> nil;
                                        false -> al_car(Bk)
                                    end,
                                    Bc = case (Bk =:= nil orelse Bk =:= []) of
                                        true -> 0;
                                        false -> al_cdr(Bk)
                                    end,
                                    Fr = case (Kv =:= nil orelse Kv =:= []) of
                                        true -> -1;
                                        false -> xa_be_x64_pp_hbm_pick_reg([14, 15, 3, 12, 13], Sm, al_nth(0, Sc))
                                    end,
                                    Cr = case ((Fr < 0) andalso
                                        (not (Kv =:= nil orelse Kv =:= [])) andalso
                                        (Bc >= 5) andalso
                                        (al_wrap((2 * Bc)) > al_nth(3, Sc))) of
                                        true -> xa_be_x64_pp_hbm_pick_reg([3, 14, 15, 12, 13, 0, 1, 2, 8, 9, 10], Cm, al_nth(2, Sc));
                                        false -> -1
                                    end,
                                    Kreg = case (Fr >= 0) of
                                        true -> Fr;
                                        false -> Cr
                                    end,
                                    Cval = case ((Fr < 0) andalso (Cr >= 0)) of
                                        true -> maps:get(Cr, Cm, nil);
                                        false -> nil
                                    end,
                                    case (Kreg < 0) of
                                        true -> [Ir0 | [LblToBid, LiveInM, RetMask, -1]];
                                        false ->
                                            [xa_rev_prepend(
    xa_be_x64_pp_hbm_replace_init(Pfx, Kreg, Kv, Cval),
    xa_be_x64_pp_hbm_rw(Rest, Kreg, Kv, Cval, LblToBid, LiveInM, RetMask, nil)
) | [LblToBid, LiveInM, RetMask, Kreg]]
                                    end
                            end
                    end
            end
    end,
    IrDm0 = xa_be_x64_pp_demote_movsxd_rx32_ex(al_car(Hbm), NoMvRetP, al_cdr(Hbm)),
    SldR = case (RelocOkP =:= o2) of
        true -> xa_be_x64_pp_sink_ld32_cmp_ex(IrDm0, NoMvRetP, al_cdr(Hbm));
        false -> al_cons(IrDm0, al_cdr(Hbm))
    end,
    IrSld = al_car(SldR),
    IrLc = case (RelocOkP =:= o2) of
        true ->
            xa_be_x64_pp_lc_stlf(
                IrSld,
                NoMvRetP,
                case (IrSld =:= IrDm0) of
                    true -> al_cdr(SldR);
                    false -> nil
                end
            );
        false -> IrSld
    end,
    IrDm1 = case al_truthy(RelocOkP) of
        true ->
            xa_be_x64_pp_cmov_stlf_fwd(
                IrLc,
                NoMvRetP,
                case ((IrLc =:= IrSld) andalso (IrSld =:= IrDm0)) of
                    true -> al_cdr(Hbm);
                    false -> nil
                end
            );
        false -> IrLc
    end,
    IrDm = xa_be_x64_pp_thread_cmp_jmp(IrDm1),
    IrRb = case al_truthy(RelocOkP) of
        true -> xa_be_x64_pp_reloc_bridge(IrDm);
        false -> IrDm
    end,
    xa_be_x64_pp_align_back_loops_ex(IrRb, (RelocOkP =:= o2)).

xa_be_x64_pp_hoist_bt_mask(Ir, NoMvRetP) ->
    xa_be_x64_pp_hoist_bt_mask_ex(Ir, NoMvRetP, nil).

xa_be_x64_pp_dm120_lbl_map(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            xa_be_x64_pp_dm120_lbl_map(
                al_cdr(Xs),
                case ((al_car(Ins) =:= 0) andalso al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins)))) of
                    true -> al_put(M, al_nth(1, Ins), al_cdr(Xs));
                    false -> M
                end
            )
    end.

%% True when `d` is dead at `xs`: either proven dead by `xa-be-x64-pp-r2-dead-sr-p`, or `d == 0` (`%rax`)
%% immediately before a direct Alien `xfn_` call (never varargs; never reads `%rax` on entry; overwrites `%rax`).
% local
% -spec xa_be_x64_pp_dm120_dead_p(integer(), any(), any(), any()) -> boolean().
xa_be_x64_pp_dm120_dead_p(D, Xs, LtM, NoMvRetP) ->
    case xa_be_x64_pp_r2_dead_sr_p(D, Xs, LtM, NoMvRetP, 96) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (D =:= 0) of
                true ->
                    case (is_list(Xs) andalso Xs =/= []) of
                        true ->
                            begin
                                I0 = al_car(Xs),
                                O0 = al_car(I0),
                                CIns = case (O0 =:= 9) of
                                    true -> I0;
                                    false -> case ((O0 =:= 1) andalso
                                        (not (al_nth(2, I0) =:= 0)) andalso
                                        al_pairp(al_cdr(Xs)) andalso
                                        (al_car(al_car(al_cdr(Xs))) =:= 9)) of
                                        true -> al_car(al_cdr(Xs));
                                        false -> nil
                                    end
                                end,
                                case (not (CIns =:= nil orelse CIns =:= [])) of
                                    true ->
                                        case is_list(al_nth(1, CIns)) of
                                            true ->
                                                case (al_len(al_nth(1, CIns)) >= 4) of
                                                    true ->
                                                        string_eq_at(al_nth(1, CIns), 0, "xfn_");
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True when `d` is only read in low-32-bit positions (`43`/`136` value operand) across a straight-line window `k`
%% of non-clobbering 32-bit loads/stores and is dead afterwards (demotes interleaved 2-load/2-store swaps!).
% local
% -spec xa_be_x64_pp_dm120_low32_win_p(integer(), any(), integer(), any(), any(), any()) -> boolean().
xa_be_x64_pp_dm120_low32_win_p(D, Xs, K, LtM, NoMvRetP, Seen) ->
    case (al_truthy(Seen) andalso al_truthy(xa_be_x64_pp_dm120_dead_p(D, Xs, LtM, NoMvRetP))) of
        true -> true;
        false -> case ((Xs =:= nil orelse Xs =:= []) orelse (K =< 0)) of
            true -> nil;
            false -> Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 43) andalso (not (al_nth(1, Ins) =:= D)) andalso (not (al_nth(2, Ins) =:= D))) of
                true -> xa_be_x64_pp_dm120_low32_win_p(
                    D,
                    al_cdr(Xs),
                    al_wrap((K - 1)),
                    LtM,
                    NoMvRetP,
                    case Seen of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (al_nth(3, Ins) =:= D)
                    end
                );
                false -> case ((Op =:= 136) andalso (not (al_nth(1, Ins) =:= D))) of
                    true -> xa_be_x64_pp_dm120_low32_win_p(
                        D,
                        al_cdr(Xs),
                        al_wrap((K - 1)),
                        LtM,
                        NoMvRetP,
                        case Seen of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                (al_nth(3, Ins) =:= D)
                        end
                    );
                    false -> case (((Op =:= 120) orelse (Op =:= 42)) andalso
                        (not (al_nth(1, Ins) =:= D)) andalso
                        (not (al_nth(2, Ins) =:= D)) andalso
                        (not (al_nth(3, Ins) =:= D))) of
                        true -> xa_be_x64_pp_dm120_low32_win_p(D, al_cdr(Xs), al_wrap((K - 1)), LtM, NoMvRetP, Seen);
                        false -> case ((Op =:= 135) andalso (not (al_nth(1, Ins) =:= D)) andalso (not (al_nth(2, Ins) =:= D))) of
                            true -> xa_be_x64_pp_dm120_low32_win_p(D, al_cdr(Xs), al_wrap((K - 1)), LtM, NoMvRetP, Seen);
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% True when `d` is consumed solely by a zero-testing `or` chain (`(25 a b)` -> `[(25 ...)]` -> `[(28 a a)]` -> `(5|6 "e"|"ne" L)`)
%% across up to `k` non-clobbering 32-bit loads, with every `or`-accumulated reg & RFLAGS dead on both exits.
%% Bit-exact: `(sext32(x) | y) == 0 <=> (zext32(x) | y) == 0` when `y`'s high 32 bits match `0` iff `y == 0` (true for all zext32/sext32)!
% local
% -spec xa_be_x64_pp_dm120_or0_p(integer(), any(), integer(), any(), any(), boolean()) -> boolean().
xa_be_x64_pp_dm120_or0_p(D, Xs, K, LtM, NoMvRetP, OrDone) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (K =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            R1 = al_cdr(Xs),
            Op = al_car(Ins),
            case (al_truthy(OrDone) andalso
                ((Op =:= 5) orelse (Op =:= 6)) andalso
                ((al_nth(1, Ins) =:= "e") orelse (al_nth(1, Ins) =:= "ne"))) of
                true -> Tl = maps:get(al_nth(2, Ins), LtM, nil),
                case (not (Tl =:= nil orelse Tl =:= [])) of
                    true ->
                        case al_truthy(xa_be_x64_pp_r2_dead_sr_p(D, al_cons(Ins, R1), LtM, NoMvRetP, 96)) of
                            true ->
                                case al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(R1, LtM, 16)) of
                                    true ->
                                        xa_be_x64_pp_r2_flags_dead_lt_p(Tl, LtM, 16);
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> case (al_truthy(OrDone) andalso
                    (Op =:= 28) andalso
                    (al_nth(1, Ins) =:= D) andalso
                    (al_nth(2, Ins) =:= D)) of
                    true -> xa_be_x64_pp_dm120_or0_p(D, R1, al_wrap((K - 1)), LtM, NoMvRetP, true);
                    false -> case ((Op =:= 25) andalso
                        ((al_nth(1, Ins) =:= D) orelse (al_nth(2, Ins) =:= D)) andalso
                        (not (al_nth(1, Ins) =:= 4)) andalso
                        (not (al_nth(1, Ins) =:= 5))) of
                        true -> Dst = al_nth(1, Ins),
                        case ((Dst =:= D) orelse al_truthy(xa_be_x64_pp_r2_dead_sr_p(D, R1, LtM, NoMvRetP, 96))) of
                            true ->
                                xa_be_x64_pp_dm120_or0_p(Dst, R1, al_wrap((K - 1)), LtM, NoMvRetP, true);
                            false -> nil
                        end;
                        false -> case (((Op =:= 120) orelse (Op =:= 42)) andalso
                            (not (al_nth(1, Ins) =:= D)) andalso
                            (not (al_nth(2, Ins) =:= D)) andalso
                            (not (al_nth(3, Ins) =:= D))) of
                            true -> xa_be_x64_pp_dm120_or0_p(D, R1, al_wrap((K - 1)), LtM, NoMvRetP, OrDone);
                            false -> case (((Op =:= 135) orelse (Op =:= 261)) andalso
                                (not (al_nth(1, Ins) =:= D)) andalso
                                (not (al_nth(2, Ins) =:= D))) of
                                true -> xa_be_x64_pp_dm120_or0_p(D, R1, al_wrap((K - 1)), LtM, NoMvRetP, OrDone);
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Helper for `dm120` Case (C): true when `xs` starts with `(28 d d | 10 d K)` (`0 <= K <= 2^31-1`) + `(5 "e"|"ne" L)`
%% with flags dead and `d` dead (or low-32-store-only) on both exits.
% local
% -spec xa_be_x64_pp_dm120_c_p(integer(), any(), any(), any()) -> boolean().
xa_be_x64_pp_dm120_c_p(D, Xs, LtM, NoMvRetP) ->
    case ((not (is_list(Xs) andalso Xs =/= [])) orelse (not al_pairp(al_cdr(Xs)))) of
        true -> nil;
        false ->
            I1 = al_car(Xs),
            I2 = al_car(al_cdr(Xs)),
            R2 = al_cdr(al_cdr(Xs)),
            O1 = al_car(I1),
            O2 = al_car(I2),
            case (O2 =:= 5) of
                true ->
                    case ((al_nth(1, I2) =:= "e") orelse (al_nth(1, I2) =:= "ne")) of
                        true ->
                            case (((O1 =:= 28) andalso (al_nth(1, I1) =:= D) andalso (al_nth(2, I1) =:= D)) orelse
                                ((O1 =:= 10) andalso
                                    (al_nth(1, I1) =:= D) andalso
                                    is_number(al_nth(2, I1)) andalso
                                    (not is_float(al_nth(2, I1))) andalso
                                    (al_nth(2, I1) >= 0) andalso
                                    (al_nth(2, I1) =< 2147483647))) of
                                true ->
                                    begin
                                        Tl = maps:get(al_nth(2, I2), LtM, nil),
                                        case (not (Tl =:= nil orelse Tl =:= [])) of
                                            true ->
                                                case al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(R2, LtM, 16)) of
                                                    true ->
                                                        case al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(Tl, LtM, 16)) of
                                                            true ->
                                                                case xa_be_x64_pp_r2_dead_sr_p(D, al_cons(I2, R2), LtM, NoMvRetP, 96) of
                                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                    _ ->
                                                                        case al_truthy(xa_be_x64_pp_r2_dead_sr_p(D, Tl, LtM, NoMvRetP, 96)) of
                                                                            true ->
                                                                                xa_be_x64_pp_dm120_low32_win_p(D, R2, 2, LtM, NoMvRetP, nil);
                                                                            false -> nil
                                                                        end
                                                                end;
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Helper for `dm120` Case (C2): skip one independent `(22|10|28) + (5 cc L0)` (with `d` untouched and dead at `L0`)
%% before a Case (C) test/cmp on `d`, plus Case (F): optional `(0 L)` followed by `(145 32 d2 d)` (`sext32`, reads only low 32b).
% local
% -spec xa_be_x64_pp_dm120_ext_p(integer(), any(), any(), any()) -> boolean().
xa_be_x64_pp_dm120_ext_p(D, R1, LtM, NoMvRetP) ->
    I1 = al_car(R1),
    I2 = al_car(al_cdr(R1)),
    R2 = al_cdr(al_cdr(R1)),
    O1 = al_car(I1),
    O2 = al_car(I2),
    case case (O2 =:= 5) of
        true ->
            case ((((O1 =:= 22) orelse (O1 =:= 28)) andalso
                    (not (al_nth(1, I1) =:= D)) andalso
                    (not (al_nth(2, I1) =:= D))) orelse
                ((O1 =:= 10) andalso (not (al_nth(1, I1) =:= D)))) of
                true ->
                    begin
                        Tl0 = maps:get(al_nth(2, I2), LtM, nil),
                        case (not (Tl0 =:= nil orelse Tl0 =:= [])) of
                            true ->
                                case al_truthy(xa_be_x64_pp_r2_dead_sr_p(D, Tl0, LtM, NoMvRetP, 96)) of
                                    true ->
                                        xa_be_x64_pp_dm120_c_p(D, R2, LtM, NoMvRetP);
                                    false -> nil
                                end;
                            false -> nil
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                Nx = case (O1 =:= 0) of
                    true -> I2;
                    false -> I1
                end,
                Rn = case (O1 =:= 0) of
                    true -> R2;
                    false -> al_cdr(R1)
                end,
                case (al_car(Nx) =:= 145) of
                    true ->
                        case (al_nth(1, Nx) =:= 32) of
                            true ->
                                case (al_nth(3, Nx) =:= D) of
                                    true ->
                                        case (al_nth(2, Nx) =:= D) of
                                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                            _ ->
                                                xa_be_x64_pp_r2_dead_sr_p(D, Rn, LtM, NoMvRetP, 96)
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end
            end
    end.

% local
% -spec xa_be_x64_pp_dm120_ok_p(integer(), any(), any(), any()) -> boolean().
xa_be_x64_pp_dm120_ok_p(D, R1, LtM, NoMvRetP) ->
    case ((D =:= 4) orelse
        (D =:= 5) orelse
        (not (is_list(R1) andalso R1 =/= [])) orelse
        (not al_pairp(al_cdr(R1)))) of
        true -> nil;
        false ->
            I1 = al_car(R1),
            I2 = al_car(al_cdr(R1)),
            R2 = al_cdr(al_cdr(R1)),
            O1 = al_car(I1),
            O2 = al_car(I2),
            case ((O1 =:= 263) andalso
                (al_nth(2, I1) =:= D) andalso
                (not (al_nth(1, I1) =:= D)) andalso
                (O2 =:= 5) andalso
                ((al_nth(1, I2) =:= "b") orelse (al_nth(1, I2) =:= "ae"))) of
                true -> Tl1 = maps:get(al_nth(2, I2), LtM, nil),
                case (not (Tl1 =:= nil orelse Tl1 =:= [])) of
                    true ->
                        case al_truthy(xa_be_x64_pp_r2_dead_sr_p(D, Tl1, LtM, NoMvRetP, 96)) of
                            true ->
                                case xa_be_x64_pp_r2_dead_sr_p(D, R2, LtM, NoMvRetP, 96) of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        case (is_list(R2) andalso R2 =/= []) of
                                            true ->
                                                case al_pairp(al_cdr(R2)) of
                                                    true ->
                                                        begin
                                                            C3 = al_car(R2),
                                                            J3 = al_car(al_cdr(R2)),
                                                            R3 = al_cdr(al_cdr(R2)),
                                                            Tl2 = case (al_car(J3) =:= 5) of
                                                                true -> maps:get(al_nth(2, J3), LtM, nil);
                                                                false -> nil
                                                            end,
                                                            case (al_car(C3) =:= 10) of
                                                                true ->
                                                                    case (al_nth(1, C3) =:= D) of
                                                                        true ->
                                                                            case is_number(al_nth(2, C3)) of
                                                                                true ->
                                                                                    case (not is_float(al_nth(2, C3))) of
                                                                                        true ->
                                                                                            case (al_nth(2, C3) >= 0) of
                                                                                                true ->
                                                                                                    case (al_nth(2, C3) =< 2147483647) of
                                                                                                        true ->
                                                                                                            case (al_car(J3) =:= 5) of
                                                                                                                true ->
                                                                                                                    case ((al_nth(1, J3) =:= "e") orelse (al_nth(1, J3) =:= "ne")) of
                                                                                                                        true ->
                                                                                                                            case (not (Tl2 =:= nil orelse Tl2 =:= [])) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xa_be_x64_pp_r2_dead_sr_p(D, al_cons(J3, R3), LtM, NoMvRetP, 96)) of
                                                                                                                                        true ->
                                                                                                                                            case al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(R3, LtM, 16)) of
                                                                                                                                                true ->
                                                                                                                                                    xa_be_x64_pp_r2_flags_dead_lt_p(Tl2, LtM, 16);
                                                                                                                                                false -> nil
                                                                                                                                            end;
                                                                                                                                        false -> nil
                                                                                                                                    end;
                                                                                                                                false -> nil
                                                                                                                            end;
                                                                                                                        false -> nil
                                                                                                                    end;
                                                                                                                false -> nil
                                                                                                            end;
                                                                                                        false -> nil
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end
                                end;
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> case (((O1 =:= 31) orelse (O1 =:= 32) orelse (O1 =:= 33)) andalso
                    (al_nth(1, I1) =:= D) andalso
                    (((O2 =:= 43) andalso
                            (al_nth(3, I2) =:= D) andalso
                            (not (al_nth(1, I2) =:= D)) andalso
                            (not (al_nth(2, I2) =:= D))) orelse
                        ((O2 =:= 136) andalso (al_nth(3, I2) =:= D) andalso (not (al_nth(1, I2) =:= D)))) andalso
                    al_truthy(xa_be_x64_pp_r2_dead_sr_p(D, R2, LtM, NoMvRetP, 96)) andalso
                    al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(R2, LtM, 16))) of
                    true -> true;
                    false -> case al_truthy(xa_be_x64_pp_dm120_c_p(D, R1, LtM, NoMvRetP)) of
                        true -> true;
                        false -> case al_truthy(xa_be_x64_pp_dm120_ext_p(D, R1, LtM, NoMvRetP)) of
                            true -> true;
                            false -> case al_truthy(xa_be_x64_pp_dm120_low32_win_p(D, R1, 4, LtM, NoMvRetP, nil)) of
                                true -> true;
                                false -> case al_truthy(xa_be_x64_pp_dm120_or0_p(D, R1, 5, LtM, NoMvRetP, nil)) of
                                    true -> true;
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Demote `op 120` (`movsxd r64, dword [b+i*4+d]`) -> zero-extending `op 42` (`mov r32, dword [b+i*4+d]`)
%% whenever `d`'s upper 32 bits are provably unobservable (Patterns A/B/C/D), eliminating Zen 4's ~12-cycle
%% 32->64 sign-extending STLF replay stall with ZERO extra instructions!
%% R21-2: Parallelize 32-bit in-place `+1` overflow checks & break serial copy chains:
%%   (1) `(135 d b o) (145 32 d d) (11 d 1) (10 d 2147483647) (5 "g" L) [(0 Lmid-unref)] (136 b o d)` with `d` & flags
%%       dead at `L` and after `(136 b o d)` -> `(135 d b o) (10 d 2147483647) (5 "e" L) (11 d 1) (136 b o d)`.
%%   (2) `(1 b a) (1 c b)` -> `(1 b a) (1 c a)`, and `(1 b a) (10 b K)` -> `(1 b a) (10 a K)` (breaks serial chains!).
%% R24-3: Exact 32-bit `add32-ri` (`op 266`) + `jo` overflow-check fusion for in-place `i32` `+K` (`1 <= K <= 127`)
%% increments on `[b+o]` (eliminates `movslq` + 7-byte `cmp $0x7fffffff` while preserving exact `INT32_MAX` trap).
% local
% -spec xa_be_x64_pp_i32_inc_try(any(), any(), any(), boolean(), any()) -> any().
xa_be_x64_pp_i32_inc_try(Xs, LtM, RefM, HasInd, NoMvRetP) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse
        al_null(al_cdr(Xs)) orelse
        al_null(al_cdr(al_cdr(Xs))) orelse
        al_null(al_cdr(al_cdr(al_cdr(Xs)))) orelse
        al_null(al_cdr(al_cdr(al_cdr(al_cdr(Xs)))))) of
        true -> nil;
        false ->
            I0 = al_car(Xs),
            I1 = al_car(al_cdr(Xs)),
            I2 = al_nth(2, Xs),
            I3 = al_nth(3, Xs),
            I4 = al_nth(4, Xs),
            T5 = al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(Xs))))),
            case ((al_car(I0) =:= 135) andalso
                (is_list(T5) andalso T5 =/= []) andalso
                al_truthy(begin
                    SkipL = case (not al_truthy(HasInd)) of
                        true ->
                            case al_pairp(al_cdr(T5)) of
                                true ->
                                    case (al_car(al_car(T5)) =:= 0) of
                                        true ->
                                            case al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, al_car(T5)))) of
                                                true ->
                                                    (not maps:is_key(al_nth(1, al_car(T5)), RefM));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    I5 = case al_truthy(SkipL) of
                        true -> al_car(al_cdr(T5));
                        false -> al_car(T5)
                    end,
                    Rest = case al_truthy(SkipL) of
                        true -> al_cdr(al_cdr(T5));
                        false -> al_cdr(T5)
                    end,
                    D = al_nth(1, I0),
                    B = al_nth(2, I0),
                    O = al_nth(3, I0),
                    case (not (D =:= 4)) of
                        true ->
                            case (not (D =:= 5)) of
                                true ->
                                    case (not (D =:= B)) of
                                        true ->
                                            case (I1 =:= [145, 32, D, D]) of
                                                true ->
                                                    case (al_car(I2) =:= 11) of
                                                        true ->
                                                            case (al_nth(1, I2) =:= D) of
                                                                true ->
                                                                    case is_number(al_nth(2, I2)) of
                                                                        true ->
                                                                            case (not is_float(al_nth(2, I2))) of
                                                                                true ->
                                                                                    case (al_nth(2, I2) >= 1) of
                                                                                        true ->
                                                                                            case (al_nth(2, I2) =< 127) of
                                                                                                true ->
                                                                                                    case (I3 =:= [10, D, 2147483647]) of
                                                                                                        true ->
                                                                                                            case (al_car(I4) =:= 5) of
                                                                                                                true ->
                                                                                                                    case (al_nth(1, I4) =:= "g") of
                                                                                                                        true ->
                                                                                                                            case (I5 =:= [136, B, O, D]) of
                                                                                                                                true ->
                                                                                                                                    begin
                                                                                                                                        Tl = maps:get(al_nth(2, I4), LtM, nil),
                                                                                                                                        case (not (Tl =:= nil orelse Tl =:= [])) of
                                                                                                                                            true ->
                                                                                                                                                case al_truthy(xa_be_x64_pp_r2_dead_sr_p(D, Tl, LtM, NoMvRetP, 96)) of
                                                                                                                                                    true ->
                                                                                                                                                        case al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(Tl, LtM, 16)) of
                                                                                                                                                            true ->
                                                                                                                                                                case al_truthy(xa_be_x64_pp_r2_dead_sr_p(D, Rest, LtM, NoMvRetP, 96)) of
                                                                                                                                                                    true ->
                                                                                                                                                                        xa_be_x64_pp_r2_flags_dead_lt_p(Rest, LtM, 16);
                                                                                                                                                                    false -> nil
                                                                                                                                                                end;
                                                                                                                                                            false -> nil
                                                                                                                                                        end;
                                                                                                                                                    false -> nil
                                                                                                                                                end;
                                                                                                                                            false -> nil
                                                                                                                                        end
                                                                                                                                    end;
                                                                                                                                false -> nil
                                                                                                                            end;
                                                                                                                        false -> nil
                                                                                                                    end;
                                                                                                                false -> nil
                                                                                                            end;
                                                                                                        false -> nil
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
                end)) of
                true -> SkipL_1 = case (not al_truthy(HasInd)) of
                    true ->
                        case al_pairp(al_cdr(T5)) of
                            true ->
                                case (al_car(al_car(T5)) =:= 0) of
                                    true ->
                                        case al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, al_car(T5)))) of
                                            true ->
                                                (not maps:is_key(al_nth(1, al_car(T5)), RefM));
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end,
                I5_1 = case al_truthy(SkipL_1) of
                    true -> al_car(al_cdr(T5));
                    false -> al_car(T5)
                end,
                Rest_1 = case al_truthy(SkipL_1) of
                    true -> al_cdr(al_cdr(T5));
                    false -> al_cdr(T5)
                end,
                al_cons([I0, [266, al_nth(1, I0), al_nth(2, I2)], [5, "o", al_nth(2, I4)], I5_1], Rest_1);
                false -> case ((al_car(I0) =:= 135) andalso
                    al_truthy(begin
                        D_1 = al_nth(1, I0),
                        B_1 = al_nth(2, I0),
                        O_1 = al_nth(3, I0),
                        case (not (D_1 =:= 4)) of
                            true ->
                                case (not (D_1 =:= 5)) of
                                    true ->
                                        case (not (D_1 =:= B_1)) of
                                            true ->
                                                case (I1 =:= [10, D_1, 2147483647]) of
                                                    true ->
                                                        case (al_car(I2) =:= 5) of
                                                            true ->
                                                                case (al_nth(1, I2) =:= "e") of
                                                                    true ->
                                                                        case (I3 =:= [11, D_1, 1]) of
                                                                            true ->
                                                                                case (I4 =:= [136, B_1, O_1, D_1]) of
                                                                                    true ->
                                                                                        begin
                                                                                            Tl_1 = maps:get(al_nth(2, I2), LtM, nil),
                                                                                            case (not (Tl_1 =:= nil orelse Tl_1 =:= [])) of
                                                                                                true ->
                                                                                                    case al_truthy(xa_be_x64_pp_r2_dead_sr_p(D_1, Tl_1, LtM, NoMvRetP, 96)) of
                                                                                                        true ->
                                                                                                            case al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(Tl_1, LtM, 16)) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xa_be_x64_pp_r2_dead_sr_p(D_1, T5, LtM, NoMvRetP, 96)) of
                                                                                                                        true ->
                                                                                                                            xa_be_x64_pp_r2_flags_dead_lt_p(T5, LtM, 16);
                                                                                                                        false -> nil
                                                                                                                    end;
                                                                                                                false -> nil
                                                                                                            end;
                                                                                                        false -> nil
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end
                                                                                        end;
                                                                                    false -> nil
                                                                                end;
                                                                            false -> nil
                                                                        end;
                                                                    false -> nil
                                                                end;
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end
                    end)) of
                    true -> al_cons([I0, [266, al_nth(1, I0), 1], [5, "o", al_nth(2, I2)], I4], T5);
                    false -> nil
                end
            end
    end.

%% R24-3B: Exact 32-bit `add32-ri` (`op 266`) + `jo` fusion for indexed `i32` `-1` decrements (also folding trailing
%% `cmp d, 1; je/jne L2` into the zero flag already set by `addl $-1, d32`, preserved across `jo` and `movl`!).
% local
xa_be_x64_pp_i32_dec_try(Xs, LtM, NoMvRetP) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse
        al_null(al_cdr(Xs)) orelse
        al_null(al_cdr(al_cdr(Xs))) orelse
        al_null(al_cdr(al_cdr(al_cdr(Xs)))) orelse
        al_null(al_cdr(al_cdr(al_cdr(al_cdr(Xs)))))) of
        true -> nil;
        false ->
            I0 = al_car(Xs),
            I1 = al_car(al_cdr(Xs)),
            I2 = al_nth(2, Xs),
            I3 = al_nth(3, Xs),
            I4 = al_nth(4, Xs),
            R5 = al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(Xs))))),
            case ((al_car(I0) =:= 120) andalso
                (al_car(I1) =:= 14) andalso
                (al_car(I2) =:= 10) andalso
                (al_car(I3) =:= 5) andalso
                (al_car(I4) =:= 43) andalso
                al_truthy(begin
                    D = al_nth(1, I0),
                    B = al_nth(2, I0),
                    Ix = al_nth(3, I0),
                    Disp = xa_idx_disp(I0),
                    R = al_nth(1, I1),
                    ((not (D =:= 4)) andalso
                        (not (D =:= 5)) andalso
                        (not (R =:= 4)) andalso
                        (not (R =:= 5)) andalso
                        (not (D =:= B)) andalso
                        (not (D =:= Ix)) andalso
                        (not (R =:= D)) andalso
                        (not (R =:= B)) andalso
                        (not (R =:= Ix)) andalso
                        (al_nth(2, I1) =:= D) andalso
                        (al_nth(3, I1) =:= -1) andalso
                        (al_nth(1, I2) =:= R) andalso
                        (al_nth(2, I2) =:= -2147483648) andalso
                        (al_nth(1, I3) =:= "l") andalso
                        (al_nth(1, I4) =:= B) andalso
                        (al_nth(2, I4) =:= Ix) andalso
                        (al_nth(3, I4) =:= R) andalso
                        (xa_idx_disp(I4) =:= Disp))
                end)) of
                true ->
                    D_1 = al_nth(1, I0),
                    B_1 = al_nth(2, I0),
                    Ix_1 = al_nth(3, I0),
                    Disp_1 = xa_idx_disp(I0),
                    R_1 = al_nth(1, I1),
                    Tl = maps:get(al_nth(2, I3), LtM, nil),
                    StD = case (xa_list_len(I4) =:= 5) of
                        true -> [43, B_1, Ix_1, D_1, al_nth(4, I4)];
                        false -> [43, B_1, Ix_1, D_1]
                    end,
                    TrOk = case (not (Tl =:= nil orelse Tl =:= [])) of
                        true ->
                            case al_truthy(xa_be_x64_pp_r2_dead_sr_p(D_1, Tl, LtM, NoMvRetP, 96)) of
                                true ->
                                    case al_truthy(xa_be_x64_pp_r2_dead_sr_p(R_1, Tl, LtM, NoMvRetP, 96)) of
                                        true ->
                                            xa_be_x64_pp_r2_flags_dead_lt_p(Tl, LtM, 16);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    case (not al_truthy(TrOk)) of
                        true -> nil;
                        false ->
                            case ((is_list(R5) andalso R5 =/= []) andalso
                                al_pairp(al_cdr(R5)) andalso
                                (al_car(R5) =:= [10, D_1, 1]) andalso
                                (al_car(al_car(al_cdr(R5))) =:= 5) andalso
                                ((al_nth(1, al_car(al_cdr(R5))) =:= "e") orelse (al_nth(1, al_car(al_cdr(R5))) =:= "ne")) andalso
                                al_truthy(begin
                                    J2 = al_car(al_cdr(R5)),
                                    R7 = al_cdr(al_cdr(R5)),
                                    Tl2 = maps:get(al_nth(2, J2), LtM, nil),
                                    case (not (Tl2 =:= nil orelse Tl2 =:= [])) of
                                        true ->
                                            case al_truthy(xa_be_x64_pp_r2_dead_sr_p(D_1, Tl2, LtM, NoMvRetP, 96)) of
                                                true ->
                                                    case al_truthy(xa_be_x64_pp_r2_dead_sr_p(R_1, Tl2, LtM, NoMvRetP, 96)) of
                                                        true ->
                                                            case al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(Tl2, LtM, 16)) of
                                                                true ->
                                                                    case al_truthy(xa_be_x64_pp_r2_dead_sr_p(D_1, R7, LtM, NoMvRetP, 96)) of
                                                                        true ->
                                                                            case al_truthy(xa_be_x64_pp_r2_dead_sr_p(R_1, R7, LtM, NoMvRetP, 96)) of
                                                                                true ->
                                                                                    xa_be_x64_pp_r2_flags_dead_lt_p(R7, LtM, 16);
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                                end)) of
                                true -> al_cons([[42, D_1, B_1, Ix_1, Disp_1], [266, D_1, -1], [5, "o", al_nth(2, I3)], StD, al_car(al_cdr(R5))], al_cdr(al_cdr(R5)));
                                false -> case (al_truthy(xa_be_x64_pp_r2_dead_sr_p(D_1, R5, LtM, NoMvRetP, 96)) andalso
                                    al_truthy(xa_be_x64_pp_r2_dead_sr_p(R_1, R5, LtM, NoMvRetP, 96)) andalso
                                    al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(R5, LtM, 16))) of
                                    true -> al_cons([[42, D_1, B_1, Ix_1, Disp_1], [266, D_1, -1], [5, "o", al_nth(2, I3)], StD], R5);
                                    false -> nil
                                end
                            end
                    end;
                false -> nil
            end
    end.

%% Forward copy `(1 b a)` through up to `k` straight-line instructions that do not modify `a` or `b`,
%% replacing reads of `b` in `(1 c b)`, `(10 b K)`, `(28 b b)`, `(34|35|36)`-transparent ops with `a`;
%% returns updated suffix `(cons chg new-r1)`. If `b` is dead in `new-r1`, the caller drops `(1 b a)`!
% local
% -spec xa_be_x64_pp_cp_rw_win(integer(), integer(), any(), integer(), any(), any()) -> any().
xa_be_x64_pp_cp_rw_win(B, A, Xs, K, Acc, Chg) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (K =< 0)) of
        true -> al_cons(Chg, xa_rev_prepend(Acc, Xs));
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 1) andalso
                (al_nth(2, Ins) =:= B) andalso
                (not (al_nth(1, Ins) =:= A)) andalso
                (not (al_nth(1, Ins) =:= B)) andalso
                (not (al_nth(1, Ins) =:= 4)) andalso
                (not (al_nth(1, Ins) =:= 5))) of
                true -> xa_be_x64_pp_cp_rw_win(
                    B,
                    A,
                    al_cdr(Xs),
                    al_wrap((K - 1)),
                    al_cons([1, al_nth(1, Ins), A], Acc),
                    true
                );
                false -> case ((Op =:= 10) andalso (al_nth(1, Ins) =:= B)) of
                    true -> xa_be_x64_pp_cp_rw_win(
                        B,
                        A,
                        al_cdr(Xs),
                        al_wrap((K - 1)),
                        al_cons([10, A, al_nth(2, Ins)], Acc),
                        true
                    );
                    false -> case ((Op =:= 22) andalso ((al_nth(1, Ins) =:= B) orelse (al_nth(2, Ins) =:= B))) of
                        true -> xa_be_x64_pp_cp_rw_win(
                            B,
                            A,
                            al_cdr(Xs),
                            al_wrap((K - 1)),
                            al_cons([
                                22,
                                case (al_nth(1, Ins) =:= B) of
                                    true -> A;
                                    false -> al_nth(1, Ins)
                                end,
                                case (al_nth(2, Ins) =:= B) of
                                    true -> A;
                                    false -> al_nth(2, Ins)
                                end
                            ], Acc),
                            true
                        );
                        false -> case ((Op =:= 28) andalso (al_nth(1, Ins) =:= B) andalso (al_nth(2, Ins) =:= B)) of
                            true -> xa_be_x64_pp_cp_rw_win(B, A, al_cdr(Xs), al_wrap((K - 1)), al_cons([28, A, A], Acc), true);
                            false -> case (((Op =:= 34) orelse
                                    (Op =:= 35) orelse
                                    (Op =:= 36) orelse
                                    (Op =:= 11) orelse
                                    (Op =:= 12) orelse
                                    (Op =:= 31) orelse
                                    (Op =:= 32) orelse
                                    (Op =:= 33)) andalso
                                (not (al_nth(1, Ins) =:= A)) andalso
                                (not (al_nth(1, Ins) =:= B))) of
                                true -> xa_be_x64_pp_cp_rw_win(B, A, al_cdr(Xs), al_wrap((K - 1)), al_cons(Ins, Acc), Chg);
                                false -> case (((Op =:= 1) orelse (Op =:= 4) orelse (Op =:= 14)) andalso
                                    (not (al_nth(1, Ins) =:= A)) andalso
                                    (not (al_nth(1, Ins) =:= B)) andalso
                                    ((Op =:= 4) orelse (not (al_nth(2, Ins) =:= B)))) of
                                    true -> xa_be_x64_pp_cp_rw_win(B, A, al_cdr(Xs), al_wrap((K - 1)), al_cons(Ins, Acc), Chg);
                                    false -> case ((Op =:= 43) andalso (not (al_nth(1, Ins) =:= B)) andalso (not (al_nth(2, Ins) =:= B))) of
                                        true -> case (al_nth(3, Ins) =:= B) of
                                            true ->
                                                xa_be_x64_pp_cp_rw_win(
                                                    B,
                                                    A,
                                                    al_cdr(Xs),
                                                    al_wrap((K - 1)),
                                                    al_cons(case (xa_list_len(Ins) =:= 5) of
                                                        true -> [43, al_nth(1, Ins), al_nth(2, Ins), A, al_nth(4, Ins)];
                                                        false -> [43, al_nth(1, Ins), al_nth(2, Ins), A]
                                                    end, Acc),
                                                    true
                                                );
                                            false -> xa_be_x64_pp_cp_rw_win(B, A, al_cdr(Xs), al_wrap((K - 1)), al_cons(Ins, Acc), Chg)
                                        end;
                                        false -> case ((Op =:= 136) andalso (not (al_nth(1, Ins) =:= B))) of
                                            true -> case (al_nth(3, Ins) =:= B) of
                                                true ->
                                                    xa_be_x64_pp_cp_rw_win(
                                                        B,
                                                        A,
                                                        al_cdr(Xs),
                                                        al_wrap((K - 1)),
                                                        al_cons([136, al_nth(1, Ins), al_nth(2, Ins), A], Acc),
                                                        true
                                                    );
                                                false -> xa_be_x64_pp_cp_rw_win(B, A, al_cdr(Xs), al_wrap((K - 1)), al_cons(Ins, Acc), Chg)
                                            end;
                                            false -> al_cons(Chg, xa_rev_prepend(Acc, Xs))
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% True when `lbl` appears in the leading run of `(0 Lx)` labels of `xs` (never crosses `(51)`/`(191)` align NOPs).
% local
% -spec xa_be_x64_pp_inv_lead_lbl_p(any(), any()) -> boolean().
xa_be_x64_pp_inv_lead_lbl_p(Xs, Lbl) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Op = al_car(al_car(Xs)),
            case (Op =:= 0) of
                true ->
                    case (al_nth(1, al_car(Xs)) =:= Lbl) of
                        true -> true;
                        false -> xa_be_x64_pp_inv_lead_lbl_p(al_cdr(Xs), Lbl)
                    end;
                false -> nil
            end
    end.

%% Invert conditional-over-unconditional jump `(5|6 cc L1) (7|8 L2) (0 Lx)* (0 L1)` -> `(5 inv(cc) L2) ...`
%% for local targets `L2` (preserves `fix-ext-jcc` invariant; always emits rel32 `op 5`; zero change to RFLAGS).
% local
xa_be_x64_pp_inv_br_rw(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            I0 = al_car(Xs),
            R1 = al_cdr(Xs),
            O0 = al_car(I0),
            case (((O0 =:= 5) orelse (O0 =:= 6)) andalso
                al_truthy(xa_be_x64_invertible_cc_p(al_nth(1, I0))) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                ((al_car(al_car(R1)) =:= 7) orelse (al_car(al_car(R1)) =:= 8)) andalso
                al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, al_car(R1)))) andalso
                (not (al_nth(2, I0) =:= al_nth(1, al_car(R1)))) andalso
                al_truthy(xa_be_x64_pp_inv_lead_lbl_p(al_cdr(R1), al_nth(2, I0)))) of
                true ->
                    xa_be_x64_pp_inv_br_rw(
                        al_cdr(R1),
                        al_cons([5, xa_be_x64_invert_cc(al_nth(1, I0)), al_nth(1, al_car(R1))], Acc)
                    );
                false -> xa_be_x64_pp_inv_br_rw(R1, al_cons(I0, Acc))
            end
    end.

%% Pick a caller-saved scratch register dead at `xs` (all rewritten sites kill `tr` before reading it, preserving `live_in`).
% local
% -spec xa_be_x64_pp_pick_dead_cs(any(), integer(), any(), any(), any(), any()) -> integer().
xa_be_x64_pp_pick_dead_cs(Cands, ForbM, Xs, LtM, NoMvRetP, LvCtx) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> -1;
        false ->
            R = al_car(Cands),
            case (((ForbM band al_wrap((1 bsl (R band 63)))) =:= 0) andalso
                (al_truthy(xa_be_x64_pp_r2_dead_sr_p(R, Xs, LtM, NoMvRetP, 96)) orelse
                    ((not (LvCtx =:= nil orelse LvCtx =:= [])) andalso
                        (not (R =:= al_nth(3, LvCtx))) andalso
                        al_truthy(xa_be_x64_pp_hbm_reg_dead_p(R, Xs, al_nth(0, LvCtx), al_nth(1, LvCtx), al_nth(2, LvCtx)))))) of
                true -> R;
                false -> xa_be_x64_pp_pick_dead_cs(al_cdr(Cands), ForbM, Xs, LtM, NoMvRetP, LvCtx)
            end
    end.

%% Replace `(10|22 cmp) (140 cc d) (141 d)` with zero-latency `(163 d d) (10|22 cmp) (140 cc d)` (dropping `movzbl`).
%% When `d` aliases a `cmp` operand and is immediately stored by `(43|136 ... d)` then dead, uses a dead caller-saved reg `t`.
% local
xa_be_x64_pp_setcc_z_try(Xs, LtM, NoMvRetP, LvCtx) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs)) orelse al_null(al_cdr(al_cdr(Xs)))) of
        true -> nil;
        false ->
            I0 = al_car(Xs),
            I1 = al_car(al_cdr(Xs)),
            I2 = al_nth(2, Xs),
            R3 = al_cdr(al_cdr(al_cdr(Xs))),
            O0 = al_car(I0),
            case (((O0 =:= 10) orelse (O0 =:= 22)) andalso
                (al_car(I1) =:= 140) andalso
                (al_car(I2) =:= 141) andalso
                al_truthy(begin
                    D = al_nth(2, I1),
                    ((al_nth(1, I2) =:= D) andalso (not (D =:= 4)) andalso (not (D =:= 5)))
                end)) of
                true ->
                    D_1 = al_nth(2, I1),
                    A = al_nth(1, I0),
                    B = case (O0 =:= 22) of
                        true -> al_nth(2, I0);
                        false -> -1
                    end,
                    case ((not (D_1 =:= A)) andalso (not (D_1 =:= B))) of
                        true -> al_cons([[163, D_1, D_1], I0, I1], R3);
                        false -> case (is_list(R3) andalso R3 =/= []) of
                            true -> I3 = al_car(R3),
                            R4 = al_cdr(R3),
                            O3 = al_car(I3),
                            StOk = (((O3 =:= 43) andalso
                                    (al_nth(3, I3) =:= D_1) andalso
                                    (not (al_nth(1, I3) =:= D_1)) andalso
                                    (not (al_nth(2, I3) =:= D_1))) orelse
                                ((O3 =:= 136) andalso (al_nth(3, I3) =:= D_1) andalso (not (al_nth(1, I3) =:= D_1)))),
                            case (al_truthy(StOk) andalso
                                (al_truthy(xa_be_x64_pp_r2_dead_sr_p(D_1, R4, LtM, NoMvRetP, 96)) orelse
                                    ((not (LvCtx =:= nil orelse LvCtx =:= [])) andalso
                                        (not (D_1 =:= al_nth(3, LvCtx))) andalso
                                        (not (D_1 =:= 11)) andalso
                                        al_truthy(xa_be_x64_pp_hbm_reg_dead_p(D_1, R4, al_nth(0, LvCtx), al_nth(1, LvCtx), al_nth(2, LvCtx)))))) of
                                true ->
                                    Fm0 = (al_wrap((1 bsl (D_1 band 63))) bor al_wrap((1 bsl (A band 63)))),
                                    Fm1 = case (B >= 0) of
                                        true -> (Fm0 bor al_wrap((1 bsl (B band 63))));
                                        false -> Fm0
                                    end,
                                    Fm2 = (Fm1 bor al_wrap((1 bsl (al_nth(1, I3) band 63)))),
                                    Fm3 = case (O3 =:= 43) of
                                        true -> (Fm2 bor al_wrap((1 bsl (al_nth(2, I3) band 63))));
                                        false -> Fm2
                                    end,
                                    Fm4 = case ((not (LvCtx =:= nil orelse LvCtx =:= [])) andalso (al_nth(3, LvCtx) >= 0)) of
                                        true -> (Fm3 bor al_wrap((1 bsl (al_nth(3, LvCtx) band 63))));
                                        false -> Fm3
                                    end,
                                    Tr = xa_be_x64_pp_pick_dead_cs([11, 10, 9, 8, 7, 6, 2, 1, 0], Fm4, Xs, LtM, NoMvRetP, LvCtx),
                                    case (Tr < 0) of
                                        true -> nil;
                                        false ->
                                            Ni3 = case (O3 =:= 43) of
                                                true ->
                                                    case (xa_list_len(I3) =:= 5) of
                                                        true -> [43, al_nth(1, I3), al_nth(2, I3), Tr, al_nth(4, I3)];
                                                        false -> [43, al_nth(1, I3), al_nth(2, I3), Tr]
                                                    end;
                                                false -> [136, al_nth(1, I3), al_nth(2, I3), Tr]
                                            end,
                                            al_cons([[163, Tr, Tr], I0, [140, al_nth(1, I1), Tr], Ni3], R4)
                                    end;
                                false -> nil
                            end;
                            false -> nil
                        end
                    end;
                false -> nil
            end
    end.

%% R24-4a: Sink `(1 t s) (34 t k)` past `(10 s c) (5 "e"|"ne" L) (1 d t)` when `t` is dead at `L` & after `(1 d t)`
%% and flags are dead after `(1 d t)`, eliminating speculative shift on loop exit and one copy on every iteration.
%% Drops an intervening unreferenced local label (only when the fn has no indirect labels) so `lv-ctx` stays exact.
% local
% -spec xa_be_x64_pp_sink_shl_try(any(), any(), any(), boolean(), any(), any()) -> any().
xa_be_x64_pp_sink_shl_try(Xs, LtM, RefM, HasInd, NoMvRetP, LvCtx) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse
        al_null(al_cdr(Xs)) orelse
        al_null(al_cdr(al_cdr(Xs))) orelse
        al_null(al_cdr(al_cdr(al_cdr(Xs)))) orelse
        al_null(al_cdr(al_cdr(al_cdr(al_cdr(Xs)))))) of
        true -> nil;
        false ->
            I0 = al_car(Xs),
            I1 = al_car(al_cdr(Xs)),
            I2 = al_nth(2, Xs),
            I3 = al_nth(3, Xs),
            T4 = al_cdr(al_cdr(al_cdr(al_cdr(Xs)))),
            Ulbl = case (not al_truthy(HasInd)) of
                true ->
                    case (is_list(T4) andalso T4 =/= []) of
                        true ->
                            case al_pairp(al_cdr(T4)) of
                                true ->
                                    case (al_car(al_car(T4)) =:= 0) of
                                        true ->
                                            case al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, al_car(T4)))) of
                                                true ->
                                                    (not maps:is_key(al_nth(1, al_car(T4)), RefM));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            I4 = case al_truthy(Ulbl) of
                true -> al_car(al_cdr(T4));
                false -> al_car(T4)
            end,
            R5 = case al_truthy(Ulbl) of
                true -> al_cdr(al_cdr(T4));
                false -> al_cdr(T4)
            end,
            case ((al_car(I0) =:= 1) andalso
                (al_car(I1) =:= 34) andalso
                (al_car(I2) =:= 10) andalso
                (al_car(I3) =:= 5) andalso
                (al_car(I4) =:= 1) andalso
                al_truthy(begin
                    Treg = al_nth(1, I0),
                    S = al_nth(2, I0),
                    D = al_nth(1, I4),
                    case (not (Treg =:= S)) of
                        true ->
                            case (not (Treg =:= 4)) of
                                true ->
                                    case (not (Treg =:= 5)) of
                                        true ->
                                            case (not (S =:= 4)) of
                                                true ->
                                                    case (not (S =:= 5)) of
                                                        true ->
                                                            case (not (D =:= 4)) of
                                                                true ->
                                                                    case (not (D =:= 5)) of
                                                                        true ->
                                                                            case (not (D =:= Treg)) of
                                                                                true ->
                                                                                    case (al_nth(1, I1) =:= Treg) of
                                                                                        true ->
                                                                                            case (al_nth(1, I2) =:= S) of
                                                                                                true ->
                                                                                                    case (al_nth(2, I4) =:= Treg) of
                                                                                                        true ->
                                                                                                            case ((al_nth(1, I3) =:= "e") orelse (al_nth(1, I3) =:= "ne")) of
                                                                                                                true ->
                                                                                                                    begin
                                                                                                                        Tl = maps:get(al_nth(2, I3), LtM, nil),
                                                                                                                        case (not (Tl =:= nil orelse Tl =:= [])) of
                                                                                                                            true ->
                                                                                                                                case al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(R5, LtM, 16)) of
                                                                                                                                    true ->
                                                                                                                                        case (al_truthy(xa_be_x64_pp_r2_dead_sr_p(Treg, Tl, LtM, NoMvRetP, 96)) orelse
                                                                                                                                            ((not (LvCtx =:= nil orelse LvCtx =:= [])) andalso
                                                                                                                                                (not (Treg =:= al_nth(3, LvCtx))) andalso
                                                                                                                                                (not (Treg =:= 11)) andalso
                                                                                                                                                al_truthy(xa_be_x64_pp_hbm_reg_dead_p(Treg, Tl, al_nth(0, LvCtx), al_nth(1, LvCtx), al_nth(2, LvCtx))))) of
                                                                                                                                            true ->
                                                                                                                                                case xa_be_x64_pp_r2_dead_sr_p(Treg, R5, LtM, NoMvRetP, 96) of
                                                                                                                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                                                                                                    _ ->
                                                                                                                                                        case (not (LvCtx =:= nil orelse LvCtx =:= [])) of
                                                                                                                                                            true ->
                                                                                                                                                                case (not (Treg =:= al_nth(3, LvCtx))) of
                                                                                                                                                                    true ->
                                                                                                                                                                        case (not (Treg =:= 11)) of
                                                                                                                                                                            true ->
                                                                                                                                                                                xa_be_x64_pp_hbm_reg_dead_p(Treg, R5, al_nth(0, LvCtx), al_nth(1, LvCtx), al_nth(2, LvCtx));
                                                                                                                                                                            false -> nil
                                                                                                                                                                        end;
                                                                                                                                                                    false -> nil
                                                                                                                                                                end;
                                                                                                                                                            false -> nil
                                                                                                                                                        end
                                                                                                                                                end;
                                                                                                                                            false -> nil
                                                                                                                                        end;
                                                                                                                                    false -> nil
                                                                                                                                end;
                                                                                                                            false -> nil
                                                                                                                        end
                                                                                                                    end;
                                                                                                                false -> nil
                                                                                                            end;
                                                                                                        false -> nil
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
                end)) of
                true ->
                    S_1 = al_nth(2, I0),
                    D_1 = al_nth(1, I4),
                    Sh = [34, D_1, al_nth(2, I1)],
                    Tail = case (D_1 =:= S_1) of
                        true -> [Sh];
                        false -> [[1, D_1, S_1], Sh]
                    end,
                    al_cons([I2 | al_cons(I3, Tail)], R5);
                false -> nil
            end
    end.

% local
% -spec xa_be_x64_pp_dm120_rw(any(), any(), any(), boolean(), any(), any(), any()) -> any().
xa_be_x64_pp_dm120_rw(Xs, LtM, RefM, HasInd, NoMvRetP, LvCtx, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            R1 = al_cdr(Xs),
            IncHit = xa_be_x64_pp_i32_inc_try(Xs, LtM, RefM, HasInd, NoMvRetP),
            DecHit = case (IncHit =:= nil orelse IncHit =:= []) of
                true -> xa_be_x64_pp_i32_dec_try(Xs, LtM, NoMvRetP);
                false -> nil
            end,
            ScHit = case ((IncHit =:= nil orelse IncHit =:= []) andalso (DecHit =:= nil orelse DecHit =:= [])) of
                true -> xa_be_x64_pp_setcc_z_try(Xs, LtM, NoMvRetP, LvCtx);
                false -> nil
            end,
            ShHit = case ((IncHit =:= nil orelse IncHit =:= []) andalso
                (DecHit =:= nil orelse DecHit =:= []) andalso
                (ScHit =:= nil orelse ScHit =:= [])) of
                true -> xa_be_x64_pp_sink_shl_try(Xs, LtM, RefM, HasInd, NoMvRetP, LvCtx);
                false -> nil
            end,
            case (not (IncHit =:= nil orelse IncHit =:= [])) of
                true -> xa_be_x64_pp_dm120_rw(
                    al_cdr(IncHit),
                    LtM,
                    RefM,
                    HasInd,
                    NoMvRetP,
                    LvCtx,
                    xa_rev_prepend(al_car(IncHit), Acc)
                );
                false -> case (not (DecHit =:= nil orelse DecHit =:= [])) of
                    true -> xa_be_x64_pp_dm120_rw(
                        al_cdr(DecHit),
                        LtM,
                        RefM,
                        HasInd,
                        NoMvRetP,
                        LvCtx,
                        xa_rev_prepend(al_car(DecHit), Acc)
                    );
                    false -> case (not (ScHit =:= nil orelse ScHit =:= [])) of
                        true -> xa_be_x64_pp_dm120_rw(
                            al_cdr(ScHit),
                            LtM,
                            RefM,
                            HasInd,
                            NoMvRetP,
                            LvCtx,
                            xa_rev_prepend(al_car(ScHit), Acc)
                        );
                        false -> case (not (ShHit =:= nil orelse ShHit =:= [])) of
                            true -> xa_be_x64_pp_dm120_rw(
                                al_cdr(ShHit),
                                LtM,
                                RefM,
                                HasInd,
                                NoMvRetP,
                                LvCtx,
                                xa_rev_prepend(al_car(ShHit), Acc)
                            );
                            false -> case ((al_car(Ins) =:= 145) andalso
                                (al_nth(1, Ins) =:= 32) andalso
                                (al_nth(2, Ins) =:= al_nth(3, Ins)) andalso
                                (is_list(R1) andalso R1 =/= []) andalso
                                al_pairp(al_cdr(R1)) andalso
                                ((al_car(al_car(R1)) =:= 43) orelse (al_car(al_car(R1)) =:= 136)) andalso
                                (al_car(al_cdr(R1)) =:= Ins)) of
                                true -> xa_be_x64_pp_dm120_rw(
                                    al_cdr(al_cdr(R1)),
                                    LtM,
                                    RefM,
                                    HasInd,
                                    NoMvRetP,
                                    LvCtx,
                                    [al_car(R1) | al_cons(Ins, Acc)]
                                );
                                false -> case ((al_car(Ins) =:= 145) andalso
                                    (al_nth(1, Ins) =:= 32) andalso
                                    (al_nth(2, Ins) =:= al_nth(3, Ins)) andalso
                                    (not (al_nth(2, Ins) =:= 4)) andalso
                                    (not (al_nth(2, Ins) =:= 5)) andalso
                                    al_truthy(xa_be_x64_pp_dm120_low32_win_p(al_nth(2, Ins), R1, 4, LtM, NoMvRetP, nil))) of
                                    true -> xa_be_x64_pp_dm120_rw(R1, LtM, RefM, HasInd, NoMvRetP, LvCtx, Acc);
                                    false -> case ((al_car(Ins) =:= 135) andalso
                                        (is_list(R1) andalso R1 =/= []) andalso
                                        al_pairp(al_cdr(R1)) andalso
                                        al_pairp(al_cdr(al_cdr(R1))) andalso
                                        al_truthy(begin
                                            D = al_nth(1, Ins),
                                            I1 = al_car(R1),
                                            I2 = al_car(al_cdr(R1)),
                                            I3 = al_nth(2, R1),
                                            R3 = al_cdr(al_cdr(al_cdr(R1))),
                                            Tl = case (al_car(I3) =:= 5) of
                                                true -> maps:get(al_nth(2, I3), LtM, nil);
                                                false -> nil
                                            end,
                                            case (not (D =:= 4)) of
                                                true ->
                                                    case (not (D =:= 5)) of
                                                        true ->
                                                            case (I1 =:= [145, 32, D, D]) of
                                                                true ->
                                                                    case (I2 =:= [28, D, D]) of
                                                                        true ->
                                                                            case (al_car(I3) =:= 5) of
                                                                                true ->
                                                                                    case ((al_nth(1, I3) =:= "e") orelse (al_nth(1, I3) =:= "ne")) of
                                                                                        true ->
                                                                                            case (not (Tl =:= nil orelse Tl =:= [])) of
                                                                                                true ->
                                                                                                    case al_truthy(xa_be_x64_pp_r2_dead_sr_p(D, al_cons(I3, R3), LtM, NoMvRetP, 96)) of
                                                                                                        true ->
                                                                                                            case al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(R3, LtM, 16)) of
                                                                                                                true ->
                                                                                                                    xa_be_x64_pp_r2_flags_dead_lt_p(Tl, LtM, 16);
                                                                                                                false -> nil
                                                                                                            end;
                                                                                                        false -> nil
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end
                                        end)) of
                                        true -> xa_be_x64_pp_dm120_rw(al_cdr(R1), LtM, RefM, HasInd, NoMvRetP, LvCtx, al_cons(Ins, Acc));
                                        false -> case ((al_car(Ins) =:= 1) andalso
                                            (is_list(R1) andalso R1 =/= []) andalso
                                            (not (al_nth(1, Ins) =:= al_nth(2, Ins))) andalso
                                            (not (al_nth(1, Ins) =:= 4)) andalso
                                            (not (al_nth(2, Ins) =:= 4)) andalso
                                            (not (al_nth(1, Ins) =:= 5)) andalso
                                            (not (al_nth(2, Ins) =:= 5))) of
                                            true -> B = al_nth(1, Ins),
                                            A = al_nth(2, Ins),
                                            Cw = xa_be_x64_pp_cp_rw_win(B, A, R1, 4, nil, nil),
                                            Nr1 = case al_truthy(al_car(Cw)) of
                                                true -> al_cdr(Cw);
                                                false -> R1
                                            end,
                                            CsSafe = ((not (B =:= 3)) andalso (B < 12)),
                                            DeadB = case al_truthy(CsSafe) of
                                                true ->
                                                    case case (not (LvCtx =:= nil orelse LvCtx =:= [])) of
                                                        true ->
                                                            case (not (B =:= al_nth(3, LvCtx))) of
                                                                true ->
                                                                    case (not (B =:= 11)) of
                                                                        true ->
                                                                            xa_be_x64_pp_hbm_reg_dead_p(B, Nr1, al_nth(0, LvCtx), al_nth(1, LvCtx), al_nth(2, LvCtx));
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            case case al_truthy(al_car(Cw)) of
                                                                true ->
                                                                    xa_be_x64_pp_r2_dead_sr_p(B, Nr1, LtM, NoMvRetP, 96);
                                                                false -> nil
                                                            end of
                                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                _ ->
                                                                    case (LvCtx =:= nil orelse LvCtx =:= []) of
                                                                        true ->
                                                                            xa_be_x64_pp_r2_dead_sr_p(B, Nr1, LtM, NoMvRetP, 12);
                                                                        false -> nil
                                                                    end
                                                            end
                                                    end;
                                                false -> nil
                                            end,
                                            xa_be_x64_pp_dm120_rw(
                                                Nr1,
                                                LtM,
                                                RefM,
                                                HasInd,
                                                NoMvRetP,
                                                LvCtx,
                                                case al_truthy(DeadB) of
                                                    true -> Acc;
                                                    false -> al_cons(Ins, Acc)
                                                end
                                            );
                                            false -> case ((al_car(Ins) =:= 120) andalso
                                                al_truthy(xa_be_x64_pp_dm120_ok_p(al_nth(1, Ins), R1, LtM, NoMvRetP))) of
                                                true -> xa_be_x64_pp_dm120_rw(
                                                    R1,
                                                    LtM,
                                                    RefM,
                                                    HasInd,
                                                    NoMvRetP,
                                                    LvCtx,
                                                    al_cons([42, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), xa_idx_disp(Ins)], Acc)
                                                );
                                                false -> xa_be_x64_pp_dm120_rw(R1, LtM, RefM, HasInd, NoMvRetP, LvCtx, al_cons(Ins, Acc))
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

%% R24-1: Zero-duplication tiny fallthrough-bridge block relocation (`xa-be-x64-pp-reloc-bridge`).
%% Relocates a short local block `(0 H1)..(0 Hk) B... (7 F)` (`1 <= |B| <= 10`) into a `(7 Hi) (0 Lx)* (0 F)` site
%% (dropping both `(7 Hi)` and `(7 F)` and leaving `(7 H1)` at the old site only if fallen into), collapsing split
%% cross-page dispatch loops into single tight fallthrough loops with zero code duplication.
% local
% -spec xa_be_x64_pp_rb_op_ok_p(any()) -> boolean().
xa_be_x64_pp_rb_op_ok_p(Ins) ->
    Op = al_car(Ins),
    case (Op =:= 5) of
        true -> xa_be_x64_peep_local_lbl_p(al_nth(2, Ins));
        false -> case ((Op =:= 10) orelse (Op =:= 13) orelse (Op =:= 22) orelse (Op =:= 28) orelse (Op =:= 263)) of
            true -> true;
            false -> case ((Op =:= 3) orelse
                (Op =:= 39) orelse
                (Op =:= 41) orelse
                (Op =:= 43) orelse
                (Op =:= 45) orelse
                (Op =:= 136) orelse
                (Op =:= 142) orelse
                (Op =:= 144) orelse
                (Op =:= 188) orelse
                (Op =:= 248)) of
                true -> true;
                false -> case ((Op =:= 1) orelse
                    (Op =:= 2) orelse
                    (Op =:= 4) orelse
                    (Op =:= 11) orelse
                    (Op =:= 12) orelse
                    (Op =:= 14) orelse
                    (Op =:= 23) orelse
                    (Op =:= 24) orelse
                    (Op =:= 25) orelse
                    (Op =:= 26) orelse
                    (Op =:= 27) orelse
                    (Op =:= 31) orelse
                    (Op =:= 32) orelse
                    (Op =:= 33) orelse
                    (Op =:= 34) orelse
                    (Op =:= 35) orelse
                    (Op =:= 36) orelse
                    (Op =:= 37) orelse
                    (Op =:= 38) orelse
                    (Op =:= 40) orelse
                    (Op =:= 42) orelse
                    (Op =:= 44) orelse
                    (Op =:= 56) orelse
                    (Op =:= 61) orelse
                    (Op =:= 62) orelse
                    (Op =:= 69) orelse
                    (Op =:= 76) orelse
                    (Op =:= 77) orelse
                    (Op =:= 78) orelse
                    (Op =:= 120) orelse
                    (Op =:= 135) orelse
                    (Op =:= 137) orelse
                    (Op =:= 138) orelse
                    (Op =:= 139) orelse
                    (Op =:= 140) orelse
                    (Op =:= 141) orelse
                    (Op =:= 143) orelse
                    (Op =:= 145) orelse
                    (Op =:= 148) orelse
                    (Op =:= 163) orelse
                    (Op =:= 183) orelse
                    (Op =:= 187) orelse
                    (Op =:= 189) orelse
                    (Op =:= 207) orelse
                    (Op =:= 245) orelse
                    (Op =:= 246) orelse
                    (Op =:= 247) orelse
                    (Op =:= 261) orelse
                    (Op =:= 266)) of
                    true -> D = case ((Op =:= 76) orelse (Op =:= 140) orelse (Op =:= 145)) of
                        true -> al_nth(2, Ins);
                        false -> al_nth(1, Ins)
                    end,
                    (is_number(D) andalso (not (D =:= 4)) andalso (not (D =:= 5)));
                    false -> nil
                end
            end
        end
    end.

% local
% -spec xa_be_x64_pp_rb_in_lbls_p(any(), any()) -> boolean().
xa_be_x64_pp_rb_in_lbls_p(Lbls, X) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> nil;
        false -> case (al_nth(1, al_car(Lbls)) =:= X) of
            true -> true;
            false -> xa_be_x64_pp_rb_in_lbls_p(al_cdr(Lbls), X)
        end
    end.

% local
% -spec xa_be_x64_pp_rb_lbl_run(any(), integer(), any()) -> any().
xa_be_x64_pp_rb_lbl_run(Xs, Idx, Acc) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        (al_car(al_car(Xs)) =:= 0) andalso
        al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, al_car(Xs))))) of
        true -> xa_be_x64_pp_rb_lbl_run(al_cdr(Xs), al_wrap((Idx + 1)), al_cons(al_car(Xs), Acc));
        false -> [lists:reverse(Acc), Xs, Idx]
    end.

% local
% -spec xa_be_x64_pp_rb_body(any(), integer(), integer(), any(), any()) -> any().
xa_be_x64_pp_rb_body(Xs, Idx, Lim, RefM, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Lim < 0)) of
        true -> nil;
        false -> case ((al_car(al_car(Xs)) =:= 7) andalso
            al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, al_car(Xs)))) andalso
            (is_list(Acc) andalso Acc =/= [])) of
            true -> [lists:reverse(Acc), al_nth(1, al_car(Xs)), al_cdr(Xs), al_wrap((Idx + 1))];
            false -> case ((al_car(al_car(Xs)) =:= 0) andalso
                al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, al_car(Xs)))) andalso
                (not maps:is_key(al_nth(1, al_car(Xs)), RefM))) of
                true -> xa_be_x64_pp_rb_body(al_cdr(Xs), al_wrap((Idx + 1)), Lim, RefM, Acc);
                false -> case ((Lim > 0) andalso al_truthy(xa_be_x64_pp_rb_op_ok_p(al_car(Xs)))) of
                    true -> xa_be_x64_pp_rb_body(
                        al_cdr(Xs),
                        al_wrap((Idx + 1)),
                        al_wrap((Lim - 1)),
                        RefM,
                        al_cons(al_car(Xs), Acc)
                    );
                    false -> nil
                end
            end
        end
    end.

% local
xa_be_x64_pp_rb_put_lbls(Lbls, Val, M) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> M;
        false -> xa_be_x64_pp_rb_put_lbls(al_cdr(Lbls), Val, al_put(M, al_nth(1, al_car(Lbls)), Val))
    end.

% local
% -spec xa_be_x64_pp_rb_scan(any(), integer(), integer(), any(), any()) -> any().
xa_be_x64_pp_rb_scan(Xs, Idx, PrevOp, RefM, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Idx > 0) andalso (Op =:= 0) andalso al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins)))) of
                true ->
                    Lr = xa_be_x64_pp_rb_lbl_run(Xs, Idx, nil),
                    Lbls = al_nth(0, Lr),
                    AfterL = al_nth(1, Lr),
                    Idx1 = al_nth(2, Lr),
                    Bd = xa_be_x64_pp_rb_body(AfterL, Idx1, 10, RefM, nil),
                    case ((not (Bd =:= nil orelse Bd =:= [])) andalso
                        (not al_truthy(xa_be_x64_pp_rb_in_lbls_p(Lbls, al_nth(1, Bd)))) andalso
                        (not al_truthy(xa_be_x64_pp_rb_lead_lbl_p(al_nth(2, Bd), al_nth(1, Bd))))) of
                        true ->
                            Ft = (not ((PrevOp =:= 7) orelse (PrevOp =:= 8) orelse (PrevOp =:= 21) orelse (PrevOp =:= 60))),
                            Ent = [Idx, al_nth(3, Bd), Lbls, al_nth(0, Bd), al_nth(1, Bd), Ft],
                            xa_be_x64_pp_rb_scan(al_nth(2, Bd), al_nth(3, Bd), 7, RefM, xa_be_x64_pp_rb_put_lbls(Lbls, Ent, M));
                        false -> xa_be_x64_pp_rb_scan(AfterL, Idx1, 0, RefM, M)
                    end;
                false -> xa_be_x64_pp_rb_scan(al_cdr(Xs), al_wrap((Idx + 1)), Op, RefM, M)
            end
    end.

%% True when `lbl` appears in the leading run of `(0 Lx)` / `(51)` / `(191)` immediately after an unconditional `(7 H)`.
% local
% -spec xa_be_x64_pp_rb_lead_lbl_p(any(), any()) -> boolean().
xa_be_x64_pp_rb_lead_lbl_p(Xs, Lbl) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Op = al_car(al_car(Xs)),
            case (Op =:= 0) of
                true -> case (al_nth(1, al_car(Xs)) =:= Lbl) of
                    true -> true;
                    false -> xa_be_x64_pp_rb_lead_lbl_p(al_cdr(Xs), Lbl)
                end;
                false -> case ((Op =:= 51) orelse (Op =:= 191) orelse (Op =:= 267)) of
                    true -> xa_be_x64_pp_rb_lead_lbl_p(al_cdr(Xs), Lbl);
                    false -> nil
                end
            end
    end.

% local
% -spec xa_be_x64_pp_rb_skip_aln_cnt(any(), integer()) -> any().
xa_be_x64_pp_rb_skip_aln_cnt(Xs, K) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        ((al_car(al_car(Xs)) =:= 51) orelse
            (al_car(al_car(Xs)) =:= 191) orelse
            (al_car(al_car(Xs)) =:= 267))) of
        true -> xa_be_x64_pp_rb_skip_aln_cnt(al_cdr(Xs), al_wrap((K + 1)));
        false -> al_cons(Xs, K)
    end.

% local
% -spec xa_be_x64_pp_rb_find_site(any(), integer(), any()) -> any().
xa_be_x64_pp_rb_find_site(Xs, Idx, Cm) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            R1 = al_cdr(Xs),
            case ((al_car(Ins) =:= 7) andalso maps:is_key(al_nth(1, Ins), Cm)) of
                true ->
                    Ent = maps:get(al_nth(1, Ins), Cm, nil),
                    S = al_nth(0, Ent),
                    E = al_nth(1, Ent),
                    F = al_nth(4, Ent),
                    case (((Idx < S) orelse (Idx >= E)) andalso
                        al_truthy(xa_be_x64_pp_rb_lead_lbl_p(R1, F)) andalso
                        (not al_truthy(xa_be_x64_pp_rb_lead_lbl_p(R1, al_nth(1, Ins))))) of
                        true -> al_cons(Idx, Ent);
                        false -> xa_be_x64_pp_rb_find_site(R1, al_wrap((Idx + 1)), Cm)
                    end;
                false -> xa_be_x64_pp_rb_find_site(R1, al_wrap((Idx + 1)), Cm)
            end
    end.

% local
% -spec xa_be_x64_pp_rb_apply(any(), integer(), integer(), integer(), integer(), any(), any(), boolean(), integer(), any()) -> any().
xa_be_x64_pp_rb_apply(Xs, Idx, Site, S, E, Lbls, Body, Ft, HasS, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            case (HasS =:= 0) of
                true -> lists:reverse(Acc);
                false -> xa_be_x64_pp_abl_widen_rev(Acc, nil)
            end;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            Hs1 = case ((Op =:= 6) orelse (Op =:= 8)) of
                true -> 1;
                false -> HasS
            end,
            case (Idx =:= Site) of
                true -> Sr = xa_be_x64_pp_rb_skip_aln_cnt(al_cdr(Xs), 0),
                xa_be_x64_pp_rb_apply(
                    al_car(Sr),
                    al_wrap((Idx + al_wrap((1 + al_cdr(Sr))))),
                    Site,
                    S,
                    E,
                    Lbls,
                    Body,
                    Ft,
                    Hs1,
                    xa_rev_prepend(Body, xa_rev_prepend(Lbls, Acc))
                );
                false -> case (Idx =:= S) of
                    true -> xa_be_x64_pp_rb_apply(
                        al_cdr(Xs),
                        al_wrap((Idx + 1)),
                        Site,
                        S,
                        E,
                        Lbls,
                        Body,
                        Ft,
                        Hs1,
                        case al_truthy(Ft) of
                            true -> al_cons([7, al_nth(1, al_car(Lbls))], Acc);
                            false -> Acc
                        end
                    );
                    false -> case ((Idx > S) andalso (Idx < E)) of
                        true -> xa_be_x64_pp_rb_apply(al_cdr(Xs), al_wrap((Idx + 1)), Site, S, E, Lbls, Body, Ft, Hs1, Acc);
                        false -> xa_be_x64_pp_rb_apply(
                            al_cdr(Xs),
                            al_wrap((Idx + 1)),
                            Site,
                            S,
                            E,
                            Lbls,
                            Body,
                            Ft,
                            Hs1,
                            al_cons(Ins, Acc)
                        )
                    end
                end
            end
    end.

% local
% -spec xa_be_x64_pp_rb_rounds(any(), integer()) -> any().
xa_be_x64_pp_rb_rounds(Ir, Rem) ->
    case (Rem =< 0) of
        true -> Ir;
        false ->
            RefM = xa_be_x64_collect_ref_lbls(Ir, #{}),
            Cm = xa_be_x64_pp_rb_scan(Ir, 0, -1, RefM, #{}),
            Hit = case (al_len(Cm) =:= 0) of
                true -> nil;
                false -> xa_be_x64_pp_rb_find_site(Ir, 0, Cm)
            end,
            case (Hit =:= nil orelse Hit =:= []) of
                true -> Ir;
                false ->
                    Ent = al_cdr(Hit),
                    xa_be_x64_pp_rb_rounds(
                        xa_be_x64_pp_rb_apply(
                            Ir,
                            0,
                            al_car(Hit),
                            al_nth(0, Ent),
                            al_nth(1, Ent),
                            al_nth(2, Ent),
                            al_nth(3, Ent),
                            al_nth(5, Ent),
                            0,
                            nil
                        ),
                        al_wrap((Rem - 1))
                    )
            end
    end.

%% R24-5: Non-speculative STLF-breaking forwarding across `store -> cmp/cmov -> store(disjoint) -> shl -> load`
%%   (Variant 1: constant-offset store `[b+o1]` matching `d_ld + 4*(K<<sh) == o1` on the `cmov` arm;
%%    Variant 2: dynamic strided store `[b+(r_tid<<sh)*4+d_ld]` modularly disjoint from `[b+o2]` on the `cmov` arm).
%%   Splits the `cmov` into an inline fast path (forwarding `nb` straight from register, zero STLF & zero `shl`/`sar`
%%   chain) and an out-of-line slow fallback appended past the function's non-fallthrough tail (100% bit-exact!).
% local
% -spec xa_be_x64_pp_csf_flags_dead_p(any(), any()) -> boolean().
xa_be_x64_pp_csf_flags_dead_p(Xs, LtM) ->
    case xa_be_x64_pp_r2_flags_dead_lt_p(Xs, LtM, 16) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(Xs) andalso Xs =/= []) of
                true ->
                    case al_pairp(al_cdr(Xs)) of
                        true ->
                            case (al_car(al_car(Xs)) =:= 263) of
                                true ->
                                    case (al_car(al_car(al_cdr(Xs))) =:= 5) of
                                        true ->
                                            case ((al_nth(1, al_car(al_cdr(Xs))) =:= "b") orelse (al_nth(1, al_car(al_cdr(Xs))) =:= "ae")) of
                                                true ->
                                                    begin
                                                        Tl = maps:get(al_nth(2, al_car(al_cdr(Xs))), LtM, nil),
                                                        case (not (Tl =:= nil orelse Tl =:= [])) of
                                                            true ->
                                                                case al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(al_cdr(al_cdr(Xs)), LtM, 16)) of
                                                                    true ->
                                                                        xa_be_x64_pp_r2_flags_dead_lt_p(Tl, LtM, 16);
                                                                    false -> nil
                                                                end;
                                                            false -> nil
                                                        end
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

% local
% -spec xa_be_x64_pp_csf_last_nft_p(any(), integer()) -> boolean().
xa_be_x64_pp_csf_last_nft_p(Xs, LastOp) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> ((LastOp =:= 7) orelse (LastOp =:= 8) orelse (LastOp =:= 21) orelse (LastOp =:= 60));
        false -> xa_be_x64_pp_csf_last_nft_p(al_cdr(Xs), al_car(al_car(Xs)))
    end.

%% Reject split-frame / shrink-wrapped functions (where `push rbp` appears after any interior label, local branch,
%% or return), while allowing the normal entry stack-guard `(5 "be" "rt_sb_stack_err")` before the main prologue;
%% this guarantees every CSF site and its appended slow stub share one uniform frame state for ELF CFI & Win64 unwind.
% -spec xa_be_x64_pp_csf_frame_split_p(any(), boolean()) -> boolean().
xa_be_x64_pp_csf_frame_split_p(Xs, Seen) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (al_truthy(Seen) andalso (Op =:= 18) andalso (al_nth(1, Ins) =:= 5)) of
                true -> true;
                false -> case ((Op =:= 0) orelse
                    (Op =:= 21) orelse
                    (Op =:= 60) orelse
                    (((Op =:= 5) orelse (Op =:= 6)) andalso al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(2, Ins)))) orelse
                    (((Op =:= 7) orelse (Op =:= 8)) andalso al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins))))) of
                    true -> xa_be_x64_pp_csf_frame_split_p(al_cdr(Xs), true);
                    false -> xa_be_x64_pp_csf_frame_split_p(al_cdr(Xs), Seen)
                end
            end
    end.

% local
% -spec xa_be_x64_pp_csf_fresh_pair(string(), integer(), any(), any()) -> any().
xa_be_x64_pp_csf_fresh_pair(Pfx, K, LtM, RefM) ->
    Ls = (".Lr24cs_" ++ Pfx ++ "_" ++ al_str(K)),
    Lj = (".Lr24cj_" ++ Pfx ++ "_" ++ al_str(K)),
    case (maps:is_key(Ls, LtM) orelse
        maps:is_key(Ls, RefM) orelse
        maps:is_key(Lj, LtM) orelse
        maps:is_key(Lj, RefM)) of
        true -> xa_be_x64_pp_csf_fresh_pair(Pfx, al_wrap((K + 1)), LtM, RefM);
        false -> [Ls, Lj, al_wrap((K + 1))]
    end.

% local
xa_be_x64_pp_csf_upd_shl(Ins, Pshl) ->
    Op = al_car(Ins),
    case ((Op =:= 1) andalso
        (not (al_nth(1, Ins) =:= al_nth(2, Ins))) andalso
        (not (al_nth(1, Ins) =:= 4)) andalso
        (not (al_nth(1, Ins) =:= 5)) andalso
        (not (al_nth(2, Ins) =:= 4)) andalso
        (not (al_nth(2, Ins) =:= 5))) of
        true -> [pend, al_nth(1, Ins), al_nth(2, Ins)];
        false -> case ((Op =:= 34) andalso
            (is_list(Pshl) andalso Pshl =/= []) andalso
            (al_car(Pshl) =:= pend) andalso
            (al_nth(1, Ins) =:= al_nth(1, Pshl)) andalso
            is_number(al_nth(2, Ins)) andalso
            (not is_float(al_nth(2, Ins))) andalso
            (al_nth(2, Ins) >= 1) andalso
            (al_nth(2, Ins) =< 4)) of
            true -> [al_nth(1, Pshl), al_nth(2, Pshl), al_nth(2, Ins)];
            false -> case ((Pshl =:= nil orelse Pshl =:= []) orelse (al_car(Pshl) =:= pend)) of
                true -> nil;
                false -> case ((Op =:= 5) orelse
                    (Op =:= 6) orelse
                    (Op =:= 10) orelse
                    (Op =:= 13) orelse
                    (Op =:= 22) orelse
                    (Op =:= 28) orelse
                    (Op =:= 263) orelse
                    (Op =:= 3) orelse
                    (Op =:= 39) orelse
                    (Op =:= 41) orelse
                    (Op =:= 43) orelse
                    (Op =:= 45) orelse
                    (Op =:= 136)) of
                    true -> Pshl;
                    false -> case (((Op =:= 2) orelse
                            (Op =:= 4) orelse
                            (Op =:= 14) orelse
                            (Op =:= 40) orelse
                            (Op =:= 42) orelse
                            (Op =:= 44) orelse
                            (Op =:= 120) orelse
                            (Op =:= 135) orelse
                            (Op =:= 261)) andalso
                        (not (al_nth(1, Ins) =:= al_nth(0, Pshl))) andalso
                        (not (al_nth(1, Ins) =:= al_nth(1, Pshl)))) of
                        true -> Pshl;
                        false -> nil
                    end
                end
            end
        end
    end.

% local
% -spec xa_be_x64_pp_has_n_p(any(), integer()) -> boolean().
xa_be_x64_pp_has_n_p(Xs, N) ->
    case (N =< 0) of
        true -> true;
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> nil;
            false -> xa_be_x64_pp_has_n_p(al_cdr(Xs), al_wrap((N - 1)))
        end
    end.

% local
% -spec xa_be_x64_pp_csf_v1_try(any(), string(), any(), any(), any(), any(), integer()) -> any().
xa_be_x64_pp_csf_v1_try(Xs, Pfx, LtM, RefM, NoMvRetP, LvCtx, Kid) ->
    case (not al_truthy(xa_be_x64_pp_has_n_p(Xs, 12))) of
        true -> nil;
        false ->
            I0 = al_nth(0, Xs),
            I1 = al_nth(1, Xs),
            I2 = al_nth(2, Xs),
            I3 = al_nth(3, Xs),
            I4 = al_nth(4, Xs),
            I5 = al_nth(5, Xs),
            I6 = al_nth(6, Xs),
            I7 = al_nth(7, Xs),
            I8 = al_nth(8, Xs),
            I9 = al_nth(9, Xs),
            I10 = al_nth(10, Xs),
            I11 = al_nth(11, Xs),
            R12 = al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(Xs)))))))))))),
            case ((al_car(I0) =:= 135) andalso
                ((al_car(I1) =:= 31) orelse (al_car(I1) =:= 32) orelse (al_car(I1) =:= 33)) andalso
                (al_car(I2) =:= 136) andalso
                (al_car(I3) =:= 261) andalso
                (al_car(I4) =:= 120) andalso
                (al_car(I5) =:= 36) andalso
                (al_car(I6) =:= 22) andalso
                (al_car(I7) =:= 4) andalso
                (al_car(I8) =:= 76) andalso
                (al_car(I9) =:= 136) andalso
                (al_car(I10) =:= 34) andalso
                (al_car(I11) =:= 42)) of
                true ->
                    D = al_nth(1, I0),
                    B = al_nth(2, I0),
                    O1 = al_nth(3, I0),
                    M = al_nth(2, I1),
                    R2 = al_nth(1, I4),
                    Idx = al_nth(3, I4),
                    Sh = al_nth(2, I5),
                    Cc = al_nth(1, I8),
                    Tk = al_nth(1, I7),
                    Kv = al_nth(2, I7),
                    O2 = al_nth(2, I9),
                    Vd = al_nth(1, I11),
                    DLd = xa_idx_disp(I11),
                    case ((not (D =:= 4)) andalso
                        (not (D =:= 5)) andalso
                        (not (B =:= 4)) andalso
                        (not (B =:= 5)) andalso
                        (not (Idx =:= 4)) andalso
                        (not (Idx =:= 5)) andalso
                        (not (Idx =:= B)) andalso
                        (not (R2 =:= 4)) andalso
                        (not (R2 =:= 5)) andalso
                        (not (Tk =:= 4)) andalso
                        (not (Tk =:= 5)) andalso
                        (not (Vd =:= 4)) andalso
                        (not (Vd =:= 5)) andalso
                        (not (D =:= B)) andalso
                        (not (D =:= Idx)) andalso
                        (not (R2 =:= B)) andalso
                        (not (R2 =:= Idx)) andalso
                        (not (R2 =:= D)) andalso
                        (not (Tk =:= B)) andalso
                        (not (Tk =:= Idx)) andalso
                        (not (Tk =:= D)) andalso
                        (not (Tk =:= R2)) andalso
                        (not (Vd =:= B)) andalso
                        (not (Vd =:= Idx)) andalso
                        (al_nth(1, I1) =:= D) andalso
                        is_number(M) andalso
                        (not is_float(M)) andalso
                        (M >= 0) andalso
                        (M =< 2147483647) andalso
                        (al_nth(1, I2) =:= B) andalso
                        (al_nth(2, I2) =:= O1) andalso
                        (al_nth(3, I2) =:= D) andalso
                        (al_nth(1, I3) =:= D) andalso
                        (al_nth(2, I3) =:= B) andalso
                        (al_nth(2, I4) =:= B) andalso
                        (al_nth(1, I5) =:= Idx) andalso
                        is_number(Sh) andalso
                        (not is_float(Sh)) andalso
                        (Sh >= 1) andalso
                        (Sh =< 4) andalso
                        (al_nth(1, I6) =:= D) andalso
                        (al_nth(2, I6) =:= R2) andalso
                        is_number(Kv) andalso
                        (not is_float(Kv)) andalso
                        (Kv >= 0) andalso
                        (Kv =< 1048576) andalso
                        al_truthy(xa_be_x64_invertible_cc_p(Cc)) andalso
                        (al_nth(2, I8) =:= Idx) andalso
                        (al_nth(3, I8) =:= Tk) andalso
                        (al_nth(1, I9) =:= B) andalso
                        (al_nth(3, I9) =:= Idx) andalso
                        (O1 >= 0) andalso
                        (O1 =< 1073741824) andalso
                        (O2 >= 0) andalso
                        (O2 =< 1073741824) andalso
                        al_truthy(case (O1 =< O2) of
                            true -> (al_wrap((O2 - O1)) >= 4);
                            false -> (al_wrap((O1 - O2)) >= 4)
                        end) andalso
                        (al_nth(1, I10) =:= Idx) andalso
                        (al_nth(2, I10) =:= Sh) andalso
                        (al_nth(2, I11) =:= B) andalso
                        (al_nth(3, I11) =:= Idx) andalso
                        (DLd >= 0) andalso
                        (DLd =< 1073741824) andalso
                        (al_wrap((DLd + al_wrap((4 * al_wrap((Kv bsl (Sh band 63))))))) =:= O1) andalso
                        al_truthy(xa_be_x64_pp_csf_flags_dead_p(R12, LtM))) of
                        true ->
                            Fm0 = (al_wrap((1 bsl (B band 63))) bor (al_wrap((1 bsl (D band 63))) bor (al_wrap((1 bsl (Idx band 63))) bor (al_wrap((1 bsl (R2 band 63))) bor (al_wrap((1 bsl (Tk band 63))) bor al_wrap((1 bsl (Vd band 63)))))))),
                            Fm1 = case ((not (LvCtx =:= nil orelse LvCtx =:= [])) andalso (al_nth(3, LvCtx) >= 0)) of
                                true -> (Fm0 bor al_wrap((1 bsl (al_nth(3, LvCtx) band 63))));
                                false -> Fm0
                            end,
                            Tr = xa_be_x64_pp_pick_dead_cs([10, 9, 8, 7, 6, 2, 1, 0], Fm1, Xs, LtM, NoMvRetP, LvCtx),
                            case (Tr < 0) of
                                true -> nil;
                                false ->
                                    Fp = xa_be_x64_pp_csf_fresh_pair(Pfx, Kid, LtM, RefM),
                                    Ls = al_nth(0, Fp),
                                    Lj = al_nth(1, Fp),
                                    Nk = al_nth(2, Fp),
                                    Fast = [
                                        [135, Tr, B, O1],
                                        [al_car(I1), Tr, M],
                                        [136, B, O1, Tr],
                                        I3,
                                        I4,
                                        I6,
                                        I7,
                                        [5, xa_be_x64_invert_cc(Cc), Ls],
                                        [136, B, O2, Tk],
                                        [4, Idx, al_wrap((Kv bsl (Sh band 63)))],
                                        [1, Vd, Tr],
                                        [0, Lj]
                                    ],
                                    Slow = [[0, Ls], I5, I9, I10, I11, [7, Lj]],
                                    [Fast, Slow, R12, Nk]
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

% local
% -spec xa_be_x64_pp_csf_v2_try(any(), string(), any(), any(), any(), any(), any(), integer()) -> any().
xa_be_x64_pp_csf_v2_try(Xs, Pfx, Pshl, LtM, RefM, NoMvRetP, LvCtx, Kid) ->
    case ((Pshl =:= nil orelse Pshl =:= []) orelse (not al_truthy(xa_be_x64_pp_has_n_p(Xs, 11)))) of
        true -> nil;
        false ->
            I0 = al_nth(0, Xs),
            I1 = al_nth(1, Xs),
            I2 = al_nth(2, Xs),
            I3 = al_nth(3, Xs),
            I4 = al_nth(4, Xs),
            I5 = al_nth(5, Xs),
            I6 = al_nth(6, Xs),
            I7 = al_nth(7, Xs),
            I8 = al_nth(8, Xs),
            I9 = al_nth(9, Xs),
            I10 = al_nth(10, Xs),
            R11 = al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(Xs))))))))))),
            case ((al_car(I0) =:= 42) andalso
                ((al_car(I1) =:= 31) orelse (al_car(I1) =:= 32) orelse (al_car(I1) =:= 33)) andalso
                (al_car(I2) =:= 43) andalso
                (al_car(I3) =:= 120) andalso
                (al_car(I4) =:= 120) andalso
                (al_car(I5) =:= 22) andalso
                (al_car(I6) =:= 1) andalso
                (al_car(I7) =:= 76) andalso
                (al_car(I8) =:= 136) andalso
                (al_car(I9) =:= 34) andalso
                (al_car(I10) =:= 42)) of
                true ->
                    D = al_nth(1, I0),
                    B = al_nth(2, I0),
                    Rtb = al_nth(3, I0),
                    DLd = xa_idx_disp(I0),
                    M = al_nth(2, I1),
                    R1 = al_nth(1, I3),
                    R2 = al_nth(1, I4),
                    Idx = al_nth(3, I4),
                    Rcur = al_nth(2, I6),
                    Cc = al_nth(1, I7),
                    Rtid = al_nth(3, I7),
                    O2 = al_nth(2, I8),
                    Sh = al_nth(2, I9),
                    Vd = al_nth(1, I10),
                    S = al_wrap((4 bsl (Sh band 63))),
                    RemM = (al_wrap((DLd - O2)) band al_wrap((S - 1))),
                    NeedT = ((D =:= R1) orelse (D =:= R2)),
                    case ((Rtb =:= al_nth(0, Pshl)) andalso
                        (Rtid =:= al_nth(1, Pshl)) andalso
                        (Sh =:= al_nth(2, Pshl)) andalso
                        (not (D =:= 4)) andalso
                        (not (D =:= 5)) andalso
                        (not (B =:= 4)) andalso
                        (not (B =:= 5)) andalso
                        (not (Idx =:= 4)) andalso
                        (not (Idx =:= 5)) andalso
                        (not (Idx =:= B)) andalso
                        (not (Vd =:= 4)) andalso
                        (not (Vd =:= 5)) andalso
                        (not (R1 =:= 4)) andalso
                        (not (R1 =:= 5)) andalso
                        (not (R2 =:= 4)) andalso
                        (not (R2 =:= 5)) andalso
                        (not (Rcur =:= 4)) andalso
                        (not (Rcur =:= 5)) andalso
                        (not (D =:= B)) andalso
                        (not (D =:= Rtb)) andalso
                        (not (D =:= Idx)) andalso
                        (not (D =:= Rcur)) andalso
                        (not (D =:= Rtid)) andalso
                        (not (Rtid =:= R1)) andalso
                        (not (Rtid =:= R2)) andalso
                        (not (Rtid =:= B)) andalso
                        (not (Rtid =:= Idx)) andalso
                        (not (Rcur =:= R1)) andalso
                        (not (Rcur =:= R2)) andalso
                        (not (Rcur =:= B)) andalso
                        (not (Rcur =:= Idx)) andalso
                        (not (R1 =:= R2)) andalso
                        (not (R1 =:= B)) andalso
                        (not (R2 =:= B)) andalso
                        (not (Vd =:= B)) andalso
                        (not (Vd =:= Idx)) andalso
                        (al_nth(1, I1) =:= D) andalso
                        is_number(M) andalso
                        (not is_float(M)) andalso
                        (M >= 0) andalso
                        (M =< 2147483647) andalso
                        (al_nth(1, I2) =:= B) andalso
                        (al_nth(2, I2) =:= Rtb) andalso
                        (al_nth(3, I2) =:= D) andalso
                        (xa_idx_disp(I2) =:= DLd) andalso
                        (al_nth(2, I3) =:= B) andalso
                        (al_nth(3, I3) =:= Rtb) andalso
                        (al_nth(2, I4) =:= B) andalso
                        (al_nth(1, I5) =:= R1) andalso
                        (al_nth(2, I5) =:= R2) andalso
                        (al_nth(1, I6) =:= Idx) andalso
                        al_truthy(xa_be_x64_invertible_cc_p(Cc)) andalso
                        (al_nth(2, I7) =:= Idx) andalso
                        (al_nth(1, I8) =:= B) andalso
                        (al_nth(3, I8) =:= Idx) andalso
                        (al_nth(1, I9) =:= Idx) andalso
                        (al_nth(2, I10) =:= B) andalso
                        (al_nth(3, I10) =:= Idx) andalso
                        (xa_idx_disp(I10) =:= DLd) andalso
                        (DLd >= 0) andalso
                        (DLd =< 1073741824) andalso
                        (O2 >= 0) andalso
                        (O2 =< 1073741824) andalso
                        (S >= 8) andalso
                        (RemM >= 4) andalso
                        (RemM =< al_wrap((S - 4))) andalso
                        al_truthy(xa_be_x64_pp_csf_flags_dead_p(R11, LtM))) of
                        true ->
                            Fm0 = (al_wrap((1 bsl (B band 63))) bor (al_wrap((1 bsl (D band 63))) bor (al_wrap((1 bsl (Rtb band 63))) bor (al_wrap((1 bsl (Idx band 63))) bor (al_wrap((1 bsl (R1 band 63))) bor (al_wrap((1 bsl (R2 band 63))) bor (al_wrap((1 bsl (Rcur band 63))) bor (al_wrap((1 bsl (Rtid band 63))) bor al_wrap((1 bsl (Vd band 63))))))))))),
                            Fm1 = case ((not (LvCtx =:= nil orelse LvCtx =:= [])) andalso (al_nth(3, LvCtx) >= 0)) of
                                true -> (Fm0 bor al_wrap((1 bsl (al_nth(3, LvCtx) band 63))));
                                false -> Fm0
                            end,
                            Tr = case (not al_truthy(NeedT)) of
                                true -> D;
                                false -> xa_be_x64_pp_pick_dead_cs([11, 10, 9, 8, 7, 6, 2, 1, 0], Fm1, Xs, LtM, NoMvRetP, LvCtx)
                            end,
                            case (Tr < 0) of
                                true -> nil;
                                false ->
                                    Fp = xa_be_x64_pp_csf_fresh_pair(Pfx, Kid, LtM, RefM),
                                    Ls = al_nth(0, Fp),
                                    Lj = al_nth(1, Fp),
                                    Nk = al_nth(2, Fp),
                                    Ni0 = case al_truthy(NeedT) of
                                        true -> [42, Tr, B, Rtb, DLd];
                                        false -> I0
                                    end,
                                    Ni1 = case al_truthy(NeedT) of
                                        true -> [al_car(I1), Tr, M];
                                        false -> I1
                                    end,
                                    Ni2 = case al_truthy(NeedT) of
                                        true ->
                                            case (xa_list_len(I2) =:= 5) of
                                                true -> [43, B, Rtb, Tr, al_nth(4, I2)];
                                                false -> [43, B, Rtb, Tr]
                                            end;
                                        false -> I2
                                    end,
                                    SetIdx = case ((not (Rtb =:= R1)) andalso (not (Rtb =:= R2))) of
                                        true ->
                                            case (Idx =:= Rtb) of
                                                true -> nil;
                                                false -> [[1, Idx, Rtb]]
                                            end;
                                        false -> [[1, Idx, Rtid], [34, Idx, Sh]]
                                    end,
                                    MvVd = case (Vd =:= Tr) of
                                        true -> [[0, Lj]];
                                        false -> [[1, Vd, Tr], [0, Lj]]
                                    end,
                                    Fast = xa_append_fast(
                                        [Ni0, Ni1, Ni2, I3, I4, I5, [5, xa_be_x64_invert_cc(Cc), Ls], [136, B, O2, Rtid]],
                                        xa_append_fast(SetIdx, MvVd)
                                    ),
                                    Slow = [[0, Ls], I6, I8, I9, I10, [7, Lj]],
                                    [Fast, Slow, R11, Nk]
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

% local
% -spec xa_be_x64_pp_csf_rw(any(), string(), any(), any(), any(), any(), any(), integer(), integer(), any(), any()) -> any().
xa_be_x64_pp_csf_rw(Xs, Pfx, Pshl, LtM, RefM, NoMvRetP, LvCtx, Kid, HasS, Acc, Stubs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            case (Stubs =:= nil orelse Stubs =:= []) of
                true -> nil;
                false ->
                    RevAll = xa_rev_prepend(lists:reverse(Stubs), Acc),
                    case (HasS =:= 0) of
                        true -> lists:reverse(RevAll);
                        false -> xa_be_x64_pp_abl_widen_rev(RevAll, nil)
                    end
            end;
        false ->
            Ins = al_car(Xs),
            R1 = al_cdr(Xs),
            Op = al_car(Ins),
            Hs1 = case ((Op =:= 6) orelse (Op =:= 8)) of
                true -> 1;
                false -> HasS
            end,
            H1 = case (Op =:= 135) of
                true -> xa_be_x64_pp_csf_v1_try(Xs, Pfx, LtM, RefM, NoMvRetP, LvCtx, Kid);
                false -> nil
            end,
            H2 = case ((H1 =:= nil orelse H1 =:= []) andalso
                (Op =:= 42) andalso
                (is_list(Pshl) andalso Pshl =/= []) andalso
                (not (al_car(Pshl) =:= pend))) of
                true -> xa_be_x64_pp_csf_v2_try(Xs, Pfx, Pshl, LtM, RefM, NoMvRetP, LvCtx, Kid);
                false -> nil
            end,
            Hit = case (H1 =:= nil orelse H1 =:= []) of
                true -> H2;
                false -> H1
            end,
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true ->
                    xa_be_x64_pp_csf_rw(
                        al_nth(2, Hit),
                        Pfx,
                        nil,
                        LtM,
                        RefM,
                        NoMvRetP,
                        LvCtx,
                        al_nth(3, Hit),
                        Hs1,
                        xa_rev_prepend(al_nth(0, Hit), Acc),
                        xa_rev_prepend(al_nth(1, Hit), Stubs)
                    );
                false ->
                    xa_be_x64_pp_csf_rw(
                        R1,
                        Pfx,
                        xa_be_x64_pp_csf_upd_shl(Ins, Pshl),
                        LtM,
                        RefM,
                        NoMvRetP,
                        LvCtx,
                        Kid,
                        Hs1,
                        al_cons(Ins, Acc),
                        Stubs
                    )
            end
    end.

xa_be_x64_pp_cmov_stlf_fwd(Ir, NoMvRetP, LvCtx) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse
        al_truthy(xa_be_x64_pp_has_indirect_lbl_p(Ir)) orelse
        (not al_truthy(xa_be_x64_pp_csf_last_nft_p(Ir, -1))) orelse
        al_truthy(xa_be_x64_pp_csf_frame_split_p(al_cdr(Ir), nil))) of
        true -> Ir;
        false ->
            Pfx = case ((al_car(al_car(Ir)) =:= 0) andalso is_list(al_nth(1, al_car(Ir)))) of
                true -> al_nth(1, al_car(Ir));
                false -> "fn"
            end,
            LtM = xa_be_x64_pp_dm120_lbl_map(Ir, #{}),
            RefM = xa_be_x64_collect_ref_lbls(Ir, #{}),
            R = xa_be_x64_pp_csf_rw(Ir, Pfx, nil, LtM, RefM, NoMvRetP, LvCtx, 0, 0, nil, nil),
            case (R =:= nil orelse R =:= []) of
                true -> Ir;
                false -> R
            end
    end.

xa_be_x64_pp_reloc_bridge(Ir) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse al_truthy(xa_be_x64_pp_has_indirect_lbl_p(Ir))) of
        true -> Ir;
        false -> xa_be_x64_pp_rb_rounds(Ir, 4)
    end.

% local
xa_be_x64_pp_demote_movsxd_rx32_ex(Ir0, NoMvRetP, LvCtx) ->
    LtM = xa_be_x64_pp_dm120_lbl_map(Ir0, #{}),
    xa_be_x64_pp_dm120_rw(
        Ir0,
        LtM,
        xa_be_x64_collect_ref_lbls(Ir0, #{}),
        xa_be_x64_pp_has_indirect_lbl_p(Ir0),
        NoMvRetP,
        LvCtx,
        nil
    ).

xa_be_x64_pp_demote_movsxd_rx32(Ir, NoMvRetP) ->
    xa_be_x64_pp_demote_movsxd_rx32_ex(xa_be_x64_pp_inv_br_rw(Ir, nil), NoMvRetP, nil).

%% General-purpose 1-test dispatch block jump-threading (`xa-be-x64-pp-thread-cmp-jmp`):
%% When local label `(0 H)` is immediately `(cmp/test ins) (5 cc T) (7 F)` (`T != H`, `F != H`),
%% replace unconditional `(7 H)` jumps with `(cmp/test ins) (5 cc T) (7 F)` (up to 32 sites per fn),
%% eliminating the extra unconditional taken branch on every loop backedge (100% semantically identical!).
% local
xa_be_x64_pp_tcj_scan(Xs, M) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse
        al_null(al_cdr(Xs)) orelse
        al_null(al_cdr(al_cdr(Xs))) orelse
        al_null(al_cdr(al_cdr(al_cdr(Xs))))) of
        true -> M;
        false ->
            I0 = al_car(Xs),
            I1 = al_car(al_cdr(Xs)),
            I2 = al_nth(2, Xs),
            I3 = al_nth(3, Xs),
            case ((al_car(I0) =:= 0) andalso
                al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, I0))) andalso
                ((al_car(I1) =:= 10) orelse
                    (al_car(I1) =:= 22) orelse
                    (al_car(I1) =:= 28) orelse
                    (al_car(I1) =:= 263)) andalso
                (al_car(I2) =:= 5) andalso
                (al_car(I3) =:= 7) andalso
                (not (al_nth(2, I2) =:= al_nth(1, I0))) andalso
                (not (al_nth(1, I3) =:= al_nth(1, I0)))) of
                true -> xa_be_x64_pp_tcj_scan(al_cdr(Xs), al_put(M, al_nth(1, I0), [I1, I2, I3]));
                false -> xa_be_x64_pp_tcj_scan(al_cdr(Xs), M)
            end
    end.

% local
% -spec xa_be_x64_pp_tcj_rw(any(), any(), integer(), any()) -> any().
xa_be_x64_pp_tcj_rw(Xs, M, Rem, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Rem > 0) andalso (Op =:= 7) andalso maps:is_key(al_nth(1, Ins), M)) of
                true ->
                    Tri = maps:get(al_nth(1, Ins), M, nil),
                    xa_be_x64_pp_tcj_rw(
                        al_cdr(Xs),
                        M,
                        al_wrap((Rem - 1)),
                        [al_nth(2, Tri) | [al_nth(1, Tri) | al_cons(al_nth(0, Tri), Acc)]]
                    );
                false -> xa_be_x64_pp_tcj_rw(al_cdr(Xs), M, Rem, al_cons(Ins, Acc))
            end
    end.

xa_be_x64_pp_thread_cmp_jmp(Ir) ->
    M = xa_be_x64_pp_tcj_scan(Ir, #{}),
    case (al_len(M) =:= 0) of
        true -> Ir;
        false -> xa_be_x64_pp_tcj_rw(Ir, M, 32, nil)
    end.

%% General-purpose backward-branch loop alignment (`xa-be-x64-pp-align-back-loops`):
%% Insert `.p2align 4` (`(51)`) immediately before any local label `L` targeted by a backward conditional
%% branch `(5 cc L)` when the preceding instruction is an unconditional non-fallthrough transfer (`7`/`8`/`21`/`60`),
%% so rotated bottom-tested hot loops align cleanly to 16-byte fetch boundaries with ZERO dynamically executed NOPs!
% -spec xa_be_x64_pp_abl_scan(any(), integer(), any(), any()) -> any().
xa_be_x64_pp_abl_scan(Xs, Idx, PosM, BackM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> BackM;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 0) andalso al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins)))) of
                true -> xa_be_x64_pp_abl_scan(al_cdr(Xs), al_wrap((Idx + 1)), al_put(PosM, al_nth(1, Ins), Idx), BackM);
                false -> case (((Op =:= 5) orelse (Op =:= 6)) andalso maps:is_key(al_nth(2, Ins), PosM)) of
                    true -> xa_be_x64_pp_abl_scan(al_cdr(Xs), al_wrap((Idx + 1)), PosM, al_put(BackM, al_nth(2, Ins), true));
                    false -> xa_be_x64_pp_abl_scan(al_cdr(Xs), al_wrap((Idx + 1)), PosM, BackM)
                end
            end
    end.

% local
xa_be_x64_pp_abl_widen_rev(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            xa_be_x64_pp_abl_widen_rev(
                al_cdr(Xs),
                al_cons(case (Op =:= 6) of
                    true -> [5, al_nth(1, Ins), al_nth(2, Ins)];
                    false -> case (Op =:= 8) of
                        true -> [7, al_nth(1, Ins)];
                        false -> Ins
                    end
                end, Acc)
            )
    end.

% local
% -spec xa_be_x64_pp_abl_rw(any(), any(), integer(), integer(), integer(), any(), any()) -> any().
xa_be_x64_pp_abl_rw(Xs, BackM, PrevOp, Chg, HasS, TightAln, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            case (Chg =:= 0) of
                true -> nil;
                false -> case (HasS =:= 0) of
                    true -> lists:reverse(Acc);
                    false -> xa_be_x64_pp_abl_widen_rev(Acc, nil)
                end
            end;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            Hs1 = case ((Op =:= 6) orelse (Op =:= 8)) of
                true -> 1;
                false -> HasS
            end,
            case ((Op =:= 0) andalso
                maps:is_key(al_nth(1, Ins), BackM) andalso
                ((PrevOp =:= 7) orelse (PrevOp =:= 8) orelse (PrevOp =:= 21) orelse (PrevOp =:= 60))) of
                true -> Aln = case al_truthy(xa_be_x64_pp_tight_loop_p(al_nth(1, Ins), al_cdr(Xs), 42)) of
                    true -> TightAln;
                    false -> [51]
                end,
                xa_be_x64_pp_abl_rw(al_cdr(Xs), BackM, 0, 1, Hs1, TightAln, [Ins | al_cons(Aln, Acc)]);
                false -> case ((Op =:= 0) andalso
                    maps:is_key(al_nth(1, Ins), BackM) andalso
                    ((PrevOp =:= 51) orelse ((al_car(TightAln) =:= 267) andalso (PrevOp =:= 191))) andalso
                    (is_list(Acc) andalso Acc =/= []) andalso
                    al_pairp(al_cdr(Acc)) andalso
                    al_truthy(begin
                        Pop = al_car(al_car(al_cdr(Acc))),
                        ((Pop =:= 7) orelse (Pop =:= 8) orelse (Pop =:= 21) orelse (Pop =:= 60))
                    end) andalso
                    al_truthy(xa_be_x64_pp_tight_loop_p(al_nth(1, Ins), al_cdr(Xs), 42))) of
                    true -> xa_be_x64_pp_abl_rw(al_cdr(Xs), BackM, 0, 1, Hs1, TightAln, [Ins | al_cons(TightAln, al_cdr(Acc))]);
                    false -> xa_be_x64_pp_abl_rw(al_cdr(Xs), BackM, Op, Chg, Hs1, TightAln, al_cons(Ins, Acc))
                end
            end
    end.

xa_be_x64_pp_align_back_loops_ex(Ir, Align64P) ->
    Bm = xa_be_x64_pp_abl_scan(Ir, 0, #{}, #{}),
    case (al_len(Bm) =:= 0) of
        true -> Ir;
        false ->
            R = xa_be_x64_pp_abl_rw(
                Ir,
                Bm,
                -1,
                0,
                0,
                case al_truthy(Align64P) of
                    true -> [267];
                    false -> [191]
                end,
                nil
            ),
            case (R =:= nil orelse R =:= []) of
                true -> Ir;
                false -> R
            end
    end.

xa_be_x64_pp_align_back_loops(Ir) ->
    xa_be_x64_pp_align_back_loops_ex(Ir, nil).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

