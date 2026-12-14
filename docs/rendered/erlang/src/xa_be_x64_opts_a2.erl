% [Alien pure view (erlang) | 186 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_x64_stub_body/3, xa_be_x64_stub_skip/1, xa_be_x64_stub_rewrite/5, xa_be_x64_ddb_unreferenced_bs_p/5, xa_be_x64_ddb_root_lbls_p/2, xa_be_x64_ddb_seed/7, xa_be_x64_ddb_bfs/5, xa_be_x64_ddb_emit/5, xa_be_x64_ddb_resolve/3, xa_be_x64_ddb_apply_tramps/4, xa_be_x64_drop_dead_blks/2, xa_be_x64_post_lv_br_clean/4, xa_be_x64_dss_mark_span/3, xa_be_x64_dss_scan_ex/4, xa_be_x64_dss_filter/5, xa_be_x64_dead_slot_stores/4, xa_be_x64_dss_any_dead_p/4, xa_be_x64_drop_noop_tmpsave/4, xa_be_x64_lcse_kill/3, xa_be_x64_ll_prescan/4, xa_be_x64_lea_cse/4, xa_be_x64_invertible_cc_p/1, xa_be_x64_rot_plain_op_p/1, xa_be_x64_rot_hdr/3, xa_be_x64_rot_last_back/6, xa_be_x64_rot_falls_p/1, xa_be_x64_rot_latches/7, xa_be_x64_rotate_loops/4, xa_be_x64_list_longer_p/2, xa_be_x64_dup_back_edges/7, xa_be_x64_ret_body/3, xa_be_x64_dup_ret_jumps/5, xa_be_x64_collect_ref_lbls/2, xa_be_x64_jmp_tgts/2, xa_be_x64_hdr_exits/3, xa_be_x64_loop_layout/5, xa_be_x64_fcs_split_pro/2, xa_be_x64_fcs_save_maps/3, xa_be_x64_fwd_const_slots/5, xa_be_x64_pp_tight_loop_p/3, xa_be_x64_pp_flags_dead_p/2, xa_be_x64_crf_demote_loop/4, xa_be_x64_trim_framed_cs/1, xa_be_x64_pp_dead_at_lbl_p/4, xa_be_x64_pp_const_ret_p/4, xa_be_x64_pp_lbl_overwrites_p/3, xa_be_x64_pp_overwrites_soon_p/4, xa_be_x64_pp_overwrites_soon_sr_p/5, xa_be_x64_pp_dead_at_tgt_p/4, xa_be_x64_emit_pool_v16_load/5, xa_be_x64_emit_f64_bits_xmm/3, xa_be_x64_load_op_xmm_pooled/8, xa_be_x64_lv_dup_cold_load/3, xa_be_x64_lv_local_slot_dead_p/2, xa_be_x64_lv_local_slots/2, xa_be_x64_lv_caller_gpr_p/1, xa_be_x64_lv_elim_emg_sc/8, xa_be_x64_lv_fold_imm_alu/10, xa_be_x64_lv_fold_sext_store/10, xa_be_x64_lv_unscale_narrow/8, xa_be_x64_lv_fold_shl_dist/8, xa_be_x64_lv_fold_mov_rmw_st/10, xa_be_x64_lv_rw_setcc_extra/9, xa_be_x64_lv_sink_setcc_cold/4, xa_be_x64_lv_rw_extra/13, xa_be_x64_lr_fn_ok/4, xa_be_x64_st_slot_out_ok/4, xa_be_x64_lv_sink_rot_loops/7]).

%% Extract a 1..4-instruction straight-line stub body followed by `(7 tgt)`, returning `(cons body tgt)` or nil.
xa_be_x64_stub_body(Xs, K, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 7) andalso (K > 0)) of
                true -> al_cons(lists:reverse(Acc), al_nth(1, Ins));
                false -> case ((K >= 4) orelse
                    (Op =:= 0) orelse
                    (Op =:= 5) orelse
                    (Op =:= 6) orelse
                    (Op =:= 7) orelse
                    (Op =:= 8) orelse
                    (Op =:= 9) orelse
                    (Op =:= 21) orelse
                    (Op =:= 51) orelse
                    (Op =:= 191) orelse
                    (Op =:= 267) orelse
                    (Op =:= 59) orelse
                    (Op =:= 60) orelse
                    (Op =:= 75) orelse
                    (Op =:= 186)) of
                    true -> nil;
                    false -> xa_be_x64_stub_body(al_cdr(Xs), al_wrap((K + 1)), al_cons(Ins, Acc))
                end
            end
    end.

%% Find possible hoistable stubs before allocating the full reference and fallthrough tables.
%% A stub must follow a terminator, cannot alias the next label, and ends in a local direct jump.
% local
xa_be_x64_stub_candidates(Xs, PrevTerm, KeepLbl, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Rest = al_cdr(Xs),
            Op = al_car(Ins),
            case Op of
                0 -> L = al_car(al_cdr(Ins)),
                Sb = case (al_truthy(PrevTerm) andalso
                    al_truthy(xa_be_x64_peep_local_lbl_p(L)) andalso
                    (not (L =:= KeepLbl))) of
                    true -> xa_be_x64_stub_body(Rest, 0, nil);
                    false -> nil
                end,
                Dst = case al_truthy(Sb) of
                    true -> al_cdr(Sb);
                    false -> nil
                end,
                xa_be_x64_stub_candidates(
                    Rest,
                    nil,
                    KeepLbl,
                    case (al_truthy(Sb) andalso
                        al_truthy(xa_be_x64_peep_local_lbl_p(Dst)) andalso
                        (not (L =:= Dst)) andalso
                        (not (Dst =:= KeepLbl))) of
                        true -> al_cons(al_cons(L, Sb), Acc);
                        false -> Acc
                    end
                );
                AlCase_1 when AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 21; AlCase_1 =:= 60 -> xa_be_x64_stub_candidates(Rest, true, KeepLbl, Acc);
                _ -> xa_be_x64_stub_candidates(Rest, nil, KeepLbl, Acc)
            end
    end.

%% Select stubs with one destination predecessor and neither fallthrough nor address-taken aliases.
%% Process them in source order so conflicting candidates keep the original winner.
% local
xa_be_x64_stub_collect(Cands, RefCnt, FallM, BadM, DropM, RedirM, SpliceM, UsedM) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> [DropM, RedirM, SpliceM];
        false ->
            Entry = al_car(Cands),
            Ls = al_car(Entry),
            Sb = al_cdr(Entry),
            Lt = al_cdr(Sb),
            Sc = maps:get(Ls, RefCnt, nil),
            case ((not (Sc =:= nil orelse Sc =:= [])) andalso
                (Sc >= 1) andalso
                (maps:get(Lt, RefCnt, nil) =:= 1) andalso
                (not maps:is_key(Ls, FallM)) andalso
                (not maps:is_key(Ls, BadM)) andalso
                (not maps:is_key(Ls, UsedM)) andalso
                (not maps:is_key(Lt, FallM)) andalso
                (not maps:is_key(Lt, BadM)) andalso
                (not maps:is_key(Lt, UsedM))) of
                true ->
                    xa_be_x64_stub_collect(
                        al_cdr(Cands),
                        RefCnt,
                        FallM,
                        BadM,
                        al_put(DropM, Ls, true),
                        al_put(RedirM, Ls, Lt),
                        al_put(SpliceM, Lt, al_car(Sb)),
                        al_put(al_put(UsedM, Ls, true), Lt, true)
                    );
                false -> xa_be_x64_stub_collect(al_cdr(Cands), RefCnt, FallM, BadM, DropM, RedirM, SpliceM, UsedM)
            end
    end.

%% Skip a dropped stub's instructions up through its terminating `(7 tgt)`.
xa_be_x64_stub_skip(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Xs)) =:= 7) of
            true -> al_cdr(Xs);
            false -> xa_be_x64_stub_skip(al_cdr(Xs))
        end
    end.

%% Apply single-predecessor stub hoisting: drop hoisted stubs, redirect branches to `L_tgt`, and splice body at `L_tgt`.
xa_be_x64_stub_rewrite(Xs, DropM, RedirM, SpliceM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 0) andalso maps:is_key(al_nth(1, Ins), DropM)) of
                true -> xa_be_x64_stub_rewrite(xa_be_x64_stub_skip(al_cdr(Xs)), DropM, RedirM, SpliceM, Acc);
                false -> case ((Op =:= 0) andalso maps:is_key(al_nth(1, Ins), SpliceM)) of
                    true -> xa_be_x64_stub_rewrite(
                        al_cdr(Xs),
                        DropM,
                        RedirM,
                        SpliceM,
                        xa_rev_prepend(maps:get(al_nth(1, Ins), SpliceM, nil), al_cons(Ins, Acc))
                    );
                    false -> case (((Op =:= 5) orelse (Op =:= 6)) andalso maps:is_key(al_nth(2, Ins), RedirM)) of
                        true -> xa_be_x64_stub_rewrite(
                            al_cdr(Xs),
                            DropM,
                            RedirM,
                            SpliceM,
                            al_cons([Op, al_nth(1, Ins), maps:get(al_nth(2, Ins), RedirM, nil)], Acc)
                        );
                        false -> case (((Op =:= 7) orelse (Op =:= 8)) andalso maps:is_key(al_nth(1, Ins), RedirM)) of
                            true -> xa_be_x64_stub_rewrite(
                                al_cdr(Xs),
                                DropM,
                                RedirM,
                                SpliceM,
                                al_cons([Op, maps:get(al_nth(1, Ins), RedirM, nil)], Acc)
                            );
                            false -> xa_be_x64_stub_rewrite(al_cdr(Xs), DropM, RedirM, SpliceM, al_cons(Ins, Acc))
                        end
                    end
                end
            end
    end.

%% Collect branch/address references and the only label shapes that may need CFG cleanup.
%% Keep candidate trampolines until all RIP-relative references are known, including forward ones.
% local
xa_be_x64_ddb_index(Xs, AfterTerm, AllM, AddrM, Dead, Tramps) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [AllM, AddrM, Dead, Tramps];
        false ->
            Ins = al_car(Xs),
            Rest = al_cdr(Xs),
            Op = al_car(Ins),
            case Op of
                0 -> L = al_nth(1, Ins),
                case al_truthy(xa_be_x64_peep_local_lbl_p(L)) of
                    true ->
                        Next = case (Rest =:= nil orelse Rest =:= []) of
                            true -> nil;
                            false -> al_car(Rest)
                        end,
                        Dst = case ((is_list(Next) andalso Next =/= []) andalso (al_car(Next) =:= 7)) of
                            true -> al_nth(1, Next);
                            false -> nil
                        end,
                        xa_be_x64_ddb_index(
                            Rest,
                            AfterTerm,
                            AllM,
                            AddrM,
                            case (al_truthy(AfterTerm) andalso (not maps:is_key(L, AllM))) of
                                true -> al_cons(L, Dead);
                                false -> Dead
                            end,
                            case ((not (Dst =:= nil orelse Dst =:= [])) andalso
                                al_truthy(xa_be_x64_peep_local_lbl_p(Dst)) andalso
                                (not (L =:= Dst))) of
                                true -> al_put(Tramps, L, Dst);
                                false -> Tramps
                            end
                        );
                    false -> xa_be_x64_ddb_index(Rest, nil, AllM, AddrM, Dead, Tramps)
                end;
                AlCase_1 when AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 15; AlCase_1 =:= 16; AlCase_1 =:= 17; AlCase_1 =:= 47 -> L_1 = case ((Op =:= 5) orelse (Op =:= 6) orelse (Op =:= 15) orelse (Op =:= 16)) of
                    true -> al_nth(2, Ins);
                    false -> al_nth(1, Ins)
                end,
                LocP = xa_be_x64_peep_local_lbl_p(L_1),
                All1 = case (al_truthy(LocP) andalso (not maps:is_key(L_1, AllM))) of
                    true -> al_put(AllM, L_1, true);
                    false -> AllM
                end,
                Addr1 = case (al_truthy(LocP) andalso
                    ((Op =:= 15) orelse (Op =:= 16) orelse (Op =:= 17) orelse (Op =:= 47)) andalso
                    (not maps:is_key(L_1, AddrM))) of
                    true -> al_put(AddrM, L_1, true);
                    false -> AddrM
                end,
                Dead1 = case (al_truthy(AfterTerm) andalso
                    ((Dead =:= nil orelse Dead =:= []) orelse (not (al_car(Dead) =:= 'unlabeled-dead')))) of
                    true -> al_cons('unlabeled-dead', Dead);
                    false -> Dead
                end,
                xa_be_x64_ddb_index(Rest, ((Op =:= 7) orelse (Op =:= 8)), All1, Addr1, Dead1, Tramps);
                AlCase_2 when AlCase_2 =:= 21; AlCase_2 =:= 60; AlCase_2 =:= 75 -> xa_be_x64_ddb_index(
                    Rest,
                    true,
                    AllM,
                    AddrM,
                    case (al_truthy(AfterTerm) andalso
                        ((Dead =:= nil orelse Dead =:= []) orelse (not (al_car(Dead) =:= 'unlabeled-dead')))) of
                        true -> al_cons('unlabeled-dead', Dead);
                        false -> Dead
                    end,
                    Tramps
                );
                AlCase_3 when AlCase_3 =:= 51; AlCase_3 =:= 191; AlCase_3 =:= 267 -> xa_be_x64_ddb_index(Rest, AfterTerm, AllM, AddrM, Dead, Tramps);
                _ -> xa_be_x64_ddb_index(
                    Rest,
                    nil,
                    AllM,
                    AddrM,
                    case (al_truthy(AfterTerm) andalso
                        ((Dead =:= nil orelse Dead =:= []) orelse (not (al_car(Dead) =:= 'unlabeled-dead')))) of
                        true -> al_cons('unlabeled-dead', Dead);
                        false -> Dead
                    end,
                    Tramps
                )
            end
    end.

%% xa-be-x64-ddb-index with each referenced fixnum label of `lo..hi` marked in slot `l - lo` of `sb` (filled in place)
%% instead of `all-m`, which keeps every other referenced label; returns `(list all-m addr-m dead tramps sb)`.
% local
% !unique: Sb: !i64-vec
% -spec xa_be_x64_ddb_index_bs(any(), any(), any(), list(integer()), integer(), integer(), any(), any(), any()) -> any().
xa_be_x64_ddb_index_bs(Xs, AfterTerm, AllM, Sb, Lo, Hi, AddrM, Dead, Tramps) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [AllM, AddrM, Dead, Tramps, Sb];
        false ->
            Ins = al_car(Xs),
            Rest = al_cdr(Xs),
            Op = al_car(Ins),
            case Op of
                0 -> L = al_nth(1, Ins),
                case al_truthy(xa_be_x64_peep_local_lbl_p(L)) of
                    true ->
                        Next = case (Rest =:= nil orelse Rest =:= []) of
                            true -> nil;
                            false -> al_car(Rest)
                        end,
                        Dst = case ((is_list(Next) andalso Next =/= []) andalso (al_car(Next) =:= 7)) of
                            true -> al_nth(1, Next);
                            false -> nil
                        end,
                        Dead1 = case (al_truthy(AfterTerm) andalso
                            (not al_truthy(case (is_number(L) andalso (L >= Lo) andalso (L =< Hi)) of
                                true -> (al_at(Sb, al_wrap((L - Lo))) =:= 1);
                                false -> maps:is_key(L, AllM)
                            end))) of
                            true -> al_cons(L, Dead);
                            false -> Dead
                        end,
                        xa_be_x64_ddb_index_bs(
                            Rest,
                            AfterTerm,
                            AllM,
                            Sb,
                            Lo,
                            Hi,
                            AddrM,
                            Dead1,
                            case ((not (Dst =:= nil orelse Dst =:= [])) andalso
                                al_truthy(xa_be_x64_peep_local_lbl_p(Dst)) andalso
                                (not (L =:= Dst))) of
                                true -> al_put(Tramps, L, Dst);
                                false -> Tramps
                            end
                        );
                    false -> xa_be_x64_ddb_index_bs(Rest, nil, AllM, Sb, Lo, Hi, AddrM, Dead, Tramps)
                end;
                AlCase_1 when AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 15; AlCase_1 =:= 16; AlCase_1 =:= 17; AlCase_1 =:= 47 -> L_1 = case ((Op =:= 5) orelse (Op =:= 6) orelse (Op =:= 15) orelse (Op =:= 16)) of
                    true -> al_nth(2, Ins);
                    false -> al_nth(1, Ins)
                end,
                TermP = ((Op =:= 7) orelse (Op =:= 8)),
                Dead1_1 = case (al_truthy(AfterTerm) andalso
                    ((Dead =:= nil orelse Dead =:= []) orelse (not (al_car(Dead) =:= 'unlabeled-dead')))) of
                    true -> al_cons('unlabeled-dead', Dead);
                    false -> Dead
                end,
                AddrM1 = case ((Op =:= 15) orelse (Op =:= 16) orelse (Op =:= 17) orelse (Op =:= 47)) of
                    true ->
                        case (al_truthy(xa_be_x64_peep_local_lbl_p(L_1)) andalso (not maps:is_key(L_1, AddrM))) of
                            true -> al_put(AddrM, L_1, true);
                            false -> AddrM
                        end;
                    false -> AddrM
                end,
                case (is_number(L_1) andalso (L_1 >= Lo) andalso (L_1 =< Hi)) of
                    true ->
                        xa_be_x64_ddb_index_bs(
                            Rest,
                            TermP,
                            AllM,
                            i64_vec_set(Sb, al_wrap((L_1 - Lo)), 1),
                            Lo,
                            Hi,
                            AddrM1,
                            Dead1_1,
                            Tramps
                        );
                    false ->
                        xa_be_x64_ddb_index_bs(
                            Rest,
                            TermP,
                            case (al_truthy(xa_be_x64_peep_local_lbl_p(L_1)) andalso (not maps:is_key(L_1, AllM))) of
                                true -> al_put(AllM, L_1, true);
                                false -> AllM
                            end,
                            Sb,
                            Lo,
                            Hi,
                            AddrM1,
                            Dead1_1,
                            Tramps
                        )
                end;
                AlCase_2 when AlCase_2 =:= 21; AlCase_2 =:= 60; AlCase_2 =:= 75 -> xa_be_x64_ddb_index_bs(
                    Rest,
                    true,
                    AllM,
                    Sb,
                    Lo,
                    Hi,
                    AddrM,
                    case (al_truthy(AfterTerm) andalso
                        ((Dead =:= nil orelse Dead =:= []) orelse (not (al_car(Dead) =:= 'unlabeled-dead')))) of
                        true -> al_cons('unlabeled-dead', Dead);
                        false -> Dead
                    end,
                    Tramps
                );
                AlCase_3 when AlCase_3 =:= 51; AlCase_3 =:= 191; AlCase_3 =:= 267 -> xa_be_x64_ddb_index_bs(Rest, AfterTerm, AllM, Sb, Lo, Hi, AddrM, Dead, Tramps);
                _ -> xa_be_x64_ddb_index_bs(
                    Rest,
                    nil,
                    AllM,
                    Sb,
                    Lo,
                    Hi,
                    AddrM,
                    case (al_truthy(AfterTerm) andalso
                        ((Dead =:= nil orelse Dead =:= []) orelse (not (al_car(Dead) =:= 'unlabeled-dead')))) of
                        true -> al_cons('unlabeled-dead', Dead);
                        false -> Dead
                    end,
                    Tramps
                )
            end
    end.

%% Marks the fixnum labels of `ks` within `lo..hi` in `sb` (the jump-table seed labels of xa-be-x64-ddb-index-bs).
% local
% !unique: Sb: !i64-vec, -> !i64-vec
% -spec xa_be_x64_ddb_seed_bits(any(), list(integer()), integer(), integer()) -> list(integer()).
xa_be_x64_ddb_seed_bits(Ks, Sb, Lo, Hi) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Sb;
        false -> case al_truthy(begin
            K = al_car(Ks),
            (is_number(K) andalso (K >= Lo) andalso (K =< Hi))
        end) of
            true -> xa_be_x64_ddb_seed_bits(al_cdr(Ks), i64_vec_set(Sb, al_wrap((al_car(Ks) - Lo)), 1), Lo, Hi);
            false -> xa_be_x64_ddb_seed_bits(al_cdr(Ks), Sb, Lo, Hi)
        end
    end.

%% Check none of `candidates` occur in the referenced set of xa-be-x64-ddb-index-bs (`sb` for `lo..hi`, else `refs`).
xa_be_x64_ddb_unreferenced_bs_p(Candidates, Refs, Sb, Lo, Hi) ->
    case (Candidates =:= nil orelse Candidates =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            C = al_car(Candidates),
            (not al_truthy(case (is_number(C) andalso (C >= Lo) andalso (C =< Hi)) of
            true -> (al_at(Sb, al_wrap((C - Lo))) =:= 1);
            false -> maps:is_key(C, Refs)
        end))
        end) of
            true -> true;
            false -> xa_be_x64_ddb_unreferenced_bs_p(al_cdr(Candidates), Refs, Sb, Lo, Hi)
        end
    end.

%% True if any label in `lbls` is non-local or present in `root-m` (jump-table target or address-taken handler).
xa_be_x64_ddb_root_lbls_p(Lbls, RootM) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            L = al_nth(1, al_car(Lbls)),
            ((not al_truthy(xa_be_x64_peep_local_lbl_p(L))) orelse maps:is_key(L, RootM))
        end) of
            true -> true;
            false -> xa_be_x64_ddb_root_lbls_p(al_cdr(Lbls), RootM)
        end
    end.

%% Seed BFS worklist and reachable `!map` with entry block 0 plus all non-local/data-ref/address-taken root blocks,
%% then run `xa-be-x64-ddb-bfs` directly to keep `reach` uniquely owned (`!map`).
% !unique: Reach: !map
% -spec xa_be_x64_ddb_seed(any(), any(), any(), any(), any(), any(), map()) -> any().
xa_be_x64_ddb_seed(Blks, I, Nb, RootM, L2b, Work, Reach) ->
    case (I >= Nb) of
        true -> xa_be_x64_ddb_bfs(Blks, Nb, L2b, Work, Reach);
        false -> case ((I =:= 0) orelse al_truthy(xa_be_x64_ddb_root_lbls_p(al_at(al_at(Blks, I), 1), RootM))) of
            true -> xa_be_x64_ddb_seed(Blks, al_wrap((I + 1)), Nb, RootM, L2b, al_cons(I, Work), al_put(Reach, I, true));
            false -> xa_be_x64_ddb_seed(Blks, al_wrap((I + 1)), Nb, RootM, L2b, Work, Reach)
        end
    end.

%% Iterative BFS over local CFG edges computing the exact `!map` of reachable block ids.
% !unique: Reach: !map
% -spec xa_be_x64_ddb_bfs(any(), any(), any(), any(), map()) -> any().
xa_be_x64_ddb_bfs(Blks, Nb, L2b, Work, Reach) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> Reach;
        false ->
            Bid = al_car(Work),
            B = al_at(Blks, Bid),
            xa_be_x64_ddb_bfs_ins(
                al_at(B, 2),
                al_at(B, 3),
                al_wrap((Bid + 1)),
                Blks,
                Nb,
                L2b,
                al_cdr(Work),
                Reach
            )
    end.

%% Walks one block's reversed instructions pushing unseen local branch/jump targets onto BFS `work` and `!map` `reach`.
% local
% !unique: Reach: !map
% -spec xa_be_x64_ddb_bfs_ins(any(), any(), any(), any(), any(), any(), any(), map()) -> any().
xa_be_x64_ddb_bfs_ins(RevIns, FtP, FtId, Blks, Nb, L2b, Work, Reach) ->
    case (RevIns =:= nil orelse RevIns =:= []) of
        true ->
            case (al_truthy(FtP) andalso (FtId < Nb) andalso (not maps:is_key(FtId, Reach))) of
                true -> xa_be_x64_ddb_bfs(Blks, Nb, L2b, al_cons(FtId, Work), al_put(Reach, FtId, true));
                false -> xa_be_x64_ddb_bfs(Blks, Nb, L2b, Work, Reach)
            end;
        false ->
            Ins = al_car(RevIns),
            Op = al_car(Ins),
            Tgt = case ((Op =:= 5) orelse (Op =:= 6)) of
                true -> al_nth(2, Ins);
                false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                    true -> al_nth(1, Ins);
                    false -> nil
                end
            end,
            Tbid = case (Tgt =:= nil orelse Tgt =:= []) of
                true -> nil;
                false -> maps:get(Tgt, L2b, nil)
            end,
            case ((not (Tbid =:= nil orelse Tbid =:= [])) andalso (not maps:is_key(Tbid, Reach))) of
                true ->
                    xa_be_x64_ddb_bfs_ins(
                        al_cdr(RevIns),
                        FtP,
                        FtId,
                        Blks,
                        Nb,
                        L2b,
                        al_cons(Tbid, Work),
                        al_put(Reach, Tbid, true)
                    );
                false -> xa_be_x64_ddb_bfs_ins(al_cdr(RevIns), FtP, FtId, Blks, Nb, L2b, Work, Reach)
            end
    end.

%% Emit reachable blocks back into a flat x86-64 IR list, keeping any bare `(51)` alignment directive
%% that `lv-split` separated immediately before a reachable block header.
xa_be_x64_ddb_emit(Blks, I, Nb, Reach, Acc) ->
    case (I >= Nb) of
        true -> lists:reverse(Acc);
        false -> case maps:is_key(I, Reach) of
            true -> B = al_at(Blks, I),
            _Th1 = Acc,
            _Th2 = xa_rev_prepend(al_at(B, 1), _Th1),
            _Th3 = xa_rev_prepend(lists:reverse(al_at(B, 2)), _Th2),
            xa_be_x64_ddb_emit(Blks, al_wrap((I + 1)), Nb, Reach, _Th3);
            false -> case ((al_wrap((I + 1)) < Nb) andalso
                maps:is_key(al_wrap((I + 1)), Reach) andalso
                al_truthy(begin
                    B_1 = al_at(Blks, I),
                    (al_null(al_at(B_1, 1)) andalso
                        ((al_at(B_1, 2) =:= [[51]]) orelse
                            (al_at(B_1, 2) =:= [[191]]) orelse
                            (al_at(B_1, 2) =:= [[267]])))
                end)) of
                true -> xa_be_x64_ddb_emit(
                    Blks,
                    al_wrap((I + 1)),
                    Nb,
                    Reach,
                    al_cons(al_car(al_at(al_at(Blks, I), 2)), Acc)
                );
                false -> xa_be_x64_ddb_emit(Blks, al_wrap((I + 1)), Nb, Reach, Acc)
            end
        end
    end.

%% Exclude address-taken trampoline labels and caller-supplied roots from threading.
% local
xa_be_x64_ddb_prune_tramps(Labels, RootM, Tramps) ->
    case (Labels =:= nil orelse Labels =:= []) of
        true -> Tramps;
        false ->
            L = al_car(Labels),
            xa_be_x64_ddb_prune_tramps(
                al_cdr(Labels),
                RootM,
                case maps:is_key(L, RootM) of
                    true -> maps:remove(L, Tramps);
                    false -> Tramps
                end
            )
    end.

%% Resolve local trampoline chain `L -> tramp-m[L] -> ...` with bounded fuel (safe on cycles).
xa_be_x64_ddb_resolve(Lbl, TrampM, Fuel) ->
    case ((Fuel =< 0) orelse (not maps:is_key(Lbl, TrampM))) of
        true -> Lbl;
        false ->
            Nxt = maps:get(Lbl, TrampM, nil),
            case (Nxt =:= Lbl) of
                true -> Lbl;
                false -> xa_be_x64_ddb_resolve(Nxt, TrampM, al_wrap((Fuel - 1)))
            end
    end.

%% Rewrite `(5/6 cc L)` and `(7/8 L)` through `tramp-m`, returning `(cons rewritten-ir changed-p)`.
xa_be_x64_ddb_apply_tramps(Xs, TrampM, Chg, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Acc), Chg);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (((Op =:= 5) orelse (Op =:= 6)) andalso maps:is_key(al_nth(2, Ins), TrampM)) of
                true -> Nt = xa_be_x64_ddb_resolve(al_nth(2, Ins), TrampM, 8),
                case (Nt =:= al_nth(2, Ins)) of
                    true -> xa_be_x64_ddb_apply_tramps(al_cdr(Xs), TrampM, Chg, al_cons(Ins, Acc));
                    false -> xa_be_x64_ddb_apply_tramps(al_cdr(Xs), TrampM, true, al_cons([Op, al_nth(1, Ins), Nt], Acc))
                end;
                false -> case (((Op =:= 7) orelse (Op =:= 8)) andalso maps:is_key(al_nth(1, Ins), TrampM)) of
                    true -> Nt_1 = xa_be_x64_ddb_resolve(al_nth(1, Ins), TrampM, 8),
                    case (Nt_1 =:= al_nth(1, Ins)) of
                        true -> xa_be_x64_ddb_apply_tramps(al_cdr(Xs), TrampM, Chg, al_cons(Ins, Acc));
                        false -> xa_be_x64_ddb_apply_tramps(al_cdr(Xs), TrampM, true, al_cons([Op, Nt_1], Acc))
                    end;
                    false -> xa_be_x64_ddb_apply_tramps(al_cdr(Xs), TrampM, Chg, al_cons(Ins, Acc))
                end
            end
    end.

%% Thread empty local trampolines and remove unreachable local basic blocks (such as 0-indegree trampolines or dead
%% exits left after branch folding, jump threading, shrink-wrapping, or external-tailcall rewrites) so ACR CFG
%% verification sees no orphan roots and `xa-peephole-o2` leaves no dead trampoline blocks behind.
xa_be_x64_drop_dead_blks(Ir, Ref0) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> Ir;
        false ->
            R0 = case (Ref0 =:= nil orelse Ref0 =:= []) of
                true -> #{};
                false -> Ref0
            end,
            Rg = xa_be_x64_peep_def_lbl_span(Ir, 0, 0, nil),
            BsP = ((not (Rg =:= nil orelse Rg =:= [])) andalso (al_wrap((al_cdr(Rg) - al_car(Rg))) =< 65535)),
            Lo = case al_truthy(BsP) of
                true -> al_car(Rg);
                false -> 0
            end,
            Hi = case al_truthy(BsP) of
                true -> al_cdr(Rg);
                false -> -1
            end,
            Idx = case al_truthy(BsP) of
                true ->
                    xa_be_x64_ddb_index_bs(
                        Ir,
                        nil,
                        R0,
                        xa_be_x64_ddb_seed_bits(
                            case (al_len(R0) =:= 0) of
                                true -> nil;
                                false -> maps:keys(R0)
                            end,
                            al_vec(lists:duplicate(al_wrap((al_wrap((Hi - Lo)) + 1)), 0)),
                            Lo,
                            Hi
                        ),
                        Lo,
                        Hi,
                        R0,
                        nil,
                        #{}
                    );
                false -> xa_be_x64_ddb_index(Ir, nil, R0, R0, nil, #{})
            end,
            Tm0 = al_nth(3, Idx),
            Tm = case (al_len(Tm0) =:= 0) of
                true -> Tm0;
                false -> xa_be_x64_ddb_prune_tramps(maps:keys(Tm0), al_nth(1, Idx), Tm0)
            end,
            Tr = case (al_len(Tm) =:= 0) of
                true -> [Ir];
                false -> xa_be_x64_ddb_apply_tramps(Ir, Tm, nil, nil)
            end,
            Ir1 = al_car(Tr),
            case (not (al_truthy(al_cdr(Tr)) orelse
                al_truthy(case al_truthy(BsP) of
                    true -> xa_be_x64_ddb_unreferenced_bs_p(al_nth(2, Idx), al_nth(0, Idx), al_nth(4, Idx), Lo, Hi);
                    false -> xa_air_r2u_has_ext_p(al_nth(2, Idx), al_nth(0, Idx))
                end))) of
                true -> Ir1;
                false ->
                    Sp = xa_be_x64_lv_split(Ir1, nil, nil, 0, nil, nil, nil, nil, nil, #{}),
                    BlksRaw = al_nth(0, Sp),
                    L2b = al_nth(1, Sp),
                    case (BlksRaw =:= nil orelse BlksRaw =:= []) of
                        true -> Ir1;
                        false ->
                            Blks = xa_air_list_to_vec(BlksRaw),
                            Nb = al_len(Blks),
                            Reach = xa_be_x64_ddb_seed(Blks, 0, Nb, al_nth(1, Idx), L2b, nil, #{}),
                            case (al_len(Reach) =:= Nb) of
                                true -> Ir1;
                                false -> xa_be_x64_ddb_emit(Blks, 0, Nb, Reach, nil)
                            end
                    end
            end
    end.

%% Hoist single-predecessor cold edge stubs into their unique target blocks and collapse exposed fallthrough branches.
xa_be_x64_post_lv_br_clean(Ir, Ref0, ColdFirst, CountedP) ->
    KeepLbl = case ((is_list(ColdFirst) andalso ColdFirst =/= []) andalso (al_car(ColdFirst) =:= 0)) of
        true -> al_nth(1, ColdFirst);
        false -> nil
    end,
    Bc1 = xa_be_x64_br_clean(Ir),
    Ir1 = al_car(Bc1),
    Cands = case al_truthy(al_cdr(Bc1)) of
        true -> xa_be_x64_stub_candidates(Ir1, nil, KeepLbl, nil);
        false -> nil
    end,
    Ir2 = case (Cands =:= nil orelse Cands =:= []) of
        true -> Ir1;
        false ->
            Sc = xa_be_x64_stub_scan(Ir1, nil, #{}, #{}, Ref0),
            Col = xa_be_x64_stub_collect(Cands, al_nth(0, Sc), al_nth(1, Sc), al_nth(2, Sc), #{}, #{}, #{}, #{}),
            case (al_len(al_nth(0, Col)) =:= 0) of
                true -> Ir1;
                false -> al_car(xa_be_x64_br_clean(xa_be_x64_stub_rewrite(Ir1, al_nth(0, Col), al_nth(1, Col), al_nth(2, Col), nil)))
            end
    end,
    xa_be_x64_drop_dead_blks(
        Ir2,
        case (KeepLbl =:= nil orelse KeepLbl =:= []) of
            true -> Ref0;
            false ->
                al_put(case (Ref0 =:= nil orelse Ref0 =:= []) of
            true -> #{};
            false -> Ref0
        end, KeepLbl, true)
        end
    ).

%% Mark an 8-byte aligned range `[off .. off + n - 8]` in `used-m` for dead stack-slot store analysis.
xa_be_x64_dss_mark_span(Off, N, UsedM) ->
    case (N =< 0) of
        true -> UsedM;
        false ->
            xa_be_x64_dss_mark_span(
                al_wrap((Off + 8)),
                al_wrap((N - 8)),
                case maps:is_key(Off, UsedM) of
                    true -> UsedM;
                    false -> al_put(UsedM, Off, true)
                end
            )
    end.

%% Mark the `[rbp - 8q]` save slot of one no-heap-regs header field `q` (`2..6`, `0` = none) in `used-m`.
% local
xa_be_x64_dss_nhr_q(Q, UsedM) ->
    case ((Q >= 2) andalso (Q =< 6)) of
        true -> al_put(UsedM, al_wrap((0 - al_wrap((Q bsl 3)))), true);
        false -> UsedM
    end.

%% Mark the `r12`/`r13` save slots a `push-i` no-heap-regs header `0x5A5A5A00 | (q12 << 4) | q13` declares: on an error
%% trap rt_restore_heap_regs reloads `r12`/`r13` from them, so their saves stay live after the epilogue reload is folded.
% local
xa_be_x64_dss_nhr_mark(H, UsedM) ->
    case (is_number(H) andalso ((H band -256) =:= 1515870720)) of
        true -> xa_be_x64_dss_nhr_q((H band 15), xa_be_x64_dss_nhr_q(((H bsr 4) band 15), UsedM));
        false -> UsedM
    end.

%% Scan IR for all read/address-taken `[rbp + off]` slots (including the no-heap-regs header save slots, see
%% xa-be-x64-dss-nhr-mark); returns `'bail` if an unaligned negative-rbp access or an `lea` targeting the raw/tmp region
%% `[safe-slot-min, gc-floor)` escapes.
xa_be_x64_dss_scan_ex(Xs, GcFloor, SafeSlotMin, UsedM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> UsedM;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case Op of
                20 -> xa_be_x64_dss_scan_ex(
                    al_cdr(Xs),
                    GcFloor,
                    SafeSlotMin,
                    xa_be_x64_dss_nhr_mark(al_nth(1, Ins), UsedM)
                );
                AlCase_1 when AlCase_1 =:= 2; AlCase_1 =:= 38; AlCase_1 =:= 135; AlCase_1 =:= 143; AlCase_1 =:= 245; AlCase_1 =:= 261 -> case (al_nth(2, Ins) =:= 5) of
                    true ->
                        Off = al_nth(3, Ins),
                        case (Off < 0) of
                            true ->
                                case (not ((Off band 7) =:= 0)) of
                                    true -> bail;
                                    false ->
                                        xa_be_x64_dss_scan_ex(
                                            al_cdr(Xs),
                                            GcFloor,
                                            SafeSlotMin,
                                            case maps:is_key(Off, UsedM) of
                                                true -> UsedM;
                                                false -> al_put(UsedM, Off, true)
                                            end
                                        )
                                end;
                            false -> xa_be_x64_dss_scan_ex(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM)
                        end;
                    false -> xa_be_x64_dss_scan_ex(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM)
                end;
                AlCase_2 when AlCase_2 =:= 95; AlCase_2 =:= 114 -> case ((al_nth(2, Ins) =:= 5) andalso (al_nth(3, Ins) < 0)) of
                    true ->
                        case (not ((al_nth(3, Ins) band 7) =:= 0)) of
                            true -> bail;
                            false -> xa_be_x64_dss_scan_ex(al_cdr(Xs), GcFloor, SafeSlotMin, al_put(UsedM, al_nth(3, Ins), true))
                        end;
                    false -> xa_be_x64_dss_scan_ex(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM)
                end;
                AlCase_3 when AlCase_3 =:= 81; AlCase_3 =:= 97; AlCase_3 =:= 111; AlCase_3 =:= 126; AlCase_3 =:= 134; AlCase_3 =:= 171 -> case ((al_nth(2, Ins) =:= 5) andalso (al_nth(3, Ins) < 0)) of
                    true ->
                        case (not ((al_nth(3, Ins) band 7) =:= 0)) of
                            true -> bail;
                            false ->
                                xa_be_x64_dss_scan_ex(
                                    al_cdr(Xs),
                                    GcFloor,
                                    SafeSlotMin,
                                    xa_be_x64_dss_mark_span(al_nth(3, Ins), 16, UsedM)
                                )
                        end;
                    false -> xa_be_x64_dss_scan_ex(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM)
                end;
                AlCase_4 when AlCase_4 =:= 106; AlCase_4 =:= 121; AlCase_4 =:= 127 -> case ((al_nth(2, Ins) =:= 5) andalso (al_nth(3, Ins) < 0)) of
                    true ->
                        case (not ((al_nth(3, Ins) band 7) =:= 0)) of
                            true -> bail;
                            false ->
                                xa_be_x64_dss_scan_ex(
                                    al_cdr(Xs),
                                    GcFloor,
                                    SafeSlotMin,
                                    xa_be_x64_dss_mark_span(al_nth(3, Ins), 32, UsedM)
                                )
                        end;
                    false -> xa_be_x64_dss_scan_ex(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM)
                end;
                AlCase_5 when AlCase_5 =:= 98; AlCase_5 =:= 151 -> case ((al_nth(1, Ins) =:= 5) andalso (al_nth(2, Ins) < 0)) of
                    true ->
                        case (not ((al_nth(2, Ins) band 7) =:= 0)) of
                            true -> bail;
                            false ->
                                xa_be_x64_dss_scan_ex(
                                    al_cdr(Xs),
                                    GcFloor,
                                    SafeSlotMin,
                                    xa_be_x64_dss_mark_span(al_nth(2, Ins), 16, UsedM)
                                )
                        end;
                    false -> xa_be_x64_dss_scan_ex(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM)
                end;
                AlCase_6 when AlCase_6 =:= 107; AlCase_6 =:= 122; AlCase_6 =:= 128 -> case ((al_nth(1, Ins) =:= 5) andalso (al_nth(2, Ins) < 0)) of
                    true ->
                        case (not ((al_nth(2, Ins) band 7) =:= 0)) of
                            true -> bail;
                            false ->
                                xa_be_x64_dss_scan_ex(
                                    al_cdr(Xs),
                                    GcFloor,
                                    SafeSlotMin,
                                    xa_be_x64_dss_mark_span(al_nth(2, Ins), 32, UsedM)
                                )
                        end;
                    false -> xa_be_x64_dss_scan_ex(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM)
                end;
                AlCase_7 when AlCase_7 =:= 39; AlCase_7 =:= 136; AlCase_7 =:= 144; AlCase_7 =:= 96; AlCase_7 =:= 115 -> case ((al_nth(1, Ins) =:= 5) andalso (al_nth(2, Ins) < 0)) of
                    true ->
                        case (not ((al_nth(2, Ins) band 7) =:= 0)) of
                            true -> bail;
                            false -> xa_be_x64_dss_scan_ex(al_cdr(Xs), GcFloor, SafeSlotMin, al_put(UsedM, al_nth(2, Ins), true))
                        end;
                    false -> xa_be_x64_dss_scan_ex(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM)
                end;
                14 -> case ((al_nth(2, Ins) =:= 5) andalso
                    (al_nth(3, Ins) < GcFloor) andalso
                    (al_nth(3, Ins) >= SafeSlotMin)) of
                    true -> bail;
                    false -> xa_be_x64_dss_scan_ex(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM)
                end;
                148 -> case ((al_nth(2, Ins) =:= 5) orelse (al_nth(3, Ins) =:= 5)) of
                    true -> bail;
                    false -> xa_be_x64_dss_scan_ex(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM)
                end;
                AlCase_8 when AlCase_8 =:= 40; AlCase_8 =:= 42; AlCase_8 =:= 44; AlCase_8 =:= 187; AlCase_8 =:= 196; AlCase_8 =:= 197; AlCase_8 =:= 120; AlCase_8 =:= 246; AlCase_8 =:= 247 -> case (al_nth(2, Ins) =:= 5) of
                    true -> bail;
                    false -> xa_be_x64_dss_scan_ex(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM)
                end;
                AlCase_9 when AlCase_9 =:= 41; AlCase_9 =:= 43; AlCase_9 =:= 45; AlCase_9 =:= 188; AlCase_9 =:= 190; AlCase_9 =:= 248; AlCase_9 =:= 72; AlCase_9 =:= 73; AlCase_9 =:= 74 -> case (al_nth(1, Ins) =:= 5) of
                    true -> bail;
                    false -> xa_be_x64_dss_scan_ex(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM)
                end;
                210 -> case ((al_nth(2, Ins) =:= 5) orelse (al_nth(3, Ins) =:= 5)) of
                    true -> bail;
                    false -> xa_be_x64_dss_scan_ex(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM)
                end;
                211 -> case ((al_nth(1, Ins) =:= 5) orelse (al_nth(2, Ins) =:= 5)) of
                    true -> bail;
                    false -> xa_be_x64_dss_scan_ex(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM)
                end;
                _ -> xa_be_x64_dss_scan_ex(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM)
            end
    end.

%% Drop stores `(3 5 off r)` / `(142 5 off imm)` to raw/tmp slots strictly below `gc-floor` that are never read.
xa_be_x64_dss_filter(Xs, GcFloor, SafeSlotMin, UsedM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (((Op =:= 3) orelse (Op =:= 142)) andalso
                (al_nth(1, Ins) =:= 5) andalso
                al_truthy(begin
                    Off = al_nth(2, Ins),
                    ((Off < GcFloor) andalso (Off >= SafeSlotMin) andalso (not maps:is_key(Off, UsedM)))
                end)) of
                true -> xa_be_x64_dss_filter(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM, Acc);
                false -> xa_be_x64_dss_filter(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM, al_cons(Ins, Acc))
            end
    end.

%% Collect `nhr` `r12`/`r13` pinned save slots from op `20` (`push-i 0x5A5A5A..`) so intra-block DSE never drops them.
% local
xa_be_x64_dss_pin_scan(Xs, PinM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> PinM;
        false ->
            Ins = al_car(Xs),
            xa_be_x64_dss_pin_scan(
                al_cdr(Xs),
                case (al_car(Ins) =:= 20) of
                    true -> xa_be_x64_dss_nhr_mark(al_nth(1, Ins), PinM);
                    false -> PinM
                end
            )
    end.

%% Remove slots in `[off .. off + n - 8]` from `dead-m` (an intervening load of any slot in the span keeps earlier stores live).
% local
xa_be_x64_dss_del_span(Off, N, DeadM) ->
    case (N =< 0) of
        true -> DeadM;
        false ->
            xa_be_x64_dss_del_span(
                al_wrap((Off + 8)),
                al_wrap((N - 8)),
                case maps:is_key(Off, DeadM) of
                    true -> maps:remove(Off, DeadM);
                    false -> DeadM
                end
            )
    end.

%% Backward straight-line intra-block DSE over safe non-GC spill slots `[safe-slot-min, gc-floor)` (caller already
%% verified via `xa-be-x64-dss-scan-ex` != `'bail` that no `rbp` address escapes or unaligned negative-rbp access exists).
%% Resets `dead-m` at every control-flow/call/trap/div boundary and excludes `pin-m` (`nhr` trap-reload slots).
% local
xa_be_x64_dss_intra_rev(Rxs, GcFloor, SafeSlotMin, PinM, DeadM, Acc, Chg) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> al_cons(Acc, Chg);
        false ->
            Ins = al_car(Rxs),
            Op = al_car(Ins),
            Rest = al_cdr(Rxs),
            case Op of
                AlCase_1 when AlCase_1 =:= 3; AlCase_1 =:= 142 -> case (al_nth(1, Ins) =:= 5) of
                    true ->
                        Off = al_nth(2, Ins),
                        case ((Off < GcFloor) andalso (Off >= SafeSlotMin) andalso (not maps:is_key(Off, PinM))) of
                            true ->
                                case maps:is_key(Off, DeadM) of
                                    true -> xa_be_x64_dss_intra_rev(Rest, GcFloor, SafeSlotMin, PinM, DeadM, Acc, true);
                                    false ->
                                        xa_be_x64_dss_intra_rev(
                                            Rest,
                                            GcFloor,
                                            SafeSlotMin,
                                            PinM,
                                            al_put(DeadM, Off, true),
                                            al_cons(Ins, Acc),
                                            Chg
                                        )
                                end;
                            false -> xa_be_x64_dss_intra_rev(Rest, GcFloor, SafeSlotMin, PinM, DeadM, al_cons(Ins, Acc), Chg)
                        end;
                    false -> xa_be_x64_dss_intra_rev(Rest, GcFloor, SafeSlotMin, PinM, DeadM, al_cons(Ins, Acc), Chg)
                end;
                AlCase_2 when AlCase_2 =:= 2; AlCase_2 =:= 38; AlCase_2 =:= 135; AlCase_2 =:= 143; AlCase_2 =:= 245; AlCase_2 =:= 261; AlCase_2 =:= 95; AlCase_2 =:= 114 -> D1 = case ((al_nth(2, Ins) =:= 5) andalso maps:is_key(al_nth(3, Ins), DeadM)) of
                    true -> maps:remove(al_nth(3, Ins), DeadM);
                    false -> DeadM
                end,
                xa_be_x64_dss_intra_rev(Rest, GcFloor, SafeSlotMin, PinM, D1, al_cons(Ins, Acc), Chg);
                AlCase_3 when AlCase_3 =:= 81; AlCase_3 =:= 97; AlCase_3 =:= 111; AlCase_3 =:= 126; AlCase_3 =:= 134; AlCase_3 =:= 171 -> D1_1 = case (al_nth(2, Ins) =:= 5) of
                    true -> xa_be_x64_dss_del_span(al_nth(3, Ins), 16, DeadM);
                    false -> DeadM
                end,
                xa_be_x64_dss_intra_rev(Rest, GcFloor, SafeSlotMin, PinM, D1_1, al_cons(Ins, Acc), Chg);
                AlCase_4 when AlCase_4 =:= 106; AlCase_4 =:= 121; AlCase_4 =:= 127 -> D1_2 = case (al_nth(2, Ins) =:= 5) of
                    true -> xa_be_x64_dss_del_span(al_nth(3, Ins), 32, DeadM);
                    false -> DeadM
                end,
                xa_be_x64_dss_intra_rev(Rest, GcFloor, SafeSlotMin, PinM, D1_2, al_cons(Ins, Acc), Chg);
                AlCase_5 when AlCase_5 =:= 98; AlCase_5 =:= 151 -> D1_3 = case (al_nth(1, Ins) =:= 5) of
                    true -> xa_be_x64_dss_del_span(al_nth(2, Ins), 16, DeadM);
                    false -> DeadM
                end,
                xa_be_x64_dss_intra_rev(Rest, GcFloor, SafeSlotMin, PinM, D1_3, al_cons(Ins, Acc), Chg);
                AlCase_6 when AlCase_6 =:= 107; AlCase_6 =:= 122; AlCase_6 =:= 128 -> D1_4 = case (al_nth(1, Ins) =:= 5) of
                    true -> xa_be_x64_dss_del_span(al_nth(2, Ins), 32, DeadM);
                    false -> DeadM
                end,
                xa_be_x64_dss_intra_rev(Rest, GcFloor, SafeSlotMin, PinM, D1_4, al_cons(Ins, Acc), Chg);
                AlCase_7 when AlCase_7 =:= 39; AlCase_7 =:= 136; AlCase_7 =:= 144; AlCase_7 =:= 96; AlCase_7 =:= 115 -> D1_5 = case ((al_nth(1, Ins) =:= 5) andalso maps:is_key(al_nth(2, Ins), DeadM)) of
                    true -> maps:remove(al_nth(2, Ins), DeadM);
                    false -> DeadM
                end,
                xa_be_x64_dss_intra_rev(Rest, GcFloor, SafeSlotMin, PinM, D1_5, al_cons(Ins, Acc), Chg);
                AlCase_8 when AlCase_8 =:= 0; AlCase_8 =:= 5; AlCase_8 =:= 6; AlCase_8 =:= 7; AlCase_8 =:= 8; AlCase_8 =:= 9; AlCase_8 =:= 15; AlCase_8 =:= 20; AlCase_8 =:= 21; AlCase_8 =:= 51; AlCase_8 =:= 53; AlCase_8 =:= 54; AlCase_8 =:= 55; AlCase_8 =:= 59; AlCase_8 =:= 60; AlCase_8 =:= 63; AlCase_8 =:= 64; AlCase_8 =:= 65; AlCase_8 =:= 66; AlCase_8 =:= 67; AlCase_8 =:= 68; AlCase_8 =:= 71; AlCase_8 =:= 72; AlCase_8 =:= 73; AlCase_8 =:= 74; AlCase_8 =:= 75; AlCase_8 =:= 186; AlCase_8 =:= 191; AlCase_8 =:= 267; AlCase_8 =:= 238; AlCase_8 =:= 243; AlCase_8 =:= 244 -> xa_be_x64_dss_intra_rev(
                    Rest,
                    GcFloor,
                    SafeSlotMin,
                    PinM,
                    case (al_len(DeadM) =:= 0) of
                        true -> DeadM;
                        false -> #{}
                    end,
                    al_cons(Ins, Acc),
                    Chg
                );
                _ -> xa_be_x64_dss_intra_rev(Rest, GcFloor, SafeSlotMin, PinM, DeadM, al_cons(Ins, Acc), Chg)
            end
    end.

%% Assigns bit indices `0..k-1` (`k <= 58`, strictly within signed 61-bit fixnum) to all safe, non-pinned, read spill slots.
% local
xa_be_x64_dss_slot_bits(Ks, GcFloor, SafeSlotMin, PinM, Idx, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(Idx, M);
        false -> case (Idx >= 58) of
            true -> al_cons(-1, M);
            false -> Off = al_car(Ks),
            case ((Off < GcFloor) andalso (Off >= SafeSlotMin) andalso (not maps:is_key(Off, PinM))) of
                true ->
                    xa_be_x64_dss_slot_bits(
                        al_cdr(Ks),
                        GcFloor,
                        SafeSlotMin,
                        PinM,
                        al_wrap((Idx + 1)),
                        al_put(M, Off, Idx)
                    );
                false -> xa_be_x64_dss_slot_bits(al_cdr(Ks), GcFloor, SafeSlotMin, PinM, Idx, M)
            end
        end
    end.

%% Bitmask of tracked slots in `sm` overlapping `[off .. off + n - 8]`.
% local
% -spec xa_be_x64_dss_span_mask(any(), any(), any(), integer()) -> integer().
xa_be_x64_dss_span_mask(Off, N, Sm, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false ->
            B = maps:get(Off, Sm, nil),
            xa_be_x64_dss_span_mask(
                al_wrap((Off + 8)),
                al_wrap((N - 8)),
                Sm,
                case (B =:= nil orelse B =:= []) of
                    true -> Acc;
                    false -> (Acc bor al_wrap((1 bsl (B band 63))))
                end
            )
    end.

%% Bitmask of tracked spill slots READ by instruction `ins` (0 for non-rbp/non-read ops, -1 for `op 60` indirect jmp).
% local
% -spec xa_be_x64_dss_ins_read_mask(any(), any()) -> integer().
xa_be_x64_dss_ins_read_mask(Ins, Sm) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 2; AlCase_1 =:= 38; AlCase_1 =:= 135; AlCase_1 =:= 143; AlCase_1 =:= 245; AlCase_1 =:= 261; AlCase_1 =:= 95; AlCase_1 =:= 114 -> case (al_nth(2, Ins) =:= 5) of
            true ->
                B = maps:get(al_nth(3, Ins), Sm, nil),
                case (B =:= nil orelse B =:= []) of
                    true -> 0;
                    false -> al_wrap((1 bsl (B band 63)))
                end;
            false -> 0
        end;
        AlCase_2 when AlCase_2 =:= 81; AlCase_2 =:= 97; AlCase_2 =:= 111; AlCase_2 =:= 126; AlCase_2 =:= 134; AlCase_2 =:= 171 -> case (al_nth(2, Ins) =:= 5) of
            true -> xa_be_x64_dss_span_mask(al_nth(3, Ins), 16, Sm, 0);
            false -> 0
        end;
        AlCase_3 when AlCase_3 =:= 106; AlCase_3 =:= 121; AlCase_3 =:= 127 -> case (al_nth(2, Ins) =:= 5) of
            true -> xa_be_x64_dss_span_mask(al_nth(3, Ins), 32, Sm, 0);
            false -> 0
        end;
        AlCase_4 when AlCase_4 =:= 98; AlCase_4 =:= 151 -> case (al_nth(1, Ins) =:= 5) of
            true -> xa_be_x64_dss_span_mask(al_nth(2, Ins), 16, Sm, 0);
            false -> 0
        end;
        AlCase_5 when AlCase_5 =:= 107; AlCase_5 =:= 122; AlCase_5 =:= 128 -> case (al_nth(1, Ins) =:= 5) of
            true -> xa_be_x64_dss_span_mask(al_nth(2, Ins), 32, Sm, 0);
            false -> 0
        end;
        AlCase_6 when AlCase_6 =:= 39; AlCase_6 =:= 136; AlCase_6 =:= 144; AlCase_6 =:= 96; AlCase_6 =:= 115 -> case (al_nth(1, Ins) =:= 5) of
            true ->
                B_1 = maps:get(al_nth(2, Ins), Sm, nil),
                case (B_1 =:= nil orelse B_1 =:= []) of
                    true -> 0;
                    false -> al_wrap((1 bsl (B_1 band 63)))
                end;
            false -> 0
        end;
        60 -> -1;
        _ -> 0
    end.

%% Tracked spill-slot bit WRITTEN (killed) by `(3|142 5 off ...)`, or -1.
% local
% -spec xa_be_x64_dss_ins_kill_bit(any(), any()) -> integer().
xa_be_x64_dss_ins_kill_bit(Ins, Sm) ->
    Op = al_car(Ins),
    case (((Op =:= 3) orelse (Op =:= 142)) andalso (al_nth(1, Ins) =:= 5)) of
        true ->
            B = maps:get(al_nth(2, Ins), Sm, nil),
            case (B =:= nil orelse B =:= []) of
                true -> -1;
                false -> B
            end;
        false -> -1
    end.

%% Split flat MIR `xs` into basic blocks `(vec rev-insts succ-lbls fall-p)` and map `lbl -> bid`.
% local
% -spec xa_be_x64_dss_split(any(), integer(), any(), any(), any()) -> any().
xa_be_x64_dss_split(Xs, Bid, CurRev, LblM, Blks) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            Blks1 = case (CurRev =:= nil orelse CurRev =:= []) of
                true -> Blks;
                false -> al_cons(al_vec([CurRev, nil, nil]), Blks)
            end,
            al_cons(xa_air_list_to_vec(lists:reverse(Blks1)), LblM);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case (Op =:= 0) of
                true -> Blks1_1 = case (CurRev =:= nil orelse CurRev =:= []) of
                    true -> Blks;
                    false -> al_cons(al_vec([CurRev, nil, true]), Blks)
                end,
                Nbid = case (CurRev =:= nil orelse CurRev =:= []) of
                    true -> Bid;
                    false -> al_wrap((Bid + 1))
                end,
                xa_be_x64_dss_split(R1, Nbid, [Ins], al_put(LblM, al_nth(1, Ins), Nbid), Blks1_1);
                false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                    true -> xa_be_x64_dss_split(
                        R1,
                        al_wrap((Bid + 1)),
                        nil,
                        LblM,
                        al_cons(al_vec([al_cons(Ins, CurRev), [al_nth(2, Ins)], true]), Blks)
                    );
                    false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                        true -> xa_be_x64_dss_split(
                            R1,
                            al_wrap((Bid + 1)),
                            nil,
                            LblM,
                            al_cons(al_vec([al_cons(Ins, CurRev), [al_nth(1, Ins)], nil]), Blks)
                        );
                        false -> case ((Op =:= 21) orelse (Op =:= 60)) of
                            true -> xa_be_x64_dss_split(
                                R1,
                                al_wrap((Bid + 1)),
                                nil,
                                LblM,
                                al_cons(al_vec([al_cons(Ins, CurRev), nil, nil]), Blks)
                            );
                            false -> xa_be_x64_dss_split(R1, Bid, al_cons(Ins, CurRev), LblM, Blks)
                        end
                    end
                end
            end
    end.

%% Summarize reversed block instructions into `(cons use-mask kill-mask)` (`all-m` on indirect jmp `op 60`).
% local
% -spec xa_be_x64_dss_blk_uk(any(), any(), integer(), integer(), integer()) -> any().
xa_be_x64_dss_blk_uk(Rins, Sm, AllM, U, K) ->
    case (Rins =:= nil orelse Rins =:= []) of
        true -> al_cons(U, K);
        false ->
            Ins = al_car(Rins),
            Rm = xa_be_x64_dss_ins_read_mask(Ins, Sm),
            Kb = xa_be_x64_dss_ins_kill_bit(Ins, Sm),
            case (Rm < 0) of
                true -> xa_be_x64_dss_blk_uk(al_cdr(Rins), Sm, AllM, AllM, 0);
                false -> case (Kb >= 0) of
                    true -> Bm = al_wrap((1 bsl (Kb band 63))),
                    xa_be_x64_dss_blk_uk(al_cdr(Rins), Sm, AllM, (U band (AllM bxor Bm)), (K bor Bm));
                    false -> case (not (Rm =:= 0)) of
                        true -> xa_be_x64_dss_blk_uk(al_cdr(Rins), Sm, AllM, (U bor Rm), (K band (AllM bxor Rm)));
                        false -> xa_be_x64_dss_blk_uk(al_cdr(Rins), Sm, AllM, U, K)
                    end
                end
            end
    end.

%% Compute block summary vector `#(use kill succ-bids)` for every block `0..nb-1`.
% local
% -spec xa_be_x64_dss_prep(list(), integer(), integer(), any(), any(), integer(), any()) -> any().
xa_be_x64_dss_prep(Blks, B, Nb, LblM, Sm, AllM, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Bk = al_at(Blks, B),
            Uk = xa_be_x64_dss_blk_uk(al_at(Bk, 0), Sm, AllM, 0, 0),
            Sb0 = case (al_truthy(al_at(Bk, 2)) andalso (al_wrap((B + 1)) < Nb)) of
                true -> [al_wrap((B + 1))];
                false -> nil
            end,
            Sbs = xa_be_x64_dss_map_succs(al_at(Bk, 1), LblM, Sb0),
            xa_be_x64_dss_prep(
                Blks,
                al_wrap((B + 1)),
                Nb,
                LblM,
                Sm,
                AllM,
                al_cons(al_vec([al_car(Uk), al_cdr(Uk), Sbs]), Acc)
            )
    end.

% local
xa_be_x64_dss_map_succs(Lbls, LblM, Acc) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> Acc;
        false ->
            Id = maps:get(al_car(Lbls), LblM, nil),
            xa_be_x64_dss_map_succs(
                al_cdr(Lbls),
                LblM,
                case (Id =:= nil orelse Id =:= []) of
                    true -> Acc;
                    false -> al_cons(Id, Acc)
                end
            )
    end.

%% Union live-in masks of successor block ids `sbs`.
% local
% -spec xa_be_x64_dss_succ_live(any(), any(), integer()) -> integer().
xa_be_x64_dss_succ_live(Sbs, Lin, Acc) ->
    case (Sbs =:= nil orelse Sbs =:= []) of
        true -> Acc;
        false -> xa_be_x64_dss_succ_live(al_cdr(Sbs), Lin, (Acc bor al_at(Lin, al_car(Sbs))))
    end.

%% One backward liveness sweep over `nb-1..0`; returns `(cons lin chg)`.
% local
% -spec xa_be_x64_dss_fp_sweep(list(), integer(), integer(), any(), any()) -> any().
xa_be_x64_dss_fp_sweep(Sum, B, AllM, Lin, Chg) ->
    case (B < 0) of
        true -> al_cons(Lin, Chg);
        false ->
            Sb = al_at(Sum, B),
            Lo = xa_be_x64_dss_succ_live(al_at(Sb, 2), Lin, 0),
            Nv = (al_at(Sb, 0) bor (Lo band (AllM bxor al_at(Sb, 1)))),
            Ov = al_at(Lin, B),
            case (Nv =:= Ov) of
                true -> xa_be_x64_dss_fp_sweep(Sum, al_wrap((B - 1)), AllM, Lin, Chg);
                false -> xa_be_x64_dss_fp_sweep(Sum, al_wrap((B - 1)), AllM, i64_vec_set(Lin, B, Nv), true)
            end
    end.

%% Fail closed (`nil`) if backward liveness has not converged within `rounds` iterations.
% local
% -spec xa_be_x64_dss_fp(list(), integer(), integer(), integer(), any()) -> any().
xa_be_x64_dss_fp(Sum, Nb, AllM, Rounds, Lin) ->
    case (Rounds =< 0) of
        true -> nil;
        false ->
            R = xa_be_x64_dss_fp_sweep(Sum, al_wrap((Nb - 1)), AllM, Lin, nil),
            case al_truthy(al_cdr(R)) of
                true -> xa_be_x64_dss_fp(Sum, Nb, AllM, al_wrap((Rounds - 1)), al_car(R));
                false -> al_car(R)
            end
    end.

%% Filter one block backward using exact `live` bitmask; returns `(cons fwd-insts chg)`.
% local
% -spec xa_be_x64_dss_filt_blk(any(), any(), integer(), integer(), any(), any()) -> any().
xa_be_x64_dss_filt_blk(Rins, Sm, AllM, Live, Acc, Chg) ->
    case (Rins =:= nil orelse Rins =:= []) of
        true -> al_cons(Acc, Chg);
        false ->
            Ins = al_car(Rins),
            Rm = xa_be_x64_dss_ins_read_mask(Ins, Sm),
            Kb = xa_be_x64_dss_ins_kill_bit(Ins, Sm),
            case (Rm < 0) of
                true -> xa_be_x64_dss_filt_blk(al_cdr(Rins), Sm, AllM, AllM, al_cons(Ins, Acc), Chg);
                false -> case (Kb >= 0) of
                    true -> Bm = al_wrap((1 bsl (Kb band 63))),
                    case ((Live band Bm) =:= 0) of
                        true -> xa_be_x64_dss_filt_blk(al_cdr(Rins), Sm, AllM, Live, Acc, true);
                        false -> xa_be_x64_dss_filt_blk(al_cdr(Rins), Sm, AllM, (Live band (AllM bxor Bm)), al_cons(Ins, Acc), Chg)
                    end;
                    false -> case (not (Rm =:= 0)) of
                        true -> xa_be_x64_dss_filt_blk(al_cdr(Rins), Sm, AllM, (Live bor Rm), al_cons(Ins, Acc), Chg);
                        false -> xa_be_x64_dss_filt_blk(al_cdr(Rins), Sm, AllM, Live, al_cons(Ins, Acc), Chg)
                    end
                end
            end
    end.

% local
% -spec xa_be_x64_dss_rebuild(list(), list(), integer(), any(), integer(), any(), any(), any()) -> any().
xa_be_x64_dss_rebuild(Blks, Sum, B, Sm, AllM, Lin, Acc, Chg) ->
    case (B < 0) of
        true -> al_cons(Acc, Chg);
        false ->
            Lo = xa_be_x64_dss_succ_live(al_at(al_at(Sum, B), 2), Lin, 0),
            R = xa_be_x64_dss_filt_blk(al_at(al_at(Blks, B), 0), Sm, AllM, Lo, Acc, Chg),
            xa_be_x64_dss_rebuild(Blks, Sum, al_wrap((B - 1)), Sm, AllM, Lin, al_car(R), al_cdr(R))
    end.

%% True when any string operand of `args` is a local label defined in `lbl-m`.
% local
xa_be_x64_dss_args_ref_lbl_p(Args, LblM) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> nil;
        false -> case (is_list(al_car(Args)) andalso maps:is_key(al_car(Args), LblM)) of
            true -> true;
            false -> xa_be_x64_dss_args_ref_lbl_p(al_cdr(Args), LblM)
        end
    end.

%% True when any non-label/non-branch instruction in `xs` references a local label in `lbl-m`
%% (e.g. `h.catch.enter` taking a handler label via `op 15` or local continuations; indirect jump tables use `op 60`)
%% or updates the catch stack (`op 71` `mov gs:[208], r`).
% local
xa_be_x64_dss_has_addr_lbl_p(Xs, LblM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 0) orelse (Op =:= 5) orelse (Op =:= 6) orelse (Op =:= 7) orelse (Op =:= 8)) of
                true -> xa_be_x64_dss_has_addr_lbl_p(al_cdr(Xs), LblM);
                false -> case (((Op =:= 71) andalso (al_nth(1, Ins) =:= 208)) orelse
                    (((Op =:= 15) orelse (Op =:= 16)) andalso maps:is_key(al_nth(2, Ins), LblM)) orelse
                    (((Op =:= 17) orelse (Op =:= 47)) andalso
                        (maps:is_key(al_nth(1, Ins), LblM) orelse maps:is_key(al_nth(2, Ins), LblM))) orelse
                    al_truthy(xa_be_x64_dss_args_ref_lbl_p(al_cdr(Ins), LblM))) of
                    true -> true;
                    false -> xa_be_x64_dss_has_addr_lbl_p(al_cdr(Xs), LblM)
                end
            end
    end.

%% Run cross-block backward spill-slot DSE when <= 58 tracked slots exist and no local label has its address taken
%% (failing closed to intra-block DSE on catch handlers / jump tables / non-convergent CFGs).
% local
xa_be_x64_dss_cfg(Ir, GcFloor, SafeSlotMin, UsedM, PinM) ->
    Sb = xa_be_x64_dss_slot_bits(maps:keys(UsedM), GcFloor, SafeSlotMin, PinM, 0, #{}),
    K = al_car(Sb),
    Sm = al_cdr(Sb),
    case (K =< 0) of
        true ->
            R = xa_be_x64_dss_intra_rev(lists:reverse(Ir), GcFloor, SafeSlotMin, PinM, #{}, nil, nil),
            case al_truthy(al_cdr(R)) of
                true -> al_car(R);
                false -> Ir
            end;
        false ->
            AllM = al_wrap((al_wrap((1 bsl (K band 63))) - 1)),
            Sp = xa_be_x64_dss_split(Ir, 0, nil, #{}, nil),
            Blks = al_car(Sp),
            LblM = al_cdr(Sp),
            Nb = al_len(Blks),
            case al_truthy(xa_be_x64_dss_has_addr_lbl_p(Ir, LblM)) of
                true ->
                    R_1 = xa_be_x64_dss_intra_rev(lists:reverse(Ir), GcFloor, SafeSlotMin, PinM, #{}, nil, nil),
                    case al_truthy(al_cdr(R_1)) of
                        true -> al_car(R_1);
                        false -> Ir
                    end;
                false ->
                    Sum = xa_be_x64_dss_prep(Blks, 0, Nb, LblM, Sm, AllM, nil),
                    Lin = xa_be_x64_dss_fp(Sum, Nb, AllM, 32, al_vec(lists:duplicate(Nb, 0))),
                    case (Lin =:= nil orelse Lin =:= []) of
                        true ->
                            R_2 = xa_be_x64_dss_intra_rev(lists:reverse(Ir), GcFloor, SafeSlotMin, PinM, #{}, nil, nil),
                            case al_truthy(al_cdr(R_2)) of
                                true -> al_car(R_2);
                                false -> Ir
                            end;
                        false ->
                            Res = xa_be_x64_dss_rebuild(Blks, Sum, al_wrap((Nb - 1)), Sm, AllM, Lin, nil, nil),
                            case al_truthy(al_cdr(Res)) of
                                true -> al_car(Res);
                                false -> Ir
                            end
                    end
            end
    end.

%% Eliminate dead stores to non-GC raw/scratch stack slots (`off < gc-floor`, `off >= safe-slot-min`):
%% globally unread slots + cross-block backward liveness DSE (fallback: intra-block when > 58 spill slots or catch/addr label).
xa_be_x64_dead_slot_stores(Ir, Fr, SafeSlotMin, HasFpGetP) ->
    GcFloor = case al_truthy(xa_be_x64_fr_counted_p(Fr)) of
        true -> al_wrap((-8 - al_wrap((8 * xa_be_x64_fr_n_tot(Fr)))));
        false -> al_wrap((-8 - al_wrap((8 * xa_list_len(xa_be_x64_fr_saved_raw_offs(Fr))))))
    end,
    case (al_truthy(HasFpGetP) orelse
        al_truthy(xa_be_x64_fr_frameless_p(Fr)) orelse
        (SafeSlotMin >= GcFloor) orelse
        (al_wrap((0 - xa_be_x64_fr_tot_bytes(Fr))) >= GcFloor)) of
        true -> Ir;
        false ->
            UsedM = xa_be_x64_dss_scan_ex(Ir, GcFloor, SafeSlotMin, #{}),
            case (UsedM =:= bail) of
                true -> Ir;
                false ->
                    Ir1 = case al_truthy(xa_be_x64_dss_any_dead_p(Ir, GcFloor, SafeSlotMin, UsedM)) of
                        true -> xa_be_x64_dss_filter(Ir, GcFloor, SafeSlotMin, UsedM, nil);
                        false -> Ir
                    end,
                    PinM = xa_be_x64_dss_pin_scan(Ir1, #{}),
                    xa_be_x64_dss_cfg(Ir1, GcFloor, SafeSlotMin, UsedM, PinM)
            end
    end.

%% True when some store of `xs` is one `xa-be-x64-dss-filter` drops (so a function without any keeps its list).
xa_be_x64_dss_any_dead_p(Xs, GcFloor, SafeSlotMin, UsedM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 3) orelse (Op =:= 142)) of
                true ->
                    case (al_nth(1, Ins) =:= 5) of
                        true ->
                            begin
                                Off = al_nth(2, Ins),
                                ((Off < GcFloor) andalso (Off >= SafeSlotMin) andalso (not maps:is_key(Off, UsedM)))
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> true;
            false -> xa_be_x64_dss_any_dead_p(al_cdr(Xs), GcFloor, SafeSlotMin, UsedM)
        end
    end.

%% Drop every key `off` of `sm` whose 8-byte slot `[off, off+8)` overlaps `[d, d+w)`.
% local
xa_be_x64_nts_kill_ov(Ks, D, W, Sm) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Sm;
        false ->
            Off = al_car(Ks),
            xa_be_x64_nts_kill_ov(
                al_cdr(Ks),
                D,
                W,
                case ((D < al_wrap((Off + 8))) andalso (Off < al_wrap((D + W)))) of
                    true -> maps:remove(Off, Sm);
                    false -> Sm
                end
            )
    end.

%% Prove which dedicated scratch slots in `safe-m` are never upward-exposed in any block, never aliased by an `rbp`
%% escape `< gc-floor`, and never touched by narrow/FP/vector `rbp` ops. Returns the surviving slot map.
% local
xa_be_x64_nts_scan(Xs, GcFloor, SafeM, WrM) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (al_len(SafeM) =:= 0)) of
        true -> SafeM;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case Op of
                AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 21; AlCase_1 =:= 60; AlCase_1 =:= 75 -> xa_be_x64_nts_scan(R1, GcFloor, SafeM, #{});
                1 -> case (((al_nth(2, Ins) =:= 5) andalso (not (al_nth(1, Ins) =:= 4))) orelse
                    ((al_nth(2, Ins) =:= 4) andalso (not (al_nth(1, Ins) =:= 5)))) of
                    true -> #{};
                    false -> xa_be_x64_nts_scan(R1, GcFloor, SafeM, WrM)
                end;
                AlCase_2 when AlCase_2 =:= 3; AlCase_2 =:= 142 -> case (al_nth(1, Ins) =:= 5) of
                    true ->
                        D = al_nth(2, Ins),
                        case (((D band 7) =:= 0) andalso maps:is_key(D, SafeM)) of
                            true -> xa_be_x64_nts_scan(R1, GcFloor, SafeM, al_put(WrM, D, true));
                            false -> xa_be_x64_nts_scan(R1, GcFloor, xa_be_x64_nts_kill_ov(maps:keys(SafeM), D, 8, SafeM), WrM)
                        end;
                    false -> xa_be_x64_nts_scan(R1, GcFloor, SafeM, WrM)
                end;
                2 -> case (al_nth(2, Ins) =:= 5) of
                    true ->
                        D_1 = al_nth(3, Ins),
                        case (not ((D_1 band 7) =:= 0)) of
                            true -> xa_be_x64_nts_scan(R1, GcFloor, xa_be_x64_nts_kill_ov(maps:keys(SafeM), D_1, 8, SafeM), WrM);
                            false -> case (maps:is_key(D_1, SafeM) andalso (not maps:is_key(D_1, WrM))) of
                                true -> xa_be_x64_nts_scan(R1, GcFloor, maps:remove(D_1, SafeM), WrM);
                                false -> xa_be_x64_nts_scan(R1, GcFloor, SafeM, WrM)
                            end
                        end;
                    false -> xa_be_x64_nts_scan(R1, GcFloor, SafeM, WrM)
                end;
                AlCase_3 when AlCase_3 =:= 38; AlCase_3 =:= 95; AlCase_3 =:= 114; AlCase_3 =:= 135; AlCase_3 =:= 143; AlCase_3 =:= 245; AlCase_3 =:= 261 -> case (al_nth(2, Ins) =:= 5) of
                    true ->
                        xa_be_x64_nts_scan(
                            R1,
                            GcFloor,
                            xa_be_x64_nts_kill_ov(maps:keys(SafeM), al_nth(3, Ins), 8, SafeM),
                            WrM
                        );
                    false -> xa_be_x64_nts_scan(R1, GcFloor, SafeM, WrM)
                end;
                AlCase_4 when AlCase_4 =:= 39; AlCase_4 =:= 96; AlCase_4 =:= 115; AlCase_4 =:= 136; AlCase_4 =:= 144 -> case (al_nth(1, Ins) =:= 5) of
                    true ->
                        xa_be_x64_nts_scan(
                            R1,
                            GcFloor,
                            xa_be_x64_nts_kill_ov(maps:keys(SafeM), al_nth(2, Ins), 8, SafeM),
                            WrM
                        );
                    false -> xa_be_x64_nts_scan(R1, GcFloor, SafeM, WrM)
                end;
                AlCase_5 when AlCase_5 =:= 81; AlCase_5 =:= 97; AlCase_5 =:= 111; AlCase_5 =:= 126; AlCase_5 =:= 134; AlCase_5 =:= 171 -> case (al_nth(2, Ins) =:= 5) of
                    true ->
                        xa_be_x64_nts_scan(
                            R1,
                            GcFloor,
                            xa_be_x64_nts_kill_ov(maps:keys(SafeM), al_nth(3, Ins), 16, SafeM),
                            WrM
                        );
                    false -> xa_be_x64_nts_scan(R1, GcFloor, SafeM, WrM)
                end;
                AlCase_6 when AlCase_6 =:= 98; AlCase_6 =:= 151 -> case (al_nth(1, Ins) =:= 5) of
                    true ->
                        xa_be_x64_nts_scan(
                            R1,
                            GcFloor,
                            xa_be_x64_nts_kill_ov(maps:keys(SafeM), al_nth(2, Ins), 16, SafeM),
                            WrM
                        );
                    false -> xa_be_x64_nts_scan(R1, GcFloor, SafeM, WrM)
                end;
                AlCase_7 when AlCase_7 =:= 106; AlCase_7 =:= 121; AlCase_7 =:= 127 -> case (al_nth(2, Ins) =:= 5) of
                    true ->
                        xa_be_x64_nts_scan(
                            R1,
                            GcFloor,
                            xa_be_x64_nts_kill_ov(maps:keys(SafeM), al_nth(3, Ins), 32, SafeM),
                            WrM
                        );
                    false -> xa_be_x64_nts_scan(R1, GcFloor, SafeM, WrM)
                end;
                AlCase_8 when AlCase_8 =:= 107; AlCase_8 =:= 122; AlCase_8 =:= 128 -> case (al_nth(1, Ins) =:= 5) of
                    true ->
                        xa_be_x64_nts_scan(
                            R1,
                            GcFloor,
                            xa_be_x64_nts_kill_ov(maps:keys(SafeM), al_nth(2, Ins), 32, SafeM),
                            WrM
                        );
                    false -> xa_be_x64_nts_scan(R1, GcFloor, SafeM, WrM)
                end;
                14 -> case ((al_nth(2, Ins) =:= 4) orelse
                    ((al_nth(2, Ins) =:= 5) andalso
                        ((not is_number(al_nth(3, Ins))) orelse (al_nth(3, Ins) < GcFloor)))) of
                    true -> #{};
                    false -> xa_be_x64_nts_scan(R1, GcFloor, SafeM, WrM)
                end;
                148 -> case ((al_nth(2, Ins) =:= 5) orelse (al_nth(3, Ins) =:= 5) orelse (al_nth(2, Ins) =:= 4)) of
                    true -> #{};
                    false -> xa_be_x64_nts_scan(R1, GcFloor, SafeM, WrM)
                end;
                AlCase_9 when AlCase_9 =:= 40; AlCase_9 =:= 42; AlCase_9 =:= 44; AlCase_9 =:= 120; AlCase_9 =:= 187; AlCase_9 =:= 196; AlCase_9 =:= 197; AlCase_9 =:= 210; AlCase_9 =:= 246; AlCase_9 =:= 247 -> case ((al_nth(2, Ins) =:= 5) orelse (al_nth(3, Ins) =:= 5)) of
                    true -> #{};
                    false -> xa_be_x64_nts_scan(R1, GcFloor, SafeM, WrM)
                end;
                AlCase_10 when AlCase_10 =:= 41; AlCase_10 =:= 43; AlCase_10 =:= 45; AlCase_10 =:= 72; AlCase_10 =:= 73; AlCase_10 =:= 74; AlCase_10 =:= 188; AlCase_10 =:= 190; AlCase_10 =:= 211; AlCase_10 =:= 248 -> case ((al_nth(1, Ins) =:= 5) orelse (al_nth(2, Ins) =:= 5)) of
                    true -> #{};
                    false -> xa_be_x64_nts_scan(R1, GcFloor, SafeM, WrM)
                end;
                _ -> xa_be_x64_nts_scan(R1, GcFloor, SafeM, WrM)
            end
    end.

%% True when `ins` is a straight-line op inside a no-op `(3 5 off r) ... (2 r 5 off)` bracket that neither writes `r`
%% nor reads/writes `[rbp+off]` nor transfers control.
% local
xa_be_x64_nts_mid_ok_p(Ins, Off, R) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 10; AlCase_1 =:= 13; AlCase_1 =:= 22; AlCase_1 =:= 28; AlCase_1 =:= 263; AlCase_1 =:= 50; AlCase_1 =:= 51; AlCase_1 =:= 79; AlCase_1 =:= 94; AlCase_1 =:= 95; AlCase_1 =:= 114; AlCase_1 =:= 152; AlCase_1 =:= 168; AlCase_1 =:= 191; AlCase_1 =:= 267 -> true;
        AlCase_2 when AlCase_2 =:= 96; AlCase_2 =:= 115 -> (not (al_nth(1, Ins) =:= 5));
        AlCase_3 when AlCase_3 =:= 1; AlCase_3 =:= 4; AlCase_3 =:= 11; AlCase_3 =:= 12; AlCase_3 =:= 14; AlCase_3 =:= 15; AlCase_3 =:= 16; AlCase_3 =:= 23; AlCase_3 =:= 24; AlCase_3 =:= 25; AlCase_3 =:= 26; AlCase_3 =:= 27; AlCase_3 =:= 31; AlCase_3 =:= 32; AlCase_3 =:= 33; AlCase_3 =:= 34; AlCase_3 =:= 35; AlCase_3 =:= 36; AlCase_3 =:= 37; AlCase_3 =:= 38; AlCase_3 =:= 40; AlCase_3 =:= 42; AlCase_3 =:= 44; AlCase_3 =:= 56; AlCase_3 =:= 61; AlCase_3 =:= 62; AlCase_3 =:= 69; AlCase_3 =:= 70; AlCase_3 =:= 77; AlCase_3 =:= 78; AlCase_3 =:= 120; AlCase_3 =:= 135; AlCase_3 =:= 137; AlCase_3 =:= 138; AlCase_3 =:= 139; AlCase_3 =:= 141; AlCase_3 =:= 143; AlCase_3 =:= 148; AlCase_3 =:= 163; AlCase_3 =:= 183; AlCase_3 =:= 187; AlCase_3 =:= 189; AlCase_3 =:= 207; AlCase_3 =:= 245; AlCase_3 =:= 246; AlCase_3 =:= 247; AlCase_3 =:= 261; AlCase_3 =:= 266 -> D = al_nth(1, Ins),
        ((not (D =:= R)) andalso (not (D =:= 5)));
        2 -> D_1 = al_nth(1, Ins),
        ((not (D_1 =:= R)) andalso
            (not (D_1 =:= 5)) andalso
            ((not (al_nth(2, Ins) =:= 5)) orelse (not (al_nth(3, Ins) =:= Off))));
        AlCase_4 when AlCase_4 =:= 76; AlCase_4 =:= 140; AlCase_4 =:= 145 -> D_2 = al_nth(2, Ins),
        ((not (D_2 =:= R)) andalso (not (D_2 =:= 5)));
        _ -> nil
    end.

%% True when `[rbp+off]` (already proven non-live-in to every block) has no read before overwrite/block-end in `xs`.
% local
xa_be_x64_nts_after_dead_p(Off, Xs, Fuel) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (Fuel =< 0) of
            true -> nil;
            false -> Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 0) orelse
                (Op =:= 7) orelse
                (Op =:= 8) orelse
                (Op =:= 21) orelse
                (Op =:= 60) orelse
                (Op =:= 75)) of
                true -> true;
                false -> case (((Op =:= 3) orelse (Op =:= 142)) andalso
                    (al_nth(1, Ins) =:= 5) andalso
                    (al_nth(2, Ins) =:= Off)) of
                    true -> true;
                    false -> case ((Op =:= 2) andalso (al_nth(2, Ins) =:= 5) andalso (al_nth(3, Ins) =:= Off)) of
                        true -> nil;
                        false -> xa_be_x64_nts_after_dead_p(Off, al_cdr(Xs), al_wrap((Fuel - 1)))
                    end
                end
            end
        end
    end.

%% Match `(3 5 off r); M[0..16]; (2 r 5 off)` where `M` never writes `r` and `off` is dead after the reload.
% local
xa_be_x64_nts_match(Xs, Off, R, Rem, RevMid) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Ins = al_car(Xs),
            ((al_car(Ins) =:= 2) andalso
                (al_nth(1, Ins) =:= R) andalso
                (al_nth(2, Ins) =:= 5) andalso
                (al_nth(3, Ins) =:= Off))
        end) of
            true -> case al_truthy(xa_be_x64_nts_after_dead_p(Off, al_cdr(Xs), 64)) of
                true -> al_cons(lists:reverse(RevMid), al_cdr(Xs));
                false -> nil
            end;
            false -> case ((Rem =< 0) orelse (not al_truthy(xa_be_x64_nts_mid_ok_p(al_car(Xs), Off, R)))) of
                true -> nil;
                false -> xa_be_x64_nts_match(al_cdr(Xs), Off, R, al_wrap((Rem - 1)), al_cons(al_car(Xs), RevMid))
            end
        end
    end.

%% Bitmask of GPRs written by `ins` (used to detect whether `r` was already defined earlier in the function).
% local
xa_be_x64_nts_def_bit(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 1; AlCase_1 =:= 2; AlCase_1 =:= 4; AlCase_1 =:= 11; AlCase_1 =:= 12; AlCase_1 =:= 14; AlCase_1 =:= 15; AlCase_1 =:= 16; AlCase_1 =:= 19; AlCase_1 =:= 23; AlCase_1 =:= 24; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 29; AlCase_1 =:= 30; AlCase_1 =:= 31; AlCase_1 =:= 32; AlCase_1 =:= 33; AlCase_1 =:= 34; AlCase_1 =:= 35; AlCase_1 =:= 36; AlCase_1 =:= 37; AlCase_1 =:= 38; AlCase_1 =:= 40; AlCase_1 =:= 42; AlCase_1 =:= 44; AlCase_1 =:= 56; AlCase_1 =:= 57; AlCase_1 =:= 58; AlCase_1 =:= 61; AlCase_1 =:= 62; AlCase_1 =:= 67; AlCase_1 =:= 69; AlCase_1 =:= 70; AlCase_1 =:= 77; AlCase_1 =:= 78; AlCase_1 =:= 80; AlCase_1 =:= 84; AlCase_1 =:= 93; AlCase_1 =:= 120; AlCase_1 =:= 132; AlCase_1 =:= 135; AlCase_1 =:= 137; AlCase_1 =:= 138; AlCase_1 =:= 139; AlCase_1 =:= 141; AlCase_1 =:= 143; AlCase_1 =:= 148; AlCase_1 =:= 163; AlCase_1 =:= 183; AlCase_1 =:= 187; AlCase_1 =:= 189; AlCase_1 =:= 207; AlCase_1 =:= 245; AlCase_1 =:= 246; AlCase_1 =:= 247; AlCase_1 =:= 261; AlCase_1 =:= 266; AlCase_1 =:= 271; AlCase_1 =:= 272 -> D = al_nth(1, Ins),
        case (is_number(D) andalso (D >= 0) andalso (D =< 15)) of
            true -> al_wrap((1 bsl (D band 63)));
            false -> 0
        end;
        AlCase_2 when AlCase_2 =:= 76; AlCase_2 =:= 140; AlCase_2 =:= 145 -> D_1 = al_nth(2, Ins),
        case (is_number(D_1) andalso (D_1 >= 0) andalso (D_1 =< 15)) of
            true -> al_wrap((1 bsl (D_1 band 63)));
            false -> 0
        end;
        AlCase_3 when AlCase_3 =:= 9; AlCase_3 =:= 59 -> 1;
        _ -> 0
    end.

%% Rewrite `xs`, dropping every matched no-op temp-save/restore bracket over `safe-m` for a register `r` not yet
%% defined earlier in the function (preventing fake live-on-entry reads of uninitialized caller-saved GPRs).
% local
xa_be_x64_nts_rw(Xs, SafeM, DefM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            case ((al_car(Ins) =:= 3) andalso
                (al_nth(1, Ins) =:= 5) andalso
                maps:is_key(al_nth(2, Ins), SafeM) andalso
                (not (al_nth(3, Ins) =:= 4)) andalso
                (not (al_nth(3, Ins) =:= 5)) andalso
                ((DefM band al_wrap((1 bsl (al_nth(3, Ins) band 63)))) =:= 0)) of
                true ->
                    Hit = xa_be_x64_nts_match(al_cdr(Xs), al_nth(2, Ins), al_nth(3, Ins), 16, nil),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> xa_be_x64_nts_rw(al_cdr(Xs), SafeM, DefM, al_cons(Ins, Acc));
                        false -> xa_be_x64_nts_rw(al_cdr(Hit), SafeM, DefM, xa_rev_prepend(al_car(Hit), Acc))
                    end;
                false -> xa_be_x64_nts_rw(al_cdr(Xs), SafeM, (DefM bor xa_be_x64_nts_def_bit(Ins)), al_cons(Ins, Acc))
            end
    end.

%% Record aligned scratch slot `off` in `m` when it lies strictly below `gc-floor` and at or above `safe-slot-min`.
% local
xa_be_x64_nts_add_slot(M, Off, GcFloor, SafeSlotMin) ->
    case (is_number(Off) andalso
        (Off < GcFloor) andalso
        (Off >= SafeSlotMin) andalso
        ((Off band 7) =:= 0)) of
        true -> al_put(M, Off, true);
        false -> M
    end.

%% Eliminate post-liveness no-op scratch-slot save/restore brackets `(3 5 tmp r); M; (2 r 5 tmp)` whose body `M`
%% never modifies `r` (e.g. after peephole forwarding + liveness DCE deleted all scratch writes to `r`), so dead
%% uninitialized caller-saved GPRs are never falsely kept live-on-entry.
xa_be_x64_drop_noop_tmpsave(Ir, Fr, SafeSlotMin, HasFpGetP) ->
    GcFloor = case al_truthy(xa_be_x64_fr_counted_p(Fr)) of
        true -> al_wrap((-8 - al_wrap((8 * xa_be_x64_fr_n_tot(Fr)))));
        false -> -8
    end,
    case ((Ir =:= nil orelse Ir =:= []) orelse
        al_truthy(HasFpGetP) orelse
        al_truthy(xa_be_x64_fr_frameless_p(Fr)) orelse
        (SafeSlotMin >= GcFloor) orelse
        (al_wrap((0 - xa_be_x64_fr_tot_bytes(Fr))) >= GcFloor)) of
        true -> Ir;
        false ->
            M0 = xa_be_x64_nts_add_slot(#{}, xa_be_x64_fr_tmp0(Fr), GcFloor, SafeSlotMin),
            M1 = xa_be_x64_nts_add_slot(M0, xa_be_x64_fr_tmp1(Fr), GcFloor, SafeSlotMin),
            M2 = xa_be_x64_nts_add_slot(M1, xa_be_x64_fr_tmp2(Fr), GcFloor, SafeSlotMin),
            M3 = xa_be_x64_nts_add_slot(M2, xa_be_x64_fr_tmp3(Fr), GcFloor, SafeSlotMin),
            case (al_len(M3) =:= 0) of
                true -> Ir;
                false ->
                    SafeM = xa_be_x64_nts_scan(Ir, GcFloor, M3, #{}),
                    case (al_len(SafeM) =:= 0) of
                        true -> Ir;
                        false -> xa_be_x64_nts_rw(Ir, SafeM, 0, nil)
                    end
            end
    end.

%% Drop every lea fact `(d . (s . disp))` of alist `lm` that defines or reads register `r`.
xa_be_x64_lcse_kill(Lm, R, Acc) ->
    case (Lm =:= nil orelse Lm =:= []) of
        true -> Acc;
        false -> case ((al_car(al_car(Lm)) =:= R) orelse (al_car(al_cdr(al_car(Lm))) =:= R)) of
            true -> xa_be_x64_lcse_kill(al_cdr(Lm), R, Acc);
            false -> xa_be_x64_lcse_kill(al_cdr(Lm), R, al_cons(al_car(Lm), Acc))
        end
    end.

%% One pre-scan for the post-forward passes: returns `(list has-align16 lea-cse-worth jmp-targets)`, where
%% lea-cse-worth is true once `n` register-based `lea d, [s + disp]` (d != s, the only shape `xa-be-x64-lea-cse`
%% drops) have been seen and jmp-targets maps every label an unconditional `(7 L)` targets.
xa_be_x64_ll_prescan(Xs, N, A16, Jm) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [A16, (N =< 0), Jm];
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= 7) of
                true -> xa_be_x64_ll_prescan(al_cdr(Xs), N, A16, al_put(Jm, al_nth(1, Ins), true));
                false -> case ((Op =:= 51) orelse (Op =:= 191) orelse (Op =:= 267)) of
                    true -> xa_be_x64_ll_prescan(al_cdr(Xs), N, true, Jm);
                    false -> case ((Op =:= 14) andalso
                        (not (al_nth(1, Ins) =:= al_nth(2, Ins))) andalso
                        (not (al_nth(2, Ins) =:= 4)) andalso
                        (not (al_nth(2, Ins) =:= 5))) of
                        true -> xa_be_x64_ll_prescan(al_cdr(Xs), al_wrap((N - 1)), A16, Jm);
                        false -> xa_be_x64_ll_prescan(al_cdr(Xs), N, A16, Jm)
                    end
                end
            end
    end.

%% Forward redundant-`lea` elimination over the peepholed IR: `lea d, [s + disp]` is dropped when d already holds
%% exactly s + disp (the same lea executed earlier on every path, with neither d nor s written since). Facts survive
%% fallthrough-only labels and the fallthrough of a jcc, and are dropped at referenced labels, unconditional
%% transfers, calls and any instruction whose GPR writes are not known exactly.
xa_be_x64_lea_cse(Xs, Ref, Lm, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Op =:= 1) orelse (Op =:= 2) orelse (Op =:= 4)) of
                true -> xa_be_x64_lea_cse(
                    R1,
                    Ref,
                    case (Lm =:= nil orelse Lm =:= []) of
                        true -> Lm;
                        false -> xa_be_x64_lcse_kill(Lm, al_nth(1, Ins), nil)
                    end,
                    al_cons(Ins, Acc)
                );
                false -> case (Op =:= 3) of
                    true -> xa_be_x64_lea_cse(R1, Ref, Lm, al_cons(Ins, Acc));
                    false -> case (Op =:= 0) of
                        true -> xa_be_x64_lea_cse(
                            R1,
                            Ref,
                            case (maps:is_key(al_nth(1, Ins), Ref) orelse
                                (not al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins))))) of
                                true -> nil;
                                false -> Lm
                            end,
                            al_cons(Ins, Acc)
                        );
                        false -> case al_truthy(case Op of
                            AlCase_1 when AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 10; AlCase_1 =:= 13; AlCase_1 =:= 22; AlCase_1 =:= 28; AlCase_1 =:= 263; AlCase_1 =:= 51; AlCase_1 =:= 191; AlCase_1 =:= 267; AlCase_1 =:= 91 -> true;
                            _ -> nil
                        end) of
                            true -> xa_be_x64_lea_cse(R1, Ref, Lm, al_cons(Ins, Acc));
                            false -> case (Op =:= 14) of
                                true -> D = al_nth(1, Ins),
                                B = al_nth(2, Ins),
                                Disp = al_nth(3, Ins),
                                case ((not (D =:= B)) andalso
                                    (not (B =:= 4)) andalso
                                    (not (B =:= 5)) andalso
                                    al_truthy(begin
                                        H = xa_air_ra_alist_get_int(D, Lm),
                                        ((is_list(H) andalso H =/= []) andalso (al_car(H) =:= B) andalso (al_cdr(H) =:= Disp))
                                    end)) of
                                    true -> xa_be_x64_lea_cse(R1, Ref, Lm, Acc);
                                    false -> case ((D =:= B) orelse (B =:= 4) orelse (B =:= 5) orelse (D =:= 4) orelse (D =:= 5)) of
                                        true -> xa_be_x64_lea_cse(R1, Ref, xa_be_x64_lcse_kill(Lm, D, nil), al_cons(Ins, Acc));
                                        false -> xa_be_x64_lea_cse(
                                            R1,
                                            Ref,
                                            al_cons([D | al_cons(B, Disp)], xa_be_x64_lcse_kill(Lm, D, nil)),
                                            al_cons(Ins, Acc)
                                        )
                                    end
                                end;
                                false -> case al_truthy(case Op of
                                    AlCase_2 when AlCase_2 =:= 39; AlCase_2 =:= 41; AlCase_2 =:= 43; AlCase_2 =:= 45; AlCase_2 =:= 188; AlCase_2 =:= 190; AlCase_2 =:= 248; AlCase_2 =:= 71; AlCase_2 =:= 96; AlCase_2 =:= 98; AlCase_2 =:= 107; AlCase_2 =:= 115; AlCase_2 =:= 122; AlCase_2 =:= 128; AlCase_2 =:= 136; AlCase_2 =:= 142; AlCase_2 =:= 144; AlCase_2 =:= 150; AlCase_2 =:= 151 -> true;
                                    _ -> nil
                                end) of
                                    true -> xa_be_x64_lea_cse(R1, Ref, Lm, al_cons(Ins, Acc));
                                    false -> case (al_truthy(xa_be_x64_peep_single_gpr_def_p(Op)) orelse (Op =:= 163)) of
                                        true -> xa_be_x64_lea_cse(
                                            R1,
                                            Ref,
                                            case (Lm =:= nil orelse Lm =:= []) of
                                                true -> Lm;
                                                false -> xa_be_x64_lcse_kill(Lm, al_nth(1, Ins), nil)
                                            end,
                                            al_cons(Ins, Acc)
                                        );
                                        false -> case ((Op =:= 76) orelse (Op =:= 140) orelse (Op =:= 145)) of
                                            true -> xa_be_x64_lea_cse(
                                                R1,
                                                Ref,
                                                case (Lm =:= nil orelse Lm =:= []) of
                                                    true -> Lm;
                                                    false -> xa_be_x64_lcse_kill(Lm, al_nth(2, Ins), nil)
                                                end,
                                                al_cons(Ins, Acc)
                                            );
                                            false -> case al_truthy(case Op of
                                                AlCase_3 when AlCase_3 =:= 79; AlCase_3 =:= 81; AlCase_3 =:= 82; AlCase_3 =:= 83; AlCase_3 =:= 85; AlCase_3 =:= 86; AlCase_3 =:= 87; AlCase_3 =:= 88; AlCase_3 =:= 89; AlCase_3 =:= 90; AlCase_3 =:= 92; AlCase_3 =:= 94; AlCase_3 =:= 95; AlCase_3 =:= 97; AlCase_3 =:= 99; AlCase_3 =:= 100; AlCase_3 =:= 101; AlCase_3 =:= 102; AlCase_3 =:= 105; AlCase_3 =:= 106; AlCase_3 =:= 108; AlCase_3 =:= 109; AlCase_3 =:= 110; AlCase_3 =:= 111; AlCase_3 =:= 112; AlCase_3 =:= 113; AlCase_3 =:= 114; AlCase_3 =:= 116; AlCase_3 =:= 117; AlCase_3 =:= 118; AlCase_3 =:= 119; AlCase_3 =:= 121; AlCase_3 =:= 123; AlCase_3 =:= 124; AlCase_3 =:= 125; AlCase_3 =:= 126; AlCase_3 =:= 127; AlCase_3 =:= 129; AlCase_3 =:= 130; AlCase_3 =:= 131; AlCase_3 =:= 133; AlCase_3 =:= 134; AlCase_3 =:= 152; AlCase_3 =:= 153; AlCase_3 =:= 154; AlCase_3 =:= 155; AlCase_3 =:= 156; AlCase_3 =:= 157; AlCase_3 =:= 158; AlCase_3 =:= 159; AlCase_3 =:= 160; AlCase_3 =:= 161; AlCase_3 =:= 162; AlCase_3 =:= 164; AlCase_3 =:= 165; AlCase_3 =:= 166; AlCase_3 =:= 167; AlCase_3 =:= 168; AlCase_3 =:= 169; AlCase_3 =:= 170; AlCase_3 =:= 171; AlCase_3 =:= 172; AlCase_3 =:= 173; AlCase_3 =:= 174; AlCase_3 =:= 175; AlCase_3 =:= 176; AlCase_3 =:= 179; AlCase_3 =:= 180; AlCase_3 =:= 181; AlCase_3 =:= 184; AlCase_3 =:= 185; AlCase_3 =:= 192; AlCase_3 =:= 193; AlCase_3 =:= 194; AlCase_3 =:= 195; AlCase_3 =:= 196; AlCase_3 =:= 197; AlCase_3 =:= 198; AlCase_3 =:= 199; AlCase_3 =:= 200; AlCase_3 =:= 201; AlCase_3 =:= 202; AlCase_3 =:= 203; AlCase_3 =:= 204; AlCase_3 =:= 205; AlCase_3 =:= 206; AlCase_3 =:= 208; AlCase_3 =:= 209; AlCase_3 =:= 210; AlCase_3 =:= 211; AlCase_3 =:= 212; AlCase_3 =:= 213; AlCase_3 =:= 214; AlCase_3 =:= 215; AlCase_3 =:= 216; AlCase_3 =:= 217; AlCase_3 =:= 218; AlCase_3 =:= 219; AlCase_3 =:= 220; AlCase_3 =:= 221; AlCase_3 =:= 222; AlCase_3 =:= 223; AlCase_3 =:= 224; AlCase_3 =:= 225; AlCase_3 =:= 226; AlCase_3 =:= 262; AlCase_3 =:= 264; AlCase_3 =:= 265; AlCase_3 =:= 268; AlCase_3 =:= 269; AlCase_3 =:= 270 -> true;
                                                _ -> nil
                                            end) of
                                                true -> xa_be_x64_lea_cse(R1, Ref, Lm, al_cons(Ins, Acc));
                                                false -> xa_be_x64_lea_cse(R1, Ref, nil, al_cons(Ins, Acc))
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

%% True for the condition codes `xa-be-x64-invert-cc` accepts (integer and overflow/sign flags; never parity).
xa_be_x64_invertible_cc_p(Cc) ->
    (is_list(Cc) andalso
        ((Cc =:= "e") orelse
            (Cc =:= "ne") orelse
            (Cc =:= "l") orelse
            (Cc =:= "ge") orelse
            (Cc =:= "le") orelse
            (Cc =:= "g") orelse
            (Cc =:= "b") orelse
            (Cc =:= "ae") orelse
            (Cc =:= "be") orelse
            (Cc =:= "a") orelse
            (Cc =:= "o") orelse
            (Cc =:= "no") orelse
            (Cc =:= "s") orelse
            (Cc =:= "ns"))).

%% True for straight-line ops a moved or duplicated loop test or return block may contain: anything but a label,
%% branch, call, return, pause, syscall, data or alignment directive.
xa_be_x64_rot_plain_op_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 9; AlCase_1 =:= 21; AlCase_1 =:= 46; AlCase_1 =:= 47; AlCase_1 =:= 48; AlCase_1 =:= 49; AlCase_1 =:= 50; AlCase_1 =:= 51; AlCase_1 =:= 191; AlCase_1 =:= 267; AlCase_1 =:= 53; AlCase_1 =:= 59; AlCase_1 =:= 60; AlCase_1 =:= 75; AlCase_1 =:= 186 -> nil;
        _ -> true
    end.

%% Parse a loop-header test right after its label: 1..12 straight-line instructions, one `(5 cc E)` exit with an
%% invertible integer cc to a local label, then the body's local label `(0 B1)`. Returns
%% `(list rev-code cc E B1 rest)` (rest follows the `(0 B1)`), or nil.
xa_be_x64_rot_hdr(Xs, K, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (K > 12)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 5) andalso
                (K > 0) andalso
                al_truthy(xa_be_x64_invertible_cc_p(al_nth(1, Ins))) andalso
                al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(2, Ins))) andalso
                al_pairp(al_cdr(Xs)) andalso
                (al_car(al_car(al_cdr(Xs))) =:= 0) andalso
                al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, al_car(al_cdr(Xs))))) andalso
                (not (al_nth(1, al_car(al_cdr(Xs))) =:= al_nth(2, Ins)))) of
                true -> [Acc, al_nth(1, Ins), al_nth(2, Ins), al_nth(1, al_car(al_cdr(Xs))), al_cdr(al_cdr(Xs))];
                false -> case al_truthy(xa_be_x64_rot_plain_op_p(Op)) of
                    true -> xa_be_x64_rot_hdr(al_cdr(Xs), al_wrap((K + 1)), al_cons(Ins, Acc));
                    false -> nil
                end
            end
    end.

%% Scan the hot remainder `xs` (stopping at `cold-first`) for the LAST unconditional back edge `(7 h)`, counting
%% calls before it. Returns `(list idx calls-before)` for that jump, or nil when there is none.
xa_be_x64_rot_last_back(Xs, H, ColdFirst, I, Calls, Best) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse
        ((is_list(ColdFirst) andalso ColdFirst =/= []) andalso
            (al_car(al_car(Xs)) =:= al_car(ColdFirst)) andalso
            (al_car(Xs) =:= ColdFirst))) of
        true -> Best;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 7) andalso (al_nth(1, Ins) =:= H)) of
                true -> xa_be_x64_rot_last_back(al_cdr(Xs), H, ColdFirst, al_wrap((I + 1)), Calls, [I, Calls]);
                false -> case ((Op =:= 9) orelse (Op =:= 59)) of
                    true -> xa_be_x64_rot_last_back(al_cdr(Xs), H, ColdFirst, al_wrap((I + 1)), al_wrap((Calls + 1)), Best);
                    false -> xa_be_x64_rot_last_back(al_cdr(Xs), H, ColdFirst, al_wrap((I + 1)), Calls, Best)
                end
            end
    end.

%% True when the last emitted instruction `(car acc)` can fall through into what follows it.
xa_be_x64_rot_falls_p(Acc) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> true;
        false ->
            Op = al_car(al_car(Acc)),
            (not ((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 21) orelse (Op =:= 60)))
    end.

%% Turn the reversed loop body `rev` into forward order, replacing every other latch `(7 h)` by the inverted test copy
%% `test; j!cc B1; jmp E` (`rtest` is the reversed test code), so no iteration pays a jump to the bottom test plus the
%% jump back.
xa_be_x64_rot_latches(Rev, H, Rtest, InvCc, B1, ELbl, Acc) ->
    case (Rev =:= nil orelse Rev =:= []) of
        true -> Acc;
        false -> case ((al_car(al_car(Rev)) =:= 7) andalso (al_nth(1, al_car(Rev)) =:= H)) of
            true -> xa_be_x64_rot_latches(
                al_cdr(Rev),
                H,
                Rtest,
                InvCc,
                B1,
                ELbl,
                xa_rev_prepend(Rtest, [[5, InvCc, B1] | al_cons([7, ELbl], Acc)])
            );
            false -> xa_be_x64_rot_latches(al_cdr(Rev), H, Rtest, InvCc, B1, ELbl, al_cons(al_car(Rev), Acc))
        end
    end.

%% Rotate aligned loops of the forward-peepholed IR (before liveness) so their exit test sits at the bottom:
%%   [P] (51) H: test; jcc E; B1: body; jmp H          ->  [P] [jmp H] (51) B1: body; H: test; j!cc B1; jmp E
%% Every CFG edge is kept (H's exit and fallthrough edges become the inverted jcc and the explicit jmp E; the old
%% fallthrough into H becomes jmp H), so the back-edge jmp disappears from every iteration and the 16-byte padding
%% now follows an unconditional jump instead of executing on loop entry. Other latches `jmp H` inside the body get
%% their own copy of a test of at most 6 instructions (`test; j!cc B1; jmp E`). Loops whose body (up to the last back
%% edge) contains a call are not rotated and lose their alignment padding, which only costs NOPs there. Only the hot
%% region (before `cold-first`) is searched for back edges. Returns `(cons ir referenced-label-map)`.
xa_be_x64_rotate_loops(Xs, Ref, ColdFirst, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Acc), Ref);
        false -> case ((al_car(al_car(Xs)) =:= 51) andalso
            al_pairp(al_cdr(Xs)) andalso
            (al_car(al_car(al_cdr(Xs))) =:= 0) andalso
            al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, al_car(al_cdr(Xs)))))) of
            true -> H = al_nth(1, al_car(al_cdr(Xs))),
            Hdr = xa_be_x64_rot_hdr(al_cdr(al_cdr(Xs)), 0, nil),
            ScanFrom = case (Hdr =:= nil orelse Hdr =:= []) of
                true -> al_cdr(al_cdr(Xs));
                false -> al_nth(4, Hdr)
            end,
            Lb = xa_be_x64_rot_last_back(ScanFrom, H, ColdFirst, 0, 0, nil),
            case ((not (Lb =:= nil orelse Lb =:= [])) andalso (al_nth(1, Lb) > 0)) of
                true -> xa_be_x64_rotate_loops(al_cdr(Xs), Ref, ColdFirst, Acc);
                false -> case ((Hdr =:= nil orelse Hdr =:= []) orelse (Lb =:= nil orelse Lb =:= [])) of
                    true -> xa_be_x64_rotate_loops(al_cdr(Xs), Ref, ColdFirst, al_cons(al_car(Xs), Acc));
                    false -> Cc = al_nth(1, Hdr),
                    ELbl = al_nth(2, Hdr),
                    B1 = al_nth(3, Hdr),
                    Sp = xa_air_l_cw_take(al_nth(4, Hdr), al_nth(0, Lb), nil),
                    Tail = al_cdr(al_cdr(Sp)),
                    Acc1 = case al_truthy(xa_be_x64_rot_falls_p(Acc)) of
                        true -> al_cons([7, H], Acc);
                        false -> Acc
                    end,
                    Acc2 = [[0, B1] | al_cons([51], Acc1)],
                    Inv = xa_be_x64_invert_cc(Cc),
                    Body = case al_truthy(xa_be_x64_list_longer_p(al_nth(0, Hdr), 6)) of
                        true -> lists:reverse(al_car(Sp));
                        false -> xa_be_x64_rot_latches(al_car(Sp), H, al_nth(0, Hdr), Inv, B1, ELbl, nil)
                    end,
                    Moved = al_cons([0, H], xa_rev_prepend(al_nth(0, Hdr), [[5, Inv, B1] | al_cons([7, ELbl], Tail)])),
                    xa_be_x64_rotate_loops(xa_append_fast(Body, Moved), al_put(Ref, B1, true), ColdFirst, Acc2)
                end
            end;
            false -> xa_be_x64_rotate_loops(al_cdr(Xs), Ref, ColdFirst, al_cons(al_car(Xs), Acc))
        end
    end.

%% True when list `xs` has more than `n` elements (stops after n + 1).
xa_be_x64_list_longer_p(Xs, N) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (N =< 0) of
            true -> true;
            false -> xa_be_x64_list_longer_p(al_cdr(Xs), al_wrap((N - 1)))
        end
    end.

%% True when inverted loop body starting at `xs` reaches back-edge `(7 h)` within `k` ops without calls or indirect jumps.
% local
xa_be_x64_tight_b1_p(Xs, H, K) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (K =< 0)) of
        true -> nil;
        false -> case ((al_car(al_car(Xs)) =:= 7) andalso (al_nth(1, al_car(Xs)) =:= H)) of
            true -> true;
            false -> case al_truthy(begin
                Op = al_car(al_car(Xs)),
                ((Op =:= 9) orelse (Op =:= 59) orelse (Op =:= 60))
            end) of
                true -> nil;
                false -> xa_be_x64_tight_b1_p(al_cdr(Xs), H, al_wrap((K - 1)))
            end
        end
    end.

%% Replace each hot back-edge `jmp H` to a collected unaligned loop header by a copy of H's test that branches back
%% into the body: `H-test; j!cc B1; jmp E` (loop inversion by duplication), aligning tight `B1` bodies to 16 bytes.
xa_be_x64_dup_back_edges(Xs, Hdrs, Seen, ColdFirst, InCold, Acc, Ref) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Acc), Ref);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            Cold1 = case InCold of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((is_list(ColdFirst) andalso ColdFirst =/= []) andalso
                        (al_car(Ins) =:= al_car(ColdFirst)) andalso
                        (Ins =:= ColdFirst))
            end,
            case al_truthy(Cold1) of
                true -> al_cons(xa_rev_prepend(Acc, Xs), Ref);
                false -> case ((Op =:= 0) andalso maps:is_key(al_nth(1, Ins), Hdrs)) of
                    true -> Lbl = al_nth(1, Ins),
                    B1 = al_nth(3, maps:get(Lbl, Hdrs, nil)),
                    Pa = case (is_list(Acc) andalso Acc =/= []) of
                        true -> al_car(al_car(Acc));
                        false -> -1
                    end,
                    Ak = case (Pa =:= 267) of
                        true -> 'b1-64';
                        false -> case (Pa =:= 191) of
                            true -> 'b1-32';
                            false -> b1
                        end
                    end,
                    S0 = al_put(Seen, Lbl, true),
                    S1 = case (maps:is_key('no-align', S0) orelse (maps:get(B1, S0, nil) =:= true)) of
                        true -> S0;
                        false -> al_put(S0, B1, al_cons(Ak, Lbl))
                    end,
                    xa_be_x64_dup_back_edges(
                        al_cdr(Xs),
                        Hdrs,
                        S1,
                        ColdFirst,
                        Cold1,
                        al_cons(Ins, case ((Pa =:= 191) orelse (Pa =:= 267)) of
                            true -> al_cdr(Acc);
                            false -> Acc
                        end),
                        Ref
                    );
                    false -> case ((Op =:= 0) andalso
                        al_pairp(maps:get(al_nth(1, Ins), Seen, nil)) andalso
                        al_truthy(begin
                            K = al_car(maps:get(al_nth(1, Ins), Seen, nil)),
                            ((K =:= b1) orelse (K =:= 'b1-32') orelse (K =:= 'b1-64'))
                        end) andalso
                        (not ((is_list(Acc) andalso Acc =/= []) andalso
                            ((al_car(al_car(Acc)) =:= 51) orelse
                                (al_car(al_car(Acc)) =:= 191) orelse
                                (al_car(al_car(Acc)) =:= 267)))) andalso
                        al_truthy(xa_be_x64_tight_b1_p(al_cdr(Xs), al_cdr(maps:get(al_nth(1, Ins), Seen, nil)), 64))) of
                        true -> K_1 = al_car(maps:get(al_nth(1, Ins), Seen, nil)),
                        xa_be_x64_dup_back_edges(
                            al_cdr(Xs),
                            Hdrs,
                            Seen,
                            ColdFirst,
                            Cold1,
                            [Ins | al_cons(case (K_1 =:= 'b1-64') of
                                true -> [267];
                                false -> case (K_1 =:= 'b1-32') of
                                    true -> [191];
                                    false -> [51]
                                end
                            end, Acc)],
                            Ref
                        );
                        false -> case ((Op =:= 7) andalso
                            (not al_truthy(Cold1)) andalso
                            (maps:get(al_nth(1, Ins), Seen, nil) =:= true)) of
                            true -> H = maps:get(al_nth(1, Ins), Hdrs, nil),
                            B1_1 = al_nth(3, H),
                            Acc1 = [[7, al_nth(2, H)] | al_cons([5, xa_be_x64_invert_cc(al_nth(1, H)), B1_1], xa_append_fast(al_nth(0, H), Acc))],
                            xa_be_x64_dup_back_edges(al_cdr(Xs), Hdrs, Seen, ColdFirst, Cold1, Acc1, al_put(Ref, B1_1, true));
                            false -> xa_be_x64_dup_back_edges(al_cdr(Xs), Hdrs, Seen, ColdFirst, Cold1, al_cons(Ins, Acc), Ref)
                        end
                    end
                end
            end
    end.

%% One walk collecting both halves of the layout pass's label survey: `label -> (list rev-code cc E B1)` for unaligned
%% loop-header candidates (a local label some `jmp` targets, per `jm`, whose block is a 1..6 instruction straight-line
%% test, one invertible `jcc E`, then the body label B1) and `label -> code` for every local label whose block is a
%% small return block (a local label followed by at most 4 straight-line instructions and `ret`, the `ret`
%% included). Headers stop at `cold-first` (rotation never moves cold code); return
%% blocks span the whole list and are collected for all local labels, not only the jmp-targeted ones, because header
%% duplication grows the jump-target set with the header exits and must not pay a second traversal to see them.
%% Back-edge duplication only rewrites `jmp H` edges, which `xa-be-x64-ret-body` already refuses, so no return block
%% it collected here changes and none appears. Returns `(hdrs . rets)`.
% local
% -spec xa_be_x64_hdr_ret_scan(any(), any(), integer(), any(), any(), any(), any()) -> any().
xa_be_x64_hdr_ret_scan(Xs, ColdFirst, PrevOp, InCold, Jm, Hdrs, Rets) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(Hdrs, Rets);
        false ->
            Ins = al_car(Xs),
            Cold1 = case InCold of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((is_list(ColdFirst) andalso ColdFirst =/= []) andalso
                        (al_car(Ins) =:= al_car(ColdFirst)) andalso
                        (Ins =:= ColdFirst))
            end,
            case ((al_car(Ins) =:= 0) andalso al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins)))) of
                true ->
                    Lbl = al_nth(1, Ins),
                    TgtP = maps:is_key(Lbl, Jm),
                    Hdr = case (al_truthy(Cold1) orelse (PrevOp =:= 51) orelse (not al_truthy(TgtP))) of
                        true -> nil;
                        false -> xa_be_x64_rot_hdr(al_cdr(Xs), 0, nil)
                    end,
                    Body = xa_be_x64_ret_body(al_cdr(Xs), 0, nil),
                    xa_be_x64_hdr_ret_scan(
                        al_cdr(Xs),
                        ColdFirst,
                        0,
                        Cold1,
                        Jm,
                        case ((not (Hdr =:= nil orelse Hdr =:= [])) andalso
                            (not al_truthy(xa_be_x64_list_longer_p(al_nth(0, Hdr), 6)))) of
                            true -> al_put(Hdrs, Lbl, [al_nth(0, Hdr), al_nth(1, Hdr), al_nth(2, Hdr), al_nth(3, Hdr)]);
                            false -> Hdrs
                        end,
                        case (Body =:= nil orelse Body =:= []) of
                            true -> Rets;
                            false -> al_put(Rets, Lbl, Body)
                        end
                    );
                false -> xa_be_x64_hdr_ret_scan(al_cdr(Xs), ColdFirst, al_car(Ins), Cold1, Jm, Hdrs, Rets)
            end
    end.

%% Keep only the surveyed return blocks whose label some `jmp` targets (per `jm`): the set xa-be-x64-dup-ret-jumps
%% may copy, so no edge is lost by duplicating a block that only ends a function path.
% local
xa_be_x64_rets_for_tgts(Ks, Rets, Jm, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            K = al_car(Ks),
            xa_be_x64_rets_for_tgts(
                al_cdr(Ks),
                Rets,
                Jm,
                case maps:is_key(K, Jm) of
                    true -> al_put(M, K, maps:get(K, Rets, nil));
                    false -> M
                end
            )
    end.

%% Return the forward code of a return block body (up to and including `ret`, at most 4 plain instructions), or nil.
xa_be_x64_ret_body(Xs, K, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (K > 4)) of
        true -> nil;
        false -> case (al_car(al_car(Xs)) =:= 21) of
            true -> lists:reverse(al_cons(al_car(Xs), Acc));
            false -> case al_truthy(xa_be_x64_rot_plain_op_p(al_car(al_car(Xs)))) of
                true -> xa_be_x64_ret_body(al_cdr(Xs), al_wrap((K + 1)), al_cons(al_car(Xs), Acc));
                false -> nil
            end
        end
    end.

%% Replace hot `jmp L` to a small return block by a copy of that block (saving the jump on every such exit).
xa_be_x64_dup_ret_jumps(Xs, Rets, ColdFirst, InCold, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Cold1 = case InCold of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((is_list(ColdFirst) andalso ColdFirst =/= []) andalso
                        (al_car(Ins) =:= al_car(ColdFirst)) andalso
                        (Ins =:= ColdFirst))
            end,
            case al_truthy(Cold1) of
                true -> xa_rev_prepend(Acc, Xs);
                false -> case ((al_car(Ins) =:= 7) andalso maps:is_key(al_nth(1, Ins), Rets)) of
                    true -> xa_be_x64_dup_ret_jumps(
                        al_cdr(Xs),
                        Rets,
                        ColdFirst,
                        Cold1,
                        xa_rev_prepend(maps:get(al_nth(1, Ins), Rets, nil), Acc)
                    );
                    false -> xa_be_x64_dup_ret_jumps(al_cdr(Xs), Rets, ColdFirst, Cold1, al_cons(Ins, Acc))
                end
            end
    end.

%% Collect local jump/address references for liveness label stripping. Global labels are never stripped.
xa_be_x64_collect_ref_lbls(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case Op of
                AlCase_1 when AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 15; AlCase_1 =:= 16; AlCase_1 =:= 180 -> Lbl = al_nth(2, Ins),
                xa_be_x64_collect_ref_lbls(
                    al_cdr(Xs),
                    case al_truthy(xa_be_x64_peep_local_lbl_p(Lbl)) of
                        true -> al_put(M, Lbl, true);
                        false -> M
                    end
                );
                AlCase_2 when AlCase_2 =:= 7; AlCase_2 =:= 8; AlCase_2 =:= 17; AlCase_2 =:= 47 -> Lbl_1 = al_car(al_cdr(Ins)),
                xa_be_x64_collect_ref_lbls(
                    al_cdr(Xs),
                    case al_truthy(xa_be_x64_peep_local_lbl_p(Lbl_1)) of
                        true -> al_put(M, Lbl_1, true);
                        false -> M
                    end
                );
                _ -> xa_be_x64_collect_ref_lbls(al_cdr(Xs), M)
            end
    end.

%% Collect the labels targeted by an unconditional `(7 L)` into map `m`.
xa_be_x64_jmp_tgts(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> case (al_car(al_car(Xs)) =:= 7) of
            true -> xa_be_x64_jmp_tgts(al_cdr(Xs), al_put(M, al_nth(1, al_car(Xs)), true));
            false -> xa_be_x64_jmp_tgts(al_cdr(Xs), M)
        end
    end.

%% Add the exit label E of every collected header (`label -> (list rev-code cc E B1)`) to map `m`.
xa_be_x64_hdr_exits(Ks, Hdrs, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false -> xa_be_x64_hdr_exits(al_cdr(Ks), Hdrs, al_put(M, al_nth(2, maps:get(al_car(Ks), Hdrs, nil)), true))
    end.

%% Loop layout and exit cleanup between the forward passes and liveness: rotate aligned loops, invert small unaligned
%% loops by duplicating their test at each back edge, then copy small return blocks over the jumps that reach them.
%% `jm0` maps the `jmp` targets of `xs`. Returns `(cons ir referenced-label-map)`; the IR is the input list itself
%% (`eq`) when nothing applied.
xa_be_x64_loop_layout(Xs, Ref, ColdFirst, Has51P, Jm0) ->
    Rot = case al_truthy(Has51P) of
        true -> xa_be_x64_rotate_loops(Xs, Ref, ColdFirst, nil);
        false -> al_cons(Xs, Ref)
    end,
    Jm = case al_truthy(Has51P) of
        true -> xa_be_x64_jmp_tgts(al_car(Rot), #{});
        false -> Jm0
    end,
    Hr = case (al_len(Jm) =:= 0) of
        true -> al_cons(Jm, Jm);
        false -> xa_be_x64_hdr_ret_scan(al_car(Rot), ColdFirst, 0, nil, Jm, #{}, #{})
    end,
    Hdrs = al_car(Hr),
    Rets0 = al_cdr(Hr),
    NoHdr = (al_len(Hdrs) =:= 0),
    Dup = case al_truthy(NoHdr) of
        true -> Rot;
        false ->
            xa_be_x64_dup_back_edges(
                al_car(Rot),
                Hdrs,
                case ((not al_truthy(Has51P)) orelse
                    ((is_list(Xs) andalso Xs =/= []) andalso
                        (al_car(al_car(Xs)) =:= 0) andalso
                        is_list(al_nth(1, al_car(Xs))) andalso
                        al_truthy(string_eq_at(al_nth(1, al_car(Xs)), 0, "rt_")))) of
                    true -> al_put(#{}, 'no-align', true);
                    false -> #{}
                end,
                ColdFirst,
                nil,
                nil,
                al_cdr(Rot)
            )
    end,
    Jm2 = case al_truthy(NoHdr) of
        true -> Jm;
        false -> xa_be_x64_hdr_exits(maps:keys(Hdrs), Hdrs, Jm)
    end,
    Rets = case (al_len(Jm2) =:= 0) of
        true -> Jm2;
        false -> xa_be_x64_rets_for_tgts(maps:keys(Rets0), Rets0, Jm2, #{})
    end,
    case (al_len(Rets) =:= 0) of
        true -> Dup;
        false -> al_cons(xa_be_x64_dup_ret_jumps(al_car(Dup), Rets, ColdFirst, nil, nil), al_cdr(Dup))
    end.

%% Bitmask of callee-saved GPRs (`rbx=3, r12..r15`) written by `ins`, or `61448` (all five) for unlisted ops.
%% Returning direct calls (op 9) preserve `saved-cs` in uncounted frames (`r12`/`r13` only enter `saved-cs` in NHR).
% local
xa_be_x64_fcs_write_cs_mask(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 3; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 9; AlCase_1 =:= 10; AlCase_1 =:= 13; AlCase_1 =:= 17; AlCase_1 =:= 18; AlCase_1 =:= 20; AlCase_1 =:= 21; AlCase_1 =:= 22; AlCase_1 =:= 28; AlCase_1 =:= 263; AlCase_1 =:= 39; AlCase_1 =:= 41; AlCase_1 =:= 43; AlCase_1 =:= 45; AlCase_1 =:= 50; AlCase_1 =:= 51; AlCase_1 =:= 52; AlCase_1 =:= 63; AlCase_1 =:= 64; AlCase_1 =:= 65; AlCase_1 =:= 66; AlCase_1 =:= 238; AlCase_1 =:= 71; AlCase_1 =:= 75; AlCase_1 =:= 79; AlCase_1 =:= 81; AlCase_1 =:= 82; AlCase_1 =:= 83; AlCase_1 =:= 85; AlCase_1 =:= 86; AlCase_1 =:= 87; AlCase_1 =:= 88; AlCase_1 =:= 89; AlCase_1 =:= 90; AlCase_1 =:= 91; AlCase_1 =:= 92; AlCase_1 =:= 94; AlCase_1 =:= 95; AlCase_1 =:= 96; AlCase_1 =:= 97; AlCase_1 =:= 98; AlCase_1 =:= 99; AlCase_1 =:= 100; AlCase_1 =:= 101; AlCase_1 =:= 102; AlCase_1 =:= 105; AlCase_1 =:= 106; AlCase_1 =:= 107; AlCase_1 =:= 108; AlCase_1 =:= 109; AlCase_1 =:= 110; AlCase_1 =:= 111; AlCase_1 =:= 112; AlCase_1 =:= 113; AlCase_1 =:= 114; AlCase_1 =:= 115; AlCase_1 =:= 116; AlCase_1 =:= 117; AlCase_1 =:= 118; AlCase_1 =:= 119; AlCase_1 =:= 121; AlCase_1 =:= 122; AlCase_1 =:= 123; AlCase_1 =:= 124; AlCase_1 =:= 125; AlCase_1 =:= 126; AlCase_1 =:= 127; AlCase_1 =:= 128; AlCase_1 =:= 129; AlCase_1 =:= 130; AlCase_1 =:= 131; AlCase_1 =:= 133; AlCase_1 =:= 134; AlCase_1 =:= 136; AlCase_1 =:= 142; AlCase_1 =:= 144; AlCase_1 =:= 150; AlCase_1 =:= 151; AlCase_1 =:= 152; AlCase_1 =:= 153; AlCase_1 =:= 154; AlCase_1 =:= 155; AlCase_1 =:= 156; AlCase_1 =:= 157; AlCase_1 =:= 158; AlCase_1 =:= 159; AlCase_1 =:= 160; AlCase_1 =:= 161; AlCase_1 =:= 162; AlCase_1 =:= 164; AlCase_1 =:= 165; AlCase_1 =:= 166; AlCase_1 =:= 167; AlCase_1 =:= 168; AlCase_1 =:= 169; AlCase_1 =:= 170; AlCase_1 =:= 171; AlCase_1 =:= 172; AlCase_1 =:= 173; AlCase_1 =:= 174; AlCase_1 =:= 175; AlCase_1 =:= 176; AlCase_1 =:= 178; AlCase_1 =:= 179; AlCase_1 =:= 180; AlCase_1 =:= 181; AlCase_1 =:= 184; AlCase_1 =:= 185; AlCase_1 =:= 186; AlCase_1 =:= 188; AlCase_1 =:= 190; AlCase_1 =:= 191; AlCase_1 =:= 267; AlCase_1 =:= 192; AlCase_1 =:= 248; AlCase_1 =:= 193; AlCase_1 =:= 194; AlCase_1 =:= 195; AlCase_1 =:= 196; AlCase_1 =:= 197; AlCase_1 =:= 198; AlCase_1 =:= 199; AlCase_1 =:= 200; AlCase_1 =:= 201; AlCase_1 =:= 202; AlCase_1 =:= 203; AlCase_1 =:= 204; AlCase_1 =:= 205; AlCase_1 =:= 206; AlCase_1 =:= 208; AlCase_1 =:= 209; AlCase_1 =:= 210; AlCase_1 =:= 211; AlCase_1 =:= 212; AlCase_1 =:= 213; AlCase_1 =:= 214; AlCase_1 =:= 215; AlCase_1 =:= 216; AlCase_1 =:= 217; AlCase_1 =:= 218; AlCase_1 =:= 219; AlCase_1 =:= 220; AlCase_1 =:= 221; AlCase_1 =:= 222; AlCase_1 =:= 223; AlCase_1 =:= 224; AlCase_1 =:= 225; AlCase_1 =:= 226; AlCase_1 =:= 262; AlCase_1 =:= 264; AlCase_1 =:= 265; AlCase_1 =:= 268; AlCase_1 =:= 269; AlCase_1 =:= 270 -> 0;
        AlCase_2 when AlCase_2 =:= 1; AlCase_2 =:= 2; AlCase_2 =:= 4; AlCase_2 =:= 11; AlCase_2 =:= 12; AlCase_2 =:= 14; AlCase_2 =:= 15; AlCase_2 =:= 16; AlCase_2 =:= 19; AlCase_2 =:= 23; AlCase_2 =:= 24; AlCase_2 =:= 25; AlCase_2 =:= 26; AlCase_2 =:= 27; AlCase_2 =:= 29; AlCase_2 =:= 30; AlCase_2 =:= 31; AlCase_2 =:= 32; AlCase_2 =:= 33; AlCase_2 =:= 34; AlCase_2 =:= 35; AlCase_2 =:= 36; AlCase_2 =:= 37; AlCase_2 =:= 38; AlCase_2 =:= 40; AlCase_2 =:= 42; AlCase_2 =:= 44; AlCase_2 =:= 56; AlCase_2 =:= 57; AlCase_2 =:= 58; AlCase_2 =:= 61; AlCase_2 =:= 62; AlCase_2 =:= 67; AlCase_2 =:= 69; AlCase_2 =:= 70; AlCase_2 =:= 77; AlCase_2 =:= 78; AlCase_2 =:= 80; AlCase_2 =:= 84; AlCase_2 =:= 93; AlCase_2 =:= 120; AlCase_2 =:= 132; AlCase_2 =:= 135; AlCase_2 =:= 137; AlCase_2 =:= 138; AlCase_2 =:= 207; AlCase_2 =:= 139; AlCase_2 =:= 141; AlCase_2 =:= 143; AlCase_2 =:= 148; AlCase_2 =:= 163; AlCase_2 =:= 177; AlCase_2 =:= 183; AlCase_2 =:= 187; AlCase_2 =:= 189; AlCase_2 =:= 245; AlCase_2 =:= 246; AlCase_2 =:= 247; AlCase_2 =:= 261; AlCase_2 =:= 266; AlCase_2 =:= 271; AlCase_2 =:= 272 -> R = al_nth(1, Ins),
        case ((R =:= 3) orelse (R =:= 12) orelse (R =:= 13) orelse (R =:= 14) orelse (R =:= 15)) of
            true -> al_wrap((1 bsl (R band 63)));
            false -> 0
        end;
        AlCase_3 when AlCase_3 =:= 76; AlCase_3 =:= 140; AlCase_3 =:= 145 -> R_1 = al_nth(2, Ins),
        case ((R_1 =:= 3) orelse (R_1 =:= 12) orelse (R_1 =:= 13) orelse (R_1 =:= 14) orelse (R_1 =:= 15)) of
            true -> al_wrap((1 bsl (R_1 band 63)));
            false -> 0
        end;
        AlCase_4 when AlCase_4 =:= 72; AlCase_4 =:= 73; AlCase_4 =:= 74 -> R_2 = al_nth(3, Ins),
        case ((R_2 =:= 3) orelse (R_2 =:= 12) orelse (R_2 =:= 13) orelse (R_2 =:= 14) orelse (R_2 =:= 15)) of
            true -> al_wrap((1 bsl (R_2 band 63)));
            false -> 0
        end;
        _ -> 61448
    end.

%% Skip leading entry labels and match canonical uncounted prologue; returns `(list rev-prefix saves tail)` or nil.
xa_be_x64_fcs_split_pro(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Xs)) =:= 0) of
            true -> xa_be_x64_fcs_split_pro(al_cdr(Xs), al_cons(al_car(Xs), Acc));
            false -> case ((al_car(Xs) =:= [18, 5]) andalso
                al_pairp(al_cdr(Xs)) andalso
                (al_car(al_cdr(Xs)) =:= [1, 5, 4]) andalso
                al_pairp(al_cdr(al_cdr(Xs))) andalso
                al_pairp(al_car(al_cdr(al_cdr(Xs)))) andalso
                (al_car(al_car(al_cdr(al_cdr(Xs)))) =:= 20)) of
                true -> A1 = [al_car(al_cdr(al_cdr(Xs))) | [al_car(al_cdr(Xs)) | al_cons(al_car(Xs), Acc)]],
                R0 = al_cdr(al_cdr(al_cdr(Xs))),
                HasSub = ((is_list(R0) andalso R0 =/= []) andalso
                    al_pairp(al_car(R0)) andalso
                    (al_car(al_car(R0)) =:= 12) andalso
                    (al_nth(1, al_car(R0)) =:= 4)),
                A2 = case al_truthy(HasSub) of
                    true -> al_cons(al_car(R0), A1);
                    false -> A1
                end,
                R1 = case al_truthy(HasSub) of
                    true -> al_cdr(R0);
                    false -> R0
                end,
                xa_be_x64_fcs_match_saves(R1, #{}, nil, A2);
                false -> nil
            end
        end
    end.

%% Match consecutive callee-saved prologue stores `(3 5 off cs)` into `(list rev-prefix saves tail)`.
% local
xa_be_x64_fcs_match_saves(Xs, Seen, Saves, Acc) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        al_pairp(al_car(Xs)) andalso
        (al_car(al_car(Xs)) =:= 3) andalso
        (al_nth(1, al_car(Xs)) =:= 5) andalso
        (al_nth(2, al_car(Xs)) < -8) andalso
        al_truthy(begin
            R = al_nth(3, al_car(Xs)),
            (((R =:= 3) orelse (R =:= 12) orelse (R =:= 13) orelse (R =:= 14) orelse (R =:= 15)) andalso
                (not maps:is_key(R, Seen)))
        end)) of
        true -> Off = al_nth(2, al_car(Xs)),
        R_1 = al_nth(3, al_car(Xs)),
        xa_be_x64_fcs_match_saves(
            al_cdr(Xs),
            al_put(Seen, R_1, true),
            al_cons(al_cons(Off, R_1), Saves),
            al_cons(al_car(Xs), Acc)
        );
        false -> case (Saves =:= nil orelse Saves =:= []) of
            true -> nil;
            false -> [Acc, lists:reverse(Saves), Xs]
        end
    end.

%% Walk consecutive entry `(3 5 off src)` spills, `(1 dst src)` moves, and unreferenced entry labels recording origins
%% and chronological `cs-ord` (so duplicate coalescing always keeps the earliest-defined callee-saved register).
% local
xa_be_x64_fcs_scan_entry(Xs, RefLbls, SavedCs, SavedOffs, SafeMin, ValM, SlotM, CsM, CsOrd, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [Acc, SlotM, CsM, Xs, lists:reverse(CsOrd)];
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 0) andalso (not maps:is_key(al_nth(1, Ins), RefLbls))) of
                true -> xa_be_x64_fcs_scan_entry(
                    al_cdr(Xs),
                    RefLbls,
                    SavedCs,
                    SavedOffs,
                    SafeMin,
                    ValM,
                    SlotM,
                    CsM,
                    CsOrd,
                    al_cons(Ins, Acc)
                );
                false -> case ((Op =:= 3) andalso
                    (al_nth(1, Ins) =:= 5) andalso
                    (al_nth(2, Ins) < -8) andalso
                    (al_nth(2, Ins) >= SafeMin) andalso
                    (not maps:is_key(al_nth(2, Ins), SavedOffs)) andalso
                    (not (al_nth(3, Ins) =:= 4)) andalso
                    (not (al_nth(3, Ins) =:= 5))) of
                    true -> Off = al_nth(2, Ins),
                    Src = al_nth(3, Ins),
                    Orig = case maps:is_key(Src, ValM) of
                        true -> maps:get(Src, ValM, nil);
                        false -> Src
                    end,
                    Sm1 = al_put(SlotM, Off, case maps:is_key(Off, SlotM) of
    true -> -1;
    false -> Orig
end),
                    xa_be_x64_fcs_scan_entry(
                        al_cdr(Xs),
                        RefLbls,
                        SavedCs,
                        SavedOffs,
                        SafeMin,
                        ValM,
                        Sm1,
                        CsM,
                        CsOrd,
                        al_cons(Ins, Acc)
                    );
                    false -> case ((Op =:= 1) andalso
                        (not (al_nth(1, Ins) =:= 4)) andalso
                        (not (al_nth(1, Ins) =:= 5)) andalso
                        (not (al_nth(2, Ins) =:= 4)) andalso
                        (not (al_nth(2, Ins) =:= 5))) of
                        true -> Dst = al_nth(1, Ins),
                        Src_1 = al_nth(2, Ins),
                        Orig_1 = case maps:is_key(Src_1, ValM) of
                            true -> maps:get(Src_1, ValM, nil);
                            false -> Src_1
                        end,
                        Vm1 = al_put(ValM, Dst, Orig_1),
                        IsCs = maps:is_key(Dst, SavedCs),
                        Cm1 = case al_truthy(IsCs) of
                            true ->
                                al_put(CsM, Dst, case maps:is_key(Dst, CsM) of
    true -> -1;
    false -> Orig_1
end);
                            false -> CsM
                        end,
                        Co1 = case (al_truthy(IsCs) andalso (not maps:is_key(Dst, CsM))) of
                            true -> al_cons(Dst, CsOrd);
                            false -> CsOrd
                        end,
                        xa_be_x64_fcs_scan_entry(
                            al_cdr(Xs),
                            RefLbls,
                            SavedCs,
                            SavedOffs,
                            SafeMin,
                            Vm1,
                            SlotM,
                            Cm1,
                            Co1,
                            al_cons(Ins, Acc)
                        );
                        false -> [Acc, SlotM, CsM, Xs, lists:reverse(CsOrd)]
                    end
                end
            end
    end.

%% Build initial `off -> cs` candidate map from entry spills and callee-saved moves sharing an entry origin.
% local
xa_be_x64_fcs_build_cands(Offs, SlotM, CsKs, CsM, Acc) ->
    case (Offs =:= nil orelse Offs =:= []) of
        true -> Acc;
        false ->
            Off = al_car(Offs),
            Orig = maps:get(Off, SlotM, nil),
            Hit = case (Orig < 0) of
                true -> -1;
                false -> xa_be_x64_fcs_find_cs(CsKs, CsM, Orig)
            end,
            xa_be_x64_fcs_build_cands(
                al_cdr(Offs),
                SlotM,
                CsKs,
                CsM,
                case (Hit >= 0) of
                    true -> al_put(Acc, Off, Hit);
                    false -> Acc
                end
            )
    end.

%% Find a callee-saved register in `cs-ks` whose entry origin equals `orig`, or -1.
% local
xa_be_x64_fcs_find_cs(Ks, CsM, Orig) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> -1;
        false -> case (maps:get(al_car(Ks), CsM, nil) =:= Orig) of
            true -> al_car(Ks);
            false -> xa_be_x64_fcs_find_cs(al_cdr(Ks), CsM, Orig)
        end
    end.

%% Match an epilogue restore suffix (0..6 restores matching `save-m` followed by `mov rsp,rbp; pop rbp; ret`).
% local
xa_be_x64_fcs_epi_tail(Xs, SaveM, N) ->
    case (N > 6) of
        true -> nil;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            (al_car(Xs) =:= [1, 4, 5]) andalso
            al_pairp(al_cdr(Xs)) andalso
            (al_car(al_cdr(Xs)) =:= [19, 5]) andalso
            al_pairp(al_cdr(al_cdr(Xs))) andalso
            (al_car(al_cdr(al_cdr(Xs))) =:= [21])) of
            true -> al_cdr(al_cdr(al_cdr(Xs)));
            false -> case ((is_list(Xs) andalso Xs =/= []) andalso
                (al_car(al_car(Xs)) =:= 2) andalso
                (al_nth(2, al_car(Xs)) =:= 5) andalso
                al_truthy(begin
                    R = al_nth(1, al_car(Xs)),
                    Off = al_nth(3, al_car(Xs)),
                    (maps:is_key(R, SaveM) andalso (maps:get(R, SaveM, nil) =:= Off))
                end)) of
                true -> xa_be_x64_fcs_epi_tail(al_cdr(Xs), SaveM, al_wrap((N + 1)));
                false -> nil
            end
        end
    end.

%% Drop every `off -> cs` entry in `cands` whose slot overlaps `[d, d+sz)` or whose register bit is in `wmask`.
% local
xa_be_x64_fcs_prune(Ks, Cands, D, Sz, Wmask, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            Off = al_car(Ks),
            Cs = maps:get(Off, Cands, nil),
            SlotHit = ((not (D =:= nil orelse D =:= [])) andalso
                (al_wrap((D + Sz)) > Off) andalso
                (D < al_wrap((Off + 8)))),
            RegHit = (not ((Wmask band al_wrap((1 bsl (Cs band 63)))) =:= 0)),
            xa_be_x64_fcs_prune(
                al_cdr(Ks),
                Cands,
                D,
                Sz,
                Wmask,
                case (al_truthy(SlotHit) orelse al_truthy(RegHit)) of
                    true -> Acc;
                    false -> al_put(Acc, Off, Cs)
                end
            )
    end.

%% Validate `cands` over the entire post-entry body, dropping any candidate whose slot or callee-saved reg is written.
% local
xa_be_x64_fcs_validate(Xs, Cands, SaveM) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (al_len(Cands) =:= 0)) of
        true -> Cands;
        false -> case (not al_null(xa_be_x64_fcs_epi_tail(Xs, SaveM, 0))) of
            true -> xa_be_x64_fcs_validate(xa_be_x64_fcs_epi_tail(Xs, SaveM, 0), Cands, SaveM);
            false -> Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 14) andalso (al_nth(2, Ins) =:= 5)) of
                true -> #{};
                false -> case ((Op =:= 148) andalso ((al_nth(2, Ins) =:= 5) orelse (al_nth(3, Ins) =:= 5))) of
                    true -> #{};
                    false -> case (((Op =:= 41) orelse
                            (Op =:= 43) orelse
                            (Op =:= 45) orelse
                            (Op =:= 188) orelse
                            (Op =:= 190) orelse
                            (Op =:= 211) orelse
                            (Op =:= 248)) andalso
                        ((al_nth(1, Ins) =:= 5) orelse (al_nth(2, Ins) =:= 5))) of
                        true -> #{};
                        false -> StBp = case al_truthy(case Op of
                            AlCase_1 when AlCase_1 =:= 3; AlCase_1 =:= 39; AlCase_1 =:= 136; AlCase_1 =:= 144; AlCase_1 =:= 142; AlCase_1 =:= 72; AlCase_1 =:= 73; AlCase_1 =:= 74; AlCase_1 =:= 96; AlCase_1 =:= 98; AlCase_1 =:= 115; AlCase_1 =:= 151; AlCase_1 =:= 107; AlCase_1 =:= 122; AlCase_1 =:= 128 -> true;
                            _ -> nil
                        end) of
                            true ->
                                (al_nth(1, Ins) =:= 5);
                            false -> nil
                        end,
                        D = case al_truthy(StBp) of
                            true -> al_nth(2, Ins);
                            false -> nil
                        end,
                        Sz = case (not al_truthy(StBp)) of
                            true -> 0;
                            false -> case ((Op =:= 107) orelse (Op =:= 122) orelse (Op =:= 128)) of
                                true -> 32;
                                false -> case ((Op =:= 98) orelse (Op =:= 151)) of
                                    true -> 16;
                                    false -> 8
                                end
                            end
                        end,
                        Wm = xa_be_x64_fcs_write_cs_mask(Ins),
                        C1 = case (al_truthy(StBp) orelse (not (Wm =:= 0))) of
                            true -> xa_be_x64_fcs_prune(maps:keys(Cands), Cands, D, Sz, Wm, #{});
                            false -> Cands
                        end,
                        xa_be_x64_fcs_validate(al_cdr(Xs), C1, SaveM)
                    end
                end
            end
        end
    end.

%% Rewrite `(2 dst 5 off)` reloads in `xs` to `(1 dst cs)` for each proven invariant `off -> cs` in `cands`.
% local
xa_be_x64_fcs_rewrite(Xs, Cands, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            case ((al_car(Ins) =:= 2) andalso (al_nth(2, Ins) =:= 5) andalso maps:is_key(al_nth(3, Ins), Cands)) of
                true ->
                    xa_be_x64_fcs_rewrite(
                        al_cdr(Xs),
                        Cands,
                        al_cons([1, al_nth(1, Ins), maps:get(al_nth(3, Ins), Cands, nil)], Acc)
                    );
                false -> xa_be_x64_fcs_rewrite(al_cdr(Xs), Cands, al_cons(Ins, Acc))
            end
    end.

%% Build maps `saved-cs` (`cs -> off`) and `saved-offs` (`off -> t`) from prologue `saves`.
xa_be_x64_fcs_save_maps(Saves, Csm, Offm) ->
    case (Saves =:= nil orelse Saves =:= []) of
        true -> al_cons(Csm, Offm);
        false ->
            xa_be_x64_fcs_save_maps(
                al_cdr(Saves),
                al_put(Csm, al_cdr(al_car(Saves)), al_car(al_car(Saves))),
                al_put(Offm, al_car(al_car(Saves)), true)
            )
    end.

%% Build `cs1 -> cs2` duplicate map for pairs of invariant entry callee-saved registers sharing the same origin.
% local
xa_be_x64_fcs_build_dup_cs(Ks, CsM, Seen, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            Cs = al_car(Ks),
            Orig = maps:get(Cs, CsM, nil),
            case (Orig < 0) of
                true -> xa_be_x64_fcs_build_dup_cs(al_cdr(Ks), CsM, Seen, Acc);
                false -> case maps:is_key(Orig, Seen) of
                    true -> xa_be_x64_fcs_build_dup_cs(al_cdr(Ks), CsM, Seen, al_put(Acc, Cs, maps:get(Orig, Seen, nil)));
                    false -> xa_be_x64_fcs_build_dup_cs(al_cdr(Ks), CsM, al_put(Seen, Orig, Cs), Acc)
                end
            end
    end.

%% Substitute every register occurrence of key `cs1` -> `cs2` in `dup-m` across straight-line/body instruction `ins`.
% local
xa_be_x64_fcs_subst_reg(R, DupM) ->
    case (is_number(R) andalso maps:is_key(R, DupM)) of
        true -> maps:get(R, DupM, nil);
        false -> R
    end.

%% Substitute register operands of `ins` using `dup-m` (returns `(cons ok new-ins)`; `ok=nil` on unmodeled op).
%% Passthrough ops (`0 5 6 7 8 9 20 21 50 51 52 75 150 186 191`) have zero callee-saved GPR operands per xa_ir_asm_enc;
%% `18` (`push r`) and `19` (`pop r`) intentionally bail out via `else`.
% local
xa_be_x64_fcs_subst_ins(Ins, DupM) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 9; AlCase_1 =:= 20; AlCase_1 =:= 21; AlCase_1 =:= 50; AlCase_1 =:= 51; AlCase_1 =:= 52; AlCase_1 =:= 75; AlCase_1 =:= 150; AlCase_1 =:= 186; AlCase_1 =:= 191; AlCase_1 =:= 267 -> al_cons(true, Ins);
        AlCase_2 when AlCase_2 =:= 1; AlCase_2 =:= 22; AlCase_2 =:= 23; AlCase_2 =:= 24; AlCase_2 =:= 25; AlCase_2 =:= 26; AlCase_2 =:= 27; AlCase_2 =:= 28; AlCase_2 =:= 263; AlCase_2 =:= 29; AlCase_2 =:= 30; AlCase_2 =:= 37; AlCase_2 =:= 56; AlCase_2 =:= 69; AlCase_2 =:= 78; AlCase_2 =:= 139; AlCase_2 =:= 189; AlCase_2 =:= 163 -> [true | [Op, xa_be_x64_fcs_subst_reg(al_nth(1, Ins), DupM), xa_be_x64_fcs_subst_reg(al_nth(2, Ins), DupM)]];
        AlCase_3 when AlCase_3 =:= 2; AlCase_3 =:= 14; AlCase_3 =:= 38; AlCase_3 =:= 135; AlCase_3 =:= 143; AlCase_3 =:= 245; AlCase_3 =:= 261 -> [true | [
    Op,
    xa_be_x64_fcs_subst_reg(al_nth(1, Ins), DupM),
    xa_be_x64_fcs_subst_reg(al_nth(2, Ins), DupM),
    al_nth(3, Ins)
]];
        AlCase_4 when AlCase_4 =:= 3; AlCase_4 =:= 39; AlCase_4 =:= 136; AlCase_4 =:= 144; AlCase_4 =:= 72; AlCase_4 =:= 73; AlCase_4 =:= 74 -> [true | [
    Op,
    xa_be_x64_fcs_subst_reg(al_nth(1, Ins), DupM),
    al_nth(2, Ins),
    xa_be_x64_fcs_subst_reg(al_nth(3, Ins), DupM)
]];
        AlCase_5 when AlCase_5 =:= 4; AlCase_5 =:= 10; AlCase_5 =:= 11; AlCase_5 =:= 12; AlCase_5 =:= 13; AlCase_5 =:= 31; AlCase_5 =:= 32; AlCase_5 =:= 33; AlCase_5 =:= 34; AlCase_5 =:= 35; AlCase_5 =:= 36; AlCase_5 =:= 137; AlCase_5 =:= 183; AlCase_5 =:= 266 -> [true | [Op, xa_be_x64_fcs_subst_reg(al_nth(1, Ins), DupM), al_nth(2, Ins)]];
        AlCase_6 when AlCase_6 =:= 57; AlCase_6 =:= 58; AlCase_6 =:= 61; AlCase_6 =:= 62; AlCase_6 =:= 63; AlCase_6 =:= 64; AlCase_6 =:= 65; AlCase_6 =:= 66; AlCase_6 =:= 238; AlCase_6 =:= 67; AlCase_6 =:= 138; AlCase_6 =:= 207; AlCase_6 =:= 141 -> [true | [Op, xa_be_x64_fcs_subst_reg(al_nth(1, Ins), DupM)]];
        142 -> [true | [Op, xa_be_x64_fcs_subst_reg(al_nth(1, Ins), DupM), al_nth(2, Ins), al_nth(3, Ins)]];
        AlCase_7 when AlCase_7 =:= 15; AlCase_7 =:= 16; AlCase_7 =:= 70 -> [true | [Op, xa_be_x64_fcs_subst_reg(al_nth(1, Ins), DupM), al_nth(2, Ins)]];
        AlCase_8 when AlCase_8 =:= 17; AlCase_8 =:= 71 -> [true | [Op, al_nth(1, Ins), xa_be_x64_fcs_subst_reg(al_nth(2, Ins), DupM)]];
        AlCase_9 when AlCase_9 =:= 40; AlCase_9 =:= 42; AlCase_9 =:= 44; AlCase_9 =:= 120; AlCase_9 =:= 187; AlCase_9 =:= 41; AlCase_9 =:= 43; AlCase_9 =:= 45; AlCase_9 =:= 188; AlCase_9 =:= 246; AlCase_9 =:= 247; AlCase_9 =:= 248 -> A1 = xa_be_x64_fcs_subst_reg(al_nth(1, Ins), DupM),
        A2 = xa_be_x64_fcs_subst_reg(al_nth(2, Ins), DupM),
        A3 = xa_be_x64_fcs_subst_reg(al_nth(3, Ins), DupM),
        al_cons(true, case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(Ins))))) of
    true -> [Op, A1, A2, A3, al_nth(4, Ins)];
    false -> [Op, A1, A2, A3]
end);
        AlCase_10 when AlCase_10 =:= 148; AlCase_10 =:= 190 -> [true | [
    Op,
    xa_be_x64_fcs_subst_reg(al_nth(1, Ins), DupM),
    xa_be_x64_fcs_subst_reg(al_nth(2, Ins), DupM),
    xa_be_x64_fcs_subst_reg(al_nth(3, Ins), DupM),
    al_nth(4, Ins),
    al_nth(5, Ins)
]];
        AlCase_11 when AlCase_11 =:= 76; AlCase_11 =:= 145 -> [true | [
    Op,
    al_nth(1, Ins),
    xa_be_x64_fcs_subst_reg(al_nth(2, Ins), DupM),
    xa_be_x64_fcs_subst_reg(al_nth(3, Ins), DupM)
]];
        77 -> [true | [
    Op,
    xa_be_x64_fcs_subst_reg(al_nth(1, Ins), DupM),
    xa_be_x64_fcs_subst_reg(al_nth(2, Ins), DupM),
    al_nth(3, Ins)
]];
        140 -> [true | [Op, al_nth(1, Ins), xa_be_x64_fcs_subst_reg(al_nth(2, Ins), DupM)]];
        _ -> al_cons(nil, Ins)
    end.

%% Prune any `cs1 -> cs2` pair from `dup-m` where either `cs1` or `cs2` is written in `xs` (outside epilogues).
% local
xa_be_x64_fcs_val_dup(Xs, DupM, SaveM) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (al_len(DupM) =:= 0)) of
        true -> DupM;
        false -> case (not al_null(xa_be_x64_fcs_epi_tail(Xs, SaveM, 0))) of
            true -> xa_be_x64_fcs_val_dup(xa_be_x64_fcs_epi_tail(Xs, SaveM, 0), DupM, SaveM);
            false -> Ins = al_car(Xs),
            Wm = xa_be_x64_fcs_write_cs_mask(Ins),
            D1 = case (Wm =:= 0) of
                true -> DupM;
                false -> xa_be_x64_fcs_prune_dup(maps:keys(DupM), DupM, Wm, #{})
            end,
            xa_be_x64_fcs_val_dup(al_cdr(Xs), D1, SaveM)
        end
    end.

%% Filter `dup-m` dropping any `cs1 -> cs2` where either `cs1` or `cs2` appears in `wmask`.
% local
xa_be_x64_fcs_prune_dup(Ks, DupM, Wmask, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            C1 = al_car(Ks),
            C2 = maps:get(C1, DupM, nil),
            xa_be_x64_fcs_prune_dup(
                al_cdr(Ks),
                DupM,
                Wmask,
                case (((Wmask band al_wrap((1 bsl (C1 band 63)))) =:= 0) andalso
                    ((Wmask band al_wrap((1 bsl (C2 band 63)))) =:= 0)) of
                    true -> al_put(Acc, C1, C2);
                    false -> Acc
                end
            )
    end.

%% Rewrite body `xs` substituting `dup-m` (leaving epilogues intact); returns rewritten list or nil on unmodeled op.
% local
xa_be_x64_fcs_rewrite_dup(Xs, DupM, SaveM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not al_null(xa_be_x64_fcs_epi_tail(Xs, SaveM, 0))) of
            true -> Et = xa_be_x64_fcs_epi_tail(Xs, SaveM, 0),
            xa_be_x64_fcs_rewrite_dup(Et, DupM, SaveM, xa_gcd_new_data(Xs, Et, Acc));
            false -> Sr = xa_be_x64_fcs_subst_ins(al_car(Xs), DupM),
            case al_null(al_car(Sr)) of
                true -> nil;
                false -> xa_be_x64_fcs_rewrite_dup(al_cdr(Xs), DupM, SaveM, al_cons(al_cdr(Sr), Acc))
            end
        end
    end.

%% Drop entry `(1 cs1 src)` moves in reversed post-prologue `rev-ent` for eliminated duplicate regs in `dup-m`,
%% and substitute `cs1 -> cs2` in any remaining entry move/spill reading `cs1`.
% local
xa_be_x64_fcs_drop_dup_entry(RevEnt, DupM, Acc) ->
    case (RevEnt =:= nil orelse RevEnt =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(RevEnt),
            Op = al_car(Ins),
            case ((Op =:= 1) andalso maps:is_key(al_nth(1, Ins), DupM)) of
                true -> xa_be_x64_fcs_drop_dup_entry(al_cdr(RevEnt), DupM, Acc);
                false -> case (Op =:= 1) of
                    true -> xa_be_x64_fcs_drop_dup_entry(
                        al_cdr(RevEnt),
                        DupM,
                        al_cons([1, al_nth(1, Ins), xa_be_x64_fcs_subst_reg(al_nth(2, Ins), DupM)], Acc)
                    );
                    false -> case (Op =:= 3) of
                        true -> xa_be_x64_fcs_drop_dup_entry(
                            al_cdr(RevEnt),
                            DupM,
                            al_cons([3, al_nth(1, Ins), al_nth(2, Ins), xa_be_x64_fcs_subst_reg(al_nth(3, Ins), DupM)], Acc)
                        );
                        false -> xa_be_x64_fcs_drop_dup_entry(al_cdr(RevEnt), DupM, al_cons(Ins, Acc))
                    end
                end
            end
    end.

%% Forward function-invariant entry spill slots `[rbp+off]` to callee-saved registers holding the same entry value,
%% and coalesce duplicate invariant entry callee-saved registers (`cs1 -> cs2`) so `trim-framed-cs` can drop `cs1`.
%% Runs only on uncounted framed functions (`counted-p == nil` strictly implies `n-tot == 0`, zero GC-rooted slots per
%% `xa-be-x64-build-frame-opts`) without `l.fp.get`, before forward peephole copy propagation.
xa_be_x64_fwd_const_slots(IrList, RefLbls, Fr, SafeSlotMin, HasFpGetP) ->
    case ((IrList =:= nil orelse IrList =:= []) orelse
        al_truthy(HasFpGetP) orelse
        al_truthy(xa_be_x64_fr_counted_p(Fr)) orelse
        (not (xa_be_x64_fr_n_tot(Fr) =:= 0)) orelse
        al_truthy(xa_be_x64_fr_frameless_p(Fr))) of
        true -> IrList;
        false ->
            Sp = xa_be_x64_fcs_split_pro(IrList, nil),
            case (Sp =:= nil orelse Sp =:= []) of
                true -> IrList;
                false ->
                    Sms = xa_be_x64_fcs_save_maps(al_nth(1, Sp), #{}, #{}),
                    Er = xa_be_x64_fcs_scan_entry(
                        al_nth(2, Sp),
                        RefLbls,
                        al_car(Sms),
                        al_cdr(Sms),
                        SafeSlotMin,
                        #{},
                        #{},
                        #{},
                        nil,
                        nil
                    ),
                    CsOrd = al_nth(4, Er),
                    C0 = xa_be_x64_fcs_build_cands(maps:keys(al_nth(1, Er)), al_nth(1, Er), CsOrd, al_nth(2, Er), #{}),
                    C1 = case (al_len(C0) =:= 0) of
                        true -> C0;
                        false -> xa_be_x64_fcs_validate(al_nth(3, Er), C0, al_car(Sms))
                    end,
                    B1 = case (al_len(C1) =:= 0) of
                        true -> al_nth(3, Er);
                        false -> xa_be_x64_fcs_rewrite(al_nth(3, Er), C1, nil)
                    end,
                    D0 = xa_be_x64_fcs_build_dup_cs(CsOrd, al_nth(2, Er), #{}, #{}),
                    D1 = case (al_len(D0) =:= 0) of
                        true -> D0;
                        false -> xa_be_x64_fcs_val_dup(B1, D0, al_car(Sms))
                    end,
                    B2 = case (al_len(D1) =:= 0) of
                        true -> nil;
                        false -> xa_be_x64_fcs_rewrite_dup(B1, D1, al_car(Sms), nil)
                    end,
                    case (not (B2 =:= nil orelse B2 =:= [])) of
                        true -> xa_rev_prepend(
                            al_nth(0, Sp),
                            xa_append_fast(xa_be_x64_fcs_drop_dup_entry(al_nth(0, Er), D1, nil), B2)
                        );
                        false -> case (al_len(C1) > 0) of
                            true -> xa_rev_prepend(al_nth(0, Sp), xa_rev_prepend(al_nth(0, Er), B1));
                            false -> IrList
                        end
                    end
            end
    end.

%% True when `(0 lbl)` is followed within `fuel` call-free instructions by a backward branch to `lbl` (tight inner loop).
% -spec xa_be_x64_pp_tight_loop_p(any(), any(), integer()) -> any().
xa_be_x64_pp_tight_loop_p(Lbl, Xs, Fuel) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (((Op =:= 5) orelse (Op =:= 6)) andalso (al_nth(2, Ins) =:= Lbl)) of
                true -> true;
                false -> case (((Op =:= 7) orelse (Op =:= 8)) andalso (al_nth(1, Ins) =:= Lbl)) of
                    true -> true;
                    false -> case ((Op =:= 9) orelse (Op =:= 21) orelse (Op =:= 59) orelse (Op =:= 60)) of
                        true -> nil;
                        false -> xa_be_x64_pp_tight_loop_p(Lbl, al_cdr(Xs), al_wrap((Fuel - 1)))
                    end
                end
            end
    end.

%% Bit contribution of a GPR read of `r` for CRF `cs -> r11` analysis: bit 0 = reads `cs`, bit 3 = reads `r11`.
% local
xa_be_x64_crf_rd(R, Cs) ->
    case (R =:= Cs) of
        true -> 1;
        false -> case (R =:= 11) of
            true -> 8;
            false -> 0
        end
    end.

%% Bit contribution of an unconditional 64-bit write of `r` (write + kill): bits 1..2 for `cs`, bits 4..5 for `r11`.
% local
xa_be_x64_crf_wk(R, Cs) ->
    case (R =:= Cs) of
        true -> 6;
        false -> case (R =:= 11) of
            true -> 48;
            false -> 0
        end
    end.

%% Bit contribution of a partial or conditional write of `r` (write, no kill): bit 1 for `cs`, bit 4 for `r11`.
% local
xa_be_x64_crf_wr(R, Cs) ->
    case (R =:= Cs) of
        true -> 2;
        false -> case (R =:= 11) of
            true -> 16;
            false -> 0
        end
    end.

%% Classify `ins` with respect to `(cs, r11)` for CRF demotion: bits 0..2 = read/write/kill `cs`,
%% bits 3..5 = read/write/kill `r11`, bit 6 = returning call, or `-1` on any unmodeled or disallowed op.
% local
xa_be_x64_crf_rw11(Ins, Cs, SaveOff) ->
    Op = al_car(Ins),
    case ((Op =:= 3) andalso
        (al_nth(1, Ins) =:= 5) andalso
        (al_nth(2, Ins) =:= SaveOff) andalso
        (al_nth(3, Ins) =:= Cs)) of
        true -> 0;
        false -> case ((Op =:= 2) andalso
            (al_nth(1, Ins) =:= Cs) andalso
            (al_nth(2, Ins) =:= 5) andalso
            (al_nth(3, Ins) =:= SaveOff)) of
            true -> 0;
            false -> case ((Ins =:= [18, 5]) orelse (Ins =:= [19, 5]) orelse (Op =:= 20)) of
                true -> 0;
                false -> case Op of
                    AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 21; AlCase_1 =:= 50; AlCase_1 =:= 51; AlCase_1 =:= 52; AlCase_1 =:= 75; AlCase_1 =:= 186; AlCase_1 =:= 191; AlCase_1 =:= 267 -> 0;
                    9 -> Tgt = al_nth(1, Ins),
                    case al_truthy(xa_be_x64_noreturn_rt_p(Tgt)) of
                        true -> 0;
                        false -> case ((Tgt =:= "rt_tail_guard") orelse (Tgt =:= "rt_tail_guard_chk")) of
                            true -> -1;
                            false -> 112
                        end
                    end;
                    AlCase_2 when AlCase_2 =:= 27; AlCase_2 =:= 163 -> D = al_nth(1, Ins),
                    S = al_nth(2, Ins),
                    case (D =:= S) of
                        true -> xa_be_x64_crf_wk(D, Cs);
                        false -> (xa_be_x64_crf_wk(D, Cs) bor (xa_be_x64_crf_rd(D, Cs) bor xa_be_x64_crf_rd(S, Cs)))
                    end;
                    AlCase_3 when AlCase_3 =:= 4; AlCase_3 =:= 15; AlCase_3 =:= 16 -> xa_be_x64_crf_wk(al_nth(1, Ins), Cs);
                    AlCase_4 when AlCase_4 =:= 1; AlCase_4 =:= 2; AlCase_4 =:= 14; AlCase_4 =:= 38; AlCase_4 =:= 56; AlCase_4 =:= 69; AlCase_4 =:= 77; AlCase_4 =:= 135; AlCase_4 =:= 143; AlCase_4 =:= 245; AlCase_4 =:= 261; AlCase_4 =:= 189 -> (xa_be_x64_crf_wk(al_nth(1, Ins), Cs) bor xa_be_x64_crf_rd(al_nth(2, Ins), Cs));
                    AlCase_5 when AlCase_5 =:= 78; AlCase_5 =:= 139 -> (xa_be_x64_crf_wr(al_nth(1, Ins), Cs) bor (xa_be_x64_crf_rd(al_nth(1, Ins), Cs) bor xa_be_x64_crf_rd(al_nth(2, Ins), Cs)));
                    AlCase_6 when AlCase_6 =:= 40; AlCase_6 =:= 42; AlCase_6 =:= 44; AlCase_6 =:= 120; AlCase_6 =:= 148; AlCase_6 =:= 187; AlCase_6 =:= 246; AlCase_6 =:= 247 -> (xa_be_x64_crf_wk(al_nth(1, Ins), Cs) bor (xa_be_x64_crf_rd(al_nth(2, Ins), Cs) bor xa_be_x64_crf_rd(al_nth(3, Ins), Cs)));
                    AlCase_7 when AlCase_7 =:= 23; AlCase_7 =:= 24; AlCase_7 =:= 25; AlCase_7 =:= 26; AlCase_7 =:= 29; AlCase_7 =:= 30; AlCase_7 =:= 37 -> (xa_be_x64_crf_wk(al_nth(1, Ins), Cs) bor (xa_be_x64_crf_rd(al_nth(1, Ins), Cs) bor xa_be_x64_crf_rd(al_nth(2, Ins), Cs)));
                    AlCase_8 when AlCase_8 =:= 11; AlCase_8 =:= 12; AlCase_8 =:= 31; AlCase_8 =:= 32; AlCase_8 =:= 33; AlCase_8 =:= 34; AlCase_8 =:= 35; AlCase_8 =:= 36; AlCase_8 =:= 57; AlCase_8 =:= 58; AlCase_8 =:= 61; AlCase_8 =:= 62; AlCase_8 =:= 67; AlCase_8 =:= 137; AlCase_8 =:= 138; AlCase_8 =:= 207; AlCase_8 =:= 141; AlCase_8 =:= 183; AlCase_8 =:= 266 -> (xa_be_x64_crf_wk(al_nth(1, Ins), Cs) bor xa_be_x64_crf_rd(al_nth(1, Ins), Cs));
                    AlCase_9 when AlCase_9 =:= 10; AlCase_9 =:= 13; AlCase_9 =:= 63; AlCase_9 =:= 64; AlCase_9 =:= 65; AlCase_9 =:= 66; AlCase_9 =:= 238; AlCase_9 =:= 142 -> xa_be_x64_crf_rd(al_nth(1, Ins), Cs);
                    AlCase_10 when AlCase_10 =:= 22; AlCase_10 =:= 28; AlCase_10 =:= 263 -> (xa_be_x64_crf_rd(al_nth(1, Ins), Cs) bor xa_be_x64_crf_rd(al_nth(2, Ins), Cs));
                    AlCase_11 when AlCase_11 =:= 3; AlCase_11 =:= 39; AlCase_11 =:= 136; AlCase_11 =:= 144; AlCase_11 =:= 74 -> (xa_be_x64_crf_rd(al_nth(1, Ins), Cs) bor xa_be_x64_crf_rd(al_nth(3, Ins), Cs));
                    AlCase_12 when AlCase_12 =:= 41; AlCase_12 =:= 43; AlCase_12 =:= 45; AlCase_12 =:= 188; AlCase_12 =:= 190; AlCase_12 =:= 248 -> (xa_be_x64_crf_rd(al_nth(1, Ins), Cs) bor (xa_be_x64_crf_rd(al_nth(2, Ins), Cs) bor xa_be_x64_crf_rd(al_nth(3, Ins), Cs)));
                    17 -> case (al_nth(2, Ins) =:= Cs) of
                        true -> -1;
                        false -> xa_be_x64_crf_rd(al_nth(2, Ins), Cs)
                    end;
                    AlCase_13 when AlCase_13 =:= 72; AlCase_13 =:= 73 -> (xa_be_x64_crf_rd(al_nth(1, Ins), Cs) bor (xa_be_x64_crf_rd(al_nth(3, Ins), Cs) bor xa_be_x64_crf_wk(al_nth(3, Ins), Cs)));
                    76 -> (xa_be_x64_crf_wr(al_nth(2, Ins), Cs) bor (xa_be_x64_crf_rd(al_nth(2, Ins), Cs) bor xa_be_x64_crf_rd(al_nth(3, Ins), Cs)));
                    140 -> (xa_be_x64_crf_wr(al_nth(2, Ins), Cs) bor xa_be_x64_crf_rd(al_nth(2, Ins), Cs));
                    145 -> (xa_be_x64_crf_wk(al_nth(2, Ins), Cs) bor xa_be_x64_crf_rd(al_nth(3, Ins), Cs));
                    _ -> -1
                end
            end
        end
    end.

%% Build `lbl -> index` map for instruction vector `v`; returns nil if any label is duplicated.
% local
xa_be_x64_crf_lbl_idx(V, I, N, LblM) ->
    case (I >= N) of
        true -> LblM;
        false ->
            Ins = al_at(V, I),
            case (al_car(Ins) =:= 0) of
                true ->
                    Lbl = al_nth(1, Ins),
                    case maps:is_key(Lbl, LblM) of
                        true -> nil;
                        false -> xa_be_x64_crf_lbl_idx(V, al_wrap((I + 1)), N, al_put(LblM, Lbl, I))
                    end;
                false -> xa_be_x64_crf_lbl_idx(V, al_wrap((I + 1)), N, LblM)
            end
    end.

%% Populate per-instruction `(cs, r11)` rw masks in `rw`; returns nil on any unmodeled op or same-ins `cs`+`r11` touch.
% local
% !unique: Rw: !i64-vec
% -spec xa_be_x64_crf_fill_rw(any(), any(), any(), any(), any(), list(integer())) -> any().
xa_be_x64_crf_fill_rw(V, I, N, Cs, SaveOff, Rw) ->
    case (I >= N) of
        true -> Rw;
        false ->
            M = xa_be_x64_crf_rw11(al_at(V, I), Cs, SaveOff),
            case ((M < 0) orelse ((not ((M band 7) =:= 0)) andalso (not ((M band 56) =:= 0)))) of
                true -> nil;
                false -> xa_be_x64_crf_fill_rw(V, al_wrap((I + 1)), N, Cs, SaveOff, i64_vec_set(Rw, I, M))
            end
    end.

%% Compute 2-bit live-out mask `(bit0=cs, bit1=r11)` after instruction `i` in `v`, or `-1` on invalid control flow.
% local
xa_be_x64_crf_live_out(V, I, N, LblM, LiveIn) ->
    Ins = al_at(V, I),
    Op = al_car(Ins),
    Next = al_wrap((I + 1)),
    case (Op =:= 21) of
        true -> 0;
        false -> case ((Op =:= 9) andalso al_truthy(xa_be_x64_noreturn_rt_p(al_nth(1, Ins)))) of
            true -> 0;
            false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                true -> Tgt = al_nth(1, Ins),
                case maps:is_key(Tgt, LblM) of
                    true -> al_at(LiveIn, maps:get(Tgt, LblM, nil));
                    false -> case al_truthy(xa_be_x64_noreturn_rt_p(Tgt)) of
                        true -> 0;
                        false -> -1
                    end
                end;
                false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                    true -> Tgt_1 = al_nth(2, Ins),
                    TIn = case maps:is_key(Tgt_1, LblM) of
                        true -> al_at(LiveIn, maps:get(Tgt_1, LblM, nil));
                        false -> case al_truthy(xa_be_x64_noreturn_rt_p(Tgt_1)) of
                            true -> 0;
                            false -> -1
                        end
                    end,
                    case ((TIn < 0) orelse (Next >= N)) of
                        true -> -1;
                        false -> (al_at(LiveIn, Next) bor TIn)
                    end;
                    false -> case (Next < N) of
                        true -> al_at(LiveIn, Next);
                        false -> case (Op =:= 75) of
                            true -> 0;
                            false -> -1
                        end
                    end
                end
            end
        end
    end.

%% Backward fixed-point liveness sweep for `(cs, r11)` across `v[n-1..0]`; returns converged `live-in` or nil.
% local
% !unique: LiveIn: !i64-vec
% -spec xa_be_x64_crf_lv_sweep(any(), any(), any(), any(), any(), list(integer()), any(), any()) -> any().
xa_be_x64_crf_lv_sweep(V, I, N, LblM, Rw, LiveIn, Iter, Chg) ->
    case (I < 0) of
        true -> case (not al_truthy(Chg)) of
            true -> LiveIn;
            false -> case (Iter >= al_wrap((N + 4))) of
                true -> nil;
                false -> xa_be_x64_crf_lv_sweep(V, al_wrap((N - 1)), N, LblM, Rw, LiveIn, al_wrap((Iter + 1)), nil)
            end
        end;
        false -> Ins = al_at(V, I),
        Op = al_car(Ins),
        Next = al_wrap((I + 1)),
        Out = case (Op =:= 21) of
            true -> 0;
            false -> case ((Op =:= 9) andalso al_truthy(xa_be_x64_noreturn_rt_p(al_nth(1, Ins)))) of
                true -> 0;
                false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                    true -> Tgt = al_nth(1, Ins),
                    case maps:is_key(Tgt, LblM) of
                        true -> al_at(LiveIn, maps:get(Tgt, LblM, nil));
                        false -> case al_truthy(xa_be_x64_noreturn_rt_p(Tgt)) of
                            true -> 0;
                            false -> -1
                        end
                    end;
                    false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                        true -> Tgt_1 = al_nth(2, Ins),
                        TIn = case maps:is_key(Tgt_1, LblM) of
                            true -> al_at(LiveIn, maps:get(Tgt_1, LblM, nil));
                            false -> case al_truthy(xa_be_x64_noreturn_rt_p(Tgt_1)) of
                                true -> 0;
                                false -> -1
                            end
                        end,
                        case ((TIn < 0) orelse (Next >= N)) of
                            true -> -1;
                            false -> (al_at(LiveIn, Next) bor TIn)
                        end;
                        false -> case (Next < N) of
                            true -> al_at(LiveIn, Next);
                            false -> case (Op =:= 75) of
                                true -> 0;
                                false -> -1
                            end
                        end
                    end
                end
            end
        end,
        case (Out < 0) of
            true -> nil;
            false ->
                M = al_at(Rw, I),
                Rd = (case (not ((M band 1) =:= 0)) of
    true -> 1;
    false -> 0
end bor case (not ((M band 8) =:= 0)) of
    true -> 2;
    false -> 0
end),
                Kl = (case (not ((M band 4) =:= 0)) of
    true -> 1;
    false -> 0
end bor case (not ((M band 32) =:= 0)) of
    true -> 2;
    false -> 0
end),
                Nin = ((Out band (Kl bxor 3)) bor Rd),
                Old = al_at(LiveIn, I),
                case (Nin =:= Old) of
                    true -> xa_be_x64_crf_lv_sweep(V, al_wrap((I - 1)), N, LblM, Rw, LiveIn, Iter, Chg);
                    false -> xa_be_x64_crf_lv_sweep(V, al_wrap((I - 1)), N, LblM, Rw, i64_vec_set(LiveIn, I, Nin), Iter, true)
                end
        end
    end.

%% Verify zero interference between `cs` and `r11` (and zero returning calls with `cs` live-out) across `v[i..n)`.
% local
xa_be_x64_crf_no_conflict_p(V, I, N, LblM, Rw, LiveIn) ->
    case (I >= N) of
        true -> true;
        false ->
            In = al_at(LiveIn, I),
            Out = xa_be_x64_crf_live_out(V, I, N, LblM, LiveIn),
            M = al_at(Rw, I),
            case ((Out < 0) orelse
                (In =:= 3) orelse
                (Out =:= 3) orelse
                ((not ((M band 2) =:= 0)) andalso (not ((Out band 2) =:= 0))) orelse
                ((not ((M band 16) =:= 0)) andalso (not ((Out band 1) =:= 0))) orelse
                ((not ((M band 64) =:= 0)) andalso (not ((Out band 1) =:= 0)))) of
                true -> nil;
                false -> xa_be_x64_crf_no_conflict_p(V, al_wrap((I + 1)), N, LblM, Rw, LiveIn)
            end
    end.

%% Rewrite every body occurrence of `cs` to `r11` (11), keeping prologue save `(3 5 save-off cs)`, epilogue restore
%% `(2 cs 5 save-off)`, and frame push/pop `(18 5)` / `(19 5)` intact for `xa-be-x64-crf-rewrite`.
% local
xa_be_x64_crf_subst_all(Xs, Cs, SaveOff, DupM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (((Op =:= 3) andalso
                    (al_nth(1, Ins) =:= 5) andalso
                    (al_nth(2, Ins) =:= SaveOff) andalso
                    (al_nth(3, Ins) =:= Cs)) orelse
                ((Op =:= 2) andalso
                    (al_nth(1, Ins) =:= Cs) andalso
                    (al_nth(2, Ins) =:= 5) andalso
                    (al_nth(3, Ins) =:= SaveOff)) orelse
                (Ins =:= [18, 5]) orelse
                (Ins =:= [19, 5])) of
                true -> xa_be_x64_crf_subst_all(al_cdr(Xs), Cs, SaveOff, DupM, al_cons(Ins, Acc));
                false -> Sr = xa_be_x64_fcs_subst_ins(Ins, DupM),
                case al_truthy(al_car(Sr)) of
                    true -> xa_be_x64_crf_subst_all(al_cdr(Xs), Cs, SaveOff, DupM, al_cons(al_cdr(Sr), Acc));
                    false -> nil
                end
            end
    end.

%% True when RFLAGS is dead (overwritten before any flag-reading op) in straight-line `xs` (up to `fuel` ops).
% -spec xa_be_x64_pp_flags_dead_p(any(), integer()) -> any().
xa_be_x64_pp_flags_dead_p(Xs, Fuel) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 9) orelse
                (Op =:= 21) orelse
                (Op =:= 10) orelse
                (Op =:= 11) orelse
                (Op =:= 12) orelse
                (Op =:= 13) orelse
                (Op =:= 22) orelse
                (Op =:= 23) orelse
                (Op =:= 24) orelse
                (Op =:= 25) orelse
                (Op =:= 26) orelse
                (Op =:= 27) orelse
                (Op =:= 28) orelse
                (Op =:= 31) orelse
                (Op =:= 32) orelse
                (Op =:= 33) orelse
                (Op =:= 163) orelse
                (Op =:= 266)) of
                true -> true;
                false -> case ((Op =:= 5) orelse
                    (Op =:= 6) orelse
                    (Op =:= 7) orelse
                    (Op =:= 8) orelse
                    (Op =:= 76) orelse
                    (Op =:= 140) orelse
                    (Op =:= 29) orelse
                    (Op =:= 30) orelse
                    (Op =:= 263)) of
                    true -> nil;
                    false -> case ((Op =:= 0) orelse
                        (Op =:= 1) orelse
                        (Op =:= 2) orelse
                        (Op =:= 3) orelse
                        (Op =:= 4) orelse
                        (Op =:= 14) orelse
                        (Op =:= 38) orelse
                        (Op =:= 39) orelse
                        (Op =:= 40) orelse
                        (Op =:= 41) orelse
                        (Op =:= 42) orelse
                        (Op =:= 43) orelse
                        (Op =:= 44) orelse
                        (Op =:= 45) orelse
                        (Op =:= 51) orelse
                        (Op =:= 186) orelse
                        (Op =:= 191) orelse
                        (Op =:= 267) orelse
                        (Op =:= 135) orelse
                        (Op =:= 136) orelse
                        (Op =:= 137) orelse
                        (Op =:= 142) orelse
                        (Op =:= 143) orelse
                        (Op =:= 144) orelse
                        (Op =:= 148) orelse
                        (Op =:= 183) orelse
                        (Op =:= 187) orelse
                        (Op =:= 188) orelse
                        (Op =:= 245) orelse
                        (Op =:= 246) orelse
                        (Op =:= 247) orelse
                        (Op =:= 248) orelse
                        (Op =:= 261)) of
                        true -> xa_be_x64_pp_flags_dead_p(al_cdr(Xs), al_wrap((Fuel - 1)));
                        false -> nil
                    end
                end
            end
    end.

%% Scan a framed `no-tc`+`noguard` body collecting callee-saved regs referenced outside exact save/restore slots.
% local
xa_be_x64_framed_used_cs(Xs, SaveM, Used) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Used;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 2) andalso
                (al_nth(2, Ins) =:= 5) andalso
                maps:is_key(al_nth(1, Ins), SaveM) andalso
                (maps:get(al_nth(1, Ins), SaveM, nil) =:= al_nth(3, Ins))) of
                true -> xa_be_x64_framed_used_cs(al_cdr(Xs), SaveM, Used);
                false -> case ((Ins =:= [1, 4, 5]) orelse (Ins =:= [19, 5]) orelse (Ins =:= [18, 5])) of
                    true -> xa_be_x64_framed_used_cs(al_cdr(Xs), SaveM, Used);
                    false -> xa_be_x64_framed_used_cs(al_cdr(Xs), SaveM, (Used bor xa_be_x64_crf_ins_cs_mask(Ins)))
                end
            end
    end.

%% Rewrite a callee-saved reg `cs` to `r11` (11) across `xs` when exact CFG liveness proves `cs` is never live on
%% entry, never live across a returning call, and never interferes with `r11`. Returns rewritten `xs` or nil.
% local
xa_be_x64_crf_demote_one(Xs, Cs, SaveOff, _LtM, _Acc) ->
    V = xa_air_list_to_vec(Xs),
    N = al_len(V),
    LblM = case (N =< 0) of
        true -> nil;
        false -> xa_be_x64_crf_lbl_idx(V, 0, N, #{})
    end,
    Rw = case (LblM =:= nil orelse LblM =:= []) of
        true -> nil;
        false -> xa_be_x64_crf_fill_rw(V, 0, N, Cs, SaveOff, al_vec(lists:duplicate(N, 0)))
    end,
    LiveIn = case (Rw =:= nil orelse Rw =:= []) of
        true -> nil;
        false -> xa_be_x64_crf_lv_sweep(V, al_wrap((N - 1)), N, LblM, Rw, al_vec(lists:duplicate(N, 0)), 0, nil)
    end,
    case ((not (LiveIn =:= nil orelse LiveIn =:= [])) andalso
        (al_at(LiveIn, 0) =:= 0) andalso
        al_truthy(xa_be_x64_crf_no_conflict_p(V, 0, N, LblM, Rw, LiveIn))) of
        true -> xa_be_x64_crf_subst_all(Xs, Cs, SaveOff, al_put(#{}, Cs, 11), nil);
        false -> nil
    end.

%% Try to demote each callee-saved reg in `kept` to `r11` (eliminating `push`/`pop`); returns `(cons new-ir new-kept)`.
xa_be_x64_crf_demote_loop(Ir, Kept, LtM, AccKept) ->
    case (Kept =:= nil orelse Kept =:= []) of
        true -> al_cons(Ir, lists:reverse(AccKept));
        false ->
            Sv = al_car(Kept),
            Dem = xa_be_x64_crf_demote_one(Ir, al_cdr(Sv), al_car(Sv), LtM, nil),
            case (Dem =:= nil orelse Dem =:= []) of
                true -> xa_be_x64_crf_demote_loop(Ir, al_cdr(Kept), LtM, al_cons(Sv, AccKept));
                false -> xa_be_x64_crf_demote_loop(Dem, al_cdr(Kept), LtM, AccKept)
            end
    end.

%% Drop unused callee-saved saves/restores from a framed `no-tc`+`noguard` function and update its `(20 hdr)` tag.
% local
xa_be_x64_framed_strip_cs(Xs, DropM, NewHdr, DonePro, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((not al_truthy(DonePro)) andalso (Op =:= 20)) of
                true -> xa_be_x64_framed_strip_cs(al_cdr(Xs), DropM, NewHdr, true, al_cons([20, NewHdr], Acc));
                false -> case ((Op =:= 3) andalso
                    (al_nth(1, Ins) =:= 5) andalso
                    maps:is_key(al_nth(3, Ins), DropM) andalso
                    (maps:get(al_nth(3, Ins), DropM, nil) =:= al_nth(2, Ins))) of
                    true -> xa_be_x64_framed_strip_cs(al_cdr(Xs), DropM, NewHdr, DonePro, Acc);
                    false -> case ((Op =:= 2) andalso
                        (al_nth(2, Ins) =:= 5) andalso
                        maps:is_key(al_nth(1, Ins), DropM) andalso
                        (maps:get(al_nth(1, Ins), DropM, nil) =:= al_nth(3, Ins))) of
                        true -> xa_be_x64_framed_strip_cs(al_cdr(Xs), DropM, NewHdr, DonePro, Acc);
                        false -> xa_be_x64_framed_strip_cs(al_cdr(Xs), DropM, NewHdr, DonePro, al_cons(Ins, Acc))
                    end
                end
            end
    end.

%% Build `cs -> off` map for unused saves (absent from `used-cs`) and `kept` `(reg-name . off)` pairs for hdr tag.
%% Names all 5 callee-saved GPRs (`rbx`, `r12`..`r15`) and returns nil if any kept register or `r12`/`r13` slot is unsupported.
% local
xa_be_x64_framed_split_cs(Saves, UsedCs, DropM, Kept) ->
    case (Saves =:= nil orelse Saves =:= []) of
        true -> al_cons(DropM, lists:reverse(Kept));
        false ->
            Sv = al_car(Saves),
            Off = al_car(Sv),
            R = al_cdr(Sv),
            case ((UsedCs band al_wrap((1 bsl (R band 63)))) =:= 0) of
                true -> xa_be_x64_framed_split_cs(al_cdr(Saves), UsedCs, al_put(DropM, R, Off), Kept);
                false ->
                    Rn = case (R =:= 3) of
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
                    end,
                    Q = (al_wrap((0 - Off)) bsr 3),
                    case ((Rn =:= nil orelse Rn =:= []) orelse
                        (((R =:= 12) orelse (R =:= 13)) andalso
                            ((not ((Off band 7) =:= 0)) orelse (Q < 2) orelse (Q > 6)))) of
                        true -> nil;
                        false -> xa_be_x64_framed_split_cs(al_cdr(Saves), UsedCs, DropM, al_cons(al_cons(Rn, Off), Kept))
                    end
            end
    end.

%% Trim unused callee-saved saves/restores in a framed `no-tc`+`noguard` function (when `crf` could not fire).
xa_be_x64_trim_framed_cs(Ir) ->
    Sp = xa_be_x64_fcs_split_pro(Ir, nil),
    case (Sp =:= nil orelse Sp =:= []) of
        true -> Ir;
        false ->
            Saves = al_nth(1, Sp),
            Sm = al_car(xa_be_x64_fcs_save_maps(Saves, #{}, #{})),
            Used = xa_be_x64_framed_used_cs(al_nth(2, Sp), Sm, 0),
            Sd = xa_be_x64_framed_split_cs(Saves, Used, #{}, nil),
            case ((Sd =:= nil orelse Sd =:= []) orelse (al_len(al_car(Sd)) =:= 0)) of
                true -> Ir;
                false -> xa_be_x64_framed_strip_cs(Ir, al_car(Sd), xa_be_x64_nhr_hdr_tag(al_cdr(Sd)), nil, nil)
            end
    end.

%% True when GPR `r` (non-callee-saved caller reg) is dead at label `lbl`: the target returns a constant
%% (`mov r0, imm` / `xor r0, r0`) after optional callee-saved pops (`19`), `add rsp` (`11 4`), or rbp epilogue.
xa_be_x64_pp_dead_at_lbl_p(R, Lbl, LtM, SingleRetP) ->
    Tail = maps:get(Lbl, LtM, nil),
    case ((Tail =:= nil orelse Tail =:= []) orelse
        (R =:= 3) orelse
        (R =:= 4) orelse
        (R =:= 5) orelse
        (R =:= 12) orelse
        (R =:= 13) orelse
        (R =:= 14) orelse
        (R =:= 15)) of
        true -> nil;
        false -> xa_be_x64_pp_const_ret_p(R, Tail, 12, SingleRetP)
    end.

%% True when GPR `r` is a caller-saved scratch register never used as a SysV argument (only rax=0, r10=10, r11=11).
% local
xa_be_x64_pp_non_arg_p(R) ->
    ((R =:= 0) orelse (R =:= 10) orelse (R =:= 11)).

%% Walk up to `fuel` instructions at a target checking that `r` is never read before `ret` or an overwrite of `r`.
% -spec xa_be_x64_pp_const_ret_p(any(), any(), integer(), any()) -> any().
xa_be_x64_pp_const_ret_p(R, Xs, Fuel, SingleRetP) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= 21) of
                true -> case al_truthy(SingleRetP) of
                    true -> (not (R =:= 0));
                    false -> ((R =:= 10) orelse (R =:= 11))
                end;
                false -> case (((Op =:= 7) orelse (Op =:= 9)) andalso al_truthy(xa_be_x64_noreturn_rt_p(al_nth(1, Ins)))) of
                    true -> xa_be_x64_pp_non_arg_p(R);
                    false -> case ((Op =:= 4) andalso (al_car(al_cdr(Ins)) =:= R)) of
                        true -> true;
                        false -> case (((Op =:= 27) orelse (Op =:= 163)) andalso
                            (al_car(al_cdr(Ins)) =:= R) andalso
                            (al_nth(2, Ins) =:= R)) of
                            true -> true;
                            false -> case ((Op =:= 4) orelse
                                (((Op =:= 27) orelse (Op =:= 163)) andalso (al_car(al_cdr(Ins)) =:= al_nth(2, Ins)))) of
                                true -> xa_be_x64_pp_const_ret_p(R, al_cdr(Xs), al_wrap((Fuel - 1)), SingleRetP);
                                false -> case ((Op =:= 2) andalso (al_nth(2, Ins) =:= 5) andalso (not (al_car(al_cdr(Ins)) =:= R))) of
                                    true -> xa_be_x64_pp_const_ret_p(R, al_cdr(Xs), al_wrap((Fuel - 1)), SingleRetP);
                                    false -> case ((Op =:= 33) andalso (not (al_car(al_cdr(Ins)) =:= R))) of
                                        true -> xa_be_x64_pp_const_ret_p(R, al_cdr(Xs), al_wrap((Fuel - 1)), SingleRetP);
                                        false -> case ((Op =:= 190) andalso
                                            (not (al_nth(1, Ins) =:= R)) andalso
                                            (not (al_nth(2, Ins) =:= R)) andalso
                                            (not (al_nth(3, Ins) =:= R))) of
                                            true -> xa_be_x64_pp_const_ret_p(R, al_cdr(Xs), al_wrap((Fuel - 1)), SingleRetP);
                                            false -> case ((Ins =:= [1, 4, 5]) orelse
                                                (Op =:= 19) orelse
                                                ((Op =:= 11) andalso (al_car(al_cdr(Ins)) =:= 4))) of
                                                true -> xa_be_x64_pp_const_ret_p(R, al_cdr(Xs), al_wrap((Fuel - 1)), SingleRetP);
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

%% True when the first non-label instruction at label `lbl` in `lt-m` immediately overwrites GPR `a` without reading it.
xa_be_x64_pp_lbl_overwrites_p(A, Lbl, LtM) ->
    xa_be_x64_pp_first_ow_p(A, maps:get(Lbl, LtM, nil), 4).

%% Walk up to `fuel` leading labels/NOPs checking if the first real instruction overwrites `a` without reading `a`.
%% Single-base `[base+disp]` ops (`2, 14, 135`) check `base=(nth 2)`; indexed ops (`40, 42, 44, 120, 148, 187`) check both `base` and `idx`.
% local
% -spec xa_be_x64_pp_first_ow_p(any(), any(), integer()) -> any().
xa_be_x64_pp_first_ow_p(A, Xs, Fuel) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 0) orelse (Op =:= 51) orelse (Op =:= 191) orelse (Op =:= 267)) of
                true -> xa_be_x64_pp_first_ow_p(A, al_cdr(Xs), al_wrap((Fuel - 1)));
                false -> case ((Op =:= 4) andalso (al_car(al_cdr(Ins)) =:= A)) of
                    true -> true;
                    false -> case (((Op =:= 27) orelse (Op =:= 163)) andalso
                        (al_car(al_cdr(Ins)) =:= A) andalso
                        (al_nth(2, Ins) =:= A)) of
                        true -> true;
                        false -> case (((Op =:= 1) orelse
                                (Op =:= 2) orelse
                                (Op =:= 14) orelse
                                (Op =:= 38) orelse
                                (Op =:= 135) orelse
                                (Op =:= 143) orelse
                                (Op =:= 245) orelse
                                (Op =:= 261)) andalso
                            (al_car(al_cdr(Ins)) =:= A) andalso
                            (not (al_nth(2, Ins) =:= A))) of
                            true -> true;
                            false -> case (((Op =:= 40) orelse
                                    (Op =:= 42) orelse
                                    (Op =:= 44) orelse
                                    (Op =:= 120) orelse
                                    (Op =:= 148) orelse
                                    (Op =:= 187) orelse
                                    (Op =:= 246) orelse
                                    (Op =:= 247)) andalso
                                (al_car(al_cdr(Ins)) =:= A) andalso
                                (not (al_nth(2, Ins) =:= A)) andalso
                                (not (al_nth(3, Ins) =:= A))) of
                                true -> true;
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Tail-recursive worklist proving GPR `a` is overwritten before any read along every `(xs . fuel)` branch path.
%% At `ret` (21) `r10`/`r11` are always dead; volatile non-return GPRs (`rcx,rdx,r8,r9`) are dead only when `single-ret-p` is true.
% local
xa_be_x64_pp_ow_work(A, Work, LtM, SingleRetP) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> true;
        false ->
            Item = al_car(Work),
            Xs = al_car(Item),
            Fuel = al_cdr(Item),
            RestW = al_cdr(Work),
            case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
                true -> nil;
                false ->
                    Ins = al_car(Xs),
                    Op = al_car(Ins),
                    case ((Op =:= 0) orelse (Op =:= 51) orelse (Op =:= 191) orelse (Op =:= 267) orelse (Op =:= 186)) of
                        true -> xa_be_x64_pp_ow_work(A, al_cons(al_cons(al_cdr(Xs), al_wrap((Fuel - 1))), RestW), LtM, SingleRetP);
                        false -> case (Op =:= 21) of
                            true -> case ((A =:= 10) orelse
                                (A =:= 11) orelse
                                (al_truthy(SingleRetP) andalso ((A =:= 1) orelse (A =:= 2) orelse (A =:= 8) orelse (A =:= 9)))) of
                                true -> xa_be_x64_pp_ow_work(A, RestW, LtM, SingleRetP);
                                false -> nil
                            end;
                            false -> case (((Op =:= 7) orelse (Op =:= 9)) andalso al_truthy(xa_be_x64_noreturn_rt_p(al_nth(1, Ins)))) of
                                true -> case al_truthy(xa_be_x64_pp_non_arg_p(A)) of
                                    true -> xa_be_x64_pp_ow_work(A, RestW, LtM, SingleRetP);
                                    false -> nil
                                end;
                                false -> case (((Op =:= 7) orelse (Op =:= 8)) andalso maps:is_key(al_nth(1, Ins), LtM)) of
                                    true -> xa_be_x64_pp_ow_work(
                                        A,
                                        al_cons(al_cons(maps:get(al_nth(1, Ins), LtM, nil), al_wrap((Fuel - 1))), RestW),
                                        LtM,
                                        SingleRetP
                                    );
                                    false -> case ((((Op =:= 1) orelse
                                                (Op =:= 2) orelse
                                                (Op =:= 14) orelse
                                                (Op =:= 38) orelse
                                                (Op =:= 135) orelse
                                                (Op =:= 143) orelse
                                                (Op =:= 245) orelse
                                                (Op =:= 261)) andalso
                                            (al_car(al_cdr(Ins)) =:= A) andalso
                                            (not (al_nth(2, Ins) =:= A))) orelse
                                        (((Op =:= 40) orelse
                                                (Op =:= 42) orelse
                                                (Op =:= 44) orelse
                                                (Op =:= 120) orelse
                                                (Op =:= 148) orelse
                                                (Op =:= 187) orelse
                                                (Op =:= 246) orelse
                                                (Op =:= 247)) andalso
                                            (al_car(al_cdr(Ins)) =:= A) andalso
                                            (not (al_nth(2, Ins) =:= A)) andalso
                                            (not (al_nth(3, Ins) =:= A))) orelse
                                        ((Op =:= 4) andalso (al_car(al_cdr(Ins)) =:= A)) orelse
                                        (((Op =:= 27) orelse (Op =:= 163)) andalso
                                            (al_car(al_cdr(Ins)) =:= A) andalso
                                            (al_nth(2, Ins) =:= A))) of
                                        true -> xa_be_x64_pp_ow_work(A, RestW, LtM, SingleRetP);
                                        false -> case ((((Op =:= 1) orelse
                                                    (Op =:= 2) orelse
                                                    (Op =:= 14) orelse
                                                    (Op =:= 38) orelse
                                                    (Op =:= 135) orelse
                                                    (Op =:= 143) orelse
                                                    (Op =:= 245) orelse
                                                    (Op =:= 261)) andalso
                                                (not (al_car(al_cdr(Ins)) =:= A)) andalso
                                                (not (al_nth(2, Ins) =:= A))) orelse
                                            (((Op =:= 40) orelse
                                                    (Op =:= 42) orelse
                                                    (Op =:= 44) orelse
                                                    (Op =:= 120) orelse
                                                    (Op =:= 148) orelse
                                                    (Op =:= 187) orelse
                                                    (Op =:= 246) orelse
                                                    (Op =:= 247)) andalso
                                                (not (al_car(al_cdr(Ins)) =:= A)) andalso
                                                (not (al_nth(2, Ins) =:= A)) andalso
                                                (not (al_nth(3, Ins) =:= A))) orelse
                                            (((Op =:= 4) orelse
                                                    (Op =:= 10) orelse
                                                    (Op =:= 11) orelse
                                                    (Op =:= 12) orelse
                                                    (Op =:= 13) orelse
                                                    (Op =:= 31) orelse
                                                    (Op =:= 32) orelse
                                                    (Op =:= 33) orelse
                                                    (Op =:= 34) orelse
                                                    (Op =:= 35) orelse
                                                    (Op =:= 36) orelse
                                                    (Op =:= 61) orelse
                                                    (Op =:= 62) orelse
                                                    (Op =:= 137) orelse
                                                    (Op =:= 138) orelse
                                                    (Op =:= 207) orelse
                                                    (Op =:= 266) orelse
                                                    (Op =:= 141) orelse
                                                    (Op =:= 142) orelse
                                                    (Op =:= 183)) andalso
                                                (not (al_car(al_cdr(Ins)) =:= A))) orelse
                                            ((Op =:= 140) andalso (not (al_nth(2, Ins) =:= A))) orelse
                                            (((Op =:= 22) orelse
                                                    (Op =:= 25) orelse
                                                    (Op =:= 26) orelse
                                                    (Op =:= 27) orelse
                                                    (Op =:= 23) orelse
                                                    (Op =:= 24) orelse
                                                    (Op =:= 28) orelse
                                                    (Op =:= 163) orelse
                                                    (Op =:= 263)) andalso
                                                (not (al_car(al_cdr(Ins)) =:= A)) andalso
                                                (not (al_nth(2, Ins) =:= A))) orelse
                                            (((Op =:= 3) orelse (Op =:= 39) orelse (Op =:= 136) orelse (Op =:= 144)) andalso
                                                (not (al_car(al_cdr(Ins)) =:= A)) andalso
                                                (not (al_nth(3, Ins) =:= A))) orelse
                                            (((Op =:= 188) orelse (Op =:= 190) orelse (Op =:= 248)) andalso
                                                (not (al_nth(1, Ins) =:= A)) andalso
                                                (not (al_nth(2, Ins) =:= A)) andalso
                                                (not (al_nth(3, Ins) =:= A))) orelse
                                            ((Op =:= 77) andalso (not (al_car(al_cdr(Ins)) =:= A)) andalso (not (al_nth(2, Ins) =:= A)))) of
                                            true -> xa_be_x64_pp_ow_work(A, al_cons(al_cons(al_cdr(Xs), al_wrap((Fuel - 1))), RestW), LtM, SingleRetP);
                                            false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                                                true -> Tgt = al_nth(2, Ins),
                                                case (al_truthy(xa_be_x64_pp_dead_at_lbl_p(A, Tgt, LtM, SingleRetP)) orelse
                                                    al_truthy(xa_be_x64_pp_lbl_overwrites_p(A, Tgt, LtM))) of
                                                    true -> xa_be_x64_pp_ow_work(A, al_cons(al_cons(al_cdr(Xs), al_wrap((Fuel - 1))), RestW), LtM, SingleRetP);
                                                    false -> case ((Fuel > 12) andalso maps:is_key(Tgt, LtM)) of
                                                        true -> xa_be_x64_pp_ow_work(
                                                            A,
                                                            [al_cons(al_cdr(Xs), al_wrap((Fuel - 1))) | al_cons(al_cons(maps:get(Tgt, LtM, nil), al_wrap((Fuel - 12))), RestW)],
                                                            LtM,
                                                            SingleRetP
                                                        );
                                                        false -> nil
                                                    end
                                                end;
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

%% True when `xs` overwrites GPR `a` without reading it (conservative: only `r10`/`r11` dead at `ret`).
% -spec xa_be_x64_pp_overwrites_soon_p(any(), any(), any(), integer()) -> any().
xa_be_x64_pp_overwrites_soon_p(A, Xs, LtM, Fuel) ->
    xa_be_x64_pp_ow_work(A, [al_cons(Xs, Fuel)], LtM, nil).

%% Single-return-aware variant: treats volatile non-return GPRs (`rcx,rdx,r8,r9`) as dead at `ret` only when `single-ret-p` is true.
% -spec xa_be_x64_pp_overwrites_soon_sr_p(any(), any(), any(), integer(), any()) -> any().
xa_be_x64_pp_overwrites_soon_sr_p(A, Xs, LtM, Fuel, SingleRetP) ->
    xa_be_x64_pp_ow_work(A, [al_cons(Xs, Fuel)], LtM, SingleRetP).

%% True when `r` is dead at branch target `lbl` (either returning a constant or overwritten before any read).
xa_be_x64_pp_dead_at_tgt_p(R, Lbl, LtM, SingleRetP) ->
    case xa_be_x64_pp_dead_at_lbl_p(R, Lbl, LtM, SingleRetP) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_be_x64_pp_lbl_overwrites_p(R, Lbl, LtM) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_be_x64_pp_overwrites_soon_sr_p(R, maps:get(Lbl, LtM, nil), LtM, 36, SingleRetP)
            end
    end.

%% Scan reversed cmod data list `xs` (up to `lim` items) for an immutable 16B constant pool entry matching `(lo, hi)`
%% whose label carries prefix `pfx` (`"xbx_dfk_"` or `"xbx_vb16_"`), returning the existing label or nil.
% local
xa_be_x64_find_fp_pool_lbl(Xs, Lo, Hi, Pfx, Lim) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Lim =< 0)) of
        true -> nil;
        false ->
            D0 = al_car(Xs),
            R1 = al_cdr(Xs),
            case ((is_list(D0) andalso D0 =/= []) andalso
                (al_car(D0) =:= 46) andalso
                (al_car(al_cdr(D0)) =:= Hi) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                al_pairp(al_car(R1)) andalso
                (al_car(al_car(R1)) =:= 46) andalso
                (al_car(al_cdr(al_car(R1))) =:= Lo)) of
                true ->
                    R2 = al_cdr(R1),
                    case ((is_list(R2) andalso R2 =/= []) andalso
                        al_pairp(al_car(R2)) andalso
                        (al_car(al_car(R2)) =:= 0) andalso
                        is_list(al_car(al_cdr(al_car(R2)))) andalso
                        al_truthy(begin
                            P = string_find(al_car(al_cdr(al_car(R2))), Pfx, 0),
                            (is_number(P) andalso (P >= 0))
                        end) andalso
                        al_pairp(al_cdr(R2)) andalso
                        (al_car(al_cdr(R2)) =:= [50])) of
                        true -> al_car(al_cdr(al_car(R2)));
                        false -> xa_be_x64_find_fp_pool_lbl(R1, Lo, Hi, Pfx, al_wrap((Lim - 1)))
                    end;
                false -> xa_be_x64_find_fp_pool_lbl(R1, Lo, Hi, Pfx, al_wrap((Lim - 1)))
            end
    end.

%% Load a deduplicated 16-byte static data constant `(lo, hi)` into `xreg` via RIP-relative `movdqu` (op 180),
%% reusing any matching `pfx` pool slot already emitted in `cmod`.
xa_be_x64_emit_pool_v16_load(Lo, Hi, Pfx, Xreg, St) ->
    Hit = xa_be_x64_find_fp_pool_lbl(xa_cmod_xcmdata(al_nth(2, St)), Lo, Hi, Pfx, 512),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> xa_be_x64_emit([180, Xreg, Hit], St);
        false ->
            Lp = xa_be_x64_new_data_lbl(Pfx, St),
            Lbl = al_car(Lp),
            St1 = al_cdr(Lp),
            Cm1 = begin
                _Th1 = al_nth(2, St1),
                _Th2 = xa_cmod_emit_data([50], _Th1),
                _Th3 = xa_cmod_emit_data([0, Lbl], _Th2),
                _Th4 = xa_cmod_emit_data([46, Lo], _Th3),
                xa_cmod_emit_data([46, Hi], _Th4)
            end,
            xa_be_x64_emit([180, Xreg, Lbl], [al_nth(0, St1), al_nth(1, St1), Cm1])
    end.

%% Materialize 64-bit IEEE-754 bits into `xreg`: `pxor` for +0.0 (never -0.0), else deduplicated RIP-relative `movdqu`.
xa_be_x64_emit_f64_bits_xmm(Bits, Xreg, St) ->
    case (Bits =:= 0) of
        true -> xa_be_x64_emit([168, Xreg, Xreg], St);
        false -> xa_be_x64_emit_pool_v16_load(Bits, 0, "xbx_dfk_", Xreg, St)
    end.

%% Load an AIR operand into `xreg`, pooling `imm-f` constants via `xa-be-x64-emit-f64-bits-xmm` and narrowing to f32
%% via `cvtsd2ss` when `ety` is `"f32"` (skipping `cvtsd2ss` for +0.0).
xa_be_x64_load_op_xmm_pooled(Op, Ety, Xreg, LocMap, Vmap, Fr, DataMap, St) ->
    case (xa_air_v_op_tag(Op) =:= 'imm-f') of
        true ->
            Bits = xa_be_a64_imm_f_bits(xa_air_v_op_arg1(Op)),
            case (Bits =:= 0) of
                true -> xa_be_x64_emit([168, Xreg, Xreg], St);
                false ->
                    St1 = xa_be_x64_emit_pool_v16_load(Bits, 0, "xbx_dfk_", Xreg, St),
                    case (Ety =:= "f32") of
                        true -> xa_be_x64_emit([117, Xreg, Xreg], St1);
                        false -> St1
                    end
            end;
        false ->
            St1_1 = xa_be_x64_load_op_xmm(Op, Xreg, LocMap, Vmap, Fr, DataMap, St),
            case ((Ety =:= "f32") andalso (not (xa_air_v_op_tag(Op) =:= var))) of
                true -> xa_be_x64_emit([117, Xreg, Xreg], St1_1);
                false -> St1_1
            end
    end.

%% True when `ins` is a non-rbp SIB indexed load whose base or index register equals `r`.
% local
xa_be_x64_dcl_sib_load_p(Ins, R) ->
    case (is_list(Ins) andalso Ins =/= []) of
        true ->
            case al_truthy(case al_car(Ins) of
                AlCase_1 when AlCase_1 =:= 40; AlCase_1 =:= 42; AlCase_1 =:= 44; AlCase_1 =:= 120; AlCase_1 =:= 187; AlCase_1 =:= 246; AlCase_1 =:= 247 -> true;
                _ -> nil
            end) of
                true ->
                    begin
                        B = al_nth(2, Ins),
                        Ix = al_nth(3, Ins),
                        ((not (B =:= 5)) andalso (not (Ix =:= 5)) andalso ((B =:= R) orelse (Ix =:= R)))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when `tgt` is safe as the inverted `(5 !cc tgt)` target from a cold stub's `(5/6 cc L); (7 tgt)`:
%% either a local label or a non-tail-guard `rt_*` runtime trap (never an external `xfn_*` function or `rt_tail_guard*`).
% local
xa_be_x64_dcl_err_tgt_ok_p(Tgt) ->
    case xa_be_x64_peep_local_lbl_p(Tgt) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case is_list(Tgt) of
                true ->
                    case (al_len(Tgt) >= 4) of
                        true ->
                            case al_truthy(string_eq_at(Tgt, 0, "rt_")) of
                                true ->
                                    ((not (Tgt =:= "rt_tail_guard")) andalso (not (Tgt =:= "rt_tail_guard_chk")));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Scan IR to collect `(1 r s); (0 L); <sib-load(r)>` candidates where every jump to `L` is a backward `(7 L)` or
%% invertible `(5/6 cc L); (7 L_err)` (from an out-of-line cold stub placed after `L`, preserving `cold-first`).
% local
xa_be_x64_dcl_scan(Xs, ColdFirst, SeenM, BadM, CjmpM, CandM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_vec([BadM, CjmpM, CandM]);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Op =:= 60) orelse (Op =:= 46)) of
                true -> nil;
                false -> case (Op =:= 0) of
                    true -> xa_be_x64_dcl_scan(R1, ColdFirst, al_put(SeenM, al_car(al_cdr(Ins)), true), BadM, CjmpM, CandM);
                    false -> case (Op =:= 7) of
                        true -> Tgt = al_car(al_cdr(Ins)),
                        case (al_truthy(xa_be_x64_peep_local_lbl_p(Tgt)) andalso maps:is_key(Tgt, SeenM)) of
                            true ->
                                xa_be_x64_dcl_scan(
                                    R1,
                                    ColdFirst,
                                    SeenM,
                                    BadM,
                                    al_put(CjmpM, Tgt, al_wrap((case maps:is_key(Tgt, CjmpM) of
                                        true -> maps:get(Tgt, CjmpM, nil);
                                        false -> 0
                                    end + 1))),
                                    CandM
                                );
                            false -> xa_be_x64_dcl_scan(R1, ColdFirst, SeenM, al_put(BadM, Tgt, true), CjmpM, CandM)
                        end;
                        false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                            true -> Tgt_1 = al_nth(2, Ins),
                            case (al_truthy(xa_be_x64_peep_local_lbl_p(Tgt_1)) andalso
                                maps:is_key(Tgt_1, SeenM) andalso
                                al_truthy(xa_be_x64_invertible_cc_p(al_nth(1, Ins))) andalso
                                (is_list(R1) andalso R1 =/= []) andalso
                                (al_car(al_car(R1)) =:= 7) andalso
                                al_truthy(xa_be_x64_dcl_err_tgt_ok_p(al_car(al_cdr(al_car(R1)))))) of
                                true ->
                                    xa_be_x64_dcl_scan(
                                        al_cdr(R1),
                                        ColdFirst,
                                        SeenM,
                                        al_put(BadM, al_car(al_cdr(al_car(R1))), true),
                                        al_put(CjmpM, Tgt_1, al_wrap((case maps:is_key(Tgt_1, CjmpM) of
                                            true -> maps:get(Tgt_1, CjmpM, nil);
                                            false -> 0
                                        end + 1))),
                                        CandM
                                    );
                                false -> xa_be_x64_dcl_scan(R1, ColdFirst, SeenM, al_put(BadM, Tgt_1, true), CjmpM, CandM)
                            end;
                            false -> case ((Op =:= 15) orelse (Op =:= 16)) of
                                true -> xa_be_x64_dcl_scan(R1, ColdFirst, SeenM, al_put(BadM, al_nth(2, Ins), true), CjmpM, CandM);
                                false -> case ((Op =:= 8) orelse (Op =:= 9) orelse (Op =:= 17) orelse (Op =:= 47)) of
                                    true -> xa_be_x64_dcl_scan(R1, ColdFirst, SeenM, al_put(BadM, al_car(al_cdr(Ins)), true), CjmpM, CandM);
                                    false -> case ((Op =:= 1) andalso
                                        (is_list(R1) andalso R1 =/= []) andalso
                                        (al_car(al_car(R1)) =:= 0) andalso
                                        al_pairp(al_cdr(R1))) of
                                        true -> R = al_nth(1, Ins),
                                        S = al_nth(2, Ins),
                                        Lbl = al_car(al_cdr(al_car(R1))),
                                        Ld = al_car(al_cdr(R1)),
                                        case ((not (R =:= S)) andalso
                                            (not (R =:= 4)) andalso
                                            (not (R =:= 5)) andalso
                                            (not (S =:= 4)) andalso
                                            (not (S =:= 5)) andalso
                                            al_truthy(xa_be_x64_peep_local_lbl_p(Lbl)) andalso
                                            (not (al_car(R1) =:= ColdFirst)) andalso
                                            (not (Lbl =:= ColdFirst)) andalso
                                            al_truthy(xa_be_x64_dcl_sib_load_p(Ld, R))) of
                                            true ->
                                                xa_be_x64_dcl_scan(
                                                    R1,
                                                    ColdFirst,
                                                    SeenM,
                                                    case maps:is_key(Lbl, CandM) of
                                                        true -> al_put(BadM, Lbl, true);
                                                        false -> BadM
                                                    end,
                                                    CjmpM,
                                                    al_put(CandM, Lbl, Ld)
                                                );
                                            false -> xa_be_x64_dcl_scan(R1, ColdFirst, SeenM, BadM, CjmpM, CandM)
                                        end;
                                        false -> xa_be_x64_dcl_scan(R1, ColdFirst, SeenM, BadM, CjmpM, CandM)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Build `lbl -> (ld . fresh-lbl)` map using module-unique `.Ldcl_<lbl>` names for 1..2 backward stub returns.
% local
xa_be_x64_dcl_keep(Ks, BadM, CjmpM, CandM, KeepM) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> KeepM;
        false ->
            Lbl = al_car(Ks),
            Cnt = case maps:is_key(Lbl, CjmpM) of
                true -> maps:get(Lbl, CjmpM, nil);
                false -> 0
            end,
            case ((not maps:is_key(Lbl, BadM)) andalso (Cnt >= 1) andalso (Cnt =< 2)) of
                true ->
                    xa_be_x64_dcl_keep(
                        al_cdr(Ks),
                        BadM,
                        CjmpM,
                        CandM,
                        al_put(KeepM, Lbl, al_cons(maps:get(Lbl, CandM, nil), (".Ldcl_" ++ al_str(Lbl))))
                    );
                false -> xa_be_x64_dcl_keep(al_cdr(Ks), BadM, CjmpM, CandM, KeepM)
            end
    end.

%% Rewrite `(0 L); ld` to `ld; (0 L_new)`, `(7 L)` to `ld; (7 L_new)`, and `(5/6 cc L); (7 L_err)` to
%% `(5 !cc L_err); ld; (7 L_new)`, widening short branches (6 -> 5, 8 -> 7) so added bytes stay within rel32 range.
% local
xa_be_x64_dcl_rw(Xs, KeepM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Op =:= 0) andalso
                maps:is_key(al_car(al_cdr(Ins)), KeepM) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                (al_car(R1) =:= al_car(maps:get(al_car(al_cdr(Ins)), KeepM, nil)))) of
                true -> Ent = maps:get(al_car(al_cdr(Ins)), KeepM, nil),
                xa_be_x64_dcl_rw(al_cdr(R1), KeepM, [[0, al_cdr(Ent)] | al_cons(al_car(Ent), Acc)]);
                false -> case ((Op =:= 7) andalso maps:is_key(al_car(al_cdr(Ins)), KeepM)) of
                    true -> Ent_1 = maps:get(al_car(al_cdr(Ins)), KeepM, nil),
                    xa_be_x64_dcl_rw(R1, KeepM, [[7, al_cdr(Ent_1)] | al_cons(al_car(Ent_1), Acc)]);
                    false -> case (((Op =:= 5) orelse (Op =:= 6)) andalso
                        maps:is_key(al_nth(2, Ins), KeepM) andalso
                        (is_list(R1) andalso R1 =/= []) andalso
                        (al_car(al_car(R1)) =:= 7)) of
                        true -> Ent_2 = maps:get(al_nth(2, Ins), KeepM, nil),
                        Inv = [5, xa_be_x64_invert_cc(al_nth(1, Ins)), al_car(al_cdr(al_car(R1)))],
                        xa_be_x64_dcl_rw(al_cdr(R1), KeepM, [[7, al_cdr(Ent_2)] | [al_car(Ent_2) | al_cons(Inv, Acc)]]);
                        false -> case (Op =:= 6) of
                            true -> xa_be_x64_dcl_rw(R1, KeepM, al_cons([5, al_nth(1, Ins), al_nth(2, Ins)], Acc));
                            false -> case (Op =:= 8) of
                                true -> xa_be_x64_dcl_rw(R1, KeepM, al_cons([7, al_car(al_cdr(Ins))], Acc));
                                false -> xa_be_x64_dcl_rw(R1, KeepM, al_cons(Ins, Acc))
                            end
                        end
                    end
                end
            end
    end.

%% Update `ref-m` by replacing each duplicated cold-join label with its fresh post-load label.
% local
xa_be_x64_dcl_refs(Ks, KeepM, RefM) ->
    case ((Ks =:= nil orelse Ks =:= []) orelse (not is_map(RefM))) of
        true -> RefM;
        false ->
            Lbl = al_car(Ks),
            xa_be_x64_dcl_refs(
                al_cdr(Ks),
                KeepM,
                al_put(maps:remove(Lbl, RefM), al_cdr(maps:get(Lbl, KeepM, nil)), true)
            )
    end.

%% Duplicate a single hot-path SIB load into 1..2 cold stub return edges so hot `(1 r s); (0 L); ld(r)` fuses to `ld(s)`.
%% Returns `(new-ir . new-ref-m)`.
xa_be_x64_lv_dup_cold_load(IrList, RefM, ColdFirst) ->
    case ((IrList =:= nil orelse IrList =:= []) orelse (RefM =:= nil orelse RefM =:= [])) of
        true -> al_cons(IrList, RefM);
        false ->
            Sc = xa_be_x64_dcl_scan(IrList, ColdFirst, #{}, #{}, #{}, #{}),
            case ((Sc =:= nil orelse Sc =:= []) orelse (al_len(al_at(Sc, 2)) =:= 0)) of
                true -> al_cons(IrList, RefM);
                false ->
                    Km = xa_be_x64_dcl_keep(maps:keys(al_at(Sc, 2)), al_at(Sc, 0), al_at(Sc, 1), al_at(Sc, 2), #{}),
                    case (al_len(Km) =:= 0) of
                        true -> al_cons(IrList, RefM);
                        false -> al_cons(xa_be_x64_dcl_rw(IrList, Km, nil), xa_be_x64_dcl_refs(maps:keys(Km), Km, RefM))
                    end
            end
    end.

%% Return `(gc-lo . init-bad-m)` from the function prologue (`push rbp; mov rbp, rsp; push N`), seeding `init-bad-m`
%% with NHR `r12`/`r13` save slots for `0x5A5A5A__` headers, or nil (fail-closed) when no canonical prologue is found.
% local
xa_be_x64_lv_pro_gc_lo(Xs, Lim) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Lim =< 0)) of
        true -> nil;
        false -> case ((al_car(Xs) =:= [18, 5]) andalso
            al_pairp(al_cdr(Xs)) andalso
            (al_car(al_cdr(Xs)) =:= [1, 5, 4]) andalso
            al_pairp(al_cdr(al_cdr(Xs))) andalso
            (al_car(al_nth(2, Xs)) =:= 20) andalso
            is_number(al_car(al_cdr(al_nth(2, Xs))))) of
            true -> N = al_car(al_cdr(al_nth(2, Xs))),
            case ((N >= 1515870720) andalso (N =< 1515870975)) of
                true -> al_cons(-8, xa_be_x64_dss_nhr_mark(N, #{}));
                false -> case ((N >= 0) andalso (N =< 100000)) of
                    true -> al_cons(al_wrap((-8 - al_wrap((8 * N)))), #{});
                    false -> nil
                end
            end;
            false -> xa_be_x64_lv_pro_gc_lo(al_cdr(Xs), al_wrap((Lim - 1)))
        end
    end.

%% Mark every 8-byte aligned offset overlapping `[off, off + w - 1]` in `bad-m`.
% local
xa_be_x64_lv_mark_bad_span(Off, W, BadM) ->
    Lo = (Off band -8),
    Hi = (al_wrap((Off + al_wrap((W - 1)))) band -8),
    xa_be_x64_lv_mark_bad_loop(Lo, Hi, BadM).

%% Tail-recursive range-fill helper for `xa-be-x64-lv-mark-bad-span`.
% local
xa_be_x64_lv_mark_bad_loop(Cur, Hi, BadM) ->
    case (Cur > Hi) of
        true -> BadM;
        false -> xa_be_x64_lv_mark_bad_loop(al_wrap((Cur + 8)), Hi, al_put(BadM, Cur, true))
    end.

%% Prescan `xs` for strictly block-local 1-to-1 store->single-load raw stack slots (`off < gc-lo`, `off >= safe-min`).
%% Fails closed (returns nil) if `rbp` escapes into `[safe-min, gc-lo)` via `lea`, the frame header is written, or an
%% unknown op touches `rbp`. Same-block aligned 8-byte `movsd` (`96`/`95`) scratch uses on `tmp0..tmp3` stay block-local
%% without poisoning GPR emergency-scratch elimination on that slot.
% local
xa_be_x64_lv_ls_scan(Xs, GcLo, SafeMin, DefdM, ReadM, BadM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_be_x64_lv_ls_filter(maps:keys(ReadM), BadM, #{});
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Op =:= 0) orelse
                (Op =:= 5) orelse
                (Op =:= 6) orelse
                (Op =:= 7) orelse
                (Op =:= 8) orelse
                (Op =:= 9) orelse
                (Op =:= 21) orelse
                (Op =:= 59) orelse
                (Op =:= 60)) of
                true -> xa_be_x64_lv_ls_scan(R1, GcLo, SafeMin, #{}, ReadM, BadM);
                false -> case ((Op =:= 3) andalso (al_nth(1, Ins) =:= 5)) of
                    true -> Off = al_nth(2, Ins),
                    case ((Off =< -1) andalso (Off >= -15)) of
                        true -> nil;
                        false -> case ((Off < GcLo) andalso
                            (Off >= SafeMin) andalso
                            ((Off band 7) =:= 0) andalso
                            (not maps:is_key(Off, BadM))) of
                            true -> xa_be_x64_lv_ls_scan(R1, GcLo, SafeMin, al_put(DefdM, Off, gpr), ReadM, BadM);
                            false -> xa_be_x64_lv_ls_scan(R1, GcLo, SafeMin, DefdM, ReadM, xa_be_x64_lv_mark_bad_span(Off, 8, BadM))
                        end
                    end;
                    false -> case ((Op =:= 2) andalso (al_nth(2, Ins) =:= 5)) of
                        true -> Off_1 = al_nth(3, Ins),
                        case ((Off_1 < GcLo) andalso
                            (Off_1 >= SafeMin) andalso
                            ((Off_1 band 7) =:= 0) andalso
                            (maps:get(Off_1, DefdM, nil) =:= gpr) andalso
                            (not maps:is_key(Off_1, BadM))) of
                            true -> xa_be_x64_lv_ls_scan(R1, GcLo, SafeMin, maps:remove(Off_1, DefdM), al_put(ReadM, Off_1, true), BadM);
                            false ->
                                xa_be_x64_lv_ls_scan(
                                    R1,
                                    GcLo,
                                    SafeMin,
                                    maps:remove(Off_1, DefdM),
                                    ReadM,
                                    xa_be_x64_lv_mark_bad_span(Off_1, 8, BadM)
                                )
                        end;
                        false -> case ((Op =:= 96) andalso (al_nth(1, Ins) =:= 5)) of
                            true -> Off_2 = al_nth(2, Ins),
                            case ((Off_2 =< -1) andalso (Off_2 >= -15)) of
                                true -> nil;
                                false -> case ((Off_2 < GcLo) andalso
                                    (Off_2 >= SafeMin) andalso
                                    ((Off_2 band 7) =:= 0) andalso
                                    (not maps:is_key(Off_2, BadM))) of
                                    true -> xa_be_x64_lv_ls_scan(R1, GcLo, SafeMin, al_put(DefdM, Off_2, xmm), ReadM, BadM);
                                    false -> xa_be_x64_lv_ls_scan(R1, GcLo, SafeMin, DefdM, ReadM, xa_be_x64_lv_mark_bad_span(Off_2, 8, BadM))
                                end
                            end;
                            false -> case ((Op =:= 95) andalso (al_nth(2, Ins) =:= 5)) of
                                true -> Off_3 = al_nth(3, Ins),
                                case ((Off_3 < GcLo) andalso
                                    (Off_3 >= SafeMin) andalso
                                    ((Off_3 band 7) =:= 0) andalso
                                    (maps:get(Off_3, DefdM, nil) =:= xmm) andalso
                                    (not maps:is_key(Off_3, BadM))) of
                                    true -> xa_be_x64_lv_ls_scan(R1, GcLo, SafeMin, maps:remove(Off_3, DefdM), ReadM, BadM);
                                    false ->
                                        xa_be_x64_lv_ls_scan(
                                            R1,
                                            GcLo,
                                            SafeMin,
                                            maps:remove(Off_3, DefdM),
                                            ReadM,
                                            xa_be_x64_lv_mark_bad_span(Off_3, 8, BadM)
                                        )
                                end;
                                false -> case ((Op =:= 14) andalso (al_nth(2, Ins) =:= 5)) of
                                    true -> Off_4 = al_nth(3, Ins),
                                    case ((Off_4 >= GcLo) orelse (Off_4 < SafeMin)) of
                                        true -> xa_be_x64_lv_ls_scan(R1, GcLo, SafeMin, DefdM, ReadM, BadM);
                                        false -> nil
                                    end;
                                    false -> case ((Op =:= 148) andalso ((al_nth(2, Ins) =:= 5) orelse (al_nth(3, Ins) =:= 5))) of
                                        true -> nil;
                                        false -> case ((Ins =:= [18, 5]) orelse
                                            (Ins =:= [19, 5]) orelse
                                            (Ins =:= [1, 5, 4]) orelse
                                            (Ins =:= [1, 4, 5])) of
                                            true -> xa_be_x64_lv_ls_scan(R1, GcLo, SafeMin, DefdM, ReadM, BadM);
                                            false -> case (((Op =:= 38) orelse (Op =:= 135) orelse (Op =:= 143) orelse (Op =:= 245) orelse (Op =:= 261)) andalso
                                                (al_nth(2, Ins) =:= 5)) of
                                                true -> xa_be_x64_lv_ls_scan(
                                                    R1,
                                                    GcLo,
                                                    SafeMin,
                                                    DefdM,
                                                    ReadM,
                                                    xa_be_x64_lv_mark_bad_span(al_nth(3, Ins), 8, BadM)
                                                );
                                                false -> case (((Op =:= 39) orelse (Op =:= 136) orelse (Op =:= 142) orelse (Op =:= 144)) andalso
                                                    (al_nth(1, Ins) =:= 5)) of
                                                    true -> Off_5 = al_nth(2, Ins),
                                                    case ((Off_5 =< -1) andalso (Off_5 >= -15)) of
                                                        true -> nil;
                                                        false -> xa_be_x64_lv_ls_scan(R1, GcLo, SafeMin, DefdM, ReadM, xa_be_x64_lv_mark_bad_span(Off_5, 8, BadM))
                                                    end;
                                                    false -> case (((Op =:= 81) orelse
                                                            (Op =:= 97) orelse
                                                            (Op =:= 106) orelse
                                                            (Op =:= 111) orelse
                                                            (Op =:= 114) orelse
                                                            (Op =:= 121) orelse
                                                            (Op =:= 126) orelse
                                                            (Op =:= 127) orelse
                                                            (Op =:= 134) orelse
                                                            (Op =:= 171)) andalso
                                                        (al_nth(2, Ins) =:= 5)) of
                                                        true -> xa_be_x64_lv_ls_scan(
                                                            R1,
                                                            GcLo,
                                                            SafeMin,
                                                            DefdM,
                                                            ReadM,
                                                            xa_be_x64_lv_mark_bad_span(al_nth(3, Ins), 32, BadM)
                                                        );
                                                        false -> case (((Op =:= 98) orelse
                                                                (Op =:= 107) orelse
                                                                (Op =:= 115) orelse
                                                                (Op =:= 122) orelse
                                                                (Op =:= 128) orelse
                                                                (Op =:= 151)) andalso
                                                            (al_nth(1, Ins) =:= 5)) of
                                                            true -> Off_6 = al_nth(2, Ins),
                                                            case ((Off_6 =< -1) andalso (Off_6 >= -39)) of
                                                                true -> nil;
                                                                false -> xa_be_x64_lv_ls_scan(R1, GcLo, SafeMin, DefdM, ReadM, xa_be_x64_lv_mark_bad_span(Off_6, 32, BadM))
                                                            end;
                                                            false -> case (((Op =:= 40) orelse
                                                                    (Op =:= 42) orelse
                                                                    (Op =:= 44) orelse
                                                                    (Op =:= 120) orelse
                                                                    (Op =:= 187) orelse
                                                                    (Op =:= 246) orelse
                                                                    (Op =:= 247) orelse
                                                                    (Op =:= 196) orelse
                                                                    (Op =:= 197) orelse
                                                                    (Op =:= 210)) andalso
                                                                ((al_nth(2, Ins) =:= 5) orelse (al_nth(3, Ins) =:= 5))) of
                                                                true -> nil;
                                                                false -> case (((Op =:= 41) orelse
                                                                        (Op =:= 43) orelse
                                                                        (Op =:= 45) orelse
                                                                        (Op =:= 188) orelse
                                                                        (Op =:= 190) orelse
                                                                        (Op =:= 211) orelse
                                                                        (Op =:= 248)) andalso
                                                                    ((al_nth(1, Ins) =:= 5) orelse (al_nth(2, Ins) =:= 5))) of
                                                                    true -> nil;
                                                                    false -> case ((not ((xa_be_x64_lv_step(Ins, 0, nil, nil, nil, 0) band 32) =:= 0)) orelse
                                                                        ((xa_be_x64_lv_step(Ins, 131071, nil, nil, nil, 65535) band 32) =:= 0)) of
                                                                        true -> nil;
                                                                        false -> xa_be_x64_lv_ls_scan(R1, GcLo, SafeMin, DefdM, ReadM, BadM)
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
            end
    end.

%% True when block-local raw slot `off` is never read in the remaining block suffix `xs` before overwrite or segment end.
xa_be_x64_lv_local_slot_dead_p(Xs, Off) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false ->
            X = al_car(Xs),
            Op = al_car(X),
            case (((Op =:= 2) orelse (Op =:= 95)) andalso (al_nth(2, X) =:= 5) andalso (al_nth(3, X) =:= Off)) of
                true -> nil;
                false -> case (((Op =:= 3) orelse (Op =:= 96)) andalso (al_nth(1, X) =:= 5) andalso (al_nth(2, X) =:= Off)) of
                    true -> true;
                    false -> case ((Op =:= 0) orelse
                        (Op =:= 5) orelse
                        (Op =:= 6) orelse
                        (Op =:= 7) orelse
                        (Op =:= 8) orelse
                        (Op =:= 9) orelse
                        (Op =:= 21) orelse
                        (Op =:= 59) orelse
                        (Op =:= 60)) of
                        true -> true;
                        false -> xa_be_x64_lv_local_slot_dead_p(al_cdr(Xs), Off)
                    end
                end
            end
    end.

%% Keep only offsets in `ks` absent from `bad-m` (returning nil when none qualify).
% local
xa_be_x64_lv_ls_filter(Ks, BadM, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true ->
            case (al_len(Acc) =:= 0) of
                true -> nil;
                false -> Acc
            end;
        false ->
            xa_be_x64_lv_ls_filter(
                al_cdr(Ks),
                BadM,
                case maps:is_key(al_car(Ks), BadM) of
                    true -> Acc;
                    false -> al_put(Acc, al_car(Ks), true)
                end
            )
    end.

%% Compute the map of strictly block-local 1-to-1 raw scratch slots for `ir-list`, or nil when none exist.
xa_be_x64_lv_local_slots(IrList, SafeSlotMin) ->
    case ((SafeSlotMin =:= nil orelse SafeSlotMin =:= []) orelse
        (SafeSlotMin >= 0) orelse
        (IrList =:= nil orelse IrList =:= [])) of
        true -> nil;
        false ->
            Pro = xa_be_x64_lv_pro_gc_lo(IrList, 16),
            case ((Pro =:= nil orelse Pro =:= []) orelse (al_car(Pro) >= 0)) of
                true -> nil;
                false -> xa_be_x64_lv_ls_scan(IrList, al_car(Pro), SafeSlotMin, #{}, #{}, al_cdr(Pro))
            end
    end.

%% True when `r` is one of the 8 SysV caller-saved scratch GPRs (`rax, rcx, rdx, rsi, rdi, r8, r9, r10`).
xa_be_x64_lv_caller_gpr_p(R) ->
    ((R =:= 0) orelse
        (R =:= 1) orelse
        (R =:= 2) orelse
        (R =:= 6) orelse
        (R =:= 7) orelse
        (R =:= 8) orelse
        (R =:= 9) orelse
        (R =:= 10)).

%% True when `ins` unconditionally overwrites `r` without reading `r`'s prior value.
% local
xa_be_x64_lv_ovw_no_read_p(Ins, R) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 4; AlCase_1 =:= 16 -> (al_nth(1, Ins) =:= R);
        AlCase_2 when AlCase_2 =:= 1; AlCase_2 =:= 2; AlCase_2 =:= 14; AlCase_2 =:= 38; AlCase_2 =:= 56; AlCase_2 =:= 135; AlCase_2 =:= 143; AlCase_2 =:= 189; AlCase_2 =:= 245; AlCase_2 =:= 261 -> ((al_nth(1, Ins) =:= R) andalso (not (al_nth(2, Ins) =:= R)));
        AlCase_3 when AlCase_3 =:= 40; AlCase_3 =:= 42; AlCase_3 =:= 44; AlCase_3 =:= 120; AlCase_3 =:= 148; AlCase_3 =:= 187; AlCase_3 =:= 246; AlCase_3 =:= 247 -> ((al_nth(1, Ins) =:= R) andalso
            (not (al_nth(2, Ins) =:= R)) andalso
            (not (al_nth(3, Ins) =:= R)));
        77 -> ((al_nth(1, Ins) =:= R) andalso (not (al_nth(2, Ins) =:= R)));
        145 -> ((al_nth(2, Ins) =:= R) andalso (not (al_nth(3, Ins) =:= R)));
        163 -> ((al_nth(1, Ins) =:= R) andalso (al_nth(2, Ins) =:= R));
        _ -> nil
    end.

%% Return the GPR read/write bitmask of an explicit-operand instruction safe for emergency-scratch register renaming
%% away from `[rbp+off]`, or -1 if disallowed. Excludes `op 15` (`lea rip`) to preserve MIR label-escape invariants.
% local
xa_be_x64_lv_emg_rw_mask(Ins, Off) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 1; AlCase_1 =:= 22; AlCase_1 =:= 23; AlCase_1 =:= 24; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 28; AlCase_1 =:= 263; AlCase_1 =:= 37; AlCase_1 =:= 56; AlCase_1 =:= 77; AlCase_1 =:= 163; AlCase_1 =:= 189 -> (al_wrap((1 bsl (al_nth(1, Ins) band 63))) bor al_wrap((1 bsl (al_nth(2, Ins) band 63))));
        AlCase_2 when AlCase_2 =:= 4; AlCase_2 =:= 10; AlCase_2 =:= 11; AlCase_2 =:= 12; AlCase_2 =:= 16; AlCase_2 =:= 31; AlCase_2 =:= 32; AlCase_2 =:= 33; AlCase_2 =:= 34; AlCase_2 =:= 35; AlCase_2 =:= 36; AlCase_2 =:= 61; AlCase_2 =:= 62; AlCase_2 =:= 141 -> al_wrap((1 bsl (al_nth(1, Ins) band 63)));
        140 -> al_wrap((1 bsl (al_nth(2, Ins) band 63)));
        145 -> (al_wrap((1 bsl (al_nth(2, Ins) band 63))) bor al_wrap((1 bsl (al_nth(3, Ins) band 63))));
        AlCase_3 when AlCase_3 =:= 2; AlCase_3 =:= 38; AlCase_3 =:= 135; AlCase_3 =:= 143; AlCase_3 =:= 245; AlCase_3 =:= 261 -> case ((al_nth(2, Ins) =:= 5) andalso
            (al_nth(3, Ins) =< al_wrap((Off + 7))) andalso
            (al_nth(3, Ins) >= al_wrap((Off - 7)))) of
            true -> -1;
            false -> (al_wrap((1 bsl (al_nth(1, Ins) band 63))) bor al_wrap((1 bsl (al_nth(2, Ins) band 63))))
        end;
        14 -> case (al_nth(2, Ins) =:= 5) of
            true -> -1;
            false -> (al_wrap((1 bsl (al_nth(1, Ins) band 63))) bor al_wrap((1 bsl (al_nth(2, Ins) band 63))))
        end;
        AlCase_4 when AlCase_4 =:= 3; AlCase_4 =:= 39; AlCase_4 =:= 136; AlCase_4 =:= 144 -> case ((al_nth(1, Ins) =:= 5) andalso
            (al_nth(2, Ins) =< al_wrap((Off + 7))) andalso
            (al_nth(2, Ins) >= al_wrap((Off - 7)))) of
            true -> -1;
            false -> (al_wrap((1 bsl (al_nth(1, Ins) band 63))) bor al_wrap((1 bsl (al_nth(3, Ins) band 63))))
        end;
        142 -> case ((al_nth(1, Ins) =:= 5) andalso
            (al_nth(2, Ins) =< al_wrap((Off + 7))) andalso
            (al_nth(2, Ins) >= al_wrap((Off - 7)))) of
            true -> -1;
            false -> al_wrap((1 bsl (al_nth(1, Ins) band 63)))
        end;
        AlCase_5 when AlCase_5 =:= 40; AlCase_5 =:= 42; AlCase_5 =:= 44; AlCase_5 =:= 120; AlCase_5 =:= 148; AlCase_5 =:= 187; AlCase_5 =:= 246; AlCase_5 =:= 247 -> case ((al_nth(2, Ins) =:= 5) orelse (al_nth(3, Ins) =:= 5)) of
            true -> -1;
            false -> (al_wrap((1 bsl (al_nth(1, Ins) band 63))) bor (al_wrap((1 bsl (al_nth(2, Ins) band 63))) bor al_wrap((1 bsl (al_nth(3, Ins) band 63)))))
        end;
        AlCase_6 when AlCase_6 =:= 41; AlCase_6 =:= 43; AlCase_6 =:= 45; AlCase_6 =:= 188; AlCase_6 =:= 248 -> case ((al_nth(1, Ins) =:= 5) orelse (al_nth(2, Ins) =:= 5)) of
            true -> -1;
            false -> (al_wrap((1 bsl (al_nth(1, Ins) band 63))) bor (al_wrap((1 bsl (al_nth(2, Ins) band 63))) bor al_wrap((1 bsl (al_nth(3, Ins) band 63)))))
        end;
        _ -> -1
    end.

%% Substitute GPR `r` with caller-saved GPR `f` in an instruction approved by `xa-be-x64-lv-emg-rw-mask`.
% local
xa_be_x64_lv_emg_sub_ins(Ins, R, F) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 4; AlCase_1 =:= 10; AlCase_1 =:= 11; AlCase_1 =:= 12; AlCase_1 =:= 15; AlCase_1 =:= 16; AlCase_1 =:= 31; AlCase_1 =:= 32; AlCase_1 =:= 33; AlCase_1 =:= 34; AlCase_1 =:= 35; AlCase_1 =:= 36; AlCase_1 =:= 61; AlCase_1 =:= 62; AlCase_1 =:= 141 -> case (al_nth(1, Ins) =:= R) of
            true -> [Op | al_cons(F, al_cdr(al_cdr(Ins)))];
            false -> Ins
        end;
        140 -> case (al_nth(2, Ins) =:= R) of
            true -> [140, al_nth(1, Ins), F];
            false -> Ins
        end;
        AlCase_2 when AlCase_2 =:= 1; AlCase_2 =:= 22; AlCase_2 =:= 23; AlCase_2 =:= 24; AlCase_2 =:= 25; AlCase_2 =:= 26; AlCase_2 =:= 27; AlCase_2 =:= 28; AlCase_2 =:= 263; AlCase_2 =:= 37; AlCase_2 =:= 56; AlCase_2 =:= 163; AlCase_2 =:= 189 -> A = al_nth(1, Ins),
        B = al_nth(2, Ins),
        case ((A =:= R) orelse (B =:= R)) of
            true ->
                [
                    Op,
                    case (A =:= R) of
                        true -> F;
                        false -> A
                    end,
                    case (B =:= R) of
                        true -> F;
                        false -> B
                    end
                ];
            false -> Ins
        end;
        AlCase_3 when AlCase_3 =:= 2; AlCase_3 =:= 14; AlCase_3 =:= 38; AlCase_3 =:= 77; AlCase_3 =:= 135; AlCase_3 =:= 143; AlCase_3 =:= 245; AlCase_3 =:= 261 -> A_1 = al_nth(1, Ins),
        B_1 = al_nth(2, Ins),
        case ((A_1 =:= R) orelse (B_1 =:= R)) of
            true ->
                [
                    Op,
                    case (A_1 =:= R) of
                        true -> F;
                        false -> A_1
                    end,
                    case (B_1 =:= R) of
                        true -> F;
                        false -> B_1
                    end,
                    al_nth(3, Ins)
                ];
            false -> Ins
        end;
        AlCase_4 when AlCase_4 =:= 3; AlCase_4 =:= 39; AlCase_4 =:= 136; AlCase_4 =:= 144 -> A_2 = al_nth(1, Ins),
        C = al_nth(3, Ins),
        case ((A_2 =:= R) orelse (C =:= R)) of
            true ->
                [
                    Op,
                    case (A_2 =:= R) of
                        true -> F;
                        false -> A_2
                    end,
                    al_nth(2, Ins),
                    case (C =:= R) of
                        true -> F;
                        false -> C
                    end
                ];
            false -> Ins
        end;
        142 -> case (al_nth(1, Ins) =:= R) of
            true -> [142, F, al_nth(2, Ins), al_nth(3, Ins)];
            false -> Ins
        end;
        145 -> A_3 = al_nth(2, Ins),
        B_2 = al_nth(3, Ins),
        case ((A_3 =:= R) orelse (B_2 =:= R)) of
            true ->
                [
                    145,
                    al_nth(1, Ins),
                    case (A_3 =:= R) of
                        true -> F;
                        false -> A_3
                    end,
                    case (B_2 =:= R) of
                        true -> F;
                        false -> B_2
                    end
                ];
            false -> Ins
        end;
        AlCase_5 when AlCase_5 =:= 40; AlCase_5 =:= 41; AlCase_5 =:= 42; AlCase_5 =:= 43; AlCase_5 =:= 44; AlCase_5 =:= 45; AlCase_5 =:= 120; AlCase_5 =:= 187; AlCase_5 =:= 188; AlCase_5 =:= 246; AlCase_5 =:= 247; AlCase_5 =:= 248 -> A_4 = al_nth(1, Ins),
        B_3 = al_nth(2, Ins),
        C_1 = al_nth(3, Ins),
        case ((A_4 =:= R) orelse (B_3 =:= R) orelse (C_1 =:= R)) of
            true ->
                Na = case (A_4 =:= R) of
                    true -> F;
                    false -> A_4
                end,
                Nb = case (B_3 =:= R) of
                    true -> F;
                    false -> B_3
                end,
                Nc = case (C_1 =:= R) of
                    true -> F;
                    false -> C_1
                end,
                T4 = al_cdr(al_cdr(al_cdr(al_cdr(Ins)))),
                case (is_list(T4) andalso T4 =/= []) of
                    true -> [Op, Na, Nb, Nc, al_car(T4)];
                    false -> [Op, Na, Nb, Nc]
                end;
            false -> Ins
        end;
        148 -> A_5 = al_nth(1, Ins),
        B_4 = al_nth(2, Ins),
        C_2 = al_nth(3, Ins),
        case ((A_5 =:= R) orelse (B_4 =:= R) orelse (C_2 =:= R)) of
            true ->
                [
                    148,
                    case (A_5 =:= R) of
                        true -> F;
                        false -> A_5
                    end,
                    case (B_4 =:= R) of
                        true -> F;
                        false -> B_4
                    end,
                    case (C_2 =:= R) of
                        true -> F;
                        false -> C_2
                    end,
                    al_nth(4, Ins),
                    al_nth(5, Ins)
                ];
            false -> Ins
        end;
        _ -> Ins
    end.

%% Map `xa-be-x64-lv-emg-sub-ins` across forward list `xs`, building reversed `acc`.
% local
xa_be_x64_lv_emg_sub_list(Xs, R, F, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            xa_be_x64_lv_emg_sub_list(
                al_cdr(Xs),
                R,
                F,
                al_cons(xa_be_x64_lv_emg_sub_ins(al_car(Xs), R, F), Acc)
            )
    end.

%% Union of `xa-be-x64-lv-emg-rw-mask` over `xs`.
% local
xa_be_x64_lv_emg_rw_all(Xs, Off, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_be_x64_lv_emg_rw_all(al_cdr(Xs), Off, (Acc bor xa_be_x64_lv_emg_rw_mask(al_car(Xs), Off)))
    end.

%% Scan up to `steps` straight-line instructions after `(3 5 off r)` for its matching reload `(2 r 5 off)`.
%% Returns `(list mid-fwd l-reload tail-o tail-l rw-all)` or nil.
% local
xa_be_x64_lv_emg_find(Xs, Ls, Off, R, Steps, RwAcc, MidRev) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Steps =< 0)) of
        true -> nil;
        false ->
            X = al_car(Xs),
            Lx = al_car(Ls),
            case ((al_car(X) =:= 2) andalso
                (al_nth(1, X) =:= R) andalso
                (al_nth(2, X) =:= 5) andalso
                (al_nth(3, X) =:= Off)) of
                true ->
                    case (MidRev =:= nil orelse MidRev =:= []) of
                        true -> nil;
                        false -> [lists:reverse(MidRev), Lx, al_cdr(Xs), al_cdr(Ls), RwAcc]
                    end;
                false ->
                    Rw = xa_be_x64_lv_emg_rw_mask(X, Off),
                    case (Rw < 0) of
                        true -> nil;
                        false ->
                            xa_be_x64_lv_emg_find(
                                al_cdr(Xs),
                                al_cdr(Ls),
                                Off,
                                R,
                                al_wrap((Steps - 1)),
                                (RwAcc bor Rw),
                                al_cons(X, MidRev)
                            )
                    end
            end
    end.

%% Eliminate a block-local emergency scratch save/restore `(3 5 off r) <mid> (2 r 5 off)` using a dead caller-saved GPR.
%% Returns `(list nlive new-out new-lives)` or nil.
xa_be_x64_lv_elim_emg_sc(Ins, Out, OutLives, LocalSlotM, LblToBid, LiveInM, CallArityM, RetMask) ->
    Off = al_nth(2, Ins),
    R = al_nth(3, Ins),
    case ((LocalSlotM =:= nil orelse LocalSlotM =:= []) orelse
        (not (al_nth(1, Ins) =:= 5)) orelse
        (not al_truthy(xa_be_x64_lv_caller_gpr_p(R))) orelse
        (not maps:is_key(Off, LocalSlotM))) of
        true -> nil;
        false ->
            Hit = xa_be_x64_lv_emg_find(Out, OutLives, Off, R, 8, 0, nil),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> nil;
                false ->
                    Mid = al_nth(0, Hit),
                    LRel = al_nth(1, Hit),
                    TailO = al_nth(2, Hit),
                    TailL = al_nth(3, Hit),
                    RwAll = al_nth(4, Hit),
                    M0 = al_car(Mid),
                    MTail = al_cdr(Mid),
                    BusyGen = ((LRel bor RwAll) bor al_wrap((1 bsl (R band 63)))),
                    RewRev = case ((al_car(M0) =:= 1) andalso
                        (al_nth(1, M0) =:= R) andalso
                        (not (al_nth(2, M0) =:= R)) andalso
                        al_truthy(xa_be_x64_lv_caller_gpr_p(al_nth(2, M0))) andalso
                        (((LRel bor xa_be_x64_lv_emg_rw_all(MTail, Off, 0)) band al_wrap((1 bsl (al_nth(2, M0) band 63)))) =:= 0)) of
                        true -> xa_be_x64_lv_emg_sub_list(MTail, R, al_nth(2, M0), nil);
                        false -> case ((al_car(M0) =:= 1) andalso
                            (al_nth(1, M0) =:= R) andalso
                            (al_nth(2, M0) =:= 11) andalso
                            (is_list(MTail) andalso MTail =/= []) andalso
                            al_truthy(begin
                                M1 = al_car(MTail),
                                case al_truthy(case al_car(M1) of
                                    AlCase_1 when AlCase_1 =:= 23; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 37 -> true;
                                    _ -> nil
                                end) of
                                    true ->
                                        case (al_nth(1, M1) =:= R) of
                                            true ->
                                                case (not (al_nth(2, M1) =:= R)) of
                                                    true ->
                                                        case (not (al_nth(2, M1) =:= 11)) of
                                                            true ->
                                                                case al_truthy(xa_be_x64_lv_caller_gpr_p(al_nth(2, M1))) of
                                                                    true ->
                                                                        (((LRel bor xa_be_x64_lv_emg_rw_all(al_cdr(MTail), Off, 0)) band al_wrap((1 bsl (al_nth(2, M1) band 63)))) =:= 0);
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
                            true -> M1_1 = al_car(MTail),
                            S = al_nth(2, M1_1),
                            xa_be_x64_lv_emg_sub_list(al_cdr(MTail), R, S, [[al_car(M1_1), S, 11]]);
                            false -> case al_truthy(xa_be_x64_lv_ovw_no_read_p(M0, R)) of
                                true -> F = xa_be_x64_lv_pick_free_sc(-1, BusyGen, [10, 1, 2, 6, 7, 8, 9, 0]),
                                case (F < 0) of
                                    true -> nil;
                                    false -> xa_be_x64_lv_emg_sub_list(Mid, R, F, nil)
                                end;
                                false -> nil
                            end
                        end
                    end,
                    case (RewRev =:= nil orelse RewRev =:= []) of
                        true -> nil;
                        false -> xa_be_x64_lv_prepend_rewritten(RewRev, LRel, TailO, TailL, LblToBid, LiveInM, CallArityM, RetMask)
                    end
            end
    end.

%% Fold `(4 s imm32)` + `(22/23/24/25/26/27 dst s)` into immediate ALU/cmp, or `(4 s imm32)` + `(3 5 off s)`
%% into `(142 5 off imm32)` (`movq $imm32, off(%rbp)`) when `s` is dead in `l0`.
xa_be_x64_lv_fold_imm_alu(Ins, Rem, O0, L0, Out, OutLives, LblToBid, LiveInM, CallArityM, RetMask) ->
    S = al_nth(1, Ins),
    Imm = al_nth(2, Ins),
    O0Op = al_car(O0),
    Nop = case O0Op of
        22 -> 10;
        23 -> 11;
        24 -> 12;
        25 -> 32;
        26 -> 31;
        27 -> 33;
        _ -> 0
    end,
    case ((Nop > 0) andalso
        is_number(Imm) andalso
        al_truthy(xa_be_x64_i32_fits(Imm)) andalso
        (not (S =:= 4)) andalso
        (not (S =:= 5)) andalso
        (al_nth(2, O0) =:= S) andalso
        (not (al_nth(1, O0) =:= S)) andalso
        (not (al_nth(1, O0) =:= 4)) andalso
        (not (al_nth(1, O0) =:= 5)) andalso
        ((L0 band al_wrap((1 bsl (S band 63)))) =:= 0)) of
        true -> Nins = [Nop, al_nth(1, O0), Imm],
        Nlive = xa_be_x64_lv_step(Nins, L0, LblToBid, LiveInM, CallArityM, RetMask),
        [Rem, Nlive, al_cons(Nins, al_cdr(Out)), al_cons(L0, al_cdr(OutLives))];
        false -> case ((O0Op =:= 3) andalso
            (al_nth(1, O0) =:= 5) andalso
            (al_nth(3, O0) =:= S) andalso
            is_number(Imm) andalso
            al_truthy(xa_be_x64_i32_fits(Imm)) andalso
            (not (S =:= 4)) andalso
            (not (S =:= 5)) andalso
            ((L0 band al_wrap((1 bsl (S band 63)))) =:= 0)) of
            true -> Nins_1 = [142, 5, al_nth(2, O0), Imm],
            Nlive_1 = xa_be_x64_lv_step(Nins_1, L0, LblToBid, LiveInM, CallArityM, RetMask),
            [Rem, Nlive_1, al_cons(Nins_1, al_cdr(Out)), al_cons(L0, al_cdr(OutLives))];
            false -> nil
        end
    end.

%% True when `o0` is a narrow store whose value register is `dst` (not base/idx) and width `<= w`.
% local
xa_be_x64_lv_sext_store_sub(W, Dst, Src, O0) ->
    Xop = al_car(O0),
    case (((Xop =:= 39) orelse ((Xop =:= 144) andalso (W >= 16)) orelse ((Xop =:= 136) andalso (W >= 32))) andalso
        (al_nth(3, O0) =:= Dst) andalso
        (not (al_nth(1, O0) =:= Dst))) of
        true -> [Xop, al_nth(1, O0), al_nth(2, O0), Src];
        false -> case (((Xop =:= 41) orelse (((Xop =:= 43) orelse (Xop =:= 248)) andalso (W >= 32))) andalso
            (al_nth(3, O0) =:= Dst) andalso
            (not (al_nth(1, O0) =:= Dst)) andalso
            (not (al_nth(2, O0) =:= Dst))) of
            true -> T4 = al_cdr(al_cdr(al_cdr(al_cdr(O0)))),
            case (is_list(T4) andalso T4 =/= []) of
                true -> [Xop, al_nth(1, O0), al_nth(2, O0), Src, al_car(T4)];
                false -> [Xop, al_nth(1, O0), al_nth(2, O0), Src]
            end;
            false -> nil
        end
    end.

%% Drop `(145 w dst src)` (`movsx`, including `dst == src`) right before a narrow store consuming `dst` when `dst` dies.
xa_be_x64_lv_fold_sext_store(Ins, Rem, O0, L0, Out, OutLives, LblToBid, LiveInM, CallArityM, RetMask) ->
    W = al_nth(1, Ins),
    Dst = al_nth(2, Ins),
    Src = al_nth(3, Ins),
    case (((W =:= 8) orelse (W =:= 16) orelse (W =:= 32)) andalso
        (not (Dst =:= 4)) andalso
        (not (Dst =:= 5)) andalso
        (not (Src =:= 4)) andalso
        (not (Src =:= 5)) andalso
        ((L0 band al_wrap((1 bsl (Dst band 63)))) =:= 0)) of
        true ->
            Nins = xa_be_x64_lv_sext_store_sub(W, Dst, Src, O0),
            case (Nins =:= nil orelse Nins =:= []) of
                true -> nil;
                false ->
                    Nlive = xa_be_x64_lv_step(Nins, L0, LblToBid, LiveInM, CallArityM, RetMask),
                    [Rem, Nlive, al_cons(Nins, al_cdr(Out)), al_cons(L0, al_cdr(OutLives))]
            end;
        false -> nil
    end.

%% Unscale tagged-shift roundtrips right after a 32-bit or narrower load (`movslq`/`movl`/`movzbl`/`movzwl`):
%% `(shl r 3; add/sub r 8*K; sar r 3)` -> `(add/sub r K)`, `(shl r 3; lea d [r+8*K]; sar d 3)` -> `(lea d [r+K])`,
%% and `(mov s r; shl s 3; lea d [s+8*K]; sar d 3)` -> `(mov s r; shl s 3; lea d [r+K])`.
xa_be_x64_lv_unscale_narrow(Ins, Rem, Out, OutLives, LblToBid, LiveInM, CallArityM, RetMask) ->
    R = al_nth(1, Ins),
    case ((R =:= 4) orelse (R =:= 5) orelse al_null(al_cdr(Out)) orelse al_null(al_cdr(al_cdr(Out)))) of
        true -> nil;
        false ->
            O0 = al_nth(0, Out),
            O1 = al_nth(1, Out),
            O2 = al_nth(2, Out),
            L1 = al_nth(1, OutLives),
            L2 = al_nth(2, OutLives),
            case ((al_car(O0) =:= 34) andalso
                (al_nth(1, O0) =:= R) andalso
                (al_nth(2, O0) =:= 3) andalso
                ((al_car(O1) =:= 11) orelse (al_car(O1) =:= 12)) andalso
                (al_nth(1, O1) =:= R) andalso
                is_number(al_nth(2, O1)) andalso
                ((al_nth(2, O1) band 7) =:= 0) andalso
                (al_car(O2) =:= 36) andalso
                (al_nth(1, O2) =:= R) andalso
                (al_nth(2, O2) =:= 3) andalso
                ((L2 band 65536) =:= 0)) of
                true -> K = (al_nth(2, O1) bsr 3),
                Rev = case (K =:= 0) of
                    true -> [Ins];
                    false -> [[al_car(O1), R, K], Ins]
                end,
                Res = xa_be_x64_lv_prepend_rewritten(
                    Rev,
                    L2,
                    al_cdr(al_cdr(al_cdr(Out))),
                    al_cdr(al_cdr(al_cdr(OutLives))),
                    LblToBid,
                    LiveInM,
                    CallArityM,
                    RetMask
                ),
                [Rem, al_nth(0, Res), al_nth(1, Res), al_nth(2, Res)];
                false -> case ((al_car(O0) =:= 34) andalso
                    (al_nth(1, O0) =:= R) andalso
                    (al_nth(2, O0) =:= 3) andalso
                    (al_car(O1) =:= 14) andalso
                    (al_nth(2, O1) =:= R) andalso
                    (not (al_nth(1, O1) =:= 4)) andalso
                    (not (al_nth(1, O1) =:= 5)) andalso
                    is_number(al_nth(3, O1)) andalso
                    ((al_nth(3, O1) band 7) =:= 0) andalso
                    ((al_nth(1, O1) =:= R) orelse ((L1 band al_wrap((1 bsl (R band 63)))) =:= 0)) andalso
                    (al_car(O2) =:= 36) andalso
                    (al_nth(1, O2) =:= al_nth(1, O1)) andalso
                    (al_nth(2, O2) =:= 3) andalso
                    ((L2 band 65536) =:= 0)) of
                    true -> D = al_nth(1, O1),
                    K_1 = (al_nth(3, O1) bsr 3),
                    Nlea = case (K_1 =:= 0) of
                        true ->
                            case (D =:= R) of
                                true -> nil;
                                false -> [1, D, R]
                            end;
                        false -> [14, D, R, K_1]
                    end,
                    Rev_1 = case (Nlea =:= nil orelse Nlea =:= []) of
                        true -> [Ins];
                        false -> [Nlea, Ins]
                    end,
                    Res_1 = xa_be_x64_lv_prepend_rewritten(
                        Rev_1,
                        L2,
                        al_cdr(al_cdr(al_cdr(Out))),
                        al_cdr(al_cdr(al_cdr(OutLives))),
                        LblToBid,
                        LiveInM,
                        CallArityM,
                        RetMask
                    ),
                    [Rem, al_nth(0, Res_1), al_nth(1, Res_1), al_nth(2, Res_1)];
                    false -> case (al_pairp(al_cdr(al_cdr(al_cdr(Out)))) andalso
                        (al_car(O0) =:= 1) andalso
                        (al_nth(2, O0) =:= R) andalso
                        (not (al_nth(1, O0) =:= R)) andalso
                        al_truthy(begin
                            S = al_nth(1, O0),
                            O3 = al_nth(3, Out),
                            L3 = al_nth(3, OutLives),
                            ((al_car(O1) =:= 34) andalso
                                (al_nth(1, O1) =:= S) andalso
                                (al_nth(2, O1) =:= 3) andalso
                                (al_car(O2) =:= 14) andalso
                                (al_nth(2, O2) =:= S) andalso
                                (not (al_nth(1, O2) =:= S)) andalso
                                (not (al_nth(1, O2) =:= R)) andalso
                                (not (al_nth(1, O2) =:= 4)) andalso
                                (not (al_nth(1, O2) =:= 5)) andalso
                                is_number(al_nth(3, O2)) andalso
                                ((al_nth(3, O2) band 7) =:= 0) andalso
                                (al_car(O3) =:= 36) andalso
                                (al_nth(1, O3) =:= al_nth(1, O2)) andalso
                                (al_nth(2, O3) =:= 3) andalso
                                ((L3 band 65536) =:= 0))
                        end)) of
                        true -> D_1 = al_nth(1, O2),
                        K_2 = (al_nth(3, O2) bsr 3),
                        L3_1 = al_nth(3, OutLives),
                        Nlea_1 = case (K_2 =:= 0) of
                            true -> [1, D_1, R];
                            false -> [14, D_1, R, K_2]
                        end,
                        Rev_2 = [Nlea_1, O1, O0, Ins],
                        Res_2 = xa_be_x64_lv_prepend_rewritten(
                            Rev_2,
                            L3_1,
                            al_cdr(al_cdr(al_cdr(al_cdr(Out)))),
                            al_cdr(al_cdr(al_cdr(al_cdr(OutLives)))),
                            LblToBid,
                            LiveInM,
                            CallArityM,
                            RetMask
                        ),
                        [Rem, al_nth(0, Res_2), al_nth(1, Res_2), al_nth(2, Res_2)];
                        false -> nil
                    end
                end
            end
    end.

%% True when straight-line op `x` reads no hardware flags and touches no register in `r1-bit` (safe between `shl` pair).
% local
xa_be_x64_lv_shl_mid_ok_p(X, R1Bit) ->
    Op = al_car(X),
    case al_truthy(case Op of
        AlCase_1 when AlCase_1 =:= 1; AlCase_1 =:= 2; AlCase_1 =:= 4; AlCase_1 =:= 11; AlCase_1 =:= 12; AlCase_1 =:= 14; AlCase_1 =:= 15; AlCase_1 =:= 16; AlCase_1 =:= 23; AlCase_1 =:= 24; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 31; AlCase_1 =:= 32; AlCase_1 =:= 33; AlCase_1 =:= 34; AlCase_1 =:= 35; AlCase_1 =:= 36; AlCase_1 =:= 37; AlCase_1 =:= 38; AlCase_1 =:= 40; AlCase_1 =:= 42; AlCase_1 =:= 44; AlCase_1 =:= 56; AlCase_1 =:= 120; AlCase_1 =:= 135; AlCase_1 =:= 143; AlCase_1 =:= 145; AlCase_1 =:= 148; AlCase_1 =:= 163; AlCase_1 =:= 187; AlCase_1 =:= 189; AlCase_1 =:= 245; AlCase_1 =:= 246; AlCase_1 =:= 247; AlCase_1 =:= 261 -> true;
        _ -> nil
    end) of
        true ->
            begin
                Rw = xa_be_x64_lv_emg_rw_mask(X, 1),
                ((Rw >= 0) andalso ((Rw band R1Bit) =:= 0))
            end;
        false -> nil
    end.

%% Scan up to `steps` non-flag-reading ops past `(34 r1 k)` for `(34 r2 k); (25/26/27 d s)` combining `r1` and `r2`.
% local
xa_be_x64_lv_shl_dist_scan(R1, K, R1Bit, Xs, Ls, Steps, MidRev) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> nil;
        false ->
            X = al_car(Xs),
            X1 = al_car(al_cdr(Xs)),
            L1 = al_car(al_cdr(Ls)),
            case ((al_car(X) =:= 34) andalso
                (al_nth(2, X) =:= K) andalso
                (not (al_nth(1, X) =:= R1)) andalso
                (not (al_nth(1, X) =:= 4)) andalso
                (not (al_nth(1, X) =:= 5)) andalso
                al_truthy(case al_car(X1) of
                    AlCase_1 when AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27 -> true;
                    _ -> nil
                end) andalso
                al_truthy(begin
                    R2 = al_nth(1, X),
                    D = al_nth(1, X1),
                    S = al_nth(2, X1),
                    ((((D =:= R1) andalso (S =:= R2)) orelse ((D =:= R2) andalso (S =:= R1))) andalso
                        ((L1 band 65536) =:= 0) andalso
                        ((L1 band al_wrap((1 bsl (S band 63)))) =:= 0))
                end)) of
                true -> [[[34, al_nth(1, X1), K] | al_cons(X1, MidRev)], L1, al_cdr(al_cdr(Xs)), al_cdr(al_cdr(Ls))];
                false -> case (Steps =< 0) of
                    true -> nil;
                    false -> case al_truthy(xa_be_x64_lv_shl_mid_ok_p(X, R1Bit)) of
                        true -> xa_be_x64_lv_shl_dist_scan(
                            R1,
                            K,
                            R1Bit,
                            al_cdr(Xs),
                            al_cdr(Ls),
                            al_wrap((Steps - 1)),
                            al_cons(X, MidRev)
                        );
                        false -> nil
                    end
                end
            end
    end.

%% Distribute `(shl r1 k) ... (shl r2 k); (or/and/xor d s)` into `... (or/and/xor d s); (shl d k)` when `s` and flags die,
%% cascading once on the newly produced `(shl d k)` so 4-way bit-packed trees collapse to a single trailing shift.
xa_be_x64_lv_fold_shl_dist(Ins, Rem, Out, OutLives, LblToBid, LiveInM, CallArityM, RetMask) ->
    R1 = al_nth(1, Ins),
    K = al_nth(2, Ins),
    case ((not is_number(K)) orelse (K < 1) orelse (K > 63) orelse (R1 =:= 4) orelse (R1 =:= 5)) of
        true -> nil;
        false ->
            Hit = xa_be_x64_lv_shl_dist_scan(R1, K, al_wrap((1 bsl (R1 band 63))), Out, OutLives, 12, nil),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> nil;
                false ->
                    Rev0 = al_nth(0, Hit),
                    D1 = al_nth(1, al_car(Rev0)),
                    Hit2 = xa_be_x64_lv_shl_dist_scan(
                        D1,
                        K,
                        al_wrap((1 bsl (D1 band 63))),
                        al_nth(2, Hit),
                        al_nth(3, Hit),
                        12,
                        nil
                    ),
                    Res = case (Hit2 =:= nil orelse Hit2 =:= []) of
                        true ->
                            xa_be_x64_lv_prepend_rewritten(
                                Rev0,
                                al_nth(1, Hit),
                                al_nth(2, Hit),
                                al_nth(3, Hit),
                                LblToBid,
                                LiveInM,
                                CallArityM,
                                RetMask
                            );
                        false ->
                            xa_be_x64_lv_prepend_rewritten(
                                xa_append_fast(al_nth(0, Hit2), al_cdr(Rev0)),
                                al_nth(1, Hit2),
                                al_nth(2, Hit2),
                                al_nth(3, Hit2),
                                LblToBid,
                                LiveInM,
                                CallArityM,
                                RetMask
                            )
                    end,
                    [Rem, al_nth(0, Res), al_nth(1, Res), al_nth(2, Res)]
            end
    end.

%% Rewrite `mov r, s; <rmw r, ...>; <store(r)>` to operate in-place on dead `s`, eliminating the scratch copy.
xa_be_x64_lv_fold_mov_rmw_st(R, S, Rem, O0, Out, OutLives, LblToBid, LiveInM, CallArityM, RetMask) ->
    case (al_null(al_cdr(Out)) orelse
        (R =:= S) orelse
        (R =:= 4) orelse
        (R =:= 5) orelse
        (S =:= 4) orelse
        (S =:= 5)) of
        true -> nil;
        false ->
            O0Op = al_car(O0),
            O1 = al_nth(1, Out),
            L1 = al_nth(1, OutLives),
            RmwOk = case al_truthy(case O0Op of
                AlCase_1 when AlCase_1 =:= 11; AlCase_1 =:= 12; AlCase_1 =:= 23; AlCase_1 =:= 24; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 31; AlCase_1 =:= 32; AlCase_1 =:= 33; AlCase_1 =:= 34; AlCase_1 =:= 35; AlCase_1 =:= 36; AlCase_1 =:= 37 -> true;
                _ -> nil
            end) of
                true ->
                    ((al_nth(1, O0) =:= R) andalso
                        ((not al_truthy(case O0Op of
                                AlCase_2 when AlCase_2 =:= 23; AlCase_2 =:= 24; AlCase_2 =:= 25; AlCase_2 =:= 26; AlCase_2 =:= 27; AlCase_2 =:= 37 -> true;
                                _ -> nil
                            end)) orelse
                            ((not (al_nth(2, O0) =:= S)) andalso (not (al_nth(2, O0) =:= R)))));
                false -> nil
            end,
            StRw = case al_truthy(RmwOk) of
                true ->
                    Op1 = al_car(O1),
                    case (al_truthy(case Op1 of
                            AlCase_3 when AlCase_3 =:= 3; AlCase_3 =:= 39; AlCase_3 =:= 136; AlCase_3 =:= 144 -> true;
                            _ -> nil
                        end) andalso
                        (al_nth(3, O1) =:= R) andalso
                        (not (al_nth(1, O1) =:= R)) andalso
                        (not (al_nth(1, O1) =:= S))) of
                        true -> [Op1, al_nth(1, O1), al_nth(2, O1), S];
                        false -> case (al_truthy(case Op1 of
                                AlCase_4 when AlCase_4 =:= 41; AlCase_4 =:= 43; AlCase_4 =:= 45; AlCase_4 =:= 188; AlCase_4 =:= 248 -> true;
                                _ -> nil
                            end) andalso
                            (al_nth(3, O1) =:= R) andalso
                            (not (al_nth(1, O1) =:= R)) andalso
                            (not (al_nth(2, O1) =:= R)) andalso
                            (not (al_nth(1, O1) =:= S)) andalso
                            (not (al_nth(2, O1) =:= S))) of
                            true -> T4 = al_cdr(al_cdr(al_cdr(al_cdr(O1)))),
                            case (is_list(T4) andalso T4 =/= []) of
                                true -> [Op1, al_nth(1, O1), al_nth(2, O1), S, al_car(T4)];
                                false -> [Op1, al_nth(1, O1), al_nth(2, O1), S]
                            end;
                            false -> nil
                        end
                    end;
                false -> nil
            end,
            case ((not (StRw =:= nil orelse StRw =:= [])) andalso
                ((L1 band al_wrap((1 bsl (R band 63)))) =:= 0) andalso
                ((L1 band al_wrap((1 bsl (S band 63)))) =:= 0)) of
                true ->
                    No0 = [O0Op | al_cons(S, al_cdr(al_cdr(O0)))],
                    Res = xa_be_x64_lv_prepend_rewritten(
                        [StRw, No0],
                        L1,
                        al_cdr(al_cdr(Out)),
                        al_cdr(al_cdr(OutLives)),
                        LblToBid,
                        LiveInM,
                        CallArityM,
                        RetMask
                    ),
                    [Rem, al_nth(0, Res), al_nth(1, Res), al_nth(2, Res)];
                false -> nil
            end
    end.

%% Extra `setcc; movzx` folds: drop redundant `and r, 1` / `mov d, r; and d, 1`, and fuse spilled `mov [rbp+off], r; test r, r; jcc`.
xa_be_x64_lv_rw_setcc_extra(Ins, Rem, O0, Out, OutLives, LblToBid, LiveInM, CallArityM, RetMask) ->
    R = al_nth(2, Ins),
    case (al_pairp(al_cdr(Out)) andalso
        al_truthy(begin
            O1 = al_nth(1, Out),
            L1 = al_nth(1, OutLives),
            ((al_car(O1) =:= 31) andalso
                (al_nth(1, O1) =:= R) andalso
                (al_nth(2, O1) =:= 1) andalso
                ((L1 band 65536) =:= 0))
        end)) of
        true -> L1_1 = al_nth(1, OutLives),
        Lzx = xa_be_x64_lv_step(O0, L1_1, LblToBid, LiveInM, CallArityM, RetMask),
        Nlive = ((L1_1 band (131071 bxor al_wrap((1 bsl (R band 63))))) bor 65536),
        [
            Rem,
            Nlive,
            [Ins | al_cons(O0, al_cdr(al_cdr(Out)))],
            [Lzx | al_cons(L1_1, al_cdr(al_cdr(OutLives)))]
        ];
        false -> case (al_pairp(al_cdr(Out)) andalso
            al_pairp(al_cdr(al_cdr(Out))) andalso
            al_truthy(begin
                O1_1 = al_nth(1, Out),
                O2 = al_nth(2, Out),
                L2 = al_nth(2, OutLives),
                ((al_car(O1_1) =:= 1) andalso
                    (al_nth(2, O1_1) =:= R) andalso
                    (al_car(O2) =:= 31) andalso
                    (al_nth(1, O2) =:= al_nth(1, O1_1)) andalso
                    (al_nth(2, O2) =:= 1) andalso
                    ((L2 band 65536) =:= 0))
            end)) of
            true -> O1_2 = al_nth(1, Out),
            L2_1 = al_nth(2, OutLives),
            Lmv = xa_be_x64_lv_step(O1_2, L2_1, LblToBid, LiveInM, CallArityM, RetMask),
            Lzx_1 = xa_be_x64_lv_step(O0, Lmv, LblToBid, LiveInM, CallArityM, RetMask),
            Nlive_1 = ((Lmv band (131071 bxor al_wrap((1 bsl (R band 63))))) bor 65536),
            [
                Rem,
                Nlive_1,
                [Ins | [O0 | al_cons(O1_2, al_cdr(al_cdr(al_cdr(Out))))]],
                [Lzx_1 | [Lmv | al_cons(L2_1, al_cdr(al_cdr(al_cdr(OutLives))))]]
            ];
            false -> case (al_pairp(al_cdr(Out)) andalso
                al_pairp(al_cdr(al_cdr(Out))) andalso
                al_pairp(al_cdr(al_cdr(al_cdr(Out)))) andalso
                al_truthy(begin
                    O1_3 = al_nth(1, Out),
                    O2_1 = al_nth(2, Out),
                    O3 = al_nth(3, Out),
                    L3 = al_nth(3, OutLives),
                    case (al_car(O1_3) =:= 3) of
                        true ->
                            case (al_nth(1, O1_3) =:= 5) of
                                true ->
                                    case (al_nth(3, O1_3) =:= R) of
                                        true ->
                                            case (((al_car(O2_1) =:= 28) andalso (al_nth(1, O2_1) =:= R) andalso (al_nth(2, O2_1) =:= R)) orelse
                                                ((al_car(O2_1) =:= 10) andalso (al_nth(1, O2_1) =:= R) andalso (al_nth(2, O2_1) =:= 0))) of
                                                true ->
                                                    case ((al_car(O3) =:= 5) orelse (al_car(O3) =:= 6)) of
                                                        true ->
                                                            case ((al_nth(1, O3) =:= "e") orelse (al_nth(1, O3) =:= "ne")) of
                                                                true ->
                                                                    case ((al_nth(1, O3) =:= "ne") orelse al_truthy(xa_be_x64_invertible_cc_p(al_nth(1, Ins)))) of
                                                                        true ->
                                                                            case ((L3 band 65536) =:= 0) of
                                                                                true ->
                                                                                    xa_be_x64_lv_tgt_fl_dead_p(al_nth(2, O3), LblToBid, LiveInM);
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
                true -> O1_4 = al_nth(1, Out),
                O3_1 = al_nth(3, Out),
                L3_1 = al_nth(3, OutLives),
                EffCc = case (al_nth(1, O3_1) =:= "e") of
                    true -> xa_be_x64_invert_cc(al_nth(1, Ins));
                    false -> al_nth(1, Ins)
                end,
                Njcc = [al_car(O3_1), EffCc, al_nth(2, O3_1)],
                Lj = xa_be_x64_lv_step(Njcc, L3_1, LblToBid, LiveInM, CallArityM, RetMask),
                Lst = xa_be_x64_lv_step(O1_4, Lj, LblToBid, LiveInM, CallArityM, RetMask),
                Lzx_2 = xa_be_x64_lv_step(O0, Lst, LblToBid, LiveInM, CallArityM, RetMask),
                Nlive_2 = ((Lst band (131071 bxor al_wrap((1 bsl (R band 63))))) bor 65536),
                [
                    Rem,
                    Nlive_2,
                    [Ins | [O0 | [O1_4 | al_cons(Njcc, al_cdr(al_cdr(al_cdr(al_cdr(Out)))))]]],
                    [Lzx_2 | [Lst | [Lj | al_cons(L3_1, al_cdr(al_cdr(al_cdr(al_cdr(OutLives)))))]]]
                ];
                false -> nil
            end
        end
    end.

%% Scan up to `steps` straight-line ops after `(3 5 off src)` for its matching block-local load `(2 dst 5 off)`.
% local
xa_be_x64_lv_pls_find(Xs, Ls, Off, Steps, RwAcc, MidRev) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Steps =< 0)) of
        true -> nil;
        false ->
            X = al_car(Xs),
            Lx = al_car(Ls),
            case ((al_car(X) =:= 2) andalso
                (al_nth(2, X) =:= 5) andalso
                (al_nth(3, X) =:= Off) andalso
                (not (al_nth(1, X) =:= 4)) andalso
                (not (al_nth(1, X) =:= 5))) of
                true -> [al_nth(1, X), MidRev, Lx, al_cdr(Xs), al_cdr(Ls), RwAcc];
                false ->
                    Rw = xa_be_x64_lv_emg_rw_mask(X, Off),
                    case (Rw < 0) of
                        true -> nil;
                        false ->
                            xa_be_x64_lv_pls_find(
                                al_cdr(Xs),
                                al_cdr(Ls),
                                Off,
                                al_wrap((Steps - 1)),
                                (RwAcc bor Rw),
                                al_cons(X, MidRev)
                            )
                    end
            end
    end.

%% Promote a strictly block-local 1-to-1 raw stack slot `(3 5 off src) <0..16 ops> (2 dst 5 off)` into a free
%% caller-saved GPR (or directly reuse untouched `src`/`dst`), deleting both stack store and stack load.
% local
xa_be_x64_lv_prom_local_slot(Ins, Out, OutLives, LocalSlotM, LblToBid, LiveInM, CallArityM, RetMask) ->
    Off = al_nth(2, Ins),
    Src = al_nth(3, Ins),
    case ((LocalSlotM =:= nil orelse LocalSlotM =:= []) orelse
        (not (al_nth(1, Ins) =:= 5)) orelse
        (Src =:= 4) orelse
        (Src =:= 5) orelse
        (not maps:is_key(Off, LocalSlotM))) of
        true -> nil;
        false ->
            Hit = xa_be_x64_lv_pls_find(Out, OutLives, Off, 16, 0, nil),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> nil;
                false ->
                    Dst = al_nth(0, Hit),
                    MidRev = al_nth(1, Hit),
                    LLd = al_nth(2, Hit),
                    TailO = al_nth(3, Hit),
                    TailL = al_nth(4, Hit),
                    RwAll = al_nth(5, Hit),
                    F = case ((not (Src =:= 11)) andalso ((RwAll band al_wrap((1 bsl (Src band 63)))) =:= 0)) of
                        true -> Src;
                        false -> case (al_truthy(xa_be_x64_lv_caller_gpr_p(Dst)) andalso
                            ((RwAll band al_wrap((1 bsl (Dst band 63)))) =:= 0)) of
                            true -> Dst;
                            false -> xa_be_x64_lv_pick_free_sc(-1, (LLd bor RwAll), [10, 8, 9, 7, 6, 2, 1, 0])
                        end
                    end,
                    case (F < 0) of
                        true -> nil;
                        false ->
                            W0 = case (Dst =:= F) of
                                true -> MidRev;
                                false -> al_cons([1, Dst, F], MidRev)
                            end,
                            W1 = case (F =:= Src) of
                                true -> W0;
                                false -> xa_append_fast(W0, [[1, F, Src]])
                            end,
                            xa_be_x64_lv_prepend_rewritten(W1, LLd, TailO, TailL, LblToBid, LiveInM, CallArityM, RetMask)
                    end
            end
    end.

%% Scan IR for forward `(140 cc r); (141 r); [(3 5 off r);] (5/6 jcc L_tgt)` where `L_tgt` is a forward no-fallthrough
%% single-predecessor block (`pos[L_tgt] > pos[jcc]`, `jcnt == 1`), regardless of `cold-first`.
% local
xa_be_x64_ssc_scan(Xs, Idx, PrevNf, PosM, NfM, JcntM, BadM, CandM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_vec([PosM, NfM, JcntM, BadM, CandM]);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Op =:= 60) orelse (Op =:= 46)) of
                true -> nil;
                false -> case (Op =:= 0) of
                    true -> Lbl = al_car(al_cdr(Ins)),
                    xa_be_x64_ssc_scan(
                        R1,
                        al_wrap((Idx + 1)),
                        nil,
                        al_put(PosM, Lbl, Idx),
                        case al_truthy(PrevNf) of
                            true -> al_put(NfM, Lbl, true);
                            false -> NfM
                        end,
                        JcntM,
                        BadM,
                        CandM
                    );
                    false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                        true -> Tgt = al_nth(2, Ins),
                        xa_be_x64_ssc_scan(
                            R1,
                            al_wrap((Idx + 1)),
                            nil,
                            PosM,
                            NfM,
                            al_put(JcntM, Tgt, al_wrap((case maps:is_key(Tgt, JcntM) of
                                true -> maps:get(Tgt, JcntM, nil);
                                false -> 0
                            end + 1))),
                            BadM,
                            CandM
                        );
                        false -> case (Op =:= 7) of
                            true -> Tgt_1 = al_car(al_cdr(Ins)),
                            xa_be_x64_ssc_scan(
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
                                CandM
                            );
                            false -> case ((Op =:= 8) orelse (Op =:= 9) orelse (Op =:= 17) orelse (Op =:= 47)) of
                                true -> xa_be_x64_ssc_scan(
                                    R1,
                                    al_wrap((Idx + 1)),
                                    (Op =:= 8),
                                    PosM,
                                    NfM,
                                    JcntM,
                                    al_put(BadM, al_car(al_cdr(Ins)), true),
                                    CandM
                                );
                                false -> case ((Op =:= 15) orelse (Op =:= 16)) of
                                    true -> xa_be_x64_ssc_scan(
                                        R1,
                                        al_wrap((Idx + 1)),
                                        nil,
                                        PosM,
                                        NfM,
                                        JcntM,
                                        al_put(BadM, al_nth(2, Ins), true),
                                        CandM
                                    );
                                    false -> case ((Op =:= 140) andalso
                                        (is_list(R1) andalso R1 =/= []) andalso
                                        (al_car(al_car(R1)) =:= 141) andalso
                                        (al_nth(1, al_car(R1)) =:= al_nth(2, Ins)) andalso
                                        (not (al_nth(2, Ins) =:= 4)) andalso
                                        (not (al_nth(2, Ins) =:= 5)) andalso
                                        al_pairp(al_cdr(R1))) of
                                        true -> Cc = al_nth(1, Ins),
                                        R = al_nth(2, Ins),
                                        R2 = al_cdr(R1),
                                        X2 = al_car(R2),
                                        SpP = ((al_car(X2) =:= 3) andalso
                                            (al_nth(1, X2) =:= 5) andalso
                                            (al_nth(3, X2) =:= R) andalso
                                            al_pairp(al_cdr(R2))),
                                        Jins = case al_truthy(SpP) of
                                            true -> al_car(al_cdr(R2));
                                            false -> X2
                                        end,
                                        Jop = al_car(Jins),
                                        case (((Jop =:= 5) orelse (Jop =:= 6)) andalso
                                            al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(2, Jins))) andalso
                                            ((al_nth(1, Jins) =:= Cc) orelse
                                                (al_truthy(xa_be_x64_invertible_cc_p(Cc)) andalso (al_nth(1, Jins) =:= xa_be_x64_invert_cc(Cc))))) of
                                            true ->
                                                Tgt_2 = al_nth(2, Jins),
                                                Tk = case (al_nth(1, Jins) =:= Cc) of
                                                    true -> 1;
                                                    false -> 0
                                                end,
                                                Ft = al_wrap((1 - Tk)),
                                                Ent = [
                                                    R,
                                                    Ft,
                                                    Tk,
                                                    case al_truthy(SpP) of
                                                        true -> al_nth(2, X2);
                                                        false -> nil
                                                    end,
                                                    nil,
                                                    Idx
                                                ],
                                                xa_be_x64_ssc_scan(R1, al_wrap((Idx + 1)), nil, PosM, NfM, JcntM, BadM, al_put(CandM, Tgt_2, Ent));
                                            false -> xa_be_x64_ssc_scan(R1, al_wrap((Idx + 1)), nil, PosM, NfM, JcntM, BadM, CandM)
                                        end;
                                        false -> xa_be_x64_ssc_scan(R1, al_wrap((Idx + 1)), (Op =:= 21), PosM, NfM, JcntM, BadM, CandM)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Keep only forward targets (`pos[lbl] > jcc-idx`) with `jcnt == 1`, no fallthrough, and not in `bad-m`.
% local
xa_be_x64_ssc_keep(Ks, PosM, NfM, JcntM, BadM, CandM, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            Lbl = al_car(Ks),
            Ent = maps:get(Lbl, CandM, nil),
            xa_be_x64_ssc_keep(
                al_cdr(Ks),
                PosM,
                NfM,
                JcntM,
                BadM,
                CandM,
                case (maps:is_key(Lbl, NfM) andalso
                    maps:is_key(Lbl, PosM) andalso
                    (maps:get(Lbl, PosM, nil) > al_nth(5, Ent)) andalso
                    (maps:get(Lbl, JcntM, nil) =:= 1) andalso
                    (not maps:is_key(Lbl, BadM))) of
                    true -> al_put(Acc, Lbl, Ent);
                    false -> Acc
                end
            )
    end.

%% Fail-closed forward check proving GPR `r` is dead along `xs` (using precomputed `live-in-m` at branch/label boundaries).
% local
xa_be_x64_ssc_dead_after(Xs, R, Rbit, LblToBid, LiveInM, Lim) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Lim =< 0)) of
        true -> nil;
        false ->
            X = al_car(Xs),
            Op = al_car(X),
            case (Op =:= 0) of
                true -> Tin = xa_be_x64_lv_tgt_in(al_car(al_cdr(X)), LblToBid, LiveInM),
                case (Tin >= 0) of
                    true -> ((Tin band Rbit) =:= 0);
                    false -> xa_be_x64_ssc_dead_after(al_cdr(Xs), R, Rbit, LblToBid, LiveInM, al_wrap((Lim - 1)))
                end;
                false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                    true -> Tin_1 = xa_be_x64_lv_tgt_in(al_nth(2, X), LblToBid, LiveInM),
                    case ((Tin_1 >= 0) andalso ((Tin_1 band Rbit) =:= 0)) of
                        true -> xa_be_x64_ssc_dead_after(al_cdr(Xs), R, Rbit, LblToBid, LiveInM, al_wrap((Lim - 1)));
                        false -> nil
                    end;
                    false -> case (Op =:= 7) of
                        true -> Tin_2 = xa_be_x64_lv_tgt_in(al_car(al_cdr(X)), LblToBid, LiveInM),
                        ((Tin_2 >= 0) andalso ((Tin_2 band Rbit) =:= 0));
                        false -> case al_truthy(xa_be_x64_lv_ovw_no_read_p(X, R)) of
                            true -> true;
                            false -> case ((Op =:= 9) andalso
                                (R =:= 11) andalso
                                (not (al_nth(1, X) =:= "rt_tail_guard")) andalso
                                (not (al_nth(1, X) =:= "rt_tail_guard_chk"))) of
                                true -> true;
                                false -> Rw = xa_be_x64_lv_emg_rw_mask(X, 1),
                                case ((Rw >= 0) andalso ((Rw band Rbit) =:= 0)) of
                                    true -> xa_be_x64_ssc_dead_after(al_cdr(Xs), R, Rbit, LblToBid, LiveInM, al_wrap((Lim - 1)));
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Rewrite `setcc; movzx; [store;] jcc L_tgt` -> `jcc L_tgt; mov r, ft; [store]` (or `movq $ft, [rbp+off]` when
%% `r` is proved dead) and prepend `mov r, tk; [store]` (or `movq $tk, [rbp+off]`) at `L_tgt`, widening short
%% branches (6 -> 5, 8 -> 7) across the rewritten function so added bytes stay within rel32 range.
% local
xa_be_x64_ssc_rw(Xs, KeepM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case (Op =:= 6) of
                true -> xa_be_x64_ssc_rw(R1, KeepM, al_cons([5, al_nth(1, Ins), al_nth(2, Ins)], Acc));
                false -> case (Op =:= 8) of
                    true -> xa_be_x64_ssc_rw(R1, KeepM, al_cons([7, al_car(al_cdr(Ins))], Acc));
                    false -> case ((Op =:= 0) andalso maps:is_key(al_car(al_cdr(Ins)), KeepM)) of
                        true -> Ent = maps:get(al_car(al_cdr(Ins)), KeepM, nil),
                        R = al_nth(0, Ent),
                        Tk = al_nth(2, Ent),
                        Off = al_nth(3, Ent),
                        DeadR = al_nth(4, Ent),
                        case ((not (Off =:= nil orelse Off =:= [])) andalso al_truthy(DeadR)) of
                            true -> xa_be_x64_ssc_rw(R1, KeepM, [[142, 5, Off, Tk] | al_cons(Ins, Acc)]);
                            false -> case (not (Off =:= nil orelse Off =:= [])) of
                                true -> xa_be_x64_ssc_rw(R1, KeepM, [[3, 5, Off, R] | [[4, R, Tk] | al_cons(Ins, Acc)]]);
                                false -> xa_be_x64_ssc_rw(R1, KeepM, [[4, R, Tk] | al_cons(Ins, Acc)])
                            end
                        end;
                        false -> case ((Op =:= 140) andalso
                            (is_list(R1) andalso R1 =/= []) andalso
                            (al_car(al_car(R1)) =:= 141) andalso
                            (al_nth(1, al_car(R1)) =:= al_nth(2, Ins)) andalso
                            al_pairp(al_cdr(R1))) of
                            true -> R_1 = al_nth(2, Ins),
                            R2 = al_cdr(R1),
                            X2 = al_car(R2),
                            SpP = ((al_car(X2) =:= 3) andalso
                                (al_nth(1, X2) =:= 5) andalso
                                (al_nth(3, X2) =:= R_1) andalso
                                al_pairp(al_cdr(R2))),
                            Jins0 = case al_truthy(SpP) of
                                true -> al_car(al_cdr(R2));
                                false -> X2
                            end,
                            Jins = case (al_car(Jins0) =:= 6) of
                                true -> [5, al_nth(1, Jins0), al_nth(2, Jins0)];
                                false -> Jins0
                            end,
                            After = case al_truthy(SpP) of
                                true -> al_cdr(al_cdr(R2));
                                false -> al_cdr(R2)
                            end,
                            Ent_1 = case ((al_car(Jins0) =:= 5) orelse (al_car(Jins0) =:= 6)) of
                                true -> maps:get(al_nth(2, Jins0), KeepM, nil);
                                false -> nil
                            end,
                            case ((not (Ent_1 =:= nil orelse Ent_1 =:= [])) andalso
                                (al_nth(0, Ent_1) =:= R_1) andalso
                                (al_nth(3, Ent_1) =:= case al_truthy(SpP) of
                                    true -> al_nth(2, X2);
                                    false -> nil
                                end)) of
                                true ->
                                    Ft = al_nth(1, Ent_1),
                                    Off_1 = al_nth(3, Ent_1),
                                    DeadR_1 = al_nth(4, Ent_1),
                                    case ((not (Off_1 =:= nil orelse Off_1 =:= [])) andalso al_truthy(DeadR_1)) of
                                        true -> xa_be_x64_ssc_rw(After, KeepM, [[142, 5, Off_1, Ft] | al_cons(Jins, Acc)]);
                                        false -> case (not (Off_1 =:= nil orelse Off_1 =:= [])) of
                                            true -> xa_be_x64_ssc_rw(After, KeepM, [[3, 5, Off_1, R_1] | [[4, R_1, Ft] | al_cons(Jins, Acc)]]);
                                            false -> xa_be_x64_ssc_rw(After, KeepM, [[4, R_1, Ft] | al_cons(Jins, Acc)])
                                        end
                                    end;
                                false -> xa_be_x64_ssc_rw(R1, KeepM, al_cons(Ins, Acc))
                            end;
                            false -> xa_be_x64_ssc_rw(R1, KeepM, al_cons(Ins, Acc))
                        end
                    end
                end
            end
    end.

%% Annotate each spilled `keep-m` entry with whether `r` is proved dead after `jcc` on both fallthrough and `L_tgt`.
% local
xa_be_x64_ssc_annotate(Xs, Km, LblToBid, LiveInM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Km;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Op =:= 140) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                (al_car(al_car(R1)) =:= 141) andalso
                (al_nth(1, al_car(R1)) =:= al_nth(2, Ins)) andalso
                al_pairp(al_cdr(R1))) of
                true ->
                    R = al_nth(2, Ins),
                    R2 = al_cdr(R1),
                    X2 = al_car(R2),
                    SpP = ((al_car(X2) =:= 3) andalso
                        (al_nth(1, X2) =:= 5) andalso
                        (al_nth(3, X2) =:= R) andalso
                        al_pairp(al_cdr(R2))),
                    Jins = case al_truthy(SpP) of
                        true -> al_car(al_cdr(R2));
                        false -> X2
                    end,
                    After = case al_truthy(SpP) of
                        true -> al_cdr(al_cdr(R2));
                        false -> al_cdr(R2)
                    end,
                    Tgt = case ((al_car(Jins) =:= 5) orelse (al_car(Jins) =:= 6)) of
                        true -> al_nth(2, Jins);
                        false -> nil
                    end,
                    Ent = case (Tgt =:= nil orelse Tgt =:= []) of
                        true -> nil;
                        false -> maps:get(Tgt, Km, nil)
                    end,
                    case (al_truthy(SpP) andalso
                        (not (Ent =:= nil orelse Ent =:= [])) andalso
                        (al_nth(0, Ent) =:= R) andalso
                        (al_nth(3, Ent) =:= al_nth(2, X2))) of
                        true ->
                            Rbit = al_wrap((1 bsl (R band 63))),
                            Tin = xa_be_x64_lv_tgt_in(Tgt, LblToBid, LiveInM),
                            Dr = case (Tin >= 0) of
                                true ->
                                    case ((Tin band Rbit) =:= 0) of
                                        true ->
                                            xa_be_x64_ssc_dead_after(After, R, Rbit, LblToBid, LiveInM, 24);
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            xa_be_x64_ssc_annotate(
                                After,
                                al_put(Km, Tgt, [al_nth(0, Ent), al_nth(1, Ent), al_nth(2, Ent), al_nth(3, Ent), Dr, al_nth(5, Ent)]),
                                LblToBid,
                                LiveInM
                            );
                        false -> xa_be_x64_ssc_annotate(R1, Km, LblToBid, LiveInM)
                    end;
                false -> xa_be_x64_ssc_annotate(R1, Km, LblToBid, LiveInM)
            end
    end.

%% Sink `setcc; movzx; [mov [rbp+off], r;] jcc L_tgt` into `jcc L_tgt; mov r, 0/1` (or `movq $0/1, [rbp+off]`
%% when `r` is proved dead) + target counterpart, enabling `cmp + jcc` macro-fusion on the hot path.
xa_be_x64_lv_sink_setcc_cold(IrList, ColdFirst, LblToBid, LiveInM) ->
    case (IrList =:= nil orelse IrList =:= []) of
        true -> IrList;
        false ->
            Sc = xa_be_x64_ssc_scan(IrList, 0, nil, #{}, #{}, #{}, #{}, #{}),
            case ((Sc =:= nil orelse Sc =:= []) orelse (al_len(al_at(Sc, 4)) =:= 0)) of
                true -> IrList;
                false ->
                    Km0 = xa_be_x64_ssc_keep(
                        maps:keys(al_at(Sc, 4)),
                        al_at(Sc, 0),
                        al_at(Sc, 1),
                        al_at(Sc, 2),
                        al_at(Sc, 3),
                        al_at(Sc, 4),
                        #{}
                    ),
                    case (al_len(Km0) =:= 0) of
                        true -> IrList;
                        false ->
                            xa_be_x64_ssc_rw(
                                IrList,
                                case ((LblToBid =:= nil orelse LblToBid =:= []) orelse (LiveInM =:= nil orelse LiveInM =:= [])) of
                                    true -> Km0;
                                    false -> xa_be_x64_ssc_annotate(IrList, Km0, LblToBid, LiveInM)
                                end,
                                nil
                            )
                    end
            end
    end.

%% Scan up to `steps` non-flag-reading ops past a zeroed reg `r` (`mov r, 0` / `xor r, r`) for `(28 r r); (5 "e"/"ne" L)`
%% when `r` is unmodified in between and flags die after the branch. Returns `(list rev-mid post-live tail-out tail-lives)`.
% local
xa_be_x64_lv_ztest_ok_p(X, RBit) ->
    case al_truthy(case al_car(X) of
        AlCase_1 when AlCase_1 =:= 1; AlCase_1 =:= 2; AlCase_1 =:= 3; AlCase_1 =:= 4; AlCase_1 =:= 11; AlCase_1 =:= 12; AlCase_1 =:= 14; AlCase_1 =:= 27; AlCase_1 =:= 34; AlCase_1 =:= 35; AlCase_1 =:= 36 -> true;
        _ -> nil
    end) of
        true ->
            begin
                Rw = xa_be_x64_lv_emg_rw_mask(X, 1),
                ((Rw >= 0) andalso ((Rw band RBit) =:= 0))
            end;
        false -> nil
    end.

% local
% -spec xa_be_x64_lv_ztest_scan(any(), any(), any(), any(), integer(), any(), any(), any()) -> any().
xa_be_x64_lv_ztest_scan(R, RBit, Xs, Ls, Steps, MidRev, LblToBid, LiveInM) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> nil;
        false ->
            X = al_car(Xs),
            X1 = al_car(al_cdr(Xs)),
            L1 = al_car(al_cdr(Ls)),
            case ((al_car(X) =:= 28) andalso
                (al_nth(1, X) =:= R) andalso
                (al_nth(2, X) =:= R) andalso
                ((al_car(X1) =:= 5) orelse (al_car(X1) =:= 6)) andalso
                ((al_nth(1, X1) =:= "ne") orelse
                    ((al_nth(1, X1) =:= "e") andalso
                        al_truthy(xa_be_x64_lv_tgt_fl_dead_p(al_nth(2, X1), LblToBid, LiveInM)))) andalso
                ((L1 band 65536) =:= 0)) of
                true -> [
                    case (al_nth(1, X1) =:= "ne") of
                        true -> MidRev;
                        false -> al_cons([7, al_nth(2, X1)], MidRev)
                    end,
                    L1,
                    al_cdr(al_cdr(Xs)),
                    al_cdr(al_cdr(Ls))
                ];
                false -> case (Steps =< 0) of
                    true -> nil;
                    false -> case al_truthy(xa_be_x64_lv_ztest_ok_p(X, RBit)) of
                        true -> xa_be_x64_lv_ztest_scan(
                            R,
                            RBit,
                            al_cdr(Xs),
                            al_cdr(Ls),
                            al_wrap((Steps - 1)),
                            al_cons(X, MidRev),
                            LblToBid,
                            LiveInM
                        );
                        false -> nil
                    end
                end
            end
    end.

% local
xa_be_x64_lv_fold_zero_test(Ins, Rem, Out, OutLives, LblToBid, LiveInM, CallArityM, RetMask) ->
    R = al_nth(1, Ins),
    case ((R =:= 4) orelse (R =:= 5)) of
        true -> nil;
        false ->
            Hit = xa_be_x64_lv_ztest_scan(R, al_wrap((1 bsl (R band 63))), Out, OutLives, 6, nil, LblToBid, LiveInM),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> nil;
                false ->
                    Res = xa_be_x64_lv_prepend_rewritten(
                        al_nth(0, Hit),
                        al_nth(1, Hit),
                        al_nth(2, Hit),
                        al_nth(3, Hit),
                        LblToBid,
                        LiveInM,
                        CallArityM,
                        RetMask
                    ),
                    Nlive = al_nth(0, Res),
                    Nout = al_nth(1, Res),
                    Nlives = al_nth(2, Res),
                    RLive = (not ((Nlive band al_wrap((1 bsl (R band 63)))) =:= 0)),
                    DropOk = ((not al_truthy(RLive)) andalso ((al_car(Ins) =:= 4) orelse ((Nlive band 65536) =:= 0))),
                    case (not al_truthy(DropOk)) of
                        true ->
                            Nl2 = xa_be_x64_lv_step(Ins, Nlive, LblToBid, LiveInM, CallArityM, RetMask),
                            [Rem, Nl2, al_cons(Ins, Nout), al_cons(Nlive, Nlives)];
                        false -> [Rem, Nlive, Nout, Nlives]
                    end
            end
    end.

%% Dispatch extra per-opcode backward liveness folds (emergency-scratch elimination, block-local raw slot promotion,
%% imm ALU/store, zero-reg test-branch fold, narrow unscaling, distributive `shl`, and dead `movsx` before narrow store).
xa_be_x64_lv_rw_extra(Ins, Op, Rem, O0, O0Op, L0, Out, OutLives, LblToBid, LiveInM, CallArityM, RetMask, LocalSlotM) ->
    case Op of
        3 -> E = xa_be_x64_lv_elim_emg_sc(Ins, Out, OutLives, LocalSlotM, LblToBid, LiveInM, CallArityM, RetMask),
        case (not (E =:= nil orelse E =:= [])) of
            true -> [Rem, al_nth(0, E), al_nth(1, E), al_nth(2, E)];
            false ->
                P = xa_be_x64_lv_prom_local_slot(Ins, Out, OutLives, LocalSlotM, LblToBid, LiveInM, CallArityM, RetMask),
                case (P =:= nil orelse P =:= []) of
                    true -> nil;
                    false -> [Rem, al_nth(0, P), al_nth(1, P), al_nth(2, P)]
                end
        end;
        1 -> xa_be_x64_lv_fold_bt_mask(Ins, Rem, Out, OutLives, LblToBid, LiveInM, CallArityM, RetMask);
        4 -> Zt = case (al_nth(2, Ins) =:= 0) of
            true -> xa_be_x64_lv_fold_zero_test(Ins, Rem, Out, OutLives, LblToBid, LiveInM, CallArityM, RetMask);
            false -> nil
        end,
        case (not (Zt =:= nil orelse Zt =:= [])) of
            true -> Zt;
            false ->
                Cb = xa_be_x64_lv_fold_cmov_bool(Ins, Rem, Out, OutLives, LblToBid, LiveInM, CallArityM, RetMask),
                case (not (Cb =:= nil orelse Cb =:= [])) of
                    true -> Cb;
                    false -> xa_be_x64_lv_fold_imm_alu(Ins, Rem, O0, L0, Out, OutLives, LblToBid, LiveInM, CallArityM, RetMask)
                end
        end;
        AlCase_1 when AlCase_1 =:= 27; AlCase_1 =:= 163 -> case (al_nth(1, Ins) =:= al_nth(2, Ins)) of
            true -> xa_be_x64_lv_fold_zero_test(Ins, Rem, Out, OutLives, LblToBid, LiveInM, CallArityM, RetMask);
            false -> nil
        end;
        AlCase_2 when AlCase_2 =:= 38; AlCase_2 =:= 40; AlCase_2 =:= 42; AlCase_2 =:= 120; AlCase_2 =:= 135; AlCase_2 =:= 245; AlCase_2 =:= 246; AlCase_2 =:= 247; AlCase_2 =:= 261 -> xa_be_x64_lv_unscale_narrow(Ins, Rem, Out, OutLives, LblToBid, LiveInM, CallArityM, RetMask);
        34 -> xa_be_x64_lv_fold_shl_dist(Ins, Rem, Out, OutLives, LblToBid, LiveInM, CallArityM, RetMask);
        145 -> xa_be_x64_lv_fold_sext_store(
            Ins,
            Rem,
            O0,
            L0,
            Out,
            OutLives,
            LblToBid,
            LiveInM,
            CallArityM,
            RetMask
        );
        _ -> nil
    end.

%% Scan function `xs` once: returns nil if indirect `jmp-r` (60) exists, else `(cons t slot-ok-p)` where `slot-ok-p`
%% proves every frame access is an aligned 8-byte `(2/3/142)` slot access with zero `rbp`/`rsp` escapes.
xa_be_x64_lr_fn_ok(Xs, GcLo, SafeMin, SlotOk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, SlotOk);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case (Op =:= 60) of
                true -> nil;
                false -> case (not al_truthy(SlotOk)) of
                    true -> xa_be_x64_lr_fn_ok(R1, GcLo, SafeMin, nil);
                    false -> case (((Op =:= 2) orelse (Op =:= 3) orelse (Op =:= 142)) andalso
                        (case (Op =:= 2) of
                            true -> al_nth(2, Ins);
                            false -> al_nth(1, Ins)
                        end =:= 5) andalso
                        ((Op =:= 142) orelse
                            al_truthy(xa_be_x64_lr_gpr_p(
                                case (Op =:= 2) of
                                    true -> al_nth(1, Ins);
                                    false -> al_nth(3, Ins)
                                end
                            )))) of
                        true -> Off = case (Op =:= 2) of
                            true -> al_nth(3, Ins);
                            false -> al_nth(2, Ins)
                        end,
                        xa_be_x64_lr_fn_ok(
                            R1,
                            GcLo,
                            SafeMin,
                            (((Off band 7) =:= 0) andalso ((Off >= GcLo) orelse (Off >= SafeMin)))
                        );
                        false -> case al_truthy(case Op of
                            AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 9; AlCase_1 =:= 20; AlCase_1 =:= 21; AlCase_1 =:= 46; AlCase_1 =:= 47; AlCase_1 =:= 48; AlCase_1 =:= 49; AlCase_1 =:= 50; AlCase_1 =:= 51; AlCase_1 =:= 52; AlCase_1 =:= 53; AlCase_1 =:= 68; AlCase_1 =:= 75; AlCase_1 =:= 82; AlCase_1 =:= 83; AlCase_1 =:= 85; AlCase_1 =:= 86; AlCase_1 =:= 87; AlCase_1 =:= 88; AlCase_1 =:= 89; AlCase_1 =:= 90; AlCase_1 =:= 91; AlCase_1 =:= 94; AlCase_1 =:= 99; AlCase_1 =:= 100; AlCase_1 =:= 101; AlCase_1 =:= 102; AlCase_1 =:= 103; AlCase_1 =:= 104; AlCase_1 =:= 105; AlCase_1 =:= 108; AlCase_1 =:= 109; AlCase_1 =:= 110; AlCase_1 =:= 112; AlCase_1 =:= 113; AlCase_1 =:= 116; AlCase_1 =:= 117; AlCase_1 =:= 118; AlCase_1 =:= 119; AlCase_1 =:= 123; AlCase_1 =:= 124; AlCase_1 =:= 125; AlCase_1 =:= 129; AlCase_1 =:= 130; AlCase_1 =:= 131; AlCase_1 =:= 133; AlCase_1 =:= 150; AlCase_1 =:= 152; AlCase_1 =:= 153; AlCase_1 =:= 154; AlCase_1 =:= 155; AlCase_1 =:= 156; AlCase_1 =:= 157; AlCase_1 =:= 158; AlCase_1 =:= 159; AlCase_1 =:= 160; AlCase_1 =:= 161; AlCase_1 =:= 162; AlCase_1 =:= 164; AlCase_1 =:= 165; AlCase_1 =:= 166; AlCase_1 =:= 167; AlCase_1 =:= 168; AlCase_1 =:= 169; AlCase_1 =:= 170; AlCase_1 =:= 172; AlCase_1 =:= 173; AlCase_1 =:= 174; AlCase_1 =:= 175; AlCase_1 =:= 176; AlCase_1 =:= 179; AlCase_1 =:= 180; AlCase_1 =:= 181; AlCase_1 =:= 184; AlCase_1 =:= 185; AlCase_1 =:= 186; AlCase_1 =:= 191; AlCase_1 =:= 192; AlCase_1 =:= 193; AlCase_1 =:= 194; AlCase_1 =:= 195; AlCase_1 =:= 198; AlCase_1 =:= 199; AlCase_1 =:= 200; AlCase_1 =:= 201; AlCase_1 =:= 202; AlCase_1 =:= 203; AlCase_1 =:= 204; AlCase_1 =:= 205; AlCase_1 =:= 206; AlCase_1 =:= 208; AlCase_1 =:= 209; AlCase_1 =:= 212; AlCase_1 =:= 213; AlCase_1 =:= 214; AlCase_1 =:= 215; AlCase_1 =:= 216; AlCase_1 =:= 217; AlCase_1 =:= 218; AlCase_1 =:= 219; AlCase_1 =:= 220; AlCase_1 =:= 221; AlCase_1 =:= 222; AlCase_1 =:= 223; AlCase_1 =:= 224; AlCase_1 =:= 225; AlCase_1 =:= 226; AlCase_1 =:= 227; AlCase_1 =:= 228; AlCase_1 =:= 229; AlCase_1 =:= 230; AlCase_1 =:= 231; AlCase_1 =:= 232; AlCase_1 =:= 233; AlCase_1 =:= 234; AlCase_1 =:= 237; AlCase_1 =:= 239; AlCase_1 =:= 240; AlCase_1 =:= 241; AlCase_1 =:= 242; AlCase_1 =:= 249; AlCase_1 =:= 250; AlCase_1 =:= 251; AlCase_1 =:= 252; AlCase_1 =:= 253; AlCase_1 =:= 254; AlCase_1 =:= 255; AlCase_1 =:= 256; AlCase_1 =:= 257; AlCase_1 =:= 258; AlCase_1 =:= 262; AlCase_1 =:= 264; AlCase_1 =:= 265; AlCase_1 =:= 267; AlCase_1 =:= 268; AlCase_1 =:= 269; AlCase_1 =:= 270 -> nil;
                            AlCase_2 when AlCase_2 =:= 54; AlCase_2 =:= 55; AlCase_2 =:= 243; AlCase_2 =:= 244 -> true;
                            1 -> ((not (Ins =:= [1, 5, 4])) andalso
                                (not (Ins =:= [1, 4, 5])) andalso
                                (not (al_truthy(xa_be_x64_lr_gpr_p(al_nth(1, Ins))) andalso
                                    al_truthy(xa_be_x64_lr_gpr_p(al_nth(2, Ins))))));
                            14 -> (not ((al_truthy(xa_be_x64_lr_gpr_p(al_nth(1, Ins))) andalso
                                al_truthy(xa_be_x64_lr_gpr_p(al_nth(2, Ins)))) orelse
                            (((Ins =:= [14, 11, 4, 8]) orelse (Ins =:= [14, 11, 5, 16])) andalso
                                (is_list(R1) andalso R1 =/= []) andalso
                                (al_car(R1) =:= [71, 224, 11])) orelse
                            ((Ins =:= [14, 9, 5, 16]) andalso
                                (is_list(R1) andalso R1 =/= []) andalso
                                (al_car(R1) =:= [71, 224, 9])) orelse
                            (al_truthy(xa_be_x64_lr_gpr_p(al_nth(1, Ins))) andalso
                                (al_nth(2, Ins) =:= 5) andalso
                                (al_nth(3, Ins) >= GcLo) andalso
                                (is_list(R1) andalso R1 =/= []) andalso
                                ((al_car(al_car(R1)) =:= 9) orelse
                                    ((al_car(R1) =:= [163, 11, 11]) andalso
                                        al_pairp(al_cdr(R1)) andalso
                                        (al_car(al_cdr(R1)) =:= [71, 224, 11]) andalso
                                        al_pairp(al_cdr(al_cdr(R1))) andalso
                                        (al_car(al_nth(2, R1)) =:= 9))))));
                            18 -> ((al_nth(1, Ins) =:= 4) orelse
                                ((al_nth(1, Ins) =:= 5) andalso
                                    (not ((is_list(R1) andalso R1 =/= []) andalso (al_car(R1) =:= [1, 5, 4])))));
                            AlCase_3 when AlCase_3 =:= 11; AlCase_3 =:= 12 -> (al_nth(1, Ins) =:= 5);
                            19 -> (al_nth(1, Ins) =:= 4);
                            22 -> ((not (Ins =:= [22, 4, 11])) andalso
                                (not (Ins =:= [22, 9, 4])) andalso
                                (not (al_truthy(xa_be_x64_lr_gpr_p(al_nth(1, Ins))) andalso
                                    al_truthy(xa_be_x64_lr_gpr_p(al_nth(2, Ins))))));
                            AlCase_4 when AlCase_4 =:= 4; AlCase_4 =:= 10; AlCase_4 =:= 13; AlCase_4 =:= 15; AlCase_4 =:= 16; AlCase_4 =:= 31; AlCase_4 =:= 32; AlCase_4 =:= 33; AlCase_4 =:= 34; AlCase_4 =:= 35; AlCase_4 =:= 36; AlCase_4 =:= 57; AlCase_4 =:= 58; AlCase_4 =:= 59; AlCase_4 =:= 61; AlCase_4 =:= 62; AlCase_4 =:= 63; AlCase_4 =:= 64; AlCase_4 =:= 65; AlCase_4 =:= 66; AlCase_4 =:= 67; AlCase_4 =:= 70; AlCase_4 =:= 80; AlCase_4 =:= 84; AlCase_4 =:= 93; AlCase_4 =:= 96; AlCase_4 =:= 98; AlCase_4 =:= 107; AlCase_4 =:= 115; AlCase_4 =:= 122; AlCase_4 =:= 128; AlCase_4 =:= 132; AlCase_4 =:= 137; AlCase_4 =:= 138; AlCase_4 =:= 141; AlCase_4 =:= 142; AlCase_4 =:= 151; AlCase_4 =:= 177; AlCase_4 =:= 178; AlCase_4 =:= 183; AlCase_4 =:= 207; AlCase_4 =:= 235; AlCase_4 =:= 236; AlCase_4 =:= 238; AlCase_4 =:= 260; AlCase_4 =:= 266; AlCase_4 =:= 271; AlCase_4 =:= 272 -> (not al_truthy(xa_be_x64_lr_gpr_p(al_nth(1, Ins))));
                            AlCase_5 when AlCase_5 =:= 17; AlCase_5 =:= 71; AlCase_5 =:= 79; AlCase_5 =:= 81; AlCase_5 =:= 92; AlCase_5 =:= 95; AlCase_5 =:= 97; AlCase_5 =:= 106; AlCase_5 =:= 111; AlCase_5 =:= 114; AlCase_5 =:= 121; AlCase_5 =:= 126; AlCase_5 =:= 127; AlCase_5 =:= 134; AlCase_5 =:= 140; AlCase_5 =:= 171; AlCase_5 =:= 259 -> (not al_truthy(xa_be_x64_lr_gpr_p(al_nth(2, Ins))));
                            AlCase_6 when AlCase_6 =:= 2; AlCase_6 =:= 23; AlCase_6 =:= 24; AlCase_6 =:= 25; AlCase_6 =:= 26; AlCase_6 =:= 27; AlCase_6 =:= 28; AlCase_6 =:= 29; AlCase_6 =:= 30; AlCase_6 =:= 37; AlCase_6 =:= 38; AlCase_6 =:= 56; AlCase_6 =:= 69; AlCase_6 =:= 77; AlCase_6 =:= 78; AlCase_6 =:= 135; AlCase_6 =:= 139; AlCase_6 =:= 143; AlCase_6 =:= 163; AlCase_6 =:= 189; AlCase_6 =:= 211; AlCase_6 =:= 245; AlCase_6 =:= 261 -> (not (al_truthy(xa_be_x64_lr_gpr_p(al_nth(1, Ins))) andalso
                            al_truthy(xa_be_x64_lr_gpr_p(al_nth(2, Ins)))));
                            AlCase_7 when AlCase_7 =:= 3; AlCase_7 =:= 39; AlCase_7 =:= 72; AlCase_7 =:= 73; AlCase_7 =:= 74; AlCase_7 =:= 136; AlCase_7 =:= 144 -> (not (al_truthy(xa_be_x64_lr_gpr_p(al_nth(1, Ins))) andalso
                            al_truthy(xa_be_x64_lr_gpr_p(al_nth(3, Ins)))));
                            AlCase_8 when AlCase_8 =:= 76; AlCase_8 =:= 145; AlCase_8 =:= 196; AlCase_8 =:= 197; AlCase_8 =:= 210 -> (not (al_truthy(xa_be_x64_lr_gpr_p(al_nth(2, Ins))) andalso
                            al_truthy(xa_be_x64_lr_gpr_p(al_nth(3, Ins)))));
                            AlCase_9 when AlCase_9 =:= 40; AlCase_9 =:= 41; AlCase_9 =:= 42; AlCase_9 =:= 43; AlCase_9 =:= 44; AlCase_9 =:= 45; AlCase_9 =:= 120; AlCase_9 =:= 148; AlCase_9 =:= 187; AlCase_9 =:= 188; AlCase_9 =:= 190; AlCase_9 =:= 246; AlCase_9 =:= 247; AlCase_9 =:= 248 -> (not (al_truthy(xa_be_x64_lr_gpr_p(al_nth(1, Ins))) andalso
                            al_truthy(xa_be_x64_lr_gpr_p(al_nth(2, Ins))) andalso
                            al_truthy(xa_be_x64_lr_gpr_p(al_nth(3, Ins)))));
                            _ -> true
                        end) of
                            true -> xa_be_x64_lr_fn_ok(R1, GcLo, SafeMin, nil);
                            false -> xa_be_x64_lr_fn_ok(R1, GcLo, SafeMin, SlotOk)
                        end
                    end
                end
            end
    end.

%% True when raw frame slot `[rbp+off]` is never loaded (`op 2`) outside single-block loop `(0 lh)..(5/6 "l" lh)`.
% -spec xa_be_x64_st_slot_out_ok(any(), any(), any(), integer()) -> any().
xa_be_x64_st_slot_out_ok(Xs, Lh, Off, St) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> (St =:= 2);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 0) andalso (al_nth(1, Ins) =:= Lh)) of
                true -> case (St =:= 0) of
                    true -> xa_be_x64_st_slot_out_ok(al_cdr(Xs), Lh, Off, 1);
                    false -> nil
                end;
                false -> case ((St =:= 1) andalso
                    ((Op =:= 5) orelse (Op =:= 6)) andalso
                    (al_nth(1, Ins) =:= "l") andalso
                    (al_nth(2, Ins) =:= Lh)) of
                    true -> xa_be_x64_st_slot_out_ok(al_cdr(Xs), Lh, Off, 2);
                    false -> case ((not (St =:= 1)) andalso
                        (Op =:= 2) andalso
                        (al_nth(2, Ins) =:= 5) andalso
                        (al_nth(3, Ins) =:= Off)) of
                        true -> nil;
                        false -> xa_be_x64_st_slot_out_ok(al_cdr(Xs), Lh, Off, St)
                    end
                end
            end
    end.

%% True when GPR `r` is neither `rsp` (4) nor `rbp` (5).
% local
xa_be_x64_lr_gpr_p(R) ->
    ((not (R =:= 4)) andalso (not (R =:= 5))).

%% Classify one straight-line loop-header prefix instruction into `(list rmask wmask wflags rslot wslot sink-ok)`, or nil.
% local
xa_be_x64_lr_ins_info(Ins, GcLo, SafeMin, InitBad, SlotOk) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 1; AlCase_1 =:= 14 -> D = al_nth(1, Ins),
        S = al_nth(2, Ins),
        case (al_truthy(xa_be_x64_lr_gpr_p(D)) andalso al_truthy(xa_be_x64_lr_gpr_p(S))) of
            true -> [al_wrap((1 bsl (S band 63))), al_wrap((1 bsl (D band 63))), nil, nil, nil, true];
            false -> nil
        end;
        4 -> D_1 = al_nth(1, Ins),
        case al_truthy(xa_be_x64_lr_gpr_p(D_1)) of
            true -> [0, al_wrap((1 bsl (D_1 band 63))), nil, nil, nil, true];
            false -> nil
        end;
        163 -> D_2 = al_nth(1, Ins),
        case ((D_2 =:= al_nth(2, Ins)) andalso al_truthy(xa_be_x64_lr_gpr_p(D_2))) of
            true -> [0, al_wrap((1 bsl (D_2 band 63))), true, nil, nil, true];
            false -> nil
        end;
        AlCase_2 when AlCase_2 =:= 10; AlCase_2 =:= 13 -> R = al_nth(1, Ins),
        case al_truthy(xa_be_x64_lr_gpr_p(R)) of
            true -> [al_wrap((1 bsl (R band 63))), 0, true, nil, nil, nil];
            false -> nil
        end;
        AlCase_3 when AlCase_3 =:= 22; AlCase_3 =:= 28; AlCase_3 =:= 263 -> A = al_nth(1, Ins),
        B = al_nth(2, Ins),
        case (al_truthy(xa_be_x64_lr_gpr_p(A)) andalso al_truthy(xa_be_x64_lr_gpr_p(B))) of
            true -> [(al_wrap((1 bsl (A band 63))) bor al_wrap((1 bsl (B band 63)))), 0, true, nil, nil, nil];
            false -> nil
        end;
        AlCase_4 when AlCase_4 =:= 11; AlCase_4 =:= 12; AlCase_4 =:= 31; AlCase_4 =:= 32; AlCase_4 =:= 33; AlCase_4 =:= 61; AlCase_4 =:= 62; AlCase_4 =:= 266 -> D_3 = al_nth(1, Ins),
        case al_truthy(xa_be_x64_lr_gpr_p(D_3)) of
            true -> [al_wrap((1 bsl (D_3 band 63))), al_wrap((1 bsl (D_3 band 63))), (not (Op =:= 62)), nil, nil, true];
            false -> nil
        end;
        AlCase_5 when AlCase_5 =:= 34; AlCase_5 =:= 35; AlCase_5 =:= 36; AlCase_5 =:= 183 -> D_4 = al_nth(1, Ins),
        K = al_nth(2, Ins),
        case (al_truthy(xa_be_x64_lr_gpr_p(D_4)) andalso is_number(K)) of
            true ->
                [
                    al_wrap((1 bsl (D_4 band 63))),
                    al_wrap((1 bsl (D_4 band 63))),
                    (not ((K band 63) =:= 0)),
                    nil,
                    nil,
                    true
                ];
            false -> nil
        end;
        AlCase_6 when AlCase_6 =:= 23; AlCase_6 =:= 24; AlCase_6 =:= 25; AlCase_6 =:= 26; AlCase_6 =:= 27; AlCase_6 =:= 37 -> D_5 = al_nth(1, Ins),
        S_1 = al_nth(2, Ins),
        case (al_truthy(xa_be_x64_lr_gpr_p(D_5)) andalso al_truthy(xa_be_x64_lr_gpr_p(S_1))) of
            true ->
                [
                    case ((Op =:= 27) andalso (D_5 =:= S_1)) of
                        true -> 0;
                        false -> (al_wrap((1 bsl (D_5 band 63))) bor al_wrap((1 bsl (S_1 band 63))))
                    end,
                    al_wrap((1 bsl (D_5 band 63))),
                    true,
                    nil,
                    nil,
                    true
                ];
            false -> nil
        end;
        77 -> D_6 = al_nth(1, Ins),
        S_2 = al_nth(2, Ins),
        case (al_truthy(xa_be_x64_lr_gpr_p(D_6)) andalso al_truthy(xa_be_x64_lr_gpr_p(S_2))) of
            true -> [al_wrap((1 bsl (S_2 band 63))), al_wrap((1 bsl (D_6 band 63))), true, nil, nil, true];
            false -> nil
        end;
        148 -> D_7 = al_nth(1, Ins),
        B_1 = al_nth(2, Ins),
        X = al_nth(3, Ins),
        case (al_truthy(xa_be_x64_lr_gpr_p(D_7)) andalso
            al_truthy(xa_be_x64_lr_gpr_p(B_1)) andalso
            al_truthy(xa_be_x64_lr_gpr_p(X))) of
            true ->
                [
                    (al_wrap((1 bsl (B_1 band 63))) bor al_wrap((1 bsl (X band 63)))),
                    al_wrap((1 bsl (D_7 band 63))),
                    nil,
                    nil,
                    nil,
                    true
                ];
            false -> nil
        end;
        2 -> D_8 = al_nth(1, Ins),
        Off = al_nth(3, Ins),
        case (al_truthy(SlotOk) andalso
            (al_nth(2, Ins) =:= 5) andalso
            al_truthy(xa_be_x64_lr_gpr_p(D_8)) andalso
            (Off < -8) andalso
            (Off >= SafeMin) andalso
            ((Off band 7) =:= 0)) of
            true -> [0, al_wrap((1 bsl (D_8 band 63))), nil, Off, nil, true];
            false -> nil
        end;
        3 -> Off_1 = al_nth(2, Ins),
        S_3 = al_nth(3, Ins),
        case (al_truthy(SlotOk) andalso
            (al_nth(1, Ins) =:= 5) andalso
            al_truthy(xa_be_x64_lr_gpr_p(S_3)) andalso
            (Off_1 < GcLo) andalso
            (Off_1 >= SafeMin) andalso
            ((Off_1 band 7) =:= 0) andalso
            (not maps:is_key(Off_1, InitBad))) of
            true -> [al_wrap((1 bsl (S_3 band 63))), 0, nil, nil, Off_1, true];
            false -> nil
        end;
        _ -> nil
    end.

%% Parse top-tested loop prefix up to `(5/6 cc L_exit)` (1..16 allowed prefix ops); returns `(list p-rev jcc rest)` or nil.
% local
xa_be_x64_lr_parse_hdr(Xs, Lh, K, GcLo, SafeMin, InitBad, SlotOk, PRev) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (K > 16)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (((Op =:= 5) orelse (Op =:= 6)) andalso
                (K > 0) andalso
                al_truthy(xa_be_x64_invertible_cc_p(al_nth(1, Ins))) andalso
                al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(2, Ins))) andalso
                (not (al_nth(2, Ins) =:= Lh))) of
                true -> [PRev, Ins, al_cdr(Xs)];
                false -> case (not al_null(xa_be_x64_lr_ins_info(Ins, GcLo, SafeMin, InitBad, SlotOk))) of
                    true -> xa_be_x64_lr_parse_hdr(
                        al_cdr(Xs),
                        Lh,
                        al_wrap((K + 1)),
                        GcLo,
                        SafeMin,
                        InitBad,
                        SlotOk,
                        al_cons(Ins, PRev)
                    );
                    false -> nil
                end
            end
    end.

%% Collect a call-free single-block loop body up to `(7/8 lh)` (1..160 ops), tracking frame slots read-before-write.
% local
xa_be_x64_lr_scan_body(Xs, Lh, N, ColdFirst, Wslots, Rslots, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (N > 160)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((is_list(ColdFirst) andalso ColdFirst =/= []) andalso (Ins =:= ColdFirst)) of
                true -> nil;
                false -> case (((Op =:= 7) orelse (Op =:= 8)) andalso (al_nth(1, Ins) =:= Lh) andalso (N > 0)) of
                    true -> [Acc, Rslots, al_cdr(Xs)];
                    false -> case al_truthy(case Op of
                        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 9; AlCase_1 =:= 21; AlCase_1 =:= 53; AlCase_1 =:= 59; AlCase_1 =:= 60; AlCase_1 =:= 75 -> true;
                        _ -> nil
                    end) of
                        true -> nil;
                        false -> case (((Op =:= 3) orelse (Op =:= 142)) andalso (al_nth(1, Ins) =:= 5)) of
                            true -> xa_be_x64_lr_scan_body(
                                al_cdr(Xs),
                                Lh,
                                al_wrap((N + 1)),
                                ColdFirst,
                                al_put(Wslots, al_nth(2, Ins), true),
                                Rslots,
                                al_cons(Ins, Acc)
                            );
                            false -> case ((Op =:= 2) andalso (al_nth(2, Ins) =:= 5)) of
                                true -> Off = al_nth(3, Ins),
                                xa_be_x64_lr_scan_body(
                                    al_cdr(Xs),
                                    Lh,
                                    al_wrap((N + 1)),
                                    ColdFirst,
                                    Wslots,
                                    case maps:is_key(Off, Wslots) of
                                        true -> Rslots;
                                        false -> al_put(Rslots, Off, true)
                                    end,
                                    al_cons(Ins, Acc)
                                );
                                false -> xa_be_x64_lr_scan_body(
                                    al_cdr(Xs),
                                    Lh,
                                    al_wrap((N + 1)),
                                    ColdFirst,
                                    Wslots,
                                    Rslots,
                                    al_cons(Ins, Acc)
                                )
                            end
                        end
                    end
                end
            end
    end.

%% Compute exact 17-bit liveness at entry of reversed body `b-rev` starting from `live-out`.
% local
xa_be_x64_lr_body_live(BRev, Live, LblToBid, LiveInM, CallArityM, RetMask) ->
    case (BRev =:= nil orelse BRev =:= []) of
        true -> Live;
        false ->
            xa_be_x64_lr_body_live(
                al_cdr(BRev),
                xa_be_x64_lv_step(al_car(BRev), Live, LblToBid, LiveInM, CallArityM, RetMask),
                LblToBid,
                LiveInM,
                CallArityM,
                RetMask
            )
    end.

%% Backward slice of reversed header prefix `p-rev` into `(cons p-loop-fwd p-exit-fwd)` given `(need-m, need-sl)`.
% local
xa_be_x64_lr_slice(PRev, GcLo, SafeMin, InitBad, SlotOk, NeedM, NeedSl, KAcc, EAcc) ->
    case (PRev =:= nil orelse PRev =:= []) of
        true -> al_cons(KAcc, EAcc);
        false ->
            Ins = al_car(PRev),
            Inf = xa_be_x64_lr_ins_info(Ins, GcLo, SafeMin, InitBad, SlotOk),
            Rm = al_nth(0, Inf),
            Wm = al_nth(1, Inf),
            Wf = al_nth(2, Inf),
            Rs = al_nth(3, Inf),
            Ws = al_nth(4, Inf),
            case ((not al_truthy(al_nth(5, Inf))) orelse
                (not ((Wm band NeedM) =:= 0)) orelse
                (al_truthy(Wf) andalso (not ((NeedM band 65536) =:= 0))) orelse
                ((not (Ws =:= nil orelse Ws =:= [])) andalso maps:is_key(Ws, NeedSl))) of
                true ->
                    xa_be_x64_lr_slice(
                        al_cdr(PRev),
                        GcLo,
                        SafeMin,
                        InitBad,
                        SlotOk,
                        ((NeedM band (131071 bxor (Wm bor case al_truthy(Wf) of
                            true -> 65536;
                            false -> 0
                        end))) bor Rm),
                        begin
                            Ns0 = case (Ws =:= nil orelse Ws =:= []) of
                                true -> NeedSl;
                                false -> maps:remove(Ws, NeedSl)
                            end,
                            case (Rs =:= nil orelse Rs =:= []) of
                                true -> Ns0;
                                false -> al_put(Ns0, Rs, true)
                            end
                        end,
                        al_cons(Ins, KAcc),
                        EAcc
                    );
                false ->
                    xa_be_x64_lr_slice(
                        al_cdr(PRev),
                        GcLo,
                        SafeMin,
                        InitBad,
                        SlotOk,
                        NeedM,
                        NeedSl,
                        KAcc,
                        al_cons(Ins, EAcc)
                    )
            end
    end.

%% Fetch symbolic GPR value `r` from `reg-m` (defaulting to `(r <id>)`).
% local
xa_be_x64_lr_rg(RegM, R) ->
    case maps:is_key(R, RegM) of
        true -> maps:get(R, RegM, nil);
        false -> [r, R]
    end.

%% Fetch symbolic frame-slot value `off` from `slot-m` (defaulting to `(s <off>)`).
% local
xa_be_x64_lr_sg(SlotM, Off) ->
    case maps:is_key(Off, SlotM) of
        true -> maps:get(Off, SlotM, nil);
        false -> [s, Off]
    end.

%% Symbolically execute allowed prefix ops `xs` into `(list reg-m slot-m fl wslots)` for translation validation.
% local
xa_be_x64_lr_sym_run(Xs, RegM, SlotM, Fl, Wsl) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [RegM, SlotM, Fl, Wsl];
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case Op of
                1 -> xa_be_x64_lr_sym_run(
                    al_cdr(Xs),
                    al_put(RegM, al_nth(1, Ins), xa_be_x64_lr_rg(RegM, al_nth(2, Ins))),
                    SlotM,
                    Fl,
                    Wsl
                );
                4 -> xa_be_x64_lr_sym_run(al_cdr(Xs), al_put(RegM, al_nth(1, Ins), [k, al_nth(2, Ins)]), SlotM, Fl, Wsl);
                163 -> xa_be_x64_lr_sym_run(al_cdr(Xs), al_put(RegM, al_nth(1, Ins), [k, 0]), SlotM, [z], Wsl);
                14 -> xa_be_x64_lr_sym_run(
                    al_cdr(Xs),
                    al_put(RegM, al_nth(1, Ins), [14, xa_be_x64_lr_rg(RegM, al_nth(2, Ins)), al_nth(3, Ins)]),
                    SlotM,
                    Fl,
                    Wsl
                );
                AlCase_1 when AlCase_1 =:= 10; AlCase_1 =:= 13 -> xa_be_x64_lr_sym_run(
                    al_cdr(Xs),
                    RegM,
                    SlotM,
                    [Op, xa_be_x64_lr_rg(RegM, al_nth(1, Ins)), al_nth(2, Ins)],
                    Wsl
                );
                AlCase_2 when AlCase_2 =:= 22; AlCase_2 =:= 28; AlCase_2 =:= 263 -> xa_be_x64_lr_sym_run(
                    al_cdr(Xs),
                    RegM,
                    SlotM,
                    [Op, xa_be_x64_lr_rg(RegM, al_nth(1, Ins)), xa_be_x64_lr_rg(RegM, al_nth(2, Ins))],
                    Wsl
                );
                AlCase_3 when AlCase_3 =:= 11; AlCase_3 =:= 12; AlCase_3 =:= 31; AlCase_3 =:= 32; AlCase_3 =:= 33; AlCase_3 =:= 34; AlCase_3 =:= 35; AlCase_3 =:= 36; AlCase_3 =:= 183; AlCase_3 =:= 266 -> V = [Op, xa_be_x64_lr_rg(RegM, al_nth(1, Ins)), al_nth(2, Ins)],
                xa_be_x64_lr_sym_run(
                    al_cdr(Xs),
                    al_put(RegM, al_nth(1, Ins), V),
                    SlotM,
                    case (((Op =:= 34) orelse (Op =:= 35) orelse (Op =:= 36) orelse (Op =:= 183)) andalso
                        ((al_nth(2, Ins) band 63) =:= 0)) of
                        true -> Fl;
                        false -> case (Op =:= 183) of
                            true -> [f, Fl, V];
                            false -> V
                        end
                    end,
                    Wsl
                );
                AlCase_4 when AlCase_4 =:= 61; AlCase_4 =:= 62 -> V_1 = [Op, xa_be_x64_lr_rg(RegM, al_nth(1, Ins))],
                xa_be_x64_lr_sym_run(
                    al_cdr(Xs),
                    al_put(RegM, al_nth(1, Ins), V_1),
                    SlotM,
                    case (Op =:= 61) of
                        true -> V_1;
                        false -> Fl
                    end,
                    Wsl
                );
                AlCase_5 when AlCase_5 =:= 23; AlCase_5 =:= 24; AlCase_5 =:= 25; AlCase_5 =:= 26; AlCase_5 =:= 27; AlCase_5 =:= 37 -> D = al_nth(1, Ins),
                S = al_nth(2, Ins),
                V_2 = case ((Op =:= 27) andalso (D =:= S)) of
                    true -> [k, 0];
                    false -> [Op, xa_be_x64_lr_rg(RegM, D), xa_be_x64_lr_rg(RegM, S)]
                end,
                xa_be_x64_lr_sym_run(al_cdr(Xs), al_put(RegM, D, V_2), SlotM, V_2, Wsl);
                77 -> V_3 = [77, xa_be_x64_lr_rg(RegM, al_nth(2, Ins)), al_nth(3, Ins)],
                xa_be_x64_lr_sym_run(al_cdr(Xs), al_put(RegM, al_nth(1, Ins), V_3), SlotM, V_3, Wsl);
                148 -> xa_be_x64_lr_sym_run(
                    al_cdr(Xs),
                    al_put(RegM, al_nth(1, Ins), [
                        148,
                        xa_be_x64_lr_rg(RegM, al_nth(2, Ins)),
                        xa_be_x64_lr_rg(RegM, al_nth(3, Ins)),
                        al_nth(4, Ins),
                        al_nth(5, Ins)
                    ]),
                    SlotM,
                    Fl,
                    Wsl
                );
                2 -> xa_be_x64_lr_sym_run(
                    al_cdr(Xs),
                    al_put(RegM, al_nth(1, Ins), xa_be_x64_lr_sg(SlotM, al_nth(3, Ins))),
                    SlotM,
                    Fl,
                    Wsl
                );
                3 -> Off = al_nth(2, Ins),
                xa_be_x64_lr_sym_run(
                    al_cdr(Xs),
                    RegM,
                    al_put(SlotM, Off, xa_be_x64_lr_rg(RegM, al_nth(3, Ins))),
                    Fl,
                    al_put(Wsl, Off, true)
                );
                _ -> nil
            end
    end.

%% Verify every GPR bit set in `mask` agrees between symbolic register maps `m1` and `m2`.
% local
xa_be_x64_lr_regs_eq_p(R, Mask, M1, M2) ->
    case (R >= 16) of
        true -> true;
        false -> case (((Mask band al_wrap((1 bsl (R band 63)))) =:= 0) orelse
            (xa_be_x64_lr_rg(M1, R) =:= xa_be_x64_lr_rg(M2, R))) of
            true -> xa_be_x64_lr_regs_eq_p(al_wrap((R + 1)), Mask, M1, M2);
            false -> nil
        end
    end.

%% Verify every frame offset in `offs` agrees between symbolic slot maps `s1` and `s2`.
% local
xa_be_x64_lr_slots_eq_p(Offs, S1, S2) ->
    case (Offs =:= nil orelse Offs =:= []) of
        true -> true;
        false -> case (xa_be_x64_lr_sg(S1, al_car(Offs)) =:= xa_be_x64_lr_sg(S2, al_car(Offs))) of
            true -> xa_be_x64_lr_slots_eq_p(al_cdr(Offs), S1, S2);
            false -> nil
        end
    end.

%% Translation-validate both body path (`P == P_loop`) and exit path (`P == P_loop ++ P_exit`).
% local
xa_be_x64_lr_valid_p(PFwd, PLoop, PExit, LiveB, RslotsB, LiveExit) ->
    SOrig = xa_be_x64_lr_sym_run(PFwd, #{}, #{}, 'init-fl', #{}),
    SLoop = case (SOrig =:= nil orelse SOrig =:= []) of
        true -> nil;
        false -> xa_be_x64_lr_sym_run(PLoop, #{}, #{}, 'init-fl', #{})
    end,
    SExit = case (SLoop =:= nil orelse SLoop =:= []) of
        true -> nil;
        false -> xa_be_x64_lr_sym_run(PExit, al_nth(0, SLoop), al_nth(1, SLoop), al_nth(2, SLoop), al_nth(3, SLoop))
    end,
    case (not (SExit =:= nil orelse SExit =:= [])) of
        true ->
            case (not (al_nth(2, SOrig) =:= 'init-fl')) of
                true ->
                    case (al_nth(2, SOrig) =:= al_nth(2, SLoop)) of
                        true ->
                            case al_truthy(xa_be_x64_lr_regs_eq_p(0, (LiveB band 65535), al_nth(0, SOrig), al_nth(0, SLoop))) of
                                true ->
                                    case al_truthy(xa_be_x64_lr_slots_eq_p(maps:keys(RslotsB), al_nth(1, SOrig), al_nth(1, SLoop))) of
                                        true ->
                                            case al_truthy(xa_be_x64_lr_regs_eq_p(0, (LiveExit band 65535), al_nth(0, SOrig), al_nth(0, SExit))) of
                                                true ->
                                                    xa_be_x64_lr_slots_eq_p(maps:keys(al_nth(3, SOrig)), al_nth(1, SOrig), al_nth(1, SExit));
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

%% Widen short branches `(6 -> 5, 8 -> 7)` across `xs` when loop inversion adds instructions.
% local
xa_be_x64_lr_widen(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            xa_be_x64_lr_widen(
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

%% Add every frame slot the header prefix loads to the body-path slot demand (the next iteration reads it again).
% local
xa_be_x64_lr_hdr_rsl(P, M) ->
    case (P =:= nil orelse P =:= []) of
        true -> M;
        false -> case (al_car(al_car(P)) =:= 2) of
            true -> xa_be_x64_lr_hdr_rsl(al_cdr(P), al_put(M, al_nth(3, al_car(P)), true));
            false -> xa_be_x64_lr_hdr_rsl(al_cdr(P), M)
        end
    end.

%% Walk hot IR before `cold-first` inverting top-tested single-block loops with exit-only prefix sinking.
% local
xa_be_x64_lr_walk(Xs, ColdFirst, GcLo, SafeMin, InitBad, SlotOk, LblToBid, LiveInM, CallArityM, RetMask, Chg, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            case al_truthy(Chg) of
                true -> xa_be_x64_lr_widen(lists:reverse(Acc), nil);
                false -> nil
            end;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((is_list(ColdFirst) andalso ColdFirst =/= []) andalso (Ins =:= ColdFirst)) of
                true -> case al_truthy(Chg) of
                    true -> xa_be_x64_lr_widen(xa_rev_prepend(Acc, Xs), nil);
                    false -> nil
                end;
                false -> case ((Op =:= 0) andalso is_number(al_nth(1, Ins))) of
                    true -> Lh = al_nth(1, Ins),
                    Hdr = xa_be_x64_lr_parse_hdr(al_cdr(Xs), Lh, 0, GcLo, SafeMin, InitBad, SlotOk, nil),
                    Bscan = case (Hdr =:= nil orelse Hdr =:= []) of
                        true -> nil;
                        false -> xa_be_x64_lr_scan_body(al_nth(2, Hdr), Lh, 0, ColdFirst, #{}, #{}, nil)
                    end,
                    HIn = case (Bscan =:= nil orelse Bscan =:= []) of
                        true -> -1;
                        false -> xa_be_x64_lv_tgt_in(Lh, LblToBid, LiveInM)
                    end,
                    ELbl = case (Bscan =:= nil orelse Bscan =:= []) of
                        true -> nil;
                        false -> al_nth(2, al_nth(1, Hdr))
                    end,
                    EIn = case (Bscan =:= nil orelse Bscan =:= []) of
                        true -> -1;
                        false -> xa_be_x64_lv_tgt_in(ELbl, LblToBid, LiveInM)
                    end,
                    case ((Bscan =:= nil orelse Bscan =:= []) orelse
                        (HIn < 0) orelse
                        (EIn < 0) orelse
                        (not ((EIn band 65536) =:= 0))) of
                        true ->
                            xa_be_x64_lr_walk(
                                al_cdr(Xs),
                                ColdFirst,
                                GcLo,
                                SafeMin,
                                InitBad,
                                SlotOk,
                                LblToBid,
                                LiveInM,
                                CallArityM,
                                RetMask,
                                Chg,
                                al_cons(Ins, Acc)
                            );
                        false ->
                            BRev = al_nth(0, Bscan),
                            RslotsB = xa_be_x64_lr_hdr_rsl(al_nth(0, Hdr), al_nth(1, Bscan)),
                            After = al_nth(2, Bscan),
                            LiveB = xa_be_x64_lr_body_live(BRev, HIn, LblToBid, LiveInM, CallArityM, RetMask),
                            Sl = case (not ((LiveB band 65536) =:= 0)) of
                                true -> nil;
                                false ->
                                    xa_be_x64_lr_slice(
                                        al_nth(0, Hdr),
                                        GcLo,
                                        SafeMin,
                                        InitBad,
                                        SlotOk,
                                        ((LiveB band 65535) bor 65536),
                                        RslotsB,
                                        nil,
                                        nil
                                    )
                            end,
                            PLoop = case (Sl =:= nil orelse Sl =:= []) of
                                true -> nil;
                                false -> al_car(Sl)
                            end,
                            PExit = case (Sl =:= nil orelse Sl =:= []) of
                                true -> nil;
                                false -> al_cdr(Sl)
                            end,
                            Blbl = (".Llrb_" ++ al_str(Lh)),
                            Xlbl = (".Llrx_" ++ al_str(Lh)),
                            case (not ((not (PLoop =:= nil orelse PLoop =:= [])) andalso
                                (not al_truthy(xa_be_x64_list_longer_p(PLoop, 6))) andalso
                                (not maps:is_key(Blbl, LblToBid)) andalso
                                (not maps:is_key(Xlbl, LblToBid)) andalso
                                al_truthy(xa_be_x64_lr_valid_p(lists:reverse(al_nth(0, Hdr)), PLoop, PExit, LiveB, RslotsB, EIn)))) of
                                true ->
                                    xa_be_x64_lr_walk(
                                        al_cdr(Xs),
                                        ColdFirst,
                                        GcLo,
                                        SafeMin,
                                        InitBad,
                                        SlotOk,
                                        LblToBid,
                                        LiveInM,
                                        CallArityM,
                                        RetMask,
                                        Chg,
                                        al_cons(Ins, Acc)
                                    );
                                false ->
                                    Cc = al_nth(1, al_nth(1, Hdr)),
                                    Inv = xa_be_x64_invert_cc(Cc),
                                    HasEx = (is_list(PExit) andalso PExit =/= []),
                                    A1 = al_cons([
    5,
    Cc,
    case al_truthy(HasEx) of
        true -> Xlbl;
        false -> ELbl
    end
], xa_rev_prepend(PLoop, al_cons(Ins, Acc))),
                                    A2 = case al_truthy(xa_be_x64_list_longer_p(BRev, 64)) of
                                        true -> A1;
                                        false -> al_cons([51], A1)
                                    end,
                                    A3 = al_cons([5, Inv, Blbl], xa_rev_prepend(PLoop, xa_append_fast(BRev, al_cons([0, Blbl], A2)))),
                                    A4 = al_cons([7, ELbl], case al_truthy(HasEx) of
    true -> xa_rev_prepend(PExit, al_cons([0, Xlbl], A3));
    false -> A3
end),
                                    xa_be_x64_lr_walk(
                                        After,
                                        ColdFirst,
                                        GcLo,
                                        SafeMin,
                                        InitBad,
                                        SlotOk,
                                        LblToBid,
                                        LiveInM,
                                        CallArityM,
                                        RetMask,
                                        true,
                                        A4
                                    )
                            end
                    end;
                    false -> xa_be_x64_lr_walk(
                        al_cdr(Xs),
                        ColdFirst,
                        GcLo,
                        SafeMin,
                        InitBad,
                        SlotOk,
                        LblToBid,
                        LiveInM,
                        CallArityM,
                        RetMask,
                        Chg,
                        al_cons(Ins, Acc)
                    )
                end
            end
    end.

%% Sink exit-only instructions out of top-tested single-block loop headers and invert into bottom-tested loops
%% with exact symbolic translation validation over both loop-body and exit paths.
xa_be_x64_lv_sink_rot_loops(IrList, ColdFirst, SafeSlotMin, LblToBid, LiveInM, CallArityM, RetMask) ->
    case ((IrList =:= nil orelse IrList =:= []) orelse
        (LblToBid =:= nil orelse LblToBid =:= []) orelse
        (LiveInM =:= nil orelse LiveInM =:= [])) of
        true -> IrList;
        false ->
            Pro = case ((not (SafeSlotMin =:= nil orelse SafeSlotMin =:= [])) andalso (SafeSlotMin < 0)) of
                true -> xa_be_x64_lv_pro_gc_lo(IrList, 16);
                false -> nil
            end,
            GcLo = case ((is_list(Pro) andalso Pro =/= []) andalso (al_car(Pro) < 0)) of
                true -> al_car(Pro);
                false -> nil
            end,
            FnOk = xa_be_x64_lr_fn_ok(
                IrList,
                GcLo,
                case (SafeSlotMin =:= nil orelse SafeSlotMin =:= []) of
                    true -> 0;
                    false -> SafeSlotMin
                end,
                (not (GcLo =:= nil orelse GcLo =:= []))
            ),
            case (FnOk =:= nil orelse FnOk =:= []) of
                true -> IrList;
                false ->
                    Rw = xa_be_x64_lr_walk(
                        IrList,
                        ColdFirst,
                        case (GcLo =:= nil orelse GcLo =:= []) of
                            true -> 0;
                            false -> GcLo
                        end,
                        case (SafeSlotMin =:= nil orelse SafeSlotMin =:= []) of
                            true -> 0;
                            false -> SafeSlotMin
                        end,
                        case (GcLo =:= nil orelse GcLo =:= []) of
                            true -> #{};
                            false -> al_cdr(Pro)
                        end,
                        al_cdr(FnOk),
                        LblToBid,
                        LiveInM,
                        CallArityM,
                        RetMask,
                        nil,
                        nil
                    ),
                    case (Rw =:= nil orelse Rw =:= []) of
                        true -> IrList;
                        false -> Rw
                    end
            end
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

