% [Alien pure view (erlang) | 157 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_a64_sw_rewrite_pfx/11, xa_be_a64_sw_dead_lbls/6, xa_be_a64_sw_drop_dead_exits/4, xa_be_a64_sw_scan_pure_loop/6, xa_be_a64_sw_find_lbl_tail/2, xa_be_a64_sw_classify_loop_tgts/9, xa_be_a64_sw_alloc_lbl_map/4, xa_be_a64_sw_clone_loop_insns/3, xa_be_a64_sw_emit_loop_exits/6, xa_be_a64_sw_emit_loop_frs/4, xa_be_a64_sw_try_pure_loop/7, xa_be_a64_tco_fn_ok_p/3, xa_be_a64_tco_match_epi/5, xa_be_a64_tco_collect_epis/2, xa_be_a64_tco_rewrite/4, xa_be_a64_tco_rt_ok_p/1, xa_be_a64_peep_sibling_tco/4, xa_be_a64_ccsw_cold_callee_p/1, xa_be_a64_ccsw_reads_flags_p/1, xa_be_a64_ccsw_setup_ok_p/4, xa_be_a64_ccsw_parse_cold_blk/8, xa_be_a64_ccsw_match_hot_epi/2, xa_be_a64_ccsw_partition/5, xa_be_a64_ccsw_rt_arg_mask/1, xa_be_a64_ccsw_items_mask/3, xa_be_a64_ccsw_insns_mask/3, xa_be_a64_ccsw_entry_copies/2, xa_be_a64_ccsw_cs_list/3, xa_be_a64_ccsw_assign/5, xa_be_a64_ccsw_solve_cold_lives/6, xa_be_a64_ccsw_find_bl_live/3, xa_be_a64_ccsw_extract_bl_lives/7, xa_be_a64_ccsw_cold_lbl_set/2, xa_be_a64_ccsw_slot_pairs/5, xa_be_a64_ccsw_emit_saves/2, xa_be_a64_ccsw_emit_loads/2, xa_be_a64_ccsw_emit_nils/3, xa_be_a64_ccsw_subst_list/3, xa_be_a64_ccsw_emit_bridge_a/7, xa_be_a64_ccsw_bl/2, xa_be_a64_ccsw_emit_items/9, xa_be_a64_cold_call_sw_ex/7, xa_be_a64_cold_call_sw/6, xa_be_a64_shrink_wrap/5, xa_be_a64_jtbl_reg_bref/5, xa_be_a64_jtbl_reg_arms/5, xa_be_a64_collect_jtbl_blks/7, xa_be_a64_find_shared_epi/7, xa_be_a64_emit_fn_body_ex/17, xa_be_a64_emit_fn_body/14, xa_be_a64_sv_scan_blks/5, xa_be_a64_sv_init_loop/4, xa_be_a64_sv_deps_ok_p/2, xa_be_a64_sv_prune_pass/4, xa_be_a64_sv_fixpoint/2, xa_be_a64_compute_sv_lbls/2, xa_be_a64_peep_sink_cold_mov/1, xa_be_a64_peep_final_reloads/3, xa_be_a64_pp_dead_after_p/9, xa_be_a64_ra_remat_nhr_ipra/8, xa_be_a64_ra_remat_nhr/6, xa_be_a64_ra_remat_ipra/6, xa_be_a64_ra_remat/5, xa_be_a64_remat_st_loop/3, xa_be_a64_remat_selftest/0, xa_be_a64_compile_fn_with_tgt_sv_nhr_ipra/10, xa_be_a64_compile_fn_ev/7, xa_be_a64_compile_fn_with_tgt_sv_nhr/9, xa_be_a64_compile_fn_with_tgt_ipra/9, xa_be_a64_compile_fn_with_tgt_sv/8, xa_be_a64_compile_fn_with_tgt/7, xa_be_a64_compile_fn_opts/6, xa_be_a64_compile_fn/5, xa_be_a64_build_data_map_loop/2, xa_be_a64_compile_mod_loop_with_tgt/8, xa_be_a64_compile_mod_loop_opts/7, xa_be_a64_compile_mod_loop/6, xa_be_a64_cmod_chunk_init/2, xa_be_a64_cmod_merge_final/10, xa_be_a64_par_take_drop/3, xa_be_a64_par_merge_intern/2, xa_be_a64_par_split_tasks_sv/14, xa_be_a64_par_split_tasks/13, xa_be_a64_par_compile_chunk/1, xa_be_a64_par_merge_res/14, xa_be_a64_ev_has_body_lbl_p/5, xa_be_a64_ev_sw_join_scan/4, xa_be_a64_ev_sw_join_p/3, xa_be_a64_ev_last_dup_loop/4, xa_be_a64_ev_hot_blks/4]).

%% Straight-line proof that caller-saved GPR `r` (`0..7`) is overwritten before read at the start of `xs` (never crosses branches/calls/labels).
% local
xa_be_a64_sw_reg_dead_body_p(Xs, R, Fuel) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case al_truthy(xa_be_a64_peep_kills_gpr_p(Ins, R)) of
                true -> true;
                false -> case al_truthy(case Op of
                    AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= bcond; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= cbz; AlCase_1 =:= cbnz; AlCase_1 =:= 'cbz-far'; AlCase_1 =:= 'cbnz-far'; AlCase_1 =:= tbz; AlCase_1 =:= tbnz; AlCase_1 =:= 'tbz-far'; AlCase_1 =:= 'tbnz-far'; AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= br; AlCase_1 =:= ret; AlCase_1 =:= svc; AlCase_1 =:= brk -> true;
                    _ -> nil
                end) of
                    true -> nil;
                    false -> case al_truthy(xa_be_a64_peep_not_reads_gpr_p(Ins, R)) of
                        true -> xa_be_a64_sw_reg_dead_body_p(al_cdr(Xs), R, al_wrap((Fuel - 1)));
                        false -> nil
                    end
                end
            end
    end.

%% Skip leading labels at a target tail and test whether caller-saved GPR `r` is overwritten before any read.
% local
xa_be_a64_sw_reg_dead_at_p(Xs, R) ->
    Body = xa_be_a64_peep_first_nonlbl_tail(Xs),
    case (Body =:= nil orelse Body =:= []) of
        true -> nil;
        false -> xa_be_a64_sw_reg_dead_body_p(Body, R, 8)
    end.

%% Return true if any restore `(mov-rr _ s)` in `rs` reads GPR `r`.
% local
xa_be_a64_sw_restores_read_p(Rs, R) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Rs)) =:= 'mov-rr') andalso (al_nth(2, al_car(Rs)) =:= R)) of
            true -> true;
            false -> xa_be_a64_sw_restores_read_p(al_cdr(Rs), R)
        end
    end.

%% Drop dead caller-saved (`x0..x7`) rename restores whose destination is proven overwritten before read at `target-xs`.
% local
xa_be_a64_sw_prune_restores(Rs, TargetXs, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (TargetXs =:= nil orelse TargetXs =:= []) of
            true -> xa_append_fast(lists:reverse(Acc), Rs);
            false -> Ins = al_car(Rs),
            R1 = al_cdr(Rs),
            case ((al_car(Ins) =:= 'mov-rr') andalso
                (al_nth(1, Ins) >= 0) andalso
                (al_nth(1, Ins) =< 7) andalso
                (not al_truthy(xa_be_a64_sw_restores_read_p(R1, al_nth(1, Ins)))) andalso
                al_truthy(xa_be_a64_sw_reg_dead_at_p(TargetXs, al_nth(1, Ins)))) of
                true -> xa_be_a64_sw_prune_restores(R1, TargetXs, Acc);
                false -> xa_be_a64_sw_prune_restores(R1, TargetXs, al_cons(Ins, Acc))
            end
        end
    end.

%% Emit rewritten hoisted prefix, shared `.Lsw_*` / `.Lswp_*` direct, split, 2-way, inverted-split, and framed stubs.
%% If a `'framed` branch targets `rem-lbl` (with identical `restores`), it jumps directly to shared `fall-lbl` on `pro`.
xa_be_a64_sw_rewrite_pfx(Xs, Pro, RemLbl, FallLbl, FallRestores, FullRest, StubLblM, HrefM, Cmod, PfxAcc, StubsAcc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [lists:reverse(PfxAcc), lists:reverse(StubsAcc), HrefM, Cmod];
        false ->
            It = al_car(Xs),
            case (al_car(It) =:= 'sw-br') of
                true ->
                    BrIns = al_nth(1, It),
                    Tgt = al_nth(2, It),
                    Stub = al_nth(3, It),
                    Stag = case (is_list(Stub) andalso Stub =/= []) of
                        true -> al_car(Stub);
                        false -> nil
                    end,
                    Hc = maps:get(Tgt, HrefM, nil),
                    Href1 = case (Stag =:= framed) of
                        true -> HrefM;
                        false ->
                            al_put(HrefM, Tgt, case (Hc =:= nil orelse Hc =:= []) of
    true -> 1;
    false -> al_wrap((Hc + 1))
end)
                    end,
                    case (Stag =:= framed) of
                        true -> case ((not (RemLbl =:= nil orelse RemLbl =:= [])) andalso
                            (not (FallLbl =:= nil orelse FallLbl =:= [])) andalso
                            (al_nth(1, Stub) =:= RemLbl) andalso
                            (al_nth(2, Stub) =:= FallRestores)) of
                            true ->
                                xa_be_a64_sw_rewrite_pfx(
                                    al_cdr(Xs),
                                    Pro,
                                    RemLbl,
                                    FallLbl,
                                    FallRestores,
                                    FullRest,
                                    StubLblM,
                                    Href1,
                                    Cmod,
                                    al_cons(xa_be_a64_sw_retarget_br(BrIns, FallLbl), PfxAcc),
                                    StubsAcc
                                );
                            false ->
                                Lp = xa_cmod_label(".Lswp_", Cmod),
                                Plbl = al_car(Lp),
                                Cmod1 = al_cdr(Lp),
                                Rm1 = xa_be_a64_sw_prune_restores(
                                    al_nth(2, Stub),
                                    xa_be_a64_sw_find_lbl_tail(FullRest, al_nth(1, Stub)),
                                    nil
                                ),
                                St1 = al_cons([b, al_nth(1, Stub)], xa_rev_prepend(Rm1, xa_rev_prepend(Pro, al_cons([lbl, Plbl], StubsAcc)))),
                                xa_be_a64_sw_rewrite_pfx(
                                    al_cdr(Xs),
                                    Pro,
                                    RemLbl,
                                    FallLbl,
                                    FallRestores,
                                    FullRest,
                                    StubLblM,
                                    Href1,
                                    Cmod1,
                                    al_cons(xa_be_a64_sw_retarget_br(BrIns, Plbl), PfxAcc),
                                    St1
                                )
                        end;
                        false -> case (Stag =:= split) of
                            true -> Lp_1 = xa_cmod_label(".Lsw_", Cmod),
                            Slbl = al_car(Lp_1),
                            Cmod1_1 = al_cdr(Lp_1),
                            Lp2 = xa_cmod_label(".Lswp_", Cmod1_1),
                            Plbl_1 = al_car(Lp2),
                            Cmod2 = al_cdr(Lp2),
                            Rm1_1 = xa_be_a64_sw_prune_restores(
                                al_nth(5, Stub),
                                xa_be_a64_sw_find_lbl_tail(FullRest, al_nth(3, Stub)),
                                nil
                            ),
                            St1_1 = xa_rev_prepend(
                                al_nth(4, Stub),
                                al_cons(xa_be_a64_sw_retarget_br(al_nth(2, Stub), Plbl_1), xa_rev_prepend(al_nth(1, Stub), al_cons([lbl, Slbl], StubsAcc)))
                            ),
                            St2 = al_cons([b, al_nth(3, Stub)], xa_rev_prepend(Rm1_1, xa_rev_prepend(Pro, al_cons([lbl, Plbl_1], St1_1)))),
                            xa_be_a64_sw_rewrite_pfx(
                                al_cdr(Xs),
                                Pro,
                                RemLbl,
                                FallLbl,
                                FallRestores,
                                FullRest,
                                StubLblM,
                                Href1,
                                Cmod2,
                                al_cons(xa_be_a64_sw_retarget_br(BrIns, Slbl), PfxAcc),
                                St2
                            );
                            false -> case (Stag =:= exit2) of
                                true -> Lp_2 = xa_cmod_label(".Lsw_", Cmod),
                                Slbl_1 = al_car(Lp_2),
                                Cmod1_2 = al_cdr(Lp_2),
                                Em = xa_be_a64_sw_emit_steps(al_nth(1, Stub), Pro, Cmod1_2, #{}, [[lbl, Slbl_1]], StubsAcc),
                                St1_2 = xa_rev_prepend(al_nth(2, Stub), al_nth(0, Em)),
                                Sa1 = xa_append_fast(St1_2, al_nth(1, Em)),
                                xa_be_a64_sw_rewrite_pfx(
                                    al_cdr(Xs),
                                    Pro,
                                    RemLbl,
                                    FallLbl,
                                    FallRestores,
                                    FullRest,
                                    StubLblM,
                                    Href1,
                                    al_nth(2, Em),
                                    al_cons(xa_be_a64_sw_retarget_br(BrIns, Slbl_1), PfxAcc),
                                    Sa1
                                );
                                false -> case (Stag =:= 'inv-split') of
                                    true -> Lp_3 = xa_cmod_label(".Lsw_", Cmod),
                                    Slbl_2 = al_car(Lp_3),
                                    Cmod1_3 = al_cdr(Lp_3),
                                    Lp2_1 = xa_cmod_label(".Lswp_", Cmod1_3),
                                    Plbl_2 = al_car(Lp2_1),
                                    Cmod2_1 = al_cdr(Lp2_1),
                                    Rm1_2 = xa_be_a64_sw_prune_restores(
                                        al_nth(3, Stub),
                                        xa_be_a64_sw_find_lbl_tail(FullRest, al_nth(1, Stub)),
                                        nil
                                    ),
                                    Em_1 = xa_be_a64_sw_emit_steps(al_nth(2, Stub), Pro, Cmod2_1, #{}, [[lbl, Slbl_2]], StubsAcc),
                                    St1_3 = al_cons([b, Plbl_2], al_nth(0, Em_1)),
                                    Sa1_1 = xa_append_fast(St1_3, al_nth(1, Em_1)),
                                    Sa2 = al_cons([b, al_nth(1, Stub)], xa_rev_prepend(Rm1_2, xa_rev_prepend(Pro, al_cons([lbl, Plbl_2], Sa1_1)))),
                                    xa_be_a64_sw_rewrite_pfx(
                                        al_cdr(Xs),
                                        Pro,
                                        RemLbl,
                                        FallLbl,
                                        FallRestores,
                                        FullRest,
                                        StubLblM,
                                        Href1,
                                        al_nth(2, Em_1),
                                        al_cons(xa_be_a64_sw_retarget_br(BrIns, Slbl_2), PfxAcc),
                                        Sa2
                                    );
                                    false -> Key = al_cons(Tgt, Stub),
                                    case maps:is_key(Key, StubLblM) of
                                        true ->
                                            xa_be_a64_sw_rewrite_pfx(
                                                al_cdr(Xs),
                                                Pro,
                                                RemLbl,
                                                FallLbl,
                                                FallRestores,
                                                FullRest,
                                                StubLblM,
                                                Href1,
                                                Cmod,
                                                al_cons(xa_be_a64_sw_retarget_br(BrIns, maps:get(Key, StubLblM, nil)), PfxAcc),
                                                StubsAcc
                                            );
                                        false ->
                                            Lp_4 = xa_cmod_label(".Lsw_", Cmod),
                                            Slbl_3 = al_car(Lp_4),
                                            Cmod1_4 = al_cdr(Lp_4),
                                            St1_4 = xa_rev_prepend(Stub, al_cons([lbl, Slbl_3], StubsAcc)),
                                            xa_be_a64_sw_rewrite_pfx(
                                                al_cdr(Xs),
                                                Pro,
                                                RemLbl,
                                                FallLbl,
                                                FallRestores,
                                                FullRest,
                                                al_put(StubLblM, Key, Slbl_3),
                                                Href1,
                                                Cmod1_4,
                                                al_cons(xa_be_a64_sw_retarget_br(BrIns, Slbl_3), PfxAcc),
                                                St1_4
                                            )
                                    end
                                end
                            end
                        end
                    end;
                false ->
                    xa_be_a64_sw_rewrite_pfx(
                        al_cdr(Xs),
                        Pro,
                        RemLbl,
                        FallLbl,
                        FallRestores,
                        FullRest,
                        StubLblM,
                        HrefM,
                        Cmod,
                        al_cons(It, PfxAcc),
                        StubsAcc
                    )
            end
    end.

%% Build the set of original exit labels rendered completely dead after hoisting (all refs hoisted, no fall-in, no inner lbl).
xa_be_a64_sw_dead_lbls(Ks, HrefM, RefM, FallM, CleanM, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            L = al_car(Ks),
            Hc = maps:get(L, HrefM, nil),
            Rc = maps:get(L, RefM, nil),
            Eb = maps:get(L, CleanM, nil),
            xa_be_a64_sw_dead_lbls(
                al_cdr(Ks),
                HrefM,
                RefM,
                FallM,
                CleanM,
                case (al_truthy(xa_be_a64_peep_local_lbl_p(L)) andalso
                    (not maps:is_key(L, FallM)) andalso
                    (not (Eb =:= nil orelse Eb =:= [])) andalso
                    ((al_nth(0, Eb) =:= ret) orelse (al_nth(0, Eb) =:= tail) orelse (al_nth(0, Eb) =:= trap)) andalso
                    (not al_truthy(al_nth(4, Eb))) andalso
                    (not (Hc =:= nil orelse Hc =:= [])) andalso
                    (not (Rc =:= nil orelse Rc =:= [])) andalso
                    (Hc =:= Rc)) of
                    true -> al_put(Acc, L, true);
                    false -> Acc
                end
            )
    end.

%% Strip completely dead single-block exit bodies for labels in `dead-m` from `rem`, stopping before any other `(lbl ...)`.
xa_be_a64_sw_drop_dead_exits(Xs, DeadM, Skipping, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (al_truthy(Skipping) andalso (Op =:= lbl)) of
                true -> case maps:is_key(al_nth(1, Ins), DeadM) of
                    true -> xa_be_a64_sw_drop_dead_exits(al_cdr(Xs), DeadM, true, Acc);
                    false -> xa_be_a64_sw_drop_dead_exits(al_cdr(Xs), DeadM, nil, al_cons(Ins, Acc))
                end;
                false -> case al_truthy(Skipping) of
                    true -> IsEnd = ((Op =:= ret) orelse (Op =:= b) orelse (Op =:= 'b-far') orelse (Op =:= brk) orelse (Op =:= br)),
                    xa_be_a64_sw_drop_dead_exits(al_cdr(Xs), DeadM, (not al_truthy(IsEnd)), Acc);
                    false -> case ((Op =:= lbl) andalso maps:is_key(al_nth(1, Ins), DeadM)) of
                        true -> xa_be_a64_sw_drop_dead_exits(al_cdr(Xs), DeadM, true, Acc);
                        false -> xa_be_a64_sw_drop_dead_exits(al_cdr(Xs), DeadM, nil, al_cons(Ins, Acc))
                    end
                end
            end
    end.

%% Scan a pure entry loop starting at `(lbl hdr)` up to `(b hdr)` (<= 32 pure ops, zero `x16`/`x17`/`x19..x28`),
%% returning `(list loop-insns int-lbl-m br-tgts)` or nil.
xa_be_a64_sw_scan_pure_loop(Xs, Hdr, K, IntM, Tgts, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (K > 32)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= b) andalso (al_nth(1, Ins) =:= Hdr)) of
                true -> [lists:reverse(al_cons(Ins, Acc)), IntM, Tgts];
                false -> case ((Op =:= lbl) andalso al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(1, Ins)))) of
                    true -> xa_be_a64_sw_scan_pure_loop(
                        al_cdr(Xs),
                        Hdr,
                        al_wrap((K + 1)),
                        al_put(IntM, al_nth(1, Ins), true),
                        Tgts,
                        al_cons(Ins, Acc)
                    );
                    false -> case (not al_null(xa_be_a64_sw_br_info(Ins))) of
                        true -> Bi = xa_be_a64_sw_br_info(Ins),
                        Rr = al_nth(1, Bi),
                        Tgt = al_nth(2, Bi),
                        case ((not al_truthy(xa_be_a64_peep_local_lbl_p(Tgt))) orelse
                            ((Rr >= 0) andalso (not ((al_wrap((1 bsl (Rr band 63))) band 536805376) =:= 0)))) of
                            true -> nil;
                            false ->
                                xa_be_a64_sw_scan_pure_loop(
                                    al_cdr(Xs),
                                    Hdr,
                                    al_wrap((K + 1)),
                                    IntM,
                                    al_cons(Tgt, Tgts),
                                    al_cons(Ins, Acc)
                                )
                        end;
                        false -> Pi = xa_be_a64_sw_pure_info(Ins),
                        case ((not (Pi =:= nil orelse Pi =:= [])) andalso
                            ((al_car(Pi) band 536805376) =:= 0) andalso
                            ((al_cdr(Pi) band 536805376) =:= 0)) of
                            true -> xa_be_a64_sw_scan_pure_loop(al_cdr(Xs), Hdr, al_wrap((K + 1)), IntM, Tgts, al_cons(Ins, Acc));
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Find the instruction list immediately following `(lbl tgt)` in `xs`, or nil.
xa_be_a64_sw_find_lbl_tail(Xs, Tgt) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Xs)) =:= lbl) andalso (al_nth(1, al_car(Xs)) =:= Tgt)) of
            true -> al_cdr(Xs);
            false -> xa_be_a64_sw_find_lbl_tail(al_cdr(Xs), Tgt)
        end
    end.

%% Classify every branch target of a pure entry loop into internal, frameless exit (direct, `'exit2`, or `'inv-split`),
%% or framed target (`<= 2`); returns `(list ok-p exit-stubs-m framed-lbls)` or nil.
xa_be_a64_sw_classify_loop_tgts(Tgts, IntM, Ex2M, FullRest, X16Ok, X17Ok, ExitM, FrM, FrCnt) ->
    case (Tgts =:= nil orelse Tgts =:= []) of
        true ->
            case ((al_len(ExitM) >= 1) andalso (FrCnt =< 2)) of
                true -> [true, ExitM, FrM];
                false -> nil
            end;
        false ->
            Tgt = al_car(Tgts),
            case (maps:is_key(Tgt, IntM) orelse maps:is_key(Tgt, ExitM) orelse maps:is_key(Tgt, FrM)) of
                true -> xa_be_a64_sw_classify_loop_tgts(al_cdr(Tgts), IntM, Ex2M, FullRest, X16Ok, X17Ok, ExitM, FrM, FrCnt);
                false -> case maps:is_key(Tgt, Ex2M) of
                    true -> St = xa_be_a64_sw_build_stub_r6(maps:get(Tgt, Ex2M, nil), #{}, nil, 536608768, nil, nil),
                    case (St =:= nil orelse St =:= []) of
                        true -> nil;
                        false ->
                            xa_be_a64_sw_classify_loop_tgts(
                                al_cdr(Tgts),
                                IntM,
                                Ex2M,
                                FullRest,
                                X16Ok,
                                X17Ok,
                                al_put(ExitM, Tgt, St),
                                FrM,
                                FrCnt
                            )
                    end;
                    false -> Ltail = case ((al_truthy(X16Ok) orelse al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(FullRest, Tgt, 16))) andalso
                        (al_truthy(X17Ok) orelse al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(FullRest, Tgt, 17)))) of
                        true -> xa_be_a64_sw_find_lbl_tail(FullRest, Tgt);
                        false -> nil
                    end,
                    Inv = case (Ltail =:= nil orelse Ltail =:= []) of
                        true -> nil;
                        false -> xa_be_a64_sw_parse_inv_split(Tgt, Ltail, 0, nil, nil, 0, Ex2M)
                    end,
                    InvSt = case (Inv =:= nil orelse Inv =:= []) of
                        true -> nil;
                        false -> xa_be_a64_sw_build_stub_r6(Inv, #{}, nil, 536608768, nil, nil)
                    end,
                    case (not (InvSt =:= nil orelse InvSt =:= [])) of
                        true -> xa_be_a64_sw_classify_loop_tgts(
                            al_cdr(Tgts),
                            IntM,
                            Ex2M,
                            FullRest,
                            X16Ok,
                            X17Ok,
                            al_put(ExitM, Tgt, InvSt),
                            FrM,
                            FrCnt
                        );
                        false -> case ((FrCnt < 2) andalso (not (Ltail =:= nil orelse Ltail =:= []))) of
                            true -> xa_be_a64_sw_classify_loop_tgts(
                                al_cdr(Tgts),
                                IntM,
                                Ex2M,
                                FullRest,
                                X16Ok,
                                X17Ok,
                                ExitM,
                                al_put(FrM, Tgt, true),
                                al_wrap((FrCnt + 1))
                            );
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Allocate fresh `.Lswl_*`/`.Lsw_*`/`.Lswp_*` labels for a cloned pure entry loop.
xa_be_a64_sw_alloc_lbl_map(Ks, Pfx, Cmod, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(M, Cmod);
        false ->
            Lp = xa_cmod_label(Pfx, Cmod),
            Nl = al_car(Lp),
            xa_be_a64_sw_alloc_lbl_map(al_cdr(Ks), Pfx, al_cdr(Lp), al_put(M, al_car(Ks), Nl))
    end.

%% Rewrite labels and branch targets inside a cloned pure entry loop using `lmap`.
xa_be_a64_sw_clone_loop_insns(Xs, Lmap, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= lbl) of
                true -> xa_be_a64_sw_clone_loop_insns(
                    al_cdr(Xs),
                    Lmap,
                    al_cons([lbl, maps:get(al_nth(1, Ins), Lmap, nil)], Acc)
                );
                false -> case (Op =:= b) of
                    true -> xa_be_a64_sw_clone_loop_insns(
                        al_cdr(Xs),
                        Lmap,
                        al_cons([b, maps:get(al_nth(1, Ins), Lmap, nil)], Acc)
                    );
                    false -> case (not al_null(xa_be_a64_sw_br_info(Ins))) of
                        true -> Tgt = al_nth(2, xa_be_a64_sw_br_info(Ins)),
                        xa_be_a64_sw_clone_loop_insns(
                            al_cdr(Xs),
                            Lmap,
                            al_cons(xa_be_a64_sw_retarget_br(Ins, maps:get(Tgt, Lmap, nil)), Acc)
                        );
                        false -> xa_be_a64_sw_clone_loop_insns(al_cdr(Xs), Lmap, al_cons(Ins, Acc))
                    end
                end
            end
    end.

%% Emit frameless exit stubs (flat, `'exit2`, or `'inv-split`) for a cloned pure entry loop; returns `(cons insns cmod)`.
xa_be_a64_sw_emit_loop_exits(Ks, ExitM, Lmap, Pro, Cmod, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(lists:reverse(Acc), Cmod);
        false ->
            K = al_car(Ks),
            Slbl = maps:get(K, Lmap, nil),
            Stub = maps:get(K, ExitM, nil),
            Stag = case (is_list(Stub) andalso Stub =/= []) of
                true -> al_car(Stub);
                false -> nil
            end,
            case (Stag =:= exit2) of
                true -> Em = xa_be_a64_sw_emit_steps(al_nth(1, Stub), Pro, Cmod, #{}, [[lbl, Slbl]], Acc),
                St1 = xa_rev_prepend(al_nth(2, Stub), al_nth(0, Em)),
                Sa1 = xa_append_fast(St1, al_nth(1, Em)),
                xa_be_a64_sw_emit_loop_exits(al_cdr(Ks), ExitM, Lmap, Pro, al_nth(2, Em), Sa1);
                false -> case (Stag =:= 'inv-split') of
                    true -> Steps = al_nth(2, Stub),
                    S0 = al_car(Steps),
                    Inv0 = case ((is_list(S0) andalso S0 =/= []) andalso
                        al_pairp(al_cdr(Steps)) andalso
                        al_pairp(al_nth(2, S0)) andalso
                        (not (al_car(al_nth(2, S0)) =:= exit2)) andalso
                        (xa_list_len(al_nth(2, S0)) =< 4)) of
                        true -> xa_be_a64_peep_invert_br(al_nth(1, S0), 0);
                        false -> nil
                    end,
                    case (not (Inv0 =:= nil orelse Inv0 =:= [])) of
                        true ->
                            Lp1 = xa_cmod_label(".Lsw_", Cmod),
                            Rlbl = al_car(Lp1),
                            Lp2 = xa_cmod_label(".Lswp_", al_cdr(Lp1)),
                            Plbl = al_car(Lp2),
                            Em_1 = xa_be_a64_sw_emit_steps(al_cdr(Steps), Pro, al_cdr(Lp2), #{}, [[lbl, Rlbl]], Acc),
                            Fast = xa_rev_prepend(
                                al_nth(2, S0),
                                al_cons(xa_be_a64_sw_retarget_br(Inv0, Rlbl), xa_rev_prepend(al_nth(0, S0), [[lbl, Slbl]]))
                            ),
                            RestB = al_cons([b, Plbl], al_nth(0, Em_1)),
                            Sa1_1 = xa_append_fast(RestB, xa_append_fast(Fast, al_nth(1, Em_1))),
                            Sa2 = al_cons([b, al_nth(1, Stub)], xa_rev_prepend(Pro, al_cons([lbl, Plbl], Sa1_1))),
                            xa_be_a64_sw_emit_loop_exits(al_cdr(Ks), ExitM, Lmap, Pro, al_nth(2, Em_1), Sa2);
                        false ->
                            Lp2_1 = xa_cmod_label(".Lswp_", Cmod),
                            Plbl_1 = al_car(Lp2_1),
                            Em_2 = xa_be_a64_sw_emit_steps(Steps, Pro, al_cdr(Lp2_1), #{}, [[lbl, Slbl]], Acc),
                            St1_1 = al_cons([b, Plbl_1], al_nth(0, Em_2)),
                            Sa1_2 = xa_append_fast(St1_1, al_nth(1, Em_2)),
                            Sa2_1 = al_cons([b, al_nth(1, Stub)], xa_rev_prepend(Pro, al_cons([lbl, Plbl_1], Sa1_2))),
                            xa_be_a64_sw_emit_loop_exits(al_cdr(Ks), ExitM, Lmap, Pro, al_nth(2, Em_2), Sa2_1)
                    end;
                    false -> xa_be_a64_sw_emit_loop_exits(
                        al_cdr(Ks),
                        ExitM,
                        Lmap,
                        Pro,
                        Cmod,
                        xa_rev_prepend(Stub, al_cons([lbl, Slbl], Acc))
                    )
                end
            end
    end.

%% Emit framed transition stubs `<pro>; (b L_fr)` for a cloned pure entry loop.
xa_be_a64_sw_emit_loop_frs(Ks, Pro, Lmap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K = al_car(Ks),
            xa_be_a64_sw_emit_loop_frs(
                al_cdr(Ks),
                Pro,
                Lmap,
                al_cons([b, K], xa_rev_prepend(Pro, al_cons([lbl, maps:get(K, Lmap, nil)], Acc)))
            )
    end.

%% Pure entry-loop frameless shrink-wrap (for flat-list loops like `bm-count-list`): clones a pure caller-saved-only
%% entry loop before `pro`, exiting framelessly on base cases and materializing `pro` lazily on the first framed branch.
xa_be_a64_sw_try_pure_loop(PrePro, Pro, Rest, Ex2M, X16Ok, X17Ok, Cmod) ->
    case ((Rest =:= nil orelse Rest =:= []) orelse
        (not (al_car(al_car(Rest)) =:= lbl)) orelse
        (not al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(1, al_car(Rest))))) orelse
        (xa_list_len(Pro) > 16)) of
        true -> nil;
        false ->
            Hdr = al_nth(1, al_car(Rest)),
            Sc = xa_be_a64_sw_scan_pure_loop(al_cdr(Rest), Hdr, 0, al_put(#{}, Hdr, true), nil, [al_car(Rest)]),
            case (Sc =:= nil orelse Sc =:= []) of
                true -> nil;
                false ->
                    Cl = xa_be_a64_sw_classify_loop_tgts(al_nth(2, Sc), al_nth(1, Sc), Ex2M, Rest, X16Ok, X17Ok, #{}, #{}, 0),
                    case (Cl =:= nil orelse Cl =:= []) of
                        true -> nil;
                        false ->
                            ExitM = al_nth(1, Cl),
                            FrM = al_nth(2, Cl),
                            R1 = xa_be_a64_sw_alloc_lbl_map(maps:keys(al_nth(1, Sc)), ".Lswl_", Cmod, #{}),
                            R2 = xa_be_a64_sw_alloc_lbl_map(maps:keys(ExitM), ".Lsw_", al_cdr(R1), al_car(R1)),
                            R3 = xa_be_a64_sw_alloc_lbl_map(maps:keys(FrM), ".Lswp_", al_cdr(R2), al_car(R2)),
                            Lmap = al_car(R3),
                            Cloop = xa_be_a64_sw_clone_loop_insns(al_nth(0, Sc), Lmap, nil),
                            ExPr = xa_be_a64_sw_emit_loop_exits(maps:keys(ExitM), ExitM, Lmap, Pro, al_cdr(R3), nil),
                            FrInsns = xa_be_a64_sw_emit_loop_frs(maps:keys(FrM), Pro, Lmap, nil),
                            Ir1 = xa_append_fast(
                                PrePro,
                                xa_append_fast(Cloop, xa_append_fast(al_car(ExPr), xa_append_fast(Rest, FrInsns)))
                            ),
                            al_cons(Ir1, al_cdr(ExPr))
                    end
            end
    end.

%% Verify a framed function has no escaping `x29` addresses, no `[sp, ...]` outgoing arg stores, and at least one SV `bl`
%% candidate for sibling tail-call optimization.
xa_be_a64_tco_fn_ok_p(Xs, SvM, HasCand) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> HasCand;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case Op of
                bl -> Tgt = al_nth(1, Ins),
                case (is_list(Tgt) andalso al_truthy(xa_be_a64_str_pfx_p(Tgt, "rt_acr_"))) of
                    true -> nil;
                    false ->
                        Cand = case is_list(Tgt) of
                            true ->
                                case (not al_truthy(xa_be_a64_peep_noreturn_trap_p(Tgt))) of
                                    true ->
                                        case xa_be_a64_tco_rt_ok_p(Tgt) of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                ((not (SvM =:= nil orelse SvM =:= [])) andalso
                                                    (not (SvM =:= true)) andalso
                                                    maps:is_key(Tgt, SvM))
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        xa_be_a64_tco_fn_ok_p(
                            al_cdr(Xs),
                            SvM,
                            case HasCand of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Cand end
                        )
                end;
                AlCase_1 when AlCase_1 =:= 'add-i'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'add-i12'; AlCase_1 =:= 'sub-i12'; AlCase_1 =:= 'adds-i'; AlCase_1 =:= 'subs-i'; AlCase_1 =:= 'adds-i12'; AlCase_1 =:= 'subs-i12' -> case (al_nth(2, Ins) =:= 29) of
                    true -> nil;
                    false -> xa_be_a64_tco_fn_ok_p(al_cdr(Xs), SvM, HasCand)
                end;
                AlCase_2 when AlCase_2 =:= 'add-r'; AlCase_2 =:= 'sub-r'; AlCase_2 =:= 'adds-r'; AlCase_2 =:= 'subs-r'; AlCase_2 =:= 'add-ext'; AlCase_2 =:= 'sub-ext'; AlCase_2 =:= 'add-r-lsl'; AlCase_2 =:= 'add-r-lsr'; AlCase_2 =:= 'add-r-asr'; AlCase_2 =:= 'sub-r-lsl'; AlCase_2 =:= 'sub-r-lsr'; AlCase_2 =:= 'sub-r-asr'; AlCase_2 =:= 'ldr-rx'; AlCase_2 =:= 'ldr-rw'; AlCase_2 =:= 'ldrsw-rx'; AlCase_2 =:= 'ldr-rh'; AlCase_2 =:= 'ldrsh-rx'; AlCase_2 =:= 'ldr-rb'; AlCase_2 =:= 'ldrsb-rx'; AlCase_2 =:= 'ldr-rd'; AlCase_2 =:= 'ldr-rs'; AlCase_2 =:= 'ldr-rq'; AlCase_2 =:= 'str-rx'; AlCase_2 =:= 'str-rw'; AlCase_2 =:= 'str-rh'; AlCase_2 =:= 'str-rb'; AlCase_2 =:= 'str-rd'; AlCase_2 =:= 'str-rs'; AlCase_2 =:= 'str-rq' -> case ((al_nth(2, Ins) =:= 29) orelse
                    (al_nth(3, Ins) =:= 29) orelse
                    (al_nth(2, Ins) =:= 31) orelse
                    (al_nth(3, Ins) =:= 31)) of
                    true -> nil;
                    false -> xa_be_a64_tco_fn_ok_p(al_cdr(Xs), SvM, HasCand)
                end;
                'mov-rr' -> case ((al_nth(2, Ins) =:= 29) andalso (not (al_nth(1, Ins) =:= 31))) of
                    true -> nil;
                    false -> xa_be_a64_tco_fn_ok_p(al_cdr(Xs), SvM, HasCand)
                end;
                AlCase_3 when AlCase_3 =:= 'str-x'; AlCase_3 =:= 'stur-x'; AlCase_3 =:= 'str-w'; AlCase_3 =:= 'stur-w'; AlCase_3 =:= 'str-h'; AlCase_3 =:= 'stur-h'; AlCase_3 =:= 'str-b'; AlCase_3 =:= 'stur-b'; AlCase_3 =:= 'str-d'; AlCase_3 =:= 'stur-d'; AlCase_3 =:= 'str-s'; AlCase_3 =:= 'stur-s'; AlCase_3 =:= 'str-q'; AlCase_3 =:= 'stur-q' -> case (al_nth(2, Ins) =:= 31) of
                    true -> nil;
                    false -> xa_be_a64_tco_fn_ok_p(al_cdr(Xs), SvM, HasCand)
                end;
                AlCase_4 when AlCase_4 =:= 'stp-off'; AlCase_4 =:= 'stp-d-off'; AlCase_4 =:= 'stp-q-off' -> case (al_nth(3, Ins) =:= 31) of
                    true -> nil;
                    false -> xa_be_a64_tco_fn_ok_p(al_cdr(Xs), SvM, HasCand)
                end;
                _ -> xa_be_a64_tco_fn_ok_p(al_cdr(Xs), SvM, HasCand)
            end
    end.

%% Parse a canonical framed epilogue `[optional str xzr,[x28,#224]]; 0..8 cs restores; mov sp,x29; ldp x29,x30; ret`
%% (or 1-hop `b L_epi` via `epi-m`), returning `(cons forward-epi-without-ret-or-mvclr tail)` or nil.
xa_be_a64_tco_match_epi(Xs, Nrest, SeenClr, EpiM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((not al_truthy(SeenClr)) andalso (Nrest =:= 0) andalso (Ins =:= ['str-x', 31, 28, 224])) of
                true -> xa_be_a64_tco_match_epi(al_cdr(Xs), Nrest, true, EpiM, Acc);
                false -> case ((Nrest < 8) andalso
                    (Op =:= 'ldur-x') andalso
                    (al_nth(2, Ins) =:= 29) andalso
                    (al_nth(3, Ins) < 0) andalso
                    (al_nth(1, Ins) >= 19) andalso
                    (al_nth(1, Ins) =< 25)) of
                    true -> xa_be_a64_tco_match_epi(al_cdr(Xs), al_wrap((Nrest + 1)), SeenClr, EpiM, al_cons(Ins, Acc));
                    false -> case ((Nrest < 8) andalso
                        (Op =:= 'ldp-off') andalso
                        (al_nth(3, Ins) =:= 29) andalso
                        (al_nth(4, Ins) < 0) andalso
                        (al_nth(1, Ins) >= 19) andalso
                        (al_nth(1, Ins) =< 25) andalso
                        (al_nth(2, Ins) >= 19) andalso
                        (al_nth(2, Ins) =< 25)) of
                        true -> xa_be_a64_tco_match_epi(al_cdr(Xs), al_wrap((Nrest + 1)), SeenClr, EpiM, al_cons(Ins, Acc));
                        false -> case ((Nrest < 8) andalso
                            (Op =:= 'ldur-d') andalso
                            (al_nth(2, Ins) =:= 29) andalso
                            (al_nth(3, Ins) < 0) andalso
                            (al_nth(1, Ins) >= 8) andalso
                            (al_nth(1, Ins) =< 15)) of
                            true -> xa_be_a64_tco_match_epi(al_cdr(Xs), al_wrap((Nrest + 1)), SeenClr, EpiM, al_cons(Ins, Acc));
                            false -> case ((Nrest < 8) andalso
                                (Op =:= 'ldp-d-off') andalso
                                (al_nth(3, Ins) =:= 29) andalso
                                (al_nth(4, Ins) < 0) andalso
                                (al_nth(1, Ins) >= 8) andalso
                                (al_nth(1, Ins) =< 15) andalso
                                (al_nth(2, Ins) >= 8) andalso
                                (al_nth(2, Ins) =< 15)) of
                                true -> xa_be_a64_tco_match_epi(al_cdr(Xs), al_wrap((Nrest + 1)), SeenClr, EpiM, al_cons(Ins, Acc));
                                false -> case ((Ins =:= ['mov-rr', 31, 29]) andalso
                                    al_pairp(al_cdr(Xs)) andalso
                                    (al_nth(1, Xs) =:= ['ldp-post', 29, 30, 31, 2]) andalso
                                    al_pairp(al_cdr(al_cdr(Xs))) andalso
                                    (al_car(al_nth(2, Xs)) =:= ret)) of
                                    true -> al_cons(lists:reverse([['ldp-post', 29, 30, 31, 2] | al_cons(['mov-rr', 31, 29], Acc)]), al_cdr(al_cdr(al_cdr(Xs))));
                                    false -> case ((Nrest =:= 0) andalso
                                        (Op =:= b) andalso
                                        (not (EpiM =:= nil orelse EpiM =:= [])) andalso
                                        maps:is_key(al_nth(1, Ins), EpiM)) of
                                        true -> al_cons(maps:get(al_nth(1, Ins), EpiM, nil), al_cdr(Xs));
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Collect local shared-epilogue labels (`L -> forward-epi-insns`) for sibling TCO.
xa_be_a64_tco_collect_epis(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            case ((al_car(Ins) =:= lbl) andalso al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(1, Ins)))) of
                true ->
                    Ep = xa_be_a64_tco_match_epi(al_cdr(Xs), 0, nil, nil, nil),
                    xa_be_a64_tco_collect_epis(
                        al_cdr(Xs),
                        case (Ep =:= nil orelse Ep =:= []) of
                            true -> M;
                            false -> al_put(M, al_nth(1, Ins), al_car(Ep))
                        end
                    );
                false -> xa_be_a64_tco_collect_epis(al_cdr(Xs), M)
            end
    end.

%% Rewrite `bl sv-callee; [str xzr,[x28,#224]]; <epi>; ret` into `<epi>; b sv-callee`.
xa_be_a64_tco_rewrite(Xs, SvM, EpiM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            case ((al_car(Ins) =:= bl) andalso
                al_truthy(begin
                    Tgt = al_nth(1, Ins),
                    case is_list(Tgt) of
                        true ->
                            case (not al_truthy(xa_be_a64_peep_noreturn_trap_p(Tgt))) of
                                true ->
                                    case xa_be_a64_tco_rt_ok_p(Tgt) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            ((not (SvM =:= nil orelse SvM =:= [])) andalso
                                                (not (SvM =:= true)) andalso
                                                maps:is_key(Tgt, SvM))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
                end)) of
                true ->
                    Ep = xa_be_a64_tco_match_epi(al_cdr(Xs), 0, nil, EpiM, nil),
                    case (Ep =:= nil orelse Ep =:= []) of
                        true -> xa_be_a64_tco_rewrite(al_cdr(Xs), SvM, EpiM, al_cons(Ins, Acc));
                        false ->
                            xa_be_a64_tco_rewrite(
                                al_cdr(Ep),
                                SvM,
                                EpiM,
                                al_cons([b, al_nth(1, Ins)], xa_rev_prepend(al_car(Ep), Acc))
                            )
                    end;
                false -> xa_be_a64_tco_rewrite(al_cdr(Xs), SvM, EpiM, al_cons(Ins, Acc))
            end
    end.

%% Runtime helpers the sibling TCO may tail-jump to: single-value allocators (`xa-be-a64-peep-rt-sv-p`) whose only
%% failure, out of memory, is a fatal exit. Every other helper can raise a catchable error (`vec-ref` out of bounds,
%% `car` of a non-pair, a non-fixnum `+`), whose backtrace would lose the frame of the function that tail-jumped, the one
%% whose operation failed; x86-64 keeps that call a call, so both targets print the same frames.
xa_be_a64_tco_rt_ok_p(Lbl) ->
    (is_list(Lbl) andalso
        ((Lbl =:= "rt_alloc") orelse (Lbl =:= "rt_alloc_slow") orelse (Lbl =:= "rt_b_cons"))).

%% Sibling tail-call optimization for framed non-profiled functions without escaping `x29` or stack args:
%% turns `bl sv-callee; [str xzr,[x28,#224]]; <canonical epilogue>; ret` into `<canonical epilogue>; b sv-callee`.
xa_be_a64_peep_sibling_tco(Ir, Fr, HasFpGetP, SvM) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse
        al_truthy(xa_be_a64_fr_frameless_p(Fr)) orelse
        (not al_null(xa_be_a64_fr_prof_fid(Fr))) orelse
        (xa_be_a64_fr_alloca_base(Fr) < 0) orelse
        al_truthy(HasFpGetP)) of
        true -> Ir;
        false -> case (not al_truthy(xa_be_a64_tco_fn_ok_p(Ir, SvM, nil))) of
            true -> Ir;
            false -> EpiM = xa_be_a64_tco_collect_epis(Ir, #{}),
            xa_be_a64_tco_rewrite(Ir, SvM, EpiM, nil)
        end
    end.

%% Identify cold slow-path runtime helpers eligible for cold-call frameless hot-path shrink-wrapping.
xa_be_a64_ccsw_cold_callee_p(Lbl) ->
    (is_list(Lbl) andalso
        (al_len(Lbl) >= 6) andalso
        (al_at(Lbl, 0) =:= 114) andalso
        (al_at(Lbl, 1) =:= 116) andalso
        (al_at(Lbl, 2) =:= 95) andalso
        ((Lbl =:= "rt_b_char_code_at") orelse
            (Lbl =:= "rt_b_vec_ref") orelse
            (Lbl =:= "rt_b_string_ref") orelse
            (Lbl =:= "rt_alloc") orelse
            (Lbl =:= "rt_alloc_slow") orelse
            (Lbl =:= "rt_alloc_big") orelse
            (Lbl =:= "rt_add2") orelse
            (Lbl =:= "rt_sub2") orelse
            (Lbl =:= "rt_mul2") orelse
            (Lbl =:= "rt_div2") orelse
            (Lbl =:= "rt_add2_fold") orelse
            (Lbl =:= "rt_sub2_fold") orelse
            (Lbl =:= "rt_mul2_fold") orelse
            (Lbl =:= "rt_mod2") orelse
            (Lbl =:= "rt_neg") orelse
            (Lbl =:= "rt_cmp") orelse
            (Lbl =:= "rt_b_lt") orelse
            (Lbl =:= "rt_b_gt") orelse
            (Lbl =:= "rt_b_le") orelse
            (Lbl =:= "rt_b_ge") orelse
            (Lbl =:= "rt_b_num_eq") orelse
            (Lbl =:= "rt_b_at") orelse
            (Lbl =:= "rt_rem_slot") orelse
            (Lbl =:= "rt_b_bytes_skip_ws") orelse
            (Lbl =:= "rt_b_bytes_scan_atom") orelse
            (Lbl =:= "rt_b_bytes_find_byte") orelse
            (Lbl =:= "rt_b_error"))).

%% True if `ins` reads NZCV flags.
xa_be_a64_ccsw_reads_flags_p(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= bcond; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= cset; AlCase_1 =:= csel; AlCase_1 =:= csinc; AlCase_1 =:= csinv; AlCase_1 =:= csneg; AlCase_1 =:= 'ccmp-i'; AlCase_1 =:= 'fcsel-d' -> true;
        _ -> nil
    end.

%% Check whether straight-line `xs` reads `x16` or `x17` before defining it, or reads NZCV before defining it.
xa_be_a64_ccsw_setup_ok_p(Xs, D16, D17, Df) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((not al_truthy(Df)) andalso al_truthy(xa_be_a64_ccsw_reads_flags_p(Ins))) of
                true -> nil;
                false -> case ((not al_truthy(D16)) andalso (not al_truthy(xa_be_a64_peep_not_reads_gpr_p(Ins, 16)))) of
                    true -> nil;
                    false -> case ((not al_truthy(D17)) andalso (not al_truthy(xa_be_a64_peep_not_reads_gpr_p(Ins, 17)))) of
                        true -> nil;
                        false -> xa_be_a64_ccsw_setup_ok_p(
                            al_cdr(Xs),
                            case D16 of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_be_a64_peep_kills_gpr_p(Ins, 16)
                            end,
                            case D17 of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xa_be_a64_peep_kills_gpr_p(Ins, 17)
                            end,
                            case Df of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    xa_be_a64_peep_flag_sink_p(Op)
                            end
                        )
                    end
                end
            end
    end.

%% Split a cold block starting right after `(lbl L_cold)` into a cold-block spec:
%% - `(list 'trap lbl setup callee rest-after bl-ins)` for noreturn trap blocks, or
%% - `(list 'cold lbl setup callee post term-ins uses-fp-p rest-after bl-ins)` for single cold-call blocks, or nil
%% (`bl-ins` the original call instruction, re-emitted as the same object; `callee` is it while parsing).
xa_be_a64_ccsw_parse_cold_blk(Lbl, Xs, SeenBl, SetupRev, Callee, PostRev, UsesFp, K) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (K > 26)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case (Op =:= lbl) of
                true -> nil;
                false -> case ((not al_truthy(SeenBl)) andalso (Op =:= bl)) of
                    true -> Tgt = al_nth(1, Ins),
                    case ((not al_truthy(UsesFp)) andalso
                        al_truthy(xa_be_a64_peep_noreturn_trap_p(Tgt)) andalso
                        (is_list(R1) andalso R1 =/= []) andalso
                        (al_car(al_car(R1)) =:= brk)) of
                        true -> case al_truthy(xa_be_a64_ccsw_setup_ok_p(lists:reverse(SetupRev), nil, nil, nil)) of
                            true -> [trap, Lbl, lists:reverse(SetupRev), Tgt, al_cdr(R1), Ins];
                            false -> nil
                        end;
                        false -> case al_truthy(xa_be_a64_ccsw_cold_callee_p(Tgt)) of
                            true -> Setup = lists:reverse(SetupRev),
                            case al_truthy(xa_be_a64_ccsw_setup_ok_p(Setup, nil, nil, nil)) of
                                true -> xa_be_a64_ccsw_parse_cold_blk(Lbl, R1, true, Setup, Ins, nil, UsesFp, al_wrap((K + 1)));
                                false -> nil
                            end;
                            false -> nil
                        end
                    end;
                    false -> case (al_truthy(SeenBl) andalso
                        (Op =:= b) andalso
                        al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(1, Ins)))) of
                        true -> [cold, Lbl, SetupRev, al_nth(1, Callee), lists:reverse(PostRev), Ins, UsesFp, R1, Callee];
                        false -> case (al_truthy(SeenBl) andalso
                            (Ins =:= ['mov-rr', 31, 29]) andalso
                            (is_list(R1) andalso R1 =/= []) andalso
                            (al_car(R1) =:= ['ldp-post', 29, 30, 31, 2]) andalso
                            al_pairp(al_cdr(R1)) andalso
                            ((al_car(al_nth(1, R1)) =:= ret) orelse
                                ((al_car(al_nth(1, R1)) =:= b) andalso
                                    (not al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(1, al_nth(1, R1)))))))) of
                            true -> [
                                cold,
                                Lbl,
                                SetupRev,
                                al_nth(1, Callee),
                                lists:reverse(PostRev),
                                al_nth(1, R1),
                                UsesFp,
                                al_cdr(al_cdr(R1)),
                                Callee
                            ];
                            false -> case al_truthy(case Op of
                                AlCase_1 when AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= br; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= bcond; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= cbz; AlCase_1 =:= 'cbz-far'; AlCase_1 =:= cbnz; AlCase_1 =:= 'cbnz-far'; AlCase_1 =:= tbz; AlCase_1 =:= 'tbz-far'; AlCase_1 =:= tbnz; AlCase_1 =:= 'tbnz-far'; AlCase_1 =:= ret; AlCase_1 =:= brk; AlCase_1 =:= svc; AlCase_1 =:= 'stp-pre'; AlCase_1 =:= 'ldp-post' -> true;
                                _ -> nil
                            end) of
                                true -> nil;
                                false -> case (not al_truthy(xa_be_a64_rcs_known_op_p(Op))) of
                                    true -> nil;
                                    false -> case ((Op =:= 'adr-lbl') andalso al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(2, Ins)))) of
                                        true -> nil;
                                        false -> case (al_truthy(SeenBl) andalso
                                            (Op =:= 'ldur-x') andalso
                                            (al_nth(2, Ins) =:= 29) andalso
                                            (al_nth(1, Ins) >= 19) andalso
                                            (al_nth(1, Ins) =< 25)) of
                                            true -> xa_be_a64_ccsw_parse_cold_blk(Lbl, R1, true, SetupRev, Callee, PostRev, UsesFp, al_wrap((K + 1)));
                                            false -> case (al_truthy(SeenBl) andalso
                                                (Op =:= 'ldp-off') andalso
                                                (al_nth(3, Ins) =:= 29) andalso
                                                (al_nth(1, Ins) >= 19) andalso
                                                (al_nth(1, Ins) =< 25) andalso
                                                (al_nth(2, Ins) >= 19) andalso
                                                (al_nth(2, Ins) =< 25)) of
                                                true -> xa_be_a64_ccsw_parse_cold_blk(Lbl, R1, true, SetupRev, Callee, PostRev, UsesFp, al_wrap((K + 1)));
                                                false -> case al_truthy(xa_be_a64_rcs_uses_fp_sp_lr_p(Ins)) of
                                                    true -> case ((((Op =:= 'stur-x') orelse (Op =:= 'ldur-x')) andalso
                                                            (al_nth(2, Ins) =:= 29) andalso
                                                            (al_nth(3, Ins) < -8) andalso
                                                            (al_nth(1, Ins) < 29)) orelse
                                                        (((Op =:= 'stp-off') orelse (Op =:= 'ldp-off')) andalso
                                                            (al_nth(3, Ins) =:= 29) andalso
                                                            (al_nth(4, Ins) < -1) andalso
                                                            (al_nth(1, Ins) < 29) andalso
                                                            (al_nth(2, Ins) < 29))) of
                                                        true ->
                                                            xa_be_a64_ccsw_parse_cold_blk(
                                                                Lbl,
                                                                R1,
                                                                SeenBl,
                                                                case al_truthy(SeenBl) of
                                                                    true -> SetupRev;
                                                                    false -> al_cons(Ins, SetupRev)
                                                                end,
                                                                Callee,
                                                                case al_truthy(SeenBl) of
                                                                    true -> al_cons(Ins, PostRev);
                                                                    false -> PostRev
                                                                end,
                                                                true,
                                                                al_wrap((K + 1))
                                                            );
                                                        false -> nil
                                                    end;
                                                    false -> case ((not al_truthy(SeenBl)) andalso
                                                        (not (((xa_be_a64_peep_live_ud(Ins, 0, 0, nil) bsr 29) band 66584576) =:= 0))) of
                                                        true -> nil;
                                                        false ->
                                                            xa_be_a64_ccsw_parse_cold_blk(
                                                                Lbl,
                                                                R1,
                                                                SeenBl,
                                                                case al_truthy(SeenBl) of
                                                                    true -> SetupRev;
                                                                    false -> al_cons(Ins, SetupRev)
                                                                end,
                                                                Callee,
                                                                case al_truthy(SeenBl) of
                                                                    true -> al_cons(Ins, PostRev);
                                                                    false -> PostRev
                                                                end,
                                                                UsesFp,
                                                                al_wrap((K + 1))
                                                            )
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

%% Skip a canonical framed hot epilogue `0..8 cs restores; mov sp,x29; ldp x29,x30; (ret | b ext)`,
%% returning `(cons term-ins tail)` or nil.
xa_be_a64_ccsw_match_hot_epi(Xs, Nrest) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Nrest < 8) andalso
                (Op =:= 'ldur-x') andalso
                (al_nth(2, Ins) =:= 29) andalso
                (al_nth(3, Ins) < 0) andalso
                (al_nth(1, Ins) >= 19) andalso
                (al_nth(1, Ins) =< 25)) of
                true -> xa_be_a64_ccsw_match_hot_epi(al_cdr(Xs), al_wrap((Nrest + 1)));
                false -> case ((Nrest < 8) andalso
                    (Op =:= 'ldp-off') andalso
                    (al_nth(3, Ins) =:= 29) andalso
                    (al_nth(4, Ins) < 0) andalso
                    (al_nth(1, Ins) >= 19) andalso
                    (al_nth(1, Ins) =< 25) andalso
                    (al_nth(2, Ins) >= 19) andalso
                    (al_nth(2, Ins) =< 25)) of
                    true -> xa_be_a64_ccsw_match_hot_epi(al_cdr(Xs), al_wrap((Nrest + 1)));
                    false -> case ((Ins =:= ['mov-rr', 31, 29]) andalso
                        al_pairp(al_cdr(Xs)) andalso
                        (al_nth(1, Xs) =:= ['ldp-post', 29, 30, 31, 2]) andalso
                        al_pairp(al_cdr(al_cdr(Xs))) andalso
                        al_truthy(begin
                            Tm = al_nth(2, Xs),
                            ((al_car(Tm) =:= ret) orelse
                                ((al_car(Tm) =:= b) andalso (not al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(1, Tm))))))
                        end)) of
                        true -> al_cons(al_nth(2, Xs), al_cdr(al_cdr(al_cdr(Xs))));
                        false -> nil
                    end
                end
            end
    end.

%% Partition `rest` into hot items (ordinary insns + `'epi-term` stripped epilogues + `'cold-blk` specs),
%% returning `(list ok-p items-rev n-cold any-cold-fp)` or `(list nil nil 0 nil)`.
xa_be_a64_ccsw_partition(Xs, PrevTerm, NCold, AnyFp, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [((NCold >= 1) andalso (NCold =< 12)), lists:reverse(Acc), NCold, AnyFp];
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case (not al_truthy(xa_be_a64_rcs_known_op_p(Op))) of
                true -> [nil, nil, 0, nil];
                false -> case ((Op =:= blr) orelse
                    (Op =:= br) orelse
                    (Op =:= svc) orelse
                    (Op =:= 'stp-pre') orelse
                    (Op =:= 'ldp-post')) of
                    true -> [nil, nil, 0, nil];
                    false -> case ((Op =:= 'adr-lbl') andalso al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(2, Ins)))) of
                        true -> [nil, nil, 0, nil];
                        false -> case (al_truthy(PrevTerm) andalso
                            (Op =:= lbl) andalso
                            al_truthy(xa_be_a64_peep_local_lbl_p(al_nth(1, Ins)))) of
                            true -> Cb = xa_be_a64_ccsw_parse_cold_blk(al_nth(1, Ins), R1, nil, nil, nil, nil, nil, 0),
                            case (not (Cb =:= nil orelse Cb =:= [])) of
                                true ->
                                    IsTrap = (al_nth(0, Cb) =:= trap),
                                    xa_be_a64_ccsw_partition(
                                        case al_truthy(IsTrap) of
                                            true -> al_nth(4, Cb);
                                            false -> al_nth(7, Cb)
                                        end,
                                        true,
                                        case al_truthy(IsTrap) of
                                            true -> NCold;
                                            false -> al_wrap((NCold + 1))
                                        end,
                                        case AnyFp of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                case (not al_truthy(IsTrap)) of true -> al_nth(6, Cb); false -> nil end
                                        end,
                                        al_cons(Cb, Acc)
                                    );
                                false -> xa_be_a64_ccsw_partition(R1, nil, NCold, AnyFp, al_cons(Ins, Acc))
                            end;
                            false -> case (Op =:= bl) of
                                true -> [nil, nil, 0, nil];
                                false -> case al_truthy(xa_be_a64_rcs_uses_fp_sp_lr_p(Ins)) of
                                    true -> Ep = xa_be_a64_ccsw_match_hot_epi(Xs, 0),
                                    case (Ep =:= nil orelse Ep =:= []) of
                                        true -> [nil, nil, 0, nil];
                                        false -> xa_be_a64_ccsw_partition(al_cdr(Ep), true, NCold, AnyFp, al_cons(al_car(Ep), Acc))
                                    end;
                                    false -> Pt = ((Op =:= b) orelse (Op =:= 'b-far') orelse (Op =:= ret) orelse (Op =:= brk)),
                                    xa_be_a64_ccsw_partition(R1, Pt, NCold, AnyFp, al_cons(Ins, Acc))
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Return the exact argument GPR bitmask for known cold slow-path runtime helpers, defaulting conservatively to 255 (`x0..x7`).
xa_be_a64_ccsw_rt_arg_mask(Lbl) ->
    case (Lbl =:= "rt_neg") of
        true -> 1;
        false -> case ((Lbl =:= "rt_b_char_code_at") orelse
            (Lbl =:= "rt_b_vec_ref") orelse
            (Lbl =:= "rt_b_string_ref") orelse
            (Lbl =:= "rt_add2") orelse
            (Lbl =:= "rt_sub2") orelse
            (Lbl =:= "rt_mul2") orelse
            (Lbl =:= "rt_div2") orelse
            (Lbl =:= "rt_mod2") orelse
            (Lbl =:= "rt_add2_fold") orelse
            (Lbl =:= "rt_sub2_fold") orelse
            (Lbl =:= "rt_mul2_fold") orelse
            (Lbl =:= "rt_cmp") orelse
            (Lbl =:= "rt_b_lt") orelse
            (Lbl =:= "rt_b_gt") orelse
            (Lbl =:= "rt_b_le") orelse
            (Lbl =:= "rt_b_ge") orelse
            (Lbl =:= "rt_b_num_eq") orelse
            (Lbl =:= "rt_b_at")) of
            true -> 3;
            false -> case ((Lbl =:= "rt_b_bytes_skip_ws") orelse (Lbl =:= "rt_b_bytes_scan_atom")) of
                true -> 7;
                false -> case (Lbl =:= "rt_b_bytes_find_byte") of
                    true -> 15;
                    false -> 255
                end
            end
        end
    end.

%% Collect the 29-bit mask of all GPRs touched across partitioned items (including call argument masks for cold `bl`s).
xa_be_a64_ccsw_items_mask(Items, CallUseM, Mask) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Mask;
        false ->
            It = al_car(Items),
            Tag = al_car(It),
            case (Tag =:= trap) of
                true -> M1 = xa_be_a64_ccsw_insns_mask(al_nth(2, It), CallUseM, Mask),
                xa_be_a64_ccsw_items_mask(al_cdr(Items), CallUseM, (M1 bor 1));
                false -> case (Tag =:= cold) of
                    true -> M1_1 = xa_be_a64_ccsw_insns_mask(al_nth(2, It), CallUseM, Mask),
                    Cm = case ((not (CallUseM =:= nil orelse CallUseM =:= [])) andalso maps:is_key(al_nth(3, It), CallUseM)) of
                        true ->
                            V = maps:get(al_nth(3, It), CallUseM, nil),
                            case (is_list(V) andalso V =/= []) of
                                true -> al_car(V);
                                false -> V
                            end;
                        false -> xa_be_a64_ccsw_rt_arg_mask(al_nth(3, It))
                    end,
                    M2 = xa_be_a64_ccsw_insns_mask(al_nth(4, It), CallUseM, (M1_1 bor (Cm bor 1))),
                    xa_be_a64_ccsw_items_mask(al_cdr(Items), CallUseM, M2);
                    false -> Ud = xa_be_a64_peep_live_ud(It, 0, 0, CallUseM),
                    M1_2 = (Mask bor ((Ud band 536870911) bor (Ud bsr 29))),
                    xa_be_a64_ccsw_items_mask(al_cdr(Items), CallUseM, M1_2)
                end
            end
    end.

%% Accumulate 29-bit touched GPR mask over a flat instruction list.
xa_be_a64_ccsw_insns_mask(Xs, CallUseM, Mask) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Mask;
        false ->
            Ud = xa_be_a64_peep_live_ud(al_car(Xs), 0, 0, CallUseM),
            M1 = (Mask bor ((Ud band 536870911) bor (Ud bsr 29))),
            xa_be_a64_ccsw_insns_mask(al_cdr(Xs), CallUseM, M1)
    end.

%% Collect leading entry copies `(mov-rr cs arg_r)` (stopping on duplicate `cs`) at start of
%% `items`, returning `(cons entry-copy-alist remaining-items)`.
xa_be_a64_ccsw_entry_copies(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> [lists:reverse(Acc)];
        false ->
            It = al_car(Items),
            case ((al_car(It) =:= 'mov-rr') andalso
                (al_nth(1, It) >= 19) andalso
                (al_nth(1, It) =< 25) andalso
                (al_nth(2, It) >= 0) andalso
                (al_nth(2, It) =< 7) andalso
                al_null(xa_be_a64_peep_al_get(al_nth(1, It), Acc))) of
                true -> xa_be_a64_ccsw_entry_copies(al_cdr(Items), al_cons(al_cons(al_nth(1, It), al_nth(2, It)), Acc));
                false -> al_cons(lists:reverse(Acc), Items)
            end
    end.

%% Extract sorted list of callee-saved GPR ids `19..25` present in 29-bit mask `m`.
xa_be_a64_ccsw_cs_list(M, R, Acc) ->
    case (R > 25) of
        true -> lists:reverse(Acc);
        false -> case (not ((M band al_wrap((1 bsl (R band 63)))) =:= 0)) of
            true -> xa_be_a64_ccsw_cs_list(M, al_wrap((R + 1)), al_cons(R, Acc));
            false -> xa_be_a64_ccsw_cs_list(M, al_wrap((R + 1)), Acc)
        end
    end.

%% Bitmask of non-`x0` argument registers (`x1..x7`) read by leading entry copies in `ec-al`.
% local
xa_be_a64_ccsw_ec_src_mask(EcAl, M) ->
    case (EcAl =:= nil orelse EcAl =:= []) of
        true -> M;
        false ->
            R = al_cdr(al_car(EcAl)),
            xa_be_a64_ccsw_ec_src_mask(
                al_cdr(EcAl),
                case (R >= 1) of
                    true -> (M bor al_wrap((1 bsl (R band 63))));
                    false -> M
                end
            )
    end.

%% Pass 1 of register assignment: coalesce `cs -> ec` (`1 <= ec <= 7`, dropped as a NOP) when untouched in `rest-mask`.
% local
xa_be_a64_ccsw_assign_prefs(CsList, EcAl, RestMask, UsedM, RemapM) ->
    case (CsList =:= nil orelse CsList =:= []) of
        true -> al_cons(UsedM, RemapM);
        false ->
            Cs = al_car(CsList),
            Ec = xa_be_a64_peep_al_get(Cs, EcAl),
            Ok = ((not (Ec =:= nil orelse Ec =:= [])) andalso
                (Ec >= 1) andalso
                (((RestMask bor UsedM) band al_wrap((1 bsl (Ec band 63)))) =:= 0)),
            xa_be_a64_ccsw_assign_prefs(
                al_cdr(CsList),
                EcAl,
                RestMask,
                case al_truthy(Ok) of
                    true -> (UsedM bor al_wrap((1 bsl (Ec band 63))));
                    false -> UsedM
                end,
                case al_truthy(Ok) of
                    true -> al_put(RemapM, Cs, Ec);
                    false -> RemapM
                end
            )
    end.

%% Pass 2 of register assignment: allocate distinct caller-saved GPRs avoiding `forbid-m` (body + entry-copy sources).
% local
xa_be_a64_ccsw_assign_rest(CsList, ForbidM, UsedM, RemapM) ->
    case (CsList =:= nil orelse CsList =:= []) of
        true -> RemapM;
        false -> case maps:is_key(al_car(CsList), RemapM) of
            true -> xa_be_a64_ccsw_assign_rest(al_cdr(CsList), ForbidM, UsedM, RemapM);
            false -> Tr = xa_be_a64_rcs_pick_free((ForbidM bor UsedM), [9, 10, 11, 12, 13, 14, 15, 8, 7, 6, 5, 4, 3, 2, 1]),
            case (Tr < 0) of
                true -> nil;
                false ->
                    xa_be_a64_ccsw_assign_rest(
                        al_cdr(CsList),
                        ForbidM,
                        (UsedM bor al_wrap((1 bsl (Tr band 63)))),
                        al_put(RemapM, al_car(CsList), Tr)
                    )
            end
        end
    end.

%% Assign distinct unused caller-saved GPRs (`x9..x15, x8..x1`, never `x0`) to each `cs` in `cs-list`,
%% coalescing self-moves first and keeping fallback targets disjoint from entry-copy source regs. Returns `remap-m` or nil.
xa_be_a64_ccsw_assign(CsList, EcAl, RestMask, UsedM, RemapM) ->
    P1 = xa_be_a64_ccsw_assign_prefs(CsList, EcAl, RestMask, UsedM, RemapM),
    xa_be_a64_ccsw_assign_rest(
        CsList,
        (RestMask bor xa_be_a64_ccsw_ec_src_mask(EcAl, 0)),
        al_car(P1),
        al_cdr(P1)
    ).

%% Compute `live_after_bl` for every cold block label in `rest` via exact 29-bit liveness; returns `cold-live-m` or nil
%% if any callee-saved reg is live at entry or any caller-saved `x1..x17` is live across a cold `bl`.
xa_be_a64_ccsw_solve_cold_lives(Rest, CsMask, CsOffM, ColdLblM, CallUseM, RawMvP) ->
    IrM = xa_be_a64_rcs_mask_sr(Rest, CsOffM, nil),
    Sp = xa_be_a64_rcs_split_blks_ex(IrM, 0, nil, nil, nil, 0, 0, CsMask, CallUseM, RawMvP, #{}, nil),
    RevBlks = al_car(Sp),
    LblM = al_cdr(Sp),
    case (RevBlks =:= nil orelse RevBlks =:= []) of
        true -> nil;
        false ->
            LinM = xa_be_a64_rcs_live_solve(RevBlks, LblM, #{}, CsMask, CallUseM, 12),
            case (LinM =:= nil orelse LinM =:= []) of
                true -> nil;
                false ->
                    E0 = maps:get(0, LinM, nil),
                    case (not ((case (E0 =:= nil orelse E0 =:= []) of
                        true -> 0;
                        false -> E0
                    end band CsMask) =:= 0)) of
                        true -> nil;
                        false -> xa_be_a64_ccsw_extract_bl_lives(RevBlks, LblM, LinM, CsMask, ColdLblM, CallUseM, #{})
                    end
            end
    end.

%% Walk one reversed cold block backward from `lout` to find the exact 29-bit mask live immediately after its `bl`.
xa_be_a64_ccsw_find_bl_live(RevInsns, Live, CallUseM) ->
    case (RevInsns =:= nil orelse RevInsns =:= []) of
        true -> nil;
        false ->
            Ins = al_car(RevInsns),
            Op = al_car(Ins),
            case (Op =:= bl) of
                true -> Live;
                false -> case ((Op =:= 'ldp-post') orelse (Ins =:= ['mov-rr', 31, 29])) of
                    true -> xa_be_a64_ccsw_find_bl_live(al_cdr(RevInsns), Live, CallUseM);
                    false -> Ud = xa_be_a64_peep_live_ud(Ins, 469766143, 469762049, CallUseM),
                    Nlive = ((Live band (536870911 bxor (Ud bsr 29))) bor (Ud band 536870911)),
                    xa_be_a64_ccsw_find_bl_live(al_cdr(RevInsns), Nlive, CallUseM)
                end
            end
    end.

%% Extract `L_cold -> live_after_bl` for all cold call blocks, failing closed if any `x1..x17` (`262142`) is live after `bl`.
xa_be_a64_ccsw_extract_bl_lives(RevBlks, LblM, LinM, CsMask, ColdLblM, CallUseM, Acc) ->
    case (RevBlks =:= nil orelse RevBlks =:= []) of
        true -> Acc;
        false ->
            Blk = al_car(RevBlks),
            Rins = al_nth(1, Blk),
            Fwd0 = lists:reverse(Rins),
            Lbl = case ((is_list(Fwd0) andalso Fwd0 =/= []) andalso (al_car(al_car(Fwd0)) =:= lbl)) of
                true -> al_nth(1, al_car(Fwd0));
                false -> nil
            end,
            case ((not (Lbl =:= nil orelse Lbl =:= [])) andalso maps:is_key(Lbl, ColdLblM)) of
                true ->
                    Bid = al_nth(0, Blk),
                    Lout = xa_be_a64_rcs_blk_live_out(
                        al_nth(4, Blk),
                        al_nth(5, Blk),
                        al_nth(6, Blk),
                        al_wrap((Bid + 1)),
                        LblM,
                        LinM,
                        CsMask,
                        CallUseM
                    ),
                    BlLive = xa_be_a64_ccsw_find_bl_live(Rins, Lout, CallUseM),
                    case ((BlLive =:= nil orelse BlLive =:= []) orelse (not ((BlLive band 262142) =:= 0))) of
                        true -> nil;
                        false ->
                            xa_be_a64_ccsw_extract_bl_lives(
                                al_cdr(RevBlks),
                                LblM,
                                LinM,
                                CsMask,
                                ColdLblM,
                                CallUseM,
                                al_put(Acc, Lbl, BlLive)
                            )
                    end;
                false -> xa_be_a64_ccsw_extract_bl_lives(al_cdr(RevBlks), LblM, LinM, CsMask, ColdLblM, CallUseM, Acc)
            end
    end.

%% Collect local labels of all `'cold` specs into a lookup set.
xa_be_a64_ccsw_cold_lbl_set(Items, M) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> M;
        false ->
            It = al_car(Items),
            xa_be_a64_ccsw_cold_lbl_set(
                al_cdr(Items),
                case (al_car(It) =:= cold) of
                    true -> al_put(M, al_nth(1, It), true);
                    false -> M
                end
            )
    end.

%% Build a list of `(cons remapped-reg slot-off)` for live regs in `cs-list` starting at `off0` (stepping by -8).
xa_be_a64_ccsw_slot_pairs(CsList, LiveM, RemapM, Off, Acc) ->
    case (CsList =:= nil orelse CsList =:= []) of
        true -> al_cons(lists:reverse(Acc), Off);
        false ->
            R = al_car(CsList),
            case (not ((LiveM band al_wrap((1 bsl (R band 63)))) =:= 0)) of
                true ->
                    xa_be_a64_ccsw_slot_pairs(
                        al_cdr(CsList),
                        LiveM,
                        RemapM,
                        al_wrap((Off - 8)),
                        al_cons(al_cons(maps:get(R, RemapM, nil), Off), Acc)
                    );
                false -> xa_be_a64_ccsw_slot_pairs(al_cdr(CsList), LiveM, RemapM, Off, Acc)
            end
    end.

%% Emit `(stur-x r 29 off)` for every `(r . off)` pair onto reversed accumulator `acc`.
xa_be_a64_ccsw_emit_saves(Pairs, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Acc;
        false ->
            P = al_car(Pairs),
            xa_be_a64_ccsw_emit_saves(al_cdr(Pairs), al_cons(['stur-x', al_car(P), 29, al_cdr(P)], Acc))
    end.

%% Emit `(ldur-x r 29 off)` for every `(r . off)` pair onto reversed accumulator `acc`.
xa_be_a64_ccsw_emit_loads(Pairs, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Acc;
        false ->
            P = al_car(Pairs),
            xa_be_a64_ccsw_emit_loads(al_cdr(Pairs), al_cons(['ldur-x', al_car(P), 29, al_cdr(P)], Acc))
    end.

%% Emit `k` nil initializations `(stur-x 16 29 off)` starting at `off` (stepping by -8) onto reversed `acc`.
xa_be_a64_ccsw_emit_nils(K, Off, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false ->
            xa_be_a64_ccsw_emit_nils(
                al_wrap((K - 1)),
                al_wrap((Off - 8)),
                al_cons(['stur-x', 16, 29, Off], Acc)
            )
    end.

%% Substitute `remap-m` across a forward instruction list onto reversed accumulator `acc` (dropping self-moves).
xa_be_a64_ccsw_subst_list(Xs, RemapM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            Rw = xa_be_a64_rcs_subst_ins(al_car(Xs), RemapM),
            xa_be_a64_ccsw_subst_list(
                al_cdr(Xs),
                RemapM,
                case (Rw =:= drop) of
                    true -> Acc;
                    false -> al_cons(Rw, Acc)
                end
            )
    end.

%% Emit one Case-A cold-call bridge block (with counted GC header/nil-fills when `counted-p`) onto reversed `acc`.
xa_be_a64_ccsw_emit_bridge_a(Cb, Fr, CsGc, CsRaw, RemapM, LiveAfter, Acc) ->
    Lbl = al_nth(1, Cb),
    Setup = al_nth(2, Cb),
    Callee = al_nth(3, Cb),
    Post = al_nth(4, Cb),
    Term = al_nth(5, Cb),
    CountedP = xa_be_a64_fr_counted_p(Fr),
    NTot = case al_truthy(CountedP) of
        true -> xa_be_a64_fr_n_tot(Fr);
        false -> 0
    end,
    GcPr = case al_truthy(CountedP) of
        true -> xa_be_a64_ccsw_slot_pairs(CsGc, LiveAfter, RemapM, -16, nil);
        false -> al_cons(nil, -16)
    end,
    GcSaves = al_car(GcPr),
    NGcUsed = xa_list_len(GcSaves),
    NNil = case al_truthy(CountedP) of
        true -> al_wrap((NTot - NGcUsed));
        false -> 0
    end,
    RawOff0 = al_wrap((-16 - al_wrap((8 * NTot)))),
    RawPr = xa_be_a64_ccsw_slot_pairs(CsRaw, LiveAfter, RemapM, RawOff0, nil),
    RawSaves = al_car(RawPr),
    TotSlots = al_wrap((NTot + xa_list_len(RawSaves))),
    FrameSz = xa_be_a64_align_up(al_wrap((8 + al_wrap((8 * TotSlots)))), 16),
    A0 = [['sub-i', 31, 31, FrameSz] | [['mov-rr', 29, 31] | [['stp-pre', 29, 30, 31, -2] | al_cons([lbl, Lbl], Acc)]]],
    A1 = case (NTot > 0) of
        true -> [['stur-x', 16, 29, -8] | al_cons([movz, 16, NTot, 0], A0)];
        false -> al_cons(['stur-x', 31, 29, -8], A0)
    end,
    A2 = xa_be_a64_ccsw_emit_saves(GcSaves, A1),
    _Th1 = case (NNil > 0) of
        true -> xa_be_a64_ccsw_emit_nils(NNil, al_cdr(GcPr), al_cons([movz, 16, 7, 0], A2));
        false -> A2
    end,
    _Th2 = xa_be_a64_ccsw_emit_saves(RawSaves, _Th1),
    _Th3 = xa_be_a64_ccsw_subst_list(Setup, RemapM, _Th2),
    _Th4 = al_cons(xa_be_a64_ccsw_bl(Cb, 8), _Th3),
    _Th5 = xa_be_a64_ccsw_emit_loads(GcSaves, _Th4),
    _Th6 = xa_be_a64_ccsw_emit_loads(RawSaves, _Th5),
    _Th7 = xa_be_a64_ccsw_subst_list(Post, RemapM, _Th6),
    _Th8 = al_cons(['mov-rr', 31, 29], _Th7),
    _Th9 = al_cons(['ldp-post', 29, 30, 31, 2], _Th8),
    al_cons(Term, _Th9).

%% The call instruction of cold-block spec `cb`: its original object (element `k`) when kept, else a fresh
%% `bl callee` (the dump evidence binds calls by object identity).
xa_be_a64_ccsw_bl(Cb, K) ->
    O = case (xa_list_len(Cb) > K) of
        true -> al_nth(K, Cb);
        false -> nil
    end,
    case (is_list(O) andalso O =/= []) of
        true -> O;
        false -> [bl, al_nth(3, Cb)]
    end.

%% Emit all partitioned hot items and cold bridges onto reversed accumulator `acc`.
xa_be_a64_ccsw_emit_items(Items, Fr, Pro, AnyFp, CsGc, CsRaw, RemapM, ColdLiveM, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Items),
            Tag = al_car(It),
            case (Tag =:= trap) of
                true -> A0 = xa_be_a64_ccsw_subst_list(al_nth(2, It), RemapM, al_cons([lbl, al_nth(1, It)], Acc)),
                A1 = [[brk, 0] | [xa_be_a64_ccsw_bl(It, 5) | [['mov-rr', 29, 31] | al_cons(['stp-pre', 29, 30, 31, -2], A0)]]],
                xa_be_a64_ccsw_emit_items(al_cdr(Items), Fr, Pro, AnyFp, CsGc, CsRaw, RemapM, ColdLiveM, A1);
                false -> case (Tag =:= cold) of
                    true -> case al_truthy(AnyFp) of
                        true ->
                            A0_1 = xa_rev_prepend(Pro, al_cons([lbl, al_nth(1, It)], Acc)),
                            A1_1 = xa_rev_prepend(al_nth(2, It), A0_1),
                            A2 = al_cons(xa_be_a64_ccsw_bl(It, 8), A1_1),
                            A3 = xa_rev_prepend(al_nth(4, It), A2),
                            A4 = [al_nth(5, It) | [['ldp-post', 29, 30, 31, 2] | al_cons(['mov-rr', 31, 29], A3)]],
                            xa_be_a64_ccsw_emit_items(al_cdr(Items), Fr, Pro, AnyFp, CsGc, CsRaw, RemapM, ColdLiveM, A4);
                        false ->
                            A1_2 = xa_be_a64_ccsw_emit_bridge_a(
                                It,
                                Fr,
                                CsGc,
                                CsRaw,
                                RemapM,
                                maps:get(al_nth(1, It), ColdLiveM, nil),
                                Acc
                            ),
                            xa_be_a64_ccsw_emit_items(al_cdr(Items), Fr, Pro, AnyFp, CsGc, CsRaw, RemapM, ColdLiveM, A1_2)
                    end;
                    false -> Rw = case (al_len(RemapM) =:= 0) of
                        true -> It;
                        false -> xa_be_a64_rcs_subst_ins(It, RemapM)
                    end,
                    xa_be_a64_ccsw_emit_items(
                        al_cdr(Items),
                        Fr,
                        Pro,
                        AnyFp,
                        CsGc,
                        CsRaw,
                        RemapM,
                        ColdLiveM,
                        case (Rw =:= drop) of
                            true -> Acc;
                            false -> al_cons(Rw, Acc)
                        end
                    )
                end
            end
    end.

%% Cold-call frameless hot-path shrink-wrapping: when a framed function's ONLY calls are cold slow-path runtime helpers
%% (`rt_b_vec_ref`, `rt_b_char_code_at`, `rt_alloc`, `rt_add2`, etc.) or noreturn traps and its hot path uses zero
%% stack slots, strip the function prologue/epilogue completely, remap callee-saved `x19..x25` into free caller-saved
%% GPRs on the hot path, and materialize counted GC-safe bridge frames strictly inside each cold call block.
xa_be_a64_cold_call_sw_ex(Ir, Fr, CloSelfVids, HasFpGetP, CallUseM, RawMvP, Cmod) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse
        al_truthy(xa_be_a64_fr_frameless_p(Fr)) orelse
        (not al_null(xa_be_a64_fr_prof_fid(Fr))) orelse
        al_truthy(xa_be_a64_fr_has_simd(Fr)) orelse
        (not al_null(xa_be_a64_fr_saved_fpsave(Fr))) orelse
        (xa_be_a64_fr_alloca_base(Fr) < 0) orelse
        al_truthy(HasFpGetP) orelse
        al_truthy(xa_cmod_sandbox_p(Cmod)) orelse
        (xa_be_a64_fr_tot_below(Fr) > 4095) orelse
        (xa_be_a64_fr_n_tot(Fr) > 24)) of
        true -> Ir;
        false ->
            Sp = xa_be_a64_sw_split_pro(Ir, 0, nil, nil, nil, nil, 0, 0),
            case ((Sp =:= nil orelse Sp =:= []) orelse (not (al_nth(3, Sp) =:= 0))) of
                true -> Ir;
                false ->
                    PrePro = al_nth(0, Sp),
                    Pro = al_nth(1, Sp),
                    Rest = al_nth(2, Sp),
                    Part = xa_be_a64_ccsw_partition(Rest, nil, 0, nil, nil),
                    Ue1617 = case al_truthy(al_nth(0, Part)) of
                        true ->
                            case xa_be_a64_peep_reg_ue_p(Rest, 16, true) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_be_a64_peep_reg_ue_p(Rest, 17, true)
                            end;
                        false -> true
                    end,
                    case (al_truthy(Ue1617) orelse (not al_truthy(al_nth(0, Part)))) of
                        true -> Ir;
                        false ->
                            Items = al_nth(1, Part),
                            AnyFp = al_nth(3, Part),
                            AllMask = xa_be_a64_ccsw_items_mask(Items, CallUseM, 0),
                            CsUsed = xa_be_a64_ccsw_cs_list(AllMask, 19, nil),
                            case (al_truthy(AnyFp) andalso (not (CsUsed =:= nil orelse CsUsed =:= []))) of
                                true -> Ir;
                                false -> case (CsUsed =:= nil orelse CsUsed =:= []) of
                                    true -> xa_append_fast(PrePro, xa_be_a64_ccsw_emit_items(Items, Fr, Pro, AnyFp, nil, nil, #{}, #{}, nil));
                                    false -> CountedP = xa_be_a64_fr_counted_p(Fr),
                                    CsGc = case al_truthy(CountedP) of
                                        true -> xa_be_a64_ccsw_cs_list((AllMask band 7864320), 19, nil);
                                        false -> nil
                                    end,
                                    CsRaw = case al_truthy(CountedP) of
                                        true -> xa_be_a64_ccsw_cs_list((AllMask band 58720256), 23, nil);
                                        false -> CsUsed
                                    end,
                                    EcPr = xa_be_a64_ccsw_entry_copies(Items, nil),
                                    RestMask = xa_be_a64_ccsw_items_mask(
                                        al_cdr(EcPr),
                                        CallUseM,
                                        case (is_list(CloSelfVids) andalso CloSelfVids =/= []) of
                                            true -> 512;
                                            false -> 0
                                        end
                                    ),
                                    RemapM = case (al_truthy(CountedP) andalso (xa_list_len(CsGc) > xa_be_a64_fr_n_tot(Fr))) of
                                        true -> nil;
                                        false -> xa_be_a64_ccsw_assign(CsUsed, al_car(EcPr), RestMask, 0, #{})
                                    end,
                                    case (RemapM =:= nil orelse RemapM =:= []) of
                                        true -> Ir;
                                        false ->
                                            RawOffs = xa_append_fast(xa_be_a64_fr_saved_raw_offs(Fr), xa_be_a64_fr_saved_rawsave(Fr)),
                                            Sb = xa_be_a64_rcs_build_saved(RawOffs, nil, #{}, 0),
                                            CsOffM = al_nth(1, Sb),
                                            CsMask = (AllMask band 66584576),
                                            ColdLblM = xa_be_a64_ccsw_cold_lbl_set(Items, #{}),
                                            ColdLiveM = xa_be_a64_ccsw_solve_cold_lives(Rest, CsMask, CsOffM, ColdLblM, CallUseM, RawMvP),
                                            case (ColdLiveM =:= nil orelse ColdLiveM =:= []) of
                                                true -> Ir;
                                                false ->
                                                    xa_append_fast(
                                                        PrePro,
                                                        xa_be_a64_ccsw_emit_items(Items, Fr, Pro, nil, CsGc, CsRaw, RemapM, ColdLiveM, nil)
                                                    )
                                            end
                                    end
                                end
                            end
                    end
            end
    end.

%% Legacy wrapper for `xa-be-a64-cold-call-sw-ex` (`raw-mv-p = nil`).
xa_be_a64_cold_call_sw(Ir, Fr, CloSelfVids, HasFpGetP, CallUseM, Cmod) ->
    xa_be_a64_cold_call_sw_ex(Ir, Fr, CloSelfVids, HasFpGetP, CallUseM, nil, Cmod).

%% Early-exit AArch64 prologue shrink-wrapping: hoists pure entry checks, temp-renamed checks (`x10..x15, x8`),
%% framed-target prefix branches, direct/1-hop-split/2-way/inverted-split early exits, and pure entry loops above
%% `stp x29, x30, [sp, #-16]!` while keeping exact 16-byte `sp` alignment and `BTBL` backtraces on trap stubs.
xa_be_a64_shrink_wrap(Ir, Fr, NoguardP, HasFpGetP, Cmod) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse
        al_truthy(xa_be_a64_fr_frameless_p(Fr)) orelse
        (not al_null(xa_be_a64_fr_prof_fid(Fr))) orelse
        (xa_be_a64_fr_alloca_base(Fr) < 0) orelse
        al_truthy(HasFpGetP) orelse
        al_truthy(xa_cmod_sandbox_p(Cmod))) of
        true -> al_cons(Ir, Cmod);
        false ->
            Sp = xa_be_a64_sw_split_pro(Ir, 0, nil, nil, nil, nil, 0, 0),
            case (Sp =:= nil orelse Sp =:= []) of
                true -> al_cons(Ir, Cmod);
                false ->
                    PrePro = al_nth(0, Sp),
                    Pro = al_nth(1, Sp),
                    Rest = al_nth(2, Sp),
                    SpillM = al_nth(3, Sp),
                    ForbidWm = (536608768 bor SpillM),
                    ProLen = xa_list_len(Pro),
                    AllowSplit = (ProLen =< 16),
                    MayPloop = case (SpillM =:= 0) of
                        true ->
                            case al_truthy(AllowSplit) of
                                true ->
                                    case (is_list(Rest) andalso Rest =/= []) of
                                        true ->
                                            case (al_car(al_car(Rest)) =:= lbl) of
                                                true ->
                                                    xa_be_a64_peep_local_lbl_p(al_car(al_cdr(al_car(Rest))));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    PloopSc = case al_truthy(MayPloop) of
                        true ->
                            Hdr = al_car(al_cdr(al_car(Rest))),
                            xa_be_a64_sw_scan_pure_loop(al_cdr(Rest), Hdr, 0, al_put(#{}, Hdr, true), nil, [al_car(Rest)]);
                        false -> nil
                    end,
                    CandM = case (not (PloopSc =:= nil orelse PloopSc =:= [])) of
                        true -> nil;
                        false -> xa_be_a64_sw_prefix_cands(Rest, #{}, #{}, ForbidWm, nil, nil, nil, nil)
                    end,
                    case ((PloopSc =:= nil orelse PloopSc =:= []) andalso (CandM =:= nil orelse CandM =:= [])) of
                        true -> al_cons(Ir, Cmod);
                        false ->
                            EpiLblM = xa_be_a64_sw_collect_epi_lbls(Rest, #{}),
                            AllExitM = xa_be_a64_sw_collect_all_exits(Rest, EpiLblM, #{}),
                            Ex2M = case al_truthy(AllowSplit) of
                                true -> xa_be_a64_sw_collect_exit2s(Rest, AllExitM, EpiLblM, AllExitM);
                                false -> AllExitM
                            end,
                            Ue1617 = xa_be_a64_peep_regs1617_ue_loop(Rest, nil, nil, 0),
                            X16Ok = ((Ue1617 band 1) =:= 0),
                            X17Ok = ((Ue1617 band 2) =:= 0),
                            Ploop = case (not (PloopSc =:= nil orelse PloopSc =:= [])) of
                                true -> xa_be_a64_sw_try_pure_loop(PrePro, Pro, Rest, Ex2M, X16Ok, X17Ok, Cmod);
                                false -> nil
                            end,
                            case (not (Ploop =:= nil orelse Ploop =:= [])) of
                                true -> Ploop;
                                false ->
                                    CandM1 = case (CandM =:= nil orelse CandM =:= []) of
                                        true -> xa_be_a64_sw_prefix_cands(Rest, #{}, #{}, ForbidWm, nil, nil, nil, nil);
                                        false -> CandM
                                    end,
                                    case (CandM1 =:= nil orelse CandM1 =:= []) of
                                        true -> al_cons(Ir, Cmod);
                                        false ->
                                            Es = xa_be_a64_sw_scan_exits(
                                                Rest,
                                                Rest,
                                                CandM1,
                                                EpiLblM,
                                                Ex2M,
                                                AllowSplit,
                                                X16Ok,
                                                X17Ok,
                                                nil,
                                                #{},
                                                #{},
                                                #{}
                                            ),
                                            CleanM = al_nth(0, Es),
                                            RefM = al_nth(1, Es),
                                            FallM = al_nth(2, Es),
                                            case (al_len(CleanM) =:= 0) of
                                                true -> al_cons(Ir, Cmod);
                                                false ->
                                                    St = al_vec([Rest, CleanM, AllowSplit, X16Ok, X17Ok, ProLen]),
                                                    Cut = xa_be_a64_sw_scan_prefix_r6(
                                                        Rest,
                                                        St,
                                                        #{},
                                                        #{},
                                                        nil,
                                                        ForbidWm,
                                                        0,
                                                        0,
                                                        nil,
                                                        0,
                                                        nil,
                                                        nil,
                                                        nil,
                                                        nil,
                                                        nil
                                                    ),
                                                    case (Cut =:= nil orelse Cut =:= []) of
                                                        true -> al_cons(Ir, Cmod);
                                                        false ->
                                                            Restores = al_nth(1, Cut),
                                                            Rem0 = al_nth(2, Cut),
                                                            JoinLbl = al_nth(3, Cut),
                                                            JoinOrig = al_nth(4, Cut),
                                                            RemLbl = case ((is_list(Rem0) andalso Rem0 =/= []) andalso (al_car(al_car(Rem0)) =:= lbl)) of
                                                                true -> al_nth(1, al_car(Rem0));
                                                                false -> nil
                                                            end,
                                                            Flp = case (not (RemLbl =:= nil orelse RemLbl =:= [])) of
                                                                true -> xa_cmod_label(".Lswf_", Cmod);
                                                                false -> al_cons(nil, Cmod)
                                                            end,
                                                            FallLbl = al_car(Flp),
                                                            Cmod0 = al_cdr(Flp),
                                                            Rw = xa_be_a64_sw_rewrite_pfx(
                                                                lists:reverse(al_nth(0, Cut)),
                                                                Pro,
                                                                RemLbl,
                                                                FallLbl,
                                                                Restores,
                                                                Rest,
                                                                #{},
                                                                #{},
                                                                Cmod0,
                                                                nil,
                                                                nil
                                                            ),
                                                            PfxRw = al_nth(0, Rw),
                                                            Stubs = al_nth(1, Rw),
                                                            HrefM = al_nth(2, Rw),
                                                            Cmod1 = al_nth(3, Rw),
                                                            ProWithFl = case (FallLbl =:= nil orelse FallLbl =:= []) of
                                                                true -> Pro;
                                                                false -> al_cons([lbl, FallLbl], Pro)
                                                            end,
                                                            Restores1 = xa_be_a64_sw_prune_restores(Restores, Rem0, nil),
                                                            case (not (JoinLbl =:= nil orelse JoinLbl =:= [])) of
                                                                true ->
                                                                    Lp = xa_cmod_label(".Lswb_", Cmod1),
                                                                    Blbl = al_car(Lp),
                                                                    Cmod2 = al_cdr(Lp),
                                                                    Tail0 = case (Stubs =:= nil orelse Stubs =:= []) of
                                                                        true -> Rem0;
                                                                        false -> xa_append_fast(Rem0, Stubs)
                                                                    end,
                                                                    AfterPro = xa_append_fast(Restores1, al_cons([b, Blbl], xa_append_fast(JoinOrig, al_cons([lbl, Blbl], Tail0)))),
                                                                    Ir1 = xa_append_fast(PrePro, xa_append_fast(PfxRw, xa_append_fast(ProWithFl, AfterPro))),
                                                                    al_cons(Ir1, Cmod2);
                                                                false ->
                                                                    DeadM = xa_be_a64_sw_dead_lbls(maps:keys(HrefM), HrefM, RefM, FallM, CleanM, #{}),
                                                                    Rem1 = case (al_len(DeadM) > 0) of
                                                                        true -> xa_be_a64_sw_drop_dead_exits(Rem0, DeadM, nil, nil);
                                                                        false -> Rem0
                                                                    end,
                                                                    Tail = case (Stubs =:= nil orelse Stubs =:= []) of
                                                                        true -> Rem1;
                                                                        false -> xa_append_fast(Rem1, Stubs)
                                                                    end,
                                                                    Body1 = case (Restores1 =:= nil orelse Restores1 =:= []) of
                                                                        true -> Tail;
                                                                        false -> xa_append_fast(Restores1, Tail)
                                                                    end,
                                                                    Ir1_1 = xa_append_fast(PrePro, xa_append_fast(PfxRw, xa_append_fast(ProWithFl, Body1))),
                                                                    al_cons(Ir1_1, Cmod1)
                                                            end
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Allocate one direct string alias label (`xjtb_*`) for an edge-copy-free jump-table target block.
xa_be_a64_jtbl_reg_bref(Bref0, AirFn, Ctx0, Jmap, Cmod) ->
    BjoinM = al_at(Ctx0, 9),
    Bref = case (BjoinM =:= nil orelse BjoinM =:= []) of
        true -> Bref0;
        false -> xa_be_a64_resolve_bref(Bref0, BjoinM, 6)
    end,
    DstBid = maps:get(xa_air_v_op_arg1(Bref), al_at(Ctx0, 7), nil),
    case ((DstBid =:= nil orelse DstBid =:= []) orelse
        maps:is_key(DstBid, Jmap) orelse
        al_truthy(xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(Bref))) orelse
        al_pairp(xa_be_a64_bref_edge_movs(Bref, AirFn, Ctx0))) of
        true -> al_cons(Jmap, Cmod);
        false ->
            Lp = xa_cmod_next_id(Cmod),
            Cm1 = al_cdr(Lp),
            Lbl = xa_obj_sym("xjtb_", al_car(Lp), Cm1),
            al_cons(al_put(Jmap, DstBid, Lbl), Cm1)
    end.

%% Register direct jump-table block labels for all arms of one dense switch.
xa_be_a64_jtbl_reg_arms(Arms, AirFn, Ctx0, Jmap, Cmod) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true -> al_cons(Jmap, Cmod);
        false ->
            R = xa_be_a64_jtbl_reg_bref(xa_air_v_op_arg2(al_car(Arms)), AirFn, Ctx0, Jmap, Cmod),
            xa_be_a64_jtbl_reg_arms(al_cdr(Arms), AirFn, Ctx0, al_car(R), al_cdr(R))
    end.

%% Scan a function's blocks once to assign direct string labels to edge-copy-free jump-table target blocks.
xa_be_a64_collect_jtbl_blks(Blks, I, N, AirFn, Ctx0, Jmap, Cmod) ->
    case (I >= N) of
        true -> al_cons(Jmap, Cmod);
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            Tm = xa_air_blk_term(Blk),
            case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                (xa_be_a64_op_str(xa_air_term_op(Tm)) =:= "switch")) of
                true ->
                    Jinfo = xa_be_a64_switch_jtbl_info_fn(AirFn, xa_air_term_args(Tm), xa_air_fn_valtbl(AirFn)),
                    case (Jinfo =:= nil orelse Jinfo =:= []) of
                        true -> xa_be_a64_collect_jtbl_blks(Blks, al_wrap((I + 1)), N, AirFn, Ctx0, Jmap, Cmod);
                        false ->
                            R1 = xa_be_a64_jtbl_reg_bref(al_nth(5, Jinfo), AirFn, Ctx0, Jmap, Cmod),
                            R2 = xa_be_a64_jtbl_reg_arms(al_nth(4, Jinfo), AirFn, Ctx0, al_car(R1), al_cdr(R1)),
                            xa_be_a64_collect_jtbl_blks(Blks, al_wrap((I + 1)), N, AirFn, Ctx0, al_car(R2), al_cdr(R2))
                    end;
                false -> xa_be_a64_collect_jtbl_blks(Blks, al_wrap((I + 1)), N, AirFn, Ctx0, Jmap, Cmod)
            end
    end.

%% Scan emitted block order for cold single-GPR 0-FP `ret` blocks that can share a framed epilogue
%% without adding branches to any hot return path. Returns `(host-bid . cold-map)` or nil.
xa_be_a64_find_shared_epi(Ord, Blks, Rets, Valtbl, HotBid, FirstCold, ColdM) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true ->
            Host = case (not (HotBid =:= nil orelse HotBid =:= [])) of
                true -> HotBid;
                false -> FirstCold
            end,
            Nc = al_len(ColdM),
            case ((not (Host =:= nil orelse Host =:= [])) andalso
                (((not (HotBid =:= nil orelse HotBid =:= [])) andalso (Nc >= 1)) orelse (Nc >= 2))) of
                true -> al_cons(Host, ColdM);
                false -> nil
            end;
        false ->
            Bid = al_car(Ord),
            Blk = xa_air_v_blk_at(Blks, Bid),
            Tm = xa_air_blk_term(Blk),
            case ((not (Tm =:= nil orelse Tm =:= [])) andalso (xa_be_a64_op_str(xa_air_term_op(Tm)) =:= "ret")) of
                true ->
                    Part = xa_be_a64_partition_ret_args(xa_air_term_args(Tm), Rets, Valtbl, nil, nil),
                    case (al_null(al_cdr(Part)) andalso (xa_list_len(al_car(Part)) =< 1)) of
                        true ->
                            ColdP = xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold"),
                            case al_truthy(ColdP) of
                                true ->
                                    xa_be_a64_find_shared_epi(
                                        al_cdr(Ord),
                                        Blks,
                                        Rets,
                                        Valtbl,
                                        HotBid,
                                        case (FirstCold =:= nil orelse FirstCold =:= []) of
                                            true -> Bid;
                                            false -> FirstCold
                                        end,
                                        al_put(ColdM, Bid, true)
                                    );
                                false ->
                                    xa_be_a64_find_shared_epi(
                                        al_cdr(Ord),
                                        Blks,
                                        Rets,
                                        Valtbl,
                                        case (HotBid =:= nil orelse HotBid =:= []) of
                                            true -> Bid;
                                            false -> HotBid
                                        end,
                                        FirstCold,
                                        ColdM
                                    )
                            end;
                        false -> xa_be_a64_find_shared_epi(al_cdr(Ord), Blks, Rets, Valtbl, HotBid, FirstCold, ColdM)
                    end;
                false -> xa_be_a64_find_shared_epi(al_cdr(Ord), Blks, Rets, Valtbl, HotBid, FirstCold, ColdM)
            end
    end.

%% Emit one function's prologue, entry parameter setup, lowered blocks, shared cold epilogue, and cold stubs.
xa_be_a64_emit_fn_body_ex(AirLFn, RaRes, LocMap, Vmap, Fr, Target, CloSelfVids, FnLblMap, DataMap, BlkLblMap, Bmap, UseCntM, BjoinM, EmitOrd, HasSwP, Cmod1, EvP) ->
    Fname = xa_air_fn_name(AirLFn),
    FnLbl = xa_be_a64_fn_lbl(Fname, FnLblMap),
    Fattrs = xa_air_fn_attrs(AirLFn),
    NoguardP = xa_air_v_has_attr_p(Fattrs, "noguard"),
    EntryAliases = xa_be_a64_fn_entry_aliases(Fattrs, nil),
    SplanM = xa_be_a64_save_plan_map(xa_air_ra_res_save_plan(RaRes), #{}),
    Ctx0 = al_vec([FnLblMap, DataMap, LocMap, Vmap, Fr, RaRes, BlkLblMap, Bmap, UseCntM, BjoinM, SplanM]),
    Blks = xa_air_fn_blocks(AirLFn),
    Jres = case al_truthy(HasSwP) of
        true -> xa_be_a64_collect_jtbl_blks(Blks, 0, xa_air_v_nblks(Blks), AirLFn, Ctx0, #{}, Cmod1);
        false -> al_cons(nil, Cmod1)
    end,
    Cmod2 = al_cdr(Jres),
    EpiHit = case ((not al_truthy(xa_be_a64_fr_frameless_p(Fr))) andalso al_null(xa_be_a64_fr_prof_fid(Fr))) of
        true ->
            xa_be_a64_find_shared_epi(
                EmitOrd,
                Blks,
                xa_air_fn_rets(AirLFn),
                xa_air_fn_valtbl(AirLFn),
                nil,
                nil,
                #{}
            );
        false -> nil
    end,
    EpiR = case (EpiHit =:= nil orelse EpiHit =:= []) of
        true -> al_cons(nil, Cmod2);
        false -> xa_cmod_label(".Lepi_", Cmod2)
    end,
    EpiInfo = case (EpiHit =:= nil orelse EpiHit =:= []) of
        true -> nil;
        false -> [al_car(EpiHit), al_car(EpiR), al_cdr(EpiHit)]
    end,
    NoTcP = xa_be_a64_fn_no_tc_p(AirLFn),
    Ctx = al_vec([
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
        SplanM,
        al_car(Jres),
        EpiInfo,
        Cmod1,
        NoTcP,
        EvP
    ]),
    St0 = [nil, nil, xa_dws_x64_reset(al_cdr(EpiR))],
    St1 = xa_be_a64_emit_prologue_opts(FnLbl, EntryAliases, NoguardP, Fr, St0),
    St2 = xa_be_a64_emit_entry_params_dm(AirLFn, RaRes, LocMap, Vmap, Fr, Target, CloSelfVids, DataMap, St1),
    St3 = xa_be_a64_lower_blks_loop(EmitOrd, AirLFn, Ctx, St2),
    Cold = lists:reverse(al_nth(1, St3)),
    IrList = xa_rev_prepend(
        al_nth(0, St3),
        case al_truthy(EvP) of
            true -> al_cons(['air-mark', cold], Cold);
            false -> Cold
        end
    ),
    al_cons(IrList, xa_dws_a64_save_map(al_nth(2, St3), xa_dws_x64_map(St3))).

%% Emit one function's lowered AArch64 IR using default switch and bool-join settings.
xa_be_a64_emit_fn_body(AirLFn, RaRes, LocMap, Vmap, Fr, Target, CloSelfVids, FnLblMap, DataMap, BlkLblMap, Bmap, UseCntM, EmitOrd, Cmod1) ->
    xa_be_a64_emit_fn_body_ex(
        AirLFn,
        RaRes,
        LocMap,
        Vmap,
        Fr,
        Target,
        CloSelfVids,
        FnLblMap,
        DataMap,
        BlkLblMap,
        Bmap,
        UseCntM,
        nil,
        EmitOrd,
        true,
        Cmod1,
        nil
    ).

%% Scan one AIR-L function's block terminators to check single-value return eligibility, returning `(cons ok-p tail-dep-lbls)`.
xa_be_a64_sv_scan_blks(Blks, I, N, FnLblMap, Deps) ->
    case (I >= N) of
        true -> al_cons(true, Deps);
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            Tm = xa_air_blk_term(Blk),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> xa_be_a64_sv_scan_blks(Blks, al_wrap((I + 1)), N, FnLblMap, Deps);
                false ->
                    Top = xa_be_a64_op_str(xa_air_term_op(Tm)),
                    Targs = xa_air_term_args(Tm),
                    case (Top =:= "ret") of
                        true -> case (xa_list_len(Targs) > 1) of
                            true -> [nil];
                            false -> xa_be_a64_sv_scan_blks(Blks, al_wrap((I + 1)), N, FnLblMap, Deps)
                        end;
                        false -> case ((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) of
                            true -> Flbl = xa_be_a64_fn_lbl(xa_air_v_callee_name(Targs), FnLblMap),
                            xa_be_a64_sv_scan_blks(Blks, al_wrap((I + 1)), N, FnLblMap, al_cons(Flbl, Deps));
                            false -> case (Top =:= "tailcall.rt") of
                                true -> Rnm = xa_air_v_callee_name(Targs),
                                case al_truthy(xa_be_a64_peep_rt_sv_p(Rnm)) of
                                    true -> xa_be_a64_sv_scan_blks(Blks, al_wrap((I + 1)), N, FnLblMap, Deps);
                                    false -> [nil]
                                end;
                                false -> case ((Top =:= "tailcall.clo") orelse (Top =:= "h.catch-ret")) of
                                    true -> [nil];
                                    false -> xa_be_a64_sv_scan_blks(Blks, al_wrap((I + 1)), N, FnLblMap, Deps)
                                end
                            end
                        end
                    end
            end
    end.

%% True when `blks[i..n)` contains at least one `ret` or `tailcall*` exit (excludes 0-exit noreturn functions).
% local
xa_be_a64_sv_has_exit_p(Blks, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Tm = xa_air_blk_term(xa_air_v_blk_at(Blks, I)),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> xa_be_a64_op_str(xa_air_term_op(Tm))
            end,
            case ((Top =:= "ret") orelse
                (Top =:= "tailcall") orelse
                (Top =:= "tailcall.u") orelse
                (Top =:= "tailcall.rt")) of
                true -> true;
                false -> xa_be_a64_sv_has_exit_p(Blks, al_wrap((I + 1)), N)
            end
    end.

%% Initial optimistic scan over `funcs`, returning `(cons sv-map dep-alist)` for greatest-fixpoint single-value pruning.
%% `raw-mv`, `sv-nomv*`, multi-value, `var-results`, and `noreturn`/0-exit functions never enter `sv-m`.
xa_be_a64_sv_init_loop(Funcs, FnLblMap, SvM, Deps) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> al_cons(SvM, Deps);
        false ->
            Fn = al_car(Funcs),
            Blks = xa_air_fn_blocks(Fn),
            Nb = xa_air_v_nblks(Blks),
            Attrs = xa_air_fn_attrs(Fn),
            Flbl = xa_be_a64_fn_lbl(xa_air_fn_name(Fn), FnLblMap),
            Sr = case (al_truthy(xa_air_fn_no_sv_clear_p(Fn)) orelse
                (xa_list_len(xa_air_fn_rets(Fn)) > 1) orelse
                al_truthy(xa_air_v_has_attr_p(Attrs, "var-results")) orelse
                al_truthy(xa_air_v_has_attr_p(Attrs, "noreturn")) orelse
                (not al_truthy(xa_be_a64_sv_has_exit_p(Blks, 0, Nb)))) of
                true -> [nil];
                false -> xa_be_a64_sv_scan_blks(Blks, 0, Nb, FnLblMap, nil)
            end,
            case al_truthy(al_car(Sr)) of
                true ->
                    xa_be_a64_sv_init_loop(
                        al_cdr(Funcs),
                        FnLblMap,
                        al_put(SvM, Flbl, true),
                        case al_null(al_cdr(Sr)) of
                            true -> Deps;
                            false -> al_cons(al_cons(Flbl, al_cdr(Sr)), Deps)
                        end
                    );
                false -> xa_be_a64_sv_init_loop(al_cdr(Funcs), FnLblMap, SvM, Deps)
            end
    end.

%% Check whether every tailcall dependency label in `ds` remains present in `sv-m`.
xa_be_a64_sv_deps_ok_p(Ds, SvM) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> true;
        false -> case (not maps:is_key(al_car(Ds), SvM)) of
            true -> nil;
            false -> xa_be_a64_sv_deps_ok_p(al_cdr(Ds), SvM)
        end
    end.

%% One pruning pass of greatest-fixpoint single-value analysis over `deps`, returning `(list sv-m1 next-deps changed-p)`.
xa_be_a64_sv_prune_pass(Deps, SvM, Keep, Chg) ->
    case (Deps =:= nil orelse Deps =:= []) of
        true -> [SvM, Keep, Chg];
        false ->
            Ent = al_car(Deps),
            Flbl = al_car(Ent),
            case (not maps:is_key(Flbl, SvM)) of
                true -> xa_be_a64_sv_prune_pass(al_cdr(Deps), SvM, Keep, Chg);
                false -> case al_truthy(xa_be_a64_sv_deps_ok_p(al_cdr(Ent), SvM)) of
                    true -> xa_be_a64_sv_prune_pass(al_cdr(Deps), SvM, al_cons(Ent, Keep), Chg);
                    false -> xa_be_a64_sv_prune_pass(al_cdr(Deps), maps:remove(Flbl, SvM), Keep, true)
                end
            end
    end.

%% Iterate single-value tailcall pruning to a fixed point.
xa_be_a64_sv_fixpoint(Deps, SvM) ->
    Pr = xa_be_a64_sv_prune_pass(Deps, SvM, nil, nil),
    case al_truthy(al_nth(2, Pr)) of
        true -> xa_be_a64_sv_fixpoint(al_nth(1, Pr), al_nth(0, Pr));
        false -> al_nth(0, Pr)
    end.

%% Compute the exact set of module function labels guaranteed to return with `[x28 + 224] == 0`.
xa_be_a64_compute_sv_lbls(Funcs, FnLblMap) ->
    Ir = xa_be_a64_sv_init_loop(Funcs, FnLblMap, #{}, nil),
    case al_null(al_cdr(Ir)) of
        true -> al_car(Ir);
        false -> xa_be_a64_sv_fixpoint(al_cdr(Ir), al_car(Ir))
    end.

%% Zero-alloc prescan checking whether `xs` contains any fallthrough `(b L); (lbl L)` or adjacent same-reg reload.
% local
xa_be_a64_peep_has_final_reload_p(Xs, SafeSlotMin, Prev) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= b) andalso
                al_pairp(al_cdr(Xs)) andalso
                (al_car(al_car(al_cdr(Xs))) =:= lbl) andalso
                (al_car(al_cdr(Ins)) =:= al_car(al_cdr(al_car(al_cdr(Xs)))))) of
                true -> true;
                false -> case ((SafeSlotMin < -8) andalso
                    (Op =:= 'ldur-x') andalso
                    (al_nth(2, Ins) =:= 29) andalso
                    (al_car(al_cdr(Ins)) < 29) andalso
                    (al_nth(3, Ins) < -8) andalso
                    (al_nth(3, Ins) >= SafeSlotMin) andalso
                    (not (Prev =:= nil orelse Prev =:= [])) andalso
                    al_truthy(case al_car(Prev) of
                        'stur-x' -> (al_cdr(Prev) =:= al_cdr(Ins));
                        'stp-off' -> case (al_nth(3, Prev) =:= 29) of
                            true ->
                                begin
                                    Off = al_wrap((al_nth(4, Prev) * 8)),
                                    Rt = al_car(al_cdr(Ins)),
                                    (((al_nth(3, Ins) =:= Off) andalso (al_car(al_cdr(Prev)) =:= Rt)) orelse
                                        ((al_nth(3, Ins) =:= al_wrap((Off + 8))) andalso (al_nth(2, Prev) =:= Rt)))
                                end;
                            false -> nil
                        end;
                        _ -> nil
                    end)) of
                    true -> true;
                    false -> xa_be_a64_peep_has_final_reload_p(al_cdr(Xs), SafeSlotMin, Ins)
                end
            end
    end.

%% Scan IR once to gather saturated label reference counts, non-fallthrough local labels, and whether any sinkable `mov-rr` exists.
% local
xa_be_a64_scm_scan(Xs, PrevTerm, RefM, NfM, HasCand) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [RefM, NfM, HasCand];
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case Op of
                lbl -> L = al_car(al_cdr(Ins)),
                Nf1 = case (al_truthy(PrevTerm) andalso al_truthy(xa_be_a64_peep_local_lbl_p(L))) of
                    true -> al_put(NfM, L, true);
                    false -> NfM
                end,
                xa_be_a64_scm_scan(al_cdr(Xs), nil, RefM, Nf1, HasCand);
                AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far' -> xa_be_a64_scm_scan(
                    al_cdr(Xs),
                    true,
                    xa_be_a64_peep_bump_ref(RefM, al_car(al_cdr(Ins))),
                    NfM,
                    HasCand
                );
                AlCase_2 when AlCase_2 =:= br; AlCase_2 =:= ret; AlCase_2 =:= brk -> xa_be_a64_scm_scan(al_cdr(Xs), true, RefM, NfM, HasCand);
                AlCase_3 when AlCase_3 =:= 'u64-lbl'; AlCase_3 =:= addr -> xa_be_a64_scm_scan(
                    al_cdr(Xs),
                    nil,
                    xa_be_a64_peep_bump_ref(RefM, al_car(al_cdr(Ins))),
                    NfM,
                    HasCand
                );
                AlCase_4 when AlCase_4 =:= bcond; AlCase_4 =:= 'bcond-far'; AlCase_4 =:= cbz; AlCase_4 =:= 'cbz-far'; AlCase_4 =:= cbnz; AlCase_4 =:= 'cbnz-far'; AlCase_4 =:= 'adr-lbl'; AlCase_4 =:= 'adr-lbl-add'; AlCase_4 =:= 'adr-ldr-x' -> xa_be_a64_scm_scan(al_cdr(Xs), nil, xa_be_a64_peep_bump_ref(RefM, al_nth(2, Ins)), NfM, HasCand);
                AlCase_5 when AlCase_5 =:= tbz; AlCase_5 =:= 'tbz-far'; AlCase_5 =:= tbnz; AlCase_5 =:= 'tbnz-far'; AlCase_5 =:= 'adr-str-x' -> xa_be_a64_scm_scan(al_cdr(Xs), nil, xa_be_a64_peep_bump_ref(RefM, al_nth(3, Ins)), NfM, HasCand);
                'mov-rr' -> D = al_car(al_cdr(Ins)),
                S = al_nth(2, Ins),
                Ok = case HasCand of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        ((D >= 0) andalso
                            (D =< 28) andalso
                            (S >= 0) andalso
                            (S =< 28) andalso
                            (not (D =:= S)) andalso
                            (not (D =:= 16)) andalso
                            (not (D =:= 17)) andalso
                            (not (S =:= 16)) andalso
                            (not (S =:= 17)))
                end,
                xa_be_a64_scm_scan(al_cdr(Xs), nil, RefM, NfM, Ok);
                _ -> xa_be_a64_scm_scan(al_cdr(Xs), nil, RefM, NfM, HasCand)
            end
    end.

%% Prove GPR bit `dbit` is unconditionally overwritten before any read within `fuel` straight-line fallthrough ops.
% local
xa_be_a64_scm_dead_ft_p(Xs, Dbit, Fuel) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case Op of
                AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= bcond; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= cbz; AlCase_1 =:= cbnz; AlCase_1 =:= 'cbz-far'; AlCase_1 =:= 'cbnz-far'; AlCase_1 =:= tbz; AlCase_1 =:= tbnz; AlCase_1 =:= 'tbz-far'; AlCase_1 =:= 'tbnz-far'; AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= br; AlCase_1 =:= ret; AlCase_1 =:= svc; AlCase_1 =:= brk -> nil;
                _ -> Ud = xa_be_a64_peep_live_ud(Ins, 0, 0, nil),
                Use = (Ud band 536870911),
                Def = (Ud bsr 29),
                case (not ((Use band Dbit) =:= 0)) of
                    true -> nil;
                    false -> case (not ((Def band Dbit) =:= 0)) of
                        true -> true;
                        false -> xa_be_a64_scm_dead_ft_p(al_cdr(Xs), Dbit, al_wrap((Fuel - 1)))
                    end
                end
            end
    end.

%% Match `(mov-rr d s)` followed by 0..4 non-conflicting ops and a conditional branch to a single-pred non-fallthrough label
%% where `d` is killed on the fallthrough path; returns the target label or nil.
% local
xa_be_a64_scm_match(Xs, D, Dbit, Sbit, RefM, NfM, InsM, Fuel) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel < 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case Op of
                AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= br; AlCase_1 =:= ret; AlCase_1 =:= svc; AlCase_1 =:= brk -> nil;
                AlCase_2 when AlCase_2 =:= bcond; AlCase_2 =:= 'bcond-far'; AlCase_2 =:= cbz; AlCase_2 =:= 'cbz-far'; AlCase_2 =:= cbnz; AlCase_2 =:= 'cbnz-far'; AlCase_2 =:= tbz; AlCase_2 =:= 'tbz-far'; AlCase_2 =:= tbnz; AlCase_2 =:= 'tbnz-far' -> IsTb = ((Op =:= tbz) orelse (Op =:= 'tbz-far') orelse (Op =:= tbnz) orelse (Op =:= 'tbnz-far')),
                IsBc = ((Op =:= bcond) orelse (Op =:= 'bcond-far')),
                Tgt = case al_truthy(IsTb) of
                    true -> al_nth(3, Ins);
                    false -> al_nth(2, Ins)
                end,
                case ((al_truthy(IsBc) orelse (not (al_car(al_cdr(Ins)) =:= D))) andalso
                    al_truthy(xa_be_a64_peep_local_lbl_p(Tgt)) andalso
                    (maps:get(Tgt, RefM, nil) =:= 1) andalso
                    maps:is_key(Tgt, NfM) andalso
                    (not maps:is_key(Tgt, InsM)) andalso
                    al_truthy(xa_be_a64_scm_dead_ft_p(al_cdr(Xs), Dbit, 5))) of
                    true -> Tgt;
                    false -> nil
                end;
                _ -> case (Fuel =:= 0) of
                    true -> nil;
                    false ->
                        Ud = xa_be_a64_peep_live_ud(Ins, 0, 0, nil),
                        Use = (Ud band 536870911),
                        Def = (Ud bsr 29),
                        case ((((Use bor Def) band Dbit) =:= 0) andalso ((Def band Sbit) =:= 0)) of
                            true -> xa_be_a64_scm_match(al_cdr(Xs), D, Dbit, Sbit, RefM, NfM, InsM, al_wrap((Fuel - 1)));
                            false -> nil
                        end
                end
            end
    end.

%% Collect `(drop-m . ins-m)` maps of hot-path `mov-rr` instructions safe to sink into single-pred cold targets.
% local
xa_be_a64_scm_collect(Xs, Idx, RefM, NfM, DropM, InsM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(DropM, InsM);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= 'mov-rr') of
                true ->
                    D = al_car(al_cdr(Ins)),
                    S = al_nth(2, Ins),
                    case ((D >= 0) andalso
                        (D =< 28) andalso
                        (S >= 0) andalso
                        (S =< 28) andalso
                        (not (D =:= S)) andalso
                        (not (D =:= 16)) andalso
                        (not (D =:= 17)) andalso
                        (not (S =:= 16)) andalso
                        (not (S =:= 17))) of
                        true ->
                            Tgt = xa_be_a64_scm_match(
                                al_cdr(Xs),
                                D,
                                xa_be_a64_peep_gbit(D),
                                xa_be_a64_peep_gbit(S),
                                RefM,
                                NfM,
                                InsM,
                                4
                            ),
                            case (Tgt =:= nil orelse Tgt =:= []) of
                                true -> xa_be_a64_scm_collect(al_cdr(Xs), al_wrap((Idx + 1)), RefM, NfM, DropM, InsM);
                                false ->
                                    xa_be_a64_scm_collect(
                                        al_cdr(Xs),
                                        al_wrap((Idx + 1)),
                                        RefM,
                                        NfM,
                                        al_put(DropM, Idx, true),
                                        al_put(InsM, Tgt, Ins)
                                    )
                            end;
                        false -> xa_be_a64_scm_collect(al_cdr(Xs), al_wrap((Idx + 1)), RefM, NfM, DropM, InsM)
                    end;
                false -> xa_be_a64_scm_collect(al_cdr(Xs), al_wrap((Idx + 1)), RefM, NfM, DropM, InsM)
            end
    end.

%% Rewrite `xs` by dropping sunk `mov-rr` instructions at their original indices and inserting them at their target labels.
% local
xa_be_a64_scm_apply(Xs, Idx, DropM, InsM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            case maps:is_key(Idx, DropM) of
                true -> xa_be_a64_scm_apply(al_cdr(Xs), al_wrap((Idx + 1)), DropM, InsM, Acc);
                false -> case ((al_car(Ins) =:= lbl) andalso maps:is_key(al_car(al_cdr(Ins)), InsM)) of
                    true -> xa_be_a64_scm_apply(
                        al_cdr(Xs),
                        al_wrap((Idx + 1)),
                        DropM,
                        InsM,
                        [maps:get(al_car(al_cdr(Ins)), InsM, nil) | al_cons(Ins, Acc)]
                    );
                    false -> xa_be_a64_scm_apply(al_cdr(Xs), al_wrap((Idx + 1)), DropM, InsM, al_cons(Ins, Acc))
                end
            end
    end.

%% Zero-alloc lookahead checking whether a `mov-rr d s` is followed within 0..4 ops by a local conditional branch
%% whose fallthrough kills `d`.
% local
xa_be_a64_scm_quick_hit_p(Xs, D, Dbit, Sbit, Fuel) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel < 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case Op of
                AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= br; AlCase_1 =:= ret; AlCase_1 =:= svc; AlCase_1 =:= brk -> nil;
                AlCase_2 when AlCase_2 =:= bcond; AlCase_2 =:= 'bcond-far'; AlCase_2 =:= cbz; AlCase_2 =:= 'cbz-far'; AlCase_2 =:= cbnz; AlCase_2 =:= 'cbnz-far'; AlCase_2 =:= tbz; AlCase_2 =:= 'tbz-far'; AlCase_2 =:= tbnz; AlCase_2 =:= 'tbnz-far' -> IsTb = ((Op =:= tbz) orelse (Op =:= 'tbz-far') orelse (Op =:= tbnz) orelse (Op =:= 'tbnz-far')),
                IsBc = ((Op =:= bcond) orelse (Op =:= 'bcond-far')),
                Tgt = case al_truthy(IsTb) of
                    true -> al_nth(3, Ins);
                    false -> al_nth(2, Ins)
                end,
                case (al_truthy(IsBc) orelse (not (al_car(al_cdr(Ins)) =:= D))) of
                    true ->
                        case al_truthy(xa_be_a64_peep_local_lbl_p(Tgt)) of
                            true ->
                                xa_be_a64_scm_dead_ft_p(al_cdr(Xs), Dbit, 5);
                            false -> nil
                        end;
                    false -> nil
                end;
                _ -> case (Fuel =:= 0) of
                    true -> nil;
                    false ->
                        Ud = xa_be_a64_peep_live_ud(Ins, 0, 0, nil),
                        Use = (Ud band 536870911),
                        Def = (Ud bsr 29),
                        case ((((Use bor Def) band Dbit) =:= 0) andalso ((Def band Sbit) =:= 0)) of
                            true -> xa_be_a64_scm_quick_hit_p(al_cdr(Xs), D, Dbit, Sbit, al_wrap((Fuel - 1)));
                            false -> nil
                        end
                end
            end
    end.

%% Zero-alloc prescan checking whether `ir` has any potential cold-branch `mov-rr` candidate before building label maps.
% local
xa_be_a64_scm_quick_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            case ((al_car(Ins) =:= 'mov-rr') andalso
                al_truthy(begin
                    D = al_car(al_cdr(Ins)),
                    S = al_nth(2, Ins),
                    case (D >= 0) of
                        true ->
                            case (D =< 28) of
                                true ->
                                    case (S >= 0) of
                                        true ->
                                            case (S =< 28) of
                                                true ->
                                                    case (not (D =:= S)) of
                                                        true ->
                                                            case (not (D =:= 16)) of
                                                                true ->
                                                                    case (not (D =:= 17)) of
                                                                        true ->
                                                                            case (not (S =:= 16)) of
                                                                                true ->
                                                                                    case (not (S =:= 17)) of
                                                                                        true ->
                                                                                            xa_be_a64_scm_quick_hit_p(al_cdr(Xs), D, xa_be_a64_peep_gbit(D), xa_be_a64_peep_gbit(S), 4);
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
                true -> true;
                false -> xa_be_a64_scm_quick_p(al_cdr(Xs))
            end
    end.

%% Sink hot-path `mov-rr` instructions across 0..4 non-conflicting ops and a conditional branch into single-predecessor
%% non-fallthrough target blocks whenever the destination register is killed on the fallthrough path.
xa_be_a64_peep_sink_cold_mov(Ir) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse (not al_truthy(xa_be_a64_scm_quick_p(Ir)))) of
        true -> Ir;
        false ->
            Sc = xa_be_a64_scm_scan(Ir, nil, #{}, #{}, nil),
            RefM = al_nth(0, Sc),
            NfM = al_nth(1, Sc),
            HasCand = al_nth(2, Sc),
            case ((not al_truthy(HasCand)) orelse (al_len(NfM) =:= 0)) of
                true -> Ir;
                false ->
                    Cm = xa_be_a64_scm_collect(Ir, 0, RefM, NfM, #{}, #{}),
                    case (al_len(al_car(Cm)) =:= 0) of
                        true -> Ir;
                        false -> xa_be_a64_scm_apply(Ir, 0, al_car(Cm), al_cdr(Cm), nil)
                    end
            end
    end.

%% Drop unreachable dead `(b L)` (and its preceding unreferenced local labels) after an unconditional control transfer.
% local
xa_be_a64_peep_drop_dead_jmps(Xs, RefM, Dead, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= lbl) of
                true -> L = al_car(al_cdr(Ins)),
                case (al_truthy(xa_be_a64_peep_local_lbl_p(L)) andalso (not maps:is_key(L, RefM))) of
                    true -> xa_be_a64_peep_drop_dead_jmps(al_cdr(Xs), RefM, Dead, Acc);
                    false -> xa_be_a64_peep_drop_dead_jmps(al_cdr(Xs), RefM, nil, al_cons(Ins, Acc))
                end;
                false -> case (al_truthy(Dead) andalso (Op =:= b)) of
                    true -> xa_be_a64_peep_drop_dead_jmps(al_cdr(Xs), RefM, true, Acc);
                    false -> case ((Op =:= b) orelse (Op =:= 'b-far') orelse (Op =:= br) orelse (Op =:= ret) orelse (Op =:= brk)) of
                        true -> xa_be_a64_peep_drop_dead_jmps(al_cdr(Xs), RefM, true, al_cons(Ins, Acc));
                        false -> xa_be_a64_peep_drop_dead_jmps(al_cdr(Xs), RefM, nil, al_cons(Ins, Acc))
                    end
                end
            end
    end.

%% Fast single-purpose scan collecting only local `L: b M` mappings (zero `cond-m` map allocation) and fallthrough `b L`.
% local
xa_be_a64_peep_build_jmp_only(Xs, JmpM, HasFt) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(JmpM, HasFt);
        false ->
            Ins = al_car(Xs),
            R1 = al_cdr(Xs),
            Op = al_car(Ins),
            case ((Op =:= lbl) andalso al_truthy(xa_be_a64_peep_local_lbl_p(al_car(al_cdr(Ins))))) of
                true -> L = al_car(al_cdr(Ins)),
                Tl = xa_be_a64_peep_first_nonlbl_tail(R1),
                Nxt = case (Tl =:= nil orelse Tl =:= []) of
                    true -> nil;
                    false -> al_car(Tl)
                end,
                case ((not (Nxt =:= nil orelse Nxt =:= [])) andalso
                    (al_car(Nxt) =:= b) andalso
                    al_truthy(xa_be_a64_peep_local_lbl_p(al_car(al_cdr(Nxt)))) andalso
                    (not (al_car(al_cdr(Nxt)) =:= L))) of
                    true -> xa_be_a64_peep_build_jmp_only(R1, al_put(JmpM, L, al_car(al_cdr(Nxt))), HasFt);
                    false -> xa_be_a64_peep_build_jmp_only(R1, JmpM, HasFt)
                end;
                false -> case ((not al_truthy(HasFt)) andalso
                    (Op =:= b) andalso
                    al_truthy(xa_be_a64_peep_leading_lbl_p(R1, al_car(al_cdr(Ins))))) of
                    true -> xa_be_a64_peep_build_jmp_only(R1, JmpM, true);
                    false -> xa_be_a64_peep_build_jmp_only(R1, JmpM, HasFt)
                end
            end
    end.

%% Fast late jump-threading pass after shrink-wrap/DCE: threads local `L: b M` chains (preserving `bp-lbls`) and drops orphaned `b M`.
% local
xa_be_a64_peep_thread_jmps_late(IrList, BpLbls) ->
    R = xa_be_a64_peep_build_jmp_only(IrList, #{}, nil),
    Jm = xa_be_a64_peep_drop_keys(al_car(R), BpLbls),
    HasJm = (al_len(Jm) > 0),
    case (not (al_truthy(HasJm) orelse al_truthy(al_cdr(R)))) of
        true -> IrList;
        false ->
            Rw = xa_be_a64_peep_rewrite_jmps_ex(
                IrList,
                case al_truthy(HasJm) of
                    true -> Jm;
                    false -> nil
                end,
                nil,
                nil
            ),
            Refs = case al_truthy(HasJm) of
                true -> xa_be_a64_peep_count_refs(Rw, #{});
                false -> nil
            end,
            case (Refs =:= nil orelse Refs =:= []) of
                true -> Rw;
                false -> xa_be_a64_peep_drop_dead_jmps(Rw, Refs, nil, nil)
            end
    end.

%% Drop an adjacent same-register reload of a private frame slot or a fallthrough `(b L); (lbl L)` after late passes.
%% Keep the store (including GC roots), and never cross a label, call, or other instruction.
xa_be_a64_peep_final_reloads(Xs, SafeSlotMin, Acc) ->
    case ((Acc =:= nil orelse Acc =:= []) andalso
        (not al_truthy(xa_be_a64_peep_has_final_reload_p(Xs, SafeSlotMin, nil)))) of
        true -> Xs;
        false -> xa_be_a64_peep_final_reloads_loop(Xs, SafeSlotMin, Acc)
    end.

%% Rewriting loop for `xa-be-a64-peep-final-reloads` invoked only when at least one reload or fallthrough jump exists.
% local
xa_be_a64_peep_final_reloads_loop(Xs, SafeSlotMin, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Previous = case (Acc =:= nil orelse Acc =:= []) of
                true -> nil;
                false -> al_car(Acc)
            end,
            case ((al_car(Ins) =:= b) andalso
                al_pairp(al_cdr(Xs)) andalso
                (al_car(al_car(al_cdr(Xs))) =:= lbl) andalso
                (al_car(al_cdr(Ins)) =:= al_car(al_cdr(al_car(al_cdr(Xs)))))) of
                true -> xa_be_a64_peep_final_reloads_loop(al_cdr(Xs), SafeSlotMin, Acc);
                false -> case ((SafeSlotMin < -8) andalso
                    (al_car(Ins) =:= 'ldur-x') andalso
                    (al_nth(2, Ins) =:= 29) andalso
                    (al_car(al_cdr(Ins)) < 29) andalso
                    (al_nth(3, Ins) < -8) andalso
                    (al_nth(3, Ins) >= SafeSlotMin) andalso
                    (not (Previous =:= nil orelse Previous =:= [])) andalso
                    al_truthy(case al_car(Previous) of
                        'stur-x' -> (al_cdr(Previous) =:= al_cdr(Ins));
                        'stp-off' -> case (al_nth(3, Previous) =:= 29) of
                            true ->
                                begin
                                    Off = al_wrap((al_nth(4, Previous) * 8)),
                                    Rt = al_car(al_cdr(Ins)),
                                    (((al_nth(3, Ins) =:= Off) andalso (al_car(al_cdr(Previous)) =:= Rt)) orelse
                                        ((al_nth(3, Ins) =:= al_wrap((Off + 8))) andalso (al_nth(2, Previous) =:= Rt)))
                                end;
                            false -> nil
                        end;
                        _ -> nil
                    end)) of
                    true -> xa_be_a64_peep_final_reloads_loop(al_cdr(Xs), SafeSlotMin, Acc);
                    false -> xa_be_a64_peep_final_reloads_loop(al_cdr(Xs), SafeSlotMin, al_cons(Ins, Acc))
                end
            end
    end.

%% Check whether one block contains any volatile memory op (`l.load.vol` or `l.store.vol`).
% local
xa_be_a64_blk_has_vol_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            Op = xa_air_inst_op(xa_air_v_inst_at(Insts, I)),
            ((Op =:= 'l.load.vol') orelse
                (Op =:= "l.load.vol") orelse
                (Op =:= 'l.store.vol') orelse
                (Op =:= "l.store.vol"))
        end) of
            true -> true;
            false -> xa_be_a64_blk_has_vol_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% Check whether any block in `blks` contains a volatile load or store, so post-peephole LDP/STP pairing stays frame-only.
% local
xa_be_a64_fn_has_vol_p(Blks, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blks, I)),
            case al_truthy(xa_be_a64_blk_has_vol_p(Insts, 0, xa_air_v_ninsts(Insts))) of
                true -> true;
                false -> xa_be_a64_fn_has_vol_p(Blks, al_wrap((I + 1)), N)
            end
    end.

%% Bit `(1 << r)` for allocatable caller-saved AArch64 GPRs `x0..x15`, or 0 for callee-saved/reserved registers.
% local
xa_be_a64_ipra_rbit(R) ->
    case (is_number(R) andalso (not is_float(R)) andalso (R >= 0) andalso (R < 16)) of
        true -> al_wrap((1 bsl (R band 63)));
        false -> 0
    end.

%% String labels defined in one AArch64 function IR list (its entry label and aliases).
% local
xa_be_a64_ipra_own_lbls(Ir, M) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> M;
        false -> case ((al_car(al_car(Ir)) =:= lbl) andalso is_list(al_nth(1, al_car(Ir)))) of
            true -> xa_be_a64_ipra_own_lbls(al_cdr(Ir), al_put(M, al_nth(1, al_car(Ir)), true));
            false -> xa_be_a64_ipra_own_lbls(al_cdr(Ir), M)
        end
    end.

%% Map every string label defined in `ir` to `mask`.
% local
xa_be_a64_ipra_put_lbls(Ir, Mask, M) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> M;
        false -> case ((al_car(al_car(Ir)) =:= lbl) andalso is_list(al_nth(1, al_car(Ir)))) of
            true -> xa_be_a64_ipra_put_lbls(al_cdr(Ir), Mask, al_put(M, al_nth(1, al_car(Ir)), Mask));
            false -> xa_be_a64_ipra_put_lbls(al_cdr(Ir), Mask, M)
        end
    end.

%% Caller-saved GPR clobber mask contributed by one AArch64 instruction, or -1 if outside the audited integer set.
% local
xa_be_a64_ipra_ins_mask(Ins, Own, LblM) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= align8; AlCase_1 =:= align16; AlCase_1 =:= align32; AlCase_1 =:= nop; AlCase_1 =:= ret; AlCase_1 =:= brk; AlCase_1 =:= 'dmb-ish'; AlCase_1 =:= 'dmb-ishld'; AlCase_1 =:= 'dmb-osh'; AlCase_1 =:= 'dmb-oshld'; AlCase_1 =:= 'dsb-ish'; AlCase_1 =:= 'dsb-ishst'; AlCase_1 =:= 'dsb-sy'; AlCase_1 =:= isb; AlCase_1 =:= wfi; AlCase_1 =:= yield; AlCase_1 =:= clrex; AlCase_1 =:= 'cmp-r'; AlCase_1 =:= 'cmp-sp'; AlCase_1 =:= 'cmp-r-asr63'; AlCase_1 =:= 'cmp-r-lsl'; AlCase_1 =:= 'cmp-r-lsr'; AlCase_1 =:= 'cmp-r-asr'; AlCase_1 =:= 'cmp-i'; AlCase_1 =:= 'cmp-i12'; AlCase_1 =:= 'cmn-i'; AlCase_1 =:= 'cmn-i12'; AlCase_1 =:= 'ccmp-i'; AlCase_1 =:= 'tst-r'; AlCase_1 =:= 'tst-r-lsl'; AlCase_1 =:= 'tst-r-lsr'; AlCase_1 =:= 'tst-r-asr'; AlCase_1 =:= 'tst-bm'; AlCase_1 =:= 'tst-bm0'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-w'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'str-h'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'str-b'; AlCase_1 =:= 'stur-b'; AlCase_1 =:= 'str-rx'; AlCase_1 =:= 'str-rw'; AlCase_1 =:= 'str-rh'; AlCase_1 =:= 'str-rb'; AlCase_1 =:= 'stlr-x'; AlCase_1 =:= 'stlr-w'; AlCase_1 =:= 'stlr-h'; AlCase_1 =:= 'stlr-b'; AlCase_1 =:= 'stp-off' -> 0;
        'stp-pre' -> case (al_nth(3, Ins) =:= 31) of
            true -> 0;
            false -> -1
        end;
        AlCase_2 when AlCase_2 =:= b; AlCase_2 =:= bl -> xa_be_x64_ipra_tgt_mask(al_car(al_cdr(Ins)), Own, LblM);
        AlCase_3 when AlCase_3 =:= bcond; AlCase_3 =:= 'bcond-far'; AlCase_3 =:= cbz; AlCase_3 =:= 'cbz-far'; AlCase_3 =:= cbnz; AlCase_3 =:= 'cbnz-far' -> xa_be_x64_ipra_tgt_mask(al_nth(2, Ins), Own, LblM);
        AlCase_4 when AlCase_4 =:= tbz; AlCase_4 =:= 'tbz-far'; AlCase_4 =:= tbnz; AlCase_4 =:= 'tbnz-far' -> xa_be_x64_ipra_tgt_mask(al_nth(3, Ins), Own, LblM);
        'ldp-off' -> (xa_be_a64_ipra_rbit(al_nth(1, Ins)) bor xa_be_a64_ipra_rbit(al_nth(2, Ins)));
        'ldp-post' -> case (al_nth(3, Ins) =:= 31) of
            true -> (xa_be_a64_ipra_rbit(al_nth(1, Ins)) bor xa_be_a64_ipra_rbit(al_nth(2, Ins)));
            false -> -1
        end;
        AlCase_5 when AlCase_5 =:= 'mov-rr'; AlCase_5 =:= movz; AlCase_5 =:= movn; AlCase_5 =:= movk; AlCase_5 =:= 'neg-r'; AlCase_5 =:= 'mvn-r'; AlCase_5 =:= 'add-i'; AlCase_5 =:= 'sub-i'; AlCase_5 =:= 'add-i12'; AlCase_5 =:= 'sub-i12'; AlCase_5 =:= 'adds-i'; AlCase_5 =:= 'subs-i'; AlCase_5 =:= 'adds-i12'; AlCase_5 =:= 'subs-i12'; AlCase_5 =:= 'add-r'; AlCase_5 =:= 'sub-r'; AlCase_5 =:= 'adds-r'; AlCase_5 =:= 'subs-r'; AlCase_5 =:= 'add-ext'; AlCase_5 =:= 'sub-ext'; AlCase_5 =:= 'add-r-lsl'; AlCase_5 =:= 'add-r-lsr'; AlCase_5 =:= 'add-r-asr'; AlCase_5 =:= 'sub-r-lsl'; AlCase_5 =:= 'sub-r-lsr'; AlCase_5 =:= 'sub-r-asr'; AlCase_5 =:= 'and-r'; AlCase_5 =:= 'bic-r'; AlCase_5 =:= 'orr-r'; AlCase_5 =:= 'eor-r'; AlCase_5 =:= 'orn-r'; AlCase_5 =:= 'and-r-lsl'; AlCase_5 =:= 'and-r-lsr'; AlCase_5 =:= 'and-r-asr'; AlCase_5 =:= 'orr-r-lsl'; AlCase_5 =:= 'orr-r-lsr'; AlCase_5 =:= 'orr-r-asr'; AlCase_5 =:= 'eor-r-lsl'; AlCase_5 =:= 'eor-r-lsr'; AlCase_5 =:= 'eor-r-asr'; AlCase_5 =:= 'and-bm'; AlCase_5 =:= 'and-bm0'; AlCase_5 =:= 'orr-bm'; AlCase_5 =:= 'orr-bm0'; AlCase_5 =:= 'eor-bm'; AlCase_5 =:= 'eor-bm0'; AlCase_5 =:= mul; AlCase_5 =:= smulh; AlCase_5 =:= umulh; AlCase_5 =:= madd; AlCase_5 =:= msub; AlCase_5 =:= sdiv; AlCase_5 =:= udiv; AlCase_5 =:= udiv32; AlCase_5 =:= lslv; AlCase_5 =:= lsrv; AlCase_5 =:= asrv; AlCase_5 =:= rorv; AlCase_5 =:= rorv32; AlCase_5 =:= 'ror-i32'; AlCase_5 =:= 'ror-i64'; AlCase_5 =:= ubfm; AlCase_5 =:= sbfm; AlCase_5 =:= rbit; AlCase_5 =:= clz; AlCase_5 =:= rev; AlCase_5 =:= rev32; AlCase_5 =:= cset; AlCase_5 =:= csel; AlCase_5 =:= csinc; AlCase_5 =:= csinv; AlCase_5 =:= csneg; AlCase_5 =:= 'adr-lbl'; AlCase_5 =:= 'adr-lbl-add'; AlCase_5 =:= 'adr-ldr-x'; AlCase_5 =:= 'mrs-cntvct'; AlCase_5 =:= 'ldr-x'; AlCase_5 =:= 'ldur-x'; AlCase_5 =:= 'ldr-w'; AlCase_5 =:= 'ldur-w'; AlCase_5 =:= 'ldrsw-x'; AlCase_5 =:= 'ldursw-x'; AlCase_5 =:= 'ldr-h'; AlCase_5 =:= 'ldur-h'; AlCase_5 =:= 'ldrsh-x'; AlCase_5 =:= 'ldursh-x'; AlCase_5 =:= 'ldr-b'; AlCase_5 =:= 'ldur-b'; AlCase_5 =:= 'ldrsb-x'; AlCase_5 =:= 'ldursb-x'; AlCase_5 =:= 'ldr-rx'; AlCase_5 =:= 'ldr-rw'; AlCase_5 =:= 'ldrsw-rx'; AlCase_5 =:= 'ldr-rh'; AlCase_5 =:= 'ldrsh-rx'; AlCase_5 =:= 'ldr-rb'; AlCase_5 =:= 'ldrsb-rx'; AlCase_5 =:= 'ldar-x'; AlCase_5 =:= 'ldar-w'; AlCase_5 =:= 'ldar-h'; AlCase_5 =:= 'ldar-b'; AlCase_5 =:= 'ldaxr-x'; AlCase_5 =:= 'ldaxr-w'; AlCase_5 =:= 'ldaxr-h'; AlCase_5 =:= 'ldaxr-b'; AlCase_5 =:= 'stlxr-x'; AlCase_5 =:= 'stlxr-w'; AlCase_5 =:= 'stlxr-h'; AlCase_5 =:= 'stlxr-b'; AlCase_5 =:= 'casal-x'; AlCase_5 =:= 'casal-w'; AlCase_5 =:= 'casal-h'; AlCase_5 =:= 'casal-b' -> xa_be_a64_ipra_rbit(al_nth(1, Ins));
        AlCase_6 when AlCase_6 =:= 'adr-str-x'; AlCase_6 =:= 'ldaddal-x'; AlCase_6 =:= 'ldaddal-w'; AlCase_6 =:= 'ldaddal-h'; AlCase_6 =:= 'ldaddal-b'; AlCase_6 =:= 'swpal-x'; AlCase_6 =:= 'swpal-w'; AlCase_6 =:= 'swpal-h'; AlCase_6 =:= 'swpal-b'; AlCase_6 =:= 'ldsetal-x'; AlCase_6 =:= 'ldsetal-w'; AlCase_6 =:= 'ldclral-x'; AlCase_6 =:= 'ldclral-w' -> xa_be_a64_ipra_rbit(al_nth(2, Ins));
        _ -> -1
    end.

%% Union of caller-saved `x0..x15` clobber bits across `ir`, or -1 if any instruction is outside the audited set.
% local
xa_be_a64_ipra_ir_mask(Ir, Own, LblM, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> (Acc band 65535);
        false ->
            M = xa_be_a64_ipra_ins_mask(al_car(Ir), Own, LblM),
            case (M < 0) of
                true -> -1;
                false -> xa_be_a64_ipra_ir_mask(al_cdr(Ir), Own, LblM, (Acc bor M))
            end
    end.

%% True when instruction slice i..n-1 of one AIR block has no calls, safepoints, or GC ops (true leaf check).
% local
xa_be_a64_ipra_insts_nogc_p(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Attrs = xa_air_inst_attrs(Ins),
            case (al_truthy(xa_air_v_has_attr_p(Attrs, "safepoint")) orelse
                (Op =:= "l.gc.check") orelse
                (Op =:= "l.store.wb") orelse
                (Op =:= "h.case") orelse
                (Op =:= "h.catch.enter") orelse
                (Op =:= "call") orelse
                (Op =:= "call.u") orelse
                (Op =:= "call.ind") orelse
                (Op =:= "call.rt") orelse
                (Op =:= "call.clo") orelse
                ((al_len(Op) >= 7) andalso al_truthy(string_eq_at(Op, 0, "h.alloc")))) of
                true -> nil;
                false -> xa_be_a64_ipra_insts_nogc_p(Insts, al_wrap((I + 1)), N)
            end
    end.

%% True when every block in `blks` has no calls, tailcalls, safepoints, or GC ops (transitively GC-free leaf).
% local
xa_be_a64_ipra_blks_nogc_p(Blks, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            Insts = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            case ((not (Top =:= "tailcall")) andalso
                (not (Top =:= "tailcall.u")) andalso
                (not (Top =:= "tailcall.rt")) andalso
                (not (Top =:= "tailcall.clo")) andalso
                (not (Top =:= "h.catch-ret")) andalso
                al_truthy(xa_be_a64_ipra_insts_nogc_p(Insts, 0, xa_air_v_ninsts(Insts)))) of
                true -> xa_be_a64_ipra_blks_nogc_p(Blks, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% Collect eligible GC-free `no-tc` integer/pointer leaf names in `funcs`.
% local
xa_be_a64_ipra_leaf_set(Funcs, M) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> M;
        false -> case al_truthy(begin
            Fn = al_car(Funcs),
            case al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "no-tc")) of
                true ->
                    case al_truthy(xa_be_x64_ipra_int_params_p(xa_air_fn_params(Fn))) of
                        true ->
                            case al_truthy(xa_be_x64_ipra_int_tys_p(xa_air_fn_rets(Fn))) of
                                true ->
                                    begin
                                        Blks = xa_air_fn_blocks(Fn),
                                        xa_be_a64_ipra_blks_nogc_p(Blks, 0, xa_air_v_nblks(Blks))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> xa_be_a64_ipra_leaf_set(al_cdr(Funcs), al_put(M, xa_air_fn_name(al_car(Funcs)), true));
            false -> xa_be_a64_ipra_leaf_set(al_cdr(Funcs), M)
        end
    end.

%% Initialize module IPRA state `(vec leaf-m fn-mask-m lbl-mask-m called-m)` for AArch64 `no-tc` modules, or nil.
% local
xa_be_a64_ipra_init(Funcs) ->
    LeafM = xa_be_a64_ipra_leaf_set(Funcs, #{}),
    case (al_len(LeafM) =:= 0) of
        true -> nil;
        false -> al_vec([LeafM, #{}, #{}, xa_be_x64_ipra_callees(Funcs, LeafM, #{})])
    end.

%% Record one compiled eligible leaf's exact `x0..x15` clobber mask under its name and entry labels.
% local
xa_be_a64_ipra_record(Ipra, Fn, Ir) ->
    case ((Ipra =:= nil orelse Ipra =:= []) orelse (not maps:is_key(xa_air_fn_name(Fn), al_at(Ipra, 0)))) of
        true -> Ipra;
        false ->
            Mask = xa_be_a64_ipra_ir_mask(Ir, xa_be_a64_ipra_own_lbls(Ir, #{}), al_at(Ipra, 2), 0),
            case (Mask < 0) of
                true -> Ipra;
                false ->
                    al_vec([
                        al_at(Ipra, 0),
                        al_put(al_at(Ipra, 1), xa_air_fn_name(Fn), Mask),
                        xa_be_a64_ipra_put_lbls(Ir, Mask, al_at(Ipra, 2)),
                        al_at(Ipra, 3)
                    ])
            end
    end.

%% Prepend `(align32)` before any raw leaf called by another function in the module.
% local
xa_be_a64_ipra_align(Ir, Fn, Ipra) ->
    case ((not (Ipra =:= nil orelse Ipra =:= [])) andalso
        maps:is_key(xa_air_fn_name(Fn), al_at(Ipra, 3))) of
        true -> al_cons([align32], Ir);
        false -> Ir
    end.

%% Map AArch64 caller-saved GPR number `0..15` to its RA register name.
% local
xa_be_a64_ipra_gpr_name(R) ->
    case R of
        0 -> "x0";
        1 -> "x1";
        2 -> "x2";
        3 -> "x3";
        4 -> "x4";
        5 -> "x5";
        6 -> "x6";
        7 -> "x7";
        8 -> "x8";
        9 -> "x9";
        10 -> "x10";
        11 -> "x11";
        12 -> "x12";
        13 -> "x13";
        14 -> "x14";
        15 -> "x15";
        _ -> nil
    end.

%% Build the RA clobber name list for bits set in `mask` across `0..15`.
% local
xa_be_a64_ipra_mask_names(R, Mask, Acc) ->
    case (R >= 16) of
        true -> lists:reverse(Acc);
        false -> case ((Mask band al_wrap((1 bsl (R band 63)))) =:= 0) of
            true -> xa_be_a64_ipra_mask_names(al_wrap((R + 1)), Mask, Acc);
            false -> xa_be_a64_ipra_mask_names(al_wrap((R + 1)), Mask, al_cons(xa_be_a64_ipra_gpr_name(R), Acc))
        end
    end.

%% Eligible AArch64 IPRA call-site clobber mask (callee mask | arg regs | x0), or -1 if ineligible.
% local
xa_be_a64_ipra_site_mask(Ins, Mi, IpraM, Valtbl) ->
    Args = xa_air_inst_args(Ins),
    Callee = case (is_list(Args) andalso Args =/= []) of
        true -> xa_air_v_callee_name(Args);
        false -> nil
    end,
    Nargs = case (is_list(Args) andalso Args =/= []) of
        true -> xa_list_len(al_cdr(Args));
        false -> 0
    end,
    case (is_list(Callee) andalso
        maps:is_key(Callee, IpraM) andalso
        (al_at(Mi, 4) =:= 2) andalso
        (Nargs =< 8) andalso
        al_truthy(xa_be_x64_ipra_int_args_p(al_cdr(Args), Valtbl)) andalso
        al_truthy(xa_be_x64_ipra_int_dsts_p(xa_air_inst_dsts(Ins))) andalso
        al_truthy(xa_be_x64_leaf_call_p(al_str(xa_air_inst_op(Ins)), Callee, xa_air_inst_attrs(Ins), IpraM))) of
        true -> (maps:get(Callee, IpraM, nil) bor (1 bor al_wrap((al_wrap((1 bsl (Nargs band 63))) - 1))));
        false -> -1
    end.

%% Narrow clobbers on eligible leaf call minsts inside one block.
% local
xa_be_a64_ipra_apply_insts(Insts, J, N, Minsts, IpraM, Valtbl) ->
    case (J >= N) of
        true -> Minsts;
        false ->
            Mi = al_at(Minsts, J),
            Mask = xa_be_a64_ipra_site_mask(xa_air_v_inst_at(Insts, J), Mi, IpraM, Valtbl),
            xa_be_a64_ipra_apply_insts(
                Insts,
                al_wrap((J + 1)),
                N,
                case (Mask >= 0) of
                    true ->
                        vec_set(
                            Minsts,
                            J,
                            xa_air_ra_mk_minst(
                                al_at(Mi, 0),
                                al_at(Mi, 1),
                                al_at(Mi, 2),
                                al_cons("flags", xa_be_a64_ipra_mask_names(0, Mask, nil)),
                                0
                            )
                        );
                    false -> Minsts
                end,
                IpraM,
                Valtbl
            )
    end.

%% Narrow clobbers across all MIR blocks for AArch64 IPRA.
% local
xa_be_a64_ipra_apply_blks(Blocks, I, N, Mblks, IpraM, Valtbl) ->
    case (I >= N) of
        true -> Mblks;
        false ->
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blocks, I)),
            Mb = al_at(Mblks, I),
            Ms = xa_air_ra_mblk_minsts(Mb),
            Ms1 = xa_be_a64_ipra_apply_insts(Insts, 0, xa_air_v_ninsts(Insts), Ms, IpraM, Valtbl),
            xa_be_a64_ipra_apply_blks(
                Blocks,
                al_wrap((I + 1)),
                N,
                case (Ms1 =:= Ms) of
                    true -> Mblks;
                    false -> vec_set(Mblks, I, vec_set(Mb, 4, Ms1))
                end,
                IpraM,
                Valtbl
            )
    end.

%% Apply AArch64 IPRA narrowed call clobbers to a `xa-be-a64-build-mir-with-scan` result (skipped with catch handlers).
% local
xa_be_a64_ipra_apply(Mir, AirFn, IpraM) ->
    Blocks = xa_air_fn_blocks(AirFn),
    case ((IpraM =:= nil orelse IpraM =:= []) orelse
        (al_len(IpraM) =:= 0) orelse
        al_truthy(xa_air_ra_blocks_have_handler_p(Blocks, 0, xa_air_v_nblks(Blocks)))) of
        true -> Mir;
        false ->
            Mfn = al_nth(0, Mir),
            al_cons(vec_set(
    Mfn,
    3,
    xa_be_a64_ipra_apply_blks(
        Blocks,
        0,
        xa_air_v_nblks(Blocks),
        xa_air_ra_mfn_blks(Mfn),
        IpraM,
        xa_air_fn_valtbl(AirFn)
    )
), al_cdr(Mir))
    end.

%% Patch `call-use-m` entries for recorded IPRA callees into `(cons arg-use-mask clobber-def-mask)` pairs.
% local
xa_be_a64_ipra_patch_cuse_loop(Ks, Cuse, IpraLblM, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            U = maps:get(K, Cuse, nil),
            xa_be_a64_ipra_patch_cuse_loop(
                al_cdr(Ks),
                Cuse,
                IpraLblM,
                case ((not (is_list(U) andalso U =/= [])) andalso maps:is_key(K, IpraLblM)) of
                    true -> al_put(Acc, K, al_cons(U, ((maps:get(K, IpraLblM, nil) bor 1) bor 196608)));
                    false -> Acc
                end
            )
    end.

%% Return `call-use-m` enriched with exact IPRA clobber masks for downstream peephole/liveness passes.
% local
xa_be_a64_ipra_patch_cuse(Cuse, IpraLblM) ->
    case ((Cuse =:= nil orelse Cuse =:= []) orelse
        (IpraLblM =:= nil orelse IpraLblM =:= []) orelse
        (al_len(IpraLblM) =:= 0)) of
        true -> Cuse;
        false -> xa_be_a64_ipra_patch_cuse_loop(maps:keys(Cuse), Cuse, IpraLblM, Cuse)
    end.

%% True when GPR `r` is dead at label `lbl` using `lbl-m` and `lin-m` (dense `i64-vec` or map) from AArch64 liveness.
% local
xa_be_a64_pp_dead_at_lbl_p(R, Lbl, LblM, LinM) ->
    case maps:is_key(Lbl, LblM) of
        true ->
            begin
                Bid = maps:get(Lbl, LblM, nil),
                Lm = case (not is_map(LinM)) of
                    true -> case ((Bid >= 0) andalso (Bid < al_len(LinM))) of
                        true -> al_at(LinM, Bid);
                        false -> 536870911
                    end;
                    false -> case maps:is_key(Bid, LinM) of
                        true -> maps:get(Bid, LinM, nil);
                        false -> 536870911
                    end
                end,
                ((Lm >= 0) andalso ((Lm band al_wrap((1 bsl (R band 63)))) =:= 0))
            end;
        false -> nil
    end.

%% True when GPR `r` (`0..25`) is provably dead immediately before `xs` using bounded forward scan + `lbl-m`/`lin-m`.
%% At `ret`, only `x0` is live when `single-ret-p` or when `(str-x 31 28 224)` clears MV-return state (non-`raw-mv-p`).
xa_be_a64_pp_dead_after_p(R, Xs, LblM, LinM, CallUseM, SingleRetP, OrigSr, RawMvP, Fuel) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0) orelse (R < 0) orelse (R > 25)) of
        true -> nil;
        false -> Ins = al_car(Xs),
        Op = al_car(Ins),
        Rb = al_wrap((1 bsl (R band 63))),
        case Op of
            ret -> case al_truthy(SingleRetP) of
                true -> (not (R =:= 0));
                false -> (R > 7)
            end;
            brk -> true;
            br -> nil;
            AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far' -> xa_be_a64_pp_dead_at_lbl_p(R, al_car(al_cdr(Ins)), LblM, LinM);
            lbl -> xa_be_a64_pp_dead_after_p(
                R,
                al_cdr(Xs),
                LblM,
                LinM,
                CallUseM,
                SingleRetP,
                OrigSr,
                RawMvP,
                al_wrap((Fuel - 1))
            );
            AlCase_2 when AlCase_2 =:= bcond; AlCase_2 =:= 'bcond-far' -> case al_truthy(xa_be_a64_pp_dead_at_lbl_p(R, al_nth(2, Ins), LblM, LinM)) of
                true ->
                    xa_be_a64_pp_dead_after_p(
                        R,
                        al_cdr(Xs),
                        LblM,
                        LinM,
                        CallUseM,
                        SingleRetP,
                        OrigSr,
                        RawMvP,
                        al_wrap((Fuel - 1))
                    );
                false -> nil
            end;
            AlCase_3 when AlCase_3 =:= cbz; AlCase_3 =:= 'cbz-far'; AlCase_3 =:= cbnz; AlCase_3 =:= 'cbnz-far' -> case (not (al_car(al_cdr(Ins)) =:= R)) of
                true ->
                    case al_truthy(xa_be_a64_pp_dead_at_lbl_p(R, al_nth(2, Ins), LblM, LinM)) of
                        true ->
                            xa_be_a64_pp_dead_after_p(
                                R,
                                al_cdr(Xs),
                                LblM,
                                LinM,
                                CallUseM,
                                SingleRetP,
                                OrigSr,
                                RawMvP,
                                al_wrap((Fuel - 1))
                            );
                        false -> nil
                    end;
                false -> nil
            end;
            AlCase_4 when AlCase_4 =:= tbz; AlCase_4 =:= 'tbz-far'; AlCase_4 =:= tbnz; AlCase_4 =:= 'tbnz-far' -> case (not (al_car(al_cdr(Ins)) =:= R)) of
                true ->
                    case al_truthy(xa_be_a64_pp_dead_at_lbl_p(R, al_nth(3, Ins), LblM, LinM)) of
                        true ->
                            xa_be_a64_pp_dead_after_p(
                                R,
                                al_cdr(Xs),
                                LblM,
                                LinM,
                                CallUseM,
                                SingleRetP,
                                OrigSr,
                                RawMvP,
                                al_wrap((Fuel - 1))
                            );
                        false -> nil
                    end;
                false -> nil
            end;
            _ -> Ud = xa_be_a64_peep_live_ud(Ins, 477630463, 477626369, CallUseM),
            U = (Ud band 536870911),
            D = (Ud bsr 29),
            Sr1 = case ((not al_truthy(RawMvP)) andalso (Ins =:= ['str-x', 31, 28, 224])) of
                true -> true;
                false -> case ((Op =:= bl) orelse
                    (Op =:= blr) orelse
                    (((Op =:= 'str-x') orelse (Op =:= 'stur-x')) andalso (al_nth(2, Ins) =:= 28)) orelse
                    ((Op =:= 'stp-off') andalso (al_nth(3, Ins) =:= 28))) of
                    true -> OrigSr;
                    false -> SingleRetP
                end
            end,
            case (not ((U band Rb) =:= 0)) of
                true -> nil;
                false -> case (not ((D band Rb) =:= 0)) of
                    true -> true;
                    false -> xa_be_a64_pp_dead_after_p(
                        R,
                        al_cdr(Xs),
                        LblM,
                        LinM,
                        CallUseM,
                        Sr1,
                        OrigSr,
                        RawMvP,
                        al_wrap((Fuel - 1))
                    )
                end
            end
        end
    end.

%% Bit width stored by a narrow/integer AArch64 store opcode (`8`, `16`, `32`, `64`), or `0` otherwise.
% local
xa_be_a64_pp_store_bits(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'stur-b'; AlCase_1 =:= 'str-b'; AlCase_1 =:= 'str-rb' -> 8;
        AlCase_2 when AlCase_2 =:= 'stur-h'; AlCase_2 =:= 'str-h'; AlCase_2 =:= 'str-rh' -> 16;
        AlCase_3 when AlCase_3 =:= 'stur-w'; AlCase_3 =:= 'str-w'; AlCase_3 =:= 'str-rw' -> 32;
        AlCase_4 when AlCase_4 =:= 'stur-x'; AlCase_4 =:= 'str-x'; AlCase_4 =:= 'str-rx' -> 64;
        _ -> 0
    end.

%% Rewrite the stored value register of an AArch64 store instruction from `old-r` to `new-r` (only if not an address reg).
% local
xa_be_a64_pp_retgt_store(St, OldR, NewR) ->
    Op = al_car(St),
    case Op of
        AlCase_1 when AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'str-w'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'str-h'; AlCase_1 =:= 'stur-b'; AlCase_1 =:= 'str-b' -> case ((al_nth(1, St) =:= OldR) andalso (not (al_nth(2, St) =:= OldR))) of
            true -> [Op, NewR, al_nth(2, St), al_nth(3, St)];
            false -> nil
        end;
        AlCase_2 when AlCase_2 =:= 'str-rx'; AlCase_2 =:= 'str-rw'; AlCase_2 =:= 'str-rh'; AlCase_2 =:= 'str-rb' -> case ((al_nth(1, St) =:= OldR) andalso
            (not (al_nth(2, St) =:= OldR)) andalso
            (not (al_nth(3, St) =:= OldR))) of
            true -> [Op, NewR, al_nth(2, St), al_nth(3, St), al_nth(4, St)];
            false -> nil
        end;
        _ -> nil
    end.

%% Decode 64-bit signed constant from 1-insn `(movz/movn r imm 0)` with `0 <= r <= 28`, or nil.
% local
xa_be_a64_pp_movw0_val(Ins) ->
    Op = al_car(Ins),
    case (((Op =:= movz) orelse (Op =:= movn)) andalso
        (al_nth(1, Ins) >= 0) andalso
        (al_nth(1, Ins) < 29) andalso
        (al_nth(3, Ins) =:= 0)) of
        true ->
            case (Op =:= movz) of
                true -> al_nth(2, Ins);
                false -> al_wrap((-1 - al_nth(2, Ins)))
            end;
        false -> nil
    end.

%% True when `cmp-r`/`cmp-i` instruction `ins` reads GPR `r`.
% local
xa_be_a64_pp_cmp_uses_p(Ins, R) ->
    ((al_nth(1, Ins) =:= R) orelse ((al_car(Ins) =:= 'cmp-r') andalso (al_nth(2, Ins) =:= R))).

%% Try to fold `(movz/movn rA kA 0); (movz/movn rB kB 0); (cmp-r/cmp-i ...); (csel d rA rB cc)` into 3 insns
%% (`movz/movn keep; cmp; csinc/csneg/csinv`) when the dropped constant reg is unused by `cmp` and dead after `csel`.
% local
xa_be_a64_pp_fold_mov2_csel(I0, I1, I2, I3, Tail, LblM, LinM, CallUseM, SingleRetP, RawMvP) ->
    V0 = xa_be_a64_pp_movw0_val(I0),
    V1 = xa_be_a64_pp_movw0_val(I1),
    Op2 = al_car(I2),
    case ((V0 =:= nil orelse V0 =:= []) orelse
        (V1 =:= nil orelse V1 =:= []) orelse
        (al_nth(1, I0) =:= al_nth(1, I1)) orelse
        (not ((Op2 =:= 'cmp-r') orelse (Op2 =:= 'cmp-i'))) orelse
        (not (al_car(I3) =:= csel)) orelse
        (al_nth(1, I3) < 0) orelse
        (al_nth(1, I3) >= 29)) of
        true -> nil;
        false ->
            R0 = al_nth(1, I0),
            R1 = al_nth(1, I1),
            D = al_nth(1, I3),
            A = al_nth(2, I3),
            B = al_nth(3, I3),
            Cc = al_nth(4, I3),
            Inv = case (xa_be_a64_cc_code(Cc) < 14) of
                true -> xa_be_a64_invert_cc(Cc);
                false -> nil
            end,
            case (Inv =:= nil orelse Inv =:= []) of
                true -> nil;
                false -> case ((A =:= R0) andalso (B =:= R1)) of
                    true -> R1Ok = case (not al_truthy(xa_be_a64_pp_cmp_uses_p(I2, R1))) of
                        true ->
                            case (D =:= R1) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_be_a64_pp_dead_after_p(R1, Tail, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32)
                            end;
                        false -> nil
                    end,
                    R0Ok = case (not al_truthy(xa_be_a64_pp_cmp_uses_p(I2, R0))) of
                        true ->
                            case (D =:= R0) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xa_be_a64_pp_dead_after_p(R0, Tail, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32)
                            end;
                        false -> nil
                    end,
                    case (al_truthy(R1Ok) andalso (V1 =:= al_wrap((0 - V0)))) of
                        true -> [I0, I2, [csneg, D, R0, R0, Cc]];
                        false -> case (al_truthy(R1Ok) andalso (V1 =:= al_wrap((-1 - V0)))) of
                            true -> [I0, I2, [csinv, D, R0, R0, Cc]];
                            false -> case (al_truthy(R1Ok) andalso (V1 =:= al_wrap((V0 + 1)))) of
                                true -> [I0, I2, [csinc, D, R0, R0, Cc]];
                                false -> case (al_truthy(R0Ok) andalso (V0 =:= al_wrap((0 - V1)))) of
                                    true -> [I1, I2, [csneg, D, R1, R1, Inv]];
                                    false -> case (al_truthy(R0Ok) andalso (V0 =:= al_wrap((-1 - V1)))) of
                                        true -> [I1, I2, [csinv, D, R1, R1, Inv]];
                                        false -> case (al_truthy(R0Ok) andalso (V0 =:= al_wrap((V1 + 1)))) of
                                            true -> [I1, I2, [csinc, D, R1, R1, Inv]];
                                            false -> nil
                                        end
                                    end
                                end
                            end
                        end
                    end;
                    false -> case ((A =:= R1) andalso (B =:= R0)) of
                        true -> R0Ok_1 = case (not al_truthy(xa_be_a64_pp_cmp_uses_p(I2, R0))) of
                            true ->
                                case (D =:= R0) of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        xa_be_a64_pp_dead_after_p(R0, Tail, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32)
                                end;
                            false -> nil
                        end,
                        R1Ok_1 = case (not al_truthy(xa_be_a64_pp_cmp_uses_p(I2, R1))) of
                            true ->
                                case (D =:= R1) of
                                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                    _ ->
                                        xa_be_a64_pp_dead_after_p(R1, Tail, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32)
                                end;
                            false -> nil
                        end,
                        case (al_truthy(R0Ok_1) andalso (V0 =:= al_wrap((0 - V1)))) of
                            true -> [I1, I2, [csneg, D, R1, R1, Cc]];
                            false -> case (al_truthy(R0Ok_1) andalso (V0 =:= al_wrap((-1 - V1)))) of
                                true -> [I1, I2, [csinv, D, R1, R1, Cc]];
                                false -> case (al_truthy(R0Ok_1) andalso (V0 =:= al_wrap((V1 + 1)))) of
                                    true -> [I1, I2, [csinc, D, R1, R1, Cc]];
                                    false -> case (al_truthy(R1Ok_1) andalso (V1 =:= al_wrap((0 - V0)))) of
                                        true -> [I0, I2, [csneg, D, R0, R0, Inv]];
                                        false -> case (al_truthy(R1Ok_1) andalso (V1 =:= al_wrap((-1 - V0)))) of
                                            true -> [I0, I2, [csinv, D, R0, R0, Inv]];
                                            false -> case (al_truthy(R1Ok_1) andalso (V1 =:= al_wrap((V0 + 1)))) of
                                                true -> [I0, I2, [csinc, D, R0, R0, Inv]];
                                                false -> nil
                                            end
                                        end
                                    end
                                end
                            end
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% Post-liveness AArch64 micro-peepholes (`mvn+and -> bic`, dead `sbfm`/`ubfm`/`movz 0` before narrow store, `cmp+bcond+sub -> subs+bcond`,
%% `add1/neg/mvn + csel`, `cset+cmp0+csel*`, `cset+cbz/cbnz -> bcond/cbz/tbz`, `and+cmp0 -> tst/tbz`, and dead `add-i 16`).
% local
xa_be_a64_post_peep_loop(Xs, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            R1 = al_cdr(Xs),
            Op = al_car(Ins),
            case ((Op =:= 'mvn-r') andalso
                (is_list(R1) andalso R1 =/= []) andalso
                (al_car(al_car(R1)) =:= 'and-r') andalso
                al_truthy(begin
                    R = al_nth(1, Ins),
                    D = al_nth(1, al_car(R1)),
                    A = al_nth(2, al_car(R1)),
                    B = al_nth(3, al_car(R1)),
                    case ((A =:= R) orelse (B =:= R)) of
                        true ->
                            case (not ((A =:= R) andalso (B =:= R))) of
                                true ->
                                    case (D =:= R) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            xa_be_a64_pp_dead_after_p(R, al_cdr(R1), LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32)
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
                end)) of
                true -> R_1 = al_nth(1, Ins),
                S = al_nth(2, Ins),
                A2 = al_car(R1),
                Other = case (al_nth(3, A2) =:= R_1) of
                    true -> al_nth(2, A2);
                    false -> al_nth(3, A2)
                end,
                xa_be_a64_post_peep_loop(
                    al_cdr(R1),
                    LblM,
                    LinM,
                    FlagM,
                    CallUseM,
                    SingleRetP,
                    RawMvP,
                    al_cons(['bic-r', al_nth(1, A2), Other, S], Acc)
                );
                false -> case (((Op =:= sbfm) orelse (Op =:= ubfm)) andalso
                    (al_nth(3, Ins) =:= 0) andalso
                    (al_nth(2, Ins) < 31) andalso
                    ((al_nth(4, Ins) =:= 7) orelse (al_nth(4, Ins) =:= 15) orelse (al_nth(4, Ins) =:= 31)) andalso
                    (is_list(R1) andalso R1 =/= []) andalso
                    al_truthy(begin
                        Sb = xa_be_a64_pp_store_bits(al_car(al_car(R1))),
                        case (Sb > 0) of
                            true ->
                                case (Sb =< al_wrap((al_nth(4, Ins) + 1))) of
                                    true ->
                                        case (not al_null(xa_be_a64_pp_retgt_store(al_car(R1), al_nth(1, Ins), al_nth(2, Ins)))) of
                                            true ->
                                                xa_be_a64_pp_dead_after_p(
                                                    al_nth(1, Ins),
                                                    al_cdr(R1),
                                                    LblM,
                                                    LinM,
                                                    CallUseM,
                                                    SingleRetP,
                                                    SingleRetP,
                                                    RawMvP,
                                                    32
                                                );
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end
                    end)) of
                    true -> Nst = xa_be_a64_pp_retgt_store(al_car(R1), al_nth(1, Ins), al_nth(2, Ins)),
                    xa_be_a64_post_peep_loop(
                        al_cdr(R1),
                        LblM,
                        LinM,
                        FlagM,
                        CallUseM,
                        SingleRetP,
                        RawMvP,
                        al_cons(Nst, Acc)
                    );
                    false -> case ((Op =:= movz) andalso
                        (al_nth(2, Ins) =:= 0) andalso
                        (al_nth(3, Ins) =:= 0) andalso
                        (is_list(R1) andalso R1 =/= []) andalso
                        (not al_null(xa_be_a64_pp_retgt_store(al_car(R1), al_nth(1, Ins), 31))) andalso
                        al_truthy(xa_be_a64_pp_dead_after_p(
                            al_nth(1, Ins),
                            al_cdr(R1),
                            LblM,
                            LinM,
                            CallUseM,
                            SingleRetP,
                            SingleRetP,
                            RawMvP,
                            32
                        ))) of
                        true -> Nst_1 = xa_be_a64_pp_retgt_store(al_car(R1), al_nth(1, Ins), 31),
                        xa_be_a64_post_peep_loop(
                            al_cdr(R1),
                            LblM,
                            LinM,
                            FlagM,
                            CallUseM,
                            SingleRetP,
                            RawMvP,
                            al_cons(Nst_1, Acc)
                        );
                        false -> case ((Op =:= 'cmp-i') andalso
                            (al_nth(1, Ins) < 31) andalso
                            (is_list(R1) andalso R1 =/= []) andalso
                            (al_car(al_car(R1)) =:= bcond) andalso
                            al_pairp(al_cdr(R1)) andalso
                            al_truthy(begin
                                Sins = al_car(al_cdr(R1)),
                                R_2 = al_nth(1, Ins),
                                K = al_nth(2, Ins),
                                case (al_car(Sins) =:= 'sub-i') of
                                    true ->
                                        case (al_nth(1, Sins) =:= R_2) of
                                            true ->
                                                case (al_nth(2, Sins) =:= R_2) of
                                                    true ->
                                                        case (al_nth(3, Sins) =:= K) of
                                                            true ->
                                                                xa_be_a64_pp_dead_at_lbl_p(R_2, al_nth(2, al_car(R1)), LblM, LinM);
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end
                            end)) of
                            true -> R_3 = al_nth(1, Ins),
                            K_1 = al_nth(2, Ins),
                            Br = al_car(R1),
                            xa_be_a64_post_peep_loop(
                                al_cdr(al_cdr(R1)),
                                LblM,
                                LinM,
                                FlagM,
                                CallUseM,
                                SingleRetP,
                                RawMvP,
                                [Br | al_cons(['subs-i', R_3, R_3, K_1], Acc)]
                            );
                            false -> case (((Op =:= 'add-i') orelse (Op =:= 'neg-r') orelse (Op =:= 'mvn-r')) andalso
                                (is_list(R1) andalso R1 =/= []) andalso
                                (al_car(al_car(R1)) =:= csel) andalso
                                (not al_null(xa_be_a64_peep_fold_csel_op(Ins, al_car(R1)))) andalso
                                ((al_nth(1, al_car(R1)) =:= al_nth(1, Ins)) orelse
                                    al_truthy(xa_be_a64_pp_dead_after_p(
                                        al_nth(1, Ins),
                                        al_cdr(R1),
                                        LblM,
                                        LinM,
                                        CallUseM,
                                        SingleRetP,
                                        SingleRetP,
                                        RawMvP,
                                        32
                                    )))) of
                                true -> xa_be_a64_post_peep_loop(
                                    al_cdr(R1),
                                    LblM,
                                    LinM,
                                    FlagM,
                                    CallUseM,
                                    SingleRetP,
                                    RawMvP,
                                    al_cons(xa_be_a64_peep_fold_csel_op(Ins, al_car(R1)), Acc)
                                );
                                false -> case (((Op =:= movz) orelse (Op =:= movn)) andalso
                                    (is_list(R1) andalso R1 =/= []) andalso
                                    al_pairp(al_cdr(R1)) andalso
                                    al_pairp(al_cdr(al_cdr(R1))) andalso
                                    (not al_null(xa_be_a64_pp_fold_mov2_csel(
                                        Ins,
                                        al_car(R1),
                                        al_car(al_cdr(R1)),
                                        al_car(al_cdr(al_cdr(R1))),
                                        al_cdr(al_cdr(al_cdr(R1))),
                                        LblM,
                                        LinM,
                                        CallUseM,
                                        SingleRetP,
                                        RawMvP
                                    )))) of
                                    true -> Rep = xa_be_a64_pp_fold_mov2_csel(
                                        Ins,
                                        al_car(R1),
                                        al_car(al_cdr(R1)),
                                        al_car(al_cdr(al_cdr(R1))),
                                        al_cdr(al_cdr(al_cdr(R1))),
                                        LblM,
                                        LinM,
                                        CallUseM,
                                        SingleRetP,
                                        RawMvP
                                    ),
                                    xa_be_a64_post_peep_loop(
                                        al_cdr(al_cdr(al_cdr(R1))),
                                        LblM,
                                        LinM,
                                        FlagM,
                                        CallUseM,
                                        SingleRetP,
                                        RawMvP,
                                        xa_rev_prepend(Rep, Acc)
                                    );
                                    false -> case ((Op =:= 'add-i') andalso
                                        (al_nth(3, Ins) =:= 16) andalso
                                        (al_nth(1, Ins) < 26) andalso
                                        al_truthy(xa_be_a64_pp_dead_after_p(
                                            al_nth(1, Ins),
                                            R1,
                                            LblM,
                                            LinM,
                                            CallUseM,
                                            SingleRetP,
                                            SingleRetP,
                                            RawMvP,
                                            48
                                        ))) of
                                        true -> xa_be_a64_post_peep_loop(R1, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP, Acc);
                                        false -> case ((Op =:= cset) andalso
                                            (al_nth(1, Ins) < 31) andalso
                                            (xa_be_a64_cc_code(al_nth(2, Ins)) < 14) andalso
                                            (is_list(R1) andalso R1 =/= []) andalso
                                            ((al_car(al_car(R1)) =:= cbz) orelse (al_car(al_car(R1)) =:= cbnz)) andalso
                                            (al_nth(1, al_car(R1)) =:= al_nth(1, Ins)) andalso
                                            al_truthy(xa_be_a64_pp_dead_at_lbl_p(al_nth(1, Ins), al_nth(2, al_car(R1)), LblM, LinM)) andalso
                                            al_truthy(xa_be_a64_pp_dead_after_p(
                                                al_nth(1, Ins),
                                                al_cdr(R1),
                                                LblM,
                                                LinM,
                                                CallUseM,
                                                SingleRetP,
                                                SingleRetP,
                                                RawMvP,
                                                32
                                            ))) of
                                            true -> Br_1 = al_car(R1),
                                            Tgt = al_nth(2, Br_1),
                                            EffCc = case (al_car(Br_1) =:= cbnz) of
                                                true -> al_nth(2, Ins);
                                                false -> xa_be_a64_invert_cc(al_nth(2, Ins))
                                            end,
                                            C0Br = case ((is_list(Acc) andalso Acc =/= []) andalso
                                                (not (FlagM =:= nil orelse FlagM =:= [])) andalso
                                                al_truthy(xa_be_a64_peep_flags_dead_both_p(al_cdr(R1), Tgt, FlagM))) of
                                                true -> xa_be_a64_pp_cmp0_br(al_car(Acc), EffCc, Tgt);
                                                false -> nil
                                            end,
                                            case (not (C0Br =:= nil orelse C0Br =:= [])) of
                                                true ->
                                                    xa_be_a64_post_peep_loop(
                                                        al_cdr(R1),
                                                        LblM,
                                                        LinM,
                                                        FlagM,
                                                        CallUseM,
                                                        SingleRetP,
                                                        RawMvP,
                                                        al_cons(C0Br, al_cdr(Acc))
                                                    );
                                                false ->
                                                    xa_be_a64_post_peep_loop(
                                                        al_cdr(R1),
                                                        LblM,
                                                        LinM,
                                                        FlagM,
                                                        CallUseM,
                                                        SingleRetP,
                                                        RawMvP,
                                                        al_cons([bcond, EffCc, Tgt], Acc)
                                                    )
                                            end;
                                            false -> case ((Op =:= cset) andalso
                                                (not al_null(xa_be_a64_pp_fold_cset_csel(Ins, R1, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP)))) of
                                                true -> Ch = xa_be_a64_pp_fold_cset_csel(Ins, R1, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP),
                                                OutXs = al_car(Ch),
                                                Tail = al_cdr(Ch),
                                                Cs1 = al_car(OutXs),
                                                Cs2 = case (al_null(al_cdr(OutXs)) andalso
                                                    (is_list(Acc) andalso Acc =/= []) andalso
                                                    (al_car(Cs1) =:= csel) andalso
                                                    al_truthy(begin
                                                        P = al_car(Acc),
                                                        case ((al_car(P) =:= 'add-i') orelse (al_car(P) =:= 'neg-r') orelse (al_car(P) =:= 'mvn-r')) of
                                                            true ->
                                                                case (not (al_nth(2, P) =:= al_nth(1, Ins))) of
                                                                    true ->
                                                                        case (not al_null(xa_be_a64_peep_fold_csel_op(P, Cs1))) of
                                                                            true ->
                                                                                case (al_nth(1, Cs1) =:= al_nth(1, P)) of
                                                                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                                    _ ->
                                                                                        xa_be_a64_pp_dead_after_p(
                                                                                            al_nth(1, P),
                                                                                            Tail,
                                                                                            LblM,
                                                                                            LinM,
                                                                                            CallUseM,
                                                                                            SingleRetP,
                                                                                            SingleRetP,
                                                                                            RawMvP,
                                                                                            32
                                                                                        )
                                                                                end;
                                                                            false -> nil
                                                                        end;
                                                                    false -> nil
                                                                end;
                                                            false -> nil
                                                        end
                                                    end)) of
                                                    true -> xa_be_a64_peep_fold_csel_op(al_car(Acc), Cs1);
                                                    false -> nil
                                                end,
                                                case (not (Cs2 =:= nil orelse Cs2 =:= [])) of
                                                    true ->
                                                        xa_be_a64_post_peep_loop(
                                                            Tail,
                                                            LblM,
                                                            LinM,
                                                            FlagM,
                                                            CallUseM,
                                                            SingleRetP,
                                                            RawMvP,
                                                            al_cons(Cs2, al_cdr(Acc))
                                                        );
                                                    false ->
                                                        xa_be_a64_post_peep_loop(
                                                            Tail,
                                                            LblM,
                                                            LinM,
                                                            FlagM,
                                                            CallUseM,
                                                            SingleRetP,
                                                            RawMvP,
                                                            xa_rev_prepend(OutXs, Acc)
                                                        )
                                                end;
                                                false -> case (((Op =:= 'and-bm') orelse (Op =:= 'and-bm0') orelse (Op =:= 'and-r')) andalso
                                                    (not al_null(xa_be_a64_pp_fold_and_cmp0(Ins, R1, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP)))) of
                                                    true -> Rw = xa_be_a64_pp_fold_and_cmp0(Ins, R1, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP),
                                                    xa_be_a64_post_peep_loop(
                                                        al_cdr(Rw),
                                                        LblM,
                                                        LinM,
                                                        FlagM,
                                                        CallUseM,
                                                        SingleRetP,
                                                        RawMvP,
                                                        al_cons(al_car(Rw), Acc)
                                                    );
                                                    false -> case (al_truthy(case Op of
                                                            AlCase_1 when AlCase_1 =:= 'orr-bm'; AlCase_1 =:= 'orr-bm0'; AlCase_1 =:= movz; AlCase_1 =:= movn; AlCase_1 =:= 'add-i'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= sbfm; AlCase_1 =:= ubfm -> true;
                                                            _ -> nil
                                                        end) andalso
                                                        (al_nth(1, Ins) < 29) andalso
                                                        al_truthy(xa_be_a64_pp_dead_after_p(
                                                            al_nth(1, Ins),
                                                            R1,
                                                            LblM,
                                                            LinM,
                                                            CallUseM,
                                                            SingleRetP,
                                                            SingleRetP,
                                                            RawMvP,
                                                            160
                                                        ))) of
                                                        true -> xa_be_a64_post_peep_loop(R1, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP, Acc);
                                                        false -> case al_truthy(begin
                                                            Cg = xa_be_a64_pp_try_cset_gap(Ins, R1, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP),
                                                            (not (Cg =:= nil orelse Cg =:= []))
                                                        end) of
                                                            true -> Cg_1 = xa_be_a64_pp_try_cset_gap(Ins, R1, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP),
                                                            xa_be_a64_post_peep_loop(
                                                                al_cdr(Cg_1),
                                                                LblM,
                                                                LinM,
                                                                FlagM,
                                                                CallUseM,
                                                                SingleRetP,
                                                                RawMvP,
                                                                xa_rev_prepend(al_car(Cg_1), Acc)
                                                            );
                                                            false -> case al_truthy(begin
                                                                Ex = xa_be_a64_pp_ext_rule(Ins, R1, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP),
                                                                (not (Ex =:= nil orelse Ex =:= []))
                                                            end) of
                                                                true -> Ex_1 = xa_be_a64_pp_ext_rule(Ins, R1, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP),
                                                                xa_be_a64_post_peep_loop(
                                                                    al_cons(al_car(Ex_1), al_cdr(Ex_1)),
                                                                    LblM,
                                                                    LinM,
                                                                    FlagM,
                                                                    CallUseM,
                                                                    SingleRetP,
                                                                    RawMvP,
                                                                    Acc
                                                                );
                                                                false -> case al_truthy(begin
                                                                    Em = xa_be_a64_pp_ext_multi(Ins, R1, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP),
                                                                    (not (Em =:= nil orelse Em =:= []))
                                                                end) of
                                                                    true -> Em_1 = xa_be_a64_pp_ext_multi(Ins, R1, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP),
                                                                    xa_be_a64_post_peep_loop(
                                                                        al_cdr(Em_1),
                                                                        LblM,
                                                                        LinM,
                                                                        FlagM,
                                                                        CallUseM,
                                                                        SingleRetP,
                                                                        RawMvP,
                                                                        xa_rev_prepend(al_car(Em_1), Acc)
                                                                    );
                                                                    false -> xa_be_a64_post_peep_loop(R1, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP, al_cons(Ins, Acc))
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
            end
    end.

%% True when `tgt` is a non-GC-walking immediate fatal exit trap (never scans `[x29, #-8]` or unwinds catch frames).
% local
xa_be_a64_compact_exit_trap_p(Tgt) ->
    (is_list(Tgt) andalso
        ((Tgt =:= "rt_prim_oob") orelse
            (Tgt =:= "rt_prim_oob_val") orelse
            (Tgt =:= "rt_div_zero") orelse
            (Tgt =:= "rt_fx_ovf") orelse
            (Tgt =:= "rt_err_i64raw_ovf") orelse
            (Tgt =:= "rt_err_type") orelse
            (Tgt =:= "rt_err_pair") orelse
            (Tgt =:= "rt_err_not_num") orelse
            (Tgt =:= "rt_err_i64_val") orelse
            (Tgt =:= "rt_err_arity") orelse
            (Tgt =:= "rt_sb_stack_err") orelse
            (Tgt =:= "rt_sb_cap_err") orelse
            (Tgt =:= "rt_sandbox_fuel_err") orelse
            (Tgt =:= "rt_gc_oom"))).

%% Validate a spill-free `no-tc` + `noguard` AArch64 IR list for empty 16B GC-header compaction:
%% requires exactly one paired `(sub-i 31 31 16); (stur-x 31 29 -8)` prologue, zero other `sp`/`x29` uses,
%% no `blr`/`svc`, and every `bl` targeting a proven call-free GC-free leaf in `ipra-lbl-m` or a non-walking exit trap.
% local
xa_be_a64_compact_scan(Xs, IpraLblM, ProCnt) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> (ProCnt =:= 1);
        false ->
            Ins = al_car(Xs),
            R1 = al_cdr(Xs),
            Op = al_car(Ins),
            case ((Ins =:= ['sub-i', 31, 31, 16]) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                (al_car(R1) =:= ['stur-x', 31, 29, -8])) of
                true -> case (ProCnt =:= 0) of
                    true -> xa_be_a64_compact_scan(al_cdr(R1), IpraLblM, 1);
                    false -> nil
                end;
                false -> case ((Ins =:= ['mov-rr', 31, 29]) andalso
                    (is_list(R1) andalso R1 =/= []) andalso
                    (al_car(R1) =:= ['ldp-post', 29, 30, 31, 2])) of
                    true -> case (ProCnt =:= 1) of
                        true -> xa_be_a64_compact_scan(al_cdr(R1), IpraLblM, ProCnt);
                        false -> nil
                    end;
                    false -> case ((Ins =:= ['mov-rr', 29, 31]) orelse
                        (Ins =:= ['stp-pre', 29, 30, 31, -2]) orelse
                        (Ins =:= ['ldp-post', 29, 30, 31, 2])) of
                        true -> xa_be_a64_compact_scan(R1, IpraLblM, ProCnt);
                        false -> case ((Op =:= blr) orelse (Op =:= svc)) of
                            true -> nil;
                            false -> case (Op =:= bl) of
                                true -> Tgt = al_car(al_cdr(Ins)),
                                case (al_truthy(xa_be_a64_compact_exit_trap_p(Tgt)) orelse
                                    ((not (IpraLblM =:= nil orelse IpraLblM =:= [])) andalso maps:is_key(Tgt, IpraLblM))) of
                                    true -> xa_be_a64_compact_scan(R1, IpraLblM, ProCnt);
                                    false -> nil
                                end;
                                false -> case al_truthy(xa_be_a64_chk_neg_fp_p(Ins)) of
                                    true -> nil;
                                    false -> case al_truthy(case Op of
                                        AlCase_1 when AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'add-i'; AlCase_1 =:= 'sub-i12'; AlCase_1 =:= 'add-i12' -> ((al_nth(1, Ins) =:= 31) orelse
                                            (al_nth(2, Ins) =:= 31) orelse
                                            (al_nth(1, Ins) =:= 29) orelse
                                            (al_nth(2, Ins) =:= 29));
                                        AlCase_2 when AlCase_2 =:= 'ldr-x'; AlCase_2 =:= 'ldur-x'; AlCase_2 =:= 'str-x'; AlCase_2 =:= 'stur-x'; AlCase_2 =:= 'ldr-w'; AlCase_2 =:= 'ldur-w'; AlCase_2 =:= 'str-w'; AlCase_2 =:= 'stur-w'; AlCase_2 =:= 'ldr-h'; AlCase_2 =:= 'ldur-h'; AlCase_2 =:= 'str-h'; AlCase_2 =:= 'stur-h'; AlCase_2 =:= 'ldr-b'; AlCase_2 =:= 'ldur-b'; AlCase_2 =:= 'str-b'; AlCase_2 =:= 'stur-b'; AlCase_2 =:= 'ldr-d'; AlCase_2 =:= 'ldur-d'; AlCase_2 =:= 'str-d'; AlCase_2 =:= 'stur-d'; AlCase_2 =:= 'ldr-s'; AlCase_2 =:= 'ldur-s'; AlCase_2 =:= 'str-s'; AlCase_2 =:= 'stur-s'; AlCase_2 =:= 'ldr-q'; AlCase_2 =:= 'ldur-q'; AlCase_2 =:= 'str-q'; AlCase_2 =:= 'stur-q' -> ((al_nth(2, Ins) =:= 31) orelse (al_nth(2, Ins) =:= 29));
                                        AlCase_3 when AlCase_3 =:= 'stp-off'; AlCase_3 =:= 'ldp-off'; AlCase_3 =:= 'stp-pre'; AlCase_3 =:= 'ldp-post'; AlCase_3 =:= 'stp-d-off'; AlCase_3 =:= 'ldp-d-off'; AlCase_3 =:= 'stp-q-off'; AlCase_3 =:= 'ldp-q-off' -> ((al_nth(3, Ins) =:= 31) orelse (al_nth(3, Ins) =:= 29));
                                        'mov-rr' -> ((al_nth(1, Ins) =:= 31) orelse
                                            (al_nth(2, Ins) =:= 31) orelse
                                            (al_nth(1, Ins) =:= 29) orelse
                                            (al_nth(2, Ins) =:= 29));
                                        _ -> nil
                                    end) of
                                        true -> nil;
                                        false -> xa_be_a64_compact_scan(R1, IpraLblM, ProCnt)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Strip the validated paired prologue `(sub-i 31 31 16); (stur-x 31 29 -8)` and matching epilogue `(mov-rr 31 29)`
%% before `(ldp-post 29 30 31 2)` only after the prologue has matched.
% local
xa_be_a64_compact_strip_loop(Xs, ProSeen, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            R1 = al_cdr(Xs),
            case ((not al_truthy(ProSeen)) andalso
                (Ins =:= ['sub-i', 31, 31, 16]) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                (al_car(R1) =:= ['stur-x', 31, 29, -8])) of
                true -> xa_be_a64_compact_strip_loop(al_cdr(R1), true, Acc);
                false -> case (al_truthy(ProSeen) andalso
                    (Ins =:= ['mov-rr', 31, 29]) andalso
                    (is_list(R1) andalso R1 =/= []) andalso
                    (al_car(R1) =:= ['ldp-post', 29, 30, 31, 2])) of
                    true -> xa_be_a64_compact_strip_loop(R1, ProSeen, Acc);
                    false -> xa_be_a64_compact_strip_loop(R1, ProSeen, al_cons(Ins, Acc))
                end
            end
    end.

%% Compact empty 16-byte frames in spill-free GC-free `no-tc` + `noguard` leaves: elide the entire `x29`/`x30`
%% frame for pure zero-call leaves, or strip the empty 16B slot down to bare `stp/mov x29,sp ... ldp/ret`.
% local
xa_be_a64_compact_raw_frame(Ir, NoTcP, NoguardP, CountedP, HasFp, IpraLblM) ->
    Ir0 = xa_be_a64_elide_pure_leaf_frame(Ir, NoTcP, NoguardP, CountedP, HasFp),
    case (not (Ir0 =:= Ir)) of
        true -> Ir0;
        false -> case (al_truthy(NoTcP) andalso
            al_truthy(NoguardP) andalso
            (not al_truthy(CountedP)) andalso
            (not al_truthy(HasFp)) andalso
            al_truthy(xa_be_a64_compact_scan(Ir, IpraLblM, 0))) of
            true -> xa_be_a64_compact_strip_loop(Ir, nil, nil);
            false -> Ir
        end
    end.

%% True when no block in `blks` forwards multi-value returns via tailcall or `h.catch-ret`.
% local
xa_be_a64_no_mv_fwd_blks_p(Blks, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Tm = xa_air_blk_term(xa_air_v_blk_at(Blks, I)),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            case ((Top =:= "tailcall") orelse
                (Top =:= "tailcall.u") orelse
                (Top =:= "tailcall.rt") orelse
                (Top =:= "tailcall.clo") orelse
                (Top =:= "h.catch-ret")) of
                true -> nil;
                false -> xa_be_a64_no_mv_fwd_blks_p(Blks, al_wrap((I + 1)), N)
            end
    end.

%% Narrow `ret` exit-live from `x0..x7` (`536346879`) to `x0` only (`536346625`) for single-return `no-tc` functions.
% local
xa_be_a64_pp_fix_ret_live(Rblks, Acc) ->
    case (Rblks =:= nil orelse Rblks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Rblks),
            xa_be_a64_pp_fix_ret_live(
                al_cdr(Rblks),
                al_cons(case (al_nth(5, B) =:= 536346879) of
                    true -> [al_nth(0, B), al_nth(1, B), al_nth(2, B), al_nth(3, B), al_nth(4, B), 536346625, al_nth(6, B)];
                    false -> B
                end, Acc)
            )
    end.

%% Run AArch64 post-peepholes (`val-cse`, `bic-r`, narrow-store `sbfm`/`ubfm`/`movz 0` elision, `subs-i`, `cset+cmp0+csel`,
%% `and+cmp0`, CFG bitmask/shift/madd/tbz/retarget extensions, fp reload forwarding, adjacent re-pairing, rotation, and loop base hoist).
% local
xa_be_a64_post_peep_ex(Ir, CallUseM, SingleRetP, RawMvP, SafeMin, FpOnly) ->
    Sp0 = xa_be_a64_peep_split_blks_ex(
        Ir,
        0,
        nil,
        nil,
        nil,
        0,
        0,
        477630463,
        477626369,
        CallUseM,
        RawMvP,
        nil,
        #{},
        nil
    ),
    LadrP = al_nth(2, Sp0),
    case al_truthy(LadrP) of
        true -> Ir;
        false ->
            Ir0a = xa_be_a64_pp_val_cse(Ir),
            Ir0 = xa_be_a64_pp_clean_rev_mov(xa_be_a64_pp_fwd_fp_reloads(Ir0a, SafeMin)),
            Sp = case (Ir0 =:= Ir) of
                true -> Sp0;
                false ->
                    xa_be_a64_peep_split_blks_ex(
                        Ir0,
                        0,
                        nil,
                        nil,
                        nil,
                        0,
                        0,
                        477630463,
                        477626369,
                        CallUseM,
                        RawMvP,
                        nil,
                        #{},
                        nil
                    )
            end,
            RevBlks0 = al_nth(0, Sp),
            RevBlks = case al_truthy(SingleRetP) of
                true -> xa_be_a64_pp_fix_ret_live(RevBlks0, nil);
                false -> RevBlks0
            end,
            LblM = al_nth(1, Sp),
            LinM = xa_be_a64_peep_live_solve(RevBlks, LblM, #{}, 477626369, CallUseM, 8),
            FlagM = al_nth(1, xa_be_a64_peep_label_info_ex(Ir0, #{}, #{}, #{}, #{}, #{})),
            Ir1 = xa_be_a64_post_peep_loop(Ir0, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP, nil),
            Ir2 = xa_be_a64_pp_clean_rev_mov(xa_be_a64_pp_fwd_fp_reloads(Ir1, SafeMin)),
            Ir3 = xa_be_a64_pp_fold_dead_fp_st(xa_be_a64_pp_re_pair(Ir2, FpOnly, SafeMin), SafeMin),
            Ir4 = xa_be_a64_rot_run(Ir3),
            Sp2 = xa_be_a64_peep_split_blks_ex(
                Ir4,
                0,
                nil,
                nil,
                nil,
                0,
                0,
                477630463,
                477626369,
                CallUseM,
                RawMvP,
                nil,
                #{},
                nil
            ),
            Rb2 = case al_truthy(SingleRetP) of
                true -> xa_be_a64_pp_fix_ret_live(al_nth(0, Sp2), nil);
                false -> al_nth(0, Sp2)
            end,
            Lm2 = al_nth(1, Sp2),
            Li2 = xa_be_a64_peep_live_solve(Rb2, Lm2, #{}, 477626369, CallUseM, 8),
            Ir5 = xa_be_a64_pp_hoist_base_off(Ir4, Lm2, Li2, CallUseM, SingleRetP, RawMvP),
            Sp3 = case (Ir5 =:= Ir4) of
                true -> Sp2;
                false ->
                    xa_be_a64_peep_split_blks_ex(
                        Ir5,
                        0,
                        nil,
                        nil,
                        nil,
                        0,
                        0,
                        477630463,
                        477626369,
                        CallUseM,
                        RawMvP,
                        nil,
                        #{},
                        nil
                    )
            end,
            Lm3 = case (Ir5 =:= Ir4) of
                true -> Lm2;
                false -> al_nth(1, Sp3)
            end,
            Li3 = case (Ir5 =:= Ir4) of
                true -> Li2;
                false ->
                    xa_be_a64_peep_live_solve(
                        case al_truthy(SingleRetP) of
                            true -> xa_be_a64_pp_fix_ret_live(al_nth(0, Sp3), nil);
                            false -> al_nth(0, Sp3)
                        end,
                        Lm3,
                        #{},
                        477626369,
                        CallUseM,
                        8
                    )
            end,
            Ir6 = xa_be_a64_pp_hoist_arg_base(Ir5, Lm3, Li3, CallUseM, SingleRetP, RawMvP),
            Sp4 = case (Ir6 =:= Ir5) of
                true -> Sp3;
                false ->
                    xa_be_a64_peep_split_blks_ex(
                        Ir6,
                        0,
                        nil,
                        nil,
                        nil,
                        0,
                        0,
                        477630463,
                        477626369,
                        CallUseM,
                        RawMvP,
                        nil,
                        #{},
                        nil
                    )
            end,
            Lm4 = case (Ir6 =:= Ir5) of
                true -> Lm3;
                false -> al_nth(1, Sp4)
            end,
            Li4 = case (Ir6 =:= Ir5) of
                true -> Li3;
                false ->
                    xa_be_a64_peep_live_solve(
                        case al_truthy(SingleRetP) of
                            true -> xa_be_a64_pp_fix_ret_live(al_nth(0, Sp4), nil);
                            false -> al_nth(0, Sp4)
                        end,
                        Lm4,
                        #{},
                        477626369,
                        CallUseM,
                        8
                    )
            end,
            xa_be_a64_pp_hoist_seg_base(Ir6, Lm4, Li4, CallUseM, SingleRetP, RawMvP)
    end.

%% Selftest-compatible 4-arg wrapper for `xa-be-a64-post-peep-ex`.
% local
xa_be_a64_post_peep(Ir, CallUseM, SingleRetP, RawMvP) ->
    xa_be_a64_post_peep_ex(Ir, CallUseM, SingleRetP, RawMvP, 0, nil).

%% Recover the ordered vector inputs of one scalarized fused-subtract lane. None of the erased SSA names may escape.
% local
xa_be_a64_fmls_lane(Is, I, K, Ety, Dst, Off, BaseD, Uses) ->
    Ia = al_at(Is, I),
    Ib = al_at(Is, al_wrap((I + 1))),
    Ic = al_at(Is, al_wrap((I + 2))),
    F = al_at(Is, al_wrap((I + 3))),
    St = al_at(Is, al_wrap((I + 4))),
    A = xa_be_a64_fmls_extract(Ia, K, Ety, Uses),
    B = xa_be_a64_fmls_extract(Ib, K, Ety, Uses),
    C = xa_be_a64_fmls_extract(Ic, K, Ety, Uses),
    Sd = xa_be_a64_fmls_single_dst(F, Ety, Uses),
    Delta = al_wrap((BaseD + al_wrap((K * case (Ety =:= "f64") of
    true -> 8;
    false -> 4
end)))),
    case (al_truthy(A) andalso
        al_truthy(B) andalso
        al_truthy(C) andalso
        al_truthy(Sd) andalso
        (xa_air_inst_op(F) =:= "l.fmsub") andalso
        (xa_air_inst_args(F) =:= [al_cdr(A), al_cdr(B), al_cdr(C)]) andalso
        (xa_air_inst_op(St) =:= "l.storex") andalso
        al_null(xa_air_inst_attrs(St)) andalso
        (xa_air_inst_args(St) =:= [['imm-type', Ety], Dst, Off, ['imm-i', 1], ['imm-i', Delta], Sd])) of
        true -> [al_car(A), al_car(B), al_car(C)];
        false -> nil
    end.

%% Match one scalar destination consumed exactly once, so deleting or retyping it cannot affect another use.
% local
xa_be_a64_fmls_single_dst(Ins, Ety, Uses) ->
    Ds = xa_air_inst_dsts(Ins),
    Nm = xa_air_v_dst_name(al_car(Ds)),
    case ((is_list(Ds) andalso Ds =/= []) andalso
        al_null(al_cdr(Ds)) andalso
        (xa_air_v_dst_type(al_car(Ds)) =:= Ety) andalso
        (maps:get(Nm, Uses, nil) =:= 1)) of
        true -> [var, Nm];
        false -> nil
    end.

%% Match a lane extraction precisely; using bitcasts or a different lane number is not equivalent.
% local
xa_be_a64_fmls_extract(Ins, K, Ety, Uses) ->
    case (xa_air_inst_op(Ins) =:= "v.extract") of
        true ->
            As = xa_air_inst_args(Ins),
            V = al_nth(1, As),
            D = xa_be_a64_fmls_single_dst(Ins, Ety, Uses),
            case (al_truthy(D) andalso
                (xa_air_v_op_tag(V) =:= var) andalso
                (As =:= [['imm-type', Ety], V, ['imm-i', K]])) of
                true -> al_cons(V, D);
                false -> nil
            end;
        false -> nil
    end.

%% Require the same ordered inputs, base and offset for all contiguous lane stores.
% local
xa_be_a64_fmls_lanes_p(Is, I, K, N, Ety, Dst, Off, BaseD, Uses, Args) ->
    case (K =:= N) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (xa_be_a64_fmls_lane(Is, I, K, Ety, Dst, Off, BaseD, Uses) =:= Args) of
                true ->
                    xa_be_a64_fmls_lanes_p(Is, al_wrap((I + 5)), al_wrap((K + 1)), N, Ety, Dst, Off, BaseD, Uses, Args);
                false -> nil
            end
    end.

%% Keep the portable AIR scalarized. AArch64 can combine exactly 16 bytes into FMLS + STR Q on an Alien vector,
%% preserving non-zero folded `l.storex` base displacements (e.g. +11 header offset) via an `l.add` offset op.
% local
xa_be_a64_fmls_group(Is, I, Vt, Uses, Tid) ->
    F = al_at(Is, al_wrap((I + 3))),
    St = al_at(Is, al_wrap((I + 4))),
    Sa = xa_air_inst_args(St),
    Ety = xa_air_v_dst_type(al_car(xa_air_inst_dsts(F))),
    N = case (Ety =:= "f64") of
        true -> 2;
        false -> case (Ety =:= "f32") of
            true -> 4;
            false -> 0
        end
    end,
    Ty = [vec, Ety, N],
    HasSt = ((xa_air_inst_op(St) =:= "l.storex") andalso
        (xa_list_len(Sa) =:= 6) andalso
        (xa_air_v_op_tag(al_nth(4, Sa)) =:= 'imm-i')),
    Dst = case al_truthy(HasSt) of
        true -> al_nth(1, Sa);
        false -> nil
    end,
    Off = case al_truthy(HasSt) of
        true -> al_nth(2, Sa);
        false -> nil
    end,
    BaseD = case al_truthy(HasSt) of
        true -> xa_air_v_op_arg1(al_nth(4, Sa));
        false -> -1
    end,
    As = case (al_truthy(HasSt) andalso
        is_number(BaseD) andalso
        (not is_float(BaseD)) andalso
        al_truthy(xa_air_l_fixnum_fits(BaseD)) andalso
        (BaseD >= 0) andalso
        (BaseD =< 4095) andalso
        (N > 0) andalso
        (al_wrap((I + al_wrap((N * 5)))) =< al_len(Is)) andalso
        al_truthy(xa_air_v_type_is_p(xa_air_v_op_type(Dst, Vt), "val")) andalso
        al_truthy(xa_air_v_type_is_p(xa_air_v_op_type(Off, Vt), "i64"))) of
        true -> xa_be_a64_fmls_lane(Is, I, 0, Ety, Dst, Off, BaseD, Uses);
        false -> nil
    end,
    case (al_truthy(As) andalso
        al_truthy(xa_air_type_eq_p(xa_air_v_op_type(al_nth(0, As), Vt), Ty)) andalso
        al_truthy(xa_air_type_eq_p(xa_air_v_op_type(al_nth(1, As), Vt), Ty)) andalso
        al_truthy(xa_air_type_eq_p(xa_air_v_op_type(al_nth(2, As), Vt), Ty)) andalso
        al_truthy(xa_be_a64_fmls_lanes_p(Is, al_wrap((I + 5)), 1, N, Ety, Dst, Off, BaseD, Uses, As))) of
        true ->
            Nm = xa_air_v_dst_name(al_car(xa_air_inst_dsts(F))),
            Op = xa_air_mk_inst([[Nm, Ty]], "v.a64.fmls", As, nil, xa_air_inst_src(F), nil),
            case (BaseD =:= 0) of
                true -> Ss = xa_air_mk_inst(nil, "v.store", [['imm-type', Ty], Dst, Off, [var, Nm]], nil, nil, nil),
                [Tid | [al_wrap((N * 5)), Op, Ss]];
                false -> case (xa_air_v_op_tag(Off) =:= 'imm-i') of
                    true -> Ss_1 = xa_air_mk_inst(
                        nil,
                        "v.store",
                        [['imm-type', Ty], Dst, ['imm-i', (xa_air_v_op_arg1(Off) + BaseD)], [var, Nm]],
                        nil,
                        nil,
                        nil
                    ),
                    [Tid | [al_wrap((N * 5)), Op, Ss_1]];
                    false -> Fr = xa_air_opt_fresh_var("_a64_fmls_off_", Tid, Vt),
                    Onm = al_car(Fr),
                    Oa = xa_air_mk_inst([[Onm, "i64"]], "l.add", [Off, ['imm-i', BaseD]], nil, nil, nil),
                    Ss_2 = xa_air_mk_inst(nil, "v.store", [['imm-type', Ty], Dst, [var, Onm], [var, Nm]], nil, nil, nil),
                    [al_cdr(Fr) | [al_wrap((N * 5)), Oa, Op, Ss_2]]
                end
            end;
        false -> nil
    end.

%% Cheap prefilter for the first lane; exact validation happens before the backend changes any instruction.
% local
xa_be_a64_fmls_candidate_p(Is, I) ->
    ((al_wrap((I + 10)) =< al_len(Is)) andalso
        (xa_air_inst_op(al_at(Is, I)) =:= "v.extract") andalso
        (xa_air_inst_op(al_at(Is, al_wrap((I + 3)))) =:= "l.fmsub")).

%% Rebuild only changed blocks, and compute function-wide use counts lazily on the first candidate.
% local
xa_be_a64_fmls_walk(Bs, B, I, Vt, Uses, Tid, Changed) ->
    case (B =:= al_len(Bs)) of
        true -> case al_truthy(Changed) of
            true -> Bs;
            false -> nil
        end;
        false -> Blk = al_at(Bs, B),
        Is = xa_air_blk_insts(Blk),
        case (I =:= al_len(Is)) of
            true -> xa_be_a64_fmls_walk(Bs, al_wrap((B + 1)), 0, Vt, Uses, Tid, Changed);
            false -> case (not al_truthy(xa_be_a64_fmls_candidate_p(Is, I))) of
                true -> xa_be_a64_fmls_walk(Bs, B, al_wrap((I + 1)), Vt, Uses, Tid, Changed);
                false -> Um = case al_truthy(Uses) of
                    true -> Uses;
                    false -> xa_air_opt_count_uses_blks(Bs, 0, al_len(Bs), #{})
                end,
                Gr = xa_be_a64_fmls_group(Is, I, Vt, Um, Tid),
                case (Gr =:= nil orelse Gr =:= []) of
                    true -> xa_be_a64_fmls_walk(Bs, B, al_wrap((I + 1)), Vt, Um, Tid, Changed);
                    false ->
                        R = al_cdr(Gr),
                        Out = xa_be_a64_fmls_replace(Is, I, R),
                        Bb = xa_air_mk_blk(
                            B,
                            xa_air_blk_name(Blk),
                            xa_air_blk_params(Blk),
                            Out,
                            xa_air_blk_term(Blk),
                            xa_air_blk_attrs(Blk)
                        ),
                        xa_be_a64_fmls_walk(
                            vec_set(Bs, B, Bb),
                            B,
                            al_wrap((I + xa_list_len(al_cdr(R)))),
                            Vt,
                            Um,
                            al_car(Gr),
                            true
                        )
                end
            end
        end
    end.

%% Replace the verified run and retain the surrounding instruction order.
% local
xa_be_a64_fmls_replace(Is, I, R) ->
    xa_air_list_to_vec(
        xa_rev_prepend(
            xa_air_opt_vec_to_rev_list(Is, 0, I, nil),
            xa_append_fast(
                al_cdr(R),
                lists:reverse(xa_air_opt_vec_to_rev_list(Is, al_wrap((I + al_car(R))), al_len(Is), nil))
            )
        )
    ).

%% Run the combine before allocation so all three packed inputs and any spilled result get correct live ranges.
% local
xa_be_a64_fmls_combine(Fn) ->
    Bs = xa_air_fn_blocks(Fn),
    Out = xa_be_a64_fmls_walk(Bs, 0, 0, xa_air_fn_valtbl(Fn), nil, 0, nil),
    case al_truthy(Out) of
        true -> xa_air_opt_rebuild_fn_bi(Fn, Out, xa_air_fn_blkidx(Fn));
        false -> Fn
    end.

%% MIR build plus allocation `(air-fn mir-res ra-res)` with optional NHR non-safepoint map and AArch64 IPRA leaf clobbers,
%% after every dual-width `lv-avx2` arm is legalized into paired 2x128-bit NEON ops (xa-be-a64-neon-w256-fn, falling back
%% to xa-air-opt-lv-avx2-strip-fn on unsupported shapes) and the GC-root rule R1 product tag legalization (xa-air-l-r1w-fn).
xa_be_a64_ra_remat_nhr_ipra(AirFn00, FastRaP, CheckP, Target, FnLblMap, NhrM, IpraM, CspOn) ->
    AirFn0 = xa_be_a64_neon_f32_quiet_fn(xa_be_a64_fmls_combine(xa_air_l_r1w_fn(xa_be_a64_neon_w256_fn(AirFn00)))),
    AirFn = case al_truthy(FastRaP) of
        true -> AirFn0;
        false -> xa_air_ra_remat_presplit(AirFn0, Target)
    end,
    Mir0 = xa_be_a64_ipra_apply(
        xa_be_a64_build_mir_with_scan_nhr_csp(AirFn, Target, FnLblMap, NhrM, CspOn),
        AirFn,
        IpraM
    ),
    Ra0 = case al_truthy(FastRaP) of
        true -> xa_air_ra_allocate_fast_opts(al_nth(0, Mir0), Target, CheckP);
        false -> xa_air_ra_allocate_opts(al_nth(0, Mir0), Target, CheckP)
    end,
    Fn1 = case al_truthy(FastRaP) of
        true -> nil;
        false -> xa_air_ra_remat_fn(AirFn, al_nth(0, Mir0), Ra0, Target)
    end,
    case (Fn1 =:= nil orelse Fn1 =:= []) of
        true -> [AirFn, Mir0, Ra0];
        false ->
            Mir1 = xa_be_a64_ipra_apply(
                xa_be_a64_build_mir_with_scan_nhr_csp(Fn1, Target, FnLblMap, NhrM, CspOn),
                Fn1,
                IpraM
            ),
            Ra1 = xa_air_ra_allocate_opts(al_nth(0, Mir1), Target, CheckP),
            case al_truthy(xa_air_ra_remat_better_p(Ra0, Ra1)) of
                true -> [Fn1, Mir1, Ra1];
                false -> [AirFn, Mir0, Ra0]
            end
    end.

%% `xa-be-a64-ra-remat` lowering direct calls to members of the NHR callee map `nhr-m` as non-safepoint calls.
xa_be_a64_ra_remat_nhr(AirFn0, FastRaP, CheckP, Target, FnLblMap, NhrM) ->
    xa_be_a64_ra_remat_nhr_ipra(AirFn0, FastRaP, CheckP, Target, FnLblMap, NhrM, nil, true).

%% MIR build plus allocation `(air-fn mir-res ra-res)` with optional AArch64 IPRA narrowed leaf call clobbers.
xa_be_a64_ra_remat_ipra(AirFn0, FastRaP, CheckP, Target, FnLblMap, IpraM) ->
    xa_be_a64_ra_remat_nhr_ipra(AirFn0, FastRaP, CheckP, Target, FnLblMap, nil, IpraM, true).

%% MIR build plus allocation `(air-fn mir-res ra-res)`: small constants live across a safepoint are first cloned at
%% their uses (xa-air-ra-remat-presplit); if the allocator still spills one, the function is re-lowered once with the
%% spilled constants rematerialized (xa-air-ra-remat-fn) when that keeps the frame no larger. The O(N) fast
%% allocator does neither.
xa_be_a64_ra_remat(AirFn0, FastRaP, CheckP, Target, FnLblMap) ->
    xa_be_a64_ra_remat_ipra(AirFn0, FastRaP, CheckP, Target, FnLblMap, nil).

%% True when every RA remat fixture source rematerializes through both real backend MIR builders with a smaller frame.
xa_be_a64_remat_st_loop(Srcs, Tx, Ta) ->
    case (Srcs =:= nil orelse Srcs =:= []) of
        true -> true;
        false ->
            F = al_cdr(xa_air_parse_func(al_car(xa_std_parse_lisp(al_car(Srcs))))),
            case (al_truthy(xa_air_ra_bs_remat_ok_p(
                    F,
                    xa_be_x64_build_mir(F, Tx),
                    xa_be_x64_ra_remat(F, nil, true, Tx, nil),
                    Tx
                )) andalso
                al_truthy(xa_air_ra_bs_remat_ok_p(
                    F,
                    xa_be_a64_build_mir_with_scan(F, Ta, nil),
                    xa_be_a64_ra_remat(F, nil, true, Ta, nil),
                    Ta
                ))) of
                true -> xa_be_a64_remat_st_loop(al_cdr(Srcs), Tx, Ta);
                false -> nil
            end
    end.

%% Backend-level remat gate (`--call xa-be-a64-remat-selftest`): `(t "remat" 2)` when both fixtures pass on both targets.
xa_be_a64_remat_selftest() ->
    Srcs = [xa_air_ra_bs_remat_src(), xa_air_ra_bs_remat_src2()],
    [
        xa_be_a64_remat_st_loop(Srcs, xa_air_ra_target_x64(), xa_air_ra_target_a64()),
        "remat",
        xa_list_len(Srcs)
    ].

%% `xa-be-a64-compile-fn-with-tgt-sv` with no-heap-regs facts `nhr` and optional module IPRA state `ipra`.
xa_be_a64_compile_fn_with_tgt_sv_nhr_ipra(AirLFn0, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target, SvM, Nhr, Ipra) ->
    Fattrs = xa_air_fn_attrs(AirLFn0),
    case al_truthy(xa_air_v_has_attr_p(Fattrs, "a64-aead-hw")) of
        true -> Fname = xa_air_fn_name(AirLFn0),
        xa_air_ok([xa_a64_aead_leaf_ir(Fname, xa_be_a64_fn_lbl(Fname, FnLblMap)), Cmod, [0, 0, 0, fast]]);
        false -> case al_truthy(xa_air_v_has_attr_p(Fattrs, "a64-media-hw")) of
            true -> Fname_1 = xa_air_fn_name(AirLFn0),
            xa_air_ok([xa_a64_media_leaf_ir(Fname_1, xa_be_a64_fn_lbl(Fname_1, FnLblMap)), Cmod, [0, 0, 0, fast]]);
            false -> case (al_truthy(xa_air_v_has_attr_p(Fattrs, "hw-sha1")) andalso
                al_truthy(xa_air_v_has_attr_p(Fattrs, "noguard")) andalso
                (xa_air_fn_name(AirLFn0) =:= "rt_sha1_blocks_shani")) of
                true -> xa_air_ok([xa_a64_sha1_hw_ir(xa_be_a64_fn_lbl("rt_sha1_blocks_shani", FnLblMap)), Cmod, [0, 0, 0, fast]]);
                false -> xa_be_a64_compile_air_fn_sv_ipra(
                    AirLFn0,
                    FnLblMap,
                    DataMap,
                    Cmod,
                    FastRaP,
                    CheckP,
                    Target,
                    SvM,
                    Nhr,
                    Ipra,
                    nil
                )
            end
        end
    end.

%% Dump-evidence compile of one AIR-L function (checked, no IPRA): the payload of xa-be-a64-compile-fn-with-tgt-sv-nhr
%% extended with the entry's ` (ev 1 ...)` text bound to the compiled AIR-L function (xa-be-a64-csp-bind-ev) and that
%% function itself, which the dump prints as its AIR-L.
xa_be_a64_compile_fn_ev(AirLFn0, FnLblMap, DataMap, Cmod, Target, SvM, Nhr) ->
    Fattrs = xa_air_fn_attrs(AirLFn0),
    case al_truthy(xa_air_v_has_attr_p(Fattrs, "a64-aead-hw")) of
        true -> Fname = xa_air_fn_name(AirLFn0),
        Ir = xa_a64_aead_leaf_ir(Fname, xa_be_a64_fn_lbl(Fname, FnLblMap)),
        xa_air_ok([Ir, Cmod, [0, 0, 0, fast], xa_be_a64_mir_dump_ev(AirLFn0, Ir), AirLFn0]);
        false -> case al_truthy(xa_air_v_has_attr_p(Fattrs, "a64-media-hw")) of
            true -> Fname_1 = xa_air_fn_name(AirLFn0),
            Ir_1 = xa_a64_media_leaf_ir(Fname_1, xa_be_a64_fn_lbl(Fname_1, FnLblMap)),
            xa_air_ok([Ir_1, Cmod, [0, 0, 0, fast], xa_be_a64_mir_dump_ev(AirLFn0, Ir_1), AirLFn0]);
            false -> case (al_truthy(xa_air_v_has_attr_p(Fattrs, "hw-sha1")) andalso
                al_truthy(xa_air_v_has_attr_p(Fattrs, "noguard")) andalso
                (xa_air_fn_name(AirLFn0) =:= "rt_sha1_blocks_shani")) of
                true -> Ir_2 = xa_a64_sha1_hw_ir(xa_be_a64_fn_lbl("rt_sha1_blocks_shani", FnLblMap)),
                xa_air_ok([Ir_2, Cmod, [0, 0, 0, fast], xa_be_a64_mir_dump_ev(AirLFn0, Ir_2), AirLFn0]);
                false -> xa_be_a64_compile_air_fn_sv_ipra(
                    AirLFn0,
                    FnLblMap,
                    DataMap,
                    Cmod,
                    nil,
                    true,
                    Target,
                    SvM,
                    Nhr,
                    nil,
                    true
                )
            end
        end
    end.

%% `xa-be-a64-compile-fn-with-tgt-sv` with no-heap-regs facts `nhr` (nil, `'local`, or a module NHR map).
xa_be_a64_compile_fn_with_tgt_sv_nhr(AirLFn0, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target, SvM, Nhr) ->
    xa_be_a64_compile_fn_with_tgt_sv_nhr_ipra(
        AirLFn0,
        FnLblMap,
        DataMap,
        Cmod,
        FastRaP,
        CheckP,
        Target,
        SvM,
        Nhr,
        nil
    ).

%% Compile one AIR-L function to peephole-optimized AArch64 IR using a prebuilt RA target, optional `sv-m`, and optional IPRA state.
xa_be_a64_compile_fn_with_tgt_ipra(AirLFn0, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target, SvM, Ipra) ->
    xa_be_a64_compile_fn_with_tgt_sv_nhr_ipra(
        AirLFn0,
        FnLblMap,
        DataMap,
        Cmod,
        FastRaP,
        CheckP,
        Target,
        SvM,
        nil,
        Ipra
    ).

%% Compile one AIR-L function body to peephole-optimized AArch64 IR with resolved NHR call facts `nhr` and optional IPRA state.
% local
xa_be_a64_compile_air_fn_sv_ipra(AirLFn0, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target, SvM, Nhr, Ipra, EvP) ->
    AirLFn0b = case al_truthy(FastRaP) of
        true -> AirLFn0;
        false -> xa_be_a64_hoist_loop_consts(AirLFn0)
    end,
    IpraM = case (Ipra =:= nil orelse Ipra =:= []) of
        true -> nil;
        false -> al_at(Ipra, 1)
    end,
    IpraLblM = case (Ipra =:= nil orelse Ipra =:= []) of
        true -> nil;
        false -> al_at(Ipra, 2)
    end,
    Rm = xa_be_a64_ra_remat_nhr_ipra(
        AirLFn0b,
        FastRaP,
        CheckP,
        Target,
        FnLblMap,
        xa_be_a64_nhr_resolve(Nhr, AirLFn0b, Cmod, FastRaP),
        IpraM,
        xa_be_a64_csp_mode_ok_p(Cmod, FastRaP, FnLblMap)
    ),
    AirLFn = al_nth(0, Rm),
    MirRes = al_nth(1, Rm),
    Mfn = al_nth(0, MirRes),
    Vmap = al_nth(1, MirRes),
    Bmap = al_nth(3, MirRes),
    CloSelfVids = al_nth(4, MirRes),
    Fscan = al_nth(5, MirRes),
    CallUseM = xa_be_a64_ipra_patch_cuse(al_nth(6, MirRes), IpraLblM),
    RaRes = al_nth(2, Rm),
    RaChk = case al_truthy(CheckP) of
        true -> xa_air_ra_check_result(Mfn, Target, RaRes);
        false -> [true, nil]
    end,
    case al_null(al_nth(0, RaChk)) of
        true -> xa_air_err(("Post-RA check failed in " ++ (xa_air_fn_name(AirLFn) ++ (": " ++ xa_be_a64_join_errs(al_nth(1, RaChk))))));
        false ->
            Fname = xa_air_fn_name(AirLFn),
            NoguardP = xa_air_v_has_attr_p(xa_air_fn_attrs(AirLFn), "noguard"),
            Blks = xa_air_fn_blocks(AirLFn),
            Nblks = xa_air_v_nblks(Blks),
            BlRes = xa_be_a64_reserve_blk_lbls(Nblks, Cmod),
            BlkLblMap = al_car(BlRes),
            Cmod1 = al_cdr(BlRes),
            LocMap = case xa_air_ra_res_loc_vec(RaRes) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_ra_res_loc_map(RaRes)
            end,
            NVregs = al_len(xa_air_ra_mfn_vregs(Mfn)),
            UseCntM = al_cons(Vmap, xa_be_a64_count_fn_uses_v(Blks, Nblks, Vmap, NVregs)),
            HasSw = al_nth(2, Fscan),
            HasFp = al_nth(3, Fscan),
            BjoinM0 = xa_be_a64_build_bool_joins(Blks, 0, Nblks, UseCntM, #{}),
            BjoinM = case (al_len(BjoinM0) =:= 0) of
                true -> nil;
                false -> BjoinM0
            end,
            EmitOrd0 = xa_be_a64_partition_cold_order_ex(xa_air_ra_res_order(RaRes), Blks, BjoinM, nil, nil),
            EmitOrd = al_car(xa_air_opt_loop_layout(EmitOrd0, Blks, Bmap, nil, nil)),
            LeafPlan = xa_be_leaf_c_abi_plan(DataMap),
            LeafCabiP = (not (LeafPlan =:= nil orelse LeafPlan =:= [])),
            Fr0 = xa_be_a64_build_frame_with_scan(AirLFn, Mfn, RaRes, al_nth(2, MirRes), Fscan, LeafCabiP),
            Em0r = xa_be_a64_emit_fn_body_ex(
                AirLFn,
                RaRes,
                LocMap,
                Vmap,
                Fr0,
                Target,
                CloSelfVids,
                FnLblMap,
                DataMap,
                BlkLblMap,
                Bmap,
                UseCntM,
                BjoinM,
                EmitOrd,
                HasSw,
                Cmod1,
                EvP
            ),
            Em0 = xa_be_a64_ev_strip_em(EvP, Em0r),
            NeedRetry = case al_truthy(xa_be_a64_fr_frameless_p(Fr0)) of
                true ->
                    xa_be_a64_ir_uses_neg_fp_p(al_car(Em0));
                false -> nil
            end,
            Fr = case al_truthy(NeedRetry) of
                true -> xa_be_a64_build_frame_with_scan(AirLFn, Mfn, RaRes, al_nth(2, MirRes), Fscan, true);
                false -> Fr0
            end,
            Emr = case al_truthy(NeedRetry) of
                true ->
                    xa_be_a64_emit_fn_body_ex(
                        AirLFn,
                        RaRes,
                        LocMap,
                        Vmap,
                        Fr,
                        Target,
                        CloSelfVids,
                        FnLblMap,
                        DataMap,
                        BlkLblMap,
                        Bmap,
                        UseCntM,
                        BjoinM,
                        EmitOrd,
                        HasSw,
                        Cmod1,
                        EvP
                    );
                false -> Em0r
            end,
            Em = case al_truthy(NeedRetry) of
                true -> xa_be_a64_ev_strip_em(EvP, Emr);
                false -> Em0
            end,
            SafeSlotMin = case al_truthy(HasFp) of
                true -> 0;
                false -> case (xa_be_a64_fr_alloca_base(Fr) < 0) of
                    true -> xa_be_a64_fr_tmp3(Fr);
                    false -> -1000000000
                end
            end,
            IsrP = xa_air_v_has_attr_p(xa_air_fn_attrs(AirLFn), "isr"),
            RawMvP = xa_air_int_fn_raw_mv_p(AirLFn),
            BpLbls = xa_be_a64_bp_lbl_map(Blks, 0, Nblks, BlkLblMap, #{}),
            IrPre = case al_truthy(IsrP) of
                true -> al_car(Em);
                false -> xa_be_a64_peep_pre(al_car(Em))
            end,
            IrPeep = case al_truthy(IsrP) of
                true -> IrPre;
                false -> xa_be_a64_peephole_core_sv_bp(IrPre, SafeSlotMin, HasSw, CallUseM, SvM, RawMvP, BpLbls)
            end,
            IrTco = case (al_truthy(IsrP) orelse al_truthy(RawMvP) orelse al_truthy(LeafCabiP)) of
                true -> IrPeep;
                false -> xa_be_a64_peep_sibling_tco(IrPeep, Fr, HasFp, SvM)
            end,
            IrRcs = case (al_truthy(IsrP) orelse al_truthy(LeafCabiP)) of
                true -> IrTco;
                false -> xa_be_a64_remap_callee_saved_ex(IrTco, Fr, CloSelfVids, HasFp, CallUseM, RawMvP)
            end,
            IrDss = case al_truthy(IsrP) of
                true -> IrRcs;
                false -> xa_be_a64_dead_slot_stores(IrRcs, Fr, SafeSlotMin, HasFp)
            end,
            IrTrim = xa_be_a64_trim_frame(IrDss, Fr),
            IrCcsw = case (al_truthy(IsrP) orelse al_truthy(LeafCabiP)) of
                true -> IrTrim;
                false -> xa_be_a64_cold_call_sw_ex(IrTrim, Fr, CloSelfVids, HasFp, CallUseM, RawMvP, al_cdr(Em))
            end,
            SwRes = case (al_truthy(IsrP) orelse
                al_truthy(LeafCabiP) orelse
                (al_truthy(RawMvP) andalso
                    al_truthy(xa_be_a64_ir_has_exact_op_p(IrCcsw, ['str-x', 31, 28, 224])))) of
                true -> al_cons(IrCcsw, al_cdr(Em));
                false -> xa_be_a64_shrink_wrap(IrCcsw, Fr, NoguardP, HasFp, al_cdr(Em))
            end,
            IrScm = case al_truthy(IsrP) of
                true -> al_car(SwRes);
                false -> xa_be_a64_peep_sink_cold_mov(al_car(SwRes))
            end,
            IrThr = xa_be_a64_peep_thread_jmps_late(IrScm, BpLbls),
            HasVol = xa_be_a64_fn_has_vol_p(Blks, 0, Nblks),
            IrPost = case al_truthy(IsrP) of
                true -> IrThr;
                false -> xa_be_a64_peep_post(IrThr)
            end,
            IrPair = case al_truthy(LeafCabiP) of
                true -> IrPost;
                false ->
                    xa_be_a64_peep_pair_ldst_bp(
                        IrPost,
                        case HasVol of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> IsrP end,
                        BpLbls
                    )
            end,
            IrRelo = case al_truthy(IsrP) of
                true -> IrPair;
                false -> xa_be_a64_peep_final_reloads(IrPair, SafeSlotMin, nil)
            end,
            NoTcP = xa_air_v_has_attr_p(xa_air_fn_attrs(AirLFn), "no-tc"),
            SingleRetP = case al_truthy(NoTcP) of
                true ->
                    case (not al_truthy(RawMvP)) of
                        true ->
                            case (xa_list_len(xa_air_fn_rets(AirLFn)) =< 1) of
                                true ->
                                    xa_be_a64_no_mv_fwd_blks_p(Blks, 0, Nblks);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            IrPp = case (al_truthy(IsrP) orelse al_truthy(LeafCabiP)) of
                true -> IrRelo;
                false ->
                    xa_be_a64_strip_sv_nomv(
                        xa_be_a64_post_peep_ex(
                            IrRelo,
                            CallUseM,
                            SingleRetP,
                            RawMvP,
                            SafeSlotMin,
                            case HasVol of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> IsrP end
                        ),
                        AirLFn
                    )
            end,
            NewCmod = al_cdr(SwRes),
            NGcSlots = xa_be_a64_fr_n_tot(Fr),
            TotBytes = xa_be_a64_fr_tot_below(Fr),
            IrList = case (al_truthy(IsrP) orelse al_truthy(LeafCabiP)) of
                true -> IrPp;
                false -> xa_be_a64_compact_raw_frame(IrPp, NoTcP, NoguardP, xa_be_a64_fr_counted_p(Fr), HasFp, IpraLblM)
            end,
            MinGuard = case al_truthy(xa_be_a64_fr_frameless_p(Fr)) of
                true -> 0;
                false -> al_wrap((TotBytes + 16))
            end,
            Chk = case al_truthy(CheckP) of
                true -> xa_be_a64_check_ir_full(IrList, xa_be_a64_fr_counted_p(Fr), NGcSlots, NoguardP, MinGuard);
                false -> [true]
            end,
            Dfin = xa_dws_a64_finish_fn(
                IrList,
                al_cdr(Em),
                xa_be_a64_fn_lbl(Fname, FnLblMap),
                AirLFn,
                LocMap,
                Vmap,
                Fr,
                (not (IrRcs =:= IrTco)),
                (not (IrList =:= IrPp)),
                NewCmod,
                EvP
            ),
            case al_null(al_car(Chk)) of
                true -> xa_air_err(("Post-emission A64 IR check failed in " ++ (Fname ++ (": " ++ xa_be_a64_join_errs(al_cdr(Chk))))));
                false ->
                    xa_air_ok(
                        xa_be_a64_ev_payload(
                            EvP,
                            al_car(Dfin),
                            al_cdr(Dfin),
                            [
                                NVregs,
                                NGcSlots,
                                TotBytes,
                                xa_air_ra_res_mode(RaRes),
                                case al_truthy(LeafCabiP) of
                                    true -> xa_be_a64_leaf_param_homes(AirLFn, LeafPlan, LocMap, Vmap, Fr);
                                    false -> nil
                                end
                            ],
                            al_vec([
                                AirLFn,
                                Mfn,
                                RaRes,
                                EmitOrd,
                                FnLblMap,
                                al_car(Emr),
                                al_car(Em),
                                Vmap,
                                LocMap,
                                BlkLblMap,
                                xa_be_a64_own_chain(
                                    EvP,
                                    case al_truthy(EvP) of
                                        true -> al_cdr(xa_be_a64_ev_split(al_car(Emr), -1, -1, nil, nil, nil, nil));
                                        false -> nil
                                    end,
                                    [
                                        al_car(Em),
                                        IrPre,
                                        IrPeep,
                                        IrTco,
                                        IrRcs,
                                        IrDss,
                                        IrTrim,
                                        IrCcsw,
                                        al_car(SwRes),
                                        IrScm,
                                        IrThr,
                                        IrPost,
                                        IrPair,
                                        IrRelo,
                                        IrPp,
                                        IrList
                                    ]
                                ),
                                nil,
                                Fr
                            ])
                        )
                    )
            end
    end.

%% Compile one AIR-L function to peephole-optimized AArch64 IR using a prebuilt RA target and optional `sv-m`.
xa_be_a64_compile_fn_with_tgt_sv(AirLFn0, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target, SvM) ->
    xa_be_a64_compile_fn_with_tgt_ipra(
        AirLFn0,
        FnLblMap,
        DataMap,
        Cmod,
        FastRaP,
        CheckP,
        Target,
        SvM,
        nil
    ).

%% Compile one AIR-L function to peephole-optimized AArch64 IR using a prebuilt RA target: MIR build,
%% full or fast RA, optimistic frameless emission with automatic framed retry, and optional IR check.
xa_be_a64_compile_fn_with_tgt(AirLFn, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target) ->
    xa_be_a64_compile_fn_with_tgt_sv(AirLFn, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target, nil).

%% Compile one AIR-L function to peephole-optimized AArch64 IR using a fresh AArch64 RA target.
xa_be_a64_compile_fn_opts(AirLFn, FnLblMap, DataMap, Cmod, FastRaP, CheckP) ->
    xa_be_a64_compile_fn_with_tgt(
        AirLFn,
        FnLblMap,
        DataMap,
        Cmod,
        FastRaP,
        CheckP,
        xa_air_ra_target_a64()
    ).

%% Compile one AIR-L function to AArch64 IR with post-RA and post-emission checks enabled.
xa_be_a64_compile_fn(AirLFn, FnLblMap, DataMap, Cmod, FastRaP) ->
    xa_be_a64_compile_fn_opts(AirLFn, FnLblMap, DataMap, Cmod, FastRaP, true).

%% Build a lookup map from AIR module `(data name kind payload)` declarations.
xa_be_a64_build_data_map_loop(Entries, Dm) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> Dm;
        false ->
            D = al_car(Entries),
            xa_be_a64_build_data_map_loop(
                al_cdr(Entries),
                al_put(Dm, al_str(al_nth(0, D)), [al_str(al_nth(1, D)), al_nth(2, D)])
            )
    end.

%% Compile a list of AIR-L functions sequentially with a hoisted RA target and optional module IPRA while threading `cmod`.
% local
xa_be_a64_compile_mod_loop_ipra(Funcs, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target, Ipra, Acc) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> xa_air_ok([lists:reverse(Acc), Cmod]);
        false ->
            Fn = al_car(Funcs),
            Res = xa_be_a64_compile_fn_with_tgt_ipra(Fn, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target, nil, Ipra),
            case al_truthy(xa_air_err_p(Res)) of
                true -> Res;
                false ->
                    Payload = al_cdr(Res),
                    FnIr = al_nth(0, Payload),
                    Cmod1 = al_nth(1, Payload),
                    Ipra1 = xa_be_a64_ipra_record(Ipra, Fn, FnIr),
                    xa_be_a64_compile_mod_loop_ipra(
                        al_cdr(Funcs),
                        FnLblMap,
                        DataMap,
                        Cmod1,
                        FastRaP,
                        CheckP,
                        Target,
                        Ipra1,
                        al_cons(xa_be_a64_ipra_align(FnIr, Fn, Ipra), Acc)
                    )
            end
    end.

%% Compile a list of AIR-L functions sequentially with a hoisted RA target while threading `cmod`.
xa_be_a64_compile_mod_loop_with_tgt(Funcs, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Target, Acc) ->
    xa_be_a64_compile_mod_loop_ipra(
        Funcs,
        FnLblMap,
        DataMap,
        Cmod,
        FastRaP,
        CheckP,
        Target,
        xa_be_a64_ipra_init(Funcs),
        Acc
    ).

%% Compile a list of AIR-L functions sequentially while hoisting the AArch64 RA target once.
xa_be_a64_compile_mod_loop_opts(Funcs, FnLblMap, DataMap, Cmod, FastRaP, CheckP, Acc) ->
    xa_be_a64_compile_mod_loop_with_tgt(
        Funcs,
        FnLblMap,
        DataMap,
        Cmod,
        FastRaP,
        CheckP,
        xa_air_ra_target_a64(),
        Acc
    ).

%% Compile a module's functions sequentially with post-RA and post-emission checks enabled.
xa_be_a64_compile_mod_loop(Funcs, FnLblMap, DataMap, Cmod, FastRaP, Acc) ->
    xa_be_a64_compile_mod_loop_opts(Funcs, FnLblMap, DataMap, Cmod, FastRaP, true, Acc).

%% Fork a clean per-worker `cmod` with a disjoint label-id base and empty local intern logs for parallel compilation.
xa_be_a64_cmod_chunk_init(Mod, BaseId) ->
    V = al_cdr(al_cdr(al_cdr(Mod))),
    Nv = al_put(al_put(al_put(al_put(al_put(al_put(al_put(V, 5, nil), 7, nil), 9, nil), 11, nil), 12, nil), 13, nil), 23, xa_dws_dbg_worker(al_at(V, 23), BaseId)),
    [nil | [nil | al_cons(BaseId, Nv)]].

%% Write merged symbol/string/bigint/quote/data intern tables and advanced id counter back into `cmod`.
xa_be_a64_cmod_merge_final(Mod, NewId, Syms, Symord, Strs, Strord, Bigs, Bigord, Quos, Data) ->
    V = al_cdr(al_cdr(al_cdr(Mod))),
    V1 = al_put(al_put(al_put(al_put(V, 6, Syms), 7, Symord), 8, Strs), 9, Strord),
    V2 = al_put(al_put(al_put(al_put(V1, 10, Bigs), 11, Bigord), 12, Quos), 13, Data),
    [nil | [nil | al_cons(NewId, al_put(V2, 5, nil))]].

%% Split the first `k` items off a work list to partition functions across parallel compiler workers.
xa_be_a64_par_take_drop(Xs, K, Acc) ->
    case ((K =< 0) orelse (Xs =:= nil orelse Xs =:= [])) of
        true -> al_cons(lists:reverse(Acc), Xs);
        false -> xa_be_a64_par_take_drop(al_cdr(Xs), (K - 1), al_cons(al_car(Xs), Acc))
    end.

%% Merge a worker's newly interned symbol, string, or bigint entries into the master lookup map.
xa_be_a64_par_merge_intern(Ord, Tbl) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> Tbl;
        false ->
            It = al_car(Ord),
            T0 = case (Tbl =:= nil orelse Tbl =:= []) of
                true -> #{};
                false -> Tbl
            end,
            case (not maps:is_key(al_cdr(It), T0)) of
                true -> xa_be_a64_par_merge_intern(al_cdr(Ord), al_put(T0, al_cdr(It), al_car(It)));
                false -> xa_be_a64_par_merge_intern(al_cdr(Ord), T0)
            end
    end.

%% Partition a function list into `nworkers` balanced worker tasks with disjoint `cmod` id ranges and optional `sv-m`.
xa_be_a64_par_split_tasks_sv(Funcs, K, Nworkers, Q, R, Id0, IdStep, Cmod, FnLblMap, DataMap, FastRaP, CheckP, SvM, Acc) ->
    case (K >= Nworkers) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ck = (Q + case (K < R) of
    true -> 1;
    false -> 0
end),
            Pr = xa_be_a64_par_take_drop(Funcs, Ck, nil),
            Task = [(Id0 + ((K + 1) * IdStep)), al_car(Pr), Cmod, FnLblMap, DataMap, FastRaP, CheckP, SvM],
            xa_be_a64_par_split_tasks_sv(
                al_cdr(Pr),
                (K + 1),
                Nworkers,
                Q,
                R,
                Id0,
                IdStep,
                Cmod,
                FnLblMap,
                DataMap,
                FastRaP,
                CheckP,
                SvM,
                al_cons(Task, Acc)
            )
    end.

%% Partition a function list into `nworkers` balanced worker tasks with disjoint `cmod` id ranges.
xa_be_a64_par_split_tasks(Funcs, K, Nworkers, Q, R, Id0, IdStep, Cmod, FnLblMap, DataMap, FastRaP, CheckP, Acc) ->
    xa_be_a64_par_split_tasks_sv(
        Funcs,
        K,
        Nworkers,
        Q,
        R,
        Id0,
        IdStep,
        Cmod,
        FnLblMap,
        DataMap,
        FastRaP,
        CheckP,
        nil,
        Acc
    ).

%% Worker entry point compiling one chunk of AIR-L functions to AArch64 IR lists.
xa_be_a64_par_compile_chunk(Task) ->
    BaseId = al_nth(0, Task),
    ChunkFuncs = al_nth(1, Task),
    Cmod = al_nth(2, Task),
    FnLblMap = al_nth(3, Task),
    DataMap = al_nth(4, Task),
    FastRaP = al_nth(5, Task),
    CheckP = al_nth(6, Task),
    M0 = xa_be_a64_cmod_chunk_init(Cmod, BaseId),
    xa_be_a64_compile_mod_loop_opts(ChunkFuncs, FnLblMap, DataMap, M0, FastRaP, CheckP, nil).

%% Merge parallel worker IR lists and intern tables back into deterministic order.
xa_be_a64_par_merge_res(ResVec, Idx, Nchunks, Cmod, NewId, IrsRev, Syms, Symord, Strs, Strord, Bigs, Bigord, Quos, Data) ->
    case (Idx >= Nchunks) of
        true ->
            xa_air_ok(
                [
                    lists:reverse(IrsRev),
                    xa_be_a64_cmod_merge_final(Cmod, NewId, Syms, Symord, Strs, Strord, Bigs, Bigord, Quos, Data)
                ]
            );
        false ->
            Cr = al_at(ResVec, Idx),
            case al_truthy(xa_air_err_p(Cr)) of
                true -> Cr;
                false ->
                    Pl = al_cdr(Cr),
                    Cirs = al_nth(0, Pl),
                    Cm = al_nth(1, Pl),
                    Csymord = xa_cmod_xcmsymord(Cm),
                    Cstrord = xa_cmod_xcmstrord(Cm),
                    Cbigord = xa_cmod_xcmbigord(Cm),
                    Cquos = xa_cmod_xcmquos(Cm),
                    Cdata = xa_cmod_xcmdata(Cm),
                    xa_be_a64_par_merge_res(
                        ResVec,
                        al_wrap((Idx + 1)),
                        Nchunks,
                        xa_dws_merge_dbg_cm(Cmod, Cm),
                        NewId,
                        xa_rev_prepend(Cirs, IrsRev),
                        xa_be_a64_par_merge_intern(Csymord, Syms),
                        xa_append_fast(Csymord, Symord),
                        xa_be_a64_par_merge_intern(Cstrord, Strs),
                        xa_append_fast(Cstrord, Strord),
                        xa_be_a64_par_merge_intern(Cbigord, Bigs),
                        xa_append_fast(Cbigord, Bigord),
                        xa_append_fast(Cquos, Quos),
                        xa_append_fast(Cdata, Data)
                    )
            end
    end.

%% True when `iv[j, lim)` reaches `(lbl tgt)` after at least one non-label instruction (`seen`).
xa_be_a64_ev_has_body_lbl_p(Iv, J, Lim, Tgt, Seen) ->
    case (J >= Lim) of
        true -> nil;
        false -> case (al_car(al_at(Iv, J)) =:= lbl) of
            true -> case (al_nth(1, al_at(Iv, J)) =:= Tgt) of
                true -> Seen;
                false -> xa_be_a64_ev_has_body_lbl_p(Iv, al_wrap((J + 1)), Lim, Tgt, Seen)
            end;
            false -> xa_be_a64_ev_has_body_lbl_p(Iv, al_wrap((J + 1)), Lim, Tgt, true)
        end
    end.

%% Scan straight-line shrink-wrap prologue/restore instructions from `j` to `lim` for `(b blbl) (lbl lh) ... (lbl blbl)`.
xa_be_a64_ev_sw_join_scan(Iv, J, Lim, N) ->
    case (J >= Lim) of
        true -> nil;
        false ->
            Ins = al_at(Iv, J),
            Op = al_car(Ins),
            case (Op =:= b) of
                true -> case (al_wrap((J + 1)) < N) of
                    true ->
                        case (al_car(al_at(Iv, al_wrap((J + 1)))) =:= lbl) of
                            true ->
                                xa_be_a64_ev_has_body_lbl_p(
                                    Iv,
                                    al_wrap((J + 2)),
                                    case (al_wrap((J + 256)) < N) of
                                        true -> al_wrap((J + 256));
                                        false -> N
                                    end,
                                    al_nth(1, Ins),
                                    nil
                                );
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> case (al_truthy(member(Op, [bl, blr, brk, ret, lbl])) orelse al_truthy(xa_be_a64_ev_br_p(Ins))) of
                    true -> nil;
                    false -> xa_be_a64_ev_sw_join_scan(Iv, al_wrap((J + 1)), Lim, N)
                end
            end
    end.

%% True when frame push at `p` opens a `join-lbl` shrink-wrap prologue (`pfx-rw + pro + restores + (b blbl) + join-orig + (lbl blbl)`).
xa_be_a64_ev_sw_join_p(Iv, P, N) ->
    case (P > 4) of
        true ->
            case (not al_truthy(xa_be_a64_ev_stub_after_p(Iv, al_wrap((P + 1)), N))) of
                true ->
                    xa_be_a64_ev_sw_join_scan(
                        Iv,
                        al_wrap((P + 1)),
                        case (al_wrap((P + 100)) < N) of
                            true -> al_wrap((P + 100));
                            false -> N
                        end,
                        N
                    );
                false -> nil
            end;
        false -> nil
    end.

%% Tail-recursive scan for the last non-move register write in duplicate run `v[s, hi)`, falling back to `fb`.
xa_be_a64_ev_last_dup_loop(V, S, Hi, Fb) ->
    J = xa_be_a64_ev_last_nonaddr(V, S, Hi),
    case (J < 0) of
        true -> Fb;
        false -> case al_truthy(member(al_car(al_at(V, J)), ['mov-rr', 'fmov-dd'])) of
            true -> xa_be_a64_ev_last_dup_loop(
                V,
                S,
                J,
                case (Fb < 0) of
                    true -> J;
                    false -> Fb
                end
            );
            false -> J
        end
    end.

%% Collect the set of hot `main` block IDs present in owner vector `ov[j, n)`.
xa_be_a64_ev_hot_blks(Ov, J, N, M) ->
    case (J >= N) of
        true -> M;
        false ->
            K = xa_be_a64_ev_pos_key(al_at(Ov, J)),
            xa_be_a64_ev_hot_blks(
                Ov,
                al_wrap((J + 1)),
                N,
                case (is_list(K) andalso K =/= []) of
                    true -> al_put(M, al_car(K), true);
                    false -> M
                end
            )
    end.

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

