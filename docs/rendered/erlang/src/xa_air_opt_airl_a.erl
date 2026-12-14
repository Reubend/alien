% [Alien pure view (erlang) | 161 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_opt_l_op_tag0_p/2, xa_air_opt_u64_pow2_exp_loop/3, xa_air_opt_u64_pow2_exp/1, xa_air_opt_ceil_log2_pair/3, xa_air_opt_u64_wrap/1, xa_air_opt_i64_wrap/1, xa_air_opt_fresh_var/3, xa_air_opt_val_kind/2, xa_air_opt_match_eq7_var/2, xa_air_opt_l_op_const_i64/2, xa_air_opt_l_eval_bin/3, xa_air_opt_l_eval_cmp/3, xa_air_opt_l_same_cmp_truth/1, xa_air_opt_l_b1_fold_inst/4, xa_air_opt_l_val_has_fix_p/3, xa_air_opt_l_bin_op_p/1, xa_air_opt_l_cmp_op_p/1, xa_air_opt_l_cmp_result_p/2, xa_air_opt_l_unmask_shift_count/3, xa_air_opt_remove_nearby_block/4, xa_air_opt_loop_layout_body/4, xa_air_opt_loop_layout/5, xa_air_opt_l_fact_fit61_p/1, xa_air_opt_l_facts_fit61_p/1, xa_air_opt_l_op_fit61_p/3, xa_air_opt_l_sr_kills_mem_p/1, xa_air_opt_l_match_tag_valbits/2, xa_air_opt_l_match_add_imm/6, xa_air_opt_l_match_f64_load/4, xa_air_opt_l_update_fstore/3, xa_air_opt_l_copy_to_op/9, xa_air_opt_l_emit_udivrem_sr/10, xa_air_opt_sdiv_magic_loop/4, xa_air_opt_sdiv_magic/1, xa_air_opt_trunc_sdiv/2, xa_air_opt_trunc_srem/2, xa_air_opt_l_emit_sdivrem_sr/10, xa_air_opt_l_match_zext_b1/6, xa_air_opt_l_sr_acc/6, xa_air_opt_l_sr_insts/15, xa_air_opt_l_sr_term/3, xa_air_opt_l_sr_rpo_loop/14, xa_air_opt_l_sr_with_rpo_opt/4, xa_air_opt_l_sr_with_rpo/3, xa_air_opt_l_sr_core/3, xa_air_opt_l_sr/1, xa_air_pwf_utbl_pvec_p/1, xa_air_pwf_ptw_tag/2, xa_qs_marker_p/1, xa_air_m4b_wproof_route/4, xa_air_opt_drop_dead_bp_fn/1, xa_air_uiv_in_edges/6, xa_air_uiv_set_nth/4, xa_air_uiv_fact_refs/5, xa_air_uiv_find_vbits/4, xa_air_opt_unbox_tag_iv_fn/1, xa_air_ipa_lr_lpres/3, xa_air_ipa_lr_stamp_insts/7, xa_air_ipa_lr_narrow_inter/4, xa_air_sroa_st_bx_src_a/0, xa_air_sroa_st_bx_src_b/0, xa_air_sroa_st_bx_chain/3, xa_air_sroa_st_bx_src_c/0, xa_air_sroa_st_reads_p/4, xa_air_sroa_st_reads_blks/5, xa_air_sroa_st_reads_insts/4, xa_air_sroa_bx_selftest/0, xa_air_opt_st_scan_iv_selftest/0, xa_air_wproof_selftest/0, xa_air_wproof_st_fails/2]).

%% Tag-0 & constant-i64 helpers
%% Checks whether an i64 operand is provably a multiple of 8 (low 3 tag bits == 0) for tag0/mask optimizations.
xa_air_opt_l_op_tag0_p(Opnd, Tag0M) ->
    case (not (is_list(Opnd) andalso Opnd =/= [])) of
        true -> nil;
        false ->
            Tag = al_car(Opnd),
            case (Tag =:= 'imm-i') of
                true -> (al_mod(al_nth(1, Opnd), 8) == 0);
                false -> case (Tag =:= var) of
                    true -> maps:is_key(al_nth(1, Opnd), Tag0M);
                    false -> nil
                end
            end
    end.

%% Tail-recursive helper searching for an unsigned 64-bit power-of-two exponent in 1..63, or -1.
xa_air_opt_u64_pow2_exp_loop(N, P, K) ->
    case (K > 63) of
        true -> -1;
        false -> case (N == P) of
            true -> K;
            false -> case (N < P) of
                true -> -1;
                false -> xa_air_opt_u64_pow2_exp_loop(N, (P * 2), al_wrap((K + 1)))
            end
        end
    end.

%% Returns the base-2 exponent for powers of two in 2..2^63, or -1; used by constant div/rem strength reduction.
xa_air_opt_u64_pow2_exp(N) ->
    case ((not is_number(N)) orelse is_float(N) orelse (N < 2)) of
        true -> -1;
        false -> xa_air_opt_u64_pow2_exp_loop(N, 2, 1)
    end.

%% Computes (ceil(log2(d)) . 2^ceil(log2(d))) for Granlund-Montgomery unsigned division magic synthesis.
xa_air_opt_ceil_log2_pair(D, P, K) ->
    case (D < P) of
        true -> al_cons(K, P);
        false -> xa_air_opt_ceil_log2_pair(D, (P * 2), al_wrap((K + 1)))
    end.

%% Reinterprets a signed 64-bit integer as its unsigned [0, 2^64-1] value for udiv/urem constant folding.
xa_air_opt_u64_wrap(N) ->
    case (N < 0) of
        true -> (N + 18446744073709551616);
        false -> N
    end.

%% Wraps an unsigned 64-bit value [0, 2^64-1] back into signed two's-complement 64-bit range.
xa_air_opt_i64_wrap(N) ->
    case (N >= 9223372036854775808) of
        true -> (N - 18446744073709551616);
        false -> N
    end.

%% Allocates a fresh suffixed SSA or block name that does not collide with existing keys in valtbl.
xa_air_opt_fresh_var(Pfx, Id, Valtbl) ->
    Cand = (Pfx ++ al_str(Id)),
    case ((not (Valtbl =:= nil orelse Valtbl =:= [])) andalso maps:is_key(Cand, Valtbl)) of
        true -> xa_air_opt_fresh_var(Pfx, al_wrap((Id + 1)), Valtbl);
        false -> al_cons(Cand, al_wrap((Id + 1)))
    end.

%% Classifies an AIR-L val operand as statically 'k-nil or 'k-non-nil to detect boolean l.select patterns.
xa_air_opt_val_kind(Opnd, DefM) ->
    case (not (is_list(Opnd) andalso Opnd =/= [])) of
        true -> nil;
        false ->
            Tag = al_car(Opnd),
            case (Tag =:= 'imm-nil') of
                true -> 'k-nil';
                false -> case ((Tag =:= 'imm-t') orelse
                    (Tag =:= 'imm-sym') orelse
                    (Tag =:= 'imm-i') orelse
                    (Tag =:= 'imm-f') orelse
                    (Tag =:= 'imm-str') orelse
                    (Tag =:= 'imm-data')) of
                    true -> 'k-non-nil';
                    false -> case (Tag =:= var) of
                        true -> D = maps:get(al_nth(1, Opnd), DefM, nil),
                        case (D =:= nil orelse D =:= []) of
                            true -> nil;
                            false -> case (al_car(D) =:= 'const-nil') of
                                true -> 'k-nil';
                                false -> case ((al_car(D) =:= 'const-fix') orelse
                                    (al_car(D) =:= 'const-non-nil') orelse
                                    (al_car(D) =:= 'fix-word')) of
                                    true -> 'k-non-nil';
                                    false -> nil
                                end
                            end
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% Matches (l.eq v 7) or (l.ne v 7) (either argument order) representing a runtime nil-tag test.
xa_air_opt_match_eq7_var(Opstr, Args) ->
    case (((Opstr =:= "l.eq") orelse (Opstr =:= "l.ne")) andalso
        (is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_null(al_cdr(al_cdr(Args)))) of
        true ->
            A0 = al_nth(0, Args),
            A1 = al_nth(1, Args),
            case ((xa_air_v_op_tag(A0) =:= var) andalso
                (xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(A1) == 7)) of
                true -> xa_air_v_op_arg1(A0);
                false -> case ((xa_air_v_op_tag(A1) =:= var) andalso
                    (xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(A0) == 7)) of
                    true -> xa_air_v_op_arg1(A1);
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Resolves an AIR-L i64 operand to a known integer constant from 'imm-i or the propagated ci64-m map.
xa_air_opt_l_op_const_i64(Opnd, Ci64M) ->
    case (not (is_list(Opnd) andalso Opnd =/= [])) of
        true -> nil;
        false ->
            Tag = al_car(Opnd),
            case (Tag =:= 'imm-i') of
                true -> al_cons(true, al_nth(1, Opnd));
                false -> case (Tag =:= var) of
                    true -> xa_sb_get(al_nth(1, Opnd), Ci64M);
                    false -> nil
                end
            end
    end.

%% Constant-folds AIR-L binary i64 arithmetic/bitwise/shift ops (61-bit fast path + full 64-bit bitwise/shift).
xa_air_opt_l_eval_bin(Opstr, A, B) ->
    case (not (al_truthy(xa_air_l_fixnum_fits(A)) andalso al_truthy(xa_air_l_fixnum_fits(B)))) of
        true -> xa_air_opt_l_eval_bin64(Opstr, A, B);
        false -> case (Opstr =:= "l.add") of
            true -> R = (A + B),
            al_cons(true, case al_truthy(xa_air_l_fixnum_fits(R)) of
    true -> R;
    false -> xa_air_opt_kb_wrap(R)
end);
            false -> case (Opstr =:= "l.sub") of
                true -> R_1 = (A - B),
                al_cons(true, case al_truthy(xa_air_l_fixnum_fits(R_1)) of
    true -> R_1;
    false -> xa_air_opt_kb_wrap(R_1)
end);
                false -> case (Opstr =:= "l.mul") of
                    true -> R_2 = (A * B),
                    al_cons(true, case al_truthy(xa_air_l_fixnum_fits(R_2)) of
    true -> R_2;
    false -> xa_air_opt_kb_wrap(R_2)
end);
                    false -> case (Opstr =:= "l.and") of
                        true -> al_cons(true, (A band B));
                        false -> case (Opstr =:= "l.or") of
                            true -> al_cons(true, (A bor B));
                            false -> case (Opstr =:= "l.xor") of
                                true -> al_cons(true, (A bxor B));
                                false -> case (Opstr =:= "l.sar") of
                                    true -> al_cons(true, (A bsr ((B band 63) band 63)));
                                    false -> case (Opstr =:= "l.shr") of
                                        true -> case (A >= 0) of
                                            true -> al_cons(true, (A bsr ((B band 63) band 63)));
                                            false -> xa_air_opt_l_eval_bin64(Opstr, A, B)
                                        end;
                                        false -> case (Opstr =:= "l.shl") of
                                            true -> S = (B band 63),
                                            case (S =:= 0) of
                                                true -> al_cons(true, A);
                                                false -> case (A == 0) of
                                                    true -> al_cons(true, 0);
                                                    false -> case (S > 60) of
                                                        true -> xa_air_opt_l_eval_bin64(Opstr, A, B);
                                                        false -> R_3 = (A * xa_air_opt_pow2_val(S, 1)),
                                                        case al_truthy(xa_air_l_fixnum_fits(R_3)) of
                                                            true -> al_cons(true, R_3);
                                                            false -> xa_air_opt_l_eval_bin64(Opstr, A, B)
                                                        end
                                                    end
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
        end
    end.

%% Constant-folds signed and unsigned AIR-L integer comparisons (l.eq..l.uge) on two integer constants.
xa_air_opt_l_eval_cmp(Opstr, A, B) ->
    case (Opstr =:= "l.eq") of
        true -> al_cons(true, (A == B));
        false -> case (Opstr =:= "l.ne") of
            true -> al_cons(true, (not (A == B)));
            false -> case (Opstr =:= "l.lt") of
                true -> al_cons(true, (A < B));
                false -> case (Opstr =:= "l.le") of
                    true -> al_cons(true, (A =< B));
                    false -> case (Opstr =:= "l.gt") of
                        true -> al_cons(true, (A > B));
                        false -> case (Opstr =:= "l.ge") of
                            true -> al_cons(true, (A >= B));
                            false -> case (Opstr =:= "l.ult") of
                                true -> al_cons(true, xa_air_opt_u64_lt(A, B));
                                false -> case (Opstr =:= "l.ule") of
                                    true -> al_cons(true, case (A == B) of
    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
    _ ->
        xa_air_opt_u64_lt(A, B)
end);
                                    false -> case (Opstr =:= "l.ugt") of
                                        true -> al_cons(true, xa_air_opt_u64_lt(B, A));
                                        false -> case (Opstr =:= "l.uge") of
                                            true -> al_cons(true, case (A == B) of
    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
    _ ->
        xa_air_opt_u64_lt(B, A)
end);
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

%% Returns the static boolean truth value for reflexive integer comparisons (x op x).
xa_air_opt_l_same_cmp_truth(Opstr) ->
    case ((Opstr =:= "l.eq") orelse
        (Opstr =:= "l.le") orelse
        (Opstr =:= "l.ge") orelse
        (Opstr =:= "l.ule") orelse
        (Opstr =:= "l.uge")) of
        true -> al_cons(true, true);
        false -> case ((Opstr =:= "l.ne") orelse
            (Opstr =:= "l.lt") orelse
            (Opstr =:= "l.gt") orelse
            (Opstr =:= "l.ult") orelse
            (Opstr =:= "l.ugt")) of
            true -> [true];
            false -> nil
        end
    end.

%% Materializes a folded AIR-L b1 constant as (l.eq 0 0) for true or (l.eq 0 1) for false.
xa_air_opt_l_b1_fold_inst(Dsts, Src, Attrs, TruthP) ->
    Rhs = case al_truthy(TruthP) of
        true -> [['imm-i', 0], ['imm-i', 0]];
        false -> [['imm-i', 0], ['imm-i', 1]]
    end,
    xa_air_mk_inst(Dsts, "l.eq", Rhs, nil, Src, Attrs).

%% Recognizes values that have a fixnum fact or are made by l.fix.word, which masks off the tag bits.
xa_air_opt_l_val_has_fix_p(Opnd, Valtbl, Blocks) ->
    case (not (xa_air_v_op_tag(Opnd) =:= var)) of
        true -> nil;
        false ->
            Vn = xa_air_v_op_arg1(Opnd),
            Ent = xa_air_v_val_entry(Vn, Valtbl),
            case (Ent =:= nil orelse Ent =:= []) of
                true -> nil;
                false -> case al_truthy(xa_air_v_has_fact_p(al_nth(2, Ent), "fix")) of
                    true -> true;
                    false -> Op0 = al_nth(5, Ent),
                    Op = case is_list(Op0) of
                        true -> Op0;
                        false -> al_str(Op0)
                    end,
                    case (Op =:= "l.fix.word") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case ((Op =:= "h.refine") orelse (Op =:= "h.check")) of
                                true ->
                                    xa_air_v_chain_has_fact_loop(Vn, "fix", Valtbl, Blocks, #{}, 0);
                                false -> nil
                            end
                    end
                end
            end
    end.

%% Predicate matching the AIR-L binary i64 arithmetic, bitwise, and shift opcodes handled by strength reduction.
xa_air_opt_l_bin_op_p(Opstr) ->
    case ((al_len(Opstr) < 3) orelse (not (al_at(Opstr, 0) =:= 108))) of
        true -> nil;
        false ->
            C2 = al_at(Opstr, 2),
            case (C2 =:= 97) of
                true -> ((Opstr =:= "l.add") orelse (Opstr =:= "l.and"));
                false -> case (C2 =:= 109) of
                    true -> (Opstr =:= "l.mul");
                    false -> case (C2 =:= 111) of
                        true -> (Opstr =:= "l.or");
                        false -> case (C2 =:= 115) of
                            true -> ((Opstr =:= "l.sub") orelse
                                (Opstr =:= "l.shl") orelse
                                (Opstr =:= "l.sar") orelse
                                (Opstr =:= "l.shr"));
                            false -> case (C2 =:= 120) of
                                true -> (Opstr =:= "l.xor");
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Predicate matching the ten signed and unsigned AIR-L integer comparison opcodes.
xa_air_opt_l_cmp_op_p(Opstr) ->
    case ((al_len(Opstr) < 3) orelse (not (al_at(Opstr, 0) =:= 108))) of
        true -> nil;
        false ->
            C2 = al_at(Opstr, 2),
            case (C2 =:= 101) of
                true -> (Opstr =:= "l.eq");
                false -> case (C2 =:= 103) of
                    true -> ((Opstr =:= "l.gt") orelse (Opstr =:= "l.ge"));
                    false -> case (C2 =:= 108) of
                        true -> ((Opstr =:= "l.lt") orelse (Opstr =:= "l.le"));
                        false -> case (C2 =:= 110) of
                            true -> (Opstr =:= "l.ne");
                            false -> case (C2 =:= 117) of
                                true -> ((Opstr =:= "l.ult") orelse
                                    (Opstr =:= "l.ule") orelse
                                    (Opstr =:= "l.ugt") orelse
                                    (Opstr =:= "l.uge"));
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Identify comparison results that the native backends already materialize as full-width 0 or 1.
xa_air_opt_l_cmp_result_p(Op, Valtbl) ->
    case (xa_air_v_op_tag(Op) =:= var) of
        true ->
            begin
                DefOp = al_str(al_nth(5, xa_air_v_val_entry(xa_air_v_op_arg1(Op), Valtbl))),
                case xa_air_opt_l_cmp_op_p(DefOp) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (DefOp =:= "l.fcmp")
                end
            end;
        false -> nil
    end.

%% Bypass an SSA count mask at the shift use. AIR reduces every shift count modulo 64,
%% including shifts of narrow integers. Normal DCE handles an otherwise unused mask.
xa_air_opt_l_unmask_shift_count(Op, Valtbl, Blocks) ->
    case (not (xa_air_v_op_tag(Op) =:= var)) of
        true -> Op;
        false ->
            Ent = xa_air_v_val_entry(xa_air_v_op_arg1(Op), Valtbl),
            case (not (al_str(al_nth(5, Ent)) =:= "l.and")) of
                true -> Op;
                false ->
                    Blk = xa_air_v_blk_at(Blocks, al_nth(3, Ent)),
                    Ins = xa_air_v_inst_at(xa_air_blk_insts(Blk), al_nth(4, Ent)),
                    Args = xa_air_inst_args(Ins),
                    A = al_nth(0, Args),
                    B = al_nth(1, Args),
                    case (A =:= ['imm-i', 63]) of
                        true -> B;
                        false -> case (B =:= ['imm-i', 63]) of
                            true -> A;
                            false -> Op
                        end
                    end
            end
    end.

%% Remove a nearby block from the remaining layout, rebuilding only the short prefix scanned.
xa_air_opt_remove_nearby_block(Ord, Bid, Budget, Prefix) ->
    case ((Ord =:= nil orelse Ord =:= []) orelse (Budget =:= 0)) of
        true -> nil;
        false -> case (al_car(Ord) =:= Bid) of
            true -> al_cons(true, xa_rev_prepend(Prefix, al_cdr(Ord)));
            false -> xa_air_opt_remove_nearby_block(
                al_cdr(Ord),
                Bid,
                al_wrap((Budget - 1)),
                al_cons(al_car(Ord), Prefix)
            )
        end
    end.

%% Recognize a hot single-block loop whose body can fall through to the condition.
%% Leave the exit immediately after the condition so the only loop branch is the backedge.
xa_air_opt_loop_layout_body(Head, Ord, Blks, Bmap) ->
    Term = xa_air_blk_term(Head),
    Args = xa_air_term_args(Term),
    Take = al_nth(1, Args),
    case ((al_str(xa_air_term_op(Term)) =:= "br") andalso al_null(xa_air_v_op_arg2(Take))) of
        true ->
            BodyId = maps:get(xa_air_v_op_arg1(Take), Bmap, nil),
            ExitId = maps:get(xa_air_v_op_arg1(al_nth(2, Args)), Bmap, nil),
            Rest = case ((BodyId =:= nil orelse BodyId =:= []) orelse (BodyId =:= 0)) of
                true -> nil;
                false -> xa_air_opt_remove_nearby_block(Ord, BodyId, 8, nil)
            end,
            case (al_pairp(al_cdr(Rest)) andalso (al_car(al_cdr(Rest)) =:= ExitId)) of
                true ->
                    Body = xa_air_v_blk_at(Blks, BodyId),
                    Attrs = xa_air_blk_attrs(Body),
                    Back = xa_air_blk_term(Body),
                    case (al_null(xa_air_blk_params(Body)) andalso
                        (not al_truthy(xa_air_v_has_attr_p(Attrs, "cold"))) andalso
                        (not al_truthy(xa_air_v_has_attr_p(Attrs, "handler"))) andalso
                        (not al_truthy(xa_air_v_has_attr_p(Attrs, "loop-header"))) andalso
                        (al_str(xa_air_term_op(Back)) =:= "jump") andalso
                        (xa_air_v_op_arg1(al_car(xa_air_term_args(Back))) =:= xa_air_blk_name(Head))) of
                        true -> al_cons(BodyId, al_cdr(Rest));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Rotate native block layout while leaving every CFG edge and its copies in place.
%% Record new loop-body alignment in the returned map for the x86-64 emitter.
xa_air_opt_loop_layout(Ord, Blks, Bmap, Acc, AlignM) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> al_cons(lists:reverse(Acc), AlignM);
        false ->
            Bid = al_car(Ord),
            Blk = xa_air_v_blk_at(Blks, Bid),
            Attrs = xa_air_blk_attrs(Blk),
            Rot = case ((Bid > 0) andalso
                (is_list(Attrs) andalso Attrs =/= []) andalso
                al_truthy(xa_air_v_has_attr_p(Attrs, "loop-header")) andalso
                (not al_truthy(xa_air_v_has_attr_p(Attrs, "cold"))) andalso
                (not al_truthy(xa_air_v_has_attr_p(Attrs, "handler")))) of
                true -> xa_air_opt_loop_layout_body(Blk, al_cdr(Ord), Blks, Bmap);
                false -> nil
            end,
            case (Rot =:= nil orelse Rot =:= []) of
                true -> xa_air_opt_loop_layout(al_cdr(Ord), Blks, Bmap, al_cons(Bid, Acc), AlignM);
                false ->
                    M = case (AlignM =:= nil orelse AlignM =:= []) of
                        true -> #{};
                        false -> AlignM
                    end,
                    xa_air_opt_loop_layout(
                        al_cdr(Rot),
                        Blks,
                        Bmap,
                        [Bid | al_cons(al_car(Rot), Acc)],
                        al_put(al_put(M, Bid, head), al_car(Rot), body)
                    )
            end
    end.

%% Checks whether a single fact ("fix" or fixnum-bounded range) proves an i64 value fits in signed 61 bits.
xa_air_opt_l_fact_fit61_p(F) ->
    case (F =:= "fix") of
        true -> true;
        false -> case ((is_list(F) andalso F =/= []) andalso
            (al_car(F) =:= "range") andalso
            al_pairp(al_cdr(F)) andalso
            al_pairp(al_cdr(al_cdr(F)))) of
            true -> case al_truthy(xa_air_l_fixnum_fits(al_nth(1, F))) of
                true ->
                    xa_air_l_fixnum_fits(al_nth(2, F));
                false -> nil
            end;
            false -> nil
        end
    end.

%% Checks whether any fact in a list proves an i64 value fits in signed 61 bits.
xa_air_opt_l_facts_fit61_p(Flist) ->
    case (Flist =:= nil orelse Flist =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_opt_l_fact_fit61_p(al_car(Flist))) of
            true -> true;
            false -> xa_air_opt_l_facts_fit61_p(al_cdr(Flist))
        end
    end.

%% Tests whether an i64 operand is provably signed 61-bit so (l.sar (l.shl x 3) 3) can safely fold to x.
xa_air_opt_l_op_fit61_p(Opnd, Fit61M, Valtbl) ->
    case (not (is_list(Opnd) andalso Opnd =/= [])) of
        true -> nil;
        false ->
            Tag = al_car(Opnd),
            case (Tag =:= 'imm-i') of
                true -> xa_air_l_fixnum_fits(al_nth(1, Opnd));
                false -> case (Tag =:= var) of
                    true -> Vn = al_nth(1, Opnd),
                    case maps:is_key(Vn, Fit61M) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_air_opt_l_facts_fit61_p(xa_air_v_val_facts(Vn, Valtbl))
                    end;
                    false -> nil
                end
            end
    end.

%% Identifies instructions that may mutate heap memory or trigger GC/calls, invalidating intra-block f64 forwarding.
xa_air_opt_l_sr_kills_mem_p(Ins) ->
    Op = xa_air_inst_op(Ins),
    Opstr = al_str(Op),
    Info = xa_air_op_info(Op),
    case (Info =:= nil orelse Info =:= []) of
        true -> true;
        false ->
            Eff = xa_air_opt_inst_eff_with_info(Ins, Info),
            case xa_air_v_any_call_op_p(Opstr) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((Opstr =:= "h.mv.call") orelse
                        (Opstr =:= "l.alloc.fill") orelse
                        (Opstr =:= "l.store") orelse
                        (Opstr =:= "l.storex") orelse
                        (Opstr =:= "l.store.wb") orelse
                        (Opstr =:= "l.store.rel") orelse
                        (Opstr =:= "l.store.sc") orelse
                        (Opstr =:= "l.memcpy") orelse
                        (Opstr =:= "l.memset") orelse
                        (Opstr =:= "l.tc.store") orelse
                        (Opstr =:= "v.store") orelse
                        (Opstr =:= "l.cas") orelse
                        (Opstr =:= "l.xchg") orelse
                        (Opstr =:= "l.xadd") orelse
                        (Opstr =:= "l.sys") orelse
                        (Opstr =:= "h.arena.enter") orelse
                        (Opstr =:= "h.arena.exit") orelse
                        (Opstr =:= "h.catch.enter") orelse
                        (Opstr =:= "h.catch.exit") orelse
                        ((not (Opstr =:= "l.alloc")) andalso (not ((Eff band 130) =:= 0))))
            end
    end.

%% Matches (l.val.bits (l.tag p k)) via def-m and returns tag k so (l.and ... 7) folds to a constant.
xa_air_opt_l_match_tag_valbits(XOp, DefM) ->
    case (not (xa_air_v_op_tag(XOp) =:= var)) of
        true -> nil;
        false ->
            Dx = maps:get(xa_air_v_op_arg1(XOp), DefM, nil),
            case ((not (Dx =:= nil orelse Dx =:= [])) andalso
                (al_car(Dx) =:= 'val-bits') andalso
                (xa_air_v_op_tag(al_nth(1, Dx)) =:= var)) of
                true ->
                    Dv = maps:get(xa_air_v_op_arg1(al_nth(1, Dx)), DefM, nil),
                    case ((not (Dv =:= nil orelse Dv =:= [])) andalso (al_car(Dv) =:= tag)) of
                        true -> al_cons(true, al_nth(2, Dv));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Matches chained wrapping i64 l.add/l.sub with constants via def-m, returning (base-op combined-imm) when signed 32-bit.
xa_air_opt_l_match_add_imm(Opstr, A0, A1, Ca, Cb, DefM) ->
    case (((Opstr =:= "l.add") orelse (Opstr =:= "l.sub")) andalso
        (xa_air_v_op_tag(A0) =:= var) andalso
        (not (Cb =:= nil orelse Cb =:= [])) andalso
        is_number(al_cdr(Cb)) andalso
        (not is_float(al_cdr(Cb)))) of
        true -> Da = maps:get(xa_air_v_op_arg1(A0), DefM, nil),
        case ((not (Da =:= nil orelse Da =:= [])) andalso (al_car(Da) =:= 'add-imm')) of
            true ->
                D1 = al_nth(2, Da),
                K2 = al_cdr(Cb),
                Comb = case (Opstr =:= "l.add") of
                    true -> (D1 + K2);
                    false -> (D1 - K2)
                end,
                case ((Comb >= -2147483648) andalso (Comb =< 2147483647)) of
                    true -> [al_nth(1, Da), Comb];
                    false -> nil
                end;
            false -> nil
        end;
        false -> case ((Opstr =:= "l.add") andalso
            (xa_air_v_op_tag(A1) =:= var) andalso
            (not (Ca =:= nil orelse Ca =:= [])) andalso
            is_number(al_cdr(Ca)) andalso
            (not is_float(al_cdr(Ca)))) of
            true -> Db = maps:get(xa_air_v_op_arg1(A1), DefM, nil),
            case ((not (Db =:= nil orelse Db =:= [])) andalso (al_car(Db) =:= 'add-imm')) of
                true ->
                    Comb_1 = (al_nth(2, Db) + al_cdr(Ca)),
                    case ((Comb_1 >= -2147483648) andalso (Comb_1 =< 2147483647)) of
                        true -> [al_nth(1, Db), Comb_1];
                        false -> nil
                    end;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Matches an f64 l.load against a tracked f64 store to a fresh l.alloc (directly or via l.tag) for box forwarding.
xa_air_opt_l_match_f64_load(Args, Valtbl, DefM, FstoreM) ->
    Mops = xa_air_v_mem_operands(Args),
    Mty = al_nth(0, Mops),
    BaseOp = al_nth(1, Mops),
    OffOp = al_nth(2, Mops),
    case (((Mty =:= nil orelse Mty =:= []) orelse (al_str(Mty) =:= "f64")) andalso
        (xa_air_v_op_tag(BaseOp) =:= var) andalso
        (xa_air_v_op_tag(OffOp) =:= 'imm-i')) of
        true ->
            Bname = xa_air_v_op_arg1(BaseOp),
            Loff = xa_air_v_op_arg1(OffOp),
            Dh = maps:get(Bname, FstoreM, nil),
            case ((not (Dh =:= nil orelse Dh =:= [])) andalso (Loff == al_car(Dh))) of
                true -> al_cdr(Dh);
                false ->
                    Dv = maps:get(Bname, DefM, nil),
                    case ((not (Dv =:= nil orelse Dv =:= [])) andalso
                        (al_car(Dv) =:= tag) andalso
                        (xa_air_v_op_tag(al_nth(1, Dv)) =:= var)) of
                        true ->
                            Th = maps:get(xa_air_v_op_arg1(al_nth(1, Dv)), FstoreM, nil),
                            case ((not (Th =:= nil orelse Th =:= [])) andalso ((Loff + al_nth(2, Dv)) == al_car(Th))) of
                                true -> al_cdr(Th);
                                false -> nil
                            end;
                        false -> nil
                    end
            end;
        false -> nil
    end.

%% Tracks a single-entry f64 store to a freshly allocated l.alloc base at a constant offset for load forwarding.
xa_air_opt_l_update_fstore(Args, Valtbl, AllocM) ->
    case (AllocM =:= nil orelse AllocM =:= []) of
        true -> nil;
        false ->
            Mops = xa_air_v_mem_operands(Args),
            Mty = al_nth(0, Mops),
            BaseOp = al_nth(1, Mops),
            OffOp = al_nth(2, Mops),
            ValOp = al_nth(3, Mops),
            case (((Mty =:= nil orelse Mty =:= []) orelse (al_str(Mty) =:= "f64")) andalso
                (not (ValOp =:= nil orelse ValOp =:= [])) andalso
                (al_str(xa_air_v_op_type(ValOp, Valtbl)) =:= "f64") andalso
                (xa_air_v_op_tag(BaseOp) =:= var) andalso
                (xa_air_v_op_tag(OffOp) =:= 'imm-i') andalso
                maps:is_key(xa_air_v_op_arg1(BaseOp), AllocM)) of
                true -> al_put(#{}, xa_air_v_op_arg1(BaseOp), al_cons(xa_air_v_op_arg1(OffOp), ValOp));
                false -> nil
            end
    end.

%% Records a type-safe copy/immediate replacement in subst and propagates tag0, ci64, def, and fit61 metadata.
xa_air_opt_l_copy_to_op(D0, RepOp, D0ty, Valtbl, Tag0M, Ci64M, DefM, Fit61M, Subst) ->
    IsVar = (xa_air_v_op_tag(RepOp) =:= var),
    SameTy = case al_truthy(IsVar) of
        true ->
            (al_str(xa_air_v_op_type(RepOp, Valtbl)) =:= D0ty);
        false -> nil
    end,
    IsI64Imm = ((D0ty =:= "i64") andalso (xa_air_v_op_tag(RepOp) =:= 'imm-i')),
    IsF64Imm = ((D0ty =:= "f64") andalso (xa_air_v_op_tag(RepOp) =:= 'imm-f')),
    CanSubst = case SameTy of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case IsI64Imm of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> IsF64Imm end
    end,
    Nsubst = case al_truthy(CanSubst) of
        true -> al_put(Subst, D0, RepOp);
        false -> Subst
    end,
    Ntag0 = case ((D0ty =:= "i64") andalso al_truthy(xa_air_opt_l_op_tag0_p(RepOp, Tag0M))) of
        true -> al_put(Tag0M, D0, true);
        false -> Tag0M
    end,
    Rc = xa_air_opt_l_op_const_i64(RepOp, Ci64M),
    Nci64 = case ((D0ty =:= "i64") andalso (not (Rc =:= nil orelse Rc =:= []))) of
        true -> al_put(Ci64M, D0, al_cdr(Rc));
        false -> Ci64M
    end,
    Ndef = case al_truthy(IsVar) of
        true ->
            D = maps:get(xa_air_v_op_arg1(RepOp), DefM, nil),
            case (D =:= nil orelse D =:= []) of
                true -> DefM;
                false -> al_put(DefM, D0, D)
            end;
        false -> DefM
    end,
    Nfit = case ((D0ty =:= "i64") andalso al_truthy(xa_air_opt_l_op_fit61_p(RepOp, Fit61M, Valtbl))) of
        true -> al_put(Fit61M, D0, true);
        false -> Fit61M
    end,
    [Nsubst, Ntag0, Nci64, Ndef, Nfit].

%% Strength-reduces unsigned l.udiv/l.urem by constant d>1 into shift/mask (pow2) or Granlund-Montgomery
%% l.umulh multiply-shift sequences (with a - q*d subtraction for remainder).
xa_air_opt_l_emit_udivrem_sr(IsRem, Dsts, A0, D, Facts, Src, Attrs, Valtbl, TmpId, Acc) ->
    P2k = xa_air_opt_u64_pow2_exp(D),
    case (P2k >= 1) of
        true ->
            Nins = case al_truthy(IsRem) of
                true -> xa_air_mk_inst(Dsts, "l.and", [A0, ['imm-i', (D - 1)]], Facts, Src, Attrs);
                false -> xa_air_mk_inst(Dsts, "l.shr", [A0, ['imm-i', P2k]], Facts, Src, Attrs)
            end,
            al_cons(al_cons(Nins, Acc), TmpId);
        false ->
            Lp = xa_air_opt_ceil_log2_pair(D, 2, 1),
            L = al_car(Lp),
            PL = al_cdr(Lp),
            S = al_wrap((L - 1)),
            PS = al_div(PL, 2),
            W64 = 18446744073709551616,
            P64s = (W64 * PS),
            R2 = (D - al_mod(P64s, D)),
            Nworst = ((W64 - 1) - al_mod(W64, D)),
            Use2op = ((Nworst * R2) < P64s),
            Qr = case al_truthy(IsRem) of
                true -> xa_air_opt_fresh_var("_sr_q_", TmpId, Valtbl);
                false -> al_cons(nil, TmpId)
            end,
            Qv = al_car(Qr),
            Id1 = al_cdr(Qr),
            QDsts = case al_truthy(IsRem) of
                true -> [[Qv, "i64"]];
                false -> Dsts
            end,
            QFacts = case al_truthy(IsRem) of
                true -> nil;
                false -> Facts
            end,
            QAttrs = case al_truthy(IsRem) of
                true -> nil;
                false -> Attrs
            end,
            Qres = case al_truthy(Use2op) of
                true ->
                    M2 = (al_div(P64s, D) + 1),
                    Tr1 = xa_air_opt_fresh_var("_sr_t_", Id1, Valtbl),
                    T1 = al_car(Tr1),
                    Id2 = al_cdr(Tr1),
                    I1 = xa_air_mk_inst([[T1, "i64"]], "l.umulh", [A0, ['imm-i', M2]], nil, Src, nil),
                    I2 = xa_air_mk_inst(QDsts, "l.shr", [[var, T1], ['imm-i', S]], QFacts, Src, QAttrs),
                    al_cons([I2 | al_cons(I1, Acc)], Id2);
                false ->
                    M1 = (al_div((W64 * (PL - D)), D) + 1),
                    Tr1_1 = xa_air_opt_fresh_var("_sr_t_", Id1, Valtbl),
                    T1_1 = al_car(Tr1_1),
                    Tr2 = xa_air_opt_fresh_var("_sr_t_", al_cdr(Tr1_1), Valtbl),
                    T2 = al_car(Tr2),
                    Tr3 = xa_air_opt_fresh_var("_sr_t_", al_cdr(Tr2), Valtbl),
                    T3 = al_car(Tr3),
                    Tr4 = xa_air_opt_fresh_var("_sr_t_", al_cdr(Tr3), Valtbl),
                    T4 = al_car(Tr4),
                    Id2_1 = al_cdr(Tr4),
                    I1_1 = xa_air_mk_inst([[T1_1, "i64"]], "l.umulh", [A0, ['imm-i', M1]], nil, Src, nil),
                    I2_1 = xa_air_mk_inst([[T2, "i64"]], "l.sub", [A0, [var, T1_1]], nil, Src, nil),
                    I3 = xa_air_mk_inst([[T3, "i64"]], "l.shr", [[var, T2], ['imm-i', 1]], nil, Src, nil),
                    I4 = xa_air_mk_inst([[T4, "i64"]], "l.add", [[var, T1_1], [var, T3]], nil, Src, nil),
                    I5 = xa_air_mk_inst(QDsts, "l.shr", [[var, T4], ['imm-i', S]], QFacts, Src, QAttrs),
                    al_cons([I5 | [I4 | [I3 | [I2_1 | al_cons(I1_1, Acc)]]]], Id2_1)
            end,
            case (not al_truthy(IsRem)) of
                true -> Qres;
                false ->
                    Qdr = xa_air_opt_fresh_var("_sr_qd_", al_cdr(Qres), Valtbl),
                    Qd = al_car(Qdr),
                    Ir1 = xa_air_mk_inst([[Qd, "i64"]], "l.mul", [[var, Qv], ['imm-i', D]], nil, Src, nil),
                    Ir2 = xa_air_mk_inst(Dsts, "l.sub", [A0, [var, Qd]], Facts, Src, Attrs),
                    al_cons([Ir2 | al_cons(Ir1, al_car(Qres))], al_cdr(Qdr))
            end
    end.

%% Searches for the minimal shift and magic multiplier (s . m) for signed 64-bit division by constant d.
xa_air_opt_sdiv_magic_loop(D, Anc, P, P2) ->
    R = al_mod(P2, D),
    E = (D - R),
    case ((P >= 127) orelse ((E * Anc) < P2)) of
        true -> al_cons(al_wrap((P - 64)), al_div((P2 + E), D));
        false -> xa_air_opt_sdiv_magic_loop(D, Anc, al_wrap((P + 1)), (P2 * 2))
    end.

%% Computes Hacker's Delight signed 64-bit division magic parameters for a positive constant divisor.
xa_air_opt_sdiv_magic(D) ->
    H = 9223372036854775808,
    Anc = ((H - 1) - al_mod(H, D)),
    xa_air_opt_sdiv_magic_loop(D, Anc, 64, 18446744073709551616).

%% Truncate-toward-zero signed integer division matching x86-64 idiv semantics for l.sdiv constant folding.
xa_air_opt_trunc_sdiv(A, D) ->
    case (A >= 0) of
        true -> al_div(A, D);
        false -> (0 - al_div((0 - A), D))
    end.

%% Truncate-toward-zero signed remainder matching x86-64 idiv semantics for l.srem constant folding.
xa_air_opt_trunc_srem(A, D) ->
    case (A >= 0) of
        true -> al_mod(A, D);
        false -> (0 - al_mod((0 - A), D))
    end.

%% Strength-reduces signed l.sdiv/l.srem by constant d>1 into sign-biased shifts (pow2) or l.mulh plus
%% sign-correction sequences (with a - q*d subtraction for remainder).
xa_air_opt_l_emit_sdivrem_sr(IsRem, Dsts, A0, D, Facts, Src, Attrs, Valtbl, TmpId, Acc) ->
    P2k = xa_air_opt_u64_pow2_exp(D),
    Qr = case al_truthy(IsRem) of
        true -> xa_air_opt_fresh_var("_sr_sq_", TmpId, Valtbl);
        false -> al_cons(nil, TmpId)
    end,
    Qv = al_car(Qr),
    Id1 = al_cdr(Qr),
    QDsts = case al_truthy(IsRem) of
        true -> [[Qv, "i64"]];
        false -> Dsts
    end,
    QFacts = case al_truthy(IsRem) of
        true -> nil;
        false -> Facts
    end,
    QAttrs = case al_truthy(IsRem) of
        true -> nil;
        false -> Attrs
    end,
    case (P2k >= 1) of
        true ->
            Qres = case (P2k =:= 1) of
                true ->
                    Tr1 = xa_air_opt_fresh_var("_sr_st_", Id1, Valtbl),
                    T1 = al_car(Tr1),
                    Tr2 = xa_air_opt_fresh_var("_sr_st_", al_cdr(Tr1), Valtbl),
                    T2 = al_car(Tr2),
                    Id2 = al_cdr(Tr2),
                    I1 = xa_air_mk_inst([[T1, "i64"]], "l.shr", [A0, ['imm-i', 63]], nil, Src, nil),
                    I2 = xa_air_mk_inst([[T2, "i64"]], "l.add", [A0, [var, T1]], nil, Src, nil),
                    I3 = xa_air_mk_inst(QDsts, "l.sar", [[var, T2], ['imm-i', 1]], QFacts, Src, QAttrs),
                    al_cons([I3 | [I2 | al_cons(I1, Acc)]], Id2);
                false ->
                    Tr1_1 = xa_air_opt_fresh_var("_sr_st_", Id1, Valtbl),
                    T1_1 = al_car(Tr1_1),
                    Tr2_1 = xa_air_opt_fresh_var("_sr_st_", al_cdr(Tr1_1), Valtbl),
                    T2_1 = al_car(Tr2_1),
                    Tr3 = xa_air_opt_fresh_var("_sr_st_", al_cdr(Tr2_1), Valtbl),
                    T3 = al_car(Tr3),
                    Id2_1 = al_cdr(Tr3),
                    I1_1 = xa_air_mk_inst([[T1_1, "i64"]], "l.sar", [A0, ['imm-i', 63]], nil, Src, nil),
                    I2_1 = xa_air_mk_inst(
                        [[T2_1, "i64"]],
                        "l.shr",
                        [[var, T1_1], ['imm-i', al_wrap((64 - P2k))]],
                        nil,
                        Src,
                        nil
                    ),
                    I3_1 = xa_air_mk_inst([[T3, "i64"]], "l.add", [A0, [var, T2_1]], nil, Src, nil),
                    I4 = xa_air_mk_inst(QDsts, "l.sar", [[var, T3], ['imm-i', P2k]], QFacts, Src, QAttrs),
                    al_cons([I4 | [I3_1 | [I2_1 | al_cons(I1_1, Acc)]]], Id2_1)
            end,
            case (not al_truthy(IsRem)) of
                true -> Qres;
                false ->
                    Qdr = xa_air_opt_fresh_var("_sr_sqd_", al_cdr(Qres), Valtbl),
                    Qd = al_car(Qdr),
                    Ir1 = xa_air_mk_inst([[Qd, "i64"]], "l.shl", [[var, Qv], ['imm-i', P2k]], nil, Src, nil),
                    Ir2 = xa_air_mk_inst(Dsts, "l.sub", [A0, [var, Qd]], Facts, Src, Attrs),
                    al_cons([Ir2 | al_cons(Ir1, al_car(Qres))], al_cdr(Qdr))
            end;
        false ->
            Mg = xa_air_opt_sdiv_magic(D),
            S = al_car(Mg),
            Ms = xa_air_opt_i64_wrap(al_cdr(Mg)),
            Tr0 = xa_air_opt_fresh_var("_sr_sm_", Id1, Valtbl),
            T0 = al_car(Tr0),
            Id2_2 = al_cdr(Tr0),
            I0 = xa_air_mk_inst([[T0, "i64"]], "l.mulh", [A0, ['imm-i', Ms]], nil, Src, nil),
            Acc0 = al_cons(I0, Acc),
            FixPair = case (Ms < 0) of
                true ->
                    Tr1_2 = xa_air_opt_fresh_var("_sr_sm_", Id2_2, Valtbl),
                    T1_2 = al_car(Tr1_2),
                    Ia = xa_air_mk_inst([[T1_2, "i64"]], "l.add", [[var, T0], A0], nil, Src, nil),
                    [T1_2, al_cons(Ia, Acc0), al_cdr(Tr1_2)];
                false -> [T0, Acc0, Id2_2]
            end,
            V1 = al_nth(0, FixPair),
            Acc1 = al_nth(1, FixPair),
            Id3 = al_nth(2, FixPair),
            ShPair = case (S > 0) of
                true ->
                    Tr2_2 = xa_air_opt_fresh_var("_sr_sm_", Id3, Valtbl),
                    T2_2 = al_car(Tr2_2),
                    Ish = xa_air_mk_inst([[T2_2, "i64"]], "l.sar", [[var, V1], ['imm-i', S]], nil, Src, nil),
                    [T2_2, al_cons(Ish, Acc1), al_cdr(Tr2_2)];
                false -> [V1, Acc1, Id3]
            end,
            V2 = al_nth(0, ShPair),
            Acc2 = al_nth(1, ShPair),
            Id4 = al_nth(2, ShPair),
            Trs = xa_air_opt_fresh_var("_sr_ss_", Id4, Valtbl),
            Ts = al_car(Trs),
            Id5 = al_cdr(Trs),
            Isgn = xa_air_mk_inst([[Ts, "i64"]], "l.shr", [A0, ['imm-i', 63]], nil, Src, nil),
            Iq = xa_air_mk_inst(QDsts, "l.add", [[var, V2], [var, Ts]], QFacts, Src, QAttrs),
            Qres_1 = al_cons([Iq | al_cons(Isgn, Acc2)], Id5),
            case (not al_truthy(IsRem)) of
                true -> Qres_1;
                false ->
                    Qdr_1 = xa_air_opt_fresh_var("_sr_sqd_", al_cdr(Qres_1), Valtbl),
                    Qd_1 = al_car(Qdr_1),
                    Ir1_1 = xa_air_mk_inst([[Qd_1, "i64"]], "l.mul", [[var, Qv], ['imm-i', D]], nil, Src, nil),
                    Ir2_1 = xa_air_mk_inst(Dsts, "l.sub", [A0, [var, Qd_1]], Facts, Src, Attrs),
                    al_cons([Ir2_1 | al_cons(Ir1_1, al_car(Qres_1))], al_cdr(Qdr_1))
            end
    end.

%% Finds the b1 underlying an i64 zero-extension tested against a bit constant.
xa_air_opt_l_match_zext_b1(Op, A, B, Ca, Cb, DefM) ->
    case ((Op =:= "l.eq") orelse (Op =:= "l.ne")) of
        true ->
            RhsConst = ((not (Cb =:= nil orelse Cb =:= [])) andalso (xa_air_v_op_tag(A) =:= var)),
            LhsConst = ((not (Ca =:= nil orelse Ca =:= [])) andalso (xa_air_v_op_tag(B) =:= var)),
            D = case al_truthy(RhsConst) of
                true -> maps:get(xa_air_v_op_arg1(A), DefM, nil);
                false -> case al_truthy(LhsConst) of
                    true -> maps:get(xa_air_v_op_arg1(B), DefM, nil);
                    false -> nil
                end
            end,
            K = case al_truthy(RhsConst) of
                true -> Cb;
                false -> Ca
            end,
            case ((is_list(D) andalso D =/= []) andalso
                (al_car(D) =:= 'zext-b1') andalso
                (not (K =:= nil orelse K =:= [])) andalso
                ((al_cdr(K) == 0) orelse (al_cdr(K) == 1))) of
                true -> al_cons(al_nth(1, D), ((Op =:= "l.eq") =:= (al_cdr(K) == 1)));
                false -> nil
            end;
        false -> nil
    end.

%% Appends an instruction into the lazy-copied block accumulator, materializing the prefix only on first edit.
xa_air_opt_l_sr_acc(Insts, I, Ins, Acc, Chg, NewChg) ->
    case al_truthy(Chg) of
        true -> al_cons(Ins, Acc);
        false -> case al_truthy(NewChg) of
            true -> al_cons(Ins, xa_air_opt_gvn_prefix(Insts, 0, I, nil));
            false -> nil
        end
    end.

%% Intra-block AIR-L strength reduction and simplification: constant folding, algebraic identities, tag0/fit61
%% tracking, val.bits/fix.word and sar/shl round-trips, add/sub reassociation, f64 box forwarding, and div/rem lowering.
% -spec xa_air_opt_l_sr_insts(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_sr_insts(Insts, I, N, Valtbl, Blocks, Tag0M, Ci64M, Cb1M, NotB1M, DefM, Subst, Ext, TmpId, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Insts
                end,
                Tag0M,
                Ci64M,
                Cb1M,
                NotB1M,
                DefM,
                Subst,
                al_nth(0, Ext),
                TmpId,
                Chg,
                ((not al_null(al_nth(1, Ext))) andalso maps:is_key("__hcase__", al_nth(1, Ext)))
            ];
        false ->
            Orig = al_at(Insts, I),
            Ins = case (al_len(Subst) =:= 0) of
                true -> Orig;
                false -> xa_air_opt_subst_inst(Orig, Subst)
            end,
            SubChg = (not (Ins =:= Orig)),
            Dsts = xa_air_inst_dsts(Ins),
            Iop = xa_air_inst_op(Ins),
            Iargs = xa_air_inst_args(Ins),
            Ifacts = xa_air_inst_facts(Ins),
            Isrc = xa_air_inst_src(Ins),
            Iattrs = xa_air_inst_attrs(Ins),
            D0 = case (is_list(Dsts) andalso Dsts =/= []) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            Fit61M = al_nth(0, Ext),
            AllocM = al_nth(1, Ext),
            FstoreM = al_nth(2, Ext),
            case (not is_list(D0)) of
                true ->
                    xa_air_opt_l_sr_void_inst(
                        Insts,
                        I,
                        N,
                        Valtbl,
                        Blocks,
                        Tag0M,
                        Ci64M,
                        Cb1M,
                        NotB1M,
                        DefM,
                        Subst,
                        Ext,
                        TmpId,
                        Acc,
                        Chg,
                        Iop,
                        Iargs,
                        Ifacts,
                        Isrc,
                        Iattrs,
                        Ins,
                        SubChg,
                        Fit61M,
                        AllocM,
                        FstoreM
                    );
                false ->
                    Op = Iop,
                    Opstr = case is_list(Op) of
                        true -> Op;
                        false -> al_str(Op)
                    end,
                    Olen = al_len(Opstr),
                    C0 = case (Olen >= 3) of
                        true -> al_at(Opstr, 0);
                        false -> 0
                    end,
                    C2 = case (Olen >= 3) of
                        true -> al_at(Opstr, 2);
                        false -> 0
                    end,
                    Args0 = Iargs,
                    Count0 = case ((C0 =:= 108) andalso
                        (C2 =:= 115) andalso
                        ((Opstr =:= "l.shl") orelse (Opstr =:= "l.shr") orelse (Opstr =:= "l.sar"))) of
                        true -> al_nth(1, Args0);
                        false -> nil
                    end,
                    Count1 = case (Count0 =:= nil orelse Count0 =:= []) of
                        true -> nil;
                        false -> xa_air_opt_l_unmask_shift_count(Count0, Valtbl, Blocks)
                    end,
                    Args = case (Count0 =:= Count1) of
                        true -> Args0;
                        false -> [al_car(Args0), xa_air_opt_subst_op(Count1, Subst)]
                    end,
                    Facts = Ifacts,
                    Attrs = Iattrs,
                    SubChg_1 = case SubChg of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (not (Args =:= Args0))
                    end,
                    Ins_1 = case (Args =:= Args0) of
                        true -> Ins;
                        false -> xa_air_mk_inst(Dsts, Op, Args, Facts, Isrc, Attrs)
                    end,
                    Fstore1 = case ((not (FstoreM =:= nil orelse FstoreM =:= [])) andalso
                        al_truthy(xa_air_opt_l_sr_kills_mem_p(Ins_1))) of
                        true -> nil;
                        false -> FstoreM
                    end,
                    Ext1 = case (Fstore1 =:= FstoreM) of
                        true -> Ext;
                        false -> [Fit61M, AllocM, Fstore1]
                    end,
                    AccKeep = xa_air_opt_l_sr_acc(Insts, I, Ins_1, Acc, Chg, SubChg_1),
                    NchgKeep = case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> SubChg_1 end,
                    case (C0 =:= 104) of
                        true -> xa_air_opt_l_sr_high(
                            Insts,
                            I,
                            N,
                            Valtbl,
                            Blocks,
                            Tag0M,
                            Ci64M,
                            Cb1M,
                            NotB1M,
                            DefM,
                            Subst,
                            Ext1,
                            TmpId,
                            Acc,
                            Chg,
                            AccKeep,
                            NchgKeep,
                            D0,
                            Dsts,
                            Op,
                            Opstr,
                            C2,
                            Args,
                            Facts,
                            Isrc,
                            Attrs,
                            Ins_1,
                            SubChg_1,
                            Fit61M,
                            AllocM,
                            Fstore1
                        );
                        false -> case (not (C0 =:= 108)) of
                            true -> xa_air_opt_l_sr_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Valtbl,
                                Blocks,
                                Tag0M,
                                Ci64M,
                                Cb1M,
                                NotB1M,
                                DefM,
                                Subst,
                                Ext1,
                                TmpId,
                                AccKeep,
                                NchgKeep
                            );
                            false -> case ((C2 =:= 118) andalso (Opstr =:= "l.val.bits") andalso (is_list(Args) andalso Args =/= [])) of
                                true -> xa_air_opt_l_sr_val_bits(
                                    Insts,
                                    I,
                                    N,
                                    Valtbl,
                                    Blocks,
                                    Tag0M,
                                    Ci64M,
                                    Cb1M,
                                    NotB1M,
                                    DefM,
                                    Subst,
                                    Ext1,
                                    TmpId,
                                    Acc,
                                    Chg,
                                    AccKeep,
                                    NchgKeep,
                                    D0,
                                    Dsts,
                                    Args,
                                    Facts,
                                    Isrc,
                                    Attrs,
                                    Ins_1,
                                    Fit61M,
                                    AllocM,
                                    Fstore1
                                );
                                false -> case ((C2 =:= 102) andalso (Opstr =:= "l.fix.word") andalso (is_list(Args) andalso Args =/= [])) of
                                    true -> xa_air_opt_l_sr_fix_word(
                                        Insts,
                                        I,
                                        N,
                                        Valtbl,
                                        Blocks,
                                        Tag0M,
                                        Ci64M,
                                        Cb1M,
                                        NotB1M,
                                        DefM,
                                        Subst,
                                        Ext1,
                                        TmpId,
                                        Acc,
                                        Chg,
                                        AccKeep,
                                        NchgKeep,
                                        D0,
                                        Dsts,
                                        Op,
                                        Args,
                                        Facts,
                                        Isrc,
                                        Attrs,
                                        Ins_1,
                                        SubChg_1,
                                        Fit61M
                                    );
                                    false -> case ((C2 =:= 97) andalso (Opstr =:= "l.alloc")) of
                                        true -> xa_air_opt_l_sr_insts(
                                            Insts,
                                            al_wrap((I + 1)),
                                            N,
                                            Valtbl,
                                            Blocks,
                                            Tag0M,
                                            Ci64M,
                                            Cb1M,
                                            NotB1M,
                                            DefM,
                                            Subst,
                                            [
                                                Fit61M,
                                                al_put(case (AllocM =:= nil orelse AllocM =:= []) of
                                                    true -> #{};
                                                    false -> AllocM
                                                end, D0, true),
                                                Fstore1
                                            ],
                                            TmpId,
                                            AccKeep,
                                            NchgKeep
                                        );
                                        false -> case ((C2 =:= 116) andalso
                                            (Opstr =:= "l.tag") andalso
                                            (is_list(Args) andalso Args =/= []) andalso
                                            al_pairp(al_cdr(Args)) andalso
                                            (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i')) of
                                            true -> Ndef = al_put(DefM, D0, [tag, al_nth(0, Args), xa_air_v_op_arg1(al_nth(1, Args))]),
                                            xa_air_opt_l_sr_insts(
                                                Insts,
                                                al_wrap((I + 1)),
                                                N,
                                                Valtbl,
                                                Blocks,
                                                Tag0M,
                                                Ci64M,
                                                Cb1M,
                                                NotB1M,
                                                Ndef,
                                                Subst,
                                                Ext1,
                                                TmpId,
                                                AccKeep,
                                                NchgKeep
                                            );
                                            false -> case ((C2 =:= 108) andalso
                                                (Opstr =:= "l.load") andalso
                                                (not (Fstore1 =:= nil orelse Fstore1 =:= [])) andalso
                                                (al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "f64") andalso
                                                (is_list(Args) andalso Args =/= [])) of
                                                true -> xa_air_opt_l_sr_f64_load(
                                                    Insts,
                                                    I,
                                                    N,
                                                    Valtbl,
                                                    Blocks,
                                                    Tag0M,
                                                    Ci64M,
                                                    Cb1M,
                                                    NotB1M,
                                                    DefM,
                                                    Subst,
                                                    Ext1,
                                                    TmpId,
                                                    Acc,
                                                    Chg,
                                                    AccKeep,
                                                    NchgKeep,
                                                    D0,
                                                    Args,
                                                    Ins_1,
                                                    Fit61M,
                                                    Fstore1
                                                );
                                                false -> case ((C2 =:= 108) andalso
                                                    (Opstr =:= "l.load") andalso
                                                    al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(al_car(Dsts)), "i64")) andalso
                                                    al_pairp(al_cdr(al_cdr(Args))) andalso
                                                    al_truthy(xa_air_opt_l_sr_len_load_fit61_p(Args, Valtbl))) of
                                                    true -> xa_air_opt_l_sr_insts(
                                                        Insts,
                                                        al_wrap((I + 1)),
                                                        N,
                                                        Valtbl,
                                                        Blocks,
                                                        Tag0M,
                                                        Ci64M,
                                                        Cb1M,
                                                        NotB1M,
                                                        DefM,
                                                        Subst,
                                                        [al_put(Fit61M, D0, true), AllocM, Fstore1],
                                                        TmpId,
                                                        AccKeep,
                                                        NchgKeep
                                                    );
                                                    false -> case ((C2 =:= 108) andalso (Opstr =:= "l.loadx") andalso (is_list(Args) andalso Args =/= [])) of
                                                        true -> Lxf0 = xa_air_opt_l_fold_loadx_inst(Dsts, Args, Facts, Isrc, Attrs, Ci64M),
                                                        Lxf = case (Lxf0 =:= nil orelse Lxf0 =:= []) of
                                                            true -> xa_word_l_fold_loadx_add(Dsts, Args, Facts, Isrc, Attrs, DefM);
                                                            false -> Lxf0
                                                        end,
                                                        xa_air_opt_l_sr_insts(
                                                            Insts,
                                                            al_wrap((I + 1)),
                                                            N,
                                                            Valtbl,
                                                            Blocks,
                                                            Tag0M,
                                                            Ci64M,
                                                            Cb1M,
                                                            NotB1M,
                                                            DefM,
                                                            Subst,
                                                            Ext1,
                                                            TmpId,
                                                            case (Lxf =:= nil orelse Lxf =:= []) of
                                                                true -> AccKeep;
                                                                false -> xa_air_opt_l_sr_acc(Insts, I, Lxf, Acc, Chg, true)
                                                            end,
                                                            case NchgKeep of
                                                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                                _ ->
                                                                    (not (Lxf =:= nil orelse Lxf =:= []))
                                                            end
                                                        );
                                                        false -> case ((C2 =:= 117) andalso
                                                            (al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "i64") andalso
                                                            ((Opstr =:= "l.udiv") orelse (Opstr =:= "l.urem") orelse (Opstr =:= "l.umulh")) andalso
                                                            (is_list(Args) andalso Args =/= []) andalso
                                                            al_pairp(al_cdr(Args)) andalso
                                                            (al_str(xa_air_v_op_type(al_nth(0, Args), Valtbl)) =:= "i64")) of
                                                            true -> xa_air_opt_l_sr_unsigned_divrem(
                                                                Insts,
                                                                I,
                                                                N,
                                                                Valtbl,
                                                                Blocks,
                                                                Tag0M,
                                                                Ci64M,
                                                                Cb1M,
                                                                NotB1M,
                                                                DefM,
                                                                Subst,
                                                                Ext1,
                                                                TmpId,
                                                                Acc,
                                                                Chg,
                                                                AccKeep,
                                                                NchgKeep,
                                                                D0,
                                                                Dsts,
                                                                Opstr,
                                                                Args,
                                                                Facts,
                                                                Isrc,
                                                                Attrs,
                                                                Fit61M,
                                                                AllocM,
                                                                Fstore1
                                                            );
                                                            false -> case ((C2 =:= 115) andalso
                                                                (al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "i64") andalso
                                                                ((Opstr =:= "l.sdiv") orelse (Opstr =:= "l.srem")) andalso
                                                                (is_list(Args) andalso Args =/= []) andalso
                                                                al_pairp(al_cdr(Args)) andalso
                                                                (al_str(xa_air_v_op_type(al_nth(0, Args), Valtbl)) =:= "i64")) of
                                                                true -> xa_air_opt_l_sr_signed_divrem(
                                                                    Insts,
                                                                    I,
                                                                    N,
                                                                    Valtbl,
                                                                    Blocks,
                                                                    Tag0M,
                                                                    Ci64M,
                                                                    Cb1M,
                                                                    NotB1M,
                                                                    DefM,
                                                                    Subst,
                                                                    Ext1,
                                                                    TmpId,
                                                                    Acc,
                                                                    Chg,
                                                                    AccKeep,
                                                                    NchgKeep,
                                                                    D0,
                                                                    Dsts,
                                                                    Opstr,
                                                                    Args,
                                                                    Facts,
                                                                    Isrc,
                                                                    Attrs,
                                                                    Fit61M,
                                                                    AllocM,
                                                                    Fstore1
                                                                );
                                                                false -> case ((al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "i64") andalso
                                                                    (is_list(Args) andalso Args =/= []) andalso
                                                                    al_pairp(al_cdr(Args)) andalso
                                                                    al_truthy(xa_air_opt_l_bin_op_p(Opstr))) of
                                                                    true -> xa_air_opt_l_sr_binop(
                                                                        Insts,
                                                                        I,
                                                                        N,
                                                                        Valtbl,
                                                                        Blocks,
                                                                        Tag0M,
                                                                        Ci64M,
                                                                        Cb1M,
                                                                        NotB1M,
                                                                        DefM,
                                                                        Subst,
                                                                        Ext1,
                                                                        TmpId,
                                                                        Acc,
                                                                        Chg,
                                                                        AccKeep,
                                                                        NchgKeep,
                                                                        D0,
                                                                        Dsts,
                                                                        Opstr,
                                                                        Args,
                                                                        Facts,
                                                                        Isrc,
                                                                        Attrs,
                                                                        Ins_1,
                                                                        Fit61M,
                                                                        AllocM,
                                                                        Fstore1
                                                                    );
                                                                    false -> case (((Opstr =:= "l.add.ovf") orelse (Opstr =:= "l.sub.ovf") orelse (Opstr =:= "l.mul.ovf")) andalso
                                                                        (is_list(Args) andalso Args =/= []) andalso
                                                                        al_pairp(al_cdr(Args))) of
                                                                        true -> xa_air_opt_l_sr_overflow(
                                                                            Insts,
                                                                            I,
                                                                            N,
                                                                            Valtbl,
                                                                            Blocks,
                                                                            Tag0M,
                                                                            Ci64M,
                                                                            Cb1M,
                                                                            NotB1M,
                                                                            DefM,
                                                                            Subst,
                                                                            Ext1,
                                                                            TmpId,
                                                                            Acc,
                                                                            Chg,
                                                                            AccKeep,
                                                                            NchgKeep,
                                                                            Opstr,
                                                                            Args,
                                                                            D0,
                                                                            Dsts,
                                                                            Ins_1,
                                                                            Fit61M,
                                                                            AllocM,
                                                                            Fstore1
                                                                        );
                                                                        false -> case ((is_list(Args) andalso Args =/= []) andalso
                                                                            al_pairp(al_cdr(Args)) andalso
                                                                            al_truthy(xa_air_opt_l_cmp_op_p(Opstr))) of
                                                                            true -> xa_air_opt_l_sr_compare(
                                                                                Insts,
                                                                                I,
                                                                                N,
                                                                                Valtbl,
                                                                                Blocks,
                                                                                Tag0M,
                                                                                Ci64M,
                                                                                Cb1M,
                                                                                NotB1M,
                                                                                DefM,
                                                                                Subst,
                                                                                Ext1,
                                                                                TmpId,
                                                                                Acc,
                                                                                Chg,
                                                                                AccKeep,
                                                                                NchgKeep,
                                                                                D0,
                                                                                Dsts,
                                                                                Opstr,
                                                                                Args,
                                                                                Isrc,
                                                                                Attrs,
                                                                                Ins_1,
                                                                                Fit61M
                                                                            );
                                                                            false -> case ((C2 =:= 115) andalso
                                                                                (Opstr =:= "l.select") andalso
                                                                                (is_list(Args) andalso Args =/= []) andalso
                                                                                al_pairp(al_cdr(Args)) andalso
                                                                                al_pairp(al_cdr(al_cdr(Args)))) of
                                                                                true -> xa_air_opt_l_sr_select(
                                                                                    Insts,
                                                                                    I,
                                                                                    N,
                                                                                    Valtbl,
                                                                                    Blocks,
                                                                                    Tag0M,
                                                                                    Ci64M,
                                                                                    Cb1M,
                                                                                    NotB1M,
                                                                                    DefM,
                                                                                    Subst,
                                                                                    Ext1,
                                                                                    TmpId,
                                                                                    Acc,
                                                                                    Chg,
                                                                                    AccKeep,
                                                                                    NchgKeep,
                                                                                    D0,
                                                                                    Dsts,
                                                                                    Args,
                                                                                    Ins_1,
                                                                                    Fit61M,
                                                                                    AllocM,
                                                                                    Fstore1
                                                                                );
                                                                                false -> case ((C2 =:= 122) andalso
                                                                                    (Opstr =:= "l.zext") andalso
                                                                                    (al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "i64") andalso
                                                                                    (is_list(Args) andalso Args =/= [])) of
                                                                                    true -> xa_air_opt_l_sr_zext(
                                                                                        Insts,
                                                                                        I,
                                                                                        N,
                                                                                        Valtbl,
                                                                                        Blocks,
                                                                                        Tag0M,
                                                                                        Ci64M,
                                                                                        Cb1M,
                                                                                        NotB1M,
                                                                                        DefM,
                                                                                        Subst,
                                                                                        Ext1,
                                                                                        TmpId,
                                                                                        Acc,
                                                                                        Chg,
                                                                                        AccKeep,
                                                                                        NchgKeep,
                                                                                        D0,
                                                                                        Dsts,
                                                                                        Args,
                                                                                        Facts,
                                                                                        Isrc,
                                                                                        Attrs,
                                                                                        Fit61M,
                                                                                        AllocM,
                                                                                        Fstore1
                                                                                    );
                                                                                    false -> case ((C2 =:= 115) andalso
                                                                                        (Opstr =:= "l.sext") andalso
                                                                                        (al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "i64") andalso
                                                                                        (is_list(Args) andalso Args =/= [])) of
                                                                                        true -> xa_air_opt_l_sr_sext(
                                                                                            Insts,
                                                                                            I,
                                                                                            N,
                                                                                            Valtbl,
                                                                                            Blocks,
                                                                                            Tag0M,
                                                                                            Ci64M,
                                                                                            Cb1M,
                                                                                            NotB1M,
                                                                                            DefM,
                                                                                            Subst,
                                                                                            Ext1,
                                                                                            TmpId,
                                                                                            AccKeep,
                                                                                            NchgKeep,
                                                                                            D0,
                                                                                            Args,
                                                                                            Fit61M,
                                                                                            AllocM,
                                                                                            Fstore1
                                                                                        );
                                                                                        false -> case ((al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "i64") andalso
                                                                                            (is_list(Args) andalso Args =/= []) andalso
                                                                                            ((Opstr =:= "l.ctz") orelse (Opstr =:= "l.not"))) of
                                                                                            true -> xa_air_opt_l_sr_insts(
                                                                                                Insts,
                                                                                                al_wrap((I + 1)),
                                                                                                N,
                                                                                                Valtbl,
                                                                                                Blocks,
                                                                                                Tag0M,
                                                                                                Ci64M,
                                                                                                Cb1M,
                                                                                                NotB1M,
                                                                                                al_put(DefM, D0, [
                                                                                                    case (Opstr =:= "l.ctz") of
                                                                                                        true -> ctz;
                                                                                                        false -> 'not'
                                                                                                    end,
                                                                                                    al_nth(0, Args)
                                                                                                ]),
                                                                                                Subst,
                                                                                                Ext1,
                                                                                                TmpId,
                                                                                                AccKeep,
                                                                                                NchgKeep
                                                                                            );
                                                                                            false -> xa_air_opt_l_sr_insts(
                                                                                                Insts,
                                                                                                al_wrap((I + 1)),
                                                                                                N,
                                                                                                Valtbl,
                                                                                                Blocks,
                                                                                                Tag0M,
                                                                                                Ci64M,
                                                                                                Cb1M,
                                                                                                NotB1M,
                                                                                                DefM,
                                                                                                Subst,
                                                                                                Ext1,
                                                                                                TmpId,
                                                                                                AccKeep,
                                                                                                NchgKeep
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
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Records high-level constant definitions and marks blocks containing h.case.
% local
% -spec xa_air_opt_l_sr_high(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_sr_high(Insts, I, N, Valtbl, Blocks, Tag0M, Ci64M, Cb1M, NotB1M, DefM, Subst, Ext1, TmpId, Acc, Chg, AccKeep, NchgKeep, D0, Dsts, Op, Opstr, C2, Args, Facts, Isrc, Attrs, Ins, SubChg, Fit61M, AllocM, Fstore1) ->
    case ((C2 =:= 99) andalso (Opstr =:= "h.const") andalso (is_list(Args) andalso Args =/= [])) of
        true -> A0 = al_nth(0, Args),
        Atag = xa_air_v_op_tag(A0),
        case ((Atag =:= 'imm-i') andalso al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(A0)))) of
            true -> Nval = xa_air_v_op_arg1(A0),
            Nfacts = xa_air_opt_facts_add(Facts, "fix"),
            Fchg = (not (Nfacts =:= Facts)),
            Nins = case al_truthy(Fchg) of
                true -> xa_air_mk_inst(Dsts, Op, Args, Nfacts, Isrc, Attrs);
                false -> Ins
            end,
            Ndef = al_put(DefM, D0, ['const-fix', Nval]),
            xa_air_opt_l_sr_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Blocks,
                Tag0M,
                Ci64M,
                Cb1M,
                NotB1M,
                Ndef,
                Subst,
                Ext1,
                TmpId,
                xa_air_opt_l_sr_acc(
                    Insts,
                    I,
                    Nins,
                    Acc,
                    Chg,
                    case SubChg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Fchg end
                ),
                case NchgKeep of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Fchg end
            );
            false -> case (Atag =:= 'imm-nil') of
                true -> Ndef_1 = al_put(DefM, D0, ['const-nil']),
                xa_air_opt_l_sr_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    Valtbl,
                    Blocks,
                    Tag0M,
                    Ci64M,
                    Cb1M,
                    NotB1M,
                    Ndef_1,
                    Subst,
                    Ext1,
                    TmpId,
                    AccKeep,
                    NchgKeep
                );
                false -> case ((Atag =:= 'imm-t') orelse
                    (Atag =:= 'imm-sym') orelse
                    (Atag =:= 'imm-i') orelse
                    (Atag =:= 'imm-f') orelse
                    (Atag =:= 'imm-str') orelse
                    (Atag =:= 'imm-data')) of
                    true -> Ndef_2 = al_put(DefM, D0, ['const-non-nil']),
                    xa_air_opt_l_sr_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Valtbl,
                        Blocks,
                        Tag0M,
                        Ci64M,
                        Cb1M,
                        NotB1M,
                        Ndef_2,
                        Subst,
                        Ext1,
                        TmpId,
                        AccKeep,
                        NchgKeep
                    );
                    false -> xa_air_opt_l_sr_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Valtbl,
                        Blocks,
                        Tag0M,
                        Ci64M,
                        Cb1M,
                        NotB1M,
                        DefM,
                        Subst,
                        Ext1,
                        TmpId,
                        AccKeep,
                        NchgKeep
                    )
                end
            end
        end;
        false -> case ((C2 =:= 99) andalso (Opstr =:= "h.case")) of
            true -> xa_air_opt_l_sr_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Blocks,
                Tag0M,
                Ci64M,
                Cb1M,
                NotB1M,
                DefM,
                Subst,
                [
                    Fit61M,
                    al_put(case (AllocM =:= nil orelse AllocM =:= []) of
                        true -> #{};
                        false -> AllocM
                    end, "__hcase__", true),
                    Fstore1
                ],
                TmpId,
                AccKeep,
                NchgKeep
            );
            false -> xa_air_opt_l_sr_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Blocks,
                Tag0M,
                Ci64M,
                Cb1M,
                NotB1M,
                DefM,
                Subst,
                Ext1,
                TmpId,
                AccKeep,
                NchgKeep
            )
        end
    end.

%% Folds fixnum and nil bit patterns and records facts for remaining l.val.bits.
% local
% -spec xa_air_opt_l_sr_val_bits(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_sr_val_bits(Insts, I, N, Valtbl, Blocks, Tag0M, Ci64M, Cb1M, NotB1M, DefM, Subst, Ext1, TmpId, Acc, Chg, AccKeep, NchgKeep, D0, Dsts, Args, Facts, Isrc, Attrs, Ins, Fit61M, AllocM, Fstore1) ->
    A0 = al_nth(0, Args),
    A0IsVar = (xa_air_v_op_tag(A0) =:= var),
    D = case al_truthy(A0IsVar) of
        true -> maps:get(xa_air_v_op_arg1(A0), DefM, nil);
        false -> nil
    end,
    case ((not (D =:= nil orelse D =:= [])) andalso (al_car(D) =:= 'fix-word')) of
        true -> WOp = al_nth(1, D),
        HasT0Attr = case al_pairp(al_cdr(al_cdr(D))) of true -> al_nth(2, D); false -> nil end,
        case (al_truthy(xa_air_opt_l_op_tag0_p(WOp, Tag0M)) orelse al_truthy(HasT0Attr)) of
            true ->
                Cr = xa_air_opt_l_copy_to_op(D0, WOp, "i64", Valtbl, Tag0M, Ci64M, DefM, Fit61M, Subst),
                Next = [al_nth(4, Cr), AllocM, Fstore1],
                xa_air_opt_l_sr_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    Valtbl,
                    Blocks,
                    al_nth(1, Cr),
                    al_nth(2, Cr),
                    Cb1M,
                    NotB1M,
                    al_nth(3, Cr),
                    al_nth(0, Cr),
                    Next,
                    TmpId,
                    xa_air_opt_l_sr_acc(Insts, I, Ins, Acc, Chg, true),
                    true
                );
            false ->
                xa_air_opt_l_sr_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    Valtbl,
                    Blocks,
                    al_put(Tag0M, D0, true),
                    Ci64M,
                    Cb1M,
                    NotB1M,
                    al_put(DefM, D0, ['val-bits', A0]),
                    Subst,
                    Ext1,
                    TmpId,
                    AccKeep,
                    NchgKeep
                )
        end;
        false -> case ((not (D =:= nil orelse D =:= [])) andalso
            (al_car(D) =:= 'select-val') andalso
            (Attrs =:= nil orelse Attrs =:= []) andalso
            (not al_null(xa_air_opt_l_fixword_tag0(al_nth(2, D), DefM, Tag0M))) andalso
            (not al_null(xa_air_opt_l_fixword_tag0(al_nth(3, D), DefM, Tag0M)))) of
            true -> COp = al_nth(1, D),
            Wa = xa_air_opt_l_fixword_tag0(al_nth(2, D), DefM, Tag0M),
            Wb = xa_air_opt_l_fixword_tag0(al_nth(3, D), DefM, Tag0M),
            Nins = xa_air_mk_inst(Dsts, "l.select", [COp, Wa, Wb], Facts, Isrc, nil),
            Ndef = al_put(DefM, D0, ['select-i64', COp, Wa, Wb]),
            xa_air_opt_l_sr_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Blocks,
                al_put(Tag0M, D0, true),
                Ci64M,
                Cb1M,
                NotB1M,
                Ndef,
                Subst,
                Ext1,
                TmpId,
                xa_air_opt_l_sr_acc(Insts, I, Nins, Acc, Chg, true),
                true
            );
            false -> case ((not (D =:= nil orelse D =:= [])) andalso
                (al_car(D) =:= 'select-val') andalso
                (Attrs =:= nil orelse Attrs =:= []) andalso
                al_truthy(xa_air_opt_l_diff_blk_p(al_nth(2, D), D0, Valtbl)) andalso
                al_truthy(xa_air_opt_l_diff_blk_p(al_nth(3, D), D0, Valtbl))) of
                true -> COp_1 = al_nth(1, D),
                Sa = al_nth(2, D),
                Sb = al_nth(3, D),
                Tr1 = xa_air_opt_fresh_var("_sr_vb_", TmpId, Valtbl),
                T1 = al_car(Tr1),
                Tr2 = xa_air_opt_fresh_var("_sr_vb_", al_cdr(Tr1), Valtbl),
                T2 = al_car(Tr2),
                I1 = xa_air_mk_inst([[T1, "i64"]], "l.val.bits", [Sa], nil, Isrc, nil),
                I2 = xa_air_mk_inst([[T2, "i64"]], "l.val.bits", [Sb], nil, Isrc, nil),
                I3 = xa_air_mk_inst(Dsts, "l.select", [COp_1, [var, T1], [var, T2]], Facts, Isrc, nil),
                Acc0 = case al_truthy(Chg) of
                    true -> Acc;
                    false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                end,
                Nacc = [I3 | [I2 | al_cons(I1, Acc0)]],
                IsFix = case xa_air_opt_l_val_has_fix_p(A0, Valtbl, Blocks) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case al_truthy(xa_air_opt_l_val_has_fix_p(Sa, Valtbl, Blocks)) of
                            true ->
                                xa_air_opt_l_val_has_fix_p(Sb, Valtbl, Blocks);
                            false -> nil
                        end
                end,
                Ntag0 = case al_truthy(IsFix) of
                    true -> al_put(Tag0M, D0, true);
                    false -> Tag0M
                end,
                Ndef_1 = al_put(al_put(al_put(DefM, T1, ['val-bits', Sa]), T2, ['val-bits', Sb]), D0, ['select-i64', COp_1, [var, T1], [var, T2]]),
                xa_air_opt_l_sr_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    Valtbl,
                    Blocks,
                    Ntag0,
                    Ci64M,
                    Cb1M,
                    NotB1M,
                    Ndef_1,
                    Subst,
                    Ext1,
                    al_cdr(Tr2),
                    Nacc,
                    true
                );
                false -> case (((not (D =:= nil orelse D =:= [])) andalso (al_car(D) =:= 'const-fix')) orelse
                    (not al_null(xa_air_opt_l_hconst_fix(A0, Valtbl, Blocks)))) of
                    true -> Kv = case ((not (D =:= nil orelse D =:= [])) andalso (al_car(D) =:= 'const-fix')) of
                        true -> al_nth(1, D);
                        false -> xa_air_opt_l_hconst_fix(A0, Valtbl, Blocks)
                    end,
                    W = (Kv * 8),
                    Nins_1 = xa_air_mk_inst(Dsts, "l.add", [['imm-i', W], ['imm-i', 0]], Facts, Isrc, Attrs),
                    Nsubst = al_put(Subst, D0, ['imm-i', W]),
                    Nci64 = al_put(Ci64M, D0, W),
                    Ntag0_1 = al_put(Tag0M, D0, true),
                    Nfit = case al_truthy(xa_air_l_fixnum_fits(W)) of
                        true -> al_put(Fit61M, D0, true);
                        false -> Fit61M
                    end,
                    xa_air_opt_l_sr_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Valtbl,
                        Blocks,
                        Ntag0_1,
                        Nci64,
                        Cb1M,
                        NotB1M,
                        DefM,
                        Nsubst,
                        [Nfit, AllocM, Fstore1],
                        TmpId,
                        xa_air_opt_l_sr_acc(Insts, I, Nins_1, Acc, Chg, true),
                        true
                    );
                    false -> case ((xa_air_v_op_tag(A0) =:= 'imm-nil') orelse
                        ((not (D =:= nil orelse D =:= [])) andalso (al_car(D) =:= 'const-nil'))) of
                        true -> Nins_2 = xa_air_mk_inst(Dsts, "l.add", [['imm-i', 7], ['imm-i', 0]], Facts, Isrc, Attrs),
                        Nsubst_1 = al_put(Subst, D0, ['imm-i', 7]),
                        Nci64_1 = al_put(Ci64M, D0, 7),
                        Nfit_1 = al_put(Fit61M, D0, true),
                        xa_air_opt_l_sr_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Valtbl,
                            Blocks,
                            Tag0M,
                            Nci64_1,
                            Cb1M,
                            NotB1M,
                            DefM,
                            Nsubst_1,
                            [Nfit_1, AllocM, Fstore1],
                            TmpId,
                            xa_air_opt_l_sr_acc(Insts, I, Nins_2, Acc, Chg, true),
                            true
                        );
                        false -> case al_truthy(xa_air_opt_l_val_has_fix_p(A0, Valtbl, Blocks)) of
                            true -> Rk = case al_truthy(A0IsVar) of
                                true -> xa_air_opt_l_range_singleton(xa_air_v_val_facts(xa_air_v_op_arg1(A0), Valtbl));
                                false -> nil
                            end,
                            case (not (Rk =:= nil orelse Rk =:= [])) of
                                true ->
                                    W_1 = (Rk * 8),
                                    Nins_3 = xa_air_mk_inst(Dsts, "l.add", [['imm-i', W_1], ['imm-i', 0]], Facts, Isrc, Attrs),
                                    Nsubst_2 = al_put(Subst, D0, ['imm-i', W_1]),
                                    Nci64_2 = al_put(Ci64M, D0, W_1),
                                    Ntag0_2 = al_put(Tag0M, D0, true),
                                    Nfit_2 = case al_truthy(xa_air_l_fixnum_fits(W_1)) of
                                        true -> al_put(Fit61M, D0, true);
                                        false -> Fit61M
                                    end,
                                    xa_air_opt_l_sr_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        Valtbl,
                                        Blocks,
                                        Ntag0_2,
                                        Nci64_2,
                                        Cb1M,
                                        NotB1M,
                                        DefM,
                                        Nsubst_2,
                                        [Nfit_2, AllocM, Fstore1],
                                        TmpId,
                                        xa_air_opt_l_sr_acc(Insts, I, Nins_3, Acc, Chg, true),
                                        true
                                    );
                                false ->
                                    Ntag0_3 = al_put(Tag0M, D0, true),
                                    Ndef_2 = al_put(DefM, D0, ['val-bits', A0]),
                                    xa_air_opt_l_sr_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        Valtbl,
                                        Blocks,
                                        Ntag0_3,
                                        Ci64M,
                                        Cb1M,
                                        NotB1M,
                                        Ndef_2,
                                        Subst,
                                        Ext1,
                                        TmpId,
                                        AccKeep,
                                        NchgKeep
                                    )
                            end;
                            false -> Ndef_3 = al_put(DefM, D0, ['val-bits', A0]),
                            xa_air_opt_l_sr_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Valtbl,
                                Blocks,
                                Tag0M,
                                Ci64M,
                                Cb1M,
                                NotB1M,
                                Ndef_3,
                                Subst,
                                Ext1,
                                TmpId,
                                AccKeep,
                                NchgKeep
                            )
                        end
                    end
                end
            end
        end
    end.

%% Cancels a proven fixnum bit round-trip or records the l.fix.word definition.
% local
% -spec xa_air_opt_l_sr_fix_word(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_sr_fix_word(Insts, I, N, Valtbl, Blocks, Tag0M, Ci64M, Cb1M, NotB1M, DefM, Subst, Ext1, TmpId, Acc, Chg, AccKeep, NchgKeep, D0, Dsts, Op, Args, Facts, Isrc, Attrs, Ins, SubChg, Fit61M) ->
    A0 = al_nth(0, Args),
    A0IsVar = (xa_air_v_op_tag(A0) =:= var),
    D = case al_truthy(A0IsVar) of
        true -> maps:get(xa_air_v_op_arg1(A0), DefM, nil);
        false -> nil
    end,
    case ((not (D =:= nil orelse D =:= [])) andalso
        (al_car(D) =:= 'val-bits') andalso
        al_truthy(xa_air_opt_l_val_has_fix_p(al_nth(1, D), Valtbl, Blocks))) of
        true -> XOp = al_nth(1, D),
        Cr = xa_air_opt_l_copy_to_op(D0, XOp, "val", Valtbl, Tag0M, Ci64M, DefM, Fit61M, Subst),
        xa_air_opt_l_sr_insts(
            Insts,
            al_wrap((I + 1)),
            N,
            Valtbl,
            Blocks,
            al_nth(1, Cr),
            al_nth(2, Cr),
            Cb1M,
            NotB1M,
            al_nth(3, Cr),
            al_nth(0, Cr),
            Ext1,
            TmpId,
            xa_air_opt_l_sr_acc(Insts, I, Ins, Acc, Chg, true),
            true
        );
        false -> case al_truthy(xa_air_opt_l_op_tag0_p(A0, Tag0M)) of
            true -> HasT0 = xa_air_opt_tags_has_p(Attrs, "tag0"),
            Nattrs = case al_truthy(HasT0) of
                true -> Attrs;
                false -> xa_air_opt_attrs_set(Attrs, "tag0", true)
            end,
            Nins = case al_truthy(HasT0) of
                true -> Ins;
                false -> xa_air_mk_inst(Dsts, Op, Args, Facts, Isrc, Nattrs)
            end,
            Ndef = al_put(DefM, D0, ['fix-word', A0, true]),
            xa_air_opt_l_sr_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Blocks,
                Tag0M,
                Ci64M,
                Cb1M,
                NotB1M,
                Ndef,
                Subst,
                Ext1,
                TmpId,
                xa_air_opt_l_sr_acc(
                    Insts,
                    I,
                    Nins,
                    Acc,
                    Chg,
                    case SubChg of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (not al_truthy(HasT0))
                    end
                ),
                case NchgKeep of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        (not al_truthy(HasT0))
                end
            );
            false -> Ndef_1 = al_put(DefM, D0, ['fix-word', A0, xa_air_opt_kd_attr_true_p(Attrs, "tag0")]),
            xa_air_opt_l_sr_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Blocks,
                Tag0M,
                Ci64M,
                Cb1M,
                NotB1M,
                Ndef_1,
                Subst,
                Ext1,
                TmpId,
                AccKeep,
                NchgKeep
            )
        end
    end.

%% Forwards a tracked f64 box store to a matching load when available.
% local
% -spec xa_air_opt_l_sr_f64_load(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_sr_f64_load(Insts, I, N, Valtbl, Blocks, Tag0M, Ci64M, Cb1M, NotB1M, DefM, Subst, Ext1, TmpId, Acc, Chg, AccKeep, NchgKeep, D0, Args, Ins, Fit61M, Fstore1) ->
    Fwd = xa_air_opt_l_match_f64_load(Args, Valtbl, DefM, Fstore1),
    case (Fwd =:= nil orelse Fwd =:= []) of
        true ->
            xa_air_opt_l_sr_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Blocks,
                Tag0M,
                Ci64M,
                Cb1M,
                NotB1M,
                DefM,
                Subst,
                Ext1,
                TmpId,
                AccKeep,
                NchgKeep
            );
        false ->
            Cr = xa_air_opt_l_copy_to_op(D0, Fwd, "f64", Valtbl, Tag0M, Ci64M, DefM, Fit61M, Subst),
            xa_air_opt_l_sr_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Blocks,
                al_nth(1, Cr),
                al_nth(2, Cr),
                Cb1M,
                NotB1M,
                al_nth(3, Cr),
                al_nth(0, Cr),
                Ext1,
                TmpId,
                xa_air_opt_l_sr_acc(Insts, I, Ins, Acc, Chg, true),
                true
            )
    end.

%% Folds or lowers unsigned division and remainder by supported positive constants.
% local
% -spec xa_air_opt_l_sr_unsigned_divrem(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_sr_unsigned_divrem(Insts, I, N, Valtbl, Blocks, Tag0M, Ci64M, Cb1M, NotB1M, DefM, Subst, Ext1, TmpId, Acc, Chg, AccKeep, NchgKeep, D0, Dsts, Opstr, Args, Facts, Isrc, Attrs, Fit61M, AllocM, Fstore1) ->
    A0 = al_nth(0, Args),
    A1 = al_nth(1, Args),
    Ca = xa_air_opt_l_op_const_i64(A0, Ci64M),
    Cb = xa_air_opt_l_op_const_i64(A1, Ci64M),
    D = case (Cb =:= nil orelse Cb =:= []) of
        true -> nil;
        false -> al_cdr(Cb)
    end,
    DOk = ((not (D =:= nil orelse D =:= [])) andalso
        is_number(D) andalso
        (not is_float(D)) andalso
        (D > 0) andalso
        (D < 18446744073709551616)),
    IsRem = (Opstr =:= "l.urem"),
    case (Opstr =:= "l.umulh") of
        true -> xa_word_l_sr_umulh_step(
            Insts,
            I,
            N,
            Valtbl,
            Blocks,
            Tag0M,
            Ci64M,
            Cb1M,
            NotB1M,
            DefM,
            Subst,
            Ext1,
            TmpId,
            Acc,
            Chg,
            AccKeep,
            NchgKeep,
            D0,
            Dsts,
            A0,
            A1,
            Ca,
            Cb,
            Facts,
            Isrc,
            Attrs,
            Fit61M,
            AllocM,
            Fstore1
        );
        false -> case (not al_truthy(DOk)) of
            true -> xa_air_opt_l_sr_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Blocks,
                Tag0M,
                Ci64M,
                Cb1M,
                NotB1M,
                DefM,
                Subst,
                Ext1,
                TmpId,
                AccKeep,
                NchgKeep
            );
            false -> case ((not (Ca =:= nil orelse Ca =:= [])) andalso
                is_number(al_cdr(Ca)) andalso
                (not is_float(al_cdr(Ca))) andalso
                (xa_air_opt_u64_wrap(al_cdr(Ca)) >= 0) andalso
                (xa_air_opt_u64_wrap(al_cdr(Ca)) < 18446744073709551616)) of
                true -> Ua = xa_air_opt_u64_wrap(al_cdr(Ca)),
                Urv = case al_truthy(IsRem) of
                    true -> al_mod(Ua, D);
                    false -> al_div(Ua, D)
                end,
                Rv = xa_air_opt_i64_wrap(Urv),
                Nins = xa_air_mk_inst(Dsts, "l.add", [['imm-i', Rv], ['imm-i', 0]], Facts, Isrc, Attrs),
                Nsubst = al_put(Subst, D0, ['imm-i', Rv]),
                Nci64 = al_put(Ci64M, D0, Rv),
                Ntag0 = case (al_mod(Rv, 8) == 0) of
                    true -> al_put(Tag0M, D0, true);
                    false -> Tag0M
                end,
                Nfit = case al_truthy(xa_air_l_fixnum_fits(Rv)) of
                    true -> al_put(Fit61M, D0, true);
                    false -> Fit61M
                end,
                xa_air_opt_l_sr_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    Valtbl,
                    Blocks,
                    Ntag0,
                    Nci64,
                    Cb1M,
                    NotB1M,
                    DefM,
                    Nsubst,
                    [Nfit, AllocM, Fstore1],
                    TmpId,
                    xa_air_opt_l_sr_acc(Insts, I, Nins, Acc, Chg, true),
                    true
                );
                false -> case (D == 1) of
                    true -> case al_truthy(IsRem) of
                        true ->
                            Nins_1 = xa_air_mk_inst(Dsts, "l.add", [['imm-i', 0], ['imm-i', 0]], Facts, Isrc, Attrs),
                            Nsubst_1 = al_put(Subst, D0, ['imm-i', 0]),
                            Nci64_1 = al_put(Ci64M, D0, 0),
                            Ntag0_1 = al_put(Tag0M, D0, true),
                            Nfit_1 = al_put(Fit61M, D0, true),
                            xa_air_opt_l_sr_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Valtbl,
                                Blocks,
                                Ntag0_1,
                                Nci64_1,
                                Cb1M,
                                NotB1M,
                                DefM,
                                Nsubst_1,
                                [Nfit_1, AllocM, Fstore1],
                                TmpId,
                                xa_air_opt_l_sr_acc(Insts, I, Nins_1, Acc, Chg, true),
                                true
                            );
                        false ->
                            Nins_2 = xa_air_mk_inst(Dsts, "l.add", [A0, ['imm-i', 0]], Facts, Isrc, Attrs),
                            Cr = xa_air_opt_l_copy_to_op(D0, A0, "i64", Valtbl, Tag0M, Ci64M, DefM, Fit61M, Subst),
                            xa_air_opt_l_sr_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Valtbl,
                                Blocks,
                                al_nth(1, Cr),
                                al_nth(2, Cr),
                                Cb1M,
                                NotB1M,
                                al_nth(3, Cr),
                                al_nth(0, Cr),
                                [al_nth(4, Cr), AllocM, Fstore1],
                                TmpId,
                                xa_air_opt_l_sr_acc(Insts, I, Nins_2, Acc, Chg, true),
                                true
                            )
                    end;
                    false -> Acc0 = case al_truthy(Chg) of
                        true -> Acc;
                        false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                    end,
                    Sr = xa_air_opt_l_emit_udivrem_sr(IsRem, Dsts, A0, D, Facts, Isrc, Attrs, Valtbl, TmpId, Acc0),
                    xa_air_opt_l_sr_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Valtbl,
                        Blocks,
                        Tag0M,
                        Ci64M,
                        Cb1M,
                        NotB1M,
                        DefM,
                        Subst,
                        Ext1,
                        al_cdr(Sr),
                        al_car(Sr),
                        true
                    )
                end
            end
        end
    end.

%% Folds or lowers signed division and remainder by supported positive constants.
% local
% -spec xa_air_opt_l_sr_signed_divrem(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_sr_signed_divrem(Insts, I, N, Valtbl, Blocks, Tag0M, Ci64M, Cb1M, NotB1M, DefM, Subst, Ext1, TmpId, Acc, Chg, AccKeep, NchgKeep, D0, Dsts, Opstr, Args, Facts, Isrc, Attrs, Fit61M, AllocM, Fstore1) ->
    A0 = al_nth(0, Args),
    A1 = al_nth(1, Args),
    Ca = xa_air_opt_l_op_const_i64(A0, Ci64M),
    Cb = xa_air_opt_l_op_const_i64(A1, Ci64M),
    D = case (Cb =:= nil orelse Cb =:= []) of
        true -> nil;
        false -> xa_air_opt_i64_wrap(al_cdr(Cb))
    end,
    DOk = ((not (D =:= nil orelse D =:= [])) andalso
        is_number(D) andalso
        (not is_float(D)) andalso
        (D > 0) andalso
        (D < 9223372036854775808)),
    IsRem = (Opstr =:= "l.srem"),
    case (not al_truthy(DOk)) of
        true -> xa_air_opt_l_sr_insts(
            Insts,
            al_wrap((I + 1)),
            N,
            Valtbl,
            Blocks,
            Tag0M,
            Ci64M,
            Cb1M,
            NotB1M,
            DefM,
            Subst,
            Ext1,
            TmpId,
            AccKeep,
            NchgKeep
        );
        false -> case ((not (Ca =:= nil orelse Ca =:= [])) andalso
            is_number(al_cdr(Ca)) andalso
            (not is_float(al_cdr(Ca)))) of
            true -> Sa = xa_air_opt_i64_wrap(al_cdr(Ca)),
            Rv = case al_truthy(IsRem) of
                true -> xa_air_opt_trunc_srem(Sa, D);
                false -> xa_air_opt_trunc_sdiv(Sa, D)
            end,
            Nins = xa_air_mk_inst(Dsts, "l.add", [['imm-i', Rv], ['imm-i', 0]], Facts, Isrc, Attrs),
            Nsubst = al_put(Subst, D0, ['imm-i', Rv]),
            Nci64 = al_put(Ci64M, D0, Rv),
            Ntag0 = case (al_mod(Rv, 8) == 0) of
                true -> al_put(Tag0M, D0, true);
                false -> Tag0M
            end,
            Nfit = case al_truthy(xa_air_l_fixnum_fits(Rv)) of
                true -> al_put(Fit61M, D0, true);
                false -> Fit61M
            end,
            xa_air_opt_l_sr_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Blocks,
                Ntag0,
                Nci64,
                Cb1M,
                NotB1M,
                DefM,
                Nsubst,
                [Nfit, AllocM, Fstore1],
                TmpId,
                xa_air_opt_l_sr_acc(Insts, I, Nins, Acc, Chg, true),
                true
            );
            false -> case (D == 1) of
                true -> case al_truthy(IsRem) of
                    true ->
                        Nins_1 = xa_air_mk_inst(Dsts, "l.add", [['imm-i', 0], ['imm-i', 0]], Facts, Isrc, Attrs),
                        Nsubst_1 = al_put(Subst, D0, ['imm-i', 0]),
                        Nci64_1 = al_put(Ci64M, D0, 0),
                        Ntag0_1 = al_put(Tag0M, D0, true),
                        Nfit_1 = al_put(Fit61M, D0, true),
                        xa_air_opt_l_sr_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Valtbl,
                            Blocks,
                            Ntag0_1,
                            Nci64_1,
                            Cb1M,
                            NotB1M,
                            DefM,
                            Nsubst_1,
                            [Nfit_1, AllocM, Fstore1],
                            TmpId,
                            xa_air_opt_l_sr_acc(Insts, I, Nins_1, Acc, Chg, true),
                            true
                        );
                    false ->
                        Nins_2 = xa_air_mk_inst(Dsts, "l.add", [A0, ['imm-i', 0]], Facts, Isrc, Attrs),
                        Cr = xa_air_opt_l_copy_to_op(D0, A0, "i64", Valtbl, Tag0M, Ci64M, DefM, Fit61M, Subst),
                        xa_air_opt_l_sr_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Valtbl,
                            Blocks,
                            al_nth(1, Cr),
                            al_nth(2, Cr),
                            Cb1M,
                            NotB1M,
                            al_nth(3, Cr),
                            al_nth(0, Cr),
                            [al_nth(4, Cr), AllocM, Fstore1],
                            TmpId,
                            xa_air_opt_l_sr_acc(Insts, I, Nins_2, Acc, Chg, true),
                            true
                        )
                end;
                false -> Acc0 = case al_truthy(Chg) of
                    true -> Acc;
                    false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                end,
                Sr = xa_air_opt_l_emit_sdivrem_sr(IsRem, Dsts, A0, D, Facts, Isrc, Attrs, Valtbl, TmpId, Acc0),
                xa_air_opt_l_sr_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    Valtbl,
                    Blocks,
                    Tag0M,
                    Ci64M,
                    Cb1M,
                    NotB1M,
                    DefM,
                    Subst,
                    Ext1,
                    al_cdr(Sr),
                    al_car(Sr),
                    true
                )
            end
        end
    end.

%% Tracks tag0, defining operations, and fit61 on binops left unchanged.
% local
% -spec xa_air_opt_l_sr_binop_facts(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_sr_binop_facts(Insts, I, N, Valtbl, Blocks, Tag0M, Ci64M, Cb1M, NotB1M, DefM, Subst, Ext1, TmpId, AccKeep, NchgKeep, D0, Opstr, Fit61M, AllocM, Fstore1, A0, A1, Ca, Cb) ->
    IsT0 = case (Opstr =:= "l.shl") of
        true -> case case (not (Cb =:= nil orelse Cb =:= [])) of
            true ->
                case al_truthy(xa_air_l_fixnum_fits(al_cdr(Cb))) of
                    true ->
                        ((al_cdr(Cb) band 63) >= 3);
                    false -> nil
                end;
            false -> nil
        end of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                xa_air_opt_l_op_tag0_p(A0, Tag0M)
        end;
        false -> case ((Opstr =:= "l.mul") orelse (Opstr =:= "l.and")) of
            true -> case xa_air_opt_l_op_tag0_p(A0, Tag0M) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_air_opt_l_op_tag0_p(A1, Tag0M) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            (((not (Ca =:= nil orelse Ca =:= [])) andalso (al_mod(al_cdr(Ca), 8) == 0)) orelse
                                ((not (Cb =:= nil orelse Cb =:= [])) andalso (al_mod(al_cdr(Cb), 8) == 0)))
                    end
            end;
            false -> case ((Opstr =:= "l.add") orelse
                (Opstr =:= "l.sub") orelse
                (Opstr =:= "l.or") orelse
                (Opstr =:= "l.xor")) of
                true -> case al_truthy(xa_air_opt_l_op_tag0_p(A0, Tag0M)) of
                    true ->
                        xa_air_opt_l_op_tag0_p(A1, Tag0M);
                    false -> nil
                end;
                false -> nil
            end
        end
    end,
    Ntag0 = case al_truthy(IsT0) of
        true -> al_put(Tag0M, D0, true);
        false -> Tag0M
    end,
    Ndef = case ((Opstr =:= "l.shl") andalso
        (not (Cb =:= nil orelse Cb =:= [])) andalso
        al_truthy(xa_air_l_fixnum_fits(al_cdr(Cb)))) of
        true -> Sh = (al_cdr(Cb) band 63),
        case (Sh =:= 3) of
            true -> al_put(al_put(DefM, D0, [shl, A0, Sh]), "!s3!", true);
            false -> al_put(DefM, D0, [shl, A0, Sh])
        end;
        false -> case ((Opstr =:= "l.and") andalso maps:is_key("!s3!", DefM)) of
            true -> As3 = xa_air_opt_l_match_and_shl3(A0, A1, Ca, Cb, DefM, Valtbl),
            case (As3 =:= nil orelse As3 =:= []) of
                true -> xa_air_opt_l_sr_record_bit_def(DefM, D0, Opstr, A0, A1, Ca, Cb, Valtbl);
                false -> al_put(DefM, D0, As3)
            end;
            false -> case ((Opstr =:= "l.add") andalso
                (xa_air_v_op_tag(A0) =:= var) andalso
                (not (Cb =:= nil orelse Cb =:= [])) andalso
                is_number(al_cdr(Cb)) andalso
                (not is_float(al_cdr(Cb))) andalso
                (al_str(xa_air_v_op_type(A0, Valtbl)) =:= "i64")) of
                true -> al_put(DefM, D0, ['add-imm', A0, al_cdr(Cb)]);
                false -> case ((Opstr =:= "l.add") andalso
                    (xa_air_v_op_tag(A1) =:= var) andalso
                    (not (Ca =:= nil orelse Ca =:= [])) andalso
                    is_number(al_cdr(Ca)) andalso
                    (not is_float(al_cdr(Ca))) andalso
                    (al_str(xa_air_v_op_type(A1, Valtbl)) =:= "i64")) of
                    true -> al_put(DefM, D0, ['add-imm', A1, al_cdr(Ca)]);
                    false -> case ((Opstr =:= "l.sub") andalso
                        (xa_air_v_op_tag(A0) =:= var) andalso
                        (not (Cb =:= nil orelse Cb =:= [])) andalso
                        is_number(al_cdr(Cb)) andalso
                        (not is_float(al_cdr(Cb))) andalso
                        (al_str(xa_air_v_op_type(A0, Valtbl)) =:= "i64")) of
                        true -> al_put(DefM, D0, ['add-imm', A0, (0 - al_cdr(Cb))]);
                        false -> xa_air_opt_l_sr_record_bit_def(DefM, D0, Opstr, A0, A1, Ca, Cb, Valtbl)
                    end
                end
            end
        end
    end,
    IsF61 = case (Opstr =:= "l.sar") of
        true -> case case (not (Cb =:= nil orelse Cb =:= [])) of
            true ->
                case al_truthy(xa_air_l_fixnum_fits(al_cdr(Cb))) of
                    true ->
                        ((al_cdr(Cb) band 63) >= 3);
                    false -> nil
                end;
            false -> nil
        end of
            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
            _ ->
                xa_air_opt_l_op_fit61_p(A0, Fit61M, Valtbl)
        end;
        false -> case (Opstr =:= "l.shr") of
            true -> case (not (Cb =:= nil orelse Cb =:= [])) of
                true ->
                    case al_truthy(xa_air_l_fixnum_fits(al_cdr(Cb))) of
                        true ->
                            ((al_cdr(Cb) band 63) >= 4);
                        false -> nil
                    end;
                false -> nil
            end;
            false -> case (Opstr =:= "l.and") of
                true -> case ((not (Ca =:= nil orelse Ca =:= [])) andalso
                    (al_cdr(Ca) >= 0) andalso
                    (al_cdr(Ca) =< 1152921504606846975)) of
                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                    _ ->
                        case ((not (Cb =:= nil orelse Cb =:= [])) andalso
                            (al_cdr(Cb) >= 0) andalso
                            (al_cdr(Cb) =< 1152921504606846975)) of
                            AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                            _ ->
                                case al_truthy(xa_air_opt_l_op_fit61_p(A0, Fit61M, Valtbl)) of
                                    true ->
                                        xa_air_opt_l_op_fit61_p(A1, Fit61M, Valtbl);
                                    false -> nil
                                end
                        end
                end;
                false -> case ((Opstr =:= "l.or") orelse (Opstr =:= "l.xor")) of
                    true -> case al_truthy(xa_air_opt_l_op_fit61_p(A0, Fit61M, Valtbl)) of
                        true ->
                            xa_air_opt_l_op_fit61_p(A1, Fit61M, Valtbl);
                        false -> nil
                    end;
                    false -> nil
                end
            end
        end
    end,
    Nfit = case al_truthy(IsF61) of
        true -> al_put(Fit61M, D0, true);
        false -> Fit61M
    end,
    Next = case (Nfit =:= Fit61M) of
        true -> Ext1;
        false -> [Nfit, AllocM, Fstore1]
    end,
    xa_air_opt_l_sr_insts(
        Insts,
        al_wrap((I + 1)),
        N,
        Valtbl,
        Blocks,
        Ntag0,
        Ci64M,
        Cb1M,
        NotB1M,
        Ndef,
        Subst,
        Next,
        TmpId,
        AccKeep,
        NchgKeep
    ).

%% Applies tag and shift rewrites before falling back to binop fact tracking.
% local
% -spec xa_air_opt_l_sr_binop_bits(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_sr_binop_bits(Insts, I, N, Valtbl, Blocks, Tag0M, Ci64M, Cb1M, NotB1M, DefM, Subst, Ext1, TmpId, Acc, Chg, AccKeep, NchgKeep, D0, Dsts, Opstr, Facts, Isrc, Attrs, Ins, Fit61M, AllocM, Fstore1, A0, A1, Ca, Cb) ->
    case ((Opstr =:= "l.and") andalso
        (((not (Cb =:= nil orelse Cb =:= [])) andalso
                (al_cdr(Cb) == 7) andalso
                (not al_null(xa_air_opt_l_match_tag_valbits(A0, DefM)))) orelse
            ((not (Ca =:= nil orelse Ca =:= [])) andalso
                (al_cdr(Ca) == 7) andalso
                (not al_null(xa_air_opt_l_match_tag_valbits(A1, DefM)))))) of
        true -> Tv = case ((not (Cb =:= nil orelse Cb =:= [])) andalso (al_cdr(Cb) == 7)) of
            true -> xa_air_opt_l_match_tag_valbits(A0, DefM);
            false -> xa_air_opt_l_match_tag_valbits(A1, DefM)
        end,
        Rv = al_cdr(Tv),
        Nins = xa_air_mk_inst(Dsts, "l.add", [['imm-i', Rv], ['imm-i', 0]], Facts, Isrc, Attrs),
        Nsubst = al_put(Subst, D0, ['imm-i', Rv]),
        Nci64 = al_put(Ci64M, D0, Rv),
        Nfit = al_put(Fit61M, D0, true),
        xa_air_opt_l_sr_insts(
            Insts,
            al_wrap((I + 1)),
            N,
            Valtbl,
            Blocks,
            Tag0M,
            Nci64,
            Cb1M,
            NotB1M,
            DefM,
            Nsubst,
            [Nfit, AllocM, Fstore1],
            TmpId,
            xa_air_opt_l_sr_acc(Insts, I, Nins, Acc, Chg, true),
            true
        );
        false -> case ((Opstr =:= "l.and") andalso
            (((not (Cb =:= nil orelse Cb =:= [])) andalso
                    (al_cdr(Cb) >= 0) andalso
                    (al_cdr(Cb) =< 7) andalso
                    al_truthy(xa_air_opt_l_op_tag0_p(A0, Tag0M))) orelse
                ((not (Ca =:= nil orelse Ca =:= [])) andalso
                    (al_cdr(Ca) >= 0) andalso
                    (al_cdr(Ca) =< 7) andalso
                    al_truthy(xa_air_opt_l_op_tag0_p(A1, Tag0M))))) of
            true -> Nins_1 = xa_air_mk_inst(Dsts, "l.add", [['imm-i', 0], ['imm-i', 0]], Facts, Isrc, Attrs),
            Nsubst_1 = al_put(Subst, D0, ['imm-i', 0]),
            Nci64_1 = al_put(Ci64M, D0, 0),
            Ntag0 = al_put(Tag0M, D0, true),
            Nfit_1 = al_put(Fit61M, D0, true),
            xa_air_opt_l_sr_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Blocks,
                Ntag0,
                Nci64_1,
                Cb1M,
                NotB1M,
                DefM,
                Nsubst_1,
                [Nfit_1, AllocM, Fstore1],
                TmpId,
                xa_air_opt_l_sr_acc(Insts, I, Nins_1, Acc, Chg, true),
                true
            );
            false -> case ((Opstr =:= "l.sar") andalso
                (not (Cb =:= nil orelse Cb =:= [])) andalso
                (al_cdr(Cb) == 3) andalso
                (xa_air_v_op_tag(A0) =:= var) andalso
                al_truthy(begin
                    Da0 = maps:get(xa_air_v_op_arg1(A0), DefM, nil),
                    case (not (Da0 =:= nil orelse Da0 =:= [])) of
                        true ->
                            case (al_car(Da0) =:= shl) of
                                true ->
                                    case (al_nth(2, Da0) == 3) of
                                        true ->
                                            xa_air_opt_l_op_fit61_p(al_nth(1, Da0), Fit61M, Valtbl);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
                end)) of
                true -> XOp = al_nth(1, maps:get(xa_air_v_op_arg1(A0), DefM, nil)),
                Cr = xa_air_opt_l_copy_to_op(D0, XOp, "i64", Valtbl, Tag0M, Ci64M, DefM, Fit61M, Subst),
                xa_air_opt_l_sr_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    Valtbl,
                    Blocks,
                    al_nth(1, Cr),
                    al_nth(2, Cr),
                    Cb1M,
                    NotB1M,
                    al_nth(3, Cr),
                    al_nth(0, Cr),
                    [al_nth(4, Cr), AllocM, Fstore1],
                    TmpId,
                    xa_air_opt_l_sr_acc(Insts, I, Ins, Acc, Chg, true),
                    true
                );
                false -> case ((Opstr =:= "l.sar") andalso
                    (not (Cb =:= nil orelse Cb =:= [])) andalso
                    (al_cdr(Cb) == 3) andalso
                    (not al_null(xa_air_opt_l_match_sar3_add_ext(A0, DefM, Valtbl, Blocks)))) of
                    true -> Mr = xa_air_opt_l_match_sar3_add_ext(A0, DefM, Valtbl, Blocks),
                    Nins_2 = xa_air_mk_inst(Dsts, "l.add", [al_car(Mr), ['imm-i', al_cdr(Mr)]], Facts, Isrc, Attrs),
                    xa_air_opt_l_sr_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Valtbl,
                        Blocks,
                        Tag0M,
                        Ci64M,
                        Cb1M,
                        NotB1M,
                        al_put(DefM, D0, ['add-imm', al_car(Mr), al_cdr(Mr)]),
                        Subst,
                        [al_put(Fit61M, D0, true), AllocM, Fstore1],
                        TmpId,
                        xa_air_opt_l_sr_acc(Insts, I, Nins_2, Acc, Chg, true),
                        true
                    );
                    false -> case ((Opstr =:= "l.sar") andalso
                        (not (Cb =:= nil orelse Cb =:= [])) andalso
                        (al_cdr(Cb) >= 1) andalso
                        (al_cdr(Cb) =< 63) andalso
                        (Attrs =:= nil orelse Attrs =:= []) andalso
                        (xa_air_v_op_tag(A0) =:= var) andalso
                        al_truthy(begin
                            Da0_1 = maps:get(xa_air_v_op_arg1(A0), DefM, nil),
                            case (is_list(Da0_1) andalso Da0_1 =/= []) of
                                true ->
                                    case (al_car(Da0_1) =:= 'select-i64') of
                                        true ->
                                            case al_truthy(xa_air_opt_l_sar_sel_arm_p(al_nth(2, Da0_1), D0, DefM, Valtbl)) of
                                                true ->
                                                    xa_air_opt_l_sar_sel_arm_p(al_nth(3, Da0_1), D0, DefM, Valtbl);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                        end)) of
                        true -> Da0_2 = maps:get(xa_air_v_op_arg1(A0), DefM, nil),
                        K = al_cdr(Cb),
                        COp = al_nth(1, Da0_2),
                        Sa = al_nth(2, Da0_2),
                        Sb = al_nth(3, Da0_2),
                        Tr1 = xa_air_opt_fresh_var("_sr_ss_", TmpId, Valtbl),
                        T1 = al_car(Tr1),
                        Tr2 = xa_air_opt_fresh_var("_sr_ss_", al_cdr(Tr1), Valtbl),
                        T2 = al_car(Tr2),
                        I1 = xa_air_mk_inst([[T1, "i64"]], "l.sar", [Sa, ['imm-i', K]], nil, Isrc, nil),
                        I2 = xa_air_mk_inst([[T2, "i64"]], "l.sar", [Sb, ['imm-i', K]], nil, Isrc, nil),
                        I3 = xa_air_mk_inst(Dsts, "l.select", [COp, [var, T1], [var, T2]], Facts, Isrc, nil),
                        Acc0 = case al_truthy(Chg) of
                            true -> Acc;
                            false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                        end,
                        Nacc = [I3 | [I2 | al_cons(I1, Acc0)]],
                        Nfit_2 = case (K >= 3) of
                            true -> al_put(al_put(al_put(Fit61M, T1, true), T2, true), D0, true);
                            false -> Fit61M
                        end,
                        Ndef = al_put(DefM, D0, ['select-i64', COp, [var, T1], [var, T2]]),
                        xa_air_opt_l_sr_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Valtbl,
                            Blocks,
                            Tag0M,
                            Ci64M,
                            Cb1M,
                            NotB1M,
                            Ndef,
                            Subst,
                            [Nfit_2, AllocM, Fstore1],
                            al_cdr(Tr2),
                            Nacc,
                            true
                        );
                        false -> case (not al_null(xa_air_opt_r2_match_mul_reassoc(Opstr, A0, A1, Ca, Cb, DefM, Attrs))) of
                            true -> xa_air_opt_r2_emit_mul_reassoc(
                                Insts,
                                I,
                                N,
                                Valtbl,
                                Blocks,
                                Tag0M,
                                Ci64M,
                                Cb1M,
                                NotB1M,
                                DefM,
                                Subst,
                                Ext1,
                                TmpId,
                                Acc,
                                Chg,
                                D0,
                                Dsts,
                                Facts,
                                Isrc,
                                Attrs,
                                Ins,
                                Fit61M,
                                AllocM,
                                Fstore1,
                                xa_air_opt_r2_match_mul_reassoc(Opstr, A0, A1, Ca, Cb, DefM, Attrs)
                            );
                            false -> case ((Opstr =:= "l.mul") andalso
                                (((not (Cb =:= nil orelse Cb =:= [])) andalso (xa_air_opt_r2_pow2_exp64(al_cdr(Cb)) >= 1)) orelse
                                    ((not (Ca =:= nil orelse Ca =:= [])) andalso (xa_air_opt_r2_pow2_exp64(al_cdr(Ca)) >= 1)))) of
                                true -> RightP = ((not (Cb =:= nil orelse Cb =:= [])) andalso (xa_air_opt_r2_pow2_exp64(al_cdr(Cb)) >= 1)),
                                XOp_1 = case al_truthy(RightP) of
                                    true -> A0;
                                    false -> A1
                                end,
                                K_1 = xa_air_opt_r2_pow2_exp64(
                                    case al_truthy(RightP) of
                                        true -> al_cdr(Cb);
                                        false -> al_cdr(Ca)
                                    end
                                ),
                                Nins_3 = xa_air_mk_inst(Dsts, "l.shl", [XOp_1, ['imm-i', K_1]], Facts, Isrc, Attrs),
                                IsT0 = case (K_1 >= 3) of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        xa_air_opt_l_op_tag0_p(XOp_1, Tag0M)
                                end,
                                Ntag0_1 = case al_truthy(IsT0) of
                                    true -> al_put(Tag0M, D0, true);
                                    false -> Tag0M
                                end,
                                Ndef_1 = begin
                                    D1 = al_put(DefM, D0, [shl, XOp_1, K_1]),
                                    case (K_1 =:= 3) of
                                        true -> al_put(D1, "!s3!", true);
                                        false -> D1
                                    end
                                end,
                                xa_air_opt_l_sr_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    Valtbl,
                                    Blocks,
                                    Ntag0_1,
                                    Ci64M,
                                    Cb1M,
                                    NotB1M,
                                    Ndef_1,
                                    Subst,
                                    Ext1,
                                    TmpId,
                                    xa_air_opt_l_sr_acc(Insts, I, Nins_3, Acc, Chg, true),
                                    true
                                );
                                false -> case (not al_null(xa_air_opt_l_match_mul_k(Opstr, A0, A1, Ca, Cb, DefM, Tag0M))) of
                                    true -> xa_air_opt_l_sr_mul_k(
                                        Insts,
                                        I,
                                        N,
                                        Valtbl,
                                        Blocks,
                                        Tag0M,
                                        Ci64M,
                                        Cb1M,
                                        NotB1M,
                                        xa_air_opt_r2_rec_mul_def(DefM, D0, Opstr, A0, A1, Ca, Cb, Valtbl),
                                        Subst,
                                        Ext1,
                                        TmpId,
                                        Acc,
                                        Chg,
                                        D0,
                                        Dsts,
                                        Facts,
                                        Isrc,
                                        Attrs,
                                        xa_air_opt_l_match_mul_k(Opstr, A0, A1, Ca, Cb, DefM, Tag0M)
                                    );
                                    false -> case (not al_null(xa_air_opt_l_match_bit_reassoc(Opstr, A0, A1, Ca, Cb, DefM, Tag0M))) of
                                        true -> Br = xa_air_opt_l_match_bit_reassoc(Opstr, A0, A1, Ca, Cb, DefM, Tag0M),
                                        Bk = al_car(Br),
                                        Bx = al_nth(1, Br),
                                        Bv = al_nth(2, Br),
                                        case (Bk =:= const) of
                                            true -> Nins_4 = xa_air_mk_inst(Dsts, "l.add", [['imm-i', Bv], ['imm-i', 0]], Facts, Isrc, Attrs),
                                            xa_air_opt_l_sr_insts(
                                                Insts,
                                                al_wrap((I + 1)),
                                                N,
                                                Valtbl,
                                                Blocks,
                                                case (al_mod(Bv, 8) == 0) of
                                                    true -> al_put(Tag0M, D0, true);
                                                    false -> Tag0M
                                                end,
                                                al_put(Ci64M, D0, Bv),
                                                Cb1M,
                                                NotB1M,
                                                DefM,
                                                al_put(Subst, D0, ['imm-i', Bv]),
                                                [
                                                    case al_truthy(xa_air_l_fixnum_fits(Bv)) of
                                                        true -> al_put(Fit61M, D0, true);
                                                        false -> Fit61M
                                                    end,
                                                    AllocM,
                                                    Fstore1
                                                ],
                                                TmpId,
                                                xa_air_opt_l_sr_acc(Insts, I, Nins_4, Acc, Chg, true),
                                                true
                                            );
                                            false -> case (Bk =:= copy) of
                                                true -> Cr_1 = xa_air_opt_l_copy_to_op(D0, Bx, "i64", Valtbl, Tag0M, Ci64M, DefM, Fit61M, Subst),
                                                xa_air_opt_l_sr_insts(
                                                    Insts,
                                                    al_wrap((I + 1)),
                                                    N,
                                                    Valtbl,
                                                    Blocks,
                                                    al_nth(1, Cr_1),
                                                    al_nth(2, Cr_1),
                                                    Cb1M,
                                                    NotB1M,
                                                    al_nth(3, Cr_1),
                                                    al_nth(0, Cr_1),
                                                    [al_nth(4, Cr_1), AllocM, Fstore1],
                                                    TmpId,
                                                    xa_air_opt_l_sr_acc(Insts, I, Ins, Acc, Chg, true),
                                                    true
                                                );
                                                false -> Nins_5 = xa_air_mk_inst(Dsts, Opstr, [Bx, ['imm-i', Bv]], Facts, Isrc, Attrs),
                                                Ndef_2 = xa_air_opt_l_sr_record_bit_def(DefM, D0, Opstr, Bx, ['imm-i', Bv], nil, al_cons(true, Bv), Valtbl),
                                                Nt0 = case (((Opstr =:= "l.shl") andalso (Bv >= 3)) orelse
                                                    ((Opstr =:= "l.and") andalso (al_mod(Bv, 8) == 0))) of
                                                    true -> al_put(Tag0M, D0, true);
                                                    false -> Tag0M
                                                end,
                                                xa_air_opt_l_sr_insts(
                                                    Insts,
                                                    al_wrap((I + 1)),
                                                    N,
                                                    Valtbl,
                                                    Blocks,
                                                    Nt0,
                                                    Ci64M,
                                                    Cb1M,
                                                    NotB1M,
                                                    Ndef_2,
                                                    Subst,
                                                    Ext1,
                                                    TmpId,
                                                    xa_air_opt_l_sr_acc(Insts, I, Nins_5, Acc, Chg, true),
                                                    true
                                                )
                                            end
                                        end;
                                        false -> case (not al_null(xa_air_opt_l_match_ctz_bit(Opstr, A0, A1, DefM, Valtbl))) of
                                            true -> Cm = xa_air_opt_l_match_ctz_bit(Opstr, A0, A1, DefM, Valtbl),
                                            WOp = al_cdr(Cm),
                                            Tr = xa_air_opt_fresh_var("_sr_bt_", TmpId, Valtbl),
                                            Tv_1 = al_car(Tr),
                                            I1_1 = xa_air_mk_inst(
                                                [[Tv_1, "i64"]],
                                                case (al_car(Cm) =:= 'set-low0') of
                                                    true -> "l.add";
                                                    false -> "l.sub"
                                                end,
                                                [WOp, ['imm-i', 1]],
                                                nil,
                                                Isrc,
                                                nil
                                            ),
                                            I2_1 = xa_air_mk_inst(Dsts, Opstr, [WOp, [var, Tv_1]], Facts, Isrc, Attrs),
                                            Acc0_1 = case al_truthy(Chg) of
                                                true -> Acc;
                                                false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                                            end,
                                            xa_air_opt_l_sr_insts(
                                                Insts,
                                                al_wrap((I + 1)),
                                                N,
                                                Valtbl,
                                                Blocks,
                                                Tag0M,
                                                Ci64M,
                                                Cb1M,
                                                NotB1M,
                                                DefM,
                                                Subst,
                                                Ext1,
                                                al_cdr(Tr),
                                                [I2_1 | al_cons(I1_1, Acc0_1)],
                                                true
                                            );
                                            false -> xa_air_opt_l_sr_binop_facts(
                                                Insts,
                                                I,
                                                N,
                                                Valtbl,
                                                Blocks,
                                                Tag0M,
                                                Ci64M,
                                                Cb1M,
                                                NotB1M,
                                                DefM,
                                                Subst,
                                                Ext1,
                                                TmpId,
                                                AccKeep,
                                                NchgKeep,
                                                D0,
                                                Opstr,
                                                Fit61M,
                                                AllocM,
                                                Fstore1,
                                                A0,
                                                A1,
                                                Ca,
                                                Cb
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
    end.

%% Folds raw integer binops and applies algebraic identities and reassociation first.
% local
% -spec xa_air_opt_l_sr_binop(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_sr_binop(Insts, I, N, Valtbl, Blocks, Tag0M, Ci64M, Cb1M, NotB1M, DefM, Subst, Ext1, TmpId, Acc, Chg, AccKeep, NchgKeep, D0, Dsts, Opstr, Args, Facts, Isrc, Attrs, Ins, Fit61M, AllocM, Fstore1) ->
    A0 = al_nth(0, Args),
    A1 = al_nth(1, Args),
    Ca = case al_truthy(xa_air_opt_r2_hoisted_op_p(A0)) of
        true -> nil;
        false -> xa_air_opt_l_op_const_i64_x(A0, Ci64M, Valtbl, Blocks)
    end,
    Cb = case al_truthy(xa_air_opt_r2_hoisted_op_p(A1)) of
        true -> nil;
        false -> xa_air_opt_l_op_const_i64_x(A1, Ci64M, Valtbl, Blocks)
    end,
    Cfold = case ((not (Ca =:= nil orelse Ca =:= [])) andalso
        (not (Cb =:= nil orelse Cb =:= [])) andalso
        (not al_truthy(xa_air_opt_r2_hoisted_var_p(D0)))) of
        true -> xa_air_opt_l_eval_bin(Opstr, al_cdr(Ca), al_cdr(Cb));
        false -> nil
    end,
    AddRe = case ((Cfold =:= nil orelse Cfold =:= []) andalso ((Opstr =:= "l.add") orelse (Opstr =:= "l.sub"))) of
        true -> xa_air_opt_l_match_add_imm(Opstr, A0, A1, Ca, Cb, DefM);
        false -> nil
    end,
    case (not (Cfold =:= nil orelse Cfold =:= [])) of
        true -> Rv = al_cdr(Cfold),
        Nins = xa_air_mk_inst(Dsts, "l.add", [['imm-i', Rv], ['imm-i', 0]], Facts, Isrc, Attrs),
        Nsubst = al_put(Subst, D0, ['imm-i', Rv]),
        Nci64 = al_put(Ci64M, D0, Rv),
        Ntag0 = case (al_mod(Rv, 8) == 0) of
            true -> al_put(Tag0M, D0, true);
            false -> Tag0M
        end,
        Nfit = case al_truthy(xa_air_l_fixnum_fits(Rv)) of
            true -> al_put(Fit61M, D0, true);
            false -> Fit61M
        end,
        xa_air_opt_l_sr_insts(
            Insts,
            al_wrap((I + 1)),
            N,
            Valtbl,
            Blocks,
            Ntag0,
            Nci64,
            Cb1M,
            NotB1M,
            DefM,
            Nsubst,
            [Nfit, AllocM, Fstore1],
            TmpId,
            xa_air_opt_l_sr_acc(Insts, I, Nins, Acc, Chg, true),
            true
        );
        false -> case (((Opstr =:= "l.mul") andalso
                (((not (Ca =:= nil orelse Ca =:= [])) andalso (al_cdr(Ca) == 0)) orelse
                    ((not (Cb =:= nil orelse Cb =:= [])) andalso (al_cdr(Cb) == 0)))) orelse
            ((Opstr =:= "l.and") andalso
                (((not (Ca =:= nil orelse Ca =:= [])) andalso (al_cdr(Ca) == 0)) orelse
                    ((not (Cb =:= nil orelse Cb =:= [])) andalso (al_cdr(Cb) == 0)))) orelse
            (((Opstr =:= "l.sub") orelse (Opstr =:= "l.xor")) andalso
                (xa_air_v_op_tag(A0) =:= var) andalso
                (xa_air_v_op_tag(A1) =:= var) andalso
                (xa_air_v_op_arg1(A0) =:= xa_air_v_op_arg1(A1)))) of
            true -> Nins_1 = xa_air_mk_inst(Dsts, "l.add", [['imm-i', 0], ['imm-i', 0]], Facts, Isrc, Attrs),
            Nsubst_1 = al_put(Subst, D0, ['imm-i', 0]),
            Nci64_1 = al_put(Ci64M, D0, 0),
            Ntag0_1 = al_put(Tag0M, D0, true),
            Nfit_1 = al_put(Fit61M, D0, true),
            xa_air_opt_l_sr_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Blocks,
                Ntag0_1,
                Nci64_1,
                Cb1M,
                NotB1M,
                DefM,
                Nsubst_1,
                [Nfit_1, AllocM, Fstore1],
                TmpId,
                xa_air_opt_l_sr_acc(Insts, I, Nins_1, Acc, Chg, true),
                true
            );
            false -> case ((((Opstr =:= "l.add") orelse
                        (Opstr =:= "l.sub") orelse
                        (Opstr =:= "l.or") orelse
                        (Opstr =:= "l.xor")) andalso
                    (not (Cb =:= nil orelse Cb =:= [])) andalso
                    (al_cdr(Cb) == 0)) orelse
                (((Opstr =:= "l.shl") orelse (Opstr =:= "l.sar") orelse (Opstr =:= "l.shr")) andalso
                    (not (Cb =:= nil orelse Cb =:= [])) andalso
                    al_truthy(xa_air_l_fixnum_fits(al_cdr(Cb))) andalso
                    ((al_cdr(Cb) band 63) =:= 0)) orelse
                ((Opstr =:= "l.mul") andalso (not (Cb =:= nil orelse Cb =:= [])) andalso (al_cdr(Cb) == 1)) orelse
                ((Opstr =:= "l.and") andalso (not (Cb =:= nil orelse Cb =:= [])) andalso (al_cdr(Cb) == -1)) orelse
                (((Opstr =:= "l.and") orelse (Opstr =:= "l.or")) andalso
                    (xa_air_v_op_tag(A0) =:= var) andalso
                    (xa_air_v_op_tag(A1) =:= var) andalso
                    (xa_air_v_op_arg1(A0) =:= xa_air_v_op_arg1(A1)))) of
                true -> Cr = xa_air_opt_l_copy_to_op(D0, A0, "i64", Valtbl, Tag0M, Ci64M, DefM, Fit61M, Subst),
                xa_air_opt_l_sr_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    Valtbl,
                    Blocks,
                    al_nth(1, Cr),
                    al_nth(2, Cr),
                    Cb1M,
                    NotB1M,
                    al_nth(3, Cr),
                    al_nth(0, Cr),
                    [al_nth(4, Cr), AllocM, Fstore1],
                    TmpId,
                    xa_air_opt_l_sr_acc(Insts, I, Ins, Acc, Chg, true),
                    true
                );
                false -> case ((((Opstr =:= "l.add") orelse (Opstr =:= "l.or") orelse (Opstr =:= "l.xor")) andalso
                        (not (Ca =:= nil orelse Ca =:= [])) andalso
                        (al_cdr(Ca) == 0)) orelse
                    ((Opstr =:= "l.mul") andalso (not (Ca =:= nil orelse Ca =:= [])) andalso (al_cdr(Ca) == 1)) orelse
                    ((Opstr =:= "l.and") andalso (not (Ca =:= nil orelse Ca =:= [])) andalso (al_cdr(Ca) == -1))) of
                    true -> Cr_1 = xa_air_opt_l_copy_to_op(D0, A1, "i64", Valtbl, Tag0M, Ci64M, DefM, Fit61M, Subst),
                    xa_air_opt_l_sr_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Valtbl,
                        Blocks,
                        al_nth(1, Cr_1),
                        al_nth(2, Cr_1),
                        Cb1M,
                        NotB1M,
                        al_nth(3, Cr_1),
                        al_nth(0, Cr_1),
                        [al_nth(4, Cr_1), AllocM, Fstore1],
                        TmpId,
                        xa_air_opt_l_sr_acc(Insts, I, Ins, Acc, Chg, true),
                        true
                    );
                    false -> case (not (AddRe =:= nil orelse AddRe =:= [])) of
                        true -> XOp = al_nth(0, AddRe),
                        Comb = al_nth(1, AddRe),
                        case (Comb == 0) of
                            true ->
                                Cr_2 = xa_air_opt_l_copy_to_op(D0, XOp, "i64", Valtbl, Tag0M, Ci64M, DefM, Fit61M, Subst),
                                xa_air_opt_l_sr_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    Valtbl,
                                    Blocks,
                                    al_nth(1, Cr_2),
                                    al_nth(2, Cr_2),
                                    Cb1M,
                                    NotB1M,
                                    al_nth(3, Cr_2),
                                    al_nth(0, Cr_2),
                                    [al_nth(4, Cr_2), AllocM, Fstore1],
                                    TmpId,
                                    xa_air_opt_l_sr_acc(Insts, I, Ins, Acc, Chg, true),
                                    true
                                );
                            false ->
                                UseSub = ((Comb < 0) andalso (Comb >= -2147483647)),
                                Nins_2 = case al_truthy(UseSub) of
                                    true -> xa_air_mk_inst(Dsts, "l.sub", [XOp, ['imm-i', (0 - Comb)]], Facts, Isrc, Attrs);
                                    false -> xa_air_mk_inst(Dsts, "l.add", [XOp, ['imm-i', Comb]], Facts, Isrc, Attrs)
                                end,
                                IsT0 = case al_truthy(xa_air_opt_l_op_tag0_p(XOp, Tag0M)) of
                                    true ->
                                        (al_mod(Comb, 8) == 0);
                                    false -> nil
                                end,
                                Ntag0_2 = case al_truthy(IsT0) of
                                    true -> al_put(Tag0M, D0, true);
                                    false -> Tag0M
                                end,
                                Ndef = al_put(DefM, D0, ['add-imm', XOp, Comb]),
                                xa_air_opt_l_sr_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    Valtbl,
                                    Blocks,
                                    Ntag0_2,
                                    Ci64M,
                                    Cb1M,
                                    NotB1M,
                                    Ndef,
                                    Subst,
                                    Ext1,
                                    TmpId,
                                    xa_air_opt_l_sr_acc(Insts, I, Nins_2, Acc, Chg, true),
                                    true
                                )
                        end;
                        false -> xa_air_opt_l_sr_binop_bits(
                            Insts,
                            I,
                            N,
                            Valtbl,
                            Blocks,
                            Tag0M,
                            Ci64M,
                            Cb1M,
                            NotB1M,
                            DefM,
                            Subst,
                            Ext1,
                            TmpId,
                            Acc,
                            Chg,
                            AccKeep,
                            NchgKeep,
                            D0,
                            Dsts,
                            Opstr,
                            Facts,
                            Isrc,
                            Attrs,
                            Ins,
                            Fit61M,
                            AllocM,
                            Fstore1,
                            A0,
                            A1,
                            Ca,
                            Cb
                        )
                    end
                end
            end
        end
    end.

%% Folds integer comparisons and tracks direct or negated b1 equivalents.
% local
% -spec xa_air_opt_l_sr_compare(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_sr_compare(Insts, I, N, Valtbl, Blocks, Tag0M, Ci64M, Cb1M, NotB1M, DefM, Subst, Ext1, TmpId, Acc, Chg, AccKeep, NchgKeep, D0, Dsts, Opstr, Args, Isrc, Attrs, Ins, Fit61M) ->
    A0 = al_nth(0, Args),
    A1 = al_nth(1, Args),
    Ca = xa_air_opt_l_op_const_i64(A0, Ci64M),
    Cb = xa_air_opt_l_op_const_i64(A1, Ci64M),
    Res = case ((xa_air_v_op_tag(A0) =:= var) andalso
        (xa_air_v_op_tag(A1) =:= var) andalso
        (xa_air_v_op_arg1(A0) =:= xa_air_v_op_arg1(A1))) of
        true -> xa_air_opt_l_same_cmp_truth(Opstr);
        false -> case ((not (Ca =:= nil orelse Ca =:= [])) andalso
            (not (Cb =:= nil orelse Cb =:= [])) andalso
            al_truthy(xa_air_l_fixnum_fits(al_cdr(Ca))) andalso
            al_truthy(xa_air_l_fixnum_fits(al_cdr(Cb)))) of
            true -> xa_air_opt_l_eval_cmp(Opstr, al_cdr(Ca), al_cdr(Cb));
            false -> nil
        end
    end,
    case (not (Res =:= nil orelse Res =:= [])) of
        true ->
            Truth = al_cdr(Res),
            Nins = xa_air_opt_l_b1_fold_inst(Dsts, Isrc, Attrs, Truth),
            xa_air_opt_l_sr_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Blocks,
                Tag0M,
                Ci64M,
                al_put(Cb1M, D0, case al_truthy(Truth) of
                    true -> '$alien:sym:true';
                    false -> '$alien:sym:false'
                end),
                NotB1M,
                DefM,
                Subst,
                Ext1,
                TmpId,
                xa_air_opt_l_sr_acc(Insts, I, Nins, Acc, Chg, true),
                true
            );
        false ->
            Zb = xa_air_opt_l_match_zext_b1(Opstr, A0, A1, Ca, Cb, DefM),
            Eq7v = case (Zb =:= nil orelse Zb =:= []) of
                true -> xa_air_opt_match_eq7_var(Opstr, Args);
                false -> nil
            end,
            Vb = case (Eq7v =:= nil orelse Eq7v =:= []) of
                true -> nil;
                false -> maps:get(Eq7v, DefM, nil)
            end,
            SelOp = case ((not (Vb =:= nil orelse Vb =:= [])) andalso
                (al_car(Vb) =:= 'val-bits') andalso
                (xa_air_v_op_tag(al_nth(1, Vb)) =:= var)) of
                true -> maps:get(xa_air_v_op_arg1(al_nth(1, Vb)), DefM, nil);
                false -> nil
            end,
            Shl3R = case ((Zb =:= nil orelse Zb =:= []) andalso
                (SelOp =:= nil orelse SelOp =:= []) andalso
                (al_len(Opstr) =:= 4) andalso
                maps:is_key("!s3!", DefM)) of
                true -> xa_air_opt_l_sr_cmp_shl3(Opstr, A0, A1, Ca, Cb, Attrs, DefM, Fit61M, Valtbl, Blocks);
                false -> nil
            end,
            DefM1 = case (is_list(Shl3R) andalso Shl3R =/= []) of
                true -> al_car(Shl3R);
                false -> DefM
            end,
            Shl3 = case (is_list(Shl3R) andalso Shl3R =/= []) of
                true -> al_cdr(Shl3R);
                false -> nil
            end,
            As3 = case ((Zb =:= nil orelse Zb =:= []) andalso
                (SelOp =:= nil orelse SelOp =:= []) andalso
                (Shl3 =:= nil orelse Shl3 =:= []) andalso
                maps:is_key("!s3!", DefM)) of
                true -> xa_air_opt_l_match_cmp_and_shl3(Opstr, A0, A1, Ca, Cb, DefM);
                false -> nil
            end,
            case ((is_list(Zb) andalso Zb =/= []) andalso al_truthy(al_cdr(Zb))) of
                true -> xa_air_opt_l_sr_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    Valtbl,
                    Blocks,
                    Tag0M,
                    Ci64M,
                    Cb1M,
                    NotB1M,
                    DefM,
                    al_put(Subst, D0, al_car(Zb)),
                    Ext1,
                    TmpId,
                    xa_air_opt_l_sr_acc(Insts, I, Ins, Acc, Chg, true),
                    true
                );
                false -> case (is_list(Zb) andalso Zb =/= []) of
                    true -> xa_air_opt_l_sr_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Valtbl,
                        Blocks,
                        Tag0M,
                        Ci64M,
                        Cb1M,
                        al_put(NotB1M, D0, al_car(Zb)),
                        DefM,
                        Subst,
                        Ext1,
                        TmpId,
                        AccKeep,
                        NchgKeep
                    );
                    false -> case ((not (SelOp =:= nil orelse SelOp =:= [])) andalso
                        ((al_car(SelOp) =:= 'const-nil') orelse
                            (al_car(SelOp) =:= 'const-non-nil') orelse
                            (al_car(SelOp) =:= 'const-fix'))) of
                        true -> IsNilVal = (al_car(SelOp) =:= 'const-nil'),
                        Truth_1 = ((Opstr =:= "l.eq") =:= IsNilVal),
                        Nins_1 = xa_air_opt_l_b1_fold_inst(Dsts, Isrc, Attrs, Truth_1),
                        xa_air_opt_l_sr_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Valtbl,
                            Blocks,
                            Tag0M,
                            Ci64M,
                            al_put(Cb1M, D0, case al_truthy(Truth_1) of
                                true -> '$alien:sym:true';
                                false -> '$alien:sym:false'
                            end),
                            NotB1M,
                            DefM,
                            Subst,
                            Ext1,
                            TmpId,
                            xa_air_opt_l_sr_acc(Insts, I, Nins_1, Acc, Chg, true),
                            true
                        );
                        false -> case ((not (SelOp =:= nil orelse SelOp =:= [])) andalso
                            (al_car(SelOp) =:= 'select-bool') andalso
                            (xa_air_v_op_tag(al_nth(1, SelOp)) =:= var)) of
                            true -> FlagOp = al_nth(1, SelOp),
                            TIsNil = al_nth(2, SelOp),
                            IsEq = (Opstr =:= "l.eq"),
                            case (IsEq =:= TIsNil) of
                                true ->
                                    Cr = xa_air_opt_l_copy_to_op(D0, FlagOp, "b1", Valtbl, Tag0M, Ci64M, DefM, Fit61M, Subst),
                                    xa_air_opt_l_sr_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        Valtbl,
                                        Blocks,
                                        al_nth(1, Cr),
                                        al_nth(2, Cr),
                                        Cb1M,
                                        NotB1M,
                                        al_nth(3, Cr),
                                        al_nth(0, Cr),
                                        Ext1,
                                        TmpId,
                                        xa_air_opt_l_sr_acc(Insts, I, Ins, Acc, Chg, true),
                                        true
                                    );
                                false ->
                                    xa_air_opt_l_sr_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        Valtbl,
                                        Blocks,
                                        Tag0M,
                                        Ci64M,
                                        Cb1M,
                                        al_put(NotB1M, D0, FlagOp),
                                        DefM,
                                        Subst,
                                        Ext1,
                                        TmpId,
                                        AccKeep,
                                        NchgKeep
                                    )
                            end;
                            false -> case ((is_list(Shl3) andalso Shl3 =/= []) andalso (al_car(Shl3) =:= const)) of
                                true -> xa_air_opt_l_sr_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    Valtbl,
                                    Blocks,
                                    Tag0M,
                                    Ci64M,
                                    al_put(Cb1M, D0, case al_truthy(al_cdr(Shl3)) of
                                        true -> '$alien:sym:true';
                                        false -> '$alien:sym:false'
                                    end),
                                    NotB1M,
                                    DefM1,
                                    Subst,
                                    Ext1,
                                    TmpId,
                                    xa_air_opt_l_sr_acc(
                                        Insts,
                                        I,
                                        xa_air_opt_l_b1_fold_inst(Dsts, Isrc, nil, al_cdr(Shl3)),
                                        Acc,
                                        Chg,
                                        true
                                    ),
                                    true
                                );
                                false -> case ((is_list(Shl3) andalso Shl3 =/= []) andalso (al_car(Shl3) =:= cmp)) of
                                    true -> xa_air_opt_l_sr_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        Valtbl,
                                        Blocks,
                                        Tag0M,
                                        Ci64M,
                                        Cb1M,
                                        NotB1M,
                                        DefM1,
                                        Subst,
                                        Ext1,
                                        TmpId,
                                        xa_air_opt_l_sr_acc(
                                            Insts,
                                            I,
                                            xa_air_mk_inst(Dsts, al_nth(1, Shl3), [al_nth(2, Shl3), al_nth(3, Shl3)], nil, Isrc, nil),
                                            Acc,
                                            Chg,
                                            true
                                        ),
                                        true
                                    );
                                    false -> case (is_list(As3) andalso As3 =/= []) of
                                        true -> Tr = xa_air_opt_fresh_var("_sr_as_", TmpId, Valtbl),
                                        Tv = al_car(Tr),
                                        I1 = xa_air_mk_inst([[Tv, "i64"]], "l.and", [al_nth(0, As3), ['imm-i', al_nth(1, As3)]], nil, Isrc, nil),
                                        I2 = xa_air_mk_inst(Dsts, Opstr, [[var, Tv], ['imm-i', 0]], nil, Isrc, nil),
                                        Acc1 = xa_air_opt_l_sr_acc(Insts, I, I1, Acc, Chg, true),
                                        xa_air_opt_l_sr_insts(
                                            Insts,
                                            al_wrap((I + 1)),
                                            N,
                                            Valtbl,
                                            Blocks,
                                            Tag0M,
                                            Ci64M,
                                            Cb1M,
                                            NotB1M,
                                            DefM1,
                                            Subst,
                                            Ext1,
                                            al_cdr(Tr),
                                            al_cons(I2, Acc1),
                                            true
                                        );
                                        false -> xa_air_opt_l_sr_insts(
                                            Insts,
                                            al_wrap((I + 1)),
                                            N,
                                            Valtbl,
                                            Blocks,
                                            Tag0M,
                                            Ci64M,
                                            Cb1M,
                                            NotB1M,
                                            DefM1,
                                            Subst,
                                            Ext1,
                                            TmpId,
                                            AccKeep,
                                            NchgKeep
                                        )
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Eliminates constant selects or records boolean and fit61 facts about their arms.
% local
% -spec xa_air_opt_l_sr_select(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_sr_select(Insts, I, N, Valtbl, Blocks, Tag0M, Ci64M, Cb1M, NotB1M, DefM, Subst, Ext1, TmpId, Acc, Chg, AccKeep, NchgKeep, D0, Dsts, Args, Ins, Fit61M, AllocM, Fstore1) ->
    COp = al_nth(0, Args),
    Cv = case (xa_air_v_op_tag(COp) =:= var) of
        true -> maps:get(xa_air_v_op_arg1(COp), Cb1M, nil);
        false -> nil
    end,
    case (not (Cv =:= nil orelse Cv =:= [])) of
        true ->
            Arm = case (Cv =:= '$alien:sym:true') of
                true -> al_nth(1, Args);
                false -> al_nth(2, Args)
            end,
            Cr = xa_air_opt_l_copy_to_op(
                D0,
                Arm,
                al_str(xa_air_v_dst_type(al_car(Dsts))),
                Valtbl,
                Tag0M,
                Ci64M,
                DefM,
                Fit61M,
                Subst
            ),
            xa_air_opt_l_sr_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Blocks,
                al_nth(1, Cr),
                al_nth(2, Cr),
                Cb1M,
                NotB1M,
                al_nth(3, Cr),
                al_nth(0, Cr),
                [al_nth(4, Cr), AllocM, Fstore1],
                TmpId,
                xa_air_opt_l_sr_acc(Insts, I, Ins, Acc, Chg, true),
                true
            );
        false ->
            Dty = al_str(xa_air_v_dst_type(al_car(Dsts))),
            Tk = xa_air_opt_val_kind(al_nth(1, Args), DefM),
            Fk = xa_air_opt_val_kind(al_nth(2, Args), DefM),
            Ndef = case ((not (Tk =:= nil orelse Tk =:= [])) andalso
                (not (Fk =:= nil orelse Fk =:= [])) andalso
                (not (Tk =:= Fk))) of
                true -> al_put(DefM, D0, ['select-bool', COp, (Tk =:= 'k-nil')]);
                false -> case (Dty =:= "i64") of
                    true -> al_put(DefM, D0, ['select-i64', COp, al_nth(1, Args), al_nth(2, Args)]);
                    false -> case (Dty =:= "val") of
                        true -> al_put(DefM, D0, ['select-val', COp, al_nth(1, Args), al_nth(2, Args)]);
                        false -> DefM
                    end
                end
            end,
            Nfit = case ((Dty =:= "i64") andalso
                al_truthy(xa_air_opt_l_op_fit61_p(al_nth(1, Args), Fit61M, Valtbl)) andalso
                al_truthy(xa_air_opt_l_op_fit61_p(al_nth(2, Args), Fit61M, Valtbl))) of
                true -> al_put(Fit61M, D0, true);
                false -> Fit61M
            end,
            Next = case (Nfit =:= Fit61M) of
                true -> Ext1;
                false -> [Nfit, AllocM, Fstore1]
            end,
            xa_air_opt_l_sr_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Blocks,
                Tag0M,
                Ci64M,
                Cb1M,
                NotB1M,
                Ndef,
                Subst,
                Next,
                TmpId,
                AccKeep,
                NchgKeep
            )
    end.

%% Folds zero-extended b1 constants and tracks the width of narrow extensions.
% local
% -spec xa_air_opt_l_sr_zext(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_sr_zext(Insts, I, N, Valtbl, Blocks, Tag0M, Ci64M, Cb1M, NotB1M, DefM, Subst, Ext1, TmpId, Acc, Chg, AccKeep, NchgKeep, D0, Dsts, Args, Facts, Isrc, Attrs, Fit61M, AllocM, Fstore1) ->
    SOp = case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type') of
        true -> al_nth(1, Args);
        false -> al_car(Args)
    end,
    Cv = case ((not (SOp =:= nil orelse SOp =:= [])) andalso (xa_air_v_op_tag(SOp) =:= var)) of
        true -> maps:get(xa_air_v_op_arg1(SOp), Cb1M, nil);
        false -> nil
    end,
    case (Cv =:= nil orelse Cv =:= []) of
        true ->
            Sty = case (SOp =:= nil orelse SOp =:= []) of
                true -> nil;
                false -> al_str(xa_air_v_op_type(SOp, Valtbl))
            end,
            IsSmall = ((Sty =:= "b1") orelse (Sty =:= "i8") orelse (Sty =:= "i16") orelse (Sty =:= "i32")),
            Nfit = case al_truthy(IsSmall) of
                true -> al_put(Fit61M, D0, true);
                false -> Fit61M
            end,
            Ndef = case ((Sty =:= "b1") andalso (xa_air_v_op_tag(SOp) =:= var)) of
                true -> al_put(DefM, D0, ['zext-b1', SOp]);
                false -> DefM
            end,
            Next = case (Nfit =:= Fit61M) of
                true -> Ext1;
                false -> [Nfit, AllocM, Fstore1]
            end,
            xa_air_opt_l_sr_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Blocks,
                Tag0M,
                Ci64M,
                Cb1M,
                NotB1M,
                Ndef,
                Subst,
                Next,
                TmpId,
                AccKeep,
                NchgKeep
            );
        false ->
            Rv = case (Cv =:= '$alien:sym:true') of
                true -> 1;
                false -> 0
            end,
            Nins = xa_air_mk_inst(Dsts, "l.add", [['imm-i', Rv], ['imm-i', 0]], Facts, Isrc, Attrs),
            Nsubst = al_put(Subst, D0, ['imm-i', Rv]),
            Nci64 = al_put(Ci64M, D0, Rv),
            Nfit_1 = al_put(Fit61M, D0, true),
            xa_air_opt_l_sr_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                Blocks,
                Tag0M,
                Nci64,
                Cb1M,
                NotB1M,
                DefM,
                Nsubst,
                [Nfit_1, AllocM, Fstore1],
                TmpId,
                xa_air_opt_l_sr_acc(Insts, I, Nins, Acc, Chg, true),
                true
            )
    end.

%% Marks narrow sign extensions as fitting within a signed fixnum.
% local
% -spec xa_air_opt_l_sr_sext(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_sr_sext(Insts, I, N, Valtbl, Blocks, Tag0M, Ci64M, Cb1M, NotB1M, DefM, Subst, Ext1, TmpId, AccKeep, NchgKeep, D0, Args, Fit61M, AllocM, Fstore1) ->
    SOp = case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type') of
        true -> al_nth(1, Args);
        false -> al_car(Args)
    end,
    Sty = case (SOp =:= nil orelse SOp =:= []) of
        true -> nil;
        false -> al_str(xa_air_v_op_type(SOp, Valtbl))
    end,
    IsSmall = ((Sty =:= "i8") orelse (Sty =:= "i16") orelse (Sty =:= "i32")),
    Nfit = case al_truthy(IsSmall) of
        true -> al_put(Fit61M, D0, true);
        false -> Fit61M
    end,
    Next = case (Nfit =:= Fit61M) of
        true -> Ext1;
        false -> [Nfit, AllocM, Fstore1]
    end,
    xa_air_opt_l_sr_insts(
        Insts,
        al_wrap((I + 1)),
        N,
        Valtbl,
        Blocks,
        Tag0M,
        Ci64M,
        Cb1M,
        NotB1M,
        DefM,
        Subst,
        Next,
        TmpId,
        AccKeep,
        NchgKeep
    ).

%% Inverts br targets when branching on a tracked negated b1, then folds constant branches into jumps.
xa_air_opt_l_sr_term(Term, NotB1M, Cb1M) ->
    T1 = case ((not (Term =:= nil orelse Term =:= [])) andalso
        (al_str(xa_air_term_op(Term)) =:= "br") andalso
        (al_len(NotB1M) > 0)) of
        true ->
            Args = xa_air_term_args(Term),
            COp = al_nth(0, Args),
            case (xa_air_v_op_tag(COp) =:= var) of
                true ->
                    OrigC = maps:get(xa_air_v_op_arg1(COp), NotB1M, nil),
                    case (OrigC =:= nil orelse OrigC =:= []) of
                        true -> Term;
                        false ->
                            xa_air_mk_term(
                                "br",
                                [OrigC, al_nth(2, Args), al_nth(1, Args)],
                                xa_air_term_src(Term),
                                xa_air_term_attrs(Term)
                            )
                    end;
                false -> Term
            end;
        false -> Term
    end,
    xa_air_opt_cfold_term(T1, Cb1M).

%% Drives AIR-L strength reduction across blocks in RPO order while keeping alloc/fstore tracking block-local.
xa_air_opt_l_sr_rpo_loop(Rpo, Blocks, Valtbl, Tag0M, Ci64M, Cb1M, NotB1M, DefM, Fit61M, Subst, TmpId, BlksM, CfgChg, HasHcase) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [Subst, BlksM, CfgChg, HasHcase];
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            Bname = xa_air_blk_name(Blk),
            Bparams = xa_air_blk_params(Blk),
            Insts = xa_air_blk_insts(Blk),
            OrigTerm = xa_air_blk_term(Blk),
            Battrs = xa_air_blk_attrs(Blk),
            Ir = xa_air_opt_l_sr_insts(
                Insts,
                0,
                al_len(Insts),
                Valtbl,
                Blocks,
                Tag0M,
                Ci64M,
                Cb1M,
                NotB1M,
                DefM,
                Subst,
                [Fit61M, nil, nil],
                TmpId,
                nil,
                nil
            ),
            Ir1 = al_cdr(Ir),
            Nt0 = al_car(Ir1),
            Ir2 = al_cdr(Ir1),
            Nci = al_car(Ir2),
            Ir3 = al_cdr(Ir2),
            Ncb1 = al_car(Ir3),
            Ir4 = al_cdr(Ir3),
            Nnotb1 = al_car(Ir4),
            Ir5 = al_cdr(Ir4),
            Ndef = al_car(Ir5),
            Ir6 = al_cdr(Ir5),
            Nsubst = al_car(Ir6),
            Ir7 = al_cdr(Ir6),
            Nfit = al_car(Ir7),
            Ir8 = al_cdr(Ir7),
            Ntmp = al_car(Ir8),
            Ir9 = al_cdr(Ir8),
            Ichg = al_car(Ir9),
            Nhcase = case HasHcase of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    al_car(al_cdr(Ir9))
            end,
            Term0 = case (al_len(Nsubst) =:= 0) of
                true -> OrigTerm;
                false -> xa_air_opt_subst_term(OrigTerm, Nsubst)
            end,
            Nterm = xa_air_opt_l_sr_term(Term0, Nnotb1, Ncb1),
            Tchg = (not (Nterm =:= Term0)),
            Bchg = case Ichg of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    (not (Nterm =:= OrigTerm))
            end,
            NblksM = case al_truthy(Bchg) of
                true -> al_put(BlksM, B, xa_air_mk_blk(B, Bname, Bparams, al_nth(0, Ir), Nterm, Battrs));
                false -> BlksM
            end,
            xa_air_opt_l_sr_rpo_loop(
                al_cdr(Rpo),
                Blocks,
                Valtbl,
                Nt0,
                Nci,
                Ncb1,
                Nnotb1,
                Ndef,
                Nfit,
                Nsubst,
                Ntmp,
                NblksM,
                case CfgChg of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> Tchg end,
                Nhcase
            )
    end.

%% Runs AIR-L strength reduction with a precomputed has-hnd flag so RPO avoids re-scanning handler attrs.
%% Returns (blocks changed rpo-pair has-hcase).
xa_air_opt_l_sr_with_rpo_opt(Blocks, Valtbl, Blkidx, HasHnd) ->
    Nb = al_len(Blocks),
    case (Nb =< 0) of
        true -> [Blocks, nil, nil, nil];
        false ->
            RpoPair = case (Nb =:= 1) of
                true -> al_cons([0], al_put(#{}, 0, 0));
                false -> xa_air_opt_blks_rpo_opt(Blocks, Blkidx, HasHnd)
            end,
            Rpo = al_car(RpoPair),
            Rr = xa_air_opt_l_sr_rpo_loop(Rpo, Blocks, Valtbl, #{}, #{}, #{}, #{}, #{}, #{}, #{}, 0, #{}, nil, nil),
            Subst = al_nth(0, Rr),
            BlksM = al_nth(1, Rr),
            CfgChg = al_nth(2, Rr),
            HasHcase = al_nth(3, Rr),
            case ((al_len(BlksM) =:= 0) andalso (al_len(Subst) =:= 0)) of
                true -> [Blocks, nil, RpoPair, HasHcase];
                false ->
                    Blks0 = case (al_len(BlksM) =:= 0) of
                        true -> Blocks;
                        false -> xa_air_opt_h_merge_blks(Blocks, 0, Nb, BlksM, nil)
                    end,
                    AllVis = (xa_air_opt_rn_count(al_cdr(RpoPair)) =:= Nb),
                    Blks1 = case ((al_len(Subst) =:= 0) orelse al_truthy(AllVis)) of
                        true -> Blks0;
                        false -> xa_air_opt_apply_subst_blks(Blks0, 0, al_len(Blks0), Subst, nil)
                    end,
                    [
                        Blks1,
                        true,
                        case al_truthy(CfgChg) of
                            true -> nil;
                            false -> RpoPair
                        end,
                        HasHcase
                    ]
            end
    end.

%% Runs AIR-L strength reduction over a block vector, merges edited blocks, and applies deferred substitutions.
xa_air_opt_l_sr_with_rpo(Blocks, Valtbl, Blkidx) ->
    Nb = al_len(Blocks),
    xa_air_opt_l_sr_with_rpo_opt(
        Blocks,
        Valtbl,
        Blkidx,
        case (Nb =< 1) of
            true -> nil;
            false -> xa_air_opt_has_handler_p(Blocks, 0, Nb)
        end
    ).

%% Runs AIR-L strength reduction and algebraic simplification over raw block arrays, returning `(blocks . changed-p)`.
xa_air_opt_l_sr_core(Blocks, Valtbl, Blkidx) ->
    Sr = xa_air_opt_l_sr_with_rpo(Blocks, Valtbl, Blkidx),
    al_cons(al_nth(0, Sr), al_nth(1, Sr)).

%% Standalone AIR-L strength-reduction and algebraic-simplification pass on a function.
xa_air_opt_l_sr(Fn) ->
    Sr = xa_air_opt_l_sr_core(xa_air_fn_blocks(Fn), xa_air_fn_valtbl(Fn), xa_air_fn_blkidx(Fn)),
    case al_null(al_cdr(Sr)) of
        true -> Fn;
        false -> xa_air_opt_rebuild_fn(Fn, al_car(Sr))
    end.

%% True when some entry block parameter of `ps` has type `"val"`.
% local
xa_air_pwf_ptw_val_param_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case (al_str(xa_air_v_param_type(al_car(Ps))) =:= "val") of
            true -> true;
            false -> xa_air_pwf_ptw_val_param_p(al_cdr(Ps))
        end
    end.

%% Cheap AIR-H header screen matching `xa-air-ptw-analyze-fn` and `xa-air-ptw-forbid-attr-p` invariants.
% local
xa_air_pwf_ptw_elig_p(Fn) ->
    Nm = xa_air_fn_name(Fn),
    Nl = al_len(Nm),
    At = xa_air_fn_attrs(Fn),
    Bs = xa_air_fn_blocks(Fn),
    case (is_tuple(Bs) andalso element(1, Bs) =:= al_vec) of
        true ->
            case (al_len(Bs) >= 1) of
                true ->
                    case al_truthy(xa_air_v_has_attr_p(At, "loop-opt")) of
                        true ->
                            case (not al_truthy(xa_air_v_has_attr_p(At, "entry"))) of
                                true ->
                                    case (not al_truthy(xa_air_v_has_attr_p(At, "acr-preempt"))) of
                                        true ->
                                            case (not al_truthy(xa_air_v_has_attr_p(At, "wproof-calls"))) of
                                                true ->
                                                    case (not al_truthy(xa_air_v_has_attr_p(At, "ffi-export"))) of
                                                        true ->
                                                            case (not al_truthy(xa_air_ptw_forbid_attr_p(Fn))) of
                                                                true ->
                                                                    case (not ((Nl >= 5) andalso al_truthy(string_eq_at(Nm, al_wrap((Nl - 5)), "__pwf")))) of
                                                                        true ->
                                                                            xa_air_pwf_ptw_val_param_p(xa_air_blk_params(al_at(Bs, 0)));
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
    end.

%% Scan AIR-H instructions `i..n-1` for packed-vector FBIP writes and direct call or closure-capture targets.
% local
xa_air_pwf_ptw_scan_insts(Insts, I, N, Fb, Cs) ->
    case (I >= N) of
        true -> al_cons(Fb, Cs);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = xa_air_pwf_op(Ins),
            Args = xa_air_inst_args(Ins),
            case (Op =:= "call.rt") of
                true -> K = xa_air_pwf_rt_kind(xa_air_v_callee_name(Args)),
                xa_air_pwf_ptw_scan_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    case Fb of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            ((not (K =:= nil orelse K =:= [])) andalso (not (K =:= strbuf)))
                    end,
                    Cs
                );
                false -> case (al_truthy(xa_air_v_call_op_p(Op)) orelse (Op =:= "h.clo.new")) of
                    true -> Cn = xa_air_v_callee_name(Args),
                    xa_air_pwf_ptw_scan_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Fb,
                        case is_list(Cn) of
                            true -> al_cons(Cn, Cs);
                            false -> Cs
                        end
                    );
                    false -> xa_air_pwf_ptw_scan_insts(Insts, al_wrap((I + 1)), N, Fb, Cs)
                end
            end
    end.

%% Scan AIR-H blocks `b..nb-1` for packed-vector FBIP writes and direct/tailcall/closure targets.
% local
xa_air_pwf_ptw_scan_blks(Blks, B, Nb, Fb, Cs) ->
    case (B >= Nb) of
        true -> al_cons(Fb, Cs);
        false ->
            Blk = al_at(Blks, B),
            Ins = xa_air_blk_insts(Blk),
            Ir = xa_air_pwf_ptw_scan_insts(Ins, 0, xa_air_v_ninsts(Ins), Fb, Cs),
            Term = xa_air_blk_term(Blk),
            Cn = case ((not (Term =:= nil orelse Term =:= [])) andalso
                al_truthy(xa_air_v_call_op_p(al_str(xa_air_term_op(Term))))) of
                true -> xa_air_v_callee_name(xa_air_term_args(Term));
                false -> nil
            end,
            xa_air_pwf_ptw_scan_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                al_car(Ir),
                case is_list(Cn) of
                    true -> al_cons(Cn, al_cdr(Ir));
                    false -> al_cdr(Ir)
                end
            )
    end.

%% Record `caller` in the reverse-call adjacency map `rev` for each callee in `cs`.
% local
xa_air_pwf_ptw_add_rev(Cs, Caller, Rev) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Rev;
        false ->
            C = al_car(Cs),
            Old = maps:get(C, Rev, nil),
            xa_air_pwf_ptw_add_rev(
                al_cdr(Cs),
                Caller,
                al_put(Rev, C, al_cons(Caller, case (Old =:= nil orelse Old =:= []) of
                    true -> nil;
                    false -> Old
                end))
            )
    end.

%% Single-pass AIR-H module scan: builds `(all-names rev-calls fbip-seeds)` in O(insts).
% local
xa_air_pwf_ptw_scan_all(Fns, AllM, Rev, Seeds) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> [AllM, Rev, Seeds];
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            Am = al_put(AllM, Nm, true),
            case (not al_truthy(xa_air_pwf_ptw_elig_p(Fn))) of
                true -> xa_air_pwf_ptw_scan_all(al_cdr(Fns), Am, Rev, Seeds);
                false ->
                    Bs = xa_air_fn_blocks(Fn),
                    Sr = xa_air_pwf_ptw_scan_blks(Bs, 0, al_len(Bs), nil, nil),
                    xa_air_pwf_ptw_scan_all(
                        al_cdr(Fns),
                        Am,
                        xa_air_pwf_ptw_add_rev(al_cdr(Sr), Nm, Rev),
                        case al_truthy(al_car(Sr)) of
                            true -> al_cons(Nm, Seeds);
                            false -> Seeds
                        end
                    )
            end
    end.

%% Reverse-call BFS from packed-vector FBIP seeds, excluding names whose `<name>__pwf` collides with `all-m` or `flm0`.
% local
xa_air_pwf_ptw_bfs(Wl, Rev, AllM, Flm0, Sel) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Sel;
        false ->
            X = al_car(Wl),
            Tw = (X ++ "__pwf"),
            case (maps:is_key(X, Sel) orelse maps:is_key(Tw, AllM) orelse (not al_null(xa_sb_get(Tw, Flm0)))) of
                true -> xa_air_pwf_ptw_bfs(al_cdr(Wl), Rev, AllM, Flm0, Sel);
                false ->
                    xa_air_pwf_ptw_bfs(
                        xa_rev_prepend(maps:get(X, Rev, nil), al_cdr(Wl)),
                        Rev,
                        AllM,
                        Flm0,
                        al_put(Sel, X, true)
                    )
            end
    end.

%% Partition `fns` into `(ptw-fns . rest-fns)` by membership in `sel`, preserving module order.
% local
xa_air_pwf_ptw_part(Fns, Sel, Pacc, Racc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(lists:reverse(Pacc), lists:reverse(Racc));
        false ->
            Fn = al_car(Fns),
            case maps:is_key(xa_air_fn_name(Fn), Sel) of
                true -> xa_air_pwf_ptw_part(al_cdr(Fns), Sel, al_cons(Fn, Pacc), Racc);
                false -> xa_air_pwf_ptw_part(al_cdr(Fns), Sel, Pacc, al_cons(Fn, Racc))
            end
    end.

%% True when unique-param list `pu` names a packed-vector base type (or external `!any`).
% local
xa_air_pwf_pu_pvec_p(Pu) ->
    case (not (is_list(Pu) andalso Pu =/= [])) of
        true -> nil;
        false ->
            X = al_car(Pu),
            case (is_list(X) andalso
                ((X =:= "i64-vec") orelse
                    (X =:= "f64-vec") orelse
                    (X =:= "i32-vec") orelse
                    (X =:= "f32-vec") orelse
                    (X =:= "u8-vec") orelse
                    (X =:= "!any"))) of
                true -> true;
                false -> xa_air_pwf_pu_pvec_p(al_cdr(Pu))
            end
    end.

%% True when any function in `ks` declares a packed-vector `!`-parameter in `utbl`.
% local
xa_air_pwf_utbl_ks_p(Ks, Utbl) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false ->
            Ent = xa_sb_get_val(al_car(Ks), Utbl),
            case ((is_list(Ent) andalso Ent =/= []) andalso al_truthy(xa_air_pwf_pu_pvec_p(al_car(Ent)))) of
                true -> true;
                false -> xa_air_pwf_utbl_ks_p(al_cdr(Ks), Utbl)
            end
    end.

%% True when `utbl` declares at least one packed-vector `!`-parameter (fast-skips `!strbuf`/`!vec`/`!map`-only modules).
xa_air_pwf_utbl_pvec_p(Utbl) ->
    case (not al_truthy(xa_uq_utbl_nonempty_p(Utbl))) of
        true -> nil;
        false ->
            xa_air_pwf_utbl_ks_p(
                case al_truthy(xa_sb_has_p(" ?saw_fnmeta", Utbl)) of
                    true -> xa_sb_get_val(" ?uq_pfns", Utbl);
                    false -> maps:keys(Utbl)
                end,
                Utbl
            )
    end.

%% Map of newly emitted twin names in `fns` (names absent from `all-m`), plus `nm -> fn` lookup from `pre`.
% local
xa_air_pwf_ptw_fn_map(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false -> xa_air_pwf_ptw_fn_map(al_cdr(Fns), al_put(Acc, xa_air_fn_name(al_car(Fns)), al_car(Fns)))
    end.

%% Mark twin `nm` and every callee in `cs` that is also in `twm` as chained twins in `acc`.
% local
xa_air_pwf_ptw_mark_cs(Cs, Nm, Twm, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Acc;
        false ->
            C = al_car(Cs),
            xa_air_pwf_ptw_mark_cs(
                al_cdr(Cs),
                Nm,
                Twm,
                case maps:is_key(C, Twm) of
                    true -> al_put(al_put(Acc, Nm, true), C, true);
                    false -> Acc
                end
            )
    end.

%% Keep only twins participating in a multi-callee/recursive twin call edge (drops standalone single-fn self-loops).
% local
xa_air_pwf_ptw_chained(Fns, Twm, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            case (not maps:is_key(Nm, Twm)) of
                true -> xa_air_pwf_ptw_chained(al_cdr(Fns), Twm, Acc);
                false ->
                    Bs = xa_air_fn_blocks(Fn),
                    Sr = xa_air_pwf_ptw_scan_blks(Bs, 0, al_len(Bs), nil, nil),
                    xa_air_pwf_ptw_chained(al_cdr(Fns), Twm, xa_air_pwf_ptw_mark_cs(al_cdr(Sr), Nm, Twm, Acc))
            end
    end.

%% Keep wrapped originals for twins in `keep` (restoring unwrapped `prem` fns for dropped standalone twins) and tag
%% kept twins with `("ipa-owner" orig)` for exact backtraces and `-g` symbols. Returns `(marked-fns . new-twins)`.
% local
xa_air_pwf_ptw_filter_mark(Fns, AllM, Keep, Prem, Macc, Tacc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(lists:reverse(Macc), lists:reverse(Tacc));
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            case maps:is_key(Nm, AllM) of
                true -> xa_air_pwf_ptw_filter_mark(
                    al_cdr(Fns),
                    AllM,
                    Keep,
                    Prem,
                    al_cons(case maps:is_key((Nm ++ "__pwf"), Keep) of
                        true -> Fn;
                        false -> maps:get(Nm, Prem, nil)
                    end, Macc),
                    Tacc
                );
                false -> case (not maps:is_key(Nm, Keep)) of
                    true -> xa_air_pwf_ptw_filter_mark(al_cdr(Fns), AllM, Keep, Prem, Macc, Tacc);
                    false -> At = xa_air_fn_attrs(Fn),
                    Nl = al_len(Nm),
                    Fn1 = case (al_null(xa_air_v_get_attr(At, "ipa-owner")) andalso
                        (Nl > 5) andalso
                        al_truthy(string_eq_at(Nm, al_wrap((Nl - 5)), "__pwf"))) of
                        true ->
                            xa_air_mk_fn(
                                Nm,
                                xa_air_fn_params(Fn),
                                xa_air_fn_rets(Fn),
                                xa_air_fn_effects(Fn),
                                xa_air_fn_caps(Fn),
                                xa_air_fn_blocks(Fn),
                                xa_air_fn_valtbl(Fn),
                                xa_air_fn_valord(Fn),
                                xa_air_fn_blkidx(Fn),
                                al_cons(["ipa-owner", al_sub(Nm, 0, al_wrap((Nl - 5)))], At)
                            );
                        false -> Fn
                    end,
                    xa_air_pwf_ptw_filter_mark(al_cdr(Fns), AllM, Keep, Prem, al_cons(Fn1, Macc), al_cons(Fn1, Tacc))
                end
            end
    end.

%% Set of newly emitted twin names in `fns` (names absent from `all-m`).
% local
xa_air_pwf_ptw_twin_set(Fns, AllM, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Nm = xa_air_fn_name(al_car(Fns)),
            xa_air_pwf_ptw_twin_set(
                al_cdr(Fns),
                AllM,
                case maps:is_key(Nm, AllM) of
                    true -> Acc;
                    false -> al_put(Acc, Nm, true)
                end
            )
    end.

%% Wrap pre-lowered AIR-L functions `lfns` with `'ptw-l` tags so fused M4b workers run only `xa-air-opt-l-fn-post`.
xa_air_pwf_ptw_tag(Lfns, Acc) ->
    case (Lfns =:= nil orelse Lfns =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_pwf_ptw_tag(al_cdr(Lfns), al_cons(al_cons('ptw-l', al_car(Lfns)), Acc))
    end.

%% True for the `__xa_vec_lit` / `__xa_map_lit` heads that make a quoted pair a vector or map literal.
xa_qs_marker_p(Hd) ->
    case is_atom(Hd) of
        true ->
            case (not (Hd =:= nil orelse Hd =:= [])) of
                true ->
                    begin
                        S = al_str(Hd),
                        ((S =:= "__xa_vec_lit") orelse (S =:= "__xa_map_lit"))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Route a module with pending W-proof proposals or `-O2` packed-vector `!` signatures through AIR-H lowering and
%% `xa-air-m4b-finish-hmod-par` so `xa-air-wproof-certify-fns-opt`, closed-world `mod-local` IPA, and `xa-air-pwf-ptw-par-prep` all run.
xa_air_m4b_wproof_route(Cmod, TopFn, Prof, Chk) ->
    Sr = xa_air_l_scan_cmod(Cmod, TopFn, nil),
    Sigs = case al_truthy(xa_air_err_p(Sr)) of
        true -> error(al_cdr(Sr));
        false -> al_nth(0, al_cdr(Sr))
    end,
    Hd = xa_air_m4b_lower_defs_par(al_nth(1, al_cdr(Sr)), Sigs, TopFn, xa_air_l_cmod_pure_clo_p(Cmod, true)),
    Hf0 = case (al_truthy(xa_cmod_o2_p(Cmod)) andalso
        (not al_truthy(xa_air_m4b_no_inline_p(Cmod, Prof))) andalso
        (not al_truthy(xa_air_wproof_module_proposals_p(Cmod)))) of
        true -> xa_air_opt_h_known_clo_local(al_car(Hd));
        false -> al_car(Hd)
    end,
    Hf = xa_air_l_tag_mod_locals(Hf0, Cmod, TopFn, nil),
    xa_air_m4b_finish_hmod_par(Cmod, TopFn, Prof, Hf, al_cdr(Hd), Chk).

%% Record all `var` names appearing in operand list `ops` into `used-m`.
% local
xa_air_dbp_mark_ops(Ops, UsedM) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> UsedM;
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            case (Tg =:= var) of
                true -> xa_air_dbp_mark_ops(al_cdr(Ops), al_put(UsedM, xa_air_v_op_arg1(Op), true));
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_dbp_mark_ops(xa_append_fast(al_nth(2, Op), al_cdr(Ops)), UsedM);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_dbp_mark_ops(al_cons(al_nth(2, Op), al_cdr(Ops)), UsedM);
                        false -> xa_air_dbp_mark_ops(al_cdr(Ops), UsedM)
                    end
                end
            end
    end.

%% Collect any block target referenced inside an instruction operand (e.g. `h.catch.enter`) into `inst-tgt-m`.
% local
xa_air_dbp_inst_tgts_ops(Ops, M) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> M;
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            case (Tg =:= 'blk-ref') of
                true -> xa_air_dbp_inst_tgts_ops(
                    xa_append_fast(al_nth(2, Op), al_cdr(Ops)),
                    al_put(M, al_str(xa_air_v_op_arg1(Op)), true)
                );
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_dbp_inst_tgts_ops(al_cons(al_nth(2, Op), al_cdr(Ops)), M);
                    false -> xa_air_dbp_inst_tgts_ops(al_cdr(Ops), M)
                end
            end
    end.

%% Scan all instructions of `blks` collecting instruction-referenced block names into `m`.
% local
% -spec xa_air_dbp_inst_tgts_blks(any(), integer(), integer(), any()) -> any().
xa_air_dbp_inst_tgts_blks(Blks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Insts = xa_air_blk_insts(al_at(Blks, B)),
            M1 = xa_air_dbp_inst_tgts_is(Insts, 0, al_len(Insts), M),
            xa_air_dbp_inst_tgts_blks(Blks, al_wrap((B + 1)), Nb, M1)
    end.

%% Scan instructions `i..n-1` for instruction-level `blk-ref` targets.
% local
% -spec xa_air_dbp_inst_tgts_is(any(), integer(), integer(), any()) -> any().
xa_air_dbp_inst_tgts_is(Insts, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            xa_air_dbp_inst_tgts_is(
                Insts,
                al_wrap((I + 1)),
                N,
                xa_air_dbp_inst_tgts_ops(xa_air_inst_args(al_at(Insts, I)), M)
            )
    end.

%% Mark every string/symbol name referenced inside relational `facts` (e.g. `len-of`, `len-lin`) as used.
% local
xa_air_dbp_mark_facts(Stk, UsedM) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> UsedM;
        false ->
            X = al_car(Stk),
            R = al_cdr(Stk),
            case is_list(X) of
                true -> xa_air_dbp_mark_facts(R, al_put(UsedM, X, true));
                false -> case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
                    true -> xa_air_dbp_mark_facts(R, al_put(UsedM, al_str(X), true));
                    false -> case (is_list(X) andalso X =/= []) of
                        true -> xa_air_dbp_mark_facts([al_car(X) | al_cons(al_cdr(X), R)], UsedM);
                        false -> xa_air_dbp_mark_facts(R, UsedM)
                    end
                end
            end
    end.

%% Mark all var names in `insts` args and relational facts.
% local
% -spec xa_air_dbp_mark_insts(any(), integer(), integer(), any()) -> any().
xa_air_dbp_mark_insts(Insts, I, N, UsedM) ->
    case (I >= N) of
        true -> UsedM;
        false ->
            Ins = al_at(Insts, I),
            _Th1 = UsedM,
            _Th2 = xa_air_dbp_mark_ops(xa_air_inst_args(Ins), _Th1),
            _Th3 = xa_air_dbp_mark_facts(xa_air_inst_facts(Ins), _Th2),
            xa_air_dbp_mark_insts(Insts, al_wrap((I + 1)), N, _Th3)
    end.

%% Mark param facts of `ps` into `used-m`.
% local
xa_air_dbp_mark_pfacts(Ps, UsedM) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> UsedM;
        false -> xa_air_dbp_mark_pfacts(al_cdr(Ps), xa_air_dbp_mark_facts(xa_air_v_param_facts(al_car(Ps)), UsedM))
    end.

%% Record non-self-identity uses of `blk-ref` args: passing `(var pn)` to param `pn` of `tbi` is self-only.
% local
xa_air_dbp_mark_bref(Targs, Bps, UsedM) ->
    case (Targs =:= nil orelse Targs =:= []) of
        true -> UsedM;
        false ->
            A = al_car(Targs),
            Pn = case (is_list(Bps) andalso Bps =/= []) of
                true -> xa_air_v_param_name(al_car(Bps));
                false -> nil
            end,
            SelfId = ((not (Pn =:= nil orelse Pn =:= [])) andalso
                (xa_air_v_op_tag(A) =:= var) andalso
                (xa_air_v_op_arg1(A) =:= Pn)),
            xa_air_dbp_mark_bref(
                al_cdr(Targs),
                case (is_list(Bps) andalso Bps =/= []) of
                    true -> al_cdr(Bps);
                    false -> nil
                end,
                case al_truthy(SelfId) of
                    true -> UsedM;
                    false -> xa_air_dbp_mark_ops([A], UsedM)
                end
            )
    end.

%% Record non-self-identity var uses across terminator operands `ops`.
% local
xa_air_dbp_mark_term(Ops, Blkidx, Blks, UsedM) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> UsedM;
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            case (Tg =:= 'blk-ref') of
                true -> Tbi = maps:get(al_str(xa_air_v_op_arg1(Op)), Blkidx, nil),
                Bps = case (Tbi =:= nil orelse Tbi =:= []) of
                    true -> nil;
                    false -> xa_air_blk_params(al_at(Blks, Tbi))
                end,
                xa_air_dbp_mark_term(al_cdr(Ops), Blkidx, Blks, xa_air_dbp_mark_bref(al_nth(2, Op), Bps, UsedM));
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_dbp_mark_term(al_cons(al_nth(2, Op), al_cdr(Ops)), Blkidx, Blks, UsedM);
                    false -> xa_air_dbp_mark_term(al_cdr(Ops), Blkidx, Blks, xa_air_dbp_mark_ops([Op], UsedM))
                end
            end
    end.

%% Collect all variables with at least one real (non-self-identity) use across `blks` (including relational facts).
% local
% -spec xa_air_dbp_used_blks(any(), integer(), integer(), any(), any()) -> any().
xa_air_dbp_used_blks(Blks, B, Nb, Blkidx, UsedM) ->
    case (B >= Nb) of
        true -> UsedM;
        false ->
            Blk = al_at(Blks, B),
            Insts = xa_air_blk_insts(Blk),
            U0 = xa_air_dbp_mark_pfacts(xa_air_blk_params(Blk), UsedM),
            U1 = xa_air_dbp_mark_insts(Insts, 0, al_len(Insts), U0),
            Tm = xa_air_blk_term(Blk),
            U2 = case (Tm =:= nil orelse Tm =:= []) of
                true -> U1;
                false -> xa_air_dbp_mark_term(xa_air_term_args(Tm), Blkidx, Blks, U1)
            end,
            xa_air_dbp_used_blks(Blks, al_wrap((B + 1)), Nb, Blkidx, U2)
    end.

%% Build map `bname -> keep-bool-list` for non-entry, non-handler, non-inst-targeted blocks with >= 1 dead self-only param.
% local
% -spec xa_air_dbp_plan(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_dbp_plan(Blks, B, Nb, UsedM, InstTgts, DropM) ->
    case (B >= Nb) of
        true -> DropM;
        false ->
            Blk = al_at(Blks, B),
            Bn = al_str(xa_air_blk_name(Blk)),
            Bps = xa_air_blk_params(Blk),
            case ((Bps =:= nil orelse Bps =:= []) orelse
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) orelse
                maps:is_key(Bn, InstTgts)) of
                true -> xa_air_dbp_plan(Blks, al_wrap((B + 1)), Nb, UsedM, InstTgts, DropM);
                false ->
                    Kr = xa_air_dbp_keep_list(Bps, UsedM, nil, nil),
                    xa_air_dbp_plan(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        UsedM,
                        InstTgts,
                        case al_truthy(al_cdr(Kr)) of
                            true -> al_put(DropM, Bn, al_car(Kr));
                            false -> DropM
                        end
                    )
            end
    end.

%% Build parallel keep-flags list for `ps` against `used-m`.
% local
xa_air_dbp_keep_list(Ps, UsedM, Acc, AnyDrop) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(lists:reverse(Acc), AnyDrop);
        false ->
            K = (not al_null(maps:get(xa_air_v_param_name(al_car(Ps)), UsedM, nil))),
            xa_air_dbp_keep_list(
                al_cdr(Ps),
                UsedM,
                al_cons(K, Acc),
                case AnyDrop of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (not al_truthy(K))
                end
            )
    end.

%% Filter list `xs` by parallel boolean list `ks`.
% local
xa_air_dbp_filter(Xs, Ks, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Ks =:= nil orelse Ks =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_dbp_filter(
                al_cdr(Xs),
                al_cdr(Ks),
                case al_truthy(al_car(Ks)) of
                    true -> al_cons(al_car(Xs), Acc);
                    false -> Acc
                end
            )
    end.

%% Rewrite one `blk-ref` operand according to `drop-m`, returning `(op1 . chg)`.
% local
xa_air_dbp_rw_bref(Op, DropM) ->
    Tbn = al_str(xa_air_v_op_arg1(Op)),
    Ks = maps:get(Tbn, DropM, nil),
    case (Ks =:= nil orelse Ks =:= []) of
        true -> [Op];
        false -> al_cons(['blk-ref', xa_air_v_op_arg1(Op), xa_air_dbp_filter(al_nth(2, Op), Ks, nil)], true)
    end.

%% Rewrite `blk-ref`/`sw-arm` edge arg lists according to `drop-m`.
% local
xa_air_dbp_rw_ops(Ops, DropM, Acc, Chg) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> al_cons(lists:reverse(Acc), Chg);
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            case (Tg =:= 'blk-ref') of
                true -> Rr = xa_air_dbp_rw_bref(Op, DropM),
                xa_air_dbp_rw_ops(
                    al_cdr(Ops),
                    DropM,
                    al_cons(al_car(Rr), Acc),
                    case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(Rr) end
                );
                false -> case (Tg =:= 'sw-arm') of
                    true -> Rr_1 = case (xa_air_v_op_tag(al_nth(2, Op)) =:= 'blk-ref') of
                        true -> xa_air_dbp_rw_bref(al_nth(2, Op), DropM);
                        false -> [al_nth(2, Op)]
                    end,
                    xa_air_dbp_rw_ops(
                        al_cdr(Ops),
                        DropM,
                        al_cons(case al_truthy(al_cdr(Rr_1)) of
                            true -> ['sw-arm', al_nth(1, Op), al_car(Rr_1)];
                            false -> Op
                        end, Acc),
                        case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> al_cdr(Rr_1) end
                    );
                    false -> xa_air_dbp_rw_ops(al_cdr(Ops), DropM, al_cons(Op, Acc), Chg)
                end
            end
    end.

%% Drop unused self-only block parameters (like loop-invariant `c_lh0` copied by LICM) to free live registers.
xa_air_opt_drop_dead_bp_fn(Fn) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    case (Nb =< 1) of
        true -> Fn;
        false ->
            Blkidx = xa_air_fn_blkidx(Fn),
            InstTgts = xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{}),
            UsedM = xa_air_dbp_used_blks(Blks, 0, Nb, Blkidx, xa_air_dbp_mark_pfacts(xa_air_fn_params(Fn), #{})),
            DropM = xa_air_dbp_plan(Blks, 1, Nb, UsedM, InstTgts, #{}),
            case (al_len(DropM) =:= 0) of
                true -> Fn;
                false ->
                    Nblks = xa_air_dbp_rw_blks(Blks, 0, Nb, DropM, nil),
                    xa_air_opt_rebuild_fn(Fn, Nblks)
            end
    end.

%% Rebuild all blocks applying `drop-m` to block params and terminator edges.
% local
% -spec xa_air_dbp_rw_blks(any(), integer(), integer(), any(), any()) -> any().
xa_air_dbp_rw_blks(Blks, B, Nb, DropM, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blks, B),
            Bn = al_str(xa_air_blk_name(Blk)),
            Ks = maps:get(Bn, DropM, nil),
            Nbp = case (Ks =:= nil orelse Ks =:= []) of
                true -> xa_air_blk_params(Blk);
                false -> xa_air_dbp_filter(xa_air_blk_params(Blk), Ks, nil)
            end,
            Tm = xa_air_blk_term(Blk),
            Tr = case (Tm =:= nil orelse Tm =:= []) of
                true -> [nil];
                false -> xa_air_dbp_rw_ops(xa_air_term_args(Tm), DropM, nil, nil)
            end,
            Ntm = case al_truthy(al_cdr(Tr)) of
                true -> xa_air_mk_term(xa_air_term_op(Tm), al_car(Tr), xa_air_term_src(Tm), xa_air_term_attrs(Tm));
                false -> Tm
            end,
            xa_air_dbp_rw_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                DropM,
                al_cons(case ((not (Ks =:= nil orelse Ks =:= [])) orelse al_truthy(al_cdr(Tr))) of
                    true -> xa_air_mk_blk(B, xa_air_blk_name(Blk), Nbp, xa_air_blk_insts(Blk), Ntm, xa_air_blk_attrs(Blk));
                    false -> Blk
                end, Acc)
            )
    end.

%% Collect incoming edges to target block `hname`: returns list of `(from-bid . arg-at-pos)`.
% -spec xa_air_uiv_in_edges(any(), integer(), integer(), any(), integer(), any()) -> any().
xa_air_uiv_in_edges(Blks, B, Nb, Hname, Pos, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            Targs = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            xa_air_uiv_in_edges(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Hname,
                Pos,
                xa_air_uiv_in_ops(Targs, B, Hname, Pos, Acc)
            )
    end.

%% Collect incoming edges to target block `hname` from terminator operands `ops`.
% local
% -spec xa_air_uiv_in_ops(any(), integer(), any(), integer(), any()) -> any().
xa_air_uiv_in_ops(Ops, B, Hname, Pos, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            case ((Tg =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(Op)) =:= Hname)) of
                true -> xa_air_uiv_in_ops(al_cdr(Ops), B, Hname, Pos, al_cons(al_cons(B, al_nth(Pos, al_nth(2, Op))), Acc));
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_uiv_in_ops(al_cons(al_nth(2, Op), al_cdr(Ops)), B, Hname, Pos, Acc);
                    false -> xa_air_uiv_in_ops(al_cdr(Ops), B, Hname, Pos, Acc)
                end
            end
    end.

%% True when `vn` is defined inside `blks` with a single `l.val.bits` instruction of a `val (fix)` value,
%% or is a constant immediate multiple of 8 (proven fit61).
% local
xa_air_uiv_fix_bits_p(Opnd, Valtbl, Blks) ->
    Tg = xa_air_v_op_tag(Opnd),
    case (Tg =:= 'imm-i') of
        true -> K = xa_air_v_op_arg1(Opnd),
        (is_number(K) andalso
            (not is_float(K)) andalso
            (al_mod(K, 8) == 0) andalso
            (K >= -4611686018427387904) andalso
            (K =< 4611686018427387903));
        false -> case (Tg =:= var) of
            true -> Vn = xa_air_v_op_arg1(Opnd),
            Site = xa_air_opt_licm_site(Vn, Valtbl, Blks),
            case (not (Site =:= nil orelse Site =:= [])) of
                true ->
                    case (not al_null(al_nth(1, Site))) of
                        true ->
                            begin
                                Ins = al_nth(1, Site),
                                Args = xa_air_inst_args(Ins),
                                case (al_str(xa_air_inst_op(Ins)) =:= "l.val.bits") of
                                    true ->
                                        case (is_list(Args) andalso Args =/= []) of
                                            true ->
                                                case (xa_air_v_op_tag(al_car(Args)) =:= var) of
                                                    true ->
                                                        xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_car(Args)), Valtbl), "fix");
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

%% Scan all uses of `iv` and `iv-bits` across `blks` to verify strict unbox eligibility;
%% returns `(list (add-var . step-op) sub8-list cmps sars)` or nil.
% local
% -spec xa_air_uiv_check_uses(any(), integer(), any(), any(), any(), any()) -> any().
xa_air_uiv_check_uses(Blks, Nb, Iv, IvBits, BackVar, Valtbl) ->
    xa_air_uiv_chk_blks(Blks, 0, Nb, Iv, IvBits, BackVar, Valtbl, nil, nil, nil, nil).

%% Walk blocks `b..nb-1` checking all instruction and terminator uses of `iv` and `iv-bits`.
% local
% -spec xa_air_uiv_chk_blks(any(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_uiv_chk_blks(Blks, B, Nb, Iv, IvBits, BackVar, Valtbl, StepOp, Sub8M, Cmps, Sars) ->
    case (B >= Nb) of
        true ->
            case ((not (StepOp =:= nil orelse StepOp =:= [])) andalso
                ((is_list(Sub8M) andalso Sub8M =/= []) orelse (is_list(Sars) andalso Sars =/= []))) of
                true -> [StepOp, Sub8M, Cmps, Sars];
                false -> nil
            end;
        false ->
            Blk = al_at(Blks, B),
            Insts = xa_air_blk_insts(Blk),
            Ir = xa_air_uiv_chk_insts(
                Insts,
                0,
                al_len(Insts),
                Iv,
                IvBits,
                BackVar,
                Valtbl,
                Blks,
                StepOp,
                Sub8M,
                Cmps,
                Sars
            ),
            case (Ir =:= nil orelse Ir =:= []) of
                true -> nil;
                false ->
                    Tm = xa_air_blk_term(Blk),
                    Targs = case (Tm =:= nil orelse Tm =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Tm)
                    end,
                    case al_truthy(xa_air_uiv_ops_mention_p(Targs, Iv, IvBits)) of
                        true -> nil;
                        false ->
                            xa_air_uiv_chk_blks(
                                Blks,
                                al_wrap((B + 1)),
                                Nb,
                                Iv,
                                IvBits,
                                BackVar,
                                Valtbl,
                                al_nth(0, Ir),
                                al_nth(1, Ir),
                                al_nth(2, Ir),
                                al_nth(3, Ir)
                            )
                    end
            end
    end.

%% True when operand list `ops` references variable `v1` or `v2` (recursing into `blk-ref`/`sw-arm`).
% local
xa_air_uiv_ops_mention_p(Ops, V1, V2) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(al_car(Ops)) =:= var) andalso
            ((xa_air_v_op_arg1(al_car(Ops)) =:= V1) orelse (xa_air_v_op_arg1(al_car(Ops)) =:= V2))) of
            true -> true;
            false -> case (xa_air_v_op_tag(al_car(Ops)) =:= 'blk-ref') of
                true -> xa_air_uiv_ops_mention_p(xa_append_fast(al_nth(2, al_car(Ops)), al_cdr(Ops)), V1, V2);
                false -> case (xa_air_v_op_tag(al_car(Ops)) =:= 'sw-arm') of
                    true -> xa_air_uiv_ops_mention_p(al_cons(al_nth(2, al_car(Ops)), al_cdr(Ops)), V1, V2);
                    false -> xa_air_uiv_ops_mention_p(al_cdr(Ops), V1, V2)
                end
            end
        end
    end.

%% Classify every instruction use of `iv` and `iv-bits` in `insts[i..n)`, failing closed on any unknown use.
% local
% -spec xa_air_uiv_chk_insts(any(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_uiv_chk_insts(Insts, I, N, Iv, IvBits, BackVar, Valtbl, Blks, StepOp, Sub8M, Cmps, Sars) ->
    case (I >= N) of
        true -> [StepOp, Sub8M, Cmps, Sars];
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            One = ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))),
            D0 = case al_truthy(One) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            HasIv = xa_air_uiv_ops_mention_p(Args, Iv, "__none__"),
            HasB = xa_air_uiv_ops_mention_p(Args, IvBits, "__none__"),
            case ((not al_truthy(HasIv)) andalso (not al_truthy(HasB))) of
                true -> xa_air_uiv_chk_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    Iv,
                    IvBits,
                    BackVar,
                    Valtbl,
                    Blks,
                    StepOp,
                    Sub8M,
                    Cmps,
                    Sars
                );
                false -> case (al_truthy(HasIv) andalso
                    (not al_truthy(HasB)) andalso
                    al_truthy(One) andalso
                    (D0 =:= IvBits) andalso
                    (Op =:= "l.val.bits")) of
                    true -> xa_air_uiv_chk_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Iv,
                        IvBits,
                        BackVar,
                        Valtbl,
                        Blks,
                        StepOp,
                        Sub8M,
                        Cmps,
                        Sars
                    );
                    false -> case al_truthy(HasIv) of
                        true -> nil;
                        false -> case (al_truthy(One) andalso
                            ((Op =:= "l.gt") orelse (Op =:= "l.ge") orelse (Op =:= "l.lt") orelse (Op =:= "l.le")) andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            al_pairp(al_cdr(Args)) andalso
                            (xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
                            (xa_air_v_op_arg1(al_nth(0, Args)) =:= IvBits) andalso
                            al_truthy(xa_air_uiv_fix_bits_p(al_nth(1, Args), Valtbl, Blks))) of
                            true -> xa_air_uiv_chk_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Iv,
                                IvBits,
                                BackVar,
                                Valtbl,
                                Blks,
                                StepOp,
                                Sub8M,
                                al_cons(al_cons(D0, al_nth(1, Args)), Cmps),
                                Sars
                            );
                            false -> case (al_truthy(One) andalso
                                (((Op =:= "l.sub") andalso
                                        (is_list(Args) andalso Args =/= []) andalso
                                        al_pairp(al_cdr(Args)) andalso
                                        (xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(0, Args)) =:= IvBits) andalso
                                        (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                                        (xa_air_v_op_arg1(al_nth(1, Args)) == 8)) orelse
                                    ((Op =:= "l.add") andalso
                                        (is_list(Args) andalso Args =/= []) andalso
                                        al_pairp(al_cdr(Args)) andalso
                                        (xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(0, Args)) =:= IvBits) andalso
                                        (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(1, Args)) =:= IvBits)))) of
                                true -> xa_air_uiv_chk_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    Iv,
                                    IvBits,
                                    BackVar,
                                    Valtbl,
                                    Blks,
                                    StepOp,
                                    al_cons(al_cons(D0, case (Op =:= "l.add") of
                                        true -> dbl;
                                        false -> sub1
                                    end), Sub8M),
                                    Cmps,
                                    Sars
                                );
                                false -> case (al_truthy(One) andalso
                                    (Op =:= "l.sar") andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    al_pairp(al_cdr(Args)) andalso
                                    (xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
                                    (xa_air_v_op_arg1(al_nth(0, Args)) =:= IvBits) andalso
                                    (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                                    (xa_air_v_op_arg1(al_nth(1, Args)) == 3)) of
                                    true -> xa_air_uiv_chk_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        Iv,
                                        IvBits,
                                        BackVar,
                                        Valtbl,
                                        Blks,
                                        StepOp,
                                        Sub8M,
                                        Cmps,
                                        al_cons(D0, Sars)
                                    );
                                    false -> case (al_truthy(One) andalso
                                        ((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
                                        (StepOp =:= nil orelse StepOp =:= []) andalso
                                        (is_list(Args) andalso Args =/= []) andalso
                                        al_pairp(al_cdr(Args)) andalso
                                        (xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(0, Args)) =:= IvBits) andalso
                                        al_truthy(xa_air_uiv_fix_bits_p(al_nth(1, Args), Valtbl, Blks)) andalso
                                        al_truthy(begin
                                            Bsite = xa_air_opt_licm_site(BackVar, Valtbl, Blks),
                                            ((not (Bsite =:= nil orelse Bsite =:= [])) andalso
                                                (not al_null(al_nth(1, Bsite))) andalso
                                                (al_str(xa_air_inst_op(al_nth(1, Bsite))) =:= "l.fix.word") andalso
                                                al_pairp(xa_air_inst_args(al_nth(1, Bsite))) andalso
                                                (xa_air_v_op_tag(al_car(xa_air_inst_args(al_nth(1, Bsite)))) =:= var) andalso
                                                (xa_air_v_op_arg1(al_car(xa_air_inst_args(al_nth(1, Bsite)))) =:= D0))
                                        end)) of
                                        true -> xa_air_uiv_chk_insts(
                                            Insts,
                                            al_wrap((I + 1)),
                                            N,
                                            Iv,
                                            IvBits,
                                            BackVar,
                                            Valtbl,
                                            Blks,
                                            al_cons(D0, al_nth(1, Args)),
                                            Sub8M,
                                            Cmps,
                                            Sars
                                        );
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Lookup `vn` in `sub8-m` alist `((name . kind) ...)`, returning `'sub1`/`'dbl` or nil.
% local
xa_air_uiv_sub8_kind(Vn, Sub8M) ->
    case (Sub8M =:= nil orelse Sub8M =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Sub8M)) =:= Vn) of
            true -> al_cdr(al_car(Sub8M));
            false -> xa_air_uiv_sub8_kind(Vn, al_cdr(Sub8M))
        end
    end.

% local
xa_air_uiv_sub8_names(Sub8M, Acc) ->
    case (Sub8M =:= nil orelse Sub8M =:= []) of
        true -> Acc;
        false -> xa_air_uiv_sub8_names(al_cdr(Sub8M), al_cons(al_car(al_car(Sub8M)), Acc))
    end.

%% Verify that every use of each `sub8` temp in `sub8-m` is strictly `(l.sar sub8 3)` (no other uses).
% local
% -spec xa_air_uiv_check_sub8s(any(), integer(), integer(), any(), any()) -> any().
xa_air_uiv_check_sub8s(Blks, B, Nb, Sub8M, SarM) ->
    case (B >= Nb) of
        true -> SarM;
        false ->
            Blk = al_at(Blks, B),
            Insts = xa_air_blk_insts(Blk),
            R = xa_air_uiv_chk_sub8_insts(Insts, 0, al_len(Insts), Sub8M, SarM),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false ->
                    Tm = xa_air_blk_term(Blk),
                    Targs = case (Tm =:= nil orelse Tm =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Tm)
                    end,
                    case al_truthy(xa_air_uiv_any_in_ops_p(Targs, xa_air_uiv_sub8_names(Sub8M, nil))) of
                        true -> nil;
                        false -> xa_air_uiv_check_sub8s(Blks, al_wrap((B + 1)), Nb, Sub8M, R)
                    end
            end
    end.

%% True when any variable name in list `vs` appears in operand list `ops`.
% local
xa_air_uiv_any_in_ops_p(Ops, Vs) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_uiv_ops_mention_p(Ops, al_car(Vs), "__none__")) of
            true -> true;
            false -> xa_air_uiv_any_in_ops_p(Ops, al_cdr(Vs))
        end
    end.

%% Verify every use of `sub8-m` variables in `insts[i..n)` is `(l.sar sub8 3)` and record dsts in `sar-m`.
% local
% -spec xa_air_uiv_chk_sub8_insts(any(), integer(), integer(), any(), any()) -> any().
xa_air_uiv_chk_sub8_insts(Insts, I, N, Sub8M, SarM) ->
    case (I >= N) of
        true -> SarM;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            Snames = xa_air_uiv_sub8_names(Sub8M, nil),
            case (not al_truthy(xa_air_uiv_any_in_ops_p(Args, Snames))) of
                true -> xa_air_uiv_chk_sub8_insts(Insts, al_wrap((I + 1)), N, Sub8M, SarM);
                false -> case ((is_list(Dsts) andalso Dsts =/= []) andalso
                    al_null(al_cdr(Dsts)) andalso
                    (Op =:= "l.sar") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    al_pairp(al_cdr(Args)) andalso
                    (xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
                    (not al_null(xa_air_uiv_sub8_kind(xa_air_v_op_arg1(al_nth(0, Args)), Sub8M))) andalso
                    (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_nth(1, Args)) == 3)) of
                    true -> xa_air_uiv_chk_sub8_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Sub8M,
                        al_put(SarM, xa_air_v_dst_name(al_car(Dsts)), xa_air_uiv_sub8_kind(xa_air_v_op_arg1(al_nth(0, Args)), Sub8M))
                    );
                    false -> nil
                end
            end
    end.

%% Count total mentions of `vn` across operand list `ops` (recursing into `blk-ref`/`sw-arm`).
% local
% -spec xa_air_uiv_count_ops(any(), any(), integer()) -> any().
xa_air_uiv_count_ops(Ops, Vn, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            case ((Tg =:= var) andalso (xa_air_v_op_arg1(Op) =:= Vn)) of
                true -> xa_air_uiv_count_ops(al_cdr(Ops), Vn, al_wrap((Acc + 1)));
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_uiv_count_ops(xa_append_fast(al_nth(2, Op), al_cdr(Ops)), Vn, Acc);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_uiv_count_ops(al_cons(al_nth(2, Op), al_cdr(Ops)), Vn, Acc);
                        false -> xa_air_uiv_count_ops(al_cdr(Ops), Vn, Acc)
                    end
                end
            end
    end.

%% Verify `vn` has zero instruction uses (except optionally `allow-dst`) and exact required terminator count `want-tc`.
% local
% -spec xa_air_uiv_single_use_p(any(), integer(), integer(), any(), any(), integer(), integer()) -> any().
xa_air_uiv_single_use_p(Blks, B, Nb, Vn, AllowDst, WantTc, Tc) ->
    case (B >= Nb) of
        true -> (Tc =:= WantTc);
        false ->
            Blk = al_at(Blks, B),
            Insts = xa_air_blk_insts(Blk),
            case (not al_truthy(xa_air_uiv_su_insts(Insts, 0, al_len(Insts), Vn, AllowDst))) of
                true -> nil;
                false ->
                    Tm = xa_air_blk_term(Blk),
                    AddC = case (Tm =:= nil orelse Tm =:= []) of
                        true -> 0;
                        false -> xa_air_uiv_count_ops(xa_air_term_args(Tm), Vn, 0)
                    end,
                    case (al_wrap((Tc + AddC)) > WantTc) of
                        true -> nil;
                        false -> xa_air_uiv_single_use_p(Blks, al_wrap((B + 1)), Nb, Vn, AllowDst, WantTc, al_wrap((Tc + AddC)))
                    end
            end
    end.

%% Verify no instruction in `insts[i..n)` uses `vn` except optionally the single instruction defining `allow-dst`.
% local
% -spec xa_air_uiv_su_insts(any(), integer(), integer(), any(), any()) -> any().
xa_air_uiv_su_insts(Insts, I, N, Vn, AllowDst) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            D0 = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            case (al_truthy(xa_air_uiv_ops_mention_p(xa_air_inst_args(Ins), Vn, "__none__")) andalso
                ((AllowDst =:= nil orelse AllowDst =:= []) orelse (not (D0 =:= AllowDst)))) of
                true -> nil;
                false -> xa_air_uiv_su_insts(Insts, al_wrap((I + 1)), N, Vn, AllowDst)
            end
    end.

%% Extract proven `(lo . hi)` untagged integer range for a `step-src` (`imm`, `pre-val`, `pre-bits`), or nil.
% local
xa_air_uiv_src_rng(Src, Valtbl) ->
    case (al_car(Src) =:= imm) of
        true -> al_cons(al_cdr(Src), al_cdr(Src));
        false -> case ((al_car(Src) =:= 'pre-val') andalso (xa_air_v_op_tag(al_cdr(Src)) =:= var)) of
            true -> xa_air_opt_kb_param_rng(xa_air_v_val_facts(xa_air_v_op_arg1(al_cdr(Src)), Valtbl));
            false -> nil
        end
    end.

%% True when alist `sub8-m` contains any `'dbl` `(l.add iv-bits iv-bits)` entry.
% local
xa_air_uiv_has_dbl_p(Sub8M) ->
    case (Sub8M =:= nil orelse Sub8M =:= []) of
        true -> nil;
        false -> case (al_cdr(al_car(Sub8M)) =:= dbl) of
            true -> true;
            false -> xa_air_uiv_has_dbl_p(al_cdr(Sub8M))
        end
    end.

%% Prove zero 61-bit wraparound for `iv - 1`, `iv + step`, `iv - step`, and (when `has-dbl`) 64-bit `2 * (iv * 8)` (`|iv| <= 2^59 - 1`).
% local
xa_air_uiv_nowrap_p(IvFs, StepSrc, Valtbl, HasDbl) ->
    Ir = xa_air_opt_kb_param_rng(IvFs),
    Sr = xa_air_uiv_src_rng(StepSrc, Valtbl),
    ((is_list(Ir) andalso Ir =/= []) andalso
        (is_list(Sr) andalso Sr =/= []) andalso
        ((al_car(Ir) - 1) >= -576460752303423488) andalso
        ((al_car(Ir) + al_car(Sr)) >= -576460752303423488) andalso
        ((al_cdr(Ir) + al_cdr(Sr)) =< 576460752303423487) andalso
        ((al_car(Ir) - al_cdr(Sr)) >= -576460752303423488) andalso
        ((al_cdr(Ir) - al_car(Sr)) =< 576460752303423487) andalso
        ((not al_truthy(HasDbl)) orelse
            ((al_car(Ir) >= -576460752303423487) andalso (al_cdr(Ir) =< 576460752303423487)))).

%% True when `opnd` is loop-invariant wrt loop header `hbid` (defined in `pre-bid` or an immediate, or `l.val.bits` of a
%% loop-invariant block param passed unchanged on the back-edge!).
% local
xa_air_uiv_inv_src(Opnd, PreBid, Hbid, Blks, Valtbl) ->
    Tg = xa_air_v_op_tag(Opnd),
    case (Tg =:= 'imm-i') of
        true -> al_cons(imm, al_div(xa_air_v_op_arg1(Opnd), 8));
        false -> case (Tg =:= var) of
            true -> Vn = xa_air_v_op_arg1(Opnd),
            Site = xa_air_opt_licm_site(Vn, Valtbl, Blks),
            case ((Site =:= nil orelse Site =:= []) orelse al_null(al_nth(1, Site))) of
                true -> nil;
                false ->
                    Ins = al_nth(1, Site),
                    SrcOp = al_car(xa_air_inst_args(Ins)),
                    Sbid = al_nth(0, Site),
                    case (not (xa_air_v_op_tag(SrcOp) =:= var)) of
                        true -> nil;
                        false -> case (Sbid =:= PreBid) of
                            true -> al_cons('pre-bits', Vn);
                            false -> Svn = xa_air_v_op_arg1(SrcOp),
                            Hblk = al_at(Blks, Hbid),
                            Hps = xa_air_blk_params(Hblk),
                            Idx = xa_air_uiv_bp_idx(Hps, Svn, 0),
                            case (Idx < 0) of
                                true -> nil;
                                false ->
                                    Eds = xa_air_uiv_in_edges(Blks, 0, al_len(Blks), al_str(xa_air_blk_name(Hblk)), Idx, nil),
                                    case ((xa_list_len(Eds) =:= 2) andalso
                                        (al_car(al_nth(0, Eds)) =:= PreBid) andalso
                                        (xa_air_v_op_tag(al_cdr(al_nth(1, Eds))) =:= var) andalso
                                        (xa_air_v_op_arg1(al_cdr(al_nth(1, Eds))) =:= Svn)) of
                                        true -> al_cons('pre-val', al_cdr(al_nth(0, Eds)));
                                        false -> nil
                                    end
                            end
                        end
                    end
            end;
            false -> nil
        end
    end.

%% Return 0-based index of parameter `nm` in `ps`, or -1 if absent.
% local
% -spec xa_air_uiv_bp_idx(any(), any(), integer()) -> any().
xa_air_uiv_bp_idx(Ps, Nm, I) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> -1;
        false -> case (xa_air_v_param_name(al_car(Ps)) =:= Nm) of
            true -> I;
            false -> xa_air_uiv_bp_idx(al_cdr(Ps), Nm, al_wrap((I + 1)))
        end
    end.

%% Emit preheader untagging `(val -> bits -> sar 3)` for a loop-invariant `inv-src`, returning `(opnd . insts-rev)`.
% local
xa_air_uiv_emit_pre(Src, Pfx, PreRev) ->
    case (al_car(Src) =:= imm) of
        true -> al_cons(['imm-i', al_cdr(Src)], PreRev);
        false -> case (al_car(Src) =:= 'pre-bits') of
            true -> Un = (Pfx ++ "_u"),
            I1 = xa_air_mk_inst([[Un, "i64"]], "l.sar", [[var, al_cdr(Src)], ['imm-i', 3]], nil, nil, nil),
            [[var, Un] | al_cons(I1, PreRev)];
            false -> Bn = (Pfx ++ "_b"),
            Un_1 = (Pfx ++ "_u"),
            I1_1 = xa_air_mk_inst([[Bn, "i64"]], "l.val.bits", [al_cdr(Src)], nil, nil, nil),
            I2 = xa_air_mk_inst([[Un_1, "i64"]], "l.sar", [[var, Bn], ['imm-i', 3]], nil, nil, nil),
            [[var, Un_1] | [I2 | al_cons(I1_1, PreRev)]]
        end
    end.

%% Rewrite instructions of one block for unboxed IV `iv_u`.
% local
% -spec xa_air_uiv_rw_insts(any(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_uiv_rw_insts(Insts, I, N, IvBits, IvU, AddVar, StepU, BackVar, Sub8M, SarM, CmpM, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            One = ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))),
            D0 = case al_truthy(One) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            case (al_truthy(One) andalso
                ((D0 =:= IvBits) orelse (D0 =:= BackVar) orelse (not al_null(xa_air_uiv_sub8_kind(D0, Sub8M))))) of
                true -> xa_air_uiv_rw_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    IvBits,
                    IvU,
                    AddVar,
                    StepU,
                    BackVar,
                    Sub8M,
                    SarM,
                    CmpM,
                    Acc
                );
                false -> case (al_truthy(One) andalso (D0 =:= AddVar)) of
                    true -> Nins = xa_air_mk_inst(Dsts, xa_air_inst_op(Ins), [[var, IvU], StepU], nil, xa_air_inst_src(Ins), nil),
                    xa_air_uiv_rw_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        IvBits,
                        IvU,
                        AddVar,
                        StepU,
                        BackVar,
                        Sub8M,
                        SarM,
                        CmpM,
                        al_cons(Nins, Acc)
                    );
                    false -> case (al_truthy(One) andalso (not al_null(maps:get(D0, SarM, nil)))) of
                        true -> Sk = maps:get(D0, SarM, nil),
                        Nins_1 = case (Sk =:= id) of
                            true -> xa_air_mk_inst(Dsts, "l.or", [[var, IvU], ['imm-i', 0]], nil, xa_air_inst_src(Ins), nil);
                            false -> case (Sk =:= dbl) of
                                true -> xa_air_mk_inst(Dsts, "l.add", [[var, IvU], [var, IvU]], nil, xa_air_inst_src(Ins), nil);
                                false -> xa_air_mk_inst(Dsts, "l.sub", [[var, IvU], ['imm-i', 1]], nil, xa_air_inst_src(Ins), nil)
                            end
                        end,
                        xa_air_uiv_rw_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            IvBits,
                            IvU,
                            AddVar,
                            StepU,
                            BackVar,
                            Sub8M,
                            SarM,
                            CmpM,
                            al_cons(Nins_1, Acc)
                        );
                        false -> case (al_truthy(One) andalso (not al_null(maps:get(D0, CmpM, nil)))) of
                            true -> Nins_2 = xa_air_mk_inst(
                                Dsts,
                                xa_air_inst_op(Ins),
                                [[var, IvU], maps:get(D0, CmpM, nil)],
                                nil,
                                xa_air_inst_src(Ins),
                                nil
                            ),
                            xa_air_uiv_rw_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                IvBits,
                                IvU,
                                AddVar,
                                StepU,
                                BackVar,
                                Sub8M,
                                SarM,
                                CmpM,
                                al_cons(Nins_2, Acc)
                            );
                            false -> xa_air_uiv_rw_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                IvBits,
                                IvU,
                                AddVar,
                                StepU,
                                BackVar,
                                Sub8M,
                                SarM,
                                CmpM,
                                al_cons(Ins, Acc)
                            )
                        end
                    end
                end
            end
    end.

%% Replace element at 0-based index `pos` in list `xs` with `v`.
% -spec xa_air_uiv_set_nth(any(), integer(), any(), any()) -> any().
xa_air_uiv_set_nth(Xs, Pos, V, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (Pos =:= 0) of
            true -> xa_air_uiv_set_nth(al_cdr(Xs), -1, V, al_cons(V, Acc));
            false -> xa_air_uiv_set_nth(al_cdr(Xs), al_wrap((Pos - 1)), V, al_cons(al_car(Xs), Acc))
        end
    end.

%% Rewrite terminator `tm` replacing arg `pos` on edges targeting `hname` with `new-op`.
% local
% -spec xa_air_uiv_rw_term(any(), any(), integer(), any()) -> any().
xa_air_uiv_rw_term(Tm, Hname, Pos, NewOp) ->
    case (Tm =:= nil orelse Tm =:= []) of
        true -> Tm;
        false ->
            xa_air_mk_term(
                xa_air_term_op(Tm),
                xa_air_uiv_rw_tops(xa_air_term_args(Tm), Hname, Pos, NewOp, nil),
                xa_air_term_src(Tm),
                xa_air_term_attrs(Tm)
            )
    end.

%% Replace arg `pos` in one `blk-ref` targeting `hname` with `new-op`.
% local
% -spec xa_air_uiv_rw_one_bref(any(), any(), integer(), any()) -> any().
xa_air_uiv_rw_one_bref(Op, Hname, Pos, NewOp) ->
    case ((xa_air_v_op_tag(Op) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(Op)) =:= Hname)) of
        true -> ['blk-ref', xa_air_v_op_arg1(Op), xa_air_uiv_set_nth(al_nth(2, Op), Pos, NewOp, nil)];
        false -> Op
    end.

%% Rewrite terminator operand list `ops` updating edges targeting `hname`.
% local
% -spec xa_air_uiv_rw_tops(any(), any(), integer(), any(), any()) -> any().
xa_air_uiv_rw_tops(Ops, Hname, Pos, NewOp, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            case (Tg =:= 'blk-ref') of
                true -> xa_air_uiv_rw_tops(
                    al_cdr(Ops),
                    Hname,
                    Pos,
                    NewOp,
                    al_cons(xa_air_uiv_rw_one_bref(Op, Hname, Pos, NewOp), Acc)
                );
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_uiv_rw_tops(
                        al_cdr(Ops),
                        Hname,
                        Pos,
                        NewOp,
                        al_cons(['sw-arm', al_nth(1, Op), xa_air_uiv_rw_one_bref(al_nth(2, Op), Hname, Pos, NewOp)], Acc)
                    );
                    false -> xa_air_uiv_rw_tops(al_cdr(Ops), Hname, Pos, NewOp, al_cons(Op, Acc))
                end
            end
    end.

%% Collect all variable names referenced inside relational facts across `fn` (params + insts).
% -spec xa_air_uiv_fact_refs(any(), any(), integer(), integer(), any()) -> any().
xa_air_uiv_fact_refs(Fn, Blks, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Blk = al_at(Blks, B),
            Insts = xa_air_blk_insts(Blk),
            _Th1 = Acc,
            _Th2 = xa_air_dbp_mark_pfacts(xa_air_blk_params(Blk), _Th1),
            _Th3 = xa_air_uiv_fact_refs_is(Insts, 0, al_len(Insts), _Th2),
            xa_air_uiv_fact_refs(Fn, Blks, al_wrap((B + 1)), Nb, _Th3)
    end.

%% Mark all strings/symbols inside instruction facts of `insts[i..n)` into `acc`.
% local
% -spec xa_air_uiv_fact_refs_is(any(), integer(), integer(), any()) -> any().
xa_air_uiv_fact_refs_is(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_uiv_fact_refs_is(
                Insts,
                al_wrap((I + 1)),
                N,
                xa_air_dbp_mark_facts(xa_air_inst_facts(al_at(Insts, I)), Acc)
            )
    end.

%% True when none of the variable names in `vs` appear in fact-reference map `fm`.
% local
xa_air_uiv_no_fact_refs_p(Vs, Fm) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Vs), Fm) of
            true -> nil;
            false -> xa_air_uiv_no_fact_refs_p(al_cdr(Vs), Fm)
        end
    end.

%% Insert bare `(l.sar iv-bits 3)` dsts into `sar-m` mapped to `'id`.
% local
xa_air_uiv_add_id_sars(Sars, M) ->
    case (Sars =:= nil orelse Sars =:= []) of
        true -> M;
        false -> xa_air_uiv_add_id_sars(al_cdr(Sars), al_put(M, al_car(Sars), id))
    end.

%% Attempt to unbox one tagged-fixnum IV parameter of a single-preheader loop header `hbid` in `fn`.
% local
% -spec xa_air_uiv_try_param(any(), any(), any(), any(), integer(), any()) -> any().
xa_air_uiv_try_param(Fn, Blks, Hbid, PreBid, Pos, Valtbl) ->
    Hblk = al_at(Blks, Hbid),
    Hname = al_str(xa_air_blk_name(Hblk)),
    P = al_nth(Pos, xa_air_blk_params(Hblk)),
    Iv = xa_air_v_param_name(P),
    IvFs = xa_air_v_param_facts(P),
    Eds = xa_air_uiv_in_edges(Blks, 0, al_len(Blks), Hname, Pos, nil),
    case (not ((al_str(xa_air_v_param_type(P)) =:= "val") andalso
        al_truthy(xa_air_v_has_fact_p(IvFs, "fix")) andalso
        (not maps:is_key(("uiv_" ++ Iv), Valtbl)) andalso
        (xa_list_len(Eds) =:= 2) andalso
        (al_car(al_nth(0, Eds)) =:= PreBid) andalso
        (xa_air_v_op_tag(al_cdr(al_nth(1, Eds))) =:= var))) of
        true -> nil;
        false ->
            InitOp = al_cdr(al_nth(0, Eds)),
            BackBid = al_car(al_nth(1, Eds)),
            BackVar = xa_air_v_op_arg1(al_cdr(al_nth(1, Eds))),
            Hinsts = xa_air_blk_insts(Hblk),
            IvBits = xa_air_uiv_find_vbits(Hinsts, 0, al_len(Hinsts), Iv),
            case ((IvBits =:= nil orelse IvBits =:= []) orelse
                (not al_truthy(xa_air_uiv_single_use_p(Blks, 0, al_len(Blks), BackVar, nil, 1, 0)))) of
                true -> nil;
                false ->
                    Ur = xa_air_uiv_check_uses(Blks, al_len(Blks), Iv, IvBits, BackVar, Valtbl),
                    case (Ur =:= nil orelse Ur =:= []) of
                        true -> nil;
                        false ->
                            AddVar = al_car(al_nth(0, Ur)),
                            StepOp = al_cdr(al_nth(0, Ur)),
                            Sub8M = al_nth(1, Ur),
                            Cmps = al_nth(2, Ur),
                            Sars = al_nth(3, Ur),
                            SarM0 = xa_air_uiv_check_sub8s(Blks, 0, al_len(Blks), Sub8M, #{}),
                            SarM = case (SarM0 =:= nil orelse SarM0 =:= []) of
                                true -> nil;
                                false -> xa_air_uiv_add_id_sars(Sars, SarM0)
                            end,
                            StepSrc = xa_air_uiv_inv_src(StepOp, PreBid, Hbid, Blks, Valtbl),
                            LimR = xa_air_uiv_build_cmps(Cmps, PreBid, Hbid, Blks, Valtbl, nil),
                            Frefs = xa_air_uiv_fact_refs(Fn, Blks, 0, al_len(Blks), xa_air_dbp_mark_pfacts(xa_air_fn_params(Fn), #{})),
                            case ((SarM =:= nil orelse SarM =:= []) orelse
                                (StepSrc =:= nil orelse StepSrc =:= []) orelse
                                (LimR =:= nil orelse LimR =:= []) orelse
                                (not al_truthy(xa_air_uiv_nowrap_p(IvFs, StepSrc, Valtbl, xa_air_uiv_has_dbl_p(Sub8M)))) orelse
                                (not al_truthy(xa_air_uiv_no_fact_refs_p(
                                    [Iv | [IvBits | [AddVar | al_cons(BackVar, xa_air_uiv_sub8_names(Sub8M, nil))]]],
                                    Frefs
                                ))) orelse
                                (not al_truthy(xa_air_uiv_fresh_names_p(Iv, al_cdr(LimR), Valtbl))) orelse
                                (not al_truthy(xa_air_uiv_single_use_p(Blks, 0, al_len(Blks), AddVar, BackVar, 0, 0)))) of
                                true -> nil;
                                false ->
                                    xa_air_uiv_apply(
                                        Fn,
                                        Blks,
                                        Hbid,
                                        PreBid,
                                        BackBid,
                                        Pos,
                                        Iv,
                                        IvBits,
                                        InitOp,
                                        AddVar,
                                        StepSrc,
                                        BackVar,
                                        Sub8M,
                                        SarM,
                                        LimR
                                    )
                            end
                    end
            end
    end.

%% Verify none of the synthesized `uiv*` temp names already exist in `valtbl`.
% local
xa_air_uiv_fresh_names_p(Iv, Lims, Valtbl) ->
    case (not maps:is_key(("uivi_" ++ (Iv ++ "_b")), Valtbl)) of
        true ->
            case (not maps:is_key(("uivi_" ++ (Iv ++ "_u")), Valtbl)) of
                true ->
                    case (not maps:is_key(("uivs_" ++ (Iv ++ "_b")), Valtbl)) of
                        true ->
                            case (not maps:is_key(("uivs_" ++ (Iv ++ "_u")), Valtbl)) of
                                true ->
                                    xa_air_uiv_fresh_lims_p(Iv, Lims, 0, Valtbl);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Verify synthesized limit temp names `uivl_<iv>_<k>_{b,u}` are absent from `valtbl`.
% local
% -spec xa_air_uiv_fresh_lims_p(any(), any(), integer(), any()) -> any().
xa_air_uiv_fresh_lims_p(Iv, Lims, K, Valtbl) ->
    case (Lims =:= nil orelse Lims =:= []) of
        true -> true;
        false ->
            Pfx = ("uivl_" ++ (Iv ++ ("_" ++ al_str(K)))),
            case (maps:is_key((Pfx ++ "_b"), Valtbl) orelse maps:is_key((Pfx ++ "_u"), Valtbl)) of
                true -> nil;
                false -> xa_air_uiv_fresh_lims_p(Iv, al_cdr(Lims), al_wrap((K + 1)), Valtbl)
            end
    end.

%% Find the single `l.val.bits(iv)` instruction defining `iv-bits` in `insts`.
% -spec xa_air_uiv_find_vbits(any(), integer(), integer(), any()) -> any().
xa_air_uiv_find_vbits(Insts, I, N, Iv) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            case ((al_str(xa_air_inst_op(Ins)) =:= "l.val.bits") andalso
                (is_list(Dsts) andalso Dsts =/= []) andalso
                al_null(al_cdr(Dsts)) andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                (xa_air_v_op_arg1(al_car(Args)) =:= Iv)) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> xa_air_uiv_find_vbits(Insts, al_wrap((I + 1)), N, Iv)
            end
    end.

%% Collect loop-invariant `inv-src` descriptors for every comparison limit in `cmps`.
% local
xa_air_uiv_build_cmps(Cmps, PreBid, Hbid, Blks, Valtbl, Acc) ->
    case (Cmps =:= nil orelse Cmps =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Src = xa_air_uiv_inv_src(al_cdr(al_car(Cmps)), PreBid, Hbid, Blks, Valtbl),
            case (Src =:= nil orelse Src =:= []) of
                true -> nil;
                false ->
                    xa_air_uiv_build_cmps(
                        al_cdr(Cmps),
                        PreBid,
                        Hbid,
                        Blks,
                        Valtbl,
                        al_cons(al_cons(al_car(al_car(Cmps)), Src), Acc)
                    )
            end
    end.

%% Apply the verified tagged-IV unboxing transformation and run `xa-air-opt-l-fn-pre` to fold offsets.
% local
xa_air_uiv_apply(Fn, Blks, Hbid, PreBid, BackBid, Pos, Iv, IvBits, InitOp, AddVar, StepSrc, BackVar, Sub8M, SarM, LimR) ->
    Hblk = al_at(Blks, Hbid),
    Hname = al_str(xa_air_blk_name(Hblk)),
    Pblk = al_at(Blks, PreBid),
    Pinsts = xa_air_blk_insts(Pblk),
    IvU = ("uiv_" ++ Iv),
    R0 = xa_air_uiv_emit_pre(
        al_cons('pre-val', InitOp),
        ("uivi_" ++ Iv),
        xa_air_opt_gvn_prefix(Pinsts, 0, al_len(Pinsts), nil)
    ),
    InitU = al_car(R0),
    R1 = xa_air_uiv_emit_pre(StepSrc, ("uivs_" ++ Iv), al_cdr(R0)),
    StepU = al_car(R1),
    R2 = xa_air_uiv_emit_lims(al_cdr(LimR), Iv, 0, al_cdr(R1), #{}),
    PreInsts = xa_air_list_to_vec(lists:reverse(al_car(R2))),
    CmpM = al_cdr(R2),
    Nb = al_len(Blks),
    Nblks = xa_air_uiv_rw_blks(
        Blks,
        0,
        Nb,
        Hbid,
        PreBid,
        BackBid,
        Hname,
        Pos,
        PreInsts,
        InitU,
        IvU,
        IvBits,
        AddVar,
        StepU,
        BackVar,
        Sub8M,
        SarM,
        CmpM,
        nil
    ),
    xa_air_opt_l_fn_pre(xa_air_opt_rebuild_fn(Fn, Nblks)).

%% Emit preheader untagging for each comparison limit with separated `uivl_<iv>_<k>` names.
% local
% -spec xa_air_uiv_emit_lims(any(), any(), integer(), any(), any()) -> any().
xa_air_uiv_emit_lims(Lims, Iv, K, PreRev, CmpM) ->
    case (Lims =:= nil orelse Lims =:= []) of
        true -> al_cons(PreRev, CmpM);
        false ->
            R = xa_air_uiv_emit_pre(al_cdr(al_car(Lims)), ("uivl_" ++ (Iv ++ ("_" ++ al_str(K)))), PreRev),
            xa_air_uiv_emit_lims(
                al_cdr(Lims),
                Iv,
                al_wrap((K + 1)),
                al_cdr(R),
                al_put(CmpM, al_car(al_car(Lims)), al_car(R))
            )
    end.

%% Rebuild all blocks replacing `iv` with `iv-u` and updating preheader/latch edges.
% local
% -spec xa_air_uiv_rw_blks(any(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_uiv_rw_blks(Blks, B, Nb, Hbid, PreBid, BackBid, Hname, Pos, PreInsts, InitU, IvU, IvBits, AddVar, StepU, BackVar, Sub8M, SarM, CmpM, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blks, B),
            Nbp = case (B =:= Hbid) of
                true -> xa_air_uiv_set_nth(xa_air_blk_params(Blk), Pos, [IvU, "i64", nil], nil);
                false -> xa_air_blk_params(Blk)
            end,
            Nins = case (B =:= PreBid) of
                true -> PreInsts;
                false ->
                    xa_air_uiv_rw_insts(
                        xa_air_blk_insts(Blk),
                        0,
                        al_len(xa_air_blk_insts(Blk)),
                        IvBits,
                        IvU,
                        AddVar,
                        StepU,
                        BackVar,
                        Sub8M,
                        SarM,
                        CmpM,
                        nil
                    )
            end,
            Tm = xa_air_blk_term(Blk),
            Ntm = case (B =:= PreBid) of
                true -> xa_air_uiv_rw_term(Tm, Hname, Pos, InitU);
                false -> case (B =:= BackBid) of
                    true -> xa_air_uiv_rw_term(Tm, Hname, Pos, [var, AddVar]);
                    false -> Tm
                end
            end,
            xa_air_uiv_rw_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Hbid,
                PreBid,
                BackBid,
                Hname,
                Pos,
                PreInsts,
                InitU,
                IvU,
                IvBits,
                AddVar,
                StepU,
                BackVar,
                Sub8M,
                SarM,
                CmpM,
                al_cons(xa_air_mk_blk(B, xa_air_blk_name(Blk), Nbp, Nins, Ntm, xa_air_blk_attrs(Blk)), Acc)
            )
    end.

%% Scan `fn` for eligible non-handler, non-inst-targeted `loop-header` blocks with single preheader (`b - 1`).
xa_air_opt_unbox_tag_iv_fn(Fn) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    case (Nb < 3) of
        true -> Fn;
        false ->
            xa_air_uiv_scan_blks(
                Fn,
                Blks,
                1,
                Nb,
                xa_air_fn_valtbl(Fn),
                xa_air_dbp_inst_tgts_blks(Blks, 0, Nb, #{})
            )
    end.

%% Walk blocks `b..nb-1` looking for one unboxable tagged-fixnum IV.
% local
% -spec xa_air_uiv_scan_blks(any(), any(), integer(), integer(), any(), any()) -> any().
xa_air_uiv_scan_blks(Fn, Blks, B, Nb, Valtbl, InstTgts) ->
    case (B >= Nb) of
        true -> Fn;
        false ->
            Blk = al_at(Blks, B),
            Bn = al_str(xa_air_blk_name(Blk)),
            Pblk = al_at(Blks, al_wrap((B - 1))),
            Ptm = xa_air_blk_term(Pblk),
            PreOk = case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "loop-header")) of
                true ->
                    ((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) andalso
                        (not maps:is_key(Bn, InstTgts)) andalso
                        (not (Ptm =:= nil orelse Ptm =:= [])) andalso
                        (al_str(xa_air_term_op(Ptm)) =:= "jump") andalso
                        al_pairp(xa_air_term_args(Ptm)) andalso
                        (al_str(xa_air_v_op_arg1(al_car(xa_air_term_args(Ptm)))) =:= Bn));
                false -> nil
            end,
            Hit = case al_truthy(PreOk) of
                true -> xa_air_uiv_scan_ps(Fn, Blks, B, al_wrap((B - 1)), 0, xa_list_len(xa_air_blk_params(Blk)), Valtbl);
                false -> nil
            end,
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_air_uiv_scan_blks(Fn, Blks, al_wrap((B + 1)), Nb, Valtbl, InstTgts);
                false -> Hit
            end
    end.

%% Try unboxing each parameter `p..np-1` of header `hbid`.
% local
% -spec xa_air_uiv_scan_ps(any(), any(), any(), any(), integer(), integer(), any()) -> any().
xa_air_uiv_scan_ps(Fn, Blks, Hbid, PreBid, P, Np, Valtbl) ->
    case (P >= Np) of
        true -> nil;
        false ->
            R = xa_air_uiv_try_param(Fn, Blks, Hbid, PreBid, P, Valtbl),
            case (R =:= nil orelse R =:= []) of
                true -> xa_air_uiv_scan_ps(Fn, Blks, Hbid, PreBid, al_wrap((P + 1)), Np, Valtbl);
                false -> R
            end
    end.

%% Detect strictly length-preserving functions `fn`: every `ret` returns a vector provably sharing entry param 0's length.
% local
% -spec xa_air_ipa_lr_lpres_insts(any(), integer(), integer(), any(), any()) -> any().
xa_air_ipa_lr_lpres_insts(Insts, I, N, Fname, St) ->
    case (I >= N) of
        true -> St;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            One = ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))),
            D0 = case al_truthy(One) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            Keep = case (not al_truthy(One)) of
                true -> nil;
                false -> case (((Op =:= "l.copy") orelse (Op =:= "h.refine")) andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                    true -> maps:is_key(xa_air_v_op_arg1(al_car(Args)), St);
                    false -> case ((Op =:= "call.rt") andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        al_pairp(al_cdr(Args)) andalso
                        (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') andalso
                        al_truthy(xa_air_ipa_lr_set_rt_p(al_str(xa_air_v_op_arg1(al_car(Args))))) andalso
                        (xa_air_v_op_tag(al_nth(1, Args)) =:= var)) of
                        true -> maps:is_key(xa_air_v_op_arg1(al_nth(1, Args)), St);
                        false -> case (((Op =:= "call") orelse (Op =:= "call.u")) andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            al_pairp(al_cdr(Args)) andalso
                            (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') andalso
                            (al_str(xa_air_v_op_arg1(al_car(Args))) =:= Fname) andalso
                            (xa_air_v_op_tag(al_nth(1, Args)) =:= var)) of
                            true -> maps:is_key(xa_air_v_op_arg1(al_nth(1, Args)), St);
                            false -> nil
                        end
                    end
                end
            end,
            St1 = case al_truthy(Keep) of
                true -> al_put(St, D0, true);
                false -> case (D0 =:= nil orelse D0 =:= []) of
                    true -> St;
                    false -> case maps:is_key(D0, St) of
                        true -> maps:remove(D0, St);
                        false -> St
                    end
                end
            end,
            xa_air_ipa_lr_lpres_insts(Insts, al_wrap((I + 1)), N, Fname, St1)
    end.

% local
xa_air_ipa_lr_lpres_edge(Ref, Blks, Blkidx, St, Bmap) ->
    case (not ((is_list(Ref) andalso Ref =/= []) andalso (al_car(Ref) =:= 'blk-ref'))) of
        true -> Bmap;
        false ->
            Ti = maps:get(al_nth(1, Ref), Blkidx, nil),
            Eargs = al_nth(2, Ref),
            case (Ti =:= nil orelse Ti =:= []) of
                true -> Bmap;
                false -> xa_air_ipa_lr_lpres_merge_bps(Ti, xa_air_blk_params(al_at(Blks, Ti)), Eargs, St, 0, Bmap)
            end
    end.

% local
% -spec xa_air_ipa_lr_lpres_merge_bps(any(), any(), any(), any(), integer(), any()) -> any().
xa_air_ipa_lr_lpres_merge_bps(Ti, Bps, Eargs, St, J, Bmap) ->
    case (Bps =:= nil orelse Bps =:= []) of
        true -> Bmap;
        false ->
            K = (al_str(Ti) ++ ":" ++ al_str(J)),
            Ok = ((is_list(Eargs) andalso Eargs =/= []) andalso
                (xa_air_v_op_tag(al_car(Eargs)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_car(Eargs)), St)),
            Cur = maps:get(K, Bmap, nil),
            Nv = case (Cur =:= bad) of
                true -> bad;
                false -> case al_truthy(Ok) of
                    true -> ok;
                    false -> bad
                end
            end,
            xa_air_ipa_lr_lpres_merge_bps(
                Ti,
                al_cdr(Bps),
                case (is_list(Eargs) andalso Eargs =/= []) of
                    true -> al_cdr(Eargs);
                    false -> nil
                end,
                St,
                al_wrap((J + 1)),
                al_put(Bmap, K, Nv)
            )
    end.

% local
% -spec xa_air_ipa_lr_lpres_load_bps(any(), any(), integer(), any(), any()) -> any().
xa_air_ipa_lr_lpres_load_bps(Ti, Bps, J, Bmap, St) ->
    case (Bps =:= nil orelse Bps =:= []) of
        true -> St;
        false ->
            Pn = xa_air_v_param_name(al_car(Bps)),
            V = maps:get((al_str(Ti) ++ ":" ++ al_str(J)), Bmap, nil),
            St1 = case (V =:= ok) of
                true -> al_put(St, Pn, true);
                false -> case maps:is_key(Pn, St) of
                    true -> maps:remove(Pn, St);
                    false -> St
                end
            end,
            xa_air_ipa_lr_lpres_load_bps(Ti, al_cdr(Bps), al_wrap((J + 1)), Bmap, St1)
    end.

% local
xa_air_ipa_lr_lpres_pass(Rpo, Idom, Blks, Blkidx, Fname, P0nm, Bmap, ExM, OkP, RetSeen) ->
    case ((Rpo =:= nil orelse Rpo =:= []) orelse (not al_truthy(OkP))) of
        true -> [OkP, Bmap, RetSeen];
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blks, B),
            case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) of
                true -> [nil, Bmap, nil];
                false ->
                    DomSt = case (B =:= 0) of
                        true ->
                            case (maps:get("0:0", Bmap, nil) =:= bad) of
                                true -> #{};
                                false -> al_put(#{}, P0nm, true)
                            end;
                        false ->
                            D = maps:get(B, Idom, nil),
                            case (D =:= nil orelse D =:= []) of
                                true -> #{};
                                false ->
                                    S = maps:get(D, ExM, nil),
                                    case (S =:= nil orelse S =:= []) of
                                        true -> #{};
                                        false -> S
                                    end
                            end
                    end,
                    St0 = case (B =:= 0) of
                        true -> DomSt;
                        false -> xa_air_ipa_lr_lpres_load_bps(B, xa_air_blk_params(Blk), 0, Bmap, DomSt)
                    end,
                    Insts = xa_air_blk_insts(Blk),
                    St1 = xa_air_ipa_lr_lpres_insts(Insts, 0, al_len(Insts), Fname, St0),
                    Ex1 = al_put(ExM, B, St1),
                    Term = xa_air_blk_term(Blk),
                    Top = case (Term =:= nil orelse Term =:= []) of
                        true -> "";
                        false -> al_str(xa_air_term_op(Term))
                    end,
                    Targs = case (Term =:= nil orelse Term =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Term)
                    end,
                    case ((Top =:= "jump") andalso (is_list(Targs) andalso Targs =/= [])) of
                        true -> xa_air_ipa_lr_lpres_pass(
                            al_cdr(Rpo),
                            Idom,
                            Blks,
                            Blkidx,
                            Fname,
                            P0nm,
                            xa_air_ipa_lr_lpres_edge(al_car(Targs), Blks, Blkidx, St1, Bmap),
                            Ex1,
                            true,
                            RetSeen
                        );
                        false -> case ((Top =:= "br") andalso (xa_list_len(Targs) >= 3)) of
                            true -> Bm1 = xa_air_ipa_lr_lpres_edge(al_nth(1, Targs), Blks, Blkidx, St1, Bmap),
                            Bm2 = xa_air_ipa_lr_lpres_edge(al_nth(2, Targs), Blks, Blkidx, St1, Bm1),
                            xa_air_ipa_lr_lpres_pass(al_cdr(Rpo), Idom, Blks, Blkidx, Fname, P0nm, Bm2, Ex1, true, RetSeen);
                            false -> case (Top =:= "ret") of
                                true -> Rok = ((is_list(Targs) andalso Targs =/= []) andalso
                                    al_null(al_cdr(Targs)) andalso
                                    (xa_air_v_op_tag(al_car(Targs)) =:= var) andalso
                                    maps:is_key(xa_air_v_op_arg1(al_car(Targs)), St1)),
                                xa_air_ipa_lr_lpres_pass(al_cdr(Rpo), Idom, Blks, Blkidx, Fname, P0nm, Bmap, Ex1, Rok, true);
                                false -> case (((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) andalso
                                    (is_list(Targs) andalso Targs =/= []) andalso
                                    al_pairp(al_cdr(Targs)) andalso
                                    (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym') andalso
                                    (al_str(xa_air_v_op_arg1(al_car(Targs))) =:= Fname) andalso
                                    (xa_air_v_op_tag(al_nth(1, Targs)) =:= var) andalso
                                    maps:is_key(xa_air_v_op_arg1(al_nth(1, Targs)), St1)) of
                                    true -> xa_air_ipa_lr_lpres_pass(al_cdr(Rpo), Idom, Blks, Blkidx, Fname, P0nm, Bmap, Ex1, true, RetSeen);
                                    false -> case ((Top =:= "trap") orelse (Top =:= "unreachable")) of
                                        true -> xa_air_ipa_lr_lpres_pass(al_cdr(Rpo), Idom, Blks, Blkidx, Fname, P0nm, Bmap, Ex1, true, RetSeen);
                                        false -> [nil, Bmap, nil]
                                    end
                                end
                            end
                        end
                    end
            end
    end.

% local
% -spec xa_air_ipa_lr_lpres_fp(any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_ipa_lr_lpres_fp(Rpo, Idom, Blks, Blkidx, Fname, P0nm, Bmap, Rem) ->
    case (Rem =< 0) of
        true -> nil;
        false ->
            R = xa_air_ipa_lr_lpres_pass(Rpo, Idom, Blks, Blkidx, Fname, P0nm, Bmap, #{}, true, nil),
            case (not al_truthy(al_nth(0, R))) of
                true -> nil;
                false -> case (al_nth(1, R) =:= Bmap) of
                    true -> al_nth(2, R);
                    false -> xa_air_ipa_lr_lpres_fp(Rpo, Idom, Blks, Blkidx, Fname, P0nm, al_nth(1, R), al_wrap((Rem - 1)))
                end
            end
    end.

xa_air_ipa_lr_lpres(Fns, Pris, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            Nm = al_str(xa_air_fn_name(Fn)),
            Blks = xa_air_fn_blocks(Fn),
            Pi = maps:get(Nm, Pris, nil),
            B0 = case (al_len(Blks) > 0) of
                true -> al_at(Blks, 0);
                false -> nil
            end,
            Ps = case (B0 =:= nil orelse B0 =:= []) of
                true -> nil;
                false -> xa_air_blk_params(B0)
            end,
            P0 = case (is_list(Ps) andalso Ps =/= []) of
                true -> al_car(Ps);
                false -> nil
            end,
            Ok = case (not (Pi =:= nil orelse Pi =:= [])) of
                true ->
                    case (al_len(al_nth(3, Pi)) =:= 0) of
                        true ->
                            case (not (P0 =:= nil orelse P0 =:= [])) of
                                true ->
                                    case al_truthy(xa_air_dp_vec_kind_p(xa_air_v_param_facts(P0))) of
                                        true ->
                                            xa_air_ipa_lr_lpres_fp(
                                                al_nth(0, Pi),
                                                al_nth(1, Pi),
                                                Blks,
                                                xa_air_fn_blkidx(Fn),
                                                Nm,
                                                xa_air_v_param_name(P0),
                                                #{},
                                                8
                                            );
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_ipa_lr_lpres(
                al_cdr(Fns),
                Pris,
                case al_truthy(Ok) of
                    true -> al_put(Acc, Nm, 0);
                    false -> Acc
                end
            )
    end.

%% Stamp converged `(len-is K)` and `(range lo hi)` onto direct `call`/`call.u` dsts returning known-length/range values.
% -spec xa_air_ipa_lr_stamp_insts(any(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_ipa_lr_stamp_insts(Insts, I, N, Rlen, Rrng, Acc, Chg) ->
    case (I >= N) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Insts
end, Chg);
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            Fs0 = xa_air_inst_facts(Ins),
            IsDc = ((is_list(Dsts) andalso Dsts =/= []) andalso
                al_null(al_cdr(Dsts)) andalso
                ((Op =:= "call") orelse (Op =:= "call.u")) andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')),
            Tgt = case al_truthy(IsDc) of
                true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                false -> nil
            end,
            Lv = case (al_truthy(IsDc) andalso
                al_truthy(xa_air_dp_vec_kind_p(Fs0)) andalso
                al_null(xa_air_dp_len_is_fact(Fs0))) of
                true -> maps:get(Tgt, Rlen, nil);
                false -> nil
            end,
            AddL = ((is_list(Lv) andalso Lv =/= []) andalso (al_car(Lv) =:= len)),
            Fs1 = case al_truthy(AddL) of
                true -> al_cons(["len-is", al_cdr(Lv)], Fs0);
                false -> Fs0
            end,
            Rv = case (al_truthy(IsDc) andalso al_truthy(xa_air_v_has_fact_p(Fs1, "fix"))) of
                true -> maps:get(Tgt, Rrng, nil);
                false -> nil
            end,
            Rr = case (is_list(Rv) andalso Rv =/= []) of
                true ->
                    Rlo = case al_null(al_car(Rv)) of
                        true -> -1152921504606846976;
                        false -> al_car(Rv)
                    end,
                    Rhi = case al_null(al_cdr(Rv)) of
                        true -> 1152921504606846975;
                        false -> al_cdr(Rv)
                    end,
                    case ((Rlo =< Rhi) andalso ((Rlo > -1152921504606846976) orelse (Rhi < 1152921504606846975))) of
                        true -> xa_air_ipa_lr_add_rng(Fs1, Rlo, Rhi);
                        false -> [Fs1]
                    end;
                false -> [Fs1]
            end,
            Ichg = case AddL of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(Rr) end,
            Nins = case al_truthy(Ichg) of
                true ->
                    xa_air_mk_inst(
                        Dsts,
                        xa_air_inst_op(Ins),
                        Args,
                        al_car(Rr),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    );
                false -> Ins
            end,
            Nacc = case al_truthy(Chg) of
                true -> al_cons(Nins, Acc);
                false -> case al_truthy(Ichg) of
                    true -> al_cons(Nins, xa_air_opt_gvn_prefix(Insts, 0, I, nil));
                    false -> nil
                end
            end,
            xa_air_ipa_lr_stamp_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Rlen,
                Rrng,
                Nacc,
                case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Ichg end
            )
    end.

%% Pointwise intersection `m-old ∩ m-new` for sound Cousot narrowing `X_{k+1} = X_k ∩ F(X_k)`.
xa_air_ipa_lr_narrow_inter(Ks, MOld, MNew, Out) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Out;
        false ->
            K = al_car(Ks),
            Ov = maps:get(K, MOld, nil),
            Nv = maps:get(K, MNew, nil),
            case ((Ov =:= nil orelse Ov =:= []) orelse (Ov =:= bot)) of
                true -> xa_air_ipa_lr_narrow_inter(al_cdr(Ks), MOld, MNew, Out);
                false -> case ((Nv =:= nil orelse Nv =:= []) orelse (Nv =:= bot)) of
                    true -> xa_air_ipa_lr_narrow_inter(al_cdr(Ks), MOld, MNew, al_put(Out, K, Ov));
                    false -> case (Nv =:= top) of
                        true -> xa_air_ipa_lr_narrow_inter(al_cdr(Ks), MOld, MNew, al_put(Out, K, Ov));
                        false -> case (Ov =:= top) of
                            true -> xa_air_ipa_lr_narrow_inter(al_cdr(Ks), MOld, MNew, al_put(Out, K, Nv));
                            false -> case ((is_list(Ov) andalso Ov =/= []) andalso (is_list(Nv) andalso Nv =/= [])) of
                                true -> Lo = case al_null(al_car(Ov)) of
                                    true -> al_car(Nv);
                                    false -> case al_null(al_car(Nv)) of
                                        true -> al_car(Ov);
                                        false -> case (al_car(Nv) > al_car(Ov)) of
                                            true -> al_car(Nv);
                                            false -> al_car(Ov)
                                        end
                                    end
                                end,
                                Hi = case al_null(al_cdr(Ov)) of
                                    true -> al_cdr(Nv);
                                    false -> case al_null(al_cdr(Nv)) of
                                        true -> al_cdr(Ov);
                                        false -> case (al_cdr(Nv) < al_cdr(Ov)) of
                                            true -> al_cdr(Nv);
                                            false -> al_cdr(Ov)
                                        end
                                    end
                                end,
                                case al_truthy(xa_air_ipa_lr_rng_ok_p(Lo, Hi)) of
                                    true -> xa_air_ipa_lr_narrow_inter(al_cdr(Ks), MOld, MNew, al_put(Out, K, al_cons(Lo, Hi)));
                                    false -> nil
                                end;
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Box-forwarding fixtures, part 1: unboxes of a raw parameter's box in two blocks (forwarded, box deleted), a
%% value-only re-box of a proven `f64` join parameter (replaced), the same re-box returned, consed or `eq`-compared
%% (kept), and a re-box of a parameter not proven `f64` (kept with its unbox). Each re-boxed value is a parameter of a
%% block the entry jumps to, so only the identity and proof rules can keep its box.
xa_air_sroa_st_bx_src_a() ->
    Hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n",
    Rb = "      (= (u f64) (h.f64.unbox v))\n      (= (b val) (h.f64.box u) (facts (kind f64)))\n",
    E1 = ("    (block entry ((v0 val ((kind f64))))\n      (jump k v0))\n    (block k ((v val ((kind f64))))\n" ++ Rb),
    E2 = "      (jump k v0))\n    (block k ((v val",
    ("  (func bx_fwd ((x f64) (c b1)) -> (f64)\n" ++ Hd ++ "    (block entry ((x f64) (c b1))\n" ++ "      (= (b val) (h.f64.box x) (facts (kind f64)))\n      (br c l r))\n" ++ "    (block l ()\n      (= (u f64) (h.f64.unbox b))\n      (ret u))\n" ++ "    (block r ()\n      (= (u2 f64) (h.f64.unbox b))\n      (ret u2)))\n" ++ "  (func bx_rebox ((v0 val ((kind f64))) (w val ((kind f64)))) -> (val)\n" ++ Hd ++ "    (block entry ((v0 val ((kind f64))) (w val ((kind f64))))\n" ++ E2 ++ " ((kind f64))))\n" ++ Rb ++ "      (= (r val) (call.rt (sym rt_b_f64_add) b w))\n      (ret r)))\n" ++ "  (func bx_ret ((v0 val ((kind f64)))) -> (val)\n" ++ Hd ++ E1 ++ "      (ret b)))\n" ++ "  (func bx_cons ((v0 val ((kind f64)))) -> (val)\n" ++ Hd ++ E1 ++ "      (= (p val) (h.cons b v))\n      (ret p)))\n" ++ "  (func bx_eq ((v0 val ((kind f64)))) -> (val)\n" ++ Hd ++ E1 ++ "      (= (e b1) (h.eq b v))\n      (br e y n))\n" ++ "    (block y ()\n      (= (t1 val) (h.const t))\n      (ret t1))\n" ++ "    (block n ()\n      (= (n1 val) (h.const nil))\n      (ret n1)))\n" ++ "  (func bx_unproven ((v0 val) (w val ((kind f64)))) -> (val)\n" ++ Hd ++ "    (block entry ((v0 val) (w val ((kind f64))))\n" ++ E2 ++ "))\n" ++ Rb ++ "      (= (r val) (call.rt (sym rt_b_f64_add) b w))\n      (ret r)))\n").

%% Box-forwarding fixtures, part 2: re-boxes merged at a join whose parameter only feeds an `f64` multiply (replaced)
%% or is returned (kept), an unbox through an `h.check` alias (forwarded), a two-level box chain (forwarded to the raw
%% value), an unbox of a re-box re-targeted to the boxed source in its own block, the re-box of a checked field read
%% (not raw-available: kept, its unbox not re-targeted), and the same chain without `loop-opt` (untouched).
xa_air_sroa_st_bx_src_b() ->
    Hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n",
    Arms = ("    (block entry ((v0 val ((kind f64))) (w0 val ((kind f64))) (c b1))\n      (jump k v0 w0))\n" ++ "    (block k ((v val ((kind f64))) (w val ((kind f64))))\n      (br c l r))\n" ++ "    (block l ()\n      (= (u1 f64) (h.f64.unbox v))\n      (= (b1 val) (h.f64.box u1))\n      (jump j b1))\n" ++ "    (block r ()\n      (= (u2 f64) (h.f64.unbox w))\n      (= (b2 val) (h.f64.box u2))\n      (jump j b2))\n"),
    Chain = ("    (block entry ((x f64))\n      (= (b1 val) (h.f64.box x))\n      (= (u1 f64) (h.f64.unbox b1))\n" ++ "      (= (b2 val) (h.f64.box u1))\n      (jump j))\n" ++ "    (block j ()\n      (= (u2 f64) (h.f64.unbox b2))\n      (ret u2)))\n"),
    ("  (func bx_join ((v0 val ((kind f64))) (w0 val ((kind f64))) (c b1)) -> (f64)\n" ++ Hd ++ Arms ++ "    (block j ((p val))\n      (= (s val) (call.rt (sym rt_b_f64_mul) p p))\n      (= (o f64) (h.f64.unbox s))\n" ++ "      (ret o)))\n" ++ "  (func bx_join_ret ((v0 val ((kind f64))) (w0 val ((kind f64))) (c b1)) -> (val)\n" ++ Hd ++ Arms ++ "    (block j ((p val))\n      (ret p)))\n" ++ "  (func bx_alias ((x f64)) -> (f64)\n" ++ Hd ++ "    (block entry ((x f64))\n" ++ "      (= (b val) (h.f64.box x) (facts (kind f64)))\n      (= (c val) (h.check (kind f64) b))\n" ++ "      (= (u f64) (h.f64.unbox c))\n      (ret u)))\n" ++ "  (func bx_chain ((x f64)) -> (f64)\n" ++ Hd ++ Chain ++ "  (func bx_retarget ((v0 val) (c b1)) -> (f64)\n" ++ Hd ++ "    (block entry ((v0 val) (c b1))\n      (jump k v0))\n" ++ "    (block k ((v val))\n      (= (u f64) (h.f64.unbox v))\n      (= (b val) (h.f64.box u))\n      (br c l r))\n" ++ "    (block l ()\n      (= (u2 f64) (h.f64.unbox b))\n      (ret u2))\n    (block r ()\n      (ret u)))\n" ++ "  (func bx_loaded ((p val) (w val ((kind f64))) (c b1)) -> (f64)\n" ++ Hd ++ "    (block entry ((p val) (w val ((kind f64))) (c b1))\n" ++ "      (= (f val) (l.load (type val) p (i 19)))\n      (= (g val) (h.check (kind f64) f))\n" ++ "      (= (u f64) (h.f64.unbox g))\n      (= (b val) (h.f64.box u) (facts (kind f64)))\n      (br c l r))\n" ++ "    (block l ()\n      (= (s val) (call.rt (sym rt_b_f64_add) b w))\n      (= (o f64) (h.f64.unbox s))\n      (ret o))\n" ++ "    (block r ()\n      (= (u2 f64) (h.f64.unbox b))\n      (ret u2)))\n" ++ "  (func bx_noattr ((x f64)) -> (f64)\n    (attrs (effects read write alloc move hp trap div))\n" ++ Chain).

%% Text of the chained value-only re-boxes `u_i = unbox b_(i-1)`, `b_i = box u_i` for `i` from `i` to `n`.
xa_air_sroa_st_bx_chain(I, N, Acc) ->
    case (I > N) of
        true -> Acc;
        false ->
            xa_air_sroa_st_bx_chain(
                al_wrap((I + 1)),
                N,
                (Acc ++ "      (= (u" ++ al_str(I) ++ " f64) (h.f64.unbox b" ++ al_str(al_wrap((I - 1))) ++ "))\n      (= (b" ++ al_str(I) ++ " val) (h.f64.box u" ++ al_str(I) ++ ") (facts (kind f64)))\n")
            )
    end.

%% Box-forwarding fixtures, part 3: a chain of 65 value-only re-boxes (every use resolves to the chain's root, not to a
%% deleted link), and `unique` re-boxes merged into a `unique` join parameter (kept: the parameter's edges must stay
%% unique).
xa_air_sroa_st_bx_src_c() ->
    Hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n",
    ("  (func bx_deep ((v0 val ((kind f64))) (w val ((kind f64)))) -> (val)\n" ++ Hd ++ "    (block entry ((v0 val ((kind f64))) (w val ((kind f64))))\n      (jump k v0))\n    (block k ((b0 val ((kind f64))))\n" ++ xa_air_sroa_st_bx_chain(1, 65, "") ++ "      (= (r val) (call.rt (sym rt_b_f64_add) b65 w))\n      (ret r)))\n" ++ "  (func bx_unique ((v0 val ((kind f64))) (c b1)) -> (val)\n" ++ Hd ++ "    (block entry ((v0 val ((kind f64))) (c b1))\n      (jump k v0))\n    (block k ((v val ((kind f64))))\n      (br c l r))\n" ++ "    (block l ()\n      (= (u1 f64) (h.f64.unbox v))\n      (= (b1 val) (h.f64.box u1) (facts (kind f64) unique))\n      (jump j b1))\n" ++ "    (block r ()\n      (= (u2 f64) (h.f64.unbox v))\n      (= (b2 val) (h.f64.box u2) (facts (kind f64) unique))\n      (jump j b2))\n" ++ "    (block j ((p val ((kind f64) unique)))\n      (= (s val) (call.rt (sym rt_b_f64_add) p p))\n      (ret s)))\n").

%% Instruction `op` of function `fname` reads variable `vn` in some operand.
xa_air_sroa_st_reads_p(M, Fname, Op, Vn) ->
    Fn = xa_air_opt_licm_st_find_fn(M, Fname),
    case (not (Fn =:= nil orelse Fn =:= [])) of
        true ->
            xa_air_sroa_st_reads_blks(xa_air_fn_blocks(Fn), 0, al_len(xa_air_fn_blocks(Fn)), Op, Vn);
        false -> nil
    end.

%% Block walk of `xa-air-sroa-st-reads-p`.
xa_air_sroa_st_reads_blks(Blocks, B, Nb, Op, Vn) ->
    case (B >= Nb) of
        true -> nil;
        false -> case al_truthy(xa_air_sroa_st_reads_insts(xa_air_blk_insts(al_at(Blocks, B)), 0, Op, Vn)) of
            true -> true;
            false -> xa_air_sroa_st_reads_blks(Blocks, al_wrap((B + 1)), Nb, Op, Vn)
        end
    end.

%% Instruction walk of `xa-air-sroa-st-reads-p`.
xa_air_sroa_st_reads_insts(Insts, I, Op, Vn) ->
    case (I >= al_len(Insts)) of
        true -> nil;
        false -> case ((al_str(xa_air_inst_op(al_at(Insts, I))) =:= Op) andalso
            al_truthy(xa_air_v_in_list_p([var, Vn], xa_air_inst_args(al_at(Insts, I))))) of
            true -> true;
            false -> xa_air_sroa_st_reads_insts(Insts, al_wrap((I + 1)), Op, Vn)
        end
    end.

%% Box-forwarding fixtures, part 4: unreachable block and unreachable cycle with non-f64 facts (excluded from
%% xa-air-opt-edge-fed-params), reachable contradicting h.refine and block-param facts (kept for l.load offset window),
%% and a reachable all-f64 loop feeding rt_b_f64_vec_set (forwarded).
% local
xa_air_sroa_st_bx_src_d() ->
    Hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n",
    ("  (func bx_dead_efp ((v0 val ((kind f64)))) -> (f64)\n" ++ Hd ++ "    (block entry ((v0 val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox v0))\n      (ret u0))\n" ++ "    (block dead ((p val ((kind pair) (tag 0))))\n      (= (u1 f64) (h.f64.unbox p))\n" ++ "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld)))\n" ++ "  (func bx_dead_cyc_efp ((v0 val ((kind f64)))) -> (f64)\n" ++ Hd ++ "    (block entry ((v0 val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox v0))\n      (ret u0))\n" ++ "    (block dead1 ((p1 val ((kind pair) (tag 0))))\n      (= (u1 f64) (h.f64.unbox p1))\n" ++ "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (jump dead2 p1))\n" ++ "    (block dead2 ((p2 val ((kind pair) (tag 0))))\n      (jump dead1 p2)))\n" ++ "  (func bx_refine_win ((v0 val ((kind f64))) (c b1)) -> (f64)\n" ++ Hd ++ "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n" ++ "    (block k ((p val))\n      (= (p1 val) (h.refine p (fact (kind pair))))\n" ++ "      (= (pr val) (h.refine p1 (fact (tag 0))))\n      (= (u1 f64) (h.f64.unbox pr))\n" ++ "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld))\n" ++ "    (block exit ((z val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox z))\n      (ret u0)))\n" ++ "  (func bx_param_win ((v0 val ((kind f64))) (c b1)) -> (f64)\n" ++ Hd ++ "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n" ++ "    (block k ((p val ((kind pair) (tag 0))))\n      (= (u1 f64) (h.f64.unbox p))\n" ++ "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld))\n" ++ "    (block exit ((z val ((kind f64))))\n      (= (u0 f64) (h.f64.unbox z))\n      (ret u0)))\n" ++ "  (func bx_efp_fset ((v0 val ((kind f64))) (fv val) (ix val) (c b1)) -> (val)\n" ++ Hd ++ "    (block entry ((v0 val ((kind f64))) (fv val) (ix val) (c b1))\n      (jump lp v0 fv))\n" ++ "    (block lp ((p val) (cur val))\n      (= (u1 f64) (h.f64.unbox p))\n" ++ "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n" ++ "      (= (nv val) (call.rt (sym rt_b_f64_vec_set) cur ix b1))\n      (br c (lp p nv) (done nv)))\n" ++ "    (block done ((r val))\n      (ret r)))\n").

%% Box-forwarding fixtures, part 5: payload loads through `h.refine` alias chains of forwarded boxes (F1 alias kind over
%% tag-0 parent, F2 pair parent under tag-5 alias, F3 fact-free box under tag-2 alias, F4 transitive two-box chain where
%% only the outer box can forward), plus a load-free `h.refine` alias feeding `rt_b_f64_vec_set` (forwarded).
% local
xa_air_sroa_st_bx_src_e() ->
    Hd = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n",
    Ex = "    (block exit ((z val ((kind f64))))\n      (= (u9 f64) (h.f64.unbox z))\n      (ret u9)))\n",
    ("  (func bx_f1_alias_kind ((v0 val ((kind f64))) (c b1)) -> (f64)\n" ++ Hd ++ "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n" ++ "    (block k ((p val))\n      (= (pr val) (h.refine p (fact (tag 0))))\n      (= (u1 f64) (h.f64.unbox pr))\n" ++ "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (jump m))\n" ++ "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (kind f64))))\n" ++ "      (= (ld f64) (l.load (type f64) b2 (i 3)))\n      (ret ld))\n" ++ Ex ++ "  (func bx_f2_pair_tag5 ((v0 val ((kind f64))) (c b1)) -> (f64)\n" ++ Hd ++ "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n" ++ "    (block k ((p val))\n      (= (pk val) (h.refine p (fact (kind pair))))\n      (= (u1 f64) (h.f64.unbox pk))\n" ++ "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (jump m))\n" ++ "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (tag 5))))\n" ++ "      (= (ld f64) (l.load (type f64) b2 (i 3)))\n      (ret ld))\n" ++ Ex ++ "  (func bx_f3_nofacts_tag2 ((v0 val ((kind f64))) (c b1)) -> (f64)\n" ++ Hd ++ "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n" ++ "    (block k ((p val ((kind f64))))\n      (= (u1 f64) (h.f64.unbox p))\n" ++ "      (= (b1 val) (h.f64.box u1))\n      (jump m))\n" ++ "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (tag 2))))\n" ++ "      (= (ld f64) (l.load (type f64) b2 (i 3)))\n      (ret ld))\n" ++ Ex ++ "  (func bx_f4_trans ((v0 val ((kind f64))) (c b1)) -> (f64)\n" ++ Hd ++ "    (block entry ((v0 val ((kind f64))) (c b1))\n      (br c (k v0) (exit v0)))\n" ++ "    (block k ((p val))\n      (= (pr val) (h.refine p (fact (tag 0))))\n      (= (u0 f64) (h.f64.unbox pr))\n" ++ "      (= (b0 val) (h.f64.box u0) (facts (kind f64)))\n      (jump m))\n" ++ "    (block m ()\n      (= (w val) (h.refine b0 (fact (kind f64))))\n      (= (u1 f64) (h.f64.unbox w))\n" ++ "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (= (ld f64) (l.load (type f64) b1 (i 3)))\n      (ret ld))\n" ++ Ex ++ "  (func bx_f6_lane_alias ((v0 val ((kind f64))) (fv val) (ix val) (c b1)) -> (val)\n" ++ Hd ++ "    (block entry ((v0 val ((kind f64))) (fv val) (ix val) (c b1))\n      (br c (k v0) (exit fv)))\n" ++ "    (block k ((p val))\n      (= (pr val) (h.refine p (fact (tag 0))))\n      (= (u1 f64) (h.f64.unbox pr))\n" ++ "      (= (b1 val) (h.f64.box u1) (facts (kind f64)))\n      (jump m))\n" ++ "    (block m ()\n      (= (b2 val) (h.refine b1 (fact (kind f64))))\n" ++ "      (= (nv val) (call.rt (sym rt_b_f64_vec_set) fv ix b2))\n      (ret nv))\n" ++ "    (block exit ((z val))\n      (ret z)))\n").

%% Runs the box-forwarding self-test over the five fixture parts. Returns the failing check names.
xa_air_sroa_bx_selftest() ->
    Pr = xa_air_parse_str(("(air-module st_bx\n" ++ xa_air_sroa_st_bx_src_a() ++ xa_air_sroa_st_bx_src_b() ++ xa_air_sroa_st_bx_src_c() ++ xa_air_sroa_st_bx_src_d() ++ xa_air_sroa_st_bx_src_e() ++ ")\n")),
    case al_truthy(xa_air_err_p(Pr)) of
        true -> [("bx-parse: " ++ al_str(al_cdr(Pr)))];
        false ->
            M0 = al_cdr(Pr),
            M = xa_air_mk_mod(
                xa_air_mod_name(M0),
                xa_air_mod_data(M0),
                xa_air_sroa_st_map(xa_air_mod_funcs(M0), nil),
                xa_air_mod_attrs(M0)
            ),
            V0 = xa_air_verify_mod(M0),
            V1 = xa_air_verify_mod(M),
            xa_air_opt_licm_st_fails(
                [
                    xa_air_opt_licm_st_check((not al_null(al_car(V0))), "bx-fixture-verify"),
                    xa_air_opt_licm_st_check((not al_null(al_car(V1))), "bx-out-verify"),
                    xa_air_opt_licm_st_check(
                        ((xa_air_sroa_st_n(M, "bx_fwd", "h.f64.box") =:= 0) andalso
                            (xa_air_sroa_st_n(M, "bx_fwd", "h.f64.unbox") =:= 0)),
                        "bx-unbox-forwarded"
                    ),
                    xa_air_opt_licm_st_check(
                        case (xa_air_sroa_st_n(M, "bx_rebox", "h.f64.box") =:= 0) of
                            true ->
                                case (xa_air_sroa_st_n(M, "bx_rebox", "h.f64.unbox") =:= 0) of
                                    true ->
                                        xa_air_sroa_st_reads_p(M, "bx_rebox", "call.rt", "v");
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        "bx-rebox-replaced"
                    ),
                    xa_air_opt_licm_st_check((xa_air_sroa_st_n(M, "bx_ret", "h.f64.box") =:= 1), "bx-returned-kept"),
                    xa_air_opt_licm_st_check((xa_air_sroa_st_n(M, "bx_cons", "h.f64.box") =:= 1), "bx-consed-kept"),
                    xa_air_opt_licm_st_check(
                        case (xa_air_sroa_st_n(M, "bx_eq", "h.f64.box") =:= 1) of
                            true ->
                                xa_air_sroa_st_reads_p(M, "bx_eq", "h.eq", "b");
                            false -> nil
                        end,
                        "bx-identity-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        ((xa_air_sroa_st_n(M, "bx_unproven", "h.f64.box") =:= 1) andalso
                            (xa_air_sroa_st_n(M, "bx_unproven", "h.f64.unbox") =:= 1)),
                        "bx-unproven-kept"
                    ),
                    xa_air_opt_licm_st_check((xa_air_sroa_st_n(M, "bx_join", "h.f64.box") =:= 0), "bx-join-replaced"),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "bx_join_ret", "h.f64.box") =:= 2),
                        "bx-join-escape-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "bx_alias", "h.f64.unbox") =:= 0),
                        "bx-alias-forwarded"
                    ),
                    xa_air_opt_licm_st_check(
                        ((xa_air_sroa_st_n(M, "bx_chain", "h.f64.box") =:= 0) andalso
                            (xa_air_sroa_st_n(M, "bx_chain", "h.f64.unbox") =:= 0)),
                        "bx-chain-forwarded"
                    ),
                    xa_air_opt_licm_st_check(
                        ((xa_air_sroa_st_n(M, "bx_retarget", "h.f64.box") =:= 0) andalso
                            (xa_air_sroa_st_n(M, "bx_retarget", "h.f64.unbox") =:= 2) andalso
                            (not al_truthy(xa_air_sroa_st_reads_p(M, "bx_retarget", "h.f64.unbox", "b")))),
                        "bx-unbox-retargeted"
                    ),
                    xa_air_opt_licm_st_check(
                        case (xa_air_sroa_st_n(M, "bx_loaded", "h.f64.box") =:= 1) of
                            true ->
                                case al_truthy(xa_air_sroa_st_reads_p(M, "bx_loaded", "h.f64.unbox", "b")) of
                                    true ->
                                        xa_air_sroa_st_reads_p(M, "bx_loaded", "call.rt", "b");
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        "bx-loaded-rebox-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        case (xa_air_sroa_st_n(M, "bx_deep", "h.f64.box") =:= 0) of
                            true ->
                                xa_air_sroa_st_reads_p(M, "bx_deep", "call.rt", "b0");
                            false -> nil
                        end,
                        "bx-deep-chain-resolved"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "bx_unique", "h.f64.box") =:= 2),
                        "bx-unique-param-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_opt_licm_st_find_fn(M, "bx_noattr") =:= xa_air_opt_licm_st_find_fn(M0, "bx_noattr")),
                        "bx-no-attr-untouched"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "bx_dead_efp", "h.f64.box") =:= 1),
                        "bx-dead-efp-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "bx_dead_cyc_efp", "h.f64.box") =:= 1),
                        "bx-dead-cyc-efp-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "bx_refine_win", "h.f64.box") =:= 1),
                        "bx-refine-win-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "bx_param_win", "h.f64.box") =:= 1),
                        "bx-param-win-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        case (xa_air_sroa_st_n(M, "bx_efp_fset", "h.f64.box") =:= 0) of
                            true ->
                                xa_air_sroa_st_reads_p(M, "bx_efp_fset", "call.rt", "p");
                            false -> nil
                        end,
                        "bx-efp-fset-forwarded"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "bx_f1_alias_kind", "h.f64.box") =:= 1),
                        "bx-f1-alias-kind-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "bx_f2_pair_tag5", "h.f64.box") =:= 1),
                        "bx-f2-pair-tag5-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "bx_f3_nofacts_tag2", "h.f64.box") =:= 1),
                        "bx-f3-nofacts-tag2-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        case (xa_air_sroa_st_n(M, "bx_f4_trans", "h.f64.box") =:= 1) of
                            true ->
                                xa_air_sroa_st_reads_p(M, "bx_f4_trans", "l.load", "w");
                            false -> nil
                        end,
                        "bx-f4-trans-inner-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_air_sroa_st_n(M, "bx_f6_lane_alias", "h.f64.box") =:= 0),
                        "bx-f6-lane-alias-forwarded"
                    )
                ],
                nil
            )
    end.

%% Fixtures for l.i64.to.ptr CSE, GVN l.le threading, loop-IV Tarski interval prover, and 4x scan-loop unrolling.
% local
xa_air_opt_st_scan_iv_src() ->
    ("(air-module st_scan_iv (attrs privileged)\n" ++ "  (func si_i2p_cse ((b i64)) -> (i64) (attrs (effects read write) noguard no-tc)\n" ++ "    (block entry ((b i64)) (= (p1 ptr) (l.i64.to.ptr b)) (l.store (type i64) p1 (i 0) (i 7))\n" ++ "      (= (p2 ptr) (l.i64.to.ptr b)) (= (v i64) (l.load (type i64) p2 (i 8))) (ret v)))\n" ++ "  (func si_i2p_sp ((b i64) (x val)) -> (i64) (attrs (effects read write alloc move hp trap div))\n" ++ "    (block entry ((b i64) (x val)) (= (p1 ptr) (l.i64.to.ptr b)) (= (v1 i64) (l.load (type i64) p1 (i 0)))\n" ++ "      (= (r val) (call.rt (sym rt_b_cons) x x)) (= (p2 ptr) (l.i64.to.ptr b))\n" ++ "      (= (v2 i64) (l.load (type i64) p2 (i 8))) (= (s i64) (l.add v1 v2)) (ret s)))\n" ++ "  (func si_iv_bce ((b i64) (n i64)) -> (i64) (attrs (effects read trap div noreturn) noguard no-tc)\n" ++ "    (block entry ((b i64) (n i64)) (= (p ptr) (l.i64.to.ptr b)) (= (bad b1) (l.lt n (i 4168)))\n" ++ "      (br bad er ok))\n" ++ "    (block er () (ret (i -1)))\n" ++ "    (block ok () (= (lm i64) (l.sub n (i 8))) (jump (lp (i 0) (i 0))))\n" ++ "    (block lp ((i i64) (acc i64)) (attrs loop-header) (= (oob b1) (l.ugt i lm)) (br oob trp rd))\n" ++ "    (block trp () (attrs cold) (trap (sym bounds)))\n" ++ "    (block rd () (= (w i64) (l.load (type i64) p i)) (= (a2 i64) (l.add acc w))\n" ++ "      (= (i2 i64) (l.add i (i 8))) (= (go b1) (l.le i2 (i 4088))) (br go (lp i2 a2) (dn a2)))\n" ++ "    (block dn ((res i64)) (ret res)))\n" ++ "  (func si_iv_neg_keep ((b i64) (n i64) (i0 i64)) -> (i64) (attrs (effects read trap div noreturn) noguard no-tc)\n" ++ "    (block entry ((b i64) (n i64) (i0 i64)) (= (p ptr) (l.i64.to.ptr b)) (= (bad b1) (l.lt n (i 4168)))\n" ++ "      (br bad er ok))\n" ++ "    (block er () (ret (i -1)))\n" ++ "    (block ok () (= (lm i64) (l.sub n (i 8))) (jump (lp i0 (i 0))))\n" ++ "    (block lp ((i i64) (acc i64)) (attrs loop-header) (= (oob b1) (l.ugt i lm)) (br oob trp rd))\n" ++ "    (block trp () (attrs cold) (trap (sym bounds)))\n" ++ "    (block rd () (= (w i64) (l.load (type i64) p i)) (= (a2 i64) (l.add acc w))\n" ++ "      (= (i2 i64) (l.add i (i 8))) (= (go b1) (l.le i2 (i 4088))) (br go (lp i2 a2) (dn a2)))\n" ++ "    (block dn ((res i64)) (ret res)))\n" ++ "  (func si_ctz_nn ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n" ++ "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (lp (i 0))))\n" ++ "    (block lp ((off i64)) (attrs loop-header) (= (w i64) (l.load (type i64) p off))\n" ++ "      (= (ne b1) (l.ne w (i -1))) (br ne hit nxt))\n" ++ "    (block hit () (= (sh i64) (l.shl off (i 3))) (= (nw i64) (l.xor w (i -1)))\n" ++ "      (= (tz i64) (l.ctz nw)) (= (r i64) (l.add sh tz)) (jump (chk r)))\n" ++ "    (block nxt () (= (o2 i64) (l.add off (i 8))) (= (go b1) (l.le o2 (i 1016))) (br go (lp o2) miss))\n" ++ "    (block miss () (ret (i -3)))\n" ++ "    (block chk ((v i64)) (= (neg b1) (l.lt v (i 0))) (br neg miss (ok v)))\n" ++ "    (block ok ((v2 i64)) (ret v2)))\n" ++ "  (func si_gvn_le_jt ((x i64) (y i64)) -> (i64) (attrs (effects) noguard no-tc)\n" ++ "    (block entry ((x i64) (y i64)) (= (c0 b1) (l.le x (i 4064))) (br c0 b1 jn))\n" ++ "    (block b1 () (= (c1 b1) (l.eq y (i 0))) (br c1 ret0 jn))\n" ++ "    (block ret0 () (ret (i 0)))\n" ++ "    (block jn () (= (c2 b1) (l.le x (i 4064))) (br c2 t2 f2))\n" ++ "    (block t2 () (ret (i 1)))\n" ++ "    (block f2 () (ret (i 2))))\n" ++ "  (func si_scan_u4 ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n" ++ "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n" ++ "    (block hdr ((g i64)) (attrs loop-header) (= (c b1) (l.le g (i 4064))) (br c body (dn (i -1))))\n" ++ "    (block body () (= (w0 i64) (l.load (type i64) p g)) (= (g1 i64) (l.add g (i 8)))\n" ++ "      (= (w1 i64) (l.load (type i64) p g1)) (= (o0 i64) (l.or w0 w1))\n" ++ "      (= (z b1) (l.eq o0 (i 0))) (br z lat hit))\n" ++ "    (block lat () (= (g2 i64) (l.add g (i 32))) (jump (hdr g2)))\n" ++ "    (block hit () (= (r1 i64) (l.add g (i 1))) (jump (dn r1)))\n" ++ "    (block dn ((r i64)) (ret r)))\n" ++ "  (func si_scan_vol_keep ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n" ++ "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n" ++ "    (block hdr ((g i64)) (attrs loop-header) (= (c b1) (l.le g (i 4064))) (br c body (dn (i -1))))\n" ++ "    (block body () (= (w0 i64) (l.load (type i64) p g) (attr volatile t))\n" ++ "      (= (z b1) (l.eq w0 (i 0))) (br z lat hit))\n" ++ "    (block lat () (= (g2 i64) (l.add g (i 32))) (jump (hdr g2)))\n" ++ "    (block hit () (= (r1 i64) (l.add g (i 1))) (jump (dn r1)))\n" ++ "    (block dn ((r i64)) (ret r)))\n" ++ "  (func si_irred_keep ((b i64) (n i64) (f i64)) -> (i64) (attrs (effects read trap div noreturn) noguard no-tc)\n" ++ "    (block entry ((b i64) (n i64) (f i64)) (= (p ptr) (l.i64.to.ptr b)) (= (bad b1) (l.lt n (i 100)))\n" ++ "      (br bad er ok))\n" ++ "    (block er () (ret (i -1)))\n" ++ "    (block ok () (= (lm i64) (l.sub n (i 8))) (jump (hdr (i 0))))\n" ++ "    (block hdr ((i i64)) (attrs loop-header) (= (oob b1) (l.ugt i lm)) (br oob trp disp))\n" ++ "    (block trp () (attrs cold) (trap (sym bounds)))\n" ++ "    (block disp () (= (cf b1) (l.eq f (i 0))) (br cf (ba i) (bb (i 200))))\n" ++ "    (block ba ((x i64)) (= (lt10 b1) (l.lt x (i 10))) (br lt10 (bb (i 500)) (hdr x)))\n" ++ "    (block bb ((y i64)) (= (gt300 b1) (l.gt y (i 300))) (br gt300 (ba y) (dn y)))\n" ++ "    (block dn ((r i64)) (ret r)))\n" ++ "  (func si_same_tgt_keep ((c i64)) -> (i64) (attrs (effects) noguard no-tc)\n" ++ "    (block entry ((c i64)) (= (b b1) (l.eq c (i 0))) (br b (jn (i 0)) (jn (i 100))))\n" ++ "    (block jn ((x i64)) (= (lt b1) (l.lt x (i 10))) (br lt t1 f1))\n" ++ "    (block t1 () (ret (i 1)))\n" ++ "    (block f1 () (ret (i 2))))\n" ++ "  (func si_gvn_attr_keep ((x i64)) -> (i64) (attrs (effects) noguard no-tc)\n" ++ "    (block entry ((x i64)) (= (c1 b1) (l.le x (i 10)) (attr ct secret))\n" ++ "      (= (c2 b1) (l.le x (i 10)) (attr ct secret)) (br c1 b1 b2))\n" ++ "    (block b1 () (br c2 t1 f1))\n" ++ "    (block b2 () (ret (i 0)))\n" ++ "    (block t1 () (ret (i 1)))\n" ++ "    (block f1 () (ret (i 2)))))\n").

%% Unit checks for signed 64-bit interval arithmetic overflow guards at +-2^62 and INT64_MIN/MAX.
% local
xa_air_opt_st_srng_binop_checks() ->
    P62 = 4611686018427387904,
    N62 = -4611686018427387904,
    Imax = 9223372036854775807,
    Imin = -9223372036854775808,
    [
        xa_air_opt_licm_st_check(
            (xa_air_opt_l_dp_srng_binop(nil, al_cons(0, P62), al_cons(0, (P62 - 1))) =:= al_cons(0, Imax)),
            "srng-add-2p62-ok"
        ),
        xa_air_opt_licm_st_check(
            al_null(xa_air_opt_l_dp_srng_binop(nil, al_cons(0, P62), al_cons(0, P62))),
            "srng-add-2p62-ovf"
        ),
        xa_air_opt_licm_st_check(
            (xa_air_opt_l_dp_srng_binop(nil, al_cons(N62, 0), al_cons(N62, 0)) =:= al_cons(Imin, 0)),
            "srng-add-n2p62-ok"
        ),
        xa_air_opt_licm_st_check(
            al_null(xa_air_opt_l_dp_srng_binop(nil, al_cons(Imin, 0), al_cons(-1, 0))),
            "srng-add-imin-ovf"
        ),
        xa_air_opt_licm_st_check(
            (xa_air_opt_l_dp_srng_binop(true, al_cons(-1, -1), al_cons(Imin, Imin)) =:= al_cons(Imax, Imax)),
            "srng-sub-imin-ok"
        ),
        xa_air_opt_licm_st_check(
            al_null(xa_air_opt_l_dp_srng_binop(true, al_cons(0, 0), al_cons(Imin, Imin))),
            "srng-sub-imin-ovf"
        ),
        xa_air_opt_licm_st_check(
            al_null(xa_air_opt_l_dp_srng_binop(true, al_cons(-2, 0), al_cons(0, Imax))),
            "srng-sub-imax-ovf"
        ),
        xa_air_opt_licm_st_check(
            al_null(xa_air_opt_l_dp_srng_binop(nil, al_cons(10, 5), al_cons(0, 1))),
            "srng-inv-lo-hi-reject"
        )
    ].

%% Regression checks for l.i64.to.ptr CSE, GVN l.le threading, loop-IV BCE/ctz proofs, and 4x scan unrolling.
xa_air_opt_st_scan_iv_selftest() ->
    Pr = xa_air_parse_str(xa_air_opt_st_scan_iv_src()),
    case al_truthy(xa_air_err_p(Pr)) of
        true -> [("scan-iv-parse: " ++ al_str(al_cdr(Pr)))];
        false ->
            M0 = al_cdr(Pr),
            V0 = xa_air_verify_mod_opts(M0, true),
            Lo = xa_air_opt_l_mod(M0),
            M = case al_truthy(xa_air_err_p(Lo)) of
                true -> nil;
                false -> al_cdr(Lo)
            end,
            V1 = case (M =:= nil orelse M =:= []) of
                true -> [nil, nil];
                false -> xa_air_verify_mod_opts(M, true)
            end,
            FCse = case (M =:= nil orelse M =:= []) of
                true -> nil;
                false -> xa_air_opt_st_find_fn(M, "si_i2p_cse")
            end,
            FSp = case (M =:= nil orelse M =:= []) of
                true -> nil;
                false -> xa_air_opt_st_find_fn(M, "si_i2p_sp")
            end,
            FBce = case (M =:= nil orelse M =:= []) of
                true -> nil;
                false -> xa_air_opt_st_find_fn(M, "si_iv_bce")
            end,
            FNeg = case (M =:= nil orelse M =:= []) of
                true -> nil;
                false -> xa_air_opt_st_find_fn(M, "si_iv_neg_keep")
            end,
            FCtz = case (M =:= nil orelse M =:= []) of
                true -> nil;
                false -> xa_air_opt_st_find_fn(M, "si_ctz_nn")
            end,
            FGjt = case (M =:= nil orelse M =:= []) of
                true -> nil;
                false -> xa_air_opt_st_find_fn(M, "si_gvn_le_jt")
            end,
            FU4 = case (M =:= nil orelse M =:= []) of
                true -> nil;
                false -> xa_air_opt_st_find_fn(M, "si_scan_u4")
            end,
            FVol = case (M =:= nil orelse M =:= []) of
                true -> nil;
                false -> xa_air_opt_st_find_fn(M, "si_scan_vol_keep")
            end,
            FIrr = case (M =:= nil orelse M =:= []) of
                true -> nil;
                false -> xa_air_opt_st_find_fn(M, "si_irred_keep")
            end,
            FSame = case (M =:= nil orelse M =:= []) of
                true -> nil;
                false -> xa_air_opt_st_find_fn(M, "si_same_tgt_keep")
            end,
            FAttr = case (M =:= nil orelse M =:= []) of
                true -> nil;
                false -> xa_air_opt_st_find_fn(M, "si_gvn_attr_keep")
            end,
            xa_air_opt_licm_st_fails(
                ([
                    xa_air_opt_licm_st_check((not al_null(al_car(V0))), "scan-iv-in-verify"),
                    xa_air_opt_licm_st_check((not al_null(al_car(V1))), "scan-iv-out-verify"),
                    xa_air_opt_licm_st_check(
                        case al_truthy(FCse) of
                            true ->
                                (xa_air_opt_st_count_op(FCse, "l.i64.to.ptr") =:= 1);
                            false -> nil
                        end,
                        "scan-iv-i2p-cse"
                    ),
                    xa_air_opt_licm_st_check(
                        case al_truthy(FSp) of
                            true ->
                                (xa_air_opt_st_count_op(FSp, "l.i64.to.ptr") =:= 2);
                            false -> nil
                        end,
                        "scan-iv-i2p-sp-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        case al_truthy(FBce) of true -> (xa_air_opt_st_count_op(FBce, "l.ugt") =:= 0); false -> nil end,
                        "scan-iv-bce-folded"
                    ),
                    xa_air_opt_licm_st_check(
                        case al_truthy(FNeg) of true -> (xa_air_opt_st_count_op(FNeg, "l.ugt") =:= 1); false -> nil end,
                        "scan-iv-neg-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        case al_truthy(FCtz) of true -> (xa_air_opt_st_count_op(FCtz, "l.lt") =:= 0); false -> nil end,
                        "scan-iv-ctz-nn-folded"
                    ),
                    xa_air_opt_licm_st_check(
                        case al_truthy(FGjt) of true -> (xa_air_opt_st_count_op(FGjt, "l.le") =:= 1); false -> nil end,
                        "scan-iv-gvn-le-jt"
                    ),
                    xa_air_opt_licm_st_check(
                        case al_truthy(FU4) of true -> (xa_air_opt_st_count_op(FU4, "l.load") =:= 10); false -> nil end,
                        "scan-iv-unroll4"
                    ),
                    xa_air_opt_licm_st_check(
                        case al_truthy(FVol) of true -> (xa_air_opt_st_count_op(FVol, "l.load") =:= 1); false -> nil end,
                        "scan-iv-vol-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        case al_truthy(FIrr) of true -> (xa_air_opt_st_count_op(FIrr, "l.ugt") =:= 1); false -> nil end,
                        "scan-iv-irred-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        case al_truthy(FSame) of true -> (xa_air_opt_st_count_op(FSame, "l.lt") =:= 1); false -> nil end,
                        "scan-iv-same-tgt-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        case al_truthy(FAttr) of true -> (xa_air_opt_st_count_op(FAttr, "l.le") =:= 2); false -> nil end,
                        "scan-iv-gvn-attr-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_be_x64_drop_dead_blks(
                            [[0, "fn"], [5, "e", 10], [4, 0, 1], [21], [4, 0, 99], [21], [0, 10], [4, 0, 2], [21]],
                            nil
                        ) =:= [[0, "fn"], [5, "e", 10], [4, 0, 1], [21], [0, 10], [4, 0, 2], [21]]),
                        "x64-ddb-unlabeled-bs"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_be_x64_drop_dead_blks(
                            [
                                [0, "fn"],
                                [5, "e", 100000],
                                [0, 1],
                                [4, 0, 1],
                                [21],
                                [4, 0, 99],
                                [21],
                                [0, 100000],
                                [4, 0, 2],
                                [21]
                            ],
                            nil
                        ) =:= [[0, "fn"], [5, "e", 100000], [0, 1], [4, 0, 1], [21], [0, 100000], [4, 0, 2], [21]]),
                        "x64-ddb-unlabeled-map"
                    ),
                    xa_air_opt_licm_st_check(
                        (xa_be_x64_drop_dead_blks(
                            [[0, "fn"], [4, 0, 1], [21], [0, 70000], [4, 0, 7], [21]],
                            al_put(#{}, 70000, true)
                        ) =:= [[0, "fn"], [4, 0, 1], [21], [0, 70000], [4, 0, 7], [21]]),
                        "x64-ddb-ref0-kept"
                    ),
                    xa_air_opt_licm_st_check(
                        begin
                            P = xa_air_parse_str(("(air-module o2fold " ++ "(func l ((a val) (b val)) -> (val) (attrs (effects trap) loop-opt) " ++ "(block e ((a val) (b val)) (= (a1 val) (h.check (kind fix) a)) (= (b1 val) (h.check (kind fix) b)) (jump b0 a1 b1)) " ++ "(block b0 ((p0 val) (p1 val)) (= (r val) (h.fx.add p0 p1)) (ret r))) " ++ "(func m ((x val) (y val)) -> (val) (attrs (effects trap) loop-opt) " ++ "(block e ((x val) (y val)) (= (x1 val) (h.check (kind fix) x)) (= (y1 val) (h.check (kind fix) y)) (jump b0 x1 y1)) " ++ "(block b0 ((q0 val) (q1 val)) (= (r val) (call (sym l) q0 q1)) (ret r))) " ++ "(func c ((z val)) -> (val) (attrs (effects trap) loop-opt) " ++ "(block e ((z val)) (= (k val) (h.const (i 7))) (jump b1)) " ++ "(block b1 () (= (k2 val) (h.refine k (fact fix))) (= (z2 val) (h.refine z (fact fix))) (= (r val) (call (sym m) k2 z2)) (ret r))))")),
                            Hm = case al_null(al_car(P)) of
                                true -> nil;
                                false -> al_cdr(P)
                            end,
                            Fs = case (Hm =:= nil orelse Hm =:= []) of
                                true -> nil;
                                false -> xa_air_opt_h_inline_local_fns(xa_air_mod_funcs(Hm), #{})
                            end,
                            Fc = case (Fs =:= nil orelse Fs =:= []) of
                                true -> nil;
                                false -> xa_air_opt_st_find_fn_loop(Fs, "c")
                            end,
                            Vr = case (Fs =:= nil orelse Fs =:= []) of
                                true -> nil;
                                false -> xa_air_verify_mod(xa_air_mk_mod("o2fold", nil, Fs, nil))
                            end,
                            case (not (Fc =:= nil orelse Fc =:= [])) of
                                true ->
                                    case (not (Vr =:= nil orelse Vr =:= [])) of
                                        true ->
                                            case al_truthy(al_car(Vr)) of
                                                true ->
                                                    ((xa_air_opt_st_count_callee(Fc, "m") =:= 0) andalso
                                                        (xa_air_opt_st_count_callee(Fc, "l") =:= 0));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                        end,
                        "o2-interpass-fold-3hop-verified"
                    ),
                    xa_air_opt_st_hcheck_bp_check()
                ] ++ xa_air_opt_st_srng_binop_checks()),
                (xa_air_opt_su_selftest() ++ (xa_air_opt_kd_selftest() ++ (xa_air_opt_kd_rem_selftest() ++ xa_air_opt_r496_selftest())))
            )
    end.

%% Verify `-O2` AIR-H inter-pass folding preserves `(kind u8-vec)` loop-header block params fed by `h.check` or `h.refine`.
% local
xa_air_opt_st_hcheck_bp_check() ->
    xa_air_opt_licm_st_check(
        begin
            P = xa_air_parse_str(("(air-module o2hchk " ++ "(func h ((x val)) -> (val) (attrs (effects trap) loop-opt) " ++ "(block e ((x val)) (= (k1 val) (h.const (i 1))) (= (r val) (h.fx.add x k1)) (ret r))) " ++ "(func lp ((w val) (a val) (i val)) -> (val) (attrs (effects read alloc move hp trap div noreturn) loop-opt) " ++ "(block e ((w val) (a val) (i val)) (= (w1 val) (h.check (kind u8-vec) w)) " ++ "(= (i1 val) (h.check (kind fix) i)) (= (ok b1) (h.is (kind u8-vec) a)) (br ok e2 bad)) " ++ "(block bad () (trap (sym type))) " ++ "(block e2 () (= (a1 val) (h.refine a (fact (kind u8-vec)))) (jump body_0 w1 a1 i1)) " ++ "(block body_0 ((bp_w val ((kind u8-vec))) (bp_a val ((kind u8-vec))) (bp_i val (fix))) (attrs loop-header) " ++ "(= (k8 val) (h.const (i 8))) (= (c b1) (h.fx.ge bp_i k8)) (br c done step)) " ++ "(block done () (= (pr val) (h.cons bp_w bp_a)) (ret pr)) " ++ "(block step () (= (ni val) (call (sym h) bp_i)) (jump body_0 bp_w bp_a ni))))")),
            Hm = case al_null(al_car(P)) of
                true -> nil;
                false -> al_cdr(P)
            end,
            Fs = case (Hm =:= nil orelse Hm =:= []) of
                true -> nil;
                false -> xa_air_opt_h_inline_local_fns(xa_air_mod_funcs(Hm), #{})
            end,
            Fl = case (Fs =:= nil orelse Fs =:= []) of
                true -> nil;
                false -> xa_air_opt_st_find_fn_loop(Fs, "lp")
            end,
            Bid = case (Fl =:= nil orelse Fl =:= []) of
                true -> nil;
                false -> maps:get("body_0", xa_air_fn_blkidx(Fl), nil)
            end,
            B0 = case is_number(Bid) of
                true -> al_at(xa_air_fn_blocks(Fl), Bid);
                false -> nil
            end,
            Vr = case (Fs =:= nil orelse Fs =:= []) of
                true -> nil;
                false -> xa_air_verify_mod(xa_air_mk_mod("o2hchk", nil, Fs, nil))
            end,
            case (not (B0 =:= nil orelse B0 =:= [])) of
                true ->
                    case (not (Vr =:= nil orelse Vr =:= [])) of
                        true ->
                            case al_truthy(al_car(Vr)) of
                                true ->
                                    ((xa_air_opt_st_count_callee(Fl, "h") =:= 0) andalso (xa_list_len(xa_air_blk_params(B0)) =:= 3));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end,
        "o2-hcheck-hrefine-kind-bp-kept"
    ).

%% W13-C `wproof` revalidation regressions on in-memory AIR-L (clauses cannot be parsed): the certified site stays on
%% its twin, and every weakening (another compared value, opposite polarity, another constant or peer, operand
%% substitution, a kill or a hoist above the guard, a W3 clause outside a twin or with a wrong fact, a clause-less or
%% address-taken worker) is demoted to the checked same-rep partner and rejected by the strict backstop; the AIR-L
%% peer drop removes stale `len-of` facts. Returns the failing labels (nil when all pass).
xa_air_wproof_selftest() ->
    Site = "      (tailcall (sym __air_u_f) a b d))",
    W1 = [[0, "w12", [1 | [al_cons(1, 1)]]]],
    W2 = [[0, "w12", [2 | [al_cons(1, 1)]]]],
    Tw = [[0 | [1 | [al_cons(1, 1)]]]],
    FOk = xa_air_wproof_st_fn(xa_air_wproof_st_src("s", "ok bad", "", Site)),
    F3 = xa_air_wproof_st_fn(xa_air_wproof_st_src("r1", "ok bad", "", Site)),
    W3 = [[0, "w3", [1 | [al_cons(1, 1)]]]],
    Cs = [
        al_cons("pos", xa_air_wproof_st_case_p(FOk, W1, nil, true, nil)),
        al_cons("other-value", xa_air_wproof_st_case_p(
            xa_air_wproof_st_fn(xa_air_wproof_st_src("r1", "ok bad", "", Site)),
            W1,
            nil,
            nil,
            "f"
        )),
        al_cons("polarity", xa_air_wproof_st_case_p(
            xa_air_wproof_st_fn(xa_air_wproof_st_src("s", "bad ok", "", Site)),
            W1,
            nil,
            nil,
            "f"
        )),
        al_cons("constant", xa_air_wproof_st_case_p(FOk, W2, nil, nil, "f")),
        al_cons("substitution", xa_air_wproof_st_case_p(
            xa_air_wproof_st_fn(xa_air_wproof_st_src("s", "ok bad", "", "      (tailcall (sym __air_u_f) b a d))")),
            W1,
            nil,
            nil,
            "f"
        )),
        al_cons("kill", xa_air_wproof_st_case_p(
            xa_air_wproof_st_fn(xa_air_wproof_st_src("s", "ok bad", "      (= (k val) (call (sym g) a))\n", Site)),
            W1,
            nil,
            nil,
            "f"
        )),
        al_cons("no-clause", xa_air_wproof_st_case_p(
            xa_air_wproof_st_strip(xa_air_wproof_st_attach(FOk, W1)),
            nil,
            true,
            nil,
            "f"
        )),
        al_cons("user-name", begin
            L = xa_air_wproof_l_check(FOk),
            ((xa_air_wproof_st_callee(L, "ok") =:= "__air_u_f") andalso
                al_null(xa_air_wproof_verify_mod([FOk], nil)))
        end),
        al_cons("w3-twin", xa_air_wproof_st_case_p(xa_air_wproof_st_twin(F3, Tw), W3, nil, true, nil)),
        al_cons("w3-checked", xa_air_wproof_st_case_p(F3, W3, nil, nil, "f")),
        al_cons("w3-constant", xa_air_wproof_st_case_p(xa_air_wproof_st_twin(F3, Tw), W2, nil, nil, "f")),
        al_cons("w3-peer", xa_air_wproof_st_case_p(xa_air_wproof_st_twin(F3, [[0 | [1 | [al_cons(2, 1)]]]]), W3, nil, nil, "f")),
        al_cons("partners", ((xa_air_wproof_partner("__air_u_f") =:= "f") andalso
            (xa_air_wproof_partner("__air_lamu_f_f64") =:= "__air_lam_f_f64"))),
        al_cons("u2", al_pairp(xa_air_wproof_verify_mod(
            [
                xa_air_wproof_st_fn(
                    xa_air_wproof_st_src(
                        "s",
                        "ok bad",
                        "      (= (k val) (l.sym.addr (sym __air_u_f)))\n",
                        "      (ret k))"
                    )
                ),
                xa_air_wproof_st_callee_twin()
            ],
            nil
        ))),
        al_cons("cert-parse", al_null(al_car(xa_air_parse_str(
            xa_air_wproof_st_src(
                "s",
                "ok bad",
                "      (= (k val) (h.const (i 0)) (facts (cert (len-lin 1))))\n",
                "      (ret k))"
            )
        )))),
        al_cons("bounds", xa_air_wproof_st_bounds_p()),
        al_cons("peer-drop", xa_air_wproof_st_peer_drop_p()),
        al_cons("ipa-partner", xa_air_wproof_ipa_st_p())
    ],
    xa_air_wproof_st_fails(Cs, nil).

%% Labels of the failing `(label . ok)` cases of `cs`.
xa_air_wproof_st_fails(Cs, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(al_cdr(al_car(Cs))) of
            true -> xa_air_wproof_st_fails(al_cdr(Cs), Acc);
            false -> xa_air_wproof_st_fails(al_cdr(Cs), al_cons(al_car(al_car(Cs)), Acc))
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

