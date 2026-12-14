% [Alien pure view (erlang) | 95 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_leaf_st_fn/2, xa_be_leaf_st_pick/2, xa_be_leaf_st_seeds/2, xa_be_leaf_st_iv_probe/4, xa_be_leaf_st_rows/4, xa_be_leaf_st_keys/3, xa_be_leaf_st_loop/3, xa_be_leaf_st_unify/3, xa_be_leaf_st_nbail/1, xa_be_leaf_st_nbail_b/3, xa_be_leaf_st_has_op_p/3, xa_be_leaf_st_has_op_b/4, xa_be_leaf_st_has_op_is/4, xa_be_leaf_st_rules/1, xa_be_leaf_st_rules_acc/2, xa_be_leaf_st_sum/1, xa_be_leaf_st_mut/3, xa_be_leaf_st_loop_src/1, xa_be_leaf_st_entry_loop_src/0, xa_be_leaf_st_dec_loop_src/0, xa_be_leaf_st_mul_loop_src/0, xa_be_leaf_st_irred_src/0, xa_be_leaf_st_av/3, xa_be_leaf_st_an/2, xa_be_leaf_st_iv_cases_a/0, xa_be_leaf_st_iv_cases_b/0, xa_be_leaf_st_p2b_iv_cases/0, xa_be_leaf_iv_selftest/0, xa_be_leaf_st_pp/0, xa_be_leaf_st_uu/0, xa_be_leaf_st_ff/0, xa_be_leaf_st_unify_cases_a/0, xa_be_leaf_st_unify_cases_b/0, xa_be_leaf_unify_selftest/0, xa_be_leaf_st_with_attrs/2, xa_be_leaf_st_forge/2, xa_be_leaf_st_drop_op/3, xa_be_leaf_st_rm_op/2, xa_be_leaf_st_rm_op_acc/3, xa_be_leaf_st_swap2/3, xa_be_leaf_st_swap_at/2, xa_be_leaf_st_swap_at_acc/3, xa_be_leaf_st_set_term/3, xa_be_leaf_st_drop_params/2, xa_be_leaf_st_val/5, xa_be_leaf_st_drop_nth/2, xa_be_leaf_st_swap_last2/1, xa_be_leaf_st_replay_cases_a/0, xa_be_leaf_st_replay_cases_b/0, xa_be_leaf_st_raw_a_p/1, xa_be_leaf_replay_selftest/0, xa_be_leaf_st_v5/1, xa_be_leaf_st_v6/2, xa_be_leaf_st_join/2, xa_be_leaf_st_says_p/2, xa_be_leaf_st_trap_errs/2, xa_be_leaf_st_verify_cases/0, xa_be_leaf_verify_selftest/0, xa_be_leaf_st_bail_fn/0, xa_be_leaf_st_bail_lower_x64/0, xa_be_leaf_st_bail_lower_a64/0, xa_be_leaf_st_ne_ptr_src/0, xa_be_leaf_st_ne_int_src/0, xa_be_leaf_st_umulh_src/0, xa_be_leaf_st_le_self_src/0, xa_be_leaf_st_nested_src/0, xa_be_leaf_st_sel32_src/0, xa_be_leaf_st_ret_imms/1, xa_be_leaf_st_ret_imms_b/3, xa_be_leaf_st_r2_iv_cases/0, xa_be_leaf_st_p4_head/0, xa_be_leaf_st_p4_tail/0, xa_be_leaf_st_p4c_src/0, xa_be_leaf_st_p4_src/0, xa_be_leaf_st_eff_src/1, xa_be_leaf_st_eff_insts/0, xa_be_leaf_st_eff_cases/2, xa_be_leaf_st_r8_src/1, xa_be_leaf_st_r8/1, xa_be_leaf_st_r8_cases/0, xa_be_leaf_st_chain_src/2, xa_be_leaf_st_dead_insts/3, xa_be_leaf_st_chain_blks/3, xa_be_leaf_st_chain/2, xa_be_leaf_st_brchain_src/1, xa_be_leaf_st_brchain_blks/3, xa_be_leaf_st_liveinst_src/1, xa_be_leaf_st_live_adds/3, xa_be_leaf_st_size_cases/0, xa_be_leaf_st_alias_dag_blks/3, xa_be_leaf_st_scale_cases/0, xa_be_leaf_st_r735_cases/0, xa_be_leaf_st_w4e_rt_cases/0, xa_be_leaf_st_r2_rw_cases/0, xa_be_leaf_selftest_all/0]).

%% Parse AIR module text src and return its function named fname (or the first function when fname is "").
xa_be_leaf_st_fn(Src, Fname) ->
    Pr = xa_air_parse_str(Src),
    case al_truthy(xa_air_err_p(Pr)) of
        true -> error(("xa-be-leaf-st-fn: AIR parse failed: " ++ al_str(al_cdr(Pr))));
        false -> xa_be_leaf_st_pick(xa_air_mod_funcs(al_cdr(Pr)), Fname)
    end.

xa_be_leaf_st_pick(Fs, Fname) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> error(("xa-be-leaf-st-fn: no function " ++ Fname));
        false -> case ((Fname =:= "") orelse (al_str(xa_air_fn_name(al_car(Fs))) =:= Fname)) of
            true -> al_car(Fs);
            false -> xa_be_leaf_st_pick(al_cdr(Fs), Fname)
        end
    end.

%% Seeds map from an alist `((pname . tag) ...)`.
xa_be_leaf_st_seeds(Al, M) ->
    case (Al =:= nil orelse Al =:= []) of
        true -> M;
        false ->
            xa_be_leaf_st_seeds(
                al_cdr(Al),
                al_put(M, al_car(al_car(Al)), xa_be_leaf_iv_seed(al_cdr(al_car(Al))))
            )
    end.

%% Development probe: analyze function fname of AIR text src under seeds alist; returns one row per block
%% `(name reached decision)` followed by the AV of every key in keys.
xa_be_leaf_st_iv_probe(Src, Fname, Seeds, Keys) ->
    Fn = xa_be_leaf_st_fn(Src, Fname),
    St = xa_be_leaf_iv_analyze(Fn, xa_be_leaf_st_seeds(Seeds, #{})),
    case (St =:= fail) of
        true -> fail;
        false ->
            [
                xa_be_leaf_st_rows(St, maps:get("blks", maps:get("cfg", St, nil), nil), 0, nil),
                xa_be_leaf_st_keys(St, Keys, nil)
            ]
    end.

xa_be_leaf_st_rows(St, Blks, B, Acc) ->
    case (B >= xa_air_v_nblks(Blks)) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_st_rows(
                St,
                Blks,
                al_wrap((B + 1)),
                al_cons([
                    xa_air_blk_name(xa_air_v_blk_at(Blks, B)),
                    xa_be_leaf_iv_reached_p(St, B),
                    xa_be_leaf_iv_decision(St, B)
                ], Acc)
            )
    end.

xa_be_leaf_st_keys(St, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_st_keys(
                St,
                al_cdr(Ks),
                al_cons(al_cons(al_car(Ks), xa_be_leaf_iv_base(St, al_car(Ks))), Acc)
            )
    end.

%% Check each case `(name actual expected)`, raising on the first mismatch; returns the number checked.
xa_be_leaf_st_loop(Who, Cases, N) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> N;
        false -> case (al_nth(1, al_car(Cases)) =:= al_nth(2, al_car(Cases))) of
            true -> xa_be_leaf_st_loop(Who, al_cdr(Cases), al_wrap((N + 1)));
            false -> error((Who ++ ": case " ++ al_nth(0, al_car(Cases)) ++ " got " ++ al_str(al_nth(1, al_car(Cases))) ++ " want " ++ al_str(al_nth(2, al_car(Cases)))))
        end
    end.

%% Run the unified pipeline on fixture text src (first function) for C params cps and C return cret.
xa_be_leaf_st_unify(Src, Cps, Cret) ->
    xa_be_leaf_unify(xa_be_leaf_st_fn(Src, ""), Cps, Cret).

%% Number of `(trap "leaf_bail")` blocks of AIR function f.
xa_be_leaf_st_nbail(F) ->
    xa_be_leaf_st_nbail_b(xa_air_fn_blocks(F), 0, 0).

xa_be_leaf_st_nbail_b(Bs, I, N) ->
    case (I >= xa_air_v_nblks(Bs)) of
        true -> N;
        false ->
            xa_be_leaf_st_nbail_b(
                Bs,
                al_wrap((I + 1)),
                case al_truthy(xa_be_leaf_rw_bail_term_p(xa_air_blk_term(xa_air_v_blk_at(Bs, I)))) of
                    true -> al_wrap((N + 1));
                    false -> N
                end
            )
    end.

%% True when AIR function f contains opcode op (and, when attr is non-nil, carrying that instruction attribute).
xa_be_leaf_st_has_op_p(F, Op, Attr) ->
    xa_be_leaf_st_has_op_b(xa_air_fn_blocks(F), 0, Op, Attr).

xa_be_leaf_st_has_op_b(Bs, I, Op, Attr) ->
    case (I >= xa_air_v_nblks(Bs)) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_st_has_op_is(xa_air_blk_insts(xa_air_v_blk_at(Bs, I)), 0, Op, Attr)) of
            true -> true;
            false -> xa_be_leaf_st_has_op_b(Bs, al_wrap((I + 1)), Op, Attr)
        end
    end.

xa_be_leaf_st_has_op_is(Is, K, Op, Attr) ->
    case (K >= xa_air_v_ninsts(Is)) of
        true -> nil;
        false -> case al_truthy(begin
            X = xa_air_v_inst_at(Is, K),
            ((al_str(xa_air_inst_op(X)) =:= Op) andalso
                ((Attr =:= nil orelse Attr =:= []) orelse
                    (not al_null(xa_air_v_get_attr(xa_air_inst_attrs(X), Attr)))))
        end) of
            true -> true;
            false -> xa_be_leaf_st_has_op_is(Is, al_wrap((K + 1)), Op, Attr)
        end
    end.

%% Rules of a script, in order.
xa_be_leaf_st_rules(Sc) ->
    xa_be_leaf_st_rules_acc(Sc, nil).

xa_be_leaf_st_rules_acc(Sc, Acc) ->
    case (Sc =:= nil orelse Sc =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_leaf_st_rules_acc(al_cdr(Sc), al_cons(al_str(al_nth(1, al_car(Sc))), Acc))
    end.

%% Summary of a unified result: `(tags rets nbail)` or 'decline.
xa_be_leaf_st_sum(R) ->
    case (R =:= nil orelse R =:= []) of
        true -> decline;
        false ->
            [
                xa_be_leaf_ub_tag_list(xa_air_fn_params(al_nth(1, R)), al_nth(3, R)),
                xa_air_fn_rets(al_nth(1, R)),
                xa_be_leaf_st_nbail(al_nth(1, R))
            ]
    end.

%% Fixture text with every occurrence of old replaced by new (exactly one occurrence required).
xa_be_leaf_st_mut(Src, Old, New) ->
    K = string_find(Src, Old, 0),
    case ((K < 0) orelse (string_find(Src, Old, al_wrap((K + 1))) >= 0)) of
        true -> error(("xa-be-leaf-st-mut: pattern not unique: " ++ Old));
        false -> (al_sub(Src, 0, K) ++ New ++ al_sub(Src, al_wrap((K + al_len(Old))), al_len(Src)))
    end.

%% Loop fixture: header hd with val word x from init (h.const k0), step (i 8), bound (l.lt w (i 800)), and an `i64`
%% lockstep parameter q from (i 0) stepping (i 32).
xa_be_leaf_st_loop_src(K0) ->
    ("(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (= (z val) (h.const (i " ++ al_str(K0) ++ ")))" ++ " (jump hd z (i 0))) (block hd ((x val) (q i64)) (= (w i64) (l.val.bits x)) (= (c b1) (l.lt w (i 800)))" ++ " (br c body done)) (block body () (= (w2 i64) (l.add w (i 8))) (= (x2 val) (l.fix.word w2))" ++ " (= (q2 i64) (l.add q (i 32))) (= (qq i64) (l.add q (i 1))) (jump hd x2 q2)) (block done () (ret x))))").

%% Self-tail loop into the entry block (synthetic entry edge): parameter x enters from the C call and steps by 8.
xa_be_leaf_st_entry_loop_src() ->
    ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))" ++ " (= (c b1) (l.lt w (i 800))) (br c body done)) (block body () (= (w2 i64) (l.add w (i 8)))" ++ " (= (x2 val) (l.fix.word w2)) (jump entry x2)) (block done () (ret x))))").

%% Decreasing counted loop: x from 800 stepping -8 while `(l.gt w 0)`.
xa_be_leaf_st_dec_loop_src() ->
    ("(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (= (z val) (h.const (i 100))) (jump hd z))" ++ " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.gt w (i 0))) (br c body done))" ++ " (block body () (= (w2 i64) (l.add w (i -8))) (= (x2 val) (l.fix.word w2)) (jump hd x2)) (block done () (ret x))))").

%% Unmatched loop (multiplicative step): the header parameter widens to top under the budget.
xa_be_leaf_st_mul_loop_src() ->
    ("(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (jump hd (i 1)))" ++ " (block hd ((x i64)) (= (c b1) (l.lt x (i 800))) (br c body done))" ++ " (block body () (= (x2 i64) (l.mul x (i 3))) (jump hd x2)) (block done () (ret n))))").

%% Irreducible CFG: two blocks a/b each entered from entry and from each other.
xa_be_leaf_st_irred_src() ->
    ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))" ++ " (= (c b1) (l.eq w (i 0))) (br c a b)) (block a () (= (c2 b1) (l.eq w (i 8))) (br c2 b out))" ++ " (block b () (= (c3 b1) (l.eq w (i 16))) (br c3 a out)) (block out () (ret x))))").

%% AV of key k at block named bn of analysis st, as `(lo hi z)`.
xa_be_leaf_st_av(St, Bn, K) ->
    V = xa_be_leaf_iv_at(St, xa_be_leaf_iv_bidx(St, Bn), [var, K]),
    [xa_be_leaf_iv_lo(V), xa_be_leaf_iv_hi(V), xa_be_leaf_iv_z(V)].

%% Analyze AIR text src with seeds alist.
xa_be_leaf_st_an(Src, Seeds) ->
    xa_be_leaf_iv_analyze(xa_be_leaf_st_fn(Src, ""), xa_be_leaf_st_seeds(Seeds, #{})).

%% Interval-domain unit cases.
xa_be_leaf_st_iv_cases_a() ->
    Two63 = 9223372036854775808,
    Two64 = 18446744073709551616,
    Top = xa_be_leaf_iv_top(),
    [
        ["4k-imm-2^63-s", xa_be_leaf_iv_lo(xa_be_leaf_iv_const(Two63)), (0 - Two63)],
        ["4k-imm-2^63-u", xa_be_leaf_iv_ulo(xa_be_leaf_iv_const(Two63)), Two63],
        [
            "4k-imm-2^64-zero-word",
            [xa_be_leaf_iv_lo(xa_be_leaf_iv_const(Two64)), xa_be_leaf_iv_z(xa_be_leaf_iv_const(Two64))],
            [0, true]
        ],
        [
            "4k-raw-lt-2^63-0-folds-true",
            xa_be_leaf_iv_cmp_eval("l.lt", xa_be_leaf_iv_const(Two63), xa_be_leaf_iv_const(0)),
            '$alien:sym:true'
        ],
        [
            "4k-ult-2^63-0-folds-false",
            xa_be_leaf_iv_cmp_eval("l.ult", xa_be_leaf_iv_const(Two63), xa_be_leaf_iv_const(0)),
            '$alien:sym:false'
        ],
        [
            "4h-shl-count-64-top",
            xa_be_leaf_iv_top_p(xa_be_leaf_iv_xfer("l.shl", xa_be_leaf_iv_const(1), nil, [var, "x"], ['imm-i', 64], "i64")),
            true
        ],
        [
            "4h-shl-count-65-top",
            xa_be_leaf_iv_top_p(xa_be_leaf_iv_xfer("l.shl", xa_be_leaf_iv_const(1), nil, [var, "x"], ['imm-i', 65], "i64")),
            true
        ],
        [
            "4h-shr-count-neg64-top",
            xa_be_leaf_iv_top_p(xa_be_leaf_iv_xfer("l.shr", xa_be_leaf_iv_const(8), nil, [var, "x"], ['imm-i', -64], "i64")),
            true
        ],
        [
            "shl-3-low3-zero",
            xa_be_leaf_iv_z(xa_be_leaf_iv_xfer("l.shl", xa_be_leaf_iv_const(5), nil, [var, "x"], ['imm-i', 3], "i64")),
            true
        ],
        [
            "shl-2-no-z",
            xa_be_leaf_iv_z(xa_be_leaf_iv_xfer("l.shl", xa_be_leaf_iv_const(5), nil, [var, "x"], ['imm-i', 2], "i64")),
            nil
        ],
        [
            "hconst-2^60-bigint-top",
            xa_be_leaf_iv_top_p(xa_be_leaf_iv_hconst(['imm-i', 1152921504606846976], "val")),
            true
        ],
        ["hconst-in-range-8n", xa_be_leaf_iv_lo(xa_be_leaf_iv_hconst(['imm-i', -5], "val")), -40],
        ["hconst-imm-t-sym-t", xa_be_leaf_iv_top_p(xa_be_leaf_iv_hconst(['imm-t'], "val")), true],
        ["hconst-nil-word-7", xa_be_leaf_iv_lo(xa_be_leaf_iv_hconst(['imm-nil'], "val")), 7],
        [
            "add-signed-wrap-top",
            xa_be_leaf_iv_hi(
                xa_be_leaf_iv_xfer(
                    "l.add",
                    xa_be_leaf_iv_const((Two63 - 1)),
                    xa_be_leaf_iv_const(1),
                    [var, "a"],
                    [var, "b"],
                    "i64"
                )
            ),
            (Two63 - 1)
        ],
        [
            "add-unsigned-exact",
            xa_be_leaf_iv_uhi(
                xa_be_leaf_iv_xfer(
                    "l.add",
                    xa_be_leaf_iv_const((Two63 - 1)),
                    xa_be_leaf_iv_const(1),
                    [var, "a"],
                    [var, "b"],
                    "i64"
                )
            ),
            Two63
        ],
        [
            "and-z-mask-7-zero",
            xa_be_leaf_iv_hi(
                xa_be_leaf_iv_xfer(
                    "l.and",
                    xa_be_leaf_iv_seed("tagged-61-signed"),
                    xa_be_leaf_iv_const(7),
                    [var, "a"],
                    ['imm-i', 7],
                    "i64"
                )
            ),
            0
        ],
        [
            "mul-const-range",
            [
                xa_be_leaf_iv_lo(
                    xa_be_leaf_iv_mul(
                        xa_be_leaf_iv_norm(1, 3, 1, 3, nil),
                        xa_be_leaf_iv_const(8),
                        [var, "x"],
                        ['imm-i', 8]
                    )
                ),
                xa_be_leaf_iv_hi(
                    xa_be_leaf_iv_mul(
                        xa_be_leaf_iv_norm(1, 3, 1, 3, nil),
                        xa_be_leaf_iv_const(8),
                        [var, "x"],
                        ['imm-i', 8]
                    )
                )
            ],
            [8, 24]
        ],
        [
            "ovf-fits-flag-false",
            xa_be_leaf_iv_ovf_fits_p(
                "l.add.ovf",
                xa_be_leaf_iv_norm(0, 2040, 0, 2040, true),
                xa_be_leaf_iv_norm(0, (xa_be_leaf_iv_pow2(35) - 8), 0, (xa_be_leaf_iv_pow2(35) - 8), true)
            ),
            true
        ],
        [
            "ovf-tagged-61-plus-8-unknown",
            xa_be_leaf_iv_ovf_fits_p(
                "l.add.ovf",
                xa_be_leaf_iv_seed("tagged-61-signed"),
                xa_be_leaf_iv_const(8)
            ),
            nil
        ],
        [
            "sar-floor-negative",
            xa_be_leaf_iv_lo(
                xa_be_leaf_iv_xfer(
                    "l.sar",
                    xa_be_leaf_iv_norm(-9, -1, 0, xa_be_leaf_iv_umax(), nil),
                    nil,
                    [var, "x"],
                    ['imm-i', 3],
                    "i64"
                )
            ),
            -2
        ],
        [
            "bridge-signed-nonneg-to-u",
            xa_be_leaf_iv_uhi(xa_be_leaf_iv_norm(0, 5, 0, xa_be_leaf_iv_umax(), nil)),
            5
        ],
        [
            "bridge-unsigned-small-to-s",
            xa_be_leaf_iv_lo(xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), 3, 9, nil)),
            3
        ],
        [
            "z-eq-6-folds-false",
            xa_be_leaf_iv_cmp_eval("l.eq", xa_be_leaf_iv_seed("tagged-56-ptr"), xa_be_leaf_iv_const(6)),
            '$alien:sym:false'
        ],
        ["seed-raw-u64-mod-no-z", xa_be_leaf_iv_z(xa_be_leaf_iv_seed("raw-u64-mod")), nil],
        [
            "umulh-bound",
            xa_be_leaf_iv_uhi(
                xa_be_leaf_iv_xfer(
                    "l.umulh",
                    xa_be_leaf_iv_norm(0, 3, 0, 3, nil),
                    xa_be_leaf_iv_norm(0, 5, 0, 5, nil),
                    [var, "a"],
                    [var, "b"],
                    "i64"
                )
            ),
            0
        ],
        ["zext-i8", xa_be_leaf_iv_hi(xa_be_leaf_iv_xfer("l.zext", Top, nil, [var, "b"], nil, "i8")), 255],
        [
            "sext-i32",
            xa_be_leaf_iv_lo(xa_be_leaf_iv_xfer("l.sext", Top, nil, [var, "b"], nil, "i32")),
            (0 - xa_be_leaf_iv_pow2(31))
        ]
    ].

%% Interval-domain CFG cases: counted loop (f), lockstep (g), zero-trip guard, synthetic entry edge, reducibility,
%% and the containment-checked post-fixpoint against forged states.
xa_be_leaf_st_iv_cases_b() ->
    St = xa_be_leaf_st_an(xa_be_leaf_st_loop_src(0), [["n" | "tagged-61-signed"]]),
    Zt = xa_be_leaf_st_an(xa_be_leaf_st_loop_src(1000), [["n" | "tagged-61-signed"]]),
    Se = xa_be_leaf_st_an(xa_be_leaf_st_entry_loop_src(), [["x" | "tagged-61-signed"]]),
    Hd = xa_be_leaf_iv_bidx(St, "hd"),
    [
        ["f-header-word", xa_be_leaf_st_av(St, "hd", "x"), [0, 800, true]],
        ["f-continuation-edge", xa_be_leaf_st_av(St, "body", "w"), [0, 792, true]],
        ["g-lockstep-header", xa_be_leaf_st_av(St, "hd", "q"), [0, 3200, true]],
        ["g-lockstep-continuation", xa_be_leaf_st_av(St, "body", "q"), [0, 3168, true]],
        ["g-step-1-derived", xa_be_leaf_st_av(St, "body", "qq"), [1, 3169, nil]],
        ["f-exit-refined", xa_be_leaf_st_av(St, "done", "x"), [800, 800, true]],
        [
            "zero-trip-decision-exit",
            xa_be_leaf_iv_decision(Zt, xa_be_leaf_iv_bidx(Zt, "hd")),
            '$alien:sym:false'
        ],
        ["zero-trip-body-unreachable", xa_be_leaf_iv_reached_p(Zt, xa_be_leaf_iv_bidx(Zt, "body")), nil],
        ["zero-trip-header-entry-hull", xa_be_leaf_st_av(Zt, "hd", "x"), [8000, 8000, true]],
        ["zero-trip-q-entry-hull", xa_be_leaf_st_av(Zt, "hd", "q"), [0, 0, true]],
        [
            "synthetic-entry-edge-header",
            xa_be_leaf_st_av(Se, "entry", "x"),
            [xa_be_leaf_iv_smin(), (xa_be_leaf_iv_p63() - 8), true]
        ],
        [
            "synthetic-entry-edge-cont",
            xa_be_leaf_iv_hi(xa_be_leaf_iv_at(Se, xa_be_leaf_iv_bidx(Se, "body"), [var, "w"])),
            792
        ],
        [
            "irreducible-declines",
            xa_be_leaf_st_an(xa_be_leaf_st_irred_src(), [["x" | "tagged-61-signed"]]),
            fail
        ],
        ["post-fixpoint-accepts-converged", xa_be_leaf_iv_chk_all(St, maps:get("rpo", St, nil)), true],
        [
            "post-fixpoint-rejects-narrowed-header",
            xa_be_leaf_iv_chk_all(
                al_put(St, "vals", al_put(maps:get("vals", St, nil), "x", xa_be_leaf_iv_norm(0, 792, 0, 792, true))),
                maps:get("rpo", St, nil)
            ),
            nil
        ],
        [
            "post-fixpoint-rejects-missing-latch",
            xa_be_leaf_iv_chk_all(
                al_put(St, "vals", al_put(maps:get("vals", St, nil), "q", xa_be_leaf_iv_norm(0, 0, 0, 0, true))),
                maps:get("rpo", St, nil)
            ),
            nil
        ],
        [
            "post-fixpoint-rejects-bot-header",
            xa_be_leaf_iv_chk_all(
                al_put(St, "vals", al_put(maps:get("vals", St, nil), "x", bot)),
                maps:get("rpo", St, nil)
            ),
            nil
        ],
        ["norm-never-forms-inverted", xa_be_leaf_iv_norm(9, 3, 0, xa_be_leaf_iv_umax(), nil), bot],
        ["reach-header", xa_be_leaf_iv_reached_p(St, Hd), true],
        [
            "f-decreasing-header",
            xa_be_leaf_st_av(
                xa_be_leaf_st_an(xa_be_leaf_st_dec_loop_src(), [["n" | "tagged-61-signed"]]),
                "hd",
                "x"
            ),
            [0, 800, true]
        ],
        [
            "f-decreasing-continuation",
            xa_be_leaf_st_av(
                xa_be_leaf_st_an(xa_be_leaf_st_dec_loop_src(), [["n" | "tagged-61-signed"]]),
                "body",
                "w"
            ),
            [8, 800, true]
        ],
        [
            "unmatched-loop-widens-top-s",
            xa_be_leaf_iv_hi(
                xa_be_leaf_iv_base(
                    xa_be_leaf_st_an(xa_be_leaf_st_mul_loop_src(), [["n" | "tagged-61-signed"]]),
                    "x"
                )
            ),
            xa_be_leaf_iv_smax()
        ]
    ].

%% Item 1 (ctz/clz/popcnt bounds) and Item 2 (l.sar/l.shr 3 back-propagation under Z=true) unit cases.
xa_be_leaf_st_p2b_iv_cases() ->
    Top = xa_be_leaf_iv_top(),
    Z0 = xa_be_leaf_iv_const(0),
    Pos = xa_be_leaf_iv_norm(1, 100, 1, 100, nil),
    Neg = xa_be_leaf_iv_norm(-10, -1, 0, xa_be_leaf_iv_umax(), nil),
    SarSrc = ("(air-module m (func f ((p val)) -> (val)" ++ " (block entry ((p val)) (= (w i64) (l.val.bits p)) (= (s i64) (l.sar w (i 3))) (jump j s))" ++ " (block j ((u i64)) (= (c b1) (l.eq u (i 0))) (br c tz nz))" ++ " (block tz () (ret p)) (block nz () (ret p))))"),
    ShrSrc = ("(air-module m (func f ((p val)) -> (val)" ++ " (block entry ((p val)) (= (w i64) (l.val.bits p)) (= (s i64) (l.shr w (i 3)))" ++ " (= (c b1) (l.eq s (i 0))) (br c tz nz))" ++ " (block tz () (ret p)) (block nz () (ret p))))"),
    NozSrc = ("(air-module m (func f ((w i64)) -> (i64)" ++ " (block entry ((w i64)) (= (s i64) (l.sar w (i 3))) (= (c b1) (l.eq s (i 0))) (br c tz nz))" ++ " (block tz () (ret w)) (block nz () (ret w))))"),
    StSar = xa_be_leaf_st_an(SarSrc, [["p" | "tagged-56-ptr"]]),
    StShr = xa_be_leaf_st_an(ShrSrc, [["p" | "tagged-56-ptr"]]),
    StNoz = xa_be_leaf_st_an(NozSrc, [["w" | "raw-u64-mod"]]),
    CtzTop = xa_be_leaf_iv_xfer("l.ctz", Top, nil, [var, "x"], nil, "i64"),
    CtzZ0 = xa_be_leaf_iv_xfer("l.ctz", Z0, nil, [var, "x"], nil, "i64"),
    CtzPos = xa_be_leaf_iv_xfer("l.ctz", Pos, nil, [var, "x"], nil, "i64"),
    CtzNeg = xa_be_leaf_iv_xfer("l.ctz", Neg, nil, [var, "x"], nil, "i64"),
    ClzTop = xa_be_leaf_iv_xfer("l.clz", Top, nil, [var, "x"], nil, "i64"),
    ClzZ0 = xa_be_leaf_iv_xfer("l.clz", Z0, nil, [var, "x"], nil, "i64"),
    ClzPos = xa_be_leaf_iv_xfer("l.clz", Pos, nil, [var, "x"], nil, "i64"),
    PopTop = xa_be_leaf_iv_xfer("l.popcnt", Top, nil, [var, "x"], nil, "i64"),
    PopZ0 = xa_be_leaf_iv_xfer("l.popcnt", Z0, nil, [var, "x"], nil, "i64"),
    PopPos = xa_be_leaf_iv_xfer("l.popcnt", Pos, nil, [var, "x"], nil, "i64"),
    PopNeg = xa_be_leaf_iv_xfer("l.popcnt", Neg, nil, [var, "x"], nil, "i64"),
    [
        [
            "ctz-top-0-64",
            [xa_be_leaf_iv_lo(CtzTop), xa_be_leaf_iv_hi(CtzTop), xa_be_leaf_iv_uhi(CtzTop)],
            [0, 64, 64]
        ],
        [
            "ctz-zero-64",
            [xa_be_leaf_iv_lo(CtzZ0), xa_be_leaf_iv_hi(CtzZ0), xa_be_leaf_iv_z(CtzZ0)],
            [64, 64, true]
        ],
        ["ctz-pos-0-63", [xa_be_leaf_iv_lo(CtzPos), xa_be_leaf_iv_hi(CtzPos)], [0, 63]],
        ["ctz-neg-0-63", [xa_be_leaf_iv_lo(CtzNeg), xa_be_leaf_iv_hi(CtzNeg)], [0, 63]],
        [
            "ctz-i32-top",
            xa_be_leaf_iv_top_p(xa_be_leaf_iv_xfer("l.ctz", Top, nil, [var, "x"], nil, "i32")),
            true
        ],
        ["clz-top-0-64", [xa_be_leaf_iv_lo(ClzTop), xa_be_leaf_iv_hi(ClzTop)], [0, 64]],
        ["clz-zero-64", [xa_be_leaf_iv_lo(ClzZ0), xa_be_leaf_iv_hi(ClzZ0)], [64, 64]],
        ["clz-pos-0-63", [xa_be_leaf_iv_lo(ClzPos), xa_be_leaf_iv_hi(ClzPos)], [0, 63]],
        [
            "clz-i32-top",
            xa_be_leaf_iv_top_p(xa_be_leaf_iv_xfer("l.clz", Top, nil, [var, "x"], nil, "i32")),
            true
        ],
        ["popcnt-top-0-64", [xa_be_leaf_iv_lo(PopTop), xa_be_leaf_iv_hi(PopTop)], [0, 64]],
        ["popcnt-zero-0", [xa_be_leaf_iv_lo(PopZ0), xa_be_leaf_iv_hi(PopZ0)], [0, 0]],
        ["popcnt-pos-1-64", [xa_be_leaf_iv_lo(PopPos), xa_be_leaf_iv_hi(PopPos)], [1, 64]],
        ["popcnt-neg-1-64", [xa_be_leaf_iv_lo(PopNeg), xa_be_leaf_iv_hi(PopNeg)], [1, 64]],
        [
            "popcnt-i32-top",
            xa_be_leaf_iv_top_p(xa_be_leaf_iv_xfer("l.popcnt", Top, nil, [var, "x"], nil, "i32")),
            true
        ],
        [
            "sar3-join-nz-refines-ptr",
            xa_be_leaf_iv_lo(xa_be_leaf_iv_at(StSar, xa_be_leaf_iv_bidx(StSar, "nz"), [var, "p"])),
            8
        ],
        ["sar3-join-tz-refines-zero", xa_be_leaf_st_av(StSar, "tz", "p"), [0, 0, true]],
        [
            "shr3-nz-refines-ptr",
            xa_be_leaf_iv_lo(xa_be_leaf_iv_at(StShr, xa_be_leaf_iv_bidx(StShr, "nz"), [var, "p"])),
            8
        ],
        [
            "sar3-without-z-does-not-refine",
            xa_be_leaf_iv_top_p(xa_be_leaf_iv_at(StNoz, xa_be_leaf_iv_bidx(StNoz, "tz"), [var, "w"])),
            true
        ]
    ].

%% Interval-domain self-test entry: "OK <n>" or raises.
xa_be_leaf_iv_selftest() ->
    ("OK " ++ al_str(xa_be_leaf_st_loop(
    "xa-be-leaf-iv-selftest",
    xa_append_fast(
        xa_be_leaf_st_iv_cases_a(),
        xa_append_fast(
            xa_be_leaf_st_iv_cases_b(),
            xa_append_fast(xa_be_leaf_st_r2_iv_cases(), xa_be_leaf_st_p2b_iv_cases())
        )
    ),
    0
))).

%% C parameter lists of the fixtures.
xa_be_leaf_st_pp() ->
    [["p" | "c-ptr"], ["out" | "c-ptr"]].

xa_be_leaf_st_uu() ->
    [["a" | "u64"], ["b" | "u64"]].

xa_be_leaf_st_ff() ->
    [["a" | "f64"], ["b" | "f64"]].

%% Unified-pipeline positive cases (tier, tags, uniform return, collapsed builtins, witnesses).
xa_be_leaf_st_unify_cases_a() ->
    Pkt = xa_be_leaf_st_unify(xa_be_leaf_fx_pkt(), xa_be_leaf_st_pp(), "int"),
    Mix = xa_be_leaf_st_unify(xa_be_leaf_fx_u64mix(), xa_be_leaf_st_uu(), "u64"),
    Add1 = xa_be_leaf_st_unify(xa_be_leaf_fx_add1(), [["x" | "i64"]], "i64"),
    Rd8 = xa_be_leaf_st_unify(xa_be_leaf_fx_readu8(), [["p" | "c-ptr"]], "i64"),
    Wr32 = xa_be_leaf_st_unify(xa_be_leaf_fx_writei32(), [["p" | "c-ptr"], ["v" | "i64"]], "i64"),
    Rd64 = xa_be_leaf_st_unify(xa_be_leaf_fx_rdi64(), [["p" | "c-ptr"]], "int"),
    Rdbe = xa_be_leaf_st_unify(xa_be_leaf_fx_rdu64be(), [["p" | "c-ptr"]], "u64"),
    [
        ["pkt-parse-tier1", xa_be_leaf_st_sum(Pkt), [["tagged-56-ptr", "tagged-56-ptr"], ["i64"], 0]],
        ["pkt-parse-store-kept", xa_be_leaf_st_has_op_p(al_nth(1, Pkt), "l.store", nil), true],
        ["pkt-parse-no-tc-load", xa_be_leaf_st_has_op_p(al_nth(1, Pkt), "l.tc.load", nil), nil],
        [
            "pkt-parse-lfn-attrs",
            case al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(al_nth(0, Pkt)), "no-tc")) of
                true ->
                    xa_air_v_has_attr_p(xa_air_fn_attrs(al_nth(0, Pkt)), "noguard");
                false -> nil
            end,
            true
        ],
        [
            "pkt-parse-unpriv-attrs",
            case xa_air_v_has_attr_p(xa_air_fn_attrs(al_nth(1, Pkt)), "no-tc") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_v_has_attr_p(xa_air_fn_attrs(al_nth(1, Pkt)), "noguard")
            end,
            nil
        ],
        ["u64-mix-raw-carriers", xa_be_leaf_st_sum(Mix), [["raw-u64-mod", "raw-u64-mod"], ["i64"], 0]],
        ["u64-mix-script", xa_be_leaf_st_rules(al_nth(2, Mix)), ["r11u", "r11u", "r5", "r6", "r6final"]],
        ["add1-tier2-one-bail", xa_be_leaf_st_sum(Add1), [["tagged-61-signed"], ["i64"], 1]],
        ["read-u8-tier1", xa_be_leaf_st_sum(Rd8), [["tagged-56-ptr"], ["i64"], 0]],
        [
            "write-i32-tier2-two-bails",
            xa_be_leaf_st_sum(Wr32),
            [["tagged-56-ptr", "tagged-61-signed"], ["i64"], 2]
        ],
        ["read-i64-collapsed-tier1", xa_be_leaf_st_sum(Rd64), [["tagged-56-ptr"], ["i64"], 0]],
        ["read-i64-r3", (not al_null(member("r3", xa_be_leaf_st_rules(al_nth(2, Rd64))))), true],
        ["read-i64-no-cold-call", xa_be_leaf_st_has_op_p(al_nth(1, Rd64), "call.rt", nil), nil],
        ["read-u64-be-r3-unsigned", (not al_null(member("r3", xa_be_leaf_st_rules(al_nth(2, Rdbe))))), true],
        ["read-u64-be-neg-ret-pre-check", xa_be_leaf_st_sum(Rdbe), [["tagged-56-ptr"], ["i64"], 1]]
    ].

%% Second batch: division witnesses, `f64`/`bool` carriers, controls that must decline.
xa_be_leaf_st_unify_cases_b() ->
    Divs = xa_be_leaf_st_unify(xa_be_leaf_fx_divs(), [["a" | "i64"], ["b" | "i64"]], "i64"),
    Divg = xa_be_leaf_st_unify(xa_be_leaf_fx_divg(), xa_be_leaf_st_uu(), "u64"),
    Fadd = xa_be_leaf_st_unify(xa_be_leaf_fx_f64add(), xa_be_leaf_st_ff(), "f64"),
    Flt = xa_be_leaf_st_unify(xa_be_leaf_fx_f64lt(), xa_be_leaf_st_ff(), "bool"),
    Fmax = xa_be_leaf_st_unify(xa_be_leaf_fx_f64max(), xa_be_leaf_st_ff(), "f64"),
    Mix4 = xa_be_leaf_st_unify(
        xa_be_leaf_fx_mix4(),
        [["a" | "f64"], ["n" | "i64"], ["b" | "f64"], ["c" | "bool"]],
        "f64"
    ),
    Mri = xa_be_leaf_st_unify(xa_be_leaf_fx_mixreti64(), [["a" | "f64"], ["b" | "f64"], ["n" | "i64"]], "i64"),
    [
        ["div-s-w2-nz", xa_be_leaf_st_has_op_p(al_nth(1, Divs), "l.sdiv", "nz"), true],
        ["div-u64-w2-nz-through-param", xa_be_leaf_st_has_op_p(al_nth(1, Divg), "l.udiv", "nz"), true],
        ["div-u64-no-u32", xa_be_leaf_st_has_op_p(al_nth(1, Divg), "l.udiv", "u32"), nil],
        ["f64-add-raw", xa_be_leaf_st_sum(Fadd), [["raw-f64", "raw-f64"], ["f64"], 0]],
        ["f64-add-box-gone", xa_be_leaf_st_has_op_p(al_nth(1, Fadd), "l.alloc", nil), nil],
        ["f64-add-fadd-kept", xa_be_leaf_st_has_op_p(al_nth(1, Fadd), "l.fadd", nil), true],
        ["f64-lt-bool-ret", xa_be_leaf_st_sum(Flt), [["raw-f64", "raw-f64"], ["i64"], 0]],
        ["f64-max-select-promoted", xa_be_leaf_st_sum(Fmax), [["raw-f64", "raw-f64"], ["f64"], 0]],
        [
            "mix-4-carriers",
            xa_be_leaf_st_sum(Mix4),
            [["raw-f64", "tagged-61-signed", "raw-f64", "raw-bool"], ["f64"], 0]
        ],
        ["mix-ret-i64", xa_be_leaf_st_sum(Mri), [["raw-f64", "raw-f64", "tagged-61-signed"], ["i64"], 0]],
        [
            "e-s3-f64-truthiness-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_s3(), [["x" | "f64"]], "i64"),
            nil
        ],
        ["noop-alloc-declines", xa_be_leaf_st_unify(xa_be_leaf_fx_noop(), [["x" | "i64"]], "i64"), nil],
        [
            "read-i64-fx-never-collapses",
            xa_be_leaf_st_unify(xa_be_leaf_fx_rdi64fx(), [["p" | "c-ptr"]], "i64"),
            nil
        ],
        [
            "f32-param-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_f64add(), [["a" | "f32"], ["b" | "f32"]], "f32"),
            nil
        ]
    ].

%% Unified-pipeline self-test entry: "OK <n>" or raises.
xa_be_leaf_unify_selftest() ->
    ("OK " ++ al_str(xa_be_leaf_st_loop(
    "xa-be-leaf-unify-selftest",
    xa_append_fast(xa_be_leaf_st_unify_cases_a(), xa_be_leaf_st_unify_cases_b()),
    0
))).

%% Rebuild AIR function f with function attributes attrs.
xa_be_leaf_st_with_attrs(F, Attrs) ->
    xa_air_mk_fn(
        xa_air_fn_name(F),
        xa_air_fn_params(F),
        xa_air_fn_rets(F),
        xa_air_fn_effects(F),
        xa_air_fn_caps(F),
        xa_air_fn_blocks(F),
        xa_air_fn_valtbl(F),
        xa_air_fn_valord(F),
        xa_air_fn_blkidx(F),
        Attrs
    ).

%% A forged clone from replay-state ref keeping f's effect mask (only the mutation differs).
xa_be_leaf_st_forge(F, Ref) ->
    G = xa_be_leaf_rw_to_fn(Ref),
    xa_air_mk_fn(
        xa_air_fn_name(G),
        xa_air_fn_params(G),
        xa_air_fn_rets(G),
        xa_air_fn_effects(F),
        xa_air_fn_caps(G),
        xa_air_fn_blocks(G),
        xa_air_fn_valtbl(G),
        xa_air_fn_valord(G),
        xa_air_fn_blkidx(G),
        xa_air_fn_attrs(G)
    ).

%% Clone f with the first instruction of opcode op in block bn deleted.
xa_be_leaf_st_drop_op(F, Bn, Op) ->
    Ref = xa_be_leaf_rw_of_fn(F, nil, nil),
    B = xa_be_leaf_rw_blk(Ref, Bn),
    xa_be_leaf_st_forge(
        F,
        xa_be_leaf_rw_put_blk(
            Ref,
            xa_be_leaf_rb_mk(
                Bn,
                xa_be_leaf_rb_params(B),
                xa_be_leaf_st_rm_op(xa_be_leaf_rb_insts(B), Op),
                xa_be_leaf_rb_term(B),
                xa_be_leaf_rb_attrs(B)
            )
        )
    ).

xa_be_leaf_st_rm_op(Is, Op) ->
    xa_be_leaf_st_rm_op_acc(Is, Op, nil).

xa_be_leaf_st_rm_op_acc(Is, Op, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> lists:reverse(Acc);
        false -> case (xa_be_leaf_rw_op(al_car(Is)) =:= Op) of
            true -> xa_rev_prepend(Acc, al_cdr(Is));
            false -> xa_be_leaf_st_rm_op_acc(al_cdr(Is), Op, al_cons(al_car(Is), Acc))
        end
    end.

%% Clone f with the instructions k and k+1 of block bn swapped.
xa_be_leaf_st_swap2(F, Bn, K) ->
    Ref = xa_be_leaf_rw_of_fn(F, nil, nil),
    B = xa_be_leaf_rw_blk(Ref, Bn),
    xa_be_leaf_st_forge(
        F,
        xa_be_leaf_rw_put_blk(
            Ref,
            xa_be_leaf_rb_mk(
                Bn,
                xa_be_leaf_rb_params(B),
                xa_be_leaf_st_swap_at(xa_be_leaf_rb_insts(B), K),
                xa_be_leaf_rb_term(B),
                xa_be_leaf_rb_attrs(B)
            )
        )
    ).

xa_be_leaf_st_swap_at(Is, K) ->
    xa_be_leaf_st_swap_at_acc(Is, K, nil).

xa_be_leaf_st_swap_at_acc(Is, K, Acc) ->
    case (K =:= 0) of
        true -> xa_rev_prepend(Acc, [al_nth(1, Is) | al_cons(al_car(Is), al_cdr(al_cdr(Is)))]);
        false -> xa_be_leaf_st_swap_at_acc(al_cdr(Is), al_wrap((K - 1)), al_cons(al_car(Is), Acc))
    end.

%% Clone f with block bn's terminator replaced by tm, or its parameters dropped.
xa_be_leaf_st_set_term(F, Bn, Tm) ->
    xa_be_leaf_st_forge(F, xa_be_leaf_rw_set_term(xa_be_leaf_rw_of_fn(F, nil, nil), Bn, Tm)).

xa_be_leaf_st_drop_params(F, Bn) ->
    Ref = xa_be_leaf_rw_of_fn(F, nil, nil),
    B = xa_be_leaf_rw_blk(Ref, Bn),
    xa_be_leaf_st_forge(
        F,
        xa_be_leaf_rw_put_blk(
            Ref,
            xa_be_leaf_rb_mk(Bn, nil, xa_be_leaf_rb_insts(B), xa_be_leaf_rb_term(B), xa_be_leaf_rb_attrs(B))
        )
    ).

%% Validator verdict on fixture src with clone u and script sc.
xa_be_leaf_st_val(Src, Cps, Cret, U, Sc) ->
    xa_be_leaf_ub_verify_fn(xa_be_leaf_st_fn(Src, ""), U, Cps, Cret, Sc).

%% Script without its k-th step / with its last two steps swapped / with an extra step.
xa_be_leaf_st_drop_nth(Xs, K) ->
    xa_be_leaf_rw_drop_nth(Xs, K).

xa_be_leaf_st_swap_last2(Xs) ->
    R = lists:reverse(Xs),
    lists:reverse([al_nth(1, R) | al_cons(al_car(R), al_cdr(al_cdr(R)))]).

%% Forged-clone and forged-script rejections on real kernels.
xa_be_leaf_st_replay_cases_a() ->
    Pk = xa_be_leaf_fx_pkt(),
    Pp = xa_be_leaf_st_pp(),
    R = xa_be_leaf_st_unify(Pk, Pp, "int"),
    U = al_nth(1, R),
    Sc = al_nth(2, R),
    Fm = xa_be_leaf_fx_mix4(),
    Fcp = [["a" | "f64"], ["n" | "i64"], ["b" | "f64"], ["c" | "bool"]],
    Rm = xa_be_leaf_st_unify(Fm, Fcp, "f64"),
    Fpre = xa_be_leaf_st_fn(Fm, ""),
    [
        ["sanity-pkt-validates", xa_be_leaf_st_val(Pk, Pp, "int", U, Sc), true],
        ["sanity-mix4-validates", xa_be_leaf_st_val(Fm, Fcp, "f64", al_nth(1, Rm), al_nth(2, Rm)), true],
        ["missing-step-rejects", xa_be_leaf_st_val(Pk, Pp, "int", U, xa_be_leaf_st_drop_nth(Sc, 4)), nil],
        [
            "reordered-steps-reject",
            xa_be_leaf_st_val(Pk, Pp, "int", U, xa_append_fast(al_cdr(Sc), [al_car(Sc)])),
            nil
        ],
        [
            "commuting-r10-steps-still-validate",
            xa_be_leaf_st_val(Pk, Pp, "int", U, xa_be_leaf_st_swap_last2(Sc)),
            true
        ],
        [
            "extra-step-rejects",
            xa_be_leaf_st_val(Pk, Pp, "int", U, xa_append_fast(Sc, [[99, r1, "entry"]])),
            nil
        ],
        [
            "unproven-fold-rejects",
            xa_be_leaf_st_val(Pk, Pp, "int", U, al_cons([1, r1, "lb_0"], al_cdr(al_cdr(al_cdr(al_cdr(Sc)))))),
            nil
        ],
        [
            "no-tc-on-unpriv-rejects",
            xa_be_leaf_st_val(
                Pk,
                Pp,
                "int",
                xa_be_leaf_st_with_attrs(U, al_cons("no-tc", xa_air_fn_attrs(U))),
                Sc
            ),
            nil
        ],
        [
            "noguard-on-unpriv-rejects",
            xa_be_leaf_st_val(
                Pk,
                Pp,
                "int",
                xa_be_leaf_st_with_attrs(U, al_cons("noguard", xa_air_fn_attrs(U))),
                Sc
            ),
            nil
        ],
        [
            "deleted-store-rejects",
            xa_be_leaf_st_val(Pk, Pp, "int", xa_be_leaf_st_drop_op(U, "ffv_34", "l.store"), Sc),
            nil
        ],
        [
            "deleted-store-effects-check",
            xa_be_leaf_ub_effects_ok_p(
                xa_be_leaf_st_fn(Pk, ""),
                xa_be_leaf_st_drop_op(U, "ffv_34", "l.store"),
                maps:get("log", xa_be_leaf_ub_replay(xa_be_leaf_rw_of_fn(xa_be_leaf_st_fn(Pk, ""), Pp, "int"), Sc), nil)
            ),
            nil
        ],
        [
            "reordered-fp-effects-check",
            xa_be_leaf_ub_effects_ok_p(
                Fpre,
                xa_be_leaf_st_swap2(al_nth(1, Rm), "thn_0", 1),
                maps:get("log", xa_be_leaf_ub_replay(xa_be_leaf_rw_of_fn(Fpre, Fcp, "f64"), al_nth(2, Rm)), nil)
            ),
            nil
        ],
        [
            "reordered-fp-rejects",
            xa_be_leaf_st_val(Fm, Fcp, "f64", xa_be_leaf_st_swap2(al_nth(1, Rm), "thn_0", 1), al_nth(2, Rm)),
            nil
        ],
        [
            "dropped-ret-for-bail-rejects",
            xa_be_leaf_st_val(Pk, Pp, "int", xa_be_leaf_st_set_term(U, "els_11", xa_be_leaf_rw_bail_term()), Sc),
            nil
        ],
        [
            "dropped-ret-exits-check",
            xa_be_leaf_ub_exits_ok_p(
                xa_be_leaf_st_fn(Pk, ""),
                xa_be_leaf_st_set_term(U, "els_11", xa_be_leaf_rw_bail_term()),
                maps:get("log", xa_be_leaf_ub_replay(xa_be_leaf_rw_of_fn(xa_be_leaf_st_fn(Pk, ""), Pp, "int"), Sc), nil)
            ),
            nil
        ],
        [
            "exits-check-accepts-real-clone",
            xa_be_leaf_ub_exits_ok_p(
                xa_be_leaf_st_fn(Pk, ""),
                U,
                maps:get("log", xa_be_leaf_ub_replay(xa_be_leaf_rw_of_fn(xa_be_leaf_st_fn(Pk, ""), Pp, "int"), Sc), nil)
            ),
            true
        ],
        [
            "param-pruned-arg-kept-rejects",
            xa_be_leaf_st_val(Pk, Pp, "int", xa_be_leaf_st_drop_params(U, "ffjn_14"), Sc),
            nil
        ]
    ].

%% Hostile reference IR: each mutation removes a proof obligation, so the transaction rejects and cloning declines (or
%% the carrier falls back to its tagged tag).
xa_be_leaf_st_replay_cases_b() ->
    Rd = xa_be_leaf_fx_rdi64(),
    P1 = [["p" | "c-ptr"]],
    Mx = xa_be_leaf_fx_u64mix(),
    Uu = xa_be_leaf_st_uu(),
    Fa = xa_be_leaf_fx_f64add(),
    [
        [
            "r3-wrong-offset-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_st_mut(
                    Rd,
                    "(= (v8 val) (h.const (i 0)) (facts fix))",
                    "(= (v8 val) (h.const (i 1)) (facts fix))"
                ),
                P1,
                "int"
            ),
            nil
        ],
        [
            "r3-other-builtin-fits-declines",
            xa_be_leaf_st_unify(xa_be_leaf_st_mut(Rd, "rt_ffi_read_i64", "rt_ffi_read_u64_be"), P1, "int"),
            nil
        ],
        [
            "r3-missing-base-positive-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_st_mut(
                    xa_be_leaf_st_mut(Rd, "(br l_7 thn_5 orfx_20)", "(jump thn_5)"),
                    "(= (fpp14 b1) (l.gt fpw11 (i 0)))",
                    "(= (fpp14 b1) (l.ge fpw11 (i 0)))"
                ),
                P1,
                "int"
            ),
            nil
        ],
        [
            "r3-ffok-store-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_st_mut(
                    Rd,
                    "(jump ffjn_8 ffx27)",
                    "(l.store (type i64) ffp21 (i 8) ffv23) (jump ffjn_8 ffx27)"
                ),
                P1,
                "int"
            ),
            nil
        ],
        [
            "r3-narrow-ret-guard-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_st_mut(Rd, "(br mgk31 orok_18 orn_16)", "(br mgk31 orok_18 ortr_19)"),
                P1,
                "int"
            ),
            nil
        ],
        ["r3-u64-ret-of-signed-post-effect-declines", xa_be_leaf_st_unify(Rd, P1, "u64"), nil],
        [
            "r3-cold-sunk-offset-const-collapses",
            begin
                Sunk = xa_be_leaf_st_mut(
                    xa_be_leaf_st_mut(Rd, "(= (v8 val) (h.const (i 0)) (facts fix))", ""),
                    "(= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))",
                    "(= (v8 val) (h.const (i 0)) (facts fix)) (= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))"
                ),
                xa_be_leaf_st_sum(xa_be_leaf_st_unify(Sunk, P1, "int"))
            end,
            [["tagged-56-ptr"], ["i64"], 0]
        ],
        [
            "r3-cold-sunk-extra-store-declines",
            begin
                Bad = xa_be_leaf_st_mut(
                    Rd,
                    "(= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))",
                    "(l.store (type i64) ffp21 (i 8) ffv23) (= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))"
                ),
                xa_be_leaf_st_unify(Bad, P1, "int")
            end,
            nil
        ],
        [
            "r3-cold-sunk-wrong-offset-declines",
            begin
                Bad_1 = xa_be_leaf_st_mut(
                    xa_be_leaf_st_mut(Rd, "(= (v8 val) (h.const (i 0)) (facts fix))", ""),
                    "(= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))",
                    "(= (v8 val) (h.const (i 8)) (facts fix)) (= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))"
                ),
                xa_be_leaf_st_unify(Bad_1, P1, "int")
            end,
            nil
        ],
        [
            "r4-shr-fast-arm-no-raw",
            al_car(al_car(xa_be_leaf_st_sum(xa_be_leaf_st_unify(xa_be_leaf_st_mut(Mx, "(l.sar l_0 (i 3))", "(l.shr l_0 (i 3))"), Uu, "u64")))),
            "tagged-60-unsigned"
        ],
        [
            "r4-swapped-polarity-no-raw",
            xa_be_leaf_st_raw_a_p(xa_be_leaf_st_unify(xa_be_leaf_st_mut(Mx, "(br l_11 lb_0 lb_1)", "(br l_11 lb_1 lb_0)"), Uu, "u64")),
            nil
        ],
        [
            "r11-leftover-use-no-raw",
            xa_be_leaf_st_raw_a_p(xa_be_leaf_st_unify(xa_be_leaf_st_mut(Mx, "(l.add l_8 l_14)", "(l.add l_0 l_14)"), Uu, "u64")),
            nil
        ],
        [
            "r5f-box-escapes-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_st_mut(Fa, "(ret r4)", "(= (esc val) (call.rt (sym rt_b_cons) r4 r4)) (ret r4)"),
                xa_be_leaf_st_ff(),
                "f64"
            ),
            nil
        ],
        [
            "hconst-out-of-range-declines",
            xa_be_leaf_st_unify(
                "(air-module m (func f ((x val)) -> (val) (attrs (effects trap)) (block entry ((x val)) (= (v val) (h.const (i 1152921504606846976))) (ret v))))",
                [["x" | "i64"]],
                "i64"
            ),
            nil
        ]
    ].

xa_be_leaf_st_raw_a_p(R) ->
    ((is_list(R) andalso R =/= []) andalso (al_car(al_car(xa_be_leaf_st_sum(R))) =:= "raw-u64-mod")).

%% Replay-validator self-test entry: "OK <n>" or raises.
xa_be_leaf_replay_selftest() ->
    ("OK " ++ al_str(xa_be_leaf_st_loop(
    "xa-be-leaf-replay-selftest",
    xa_append_fast(
        xa_be_leaf_st_replay_cases_a(),
        xa_append_fast(xa_be_leaf_st_replay_cases_b(), xa_be_leaf_st_r2_rw_cases())
    ),
    0
))).

%% `(ok . joined-errors)` of the compiler verifier on the first function of AIR text src through the 5-argument
%% `xa-air-v-verify-fn-opts` (unprivileged) or `xa-air-v-verify-fn-opts2` with allow-leaf-bail-p.
xa_be_leaf_st_v5(Src) ->
    F = xa_be_leaf_st_fn(Src, ""),
    R = xa_air_v_verify_fn_opts(F, nil, al_put(#{}, xa_air_fn_name(F), F), #{}, nil),
    al_cons(al_car(R), xa_be_leaf_st_join(al_nth(1, R), "")).

xa_be_leaf_st_v6(Src, Lb) ->
    F = xa_be_leaf_st_fn(Src, ""),
    R = xa_air_v_verify_fn_opts2(F, nil, al_put(#{}, xa_air_fn_name(F), F), #{}, nil, Lb),
    al_cons(al_car(R), xa_be_leaf_st_join(al_nth(1, R), "")).

xa_be_leaf_st_join(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_be_leaf_st_join(al_cdr(Xs), (Acc ++ al_str(al_car(Xs)) ++ "; "))
    end.

xa_be_leaf_st_says_p(R, Needle) ->
    ((not al_truthy(al_car(R))) andalso (string_find(al_cdr(R), Needle, 0) >= 0)).

%% Number of errors the trap-kind checker pushes for terminator operands targs under allow-leaf-bail-p.
xa_be_leaf_st_trap_errs(Targs, Lb) ->
    xa_list_len(xa_air_v_check_trap_term(Targs, "f", "b", nil, Lb, nil)).

%% Verifier rejection cases: separate unprivileged `"noguard"` and `"no-tc"` fixtures, and the normalized `leaf_bail`
%% deny rule through the public parse path and injected at the checker for spellings the parser cannot express.
xa_be_leaf_st_verify_cases() ->
    Ng = "(air-module m (func f ((x val)) -> (val) (attrs noguard) (block entry ((x val)) (ret x))))",
    Nt = "(air-module m (func f ((x val)) -> (val) (attrs no-tc) (block entry ((x val)) (ret x))))",
    Lb = "(air-module m (func f ((x val)) -> (val) (attrs (effects trap noreturn)) (block entry ((x val)) (trap \"leaf_bail\"))))",
    Lbx = "(air-module m (func f ((x val)) -> (val) (attrs (effects trap noreturn)) (block entry ((x val)) (trap \"leaf_bail\" x))))",
    Ok = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (ret x))))",
    [
        [
            "noguard-only-opts",
            xa_be_leaf_st_says_p(xa_be_leaf_st_v5(Ng), "noguard requires privileged module"),
            true
        ],
        [
            "noguard-only-opts2",
            xa_be_leaf_st_says_p(xa_be_leaf_st_v6(Ng, true), "noguard requires privileged module"),
            true
        ],
        [
            "no-tc-only-opts",
            xa_be_leaf_st_says_p(xa_be_leaf_st_v5(Nt), "no-tc requires privileged module"),
            true
        ],
        [
            "no-tc-only-opts2",
            xa_be_leaf_st_says_p(xa_be_leaf_st_v6(Nt, true), "no-tc requires privileged module"),
            true
        ],
        ["no-tc-only-no-noguard-msg", xa_be_leaf_st_says_p(xa_be_leaf_st_v5(Nt), "noguard"), nil],
        ["plain-fn-accepted", al_car(xa_be_leaf_st_v5(Ok)), true],
        [
            "leaf-bail-opts-5arg-rejects",
            xa_be_leaf_st_says_p(xa_be_leaf_st_v5(Lb), "leaf_bail is reserved"),
            true
        ],
        [
            "leaf-bail-opts2-nil-rejects",
            xa_be_leaf_st_says_p(xa_be_leaf_st_v6(Lb, nil), "leaf_bail is reserved"),
            true
        ],
        ["leaf-bail-opts2-t-accepts", al_car(xa_be_leaf_st_v6(Lb, true)), true],
        [
            "leaf-bail-extra-operand-rejects",
            xa_be_leaf_st_says_p(xa_be_leaf_st_v6(Lbx, true), "takes no extra operands"),
            true
        ],
        ["inject-imm-kind", xa_be_leaf_st_trap_errs([['imm-kind', "leaf_bail"]], nil), 1],
        ["inject-imm-sym", xa_be_leaf_st_trap_errs([['imm-sym', "leaf_bail"]], nil), 1],
        ["inject-imm-str", xa_be_leaf_st_trap_errs([['imm-str', "leaf_bail"]], nil), 1],
        ["inject-bare-string", xa_be_leaf_st_trap_errs(["leaf_bail"], nil), 1],
        ["inject-bare-symbol", xa_be_leaf_st_trap_errs([leaf_bail], nil), 1],
        ["inject-allowed-imm-str", xa_be_leaf_st_trap_errs([['imm-str', "leaf_bail"]], true), 0],
        ["inject-allowed-bare-symbol", xa_be_leaf_st_trap_errs([leaf_bail], true), 0],
        ["inject-type-trap-unchanged", xa_be_leaf_st_trap_errs([['imm-sym', "type"]], nil), 0]
    ].

%% Verifier self-test entry: "OK <n>" or raises.
xa_be_leaf_verify_selftest() ->
    ("OK " ++ al_str(xa_be_leaf_st_loop("xa-be-leaf-verify-selftest", xa_be_leaf_st_verify_cases(), 0))).

%% A `no-tc` function holding `(trap "leaf_bail")` (the attribute alone is never a clone context).
xa_be_leaf_st_bail_fn() ->
    xa_be_leaf_st_fn(
        "(air-module m (func f ((x val)) -> (val) (attrs no-tc (effects trap noreturn)) (block entry ((x val)) (trap \"leaf_bail\"))))",
        ""
    ).

%% Compile it for x86-64 (must raise the hard compiler error).
xa_be_leaf_st_bail_lower_x64() ->
    F = xa_be_leaf_st_bail_fn(),
    xa_be_x64_compile_fn_ra_sv_td_nhr(
        F,
        al_put(#{}, xa_air_fn_name(F), ["f", ""]),
        #{},
        xa_cmod_new(),
        nil,
        true,
        xa_be_x64_leaf_ra_tgt_sysv(),
        #{},
        nil,
        nil,
        nil
    ).

%% Compile it for AArch64 (must raise the hard compiler error).
xa_be_leaf_st_bail_lower_a64() ->
    F = xa_be_leaf_st_bail_fn(),
    xa_be_a64_compile_fn_with_tgt_sv_nhr(
        F,
        al_put(#{}, xa_air_fn_name(F), ["f", ""]),
        #{},
        xa_cmod_new(),
        nil,
        true,
        xa_be_a64_leaf_ra_tgt(),
        #{},
        nil
    ).

%% Neon R1 CRITICAL-1: `x != y` against a COMPUTED negative singleton (`l.sub 0 8` on a c-ptr word, `l.neg 8` on a
%% non-negative int word) keeps `U(y) = top_u`, so the stripped unsigned point must be the word of the signed singleton.
xa_be_leaf_st_ne_ptr_src() ->
    ("(air-module m (func f ((p val)) -> (val) (block entry ((p val)) (= (w i64) (l.val.bits p))" ++ " (= (n1 i64) (l.sub (i 0) (i 8))) (= (c b1) (l.eq w n1)) (br c yes no)) (block yes () (ret p))" ++ " (block no () (= (c2 b1) (l.eq w (i 0))) (br c2 z nz)) (block z () (ret p)) (block nz () (ret p))))").

xa_be_leaf_st_ne_int_src() ->
    ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))" ++ " (= (g b1) (l.ge w (i 0))) (br g pos out)) (block pos () (= (n1 i64) (l.neg (i 8))) (= (c b1) (l.ne w n1))" ++ " (br c yes out)) (block yes () (= (c2 b1) (l.eq w (i 0))) (br c2 z nz)) (block z () (ret x)) (block nz () (ret x))" ++ " (block out () (ret x))))").

%% Neon R1 CRITICAL-2 / Sol R1 A1: a high product with bit 63 set takes the negative edge; the clone keeps the -2 return.
xa_be_leaf_st_umulh_src() ->
    ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (h i64) (l.umulh (i -1) (i -1)))" ++ " (= (c b1) (l.lt h (i 0))) (br c neg pos)) (block neg () (= (m val) (h.const (i -2))) (ret m))" ++ " (block pos () (= (z val) (h.const (i 0))) (ret z))))").

%% Neon R1 CRITICAL-3: a self-comparison `(l.le x x)` is never a loop bound, and a nested inner loop whose invariant
%% bound widens from -1 to top loses its stale zero-trip `bottom` continuation fact.
xa_be_leaf_st_le_self_src() ->
    ("(air-module m (func f ((n val)) -> (val) (block b0 ((n val)) (jump h (i 0)))" ++ " (block h ((x i64)) (= (c b1) (l.le x x)) (br c body exit)) (block body () (= (c2 b1) (l.lt x (i 10))) (br c2 step exit))" ++ " (block step () (= (x1 i64) (l.add x (i 1))) (jump h x1)) (block exit () (ret n))))").

xa_be_leaf_st_nested_src() ->
    ("(air-module m (func f ((n val)) -> (val) (block b0 ((n val)) (= (w i64) (l.val.bits n)) (jump oh (i -1)))" ++ " (block oh ((m i64)) (= (oc b1) (l.lt w (i 800))) (br oc obody exit)) (block obody () (= (nv i64) (l.add m (i 0))) (jump ih (i 0)))" ++ " (block ih ((i i64)) (= (ic b1) (l.lt i nv)) (br ic ibody ostep)) (block ibody () (= (i2 i64) (l.add i (i 3))) (jump ih i2))" ++ " (block ostep () (= (m2 i64) (l.mul m (i 2))) (jump oh m2)) (block exit () (ret n))))").

%% Neon R1 LOW-1: a narrow `l.select` over immediates is opaque top at its declared width.
xa_be_leaf_st_sel32_src() ->
    ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.eq w (i 0)))" ++ " (= (s i32) (l.select c (i 1) (i 2))) (ret x))))").

%% Values `(imm-i v)` returned by the `ret` terminators of AIR function f.
xa_be_leaf_st_ret_imms(F) ->
    xa_be_leaf_st_ret_imms_b(xa_air_fn_blocks(F), 0, nil).

xa_be_leaf_st_ret_imms_b(Bs, I, Acc) ->
    case (I >= xa_air_v_nblks(Bs)) of
        true -> lists:reverse(Acc);
        false ->
            Tm = xa_air_blk_term(xa_air_v_blk_at(Bs, I)),
            A = xa_air_term_args(Tm),
            xa_be_leaf_st_ret_imms_b(
                Bs,
                al_wrap((I + 1)),
                case ((al_str(xa_air_term_op(Tm)) =:= "ret") andalso
                    (is_list(A) andalso A =/= []) andalso
                    al_pairp(al_car(A)) andalso
                    (al_car(al_car(A)) =:= 'imm-i')) of
                    true -> al_cons(al_nth(1, al_car(A)), Acc);
                    false -> Acc
                end
            )
    end.

%% Round-2 interval-domain cases.
xa_be_leaf_st_r2_iv_cases() ->
    Top = xa_be_leaf_iv_top(),
    Umax = xa_be_leaf_iv_umax(),
    Np = xa_be_leaf_st_an(xa_be_leaf_st_ne_ptr_src(), [["p" | "tagged-56-ptr"]]),
    Ni = xa_be_leaf_st_an(xa_be_leaf_st_ne_int_src(), [["x" | "tagged-61-signed"]]),
    Ls = xa_be_leaf_st_an(xa_be_leaf_st_le_self_src(), [["n" | "tagged-61-signed"]]),
    Ns = xa_be_leaf_st_an(xa_be_leaf_st_nested_src(), [["n" | "tagged-61-signed"]]),
    Sl = xa_be_leaf_st_an(xa_be_leaf_st_sel32_src(), [["x" | "tagged-61-signed"]]),
    Mh = xa_be_leaf_iv_xfer("l.umulh", Top, Top, [var, "a"], [var, "b"], "i64"),
    Mm = xa_be_leaf_iv_xfer(
        "l.umulh",
        xa_be_leaf_iv_const(-1),
        xa_be_leaf_iv_const(-1),
        ['imm-i', -1],
        ['imm-i', -1],
        "i64"
    ),
    Rf = xa_be_leaf_iv_refine(
        "l.ne",
        xa_be_leaf_iv_norm(0, 576460752303423480, 0, 576460752303423480, true),
        xa_be_leaf_iv_norm(-8, -8, 0, Umax, true),
        true
    ),
    Ru = xa_be_leaf_iv_refine(
        "l.ne",
        xa_be_leaf_iv_norm(-1, 10, 0, Umax, nil),
        xa_be_leaf_iv_norm(xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax(), Umax, Umax, nil),
        true
    ),
    Ub = xa_be_leaf_st_unify(xa_be_leaf_st_umulh_src(), [["x" | "i64"]], "i64"),
    [
        ["r2-ne-computed-neg-singleton-keeps-zero", xa_be_leaf_iv_lo(al_car(Rf)), 0],
        [
            "r2-ne-unsigned-singleton-strips-its-signed-word",
            [xa_be_leaf_iv_lo(al_car(Ru)), xa_be_leaf_iv_uhi(al_car(Ru))],
            [0, 10]
        ],
        [
            "r2-ne-cptr-l-sub-neg-branch-undecided",
            xa_be_leaf_iv_decision(Np, xa_be_leaf_iv_bidx(Np, "no")),
            nil
        ],
        ["r2-ne-cptr-zero-arm-reachable", xa_be_leaf_iv_reached_p(Np, xa_be_leaf_iv_bidx(Np, "z")), true],
        ["r2-ne-int-l-neg-branch-undecided", xa_be_leaf_iv_decision(Ni, xa_be_leaf_iv_bidx(Ni, "yes")), nil],
        ["r2-ne-int-zero-arm-reachable", xa_be_leaf_iv_reached_p(Ni, xa_be_leaf_iv_bidx(Ni, "z")), true],
        [
            "r2-umulh-top-top-s-full",
            [xa_be_leaf_iv_lo(Mh), xa_be_leaf_iv_hi(Mh)],
            [xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax()]
        ],
        ["r2-umulh-top-top-u", [xa_be_leaf_iv_ulo(Mh), xa_be_leaf_iv_uhi(Mh)], [0, (Umax - 1)]],
        [
            "r2-umulh-max-max-not-nonneg",
            [xa_be_leaf_iv_lo(Mm), xa_be_leaf_iv_uhi(Mm)],
            [xa_be_leaf_iv_smin(), (Umax - 1)]
        ],
        [
            "r2-umulh-small-bridges-to-s",
            xa_be_leaf_iv_hi(
                xa_be_leaf_iv_xfer(
                    "l.umulh",
                    xa_be_leaf_iv_norm(0, 3, 0, 3, nil),
                    xa_be_leaf_iv_norm(0, 5, 0, 5, nil),
                    [var, "a"],
                    [var, "b"],
                    "i64"
                )
            ),
            0
        ],
        [
            "r2-umulh-negative-branch-replay-keeps-minus-2",
            ((is_list(Ub) andalso Ub =/= []) andalso
                (not al_null(member(-2, xa_be_leaf_st_ret_imms(al_nth(1, Ub)))))),
            true
        ],
        [
            "r2-le-self-not-a-loop-bound",
            maps:get("f", maps:get(xa_be_leaf_iv_bidx(Ls, "h"), maps:get("loops", Ls, nil), nil), nil),
            nil
        ],
        ["r2-le-self-body-undecided", xa_be_leaf_iv_decision(Ls, xa_be_leaf_iv_bidx(Ls, "body")), nil],
        ["r2-le-self-step-reachable", xa_be_leaf_iv_reached_p(Ls, xa_be_leaf_iv_bidx(Ls, "step")), true],
        [
            "r2-nested-inner-body-reachable",
            xa_be_leaf_iv_reached_p(Ns, xa_be_leaf_iv_bidx(Ns, "ibody")),
            true
        ],
        ["r2-nested-inner-header-undecided", xa_be_leaf_iv_decision(Ns, xa_be_leaf_iv_bidx(Ns, "ih")), nil],
        [
            "r2-nested-no-stale-ef",
            xa_be_leaf_iv_ef_stale(maps:get("ef", Ns, nil), xa_be_leaf_iv_bidx(Ns, "ih"), nil),
            nil
        ],
        [
            "r2-chk-rejects-stale-bot-ef",
            xa_be_leaf_iv_chk_all(
                al_put(Ns, "ef", al_put(maps:get("ef", Ns, nil), (al_str(xa_be_leaf_iv_bidx(Ns, "ih")) ++ ":1"), bot)),
                maps:get("rpo", Ns, nil)
            ),
            nil
        ],
        ["r2-select-i32-top", xa_be_leaf_iv_top_p(xa_be_leaf_iv_base(Sl, "s")), true]
    ].

%% Neon R1 CRITICAL-4: P4C reads `p + off` on the `off <= 0` arm while the only `wp + wo` sum (with `S lo = 16`) lives
%% in the sibling `off > 0` arm, which does not dominate the load; R3 must decline. `p4` (the real `-O2` shape with its
%% dominating `(l.gt sum 0)` guard) stays a positive control.
xa_be_leaf_st_p4_head() ->
    [
        "  (func p4c ((p val) (o val)) -> (val)",
        "    (attrs (effects read write alloc move hp trap div noreturn) (caps ffi) loop-opt)",
        "    (block entry ((p val) (o val)) (= (l_0 i64) (l.val.bits p)) (= (l_1 i64) (l.and l_0 (i 7))) (= (mgk1 b1) (l.eq l_1 (i 0)))",
        "      (br mgk1 orok_3 orn_1))",
        "    (block orn_1 () (= (mgk3 b1) (l.eq l_1 (i 6))) (br mgk3 orok_3 ortr_4))",
        "    (block ortr_4 () (attrs cold) (trap (sym type)))",
        "    (block orok_3 () (= (l_4 i64) (l.val.bits o)) (= (l_5 i64) (l.and l_4 (i 7))) (= (mgk6 b1) (l.eq l_5 (i 0))) (br mgk6 orok_8 orn_6))",
        "    (block orn_6 () (= (mgk8 b1) (l.eq l_5 (i 6))) (br mgk8 orok_8 ortr_9))",
        "    (block ortr_9 () (attrs cold) (trap (sym type)))",
        "    (block orok_8 () (= (v12 val) (h.const (i 0)) (facts fix)) (= (l_10 b1) (l.eq l_1 (i 0))) (br l_10 lb_0 lb_1))",
        "    (block lb_0 () (= (l_11 b1) (l.gt l_0 (i 0))) (br l_11 thn_10 orfx_25))",
        "    (block lb_1 () (attrs cold) (= (l_12 val) (call.rt (sym rt_b_gt) p v12)) (= (l_13 i64) (l.val.bits l_12))",
        "      (= (l_14 b1) (l.ne l_13 (i 7))) (br l_14 thn_10 orfx_25))",
        "    (block thn_10 () (= (sbm14 i64) (l.tc.load (type i64) (sym sandbox))) (= (sbc15 b1) (l.eq sbm14 (i 2))) (br sbc15 ffcl_12 sbo_14))",
        "    (block sbo_14 () (= (fpw16 i64) (l.val.bits p)) (= (fpt17 i64) (l.and fpw16 (i 7))) (= (fpf18 b1) (l.eq fpt17 (i 0)))",
        "      (br fpf18 ffp_15 ffcl_12))",
        "    (block ffp_15 () (= (fpp19 b1) (l.gt fpw16 (i 0))) (br fpp19 ffo_16 ffcl_12))",
        "    (block ffo_16 () (= (fow20 i64) (l.val.bits o)) (= (fot21 i64) (l.and fow20 (i 7))) (= (fof22 b1) (l.eq fot21 (i 0)))"
    ].

xa_be_leaf_st_p4_tail() ->
    [
        "    (block fff_18 () (= (ffb25 i64) (l.shr fpw16 (i 3))) (= (ffp26 ptr) (l.i64.to.ptr ffb25) (cap ffi)) (= (ffo27 i64) (l.sar fow20 (i 3)))",
        "      (= (ffv28 i64) (l.loadx (type i64) ffp26 ffo27 (i 1) (i 0))) (= (ffh29 i64) (l.shl ffv28 (i 3))) (= (ffk30 i64) (l.sar ffh29 (i 3)))",
        "      (= (ffq31 b1) (l.eq ffk30 ffv28)) (br ffq31 ffok_19 ffcl_12))",
        "    (block ffok_19 () (= (ffx32 val) (l.fix.word ffh29) (attr tag0 t)) (jump ffjn_13 ffx32))",
        "    (block ffcl_12 () (attrs cold) (= (ffc33 val) (call.rt (sym rt_ffi_read_i64) p o) (cap ffi)) (jump ffjn_13 ffc33))",
        "    (block ffjn_13 ((ffr_34 val)) (= (l_15 i64) (l.val.bits ffr_34)) (= (l_16 i64) (l.and l_15 (i 7))) (= (mgk36 b1) (l.eq l_16 (i 0)))",
        "      (br mgk36 orok_23 orn_21))",
        "    (block orn_21 () (= (mgk38 b1) (l.eq l_16 (i 6))) (br mgk38 orok_23 ortr_24))",
        "    (block ortr_24 () (attrs cold) (trap (sym type)))",
        "    (block orok_23 () (ret ffr_34))",
        "    (block orfx_25 () (= (rfx43 val) (h.const (i -1)) (facts fix)) (ret rfx43)))"
    ].

xa_be_leaf_st_p4c_src() ->
    xa_be_leaf_fx_mod(
        xa_append_fast(
            xa_be_leaf_st_p4_head(),
            xa_append_fast(
                [
                    "      (br fof22 okp ffcl_12))",
                    "    (block okp () (= (opos b1) (l.gt fow20 (i 0))) (br opos sib fff_18))",
                    "    (block sib () (= (fsu23 i64) (l.add fpw16 fow20)) (= (r5 val) (h.const (i 5)) (facts fix)) (ret r5))"
                ],
                xa_be_leaf_st_p4_tail()
            )
        )
    ).

xa_be_leaf_st_p4_src() ->
    xa_be_leaf_fx_mod(
        xa_append_fast(
            xa_be_leaf_st_p4_head(),
            xa_append_fast(
                [
                    "      (br fof22 ffs_17 ffcl_12))",
                    "    (block ffs_17 () (= (fsu23 i64) (l.add fpw16 fow20)) (= (fsk24 b1) (l.gt fsu23 (i 0))) (br fsk24 fff_18 ffcl_12))"
                ],
                xa_be_leaf_st_p4_tail()
            )
        )
    ).

%% Sol R1 A2: unused effectful AIR-L results that R10 must never delete and the replay must never let a clone drop.
xa_be_leaf_st_eff_src(Inst) ->
    ("(air-module m (func f ((p val)) -> (val) (attrs (effects read write alloc trap sync) (caps ffi))" ++ " (block entry ((p val)) (= (w i64) (l.val.bits p)) (= (b i64) (l.shr w (i 3))) (= (cp ptr) (l.i64.to.ptr b) (cap ffi))" ++ " " ++ Inst ++ " (= (r val) (h.const (i 1)) (facts fix)) (ret r))))").

xa_be_leaf_st_eff_insts() ->
    [
        ["o", "l.xadd", "(= (o i64) (l.xadd (type i64) cp (i 0) (i 1)) (ord sc))"],
        ["q", "l.alloc.fill", "(= (q ptr) (l.alloc.fill (i 24) (i 6152) (i 1)))"],
        ["o", "l.cas", "(= (o i64) (l.cas (type i64) cp (i 8) (i 0) (i 1)) (ord sc))"],
        ["s", "l.sys", "(= (s i64) (l.sys getpid))"]
    ].

%% Per effectful fixture: R10 refuses the dead result, and a clone with the instruction dropped fails effect accounting.
xa_be_leaf_st_eff_cases(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            X = al_car(Xs),
            F = xa_be_leaf_st_fn(xa_be_leaf_st_eff_src(al_nth(2, X)), ""),
            Ref = xa_be_leaf_rw_of_fn(F, [["p" | "c-ptr"]], "i64"),
            xa_be_leaf_st_eff_cases(
                al_cdr(Xs),
                [[
                    ("r2-replay-rejects-dropped-unused-" ++ al_nth(1, X)),
                    xa_be_leaf_ub_effects_ok_p(F, xa_be_leaf_st_drop_op(F, "entry", al_nth(1, X)), nil),
                    nil
                ] | [[("r2-r10-refuses-unused-" ++ al_nth(1, X)), xa_be_leaf_rw_r10(Ref, al_nth(0, X)), fail] | al_cons([("r2-effect-class-" ++ al_nth(1, X)), xa_be_leaf_rw_effect_op_p(al_nth(1, X)), true], Acc)]]
            )
    end.

%% Sol R1 A3 / Sol R2-M1: R8 cold-block footprints; positive dead boxing and negatives (an effect after a non-terminal
%% call, a PURE instruction after the call, a second call, a box stored as a VALUE into a non-box destination, a box
%% escaping through the terminator). The single slow call must be the block's last instruction (Sections 3.4-3.5).
xa_be_leaf_st_r8_src(ColdBody) ->
    ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc trap) (caps ffi))" ++ " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.eq w (i 0))) (br c ok cl)) (block ok () (ret x))" ++ " (block cl () (attrs cold) " ++ ColdBody ++ ") (block sink ((v val)) (ret v))))").

xa_be_leaf_st_r8(ColdBody) ->
    xa_be_leaf_rw_r8(
        xa_be_leaf_rw_of_fn(xa_be_leaf_st_fn(xa_be_leaf_st_r8_src(ColdBody), ""), [["x" | "i64"]], "i64"),
        "cl"
    ).

xa_be_leaf_st_r8_cases() ->
    Box = "(= (p ptr) (l.alloc (i 16) (i 4312))) (l.store (type i64) p (i 8) w) (= (b val) (l.tag p (i 5)))",
    Q = "(= (qb i64) (l.shr w (i 3))) (= (q ptr) (l.i64.to.ptr qb) (cap ffi))",
    [
        [
            "r2-r8-dead-boxing-accepted",
            (xa_be_leaf_st_r8((Box ++ " (= (r val) (call.rt (sym rt_ffi_write_f64) x b)) (ret r)")) =:= fail),
            nil
        ],
        [
            "r2-r8-trap-block-accepted",
            (xa_be_leaf_st_r8("(= (k i64) (l.add w (i 8))) (trap (sym type))") =:= fail),
            nil
        ],
        [
            "r2-r8-effect-after-call-declines",
            xa_be_leaf_st_r8((Q ++ " (= (r val) (call.rt (sym rt_b_gt) x x)) (l.store (type i64) q (i 0) w) (ret r)")),
            fail
        ],
        [
            "r2-r8-second-call-declines",
            xa_be_leaf_st_r8("(= (r val) (call.rt (sym rt_b_gt) x x)) (= (r2 val) (call.rt (sym rt_b_gt) r x)) (ret r2)"),
            fail
        ],
        [
            "r2-r8-box-stored-as-value-declines",
            xa_be_leaf_st_r8((Box ++ " " ++ Q ++ " (l.store (type i64) q (i 0) b) (= (r val) (call.rt (sym rt_b_gt) x x)) (ret r)")),
            fail
        ],
        [
            "r2-r8-box-escapes-terminator-declines",
            xa_be_leaf_st_r8((Box ++ " (= (r val) (call.rt (sym rt_b_gt) x b)) (jump sink b)")),
            fail
        ],
        ["r2-r8-no-call-no-trap-declines", xa_be_leaf_st_r8("(= (k i64) (l.add w (i 8))) (jump ok)"), fail],
        [
            "r3-r8-pure-add-after-call-declines",
            xa_be_leaf_st_r8("(= (r val) (call.rt (sym rt_b_gt) x x)) (= (k i64) (l.add w (i 8))) (ret r)"),
            fail
        ],
        [
            "r3-r8-pure-after-call-then-jump-declines",
            xa_be_leaf_st_r8("(= (r val) (call.rt (sym rt_b_gt) x x)) (= (k i64) (l.shr w (i 3))) (jump sink r)"),
            fail
        ],
        [
            "r3-r8-pure-before-terminal-call-accepted",
            (xa_be_leaf_st_r8("(= (k i64) (l.add w (i 8))) (= (r val) (call.rt (sym rt_b_gt) x x)) (ret r)") =:= fail),
            nil
        ],
        [
            "r3-r8-terminal-call-then-jump-accepted",
            (xa_be_leaf_st_r8("(= (r val) (call.rt (sym rt_b_gt) x x)) (jump sink r)") =:= fail),
            nil
        ]
    ].

%% Sol R1 C4: a chain of nb blocks whose entry holds ni dead pure instructions and whose last block returns a constant
%% (ni + 1 AIR-L instructions in all).
xa_be_leaf_st_chain_src(Nb, Ni) ->
    ("(air-module m (func f ((x val)) -> (val) (block entry ((x val))" ++ xa_be_leaf_st_dead_insts(Ni, 0, "") ++ case (Nb > 1) of
    true -> " (jump c1))";
    false -> " (= (r val) (h.const (i 1))) (ret r))"
end ++ xa_be_leaf_st_chain_blks(1, Nb, "") ++ "))").

xa_be_leaf_st_dead_insts(N, K, Acc) ->
    case (K >= N) of
        true -> Acc;
        false ->
            xa_be_leaf_st_dead_insts(
                N,
                al_wrap((K + 1)),
                (Acc ++ " (= (d" ++ al_str(K) ++ " i64) (l.add (i " ++ al_str(K) ++ ") (i 1)))")
            )
    end.

xa_be_leaf_st_chain_blks(K, Nb, Acc) ->
    case (K >= Nb) of
        true -> Acc;
        false -> case (K =:= al_wrap((Nb - 1))) of
            true -> (Acc ++ " (block c" ++ al_str(K) ++ " () (= (r val) (h.const (i 1))) (ret r))");
            false -> xa_be_leaf_st_chain_blks(
                al_wrap((K + 1)),
                Nb,
                (Acc ++ " (block c" ++ al_str(K) ++ " () (jump c" ++ al_str(al_wrap((K + 1))) ++ "))")
            )
        end
    end.

xa_be_leaf_st_chain(Nb, Ni) ->
    xa_be_leaf_st_unify(xa_be_leaf_st_chain_src(Nb, Ni), [["x" | "i64"]], "i64").

%% Wave 4C post-unbox size-cap helpers: `k` data-dependent non-collapsible `br` steps (`2k + 1` live blocks) and
%% `n` live chained `l.add` instructions (`n + 2` live AIR-L insts in 1 block).
xa_be_leaf_st_brchain_src(K) ->
    ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))" ++ " (jump b0))" ++ xa_be_leaf_st_brchain_blks(0, K, "") ++ "))").

xa_be_leaf_st_brchain_blks(I, K, Acc) ->
    case (I >= K) of
        true -> (Acc ++ " (block b" ++ al_str(I) ++ " () (ret x))");
        false ->
            xa_be_leaf_st_brchain_blks(
                al_wrap((I + 1)),
                K,
                (Acc ++ " (block b" ++ al_str(I) ++ " () (= (c" ++ al_str(I) ++ " b1) (l.eq w (i " ++ al_str(al_wrap((al_wrap((I + 1)) * 8))) ++ ")))" ++ " (br c" ++ al_str(I) ++ " t" ++ al_str(I) ++ " b" ++ al_str(al_wrap((I + 1))) ++ "))" ++ " (block t" ++ al_str(I) ++ " () (= (r" ++ al_str(I) ++ " val) (h.const (i " ++ al_str(I) ++ "))) (ret r" ++ al_str(I) ++ "))")
            )
    end.

xa_be_leaf_st_liveinst_src(N) ->
    ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (a0 i64) (l.val.bits x))" ++ xa_be_leaf_st_live_adds(1, N, "") ++ " (= (r val) (l.fix.word a" ++ al_str(N) ++ ")) (ret r))))").

xa_be_leaf_st_live_adds(I, N, Acc) ->
    case (I > N) of
        true -> Acc;
        false ->
            xa_be_leaf_st_live_adds(
                al_wrap((I + 1)),
                N,
                (Acc ++ " (= (a" ++ al_str(I) ++ " i64) (l.add a" ++ al_str(al_wrap((I - 1))) ++ " (i 8)))")
            )
    end.

xa_be_leaf_st_size_cases() ->
    C96 = xa_be_leaf_st_chain(96, 0),
    F385 = xa_be_leaf_st_fn(xa_be_leaf_st_chain_src(385, 0), ""),
    F769 = xa_be_leaf_st_fn(xa_be_leaf_st_chain_src(769, 0), ""),
    MdStrMod = al_cdr(xa_air_parse_str("(air-module m (data s0 bytes \"abc\") (func f ((x val)) -> (val) (block entry ((x val)) (= (k val) (h.const (data s0))) (ret x))))")),
    MdStrFn = al_car(xa_air_mod_funcs(MdStrMod)),
    MdStrMd = xa_be_leaf_mod_data_pack(xa_air_mod_data(MdStrMod)),
    MdLiveMod = al_cdr(xa_air_parse_str("(air-module m (data s0 bytes \"abc\") (func f ((x val)) -> (val) (block entry ((x val)) (= (k val) (h.const (data s0))) (ret k))))")),
    MdLiveFn = al_car(xa_air_mod_funcs(MdLiveMod)),
    MdLiveMd = xa_be_leaf_mod_data_pack(xa_air_mod_data(MdLiveMod)),
    C512 = xa_be_leaf_st_chain(512, 0),
    Mref = case (is_list(C512) andalso C512 =/= []) of
        true ->
            xa_be_leaf_ub_replay(
                xa_be_leaf_rw_of_fn(xa_be_leaf_st_fn(xa_be_leaf_st_chain_src(512, 0), ""), [["x" | "i64"]], "i64"),
                al_nth(2, C512)
            );
        false -> nil
    end,
    [
        ["r2-cap-96-blocks-accepted", (is_list(C96) andalso C96 =/= []), true],
        ["w4c-cap-pre-512-blocks-collapses-accepted", (is_list(C512) andalso C512 =/= []), true],
        [
            "w4c-cap-pre-512-idx-clean",
            (is_map(Mref) andalso
                (xa_list_len(maps:get("order", Mref, nil)) =:= 1) andalso
                (al_len(maps:get("pc", Mref, nil)) =:= 0)),
            true
        ],
        ["w4e-cap-pre-768-blocks-collapses-accepted", al_pairp(xa_be_leaf_st_chain(768, 0)), true],
        ["w4e-cap-pre-769-blocks-declines", xa_be_leaf_st_chain(769, 0), nil],
        ["w4e-cap-pre-4096-insts-dce-accepted", al_pairp(xa_be_leaf_st_chain(2, 4095)), true],
        ["w4e-cap-pre-4097-insts-declines", xa_be_leaf_st_chain(2, 4096), nil],
        [
            "w4d-cap-post-383-live-blocks-accepted",
            al_pairp(xa_be_leaf_st_unify(xa_be_leaf_st_brchain_src(191), [["x" | "i64"]], "i64")),
            true
        ],
        [
            "w4d-cap-post-385-live-blocks-declines",
            xa_be_leaf_st_unify(xa_be_leaf_st_brchain_src(192), [["x" | "i64"]], "i64"),
            nil
        ],
        [
            "w4d-cap-post-3000-live-insts-accepted",
            al_pairp(xa_be_leaf_st_unify(xa_be_leaf_st_liveinst_src(3000), [["x" | "i64"]], "i64")),
            true
        ],
        [
            "w4d-cap-post-3073-live-insts-declines",
            xa_be_leaf_st_unify(xa_be_leaf_st_liveinst_src(3073), [["x" | "i64"]], "i64"),
            nil
        ],
        [
            "w4c-r3-dead-nonbigint-data-accepted",
            al_pairp(xa_be_leaf_unify_data(MdStrFn, [["x" | "i64"]], "i64", MdStrMd)),
            true
        ],
        [
            "w4c-r3-live-nonbigint-data-declines",
            xa_be_leaf_unify_data(MdLiveFn, [["x" | "i64"]], "i64", MdLiveMd),
            nil
        ],
        ["r2-cap-size-ok-385-blocks", xa_be_leaf_ub_size_ok_p(F385), nil],
        ["w4e-cap-pre-size-ok-769-blocks", xa_be_leaf_ub_pre_size_ok_p(F769), nil],
        [
            "r2-cap-validator-rejects-oversize-fn-pre",
            case (is_list(C96) andalso C96 =/= []) of
                true -> xa_be_leaf_ub_verify_fn(F769, al_nth(1, C96), [["x" | "i64"]], "i64", al_nth(2, C96));
                false -> 'no-clone'
            end,
            nil
        ],
        [
            "w4c-cap-validator-rejects-oversize-lfn",
            case (is_list(C96) andalso C96 =/= []) of
                true ->
                    xa_be_leaf_ub_verify_fn(
                        xa_be_leaf_st_fn(xa_be_leaf_st_chain_src(96, 0), ""),
                        F385,
                        [["x" | "i64"]],
                        "i64",
                        al_nth(2, C96)
                    );
                false -> 'no-clone'
            end,
            nil
        ],
        [
            "r2-cap-validator-accepts-96",
            case (is_list(C96) andalso C96 =/= []) of
                true ->
                    xa_be_leaf_ub_verify_fn(
                        xa_be_leaf_st_fn(xa_be_leaf_st_chain_src(96, 0), ""),
                        al_nth(1, C96),
                        [["x" | "i64"]],
                        "i64",
                        al_nth(2, C96)
                    );
                false -> 'no-clone'
            end,
            true
        ]
    ].

%% Scaling guards: linear iv visits on a 301-block multi-`l.val.bits` DAG, and `"r6-an"` invalidation on non-R6 steps.
xa_be_leaf_st_alias_dag_blks(I, K, Acc) ->
    case (I >= K) of
        true -> (Acc ++ " (block b" ++ al_str(I) ++ " () (ret x))");
        false ->
            xa_be_leaf_st_alias_dag_blks(
                al_wrap((I + 1)),
                K,
                (Acc ++ " (block b" ++ al_str(I) ++ " () (= (w" ++ al_str(I) ++ " i64) (l.val.bits x)) (= (c" ++ al_str(I) ++ " b1) (l.eq w" ++ al_str(I) ++ " (i " ++ al_str(al_wrap((al_wrap((I + 1)) * 8))) ++ ")))" ++ " (br c" ++ al_str(I) ++ " t" ++ al_str(I) ++ " b" ++ al_str(al_wrap((I + 1))) ++ "))" ++ " (block t" ++ al_str(I) ++ " () (= (r" ++ al_str(I) ++ " val) (h.const (i " ++ al_str(I) ++ "))) (ret r" ++ al_str(I) ++ "))")
            )
    end.

xa_be_leaf_st_scale_cases() ->
    DagSrc = ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (jump b0))" ++ xa_be_leaf_st_alias_dag_blks(0, 150, "") ++ "))"),
    DagFn = xa_be_leaf_st_fn(DagSrc, ""),
    DagAn = xa_be_leaf_iv_analyze(DagFn, al_put(#{}, "x", xa_be_leaf_iv_seed("tagged-61-signed"))),
    R6Src = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (dead i64) (l.add w (i 8))) (= (c b1) (l.eq w (i 8))) (br c t0 b1)) (block t0 () (= (r0 val) (h.const (i 1))) (ret r0)) (block b1 () (ret x))))",
    R0 = xa_be_leaf_rw_of_fn(xa_be_leaf_st_fn(R6Src, ""), [["x" | "i64"]], "i64"),
    R1 = xa_be_leaf_ub_step(R0, [1, r6, "t0"]),
    R2 = case (R1 =:= fail) of
        true -> fail;
        false -> xa_be_leaf_ub_step(R1, [1, r10, "dead"])
    end,
    R3 = case (R2 =:= fail) of
        true -> fail;
        false -> xa_be_leaf_ub_step(R2, [1, r6, "b1"])
    end,
    [
        ["iv-dependents-ck-301-lvalbits-dag-succeeds", ((not (DagAn =:= fail)) andalso is_map(DagAn)), true],
        [
            "r6-an-cached-after-inplace-r6",
            ((not (R1 =:= fail)) andalso (not al_null(maps:get("r6-an", R1, nil)))),
            true
        ],
        [
            "r6-an-cleared-by-non-r6-step",
            ((not (R2 =:= fail)) andalso al_null(maps:get("r6-an", R2, nil))),
            true
        ],
        [
            "r6-after-non-r6-step-reproves",
            ((not (R3 =:= fail)) andalso (not al_null(maps:get("r6-an", R3, nil)))),
            true
        ]
    ].

%% Self-compare rf-map 'bot normalization (l.lt x x on [0, 1]) and R6 post-effect block rejection.
xa_be_leaf_st_r735_cases() ->
    ScSrc = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (y i64) (l.and w (i 1))) (= (c b1) (l.lt y y)) (br c bad ok)) (block bad () (ret x)) (block ok () (= (r val) (h.const (i 1))) (ret r))))",
    ScFn = xa_be_leaf_st_fn(ScSrc, ""),
    ScAn = xa_be_leaf_iv_analyze(ScFn, al_put(#{}, "x", xa_be_leaf_iv_seed("tagged-61-signed"))),
    ScBi = case (ScAn =:= fail) of
        true -> nil;
        false -> xa_be_leaf_iv_br_info(ScAn, 0)
    end,
    R6Src = "(air-module m (func f ((p val) (x val)) -> (val) (attrs (effects write) (caps ffi)) (block entry ((p val) (x val)) (= (wp i64) (l.val.bits p)) (= (b i64) (l.shr wp (i 3))) (= (q ptr) (l.i64.to.ptr b) (cap ffi)) (l.store (type i32) q (i 0) wp) (ret x))))",
    R6Ref = xa_be_leaf_rw_of_fn(xa_be_leaf_st_fn(R6Src, ""), [["p" | "c-ptr"], ["x" | "i64"]], "u32"),
    [
        [
            "rf-map-same-key-bot-normalized",
            ((is_list(ScBi) andalso ScBi =/= []) andalso (al_nth(1, ScBi) =:= bot)),
            true
        ],
        [
            "rf-map-same-key-proves-false",
            ((is_list(ScBi) andalso ScBi =/= []) andalso (al_nth(0, ScBi) =:= '$alien:sym:false')),
            true
        ],
        ["r6-rejects-chk-bail-after-own-block-store", xa_be_leaf_rw_r6(R6Ref, "entry"), fail]
    ].

%% Wave 4E adversarial regression pins (R5u64a fake head / unchecked fast-arm / nc==4 side effect / maybe-rebox cm /
%% non-deleted head l.select; R5s aliased mutable subtag-104 vector).
xa_be_leaf_st_w4e_rt_cases() ->
    Md = xa_be_leaf_mod_data_pack([["bg_u64max", "bigint", 18446744073709551615], ["bg_smin", "bigint", -9223372036854775808]]),
    PFa = ("(air-module m (data bg_u64max bigint 18446744073709551615) (data bg_smin bigint -9223372036854775808)" ++ " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" ++ "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))" ++ "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (ks val) (h.const (data bg_smin)))" ++ "   (= (u val) (call.rt (sym rt_div2) ku n)) (= (xw i64) (l.val.bits x)) (= (xs i64) (l.sar xw (i 3)))" ++ "   (= (xt i64) (l.and xs (i 7))) (= (xc b1) (l.eq xt (i 0))) (br xc fn cn))" ++ "  (block fn () (= (k0 val) (h.const (i 0))) (jump jn k0))" ++ "  (block cn () (attrs cold) (= (ad val) (call.rt (sym rt_add2) ks u)) (jump jn ad))" ++ "  (block jn ((rv val)) (= (rw i64) (l.val.bits rv)) (= (rt i64) (l.and rw (i 7))) (= (rc b1) (l.eq rt (i 0))) (br rc cf cc))" ++ "  (block cf () (= (fc b1) (l.lt rw (i 0))) (br fc r1 r0))" ++ "  (block cc () (attrs cold) (= (z1 val) (h.const (i 0))) (= (cr val) (call.rt (sym rt_b_lt) rv z1))" ++ "   (= (cw i64) (l.val.bits cr)) (= (cc0 b1) (l.ne cw (i 7))) (br cc0 r1 r0))" ++ "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))" ++ "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))"),
    PFc = ("(air-module m (data bg_u64max bigint 18446744073709551615)" ++ " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" ++ "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))" ++ "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))" ++ "   (= (xw i64) (l.val.bits x)) (= (xs i64) (l.sar xw (i 3))) (= (xt i64) (l.and xs (i 7))) (= (xc b1) (l.eq xt (i 0))) (br xc cf cc))" ++ "  (block cf () (= (fc b1) (l.eq xw (i 80))) (br fc r1 r0))" ++ "  (block cc () (attrs cold) (= (cr val) (call.rt (sym rt_b_lt) u n))" ++ "   (= (cw i64) (l.val.bits cr)) (= (cc0 b1) (l.ne cw (i 7))) (br cc0 r1 r0))" ++ "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))" ++ "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))"),
    PRc = ("(air-module m (data bg_u64max bigint 18446744073709551615)" ++ " (func f ((n val) (m val) (b val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" ++ "  (block entry ((n val) (m val) (b val)) (= (nw i64) (l.val.bits n)) (= (mw i64) (l.val.bits m))" ++ "   (= (bw i64) (l.val.bits b)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b0 bad))" ++ "  (block b0 () (= (c1 b1) (l.gt mw (i 0))) (br c1 b0b bad))" ++ "  (block b0b () (= (c2 b1) (l.ge bw (i 0))) (br c2 b1 bad))" ++ "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u1 val) (call.rt (sym rt_div2) ku n)) (jump b2))" ++ "  (block b2 () (= (u2 val) (call.rt (sym rt_div2) ku m)) (= (uw i64) (l.val.bits u1)) (= (orw i64) (l.or uw bw))" ++ "   (= (tg i64) (l.and orw (i 7))) (= (tc b1) (l.eq tg (i 0))) (br tc cf cc))" ++ "  (block cf () (= (fc b1) (l.lt uw bw)) (br fc (jn u1) (jn u2)))" ++ "  (block cc () (attrs cold) (= (cr val) (call.rt (sym rt_b_lt) u1 b)) (= (cw i64) (l.val.bits cr))" ++ "   (= (cc0 b1) (l.ne cw (i 7))) (br cc0 (jn u1) (jn u2)))" ++ "  (block jn ((c val)) (= (cw2 i64) (l.val.bits c)) (= (orw2 i64) (l.or cw2 bw)) (= (tg2 i64) (l.and orw2 (i 7)))" ++ "   (= (tc2 b1) (l.eq tg2 (i 0))) (br tc2 cf2 cc2))" ++ "  (block cf2 () (= (fc2 b1) (l.lt cw2 bw)) (br fc2 r1 r0))" ++ "  (block cc2 () (attrs cold) (= (cr2 val) (call.rt (sym rt_b_lt) c b)) (= (cw3 i64) (l.val.bits cr2))" ++ "   (= (cc20 b1) (l.ne cw3 (i 7))) (br cc20 r1 r0))" ++ "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))" ++ "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))"),
    PHs = ("(air-module m (data bg_u64max bigint 18446744073709551615)" ++ " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" ++ "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))" ++ "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))" ++ "   (= (s val) (l.select c0 u x)) (ret s))" ++ "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))"),
    PVm = ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" ++ " (block entry ((x val)) (= (p ptr) (l.alloc (i 32) (i 8296))) (l.store (type i64) p (i 8) (i 2))" ++ "  (l.store (type val) p (i 16) x) (l.store (type val) p (i 24) x) (= (b val) (l.tag p (i 5))) (jump b1 b))" ++ " (block b1 ((al val)) (= (k99 val) (h.const (i 99))) (l.store (type val) al (i 11) k99)" ++ "  (= (v val) (l.load (type val) b (i 11))) (ret v))))"),
    PNc4 = ("(air-module m (data bg_u64max bigint 18446744073709551615)" ++ " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" ++ "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))" ++ "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))" ++ "   (= (uw i64) (l.val.bits u)) (= (ow i64) (l.or uw nw)) (= (tg i64) (l.and ow (i 7))) (= (tc b1) (l.eq tg (i 0))) (br tc cf cc))" ++ "  (block cf () (= (fc b1) (l.lt uw nw)) (br fc r1 r0))" ++ "  (block cc () (attrs cold) (= (sd val) (call.rt (sym rt_b_println) x)) (= (cr val) (call.rt (sym rt_b_lt) u n))" ++ "   (= (cw i64) (l.val.bits cr)) (= (cc0 b1) (l.ne cw (i 7))) (br cc0 r1 r0))" ++ "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))" ++ "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))"),
    PGe = ("(air-module m (data bg_u64max bigint 18446744073709551615)" ++ " (func f ((n val) (b val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" ++ "  (block entry ((n val) (b val)) (= (nw i64) (l.val.bits n)) (= (bw i64) (l.val.bits b))" ++ "   (= (c0 b1) (l.gt nw (i 0))) (br c0 b0 bad))" ++ "  (block b0 () (= (c1 b1) (l.ge bw (i 0))) (br c1 b1 bad))" ++ "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))" ++ "   (= (uw i64) (l.val.bits u)) (= (ow i64) (l.or uw bw)) (= (tg i64) (l.and ow (i 7))) (= (tc b1) (l.eq tg (i 0))) (br tc cf cc))" ++ "  (block cf () (= (fc b1) (l.ge uw bw)) (br fc (jn u) (jn b)))" ++ "  (block cc () (attrs cold) (= (cr val) (call.rt (sym rt_b_ge) u b)) (= (cw i64) (l.val.bits cr))" ++ "   (= (cc0 b1) (l.ne cw (i 7))) (br cc0 (jn u) (jn b)))" ++ "  (block jn ((rv val)) (ret rv)) (block bad () (= (vb val) (h.const (i -1))) (ret vb))))"),
    [
        [
            "w4e-rt-r5u64a-fake-head-arith-declines",
            xa_be_leaf_rw_r5u64a(
                xa_be_leaf_rw_of_fn_ex(
                    xa_be_leaf_st_fn(PFa, ""),
                    [["n" | "int"], ["x" | "int"]],
                    "i64",
                    xa_be_leaf_md_bigs(Md)
                )
            ),
            fail
        ],
        [
            "w4e-rt-r5u64a-fake-head-cmp-declines",
            xa_be_leaf_rw_r5u64a(
                xa_be_leaf_rw_of_fn_ex(
                    xa_be_leaf_st_fn(PFc, ""),
                    [["n" | "int"], ["x" | "int"]],
                    "i64",
                    xa_be_leaf_md_bigs(Md)
                )
            ),
            fail
        ],
        [
            "w4e-rt-r5u64a-cmp-nc4-sideeff-declines",
            xa_be_leaf_rw_r5u64a(
                xa_be_leaf_rw_of_fn_ex(
                    xa_be_leaf_st_fn(PNc4, ""),
                    [["n" | "int"], ["x" | "int"]],
                    "i64",
                    xa_be_leaf_md_bigs(Md)
                )
            ),
            fail
        ],
        [
            "w4e-rt-r5u64a-cmp-nonrebox-arm-escape-declines",
            xa_be_leaf_rw_r5u64a(
                xa_be_leaf_rw_of_fn_ex(
                    xa_be_leaf_st_fn(PGe, ""),
                    [["n" | "int"], ["b" | "int"]],
                    "i64",
                    xa_be_leaf_md_bigs(Md)
                )
            ),
            fail
        ],
        [
            "w4e-rt-r5u64a-rebox-cm-param-accepts-clean",
            al_pairp(xa_be_leaf_unify_data(
                xa_be_leaf_st_fn(PRc, ""),
                [["n" | "int"], ["m" | "int"], ["b" | "int"]],
                "i64",
                Md
            )),
            true
        ],
        [
            "w4e-rt-r5u64a-head-select-escape-declines",
            xa_be_leaf_rw_r5u64a(
                xa_be_leaf_rw_of_fn_ex(
                    xa_be_leaf_st_fn(PHs, ""),
                    [["n" | "int"], ["x" | "int"]],
                    "i64",
                    xa_be_leaf_md_bigs(Md)
                )
            ),
            fail
        ],
        [
            "w4e-rt-r5s-aliased-vec-mut-declines",
            xa_be_leaf_rw_r5s(
                xa_be_leaf_rw_of_fn_ex(xa_be_leaf_st_fn(PVm, ""), [["x" | "int"]], "i64", #{}),
                "p"
            ),
            fail
        ]
    ].

%% Round-2 rewrite / replay / admission cases.
xa_be_leaf_st_r2_rw_cases() ->
    P4 = xa_be_leaf_st_unify(xa_be_leaf_st_p4_src(), [["p" | "c-ptr"], ["o" | "i32"]], "int"),
    P4c = xa_be_leaf_st_unify(xa_be_leaf_st_p4c_src(), [["p" | "c-ptr"], ["o" | "i32"]], "int"),
    Xadd = xa_be_leaf_st_unify(
        xa_be_leaf_st_eff_src(al_nth(2, al_car(xa_be_leaf_st_eff_insts()))),
        [["p" | "c-ptr"]],
        "i64"
    ),
    xa_append_fast(
        [
            [
                "r2-p4-dominating-sum-guard-r3",
                ((is_list(P4) andalso P4 =/= []) andalso
                    (not al_null(member("r3", xa_be_leaf_st_rules(al_nth(2, P4)))))),
                true
            ],
            ["r2-p4c-sibling-sum-declines", P4c, nil],
            ["r2-live-unused-xadd-declines", Xadd, nil],
            [
                "r2-effects-ok-identity",
                begin
                    F = xa_be_leaf_st_fn(xa_be_leaf_st_eff_src(al_nth(2, al_car(xa_be_leaf_st_eff_insts()))), ""),
                    xa_be_leaf_ub_effects_ok_p(F, F, nil)
                end,
                true
            ],
            ["r2-pure-op-whitelist-l-add", xa_be_leaf_rw_pure_op_p("l.add"), true],
            ["r2-unknown-op-effectful", xa_be_leaf_rw_effect_op_p("l.future.op"), true],
            ["r2-fp-op-effectful", xa_be_leaf_rw_effect_op_p("l.fadd"), true]
        ],
        xa_append_fast(
            xa_be_leaf_st_eff_cases(xa_be_leaf_st_eff_insts(), nil),
            xa_append_fast(
                xa_be_leaf_st_r8_cases(),
                xa_append_fast(
                    xa_be_leaf_st_size_cases(),
                    xa_append_fast(
                        xa_be_leaf_st_scale_cases(),
                        xa_append_fast(xa_be_leaf_st_r735_cases(), xa_be_leaf_st_w4e_rt_cases())
                    )
                )
            )
        )
    ).

%% All Part A and Part B self-tests: "OK <n>" or raises.
xa_be_leaf_selftest_all() ->
    A = xa_be_leaf_iv_selftest(),
    B = xa_be_leaf_unify_selftest(),
    C = xa_be_leaf_replay_selftest(),
    D = xa_be_leaf_verify_selftest(),
    E = xa_be_leaf_backend_selftest(),
    F = xa_be_leaf_partc_selftest(),
    ("OK iv=" ++ A ++ " unify=" ++ B ++ " replay=" ++ C ++ " verify=" ++ D ++ " backend=" ++ E ++ " partc=" ++ F).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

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

