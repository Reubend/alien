% [Alien pure view (erlang) | 265 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_opt_kb_two64/0, xa_air_opt_kb_two63/0, xa_air_opt_kb_pow2/1, xa_air_opt_kb_wrap/1, xa_air_opt_kb_u64/1, xa_air_opt_kb_word_p/1, xa_air_opt_kb_bits_slow/3, xa_air_opt_kb_and/2, xa_air_opt_kb_or/2, xa_air_opt_kb_not/1, xa_air_opt_kb_sub_p/2, xa_air_opt_kb_shl/2, xa_air_opt_kb_sar/2, xa_air_opt_kb_shr/2, xa_air_opt_kb_cover/1, xa_air_opt_kb_cover_loop/2, xa_air_opt_kb_tz/1, xa_air_opt_kb_tz_loop/2, xa_air_opt_kb_high_mask/1, xa_air_opt_kb_shcount/1, xa_air_opt_kb_imm32_p/1, xa_air_opt_kb_src/1, xa_air_opt_kb_s/1, xa_air_opt_kb_m/1, xa_air_opt_kb_lo/1, xa_air_opt_kb_hi/1, xa_air_opt_kb_const/1, xa_air_opt_kb_k/1, xa_air_opt_kb_mk/5, xa_air_opt_kb_bf/2, xa_air_opt_kb_lo2/2, xa_air_opt_kb_hi2/2, xa_air_opt_kb_join/2, xa_air_opt_kb_opnd/2, xa_air_opt_kb_opnd_bf/2, xa_air_opt_kb_word/3, xa_air_opt_kb_and_c/2, xa_air_opt_kb_and_vv/2, xa_air_opt_kb_shl_c/2, xa_air_opt_kb_sar_c/2, xa_air_opt_kb_shr_c/2, xa_air_opt_kb_shift_var/2, xa_air_opt_kb_rng_addsub/3, xa_air_opt_kb_rng_mul/2, xa_air_opt_kb_arith/3, xa_air_opt_kb_orxor/3, xa_air_opt_kb_binop/4, xa_air_opt_kb_width/1, xa_air_opt_kb_ext/3, xa_air_opt_kb_load/3, xa_air_opt_kb_hconst/1, xa_air_opt_kb_xfer/6, xa_air_opt_kb_cmp_lt/3, xa_air_opt_kb_cmp_ult/3, xa_air_opt_kb_cmp_eq/2, xa_air_opt_kb_cmp/3, xa_air_opt_kb_attr_int/2, xa_air_opt_kb_mark_refs/3, xa_air_opt_kb_int_op_p/1, xa_air_opt_kb_imm_p/2, xa_air_opt_kb_const_form_p/2, xa_air_opt_kb_link_src/2, xa_air_opt_kb_cand_p/4, xa_air_opt_kb_step_l/8, xa_air_opt_kb_step_h/9, xa_air_opt_kb_insts/10, xa_air_opt_kb_arg_avs/5, xa_air_opt_kb_edge/7, xa_air_opt_kb_edges_all/7, xa_air_opt_kb_edges/8, xa_air_opt_kb_any_top_p/1, xa_air_opt_kb_join_heads/2, xa_air_opt_kb_tails/2, xa_air_opt_kb_param_rng/1, xa_air_opt_kb_params/3, xa_air_opt_kb_back_args/5, xa_air_opt_kb_spec_insts/5, xa_air_opt_kb_spec_scan/4, xa_air_opt_kb_back/5, xa_air_opt_kb_walk/13, xa_air_opt_kb_count_insts/5, xa_air_opt_kb_count/5, xa_air_opt_kb_sweep_insts/4, xa_air_opt_kb_sweep/5, xa_air_opt_kb_link_cost/2, xa_air_opt_kb_old_cost/4, xa_air_opt_kb_plan/3, xa_air_opt_kb_emit/6, xa_air_opt_kb_rw_int/6, xa_air_opt_kb_rw_insts/7, xa_air_opt_kb_rw_blks/7, xa_air_opt_kb_link_shape_p/2, xa_air_opt_kb_def_of/3, xa_air_opt_kb_near_ins/3, xa_air_opt_kb_op_of/1, xa_air_opt_kb_chain_p/3, xa_air_opt_kb_const_len_load_p/3, xa_air_opt_kb_range_op_p/1, xa_air_opt_kb_near_def/4, xa_air_opt_kb_near_av/5, xa_air_opt_kb_near_args/6, xa_air_opt_kb_tag_test_p/3, xa_air_opt_kb_def_av/3, xa_air_opt_kb_cmp_decided_p/5, xa_air_opt_kb_cmp_op_p/2, xa_air_opt_kb_scan_insts/6, xa_air_opt_kb_scan/5, xa_air_opt_kb_apply/6, xa_air_opt_kb_fn/1, xa_air_opt_kb_st_check/2, xa_air_opt_kb_st_conc/3, xa_air_opt_kb_st_abs/3, xa_air_opt_kb_st_run/3, xa_air_opt_kb_st_member_p/3, xa_air_opt_kb_st_chains/4, xa_air_opt_kb_st_xs/4, xa_air_opt_kb_st_chain_list/0, xa_air_opt_kb_st_words/0, xa_air_opt_kb_st_src/0, xa_air_opt_kb_st_src2/0, xa_air_opt_kb_st_src3/0, xa_air_opt_kb_st_src4/0, xa_air_opt_kb_st_long_links/3, xa_air_opt_kb_st_count_op/5, xa_air_opt_kb_st_count_insts/5, xa_air_opt_kb_st_ops/3, xa_air_opt_kb_st_kb_mod/1, xa_air_opt_kb_st_kb_fns/2, xa_air_opt_kb_st_def/3, xa_air_opt_kb_st_folded_p/3, xa_air_opt_kb_st_blk_reads_p/4, xa_air_opt_kb_st_blks_read_p/4, xa_air_opt_kb_st_insts_read_p/3, xa_air_opt_kb_st_has_var_p/2, xa_air_opt_kb_st_review_checks/3, xa_air_opt_kb_selftest/0, xa_air_opt_kb_selftest_core/0, xa_air_opt_l_xor64/2, xa_air_opt_l_eval_bin64/3, xa_air_opt_l_sr_record_bit_def/8, xa_air_opt_l_match_bit_reassoc/7, xa_air_opt_l_match_ctz_bit/5, xa_air_opt_l_cse_imm64_fn/1, xa_air_opt_ci64_st_src/0, xa_air_opt_ci64_st_fns/2, xa_air_opt_ci64_selftest/0, xa_air_opt_l_unswitch_fn/1, xa_air_opt_kb_f64_two_bits/0, xa_air_opt_kb_f64_p52/0, xa_air_opt_kb_f64_fields/1, xa_air_opt_kb_f64_of_bits/1, xa_air_opt_kb_f64_recip_pow2/1, xa_air_opt_kb_f64_result/1, xa_air_opt_kb_f64_bin/3, xa_air_opt_kb_f64_sqrt/1, xa_air_opt_kb_f64_cmp/3, xa_air_opt_kb_f64_opnd/2, xa_air_opt_kb_f64_const_of/2, xa_air_opt_kb_f64_op_p/1, xa_air_opt_kb_f64_scan_insts/5, xa_air_opt_kb_f64_scan/5, xa_air_opt_kb_f64_const_inst/3, xa_air_opt_kb_f64_rw_bin/10, xa_air_opt_kb_f64_rw/6, xa_air_opt_kb_f64_rw_insts/9, xa_air_opt_kb_f64_cc_p/4, xa_air_opt_kb_f64_rw_blks/7, xa_air_opt_kb_f64_fn/1, xa_air_opt_kb_f64_st_pats/0, xa_air_opt_kb_f64_st_nans/0, xa_air_opt_kb_f64_st_rt/1, xa_air_opt_kb_f64_st_nan_p/1, xa_air_opt_kb_f64_st_pow2/2, xa_air_opt_kb_f64_st_ident_p/3, xa_air_opt_kb_f64_st_recip_p/2, xa_air_opt_kb_f64_st_src/0, xa_air_opt_kb_f64_st_ops/3, xa_air_opt_kb_f64_st_bits/3, xa_air_opt_kb_f64_st_mul_by_p/3, xa_air_opt_kb_f64_st_mul_insts_p/5, xa_air_opt_kb_f64_selftest/0, xa_air_opt_kb_f64_st_fns/2, xa_air_opt_kb_sp_key/1, xa_air_opt_kb_sp_km/1, xa_air_opt_kb_sp_put/3, xa_air_opt_kb_sp_take/3, xa_air_opt_kb_sp_add/7, xa_air_opt_kb_sp_mem_p/2, xa_air_opt_kb_sp_refs/2, xa_air_opt_kb_sp_refs1/2, xa_air_opt_kb_sp_succs/1, xa_air_opt_kb_sp_inst_refs/2, xa_air_opt_kb_sp_add_preds/3, xa_air_opt_kb_sp_cfg_add/3, xa_air_opt_kb_sp_new_blks/3, xa_air_opt_kb_sp_cfg/1, xa_air_opt_kb_sp_push/3, xa_air_opt_kb_sp_walk/7, xa_air_opt_kb_sp_dom_p/3, xa_air_opt_kb_sp_find_loop/5, xa_air_opt_kb_sp_find/5, xa_air_opt_kb_sp_opt_struct/1, xa_air_opt_kb_sp_call/6, xa_air_opt_kb_sp_call_done/4, xa_air_opt_kb_sp_narrow/4, xa_air_opt_kb_sp_shape/2, xa_air_opt_kb_sp_guard/4, xa_air_opt_l_cold_sink_fn/1]).

%% Modulus 2^64 of AIR-L integer arithmetic.
xa_air_opt_kb_two64() ->
    18446744073709551616.

%% Bound 2^63 of the signed word range [-2^63, 2^63).
xa_air_opt_kb_two63() ->
    9223372036854775808.

%% Exact 2^k for 0 <= k <= 64: a fixnum shift up to 2^59, doubling beyond it.
% -spec xa_air_opt_kb_pow2(integer()) -> any().
xa_air_opt_kb_pow2(K) ->
    case (K =< 59) of
        true -> al_wrap((1 bsl (K band 63)));
        false -> (576460752303423488 * xa_air_opt_pow2_val(al_wrap((K - 59)), 1))
    end.

%% Signed two's complement view of an exact integer reduced modulo 2^64.
xa_air_opt_kb_wrap(N) ->
    case al_truthy(xa_air_l_fixnum_fits(N)) of
        true -> N;
        false ->
            R = al_mod(N, xa_air_opt_kb_two64()),
            case (R >= xa_air_opt_kb_two63()) of
                true -> (R - xa_air_opt_kb_two64());
                false -> R
            end
    end.

%% Unsigned view [0, 2^64) of a signed word.
xa_air_opt_kb_u64(W) ->
    case (W < 0) of
        true -> (W + xa_air_opt_kb_two64());
        false -> W
    end.

%% True for an exact integer inside the signed word range.
xa_air_opt_kb_word_p(N) ->
    ((N >= -9223372036854775808) andalso (N < xa_air_opt_kb_two63())).

%% Bitwise AND (and-p) or OR of two signed words, combining the 32-bit halves of their unsigned views.
xa_air_opt_kb_bits_slow(A, B, AndP) ->
    H = 4294967296,
    Ua = xa_air_opt_kb_u64(A),
    Ub = xa_air_opt_kb_u64(B),
    Ah = al_div(Ua, H),
    Al = al_mod(Ua, H),
    Bh = al_div(Ub, H),
    Bl = al_mod(Ub, H),
    xa_air_opt_kb_wrap(
        ((case al_truthy(AndP) of
            true -> (Ah band Bh);
            false -> (Ah bor Bh)
        end * H) + case al_truthy(AndP) of
            true -> (Al band Bl);
            false -> (Al bor Bl)
        end)
    ).

%% Bitwise AND of two signed words; two fixnums AND directly, their 64-bit forms being sign extensions.
xa_air_opt_kb_and(A, B) ->
    case (al_truthy(xa_air_l_fixnum_fits(A)) andalso al_truthy(xa_air_l_fixnum_fits(B))) of
        true -> (A band B);
        false -> xa_air_opt_kb_bits_slow(A, B, true)
    end.

%% Bitwise OR of two signed words.
xa_air_opt_kb_or(A, B) ->
    case (al_truthy(xa_air_l_fixnum_fits(A)) andalso al_truthy(xa_air_l_fixnum_fits(B))) of
        true -> (A bor B);
        false -> xa_air_opt_kb_bits_slow(A, B, nil)
    end.

%% Bitwise NOT of a signed word.
xa_air_opt_kb_not(W) ->
    (-1 - W).

%% True when no bit set in word a is outside mask m.
xa_air_opt_kb_sub_p(A, M) ->
    (xa_air_opt_kb_and(A, xa_air_opt_kb_not(M)) == 0).

%% Word shifted left by k in 0..63, modulo 2^64.
% -spec xa_air_opt_kb_shl(any(), integer()) -> any().
xa_air_opt_kb_shl(W, K) ->
    case (K =:= 0) of
        true -> W;
        false -> xa_air_opt_kb_wrap((W * xa_air_opt_kb_pow2(K)))
    end.

%% Arithmetic right shift by k in 0..63: fixnum shift fast path avoids BigInt division on 61-bit words.
% -spec xa_air_opt_kb_sar(any(), integer()) -> any().
xa_air_opt_kb_sar(W, K) ->
    case (K =:= 0) of
        true -> W;
        false -> case al_truthy(xa_air_l_fixnum_fits(W)) of
            true -> (W bsr (case (K > 60) of
    true -> 60;
    false -> K
end band 63));
            false -> al_div(W, xa_air_opt_kb_pow2(K))
        end
    end.

%% Logical right shift by k in 0..63 of the unsigned view, avoiding BigInt divmod whenever the result fits a fixnum.
% -spec xa_air_opt_kb_shr(any(), integer()) -> any().
xa_air_opt_kb_shr(W, K) ->
    case (K =:= 0) of
        true -> W;
        false -> case (al_truthy(xa_air_l_fixnum_fits(W)) andalso (W >= 0)) of
            true -> case (K >= 60) of
                true -> 0;
                false -> (W bsr (K band 63))
            end;
            false -> case (al_truthy(xa_air_l_fixnum_fits(W)) andalso (K >= 5)) of
                true -> al_wrap((al_wrap((1 bsl (al_wrap((64 - K)) band 63))) + (W bsr (K band 63))));
                false -> al_div(xa_air_opt_kb_u64(W), xa_air_opt_kb_pow2(K))
            end
        end
    end.

%% Smallest all-ones mask 2^j - 1 that is at least the non-negative integer n.
xa_air_opt_kb_cover(N) ->
    xa_air_opt_kb_cover_loop(N, 0).

%% Doubling loop of xa-air-opt-kb-cover.
xa_air_opt_kb_cover_loop(N, Acc) ->
    case (N =< Acc) of
        true -> Acc;
        false -> xa_air_opt_kb_cover_loop(N, ((Acc * 2) + 1))
    end.

%% Fixnum trailing-zero counter avoiding BigInt mod/div on 61-bit words.
% local
% -spec xa_air_opt_kb_tz_fx(integer(), integer()) -> integer().
xa_air_opt_kb_tz_fx(W, K) ->
    case (not ((W band 1) =:= 0)) of
        true -> K;
        false -> xa_air_opt_kb_tz_fx((W bsr 1), al_wrap((K + 1)))
    end.

%% Number of trailing zero bits of a signed word (64 for zero).
xa_air_opt_kb_tz(W) ->
    case (W == 0) of
        true -> 64;
        false -> case al_truthy(xa_air_l_fixnum_fits(W)) of
            true -> xa_air_opt_kb_tz_fx(W, 0);
            false -> xa_air_opt_kb_tz_loop(W, 0)
        end
    end.

%% Halving loop of xa-air-opt-kb-tz (floor division keeps negative words exact).
% -spec xa_air_opt_kb_tz_loop(any(), integer()) -> any().
xa_air_opt_kb_tz_loop(W, K) ->
    case (al_mod(W, 2) == 1) of
        true -> K;
        false -> xa_air_opt_kb_tz_loop(al_div(W, 2), al_wrap((K + 1)))
    end.

%% Mask of the bit positions at and above k: the possible ones of a word with k known trailing zeros.
% -spec xa_air_opt_kb_high_mask(integer()) -> any().
xa_air_opt_kb_high_mask(K) ->
    case (K >= 64) of
        true -> 0;
        false -> (0 - xa_air_opt_kb_pow2(K))
    end.

%% Shift count k mod 64 of a word immediate, as AIR defines every shift count.
% -spec xa_air_opt_kb_shcount(any()) -> integer().
xa_air_opt_kb_shcount(C) ->
    al_mod(C, 64).

%% True when a word fits a sign-extended 32-bit immediate (one x86-64 `and r, imm32`).
xa_air_opt_kb_imm32_p(W) ->
    ((W >= -2147483648) andalso (W =< 2147483647)).

%% Source of an abstract value: an `i64` SSA name, the symbol `k`, or nil (also for the unknown value nil).
xa_air_opt_kb_src(Av) ->
    case (is_list(Av) andalso Av =/= []) of
        true -> al_car(Av);
        false -> nil
    end.

%% Source shift of an abstract value.
xa_air_opt_kb_s(Av) ->
    case (is_list(Av) andalso Av =/= []) of
        true -> al_nth(1, Av);
        false -> 0
    end.

%% Possible-ones mask of an abstract value (every bit for the unknown value).
xa_air_opt_kb_m(Av) ->
    case (is_list(Av) andalso Av =/= []) of
        true -> al_nth(2, Av);
        false -> -1
    end.

%% Signed lower bound of an abstract value, or nil when unbounded.
xa_air_opt_kb_lo(Av) ->
    case (is_list(Av) andalso Av =/= []) of
        true -> al_nth(3, Av);
        false -> nil
    end.

%% Signed upper bound of an abstract value, or nil when unbounded.
xa_air_opt_kb_hi(Av) ->
    case (is_list(Av) andalso Av =/= []) of
        true -> al_car(al_cdr(al_cdr(al_cdr(al_cdr(Av)))));
        false -> nil
    end.

%% The word of a constant abstract value, else nil.
xa_air_opt_kb_const(Av) ->
    case ((is_list(Av) andalso Av =/= []) andalso (al_car(Av) =:= k)) of
        true -> al_nth(2, Av);
        false -> nil
    end.

%% Constant abstract value of word c.
xa_air_opt_kb_k(C) ->
    [k, 0, C, C, C].

%% Normalized abstract value: a non-negative mask bounds the range to [0, m], a bounded non-negative range narrows
%% the mask, low-zero mask bits align non-negative bounds to multiples of `2^k`, a one-point range or zero mask becomes
%% a constant, a trivial value becomes nil (unknown), and an empty range gives up to nil.
% -spec xa_air_opt_kb_mk(any(), integer(), any(), any(), any()) -> any().
xa_air_opt_kb_mk(Src, S, M, Lo, Hi) ->
    case (Src =:= k) of
        true -> xa_air_opt_kb_k(M);
        false -> case (M == 0) of
            true -> xa_air_opt_kb_k(0);
            false -> Pos = (M >= 0),
            Step = case (al_mod(M, 2) == 0) of
                true -> xa_air_opt_kb_low_step(M, 1);
                false -> 1
            end,
            Lo0 = case (al_truthy(Pos) andalso ((Lo =:= nil orelse Lo =:= []) orelse (Lo < 0))) of
                true -> 0;
                false -> Lo
            end,
            Hi0 = case (al_truthy(Pos) andalso ((Hi =:= nil orelse Hi =:= []) orelse (Hi > M))) of
                true -> M;
                false -> Hi
            end,
            Lo1 = case (Step > 1) of
                true -> xa_air_opt_kb_align_lo(Lo0, Step);
                false -> Lo0
            end,
            Hi1 = case (Step > 1) of
                true -> xa_air_opt_kb_align_hi(Hi0, Step);
                false -> Hi0
            end,
            Both = ((not (Lo1 =:= nil orelse Lo1 =:= [])) andalso (not (Hi1 =:= nil orelse Hi1 =:= []))),
            case ((not (Lo1 =:= nil orelse Lo1 =:= [])) andalso (Lo1 > 9223372036854775807)) of
                true -> nil;
                false -> case (al_truthy(Both) andalso (Lo1 > Hi1)) of
                    true -> nil;
                    false -> case (al_truthy(Both) andalso (Lo1 == Hi1)) of
                        true -> xa_air_opt_kb_k(Lo1);
                        false -> case (al_truthy(Both) andalso (Lo1 >= 0)) of
                            true -> [Src, S, xa_air_opt_kb_and(M, xa_air_opt_kb_cover(Hi1)), Lo1, Hi1];
                            false -> case ((Src =:= nil orelse Src =:= []) andalso
                                (M == -1) andalso
                                (Lo1 =:= nil orelse Lo1 =:= []) andalso
                                (Hi1 =:= nil orelse Hi1 =:= [])) of
                                true -> nil;
                                false -> [Src, S, M, Lo1, Hi1]
                            end
                        end
                    end
                end
            end
        end
    end.

%% Bitfield view of the `i64` SSA value x whose abstract value is av: x itself stands in for a missing source.
xa_air_opt_kb_bf(X, Av) ->
    case al_null(xa_air_opt_kb_src(Av)) of
        true -> [X, 0, xa_air_opt_kb_m(Av), xa_air_opt_kb_lo(Av), xa_air_opt_kb_hi(Av)];
        false -> Av
    end.

%% Smaller of two optional lower bounds (an unbounded one absorbs).
xa_air_opt_kb_lo2(A, B) ->
    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
        true -> nil;
        false -> case (A < B) of
            true -> A;
            false -> B
        end
    end.

%% Larger of two optional upper bounds (an unbounded one absorbs).
xa_air_opt_kb_hi2(A, B) ->
    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
        true -> nil;
        false -> case (A > B) of
            true -> A;
            false -> B
        end
    end.

%% Least upper bound of two abstract values at a join. A bitfield is an exact equation, so its SSA source, shift and
%% mask survive only when both sides agree on all three; otherwise the value becomes its own source and the possible
%% ones unite.
xa_air_opt_kb_join(A, B) ->
    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
        true -> nil;
        false ->
            Sa = al_car(A),
            Same = (is_list(Sa) andalso
                (Sa =:= al_car(B)) andalso
                (al_nth(1, A) == al_nth(1, B)) andalso
                (al_nth(2, A) == al_nth(2, B))),
            xa_air_opt_kb_mk(
                case al_truthy(Same) of
                    true -> Sa;
                    false -> nil
                end,
                case al_truthy(Same) of
                    true -> al_nth(1, A);
                    false -> 0
                end,
                xa_air_opt_kb_or(al_nth(2, A), al_nth(2, B)),
                xa_air_opt_kb_lo2(al_nth(3, A), al_nth(3, B)),
                xa_air_opt_kb_hi2(xa_air_opt_kb_hi(A), xa_air_opt_kb_hi(B))
            )
    end.

%% Abstract value of an operand: `imm-i` and `imm-nil` immediates are constant words, SSA vars read av-m.
xa_air_opt_kb_opnd(Op, AvM) ->
    Tag = xa_air_v_op_tag(Op),
    case (Tag =:= var) of
        true -> maps:get(xa_air_v_op_arg1(Op), AvM, nil);
        false -> case (Tag =:= 'imm-i') of
            true -> C = xa_air_v_op_arg1(Op),
            case (is_number(C) andalso (not is_float(C))) of
                true -> xa_air_opt_kb_k(xa_air_opt_kb_wrap(C));
                false -> nil
            end;
            false -> case (Tag =:= 'imm-nil') of
                true -> xa_air_opt_kb_k(7);
                false -> nil
            end
        end
    end.

%% Bitfield view of an `i64` operand (an SSA var with no source is its own source), or nil for other operands.
xa_air_opt_kb_opnd_bf(Op, AvM) ->
    case (xa_air_v_op_tag(Op) =:= var) of
        true -> xa_air_opt_kb_bf(xa_air_v_op_arg1(Op), maps:get(xa_air_v_op_arg1(Op), AvM, nil));
        false -> xa_air_opt_kb_opnd(Op, AvM)
    end.

%% Abstract value of the raw bits of an operand: its tracked value, else tag bits zero for a `fix` fact.
xa_air_opt_kb_word(Op, AvM, Valtbl) ->
    case (not (xa_air_v_op_tag(Op) =:= var)) of
        true -> xa_air_opt_kb_opnd(Op, AvM);
        false ->
            Av = maps:get(xa_air_v_op_arg1(Op), AvM, nil),
            case (not (Av =:= nil orelse Av =:= [])) of
                true -> Av;
                false -> case al_truthy(xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(Op), Valtbl), "fix")) of
                    true -> [nil, 0, -8, nil, nil];
                    false -> nil
                end
            end
    end.

%% `f & c` for a bitfield f and word c: exact on the mask. A non-negative c bounds the result to [0, c] (and to f's
%% bound when f is non-negative); a negative c only clears non-sign bits, so the result is in [f - ~c, f].
xa_air_opt_kb_and_c(F, C) ->
    case (al_car(F) =:= k) of
        true -> xa_air_opt_kb_k(xa_air_opt_kb_and(al_nth(2, F), C));
        false -> case (xa_air_opt_kb_and(al_nth(2, F), C) =:= al_nth(2, F)) of
            true -> F;
            false -> Lo = al_nth(3, F),
            Hi = xa_air_opt_kb_hi(F),
            xa_air_opt_kb_mk(
                al_car(F),
                al_nth(1, F),
                xa_air_opt_kb_and(al_nth(2, F), C),
                case (C >= 0) of
                    true -> 0;
                    false -> case (Lo =:= nil orelse Lo =:= []) of
                        true -> nil;
                        false -> (Lo - xa_air_opt_kb_and(al_nth(2, F), xa_air_opt_kb_not(C)))
                    end
                end,
                case (C < 0) of
                    true -> Hi;
                    false -> case ((not (Lo =:= nil orelse Lo =:= [])) andalso
                        (Lo >= 0) andalso
                        (not (Hi =:= nil orelse Hi =:= [])) andalso
                        (Hi < C)) of
                        true -> Hi;
                        false -> C
                    end
                end
            )
        end
    end.

%% `a & b` of two non-constant words: masks intersect and a non-negative operand bounds the result by its bound.
xa_air_opt_kb_and_vv(A, B) ->
    La = al_nth(3, A),
    Lb = al_nth(3, B),
    Ha = case ((not (La =:= nil orelse La =:= [])) andalso (La >= 0)) of
        true -> xa_air_opt_kb_hi(A);
        false -> nil
    end,
    Hb = case ((not (Lb =:= nil orelse Lb =:= [])) andalso (Lb >= 0)) of
        true -> xa_air_opt_kb_hi(B);
        false -> nil
    end,
    xa_air_opt_kb_mk(
        nil,
        0,
        xa_air_opt_kb_and(al_nth(2, A), al_nth(2, B)),
        nil,
        case (Ha =:= nil orelse Ha =:= []) of
            true -> Hb;
            false -> case (Hb =:= nil orelse Hb =:= []) of
                true -> Ha;
                false -> case (Ha < Hb) of
                    true -> Ha;
                    false -> Hb
                end
            end
        end
    ).

%% `f << k` for k in 0..63, modulo 2^64: the source shift drops by k and the mask moves up; the range scales only
%% when neither scaled bound leaves the word range.
% -spec xa_air_opt_kb_shl_c(any(), integer()) -> any().
xa_air_opt_kb_shl_c(F, K) ->
    case (K =:= 0) of
        true -> F;
        false -> case (al_car(F) =:= k) of
            true -> xa_air_opt_kb_k(xa_air_opt_kb_shl(al_nth(2, F), K));
            false -> case (al_wrap((al_nth(1, F) - K)) < -63) of
                true -> xa_air_opt_kb_k(0);
                false -> P = xa_air_opt_kb_pow2(K),
                Lo = al_nth(3, F),
                Hi = xa_air_opt_kb_hi(F),
                Ok = case (not (Lo =:= nil orelse Lo =:= [])) of
                    true ->
                        case (not (Hi =:= nil orelse Hi =:= [])) of
                            true ->
                                case al_truthy(xa_air_opt_kb_word_p((Lo * P))) of
                                    true ->
                                        xa_air_opt_kb_word_p((Hi * P));
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end,
                xa_air_opt_kb_mk(
                    al_car(F),
                    al_wrap((al_nth(1, F) - K)),
                    xa_air_opt_kb_shl(al_nth(2, F), K),
                    case al_truthy(Ok) of
                        true -> (Lo * P);
                        false -> nil
                    end,
                    case al_truthy(Ok) of
                        true -> (Hi * P);
                        false -> nil
                    end
                )
            end
        end
    end.

%% `f >>a k` for k in 0..63: exact while bit 63 of f is known, that is when the mask leaves it clear or the source is
%% read at a non-negative shift (bit 63 is then the source's own sign); otherwise V becomes its own source with the
%% arithmetically shifted mask. Bounds shift as floor divisions.
% -spec xa_air_opt_kb_sar_c(any(), integer()) -> any().
xa_air_opt_kb_sar_c(F, K) ->
    case (K =:= 0) of
        true -> F;
        false -> case (al_car(F) =:= k) of
            true -> xa_air_opt_kb_k(xa_air_opt_kb_sar(al_nth(2, F), K));
            false -> M = al_nth(2, F),
            Lo = al_nth(3, F),
            Hi = xa_air_opt_kb_hi(F),
            Exact = ((M >= 0) orelse (al_nth(1, F) >= 0)),
            S = al_wrap((al_nth(1, F) + K)),
            xa_air_opt_kb_mk(
                case al_truthy(Exact) of
                    true -> al_car(F);
                    false -> nil
                end,
                case al_truthy(Exact) of
                    true ->
                        case (S > 63) of
                            true -> 63;
                            false -> S
                        end;
                    false -> 0
                end,
                xa_air_opt_kb_sar(M, K),
                xa_air_opt_kb_sar(
                    case (Lo =:= nil orelse Lo =:= []) of
                        true -> -9223372036854775808;
                        false -> Lo
                    end,
                    K
                ),
                xa_air_opt_kb_sar(
                    case (Hi =:= nil orelse Hi =:= []) of
                        true -> 9223372036854775807;
                        false -> Hi
                    end,
                    K
                )
            )
        end
    end.

%% `f >>l k` for k in 0..63: always exact, the shifted mask having its top k bits clear; a non-negative f keeps its
%% shifted bounds.
% -spec xa_air_opt_kb_shr_c(any(), integer()) -> any().
xa_air_opt_kb_shr_c(F, K) ->
    case (K =:= 0) of
        true -> F;
        false -> case (al_car(F) =:= k) of
            true -> xa_air_opt_kb_k(xa_air_opt_kb_shr(al_nth(2, F), K));
            false -> Lo = al_nth(3, F),
            Hi = xa_air_opt_kb_hi(F),
            Nonneg = ((not (Lo =:= nil orelse Lo =:= [])) andalso (Lo >= 0)),
            S = al_wrap((al_nth(1, F) + K)),
            xa_air_opt_kb_mk(
                al_car(F),
                case (S > 63) of
                    true -> 63;
                    false -> S
                end,
                xa_air_opt_kb_shr(al_nth(2, F), K),
                case al_truthy(Nonneg) of
                    true -> xa_air_opt_kb_shr(Lo, K);
                    false -> 0
                end,
                case (al_truthy(Nonneg) andalso (not (Hi =:= nil orelse Hi =:= []))) of
                    true -> xa_air_opt_kb_shr(Hi, K);
                    false -> nil
                end
            )
        end
    end.

%% Shift of f by an unknown count: a right shift keeps a non-negative word within [0, f's bound]; else unknown.
xa_air_opt_kb_shift_var(Opstr, F) ->
    case ((not (Opstr =:= "l.shl")) andalso (not al_null(al_nth(3, F))) andalso (al_nth(3, F) >= 0)) of
        true -> xa_air_opt_kb_mk(nil, 0, -1, 0, xa_air_opt_kb_hi(F));
        false -> nil
    end.

%% Interval of a + b (sub-p: a - b) when every bound is finite and neither end leaves the word range, as
%% `(lo . hi)`; nil when the operation may wrap.
xa_air_opt_kb_rng_addsub(A, B, SubP) ->
    La = al_nth(3, A),
    Ha = xa_air_opt_kb_hi(A),
    Lb = al_nth(3, B),
    Hb = xa_air_opt_kb_hi(B),
    case ((La =:= nil orelse La =:= []) orelse
        (Ha =:= nil orelse Ha =:= []) orelse
        (Lb =:= nil orelse Lb =:= []) orelse
        (Hb =:= nil orelse Hb =:= [])) of
        true -> nil;
        false ->
            Lo = case al_truthy(SubP) of
                true -> (La - Hb);
                false -> (La + Lb)
            end,
            Hi = case al_truthy(SubP) of
                true -> (Ha - Lb);
                false -> (Ha + Hb)
            end,
            case (al_truthy(xa_air_opt_kb_word_p(Lo)) andalso al_truthy(xa_air_opt_kb_word_p(Hi))) of
                true -> al_cons(Lo, Hi);
                false -> nil
            end
    end.

%% Interval of a * b from its four corner products when all are words (so no product in the box wraps), else nil.
xa_air_opt_kb_rng_mul(A, B) ->
    La = al_nth(3, A),
    Ha = xa_air_opt_kb_hi(A),
    Lb = al_nth(3, B),
    Hb = xa_air_opt_kb_hi(B),
    case ((La =:= nil orelse La =:= []) orelse
        (Ha =:= nil orelse Ha =:= []) orelse
        (Lb =:= nil orelse Lb =:= []) orelse
        (Hb =:= nil orelse Hb =:= [])) of
        true -> nil;
        false ->
            P1 = (La * Lb),
            P2 = (La * Hb),
            P3 = (Ha * Lb),
            P4 = (Ha * Hb),
            Lo = xa_air_opt_kb_lo2(xa_air_opt_kb_lo2(P1, P2), xa_air_opt_kb_lo2(P3, P4)),
            Hi = xa_air_opt_kb_hi2(xa_air_opt_kb_hi2(P1, P2), xa_air_opt_kb_hi2(P3, P4)),
            case (al_truthy(xa_air_opt_kb_word_p(Lo)) andalso al_truthy(xa_air_opt_kb_word_p(Hi))) of
                true -> al_cons(Lo, Hi);
                false -> nil
            end
    end.

%% `a op b` for l.add / l.sub / l.mul: constants fold modulo 2^64; otherwise V is its own source with the known
%% trailing zero bits (the fewer of the two for add/sub, their sum for mul) and the exact interval when no wrap
%% is possible.
xa_air_opt_kb_arith(Opstr, A, B) ->
    Ca = xa_air_opt_kb_const(A),
    Cb = xa_air_opt_kb_const(B),
    MulP = (Opstr =:= "l.mul"),
    SubP = (Opstr =:= "l.sub"),
    case ((not (Ca =:= nil orelse Ca =:= [])) andalso (not (Cb =:= nil orelse Cb =:= []))) of
        true ->
            xa_air_opt_kb_k(
                xa_air_opt_kb_wrap(
                    case al_truthy(MulP) of
                        true -> (Ca * Cb);
                        false -> case al_truthy(SubP) of
                            true -> (Ca - Cb);
                            false -> (Ca + Cb)
                        end
                    end
                )
            );
        false ->
            Ta = xa_air_opt_kb_tz(al_nth(2, A)),
            Tb = xa_air_opt_kb_tz(al_nth(2, B)),
            Tz = case al_truthy(MulP) of
                true -> al_wrap((Ta + Tb));
                false -> case (Ta < Tb) of
                    true -> Ta;
                    false -> Tb
                end
            end,
            R = case al_truthy(MulP) of
                true -> xa_air_opt_kb_rng_mul(A, B);
                false -> xa_air_opt_kb_rng_addsub(A, B, SubP)
            end,
            xa_air_opt_kb_mk(
                nil,
                0,
                xa_air_opt_kb_high_mask(Tz),
                case (R =:= nil orelse R =:= []) of
                    true -> nil;
                    false -> al_car(R)
                end,
                case (R =:= nil orelse R =:= []) of
                    true -> nil;
                    false -> al_cdr(R)
                end
            )
    end.

%% `a | b` (or-p) or `a ^ b`: constants fold; otherwise the masks unite, and an OR of two non-negative words is at
%% least the larger lower bound.
xa_air_opt_kb_orxor(OrP, A, B) ->
    Ca = xa_air_opt_kb_const(A),
    Cb = xa_air_opt_kb_const(B),
    La = al_nth(3, A),
    Lb = al_nth(3, B),
    case ((not (Ca =:= nil orelse Ca =:= [])) andalso (not (Cb =:= nil orelse Cb =:= []))) of
        true -> xa_air_opt_kb_k(
            case al_truthy(OrP) of
                true -> xa_air_opt_kb_or(Ca, Cb);
                false -> xa_air_opt_kb_wrap((xa_air_opt_kb_or(Ca, Cb) - xa_air_opt_kb_and(Ca, Cb)))
            end
        );
        false -> xa_air_opt_kb_mk(
            nil,
            0,
            xa_air_opt_kb_or(al_nth(2, A), al_nth(2, B)),
            case (al_truthy(OrP) andalso
                (not (La =:= nil orelse La =:= [])) andalso
                (not (Lb =:= nil orelse Lb =:= [])) andalso
                (La >= 0) andalso
                (Lb >= 0)) of
                true ->
                    case (La > Lb) of
                        true -> La;
                        false -> Lb
                    end;
                false -> nil
            end,
            nil
        )
    end.

%% Abstract result of a two-operand integer op over operands o0 and o1 (nil when not modelled).
xa_air_opt_kb_binop(Opstr, O0, O1, AvM) ->
    A = xa_air_opt_kb_opnd_bf(O0, AvM),
    B = xa_air_opt_kb_opnd_bf(O1, AvM),
    Ca = xa_air_opt_kb_const(A),
    Cb = xa_air_opt_kb_const(B),
    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
        true -> nil;
        false -> case (Opstr =:= "l.and") of
            true -> case (not (Cb =:= nil orelse Cb =:= [])) of
                true -> xa_air_opt_kb_and_c(A, Cb);
                false -> case (not (Ca =:= nil orelse Ca =:= [])) of
                    true -> xa_air_opt_kb_and_c(B, Ca);
                    false -> xa_air_opt_kb_and_vv(A, B)
                end
            end;
            false -> case (Opstr =:= "l.shl") of
                true -> case (Cb =:= nil orelse Cb =:= []) of
                    true -> nil;
                    false -> xa_air_opt_kb_shl_c(A, xa_air_opt_kb_shcount(Cb))
                end;
                false -> case (Opstr =:= "l.sar") of
                    true -> case (Cb =:= nil orelse Cb =:= []) of
                        true -> xa_air_opt_kb_shift_var(Opstr, A);
                        false -> xa_air_opt_kb_sar_c(A, xa_air_opt_kb_shcount(Cb))
                    end;
                    false -> case (Opstr =:= "l.shr") of
                        true -> case (Cb =:= nil orelse Cb =:= []) of
                            true -> xa_air_opt_kb_shift_var(Opstr, A);
                            false -> xa_air_opt_kb_shr_c(A, xa_air_opt_kb_shcount(Cb))
                        end;
                        false -> case (Opstr =:= "l.or") of
                            true -> xa_air_opt_kb_orxor(true, A, B);
                            false -> case (Opstr =:= "l.xor") of
                                true -> xa_air_opt_kb_orxor(nil, A, B);
                                false -> case ((Opstr =:= "l.add") orelse (Opstr =:= "l.sub") orelse (Opstr =:= "l.mul")) of
                                    true -> xa_air_opt_kb_arith(Opstr, A, B);
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Width in bits of a narrow integer type (b1 i8 i16 i32), else 0.
% -spec xa_air_opt_kb_width(any()) -> integer().
xa_air_opt_kb_width(Ty) ->
    S = case (Ty =:= nil orelse Ty =:= []) of
        true -> "";
        false -> al_str(Ty)
    end,
    case (S =:= "b1") of
        true -> 1;
        false -> case (S =:= "i8") of
            true -> 8;
            false -> case (S =:= "i16") of
                true -> 16;
                false -> case (S =:= "i32") of
                    true -> 32;
                    false -> 0
                end
            end
        end
    end.

%% `(l.zext (type i64) x)` is in [0, 2^w - 1] and `(l.sext (type i64) x)` in [-2^(w-1), 2^(w-1) - 1] for the
%% width w of x's type.
xa_air_opt_kb_ext(ZextP, Args, Valtbl) ->
    W = xa_air_opt_kb_width(xa_air_v_op_type(al_nth(1, Args), Valtbl)),
    case (W =:= 0) of
        true -> nil;
        false -> case al_truthy(ZextP) of
            true -> xa_air_opt_kb_mk(nil, 0, (xa_air_opt_kb_pow2(W) - 1), 0, (xa_air_opt_kb_pow2(W) - 1));
            false -> xa_air_opt_kb_mk(
                nil,
                0,
                -1,
                (0 - xa_air_opt_kb_pow2(al_wrap((W - 1)))),
                (xa_air_opt_kb_pow2(al_wrap((W - 1))) - 1)
            )
        end
    end.

%% `(l.load (type i64) s (i 6))` reads the length word of string s: a constant for an `h.const` string whose byte
%% length slen-m records. `(l.load (type i64) v (i 3))` on a proven packed vector is non-negative (`[0, 2^50]`).
xa_air_opt_kb_load(Args, SlenM, Valtbl) ->
    Ty = al_car(Args),
    Base = al_nth(1, Args),
    Off = al_nth(2, Args),
    case ((xa_air_v_op_tag(Ty) =:= 'imm-type') andalso
        (al_str(xa_air_v_op_arg1(Ty)) =:= "i64") andalso
        (xa_air_v_op_tag(Base) =:= var) andalso
        (Off =:= ['imm-i', 6])) of
        true -> N = maps:get(xa_air_v_op_arg1(Base), SlenM, nil),
        case (N =:= nil orelse N =:= []) of
            true -> nil;
            false -> xa_air_opt_kb_k(N)
        end;
        false -> case ((xa_air_v_op_tag(Ty) =:= 'imm-type') andalso
            (al_str(xa_air_v_op_arg1(Ty)) =:= "i64") andalso
            (xa_air_v_op_tag(Base) =:= var) andalso
            (Off =:= ['imm-i', 3]) andalso
            al_truthy(xa_air_opt_licm_pvec_kind_p(xa_air_v_val_facts(xa_air_v_op_arg1(Base), Valtbl)))) of
            true -> xa_air_opt_kb_mk(nil, 0, 2251799813685247, 0, 1125899906842624);
            false -> nil
        end
    end.

%% Abstract value of a `val` constant's word: a fixnum n is n << 3 and nil is 7.
xa_air_opt_kb_hconst(Args) ->
    A0 = al_car(Args),
    case ((xa_air_v_op_tag(A0) =:= 'imm-i') andalso
        is_number(xa_air_v_op_arg1(A0)) andalso
        (not is_float(xa_air_v_op_arg1(A0))) andalso
        al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(A0)))) of
        true -> xa_air_opt_kb_k(xa_air_opt_kb_wrap((8 * xa_air_v_op_arg1(A0))));
        false -> case (xa_air_v_op_tag(A0) =:= 'imm-nil') of
            true -> xa_air_opt_kb_k(7);
            false -> nil
        end
    end.

%% Abstract value of the single destination of instruction op/args (nil when unknown): integer ops, the free
%% re-tags `l.val.bits` (same bits) and `l.fix.word` (bits AND -8), `h.refine`, `l.select` and constants.
xa_air_opt_kb_xfer(Opstr, Args, AvM, FoldM, SlenM, Valtbl) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_truthy(xa_air_opt_l_bin_op_p(Opstr))) of
        true -> xa_air_opt_kb_binop(Opstr, al_car(Args), al_nth(1, Args), AvM);
        false -> case (Opstr =:= "l.val.bits") of
            true -> xa_air_opt_kb_word(al_car(Args), AvM, Valtbl);
            false -> case (Opstr =:= "l.fix.word") of
                true -> F = xa_air_opt_kb_opnd_bf(al_car(Args), AvM),
                case (F =:= nil orelse F =:= []) of
                    true -> nil;
                    false -> xa_air_opt_kb_and_c(F, -8)
                end;
                false -> case (Opstr =:= "h.refine") of
                    true -> xa_air_opt_kb_word(al_car(Args), AvM, Valtbl);
                    false -> case (Opstr =:= "h.const") of
                        true -> xa_air_opt_kb_hconst(Args);
                        false -> case (Opstr =:= "l.zext") of
                            true -> xa_air_opt_kb_ext(true, Args, Valtbl);
                            false -> case (Opstr =:= "l.sext") of
                                true -> xa_air_opt_kb_ext(nil, Args, Valtbl);
                                false -> case (Opstr =:= "l.load") of
                                    true -> xa_air_opt_kb_load(Args, SlenM, Valtbl);
                                    false -> case ((Opstr =:= "call.rt") andalso (is_list(Args) andalso Args =/= [])) of
                                        true -> Rtn = xa_air_v_callee_name(Args),
                                        case (Rtn =:= "rt_b_i32_vec_ref") of
                                            true -> xa_air_opt_kb_mk(nil, 0, -8, -17179869184, 17179869176);
                                            false -> case (Rtn =:= "rt_b_u8_vec_ref") of
                                                true -> xa_air_opt_kb_mk(nil, 0, 2040, 0, 2040);
                                                false -> nil
                                            end
                                        end;
                                        false -> case ((Opstr =:= "l.select") andalso
                                            (is_list(Args) andalso Args =/= []) andalso
                                            al_pairp(al_cdr(Args)) andalso
                                            al_pairp(al_cdr(al_cdr(Args)))) of
                                            true -> Cv = case (xa_air_v_op_tag(al_car(Args)) =:= var) of
                                                true -> maps:get(xa_air_v_op_arg1(al_car(Args)), FoldM, nil);
                                                false -> nil
                                            end,
                                            case (Cv =:= '$alien:sym:true') of
                                                true -> xa_air_opt_kb_word(al_nth(1, Args), AvM, Valtbl);
                                                false -> case (Cv =:= '$alien:sym:false') of
                                                    true -> xa_air_opt_kb_word(al_nth(2, Args), AvM, Valtbl);
                                                    false -> xa_air_opt_kb_join(
                                                        xa_air_opt_kb_word(al_nth(1, Args), AvM, Valtbl),
                                                        xa_air_opt_kb_word(al_nth(2, Args), AvM, Valtbl)
                                                    )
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

%% Signed `a < b` (or-eq: `a <= b`) decided by the bounds: 'true, 'false or nil.
xa_air_opt_kb_cmp_lt(A, B, OrEq) ->
    La = xa_air_opt_kb_lo(A),
    Ha = xa_air_opt_kb_hi(A),
    Lb = xa_air_opt_kb_lo(B),
    Hb = xa_air_opt_kb_hi(B),
    case ((not (Ha =:= nil orelse Ha =:= [])) andalso
        (not (Lb =:= nil orelse Lb =:= [])) andalso
        al_truthy(case al_truthy(OrEq) of
            true -> (Ha =< Lb);
            false -> (Ha < Lb)
        end)) of
        true -> '$alien:sym:true';
        false -> case ((not (La =:= nil orelse La =:= [])) andalso
            (not (Hb =:= nil orelse Hb =:= [])) andalso
            al_truthy(case al_truthy(OrEq) of
                true -> (La > Hb);
                false -> (La >= Hb)
            end)) of
            true -> '$alien:sym:false';
            false -> nil
        end
    end.

%% Unsigned `a <u b` (or-eq: `<=u`): the signed test when both words are non-negative, and by sign when exactly one
%% is known negative, a negative word being at least 2^63 unsigned.
xa_air_opt_kb_cmp_ult(A, B, OrEq) ->
    La = xa_air_opt_kb_lo(A),
    Ha = xa_air_opt_kb_hi(A),
    Lb = xa_air_opt_kb_lo(B),
    Hb = xa_air_opt_kb_hi(B),
    case ((not (La =:= nil orelse La =:= [])) andalso
        (La >= 0) andalso
        (not (Lb =:= nil orelse Lb =:= [])) andalso
        (Lb >= 0)) of
        true -> xa_air_opt_kb_cmp_lt(A, B, OrEq);
        false -> case ((not (Ha =:= nil orelse Ha =:= [])) andalso
            (Ha < 0) andalso
            (not (Lb =:= nil orelse Lb =:= [])) andalso
            (Lb >= 0)) of
            true -> '$alien:sym:false';
            false -> case ((not (La =:= nil orelse La =:= [])) andalso
                (La >= 0) andalso
                (not (Hb =:= nil orelse Hb =:= [])) andalso
                (Hb < 0)) of
                true -> '$alien:sym:true';
                false -> nil
            end
        end
    end.

%% `a == b`: false for disjoint ranges or a constant with a bit the other side never sets, true for equal constants.
xa_air_opt_kb_cmp_eq(A, B) ->
    Ca = xa_air_opt_kb_const(A),
    Cb = xa_air_opt_kb_const(B),
    La = xa_air_opt_kb_lo(A),
    Ha = xa_air_opt_kb_hi(A),
    Lb = xa_air_opt_kb_lo(B),
    Hb = xa_air_opt_kb_hi(B),
    case ((not (Ca =:= nil orelse Ca =:= [])) andalso (not (Cb =:= nil orelse Cb =:= []))) of
        true -> case (Ca == Cb) of
            true -> '$alien:sym:true';
            false -> '$alien:sym:false'
        end;
        false -> case ((not (Ha =:= nil orelse Ha =:= [])) andalso
            (not (Lb =:= nil orelse Lb =:= [])) andalso
            (Ha < Lb)) of
            true -> '$alien:sym:false';
            false -> case ((not (Hb =:= nil orelse Hb =:= [])) andalso
                (not (La =:= nil orelse La =:= [])) andalso
                (Hb < La)) of
                true -> '$alien:sym:false';
                false -> case ((not (Ca =:= nil orelse Ca =:= [])) andalso
                    (not al_truthy(xa_air_opt_kb_sub_p(Ca, xa_air_opt_kb_m(B))))) of
                    true -> '$alien:sym:false';
                    false -> case ((not (Cb =:= nil orelse Cb =:= [])) andalso
                        (not al_truthy(xa_air_opt_kb_sub_p(Cb, xa_air_opt_kb_m(A))))) of
                        true -> '$alien:sym:false';
                        false -> nil
                    end
                end
            end
        end
    end.

%% Static truth ('true or 'false) of the integer comparison `a opstr b` from its operands' values, else nil.
xa_air_opt_kb_cmp(Opstr, A, B) ->
    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
        true -> nil;
        false -> case (Opstr =:= "l.lt") of
            true -> xa_air_opt_kb_cmp_lt(A, B, nil);
            false -> case (Opstr =:= "l.le") of
                true -> xa_air_opt_kb_cmp_lt(A, B, true);
                false -> case (Opstr =:= "l.gt") of
                    true -> xa_air_opt_kb_cmp_lt(B, A, nil);
                    false -> case (Opstr =:= "l.ge") of
                        true -> xa_air_opt_kb_cmp_lt(B, A, true);
                        false -> case (Opstr =:= "l.ult") of
                            true -> xa_air_opt_kb_cmp_ult(A, B, nil);
                            false -> case (Opstr =:= "l.ule") of
                                true -> xa_air_opt_kb_cmp_ult(A, B, true);
                                false -> case (Opstr =:= "l.ugt") of
                                    true -> xa_air_opt_kb_cmp_ult(B, A, nil);
                                    false -> case (Opstr =:= "l.uge") of
                                        true -> xa_air_opt_kb_cmp_ult(B, A, true);
                                        false -> case (Opstr =:= "l.eq") of
                                            true -> xa_air_opt_kb_cmp_eq(A, B);
                                            false -> case (Opstr =:= "l.ne") of
                                                true -> R = xa_air_opt_kb_cmp_eq(A, B),
                                                case (R =:= '$alien:sym:true') of
                                                    true -> '$alien:sym:false';
                                                    false -> case (R =:= '$alien:sym:false') of
                                                        true -> '$alien:sym:true';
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
            end
        end
    end.

%% Integer attribute `key` of an instruction attribute list, else nil.
xa_air_opt_kb_attr_int(Attrs, Key) ->
    case (not (is_list(Attrs) andalso Attrs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Attrs)) andalso
            (al_str(al_car(al_car(Attrs))) =:= Key) andalso
            al_pairp(al_cdr(al_car(Attrs))) andalso
            is_number(al_nth(1, al_car(Attrs))) andalso
            (not is_float(al_nth(1, al_car(Attrs))))) of
            true -> al_nth(1, al_car(Attrs));
            false -> xa_air_opt_kb_attr_int(al_cdr(Attrs), Key)
        end
    end.

%% Marks the targets of the `blk-ref` / `sw-arm` operands of an `h.case` or `h.catch.enter` in spec-m: they are
%% entered without visible edge arguments, so their parameters stay unknown.
xa_air_opt_kb_mark_refs(Args, Blkidx, SpecM) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> SpecM;
        false ->
            A = al_car(Args),
            Tag = xa_air_v_op_tag(A),
            Bref = case (Tag =:= 'blk-ref') of
                true -> A;
                false -> case (Tag =:= 'sw-arm') of
                    true -> al_nth(2, A);
                    false -> nil
                end
            end,
            Bid = case ((is_list(Bref) andalso Bref =/= []) andalso (al_car(Bref) =:= 'blk-ref')) of
                true -> maps:get(xa_air_v_op_arg1(Bref), Blkidx, nil);
                false -> nil
            end,
            xa_air_opt_kb_mark_refs(
                al_cdr(Args),
                Blkidx,
                case (Bid =:= nil orelse Bid =:= []) of
                    true -> SpecM;
                    false -> al_put(SpecM, Bid, true)
                end
            )
    end.

%% True for the integer ops whose result the rewriter may replace: and/or/xor/add/sub/mul, shifts, extensions and
%% loads.
xa_air_opt_kb_int_op_p(Opstr) ->
    case xa_air_opt_l_bin_op_p(Opstr) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Opstr =:= "l.load") orelse (Opstr =:= "l.zext") orelse (Opstr =:= "l.sext"))
    end.

%% True for an AIR operand that is the immediate `(imm-i c)`.
xa_air_opt_kb_imm_p(Op, C) ->
    ((xa_air_v_op_tag(Op) =:= 'imm-i') andalso (xa_air_v_op_arg1(Op) =:= C)).

%% True when ins already is the strength-reduction constant form `(l.add (imm-i c) (imm-i 0))`.
xa_air_opt_kb_const_form_p(Ins, C) ->
    Args = xa_air_inst_args(Ins),
    case (al_str(xa_air_inst_op(Ins)) =:= "l.add") of
        true ->
            case (is_list(Args) andalso Args =/= []) of
                true ->
                    case al_pairp(al_cdr(Args)) of
                        true ->
                            case al_truthy(xa_air_opt_kb_imm_p(al_car(Args), C)) of
                                true ->
                                    xa_air_opt_kb_imm_p(al_nth(1, Args), 0);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Operand that a chain link reads, as an SSA name: the non-constant operand of an `l.and` with a constant, the
%% shifted operand of a shift by a constant count, or the operand of a free re-tag; nil for any other instruction.
xa_air_opt_kb_link_src(Ins, AvM) ->
    Op = xa_air_inst_op(Ins),
    Opstr = case is_list(Op) of
        true -> Op;
        false -> al_str(Op)
    end,
    Args = xa_air_inst_args(Ins),
    A = al_car(Args),
    B = case (is_list(Args) andalso Args =/= []) of
        true -> al_car(al_cdr(Args));
        false -> nil
    end,
    Va = case (xa_air_v_op_tag(A) =:= var) of
        true -> xa_air_v_op_arg1(A);
        false -> nil
    end,
    Vb = case (xa_air_v_op_tag(B) =:= var) of
        true -> xa_air_v_op_arg1(B);
        false -> nil
    end,
    case ((Opstr =:= "l.val.bits") orelse (Opstr =:= "l.fix.word")) of
        true -> Va;
        false -> case (B =:= nil orelse B =:= []) of
            true -> nil;
            false -> case (Opstr =:= "l.and") of
                true -> case ((not (Va =:= nil orelse Va =:= [])) andalso
                    (not al_null(xa_air_opt_kb_const(xa_air_opt_kb_opnd(B, AvM))))) of
                    true -> Va;
                    false -> case ((not (Vb =:= nil orelse Vb =:= [])) andalso
                        (not al_null(xa_air_opt_kb_const(xa_air_opt_kb_opnd(A, AvM))))) of
                        true -> Vb;
                        false -> nil
                    end
                end;
                false -> case ((Opstr =:= "l.shl") orelse (Opstr =:= "l.sar") orelse (Opstr =:= "l.shr")) of
                    true -> case ((not (Va =:= nil orelse Va =:= [])) andalso
                        (not al_null(xa_air_opt_kb_const(xa_air_opt_kb_opnd(B, AvM))))) of
                        true -> Va;
                        false -> nil
                    end;
                    false -> nil
                end
            end
        end
    end.

%% True when instruction ins, whose result has abstract value av, may be rewritten: a constant integer result not
%% yet in constant form, or a link reading a source at least two links back or masking nothing.
xa_air_opt_kb_cand_p(Ins, Opstr, Av, AvM) ->
    C = xa_air_opt_kb_const(Av),
    case (not al_truthy(xa_air_opt_kb_int_op_p(Opstr))) of
        true -> nil;
        false -> case (not (C =:= nil orelse C =:= [])) of
            true -> case al_truthy(xa_air_l_fixnum_fits(C)) of
                true ->
                    (not al_truthy(xa_air_opt_kb_const_form_p(Ins, C)));
                false -> nil
            end;
            false -> X = xa_air_opt_kb_link_src(Ins, AvM),
            Src = xa_air_opt_kb_src(Av),
            case (not (X =:= nil orelse X =:= [])) of
                true ->
                    case is_list(Src) of
                        true ->
                            case (not (Src =:= X)) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case (Opstr =:= "l.and") of
                                        true ->
                                            xa_air_opt_kb_sub_p(xa_air_opt_kb_m(maps:get(X, AvM, nil)), al_nth(2, Av));
                                        false -> nil
                                    end
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% Walk step for an `l.*` instruction with one destination: a decided comparison enters fold-m, and an `i64` or
%% `val` result with a known abstract value enters av-m. Returns the new (av-m fold-m slen-m spec-m cand), or nil.
xa_air_opt_kb_step_l(Ins, Opstr, Valtbl, AvM, FoldM, SlenM, SpecM, Cand) ->
    Dsts = xa_air_inst_dsts(Ins),
    Args = xa_air_inst_args(Ins),
    case ((Dsts =:= nil orelse Dsts =:= []) orelse (not al_null(al_cdr(Dsts)))) of
        true -> nil;
        false ->
            Dn = xa_air_v_dst_name(al_car(Dsts)),
            Dty = al_str(xa_air_v_dst_type(al_car(Dsts))),
            case (Dty =:= "b1") of
                true -> case ((is_list(Args) andalso Args =/= []) andalso
                    al_pairp(al_cdr(Args)) andalso
                    al_truthy(xa_air_opt_l_cmp_op_p(Opstr))) of
                    true ->
                        Tv = xa_air_opt_kb_cmp(
                            Opstr,
                            xa_air_opt_kb_word(al_car(Args), AvM, Valtbl),
                            xa_air_opt_kb_word(al_nth(1, Args), AvM, Valtbl)
                        ),
                        case (Tv =:= nil orelse Tv =:= []) of
                            true -> nil;
                            false -> [AvM, al_put(FoldM, Dn, Tv), SlenM, SpecM, true]
                        end;
                    false -> nil
                end;
                false -> case ((Dty =:= "i64") orelse (Dty =:= "val")) of
                    true -> case al_truthy(xa_air_opt_r2_hoisted_var_p(Dn)) of
                        true -> nil;
                        false ->
                            Av = xa_air_opt_kb_xfer(Opstr, Args, AvM, FoldM, SlenM, Valtbl),
                            case (Av =:= nil orelse Av =:= []) of
                                true -> nil;
                                false ->
                                    [
                                        al_put(AvM, Dn, Av),
                                        FoldM,
                                        SlenM,
                                        SpecM,
                                        case Cand of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                xa_air_opt_kb_cand_p(Ins, Opstr, Av, AvM)
                                        end
                                    ]
                            end
                    end;
                    false -> nil
                end
            end
    end.

%% Walk step for an `h.*` instruction: `h.case` / `h.catch.enter` targets enter spec-m, an `h.const` string its
%% length into slen-m, and `h.const` / `h.refine` words into av-m. Returns the new state list, or nil.
xa_air_opt_kb_step_h(Ins, Opstr, Blkidx, Valtbl, AvM, FoldM, SlenM, SpecM, Cand) ->
    case ((Opstr =:= "h.case") orelse (Opstr =:= "h.catch.enter")) of
        true -> [AvM, FoldM, SlenM, xa_air_opt_kb_mark_refs(xa_air_inst_args(Ins), Blkidx, SpecM), Cand];
        false -> case (not ((Opstr =:= "h.const") orelse (Opstr =:= "h.refine"))) of
            true -> nil;
            false -> Dsts = xa_air_inst_dsts(Ins),
            Dn = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            Sl = case ((not (Dn =:= nil orelse Dn =:= [])) andalso (Opstr =:= "h.const")) of
                true -> xa_air_opt_kb_attr_int(xa_air_inst_attrs(Ins), "slen");
                false -> nil
            end,
            Av = case (Dn =:= nil orelse Dn =:= []) of
                true -> nil;
                false -> xa_air_opt_kb_xfer(Opstr, xa_air_inst_args(Ins), AvM, FoldM, SlenM, Valtbl)
            end,
            case ((Sl =:= nil orelse Sl =:= []) andalso (Av =:= nil orelse Av =:= [])) of
                true -> nil;
                false ->
                    [
                        case (Av =:= nil orelse Av =:= []) of
                            true -> AvM;
                            false -> al_put(AvM, Dn, Av)
                        end,
                        FoldM,
                        case (Sl =:= nil orelse Sl =:= []) of
                            true -> SlenM;
                            false -> al_put(SlenM, Dn, Sl)
                        end,
                        SpecM,
                        Cand
                    ]
            end
        end
    end.

%% Abstract interpretation of insts[i..n), threading (av-m fold-m slen-m spec-m cand); cand records that some
%% rewrite may apply. Returns that list.
% -spec xa_air_opt_kb_insts(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_kb_insts(Insts, I, N, Blkidx, Valtbl, AvM, FoldM, SlenM, SpecM, Cand) ->
    case (I >= N) of
        true -> [AvM, FoldM, SlenM, SpecM, Cand];
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_inst_op(Ins),
            Opstr = case is_list(Op) of
                true -> Op;
                false -> al_str(Op)
            end,
            C0 = case (al_len(Opstr) >= 4) of
                true -> al_at(Opstr, 0);
                false -> 0
            end,
            R = case (C0 =:= 108) of
                true -> xa_air_opt_kb_step_l(Ins, Opstr, Valtbl, AvM, FoldM, SlenM, SpecM, Cand);
                false -> case (C0 =:= 104) of
                    true -> xa_air_opt_kb_step_h(Ins, Opstr, Blkidx, Valtbl, AvM, FoldM, SlenM, SpecM, Cand);
                    false -> case ((C0 =:= 99) andalso (Opstr =:= "call.rt")) of
                        true -> xa_air_opt_kb_step_l(Ins, Opstr, Valtbl, AvM, FoldM, SlenM, SpecM, Cand);
                        false -> nil
                    end
                end
            end,
            case (R =:= nil orelse R =:= []) of
                true -> xa_air_opt_kb_insts(Insts, al_wrap((I + 1)), N, Blkidx, Valtbl, AvM, FoldM, SlenM, SpecM, Cand);
                false ->
                    xa_air_opt_kb_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Blkidx,
                        Valtbl,
                        al_car(R),
                        al_nth(1, R),
                        al_nth(2, R),
                        al_nth(3, R),
                        al_car(al_cdr(al_cdr(al_cdr(al_cdr(R)))))
                    )
            end
    end.

%% Abstract values of a list of edge arguments, or the symbol `top` when none is known.
xa_air_opt_kb_arg_avs(Args, AvM, Valtbl, Acc, Any) ->
    case (Args =:= nil orelse Args =:= []) of
        true ->
            case al_truthy(Any) of
                true -> lists:reverse(Acc);
                false -> top
            end;
        false ->
            Av = xa_air_opt_kb_word(al_car(Args), AvM, Valtbl),
            xa_air_opt_kb_arg_avs(
                al_cdr(Args),
                AvM,
                Valtbl,
                al_cons(Av, Acc),
                case Any of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (not (Av =:= nil orelse Av =:= []))
                end
            )
    end.

%% Records one forward edge `bref` (a `blk-ref`) leaving the block of RPO rank r: the target's pend-m entry gains the
%% edge's argument values. Back edges (to a rank at or before r) add nothing; their targets' parameters are unknown.
xa_air_opt_kb_edge(Bref, R, Rn, Blkidx, AvM, Valtbl, PendM) ->
    S = case ((is_list(Bref) andalso Bref =/= []) andalso (al_car(Bref) =:= 'blk-ref')) of
        true -> maps:get(xa_air_v_op_arg1(Bref), Blkidx, nil);
        false -> nil
    end,
    case (S =:= nil orelse S =:= []) of
        true -> PendM;
        false ->
            Rs = xa_air_opt_rn_get(Rn, S),
            case ((Rs =:= nil orelse Rs =:= []) orelse (Rs =< R)) of
                true -> PendM;
                false ->
                    Args = xa_air_v_op_arg2(Bref),
                    al_put(PendM, S, al_cons(case (Args =:= nil orelse Args =:= []) of
    true -> nil;
    false -> xa_air_opt_kb_arg_avs(Args, AvM, Valtbl, nil, nil)
end, maps:get(S, PendM, nil)))
            end
    end.

%% Records every `blk-ref` and `sw-arm` target among terminator operands as a live edge.
xa_air_opt_kb_edges_all(Args, R, Rn, Blkidx, AvM, Valtbl, PendM) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> PendM;
        false ->
            A = al_car(Args),
            Tag = xa_air_v_op_tag(A),
            Bref = case (Tag =:= 'blk-ref') of
                true -> A;
                false -> case (Tag =:= 'sw-arm') of
                    true -> al_nth(2, A);
                    false -> nil
                end
            end,
            xa_air_opt_kb_edges_all(
                al_cdr(Args),
                R,
                Rn,
                Blkidx,
                AvM,
                Valtbl,
                case (Bref =:= nil orelse Bref =:= []) of
                    true -> PendM;
                    false -> xa_air_opt_kb_edge(Bref, R, Rn, Blkidx, AvM, Valtbl, PendM)
                end
            )
    end.

%% Records the live out-edges of a terminator: a `br` on a decided condition keeps only its taken edge.
xa_air_opt_kb_edges(Term, R, Rn, Blkidx, AvM, FoldM, Valtbl, PendM) ->
    Args = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    Cv = case ((not (Term =:= nil orelse Term =:= [])) andalso
        (al_str(xa_air_term_op(Term)) =:= "br") andalso
        (xa_air_v_op_tag(al_car(Args)) =:= var)) of
        true -> maps:get(xa_air_v_op_arg1(al_car(Args)), FoldM, nil);
        false -> nil
    end,
    case (Cv =:= '$alien:sym:true') of
        true -> xa_air_opt_kb_edge(al_nth(1, Args), R, Rn, Blkidx, AvM, Valtbl, PendM);
        false -> case (Cv =:= '$alien:sym:false') of
            true -> xa_air_opt_kb_edge(al_nth(2, Args), R, Rn, Blkidx, AvM, Valtbl, PendM);
            false -> xa_air_opt_kb_edges_all(Args, R, Rn, Blkidx, AvM, Valtbl, PendM)
        end
    end.

%% True when some edge record is `top` (every argument unknown).
xa_air_opt_kb_any_top_p(Edges) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> nil;
        false -> case (al_car(Edges) =:= top) of
            true -> true;
            false -> xa_air_opt_kb_any_top_p(al_cdr(Edges))
        end
    end.

%% Join of the head elements of the edge argument lists (nil when there is no edge).
xa_air_opt_kb_join_heads(Edges, Acc) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> Acc;
        false -> case (Acc =:= nil orelse Acc =:= []) of
            true -> nil;
            false -> xa_air_opt_kb_join_heads(al_cdr(Edges), xa_air_opt_kb_join(Acc, al_car(al_car(Edges))))
        end
    end.

%% Each edge argument list without its head element.
xa_air_opt_kb_tails(Edges, Acc) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_kb_tails(al_cdr(Edges), al_cons(al_cdr(al_car(Edges)), Acc))
    end.

%% Extract `(lo . hi)` from a `(range lo hi)` fact on a parameter, or nil.
xa_air_opt_kb_param_rng(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Fs)) andalso
            (al_str(al_car(al_car(Fs))) =:= "range") andalso
            al_pairp(al_cdr(al_car(Fs))) andalso
            al_pairp(al_cdr(al_cdr(al_car(Fs)))) andalso
            is_number(al_nth(1, al_car(Fs))) andalso
            (not is_float(al_nth(1, al_car(Fs)))) andalso
            is_number(al_nth(2, al_car(Fs))) andalso
            (not is_float(al_nth(2, al_car(Fs)))) andalso
            (al_nth(1, al_car(Fs)) =< al_nth(2, al_car(Fs)))) of
            true -> al_cons(al_nth(1, al_car(Fs)), al_nth(2, al_car(Fs)));
            false -> xa_air_opt_kb_param_rng(al_cdr(Fs))
        end
    end.

%% Abstract values of a block's parameters: the join of the live incoming edges' arguments, or for blocks with
%% unknown inputs (edges nil) the declared facts (`fix` on a `val` clears the tag bits; `range` narrows [lo, hi]).
xa_air_opt_kb_params(Params, Edges, AvM) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> AvM;
        false ->
            P = al_car(Params),
            J = case (Edges =:= nil orelse Edges =:= []) of
                true -> nil;
                false -> xa_air_opt_kb_join_heads(al_cdr(Edges), al_car(al_car(Edges)))
            end,
            Fs = xa_air_v_param_facts(P),
            Av = case (not (J =:= nil orelse J =:= [])) of
                true -> J;
                false -> case ((al_str(xa_air_v_param_type(P)) =:= "val") andalso al_truthy(xa_air_v_has_fact_p(Fs, "fix"))) of
                    true -> Rg = xa_air_opt_kb_param_rng(Fs),
                    case ((not (Rg =:= nil orelse Rg =:= [])) andalso
                        ((al_car(Rg) * 8) >= -9223372036854775808) andalso
                        ((al_cdr(Rg) * 8) =< 9223372036854775807)) of
                        true ->
                            Lo8 = (al_car(Rg) * 8),
                            Hi8 = (al_cdr(Rg) * 8),
                            xa_air_opt_kb_mk(
                                nil,
                                0,
                                case (Lo8 >= 0) of
                                    true -> 9223372036854775800;
                                    false -> -8
                                end,
                                Lo8,
                                Hi8
                            );
                        false -> [nil, 0, -8, nil, nil]
                    end;
                    false -> nil
                end
            end,
            xa_air_opt_kb_params(
                al_cdr(Params),
                case (Edges =:= nil orelse Edges =:= []) of
                    true -> nil;
                    false -> xa_air_opt_kb_tails(Edges, nil)
                end,
                case (Av =:= nil orelse Av =:= []) of
                    true -> AvM;
                    false -> al_put(AvM, xa_air_v_param_name(P), Av)
                end
            )
    end.

%% Marks every target of a terminator operand (`blk-ref` or `sw-arm`) at or before RPO rank r as a back-edge
%% target in back-m.
xa_air_opt_kb_back_args(Args, R, Rn, Blkidx, BackM) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> BackM;
        false ->
            A = al_car(Args),
            Tag = xa_air_v_op_tag(A),
            Bref = case (Tag =:= 'blk-ref') of
                true -> A;
                false -> case (Tag =:= 'sw-arm') of
                    true -> al_nth(2, A);
                    false -> nil
                end
            end,
            S = case ((is_list(Bref) andalso Bref =/= []) andalso (al_car(Bref) =:= 'blk-ref')) of
                true -> maps:get(xa_air_v_op_arg1(Bref), Blkidx, nil);
                false -> nil
            end,
            Rs = case (S =:= nil orelse S =:= []) of
                true -> nil;
                false -> xa_air_opt_rn_get(Rn, S)
            end,
            xa_air_opt_kb_back_args(
                al_cdr(Args),
                R,
                Rn,
                Blkidx,
                case ((not (Rs =:= nil orelse Rs =:= [])) andalso (Rs =< R)) of
                    true -> al_put(BackM, S, true);
                    false -> BackM
                end
            )
    end.

%% spec-m extended by every block a non-terminator instruction of insts[i..n) targets (`h.case` arms, catch handlers).
% -spec xa_air_opt_kb_spec_insts(list(), integer(), integer(), any(), any()) -> any().
xa_air_opt_kb_spec_insts(Insts, I, N, Blkidx, SpecM) ->
    case (I >= N) of
        true -> SpecM;
        false ->
            xa_air_opt_kb_spec_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Blkidx,
                xa_air_opt_kb_mark_refs(xa_air_inst_args(al_at(Insts, I)), Blkidx, SpecM)
            )
    end.

%% Pre-scan of the reachable blocks rpo for instruction-level block targets: such a block is entered with unknown
%% values from wherever its `h.case` or `h.catch.enter` sits, before or after it in RPO.
xa_air_opt_kb_spec_scan(Rpo, Blocks, Blkidx, SpecM) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> SpecM;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, al_car(Rpo))),
            xa_air_opt_kb_spec_scan(
                al_cdr(Rpo),
                Blocks,
                Blkidx,
                xa_air_opt_kb_spec_insts(Insts, 0, al_len(Insts), Blkidx, SpecM)
            )
    end.

%% Back-edge targets (loop headers) of the reachable blocks rpo.
xa_air_opt_kb_back(Rpo, Blocks, Rn, Blkidx, BackM) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> BackM;
        false ->
            B = al_car(Rpo),
            Term = xa_air_blk_term(al_at(Blocks, B)),
            xa_air_opt_kb_back(
                al_cdr(Rpo),
                Blocks,
                Rn,
                Blkidx,
                case (Term =:= nil orelse Term =:= []) of
                    true -> BackM;
                    false -> xa_air_opt_kb_back_args(xa_air_term_args(Term), xa_air_opt_rn_get(Rn, B), Rn, Blkidx, BackM)
                end
            )
    end.

%% Forward walk over the blocks rpo. A block is live when it is the entry, a handler, a special target (pre-scanned
%% into spec-m), a back-edge target (its back edge may come from a live block visited later) or has a live forward
%% incoming edge; other blocks are dead and skipped. Returns (av-m fold-m live-m cand).
xa_air_opt_kb_walk(Rpo, Blocks, Blkidx, Rn, Valtbl, AvM, FoldM, SlenM, SpecM, PendM, BackM, LiveM, Cand) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [AvM, FoldM, LiveM, Cand];
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            Edges = maps:get(B, PendM, nil),
            Special = case (B =:= 0) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case maps:is_key(B, SpecM) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xa_air_opt_tags_has_p(xa_air_blk_attrs(Blk), "handler")
                    end
            end,
            case ((not al_truthy(Special)) andalso
                (Edges =:= nil orelse Edges =:= []) andalso
                (not maps:is_key(B, BackM))) of
                true ->
                    xa_air_opt_kb_walk(
                        al_cdr(Rpo),
                        Blocks,
                        Blkidx,
                        Rn,
                        Valtbl,
                        AvM,
                        FoldM,
                        SlenM,
                        SpecM,
                        PendM,
                        BackM,
                        LiveM,
                        Cand
                    );
                false ->
                    Params = xa_air_blk_params(Blk),
                    Unknown = case Special of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case maps:is_key(B, BackM) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xa_air_opt_kb_any_top_p(Edges)
                            end
                    end,
                    Av1 = case (Params =:= nil orelse Params =:= []) of
                        true -> AvM;
                        false ->
                            xa_air_opt_kb_params(
                                Params,
                                case al_truthy(Unknown) of
                                    true -> nil;
                                    false -> Edges
                                end,
                                AvM
                            )
                    end,
                    Insts = xa_air_blk_insts(Blk),
                    Ir = xa_air_opt_kb_insts(Insts, 0, al_len(Insts), Blkidx, Valtbl, Av1, FoldM, SlenM, SpecM, Cand),
                    Av2 = al_car(Ir),
                    Fold2 = al_nth(1, Ir),
                    Pend2 = xa_air_opt_kb_edges(
                        xa_air_blk_term(Blk),
                        xa_air_opt_rn_get(Rn, B),
                        Rn,
                        Blkidx,
                        Av2,
                        Fold2,
                        Valtbl,
                        PendM
                    ),
                    xa_air_opt_kb_walk(
                        al_cdr(Rpo),
                        Blocks,
                        Blkidx,
                        Rn,
                        Valtbl,
                        Av2,
                        Fold2,
                        al_nth(2, Ir),
                        al_nth(3, Ir),
                        Pend2,
                        BackM,
                        al_put(LiveM, B, true),
                        al_car(al_cdr(al_cdr(al_cdr(al_cdr(Ir)))))
                    )
            end
    end.

%% Adds the operand uses of insts[i..n) to uses; a decided comparison's operands are not counted.
% -spec xa_air_opt_kb_count_insts(list(), integer(), integer(), any(), any()) -> any().
xa_air_opt_kb_count_insts(Insts, I, N, FoldM, Uses) ->
    case (I >= N) of
        true -> Uses;
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            Folded = ((is_list(Dsts) andalso Dsts =/= []) andalso
                al_null(al_cdr(Dsts)) andalso
                maps:is_key(xa_air_v_dst_name(al_car(Dsts)), FoldM)),
            xa_air_opt_kb_count_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                FoldM,
                case al_truthy(Folded) of
                    true -> Uses;
                    false -> xa_air_opt_count_uses_ops(xa_air_inst_args(Ins), Uses)
                end
            )
    end.

%% Use counts over the live blocks of rpo, terminators included.
xa_air_opt_kb_count(Rpo, Blocks, LiveM, FoldM, Uses) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> Uses;
        false ->
            B = al_car(Rpo),
            case (not maps:is_key(B, LiveM)) of
                true -> xa_air_opt_kb_count(al_cdr(Rpo), Blocks, LiveM, FoldM, Uses);
                false ->
                    Blk = al_at(Blocks, B),
                    Insts = xa_air_blk_insts(Blk),
                    Term = xa_air_blk_term(Blk),
                    U1 = xa_air_opt_kb_count_insts(Insts, 0, al_len(Insts), FoldM, Uses),
                    xa_air_opt_kb_count(
                        al_cdr(Rpo),
                        Blocks,
                        LiveM,
                        FoldM,
                        case (Term =:= nil orelse Term =:= []) of
                            true -> U1;
                            false -> xa_air_opt_count_uses_ops(xa_air_term_args(Term), U1)
                        end
                    )
            end
    end.

%% Backward sweep over insts[i] down to index 0: an effect-free instruction whose results are all unused releases
%% its operand uses (decided comparisons never counted theirs).
% -spec xa_air_opt_kb_sweep_insts(list(), integer(), any(), any()) -> any().
xa_air_opt_kb_sweep_insts(Insts, I, FoldM, Uses) ->
    case (I < 0) of
        true -> Uses;
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            Folded = ((is_list(Dsts) andalso Dsts =/= []) andalso
                al_null(al_cdr(Dsts)) andalso
                maps:is_key(xa_air_v_dst_name(al_car(Dsts)), FoldM)),
            xa_air_opt_kb_sweep_insts(
                Insts,
                al_wrap((I - 1)),
                FoldM,
                case ((not al_truthy(Folded)) andalso al_truthy(xa_air_opt_dce_droppable_p(Ins, Uses))) of
                    true -> xa_air_opt_dec_uses_ops(xa_air_inst_args(Ins), Uses);
                    false -> Uses
                end
            )
    end.

%% Releases the operand uses of dead instructions over the live blocks in reverse RPO (rev-rpo), so that a use count
%% reflects only code that survives dead-code elimination.
xa_air_opt_kb_sweep(RevRpo, Blocks, LiveM, FoldM, Uses) ->
    case (RevRpo =:= nil orelse RevRpo =:= []) of
        true -> Uses;
        false ->
            B = al_car(RevRpo),
            xa_air_opt_kb_sweep(
                al_cdr(RevRpo),
                Blocks,
                LiveM,
                FoldM,
                case maps:is_key(B, LiveM) of
                    true ->
                        Insts = xa_air_blk_insts(al_at(Blocks, B)),
                        xa_air_opt_kb_sweep_insts(Insts, al_wrap((al_len(Insts) - 1)), FoldM, Uses);
                    false -> Uses
                end
            )
    end.

%% Machine instructions a chain link costs: re-tags are free, except an `l.fix.word` the backend must mask.
% -spec xa_air_opt_kb_link_cost(any(), any()) -> integer().
xa_air_opt_kb_link_cost(Ins, AvM) ->
    Op = xa_air_inst_op(Ins),
    Opstr = case is_list(Op) of
        true -> Op;
        false -> al_str(Op)
    end,
    case (Opstr =:= "l.val.bits") of
        true -> 0;
        false -> case (Opstr =:= "l.fix.word") of
            true -> case (al_truthy(xa_air_opt_tags_has_p(xa_air_inst_attrs(Ins), "tag0")) orelse
                al_truthy(xa_air_opt_kb_sub_p(xa_air_opt_kb_m(xa_air_opt_kb_opnd(al_car(xa_air_inst_args(Ins)), AvM)), -8))) of
                true -> 0;
                false -> 1
            end;
            false -> 1
        end
    end.

%% Instructions that die when chain value vn is recomputed from src, added to acc: the links toward src (starting at
%% vn's own operand) that share the source and whose only use is the next link. ctx = (av-m fold-m uses blocks
%% valtbl).
% -spec xa_air_opt_kb_old_cost(any(), any(), any(), integer()) -> integer().
xa_air_opt_kb_old_cost(Vn, Src, Ctx, Acc) ->
    AvM = al_car(Ctx),
    Blocks = al_nth(3, Ctx),
    Valtbl = al_car(al_cdr(al_cdr(al_cdr(al_cdr(Ctx))))),
    Ins = xa_air_opt_l_kgf_def(Vn, Valtbl, Blocks),
    X = case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_opt_kb_link_src(Ins, AvM)
    end,
    Xi = case ((X =:= nil orelse X =:= []) orelse
        (X =:= Src) orelse
        (not (maps:get(X, al_nth(2, Ctx), nil) =:= 1))) of
        true -> nil;
        false -> xa_air_opt_l_kgf_def(X, Valtbl, Blocks)
    end,
    case ((Xi =:= nil orelse Xi =:= []) orelse
        al_null(xa_air_opt_kb_link_src(Xi, AvM)) orelse
        (not (xa_air_opt_kb_src(maps:get(X, AvM, nil)) =:= Src))) of
        true -> Acc;
        false -> xa_air_opt_kb_old_cost(X, Src, Ctx, al_wrap((Acc + xa_air_opt_kb_link_cost(Xi, AvM))))
    end.

%% Cheapest canonical form of chain value av = (src s m ...) as (cost op shift mask), or nil when none applies: op
%% 'copy (src itself), 'and (`src & m`), 'sar / 'shr / 'shl (the shift alone already equals the value), 'sar-and /
%% 'shl-and (shift, then mask). A mask outside the sign-extended imm32 range costs one more instruction, and one
%% outside the fixnum range is never emitted. A tagged value (tag bits known zero) must end in an instruction the
%% MIR verifier's R1 rule accepts as a fixnum witness: a mask with clear tag bits, a left shift by 3 or more, or a
%% copy of the source when src-bits says it is the word of a `val` (never a bare right shift or short left shift).
xa_air_opt_kb_plan(Av, AvM, SrcBits) ->
    Src = al_car(Av),
    S = al_nth(1, Av),
    M = al_nth(2, Av),
    Poss = xa_air_opt_kb_m(maps:get(Src, AvM, nil)),
    Tagged = xa_air_opt_kb_sub_p(M, -8),
    Mc = case al_truthy(xa_air_opt_kb_imm32_p(M)) of
        true -> 1;
        false -> case al_truthy(xa_air_l_fixnum_fits(M)) of
            true -> 2;
            false -> 0
        end
    end,
    case (S =:= 0) of
        true -> case (al_truthy(xa_air_opt_kb_sub_p(Poss, M)) andalso
            ((not al_truthy(Tagged)) orelse al_truthy(SrcBits))) of
            true -> [0, copy, 0, M];
            false -> case (Mc =:= 0) of
                true -> nil;
                false -> [Mc, 'and', 0, M]
            end
        end;
        false -> case (S > 0) of
            true -> case ((not al_truthy(Tagged)) andalso al_truthy(xa_air_opt_kb_sub_p(xa_air_opt_kb_sar(Poss, S), M))) of
                true -> [1, sar, S, M];
                false -> case ((not al_truthy(Tagged)) andalso
                    al_truthy(xa_air_opt_kb_sub_p(xa_air_opt_kb_shr(Poss, S), M)) andalso
                    (xa_air_opt_kb_shr(M, al_wrap((64 - S))) == 0)) of
                    true -> [1, shr, S, M];
                    false -> case (Mc =:= 0) of
                        true -> nil;
                        false -> [al_wrap((1 + Mc)), 'sar-and', S, M]
                    end
                end
            end;
            false -> case (al_truthy(xa_air_opt_kb_sub_p(xa_air_opt_kb_shl(Poss, al_wrap((0 - S))), M)) andalso
                ((not al_truthy(Tagged)) orelse (S =< -3))) of
                true -> [1, shl, al_wrap((0 - S)), M];
                false -> case (Mc =:= 0) of
                    true -> nil;
                    false -> [al_wrap((1 + Mc)), 'shl-and', al_wrap((0 - S)), M]
                end
            end
        end
    end.

%% Prepends the instructions of plan pl (from source src into ins's destination) to the reversed list acc, with a
%% fresh temporary for the shift of a two-step plan; returns (acc . tmp).
xa_air_opt_kb_emit(Pl, Src, Ins, Valtbl, Tmp, Acc) ->
    Dsts = xa_air_inst_dsts(Ins),
    Facts = xa_air_inst_facts(Ins),
    Isrc = xa_air_inst_src(Ins),
    Kind = al_nth(1, Pl),
    Sv = [var, Src],
    Sh = ['imm-i', al_nth(2, Pl)],
    Mk = ['imm-i', al_nth(3, Pl)],
    case (Kind =:= copy) of
        true -> al_cons(al_cons(xa_air_mk_inst(Dsts, "l.add", [Sv, ['imm-i', 0]], Facts, Isrc, nil), Acc), Tmp);
        false -> case (Kind =:= 'and') of
            true -> al_cons(al_cons(xa_air_mk_inst(Dsts, "l.and", [Sv, Mk], Facts, Isrc, nil), Acc), Tmp);
            false -> case (Kind =:= sar) of
                true -> al_cons(al_cons(xa_air_mk_inst(Dsts, "l.sar", [Sv, Sh], Facts, Isrc, nil), Acc), Tmp);
                false -> case (Kind =:= shr) of
                    true -> al_cons(al_cons(xa_air_mk_inst(Dsts, "l.shr", [Sv, Sh], Facts, Isrc, nil), Acc), Tmp);
                    false -> case (Kind =:= shl) of
                        true -> al_cons(al_cons(xa_air_mk_inst(Dsts, "l.shl", [Sv, Sh], Facts, Isrc, nil), Acc), Tmp);
                        false -> Fr = xa_air_opt_fresh_var("kb_", Tmp, Valtbl),
                        T1 = xa_air_mk_inst(
                            [[al_car(Fr), "i64"]],
                            case (Kind =:= 'sar-and') of
                                true -> "l.sar";
                                false -> "l.shl"
                            end,
                            [Sv, Sh],
                            nil,
                            Isrc,
                            nil
                        ),
                        T2 = xa_air_mk_inst(Dsts, "l.and", [[var, al_car(Fr)], Mk], Facts, Isrc, nil),
                        al_cons([T2 | al_cons(T1, Acc)], al_cdr(Fr))
                    end
                end
            end
        end
    end.

%% Rewrites one `i64` result dn of ins with abstract value av: a constant becomes the constant form, and a chain
%% value whose plan is cheaper than the links that die is recomputed from its source. Returns (acc . tmp), or nil
%% when ins stays.
xa_air_opt_kb_rw_int(Ins, Dn, Av, Ctx, Tmp, Acc) ->
    AvM = al_car(Ctx),
    C = xa_air_opt_kb_const(Av),
    Src = xa_air_opt_kb_src(Av),
    case (not maps:is_key(Dn, al_nth(2, Ctx))) of
        true -> nil;
        false -> case (not (C =:= nil orelse C =:= [])) of
            true -> case ((not al_truthy(xa_air_l_fixnum_fits(C))) orelse al_truthy(xa_air_opt_kb_const_form_p(Ins, C))) of
                true -> nil;
                false ->
                    al_cons(al_cons(xa_air_mk_inst(
    xa_air_inst_dsts(Ins),
    "l.add",
    [['imm-i', C], ['imm-i', 0]],
    xa_air_inst_facts(Ins),
    xa_air_inst_src(Ins),
    nil
), Acc), Tmp)
            end;
            false -> case ((not is_list(Src)) orelse (Src =:= Dn) orelse al_null(xa_air_opt_kb_link_src(Ins, AvM))) of
                true -> nil;
                false -> Valtbl = al_car(al_cdr(al_cdr(al_cdr(al_cdr(Ctx))))),
                D = xa_air_opt_kb_def_of([var, Src], Valtbl, al_nth(3, Ctx)),
                Pl = xa_air_opt_kb_plan(Av, AvM, ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "l.val.bits"))),
                case ((not (Pl =:= nil orelse Pl =:= [])) andalso
                    (al_car(Pl) < xa_air_opt_kb_old_cost(Dn, Src, Ctx, 1))) of
                    true -> xa_air_opt_kb_emit(Pl, Src, Ins, Valtbl, Tmp, Acc);
                    false -> nil
                end
            end
        end
    end.

%% Rewrites insts[i..n) under ctx = (av-m fold-m uses blocks valtbl): decided comparisons become b1 constants, then
%% constant and chain results as above. Returns (insts-or-nil . tmp), nil when unchanged.
% -spec xa_air_opt_kb_rw_insts(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_kb_rw_insts(Insts, I, N, Ctx, Tmp, Acc, Chg) ->
    case (I >= N) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> nil
end, Tmp);
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            Dn = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            Op = xa_air_inst_op(Ins),
            Opstr = case is_list(Op) of
                true -> Op;
                false -> al_str(Op)
            end,
            Tv = case (Dn =:= nil orelse Dn =:= []) of
                true -> nil;
                false -> maps:get(Dn, al_nth(1, Ctx), nil)
            end,
            R = case (Dn =:= nil orelse Dn =:= []) of
                true -> nil;
                false -> case (not (Tv =:= nil orelse Tv =:= [])) of
                    true -> al_cons(al_cons(xa_air_opt_l_b1_fold_inst(
    Dsts,
    xa_air_inst_src(Ins),
    xa_air_inst_attrs(Ins),
    (Tv =:= '$alien:sym:true')
), Acc), Tmp);
                    false -> case ((al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "i64") andalso
                        al_truthy(xa_air_opt_kb_int_op_p(Opstr))) of
                        true -> Av = maps:get(Dn, al_car(Ctx), nil),
                        case (Av =:= nil orelse Av =:= []) of
                            true -> nil;
                            false -> xa_air_opt_kb_rw_int(Ins, Dn, Av, Ctx, Tmp, Acc)
                        end;
                        false -> nil
                    end
                end
            end,
            case (R =:= nil orelse R =:= []) of
                true -> xa_air_opt_kb_rw_insts(Insts, al_wrap((I + 1)), N, Ctx, Tmp, al_cons(Ins, Acc), Chg);
                false -> xa_air_opt_kb_rw_insts(Insts, al_wrap((I + 1)), N, Ctx, al_cdr(R), al_car(R), true)
            end
    end.

%% Rewrites the live blocks of rpo, turning each `br` on a decided condition into a jump to its taken target, so the
%% CFG keeps exactly the edges the walk found live and every value a rewrite reads still dominates its use. Returns
%% (changed-block-map tmp folded), the map from block index to new block and whether a terminator folded.
xa_air_opt_kb_rw_blks(Rpo, Blocks, LiveM, Ctx, Tmp, BlksM, Folded) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [BlksM, Tmp, Folded];
        false ->
            B = al_car(Rpo),
            case (not maps:is_key(B, LiveM)) of
                true -> xa_air_opt_kb_rw_blks(al_cdr(Rpo), Blocks, LiveM, Ctx, Tmp, BlksM, Folded);
                false ->
                    Blk = al_at(Blocks, B),
                    Insts = xa_air_blk_insts(Blk),
                    R = xa_air_opt_kb_rw_insts(Insts, 0, al_len(Insts), Ctx, Tmp, nil, nil),
                    Term = xa_air_blk_term(Blk),
                    Nterm = xa_air_opt_cfold_term(Term, al_nth(1, Ctx)),
                    Tchg = (not (Nterm =:= Term)),
                    xa_air_opt_kb_rw_blks(
                        al_cdr(Rpo),
                        Blocks,
                        LiveM,
                        Ctx,
                        al_cdr(R),
                        case (al_null(al_car(R)) andalso (not al_truthy(Tchg))) of
                            true -> BlksM;
                            false ->
                                al_put(BlksM, B, xa_air_mk_blk(
                            xa_air_blk_id(Blk),
                            xa_air_blk_name(Blk),
                            xa_air_blk_params(Blk),
                            case al_null(al_car(R)) of
                                true -> Insts;
                                false -> al_car(R)
                            end,
                            Nterm,
                            xa_air_blk_attrs(Blk)
                        ))
                        end,
                        case Folded of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Tchg end
                    )
            end
    end.

%% True for an and or shift whose second operand (for an `l.and`, either operand) is an `imm-i`: a chain link shape.
xa_air_opt_kb_link_shape_p(Opstr, Args) ->
    ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        (((Opstr =:= "l.and") andalso
                ((xa_air_v_op_tag(al_car(Args)) =:= 'imm-i') orelse
                    (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i'))) orelse
            (((Opstr =:= "l.sar") orelse (Opstr =:= "l.shr") orelse (Opstr =:= "l.shl")) andalso
                (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i')))).

%% Defining op and instruction of SSA operand op, as (opstr . ins), or nil for params, immediates and unknown names.
xa_air_opt_kb_def_of(Op, Valtbl, Blocks) ->
    case (not (xa_air_v_op_tag(Op) =:= var)) of
        true -> nil;
        false ->
            Ins = xa_air_opt_l_kgf_def(xa_air_v_op_arg1(Op), Valtbl, Blocks),
            case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false -> al_cons(xa_air_opt_l_kgf_op(Ins), Ins)
            end
    end.

%% Instruction among the three before insts[i] that defines SSA operand op, as (index . ins), or nil.
% -spec xa_air_opt_kb_near_ins(list(), integer(), any()) -> any().
xa_air_opt_kb_near_ins(Insts, I, Op) ->
    J = case (xa_air_v_op_tag(Op) =:= var) of
        true -> xa_air_opt_kb_near_def(Insts, I, xa_air_v_op_arg1(Op), 3);
        false -> -1
    end,
    case (J < 0) of
        true -> nil;
        false -> al_cons(J, al_at(Insts, J))
    end.

%% Opcode string of instruction ins.
xa_air_opt_kb_op_of(Ins) ->
    Op = xa_air_inst_op(Ins),
    case is_list(Op) of
        true -> Op;
        false -> al_str(Op)
    end.

%% True when the link insts[i] reads a value computed just before it by another link, directly or through an
%% `l.val.bits` of an `l.fix.word` (each definition within three instructions of its use, as the lowering emits
%% chains). Chains spread further apart are still folded when another reason brings the function to the walk.
% -spec xa_air_opt_kb_chain_p(list(), integer(), any()) -> any().
xa_air_opt_kb_chain_p(Insts, I, Args) ->
    X = case (xa_air_v_op_tag(al_car(Args)) =:= var) of
        true -> al_car(Args);
        false -> al_nth(1, Args)
    end,
    D = xa_air_opt_kb_near_ins(Insts, I, X),
    Op = case (D =:= nil orelse D =:= []) of
        true -> "";
        false -> xa_air_opt_kb_op_of(al_cdr(D))
    end,
    D2 = case (Op =:= "l.val.bits") of
        true -> xa_air_opt_kb_near_ins(Insts, al_car(D), al_car(xa_air_inst_args(al_cdr(D))));
        false -> nil
    end,
    D3 = case ((is_list(D2) andalso D2 =/= []) andalso (xa_air_opt_kb_op_of(al_cdr(D2)) =:= "l.fix.word")) of
        true -> xa_air_opt_kb_near_ins(Insts, al_car(D2), al_car(xa_air_inst_args(al_cdr(D2))));
        false -> D
    end,
    case (is_list(D3) andalso D3 =/= []) of
        true ->
            case xa_air_opt_kb_link_shape_p(xa_air_opt_kb_op_of(al_cdr(D3)), xa_air_inst_args(al_cdr(D3))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (xa_air_opt_kb_op_of(al_cdr(D3)) =:= "l.mul")
            end;
        false -> nil
    end.

%% True for `(l.load (type i64) v (i 6))` reading the length word of an `h.const` string with a recorded length.
xa_air_opt_kb_const_len_load_p(Args, Valtbl, Blocks) ->
    case (is_list(Args) andalso Args =/= []) of
        true ->
            case al_pairp(al_cdr(Args)) of
                true ->
                    case al_pairp(al_cdr(al_cdr(Args))) of
                        true ->
                            case (al_nth(2, Args) =:= ['imm-i', 6]) of
                                true ->
                                    begin
                                        D = xa_air_opt_kb_def_of(al_nth(1, Args), Valtbl, Blocks),
                                        ((is_list(D) andalso D =/= []) andalso
                                            (al_car(D) =:= "h.const") andalso
                                            (not al_null(xa_air_opt_kb_attr_int(xa_air_inst_attrs(al_cdr(D)), "slen"))))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Opcodes whose result range can decide a comparison by themselves (masks, shifts, extensions, arithmetic).
xa_air_opt_kb_range_op_p(Opstr) ->
    ((Opstr =:= "l.and") orelse
        (Opstr =:= "l.shr") orelse
        (Opstr =:= "l.sar") orelse
        (Opstr =:= "l.shl") orelse
        (Opstr =:= "l.zext") orelse
        (Opstr =:= "l.add") orelse
        (Opstr =:= "l.sub") orelse
        (Opstr =:= "l.mul") orelse
        (Opstr =:= "l.or") orelse
        (Opstr =:= "l.xor")).

%% Index of the instruction among the k before insts[i] whose single destination is name, or -1.
% -spec xa_air_opt_kb_near_def(list(), integer(), any(), integer()) -> integer().
xa_air_opt_kb_near_def(Insts, I, Name, K) ->
    case ((K =< 0) orelse (I =< 0)) of
        true -> -1;
        false -> case al_truthy(begin
            Ds = xa_air_inst_dsts(al_at(Insts, al_wrap((I - 1)))),
            ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_air_v_dst_name(al_car(Ds)) =:= Name))
        end) of
            true -> al_wrap((I - 1));
            false -> xa_air_opt_kb_near_def(Insts, al_wrap((I - 1)), Name, al_wrap((K - 1)))
        end
    end.

%% Abstract value of operand v at insts[i] from the definitions just before it (each within three instructions of its
%% use, at most depth deep): range ops and the `l.fix.word` / `l.val.bits` re-tags of the lowering, every other input
%% unknown. The scan's cheap view of a value the walk computes at least as precisely.
% -spec xa_air_opt_kb_near_av(list(), integer(), any(), any(), integer()) -> any().
xa_air_opt_kb_near_av(Insts, I, V, Valtbl, Depth) ->
    J = case ((Depth > 0) andalso (xa_air_v_op_tag(V) =:= var)) of
        true -> xa_air_opt_kb_near_def(Insts, I, xa_air_v_op_arg1(V), 3);
        false -> -1
    end,
    D = case (J < 0) of
        true -> nil;
        false -> al_at(Insts, J)
    end,
    Op0 = case (D =:= nil orelse D =:= []) of
        true -> "";
        false -> xa_air_inst_op(D)
    end,
    Op = case is_list(Op0) of
        true -> Op0;
        false -> al_str(Op0)
    end,
    case (not (xa_air_v_op_tag(V) =:= var)) of
        true -> xa_air_opt_kb_opnd(V, #{});
        false -> case (Op =:= "call.rt") of
            true -> xa_air_opt_kb_xfer(Op, xa_air_inst_args(D), #{}, #{}, #{}, Valtbl);
            false -> case ((D =:= nil orelse D =:= []) orelse
                (not (al_truthy(xa_air_opt_kb_range_op_p(Op)) orelse
                    (Op =:= "l.fix.word") orelse
                    (Op =:= "l.val.bits")))) of
                true -> nil;
                false -> Args = xa_air_inst_args(D),
                xa_air_opt_kb_xfer(
                    Op,
                    Args,
                    xa_air_opt_kb_near_args(Insts, J, Args, Valtbl, al_wrap((Depth - 1)), #{}),
                    #{},
                    #{},
                    Valtbl
                )
            end
        end
    end.

%% av-m holding the near abstract value (xa-air-opt-kb-near-av) at insts[j] of every SSA operand among args.
% -spec xa_air_opt_kb_near_args(list(), integer(), any(), any(), integer(), any()) -> any().
xa_air_opt_kb_near_args(Insts, J, Args, Valtbl, Depth, AvM) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> AvM;
        false -> case (xa_air_v_op_tag(al_car(Args)) =:= var) of
            true -> Av = xa_air_opt_kb_near_av(Insts, J, al_car(Args), Valtbl, Depth),
            xa_air_opt_kb_near_args(
                Insts,
                J,
                al_cdr(Args),
                Valtbl,
                Depth,
                case (Av =:= nil orelse Av =:= []) of
                    true -> AvM;
                    false -> al_put(AvM, xa_air_v_op_arg1(al_car(Args)), Av)
                end
            );
            false -> xa_air_opt_kb_near_args(Insts, J, al_cdr(Args), Valtbl, Depth, AvM)
        end
    end.

%% True when operand v of insts[i] is a tag extraction `(l.and w (i m))` with 0 <= m <= 7 computed just before it:
%% its test depends on w's tag bits, which the cheap scan never knows, so no abstract value is built for it.
% -spec xa_air_opt_kb_tag_test_p(list(), integer(), any()) -> any().
xa_air_opt_kb_tag_test_p(Insts, I, V) ->
    D = xa_air_opt_kb_near_ins(Insts, I, V),
    Args = case (D =:= nil orelse D =:= []) of
        true -> nil;
        false -> xa_air_inst_args(al_cdr(D))
    end,
    B = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
        true -> al_nth(1, Args);
        false -> nil
    end,
    ((is_list(D) andalso D =/= []) andalso
        (xa_air_opt_kb_op_of(al_cdr(D)) =:= "l.and") andalso
        (xa_air_v_op_tag(B) =:= 'imm-i') andalso
        is_number(xa_air_v_op_arg1(B)) andalso
        (not is_float(xa_air_v_op_arg1(B))) andalso
        (xa_air_v_op_arg1(B) >= 0) andalso
        (xa_air_v_op_arg1(B) =< 7)).

%% Single-step abstract value of SSA operand v from its global defining instruction in valtbl/blocks (used when the
%% local near-def window misses a cross-block definition such as a masked slice index checked in a later block).
xa_air_opt_kb_def_av(V, Valtbl, Blocks) ->
    D = xa_air_opt_kb_def_of(V, Valtbl, Blocks),
    case (D =:= nil orelse D =:= []) of
        true -> nil;
        false ->
            Op = al_car(D),
            Args = xa_air_inst_args(al_cdr(D)),
            case ((Op =:= "l.and") orelse
                (Op =:= "l.shr") orelse
                (Op =:= "l.sar") orelse
                (Op =:= "l.shl") orelse
                (Op =:= "l.mul") orelse
                (Op =:= "l.zext") orelse
                (Op =:= "l.sext") orelse
                (Op =:= "call.rt")) of
                true -> xa_air_opt_kb_xfer(Op, Args, #{}, #{}, #{}, Valtbl);
                false -> nil
            end
    end.

%% True for an integer comparison insts[i] against an immediate that the near abstract value of its other operand
%% (a mask, shift, extension or arithmetic result computed just before it, or its cross-block defining instruction)
%% already decides, so the walk will fold it.
% -spec xa_air_opt_kb_cmp_decided_p(any(), list(), integer(), any(), any()) -> any().
xa_air_opt_kb_cmp_decided_p(Opstr, Insts, I, Valtbl, Blocks) ->
    Args = xa_air_inst_args(al_at(Insts, I)),
    case (is_list(Args) andalso Args =/= []) of
        true ->
            case al_pairp(al_cdr(Args)) of
                true ->
                    begin
                        A = al_car(Args),
                        B = al_nth(1, Args),
                        ImmB = (xa_air_v_op_tag(B) =:= 'imm-i'),
                        V = case al_truthy(ImmB) of
                            true -> A;
                            false -> case (xa_air_v_op_tag(A) =:= 'imm-i') of
                                true -> B;
                                false -> nil
                            end
                        end,
                        Av0 = case ((V =:= nil orelse V =:= []) orelse al_truthy(xa_air_opt_kb_tag_test_p(Insts, I, V))) of
                            true -> nil;
                            false -> xa_air_opt_kb_near_av(Insts, I, V, Valtbl, 6)
                        end,
                        Av = case ((not (Av0 =:= nil orelse Av0 =:= [])) orelse (V =:= nil orelse V =:= [])) of
                            true -> Av0;
                            false -> xa_air_opt_kb_def_av(V, Valtbl, Blocks)
                        end,
                        K = case (Av =:= nil orelse Av =:= []) of
                            true -> nil;
                            false ->
                                xa_air_opt_kb_opnd(
                                    case al_truthy(ImmB) of
                                        true -> B;
                                        false -> A
                                    end,
                                    #{}
                                )
                        end,
                        ((not (Av =:= nil orelse Av =:= [])) andalso
                            (not al_null(case al_truthy(ImmB) of
                                true -> xa_air_opt_kb_cmp(Opstr, Av, K);
                                false -> xa_air_opt_kb_cmp(Opstr, K, Av)
                            end)))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True for the integer comparison opcodes xa-air-opt-kb-cmp decides (c2 is the opcode's third character).
% -spec xa_air_opt_kb_cmp_op_p(any(), integer()) -> any().
xa_air_opt_kb_cmp_op_p(Opstr, C2) ->
    ((al_len(Opstr) =< 5) andalso
        (al_at(Opstr, 0) =:= 108) andalso
        ((C2 =:= 108) orelse (C2 =:= 103) orelse (C2 =:= 101) orelse (C2 =:= 110) orelse (C2 =:= 117)) andalso
        ((Opstr =:= "l.lt") orelse
            (Opstr =:= "l.le") orelse
            (Opstr =:= "l.gt") orelse
            (Opstr =:= "l.ge") orelse
            (Opstr =:= "l.eq") orelse
            (Opstr =:= "l.ne") orelse
            (Opstr =:= "l.ult") orelse
            (Opstr =:= "l.ule") orelse
            (Opstr =:= "l.ugt") orelse
            (Opstr =:= "l.uge"))).

%% Scan of insts[i..n) accumulating flag bits: 1 for a reason to analyze (the length load of a constant string, so a
%% bounds check may fold; a link fed by another link, so a chain may fold; or a comparison its operands' local values
%% decide), 2 for an `h.case` or `h.catch.enter`, whose targets the RPO must follow.
% -spec xa_air_opt_kb_scan_insts(list(), integer(), integer(), any(), any(), integer()) -> integer().
xa_air_opt_kb_scan_insts(Insts, I, N, Valtbl, Blocks, Flags) ->
    case (I >= N) of
        true -> Flags;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_inst_op(Ins),
            Opstr = case is_list(Op) of
                true -> Op;
                false -> al_str(Op)
            end,
            C2 = case (al_len(Opstr) >= 4) of
                true -> al_at(Opstr, 2);
                false -> 0
            end,
            case ((C2 =:= 99) andalso
                (((al_len(Opstr) =:= 6) andalso (Opstr =:= "h.case")) orelse (Opstr =:= "h.catch.enter"))) of
                true -> xa_air_opt_kb_scan_insts(Insts, al_wrap((I + 1)), N, Valtbl, Blocks, (Flags bor 2));
                false -> case (((Flags band 1) =:= 0) andalso
                    (((C2 =:= 108) andalso
                            (Opstr =:= "l.load") andalso
                            al_truthy(xa_air_opt_kb_const_len_load_p(xa_air_inst_args(Ins), Valtbl, Blocks))) orelse
                        (((C2 =:= 97) orelse (C2 =:= 115)) andalso
                            al_truthy(xa_air_opt_kb_link_shape_p(Opstr, xa_air_inst_args(Ins))) andalso
                            al_truthy(xa_air_opt_kb_chain_p(Insts, I, xa_air_inst_args(Ins)))) orelse
                        al_truthy(xa_air_opt_r2_kb_mul_trig_p(Opstr, C2, Ins, Valtbl, Blocks)) orelse
                        (al_truthy(xa_air_opt_kb_cmp_op_p(Opstr, C2)) andalso
                            al_truthy(xa_air_opt_kb_cmp_decided_p(Opstr, Insts, I, Valtbl, Blocks))))) of
                    true -> xa_air_opt_kb_scan_insts(Insts, al_wrap((I + 1)), N, Valtbl, Blocks, (Flags bor 1));
                    false -> xa_air_opt_kb_scan_insts(Insts, al_wrap((I + 1)), N, Valtbl, Blocks, Flags)
                end
            end
    end.

%% xa-air-opt-kb-scan-insts over blocks[b..nb).
% -spec xa_air_opt_kb_scan(list(), integer(), integer(), any(), integer()) -> integer().
xa_air_opt_kb_scan(Blocks, B, Nb, Valtbl, Flags) ->
    case (B >= Nb) of
        true -> Flags;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_opt_kb_scan(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Valtbl,
                xa_air_opt_kb_scan_insts(Insts, 0, al_len(Insts), Valtbl, Blocks, Flags)
            )
    end.

%% Counts uses and rewrites the live blocks of a walked function (wr = (av-m fold-m live-m cand)); returns the rebuilt
%% function, or fn itself when nothing changes. When a branch folded, the blocks it orphaned are pruned at once
%% (xa-air-opt-l-cfg-dce), so the result passes the AIR verifier with no catch handler left untargeted.
xa_air_opt_kb_apply(Fn, Blocks, Blkidx, Valtbl, Rpo, Wr) ->
    LiveM = al_nth(2, Wr),
    FoldM = al_nth(1, Wr),
    U0 = xa_air_opt_kb_count(Rpo, Blocks, LiveM, FoldM, #{}),
    Uses = xa_air_opt_kb_sweep(lists:reverse(Rpo), Blocks, LiveM, FoldM, U0),
    Rw = xa_air_opt_kb_rw_blks(Rpo, Blocks, LiveM, [al_car(Wr), FoldM, Uses, Blocks, Valtbl], 0, #{}, nil),
    case (al_len(al_car(Rw)) =:= 0) of
        true -> Fn;
        false -> case al_truthy(al_nth(2, Rw)) of
            true -> xa_air_opt_l_cfg_dce(
                xa_air_opt_rebuild_fn_bi(
                    Fn,
                    xa_air_opt_h_merge_blks(Blocks, 0, al_len(Blocks), al_car(Rw), nil),
                    Blkidx
                )
            );
            false -> xa_air_opt_rebuild_fn_bi(
                Fn,
                xa_air_opt_h_merge_blks(Blocks, 0, al_len(Blocks), al_car(Rw), nil),
                Blkidx
            )
        end
    end.

%% AIR-L known-bits pass over one function (see the module header): folds the comparisons, constants and and/shift
%% chains its analysis decides and returns the rebuilt function, or fn itself when nothing changes. Functions with
%% neither a constant string nor a link chain are skipped, and the rewrite phase runs only when the walk saw a
%% candidate.
xa_air_opt_kb_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Valtbl = xa_air_fn_valtbl(Fn),
    Flags = case (Nb =:= 0) of
        true -> 0;
        false -> xa_air_opt_kb_scan(Blocks, 0, Nb, Valtbl, 0)
    end,
    case ((Flags band 1) =:= 0) of
        true -> Fn;
        false ->
            Blkidx = xa_air_fn_blkidx(Fn),
            Rr = xa_air_opt_blks_rpo_opt(
                Blocks,
                Blkidx,
                case ((Flags band 2) =:= 2) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xa_air_opt_has_handler_p(Blocks, 0, Nb)
                end
            ),
            Rpo = al_car(Rr),
            Rn = al_cdr(Rr),
            BackM = xa_air_opt_kb_back(Rpo, Blocks, Rn, Blkidx, #{}),
            SpecM = case ((Flags band 2) =:= 2) of
                true -> xa_air_opt_kb_spec_scan(Rpo, Blocks, Blkidx, #{});
                false -> #{}
            end,
            Wr = xa_air_opt_kb_walk(Rpo, Blocks, Blkidx, Rn, Valtbl, #{}, #{}, #{}, SpecM, #{}, BackM, #{}, nil),
            case al_null(al_nth(3, Wr)) of
                true -> Fn;
                false -> xa_air_opt_kb_apply(Fn, Blocks, Blkidx, Valtbl, Rpo, Wr)
            end
    end.

%% Self-test assertion: nil on pass, the check name on failure.
xa_air_opt_kb_st_check(Ok, Name) ->
    case al_truthy(Ok) of
        true -> nil;
        false -> Name
    end.

%% Concrete AIR-L result of `op` ('and 'shl 'sar 'shr) with immediate k on word x, computed directly from the
%% definitions (mod 2^64 product, floor quotients, bitwise AND) as the reference for the abstract transfers.
xa_air_opt_kb_st_conc(Op, K, X) ->
    case (Op =:= 'and') of
        true -> xa_air_opt_kb_and(X, xa_air_opt_kb_wrap(K));
        false -> case (Op =:= shl) of
            true -> xa_air_opt_kb_wrap((X * xa_air_opt_kb_pow2(al_mod(K, 64))));
            false -> case (Op =:= sar) of
                true -> al_div(X, xa_air_opt_kb_pow2(al_mod(K, 64)));
                false -> al_div(xa_air_opt_kb_u64(X), xa_air_opt_kb_pow2(al_mod(K, 64)))
            end
        end
    end.

%% Abstract transfer of `op` with immediate k over abstract value f (a bitfield).
xa_air_opt_kb_st_abs(Op, K, F) ->
    case (Op =:= 'and') of
        true -> xa_air_opt_kb_and_c(F, xa_air_opt_kb_wrap(K));
        false -> case (Op =:= shl) of
            true -> xa_air_opt_kb_shl_c(F, xa_air_opt_kb_shcount(K));
            false -> case (Op =:= sar) of
                true -> xa_air_opt_kb_sar_c(F, xa_air_opt_kb_shcount(K));
                false -> xa_air_opt_kb_shr_c(F, xa_air_opt_kb_shcount(K))
            end
        end
    end.

%% Folds a chain of (op . k) steps over the concrete word x and over its abstract value av; returns
%% (concrete . abstract), the abstract side nil once it is unknown (nil, or self-sourced: the result is checked by
%% mask and bounds only).
xa_air_opt_kb_st_run(Steps, X, Av) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> al_cons(X, Av);
        false ->
            St = al_car(Steps),
            Cx = xa_air_opt_kb_st_conc(al_car(St), al_cdr(St), X),
            F = case (Av =:= nil orelse Av =:= []) of
                true -> nil;
                false -> case al_null(al_car(Av)) of
                    true -> xa_air_opt_kb_bf("self", Av);
                    false -> Av
                end
            end,
            Ax = case (F =:= nil orelse F =:= []) of
                true -> nil;
                false -> xa_air_opt_kb_st_abs(al_car(St), al_cdr(St), F)
            end,
            xa_air_opt_kb_st_run(
                al_cdr(Steps),
                Cx,
                case ((is_list(Ax) andalso Ax =/= []) andalso (al_car(Ax) =:= "self")) of
                    true -> al_cons(nil, al_cdr(Ax));
                    false -> Ax
                end
            )
    end.

%% True when concrete word v is a member of abstract value av for source word x (named "x"): inside the bounds, no
%% bit outside the mask, and equal to the canonical shift-and-mask of x for a source "x" (or to the constant).
xa_air_opt_kb_st_member_p(V, Av, X) ->
    Lo = xa_air_opt_kb_lo(Av),
    Hi = xa_air_opt_kb_hi(Av),
    Src = xa_air_opt_kb_src(Av),
    S = xa_air_opt_kb_s(Av),
    M = xa_air_opt_kb_m(Av),
    case ((Lo =:= nil orelse Lo =:= []) orelse (V >= Lo)) of
        true ->
            case ((Hi =:= nil orelse Hi =:= []) orelse (V =< Hi)) of
                true ->
                    case al_truthy(xa_air_opt_kb_sub_p(V, M)) of
                        true ->
                            case (Src =:= k) of
                                true -> (V == M);
                                false -> case (Src =:= "x") of
                                    true -> (V == xa_air_opt_kb_and(
    case (S >= 0) of
        true -> xa_air_opt_kb_sar(X, S);
        false -> xa_air_opt_kb_shl(X, al_wrap((0 - S)))
    end,
    M
));
                                    false -> true
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Checks every chain over every word of xs against its abstract fold (see xa-air-opt-kb-st-xs); returns the
%% accumulated failing check names.
xa_air_opt_kb_st_chains(Chains, Xs, Ranged, Acc) ->
    case (Chains =:= nil orelse Chains =:= []) of
        true -> Acc;
        false ->
            xa_air_opt_kb_st_chains(
                al_cdr(Chains),
                Xs,
                Ranged,
                xa_air_opt_kb_st_xs(al_car(Chains), Xs, Ranged, Acc)
            )
    end.

%% Checks one chain over the words xs (when ranged, the start value also bounds x to [0, 4095]).
xa_air_opt_kb_st_xs(Chain, Xs, Ranged, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            X = al_car(Xs),
            Use = ((not al_truthy(Ranged)) orelse ((X >= 0) andalso (X =< 4095))),
            Av0 = case al_truthy(Ranged) of
                true -> ["x", 0, 4095, 0, 4095];
                false -> ["x", 0, -1, nil, nil]
            end,
            R = case al_truthy(Use) of
                true -> xa_air_opt_kb_st_run(Chain, X, Av0);
                false -> nil
            end,
            Ok = case (not al_truthy(Use)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_null(al_cdr(R)) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xa_air_opt_kb_st_member_p(al_car(R), al_cdr(R), X)
                    end
            end,
            xa_air_opt_kb_st_xs(
                Chain,
                al_cdr(Xs),
                Ranged,
                case al_truthy(Ok) of
                    true -> Acc;
                    false -> al_cons(("kb-transfer " ++ format_sexp(Chain) ++ " x=" ++ al_str(X)), Acc)
                end
            )
    end.

%% Chains of and/shift steps (constant masks and counts, counts reduced mod 64) used by the transfer self-test.
xa_air_opt_kb_st_chain_list() ->
    [
        [
            al_cons('and', 32760),
            al_cons(sar, 3),
            al_cons(sar, 6),
            al_cons(shl, 3),
            al_cons('and', 120),
            al_cons(sar, 3)
        ],
        [al_cons(sar, 3), al_cons(sar, 12), al_cons(shl, 3), al_cons('and', 504)],
        [al_cons('and', 2040), al_cons(shl, 4), al_cons(shl, 1), al_cons(sar, 3)],
        [al_cons(shl, 61), al_cons(sar, 61)],
        [al_cons(shl, 60), al_cons(sar, 63)],
        [al_cons(shl, 3), al_cons(sar, 3)],
        [al_cons(sar, 3), al_cons(shl, 3)],
        [al_cons('and', -8), al_cons(sar, 3), al_cons(shl, 64)],
        [al_cons(shr, 1), al_cons(sar, 62)],
        [al_cons(sar, 63), al_cons(shr, 60), al_cons('and', 15)],
        [al_cons('and', -9223372036854775808), al_cons(sar, 59), al_cons(shl, 2)],
        [al_cons(shl, 32), al_cons(sar, 32), al_cons('and', 4294967295)],
        [al_cons(shr, 4), al_cons(shl, 8), al_cons(sar, 2), al_cons(shr, 1)],
        [al_cons('and', 1152921504606846975), al_cons(shl, 3), al_cons(sar, 1)],
        [al_cons(sar, 127), al_cons(shl, -1), al_cons(shr, 65)],
        [al_cons('and', 255), al_cons(shl, 56), al_cons(sar, 56)],
        [al_cons('and', 4095), al_cons(shr, 5), al_cons(shl, 58), al_cons(sar, 60)]
    ].

%% Words, including sign and fixnum boundaries, fed to every self-test chain.
xa_air_opt_kb_st_words() ->
    [
        0,
        1,
        -1,
        7,
        8,
        -8,
        9,
        255,
        256,
        4095,
        4096,
        -4096,
        2147483647,
        -2147483648,
        576460752303423488,
        1152921504606846975,
        -1152921504606846976,
        4611686018427387904,
        -9223372036854775808,
        9223372036854775807,
        81985529216486895,
        -81985529216486895,
        3000,
        1234
    ].

%% AIR-L fixtures: a masked read of a 16-byte constant table (folds), the same read able to reach the length
%% (stays), a tagged `(fxshr (fxand x 4095) 6)` chain (two instructions), and a raw `(x << 61) >>a 61` sign
%% extension (no exact form, left unchanged).
xa_air_opt_kb_st_src() ->
    ("(air-module kb_st (data kbs string \"0123456789abcdef\")\n" ++ "  (func kb_bce ((x val (fix))) -> (val)\n" ++ "    (attrs (effects read write alloc move hp trap div))\n" ++ "    (block entry ((x val (fix)))\n" ++ "      (= (s val) (h.const (data kbs)) (facts (kind string)) (attr slen 16))\n" ++ "      (= (w i64) (l.val.bits x))\n" ++ "      (= (m i64) (l.and w (i 120)))\n" ++ "      (= (mv val) (l.fix.word m) (attr tag0 t))\n" ++ "      (= (i i64) (l.sar m (i 3)))\n" ++ "      (= (n i64) (l.load (type i64) s (i 6)))\n" ++ "      (= (c b1) (l.ult i n))\n" ++ "      (br c ok slow))\n" ++ "    (block ok ()\n" ++ "      (= (b i8) (l.loadx (type i8) s i (i 1) (i 14)))\n" ++ "      (= (z i64) (l.zext (type i64) b))\n" ++ "      (= (t3 i64) (l.shl z (i 3)))\n" ++ "      (= (r val) (l.fix.word t3) (attr tag0 t))\n" ++ "      (jump done r))\n" ++ "    (block slow ()\n" ++ "      (attrs cold)\n" ++ "      (= (q val) (call.rt (sym rt_b_char_code_at) s mv))\n" ++ "      (jump done q))\n" ++ "    (block done ((v val))\n" ++ "      (ret v)))\n" ++ xa_air_opt_kb_st_src2()).

%% Second half of the fixture module: the reachable-length read, the tagged chain and the raw sign extension.
xa_air_opt_kb_st_src2() ->
    ("  (func kb_edge ((x val (fix))) -> (val)\n" ++ "    (attrs (effects read write alloc move hp trap div))\n" ++ "    (block entry ((x val (fix)))\n" ++ "      (= (s val) (h.const (data kbs)) (facts (kind string)) (attr slen 16))\n" ++ "      (= (w i64) (l.val.bits x))\n" ++ "      (= (m i64) (l.and w (i 128)))\n" ++ "      (= (mv val) (l.fix.word m) (attr tag0 t))\n" ++ "      (= (i i64) (l.sar m (i 3)))\n" ++ "      (= (n i64) (l.load (type i64) s (i 6)))\n" ++ "      (= (c b1) (l.ult i n))\n" ++ "      (br c ok slow))\n" ++ "    (block ok ()\n" ++ "      (= (b i8) (l.loadx (type i8) s i (i 1) (i 14)))\n" ++ "      (= (z i64) (l.zext (type i64) b))\n" ++ "      (= (t3 i64) (l.shl z (i 3)))\n" ++ "      (= (r val) (l.fix.word t3) (attr tag0 t))\n" ++ "      (jump done r))\n" ++ "    (block slow ()\n" ++ "      (attrs cold)\n" ++ "      (= (q val) (call.rt (sym rt_b_char_code_at) s mv))\n" ++ "      (jump done q))\n" ++ "    (block done ((v val))\n" ++ "      (ret v)))\n" ++ "  (func kb_chain ((x val (fix))) -> (val)\n" ++ "    (block entry ((x val (fix)))\n" ++ "      (= (w i64) (l.val.bits x))\n" ++ "      (= (a i64) (l.and w (i 32760)))\n" ++ "      (= (u i64) (l.sar a (i 3)))\n" ++ "      (= (s6 i64) (l.sar u (i 6)))\n" ++ "      (= (t3 i64) (l.shl s6 (i 3)))\n" ++ "      (= (r val) (l.fix.word t3) (attr tag0 t))\n" ++ "      (ret r)))\n" ++ "  (func kb_sext ((x i64)) -> (i64)\n" ++ "    (block entry ((x i64))\n" ++ "      (= (h i64) (l.shl x (i 61)))\n" ++ "      (= (g i64) (l.sar h (i 61)))\n" ++ "      (= (k i64) (l.and g (i 255)))\n" ++ "      (ret k)))\n" ++ xa_air_opt_kb_st_src3()).

%% Review fixtures: joins of different masks of one source (a select and a block parameter), a block whose only live
%% entry is a back edge, an `h.case` target ahead of its `h.case`, a folded branch whose dead arm still reaches a
%% join, and a right shift feeding an untagged `l.fix.word`.
xa_air_opt_kb_st_src3() ->
    ("  (func kb_sel ((x i64) (cond b1)) -> (i64)\n" ++ "    (block entry ((x i64) (cond b1))\n" ++ "      (= (a i64) (l.and x (i 15)))\n" ++ "      (= (b i64) (l.and x (i 240)))\n" ++ "      (= (p i64) (l.select cond a b))\n" ++ "      (= (s1 i64) (l.sar p (i 2)))\n" ++ "      (= (s2 i64) (l.sar s1 (i 2)))\n" ++ "      (= (r i64) (l.and s2 (i 15)))\n" ++ "      (ret r)))\n" ++ "  (func kb_join ((x i64) (cond b1)) -> (i64)\n" ++ "    (block entry ((x i64) (cond b1))\n" ++ "      (br cond lt rt))\n" ++ "    (block lt ()\n" ++ "      (= (a i64) (l.and x (i 15)))\n" ++ "      (jump jn a))\n" ++ "    (block rt ()\n" ++ "      (= (b i64) (l.and x (i 240)))\n" ++ "      (jump jn b))\n" ++ "    (block jn ((p i64))\n" ++ "      (= (s1 i64) (l.sar p (i 2)))\n" ++ "      (= (s2 i64) (l.sar s1 (i 2)))\n" ++ "      (= (r i64) (l.and s2 (i 15)))\n" ++ "      (ret r)))\n" ++ "  (func kb_irr ((x i64) (flag b1) (flag2 b1)) -> (i64)\n" ++ "    (attrs (effects div))\n" ++ "    (block entry ((x i64) (flag b1) (flag2 b1))\n" ++ "      (= (m i64) (l.and x (i 15)))\n" ++ "      (= (c b1) (l.gt m (i 15)))\n" ++ "      (br c (bb1 (i 0)) bb2))\n" ++ "    (block bb1 ((v i64))\n" ++ "      (br flag2 bb2 (join v)))\n" ++ "    (block bb2 ()\n" ++ "      (br flag (join (i 0)) (bb1 (i 999))))\n" ++ "    (block join ((p i64))\n" ++ "      (= (is0 b1) (l.eq p (i 0)))\n" ++ "      (= (res i64) (l.select is0 (i 111) (i 222)))\n" ++ "      (ret res)))\n" ++ xa_air_opt_kb_st_src4()).

%% Remaining review fixtures, then the 105-link chain whose mask leaves the fixnum range and the module end.
xa_air_opt_kb_st_src4() ->
    ("  (func kb_hcase ((x i64) (y val) (flag b1)) -> (i64)\n" ++ "    (attrs (effects trap div))\n" ++ "    (block entry ((x i64) (y val) (flag b1))\n" ++ "      (= (m i64) (l.and x (i 15)))\n" ++ "      (= (c b1) (l.gt m (i 15)))\n" ++ "      (br c dead_b (arm_blk (i 0))))\n" ++ "    (block dead_b ()\n" ++ "      (ret (i 0)))\n" ++ "    (block arm_blk ((v i64))\n" ++ "      (= (is0 b1) (l.eq v (i 0)))\n" ++ "      (= (res i64) (l.select is0 (i 111) (i 222)))\n" ++ "      (br flag case_blk (done res)))\n" ++ "    (block case_blk ()\n" ++ "      (= (rc val) (h.case y ((1 (arm_blk (i 999)))) (default (arm_blk (i 888)))))\n" ++ "      (ret (i 777)))\n" ++ "    (block done ((rv i64))\n" ++ "      (ret rv)))\n" ++ "  (func kb_dom ((x i64) (flag b1)) -> (i64)\n" ++ "    (block entry ((x i64) (flag b1))\n" ++ "      (= (m i64) (l.and x (i 15)))\n" ++ "      (= (c b1) (l.gt m (i 15)))\n" ++ "      (br flag s1 s2))\n" ++ "    (block s1 ()\n" ++ "      (= (u1 i64) (l.add x (i 3)))\n" ++ "      (jump mid u1))\n" ++ "    (block s2 ()\n" ++ "      (= (u2 i64) (l.add x (i 5)))\n" ++ "      (jump mid u2))\n" ++ "    (block mid ((u i64))\n" ++ "      (br c dead_arm live_arm))\n" ++ "    (block dead_arm ()\n" ++ "      (jump join u))\n" ++ "    (block live_arm ()\n" ++ "      (= (loc i64) (l.add u (i 1)))\n" ++ "      (= (a i64) (l.and loc (i 255)))\n" ++ "      (jump join a))\n" ++ "    (block join ((p i64))\n" ++ "      (= (q1 i64) (l.sar p (i 1)))\n" ++ "      (= (q2 i64) (l.sar q1 (i 1)))\n" ++ "      (= (r i64) (l.shl q2 (i 1)))\n" ++ "      (ret r)))\n" ++ "  (func kb_fixw ((x i64)) -> (val)\n" ++ "    (block entry ((x i64))\n" ++ "      (= (s1 i64) (l.shl x (i 6)))\n" ++ "      (= (s2 i64) (l.sar s1 (i 3)))\n" ++ "      (= (v val) (l.fix.word s2))\n" ++ "      (ret v)))\n" ++ "  (func kb_long ((x i64)) -> (i64)\n" ++ "    (block entry ((x i64))\n" ++ "      (= (a0 i64) (l.and x (i -9223372036854775808)))\n" ++ xa_air_opt_kb_st_long_links(1, 105, "") ++ "      (ret a104)))\n" ++ ")\n").

%% Text of the chain links a<i>..a<n-1>, each masking its predecessor by -2^63, appended to acc.
% -spec xa_air_opt_kb_st_long_links(integer(), integer(), any()) -> any().
xa_air_opt_kb_st_long_links(I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_opt_kb_st_long_links(
                al_wrap((I + 1)),
                N,
                (Acc ++ "      (= (a" ++ al_str(I) ++ " i64) (l.and a" ++ al_str(al_wrap((I - 1))) ++ " (i -9223372036854775808)))\n")
            )
    end.

%% Number of instructions with opcode op in a function's blocks b..nb-1.
% -spec xa_air_opt_kb_st_count_op(any(), integer(), integer(), any(), integer()) -> integer().
xa_air_opt_kb_st_count_op(Blocks, B, Nb, Op, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_opt_kb_st_count_op(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Op,
                al_wrap((Acc + xa_air_opt_kb_st_count_insts(Insts, 0, al_len(Insts), Op, 0)))
            )
    end.

%% Number of instructions with opcode op in insts[i..n).
% -spec xa_air_opt_kb_st_count_insts(list(), integer(), integer(), any(), integer()) -> integer().
xa_air_opt_kb_st_count_insts(Insts, I, N, Op, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_opt_kb_st_count_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Op,
                case (al_str(xa_air_inst_op(al_at(Insts, I))) =:= Op) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% Number of `op` instructions in function fname of module m (-1 when it is missing).
% -spec xa_air_opt_kb_st_ops(any(), any(), any()) -> integer().
xa_air_opt_kb_st_ops(M, Fname, Op) ->
    Fn = xa_air_opt_licm_st_find_fn(M, Fname),
    case (Fn =:= nil orelse Fn =:= []) of
        true -> -1;
        false ->
            Bs = xa_air_fn_blocks(Fn),
            xa_air_opt_kb_st_count_op(Bs, 0, al_len(Bs), Op, 0)
    end.

%% Module m with xa-air-opt-kb-fn applied to every function, as the first AIR-L pass leaves it.
xa_air_opt_kb_st_kb_mod(M) ->
    xa_air_mk_mod(
        xa_air_mod_name(M),
        xa_air_mod_data(M),
        xa_air_opt_kb_st_kb_fns(xa_air_mod_funcs(M), nil),
        xa_air_mod_attrs(M)
    ).

%% xa-air-opt-kb-fn over a function list.
xa_air_opt_kb_st_kb_fns(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_kb_st_kb_fns(al_cdr(Fns), al_cons(xa_air_opt_kb_fn(al_car(Fns)), Acc))
    end.

%% Defining instruction of SSA value dn in function fname of module m, or nil.
xa_air_opt_kb_st_def(M, Fname, Dn) ->
    Fn = xa_air_opt_licm_st_find_fn(M, Fname),
    case (Fn =:= nil orelse Fn =:= []) of
        true -> nil;
        false -> xa_air_opt_l_kgf_def(Dn, xa_air_fn_valtbl(Fn), xa_air_fn_blocks(Fn))
    end.

%% True when the instruction defining dn in function fname reads only immediates (a comparison folded to a constant).
xa_air_opt_kb_st_folded_p(M, Fname, Dn) ->
    Ins = xa_air_opt_kb_st_def(M, Fname, Dn),
    Args = case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_inst_args(Ins)
    end,
    ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        (not (xa_air_v_op_tag(al_car(Args)) =:= var)) andalso
        (not (xa_air_v_op_tag(al_nth(1, Args)) =:= var))).

%% True when an instruction of the block named bname in function fname reads SSA value vname.
xa_air_opt_kb_st_blk_reads_p(M, Fname, Bname, Vname) ->
    Fn = xa_air_opt_licm_st_find_fn(M, Fname),
    case (not (Fn =:= nil orelse Fn =:= [])) of
        true ->
            xa_air_opt_kb_st_blks_read_p(xa_air_fn_blocks(Fn), 0, Bname, Vname);
        false -> nil
    end.

%% xa-air-opt-kb-st-blk-reads-p over blocks[b..].
% -spec xa_air_opt_kb_st_blks_read_p(list(), integer(), any(), any()) -> any().
xa_air_opt_kb_st_blks_read_p(Blocks, B, Bname, Vname) ->
    case (B >= al_len(Blocks)) of
        true -> nil;
        false -> case (xa_air_blk_name(al_at(Blocks, B)) =:= Bname) of
            true -> xa_air_opt_kb_st_insts_read_p(xa_air_blk_insts(al_at(Blocks, B)), 0, Vname);
            false -> xa_air_opt_kb_st_blks_read_p(Blocks, al_wrap((B + 1)), Bname, Vname)
        end
    end.

%% True when some instruction of insts[i..] has the operand `(var vname)`.
% -spec xa_air_opt_kb_st_insts_read_p(list(), integer(), any()) -> any().
xa_air_opt_kb_st_insts_read_p(Insts, I, Vname) ->
    case (I >= al_len(Insts)) of
        true -> nil;
        false -> case al_truthy(xa_air_opt_kb_st_has_var_p(xa_air_inst_args(al_at(Insts, I)), Vname)) of
            true -> true;
            false -> xa_air_opt_kb_st_insts_read_p(Insts, al_wrap((I + 1)), Vname)
        end
    end.

%% True when the operand list args holds `(var vname)`.
xa_air_opt_kb_st_has_var_p(Args, Vname) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(al_car(Args)) =:= var) andalso (xa_air_v_op_arg1(al_car(Args)) =:= Vname)) of
            true -> true;
            false -> xa_air_opt_kb_st_has_var_p(al_cdr(Args), Vname)
        end
    end.

%% Checks from the soundness review on the fixture module m0, its kb-only rewrite mk and its full AIR-L
%% optimization m: joins of different masks keep their select or branch, back-edge and `h.case` targets are not
%% folded, the kb-only module verifies (SSA dominance, no orphaned handler), no `tag0` is invented, an out-of-range
%% mask is never emitted, and tagged plans keep an R1 fixnum witness.
xa_air_opt_kb_st_review_checks(M0, Mk, M) ->
    Long0 = xa_air_opt_licm_st_find_fn(M0, "kb_long"),
    Fw = xa_air_opt_kb_st_def(Mk, "kb_fixw", "v"),
    Am = al_put(#{}, "w", [nil, 0, -8, nil, nil]),
    Am6 = al_put(#{}, "w", [nil, 0, -512, nil, nil]),
    [
        xa_air_opt_kb_st_check((not al_null(al_car(xa_air_verify_mod(Mk)))), "kb-verify-after-kb"),
        xa_air_opt_kb_st_check((xa_air_opt_kb_st_ops(M, "kb_sel", "l.select") >= 1), "kb-select-join-kept"),
        xa_air_opt_kb_st_check(
            (not al_truthy(xa_air_opt_kb_st_blk_reads_p(Mk, "kb_join", "jn", "x"))),
            "kb-param-join-kept"
        ),
        xa_air_opt_kb_st_check(
            (not al_truthy(xa_air_opt_kb_st_folded_p(Mk, "kb_irr", "is0"))),
            "kb-back-edge-target-live"
        ),
        xa_air_opt_kb_st_check(
            (not al_truthy(xa_air_opt_kb_st_folded_p(Mk, "kb_hcase", "is0"))),
            "kb-hcase-target-prescan"
        ),
        xa_air_opt_kb_st_check(
            ((not (Fw =:= nil orelse Fw =:= [])) andalso
                (not al_truthy(xa_air_opt_tags_has_p(xa_air_inst_attrs(Fw), "tag0")))),
            "kb-no-invented-tag0"
        ),
        xa_air_opt_kb_st_check(
            ((not (Long0 =:= nil orelse Long0 =:= [])) andalso (xa_air_opt_kb_fn(Long0) =:= Long0)),
            "kb-no-nonfixnum-mask"
        ),
        xa_air_opt_kb_st_check(
            (al_nth(1, xa_air_opt_kb_plan(["w", 3, -64, nil, nil], Am6, nil)) =:= 'sar-and'),
            "kb-tagged-sar-keeps-mask"
        ),
        xa_air_opt_kb_st_check(
            (al_nth(1, xa_air_opt_kb_plan(["w", -2, -32, nil, nil], Am, nil)) =:= 'shl-and'),
            "kb-tagged-short-shl-keeps-mask"
        ),
        xa_air_opt_kb_st_check(
            (al_nth(1, xa_air_opt_kb_plan(["w", 0, -8, nil, nil], Am, nil)) =:= 'and'),
            "kb-tagged-copy-needs-val-bits"
        ),
        xa_air_opt_kb_st_check(
            (al_nth(1, xa_air_opt_kb_plan(["w", 0, -8, nil, nil], Am, true)) =:= copy),
            "kb-tagged-copy-of-val-bits"
        ),
        xa_air_opt_kb_st_check(
            (al_nth(1, xa_air_opt_kb_plan(["w", -3, -64, nil, nil], Am, nil)) =:= shl),
            "kb-tagged-shl3-witness"
        ),
        xa_air_opt_kb_st_check(
            al_null(xa_air_opt_kb_plan(["w", 1, -9223372036854775808, nil, nil], Am, nil)),
            "kb-plan-rejects-nonfixnum"
        )
    ].

%% Known-bits self-test: abstract transfers agree with concrete words on every chain, the fixture module optimizes
%% to the expected shapes, and both the fixture and the optimized module pass the AIR verifier; also runs the f64 and
%% non-imm32 constant CSE self-tests. Returns the failing check names.
xa_air_opt_kb_selftest() ->
    (xa_air_opt_kb_selftest_core() ++ (xa_air_opt_kb_f64_selftest() ++ xa_air_opt_ci64_selftest())).

%% Known-bits fixture checks of xa-air-opt-kb-selftest (transfer agreement, fixture rewrites, review checks).
xa_air_opt_kb_selftest_core() ->
    Tr = xa_air_opt_kb_st_chains(
        xa_air_opt_kb_st_chain_list(),
        xa_air_opt_kb_st_words(),
        nil,
        xa_air_opt_kb_st_chains(xa_air_opt_kb_st_chain_list(), xa_air_opt_kb_st_words(), true, nil)
    ),
    Pr = xa_air_parse_str(xa_air_opt_kb_st_src()),
    case al_truthy(xa_air_err_p(Pr)) of
        true -> al_cons("kb-parse", Tr);
        false ->
            M0 = al_cdr(Pr),
            Or1 = xa_air_opt_l_mod(M0),
            M = case al_truthy(xa_air_err_p(Or1)) of
                true -> nil;
                false -> al_cdr(Or1)
            end,
            Mk = xa_air_opt_kb_st_kb_mod(M0),
            Sext0 = xa_air_opt_licm_st_find_fn(M0, "kb_sext"),
            case (M =:= nil orelse M =:= []) of
                true -> al_cons("kb-opt", Tr);
                false ->
                    xa_air_opt_licm_st_fails(
                        append(
                            Tr,
                            [
                                xa_air_opt_kb_st_check((not al_null(al_car(xa_air_verify_mod(M0)))), "kb-fixture-verify"),
                                xa_air_opt_kb_st_check((not al_null(al_car(xa_air_verify_mod(M)))), "kb-out-verify"),
                                xa_air_opt_kb_st_check((xa_air_opt_kb_st_ops(M, "kb_bce", "l.ult") =:= 0), "kb-bce-folds"),
                                xa_air_opt_kb_st_check((xa_air_opt_kb_st_ops(M, "kb_bce", "call.rt") =:= 0), "kb-bce-cold-gone"),
                                xa_air_opt_kb_st_check((xa_air_opt_kb_st_ops(M, "kb_edge", "l.ult") =:= 1), "kb-edge-check-stays"),
                                xa_air_opt_kb_st_check((xa_air_opt_kb_st_ops(M, "kb_edge", "call.rt") =:= 1), "kb-edge-cold-stays"),
                                xa_air_opt_kb_st_check(
                                    ((xa_air_opt_kb_st_ops(M, "kb_chain", "l.sar") =:= 1) andalso
                                        (xa_air_opt_kb_st_ops(M, "kb_chain", "l.and") =:= 1) andalso
                                        (xa_air_opt_kb_st_ops(M, "kb_chain", "l.shl") =:= 0)),
                                    "kb-chain-two-ops"
                                ),
                                xa_air_opt_kb_st_check(
                                    ((not (Sext0 =:= nil orelse Sext0 =:= [])) andalso (xa_air_opt_kb_fn(Sext0) =:= Sext0)),
                                    "kb-sext-unchanged"
                                )
                            ],
                            xa_air_opt_kb_st_review_checks(M0, Mk, M)
                        ),
                        nil
                    )
            end
    end.

%% Bitwise XOR of two signed 64-bit integers using BigInt-safe 64-bit two's-complement wrap.
xa_air_opt_l_xor64(A, B) ->
    case (al_truthy(xa_air_l_fixnum_fits(A)) andalso al_truthy(xa_air_l_fixnum_fits(B))) of
        true -> (A bxor B);
        false -> xa_air_opt_kb_wrap((xa_air_opt_kb_or(A, B) - xa_air_opt_kb_and(A, B)))
    end.

%% Evaluates 64-bit bitwise/shift constant folds for operands outside 61-bit fixnums (or shifts > 60).
xa_air_opt_l_eval_bin64(Opstr, A, B) ->
    case (not (al_truthy(xa_air_opt_kb_word_p(A)) andalso al_truthy(xa_air_opt_kb_word_p(B)))) of
        true -> nil;
        false -> case (Opstr =:= "l.and") of
            true -> al_cons(true, xa_air_opt_kb_and(A, B));
            false -> case (Opstr =:= "l.or") of
                true -> al_cons(true, xa_air_opt_kb_or(A, B));
                false -> case (Opstr =:= "l.xor") of
                    true -> al_cons(true, xa_air_opt_l_xor64(A, B));
                    false -> case (Opstr =:= "l.shl") of
                        true -> al_cons(true, xa_air_opt_kb_shl(A, xa_air_opt_kb_shcount(B)));
                        false -> case (Opstr =:= "l.shr") of
                            true -> al_cons(true, xa_air_opt_kb_shr(A, xa_air_opt_kb_shcount(B)));
                            false -> case (Opstr =:= "l.sar") of
                                true -> al_cons(true, xa_air_opt_kb_sar(A, xa_air_opt_kb_shcount(B)));
                                false -> xa_air_opt_r2_eval_bin64_arith(Opstr, A, B)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Records extra defining shapes (`not`, `shl1`, `shr`, `sar`, `or`, `or-imm`, `and-imm`, `xor-imm`) into `def-m`.
xa_air_opt_l_sr_record_bit_def(DefM, D0, Opstr, A0, A1, Ca, Cb, Valtbl) ->
    case ((Opstr =:= "l.shl") andalso
        (not (Ca =:= nil orelse Ca =:= [])) andalso
        (al_cdr(Ca) == 1) andalso
        (xa_air_v_op_tag(A1) =:= var)) of
        true -> al_put(DefM, D0, [shl1, A1]);
        false -> case (((Opstr =:= "l.shl") orelse (Opstr =:= "l.shr") orelse (Opstr =:= "l.sar")) andalso
            (not (Cb =:= nil orelse Cb =:= [])) andalso
            al_truthy(xa_air_opt_kb_word_p(al_cdr(Cb))) andalso
            (xa_air_v_op_tag(A0) =:= var) andalso
            (al_str(xa_air_v_op_type(A0, Valtbl)) =:= "i64")) of
            true -> al_put(DefM, D0, [
    case (Opstr =:= "l.shl") of
        true -> shl;
        false -> case (Opstr =:= "l.shr") of
            true -> shr;
            false -> sar
        end
    end,
    A0,
    xa_air_opt_kb_shcount(al_cdr(Cb))
]);
            false -> case ((Opstr =:= "l.xor") andalso
                (xa_air_v_op_tag(A0) =:= var) andalso
                (not (Cb =:= nil orelse Cb =:= [])) andalso
                (al_cdr(Cb) == -1)) of
                true -> al_put(DefM, D0, ['not', A0]);
                false -> case ((Opstr =:= "l.xor") andalso
                    (xa_air_v_op_tag(A1) =:= var) andalso
                    (not (Ca =:= nil orelse Ca =:= [])) andalso
                    (al_cdr(Ca) == -1)) of
                    true -> al_put(DefM, D0, ['not', A1]);
                    false -> case (((Opstr =:= "l.or") orelse (Opstr =:= "l.and") orelse (Opstr =:= "l.xor")) andalso
                        (xa_air_v_op_tag(A0) =:= var) andalso
                        (not (Cb =:= nil orelse Cb =:= [])) andalso
                        al_truthy(xa_air_opt_kb_word_p(al_cdr(Cb))) andalso
                        (al_str(xa_air_v_op_type(A0, Valtbl)) =:= "i64")) of
                        true -> al_put(DefM, D0, [
    case (Opstr =:= "l.or") of
        true -> 'or-imm';
        false -> case (Opstr =:= "l.and") of
            true -> 'and-imm';
            false -> 'xor-imm'
        end
    end,
    A0,
    al_cdr(Cb)
]);
                        false -> case (((Opstr =:= "l.or") orelse (Opstr =:= "l.and") orelse (Opstr =:= "l.xor")) andalso
                            (xa_air_v_op_tag(A1) =:= var) andalso
                            (not (Ca =:= nil orelse Ca =:= [])) andalso
                            al_truthy(xa_air_opt_kb_word_p(al_cdr(Ca))) andalso
                            (al_str(xa_air_v_op_type(A1, Valtbl)) =:= "i64")) of
                            true -> al_put(DefM, D0, [
    case (Opstr =:= "l.or") of
        true -> 'or-imm';
        false -> case (Opstr =:= "l.and") of
            true -> 'and-imm';
            false -> 'xor-imm'
        end
    end,
    A1,
    al_cdr(Ca)
]);
                            false -> case ((Opstr =:= "l.or") andalso
                                (xa_air_v_op_tag(A0) =:= var) andalso
                                (xa_air_v_op_tag(A1) =:= var) andalso
                                (al_str(xa_air_v_op_type(A0, Valtbl)) =:= "i64") andalso
                                (al_str(xa_air_v_op_type(A1, Valtbl)) =:= "i64")) of
                                true -> al_put(DefM, D0, ['or', A0, A1]);
                                false -> xa_air_opt_r2_rec_mul_def(DefM, D0, Opstr, A0, A1, Ca, Cb, Valtbl)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Matches associative constant folds for `l.or`/`l.and`/`l.xor`, chained constant shifts, and `(a | b) & mask`
%% where `b` has no bits in `mask`. Returns `(kind opnd val)` with kind in `'const`, `'copy`, or `'bin`, else nil.
xa_air_opt_l_match_bit_reassoc(Opstr, A0, A1, Ca, Cb, DefM, Tag0M) ->
    VarFirst = case (xa_air_v_op_tag(A0) =:= var) of
        true ->
            case (not (Cb =:= nil orelse Cb =:= [])) of
                true ->
                    xa_air_opt_kb_word_p(al_cdr(Cb));
                false -> nil
            end;
        false -> nil
    end,
    VarSecond = case (not al_truthy(VarFirst)) of
        true ->
            case (xa_air_v_op_tag(A1) =:= var) of
                true ->
                    case (not (Ca =:= nil orelse Ca =:= [])) of
                        true ->
                            xa_air_opt_kb_word_p(al_cdr(Ca));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Vop = case al_truthy(VarFirst) of
        true -> A0;
        false -> case al_truthy(VarSecond) of
            true -> A1;
            false -> nil
        end
    end,
    K2 = case al_truthy(VarFirst) of
        true -> al_cdr(Cb);
        false -> case al_truthy(VarSecond) of
            true -> al_cdr(Ca);
            false -> nil
        end
    end,
    Dv = case (Vop =:= nil orelse Vop =:= []) of
        true -> nil;
        false -> maps:get(xa_air_v_op_arg1(Vop), DefM, nil)
    end,
    case (Dv =:= nil orelse Dv =:= []) of
        true -> nil;
        false -> case ((Opstr =:= "l.or") andalso (al_car(Dv) =:= 'or-imm')) of
            true -> C = xa_air_opt_kb_or(al_nth(2, Dv), K2),
            case (C == -1) of
                true -> [const, nil, -1];
                false -> case (C == 0) of
                    true -> [copy, al_nth(1, Dv), 0];
                    false -> [bin, al_nth(1, Dv), C]
                end
            end;
            false -> case ((Opstr =:= "l.and") andalso (al_car(Dv) =:= 'and-imm')) of
                true -> C_1 = xa_air_opt_kb_and(al_nth(2, Dv), K2),
                case (C_1 == 0) of
                    true -> [const, nil, 0];
                    false -> case (C_1 == -1) of
                        true -> [copy, al_nth(1, Dv), 0];
                        false -> [bin, al_nth(1, Dv), C_1]
                    end
                end;
                false -> case ((Opstr =:= "l.xor") andalso (al_car(Dv) =:= 'xor-imm')) of
                    true -> C_2 = xa_air_opt_l_xor64(al_nth(2, Dv), K2),
                    case (C_2 == 0) of
                        true -> [copy, al_nth(1, Dv), 0];
                        false -> [bin, al_nth(1, Dv), C_2]
                    end;
                    false -> case ((Opstr =:= "l.and") andalso
                        (al_car(Dv) =:= 'or-imm') andalso
                        (xa_air_opt_kb_and(al_nth(2, Dv), K2) == 0)) of
                        true -> [bin, al_nth(1, Dv), K2];
                        false -> case ((Opstr =:= "l.and") andalso (al_car(Dv) =:= 'or') andalso (K2 >= 0) andalso (K2 =< 7)) of
                            true -> case al_truthy(xa_air_opt_l_op_tag0_p(al_nth(2, Dv), Tag0M)) of
                                true -> [bin, al_nth(1, Dv), K2];
                                false -> case al_truthy(xa_air_opt_l_op_tag0_p(al_nth(1, Dv), Tag0M)) of
                                    true -> [bin, al_nth(2, Dv), K2];
                                    false -> nil
                                end
                            end;
                            false -> case (al_truthy(VarFirst) andalso (Opstr =:= "l.shr") andalso (al_car(Dv) =:= shr)) of
                                true -> S = al_wrap((al_nth(2, Dv) + xa_air_opt_kb_shcount(K2))),
                                case (S >= 64) of
                                    true -> [const, nil, 0];
                                    false -> [bin, al_nth(1, Dv), S]
                                end;
                                false -> case (al_truthy(VarFirst) andalso (Opstr =:= "l.shl") andalso (al_car(Dv) =:= shl)) of
                                    true -> S_1 = al_wrap((al_nth(2, Dv) + xa_air_opt_kb_shcount(K2))),
                                    case (S_1 >= 64) of
                                        true -> [const, nil, 0];
                                        false -> [bin, al_nth(1, Dv), S_1]
                                    end;
                                    false -> case (al_truthy(VarFirst) andalso (Opstr =:= "l.sar") andalso (al_car(Dv) =:= sar)) of
                                        true -> S_2 = al_wrap((al_nth(2, Dv) + xa_air_opt_kb_shcount(K2))),
                                        [
                                            bin,
                                            al_nth(1, Dv),
                                            case (S_2 >= 64) of
                                                true -> 63;
                                                false -> S_2
                                            end
                                        ];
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

%% Checks whether `s-op` computes `(l.shl 1 (l.ctz (l.not w-name)))` in `def-m`.
% local
xa_air_opt_l_ctz_set0_p(SOp, WName, DefM) ->
    case (not (xa_air_v_op_tag(SOp) =:= var)) of
        true -> nil;
        false ->
            Ds = maps:get(xa_air_v_op_arg1(SOp), DefM, nil),
            case ((is_list(Ds) andalso Ds =/= []) andalso
                (al_car(Ds) =:= shl1) andalso
                (xa_air_v_op_tag(al_nth(1, Ds)) =:= var)) of
                true ->
                    Dc = maps:get(xa_air_v_op_arg1(al_nth(1, Ds)), DefM, nil),
                    case ((is_list(Dc) andalso Dc =/= []) andalso
                        (al_car(Dc) =:= ctz) andalso
                        (xa_air_v_op_tag(al_nth(1, Dc)) =:= var)) of
                        true ->
                            Dn = maps:get(xa_air_v_op_arg1(al_nth(1, Dc)), DefM, nil),
                            ((is_list(Dn) andalso Dn =/= []) andalso
                                (al_car(Dn) =:= 'not') andalso
                                (xa_air_v_op_tag(al_nth(1, Dn)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(1, Dn)) =:= WName));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Checks whether `m-op` computes `(l.not (l.shl 1 (l.ctz w-name)))` in `def-m`.
% local
xa_air_opt_l_ctz_clr1_p(MOp, WName, DefM) ->
    case (not (xa_air_v_op_tag(MOp) =:= var)) of
        true -> nil;
        false ->
            Dm = maps:get(xa_air_v_op_arg1(MOp), DefM, nil),
            case ((is_list(Dm) andalso Dm =/= []) andalso
                (al_car(Dm) =:= 'not') andalso
                (xa_air_v_op_tag(al_nth(1, Dm)) =:= var)) of
                true ->
                    Ds = maps:get(xa_air_v_op_arg1(al_nth(1, Dm)), DefM, nil),
                    case ((is_list(Ds) andalso Ds =/= []) andalso
                        (al_car(Ds) =:= shl1) andalso
                        (xa_air_v_op_tag(al_nth(1, Ds)) =:= var)) of
                        true ->
                            Dc = maps:get(xa_air_v_op_arg1(al_nth(1, Ds)), DefM, nil),
                            ((is_list(Dc) andalso Dc =/= []) andalso
                                (al_car(Dc) =:= ctz) andalso
                                (xa_air_v_op_tag(al_nth(1, Dc)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(1, Dc)) =:= WName));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Matches exact 64-bit bit-twiddling identities:
%%   `w | (1 << ctz(~w))` -> `('set-low0 . w)` (`w | (w + 1)`),
%%   `w & ~(1 << ctz(w))` -> `('clr-low1 . w)` (`w & (w - 1)`).
xa_air_opt_l_match_ctz_bit(Opstr, A0, A1, DefM, Valtbl) ->
    case (not ((xa_air_v_op_tag(A0) =:= var) andalso (xa_air_v_op_tag(A1) =:= var))) of
        true -> nil;
        false ->
            V0 = xa_air_v_op_arg1(A0),
            V1 = xa_air_v_op_arg1(A1),
            case (Opstr =:= "l.or") of
                true -> case ((al_str(xa_air_v_op_type(A0, Valtbl)) =:= "i64") andalso
                    al_truthy(xa_air_opt_l_ctz_set0_p(A1, V0, DefM))) of
                    true -> al_cons('set-low0', A0);
                    false -> case ((al_str(xa_air_v_op_type(A1, Valtbl)) =:= "i64") andalso
                        al_truthy(xa_air_opt_l_ctz_set0_p(A0, V1, DefM))) of
                        true -> al_cons('set-low0', A1);
                        false -> nil
                    end
                end;
                false -> case (Opstr =:= "l.and") of
                    true -> case ((al_str(xa_air_v_op_type(A0, Valtbl)) =:= "i64") andalso
                        al_truthy(xa_air_opt_l_ctz_clr1_p(A1, V0, DefM))) of
                        true -> al_cons('clr-low1', A0);
                        false -> case ((al_str(xa_air_v_op_type(A1, Valtbl)) =:= "i64") andalso
                            al_truthy(xa_air_opt_l_ctz_clr1_p(A0, V1, DefM))) of
                            true -> al_cons('clr-low1', A1);
                            false -> nil
                        end
                    end;
                    false -> nil
                end
            end
    end.

%% True when `op` is a pure `i64` arithmetic/bitwise/compare op whose non-imm32 `imm-i` operands can be CSE'd.
% local
xa_air_opt_ci64_op_p(Op) ->
    case (Op =:= "l.and") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Op =:= "l.or") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Op =:= "l.xor") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Op =:= "l.add") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (Op =:= "l.sub") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (Op =:= "l.mul") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    xa_air_opt_l_cmp_op_p(Op)
                                            end
                                    end
                            end
                    end
            end
    end.

%% True when `opnd` is a signed 64-bit `imm-i` outside signed 32-bit range (requiring `movabs`/`mov r32` load).
% local
xa_air_opt_ci64_big_imm_p(Opnd) ->
    case (xa_air_v_op_tag(Opnd) =:= 'imm-i') of
        true ->
            begin
                K = xa_air_v_op_arg1(Opnd),
                case al_truthy(xa_air_opt_kb_word_p(K)) of
                    true ->
                        ((K < -2147483648) orelse (K > 2147483647));
                    false -> nil
                end
            end;
        false -> nil
    end.

%% xa-air-opt-ci64-big-imm-p except the free `l.and` mask 0xffffffff (x86-64 `mov r32, r32`): sharing adds spills.
% local
xa_air_opt_ci64_imm_p(Opnd, Op) ->
    case al_truthy(xa_air_opt_ci64_big_imm_p(Opnd)) of
        true ->
            (not ((Op =:= "l.and") andalso (xa_air_v_op_arg1(Opnd) == 4294967295)));
        false -> nil
    end.

%% True when instruction `ins` is an eligible `i64` binop/cmp (excluding constant-form `l.add imm 0`).
% local
xa_air_opt_ci64_inst_ok_p(Ins, Valtbl) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Dsts = xa_air_inst_dsts(Ins),
    Args = xa_air_inst_args(Ins),
    case (is_list(Dsts) andalso Dsts =/= []) of
        true ->
            case al_null(al_cdr(Dsts)) of
                true ->
                    case (is_list(Args) andalso Args =/= []) of
                        true ->
                            case al_pairp(al_cdr(Args)) of
                                true ->
                                    case al_null(al_cdr(al_cdr(Args))) of
                                        true ->
                                            case al_truthy(xa_air_opt_ci64_op_p(Op)) of
                                                true ->
                                                    case (not ((Op =:= "l.add") andalso (al_nth(1, Args) =:= ['imm-i', 0]))) of
                                                        true ->
                                                            case (al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "i64") of
                                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                _ ->
                                                                    case (al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "b1") of
                                                                        true ->
                                                                            case al_truthy(xa_air_opt_l_dp_i64_op_p(al_car(Args), Valtbl)) of
                                                                                true ->
                                                                                    xa_air_opt_l_dp_i64_op_p(al_nth(1, Args), Valtbl);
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

%% Counts non-imm32 `imm-i` occurrences across eligible instructions of a block into `(cnt-m . ord-rev)`.
% local
% -spec xa_air_opt_ci64_count(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_ci64_count(Insts, I, N, Valtbl, CntM, OrdRev) ->
    case (I >= N) of
        true -> al_cons(CntM, lists:reverse(OrdRev));
        false ->
            Ins = al_at(Insts, I),
            case (not al_truthy(xa_air_opt_ci64_inst_ok_p(Ins, Valtbl))) of
                true -> xa_air_opt_ci64_count(Insts, al_wrap((I + 1)), N, Valtbl, CntM, OrdRev);
                false ->
                    Args = xa_air_inst_args(Ins),
                    A0 = al_car(Args),
                    A1 = al_nth(1, Args),
                    R1 = case al_truthy(xa_air_opt_ci64_imm_p(A0, al_str(xa_air_inst_op(Ins)))) of
                        true ->
                            K = xa_air_v_op_arg1(A0),
                            C = maps:get(K, CntM, nil),
                            al_cons(al_put(CntM, K, al_wrap((case (C =:= nil orelse C =:= []) of
    true -> 0;
    false -> C
end + 1))), case (C =:= nil orelse C =:= []) of
    true -> al_cons(K, OrdRev);
    false -> OrdRev
end);
                        false -> al_cons(CntM, OrdRev)
                    end,
                    R2 = case al_truthy(xa_air_opt_ci64_imm_p(A1, al_str(xa_air_inst_op(Ins)))) of
                        true ->
                            K_1 = xa_air_v_op_arg1(A1),
                            C_1 = maps:get(K_1, al_car(R1), nil),
                            al_cons(al_put(al_car(R1), K_1, al_wrap((case (C_1 =:= nil orelse C_1 =:= []) of
    true -> 0;
    false -> C_1
end + 1))), case (C_1 =:= nil orelse C_1 =:= []) of
    true -> al_cons(K_1, al_cdr(R1));
    false -> al_cdr(R1)
end);
                        false -> R1
                    end,
                    xa_air_opt_ci64_count(Insts, al_wrap((I + 1)), N, Valtbl, al_car(R2), al_cdr(R2))
            end
    end.

%% Selects up to `lim` non-imm32 constants occurring >= 2 times in a block, mapping `k -> fresh-var`.
% local
% -spec xa_air_opt_ci64_pick(any(), any(), any(), any(), integer(), any()) -> any().
xa_air_opt_ci64_pick(Ks, CntM, Valtbl, Id, Lim, Km) ->
    case ((Ks =:= nil orelse Ks =:= []) orelse (Lim =< 0)) of
        true -> al_cons(Km, Id);
        false ->
            K = al_car(Ks),
            C = maps:get(K, CntM, nil),
            case ((not (C =:= nil orelse C =:= [])) andalso (C >= 2)) of
                true ->
                    Fr = xa_air_opt_fresh_var("_c64_", Id, Valtbl),
                    xa_air_opt_ci64_pick(
                        al_cdr(Ks),
                        CntM,
                        Valtbl,
                        al_cdr(Fr),
                        al_wrap((Lim - 1)),
                        al_put(Km, K, al_car(Fr))
                    );
                false -> xa_air_opt_ci64_pick(al_cdr(Ks), CntM, Valtbl, Id, Lim, Km)
            end
    end.

%% Rewrites the instructions `insts[i..n)` onto `acc` (reversed), materializing each chosen constant right before its
%% first use.
% local
% -spec xa_air_opt_ci64_rw_insts(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_ci64_rw_insts(Insts, I, N, Valtbl, Km, Emitted, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            case (not al_truthy(xa_air_opt_ci64_inst_ok_p(Ins, Valtbl))) of
                true -> xa_air_opt_ci64_rw_insts(Insts, al_wrap((I + 1)), N, Valtbl, Km, Emitted, al_cons(Ins, Acc));
                false ->
                    Args = xa_air_inst_args(Ins),
                    A0 = al_car(Args),
                    A1 = al_nth(1, Args),
                    V0 = case al_truthy(xa_air_opt_ci64_imm_p(A0, al_str(xa_air_inst_op(Ins)))) of
                        true -> maps:get(xa_air_v_op_arg1(A0), Km, nil);
                        false -> nil
                    end,
                    V1 = case al_truthy(xa_air_opt_ci64_imm_p(A1, al_str(xa_air_inst_op(Ins)))) of
                        true -> maps:get(xa_air_v_op_arg1(A1), Km, nil);
                        false -> nil
                    end,
                    Acc0 = case ((not (V0 =:= nil orelse V0 =:= [])) andalso (not maps:is_key(V0, Emitted))) of
                        true -> al_cons(xa_air_mk_inst([[V0, "i64"]], "l.add", [A0, ['imm-i', 0]], nil, xa_air_inst_src(Ins), nil), Acc);
                        false -> Acc
                    end,
                    Em0 = case (not (V0 =:= nil orelse V0 =:= [])) of
                        true -> al_put(Emitted, V0, true);
                        false -> Emitted
                    end,
                    Acc1 = case ((not (V1 =:= nil orelse V1 =:= [])) andalso (not maps:is_key(V1, Em0))) of
                        true -> al_cons(xa_air_mk_inst([[V1, "i64"]], "l.add", [A1, ['imm-i', 0]], nil, xa_air_inst_src(Ins), nil), Acc0);
                        false -> Acc0
                    end,
                    Em1 = case (not (V1 =:= nil orelse V1 =:= [])) of
                        true -> al_put(Em0, V1, true);
                        false -> Em0
                    end,
                    Nins = case ((V0 =:= nil orelse V0 =:= []) andalso (V1 =:= nil orelse V1 =:= [])) of
                        true -> Ins;
                        false ->
                            xa_air_mk_inst(
                                xa_air_inst_dsts(Ins),
                                xa_air_inst_op(Ins),
                                [
                                    case (V0 =:= nil orelse V0 =:= []) of
                                        true -> A0;
                                        false -> [var, V0]
                                    end,
                                    case (V1 =:= nil orelse V1 =:= []) of
                                        true -> A1;
                                        false -> [var, V1]
                                    end
                                ],
                                xa_air_inst_facts(Ins),
                                xa_air_inst_src(Ins),
                                xa_air_inst_attrs(Ins)
                            )
                    end,
                    xa_air_opt_ci64_rw_insts(Insts, al_wrap((I + 1)), N, Valtbl, Km, Em1, al_cons(Nins, Acc1))
            end
    end.

%% True when `ins` ends a constant-sharing run: a call, an allocation, a barrier store or a region/safepoint AIR-H op
%% (xa-air-l-r1w-call-ins-p, except the code-free `h.const` and `h.refine`). A shared constant live across one would
%% take a callee-saved register or a spill and reload, which cost more than a second `movabs`, and alien-ir-verify
%% treats a raw spill slot left unscanned across a GC call as stale, so an `l.and` by a constant reloaded there no
%% longer proves the `tag0` of the fixnum it builds (R1 at a later GC root count).
% local
xa_air_opt_ci64_barrier_p(Ins) ->
    O = al_str(xa_air_inst_op(Ins)),
    case (not (O =:= "h.const")) of
        true ->
            case (not (O =:= "h.refine")) of true -> xa_air_l_r1w_call_ins_p(Ins); false -> nil end;
        false -> nil
    end.

%% Index of the first instruction of `insts[i..n)` that ends a constant-sharing run (xa-air-opt-ci64-barrier-p), or `n`.
% local
% -spec xa_air_opt_ci64_run_end(list(), integer(), integer()) -> integer().
xa_air_opt_ci64_run_end(Insts, I, N) ->
    case (I >= N) of
        true -> N;
        false -> case al_truthy(xa_air_opt_ci64_barrier_p(al_at(Insts, I))) of
            true -> I;
            false -> xa_air_opt_ci64_run_end(Insts, al_wrap((I + 1)), N)
        end
    end.

%% Rewrites `insts[i..n)` onto `acc` (reversed) one barrier-free run at a time, each run sharing only its own repeated
%% constants (at most 2, xa-air-opt-ci64-pick) and each barrier copied unchanged: `(acc id changed)`.
% local
% -spec xa_air_opt_ci64_runs(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_ci64_runs(Insts, I, N, Valtbl, Id, Acc, Chg) ->
    case (I >= N) of
        true -> [Acc, Id, Chg];
        false ->
            E = xa_air_opt_ci64_run_end(Insts, I, N),
            Cr = xa_air_opt_ci64_count(Insts, I, E, Valtbl, #{}, nil),
            Pr = xa_air_opt_ci64_pick(al_cdr(Cr), al_car(Cr), Valtbl, Id, 2, #{}),
            Km = al_car(Pr),
            Acc1 = xa_air_opt_ci64_rw_insts(Insts, I, E, Valtbl, Km, #{}, Acc),
            xa_air_opt_ci64_runs(
                Insts,
                al_wrap((E + 1)),
                N,
                Valtbl,
                al_cdr(Pr),
                case (E < N) of
                    true -> al_cons(al_at(Insts, E), Acc1);
                    false -> Acc1
                end,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (al_len(Km) > 0) end
            )
    end.

%% True when some constant of `ks` occurs at least twice in `cnt-m` (xa-air-opt-ci64-count), so a run may share it.
% local
xa_air_opt_ci64_rep_p(Ks, CntM) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case (maps:get(al_car(Ks), CntM, nil) >= 2) of
            true -> true;
            false -> xa_air_opt_ci64_rep_p(al_cdr(Ks), CntM)
        end
    end.

%% Zero-alloc pre-check: true when `insts` contains at least 2 non-imm32 `imm-i` operands (needed for intra-block CSE).
% local
% -spec xa_air_opt_ci64_has2_p(list(), integer(), integer(), integer()) -> boolean().
xa_air_opt_ci64_has2_p(Insts, I, N, Seen) ->
    case (Seen >= 2) of
        true -> true;
        false -> case (I >= N) of
            true -> nil;
            false -> Args = xa_air_inst_args(al_at(Insts, I)),
            S1 = case ((is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args)) andalso
                al_null(al_cdr(al_cdr(Args)))) of
                true ->
                    al_wrap((Seen + al_wrap((case al_truthy(xa_air_opt_ci64_big_imm_p(al_car(Args))) of
    true -> 1;
    false -> 0
end + case al_truthy(xa_air_opt_ci64_big_imm_p(al_car(al_cdr(Args)))) of
    true -> 1;
    false -> 0
end))));
                false -> Seen
            end,
            xa_air_opt_ci64_has2_p(Insts, al_wrap((I + 1)), N, S1)
        end
    end.

%% Copies unchanged blocks `0..end-1` in reverse onto `acc` on the first edited block in `xa-air-opt-ci64-blks`.
% local
% -spec xa_air_opt_ci64_blk_pfx(list(), integer(), integer(), any()) -> any().
xa_air_opt_ci64_blk_pfx(Blocks, I, End, Acc) ->
    case (I >= End) of
        true -> Acc;
        false -> xa_air_opt_ci64_blk_pfx(Blocks, al_wrap((I + 1)), End, al_cons(al_at(Blocks, I), Acc))
    end.

%% Walks blocks `b..nb-1` materializing the non-imm32 `imm-i` constants repeated within one barrier-free run of a
%% block (xa-air-opt-ci64-runs), skipping map/list allocations on blocks without at least two big immediates.
% local
% -spec xa_air_opt_ci64_blks(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_ci64_blks(Blocks, B, Nb, Valtbl, Id, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blocks
end, Chg);
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Ni = al_len(Insts),
            R = case ((Ni < 2) orelse (not al_truthy(xa_air_opt_ci64_has2_p(Insts, 0, Ni, 0)))) of
                true -> nil;
                false ->
                    Cr = xa_air_opt_ci64_count(Insts, 0, Ni, Valtbl, #{}, nil),
                    case al_truthy(xa_air_opt_ci64_rep_p(al_cdr(Cr), al_car(Cr))) of
                        true -> xa_air_opt_ci64_runs(Insts, 0, Ni, Valtbl, Id, nil, nil);
                        false -> nil
                    end
            end,
            case ((R =:= nil orelse R =:= []) orelse (not al_truthy(al_nth(2, R)))) of
                true ->
                    xa_air_opt_ci64_blks(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Valtbl,
                        case (R =:= nil orelse R =:= []) of
                            true -> Id;
                            false -> al_nth(1, R)
                        end,
                        case al_truthy(Chg) of
                            true -> al_cons(Blk, Acc);
                            false -> Acc
                        end,
                        Chg
                    );
                false ->
                    Pfx = case al_truthy(Chg) of
                        true -> Acc;
                        false -> xa_air_opt_ci64_blk_pfx(Blocks, 0, B, nil)
                    end,
                    xa_air_opt_ci64_blks(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Valtbl,
                        al_nth(1, R),
                        al_cons(xa_air_mk_blk(
                            B,
                            xa_air_blk_name(Blk),
                            xa_air_blk_params(Blk),
                            xa_air_list_to_vec(lists:reverse(al_nth(0, R))),
                            xa_air_blk_term(Blk),
                            xa_air_blk_attrs(Blk)
                        ), Pfx),
                        true
                    )
            end
    end.

%% Intra-block CSE for non-imm32 64-bit `imm-i` constants repeated between two calls or safepoints (max 2 per run,
%% xa-air-opt-ci64-barrier-p), avoiding repeated `movabs` without keeping a constant live across a call.
xa_air_opt_l_cse_imm64_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    case (Nb =:= 0) of
        true -> Fn;
        false ->
            R = xa_air_opt_ci64_blks(Blocks, 0, Nb, xa_air_fn_valtbl(Fn), 0, nil, nil),
            case al_null(al_cdr(R)) of
                true -> Fn;
                false -> xa_air_opt_rebuild_fn_bi(Fn, al_car(R), xa_air_fn_blkidx(Fn))
            end
    end.

%% AIR-L fixture of xa-air-opt-l-cse-imm64-fn: `ci_run` masks two words by 0x7FFFFFFF8 with no call between (one shared
%% constant), `ci_call` masks before and after a call, `ci_zx` masks by 0xffffffff (each use keeps its immediate).
xa_air_opt_ci64_st_src() ->
    ("(air-module ci64_st\n" ++ "  (func ci_run ((x val (fix)) (y val (fix))) -> (val)\n" ++ "    (attrs (effects read write alloc move hp trap div))\n" ++ "    (block entry ((x val (fix)) (y val (fix)))\n" ++ "      (= (w i64) (l.val.bits x))\n" ++ "      (= (u i64) (l.val.bits y))\n" ++ "      (= (a i64) (l.and w (i 34359738360)))\n" ++ "      (= (b i64) (l.and u (i 34359738360)))\n" ++ "      (= (c i64) (l.or a b))\n" ++ "      (= (r val) (l.fix.word c) (attr tag0 t))\n" ++ "      (ret r)))\n" ++ "  (func ci_call ((x val (fix))) -> (val)\n" ++ "    (attrs (effects read write alloc move hp trap div))\n" ++ "    (block entry ((x val (fix)))\n" ++ "      (= (w i64) (l.val.bits x))\n" ++ "      (= (a i64) (l.and w (i 34359738360)))\n" ++ "      (= (q val) (call (sym ci_run) x x))\n" ++ "      (= (k i64) (l.val.bits q))\n" ++ "      (= (b i64) (l.and k (i 34359738360)))\n" ++ "      (= (c i64) (l.or a b))\n" ++ "      (= (r val) (l.fix.word c) (attr tag0 t))\n" ++ "      (ret r)))\n" ++ "  (func ci_zx ((x i64) (y i64)) -> (i64) (attrs (effects read write alloc move hp trap div))\n" ++ "    (block entry ((x i64) (y i64)) (= (a i64) (l.and x (i 4294967295))) (= (b i64) (l.and y (i 4294967295)))\n" ++ "      (= (c i64) (l.or a b)) (ret c))))\n").

%% xa-air-opt-l-cse-imm64-fn over a function list.
xa_air_opt_ci64_st_fns(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_ci64_st_fns(al_cdr(Fns), al_cons(xa_air_opt_l_cse_imm64_fn(al_car(Fns)), Acc))
    end.

%% Non-imm32 constant CSE self-test: the call-free pair shares one materialized constant, the pair split by a call
%% and the 0xffffffff masks share none, and the rewritten module verifies. Returns the failing check names.
xa_air_opt_ci64_selftest() ->
    Pr = xa_air_parse_str(xa_air_opt_ci64_st_src()),
    case al_truthy(xa_air_err_p(Pr)) of
        true -> ["ci64-parse"];
        false ->
            M0 = al_cdr(Pr),
            M = xa_air_mk_mod(
                xa_air_mod_name(M0),
                xa_air_mod_data(M0),
                xa_air_opt_ci64_st_fns(xa_air_mod_funcs(M0), nil),
                xa_air_mod_attrs(M0)
            ),
            xa_air_opt_licm_st_fails(
                [
                    xa_air_opt_kb_st_check((not al_null(al_car(xa_air_verify_mod(M)))), "ci64-out-verify"),
                    xa_air_opt_kb_st_check(
                        (xa_air_opt_kb_st_ops(M, "ci_run", "l.add") =:= 1),
                        "ci64-call-free-pair-shared"
                    ),
                    xa_air_opt_kb_st_check(
                        (xa_air_opt_kb_st_ops(M, "ci_call", "l.add") =:= 0),
                        "ci64-no-constant-across-call"
                    ),
                    xa_air_opt_kb_st_check(
                        (xa_air_opt_kb_st_ops(M, "ci_zx", "l.add") =:= 0),
                        "ci64-zext32-mask-not-shared"
                    )
                ],
                nil
            )
    end.

%% Collects entry-block `i64` parameter names into a map.
% local
xa_air_opt_us_entry_i64(Params, M) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> M;
        false ->
            P = al_car(Params),
            xa_air_opt_us_entry_i64(
                al_cdr(Params),
                case al_truthy(xa_air_v_type_is_p(xa_air_v_param_type(P), "i64")) of
                    true -> al_put(M, xa_air_v_param_name(P), true);
                    false -> M
                end
            )
    end.

%% Returns `(v . k)` when block `blk` tests `(l.lt (var v) (imm-i k))` (`v` in `e64`, `1 <= k <= 4096`) in its `br`, else nil.
% local
xa_air_opt_us_blk_guard(Blk, E64) ->
    Tm = xa_air_blk_term(Blk),
    case (not ((not (Tm =:= nil orelse Tm =:= [])) andalso
        (al_str(xa_air_term_op(Tm)) =:= "br") andalso
        al_pairp(xa_air_term_args(Tm)) andalso
        (xa_air_v_op_tag(al_car(xa_air_term_args(Tm))) =:= var))) of
        true -> nil;
        false ->
            Cn = xa_air_v_op_arg1(al_car(xa_air_term_args(Tm))),
            Insts = xa_air_blk_insts(Blk),
            xa_air_opt_us_find_lt(Insts, al_wrap((al_len(Insts) - 1)), Cn, E64)
    end.

%% Scans block `insts` backwards for `(= (cn b1) (l.lt (var v) (imm-i k)))` with `v` in `e64` and `1 <= k <= 4096`.
% local
% -spec xa_air_opt_us_find_lt(list(), integer(), any(), any()) -> any().
xa_air_opt_us_find_lt(Insts, I, Cn, E64) ->
    case (I < 0) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_air_v_dst_name(al_car(Ds)) =:= Cn)) of
                true ->
                    Args = xa_air_inst_args(Ins),
                    case ((al_str(xa_air_inst_op(Ins)) =:= "l.lt") andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        al_pairp(al_cdr(Args)) andalso
                        (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                        maps:is_key(xa_air_v_op_arg1(al_car(Args)), E64) andalso
                        (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i')) of
                        true ->
                            K = xa_air_v_op_arg1(al_nth(1, Args)),
                            case (is_number(K) andalso (not is_float(K)) andalso (K >= 1) andalso (K =< 4096)) of
                                true -> al_cons(xa_air_v_op_arg1(al_car(Args)), K);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> xa_air_opt_us_find_lt(Insts, al_wrap((I - 1)), Cn, E64)
            end
    end.

%% Scans blocks `b..nb-1` validating no `handler`/`switch`/`h.case`/`h.catch.enter` and grouping `(v . k)` guard sites.
% local
% -spec xa_air_opt_us_scan(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_us_scan(Blocks, B, Nb, E64, Grp, Ord) ->
    case (B >= Nb) of
        true -> al_cons(Grp, lists:reverse(Ord));
        false ->
            Blk = al_at(Blocks, B),
            Attrs = xa_air_blk_attrs(Blk),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            case (al_truthy(xa_air_opt_tags_has_p(Attrs, "handler")) orelse
                (Top =:= "switch") orelse
                al_truthy(xa_air_opt_us_has_abn_p(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk))))) of
                true -> nil;
                false ->
                    G = case ((B =:= 0) orelse al_truthy(xa_air_opt_tags_has_p(Attrs, "cold"))) of
                        true -> nil;
                        false -> xa_air_opt_us_blk_guard(Blk, E64)
                    end,
                    case (G =:= nil orelse G =:= []) of
                        true -> xa_air_opt_us_scan(Blocks, al_wrap((B + 1)), Nb, E64, Grp, Ord);
                        false ->
                            Key = (al_car(G) ++ ":" ++ al_str(al_cdr(G))),
                            Prev = maps:get(Key, Grp, nil),
                            xa_air_opt_us_scan(
                                Blocks,
                                al_wrap((B + 1)),
                                Nb,
                                E64,
                                al_put(Grp, Key, case (Prev =:= nil orelse Prev =:= []) of
                                    true -> [al_car(G), al_cdr(G), [B]];
                                    false -> [al_car(G), al_cdr(G), al_cons(B, al_nth(2, Prev))]
                                end),
                                case (Prev =:= nil orelse Prev =:= []) of
                                    true -> al_cons(Key, Ord);
                                    false -> Ord
                                end
                            )
                    end
            end
    end.

%% True when any instruction in `insts[i..n)` is `h.case`/`h.catch.enter`, volatile/fence I/O, or carries facts.
% local
% -spec xa_air_opt_us_has_abn_p(list(), integer(), integer()) -> any().
xa_air_opt_us_has_abn_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            case ((Op =:= "h.case") orelse
                (Op =:= "h.catch.enter") orelse
                (Op =:= "l.load.vol") orelse
                (Op =:= "l.store.vol") orelse
                (Op =:= "l.fence") orelse
                (not al_null(xa_air_inst_facts(Ins)))) of
                true -> true;
                false -> xa_air_opt_us_has_abn_p(Insts, al_wrap((I + 1)), N)
            end
    end.

%% First candidate `(v k bids)` from `ks` appearing in >= 2 non-cold blocks, else nil.
% local
xa_air_opt_us_pick(Ks, Grp) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false ->
            Ent = maps:get(al_car(Ks), Grp, nil),
            case ((not (Ent =:= nil orelse Ent =:= [])) andalso al_pairp(al_cdr(al_nth(2, Ent)))) of
                true -> Ent;
                false -> xa_air_opt_us_pick(al_cdr(Ks), Grp)
            end
    end.

%% Lowest common dominator of two blocks `a` and `b` using `idom` and `rpo-pos`.
% local
% -spec xa_air_opt_us_lca2(integer(), integer(), any(), any(), integer()) -> integer().
xa_air_opt_us_lca2(A, B, Idom, RpoPos, Fuel) ->
    case (A =:= B) of
        true -> A;
        false -> case (Fuel =< 0) of
            true -> 0;
            false -> Ra = xa_air_opt_rn_get(RpoPos, A),
            Rb = xa_air_opt_rn_get(RpoPos, B),
            case ((Ra =:= nil orelse Ra =:= []) orelse (Rb =:= nil orelse Rb =:= [])) of
                true -> 0;
                false -> case (Ra > Rb) of
                    true -> Pa = maps:get(A, Idom, nil),
                    case ((Pa =:= nil orelse Pa =:= []) orelse (Pa =:= A)) of
                        true -> 0;
                        false -> xa_air_opt_us_lca2(Pa, B, Idom, RpoPos, al_wrap((Fuel - 1)))
                    end;
                    false -> Pb = maps:get(B, Idom, nil),
                    case ((Pb =:= nil orelse Pb =:= []) orelse (Pb =:= B)) of
                        true -> 0;
                        false -> xa_air_opt_us_lca2(A, Pb, Idom, RpoPos, al_wrap((Fuel - 1)))
                    end
                end
            end
        end
    end.

%% Lowest common dominator of block list `bs`.
% local
% -spec xa_air_opt_us_lca(any(), any(), any(), any(), integer()) -> integer().
xa_air_opt_us_lca(Bs, Cur, Idom, RpoPos, Fuel) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Cur;
        false ->
            xa_air_opt_us_lca(
                al_cdr(Bs),
                xa_air_opt_us_lca2(Cur, al_car(Bs), Idom, RpoPos, Fuel),
                Idom,
                RpoPos,
                Fuel
            )
    end.

%% Collects all blocks `b..nb-1` dominated by `s` into map `reg-m`, verifying block params carry no facts.
% local
% -spec xa_air_opt_us_dom_set(list(), integer(), integer(), integer(), any(), any()) -> any().
xa_air_opt_us_dom_set(Blocks, B, Nb, S, Idom, RegM) ->
    case (B >= Nb) of
        true -> RegM;
        false -> case al_truthy(xa_air_v_dom_p(S, B, Idom)) of
            true -> case al_truthy(xa_air_opt_us_params_facts_p(xa_air_blk_params(al_at(Blocks, B)))) of
                true -> nil;
                false -> xa_air_opt_us_dom_set(Blocks, al_wrap((B + 1)), Nb, S, Idom, al_put(RegM, B, true))
            end;
            false -> xa_air_opt_us_dom_set(Blocks, al_wrap((B + 1)), Nb, S, Idom, RegM)
        end
    end.

%% True when any block parameter carries refinement facts.
% local
xa_air_opt_us_params_facts_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case (not al_null(xa_air_v_param_facts(al_car(Ps)))) of
            true -> true;
            false -> xa_air_opt_us_params_facts_p(al_cdr(Ps))
        end
    end.

%% True when no string in `ks` begins with `pfx`.
% local
xa_air_opt_us_pfx_free_p(Ks, Pfx) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case ((al_len(al_car(Ks)) >= al_len(Pfx)) andalso (al_sub(al_car(Ks), 0, al_len(Pfx)) =:= Pfx)) of
            true -> nil;
            false -> xa_air_opt_us_pfx_free_p(al_cdr(Ks), Pfx)
        end
    end.

%% Picks prefix `"us<k>#"` unused as a prefix by any block name in `blkidx` or SSA var in `valtbl`.
% local
% -spec xa_air_opt_us_pick_pfx(integer(), any(), any()) -> any().
xa_air_opt_us_pick_pfx(K, Blkidx, Valtbl) ->
    Pfx = ("us" ++ al_str(K) ++ "#"),
    case (al_truthy(xa_air_opt_us_pfx_free_p(maps:keys(Blkidx), Pfx)) andalso
        al_truthy(xa_air_opt_us_pfx_free_p(maps:keys(Valtbl), Pfx))) of
        true -> Pfx;
        false -> xa_air_opt_us_pick_pfx(al_wrap((K + 1)), Blkidx, Valtbl)
    end.

%% Builds `(bren-m . vren-m)` renaming maps for every block and SSA definition inside `reg-m`.
% local
% -spec xa_air_opt_us_ren_maps(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_us_ren_maps(Blocks, B, Nb, RegM, Pfx, Bren, Vren) ->
    case (B >= Nb) of
        true -> al_cons(Bren, Vren);
        false -> case (not maps:is_key(B, RegM)) of
            true -> xa_air_opt_us_ren_maps(Blocks, al_wrap((B + 1)), Nb, RegM, Pfx, Bren, Vren);
            false -> Blk = al_at(Blocks, B),
            Bren1 = al_put(Bren, xa_air_blk_name(Blk), (Pfx ++ xa_air_blk_name(Blk))),
            Vren1 = xa_air_opt_us_ren_params(xa_air_blk_params(Blk), Pfx, Vren),
            Insts = xa_air_blk_insts(Blk),
            Vren2 = xa_air_opt_us_ren_insts(Insts, 0, al_len(Insts), Pfx, Vren1),
            xa_air_opt_us_ren_maps(Blocks, al_wrap((B + 1)), Nb, RegM, Pfx, Bren1, Vren2)
        end
    end.

%% Adds param-name renamings `pn -> (var (cat pfx pn))` to `vren`.
% local
xa_air_opt_us_ren_params(Ps, Pfx, Vren) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Vren;
        false ->
            Pn = xa_air_v_param_name(al_car(Ps)),
            xa_air_opt_us_ren_params(al_cdr(Ps), Pfx, al_put(Vren, Pn, [var, (Pfx ++ Pn)]))
    end.

%% Adds instruction-dst renamings `dn -> (var (cat pfx dn))` to `vren`.
% local
% -spec xa_air_opt_us_ren_insts(list(), integer(), integer(), any(), any()) -> any().
xa_air_opt_us_ren_insts(Insts, I, N, Pfx, Vren) ->
    case (I >= N) of
        true -> Vren;
        false ->
            xa_air_opt_us_ren_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Pfx,
                xa_air_opt_us_ren_dsts(xa_air_inst_dsts(al_at(Insts, I)), Pfx, Vren)
            )
    end.

%% Adds one instruction's destination names to `vren`.
% local
xa_air_opt_us_ren_dsts(Ds, Pfx, Vren) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Vren;
        false ->
            Dn = xa_air_v_dst_name(al_car(Ds)),
            xa_air_opt_us_ren_dsts(al_cdr(Ds), Pfx, al_put(Vren, Dn, [var, (Pfx ++ Dn)]))
    end.

%% Renames `(name type ...)` param or dst tuples with `pfx`.
% local
xa_air_opt_us_pfx_defs(Ds, Pfx, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_us_pfx_defs(
                al_cdr(Ds),
                Pfx,
                al_cons(al_cons((Pfx ++ al_car(al_car(Ds))), al_cdr(al_car(Ds))), Acc)
            )
    end.

%% Clones an operand tree renaming vars via `vren` and `blk-ref` targets via `bren`.
% local
xa_air_opt_us_clone_op(O, Vren, Bren) ->
    case (not (is_list(O) andalso O =/= [])) of
        true -> O;
        false ->
            Tg = al_car(O),
            case (Tg =:= var) of
                true -> H = maps:get(al_nth(1, O), Vren, nil),
                case (H =:= nil orelse H =:= []) of
                    true -> O;
                    false -> H
                end;
                false -> case (Tg =:= 'blk-ref') of
                    true -> Nh = maps:get(al_nth(1, O), Bren, nil),
                    [
                        'blk-ref',
                        case (Nh =:= nil orelse Nh =:= []) of
                            true -> al_nth(1, O);
                            false -> Nh
                        end,
                        xa_air_opt_us_clone_ops(al_nth(2, O), Vren, Bren, nil)
                    ];
                    false -> O
                end
            end
    end.

%% Clones an operand list via `xa-air-opt-us-clone-op`.
% local
xa_air_opt_us_clone_ops(Ops, Vren, Bren, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_us_clone_ops(
                al_cdr(Ops),
                Vren,
                Bren,
                al_cons(xa_air_opt_us_clone_op(al_car(Ops), Vren, Bren), Acc)
            )
    end.

%% Clones one block's instruction vector with renamed dsts and operands.
% local
% -spec xa_air_opt_us_clone_insts(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_us_clone_insts(Insts, I, N, Pfx, Vren, Bren, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Insts, I),
            xa_air_opt_us_clone_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Pfx,
                Vren,
                Bren,
                al_cons(xa_air_mk_inst(
                    xa_air_opt_us_pfx_defs(xa_air_inst_dsts(Ins), Pfx, nil),
                    xa_air_inst_op(Ins),
                    xa_air_opt_us_clone_ops(xa_air_inst_args(Ins), Vren, Bren, nil),
                    nil,
                    xa_air_inst_src(Ins),
                    xa_air_inst_attrs(Ins)
                ), Acc)
            )
    end.

%% Rewrites outside-region blocks to redirect `sname -> gname`, and builds cold clones of `reg-m`.
% local
% -spec xa_air_opt_us_assemble(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_us_assemble(Blocks, B, Nb, RegM, Sname, Gname, Pfx, Bren, Vren, HotAcc, ColdAcc) ->
    case (B >= Nb) of
        true -> al_cons(lists:reverse(HotAcc), lists:reverse(ColdAcc));
        false ->
            Blk = al_at(Blocks, B),
            case (not maps:is_key(B, RegM)) of
                true ->
                    Tm = xa_air_blk_term(Blk),
                    Ntm = case (Tm =:= nil orelse Tm =:= []) of
                        true -> nil;
                        false ->
                            xa_air_mk_term(
                                xa_air_term_op(Tm),
                                xa_air_opt_us_clone_ops(xa_air_term_args(Tm), #{}, al_put(#{}, Sname, Gname), nil),
                                xa_air_term_src(Tm),
                                xa_air_term_attrs(Tm)
                            )
                    end,
                    Nblk = xa_air_mk_blk(
                        B,
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        xa_air_blk_insts(Blk),
                        Ntm,
                        xa_air_blk_attrs(Blk)
                    ),
                    xa_air_opt_us_assemble(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        RegM,
                        Sname,
                        Gname,
                        Pfx,
                        Bren,
                        Vren,
                        al_cons(Nblk, HotAcc),
                        ColdAcc
                    );
                false ->
                    Tm_1 = xa_air_blk_term(Blk),
                    Ctm = case (Tm_1 =:= nil orelse Tm_1 =:= []) of
                        true -> nil;
                        false ->
                            xa_air_mk_term(
                                xa_air_term_op(Tm_1),
                                xa_air_opt_us_clone_ops(xa_air_term_args(Tm_1), Vren, Bren, nil),
                                xa_air_term_src(Tm_1),
                                xa_air_term_attrs(Tm_1)
                            )
                    end,
                    Attrs = xa_air_blk_attrs(Blk),
                    Cattrs = case al_truthy(xa_air_opt_tags_has_p(Attrs, "cold")) of
                        true -> Attrs;
                        false -> al_cons("cold", Attrs)
                    end,
                    Cblk = xa_air_mk_blk(
                        -1,
                        maps:get(xa_air_blk_name(Blk), Bren, nil),
                        xa_air_opt_us_pfx_defs(xa_air_blk_params(Blk), Pfx, nil),
                        xa_air_opt_us_clone_insts(
                            xa_air_blk_insts(Blk),
                            0,
                            al_len(xa_air_blk_insts(Blk)),
                            Pfx,
                            Vren,
                            Bren,
                            nil
                        ),
                        Ctm,
                        Cattrs
                    ),
                    xa_air_opt_us_assemble(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        RegM,
                        Sname,
                        Gname,
                        Pfx,
                        Bren,
                        Vren,
                        al_cons(Blk, HotAcc),
                        al_cons(Cblk, ColdAcc)
                    )
            end
    end.

%% Unswitches repeated entry-parameter length guards `(l.lt v K)` in `no-tc` raw functions by placing a single
%% dominating guard at the lowest common dominator `S` and cloning `S`'s dominated subtree as cold (`v < K`).
xa_air_opt_l_unswitch_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    case ((Nb < 4) orelse
        (Nb > 128) orelse
        (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "no-tc")))) of
        true -> Fn;
        false ->
            E64 = xa_air_opt_us_entry_i64(xa_air_blk_params(al_at(Blocks, 0)), #{}),
            Sc = case (al_len(E64) =:= 0) of
                true -> nil;
                false -> xa_air_opt_us_scan(Blocks, 0, Nb, E64, #{}, nil)
            end,
            Cand = case (Sc =:= nil orelse Sc =:= []) of
                true -> nil;
                false -> xa_air_opt_us_pick(al_cdr(Sc), al_car(Sc))
            end,
            case (Cand =:= nil orelse Cand =:= []) of
                true -> Fn;
                false ->
                    V = al_nth(0, Cand),
                    K = al_nth(1, Cand),
                    Bids = al_nth(2, Cand),
                    Blkidx = xa_air_fn_blkidx(Fn),
                    Pri = xa_air_opt_blks_pri(Blocks, Blkidx),
                    Rpo = al_nth(1, Pri),
                    Idom = al_nth(2, Pri),
                    RpoPos = xa_air_opt_build_rpo_num(Rpo, 0, #{}),
                    S = xa_air_opt_us_lca(al_cdr(Bids), al_car(Bids), Idom, RpoPos, al_wrap((Nb + 2))),
                    RegM = case (S =< 0) of
                        true -> nil;
                        false -> xa_air_opt_us_dom_set(Blocks, 0, Nb, S, Idom, #{})
                    end,
                    case ((RegM =:= nil orelse RegM =:= []) orelse (al_len(RegM) > 80)) of
                        true -> Fn;
                        false ->
                            Pfx = xa_air_opt_us_pick_pfx(0, Blkidx, xa_air_fn_valtbl(Fn)),
                            Sblk = al_at(Blocks, S),
                            Sname = xa_air_blk_name(Sblk),
                            Gname = (Pfx ++ "guard"),
                            Cnm = (Pfx ++ "c"),
                            Gparams = xa_air_opt_us_pfx_defs(xa_air_blk_params(Sblk), (Pfx ++ "p_"), nil),
                            Gargs = xa_air_opt_licm_param_vars(Gparams, nil),
                            Rm = xa_air_opt_us_ren_maps(Blocks, 0, Nb, RegM, Pfx, #{}, #{}),
                            Bren = al_car(Rm),
                            Vren = al_cdr(Rm),
                            Gblk = xa_air_mk_blk(
                                -1,
                                Gname,
                                Gparams,
                                al_vec([xa_air_mk_inst([[Cnm, "b1"]], "l.lt", [[var, V], ['imm-i', K]], nil, nil, nil)]),
                                xa_air_mk_term(
                                    "br",
                                    [[var, Cnm], ['blk-ref', maps:get(Sname, Bren, nil), Gargs], ['blk-ref', Sname, Gargs]],
                                    nil,
                                    nil
                                ),
                                nil
                            ),
                            Ab = xa_air_opt_us_assemble(Blocks, 0, Nb, RegM, Sname, Gname, Pfx, Bren, Vren, nil, nil),
                            AllBlks = xa_air_list_to_vec(xa_append_fast(al_car(Ab), al_cons(Gblk, al_cdr(Ab)))),
                            xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, AllBlks))
                    end
            end
    end.

%% Bit pattern of the binary64 constant 2.0, the multiplier that `l.fmul x 2.0` -> `l.fadd x x` removes.
xa_air_opt_kb_f64_two_bits() ->
    4611686018427387904.

%% 2^52, the weight of the lowest biased-exponent bit of a binary64 pattern.
xa_air_opt_kb_f64_p52() ->
    4503599627370496.

%% Fields `(neg e m)` of a signed 64-bit binary64 pattern: the sign flag, the biased exponent 0..2047 and the 52
%% significand bits.
xa_air_opt_kb_f64_fields(B) ->
    Neg = (B < 0),
    Mag = case al_truthy(Neg) of
        true -> (B + xa_air_opt_kb_two63());
        false -> B
    end,
    E = al_div(Mag, xa_air_opt_kb_f64_p52()),
    [Neg, E, (Mag - (E * xa_air_opt_kb_f64_p52()))].

%% Exact binary64 value of a signed 64-bit pattern, or nil for a NaN pattern. Only power-of-two scaling of an integer
%% below 2^53 is used (xa-be-a64-f64-ldexp), and every intermediate value is representable, so no step rounds.
xa_air_opt_kb_f64_of_bits(B) ->
    Fl = xa_air_opt_kb_f64_fields(B),
    E = al_nth(1, Fl),
    M = al_nth(2, Fl),
    case ((E == 2047) andalso (not (M == 0))) of
        true -> nil;
        false ->
            V = case (E == 2047) of
                true -> al_f64("inf");
                false -> case (E == 0) of
                    true -> xa_be_a64_f64_ldexp(al_f64(M), -1074);
                    false -> xa_be_a64_f64_ldexp(al_f64((M + xa_air_opt_kb_f64_p52())), (E - 1075))
                end
            end,
            case al_truthy(al_nth(0, Fl)) of
                true -> (V * -1.0);
                false -> V
            end
    end.

%% Pattern of 1/c for a constant pattern c = +-2^k with -1022 <= k <= 1022 (zero significand, biased exponent e in
%% 1..2045, so 1/c = +-2^-k has biased exponent 2046 - e and is normal too), or nil for any other pattern.
xa_air_opt_kb_f64_recip_pow2(B) ->
    Fl = xa_air_opt_kb_f64_fields(B),
    E = al_nth(1, Fl),
    case ((not (al_nth(2, Fl) == 0)) orelse (E < 1) orelse (E > 2045)) of
        true -> nil;
        false ->
            R = ((2046 - E) * xa_air_opt_kb_f64_p52()),
            case al_truthy(al_nth(0, Fl)) of
                true -> (R - xa_air_opt_kb_two63());
                false -> R
            end
    end.

%% Pattern of a folded result, or nil when it is a NaN (whose sign is target-specific).
xa_air_opt_kb_f64_result(R) ->
    case (R == R) of
        true -> xa_be_a64_f64_to_bits(R);
        false -> nil
    end.

%% Folds `l.fadd`/`l.fsub`/`l.fmul`/`l.fdiv` over two constant patterns with the compiler's IEEE-754 arithmetic, or
%% nil when an operand or the result is a NaN.
xa_air_opt_kb_f64_bin(Opstr, Ba, Bb) ->
    X = xa_air_opt_kb_f64_of_bits(Ba),
    Y = xa_air_opt_kb_f64_of_bits(Bb),
    case ((X =:= nil orelse X =:= []) orelse (Y =:= nil orelse Y =:= [])) of
        true -> nil;
        false -> case (Opstr =:= "l.fadd") of
            true -> xa_air_opt_kb_f64_result((X + Y));
            false -> case (Opstr =:= "l.fsub") of
                true -> xa_air_opt_kb_f64_result((X - Y));
                false -> case (Opstr =:= "l.fmul") of
                    true -> xa_air_opt_kb_f64_result((X * Y));
                    false -> xa_air_opt_kb_f64_result((X / Y))
                end
            end
        end
    end.

%% Folds `l.fsqrt` of a constant pattern (correctly rounded on every host; sqrt(-0) = -0), or nil for a NaN operand or
%% a negative one (NaN result).
xa_air_opt_kb_f64_sqrt(Ba) ->
    X = xa_air_opt_kb_f64_of_bits(Ba),
    case (X =:= nil orelse X =:= []) of
        true -> nil;
        false -> xa_air_opt_kb_f64_result(f64sqrt(X))
    end.

%% Truth ('true or 'false) of `l.fcmp pred` over two non-NaN constant patterns, or nil for a NaN operand or an unknown
%% predicate. With no NaN, every ordered and unordered predicate reduces to the plain comparison (x <= y is not y < x).
xa_air_opt_kb_f64_cmp(Pred, Ba, Bb) ->
    X = xa_air_opt_kb_f64_of_bits(Ba),
    Y = xa_air_opt_kb_f64_of_bits(Bb),
    case ((X =:= nil orelse X =:= []) orelse (Y =:= nil orelse Y =:= [])) of
        true -> nil;
        false -> case ((Pred =:= "olt") orelse (Pred =:= "lt")) of
            true -> case (X < Y) of
                true -> '$alien:sym:true';
                false -> '$alien:sym:false'
            end;
            false -> case ((Pred =:= "ogt") orelse (Pred =:= "gt")) of
                true -> case (Y < X) of
                    true -> '$alien:sym:true';
                    false -> '$alien:sym:false'
                end;
                false -> case ((Pred =:= "ole") orelse (Pred =:= "le")) of
                    true -> case (Y < X) of
                        true -> '$alien:sym:false';
                        false -> '$alien:sym:true'
                    end;
                    false -> case ((Pred =:= "oge") orelse (Pred =:= "ge")) of
                        true -> case (X < Y) of
                            true -> '$alien:sym:false';
                            false -> '$alien:sym:true'
                        end;
                        false -> case ((Pred =:= "oeq") orelse (Pred =:= "eq") orelse (Pred =:= "ueq")) of
                            true -> case (X == Y) of
                                true -> '$alien:sym:true';
                                false -> '$alien:sym:false'
                            end;
                            false -> case ((Pred =:= "one") orelse (Pred =:= "une") orelse (Pred =:= "ne")) of
                                true -> case (X == Y) of
                                    true -> '$alien:sym:false';
                                    false -> '$alien:sym:true'
                                end;
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Constant pattern of an operand under the constant map cm (an `f64` SSA name -> its pattern), or nil.
xa_air_opt_kb_f64_opnd(Op, Cm) ->
    case (xa_air_v_op_tag(Op) =:= var) of
        true -> maps:get(xa_air_v_op_arg1(Op), Cm, nil);
        false -> nil
    end.

%% Pattern an instruction defines when it is an `f64` constant `(l.bitcast (type f64) (i BITS))`, or nil.
xa_air_opt_kb_f64_const_of(Ins, Opstr) ->
    Args = xa_air_inst_args(Ins),
    Ds = xa_air_inst_dsts(Ins),
    case ((Opstr =:= "l.bitcast") andalso
        (is_list(Ds) andalso Ds =/= []) andalso
        al_null(al_cdr(Ds)) andalso
        (al_str(xa_air_v_dst_type(al_car(Ds))) =:= "f64") andalso
        (is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_null(al_cdr(al_cdr(Args))) andalso
        (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type') andalso
        (al_str(xa_air_v_op_arg1(al_car(Args))) =:= "f64") andalso
        (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
        is_number(xa_air_v_op_arg1(al_nth(1, Args))) andalso
        (not is_float(xa_air_v_op_arg1(al_nth(1, Args)))) andalso
        al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(al_nth(1, Args))))) of
        true -> xa_air_v_op_arg1(al_nth(1, Args));
        false -> nil
    end.

%% True for the float ops this section rewrites.
xa_air_opt_kb_f64_op_p(Opstr) ->
    ((Opstr =:= "l.fdiv") orelse
        (Opstr =:= "l.fmul") orelse
        (Opstr =:= "l.fadd") orelse
        (Opstr =:= "l.fsub") orelse
        (Opstr =:= "l.fsqrt") orelse
        (Opstr =:= "l.fcmp")).

%% Scan of insts[i..n) adding every `f64` constant to cm and setting the flag once a rewritable float op appears;
%% returns `(cm . flag)`.
% -spec xa_air_opt_kb_f64_scan_insts(list(), integer(), integer(), any(), any()) -> any().
xa_air_opt_kb_f64_scan_insts(Insts, I, N, Cm, Flag) ->
    case (I >= N) of
        true -> al_cons(Cm, Flag);
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_inst_op(Ins),
            Opstr = case is_list(Op) of
                true -> Op;
                false -> al_str(Op)
            end,
            C = case ((al_len(Opstr) < 4) orelse (not (al_at(Opstr, 2) =:= 98))) of
                true -> nil;
                false -> xa_air_opt_kb_f64_const_of(Ins, Opstr)
            end,
            xa_air_opt_kb_f64_scan_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case (C =:= nil orelse C =:= []) of
                    true -> Cm;
                    false -> al_put(Cm, xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))), C)
                end,
                case Flag of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case (al_len(Opstr) >= 5) of
                            true ->
                                case (al_at(Opstr, 2) =:= 102) of true -> xa_air_opt_kb_f64_op_p(Opstr); false -> nil end;
                            false -> nil
                        end
                end
            )
    end.

%% xa-air-opt-kb-f64-scan-insts over blocks[b..nb).
% -spec xa_air_opt_kb_f64_scan(list(), integer(), integer(), any(), any()) -> any().
xa_air_opt_kb_f64_scan(Blocks, B, Nb, Cm, Flag) ->
    case (B >= Nb) of
        true -> al_cons(Cm, Flag);
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            R = xa_air_opt_kb_f64_scan_insts(Insts, 0, al_len(Insts), Cm, Flag),
            xa_air_opt_kb_f64_scan(Blocks, al_wrap((B + 1)), Nb, al_car(R), al_cdr(R))
    end.

%% `f64` constant instruction defining dsts as the pattern bits, keeping the replaced instruction's source.
xa_air_opt_kb_f64_const_inst(Dsts, Bits, Isrc) ->
    xa_air_mk_inst(Dsts, "l.bitcast", [['imm-type', "f64"], ['imm-i', Bits]], nil, Isrc, nil).

%% Rewrite of one binary `f64` op (dst d, operands a and b): a folded constant (outside loops, lp nil), `x / 2^k` as
%% `x * 2^-k` (with a fresh constant from tmp) or `x * 2.0` as `x + x`. Returns `(acc cm tmp)` with the replacement
%% prepended to the reversed list acc, or nil when the instruction stays.
xa_air_opt_kb_f64_rw_bin(Ins, Opstr, D, A, B, Cm, Valtbl, Tmp, Acc, Lp) ->
    Ca = xa_air_opt_kb_f64_opnd(A, Cm),
    Cb = xa_air_opt_kb_f64_opnd(B, Cm),
    Dsts = xa_air_inst_dsts(Ins),
    Isrc = xa_air_inst_src(Ins),
    Fv = case (al_truthy(Lp) orelse (Ca =:= nil orelse Ca =:= []) orelse (Cb =:= nil orelse Cb =:= [])) of
        true -> nil;
        false -> xa_air_opt_kb_f64_bin(Opstr, Ca, Cb)
    end,
    Rb = case ((not (Fv =:= nil orelse Fv =:= [])) orelse
        (Cb =:= nil orelse Cb =:= []) orelse
        (not (Opstr =:= "l.fdiv"))) of
        true -> nil;
        false -> xa_air_opt_kb_f64_recip_pow2(Cb)
    end,
    case (not (Fv =:= nil orelse Fv =:= [])) of
        true -> [al_cons(xa_air_opt_kb_f64_const_inst(Dsts, Fv, Isrc), Acc), al_put(Cm, D, Fv), Tmp];
        false -> case (not (Rb =:= nil orelse Rb =:= [])) of
            true -> Fr = xa_air_opt_fresh_var("kf_", Tmp, Valtbl),
            [
                [xa_air_mk_inst(
                    Dsts,
                    "l.fmul",
                    [A, [var, al_car(Fr)]],
                    xa_air_inst_facts(Ins),
                    Isrc,
                    xa_air_inst_attrs(Ins)
                ) | al_cons(xa_air_opt_kb_f64_const_inst([[al_car(Fr), "f64"]], Rb, Isrc), Acc)],
                Cm,
                al_cdr(Fr)
            ];
            false -> case (not (Opstr =:= "l.fmul")) of
                true -> nil;
                false -> case ((not (Cb =:= nil orelse Cb =:= [])) andalso (Cb == xa_air_opt_kb_f64_two_bits())) of
                    true -> [
                        al_cons(xa_air_mk_inst(Dsts, "l.fadd", [A, A], xa_air_inst_facts(Ins), Isrc, xa_air_inst_attrs(Ins)), Acc),
                        Cm,
                        Tmp
                    ];
                    false -> case ((not (Ca =:= nil orelse Ca =:= [])) andalso (Ca == xa_air_opt_kb_f64_two_bits())) of
                        true -> [
                            al_cons(xa_air_mk_inst(Dsts, "l.fadd", [B, B], xa_air_inst_facts(Ins), Isrc, xa_air_inst_attrs(Ins)), Acc),
                            Cm,
                            Tmp
                        ];
                        false -> nil
                    end
                end
            end
        end
    end.

%% Rewrite of one instruction (see xa-air-opt-kb-f64-rw-bin; `l.fsqrt` folds outside loops, `l.fcmp` anywhere).
%% Returns `(acc cm tmp)` or nil when the instruction stays.
xa_air_opt_kb_f64_rw(Ins, Cm, Valtbl, Tmp, Acc, Lp) ->
    Ds = xa_air_inst_dsts(Ins),
    Dn = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
        true -> xa_air_v_dst_name(al_car(Ds));
        false -> nil
    end,
    Dty = case (Dn =:= nil orelse Dn =:= []) of
        true -> "";
        false -> al_str(xa_air_v_dst_type(al_car(Ds)))
    end,
    Op = xa_air_inst_op(Ins),
    Opstr = case is_list(Op) of
        true -> Op;
        false -> al_str(Op)
    end,
    Args = xa_air_inst_args(Ins),
    Na = xa_list_len(Args),
    case ((Dn =:= nil orelse Dn =:= []) orelse
        (al_len(Opstr) < 6) orelse
        (not (al_at(Opstr, 2) =:= 102)) orelse
        (not al_truthy(xa_air_opt_kb_f64_op_p(Opstr)))) of
        true -> nil;
        false -> case (Opstr =:= "l.fcmp") of
            true -> Tv = case ((Dty =:= "b1") andalso
                (Na =:= 3) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') andalso
                (not al_null(xa_air_opt_kb_f64_opnd(al_nth(1, Args), Cm))) andalso
                (not al_null(xa_air_opt_kb_f64_opnd(al_nth(2, Args), Cm)))) of
                true ->
                    xa_air_opt_kb_f64_cmp(
                        al_str(xa_air_v_op_arg1(al_car(Args))),
                        xa_air_opt_kb_f64_opnd(al_nth(1, Args), Cm),
                        xa_air_opt_kb_f64_opnd(al_nth(2, Args), Cm)
                    );
                false -> nil
            end,
            case (Tv =:= nil orelse Tv =:= []) of
                true -> nil;
                false ->
                    [
                        al_cons(xa_air_opt_l_b1_fold_inst(
                            Ds,
                            xa_air_inst_src(Ins),
                            xa_air_inst_attrs(Ins),
                            (Tv =:= '$alien:sym:true')
                        ), Acc),
                        Cm,
                        Tmp
                    ]
            end;
            false -> case (not (Dty =:= "f64")) of
                true -> nil;
                false -> case (Opstr =:= "l.fsqrt") of
                    true -> Ca = case ((Na =:= 1) andalso (not al_truthy(Lp))) of
                        true -> xa_air_opt_kb_f64_opnd(al_car(Args), Cm);
                        false -> nil
                    end,
                    Fv = case (Ca =:= nil orelse Ca =:= []) of
                        true -> nil;
                        false -> xa_air_opt_kb_f64_sqrt(Ca)
                    end,
                    case (Fv =:= nil orelse Fv =:= []) of
                        true -> nil;
                        false -> [al_cons(xa_air_opt_kb_f64_const_inst(Ds, Fv, xa_air_inst_src(Ins)), Acc), al_put(Cm, Dn, Fv), Tmp]
                    end;
                    false -> case (Na =:= 2) of
                        true -> xa_air_opt_kb_f64_rw_bin(Ins, Opstr, Dn, al_car(Args), al_nth(1, Args), Cm, Valtbl, Tmp, Acc, Lp);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Rewrites insts[i..n) under cm (lp: the block lies on a cycle); returns `(insts-or-nil cm tmp)`, the new vector
%% being nil when nothing changed.
% -spec xa_air_opt_kb_f64_rw_insts(list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_kb_f64_rw_insts(Insts, I, N, Cm, Valtbl, Tmp, Acc, Chg, Lp) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> nil
                end,
                Cm,
                Tmp
            ];
        false ->
            Ins = al_at(Insts, I),
            R = xa_air_opt_kb_f64_rw(Ins, Cm, Valtbl, Tmp, Acc, Lp),
            case (R =:= nil orelse R =:= []) of
                true -> xa_air_opt_kb_f64_rw_insts(Insts, al_wrap((I + 1)), N, Cm, Valtbl, Tmp, al_cons(Ins, Acc), Chg, Lp);
                false ->
                    xa_air_opt_kb_f64_rw_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        al_nth(1, R),
                        Valtbl,
                        al_nth(2, R),
                        al_car(R),
                        true,
                        Lp
                    )
            end
    end.

%% True when insts[i..n) hold an `f64` arithmetic op or square root whose operands are all constants under cm (a
%% fold candidate).
% -spec xa_air_opt_kb_f64_cc_p(list(), integer(), integer(), any()) -> any().
xa_air_opt_kb_f64_cc_p(Insts, I, N, Cm) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Opstr = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            case (al_truthy(xa_air_opt_kb_f64_op_p(Opstr)) andalso
                (not (Opstr =:= "l.fcmp")) andalso
                (is_list(Args) andalso Args =/= []) andalso
                (not al_null(xa_air_opt_kb_f64_opnd(al_car(Args), Cm))) andalso
                (al_null(al_cdr(Args)) orelse (not al_null(xa_air_opt_kb_f64_opnd(al_nth(1, Args), Cm))))) of
                true -> true;
                false -> xa_air_opt_kb_f64_cc_p(Insts, al_wrap((I + 1)), N, Cm)
            end
    end.

%% Rewrites the reachable blocks in reverse post-order, so a constant folded in a dominator feeds its users; returns
%% the block index -> rewritten block map. Arithmetic folds only in blocks off every cycle: inside a loop, LICM already
%% computes an invariant constant expression once in the preheader, while a folded constant becomes an optional move
%% that LICM's register-pressure budget may keep in the loop, rematerialized on every iteration.
% -spec xa_air_opt_kb_f64_rw_blks(any(), list(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_kb_f64_rw_blks(Rpo, Blocks, Blkidx, Cm, Valtbl, Tmp, BlksM) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> BlksM;
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Lp = case al_truthy(xa_air_opt_kb_f64_cc_p(Insts, 0, al_len(Insts), Cm)) of
                true ->
                    xa_air_opt_licm_sink_cyc_p(xa_air_opt_blk_succs_opt(Blk, Blkidx, nil), B, -1, #{}, Blocks, Blkidx);
                false -> nil
            end,
            R = xa_air_opt_kb_f64_rw_insts(Insts, 0, al_len(Insts), Cm, Valtbl, Tmp, nil, nil, Lp),
            xa_air_opt_kb_f64_rw_blks(
                al_cdr(Rpo),
                Blocks,
                Blkidx,
                al_nth(1, R),
                Valtbl,
                al_nth(2, R),
                case al_null(al_car(R)) of
                    true -> BlksM;
                    false ->
                        al_put(BlksM, al_car(Rpo), xa_air_mk_blk(
                    xa_air_blk_id(Blk),
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    al_car(R),
                    xa_air_blk_term(Blk),
                    xa_air_blk_attrs(Blk)
                ))
                end
            )
    end.

%% Exact f64 constant folding and strength reduction over one `loop-opt` function (see the section header): returns
%% the rebuilt function, or fn itself when it has no `f64` constant feeding a rewritable float op.
xa_air_opt_kb_f64_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    Sc = case ((Nb =:= 0) orelse (not al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(Fn), "loop-opt")))) of
        true -> nil;
        false -> xa_air_opt_kb_f64_scan(Blocks, 0, Nb, #{}, nil)
    end,
    case ((Sc =:= nil orelse Sc =:= []) orelse al_null(al_cdr(Sc)) orelse (al_len(al_car(Sc)) =:= 0)) of
        true -> Fn;
        false ->
            Blkidx = xa_air_fn_blkidx(Fn),
            Rpo = al_car(xa_air_opt_blks_rpo_opt(Blocks, Blkidx, xa_air_opt_has_handler_p(Blocks, 0, Nb))),
            Bm = xa_air_opt_kb_f64_rw_blks(Rpo, Blocks, Blkidx, al_car(Sc), xa_air_fn_valtbl(Fn), 0, #{}),
            case (al_len(Bm) =:= 0) of
                true -> Fn;
                false -> xa_air_opt_rebuild_fn_bi(Fn, xa_air_opt_h_merge_blks(Blocks, 0, Nb, Bm, nil), Blkidx)
            end
    end.

%% Non-NaN bit patterns the f64 self-test round-trips: both zeros, the smallest and largest positive subnormals,
%% the smallest normal, +-1.0, 0.1, 1e-300, 2^1023, +-DBL_MAX, both infinities and the smallest negative subnormal.
xa_air_opt_kb_f64_st_pats() ->
    [
        0,
        -9223372036854775808,
        1,
        4503599627370495,
        4503599627370496,
        4607182418800017408,
        -4616189618054758400,
        4591870180066957722,
        118622047889322841,
        9214364837600034816,
        9218868437227405311,
        -4503599627370497,
        9218868437227405312,
        -4503599627370496,
        -9223372036854775807
    ].

%% NaN bit patterns (quiet, signaling, negative quiet, all ones): none may decode or fold.
xa_air_opt_kb_f64_st_nans() ->
    [9221120237041090560, 9218868437227405313, -2251799813685248, -1].

%% Failing pattern of a list whose decode and re-encode is not the identity, or nil.
xa_air_opt_kb_f64_st_rt(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            V = xa_air_opt_kb_f64_of_bits(al_car(Ps)),
            ((not (V =:= nil orelse V =:= [])) andalso (xa_be_a64_f64_to_bits(V) == al_car(Ps)))
        end) of
            true -> xa_air_opt_kb_f64_st_rt(al_cdr(Ps));
            false -> al_car(Ps)
        end
    end.

%% True when no pattern of the list decodes (all are NaNs).
xa_air_opt_kb_f64_st_nan_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_null(xa_air_opt_kb_f64_of_bits(al_car(Ps))) of
            true -> xa_air_opt_kb_f64_st_nan_p(al_cdr(Ps));
            false -> nil
        end
    end.

%% Pattern of +-2^k for -1074 <= k <= 1023 (negative when neg).
% -spec xa_air_opt_kb_f64_st_pow2(integer(), any()) -> any().
xa_air_opt_kb_f64_st_pow2(K, Neg) ->
    M = case (K >= -1022) of
        true -> (al_wrap((K + 1023)) * xa_air_opt_kb_f64_p52());
        false -> xa_air_opt_kb_pow2(al_wrap((K + 1074)))
    end,
    case al_truthy(Neg) of
        true -> (M - xa_air_opt_kb_two63());
        false -> M
    end.

%% True when, for every x pattern, x / c and x * c' have equal bits, x * 2 equals x + x, and c' is 1/c for c = +-2^k.
xa_air_opt_kb_f64_st_ident_p(Xs, C, Rc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> X = xa_air_opt_kb_f64_of_bits(al_car(Xs)),
        Cv = xa_air_opt_kb_f64_of_bits(C),
        Rv = xa_air_opt_kb_f64_of_bits(Rc),
        case (xa_be_a64_f64_to_bits((X / Cv)) == xa_be_a64_f64_to_bits((X * Rv))) of
            true ->
                case (xa_be_a64_f64_to_bits((X * 2.0)) == xa_be_a64_f64_to_bits((X + X))) of
                    true ->
                        xa_air_opt_kb_f64_st_ident_p(al_cdr(Xs), C, Rc);
                    false -> nil
                end;
            false -> nil
        end
    end.

%% True when every exponent k of ks (and -k) has a reciprocal pattern 2^-k that also satisfies the identities.
xa_air_opt_kb_f64_st_recip_p(Ks, Neg) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> C = xa_air_opt_kb_f64_st_pow2(al_car(Ks), Neg),
        Rc = xa_air_opt_kb_f64_recip_pow2(C),
        case (not (Rc =:= nil orelse Rc =:= [])) of
            true ->
                case (Rc == xa_air_opt_kb_f64_st_pow2(al_wrap((0 - al_car(Ks))), Neg)) of
                    true ->
                        case al_truthy(xa_air_opt_kb_f64_st_ident_p(xa_air_opt_kb_f64_st_pats(), C, Rc)) of
                            true ->
                                xa_air_opt_kb_f64_st_recip_p(al_cdr(Ks), Neg);
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> nil
        end
    end.

%% Fixture functions of the f64 folding self-test: reducible and irreducible divisions, doubling, constant folds
%% (finite, subnormal, overflowing, signed-zero) and NaN-producing operations that must stay, and a folded compare.
xa_air_opt_kb_f64_st_src() ->
    ("(air-module kbf_st\n" ++ "  (func kbf_div ((x f64)) -> (f64)\n" ++ "    (attrs loop-opt)\n" ++ "    (block entry ((x f64))\n" ++ "      (= (c2 f64) (l.bitcast (type f64) (i 4611686018427387904)))\n" ++ "      (= (q1 f64) (l.fdiv x c2))\n" ++ "      (= (cq f64) (l.bitcast (type f64) (i -4625196817309499392)))\n" ++ "      (= (q2 f64) (l.fdiv q1 cq))\n" ++ "      (= (c3 f64) (l.bitcast (type f64) (i 4613937818241073152)))\n" ++ "      (= (q3 f64) (l.fdiv q2 c3))\n" ++ "      (= (cb f64) (l.bitcast (type f64) (i 9214364837600034816)))\n" ++ "      (= (q4 f64) (l.fdiv q3 cb))\n" ++ "      (= (cs f64) (l.bitcast (type f64) (i 2251799813685248)))\n" ++ "      (= (q5 f64) (l.fdiv q4 cs))\n" ++ "      (= (cz f64) (l.bitcast (type f64) (i -9223372036854775808)))\n" ++ "      (= (q6 f64) (l.fdiv q5 cz))\n" ++ "      (= (q7 f64) (l.fdiv c2 q6))\n" ++ "      (ret q7)))\n" ++ "  (func kbf_mul ((x f64)) -> (f64)\n" ++ "    (attrs loop-opt)\n" ++ "    (block entry ((x f64))\n" ++ "      (= (c2 f64) (l.bitcast (type f64) (i 4611686018427387904)))\n" ++ "      (= (m1 f64) (l.fmul x c2))\n" ++ "      (= (m2 f64) (l.fmul c2 m1))\n" ++ "      (= (c3 f64) (l.bitcast (type f64) (i 4613937818241073152)))\n" ++ "      (= (m3 f64) (l.fmul m2 c3))\n" ++ "      (ret m3)))\n" ++ "  (func kbf_fold () -> (f64)\n" ++ "    (attrs loop-opt)\n" ++ "    (block entry ()\n" ++ "      (= (a f64) (l.bitcast (type f64) (i 4609434218613702656)))\n" ++ "      (= (b f64) (l.bitcast (type f64) (i 4611686018427387904)))\n" ++ "      (= (c f64) (l.bitcast (type f64) (i 4613937818241073152)))\n" ++ "      (= (p f64) (l.fmul b c))\n" ++ "      (= (s f64) (l.fadd a p))\n" ++ "      (= (o1 f64) (l.bitcast (type f64) (i 4591870180066957722)))\n" ++ "      (= (o2 f64) (l.bitcast (type f64) (i 4596373779694328218)))\n" ++ "      (= (o3 f64) (l.fadd o1 o2))\n" ++ "      (= (g f64) (l.bitcast (type f64) (i 4612248968380809216)))\n" ++ "      (= (sq f64) (l.fsqrt g))\n" ++ "      (= (d f64) (l.fdiv s sq))\n" ++ "      (= (e f64) (l.fsub d o3))\n" ++ "      (ret e)))\n" ++ "  (func kbf_edge () -> (f64)\n" ++ "    (attrs loop-opt)\n" ++ "    (block entry ()\n" ++ "      (= (mn f64) (l.bitcast (type f64) (i 4503599627370496)))\n" ++ "      (= (c4 f64) (l.bitcast (type f64) (i 4616189618054758400)))\n" ++ "      (= (sn f64) (l.fdiv mn c4))\n" ++ "      (= (h f64) (l.bitcast (type f64) (i 9094988921128908188)))\n" ++ "      (= (ov f64) (l.fmul h h))\n" ++ "      (= (nz f64) (l.bitcast (type f64) (i -9223372036854775808)))\n" ++ "      (= (zz f64) (l.fadd nz nz))\n" ++ "      (= (z f64) (l.bitcast (type f64) (i 0)))\n" ++ "      (= (nn f64) (l.fdiv z z))\n" ++ "      (= (iv f64) (l.bitcast (type f64) (i 9218868437227405312)))\n" ++ "      (= (ni f64) (l.fsub iv iv))\n" ++ "      (= (m1 f64) (l.bitcast (type f64) (i -4616189618054758400)))\n" ++ "      (= (sr f64) (l.fsqrt m1))\n" ++ "      (= (qn f64) (l.bitcast (type f64) (i 9221120237041090561)))\n" ++ "      (= (pn f64) (l.fadd qn z))\n" ++ "      (= (t1 f64) (l.fadd sn ov))\n" ++ "      (= (t2 f64) (l.fadd t1 zz))\n" ++ "      (= (t3 f64) (l.fadd t2 nn))\n" ++ "      (= (t4 f64) (l.fadd t3 ni))\n" ++ "      (= (t5 f64) (l.fadd t4 sr))\n" ++ "      (= (t6 f64) (l.fadd t5 pn))\n" ++ "      (ret t6)))\n" ++ "  (func kbf_cmp () -> (i64)\n" ++ "    (attrs loop-opt)\n" ++ "    (block entry ()\n" ++ "      (= (a f64) (l.bitcast (type f64) (i 4609434218613702656)))\n" ++ "      (= (b f64) (l.bitcast (type f64) (i 4611686018427387904)))\n" ++ "      (= (k1 b1) (l.fcmp (sym olt) a b))\n" ++ "      (= (k2 b1) (l.fcmp (sym oge) a b))\n" ++ "      (= (one i64) (l.add (i 1) (i 0)))\n" ++ "      (= (two i64) (l.add (i 2) (i 0)))\n" ++ "      (br k1 yes no))\n" ++ "    (block yes () (ret one))\n" ++ "    (block no () (ret two))))\n").

%% Number of instructions of function fname in module m whose op is op, after xa-air-opt-kb-f64-fn.
% -spec xa_air_opt_kb_f64_st_ops(any(), any(), any()) -> integer().
xa_air_opt_kb_f64_st_ops(M, Fname, Op) ->
    Fn = xa_air_opt_licm_st_find_fn(M, Fname),
    case (Fn =:= nil orelse Fn =:= []) of
        true -> -1;
        false ->
            Bs = xa_air_fn_blocks(Fn),
            xa_air_opt_kb_st_count_op(Bs, 0, al_len(Bs), Op, 0)
    end.

%% Constant pattern now defining dn in function fname of module m, or nil when dn is not an `f64` constant.
xa_air_opt_kb_f64_st_bits(M, Fname, Dn) ->
    Ins = xa_air_opt_kb_st_def(M, Fname, Dn),
    case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false -> xa_air_opt_kb_f64_const_of(Ins, al_str(xa_air_inst_op(Ins)))
    end.

%% True when an instruction of function fname multiplies by an `f64` constant of pattern bits.
xa_air_opt_kb_f64_st_mul_by_p(M, Fname, Bits) ->
    Fn = xa_air_opt_licm_st_find_fn(M, Fname),
    case (not (Fn =:= nil orelse Fn =:= [])) of
        true ->
            xa_air_opt_kb_f64_st_mul_insts_p(
                xa_air_blk_insts(al_at(xa_air_fn_blocks(Fn), 0)),
                0,
                M,
                Fname,
                Bits
            );
        false -> nil
    end.

%% xa-air-opt-kb-f64-st-mul-by-p over insts[i..].
% -spec xa_air_opt_kb_f64_st_mul_insts_p(list(), integer(), any(), any(), any()) -> any().
xa_air_opt_kb_f64_st_mul_insts_p(Insts, I, M, Fname, Bits) ->
    case (I >= al_len(Insts)) of
        true -> nil;
        false -> case ((al_str(xa_air_inst_op(al_at(Insts, I))) =:= "l.fmul") andalso
            al_truthy(begin
                A1 = al_nth(1, xa_air_inst_args(al_at(Insts, I))),
                ((xa_air_v_op_tag(A1) =:= var) andalso
                    (xa_air_opt_kb_f64_st_bits(M, Fname, xa_air_v_op_arg1(A1)) =:= Bits))
            end)) of
            true -> true;
            false -> xa_air_opt_kb_f64_st_mul_insts_p(Insts, al_wrap((I + 1)), M, Fname, Bits)
        end
    end.

%% f64 folding self-test: exact pattern decoding, the reciprocal rule and its identities on the host's own IEEE-754
%% arithmetic (signed zeros, subnormals, DBL_MAX and infinities included), and the fixture's rewrites. Returns the
%% failing check names.
xa_air_opt_kb_f64_selftest() ->
    Pr = xa_air_parse_str(xa_air_opt_kb_f64_st_src()),
    M0 = case al_truthy(xa_air_err_p(Pr)) of
        true -> nil;
        false -> al_cdr(Pr)
    end,
    M = case (M0 =:= nil orelse M0 =:= []) of
        true -> nil;
        false ->
            xa_air_mk_mod(
                xa_air_mod_name(M0),
                xa_air_mod_data(M0),
                xa_air_opt_kb_f64_st_fns(xa_air_mod_funcs(M0), nil),
                xa_air_mod_attrs(M0)
            )
    end,
    Ks = [1, 2, 3, 100, 1022, 0],
    case (M =:= nil orelse M =:= []) of
        true -> ["kbf-parse"];
        false ->
            xa_air_opt_licm_st_fails(
                [
                    xa_air_opt_kb_st_check(
                        al_null(xa_air_opt_kb_f64_st_rt(xa_air_opt_kb_f64_st_pats())),
                        "kbf-roundtrip"
                    ),
                    xa_air_opt_kb_st_check(xa_air_opt_kb_f64_st_nan_p(xa_air_opt_kb_f64_st_nans()), "kbf-nan-no-decode"),
                    xa_air_opt_kb_st_check(
                        case al_truthy(xa_air_opt_kb_f64_st_recip_p(Ks, nil)) of
                            true ->
                                case al_truthy(xa_air_opt_kb_f64_st_recip_p(Ks, true)) of
                                    true ->
                                        case al_truthy(xa_air_opt_kb_f64_st_recip_p([-1, -3, -100, -1022], nil)) of
                                            true ->
                                                xa_air_opt_kb_f64_st_recip_p([-1, -3, -100, -1022], true);
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        "kbf-recip-identities"
                    ),
                    xa_air_opt_kb_st_check(
                        (al_null(xa_air_opt_kb_f64_recip_pow2(9214364837600034816)) andalso
                            al_null(xa_air_opt_kb_f64_recip_pow2(2251799813685248)) andalso
                            al_null(xa_air_opt_kb_f64_recip_pow2(4613937818241073152)) andalso
                            al_null(xa_air_opt_kb_f64_recip_pow2(-9223372036854775808)) andalso
                            al_null(xa_air_opt_kb_f64_recip_pow2(9218868437227405312))),
                        "kbf-recip-rejects"
                    ),
                    xa_air_opt_kb_st_check((not al_null(al_car(xa_air_verify_mod(M0)))), "kbf-fixture-verify"),
                    xa_air_opt_kb_st_check((not al_null(al_car(xa_air_verify_mod(M)))), "kbf-out-verify"),
                    xa_air_opt_kb_st_check(
                        case (xa_air_opt_kb_f64_st_ops(M, "kbf_div", "l.fdiv") =:= 5) of
                            true ->
                                case (xa_air_opt_kb_f64_st_ops(M, "kbf_div", "l.fmul") =:= 2) of
                                    true ->
                                        case al_truthy(xa_air_opt_kb_f64_st_mul_by_p(M, "kbf_div", 4602678819172646912)) of
                                            true ->
                                                xa_air_opt_kb_f64_st_mul_by_p(M, "kbf_div", -4607182418800017408);
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        "kbf-div-pow2"
                    ),
                    xa_air_opt_kb_st_check(
                        ((xa_air_opt_kb_f64_st_ops(M, "kbf_mul", "l.fadd") =:= 2) andalso
                            (xa_air_opt_kb_f64_st_ops(M, "kbf_mul", "l.fmul") =:= 1)),
                        "kbf-mul2-add"
                    ),
                    xa_air_opt_kb_st_check(
                        ((xa_air_opt_kb_f64_st_bits(M, "kbf_fold", "s") =:= 4620130267728707584) andalso
                            (xa_air_opt_kb_f64_st_bits(M, "kbf_fold", "o3") =:= 4599075939470750516) andalso
                            (xa_air_opt_kb_f64_st_bits(M, "kbf_fold", "sq") =:= 4609434218613702656) andalso
                            (xa_air_opt_kb_f64_st_bits(M, "kbf_fold", "e") =:= 4616977747989548237)),
                        "kbf-fold-chain"
                    ),
                    xa_air_opt_kb_st_check(
                        ((xa_air_opt_kb_f64_st_bits(M, "kbf_edge", "sn") =:= 1125899906842624) andalso
                            (xa_air_opt_kb_f64_st_bits(M, "kbf_edge", "ov") =:= 9218868437227405312) andalso
                            (xa_air_opt_kb_f64_st_bits(M, "kbf_edge", "zz") =:= -9223372036854775808) andalso
                            al_null(xa_air_opt_kb_f64_st_bits(M, "kbf_edge", "nn")) andalso
                            al_null(xa_air_opt_kb_f64_st_bits(M, "kbf_edge", "ni")) andalso
                            al_null(xa_air_opt_kb_f64_st_bits(M, "kbf_edge", "sr")) andalso
                            al_null(xa_air_opt_kb_f64_st_bits(M, "kbf_edge", "pn"))),
                        "kbf-fold-edges"
                    ),
                    xa_air_opt_kb_st_check(
                        case al_truthy(xa_air_opt_kb_st_folded_p(M, "kbf_cmp", "k1")) of
                            true ->
                                xa_air_opt_kb_st_folded_p(M, "kbf_cmp", "k2");
                            false -> nil
                        end,
                        "kbf-fcmp-fold"
                    )
                ],
                nil
            )
    end.

%% xa-air-opt-kb-f64-fn over a function list.
xa_air_opt_kb_f64_st_fns(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_kb_f64_st_fns(al_cdr(Fns), al_cons(xa_air_opt_kb_f64_fn(al_car(Fns)), Acc))
    end.

%% Key of the struct shape proof list of SSA value `v` in the known-struct map.
xa_air_opt_kb_sp_key(V) ->
    (V ++ " sp").

%% Known-struct map (FBIP slot 2) of lowering state `st`, or nil.
xa_air_opt_kb_sp_km(St) ->
    xa_air_l_nth_or_nil(xa_air_l_st_fbip(St), 2).

%% Store `val` under key `k` of the known-struct map of `st`.
xa_air_opt_kb_sp_put(K, Val, St) ->
    xa_air_l_st_set_fbip_at(St, 2, xa_sb_put(K, Val, xa_air_opt_kb_sp_km(St))).

%% First `n` elements of list `xs` (prepended to `acc` in reverse, then restored).
% -spec xa_air_opt_kb_sp_take(any(), integer(), any()) -> any().
xa_air_opt_kb_sp_take(Xs, N, Acc) ->
    case ((not (is_list(Xs) andalso Xs =/= [])) orelse (N =< 0)) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_kb_sp_take(al_cdr(Xs), al_wrap((N - 1)), al_cons(al_car(Xs), Acc))
    end.

%% Record proof `(kind nf tag c f)` for SSA value `v`, keeping its 8 newest proofs.
xa_air_opt_kb_sp_add(V, Kind, Nf, Tag, C, F, St) ->
    case ((not is_list(V)) orelse (not is_number(Nf)) orelse (not is_list(Tag))) of
        true -> St;
        false ->
            Old = xa_sb_get_val(xa_air_opt_kb_sp_key(V), xa_air_opt_kb_sp_km(St)),
            xa_air_opt_kb_sp_put(
                xa_air_opt_kb_sp_key(V),
                al_cons([Kind, Nf, Tag, C, F], xa_air_opt_kb_sp_take(Old, 7, nil)),
                St
            )
    end.

%% True when the string `s` is a member of list `xs`.
xa_air_opt_kb_sp_mem_p(S, Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (al_car(Xs) =:= S) of
            true -> true;
            false -> xa_air_opt_kb_sp_mem_p(S, al_cdr(Xs))
        end
    end.

%% Block names the `blk-ref` operands of `args` name, directly or one level down (`sw-arm`), prepended to `acc`.
xa_air_opt_kb_sp_refs(Args, Acc) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> Acc;
        false ->
            A = al_car(Args),
            xa_air_opt_kb_sp_refs(
                al_cdr(Args),
                case (not (is_list(A) andalso A =/= [])) of
                    true -> Acc;
                    false -> case (al_car(A) =:= 'blk-ref') of
                        true -> case is_list(al_nth(1, A)) of
                            true -> al_cons(al_nth(1, A), Acc);
                            false -> Acc
                        end;
                        false -> xa_air_opt_kb_sp_refs1(A, Acc)
                    end
                end
            )
    end.

%% Block names of the `blk-ref` elements of the operand list `xs`, prepended to `acc`.
xa_air_opt_kb_sp_refs1(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> case (al_pairp(al_car(Xs)) andalso
            (al_car(al_car(Xs)) =:= 'blk-ref') andalso
            is_list(al_nth(1, al_car(Xs)))) of
            true -> xa_air_opt_kb_sp_refs1(al_cdr(Xs), al_cons(al_nth(1, al_car(Xs)), Acc));
            false -> xa_air_opt_kb_sp_refs1(al_cdr(Xs), Acc)
        end
    end.

%% Successor names of a finished block `(name params insts term attrs)`: its terminator's and instructions' block refs.
xa_air_opt_kb_sp_succs(Fblk) ->
    Term = al_nth(3, Fblk),
    xa_air_opt_kb_sp_inst_refs(
        al_nth(2, Fblk),
        case (not (Term =:= nil orelse Term =:= [])) of
            true -> xa_air_opt_kb_sp_refs(xa_air_term_args(Term), nil);
            false -> nil
        end
    ).

%% Block refs of every instruction operand list in `insts`, prepended to `acc`.
xa_air_opt_kb_sp_inst_refs(Insts, Acc) ->
    case (not (is_list(Insts) andalso Insts =/= [])) of
        true -> Acc;
        false ->
            xa_air_opt_kb_sp_inst_refs(
                al_cdr(Insts),
                xa_air_opt_kb_sp_refs(xa_air_inst_args(al_car(Insts)), Acc)
            )
    end.

%% Add block `name` as a predecessor of every name in `ss` in map `pm`.
xa_air_opt_kb_sp_add_preds(Ss, Name, Pm) ->
    case (not (is_list(Ss) andalso Ss =/= [])) of
        true -> Pm;
        false ->
            xa_air_opt_kb_sp_add_preds(
                al_cdr(Ss),
                Name,
                al_put(Pm, al_car(Ss), al_cons(Name, maps:get(al_car(Ss), Pm, nil)))
            )
    end.

%% Fold finished blocks `fbs` into `(pm . hm)`: predecessor map and handler-block set.
xa_air_opt_kb_sp_cfg_add(Fbs, Pm, Hm) ->
    case (not (is_list(Fbs) andalso Fbs =/= [])) of
        true -> al_cons(Pm, Hm);
        false ->
            Fb = al_car(Fbs),
            xa_air_opt_kb_sp_cfg_add(
                al_cdr(Fbs),
                xa_air_opt_kb_sp_add_preds(xa_air_opt_kb_sp_succs(Fb), al_car(Fb), Pm),
                case al_truthy(xa_air_opt_kb_sp_mem_p("handler", al_nth(4, Fb))) of
                    true -> al_put(Hm, al_car(Fb), true);
                    false -> Hm
                end
            )
    end.

%% Blocks of the finished-block list `fbs` in front of the cell `head`, and whether `head` was reached: `(hit . new)`.
xa_air_opt_kb_sp_new_blks(Fbs, Head, Acc) ->
    case (Fbs =:= Head) of
        true -> al_cons(true, Acc);
        false -> case (not (is_list(Fbs) andalso Fbs =/= [])) of
            true -> al_cons(nil, Acc);
            false -> xa_air_opt_kb_sp_new_blks(al_cdr(Fbs), Head, al_cons(al_car(Fbs), Acc))
        end
    end.

%% CFG summary `(head pm hm)` of the finished blocks of `st`, extended from the cached one: `(cfg . st)`.
xa_air_opt_kb_sp_cfg(St) ->
    Fbs = xa_air_l_st_fblks(St),
    C = xa_sb_get_val(" sp-cfg", xa_air_opt_kb_sp_km(St)),
    case ((is_list(C) andalso C =/= []) andalso (al_car(C) =:= Fbs)) of
        true -> al_cons(C, St);
        false ->
            Nw = xa_air_opt_kb_sp_new_blks(
                Fbs,
                case (is_list(C) andalso C =/= []) of
                    true -> al_car(C);
                    false -> nil
                end,
                nil
            ),
            Keep = case (is_list(C) andalso C =/= []) of true -> al_car(Nw); false -> nil end,
            R = xa_air_opt_kb_sp_cfg_add(
                al_cdr(Nw),
                case al_truthy(Keep) of
                    true -> al_nth(1, C);
                    false -> #{}
                end,
                case al_truthy(Keep) of
                    true -> al_nth(2, C);
                    false -> #{}
                end
            ),
            Nc = [Fbs, al_car(R), al_cdr(R)],
            al_cons(Nc, xa_air_opt_kb_sp_put(" sp-cfg", Nc, St))
    end.

%% Push the names `ps` onto worklist `wl`, skipping `skip`.
xa_air_opt_kb_sp_push(Ps, Skip, Wl) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Wl;
        false -> case (al_car(Ps) =:= Skip) of
            true -> xa_air_opt_kb_sp_push(al_cdr(Ps), Skip, Wl);
            false -> xa_air_opt_kb_sp_push(al_cdr(Ps), Skip, al_cons(al_car(Ps), Wl))
        end
    end.

%% Backward walk from worklist `wl`: true when every path from `entry` into it crosses the edge `c -> f` (any edge
%% into `f` when `c` is nil); fails on `entry`, a handler, a block without predecessors or exhausted fuel.
% -spec xa_air_opt_kb_sp_walk(any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_kb_sp_walk(Wl, Vis, C, F, Pm, Hm, Fuel) ->
    case (not (is_list(Wl) andalso Wl =/= [])) of
        true -> true;
        false -> case (Fuel =< 0) of
            true -> nil;
            false -> X = al_car(Wl),
            case maps:is_key(X, Vis) of
                true -> xa_air_opt_kb_sp_walk(al_cdr(Wl), Vis, C, F, Pm, Hm, Fuel);
                false -> case maps:is_key(X, Hm) of
                    true -> nil;
                    false -> case (X =:= F) of
                        true -> xa_air_opt_kb_sp_walk(
                            case (C =:= nil orelse C =:= []) of
                                true -> al_cdr(Wl);
                                false -> xa_air_opt_kb_sp_push(maps:get(X, Pm, nil), C, al_cdr(Wl))
                            end,
                            al_put(Vis, X, true),
                            C,
                            F,
                            Pm,
                            Hm,
                            al_wrap((Fuel - 1))
                        );
                        false -> case (X =:= "entry") of
                            true -> nil;
                            false -> case (not al_pairp(maps:get(X, Pm, nil))) of
                                true -> nil;
                                false -> xa_air_opt_kb_sp_walk(
                                    xa_air_opt_kb_sp_push(maps:get(X, Pm, nil), nil, al_cdr(Wl)),
                                    al_put(Vis, X, true),
                                    C,
                                    F,
                                    Pm,
                                    Hm,
                                    al_wrap((Fuel - 1))
                                )
                            end
                        end
                    end
                end
            end
        end
    end.

%% Whether proof scope `c`/`f` covers the open block of `st`: `(bool . st)`.
xa_air_opt_kb_sp_dom_p(C, F, St) ->
    B = xa_air_l_st_bname(St),
    case (C =:= all) of
        true -> al_cons(true, St);
        false -> case ((not is_list(B)) orelse
            (not is_list(F)) orelse
            al_truthy(xa_air_opt_kb_sp_mem_p("handler", xa_air_l_st_battrs(St)))) of
            true -> al_cons(nil, St);
            false -> case ((C =:= nil orelse C =:= []) andalso (B =:= F)) of
                true -> al_cons(true, St);
                false -> Cr = xa_air_opt_kb_sp_cfg(St),
                al_cons(xa_air_opt_kb_sp_walk([B], #{}, C, F, al_nth(1, al_car(Cr)), al_nth(2, al_car(Cr)), 256), al_cdr(Cr))
            end
        end
    end.

%% First proof in `ps` of kind `kind` (and shape `nf`/`tag` unless `nf` is nil) covering the open block: `(p . st)`.
xa_air_opt_kb_sp_find_loop(Ps, Kind, Nf, Tag, St) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> al_cons(nil, St);
        false ->
            P = al_car(Ps),
            case ((al_car(P) =:= Kind) andalso
                ((Nf =:= nil orelse Nf =:= []) orelse ((al_nth(1, P) =:= Nf) andalso (al_nth(2, P) =:= Tag)))) of
                true ->
                    Dr = xa_air_opt_kb_sp_dom_p(al_nth(3, P), al_nth(4, P), St),
                    case al_truthy(al_car(Dr)) of
                        true -> al_cons(P, al_cdr(Dr));
                        false -> xa_air_opt_kb_sp_find_loop(al_cdr(Ps), Kind, Nf, Tag, al_cdr(Dr))
                    end;
                false -> xa_air_opt_kb_sp_find_loop(al_cdr(Ps), Kind, Nf, Tag, St)
            end
    end.

%% First proof of SSA value `v` of kind `kind` covering the open block, as `(proof-or-nil . st)`.
xa_air_opt_kb_sp_find(V, Kind, Nf, Tag, St) ->
    case is_list(V) of
        true ->
            xa_air_opt_kb_sp_find_loop(
                xa_sb_get_val(xa_air_opt_kb_sp_key(V), xa_air_opt_kb_sp_km(St)),
                Kind,
                Nf,
                Tag,
                St
            );
        false -> al_cons(nil, St)
    end.

%% `(nf . tag)` of a nullable exact boxed struct guard descriptor `(opt (struct nf tag))`, else nil.
xa_air_opt_kb_sp_opt_struct(Gk) ->
    case ((is_list(Gk) andalso Gk =/= []) andalso (al_car(Gk) =:= opt)) of
        true ->
            D = xa_air_l_gk_opt_inner(Gk),
            case ((is_list(D) andalso D =/= []) andalso
                (al_car(D) =:= struct) andalso
                is_number(al_nth(1, D)) andalso
                is_list(al_nth(2, D))) of
                true -> al_cons(al_nth(1, D), al_nth(2, D));
                false -> nil
            end;
        false -> nil
    end.

%% `xa-air-l-finish-args` for a planned call: a covering `st` proof proves an -O2 accessor's argument (a temporary
%% `xa-air-l-sacc-key` entry), and an `sp-call` frame records the proofs the returning call yields.
xa_air_opt_kb_sp_call(Ctag, Cdata, Vnames, Env, Kstk, St) ->
    Cf = (Ctag =:= 'call-fn'),
    Sacc = case al_truthy(Cf) of
        true -> xa_air_l_nth_or_nil(Cdata, 8);
        false -> nil
    end,
    Obj = case ((is_list(Sacc) andalso Sacc =/= []) andalso
        (is_list(Vnames) andalso Vnames =/= []) andalso
        al_null(al_cdr(Vnames)) andalso
        is_list(al_car(Vnames))) of
        true -> al_car(Vnames);
        false -> nil
    end,
    Rgs = case al_truthy(Cf) of
        true -> xa_air_l_nth_or_nil(Cdata, 5);
        false -> nil
    end,
    Og = case ((is_list(Rgs) andalso Rgs =/= []) andalso al_null(al_cdr(Rgs))) of
        true -> xa_air_opt_kb_sp_opt_struct(al_car(Rgs));
        false -> nil
    end,
    case ((Obj =:= nil orelse Obj =:= []) andalso (Og =:= nil orelse Og =:= [])) of
        true -> xa_air_l_finish_args(Ctag, Cdata, Vnames, Env, Kstk, St);
        false ->
            Nf = case (Obj =:= nil orelse Obj =:= []) of
                true -> nil;
                false -> al_nth(1, Sacc)
            end,
            Tag = case (Obj =:= nil orelse Obj =:= []) of
                true -> nil;
                false -> al_nth(2, Sacc)
            end,
            Pr = case ((Obj =:= nil orelse Obj =:= []) orelse al_truthy(xa_air_l_sacc_proven_p(Obj, Nf, Tag, St))) of
                true -> al_cons(nil, St);
                false -> xa_air_opt_kb_sp_find(Obj, st, Nf, Tag, St)
            end,
            Tmp = (not al_null(al_car(Pr))),
            K = case (Obj =:= nil orelse Obj =:= []) of
                true -> nil;
                false -> xa_air_l_sacc_key(Obj)
            end,
            Prev = case al_truthy(Tmp) of
                true -> xa_sb_get_val(K, xa_air_opt_kb_sp_km(St));
                false -> nil
            end,
            St1 = case al_truthy(Tmp) of
                true -> xa_air_opt_kb_sp_put(K, al_cons(Nf, Tag), al_cdr(Pr));
                false -> al_cdr(Pr)
            end,
            xa_air_l_finish_args(
                Ctag,
                Cdata,
                Vnames,
                Env,
                al_cons(['sp-call', Obj, Nf, Tag, Tmp, Og, Prev], Kstk),
                St1
            )
    end.

%% Resume after a call planned by xa-air-opt-kb-sp-call: drop its temporary accessor proof, then record that the
%% accessor's argument is its struct where the call returned and that a `(? S)` guarded result is nil or an `S`.
xa_air_opt_kb_sp_call_done(Vres, Fr, Rem, St) ->
    Obj = al_nth(1, Fr),
    Og = al_nth(5, Fr),
    St1 = case al_truthy(al_nth(4, Fr)) of
        true -> xa_air_opt_kb_sp_put(xa_air_l_sacc_key(Obj), al_nth(6, Fr), St);
        false -> St
    end,
    B = xa_air_l_st_bname(St1),
    Ok = ((al_car(Vres) =:= ok) andalso is_list(B)),
    St2 = case (al_truthy(Ok) andalso is_list(Obj)) of
        true -> xa_air_opt_kb_sp_add(Obj, st, al_nth(2, Fr), al_nth(3, Fr), nil, B, St1);
        false -> St1
    end,
    St3 = case (al_truthy(Ok) andalso (is_list(Og) andalso Og =/= [])) of
        true -> xa_air_opt_kb_sp_add(al_nth(1, Vres), ost, al_car(Og), al_cdr(Og), all, nil, St2);
        false -> St2
    end,
    xa_air_l_cont(Vres, Rem, St3).

%% Before the branch on `(h.null? v)` closes the open block: a covering `ost` proof of `v` becomes an `st` proof on
%% the edge to the non-nil target `nn-b` (none when both targets coincide).
xa_air_opt_kb_sp_narrow(V, NnB, NilB, St) ->
    case ((not is_list(V)) orelse
        (NnB =:= NilB) orelse
        (not is_list(xa_air_l_st_bname(St))) orelse
        al_null(xa_sb_get_val(xa_air_opt_kb_sp_key(V), xa_air_opt_kb_sp_km(St)))) of
        true -> St;
        false ->
            Pr = xa_air_opt_kb_sp_find(V, ost, nil, nil, St),
            case al_null(al_car(Pr)) of
                true -> al_cdr(Pr);
                false ->
                    xa_air_opt_kb_sp_add(
                        V,
                        st,
                        al_nth(1, al_car(Pr)),
                        al_nth(2, al_car(Pr)),
                        xa_air_l_st_bname(St),
                        NnB,
                        al_cdr(Pr)
                    )
            end
    end.

%% `(nf . tag)` when `e` is the synthesized boxed struct shape test `(and (__xa_plain_vec_p p) (__xa_b_fx=
%% (__xa_b_vec-len p) K) (__xa_b_eq (__xa_b_vec-ref p 0) (quote TAG)))` of symbol `p` (nf = K - 1), else nil.
xa_air_opt_kb_sp_shape(E, P) ->
    case (al_truthy(xa_air_proper_list_p(E)) andalso
        (xa_list_len(E) =:= 4) andalso
        (al_car(E) =:= 'and')) of
        true ->
            A = al_nth(1, E),
            B = al_nth(2, E),
            C = al_nth(3, E),
            case ((A =:= ['__xa_plain_vec_p', P]) andalso
                al_truthy(xa_air_proper_list_p(B)) andalso
                (xa_list_len(B) =:= 3) andalso
                (al_car(B) =:= '__xa_b_fx=') andalso
                (al_nth(1, B) =:= ['__xa_b_vec-len', P]) andalso
                is_number(al_nth(2, B)) andalso
                (not is_float(al_nth(2, B))) andalso
                (al_nth(2, B) >= 1) andalso
                al_truthy(xa_air_proper_list_p(C)) andalso
                (xa_list_len(C) =:= 3) andalso
                (al_car(C) =:= '__xa_b_eq') andalso
                (al_nth(1, C) =:= ['__xa_b_vec-ref', P, 0]) andalso
                al_truthy(xa_air_proper_list_p(al_nth(2, C))) andalso
                (xa_list_len(al_nth(2, C)) =:= 2) andalso
                (al_car(al_nth(2, C)) =:= quote) andalso
                is_atom(al_nth(1, al_nth(2, C))) andalso
                (not al_null(al_nth(1, al_nth(2, C))))) of
                true -> al_cons(al_wrap((al_nth(2, B) - 1)), al_str(al_nth(1, al_nth(2, C))));
                false -> nil
            end;
        false -> nil
    end.

%% Record the shape proof an `if` test `tst` gives its then block `thn-b`: `(or (__xa_b_null p) SHAPE)` proves the
%% value of symbol `p` nil or the struct (`ost`), `SHAPE` alone proves the struct (`st`).
xa_air_opt_kb_sp_guard(Tst, Env, ThnB, St) ->
    Orp = case al_truthy(xa_air_proper_list_p(Tst)) of
        true ->
            case (xa_list_len(Tst) =:= 3) of
                true ->
                    case (al_car(Tst) =:= 'or') of
                        true ->
                            case al_truthy(xa_air_proper_list_p(al_nth(1, Tst))) of
                                true ->
                                    ((xa_list_len(al_nth(1, Tst)) =:= 2) andalso (al_car(al_nth(1, Tst)) =:= '__xa_b_null'));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    P = case al_truthy(Orp) of
        true -> al_nth(1, al_nth(1, Tst));
        false -> case (al_truthy(xa_air_proper_list_p(Tst)) andalso
            (xa_list_len(Tst) =:= 4) andalso
            al_pairp(al_nth(1, Tst))) of
            true -> al_nth(1, al_nth(1, Tst));
            false -> nil
        end
    end,
    S = case (is_atom(P) andalso (not (P =:= nil orelse P =:= [])) andalso (not (P =:= true))) of
        true ->
            xa_air_opt_kb_sp_shape(
                case al_truthy(Orp) of
                    true -> al_nth(2, Tst);
                    false -> Tst
                end,
                P
            );
        false -> nil
    end,
    V = case (S =:= nil orelse S =:= []) of
        true -> nil;
        false -> xa_sb_get_val(al_str(P), Env)
    end,
    case is_list(V) of
        true ->
            xa_air_opt_kb_sp_add(
                V,
                case al_truthy(Orp) of
                    true -> ost;
                    false -> st
                end,
                al_car(S),
                al_cdr(S),
                nil,
                ThnB,
                St
            );
        false -> St
    end.

%% True when `op` is a 100% pure, non-memory, non-trapping AIR-L op safe to sink down the dominator tree.
% local
xa_air_cs_pure_op_p(Op) ->
    N = al_len(Op),
    case (N < 4) of
        true -> nil;
        false ->
            C0 = al_at(Op, 0),
            C2 = al_at(Op, 2),
            case (C0 =:= 104) of
                true -> (Op =:= "h.const");
                false -> case (not ((C0 =:= 108) andalso (al_at(Op, 1) =:= 46))) of
                    true -> nil;
                    false -> case (C2 =:= 97) of
                        true -> ((Op =:= "l.add") orelse (Op =:= "l.and"));
                        false -> case (C2 =:= 101) of
                            true -> (Op =:= "l.eq");
                            false -> case (C2 =:= 102) of
                                true -> (Op =:= "l.fix.word");
                                false -> case (C2 =:= 103) of
                                    true -> ((Op =:= "l.gt") orelse (Op =:= "l.ge"));
                                    false -> case (C2 =:= 108) of
                                        true -> ((Op =:= "l.lt") orelse (Op =:= "l.le"));
                                        false -> case (C2 =:= 110) of
                                            true -> ((Op =:= "l.ne") orelse (Op =:= "l.neg") orelse (Op =:= "l.not"));
                                            false -> case (C2 =:= 111) of
                                                true -> (Op =:= "l.or");
                                                false -> case (C2 =:= 115) of
                                                    true -> ((Op =:= "l.shl") orelse
                                                        (Op =:= "l.sar") orelse
                                                        (Op =:= "l.shr") orelse
                                                        (Op =:= "l.sub") orelse
                                                        (Op =:= "l.sext"));
                                                    false -> case (C2 =:= 116) of
                                                        true -> (Op =:= "l.trunc");
                                                        false -> case (C2 =:= 117) of
                                                            true -> ((Op =:= "l.ult") orelse (Op =:= "l.ule") orelse (Op =:= "l.ugt") orelse (Op =:= "l.uge"));
                                                            false -> case (C2 =:= 118) of
                                                                true -> (Op =:= "l.val.bits");
                                                                false -> case (C2 =:= 120) of
                                                                    true -> (Op =:= "l.xor");
                                                                    false -> case (C2 =:= 122) of
                                                                        true -> (Op =:= "l.zext");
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
    end.

%% Count `'var` operands in `ops`.
% local
% -spec xa_air_cs_var_cnt(any(), integer()) -> any().
xa_air_cs_var_cnt(Ops, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false -> case (xa_air_v_op_tag(al_car(Ops)) =:= var) of
            true -> xa_air_cs_var_cnt(al_cdr(Ops), al_wrap((Acc + 1)));
            false -> xa_air_cs_var_cnt(al_cdr(Ops), Acc)
        end
    end.

%% Update `ub-m` (`var -> (map blk-id -> count)`) adding `delta` (`+1` or `-1`) at block `b` for each `'var` in `ops`.
% local
% -spec xa_air_cs_add_ops(any(), integer(), integer(), any()) -> any().
xa_air_cs_add_ops(Ops, B, Delta, UbM) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> UbM;
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            case (Tg =:= var) of
                true -> Vn = xa_air_v_op_arg1(Op),
                Bm0 = maps:get(Vn, UbM, nil),
                Bm = case (Bm0 =:= nil orelse Bm0 =:= []) of
                    true -> #{};
                    false -> Bm0
                end,
                C0 = begin
                    V = maps:get(B, Bm, nil),
                    case (V =:= nil orelse V =:= []) of
                        true -> 0;
                        false -> V
                    end
                end,
                C1 = al_wrap((C0 + Delta)),
                Bm1 = case (C1 =< 0) of
                    true -> maps:remove(B, Bm);
                    false -> al_put(Bm, B, C1)
                end,
                xa_air_cs_add_ops(al_cdr(Ops), B, Delta, al_put(UbM, Vn, Bm1));
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_cs_add_ops(xa_append_fast(al_nth(2, Op), al_cdr(Ops)), B, Delta, UbM);
                    false -> case (Tg =:= 'sw-arm') of
                        true -> xa_air_cs_add_ops(al_cons(al_nth(2, Op), al_cdr(Ops)), B, Delta, UbM);
                        false -> xa_air_cs_add_ops(al_cdr(Ops), B, Delta, UbM)
                    end
                end
            end
    end.

%% Build initial `ub-m` across all blocks in `rpo`.
% local
% -spec xa_air_cs_build_ub(any(), list(), any()) -> any().
xa_air_cs_build_ub(Rpo, Blocks, UbM) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> UbM;
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            M1 = xa_air_cs_build_ub_is(Iv, 0, al_len(Iv), B, UbM),
            Tm = xa_air_blk_term(Blk),
            M2 = case (Tm =:= nil orelse Tm =:= []) of
                true -> M1;
                false -> xa_air_cs_add_ops(xa_air_term_args(Tm), B, 1, M1)
            end,
            xa_air_cs_build_ub(al_cdr(Rpo), Blocks, M2)
    end.

%% Records per-block operand use counts from instruction vector `iv` into `ub-m`.
% local
% -spec xa_air_cs_build_ub_is(list(), integer(), integer(), integer(), any()) -> any().
xa_air_cs_build_ub_is(Iv, I, N, B, UbM) ->
    case (I >= N) of
        true -> UbM;
        false ->
            xa_air_cs_build_ub_is(
                Iv,
                al_wrap((I + 1)),
                N,
                B,
                xa_air_cs_add_ops(xa_air_inst_args(al_at(Iv, I)), B, 1, UbM)
            )
    end.

%% Collect natural-loop back-edge sources grouped by header block ID `h -> (list u ...)`.
% local
% -spec xa_air_cs_back_edges(any(), list(), any(), any(), any()) -> any().
xa_air_cs_back_edges(Rpo, Blocks, Blkidx, Idom, Acc) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> Acc;
        false ->
            U = al_car(Rpo),
            Tm = xa_air_blk_term(al_at(Blocks, U)),
            Acc1 = case (Tm =:= nil orelse Tm =:= []) of
                true -> Acc;
                false -> xa_air_cs_be_ops(xa_air_term_args(Tm), U, Blkidx, Idom, Acc)
            end,
            xa_air_cs_back_edges(al_cdr(Rpo), Blocks, Blkidx, Idom, Acc1)
    end.

%% Collects retreating back-edges `b -> h` from terminator operands `ops` using dominator relation `idom`.
% local
% -spec xa_air_cs_be_ops(any(), integer(), any(), any(), any()) -> any().
xa_air_cs_be_ops(Ops, U, Blkidx, Idom, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            case (Tg =:= 'blk-ref') of
                true -> H = maps:get(al_str(xa_air_v_op_arg1(Op)), Blkidx, nil),
                xa_air_cs_be_ops(
                    al_cdr(Ops),
                    U,
                    Blkidx,
                    Idom,
                    case ((not (H =:= nil orelse H =:= [])) andalso al_truthy(xa_air_v_dom_p(H, U, Idom))) of
                        true -> al_put(Acc, H, al_cons(U, maps:get(H, Acc, nil)));
                        false -> Acc
                    end
                );
                false -> case (Tg =:= 'sw-arm') of
                    true -> xa_air_cs_be_ops(al_cons(al_nth(2, Op), al_cdr(Ops)), U, Blkidx, Idom, Acc);
                    false -> xa_air_cs_be_ops(al_cdr(Ops), U, Blkidx, Idom, Acc)
                end
            end
    end.

%% Compute exact natural-loop nesting depth per block ID from header -> back-edge-srcs map `be-m`.
% local
xa_air_cs_loop_depths(Hdrs, BeM, PredsM, Dm) ->
    case (Hdrs =:= nil orelse Hdrs =:= []) of
        true -> Dm;
        false ->
            H = al_car(Hdrs),
            Body = xa_air_cs_loop_bfs(maps:get(H, BeM, nil), H, PredsM, al_put(#{}, H, true)),
            xa_air_cs_loop_depths(al_cdr(Hdrs), BeM, PredsM, xa_air_cs_inc_depth(maps:keys(Body), Dm))
    end.

%% Computes the natural-loop block set of header `h` by reverse BFS from its back-edge sources.
% local
% -spec xa_air_cs_loop_bfs(any(), integer(), any(), any()) -> any().
xa_air_cs_loop_bfs(Wl, H, PredsM, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Seen;
        false ->
            X = al_car(Wl),
            case maps:is_key(X, Seen) of
                true -> xa_air_cs_loop_bfs(al_cdr(Wl), H, PredsM, Seen);
                false ->
                    xa_air_cs_loop_bfs(
                        xa_append_fast(maps:get(X, PredsM, nil), al_cdr(Wl)),
                        H,
                        PredsM,
                        al_put(Seen, X, true)
                    )
            end
    end.

%% Increments loop nesting depth in `dm` for every block in one natural loop body.
% local
xa_air_cs_inc_depth(Ks, Dm) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dm;
        false ->
            K = al_car(Ks),
            xa_air_cs_inc_depth(
                al_cdr(Ks),
                al_put(Dm, K, al_wrap((begin
                    V = maps:get(K, Dm, nil),
                    case (V =:= nil orelse V =:= []) of
                        true -> 0;
                        false -> V
                    end
                end + 1)))
            )
    end.

%% Dominator-tree LCA of block IDs `a` and `b` using `idom` and `rpo-pos`.
% local
% -spec xa_air_cs_lca2(integer(), integer(), any(), any()) -> any().
xa_air_cs_lca2(A, B, Idom, RpoPos) ->
    case (A =:= B) of
        true -> A;
        false -> case (maps:get(A, RpoPos, nil) > maps:get(B, RpoPos, nil)) of
            true -> xa_air_cs_lca2(maps:get(A, Idom, nil), B, Idom, RpoPos);
            false -> xa_air_cs_lca2(A, maps:get(B, Idom, nil), Idom, RpoPos)
        end
    end.

%% Computes the dominator-tree LCA of a non-empty list of user block ids.
% local
xa_air_cs_lca_list(Bs, Cur, Idom, RpoPos) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Cur;
        false -> xa_air_cs_lca_list(al_cdr(Bs), xa_air_cs_lca2(Cur, al_car(Bs), Idom, RpoPos), Idom, RpoPos)
    end.

%% Sink pure instructions in reverse-RPO + reverse-inst order down to their dominator-tree LCA target `T`.
%% True when `iv` contains a `call.rt` to `rt_fbip_*_vec_set` (never sink into PTW vector-set fallback blocks before PTW runs!).
% local
% -spec xa_air_cs_has_fbip_p(list(), integer(), integer()) -> any().
xa_air_cs_has_fbip_p(Iv, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case ((Op =:= "call.rt") andalso
                (is_list(As) andalso As =/= []) andalso
                (xa_air_v_op_tag(al_car(As)) =:= 'imm-sym') andalso
                al_truthy(begin
                    Rn = al_str(xa_air_v_op_arg1(al_car(As))),
                    ((Rn =:= "rt_fbip_i32_vec_set") orelse
                        (Rn =:= "rt_fbip_i64_vec_set") orelse
                        (Rn =:= "rt_fbip_u8_vec_set") orelse
                        (Rn =:= "rt_fbip_f64_vec_set") orelse
                        (Rn =:= "rt_fbip_f32_vec_set") orelse
                        (Rn =:= "rt_fbip_vec_set"))
                end)) of
                true -> true;
                false -> xa_air_cs_has_fbip_p(Iv, al_wrap((I + 1)), N)
            end
    end.

%% True when `attrs` contains only ordinary fixnum/tag0 annotations (excludes CT/secret or special attributes).
% local
xa_air_cs_attrs_ok_p(Attrs) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> true;
        false -> case (al_pairp(al_car(Attrs)) andalso
            al_truthy(begin
                K = al_str(al_car(al_car(Attrs))),
                ((K =:= "k0") orelse (K =:= "k1") orelse (K =:= "tag0"))
            end)) of
            true -> xa_air_cs_attrs_ok_p(al_cdr(Attrs));
            false -> nil
        end
    end.

%% True when any block in `blocks[b..nb)` contains `h.arena.exit` (prevents sinking any load across an arena exit).
% local
% -spec xa_air_cs_has_aexit_p(list(), integer(), integer()) -> any().
xa_air_cs_has_aexit_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Iv = xa_air_blk_insts(al_at(Blocks, B)),
            case al_truthy(xa_air_cs_blk_aexit_p(Iv, 0, al_len(Iv))) of
                true -> true;
                false -> xa_air_cs_has_aexit_p(Blocks, al_wrap((B + 1)), Nb)
            end
    end.

%% Scans one block's instructions for `h.arena.exit`.
% local
% -spec xa_air_cs_blk_aexit_p(list(), integer(), integer()) -> any().
xa_air_cs_blk_aexit_p(Iv, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case (xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Iv, I))) =:= "h.arena.exit") of
            true -> true;
            false -> xa_air_cs_blk_aexit_p(Iv, al_wrap((I + 1)), N)
        end
    end.

%% Walks blocks in reverse RPO, sinking eligible pure instructions toward their user-block LCA.
% local
% -spec xa_air_cs_rrpo(any(), list(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_cs_rrpo(Rrpo, Blocks, Valtbl, Nomv, HasAexit, Idom, RpoPos, Dm, Frefs, UbM, SunkM, KeepM, Chg) ->
    case (Rrpo =:= nil orelse Rrpo =:= []) of
        true -> [SunkM, KeepM, Chg];
        false ->
            B = al_car(Rrpo),
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            Db = begin
                V = maps:get(B, Dm, nil),
                case (V =:= nil orelse V =:= []) of
                    true -> 0;
                    false -> V
                end
            end,
            R = xa_air_cs_scan_blk(
                Iv,
                al_wrap((al_len(Iv) - 1)),
                B,
                Db,
                Blocks,
                Valtbl,
                Nomv,
                HasAexit,
                Idom,
                RpoPos,
                Dm,
                Frefs,
                UbM,
                SunkM,
                nil,
                nil
            ),
            xa_air_cs_rrpo(
                al_cdr(Rrpo),
                Blocks,
                Valtbl,
                Nomv,
                HasAexit,
                Idom,
                RpoPos,
                Dm,
                Frefs,
                al_nth(0, R),
                al_nth(1, R),
                case al_truthy(al_nth(3, R)) of
                    true -> al_put(KeepM, B, al_nth(2, R));
                    false -> KeepM
                end,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(3, R) end
            )
    end.

%% Scans block `b` backward and sinks pure single-result instructions into dominated colder/lower-depth blocks.
% local
% -spec xa_air_cs_scan_blk(list(), integer(), integer(), integer(), list(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_cs_scan_blk(Iv, I, B, Db, Blocks, Valtbl, Nomv, HasAexit, Idom, RpoPos, Dm, Frefs, UbM, SunkM, Kept, Bchg) ->
    case (I < 0) of
        true -> [UbM, SunkM, Kept, Bchg];
        false ->
            Ins = al_at(Iv, I),
            Dsts = xa_air_inst_dsts(Ins),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            ImmStrLen = case (not al_truthy(HasAexit)) of
                true ->
                    case (Op =:= "l.load") of
                        true ->
                            case (xa_list_len(As) =:= 3) of
                                true ->
                                    case (al_nth(2, As) =:= ['imm-i', 6]) of
                                        true ->
                                            xa_air_opt_licm_vec_len_args_p(As, Valtbl);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            One = case (is_list(Dsts) andalso Dsts =/= []) of
                true ->
                    case al_null(al_cdr(Dsts)) of
                        true ->
                            case al_null(xa_air_inst_facts(Ins)) of
                                true ->
                                    case al_truthy(xa_air_cs_attrs_ok_p(xa_air_inst_attrs(Ins))) of
                                        true ->
                                            case xa_air_cs_pure_op_p(Op) of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    ImmStrLen
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            D0 = case al_truthy(One) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            Dty = case al_truthy(One) of
                true -> al_str(xa_air_v_dst_type(al_car(Dsts)));
                false -> ""
            end,
            Bm = case (al_truthy(One) andalso (not maps:is_key(D0, Frefs))) of
                true -> maps:get(D0, UbM, nil);
                false -> nil
            end,
            Uks = case ((not (Bm =:= nil orelse Bm =:= [])) andalso (al_len(Bm) > 0)) of
                true -> maps:keys(Bm);
                false -> nil
            end,
            Tgt = case (is_list(Uks) andalso Uks =/= []) of
                true -> xa_air_cs_lca_list(al_cdr(Uks), al_car(Uks), Idom, RpoPos);
                false -> nil
            end,
            Dt = case (Tgt =:= nil orelse Tgt =:= []) of
                true -> 9999;
                false ->
                    V = maps:get(Tgt, Dm, nil),
                    case (V =:= nil orelse V =:= []) of
                        true -> 0;
                        false -> V
                    end
            end,
            Tblk = case (Tgt =:= nil orelse Tgt =:= []) of
                true -> nil;
                false -> al_at(Blocks, Tgt)
            end,
            Tattrs = case (Tblk =:= nil orelse Tblk =:= []) of
                true -> nil;
                false -> xa_air_blk_attrs(Tblk)
            end,
            Ok = case (not (Tgt =:= nil orelse Tgt =:= [])) of
                true ->
                    case (not (Tgt =:= B)) of
                        true ->
                            case (Dt =< Db) of
                                true ->
                                    case al_truthy(xa_air_v_dom_p(B, Tgt, Idom)) of
                                        true ->
                                            case (al_truthy(Nomv) orelse (Dt < Db) orelse (not (Dty =:= "val"))) of
                                                true ->
                                                    case (not al_truthy(xa_air_v_has_attr_p(Tattrs, "handler"))) of
                                                        true ->
                                                            case (not al_truthy(xa_air_r1_blk_pinned_uses_p(Blocks, Tgt, D0))) of
                                                                true ->
                                                                    case (not al_truthy(xa_air_cs_has_fbip_p(xa_air_blk_insts(Tblk), 0, al_len(xa_air_blk_insts(Tblk))))) of
                                                                        true ->
                                                                            case (Dt < Db) of
                                                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                                _ ->
                                                                                    case xa_air_v_has_attr_p(Tattrs, "cold") of
                                                                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                                                        _ ->
                                                                                            xa_air_v_has_attr_p(Tattrs, "pwf-cold")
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
            end,
            case al_truthy(Ok) of
                true ->
                    Ub1 = xa_air_cs_add_ops(As, Tgt, 1, xa_air_cs_add_ops(As, B, -1, UbM)),
                    Sm1 = al_put(SunkM, Tgt, al_cons(Ins, maps:get(Tgt, SunkM, nil))),
                    xa_air_cs_scan_blk(
                        Iv,
                        al_wrap((I - 1)),
                        B,
                        Db,
                        Blocks,
                        Valtbl,
                        Nomv,
                        HasAexit,
                        Idom,
                        RpoPos,
                        Dm,
                        Frefs,
                        Ub1,
                        Sm1,
                        Kept,
                        true
                    );
                false ->
                    xa_air_cs_scan_blk(
                        Iv,
                        al_wrap((I - 1)),
                        B,
                        Db,
                        Blocks,
                        Valtbl,
                        Nomv,
                        HasAexit,
                        Idom,
                        RpoPos,
                        Dm,
                        Frefs,
                        UbM,
                        SunkM,
                        al_cons(Ins, Kept),
                        Bchg
                    )
            end
    end.

%% Rebuilds the block vector by removing sunk instructions from source blocks and inserting them after target pinned prefixes.
% local
% -spec xa_air_cs_rebuild_blks(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_cs_rebuild_blks(Blocks, B, Nb, SunkM, KeepM, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Sk = maps:get(B, SunkM, nil),
            HasK = maps:is_key(B, KeepM),
            xa_air_cs_rebuild_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                SunkM,
                KeepM,
                al_cons(case ((Sk =:= nil orelse Sk =:= []) andalso (not al_truthy(HasK))) of
                    true -> Blk;
                    false ->
                        Body = case al_truthy(HasK) of
                            true -> maps:get(B, KeepM, nil);
                            false -> lists:reverse(xa_air_opt_gvn_prefix(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), nil))
                        end,
                        Nins = xa_air_list_to_vec(
                            case (Sk =:= nil orelse Sk =:= []) of
                                true -> Body;
                                false -> xa_air_r1_prepend_list(Sk, Body)
                            end
                        ),
                        xa_air_mk_blk(
                            B,
                            xa_air_blk_name(Blk),
                            xa_air_blk_params(Blk),
                            Nins,
                            xa_air_blk_term(Blk),
                            xa_air_blk_attrs(Blk)
                        )
                end, Acc)
            )
    end.

%% `-O2` general pure cold/exit code sinking pass: sinks pure non-memory ops to dominator-tree LCA (`depth[T] <= depth[B]`).
xa_air_opt_l_cold_sink_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    case ((Nb =< 2) orelse
        (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb)) orelse
        al_truthy(xa_air_cs_has_aexit_p(Blocks, 0, Nb))) of
        true -> Fn;
        false ->
            Blkidx = xa_air_fn_blkidx(Fn),
            Pri = xa_air_opt_blks_pri(Blocks, Blkidx),
            PredsM = al_nth(0, Pri),
            Rpo = al_nth(1, Pri),
            Idom = al_nth(2, Pri),
            case ((not (xa_list_len(Rpo) =:= Nb)) orelse al_truthy(xa_air_opt_rpo_has_hcase_p(Rpo, Blocks))) of
                true -> Fn;
                false ->
                    RpoPos = xa_air_opt_build_rpo_num(Rpo, 0, #{}),
                    BeM = xa_air_cs_back_edges(Rpo, Blocks, Blkidx, Idom, #{}),
                    Dm = xa_air_cs_loop_depths(maps:keys(BeM), BeM, PredsM, #{}),
                    Frefs = xa_air_uiv_fact_refs(Fn, Blocks, 0, Nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(Fn), #{})),
                    UbM = xa_air_cs_build_ub(Rpo, Blocks, #{}),
                    Nomv = xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "sv-nomv"),
                    HasAexit = xa_air_cs_has_aexit_p(Blocks, 0, Nb),
                    R = xa_air_cs_rrpo(
                        lists:reverse(Rpo),
                        Blocks,
                        xa_air_fn_valtbl(Fn),
                        Nomv,
                        HasAexit,
                        Idom,
                        RpoPos,
                        Dm,
                        Frefs,
                        UbM,
                        #{},
                        #{},
                        nil
                    ),
                    case (not al_truthy(al_nth(2, R))) of
                        true -> Fn;
                        false ->
                            xa_air_opt_rebuild_fn_bi(
                                Fn,
                                xa_air_cs_rebuild_blks(Blocks, 0, Nb, al_nth(0, R), al_nth(1, R), nil),
                                Blkidx
                            )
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

