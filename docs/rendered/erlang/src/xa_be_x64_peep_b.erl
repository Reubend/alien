% [Alien pure view (erlang) | 177 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_x64_peep_arm_11_12/14, xa_be_x64_peep_run/9, xa_be_x64_fn_has_jtbl_or_fp_p/5, xa_be_x64_blk_has_fp_get_p/3, xa_be_x64_peep_collect_data_lbls/3, xa_be_x64_collect_blk_arities/5, xa_be_x64_collect_fn_arities/5, xa_be_x64_parcopy_fpo/1, xa_be_x64_resolve_parcopy_fr/2, xa_be_x64_pp_ext_pass/1, xa_be_x64_framed_raw_opt/2, xa_be_x64_lv_fold_add_sib/4, xa_be_x64_lv_fold_shl_add/4, xa_be_x64_lv_fold_leasib/3, xa_be_x64_lv_shl_cmp_chain/9, xa_be_x64_peep_cold_clobs/3, xa_be_x64_peep_kill_mask/3, xa_be_x64_trap_call_only_p/1, xa_be_x64_peep_keep_call_trap/2, xa_be_x64_avx_v256_bin/4, xa_be_x64_avx_sc_bin/3, xa_be_x64_avx_v256_bcast/3, xa_be_x64_avx_v256_bcast_imm/4, xa_be_x64_avx_aff_half/1, xa_be_x64_avx_step2/5, xa_be_x64_avx_scale_y/3, xa_be_x64_avx_fn_ok_p/4, xa_be_x64_avx_match_latch/2, xa_be_x64_avx_aff_comb/3, xa_be_x64_avx_analyze/2, xa_be_x64_lf_count_refs/3, xa_be_x64_lf_analyze/5, xa_be_x64_chk_avx2_int_ok/2, xa_be_x64_st_analyze_x/9, xa_be_x64_st_analyze/6]).

%% `(11 d k)` / `(12 d k)` add-ri/sub-ri arm.
xa_be_x64_peep_arm_11_12(Ins, Op, R1, RefM, SafeSlotMin, HasJtblP, CopyM, AndM, SlotM, ConstM, LastFlags, BackM, EdgeCm, Acc) ->
    D = al_car(al_cdr(Ins)),
    DRoot = case ((CopyM =:= nil orelse CopyM =:= []) orelse (D =:= 4) orelse (D =:= 5)) of
        true -> D;
        false -> xa_be_x64_peep_copy_root(D, CopyM, 4)
    end,
    Disp0 = case (Op =:= 11) of
        true -> al_nth(2, Ins);
        false -> al_wrap((0 - al_nth(2, Ins)))
    end,
    case ((not (D =:= 4)) andalso
        (not (D =:= 5)) andalso
        (is_list(R1) andalso R1 =/= []) andalso
        ((al_car(al_car(R1)) =:= 11) orelse (al_car(al_car(R1)) =:= 12)) andalso
        (al_nth(1, al_car(R1)) =:= D) andalso
        al_truthy(begin
            Op1 = al_car(al_car(R1)),
            D2 = case (Op1 =:= 11) of
                true -> al_nth(2, al_car(R1));
                false -> al_wrap((0 - al_nth(2, al_car(R1))))
            end,
            Delta = al_wrap((Disp0 + D2)),
            case (Delta >= -2147483647) of
                true ->
                    case (Delta =< 2147483647) of
                        true ->
                            xa_be_x64_peep_flags_dead_next_p(al_cdr(R1), al_cdr(RefM), 8);
                        false -> nil
                    end;
                false -> nil
            end
        end)) of
        true -> Op1_1 = al_car(al_car(R1)),
        D2_1 = case (Op1_1 =:= 11) of
            true -> al_nth(2, al_car(R1));
            false -> al_wrap((0 - al_nth(2, al_car(R1))))
        end,
        Delta_1 = al_wrap((Disp0 + D2_1)),
        case (Delta_1 =:= 0) of
            true ->
                xa_be_x64_peep_run_ex(
                    al_cdr(R1),
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    SlotM,
                    ConstM,
                    nil,
                    BackM,
                    EdgeCm,
                    Acc
                );
            false ->
                Folded = case (Delta_1 > 0) of
                    true -> [11, D, Delta_1];
                    false -> [12, D, al_wrap((0 - Delta_1))]
                end,
                xa_be_x64_peep_run_ex(
                    al_cons(Folded, al_cdr(R1)),
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    SlotM,
                    ConstM,
                    nil,
                    BackM,
                    EdgeCm,
                    Acc
                )
        end;
        false -> case ((not (DRoot =:= D)) andalso
            (not (DRoot =:= 4)) andalso
            (not (DRoot =:= 5)) andalso
            (not (Disp0 =:= 0)) andalso
            al_truthy(xa_be_x64_i32_fits(Disp0)) andalso
            al_truthy(xa_be_x64_peep_flags_dead_next_p(R1, al_cdr(RefM), 8))) of
            true -> CmPost = case (CopyM =:= nil orelse CopyM =:= []) of
                true -> nil;
                false -> xa_be_x64_peep_al_del_copy(D, CopyM, nil)
            end,
            xa_be_x64_peep_run_ex(
                al_cons([14, D, DRoot, Disp0], R1),
                RefM,
                SafeSlotMin,
                HasJtblP,
                CmPost,
                AndM,
                SlotM,
                ConstM,
                LastFlags,
                BackM,
                EdgeCm,
                Acc
            );
            false -> Cm1 = case (CopyM =:= nil orelse CopyM =:= []) of
                true -> nil;
                false -> xa_be_x64_peep_al_del_copy(D, CopyM, nil)
            end,
            Am1 = case (AndM =:= nil orelse AndM =:= []) of
                true -> nil;
                false -> xa_be_x64_peep_al_del_and(D, AndM, nil)
            end,
            Sm1 = xa_be_x64_peep_al_xfer_slot_reg(D, CopyM, SlotM),
            Km1 = case (ConstM =:= nil orelse ConstM =:= []) of
                true -> nil;
                false -> xa_be_x64_peep_al_del_const(D, ConstM, nil)
            end,
            xa_be_x64_peep_run_ex(
                R1,
                RefM,
                SafeSlotMin,
                HasJtblP,
                Cm1,
                Am1,
                Sm1,
                Km1,
                nil,
                BackM,
                EdgeCm,
                al_cons(Ins, Acc)
            )
        end
    end.

%% Backwards-compatible 9-argument entry point for direct selftests and callers without an initial `const-m`.
xa_be_x64_peep_run(Xs, RefM, SafeSlotMin, HasJtblP, CopyM, AndM, SlotM, LastFlags, Acc) ->
    xa_be_x64_peep_run_ex(
        Xs,
        RefM,
        SafeSlotMin,
        HasJtblP,
        CopyM,
        AndM,
        SlotM,
        nil,
        LastFlags,
        nil,
        nil,
        Acc
    ).

%% Scan all blocks of an AIR function and return `(has-switch-p . has-fp-get-p)` for peephole safety bounds.
xa_be_x64_fn_has_jtbl_or_fp_p(Blks, I, N, HasSw, HasFp) ->
    case (I >= N) of
        true -> al_cons(HasSw, HasFp);
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            Tm = xa_air_blk_term(Blk),
            Sw1 = case HasSw of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "switch"))
            end,
            Fp1 = case HasFp of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_be_x64_blk_has_fp_get_p(xa_air_blk_insts(Blk), 0, xa_air_v_ninsts(xa_air_blk_insts(Blk)))
            end,
            xa_be_x64_fn_has_jtbl_or_fp_p(Blks, al_wrap((I + 1)), N, Sw1, Fp1)
    end.

%% Return true if any instruction in a block is `l.fp.get`, which may alias stack slots via raw frame pointers.
xa_be_x64_blk_has_fp_get_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            Op = xa_air_inst_op(xa_air_v_inst_at(Insts, I)),
            ((Op =:= 'l.fp.get') orelse (Op =:= "l.fp.get"))
        end) of
            true -> true;
            false -> xa_be_x64_blk_has_fp_get_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% Collect `(47 lbl)` data-table relocation labels appended between `d-old` and `d-new` into `ref-m`.
xa_be_x64_peep_collect_data_lbls(DNew, DOld, RefM) ->
    case ((DNew =:= nil orelse DNew =:= []) orelse (DNew =:= DOld)) of
        true -> RefM;
        false ->
            It = al_car(DNew),
            case ((is_list(It) andalso It =/= []) andalso (al_car(It) =:= 47)) of
                true ->
                    L = al_nth(1, It),
                    xa_be_x64_peep_collect_data_lbls(
                        al_cdr(DNew),
                        DOld,
                        case maps:is_key(L, RefM) of
                            true -> RefM;
                            false -> al_put(RefM, L, true)
                        end
                    );
                false -> xa_be_x64_peep_collect_data_lbls(al_cdr(DNew), DOld, RefM)
            end
    end.

%% Scan a block's instructions for direct user calls and record `flbl -> declared-arity` (0..5) in `m`.
xa_be_x64_collect_blk_arities(Insts, I, N, FnLblMap, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> case is_atom(Op0) of
                    true -> al_str(Op0);
                    false -> al_str(Op0)
                end
            end,
            case ((al_len(Op) > 0) andalso
                (al_at(Op, 0) =:= 99) andalso
                ((Op =:= "call") orelse (Op =:= "call.u"))) of
                true ->
                    Cname = xa_air_v_callee_name(xa_air_inst_args(Ins)),
                    H = case ((Cname =:= nil orelse Cname =:= []) orelse (FnLblMap =:= nil orelse FnLblMap =:= [])) of
                        true -> nil;
                        false -> maps:get(Cname, FnLblMap, nil)
                    end,
                    case ((not (H =:= nil orelse H =:= [])) andalso
                        is_number(al_nth(2, H)) andalso
                        (al_nth(2, H) >= 0) andalso
                        (al_nth(2, H) =< 5)) of
                        true ->
                            xa_be_x64_collect_blk_arities(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                FnLblMap,
                                al_put(M, al_nth(0, H), al_nth(2, H))
                            );
                        false -> xa_be_x64_collect_blk_arities(Insts, al_wrap((I + 1)), N, FnLblMap, M)
                    end;
                false -> xa_be_x64_collect_blk_arities(Insts, al_wrap((I + 1)), N, FnLblMap, M)
            end
    end.

%% Collect declared fixed arities (0..5) of direct user callees/tailcallees referenced by one function.
xa_be_x64_collect_fn_arities(Blks, I, N, FnLblMap, M) ->
    case ((I >= N) orelse (FnLblMap =:= nil orelse FnLblMap =:= [])) of
        true -> M;
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            Insts = xa_air_blk_insts(Blk),
            M1 = xa_be_x64_collect_blk_arities(Insts, 0, xa_air_v_ninsts(Insts), FnLblMap, M),
            Tm = xa_air_blk_term(Blk),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> xa_be_x64_collect_fn_arities(Blks, al_wrap((I + 1)), N, FnLblMap, M1);
                false ->
                    Top0 = xa_air_term_op(Tm),
                    Top = case is_list(Top0) of
                        true -> Top0;
                        false -> case is_atom(Top0) of
                            true -> al_str(Top0);
                            false -> al_str(Top0)
                        end
                    end,
                    case ((al_len(Top) > 0) andalso
                        (al_at(Top, 0) =:= 116) andalso
                        ((Top =:= "tailcall") orelse (Top =:= "tailcall.u"))) of
                        true ->
                            Cname = xa_air_v_callee_name(xa_air_term_args(Tm)),
                            H = case (Cname =:= nil orelse Cname =:= []) of
                                true -> nil;
                                false -> maps:get(Cname, FnLblMap, nil)
                            end,
                            case ((not (H =:= nil orelse H =:= [])) andalso
                                is_number(al_nth(2, H)) andalso
                                (al_nth(2, H) >= 0) andalso
                                (al_nth(2, H) =< 5)) of
                                true ->
                                    xa_be_x64_collect_fn_arities(
                                        Blks,
                                        al_wrap((I + 1)),
                                        N,
                                        FnLblMap,
                                        al_put(M1, al_nth(0, H), al_nth(2, H))
                                    );
                                false -> xa_be_x64_collect_fn_arities(Blks, al_wrap((I + 1)), N, FnLblMap, M1)
                            end;
                        false -> xa_be_x64_collect_fn_arities(Blks, al_wrap((I + 1)), N, FnLblMap, M1)
                    end
            end
    end.

%% Frame facts `fr` for xa-air-ra-resolve-parcopy-fp: nil when the function has SIMD values (their 16-byte XMM moves
%% go through the frame scratch), else `(list "xmm15")` when the RA target reserves the free FP scratch `xmm15` (SysV
%% and Android x86-64), or `(list nil)` (Win64, where `xmm15` is callee-saved and only `r11` may break FP cycles).
xa_be_x64_parcopy_fpo(Fr) ->
    case al_truthy(xa_be_x64_fr_has_simd(Fr)) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_xmm_free_p(Fr, 15)) of
            true -> ["xmm15"];
            false -> [nil]
        end
    end.

%% Resolve x86-64 parallel-copy `pairs` using `fr`'s register scratch facts so cycles avoid frame scratch slots.
xa_be_x64_resolve_parcopy_fr(Pairs, Fr) ->
    xa_air_ra_resolve_parcopy_fp(Pairs, "r11", xa_be_x64_parcopy_fpo(Fr)).

%% Count all references (branches, jumps, calls, RIP-relative loads/stores, jump-table `.quad`) to each label.
% local
xa_be_x64_ext_lbl_refs(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 5) orelse (Op =:= 6) orelse (Op =:= 15) orelse (Op =:= 16) orelse (Op =:= 180)) of
                true -> L = al_nth(2, Ins),
                xa_be_x64_ext_lbl_refs(
                    al_cdr(Xs),
                    al_put(M, L, al_wrap((case maps:is_key(L, M) of
                        true -> maps:get(L, M, nil);
                        false -> 0
                    end + 1)))
                );
                false -> case ((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 9) orelse (Op =:= 17) orelse (Op =:= 47)) of
                    true -> L_1 = al_nth(1, Ins),
                    xa_be_x64_ext_lbl_refs(
                        al_cdr(Xs),
                        al_put(M, L_1, al_wrap((case maps:is_key(L_1, M) of
                            true -> maps:get(L_1, M, nil);
                            false -> 0
                        end + 1)))
                    );
                    false -> xa_be_x64_ext_lbl_refs(al_cdr(Xs), M)
                end
            end
    end.

%% True when `xs` contains an indirect register jump (`op 60` `jmp-r`), so CFG/label passes fail closed.
% local
xa_be_x64_ext_has_indirect_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Xs)) =:= 60) of
            true -> true;
            false -> xa_be_x64_ext_has_indirect_p(al_cdr(Xs))
        end
    end.

%% Convert unsigned 16-bit constant `k` (`0..65535`) to its sign-extended 64-bit value.
% local
xa_be_x64_ext_sext16(K) ->
    case (K >= 32768) of
        true -> (K - 65536);
        false -> K
    end.

%% True when `ins` is a straight-line op that neither reads nor writes GPR `r` (safe inside a u16-skip prefix).
% local
xa_be_x64_ext_indep_ins_p(Ins, R) ->
    Op = al_car(Ins),
    case ((Op =:= 51) orelse (Op =:= 191)) of
        true -> true;
        false -> case ((Op =:= 1) orelse
            (Op =:= 2) orelse
            (Op =:= 14) orelse
            (Op =:= 22) orelse
            (Op =:= 26) orelse
            (Op =:= 28) orelse
            (Op =:= 38) orelse
            (Op =:= 135) orelse
            (Op =:= 143) orelse
            (Op =:= 245) orelse
            (Op =:= 261) orelse
            (Op =:= 263)) of
            true -> ((not (al_car(al_cdr(Ins)) =:= R)) andalso (not (al_nth(2, Ins) =:= R)));
            false -> case ((Op =:= 4) orelse (Op =:= 10) orelse (Op =:= 31) orelse (Op =:= 141)) of
                true -> (not (al_car(al_cdr(Ins)) =:= R));
                false -> case (Op =:= 140) of
                    true -> (not (al_nth(2, Ins) =:= R));
                    false -> nil
                end
            end
        end
    end.

%% Skip an `r`-independent prefix before `(10 r K)` allowing forward join labels `(0 L)` whose every reference in
%% `lrc-m` originates inside the skipped prefix (zero external predecessors). Returns `(cons rev-prefix tail)` or nil.
% local
% -spec xa_be_x64_ext_skip_u16(any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_be_x64_ext_skip_u16(R, Xs, LtM, LrcM, InM, PendM, Fuel, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 10) andalso (al_car(al_cdr(Ins)) =:= R)) of
                true -> case (al_len(PendM) =:= 0) of
                    true -> al_cons(Acc, Xs);
                    false -> nil
                end;
                false -> case (Op =:= 0) of
                    true -> L = al_nth(1, Ins),
                    case (maps:is_key(L, InM) andalso
                        (maps:get(L, InM, nil) =:= case maps:is_key(L, LrcM) of
                            true -> maps:get(L, LrcM, nil);
                            false -> 0
                        end)) of
                        true ->
                            xa_be_x64_ext_skip_u16(
                                R,
                                al_cdr(Xs),
                                LtM,
                                LrcM,
                                InM,
                                case maps:is_key(L, PendM) of
                                    true -> maps:remove(L, PendM);
                                    false -> PendM
                                end,
                                al_wrap((Fuel - 1)),
                                al_cons(Ins, Acc)
                            );
                        false -> nil
                    end;
                    false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                        true -> L_1 = al_nth(2, Ins),
                        In1 = al_put(InM, L_1, al_wrap((case maps:is_key(L_1, InM) of
    true -> maps:get(L_1, InM, nil);
    false -> 0
end + 1))),
                        DeadP = xa_be_x64_pp_dead_at_tgt_p(R, L_1, LtM, true),
                        P1 = case al_truthy(DeadP) of
                            true -> PendM;
                            false -> al_put(PendM, L_1, true)
                        end,
                        xa_be_x64_ext_skip_u16(R, al_cdr(Xs), LtM, LrcM, In1, P1, al_wrap((Fuel - 1)), al_cons(Ins, Acc));
                        false -> case al_truthy(xa_be_x64_ext_indep_ins_p(Ins, R)) of
                            true -> xa_be_x64_ext_skip_u16(R, al_cdr(Xs), LtM, LrcM, InM, PendM, al_wrap((Fuel - 1)), al_cons(Ins, Acc));
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Fold `(143 r b d) (31 r 65535)` across an internal-only join prefix into signed 16-bit equality `cmp`s.
% local
xa_be_x64_ext_try_u16_join(Ins, R1, LtM, LrcM) ->
    R = al_car(al_cdr(Ins)),
    case ((R =:= 4) orelse
        (R =:= 5) orelse
        (R1 =:= nil orelse R1 =:= []) orelse
        (not (al_car(al_car(R1)) =:= 31)) orelse
        (not (al_car(al_cdr(al_car(R1))) =:= R)) orelse
        (not (al_nth(2, al_car(R1)) =:= 65535)) orelse
        al_null(al_cdr(R1)) orelse
        (not al_truthy(xa_be_x64_pp_flags_dead_p(al_cdr(R1), 16)))) of
        true -> nil;
        false ->
            Sk = xa_be_x64_ext_skip_u16(R, al_cdr(R1), LtM, LrcM, #{}, #{}, 28, nil),
            case (Sk =:= nil orelse Sk =:= []) of
                true -> nil;
                false ->
                    PreRev = al_car(Sk),
                    C2 = al_cdr(Sk),
                    Ci = al_car(C2),
                    case (not ((al_car(Ci) =:= 10) andalso
                        (al_car(al_cdr(Ci)) =:= R) andalso
                        is_number(al_nth(2, Ci)) andalso
                        (al_nth(2, Ci) >= 0) andalso
                        (al_nth(2, Ci) =< 65535) andalso
                        al_pairp(al_cdr(C2)) andalso
                        ((al_car(al_car(al_cdr(C2))) =:= 5) orelse (al_car(al_car(al_cdr(C2))) =:= 6)) andalso
                        ((al_car(al_cdr(al_car(al_cdr(C2)))) =:= "e") orelse
                            (al_car(al_cdr(al_car(al_cdr(C2)))) =:= "ne")) andalso
                        al_truthy(xa_be_x64_pp_dead_at_tgt_p(R, al_nth(2, al_car(al_cdr(C2))), LtM, true)) andalso
                        al_truthy(xa_be_x64_pp_flags_dead_p(maps:get(al_nth(2, al_car(al_cdr(C2))), LtM, nil), 16)))) of
                        true -> nil;
                        false ->
                            Sk1 = xa_be_x64_ext_sext16(al_nth(2, Ci)),
                            J1 = al_car(al_cdr(C2)),
                            R3 = al_cdr(al_cdr(C2)),
                            Mid = xa_append_fast(PreRev, [Ins]),
                            case (al_truthy(xa_be_x64_pp_overwrites_soon_p(R, R3, LtM, 12)) andalso
                                al_truthy(xa_be_x64_pp_flags_dead_p(R3, 16))) of
                                true -> al_cons([J1 | al_cons([10, R, Sk1], Mid)], R3);
                                false -> case ((is_list(R3) andalso R3 =/= []) andalso
                                    (al_car(al_car(R3)) =:= 10) andalso
                                    (al_car(al_cdr(al_car(R3))) =:= R) andalso
                                    is_number(al_nth(2, al_car(R3))) andalso
                                    (al_nth(2, al_car(R3)) >= 0) andalso
                                    (al_nth(2, al_car(R3)) =< 65535) andalso
                                    al_pairp(al_cdr(R3)) andalso
                                    ((al_car(al_car(al_cdr(R3))) =:= 5) orelse (al_car(al_car(al_cdr(R3))) =:= 6)) andalso
                                    ((al_car(al_cdr(al_car(al_cdr(R3)))) =:= "e") orelse
                                        (al_car(al_cdr(al_car(al_cdr(R3)))) =:= "ne")) andalso
                                    al_truthy(xa_be_x64_pp_dead_at_tgt_p(R, al_nth(2, al_car(al_cdr(R3))), LtM, true)) andalso
                                    al_truthy(xa_be_x64_pp_flags_dead_p(maps:get(al_nth(2, al_car(al_cdr(R3))), LtM, nil), 16)) andalso
                                    al_truthy(xa_be_x64_pp_flags_dead_p(al_cdr(al_cdr(R3)), 16)) andalso
                                    al_truthy(xa_be_x64_pp_overwrites_soon_p(R, al_cdr(al_cdr(R3)), LtM, 16))) of
                                    true -> al_cons([al_car(al_cdr(R3)) | [[10, R, xa_be_x64_ext_sext16(al_nth(2, al_car(R3)))] | [J1 | al_cons([10, R, Sk1], Mid)]]], al_cdr(al_cdr(R3)));
                                    false -> nil
                                end
                            end
                    end
            end
    end.

%% Scan from `(143 r1 b1 d1) (31 r1 65535)` to a matching `(143 r2 b2 d2) (31 r2 65535) (22 r1/r2) (jcc e/ne)`
%% rewriting any intermediate `(10 r1 K) (140 e/ne t)` to signed `sext16(K)` and dropping both `and 0xffff` masks.
% local
% -spec xa_be_x64_ext_scan_u16_pair(any(), any(), any(), integer(), any()) -> any().
xa_be_x64_ext_scan_u16_pair(R1, Xs, LtM, Fuel, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            Rest = al_cdr(Xs),
            case ((Op =:= 143) andalso
                (not (al_car(al_cdr(Ins)) =:= R1)) andalso
                (not (al_car(al_cdr(Ins)) =:= 4)) andalso
                (not (al_car(al_cdr(Ins)) =:= 5)) andalso
                (not (al_nth(2, Ins) =:= R1)) andalso
                (is_list(Rest) andalso Rest =/= []) andalso
                (al_car(al_car(Rest)) =:= 31) andalso
                (al_car(al_cdr(al_car(Rest))) =:= al_car(al_cdr(Ins))) andalso
                (al_nth(2, al_car(Rest)) =:= 65535) andalso
                al_pairp(al_cdr(Rest)) andalso
                (al_car(al_car(al_cdr(Rest))) =:= 22) andalso
                al_pairp(al_cdr(al_cdr(Rest))) andalso
                ((al_car(al_car(al_cdr(al_cdr(Rest)))) =:= 5) orelse
                    (al_car(al_car(al_cdr(al_cdr(Rest)))) =:= 6)) andalso
                ((al_car(al_cdr(al_car(al_cdr(al_cdr(Rest))))) =:= "e") orelse
                    (al_car(al_cdr(al_car(al_cdr(al_cdr(Rest))))) =:= "ne"))) of
                true -> R2 = al_car(al_cdr(Ins)),
                Cmpi = al_car(al_cdr(Rest)),
                Jcc = al_car(al_cdr(al_cdr(Rest))),
                Tail = al_cdr(al_cdr(al_cdr(Rest))),
                Ca = al_car(al_cdr(Cmpi)),
                Cb = al_nth(2, Cmpi),
                case ((((Ca =:= R1) andalso (Cb =:= R2)) orelse ((Ca =:= R2) andalso (Cb =:= R1))) andalso
                    al_truthy(xa_be_x64_pp_flags_dead_p(Tail, 16)) andalso
                    al_truthy(xa_be_x64_pp_flags_dead_p(maps:get(al_nth(2, Jcc), LtM, nil), 16)) andalso
                    al_truthy(xa_be_x64_pp_dead_at_tgt_p(R1, al_nth(2, Jcc), LtM, true)) andalso
                    al_truthy(xa_be_x64_pp_dead_at_tgt_p(R2, al_nth(2, Jcc), LtM, true)) andalso
                    al_truthy(xa_be_x64_pp_overwrites_soon_p(R1, Tail, LtM, 16)) andalso
                    al_truthy(xa_be_x64_pp_overwrites_soon_p(R2, Tail, LtM, 16))) of
                    true -> al_cons([Jcc | [Cmpi | al_cons(Ins, Acc)]], Tail);
                    false -> nil
                end;
                false -> case ((Op =:= 10) andalso
                    (al_car(al_cdr(Ins)) =:= R1) andalso
                    is_number(al_nth(2, Ins)) andalso
                    (al_nth(2, Ins) >= 0) andalso
                    (al_nth(2, Ins) =< 65535) andalso
                    (is_list(Rest) andalso Rest =/= []) andalso
                    (al_car(al_car(Rest)) =:= 140) andalso
                    ((al_car(al_cdr(al_car(Rest))) =:= "e") orelse (al_car(al_cdr(al_car(Rest))) =:= "ne")) andalso
                    (not (al_nth(2, al_car(Rest)) =:= R1)) andalso
                    al_truthy(xa_be_x64_pp_flags_dead_p(al_cdr(Rest), 16))) of
                    true -> xa_be_x64_ext_scan_u16_pair(
                        R1,
                        al_cdr(Rest),
                        LtM,
                        al_wrap((Fuel - 2)),
                        [al_car(Rest) | al_cons([10, R1, xa_be_x64_ext_sext16(al_nth(2, Ins))], Acc)]
                    );
                    false -> case (((Op =:= 5) orelse (Op =:= 6)) andalso
                        al_truthy(xa_be_x64_pp_dead_at_tgt_p(R1, al_nth(2, Ins), LtM, true))) of
                        true -> xa_be_x64_ext_scan_u16_pair(R1, Rest, LtM, al_wrap((Fuel - 1)), al_cons(Ins, Acc));
                        false -> case al_truthy(xa_be_x64_ext_indep_ins_p(Ins, R1)) of
                            true -> xa_be_x64_ext_scan_u16_pair(R1, Rest, LtM, al_wrap((Fuel - 1)), al_cons(Ins, Acc));
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Try folding paired `movswq + and 65535` equality comparisons (`r1 == r2`) without either 65535 mask.
% local
xa_be_x64_ext_try_u16_pair(Ins, R1, LtM) ->
    R = al_car(al_cdr(Ins)),
    case ((R =:= 4) orelse
        (R =:= 5) orelse
        (R1 =:= nil orelse R1 =:= []) orelse
        (not (al_car(al_car(R1)) =:= 31)) orelse
        (not (al_car(al_cdr(al_car(R1))) =:= R)) orelse
        (not (al_nth(2, al_car(R1)) =:= 65535)) orelse
        al_null(al_cdr(R1)) orelse
        (not al_truthy(xa_be_x64_pp_flags_dead_p(al_cdr(R1), 16)))) of
        true -> nil;
        false -> xa_be_x64_ext_scan_u16_pair(R, al_cdr(R1), LtM, 24, [Ins])
    end.

%% Fold `(148 tmp b i 0 d0)` (`lea [b+i+d0]`) into indexed 64-bit/8-bit load/store `(187/188/40/41)` when `tmp` dies.
% local
xa_be_x64_ext_try_lea_mem(Ins, R1, LtM) ->
    case ((R1 =:= nil orelse R1 =:= []) orelse (not (al_nth(4, Ins) =:= 0))) of
        true -> nil;
        false ->
            Tmp = al_nth(1, Ins),
            B = al_nth(2, Ins),
            Ix = al_nth(3, Ins),
            D0 = al_nth(5, Ins),
            I1 = al_car(R1),
            Op1 = al_car(I1),
            R2 = al_cdr(R1),
            case ((Tmp =:= 4) orelse (Tmp =:= 5) orelse (Ix =:= 4)) of
                true -> nil;
                false -> case ((Op1 =:= 38) andalso
                    (al_nth(2, I1) =:= Tmp) andalso
                    (not (Tmp =:= B)) andalso
                    (not (Tmp =:= Ix)) andalso
                    (not (al_car(al_cdr(I1)) =:= Tmp)) andalso
                    (not (al_car(al_cdr(I1)) =:= B)) andalso
                    (not (al_car(al_cdr(I1)) =:= Ix)) andalso
                    (is_list(R2) andalso R2 =/= []) andalso
                    (al_car(al_car(R2)) =:= 34) andalso
                    (al_car(al_cdr(al_car(R2))) =:= al_car(al_cdr(I1))) andalso
                    al_pairp(al_cdr(R2)) andalso
                    (al_car(al_car(al_cdr(R2))) =:= 38) andalso
                    (al_car(al_cdr(al_car(al_cdr(R2)))) =:= Tmp) andalso
                    (al_nth(2, al_car(al_cdr(R2))) =:= Tmp) andalso
                    al_truthy(xa_be_x64_i32_fits((D0 + al_nth(3, I1)))) andalso
                    al_truthy(xa_be_x64_i32_fits((D0 + al_nth(3, al_car(al_cdr(R2)))))) andalso
                    (not ((B =:= 5) andalso
                        (((D0 + al_nth(3, I1)) < 0) orelse ((D0 + al_nth(3, al_car(al_cdr(R2)))) < 0))))) of
                    true -> al_cons([
    [40, Tmp, B, Ix, (D0 + al_nth(3, al_car(al_cdr(R2))))],
    al_car(R2),
    [40, al_car(al_cdr(I1)), B, Ix, (D0 + al_nth(3, I1))]
], al_cdr(al_cdr(R2)));
                    false -> case (((Op1 =:= 2) orelse (Op1 =:= 38)) andalso
                        (al_nth(2, I1) =:= Tmp) andalso
                        al_truthy(xa_be_x64_i32_fits((D0 + al_nth(3, I1)))) andalso
                        (not ((B =:= 5) andalso ((D0 + al_nth(3, I1)) < 0))) andalso
                        ((al_car(al_cdr(I1)) =:= Tmp) orelse
                            al_truthy(xa_be_x64_pp_overwrites_soon_p(Tmp, R2, LtM, 12)))) of
                        true -> al_cons([
    [
        case (Op1 =:= 2) of
            true -> 187;
            false -> 40
        end,
        al_car(al_cdr(I1)),
        B,
        Ix,
        (D0 + al_nth(3, I1))
    ]
], R2);
                        false -> case (((Op1 =:= 3) orelse (Op1 =:= 39)) andalso
                            (al_nth(1, I1) =:= Tmp) andalso
                            (not (al_nth(3, I1) =:= Tmp)) andalso
                            al_truthy(xa_be_x64_i32_fits((D0 + al_nth(2, I1)))) andalso
                            (not ((B =:= 5) andalso ((D0 + al_nth(2, I1)) < 0))) andalso
                            al_truthy(xa_be_x64_pp_overwrites_soon_p(Tmp, R2, LtM, 12))) of
                            true -> al_cons([
    [
        case (Op1 =:= 3) of
            true -> 188;
            false -> 41
        end,
        B,
        Ix,
        al_nth(3, I1),
        (D0 + al_nth(2, I1))
    ]
], R2);
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Linear pass for extended u16-mask elision and `lea` + indexed load/store folding.
% local
xa_be_x64_ext_u16_lea_loop(Xs, LtM, LrcM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Op =:= 143) andalso (not al_null(xa_be_x64_ext_try_u16_join(Ins, R1, LtM, LrcM)))) of
                true -> M = xa_be_x64_ext_try_u16_join(Ins, R1, LtM, LrcM),
                xa_be_x64_ext_u16_lea_loop(al_cdr(M), LtM, LrcM, (al_car(M) ++ Acc));
                false -> case ((Op =:= 148) andalso (not al_null(xa_be_x64_ext_try_lea_mem(Ins, R1, LtM)))) of
                    true -> M_1 = xa_be_x64_ext_try_lea_mem(Ins, R1, LtM),
                    xa_be_x64_ext_u16_lea_loop(al_cdr(M_1), LtM, LrcM, (al_car(M_1) ++ Acc));
                    false -> xa_be_x64_ext_u16_lea_loop(R1, LtM, LrcM, al_cons(Ins, Acc))
                end
            end
    end.

%% Second linear pass for paired `movswq + and 65535` equality comparisons (after internal-join u16 folding).
% local
xa_be_x64_ext_u16_pair_loop(Xs, LtM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Op =:= 143) andalso (not al_null(xa_be_x64_ext_try_u16_pair(Ins, R1, LtM)))) of
                true ->
                    M = xa_be_x64_ext_try_u16_pair(Ins, R1, LtM),
                    xa_be_x64_ext_u16_pair_loop(al_cdr(M), LtM, (al_car(M) ++ Acc));
                false -> xa_be_x64_ext_u16_pair_loop(R1, LtM, al_cons(Ins, Acc))
            end
    end.

%% Bitmask of GPRs overwritten by `ins` (65535 for calls/unknown ops so range facts stay conservative).
% local
xa_be_x64_ext_def_mask(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 3; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 10; AlCase_1 =:= 13; AlCase_1 =:= 18; AlCase_1 =:= 20; AlCase_1 =:= 21; AlCase_1 =:= 22; AlCase_1 =:= 28; AlCase_1 =:= 263; AlCase_1 =:= 39; AlCase_1 =:= 41; AlCase_1 =:= 43; AlCase_1 =:= 45; AlCase_1 =:= 50; AlCase_1 =:= 51; AlCase_1 =:= 71; AlCase_1 =:= 75; AlCase_1 =:= 136; AlCase_1 =:= 142; AlCase_1 =:= 144; AlCase_1 =:= 186; AlCase_1 =:= 188; AlCase_1 =:= 190; AlCase_1 =:= 191; AlCase_1 =:= 210; AlCase_1 =:= 211; AlCase_1 =:= 248 -> 0;
        17 -> 2048;
        AlCase_2 when AlCase_2 =:= 1; AlCase_2 =:= 2; AlCase_2 =:= 4; AlCase_2 =:= 11; AlCase_2 =:= 12; AlCase_2 =:= 14; AlCase_2 =:= 15; AlCase_2 =:= 16; AlCase_2 =:= 19; AlCase_2 =:= 23; AlCase_2 =:= 24; AlCase_2 =:= 25; AlCase_2 =:= 26; AlCase_2 =:= 27; AlCase_2 =:= 29; AlCase_2 =:= 30; AlCase_2 =:= 31; AlCase_2 =:= 32; AlCase_2 =:= 33; AlCase_2 =:= 34; AlCase_2 =:= 35; AlCase_2 =:= 36; AlCase_2 =:= 37; AlCase_2 =:= 38; AlCase_2 =:= 40; AlCase_2 =:= 42; AlCase_2 =:= 44; AlCase_2 =:= 56; AlCase_2 =:= 57; AlCase_2 =:= 58; AlCase_2 =:= 61; AlCase_2 =:= 62; AlCase_2 =:= 67; AlCase_2 =:= 69; AlCase_2 =:= 70; AlCase_2 =:= 77; AlCase_2 =:= 78; AlCase_2 =:= 80; AlCase_2 =:= 84; AlCase_2 =:= 93; AlCase_2 =:= 120; AlCase_2 =:= 132; AlCase_2 =:= 135; AlCase_2 =:= 137; AlCase_2 =:= 138; AlCase_2 =:= 207; AlCase_2 =:= 139; AlCase_2 =:= 141; AlCase_2 =:= 143; AlCase_2 =:= 148; AlCase_2 =:= 163; AlCase_2 =:= 183; AlCase_2 =:= 187; AlCase_2 =:= 189; AlCase_2 =:= 245; AlCase_2 =:= 246; AlCase_2 =:= 247; AlCase_2 =:= 261 -> al_wrap((1 bsl (al_nth(1, Ins) band 63)));
        AlCase_3 when AlCase_3 =:= 76; AlCase_3 =:= 140; AlCase_3 =:= 145 -> al_wrap((1 bsl (al_nth(2, Ins) band 63)));
        52 -> 4;
        AlCase_4 when AlCase_4 =:= 63; AlCase_4 =:= 64; AlCase_4 =:= 65; AlCase_4 =:= 66; AlCase_4 =:= 238 -> 5;
        _ -> 65535
    end.

%% Clear bit `r` from a 16-bit GPR mask.
% local
xa_be_x64_ext_clr(M, R) ->
    (M band (65535 bxor al_wrap((1 bsl (R band 63))))).

%% Update straight-line `(u8 . (u16 . lo))` value-range bitmasks across `ins` (reset at labels/calls).
% local
xa_be_x64_ext_step_u16m(Ins, U8, U16, Lo) ->
    Op = al_car(Ins),
    case ((Op =:= 0) orelse (Op =:= 9) orelse (Op =:= 59) orelse (Op =:= 60)) of
        true -> [0, 0, 0];
        false -> case ((Op =:= 38) orelse (Op =:= 40)) of
            true -> B = al_wrap((1 bsl (al_car(al_cdr(Ins)) band 63))),
            [(U8 bor B), (U16 bor B), (Lo bor B)];
            false -> case ((Op =:= 31) andalso
                is_number(al_nth(2, Ins)) andalso
                (al_nth(2, Ins) >= 0) andalso
                (al_nth(2, Ins) =< 65535)) of
                true -> D = al_car(al_cdr(Ins)),
                B_1 = al_wrap((1 bsl (D band 63))),
                K = al_nth(2, Ins),
                [
                    case (K =< 255) of
                        true -> (U8 bor B_1);
                        false -> xa_be_x64_ext_clr(U8, D)
                    end,
                    (U16 bor B_1),
                    case (K =< 60000) of
                        true -> (Lo bor B_1);
                        false -> xa_be_x64_ext_clr(Lo, D)
                    end
                ];
                false -> case ((Op =:= 34) andalso
                    (al_nth(2, Ins) =:= 8) andalso
                    (not ((U8 band al_wrap((1 bsl (al_car(al_cdr(Ins)) band 63)))) =:= 0))) of
                    true -> D_1 = al_car(al_cdr(Ins)),
                    B_2 = al_wrap((1 bsl (D_1 band 63))),
                    [xa_be_x64_ext_clr(U8, D_1), (U16 bor B_2), xa_be_x64_ext_clr(Lo, D_1)];
                    false -> case ((Op =:= 25) andalso
                        (not ((U16 band al_wrap((1 bsl (al_car(al_cdr(Ins)) band 63)))) =:= 0)) andalso
                        (not ((U16 band al_wrap((1 bsl (al_nth(2, Ins) band 63)))) =:= 0))) of
                        true -> D_2 = al_car(al_cdr(Ins)),
                        [xa_be_x64_ext_clr(U8, D_2), (U16 bor al_wrap((1 bsl (D_2 band 63)))), xa_be_x64_ext_clr(Lo, D_2)];
                        false -> case ((Op =:= 33) andalso
                            (al_nth(2, Ins) =:= 65535) andalso
                            (not ((U16 band al_wrap((1 bsl (al_car(al_cdr(Ins)) band 63)))) =:= 0))) of
                            true -> D_3 = al_car(al_cdr(Ins)),
                            [xa_be_x64_ext_clr(U8, D_3), (U16 bor al_wrap((1 bsl (D_3 band 63)))), xa_be_x64_ext_clr(Lo, D_3)];
                            false -> case ((Op =:= 32) andalso
                                is_number(al_nth(2, Ins)) andalso
                                (al_nth(2, Ins) >= 0) andalso
                                (al_nth(2, Ins) =< 65535) andalso
                                (not ((U16 band al_wrap((1 bsl (al_car(al_cdr(Ins)) band 63)))) =:= 0))) of
                                true -> D_4 = al_car(al_cdr(Ins)),
                                [xa_be_x64_ext_clr(U8, D_4), (U16 bor al_wrap((1 bsl (D_4 band 63)))), xa_be_x64_ext_clr(Lo, D_4)];
                                false -> case (Op =:= 1) of
                                    true -> D_5 = al_car(al_cdr(Ins)),
                                    S = al_nth(2, Ins),
                                    Bd = al_wrap((1 bsl (D_5 band 63))),
                                    Bs = al_wrap((1 bsl (S band 63))),
                                    [
                                        case ((U8 band Bs) =:= 0) of
                                            true -> xa_be_x64_ext_clr(U8, D_5);
                                            false -> (U8 bor Bd)
                                        end,
                                        case ((U16 band Bs) =:= 0) of
                                            true -> xa_be_x64_ext_clr(U16, D_5);
                                            false -> (U16 bor Bd)
                                        end,
                                        case ((Lo band Bs) =:= 0) of
                                            true -> xa_be_x64_ext_clr(Lo, D_5);
                                            false -> (Lo bor Bd)
                                        end
                                    ];
                                    false -> case ((Op =:= 14) andalso
                                        is_number(al_nth(3, Ins)) andalso
                                        (al_nth(3, Ins) >= 0) andalso
                                        (al_nth(3, Ins) =< 4096) andalso
                                        (not ((Lo band al_wrap((1 bsl (al_nth(2, Ins) band 63)))) =:= 0))) of
                                        true -> D_6 = al_car(al_cdr(Ins)),
                                        B_3 = al_wrap((1 bsl (D_6 band 63))),
                                        [xa_be_x64_ext_clr(U8, D_6), (U16 bor B_3), xa_be_x64_ext_clr(Lo, D_6)];
                                        false -> Km = (65535 bxor xa_be_x64_ext_def_mask(Ins)),
                                        [(U8 band Km), (U16 band Km), (Lo band Km)]
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Fold 16-bit byte-swap `(shr v 8) | ((shl v 8) & 0xff00)` into `(1 a v) (138 a) (35 a 16)` when `v` is proven u16.
% local
xa_be_x64_ext_bs16_loop(Xs, LtM, Lrc, U8, U16, Lo, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Op =:= 28) andalso
                (al_car(al_cdr(Ins)) =:= al_nth(2, Ins)) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                ((al_car(al_car(R1)) =:= 5) orelse (al_car(al_car(R1)) =:= 6)) andalso
                (al_car(al_cdr(al_car(R1))) =:= "s") andalso
                al_pairp(al_cdr(R1)) andalso
                (al_car(al_car(al_cdr(R1))) =:= 10) andalso
                (al_car(al_cdr(al_car(al_cdr(R1)))) =:= al_car(al_cdr(Ins))) andalso
                is_number(al_nth(2, al_car(al_cdr(R1)))) andalso
                (al_nth(2, al_car(al_cdr(R1))) >= 0) andalso
                (al_nth(2, al_car(al_cdr(R1))) =< 60000) andalso
                al_pairp(al_cdr(al_cdr(R1))) andalso
                ((al_car(al_car(al_cdr(al_cdr(R1)))) =:= 5) orelse (al_car(al_car(al_cdr(al_cdr(R1)))) =:= 6)) andalso
                (al_car(al_cdr(al_car(al_cdr(al_cdr(R1))))) =:= "g")) of
                true -> B = al_wrap((1 bsl (al_car(al_cdr(Ins)) band 63))),
                xa_be_x64_ext_bs16_loop(
                    al_cdr(al_cdr(al_cdr(R1))),
                    LtM,
                    Lrc,
                    U8,
                    (U16 bor B),
                    (Lo bor B),
                    [al_car(al_cdr(al_cdr(R1))) | [al_car(al_cdr(R1)) | [al_car(R1) | al_cons(Ins, Acc)]]]
                );
                false -> case ((Op =:= 10) andalso
                    is_number(al_nth(2, Ins)) andalso
                    (al_nth(2, Ins) >= 65535) andalso
                    (not ((U16 band al_wrap((1 bsl (al_car(al_cdr(Ins)) band 63)))) =:= 0)) andalso
                    (is_list(R1) andalso R1 =/= []) andalso
                    ((al_car(al_car(R1)) =:= 5) orelse (al_car(al_car(R1)) =:= 6)) andalso
                    (al_car(al_cdr(al_car(R1))) =:= "a") andalso
                    al_truthy(xa_be_x64_pp_flags_dead_p(al_cdr(R1), 16))) of
                    true -> xa_be_x64_ext_bs16_loop(al_cdr(R1), LtM, Lrc, U8, U16, Lo, Acc);
                    false -> case ((Op =:= 56) andalso
                        (not (al_car(al_cdr(Ins)) =:= al_nth(2, Ins))) andalso
                        (not al_null(xa_be_x64_ext_match_csum_fold(Ins, R1, Lrc)))) of
                        true -> Mf = xa_be_x64_ext_match_csum_fold(Ins, R1, Lrc),
                        Res = al_nth(0, Mf),
                        Oth = al_nth(1, Mf),
                        HasCl = al_nth(4, Mf),
                        xa_be_x64_ext_bs16_loop(
                            al_nth(2, Mf),
                            LtM,
                            Lrc,
                            case al_truthy(HasCl) of
                                true -> 0;
                                false -> xa_be_x64_ext_clr(xa_be_x64_ext_clr(U8, Res), Oth)
                            end,
                            case al_truthy(HasCl) of
                                true -> al_wrap((1 bsl (Res band 63)));
                                false -> (xa_be_x64_ext_clr(U16, Oth) bor al_wrap((1 bsl (Res band 63))))
                            end,
                            case al_truthy(HasCl) of
                                true -> 0;
                                false -> xa_be_x64_ext_clr(xa_be_x64_ext_clr(Lo, Res), Oth)
                            end,
                            (al_nth(3, Mf) ++ Acc)
                        );
                        false -> case ((Op =:= 1) andalso
                            (not (al_car(al_cdr(Ins)) =:= al_nth(2, Ins))) andalso
                            (not (al_car(al_cdr(Ins)) =:= 4)) andalso
                            (not (al_car(al_cdr(Ins)) =:= 5)) andalso
                            (not ((U16 band al_wrap((1 bsl (al_nth(2, Ins) band 63)))) =:= 0)) andalso
                            (is_list(R1) andalso R1 =/= []) andalso
                            (al_car(R1) =:= [35, al_car(al_cdr(Ins)), 8]) andalso
                            al_pairp(al_cdr(R1)) andalso
                            (al_car(al_cdr(R1)) =:= [34, al_nth(2, Ins), 8]) andalso
                            al_pairp(al_cdr(al_cdr(R1))) andalso
                            (al_car(al_cdr(al_cdr(R1))) =:= [31, al_nth(2, Ins), 65280]) andalso
                            al_pairp(al_cdr(al_cdr(al_cdr(R1)))) andalso
                            (al_car(al_cdr(al_cdr(al_cdr(R1)))) =:= [25, al_car(al_cdr(Ins)), al_nth(2, Ins)]) andalso
                            al_truthy(xa_be_x64_pp_overwrites_soon_p(al_nth(2, Ins), al_cdr(al_cdr(al_cdr(al_cdr(R1)))), LtM, 20)) andalso
                            al_truthy(xa_be_x64_pp_flags_dead_p(al_cdr(al_cdr(al_cdr(al_cdr(R1)))), 16))) of
                            true -> A = al_car(al_cdr(Ins)),
                            V = al_nth(2, Ins),
                            xa_be_x64_ext_bs16_loop(
                                al_cdr(al_cdr(al_cdr(al_cdr(R1)))),
                                LtM,
                                Lrc,
                                xa_be_x64_ext_clr(U8, A),
                                (U16 bor al_wrap((1 bsl (A band 63)))),
                                xa_be_x64_ext_clr(Lo, A),
                                [[35, A, 16] | [[138, A] | al_cons([1, A, V], Acc)]]
                            );
                            false -> case ((Op =:= 1) andalso
                                (not (al_car(al_cdr(Ins)) =:= al_nth(2, Ins))) andalso
                                (not (al_car(al_cdr(Ins)) =:= 4)) andalso
                                (not (al_car(al_cdr(Ins)) =:= 5)) andalso
                                (not ((U16 band al_wrap((1 bsl (al_nth(2, Ins) band 63)))) =:= 0)) andalso
                                (is_list(R1) andalso R1 =/= []) andalso
                                (al_car(R1) =:= [35, al_car(al_cdr(Ins)), 8]) andalso
                                al_pairp(al_cdr(R1)) andalso
                                (al_car(al_car(al_cdr(R1))) =:= 1) andalso
                                (al_nth(2, al_car(al_cdr(R1))) =:= al_nth(2, Ins)) andalso
                                al_truthy(begin
                                    A_1 = al_car(al_cdr(Ins)),
                                    V_1 = al_nth(2, Ins),
                                    B_1 = al_car(al_cdr(al_car(al_cdr(R1)))),
                                    R3 = al_cdr(al_cdr(R1)),
                                    case (not (B_1 =:= A_1)) of
                                        true ->
                                            case (not (B_1 =:= V_1)) of
                                                true ->
                                                    case (not (B_1 =:= 4)) of
                                                        true ->
                                                            case (not (B_1 =:= 5)) of
                                                                true ->
                                                                    case (is_list(R3) andalso R3 =/= []) of
                                                                        true ->
                                                                            case (al_car(R3) =:= [34, B_1, 8]) of
                                                                                true ->
                                                                                    case al_pairp(al_cdr(R3)) of
                                                                                        true ->
                                                                                            case (al_car(al_cdr(R3)) =:= [31, B_1, 65280]) of
                                                                                                true ->
                                                                                                    case al_pairp(al_cdr(al_cdr(R3))) of
                                                                                                        true ->
                                                                                                            case (al_car(al_cdr(al_cdr(R3))) =:= [25, A_1, B_1]) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xa_be_x64_pp_overwrites_soon_p(B_1, al_cdr(al_cdr(al_cdr(R3))), LtM, 20)) of
                                                                                                                        true ->
                                                                                                                            xa_be_x64_pp_flags_dead_p(al_cdr(al_cdr(al_cdr(R3))), 16);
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
                                true -> A_2 = al_car(al_cdr(Ins)),
                                V_2 = al_nth(2, Ins),
                                Tail = al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(R1))))),
                                xa_be_x64_ext_bs16_loop(
                                    Tail,
                                    LtM,
                                    Lrc,
                                    xa_be_x64_ext_clr(U8, A_2),
                                    (U16 bor al_wrap((1 bsl (A_2 band 63)))),
                                    xa_be_x64_ext_clr(Lo, A_2),
                                    [[35, A_2, 16] | [[138, A_2] | al_cons([1, A_2, V_2], Acc)]]
                                );
                                false -> St = xa_be_x64_ext_step_u16m(Ins, U8, U16, Lo),
                                xa_be_x64_ext_bs16_loop(
                                    R1,
                                    LtM,
                                    Lrc,
                                    al_nth(0, St),
                                    al_nth(1, St),
                                    al_nth(2, St),
                                    al_cons(Ins, Acc)
                                )
                            end
                        end
                    end
                end
            end
    end.

%% Match 4-instruction 16-bit fold step `(1 dst src) (31 dst 65535) (35 src 16) (23 dst src)`; returns `(rev-4 . tail)`.
% local
xa_be_x64_ext_match_f16(Xs, Dst, Src) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        (al_car(Xs) =:= [1, Dst, Src]) andalso
        al_pairp(al_cdr(Xs)) andalso
        (al_car(al_cdr(Xs)) =:= [31, Dst, 65535]) andalso
        al_pairp(al_cdr(al_cdr(Xs))) andalso
        (al_car(al_cdr(al_cdr(Xs))) =:= [35, Src, 16]) andalso
        al_pairp(al_cdr(al_cdr(al_cdr(Xs)))) andalso
        (al_car(al_cdr(al_cdr(al_cdr(Xs)))) =:= [23, Dst, Src])) of
        true -> al_cons([al_car(al_cdr(al_cdr(al_cdr(Xs)))), al_car(al_cdr(al_cdr(Xs))), al_car(al_cdr(Xs)), al_car(Xs)], al_cdr(al_cdr(al_cdr(al_cdr(Xs)))));
        false -> nil
    end.

%% Match full 64->16-bit 1's-complement fold `(56 d s) (35 s 32) (23 d s)` + 3x `f16` steps (+ optional `xor 0xffff`
%% and single-reference `jne L; mov s, 65535; (0 L)` clamp). Returns `(list res other tail rev has-cl)` or nil.
% local
xa_be_x64_ext_match_csum_fold(Ins, R1, Lrc) ->
    D = al_car(al_cdr(Ins)),
    S = al_nth(2, Ins),
    case (not ((is_list(R1) andalso R1 =/= []) andalso
        (al_car(R1) =:= [35, S, 32]) andalso
        al_pairp(al_cdr(R1)) andalso
        (al_car(al_cdr(R1)) =:= [23, D, S]))) of
        true -> nil;
        false ->
            P0 = [al_car(al_cdr(R1)), al_car(R1), Ins],
            M1 = xa_be_x64_ext_match_f16(al_cdr(al_cdr(R1)), S, D),
            case (M1 =:= nil orelse M1 =:= []) of
                true -> nil;
                false ->
                    M2 = xa_be_x64_ext_match_f16(al_cdr(M1), D, S),
                    case (M2 =:= nil orelse M2 =:= []) of
                        true -> nil;
                        false ->
                            M3 = xa_be_x64_ext_match_f16(al_cdr(M2), S, D),
                            case (M3 =:= nil orelse M3 =:= []) of
                                true -> nil;
                                false ->
                                    Acc0 = (al_car(M3) ++ (al_car(M2) ++ (al_car(M1) ++ P0))),
                                    T0 = al_cdr(M3),
                                    HasX = ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= [33, S, 65535])),
                                    Acc1 = case al_truthy(HasX) of
                                        true -> al_cons(al_car(T0), Acc0);
                                        false -> Acc0
                                    end,
                                    T1 = case al_truthy(HasX) of
                                        true -> al_cdr(T0);
                                        false -> T0
                                    end,
                                    HasCl = case al_truthy(HasX) of
                                        true ->
                                            ((is_list(T1) andalso T1 =/= []) andalso
                                                ((al_car(al_car(T1)) =:= 5) orelse (al_car(al_car(T1)) =:= 6)) andalso
                                                (al_car(al_cdr(al_car(T1))) =:= "ne") andalso
                                                al_pairp(al_cdr(T1)) andalso
                                                (al_car(al_cdr(T1)) =:= [4, S, 65535]) andalso
                                                al_pairp(al_cdr(al_cdr(T1))) andalso
                                                (al_car(al_cdr(al_cdr(T1))) =:= [0, al_nth(2, al_car(T1))]) andalso
                                                (case maps:is_key(al_nth(2, al_car(T1)), Lrc) of
                                                    true -> maps:get(al_nth(2, al_car(T1)), Lrc, nil);
                                                    false -> 0
                                                end =:= 1));
                                        false -> nil
                                    end,
                                    case al_truthy(HasCl) of
                                        true ->
                                            [
                                                S,
                                                D,
                                                al_cdr(al_cdr(al_cdr(T1))),
                                                [al_car(al_cdr(al_cdr(T1))) | [al_car(al_cdr(T1)) | al_cons(al_car(T1), Acc1)]],
                                                true
                                            ];
                                        false -> [S, D, T1, Acc1, nil]
                                    end
                            end
                    end
            end
    end.

%% Fold `(4 m 4294967295)` (`0xffffffff`) followed by 1..2 32-bit zero-extension masks (`(1 d s) (26 d m)` and/or
%% `(26 m s2)`) into zero-extending 32-bit `mov r32, r32` (`56`), dropping `(4 m 0xffffffff)` when `m` dies.
% local
xa_be_x64_ext_try_zext32(Ins, R1, LtM) ->
    M = al_car(al_cdr(Ins)),
    case ((M =:= 4) orelse
        (M =:= 5) orelse
        (not (al_nth(2, Ins) =:= 4294967295)) orelse
        (R1 =:= nil orelse R1 =:= [])) of
        true -> nil;
        false ->
            I1 = al_car(R1),
            R2 = al_cdr(R1),
            case ((al_car(I1) =:= 1) andalso
                (not (al_car(al_cdr(I1)) =:= M)) andalso
                (not (al_nth(2, I1) =:= M)) andalso
                (not (al_car(al_cdr(I1)) =:= 4)) andalso
                (not (al_car(al_cdr(I1)) =:= 5)) andalso
                (is_list(R2) andalso R2 =/= []) andalso
                (al_car(al_car(R2)) =:= 26) andalso
                (al_car(al_cdr(al_car(R2))) =:= al_car(al_cdr(I1))) andalso
                (al_nth(2, al_car(R2)) =:= M) andalso
                al_truthy(xa_be_x64_pp_flags_dead_p(al_cdr(R2), 16))) of
                true -> D = al_car(al_cdr(I1)),
                S = al_nth(2, I1),
                Tail = al_cdr(R2),
                P2 = xa_be_x64_ext_scan_zext32_second(M, Tail, LtM, 4, nil),
                case (not (P2 =:= nil orelse P2 =:= [])) of
                    true -> al_cons(xa_append_fast(al_car(P2), [[56, D, S]]), al_cdr(P2));
                    false -> case al_truthy(xa_be_x64_pp_overwrites_soon_p(M, Tail, LtM, 12)) of
                        true -> al_cons([[56, D, S]], Tail);
                        false -> nil
                    end
                end;
                false -> case ((al_car(I1) =:= 26) andalso
                    (al_car(al_cdr(I1)) =:= M) andalso
                    (not (al_nth(2, I1) =:= M)) andalso
                    al_truthy(xa_be_x64_pp_flags_dead_p(R2, 16))) of
                    true -> al_cons([[56, M, al_nth(2, I1)]], R2);
                    false -> nil
                end
            end
    end.

%% Scan up to `fuel` `m`-free instructions for `(26 m s2)` (flags dead afterward) to replace with `(56 m s2)`.
% local
% -spec xa_be_x64_ext_scan_zext32_second(any(), any(), any(), integer(), any()) -> any().
xa_be_x64_ext_scan_zext32_second(M, Xs, LtM, Fuel, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            Rest = al_cdr(Xs),
            case ((Op =:= 26) andalso
                (al_car(al_cdr(Ins)) =:= M) andalso
                (not (al_nth(2, Ins) =:= M)) andalso
                al_truthy(xa_be_x64_pp_flags_dead_p(Rest, 16))) of
                true -> al_cons(al_cons([56, M, al_nth(2, Ins)], Acc), Rest);
                false -> case (((Op =:= 35) orelse (Op =:= 34) orelse (Op =:= 36) orelse (Op =:= 11) orelse (Op =:= 12)) andalso
                    (not (al_car(al_cdr(Ins)) =:= M))) of
                    true -> xa_be_x64_ext_scan_zext32_second(M, Rest, LtM, al_wrap((Fuel - 1)), al_cons(Ins, Acc));
                    false -> case (((Op =:= 23) orelse (Op =:= 24) orelse (Op =:= 25) orelse (Op =:= 27) orelse (Op =:= 1)) andalso
                        (not (al_car(al_cdr(Ins)) =:= M)) andalso
                        (not (al_nth(2, Ins) =:= M))) of
                        true -> xa_be_x64_ext_scan_zext32_second(M, Rest, LtM, al_wrap((Fuel - 1)), al_cons(Ins, Acc));
                        false -> nil
                    end
                end
            end
    end.

%% Fold `(4 m 0xffffffff)` + `and` into `(56 d s)` and drop local duplicate `(22 a b) (5/6 cc trap)` bounds checks.
% local
xa_be_x64_ext_zext_dup_loop(Xs, LtM, PA, PB, PCc, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Op =:= 4) andalso (not al_null(xa_be_x64_ext_try_zext32(Ins, R1, LtM)))) of
                true -> M = xa_be_x64_ext_try_zext32(Ins, R1, LtM),
                xa_be_x64_ext_zext_dup_loop(al_cdr(M), LtM, -1, -1, "", (al_car(M) ++ Acc));
                false -> case ((Op =:= 22) andalso
                    (is_list(R1) andalso R1 =/= []) andalso
                    ((al_car(al_car(R1)) =:= 5) orelse (al_car(al_car(R1)) =:= 6)) andalso
                    al_truthy(xa_be_x64_sp_trap_lbl_p(al_nth(2, al_car(R1)), LtM))) of
                    true -> A = al_car(al_cdr(Ins)),
                    B = al_nth(2, Ins),
                    Cc = al_car(al_cdr(al_car(R1))),
                    case ((A =:= PA) andalso
                        (B =:= PB) andalso
                        (Cc =:= PCc) andalso
                        al_truthy(xa_be_x64_pp_flags_dead_p(al_cdr(R1), 16))) of
                        true -> xa_be_x64_ext_zext_dup_loop(al_cdr(R1), LtM, PA, PB, PCc, Acc);
                        false -> xa_be_x64_ext_zext_dup_loop(al_cdr(R1), LtM, A, B, Cc, [al_car(R1) | al_cons(Ins, Acc)])
                    end;
                    false -> case ((Op =:= 0) orelse
                        (Op =:= 5) orelse
                        (Op =:= 6) orelse
                        (Op =:= 7) orelse
                        (Op =:= 8) orelse
                        (Op =:= 9) orelse
                        (Op =:= 21) orelse
                        (Op =:= 59) orelse
                        (Op =:= 60)) of
                        true -> xa_be_x64_ext_zext_dup_loop(R1, LtM, -1, -1, "", al_cons(Ins, Acc));
                        false -> Dm = xa_be_x64_ext_def_mask(Ins),
                        Keep = ((PA >= 0) andalso
                            ((Dm band al_wrap((1 bsl (PA band 63)))) =:= 0) andalso
                            ((Dm band al_wrap((1 bsl (PB band 63)))) =:= 0)),
                        xa_be_x64_ext_zext_dup_loop(
                            R1,
                            LtM,
                            case al_truthy(Keep) of
                                true -> PA;
                                false -> -1
                            end,
                            case al_truthy(Keep) of
                                true -> PB;
                                false -> -1
                            end,
                            case al_truthy(Keep) of
                                true -> PCc;
                                false -> ""
                            end,
                            al_cons(Ins, Acc)
                        )
                    end
                end
            end
    end.

%% Extended post-liveness micro-peepholes for `single-ret-p` functions (u16-join/pair, lea+mem, bs16, zext32, dup-cmp).
%% Fails closed if the function contains any indirect register jump (`op 60`).
xa_be_x64_pp_ext_pass(Ir) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse al_truthy(xa_be_x64_ext_has_indirect_p(Ir))) of
        true -> Ir;
        false ->
            Lt1 = xa_be_x64_pp_lbl_tails(Ir, #{}),
            Lrc1 = xa_be_x64_ext_lbl_refs(Ir, #{}),
            Ir1 = xa_be_x64_ext_u16_lea_loop(Ir, Lt1, Lrc1, nil),
            Lt2 = xa_be_x64_pp_lbl_tails(Ir1, #{}),
            Ir2 = xa_be_x64_ext_u16_pair_loop(Ir1, Lt2, nil),
            Lt3 = xa_be_x64_pp_lbl_tails(Ir2, #{}),
            Lrc3 = xa_be_x64_ext_lbl_refs(Ir2, #{}),
            Ir3 = xa_be_x64_ext_bs16_loop(Ir2, Lt3, Lrc3, 0, 0, 0, nil),
            Lt4 = xa_be_x64_pp_lbl_tails(Ir3, #{}),
            xa_be_x64_ext_zext_dup_loop(Ir3, Lt4, -1, -1, "", nil)
    end.

%% Mark every `[rbp+off]` slot touched by non-64-bit, address-taking, or overlapping accesses as ineligible.
%% Fails closed (`nil`) if any body op writes `rbp`/`rsp` or reads/escapes `rbp` (5) or `rsp` (4) outside epilogue.
% local
xa_be_x64_sp_scan_rbp(Xs, BadM, OffsM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(BadM, OffsM);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 2) andalso (al_nth(2, Ins) =:= 5)) of
                true -> case ((al_car(al_cdr(Ins)) =:= 5) orelse (al_car(al_cdr(Ins)) =:= 4)) of
                    true -> nil;
                    false ->
                        Off = al_nth(3, Ins),
                        xa_be_x64_sp_scan_rbp(
                            al_cdr(Xs),
                            case ((Off >= -8) orelse (not ((Off band 7) =:= 0))) of
                                true -> al_put(BadM, Off, true);
                                false -> BadM
                            end,
                            al_put(OffsM, Off, al_wrap((case maps:is_key(Off, OffsM) of
                                true -> maps:get(Off, OffsM, nil);
                                false -> 0
                            end + 1)))
                        )
                end;
                false -> case (((Op =:= 3) orelse (Op =:= 142)) andalso (al_nth(1, Ins) =:= 5)) of
                    true -> case ((Op =:= 3) andalso ((al_nth(3, Ins) =:= 5) orelse (al_nth(3, Ins) =:= 4))) of
                        true -> nil;
                        false ->
                            Off_1 = al_nth(2, Ins),
                            xa_be_x64_sp_scan_rbp(
                                al_cdr(Xs),
                                case ((Off_1 >= -8) orelse (not ((Off_1 band 7) =:= 0))) of
                                    true -> al_put(BadM, Off_1, true);
                                    false -> BadM
                                end,
                                al_put(OffsM, Off_1, al_wrap((case maps:is_key(Off_1, OffsM) of
                                    true -> maps:get(Off_1, OffsM, nil);
                                    false -> 0
                                end + 1)))
                            )
                    end;
                    false -> case ((Ins =:= [18, 5]) orelse
                        (Ins =:= [19, 5]) orelse
                        (Ins =:= [1, 5, 4]) orelse
                        (Ins =:= [1, 4, 5])) of
                        true -> xa_be_x64_sp_scan_rbp(al_cdr(Xs), BadM, OffsM);
                        false -> case (al_truthy(xa_be_x64_sp_mentions_reg_p(Ins, 5)) orelse
                            al_truthy(xa_be_x64_sp_mentions_reg_p(Ins, 4))) of
                            true -> nil;
                            false -> xa_be_x64_sp_scan_rbp(al_cdr(Xs), BadM, OffsM)
                        end
                    end
                end
            end
    end.

%% True when `ins` uses GPR `r` in any explicit operand position (conservative `t` on unknown ops).
% local
xa_be_x64_sp_mentions_reg_p(Ins, R) ->
    Op = al_car(Ins),
    case ((Op =:= 0) orelse
        (Op =:= 5) orelse
        (Op =:= 6) orelse
        (Op =:= 7) orelse
        (Op =:= 8) orelse
        (Op =:= 9) orelse
        (Op =:= 20) orelse
        (Op =:= 21) orelse
        (Op =:= 50) orelse
        (Op =:= 51) orelse
        (Op =:= 52) orelse
        (Op =:= 75) orelse
        (Op =:= 186) orelse
        (Op =:= 191)) of
        true -> nil;
        false -> case ((Op =:= 1) orelse
            (Op =:= 2) orelse
            (Op =:= 14) orelse
            (Op =:= 22) orelse
            (Op =:= 23) orelse
            (Op =:= 24) orelse
            (Op =:= 25) orelse
            (Op =:= 26) orelse
            (Op =:= 27) orelse
            (Op =:= 28) orelse
            (Op =:= 29) orelse
            (Op =:= 30) orelse
            (Op =:= 37) orelse
            (Op =:= 38) orelse
            (Op =:= 56) orelse
            (Op =:= 69) orelse
            (Op =:= 77) orelse
            (Op =:= 78) orelse
            (Op =:= 135) orelse
            (Op =:= 139) orelse
            (Op =:= 143) orelse
            (Op =:= 245) orelse
            (Op =:= 261) orelse
            (Op =:= 163) orelse
            (Op =:= 189)) of
            true -> ((al_nth(1, Ins) =:= R) orelse (al_nth(2, Ins) =:= R));
            false -> case ((Op =:= 3) orelse
                (Op =:= 39) orelse
                (Op =:= 72) orelse
                (Op =:= 73) orelse
                (Op =:= 74) orelse
                (Op =:= 136) orelse
                (Op =:= 144)) of
                true -> ((al_nth(1, Ins) =:= R) orelse (al_nth(3, Ins) =:= R));
                false -> case ((Op =:= 4) orelse
                    (Op =:= 10) orelse
                    (Op =:= 11) orelse
                    (Op =:= 12) orelse
                    (Op =:= 13) orelse
                    (Op =:= 15) orelse
                    (Op =:= 16) orelse
                    (Op =:= 18) orelse
                    (Op =:= 19) orelse
                    (Op =:= 31) orelse
                    (Op =:= 32) orelse
                    (Op =:= 33) orelse
                    (Op =:= 34) orelse
                    (Op =:= 35) orelse
                    (Op =:= 36) orelse
                    (Op =:= 57) orelse
                    (Op =:= 58) orelse
                    (Op =:= 61) orelse
                    (Op =:= 62) orelse
                    (Op =:= 63) orelse
                    (Op =:= 64) orelse
                    (Op =:= 65) orelse
                    (Op =:= 66) orelse
                    (Op =:= 238) orelse
                    (Op =:= 67) orelse
                    (Op =:= 70) orelse
                    (Op =:= 137) orelse
                    (Op =:= 138) orelse
                    (Op =:= 207) orelse
                    (Op =:= 141) orelse
                    (Op =:= 142) orelse
                    (Op =:= 183)) of
                    true -> (al_nth(1, Ins) =:= R);
                    false -> case ((Op =:= 40) orelse
                        (Op =:= 41) orelse
                        (Op =:= 42) orelse
                        (Op =:= 43) orelse
                        (Op =:= 44) orelse
                        (Op =:= 45) orelse
                        (Op =:= 120) orelse
                        (Op =:= 148) orelse
                        (Op =:= 187) orelse
                        (Op =:= 188) orelse
                        (Op =:= 190) orelse
                        (Op =:= 246) orelse
                        (Op =:= 247) orelse
                        (Op =:= 248)) of
                        true -> ((al_nth(1, Ins) =:= R) orelse (al_nth(2, Ins) =:= R) orelse (al_nth(3, Ins) =:= R));
                        false -> case ((Op =:= 76) orelse (Op =:= 145)) of
                            true -> ((al_nth(2, Ins) =:= R) orelse (al_nth(3, Ins) =:= R));
                            false -> case ((Op =:= 17) orelse (Op =:= 140)) of
                                true -> (al_nth(2, Ins) =:= R);
                                false -> true
                            end
                        end
                    end
                end
            end
        end
    end.

%% Index instructions into a vector and map each local label `(0 L)` to its vector index.
% local
xa_be_x64_sp_index_ir(Xs, Idx, LblM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(al_apply(vec, lists:reverse(Acc)), LblM);
        false ->
            Ins = al_car(Xs),
            Lm1 = case (al_car(Ins) =:= 0) of
                true -> al_put(LblM, al_nth(1, Ins), Idx);
                false -> LblM
            end,
            xa_be_x64_sp_index_ir(al_cdr(Xs), al_wrap((Idx + 1)), Lm1, al_cons(Ins, Acc))
    end.

%% Count definitions of each callee-saved GPR (`3, 12, 13, 14, 15`) across `v` (outside prologue/epilogue saves and direct calls).
% local
xa_be_x64_sp_cs_defs(V, I, N, SaveOffM, CntM, IdxM) ->
    case (I >= N) of
        true -> al_cons(CntM, IdxM);
        false ->
            Ins = al_at(V, I),
            Op = al_car(Ins),
            case ((Op =:= 9) orelse
                ((Op =:= 2) andalso (al_nth(2, Ins) =:= 5) andalso maps:is_key(al_nth(3, Ins), SaveOffM))) of
                true -> xa_be_x64_sp_cs_defs(V, al_wrap((I + 1)), N, SaveOffM, CntM, IdxM);
                false ->
                    Dm = (xa_be_x64_ext_def_mask(Ins) band 61448),
                    case (Dm =:= 0) of
                        true -> xa_be_x64_sp_cs_defs(V, al_wrap((I + 1)), N, SaveOffM, CntM, IdxM);
                        false ->
                            C1 = xa_be_x64_sp_add_cs_bits(Dm, CntM, [3, 12, 13, 14, 15]),
                            Ix1 = xa_be_x64_sp_set_cs_idx(Dm, I, IdxM, [3, 12, 13, 14, 15]),
                            xa_be_x64_sp_cs_defs(V, al_wrap((I + 1)), N, SaveOffM, C1, Ix1)
                    end
            end
    end.

%% Increment def counts for callee-saved regs set in bitmask `dm`.
% local
xa_be_x64_sp_add_cs_bits(Dm, M, Rs) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> M;
        false ->
            R = al_car(Rs),
            xa_be_x64_sp_add_cs_bits(
                Dm,
                case ((Dm band al_wrap((1 bsl (R band 63)))) =:= 0) of
                    true -> M;
                    false ->
                        al_put(M, R, al_wrap((case maps:is_key(R, M) of
                    true -> maps:get(R, M, nil);
                    false -> 0
                end + 1)))
                end,
                al_cdr(Rs)
            )
    end.

%% Record instruction index `i` for callee-saved regs set in bitmask `dm`.
% local
xa_be_x64_sp_set_cs_idx(Dm, I, M, Rs) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> M;
        false ->
            R = al_car(Rs),
            xa_be_x64_sp_set_cs_idx(
                Dm,
                I,
                case ((Dm band al_wrap((1 bsl (R band 63)))) =:= 0) of
                    true -> M;
                    false -> al_put(M, R, I)
                end,
                al_cdr(Rs)
            )
    end.

%% Exact 2-state `(idx . dirty)` BFS from `store-idx + 1` proving zero writes to callee-saved reg `xreg` occur on
%% any CFG path from `store-idx` to any load `(2 _ 5 off)` (stopping at re-definition `store-idx`, `ret`, or traps).
% local
xa_be_x64_sp_x_clean_p(V, N, LblM, StoreIdx, Off, Xreg, Work, Vis) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> true;
        false ->
            St = al_car(Work),
            I = al_car(St),
            Dirty = al_cdr(St),
            Key = (al_wrap((I bsl 1)) bor Dirty),
            Rest = al_cdr(Work),
            case ((I < 0) orelse (I >= N) orelse (I =:= StoreIdx) orelse maps:is_key(Key, Vis)) of
                true -> xa_be_x64_sp_x_clean_p(V, N, LblM, StoreIdx, Off, Xreg, Rest, Vis);
                false -> Vis1 = al_put(Vis, Key, true),
                Ins = al_at(V, I),
                Op = al_car(Ins),
                case ((Dirty =:= 1) andalso
                    (Op =:= 2) andalso
                    (al_nth(2, Ins) =:= 5) andalso
                    (al_nth(3, Ins) =:= Off)) of
                    true -> nil;
                    false -> case ((Op =:= 60) orelse
                        (Op =:= 59) orelse
                        (Op =:= 46) orelse
                        (Op =:= 47) orelse
                        (Op =:= 48) orelse
                        (Op =:= 49)) of
                        true -> nil;
                        false -> case (Op =:= 21) of
                            true -> xa_be_x64_sp_x_clean_p(V, N, LblM, StoreIdx, Off, Xreg, Rest, Vis1);
                            false -> case (((Op =:= 7) orelse (Op =:= 8)) andalso al_truthy(xa_be_x64_noreturn_rt_p(al_nth(1, Ins)))) of
                                true -> xa_be_x64_sp_x_clean_p(V, N, LblM, StoreIdx, Off, Xreg, Rest, Vis1);
                                false -> case ((Op =:= 9) andalso al_truthy(xa_be_x64_noreturn_rt_p(al_nth(1, Ins)))) of
                                    true -> xa_be_x64_sp_x_clean_p(V, N, LblM, StoreIdx, Off, Xreg, Rest, Vis1);
                                    false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                                        true -> Tgt = case maps:is_key(al_nth(1, Ins), LblM) of
                                            true -> maps:get(al_nth(1, Ins), LblM, nil);
                                            false -> -1
                                        end,
                                        case (Tgt < 0) of
                                            true -> nil;
                                            false -> xa_be_x64_sp_x_clean_p(V, N, LblM, StoreIdx, Off, Xreg, al_cons(al_cons(Tgt, Dirty), Rest), Vis1)
                                        end;
                                        false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                                            true -> Tgt_1 = al_nth(2, Ins),
                                            case al_truthy(xa_be_x64_noreturn_rt_p(Tgt_1)) of
                                                true -> xa_be_x64_sp_x_clean_p(
                                                    V,
                                                    N,
                                                    LblM,
                                                    StoreIdx,
                                                    Off,
                                                    Xreg,
                                                    al_cons(al_cons(al_wrap((I + 1)), Dirty), Rest),
                                                    Vis1
                                                );
                                                false -> case maps:is_key(Tgt_1, LblM) of
                                                    true -> xa_be_x64_sp_x_clean_p(
                                                        V,
                                                        N,
                                                        LblM,
                                                        StoreIdx,
                                                        Off,
                                                        Xreg,
                                                        [al_cons(maps:get(Tgt_1, LblM, nil), Dirty) | al_cons(al_cons(al_wrap((I + 1)), Dirty), Rest)],
                                                        Vis1
                                                    );
                                                    false -> nil
                                                end
                                            end;
                                            false -> WritesX = ((not (Op =:= 9)) andalso
                                                (not ((xa_be_x64_ext_def_mask(Ins) band al_wrap((1 bsl (Xreg band 63)))) =:= 0))),
                                            D1 = case al_truthy(WritesX) of
                                                true -> 1;
                                                false -> Dirty
                                            end,
                                            xa_be_x64_sp_x_clean_p(
                                                V,
                                                N,
                                                LblM,
                                                StoreIdx,
                                                Off,
                                                Xreg,
                                                al_cons(al_cons(al_wrap((I + 1)), D1), Rest),
                                                Vis1
                                            )
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Inspect spill slot `off` in body vector `v`: returns `(list kind store-idx base-r x-r disp)` where `kind` is
%% `'remat` (delete store, emit `lea disp(base-r, x-r, 1)`) or `'fold` (fold `base-r` into store), or nil.
% local
xa_be_x64_sp_check_add_slot(V, N, LblM, LtM, Off, CsCnt, CsIdx) ->
    St = xa_be_x64_sp_scan_slot_uses(V, 0, N, LtM, Off, -1, 0, -1, 0),
    case ((St =:= nil orelse St =:= []) orelse
        (not (al_nth(1, St) =:= 1)) orelse
        (al_nth(3, St) =< 0) orelse
        (al_nth(2, St) < 0)) of
        true -> nil;
        false ->
            Sidx = al_nth(0, St),
            BaseR = al_nth(2, St),
            case ((Sidx =< 0) orelse
                (not (case maps:is_key(BaseR, CsCnt) of
                    true -> maps:get(BaseR, CsCnt, nil);
                    false -> 0
                end =:= 1)) orelse
                (maps:get(BaseR, CsIdx, nil) >= Sidx)) of
                true -> nil;
                false ->
                    Sins = al_at(V, Sidx),
                    Pins = al_at(V, al_wrap((Sidx - 1))),
                    case (not ((al_car(Sins) =:= 3) andalso
                        (al_nth(1, Sins) =:= 5) andalso
                        (al_nth(2, Sins) =:= Off) andalso
                        (al_car(Pins) =:= 14) andalso
                        (al_car(al_cdr(Pins)) =:= al_nth(3, Sins)) andalso
                        (not (al_nth(2, Pins) =:= 4)) andalso
                        (not (al_nth(2, Pins) =:= 5)) andalso
                        (not (al_nth(2, Pins) =:= BaseR)) andalso
                        (not (al_car(al_cdr(Pins)) =:= 4)) andalso
                        (not (al_car(al_cdr(Pins)) =:= 5)) andalso
                        al_truthy(xa_be_x64_i32_fits(al_nth(3, Pins))) andalso
                        al_truthy(xa_be_x64_pp_overwrites_soon_p(
                            al_nth(3, Sins),
                            xa_be_x64_sp_vec_tail(V, al_wrap((Sidx + 1)), N, nil),
                            LtM,
                            32
                        )))) of
                        true -> nil;
                        false ->
                            Xr = al_nth(2, Pins),
                            Disp = al_nth(3, Pins),
                            case (((Xr =:= 3) orelse (Xr =:= 12) orelse (Xr =:= 13) orelse (Xr =:= 14) orelse (Xr =:= 15)) andalso
                                al_truthy(xa_be_x64_sp_x_clean_p(V, N, LblM, Sidx, Off, Xr, [al_cons(al_wrap((Sidx + 1)), 0)], #{}))) of
                                true -> [remat, Sidx, BaseR, Xr, Disp];
                                false -> case ((al_nth(3, St) >= 2) andalso
                                    al_truthy(xa_be_x64_sp_x_clean_p(V, N, LblM, Sidx, Off, BaseR, [al_cons(al_wrap((Sidx + 1)), 0)], #{}))) of
                                    true -> [fold, Sidx, BaseR, Xr, Disp];
                                    false -> nil
                                end
                            end
                    end
            end
    end.

%% Build a short tail list of up to 40 instructions from `v` starting at `i` for dead-register/flag checks.
% local
xa_be_x64_sp_vec_tail(V, I, N, Acc) ->
    case ((I >= N) orelse (xa_list_len(Acc) >= 40)) of
        true -> lists:reverse(Acc);
        false -> xa_be_x64_sp_vec_tail(V, al_wrap((I + 1)), N, al_cons(al_at(V, I), Acc))
    end.

%% Scan all stores and loads of `[rbp+off]` in `v`, verifying every load is `(2 d 5 off) (23 d B)` with same `B`.
% local
xa_be_x64_sp_scan_slot_uses(V, I, N, LtM, Off, Sidx, Scnt, BaseR, Lcnt) ->
    case (I >= N) of
        true -> [Sidx, Scnt, BaseR, Lcnt];
        false ->
            Ins = al_at(V, I),
            Op = al_car(Ins),
            case ((Op =:= 3) andalso (al_nth(1, Ins) =:= 5) andalso (al_nth(2, Ins) =:= Off)) of
                true -> xa_be_x64_sp_scan_slot_uses(V, al_wrap((I + 1)), N, LtM, Off, I, al_wrap((Scnt + 1)), BaseR, Lcnt);
                false -> case ((Op =:= 142) andalso (al_nth(1, Ins) =:= 5) andalso (al_nth(2, Ins) =:= Off)) of
                    true -> nil;
                    false -> case ((Op =:= 2) andalso (al_nth(2, Ins) =:= 5) andalso (al_nth(3, Ins) =:= Off)) of
                        true -> case (al_wrap((I + 1)) >= N) of
                            true -> nil;
                            false ->
                                Nxt = al_at(V, al_wrap((I + 1))),
                                D = al_car(al_cdr(Ins)),
                                B = al_nth(2, Nxt),
                                case ((al_car(Nxt) =:= 23) andalso
                                    (al_car(al_cdr(Nxt)) =:= D) andalso
                                    (not (B =:= D)) andalso
                                    ((B =:= 3) orelse (B =:= 12) orelse (B =:= 13) orelse (B =:= 14) orelse (B =:= 15)) andalso
                                    ((BaseR < 0) orelse (BaseR =:= B)) andalso
                                    al_truthy(xa_be_x64_pp_flags_dead_p(xa_be_x64_sp_vec_tail(V, al_wrap((I + 2)), N, nil), 40))) of
                                    true -> xa_be_x64_sp_scan_slot_uses(V, al_wrap((I + 2)), N, LtM, Off, Sidx, Scnt, B, al_wrap((Lcnt + 1)));
                                    false -> nil
                                end
                        end;
                        false -> xa_be_x64_sp_scan_slot_uses(V, al_wrap((I + 1)), N, LtM, Off, Sidx, Scnt, BaseR, Lcnt)
                    end
                end
            end
    end.

%% Collect eligible `'remat` / `'fold` plans across candidate spill offsets `ks` (`off -> plan`).
% local
xa_be_x64_sp_collect_add_plans(Ks, BadM, CsFloor, V, N, LblM, LtM, CsCnt, CsIdx, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            Off = al_car(Ks),
            case ((Off >= CsFloor) orelse maps:is_key(Off, BadM)) of
                true -> xa_be_x64_sp_collect_add_plans(al_cdr(Ks), BadM, CsFloor, V, N, LblM, LtM, CsCnt, CsIdx, Acc);
                false ->
                    Pl = xa_be_x64_sp_check_add_slot(V, N, LblM, LtM, Off, CsCnt, CsIdx),
                    xa_be_x64_sp_collect_add_plans(
                        al_cdr(Ks),
                        BadM,
                        CsFloor,
                        V,
                        N,
                        LblM,
                        LtM,
                        CsCnt,
                        CsIdx,
                        case (Pl =:= nil orelse Pl =:= []) of
                            true -> Acc;
                            false -> al_put(Acc, Off, Pl)
                        end
                    )
            end
    end.

%% Apply `'remat` and `'fold` plans (`off -> (list kind sidx base-r xr disp)`) to `v`, returning rewritten IR list.
% local
xa_be_x64_sp_apply_add_plans(V, I, N, Plans, SidxM, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_at(V, I),
            Op = al_car(Ins),
            case maps:is_key(al_wrap((I + 1)), SidxM) of
                true -> Pl = maps:get(al_wrap((I + 1)), SidxM, nil),
                Kind = al_nth(0, Pl),
                Sins = al_at(V, al_wrap((I + 1))),
                case (Kind =:= remat) of
                    true -> xa_be_x64_sp_apply_add_plans(V, al_wrap((I + 2)), N, Plans, SidxM, Acc);
                    false ->
                        xa_be_x64_sp_apply_add_plans(
                            V,
                            al_wrap((I + 2)),
                            N,
                            Plans,
                            SidxM,
                            [Sins | al_cons([148, al_car(al_cdr(Ins)), al_nth(2, Pl), al_nth(3, Pl), 0, al_nth(4, Pl)], Acc)]
                        )
                end;
                false -> case ((Op =:= 2) andalso (al_nth(2, Ins) =:= 5) andalso maps:is_key(al_nth(3, Ins), Plans)) of
                    true -> Pl_1 = maps:get(al_nth(3, Ins), Plans, nil),
                    Kind_1 = al_nth(0, Pl_1),
                    D = al_car(al_cdr(Ins)),
                    case (Kind_1 =:= remat) of
                        true ->
                            xa_be_x64_sp_apply_add_plans(
                                V,
                                al_wrap((I + 2)),
                                N,
                                Plans,
                                SidxM,
                                al_cons([148, D, al_nth(2, Pl_1), al_nth(3, Pl_1), 0, al_nth(4, Pl_1)], Acc)
                            );
                        false -> xa_be_x64_sp_apply_add_plans(V, al_wrap((I + 2)), N, Plans, SidxM, al_cons(Ins, Acc))
                    end;
                    false -> xa_be_x64_sp_apply_add_plans(V, al_wrap((I + 1)), N, Plans, SidxM, al_cons(Ins, Acc))
                end
            end
    end.

%% Index `plans` by `sidx -> plan` for O(1) lookup at `(sidx - 1)`.
% local
xa_be_x64_sp_plans_by_sidx(Ks, Plans, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            Pl = maps:get(al_car(Ks), Plans, nil),
            xa_be_x64_sp_plans_by_sidx(al_cdr(Ks), Plans, al_put(Acc, al_nth(1, Pl), Pl))
    end.

%% Rematerialize or base-fold single-def `[rbp+off]` spills whose every load immediately adds an entry-constant GPR.
% local
xa_be_x64_remat_add_spills(Ir) ->
    Sp = xa_be_x64_fcs_split_pro(Ir, nil),
    case (Sp =:= nil orelse Sp =:= []) of
        true -> Ir;
        false ->
            Saves = al_nth(1, Sp),
            Sm = xa_be_x64_fcs_save_maps(Saves, #{}, #{}),
            CsFloor = xa_be_x64_sp_min_off(Saves, -8),
            Scan = xa_be_x64_sp_scan_rbp(al_nth(2, Sp), #{}, #{}),
            case (Scan =:= nil orelse Scan =:= []) of
                true -> Ir;
                false ->
                    Ix = xa_be_x64_sp_index_ir(al_nth(2, Sp), 0, #{}, nil),
                    V = al_car(Ix),
                    LblM = al_cdr(Ix),
                    N = al_len(V),
                    LtM = xa_be_x64_pp_lbl_tails(al_nth(2, Sp), #{}),
                    Cd = xa_be_x64_sp_cs_defs(V, 0, N, al_cdr(Sm), #{}, #{}),
                    Plans = xa_be_x64_sp_collect_add_plans(
                        maps:keys(al_cdr(Scan)),
                        al_car(Scan),
                        CsFloor,
                        V,
                        N,
                        LblM,
                        LtM,
                        al_car(Cd),
                        al_cdr(Cd),
                        #{}
                    ),
                    case (al_len(Plans) =:= 0) of
                        true -> Ir;
                        false ->
                            SidxM = xa_be_x64_sp_plans_by_sidx(maps:keys(Plans), Plans, #{}),
                            Nb = xa_be_x64_sp_apply_add_plans(V, 0, N, Plans, SidxM, nil),
                            xa_rev_prepend(al_nth(0, Sp), Nb)
                    end
            end
    end.

%% Minimum negative rbp offset among prologue `saves`, or `cur` when empty.
% local
xa_be_x64_sp_min_off(Saves, Cur) ->
    case (Saves =:= nil orelse Saves =:= []) of
        true -> Cur;
        false ->
            O = al_car(al_car(Saves)),
            xa_be_x64_sp_min_off(
                al_cdr(Saves),
                case (O < Cur) of
                    true -> O;
                    false -> Cur
                end
            )
    end.

%% Extract `(hdr . sub-k)` from reversed prologue prefix `pro-rev`, or nil when not an NHR `sub rsp, K` prologue.
% local
xa_be_x64_sp_pro_nhr_info(ProRev, Hdr, SubK) ->
    case (ProRev =:= nil orelse ProRev =:= []) of
        true ->
            case (is_number(Hdr) andalso
                ((Hdr band -256) =:= 1515870720) andalso
                is_number(SubK) andalso
                (SubK >= 48)) of
                true -> al_cons(Hdr, SubK);
                false -> nil
            end;
        false ->
            Ins = al_car(ProRev),
            Op = al_car(Ins),
            case (Op =:= 20) of
                true -> xa_be_x64_sp_pro_nhr_info(al_cdr(ProRev), al_nth(1, Ins), SubK);
                false -> case ((Op =:= 12) andalso (al_nth(1, Ins) =:= 4) andalso is_number(al_nth(2, Ins))) of
                    true -> xa_be_x64_sp_pro_nhr_info(al_cdr(ProRev), Hdr, al_nth(2, Ins));
                    false -> xa_be_x64_sp_pro_nhr_info(al_cdr(ProRev), Hdr, SubK)
                end
            end
    end.

%% Verify every `(21)` (`ret`) in framed body `xs` is directly preceded by `(1 4 5) (19 5)`, with zero indirect jumps
%% (`op 60`) and zero external non-noreturn `op 7`/`8` tail-jumps.
% local
xa_be_x64_sp_all_framed_rets_p(Xs, LblM, Prev2, Prev1) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= 60) of
                true -> nil;
                false -> case (((Op =:= 7) orelse (Op =:= 8)) andalso
                    (not maps:is_key(al_nth(1, Ins), LblM)) andalso
                    (not al_truthy(xa_be_x64_noreturn_rt_p(al_nth(1, Ins))))) of
                    true -> nil;
                    false -> case ((Op =:= 21) andalso (not ((Prev2 =:= [1, 4, 5]) andalso (Prev1 =:= [19, 5])))) of
                        true -> nil;
                        false -> xa_be_x64_sp_all_framed_rets_p(al_cdr(Xs), LblM, Prev1, Ins)
                    end
                end
            end
    end.

%% BFS from index 0 proving zero load `(2 _ 5 off)` is reachable before a store `(3/142 5 off _)`.
%% Fails closed on indirect control flow (`op 59`/`60`) or inline data (`46..49`).
% local
xa_be_x64_sp_def_before_use_p(V, N, LblM, Off, Work, Vis) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> true;
        false ->
            I = al_car(Work),
            Rest = al_cdr(Work),
            case ((I < 0) orelse (I >= N) orelse maps:is_key(I, Vis)) of
                true -> xa_be_x64_sp_def_before_use_p(V, N, LblM, Off, Rest, Vis);
                false -> Vis1 = al_put(Vis, I, true),
                Ins = al_at(V, I),
                Op = al_car(Ins),
                case ((Op =:= 2) andalso (al_nth(2, Ins) =:= 5) andalso (al_nth(3, Ins) =:= Off)) of
                    true -> nil;
                    false -> case ((Op =:= 60) orelse
                        (Op =:= 59) orelse
                        (Op =:= 46) orelse
                        (Op =:= 47) orelse
                        (Op =:= 48) orelse
                        (Op =:= 49)) of
                        true -> nil;
                        false -> case (((Op =:= 3) orelse (Op =:= 142)) andalso
                            (al_nth(1, Ins) =:= 5) andalso
                            (al_nth(2, Ins) =:= Off)) of
                            true -> xa_be_x64_sp_def_before_use_p(V, N, LblM, Off, Rest, Vis1);
                            false -> case (Op =:= 21) of
                                true -> xa_be_x64_sp_def_before_use_p(V, N, LblM, Off, Rest, Vis1);
                                false -> case (((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 9)) andalso
                                    al_truthy(xa_be_x64_noreturn_rt_p(al_nth(1, Ins)))) of
                                    true -> xa_be_x64_sp_def_before_use_p(V, N, LblM, Off, Rest, Vis1);
                                    false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                                        true -> Tgt = case maps:is_key(al_nth(1, Ins), LblM) of
                                            true -> maps:get(al_nth(1, Ins), LblM, nil);
                                            false -> -1
                                        end,
                                        case (Tgt < 0) of
                                            true -> nil;
                                            false -> xa_be_x64_sp_def_before_use_p(V, N, LblM, Off, al_cons(Tgt, Rest), Vis1)
                                        end;
                                        false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                                            true -> Tgt_1 = al_nth(2, Ins),
                                            case al_truthy(xa_be_x64_noreturn_rt_p(Tgt_1)) of
                                                true -> xa_be_x64_sp_def_before_use_p(V, N, LblM, Off, al_cons(al_wrap((I + 1)), Rest), Vis1);
                                                false -> case maps:is_key(Tgt_1, LblM) of
                                                    true -> xa_be_x64_sp_def_before_use_p(
                                                        V,
                                                        N,
                                                        LblM,
                                                        Off,
                                                        [maps:get(Tgt_1, LblM, nil) | al_cons(al_wrap((I + 1)), Rest)],
                                                        Vis1
                                                    );
                                                    false -> nil
                                                end
                                            end;
                                            false -> xa_be_x64_sp_def_before_use_p(V, N, LblM, Off, al_cons(al_wrap((I + 1)), Rest), Vis1)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% First unused 8-byte save slot in `(-16 -24 -32 -40 -48)` absent from `used-offs` and within `sub-k`.
% local
xa_be_x64_sp_free_save_slot(Cands, UsedOffs, MinOff) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> nil;
        false -> case ((al_car(Cands) >= MinOff) andalso (not maps:is_key(al_car(Cands), UsedOffs))) of
            true -> al_car(Cands);
            false -> xa_be_x64_sp_free_save_slot(al_cdr(Cands), UsedOffs, MinOff)
        end
    end.

%% Pick the highest-access clean spill slot `off < -48` with `>= 4` accesses and def-before-use proven.
% local
xa_be_x64_sp_pick_hot_slot(Ks, BadM, OffsM, V, N, LblM, BestOff, BestCnt) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> BestOff;
        false ->
            Off = al_car(Ks),
            Cnt = maps:get(Off, OffsM, nil),
            case ((Off < -48) andalso
                (not maps:is_key(Off, BadM)) andalso
                (Cnt >= 4) andalso
                (Cnt > BestCnt) andalso
                al_truthy(xa_be_x64_sp_def_before_use_p(V, N, LblM, Off, [0], #{}))) of
                true -> xa_be_x64_sp_pick_hot_slot(al_cdr(Ks), BadM, OffsM, V, N, LblM, Off, Cnt);
                false -> xa_be_x64_sp_pick_hot_slot(al_cdr(Ks), BadM, OffsM, V, N, LblM, BestOff, BestCnt)
            end
    end.

%% Rewrite body replacing `[rbp+off]` accesses with free callee-saved GPR `reg` and inserting `(2 reg 5 save-off)`
%% before every `(1 4 5) (19 5) (21)` epilogue.
% local
xa_be_x64_sp_rewrite_body(Xs, Off, Reg, SaveOff, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Ins =:= [1, 4, 5]) andalso
                al_pairp(al_cdr(Xs)) andalso
                (al_car(al_cdr(Xs)) =:= [19, 5]) andalso
                al_pairp(al_cdr(al_cdr(Xs))) andalso
                (al_car(al_cdr(al_cdr(Xs))) =:= [21])) of
                true -> xa_be_x64_sp_rewrite_body(
                    al_cdr(al_cdr(al_cdr(Xs))),
                    Off,
                    Reg,
                    SaveOff,
                    [[21] | [[19, 5] | [[1, 4, 5] | al_cons([2, Reg, 5, SaveOff], Acc)]]]
                );
                false -> case ((Op =:= 2) andalso (al_nth(2, Ins) =:= 5) andalso (al_nth(3, Ins) =:= Off)) of
                    true -> D = al_car(al_cdr(Ins)),
                    xa_be_x64_sp_rewrite_body(
                        al_cdr(Xs),
                        Off,
                        Reg,
                        SaveOff,
                        case (D =:= Reg) of
                            true -> Acc;
                            false -> al_cons([1, D, Reg], Acc)
                        end
                    );
                    false -> case ((Op =:= 3) andalso (al_nth(1, Ins) =:= 5) andalso (al_nth(2, Ins) =:= Off)) of
                        true -> S = al_nth(3, Ins),
                        xa_be_x64_sp_rewrite_body(
                            al_cdr(Xs),
                            Off,
                            Reg,
                            SaveOff,
                            case (S =:= Reg) of
                                true -> Acc;
                                false -> al_cons([1, Reg, S], Acc)
                            end
                        );
                        false -> case ((Op =:= 142) andalso (al_nth(1, Ins) =:= 5) andalso (al_nth(2, Ins) =:= Off)) of
                            true -> K = al_nth(3, Ins),
                            xa_be_x64_sp_rewrite_body(
                                al_cdr(Xs),
                                Off,
                                Reg,
                                SaveOff,
                                al_cons(case ((K =:= 0) andalso al_truthy(xa_be_x64_pp_flags_dead_p(al_cdr(Xs), 16))) of
                                    true -> [163, Reg, Reg];
                                    false -> [4, Reg, K]
                                end, Acc)
                            );
                            false -> xa_be_x64_sp_rewrite_body(al_cdr(Xs), Off, Reg, SaveOff, al_cons(Ins, Acc))
                        end
                    end
                end
            end
    end.

%% Patch reversed prologue prefix updating `(20 hdr)` to `new-hdr` and appending `(3 5 save-off reg)`.
% local
xa_be_x64_sp_patch_pro(ProRev, NewHdr, SaveOff, Reg, Acc) ->
    case (ProRev =:= nil orelse ProRev =:= []) of
        true -> al_cons([3, 5, SaveOff, Reg], lists:reverse(Acc));
        false ->
            Ins = al_car(ProRev),
            xa_be_x64_sp_patch_pro(
                al_cdr(ProRev),
                NewHdr,
                SaveOff,
                Reg,
                al_cons(case (al_car(Ins) =:= 20) of
                    true -> [20, NewHdr];
                    false -> Ins
                end, Acc)
            )
    end.

%% Map GPR id in `{3, 12, 13, 14, 15}` to its NHR name string.
% local
xa_be_x64_sp_cs_name(R) ->
    case (R =:= 3) of
        true -> "rbx";
        false -> case (R =:= 12) of
            true -> "r12";
            false -> case (R =:= 13) of
                true -> "r13";
                false -> case (R =:= 14) of
                    true -> "r14";
                    false -> case (R =:= 15) of
                        true -> "r15";
                        false -> nil
                    end
                end
            end
        end
    end.

%% Convert prologue `(off . r)` saves plus `(save-off . reg)` to `(reg-name . off)` pairs for `xa-be-x64-nhr-hdr-tag`.
% local
xa_be_x64_sp_saves_to_named(Saves, Acc) ->
    case (Saves =:= nil orelse Saves =:= []) of
        true -> Acc;
        false ->
            Sv = al_car(Saves),
            xa_be_x64_sp_saves_to_named(
                al_cdr(Saves),
                al_cons(al_cons(xa_be_x64_sp_cs_name(al_cdr(Sv)), al_car(Sv)), Acc)
            )
    end.

%% Cleanup immediate register copies introduced by spill promotion into `reg` (e.g. `mov reg, r11; mov [b+d], r11`).
% local
xa_be_x64_sp_cleanup_reg(Xs, Reg, LtM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Op =:= 2) andalso
                (not (al_car(al_cdr(Ins)) =:= Reg)) andalso
                (not (al_car(al_cdr(Ins)) =:= 4)) andalso
                (not (al_car(al_cdr(Ins)) =:= 5)) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                (al_car(R1) =:= [1, Reg, al_car(al_cdr(Ins))]) andalso
                al_truthy(xa_be_x64_pp_overwrites_soon_p(al_car(al_cdr(Ins)), al_cdr(R1), LtM, 12))) of
                true -> xa_be_x64_sp_cleanup_reg(
                    al_cdr(R1),
                    Reg,
                    LtM,
                    al_cons([2, Reg, al_nth(2, Ins), al_nth(3, Ins)], Acc)
                );
                false -> case ((Ins =:= [1, 11, Reg]) andalso
                    (is_list(R1) andalso R1 =/= []) andalso
                    (al_car(al_car(R1)) =:= 3) andalso
                    (al_nth(3, al_car(R1)) =:= 11) andalso
                    (not (al_nth(1, al_car(R1)) =:= 11)) andalso
                    al_truthy(xa_be_x64_pp_overwrites_soon_p(11, al_cdr(R1), LtM, 12))) of
                    true -> xa_be_x64_sp_cleanup_reg(
                        al_cdr(R1),
                        Reg,
                        LtM,
                        al_cons([3, al_nth(1, al_car(R1)), al_nth(2, al_car(R1)), Reg], Acc)
                    );
                    false -> case ((Op =:= 1) andalso
                        (al_nth(2, Ins) =:= Reg) andalso
                        (not (al_car(al_cdr(Ins)) =:= Reg)) andalso
                        (not (al_car(al_cdr(Ins)) =:= 4)) andalso
                        (not (al_car(al_cdr(Ins)) =:= 5)) andalso
                        (is_list(R1) andalso R1 =/= []) andalso
                        ((al_car(al_car(R1)) =:= 23) orelse (al_car(al_car(R1)) =:= 11)) andalso
                        (al_car(al_cdr(al_car(R1))) =:= al_car(al_cdr(Ins))) andalso
                        ((al_car(al_car(R1)) =:= 11) orelse (not (al_nth(2, al_car(R1)) =:= al_car(al_cdr(Ins))))) andalso
                        al_pairp(al_cdr(R1)) andalso
                        (al_car(al_cdr(R1)) =:= [1, Reg, al_car(al_cdr(Ins))]) andalso
                        al_truthy(xa_be_x64_pp_overwrites_soon_p(al_car(al_cdr(Ins)), al_cdr(al_cdr(R1)), LtM, 12))) of
                        true -> xa_be_x64_sp_cleanup_reg(
                            al_cdr(al_cdr(R1)),
                            Reg,
                            LtM,
                            al_cons([al_car(al_car(R1)), Reg, al_nth(2, al_car(R1))], Acc)
                        );
                        false -> xa_be_x64_sp_cleanup_reg(R1, Reg, LtM, al_cons(Ins, Acc))
                    end
                end
            end
    end.

%% Find the first completely unused callee-saved GPR in `cands` absent from `used-mask`.
% local
xa_be_x64_sp_find_free_cs(Cands, UsedMask) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> nil;
        false -> case ((UsedMask band al_wrap((1 bsl (al_car(Cands) band 63)))) =:= 0) of
            true -> al_car(Cands);
            false -> xa_be_x64_sp_find_free_cs(al_cdr(Cands), UsedMask)
        end
    end.

%% Collect bitmask of callee-saved GPRs referenced in framed body `xs` (ignoring frame-pointer push/pop/mov).
% local
xa_be_x64_sp_used_cs_mask(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Xs),
            case ((Ins =:= [18, 5]) orelse
                (Ins =:= [19, 5]) orelse
                (Ins =:= [1, 5, 4]) orelse
                (Ins =:= [1, 4, 5]) orelse
                (al_car(Ins) =:= 20)) of
                true -> xa_be_x64_sp_used_cs_mask(al_cdr(Xs), Acc);
                false -> xa_be_x64_sp_used_cs_mask(al_cdr(Xs), (Acc bor xa_be_x64_crf_ins_cs_mask(Ins)))
            end
    end.

%% Collect bitmask of callee-saved GPRs already saved in prologue `saves` (`(off . reg)` pairs).
% local
xa_be_x64_sp_saves_mask(Saves, Acc) ->
    case (Saves =:= nil orelse Saves =:= []) of
        true -> Acc;
        false -> xa_be_x64_sp_saves_mask(al_cdr(Saves), (Acc bor al_wrap((1 bsl (al_cdr(al_car(Saves)) band 63)))))
    end.

%% Promote the hottest clean def-before-use `[rbp+off]` spill slot into a completely unused NHR callee-saved GPR.
% local
xa_be_x64_promote_one_spill(Ir) ->
    Sp = xa_be_x64_fcs_split_pro(Ir, nil),
    case (Sp =:= nil orelse Sp =:= []) of
        true -> Ir;
        false ->
            ProRev = al_nth(0, Sp),
            Saves = al_nth(1, Sp),
            Body = al_nth(2, Sp),
            NhrInfo = xa_be_x64_sp_pro_nhr_info(ProRev, nil, nil),
            Ix = xa_be_x64_sp_index_ir(Body, 0, #{}, nil),
            case ((NhrInfo =:= nil orelse NhrInfo =:= []) orelse
                (not al_truthy(xa_be_x64_sp_all_framed_rets_p(Body, al_cdr(Ix), nil, nil)))) of
                true -> Ir;
                false ->
                    UsedCs = xa_be_x64_sp_used_cs_mask(Body, xa_be_x64_sp_saves_mask(Saves, 0)),
                    FreeR = xa_be_x64_sp_find_free_cs([13, 12, 3, 14, 15], UsedCs),
                    case (FreeR =:= nil orelse FreeR =:= []) of
                        true -> Ir;
                        false ->
                            Scan = xa_be_x64_sp_scan_rbp(Body, #{}, #{}),
                            case (Scan =:= nil orelse Scan =:= []) of
                                true -> Ir;
                                false ->
                                    Sm = xa_be_x64_fcs_save_maps(Saves, #{}, #{}),
                                    UsedOffs = xa_be_x64_sp_merge_keys(maps:keys(al_cdr(Scan)), al_cdr(Sm)),
                                    SaveOff = xa_be_x64_sp_free_save_slot([-16, -24, -32, -40, -48], UsedOffs, al_wrap((-8 - al_cdr(NhrInfo)))),
                                    case (SaveOff =:= nil orelse SaveOff =:= []) of
                                        true -> Ir;
                                        false ->
                                            HotOff = xa_be_x64_sp_pick_hot_slot(
                                                maps:keys(al_cdr(Scan)),
                                                al_car(Scan),
                                                al_cdr(Scan),
                                                al_car(Ix),
                                                al_len(al_car(Ix)),
                                                al_cdr(Ix),
                                                nil,
                                                0
                                            ),
                                            case (HotOff =:= nil orelse HotOff =:= []) of
                                                true -> Ir;
                                                false ->
                                                    Nsaves = al_cons(al_cons(SaveOff, FreeR), Saves),
                                                    NewHdr = xa_be_x64_nhr_hdr_tag(xa_be_x64_sp_saves_to_named(Nsaves, nil)),
                                                    NproRev = xa_be_x64_sp_patch_pro(ProRev, NewHdr, SaveOff, FreeR, nil),
                                                    Nb0 = xa_be_x64_sp_rewrite_body(Body, HotOff, FreeR, SaveOff, nil),
                                                    Nb1 = xa_be_x64_sp_cleanup_reg(Nb0, FreeR, xa_be_x64_pp_lbl_tails(Nb0, #{}), nil),
                                                    xa_rev_prepend(NproRev, Nb1)
                                            end
                                    end
                            end
                    end
            end
    end.

%% Insert every key of list `ks` into map `m` with value `t`.
% local
xa_be_x64_sp_merge_keys(Ks, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false -> xa_be_x64_sp_merge_keys(al_cdr(Ks), al_put(M, al_car(Ks), true))
    end.

%% Maximum numeric local label in `xs` (used to mint guaranteed-fresh local labels without `cmod`).
% local
xa_be_x64_sp_max_lbl(Xs, Cur) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Cur;
        false ->
            Ins = al_car(Xs),
            xa_be_x64_sp_max_lbl(
                al_cdr(Xs),
                case ((al_car(Ins) =:= 0) andalso is_number(al_nth(1, Ins)) andalso (al_nth(1, Ins) > Cur)) of
                    true -> al_nth(1, Ins);
                    false -> Cur
                end
            )
    end.

%% True when `xs` starts with a straight-line noreturn trap jump/call `(5/6 "ne" L_trap)` where `L_trap` jumps
%% directly to a noreturn runtime trap (`rt_prim_oob`, etc.).
% local
xa_be_x64_sp_trap_lbl_p(Lbl, LtM) ->
    case al_truthy(xa_be_x64_noreturn_rt_p(Lbl)) of
        true -> true;
        false -> case (not maps:is_key(Lbl, LtM)) of
            true -> nil;
            false -> Tail = maps:get(Lbl, LtM, nil),
            case (is_list(Tail) andalso Tail =/= []) of
                true ->
                    case ((al_car(al_car(Tail)) =:= 7) orelse (al_car(al_car(Tail)) =:= 9)) of
                        true ->
                            xa_be_x64_noreturn_rt_p(al_nth(1, al_car(Tail)));
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% Bitmask of callee-saved GPRs in `rs` whose total non-epilogue def count in `cs-cnt` is exactly 1.
% local
xa_be_x64_sp_single_cs_mask(CsCnt, Rs, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Acc;
        false ->
            R = al_car(Rs),
            xa_be_x64_sp_single_cs_mask(
                CsCnt,
                al_cdr(Rs),
                case (maps:is_key(R, CsCnt) andalso (maps:get(R, CsCnt, nil) =:= 1)) of
                    true -> (Acc bor al_wrap((1 bsl (R band 63))));
                    false -> Acc
                end
            )
    end.

%% Collect `(cs . mask)` alignment checks `(13 r K) (5/6 "ne" L_trap)` proven in the straight-line entry block
%% ONLY after `cs`'s unique def (`single-m`) has already executed (`seen-def`), or via an unmodified `src -> cs` copy.
% local
xa_be_x64_sp_entry_tests(Xs, LtM, SingleM, SeenDef, SrcOfCs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case (Op =:= 0) of
                true -> Acc;
                false -> case ((Op =:= 1) andalso
                    (not (al_car(al_cdr(Ins)) =:= al_nth(2, Ins))) andalso
                    (not ((SingleM band al_wrap((1 bsl (al_car(al_cdr(Ins)) band 63)))) =:= 0))) of
                    true -> Cs = al_car(al_cdr(Ins)),
                    Src = al_nth(2, Ins),
                    Cb = al_wrap((1 bsl (Cs band 63))),
                    Sm1 = al_put(xa_be_x64_sp_drop_src_map(maps:keys(SrcOfCs), Cb, SrcOfCs), Src, Cs),
                    xa_be_x64_sp_entry_tests(R1, LtM, SingleM, (SeenDef bor Cb), Sm1, Acc);
                    false -> case ((Op =:= 13) andalso
                        is_number(al_nth(2, Ins)) andalso
                        (is_list(R1) andalso R1 =/= []) andalso
                        ((al_car(al_car(R1)) =:= 5) orelse (al_car(al_car(R1)) =:= 6)) andalso
                        (al_car(al_cdr(al_car(R1))) =:= "ne") andalso
                        al_truthy(xa_be_x64_sp_trap_lbl_p(al_nth(2, al_car(R1)), LtM))) of
                        true -> R = al_car(al_cdr(Ins)),
                        K = al_nth(2, Ins),
                        Cs_1 = case (not ((SeenDef band al_wrap((1 bsl (R band 63)))) =:= 0)) of
                            true -> R;
                            false -> case maps:is_key(R, SrcOfCs) of
                                true -> maps:get(R, SrcOfCs, nil);
                                false -> -1
                            end
                        end,
                        xa_be_x64_sp_entry_tests(
                            al_cdr(R1),
                            LtM,
                            SingleM,
                            SeenDef,
                            SrcOfCs,
                            case (Cs_1 >= 0) of
                                true ->
                                    al_put(Acc, Cs_1, (case maps:is_key(Cs_1, Acc) of
                                true -> maps:get(Cs_1, Acc, nil);
                                false -> 0
                            end bor K));
                                false -> Acc
                            end
                        );
                        false -> case ((Op =:= 7) orelse
                            (Op =:= 8) orelse
                            (Op =:= 9) orelse
                            (Op =:= 21) orelse
                            (Op =:= 59) orelse
                            (Op =:= 60)) of
                            true -> Acc;
                            false -> case (((Op =:= 5) orelse (Op =:= 6)) andalso
                                (not al_truthy(xa_be_x64_sp_trap_lbl_p(al_nth(2, Ins), LtM)))) of
                                true -> Acc;
                                false -> Dm = xa_be_x64_ext_def_mask(Ins),
                                xa_be_x64_sp_entry_tests(
                                    R1,
                                    LtM,
                                    SingleM,
                                    (SeenDef bor (Dm band SingleM)),
                                    xa_be_x64_sp_drop_src_map(maps:keys(SrcOfCs), Dm, SrcOfCs),
                                    Acc
                                )
                            end
                        end
                    end
                end
            end
    end.

%% Drop any `src -> cs` entry in `m` whose `src` register is overwritten by `dm`.
% local
xa_be_x64_sp_drop_src_map(Ks, Dm, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            K = al_car(Ks),
            xa_be_x64_sp_drop_src_map(
                al_cdr(Ks),
                Dm,
                case ((Dm band al_wrap((1 bsl (K band 63)))) =:= 0) of
                    true -> M;
                    false -> maps:remove(K, M)
                end
            )
    end.

%% Drop dominated redundant `(13 cs K) (5/6 "ne" L_trap)` alignment checks after entry when `(proven & K) == K`.
% local
xa_be_x64_sp_drop_dom_tests(Xs, LtM, Proven, SeenLbl, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case (Op =:= 0) of
                true -> xa_be_x64_sp_drop_dom_tests(R1, LtM, Proven, true, al_cons(Ins, Acc));
                false -> case (al_truthy(SeenLbl) andalso
                    (Op =:= 13) andalso
                    maps:is_key(al_car(al_cdr(Ins)), Proven) andalso
                    is_number(al_nth(2, Ins)) andalso
                    ((maps:get(al_car(al_cdr(Ins)), Proven, nil) band al_nth(2, Ins)) =:= al_nth(2, Ins)) andalso
                    (is_list(R1) andalso R1 =/= []) andalso
                    ((al_car(al_car(R1)) =:= 5) orelse (al_car(al_car(R1)) =:= 6)) andalso
                    (al_car(al_cdr(al_car(R1))) =:= "ne") andalso
                    al_truthy(xa_be_x64_sp_trap_lbl_p(al_nth(2, al_car(R1)), LtM)) andalso
                    al_truthy(xa_be_x64_pp_flags_dead_p(al_cdr(R1), 16))) of
                    true -> xa_be_x64_sp_drop_dom_tests(al_cdr(R1), LtM, Proven, SeenLbl, Acc);
                    false -> xa_be_x64_sp_drop_dom_tests(R1, LtM, Proven, SeenLbl, al_cons(Ins, Acc))
                end
            end
    end.

%% Eliminate redundant post-entry `(test cs, K; jne trap)` checks already proved in the straight-line entry block.
% local
xa_be_x64_drop_entry_dom_tests(Ir) ->
    Sp = xa_be_x64_fcs_split_pro(Ir, nil),
    case (Sp =:= nil orelse Sp =:= []) of
        true -> Ir;
        false ->
            Body = al_nth(2, Sp),
            Sm = xa_be_x64_fcs_save_maps(al_nth(1, Sp), #{}, #{}),
            Ix = xa_be_x64_sp_index_ir(Body, 0, #{}, nil),
            Cd = xa_be_x64_sp_cs_defs(al_car(Ix), 0, al_len(al_car(Ix)), al_cdr(Sm), #{}, #{}),
            SingleM = xa_be_x64_sp_single_cs_mask(al_car(Cd), [3, 12, 13, 14, 15], 0),
            LtM = xa_be_x64_pp_lbl_tails(Body, #{}),
            Proven = xa_be_x64_sp_entry_tests(Body, LtM, SingleM, 0, #{}, #{}),
            case (al_len(Proven) =:= 0) of
                true -> Ir;
                false -> xa_rev_prepend(al_nth(0, Sp), xa_be_x64_sp_drop_dom_tests(Body, LtM, Proven, nil, nil))
            end
    end.

%% True when `(0 lbl)` appears somewhere ahead in `xs` (ensures forward-only diamond threading).
% local
xa_be_x64_sp_lbl_ahead_p(Lbl, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Xs)) =:= 0) andalso (al_nth(1, al_car(Xs)) =:= Lbl)) of
            true -> true;
            false -> xa_be_x64_sp_lbl_ahead_p(Lbl, al_cdr(Xs))
        end
    end.

%% Thread a fast-path diamond branch past `L_join`'s identical re-test to a fresh label when `d2`, `tmp`, and flags die.
% local
xa_be_x64_sp_thread_diamond(Xs, LtM, NextLbl, InsM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Op =:= 0) andalso maps:is_key(al_nth(1, Ins), InsM)) of
                true -> Nlbl = maps:get(al_nth(1, Ins), InsM, nil),
                I1 = al_car(R1),
                I2 = al_car(al_cdr(R1)),
                I3 = al_car(al_cdr(al_cdr(R1))),
                I4 = al_car(al_cdr(al_cdr(al_cdr(R1)))),
                I5 = al_car(al_cdr(al_cdr(al_cdr(al_cdr(R1))))),
                I6 = al_car(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(R1)))))),
                Tail = al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(R1)))))),
                xa_be_x64_sp_thread_diamond(
                    Tail,
                    LtM,
                    NextLbl,
                    maps:remove(al_nth(1, Ins), InsM),
                    [[0, Nlbl] | [I6 | [I5 | [I4 | [I3 | [I2 | [I1 | al_cons(Ins, Acc)]]]]]]]
                );
                false -> case ((Op =:= 1) andalso
                    (is_list(R1) andalso R1 =/= []) andalso
                    (al_car(al_car(R1)) =:= 24) andalso
                    (al_car(al_cdr(al_car(R1))) =:= al_car(al_cdr(Ins))) andalso
                    al_pairp(al_cdr(R1)) andalso
                    (al_car(al_car(al_cdr(R1))) =:= 31) andalso
                    (al_car(al_cdr(al_car(al_cdr(R1)))) =:= al_car(al_cdr(Ins))) andalso
                    al_pairp(al_cdr(al_cdr(R1))) andalso
                    (al_car(al_car(al_cdr(al_cdr(R1)))) =:= 3) andalso
                    (al_nth(1, al_car(al_cdr(al_cdr(R1)))) =:= 5) andalso
                    (al_nth(3, al_car(al_cdr(al_cdr(R1)))) =:= al_nth(2, al_car(R1))) andalso
                    al_pairp(al_cdr(al_cdr(al_cdr(R1)))) andalso
                    (al_car(al_car(al_cdr(al_cdr(al_cdr(R1))))) =:= 10) andalso
                    (al_car(al_cdr(al_car(al_cdr(al_cdr(al_cdr(R1)))))) =:= al_car(al_cdr(Ins))) andalso
                    al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(R1))))) andalso
                    ((al_car(al_car(al_cdr(al_cdr(al_cdr(al_cdr(R1)))))) =:= 5) orelse
                        (al_car(al_car(al_cdr(al_cdr(al_cdr(al_cdr(R1)))))) =:= 6)) andalso
                    (al_car(al_cdr(al_car(al_cdr(al_cdr(al_cdr(al_cdr(R1))))))) =:= "l")) of
                    true -> A = al_nth(2, Ins),
                    B = al_nth(2, al_car(R1)),
                    M = al_nth(2, al_car(al_cdr(R1))),
                    Off = al_nth(2, al_car(al_cdr(al_cdr(R1)))),
                    K = al_nth(2, al_car(al_cdr(al_cdr(al_cdr(R1))))),
                    Jcc = al_car(al_cdr(al_cdr(al_cdr(al_cdr(R1))))),
                    Ljoin = al_nth(2, Jcc),
                    Jt = case ((not (A =:= B)) andalso
                        (not (A =:= al_car(al_cdr(Ins)))) andalso
                        (not (B =:= al_car(al_cdr(Ins)))) andalso
                        (not (A =:= 5)) andalso
                        (not (B =:= 5)) andalso
                        (not maps:is_key(Ljoin, InsM)) andalso
                        maps:is_key(Ljoin, LtM) andalso
                        al_truthy(xa_be_x64_sp_lbl_ahead_p(Ljoin, al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(R1)))))))) of
                        true -> maps:get(Ljoin, LtM, nil);
                        false -> nil
                    end,
                    case ((is_list(Jt) andalso Jt =/= []) andalso
                        al_pairp(al_cdr(Jt)) andalso
                        al_pairp(al_cdr(al_cdr(Jt))) andalso
                        al_pairp(al_cdr(al_cdr(al_cdr(Jt)))) andalso
                        al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(Jt))))) andalso
                        al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(Jt)))))) andalso
                        al_truthy(begin
                            T1 = al_car(Jt),
                            T2 = al_car(al_cdr(Jt)),
                            T3 = al_car(al_cdr(al_cdr(Jt))),
                            T4 = al_car(al_cdr(al_cdr(al_cdr(Jt)))),
                            T5 = al_car(al_cdr(al_cdr(al_cdr(al_cdr(Jt))))),
                            T6 = al_car(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(Jt)))))),
                            After = al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(Jt)))))),
                            case (al_car(T1) =:= 1) of
                                true ->
                                    case (al_nth(2, T1) =:= A) of
                                        true ->
                                            case (al_car(T2) =:= 2) of
                                                true ->
                                                    case (al_nth(2, T2) =:= 5) of
                                                        true ->
                                                            case (al_nth(3, T2) =:= Off) of
                                                                true ->
                                                                    case (not (al_car(al_cdr(T2)) =:= al_car(al_cdr(T1)))) of
                                                                        true ->
                                                                            case (al_car(T3) =:= 24) of
                                                                                true ->
                                                                                    case (al_car(al_cdr(T3)) =:= al_car(al_cdr(T1))) of
                                                                                        true ->
                                                                                            case (al_nth(2, T3) =:= al_car(al_cdr(T2))) of
                                                                                                true ->
                                                                                                    case (al_car(T4) =:= 31) of
                                                                                                        true ->
                                                                                                            case (al_car(al_cdr(T4)) =:= al_car(al_cdr(T1))) of
                                                                                                                true ->
                                                                                                                    case (al_nth(2, T4) =:= M) of
                                                                                                                        true ->
                                                                                                                            case (al_car(T5) =:= 10) of
                                                                                                                                true ->
                                                                                                                                    case (al_car(al_cdr(T5)) =:= al_car(al_cdr(T1))) of
                                                                                                                                        true ->
                                                                                                                                            case (al_nth(2, T5) =:= K) of
                                                                                                                                                true ->
                                                                                                                                                    case ((al_car(T6) =:= 5) orelse (al_car(T6) =:= 6)) of
                                                                                                                                                        true ->
                                                                                                                                                            case (al_car(al_cdr(T6)) =:= "ge") of
                                                                                                                                                                true ->
                                                                                                                                                                    case al_truthy(xa_be_x64_pp_overwrites_soon_p(al_car(al_cdr(T1)), After, LtM, 16)) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case al_truthy(xa_be_x64_pp_overwrites_soon_p(al_car(al_cdr(T2)), After, LtM, 16)) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    xa_be_x64_pp_flags_dead_p(After, 16);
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
                            Nlbl_1 = NextLbl,
                            xa_be_x64_sp_thread_diamond(
                                al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(R1))))),
                                LtM,
                                al_wrap((NextLbl + 1)),
                                al_put(InsM, Ljoin, Nlbl_1),
                                [[5, "l", Nlbl_1] | [al_car(al_cdr(al_cdr(al_cdr(R1)))) | [al_car(al_cdr(al_cdr(R1))) | [al_car(al_cdr(R1)) | [al_car(R1) | al_cons(Ins, Acc)]]]]]
                            );
                        false -> xa_be_x64_sp_thread_diamond(R1, LtM, NextLbl, InsM, al_cons(Ins, Acc))
                    end;
                    false -> xa_be_x64_sp_thread_diamond(R1, LtM, NextLbl, InsM, al_cons(Ins, Acc))
                end
            end
    end.

%% Exact CFG BFS proving GPR `r` is never read before being overwritten or returned from index `start` in `v`.
%% Fails closed on indirect control flow (`op 59`/`60`), inline data (`46..49`), and non-scratch regs at `ret`.
% local
xa_be_x64_sp_reg_dead_bfs(V, N, LblM, R, SaveOffM, Work, Vis) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> true;
        false ->
            I = al_car(Work),
            Rest = al_cdr(Work),
            case ((I < 0) orelse (I >= N) orelse maps:is_key(I, Vis)) of
                true -> xa_be_x64_sp_reg_dead_bfs(V, N, LblM, R, SaveOffM, Rest, Vis);
                false -> Vis1 = al_put(Vis, I, true),
                Ins = al_at(V, I),
                Op = al_car(Ins),
                case ((Op =:= 60) orelse
                    (Op =:= 59) orelse
                    (Op =:= 46) orelse
                    (Op =:= 47) orelse
                    (Op =:= 48) orelse
                    (Op =:= 49)) of
                    true -> nil;
                    false -> case (Op =:= 21) of
                        true -> case ((R =:= 10) orelse (R =:= 11)) of
                            true -> xa_be_x64_sp_reg_dead_bfs(V, N, LblM, R, SaveOffM, Rest, Vis1);
                            false -> nil
                        end;
                        false -> case (((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 9)) andalso
                            al_truthy(xa_be_x64_noreturn_rt_p(al_nth(1, Ins)))) of
                            true -> xa_be_x64_sp_reg_dead_bfs(V, N, LblM, R, SaveOffM, Rest, Vis1);
                            false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                                true -> Tgt = case maps:is_key(al_nth(1, Ins), LblM) of
                                    true -> maps:get(al_nth(1, Ins), LblM, nil);
                                    false -> -1
                                end,
                                case (Tgt < 0) of
                                    true -> nil;
                                    false -> xa_be_x64_sp_reg_dead_bfs(V, N, LblM, R, SaveOffM, al_cons(Tgt, Rest), Vis1)
                                end;
                                false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                                    true -> Tgt_1 = al_nth(2, Ins),
                                    case al_truthy(xa_be_x64_noreturn_rt_p(Tgt_1)) of
                                        true -> xa_be_x64_sp_reg_dead_bfs(V, N, LblM, R, SaveOffM, al_cons(al_wrap((I + 1)), Rest), Vis1);
                                        false -> case maps:is_key(Tgt_1, LblM) of
                                            true -> xa_be_x64_sp_reg_dead_bfs(
                                                V,
                                                N,
                                                LblM,
                                                R,
                                                SaveOffM,
                                                [maps:get(Tgt_1, LblM, nil) | al_cons(al_wrap((I + 1)), Rest)],
                                                Vis1
                                            );
                                            false -> nil
                                        end
                                    end;
                                    false -> case (Op =:= 9) of
                                        true -> case ((R =:= 3) orelse (R =:= 12) orelse (R =:= 13) orelse (R =:= 14) orelse (R =:= 15)) of
                                            true -> xa_be_x64_sp_reg_dead_bfs(V, N, LblM, R, SaveOffM, al_cons(al_wrap((I + 1)), Rest), Vis1);
                                            false -> nil
                                        end;
                                        false -> case (((Op =:= 1) orelse
                                                (Op =:= 2) orelse
                                                (Op =:= 14) orelse
                                                (Op =:= 38) orelse
                                                (Op =:= 135) orelse
                                                (Op =:= 143) orelse
                                                (Op =:= 245) orelse
                                                (Op =:= 261)) andalso
                                            (al_car(al_cdr(Ins)) =:= R) andalso
                                            (not (al_nth(2, Ins) =:= R))) of
                                            true -> xa_be_x64_sp_reg_dead_bfs(V, N, LblM, R, SaveOffM, Rest, Vis1);
                                            false -> case (((Op =:= 40) orelse
                                                    (Op =:= 42) orelse
                                                    (Op =:= 44) orelse
                                                    (Op =:= 120) orelse
                                                    (Op =:= 148) orelse
                                                    (Op =:= 187) orelse
                                                    (Op =:= 246) orelse
                                                    (Op =:= 247)) andalso
                                                (al_car(al_cdr(Ins)) =:= R) andalso
                                                (not (al_nth(2, Ins) =:= R)) andalso
                                                (not (al_nth(3, Ins) =:= R))) of
                                                true -> xa_be_x64_sp_reg_dead_bfs(V, N, LblM, R, SaveOffM, Rest, Vis1);
                                                false -> case ((Op =:= 4) andalso (al_car(al_cdr(Ins)) =:= R)) of
                                                    true -> xa_be_x64_sp_reg_dead_bfs(V, N, LblM, R, SaveOffM, Rest, Vis1);
                                                    false -> case (((Op =:= 27) orelse (Op =:= 163)) andalso
                                                        (al_car(al_cdr(Ins)) =:= R) andalso
                                                        (al_nth(2, Ins) =:= R)) of
                                                        true -> xa_be_x64_sp_reg_dead_bfs(V, N, LblM, R, SaveOffM, Rest, Vis1);
                                                        false -> case ((Ins =:= [1, 4, 5]) orelse (Ins =:= [19, 5])) of
                                                            true -> xa_be_x64_sp_reg_dead_bfs(V, N, LblM, R, SaveOffM, al_cons(al_wrap((I + 1)), Rest), Vis1);
                                                            false -> case (not ((xa_be_x64_crf_ins_cs_mask(Ins) band al_wrap((1 bsl (R band 63)))) =:= 0)) of
                                                                true -> nil;
                                                                false -> xa_be_x64_sp_reg_dead_bfs(V, N, LblM, R, SaveOffM, al_cons(al_wrap((I + 1)), Rest), Vis1)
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
                    end
                end
            end
    end.

%% Fold dead-`X` LEA+store+add+LEA+store chains into `(136 r (D2-D1) c)`, plus local duplicate `[rbp+off]` reload and `add+lea` folding.
%% Clause (b) requires non-nil `bad-m` (proving zero `rbp`/`rsp` escapes) and `off` absent from `bad-m`.
% local
xa_be_x64_sp_post_polish(V, I, N, LblM, LtM, BadM, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_at(V, I),
            Op = al_car(Ins),
            case ((Op =:= 148) andalso
                (al_nth(4, Ins) =:= 0) andalso
                (al_wrap((I + 5)) < N) andalso
                al_truthy(begin
                    R = al_car(al_cdr(Ins)),
                    B = al_nth(2, Ins),
                    X = al_nth(3, Ins),
                    D1 = al_nth(5, Ins),
                    St1 = al_at(V, al_wrap((I + 1))),
                    Addi = al_at(V, al_wrap((I + 2))),
                    Zro = al_at(V, al_wrap((I + 3))),
                    Lea2 = al_at(V, al_wrap((I + 4))),
                    St2 = al_at(V, al_wrap((I + 5))),
                    case (al_car(St1) =:= 142) of
                        true ->
                            case (al_nth(1, St1) =:= R) of
                                true ->
                                    case (al_nth(2, St1) =:= 0) of
                                        true ->
                                            case (al_car(Addi) =:= 11) of
                                                true ->
                                                    case (al_car(al_cdr(Addi)) =:= X) of
                                                        true ->
                                                            case (al_car(Zro) =:= 163) of
                                                                true ->
                                                                    case (al_car(al_cdr(Zro)) =:= al_nth(2, Zro)) of
                                                                        true ->
                                                                            case (not (al_car(al_cdr(Zro)) =:= R)) of
                                                                                true ->
                                                                                    case (al_car(Lea2) =:= 148) of
                                                                                        true ->
                                                                                            case (al_car(al_cdr(Lea2)) =:= R) of
                                                                                                true ->
                                                                                                    case (al_nth(4, Lea2) =:= 0) of
                                                                                                        true ->
                                                                                                            case (al_nth(5, Lea2) =:= 0) of
                                                                                                                true ->
                                                                                                                    case (((al_nth(2, Lea2) =:= X) andalso (al_nth(3, Lea2) =:= B)) orelse
                                                                                                                        ((al_nth(2, Lea2) =:= B) andalso (al_nth(3, Lea2) =:= X))) of
                                                                                                                        true ->
                                                                                                                            case (al_car(St2) =:= 136) of
                                                                                                                                true ->
                                                                                                                                    case (al_nth(1, St2) =:= R) of
                                                                                                                                        true ->
                                                                                                                                            case (al_nth(2, St2) =:= 0) of
                                                                                                                                                true ->
                                                                                                                                                    case (al_nth(3, St2) =:= al_car(al_cdr(Zro))) of
                                                                                                                                                        true ->
                                                                                                                                                            case (not (R =:= B)) of
                                                                                                                                                                true ->
                                                                                                                                                                    case (not (R =:= X)) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case ((X =:= 3) orelse (X =:= 12) orelse (X =:= 13) orelse (X =:= 14) orelse (X =:= 15)) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case al_truthy(xa_be_x64_i32_fits((al_nth(2, Addi) - D1))) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case al_truthy(xa_be_x64_sp_reg_dead_bfs(V, N, LblM, X, nil, [al_wrap((I + 6))], #{})) of
                                                                                                                                                                                                true ->
                                                                                                                                                                                                    begin
                                                                                                                                                                                                        Tl = xa_be_x64_sp_vec_tail(V, al_wrap((I + 6)), N, nil),
                                                                                                                                                                                                        case ((al_nth(2, Addi) =:= D1) orelse al_truthy(xa_be_x64_pp_overwrites_soon_p(R, Tl, LtM, 32))) of
                                                                                                                                                                                                            true ->
                                                                                                                                                                                                                xa_be_x64_pp_flags_dead_p(Tl, 16);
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
                true -> R_1 = al_car(al_cdr(Ins)),
                D1_1 = al_nth(5, Ins),
                St1_1 = al_at(V, al_wrap((I + 1))),
                D2 = al_nth(2, al_at(V, al_wrap((I + 2)))),
                Zro_1 = al_at(V, al_wrap((I + 3))),
                xa_be_x64_sp_post_polish(
                    V,
                    al_wrap((I + 6)),
                    N,
                    LblM,
                    LtM,
                    BadM,
                    [[136, R_1, (D2 - D1_1), al_car(al_cdr(Zro_1))] | [Zro_1 | [St1_1 | al_cons(Ins, Acc)]]]
                );
                false -> case ((not (BadM =:= nil orelse BadM =:= [])) andalso
                    (Op =:= 2) andalso
                    (al_nth(2, Ins) =:= 5) andalso
                    (al_wrap((I + 5)) < N) andalso
                    al_truthy(begin
                        D = al_car(al_cdr(Ins)),
                        Off = al_nth(3, Ins),
                        I1 = al_at(V, al_wrap((I + 1))),
                        I2 = al_at(V, al_wrap((I + 2))),
                        I3 = al_at(V, al_wrap((I + 3))),
                        I4 = al_at(V, al_wrap((I + 4))),
                        I5 = al_at(V, al_wrap((I + 5))),
                        case (not maps:is_key(Off, BadM)) of
                            true ->
                                case (not (D =:= 11)) of
                                    true ->
                                        case (not (D =:= 4)) of
                                            true ->
                                                case (not (D =:= 5)) of
                                                    true ->
                                                        case (al_car(I1) =:= 31) of
                                                            true ->
                                                                case (al_car(al_cdr(I1)) =:= D) of
                                                                    true ->
                                                                        case (al_car(I2) =:= 2) of
                                                                            true ->
                                                                                case (al_nth(2, I2) =:= 5) of
                                                                                    true ->
                                                                                        case (not (al_car(al_cdr(I2)) =:= D)) of
                                                                                            true ->
                                                                                                case (not (al_car(al_cdr(I2)) =:= 11)) of
                                                                                                    true ->
                                                                                                        case (al_car(I3) =:= 148) of
                                                                                                            true ->
                                                                                                                case (al_car(al_cdr(I3)) =:= 11) of
                                                                                                                    true ->
                                                                                                                        case (al_nth(3, I3) =:= D) of
                                                                                                                            true ->
                                                                                                                                case (not (al_nth(2, I3) =:= D)) of
                                                                                                                                    true ->
                                                                                                                                        case (not (al_nth(2, I3) =:= 4)) of
                                                                                                                                            true ->
                                                                                                                                                case (not (al_nth(2, I3) =:= 5)) of
                                                                                                                                                    true ->
                                                                                                                                                        case (not (al_nth(2, I3) =:= 11)) of
                                                                                                                                                            true ->
                                                                                                                                                                case (al_car(I4) =:= 144) of
                                                                                                                                                                    true ->
                                                                                                                                                                        case (al_nth(1, I4) =:= 11) of
                                                                                                                                                                            true ->
                                                                                                                                                                                case (al_nth(3, I4) =:= al_car(al_cdr(I2))) of
                                                                                                                                                                                    true ->
                                                                                                                                                                                        case (I5 =:= Ins) of
                                                                                                                                                                                            true ->
                                                                                                                                                                                                xa_be_x64_pp_flags_dead_p(xa_be_x64_sp_vec_tail(V, al_wrap((I + 6)), N, nil), 16);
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
                    true -> D_1 = al_car(al_cdr(Ins)),
                    I1_1 = al_at(V, al_wrap((I + 1))),
                    I2_1 = al_at(V, al_wrap((I + 2))),
                    I3_1 = al_at(V, al_wrap((I + 3))),
                    I4_1 = al_at(V, al_wrap((I + 4))),
                    xa_be_x64_sp_post_polish(
                        V,
                        al_wrap((I + 6)),
                        N,
                        LblM,
                        LtM,
                        BadM,
                        [I4_1 | [[148, 11, al_nth(2, I3_1), 11, al_nth(4, I3_1), al_nth(5, I3_1)] | [I2_1 | [[31, 11, al_nth(2, I1_1)] | [[1, 11, D_1] | al_cons(Ins, Acc)]]]]]
                    );
                    false -> case ((Op =:= 11) andalso
                        (not (al_car(al_cdr(Ins)) =:= 4)) andalso
                        (not (al_car(al_cdr(Ins)) =:= 5)) andalso
                        (not al_null(xa_be_x64_sp_try_add_lea_fold(V, I, N, LtM)))) of
                        true -> M = xa_be_x64_sp_try_add_lea_fold(V, I, N, LtM),
                        xa_be_x64_sp_post_polish(V, al_cdr(M), N, LblM, LtM, BadM, (al_car(M) ++ Acc));
                        false -> xa_be_x64_sp_post_polish(V, al_wrap((I + 1)), N, LblM, LtM, BadM, al_cons(Ins, Acc))
                    end
                end
            end
    end.

%% Scan up to 5 `r`-free ops after `(11 r imm1)` for `(148 r b r 0 imm2)` (folding `imm1` into the `lea` disp).
% local
xa_be_x64_sp_try_add_lea_fold(V, I, N, LtM) ->
    Ins = al_at(V, I),
    R = al_car(al_cdr(Ins)),
    Imm1 = al_nth(2, Ins),
    case (not al_truthy(xa_be_x64_pp_flags_dead_p(xa_be_x64_sp_vec_tail(V, al_wrap((I + 1)), N, nil), 16))) of
        true -> nil;
        false -> xa_be_x64_sp_scan_add_lea(V, al_wrap((I + 1)), N, R, Imm1, LtM, 5, nil)
    end.

%% Helper walk for `xa-be-x64-sp-try-add-lea-fold`.
% local
% -spec xa_be_x64_sp_scan_add_lea(any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_be_x64_sp_scan_add_lea(V, J, N, R, Imm1, LtM, Fuel, Acc) ->
    case ((J >= N) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_at(V, J),
            Op = al_car(Ins),
            case ((Op =:= 148) andalso
                (al_car(al_cdr(Ins)) =:= R) andalso
                (al_nth(4, Ins) =:= 0) andalso
                (((al_nth(3, Ins) =:= R) andalso (not (al_nth(2, Ins) =:= R))) orelse
                    ((al_nth(2, Ins) =:= R) andalso (not (al_nth(3, Ins) =:= R)))) andalso
                al_truthy(begin
                    B = case (al_nth(3, Ins) =:= R) of
                        true -> al_nth(2, Ins);
                        false -> al_nth(3, Ins)
                    end,
                    D2 = (Imm1 + al_nth(5, Ins)),
                    case al_truthy(xa_be_x64_i32_fits(D2)) of
                        true ->
                            (not ((B =:= 5) andalso (D2 < 0)));
                        false -> nil
                    end
                end)) of
                true -> B_1 = case (al_nth(3, Ins) =:= R) of
                    true -> al_nth(2, Ins);
                    false -> al_nth(3, Ins)
                end,
                al_cons(al_cons([148, R, B_1, R, 0, (Imm1 + al_nth(5, Ins))], Acc), al_wrap((J + 1)));
                false -> case (((Op =:= 4) orelse (Op =:= 10) orelse (Op =:= 11) orelse (Op =:= 12)) andalso
                    (not (al_car(al_cdr(Ins)) =:= R))) of
                    true -> xa_be_x64_sp_scan_add_lea(
                        V,
                        al_wrap((J + 1)),
                        N,
                        R,
                        Imm1,
                        LtM,
                        al_wrap((Fuel - 1)),
                        al_cons(Ins, Acc)
                    );
                    false -> case ((Op =:= 22) andalso (not (al_car(al_cdr(Ins)) =:= R)) andalso (not (al_nth(2, Ins) =:= R))) of
                        true -> xa_be_x64_sp_scan_add_lea(
                            V,
                            al_wrap((J + 1)),
                            N,
                            R,
                            Imm1,
                            LtM,
                            al_wrap((Fuel - 1)),
                            al_cons(Ins, Acc)
                        );
                        false -> case (((Op =:= 5) orelse (Op =:= 6)) andalso al_truthy(xa_be_x64_sp_trap_lbl_p(al_nth(2, Ins), LtM))) of
                            true -> xa_be_x64_sp_scan_add_lea(
                                V,
                                al_wrap((J + 1)),
                                N,
                                R,
                                Imm1,
                                LtM,
                                al_wrap((Fuel - 1)),
                                al_cons(Ins, Acc)
                            );
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Framed `no-tc`+`noguard` spill optimization: base-add remat/fold, free NHR cs promotion, redundant diamond threading,
%% entry-dominated alignment-check elision, and post-polish (dead-cs lea-delta, dup-reload, add+lea).
%% Fails closed if `ir` contains any indirect register jump (`op 60`).
xa_be_x64_framed_raw_opt(Ir, AllowP) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse
        (not al_truthy(AllowP)) orelse
        al_truthy(xa_be_x64_ext_has_indirect_p(Ir))) of
        true -> Ir;
        false ->
            Ir1 = xa_be_x64_remat_add_spills(Ir),
            Ir2 = xa_be_x64_promote_one_spill(Ir1),
            Ir3 = xa_be_x64_drop_entry_dom_tests(Ir2),
            Lt = xa_be_x64_pp_lbl_tails(Ir3, #{}),
            Mx = al_wrap((xa_be_x64_sp_max_lbl(Ir3, 100000) + 1)),
            Ir4 = xa_be_x64_sp_thread_diamond(Ir3, Lt, Mx, #{}, nil),
            Sp4 = xa_be_x64_fcs_split_pro(Ir4, nil),
            Sc4 = case (Sp4 =:= nil orelse Sp4 =:= []) of
                true -> nil;
                false -> xa_be_x64_sp_scan_rbp(al_nth(2, Sp4), #{}, #{})
            end,
            Bad4 = case (Sc4 =:= nil orelse Sc4 =:= []) of
                true -> nil;
                false -> al_car(Sc4)
            end,
            Ix = xa_be_x64_sp_index_ir(Ir4, 0, #{}, nil),
            Lt4 = xa_be_x64_pp_lbl_tails(Ir4, #{}),
            xa_be_x64_sp_post_polish(al_car(Ix), 0, al_len(al_car(Ix)), al_cdr(Ix), Lt4, Bad4, nil)
    end.

%% Fold `(23 d s)` (`add d, s`) into a directly following `[d+disp]` load or store as a scale-1 SIB op when `d` and flags die.
xa_be_x64_lv_fold_add_sib(D, S, O0, L0) ->
    case ((D =:= 4) orelse
        (D =:= 5) orelse
        (S =:= 4) orelse
        (S =:= 5) orelse
        (not ((L0 band 65536) =:= 0))) of
        true -> nil;
        false ->
            Op0 = al_car(O0),
            DDead = ((L0 band al_wrap((1 bsl (D band 63)))) =:= 0),
            case (((Op0 =:= 11) orelse (Op0 =:= 12)) andalso
                (al_nth(1, O0) =:= D) andalso
                al_truthy(begin
                    Dp = case (Op0 =:= 11) of
                        true -> al_nth(2, O0);
                        false -> al_wrap((0 - al_nth(2, O0)))
                    end,
                    xa_be_x64_i32_fits(Dp)
                end)) of
                true -> [
                    148,
                    D,
                    D,
                    S,
                    0,
                    case (Op0 =:= 11) of
                        true -> al_nth(2, O0);
                        false -> al_wrap((0 - al_nth(2, O0)))
                    end
                ];
                false -> case ((Op0 =:= 14) andalso
                    (al_nth(2, O0) =:= D) andalso
                    ((al_nth(1, O0) =:= D) orelse al_truthy(DDead)) andalso
                    (not (al_nth(1, O0) =:= 4)) andalso
                    (not (al_nth(1, O0) =:= 5)) andalso
                    al_truthy(xa_be_x64_i32_fits(al_nth(3, O0)))) of
                    true -> [148, al_nth(1, O0), D, S, 0, al_nth(3, O0)];
                    false -> case (((Op0 =:= 2) orelse (Op0 =:= 38)) andalso
                        (al_nth(2, O0) =:= D) andalso
                        ((al_nth(1, O0) =:= D) orelse al_truthy(DDead)) andalso
                        al_truthy(xa_be_x64_i32_fits(al_nth(3, O0)))) of
                        true -> Nop = case (Op0 =:= 2) of
                            true -> 187;
                            false -> 40
                        end,
                        Dp_1 = al_nth(3, O0),
                        case (Dp_1 =:= 0) of
                            true -> [Nop, al_nth(1, O0), D, S];
                            false -> [Nop, al_nth(1, O0), D, S, Dp_1]
                        end;
                        false -> case (((Op0 =:= 3) orelse (Op0 =:= 39)) andalso
                            (al_nth(1, O0) =:= D) andalso
                            al_truthy(DDead) andalso
                            (not (al_nth(3, O0) =:= D)) andalso
                            al_truthy(xa_be_x64_i32_fits(al_nth(2, O0)))) of
                            true -> Nop_1 = case (Op0 =:= 3) of
                                true -> 188;
                                false -> 41
                            end,
                            Dp_2 = al_nth(2, O0),
                            case (Dp_2 =:= 0) of
                                true -> [Nop_1, D, S, al_nth(3, O0)];
                                false -> [Nop_1, D, S, al_nth(3, O0), Dp_2]
                            end;
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Fold `(34 a k)` (k in 1..3) into following `(23 d b)`, `(148 d b i 0 disp)`, or (k=3) `(187/188)` scaled SIB op.
xa_be_x64_lv_fold_shl_add(A, K, O0, L0) ->
    case ((not is_number(K)) orelse
        (K < 1) orelse
        (K > 3) orelse
        (A =:= 4) orelse
        (A =:= 5) orelse
        (not ((L0 band 65536) =:= 0))) of
        true -> nil;
        false ->
            Op0 = al_car(O0),
            Ad = ((L0 band al_wrap((1 bsl (A band 63)))) =:= 0),
            case (Op0 =:= 23) of
                true -> D = al_nth(1, O0),
                B = al_nth(2, O0),
                case ((D =:= 4) orelse (D =:= 5) orelse (B =:= 4) orelse (B =:= 5) orelse (D =:= B)) of
                    true -> nil;
                    false -> case (D =:= A) of
                        true -> [148, A, B, A, K, 0];
                        false -> case ((B =:= A) andalso al_truthy(Ad)) of
                            true -> [148, D, D, A, K, 0];
                            false -> nil
                        end
                    end
                end;
                false -> case ((Op0 =:= 148) andalso
                    (al_nth(4, O0) =:= 0) andalso
                    ((al_nth(1, O0) =:= A) orelse al_truthy(Ad))) of
                    true -> B_1 = al_nth(2, O0),
                    Ix = al_nth(3, O0),
                    Other = case ((Ix =:= A) andalso (not (B_1 =:= A))) of
                        true -> B_1;
                        false -> case ((B_1 =:= A) andalso (not (Ix =:= A))) of
                            true -> Ix;
                            false -> -1
                        end
                    end,
                    case ((Other < 0) orelse (Other =:= 5)) of
                        true -> nil;
                        false -> [148, al_nth(1, O0), Other, A, K, al_nth(5, O0)]
                    end;
                    false -> case ((K =:= 3) andalso (Op0 =:= 187) andalso ((al_nth(1, O0) =:= A) orelse al_truthy(Ad))) of
                        true -> B_2 = al_nth(2, O0),
                        Ix_1 = al_nth(3, O0),
                        Dp = xa_idx_disp(O0),
                        Other_1 = case ((Ix_1 =:= A) andalso (not (B_2 =:= A))) of
                            true -> B_2;
                            false -> case ((B_2 =:= A) andalso (not (Ix_1 =:= A))) of
                                true -> Ix_1;
                                false -> -1
                            end
                        end,
                        case ((Other_1 < 0) orelse (Other_1 =:= 5)) of
                            true -> nil;
                            false -> case (Dp =:= 0) of
                                true -> [44, al_nth(1, O0), Other_1, A];
                                false -> [44, al_nth(1, O0), Other_1, A, Dp]
                            end
                        end;
                        false -> case ((K =:= 3) andalso (Op0 =:= 188) andalso al_truthy(Ad) andalso (not (al_nth(3, O0) =:= A))) of
                            true -> B_3 = al_nth(1, O0),
                            Ix_2 = al_nth(2, O0),
                            Dp_1 = xa_idx_disp(O0),
                            Other_2 = case ((Ix_2 =:= A) andalso (not (B_3 =:= A))) of
                                true -> B_3;
                                false -> case ((B_3 =:= A) andalso (not (Ix_2 =:= A))) of
                                    true -> Ix_2;
                                    false -> -1
                                end
                            end,
                            case ((Other_2 < 0) orelse (Other_2 =:= 5)) of
                                true -> nil;
                                false -> case (Dp_1 =:= 0) of
                                    true -> [45, Other_2, A, al_nth(3, O0)];
                                    false -> [45, Other_2, A, al_nth(3, O0), Dp_1]
                                end
                            end;
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Fold `(148 d b idx sc disp1)` into a directly following displacement add/lea or matching-scale SIB load/store.
xa_be_x64_lv_fold_leasib(Ins, O0, L0) ->
    D = al_nth(1, Ins),
    B = al_nth(2, Ins),
    Ix = al_nth(3, Ins),
    Sc = al_nth(4, Ins),
    Dp1 = al_nth(5, Ins),
    Op0 = al_car(O0),
    DDead = ((L0 band al_wrap((1 bsl (D band 63)))) =:= 0),
    case ((B =:= 5) orelse (Ix =:= 4) orelse (Ix =:= 5)) of
        true -> nil;
        false -> case (((Op0 =:= 11) orelse (Op0 =:= 12)) andalso
            (al_nth(1, O0) =:= D) andalso
            ((L0 band 65536) =:= 0)) of
            true -> Sum = (Dp1 + case (Op0 =:= 11) of
    true -> al_nth(2, O0);
    false -> al_wrap((0 - al_nth(2, O0)))
end),
            case al_truthy(xa_be_x64_i32_fits(Sum)) of
                true -> [148, D, B, Ix, Sc, Sum];
                false -> nil
            end;
            false -> case ((Op0 =:= 14) andalso
                (al_nth(2, O0) =:= D) andalso
                ((al_nth(1, O0) =:= D) orelse al_truthy(DDead)) andalso
                (not (al_nth(1, O0) =:= 4)) andalso
                (not (al_nth(1, O0) =:= 5)) andalso
                al_truthy(xa_be_x64_i32_fits((Dp1 + al_nth(3, O0))))) of
                true -> [148, al_nth(1, O0), B, Ix, Sc, (Dp1 + al_nth(3, O0))];
                false -> case (((Op0 =:= 2) orelse (Op0 =:= 38) orelse (Op0 =:= 135) orelse (Op0 =:= 245) orelse (Op0 =:= 261)) andalso
                    (al_nth(2, O0) =:= D) andalso
                    ((al_nth(1, O0) =:= D) orelse al_truthy(DDead)) andalso
                    al_truthy(xa_be_x64_i32_fits((Dp1 + al_nth(3, O0))))) of
                    true -> Sum_1 = (Dp1 + al_nth(3, O0)),
                    Nop = case ((Op0 =:= 2) andalso (Sc =:= 3)) of
                        true -> 44;
                        false -> case ((Op0 =:= 2) andalso (Sc =:= 0)) of
                            true -> 187;
                            false -> case ((Op0 =:= 38) andalso (Sc =:= 0)) of
                                true -> 40;
                                false -> case ((Op0 =:= 245) andalso (Sc =:= 0)) of
                                    true -> 246;
                                    false -> case ((Op0 =:= 135) andalso (Sc =:= 2)) of
                                        true -> 42;
                                        false -> case ((Op0 =:= 135) andalso (Sc =:= 0)) of
                                            true -> 247;
                                            false -> case ((Op0 =:= 261) andalso (Sc =:= 2)) of
                                                true -> 120;
                                                false -> 0
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end,
                    case (Nop =:= 0) of
                        true -> nil;
                        false -> case (Sum_1 =:= 0) of
                            true -> [Nop, al_nth(1, O0), B, Ix];
                            false -> [Nop, al_nth(1, O0), B, Ix, Sum_1]
                        end
                    end;
                    false -> case (((Op0 =:= 3) orelse (Op0 =:= 39) orelse (Op0 =:= 136)) andalso
                        (al_nth(1, O0) =:= D) andalso
                        al_truthy(DDead) andalso
                        (not (al_nth(3, O0) =:= D)) andalso
                        al_truthy(xa_be_x64_i32_fits((Dp1 + al_nth(2, O0))))) of
                        true -> Sum_2 = (Dp1 + al_nth(2, O0)),
                        Nop_1 = case ((Op0 =:= 3) andalso (Sc =:= 3)) of
                            true -> 45;
                            false -> case ((Op0 =:= 3) andalso (Sc =:= 0)) of
                                true -> 188;
                                false -> case ((Op0 =:= 39) andalso (Sc =:= 0)) of
                                    true -> 41;
                                    false -> case ((Op0 =:= 136) andalso (Sc =:= 2)) of
                                        true -> 43;
                                        false -> case ((Op0 =:= 136) andalso (Sc =:= 0)) of
                                            true -> 248;
                                            false -> 0
                                        end
                                    end
                                end
                            end
                        end,
                        case (Nop_1 =:= 0) of
                            true -> nil;
                            false -> case (Sum_2 =:= 0) of
                                true -> [Nop_1, B, Ix, al_nth(3, O0)];
                                false -> [Nop_1, B, Ix, al_nth(3, O0), Sum_2]
                            end
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Match 1..2 consecutive integer `jcc` ops whose targets keep `r` dead for `shl`+`cmp` chain elision.
% local
xa_be_x64_lv_shl_cmp_jccs(R, Xs, Ls, LblToBid, LiveInM, Jn, Acc) ->
    case ((Jn > 0) andalso
        (is_list(Xs) andalso Xs =/= []) andalso
        al_truthy(begin
            X = al_car(Xs),
            case ((al_car(X) =:= 5) orelse (al_car(X) =:= 6)) of
                true ->
                    case al_truthy(xa_be_x64_invertible_cc_p(al_nth(1, X))) of
                        true ->
                            begin
                                Tin = xa_be_x64_lv_tgt_in(al_nth(2, X), LblToBid, LiveInM),
                                ((Tin >= 0) andalso ((Tin band al_wrap((1 bsl (R band 63)))) =:= 0))
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end)) of
        true ->
            xa_be_x64_lv_shl_cmp_jccs(
                R,
                al_cdr(Xs),
                al_cdr(Ls),
                LblToBid,
                LiveInM,
                al_wrap((Jn - 1)),
                al_cons(al_car(Xs), Acc)
            );
        false -> [Acc, Xs, Ls]
    end.

%% Match 1..8 `(10 r K_i)` + `jcc` comparisons right after zero-extended load + `shl r, k` (k in 1..3) with `r` dead at
%% every exit, returning `(list rev-rewritten live-after tail-out tail-lives)` or nil.
xa_be_x64_lv_shl_cmp_chain(R, K, Mask, Xs, Ls, LblToBid, LiveInM, N, Acc) ->
    case ((N =< 0) orelse (Xs =:= nil orelse Xs =:= [])) of
        true -> nil;
        false ->
            X = al_car(Xs),
            Lx = al_car(Ls),
            case ((al_car(X) =:= 10) andalso
                (al_nth(1, X) =:= R) andalso
                al_truthy(begin
                    Imm = al_nth(2, X),
                    (is_number(Imm) andalso (Imm >= 0) andalso ((Imm band Mask) =:= 0))
                end)) of
                true ->
                    Ncmp = [10, R, (al_nth(2, X) bsr (K band 63))],
                    case ((Lx band al_wrap((1 bsl (R band 63)))) =:= 0) of
                        true ->
                            case (al_null(al_cdr(Xs)) orelse
                                (not ((al_car(al_car(al_cdr(Xs))) =:= 5) orelse (al_car(al_car(al_cdr(Xs))) =:= 6))) orelse
                                al_truthy(xa_be_x64_invertible_cc_p(al_nth(1, al_car(al_cdr(Xs)))))) of
                                true -> [al_cons(Ncmp, Acc), Lx, al_cdr(Xs), al_cdr(Ls)];
                                false -> nil
                            end;
                        false ->
                            Jr = xa_be_x64_lv_shl_cmp_jccs(R, al_cdr(Xs), al_cdr(Ls), LblToBid, LiveInM, 2, al_cons(Ncmp, Acc)),
                            case (al_nth(1, Jr) =:= al_cdr(Xs)) of
                                true -> nil;
                                false ->
                                    xa_be_x64_lv_shl_cmp_chain(
                                        R,
                                        K,
                                        Mask,
                                        al_nth(1, Jr),
                                        al_nth(2, Jr),
                                        LblToBid,
                                        LiveInM,
                                        al_wrap((N - 1)),
                                        al_nth(0, Jr)
                                    )
                            end
                    end;
                false -> nil
            end
    end.

%% Return written-GPR bitmask for pure store-free/call-free GPR op inside a cold negative-index stub, or -1 if disallowed.
% local
xa_be_x64_cc_stub_w(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 10; AlCase_1 =:= 22; AlCase_1 =:= 28; AlCase_1 =:= 263 -> 0;
        AlCase_2 when AlCase_2 =:= 1; AlCase_2 =:= 4; AlCase_2 =:= 11; AlCase_2 =:= 12; AlCase_2 =:= 14; AlCase_2 =:= 23; AlCase_2 =:= 24; AlCase_2 =:= 25; AlCase_2 =:= 26; AlCase_2 =:= 27; AlCase_2 =:= 31; AlCase_2 =:= 32; AlCase_2 =:= 33; AlCase_2 =:= 34; AlCase_2 =:= 35; AlCase_2 =:= 36; AlCase_2 =:= 141; AlCase_2 =:= 148; AlCase_2 =:= 163 -> al_wrap((1 bsl (al_nth(1, Ins) band 63)));
        140 -> al_wrap((1 bsl (al_nth(2, Ins) band 63)));
        _ -> -1
    end.

%% Walk at most `lim` pure ops after `(5/6 cc L_cold)` to find an immediate local label `(0 L_ret)` and return `(L_ret . wmask)`.
% local
xa_be_x64_cc_bridge(Xs, Lim, Wmask) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Lim < 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= 0) of
                true -> case al_truthy(xa_be_x64_peep_local_lbl_p(al_car(al_cdr(Ins)))) of
                    true -> al_cons(al_car(al_cdr(Ins)), Wmask);
                    false -> nil
                end;
                false -> case (Lim =:= 0) of
                    true -> nil;
                    false -> W = xa_be_x64_cc_stub_w(Ins),
                    case (W < 0) of
                        true -> nil;
                        false -> xa_be_x64_cc_bridge(al_cdr(Xs), al_wrap((Lim - 1)), (Wmask bor W))
                    end
                end
            end
    end.

%% Walk at most `lim` pure store-free/call-free ops from `(0 L_cold)` to its return jump `(5/6/7 ... L_ret)`.
% local
xa_be_x64_cc_stub_end(Xs, Lim, Wmask) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Lim =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (((Op =:= 5) orelse (Op =:= 6)) andalso al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(2, Ins)))) of
                true -> al_cons(al_nth(2, Ins), Wmask);
                false -> case ((Op =:= 7) andalso al_truthy(xa_be_x64_peep_local_lbl_p(al_car(al_cdr(Ins))))) of
                    true -> al_cons(al_car(al_cdr(Ins)), Wmask);
                    false -> W = xa_be_x64_cc_stub_w(Ins),
                    case (W < 0) of
                        true -> nil;
                        false -> xa_be_x64_cc_stub_end(al_cdr(Xs), al_wrap((Lim - 1)), (Wmask bor W))
                    end
                end
            end
    end.

%% Single linear scan collecting label positions, no-fallthrough flags, jump counts, bridges, and pure cold stubs.
% local
xa_be_x64_cc_scan(Xs, Idx, PrevNf, PosM, NfM, JcntM, BadM, BrM, StM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_vec([PosM, NfM, JcntM, BadM, BrM, StM]);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Op =:= 60) orelse (Op =:= 46)) of
                true -> nil;
                false -> case (Op =:= 0) of
                    true -> Lbl = al_car(al_cdr(Ins)),
                    Pm1 = al_put(PosM, Lbl, Idx),
                    Nf1 = case al_truthy(PrevNf) of
                        true -> al_put(NfM, Lbl, true);
                        false -> NfM
                    end,
                    St1 = case (al_truthy(PrevNf) andalso al_truthy(xa_be_x64_peep_local_lbl_p(Lbl))) of
                        true ->
                            Se = xa_be_x64_cc_stub_end(R1, 8, 0),
                            case (Se =:= nil orelse Se =:= []) of
                                true -> StM;
                                false -> al_put(StM, Lbl, Se)
                            end;
                        false -> StM
                    end,
                    xa_be_x64_cc_scan(R1, al_wrap((Idx + 1)), nil, Pm1, Nf1, JcntM, BadM, BrM, St1);
                    false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                        true -> Tgt = al_nth(2, Ins),
                        Jc1 = al_put(JcntM, Tgt, al_wrap((case maps:is_key(Tgt, JcntM) of
    true -> maps:get(Tgt, JcntM, nil);
    false -> 0
end + 1))),
                        Br1 = case (al_truthy(xa_be_x64_peep_local_lbl_p(Tgt)) andalso (not maps:is_key(Tgt, BrM))) of
                            true ->
                                B = xa_be_x64_cc_bridge(R1, 4, 0),
                                case (B =:= nil orelse B =:= []) of
                                    true -> BrM;
                                    false -> al_put(BrM, Tgt, B)
                                end;
                            false -> BrM
                        end,
                        xa_be_x64_cc_scan(R1, al_wrap((Idx + 1)), nil, PosM, NfM, Jc1, BadM, Br1, StM);
                        false -> case (Op =:= 7) of
                            true -> Tgt_1 = al_car(al_cdr(Ins)),
                            xa_be_x64_cc_scan(
                                R1,
                                al_wrap((Idx + 1)),
                                true,
                                PosM,
                                NfM,
                                al_put(JcntM, Tgt_1, al_wrap((case maps:is_key(Tgt_1, JcntM) of
                                    true -> maps:get(Tgt_1, JcntM, nil);
                                    false -> 0
                                end + 1))),
                                BadM,
                                BrM,
                                StM
                            );
                            false -> case ((Op =:= 8) orelse (Op =:= 9) orelse (Op =:= 17) orelse (Op =:= 47)) of
                                true -> xa_be_x64_cc_scan(
                                    R1,
                                    al_wrap((Idx + 1)),
                                    (Op =:= 8),
                                    PosM,
                                    NfM,
                                    JcntM,
                                    al_put(BadM, al_car(al_cdr(Ins)), true),
                                    BrM,
                                    StM
                                );
                                false -> case ((Op =:= 15) orelse (Op =:= 16)) of
                                    true -> xa_be_x64_cc_scan(
                                        R1,
                                        al_wrap((Idx + 1)),
                                        nil,
                                        PosM,
                                        NfM,
                                        JcntM,
                                        al_put(BadM, al_nth(2, Ins), true),
                                        BrM,
                                        StM
                                    );
                                    false -> xa_be_x64_cc_scan(R1, al_wrap((Idx + 1)), (Op =:= 21), PosM, NfM, JcntM, BadM, BrM, StM)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Populate `pred-m` with `('cold-clob . mask)` for every cold-return diamond label `L_ret` proved store-free.
% local
xa_be_x64_cc_fill(Ks, PosM, NfM, JcntM, BadM, BrM, StM, Ref0, PredM) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> PredM;
        false ->
            Lc = al_car(Ks),
            Se = maps:get(Lc, StM, nil),
            Lr = al_car(Se),
            Br = maps:get(Lc, BrM, nil),
            case (maps:is_key(Lc, NfM) andalso
                (maps:get(Lc, JcntM, nil) =:= 1) andalso
                (not maps:is_key(Lc, BadM)) andalso
                (not maps:is_key(Lc, Ref0)) andalso
                (not (Br =:= nil orelse Br =:= [])) andalso
                (al_car(Br) =:= Lr) andalso
                (maps:get(Lr, JcntM, nil) =:= 1) andalso
                (not maps:is_key(Lr, BadM)) andalso
                (not maps:is_key(Lr, Ref0)) andalso
                maps:is_key(Lr, PosM) andalso
                maps:is_key(Lc, PosM) andalso
                (maps:get(Lr, PosM, nil) < maps:get(Lc, PosM, nil))) of
                true ->
                    xa_be_x64_cc_fill(
                        al_cdr(Ks),
                        PosM,
                        NfM,
                        JcntM,
                        BadM,
                        BrM,
                        StM,
                        Ref0,
                        al_put(PredM, Lr, al_cons('cold-clob', (al_cdr(Se) bor al_cdr(Br))))
                    );
                false -> xa_be_x64_cc_fill(al_cdr(Ks), PosM, NfM, JcntM, BadM, BrM, StM, Ref0, PredM)
            end
    end.

%% Record `('cold-clob . gpr-mask)` in `pred-m` for every bounds-check cold-return diamond so peep preserves
%% `slot-m` and `copy-m` across unmodified registers.
xa_be_x64_peep_cold_clobs(Xs, Ref0, PredM) ->
    R0 = case (Ref0 =:= nil orelse Ref0 =:= []) of
        true -> #{};
        false -> Ref0
    end,
    Pm = case (PredM =:= nil orelse PredM =:= []) of
        true -> #{};
        false -> PredM
    end,
    Sc = xa_be_x64_cc_scan(Xs, 0, nil, #{}, #{}, #{}, #{}, #{}, #{}),
    case ((Sc =:= nil orelse Sc =:= []) orelse (al_len(al_at(Sc, 5)) =:= 0)) of
        true -> Pm;
        false ->
            xa_be_x64_cc_fill(
                maps:keys(al_at(Sc, 5)),
                al_at(Sc, 0),
                al_at(Sc, 1),
                al_at(Sc, 2),
                al_at(Sc, 3),
                al_at(Sc, 4),
                al_at(Sc, 5),
                R0,
                Pm
            )
    end.

%% Filter `copy-m` dropping any entry touching a GPR in `mask` (without relinking).
% local
xa_be_x64_peep_cm_mask(Mask, Al, Acc) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> Acc;
        false ->
            P = al_car(Al),
            xa_be_x64_peep_cm_mask(
                Mask,
                al_cdr(Al),
                case (((Mask band al_wrap((1 bsl (al_car(P) band 63)))) =:= 0) andalso
                    ((Mask band al_wrap((1 bsl (al_cdr(P) band 63)))) =:= 0)) of
                    true -> al_cons(P, Acc);
                    false -> Acc
                end
            )
    end.

%% Filter `slot-m` dropping any entry cached in a GPR in `mask`.
% local
xa_be_x64_peep_sm_mask(Mask, Al, Acc) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> Acc;
        false ->
            P = al_car(Al),
            xa_be_x64_peep_sm_mask(
                Mask,
                al_cdr(Al),
                case ((Mask band al_wrap((1 bsl (al_cdr(P) band 63)))) =:= 0) of
                    true -> al_cons(P, Acc);
                    false -> Acc
                end
            )
    end.

%% Drop every `copy-m` and `slot-m` entry mentioning any GPR bit set in `mask`, returning `(cm . sm)`.
xa_be_x64_peep_kill_mask(Mask, Cm, Sm) ->
    case (Mask =:= 0) of
        true -> al_cons(Cm, Sm);
        false ->
            al_cons(case (Cm =:= nil orelse Cm =:= []) of
    true -> nil;
    false -> xa_be_x64_peep_cm_mask(Mask, Cm, nil)
end, case (Sm =:= nil orelse Sm =:= []) of
    true -> nil;
    false -> xa_be_x64_peep_sm_mask(Mask, Sm, nil)
end)
    end.

%% True when `xs` has zero direct `jcc`/`jmp` edges targeting `"rt_prim_oob"` and every `(9 "rt_prim_oob")` call is
%% immediately followed by `(75)` (`pause` unreachable trap tail).
xa_be_x64_trap_call_only_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case (((Op =:= 5) orelse (Op =:= 6)) andalso (al_nth(2, Ins) =:= "rt_prim_oob")) of
                true -> nil;
                false -> case (((Op =:= 7) orelse (Op =:= 8)) andalso (al_nth(1, Ins) =:= "rt_prim_oob")) of
                    true -> nil;
                    false -> case ((Op =:= 9) andalso (al_nth(1, Ins) =:= "rt_prim_oob")) of
                        true -> case ((is_list(R1) andalso R1 =/= []) andalso (al_car(R1) =:= [75])) of
                            true -> xa_be_x64_trap_call_only_p(al_cdr(R1));
                            false -> nil
                        end;
                        false -> xa_be_x64_trap_call_only_p(R1)
                    end
                end
            end
    end.

%% Find maximum numeric local label in `xs` and detect whether `xs` establishes an `rbp` frame (`(18 5) (1 5 4)`).
% local
xa_be_x64_trap_scan(Xs, Mx, Framed, Prev) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(Mx, Framed);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            Mx1 = case ((Op =:= 0) andalso is_number(al_nth(1, Ins)) andalso (al_nth(1, Ins) > Mx)) of
                true -> al_nth(1, Ins);
                false -> Mx
            end,
            Fr1 = case Framed of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((Ins =:= [1, 5, 4]) andalso (Prev =:= [18, 5]))
            end,
            xa_be_x64_trap_scan(al_cdr(Xs), Mx1, Fr1, Ins)
    end.

%% Rewrite any collapsed `jcc`/`jmp "rt_prim_oob"` to target local stub label `stub-lbl`, tracking whether any matched.
% local
xa_be_x64_trap_redir(Xs, StubLbl, Hit, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Acc), Hit);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (((Op =:= 5) orelse (Op =:= 6)) andalso (al_nth(2, Ins) =:= "rt_prim_oob")) of
                true -> xa_be_x64_trap_redir(al_cdr(Xs), StubLbl, true, al_cons([Op, al_nth(1, Ins), StubLbl], Acc));
                false -> case (((Op =:= 7) orelse (Op =:= 8)) andalso (al_nth(1, Ins) =:= "rt_prim_oob")) of
                    true -> xa_be_x64_trap_redir(al_cdr(Xs), StubLbl, true, al_cons([Op, StubLbl], Acc));
                    false -> xa_be_x64_trap_redir(al_cdr(Xs), StubLbl, Hit, al_cons(Ins, Acc))
                end
            end
    end.

%% Opt-in freestanding trap-call preservation (`keep-call-trap-p`, default `nil`): no-op on hosted builds so preassembled
%% templates stay byte-identical; when true, redirects any collapsed `jcc`/`jmp "rt_prim_oob"` through a local call stub.
xa_be_x64_peep_keep_call_trap(Ir, KeepCallTrapP) ->
    case ((KeepCallTrapP =:= nil orelse KeepCallTrapP =:= []) orelse
        al_truthy(xa_be_x64_trap_call_only_p(Ir))) of
        true -> Ir;
        false ->
            Sc = xa_be_x64_trap_scan(Ir, 10000, nil, nil),
            StubLbl = al_wrap((al_car(Sc) + 1)),
            Framed = al_cdr(Sc),
            Rd = xa_be_x64_trap_redir(Ir, StubLbl, nil, nil),
            Stub = case al_truthy(Framed) of
                true -> [[0, StubLbl], [9, "rt_prim_oob"], [75]];
                false -> [[0, StubLbl], [18, 5], [1, 5, 4], [9, "rt_prim_oob"], [75]]
            end,
            Out = case al_truthy(al_cdr(Rd)) of
                true -> xa_append_fast(al_car(Rd), Stub);
                false -> al_car(Rd)
            end,
            case al_truthy(xa_be_x64_trap_call_only_p(Out)) of
                true -> Out;
                false -> error("xa-be-x64-peep-keep-call-trap: call rt_prim_oob missing trailing (75) trap tail")
            end
    end.

%% Emit a first-class 256-bit AVX2 packed 64-bit integer binop (`xor`/`add`/`sub`/`or`/`and`) on `(d, s1, s2)`.
xa_be_x64_avx_v256_bin(Op, D, S1, S2) ->
    case Op of
        'xor' -> [113, D, S1, S2];
        add -> [172, D, S1, S2];
        sub -> [249, D, S1, S2];
        'or' -> [174, D, S1, S2];
        _ -> [250, D, S1, S2]
    end.

%% Emit a first-class 64-bit scalar GPR binop (`xor`/`add`/`sub`/`or`/`and`/`mul`) on `(d, s)`.
xa_be_x64_avx_sc_bin(Op, D, S) ->
    case Op of
        'xor' -> [27, D, S];
        add -> [23, D, S];
        sub -> [24, D, S];
        'or' -> [25, D, S];
        'and' -> [26, D, S];
        _ -> [37, D, S]
    end.

%% Broadcast 64-bit GPR `r` into all four 64-bit lanes of `ymm_y` (`vmovq xmm_y, r; vpbroadcastq ymm_y, xmm_y`).
xa_be_x64_avx_v256_bcast(Y, R, Acc) ->
    [[256, Y, Y] | al_cons([259, Y, R], Acc)].

%% Broadcast 64-bit immediate `k` into all four 64-bit lanes of `ymm_y` via scratch GPR `tmp`.
xa_be_x64_avx_v256_bcast_imm(Y, K, Tmp, Acc) ->
    xa_be_x64_avx_v256_bcast(Y, Tmp, al_cons([4, Tmp, K], Acc)).

%% Insert integer `x` into ascending list `xs` (length <= 12).
% local
% -spec xa_be_x64_avx_ins_int(integer(), any(), any()) -> any().
xa_be_x64_avx_ins_int(X, Xs, RevPfx) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (X =< al_car(Xs))) of
        true -> xa_rev_prepend(RevPfx, al_cons(X, Xs));
        false -> xa_be_x64_avx_ins_int(X, al_cdr(Xs), al_cons(al_car(Xs), RevPfx))
    end.

%% Sort a short integer list `xs` into ascending order.
% local
xa_be_x64_avx_sort_ints(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_be_x64_avx_sort_ints(al_cdr(Xs), xa_be_x64_avx_ins_int(al_car(Xs), Acc, nil))
    end.

%% True when two affine tuples `a` and `b` represent the same multiset sum `(base, pos, neg, imm)`.
% local
xa_be_x64_avx_aff_eq_p(A, B) ->
    ((al_nth(0, A) =:= al_nth(0, B)) andalso
        (al_nth(3, A) =:= al_nth(3, B)) andalso
        (xa_be_x64_avx_sort_ints(al_nth(1, A), nil) =:= xa_be_x64_avx_sort_ints(al_nth(1, B), nil)) andalso
        (xa_be_x64_avx_sort_ints(al_nth(2, A), nil) =:= xa_be_x64_avx_sort_ints(al_nth(2, B), nil))).

%% Halve a sorted register multiset `rs` when every element occurs in adjacent pairs, else `(cons nil nil)`.
% local
xa_be_x64_avx_half_rs(Rs, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (al_null(al_cdr(Rs)) orelse (not (al_car(Rs) =:= al_car(al_cdr(Rs))))) of
            true -> [nil];
            false -> xa_be_x64_avx_half_rs(al_cdr(al_cdr(Rs)), al_cons(al_car(Rs), Acc))
        end
    end.

%% Compute `D / 2` for an invariant affine tuple `d = (nil pos neg imm)`, or nil if not structurally even.
xa_be_x64_avx_aff_half(D) ->
    case ((D =:= nil orelse D =:= []) orelse
        (not al_null(al_nth(0, D))) orelse
        (not ((al_nth(3, D) band 1) =:= 0))) of
        true -> nil;
        false ->
            Hp = xa_be_x64_avx_half_rs(xa_be_x64_avx_sort_ints(al_nth(1, D), nil), nil),
            Hn = case al_truthy(al_car(Hp)) of
                true -> xa_be_x64_avx_half_rs(xa_be_x64_avx_sort_ints(al_nth(2, D), nil), nil);
                false -> [nil]
            end,
            case al_truthy(al_car(Hn)) of
                true ->
                    Im = al_nth(3, D),
                    Him = case (Im < 0) of
                        true -> al_wrap((0 - (al_wrap((0 - Im)) bsr 1)));
                        false -> (Im bsr 1)
                    end,
                    [nil, al_cdr(Hp), al_cdr(Hn), Him];
                false -> nil
            end
    end.

%% Return `step2 = D / 2` when `(o0, o1, o2, o3, D)` satisfies `o2 = o0+step2`, `o3 = o1+step2`, `D = 2*step2`, else nil.
xa_be_x64_avx_step2(O0, O1, O2, O3, D) ->
    H = xa_be_x64_avx_aff_half(D),
    case (H =:= nil orelse H =:= []) of
        true -> nil;
        false ->
            C2 = xa_be_x64_avx_aff_comb(O0, H, 1),
            C3 = xa_be_x64_avx_aff_comb(O1, H, 1),
            case ((not (C2 =:= nil orelse C2 =:= [])) andalso
                (not (C3 =:= nil orelse C3 =:= [])) andalso
                al_truthy(xa_be_x64_avx_aff_eq_p(C2, O2)) andalso
                al_truthy(xa_be_x64_avx_aff_eq_p(C3, O3))) of
                true -> H;
                false -> nil
            end
    end.

%% Scale 4-lane `ymm_y` (`y >= 2`) by small positive factor `k` (`1`, `2`, `3`, or `4`) using `vpaddq` and scratch `ymm0`.
% -spec xa_be_x64_avx_scale_y(any(), integer(), any()) -> any().
xa_be_x64_avx_scale_y(Y, K, Acc) ->
    case K of
        2 -> al_cons([172, Y, Y, Y], Acc);
        3 -> [[172, Y, Y, 0] | al_cons([172, 0, Y, Y], Acc)];
        4 -> [[172, Y, Y, Y] | al_cons([172, Y, Y, Y], Acc)];
        _ -> Acc
    end.

%% Prescan `xs`: fail closed on any XMM/YMM op, indirect jump (60), or data label (47); require a backward local jcc.
% local
xa_be_x64_avx_fn_prescan(Xs, Seen, HasBack) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> HasBack;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 60) orelse (Op =:= 47)) of
                true -> nil;
                false -> case (Op =:= 0) of
                    true -> L = al_nth(1, Ins),
                    xa_be_x64_avx_fn_prescan(
                        al_cdr(Xs),
                        case al_truthy(xa_be_x64_peep_local_lbl_p(L)) of
                            true -> al_put(Seen, L, true);
                            false -> Seen
                        end,
                        HasBack
                    );
                    false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                        true -> Tgt = al_nth(2, Ins),
                        xa_be_x64_avx_fn_prescan(
                            al_cdr(Xs),
                            Seen,
                            case HasBack of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_truthy(xa_be_x64_peep_local_lbl_p(Tgt)) of
                                        true ->
                                            maps:is_key(Tgt, Seen);
                                        false -> nil
                                    end
                            end
                        );
                        false -> case ((not (Op =:= 7)) andalso
                            (not (Op =:= 8)) andalso
                            (not (Op =:= 9)) andalso
                            (not (Op =:= 21)) andalso
                            (not (xa_be_x64_xs_class(Op) =:= 0))) of
                            true -> nil;
                            false -> xa_be_x64_avx_fn_prescan(al_cdr(Xs), Seen, HasBack)
                        end
                    end
                end
            end
    end.

%% True when normalized rep string `rep` lives in an XMM/YMM register (`'fp` or `'simd`).
% local
xa_be_x64_avx_xmm_rep_p(Rep) ->
    case (Rep =:= nil orelse Rep =:= []) of
        true -> nil;
        false ->
            Rk = xa_air_ra_rep_kind(Rep),
            ((Rk =:= fp) orelse (Rk =:= simd))
    end.

%% True when any entry in rep vector `v[i..n)` lives in an XMM/YMM register.
% local
xa_be_x64_avx_vrep_vec_xmm_p(V, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_avx_xmm_rep_p(al_at(V, I))) of
            true -> true;
            false -> xa_be_x64_avx_vrep_vec_xmm_p(V, al_wrap((I + 1)), N)
        end
    end.

%% True when any key in `ks` maps to an XMM/YMM rep in `m`.
% local
xa_be_x64_avx_vrep_map_xmm_p(M, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_avx_xmm_rep_p(maps:get(al_car(Ks), M, nil))) of
            true -> true;
            false -> xa_be_x64_avx_vrep_map_xmm_p(M, al_cdr(Ks))
        end
    end.

%% True when any return type in `rets` lives in an XMM/YMM register.
% local
xa_be_x64_avx_rets_xmm_p(Rets) ->
    case (Rets =:= nil orelse Rets =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_avx_xmm_rep_p(xa_air_ra_norm_rep(al_car(Rets)))) of
            true -> true;
            false -> xa_be_x64_avx_rets_xmm_p(al_cdr(Rets))
        end
    end.

%% True when `air-fn` or `fr` carries any FP/SIMD parameter, return, or vreg that could stay live in XMM with zero XMM ops.
% local
xa_be_x64_avx_fn_has_xmm_p(AirFn, Fr) ->
    Vm = case (Fr =:= nil orelse Fr =:= []) of
        true -> nil;
        false -> xa_be_x64_fr_vrep_m(Fr)
    end,
    case (al_cdr(xa_be_x64_count_params_kinds(xa_air_fn_params(AirFn), 0, 0)) > 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_be_x64_avx_rets_xmm_p(xa_air_fn_rets(AirFn)) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Vm =:= nil orelse Vm =:= []) of
                        true -> nil;
                        false -> case (is_tuple(Vm) andalso element(1, Vm) =:= al_vec) of
                            true -> xa_be_x64_avx_vrep_vec_xmm_p(Vm, 0, al_len(Vm));
                            false -> xa_be_x64_avx_vrep_map_xmm_p(Vm, maps:keys(Vm))
                        end
                    end
            end
    end.

%% True when `ir` is an eligible SysV non-runtime user function safe for Hybrid Scalar + SSE2/SSSE3 loop vectorization.
xa_be_x64_avx_fn_ok_p(Ir, AirFn, Fr, Cmod) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse
        (AirFn =:= nil orelse AirFn =:= []) orelse
        (Cmod =:= nil orelse Cmod =:= []) orelse
        al_truthy(xa_cmod_sandbox_p(Cmod)) orelse
        al_truthy(xa_tgt_win64_abi_p(xa_cmod_target_desc(Cmod))) orelse
        al_truthy(xa_be_x64_fr_has_simd(Fr)) orelse
        al_truthy(xa_be_x64_avx_fn_has_xmm_p(AirFn, Fr)) orelse
        al_truthy(xa_dws_ir_marked_p(Ir))) of
        true -> nil;
        false ->
            Fname = xa_air_fn_name(AirFn),
            Attrs = xa_air_fn_attrs(AirFn),
            case ((is_list(Fname) andalso (al_len(Fname) >= 3) andalso al_truthy(string_eq_at(Fname, 0, "rt_"))) orelse
                al_truthy(xa_air_v_has_attr_p(Attrs, "no-tc")) orelse
                al_truthy(xa_air_v_has_attr_p(Attrs, "isr")) orelse
                al_truthy(xa_air_v_has_attr_p(Attrs, "opt-size")) orelse
                al_truthy(xa_air_v_has_attr_p(Attrs, "no-loop-vec"))) of
                true -> nil;
                false -> xa_be_x64_avx_fn_prescan(Ir, #{}, nil)
            end
    end.

%% True when `ins` mentions GPR `r` (only pure ALU ops appear in candidate loop bodies).
% local
xa_be_x64_avx_body_uses_r_p(Ins, R) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 1; AlCase_1 =:= 23; AlCase_1 =:= 24; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 37; AlCase_1 =:= 163 -> ((al_nth(1, Ins) =:= R) orelse (al_nth(2, Ins) =:= R));
        AlCase_2 when AlCase_2 =:= 4; AlCase_2 =:= 11; AlCase_2 =:= 12; AlCase_2 =:= 31; AlCase_2 =:= 32; AlCase_2 =:= 33; AlCase_2 =:= 34; AlCase_2 =:= 35; AlCase_2 =:= 61; AlCase_2 =:= 62; AlCase_2 =:= 183 -> (al_nth(1, Ins) =:= R);
        AlCase_3 when AlCase_3 =:= 14; AlCase_3 =:= 77 -> ((al_nth(1, Ins) =:= R) orelse (al_nth(2, Ins) =:= R));
        148 -> ((al_nth(1, Ins) =:= R) orelse (al_nth(2, Ins) =:= R) orelse (al_nth(3, Ins) =:= R));
        _ -> true
    end.

%% True when any instruction in list `xs` mentions GPR `r` (conservative on unknown ops).
% local
xa_be_x64_avx_list_uses_r_p(Xs, R) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_avx_body_uses_r_p(al_car(Xs), R)) of
            true -> true;
            false -> xa_be_x64_avx_list_uses_r_p(al_cdr(Xs), R)
        end
    end.

%% Find a single `(11/14 cnt step)` (when `inc-p`) or `(12 cnt step)` (when not `inc-p`) within `fuel` ops of latch,
%% optionally allowing one trailing exit copy `(1 copy-r cnt)` after the increment.
%% Returns `(list step cleaned-rev-body copy-r)` or nil (`copy-r` is `-1` when absent).
% local
% -spec xa_be_x64_avx_find_cnt_step(any(), any(), any(), integer(), any(), any()) -> any().
xa_be_x64_avx_find_cnt_step(Rev, Cnt, IncP, Fuel, CopyR, Skipped) ->
    case ((Rev =:= nil orelse Rev =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Rev),
            Op = al_car(Ins),
            case (al_truthy(IncP) andalso
                (Op =:= 11) andalso
                (al_nth(1, Ins) =:= Cnt) andalso
                is_number(al_nth(2, Ins)) andalso
                (al_nth(2, Ins) > 0) andalso
                (al_nth(2, Ins) =< 131072)) of
                true -> [al_nth(2, Ins), xa_rev_prepend(Skipped, al_cdr(Rev)), CopyR];
                false -> case (al_truthy(IncP) andalso
                    (Op =:= 14) andalso
                    (al_nth(1, Ins) =:= Cnt) andalso
                    (al_nth(2, Ins) =:= Cnt) andalso
                    is_number(al_nth(3, Ins)) andalso
                    (al_nth(3, Ins) > 0) andalso
                    (al_nth(3, Ins) =< 131072)) of
                    true -> [al_nth(3, Ins), xa_rev_prepend(Skipped, al_cdr(Rev)), CopyR];
                    false -> case ((not al_truthy(IncP)) andalso
                        (Op =:= 12) andalso
                        (al_nth(1, Ins) =:= Cnt) andalso
                        is_number(al_nth(2, Ins)) andalso
                        (al_nth(2, Ins) > 0) andalso
                        (al_nth(2, Ins) =< 131072)) of
                        true -> [al_nth(2, Ins), xa_rev_prepend(Skipped, al_cdr(Rev)), CopyR];
                        false -> case ((not al_truthy(IncP)) andalso
                            (Op =:= 14) andalso
                            (al_nth(1, Ins) =:= Cnt) andalso
                            (al_nth(2, Ins) =:= Cnt) andalso
                            is_number(al_nth(3, Ins)) andalso
                            (al_nth(3, Ins) < 0) andalso
                            (al_nth(3, Ins) >= -131072)) of
                            true -> [al_wrap((0 - al_nth(3, Ins))), xa_rev_prepend(Skipped, al_cdr(Rev)), CopyR];
                            false -> case ((CopyR < 0) andalso
                                (Op =:= 1) andalso
                                (al_nth(2, Ins) =:= Cnt) andalso
                                (not (al_nth(1, Ins) =:= Cnt)) andalso
                                (not (al_nth(1, Ins) =:= 4)) andalso
                                (not (al_nth(1, Ins) =:= 5)) andalso
                                (not al_truthy(xa_be_x64_avx_list_uses_r_p(Skipped, al_nth(1, Ins))))) of
                                true -> xa_be_x64_avx_find_cnt_step(al_cdr(Rev), Cnt, IncP, al_wrap((Fuel - 1)), al_nth(1, Ins), Skipped);
                                false -> case al_truthy(xa_be_x64_avx_body_uses_r_p(Ins, Cnt)) of
                                    true -> nil;
                                    false -> xa_be_x64_avx_find_cnt_step(
                                        al_cdr(Rev),
                                        Cnt,
                                        IncP,
                                        al_wrap((Fuel - 1)),
                                        CopyR,
                                        al_cons(Ins, Skipped)
                                    )
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Match a counted-loop latch ending in `jcc = (5/6 cc lbl)` on reversed loop instructions `rev-before-jcc`.
%% Returns `(list kind cnt step lim body-fwd copy-r)` where `kind` is `'js`, `'jl-r`, `'jl-m`, `'jl-i`, `'jg`, or `'jne1`,
%% and `copy-r` is `-1` or a GPR assigned `cnt` right after the counter step for the exit edge; else nil.
xa_be_x64_avx_match_latch(RevBeforeJcc, Jcc) ->
    case (RevBeforeJcc =:= nil orelse RevBeforeJcc =:= []) of
        true -> nil;
        false ->
            Cc = al_nth(1, Jcc),
            I0 = al_car(RevBeforeJcc),
            Op0 = al_car(I0),
            R0 = al_cdr(RevBeforeJcc),
            case (Cc =:= "s") of
                true -> case ((Op0 =:= 11) andalso
                    (not (al_nth(1, I0) =:= 4)) andalso
                    (not (al_nth(1, I0) =:= 5)) andalso
                    is_number(al_nth(2, I0)) andalso
                    (al_nth(2, I0) > 0) andalso
                    (al_nth(2, I0) =< 131072)) of
                    true -> [js, al_nth(1, I0), al_nth(2, I0), nil, lists:reverse(R0), -1];
                    false -> case ((Op0 =:= 28) andalso
                        (al_nth(1, I0) =:= al_nth(2, I0)) andalso
                        (not (al_nth(1, I0) =:= 4)) andalso
                        (not (al_nth(1, I0) =:= 5))) of
                        true -> F = xa_be_x64_avx_find_cnt_step(R0, al_nth(1, I0), true, 5, -1, nil),
                        case (F =:= nil orelse F =:= []) of
                            true -> nil;
                            false -> [js, al_nth(1, I0), al_nth(0, F), nil, lists:reverse(al_nth(1, F)), al_nth(2, F)]
                        end;
                        false -> nil
                    end
                end;
                false -> case (Cc =:= "l") of
                    true -> case ((Op0 =:= 22) andalso
                        (not (al_nth(1, I0) =:= al_nth(2, I0))) andalso
                        (not (al_nth(1, I0) =:= 4)) andalso
                        (not (al_nth(1, I0) =:= 5)) andalso
                        (not (al_nth(2, I0) =:= 4)) andalso
                        (not (al_nth(2, I0) =:= 5))) of
                        true -> Cnt = al_nth(1, I0),
                        Lr = al_nth(2, I0),
                        SpLd = ((is_list(R0) andalso R0 =/= []) andalso
                            (al_car(al_car(R0)) =:= 2) andalso
                            (al_nth(1, al_car(R0)) =:= Lr) andalso
                            (al_nth(2, al_car(R0)) =:= 5) andalso
                            is_number(al_nth(3, al_car(R0))) andalso
                            (al_nth(3, al_car(R0)) < 0)),
                        case al_truthy(SpLd) of
                            true ->
                                F_1 = xa_be_x64_avx_find_cnt_step(al_cdr(R0), Cnt, true, 5, -1, nil),
                                case ((F_1 =:= nil orelse F_1 =:= []) orelse (al_nth(2, F_1) =:= Lr)) of
                                    true -> nil;
                                    false ->
                                        [
                                            'jl-m',
                                            Cnt,
                                            al_nth(0, F_1),
                                            al_cons(al_nth(3, al_car(R0)), Lr),
                                            lists:reverse(al_nth(1, F_1)),
                                            al_nth(2, F_1)
                                        ]
                                end;
                            false ->
                                F_2 = xa_be_x64_avx_find_cnt_step(R0, Cnt, true, 5, -1, nil),
                                case ((F_2 =:= nil orelse F_2 =:= []) orelse (al_nth(2, F_2) =:= Lr)) of
                                    true -> nil;
                                    false -> ['jl-r', Cnt, al_nth(0, F_2), Lr, lists:reverse(al_nth(1, F_2)), al_nth(2, F_2)]
                                end
                        end;
                        false -> case ((Op0 =:= 10) andalso
                            (not (al_nth(1, I0) =:= 4)) andalso
                            (not (al_nth(1, I0) =:= 5)) andalso
                            is_number(al_nth(2, I0)) andalso
                            al_truthy(xa_be_x64_i32_fits(al_nth(2, I0)))) of
                            true -> F_3 = xa_be_x64_avx_find_cnt_step(R0, al_nth(1, I0), true, 5, -1, nil),
                            case (F_3 =:= nil orelse F_3 =:= []) of
                                true -> nil;
                                false ->
                                    [
                                        'jl-i',
                                        al_nth(1, I0),
                                        al_nth(0, F_3),
                                        al_nth(2, I0),
                                        lists:reverse(al_nth(1, F_3)),
                                        al_nth(2, F_3)
                                    ]
                            end;
                            false -> nil
                        end
                    end;
                    false -> case ((Cc =:= "g") andalso
                        (Op0 =:= 12) andalso
                        (not (al_nth(1, I0) =:= 4)) andalso
                        (not (al_nth(1, I0) =:= 5)) andalso
                        is_number(al_nth(2, I0)) andalso
                        (al_nth(2, I0) > 0) andalso
                        (al_nth(2, I0) =< 131072)) of
                        true -> [jg, al_nth(1, I0), al_nth(2, I0), nil, lists:reverse(R0), -1];
                        false -> case ((Cc =:= "ne") andalso
                            (Op0 =:= 12) andalso
                            (not (al_nth(1, I0) =:= 4)) andalso
                            (not (al_nth(1, I0) =:= 5)) andalso
                            (al_nth(2, I0) =:= 1)) of
                            true -> [jne1, al_nth(1, I0), 1, nil, lists:reverse(R0), -1];
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Hash-cons a symbolic DAG node `spec` into `(nodes-rev . (next-id . node-m))`, returning `(id . new-st)`.
% local
xa_be_x64_avx_intern(Spec, St) ->
    Nodes = al_car(St),
    Nid = al_car(al_cdr(St)),
    Nm = al_cdr(al_cdr(St)),
    Hit = maps:get(Spec, Nm, nil),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> al_cons(Hit, St);
        false -> [Nid | [al_cons(Spec, Nodes) | al_cons(al_wrap((Nid + 1)), al_put(Nm, Spec, Nid))]]
    end.

%% Initialize symbolic environment for GPRs `0..15` with nodes `(init 0)..(init 15)`.
% local
xa_be_x64_avx_init_sym(R, Env, Nodes, Nm) ->
    case (R >= 16) of
        true -> [xa_air_list_to_vec(lists:reverse(Env)), [Nodes | al_cons(16, Nm)]];
        false ->
            Sp = [init, R],
            xa_be_x64_avx_init_sym(al_wrap((R + 1)), al_cons(R, Env), al_cons(Sp, Nodes), al_put(Nm, Sp, R))
    end.

%% Record upward-exposed read of GPR `r` (only if not yet in `def-m`).
% local
xa_be_x64_avx_read_bit(R, DefM, UseM) ->
    B = al_wrap((1 bsl (R band 63))),
    case ((DefM band B) =:= 0) of
        true -> (UseM bor B);
        false -> UseM
    end.

%% Symbolically execute one pure 64-bit integer instruction, returning `(list env st def-m use-m)` or nil.
% local
xa_be_x64_avx_sym_step(Ins, Env, St, DefM, UseM, Cnt, LimR) ->
    Op = al_car(Ins),
    case ((Op =:= 51) orelse (Op =:= 191)) of
        true -> [Env, St, DefM, UseM];
        false ->
            D = al_nth(1, Ins),
            BadD = ((not is_number(D)) orelse
                (D < 0) orelse
                (D >= 16) orelse
                (D =:= 4) orelse
                (D =:= 5) orelse
                (D =:= Cnt) orelse
                (is_number(LimR) andalso (D =:= LimR))),
            case al_truthy(BadD) of
                true -> nil;
                false ->
                    case Op of
                        1 -> S = al_nth(2, Ins),
                        case ((S =:= 4) orelse (S =:= 5) orelse (S =:= Cnt)) of
                            true -> nil;
                            false ->
                                U1 = xa_be_x64_avx_read_bit(S, DefM, UseM),
                                [vec_set(Env, D, al_at(Env, S)), St, (DefM bor al_wrap((1 bsl (D band 63)))), U1]
                        end;
                        4 -> K = al_nth(2, Ins),
                        case ((not is_number(K)) orelse is_float(K)) of
                            true -> nil;
                            false ->
                                N = xa_be_x64_avx_intern([const, K], St),
                                [vec_set(Env, D, al_car(N)), al_cdr(N), (DefM bor al_wrap((1 bsl (D band 63)))), UseM]
                        end;
                        163 -> case (not (D =:= al_nth(2, Ins))) of
                            true -> nil;
                            false ->
                                N_1 = xa_be_x64_avx_intern([const, 0], St),
                                [vec_set(Env, D, al_car(N_1)), al_cdr(N_1), (DefM bor al_wrap((1 bsl (D band 63)))), UseM]
                        end;
                        AlCase_1 when AlCase_1 =:= 11; AlCase_1 =:= 12; AlCase_1 =:= 31; AlCase_1 =:= 32; AlCase_1 =:= 33 -> K_1 = al_nth(2, Ins),
                        case ((not is_number(K_1)) orelse is_float(K_1)) of
                            true -> nil;
                            false ->
                                U1_1 = xa_be_x64_avx_read_bit(D, DefM, UseM),
                                Ck = xa_be_x64_avx_intern([const, K_1], St),
                                Kop = case Op of
                                    11 -> add;
                                    12 -> sub;
                                    31 -> 'and';
                                    32 -> 'or';
                                    _ -> 'xor'
                                end,
                                N_2 = xa_be_x64_avx_intern([Kop, al_at(Env, D), al_car(Ck)], al_cdr(Ck)),
                                [vec_set(Env, D, al_car(N_2)), al_cdr(N_2), (DefM bor al_wrap((1 bsl (D band 63)))), U1_1]
                        end;
                        AlCase_2 when AlCase_2 =:= 34; AlCase_2 =:= 35; AlCase_2 =:= 183 -> K_2 = al_nth(2, Ins),
                        case ((not is_number(K_2)) orelse (K_2 < 0) orelse (K_2 > 63)) of
                            true -> nil;
                            false ->
                                U1_2 = xa_be_x64_avx_read_bit(D, DefM, UseM),
                                Sop = case Op of
                                    34 -> shl;
                                    35 -> shr;
                                    _ -> ror
                                end,
                                case (K_2 =:= 0) of
                                    true -> [Env, St, (DefM bor al_wrap((1 bsl (D band 63)))), U1_2];
                                    false ->
                                        N_3 = xa_be_x64_avx_intern([Sop, al_at(Env, D), K_2], St),
                                        [vec_set(Env, D, al_car(N_3)), al_cdr(N_3), (DefM bor al_wrap((1 bsl (D band 63)))), U1_2]
                                end
                        end;
                        AlCase_3 when AlCase_3 =:= 61; AlCase_3 =:= 62 -> U1_3 = xa_be_x64_avx_read_bit(D, DefM, UseM),
                        N_4 = xa_be_x64_avx_intern(
                            [
                                case (Op =:= 61) of
                                    true -> neg;
                                    false -> 'not'
                                end,
                                al_at(Env, D)
                            ],
                            St
                        ),
                        [vec_set(Env, D, al_car(N_4)), al_cdr(N_4), (DefM bor al_wrap((1 bsl (D band 63)))), U1_3];
                        AlCase_4 when AlCase_4 =:= 23; AlCase_4 =:= 24; AlCase_4 =:= 25; AlCase_4 =:= 26; AlCase_4 =:= 27; AlCase_4 =:= 37 -> S_1 = al_nth(2, Ins),
                        case ((S_1 =:= 4) orelse (S_1 =:= 5) orelse (S_1 =:= Cnt)) of
                            true -> nil;
                            false -> case ((Op =:= 27) andalso (D =:= S_1)) of
                                true -> N_5 = xa_be_x64_avx_intern([const, 0], St),
                                [vec_set(Env, D, al_car(N_5)), al_cdr(N_5), (DefM bor al_wrap((1 bsl (D band 63)))), UseM];
                                false -> U1_4 = xa_be_x64_avx_read_bit(S_1, DefM, xa_be_x64_avx_read_bit(D, DefM, UseM)),
                                Bop = case Op of
                                    23 -> add;
                                    24 -> sub;
                                    25 -> 'or';
                                    26 -> 'and';
                                    27 -> 'xor';
                                    _ -> mul
                                end,
                                N_6 = xa_be_x64_avx_intern([Bop, al_at(Env, D), al_at(Env, S_1)], St),
                                [vec_set(Env, D, al_car(N_6)), al_cdr(N_6), (DefM bor al_wrap((1 bsl (D band 63)))), U1_4]
                            end
                        end;
                        14 -> B = al_nth(2, Ins),
                        Dp = al_nth(3, Ins),
                        case ((B =:= 4) orelse (B =:= 5) orelse (B =:= Cnt) orelse (not is_number(Dp)) orelse is_float(Dp)) of
                            true -> nil;
                            false ->
                                U1_5 = xa_be_x64_avx_read_bit(B, DefM, UseM),
                                case (Dp =:= 0) of
                                    true -> [vec_set(Env, D, al_at(Env, B)), St, (DefM bor al_wrap((1 bsl (D band 63)))), U1_5];
                                    false ->
                                        Ck_1 = xa_be_x64_avx_intern([const, Dp], St),
                                        N_7 = xa_be_x64_avx_intern([add, al_at(Env, B), al_car(Ck_1)], al_cdr(Ck_1)),
                                        [vec_set(Env, D, al_car(N_7)), al_cdr(N_7), (DefM bor al_wrap((1 bsl (D band 63)))), U1_5]
                                end
                        end;
                        77 -> S_2 = al_nth(2, Ins),
                        K_3 = al_nth(3, Ins),
                        case ((S_2 =:= 4) orelse
                            (S_2 =:= 5) orelse
                            (S_2 =:= Cnt) orelse
                            (not is_number(K_3)) orelse
                            is_float(K_3)) of
                            true -> nil;
                            false ->
                                U1_6 = xa_be_x64_avx_read_bit(S_2, DefM, UseM),
                                Ck_2 = xa_be_x64_avx_intern([const, K_3], St),
                                N_8 = xa_be_x64_avx_intern([mul, al_at(Env, S_2), al_car(Ck_2)], al_cdr(Ck_2)),
                                [vec_set(Env, D, al_car(N_8)), al_cdr(N_8), (DefM bor al_wrap((1 bsl (D band 63)))), U1_6]
                        end;
                        148 -> B_1 = al_nth(2, Ins),
                        Ix = al_nth(3, Ins),
                        Sc = al_nth(4, Ins),
                        Dp_1 = al_nth(5, Ins),
                        case ((B_1 =:= 4) orelse
                            (B_1 =:= 5) orelse
                            (B_1 =:= Cnt) orelse
                            (Ix =:= 4) orelse
                            (Ix =:= 5) orelse
                            (Ix =:= Cnt) orelse
                            (not is_number(Sc)) orelse
                            (Sc < 0) orelse
                            (Sc > 3) orelse
                            (not is_number(Dp_1)) orelse
                            is_float(Dp_1)) of
                            true -> nil;
                            false ->
                                U1_7 = xa_be_x64_avx_read_bit(Ix, DefM, xa_be_x64_avx_read_bit(B_1, DefM, UseM)),
                                I1 = case (Sc =:= 0) of
                                    true -> al_cons(al_at(Env, Ix), St);
                                    false -> xa_be_x64_avx_intern([shl, al_at(Env, Ix), Sc], St)
                                end,
                                S1 = xa_be_x64_avx_intern([add, al_at(Env, B_1), al_car(I1)], al_cdr(I1)),
                                S2 = case (Dp_1 =:= 0) of
                                    true -> S1;
                                    false ->
                                        Ck_3 = xa_be_x64_avx_intern([const, Dp_1], al_cdr(S1)),
                                        xa_be_x64_avx_intern([add, al_car(S1), al_car(Ck_3)], al_cdr(Ck_3))
                                end,
                                [vec_set(Env, D, al_car(S2)), al_cdr(S2), (DefM bor al_wrap((1 bsl (D band 63)))), U1_7]
                        end;
                        _ -> nil
                    end
            end
    end.

%% Execute all body instructions symbolically; cap node count at 240; return `(list env nodes-vec def-m use-m)` or nil.
% local
xa_be_x64_avx_sym_loop(Xs, Env, St, DefM, UseM, Cnt, LimR) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [Env, xa_air_list_to_vec(lists:reverse(al_car(St))), DefM, UseM];
        false -> case (al_car(al_cdr(St)) > 240) of
            true -> nil;
            false -> R = xa_be_x64_avx_sym_step(al_car(Xs), Env, St, DefM, UseM, Cnt, LimR),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false ->
                    xa_be_x64_avx_sym_loop(
                        al_cdr(Xs),
                        al_nth(0, R),
                        al_nth(1, R),
                        al_nth(2, R),
                        al_nth(3, R),
                        Cnt,
                        LimR
                    )
            end
        end
    end.

%% Compute 16-bit initial-register dependency bitmask bottom-up for every DAG node `0..n-1`.
% local
xa_be_x64_avx_reg_masks(Nodes, I, N, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Sp = al_at(Nodes, I),
            Op = al_car(Sp),
            M = case Op of
                init -> al_wrap((1 bsl (al_nth(1, Sp) band 63)));
                const -> 0;
                AlCase_1 when AlCase_1 =:= neg; AlCase_1 =:= 'not'; AlCase_1 =:= shl; AlCase_1 =:= shr; AlCase_1 =:= ror -> al_nth(al_wrap((al_wrap((I - 1)) - al_nth(1, Sp))), Acc);
                _ -> (al_nth(al_wrap((al_wrap((I - 1)) - al_nth(1, Sp))), Acc) bor al_nth(al_wrap((al_wrap((I - 1)) - al_nth(2, Sp))), Acc))
            end,
            xa_be_x64_avx_reg_masks(Nodes, al_wrap((I + 1)), N, al_cons(M, Acc))
    end.

%% Combine two affine expressions `a` and `b` (`sign = 1` for add, `-1` for sub) if i32-safe and <= 12 terms.
% -spec xa_be_x64_avx_aff_comb(any(), any(), integer()) -> any().
xa_be_x64_avx_aff_comb(A, B, Sign) ->
    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
        true -> nil;
        false ->
            Ba = al_nth(0, A),
            Bb = al_nth(0, B),
            case (((Sign < 0) andalso (not (Bb =:= nil orelse Bb =:= []))) orelse
                ((not (Ba =:= nil orelse Ba =:= [])) andalso (not (Bb =:= nil orelse Bb =:= [])))) of
                true -> nil;
                false ->
                    Pa = al_nth(1, A),
                    Na = al_nth(2, A),
                    Ia = al_nth(3, A),
                    Pb = case (Sign > 0) of
                        true -> al_nth(1, B);
                        false -> al_nth(2, B)
                    end,
                    Nb = case (Sign > 0) of
                        true -> al_nth(2, B);
                        false -> al_nth(1, B)
                    end,
                    Ib = case (Sign > 0) of
                        true -> al_nth(3, B);
                        false -> (0 - al_nth(3, B))
                    end,
                    Isum = (Ia + Ib),
                    P = xa_append_fast(Pa, Pb),
                    Ng = xa_append_fast(Na, Nb),
                    case (al_truthy(xa_be_x64_i32_fits(Isum)) andalso
                        (al_wrap((xa_list_len(P) + xa_list_len(Ng))) =< 12)) of
                        true ->
                            [
                                case (Ba =:= nil orelse Ba =:= []) of
                                    true -> Bb;
                                    false -> Ba
                                end,
                                P,
                                Ng,
                                Isum
                            ];
                        false -> nil
                    end
            end
    end.

%% Compute bottom-up affine expression table `(list base pos neg imm)` (or nil) for every DAG node `0..n-1`.
% local
xa_be_x64_avx_aff_tbl(Nodes, I, N, InvM, Tbl) ->
    case (I >= N) of
        true -> Tbl;
        false ->
            Sp = al_at(Nodes, I),
            Op = al_car(Sp),
            V = case Op of
                init -> R = al_nth(1, Sp),
                case (not ((InvM band al_wrap((1 bsl (R band 63)))) =:= 0)) of
                    true -> [nil, [R], nil, 0];
                    false -> [R, nil, nil, 0]
                end;
                const -> case al_truthy(xa_be_x64_i32_fits(al_nth(1, Sp))) of
                    true -> [nil, nil, nil, al_nth(1, Sp)];
                    false -> nil
                end;
                add -> xa_be_x64_avx_aff_comb(al_at(Tbl, al_nth(1, Sp)), al_at(Tbl, al_nth(2, Sp)), 1);
                sub -> xa_be_x64_avx_aff_comb(al_at(Tbl, al_nth(1, Sp)), al_at(Tbl, al_nth(2, Sp)), -1);
                _ -> nil
            end,
            xa_be_x64_avx_aff_tbl(Nodes, al_wrap((I + 1)), N, InvM, vec_set(Tbl, I, V))
    end.

%% Peel an associative-commutative reduction spine of `rop` rooted at `nid` down to `(init r)`; returns terms or nil.
% local
xa_be_x64_avx_peel_red(Nid, R, Rop, Nodes, Rmasks, Terms) ->
    Sp = al_at(Nodes, Nid),
    Rbit = al_wrap((1 bsl (R band 63))),
    case ((al_car(Sp) =:= init) andalso (al_nth(1, Sp) =:= R)) of
        true -> Terms;
        false -> case (not (al_car(Sp) =:= Rop)) of
            true -> nil;
            false -> A = al_nth(1, Sp),
            B = al_nth(2, Sp),
            Ha = (not ((al_at(Rmasks, A) band Rbit) =:= 0)),
            Hb = (not ((al_at(Rmasks, B) band Rbit) =:= 0)),
            case (al_truthy(Ha) andalso (not al_truthy(Hb))) of
                true -> xa_be_x64_avx_peel_red(A, R, Rop, Nodes, Rmasks, al_cons(B, Terms));
                false -> case (al_truthy(Hb) andalso (not al_truthy(Ha))) of
                    true -> xa_be_x64_avx_peel_red(B, R, Rop, Nodes, Rmasks, al_cons(A, Terms));
                    false -> nil
                end
            end
        end
    end.

%% Verify no bit in `bad-m` appears in any DAG node id of `nids`.
% local
xa_be_x64_avx_no_bits_p(Nids, Rmasks, BadM) ->
    case (Nids =:= nil orelse Nids =:= []) of
        true -> true;
        false -> case (not ((al_at(Rmasks, al_car(Nids)) band BadM) =:= 0)) of
            true -> nil;
            false -> xa_be_x64_avx_no_bits_p(al_cdr(Nids), Rmasks, BadM)
        end
    end.

%% Partition `state-m` into affine IVs `((r . delta-aff) ...)` and associative reductions `((r rop terms) ...)`.
% local
xa_be_x64_avx_classify_loop(R, StateM, Env, Nodes, Rmasks, Affs, Ivs, Accs, AccM, UWant) ->
    case (R >= 16) of
        true -> case ((Ivs =:= nil orelse Ivs =:= []) orelse (Accs =:= nil orelse Accs =:= []) orelse (UWant < 1)) of
            true -> nil;
            false -> [lists:reverse(Ivs), lists:reverse(Accs), AccM, UWant]
        end;
        false -> case ((StateM band al_wrap((1 bsl (R band 63)))) =:= 0) of
            true -> xa_be_x64_avx_classify_loop(
                al_wrap((R + 1)),
                StateM,
                Env,
                Nodes,
                Rmasks,
                Affs,
                Ivs,
                Accs,
                AccM,
                UWant
            );
            false -> Nid = al_at(Env, R),
            Af = al_at(Affs, Nid),
            case ((not (Af =:= nil orelse Af =:= [])) andalso
                (al_nth(0, Af) =:= R) andalso
                (al_pairp(al_nth(1, Af)) orelse al_pairp(al_nth(2, Af)) orelse (not (al_nth(3, Af) =:= 0)))) of
                true ->
                    xa_be_x64_avx_classify_loop(
                        al_wrap((R + 1)),
                        StateM,
                        Env,
                        Nodes,
                        Rmasks,
                        Affs,
                        al_cons([R | [nil, al_nth(1, Af), al_nth(2, Af), al_nth(3, Af)]], Ivs),
                        Accs,
                        AccM,
                        UWant
                    );
                false ->
                    Rop = al_car(al_at(Nodes, Nid)),
                    case (not ((Rop =:= 'xor') orelse (Rop =:= add) orelse (Rop =:= 'or') orelse (Rop =:= 'and'))) of
                        true -> nil;
                        false ->
                            Ts = xa_be_x64_avx_peel_red(Nid, R, Rop, Nodes, Rmasks, nil),
                            Nt = case (Ts =:= nil orelse Ts =:= []) of
                                true -> 0;
                                false -> xa_list_len(Ts)
                            end,
                            case ((not ((Nt =:= 1) orelse (Nt =:= 2) orelse (Nt =:= 4))) orelse
                                ((UWant > 0) andalso (not (Nt =:= UWant)))) of
                                true -> nil;
                                false ->
                                    xa_be_x64_avx_classify_loop(
                                        al_wrap((R + 1)),
                                        StateM,
                                        Env,
                                        Nodes,
                                        Rmasks,
                                        Affs,
                                        Ivs,
                                        al_cons([R, Rop, Ts], Accs),
                                        (AccM bor al_wrap((1 bsl (R band 63)))),
                                        Nt
                                    )
                            end
                    end
            end
        end
    end.

%% Verify no reduction register in `acc-m` appears inside any reduction term across `accs`.
% local
xa_be_x64_avx_accs_clean_p(Accs, Rmasks, AccM) ->
    case (Accs =:= nil orelse Accs =:= []) of
        true -> true;
        false -> case (not al_truthy(xa_be_x64_avx_no_bits_p(al_nth(2, al_car(Accs)), Rmasks, AccM))) of
            true -> nil;
            false -> xa_be_x64_avx_accs_clean_p(al_cdr(Accs), Rmasks, AccM)
        end
    end.

%% Look up affine delta of IV register `r` in alist `ivs`, or nil.
% local
xa_be_x64_avx_iv_delta(R, Ivs) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Ivs)) =:= R) of
            true -> al_cdr(al_car(Ivs));
            false -> xa_be_x64_avx_iv_delta(R, al_cdr(Ivs))
        end
    end.

%% Build a 4-lane `(iv-vec r o0 o1 o2 o3)` tuple from `u` (`1`, `2`, or `4`) affine nodes of IV `r`, or nil.
% local
xa_be_x64_avx_make_iv_key(Ts, U, Affs, Ivs) ->
    A0 = al_at(Affs, al_nth(0, Ts)),
    R = case (A0 =:= nil orelse A0 =:= []) of
        true -> nil;
        false -> al_nth(0, A0)
    end,
    D = case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> xa_be_x64_avx_iv_delta(R, Ivs)
    end,
    case (D =:= nil orelse D =:= []) of
        true -> nil;
        false ->
            O0 = [nil, al_nth(1, A0), al_nth(2, A0), al_nth(3, A0)],
            case (U =:= 1) of
                true -> O1 = xa_be_x64_avx_aff_comb(O0, D, 1),
                O2 = xa_be_x64_avx_aff_comb(O1, D, 1),
                O3 = xa_be_x64_avx_aff_comb(O2, D, 1),
                case ((O1 =:= nil orelse O1 =:= []) orelse
                    (O2 =:= nil orelse O2 =:= []) orelse
                    (O3 =:= nil orelse O3 =:= [])) of
                    true -> nil;
                    false -> [R, O0, O1, O2, O3]
                end;
                false -> case (U =:= 2) of
                    true -> A1 = al_at(Affs, al_nth(1, Ts)),
                    case ((A1 =:= nil orelse A1 =:= []) orelse (not (al_nth(0, A1) =:= R))) of
                        true -> nil;
                        false ->
                            O1_1 = [nil, al_nth(1, A1), al_nth(2, A1), al_nth(3, A1)],
                            O2_1 = xa_be_x64_avx_aff_comb(O0, D, 1),
                            O3_1 = xa_be_x64_avx_aff_comb(O1_1, D, 1),
                            case ((O2_1 =:= nil orelse O2_1 =:= []) orelse (O3_1 =:= nil orelse O3_1 =:= [])) of
                                true -> nil;
                                false -> [R, O0, O1_1, O2_1, O3_1]
                            end
                    end;
                    false -> A1_1 = al_at(Affs, al_nth(1, Ts)),
                    A2 = al_at(Affs, al_nth(2, Ts)),
                    A3 = al_at(Affs, al_nth(3, Ts)),
                    case ((A1_1 =:= nil orelse A1_1 =:= []) orelse
                        (A2 =:= nil orelse A2 =:= []) orelse
                        (A3 =:= nil orelse A3 =:= []) orelse
                        (not (al_nth(0, A1_1) =:= R)) orelse
                        (not (al_nth(0, A2) =:= R)) orelse
                        (not (al_nth(0, A3) =:= R))) of
                        true -> nil;
                        false ->
                            [
                                R,
                                O0,
                                [nil, al_nth(1, A1_1), al_nth(2, A1_1), al_nth(3, A1_1)],
                                [nil, al_nth(1, A2), al_nth(2, A2), al_nth(3, A2)],
                                [nil, al_nth(1, A3), al_nth(2, A3), al_nth(3, A3)]
                            ]
                    end
                end
            end
    end.

%% True when all `u` nodes in `ts` share the same DAG op (and same shift/rot immediate for shifts).
% local
xa_be_x64_avx_same_op_p(Ts, Op, Imm, Nodes) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> true;
        false ->
            Sp = al_at(Nodes, al_car(Ts)),
            case ((al_car(Sp) =:= Op) andalso ((Imm =:= nil orelse Imm =:= []) orelse (al_nth(2, Sp) =:= Imm))) of
                true -> xa_be_x64_avx_same_op_p(al_cdr(Ts), Op, Imm, Nodes);
                false -> nil
            end
    end.

%% Extract aligned `(lhs-tuple . rhs-tuple)` child operand tuples from binary nodes `ts`, swapping commutative pairs
%% to match lane 0's operand op tags.
% local
xa_be_x64_avx_bin_children(Ts, CommP, Nodes) ->
    Sp0 = al_at(Nodes, al_car(Ts)),
    A0 = al_nth(1, Sp0),
    B0 = al_nth(2, Sp0),
    OpA0 = al_car(al_at(Nodes, A0)),
    OpB0 = al_car(al_at(Nodes, B0)),
    xa_be_x64_avx_bin_ch_loop(al_cdr(Ts), CommP, OpA0, OpB0, Nodes, [A0], [B0]).

%% Align child operands across `ts`, swapping commutative pairs whose operand op tags match `(op-b0, op-a0)`.
% local
xa_be_x64_avx_bin_ch_loop(Ts, CommP, OpA0, OpB0, Nodes, As, Bs) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> al_cons(lists:reverse(As), lists:reverse(Bs));
        false ->
            Sp = al_at(Nodes, al_car(Ts)),
            A = al_nth(1, Sp),
            B = al_nth(2, Sp),
            Swap = case al_truthy(CommP) of
                true ->
                    ((not (al_car(al_at(Nodes, A)) =:= OpA0)) andalso
                        (al_car(al_at(Nodes, B)) =:= OpA0) andalso
                        (al_car(al_at(Nodes, A)) =:= OpB0));
                false -> nil
            end,
            xa_be_x64_avx_bin_ch_loop(
                al_cdr(Ts),
                CommP,
                OpA0,
                OpB0,
                Nodes,
                al_cons(case al_truthy(Swap) of
                    true -> B;
                    false -> A
                end, As),
                al_cons(case al_truthy(Swap) of
                    true -> A;
                    false -> B
                end, Bs)
            )
    end.

%% True when every node id in `ts` equals `id0`.
% local
xa_be_x64_avx_all_eq_p(Ts, Id0) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> true;
        false -> case (al_car(Ts) =:= Id0) of
            true -> xa_be_x64_avx_all_eq_p(al_cdr(Ts), Id0);
            false -> nil
        end
    end.

%% Deduplicate `key` in `key-m` / `items-rev`: returns `(idx . (new-m . new-rev))`.
% local
xa_be_x64_avx_dedup_item(Key, KeyM, ItemsRev) ->
    Hit = maps:get(Key, KeyM, nil),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> [Hit | al_cons(KeyM, ItemsRev)];
        false ->
            Idx = al_len(KeyM),
            [Idx | [al_put(KeyM, Key, Idx) | al_cons(Key, ItemsRev)]]
    end.

%% Iterative tail-recursive worklist unifier turning `u`-lane tuples into a shared 4-lane template DAG.
%% Stack items are either `(cons 'visit ts)` or `(cons 'build (list ts kind op imm c1 c2))`.
% local
xa_be_x64_avx_unify_wl(Stk, Memo, TdagRev, IvM, IvRev, IcM, IcRev, U, Nodes, Rmasks, Affs, Ivs, StateM) ->
    case (xa_list_len(TdagRev) > 96) of
        true -> nil;
        false -> case (Stk =:= nil orelse Stk =:= []) of
            true -> [xa_air_list_to_vec(lists:reverse(TdagRev)), lists:reverse(IvRev), lists:reverse(IcRev), Memo];
            false -> Top = al_car(Stk),
            Rest = al_cdr(Stk),
            case (al_car(Top) =:= build) of
                true ->
                    B = al_cdr(Top),
                    Ts = al_nth(0, B),
                    Kind = al_nth(1, B),
                    Op = al_nth(2, B),
                    Imm = al_nth(3, B),
                    Tid = xa_list_len(TdagRev),
                    Tnode = case (Kind =:= un) of
                        true -> [un, Op, maps:get(al_nth(4, B), Memo, nil)];
                        false -> case (Kind =:= sh) of
                            true -> [sh, Op, maps:get(al_nth(4, B), Memo, nil), Imm];
                            false -> La = maps:get(al_nth(4, B), Memo, nil),
                            Lb = maps:get(al_nth(5, B), Memo, nil),
                            [bin, Op, La, Lb]
                        end
                    end,
                    case maps:is_key(Ts, Memo) of
                        true ->
                            xa_be_x64_avx_unify_wl(
                                Rest,
                                Memo,
                                TdagRev,
                                IvM,
                                IvRev,
                                IcM,
                                IcRev,
                                U,
                                Nodes,
                                Rmasks,
                                Affs,
                                Ivs,
                                StateM
                            );
                        false ->
                            xa_be_x64_avx_unify_wl(
                                Rest,
                                al_put(Memo, Ts, Tid),
                                al_cons(Tnode, TdagRev),
                                IvM,
                                IvRev,
                                IcM,
                                IcRev,
                                U,
                                Nodes,
                                Rmasks,
                                Affs,
                                Ivs,
                                StateM
                            )
                    end;
                false ->
                    Ts_1 = al_cdr(Top),
                    case maps:is_key(Ts_1, Memo) of
                        true ->
                            xa_be_x64_avx_unify_wl(
                                Rest,
                                Memo,
                                TdagRev,
                                IvM,
                                IvRev,
                                IcM,
                                IcRev,
                                U,
                                Nodes,
                                Rmasks,
                                Affs,
                                Ivs,
                                StateM
                            );
                        false ->
                            Id0 = al_car(Ts_1),
                            Sp0 = al_at(Nodes, Id0),
                            Op0 = al_car(Sp0),
                            Tid_1 = xa_list_len(TdagRev),
                            InvLeaf = case al_truthy(xa_be_x64_avx_all_eq_p(al_cdr(Ts_1), Id0)) of
                                true ->
                                    (((al_at(Rmasks, Id0) band StateM) =:= 0) andalso ((Op0 =:= init) orelse (Op0 =:= const)));
                                false -> nil
                            end,
                            Ik = case al_truthy(InvLeaf) of
                                true -> nil;
                                false -> xa_be_x64_avx_make_iv_key(Ts_1, U, Affs, Ivs)
                            end,
                            case al_truthy(InvLeaf) of
                                true -> Ckey = case (Op0 =:= init) of
                                    true -> al_cons(reg, al_nth(1, Sp0));
                                    false -> al_cons(imm, al_nth(1, Sp0))
                                end,
                                Dd = xa_be_x64_avx_dedup_item(Ckey, IcM, IcRev),
                                Tnode_1 = [inv, al_car(Dd)],
                                xa_be_x64_avx_unify_wl(
                                    Rest,
                                    al_put(Memo, Ts_1, Tid_1),
                                    al_cons(Tnode_1, TdagRev),
                                    IvM,
                                    IvRev,
                                    al_car(al_cdr(Dd)),
                                    al_cdr(al_cdr(Dd)),
                                    U,
                                    Nodes,
                                    Rmasks,
                                    Affs,
                                    Ivs,
                                    StateM
                                );
                                false -> case (not (Ik =:= nil orelse Ik =:= [])) of
                                    true -> Dd_1 = xa_be_x64_avx_dedup_item(Ik, IvM, IvRev),
                                    Tnode_2 = [iv, al_car(Dd_1)],
                                    xa_be_x64_avx_unify_wl(
                                        Rest,
                                        al_put(Memo, Ts_1, Tid_1),
                                        al_cons(Tnode_2, TdagRev),
                                        al_car(al_cdr(Dd_1)),
                                        al_cdr(al_cdr(Dd_1)),
                                        IcM,
                                        IcRev,
                                        U,
                                        Nodes,
                                        Rmasks,
                                        Affs,
                                        Ivs,
                                        StateM
                                    );
                                    false -> case (((Op0 =:= neg) orelse (Op0 =:= 'not')) andalso
                                        al_truthy(xa_be_x64_avx_same_op_p(al_cdr(Ts_1), Op0, nil, Nodes))) of
                                        true -> C1 = xa_be_x64_avx_nth_child(Ts_1, 1, Nodes, nil),
                                        xa_be_x64_avx_unify_wl(
                                            [al_cons(visit, C1) | al_cons([build | [Ts_1, un, Op0, nil, C1, nil]], Rest)],
                                            Memo,
                                            TdagRev,
                                            IvM,
                                            IvRev,
                                            IcM,
                                            IcRev,
                                            U,
                                            Nodes,
                                            Rmasks,
                                            Affs,
                                            Ivs,
                                            StateM
                                        );
                                        false -> case (((Op0 =:= shl) orelse (Op0 =:= shr) orelse (Op0 =:= ror)) andalso
                                            al_truthy(xa_be_x64_avx_same_op_p(al_cdr(Ts_1), Op0, al_nth(2, Sp0), Nodes))) of
                                            true -> C1_1 = xa_be_x64_avx_nth_child(Ts_1, 1, Nodes, nil),
                                            xa_be_x64_avx_unify_wl(
                                                [al_cons(visit, C1_1) | al_cons([build | [Ts_1, sh, Op0, al_nth(2, Sp0), C1_1, nil]], Rest)],
                                                Memo,
                                                TdagRev,
                                                IvM,
                                                IvRev,
                                                IcM,
                                                IcRev,
                                                U,
                                                Nodes,
                                                Rmasks,
                                                Affs,
                                                Ivs,
                                                StateM
                                            );
                                            false -> case (((Op0 =:= add) orelse
                                                    (Op0 =:= sub) orelse
                                                    (Op0 =:= 'xor') orelse
                                                    (Op0 =:= 'or') orelse
                                                    (Op0 =:= 'and') orelse
                                                    (Op0 =:= mul)) andalso
                                                al_truthy(xa_be_x64_avx_same_op_p(al_cdr(Ts_1), Op0, nil, Nodes))) of
                                                true -> Comm = (not (Op0 =:= sub)),
                                                Ch = xa_be_x64_avx_bin_children(Ts_1, Comm, Nodes),
                                                xa_be_x64_avx_unify_wl(
                                                    [al_cons(visit, al_car(Ch)) | [al_cons(visit, al_cdr(Ch)) | al_cons([build | [Ts_1, bin, Op0, nil, al_car(Ch), al_cdr(Ch)]], Rest)]],
                                                    Memo,
                                                    TdagRev,
                                                    IvM,
                                                    IvRev,
                                                    IcM,
                                                    IcRev,
                                                    U,
                                                    Nodes,
                                                    Rmasks,
                                                    Affs,
                                                    Ivs,
                                                    StateM
                                                );
                                                false -> nil
                                            end
                                        end
                                    end
                                end
                            end
                    end
            end
        end
    end.

%% Extract operand `idx` from every DAG node in `ts`.
% local
xa_be_x64_avx_nth_child(Ts, Idx, Nodes, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_x64_avx_nth_child(al_cdr(Ts), Idx, Nodes, al_cons(al_nth(Idx, al_at(Nodes, al_car(Ts))), Acc))
    end.

%% True when every IV register in `ivs` appears as the base of at least one `iv-vec` in `iv-vecs`.
% local
xa_be_x64_avx_all_ivs_used_p(Ivs, IvVecs) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_x64_avx_iv_in_vecs_p(al_car(al_car(Ivs)), IvVecs)) of
            true -> xa_be_x64_avx_all_ivs_used_p(al_cdr(Ivs), IvVecs);
            false -> nil
        end
    end.

%% True when GPR `r` appears as the base of any entry in `iv-vecs`.
% local
xa_be_x64_avx_iv_in_vecs_p(R, IvVecs) ->
    case (IvVecs =:= nil orelse IvVecs =:= []) of
        true -> nil;
        false -> case (al_nth(0, al_car(IvVecs)) =:= R) of
            true -> true;
            false -> xa_be_x64_avx_iv_in_vecs_p(R, al_cdr(IvVecs))
        end
    end.

%% Collect initial worklist `(visit ts)` for all reduction accumulators.
% local
xa_be_x64_avx_init_wl(Accs, Acc) ->
    case (Accs =:= nil orelse Accs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_x64_avx_init_wl(al_cdr(Accs), al_cons(al_cons(visit, al_nth(2, al_car(Accs))), Acc))
    end.

%% Map each accumulator `(r rop ts)` to `(list r rop (get memo ts))`.
% local
xa_be_x64_avx_acc_roots(Accs, Memo, Acc) ->
    case (Accs =:= nil orelse Accs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Accs),
            xa_be_x64_avx_acc_roots(
                al_cdr(Accs),
                Memo,
                al_cons([al_nth(0, A), al_nth(1, A), maps:get(al_nth(2, A), Memo, nil)], Acc)
            )
    end.

%% Allocate a `vec` of length `n` filled with `v` (Stage-0 safe).
% local
% -spec xa_be_x64_avx_mkvec(integer(), any(), any()) -> any().
xa_be_x64_avx_mkvec(N, V, Acc) ->
    case (N =< 0) of
        true -> xa_air_list_to_vec(Acc);
        false -> xa_be_x64_avx_mkvec(al_wrap((N - 1)), V, al_cons(V, Acc))
    end.

%% Analyze candidate counted loop `(latch, exit-live)` into a SIMD vectorization plan, or nil if ineligible.
%% Returns `(list tdag iv-vecs inv-consts acc-roots ivs u def-m use-m)`.
xa_be_x64_avx_analyze(Latch, ExitLive) ->
    Kind = al_nth(0, Latch),
    Cnt = al_nth(1, Latch),
    LimR = case (Kind =:= 'jl-r') of
        true -> al_nth(3, Latch);
        false -> nil
    end,
    CopyR = al_nth(5, Latch),
    Body = al_nth(4, Latch),
    Init = xa_be_x64_avx_init_sym(0, nil, nil, #{}),
    Sym = xa_be_x64_avx_sym_loop(Body, al_nth(0, Init), al_nth(1, Init), 0, 0, Cnt, LimR),
    case (Sym =:= nil orelse Sym =:= []) of
        true -> nil;
        false ->
            Env = al_nth(0, Sym),
            Nodes = al_nth(1, Sym),
            DefM = al_nth(2, Sym),
            UseM = al_nth(3, Sym),
            CBit = case (CopyR >= 0) of
                true -> al_wrap((1 bsl (CopyR band 63)));
                false -> 0
            end,
            CBad = ((CopyR >= 0) andalso (not ((UseM band CBit) =:= 0))),
            LmR = case (Kind =:= 'jl-m') of
                true -> al_cdr(al_nth(3, Latch));
                false -> -1
            end,
            LmBad = ((LmR >= 0) andalso
                (not ((((DefM bor UseM) bor (ExitLive band 65535)) band al_wrap((1 bsl (LmR band 63)))) =:= 0))),
            EffExit = ((ExitLive band 65535) band (65535 bxor CBit)),
            StateM = (DefM band (UseM bor EffExit)),
            InvM = (UseM band (65535 bxor DefM)),
            Nn = al_len(Nodes),
            case (al_truthy(CBad) orelse al_truthy(LmBad) orelse (StateM =:= 0) orelse (Nn < 17)) of
                true -> nil;
                false ->
                    Rmasks = xa_be_x64_avx_reg_masks(Nodes, 0, Nn, nil),
                    Affs = xa_be_x64_avx_aff_tbl(Nodes, 0, Nn, InvM, xa_be_x64_avx_mkvec(Nn, nil, nil)),
                    Cls = xa_be_x64_avx_classify_loop(0, StateM, Env, Nodes, Rmasks, Affs, nil, nil, 0, 0),
                    case ((Cls =:= nil orelse Cls =:= []) orelse
                        (not al_truthy(xa_be_x64_avx_accs_clean_p(al_nth(1, Cls), Rmasks, al_nth(2, Cls))))) of
                        true -> nil;
                        false ->
                            Ivs = al_nth(0, Cls),
                            Accs = al_nth(1, Cls),
                            U = al_nth(3, Cls),
                            Uni = xa_be_x64_avx_unify_wl(
                                xa_be_x64_avx_init_wl(Accs, nil),
                                #{},
                                nil,
                                #{},
                                nil,
                                #{},
                                nil,
                                U,
                                Nodes,
                                Rmasks,
                                Affs,
                                Ivs,
                                StateM
                            ),
                            case ((Uni =:= nil orelse Uni =:= []) orelse
                                (not al_truthy(xa_be_x64_avx_all_ivs_used_p(Ivs, al_nth(1, Uni))))) of
                                true -> nil;
                                false ->
                                    Tdag = al_nth(0, Uni),
                                    IvVecs = al_nth(1, Uni),
                                    InvConsts = al_nth(2, Uni),
                                    AccRoots = xa_be_x64_avx_acc_roots(Accs, al_nth(3, Uni), nil),
                                    case (al_len(Tdag) < 2) of
                                        true -> nil;
                                        false -> [Tdag, IvVecs, InvConsts, AccRoots, Ivs, U, DefM, UseM]
                                    end
                            end
                    end
            end
    end.

%% Count how many branches or label references (`5/6/7/8/9/15/16/47`) in `ir` target label `lh`.
% -spec xa_be_x64_lf_count_refs(any(), any(), integer()) -> integer().
xa_be_x64_lf_count_refs(Ir, Lh, N) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> N;
        false ->
            Ins = al_car(Ir),
            Op = al_car(Ins),
            Hit = case ((Op =:= 5) orelse (Op =:= 6) orelse (Op =:= 15) orelse (Op =:= 16)) of
                true -> (al_nth(2, Ins) =:= Lh);
                false -> case ((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 9) orelse (Op =:= 47)) of
                    true -> (al_nth(1, Ins) =:= Lh);
                    false -> nil
                end
            end,
            xa_be_x64_lf_count_refs(
                al_cdr(Ir),
                Lh,
                case al_truthy(Hit) of
                    true -> al_wrap((N + 1));
                    false -> N
                end
            )
    end.

%% True when reversed prefix `acc` immediately before `(0 lh)` defines `idx-r = cnt >> 3` via `(1 idx-r cnt) (36 idx-r 3)`.
% local
xa_be_x64_lf_pre_idx_ok_p(Acc, Cnt, IdxR) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Acc),
            Op = al_car(Ins),
            case ((Op =:= 51) orelse
                (Op =:= 191) orelse
                (Op =:= 5) orelse
                (Op =:= 6) orelse
                (Op =:= 10) orelse
                (Op =:= 22) orelse
                (Op =:= 28) orelse
                (Op =:= 263) orelse
                (((Op =:= 1) orelse (Op =:= 4)) andalso
                    (not (al_nth(1, Ins) =:= IdxR)) andalso
                    (not (al_nth(1, Ins) =:= Cnt)))) of
                true -> xa_be_x64_lf_pre_idx_ok_p(al_cdr(Acc), Cnt, IdxR);
                false -> case ((Op =:= 36) andalso
                    (al_nth(1, Ins) =:= IdxR) andalso
                    (al_nth(2, Ins) =:= 3) andalso
                    al_pairp(al_cdr(Acc))) of
                    true -> P = al_car(al_cdr(Acc)),
                    ((al_car(P) =:= 1) andalso (al_nth(1, P) =:= IdxR) andalso (al_nth(2, P) =:= Cnt));
                    false -> nil
                end
            end
    end.

%% Return `(cons read-mask write-mask)` for pure 64-bit register ALU instructions (forbidding rsp/rbp writes), else nil.
% local
xa_be_x64_lf_alu_rw(Ins) ->
    Op = al_car(Ins),
    case (Op =:= 1) of
        true -> D = al_nth(1, Ins),
        S = al_nth(2, Ins),
        case ((D =:= 4) orelse (D =:= 5) orelse (S =:= 4) orelse (S =:= 5)) of
            true -> nil;
            false -> al_cons(al_wrap((1 bsl (S band 63))), al_wrap((1 bsl (D band 63))))
        end;
        false -> case (Op =:= 4) of
            true -> D_1 = al_nth(1, Ins),
            case ((D_1 =:= 4) orelse (D_1 =:= 5)) of
                true -> nil;
                false -> al_cons(0, al_wrap((1 bsl (D_1 band 63))))
            end;
            false -> case ((Op =:= 11) orelse
                (Op =:= 12) orelse
                (Op =:= 34) orelse
                (Op =:= 35) orelse
                (Op =:= 36) orelse
                (Op =:= 183)) of
                true -> D_2 = al_nth(1, Ins),
                case ((D_2 =:= 4) orelse (D_2 =:= 5)) of
                    true -> nil;
                    false -> al_cons(al_wrap((1 bsl (D_2 band 63))), al_wrap((1 bsl (D_2 band 63))))
                end;
                false -> case (Op =:= 14) of
                    true -> D_3 = al_nth(1, Ins),
                    S_1 = al_nth(2, Ins),
                    case ((D_3 =:= 4) orelse (D_3 =:= 5) orelse (S_1 =:= 4) orelse (S_1 =:= 5)) of
                        true -> nil;
                        false -> al_cons(al_wrap((1 bsl (S_1 band 63))), al_wrap((1 bsl (D_3 band 63))))
                    end;
                    false -> case ((Op =:= 23) orelse
                        (Op =:= 24) orelse
                        (Op =:= 25) orelse
                        (Op =:= 26) orelse
                        (Op =:= 27) orelse
                        (Op =:= 37)) of
                        true -> D_4 = al_nth(1, Ins),
                        S_2 = al_nth(2, Ins),
                        case ((D_4 =:= 4) orelse (D_4 =:= 5) orelse (S_2 =:= 4) orelse (S_2 =:= 5)) of
                            true -> nil;
                            false -> al_cons((al_wrap((1 bsl (D_4 band 63))) bor al_wrap((1 bsl (S_2 band 63)))), al_wrap((1 bsl (D_4 band 63))))
                        end;
                        false -> case (Op =:= 148) of
                            true -> D_5 = al_nth(1, Ins),
                            B = al_nth(2, Ins),
                            X = al_nth(3, Ins),
                            case ((D_5 =:= 4) orelse
                                (D_5 =:= 5) orelse
                                (B =:= 4) orelse
                                (B =:= 5) orelse
                                (X =:= 4) orelse
                                (X =:= 5)) of
                                true -> nil;
                                false -> al_cons((al_wrap((1 bsl (B band 63))) bor al_wrap((1 bsl (X band 63)))), al_wrap((1 bsl (D_5 band 63))))
                            end;
                            false -> case (Op =:= 163) of
                                true -> D_6 = al_nth(1, Ins),
                                S_3 = al_nth(2, Ins),
                                case ((D_6 =:= 4) orelse (D_6 =:= 5) orelse (S_3 =:= 4) orelse (S_3 =:= 5)) of
                                    true -> nil;
                                    false ->
                                        al_cons(case (D_6 =:= S_3) of
    true -> 0;
    false -> (al_wrap((1 bsl (D_6 band 63))) bor al_wrap((1 bsl (S_3 band 63))))
end, al_wrap((1 bsl (D_6 band 63))))
                                end;
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Compute `(list live-in-mask read-mask write-mask)` for a pure-ALU sequence `xs`, or nil if any op is non-ALU.
% local
xa_be_x64_lf_seq_rw(Xs, Lin, Rm, Wm) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [Lin, Rm, Wm];
        false ->
            Rw = xa_be_x64_lf_alu_rw(al_car(Xs)),
            case (Rw =:= nil orelse Rw =:= []) of
                true -> nil;
                false ->
                    R = al_car(Rw),
                    W = al_cdr(Rw),
                    xa_be_x64_lf_seq_rw(al_cdr(Xs), (Lin bor (R band (Wm bxor -1))), (Rm bor R), (Wm bor W))
            end
    end.

%% Sink flag-free `lea d, [cnt + k]` past non-`lea` pure-ALU ops that neither read/write `d` nor write `cnt`.
% local
xa_be_x64_lf_sink1(Ins, Xs, Cnt, Moved, Acc) ->
    D = al_nth(1, Ins),
    Dm = al_wrap((1 bsl (D band 63))),
    Dwm = (Dm bor al_wrap((1 bsl (Cnt band 63)))),
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(Moved, lists:reverse(al_cons(Ins, Acc)));
        false ->
            Nxt = al_car(Xs),
            Rw = case (al_car(Nxt) =:= 14) of
                true -> nil;
                false -> xa_be_x64_lf_alu_rw(Nxt)
            end,
            case ((not (Rw =:= nil orelse Rw =:= [])) andalso
                ((al_car(Rw) band Dm) =:= 0) andalso
                ((al_cdr(Rw) band Dwm) =:= 0)) of
                true -> xa_be_x64_lf_sink1(Ins, al_cdr(Xs), Cnt, true, al_cons(Nxt, Acc));
                false -> al_cons(Moved, xa_rev_prepend(al_cons(Ins, Acc), Xs))
            end
    end.

%% Re-pair scheduler-hoisted `lea d, [cnt + 64/128/192/256]` or `add cnt, 32/256` with adjacent `sar`/`187`/latch ops.
% local
xa_be_x64_lf_norm_leas(Xs, Cnt, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            HoistP = case case (Op =:= 14) of
                true ->
                    case (al_nth(2, Ins) =:= Cnt) of
                        true ->
                            begin
                                D = al_nth(1, Ins),
                                K = al_nth(3, Ins),
                                (((D =:= Cnt) andalso ((K =:= 256) orelse (K =:= 32))) orelse
                                    ((not (D =:= Cnt)) andalso ((K =:= 64) orelse (K =:= 128) orelse (K =:= 192))))
                            end;
                        false -> nil
                    end;
                false -> nil
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((Op =:= 11) andalso
                        (al_nth(1, Ins) =:= Cnt) andalso
                        is_number(al_nth(2, Ins)) andalso
                        ((al_nth(2, Ins) =:= 256) orelse (al_nth(2, Ins) =:= 32)))
            end,
            case al_truthy(HoistP) of
                true ->
                    Sr = xa_be_x64_lf_sink1(Ins, R1, Cnt, nil, nil),
                    case al_truthy(al_car(Sr)) of
                        true -> xa_be_x64_lf_norm_leas(al_cdr(Sr), Cnt, Acc);
                        false -> xa_be_x64_lf_norm_leas(R1, Cnt, al_cons(Ins, Acc))
                    end;
                false -> xa_be_x64_lf_norm_leas(R1, Cnt, al_cons(Ins, Acc))
            end
    end.

%% Match a 4-lane load-fold latch at the tail of `orig-rev`: `(step) [untag] (cmp cnt lim) (5/6 "l" lh)`.
% local
xa_be_x64_lf_match_latch(OrigRev, Acc) ->
    Jcc = al_car(OrigRev),
    R0 = al_cdr(OrigRev),
    case ((R0 =:= nil orelse R0 =:= []) orelse
        (not (((al_car(Jcc) =:= 5) orelse (al_car(Jcc) =:= 6)) andalso (al_nth(1, Jcc) =:= "l")))) of
        true -> nil;
        false ->
            Cmp = al_car(R0),
            Cop = al_car(Cmp),
            R1Raw = al_cdr(R0),
            Cm = case ((Cop =:= 22) andalso
                (not (al_nth(1, Cmp) =:= al_nth(2, Cmp))) andalso
                (not (al_nth(1, Cmp) =:= 4)) andalso
                (not (al_nth(1, Cmp) =:= 5)) andalso
                (not (al_nth(2, Cmp) =:= 4)) andalso
                (not (al_nth(2, Cmp) =:= 5))) of
                true -> ['jl-r', al_nth(1, Cmp), al_nth(2, Cmp)];
                false -> case ((Cop =:= 10) andalso (not (al_nth(1, Cmp) =:= 4)) andalso (not (al_nth(1, Cmp) =:= 5))) of
                    true -> ['jl-i', al_nth(1, Cmp), al_nth(2, Cmp)];
                    false -> nil
                end
            end,
            case ((Cm =:= nil orelse Cm =:= []) orelse (R1Raw =:= nil orelse R1Raw =:= [])) of
                true -> nil;
                false ->
                    Kind = al_nth(0, Cm),
                    Cnt = al_nth(1, Cm),
                    Lim = al_nth(2, Cm),
                    R1 = lists:reverse(xa_be_x64_lf_norm_leas(lists:reverse(R1Raw), Cnt, nil)),
                    I0 = al_car(R1),
                    HasU = case (al_car(I0) =:= 36) of
                        true ->
                            case (al_nth(2, I0) =:= 3) of
                                true ->
                                    case al_pairp(al_cdr(R1)) of
                                        true ->
                                            begin
                                                P = al_car(al_cdr(R1)),
                                                ((al_car(P) =:= 1) andalso
                                                    (al_nth(1, P) =:= al_nth(1, I0)) andalso
                                                    (al_nth(2, P) =:= Cnt) andalso
                                                    (not (al_nth(1, I0) =:= Cnt)) andalso
                                                    (not (al_nth(1, I0) =:= 4)) andalso
                                                    (not (al_nth(1, I0) =:= 5)))
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    IdxR = case al_truthy(HasU) of
                        true -> al_nth(1, I0);
                        false -> -1
                    end,
                    R2 = case al_truthy(HasU) of
                        true -> al_cdr(al_cdr(R1));
                        false -> R1
                    end,
                    case ((R2 =:= nil orelse R2 =:= []) orelse
                        (al_truthy(HasU) andalso (not al_truthy(xa_be_x64_lf_pre_idx_ok_p(Acc, Cnt, IdxR))))) of
                        true -> nil;
                        false ->
                            St = al_car(R2),
                            Sop = al_car(St),
                            Step = case ((Sop =:= 14) andalso (al_nth(1, St) =:= Cnt) andalso (al_nth(2, St) =:= Cnt)) of
                                true -> al_nth(3, St);
                                false -> case ((Sop =:= 11) andalso (al_nth(1, St) =:= Cnt)) of
                                    true -> al_nth(2, St);
                                    false -> 0
                                end
                            end,
                            case ((Step =:= 256) orelse ((not al_truthy(HasU)) andalso (Step =:= 32))) of
                                true -> [Kind, Cnt, Lim, IdxR, Step, lists:reverse(al_cdr(R2))];
                                false -> nil
                            end
                    end
            end
    end.

%% Match the header load of lane `j` (`0..3`) at the front of `xs`, returning `(list dst base disp ix rest)` or nil.
% local
% -spec xa_be_x64_lf_lane_hdr(any(), integer(), integer(), any(), any()) -> any().
xa_be_x64_lf_lane_hdr(Xs, J, Step, Cnt, IdxR) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        ((al_car(al_car(Xs)) =:= 51) orelse (al_car(al_car(Xs)) =:= 191))) of
        true -> xa_be_x64_lf_lane_hdr(al_cdr(Xs), J, Step, Cnt, IdxR);
        false -> case (Step =:= 32) of
            true -> case (Xs =:= nil orelse Xs =:= []) of
                true -> nil;
                false ->
                    I0 = al_car(Xs),
                    case ((al_car(I0) =:= 187) andalso (al_nth(3, I0) =:= Cnt)) of
                        true -> [al_nth(1, I0), al_nth(2, I0), al_wrap((xa_be_x64_avx_imm4(I0) - al_wrap((8 * J)))), -1, al_cdr(Xs)];
                        false -> nil
                    end
            end;
            false -> case ((J =:= 0) andalso (IdxR >= 0)) of
                true -> case (Xs =:= nil orelse Xs =:= []) of
                    true -> nil;
                    false ->
                        I0_1 = al_car(Xs),
                        case ((al_car(I0_1) =:= 187) andalso (al_nth(3, I0_1) =:= IdxR)) of
                            true -> [al_nth(1, I0_1), al_nth(2, I0_1), xa_be_x64_avx_imm4(I0_1), IdxR, al_cdr(Xs)];
                            false -> nil
                        end
                end;
                false -> case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs)) orelse al_null(al_cdr(al_cdr(Xs)))) of
                    true -> nil;
                    false -> I0_2 = al_car(Xs),
                    I1 = al_car(al_cdr(Xs)),
                    I2 = al_nth(2, Xs),
                    O0 = al_car(I0_2),
                    Ix = case (J =:= 0) of
                        true -> case ((O0 =:= 1) andalso (al_nth(2, I0_2) =:= Cnt)) of
                            true -> al_nth(1, I0_2);
                            false -> -1
                        end;
                        false -> case ((O0 =:= 14) andalso (al_nth(2, I0_2) =:= Cnt) andalso (al_nth(3, I0_2) =:= al_wrap((64 * J)))) of
                            true -> al_nth(1, I0_2);
                            false -> -1
                        end
                    end,
                    case ((Ix >= 0) andalso
                        (not (Ix =:= 4)) andalso
                        (not (Ix =:= 5)) andalso
                        (not (Ix =:= Cnt)) andalso
                        (al_car(I1) =:= 36) andalso
                        (al_nth(1, I1) =:= Ix) andalso
                        (al_nth(2, I1) =:= 3) andalso
                        (al_car(I2) =:= 187) andalso
                        (al_nth(3, I2) =:= Ix)) of
                        true -> [al_nth(1, I2), al_nth(2, I2), xa_be_x64_avx_imm4(I2), Ix, al_cdr(al_cdr(al_cdr(Xs)))];
                        false -> nil
                    end
                end
            end
        end
    end.

%% Return explicit 5th-operand displacement of `(187 dst base idx [disp])` (0 when omitted).
% local
xa_be_x64_avx_imm4(Ins) ->
    case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(Ins))))) of
        true -> al_nth(4, Ins);
        false -> 0
    end.

%% Scan forward in `xs` collecting one lane's instructions until the next lane header `j+1` (or end when `j=3`).
% local
% -spec xa_be_x64_lf_take_lane(any(), integer(), integer(), any(), any(), any()) -> any().
xa_be_x64_lf_take_lane(Xs, J, Step, Cnt, IdxR, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> case (J =:= 3) of
            true -> [lists:reverse(Acc)];
            false -> nil
        end;
        false -> case ((J < 3) andalso (not al_null(xa_be_x64_lf_lane_hdr(Xs, al_wrap((J + 1)), Step, Cnt, IdxR)))) of
            true -> al_cons(lists:reverse(Acc), Xs);
            false -> case al_null(xa_be_x64_lf_alu_rw(al_car(Xs))) of
                true -> nil;
                false -> xa_be_x64_lf_take_lane(al_cdr(Xs), J, Step, Cnt, IdxR, al_cons(al_car(Xs), Acc))
            end
        end
    end.

%% Split a 4-lane contiguous u64 load loop body into `(list dst base disp idx-mask lane0)` when all 4 lanes match.
% local
% -spec xa_be_x64_lf_split_lanes(any(), integer(), any(), any()) -> any().
xa_be_x64_lf_split_lanes(Body, Step, Cnt, IdxR) ->
    H0 = xa_be_x64_lf_lane_hdr(Body, 0, Step, Cnt, IdxR),
    case (H0 =:= nil orelse H0 =:= []) of
        true -> nil;
        false ->
            Dst = al_nth(0, H0),
            Base = al_nth(1, H0),
            Disp = al_nth(2, H0),
            Ix0 = al_nth(3, H0),
            T0 = xa_be_x64_lf_take_lane(al_nth(4, H0), 0, Step, Cnt, IdxR, nil),
            case ((T0 =:= nil orelse T0 =:= []) orelse
                (Base =:= 4) orelse
                (Base =:= 5) orelse
                (Base =:= Cnt) orelse
                (Dst =:= 4) orelse
                (Dst =:= 5) orelse
                (Dst =:= Base) orelse
                (Dst =:= Cnt) orelse
                (not al_truthy(xa_be_x64_i32_fits(Disp)))) of
                true -> nil;
                false ->
                    L0 = al_car(T0),
                    H1 = xa_be_x64_lf_lane_hdr(al_cdr(T0), 1, Step, Cnt, IdxR),
                    T1 = case (H1 =:= nil orelse H1 =:= []) of
                        true -> nil;
                        false -> xa_be_x64_lf_take_lane(al_nth(4, H1), 1, Step, Cnt, IdxR, nil)
                    end,
                    H2 = case (T1 =:= nil orelse T1 =:= []) of
                        true -> nil;
                        false -> xa_be_x64_lf_lane_hdr(al_cdr(T1), 2, Step, Cnt, IdxR)
                    end,
                    T2 = case (H2 =:= nil orelse H2 =:= []) of
                        true -> nil;
                        false -> xa_be_x64_lf_take_lane(al_nth(4, H2), 2, Step, Cnt, IdxR, nil)
                    end,
                    H3 = case (T2 =:= nil orelse T2 =:= []) of
                        true -> nil;
                        false -> xa_be_x64_lf_lane_hdr(al_cdr(T2), 3, Step, Cnt, IdxR)
                    end,
                    T3 = case (H3 =:= nil orelse H3 =:= []) of
                        true -> nil;
                        false -> xa_be_x64_lf_take_lane(al_nth(4, H3), 3, Step, Cnt, IdxR, nil)
                    end,
                    case ((T3 =:= nil orelse T3 =:= []) orelse
                        (not al_null(al_cdr(T3))) orelse
                        (not ((al_nth(0, H1) =:= Dst) andalso (al_nth(1, H1) =:= Base) andalso (al_nth(2, H1) =:= Disp))) orelse
                        (not ((al_nth(0, H2) =:= Dst) andalso (al_nth(1, H2) =:= Base) andalso (al_nth(2, H2) =:= Disp))) orelse
                        (not ((al_nth(0, H3) =:= Dst) andalso (al_nth(1, H3) =:= Base) andalso (al_nth(2, H3) =:= Disp))) orelse
                        (not ((L0 =:= al_car(T1)) andalso (L0 =:= al_car(T2)) andalso (L0 =:= al_car(T3))))) of
                        true -> nil;
                        false ->
                            Ixm = (case (Ix0 >= 0) of
    true -> al_wrap((1 bsl (Ix0 band 63)));
    false -> 0
end bor (case (al_nth(3, H1) >= 0) of
    true -> al_wrap((1 bsl (al_nth(3, H1) band 63)));
    false -> 0
end bor (case (al_nth(3, H2) >= 0) of
    true -> al_wrap((1 bsl (al_nth(3, H2) band 63)));
    false -> 0
end bor case (al_nth(3, H3) >= 0) of
    true -> al_wrap((1 bsl (al_nth(3, H3) band 63)));
    false -> 0
end))),
                            [Dst, Base, Disp, Ixm, L0]
                    end
            end
    end.

%% Intern invariant `(tag . val)` into `inv-m`/`inv-rev` and append `('inv idx)` to reversed `nodes`.
% local
xa_be_x64_lf_inv(Ck, Nodes, Nn, InvM, InvRev) ->
    Hit = maps:get(Ck, InvM, nil),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> [al_cdr(Hit), Nodes, Nn, InvM, InvRev];
        false ->
            Idx = al_len(InvM),
            [
                Nn,
                al_cons([inv, Idx], Nodes),
                al_wrap((Nn + 1)),
                al_put(InvM, Ck, al_cons(Idx, Nn)),
                al_cons(Ck, InvRev)
            ]
    end.

%% Resolve source register `r` in `prep` DAG: either already computed in `env` or strictly loop-invariant (`not in lane-wmask`).
% local
xa_be_x64_lf_src(R, Env, LaneWmask, Nodes, Nn, InvM, InvRev) ->
    case maps:is_key(R, Env) of
        true -> [maps:get(R, Env, nil), Nodes, Nn, InvM, InvRev];
        false -> case ((not (R =:= 4)) andalso
            (not (R =:= 5)) andalso
            ((LaneWmask band al_wrap((1 bsl (R band 63)))) =:= 0)) of
            true -> xa_be_x64_lf_inv(al_cons(reg, R), Nodes, Nn, InvM, InvRev);
            false -> nil
        end
    end.

%% Build the longest pure-ALU `prep` DAG prefix of `lane`, stopping at the first loop-carried `fold` instruction.
% local
xa_be_x64_lf_build_prep(Xs, LaneWmask, Env, Nodes, Nn, InvM, InvRev, Pwm, HasMul) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [nil, Env, Nodes, InvRev, Pwm, HasMul];
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case (Op =:= 1) of
                true -> Sr = xa_be_x64_lf_src(al_nth(2, Ins), Env, LaneWmask, Nodes, Nn, InvM, InvRev),
                case (Sr =:= nil orelse Sr =:= []) of
                    true -> [Xs, Env, Nodes, InvRev, Pwm, HasMul];
                    false ->
                        xa_be_x64_lf_build_prep(
                            R1,
                            LaneWmask,
                            al_put(Env, al_nth(1, Ins), al_nth(0, Sr)),
                            al_nth(1, Sr),
                            al_nth(2, Sr),
                            al_nth(3, Sr),
                            al_nth(4, Sr),
                            (Pwm bor al_wrap((1 bsl (al_nth(1, Ins) band 63)))),
                            HasMul
                        )
                end;
                false -> case (Op =:= 4) of
                    true -> K = al_nth(2, Ins),
                    case (not (is_number(K) andalso (not is_float(K)))) of
                        true -> [Xs, Env, Nodes, InvRev, Pwm, HasMul];
                        false ->
                            Ir = xa_be_x64_lf_inv(al_cons(imm, K), Nodes, Nn, InvM, InvRev),
                            xa_be_x64_lf_build_prep(
                                R1,
                                LaneWmask,
                                al_put(Env, al_nth(1, Ins), al_nth(0, Ir)),
                                al_nth(1, Ir),
                                al_nth(2, Ir),
                                al_nth(3, Ir),
                                al_nth(4, Ir),
                                (Pwm bor al_wrap((1 bsl (al_nth(1, Ins) band 63)))),
                                HasMul
                            )
                    end;
                    false -> case ((Op =:= 163) andalso (al_nth(1, Ins) =:= al_nth(2, Ins))) of
                        true -> Ir_1 = xa_be_x64_lf_inv(al_cons(imm, 0), Nodes, Nn, InvM, InvRev),
                        xa_be_x64_lf_build_prep(
                            R1,
                            LaneWmask,
                            al_put(Env, al_nth(1, Ins), al_nth(0, Ir_1)),
                            al_nth(1, Ir_1),
                            al_nth(2, Ir_1),
                            al_nth(3, Ir_1),
                            al_nth(4, Ir_1),
                            (Pwm bor al_wrap((1 bsl (al_nth(1, Ins) band 63)))),
                            HasMul
                        );
                        false -> case ((Op =:= 11) orelse (Op =:= 12) orelse (Op =:= 14)) of
                            true -> D = al_nth(1, Ins),
                            S = case (Op =:= 14) of
                                true -> al_nth(2, Ins);
                                false -> D
                            end,
                            K_1 = case (Op =:= 14) of
                                true -> al_nth(3, Ins);
                                false -> al_nth(2, Ins)
                            end,
                            Sr_1 = case (is_number(K_1) andalso (not is_float(K_1))) of
                                true -> xa_be_x64_lf_src(S, Env, LaneWmask, Nodes, Nn, InvM, InvRev);
                                false -> nil
                            end,
                            case (Sr_1 =:= nil orelse Sr_1 =:= []) of
                                true -> [Xs, Env, Nodes, InvRev, Pwm, HasMul];
                                false -> case (K_1 =:= 0) of
                                    true -> xa_be_x64_lf_build_prep(
                                        R1,
                                        LaneWmask,
                                        al_put(Env, D, al_nth(0, Sr_1)),
                                        al_nth(1, Sr_1),
                                        al_nth(2, Sr_1),
                                        al_nth(3, Sr_1),
                                        al_nth(4, Sr_1),
                                        (Pwm bor al_wrap((1 bsl (D band 63)))),
                                        HasMul
                                    );
                                    false -> Ir_2 = xa_be_x64_lf_inv(
                                        al_cons(imm, K_1),
                                        al_nth(1, Sr_1),
                                        al_nth(2, Sr_1),
                                        al_nth(3, Sr_1),
                                        al_nth(4, Sr_1)
                                    ),
                                    Bop = case (Op =:= 12) of
                                        true -> sub;
                                        false -> add
                                    end,
                                    Nd = [bin, Bop, al_nth(0, Sr_1), al_nth(0, Ir_2)],
                                    xa_be_x64_lf_build_prep(
                                        R1,
                                        LaneWmask,
                                        al_put(Env, D, al_nth(2, Ir_2)),
                                        al_cons(Nd, al_nth(1, Ir_2)),
                                        al_wrap((al_nth(2, Ir_2) + 1)),
                                        al_nth(3, Ir_2),
                                        al_nth(4, Ir_2),
                                        (Pwm bor al_wrap((1 bsl (D band 63)))),
                                        HasMul
                                    )
                                end
                            end;
                            false -> case ((Op =:= 34) orelse (Op =:= 35) orelse (Op =:= 183)) of
                                true -> D_1 = al_nth(1, Ins),
                                K_2 = al_nth(2, Ins),
                                Sr_2 = case ((K_2 >= 1) andalso (K_2 =< 63)) of
                                    true -> xa_be_x64_lf_src(D_1, Env, LaneWmask, Nodes, Nn, InvM, InvRev);
                                    false -> nil
                                end,
                                case (Sr_2 =:= nil orelse Sr_2 =:= []) of
                                    true -> [Xs, Env, Nodes, InvRev, Pwm, HasMul];
                                    false ->
                                        Nd_1 = [
                                            sh,
                                            case Op of
                                                34 -> shl;
                                                35 -> shr;
                                                _ -> ror
                                            end,
                                            al_nth(0, Sr_2),
                                            K_2
                                        ],
                                        xa_be_x64_lf_build_prep(
                                            R1,
                                            LaneWmask,
                                            al_put(Env, D_1, al_nth(2, Sr_2)),
                                            al_cons(Nd_1, al_nth(1, Sr_2)),
                                            al_wrap((al_nth(2, Sr_2) + 1)),
                                            al_nth(3, Sr_2),
                                            al_nth(4, Sr_2),
                                            (Pwm bor al_wrap((1 bsl (D_1 band 63)))),
                                            HasMul
                                        )
                                end;
                                false -> case ((Op =:= 23) orelse
                                    (Op =:= 24) orelse
                                    (Op =:= 25) orelse
                                    (Op =:= 26) orelse
                                    (Op =:= 27) orelse
                                    (Op =:= 37)) of
                                    true -> D_2 = al_nth(1, Ins),
                                    S_1 = al_nth(2, Ins),
                                    Sa = xa_be_x64_lf_src(D_2, Env, LaneWmask, Nodes, Nn, InvM, InvRev),
                                    Sb = case (Sa =:= nil orelse Sa =:= []) of
                                        true -> nil;
                                        false -> xa_be_x64_lf_src(S_1, Env, LaneWmask, al_nth(1, Sa), al_nth(2, Sa), al_nth(3, Sa), al_nth(4, Sa))
                                    end,
                                    case (Sb =:= nil orelse Sb =:= []) of
                                        true -> [Xs, Env, Nodes, InvRev, Pwm, HasMul];
                                        false ->
                                            Nd_2 = [
                                                bin,
                                                case Op of
                                                    23 -> add;
                                                    24 -> sub;
                                                    25 -> 'or';
                                                    26 -> 'and';
                                                    27 -> 'xor';
                                                    _ -> mul
                                                end,
                                                al_nth(0, Sa),
                                                al_nth(0, Sb)
                                            ],
                                            xa_be_x64_lf_build_prep(
                                                R1,
                                                LaneWmask,
                                                al_put(Env, D_2, al_nth(2, Sb)),
                                                al_cons(Nd_2, al_nth(1, Sb)),
                                                al_wrap((al_nth(2, Sb) + 1)),
                                                al_nth(3, Sb),
                                                al_nth(4, Sb),
                                                (Pwm bor al_wrap((1 bsl (D_2 band 63)))),
                                                case HasMul of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (Op =:= 37) end
                                            )
                                    end;
                                    false -> [Xs, Env, Nodes, InvRev, Pwm, HasMul]
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Return the sole bit index (`0..15`) when 16-bit mask `m` is a power of two, else `-1`.
% local
% -spec xa_be_x64_lf_single_bit(integer(), integer()) -> integer().
xa_be_x64_lf_single_bit(M, I) ->
    case ((M =< 0) orelse (not ((M band al_wrap((M - 1))) =:= 0))) of
        true -> -1;
        false -> case (not ((M band al_wrap((1 bsl (I band 63)))) =:= 0)) of
            true -> I;
            false -> xa_be_x64_lf_single_bit(M, al_wrap((I + 1)))
        end
    end.

%% Analyze a single-block counted loop for 4-lane AVX2 u64 load-prep + serial scalar fold; returns plan list or nil.
% -spec xa_be_x64_lf_analyze(any(), any(), any(), any(), integer()) -> any().
xa_be_x64_lf_analyze(OrigRev, Acc, EntryLive, ExitLive, RefCnt) ->
    case ((not (RefCnt =:= 1)) orelse
        (not ((EntryLive band 65536) =:= 0)) orelse
        (not ((ExitLive band 65536) =:= 0))) of
        true -> nil;
        false ->
            Lm = xa_be_x64_lf_match_latch(OrigRev, Acc),
            case (Lm =:= nil orelse Lm =:= []) of
                true -> nil;
                false ->
                    Kind = al_nth(0, Lm),
                    Cnt = al_nth(1, Lm),
                    Lim = al_nth(2, Lm),
                    IdxR = al_nth(3, Lm),
                    Step = al_nth(4, Lm),
                    Sp = xa_be_x64_lf_split_lanes(al_nth(5, Lm), Step, Cnt, IdxR),
                    case (Sp =:= nil orelse Sp =:= []) of
                        true -> nil;
                        false ->
                            Dst = al_nth(0, Sp),
                            Base = al_nth(1, Sp),
                            Disp = al_nth(2, Sp),
                            Ixm = al_nth(3, Sp),
                            Lane0 = al_nth(4, Sp),
                            Lrw = xa_be_x64_lf_seq_rw(Lane0, 0, 0, 0),
                            case (Lrw =:= nil orelse Lrw =:= []) of
                                true -> nil;
                                false ->
                                    LaneWm = (al_nth(2, Lrw) bor (Ixm bor al_wrap((1 bsl (Dst band 63))))),
                                    LimM = case (Kind =:= 'jl-r') of
                                        true -> al_wrap((1 bsl (Lim band 63)));
                                        false -> 0
                                    end,
                                    FixM = (al_wrap((1 bsl (Base band 63))) bor (al_wrap((1 bsl (Cnt band 63))) bor LimM)),
                                    case (not ((LaneWm band FixM) =:= 0)) of
                                        true -> nil;
                                        false ->
                                            NonInvWm = (LaneWm bor (al_wrap((1 bsl (Cnt band 63))) bor case (IdxR >= 0) of
    true -> al_wrap((1 bsl (IdxR band 63)));
    false -> 0
end)),
                                            Pr = xa_be_x64_lf_build_prep(
                                                Lane0,
                                                NonInvWm,
                                                al_put(#{}, Dst, 0),
                                                [[ld]],
                                                1,
                                                #{},
                                                nil,
                                                (Ixm bor al_wrap((1 bsl (Dst band 63)))),
                                                nil
                                            ),
                                            Fold = al_nth(0, Pr),
                                            Env = al_nth(1, Pr),
                                            NodesRev = al_nth(2, Pr),
                                            InvRev = al_nth(3, Pr),
                                            Pwm = al_nth(4, Pr),
                                            HasMul = al_nth(5, Pr),
                                            Frw = case ((not al_truthy(HasMul)) orelse (Fold =:= nil orelse Fold =:= [])) of
                                                true -> nil;
                                                false -> xa_be_x64_lf_seq_rw(Fold, 0, 0, 0)
                                            end,
                                            case (Frw =:= nil orelse Frw =:= []) of
                                                true -> nil;
                                                false ->
                                                    Flin = al_nth(0, Frw),
                                                    Fwm = al_nth(2, Frw),
                                                    KOut = xa_be_x64_lf_single_bit((Pwm band Flin), 0),
                                                    DeadPm = (Pwm band ((case (KOut >= 0) of
    true -> al_wrap((1 bsl (KOut band 63)));
    false -> 0
end bor case (IdxR >= 0) of
    true -> al_wrap((1 bsl (IdxR band 63)));
    false -> 0
end) bxor -1)),
                                                    InvConsts = lists:reverse(InvRev),
                                                    InvRm = xa_be_x64_avx_inv_reg_mask(InvConsts, 0),
                                                    case ((KOut < 0) orelse
                                                        (not maps:is_key(KOut, Env)) orelse
                                                        (not ((DeadPm band ExitLive) =:= 0)) orelse
                                                        (not ((Fwm band InvRm) =:= 0))) of
                                                        true -> nil;
                                                        false ->
                                                            [
                                                                Kind,
                                                                Cnt,
                                                                Lim,
                                                                IdxR,
                                                                Step,
                                                                Base,
                                                                Disp,
                                                                xa_air_list_to_vec(lists:reverse(NodesRev)),
                                                                InvConsts,
                                                                KOut,
                                                                maps:get(KOut, Env, nil),
                                                                Fold,
                                                                LaneWm,
                                                                al_nth(1, Lrw),
                                                                InvRm,
                                                                Dst,
                                                                Lane0
                                                            ]
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Validate arity, register bounds, and imm8/lane bounds for 256-bit AVX2 integer & VEX.128 vmovq MIR opcodes 249..260.
xa_be_x64_chk_avx2_int_ok(Op, Ins) ->
    case al_truthy(xa_proper_list_p(Ins)) of
        true ->
            case (xa_list_len(Ins) =:= case Op of
                AlCase_1 when AlCase_1 =:= 256; AlCase_1 =:= 259; AlCase_1 =:= 260 -> 3;
                257 -> 5;
                _ -> 4
            end) of
                true ->
                    case al_truthy(xa_be_x64_chk_reg_p(al_nth(1, Ins))) of
                        true ->
                            case al_truthy(xa_be_x64_chk_reg_p(al_nth(2, Ins))) of
                                true ->
                                    case Op of
                                        AlCase_2 when AlCase_2 =:= 249; AlCase_2 =:= 250; AlCase_2 =:= 251; AlCase_2 =:= 252; AlCase_2 =:= 264 -> xa_be_x64_chk_reg_p(al_nth(3, Ins));
                                        AlCase_3 when AlCase_3 =:= 253; AlCase_3 =:= 254; AlCase_3 =:= 255; AlCase_3 =:= 265 -> (is_number(al_nth(3, Ins)) andalso
                                            (not is_float(al_nth(3, Ins))) andalso
                                            (al_nth(3, Ins) >= 0) andalso
                                            (al_nth(3, Ins) =< 255));
                                        257 -> case al_truthy(xa_be_x64_chk_reg_p(al_nth(3, Ins))) of
                                            true ->
                                                (is_number(al_nth(4, Ins)) andalso
                                                    (not is_float(al_nth(4, Ins))) andalso
                                                    ((al_nth(4, Ins) =:= 0) orelse (al_nth(4, Ins) =:= 1)));
                                            false -> nil
                                        end;
                                        258 -> (is_number(al_nth(3, Ins)) andalso
                                            (not is_float(al_nth(3, Ins))) andalso
                                            ((al_nth(3, Ins) =:= 0) orelse (al_nth(3, Ins) =:= 1)));
                                        _ -> true
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Peel up to 2 trailing `cnt`-copy / `cnt>>3` setup ops from reversed latch tail `r`; returns `(list idx-r copy-r rem)`.
% local
% -spec xa_be_x64_st_peel_tail(any(), any(), any(), any(), integer()) -> any().
xa_be_x64_st_peel_tail(R, Cnt, IdxR, CopyR, N) ->
    case ((R =:= nil orelse R =:= []) orelse (N =< 0)) of
        true -> [IdxR, CopyR, R];
        false ->
            I0 = al_car(R),
            Op0 = al_car(I0),
            case ((IdxR < 0) andalso
                (Op0 =:= 36) andalso
                (al_nth(2, I0) =:= 3) andalso
                al_pairp(al_cdr(R)) andalso
                al_truthy(begin
                    P = al_car(al_cdr(R)),
                    Ir = al_nth(1, I0),
                    ((al_car(P) =:= 1) andalso
                        (al_nth(1, P) =:= Ir) andalso
                        (not (Ir =:= Cnt)) andalso
                        (not (Ir =:= 4)) andalso
                        (not (Ir =:= 5)) andalso
                        (not (Ir =:= CopyR)) andalso
                        ((al_nth(2, P) =:= Cnt) orelse ((CopyR >= 0) andalso (al_nth(2, P) =:= CopyR))))
                end)) of
                true -> xa_be_x64_st_peel_tail(al_cdr(al_cdr(R)), Cnt, al_nth(1, I0), CopyR, al_wrap((N - 1)));
                false -> case ((CopyR < 0) andalso
                    (Op0 =:= 1) andalso
                    (al_nth(2, I0) =:= Cnt) andalso
                    al_truthy(begin
                        Cr = al_nth(1, I0),
                        ((not (Cr =:= Cnt)) andalso
                            (not (Cr =:= 4)) andalso
                            (not (Cr =:= 5)) andalso
                            (not (Cr =:= IdxR)))
                    end)) of
                    true -> xa_be_x64_st_peel_tail(al_cdr(R), Cnt, IdxR, al_nth(1, I0), al_wrap((N - 1)));
                    false -> [IdxR, CopyR, R]
                end
            end
    end.

%% Verify reversed preheader `acc` immediately before `(0 lh)` defines `idx-r = cnt >> 3` and/or `copy-r = cnt`.
% local
xa_be_x64_st_pre_ok_p(Acc, Cnt, IdxR, CopyR, LimR) ->
    case ((IdxR < 0) andalso (CopyR < 0)) of
        true -> true;
        false -> case (Acc =:= nil orelse Acc =:= []) of
            true -> nil;
            false -> I0 = al_car(Acc),
            Op0 = al_car(I0),
            case (al_truthy(case Op0 of
                    AlCase_1 when AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 10; AlCase_1 =:= 22; AlCase_1 =:= 28; AlCase_1 =:= 263; AlCase_1 =:= 51; AlCase_1 =:= 191 -> true;
                    _ -> nil
                end) orelse
                ((LimR >= 0) andalso (Op0 =:= 2) andalso (al_nth(1, I0) =:= LimR) andalso (al_nth(2, I0) =:= 5))) of
                true -> xa_be_x64_st_pre_ok_p(al_cdr(Acc), Cnt, IdxR, CopyR, LimR);
                false -> case ((IdxR >= 0) andalso
                    (Op0 =:= 36) andalso
                    (al_nth(1, I0) =:= IdxR) andalso
                    (al_nth(2, I0) =:= 3) andalso
                    al_pairp(al_cdr(Acc)) andalso
                    al_truthy(begin
                        P = al_car(al_cdr(Acc)),
                        ((al_car(P) =:= 1) andalso
                            (al_nth(1, P) =:= IdxR) andalso
                            ((al_nth(2, P) =:= Cnt) orelse ((CopyR >= 0) andalso (al_nth(2, P) =:= CopyR))))
                    end)) of
                    true -> xa_be_x64_st_pre_ok_p(al_cdr(al_cdr(Acc)), Cnt, -1, CopyR, LimR);
                    false -> case ((CopyR >= 0) andalso
                        (Op0 =:= 1) andalso
                        (al_nth(1, I0) =:= CopyR) andalso
                        (al_nth(2, I0) =:= Cnt)) of
                        true -> xa_be_x64_st_pre_ok_p(al_cdr(Acc), Cnt, IdxR, -1, LimR);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Match a bottom-tested `jl-r`/`jl-m`/`jl-i` latch for Mode 5; returns `(list kind cnt lim idx-r copy-r body-fwd)` or nil.
% local
xa_be_x64_st_match_latch(OrigRev, Acc) ->
    Jcc = al_car(OrigRev),
    R0 = al_cdr(OrigRev),
    case ((R0 =:= nil orelse R0 =:= []) orelse
        (not (((al_car(Jcc) =:= 5) orelse (al_car(Jcc) =:= 6)) andalso (al_nth(1, Jcc) =:= "l")))) of
        true -> nil;
        false ->
            Cmp = al_car(R0),
            Cop = al_car(Cmp),
            R1 = al_cdr(R0),
            Cm = case ((Cop =:= 22) andalso
                (not (al_nth(1, Cmp) =:= al_nth(2, Cmp))) andalso
                (not (al_nth(1, Cmp) =:= 4)) andalso
                (not (al_nth(1, Cmp) =:= 5)) andalso
                (not (al_nth(2, Cmp) =:= 4)) andalso
                (not (al_nth(2, Cmp) =:= 5))) of
                true -> Cnt = al_nth(1, Cmp),
                Lr = al_nth(2, Cmp),
                case ((is_list(R1) andalso R1 =/= []) andalso
                    (al_car(al_car(R1)) =:= 2) andalso
                    (al_nth(1, al_car(R1)) =:= Lr) andalso
                    (al_nth(2, al_car(R1)) =:= 5) andalso
                    is_number(al_nth(3, al_car(R1))) andalso
                    (al_nth(3, al_car(R1)) < 0) andalso
                    (not (al_nth(3, al_car(R1)) =:= -8))) of
                    true -> ['jl-m', Cnt, al_cons(al_nth(3, al_car(R1)), Lr), al_cdr(R1)];
                    false -> ['jl-r', Cnt, Lr, R1]
                end;
                false -> case ((Cop =:= 10) andalso
                    (not (al_nth(1, Cmp) =:= 4)) andalso
                    (not (al_nth(1, Cmp) =:= 5)) andalso
                    is_number(al_nth(2, Cmp)) andalso
                    al_truthy(xa_be_x64_i32_fits(al_nth(2, Cmp)))) of
                    true -> ['jl-i', al_nth(1, Cmp), al_nth(2, Cmp), R1];
                    false -> nil
                end
            end,
            case (Cm =:= nil orelse Cm =:= []) of
                true -> nil;
                false ->
                    Kind = al_nth(0, Cm),
                    Cnt_1 = al_nth(1, Cm),
                    Lim = al_nth(2, Cm),
                    LimR = case (Kind =:= 'jl-m') of
                        true -> al_cdr(Lim);
                        false -> -1
                    end,
                    Pt = xa_be_x64_st_peel_tail(al_nth(3, Cm), Cnt_1, -1, -1, 2),
                    IdxR = al_nth(0, Pt),
                    CopyR = al_nth(1, Pt),
                    case (((LimR < 0) orelse ((not (LimR =:= IdxR)) andalso (not (LimR =:= CopyR)))) andalso
                        al_truthy(xa_be_x64_st_pre_ok_p(Acc, Cnt_1, IdxR, CopyR, LimR))) of
                        true -> [Kind, Cnt_1, Lim, IdxR, CopyR, lists:reverse(al_nth(2, Pt))];
                        false -> nil
                    end
            end
    end.

%% Fail-closed check proving raw scratch slot `off` is unconditionally overwritten in `xs` before any read/branch/call.
% local
% -spec xa_be_x64_st_slot_dead_p(any(), any(), integer()) -> any().
xa_be_x64_st_slot_dead_p(Xs, Off, Fuel) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 0) orelse (Op =:= 51) orelse (Op =:= 191)) of
                true -> xa_be_x64_st_slot_dead_p(al_cdr(Xs), Off, al_wrap((Fuel - 1)));
                false -> case (((Op =:= 3) orelse (Op =:= 142)) andalso
                    (al_nth(1, Ins) =:= 5) andalso
                    (al_nth(2, Ins) =:= Off)) of
                    true -> true;
                    false -> case ((Op =:= 2) andalso
                        (al_nth(2, Ins) =:= 5) andalso
                        ((al_nth(3, Ins) >= al_wrap((Off + 8))) orelse (al_wrap((al_nth(3, Ins) + 8)) =< Off))) of
                        true -> xa_be_x64_st_slot_dead_p(al_cdr(Xs), Off, al_wrap((Fuel - 1)));
                        false -> case (al_truthy(case Op of
                                AlCase_1 when AlCase_1 =:= 1; AlCase_1 =:= 3; AlCase_1 =:= 4; AlCase_1 =:= 11; AlCase_1 =:= 12; AlCase_1 =:= 14; AlCase_1 =:= 23; AlCase_1 =:= 24; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 31; AlCase_1 =:= 32; AlCase_1 =:= 33; AlCase_1 =:= 34; AlCase_1 =:= 35; AlCase_1 =:= 36; AlCase_1 =:= 37; AlCase_1 =:= 61; AlCase_1 =:= 62; AlCase_1 =:= 77; AlCase_1 =:= 142; AlCase_1 =:= 148; AlCase_1 =:= 163; AlCase_1 =:= 183 -> true;
                                _ -> nil
                            end) andalso
                            (not (((Op =:= 1) orelse (Op =:= 14)) andalso (al_nth(2, Ins) =:= 5))) andalso
                            (not ((Op =:= 148) andalso ((al_nth(2, Ins) =:= 5) orelse (al_nth(3, Ins) =:= 5))))) of
                            true -> xa_be_x64_st_slot_dead_p(al_cdr(Xs), Off, al_wrap((Fuel - 1)));
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Verify all scratch slots in `ws` are overwritten in `after` or strictly dead raw spills outside loop `lh`.
% local
% -spec xa_be_x64_st_slots_dead_p(any(), any(), any(), any(), integer()) -> any().
xa_be_x64_st_slots_dead_p(Ws, After, IrAll, Lh, RawHi) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> true;
        false -> case (al_truthy(xa_be_x64_st_slot_dead_p(After, al_car(Ws), 12)) orelse
            ((RawHi < 0) andalso
                (al_car(Ws) < RawHi) andalso
                al_truthy(xa_be_x64_st_slot_out_ok(IrAll, Lh, al_car(Ws), 0)))) of
            true -> xa_be_x64_st_slots_dead_p(al_cdr(Ws), After, IrAll, Lh, RawHi);
            false -> nil
        end
    end.

%% Copy length-`n` vector `v` into a fresh `vec`.
% local
xa_be_x64_avx_copy_vec(V, I, N, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> xa_be_x64_avx_copy_vec(V, al_wrap((I + 1)), N, al_cons(al_at(V, I), Acc))
    end.

%% Symbolically execute one body instruction for Mode 5; state `s` = `(vec env st def-m use-m base tagged loads mid-env senv wslots)`.
% local
xa_be_x64_st_sym_step(Ins, S, Cnt) ->
    Op = al_car(Ins),
    Env = al_at(S, 0),
    St = al_at(S, 1),
    Dm = al_at(S, 2),
    Um = al_at(S, 3),
    Base = al_at(S, 4),
    Tgd = al_at(S, 5),
    Lds = al_at(S, 6),
    Menv = al_at(S, 7),
    Senv = al_at(S, 8),
    Wsl = al_at(S, 9),
    Nodes = al_car(St),
    Nn = al_car(al_cdr(St)),
    case ((Op =:= 51) orelse (Op =:= 191)) of
        true -> S;
        false -> case (Op =:= 1) of
            true -> D = al_nth(1, Ins),
            Sr = al_nth(2, Ins),
            case ((D =:= 4) orelse (D =:= 5) orelse (Sr =:= 4) orelse (Sr =:= 5)) of
                true -> nil;
                false ->
                    al_vec([
                        vec_set(Env, D, al_at(Env, Sr)),
                        St,
                        (Dm bor al_wrap((1 bsl (D band 63)))),
                        xa_be_x64_avx_read_bit(Sr, Dm, Um),
                        Base,
                        Tgd,
                        Lds,
                        Menv,
                        Senv,
                        Wsl
                    ])
            end;
            false -> case (Op =:= 3) of
                true -> Off = al_nth(2, Ins),
                Src = al_nth(3, Ins),
                case ((not (al_nth(1, Ins) =:= 5)) orelse
                    (Off >= 0) orelse
                    (Off =:= -8) orelse
                    (not ((Off band 7) =:= 0)) orelse
                    (Src =:= 4) orelse
                    (Src =:= 5)) of
                    true -> nil;
                    false ->
                        al_vec([
                            Env,
                            St,
                            Dm,
                            xa_be_x64_avx_read_bit(Src, Dm, Um),
                            Base,
                            Tgd,
                            Lds,
                            Menv,
                            al_put(Senv, Off, al_at(Env, Src)),
                            case maps:is_key(Off, Senv) of
                                true -> Wsl;
                                false -> al_cons(Off, Wsl)
                            end
                        ])
                end;
                false -> case (Op =:= 2) of
                    true -> D_1 = al_nth(1, Ins),
                    Off_1 = al_nth(3, Ins),
                    case ((not (al_nth(2, Ins) =:= 5)) orelse
                        (D_1 =:= 4) orelse
                        (D_1 =:= 5) orelse
                        (not maps:is_key(Off_1, Senv))) of
                        true -> nil;
                        false ->
                            al_vec([
                                vec_set(Env, D_1, maps:get(Off_1, Senv, nil)),
                                St,
                                (Dm bor al_wrap((1 bsl (D_1 band 63)))),
                                Um,
                                Base,
                                Tgd,
                                Lds,
                                Menv,
                                Senv,
                                Wsl
                            ])
                    end;
                    false -> case (Op =:= 187) of
                        true -> D_2 = al_nth(1, Ins),
                        B = al_nth(2, Ins),
                        Ix = al_nth(3, Ins),
                        Nl = xa_list_len(Lds),
                        Bsp = al_nth(al_wrap((al_wrap((Nn - 1)) - al_at(Env, B))), Nodes),
                        Isp = al_nth(al_wrap((al_wrap((Nn - 1)) - al_at(Env, Ix))), Nodes),
                        case ((Nl >= 8) orelse
                            (D_2 =:= 4) orelse
                            (D_2 =:= 5) orelse
                            (B =:= 4) orelse
                            (B =:= 5) orelse
                            (B =:= Cnt) orelse
                            (Ix =:= 4) orelse
                            (Ix =:= 5) orelse
                            (not (al_car(Bsp) =:= init)) orelse
                            ((Base >= 0) andalso (not (Base =:= al_nth(1, Bsp)))) orelse
                            (not ((al_car(Isp) =:= bidx) orelse (al_car(Isp) =:= cnt)))) of
                            true -> nil;
                            false ->
                                IsT = (al_car(Isp) =:= bidx),
                                case ((Nl > 0) andalso (not (IsT =:= Tgd))) of
                                    true -> nil;
                                    false ->
                                        N = xa_be_x64_avx_intern([ld, Nl], St),
                                        U1 = xa_be_x64_avx_read_bit(B, Dm, xa_be_x64_avx_read_bit(Ix, Dm, Um)),
                                        al_vec([
                                            vec_set(Env, D_2, al_car(N)),
                                            al_cdr(N),
                                            (Dm bor al_wrap((1 bsl (D_2 band 63)))),
                                            U1,
                                            al_nth(1, Bsp),
                                            IsT,
                                            al_cons(al_cons((al_nth(1, Isp) + xa_be_x64_avx_imm4(Ins)), al_car(N)), Lds),
                                            case (Nl =:= 4) of
                                                true -> xa_be_x64_avx_copy_vec(Env, 0, 16, nil);
                                                false -> Menv
                                            end,
                                            Senv,
                                            Wsl
                                        ])
                                end
                        end;
                        false -> case ((Op =:= 11) orelse (Op =:= 12) orelse (Op =:= 14)) of
                            true -> D_3 = al_nth(1, Ins),
                            Sr_1 = case (Op =:= 14) of
                                true -> al_nth(2, Ins);
                                false -> D_3
                            end,
                            K = case (Op =:= 14) of
                                true -> al_nth(3, Ins);
                                false -> al_nth(2, Ins)
                            end,
                            Ssp = case ((D_3 =:= 4) orelse
                                (D_3 =:= 5) orelse
                                (Sr_1 =:= 4) orelse
                                (Sr_1 =:= 5) orelse
                                (not is_number(K)) orelse
                                is_float(K)) of
                                true -> nil;
                                false -> al_nth(al_wrap((al_wrap((Nn - 1)) - al_at(Env, Sr_1))), Nodes)
                            end,
                            case (Ssp =:= nil orelse Ssp =:= []) of
                                true -> nil;
                                false -> case ((al_car(Ssp) =:= cnt) orelse (al_car(Ssp) =:= bidx)) of
                                    true -> Nc = (al_nth(1, Ssp) + case (Op =:= 12) of
    true -> (0 - K);
    false -> K
end),
                                    case (not al_truthy(xa_be_x64_i32_fits(Nc))) of
                                        true -> nil;
                                        false ->
                                            N_1 = xa_be_x64_avx_intern([al_car(Ssp), Nc], St),
                                            al_vec([
                                                vec_set(Env, D_3, al_car(N_1)),
                                                al_cdr(N_1),
                                                (Dm bor al_wrap((1 bsl (D_3 band 63)))),
                                                xa_be_x64_avx_read_bit(Sr_1, Dm, Um),
                                                Base,
                                                Tgd,
                                                Lds,
                                                Menv,
                                                Senv,
                                                Wsl
                                            ])
                                    end;
                                    false -> case (D_3 =:= Cnt) of
                                        true -> nil;
                                        false -> R = xa_be_x64_avx_sym_step(Ins, Env, St, Dm, Um, -1, nil),
                                        case (R =:= nil orelse R =:= []) of
                                            true -> nil;
                                            false -> al_vec([al_nth(0, R), al_nth(1, R), al_nth(2, R), al_nth(3, R), Base, Tgd, Lds, Menv, Senv, Wsl])
                                        end
                                    end
                                end
                            end;
                            false -> case ((Op =:= 36) andalso
                                (al_nth(2, Ins) =:= 3) andalso
                                (not (al_nth(1, Ins) =:= 4)) andalso
                                (not (al_nth(1, Ins) =:= 5)) andalso
                                (not (al_nth(1, Ins) =:= Cnt))) of
                                true -> D_4 = al_nth(1, Ins),
                                Dsp = al_nth(al_wrap((al_wrap((Nn - 1)) - al_at(Env, D_4))), Nodes),
                                case ((al_car(Dsp) =:= cnt) andalso ((al_nth(1, Dsp) band 7) =:= 0)) of
                                    true ->
                                        N_2 = xa_be_x64_avx_intern([bidx, (al_nth(1, Dsp) bsr 3)], St),
                                        al_vec([
                                            vec_set(Env, D_4, al_car(N_2)),
                                            al_cdr(N_2),
                                            (Dm bor al_wrap((1 bsl (D_4 band 63)))),
                                            xa_be_x64_avx_read_bit(D_4, Dm, Um),
                                            Base,
                                            Tgd,
                                            Lds,
                                            Menv,
                                            Senv,
                                            Wsl
                                        ]);
                                    false -> nil
                                end;
                                false -> R_1 = xa_be_x64_avx_sym_step(Ins, Env, St, Dm, Um, Cnt, nil),
                                case (R_1 =:= nil orelse R_1 =:= []) of
                                    true -> nil;
                                    false ->
                                        al_vec([
                                            al_nth(0, R_1),
                                            al_nth(1, R_1),
                                            al_nth(2, R_1),
                                            al_nth(3, R_1),
                                            Base,
                                            Tgd,
                                            Lds,
                                            Menv,
                                            Senv,
                                            Wsl
                                        ])
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Run symbolic execution over all Mode 5 body instructions `xs`.
% local
xa_be_x64_st_sym_loop(Xs, S, Cnt) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> S;
        false -> case (al_car(al_cdr(al_at(S, 1))) > 240) of
            true -> nil;
            false -> S1 = xa_be_x64_st_sym_step(al_car(Xs), S, Cnt),
            case (S1 =:= nil orelse S1 =:= []) of
                true -> nil;
                false -> xa_be_x64_st_sym_loop(al_cdr(Xs), S1, Cnt)
            end
        end
    end.

%% Verify load offsets equal `d0 + 8*k` for `k = 0..n-1` and split load node IDs into `(cons ld0 ld1)`.
% local
xa_be_x64_st_check_lds(Lds, D0, K, Ld0, Ld1) ->
    case (Lds =:= nil orelse Lds =:= []) of
        true -> al_cons(lists:reverse(Ld0), lists:reverse(Ld1));
        false ->
            P = al_car(Lds),
            case (not (al_car(P) =:= (D0 + al_wrap((8 * K))))) of
                true -> nil;
                false ->
                    xa_be_x64_st_check_lds(
                        al_cdr(Lds),
                        D0,
                        al_wrap((K + 1)),
                        case (K < 4) of
                            true -> al_cons(al_cdr(P), Ld0);
                            false -> Ld0
                        end,
                        case (K >= 4) of
                            true -> al_cons(al_cdr(P), Ld1);
                            false -> Ld1
                        end
                    )
            end
    end.

%% Compute bottom-up `(reg-mask . ld-mask)` per node `0..n-1` (bit 16 of `reg-mask` marks `cnt`/`bidx` dependency).
% local
xa_be_x64_st_masks(Nodes, I, N, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Sp = al_at(Nodes, I),
            Op = al_car(Sp),
            M = case Op of
                init -> al_cons(al_wrap((1 bsl (al_nth(1, Sp) band 63))), 0);
                AlCase_1 when AlCase_1 =:= cnt; AlCase_1 =:= bidx -> [65536 | 0];
                const -> [0 | 0];
                ld -> al_cons(0, al_wrap((1 bsl (al_nth(1, Sp) band 63))));
                AlCase_2 when AlCase_2 =:= neg; AlCase_2 =:= 'not'; AlCase_2 =:= shl; AlCase_2 =:= shr; AlCase_2 =:= ror -> al_nth(al_wrap((al_wrap((I - 1)) - al_nth(1, Sp))), Acc);
                _ -> A = al_nth(al_wrap((al_wrap((I - 1)) - al_nth(1, Sp))), Acc),
                B = al_nth(al_wrap((al_wrap((I - 1)) - al_nth(2, Sp))), Acc),
                al_cons((al_car(A) bor al_car(B)), (al_cdr(A) bor al_cdr(B)))
            end,
            xa_be_x64_st_masks(Nodes, al_wrap((I + 1)), N, al_cons(M, Acc))
    end.

%% Order 4 independent accumulators in `state-m` by lane load index `0..3`, or nil.
% local
xa_be_x64_st_order_accs(R, StateM, Env0, Masks, Vvec) ->
    case (R >= 16) of
        true -> case ((al_at(Vvec, 0) >= 0) andalso
            (al_at(Vvec, 1) >= 0) andalso
            (al_at(Vvec, 2) >= 0) andalso
            (al_at(Vvec, 3) >= 0)) of
            true -> [al_at(Vvec, 0), al_at(Vvec, 1), al_at(Vvec, 2), al_at(Vvec, 3)];
            false -> nil
        end;
        false -> case ((StateM band al_wrap((1 bsl (R band 63)))) =:= 0) of
            true -> xa_be_x64_st_order_accs(al_wrap((R + 1)), StateM, Env0, Masks, Vvec);
            false -> M = al_at(Masks, al_at(Env0, R)),
            K = xa_be_x64_lf_single_bit(al_cdr(M), 0),
            case ((K >= 0) andalso
                (K < 4) andalso
                (al_at(Vvec, K) < 0) andalso
                ((al_car(M) band 65536) =:= 0) andalso
                ((al_car(M) band StateM) =:= al_wrap((1 bsl (R band 63))))) of
                true -> xa_be_x64_st_order_accs(al_wrap((R + 1)), StateM, Env0, Masks, vec_set(Vvec, K, R));
                false -> nil
            end
        end
    end.

%% Iterative worklist unifier for 4 parallel stripe lanes into `(list tdag inv-consts root-tid)` (node 0 = `'ld`, 1 = `'acc`).
% local
xa_be_x64_st_unify_wl(Stk, Memo, TdagRev, IcM, IcRev, Nodes, BadRm, Rts) ->
    case (xa_list_len(TdagRev) > 64) of
        true -> nil;
        false -> case (Stk =:= nil orelse Stk =:= []) of
            true -> [xa_air_list_to_vec(lists:reverse(TdagRev)), lists:reverse(IcRev), maps:get(Rts, Memo, nil)];
            false -> Top = al_car(Stk),
            Rest = al_cdr(Stk),
            case (al_car(Top) =:= build) of
                true ->
                    B = al_cdr(Top),
                    Ts = al_nth(0, B),
                    Kind = al_nth(1, B),
                    Op = al_nth(2, B),
                    Tid = xa_list_len(TdagRev),
                    Tn = case (Kind =:= un) of
                        true -> [un, Op, maps:get(al_nth(4, B), Memo, nil)];
                        false -> case (Kind =:= sh) of
                            true -> [sh, Op, maps:get(al_nth(4, B), Memo, nil), al_nth(3, B)];
                            false -> [bin, Op, maps:get(al_nth(4, B), Memo, nil), maps:get(al_nth(5, B), Memo, nil)]
                        end
                    end,
                    xa_be_x64_st_unify_wl(
                        Rest,
                        case maps:is_key(Ts, Memo) of
                            true -> Memo;
                            false -> al_put(Memo, Ts, Tid)
                        end,
                        case maps:is_key(Ts, Memo) of
                            true -> TdagRev;
                            false -> al_cons(Tn, TdagRev)
                        end,
                        IcM,
                        IcRev,
                        Nodes,
                        BadRm,
                        Rts
                    );
                false ->
                    Ts_1 = al_cdr(Top),
                    case maps:is_key(Ts_1, Memo) of
                        true -> xa_be_x64_st_unify_wl(Rest, Memo, TdagRev, IcM, IcRev, Nodes, BadRm, Rts);
                        false ->
                            Id0 = al_car(Ts_1),
                            Sp0 = al_at(Nodes, Id0),
                            Op0 = al_car(Sp0),
                            Tid_1 = xa_list_len(TdagRev),
                            case (al_truthy(xa_be_x64_avx_all_eq_p(al_cdr(Ts_1), Id0)) andalso
                                ((Op0 =:= const) orelse
                                    ((Op0 =:= init) andalso ((BadRm band al_wrap((1 bsl (al_nth(1, Sp0) band 63)))) =:= 0)))) of
                                true -> Dd = xa_be_x64_avx_dedup_item(
                                    al_cons(case (Op0 =:= init) of
                                        true -> reg;
                                        false -> imm
                                    end, al_nth(1, Sp0)),
                                    IcM,
                                    IcRev
                                ),
                                xa_be_x64_st_unify_wl(
                                    Rest,
                                    al_put(Memo, Ts_1, Tid_1),
                                    al_cons([inv, al_car(Dd)], TdagRev),
                                    al_car(al_cdr(Dd)),
                                    al_cdr(al_cdr(Dd)),
                                    Nodes,
                                    BadRm,
                                    Rts
                                );
                                false -> case al_truthy(begin
                                    IsSh = ((Op0 =:= shl) orelse (Op0 =:= shr) orelse (Op0 =:= ror)),
                                    case (al_truthy(IsSh) orelse (Op0 =:= neg) orelse (Op0 =:= 'not')) of
                                        true ->
                                            xa_be_x64_avx_same_op_p(
                                                al_cdr(Ts_1),
                                                Op0,
                                                case al_truthy(IsSh) of
                                                    true -> al_nth(2, Sp0);
                                                    false -> nil
                                                end,
                                                Nodes
                                            );
                                        false -> nil
                                    end
                                end) of
                                    true -> IsSh_1 = ((Op0 =:= shl) orelse (Op0 =:= shr) orelse (Op0 =:= ror)),
                                    C1 = xa_be_x64_avx_nth_child(Ts_1, 1, Nodes, nil),
                                    xa_be_x64_st_unify_wl(
                                        [al_cons(visit, C1) | al_cons([build | [
                                            Ts_1,
                                            case al_truthy(IsSh_1) of
                                                true -> sh;
                                                false -> un
                                            end,
                                            Op0,
                                            case al_truthy(IsSh_1) of
                                                true -> al_nth(2, Sp0);
                                                false -> nil
                                            end,
                                            C1,
                                            nil
                                        ]], Rest)],
                                        Memo,
                                        TdagRev,
                                        IcM,
                                        IcRev,
                                        Nodes,
                                        BadRm,
                                        Rts
                                    );
                                    false -> case (((Op0 =:= add) orelse
                                            (Op0 =:= sub) orelse
                                            (Op0 =:= 'xor') orelse
                                            (Op0 =:= 'or') orelse
                                            (Op0 =:= 'and') orelse
                                            (Op0 =:= mul)) andalso
                                        al_truthy(xa_be_x64_avx_same_op_p(al_cdr(Ts_1), Op0, nil, Nodes))) of
                                        true -> Ch = xa_be_x64_avx_bin_children(Ts_1, (not (Op0 =:= sub)), Nodes),
                                        xa_be_x64_st_unify_wl(
                                            [al_cons(visit, al_car(Ch)) | [al_cons(visit, al_cdr(Ch)) | al_cons([build | [Ts_1, bin, Op0, nil, al_car(Ch), al_cdr(Ch)]], Rest)]],
                                            Memo,
                                            TdagRev,
                                            IcM,
                                            IcRev,
                                            Nodes,
                                            BadRm,
                                            Rts
                                        );
                                        false -> nil
                                    end
                                end
                            end
                    end
            end
        end
    end.

%% Compute per-node `(has-acc . has-ld)` and `(acc-mul . ld-mul)` over unified `tdag`.
% local
xa_be_x64_st_dag_flags(Tdag, I, N, Ha, Hl, Am, Lm) ->
    case (I >= N) of
        true -> [Ha, Hl, Am, Lm];
        false ->
            Nd = al_at(Tdag, I),
            Tag = al_car(Nd),
            case ((Tag =:= ld) orelse (Tag =:= acc) orelse (Tag =:= inv)) of
                true -> xa_be_x64_st_dag_flags(Tdag, al_wrap((I + 1)), N, Ha, Hl, Am, Lm);
                false -> case ((Tag =:= un) orelse (Tag =:= sh)) of
                    true -> A = al_nth(2, Nd),
                    xa_be_x64_st_dag_flags(
                        Tdag,
                        al_wrap((I + 1)),
                        N,
                        vec_set(Ha, I, al_at(Ha, A)),
                        vec_set(Hl, I, al_at(Hl, A)),
                        Am,
                        Lm
                    );
                    false -> A_1 = al_nth(2, Nd),
                    B = al_nth(3, Nd),
                    A1 = case al_at(Ha, A_1) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            al_at(Ha, B)
                    end,
                    L1 = case al_at(Hl, A_1) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            al_at(Hl, B)
                    end,
                    Mp = (al_nth(1, Nd) =:= mul),
                    xa_be_x64_st_dag_flags(
                        Tdag,
                        al_wrap((I + 1)),
                        N,
                        vec_set(Ha, I, A1),
                        vec_set(Hl, I, L1),
                        case Am of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                case al_truthy(Mp) of true -> A1; false -> nil end
                        end,
                        case Lm of
                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                            _ ->
                                case al_truthy(Mp) of
                                    true ->
                                        case (not al_truthy(A1)) of true -> L1; false -> nil end;
                                    false -> nil
                                end
                        end
                    )
                end
            end
    end.

%% Extract linear scalar fold ops from `acc` (node 1) to `root`, returning `(list k-tid fold-ops)` or nil.
% local
xa_be_x64_st_extract_fold(Tdag, Invs, Ha, Hl, I, N, Cur, KTid, Fops) ->
    case (I >= N) of
        true -> case ((KTid >= 0) andalso (is_list(Fops) andalso Fops =/= []) andalso (Cur =:= al_wrap((N - 1)))) of
            true -> [KTid, lists:reverse(Fops)];
            false -> nil
        end;
        false -> case (not al_truthy(al_at(Ha, I))) of
            true -> xa_be_x64_st_extract_fold(Tdag, Invs, Ha, Hl, al_wrap((I + 1)), N, Cur, KTid, Fops);
            false -> Nd = al_at(Tdag, I),
            Tag = al_car(Nd),
            case (((Tag =:= un) orelse (Tag =:= sh)) andalso (al_nth(2, Nd) =:= Cur)) of
                true -> xa_be_x64_st_extract_fold(
                    Tdag,
                    Invs,
                    Ha,
                    Hl,
                    al_wrap((I + 1)),
                    N,
                    I,
                    KTid,
                    al_cons([
                        al_nth(1, Nd),
                        case (Tag =:= sh) of
                            true -> al_nth(3, Nd);
                            false -> nil
                        end
                    ], Fops)
                );
                false -> case (Tag =:= bin) of
                    true -> Op = al_nth(1, Nd),
                    A = al_nth(2, Nd),
                    B = al_nth(3, Nd),
                    Other = case (A =:= Cur) of
                        true -> B;
                        false -> case ((B =:= Cur) andalso (not (Op =:= sub))) of
                            true -> A;
                            false -> -1
                        end
                    end,
                    case (Other < 0) of
                        true -> nil;
                        false ->
                            Ond = al_at(Tdag, Other),
                            case ((al_car(Ond) =:= inv) andalso
                                al_truthy(begin
                                    Ck = al_nth(al_nth(1, Ond), Invs),
                                    case (al_car(Ck) =:= reg) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            case xa_be_x64_i32_fits(al_cdr(Ck)) of
                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                _ ->
                                                    (KTid >= 0)
                                            end
                                    end
                                end)) of
                                true -> xa_be_x64_st_extract_fold(
                                    Tdag,
                                    Invs,
                                    Ha,
                                    Hl,
                                    al_wrap((I + 1)),
                                    N,
                                    I,
                                    KTid,
                                    al_cons([Op, al_nth(al_nth(1, Ond), Invs)], Fops)
                                );
                                false -> case (al_truthy(al_at(Hl, Other)) andalso (KTid < 0)) of
                                    true -> xa_be_x64_st_extract_fold(Tdag, Invs, Ha, Hl, al_wrap((I + 1)), N, I, Other, al_cons([Op, k], Fops));
                                    false -> nil
                                end
                            end
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Rebuild a compact `prep` sub-DAG from nodes `0..k-tid` containing only `(ld)`, prep ops, and prep-only invariants.
% local
xa_be_x64_st_prune_prep(Tdag, Invs, I, KTid, IdM, PRev, IcM, IcRev) ->
    case (I > KTid) of
        true -> [xa_air_list_to_vec(lists:reverse(PRev)), lists:reverse(IcRev), maps:get(KTid, IdM, nil)];
        false ->
            Nd = al_at(Tdag, I),
            Tag = al_car(Nd),
            Nid = xa_list_len(PRev),
            case (Tag =:= ld) of
                true -> xa_be_x64_st_prune_prep(
                    Tdag,
                    Invs,
                    al_wrap((I + 1)),
                    KTid,
                    al_put(IdM, I, 0),
                    al_cons(Nd, PRev),
                    IcM,
                    IcRev
                );
                false -> case (Tag =:= inv) of
                    true -> Dd = xa_be_x64_avx_dedup_item(al_nth(al_nth(1, Nd), Invs), IcM, IcRev),
                    xa_be_x64_st_prune_prep(
                        Tdag,
                        Invs,
                        al_wrap((I + 1)),
                        KTid,
                        al_put(IdM, I, Nid),
                        al_cons([inv, al_car(Dd)], PRev),
                        al_car(al_cdr(Dd)),
                        al_cdr(al_cdr(Dd))
                    );
                    false -> case (((Tag =:= un) orelse (Tag =:= sh)) andalso maps:is_key(al_nth(2, Nd), IdM)) of
                        true -> xa_be_x64_st_prune_prep(
                            Tdag,
                            Invs,
                            al_wrap((I + 1)),
                            KTid,
                            al_put(IdM, I, Nid),
                            al_cons(case (Tag =:= un) of
                                true -> [un, al_nth(1, Nd), maps:get(al_nth(2, Nd), IdM, nil)];
                                false -> [sh, al_nth(1, Nd), maps:get(al_nth(2, Nd), IdM, nil), al_nth(3, Nd)]
                            end, PRev),
                            IcM,
                            IcRev
                        );
                        false -> case ((Tag =:= bin) andalso maps:is_key(al_nth(2, Nd), IdM) andalso maps:is_key(al_nth(3, Nd), IdM)) of
                            true -> xa_be_x64_st_prune_prep(
                                Tdag,
                                Invs,
                                al_wrap((I + 1)),
                                KTid,
                                al_put(IdM, I, Nid),
                                al_cons([bin, al_nth(1, Nd), maps:get(al_nth(2, Nd), IdM, nil), maps:get(al_nth(3, Nd), IdM, nil)], PRev),
                                IcM,
                                IcRev
                            );
                            false -> xa_be_x64_st_prune_prep(Tdag, Invs, al_wrap((I + 1)), KTid, IdM, PRev, IcM, IcRev)
                        end
                    end
                end
            end
    end.

%% Run Mode 5 symbolic execution over `body`, returning state vector `s` or nil.
% local
xa_be_x64_st_run_sym(Body, Cnt, IdxR, CopyR) ->
    Init = xa_be_x64_avx_init_sym(0, nil, nil, #{}),
    N16 = xa_be_x64_avx_intern([cnt, 0], al_nth(1, Init)),
    N17 = xa_be_x64_avx_intern([bidx, 0], al_cdr(N16)),
    E0 = vec_set(al_nth(0, Init), Cnt, al_car(N16)),
    E1 = case (CopyR >= 0) of
        true -> vec_set(E0, CopyR, al_car(N16));
        false -> E0
    end,
    xa_be_x64_st_sym_loop(
        Body,
        al_vec([
            case (IdxR >= 0) of
                true -> vec_set(E1, IdxR, al_car(N17));
                false -> E1
            end,
            al_cdr(N17),
            0,
            0,
            -1,
            nil,
            nil,
            nil,
            #{},
            nil
        ]),
        Cnt
    ).

%% Build final Mode 5 plan (`pure` 5P or `hyb` 5H) from unified `(tdag invs rtid)`, or nil.
% local
xa_be_x64_st_pick_mode(U0) ->
    Tdag = al_nth(0, U0),
    Invs = al_nth(1, U0),
    Rtid = al_nth(2, U0),
    Nt = al_len(Tdag),
    Fl = xa_be_x64_st_dag_flags(
        Tdag,
        2,
        Nt,
        vec_set(xa_be_x64_avx_mkvec(Nt, nil, nil), 1, true),
        vec_set(xa_be_x64_avx_mkvec(Nt, nil, nil), 0, true),
        nil,
        nil
    ),
    case ((not al_truthy(al_nth(2, Fl))) andalso (Nt >= 4)) of
        true -> [pure, Tdag, Invs, Rtid];
        false -> case al_truthy(al_nth(3, Fl)) of
            true -> Ex = xa_be_x64_st_extract_fold(Tdag, Invs, al_nth(0, Fl), al_nth(1, Fl), 2, Nt, 1, -1, nil),
            case (Ex =:= nil orelse Ex =:= []) of
                true -> nil;
                false ->
                    Pr = xa_be_x64_st_prune_prep(Tdag, Invs, 0, al_nth(0, Ex), #{}, nil, #{}, nil),
                    [hyb, al_nth(0, Pr), al_nth(1, Pr), al_nth(2, Pr), al_nth(1, Ex)]
            end;
            false -> nil
        end
    end.

%% Analyze a single-block counted loop for Mode 5 (4-lane parallel stripe 256-bit AVX2, Pure 5P or Hybrid 5H),
%% optionally proving raw intra-loop scratch slots (`< raw-hi`) dead across `ir-all`; returns plan or nil.
% -spec xa_be_x64_st_analyze_x(any(), any(), any(), any(), any(), integer(), any(), any(), integer()) -> any().
xa_be_x64_st_analyze_x(OrigRev, AfterJcc, Acc, EntryLive, ExitLive, RefCnt, IrAll, Lh, RawHi) ->
    Lm = case ((RefCnt =:= 1) andalso ((EntryLive band 65536) =:= 0) andalso ((ExitLive band 65536) =:= 0)) of
        true -> xa_be_x64_st_match_latch(OrigRev, Acc);
        false -> nil
    end,
    case (Lm =:= nil orelse Lm =:= []) of
        true -> nil;
        false ->
            Kind = al_nth(0, Lm),
            Cnt = al_nth(1, Lm),
            Lim = al_nth(2, Lm),
            IdxR = al_nth(3, Lm),
            CopyR = al_nth(4, Lm),
            S = xa_be_x64_st_run_sym(al_nth(5, Lm), Cnt, IdxR, CopyR),
            case (S =:= nil orelse S =:= []) of
                true -> nil;
                false ->
                    Env = al_at(S, 0),
                    Nodes = xa_air_list_to_vec(lists:reverse(al_car(al_at(S, 1)))),
                    Nn = al_len(Nodes),
                    Dm = al_at(S, 2),
                    Um = al_at(S, 3),
                    Base = al_at(S, 4),
                    Tgd = al_at(S, 5),
                    Lds = lists:reverse(al_at(S, 6)),
                    Nl = xa_list_len(Lds),
                    Menv = al_at(S, 7),
                    Csp = al_at(Nodes, al_at(Env, Cnt)),
                    WantSt = al_wrap((case al_truthy(Tgd) of
    true -> 64;
    false -> 8
end * Nl)),
                    LimR = case (Kind =:= 'jl-r') of
                        true -> Lim;
                        false -> case (Kind =:= 'jl-m') of
                            true -> al_cdr(Lim);
                            false -> -1
                        end
                    end,
                    SkipM = (48 bor (al_wrap((1 bsl (Cnt band 63))) bor (case (CopyR >= 0) of
    true -> al_wrap((1 bsl (CopyR band 63)));
    false -> 0
end bor (case (IdxR >= 0) of
    true -> al_wrap((1 bsl (IdxR band 63)));
    false -> 0
end bor case (LimR >= 0) of
    true -> al_wrap((1 bsl (LimR band 63)));
    false -> 0
end)))),
                    StM = ((Dm band (65535 bxor SkipM)) band (Um bor (ExitLive band 65535))),
                    Ldp = case ((Nl =:= 4) orelse (Nl =:= 8)) of
                        true -> xa_be_x64_st_check_lds(Lds, al_car(al_car(Lds)), 0, nil, nil);
                        false -> nil
                    end,
                    case ((Ldp =:= nil orelse Ldp =:= []) orelse
                        (not (al_car(Csp) =:= cnt)) orelse
                        (not (al_nth(1, Csp) =:= WantSt)) orelse
                        (Base < 0) orelse
                        (not ((Dm band al_wrap((1 bsl (Base band 63)))) =:= 0)) orelse
                        ((Kind =:= 'jl-r') andalso (not ((Dm band al_wrap((1 bsl (Lim band 63)))) =:= 0))) orelse
                        ((Kind =:= 'jl-m') andalso (not ((Um band al_wrap((1 bsl (LimR band 63)))) =:= 0))) orelse
                        (not al_truthy(xa_be_x64_i32_fits(al_car(al_car(Lds))))) orelse
                        ((Nl =:= 8) andalso (not al_truthy(xa_be_x64_i32_fits((al_car(al_car(Lds)) + 32))))) orelse
                        (not al_truthy(xa_be_x64_st_slots_dead_p(al_at(S, 9), AfterJcc, IrAll, Lh, RawHi))) orelse
                        ((Kind =:= 'jl-m') andalso maps:is_key(al_car(Lim), al_at(S, 8)))) of
                        true -> nil;
                        false ->
                            Vs = xa_be_x64_st_order_accs(
                                0,
                                StM,
                                case (Nl =:= 8) of
                                    true -> Menv;
                                    false -> Env
                                end,
                                xa_be_x64_st_masks(Nodes, 0, Nn, nil),
                                al_vec([-1, -1, -1, -1])
                            ),
                            case (Vs =:= nil orelse Vs =:= []) of
                                true -> nil;
                                false ->
                                    Ef = case (Nl =:= 8) of
                                        true -> Menv;
                                        false -> Env
                                    end,
                                    BadRm = (Dm bor SkipM),
                                    R0 = [
                                        al_at(Ef, al_nth(0, Vs)),
                                        al_at(Ef, al_nth(1, Vs)),
                                        al_at(Ef, al_nth(2, Vs)),
                                        al_at(Ef, al_nth(3, Vs))
                                    ],
                                    U0 = xa_be_x64_st_unify_wl(
                                        [al_cons(visit, R0)],
                                        al_put(al_put(#{}, al_car(Ldp), 0), Vs, 1),
                                        [[acc], [ld]],
                                        #{},
                                        nil,
                                        Nodes,
                                        BadRm,
                                        R0
                                    ),
                                    R1 = [
                                        al_at(Env, al_nth(0, Vs)),
                                        al_at(Env, al_nth(1, Vs)),
                                        al_at(Env, al_nth(2, Vs)),
                                        al_at(Env, al_nth(3, Vs))
                                    ],
                                    U1 = case ((U0 =:= nil orelse U0 =:= []) orelse (Nl =:= 4)) of
                                        true -> U0;
                                        false ->
                                            xa_be_x64_st_unify_wl(
                                                [al_cons(visit, R1)],
                                                al_put(al_put(#{}, al_cdr(Ldp), 0), R0, 1),
                                                [[acc], [ld]],
                                                #{},
                                                nil,
                                                Nodes,
                                                BadRm,
                                                R1
                                            )
                                    end,
                                    Mode = case ((not (U1 =:= nil orelse U1 =:= [])) andalso (U0 =:= U1)) of
                                        true -> xa_be_x64_st_pick_mode(U0);
                                        false -> nil
                                    end,
                                    case (Mode =:= nil orelse Mode =:= []) of
                                        true -> nil;
                                        false ->
                                            [
                                                Kind,
                                                Cnt,
                                                Lim,
                                                IdxR,
                                                CopyR,
                                                WantSt,
                                                Tgd,
                                                case (Nl =:= 8) of
                                                    true -> 2;
                                                    false -> 1
                                                end,
                                                Base,
                                                al_car(al_car(Lds)),
                                                Vs,
                                                Mode,
                                                xa_be_x64_avx_inv_reg_mask(al_nth(1, U0), 0)
                                            ]
                                    end
                            end
                    end
            end
    end.

%% 6-argument Mode 5 analyzer entrypoint (straight-line dead-slot check only).
% -spec xa_be_x64_st_analyze(any(), any(), any(), any(), any(), integer()) -> any().
xa_be_x64_st_analyze(OrigRev, AfterJcc, Acc, EntryLive, ExitLive, RefCnt) ->
    xa_be_x64_st_analyze_x(OrigRev, AfterJcc, Acc, EntryLive, ExitLive, RefCnt, nil, nil, 0).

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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

