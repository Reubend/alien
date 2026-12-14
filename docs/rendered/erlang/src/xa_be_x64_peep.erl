% [Alien pure view (erlang) | 156 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_x64_peep_al_get/2, xa_be_x64_peep_al_has_copy_p/2, xa_be_x64_peep_al_del_copy_loop/4, xa_be_x64_peep_al_del_copy/3, xa_be_x64_peep_al_has_and_p/2, xa_be_x64_peep_al_del_and_loop/3, xa_be_x64_peep_al_del_and/3, xa_be_x64_peep_al_has_slot_reg_p/2, xa_be_x64_peep_al_del_slot_reg_loop/3, xa_be_x64_peep_al_del_slot_reg/3, xa_be_x64_peep_al_has_slot_off_p/2, xa_be_x64_peep_al_del_slot_off_loop/3, xa_be_x64_peep_al_del_slot_off/3, xa_be_x64_peep_al_del_slot_overlap/4, xa_be_x64_peep_skip_unref_lbls/2, xa_be_x64_peep_local_lbl_p/1, xa_be_x64_peep_label_info_r2/7, xa_be_x64_peep_def_lbl_span/4, xa_be_x64_peep_label_info_ex/5, xa_be_x64_peep_label_info/3, xa_be_x64_peep_copy_root/3, xa_be_x64_peep_subst_ins/2, xa_be_x64_peep_base_flags_on_def/2, xa_be_x64_peep_flags_on_def/2, xa_be_x64_peep_const_set/3, xa_be_x64_peep_static_jcc/3, xa_be_x64_peep_branch_consts/3, xa_be_x64_peep_trim_dead_cmp/3, xa_be_x64_peep_skip_dead_to_lbl/1, xa_be_x64_peep_flag_sink_p/1, xa_be_x64_peep_flag_transp_p/1, xa_be_x64_peep_flags_dead_next_p/3, xa_be_x64_peep_leading_lbl_p/2, xa_be_x64_peep_overwrites_gpr_p/2, xa_be_x64_peep_trim_acc_lbl/2, xa_be_x64_peep_single_gpr_def_p/1, xa_be_x64_peep_logic_op_p/1, xa_be_x64_peep_addsub_op_p/1, xa_be_x64_peep_fold_lea_load/2, xa_be_x64_peep_fold_lea_copy/2, xa_be_x64_peep_al_isect/3, xa_be_x64_peep_copy_isect/3, xa_be_x64_peep_cfg_bm/1, xa_be_x64_peep_record_edge_ex/6, xa_be_x64_peep_record_edge/4, xa_be_x64_peep_al_has_const_p/2, xa_be_x64_peep_al_del_const_loop/3, xa_be_x64_peep_al_del_const/3, xa_be_x64_peep_rt_sv_p/1, xa_be_x64_peep_fold_leasib_load/2, xa_be_x64_peep_run_ex/12, xa_be_x64_peep_run_ex_tail/14, xa_be_x64_fold_trunc_imm/2, xa_be_x64_peep_arm_145/13, xa_be_x64_peep_arm_189/13, xa_be_x64_peep_run_ex_tail_b/14, xa_be_x64_peep_arm_0/13, xa_be_x64_peep_arm_1/13, xa_be_x64_peep_arm_2/13, xa_be_x64_peep_arm_5/13, xa_be_x64_peep_arm_14/13, xa_be_x64_sw_parse_leaf_cfg/4, xa_be_x64_sw_parse_leaf_cfg_ir/4, xa_be_x64_sw_emit_leaf_cfg/4, xa_be_x64_pp_try_r2_ex3/8, xa_be_x64_pp_try_r2_ex2/6, xa_be_x64_pp_try_r2_ex/5, xa_be_x64_pp_try_r2/4, xa_be_x64_pp_r2_flags_dead_lt_p/3, xa_be_x64_pp_r2_dead_sr_p/5, xa_be_x64_pp_r2_loop_ex3/9, xa_be_x64_pp_r2_loop_ex2/7, xa_be_x64_pp_r2_loop_ex/6, xa_be_x64_pp_r2_loop/4, xa_be_x64_lv_fold_cmov_bool/8, xa_be_x64_lv_fold_bt_mask/8, xa_be_x64_pp_r2_pass_ex4/4, xa_be_x64_pp_r2_pass_ex3/3, xa_be_x64_pp_r2_pass_ex/2, xa_be_x64_pp_r2_pass/1]).

%% Lookup integer key `k` in peephole alist `al`, returning its cdr or nil.
xa_be_x64_peep_al_get(K, Al) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Al)) =:= K) of
            true -> al_cdr(al_car(Al));
            false -> xa_be_x64_peep_al_get(K, al_cdr(Al))
        end
    end.

%% Return true if GPR `r` appears as destination or source in register-copy alist `al`.
xa_be_x64_peep_al_has_copy_p(R, Al) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Al)) =:= R) orelse (al_cdr(al_car(Al)) =:= R)) of
            true -> true;
            false -> xa_be_x64_peep_al_has_copy_p(R, al_cdr(Al))
        end
    end.

%% Tail-recursively remove GPR `r` from copy alist `al`, relinking any remaining peers `(p2 . r)` to the first peer `p1`.
xa_be_x64_peep_al_del_copy_loop(R, Al, Peer, Acc) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> Acc;
        false ->
            P = al_car(Al),
            case ((al_car(P) =:= R) orelse (al_cdr(P) =:= R)) of
                true -> Other = case (al_car(P) =:= R) of
                    true -> al_cdr(P);
                    false -> al_car(P)
                end,
                case (Other =:= R) of
                    true -> xa_be_x64_peep_al_del_copy_loop(R, al_cdr(Al), Peer, Acc);
                    false -> case (Peer < 0) of
                        true -> xa_be_x64_peep_al_del_copy_loop(R, al_cdr(Al), Other, Acc);
                        false -> case (Other =:= Peer) of
                            true -> xa_be_x64_peep_al_del_copy_loop(R, al_cdr(Al), Peer, Acc);
                            false -> xa_be_x64_peep_al_del_copy_loop(R, al_cdr(Al), Peer, al_cons(al_cons(Other, Peer), Acc))
                        end
                    end
                end;
                false -> xa_be_x64_peep_al_del_copy_loop(R, al_cdr(Al), Peer, al_cons(P, Acc))
            end
    end.

%% Remove all register-copy cache entries involving GPR `r` (zero-alloc when absent), preserving transitive peer links.
xa_be_x64_peep_al_del_copy(R, Al, Acc) ->
    case ((Acc =:= nil orelse Acc =:= []) andalso (not al_truthy(xa_be_x64_peep_al_has_copy_p(R, Al)))) of
        true -> Al;
        false -> xa_be_x64_peep_al_del_copy_loop(R, Al, -1, Acc)
    end.

%% Return true if GPR `r` appears as result or input in cached `and`-mask alist `al`.
xa_be_x64_peep_al_has_and_p(R, Al) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Al)) =:= R) orelse (al_car(al_cdr(al_car(Al))) =:= R)) of
            true -> true;
            false -> xa_be_x64_peep_al_has_and_p(R, al_cdr(Al))
        end
    end.

%% Tail-recursively filter cached `and`-mask facts involving GPR `r`.
xa_be_x64_peep_al_del_and_loop(R, Al, Acc) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> Acc;
        false ->
            P = al_car(Al),
            xa_be_x64_peep_al_del_and_loop(
                R,
                al_cdr(Al),
                case ((al_car(P) =:= R) orelse (al_car(al_cdr(P)) =:= R)) of
                    true -> Acc;
                    false -> al_cons(P, Acc)
                end
            )
    end.

%% Remove all cached `and`-mask facts involving GPR `r` (zero-alloc when absent).
xa_be_x64_peep_al_del_and(R, Al, Acc) ->
    case ((Acc =:= nil orelse Acc =:= []) andalso (not al_truthy(xa_be_x64_peep_al_has_and_p(R, Al)))) of
        true -> Al;
        false -> xa_be_x64_peep_al_del_and_loop(R, Al, Acc)
    end.

%% Return true if any stack-slot cache entry currently maps to GPR `r`.
xa_be_x64_peep_al_has_slot_reg_p(R, Al) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> nil;
        false -> case (al_cdr(al_car(Al)) =:= R) of
            true -> true;
            false -> xa_be_x64_peep_al_has_slot_reg_p(R, al_cdr(Al))
        end
    end.

%% Tail-recursively filter stack-slot cache entries whose cached value resides in GPR `r`.
xa_be_x64_peep_al_del_slot_reg_loop(R, Al, Acc) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> Acc;
        false ->
            P = al_car(Al),
            xa_be_x64_peep_al_del_slot_reg_loop(
                R,
                al_cdr(Al),
                case (al_cdr(P) =:= R) of
                    true -> Acc;
                    false -> al_cons(P, Acc)
                end
            )
    end.

%% Find another live GPR aliased to `r` in copy alist `cm`, or -1.
% local
xa_be_x64_peep_copy_peer(R, Cm) ->
    case (Cm =:= nil orelse Cm =:= []) of
        true -> -1;
        false -> case (al_car(al_car(Cm)) =:= R) of
            true -> al_cdr(al_car(Cm));
            false -> case (al_cdr(al_car(Cm)) =:= R) of
                true -> al_car(al_car(Cm));
                false -> xa_be_x64_peep_copy_peer(R, al_cdr(Cm))
            end
        end
    end.

%% Rewrite stack-slot entries cached in `r` to peer GPR `p`.
% local
xa_be_x64_peep_al_xfer_slot_loop(R, P, Al, Acc) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> Acc;
        false ->
            E = al_car(Al),
            xa_be_x64_peep_al_xfer_slot_loop(
                R,
                P,
                al_cdr(Al),
                al_cons(case (al_cdr(E) =:= R) of
                    true -> al_cons(al_car(E), P);
                    false -> E
                end, Acc)
            )
    end.

%% Transfer stack-slot entries cached in `r` to a live copy peer in `cm`, else drop them (zero-alloc when absent).
% local
xa_be_x64_peep_al_xfer_slot_reg(R, Cm, Sm) ->
    case ((Sm =:= nil orelse Sm =:= []) orelse (not al_truthy(xa_be_x64_peep_al_has_slot_reg_p(R, Sm)))) of
        true -> Sm;
        false ->
            P = case (Cm =:= nil orelse Cm =:= []) of
                true -> -1;
                false -> xa_be_x64_peep_copy_peer(R, Cm)
            end,
            case ((P >= 0) andalso (not (P =:= 4)) andalso (not (P =:= 5))) of
                true -> xa_be_x64_peep_al_xfer_slot_loop(R, P, Sm, nil);
                false -> xa_be_x64_peep_al_del_slot_reg_loop(R, Sm, nil)
            end
    end.

%% Invalidate stack-slot cache entries whose cached value resides in GPR `r` (zero-alloc when absent).
xa_be_x64_peep_al_del_slot_reg(R, Al, Acc) ->
    case ((Acc =:= nil orelse Acc =:= []) andalso
        (not al_truthy(xa_be_x64_peep_al_has_slot_reg_p(R, Al)))) of
        true -> Al;
        false -> xa_be_x64_peep_al_del_slot_reg_loop(R, Al, Acc)
    end.

%% Return true if frame offset `off` is present in stack-slot cache `al`.
xa_be_x64_peep_al_has_slot_off_p(Off, Al) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Al)) =:= Off) of
            true -> true;
            false -> xa_be_x64_peep_al_has_slot_off_p(Off, al_cdr(Al))
        end
    end.

%% Tail-recursively filter the stack-slot cache entry for frame offset `off`.
xa_be_x64_peep_al_del_slot_off_loop(Off, Al, Acc) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> Acc;
        false ->
            P = al_car(Al),
            xa_be_x64_peep_al_del_slot_off_loop(
                Off,
                al_cdr(Al),
                case (al_car(P) =:= Off) of
                    true -> Acc;
                    false -> al_cons(P, Acc)
                end
            )
    end.

%% Invalidate the stack-slot cache entry for frame offset `off` (zero-alloc when absent).
xa_be_x64_peep_al_del_slot_off(Off, Al, Acc) ->
    case ((Acc =:= nil orelse Acc =:= []) andalso
        (not al_truthy(xa_be_x64_peep_al_has_slot_off_p(Off, Al)))) of
        true -> Al;
        false -> xa_be_x64_peep_al_del_slot_off_loop(Off, Al, Acc)
    end.

%% Invalidate cached stack-slot entries whose `[k, k+w)` byte range overlaps `[off, off+w)`.
xa_be_x64_peep_al_del_slot_overlap(Off, W, Al, Acc) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> Acc;
        false ->
            P = al_car(Al),
            K = al_car(P),
            case ((al_wrap((K + W)) > Off) andalso (K < al_wrap((Off + W)))) of
                true -> xa_be_x64_peep_al_del_slot_overlap(Off, W, al_cdr(Al), Acc);
                false -> xa_be_x64_peep_al_del_slot_overlap(Off, W, al_cdr(Al), al_cons(P, Acc))
            end
    end.

%% Drops leading local labels that no jump references (fallthrough-only block entries) from an IR suffix
%% (`ref-m` is the `(referenced-labels . flag-users)` pair of `xa-be-x64-peep-label-info`).
xa_be_x64_peep_skip_unref_lbls(Xs, RefM) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        (al_car(al_car(Xs)) =:= 0) andalso
        al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, al_car(Xs)))) andalso
        (not maps:is_key(al_nth(1, al_car(Xs)), al_car(RefM)))) of
        true -> xa_be_x64_peep_skip_unref_lbls(al_cdr(Xs), RefM);
        false -> Xs
    end.

%% Return true if `lbl` is a function-local label (numeric ID or `.L`-prefixed string).
xa_be_x64_peep_local_lbl_p(Lbl) ->
    (is_number(Lbl) orelse
        (is_list(Lbl) andalso
            (al_len(Lbl) >= 2) andalso
            (al_at(Lbl, 0) =:= 46) andalso
            (al_at(Lbl, 1) =:= 76))).

%% Record a predecessor fact once. Any disagreement (including an unknown input) is absorbing.
% local
xa_be_x64_peep_note_pred(M, Lbl, Fact) ->
    Old = maps:get(Lbl, M, nil),
    case (Old =:= bad) of
        true -> M;
        false -> case (Old =:= nil orelse Old =:= []) of
            true -> al_put(M, Lbl, Fact);
            false -> case (Old =:= Fact) of
                true -> M;
                false -> al_put(M, Lbl, bad)
            end
        end
    end.

%% A single predecessor can supply either a slot store or a register copy, never both.
% local
xa_be_x64_peep_pred_fact(Ins) ->
    case (Ins =:= nil orelse Ins =:= []) of
        true -> bad;
        false -> case ((al_car(Ins) =:= 3) andalso
            (al_car(al_cdr(Ins)) =:= 5) andalso
            (al_nth(2, Ins) < 0) andalso
            (not (al_nth(3, Ins) =:= 5))) of
            true -> [slot | al_cons(al_nth(2, Ins), al_nth(3, Ins))];
            false -> case (al_car(Ins) =:= 1) of
                true -> D = al_car(al_cdr(Ins)),
                Src = al_nth(2, Ins),
                case ((D =:= Src) orelse (D =:= 4) orelse (D =:= 5) orelse (Src =:= 4) orelse (Src =:= 5)) of
                    true -> bad;
                    false -> [copy | al_cons(D, Src)]
                end;
                false -> bad
            end
        end
    end.

%% Collect refs, flags, back edges, and a uniform predecessor fact for each local target.
%% A target with mixed or unknown inputs gets no fact, just as with separate store/copy tables.
%% The labels already passed live in a bit table over the span of the fixnum labels `xs` defines when `seen` starts
%% empty and the span is at most 65536 (`xa-be-x64-peep-label-info-bs`), else in the `seen` map.
xa_be_x64_peep_label_info_r2(Xs, RefM, FlagM, Seen, BackM, PredM, PrevIns) ->
    Rg = case (al_len(Seen) =:= 0) of
        true -> xa_be_x64_peep_def_lbl_span(Xs, 0, 0, nil);
        false -> nil
    end,
    Res = case ((Rg =:= nil orelse Rg =:= []) orelse (al_wrap((al_cdr(Rg) - al_car(Rg))) > 65535)) of
        true -> xa_be_x64_peep_label_info_m(Xs, RefM, FlagM, Seen, BackM, PredM, PrevIns);
        false ->
            xa_be_x64_peep_label_info_bs(
                Xs,
                RefM,
                FlagM,
                al_vec(lists:duplicate(al_wrap((al_wrap((al_cdr(Rg) - al_car(Rg))) + 1)), 0)),
                al_car(Rg),
                al_cdr(Rg),
                Seen,
                BackM,
                PredM,
                PrevIns
            )
    end,
    [
        al_nth(0, Res),
        al_nth(1, Res),
        al_nth(2, Res),
        xa_be_x64_peep_cold_clobs(Xs, RefM, al_nth(3, Res))
    ].

%% `(lo . hi)` of the fixnum labels that label instructions of `xs` define, or nil when there are none.
xa_be_x64_peep_def_lbl_span(Xs, Lo, Hi, Found) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            case al_truthy(Found) of
                true -> al_cons(Lo, Hi);
                false -> nil
            end;
        false ->
            Ins = al_car(Xs),
            case ((al_car(Ins) =:= 0) andalso is_number(al_car(al_cdr(Ins)))) of
                true ->
                    L = al_car(al_cdr(Ins)),
                    case al_truthy(Found) of
                        true ->
                            xa_be_x64_peep_def_lbl_span(
                                al_cdr(Xs),
                                case (L < Lo) of
                                    true -> L;
                                    false -> Lo
                                end,
                                case (L > Hi) of
                                    true -> L;
                                    false -> Hi
                                end,
                                true
                            );
                        false -> xa_be_x64_peep_def_lbl_span(al_cdr(Xs), L, L, true)
                    end;
                false -> xa_be_x64_peep_def_lbl_span(al_cdr(Xs), Lo, Hi, Found)
            end
    end.

%% xa-be-x64-peep-label-info-m with the passed fixnum labels `lo..hi` marked in slot `l - lo` of `sb`, filled in place
%% (other labels go to the `seen` map).
% local
% !unique: Sb: !i64-vec
% -spec xa_be_x64_peep_label_info_bs(any(), any(), any(), list(integer()), integer(), integer(), any(), any(), any(), any()) -> any().
xa_be_x64_peep_label_info_bs(Xs, RefM, FlagM, Sb, Lo, Hi, Seen, BackM, PredM, PrevIns) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [RefM, FlagM, BackM, PredM];
        false ->
            Ins = al_car(Xs),
            Rest = al_cdr(Xs),
            Op = al_car(Ins),
            case Op of
                0 -> L = al_car(al_cdr(Ins)),
                InP = (is_number(L) andalso (L >= Lo) andalso (L =< Hi)),
                xa_be_x64_peep_label_info_bs(
                    Rest,
                    RefM,
                    case al_truthy(xa_be_x64_peep_flags_dead_next_p(Rest, nil, 8)) of
                        true -> al_put(FlagM, L, true);
                        false -> FlagM
                    end,
                    case al_truthy(InP) of
                        true -> i64_vec_set(Sb, al_wrap((L - Lo)), 1);
                        false -> Sb
                    end,
                    Lo,
                    Hi,
                    case al_truthy(InP) of
                        true -> Seen;
                        false -> al_put(Seen, L, true)
                    end,
                    BackM,
                    PredM,
                    nil
                );
                AlCase_1 when AlCase_1 =:= 51; AlCase_1 =:= 191 -> xa_be_x64_peep_label_info_bs(Rest, RefM, FlagM, Sb, Lo, Hi, Seen, BackM, PredM, PrevIns);
                AlCase_2 when AlCase_2 =:= 5; AlCase_2 =:= 6; AlCase_2 =:= 7; AlCase_2 =:= 8 -> Jcc = (Op =< 6),
                L_1 = case al_truthy(Jcc) of
                    true -> al_nth(2, Ins);
                    false -> al_car(al_cdr(Ins))
                end,
                Pred1 = case al_truthy(xa_be_x64_peep_local_lbl_p(L_1)) of
                    true ->
                        xa_be_x64_peep_note_pred(
                            PredM,
                            L_1,
                            case al_truthy(Jcc) of
                                true -> bad;
                                false -> xa_be_x64_peep_pred_fact(PrevIns)
                            end
                        );
                    false -> PredM
                end,
                SeenP = case (is_number(L_1) andalso (L_1 >= Lo) andalso (L_1 =< Hi)) of
                    true -> (al_at(Sb, al_wrap((L_1 - Lo))) =:= 1);
                    false -> maps:is_key(L_1, Seen)
                end,
                xa_be_x64_peep_label_info_bs(
                    Rest,
                    case maps:is_key(L_1, RefM) of
                        true -> RefM;
                        false -> al_put(RefM, L_1, true)
                    end,
                    FlagM,
                    Sb,
                    Lo,
                    Hi,
                    Seen,
                    case al_truthy(SeenP) of
                        true -> al_put(BackM, L_1, true);
                        false -> BackM
                    end,
                    Pred1,
                    nil
                );
                AlCase_3 when AlCase_3 =:= 15; AlCase_3 =:= 16; AlCase_3 =:= 17; AlCase_3 =:= 47 -> L_2 = case (Op =< 16) of
                    true -> al_nth(2, Ins);
                    false -> al_car(al_cdr(Ins))
                end,
                Pred1_1 = case al_truthy(xa_be_x64_peep_local_lbl_p(L_2)) of
                    true -> xa_be_x64_peep_note_pred(PredM, L_2, bad);
                    false -> PredM
                end,
                xa_be_x64_peep_label_info_bs(
                    Rest,
                    case maps:is_key(L_2, RefM) of
                        true -> RefM;
                        false -> al_put(RefM, L_2, true)
                    end,
                    FlagM,
                    Sb,
                    Lo,
                    Hi,
                    Seen,
                    al_put(BackM, L_2, true),
                    Pred1_1,
                    nil
                );
                _ -> xa_be_x64_peep_label_info_bs(Rest, RefM, FlagM, Sb, Lo, Hi, Seen, BackM, PredM, Ins)
            end
    end.

%% xa-be-x64-peep-label-info-r2 with every passed label in the `seen` map.
% local
xa_be_x64_peep_label_info_m(Xs, RefM, FlagM, Seen, BackM, PredM, PrevIns) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [RefM, FlagM, BackM, PredM];
        false ->
            Ins = al_car(Xs),
            Rest = al_cdr(Xs),
            Op = al_car(Ins),
            case Op of
                0 -> L = al_car(al_cdr(Ins)),
                xa_be_x64_peep_label_info_m(
                    Rest,
                    RefM,
                    case al_truthy(xa_be_x64_peep_flags_dead_next_p(Rest, nil, 8)) of
                        true -> al_put(FlagM, L, true);
                        false -> FlagM
                    end,
                    al_put(Seen, L, true),
                    BackM,
                    PredM,
                    nil
                );
                AlCase_1 when AlCase_1 =:= 51; AlCase_1 =:= 191 -> xa_be_x64_peep_label_info_m(Rest, RefM, FlagM, Seen, BackM, PredM, PrevIns);
                AlCase_2 when AlCase_2 =:= 5; AlCase_2 =:= 6; AlCase_2 =:= 7; AlCase_2 =:= 8 -> Jcc = (Op =< 6),
                L_1 = case al_truthy(Jcc) of
                    true -> al_nth(2, Ins);
                    false -> al_car(al_cdr(Ins))
                end,
                Pred1 = case al_truthy(xa_be_x64_peep_local_lbl_p(L_1)) of
                    true ->
                        xa_be_x64_peep_note_pred(
                            PredM,
                            L_1,
                            case al_truthy(Jcc) of
                                true -> bad;
                                false -> xa_be_x64_peep_pred_fact(PrevIns)
                            end
                        );
                    false -> PredM
                end,
                xa_be_x64_peep_label_info_m(
                    Rest,
                    case maps:is_key(L_1, RefM) of
                        true -> RefM;
                        false -> al_put(RefM, L_1, true)
                    end,
                    FlagM,
                    Seen,
                    case maps:is_key(L_1, Seen) of
                        true -> al_put(BackM, L_1, true);
                        false -> BackM
                    end,
                    Pred1,
                    nil
                );
                AlCase_3 when AlCase_3 =:= 15; AlCase_3 =:= 16; AlCase_3 =:= 17; AlCase_3 =:= 47 -> L_2 = case (Op =< 16) of
                    true -> al_nth(2, Ins);
                    false -> al_car(al_cdr(Ins))
                end,
                Pred1_1 = case al_truthy(xa_be_x64_peep_local_lbl_p(L_2)) of
                    true -> xa_be_x64_peep_note_pred(PredM, L_2, bad);
                    false -> PredM
                end,
                xa_be_x64_peep_label_info_m(
                    Rest,
                    case maps:is_key(L_2, RefM) of
                        true -> RefM;
                        false -> al_put(RefM, L_2, true)
                    end,
                    FlagM,
                    Seen,
                    al_put(BackM, L_2, true),
                    Pred1_1,
                    nil
                );
                _ -> xa_be_x64_peep_label_info_m(Rest, RefM, FlagM, Seen, BackM, PredM, Ins)
            end
    end.

%% Single-pass IR label scan collecting referenced labels, flag-discarding label entries, and backward/indirect
%% targets (`back-m`), returning `(list ref-m flag-m back-m)` so forward-only labels can safely intersect `copy-m`.
xa_be_x64_peep_label_info_ex(Xs, RefM, FlagM, Seen, BackM) ->
    R = xa_be_x64_peep_label_info_r2(Xs, RefM, FlagM, Seen, BackM, #{}, nil),
    [al_nth(0, R), al_nth(1, R), al_nth(2, R)].

%% Collect referenced labels and independently prove which label entries discard incoming flags.
xa_be_x64_peep_label_info(Xs, RefM, FlagM) ->
    R = xa_be_x64_peep_label_info_ex(Xs, RefM, FlagM, #{}, #{}),
    al_cons(al_nth(0, R), al_nth(1, R)).

%% Follow copy-m chains (max 4 hops) to find the canonical GPR holding the same value as r.
xa_be_x64_peep_copy_root(R, CopyM, Fuel) ->
    case ((CopyM =:= nil orelse CopyM =:= []) orelse (Fuel =< 0)) of
        true -> R;
        false ->
            Hit = xa_be_x64_peep_al_get(R, CopyM),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> R;
                false -> xa_be_x64_peep_copy_root(Hit, CopyM, al_wrap((Fuel - 1)))
            end
    end.

%% Substitute READ-ONLY GPR source operands of `ins` using `copy-m` so redundant copies become dead.
%% Never substitutes into destination/RMW operands, never places rsp/r12 in a SIB index, never substitutes rbp
%% (copy-m excludes rsp/rbp), and never rewrites `mov-ripr` to source r11 (far JIT invariant).
xa_be_x64_peep_subst_ins(Ins, CopyM) ->
    case (CopyM =:= nil orelse CopyM =:= []) of
        true -> Ins;
        false ->
            Op = al_car(Ins),
            case Op of
                1 -> D = al_nth(1, Ins),
                S = al_nth(2, Ins),
                S1 = xa_be_x64_peep_copy_root(S, CopyM, 4),
                case (S1 =:= S) of
                    true -> Ins;
                    false -> [1, D, S1]
                end;
                AlCase_1 when AlCase_1 =:= 10; AlCase_1 =:= 13 -> R = al_nth(1, Ins),
                R1 = xa_be_x64_peep_copy_root(R, CopyM, 4),
                case (R1 =:= R) of
                    true -> Ins;
                    false -> [Op, R1, al_nth(2, Ins)]
                end;
                AlCase_2 when AlCase_2 =:= 22; AlCase_2 =:= 28; AlCase_2 =:= 263 -> A = al_nth(1, Ins),
                B = al_nth(2, Ins),
                A1 = xa_be_x64_peep_copy_root(A, CopyM, 4),
                B1 = xa_be_x64_peep_copy_root(B, CopyM, 4),
                case ((A1 =:= A) andalso (B1 =:= B)) of
                    true -> Ins;
                    false -> [Op, A1, B1]
                end;
                AlCase_3 when AlCase_3 =:= 2; AlCase_3 =:= 14; AlCase_3 =:= 38; AlCase_3 =:= 135; AlCase_3 =:= 143; AlCase_3 =:= 245; AlCase_3 =:= 261 -> B_1 = al_nth(2, Ins),
                B1_1 = case (B_1 =:= 5) of
                    true -> 5;
                    false -> xa_be_x64_peep_copy_root(B_1, CopyM, 4)
                end,
                case (B1_1 =:= B_1) of
                    true -> Ins;
                    false -> [Op, al_nth(1, Ins), B1_1, al_nth(3, Ins)]
                end;
                AlCase_4 when AlCase_4 =:= 3; AlCase_4 =:= 39; AlCase_4 =:= 136; AlCase_4 =:= 144 -> B_2 = al_nth(1, Ins),
                V = al_nth(3, Ins),
                B1_2 = case (B_2 =:= 5) of
                    true -> 5;
                    false -> xa_be_x64_peep_copy_root(B_2, CopyM, 4)
                end,
                V1 = xa_be_x64_peep_copy_root(V, CopyM, 4),
                case ((B1_2 =:= B_2) andalso (V1 =:= V)) of
                    true -> Ins;
                    false -> [Op, B1_2, al_nth(2, Ins), V1]
                end;
                148 -> B_3 = al_nth(2, Ins),
                Idx = al_nth(3, Ins),
                B1_3 = case (B_3 =:= 5) of
                    true -> 5;
                    false -> xa_be_x64_peep_copy_root(B_3, CopyM, 4)
                end,
                I0 = xa_be_x64_peep_copy_root(Idx, CopyM, 4),
                I1 = case ((I0 band 7) =:= 4) of
                    true -> Idx;
                    false -> I0
                end,
                case ((B1_3 =:= B_3) andalso (I1 =:= Idx)) of
                    true -> Ins;
                    false -> [148, al_nth(1, Ins), B1_3, I1, al_nth(4, Ins), al_nth(5, Ins)]
                end;
                AlCase_5 when AlCase_5 =:= 40; AlCase_5 =:= 42; AlCase_5 =:= 44; AlCase_5 =:= 187; AlCase_5 =:= 120; AlCase_5 =:= 246; AlCase_5 =:= 247 -> B_4 = al_nth(2, Ins),
                Idx_1 = al_nth(3, Ins),
                B1_4 = case (B_4 =:= 5) of
                    true -> 5;
                    false -> xa_be_x64_peep_copy_root(B_4, CopyM, 4)
                end,
                I0_1 = xa_be_x64_peep_copy_root(Idx_1, CopyM, 4),
                I1_1 = case ((I0_1 band 7) =:= 4) of
                    true -> Idx_1;
                    false -> I0_1
                end,
                case ((B1_4 =:= B_4) andalso (I1_1 =:= Idx_1)) of
                    true -> Ins;
                    false ->
                        T4 = al_cdr(al_cdr(al_cdr(al_cdr(Ins)))),
                        case (is_list(T4) andalso T4 =/= []) of
                            true -> [Op, al_nth(1, Ins), B1_4, I1_1, al_car(T4)];
                            false -> [Op, al_nth(1, Ins), B1_4, I1_1]
                        end
                end;
                AlCase_6 when AlCase_6 =:= 41; AlCase_6 =:= 43; AlCase_6 =:= 45; AlCase_6 =:= 188; AlCase_6 =:= 248 -> B_5 = al_nth(1, Ins),
                Idx_2 = al_nth(2, Ins),
                V_1 = al_nth(3, Ins),
                B1_5 = case (B_5 =:= 5) of
                    true -> 5;
                    false -> xa_be_x64_peep_copy_root(B_5, CopyM, 4)
                end,
                I0_2 = xa_be_x64_peep_copy_root(Idx_2, CopyM, 4),
                I1_2 = case ((I0_2 band 7) =:= 4) of
                    true -> Idx_2;
                    false -> I0_2
                end,
                V1_1 = xa_be_x64_peep_copy_root(V_1, CopyM, 4),
                case ((B1_5 =:= B_5) andalso (I1_2 =:= Idx_2) andalso (V1_1 =:= V_1)) of
                    true -> Ins;
                    false ->
                        T4_1 = al_cdr(al_cdr(al_cdr(al_cdr(Ins)))),
                        case (is_list(T4_1) andalso T4_1 =/= []) of
                            true -> [Op, B1_5, I1_2, V1_1, al_car(T4_1)];
                            false -> [Op, B1_5, I1_2, V1_1]
                        end
                end;
                AlCase_7 when AlCase_7 =:= 23; AlCase_7 =:= 24; AlCase_7 =:= 25; AlCase_7 =:= 26; AlCase_7 =:= 27; AlCase_7 =:= 37; AlCase_7 =:= 56; AlCase_7 =:= 69; AlCase_7 =:= 78; AlCase_7 =:= 189; AlCase_7 =:= 79; AlCase_7 =:= 92; AlCase_7 =:= 139 -> D_1 = al_nth(1, Ins),
                S_1 = al_nth(2, Ins),
                case ((Op =:= 27) andalso (D_1 =:= S_1)) of
                    true -> Ins;
                    false ->
                        S1_1 = xa_be_x64_peep_copy_root(S_1, CopyM, 4),
                        case (S1_1 =:= S_1) of
                            true -> Ins;
                            false -> [Op, D_1, S1_1]
                        end
                end;
                77 -> S_2 = al_nth(2, Ins),
                S1_2 = xa_be_x64_peep_copy_root(S_2, CopyM, 4),
                case (S1_2 =:= S_2) of
                    true -> Ins;
                    false -> [77, al_nth(1, Ins), S1_2, al_nth(3, Ins)]
                end;
                76 -> S_3 = al_nth(3, Ins),
                S1_3 = xa_be_x64_peep_copy_root(S_3, CopyM, 4),
                case (S1_3 =:= S_3) of
                    true -> Ins;
                    false -> [76, al_nth(1, Ins), al_nth(2, Ins), S1_3]
                end;
                145 -> S_4 = al_nth(3, Ins),
                S1_4 = xa_be_x64_peep_copy_root(S_4, CopyM, 4),
                case (S1_4 =:= S_4) of
                    true -> Ins;
                    false -> [145, al_nth(1, Ins), al_nth(2, Ins), S1_4]
                end;
                71 -> V_2 = al_nth(2, Ins),
                V1_2 = xa_be_x64_peep_copy_root(V_2, CopyM, 4),
                case (V1_2 =:= V_2) of
                    true -> Ins;
                    false -> [71, al_nth(1, Ins), V1_2]
                end;
                17 -> V_3 = al_nth(2, Ins),
                V0 = xa_be_x64_peep_copy_root(V_3, CopyM, 4),
                V1_3 = case (V0 =:= 11) of
                    true -> V_3;
                    false -> V0
                end,
                case (V1_3 =:= V_3) of
                    true -> Ins;
                    false -> [17, al_nth(1, Ins), V1_3]
                end;
                _ -> Ins
            end
    end.

%% Preserve a non-nested base flag fact (`cmp-ri`/`cmp-rr`/`test-ri`/`test-rr`) across a flag-free def of GPR `d`.
xa_be_x64_peep_base_flags_on_def(Lf, D) ->
    case ((Lf =:= nil orelse Lf =:= []) orelse (al_car(Lf) =:= logic)) of
        true -> nil;
        false ->
            case al_car(Lf) of
                AlCase_1 when AlCase_1 =:= 'cmp-ri'; AlCase_1 =:= 'test-ri' -> case (al_nth(1, Lf) =:= D) of
                    true -> nil;
                    false -> Lf
                end;
                AlCase_2 when AlCase_2 =:= 'cmp-rr'; AlCase_2 =:= 'test-rr' -> case ((al_nth(1, Lf) =:= D) orelse (al_nth(2, Lf) =:= D)) of
                    true -> nil;
                    false -> Lf
                end;
                _ -> nil
            end
    end.

%% Preserve non-logic `last-flags` (`cmp-ri`/`cmp-rr`/`test-ri`/`test-rr`/`setcc`) across flag-free defs that do not
%% modify any compared register; `'logic` is invalidated to preserve existing `test`-after-`mov` expectations.
xa_be_x64_peep_flags_on_def(LastFlags, D) ->
    case ((LastFlags =:= nil orelse LastFlags =:= []) orelse (al_car(LastFlags) =:= logic)) of
        true -> nil;
        false -> case (al_car(LastFlags) =:= setcc) of
            true -> B1 = xa_be_x64_peep_base_flags_on_def(al_nth(1, LastFlags), D),
            case (al_nth(2, LastFlags) =:= D) of
                true -> B1;
                false -> [setcc, B1, al_nth(2, LastFlags), al_nth(3, LastFlags)]
            end;
            false -> xa_be_x64_peep_base_flags_on_def(LastFlags, D)
        end
    end.

%% Upsert `(r . v)` into `const-m`, removing any prior binding for `r` (and skipping rsp/rbp).
xa_be_x64_peep_const_set(R, V, ConstM) ->
    case ((R =:= 4) orelse (R =:= 5)) of
        true -> ConstM;
        false ->
            al_cons(al_cons(R, V), case (ConstM =:= nil orelse ConstM =:= []) of
    true -> nil;
    false -> xa_be_x64_peep_al_del_const(R, ConstM, nil)
end)
    end.

%% Statically evaluate `(5 cc tgt)` against `last-flags` and `const-m`; returns `'taken`, `'not-taken`, or nil.
xa_be_x64_peep_static_jcc(Cc, LastFlags, ConstM) ->
    Lf = case ((LastFlags =:= nil orelse LastFlags =:= []) orelse (ConstM =:= nil orelse ConstM =:= [])) of
        true -> nil;
        false -> case (al_car(LastFlags) =:= setcc) of
            true -> al_nth(1, LastFlags);
            false -> LastFlags
        end
    end,
    case (Lf =:= nil orelse Lf =:= []) of
        true -> nil;
        false ->
            Tag = al_car(Lf),
            case (((Tag =:= 'test-rr') andalso (al_nth(1, Lf) =:= al_nth(2, Lf))) orelse (Tag =:= logic)) of
                true -> K = xa_be_x64_peep_al_get(
                    case (Tag =:= logic) of
                        true -> al_cdr(Lf);
                        false -> al_nth(1, Lf)
                    end,
                    ConstM
                ),
                K64 = case is_number(K) of
                    true -> al_mod(K, 18446744073709551616);
                    false -> K
                end,
                case (K64 =:= nil orelse K64 =:= []) of
                    true -> nil;
                    false -> case (K64 =:= 0) of
                        true -> case Cc of
                            "e" -> taken;
                            "ne" -> 'not-taken';
                            _ -> nil
                        end;
                        false -> case ((K64 =:= nz) orelse (is_number(K64) andalso (not (K64 =:= 0)))) of
                            true -> case Cc of
                                "e" -> 'not-taken';
                                "ne" -> taken;
                                _ -> nil
                            end;
                            false -> nil
                        end
                    end
                end;
                false -> case (Tag =:= 'cmp-ri') of
                    true -> Imm = al_nth(2, Lf),
                    K_1 = xa_be_x64_peep_al_get(al_nth(1, Lf), ConstM),
                    case ((K_1 =:= nz) andalso (Imm =:= 0)) of
                        true -> case Cc of
                            "e" -> 'not-taken';
                            "ne" -> taken;
                            _ -> nil
                        end;
                        false -> case (is_number(K_1) andalso
                            al_truthy(xa_be_x64_i32_fits(K_1)) andalso
                            al_truthy(xa_be_x64_i32_fits(Imm))) of
                            true -> case Cc of
                                "e" -> case (K_1 =:= Imm) of
                                    true -> taken;
                                    false -> 'not-taken'
                                end;
                                "ne" -> case (K_1 =:= Imm) of
                                    true -> 'not-taken';
                                    false -> taken
                                end;
                                "l" -> case (K_1 < Imm) of
                                    true -> taken;
                                    false -> 'not-taken'
                                end;
                                "le" -> case (K_1 =< Imm) of
                                    true -> taken;
                                    false -> 'not-taken'
                                end;
                                "g" -> case (K_1 > Imm) of
                                    true -> taken;
                                    false -> 'not-taken'
                                end;
                                "ge" -> case (K_1 >= Imm) of
                                    true -> taken;
                                    false -> 'not-taken'
                                end;
                                _ -> nil
                            end;
                            false -> nil
                        end
                    end;
                    false -> nil
                end
            end
    end.

%% Refine `const-m` along the taken and fallthrough edges of `(5 cc tgt)` using `last-flags` (`cmp-ri`, `test-rr`,
%% `logic`, and `setcc+movzx` boolean flags); returns `(cons taken-const-m fall-const-m)`.
xa_be_x64_peep_branch_consts(Cc, LastFlags, ConstM) ->
    case (LastFlags =:= nil orelse LastFlags =:= []) of
        true -> al_cons(ConstM, ConstM);
        false ->
            IsSc = (al_car(LastFlags) =:= setcc),
            BaseLf = case al_truthy(IsSc) of
                true -> al_nth(1, LastFlags);
                false -> LastFlags
            end,
            Inv = xa_be_x64_invert_cc(Cc),
            Tk0 = case al_truthy(IsSc) of
                true ->
                    Sr = al_nth(2, LastFlags),
                    Scc = al_nth(3, LastFlags),
                    case (Cc =:= Scc) of
                        true -> xa_be_x64_peep_const_set(Sr, 1, ConstM);
                        false -> case (Inv =:= Scc) of
                            true -> xa_be_x64_peep_const_set(Sr, 0, ConstM);
                            false -> ConstM
                        end
                    end;
                false -> ConstM
            end,
            Fl0 = case al_truthy(IsSc) of
                true ->
                    Sr_1 = al_nth(2, LastFlags),
                    Scc_1 = al_nth(3, LastFlags),
                    case (Cc =:= Scc_1) of
                        true -> xa_be_x64_peep_const_set(Sr_1, 0, ConstM);
                        false -> case (Inv =:= Scc_1) of
                            true -> xa_be_x64_peep_const_set(Sr_1, 1, ConstM);
                            false -> ConstM
                        end
                    end;
                false -> ConstM
            end,
            case (BaseLf =:= nil orelse BaseLf =:= []) of
                true -> al_cons(Tk0, Fl0);
                false ->
                    Tag = al_car(BaseLf),
                    case (Tag =:= 'cmp-ri') of
                        true -> R = al_nth(1, BaseLf),
                        Imm = al_nth(2, BaseLf),
                        case (Cc =:= "e") of
                            true -> al_cons(xa_be_x64_peep_const_set(R, Imm, Tk0), case (Imm =:= 0) of
    true -> xa_be_x64_peep_const_set(R, nz, Fl0);
    false -> Fl0
end);
                            false -> case (Cc =:= "ne") of
                                true -> al_cons(case (Imm =:= 0) of
    true -> xa_be_x64_peep_const_set(R, nz, Tk0);
    false -> Tk0
end, xa_be_x64_peep_const_set(R, Imm, Fl0));
                                false -> al_cons(Tk0, Fl0)
                            end
                        end;
                        false -> case (((Tag =:= 'test-rr') andalso (al_nth(1, BaseLf) =:= al_nth(2, BaseLf))) orelse (Tag =:= logic)) of
                            true -> R_1 = case (Tag =:= logic) of
                                true -> al_cdr(BaseLf);
                                false -> al_nth(1, BaseLf)
                            end,
                            case (Cc =:= "e") of
                                true -> al_cons(xa_be_x64_peep_const_set(R_1, 0, Tk0), xa_be_x64_peep_const_set(R_1, nz, Fl0));
                                false -> case (Cc =:= "ne") of
                                    true -> al_cons(xa_be_x64_peep_const_set(R_1, nz, Tk0), xa_be_x64_peep_const_set(R_1, 0, Fl0));
                                    false -> al_cons(Tk0, Fl0)
                                end
                            end;
                            false -> al_cons(Tk0, Fl0)
                        end
                    end
            end
    end.

%% Drop a dead `cmp`/`test` immediately at the head of reversed `acc` after folding a statically not-taken `jcc`,
%% provided RFLAGS is dead in `r1`.
xa_be_x64_peep_trim_dead_cmp(Acc, R1, FlagM) ->
    case ((is_list(Acc) andalso Acc =/= []) andalso
        al_truthy(begin
            Op0 = al_car(al_car(Acc)),
            ((Op0 =:= 10) orelse (Op0 =:= 13) orelse (Op0 =:= 22) orelse (Op0 =:= 28))
        end) andalso
        al_truthy(xa_be_x64_peep_flags_dead_next_p(R1, FlagM, 12))) of
        true -> al_cdr(Acc);
        false -> Acc
    end.

%% Skip unreachable straight-line non-label instructions immediately following a statically folded unconditional jump.
xa_be_x64_peep_skip_dead_to_lbl(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Xs)) =:= 0) of
            true -> Xs;
            false -> xa_be_x64_peep_skip_dead_to_lbl(al_cdr(Xs))
        end
    end.

%% Recognize complete arithmetic flag overwrites and AIR ABI calls/returns/indirect tailcalls, which pass no flags.
%% Return true if `op` overwrites RFLAGS without reading it (O(1) jump-table dispatch).
xa_be_x64_peep_flag_sink_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 9; AlCase_1 =:= 10; AlCase_1 =:= 11; AlCase_1 =:= 12; AlCase_1 =:= 13; AlCase_1 =:= 21; AlCase_1 =:= 22; AlCase_1 =:= 23; AlCase_1 =:= 24; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 28; AlCase_1 =:= 31; AlCase_1 =:= 32; AlCase_1 =:= 33; AlCase_1 =:= 59; AlCase_1 =:= 60; AlCase_1 =:= 69; AlCase_1 =:= 91; AlCase_1 =:= 163 -> true;
        _ -> nil
    end.

%% Allow straight-line copies and address calculations between a zero and its flag overwrite.
xa_be_x64_peep_flag_transp_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 1; AlCase_1 =:= 2; AlCase_1 =:= 3; AlCase_1 =:= 4; AlCase_1 =:= 14; AlCase_1 =:= 15; AlCase_1 =:= 16; AlCase_1 =:= 17; AlCase_1 =:= 18; AlCase_1 =:= 19; AlCase_1 =:= 20; AlCase_1 =:= 34; AlCase_1 =:= 35; AlCase_1 =:= 36; AlCase_1 =:= 38; AlCase_1 =:= 39; AlCase_1 =:= 40; AlCase_1 =:= 41; AlCase_1 =:= 42; AlCase_1 =:= 43; AlCase_1 =:= 44; AlCase_1 =:= 187; AlCase_1 =:= 45; AlCase_1 =:= 188; AlCase_1 =:= 51; AlCase_1 =:= 191; AlCase_1 =:= 56; AlCase_1 =:= 70; AlCase_1 =:= 71; AlCase_1 =:= 245; AlCase_1 =:= 246; AlCase_1 =:= 247; AlCase_1 =:= 248; AlCase_1 =:= 79; AlCase_1 =:= 80; AlCase_1 =:= 81; AlCase_1 =:= 92; AlCase_1 =:= 93; AlCase_1 =:= 94; AlCase_1 =:= 95; AlCase_1 =:= 96; AlCase_1 =:= 97; AlCase_1 =:= 98; AlCase_1 =:= 114; AlCase_1 =:= 115; AlCase_1 =:= 120; AlCase_1 =:= 135; AlCase_1 =:= 136; AlCase_1 =:= 141; AlCase_1 =:= 142; AlCase_1 =:= 143; AlCase_1 =:= 144; AlCase_1 =:= 145; AlCase_1 =:= 148; AlCase_1 =:= 150; AlCase_1 =:= 151; AlCase_1 =:= 152; AlCase_1 =:= 168; AlCase_1 =:= 180; AlCase_1 =:= 181; AlCase_1 =:= 192; AlCase_1 =:= 193; AlCase_1 =:= 194; AlCase_1 =:= 195; AlCase_1 =:= 196; AlCase_1 =:= 197; AlCase_1 =:= 261; AlCase_1 =:= 198; AlCase_1 =:= 199; AlCase_1 =:= 200; AlCase_1 =:= 201; AlCase_1 =:= 202; AlCase_1 =:= 203; AlCase_1 =:= 204; AlCase_1 =:= 205; AlCase_1 =:= 206; AlCase_1 =:= 208; AlCase_1 =:= 209; AlCase_1 =:= 210; AlCase_1 =:= 211; AlCase_1 =:= 212; AlCase_1 =:= 213; AlCase_1 =:= 214; AlCase_1 =:= 215; AlCase_1 =:= 216; AlCase_1 =:= 217; AlCase_1 =:= 218; AlCase_1 =:= 219; AlCase_1 =:= 220; AlCase_1 =:= 221; AlCase_1 =:= 222; AlCase_1 =:= 223; AlCase_1 =:= 224; AlCase_1 =:= 225; AlCase_1 =:= 226 -> true;
        _ -> nil
    end.

%% Look through a bounded run of transparent instructions or to a separately proven jump target or non-local tailcall.
xa_be_x64_peep_flags_dead_next_p(Rest, FlagM, Fuel) ->
    case ((Rest =:= nil orelse Rest =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Rest),
            Op = al_car(Ins),
            case al_truthy(xa_be_x64_peep_flag_sink_p(Op)) of
                true -> (not al_truthy(xa_peep_nop_p(Ins)));
                false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                    true -> Tgt = al_nth(1, Ins),
                    ((not al_truthy(xa_be_x64_peep_local_lbl_p(Tgt))) orelse
                        ((not (FlagM =:= nil orelse FlagM =:= [])) andalso maps:is_key(Tgt, FlagM)));
                    false -> case al_truthy(xa_be_x64_peep_flag_transp_p(Op)) of
                        true -> xa_be_x64_peep_flags_dead_next_p(al_cdr(Rest), FlagM, al_wrap((Fuel - 1)));
                        false -> nil
                    end
                end
            end
    end.

%% Check whether target-lbl appears among consecutive leading labels or align16 NOPs of xs.
xa_be_x64_peep_leading_lbl_p(Xs, TargetLbl) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= 0) of
                true -> case (al_nth(1, Ins) =:= TargetLbl) of
                    true -> true;
                    false -> xa_be_x64_peep_leading_lbl_p(al_cdr(Xs), TargetLbl)
                end;
                false -> case ((Op =:= 51) orelse (Op =:= 191)) of
                    true -> xa_be_x64_peep_leading_lbl_p(al_cdr(Xs), TargetLbl);
                    false -> nil
                end
            end
    end.

%% Strictly check whether ins1 unconditionally overwrites GPR d without reading d.
xa_be_x64_peep_overwrites_gpr_p(Ins1, D) ->
    Op1 = al_car(Ins1),
    case (Op1 =:= 1) of
        true -> ((al_nth(1, Ins1) =:= D) andalso (not (al_nth(2, Ins1) =:= D)));
        false -> case (Op1 =:= 4) of
            true -> (al_nth(1, Ins1) =:= D);
            false -> case (Op1 =:= 2) of
                true -> ((al_nth(1, Ins1) =:= D) andalso (not (al_nth(2, Ins1) =:= D)));
                false -> case (Op1 =:= 14) of
                    true -> ((al_nth(1, Ins1) =:= D) andalso (not (al_nth(2, Ins1) =:= D)));
                    false -> case ((Op1 =:= 27) orelse (Op1 =:= 163)) of
                        true -> ((al_nth(1, Ins1) =:= D) andalso (al_nth(2, Ins1) =:= D));
                        false -> nil
                    end
                end
            end
        end
    end.

%% Clean up fallthrough jmp/jcc or jcc-over-jmp at the tail of acc immediately before label lbl.
xa_be_x64_peep_trim_acc_lbl(Acc, Lbl) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> Acc;
        false ->
            P0 = al_car(Acc),
            Op0 = al_car(P0),
            case ((Op0 =:= 7) andalso (al_nth(1, P0) =:= Lbl)) of
                true -> xa_be_x64_peep_trim_acc_lbl(al_cdr(Acc), Lbl);
                false -> case ((Op0 =:= 5) andalso (al_nth(2, P0) =:= Lbl)) of
                    true -> xa_be_x64_peep_trim_acc_lbl(al_cdr(Acc), Lbl);
                    false -> case ((Op0 =:= 7) andalso
                        al_pairp(al_cdr(Acc)) andalso
                        (al_car(al_car(al_cdr(Acc))) =:= 5) andalso
                        (al_nth(2, al_car(al_cdr(Acc))) =:= Lbl) andalso
                        al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, P0)))) of
                        true -> al_cons([5, xa_be_x64_invert_cc(al_nth(1, al_car(al_cdr(Acc)))), al_nth(1, P0)], al_cdr(al_cdr(Acc)));
                        false -> Acc
                    end
                end
            end
    end.

%% Return true if `op` defines a single destination GPR in operand slot 1 (O(1) jump-table dispatch).
xa_be_x64_peep_single_gpr_def_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 1; AlCase_1 =:= 2; AlCase_1 =:= 4; AlCase_1 =:= 11; AlCase_1 =:= 12; AlCase_1 =:= 14; AlCase_1 =:= 15; AlCase_1 =:= 16; AlCase_1 =:= 23; AlCase_1 =:= 24; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 29; AlCase_1 =:= 30; AlCase_1 =:= 31; AlCase_1 =:= 32; AlCase_1 =:= 33; AlCase_1 =:= 34; AlCase_1 =:= 35; AlCase_1 =:= 36; AlCase_1 =:= 37; AlCase_1 =:= 38; AlCase_1 =:= 40; AlCase_1 =:= 42; AlCase_1 =:= 44; AlCase_1 =:= 187; AlCase_1 =:= 245; AlCase_1 =:= 246; AlCase_1 =:= 247; AlCase_1 =:= 56; AlCase_1 =:= 57; AlCase_1 =:= 58; AlCase_1 =:= 61; AlCase_1 =:= 62; AlCase_1 =:= 67; AlCase_1 =:= 69; AlCase_1 =:= 70; AlCase_1 =:= 77; AlCase_1 =:= 78; AlCase_1 =:= 189; AlCase_1 =:= 80; AlCase_1 =:= 84; AlCase_1 =:= 93; AlCase_1 =:= 120; AlCase_1 =:= 132; AlCase_1 =:= 135; AlCase_1 =:= 137; AlCase_1 =:= 183; AlCase_1 =:= 138; AlCase_1 =:= 207; AlCase_1 =:= 139; AlCase_1 =:= 141; AlCase_1 =:= 143; AlCase_1 =:= 148; AlCase_1 =:= 261 -> true;
        _ -> nil
    end.

%% Return true if an x86-64 IR opcode is a bitwise logic op (`and`/`or`/`xor` reg or imm) that sets ZF/SF on its result.
xa_be_x64_peep_logic_op_p(Op) ->
    ((Op =:= 25) orelse
        (Op =:= 26) orelse
        (Op =:= 27) orelse
        (Op =:= 31) orelse
        (Op =:= 32) orelse
        (Op =:= 33)).

%% Return true if an x86-64 IR opcode is an `add`/`sub` reg or imm op that sets flags on its result.
xa_be_x64_peep_addsub_op_p(Op) ->
    ((Op =:= 11) orelse (Op =:= 12) orelse (Op =:= 23) orelse (Op =:= 24)).

%% Fold `(14 r base disp)` + load OR scale-0 `lea-sib` consuming `r` and overwriting `r`.
xa_be_x64_peep_fold_lea_load(Ins, Ins1) ->
    R = al_nth(1, Ins),
    Base = al_nth(2, Ins),
    Disp = al_nth(3, Ins),
    Op1 = al_car(Ins1),
    case (((Op1 =:= 40) orelse
            (Op1 =:= 42) orelse
            (Op1 =:= 44) orelse
            (Op1 =:= 187) orelse
            (Op1 =:= 120) orelse
            (Op1 =:= 246) orelse
            (Op1 =:= 247)) andalso
        (al_nth(1, Ins1) =:= R) andalso
        (al_nth(2, Ins1) =:= R) andalso
        (not (al_nth(3, Ins1) =:= R)) andalso
        al_truthy(xa_be_x64_sib_regs_ok_p(Base, al_nth(3, Ins1)))) of
        true -> T4 = al_cdr(al_cdr(al_cdr(al_cdr(Ins1)))),
        Disp2 = case (is_list(T4) andalso T4 =/= []) of
            true -> al_car(T4);
            false -> 0
        end,
        Sum = (Disp + Disp2),
        case (al_truthy(xa_be_x64_i32_fits(Sum)) andalso (not ((Base =:= 5) andalso (Sum < 0)))) of
            true ->
                case (Sum =:= 0) of
                    true -> [Op1, R, Base, al_nth(3, Ins1)];
                    false -> [Op1, R, Base, al_nth(3, Ins1), Sum]
                end;
            false -> nil
        end;
        false -> case (((Op1 =:= 2) orelse
                (Op1 =:= 38) orelse
                (Op1 =:= 135) orelse
                (Op1 =:= 143) orelse
                (Op1 =:= 245) orelse
                (Op1 =:= 261)) andalso
            (al_nth(1, Ins1) =:= R) andalso
            (al_nth(2, Ins1) =:= R)) of
            true -> Sum_1 = (Disp + al_nth(3, Ins1)),
            case (al_truthy(xa_be_x64_i32_fits(Sum_1)) andalso (not ((Base =:= 5) andalso (Sum_1 < 0)))) of
                true -> [Op1, R, Base, Sum_1];
                false -> nil
            end;
            false -> case ((Op1 =:= 148) andalso (al_nth(1, Ins1) =:= R) andalso (al_nth(4, Ins1) =:= 0)) of
                true -> B2 = al_nth(2, Ins1),
                I2 = al_nth(3, Ins1),
                Sum_2 = (Disp + al_nth(5, Ins1)),
                case (not al_truthy(xa_be_x64_i32_fits(Sum_2))) of
                    true -> nil;
                    false -> case ((I2 =:= R) andalso
                        (not (B2 =:= R)) andalso
                        (not ((Base band 7) =:= 4)) andalso
                        (not (((B2 =:= 5) orelse (Base =:= 5)) andalso (Sum_2 < 0)))) of
                        true -> [148, R, B2, Base, 0, Sum_2];
                        false -> case ((B2 =:= R) andalso
                            (not (I2 =:= R)) andalso
                            (not ((I2 band 7) =:= 4)) andalso
                            (not (((Base =:= 5) orelse (I2 =:= 5)) andalso (Sum_2 < 0)))) of
                            true -> [148, R, Base, I2, 0, Sum_2];
                            false -> nil
                        end
                    end
                end;
                false -> nil
            end
        end
    end.

%% Retarget an address calculation copied back to its base when the next instruction kills the temporary.
xa_be_x64_peep_fold_lea_copy(Ins, Rest) ->
    Mv = al_car(Rest),
    Tmp = al_nth(1, Ins),
    Base = al_nth(2, Ins),
    case ((al_car(Mv) =:= 1) andalso
        (al_nth(1, Mv) =:= Base) andalso
        (al_nth(2, Mv) =:= Tmp) andalso
        (not (Base =:= Tmp)) andalso
        (not ((Base =:= 4) orelse (Base =:= 5) orelse (Tmp =:= 4) orelse (Tmp =:= 5))) andalso
        al_pairp(al_cdr(Rest))) of
        true ->
            Kill = al_car(al_cdr(Rest)),
            KOp = al_car(Kill),
            case (((KOp =:= 1) orelse (KOp =:= 4) orelse (KOp =:= 14)) andalso
                (al_nth(1, Kill) =:= Tmp) andalso
                ((KOp =:= 4) orelse (not (al_nth(2, Kill) =:= Tmp)))) of
                true -> [14, Base, Base, al_nth(3, Ins)];
                false -> nil
            end;
        false -> nil
    end.

%% Intersect two alists keyed by integer, keeping only exact `(k . v)` pairs equal in both (`copy-m`/`slot-m`/`const-m`).
xa_be_x64_peep_al_isect(A1, A2, Acc) ->
    case ((A1 =:= nil orelse A1 =:= []) orelse (A2 =:= nil orelse A2 =:= [])) of
        true -> Acc;
        false ->
            P = al_car(A1),
            Hit = xa_be_x64_peep_al_get(al_car(P), A2),
            case ((not (Hit =:= nil orelse Hit =:= [])) andalso (Hit =:= al_cdr(P))) of
                true -> xa_be_x64_peep_al_isect(al_cdr(A1), A2, al_cons(P, Acc));
                false -> xa_be_x64_peep_al_isect(al_cdr(A1), A2, Acc)
            end
    end.

%% Intersect two `copy-m` alists, keeping only exact `(dst . src)` register equalities present in both.
xa_be_x64_peep_copy_isect(Cm1, Cm2, Acc) ->
    xa_be_x64_peep_al_isect(Cm1, Cm2, Acc).

%% Extract the back-edge map from a bare map/nil or the peephole configuration vector.
xa_be_x64_peep_cfg_bm(Cfg) ->
    case (is_tuple(Cfg) andalso element(1, Cfg) =:= al_vec) of
        true -> al_at(Cfg, 0);
        false -> Cfg
    end.

%% Record `(list copy-m slot-m const-m)` along a forward local edge to `tgt` into `edge-cm` (intersecting on join).
xa_be_x64_peep_record_edge_ex(Tgt, CopyM, SlotM, ConstM, BackM, EdgeCm) ->
    Bm = xa_be_x64_peep_cfg_bm(BackM),
    case ((Bm =:= nil orelse Bm =:= []) orelse
        (not al_truthy(xa_be_x64_peep_local_lbl_p(Tgt))) orelse
        maps:is_key(Tgt, Bm)) of
        true -> EdgeCm;
        false ->
            Prev = maps:get(Tgt, EdgeCm, nil),
            case (Prev =:= nil orelse Prev =:= []) of
                true -> al_put(EdgeCm, Tgt, [CopyM, SlotM, ConstM]);
                false -> case (al_null(al_car(Prev)) andalso al_null(al_car(al_cdr(Prev))) andalso al_null(al_nth(2, Prev))) of
                    true -> EdgeCm;
                    false -> al_put(EdgeCm, Tgt, [
    xa_be_x64_peep_al_isect(al_car(Prev), CopyM, nil),
    xa_be_x64_peep_al_isect(al_car(al_cdr(Prev)), SlotM, nil),
    xa_be_x64_peep_al_isect(al_nth(2, Prev), ConstM, nil)
])
                end
            end
    end.

%% Backwards-compatible forward-edge recorder carrying `copy-m` only.
xa_be_x64_peep_record_edge(Tgt, CopyM, BackM, EdgeCm) ->
    xa_be_x64_peep_record_edge_ex(Tgt, CopyM, nil, nil, BackM, EdgeCm).

%% Return true if key `r` is bound in constant-reg alist `al`.
xa_be_x64_peep_al_has_const_p(R, Al) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Al)) =:= R) of
            true -> true;
            false -> xa_be_x64_peep_al_has_const_p(R, al_cdr(Al))
        end
    end.

%% Tail-recursively filter constant-reg binding `r` from `const-m`.
xa_be_x64_peep_al_del_const_loop(R, Al, Acc) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> Acc;
        false ->
            P = al_car(Al),
            xa_be_x64_peep_al_del_const_loop(
                R,
                al_cdr(Al),
                case (al_car(P) =:= R) of
                    true -> Acc;
                    false -> al_cons(P, Acc)
                end
            )
    end.

%% Return a GPR in `const-m` (excluding `rsp`/`rbp`/`forbid`) already holding `imm`, or -1.
% local
xa_be_x64_peep_find_const_reg(Imm, ConstM, Forbid) ->
    case (ConstM =:= nil orelse ConstM =:= []) of
        true -> -1;
        false -> case al_truthy(begin
            R = al_car(al_car(ConstM)),
            ((R >= 0) andalso
                (not (R =:= 4)) andalso
                (not (R =:= 5)) andalso
                (not (R =:= Forbid)) andalso
                (al_cdr(al_car(ConstM)) =:= Imm))
        end) of
            true -> al_car(al_car(ConstM));
            false -> xa_be_x64_peep_find_const_reg(Imm, al_cdr(ConstM), Forbid)
        end
    end.

%% Swap condition code `cc` for reversed operand order (`cmp b, a` -> `cmp a, b`), or nil if unswappable.
% local
xa_be_x64_peep_swap_cc(Cc) ->
    case (Cc =:= "e") of
        true -> "e";
        false -> case (Cc =:= "ne") of
            true -> "ne";
            false -> case (Cc =:= "l") of
                true -> "g";
                false -> case (Cc =:= "g") of
                    true -> "l";
                    false -> case (Cc =:= "le") of
                        true -> "ge";
                        false -> case (Cc =:= "ge") of
                            true -> "le";
                            false -> case (Cc =:= "b") of
                                true -> "a";
                                false -> case (Cc =:= "a") of
                                    true -> "b";
                                    false -> case (Cc =:= "be") of
                                        true -> "ae";
                                        false -> case (Cc =:= "ae") of
                                            true -> "be";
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

%% Rewrite swapped `(22 a b)` when `last-flags` is `('cmp-rr b a)` and next op is `setcc`/`jcc` with dead post-flags; else nil.
% local
xa_be_x64_peep_try_swap_cmp(A, B, R1, RefM, LastFlags) ->
    case (not ((not (LastFlags =:= nil orelse LastFlags =:= [])) andalso
        (al_car(LastFlags) =:= 'cmp-rr') andalso
        (al_nth(1, LastFlags) =:= B) andalso
        (al_nth(2, LastFlags) =:= A) andalso
        (is_list(R1) andalso R1 =/= []))) of
        true -> nil;
        false ->
            Nx = al_car(R1),
            Nop = al_car(Nx),
            Scc = case ((Nop =:= 140) orelse (Nop =:= 5) orelse (Nop =:= 6)) of
                true -> xa_be_x64_peep_swap_cc(al_nth(1, Nx));
                false -> nil
            end,
            case (Scc =:= nil orelse Scc =:= []) of
                true -> nil;
                false -> case ((Nop =:= 140) andalso al_truthy(xa_be_x64_peep_flags_dead_next_p(al_cdr(R1), al_cdr(RefM), 8))) of
                    true -> al_cons([140, Scc, al_nth(2, Nx)], al_cdr(R1));
                    false -> case (((Nop =:= 5) orelse (Nop =:= 6)) andalso
                        al_truthy(xa_be_x64_peep_flags_dead_next_p(al_cdr(R1), al_cdr(RefM), 8)) andalso
                        maps:is_key(al_nth(2, Nx), al_cdr(RefM))) of
                        true -> al_cons([Nop, Scc, al_nth(2, Nx)], al_cdr(R1));
                        false -> nil
                    end
                end
            end
    end.

%% Remove any constant-reg binding for `r` from `const-m` (zero-alloc when absent).
xa_be_x64_peep_al_del_const(R, Al, Acc) ->
    case ((Acc =:= nil orelse Acc =:= []) andalso (not al_truthy(xa_be_x64_peep_al_has_const_p(R, Al)))) of
        true -> Al;
        false -> xa_be_x64_peep_al_del_const_loop(R, Al, Acc)
    end.

%% Return true for single-value AIR runtime helpers guaranteed to return with `gs:[224] == 0`.
xa_be_x64_peep_rt_sv_p(Lbl) ->
    case is_list(Lbl) of
        true ->
            case (al_len(Lbl) >= 6) of
                true ->
                    case (al_at(Lbl, 0) =:= 114) of
                        true ->
                            case (al_at(Lbl, 1) =:= 116) of
                                true ->
                                    case (al_at(Lbl, 2) =:= 95) of
                                        true ->
                                            case al_at(Lbl, 3) of
                                                97 -> ((Lbl =:= "rt_add2") orelse (Lbl =:= "rt_add2_fold"));
                                                98 -> ((Lbl =:= "rt_b_vec_ref") orelse
                                                    (Lbl =:= "rt_b_at") orelse
                                                    (Lbl =:= "rt_b_cons") orelse
                                                    (Lbl =:= "rt_b_equal") orelse
                                                    (Lbl =:= "rt_b_bytes_skip_ws") orelse
                                                    (Lbl =:= "rt_b_bytes_find_html_special") orelse
                                                    (Lbl =:= "rt_b_bytes_scan_atom") orelse
                                                    (Lbl =:= "rt_b_bytes_find_byte") orelse
                                                    (Lbl =:= "rt_b_map_get") orelse
                                                    (Lbl =:= "rt_b_map_put") orelse
                                                    (Lbl =:= "rt_b_map_get_id_sub") orelse
                                                    (Lbl =:= "rt_b_map_get_sym_raw") orelse
                                                    (Lbl =:= "rt_b_map_has_sym_raw") orelse
                                                    (Lbl =:= "rt_b_map_get_str_sub") orelse
                                                    (Lbl =:= "rt_b_reverse") orelse
                                                    (Lbl =:= "rt_b_substring"));
                                                99 -> (Lbl =:= "rt_cmp");
                                                100 -> (Lbl =:= "rt_div2");
                                                101 -> (Lbl =:= "rt_equal_bool");
                                                102 -> (Lbl =:= "rt_fbip_reverse");
                                                109 -> ((Lbl =:= "rt_mul2") orelse (Lbl =:= "rt_mod2") orelse (Lbl =:= "rt_mul2_fold"));
                                                110 -> (Lbl =:= "rt_neg");
                                                115 -> ((Lbl =:= "rt_sub2") orelse
                                                    (Lbl =:= "rt_str_append2") orelse
                                                    (Lbl =:= "rt_sub2_fold") orelse
                                                    (Lbl =:= "rt_str_range_to_sym") orelse
                                                    (Lbl =:= "rt_str_range_to_str"));
                                                _ -> nil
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

%% Fold `(148 r base idx sc disp)` (`lea-sib`) + following load `(2/38/135 r r disp2)` into one direct SIB load.
xa_be_x64_peep_fold_leasib_load(Ins, Ins1) ->
    R = al_nth(1, Ins),
    Base = al_nth(2, Ins),
    Idx = al_nth(3, Ins),
    Sc = al_nth(4, Ins),
    Op1 = al_car(Ins1),
    Sop = case ((Op1 =:= 2) andalso (Sc =:= 3)) of
        true -> 44;
        false -> case ((Op1 =:= 2) andalso (Sc =:= 0)) of
            true -> 187;
            false -> case ((Op1 =:= 135) andalso (Sc =:= 2)) of
                true -> 42;
                false -> case ((Op1 =:= 135) andalso (Sc =:= 0)) of
                    true -> 247;
                    false -> case ((Op1 =:= 261) andalso (Sc =:= 2)) of
                        true -> 120;
                        false -> case ((Op1 =:= 245) andalso (Sc =:= 0)) of
                            true -> 246;
                            false -> case ((Op1 =:= 38) andalso (Sc =:= 0)) of
                                true -> 40;
                                false -> 0
                            end
                        end
                    end
                end
            end
        end
    end,
    case ((not (Sop =:= 0)) andalso
        (al_nth(1, Ins1) =:= R) andalso
        (al_nth(2, Ins1) =:= R) andalso
        al_truthy(xa_be_x64_sib_regs_ok_p(Base, Idx))) of
        true ->
            Sum = (al_nth(5, Ins) + al_nth(3, Ins1)),
            case (al_truthy(xa_be_x64_i32_fits(Sum)) andalso
                (not (((Base =:= 5) orelse (Idx =:= 5)) andalso (Sum < 0)))) of
                true ->
                    case (Sum =:= 0) of
                        true -> [Sop, R, Base, Idx];
                        false -> [Sop, R, Base, Idx, Sum]
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Return true when `(1 d s)` immediately precedes `(7 tgt)`, `(8 tgt)`, or `(0 tgt)` (past markers) whose
%% precomputed `pred-m` entry relies on that copy edge (including post-`subst-ins` `copy-root` sources), so
%% rewriting `(1 d s)` to `(4 d sc)` would break R1 copy tracking.
% local
% -spec xa_be_x64_peep_pred_copy_p(integer(), integer(), any(), any(), any()) -> any().
xa_be_x64_peep_pred_copy_p(D, S, Xs, CopyM, BackM) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse
        (not (is_tuple(BackM) andalso element(1, BackM) =:= al_vec)) orelse
        (al_len(BackM) =< 1)) of
        true -> nil;
        false -> case al_truthy(begin
            Op = al_car(al_car(Xs)),
            ((Op =:= 51) orelse (Op =:= 191))
        end) of
            true -> xa_be_x64_peep_pred_copy_p(D, S, al_cdr(Xs), CopyM, BackM);
            false -> Ins = al_car(Xs),
            Op_1 = al_car(Ins),
            Pm = al_at(BackM, 1),
            case (not (Pm =:= nil orelse Pm =:= [])) of
                true ->
                    case ((Op_1 =:= 7) orelse (Op_1 =:= 8) orelse (Op_1 =:= 0)) of
                        true ->
                            begin
                                Fact = maps:get(al_car(al_cdr(Ins)), Pm, nil),
                                case (is_list(Fact) andalso Fact =/= []) of
                                    true ->
                                        case (al_car(Fact) =:= copy) of
                                            true ->
                                                begin
                                                    Fd = al_car(al_cdr(Fact)),
                                                    Fs = al_cdr(al_cdr(Fact)),
                                                    (((Fd =:= D) andalso ((Fs =:= S) orelse (xa_be_x64_peep_copy_root(Fs, CopyM, 4) =:= S))) orelse
                                                        ((Op_1 =:= 0) andalso
                                                            (Fs =:= D) andalso
                                                            ((Fd =:= S) orelse (xa_be_x64_peep_copy_root(Fd, CopyM, 4) =:= S))))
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
        end
    end.

%% Return true when register `d` feeds a nearby fixnum tag guard (`or`/`test`/`and` with 7) before being
%% overwritten or crossing control flow, so `(1 d s)` keeps its copy link for R1 verification.
% local
% -spec xa_be_x64_peep_feeds_fx_guard_p(integer(), any(), integer()) -> any().
xa_be_x64_peep_feeds_fx_guard_p(D, Xs, Fuel) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 25) andalso ((al_nth(1, Ins) =:= D) orelse (al_nth(2, Ins) =:= D))) of
                true -> true;
                false -> case (((Op =:= 13) orelse (Op =:= 31)) andalso (al_nth(1, Ins) =:= D) andalso (al_nth(2, Ins) =:= 7)) of
                    true -> true;
                    false -> case ((Op =:= 0) orelse
                        (Op =:= 5) orelse
                        (Op =:= 6) orelse
                        (Op =:= 7) orelse
                        (Op =:= 8) orelse
                        (Op =:= 9) orelse
                        (Op =:= 21) orelse
                        (Op =:= 75) orelse
                        (Op =:= 186)) of
                        true -> nil;
                        false -> case al_truthy(xa_be_x64_peep_overwrites_gpr_p(Ins, D)) of
                            true -> nil;
                            false -> xa_be_x64_peep_feeds_fx_guard_p(D, al_cdr(Xs), al_wrap((Fuel - 1)))
                        end
                    end
                end
            end
    end.

%% Forward streaming x86-64 peephole with constant-reg propagation (`const-m`), copy propagation (including
%% exact intersection across forward-only local CFG edges via `back-m`/`edge-cm`), redundant cmp/test/mov/reload/store
%% elimination, 3-op mov+add/lea+add -> lea/lea-sib, lea-sib+load -> SIB load, lea-rip+mov-rm -> mov-rrip, and branch cleanup.
%% True when `r11` was just loaded from a positive caller-stack slot `[rbp + >=16]` within the last `steps` emitted ops
%% AND the private spill slot `[rbp + off]` has >= 2 loads in `rem` (so the store stays alive and `r11` must stay dead
%% after the store for Wave 4A-3 spilled-home verification, while single-use slots still promote cleanly to `r11`).
% local
xa_be_x64_peep_slot_multi_load_p(Xs, Off, Cnt) ->
    case (Cnt >= 2) of
        true -> true;
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> nil;
            false -> X = al_car(Xs),
            Op = al_car(X),
            case ((Op =:= 2) andalso (al_nth(2, X) =:= 5) andalso (al_nth(3, X) =:= Off)) of
                true -> xa_be_x64_peep_slot_multi_load_p(al_cdr(Xs), Off, al_wrap((Cnt + 1)));
                false -> xa_be_x64_peep_slot_multi_load_p(al_cdr(Xs), Off, Cnt)
            end
        end
    end.

% local
xa_be_x64_peep_stk_r11_p(Xs, Steps, Rem, Off) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Steps =< 0)) of
        true -> nil;
        false -> X = al_car(Xs),
        Op = al_car(X),
        case (Op =:= 50) of
            true -> xa_be_x64_peep_stk_r11_p(al_cdr(Xs), Steps, Rem, Off);
            false -> case (((Op =:= 2) orelse (Op =:= 38) orelse (Op =:= 135)) andalso
                (al_nth(1, X) =:= 11) andalso
                (al_nth(2, X) =:= 5) andalso
                is_number(al_nth(3, X)) andalso
                (al_nth(3, X) >= 16)) of
                true -> xa_be_x64_peep_slot_multi_load_p(Rem, Off, 0);
                false -> case ((Op =:= 0) orelse (Op =:= 5) orelse (Op =:= 6) orelse (Op =:= 7) orelse (Op =:= 8)) of
                    true -> nil;
                    false -> xa_be_x64_peep_stk_r11_p(al_cdr(Xs), al_wrap((Steps - 1)), Rem, Off)
                end
            end
        end
    end.

xa_be_x64_peep_run_ex(Xs, RefM, SafeSlotMin, HasJtblP, CopyM, AndM, SlotM, ConstM, LastFlags, BackM, EdgeCm, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins0 = al_car(Xs),
            Ins = xa_be_x64_peep_subst_ins(Ins0, CopyM),
            R1 = al_cdr(Xs),
            Op = al_car(Ins),
            case Op of
                0 -> xa_be_x64_peep_arm_0(
                    Ins,
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    SlotM,
                    ConstM,
                    LastFlags,
                    BackM,
                    EdgeCm,
                    Acc
                );
                AlCase_1 when AlCase_1 =:= 51; AlCase_1 =:= 191 -> xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    SlotM,
                    ConstM,
                    LastFlags,
                    BackM,
                    EdgeCm,
                    al_cons(Ins, Acc)
                );
                1 -> xa_be_x64_peep_arm_1(
                    Ins,
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    SlotM,
                    ConstM,
                    LastFlags,
                    BackM,
                    EdgeCm,
                    Acc
                );
                2 -> xa_be_x64_peep_arm_2(
                    Ins,
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    SlotM,
                    ConstM,
                    LastFlags,
                    BackM,
                    EdgeCm,
                    Acc
                );
                _ -> xa_be_x64_peep_run_ex_tail(
                    Ins,
                    Op,
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    SlotM,
                    ConstM,
                    LastFlags,
                    BackM,
                    EdgeCm,
                    Acc
                )
            end
    end.

%% Dispatch remaining (less-common) opcode arms of `xa-be-x64-peep-run-ex` to keep the main dispatcher under 150 LOC.
xa_be_x64_peep_run_ex_tail(Ins, Op, R1, RefM, SafeSlotMin, HasJtblP, CopyM, AndM, SlotM, ConstM, LastFlags, BackM, EdgeCm, Acc) ->
    case Op of
        3 -> Base = al_car(al_cdr(Ins)),
        Off = al_nth(2, Ins),
        R = al_nth(3, Ins),
        case (not (Base =:= 5)) of
            true -> Rc = case (ConstM =:= nil orelse ConstM =:= []) of
                true -> nil;
                false -> xa_be_x64_peep_al_get(R, ConstM)
            end,
            Km1 = case (ConstM =:= nil orelse ConstM =:= []) of
                true -> nil;
                false -> xa_be_x64_peep_al_del_const(-1, ConstM, nil)
            end,
            case (is_number(Rc) andalso al_truthy(xa_be_x64_i32_fits(Rc))) of
                true ->
                    xa_be_x64_peep_run_ex(
                        R1,
                        RefM,
                        SafeSlotMin,
                        HasJtblP,
                        CopyM,
                        AndM,
                        SlotM,
                        Km1,
                        LastFlags,
                        BackM,
                        EdgeCm,
                        al_cons([142, Base, Off, Rc], Acc)
                    );
                false ->
                    xa_be_x64_peep_run_ex(
                        R1,
                        RefM,
                        SafeSlotMin,
                        HasJtblP,
                        CopyM,
                        AndM,
                        SlotM,
                        Km1,
                        LastFlags,
                        BackM,
                        EdgeCm,
                        al_cons(Ins, Acc)
                    )
            end;
            false -> case ((Off < 0) andalso (Off >= SafeSlotMin)) of
                true -> Cached = case (SlotM =:= nil orelse SlotM =:= []) of
                    true -> nil;
                    false -> xa_be_x64_peep_al_get(Off, SlotM)
                end,
                case ((not (Cached =:= nil orelse Cached =:= [])) andalso (Cached =:= R)) of
                    true ->
                        xa_be_x64_peep_run_ex(
                            R1,
                            RefM,
                            SafeSlotMin,
                            HasJtblP,
                            CopyM,
                            AndM,
                            SlotM,
                            ConstM,
                            LastFlags,
                            BackM,
                            EdgeCm,
                            Acc
                        );
                    false ->
                        Sm0 = case (SlotM =:= nil orelse SlotM =:= []) of
                            true -> nil;
                            false -> xa_be_x64_peep_al_del_slot_overlap(Off, 8, SlotM, nil)
                        end,
                        Sm1 = case ((R =:= 5) orelse ((R =:= 11) andalso al_truthy(xa_be_x64_peep_stk_r11_p(Acc, 6, R1, Off)))) of
                            true -> Sm0;
                            false -> al_cons(al_cons(Off, R), Sm0)
                        end,
                        xa_be_x64_peep_run_ex(
                            R1,
                            RefM,
                            SafeSlotMin,
                            HasJtblP,
                            CopyM,
                            AndM,
                            Sm1,
                            ConstM,
                            LastFlags,
                            BackM,
                            EdgeCm,
                            al_cons(Ins, Acc)
                        )
                end;
                false -> xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    nil,
                    ConstM,
                    LastFlags,
                    BackM,
                    EdgeCm,
                    al_cons(Ins, Acc)
                )
            end
        end;
        4 -> R_1 = al_car(al_cdr(Ins)),
        Imm = al_nth(2, Ins),
        CurK = case (ConstM =:= nil orelse ConstM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_get(R_1, ConstM)
        end,
        CmovK = case ((R_1 =:= 11) andalso
            (is_list(R1) andalso R1 =/= []) andalso
            (al_car(al_car(R1)) =:= 76) andalso
            (al_nth(3, al_car(R1)) =:= 11) andalso
            (not (ConstM =:= nil orelse ConstM =:= []))) of
            true ->
                Kr = xa_be_x64_peep_find_const_reg(Imm, ConstM, 11),
                case ((Kr >= 0) andalso
                    (not (Kr =:= al_nth(2, al_car(R1)))) andalso
                    al_truthy(xa_be_x64_peep_dead_after_p(11, al_cdr(R1), 8))) of
                    true -> Kr;
                    false -> -1
                end;
            false -> -1
        end,
        case ((not (CurK =:= nil orelse CurK =:= [])) andalso (CurK =:= Imm)) of
            true -> xa_be_x64_peep_run_ex(
                R1,
                RefM,
                SafeSlotMin,
                HasJtblP,
                CopyM,
                AndM,
                SlotM,
                ConstM,
                LastFlags,
                BackM,
                EdgeCm,
                Acc
            );
            false -> case (CmovK >= 0) of
                true -> Cins = al_car(R1),
                xa_be_x64_peep_run_ex(
                    al_cons([76, al_nth(1, Cins), al_nth(2, Cins), CmovK], al_cdr(R1)),
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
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
                    false -> xa_be_x64_peep_al_del_copy(R_1, CopyM, nil)
                end,
                Am1 = case (AndM =:= nil orelse AndM =:= []) of
                    true -> nil;
                    false -> xa_be_x64_peep_al_del_and(R_1, AndM, nil)
                end,
                Sm1_1 = xa_be_x64_peep_al_xfer_slot_reg(R_1, CopyM, SlotM),
                Km0 = case (ConstM =:= nil orelse ConstM =:= []) of
                    true -> nil;
                    false -> xa_be_x64_peep_al_del_const(R_1, ConstM, nil)
                end,
                Km1_1 = case ((R_1 =:= 4) orelse (R_1 =:= 5)) of
                    true -> Km0;
                    false -> al_cons(al_cons(R_1, Imm), Km0)
                end,
                case ((Imm =:= 0) andalso al_truthy(xa_be_x64_peep_flags_dead_next_p(R1, al_cdr(RefM), 8))) of
                    true ->
                        xa_be_x64_peep_run_ex(
                            R1,
                            RefM,
                            SafeSlotMin,
                            HasJtblP,
                            Cm1,
                            Am1,
                            Sm1_1,
                            Km1_1,
                            al_cons(logic, R_1),
                            BackM,
                            EdgeCm,
                            al_cons([163, R_1, R_1], Acc)
                        );
                    false ->
                        xa_be_x64_peep_run_ex(
                            R1,
                            RefM,
                            SafeSlotMin,
                            HasJtblP,
                            Cm1,
                            Am1,
                            Sm1_1,
                            Km1_1,
                            xa_be_x64_peep_flags_on_def(LastFlags, R_1),
                            BackM,
                            EdgeCm,
                            al_cons(Ins, Acc)
                        )
                end
            end
        end;
        5 -> xa_be_x64_peep_arm_5(
            Ins,
            R1,
            RefM,
            SafeSlotMin,
            HasJtblP,
            CopyM,
            AndM,
            SlotM,
            ConstM,
            LastFlags,
            BackM,
            EdgeCm,
            Acc
        );
        6 -> Ecm1 = xa_be_x64_peep_record_edge_ex(al_nth(2, Ins), CopyM, SlotM, ConstM, BackM, EdgeCm),
        xa_be_x64_peep_run_ex(
            R1,
            RefM,
            SafeSlotMin,
            HasJtblP,
            CopyM,
            AndM,
            SlotM,
            ConstM,
            LastFlags,
            BackM,
            Ecm1,
            al_cons(Ins, Acc)
        );
        7 -> case al_truthy(xa_be_x64_peep_leading_lbl_p(R1, al_car(al_cdr(Ins)))) of
            true -> xa_be_x64_peep_run_ex(
                R1,
                RefM,
                SafeSlotMin,
                HasJtblP,
                CopyM,
                AndM,
                SlotM,
                ConstM,
                LastFlags,
                BackM,
                EdgeCm,
                Acc
            );
            false -> case ((is_list(Acc) andalso Acc =/= []) andalso
                (al_car(al_car(Acc)) =:= 5) andalso
                al_truthy(xa_be_x64_peep_local_lbl_p(al_car(al_cdr(Ins)))) andalso
                al_truthy(xa_be_x64_peep_leading_lbl_p(R1, al_nth(2, al_car(Acc))))) of
                true -> Inv = [5, xa_be_x64_invert_cc(al_nth(1, al_car(Acc))), al_car(al_cdr(Ins))],
                Ecm1_1 = xa_be_x64_peep_record_edge_ex(al_car(al_cdr(Ins)), CopyM, SlotM, ConstM, BackM, EdgeCm),
                xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    nil,
                    nil,
                    nil,
                    nil,
                    nil,
                    BackM,
                    Ecm1_1,
                    al_cons(Inv, al_cdr(Acc))
                );
                false -> Ecm1_2 = xa_be_x64_peep_record_edge_ex(al_car(al_cdr(Ins)), CopyM, SlotM, ConstM, BackM, EdgeCm),
                xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    nil,
                    nil,
                    nil,
                    nil,
                    nil,
                    BackM,
                    Ecm1_2,
                    al_cons(Ins, Acc)
                )
            end
        end;
        8 -> Ecm1_3 = xa_be_x64_peep_record_edge_ex(al_car(al_cdr(Ins)), CopyM, SlotM, ConstM, BackM, EdgeCm),
        xa_be_x64_peep_run_ex(
            R1,
            RefM,
            SafeSlotMin,
            HasJtblP,
            nil,
            nil,
            nil,
            nil,
            nil,
            BackM,
            Ecm1_3,
            al_cons(Ins, Acc)
        );
        10 -> R_2 = al_car(al_cdr(Ins)),
        Imm_1 = al_nth(2, Ins),
        case ((not (LastFlags =:= nil orelse LastFlags =:= [])) andalso
            (al_car(LastFlags) =:= 'cmp-ri') andalso
            (al_nth(1, LastFlags) =:= R_2) andalso
            (al_nth(2, LastFlags) =:= Imm_1)) of
            true ->
                xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    SlotM,
                    ConstM,
                    LastFlags,
                    BackM,
                    EdgeCm,
                    Acc
                );
            false ->
                xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    SlotM,
                    ConstM,
                    ['cmp-ri', R_2, Imm_1],
                    BackM,
                    EdgeCm,
                    al_cons(Ins, Acc)
                )
        end;
        13 -> R_3 = al_car(al_cdr(Ins)),
        Imm_2 = al_nth(2, Ins),
        case ((not (LastFlags =:= nil orelse LastFlags =:= [])) andalso
            (al_car(LastFlags) =:= 'test-ri') andalso
            (al_nth(1, LastFlags) =:= R_3) andalso
            (al_nth(2, LastFlags) =:= Imm_2)) of
            true ->
                xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    SlotM,
                    ConstM,
                    LastFlags,
                    BackM,
                    EdgeCm,
                    Acc
                );
            false ->
                xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    SlotM,
                    ConstM,
                    ['test-ri', R_3, Imm_2],
                    BackM,
                    EdgeCm,
                    al_cons(Ins, Acc)
                )
        end;
        22 -> A = al_car(al_cdr(Ins)),
        B = al_nth(2, Ins),
        Bc = case (ConstM =:= nil orelse ConstM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_get(B, ConstM)
        end,
        Sw = case (is_number(Bc) andalso al_truthy(xa_be_x64_i32_fits(Bc))) of
            true -> nil;
            false -> xa_be_x64_peep_try_swap_cmp(A, B, R1, RefM, LastFlags)
        end,
        case (is_number(Bc) andalso al_truthy(xa_be_x64_i32_fits(Bc))) of
            true -> xa_be_x64_peep_run_ex(
                al_cons([10, A, Bc], R1),
                RefM,
                SafeSlotMin,
                HasJtblP,
                CopyM,
                AndM,
                SlotM,
                ConstM,
                LastFlags,
                BackM,
                EdgeCm,
                Acc
            );
            false -> case ((not (LastFlags =:= nil orelse LastFlags =:= [])) andalso
                (al_car(LastFlags) =:= 'cmp-rr') andalso
                (al_nth(1, LastFlags) =:= A) andalso
                (al_nth(2, LastFlags) =:= B)) of
                true -> xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    SlotM,
                    ConstM,
                    LastFlags,
                    BackM,
                    EdgeCm,
                    Acc
                );
                false -> case (not (Sw =:= nil orelse Sw =:= [])) of
                    true -> xa_be_x64_peep_run_ex(
                        al_cons(al_car(Sw), al_cdr(Sw)),
                        RefM,
                        SafeSlotMin,
                        HasJtblP,
                        CopyM,
                        AndM,
                        SlotM,
                        ConstM,
                        LastFlags,
                        BackM,
                        EdgeCm,
                        Acc
                    );
                    false -> xa_be_x64_peep_run_ex(
                        R1,
                        RefM,
                        SafeSlotMin,
                        HasJtblP,
                        CopyM,
                        AndM,
                        SlotM,
                        ConstM,
                        ['cmp-rr', A, B],
                        BackM,
                        EdgeCm,
                        al_cons(Ins, Acc)
                    )
                end
            end
        end;
        28 -> A_1 = al_car(al_cdr(Ins)),
        B_1 = al_nth(2, Ins),
        case ((not (LastFlags =:= nil orelse LastFlags =:= [])) andalso
            (A_1 =:= B_1) andalso
            (al_car(LastFlags) =:= logic) andalso
            (al_cdr(LastFlags) =:= A_1)) of
            true -> xa_be_x64_peep_run_ex(
                R1,
                RefM,
                SafeSlotMin,
                HasJtblP,
                CopyM,
                AndM,
                SlotM,
                ConstM,
                LastFlags,
                BackM,
                EdgeCm,
                Acc
            );
            false -> case ((not (LastFlags =:= nil orelse LastFlags =:= [])) andalso
                (al_car(LastFlags) =:= 'test-rr') andalso
                (((al_nth(1, LastFlags) =:= A_1) andalso (al_nth(2, LastFlags) =:= B_1)) orelse
                    ((al_nth(1, LastFlags) =:= B_1) andalso (al_nth(2, LastFlags) =:= A_1)))) of
                true -> xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    SlotM,
                    ConstM,
                    LastFlags,
                    BackM,
                    EdgeCm,
                    Acc
                );
                false -> xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    SlotM,
                    ConstM,
                    ['test-rr', A_1, B_1],
                    BackM,
                    EdgeCm,
                    al_cons(Ins, Acc)
                )
            end
        end;
        15 -> R_4 = al_car(al_cdr(Ins)),
        Lbl = al_nth(2, Ins),
        Fold = ((is_list(R1) andalso R1 =/= []) andalso
            (al_car(al_car(R1)) =:= 2) andalso
            (al_nth(1, al_car(R1)) =:= R_4) andalso
            (al_nth(2, al_car(R1)) =:= R_4) andalso
            (al_nth(3, al_car(R1)) =:= 0)),
        Cm1_1 = case (CopyM =:= nil orelse CopyM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_copy(R_4, CopyM, nil)
        end,
        Am1_1 = case (AndM =:= nil orelse AndM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_and(R_4, AndM, nil)
        end,
        Sm1_2 = xa_be_x64_peep_al_xfer_slot_reg(R_4, CopyM, SlotM),
        Km1_2 = case (ConstM =:= nil orelse ConstM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_const(R_4, ConstM, nil)
        end,
        Lf1 = xa_be_x64_peep_flags_on_def(LastFlags, R_4),
        xa_be_x64_peep_run_ex(
            case al_truthy(Fold) of
                true -> al_cdr(R1);
                false -> R1
            end,
            RefM,
            SafeSlotMin,
            HasJtblP,
            Cm1_1,
            Am1_1,
            Sm1_2,
            Km1_2,
            Lf1,
            BackM,
            EdgeCm,
            al_cons(case al_truthy(Fold) of
                true -> [16, R_4, Lbl];
                false -> Ins
            end, Acc)
        );
        14 -> xa_be_x64_peep_arm_14(
            Ins,
            R1,
            RefM,
            SafeSlotMin,
            HasJtblP,
            CopyM,
            AndM,
            SlotM,
            ConstM,
            LastFlags,
            BackM,
            EdgeCm,
            Acc
        );
        148 -> Fls = case (is_list(R1) andalso R1 =/= []) of
            true -> xa_be_x64_peep_fold_leasib_load(Ins, al_car(R1));
            false -> nil
        end,
        D = case (Fls =:= nil orelse Fls =:= []) of
            true -> al_car(al_cdr(Ins));
            false -> al_nth(1, Fls)
        end,
        Cm1_2 = case (CopyM =:= nil orelse CopyM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_copy(D, CopyM, nil)
        end,
        Am1_2 = case (AndM =:= nil orelse AndM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_and(D, AndM, nil)
        end,
        Sm1_3 = case ((Fls =:= nil orelse Fls =:= []) andalso ((al_nth(2, Ins) =:= 5) orelse (al_nth(3, Ins) =:= 5))) of
            true -> nil;
            false -> xa_be_x64_peep_al_xfer_slot_reg(D, CopyM, SlotM)
        end,
        Km1_3 = case (ConstM =:= nil orelse ConstM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_const(D, ConstM, nil)
        end,
        Lf1_1 = xa_be_x64_peep_flags_on_def(LastFlags, D),
        xa_be_x64_peep_run_ex(
            case (Fls =:= nil orelse Fls =:= []) of
                true -> R1;
                false -> al_cdr(R1)
            end,
            RefM,
            SafeSlotMin,
            HasJtblP,
            Cm1_2,
            Am1_2,
            Sm1_3,
            Km1_3,
            Lf1_1,
            BackM,
            EdgeCm,
            al_cons(case (Fls =:= nil orelse Fls =:= []) of
                true -> Ins;
                false -> Fls
            end, Acc)
        );
        145 -> xa_be_x64_peep_arm_145(
            Ins,
            R1,
            RefM,
            SafeSlotMin,
            HasJtblP,
            CopyM,
            AndM,
            SlotM,
            ConstM,
            LastFlags,
            BackM,
            EdgeCm,
            Acc
        );
        _ -> xa_be_x64_peep_run_ex_tail_b(
            Ins,
            Op,
            R1,
            RefM,
            SafeSlotMin,
            HasJtblP,
            CopyM,
            AndM,
            SlotM,
            ConstM,
            LastFlags,
            BackM,
            EdgeCm,
            Acc
        )
    end.

%% Sign-extend an integer immediate `v` to sub-64-bit AIR width `wty` ("i8"/"i16"/"i32"), matching `movsx`
%% (normalizes negative `mod` remainders so negative fixnums and BigInts match 2's-complement bit truncation).
xa_be_x64_fold_trunc_imm(V, Wty) ->
    case (Wty =:= "i8") of
        true -> B = al_mod(V, 256),
        U = case (B < 0) of
            true -> (B + 256);
            false -> B
        end,
        case (U >= 128) of
            true -> (U - 256);
            false -> U
        end;
        false -> case (Wty =:= "i16") of
            true -> B_1 = al_mod(V, 65536),
            U_1 = case (B_1 < 0) of
                true -> (B_1 + 65536);
                false -> B_1
            end,
            case (U_1 >= 32768) of
                true -> (U_1 - 65536);
                false -> U_1
            end;
            false -> case (Wty =:= "i32") of
                true -> B_2 = al_mod(V, 4294967296),
                U_2 = case (B_2 < 0) of
                    true -> (B_2 + 4294967296);
                    false -> B_2
                end,
                case (U_2 >= 2147483648) of
                    true -> (U_2 - 4294967296);
                    false -> U_2
                end;
                false -> V
            end
        end
    end.

%% True when `op` is a narrow memory store whose width (8/16/32) is at most `w`, so it only reads the low bits.
% local
xa_be_x64_peep_narrow_store_p(Op, W) ->
    (((Op =:= 39) andalso (W >= 8)) orelse
        ((Op =:= 144) andalso (W >= 16)) orelse
        ((Op =:= 136) andalso (W >= 32))).

%% True when GPR `d` is neither a multi-value return register (rax/rcx/rdx/r8) nor callee-saved/frame/stack reg.
% local
xa_be_x64_peep_dead_at_ret_p(D) ->
    ((not (D =:= 0)) andalso
        (not (D =:= 1)) andalso
        (not (D =:= 2)) andalso
        (not (D =:= 8)) andalso
        (not (D =:= 3)) andalso
        (not (D =:= 4)) andalso
        (not (D =:= 5)) andalso
        (not (D =:= 12)) andalso
        (not (D =:= 13)) andalso
        (not (D =:= 14)) andalso
        (not (D =:= 15))).

%% True when GPR `d` is immediately dead (overwritten without being read, or function returns with d dead) in `xs`.
% local
% -spec xa_be_x64_peep_dead_after_p(any(), any(), integer()) -> any().
xa_be_x64_peep_dead_after_p(D, Xs, Fuel) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= 21) of
                true -> xa_be_x64_peep_dead_at_ret_p(D);
                false -> case (Op =:= 4) of
                    true -> case (al_car(al_cdr(Ins)) =:= D) of
                        true -> true;
                        false -> xa_be_x64_peep_dead_after_p(D, al_cdr(Xs), al_wrap((Fuel - 1)))
                    end;
                    false -> case (((Op =:= 27) orelse (Op =:= 163)) andalso (al_car(al_cdr(Ins)) =:= al_nth(2, Ins))) of
                        true -> case (al_car(al_cdr(Ins)) =:= D) of
                            true -> true;
                            false -> xa_be_x64_peep_dead_after_p(D, al_cdr(Xs), al_wrap((Fuel - 1)))
                        end;
                        false -> case ((Op =:= 1) orelse
                            (Op =:= 2) orelse
                            (Op =:= 14) orelse
                            (Op =:= 38) orelse
                            (Op =:= 135) orelse
                            (Op =:= 143) orelse
                            (Op =:= 245) orelse
                            (Op =:= 261)) of
                            true -> case ((al_car(al_cdr(Ins)) =:= D) andalso (not (al_nth(2, Ins) =:= D))) of
                                true -> true;
                                false -> case (al_nth(2, Ins) =:= D) of
                                    true -> nil;
                                    false -> xa_be_x64_peep_dead_after_p(D, al_cdr(Xs), al_wrap((Fuel - 1)))
                                end
                            end;
                            false -> case ((Op =:= 40) orelse
                                (Op =:= 42) orelse
                                (Op =:= 44) orelse
                                (Op =:= 148) orelse
                                (Op =:= 187) orelse
                                (Op =:= 246) orelse
                                (Op =:= 247)) of
                                true -> case ((al_car(al_cdr(Ins)) =:= D) andalso
                                    (not (al_nth(2, Ins) =:= D)) andalso
                                    (not (al_nth(3, Ins) =:= D))) of
                                    true -> true;
                                    false -> case ((al_nth(2, Ins) =:= D) orelse (al_nth(3, Ins) =:= D)) of
                                        true -> nil;
                                        false -> xa_be_x64_peep_dead_after_p(D, al_cdr(Xs), al_wrap((Fuel - 1)))
                                    end
                                end;
                                false -> case ((Op =:= 10) orelse
                                    (Op =:= 11) orelse
                                    (Op =:= 12) orelse
                                    (Op =:= 13) orelse
                                    (Op =:= 31) orelse
                                    (Op =:= 32) orelse
                                    (Op =:= 33) orelse
                                    (Op =:= 34) orelse
                                    (Op =:= 35) orelse
                                    (Op =:= 36)) of
                                    true -> case ((al_car(al_cdr(Ins)) =:= D) orelse (not is_number(al_nth(2, Ins)))) of
                                        true -> nil;
                                        false -> xa_be_x64_peep_dead_after_p(D, al_cdr(Xs), al_wrap((Fuel - 1)))
                                    end;
                                    false -> case ((Op =:= 39) orelse (Op =:= 136) orelse (Op =:= 144) orelse (Op =:= 3)) of
                                        true -> case ((al_car(al_cdr(Ins)) =:= D) orelse (al_nth(3, Ins) =:= D)) of
                                            true -> nil;
                                            false -> xa_be_x64_peep_dead_after_p(D, al_cdr(Xs), al_wrap((Fuel - 1)))
                                        end;
                                        false -> case (Op =:= 150) of
                                            true -> xa_be_x64_peep_dead_after_p(D, al_cdr(Xs), al_wrap((Fuel - 1)));
                                            false -> case (Op =:= 142) of
                                                true -> case (al_car(al_cdr(Ins)) =:= D) of
                                                    true -> nil;
                                                    false -> xa_be_x64_peep_dead_after_p(D, al_cdr(Xs), al_wrap((Fuel - 1)))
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
            end
    end.

%% Try to eliminate `(189 d s)` + `(1 r d)` (e.g. `tzcnt rsi, rcx; mov rcx, rsi`) by targeting `r` directly and
%% substituting straight-line uses of `d` -> `r` until `d` dies (ret/overwrite) before `r` is modified.
%% Returns the rewritten tail `(cons (list 189 r s) rest')` or nil.
% local
% -spec xa_be_x64_peep_tzcnt_coal(any(), any(), any(), any(), integer(), any()) -> any().
xa_be_x64_peep_tzcnt_coal(D, S, R, Rest, Fuel, Acc) ->
    case ((Rest =:= nil orelse Rest =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false -> Ins = al_car(Rest),
        Op = al_car(Ins),
        case ((Op =:= 21) andalso al_truthy(xa_be_x64_peep_dead_at_ret_p(D))) of
            true -> xa_rev_prepend(al_cons(Ins, Acc), al_cdr(Rest));
            false -> case ((Op =:= 0) orelse
                (Op =:= 5) orelse
                (Op =:= 6) orelse
                (Op =:= 7) orelse
                (Op =:= 8) orelse
                (Op =:= 9) orelse
                (Op =:= 59) orelse
                (Op =:= 60)) of
                true -> nil;
                false -> case ((Op =:= 4) andalso (not (al_car(al_cdr(Ins)) =:= R))) of
                    true -> case (al_car(al_cdr(Ins)) =:= D) of
                        true -> xa_rev_prepend(Acc, Rest);
                        false -> xa_be_x64_peep_tzcnt_coal(D, S, R, al_cdr(Rest), al_wrap((Fuel - 1)), al_cons(Ins, Acc))
                    end;
                    false -> case (((Op =:= 57) orelse (Op =:= 58) orelse (Op =:= 67)) andalso
                        (not (D =:= 1)) andalso
                        (not (R =:= 1)) andalso
                        (not (al_car(al_cdr(Ins)) =:= R)) andalso
                        (not (al_car(al_cdr(Ins)) =:= D))) of
                        true -> xa_be_x64_peep_tzcnt_coal(D, S, R, al_cdr(Rest), al_wrap((Fuel - 1)), al_cons(Ins, Acc));
                        false -> case (((Op =:= 34) orelse (Op =:= 35) orelse (Op =:= 36) orelse (Op =:= 11) orelse (Op =:= 12)) andalso
                            (not (al_car(al_cdr(Ins)) =:= R)) andalso
                            (not (al_car(al_cdr(Ins)) =:= D))) of
                            true -> xa_be_x64_peep_tzcnt_coal(D, S, R, al_cdr(Rest), al_wrap((Fuel - 1)), al_cons(Ins, Acc));
                            false -> case ((Op =:= 1) andalso (not (al_car(al_cdr(Ins)) =:= R)) andalso (not (al_car(al_cdr(Ins)) =:= D))) of
                                true -> S2 = case (al_nth(2, Ins) =:= D) of
                                    true -> R;
                                    false -> al_nth(2, Ins)
                                end,
                                xa_be_x64_peep_tzcnt_coal(
                                    D,
                                    S,
                                    R,
                                    al_cdr(Rest),
                                    al_wrap((Fuel - 1)),
                                    al_cons([1, al_car(al_cdr(Ins)), S2], Acc)
                                );
                                false -> case (((Op =:= 23) orelse (Op =:= 24) orelse (Op =:= 25) orelse (Op =:= 26) orelse (Op =:= 27)) andalso
                                    (not (al_car(al_cdr(Ins)) =:= R)) andalso
                                    (not (al_car(al_cdr(Ins)) =:= D))) of
                                    true -> S2_1 = case (al_nth(2, Ins) =:= D) of
                                        true -> R;
                                        false -> al_nth(2, Ins)
                                    end,
                                    xa_be_x64_peep_tzcnt_coal(
                                        D,
                                        S,
                                        R,
                                        al_cdr(Rest),
                                        al_wrap((Fuel - 1)),
                                        al_cons([Op, al_car(al_cdr(Ins)), S2_1], Acc)
                                    );
                                    false -> case (((Op =:= 188) orelse (Op =:= 45)) andalso
                                        (not (al_nth(1, Ins) =:= D)) andalso
                                        (not (al_nth(2, Ins) =:= D))) of
                                        true -> Sv = case (al_nth(3, Ins) =:= D) of
                                            true -> R;
                                            false -> al_nth(3, Ins)
                                        end,
                                        Nins = case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(Ins))))) of
                                            true -> [Op, al_nth(1, Ins), al_nth(2, Ins), Sv, al_nth(4, Ins)];
                                            false -> [Op, al_nth(1, Ins), al_nth(2, Ins), Sv]
                                        end,
                                        xa_be_x64_peep_tzcnt_coal(D, S, R, al_cdr(Rest), al_wrap((Fuel - 1)), al_cons(Nins, Acc));
                                        false -> case ((Op =:= 148) andalso
                                            (not (al_car(al_cdr(Ins)) =:= R)) andalso
                                            (not (al_car(al_cdr(Ins)) =:= D))) of
                                            true -> B = case (al_nth(2, Ins) =:= D) of
                                                true -> R;
                                                false -> al_nth(2, Ins)
                                            end,
                                            Ix = case (al_nth(3, Ins) =:= D) of
                                                true -> R;
                                                false -> al_nth(3, Ins)
                                            end,
                                            case (Ix =:= 4) of
                                                true -> nil;
                                                false ->
                                                    xa_be_x64_peep_tzcnt_coal(
                                                        D,
                                                        S,
                                                        R,
                                                        al_cdr(Rest),
                                                        al_wrap((Fuel - 1)),
                                                        al_cons([148, al_car(al_cdr(Ins)), B, Ix, al_nth(4, Ins), al_nth(5, Ins)], Acc)
                                                    )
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
        end
    end.

%% `(145 w d s)` arm: drop redundant movsx before narrow stores (or 8-bit `and 255`) by forwarding `s` directly.
xa_be_x64_peep_arm_145(Ins, R1, RefM, SafeSlotMin, HasJtblP, CopyM, AndM, SlotM, ConstM, LastFlags, BackM, EdgeCm, Acc) ->
    W = al_car(al_cdr(Ins)),
    D = al_nth(2, Ins),
    S = al_nth(3, Ins),
    Sk = xa_be_x64_peep_145_skip(W, D, S, R1, Acc, RefM),
    case (not (Sk =:= nil orelse Sk =:= [])) of
        true -> xa_be_x64_peep_run_ex(
            case (Sk =:= drop2) of
                true -> al_cdr(R1);
                false -> R1
            end,
            RefM,
            SafeSlotMin,
            HasJtblP,
            CopyM,
            AndM,
            SlotM,
            ConstM,
            LastFlags,
            BackM,
            EdgeCm,
            Acc
        );
        false -> case ((is_list(R1) andalso R1 =/= []) andalso
            (not (S =:= 4)) andalso
            (not (S =:= 5)) andalso
            al_truthy(xa_be_x64_peep_narrow_store_p(al_car(al_car(R1)), W)) andalso
            (al_nth(3, al_car(R1)) =:= D) andalso
            (not (al_nth(1, al_car(R1)) =:= D))) of
            true -> StIns = al_car(R1),
            Nst = [al_car(StIns), al_nth(1, StIns), al_nth(2, StIns), S],
            case al_truthy(xa_be_x64_peep_dead_after_p(D, al_cdr(R1), 4)) of
                true ->
                    xa_be_x64_peep_run_ex(
                        al_cons(Nst, al_cdr(R1)),
                        RefM,
                        SafeSlotMin,
                        HasJtblP,
                        CopyM,
                        AndM,
                        SlotM,
                        ConstM,
                        LastFlags,
                        BackM,
                        EdgeCm,
                        Acc
                    );
                false ->
                    Cm1 = case (CopyM =:= nil orelse CopyM =:= []) of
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
                    Lf1 = xa_be_x64_peep_flags_on_def(LastFlags, D),
                    xa_be_x64_peep_run_ex(
                        al_cons(Nst, al_cdr(R1)),
                        RefM,
                        SafeSlotMin,
                        HasJtblP,
                        Cm1,
                        Am1,
                        Sm1,
                        Km1,
                        Lf1,
                        BackM,
                        EdgeCm,
                        al_cons(Ins, Acc)
                    )
            end;
            false -> Cm1_1 = case (CopyM =:= nil orelse CopyM =:= []) of
                true -> nil;
                false -> xa_be_x64_peep_al_del_copy(D, CopyM, nil)
            end,
            Am1_1 = case (AndM =:= nil orelse AndM =:= []) of
                true -> nil;
                false -> xa_be_x64_peep_al_del_and(D, AndM, nil)
            end,
            Sm1_1 = xa_be_x64_peep_al_xfer_slot_reg(D, CopyM, SlotM),
            Km1_1 = case (ConstM =:= nil orelse ConstM =:= []) of
                true -> nil;
                false -> xa_be_x64_peep_al_del_const(D, ConstM, nil)
            end,
            Lf1_1 = xa_be_x64_peep_flags_on_def(LastFlags, D),
            xa_be_x64_peep_run_ex(
                R1,
                RefM,
                SafeSlotMin,
                HasJtblP,
                Cm1_1,
                Am1_1,
                Sm1_1,
                Km1_1,
                Lf1_1,
                BackM,
                EdgeCm,
                al_cons(Ins, Acc)
            )
        end
    end.

%% `(189 d s)` arm: coalesce `(189 d s)` + `(1 r d)` into `(189 r s)` when `d` dies before `r` changes.
xa_be_x64_peep_arm_189(Ins, R1, RefM, SafeSlotMin, HasJtblP, CopyM, AndM, SlotM, ConstM, LastFlags, BackM, EdgeCm, Acc) ->
    D = al_car(al_cdr(Ins)),
    S = al_nth(2, Ins),
    Coal = case ((is_list(R1) andalso R1 =/= []) andalso
        (al_car(al_car(R1)) =:= 1) andalso
        (al_nth(2, al_car(R1)) =:= D) andalso
        al_truthy(begin
            R = al_car(al_cdr(al_car(R1))),
            ((not (R =:= D)) andalso (not (R =:= 4)) andalso (not (R =:= 5)))
        end)) of
        true -> xa_be_x64_peep_tzcnt_coal(D, S, al_car(al_cdr(al_car(R1))), al_cdr(R1), 12, nil);
        false -> nil
    end,
    case (not (Coal =:= nil orelse Coal =:= [])) of
        true ->
            R_1 = al_car(al_cdr(al_car(R1))),
            Acc0 = case ((not (D =:= S)) andalso
                (is_list(Acc) andalso Acc =/= []) andalso
                (al_car(al_car(Acc)) =:= 163) andalso
                (al_car(al_cdr(al_car(Acc))) =:= D) andalso
                (al_nth(2, al_car(Acc)) =:= D)) of
                true -> al_cdr(Acc);
                false -> Acc
            end,
            Acc1 = case (R_1 =:= S) of
                true -> Acc0;
                false -> al_cons([163, R_1, R_1], Acc0)
            end,
            Cm1 = case (CopyM =:= nil orelse CopyM =:= []) of
                true -> nil;
                false -> xa_be_x64_peep_al_del_copy(R_1, xa_be_x64_peep_al_del_copy(D, CopyM, nil), nil)
            end,
            Am1 = case (AndM =:= nil orelse AndM =:= []) of
                true -> nil;
                false -> xa_be_x64_peep_al_del_and(R_1, xa_be_x64_peep_al_del_and(D, AndM, nil), nil)
            end,
            Sm1 = case (SlotM =:= nil orelse SlotM =:= []) of
                true -> nil;
                false -> xa_be_x64_peep_al_del_slot_reg(R_1, xa_be_x64_peep_al_del_slot_reg(D, SlotM, nil), nil)
            end,
            Km1 = case (ConstM =:= nil orelse ConstM =:= []) of
                true -> nil;
                false -> xa_be_x64_peep_al_del_const(R_1, xa_be_x64_peep_al_del_const(D, ConstM, nil), nil)
            end,
            xa_be_x64_peep_run_ex(
                Coal,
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
                al_cons([189, R_1, S], Acc1)
            );
        false ->
            Cm1_1 = case (CopyM =:= nil orelse CopyM =:= []) of
                true -> nil;
                false -> xa_be_x64_peep_al_del_copy(D, CopyM, nil)
            end,
            Am1_1 = case (AndM =:= nil orelse AndM =:= []) of
                true -> nil;
                false -> xa_be_x64_peep_al_del_and(D, AndM, nil)
            end,
            Sm1_1 = case (SlotM =:= nil orelse SlotM =:= []) of
                true -> nil;
                false -> xa_be_x64_peep_al_del_slot_reg(D, SlotM, nil)
            end,
            Km1_1 = case (ConstM =:= nil orelse ConstM =:= []) of
                true -> nil;
                false -> xa_be_x64_peep_al_del_const(D, ConstM, nil)
            end,
            xa_be_x64_peep_run_ex(
                R1,
                RefM,
                SafeSlotMin,
                HasJtblP,
                Cm1_1,
                Am1_1,
                Sm1_1,
                Km1_1,
                nil,
                BackM,
                EdgeCm,
                al_cons(Ins, Acc)
            )
    end.

%% Fold `(34 d k)` (`shl d, k`, k in 1..3) + optional `(11 d imm)` / `(14 t d imm)` + optional independent
%% stack reload `(2 tmp 5 off)` + `(148 dst b idx 0 disp2)` into one scaled `lea-sib` `(148 dst b d k disp)`
%% when `d` (and `t`) and flags are dead after the `lea-sib`. Returns `(cons emitted-list rest)` or nil.
% local
xa_be_x64_peep_fold_shl_leasib(Ins, R1, RefM) ->
    D = al_car(al_cdr(Ins)),
    K = al_nth(2, Ins),
    case ((R1 =:= nil orelse R1 =:= []) orelse
        (not is_number(K)) orelse
        (K < 1) orelse
        (K > 3) orelse
        (D =:= 4) orelse
        (D =:= 5)) of
        true -> nil;
        false ->
            Ins1 = al_car(R1),
            Op1 = al_car(Ins1),
            case ((Op1 =:= 148) andalso (al_nth(4, Ins1) =:= 0)) of
                true -> Dst = al_nth(1, Ins1),
                B = al_nth(2, Ins1),
                I = al_nth(3, Ins1),
                Disp = al_nth(5, Ins1),
                Other = case ((I =:= D) andalso (not (B =:= D))) of
                    true -> B;
                    false -> case ((B =:= D) andalso (not (I =:= D))) of
                        true -> I;
                        false -> -1
                    end
                end,
                R2 = al_cdr(R1),
                case ((Other >= 0) andalso
                    (not ((Other =:= 5) andalso (Disp < 0))) andalso
                    ((Dst =:= D) orelse al_truthy(xa_be_x64_peep_dead_after_p(D, R2, 8))) andalso
                    al_truthy(xa_be_x64_peep_flags_dead_next_p(R2, al_cdr(RefM), 16))) of
                    true -> al_cons([[148, Dst, Other, D, K, Disp]], R2);
                    false -> nil
                end;
                false -> case (al_pairp(al_cdr(R1)) andalso
                    (((Op1 =:= 11) andalso (al_car(al_cdr(Ins1)) =:= D)) orelse
                        ((Op1 =:= 14) andalso
                            (al_nth(2, Ins1) =:= D) andalso
                            (not (al_car(al_cdr(Ins1)) =:= 4)) andalso
                            (not (al_car(al_cdr(Ins1)) =:= 5))))) of
                    true -> Treg = al_car(al_cdr(Ins1)),
                    Imm = case (Op1 =:= 11) of
                        true -> al_nth(2, Ins1);
                        false -> al_nth(3, Ins1)
                    end,
                    M1 = al_car(al_cdr(R1)),
                    SkipLd = ((al_car(M1) =:= 2) andalso
                        (al_nth(2, M1) =:= 5) andalso
                        (not (al_car(al_cdr(M1)) =:= D)) andalso
                        (not (al_car(al_cdr(M1)) =:= Treg)) andalso
                        al_pairp(al_cdr(al_cdr(R1))) andalso
                        (al_car(al_car(al_cdr(al_cdr(R1)))) =:= 148)),
                    Ins2 = case al_truthy(SkipLd) of
                        true -> al_car(al_cdr(al_cdr(R1)));
                        false -> M1
                    end,
                    R3 = case al_truthy(SkipLd) of
                        true -> al_cdr(al_cdr(al_cdr(R1)));
                        false -> al_cdr(al_cdr(R1))
                    end,
                    case (not ((al_car(Ins2) =:= 148) andalso (al_nth(4, Ins2) =:= 0))) of
                        true -> nil;
                        false ->
                            Dst_1 = al_nth(1, Ins2),
                            B_1 = al_nth(2, Ins2),
                            I_1 = al_nth(3, Ins2),
                            Sum = (Imm + al_nth(5, Ins2)),
                            Other_1 = case ((I_1 =:= Treg) andalso (not (B_1 =:= Treg)) andalso (not (B_1 =:= D))) of
                                true -> B_1;
                                false -> case ((B_1 =:= Treg) andalso (not (I_1 =:= Treg)) andalso (not (I_1 =:= D))) of
                                    true -> I_1;
                                    false -> -1
                                end
                            end,
                            case ((Other_1 >= 0) andalso
                                al_truthy(xa_be_x64_i32_fits(Sum)) andalso
                                (not ((Other_1 =:= 5) andalso (Sum < 0))) andalso
                                ((not al_truthy(SkipLd)) orelse
                                    ((not (al_car(al_cdr(M1)) =:= Other_1)) andalso (not (al_car(al_cdr(M1)) =:= Dst_1)))) andalso
                                ((Dst_1 =:= D) orelse al_truthy(xa_be_x64_peep_dead_after_p(D, R3, 8))) andalso
                                ((Treg =:= D) orelse
                                    (Dst_1 =:= Treg) orelse
                                    al_truthy(xa_be_x64_peep_dead_after_p(Treg, R3, 8))) andalso
                                al_truthy(xa_be_x64_peep_flags_dead_next_p(R3, al_cdr(RefM), 16))) of
                                true ->
                                    al_cons(case al_truthy(SkipLd) of
    true -> [M1, [148, Dst_1, Other_1, D, K, Sum]];
    false -> [[148, Dst_1, Other_1, D, K, Sum]]
end, R3);
                                false -> nil
                            end
                    end;
                    false -> nil
                end
            end
    end.

%% True when `(31 d 65535)` immediately after `(143 d base disp)` is dead because `d` only feeds a 16-bit/8-bit
%% store `(144/39 sb sd d)` (with `sb != d`) across up to 2 pure address instructions, then `d` and flags are dead.
% local
% -spec xa_be_x64_peep_u16_store_dead_mask_p(any(), any(), any(), integer()) -> any().
xa_be_x64_peep_u16_store_dead_mask_p(D, Xs, RefM, Fuel) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (((Op =:= 144) orelse (Op =:= 39)) andalso
                (al_nth(3, Ins) =:= D) andalso
                (not (al_nth(1, Ins) =:= D))) of
                true -> case al_truthy(xa_be_x64_peep_dead_after_p(D, al_cdr(Xs), 10)) of
                    true ->
                        xa_be_x64_peep_flags_dead_next_p(al_cdr(Xs), al_cdr(RefM), 32);
                    false -> nil
                end;
                false -> case (((Op =:= 14) orelse (Op =:= 148)) andalso
                    (not (al_nth(1, Ins) =:= D)) andalso
                    (not (al_nth(2, Ins) =:= D)) andalso
                    ((Op =:= 14) orelse (not (al_nth(3, Ins) =:= D)))) of
                    true -> xa_be_x64_peep_u16_store_dead_mask_p(D, al_cdr(Xs), RefM, al_wrap((Fuel - 1)));
                    false -> nil
                end
            end
    end.

%% `(24 d s)` sub-rr arm: record `('cmp-rr a s)` flags when `d` was copied from an unmodified peer `a != d`.
% local
xa_be_x64_peep_arm_24(Ins, R1, RefM, SafeSlotMin, HasJtblP, CopyM, AndM, SlotM, ConstM, BackM, EdgeCm, Acc) ->
    D = al_car(al_cdr(Ins)),
    S = al_nth(2, Ins),
    A = case ((CopyM =:= nil orelse CopyM =:= []) orelse (D =:= 4) orelse (D =:= 5)) of
        true -> D;
        false -> xa_be_x64_peep_copy_root(D, CopyM, 4)
    end,
    Lf1 = case ((not (A =:= D)) andalso (not (A =:= 4)) andalso (not (A =:= 5)) andalso (not (S =:= D))) of
        true -> ['cmp-rr', A, S];
        false -> nil
    end,
    Cm1 = case (CopyM =:= nil orelse CopyM =:= []) of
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
        Lf1,
        BackM,
        EdgeCm,
        al_cons(Ins, Acc)
    ).

%% `(143 d base disp)` arm: drop dead `(31 d 65535)` mask when `d` only feeds a 16-bit/8-bit store.
% local
xa_be_x64_peep_arm_143(Ins, R1, RefM, SafeSlotMin, HasJtblP, CopyM, AndM, SlotM, ConstM, LastFlags, BackM, EdgeCm, Acc) ->
    D = al_car(al_cdr(Ins)),
    DropMask = case (not (D =:= 4)) of
        true ->
            case (not (D =:= 5)) of
                true ->
                    case (is_list(R1) andalso R1 =/= []) of
                        true ->
                            case (al_car(al_car(R1)) =:= 31) of
                                true ->
                                    case (al_car(al_cdr(al_car(R1))) =:= D) of
                                        true ->
                                            case (al_nth(2, al_car(R1)) =:= 65535) of
                                                true ->
                                                    xa_be_x64_peep_u16_store_dead_mask_p(D, al_cdr(R1), RefM, 3);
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
    end,
    Cm1 = case (CopyM =:= nil orelse CopyM =:= []) of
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
    Lf1 = xa_be_x64_peep_flags_on_def(LastFlags, D),
    xa_be_x64_peep_run_ex(
        case al_truthy(DropMask) of
            true -> al_cdr(R1);
            false -> R1
        end,
        RefM,
        SafeSlotMin,
        HasJtblP,
        Cm1,
        Am1,
        Sm1,
        Km1,
        Lf1,
        BackM,
        EdgeCm,
        al_cons(Ins, Acc)
    ).

%% `(34 d k)` arm: fold shift + optional add/lea + optional stack reload + scale-0 `lea-sib` into one scaled `lea-sib`.
% local
xa_be_x64_peep_arm_34(Ins, R1, RefM, SafeSlotMin, HasJtblP, CopyM, AndM, SlotM, ConstM, LastFlags, BackM, EdgeCm, Acc) ->
    Fl = xa_be_x64_peep_fold_shl_leasib(Ins, R1, RefM),
    case (not (Fl =:= nil orelse Fl =:= [])) of
        true ->
            xa_be_x64_peep_run_ex(
                xa_append_fast(al_car(Fl), al_cdr(Fl)),
                RefM,
                SafeSlotMin,
                HasJtblP,
                CopyM,
                AndM,
                SlotM,
                ConstM,
                LastFlags,
                BackM,
                EdgeCm,
                Acc
            );
        false ->
            D = al_car(al_cdr(Ins)),
            Cm1 = case (CopyM =:= nil orelse CopyM =:= []) of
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
    end.

%% Continuation of `xa-be-x64-peep-run-ex-tail`: remaining opcode arms.
xa_be_x64_peep_run_ex_tail_b(Ins, Op, R1, RefM, SafeSlotMin, HasJtblP, CopyM, AndM, SlotM, ConstM, LastFlags, BackM, EdgeCm, Acc) ->
    case Op of
        76 -> D = al_nth(2, Ins),
        Cm1 = case (CopyM =:= nil orelse CopyM =:= []) of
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
        Lf1 = xa_be_x64_peep_flags_on_def(LastFlags, D),
        xa_be_x64_peep_run_ex(
            R1,
            RefM,
            SafeSlotMin,
            HasJtblP,
            Cm1,
            Am1,
            Sm1,
            Km1,
            Lf1,
            BackM,
            EdgeCm,
            al_cons(Ins, Acc)
        );
        140 -> D_1 = al_nth(2, Ins),
        Cm1_1 = case (CopyM =:= nil orelse CopyM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_copy(D_1, CopyM, nil)
        end,
        Am1_1 = case (AndM =:= nil orelse AndM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_and(D_1, AndM, nil)
        end,
        Sm1_1 = xa_be_x64_peep_al_xfer_slot_reg(D_1, CopyM, SlotM),
        Km1_1 = case (ConstM =:= nil orelse ConstM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_const(D_1, ConstM, nil)
        end,
        Lf0 = xa_be_x64_peep_flags_on_def(LastFlags, D_1),
        case ((is_list(R1) andalso R1 =/= []) andalso
            (al_car(al_car(R1)) =:= 141) andalso
            (al_nth(1, al_car(R1)) =:= D_1) andalso
            (not (D_1 =:= 4)) andalso
            (not (D_1 =:= 5))) of
            true ->
                xa_be_x64_peep_run_ex(
                    al_cdr(R1),
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    Cm1_1,
                    Am1_1,
                    Sm1_1,
                    Km1_1,
                    [setcc, Lf0, D_1, al_car(al_cdr(Ins))],
                    BackM,
                    EdgeCm,
                    [al_car(R1) | al_cons(Ins, Acc)]
                );
            false ->
                xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    Cm1_1,
                    Am1_1,
                    Sm1_1,
                    Km1_1,
                    Lf0,
                    BackM,
                    EdgeCm,
                    al_cons(Ins, Acc)
                )
        end;
        150 -> Off = al_car(al_cdr(Ins)),
        Imm = al_nth(2, Ins),
        case ((Off =:= 224) andalso (Imm =:= 0)) of
            true -> case (not al_null(xa_be_x64_peep_al_get(-1, ConstM))) of
                true ->
                    xa_be_x64_peep_run_ex(
                        R1,
                        RefM,
                        SafeSlotMin,
                        HasJtblP,
                        CopyM,
                        AndM,
                        SlotM,
                        ConstM,
                        LastFlags,
                        BackM,
                        EdgeCm,
                        Acc
                    );
                false ->
                    xa_be_x64_peep_run_ex(
                        R1,
                        RefM,
                        SafeSlotMin,
                        HasJtblP,
                        CopyM,
                        AndM,
                        SlotM,
                        al_cons(al_cons(-1, true), ConstM),
                        LastFlags,
                        BackM,
                        EdgeCm,
                        al_cons(Ins, Acc)
                    )
            end;
            false -> case ((Off >= 217) andalso (Off =< 231)) of
                true -> Km1_2 = case (ConstM =:= nil orelse ConstM =:= []) of
                    true -> nil;
                    false -> xa_be_x64_peep_al_del_const(-1, ConstM, nil)
                end,
                xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    SlotM,
                    Km1_2,
                    LastFlags,
                    BackM,
                    EdgeCm,
                    al_cons(Ins, Acc)
                );
                false -> xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    SlotM,
                    ConstM,
                    LastFlags,
                    BackM,
                    EdgeCm,
                    al_cons(Ins, Acc)
                )
            end
        end;
        71 -> Off_1 = al_car(al_cdr(Ins)),
        R = al_nth(2, Ins),
        case ((Off_1 =:= 216) andalso
            (R =:= 11) andalso
            (not (ConstM =:= nil orelse ConstM =:= [])) andalso
            (not ((is_list(Acc) andalso Acc =/= []) andalso
                (al_car(al_car(Acc)) =:= 4) andalso
                (al_car(al_cdr(al_car(Acc))) =:= 11))) andalso
            al_truthy(begin
                Kv = xa_be_x64_peep_al_get(11, ConstM),
                (is_number(Kv) andalso (not is_float(Kv)) andalso (Kv >= 2) andalso (Kv =< 8))
            end)) of
            true -> Kv_1 = xa_be_x64_peep_al_get(11, ConstM),
            xa_be_x64_peep_run_ex(
                R1,
                RefM,
                SafeSlotMin,
                HasJtblP,
                CopyM,
                AndM,
                SlotM,
                ConstM,
                LastFlags,
                BackM,
                EdgeCm,
                al_cons([150, 216, Kv_1], Acc)
            );
            false -> case ((Off_1 =:= 224) andalso
                (not (ConstM =:= nil orelse ConstM =:= [])) andalso
                (xa_be_x64_peep_al_get(R, ConstM) =:= 0)) of
                true -> Km1_3 = case (not al_null(xa_be_x64_peep_al_get(-1, ConstM))) of
                    true -> ConstM;
                    false -> al_cons(al_cons(-1, true), ConstM)
                end,
                xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    SlotM,
                    Km1_3,
                    LastFlags,
                    BackM,
                    EdgeCm,
                    al_cons(Ins, Acc)
                );
                false -> case ((Off_1 >= 217) andalso (Off_1 =< 231)) of
                    true -> Km1_4 = case (ConstM =:= nil orelse ConstM =:= []) of
                        true -> nil;
                        false -> xa_be_x64_peep_al_del_const(-1, ConstM, nil)
                    end,
                    xa_be_x64_peep_run_ex(
                        R1,
                        RefM,
                        SafeSlotMin,
                        HasJtblP,
                        CopyM,
                        AndM,
                        SlotM,
                        Km1_4,
                        LastFlags,
                        BackM,
                        EdgeCm,
                        al_cons(Ins, Acc)
                    );
                    false -> xa_be_x64_peep_run_ex(
                        R1,
                        RefM,
                        SafeSlotMin,
                        HasJtblP,
                        CopyM,
                        AndM,
                        SlotM,
                        ConstM,
                        LastFlags,
                        BackM,
                        EdgeCm,
                        al_cons(Ins, Acc)
                    )
                end
            end
        end;
        17 -> Cm1_2 = case (CopyM =:= nil orelse CopyM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_copy(11, CopyM, nil)
        end,
        Am1_2 = case (AndM =:= nil orelse AndM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_and(11, AndM, nil)
        end,
        Sm1_2 = xa_be_x64_peep_al_xfer_slot_reg(11, CopyM, SlotM),
        Km1_5 = case (ConstM =:= nil orelse ConstM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_const(11, ConstM, nil)
        end,
        Lf1_1 = xa_be_x64_peep_flags_on_def(LastFlags, 11),
        xa_be_x64_peep_run_ex(
            R1,
            RefM,
            SafeSlotMin,
            HasJtblP,
            Cm1_2,
            Am1_2,
            Sm1_2,
            Km1_5,
            Lf1_1,
            BackM,
            EdgeCm,
            al_cons(Ins, Acc)
        );
        AlCase_1 when AlCase_1 =:= 79; AlCase_1 =:= 94; AlCase_1 =:= 95; AlCase_1 =:= 97; AlCase_1 =:= 114; AlCase_1 =:= 168; AlCase_1 =:= 196; AlCase_1 =:= 197; AlCase_1 =:= 210 -> xa_be_x64_peep_run_ex(
            R1,
            RefM,
            SafeSlotMin,
            HasJtblP,
            CopyM,
            AndM,
            SlotM,
            ConstM,
            LastFlags,
            BackM,
            EdgeCm,
            al_cons(Ins, Acc)
        );
        AlCase_2 when AlCase_2 =:= 41; AlCase_2 =:= 43; AlCase_2 =:= 45; AlCase_2 =:= 188; AlCase_2 =:= 211; AlCase_2 =:= 248 -> Km1_6 = case (ConstM =:= nil orelse ConstM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_const(-1, ConstM, nil)
        end,
        case ((al_car(al_cdr(Ins)) =:= 5) orelse (al_nth(2, Ins) =:= 5)) of
            true ->
                xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    nil,
                    Km1_6,
                    LastFlags,
                    BackM,
                    EdgeCm,
                    al_cons(Ins, Acc)
                );
            false ->
                xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    SlotM,
                    Km1_6,
                    LastFlags,
                    BackM,
                    EdgeCm,
                    al_cons(Ins, Acc)
                )
        end;
        142 -> Base = al_car(al_cdr(Ins)),
        Off_2 = al_nth(2, Ins),
        case (not (Base =:= 5)) of
            true -> Km1_7 = case (ConstM =:= nil orelse ConstM =:= []) of
                true -> nil;
                false -> xa_be_x64_peep_al_del_const(-1, ConstM, nil)
            end,
            xa_be_x64_peep_run_ex(
                R1,
                RefM,
                SafeSlotMin,
                HasJtblP,
                CopyM,
                AndM,
                SlotM,
                Km1_7,
                LastFlags,
                BackM,
                EdgeCm,
                al_cons(Ins, Acc)
            );
            false -> case ((Off_2 < 0) andalso (Off_2 >= SafeSlotMin)) of
                true -> Sm1_3 = case (SlotM =:= nil orelse SlotM =:= []) of
                    true -> nil;
                    false -> xa_be_x64_peep_al_del_slot_overlap(Off_2, 8, SlotM, nil)
                end,
                xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    Sm1_3,
                    ConstM,
                    LastFlags,
                    BackM,
                    EdgeCm,
                    al_cons(Ins, Acc)
                );
                false -> xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    nil,
                    ConstM,
                    LastFlags,
                    BackM,
                    EdgeCm,
                    al_cons(Ins, Acc)
                )
            end
        end;
        AlCase_3 when AlCase_3 =:= 39; AlCase_3 =:= 136; AlCase_3 =:= 144; AlCase_3 =:= 96; AlCase_3 =:= 98; AlCase_3 =:= 115 -> case (not (al_car(al_cdr(Ins)) =:= 5)) of
            true ->
                Km1_8 = case (ConstM =:= nil orelse ConstM =:= []) of
                    true -> nil;
                    false -> xa_be_x64_peep_al_del_const(-1, ConstM, nil)
                end,
                xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    SlotM,
                    Km1_8,
                    LastFlags,
                    BackM,
                    EdgeCm,
                    al_cons(Ins, Acc)
                );
            false ->
                xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    nil,
                    ConstM,
                    LastFlags,
                    BackM,
                    EdgeCm,
                    al_cons(Ins, Acc)
                )
        end;
        AlCase_4 when AlCase_4 =:= 25; AlCase_4 =:= 26; AlCase_4 =:= 27; AlCase_4 =:= 31; AlCase_4 =:= 32; AlCase_4 =:= 33 -> D_2 = al_car(al_cdr(Ins)),
        Cm1_3 = case (CopyM =:= nil orelse CopyM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_copy(D_2, CopyM, nil)
        end,
        Am1_3 = case (AndM =:= nil orelse AndM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_and(D_2, AndM, nil)
        end,
        Sm1_4 = xa_be_x64_peep_al_xfer_slot_reg(D_2, CopyM, SlotM),
        Zself = ((Op =:= 27) andalso (D_2 =:= al_nth(2, Ins))),
        Km0 = case (ConstM =:= nil orelse ConstM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_const(D_2, ConstM, nil)
        end,
        Km1_9 = case (al_truthy(Zself) andalso (not (D_2 =:= 4)) andalso (not (D_2 =:= 5))) of
            true -> al_cons(al_cons(D_2, 0), Km0);
            false -> Km0
        end,
        xa_be_x64_peep_run_ex(
            R1,
            RefM,
            SafeSlotMin,
            HasJtblP,
            Cm1_3,
            Am1_3,
            Sm1_4,
            Km1_9,
            case al_truthy(xa_peep_nop_p(Ins)) of
                true -> nil;
                false -> al_cons(logic, D_2)
            end,
            BackM,
            EdgeCm,
            al_cons(case al_truthy(Zself) of
                true -> [163, D_2, D_2];
                false -> Ins
            end, Acc)
        );
        AlCase_5 when AlCase_5 =:= 11; AlCase_5 =:= 12 -> xa_be_x64_peep_arm_11_12(
            Ins,
            Op,
            R1,
            RefM,
            SafeSlotMin,
            HasJtblP,
            CopyM,
            AndM,
            SlotM,
            ConstM,
            LastFlags,
            BackM,
            EdgeCm,
            Acc
        );
        143 -> xa_be_x64_peep_arm_143(
            Ins,
            R1,
            RefM,
            SafeSlotMin,
            HasJtblP,
            CopyM,
            AndM,
            SlotM,
            ConstM,
            LastFlags,
            BackM,
            EdgeCm,
            Acc
        );
        AlCase_6 when AlCase_6 =:= 16; AlCase_6 =:= 38; AlCase_6 =:= 40; AlCase_6 =:= 42; AlCase_6 =:= 44; AlCase_6 =:= 187; AlCase_6 =:= 245; AlCase_6 =:= 246; AlCase_6 =:= 247; AlCase_6 =:= 56; AlCase_6 =:= 70; AlCase_6 =:= 80; AlCase_6 =:= 84; AlCase_6 =:= 93; AlCase_6 =:= 120; AlCase_6 =:= 132; AlCase_6 =:= 135; AlCase_6 =:= 141; AlCase_6 =:= 261 -> D_3 = al_car(al_cdr(Ins)),
        Cm1_4 = case (CopyM =:= nil orelse CopyM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_copy(D_3, CopyM, nil)
        end,
        Am1_4 = case (AndM =:= nil orelse AndM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_and(D_3, AndM, nil)
        end,
        Sm1_5 = xa_be_x64_peep_al_xfer_slot_reg(D_3, CopyM, SlotM),
        Km1_10 = case (ConstM =:= nil orelse ConstM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_const(D_3, ConstM, nil)
        end,
        Lf1_2 = xa_be_x64_peep_flags_on_def(LastFlags, D_3),
        xa_be_x64_peep_run_ex(
            R1,
            RefM,
            SafeSlotMin,
            HasJtblP,
            Cm1_4,
            Am1_4,
            Sm1_5,
            Km1_10,
            Lf1_2,
            BackM,
            EdgeCm,
            al_cons(Ins, Acc)
        );
        77 -> D_4 = al_car(al_cdr(Ins)),
        S = al_nth(2, Ins),
        Imm_1 = al_nth(3, Ins),
        Sc = case ((not (D_4 =:= 4)) andalso
            (not (D_4 =:= 5)) andalso
            (not (S =:= 4)) andalso
            (not (S =:= 5)) andalso
            (not ((S band 7) =:= 4)) andalso
            al_truthy(xa_be_x64_peep_flags_dead_next_p(R1, al_cdr(RefM), 8))) of
            true -> xa_be_x64_mul_lea_sc(Imm_1);
            false -> 0
        end,
        case (Sc > 0) of
            true ->
                xa_be_x64_peep_run_ex(
                    al_cons([148, D_4, S, S, Sc, 0], R1),
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    SlotM,
                    ConstM,
                    LastFlags,
                    BackM,
                    EdgeCm,
                    Acc
                );
            false ->
                Cm1_5 = case (CopyM =:= nil orelse CopyM =:= []) of
                    true -> nil;
                    false -> xa_be_x64_peep_al_del_copy(D_4, CopyM, nil)
                end,
                Am1_5 = case (AndM =:= nil orelse AndM =:= []) of
                    true -> nil;
                    false -> xa_be_x64_peep_al_del_and(D_4, AndM, nil)
                end,
                Sm1_6 = xa_be_x64_peep_al_xfer_slot_reg(D_4, CopyM, SlotM),
                Km1_11 = case (ConstM =:= nil orelse ConstM =:= []) of
                    true -> nil;
                    false -> xa_be_x64_peep_al_del_const(D_4, ConstM, nil)
                end,
                xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    Cm1_5,
                    Am1_5,
                    Sm1_6,
                    Km1_11,
                    nil,
                    BackM,
                    EdgeCm,
                    al_cons(Ins, Acc)
                )
        end;
        189 -> xa_be_x64_peep_arm_189(
            Ins,
            R1,
            RefM,
            SafeSlotMin,
            HasJtblP,
            CopyM,
            AndM,
            SlotM,
            ConstM,
            LastFlags,
            BackM,
            EdgeCm,
            Acc
        );
        34 -> xa_be_x64_peep_arm_34(
            Ins,
            R1,
            RefM,
            SafeSlotMin,
            HasJtblP,
            CopyM,
            AndM,
            SlotM,
            ConstM,
            LastFlags,
            BackM,
            EdgeCm,
            Acc
        );
        24 -> xa_be_x64_peep_arm_24(
            Ins,
            R1,
            RefM,
            SafeSlotMin,
            HasJtblP,
            CopyM,
            AndM,
            SlotM,
            ConstM,
            BackM,
            EdgeCm,
            Acc
        );
        AlCase_7 when AlCase_7 =:= 23; AlCase_7 =:= 29; AlCase_7 =:= 30; AlCase_7 =:= 35; AlCase_7 =:= 36; AlCase_7 =:= 37; AlCase_7 =:= 57; AlCase_7 =:= 58; AlCase_7 =:= 61; AlCase_7 =:= 62; AlCase_7 =:= 67; AlCase_7 =:= 69; AlCase_7 =:= 78; AlCase_7 =:= 137; AlCase_7 =:= 183; AlCase_7 =:= 138; AlCase_7 =:= 207; AlCase_7 =:= 139; AlCase_7 =:= 163 -> D_5 = al_car(al_cdr(Ins)),
        Cm1_6 = case (CopyM =:= nil orelse CopyM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_copy(D_5, CopyM, nil)
        end,
        Am1_6 = case (AndM =:= nil orelse AndM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_and(D_5, AndM, nil)
        end,
        Sm1_7 = xa_be_x64_peep_al_xfer_slot_reg(D_5, CopyM, SlotM),
        Km0_1 = case (ConstM =:= nil orelse ConstM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_const(D_5, ConstM, nil)
        end,
        Km1_12 = case ((Op =:= 163) andalso
            (D_5 =:= al_nth(2, Ins)) andalso
            (not (D_5 =:= 4)) andalso
            (not (D_5 =:= 5))) of
            true -> al_cons(al_cons(D_5, 0), Km0_1);
            false -> Km0_1
        end,
        xa_be_x64_peep_run_ex(
            R1,
            RefM,
            SafeSlotMin,
            HasJtblP,
            Cm1_6,
            Am1_6,
            Sm1_7,
            Km1_12,
            nil,
            BackM,
            EdgeCm,
            al_cons(Ins, Acc)
        );
        9 -> Tgt = al_car(al_cdr(Ins)),
        SvHit = case xa_be_x64_peep_rt_sv_p(Tgt) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case (is_tuple(BackM) andalso element(1, BackM) =:= al_vec) of
                    true ->
                        case (al_len(BackM) > 3) of
                            true ->
                                begin
                                    Svm = al_at(BackM, 3),
                                    ((not (Svm =:= nil orelse Svm =:= [])) andalso maps:is_key(Tgt, Svm))
                                end;
                            false -> nil
                        end;
                    false -> nil
                end
        end,
        Km1_13 = case al_truthy(SvHit) of
            true -> [[-1 | true]];
            false -> nil
        end,
        xa_be_x64_peep_run_ex(
            R1,
            RefM,
            SafeSlotMin,
            HasJtblP,
            nil,
            nil,
            nil,
            Km1_13,
            nil,
            BackM,
            EdgeCm,
            al_cons(Ins, Acc)
        );
        _ -> xa_be_x64_peep_run_ex(
            R1,
            RefM,
            SafeSlotMin,
            HasJtblP,
            nil,
            nil,
            nil,
            nil,
            nil,
            BackM,
            EdgeCm,
            al_cons(Ins, Acc)
        )
    end.

%% `(0 lbl)` arm: drop unreferenced local labels and refresh alias/const/slot state at join points from edge records.
xa_be_x64_peep_arm_0(Ins, R1, RefM, SafeSlotMin, HasJtblP, CopyM, AndM, SlotM, ConstM, LastFlags, BackM, EdgeCm, Acc) ->
    Lbl = al_car(al_cdr(Ins)),
    FallP = case (is_list(Acc) andalso Acc =/= []) of
        true ->
            begin
                Pop = al_car(al_car(Acc)),
                (not ((Pop =:= 7) orelse (Pop =:= 8) orelse (Pop =:= 21) orelse (Pop =:= 60)))
            end;
        false -> nil
    end,
    Acc1 = xa_be_x64_peep_trim_acc_lbl(Acc, Lbl),
    Bm = xa_be_x64_peep_cfg_bm(BackM),
    case ((not al_truthy(HasJtblP)) andalso
        al_truthy(xa_be_x64_peep_local_lbl_p(Lbl)) andalso
        (not maps:is_key(Lbl, al_car(RefM)))) of
        true -> xa_be_x64_peep_run_ex(
            R1,
            RefM,
            SafeSlotMin,
            HasJtblP,
            CopyM,
            AndM,
            SlotM,
            ConstM,
            LastFlags,
            BackM,
            EdgeCm,
            al_cons(Ins, Acc1)
        );
        false -> case ((not (Bm =:= nil orelse Bm =:= [])) andalso
            (not maps:is_key(Lbl, Bm)) andalso
            al_truthy(xa_be_x64_peep_local_lbl_p(Lbl)) andalso
            maps:is_key(Lbl, EdgeCm)) of
            true -> Ec = maps:get(Lbl, EdgeCm, nil),
            EcCm = al_nth(0, Ec),
            EcSm = al_nth(1, Ec),
            EcKm = al_nth(2, Ec),
            CmIn = case al_truthy(FallP) of
                true -> xa_be_x64_peep_al_isect(CopyM, EcCm, nil);
                false -> EcCm
            end,
            SmIn = case al_truthy(FallP) of
                true -> xa_be_x64_peep_al_isect(SlotM, EcSm, nil);
                false -> EcSm
            end,
            KmIn = case al_truthy(FallP) of
                true -> xa_be_x64_peep_al_isect(ConstM, EcKm, nil);
                false -> EcKm
            end,
            xa_be_x64_peep_run_ex(
                R1,
                RefM,
                SafeSlotMin,
                HasJtblP,
                CmIn,
                nil,
                SmIn,
                KmIn,
                nil,
                BackM,
                EdgeCm,
                al_cons(Ins, Acc1)
            );
            false -> case ((is_tuple(BackM) andalso element(1, BackM) =:= al_vec) andalso
                al_truthy(xa_be_x64_peep_local_lbl_p(Lbl)) andalso
                (not maps:is_key(Lbl, al_at(BackM, 2)))) of
                true -> Fact = maps:get(Lbl, al_at(BackM, 1), nil),
                case (al_truthy(FallP) andalso
                    (is_list(Fact) andalso Fact =/= []) andalso
                    (al_car(Fact) =:= 'cold-clob')) of
                    true ->
                        K = xa_be_x64_peep_kill_mask(al_cdr(Fact), CopyM, SlotM),
                        xa_be_x64_peep_run_ex(
                            R1,
                            RefM,
                            SafeSlotMin,
                            HasJtblP,
                            al_car(K),
                            nil,
                            al_cdr(K),
                            nil,
                            nil,
                            BackM,
                            EdgeCm,
                            al_cons(Ins, Acc1)
                        );
                    false ->
                        Ps = case ((is_list(Fact) andalso Fact =/= []) andalso (al_car(Fact) =:= slot)) of
                            true -> al_cdr(Fact);
                            false -> nil
                        end,
                        SmIn_1 = case ((is_list(Ps) andalso Ps =/= []) andalso
                            (al_car(Ps) >= SafeSlotMin) andalso
                            ((not al_truthy(FallP)) orelse
                                al_truthy(begin
                                    H = xa_be_x64_peep_al_get(al_car(Ps), SlotM),
                                    ((not (H =:= nil orelse H =:= [])) andalso (H =:= al_cdr(Ps)))
                                end))) of
                            true -> [Ps];
                            false -> nil
                        end,
                        Pc = case ((is_list(Fact) andalso Fact =/= []) andalso (al_car(Fact) =:= copy)) of
                            true -> al_cdr(Fact);
                            false -> nil
                        end,
                        CmIn_1 = case ((is_list(Pc) andalso Pc =/= []) andalso
                            ((not al_truthy(FallP)) orelse
                                al_truthy(begin
                                    H1 = xa_be_x64_peep_al_get(al_car(Pc), CopyM),
                                    H2 = xa_be_x64_peep_al_get(al_cdr(Pc), CopyM),
                                    (((not (H1 =:= nil orelse H1 =:= [])) andalso (H1 =:= al_cdr(Pc))) orelse
                                        ((not (H2 =:= nil orelse H2 =:= [])) andalso (H2 =:= al_car(Pc))))
                                end))) of
                            true -> [Pc];
                            false -> nil
                        end,
                        xa_be_x64_peep_run_ex(
                            R1,
                            RefM,
                            SafeSlotMin,
                            HasJtblP,
                            CmIn_1,
                            nil,
                            SmIn_1,
                            nil,
                            nil,
                            BackM,
                            EdgeCm,
                            al_cons(Ins, Acc1)
                        )
                end;
                false -> xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    nil,
                    nil,
                    nil,
                    nil,
                    nil,
                    BackM,
                    EdgeCm,
                    al_cons(Ins, Acc1)
                )
            end
        end
    end.

%% `(1 d s)` mov-rr arm: see earlier commit for full behavior comment.
xa_be_x64_peep_arm_1(Ins, R1, RefM, SafeSlotMin, HasJtblP, CopyM, AndM, SlotM, ConstM, LastFlags, BackM, EdgeCm, Acc) ->
    D = al_car(al_cdr(Ins)),
    S = al_nth(2, Ins),
    Sc = case (ConstM =:= nil orelse ConstM =:= []) of
        true -> nil;
        false -> xa_be_x64_peep_al_get(S, ConstM)
    end,
    Fcl = case ((is_list(R1) andalso R1 =/= []) andalso
        (not (D =:= 4)) andalso
        (not (D =:= 5)) andalso
        (not (D =:= S))) of
        true -> xa_be_x64_peep_fold_lea_load([14, D, S, 0], al_car(R1));
        false -> nil
    end,
    Cs = case (Fcl =:= nil orelse Fcl =:= []) of
        true -> xa_be_x64_peep_try_comm_swap(D, S, R1, RefM);
        false -> nil
    end,
    case (D =:= S) of
        true -> xa_be_x64_peep_run_ex(
            R1,
            RefM,
            SafeSlotMin,
            HasJtblP,
            CopyM,
            AndM,
            SlotM,
            ConstM,
            LastFlags,
            BackM,
            EdgeCm,
            Acc
        );
        false -> case (not (Fcl =:= nil orelse Fcl =:= [])) of
            true -> xa_be_x64_peep_run_ex(
                al_cons(Fcl, al_cdr(R1)),
                RefM,
                SafeSlotMin,
                HasJtblP,
                CopyM,
                AndM,
                SlotM,
                ConstM,
                LastFlags,
                BackM,
                EdgeCm,
                Acc
            );
            false -> case (not (Cs =:= nil orelse Cs =:= [])) of
                true -> xa_be_x64_peep_run_ex(
                    al_cons(Cs, al_cdr(al_cdr(R1))),
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    SlotM,
                    ConstM,
                    LastFlags,
                    BackM,
                    EdgeCm,
                    Acc
                );
                false -> case ((not (D =:= 4)) andalso
                    (not (D =:= 5)) andalso
                    (not (D =:= 11)) andalso
                    (not (S =:= 4)) andalso
                    (not (S =:= 5)) andalso
                    (not (S =:= 11)) andalso
                    (not (D =:= S)) andalso
                    (is_list(R1) andalso R1 =/= []) andalso
                    (al_car(al_car(R1)) =:= 2) andalso
                    (al_car(al_cdr(al_car(R1))) =:= 11) andalso
                    (al_nth(2, al_car(R1)) =:= 5) andalso
                    is_number(al_nth(3, al_car(R1))) andalso
                    (al_nth(3, al_car(R1)) < 0) andalso
                    al_pairp(al_cdr(R1)) andalso
                    al_truthy(begin
                        I2 = al_car(al_cdr(R1)),
                        case ((al_car(I2) =:= 23) orelse
                            (al_car(I2) =:= 25) orelse
                            (al_car(I2) =:= 26) orelse
                            (al_car(I2) =:= 27) orelse
                            (al_car(I2) =:= 37)) of
                            true ->
                                case (al_car(al_cdr(I2)) =:= D) of
                                    true ->
                                        case (al_nth(2, I2) =:= 11) of
                                            true ->
                                                xa_be_x64_peep_dead_after_p(11, al_cdr(al_cdr(R1)), 10);
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end
                    end)) of
                    true -> Ld = al_car(R1),
                    Alu = al_car(al_cdr(R1)),
                    R3 = al_cdr(al_cdr(R1)),
                    xa_be_x64_peep_run_ex(
                        [[2, D, 5, al_nth(3, Ld)] | al_cons([al_car(Alu), D, S], R3)],
                        RefM,
                        SafeSlotMin,
                        HasJtblP,
                        CopyM,
                        AndM,
                        SlotM,
                        ConstM,
                        LastFlags,
                        BackM,
                        EdgeCm,
                        Acc
                    );
                    false -> case ((S =:= 11) andalso
                        (not (D =:= 4)) andalso
                        (not (D =:= 5)) andalso
                        (not (D =:= 11)) andalso
                        (is_list(R1) andalso R1 =/= []) andalso
                        (al_car(al_car(R1)) =:= 33) andalso
                        (al_nth(1, al_car(R1)) =:= D) andalso
                        al_pairp(al_cdr(R1)) andalso
                        (al_car(al_car(al_cdr(R1))) =:= 190) andalso
                        al_truthy(begin
                            Rmw = al_car(al_cdr(R1)),
                            case (al_nth(3, Rmw) =:= D) of
                                true ->
                                    case (not (al_nth(1, Rmw) =:= D)) of
                                        true ->
                                            case (not (al_nth(2, Rmw) =:= D)) of
                                                true ->
                                                    case (not (al_nth(1, Rmw) =:= 11)) of
                                                        true ->
                                                            case (not (al_nth(2, Rmw) =:= 11)) of
                                                                true ->
                                                                    case al_truthy(xa_be_x64_peep_dead_after_p(D, al_cdr(al_cdr(R1)), 6)) of
                                                                        true ->
                                                                            xa_be_x64_peep_dead_after_p(11, al_cdr(al_cdr(R1)), 6);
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
                        true -> XorI = al_car(R1),
                        Rmw_1 = al_car(al_cdr(R1)),
                        Nxor = [33, 11, al_nth(2, XorI)],
                        Nrmw = [190, al_nth(1, Rmw_1), al_nth(2, Rmw_1), 11, al_nth(4, Rmw_1), al_nth(5, Rmw_1)],
                        xa_be_x64_peep_run_ex(
                            [Nxor | al_cons(Nrmw, al_cdr(al_cdr(R1)))],
                            RefM,
                            SafeSlotMin,
                            HasJtblP,
                            CopyM,
                            AndM,
                            SlotM,
                            ConstM,
                            LastFlags,
                            BackM,
                            EdgeCm,
                            Acc
                        );
                        false -> case ((not (D =:= 4)) andalso
                            (not (D =:= 5)) andalso
                            (is_list(R1) andalso R1 =/= []) andalso
                            al_truthy(xa_be_x64_peep_overwrites_gpr_p(al_car(R1), D))) of
                            true -> xa_be_x64_peep_run_ex(
                                R1,
                                RefM,
                                SafeSlotMin,
                                HasJtblP,
                                CopyM,
                                AndM,
                                SlotM,
                                ConstM,
                                LastFlags,
                                BackM,
                                EdgeCm,
                                Acc
                            );
                            false -> case ((is_list(R1) andalso R1 =/= []) andalso
                                (al_car(al_car(R1)) =:= 31) andalso
                                (al_nth(1, al_car(R1)) =:= D)) of
                                true -> Ins1 = al_car(R1),
                                Imm = al_nth(2, Ins1),
                                R2 = al_cdr(R1),
                                CurAnd = case (AndM =:= nil orelse AndM =:= []) of
                                    true -> nil;
                                    false -> xa_be_x64_peep_al_get(D, AndM)
                                end,
                                NextCmpP = case (not (CurAnd =:= nil orelse CurAnd =:= [])) of
                                    true ->
                                        case (al_car(CurAnd) =:= S) of
                                            true ->
                                                case (al_cdr(CurAnd) =:= Imm) of
                                                    true ->
                                                        case (is_list(R2) andalso R2 =/= []) of
                                                            true ->
                                                                begin
                                                                    Op2 = al_car(al_car(R2)),
                                                                    (((Op2 =:= 10) andalso (al_nth(1, al_car(R2)) =:= D)) orelse
                                                                        ((Op2 =:= 22) andalso ((al_nth(1, al_car(R2)) =:= D) orelse (al_nth(2, al_car(R2)) =:= D))))
                                                                end;
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end,
                                case al_truthy(NextCmpP) of
                                    true ->
                                        xa_be_x64_peep_run_ex(
                                            R2,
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
                                        Cm1 = case (CopyM =:= nil orelse CopyM =:= []) of
                                            true -> nil;
                                            false -> xa_be_x64_peep_al_del_copy(D, CopyM, nil)
                                        end,
                                        Am1 = al_cons([D | al_cons(S, Imm)], case (AndM =:= nil orelse AndM =:= []) of
    true -> nil;
    false -> xa_be_x64_peep_al_del_and(D, AndM, nil)
end),
                                        Sm1 = xa_be_x64_peep_al_xfer_slot_reg(D, CopyM, SlotM),
                                        Km1 = case (ConstM =:= nil orelse ConstM =:= []) of
                                            true -> nil;
                                            false -> xa_be_x64_peep_al_del_const(D, ConstM, nil)
                                        end,
                                        xa_be_x64_peep_run_ex(
                                            R2,
                                            RefM,
                                            SafeSlotMin,
                                            HasJtblP,
                                            Cm1,
                                            Am1,
                                            Sm1,
                                            Km1,
                                            al_cons(logic, D),
                                            BackM,
                                            EdgeCm,
                                            [Ins1 | al_cons(Ins, Acc)]
                                        )
                                end;
                                false -> case ((not (CopyM =:= nil orelse CopyM =:= [])) andalso
                                    al_truthy(begin
                                        C1 = xa_be_x64_peep_al_get(D, CopyM),
                                        C2 = xa_be_x64_peep_al_get(S, CopyM),
                                        (((not (C1 =:= nil orelse C1 =:= [])) andalso (C1 =:= S)) orelse
                                            ((not (C2 =:= nil orelse C2 =:= [])) andalso (C2 =:= D)))
                                    end)) of
                                    true -> xa_be_x64_peep_run_ex(
                                        R1,
                                        RefM,
                                        SafeSlotMin,
                                        HasJtblP,
                                        CopyM,
                                        AndM,
                                        SlotM,
                                        ConstM,
                                        LastFlags,
                                        BackM,
                                        EdgeCm,
                                        Acc
                                    );
                                    false -> case ((not (D =:= 4)) andalso
                                        (not (D =:= 5)) andalso
                                        is_number(Sc) andalso
                                        al_truthy(xa_be_x64_i32_fits(Sc)) andalso
                                        (not al_truthy(xa_be_x64_peep_feeds_fx_guard_p(D, R1, 4))) andalso
                                        (not al_truthy(xa_be_x64_peep_pred_copy_p(D, S, R1, CopyM, BackM)))) of
                                        true -> xa_be_x64_peep_run_ex(
                                            al_cons([4, D, Sc], R1),
                                            RefM,
                                            SafeSlotMin,
                                            HasJtblP,
                                            CopyM,
                                            AndM,
                                            SlotM,
                                            ConstM,
                                            LastFlags,
                                            BackM,
                                            EdgeCm,
                                            Acc
                                        );
                                        false -> case ((not (D =:= 4)) andalso
                                            (not (S =:= 4)) andalso
                                            (not (D =:= 5)) andalso
                                            (not (S =:= 5)) andalso
                                            (is_list(R1) andalso R1 =/= []) andalso
                                            ((al_car(al_car(R1)) =:= 11) orelse (al_car(al_car(R1)) =:= 12)) andalso
                                            (al_nth(1, al_car(R1)) =:= D) andalso
                                            al_truthy(begin
                                                Disp = case (al_car(al_car(R1)) =:= 11) of
                                                    true -> al_nth(2, al_car(R1));
                                                    false -> al_wrap((0 - al_nth(2, al_car(R1))))
                                                end,
                                                case al_truthy(xa_be_x64_i32_fits(Disp)) of
                                                    true ->
                                                        xa_be_x64_peep_flags_dead_next_p(al_cdr(R1), al_cdr(RefM), 16);
                                                    false -> nil
                                                end
                                            end)) of
                                            true -> Disp_1 = case (al_car(al_car(R1)) =:= 11) of
                                                true -> al_nth(2, al_car(R1));
                                                false -> al_wrap((0 - al_nth(2, al_car(R1))))
                                            end,
                                            case (Disp_1 =:= 0) of
                                                true ->
                                                    xa_be_x64_peep_run_ex(
                                                        al_cons(Ins, al_cdr(R1)),
                                                        RefM,
                                                        SafeSlotMin,
                                                        HasJtblP,
                                                        CopyM,
                                                        AndM,
                                                        SlotM,
                                                        ConstM,
                                                        LastFlags,
                                                        BackM,
                                                        EdgeCm,
                                                        Acc
                                                    );
                                                false ->
                                                    CmPost = case (CopyM =:= nil orelse CopyM =:= []) of
                                                        true -> nil;
                                                        false -> xa_be_x64_peep_al_del_copy(D, CopyM, nil)
                                                    end,
                                                    xa_be_x64_peep_run_ex(
                                                        al_cons([14, D, S, Disp_1], al_cdr(R1)),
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
                                                    )
                                            end;
                                            false -> case ((not (D =:= 4)) andalso
                                                (not (S =:= 4)) andalso
                                                (not (D =:= 5)) andalso
                                                (not (S =:= 5)) andalso
                                                (is_list(R1) andalso R1 =/= []) andalso
                                                (al_car(al_car(R1)) =:= 23) andalso
                                                (al_nth(1, al_car(R1)) =:= D) andalso
                                                al_truthy(begin
                                                    RawR2 = al_nth(2, al_car(R1)),
                                                    CmD = case (CopyM =:= nil orelse CopyM =:= []) of
                                                        true -> nil;
                                                        false -> xa_be_x64_peep_al_del_copy(D, CopyM, nil)
                                                    end,
                                                    R2_1 = xa_be_x64_peep_copy_root(RawR2, CmD, 4),
                                                    case (not (RawR2 =:= D)) of
                                                        true ->
                                                            case (not (R2_1 =:= D)) of
                                                                true ->
                                                                    case (not (R2_1 =:= 4)) of
                                                                        true ->
                                                                            case (not (R2_1 =:= 5)) of
                                                                                true ->
                                                                                    case ((not ((R2_1 band 7) =:= 4)) orelse (not ((S band 7) =:= 4))) of
                                                                                        true ->
                                                                                            xa_be_x64_peep_flags_dead_next_p(al_cdr(R1), al_cdr(RefM), 8);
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
                                                true -> CmD_1 = case (CopyM =:= nil orelse CopyM =:= []) of
                                                    true -> nil;
                                                    false -> xa_be_x64_peep_al_del_copy(D, CopyM, nil)
                                                end,
                                                R2_2 = xa_be_x64_peep_copy_root(al_nth(2, al_car(R1)), CmD_1, 4),
                                                Swp = ((R2_2 band 7) =:= 4),
                                                Lb = case al_truthy(Swp) of
                                                    true -> R2_2;
                                                    false -> S
                                                end,
                                                Li = case al_truthy(Swp) of
                                                    true -> S;
                                                    false -> R2_2
                                                end,
                                                xa_be_x64_peep_run_ex(
                                                    al_cons([148, D, Lb, Li, 0, 0], al_cdr(R1)),
                                                    RefM,
                                                    SafeSlotMin,
                                                    HasJtblP,
                                                    CopyM,
                                                    AndM,
                                                    SlotM,
                                                    ConstM,
                                                    LastFlags,
                                                    BackM,
                                                    EdgeCm,
                                                    Acc
                                                );
                                                false -> case ((not (D =:= 4)) andalso
                                                    (not (S =:= 4)) andalso
                                                    (not (D =:= 5)) andalso
                                                    (not (S =:= 5)) andalso
                                                    (not ((S band 7) =:= 4)) andalso
                                                    (is_list(R1) andalso R1 =/= []) andalso
                                                    (al_car(al_car(R1)) =:= 34) andalso
                                                    (al_nth(1, al_car(R1)) =:= D) andalso
                                                    (al_nth(2, al_car(R1)) =:= 1) andalso
                                                    al_truthy(xa_be_x64_peep_flags_dead_next_p(al_cdr(R1), al_cdr(RefM), 8))) of
                                                    true -> xa_be_x64_peep_run_ex(
                                                        al_cons([148, D, S, S, 0, 0], al_cdr(R1)),
                                                        RefM,
                                                        SafeSlotMin,
                                                        HasJtblP,
                                                        CopyM,
                                                        AndM,
                                                        SlotM,
                                                        ConstM,
                                                        LastFlags,
                                                        BackM,
                                                        EdgeCm,
                                                        Acc
                                                    );
                                                    false -> Cm0 = case (CopyM =:= nil orelse CopyM =:= []) of
                                                        true -> nil;
                                                        false -> xa_be_x64_peep_al_del_copy(D, CopyM, nil)
                                                    end,
                                                    Cm1_1 = case ((D =:= 4) orelse (D =:= 5) orelse (S =:= 4) orelse (S =:= 5)) of
                                                        true -> Cm0;
                                                        false -> al_cons(al_cons(D, S), Cm0)
                                                    end,
                                                    Am1_1 = case (AndM =:= nil orelse AndM =:= []) of
                                                        true -> nil;
                                                        false -> xa_be_x64_peep_al_del_and(D, AndM, nil)
                                                    end,
                                                    Sm1_1 = xa_be_x64_peep_al_xfer_slot_reg(D, CopyM, SlotM),
                                                    Km1_1 = case (ConstM =:= nil orelse ConstM =:= []) of
                                                        true -> nil;
                                                        false -> xa_be_x64_peep_al_del_const(D, ConstM, nil)
                                                    end,
                                                    Lf1 = xa_be_x64_peep_flags_on_def(LastFlags, D),
                                                    xa_be_x64_peep_run_ex(
                                                        R1,
                                                        RefM,
                                                        SafeSlotMin,
                                                        HasJtblP,
                                                        Cm1_1,
                                                        Am1_1,
                                                        Sm1_1,
                                                        Km1_1,
                                                        Lf1,
                                                        BackM,
                                                        EdgeCm,
                                                        al_cons(Ins, Acc)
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

%% `(2 r base off)` load arm.
xa_be_x64_peep_arm_2(Ins, R1, RefM, SafeSlotMin, HasJtblP, CopyM, AndM, SlotM, ConstM, LastFlags, BackM, EdgeCm, Acc) ->
    R = al_car(al_cdr(Ins)),
    Base = al_nth(2, Ins),
    Off = al_nth(3, Ins),
    SpP = ((Base =:= 5) andalso (Off < 0) andalso (Off >= SafeSlotMin)),
    Cached = case (al_truthy(SpP) andalso (not (SlotM =:= nil orelse SlotM =:= []))) of
        true -> xa_be_x64_peep_al_get(Off, SlotM);
        false -> nil
    end,
    case ((not (Cached =:= nil orelse Cached =:= [])) andalso (Cached =:= R)) of
        true -> xa_be_x64_peep_run_ex(
            R1,
            RefM,
            SafeSlotMin,
            HasJtblP,
            CopyM,
            AndM,
            SlotM,
            ConstM,
            LastFlags,
            BackM,
            EdgeCm,
            Acc
        );
        false -> case (not (Cached =:= nil orelse Cached =:= [])) of
            true -> xa_be_x64_peep_run_ex(
                al_cons([1, R, Cached], R1),
                RefM,
                SafeSlotMin,
                HasJtblP,
                CopyM,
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
                false -> xa_be_x64_peep_al_del_copy(R, CopyM, nil)
            end,
            Am1 = case (AndM =:= nil orelse AndM =:= []) of
                true -> nil;
                false -> xa_be_x64_peep_al_del_and(R, AndM, nil)
            end,
            Sm0 = xa_be_x64_peep_al_xfer_slot_reg(
                R,
                CopyM,
                case (al_truthy(SpP) andalso (not (SlotM =:= nil orelse SlotM =:= []))) of
                    true -> xa_be_x64_peep_al_del_slot_off(Off, SlotM, nil);
                    false -> SlotM
                end
            ),
            Sm1 = case (al_truthy(SpP) andalso (not (R =:= 5))) of
                true -> al_cons(al_cons(Off, R), Sm0);
                false -> Sm0
            end,
            Km1 = case (ConstM =:= nil orelse ConstM =:= []) of
                true -> nil;
                false -> xa_be_x64_peep_al_del_const(R, ConstM, nil)
            end,
            Lf1 = xa_be_x64_peep_flags_on_def(LastFlags, R),
            xa_be_x64_peep_run_ex(
                R1,
                RefM,
                SafeSlotMin,
                HasJtblP,
                Cm1,
                Am1,
                Sm1,
                Km1,
                Lf1,
                BackM,
                EdgeCm,
                al_cons(Ins, Acc)
            )
        end
    end.

%% `(5 cc tgt)` jcc arm.
xa_be_x64_peep_arm_5(Ins, R1, RefM, SafeSlotMin, HasJtblP, CopyM, AndM, SlotM, ConstM, LastFlags, BackM, EdgeCm, Acc) ->
    Cc = al_car(al_cdr(Ins)),
    Tgt = al_nth(2, Ins),
    JtblFnP = case HasJtblP of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case case (is_tuple(BackM) andalso element(1, BackM) =:= al_vec) of
                true ->
                    case (al_len(BackM) > 2) of
                        true ->
                            begin
                                R0 = al_at(BackM, 2),
                                ((not (R0 =:= nil orelse R0 =:= [])) andalso (al_len(R0) > 0))
                            end;
                        false -> nil
                    end;
                false -> nil
            end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    ((is_tuple(BackM) andalso element(1, BackM) =:= al_vec) andalso
                        (al_len(BackM) > 4) andalso
                        (not al_null(al_at(BackM, 4))))
            end
    end,
    StJcc = case ((not al_truthy(JtblFnP)) andalso al_truthy(xa_be_x64_peep_local_lbl_p(Tgt))) of
        true -> xa_be_x64_peep_static_jcc(Cc, LastFlags, ConstM);
        false -> nil
    end,
    case (StJcc =:= 'not-taken') of
        true -> Acc1 = xa_be_x64_peep_trim_dead_cmp(Acc, R1, al_cdr(RefM)),
        xa_be_x64_peep_run_ex(
            R1,
            RefM,
            SafeSlotMin,
            HasJtblP,
            CopyM,
            AndM,
            SlotM,
            ConstM,
            case (Acc1 =:= Acc) of
                true -> LastFlags;
                false -> nil
            end,
            BackM,
            EdgeCm,
            Acc1
        );
        false -> case (StJcc =:= taken) of
            true -> case al_truthy(xa_be_x64_peep_leading_lbl_p(R1, Tgt)) of
                true ->
                    xa_be_x64_peep_run_ex(
                        R1,
                        RefM,
                        SafeSlotMin,
                        HasJtblP,
                        CopyM,
                        AndM,
                        SlotM,
                        ConstM,
                        LastFlags,
                        BackM,
                        EdgeCm,
                        Acc
                    );
                false ->
                    Ecm1 = xa_be_x64_peep_record_edge_ex(Tgt, CopyM, SlotM, ConstM, BackM, EdgeCm),
                    xa_be_x64_peep_run_ex(
                        xa_be_x64_peep_skip_dead_to_lbl(R1),
                        RefM,
                        SafeSlotMin,
                        HasJtblP,
                        nil,
                        nil,
                        nil,
                        nil,
                        nil,
                        BackM,
                        Ecm1,
                        al_cons([7, Tgt], Acc)
                    )
            end;
            false -> R1s = case al_truthy(HasJtblP) of
                true -> R1;
                false -> xa_be_x64_peep_skip_unref_lbls(R1, RefM)
            end,
            case al_truthy(xa_be_x64_peep_leading_lbl_p(R1, Tgt)) of
                true -> xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CopyM,
                    AndM,
                    SlotM,
                    ConstM,
                    LastFlags,
                    BackM,
                    EdgeCm,
                    Acc
                );
                false -> case ((is_list(R1s) andalso R1s =/= []) andalso
                    (al_car(al_car(R1s)) =:= 7) andalso
                    al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, al_car(R1s)))) andalso
                    al_truthy(xa_be_x64_peep_leading_lbl_p(al_cdr(R1s), Tgt))) of
                    true -> Bc = xa_be_x64_peep_branch_consts(Cc, LastFlags, ConstM),
                    TkKm = al_car(Bc),
                    FlKm = al_cdr(Bc),
                    Tgt2 = al_nth(1, al_car(R1s)),
                    Inv = [5, xa_be_x64_invert_cc(Cc), Tgt2],
                    DropInv = xa_be_x64_peep_leading_lbl_p(al_cdr(R1s), Tgt2),
                    Ecm1_1 = case al_truthy(DropInv) of
                        true -> EdgeCm;
                        false -> xa_be_x64_peep_record_edge_ex(Tgt2, CopyM, SlotM, FlKm, BackM, EdgeCm)
                    end,
                    xa_be_x64_peep_run_ex(
                        al_cdr(R1s),
                        RefM,
                        SafeSlotMin,
                        HasJtblP,
                        CopyM,
                        AndM,
                        SlotM,
                        case al_truthy(DropInv) of
                            true -> ConstM;
                            false -> TkKm
                        end,
                        LastFlags,
                        BackM,
                        Ecm1_1,
                        case al_truthy(DropInv) of
                            true -> Acc;
                            false -> al_cons(Inv, Acc)
                        end
                    );
                    false -> Bc_1 = xa_be_x64_peep_branch_consts(Cc, LastFlags, ConstM),
                    TkKm_1 = al_car(Bc_1),
                    FlKm_1 = al_cdr(Bc_1),
                    Ecm1_2 = xa_be_x64_peep_record_edge_ex(Tgt, CopyM, SlotM, TkKm_1, BackM, EdgeCm),
                    xa_be_x64_peep_run_ex(
                        R1,
                        RefM,
                        SafeSlotMin,
                        HasJtblP,
                        CopyM,
                        AndM,
                        SlotM,
                        FlKm_1,
                        LastFlags,
                        BackM,
                        Ecm1_2,
                        al_cons(Ins, Acc)
                    )
                end
            end
        end
    end.

%% `(14 d base disp)` lea-disp arm.
xa_be_x64_peep_arm_14(Ins, R1, RefM, SafeSlotMin, HasJtblP, CopyM, AndM, SlotM, ConstM, LastFlags, BackM, EdgeCm, Acc) ->
    Folded = case (is_list(R1) andalso R1 =/= []) of
        true ->
            case xa_be_x64_peep_fold_lea_copy(Ins, R1) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_be_x64_peep_fold_lea_load(Ins, al_car(R1))
            end;
        false -> nil
    end,
    case (not (Folded =:= nil orelse Folded =:= [])) of
        true -> R = al_nth(1, Folded),
        Cm1 = case (CopyM =:= nil orelse CopyM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_copy(R, CopyM, nil)
        end,
        Am1 = case (AndM =:= nil orelse AndM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_and(R, AndM, nil)
        end,
        FpEsc = ((al_car(Folded) =:= 148) andalso ((al_nth(2, Folded) =:= 5) orelse (al_nth(3, Folded) =:= 5))),
        Sm1 = case al_truthy(FpEsc) of
            true -> nil;
            false -> xa_be_x64_peep_al_xfer_slot_reg(R, CopyM, SlotM)
        end,
        Km1 = case (ConstM =:= nil orelse ConstM =:= []) of
            true -> nil;
            false -> xa_be_x64_peep_al_del_const(R, ConstM, nil)
        end,
        Lf1 = xa_be_x64_peep_flags_on_def(LastFlags, R),
        xa_be_x64_peep_run_ex(
            al_cdr(R1),
            RefM,
            SafeSlotMin,
            HasJtblP,
            Cm1,
            Am1,
            Sm1,
            Km1,
            Lf1,
            BackM,
            EdgeCm,
            al_cons(Folded, Acc)
        );
        false -> case ((is_list(R1) andalso R1 =/= []) andalso
            al_truthy(begin
                D = al_car(al_cdr(Ins)),
                Base = al_nth(2, Ins),
                Ins1 = al_car(R1),
                case (not (D =:= 4)) of
                    true ->
                        case (not (D =:= 5)) of
                            true ->
                                case (not (Base =:= 4)) of
                                    true ->
                                        case (not (Base =:= 5)) of
                                            true ->
                                                case ((al_car(Ins1) =:= 11) orelse (al_car(Ins1) =:= 12)) of
                                                    true ->
                                                        case (al_nth(1, Ins1) =:= D) of
                                                            true ->
                                                                begin
                                                                    Sum = (al_nth(3, Ins) + case (al_car(Ins1) =:= 11) of
                true -> al_nth(2, Ins1);
                false -> al_wrap((0 - al_nth(2, Ins1)))
            end),
                                                                    case al_truthy(xa_be_x64_i32_fits(Sum)) of
                                                                        true ->
                                                                            xa_be_x64_peep_flags_dead_next_p(al_cdr(R1), al_cdr(RefM), 8);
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
                end
            end)) of
            true -> D_1 = al_car(al_cdr(Ins)),
            Base_1 = al_nth(2, Ins),
            Ins1_1 = al_car(R1),
            Sum_1 = (al_nth(3, Ins) + case (al_car(Ins1_1) =:= 11) of
    true -> al_nth(2, Ins1_1);
    false -> al_wrap((0 - al_nth(2, Ins1_1)))
end),
            case ((Sum_1 =:= 0) andalso (D_1 =:= Base_1)) of
                true -> xa_be_x64_peep_run_ex(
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
                false -> case (Sum_1 =:= 0) of
                    true -> CmPost = case (CopyM =:= nil orelse CopyM =:= []) of
                        true -> nil;
                        false -> xa_be_x64_peep_al_del_copy(D_1, CopyM, nil)
                    end,
                    xa_be_x64_peep_run_ex(
                        al_cons([1, D_1, Base_1], al_cdr(R1)),
                        RefM,
                        SafeSlotMin,
                        HasJtblP,
                        CmPost,
                        AndM,
                        SlotM,
                        ConstM,
                        nil,
                        BackM,
                        EdgeCm,
                        Acc
                    );
                    false -> CmPost_1 = case (CopyM =:= nil orelse CopyM =:= []) of
                        true -> nil;
                        false -> xa_be_x64_peep_al_del_copy(D_1, CopyM, nil)
                    end,
                    xa_be_x64_peep_run_ex(
                        al_cons([14, D_1, Base_1, Sum_1], al_cdr(R1)),
                        RefM,
                        SafeSlotMin,
                        HasJtblP,
                        CmPost_1,
                        AndM,
                        SlotM,
                        ConstM,
                        nil,
                        BackM,
                        EdgeCm,
                        Acc
                    )
                end
            end;
            false -> case ((is_list(R1) andalso R1 =/= []) andalso
                (al_car(al_car(R1)) =:= 23) andalso
                (al_nth(1, al_car(R1)) =:= al_car(al_cdr(Ins))) andalso
                al_truthy(begin
                    D_2 = al_car(al_cdr(Ins)),
                    Base_2 = al_nth(2, Ins),
                    RawR2 = al_nth(2, al_car(R1)),
                    CmD = case (CopyM =:= nil orelse CopyM =:= []) of
                        true -> nil;
                        false -> xa_be_x64_peep_al_del_copy(D_2, CopyM, nil)
                    end,
                    R2 = xa_be_x64_peep_copy_root(RawR2, CmD, 4),
                    case (not (D_2 =:= 4)) of
                        true ->
                            case (not (D_2 =:= 5)) of
                                true ->
                                    case (not (Base_2 =:= 4)) of
                                        true ->
                                            case (not (Base_2 =:= 5)) of
                                                true ->
                                                    case (not (RawR2 =:= D_2)) of
                                                        true ->
                                                            case (not (R2 =:= D_2)) of
                                                                true ->
                                                                    case (not (R2 =:= 4)) of
                                                                        true ->
                                                                            case (not (R2 =:= 5)) of
                                                                                true ->
                                                                                    case ((not ((R2 band 7) =:= 4)) orelse (not ((Base_2 band 7) =:= 4))) of
                                                                                        true ->
                                                                                            xa_be_x64_peep_flags_dead_next_p(al_cdr(R1), al_cdr(RefM), 8);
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
                true -> D_3 = al_car(al_cdr(Ins)),
                Base_3 = al_nth(2, Ins),
                CmD_1 = case (CopyM =:= nil orelse CopyM =:= []) of
                    true -> nil;
                    false -> xa_be_x64_peep_al_del_copy(D_3, CopyM, nil)
                end,
                R2_1 = xa_be_x64_peep_copy_root(al_nth(2, al_car(R1)), CmD_1, 4),
                Swp = ((R2_1 band 7) =:= 4),
                Lb = case al_truthy(Swp) of
                    true -> R2_1;
                    false -> Base_3
                end,
                Li = case al_truthy(Swp) of
                    true -> Base_3;
                    false -> R2_1
                end,
                xa_be_x64_peep_run_ex(
                    al_cons([148, D_3, Lb, Li, 0, al_nth(3, Ins)], al_cdr(R1)),
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    CmD_1,
                    AndM,
                    SlotM,
                    ConstM,
                    nil,
                    BackM,
                    EdgeCm,
                    Acc
                );
                false -> D_4 = al_car(al_cdr(Ins)),
                Cm1_1 = case (CopyM =:= nil orelse CopyM =:= []) of
                    true -> nil;
                    false -> xa_be_x64_peep_al_del_copy(D_4, CopyM, nil)
                end,
                Am1_1 = case (AndM =:= nil orelse AndM =:= []) of
                    true -> nil;
                    false -> xa_be_x64_peep_al_del_and(D_4, AndM, nil)
                end,
                Sm1_1 = case ((al_nth(2, Ins) =:= 5) andalso (al_nth(3, Ins) < 0)) of
                    true -> nil;
                    false -> xa_be_x64_peep_al_xfer_slot_reg(D_4, CopyM, SlotM)
                end,
                Km1_1 = case (ConstM =:= nil orelse ConstM =:= []) of
                    true -> nil;
                    false -> xa_be_x64_peep_al_del_const(D_4, ConstM, nil)
                end,
                Lf1_1 = xa_be_x64_peep_flags_on_def(LastFlags, D_4),
                xa_be_x64_peep_run_ex(
                    R1,
                    RefM,
                    SafeSlotMin,
                    HasJtblP,
                    Cm1_1,
                    Am1_1,
                    Sm1_1,
                    Km1_1,
                    Lf1_1,
                    BackM,
                    EdgeCm,
                    al_cons(Ins, Acc)
                )
            end
        end
    end.

%% R2/R3 post-liveness micro-peepholes (relocated from xa_be_x64_opts_b.aln to keep < 3000 LOC).
%% True when `tgt` appears at the head of `xs` separated only by labels/alignment/NOP metadata.
% local
xa_be_x64_pp_lead_lbl_p(Xs, Tgt) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Xs)) =:= 0) andalso (al_nth(1, al_car(Xs)) =:= Tgt)) of
            true -> true;
            false -> case ((al_car(al_car(Xs)) =:= 0) orelse
                (al_car(al_car(Xs)) =:= 50) orelse
                (al_car(al_car(Xs)) =:= 51) orelse
                (al_car(al_car(Xs)) =:= 191)) of
                true -> xa_be_x64_pp_lead_lbl_p(al_cdr(Xs), Tgt);
                false -> nil
            end
        end
    end.

%% Collect referenced label keys across `ir` so `pp-try-r2` can safely skip unreferenced `(0 lbl)` labels between `jcc` and `jmp`.
% local
xa_be_x64_pp_ref_lbls(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            M1 = case ((Op =:= 5) orelse (Op =:= 6)) of
                true -> al_put(M, al_nth(2, Ins), true);
                false -> case ((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 9) orelse (Op =:= 47)) of
                    true -> al_put(M, al_nth(1, Ins), true);
                    false -> case ((Op =:= 15) orelse (Op =:= 16) orelse (Op =:= 180)) of
                        true -> al_put(M, al_nth(2, Ins), true);
                        false -> case (Op =:= 17) of
                            true -> al_put(M, al_nth(1, Ins), true);
                            false -> M
                        end
                    end
                end
            end,
            xa_be_x64_pp_ref_lbls(al_cdr(Xs), M1)
    end.

%% Bail out of unref-label skipping whenever `ir` contains any jump table (47), RIP-relative/address-taken label
%% reference (15/16/17/180), or debug location anchor (50).
% local
xa_be_x64_pp_has_indirect_lbl_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Op = al_car(al_car(Xs)),
            ((Op =:= 47) orelse
                (Op =:= 15) orelse
                (Op =:= 16) orelse
                (Op =:= 17) orelse
                (Op =:= 180) orelse
                (Op =:= 50))
        end) of
            true -> true;
            false -> xa_be_x64_pp_has_indirect_lbl_p(al_cdr(Xs))
        end
    end.

% local
xa_be_x64_pp_skip_unref(Xs, RefM) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (RefM =:= nil orelse RefM =:= [])) of
        true -> Xs;
        false -> case ((al_car(al_car(Xs)) =:= 0) andalso
            al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, al_car(Xs)))) andalso
            (not maps:is_key(al_nth(1, al_car(Xs)), RefM))) of
            true -> xa_be_x64_pp_skip_unref(al_cdr(Xs), RefM);
            false -> Xs
        end
    end.

%% R2 post-liveness micro-peepholes: returns `(cons rev-emitted rest)` or nil.
%% Rules (15)-(16) strictly require full 128-bit `op 97` (`movupd-xm` load) and `op 152` (`movapd` move) for EVERY matched
%% copy, preserving exact IEEE-754 operand order and 128-bit exit states.
%% Rule (14) is restricted strictly to scalar `op 94` (`movsd`, never `152` `movapd`) so upper 64-bit lanes are never disturbed.
%% `no-mv-ret-p` ONLY marks `rcx/r8` dead at `ret` inside `xa-be-x64-pp-r2-dead-wl` (`rax` and `rdx` stay live at `ret`);
%% legacy helpers (`dead-at-lbl-p` / `overwrites-soon-sr-p`) always receive `nil`.
%% Collect local label positions `lbl -> idx` and set of loop-header labels targeted by any backward jump
%% so Rule 26 inverts `(5|6 cc L_out) (7|8 L_back)` whenever `L_back` is a backward loop edge (`pos(L_back) < cur`)
%% and `L_out` is either forward (`pos(L_out) > cur`), an outer loop (`pos(L_out) < pos(L_back)`), or NOT a loop header!
% local
% -spec xa_be_x64_pp_lbl_pos(any(), integer(), any()) -> any().
xa_be_x64_pp_lbl_pos(Xs, I, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            xa_be_x64_pp_lbl_pos(
                al_cdr(Xs),
                al_wrap((I + 1)),
                case ((al_car(Ins) =:= 0) andalso
                    al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins))) andalso
                    (not maps:is_key(al_nth(1, Ins), M))) of
                    true -> al_put(M, al_nth(1, Ins), I);
                    false -> M
                end
            )
    end.

% local
% -spec xa_be_x64_pp_bk_hdrs(any(), integer(), any(), any()) -> any().
xa_be_x64_pp_bk_hdrs(Xs, I, LposM, Bm) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Bm;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            Tgt = case ((Op =:= 5) orelse (Op =:= 6)) of
                true -> al_nth(2, Ins);
                false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                    true -> al_nth(1, Ins);
                    false -> nil
                end
            end,
            P = case (Tgt =:= nil orelse Tgt =:= []) of
                true -> nil;
                false -> maps:get(Tgt, LposM, nil)
            end,
            xa_be_x64_pp_bk_hdrs(
                al_cdr(Xs),
                al_wrap((I + 1)),
                LposM,
                case (is_number(P) andalso (P < I)) of
                    true -> al_put(Bm, Tgt, true);
                    false -> Bm
                end
            )
    end.

%% R17-4: Pure Leaf Sub-CFG Shrink-Wrap Parser (called from `xa-be-x64-sw-collect-exits` in `xa_be_x64_opts_b.aln`).
%% Validates a self-contained frameless leaf sub-CFG (0 calls, 0 traps, 0 rsp/rbp/callee-saved touches, only caller-saved
%% pure ops, non-frame heap stores, internal local branches, and clean `(21)` epilogues) up to 48 blocks / 360 insns.
% local
% -spec xa_be_x64_sw_leaf_reg_ok_p(integer(), integer()) -> boolean().
xa_be_x64_sw_leaf_reg_ok_p(R, ForbidM) ->
    ((R >= 0) andalso (R =< 15) andalso ((al_wrap((1 bsl (R band 63))) band ForbidM) =:= 0)).

%% Return the GPR read|write mask of a pure leaf-CFG op (GPR-only, zero SIMD/calls/traps/forbid-m), or -1.
% local
% -spec xa_be_x64_sw_leaf_ins_rw(any(), integer()) -> integer().
xa_be_x64_sw_leaf_ins_rw(Ins, ForbidM) ->
    Op = al_car(Ins),
    case ((Op =:= 3) orelse (Op =:= 39) orelse (Op =:= 136) orelse (Op =:= 144)) of
        true -> R1 = al_nth(1, Ins),
        R3 = al_nth(3, Ins),
        case (al_truthy(xa_be_x64_sw_leaf_reg_ok_p(R1, ForbidM)) andalso
            al_truthy(xa_be_x64_sw_leaf_reg_ok_p(R3, ForbidM))) of
            true -> (al_wrap((1 bsl (R1 band 63))) bor al_wrap((1 bsl (R3 band 63))));
            false -> -1
        end;
        false -> case ((Op =:= 41) orelse (Op =:= 43) orelse (Op =:= 45) orelse (Op =:= 188) orelse (Op =:= 248)) of
            true -> R1_1 = al_nth(1, Ins),
            R2 = al_nth(2, Ins),
            R3_1 = al_nth(3, Ins),
            case (al_truthy(xa_be_x64_sw_leaf_reg_ok_p(R1_1, ForbidM)) andalso
                al_truthy(xa_be_x64_sw_leaf_reg_ok_p(R2, ForbidM)) andalso
                al_truthy(xa_be_x64_sw_leaf_reg_ok_p(R3_1, ForbidM))) of
                true -> (al_wrap((1 bsl (R1_1 band 63))) bor (al_wrap((1 bsl (R2 band 63))) bor al_wrap((1 bsl (R3_1 band 63)))));
                false -> -1
            end;
            false -> Pi = xa_be_x64_sw_pure_info(Ins, true),
            case ((not (Pi =:= nil orelse Pi =:= [])) andalso
                ((al_car(Pi) band ForbidM) =:= 0) andalso
                ((al_cdr(Pi) band ForbidM) =:= 0)) of
                true -> (al_car(Pi) bor al_cdr(Pi));
                false -> -1
            end
        end
    end.

% local
% -spec xa_be_x64_sw_leaf_blk(any(), integer(), integer(), integer(), any(), any()) -> any().
xa_be_x64_sw_leaf_blk(Xs, Rem, ForbidM, Rwm, Acc, Succs) ->
    Epi = xa_be_x64_sw_parse_epi(Xs, 0),
    case ((not (Epi =:= nil orelse Epi =:= [])) andalso (al_car(Epi) =:= 21)) of
        true -> [lists:reverse(al_cons([21], Acc)), Succs, Rem, Rwm];
        false -> case ((Xs =:= nil orelse Xs =:= []) orelse (Rem =< 0)) of
            true -> nil;
            false -> Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= 0) of
                true -> case al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins))) of
                    true -> [lists:reverse(al_cons([7, al_nth(1, Ins)], Acc)), al_cons(al_nth(1, Ins), Succs), Rem, Rwm];
                    false -> nil
                end;
                false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                    true -> case al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins))) of
                        true ->
                            [
                                lists:reverse(al_cons([7, al_nth(1, Ins)], Acc)),
                                al_cons(al_nth(1, Ins), Succs),
                                al_wrap((Rem - 1)),
                                Rwm
                            ];
                        false -> nil
                    end;
                    false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                        true -> case al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(2, Ins))) of
                            true ->
                                xa_be_x64_sw_leaf_blk(
                                    al_cdr(Xs),
                                    al_wrap((Rem - 1)),
                                    ForbidM,
                                    Rwm,
                                    al_cons([5, al_nth(1, Ins), al_nth(2, Ins)], Acc),
                                    al_cons(al_nth(2, Ins), Succs)
                                );
                            false -> nil
                        end;
                        false -> case ((Op =:= 51) orelse (Op =:= 191)) of
                            true -> xa_be_x64_sw_leaf_blk(al_cdr(Xs), al_wrap((Rem - 1)), ForbidM, Rwm, Acc, Succs);
                            false -> Irw = xa_be_x64_sw_leaf_ins_rw(Ins, ForbidM),
                            case (Irw >= 0) of
                                true ->
                                    xa_be_x64_sw_leaf_blk(
                                        al_cdr(Xs),
                                        al_wrap((Rem - 1)),
                                        ForbidM,
                                        (Rwm bor Irw),
                                        al_cons(Ins, Acc),
                                        Succs
                                    );
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

% local
% -spec xa_be_x64_sw_leaf_wl(any(), any(), integer(), integer(), integer(), integer(), any(), any()) -> any().
xa_be_x64_sw_leaf_wl(Wl, Tails, Brem, Irem, ForbidM, Rwm, Ord, Bm) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> ['leaf-cfg', lists:reverse(Ord), Bm, Rwm];
        false -> case maps:is_key(al_car(Wl), Bm) of
            true -> xa_be_x64_sw_leaf_wl(al_cdr(Wl), Tails, Brem, Irem, ForbidM, Rwm, Ord, Bm);
            false -> case (Brem =< 0) of
                true -> nil;
                false -> Lbl = al_car(Wl),
                Tl = maps:get(Lbl, Tails, nil),
                case (Tl =:= nil orelse Tl =:= []) of
                    true -> nil;
                    false ->
                        Br = xa_be_x64_sw_leaf_blk(Tl, Irem, ForbidM, Rwm, nil, nil),
                        case (Br =:= nil orelse Br =:= []) of
                            true -> nil;
                            false ->
                                xa_be_x64_sw_leaf_wl(
                                    xa_rev_prepend(al_nth(1, Br), al_cdr(Wl)),
                                    Tails,
                                    al_wrap((Brem - 1)),
                                    al_nth(2, Br),
                                    ForbidM,
                                    al_nth(3, Br),
                                    al_cons(Lbl, Ord),
                                    al_put(Bm, Lbl, al_nth(0, Br))
                                )
                        end
                end
            end
        end
    end.

%% Parse a SysV-only pure leaf sub-CFG (disabled on Win64 where rsi/rdi/xmm6..15 are callee-saved; GPR-only).
% -spec xa_be_x64_sw_parse_leaf_cfg(any(), any(), integer(), any()) -> any().
xa_be_x64_sw_parse_leaf_cfg(RootLbl, Tails, ForbidM, Win64P) ->
    case (al_truthy(Win64P) orelse
        (Tails =:= nil orelse Tails =:= []) orelse
        (not maps:is_key(RootLbl, Tails))) of
        true -> nil;
        false -> xa_be_x64_sw_leaf_wl([RootLbl], Tails, 48, 360, (61496 bor ForbidM), 0, nil, #{})
    end.

%% Convenience entry point indexing `ir` via `xa-be-x64-sw-local-tails` before `xa-be-x64-sw-parse-leaf-cfg`.
% -spec xa_be_x64_sw_parse_leaf_cfg_ir(any(), any(), integer(), any()) -> any().
xa_be_x64_sw_parse_leaf_cfg_ir(RootLbl, Ir, ForbidM, Win64P) ->
    xa_be_x64_sw_parse_leaf_cfg(RootLbl, xa_be_x64_sw_local_tails(Ir, #{}), ForbidM, Win64P).

% local
xa_be_x64_sw_leaf_rmap(Ord, Cmod, M) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> al_cons(M, Cmod);
        false ->
            Lp = xa_cmod_label(".Lsw_", Cmod),
            xa_be_x64_sw_leaf_rmap(al_cdr(Ord), al_cdr(Lp), al_put(M, al_car(Ord), al_car(Lp)))
    end.

% local
xa_be_x64_sw_leaf_rw_blk(Xs, Rm, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            Ni = case ((Op =:= 5) andalso maps:is_key(al_nth(2, Ins), Rm)) of
                true -> [5, al_nth(1, Ins), maps:get(al_nth(2, Ins), Rm, nil)];
                false -> case ((Op =:= 7) andalso maps:is_key(al_nth(1, Ins), Rm)) of
                    true -> [7, maps:get(al_nth(1, Ins), Rm, nil)];
                    false -> Ins
                end
            end,
            xa_be_x64_sw_leaf_rw_blk(al_cdr(Xs), Rm, al_cons(Ni, Acc))
    end.

% local
xa_be_x64_sw_leaf_emit_loop(Ord, Bm, Rm, Acc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> Acc;
        false ->
            Lbl = al_car(Ord),
            Nlbl = maps:get(Lbl, Rm, nil),
            xa_be_x64_sw_leaf_emit_loop(
                al_cdr(Ord),
                Bm,
                Rm,
                xa_be_x64_sw_leaf_rw_blk(maps:get(Lbl, Bm, nil), Rm, al_cons([0, Nlbl], Acc))
            )
    end.

xa_be_x64_sw_emit_leaf_cfg(Spec, Slbl, Cmod, StubsAcc) ->
    Ord = al_nth(1, Spec),
    Bm = al_nth(2, Spec),
    Rr = xa_be_x64_sw_leaf_rmap(al_cdr(Ord), Cmod, al_put(#{}, al_car(Ord), Slbl)),
    al_cons(xa_be_x64_sw_leaf_emit_loop(Ord, Bm, al_car(Rr), StubsAcc), al_cdr(Rr)).

%% Collect 32-bit store displacements `(136 base disp val)` and `(43 base idx val [disp])` so Rule 24 skips
%% `movsxd-rm32` (`op 261`) on fields written in the same function (preventing Zen 4 STLF replay stalls on
%% sign-extending loads forwarding from 32-bit stores while preserving `op 261` on read-only fields).
% local
xa_be_x64_pp_st32_disps(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            xa_be_x64_pp_st32_disps(
                al_cdr(Xs),
                case (Op =:= 136) of
                    true -> al_put(M, al_nth(2, Ins), true);
                    false -> case (Op =:= 43) of
                        true -> al_put(M, xa_idx_disp(Ins), true);
                        false -> M
                    end
                end
            )
    end.

%% Rule 24 helper: fuse `(135 t base disp)` + `(145 32 d t)` -> `(261 d base disp)` (`movsxd r64, dword [base+disp]`)
%% when `disp` is not written by a 32-bit store in the function (avoids store-to-load forwarding replay stalls) and
%% `base != 5` (`%rbp`), preserving Wave 4A-3 C-stack `raw-i32` `(135 t 5 disp) + (145 32 d t)` load pairs.
% local
xa_be_x64_pp_try_movsxd_rm32(Ins, R1, LtM, St32M, NoMvRetP) ->
    case ((not (is_list(R1) andalso R1 =/= [])) orelse
        (al_nth(2, Ins) =:= 5) orelse
        ((not (St32M =:= nil orelse St32M =:= [])) andalso maps:is_key(al_nth(3, Ins), St32M))) of
        true -> nil;
        false ->
            Nx = al_car(R1),
            T0 = al_nth(1, Ins),
            case ((al_car(Nx) =:= 145) andalso
                (al_nth(1, Nx) =:= 32) andalso
                (al_nth(3, Nx) =:= T0) andalso
                (not (T0 =:= 4)) andalso
                (not (T0 =:= 5)) andalso
                (not (al_nth(2, Nx) =:= 4)) andalso
                (not (al_nth(2, Nx) =:= 5)) andalso
                ((al_nth(2, Nx) =:= T0) orelse
                    al_truthy(xa_be_x64_pp_r2_dead_sr_p(T0, al_cdr(R1), LtM, NoMvRetP, 96)))) of
                true -> al_cons([[261, al_nth(2, Nx), al_nth(2, Ins), al_nth(3, Ins)]], al_cdr(R1));
                false -> nil
            end
    end.

%% Compute `(M+1)`-bit membership mask for `{v in 0..M : (v ^ k) < c}` (`M in {7, 15}`).
% local
% -spec xa_be_x64_pp_bt_lowmask(integer(), integer(), integer(), integer(), integer()) -> integer().
xa_be_x64_pp_bt_lowmask(V, M, K, C, Acc) ->
    case (V > M) of
        true -> Acc;
        false ->
            xa_be_x64_pp_bt_lowmask(
                al_wrap((V + 1)),
                M,
                K,
                C,
                case ((V bxor K) < C) of
                    true -> (Acc bor al_wrap((1 bsl (V band 63))));
                    false -> Acc
                end
            )
    end.

%% Rule (28) helper: collapse small-modulus bitset membership test
%%   `(1 t s); (31 t M); [(33 t K)]; (10 t C); (5|6 "b"|"ae" L)` (`M in {7, 15}`, `t != s`, `t` dead on both edges,
%%   flags dead on both edges!) -> `(4 t mask64); (263 t s); (5 cc' L)` (`bt r64, r64` wraps mod 64, so replicating
%%   the `(M+1)`-bit mask across all 64 bits is bit-exact for ALL 2^64 signed/unsigned values of `s`, eliminates
%%   the 3-cycle serial `mov -> and -> xor -> cmp` chain, and never modifies `s`!).
% local
xa_be_x64_pp_try_bt_mask(Ins, R1, LtM, NoMvRetP) ->
    T0 = al_nth(1, Ins),
    S0 = al_nth(2, Ins),
    case ((T0 =:= S0) orelse
        (T0 =:= 4) orelse
        (T0 =:= 5) orelse
        (S0 =:= 4) orelse
        (S0 =:= 5) orelse
        (not (is_list(R1) andalso R1 =/= []))) of
        true -> nil;
        false ->
            I1 = al_car(R1),
            R2 = al_cdr(R1),
            case (not ((al_car(I1) =:= 31) andalso
                (al_nth(1, I1) =:= T0) andalso
                ((al_nth(2, I1) =:= 7) orelse (al_nth(2, I1) =:= 15)) andalso
                (is_list(R2) andalso R2 =/= []))) of
                true -> nil;
                false ->
                    M = al_nth(2, I1),
                    HasX = ((al_car(al_car(R2)) =:= 33) andalso
                        (al_nth(1, al_car(R2)) =:= T0) andalso
                        is_number(al_nth(2, al_car(R2))) andalso
                        (al_nth(2, al_car(R2)) >= 0) andalso
                        (al_nth(2, al_car(R2)) =< M)),
                    K = case al_truthy(HasX) of
                        true -> al_nth(2, al_car(R2));
                        false -> 0
                    end,
                    R3 = case al_truthy(HasX) of
                        true -> al_cdr(R2);
                        false -> R2
                    end,
                    case (not ((is_list(R3) andalso R3 =/= []) andalso al_pairp(al_cdr(R3)))) of
                        true -> nil;
                        false ->
                            Ci = al_car(R3),
                            Ji = al_car(al_cdr(R3)),
                            Rest = al_cdr(al_cdr(R3)),
                            case (not ((al_car(Ci) =:= 10) andalso
                                (al_nth(1, Ci) =:= T0) andalso
                                is_number(al_nth(2, Ci)) andalso
                                (al_nth(2, Ci) >= 1) andalso
                                (al_nth(2, Ci) =< M) andalso
                                ((al_car(Ji) =:= 5) orelse (al_car(Ji) =:= 6)) andalso
                                ((al_nth(1, Ji) =:= "b") orelse (al_nth(1, Ji) =:= "ae")) andalso
                                al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(2, Ji))))) of
                                true -> nil;
                                false ->
                                    Tgt = al_nth(2, Ji),
                                    Tl = maps:get(Tgt, LtM, nil),
                                    Cc = al_nth(1, Ji),
                                    Ml = xa_be_x64_pp_bt_lowmask(0, M, K, al_nth(2, Ci), 0),
                                    Full = case (M =:= 7) of
                                        true -> 255;
                                        false -> 65535
                                    end,
                                    Lim = case (M =:= 7) of
                                        true -> 16;
                                        false -> 4096
                                    end,
                                    Mul = case (M =:= 7) of
                                        true -> 72340172838076673;
                                        false -> 281479271743489
                                    end,
                                    Inv = (Ml bxor Full),
                                    UseInv = ((Ml >= Lim) andalso (Inv < Lim)),
                                    Fits = case (Ml < Lim) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> UseInv end,
                                    case (al_truthy(Fits) andalso
                                        (not (Tl =:= nil orelse Tl =:= [])) andalso
                                        al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(Rest, LtM, 16)) andalso
                                        al_truthy(xa_be_x64_pp_r2_flags_dead_lt_p(Tl, LtM, 16)) andalso
                                        al_truthy(xa_be_x64_pp_r2_dead_sr_p(T0, Rest, LtM, NoMvRetP, 64)) andalso
                                        al_truthy(xa_be_x64_pp_r2_dead_sr_p(T0, Tl, LtM, NoMvRetP, 64))) of
                                        true ->
                                            Mask64 = al_wrap((case al_truthy(UseInv) of
    true -> Inv;
    false -> Ml
end * Mul)),
                                            Ncc = case al_truthy(UseInv) of
                                                true -> xa_be_x64_invert_cc(Cc);
                                                false -> Cc
                                            end,
                                            al_cons([[5, Ncc, Tgt], [263, T0, S0], [4, T0, Mask64]], Rest);
                                        false -> nil
                                    end
                            end
                    end
            end
    end.

%% Rule (29) helper: fold `(1 r s); [optional store reading s, not touching r]; (10|22|28 cmp using r)` when `r` is dead
%% after `cmp` -> drop `(1 r s)` and substitute `s` into `cmp` (kills `mov %r13,%r14; cmp %r9,%r14` and `mov; store; cmp`!).
% local
xa_be_x64_pp_try_mov_st_cmp(Ins, R1, LtM, NoMvRetP) ->
    R = al_nth(1, Ins),
    S = al_nth(2, Ins),
    case ((R =:= S) orelse
        (R =:= 4) orelse
        (R =:= 5) orelse
        (S =:= 4) orelse
        (S =:= 5) orelse
        (not (is_list(R1) andalso R1 =/= []))) of
        true -> nil;
        false ->
            I1 = al_car(R1),
            Op1 = al_car(I1),
            case ((((Op1 =:= 10) andalso (al_nth(1, I1) =:= R)) orelse
                    (((Op1 =:= 22) orelse (Op1 =:= 28)) andalso
                        ((al_nth(1, I1) =:= R) orelse (al_nth(2, I1) =:= R)))) andalso
                al_truthy(xa_be_x64_pp_r2_dead_sr_p(R, al_cdr(R1), LtM, NoMvRetP, 64))) of
                true -> Nci = case (Op1 =:= 10) of
                    true -> [10, S, al_nth(2, I1)];
                    false ->
                        [
                            Op1,
                            case (al_nth(1, I1) =:= R) of
                                true -> S;
                                false -> al_nth(1, I1)
                            end,
                            case (al_nth(2, I1) =:= R) of
                                true -> S;
                                false -> al_nth(2, I1)
                            end
                        ]
                end,
                al_cons([Nci], al_cdr(R1));
                false -> case (not al_pairp(al_cdr(R1))) of
                    true -> nil;
                    false -> St = I1,
                    Sop = Op1,
                    Ci = al_car(al_cdr(R1)),
                    Cop = al_car(Ci),
                    Rest = al_cdr(al_cdr(R1)),
                    case ((((Sop =:= 43) andalso
                                (not (al_nth(1, St) =:= R)) andalso
                                (not (al_nth(2, St) =:= R)) andalso
                                (not (al_nth(3, St) =:= R))) orelse
                            ((Sop =:= 136) andalso (not (al_nth(1, St) =:= R)) andalso (not (al_nth(3, St) =:= R)))) andalso
                        (((Cop =:= 10) andalso (al_nth(1, Ci) =:= R)) orelse
                            (((Cop =:= 22) orelse (Cop =:= 28)) andalso
                                ((al_nth(1, Ci) =:= R) orelse (al_nth(2, Ci) =:= R)))) andalso
                        al_truthy(xa_be_x64_pp_r2_dead_sr_p(R, Rest, LtM, NoMvRetP, 64))) of
                        true ->
                            Nci_1 = case (Cop =:= 10) of
                                true -> [10, S, al_nth(2, Ci)];
                                false ->
                                    [
                                        Cop,
                                        case (al_nth(1, Ci) =:= R) of
                                            true -> S;
                                            false -> al_nth(1, Ci)
                                        end,
                                        case (al_nth(2, Ci) =:= R) of
                                            true -> S;
                                            false -> al_nth(2, Ci)
                                        end
                                    ]
                            end,
                            al_cons([Nci_1, St], Rest);
                        false -> nil
                    end
                end
            end
    end.

%% Rule (30) helper: same-address 32-bit store-to-load forwarding `(43 b i s [d]); (42|120 dst b i [d])` ->
%% `(43 b i s [d]); (56 dst s) | (145 32 dst s)` (and constant-offset `(136 b d s); (135|261 dst b d)`),
%% eliminating 5-cycle Zen 4 STLF stalls (including post-`dup-back-edges` header reloads) with bit-exact 32-bit ext!
% local
% -spec xa_be_x64_pp_try_st32_fwd(any(), integer(), any(), any(), any()) -> any().
xa_be_x64_pp_try_st32_fwd(Ins, Op, R1, LtM, NoMvRetP) ->
    case (not (is_list(R1) andalso R1 =/= [])) of
        true -> nil;
        false ->
            Nx = al_car(R1),
            Nop = al_car(Nx),
            case ((Op =:= 43) andalso
                ((Nop =:= 42) orelse (Nop =:= 120)) andalso
                (al_nth(2, Nx) =:= al_nth(1, Ins)) andalso
                (al_nth(3, Nx) =:= al_nth(2, Ins)) andalso
                (xa_idx_disp(Nx) =:= xa_idx_disp(Ins)) andalso
                (not (al_nth(1, Nx) =:= 4)) andalso
                (not (al_nth(1, Nx) =:= 5))) of
                true -> Fwd = case ((Nop =:= 42) orelse
                    al_truthy(xa_be_x64_pp_hi32_dead_wl(al_nth(1, Nx), al_cdr(R1), nil, #{}, LtM, NoMvRetP, 128))) of
                    true -> [56, al_nth(1, Nx), al_nth(3, Ins)];
                    false -> [145, 32, al_nth(1, Nx), al_nth(3, Ins)]
                end,
                al_cons([Fwd, Ins], al_cdr(R1));
                false -> case ((Op =:= 136) andalso
                    ((Nop =:= 135) orelse (Nop =:= 261)) andalso
                    (al_nth(2, Nx) =:= al_nth(1, Ins)) andalso
                    (al_nth(3, Nx) =:= al_nth(2, Ins)) andalso
                    (not (al_nth(1, Nx) =:= 4)) andalso
                    (not (al_nth(1, Nx) =:= 5))) of
                    true -> Fwd_1 = case ((Nop =:= 135) orelse
                        al_truthy(xa_be_x64_pp_hi32_dead_wl(al_nth(1, Nx), al_cdr(R1), nil, #{}, LtM, NoMvRetP, 128))) of
                        true -> [56, al_nth(1, Nx), al_nth(3, Ins)];
                        false -> [145, 32, al_nth(1, Nx), al_nth(3, Ins)]
                    end,
                    al_cons([Fwd_1, Ins], al_cdr(R1));
                    false -> nil
                end
            end
    end.

%% Rules (25), (26), (27), (28), (29), & (30) helper:
%%   (25) Fold self-compare dead branch `(22 r r) (5|6 cc L)`.
%%   (26) Invert loop-backedge branch `(5|6 cc L_out) (7|8 L_back)` to favor inner backward loop edge.
%%   (27) Fold `(4 d k1); cmp(10|22|28 a b); (4 t k2); (76 cc d t)` where `{k1,k2}=={0,1}`, `cmp` does not touch `d`,
%%        and `t` & flags are dead after `cmovcc` -> `cmp; (140 cc' d); (141 d)` (`setcc` + `movzx`, freeing `t`!).
%%   (30) Same-address 32-bit store-to-load forwarding across `(43)->(42|120)` and `(136)->(135|261)`.
% local
% -spec xa_be_x64_pp_try_r25_26(any(), integer(), any(), any(), any(), integer(), any()) -> any().
xa_be_x64_pp_try_r25_26(Ins, Op, R1, LtM, LposM, CurI, NoMvRetP) ->
    case ((Op =:= 43) orelse (Op =:= 136)) of
        true -> xa_be_x64_pp_try_st32_fwd(Ins, Op, R1, LtM, NoMvRetP);
        false -> case ((Op =:= 1) andalso (is_list(R1) andalso R1 =/= []) andalso (al_car(al_car(R1)) =:= 31)) of
            true -> xa_be_x64_pp_try_bt_mask(Ins, R1, LtM, NoMvRetP);
            false -> case ((Op =:= 1) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                al_truthy(begin
                    O1 = al_car(al_car(R1)),
                    ((O1 =:= 10) orelse (O1 =:= 22) orelse (O1 =:= 28) orelse (O1 =:= 43) orelse (O1 =:= 136))
                end)) of
                true -> xa_be_x64_pp_try_mov_st_cmp(Ins, R1, LtM, NoMvRetP);
                false -> case ((Op =:= 4) andalso
                    ((al_nth(2, Ins) =:= 0) orelse (al_nth(2, Ins) =:= 1)) andalso
                    (not (al_nth(1, Ins) =:= 4)) andalso
                    (not (al_nth(1, Ins) =:= 5)) andalso
                    (is_list(R1) andalso R1 =/= []) andalso
                    al_pairp(al_cdr(R1)) andalso
                    al_pairp(al_cdr(al_cdr(R1))) andalso
                    al_truthy(begin
                        D = al_nth(1, Ins),
                        K1 = al_nth(2, Ins),
                        Ci = al_nth(0, R1),
                        Cop = al_car(Ci),
                        Ti = al_nth(1, R1),
                        Mi = al_nth(2, R1),
                        case ((Cop =:= 10) orelse (Cop =:= 22) orelse (Cop =:= 28)) of
                            true ->
                                case (not (al_nth(1, Ci) =:= D)) of
                                    true ->
                                        case ((Cop =:= 10) orelse (not (al_nth(2, Ci) =:= D))) of
                                            true ->
                                                case (al_car(Ti) =:= 4) of
                                                    true ->
                                                        case (not (al_nth(1, Ti) =:= D)) of
                                                            true ->
                                                                case (not (al_nth(1, Ti) =:= 4)) of
                                                                    true ->
                                                                        case (not (al_nth(1, Ti) =:= 5)) of
                                                                            true ->
                                                                                case (al_nth(2, Ti) =:= case (K1 =:= 0) of
                                                                                    true -> 1;
                                                                                    false -> 0
                                                                                end) of
                                                                                    true ->
                                                                                        case (al_car(Mi) =:= 76) of
                                                                                            true ->
                                                                                                case (al_nth(2, Mi) =:= D) of
                                                                                                    true ->
                                                                                                        case (al_nth(3, Mi) =:= al_nth(1, Ti)) of
                                                                                                            true ->
                                                                                                                case al_truthy(xa_be_x64_invertible_cc_p(al_nth(1, Mi))) of
                                                                                                                    true ->
                                                                                                                        case al_truthy(xa_be_x64_pp_r2_flags_dead_p(al_cdr(al_cdr(al_cdr(R1))), 16)) of
                                                                                                                            true ->
                                                                                                                                xa_be_x64_pp_r2_dead_sr_p(al_nth(1, Ti), al_cdr(al_cdr(al_cdr(R1))), LtM, NoMvRetP, 64);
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
                    true -> D_1 = al_nth(1, Ins),
                    K1_1 = al_nth(2, Ins),
                    Ci_1 = al_nth(0, R1),
                    Cc = al_nth(1, al_nth(2, R1)),
                    Ncc = case (K1_1 =:= 0) of
                        true -> Cc;
                        false -> xa_be_x64_invert_cc(Cc)
                    end,
                    al_cons([[141, D_1], [140, Ncc, D_1], Ci_1], al_cdr(al_cdr(al_cdr(R1))));
                    false -> case (((Op =:= 5) orelse (Op =:= 6)) andalso
                        (is_list(R1) andalso R1 =/= []) andalso
                        (al_car(R1) =:= [51]) andalso
                        al_pairp(al_cdr(R1)) andalso
                        (al_car(al_car(al_cdr(R1))) =:= 0)) of
                        true -> al_cons([Ins], al_cdr(R1));
                        false -> case ((Op =:= 22) andalso
                            (al_nth(1, Ins) =:= al_nth(2, Ins)) andalso
                            (is_list(R1) andalso R1 =/= []) andalso
                            al_truthy(begin
                                Nx = al_car(R1),
                                case ((al_car(Nx) =:= 5) orelse (al_car(Nx) =:= 6)) of
                                    true ->
                                        case al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(2, Nx))) of
                                            true ->
                                                case al_truthy(xa_be_x64_pp_r2_flags_dead_p(al_cdr(R1), 16)) of
                                                    true ->
                                                        begin
                                                            Tl = maps:get(al_nth(2, Nx), LtM, nil),
                                                            case (not (Tl =:= nil orelse Tl =:= [])) of
                                                                true ->
                                                                    xa_be_x64_pp_r2_flags_dead_p(Tl, 16);
                                                                false -> nil
                                                            end
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end
                            end)) of
                            true -> Cc_1 = al_nth(1, al_car(R1)),
                            Tgt = al_nth(2, al_car(R1)),
                            case ((Cc_1 =:= "ne") orelse
                                (Cc_1 =:= "l") orelse
                                (Cc_1 =:= "g") orelse
                                (Cc_1 =:= "b") orelse
                                (Cc_1 =:= "a")) of
                                true -> al_cons(nil, al_cdr(R1));
                                false -> case ((Cc_1 =:= "e") orelse
                                    (Cc_1 =:= "le") orelse
                                    (Cc_1 =:= "ge") orelse
                                    (Cc_1 =:= "be") orelse
                                    (Cc_1 =:= "ae")) of
                                    true -> al_cons([[7, Tgt]], al_cdr(R1));
                                    false -> nil
                                end
                            end;
                            false -> case ((not (LposM =:= nil orelse LposM =:= [])) andalso
                                ((Op =:= 5) orelse (Op =:= 6)) andalso
                                al_truthy(xa_be_x64_invertible_cc_p(al_nth(1, Ins))) andalso
                                (is_list(R1) andalso R1 =/= []) andalso
                                ((al_car(al_car(R1)) =:= 7) orelse (al_car(al_car(R1)) =:= 8)) andalso
                                al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(2, Ins))) andalso
                                al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, al_car(R1)))) andalso
                                al_truthy(begin
                                    Pm = al_car(LposM),
                                    Bm = al_cdr(LposM),
                                    POut = maps:get(al_nth(2, Ins), Pm, nil),
                                    PBk = maps:get(al_nth(1, al_car(R1)), Pm, nil),
                                    case is_number(POut) of
                                        true ->
                                            case is_number(PBk) of
                                                true ->
                                                    case (PBk < CurI) of
                                                        true ->
                                                            case (POut > CurI) of
                                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                _ ->
                                                                    case (POut < PBk) of
                                                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                        _ ->
                                                                            case (not maps:is_key(al_nth(2, Ins), Bm)) of
                                                                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                                                _ ->
                                                                                    case (PBk < POut) of
                                                                                        true ->
                                                                                            begin
                                                                                                Ot = maps:get(al_nth(2, Ins), LtM, nil),
                                                                                                case (is_list(Ot) andalso Ot =/= []) of
                                                                                                    true ->
                                                                                                        case al_pairp(al_cdr(Ot)) of
                                                                                                            true ->
                                                                                                                case ((al_car(al_car(al_cdr(Ot))) =:= 7) orelse (al_car(al_car(al_cdr(Ot))) =:= 8)) of
                                                                                                                    true ->
                                                                                                                        begin
                                                                                                                            Po2 = maps:get(al_nth(1, al_car(al_cdr(Ot))), Pm, nil),
                                                                                                                            (is_number(Po2) andalso (Po2 < PBk))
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
                                                                            end
                                                                    end
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                                end)) of
                                true -> al_cons([[7, al_nth(2, Ins)], [5, xa_be_x64_invert_cc(al_nth(1, Ins)), al_nth(1, al_car(R1))]], al_cdr(R1));
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

% -spec xa_be_x64_pp_try_r2_ex3(any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_be_x64_pp_try_r2_ex3(Ins, R1, LtM, RefM, St32M, LposM, CurI, NoMvRetP) ->
    Op = al_car(Ins),
    M25 = xa_be_x64_pp_try_r25_26(Ins, Op, R1, LtM, LposM, CurI, NoMvRetP),
    case (not (M25 =:= nil orelse M25 =:= [])) of
        true -> M25;
        false -> case (((Op =:= 5) orelse (Op =:= 6)) andalso
            al_truthy(xa_be_x64_invertible_cc_p(al_nth(1, Ins))) andalso
            al_truthy(begin
                R1s = xa_be_x64_pp_skip_unref(R1, RefM),
                case (is_list(R1s) andalso R1s =/= []) of
                    true ->
                        case ((al_car(al_car(R1s)) =:= 7) orelse (al_car(al_car(R1s)) =:= 8)) of
                            true ->
                                case al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, al_car(R1s)))) of
                                    true ->
                                        xa_be_x64_pp_lead_lbl_p(al_cdr(R1s), al_nth(2, Ins));
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end
            end)) of
            true -> R1s_1 = xa_be_x64_pp_skip_unref(R1, RefM),
            al_cons([[5, xa_be_x64_invert_cc(al_nth(1, Ins)), al_nth(1, al_car(R1s_1))]], al_cdr(R1s_1));
            false -> case ((Op =:= 94) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                ((al_car(al_car(R1)) =:= 90) orelse (al_car(al_car(R1)) =:= 262)) andalso
                (al_nth(1, al_car(R1)) =:= al_nth(1, Ins)) andalso
                (al_nth(2, al_car(R1)) =:= al_nth(1, Ins))) of
                true -> al_cons([
    case (al_car(al_car(R1)) =:= 262) of
        true -> [262, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, al_car(R1))];
        false -> [90, al_nth(1, Ins), al_nth(2, Ins)]
    end
], al_cdr(R1));
                false -> case ((Op =:= 152) andalso
                    (not (al_nth(1, Ins) =:= al_nth(2, Ins))) andalso
                    (is_list(R1) andalso R1 =/= []) andalso
                    ((al_car(al_car(R1)) =:= 90) orelse (al_car(al_car(R1)) =:= 262)) andalso
                    (al_nth(1, al_car(R1)) =:= al_nth(1, Ins)) andalso
                    (al_nth(2, al_car(R1)) =:= al_nth(1, Ins)) andalso
                    al_truthy(xa_be_x64_pp_xmm_hi_dead_m(al_wrap((1 bsl (al_nth(1, Ins) band 63))), al_cdr(R1), 32))) of
                    true -> al_cons([
    case (al_car(al_car(R1)) =:= 262) of
        true -> [262, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, al_car(R1))];
        false -> [90, al_nth(1, Ins), al_nth(2, Ins)]
    end
], al_cdr(R1));
                    false -> case (((Op =:= 97) orelse (Op =:= 95)) andalso
                        (not (al_nth(1, Ins) =:= 15)) andalso
                        (not ((al_nth(2, Ins) =:= 5) andalso is_number(al_nth(3, Ins)) andalso (al_nth(3, Ins) >= 16))) andalso
                        (is_list(R1) andalso R1 =/= []) andalso
                        (al_car(al_car(R1)) =:= 152) andalso
                        (al_nth(1, al_car(R1)) =:= 15) andalso
                        (al_nth(2, al_car(R1)) =:= al_nth(1, Ins)) andalso
                        al_pairp(al_cdr(R1)) andalso
                        (al_car(al_car(al_cdr(R1))) =:= 152) andalso
                        (al_nth(1, al_car(al_cdr(R1))) =:= al_nth(1, Ins)) andalso
                        (not (al_nth(2, al_car(al_cdr(R1))) =:= 15)) andalso
                        (not (al_nth(2, al_car(al_cdr(R1))) =:= al_nth(1, Ins))) andalso
                        al_pairp(al_cdr(al_cdr(R1))) andalso
                        (al_nth(1, al_car(al_cdr(al_cdr(R1)))) =:= al_nth(1, Ins)) andalso
                        (al_nth(2, al_car(al_cdr(al_cdr(R1)))) =:= 15) andalso
                        al_truthy(begin
                            Xo = al_car(al_car(al_cdr(al_cdr(R1)))),
                            case (Op =:= 97) of
                                true ->
                                    ((Xo =:= 86) orelse
                                        (Xo =:= 87) orelse
                                        (Xo =:= 88) orelse
                                        (Xo =:= 89) orelse
                                        (Xo =:= 99) orelse
                                        (Xo =:= 100) orelse
                                        (Xo =:= 194) orelse
                                        (Xo =:= 208));
                                false -> ((Xo =:= 86) orelse (Xo =:= 87) orelse (Xo =:= 88) orelse (Xo =:= 89))
                            end
                        end)) of
                        true -> al_cons([[Op, 15, al_nth(2, Ins), al_nth(3, Ins)]], al_cdr(R1));
                        false -> case ((Op =:= 152) andalso
                            (al_nth(1, Ins) =:= 15) andalso
                            (not (al_nth(2, Ins) =:= 15)) andalso
                            (is_list(R1) andalso R1 =/= []) andalso
                            (al_car(R1) =:= [101, 15, 15]) andalso
                            (not al_null(xa_be_x64_pp_drop_dup_x15(al_nth(2, Ins), al_cdr(R1), 6, nil)))) of
                            true -> M = xa_be_x64_pp_drop_dup_x15(al_nth(2, Ins), al_cdr(R1), 6, nil),
                            al_cons(xa_append_fast(al_car(M), [[101, 15, 15], Ins]), al_cdr(M));
                            false -> case ((Op =:= 152) andalso
                                (not (al_nth(1, Ins) =:= 15)) andalso
                                (not (al_nth(2, Ins) =:= 15)) andalso
                                (is_list(R1) andalso R1 =/= []) andalso
                                (al_car(al_car(R1)) =:= 101) andalso
                                (al_nth(1, al_car(R1)) =:= al_nth(1, Ins)) andalso
                                (al_nth(2, al_car(R1)) =:= al_nth(1, Ins)) andalso
                                al_pairp(al_cdr(R1)) andalso
                                (al_car(al_car(al_cdr(R1))) =:= 152) andalso
                                (al_nth(1, al_car(al_cdr(R1))) =:= 15) andalso
                                (al_nth(2, al_car(al_cdr(R1))) =:= al_nth(1, Ins)) andalso
                                al_pairp(al_cdr(al_cdr(R1))) andalso
                                (al_car(al_car(al_cdr(al_cdr(R1)))) =:= 152) andalso
                                (al_nth(1, al_car(al_cdr(al_cdr(R1)))) =:= al_nth(1, Ins)) andalso
                                (not (al_nth(2, al_car(al_cdr(al_cdr(R1)))) =:= 15)) andalso
                                (not (al_nth(2, al_car(al_cdr(al_cdr(R1)))) =:= al_nth(1, Ins))) andalso
                                al_pairp(al_cdr(al_cdr(al_cdr(R1)))) andalso
                                (al_car(al_car(al_cdr(al_cdr(al_cdr(R1))))) =:= 100) andalso
                                (al_nth(1, al_car(al_cdr(al_cdr(al_cdr(R1))))) =:= al_nth(1, Ins)) andalso
                                (al_nth(2, al_car(al_cdr(al_cdr(al_cdr(R1))))) =:= 15)) of
                                true -> al_cons([[101, 15, 15], [152, 15, al_nth(2, Ins)]], al_cdr(al_cdr(R1)));
                                false -> case ((Op =:= 145) andalso
                                    (al_nth(1, Ins) =:= 32) andalso
                                    (is_list(R1) andalso R1 =/= []) andalso
                                    (al_car(R1) =:= [145, 32, al_nth(2, Ins), al_nth(2, Ins)])) of
                                    true -> al_cons([Ins], al_cdr(R1));
                                    false -> case (((Op =:= 120) orelse ((Op =:= 145) andalso (al_nth(1, Ins) =:= 32))) andalso
                                        (is_list(R1) andalso R1 =/= []) andalso
                                        al_truthy(begin
                                            D = case (Op =:= 120) of
                                                true -> al_nth(1, Ins);
                                                false -> al_nth(2, Ins)
                                            end,
                                            (((al_car(al_car(R1)) =:= 145) andalso
                                                    (al_nth(1, al_car(R1)) =:= 32) andalso
                                                    (al_nth(3, al_car(R1)) =:= D)) orelse
                                                (((al_car(al_car(R1)) =:= 3) orelse (al_car(al_car(R1)) =:= 136)) andalso
                                                    al_pairp(al_cdr(R1)) andalso
                                                    (al_car(al_car(al_cdr(R1))) =:= 145) andalso
                                                    (al_nth(1, al_car(al_cdr(R1))) =:= 32) andalso
                                                    (al_nth(3, al_car(al_cdr(R1))) =:= D)))
                                        end)) of
                                        true -> D_1 = case (Op =:= 120) of
                                            true -> al_nth(1, Ins);
                                            false -> al_nth(2, Ins)
                                        end,
                                        case (al_car(al_car(R1)) =:= 145) of
                                            true -> xa_be_x64_pp_try_fold_sext32_after(Ins, al_car(R1), al_cdr(R1), LtM, NoMvRetP);
                                            false ->
                                                St = al_car(R1),
                                                Nx = al_car(al_cdr(R1)),
                                                D2 = al_nth(2, Nx),
                                                R3 = al_cdr(al_cdr(R1)),
                                                case (D2 =:= D_1) of
                                                    true -> al_cons([St, Ins], R3);
                                                    false -> al_cons([[1, D2, D_1], St, Ins], R3)
                                                end
                                        end;
                                        false -> case ((Op =:= 135) andalso
                                            (not ((al_nth(2, Ins) =:= 5) andalso (al_nth(3, Ins) >= 16))) andalso
                                            (is_list(R1) andalso R1 =/= []) andalso
                                            (al_car(R1) =:= [145, 32, al_nth(1, Ins), al_nth(1, Ins)]) andalso
                                            al_pairp(al_cdr(R1))) of
                                            true -> case xa_be_x64_pp_try_drop_sext32(Ins, al_cdr(R1), LtM, NoMvRetP) of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    xa_be_x64_pp_try_movsxd_rm32(Ins, R1, LtM, St32M, NoMvRetP)
                                            end;
                                            false -> case ((Op =:= 1) andalso
                                                (not (al_nth(1, Ins) =:= al_nth(2, Ins))) andalso
                                                (is_list(R1) andalso R1 =/= []) andalso
                                                (al_car(R1) =:= [61, al_nth(1, Ins)]) andalso
                                                al_pairp(al_cdr(R1)) andalso
                                                (al_car(al_cdr(R1)) =:= [28, al_nth(2, Ins), al_nth(2, Ins)]) andalso
                                                al_pairp(al_cdr(al_cdr(R1))) andalso
                                                (al_car(al_car(al_cdr(al_cdr(R1)))) =:= 140) andalso
                                                ((al_nth(1, al_car(al_cdr(al_cdr(R1)))) =:= "s") orelse
                                                    (al_nth(1, al_car(al_cdr(al_cdr(R1)))) =:= "l")) andalso
                                                al_truthy(begin
                                                    Neg = al_nth(1, Ins),
                                                    X = al_nth(2, Ins),
                                                    C = al_nth(2, al_car(al_cdr(al_cdr(R1)))),
                                                    R4 = al_cdr(al_cdr(al_cdr(R1))),
                                                    case (not (C =:= X)) of
                                                        true ->
                                                            case (not (C =:= Neg)) of
                                                                true ->
                                                                    case (is_list(R4) andalso R4 =/= []) of
                                                                        true ->
                                                                            case (al_car(R4) =:= [141, C]) of
                                                                                true ->
                                                                                    case al_pairp(al_cdr(R4)) of
                                                                                        true ->
                                                                                            case (al_car(al_cdr(R4)) =:= [28, C, C]) of
                                                                                                true ->
                                                                                                    case al_pairp(al_cdr(al_cdr(R4))) of
                                                                                                        true ->
                                                                                                            case (al_car(al_car(al_cdr(al_cdr(R4)))) =:= 1) of
                                                                                                                true ->
                                                                                                                    case (al_nth(2, al_car(al_cdr(al_cdr(R4)))) =:= X) of
                                                                                                                        true ->
                                                                                                                            begin
                                                                                                                                Dst = al_nth(1, al_car(al_cdr(al_cdr(R4)))),
                                                                                                                                R7 = al_cdr(al_cdr(al_cdr(R4))),
                                                                                                                                case (not (Dst =:= X)) of
                                                                                                                                    true ->
                                                                                                                                        case (not (Dst =:= Neg)) of
                                                                                                                                            true ->
                                                                                                                                                case (not (Dst =:= C)) of
                                                                                                                                                    true ->
                                                                                                                                                        case (is_list(R7) andalso R7 =/= []) of
                                                                                                                                                            true ->
                                                                                                                                                                case (al_car(R7) =:= [76, "ne", Dst, Neg]) of
                                                                                                                                                                    true ->
                                                                                                                                                                        case al_truthy(xa_be_x64_pp_r2_flags_dead_p(al_cdr(R7), 16)) of
                                                                                                                                                                            true ->
                                                                                                                                                                                case al_truthy(xa_be_x64_pp_r2_dead_p(C, al_cdr(R7), LtM, 40)) of
                                                                                                                                                                                    true ->
                                                                                                                                                                                        xa_be_x64_pp_r2_dead_p(Neg, al_cdr(R7), LtM, 40);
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
                                                true -> X_1 = al_nth(2, Ins),
                                                R4_1 = al_cdr(al_cdr(al_cdr(R1))),
                                                Dst_1 = al_nth(1, al_car(al_cdr(al_cdr(R4_1)))),
                                                R8 = al_cdr(al_cdr(al_cdr(al_cdr(R4_1)))),
                                                al_cons([[76, "s", Dst_1, X_1], [61, Dst_1], [1, Dst_1, X_1]], R8);
                                                false -> case ((Op =:= 14) andalso
                                                    (not (al_nth(1, Ins) =:= al_nth(2, Ins))) andalso
                                                    (not (al_nth(2, Ins) =:= 4)) andalso
                                                    (al_nth(3, Ins) >= -268435456) andalso
                                                    (al_nth(3, Ins) =< 268435455)) of
                                                    true -> xa_be_x64_pp_try_lea_sib(Ins, R1);
                                                    false -> case ((Op =:= 1) andalso
                                                        (not (al_nth(1, Ins) =:= al_nth(2, Ins))) andalso
                                                        (is_list(R1) andalso R1 =/= []) andalso
                                                        al_truthy(begin
                                                            Nx_1 = al_car(R1),
                                                            Nop = al_car(al_car(R1)),
                                                            D_2 = al_nth(1, Ins),
                                                            case (((Nop =:= 22) andalso ((al_nth(1, Nx_1) =:= D_2) orelse (al_nth(2, Nx_1) =:= D_2))) orelse
                                                                ((Nop =:= 10) andalso (al_nth(1, Nx_1) =:= D_2))) of
                                                                true ->
                                                                    xa_be_x64_pp_r2_dead_sr_p(D_2, al_cdr(R1), LtM, NoMvRetP, 96);
                                                                false -> nil
                                                            end
                                                        end)) of
                                                        true -> D_3 = al_nth(1, Ins),
                                                        S = al_nth(2, Ins),
                                                        Nx_2 = al_car(R1),
                                                        Nop_1 = al_car(Nx_2),
                                                        case (Nop_1 =:= 10) of
                                                            true -> al_cons([[10, S, al_nth(2, Nx_2)]], al_cdr(R1));
                                                            false ->
                                                                al_cons([
    [
        22,
        case (al_nth(1, Nx_2) =:= D_3) of
            true -> S;
            false -> al_nth(1, Nx_2)
        end,
        case (al_nth(2, Nx_2) =:= D_3) of
            true -> S;
            false -> al_nth(2, Nx_2)
        end
    ]
], al_cdr(R1))
                                                        end;
                                                        false -> case ((Op =:= 120) andalso
                                                            al_truthy(xa_be_x64_pp_hi32_dead_wl(al_nth(1, Ins), R1, nil, #{}, LtM, NoMvRetP, 128))) of
                                                            true -> al_cons([[42, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), xa_idx_disp(Ins)]], R1);
                                                            false -> case ((Op =:= 145) andalso
                                                                (al_nth(1, Ins) =:= 32) andalso
                                                                (is_list(R1) andalso R1 =/= []) andalso
                                                                al_truthy(begin
                                                                    D_4 = al_nth(2, Ins),
                                                                    S_1 = al_nth(3, Ins),
                                                                    St_1 = al_car(R1),
                                                                    Sop = al_car(St_1),
                                                                    case (not (D_4 =:= 4)) of
                                                                        true ->
                                                                            case (not (D_4 =:= 5)) of
                                                                                true ->
                                                                                    case (not (S_1 =:= 4)) of
                                                                                        true ->
                                                                                            case (not (S_1 =:= 5)) of
                                                                                                true ->
                                                                                                    case (((Sop =:= 43) andalso
                                                                                                            (al_nth(3, St_1) =:= D_4) andalso
                                                                                                            (not (al_nth(1, St_1) =:= D_4)) andalso
                                                                                                            (not (al_nth(2, St_1) =:= D_4))) orelse
                                                                                                        ((Sop =:= 136) andalso (al_nth(3, St_1) =:= D_4) andalso (not (al_nth(1, St_1) =:= D_4)))) of
                                                                                                        true ->
                                                                                                            xa_be_x64_pp_r2_dead_sr_p(D_4, al_cdr(R1), LtM, NoMvRetP, 96);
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
                                                                true -> S_2 = al_nth(3, Ins),
                                                                St_2 = al_car(R1),
                                                                Sop_1 = al_car(St_2),
                                                                al_cons([
    case (Sop_1 =:= 43) of
        true -> [43, al_nth(1, St_2), al_nth(2, St_2), S_2, xa_idx_disp(St_2)];
        false -> [136, al_nth(1, St_2), al_nth(2, St_2), S_2]
    end
], al_cdr(R1));
                                                                false -> case ((Op =:= 135) andalso
                                                                    (is_list(R1) andalso R1 =/= []) andalso
                                                                    (al_car(al_car(R1)) =:= 145) andalso
                                                                    (al_nth(1, al_car(R1)) =:= 32)) of
                                                                    true -> xa_be_x64_pp_try_movsxd_rm32(Ins, R1, LtM, St32M, NoMvRetP);
                                                                    false -> case ((Op =:= 1) andalso (not al_null(xa_be_x64_pp_try_mul2k1(Ins, R1, LtM, NoMvRetP)))) of
                                                                        true -> xa_be_x64_pp_try_mul2k1(Ins, R1, LtM, NoMvRetP);
                                                                        false -> case ((Op =:= 140) andalso
                                                                            al_truthy(xa_be_x64_invertible_cc_p(al_nth(1, Ins))) andalso
                                                                            (is_list(R1) andalso R1 =/= []) andalso
                                                                            (al_car(R1) =:= [141, al_nth(2, Ins)]) andalso
                                                                            al_pairp(al_cdr(R1)) andalso
                                                                            (al_car(al_cdr(R1)) =:= [28, al_nth(2, Ins), al_nth(2, Ins)])) of
                                                                            true -> xa_be_x64_pp_try_setcc_cmov(al_nth(1, Ins), al_nth(2, Ins), al_cdr(al_cdr(R1)), LtM, NoMvRetP);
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
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

xa_be_x64_pp_try_r2_ex2(Ins, R1, LtM, RefM, St32M, NoMvRetP) ->
    xa_be_x64_pp_try_r2_ex3(Ins, R1, LtM, RefM, St32M, nil, 0, NoMvRetP).

xa_be_x64_pp_try_r2_ex(Ins, R1, LtM, RefM, NoMvRetP) ->
    xa_be_x64_pp_try_r2_ex3(Ins, R1, LtM, RefM, nil, nil, 0, NoMvRetP).

xa_be_x64_pp_try_r2(Ins, R1, LtM, NoMvRetP) ->
    xa_be_x64_pp_try_r2_ex(Ins, R1, LtM, nil, NoMvRetP).

%% Flags-dead check extending `xa-be-x64-pp-flags-dead-p` with flag-clobbering `9=call, 21=ret, 61=neg` and verified
%% flag-preserving moves/loads/stores/lea/pops (`0=lbl, 1=mov-rr, 2=mov-rm, 3=mov-mr, 4=mov-ri, 14=lea-disp, 19=pop,
%% 51=align, 120=movsxd-rx32, 135=mov-rm32, 136=mov-mr32, 141=movzx-rb, 145=movsx-rr, 148=lea-idx, 191=align32`).
% -spec xa_be_x64_pp_r2_flags_dead_lt_p(any(), any(), integer()) -> any().
xa_be_x64_pp_r2_flags_dead_lt_p(Xs, LtM, Fuel) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false -> case al_truthy(begin
            Op = al_car(al_car(Xs)),
            ((Op =:= 61) orelse
                (Op =:= 21) orelse
                (Op =:= 9) orelse
                (((Op =:= 34) orelse (Op =:= 35) orelse (Op =:= 36)) andalso
                    is_number(al_nth(2, al_car(Xs))) andalso
                    (al_nth(2, al_car(Xs)) >= 1) andalso
                    (al_nth(2, al_car(Xs)) =< 63)))
        end) of
            true -> true;
            false -> case al_truthy(begin
                Op_1 = al_car(al_car(Xs)),
                ((Op_1 =:= 7) orelse (Op_1 =:= 8))
            end) of
                true -> Tl = case (LtM =:= nil orelse LtM =:= []) of
                    true -> nil;
                    false -> maps:get(al_nth(1, al_car(Xs)), LtM, nil)
                end,
                case (Tl =:= nil orelse Tl =:= []) of
                    true -> nil;
                    false -> xa_be_x64_pp_r2_flags_dead_lt_p(Tl, LtM, al_wrap((Fuel - 1)))
                end;
                false -> case al_truthy(begin
                    Op_2 = al_car(al_car(Xs)),
                    ((Op_2 =:= 0) orelse
                        (Op_2 =:= 1) orelse
                        (Op_2 =:= 2) orelse
                        (Op_2 =:= 3) orelse
                        (Op_2 =:= 4) orelse
                        (Op_2 =:= 14) orelse
                        (Op_2 =:= 19) orelse
                        (Op_2 =:= 34) orelse
                        (Op_2 =:= 35) orelse
                        (Op_2 =:= 36) orelse
                        (Op_2 =:= 40) orelse
                        (Op_2 =:= 41) orelse
                        (Op_2 =:= 42) orelse
                        (Op_2 =:= 43) orelse
                        (Op_2 =:= 44) orelse
                        (Op_2 =:= 45) orelse
                        (Op_2 =:= 51) orelse
                        (Op_2 =:= 120) orelse
                        (Op_2 =:= 135) orelse
                        (Op_2 =:= 136) orelse
                        (Op_2 =:= 141) orelse
                        (Op_2 =:= 143) orelse
                        (Op_2 =:= 145) orelse
                        (Op_2 =:= 148) orelse
                        (Op_2 =:= 187) orelse
                        (Op_2 =:= 188) orelse
                        (Op_2 =:= 191) orelse
                        (Op_2 =:= 245) orelse
                        (Op_2 =:= 246) orelse
                        (Op_2 =:= 247) orelse
                        (Op_2 =:= 248) orelse
                        (Op_2 =:= 261))
                end) of
                    true -> xa_be_x64_pp_r2_flags_dead_lt_p(al_cdr(Xs), LtM, al_wrap((Fuel - 1)));
                    false -> xa_be_x64_pp_flags_dead_p(Xs, Fuel)
                end
            end
        end
    end.

% local
% -spec xa_be_x64_pp_r2_flags_dead_p(any(), integer()) -> any().
xa_be_x64_pp_r2_flags_dead_p(Xs, Fuel) ->
    xa_be_x64_pp_r2_flags_dead_lt_p(Xs, nil, Fuel).

%% Strictly 0-argument `() -> ()` / `() -> (val)` `(attrs noguard noreturn)` runtime trap routines
%% (verified in `src/xa_air_rt_core.aln` and `src/xa_air_rt_w1_data.aln`; excludes 1-arg `rt_fatal_str`,
%% `rt_err_vsz`, `rt_err_i64_val`, `rt_b_error`, `rt_w1d_err_len_type_val`). Never read any SysV GPR arg!
% local
xa_be_x64_noreturn_rt0_p(Nm) ->
    (is_list(Nm) andalso
        ((Nm =:= "rt_err_i32_rng") orelse
            (Nm =:= "rt_err_u8_rng") orelse
            (Nm =:= "rt_prim_oob") orelse
            (Nm =:= "rt_prim_oob_val") orelse
            (Nm =:= "rt_div_zero") orelse
            (Nm =:= "rt_sb_stack_err") orelse
            (Nm =:= "rt_gc_oom") orelse
            (Nm =:= "rt_err_i64raw_ovf") orelse
            (Nm =:= "rt_err_type") orelse
            (Nm =:= "rt_err_type_val") orelse
            (Nm =:= "rt_err_not_num") orelse
            (Nm =:= "rt_err_not_num_val") orelse
            (Nm =:= "rt_err_pair") orelse
            (Nm =:= "rt_err_pair_val") orelse
            (Nm =:= "rt_err_not_str") orelse
            (Nm =:= "rt_err_not_str_val") orelse
            (Nm =:= "rt_err_not_vec") orelse
            (Nm =:= "rt_err_arity") orelse
            (Nm =:= "rt_err_notfn") orelse
            (Nm =:= "rt_err_str_big") orelse
            (Nm =:= "rt_err_str_big_val") orelse
            (Nm =:= "rt_sb_cap_err") orelse
            (Nm =:= "rt_sandbox_fuel_err"))).

%% Strictly tail-recursive worklist dead-GPR check (handles callee-saved GPRs + CFG cycles via `seen` label map).
% local
% -spec xa_be_x64_pp_r2_dead_wl(integer(), any(), any(), any(), any(), any(), integer()) -> any().
xa_be_x64_pp_r2_dead_wl(R, Xs, Wl, Seen, LtM, SingleRetP, Fuel) ->
    case (Fuel =< 0) of
        true -> nil;
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> case (Wl =:= nil orelse Wl =:= []) of
                true -> true;
                false -> xa_be_x64_pp_r2_dead_wl(R, al_car(Wl), al_cdr(Wl), Seen, LtM, SingleRetP, Fuel)
            end;
            false -> Ins = al_car(Xs),
            Op = al_car(Ins),
            case (((Op =:= 2) andalso (al_nth(1, Ins) =:= R) andalso (not (al_nth(2, Ins) =:= R))) orelse
                ((Op =:= 4) andalso (al_nth(1, Ins) =:= R)) orelse
                ((Op =:= 1) andalso (al_nth(1, Ins) =:= R) andalso (not (al_nth(2, Ins) =:= R))) orelse
                ((Op =:= 14) andalso (al_nth(1, Ins) =:= R) andalso (not (al_nth(2, Ins) =:= R))) orelse
                (((Op =:= 135) orelse (Op =:= 261)) andalso
                    (al_nth(1, Ins) =:= R) andalso
                    (not (al_nth(2, Ins) =:= R))) orelse
                (((Op =:= 40) orelse (Op =:= 42) orelse (Op =:= 44) orelse (Op =:= 120) orelse (Op =:= 148)) andalso
                    (al_nth(1, Ins) =:= R) andalso
                    (not (al_nth(2, Ins) =:= R)) andalso
                    (not (al_nth(3, Ins) =:= R))) orelse
                ((Op =:= 19) andalso (al_nth(1, Ins) =:= R) andalso (not (R =:= 4))) orelse
                (((Op =:= 27) orelse (Op =:= 163)) andalso
                    (al_nth(1, Ins) =:= R) andalso
                    (al_nth(2, Ins) =:= R)) orelse
                ((Op =:= 140) andalso
                    (al_nth(2, Ins) =:= R) andalso
                    al_pairp(al_cdr(Xs)) andalso
                    (al_car(al_cdr(Xs)) =:= [141, R]))) of
                true -> case (Wl =:= nil orelse Wl =:= []) of
                    true -> true;
                    false -> xa_be_x64_pp_r2_dead_wl(R, al_car(Wl), al_cdr(Wl), Seen, LtM, SingleRetP, al_wrap((Fuel - 1)))
                end;
                false -> case ((Op =:= 19) andalso (not (al_nth(1, Ins) =:= R)) andalso (not (R =:= 4))) of
                    true -> xa_be_x64_pp_r2_dead_wl(R, al_cdr(Xs), Wl, Seen, LtM, SingleRetP, al_wrap((Fuel - 1)));
                    false -> case (((Op =:= 7) orelse (Op =:= 9)) andalso al_truthy(xa_be_x64_noreturn_rt_p(al_nth(1, Ins)))) of
                        true -> case ((R =:= 4) orelse (R =:= 5)) of
                            true -> nil;
                            false -> case ((not al_truthy(xa_be_x64_noreturn_rt0_p(al_nth(1, Ins)))) andalso
                                ((R =:= 1) orelse (R =:= 2) orelse (R =:= 6) orelse (R =:= 7) orelse (R =:= 8) orelse (R =:= 9))) of
                                true -> nil;
                                false -> case (Wl =:= nil orelse Wl =:= []) of
                                    true -> true;
                                    false -> xa_be_x64_pp_r2_dead_wl(R, al_car(Wl), al_cdr(Wl), Seen, LtM, SingleRetP, al_wrap((Fuel - 1)))
                                end
                            end
                        end;
                        false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                            true -> Lbl = al_nth(1, Ins),
                            case maps:is_key(Lbl, Seen) of
                                true ->
                                    case (Wl =:= nil orelse Wl =:= []) of
                                        true -> true;
                                        false -> xa_be_x64_pp_r2_dead_wl(R, al_car(Wl), al_cdr(Wl), Seen, LtM, SingleRetP, al_wrap((Fuel - 1)))
                                    end;
                                false ->
                                    T1 = maps:get(Lbl, LtM, nil),
                                    case (T1 =:= nil orelse T1 =:= []) of
                                        true -> nil;
                                        false -> xa_be_x64_pp_r2_dead_wl(R, T1, Wl, al_put(Seen, Lbl, true), LtM, SingleRetP, al_wrap((Fuel - 1)))
                                    end
                            end;
                            false -> case (Op =:= 0) of
                                true -> Lbl_1 = al_nth(1, Ins),
                                case maps:is_key(Lbl_1, Seen) of
                                    true ->
                                        case (Wl =:= nil orelse Wl =:= []) of
                                            true -> true;
                                            false -> xa_be_x64_pp_r2_dead_wl(R, al_car(Wl), al_cdr(Wl), Seen, LtM, SingleRetP, al_wrap((Fuel - 1)))
                                        end;
                                    false ->
                                        xa_be_x64_pp_r2_dead_wl(
                                            R,
                                            al_cdr(Xs),
                                            Wl,
                                            al_put(Seen, Lbl_1, true),
                                            LtM,
                                            SingleRetP,
                                            al_wrap((Fuel - 1))
                                        )
                                end;
                                false -> case ((Op =:= 50) orelse (Op =:= 51) orelse (Op =:= 191)) of
                                    true -> xa_be_x64_pp_r2_dead_wl(R, al_cdr(Xs), Wl, Seen, LtM, SingleRetP, al_wrap((Fuel - 1)));
                                    false -> case (Op =:= 21) of
                                        true -> case ((R =:= 6) orelse
                                            (R =:= 7) orelse
                                            (R =:= 9) orelse
                                            (R =:= 10) orelse
                                            (R =:= 11) orelse
                                            (al_truthy(SingleRetP) andalso
                                                ((R =:= 1) orelse (R =:= 8) orelse ((SingleRetP =:= sr1) andalso (R =:= 2))))) of
                                            true ->
                                                case (Wl =:= nil orelse Wl =:= []) of
                                                    true -> true;
                                                    false -> xa_be_x64_pp_r2_dead_wl(R, al_car(Wl), al_cdr(Wl), Seen, LtM, SingleRetP, al_wrap((Fuel - 1)))
                                                end;
                                            false -> nil
                                        end;
                                        false -> case (((Op =:= 5) orelse (Op =:= 6)) andalso (xa_list_len(Wl) < 24)) of
                                            true -> Lbl_2 = al_nth(2, Ins),
                                            case maps:is_key(Lbl_2, Seen) of
                                                true -> xa_be_x64_pp_r2_dead_wl(R, al_cdr(Xs), Wl, Seen, LtM, SingleRetP, al_wrap((Fuel - 1)));
                                                false ->
                                                    T1_1 = maps:get(Lbl_2, LtM, nil),
                                                    case (T1_1 =:= nil orelse T1_1 =:= []) of
                                                        true -> nil;
                                                        false ->
                                                            xa_be_x64_pp_r2_dead_wl(
                                                                R,
                                                                al_cdr(Xs),
                                                                al_cons(T1_1, Wl),
                                                                al_put(Seen, Lbl_2, true),
                                                                LtM,
                                                                SingleRetP,
                                                                al_wrap((Fuel - 1))
                                                            )
                                                    end
                                            end;
                                            false -> case ((Op =:= 5) orelse (Op =:= 6) orelse (Op =:= 9)) of
                                                true -> nil;
                                                false -> M = xa_be_x64_ccw_ins_gpr_mask(Ins),
                                                case ((M >= 0) andalso ((M band al_wrap((1 bsl (R band 63)))) =:= 0)) of
                                                    true -> xa_be_x64_pp_r2_dead_wl(R, al_cdr(Xs), Wl, Seen, LtM, SingleRetP, al_wrap((Fuel - 1)));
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
            end
        end
    end.

% local
% -spec xa_be_x64_pp_r2_dead_p(integer(), any(), any(), integer()) -> any().
xa_be_x64_pp_r2_dead_p(R, Xs, LtM, Fuel) ->
    xa_be_x64_pp_r2_dead_wl(R, Xs, nil, #{}, LtM, nil, al_wrap((Fuel * 3))).

% -spec xa_be_x64_pp_r2_dead_sr_p(integer(), any(), any(), any(), integer()) -> any().
xa_be_x64_pp_r2_dead_sr_p(R, Xs, LtM, SingleRetP, Fuel) ->
    xa_be_x64_pp_r2_dead_wl(R, Xs, nil, #{}, LtM, SingleRetP, al_wrap((Fuel * 3))).

%% Scan up to `fuel` non-clobbering XMM ops after `(152 15 s) (101 15 15)` for a redundant `(152 15 s)` with `xmm15` hi-dead.
% local
% -spec xa_be_x64_pp_drop_dup_x15(integer(), any(), integer(), any()) -> any().
xa_be_x64_pp_drop_dup_x15(S, Xs, Fuel, Mid) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 152) andalso
                (al_nth(1, Ins) =:= 15) andalso
                (al_nth(2, Ins) =:= S) andalso
                al_truthy(xa_be_x64_pp_xmm_hi_dead_m(32768, al_cdr(Xs), 16))) of
                true -> al_cons(Mid, al_cdr(Xs));
                false -> case (((Op =:= 95) orelse (Op =:= 97)) andalso
                    (not (al_nth(1, Ins) =:= 15)) andalso
                    (not (al_nth(1, Ins) =:= S))) of
                    true -> xa_be_x64_pp_drop_dup_x15(S, al_cdr(Xs), al_wrap((Fuel - 1)), al_cons(Ins, Mid));
                    false -> case (((Op =:= 86) orelse
                            (Op =:= 87) orelse
                            (Op =:= 88) orelse
                            (Op =:= 89) orelse
                            (Op =:= 90) orelse
                            (Op =:= 94) orelse
                            (Op =:= 99) orelse
                            (Op =:= 100) orelse
                            (Op =:= 101) orelse
                            (Op =:= 102) orelse
                            (Op =:= 152) orelse
                            (Op =:= 194) orelse
                            (Op =:= 208) orelse
                            (Op =:= 209) orelse
                            (Op =:= 262)) andalso
                        (not (al_nth(1, Ins) =:= 15)) andalso
                        (not (al_nth(1, Ins) =:= S))) of
                        true -> xa_be_x64_pp_drop_dup_x15(S, al_cdr(Xs), al_wrap((Fuel - 1)), al_cons(Ins, Mid));
                        false -> case ((Op =:= 96) orelse (Op =:= 98)) of
                            true -> xa_be_x64_pp_drop_dup_x15(S, al_cdr(Xs), al_wrap((Fuel - 1)), al_cons(Ins, Mid));
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Exact 16-bit bitmask straight-line XMM upper-lane dead check (tracks every `(152 d s)` copy into bitmask `mk`;
%% succeeds ONLY when every bit in `mk` is fully overwritten before any packed/upper-lane read!).
% local
% -spec xa_be_x64_pp_xmm_hi_dead_m(integer(), any(), integer()) -> any().
xa_be_x64_pp_xmm_hi_dead_m(Mk, Xs, Fuel) ->
    case (Mk =:= 0) of
        true -> true;
        false -> case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
            true -> nil;
            false -> Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 95) orelse (Op =:= 97)) of
                true -> xa_be_x64_pp_xmm_hi_dead_m(
                    (Mk band (65535 bxor al_wrap((1 bsl (al_nth(1, Ins) band 63))))),
                    al_cdr(Xs),
                    al_wrap((Fuel - 1))
                );
                false -> case (Op =:= 152) of
                    true -> D = al_nth(1, Ins),
                    S = al_nth(2, Ins),
                    Db = al_wrap((1 bsl (D band 63))),
                    Sb = al_wrap((1 bsl (S band 63))),
                    Mk1 = case (not ((Mk band Sb) =:= 0)) of
                        true -> (Mk bor Db);
                        false -> (Mk band (65535 bxor Db))
                    end,
                    xa_be_x64_pp_xmm_hi_dead_m(Mk1, al_cdr(Xs), al_wrap((Fuel - 1)));
                    false -> case ((Op =:= 86) orelse
                        (Op =:= 87) orelse
                        (Op =:= 88) orelse
                        (Op =:= 89) orelse
                        (Op =:= 90) orelse
                        (Op =:= 94) orelse
                        (Op =:= 96) orelse
                        (Op =:= 262)) of
                        true -> xa_be_x64_pp_xmm_hi_dead_m(Mk, al_cdr(Xs), al_wrap((Fuel - 1)));
                        false -> case (Op =:= 101) of
                            true -> Db_1 = al_wrap((1 bsl (al_nth(1, Ins) band 63))),
                            xa_be_x64_pp_xmm_hi_dead_m((Mk band (65535 bxor Db_1)), al_cdr(Xs), al_wrap((Fuel - 1)));
                            false -> case ((Op =:= 99) orelse
                                (Op =:= 100) orelse
                                (Op =:= 102) orelse
                                (Op =:= 194) orelse
                                (Op =:= 208) orelse
                                (Op =:= 209)) of
                                true -> case (not ((Mk band (al_wrap((1 bsl (al_nth(1, Ins) band 63))) bor al_wrap((1 bsl (al_nth(2, Ins) band 63))))) =:= 0)) of
                                    true -> nil;
                                    false -> xa_be_x64_pp_xmm_hi_dead_m(Mk, al_cdr(Xs), al_wrap((Fuel - 1)))
                                end;
                                false -> case (Op =:= 98) of
                                    true -> case (not ((Mk band al_wrap((1 bsl (al_nth(3, Ins) band 63)))) =:= 0)) of
                                        true -> nil;
                                        false -> xa_be_x64_pp_xmm_hi_dead_m(Mk, al_cdr(Xs), al_wrap((Fuel - 1)))
                                    end;
                                    false -> case ((Op =:= 0) orelse (Op =:= 50) orelse (Op =:= 51) orelse (Op =:= 191)) of
                                        true -> xa_be_x64_pp_xmm_hi_dead_m(Mk, al_cdr(Xs), al_wrap((Fuel - 1)));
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

%% Standalone R2 post-liveness micro-peephole loop; tracks `chg` so `xa-be-x64-pp-r2-pass` preserves pointer identity when unchanged.
% -spec xa_be_x64_pp_r2_loop_ex3(any(), any(), any(), any(), any(), integer(), any(), any(), any()) -> any().
xa_be_x64_pp_r2_loop_ex3(Xs, LtM, RefM, St32M, LposM, CurI, SingleRetP, Acc, Chg) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> lists:reverse(Acc);
    false -> nil
end, Chg);
        false ->
            Ins = al_car(Xs),
            R1 = al_cdr(Xs),
            DeadSc = case (al_car(Ins) =:= 140) of
                true ->
                    case (is_list(R1) andalso R1 =/= []) of
                        true ->
                            case (al_car(al_car(R1)) =:= 141) of
                                true ->
                                    case (al_nth(2, Ins) =:= al_nth(1, al_car(R1))) of
                                        true ->
                                            xa_be_x64_pp_r2_dead_sr_p(al_nth(2, Ins), al_cdr(R1), LtM, SingleRetP, 40);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            case al_truthy(DeadSc) of
                true ->
                    xa_be_x64_pp_r2_loop_ex3(
                        al_cdr(R1),
                        LtM,
                        RefM,
                        St32M,
                        LposM,
                        al_wrap((CurI + 2)),
                        SingleRetP,
                        Acc,
                        true
                    );
                false ->
                    M = xa_be_x64_pp_try_r2_ex3(Ins, R1, LtM, RefM, St32M, LposM, CurI, SingleRetP),
                    case (not (M =:= nil orelse M =:= [])) of
                        true ->
                            xa_be_x64_pp_r2_loop_ex3(
                                al_cdr(M),
                                LtM,
                                RefM,
                                St32M,
                                LposM,
                                al_wrap((CurI + xa_be_x64_pp_r2_adv_cnt(Xs, al_cdr(M), 0))),
                                SingleRetP,
                                (al_car(M) ++ Acc),
                                true
                            );
                        false ->
                            xa_be_x64_pp_r2_loop_ex3(
                                R1,
                                LtM,
                                RefM,
                                St32M,
                                LposM,
                                al_wrap((CurI + 1)),
                                SingleRetP,
                                al_cons(Ins, Acc),
                                Chg
                            )
                    end
            end
    end.

% local
% -spec xa_be_x64_pp_r2_adv_cnt(any(), any(), integer()) -> integer().
xa_be_x64_pp_r2_adv_cnt(Xs, Tail, K) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Xs =:= Tail)) of
        true -> K;
        false -> xa_be_x64_pp_r2_adv_cnt(al_cdr(Xs), Tail, al_wrap((K + 1)))
    end.

xa_be_x64_pp_r2_loop_ex2(Xs, LtM, RefM, St32M, SingleRetP, Acc, Chg) ->
    xa_be_x64_pp_r2_loop_ex3(Xs, LtM, RefM, St32M, nil, 0, SingleRetP, Acc, Chg).

xa_be_x64_pp_r2_loop_ex(Xs, LtM, RefM, SingleRetP, Acc, Chg) ->
    xa_be_x64_pp_r2_loop_ex2(Xs, LtM, RefM, nil, SingleRetP, Acc, Chg).

xa_be_x64_pp_r2_loop(Xs, LtM, Acc, Chg) ->
    xa_be_x64_pp_r2_loop_ex(Xs, LtM, nil, nil, Acc, Chg).

% local
% -spec xa_be_x64_hb_pure_op_p(integer()) -> any().
xa_be_x64_hb_pure_op_p(Op) ->
    ((Op =:= 1) orelse
        (Op =:= 2) orelse
        (Op =:= 4) orelse
        (Op =:= 10) orelse
        (Op =:= 11) orelse
        (Op =:= 12) orelse
        (Op =:= 13) orelse
        (Op =:= 14) orelse
        (Op =:= 22) orelse
        (Op =:= 23) orelse
        (Op =:= 24) orelse
        (Op =:= 25) orelse
        (Op =:= 26) orelse
        (Op =:= 27) orelse
        (Op =:= 28) orelse
        (Op =:= 263) orelse
        (Op =:= 34) orelse
        (Op =:= 35) orelse
        (Op =:= 36) orelse
        (Op =:= 38) orelse
        (Op =:= 40) orelse
        (Op =:= 42) orelse
        (Op =:= 44) orelse
        (Op =:= 61) orelse
        (Op =:= 62) orelse
        (Op =:= 120) orelse
        (Op =:= 135) orelse
        (Op =:= 140) orelse
        (Op =:= 141) orelse
        (Op =:= 143) orelse
        (Op =:= 261) orelse
        (Op =:= 145) orelse
        (Op =:= 148)).

%% Collect labels referenced indirectly (`15/16/17/47/180`) so `R15-C` never crosses them.
% local
xa_be_x64_hb_ind_lbls(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            M1 = case ((Op =:= 47) orelse (Op =:= 17)) of
                true -> al_put(M, al_nth(1, Ins), true);
                false -> case ((Op =:= 15) orelse (Op =:= 16) orelse (Op =:= 180)) of
                    true -> al_put(M, al_nth(2, Ins), true);
                    false -> M
                end
            end,
            xa_be_x64_hb_ind_lbls(al_cdr(Xs), M1)
    end.

%% Scan up to `rem` ops after `(0 L)` for `(1 d s)` preceded by pure ops / side-exit branches / unref local labels `P`.
%% Returns `(list d s rev-P post-copy)` or nil.
% local
% -spec xa_be_x64_hb_match_hdr(any(), any(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_be_x64_hb_match_hdr(Lbl, Xs, Rem, RevP, LtM, RefM, IndM, NoMvRetP, UnrefOkP) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Rem < 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 1) andalso
                (not (al_nth(1, Ins) =:= al_nth(2, Ins))) andalso
                (not (al_nth(1, Ins) =:= 4)) andalso
                (not (al_nth(1, Ins) =:= 5)) andalso
                (not (al_nth(2, Ins) =:= 4)) andalso
                (not (al_nth(2, Ins) =:= 5)) andalso
                al_truthy(xa_be_x64_hb_p_ok(RevP, al_nth(1, Ins), al_nth(2, Ins), Lbl, LtM, RefM, IndM, NoMvRetP, UnrefOkP)) andalso
                al_truthy(xa_be_x64_pp_r2_dead_sr_p(al_nth(2, Ins), al_cdr(Xs), LtM, NoMvRetP, 96))) of
                true -> [al_nth(1, Ins), al_nth(2, Ins), RevP, al_cdr(Xs)];
                false -> case ((Rem > 0) andalso
                    (al_truthy(xa_be_x64_hb_pure_op_p(Op)) orelse
                        (Op =:= 5) orelse
                        (Op =:= 6) orelse
                        (Op =:= 51) orelse
                        (Op =:= 191) orelse
                        (al_truthy(UnrefOkP) andalso
                            (Op =:= 0) andalso
                            al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins))) andalso
                            (not maps:is_key(al_nth(1, Ins), RefM)) andalso
                            (not maps:is_key(al_nth(1, Ins), IndM))))) of
                    true -> xa_be_x64_hb_match_hdr(
                        Lbl,
                        al_cdr(Xs),
                        al_wrap((Rem - 1)),
                        al_cons(Ins, RevP),
                        LtM,
                        RefM,
                        IndM,
                        NoMvRetP,
                        UnrefOkP
                    );
                    false -> nil
                end
            end
    end.

% local
% -spec xa_be_x64_hb_p_ok(any(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_be_x64_hb_p_ok(RevP, D, S, Lbl, LtM, RefM, IndM, NoMvRetP, UnrefOkP) ->
    case (RevP =:= nil orelse RevP =:= []) of
        true -> true;
        false ->
            Ins = al_car(RevP),
            Op = al_car(Ins),
            Dsm = (al_wrap((1 bsl (D band 63))) bor al_wrap((1 bsl (S band 63)))),
            case ((Op =:= 51) orelse (Op =:= 191)) of
                true -> xa_be_x64_hb_p_ok(al_cdr(RevP), D, S, Lbl, LtM, RefM, IndM, NoMvRetP, UnrefOkP);
                false -> case (al_truthy(UnrefOkP) andalso
                    (Op =:= 0) andalso
                    al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins))) andalso
                    (not maps:is_key(al_nth(1, Ins), RefM)) andalso
                    (not maps:is_key(al_nth(1, Ins), IndM))) of
                    true -> xa_be_x64_hb_p_ok(al_cdr(RevP), D, S, Lbl, LtM, RefM, IndM, NoMvRetP, UnrefOkP);
                    false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                        true -> T0 = al_nth(2, Ins),
                        Txs = maps:get(T0, LtM, nil),
                        case ((not (T0 =:= Lbl)) andalso
                            (not (Txs =:= nil orelse Txs =:= [])) andalso
                            al_truthy(xa_be_x64_pp_r2_dead_sr_p(D, Txs, LtM, NoMvRetP, 64))) of
                            true -> xa_be_x64_hb_p_ok(al_cdr(RevP), D, S, Lbl, LtM, RefM, IndM, NoMvRetP, UnrefOkP);
                            false -> nil
                        end;
                        false -> case al_truthy(xa_be_x64_hb_pure_op_p(Op)) of
                            true -> M = xa_be_x64_ccw_ins_gpr_mask(Ins),
                            case ((M >= 0) andalso ((M band Dsm) =:= 0)) of
                                true -> xa_be_x64_hb_p_ok(al_cdr(RevP), D, S, Lbl, LtM, RefM, IndM, NoMvRetP, UnrefOkP);
                                false -> nil
                            end;
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Match `0..2` pure ops not touching `d`/`s` followed by `(5|6 cc lbl)` or `(7|8 lbl)`; returns `(list rev-Q j-ins rest)` or nil.
% local
% -spec xa_be_x64_hb_match_bounce(any(), integer(), integer(), any(), integer(), any()) -> any().
xa_be_x64_hb_match_bounce(Xs, D, S, Lbl, Rem, RevQ) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (((Op =:= 5) orelse (Op =:= 6)) andalso (al_nth(2, Ins) =:= Lbl)) of
                true -> [RevQ, Ins, al_cdr(Xs)];
                false -> case (((Op =:= 7) orelse (Op =:= 8)) andalso (al_nth(1, Ins) =:= Lbl)) of
                    true -> [RevQ, Ins, al_cdr(Xs)];
                    false -> case ((Rem > 0) andalso
                        al_truthy(xa_be_x64_hb_pure_op_p(Op)) andalso
                        al_truthy(begin
                            M = xa_be_x64_ccw_ins_gpr_mask(Ins),
                            ((M >= 0) andalso
                                ((M band (al_wrap((1 bsl (D band 63))) bor al_wrap((1 bsl (S band 63))))) =:= 0))
                        end)) of
                        true -> xa_be_x64_hb_match_bounce(al_cdr(Xs), D, S, Lbl, al_wrap((Rem - 1)), al_cons(Ins, RevQ));
                        false -> nil
                    end
                end
            end
    end.

%% True when `ir` contains at least one `(1 s d); Q; (jcc|jmp lbl)` bounce site.
% local
% -spec xa_be_x64_hb_has_bounce_p(any(), integer(), integer(), any()) -> any().
xa_be_x64_hb_has_bounce_p(Xs, D, S, Lbl) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            case ((al_car(Ins) =:= 1) andalso
                (al_nth(1, Ins) =:= S) andalso
                (al_nth(2, Ins) =:= D) andalso
                (not al_null(xa_be_x64_hb_match_bounce(al_cdr(Xs), D, S, Lbl, 2, nil)))) of
                true -> true;
                false -> xa_be_x64_hb_has_bounce_p(al_cdr(Xs), D, S, Lbl)
            end
    end.

%% Find first non-entry local label `(0 lbl)` with matching header `(1 d s)` and >= 1 bounce site.
% local
% -spec xa_be_x64_hb_find(any(), any(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_be_x64_hb_find(Xs, FullIr, SeenAny, LtM, RefM, IndM, DoneM, NoMvRetP, UnrefOkP) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            case ((al_car(Ins) =:= 0) andalso
                (SeenAny > 0) andalso
                al_truthy(xa_be_x64_peep_local_lbl_p(al_nth(1, Ins))) andalso
                (not maps:is_key(al_nth(1, Ins), IndM)) andalso
                (not maps:is_key(al_nth(1, Ins), DoneM))) of
                true ->
                    Lbl = al_nth(1, Ins),
                    Hm = xa_be_x64_hb_match_hdr(Lbl, al_cdr(Xs), 5, nil, LtM, RefM, IndM, NoMvRetP, UnrefOkP),
                    case ((not (Hm =:= nil orelse Hm =:= [])) andalso
                        al_truthy(xa_be_x64_hb_has_bounce_p(FullIr, al_nth(0, Hm), al_nth(1, Hm), Lbl))) of
                        true -> al_cons(Lbl, Hm);
                        false -> xa_be_x64_hb_find(al_cdr(Xs), FullIr, 1, LtM, RefM, IndM, DoneM, NoMvRetP, UnrefOkP)
                    end;
                false -> xa_be_x64_hb_find(al_cdr(Xs), FullIr, 1, LtM, RefM, IndM, DoneM, NoMvRetP, UnrefOkP)
            end
    end.

%% Rewrite side-exit branches in `P` (forward order) where `s` is live at `T`, accumulating cold stubs `(0 T_fix) (1 s d) (7 T)`.
%% Always emit near rel32 `jcc` (`op 5`) for appended stubs so `op 6` (`jcc-s`) never overflows `rel8`.
% local
% -spec xa_be_x64_hb_rw_p(any(), integer(), integer(), any(), integer(), any(), any(), any(), any()) -> any().
xa_be_x64_hb_rw_p(Ps, D, S, Lbl, K, LtM, NoMvRetP, PAcc, StubsAcc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(lists:reverse(PAcc), lists:reverse(StubsAcc));
        false ->
            Ins = al_car(Ps),
            Op = al_car(Ins),
            case (((Op =:= 5) orelse (Op =:= 6)) andalso
                (not al_truthy(xa_be_x64_pp_r2_dead_sr_p(S, maps:get(al_nth(2, Ins), LtM, nil), LtM, NoMvRetP, 64)))) of
                true ->
                    Flbl = (".L" ++ al_str(Lbl) ++ "_r15hbf" ++ al_str(K)),
                    case maps:is_key(Flbl, LtM) of
                        true -> nil;
                        false ->
                            Nins = [5, al_nth(1, Ins), Flbl],
                            St = [[7, al_nth(2, Ins)], [1, S, D], [0, Flbl]],
                            xa_be_x64_hb_rw_p(
                                al_cdr(Ps),
                                D,
                                S,
                                Lbl,
                                al_wrap((K + 1)),
                                LtM,
                                NoMvRetP,
                                al_cons(Nins, PAcc),
                                xa_append_fast(St, StubsAcc)
                            )
                    end;
                false -> xa_be_x64_hb_rw_p(al_cdr(Ps), D, S, Lbl, K, LtM, NoMvRetP, al_cons(Ins, PAcc), StubsAcc)
            end
    end.

%% Pass 1: hoist `(1 d s)` between `(0 lbl)` and 16B-aligned `(0 lbl_in)`, emitting rewritten `P'`.
% local
% -spec xa_be_x64_hb_rw_hdr(any(), any(), any(), integer(), integer(), integer(), any(), any()) -> any().
xa_be_x64_hb_rw_hdr(Xs, Lbl, LblIn, D, S, Plen, NewP, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            case ((al_car(Ins) =:= 0) andalso (al_nth(1, Ins) =:= Lbl)) of
                true ->
                    After = xa_be_x64_hb_drop_n(al_cdr(Xs), al_wrap((Plen + 1))),
                    Hdr = xa_append_fast([Ins, [1, D, S], [51], [0, LblIn]], NewP),
                    xa_append_fast(lists:reverse(Acc), xa_append_fast(Hdr, After));
                false -> xa_be_x64_hb_rw_hdr(al_cdr(Xs), Lbl, LblIn, D, S, Plen, NewP, al_cons(Ins, Acc))
            end
    end.

% local
% -spec xa_be_x64_hb_drop_n(any(), integer()) -> any().
xa_be_x64_hb_drop_n(Xs, N) ->
    case ((N =< 0) orelse (Xs =:= nil orelse Xs =:= [])) of
        true -> Xs;
        false -> xa_be_x64_hb_drop_n(al_cdr(Xs), al_wrap((N - 1)))
    end.

%% Widen short `rel8` branches (`6 -> 5`, `8 -> 7`) so inserted header/alignment/sunk bytes never overflow `rel8`.
% local
xa_be_x64_hb_widen_ins(Ins) ->
    Op = al_car(Ins),
    case (Op =:= 6) of
        true -> [5, al_nth(1, Ins), al_nth(2, Ins)];
        false -> case (Op =:= 8) of
            true -> [7, al_nth(1, Ins)];
            false -> Ins
        end
    end.

%% Pass 2: rewrite all `(1 s d); Q; (5|6|7|8 ... lbl)` bounce sites to `Q; (5|7 ... lbl_in) [sunk (1 s d)]` and widen short branches.
% local
% -spec xa_be_x64_hb_rw_bounces(any(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_be_x64_hb_rw_bounces(Xs, D, S, Lbl, LblIn, LtM, NoMvRetP, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            case ((al_car(Ins) =:= 1) andalso (al_nth(1, Ins) =:= S) andalso (al_nth(2, Ins) =:= D)) of
                true ->
                    Bm = xa_be_x64_hb_match_bounce(al_cdr(Xs), D, S, Lbl, 2, nil),
                    case (Bm =:= nil orelse Bm =:= []) of
                        true -> xa_be_x64_hb_rw_bounces(al_cdr(Xs), D, S, Lbl, LblIn, LtM, NoMvRetP, al_cons(Ins, Acc));
                        false ->
                            RevQ = al_nth(0, Bm),
                            Jins = al_nth(1, Bm),
                            Rest = al_nth(2, Bm),
                            Jop = al_car(Jins),
                            Nj = case ((Jop =:= 5) orelse (Jop =:= 6)) of
                                true -> [5, al_nth(1, Jins), LblIn];
                                false -> [7, LblIn]
                            end,
                            NeedSink = (((Jop =:= 5) orelse (Jop =:= 6)) andalso
                                (not al_truthy(xa_be_x64_pp_r2_dead_sr_p(S, Rest, LtM, NoMvRetP, 64)))),
                            A1 = xa_append_fast(RevQ, Acc),
                            A2 = al_cons(Nj, A1),
                            A3 = case al_truthy(NeedSink) of
                                true -> al_cons([1, S, D], A2);
                                false -> A2
                            end,
                            xa_be_x64_hb_rw_bounces(Rest, D, S, Lbl, LblIn, LtM, NoMvRetP, A3)
                    end;
                false ->
                    xa_be_x64_hb_rw_bounces(
                        al_cdr(Xs),
                        D,
                        S,
                        Lbl,
                        LblIn,
                        LtM,
                        NoMvRetP,
                        al_cons(xa_be_x64_hb_widen_ins(Ins), Acc)
                    )
            end
    end.

%% True when `ir` ends in an unconditional terminator (`ret`/`jmp`/`noreturn call`) with no trailing label so appended cold stubs cannot be fallen into.
% local
xa_be_x64_hb_ends_term_p(Xs, LastOp, LastArg) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            case (LastOp =:= 21) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (LastOp =:= 7) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (LastOp =:= 8) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case (LastOp =:= 9) of true -> xa_be_x64_noreturn_rt_p(LastArg); false -> nil end
                            end
                    end
            end;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 50) orelse
                (Op =:= 51) orelse
                (Op =:= 191) orelse
                ((Op =:= 75) andalso (LastOp =:= 9) andalso al_truthy(xa_be_x64_noreturn_rt_p(LastArg)))) of
                true -> xa_be_x64_hb_ends_term_p(al_cdr(Xs), LastOp, LastArg);
                false ->
                    xa_be_x64_hb_ends_term_p(
                        al_cdr(Xs),
                        Op,
                        case al_pairp(al_cdr(Ins)) of
                            true -> al_nth(1, Ins);
                            false -> nil
                        end
                    )
            end
    end.

% local
% -spec xa_be_x64_pp_r2_hdr_bounce_loop(any(), any(), any(), any(), integer()) -> any().
xa_be_x64_pp_r2_hdr_bounce_loop(Ir, NoMvRetP, UnrefOkP, DoneM, Rem) ->
    case ((Rem =< 0) orelse (Ir =:= nil orelse Ir =:= [])) of
        true -> Ir;
        false ->
            LtM = xa_be_x64_pp_lbl_tails(Ir, #{}),
            RefM = xa_be_x64_pp_ref_lbls(Ir, #{}),
            IndM = xa_be_x64_hb_ind_lbls(Ir, #{}),
            Hit = xa_be_x64_hb_find(Ir, Ir, 0, LtM, RefM, IndM, DoneM, NoMvRetP, UnrefOkP),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> Ir;
                false ->
                    Lbl = al_nth(0, Hit),
                    D = al_nth(1, Hit),
                    S = al_nth(2, Hit),
                    RevP = al_nth(3, Hit),
                    LblIn = (".L" ++ al_str(Lbl) ++ "_r15hb"),
                    case maps:is_key(LblIn, LtM) of
                        true ->
                            xa_be_x64_pp_r2_hdr_bounce_loop(
                                Ir,
                                NoMvRetP,
                                UnrefOkP,
                                al_put(DoneM, Lbl, true),
                                al_wrap((Rem - 1))
                            );
                        false ->
                            Pr = xa_be_x64_hb_rw_p(lists:reverse(RevP), D, S, Lbl, 0, LtM, NoMvRetP, nil, nil),
                            case ((Pr =:= nil orelse Pr =:= []) orelse
                                (al_pairp(al_cdr(Pr)) andalso (not al_truthy(xa_be_x64_hb_ends_term_p(Ir, -1, nil))))) of
                                true ->
                                    xa_be_x64_pp_r2_hdr_bounce_loop(
                                        Ir,
                                        NoMvRetP,
                                        UnrefOkP,
                                        al_put(DoneM, Lbl, true),
                                        al_wrap((Rem - 1))
                                    );
                                false ->
                                    Ir1 = xa_be_x64_hb_rw_hdr(Ir, Lbl, LblIn, D, S, xa_list_len(RevP), al_car(Pr), nil),
                                    Ir1b = case al_null(al_cdr(Pr)) of
                                        true -> Ir1;
                                        false -> xa_append_fast(Ir1, al_cdr(Pr))
                                    end,
                                    Lt1 = xa_be_x64_pp_lbl_tails(Ir1b, #{}),
                                    Ir2 = xa_be_x64_hb_rw_bounces(Ir1b, D, S, Lbl, LblIn, Lt1, NoMvRetP, nil),
                                    xa_be_x64_pp_r2_hdr_bounce_loop(
                                        Ir2,
                                        NoMvRetP,
                                        UnrefOkP,
                                        al_put(al_put(DoneM, Lbl, true), LblIn, true),
                                        al_wrap((Rem - 1))
                                    )
                            end
                    end
            end
    end.

%% Fold `(1 tmp x) (34 tmp k) (23 x tmp)` (`k in 4..16`) into 1-insn `(77 x x (2^k+1))` when `tmp` and post-add flags are dead.
% local
xa_be_x64_pp_try_mul2k1(Ins, R1, LtM, NoMvRetP) ->
    case ((not (al_nth(1, Ins) =:= al_nth(2, Ins))) andalso
        (not (al_nth(1, Ins) =:= 4)) andalso
        (not (al_nth(1, Ins) =:= 5)) andalso
        (is_list(R1) andalso R1 =/= []) andalso
        (al_car(al_car(R1)) =:= 34) andalso
        (al_nth(1, al_car(R1)) =:= al_nth(1, Ins)) andalso
        is_number(al_nth(2, al_car(R1))) andalso
        (al_nth(2, al_car(R1)) >= 4) andalso
        (al_nth(2, al_car(R1)) =< 16) andalso
        al_pairp(al_cdr(R1)) andalso
        (al_car(al_car(al_cdr(R1))) =:= 23) andalso
        (al_nth(1, al_car(al_cdr(R1))) =:= al_nth(2, Ins)) andalso
        (al_nth(2, al_car(al_cdr(R1))) =:= al_nth(1, Ins)) andalso
        al_truthy(xa_be_x64_pp_r2_flags_dead_p(al_cdr(al_cdr(R1)), 16)) andalso
        al_truthy(xa_be_x64_pp_r2_dead_sr_p(al_nth(1, Ins), al_cdr(al_cdr(R1)), LtM, NoMvRetP, 40))) of
        true ->
            al_cons([
    [
        77,
        al_nth(2, Ins),
        al_nth(2, Ins),
        al_wrap((al_wrap((1 bsl (al_nth(2, al_car(R1)) band 63))) + 1))
    ]
], al_cdr(al_cdr(R1)));
        false -> nil
    end.

%% Scan a single-block straight-line MIR body for `(used-mask . kcount-map)` of repeated `(4 11 K); (76 cc d 11)` pairs.
% local
xa_be_x64_pp_cmov_scan(Xs, Um, Cm, NoMvRetP) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            Rest = al_cdr(Xs),
            case ((Op =:= 21) andalso (Rest =:= nil orelse Rest =:= [])) of
                true -> al_cons(Um, Cm);
                false -> case ((Op =:= 0) orelse
                    (Op =:= 5) orelse
                    (Op =:= 6) orelse
                    (Op =:= 7) orelse
                    (Op =:= 8) orelse
                    (Op =:= 9) orelse
                    (Op =:= 18) orelse
                    (Op =:= 19) orelse
                    (Op =:= 21)) of
                    true -> nil;
                    false -> M = xa_be_x64_ccw_ins_gpr_mask(Ins),
                    case (M < 0) of
                        true -> nil;
                        false ->
                            Um1 = (Um bor M),
                            Cm1 = case ((Op =:= 4) andalso
                                (al_nth(1, Ins) =:= 11) andalso
                                is_number(al_nth(2, Ins)) andalso
                                al_truthy(xa_be_x64_i32_fits(al_nth(2, Ins))) andalso
                                (is_list(Rest) andalso Rest =/= []) andalso
                                (al_car(al_car(Rest)) =:= 76) andalso
                                (al_nth(3, al_car(Rest)) =:= 11) andalso
                                (not (al_nth(2, al_car(Rest)) =:= 11)) andalso
                                al_truthy(xa_be_x64_pp_r2_dead_sr_p(11, al_cdr(Rest), #{}, NoMvRetP, 48))) of
                                true ->
                                    K = al_nth(2, Ins),
                                    al_put(Cm, K, al_wrap((case maps:is_key(K, Cm) of
    true -> maps:get(K, Cm, nil);
    false -> 0
end + 1)));
                                false -> Cm
                            end,
                            xa_be_x64_pp_cmov_scan(Rest, Um1, Cm1, NoMvRetP)
                    end
                end
            end
    end.

%% Assign unused scratch GPRs from `cands` to constants with count >= 2 in `cm`; returns `(cons kreg-map init-rev)`.
% local
xa_be_x64_pp_cmov_assign(Ks, Cm, Um, Cands, FdP, Krm, Inits) ->
    case ((Ks =:= nil orelse Ks =:= []) orelse (Cands =:= nil orelse Cands =:= [])) of
        true -> al_cons(Krm, Inits);
        false ->
            K = al_car(Ks),
            case (maps:get(K, Cm, nil) < 2) of
                true -> xa_be_x64_pp_cmov_assign(al_cdr(Ks), Cm, Um, Cands, FdP, Krm, Inits);
                false ->
                    U = al_car(Cands),
                    case (not ((Um band al_wrap((1 bsl (U band 63)))) =:= 0)) of
                        true -> xa_be_x64_pp_cmov_assign(Ks, Cm, Um, al_cdr(Cands), FdP, Krm, Inits);
                        false ->
                            InitI = case ((K =:= 0) andalso al_truthy(FdP)) of
                                true -> [163, U, U];
                                false -> [4, U, K]
                            end,
                            xa_be_x64_pp_cmov_assign(
                                al_cdr(Ks),
                                Cm,
                                Um,
                                al_cdr(Cands),
                                FdP,
                                al_put(Krm, K, U),
                                al_cons(InitI, Inits)
                            )
                    end
            end
    end.

%% Rewrite `(4 11 K); (76 cc d 11)` to `(76 cc d kreg)` across a single-block body using `krm`.
% local
xa_be_x64_pp_cmov_rw(Xs, Krm, NoMvRetP, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            Rest = al_cdr(Xs),
            case ((Op =:= 4) andalso
                (al_nth(1, Ins) =:= 11) andalso
                maps:is_key(al_nth(2, Ins), Krm) andalso
                (is_list(Rest) andalso Rest =/= []) andalso
                (al_car(al_car(Rest)) =:= 76) andalso
                (al_nth(3, al_car(Rest)) =:= 11) andalso
                (not (al_nth(2, al_car(Rest)) =:= 11)) andalso
                al_truthy(xa_be_x64_pp_r2_dead_sr_p(11, al_cdr(Rest), #{}, NoMvRetP, 48))) of
                true ->
                    Ci = al_car(Rest),
                    U = maps:get(al_nth(2, Ins), Krm, nil),
                    xa_be_x64_pp_cmov_rw(
                        al_cdr(Rest),
                        Krm,
                        NoMvRetP,
                        al_cons([76, al_nth(1, Ci), al_nth(2, Ci), U], Acc)
                    );
                false -> xa_be_x64_pp_cmov_rw(Rest, Krm, NoMvRetP, al_cons(Ins, Acc))
            end
    end.

%% Hoist repeated `cmovcc` immediate loads (`>= 2` uses of `mov $K, %r11; cmovcc %r11, dst`) into free volatile GPRs.
% local
xa_be_x64_pp_hoist_cmov_consts(Ir, NoMvRetP) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse
        (not (al_car(al_car(Ir)) =:= 0)) orelse
        al_null(al_cdr(Ir))) of
        true -> Ir;
        false ->
            Hdr = al_car(Ir),
            Body = al_cdr(Ir),
            Sc = xa_be_x64_pp_cmov_scan(Body, 0, #{}, NoMvRetP),
            case ((Sc =:= nil orelse Sc =:= []) orelse (al_len(al_cdr(Sc)) =:= 0)) of
                true -> Ir;
                false ->
                    Cands = case al_truthy(NoMvRetP) of
                        true -> [9, 8, 10];
                        false -> [9, 10]
                    end,
                    FdP = xa_be_x64_pp_r2_flags_dead_p(Body, 16),
                    Asg = xa_be_x64_pp_cmov_assign(maps:keys(al_cdr(Sc)), al_cdr(Sc), al_car(Sc), Cands, FdP, #{}, nil),
                    case (al_len(al_car(Asg)) =:= 0) of
                        true -> Ir;
                        false -> al_cons(Hdr, xa_rev_prepend(al_cdr(Asg), xa_be_x64_pp_cmov_rw(Body, al_car(Asg), NoMvRetP, nil)))
                    end
            end
    end.

%% R17-6: Exact-liveness `select(cmp, 0|1, 1|0) -> cmp; setcc d; movzx d` (called from `xa-be-x64-lv-rw-extra` in `opts_a2`).
%% Matches `(4 d k1); cmp(10|22|28 a b); (4 t k2); (76 cc d t)` with `{k1,k2}=={0,1}`, `cmp` not touching `d`,
%% flag-preserving `op 4` (`mov-ri`, NEVER flag-clobbering `op 163`!), and both `t` and RFLAGS provably dead in `l_mi`.
xa_be_x64_lv_fold_cmov_bool(Ins, Rem, Out, OutLives, LblToBid, LiveInM, CallArityM, RetMask) ->
    D = al_nth(1, Ins),
    K1 = al_nth(2, Ins),
    case ((D =:= 4) orelse
        (D =:= 5) orelse
        (not ((K1 =:= 0) orelse (K1 =:= 1))) orelse
        (Out =:= nil orelse Out =:= []) orelse
        al_null(al_cdr(Out)) orelse
        al_null(al_cdr(al_cdr(Out)))) of
        true -> nil;
        false ->
            Ci = al_nth(0, Out),
            Cop = al_car(Ci),
            Ti = al_nth(1, Out),
            Top = al_car(Ti),
            Mi = al_nth(2, Out),
            Lmi = al_nth(2, OutLives),
            Treg = case (Top =:= 4) of
                true -> al_nth(1, Ti);
                false -> -1
            end,
            K2 = case (Top =:= 4) of
                true -> al_nth(2, Ti);
                false -> -1
            end,
            case (((Cop =:= 10) orelse (Cop =:= 22) orelse (Cop =:= 28)) andalso
                (not (al_nth(1, Ci) =:= D)) andalso
                ((Cop =:= 10) orelse (not (al_nth(2, Ci) =:= D))) andalso
                (Treg >= 0) andalso
                (not (Treg =:= D)) andalso
                (not (Treg =:= 4)) andalso
                (not (Treg =:= 5)) andalso
                (K2 =:= case (K1 =:= 0) of
                    true -> 1;
                    false -> 0
                end) andalso
                (al_car(Mi) =:= 76) andalso
                (al_nth(2, Mi) =:= D) andalso
                (al_nth(3, Mi) =:= Treg) andalso
                al_truthy(xa_be_x64_invertible_cc_p(al_nth(1, Mi))) andalso
                ((Lmi band 65536) =:= 0) andalso
                ((Lmi band al_wrap((1 bsl (Treg band 63)))) =:= 0)) of
                true ->
                    Cc = al_nth(1, Mi),
                    Ncc = case (K1 =:= 0) of
                        true -> Cc;
                        false -> xa_be_x64_invert_cc(Cc)
                    end,
                    TailO0 = al_cdr(al_cdr(al_cdr(Out))),
                    TailL0 = al_cdr(al_cdr(al_cdr(OutLives))),
                    DropSx = ((is_list(TailO0) andalso TailO0 =/= []) andalso (al_car(TailO0) =:= [145, 32, D, D])),
                    TailO = case al_truthy(DropSx) of
                        true -> al_cdr(TailO0);
                        false -> TailO0
                    end,
                    TailL = case al_truthy(DropSx) of
                        true -> al_cdr(TailL0);
                        false -> TailL0
                    end,
                    LEnd = case al_truthy(DropSx) of
                        true -> al_car(TailL0);
                        false -> Lmi
                    end,
                    I3 = [141, D],
                    L3 = xa_be_x64_lv_step(I3, LEnd, LblToBid, LiveInM, CallArityM, RetMask),
                    I2 = [140, Ncc, D],
                    L2 = xa_be_x64_lv_step(I2, L3, LblToBid, LiveInM, CallArityM, RetMask),
                    L1 = xa_be_x64_lv_step(Ci, L2, LblToBid, LiveInM, CallArityM, RetMask),
                    [Rem, L1, [Ci | [I2 | al_cons(I3, TailO)]], [L2 | [L3 | al_cons(LEnd, TailL)]]];
                false -> nil
            end
    end.

%% R18-2: Exact-liveness `(1 t s)` folds (called from `xa-be-x64-lv-rw-extra`):
%%   (A) Dead-copy cmp fold: `(1 t s); (10|22|28 cmp using t)` with `t` dead in `out-lives[0]` -> substitute `s`!
%%   (B) Rule 28 (`bt-rr`, op 263) bitset membership collapse: `(1 t s); (31 t M); [(33 t K);] (10 t lim); (5 cc tgt)`.
xa_be_x64_lv_fold_bt_mask(Ins, Rem, Out, OutLives, LblToBid, LiveInM, CallArityM, RetMask) ->
    Treg = al_nth(1, Ins),
    Sreg = al_nth(2, Ins),
    case ((Treg =:= Sreg) orelse
        (Treg =:= 4) orelse
        (Treg =:= 5) orelse
        (Sreg =:= 4) orelse
        (Sreg =:= 5) orelse
        (Out =:= nil orelse Out =:= [])) of
        true -> nil;
        false ->
            I0 = al_nth(0, Out),
            O0 = al_car(I0),
            L0 = al_nth(0, OutLives),
            case ((((O0 =:= 10) andalso (al_nth(1, I0) =:= Treg)) orelse
                    (((O0 =:= 22) orelse (O0 =:= 28)) andalso
                        ((al_nth(1, I0) =:= Treg) orelse (al_nth(2, I0) =:= Treg)))) andalso
                ((L0 band al_wrap((1 bsl (Treg band 63)))) =:= 0)) of
                true ->
                    Nci = case (O0 =:= 10) of
                        true -> [10, Sreg, al_nth(2, I0)];
                        false ->
                            [
                                O0,
                                case (al_nth(1, I0) =:= Treg) of
                                    true -> Sreg;
                                    false -> al_nth(1, I0)
                                end,
                                case (al_nth(2, I0) =:= Treg) of
                                    true -> Sreg;
                                    false -> al_nth(2, I0)
                                end
                            ]
                    end,
                    Nl = xa_be_x64_lv_step(Nci, L0, LblToBid, LiveInM, CallArityM, RetMask),
                    [Rem, Nl, al_cons(Nci, al_cdr(Out)), OutLives];
                false ->
                    case (al_null(al_cdr(Out)) orelse al_null(al_cdr(al_cdr(Out)))) of
                        true -> nil;
                        false ->
                            I1 = I0,
                            HasXor = ((al_car(al_nth(1, Out)) =:= 33) andalso
                                (al_nth(1, al_nth(1, Out)) =:= Treg) andalso
                                is_number(al_nth(2, al_nth(1, Out))) andalso
                                al_pairp(al_cdr(al_cdr(al_cdr(Out))))),
                            Kval = case al_truthy(HasXor) of
                                true -> al_nth(2, al_nth(1, Out));
                                false -> 0
                            end,
                            ICmp = case al_truthy(HasXor) of
                                true -> al_nth(2, Out);
                                false -> al_nth(1, Out)
                            end,
                            IJcc = case al_truthy(HasXor) of
                                true -> al_nth(3, Out);
                                false -> al_nth(2, Out)
                            end,
                            LJcc = case al_truthy(HasXor) of
                                true -> al_nth(3, OutLives);
                                false -> al_nth(2, OutLives)
                            end,
                            Mval = case ((al_car(I1) =:= 31) andalso (al_nth(1, I1) =:= Treg) andalso is_number(al_nth(2, I1))) of
                                true -> al_nth(2, I1);
                                false -> -1
                            end,
                            Cval = case ((al_car(ICmp) =:= 10) andalso (al_nth(1, ICmp) =:= Treg) andalso is_number(al_nth(2, ICmp))) of
                                true -> al_nth(2, ICmp);
                                false -> -1
                            end,
                            Cc = case (al_car(IJcc) =:= 5) of
                                true -> al_nth(1, IJcc);
                                false -> ""
                            end,
                            LTgt = case (al_car(IJcc) =:= 5) of
                                true -> xa_be_x64_lv_tgt_in(al_nth(2, IJcc), LblToBid, LiveInM);
                                false -> -1
                            end,
                            LBoth = case (LTgt >= 0) of
                                true -> (LJcc bor LTgt);
                                false -> -1
                            end,
                            case (not (((Mval =:= 7) orelse (Mval =:= 15)) andalso
                                (Kval >= 0) andalso
                                (Kval =< Mval) andalso
                                (Cval >= 1) andalso
                                (Cval =< Mval) andalso
                                ((Cc =:= "b") orelse (Cc =:= "ae")) andalso
                                (LBoth >= 0) andalso
                                ((LBoth band 65536) =:= 0) andalso
                                ((LBoth band al_wrap((1 bsl (Treg band 63)))) =:= 0))) of
                                true -> nil;
                                false ->
                                    Ml = xa_be_x64_pp_bt_lowmask(0, Mval, Kval, Cval, 0),
                                    Full = case (Mval =:= 7) of
                                        true -> 255;
                                        false -> 65535
                                    end,
                                    Lim = case (Mval =:= 7) of
                                        true -> 16;
                                        false -> 4096
                                    end,
                                    Mul = case (Mval =:= 7) of
                                        true -> 72340172838076673;
                                        false -> 281479271743489
                                    end,
                                    Inv = (Ml bxor Full),
                                    UseInv = ((Ml >= Lim) andalso (Inv < Lim)),
                                    Fits = case (Ml < Lim) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> UseInv end,
                                    case (not al_truthy(Fits)) of
                                        true -> nil;
                                        false ->
                                            Mask = al_wrap((case al_truthy(UseInv) of
    true -> Inv;
    false -> Ml
end * Mul)),
                                            Ncc = case al_truthy(UseInv) of
                                                true -> xa_be_x64_invert_cc(Cc);
                                                false -> Cc
                                            end,
                                            TailO = case al_truthy(HasXor) of
                                                true -> al_cdr(al_cdr(al_cdr(al_cdr(Out))));
                                                false -> al_cdr(al_cdr(al_cdr(Out)))
                                            end,
                                            TailL = case al_truthy(HasXor) of
                                                true -> al_cdr(al_cdr(al_cdr(al_cdr(OutLives))));
                                                false -> al_cdr(al_cdr(al_cdr(OutLives)))
                                            end,
                                            Jnew = [5, Ncc, al_nth(2, IJcc)],
                                            Lj = xa_be_x64_lv_step(Jnew, LJcc, LblToBid, LiveInM, CallArityM, RetMask),
                                            Ibt = [263, Treg, Sreg],
                                            Lbt = xa_be_x64_lv_step(Ibt, Lj, LblToBid, LiveInM, CallArityM, RetMask),
                                            Imv = [4, Treg, Mask],
                                            Lmv = xa_be_x64_lv_step(Imv, Lbt, LblToBid, LiveInM, CallArityM, RetMask),
                                            [Rem, Lmv, [Imv | [Ibt | al_cons(Jnew, TailO)]], [Lbt | [Lj | al_cons(LJcc, TailL)]]]
                                    end
                            end
                    end
            end
    end.

xa_be_x64_pp_r2_pass_ex4(Ir, NoMvRetP, UnrefOkP, HbLblOkP) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> Ir;
        false ->
            Lt1 = xa_be_x64_pp_lbl_tails(Ir, #{}),
            Rf1 = case ((not al_truthy(UnrefOkP)) orelse al_truthy(xa_be_x64_pp_has_indirect_lbl_p(Ir))) of
                true -> nil;
                false -> xa_be_x64_pp_ref_lbls(Ir, #{})
            end,
            St1 = xa_be_x64_pp_st32_disps(Ir, #{}),
            Pm1 = xa_be_x64_pp_lbl_pos(Ir, 0, #{}),
            Lp1 = al_cons(Pm1, xa_be_x64_pp_bk_hdrs(Ir, 0, Pm1, #{})),
            R1 = xa_be_x64_pp_r2_loop_ex3(Ir, Lt1, Rf1, St1, Lp1, 0, NoMvRetP, nil, nil),
            IrMid = case (not al_truthy(al_cdr(R1))) of
                true -> Ir;
                false ->
                    Ir1 = al_car(R1),
                    Rf2 = case ((not al_truthy(UnrefOkP)) orelse al_truthy(xa_be_x64_pp_has_indirect_lbl_p(Ir1))) of
                        true -> nil;
                        false -> xa_be_x64_pp_ref_lbls(Ir1, #{})
                    end,
                    St2 = xa_be_x64_pp_st32_disps(Ir1, #{}),
                    Pm2 = xa_be_x64_pp_lbl_pos(Ir1, 0, #{}),
                    Lp2 = al_cons(Pm2, xa_be_x64_pp_bk_hdrs(Ir1, 0, Pm2, #{})),
                    R2 = xa_be_x64_pp_r2_loop_ex3(
                        Ir1,
                        xa_be_x64_pp_lbl_tails(Ir1, #{}),
                        Rf2,
                        St2,
                        Lp2,
                        0,
                        NoMvRetP,
                        nil,
                        nil
                    ),
                    case al_truthy(al_cdr(R2)) of
                        true -> al_car(R2);
                        false -> Ir1
                    end
            end,
            IrHb = xa_be_x64_pp_r2_hdr_bounce_loop(IrMid, NoMvRetP, HbLblOkP, #{}, 4),
            IrHc = xa_be_x64_pp_hoist_cmov_consts(IrHb, NoMvRetP),
            xa_be_x64_pp_hoist_bt_mask(IrHc, NoMvRetP)
    end.

xa_be_x64_pp_r2_pass_ex3(Ir, NoMvRetP, UnrefOkP) ->
    xa_be_x64_pp_r2_pass_ex4(Ir, NoMvRetP, UnrefOkP, UnrefOkP).

%% Legacy wrappers default `unref-ok-p` to `nil` (fail-closed when EH/debug side-tables are unknown to caller).
xa_be_x64_pp_r2_pass_ex(Ir, NoMvRetP) ->
    xa_be_x64_pp_r2_pass_ex3(Ir, NoMvRetP, nil).

xa_be_x64_pp_r2_pass(Ir) ->
    xa_be_x64_pp_r2_pass_ex3(Ir, nil, nil).

%% Match `[0..2 non-flag mov-rr/mov-ri] + (76 "ne"|"e" dst src)` after `(140 cc c) (141 c) (28 c c)` when post-cmov
%% flags are dead; returns `(cons rev-emitted rest)` or nil.
% local
% -spec xa_be_x64_pp_try_setcc_cmov(any(), integer(), any(), any(), any()) -> any().
xa_be_x64_pp_try_setcc_cmov(Cc, C, Xs, LtM, NoMvRetP) ->
    xa_be_x64_pp_scm_loop(Cc, C, Xs, 0, nil, LtM, NoMvRetP).

%% Inner scanner for `xa-be-x64-pp-try-setcc-cmov` (excludes `(4 r 0)` in case zero-imm mov lowers to `xor` clobbering RFLAGS).
% local
% -spec xa_be_x64_pp_scm_loop(any(), integer(), any(), integer(), any(), any(), any()) -> any().
xa_be_x64_pp_scm_loop(Cc, C, Xs, K, Mid, LtM, NoMvRetP) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 76) andalso
                ((al_nth(1, Ins) =:= "ne") orelse (al_nth(1, Ins) =:= "e")) andalso
                (not (al_nth(2, Ins) =:= C)) andalso
                (not (al_nth(3, Ins) =:= C)) andalso
                al_truthy(xa_be_x64_pp_r2_flags_dead_p(al_cdr(Xs), 16))) of
                true -> Ecc = case (al_nth(1, Ins) =:= "ne") of
                    true -> Cc;
                    false -> xa_be_x64_invert_cc(Cc)
                end,
                CDead = case xa_be_x64_pp_overwrites_soon_sr_p(C, al_cdr(Xs), LtM, 28, nil) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xa_be_x64_pp_r2_dead_sr_p(C, al_cdr(Xs), LtM, NoMvRetP, 40)
                end,
                case al_truthy(CDead) of
                    true -> al_cons(al_cons([76, Ecc, al_nth(2, Ins), al_nth(3, Ins)], Mid), al_cdr(Xs));
                    false -> al_cons(al_cons([76, Ecc, al_nth(2, Ins), al_nth(3, Ins)], xa_append_fast(Mid, [[141, C], [140, Cc, C]])), al_cdr(Xs))
                end;
                false -> case ((K < 2) andalso
                    (((Op =:= 1) andalso (not (al_nth(1, Ins) =:= C)) andalso (not (al_nth(2, Ins) =:= C))) orelse
                        ((Op =:= 4) andalso (not (al_nth(1, Ins) =:= C))))) of
                    true -> xa_be_x64_pp_scm_loop(Cc, C, al_cdr(Xs), al_wrap((K + 1)), al_cons(Ins, Mid), LtM, NoMvRetP);
                    false -> nil
                end
            end
    end.

%% Drop redundant `(145 32 r r)` (`movslq r32, r64`) after zero-extending `(135 r base off)` (`movl mem, r32`) when
%% the following instruction(s) produce bit-identical results & flags:
%%   (a) `(31 r mask)` (`and-ri`) with `0 <= mask <= 2^31-1` (bits 63..31 of mask are 0 -> identical 64-bit result & flags),
%%   (b) `(28 r r)` + `(5|6 "e"|"ne" tgt)` (R2 Rule 18) or `(28 r r)` + `(140 "e"|"ne" r)` + `(141 r)` with flags dead after,
%%   (c) `(10 r imm)` (`0 <= imm <= 2^31-1`) + `(5|6 "e"|"ne" tgt)` with `r` & flags dead on both taken and fallthrough edges.
% local
xa_be_x64_pp_try_drop_sext32(Ins, R2, LtM, NoMvRetP) ->
    R = al_nth(1, Ins),
    Nx = al_car(R2),
    Nop = al_car(Nx),
    R3 = al_cdr(R2),
    case ((Nop =:= 31) andalso
        (al_nth(1, Nx) =:= R) andalso
        (al_nth(2, Nx) >= 0) andalso
        (al_nth(2, Nx) =< 2147483647)) of
        true -> al_cons([Ins], R2);
        false -> case ((Nx =:= [28, R, R]) andalso (is_list(R3) andalso R3 =/= [])) of
            true -> B = al_car(R3),
            Bop = al_car(al_car(R3)),
            case (((Bop =:= 5) orelse (Bop =:= 6)) andalso
                al_truthy(begin
                    Cc = al_nth(1, B),
                    Tgt = al_nth(2, B),
                    Tl = maps:get(al_nth(2, B), LtM, nil),
                    case case (Cc =:= "ne") of
                        true ->
                            case (not (Tl =:= nil orelse Tl =:= [])) of
                                true ->
                                    case al_truthy(xa_be_x64_pp_r2_flags_dead_p(Tl, 16)) of
                                        true ->
                                            case al_truthy(xa_be_x64_pp_r2_flags_dead_p(al_cdr(R3), 16)) of
                                                true ->
                                                    case xa_be_x64_pp_dead_at_lbl_p(R, Tgt, LtM, nil) of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            case xa_be_x64_pp_lbl_overwrites_p(R, Tgt, LtM) of
                                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                _ ->
                                                                    xa_be_x64_pp_r2_dead_sr_p(R, Tl, LtM, NoMvRetP, 120)
                                                            end
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Cc =:= "e") of
                                true ->
                                    case (not (Tl =:= nil orelse Tl =:= [])) of
                                        true ->
                                            case al_truthy(xa_be_x64_pp_r2_flags_dead_p(Tl, 16)) of
                                                true ->
                                                    case al_truthy(xa_be_x64_pp_flags_dead_p(al_cdr(R3), 16)) of
                                                        true ->
                                                            xa_be_x64_pp_overwrites_soon_sr_p(R, al_cdr(R3), LtM, 8, nil);
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end
                end)) of
                true -> al_cons([Ins], R2);
                false -> case ((Bop =:= 140) andalso
                    ((al_nth(1, B) =:= "e") orelse (al_nth(1, B) =:= "ne")) andalso
                    (al_nth(2, B) =:= R) andalso
                    al_pairp(al_cdr(R3)) andalso
                    (al_car(al_cdr(R3)) =:= [141, R]) andalso
                    al_truthy(xa_be_x64_pp_r2_flags_dead_p(al_cdr(al_cdr(R3)), 16))) of
                    true -> al_cons([Ins], R2);
                    false -> nil
                end
            end;
            false -> case ((Nop =:= 10) andalso
                (al_nth(1, Nx) =:= R) andalso
                (al_nth(2, Nx) >= 0) andalso
                (al_nth(2, Nx) =< 2147483647) andalso
                (is_list(R3) andalso R3 =/= []) andalso
                ((al_car(al_car(R3)) =:= 5) orelse (al_car(al_car(R3)) =:= 6)) andalso
                ((al_nth(1, al_car(R3)) =:= "e") orelse (al_nth(1, al_car(R3)) =:= "ne"))) of
                true -> Tgt_1 = al_nth(2, al_car(R3)),
                Tl_1 = maps:get(Tgt_1, LtM, nil),
                case ((not (Tl_1 =:= nil orelse Tl_1 =:= [])) andalso
                    al_truthy(xa_be_x64_pp_r2_dead_sr_p(R, R3, LtM, NoMvRetP, 40)) andalso
                    al_truthy(xa_be_x64_pp_r2_flags_dead_p(al_cdr(R3), 16)) andalso
                    al_truthy(xa_be_x64_pp_r2_flags_dead_p(Tl_1, 16))) of
                    true -> al_cons([Ins], R2);
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Rule (18c) helper: eliminate/fold/downgrade redundant `(145 32 d2 d)` after `(120 d base idx disp)` or `(145 32 d s)`.
% local
xa_be_x64_pp_try_fold_sext32_after(Ins, Nx, R2, LtM, NoMvRetP) ->
    Op = al_car(Ins),
    D = case (Op =:= 120) of
        true -> al_nth(1, Ins);
        false -> al_nth(2, Ins)
    end,
    D2 = al_nth(2, Nx),
    case (D2 =:= D) of
        true -> al_cons([Ins], R2);
        false -> case al_truthy(xa_be_x64_pp_r2_dead_sr_p(D, R2, LtM, NoMvRetP, 40)) of
            true -> case (Op =:= 120) of
                true ->
                    Dp = xa_idx_disp(Ins),
                    al_cons([
    case (Dp =:= 0) of
        true -> [120, D2, al_nth(2, Ins), al_nth(3, Ins)];
        false -> [120, D2, al_nth(2, Ins), al_nth(3, Ins), Dp]
    end
], R2);
                false -> al_cons([[145, 32, D2, al_nth(3, Ins)]], R2)
            end;
            false -> case ((is_list(R2) andalso R2 =/= []) andalso
                (al_car(al_car(R2)) =:= 10) andalso
                (al_nth(1, al_car(R2)) =:= D2) andalso
                al_truthy(xa_be_x64_pp_r2_dead_sr_p(D2, al_cdr(R2), LtM, NoMvRetP, 40))) of
                true -> al_cons([[10, D, al_nth(2, al_car(R2))], Ins], al_cdr(R2));
                false -> case ((is_list(R2) andalso R2 =/= []) andalso
                    (al_car(al_car(R2)) =:= 22) andalso
                    ((al_nth(1, al_car(R2)) =:= D2) orelse (al_nth(2, al_car(R2)) =:= D2)) andalso
                    al_truthy(xa_be_x64_pp_r2_dead_sr_p(D2, al_cdr(R2), LtM, NoMvRetP, 96))) of
                    true -> C1 = case (al_nth(1, al_car(R2)) =:= D2) of
                        true -> D;
                        false -> al_nth(1, al_car(R2))
                    end,
                    C2 = case (al_nth(2, al_car(R2)) =:= D2) of
                        true -> D;
                        false -> al_nth(2, al_car(R2))
                    end,
                    al_cons([[22, C1, C2], Ins], al_cdr(R2));
                    false -> al_cons([[1, D2, D], Ins], R2)
                end
            end
        end
    end.

%% Rule (20) helper: rewrite SIB load/store `m` replacing index `idx` with `base` and displacement `disp + K*S` when
%% `disp2` fits in signed 32-bit `[-2147483648, 2147483647]`. Returns rewritten instruction or `nil`.
% local
% -spec xa_be_x64_pp_lea_sib_rw(integer(), integer(), integer(), any()) -> any().
xa_be_x64_pp_lea_sib_rw(Idx, Base, K, M) ->
    Op = al_car(M),
    case (((Op =:= 40) orelse (Op =:= 42) orelse (Op =:= 44) orelse (Op =:= 120)) andalso
        (al_nth(3, M) =:= Idx)) of
        true -> Sc = case (Op =:= 40) of
            true -> 1;
            false -> case (Op =:= 44) of
                true -> 8;
                false -> 4
            end
        end,
        D2 = al_wrap((xa_idx_disp(M) + al_wrap((K * Sc)))),
        case ((D2 >= -2147483648) andalso (D2 =< 2147483647)) of
            true -> [Op, al_nth(1, M), al_nth(2, M), Base, D2];
            false -> nil
        end;
        false -> case (((Op =:= 41) orelse (Op =:= 43) orelse (Op =:= 45)) andalso (al_nth(2, M) =:= Idx)) of
            true -> Sc_1 = case (Op =:= 41) of
                true -> 1;
                false -> case (Op =:= 45) of
                    true -> 8;
                    false -> 4
                end
            end,
            D2_1 = al_wrap((xa_idx_disp(M) + al_wrap((K * Sc_1)))),
            case ((D2_1 >= -2147483648) andalso (D2_1 =< 2147483647)) of
                true -> [Op, al_nth(1, M), Base, al_nth(3, M), D2_1];
                false -> nil
            end;
            false -> nil
        end
    end.

% local
xa_be_x64_pp_try_lea_sib(Ins, R1) ->
    case (R1 =:= nil orelse R1 =:= []) of
        true -> nil;
        false ->
            Idx = al_nth(1, Ins),
            Base = al_nth(2, Ins),
            K = al_nth(3, Ins),
            Rw0 = xa_be_x64_pp_lea_sib_rw(Idx, Base, K, al_car(R1)),
            case (not (Rw0 =:= nil orelse Rw0 =:= [])) of
                true -> al_cons([Rw0, Ins], al_cdr(R1));
                false -> case (al_truthy(begin
                        C0 = al_car(al_car(R1)),
                        ((C0 =:= 10) orelse (C0 =:= 22) orelse (C0 =:= 13) orelse (C0 =:= 28))
                    end) andalso
                    al_pairp(al_cdr(R1)) andalso
                    al_truthy(begin
                        B0 = al_car(al_car(al_cdr(R1))),
                        ((B0 =:= 5) orelse (B0 =:= 6))
                    end) andalso
                    al_pairp(al_cdr(al_cdr(R1)))) of
                    true -> Rw2 = xa_be_x64_pp_lea_sib_rw(Idx, Base, K, al_car(al_cdr(al_cdr(R1)))),
                    case (not (Rw2 =:= nil orelse Rw2 =:= [])) of
                        true -> al_cons([Rw2, al_car(al_cdr(R1)), al_car(R1), Ins], al_cdr(al_cdr(al_cdr(R1))));
                        false -> nil
                    end;
                    false -> nil
                end
            end
    end.

%% Rule (22) worklist proof: returns `t` iff register `r` has ZERO reachable uses sensitive to bits 63..32
%% (i.e. `zext32(v)` is 100% observationally indistinguishable from `sext32(v)` on every reachable path).
% local
% -spec xa_be_x64_pp_hi32_dead_wl(integer(), any(), any(), any(), any(), any(), integer()) -> any().
xa_be_x64_pp_hi32_dead_wl(R, Xs, Wl, Seen, LtM, SingleRetP, Fuel) ->
    case (Fuel =< 0) of
        true -> nil;
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> case (Wl =:= nil orelse Wl =:= []) of
                true -> true;
                false -> xa_be_x64_pp_hi32_dead_wl(R, al_car(Wl), al_cdr(Wl), Seen, LtM, SingleRetP, Fuel)
            end;
            false -> Ins = al_car(Xs),
            Op = al_car(Ins),
            case (((Op =:= 2) andalso (al_nth(1, Ins) =:= R) andalso (not (al_nth(2, Ins) =:= R))) orelse
                ((Op =:= 4) andalso (al_nth(1, Ins) =:= R)) orelse
                ((Op =:= 1) andalso (al_nth(1, Ins) =:= R) andalso (not (al_nth(2, Ins) =:= R))) orelse
                ((Op =:= 14) andalso (al_nth(1, Ins) =:= R) andalso (not (al_nth(2, Ins) =:= R))) orelse
                (((Op =:= 135) orelse (Op =:= 261)) andalso
                    (al_nth(1, Ins) =:= R) andalso
                    (not (al_nth(2, Ins) =:= R))) orelse
                (((Op =:= 40) orelse (Op =:= 42) orelse (Op =:= 44) orelse (Op =:= 120) orelse (Op =:= 148)) andalso
                    (al_nth(1, Ins) =:= R) andalso
                    (not (al_nth(2, Ins) =:= R)) andalso
                    (not (al_nth(3, Ins) =:= R))) orelse
                ((Op =:= 19) andalso (al_nth(1, Ins) =:= R) andalso (not (R =:= 4))) orelse
                (((Op =:= 27) orelse (Op =:= 163)) andalso
                    (al_nth(1, Ins) =:= R) andalso
                    (al_nth(2, Ins) =:= R))) of
                true -> case (Wl =:= nil orelse Wl =:= []) of
                    true -> true;
                    false -> xa_be_x64_pp_hi32_dead_wl(R, al_car(Wl), al_cdr(Wl), Seen, LtM, SingleRetP, al_wrap((Fuel - 1)))
                end;
                false -> case ((Op =:= 19) andalso (not (al_nth(1, Ins) =:= R))) of
                    true -> xa_be_x64_pp_hi32_dead_wl(R, al_cdr(Xs), Wl, Seen, LtM, SingleRetP, al_wrap((Fuel - 1)));
                    false -> case ((Op =:= 31) andalso
                        (al_nth(1, Ins) =:= R) andalso
                        (al_nth(2, Ins) >= 0) andalso
                        (al_nth(2, Ins) =< 2147483647)) of
                        true -> case (Wl =:= nil orelse Wl =:= []) of
                            true -> true;
                            false -> xa_be_x64_pp_hi32_dead_wl(R, al_car(Wl), al_cdr(Wl), Seen, LtM, SingleRetP, al_wrap((Fuel - 1)))
                        end;
                        false -> case ((Op =:= 1) andalso
                            (al_nth(2, Ins) =:= R) andalso
                            (not (al_nth(1, Ins) =:= R)) andalso
                            al_pairp(al_cdr(Xs)) andalso
                            al_truthy(begin
                                Nx = al_car(al_cdr(Xs)),
                                ((al_car(Nx) =:= 31) andalso
                                    (al_nth(1, Nx) =:= al_nth(1, Ins)) andalso
                                    (al_nth(2, Nx) >= 0) andalso
                                    (al_nth(2, Nx) =< 2147483647))
                            end)) of
                            true -> xa_be_x64_pp_hi32_dead_wl(R, al_cdr(al_cdr(Xs)), Wl, Seen, LtM, SingleRetP, al_wrap((Fuel - 1)));
                            false -> case (((Op =:= 32) orelse (Op =:= 33)) andalso
                                (al_nth(1, Ins) =:= R) andalso
                                (al_nth(2, Ins) >= 0) andalso
                                (al_nth(2, Ins) =< 2147483647) andalso
                                al_truthy(xa_be_x64_pp_r2_flags_dead_p(al_cdr(Xs), 16))) of
                                true -> xa_be_x64_pp_hi32_dead_wl(R, al_cdr(Xs), Wl, Seen, LtM, SingleRetP, al_wrap((Fuel - 1)));
                                false -> case ((Op =:= 263) andalso (al_nth(2, Ins) =:= R) andalso (not (al_nth(1, Ins) =:= R))) of
                                    true -> xa_be_x64_pp_hi32_dead_wl(R, al_cdr(Xs), Wl, Seen, LtM, SingleRetP, al_wrap((Fuel - 1)));
                                    false -> case (((Op =:= 43) andalso
                                            (al_nth(3, Ins) =:= R) andalso
                                            (not (al_nth(1, Ins) =:= R)) andalso
                                            (not (al_nth(2, Ins) =:= R))) orelse
                                        ((Op =:= 136) andalso (al_nth(3, Ins) =:= R) andalso (not (al_nth(1, Ins) =:= R)))) of
                                        true -> xa_be_x64_pp_hi32_dead_wl(R, al_cdr(Xs), Wl, Seen, LtM, SingleRetP, al_wrap((Fuel - 1)));
                                        false -> case ((((Op =:= 10) andalso
                                                    (al_nth(1, Ins) =:= R) andalso
                                                    (al_nth(2, Ins) >= 0) andalso
                                                    (al_nth(2, Ins) =< 2147483647)) orelse
                                                (Ins =:= [28, R, R])) andalso
                                            al_pairp(al_cdr(Xs)) andalso
                                            al_truthy(begin
                                                Jc = al_car(al_cdr(Xs)),
                                                case ((al_car(Jc) =:= 5) orelse (al_car(Jc) =:= 6)) of
                                                    true ->
                                                        case ((al_nth(1, Jc) =:= "e") orelse (al_nth(1, Jc) =:= "ne")) of
                                                            true ->
                                                                case (xa_list_len(Wl) < 10) of
                                                                    true ->
                                                                        begin
                                                                            Tl = maps:get(al_nth(2, Jc), LtM, nil),
                                                                            case (not (Tl =:= nil orelse Tl =:= [])) of
                                                                                true ->
                                                                                    case al_truthy(xa_be_x64_pp_r2_flags_dead_p(al_cdr(al_cdr(Xs)), 16)) of
                                                                                        true ->
                                                                                            xa_be_x64_pp_r2_flags_dead_p(Tl, 16);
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
                                            end)) of
                                            true -> Lbl = al_nth(2, al_car(al_cdr(Xs))),
                                            T1 = maps:get(Lbl, LtM, nil),
                                            case maps:is_key(Lbl, Seen) of
                                                true -> xa_be_x64_pp_hi32_dead_wl(R, al_cdr(al_cdr(Xs)), Wl, Seen, LtM, SingleRetP, al_wrap((Fuel - 1)));
                                                false ->
                                                    xa_be_x64_pp_hi32_dead_wl(
                                                        R,
                                                        al_cdr(al_cdr(Xs)),
                                                        al_cons(T1, Wl),
                                                        al_put(Seen, Lbl, true),
                                                        LtM,
                                                        SingleRetP,
                                                        al_wrap((Fuel - 1))
                                                    )
                                            end;
                                            false -> case (((Op =:= 7) orelse (Op =:= 9)) andalso al_truthy(xa_be_x64_noreturn_rt_p(al_nth(1, Ins)))) of
                                                true -> case ((R =:= 4) orelse (R =:= 5)) of
                                                    true -> nil;
                                                    false -> case ((not al_truthy(xa_be_x64_noreturn_rt0_p(al_nth(1, Ins)))) andalso
                                                        ((R =:= 1) orelse (R =:= 2) orelse (R =:= 6) orelse (R =:= 7) orelse (R =:= 8) orelse (R =:= 9))) of
                                                        true -> nil;
                                                        false -> case (Wl =:= nil orelse Wl =:= []) of
                                                            true -> true;
                                                            false -> xa_be_x64_pp_hi32_dead_wl(R, al_car(Wl), al_cdr(Wl), Seen, LtM, SingleRetP, al_wrap((Fuel - 1)))
                                                        end
                                                    end
                                                end;
                                                false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                                                    true -> Lbl_1 = al_nth(1, Ins),
                                                    case maps:is_key(Lbl_1, Seen) of
                                                        true ->
                                                            case (Wl =:= nil orelse Wl =:= []) of
                                                                true -> true;
                                                                false -> xa_be_x64_pp_hi32_dead_wl(R, al_car(Wl), al_cdr(Wl), Seen, LtM, SingleRetP, al_wrap((Fuel - 1)))
                                                            end;
                                                        false ->
                                                            T1_1 = maps:get(Lbl_1, LtM, nil),
                                                            case (T1_1 =:= nil orelse T1_1 =:= []) of
                                                                true -> nil;
                                                                false ->
                                                                    xa_be_x64_pp_hi32_dead_wl(
                                                                        R,
                                                                        T1_1,
                                                                        Wl,
                                                                        al_put(Seen, Lbl_1, true),
                                                                        LtM,
                                                                        SingleRetP,
                                                                        al_wrap((Fuel - 1))
                                                                    )
                                                            end
                                                    end;
                                                    false -> case (Op =:= 0) of
                                                        true -> Lbl_2 = al_nth(1, Ins),
                                                        case maps:is_key(Lbl_2, Seen) of
                                                            true ->
                                                                case (Wl =:= nil orelse Wl =:= []) of
                                                                    true -> true;
                                                                    false -> xa_be_x64_pp_hi32_dead_wl(R, al_car(Wl), al_cdr(Wl), Seen, LtM, SingleRetP, al_wrap((Fuel - 1)))
                                                                end;
                                                            false ->
                                                                xa_be_x64_pp_hi32_dead_wl(
                                                                    R,
                                                                    al_cdr(Xs),
                                                                    Wl,
                                                                    al_put(Seen, Lbl_2, true),
                                                                    LtM,
                                                                    SingleRetP,
                                                                    al_wrap((Fuel - 1))
                                                                )
                                                        end;
                                                        false -> case ((Op =:= 50) orelse (Op =:= 51) orelse (Op =:= 191)) of
                                                            true -> xa_be_x64_pp_hi32_dead_wl(R, al_cdr(Xs), Wl, Seen, LtM, SingleRetP, al_wrap((Fuel - 1)));
                                                            false -> case (Op =:= 21) of
                                                                true -> case ((R =:= 6) orelse
                                                                    (R =:= 7) orelse
                                                                    (R =:= 9) orelse
                                                                    (R =:= 10) orelse
                                                                    (R =:= 11) orelse
                                                                    (al_truthy(SingleRetP) andalso
                                                                        ((R =:= 1) orelse (R =:= 8) orelse ((SingleRetP =:= sr1) andalso (R =:= 2))))) of
                                                                    true ->
                                                                        case (Wl =:= nil orelse Wl =:= []) of
                                                                            true -> true;
                                                                            false -> xa_be_x64_pp_hi32_dead_wl(R, al_car(Wl), al_cdr(Wl), Seen, LtM, SingleRetP, al_wrap((Fuel - 1)))
                                                                        end;
                                                                    false -> nil
                                                                end;
                                                                false -> case (((Op =:= 5) orelse (Op =:= 6)) andalso (xa_list_len(Wl) < 10)) of
                                                                    true -> Lbl_3 = al_nth(2, Ins),
                                                                    case maps:is_key(Lbl_3, Seen) of
                                                                        true -> xa_be_x64_pp_hi32_dead_wl(R, al_cdr(Xs), Wl, Seen, LtM, SingleRetP, al_wrap((Fuel - 1)));
                                                                        false ->
                                                                            T1_2 = maps:get(Lbl_3, LtM, nil),
                                                                            case (T1_2 =:= nil orelse T1_2 =:= []) of
                                                                                true -> nil;
                                                                                false ->
                                                                                    xa_be_x64_pp_hi32_dead_wl(
                                                                                        R,
                                                                                        al_cdr(Xs),
                                                                                        al_cons(T1_2, Wl),
                                                                                        al_put(Seen, Lbl_3, true),
                                                                                        LtM,
                                                                                        SingleRetP,
                                                                                        al_wrap((Fuel - 1))
                                                                                    )
                                                                            end
                                                                    end;
                                                                    false -> case ((Op =:= 5) orelse (Op =:= 6) orelse (Op =:= 9)) of
                                                                        true -> nil;
                                                                        false -> M = xa_be_x64_ccw_ins_gpr_mask(Ins),
                                                                        case ((M >= 0) andalso ((M band al_wrap((1 bsl (R band 63)))) =:= 0)) of
                                                                            true -> xa_be_x64_pp_hi32_dead_wl(R, al_cdr(Xs), Wl, Seen, LtM, SingleRetP, al_wrap((Fuel - 1)));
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

