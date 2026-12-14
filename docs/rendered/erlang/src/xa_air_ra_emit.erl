% [Alien pure view (erlang) | 95 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_ra_fast_mark_ecs/2, xa_air_ra_fast_mark_ec_pairs/2, xa_air_ra_fast_scan_uses/13, xa_air_ra_fast_scan_defs/13, xa_air_ra_fast_scan_insts/25, xa_air_ra_fast_scan_params/12, xa_air_ra_fast_scan_blks/21, xa_air_ra_fast_pick_local/4, xa_air_ra_fast_assign_safe/19, xa_air_ra_allocate_fast_opts/3, xa_air_ra_allocate_fast/2, xa_air_ra_chk_loc_allowed_p/6, xa_air_ra_chk_saved_roots_set/3, xa_air_ra_chk_all_present/4, xa_air_ra_chk_loc_vec/6, xa_air_ra_chk_ivs_loop/13, xa_air_ra_chk_bucket_sorted/6, xa_air_ra_chk_adj_pairs/2, xa_air_ra_chk_adj_blks/4, xa_air_ra_chk_adj_ecs/2, xa_air_ra_chk_all_buckets/5, xa_air_ra_chk_saved_root_slots_order/3, xa_air_ra_chk_moves_flags/3, xa_air_ra_chk_flag_clobs/2, xa_air_ra_chk_index_moves/2, xa_air_ra_chk_inst_uses_con/5, xa_air_ra_chk_inst_defs_con/6, xa_air_ra_chk_constraints_insts/7, xa_air_ra_chk_constraints_blks/6, xa_air_ra_chk_ae_find/2, xa_air_ra_chk_ae_missing/4, xa_air_ra_chk_ae_live/4, xa_air_ra_chk_arena_h_edges/5, xa_air_ra_chk_arena_succ_edges/6, xa_air_ra_chk_arena_cfg_blks/7, xa_air_ra_chk_arena_exits/7, xa_air_ra_chk_parcopy_movs/2, xa_air_ra_chk_parcopies/2, xa_air_ra_chk_sum_raw_sizes/4, xa_air_ra_chk_plan_has_p/3, xa_air_ra_chk_precise_vids/13, xa_air_ra_chk_live_kill/2, xa_air_ra_chk_live_gen/2, xa_air_ra_chk_cc_count_opnds/2, xa_air_ra_chk_cc_count_vids/2, xa_air_ra_chk_cc_count_insts/4, xa_air_ra_chk_cc_count/3, xa_air_ra_chk_cc_src_insts/5, xa_air_ra_chk_cc_src/4, xa_air_ra_chk_cc_follow/4, xa_air_ra_chk_cc_roots_loop/3, xa_air_ra_chk_cc_roots/2, xa_air_ra_chk_cls/2, xa_air_ra_chk_occ_foe/6, xa_air_ra_chk_live_count/3, xa_air_ra_chk_def_interf/9, xa_air_ra_chk_early_uses/6, xa_air_ra_chk_early_interf/5, xa_air_ra_chk_list_drop/3, xa_air_ra_chk_occ_kill/3, xa_air_ra_chk_occ_gen/7, xa_air_ra_chk_opnd_vids/2, xa_air_ra_chk_param_interf/8, xa_air_ra_chk_coloc/6, xa_air_ra_chk_plan_ents/8, xa_air_ra_chk_ae_live_locs/5, xa_air_ra_chk_precise_insts/15, xa_air_ra_chk_precise_blks/14, xa_air_ra_chk_csp_insts/5, xa_air_ra_chk_csp_map/4, xa_air_ra_chk_gc_csp_p/2, xa_air_ra_chk_save_plan/8, xa_air_ra_chk_save_slots/9, xa_air_ra_chk_plan_raw_sizes/2, xa_air_ra_chk_pairs_raw_sizes/2, xa_air_ra_chk_owned_slots/5, xa_air_ra_chk_gc_floor/5, xa_air_ra_chk_plan_map/2, xa_air_ra_check_result/3, xa_air_ra_check_result_core/4, xa_air_ra_chk_a64_csp_blks/6, xa_air_ra_chk_a64_csp_insts/4, xa_air_ra_chk_plan_has_gc_p/1, xa_air_ra_chk_ents_have_gc_p/1, xa_air_ra_lx_recoal_loop/5, xa_air_ra_compute_weights_impl/4]).

%% Marks all vregs participating in a block's edge copies as cross-block so the fast allocator assigns them slots.
xa_air_ra_fast_mark_ecs(Ecs, CrossM) ->
    case (Ecs =:= nil orelse Ecs =:= []) of
        true -> CrossM;
        false ->
            Pairs = al_nth(1, al_car(Ecs)),
            xa_air_ra_fast_mark_ecs(al_cdr(Ecs), xa_air_ra_fast_mark_ec_pairs(Pairs, CrossM))
    end.

%% Adds both destination and source vregs of edge-copy pairs into the cross-block spill map.
xa_air_ra_fast_mark_ec_pairs(Pairs, CrossM) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> CrossM;
        false ->
            P = al_car(Pairs),
            Cm1 = al_put(al_put(CrossM, al_cdr(P), true), al_car(P), true),
            xa_air_ra_fast_mark_ec_pairs(al_cdr(Pairs), Cm1)
    end.

%% Single-pass O(N) use scanner detecting cross-block, safepoint-crossing, and call-crossing vregs without liveness fixpoint.
xa_air_ra_fast_scan_uses(Uses, Ipos, Bid, SpCnt, CallCnt, DefBlk, CrossM, SpCrossM, CallCrossM, DefSpM, DefCallM, FixedM, Spans) ->
    case (Uses =:= nil orelse Uses =:= []) of
        true -> [CrossM, SpCrossM, CallCrossM, FixedM, Spans];
        false ->
            U = al_car(Uses),
            Vid = al_at(U, 1),
            Con = al_at(U, 2),
            Db = maps:get(Vid, DefBlk, nil),
            CrossP = ((Db =:= nil orelse Db =:= []) orelse (not (Db =:= Bid))),
            Cm1 = case al_truthy(CrossP) of
                true -> al_put(CrossM, Vid, true);
                false -> CrossM
            end,
            Dsp = maps:get(Vid, DefSpM, nil),
            Dc = maps:get(Vid, DefCallM, nil),
            Spm1 = case ((not (Dsp =:= nil orelse Dsp =:= [])) andalso (SpCnt > Dsp)) of
                true -> al_put(SpCrossM, Vid, true);
                false -> SpCrossM
            end,
            Clm1 = case ((not (Dc =:= nil orelse Dc =:= [])) andalso (CallCnt > Dc)) of
                true -> al_put(CallCrossM, Vid, true);
                false -> CallCrossM
            end,
            Fm1 = case ((is_list(Con) andalso Con =/= []) andalso
                (al_car(Con) =:= fixed) andalso
                (not maps:is_key(Vid, FixedM))) of
                true -> al_put(FixedM, Vid, al_nth(1, Con));
                false -> FixedM
            end,
            Sp1 = xa_air_ra_iv_extend_span(Vid, Ipos, Spans),
            xa_air_ra_fast_scan_uses(
                al_cdr(Uses),
                Ipos,
                Bid,
                SpCnt,
                CallCnt,
                DefBlk,
                Cm1,
                Spm1,
                Clm1,
                DefSpM,
                DefCallM,
                Fm1,
                Sp1
            )
    end.

%% Single-pass O(N) def scanner recording defining block, safepoint/call counters, arena region, and non-SSA redefinitions.
xa_air_ra_fast_scan_defs(Defs, Ipos, Bid, SpCnt, CallCnt, CurRid, DefBlk, CrossM, DefSpM, DefCallM, ArenaM, FixedM, Spans) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> [DefBlk, CrossM, DefSpM, DefCallM, ArenaM, FixedM, Spans];
        false ->
            D = al_car(Defs),
            Vid = al_at(D, 1),
            Con = al_at(D, 2),
            Dpos = case (Con =:= early) of
                true -> Ipos;
                false -> al_wrap((Ipos + 1))
            end,
            Cm1 = case maps:is_key(Vid, DefBlk) of
                true -> al_put(CrossM, Vid, true);
                false -> CrossM
            end,
            Db1 = al_put(DefBlk, Vid, Bid),
            Dsp1 = al_put(DefSpM, Vid, SpCnt),
            Dc1 = al_put(DefCallM, Vid, CallCnt),
            Am1 = case (not (CurRid =:= nil orelse CurRid =:= [])) of
                true -> al_put(ArenaM, Vid, CurRid);
                false -> ArenaM
            end,
            Fm1 = case ((is_list(Con) andalso Con =/= []) andalso
                (al_car(Con) =:= fixed) andalso
                (not maps:is_key(Vid, FixedM))) of
                true -> al_put(FixedM, Vid, al_nth(1, Con));
                false -> FixedM
            end,
            Sp1 = xa_air_ra_iv_extend_span(Vid, Dpos, Spans),
            xa_air_ra_fast_scan_defs(
                al_cdr(Defs),
                Ipos,
                Bid,
                SpCnt,
                CallCnt,
                CurRid,
                Db1,
                Cm1,
                Dsp1,
                Dc1,
                Am1,
                Fm1,
                Sp1
            )
    end.

%% Scans one block's instructions in O(N) to gather spans, crossing flags, flag ranges, safepoints, calls, and arena exits.
xa_air_ra_fast_scan_insts(Minsts, I, N, BlkStart, Bid, IdMap, SpCnt, CallCnt, Astk, FlagOpen, DefBlk, CrossM, SpCrossM, CallCrossM, DefSpM, DefCallM, ArenaM, FixedM, Spans, FrAcc, SpAcc, CallAcc, ClobAcc, AeAcc, FclobAcc) ->
    case (I >= N) of
        true ->
            BlkEnd = al_wrap((BlkStart + al_wrap((2 * al_wrap((N + 1)))))),
            FrAcc1 = case (FlagOpen =:= nil orelse FlagOpen =:= []) of
                true -> FrAcc;
                false -> al_cons(al_cons(FlagOpen, BlkEnd), FrAcc)
            end,
            [
                BlkEnd,
                DefBlk,
                CrossM,
                SpCrossM,
                CallCrossM,
                DefSpM,
                DefCallM,
                ArenaM,
                FixedM,
                Spans,
                FrAcc1,
                SpAcc,
                CallAcc,
                ClobAcc,
                AeAcc,
                FclobAcc
            ];
        false ->
            Ipos = al_wrap((BlkStart + al_wrap((2 * al_wrap((I + 1)))))),
            Mi = al_at(Minsts, I),
            Uses = al_at(Mi, 1),
            Defs = al_at(Mi, 2),
            Clobs = al_at(Mi, 3),
            Fl = al_at(Mi, 4),
            TcallP = case ((Fl band 3) =:= 0) of
                true -> nil;
                false -> xa_air_v_tailcall_op_p(al_at(Mi, 0))
            end,
            SpP = ((not al_truthy(TcallP)) andalso (not ((Fl band 1) =:= 0))),
            CallP = ((not al_truthy(TcallP)) andalso (not ((Fl band 2) =:= 0))),
            FdefP = (not ((Fl band 4) =:= 0)),
            FuseP = (not ((Fl band 8) =:= 0)),
            AenterP = (not ((Fl band 16) =:= 0)),
            AexitP = (not ((Fl band 32) =:= 0)),
            FclobAcc1 = case ((not (FlagOpen =:= nil orelse FlagOpen =:= [])) andalso
                (not al_truthy(FuseP)) andalso
                (al_truthy(FdefP) orelse al_truthy(CallP) orelse al_truthy(xa_air_ra_in_list_p("flags", Clobs)))) of
                true -> al_cons(Ipos, FclobAcc);
                false -> FclobAcc
            end,
            FrAcc1_1 = case (al_truthy(FuseP) andalso (not (FlagOpen =:= nil orelse FlagOpen =:= []))) of
                true -> al_cons(al_cons(FlagOpen, Ipos), FrAcc);
                false -> FrAcc
            end,
            FlagOpen1 = case al_truthy(FdefP) of
                true -> Ipos;
                false -> case al_truthy(FuseP) of
                    true -> nil;
                    false -> FlagOpen
                end
            end,
            Ur = xa_air_ra_fast_scan_uses(
                Uses,
                Ipos,
                Bid,
                SpCnt,
                CallCnt,
                DefBlk,
                CrossM,
                SpCrossM,
                CallCrossM,
                DefSpM,
                DefCallM,
                FixedM,
                Spans
            ),
            Cross1 = al_nth(0, Ur),
            SpCross1 = al_nth(1, Ur),
            CallCross1 = al_nth(2, Ur),
            Fixed1 = al_nth(3, Ur),
            Spans1 = al_nth(4, Ur),
            SpCnt1 = case al_truthy(SpP) of
                true -> al_wrap((SpCnt + 1));
                false -> SpCnt
            end,
            CallCnt1 = case al_truthy(CallP) of
                true -> al_wrap((CallCnt + 1));
                false -> CallCnt
            end,
            ClosingRid = case (al_truthy(AexitP) andalso (is_list(Astk) andalso Astk =/= [])) of
                true -> al_car(Astk);
                false -> nil
            end,
            AstkAfterExit = case (al_truthy(AexitP) andalso (is_list(Astk) andalso Astk =/= [])) of
                true -> al_cdr(Astk);
                false -> Astk
            end,
            DefRid = case (is_list(AstkAfterExit) andalso AstkAfterExit =/= []) of
                true -> al_car(AstkAfterExit);
                false -> nil
            end,
            Dr = xa_air_ra_fast_scan_defs(
                Defs,
                Ipos,
                Bid,
                SpCnt1,
                CallCnt1,
                DefRid,
                DefBlk,
                Cross1,
                DefSpM,
                DefCallM,
                ArenaM,
                Fixed1,
                Spans1
            ),
            DefBlk1 = al_nth(0, Dr),
            Cross2 = al_nth(1, Dr),
            DefSp1 = al_nth(2, Dr),
            DefCall1 = al_nth(3, Dr),
            Arena1 = al_nth(4, Dr),
            Fixed2 = al_nth(5, Dr),
            Spans2 = al_nth(6, Dr),
            AstkNext = case al_truthy(AenterP) of
                true ->
                    Rid0 = maps:get(xa_air_ra_arena_id_key(Bid, I), IdMap, nil),
                    al_cons(case (Rid0 =:= nil orelse Rid0 =:= []) of
    true -> 1;
    false -> Rid0
end, AstkAfterExit);
                false -> AstkAfterExit
            end,
            SpAcc1 = case al_truthy(SpP) of
                true -> al_cons(Ipos, SpAcc);
                false -> SpAcc
            end,
            CallAcc1 = case al_truthy(CallP) of
                true -> al_cons(Ipos, CallAcc);
                false -> CallAcc
            end,
            ClobAcc1 = case (Clobs =:= nil orelse Clobs =:= []) of
                true -> ClobAcc;
                false -> al_cons(al_cons(Ipos, Clobs), ClobAcc)
            end,
            AeAcc1 = case al_truthy(AexitP) of
                true -> al_cons([Ipos, xa_air_ra_liv_opnds_vids(Defs, nil), ClosingRid], AeAcc);
                false -> AeAcc
            end,
            xa_air_ra_fast_scan_insts(
                Minsts,
                al_wrap((I + 1)),
                N,
                BlkStart,
                Bid,
                IdMap,
                SpCnt1,
                CallCnt1,
                AstkNext,
                FlagOpen1,
                DefBlk1,
                Cross2,
                SpCross1,
                CallCross1,
                DefSp1,
                DefCall1,
                Arena1,
                Fixed2,
                Spans2,
                FrAcc1_1,
                SpAcc1,
                CallAcc1,
                ClobAcc1,
                AeAcc1,
                FclobAcc1
            )
    end.

%% Marks block parameters as cross-block (forcing dedicated slots) and records their entry spans and arena region.
xa_air_ra_fast_scan_params(Params, Bid, SpCnt, CallCnt, BlkStart, InRid, DefBlk, CrossM, DefSpM, DefCallM, ArenaM, Spans) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> [DefBlk, CrossM, DefSpM, DefCallM, ArenaM, Spans];
        false ->
            Vid = al_car(Params),
            Sp1 = xa_air_ra_iv_extend_span(
                Vid,
                BlkStart,
                xa_air_ra_iv_extend_span(Vid, al_wrap((BlkStart + 1)), Spans)
            ),
            xa_air_ra_fast_scan_params(
                al_cdr(Params),
                Bid,
                SpCnt,
                CallCnt,
                BlkStart,
                InRid,
                al_put(DefBlk, Vid, Bid),
                al_put(CrossM, Vid, true),
                al_put(DefSpM, Vid, SpCnt),
                al_put(DefCallM, Vid, CallCnt),
                case (not (InRid =:= nil orelse InRid =:= [])) of
                    true -> al_put(ArenaM, Vid, InRid);
                    false -> ArenaM
                end,
                Sp1
            )
    end.

%% Walks blocks in RPO order to collect all single-pass metadata needed by the O(N) fast allocator.
xa_air_ra_fast_scan_blks(Blks, Ord, IdMap, ArenaIn, CurPos, DefBlk, CrossM, SpCrossM, CallCrossM, DefSpM, DefCallM, ArenaM, FixedM, Spans, FrAcc, SpAcc, CallAcc, ClobAcc, AeAcc, FclobAcc, BlkSpans) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true ->
            [
                DefBlk,
                CrossM,
                SpCrossM,
                CallCrossM,
                ArenaM,
                FixedM,
                Spans,
                lists:reverse(FrAcc),
                lists:reverse(SpAcc),
                lists:reverse(CallAcc),
                lists:reverse(ClobAcc),
                lists:reverse(AeAcc),
                lists:reverse(FclobAcc),
                BlkSpans
            ];
        false ->
            Bid = al_car(Ord),
            Blk = al_at(Blks, Bid),
            BlkStart = CurPos,
            Astk = maps:get(Bid, ArenaIn, nil),
            InRid = case (is_list(Astk) andalso Astk =/= []) of
                true -> al_car(Astk);
                false -> nil
            end,
            Pr = xa_air_ra_fast_scan_params(
                al_at(Blk, 3),
                Bid,
                0,
                0,
                BlkStart,
                InRid,
                DefBlk,
                CrossM,
                DefSpM,
                DefCallM,
                ArenaM,
                Spans
            ),
            Cm1 = xa_air_ra_fast_mark_ecs(al_at(Blk, 6), al_nth(1, Pr)),
            Minsts = al_at(Blk, 4),
            Ir = xa_air_ra_fast_scan_insts(
                Minsts,
                0,
                al_len(Minsts),
                BlkStart,
                Bid,
                IdMap,
                0,
                0,
                Astk,
                nil,
                al_nth(0, Pr),
                Cm1,
                SpCrossM,
                CallCrossM,
                al_nth(2, Pr),
                al_nth(3, Pr),
                al_nth(4, Pr),
                FixedM,
                al_nth(5, Pr),
                FrAcc,
                SpAcc,
                CallAcc,
                ClobAcc,
                AeAcc,
                FclobAcc
            ),
            BlkEnd = al_nth(0, Ir),
            Bs1 = al_put(BlkSpans, Bid, al_cons(BlkStart, BlkEnd)),
            xa_air_ra_fast_scan_blks(
                Blks,
                al_cdr(Ord),
                IdMap,
                ArenaIn,
                BlkEnd,
                al_nth(1, Ir),
                al_nth(2, Ir),
                al_nth(3, Ir),
                al_nth(4, Ir),
                al_nth(5, Ir),
                al_nth(6, Ir),
                al_nth(7, Ir),
                al_nth(8, Ir),
                al_nth(9, Ir),
                al_nth(10, Ir),
                al_nth(11, Ir),
                al_nth(12, Ir),
                al_nth(13, Ir),
                al_nth(14, Ir),
                al_nth(15, Ir),
                Bs1
            )
    end.

%% Pops the next unclobbered local scratch/FP register from a block's per-block register pool.
xa_air_ra_fast_pick_local(Pool, S, E, ClobMap) ->
    case (Pool =:= nil orelse Pool =:= []) of
        true -> nil;
        false ->
            R = al_car(Pool),
            case al_truthy(xa_air_ra_reg_clobbered_p(R, S, E, ClobMap)) of
                true -> xa_air_ra_fast_pick_local(al_cdr(Pool), S, E, ClobMap);
                false -> al_cons(R, al_cdr(Pool))
            end
    end.

%% Assigns dedicated spill slots to cross-block/safepoint/call vregs and unique per-block scratch/FP regs to block-local vregs.
xa_air_ra_fast_assign_safe(Vregs, I, N, Target, CrossM, SpCrossM, CallCrossM, ArenaM, FixedM, Spans, DefBlk, ClobMap, AllowGcP, LocMap, GcNext, RawNext, RawSizes, IvAcc, BlkPools) ->
    case (I >= N) of
        true -> [LocMap, GcNext, RawNext, RawSizes, lists:reverse(IvAcc)];
        false ->
            Vr = al_at(Vregs, I),
            Vid = al_at(Vr, 0),
            Rep = al_at(Vr, 2),
            Rk = xa_air_ra_rep_kind(Rep),
            Sph = maps:get(Vid, Spans, nil),
            S = case (Sph =:= nil orelse Sph =:= []) of
                true -> -1;
                false -> al_car(Sph)
            end,
            E = case (Sph =:= nil orelse Sph =:= []) of
                true -> -1;
                false -> al_cdr(Sph)
            end,
            CrossBlkP = maps:is_key(Vid, CrossM),
            CrossSpP = case CrossBlkP of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    maps:is_key(Vid, SpCrossM)
            end,
            CrossCallP = case CrossBlkP of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    maps:is_key(Vid, CallCrossM)
            end,
            AbRid = maps:get(Vid, ArenaM, nil),
            Fixed = maps:get(Vid, FixedM, nil),
            Iv = al_vec([Vid, Rep, S, E, CrossSpP, CrossCallP, Fixed, nil, AbRid, CrossBlkP, nil, span]),
            MyBlk0 = maps:get(Vid, DefBlk, nil),
            MyBlk = case (MyBlk0 =:= nil orelse MyBlk0 =:= []) of
                true -> -1;
                false -> MyBlk0
            end,
            Ph = maps:get(MyBlk, BlkPools, nil),
            Lscr = case (Ph =:= nil orelse Ph =:= []) of
                true -> xa_air_ra_tgt_scratch(Target);
                false -> al_car(Ph)
            end,
            Lfp = case (Ph =:= nil orelse Ph =:= []) of
                true -> xa_air_ra_tgt_fp(Target);
                false -> al_cdr(Ph)
            end,
            case (al_truthy(CrossBlkP) orelse al_truthy(CrossSpP) orelse al_truthy(CrossCallP) orelse (S < 0)) of
                true -> case (al_truthy(AllowGcP) andalso (Rk =:= val)) of
                    true ->
                        xa_air_ra_fast_assign_safe(
                            Vregs,
                            al_wrap((I + 1)),
                            N,
                            Target,
                            CrossM,
                            SpCrossM,
                            CallCrossM,
                            ArenaM,
                            FixedM,
                            Spans,
                            DefBlk,
                            ClobMap,
                            AllowGcP,
                            al_put(LocMap, Vid, ['gc-slot', GcNext]),
                            al_wrap((GcNext + 1)),
                            RawNext,
                            RawSizes,
                            al_cons(Iv, IvAcc),
                            BlkPools
                        );
                    false ->
                        Sz = case (Rk =:= simd) of
                            true -> 16;
                            false -> 8
                        end,
                        xa_air_ra_fast_assign_safe(
                            Vregs,
                            al_wrap((I + 1)),
                            N,
                            Target,
                            CrossM,
                            SpCrossM,
                            CallCrossM,
                            ArenaM,
                            FixedM,
                            Spans,
                            DefBlk,
                            ClobMap,
                            AllowGcP,
                            al_put(LocMap, Vid, ['raw-slot', RawNext]),
                            GcNext,
                            al_wrap((RawNext + 1)),
                            al_put(RawSizes, RawNext, Sz),
                            al_cons(Iv, IvAcc),
                            BlkPools
                        )
                end;
                false -> case ((Rk =:= fp) orelse (Rk =:= simd)) of
                    true -> Pick = xa_air_ra_fast_pick_local(Lfp, S, E, ClobMap),
                    case (not (Pick =:= nil orelse Pick =:= [])) of
                        true ->
                            xa_air_ra_fast_assign_safe(
                                Vregs,
                                al_wrap((I + 1)),
                                N,
                                Target,
                                CrossM,
                                SpCrossM,
                                CallCrossM,
                                ArenaM,
                                FixedM,
                                Spans,
                                DefBlk,
                                ClobMap,
                                AllowGcP,
                                al_put(LocMap, Vid, al_car(Pick)),
                                GcNext,
                                RawNext,
                                RawSizes,
                                al_cons(Iv, IvAcc),
                                al_put(BlkPools, MyBlk, al_cons(Lscr, al_cdr(Pick)))
                            );
                        false ->
                            Sz_1 = case (Rk =:= simd) of
                                true -> 16;
                                false -> 8
                            end,
                            xa_air_ra_fast_assign_safe(
                                Vregs,
                                al_wrap((I + 1)),
                                N,
                                Target,
                                CrossM,
                                SpCrossM,
                                CallCrossM,
                                ArenaM,
                                FixedM,
                                Spans,
                                DefBlk,
                                ClobMap,
                                AllowGcP,
                                al_put(LocMap, Vid, ['raw-slot', RawNext]),
                                GcNext,
                                al_wrap((RawNext + 1)),
                                al_put(RawSizes, RawNext, Sz_1),
                                al_cons(Iv, IvAcc),
                                BlkPools
                            )
                    end;
                    false -> Pick_1 = xa_air_ra_fast_pick_local(Lscr, S, E, ClobMap),
                    case (not (Pick_1 =:= nil orelse Pick_1 =:= [])) of
                        true -> xa_air_ra_fast_assign_safe(
                            Vregs,
                            al_wrap((I + 1)),
                            N,
                            Target,
                            CrossM,
                            SpCrossM,
                            CallCrossM,
                            ArenaM,
                            FixedM,
                            Spans,
                            DefBlk,
                            ClobMap,
                            AllowGcP,
                            al_put(LocMap, Vid, al_car(Pick_1)),
                            GcNext,
                            RawNext,
                            RawSizes,
                            al_cons(Iv, IvAcc),
                            al_put(BlkPools, MyBlk, al_cons(al_cdr(Pick_1), Lfp))
                        );
                        false -> case (al_truthy(AllowGcP) andalso (Rk =:= val)) of
                            true -> xa_air_ra_fast_assign_safe(
                                Vregs,
                                al_wrap((I + 1)),
                                N,
                                Target,
                                CrossM,
                                SpCrossM,
                                CallCrossM,
                                ArenaM,
                                FixedM,
                                Spans,
                                DefBlk,
                                ClobMap,
                                AllowGcP,
                                al_put(LocMap, Vid, ['gc-slot', GcNext]),
                                al_wrap((GcNext + 1)),
                                RawNext,
                                RawSizes,
                                al_cons(Iv, IvAcc),
                                BlkPools
                            );
                            false -> xa_air_ra_fast_assign_safe(
                                Vregs,
                                al_wrap((I + 1)),
                                N,
                                Target,
                                CrossM,
                                SpCrossM,
                                CallCrossM,
                                ArenaM,
                                FixedM,
                                Spans,
                                DefBlk,
                                ClobMap,
                                AllowGcP,
                                al_put(LocMap, Vid, ['raw-slot', RawNext]),
                                GcNext,
                                al_wrap((RawNext + 1)),
                                al_put(RawSizes, RawNext, 8),
                                al_cons(Iv, IvAcc),
                                BlkPools
                            )
                        end
                    end
                end
            end
    end.

%% Strict O(N) fallback/sandbox register allocator requiring no backward liveness iteration while preserving all GC/ABI invariants.
xa_air_ra_allocate_fast_opts(Mfn, Target, NeedMovesP) ->
    Blks = al_at(Mfn, 3),
    Vregs = al_at(Mfn, 2),
    Order = xa_air_ra_lin_order(Mfn),
    Acfg = xa_air_ra_compute_arena_cfg(Blks, Order),
    IdMap = al_car(Acfg),
    ArenaIn = al_cdr(Acfg),
    Scan = xa_air_ra_fast_scan_blks(
        Blks,
        Order,
        IdMap,
        ArenaIn,
        0,
        #{},
        #{},
        #{},
        #{},
        #{},
        #{},
        #{},
        #{},
        #{},
        nil,
        nil,
        nil,
        nil,
        nil,
        nil,
        #{}
    ),
    DefBlk = al_nth(0, Scan),
    CrossM = al_nth(1, Scan),
    SpCrossM = al_nth(2, Scan),
    CallCrossM = al_nth(3, Scan),
    ArenaM = al_nth(4, Scan),
    FixedM = al_nth(5, Scan),
    Spans = al_nth(6, Scan),
    FrList = al_nth(7, Scan),
    SpList = al_nth(8, Scan),
    CallList = al_nth(9, Scan),
    ClobList = al_nth(10, Scan),
    AeList = al_nth(11, Scan),
    FclobList = al_nth(12, Scan),
    BlkSpans = al_nth(13, Scan),
    ClobMap = xa_air_ra_build_clob_map(Target, SpList, CallList, ClobList),
    Csps = xa_air_ra_csp_positions(Order, Blks, BlkSpans, nil),
    AllowGcP = xa_air_ra_allow_gc_spill_p(Mfn, true, SpList),
    Ares = xa_air_ra_fast_assign_safe(
        Vregs,
        0,
        al_len(Vregs),
        Target,
        CrossM,
        SpCrossM,
        CallCrossM,
        ArenaM,
        FixedM,
        Spans,
        DefBlk,
        ClobMap,
        AllowGcP,
        #{},
        0,
        0,
        #{},
        nil,
        #{}
    ),
    Ivs = al_nth(4, Ares),
    Ivinfo = al_vec([
        'ra-ivinfo',
        Ivs,
        FrList,
        SpList,
        CallList,
        ClobList,
        AeList,
        BlkSpans,
        #{},
        FclobList,
        Csps
    ]),
    xa_air_ra_finalize_frame_and_res_opts(
        fast,
        Mfn,
        Target,
        Order,
        Ivinfo,
        Ivs,
        al_nth(0, Ares),
        al_nth(1, Ares),
        al_nth(2, Ares),
        al_nth(3, Ares),
        nil,
        NeedMovesP
    ).

%% Fast O(N) sandbox register allocator entry point with move-list generation enabled.
xa_air_ra_allocate_fast(Mfn, Target) ->
    xa_air_ra_allocate_fast_opts(Mfn, Target, true).

%% Note: val in raw-slot is ONLY permitted when (not counted-p) (leaf/noalloc with zero safepoints & zero catch)
%% Raw values (raw-int/fp/simd) crossing EITHER safepoint OR call may NEVER use scratch or fp!
xa_air_ra_chk_loc_allowed_p(Rk, CrossSp, CrossCall, CountedP, Loc, Target) ->
    case (Rk =:= val) of
        true -> case al_truthy(xa_air_ra_gc_slot_p(Loc)) of
            true -> CountedP;
            false -> case al_truthy(xa_air_ra_raw_slot_p(Loc)) of
                true -> (not al_truthy(CountedP));
                false -> case is_list(Loc) of
                    true -> Cls = xa_air_ra_tgt_reg_class(Target, Loc),
                    case (Cls =:= root) of
                        true -> true;
                        false -> case (Cls =:= scratch) of
                            true -> ((not al_truthy(CrossSp)) andalso (not al_truthy(CrossCall)));
                            false -> nil
                        end
                    end;
                    false -> nil
                end
            end
        end;
        false -> case (Rk =:= 'raw-int') of
            true -> case al_truthy(xa_air_ra_raw_slot_p(Loc)) of
                true -> true;
                false -> case al_truthy(xa_air_ra_gc_slot_p(Loc)) of
                    true -> nil;
                    false -> case is_list(Loc) of
                        true -> Cls_1 = xa_air_ra_tgt_reg_class(Target, Loc),
                        case (Cls_1 =:= rawsave) of
                            true -> true;
                            false -> case (Cls_1 =:= root) of
                                true -> (not al_truthy(CountedP));
                                false -> case (Cls_1 =:= scratch) of
                                    true -> ((not al_truthy(CrossSp)) andalso (not al_truthy(CrossCall)));
                                    false -> nil
                                end
                            end
                        end;
                        false -> nil
                    end
                end
            end;
            false -> case (Rk =:= fp) of
                true -> case al_truthy(xa_air_ra_raw_slot_p(Loc)) of
                    true -> true;
                    false -> case al_truthy(xa_air_ra_gc_slot_p(Loc)) of
                        true -> nil;
                        false -> case is_list(Loc) of
                            true -> Cls_2 = xa_air_ra_tgt_reg_class(Target, Loc),
                            case (Cls_2 =:= fpsave) of
                                true -> true;
                                false -> case (Cls_2 =:= fp) of
                                    true -> ((not al_truthy(CrossSp)) andalso (not al_truthy(CrossCall)));
                                    false -> nil
                                end
                            end;
                            false -> nil
                        end
                    end
                end;
                false -> case (Rk =:= simd) of
                    true -> case al_truthy(xa_air_ra_raw_slot_p(Loc)) of
                        true -> true;
                        false -> case al_truthy(xa_air_ra_gc_slot_p(Loc)) of
                            true -> nil;
                            false -> case is_list(Loc) of
                                true -> Cls_3 = xa_air_ra_tgt_reg_class(Target, Loc),
                                ((Cls_3 =:= fp) andalso (not al_truthy(CrossSp)) andalso (not al_truthy(CrossCall)));
                                false -> nil
                            end
                        end
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Builds a set map of physical register names listed in `saved-roots` (unwrapping `(slot . reg)` pairs when counted).
xa_air_ra_chk_saved_roots_set(SavedRoots, CountedP, M) ->
    case (SavedRoots =:= nil orelse SavedRoots =:= []) of
        true -> M;
        false ->
            It = al_car(SavedRoots),
            R = case (al_truthy(CountedP) andalso (is_list(It) andalso It =/= [])) of
                true -> al_cdr(It);
                false -> It
            end,
            xa_air_ra_chk_saved_roots_set(al_cdr(SavedRoots), CountedP, al_put(M, R, true))
    end.

%% Verifies that every required callee-saved register (e.g. under `has-catch`) is present in the result's saved set.
xa_air_ra_chk_all_present(Regs, SavedM, Label, Errs) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> Errs;
        false ->
            R = al_car(Regs),
            case (not maps:is_key(R, SavedM)) of
                true ->
                    xa_air_ra_chk_all_present(
                        al_cdr(Regs),
                        SavedM,
                        Label,
                        al_cons((Label ++ (": missing saved reg " ++ R)), Errs)
                    );
                false -> xa_air_ra_chk_all_present(al_cdr(Regs), SavedM, Label, Errs)
            end
    end.

%% Verifies exact element-by-element agreement between the result's `loc-vec` and `loc-map`.
xa_air_ra_chk_loc_vec(Vregs, I, N, LocVec, LocMap, Errs) ->
    case (I >= N) of
        true -> Errs;
        false ->
            Vid = al_at(al_at(Vregs, I), 0),
            Mloc = maps:get(Vid, LocMap, nil),
            Vloc = al_at(LocVec, I),
            case (Mloc =:= Vloc) of
                true -> xa_air_ra_chk_loc_vec(Vregs, al_wrap((I + 1)), N, LocVec, LocMap, Errs);
                false ->
                    xa_air_ra_chk_loc_vec(
                        Vregs,
                        al_wrap((I + 1)),
                        N,
                        LocVec,
                        LocMap,
                        al_cons(("loc-vec mismatch at index " ++ al_str(I)), Errs)
                    )
            end
    end.

%% Audits every interval for completeness, R1/R2 legality, must-spill, R4 callee-save/GC-slot bounds, clobbers, and overlap buckets.
xa_air_ra_chk_ivs_loop(Ivs, LocMap, Target, CountedP, KRoots, NGcSlots, SavedRootM, SavedRawM, SavedFpM, ClobMap, Buckets, RawSizes, Errs) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> [Buckets, RawSizes, Errs];
        false ->
            Iv = al_car(Ivs),
            Vid = al_at(Iv, 0),
            Rk = xa_air_ra_rep_kind(al_at(Iv, 1)),
            S = al_at(Iv, 2),
            E = al_at(Iv, 3),
            CrossSp = al_at(Iv, 4),
            CrossCall = al_at(Iv, 5),
            MustSpill = al_at(Iv, 9),
            Loc = maps:get(Vid, LocMap, nil),
            case (Loc =:= nil orelse Loc =:= []) of
                true ->
                    xa_air_ra_chk_ivs_loop(
                        al_cdr(Ivs),
                        LocMap,
                        Target,
                        CountedP,
                        KRoots,
                        NGcSlots,
                        SavedRootM,
                        SavedRawM,
                        SavedFpM,
                        ClobMap,
                        Buckets,
                        RawSizes,
                        al_cons(("missing allocation for vreg " ++ al_str(Vid)), Errs)
                    );
                false ->
                    Errs1 = case (is_list(Loc) andalso
                        (al_truthy(xa_air_ra_tgt_is_pinned_p(Target, Loc)) orelse
                            al_truthy(xa_air_ra_tgt_is_reserved_p(Target, Loc)))) of
                        true -> al_cons(("pinned/reserved reg assigned to vreg " ++ (al_str(Vid) ++ (": " ++ Loc))), Errs);
                        false -> Errs
                    end,
                    Errs2 = case (not al_truthy(xa_air_ra_chk_loc_allowed_p(Rk, CrossSp, CrossCall, CountedP, Loc, Target))) of
                        true -> al_cons(("R1/R2 violation on vreg " ++ (al_str(Vid) ++ (" loc=" ++ format_sexp(Loc)))), Errs1);
                        false -> Errs1
                    end,
                    Errs3 = case (al_truthy(MustSpill) andalso (not al_truthy(xa_air_ra_any_slot_p(Loc)))) of
                        true -> al_cons(("catch handler live-in not spilled for vreg " ++ al_str(Vid)), Errs2);
                        false -> Errs2
                    end,
                    Errs4 = case is_list(Loc) of
                        true ->
                            case (al_truthy(xa_air_ra_tgt_is_root_p(Target, Loc)) andalso (not maps:is_key(Loc, SavedRootM))) of
                                true -> al_cons(("R4 violation: used root reg not in saved-roots: " ++ Loc), Errs3);
                                false -> case (al_truthy(xa_air_ra_tgt_is_rawsave_p(Target, Loc)) andalso (not maps:is_key(Loc, SavedRawM))) of
                                    true -> al_cons(("used rawsave reg not in saved-rawsave: " ++ Loc), Errs3);
                                    false -> case (al_truthy(xa_air_ra_tgt_is_fpsave_p(Target, Loc)) andalso (not maps:is_key(Loc, SavedFpM))) of
                                        true -> al_cons(("used fpsave reg not in saved-fpsave: " ++ Loc), Errs3);
                                        false -> Errs3
                                    end
                                end
                            end;
                        false -> Errs3
                    end,
                    Errs5 = case (al_truthy(xa_air_ra_gc_slot_p(Loc)) andalso
                        ((not al_truthy(CountedP)) orelse (al_nth(1, Loc) < KRoots) orelse (al_nth(1, Loc) >= NGcSlots))) of
                        true -> al_cons(("R4 violation: gc-slot out of range or collides with saved-roots: " ++ format_sexp(Loc)), Errs4);
                        false -> Errs4
                    end,
                    Errs6 = case (is_list(Loc) andalso (S >= 0) andalso al_truthy(xa_air_ra_iv_clobbered_p(Loc, Iv, ClobMap))) of
                        true -> al_cons(("clobber violation on vreg " ++ (al_str(Vid) ++ (" reg=" ++ Loc))), Errs5);
                        false -> Errs5
                    end,
                    RawSizes1 = case al_truthy(xa_air_ra_raw_slot_p(Loc)) of
                        true ->
                            Slot = al_nth(1, Loc),
                            Sz = case (Rk =:= simd) of
                                true -> 16;
                                false -> 8
                            end,
                            PrevSz0 = maps:get(Slot, RawSizes, nil),
                            PrevSz = case (PrevSz0 =:= nil orelse PrevSz0 =:= []) of
                                true -> 0;
                                false -> PrevSz0
                            end,
                            case (Sz > PrevSz) of
                                true -> al_put(RawSizes, Slot, Sz);
                                false -> RawSizes
                            end;
                        false -> RawSizes
                    end,
                    Buckets1 = case ((S >= 0) andalso (not is_list(Loc))) of
                        true ->
                            Cur = maps:get(Loc, Buckets, nil),
                            al_put(Buckets, Loc, al_cons(Iv, Cur));
                        false -> Buckets
                    end,
                    xa_air_ra_chk_ivs_loop(
                        al_cdr(Ivs),
                        LocMap,
                        Target,
                        CountedP,
                        KRoots,
                        NGcSlots,
                        SavedRootM,
                        SavedRawM,
                        SavedFpM,
                        ClobMap,
                        Buckets1,
                        RawSizes1,
                        Errs6
                    )
            end
    end.

%% Filters `act` down to intervals still unexpired at `s` (`end >= s`, order unimportant for set-wise checks).
% local
% -spec xa_air_ra_chk_act_live(any(), integer(), any()) -> any().
xa_air_ra_chk_act_live(Act, S, Acc) ->
    case (Act =:= nil orelse Act =:= []) of
        true -> Acc;
        false -> case (al_at(al_car(Act), 3) >= S) of
            true -> xa_air_ra_chk_act_live(al_cdr(Act), S, al_cons(al_car(Act), Acc));
            false -> xa_air_ra_chk_act_live(al_cdr(Act), S, Acc)
        end
    end.

%% Checks `cur` (ranges `crs`) against every unexpired interval in `act` for exact range overlap on `loc`.
% local
xa_air_ra_chk_act_errs(Act, Cur, Crs, Loc, AdjM, Ccm, Errs) ->
    case (Act =:= nil orelse Act =:= []) of
        true -> Errs;
        false ->
            P = al_car(Act),
            Ov = case al_truthy(xa_air_ra_ranges_meet_p(xa_air_ra_iv_ranges(P), Crs)) of
                true ->
                    ((not ((al_at(Cur, 2) =:= al_at(P, 3)) andalso maps:is_key(al_cons(al_at(Cur, 0), al_at(P, 0)), AdjM))) andalso
                        (not ((not (Ccm =:= nil orelse Ccm =:= [])) andalso
                            (xa_air_ra_chk_cls(al_at(Cur, 0), Ccm) =:= xa_air_ra_chk_cls(al_at(P, 0), Ccm)))));
                false -> nil
            end,
            xa_air_ra_chk_act_errs(
                al_cdr(Act),
                Cur,
                Crs,
                Loc,
                AdjM,
                Ccm,
                case al_truthy(Ov) of
                    true -> al_cons(("overlap at loc " ++ (format_sexp(Loc) ++ (" between vregs " ++ (al_str(al_at(P, 0)) ++ (" and " ++ al_str(al_at(Cur, 0))))))), Errs);
                    false -> Errs
                end
            )
    end.

%% Checks a location's start-sorted interval list for exact live-range overlaps (tolerating edge-copy touches and copy classes).
xa_air_ra_chk_bucket_sorted(SortedIvs, Act, Loc, AdjM, Ccm, Errs) ->
    case (SortedIvs =:= nil orelse SortedIvs =:= []) of
        true -> Errs;
        false ->
            Cur = al_car(SortedIvs),
            Act1 = xa_air_ra_chk_act_live(Act, al_at(Cur, 2), nil),
            Errs1 = xa_air_ra_chk_act_errs(Act1, Cur, xa_air_ra_iv_ranges(Cur), Loc, AdjM, Ccm, Errs),
            xa_air_ra_chk_bucket_sorted(al_cdr(SortedIvs), al_cons(Cur, Act1), Loc, AdjM, Ccm, Errs1)
    end.

%% Collects `(param . source)` pairs of every block's edge copies (self-copies skipped).
xa_air_ra_chk_adj_pairs(Pairs, M) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> M;
        false -> case (al_car(al_car(Pairs)) =:= al_cdr(al_car(Pairs))) of
            true -> xa_air_ra_chk_adj_pairs(al_cdr(Pairs), M);
            false -> xa_air_ra_chk_adj_pairs(
                al_cdr(Pairs),
                al_put(M, al_cons(al_car(al_car(Pairs)), al_cdr(al_car(Pairs))), true)
            )
        end
    end.

%% Builds the `(param . source)` edge-copy pair set over all blocks.
xa_air_ra_chk_adj_blks(Blks, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            xa_air_ra_chk_adj_blks(
                Blks,
                al_wrap((I + 1)),
                N,
                xa_air_ra_chk_adj_ecs(al_at(al_at(Blks, I), 6), M)
            )
    end.

%% Adds one block's edge-copy lists to the pair set.
xa_air_ra_chk_adj_ecs(Ecs, M) ->
    case (Ecs =:= nil orelse Ecs =:= []) of
        true -> M;
        false -> xa_air_ra_chk_adj_ecs(al_cdr(Ecs), xa_air_ra_chk_adj_pairs(al_nth(1, al_car(Ecs)), M))
    end.

%% Runs non-overlap verification across every physical register and stack slot bucket.
xa_air_ra_chk_all_buckets(Keys, Buckets, AdjM, Ccm, Errs) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Errs;
        false ->
            Loc = al_car(Keys),
            Sorted = xa_air_ra_sort(maps:get(Loc, Buckets, nil), 'iv-start'),
            xa_air_ra_chk_all_buckets(
                al_cdr(Keys),
                Buckets,
                AdjM,
                Ccm,
                xa_air_ra_chk_bucket_sorted(Sorted, nil, Loc, AdjM, Ccm, Errs)
            )
    end.

%% Verifies that counted-frame `saved-roots` occupy contiguous GC slot indices `0..k-1` in order.
xa_air_ra_chk_saved_root_slots_order(SavedRoots, Idx, Errs) ->
    case (SavedRoots =:= nil orelse SavedRoots =:= []) of
        true -> Errs;
        false ->
            It = al_car(SavedRoots),
            case ((is_list(It) andalso It =/= []) andalso (al_car(It) =:= Idx)) of
                true -> xa_air_ra_chk_saved_root_slots_order(al_cdr(SavedRoots), al_wrap((Idx + 1)), Errs);
                false ->
                    xa_air_ra_chk_saved_root_slots_order(
                        al_cdr(SavedRoots),
                        al_wrap((Idx + 1)),
                        al_cons(("R4 violation: saved-root slot mismatch at index " ++ al_str(Idx)), Errs)
                    )
            end
    end.

%% Verifies that every pre/post move emitted inside a live hardware condition-flag range is marked `mov-noflags`.
xa_air_ra_chk_moves_flags(Moves, FlagRanges, Errs) ->
    case (Moves =:= nil orelse Moves =:= []) of
        true -> Errs;
        false ->
            Mv = al_car(Moves),
            Pos = al_nth(0, Mv),
            Kind = al_nth(2, Mv),
            InFlFlag = al_nth(5, Mv),
            Flav = al_nth(6, Mv),
            IsPre = ((Kind =:= reload) orelse (Kind =:= 'fixup-in') orelse (Kind =:= 'tied-copy')),
            NeedNoflags = case al_truthy(IsPre) of
                true -> xa_air_ra_in_flag_pre_p(Pos, FlagRanges);
                false -> xa_air_ra_in_flag_post_p(Pos, FlagRanges)
            end,
            case (al_truthy(NeedNoflags) andalso
                ((not al_truthy(InFlFlag)) orelse (not (Flav =:= 'mov-noflags')))) of
                true ->
                    xa_air_ra_chk_moves_flags(
                        al_cdr(Moves),
                        FlagRanges,
                        al_cons(("flag-liveness violation at pos " ++ al_str(Pos)), Errs)
                    );
                false -> xa_air_ra_chk_moves_flags(al_cdr(Moves), FlagRanges, Errs)
            end
    end.

%% Reports any MIR instruction recorded as illegally clobbering hardware flags inside an open flag-live range.
xa_air_ra_chk_flag_clobs(Fclobs, Errs) ->
    case (Fclobs =:= nil orelse Fclobs =:= []) of
        true -> Errs;
        false ->
            xa_air_ra_chk_flag_clobs(
                al_cdr(Fclobs),
                al_cons(("flag-clobbering MIR op inside flag-live range at pos " ++ al_str(al_car(Fclobs))), Errs)
            )
    end.

%% Index moves by (list pos vid kind) for O(1) lookup of fixup-in / fixup-out / tied-copy
xa_air_ra_chk_index_moves(Moves, M) ->
    case (Moves =:= nil orelse Moves =:= []) of
        true -> M;
        false ->
            Mv = al_car(Moves),
            K = [al_nth(0, Mv), al_nth(1, Mv), al_nth(2, Mv)],
            xa_air_ra_chk_index_moves(al_cdr(Moves), al_put(M, K, Mv))
    end.

%% Verifies that every fixed-register use constraint is either directly satisfied or backed by a matching `fixup-in` move.
xa_air_ra_chk_inst_uses_con(Uses, Ipos, LocMap, MvMap, Errs) ->
    case (Uses =:= nil orelse Uses =:= []) of
        true -> Errs;
        false ->
            U = al_car(Uses),
            Vid = al_at(U, 1),
            Con = al_at(U, 2),
            case ((is_list(Con) andalso Con =/= []) andalso (al_car(Con) =:= fixed)) of
                true ->
                    Preg = al_nth(1, Con),
                    Loc = maps:get(Vid, LocMap, nil),
                    case (Loc =:= Preg) of
                        true -> xa_air_ra_chk_inst_uses_con(al_cdr(Uses), Ipos, LocMap, MvMap, Errs);
                        false ->
                            Mv = maps:get([Ipos, Vid, 'fixup-in'], MvMap, nil),
                            case ((not (Mv =:= nil orelse Mv =:= [])) andalso
                                (al_nth(3, Mv) =:= Preg) andalso
                                (al_nth(4, Mv) =:= Loc)) of
                                true -> xa_air_ra_chk_inst_uses_con(al_cdr(Uses), Ipos, LocMap, MvMap, Errs);
                                false ->
                                    xa_air_ra_chk_inst_uses_con(
                                        al_cdr(Uses),
                                        Ipos,
                                        LocMap,
                                        MvMap,
                                        al_cons(("fixed use constraint unlowered for vreg " ++ (al_str(Vid) ++ (" at pos " ++ al_str(Ipos)))), Errs)
                                    )
                            end
                    end;
                false -> xa_air_ra_chk_inst_uses_con(al_cdr(Uses), Ipos, LocMap, MvMap, Errs)
            end
    end.

%% Verifies that every fixed or tied def constraint is either directly satisfied or backed by a matching `fixup-out`/`tied-copy` move.
xa_air_ra_chk_inst_defs_con(Defs, Uses, Ipos, LocMap, MvMap, Errs) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Errs;
        false ->
            D = al_car(Defs),
            Dvid = al_at(D, 1),
            Con = al_at(D, 2),
            Dpos = case (Con =:= early) of
                true -> Ipos;
                false -> al_wrap((Ipos + 1))
            end,
            Dloc = maps:get(Dvid, LocMap, nil),
            case ((is_list(Con) andalso Con =/= []) andalso (al_car(Con) =:= fixed)) of
                true -> Preg = al_nth(1, Con),
                case (Dloc =:= Preg) of
                    true -> xa_air_ra_chk_inst_defs_con(al_cdr(Defs), Uses, Ipos, LocMap, MvMap, Errs);
                    false ->
                        Mv = maps:get([Dpos, Dvid, 'fixup-out'], MvMap, nil),
                        case ((not (Mv =:= nil orelse Mv =:= [])) andalso
                            (al_nth(3, Mv) =:= Dloc) andalso
                            (al_nth(4, Mv) =:= Preg)) of
                            true -> xa_air_ra_chk_inst_defs_con(al_cdr(Defs), Uses, Ipos, LocMap, MvMap, Errs);
                            false ->
                                xa_air_ra_chk_inst_defs_con(
                                    al_cdr(Defs),
                                    Uses,
                                    Ipos,
                                    LocMap,
                                    MvMap,
                                    al_cons(("fixed def constraint unlowered for vreg " ++ (al_str(Dvid) ++ (" at pos " ++ al_str(Dpos)))), Errs)
                                )
                        end
                end;
                false -> case ((is_list(Con) andalso Con =/= []) andalso (al_car(Con) =:= tied) andalso al_pairp(al_cdr(Con))) of
                    true -> Uidx = al_nth(1, Con),
                    case (is_number(Uidx) andalso (Uidx >= 0) andalso (Uidx < xa_list_len(Uses))) of
                        true ->
                            Uvid = al_at(al_nth(Uidx, Uses), 1),
                            Uloc = maps:get(Uvid, LocMap, nil),
                            case (Dloc =:= Uloc) of
                                true -> xa_air_ra_chk_inst_defs_con(al_cdr(Defs), Uses, Ipos, LocMap, MvMap, Errs);
                                false ->
                                    Mv_1 = maps:get([Ipos, Dvid, 'tied-copy'], MvMap, nil),
                                    case ((not (Mv_1 =:= nil orelse Mv_1 =:= [])) andalso
                                        (al_nth(3, Mv_1) =:= Dloc) andalso
                                        (al_nth(4, Mv_1) =:= Uloc)) of
                                        true -> xa_air_ra_chk_inst_defs_con(al_cdr(Defs), Uses, Ipos, LocMap, MvMap, Errs);
                                        false ->
                                            xa_air_ra_chk_inst_defs_con(
                                                al_cdr(Defs),
                                                Uses,
                                                Ipos,
                                                LocMap,
                                                MvMap,
                                                al_cons(("tied def constraint unlowered for vreg " ++ (al_str(Dvid) ++ (" at pos " ++ al_str(Ipos)))), Errs)
                                            )
                                    end
                            end;
                        false -> xa_air_ra_chk_inst_defs_con(al_cdr(Defs), Uses, Ipos, LocMap, MvMap, Errs)
                    end;
                    false -> xa_air_ra_chk_inst_defs_con(al_cdr(Defs), Uses, Ipos, LocMap, MvMap, Errs)
                end
            end
    end.

%% Audits operand constraint satisfaction across every instruction in one basic block.
xa_air_ra_chk_constraints_insts(Minsts, I, N, Bstart, LocMap, MvMap, Errs) ->
    case (I >= N) of
        true -> Errs;
        false ->
            Ipos = al_wrap((Bstart + al_wrap((2 * al_wrap((I + 1)))))),
            Mi = al_at(Minsts, I),
            Uses = al_at(Mi, 1),
            Defs = al_at(Mi, 2),
            _Th1 = Errs,
            _Th2 = xa_air_ra_chk_inst_uses_con(Uses, Ipos, LocMap, MvMap, _Th1),
            _Th3 = xa_air_ra_chk_inst_defs_con(Defs, Uses, Ipos, LocMap, MvMap, _Th2),
            xa_air_ra_chk_constraints_insts(Minsts, al_wrap((I + 1)), N, Bstart, LocMap, MvMap, _Th3)
    end.

%% Audits operand constraint lowering across all blocks in RPO order.
xa_air_ra_chk_constraints_blks(Blks, Ord, BlkSpans, LocMap, MvMap, Errs) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> Errs;
        false ->
            Bid = al_car(Ord),
            Blk = al_at(Blks, Bid),
            Bh = maps:get(Bid, BlkSpans, nil),
            Bstart = case (Bh =:= nil orelse Bh =:= []) of
                true -> 0;
                false -> al_car(Bh)
            end,
            Minsts = al_at(Blk, 4),
            xa_air_ra_chk_constraints_blks(
                Blks,
                al_cdr(Ord),
                BlkSpans,
                LocMap,
                MvMap,
                xa_air_ra_chk_constraints_insts(Minsts, 0, al_len(Minsts), Bstart, LocMap, MvMap, Errs)
            )
    end.

%% Looks up the scrub-plan entry corresponding to an `h.arena.exit` linear position.
xa_air_ra_chk_ae_find(AePos, ScrubPlan) ->
    case (ScrubPlan =:= nil orelse ScrubPlan =:= []) of
        true -> nil;
        false -> case (al_nth(0, al_car(ScrubPlan)) =:= AePos) of
            true -> al_car(ScrubPlan);
            false -> xa_air_ra_chk_ae_find(AePos, al_cdr(ScrubPlan))
        end
    end.

%% Reports any dead arena-born root location omitted from an `h.arena.exit` scrub list.
xa_air_ra_chk_ae_missing(Expected, ScrubM, AePos, Errs) ->
    case (Expected =:= nil orelse Expected =:= []) of
        true -> Errs;
        false ->
            Loc = al_car(Expected),
            case (not maps:is_key(Loc, ScrubM)) of
                true ->
                    xa_air_ra_chk_ae_missing(
                        al_cdr(Expected),
                        ScrubM,
                        AePos,
                        al_cons(("arena-exit scrub missing loc " ++ (format_sexp(Loc) ++ (" at pos " ++ al_str(AePos)))), Errs)
                    );
                false -> xa_air_ra_chk_ae_missing(al_cdr(Expected), ScrubM, AePos, Errs)
            end
    end.

%% Reports any `h.arena.exit` scrub entry that would erroneously overwrite a value still live across the exit.
xa_air_ra_chk_ae_live(ScrubLocs, LiveLocs, AePos, Errs) ->
    case (ScrubLocs =:= nil orelse ScrubLocs =:= []) of
        true -> Errs;
        false ->
            Loc = al_car(ScrubLocs),
            case maps:is_key(Loc, LiveLocs) of
                true ->
                    xa_air_ra_chk_ae_live(
                        al_cdr(ScrubLocs),
                        LiveLocs,
                        AePos,
                        al_cons(("arena-exit scrub overwrites live loc " ++ (format_sexp(Loc) ++ (" at pos " ++ al_str(AePos)))), Errs)
                    );
                false -> xa_air_ra_chk_ae_live(al_cdr(ScrubLocs), LiveLocs, AePos, Errs)
            end
    end.

%% Verifies each `h.catch.enter` handler edge from `bid` agrees with the handler block's entry arena stack.
xa_air_ra_chk_arena_h_edges(HEdges, Bid, Nblks, ArenaIn, Errs) ->
    case (HEdges =:= nil orelse HEdges =:= []) of
        true -> Errs;
        false ->
            He = al_car(HEdges),
            Hid = al_nth(0, He),
            HStk = al_nth(1, He),
            case ((Hid >= 0) andalso
                (Hid < Nblks) andalso
                ((not maps:is_key(Hid, ArenaIn)) orelse (not (maps:get(Hid, ArenaIn, nil) =:= HStk)))) of
                true ->
                    xa_air_ra_chk_arena_h_edges(
                        al_cdr(HEdges),
                        Bid,
                        Nblks,
                        ArenaIn,
                        al_cons(("arena-cfg handler stack mismatch from block " ++ (al_str(Bid) ++ (" to " ++ al_str(Hid)))), Errs)
                    );
                false -> xa_air_ra_chk_arena_h_edges(al_cdr(HEdges), Bid, Nblks, ArenaIn, Errs)
            end
    end.

%% Verifies every normal successor edge from `bid` (xa-air-ra-mblk-norm-succs) agrees with `out-stk` on its target's
%% entry arena stack, a jump into a handler included; abnormal catch edges are left to xa-air-ra-chk-arena-h-edges.
xa_air_ra_chk_arena_succ_edges(Succs, Bid, OutStk, Nblks, ArenaIn, Errs) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> Errs;
        false ->
            S = al_car(Succs),
            case ((S >= 0) andalso
                (S < Nblks) andalso
                ((not maps:is_key(S, ArenaIn)) orelse (not (maps:get(S, ArenaIn, nil) =:= OutStk)))) of
                true ->
                    xa_air_ra_chk_arena_succ_edges(
                        al_cdr(Succs),
                        Bid,
                        OutStk,
                        Nblks,
                        ArenaIn,
                        al_cons(("arena-cfg edge stack mismatch from block " ++ (al_str(Bid) ++ (" to " ++ al_str(S)))), Errs)
                    );
                false -> xa_air_ra_chk_arena_succ_edges(al_cdr(Succs), Bid, OutStk, Nblks, ArenaIn, Errs)
            end
    end.

%% Walks reachable blocks in `ord` to confirm every normal and `h.catch.enter` edge agrees on arena-region stacks.
xa_air_ra_chk_arena_cfg_blks(Ord, Blks, Nblks, IdMap, ArenaIn, CstkIn, Errs) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> Errs;
        false ->
            Bid = al_car(Ord),
            case (not maps:is_key(Bid, ArenaIn)) of
                true -> xa_air_ra_chk_arena_cfg_blks(al_cdr(Ord), Blks, Nblks, IdMap, ArenaIn, CstkIn, Errs);
                false ->
                    Blk = al_at(Blks, Bid),
                    Minsts = xa_air_ra_mblk_minsts(Blk),
                    Step = xa_air_ra_arena_blk_step(
                        Minsts,
                        0,
                        al_len(Minsts),
                        Bid,
                        IdMap,
                        maps:get(Bid, ArenaIn, nil),
                        maps:get(Bid, CstkIn, nil),
                        xa_air_ra_mblk_catch_enters(Blk),
                        nil
                    ),
                    _Th1 = Errs,
                    _Th2 = xa_air_ra_chk_arena_h_edges(al_at(Step, 2), Bid, Nblks, ArenaIn, _Th1),
                    _Th3 = xa_air_ra_chk_arena_succ_edges(
                        xa_air_ra_mblk_norm_succs(Blk),
                        Bid,
                        al_at(Step, 0),
                        Nblks,
                        ArenaIn,
                        _Th2
                    ),
                    xa_air_ra_chk_arena_cfg_blks(al_cdr(Ord), Blks, Nblks, IdMap, ArenaIn, CstkIn, _Th3)
            end
    end.

%% Independent region-based scrub verification
%% Recomputes expected arena-exit scrub sets from the checker's precise live locations (`ae-m`: ae-pos -> locations of
%% val vregs live across it) and checks every exit for missing scrubs and live-value clobbers.
xa_air_ra_chk_arena_exits(AeList, ScrubPlan, Ivs, LocMap, Target, AeM, Errs) ->
    case (AeList =:= nil orelse AeList =:= []) of
        true -> Errs;
        false ->
            Ae = al_car(AeList),
            AePos = al_nth(0, Ae),
            ResVids = al_nth(1, Ae),
            ClosingRid = al_nth(2, Ae),
            Lm0 = maps:get(AePos, AeM, nil),
            LiveLocs = case (Lm0 =:= nil orelse Lm0 =:= []) of
                true -> #{};
                false -> Lm0
            end,
            Expected = xa_air_ra_scrub_locs_for_ae(Ivs, ClosingRid, ResVids, LiveLocs, LocMap, Target, #{}, nil),
            Entry = xa_air_ra_chk_ae_find(AePos, ScrubPlan),
            case (Entry =:= nil orelse Entry =:= []) of
                true ->
                    xa_air_ra_chk_arena_exits(
                        al_cdr(AeList),
                        ScrubPlan,
                        Ivs,
                        LocMap,
                        Target,
                        AeM,
                        al_cons(("missing scrub-plan entry for arena-exit at pos " ++ al_str(AePos)), Errs)
                    );
                false ->
                    Slocs = al_nth(1, Entry),
                    Sm = xa_air_ra_wl_set_loop(Slocs, #{}),
                    _Th1 = Errs,
                    _Th2 = xa_air_ra_chk_ae_missing(Expected, Sm, AePos, _Th1),
                    _Th3 = xa_air_ra_chk_ae_live(Slocs, LiveLocs, AePos, _Th2),
                    xa_air_ra_chk_arena_exits(al_cdr(AeList), ScrubPlan, Ivs, LocMap, Target, AeM, _Th3)
            end
    end.

%% Verifies that a sequentialized parallel-copy move list contains zero illegal memory-to-memory moves.
xa_air_ra_chk_parcopy_movs(Movs, Errs) ->
    case (Movs =:= nil orelse Movs =:= []) of
        true -> Errs;
        false ->
            M = al_car(Movs),
            case ((is_list(M) andalso M =/= []) andalso
                (al_car(M) =:= mov) andalso
                al_truthy(xa_air_ra_parcopy_slot_p(al_nth(1, M))) andalso
                al_truthy(xa_air_ra_parcopy_slot_p(al_nth(2, M)))) of
                true -> xa_air_ra_chk_parcopy_movs(al_cdr(Movs), al_cons("parcopy emitted illegal mem-to-mem mov", Errs));
                false -> xa_air_ra_chk_parcopy_movs(al_cdr(Movs), Errs)
            end
    end.

%% Audits all resolved edge parallel copies for resolver errors and forbidden memory-to-memory moves.
xa_air_ra_chk_parcopies(Pcs, Errs) ->
    case (Pcs =:= nil orelse Pcs =:= []) of
        true -> Errs;
        false ->
            Movs = al_nth(2, al_car(Pcs)),
            case ((is_list(Movs) andalso Movs =/= []) andalso (al_car(Movs) =:= err)) of
                true -> xa_air_ra_chk_parcopies(al_cdr(Pcs), al_cons(("parcopy error: " ++ al_nth(1, Movs)), Errs));
                false -> xa_air_ra_chk_parcopies(al_cdr(Pcs), xa_air_ra_chk_parcopy_movs(Movs, Errs))
            end
    end.

%% Tallies 16-byte SIMD vs 8-byte scalar raw slots observed by the checker to independently validate `raw-bytes`.
% -spec xa_air_ra_chk_sum_raw_sizes(xa_air_ra_iset(), xa_air_ra_int_map(), integer(), integer()) -> xa_air_ra_int_pair().
xa_air_ra_chk_sum_raw_sizes(Keys, RawSizes, N16, N8) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> al_cons(N16, N8);
        false ->
            Sz = maps:get(al_car(Keys), RawSizes, nil),
            case (Sz > 8) of
                true -> xa_air_ra_chk_sum_raw_sizes(al_cdr(Keys), RawSizes, al_wrap((N16 + 1)), N8);
                false -> xa_air_ra_chk_sum_raw_sizes(al_cdr(Keys), RawSizes, N16, al_wrap((N8 + 1)))
            end
    end.

%% True when save-plan entries `ents` hold a `(loc save-loc rk)` pair saving register `loc` with kind `rk`.
xa_air_ra_chk_plan_has_p(Ents, Loc, Rk) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> nil;
        false -> case ((al_nth(0, al_car(Ents)) =:= Loc) andalso (al_nth(2, al_car(Ents)) =:= Rk)) of
            true -> true;
            false -> xa_air_ra_chk_plan_has_p(al_cdr(Ents), Loc, Rk)
        end
    end.

%% Checks the vregs live across one checker-visited instruction (independent of the interval builder): across a call
%% or safepoint they need a location legal there (R1/R2 rules with both crossing flags set); across a cold safepoint a
%% caller-saved register must be saved by the plan (never a SIMD value); and no clobbered register may hold them.
xa_air_ra_chk_precise_vids(Vids, Defs, SpP, CallP, CspP, Clobs, Ents, LocMap, VrepM, Target, CountedP, Ipos, Errs) ->
    case (Vids =:= nil orelse Vids =:= []) of
        true -> Errs;
        false ->
            Vid = al_car(Vids),
            Loc = maps:get(Vid, LocMap, nil),
            Rk = xa_air_ra_rep_kind(maps:get(Vid, VrepM, nil)),
            CsaveP = case al_truthy(CspP) of
                true ->
                    case is_list(Loc) of
                        true ->
                            case xa_air_ra_tgt_is_scratch_p(Target, Loc) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_air_ra_tgt_is_fp_p(Target, Loc)
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Errs1 = case ((Loc =:= nil orelse Loc =:= []) orelse maps:is_key(Vid, Defs)) of
                true -> Errs;
                false -> case ((al_truthy(SpP) orelse
                        al_truthy(CallP) orelse
                        (al_truthy(CspP) andalso (not al_truthy(CsaveP)))) andalso
                    (not al_truthy(xa_air_ra_chk_loc_allowed_p(
                        Rk,
                        case SpP of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> CspP end,
                        CallP,
                        CountedP,
                        Loc,
                        Target
                    )))) of
                    true -> al_cons(("live-across violation on vreg " ++ (al_str(Vid) ++ (" loc=" ++ (format_sexp(Loc) ++ (" at pos " ++ al_str(Ipos)))))), Errs);
                    false -> case (is_list(Loc) andalso al_truthy(xa_air_ra_in_list_p(Loc, Clobs))) of
                        true -> al_cons(("live-across clobber of vreg " ++ (al_str(Vid) ++ (" reg=" ++ (Loc ++ (" at pos " ++ al_str(Ipos)))))), Errs);
                        false -> case (al_truthy(CsaveP) andalso
                            ((Rk =:= simd) orelse (not al_truthy(xa_air_ra_chk_plan_has_p(Ents, Loc, Rk))))) of
                            true -> al_cons(("cold-safepoint save missing for vreg " ++ (al_str(Vid) ++ (" reg=" ++ (Loc ++ (" at pos " ++ al_str(Ipos)))))), Errs);
                            false -> Errs
                        end
                    end
                end
            end,
            xa_air_ra_chk_precise_vids(
                al_cdr(Vids),
                Defs,
                SpP,
                CallP,
                CspP,
                Clobs,
                Ents,
                LocMap,
                VrepM,
                Target,
                CountedP,
                Ipos,
                Errs1
            )
    end.

%% Removes the vregs of `opnds` from the live set map.
xa_air_ra_chk_live_kill(Opnds, Live) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> Live;
        false -> xa_air_ra_chk_live_kill(al_cdr(Opnds), maps:remove(al_at(al_car(Opnds), 1), Live))
    end.

%% Adds the vregs of `opnds` to the live set map.
xa_air_ra_chk_live_gen(Opnds, Live) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> Live;
        false -> xa_air_ra_chk_live_gen(al_cdr(Opnds), al_put(Live, al_at(al_car(Opnds), 1), true))
    end.

%% Checker definition counts: adds one definition to the count of every operand vreg in `opnds`.
xa_air_ra_chk_cc_count_opnds(Opnds, M) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> M;
        false ->
            V = al_at(al_car(Opnds), 1),
            C = maps:get(V, M, nil),
            xa_air_ra_chk_cc_count_opnds(
                al_cdr(Opnds),
                al_put(M, V, case (C =:= nil orelse C =:= []) of
                    true -> 1;
                    false -> al_wrap((C + 1))
                end)
            )
    end.

%% Adds one definition to the count of every vreg in `vids` (block parameters).
xa_air_ra_chk_cc_count_vids(Vids, M) ->
    case (Vids =:= nil orelse Vids =:= []) of
        true -> M;
        false ->
            C = maps:get(al_car(Vids), M, nil),
            xa_air_ra_chk_cc_count_vids(
                al_cdr(Vids),
                al_put(M, al_car(Vids), case (C =:= nil orelse C =:= []) of
                    true -> 1;
                    false -> al_wrap((C + 1))
                end)
            )
    end.

%% Definition counts of minsts[i..n).
xa_air_ra_chk_cc_count_insts(Minsts, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            xa_air_ra_chk_cc_count_insts(
                Minsts,
                al_wrap((I + 1)),
                N,
                xa_air_ra_chk_cc_count_opnds(al_at(al_at(Minsts, I), 2), M)
            )
    end.

%% Checker copy classes, computed independently of the allocator: definition counts over the blocks of the linear
%% order `ord` (the blocks the allocator numbers).
xa_air_ra_chk_cc_count(Ord, Blks, M) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> M;
        false ->
            Blk = al_at(Blks, al_car(Ord)),
            xa_air_ra_chk_cc_count(
                al_cdr(Ord),
                Blks,
                xa_air_ra_chk_cc_count_insts(
                    al_at(Blk, 4),
                    0,
                    al_len(al_at(Blk, 4)),
                    xa_air_ra_chk_cc_count_vids(al_at(Blk, 3), M)
                )
            )
    end.

%% Direct sources `d -> u` of the pure copies (one def, one use, both vregs defined exactly once) in minsts[i..n).
xa_air_ra_chk_cc_src_insts(Minsts, I, N, Cnt, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Mi = al_at(Minsts, I),
            Defs = al_at(Mi, 2),
            Uses = al_at(Mi, 1),
            D = case ((is_list(Defs) andalso Defs =/= []) andalso al_null(al_cdr(Defs))) of
                true -> al_at(al_car(Defs), 1);
                false -> nil
            end,
            U = case ((is_list(Uses) andalso Uses =/= []) andalso al_null(al_cdr(Uses))) of
                true -> al_at(al_car(Uses), 1);
                false -> nil
            end,
            xa_air_ra_chk_cc_src_insts(
                Minsts,
                al_wrap((I + 1)),
                N,
                Cnt,
                case ((not (D =:= nil orelse D =:= [])) andalso
                    (not (U =:= nil orelse U =:= [])) andalso
                    (not (D =:= U)) andalso
                    (maps:get(D, Cnt, nil) =:= 1) andalso
                    (maps:get(U, Cnt, nil) =:= 1) andalso
                    al_truthy(xa_air_ra_copy_op_p(al_at(Mi, 0)))) of
                    true -> al_put(M, D, U);
                    false -> M
                end
            )
    end.

%% Direct copy sources over the blocks of `ord`.
xa_air_ra_chk_cc_src(Ord, Blks, Cnt, M) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> M;
        false ->
            Minsts = al_at(al_at(Blks, al_car(Ord)), 4),
            xa_air_ra_chk_cc_src(
                al_cdr(Ord),
                Blks,
                Cnt,
                xa_air_ra_chk_cc_src_insts(Minsts, 0, al_len(Minsts), Cnt, M)
            )
    end.

%% Follows copy sources from `v` to the class root (at most `k` hops; past that the copy `v0` is its own class).
xa_air_ra_chk_cc_follow(V0, V, Src, K) ->
    U = maps:get(V, Src, nil),
    case (U =:= nil orelse U =:= []) of
        true -> V;
        false -> case (K =< 0) of
            true -> V0;
            false -> xa_air_ra_chk_cc_follow(V0, U, Src, al_wrap((K - 1)))
        end
    end.

%% Root map `vid -> root` for every copy in `ds`.
xa_air_ra_chk_cc_roots_loop(Ds, Src, M) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> M;
        false ->
            xa_air_ra_chk_cc_roots_loop(
                al_cdr(Ds),
                Src,
                al_put(M, al_car(Ds), xa_air_ra_chk_cc_follow(al_car(Ds), al_car(Ds), Src, 64))
            )
    end.

%% The checker's copy-class root map of `mfn` over its linear block order `ord`.
xa_air_ra_chk_cc_roots(Mfn, Ord) ->
    Blks = al_at(Mfn, 3),
    Src = xa_air_ra_chk_cc_src(Ord, Blks, xa_air_ra_chk_cc_count(Ord, Blks, #{}), #{}),
    xa_air_ra_chk_cc_roots_loop(maps:keys(Src), Src, #{}).

%% Copy class of `v` (its root, or itself).
xa_air_ra_chk_cls(V, Ccm) ->
    R = maps:get(V, Ccm, nil),
    case (R =:= nil orelse R =:= []) of
        true -> V;
        false -> R
    end.

%% A vreg among `ws` other than `v` that is live, not defined by the instruction and of another copy class, or nil.
xa_air_ra_chk_occ_foe(Ws, V, Cls, Live, Dset, Ccm) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> nil;
        false -> case ((not (al_car(Ws) =:= V)) andalso
            maps:is_key(al_car(Ws), Live) andalso
            (not maps:is_key(al_car(Ws), Dset)) andalso
            (not (xa_air_ra_chk_cls(al_car(Ws), Ccm) =:= Cls))) of
            true -> al_car(Ws);
            false -> xa_air_ra_chk_occ_foe(al_cdr(Ws), V, Cls, Live, Dset, Ccm)
        end
    end.

%% Number of live vregs among `ws`.
xa_air_ra_chk_live_count(Ws, Live, K) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> K;
        false -> case maps:is_key(al_car(Ws), Live) of
            true -> xa_air_ra_chk_live_count(al_cdr(Ws), Live, al_wrap((K + 1)));
            false -> xa_air_ra_chk_live_count(al_cdr(Ws), Live, K)
        end
    end.

%% Reports defs whose location holds another vreg (of another copy class) live after the instruction, or another def's
%% location.
xa_air_ra_chk_def_interf(Defs, Dset, Live, Occ, LocMap, Ccm, Seen, Ipos, Errs) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Errs;
        false ->
            D = al_at(al_car(Defs), 1),
            Loc = maps:get(D, LocMap, nil),
            W = case (Loc =:= nil orelse Loc =:= []) of
                true -> nil;
                false -> xa_air_ra_chk_occ_foe(maps:get(Loc, Occ, nil), D, xa_air_ra_chk_cls(D, Ccm), Live, Dset, Ccm)
            end,
            Errs1 = case (Loc =:= nil orelse Loc =:= []) of
                true -> Errs;
                false -> case maps:is_key(Loc, Seen) of
                    true -> al_cons(("interference: two defs share " ++ (format_sexp(Loc) ++ (" at pos " ++ al_str(Ipos)))), Errs);
                    false -> case (not (W =:= nil orelse W =:= [])) of
                        true -> al_cons(("interference: def of vreg " ++ (al_str(D) ++ (" overwrites live vreg " ++ (al_str(W) ++ (" in " ++ (format_sexp(Loc) ++ (" at pos " ++ al_str(Ipos)))))))), Errs);
                        false -> Errs
                    end
                end
            end,
            xa_air_ra_chk_def_interf(
                al_cdr(Defs),
                Dset,
                Live,
                Occ,
                LocMap,
                Ccm,
                case (Loc =:= nil orelse Loc =:= []) of
                    true -> Seen;
                    false -> al_put(Seen, Loc, true)
                end,
                Ipos,
                Errs1
            )
    end.

%% Reports an early-clobber def sharing the location of another vreg the same instruction reads.
xa_air_ra_chk_early_uses(D, Dloc, Uses, LocMap, Ipos, Errs) ->
    case (Uses =:= nil orelse Uses =:= []) of
        true -> Errs;
        false -> case ((not (al_at(al_car(Uses), 1) =:= D)) andalso
            (maps:get(al_at(al_car(Uses), 1), LocMap, nil) =:= Dloc)) of
            true -> xa_air_ra_chk_early_uses(
                D,
                Dloc,
                al_cdr(Uses),
                LocMap,
                Ipos,
                al_cons(("interference: early-clobber def of vreg " ++ (al_str(D) ++ (" shares a use location at pos " ++ al_str(Ipos)))), Errs)
            );
            false -> xa_air_ra_chk_early_uses(D, Dloc, al_cdr(Uses), LocMap, Ipos, Errs)
        end
    end.

%% Applies xa-air-ra-chk-early-uses to every early-clobber def.
xa_air_ra_chk_early_interf(Defs, Uses, LocMap, Ipos, Errs) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Errs;
        false ->
            xa_air_ra_chk_early_interf(
                al_cdr(Defs),
                Uses,
                LocMap,
                Ipos,
                case ((al_at(al_car(Defs), 2) =:= early) andalso
                    (not al_null(maps:get(al_at(al_car(Defs), 1), LocMap, nil)))) of
                    true ->
                        xa_air_ra_chk_early_uses(
                            al_at(al_car(Defs), 1),
                            maps:get(al_at(al_car(Defs), 1), LocMap, nil),
                            Uses,
                            LocMap,
                            Ipos,
                            Errs
                        );
                    false -> Errs
                end
            )
    end.

%% List `ws` without `v`.
xa_air_ra_chk_list_drop(Ws, V, Acc) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> Acc;
        false -> case (al_car(Ws) =:= V) of
            true -> xa_air_ra_chk_list_drop(al_cdr(Ws), V, Acc);
            false -> xa_air_ra_chk_list_drop(al_cdr(Ws), V, al_cons(al_car(Ws), Acc))
        end
    end.

%% Removes defs from the location occupancy map (going backward a def ends its vreg's liveness).
xa_air_ra_chk_occ_kill(Defs, Occ, LocMap) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Occ;
        false ->
            D = al_at(al_car(Defs), 1),
            Loc = maps:get(D, LocMap, nil),
            Ws = case (Loc =:= nil orelse Loc =:= []) of
                true -> nil;
                false -> maps:get(Loc, Occ, nil)
            end,
            xa_air_ra_chk_occ_kill(
                al_cdr(Defs),
                case (Ws =:= nil orelse Ws =:= []) of
                    true -> Occ;
                    false ->
                        Ws1 = xa_air_ra_chk_list_drop(Ws, D, nil),
                        case (Ws1 =:= nil orelse Ws1 =:= []) of
                            true -> maps:remove(Loc, Occ);
                            false -> al_put(Occ, Loc, Ws1)
                        end
                end,
                LocMap
            )
    end.

%% Adds the vregs of `vids` (now live) to the occupancy map, reporting a location already held by a live vreg of another
%% copy class; returns `(occ . errs)`.
xa_air_ra_chk_occ_gen(Vids, Live, Occ, LocMap, Ccm, Ipos, Errs) ->
    case (Vids =:= nil orelse Vids =:= []) of
        true -> al_cons(Occ, Errs);
        false ->
            V = al_car(Vids),
            Loc = maps:get(V, LocMap, nil),
            case (Loc =:= nil orelse Loc =:= []) of
                true -> xa_air_ra_chk_occ_gen(al_cdr(Vids), Live, Occ, LocMap, Ccm, Ipos, Errs);
                false ->
                    Ws = maps:get(Loc, Occ, nil),
                    W = xa_air_ra_chk_occ_foe(Ws, V, xa_air_ra_chk_cls(V, Ccm), Live, #{}, Ccm),
                    Occ1 = case al_truthy(xa_air_ra_in_list_p(V, Ws)) of
                        true -> Occ;
                        false -> al_put(Occ, Loc, al_cons(V, Ws))
                    end,
                    xa_air_ra_chk_occ_gen(
                        al_cdr(Vids),
                        Live,
                        Occ1,
                        LocMap,
                        Ccm,
                        Ipos,
                        case (W =:= nil orelse W =:= []) of
                            true -> Errs;
                            false -> al_cons(("interference: live vregs " ++ (al_str(W) ++ (" and " ++ (al_str(V) ++ (" share " ++ (format_sexp(Loc) ++ (" at pos " ++ al_str(Ipos)))))))), Errs)
                        end
                    )
            end
    end.

%% Use-operand vreg IDs of `opnds`.
xa_air_ra_chk_opnd_vids(Opnds, Acc) ->
    case (Opnds =:= nil orelse Opnds =:= []) of
        true -> Acc;
        false -> xa_air_ra_chk_opnd_vids(al_cdr(Opnds), al_cons(al_at(al_car(Opnds), 1), Acc))
    end.

%% Reports block parameters sharing a location with each other or with another vreg live at the block start.
xa_air_ra_chk_param_interf(Params, Live, Occ, LocMap, Ccm, Seen, Bstart, Errs) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Errs;
        false ->
            P = al_car(Params),
            Loc = maps:get(P, LocMap, nil),
            W = case (Loc =:= nil orelse Loc =:= []) of
                true -> nil;
                false -> xa_air_ra_chk_occ_foe(maps:get(Loc, Occ, nil), P, -1, Live, #{}, Ccm)
            end,
            Errs1 = case (Loc =:= nil orelse Loc =:= []) of
                true -> Errs;
                false -> case maps:is_key(Loc, Seen) of
                    true -> al_cons(("interference: two block parameters share " ++ (format_sexp(Loc) ++ (" at pos " ++ al_str(Bstart)))), Errs);
                    false -> case (not (W =:= nil orelse W =:= [])) of
                        true -> al_cons(("interference: block parameter " ++ (al_str(P) ++ (" overwrites live vreg " ++ (al_str(W) ++ (" in " ++ (format_sexp(Loc) ++ (" at pos " ++ al_str(Bstart)))))))), Errs);
                        false -> Errs
                    end
                end
            end,
            xa_air_ra_chk_param_interf(
                al_cdr(Params),
                Live,
                Occ,
                LocMap,
                Ccm,
                case (Loc =:= nil orelse Loc =:= []) of
                    true -> Seen;
                    false -> al_put(Seen, Loc, true)
                end,
                Bstart,
                Errs1
            )
    end.

%% Reports locations holding two live vregs (pure copies of one value) across a call, safepoint, cold safepoint or
%% clobbering instruction, where save plans, scrubs and GC root updates assume one vreg per location.
xa_air_ra_chk_coloc(Vids, Live, Occ, LocMap, Ipos, Errs) ->
    case (Vids =:= nil orelse Vids =:= []) of
        true -> Errs;
        false ->
            Loc = maps:get(al_car(Vids), LocMap, nil),
            xa_air_ra_chk_coloc(
                al_cdr(Vids),
                Live,
                Occ,
                LocMap,
                Ipos,
                case ((not (Loc =:= nil orelse Loc =:= [])) andalso
                    (xa_air_ra_chk_live_count(maps:get(Loc, Occ, nil), Live, 0) > 1)) of
                    true -> al_cons(("interference: co-located copies live across pos " ++ (al_str(Ipos) ++ (" in " ++ format_sexp(Loc)))), Errs);
                    false -> Errs
                end
            )
    end.

%% Checks one cold safepoint's save entries `((reg save-loc rk) ...)`: each register saved once and holding exactly one
%% vreg live across the instruction (live after, not defined by it), of kind `rk`, so no save slot gets a stale value.
xa_air_ra_chk_plan_ents(Ents, Dset, Live, Occ, VrepM, Seen, Ipos, Errs) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> Errs;
        false ->
            Reg = al_nth(0, al_car(Ents)),
            Rk = al_nth(2, al_car(Ents)),
            Ws = maps:get(Reg, Occ, nil),
            W = case (is_list(Ws) andalso Ws =/= []) of
                true -> al_car(Ws);
                false -> nil
            end,
            Bad = case maps:is_key(Reg, Seen) of
                true -> "register saved twice";
                false -> case ((W =:= nil orelse W =:= []) orelse
                    (not al_null(al_cdr(Ws))) orelse
                    (not maps:is_key(W, Live)) orelse
                    maps:is_key(W, Dset)) of
                    true -> "saved register holds no single live-across vreg";
                    false -> case (not (xa_air_ra_rep_kind(maps:get(W, VrepM, nil)) =:= Rk)) of
                        true -> "save kind differs from the live vreg's";
                        false -> nil
                    end
                end
            end,
            xa_air_ra_chk_plan_ents(
                al_cdr(Ents),
                Dset,
                Live,
                Occ,
                VrepM,
                al_put(Seen, Reg, true),
                Ipos,
                case (Bad =:= nil orelse Bad =:= []) of
                    true -> Errs;
                    false -> al_cons(("cold-safepoint plan: " ++ (Bad ++ (" (" ++ (al_str(Reg) ++ (") at pos " ++ al_str(Ipos)))))), Errs)
                end
            )
    end.

%% Locations of the `val` vregs among `vids` that are not defined by the instruction (live across an arena exit).
xa_air_ra_chk_ae_live_locs(Vids, Dset, LocMap, VrepM, M) ->
    case (Vids =:= nil orelse Vids =:= []) of
        true -> M;
        false ->
            V = al_car(Vids),
            Loc = maps:get(V, LocMap, nil),
            xa_air_ra_chk_ae_live_locs(
                al_cdr(Vids),
                Dset,
                LocMap,
                VrepM,
                case ((not (Loc =:= nil orelse Loc =:= [])) andalso
                    (not maps:is_key(V, Dset)) andalso
                    (xa_air_ra_rep_kind(maps:get(V, VrepM, nil)) =:= val)) of
                    true -> al_put(M, Loc, true);
                    false -> M
                end
            )
    end.

%% Backward per-instruction liveness over one block from its live-out set, checking every vreg live across each
%% non-tail call, safepoint, cold safepoint or clobbering instruction (calls and default safepoints clobber every
%% caller-saved register; `plan-m` maps cold-safepoint positions to their save entries), precise interference, the
%% save entries, and recording `ae-pos -> live val locations` at arena exits (using `abn-ctx` for exact suffix
%% liveness when the block carries abnormal catch edges). Returns `(vec errs live occ ae-m)`.
xa_air_ra_chk_precise_insts(Minsts, I, BlkStart, Live, Occ, LocMap, VrepM, Target, CountedP, AllCaller, PlanM, Ccm, AeM, AbnCtx, Errs) ->
    case (I < 0) of
        true -> al_vec([Errs, Live, Occ, AeM]);
        false ->
            Mi = al_at(Minsts, I),
            Ipos = al_wrap((BlkStart + al_wrap((2 * al_wrap((I + 1)))))),
            Fl = al_at(Mi, 4),
            TcallP = case ((Fl band 3) =:= 0) of
                true -> nil;
                false -> xa_air_v_tailcall_op_p(al_at(Mi, 0))
            end,
            CspP = (not ((Fl band 256) =:= 0)),
            SpP = ((not al_truthy(TcallP)) andalso (not al_truthy(CspP)) andalso (not ((Fl band 1) =:= 0))),
            CallP = ((not al_truthy(TcallP)) andalso (not al_truthy(CspP)) andalso (not ((Fl band 2) =:= 0))),
            Clobs0 = al_at(Mi, 3),
            Clobs = case (al_truthy(CallP) orelse (al_truthy(SpP) andalso (Clobs0 =:= nil orelse Clobs0 =:= []))) of
                true -> AllCaller;
                false -> Clobs0
            end,
            Defs = al_at(Mi, 2),
            Uses = al_at(Mi, 1),
            Dset = xa_air_ra_chk_live_gen(Defs, #{}),
            SpecialP = case (not (Clobs =:= nil orelse Clobs =:= [])) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case SpP of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case CallP of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case CspP of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            (not ((Fl band 32) =:= 0))
                                    end
                            end
                    end
            end,
            ColocP = case SpP of
                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                _ ->
                    case CspP of
                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                        _ ->
                            (not ((Fl band 32) =:= 0))
                    end
            end,
            Errs1a = case (not al_truthy(SpecialP)) of
                true -> Errs;
                false ->
                    xa_air_ra_chk_precise_vids(
                        maps:keys(Live),
                        Dset,
                        SpP,
                        CallP,
                        CspP,
                        Clobs,
                        case al_truthy(CspP) of
                            true -> maps:get(Ipos, PlanM, nil);
                            false -> nil
                        end,
                        LocMap,
                        VrepM,
                        Target,
                        CountedP,
                        Ipos,
                        Errs
                    )
            end,
            Errs1 = case (not al_truthy(ColocP)) of
                true -> Errs1a;
                false -> xa_air_ra_chk_coloc(maps:keys(Live), xa_air_ra_chk_live_kill(Defs, Live), Occ, LocMap, Ipos, Errs1a)
            end,
            Errs2 = begin
                _Th1 = Errs1,
                _Th2 = xa_air_ra_chk_def_interf(Defs, Dset, Live, Occ, LocMap, Ccm, #{}, Ipos, _Th1),
                xa_air_ra_chk_early_interf(Defs, Uses, LocMap, Ipos, _Th2)
            end,
            Errs3 = case al_truthy(CspP) of
                true -> xa_air_ra_chk_plan_ents(maps:get(Ipos, PlanM, nil), Dset, Live, Occ, VrepM, #{}, Ipos, Errs2);
                false -> Errs2
            end,
            AeM1 = case ((Fl band 32) =:= 0) of
                true -> AeM;
                false ->
                    al_put(AeM, Ipos, case (not (AbnCtx =:= nil orelse AbnCtx =:= [])) of
    true ->
        xa_air_ra_ae_exact_live_locs(
            al_nth(0, AbnCtx),
            al_nth(1, AbnCtx),
            I,
            al_nth(2, AbnCtx),
            al_nth(3, AbnCtx),
            LocMap,
            VrepM
        );
    false -> xa_air_ra_chk_ae_live_locs(maps:keys(Live), Dset, LocMap, VrepM, #{})
end)
            end,
            Live1 = xa_air_ra_chk_live_kill(Defs, Live),
            Live2 = xa_air_ra_chk_live_gen(Uses, Live1),
            Og = xa_air_ra_chk_occ_gen(
                xa_air_ra_chk_opnd_vids(Uses, nil),
                Live2,
                xa_air_ra_chk_occ_kill(Defs, Occ, LocMap),
                LocMap,
                Ccm,
                Ipos,
                Errs3
            ),
            xa_air_ra_chk_precise_insts(
                Minsts,
                al_wrap((I - 1)),
                BlkStart,
                Live2,
                al_car(Og),
                LocMap,
                VrepM,
                Target,
                CountedP,
                AllCaller,
                PlanM,
                Ccm,
                AeM1,
                AbnCtx,
                al_cdr(Og)
            )
    end.

%% Independent hole-aware crossing and interference check over every block (live-in/live-out sets from the shared
%% liveness solver and `cstk-in` for exact post-arena-exit suffix liveness); returns `(errs . ae-m)`.
xa_air_ra_chk_precise_blks(Ord, Blks, BlkSpans, LiveIn, LiveOut, CstkIn, LocMap, VrepM, Target, CountedP, PlanM, Ccm, AeM, Errs) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> al_cons(Errs, AeM);
        false ->
            Bid = al_car(Ord),
            Bs = maps:get(Bid, BlkSpans, nil),
            Blk = al_at(Blks, Bid),
            Minsts = al_at(Blk, 4),
            Lo = case (Bid < al_len(LiveOut)) of
                true -> al_at(LiveOut, Bid);
                false -> nil
            end,
            case (Bs =:= nil orelse Bs =:= []) of
                true ->
                    xa_air_ra_chk_precise_blks(
                        al_cdr(Ord),
                        Blks,
                        BlkSpans,
                        LiveIn,
                        LiveOut,
                        CstkIn,
                        LocMap,
                        VrepM,
                        Target,
                        CountedP,
                        PlanM,
                        Ccm,
                        AeM,
                        Errs
                    );
                false ->
                    Live0 = xa_air_ra_wl_set_loop(Lo, #{}),
                    Og = xa_air_ra_chk_occ_gen(Lo, Live0, #{}, LocMap, Ccm, al_cdr(Bs), Errs),
                    AbnCtx = case al_truthy(xa_air_ra_mblk_has_norm_succs_p(Blk)) of
                        true -> [Blks, Bid, LiveIn, CstkIn];
                        false -> nil
                    end,
                    R = xa_air_ra_chk_precise_insts(
                        Minsts,
                        al_wrap((al_len(Minsts) - 1)),
                        al_car(Bs),
                        Live0,
                        al_car(Og),
                        LocMap,
                        VrepM,
                        Target,
                        CountedP,
                        xa_air_ra_tgt_all_caller(Target),
                        PlanM,
                        Ccm,
                        AeM,
                        AbnCtx,
                        al_cdr(Og)
                    ),
                    Errs1 = xa_air_ra_chk_param_interf(
                        al_at(Blk, 3),
                        al_at(R, 1),
                        al_at(R, 2),
                        LocMap,
                        Ccm,
                        #{},
                        al_car(Bs),
                        al_at(R, 0)
                    ),
                    xa_air_ra_chk_precise_blks(
                        al_cdr(Ord),
                        Blks,
                        BlkSpans,
                        LiveIn,
                        LiveOut,
                        CstkIn,
                        LocMap,
                        VrepM,
                        Target,
                        CountedP,
                        PlanM,
                        Ccm,
                        al_at(R, 3),
                        Errs1
                    )
            end
    end.

%% Map each cold-safepoint instruction position in block `minsts` to `t` if GC-capable (bit 1 set) or `nil` if nogc.
xa_air_ra_chk_csp_insts(Minsts, I, N, BlkStart, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Fl = al_at(al_at(Minsts, I), 4),
            xa_air_ra_chk_csp_insts(
                Minsts,
                al_wrap((I + 1)),
                N,
                BlkStart,
                case ((Fl band 256) =:= 0) of
                    true -> M;
                    false -> al_put(M, al_wrap((BlkStart + al_wrap((2 * al_wrap((I + 1)))))), (not ((Fl band 1) =:= 0)))
                end
            )
    end.

%% Build `pos -> gc-capable-p` map over all cold-safepoint instructions of `mfn`.
xa_air_ra_chk_csp_map(Ord, Blks, BlkSpans, M) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> M;
        false ->
            Bid = al_car(Ord),
            Bs = maps:get(Bid, BlkSpans, nil),
            Minsts = al_at(al_at(Blks, Bid), 4),
            xa_air_ra_chk_csp_map(
                al_cdr(Ord),
                Blks,
                BlkSpans,
                case (Bs =:= nil orelse Bs =:= []) of
                    true -> M;
                    false -> xa_air_ra_chk_csp_insts(Minsts, 0, al_len(Minsts), al_car(Bs), M)
                end
            )
    end.

%% True when a cold safepoint at a position of `ps` may GC (`csp-m`, see xa-air-ra-chk-csp-map): it needs a counted
%% frame even when the MIR summary (mfn slot 4) misses it; a nogc one (flag 256 alone) does not.
xa_air_ra_chk_gc_csp_p(Ps, CspM) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case al_truthy(maps:get(al_car(Ps), CspM, nil)) of
            true -> true;
            false -> xa_air_ra_chk_gc_csp_p(al_cdr(Ps), CspM)
        end
    end.

%% Save plan sanity: positions ascending, unique and cold safepoints (`csp-m`), every save slot a dedicated location
%% (a GC slot at or above `gc-floor` and below `n-gc-slots`, or a non-negative raw slot no vreg owns) never shared by
%% two saves of one position, every saved register caller-saved.
xa_air_ra_chk_save_plan(Plan, Prev, CspM, GcFloor, NGcSlots, OwnedM, Target, Errs) ->
    case (Plan =:= nil orelse Plan =:= []) of
        true -> Errs;
        false ->
            Ent = al_car(Plan),
            Pos = al_car(Ent),
            GcCapP = maps:get(Pos, CspM, nil),
            _Th1 = case (Pos =< Prev) of
                true -> al_cons(("save plan position out of order: " ++ al_str(Pos)), Errs);
                false -> case (not maps:is_key(Pos, CspM)) of
                    true -> al_cons(("save plan position is no cold safepoint: " ++ al_str(Pos)), Errs);
                    false -> Errs
                end
            end,
            _Th2 = xa_air_ra_chk_save_slots(al_cdr(Ent), GcFloor, NGcSlots, GcCapP, OwnedM, Target, #{}, Pos, _Th1),
            xa_air_ra_chk_save_plan(al_cdr(Plan), Pos, CspM, GcFloor, NGcSlots, OwnedM, Target, _Th2)
    end.

%% Checks one position's `(reg save-loc rk)` pairs (see xa-air-ra-chk-save-plan).
xa_air_ra_chk_save_slots(Pairs, GcFloor, NGcSlots, GcCapP, OwnedM, Target, Seen, Pos, Errs) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Errs;
        false ->
            Reg = al_nth(0, al_car(Pairs)),
            Sl = al_nth(1, al_car(Pairs)),
            Rk = al_nth(2, al_car(Pairs)),
            Bad = case (not (is_list(Reg) andalso
                (al_truthy(xa_air_ra_tgt_is_scratch_p(Target, Reg)) orelse
                    al_truthy(xa_air_ra_tgt_is_fp_p(Target, Reg))))) of
                true -> "saved register not caller-saved";
                false -> case maps:is_key(Sl, Seen) of
                    true -> "shared save slot";
                    false -> case maps:is_key(Sl, OwnedM) of
                        true -> "save slot owned by a vreg";
                        false -> case ((Rk =:= val) andalso (al_truthy(GcCapP) orelse (NGcSlots > 0))) of
                            true -> case (al_truthy(xa_air_ra_gc_slot_p(Sl)) andalso
                                (al_nth(1, Sl) >= GcFloor) andalso
                                (al_nth(1, Sl) < NGcSlots)) of
                                true -> nil;
                                false -> "val save outside the GC save area"
                            end;
                            false -> case (al_truthy(xa_air_ra_raw_slot_p(Sl)) andalso (al_nth(1, Sl) >= 0)) of
                                true -> nil;
                                false -> "raw save not in a raw slot"
                            end
                        end
                    end
                end
            end,
            xa_air_ra_chk_save_slots(
                al_cdr(Pairs),
                GcFloor,
                NGcSlots,
                GcCapP,
                OwnedM,
                Target,
                al_put(Seen, Sl, true),
                Pos,
                case (Bad =:= nil orelse Bad =:= []) of
                    true -> Errs;
                    false -> al_cons((Bad ++ (" at pos " ++ al_str(Pos))), Errs)
                end
            )
    end.

%% Adds the raw save slots of a save plan (8 bytes each) to the checker's raw slot size map so the raw area must
%% cover them too.
xa_air_ra_chk_plan_raw_sizes(Plan, M) ->
    case (Plan =:= nil orelse Plan =:= []) of
        true -> M;
        false -> xa_air_ra_chk_plan_raw_sizes(al_cdr(Plan), xa_air_ra_chk_pairs_raw_sizes(al_cdr(al_car(Plan)), M))
    end.

%% Adds one position's raw save slots to the raw slot size map (see xa-air-ra-chk-plan-raw-sizes).
xa_air_ra_chk_pairs_raw_sizes(Pairs, M) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> M;
        false -> case (al_truthy(xa_air_ra_raw_slot_p(al_nth(1, al_car(Pairs)))) andalso
            (not maps:is_key(al_nth(1, al_nth(1, al_car(Pairs))), M))) of
            true -> xa_air_ra_chk_pairs_raw_sizes(al_cdr(Pairs), al_put(M, al_nth(1, al_nth(1, al_car(Pairs))), 8));
            false -> xa_air_ra_chk_pairs_raw_sizes(al_cdr(Pairs), M)
        end
    end.

%% Collects every stack slot location assigned to a vreg.
xa_air_ra_chk_owned_slots(Vregs, I, N, LocMap, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Loc = maps:get(al_at(al_at(Vregs, I), 0), LocMap, nil),
            xa_air_ra_chk_owned_slots(
                Vregs,
                al_wrap((I + 1)),
                N,
                LocMap,
                case al_truthy(xa_air_ra_any_slot_p(Loc)) of
                    true -> al_put(M, Loc, true);
                    false -> M
                end
            )
    end.

%% One past the highest GC slot index any vreg owns, and at least `floor` (the first free GC save slot index).
xa_air_ra_chk_gc_floor(Vregs, I, N, LocMap, Floor) ->
    case (I >= N) of
        true -> Floor;
        false ->
            Loc = maps:get(al_at(al_at(Vregs, I), 0), LocMap, nil),
            xa_air_ra_chk_gc_floor(
                Vregs,
                al_wrap((I + 1)),
                N,
                LocMap,
                case (al_truthy(xa_air_ra_gc_slot_p(Loc)) andalso (al_nth(1, Loc) >= Floor)) of
                    true -> al_wrap((al_nth(1, Loc) + 1));
                    false -> Floor
                end
            )
    end.

%% Indexes a save plan by position.
xa_air_ra_chk_plan_map(Plan, M) ->
    case (Plan =:= nil orelse Plan =:= []) of
        true -> M;
        false -> xa_air_ra_chk_plan_map(al_cdr(Plan), al_put(M, al_car(al_car(Plan)), al_cdr(al_car(Plan))))
    end.

%% Independent post-allocation soundness verifier checking liveness, R1/R2/R4 invariants, overlaps, alignment, constraints, flags, parcopies, and scrubs.
%% Post-RA soundness checker entry point. The arena region pass refuses an ambiguous function by raising, which
%% must not escape a verifier whose contract is `(ok-p errs)`, so that case is reported here as an ordinary error.
xa_air_ra_check_result(Mfn, Target, Res) ->
    Pr = xa_air_ra_arena_cfg_probe(xa_air_ra_mfn_blks(Mfn)),
    Bid = al_nth(2, Pr),
    case (Bid =:= nil orelse Bid =:= []) of
        true -> xa_air_ra_check_result_core(Mfn, Target, Res, Pr);
        false -> [nil, [("arena-cfg ambiguous region stack at block " ++ al_str(Bid))]]
    end.

%% Full post-RA soundness check of one allocation, reached once the arena region CFG probe `pr` is unambiguous.
xa_air_ra_check_result_core(Mfn, Target, Res, Pr) ->
    Order = xa_air_ra_lin_order(Mfn),
    Liv = xa_air_ra_liveness(Mfn, Order, 0),
    Errs0 = case (not al_null(al_nth(3, Liv))) of
        true -> ["liveness worklist truncated before fixpoint"];
        false -> nil
    end,
    Ivinfo = xa_air_ra_build_intervals(Mfn, Order, al_nth(0, Liv), al_nth(1, Liv)),
    Ivs = xa_air_ra_ivinfo_ivs(Ivinfo),
    ClobMap = xa_air_ra_build_clob_map(
        Target,
        xa_air_ra_ivinfo_safepoints(Ivinfo),
        xa_air_ra_ivinfo_calls(Ivinfo),
        xa_air_ra_ivinfo_clobbers(Ivinfo)
    ),
    Vregs = al_at(Mfn, 2),
    Nv = al_len(Vregs),
    LocMap = xa_air_ra_res_loc_map(Res),
    LocVec = xa_air_ra_res_loc_vec(Res),
    CountedP = xa_air_ra_res_counted_p(Res),
    NGcSlots = xa_air_ra_res_n_gc_slots(Res),
    SavedRoots = xa_air_ra_res_saved_roots(Res),
    SavedRawsave = xa_air_ra_res_saved_rawsave(Res),
    SavedFpsave = xa_air_ra_res_saved_fpsave(Res),
    KRoots = xa_list_len(SavedRoots),
    SavedRootM = xa_air_ra_chk_saved_roots_set(SavedRoots, CountedP, #{}),
    SavedRawM = xa_air_ra_wl_set_loop(SavedRawsave, #{}),
    SavedFpM = xa_air_ra_wl_set_loop(SavedFpsave, #{}),
    RawBytes = xa_air_ra_res_raw_bytes(Res),
    TotBytes = xa_air_ra_res_total_frame_bytes(Res),
    Align = xa_air_ra_tgt_stack_align(Target),
    HasCatch = (not al_null(al_at(Mfn, 5))),
    CspM = xa_air_ra_chk_csp_map(Order, al_at(Mfn, 3), xa_air_ra_ivinfo_blk_spans(Ivinfo), #{}),
    HasSp = case (not al_null(al_at(Mfn, 4))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not al_null(xa_air_ra_ivinfo_safepoints(Ivinfo))) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case HasCatch of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xa_air_ra_chk_gc_csp_p(maps:keys(CspM), CspM)
                    end
            end
    end,
    Errs1 = case al_truthy(CountedP) of
        true -> xa_air_ra_chk_saved_root_slots_order(SavedRoots, 0, Errs0);
        false -> case (not (NGcSlots =:= 0)) of
            true -> al_cons("uncounted frame must have n-gc-slots = 0", Errs0);
            false -> Errs0
        end
    end,
    Errs2 = case (al_truthy(HasSp) andalso (not al_truthy(CountedP))) of
        true -> al_cons("safepointing/catch function must have counted frame", Errs1);
        false -> Errs1
    end,
    Errs3 = case al_truthy(HasCatch) of
        true ->
            _Th1 = Errs2,
            _Th2 = xa_air_ra_chk_all_present(xa_air_ra_tgt_root(Target), SavedRootM, "has-catch root", _Th1),
            _Th3 = xa_air_ra_chk_all_present(xa_air_ra_tgt_rawsave(Target), SavedRawM, "has-catch rawsave", _Th2),
            xa_air_ra_chk_all_present(xa_air_ra_tgt_fpsave(Target), SavedFpM, "has-catch fpsave", _Th3);
        false -> Errs2
    end,
    Errs4 = case ((not (is_tuple(LocVec) andalso element(1, LocVec) =:= al_vec)) orelse
        (not (al_len(LocVec) =:= Nv))) of
        true -> al_cons("loc-vec length mismatch", Errs3);
        false -> xa_air_ra_chk_loc_vec(Vregs, 0, Nv, LocVec, LocMap, Errs3)
    end,
    Chk = xa_air_ra_chk_ivs_loop(
        Ivs,
        LocMap,
        Target,
        CountedP,
        KRoots,
        NGcSlots,
        SavedRootM,
        SavedRawM,
        SavedFpM,
        ClobMap,
        #{},
        #{},
        Errs4
    ),
    Buckets = al_nth(0, Chk),
    RawSizes = xa_air_ra_chk_plan_raw_sizes(xa_air_ra_res_save_plan(Res), al_nth(1, Chk)),
    Errs5 = al_nth(2, Chk),
    Rstats = xa_air_ra_chk_sum_raw_sizes(maps:keys(RawSizes), RawSizes, 0, 0),
    N16 = al_car(Rstats),
    N8 = al_cdr(Rstats),
    EffAlign = case (N16 > 0) of
        true -> xa_air_ra_max2(16, Align);
        false -> Align
    end,
    SaveRawBytes = al_wrap((8 * al_wrap((case al_truthy(CountedP) of
    true -> 0;
    false -> KRoots
end + al_wrap((xa_list_len(SavedRawsave) + xa_list_len(SavedFpsave))))))),
    ReqRaw = xa_air_ra_align_up(
        al_wrap((al_wrap((16 * N16)) + al_wrap((al_wrap((8 * N8)) + SaveRawBytes)))),
        EffAlign
    ),
    HdrGcBytes = case al_truthy(CountedP) of
        true -> al_wrap((8 * al_wrap((1 + NGcSlots))));
        false -> 0
    end,
    Errs6 = case (not (al_mod(RawBytes, EffAlign) =:= 0)) of
        true -> al_cons(("raw-bytes not aligned to " ++ al_str(EffAlign)), Errs5);
        false -> Errs5
    end,
    Errs7 = case (RawBytes < ReqRaw) of
        true -> al_cons(("raw-bytes too small: " ++ (al_str(RawBytes) ++ (" < " ++ al_str(ReqRaw)))), Errs6);
        false -> Errs6
    end,
    Errs8 = case (TotBytes < al_wrap((HdrGcBytes + RawBytes))) of
        true -> al_cons("total-frame-bytes smaller than hdr+gc+raw", Errs7);
        false -> Errs7
    end,
    Errs9 = case ((Align =:= 16) andalso (not (al_mod(TotBytes, 16) =:= 0))) of
        true -> al_cons("A64 total frame bytes not 16-byte aligned", Errs8);
        false -> Errs8
    end,
    Errs10 = case ((Align =:= 16) andalso al_truthy(CountedP) andalso (not (al_mod(HdrGcBytes, 16) =:= 0))) of
        true -> al_cons("A64 counted GC area not 16-byte aligned", Errs9);
        false -> Errs9
    end,
    Errs11 = xa_air_ra_chk_all_buckets(
        maps:keys(Buckets),
        Buckets,
        xa_air_ra_chk_adj_blks(al_at(Mfn, 3), 0, al_len(al_at(Mfn, 3)), #{}),
        xa_air_ra_chk_cc_roots(Mfn, Order),
        Errs10
    ),
    Errs12 = xa_air_ra_chk_moves_flags(xa_air_ra_res_moves(Res), xa_air_ra_ivinfo_flag_ranges(Ivinfo), Errs11),
    Errs13 = xa_air_ra_chk_flag_clobs(xa_air_ra_ivinfo_flag_clobs(Ivinfo), Errs12),
    MvMap = xa_air_ra_chk_index_moves(xa_air_ra_res_moves(Res), #{}),
    Errs14 = xa_air_ra_chk_constraints_blks(
        al_at(Mfn, 3),
        Order,
        xa_air_ra_ivinfo_blk_spans(Ivinfo),
        LocMap,
        MvMap,
        Errs13
    ),
    Errs15 = xa_air_ra_chk_parcopies(xa_air_ra_res_parcopies(Res), Errs14),
    Plan = xa_air_ra_res_save_plan(Res),
    OwnedM = xa_air_ra_chk_owned_slots(Vregs, 0, Nv, LocMap, #{}),
    GcFloor = xa_air_ra_chk_gc_floor(Vregs, 0, Nv, LocMap, KRoots),
    AcfgIdMap = al_nth(0, Pr),
    AcfgArenaIn = al_nth(1, Pr),
    AcfgCstkIn = al_nth(3, Pr),
    Prec = xa_air_ra_chk_precise_blks(
        Order,
        al_at(Mfn, 3),
        xa_air_ra_ivinfo_blk_spans(Ivinfo),
        al_nth(0, Liv),
        al_nth(1, Liv),
        AcfgCstkIn,
        LocMap,
        xa_air_ra_build_vrep_map(Vregs, 0, Nv, #{}),
        Target,
        CountedP,
        xa_air_ra_chk_plan_map(Plan, #{}),
        xa_air_ra_chk_cc_roots(Mfn, Order),
        #{},
        Errs15
    ),
    Errs16a = xa_air_ra_chk_arena_exits(
        xa_air_ra_ivinfo_arena_exits(Ivinfo),
        xa_air_ra_res_scrub_plan(Res),
        Ivs,
        LocMap,
        Target,
        al_cdr(Prec),
        al_car(Prec)
    ),
    Errs16 = case (al_len(AcfgIdMap) =:= 0) of
        true -> Errs16a;
        false ->
            xa_air_ra_chk_arena_cfg_blks(
                Order,
                xa_air_ra_mfn_blks(Mfn),
                al_len(xa_air_ra_mfn_blks(Mfn)),
                AcfgIdMap,
                AcfgArenaIn,
                AcfgCstkIn,
                Errs16a
            )
    end,
    Errs18 = xa_air_ra_chk_save_plan(Plan, -1, CspM, GcFloor, NGcSlots, OwnedM, Target, Errs16),
    Errs19 = case (xa_air_ra_tgt_name(Target) =:= "aarch64") of
        true -> xa_air_ra_chk_a64_csp_blks(al_at(Mfn, 3), 0, al_len(al_at(Mfn, 3)), CountedP, Plan, Errs18);
        false -> Errs18
    end,
    FinalErrs = lists:reverse(Errs19),
    [(FinalErrs =:= nil orelse FinalErrs =:= []), FinalErrs].

%% AArch64 cold-safepoint kinds (W13-A): every MIR flag-256 instruction of blocks [i, n) is a flag-257 `l.alloc` or a
%% clobber-free `call` / `call.u` / `call.rt` that kept its safepoint and call bits (never `call.clo`, `call.ext*`, a
%% `nogc` or NHR-demoted call), and a plan holding a GC save slot needs a counted frame.
xa_air_ra_chk_a64_csp_blks(Blks, I, N, CountedP, Plan, Errs) ->
    case (I >= N) of
        true ->
            case ((not al_truthy(CountedP)) andalso al_truthy(xa_air_ra_chk_plan_has_gc_p(Plan))) of
                true -> al_cons("A64 cold-safepoint save plan holds a GC save slot in an uncounted frame", Errs);
                false -> Errs
            end;
        false ->
            Ms = al_at(al_at(Blks, I), 4),
            xa_air_ra_chk_a64_csp_blks(
                Blks,
                al_wrap((I + 1)),
                N,
                CountedP,
                Plan,
                xa_air_ra_chk_a64_csp_insts(Ms, 0, al_len(Ms), Errs)
            )
    end.

%% Per-instruction body of xa-air-ra-chk-a64-csp-blks over minsts[i, n).
xa_air_ra_chk_a64_csp_insts(Ms, I, N, Errs) ->
    case (I >= N) of
        true -> Errs;
        false ->
            Mi = al_at(Ms, I),
            Op = al_at(Mi, 0),
            Fl = al_at(Mi, 4),
            Bad = ((not ((Fl band 256) =:= 0)) andalso
                (not al_truthy(case (Op =:= "l.alloc") of
                    true -> ((Fl band 259) =:= 257);
                    false ->
                        (((Op =:= "call") orelse (Op =:= "call.u") orelse (Op =:= "call.rt")) andalso
                            ((Fl band 3) =:= 3) andalso
                            al_null(al_at(Mi, 3)))
                end))),
            xa_air_ra_chk_a64_csp_insts(
                Ms,
                al_wrap((I + 1)),
                N,
                case al_truthy(Bad) of
                    true -> al_cons(("A64 cold safepoint on an ineligible instruction: " ++ al_str(Op)), Errs);
                    false -> Errs
                end
            )
    end.

%% True when a save plan `((pos (reg save-loc rk) ...) ...)` uses a GC save slot.
xa_air_ra_chk_plan_has_gc_p(Plan) ->
    case (Plan =:= nil orelse Plan =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_ra_chk_ents_have_gc_p(al_cdr(al_car(Plan)))) of
            true -> true;
            false -> xa_air_ra_chk_plan_has_gc_p(al_cdr(Plan))
        end
    end.

%% True when one position's save entries use a GC save slot.
xa_air_ra_chk_ents_have_gc_p(Ents) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_ra_gc_slot_p(al_nth(1, al_car(Ents)))) of
            true -> true;
            false -> xa_air_ra_chk_ents_have_gc_p(al_cdr(Ents))
        end
    end.

%% Removes the occupancy entry for `vid` from `occ`.
% local
% -spec xa_air_ra_occ_drop_vid(any(), integer(), any()) -> any().
xa_air_ra_occ_drop_vid(Occ, Vid, Acc) ->
    case (Occ =:= nil orelse Occ =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_at(al_cdr(al_cdr(al_car(Occ))), 0) =:= Vid) of
            true -> xa_rev_prepend(Acc, al_cdr(Occ));
            false -> xa_air_ra_occ_drop_vid(al_cdr(Occ), Vid, al_cons(al_car(Occ), Acc))
        end
    end.

%% True when any vreg in `ps` is currently assigned register name `reg-s` in `loc-map`.
% local
xa_air_ra_recoal_has_reg_p(Ps, RegS, LocMap) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case (maps:get(al_car(Ps), LocMap, nil) =:= RegS) of
            true -> true;
            false -> xa_air_ra_recoal_has_reg_p(al_cdr(Ps), RegS, LocMap)
        end
    end.

%% Looks up total edge weight of register index `r` in `(idx . w)` list `ws` (0 if absent).
% local
% -spec xa_air_ra_recoal_reg_w(any(), integer()) -> integer().
xa_air_ra_recoal_reg_w(Ws, R) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> 0;
        false -> case (al_car(al_car(Ws)) =:= R) of
            true -> al_cdr(al_car(Ws));
            false -> xa_air_ra_recoal_reg_w(al_cdr(Ws), R)
        end
    end.

%% Picks the heaviest register `r != cur` from `(idx . w)` list `ws` beating `best-w` that fits `rs` without soft hit.
% local
% -spec xa_air_ra_recoal_best(any(), integer(), any(), any(), any(), integer(), integer(), integer()) -> integer().
xa_air_ra_recoal_best(Ws, Cur, Occ, Rs, Softv, Vid, Best, BestW) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> Best;
        false ->
            R = al_car(al_car(Ws)),
            W = al_cdr(al_car(Ws)),
            case ((not (R =:= Cur)) andalso
                (W > BestW) andalso
                al_truthy(xa_air_ra_lx_fits_all_p(al_at(Occ, R), Rs)) andalso
                ((Softv =:= nil orelse Softv =:= []) orelse
                    al_null(al_at(Softv, R)) orelse
                    (not al_truthy(xa_air_ra_soft_hit_p(al_at(Softv, R), Vid, Rs))))) of
                true -> xa_air_ra_recoal_best(al_cdr(Ws), Cur, Occ, Rs, Softv, Vid, R, W);
                false -> xa_air_ra_recoal_best(al_cdr(Ws), Cur, Occ, Rs, Softv, Vid, Best, BestW)
            end
    end.

%% Post-scan weighted edge-copy re-coalescing: moves non-fixed intervals (whose tie hints are unsatisfied and have no
%% coalesced tie-child) into an already-used `ein`/`eout` partner register strictly increasing total coalesced edge weight.
% -spec xa_air_ra_lx_recoal_loop(any(), any(), any(), any(), integer()) -> any().
xa_air_ra_lx_recoal_loop(Ivs, Cx, LocMap, Occ, Used) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> LocMap;
        false ->
            Iv = al_car(Ivs),
            Vid = al_at(Iv, 0),
            Ein = xa_air_ra_iv_ein(Iv),
            Eout = xa_air_ra_iv_eout(Iv),
            Ecw = case (al_len(Cx) > 14) of
                true -> al_at(Cx, 14);
                false -> nil
            end,
            CurS = case ((not (Ecw =:= nil orelse Ecw =:= [])) andalso
                ((not (Ein =:= nil orelse Ein =:= [])) orelse (not (Eout =:= nil orelse Eout =:= []))) andalso
                (al_at(Iv, 2) >= 0) andalso
                al_null(al_at(Iv, 6)) andalso
                al_null(xa_air_ra_iv_croot(Iv))) of
                true -> maps:get(Vid, LocMap, nil);
                false -> nil
            end,
            T0 = al_at(Iv, 7),
            T2 = xa_air_ra_iv_tied2(Iv),
            case ((not is_list(CurS)) orelse
                ((not (T0 =:= nil orelse T0 =:= [])) andalso (maps:get(T0, LocMap, nil) =:= CurS)) orelse
                ((not (T2 =:= nil orelse T2 =:= [])) andalso (maps:get(T2, LocMap, nil) =:= CurS)) orelse
                ((al_len(Cx) > 16) andalso
                    al_truthy(xa_air_ra_recoal_has_reg_p(maps:get(Vid, al_at(Cx, 16), nil), CurS, LocMap)))) of
                true -> xa_air_ra_lx_recoal_loop(al_cdr(Ivs), Cx, LocMap, Occ, Used);
                false ->
                    Code = xa_air_ra_lx_cand_code(Iv, al_at(Cx, 3)),
                    Cur = maps:get(CurS, al_at(Cx, 5), nil),
                    Pmask = al_at(Cx, 7),
                    Cmask = case (Code =:= nil orelse Code =:= []) of
                        true -> 0;
                        false -> case ((Code =:= 1) andalso maps:is_key(xa_air_ra_iv_class(Iv), al_at(Cx, 13))) of
                            true -> xa_air_ra_bm_andnot(al_at(Pmask, 1), al_at(Pmask, 0));
                            false -> al_at(Pmask, Code)
                        end
                    end,
                    Elig = case ((Code =:= nil orelse Code =:= []) orelse (Cur =:= nil orelse Cur =:= [])) of
                        true -> 0;
                        false -> (xa_air_ra_bm_andnot(Cmask, xa_air_ra_lx_clob_mask(Iv, Cx)) band Used)
                    end,
                    Rs = xa_air_ra_iv_ranges(Iv),
                    Wmask = case (Elig =:= 0) of
                        true -> 0;
                        false -> (Elig bor al_wrap((1 bsl (Cur band 63))))
                    end,
                    Ws = case (Elig =:= 0) of
                        true -> nil;
                        false ->
                            xa_air_ra_pw_add(
                                Eout,
                                Vid,
                                nil,
                                LocMap,
                                al_at(Cx, 5),
                                Ecw,
                                Wmask,
                                xa_air_ra_pw_add(Ein, Vid, true, LocMap, al_at(Cx, 5), Ecw, Wmask, nil)
                            )
                    end,
                    Cw = case (Ws =:= nil orelse Ws =:= []) of
                        true -> 0;
                        false -> xa_air_ra_recoal_reg_w(Ws, Cur)
                    end,
                    R = case (Ws =:= nil orelse Ws =:= []) of
                        true -> -1;
                        false -> xa_air_ra_recoal_best(Ws, Cur, Occ, Rs, al_at(Cx, 11), Vid, -1, Cw)
                    end,
                    case (R < 0) of
                        true -> xa_air_ra_lx_recoal_loop(al_cdr(Ivs), Cx, LocMap, Occ, Used);
                        false ->
                            Occ1 = vec_set(Occ, Cur, xa_air_ra_occ_drop_vid(al_at(Occ, Cur), Vid, nil)),
                            Occ2 = vec_set(Occ1, R, al_cons([al_at(Iv, 3) | al_cons(Rs, Iv)], al_at(Occ1, R))),
                            xa_air_ra_lx_recoal_loop(al_cdr(Ivs), Cx, al_put(LocMap, Vid, al_at(al_at(Cx, 4), R)), Occ2, Used)
                    end
            end
    end.

%% True when MIR instruction `mi` defines `cv` as a branch-fusible compare, fcmp, or overflow/carry flag.
% local
% -spec xa_air_ra_fused_cmp_def_p(any(), integer()) -> boolean().
xa_air_ra_fused_cmp_def_p(Mi, Cv) ->
    Op = al_at(Mi, 0),
    Ds = al_at(Mi, 2),
    case ((is_list(Ds) andalso Ds =/= []) andalso
        al_null(al_cdr(Ds)) andalso
        (al_at(al_car(Ds), 1) =:= Cv)) of
        true -> ((Op =:= "l.ult") orelse
            (Op =:= "l.lt") orelse
            (Op =:= "l.eq") orelse
            (Op =:= "l.ne") orelse
            (Op =:= "l.gt") orelse
            (Op =:= "l.ge") orelse
            (Op =:= "l.le") orelse
            (Op =:= "l.ule") orelse
            (Op =:= "l.ugt") orelse
            (Op =:= "l.uge") orelse
            (Op =:= "l.fcmp"));
        false -> case ((is_list(Ds) andalso Ds =/= []) andalso
            al_pairp(al_cdr(Ds)) andalso
            (al_at(al_car(al_cdr(Ds)), 1) =:= Cv)) of
            true -> ((Op =:= "l.add.ovf") orelse
                (Op =:= "l.sub.ovf") orelse
                (Op =:= "l.mul.ovf") orelse
                (Op =:= "l.add.c") orelse
                (Op =:= "l.sub.c"));
            false -> nil
        end
    end.

%% Discounts pure-immediate x86-64 `l.add` constants (`uses == nil`, weight <= 450) so live loop values beat remat constants.
% local
% !unique: Wm: !i64-vec, -> !i64-vec
% -spec xa_air_ra_wv_const_insts(any(), integer(), integer(), list(integer())) -> list(integer()).
xa_air_ra_wv_const_insts(Minsts, I, N, Wm) ->
    case (I >= N) of
        true -> Wm;
        false ->
            Mi = al_at(Minsts, I),
            Ds = al_at(Mi, 2),
            V = case (al_null(al_at(Mi, 1)) andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (al_at(Mi, 0) =:= "l.add")) of
                true -> al_at(al_car(Ds), 1);
                false -> -1
            end,
            C = case (is_number(V) andalso (V >= 0) andalso (V < al_len(Wm))) of
                true -> al_at(Wm, V);
                false -> 0
            end,
            xa_air_ra_wv_const_insts(
                Minsts,
                al_wrap((I + 1)),
                N,
                case ((C > 0) andalso (C =< 450)) of
                    true -> i64_vec_set(Wm, V, xa_air_ra_max2(1, (C bsr 4)));
                    false -> Wm
                end
            )
    end.

%% Zeros spill weight for single-use branch-fused `b1` flags (`cmp/fcmp/ovf + br`) and discounts x86-64 `l.add` constants.
% local
% !unique: Wm: !i64-vec, -> !i64-vec
% -spec xa_air_ra_wv_post_blks(any(), any(), any(), any(), list(integer())) -> list(integer()).
xa_air_ra_wv_post_blks(Ord, Blks, Dv, X64P, Wm) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> Wm;
        false ->
            Bid = al_car(Ord),
            Blk = al_at(Blks, Bid),
            Ms = al_at(Blk, 4),
            Nm = al_len(Ms),
            Bw = xa_air_ra_w_blk_bw(Blk, Bid, Dv),
            W1 = case al_truthy(X64P) of
                true -> xa_air_ra_wv_const_insts(Ms, 0, Nm, Wm);
                false -> Wm
            end,
            Tm = case (Nm >= 2) of
                true -> al_at(Ms, al_wrap((Nm - 1)));
                false -> nil
            end,
            Tus = case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_at(Tm, 0) =:= "br")) of
                true -> al_at(Tm, 1);
                false -> nil
            end,
            Cv = case ((is_list(Tus) andalso Tus =/= []) andalso al_null(al_cdr(Tus))) of
                true -> al_at(al_car(Tus), 1);
                false -> -1
            end,
            ZeroP = case is_number(Cv) of
                true ->
                    case (Cv >= 0) of
                        true ->
                            case (Cv < al_len(W1)) of
                                true ->
                                    case (al_at(W1, Cv) =:= al_wrap((Bw * 2))) of
                                        true ->
                                            xa_air_ra_fused_cmp_def_p(al_at(Ms, al_wrap((Nm - 2))), Cv);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_ra_wv_post_blks(
                al_cdr(Ord),
                Blks,
                Dv,
                X64P,
                case al_truthy(ZeroP) of
                    true -> i64_vec_set(W1, Cv, 0);
                    false -> W1
                end
            )
    end.

%% Computes target-aware loop-depth spill weights (fused-`b1` zeroing and x86-64 const decay before `pwf_` downweight).
xa_air_ra_compute_weights_impl(Order, Blks, Vregs, Target) ->
    Dv = xa_air_ra_loop_depths(Order, Blks),
    N = case (is_tuple(Vregs) andalso element(1, Vregs) =:= al_vec) of
        true -> xa_air_ra_w_dense_len(Vregs, 0, al_len(Vregs), 0);
        false -> -1
    end,
    case (N < 0) of
        true -> xa_air_ra_w_blks(Order, Blks, Dv, #{});
        false ->
            xa_air_ra_wv_depri_pwf(
                Vregs,
                0,
                al_len(Vregs),
                xa_air_ra_wv_post_blks(
                    Order,
                    Blks,
                    Dv,
                    ((not (Target =:= nil orelse Target =:= [])) andalso (xa_air_ra_tgt_name(Target) =:= "x86-64")),
                    xa_air_ra_wv_blks(Order, Blks, Dv, al_vec(lists:duplicate(N, 0)))
                )
            )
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

