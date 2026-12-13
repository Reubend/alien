% [Alien pure view (erlang) | 88 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_leaf_ub_step/2, xa_be_leaf_ub_try/2, xa_be_leaf_ub_try_each/4, xa_be_leaf_ub_shared_cold/2, xa_be_leaf_ub_shared_cold_acc/3, xa_be_leaf_ub_blks_by_top/3, xa_be_leaf_ub_blks_by_top_acc/4, xa_be_leaf_ub_bail_cands/2, xa_be_leaf_ub_bail_cands_acc/3, xa_be_leaf_ub_insts_where/5, xa_be_leaf_ub_iw/4, xa_be_leaf_ub_dead_params/3, xa_be_leaf_ub_dp/5, xa_be_leaf_ub_try_dps/3, xa_be_leaf_ub_dce/3, xa_be_leaf_ub_phase0/1, xa_be_leaf_ub_carriers/2, xa_be_leaf_ub_round/2, xa_be_leaf_ub_rounds/3, xa_be_leaf_ub_finish/2, xa_be_leaf_ub_op_ok_p/1, xa_be_leaf_ub_ptr_p/2, xa_be_leaf_ub_inst_ok_p/2, xa_be_leaf_ub_insts_ok_p/2, xa_be_leaf_ub_is_ok_p/2, xa_be_leaf_ub_terms_ok_p/3, xa_be_leaf_ub_vals_fx_p/3, xa_be_leaf_ub_blk_vals_fx_p/3, xa_be_leaf_ub_val_names/2, xa_be_leaf_ub_val_dsts/2, xa_be_leaf_ub_names_fx_p/3, xa_be_leaf_ub_tags_ok_p/2, xa_be_leaf_ub_has_bail_p/2, xa_be_leaf_ub_has_i2p_p/1, xa_be_leaf_ub_final_ok_p/1, xa_be_leaf_ub_used_eff/1, xa_be_leaf_ub_retreat_p/3, xa_be_leaf_ub_retreat_rs/3, xa_be_leaf_ub_mk_unpriv/1, xa_be_leaf_ub_inst_key/1, xa_be_leaf_ub_term_key/1, xa_be_leaf_ub_insts_key/4, xa_be_leaf_ub_blk_key/1, xa_be_leaf_ub_blks_key/4, xa_be_leaf_ub_fn_equal_p/2, xa_be_leaf_ub_effects/4, xa_be_leaf_ub_origin/2, xa_be_leaf_ub_deleted/3, xa_be_leaf_ub_r8_p/2, xa_be_leaf_ub_minus_dels/3, xa_be_leaf_ub_minus_dels_acc/4, xa_be_leaf_ub_effects_ok_p/3, xa_be_leaf_ub_blk_index/3, xa_be_leaf_ub_effects_blks/5, xa_be_leaf_ub_removed_p/2, xa_be_leaf_ub_exits_ok_p/3, xa_be_leaf_ub_exits_blks/4, xa_be_leaf_ub_r0_split_p/2, xa_be_leaf_ub_replay/2, xa_be_leaf_ub_verify_fn/5, xa_be_leaf_ub_verify_fn_ref/5, xa_be_leaf_ub_wits/2, xa_be_leaf_ub_wits_b/4, xa_be_leaf_ub_wits_is/4, xa_be_leaf_ub_verify_air_p/2, xa_be_leaf_ub_max_blks/0, xa_be_leaf_ub_max_insts/0, xa_be_leaf_ub_ninsts/4, xa_be_leaf_ub_size_ok_p/1, xa_be_leaf_ub_sig_p/2, xa_be_leaf_ub_cps_ok_p/1, xa_be_leaf_ub_search/3, xa_be_leaf_unify/3, xa_be_leaf_ub_attrs_delta_p/2, xa_be_leaf_fn_has_bail_p/1, xa_be_leaf_fn_bail_blks/2, xa_be_leaf_ub_tag_list/2, xa_be_leaf_ub_tag_list_acc/3, xa_be_leaf_unbox_air_tags/3, xa_be_leaf_unify_mod/4, xa_be_leaf_unbox_air_wits_mod/4, xa_be_leaf_unbox_air_wits/3, xa_be_leaf_unbox_air/3, xa_be_leaf_legacy_tags_p/1, xa_be_leaf_entry_params/2, xa_be_leaf_entry_params_acc/3, xa_be_leaf_tagged_fty_p/1, xa_be_leaf_clone_ret_ty/1]).

%% Apply one script step `(round rule a b)` to ref through its checked applier, returning the new ref or 'fail. A step
%% of a later round first discards the cached analysis, so every round re-proves on a fresh post-fixpoint.
xa_be_leaf_ub_step(Ref, Step) ->
    Rnd = al_nth(0, Step),
    Rule = al_nth(1, Step),
    A = al_nth(2, Step),
    B = al_nth(3, Step),
    Ref0 = case (Rnd > maps:get("round", Ref, nil)) of
        true -> xa_be_leaf_rw_dirty(al_put(Ref, "round", Rnd));
        false -> Ref
    end,
    case (Rnd < maps:get("round", Ref, nil)) of
        true -> fail;
        false -> case (Rule =:= r0) of
            true -> xa_be_leaf_rw_r0(Ref0, A);
            false -> case (Rule =:= r1) of
                true -> xa_be_leaf_rw_r1(Ref0, A);
                false -> case (Rule =:= r2) of
                    true -> xa_be_leaf_rw_r2(Ref0, A);
                    false -> case (Rule =:= r2z) of
                        true -> xa_be_leaf_rw_r2z(Ref0, A);
                        false -> case (Rule =:= r3) of
                            true -> xa_be_leaf_rw_r3(Ref0, A);
                            false -> case (Rule =:= r3w) of
                                true -> xa_be_leaf_rw_r3w(Ref0, A);
                                false -> case (Rule =:= r5) of
                                    true -> xa_be_leaf_rw_r5(Ref0, A);
                                    false -> case (Rule =:= r5u) of
                                        true -> xa_be_leaf_rw_r5u(Ref0, A);
                                        false -> case (Rule =:= r5f) of
                                            true -> xa_be_leaf_rw_r5f(Ref0);
                                            false -> case (Rule =:= r6) of
                                                true -> xa_be_leaf_rw_r6(Ref0, A);
                                                false -> case (Rule =:= r6final) of
                                                    true -> xa_be_leaf_rw_r6_final(Ref0);
                                                    false -> case (Rule =:= r7) of
                                                        true -> xa_be_leaf_rw_r7(Ref0, A);
                                                        false -> case (Rule =:= r7b) of
                                                            true -> xa_be_leaf_rw_r7b(Ref0);
                                                            false -> case (Rule =:= r8) of
                                                                true -> xa_be_leaf_rw_r8(Ref0, A);
                                                                false -> case (Rule =:= r9) of
                                                                    true -> xa_be_leaf_rw_r9(Ref0, A);
                                                                    false -> case (Rule =:= r10) of
                                                                        true -> xa_be_leaf_rw_r10(Ref0, A);
                                                                        false -> case (Rule =:= r10p) of
                                                                            true -> xa_be_leaf_rw_r10p(Ref0, A, B);
                                                                            false -> case (Rule =:= r11u) of
                                                                                true -> xa_be_leaf_rw_r11_u64(Ref0, A);
                                                                                false -> case (Rule =:= r11b) of
                                                                                    true -> xa_be_leaf_rw_r11_bool(Ref0, A);
                                                                                    false -> case (Rule =:= r11bj) of
                                                                                        true -> xa_be_leaf_rw_r11_bool_joint(Ref0);
                                                                                        false -> case (Rule =:= r11f) of
                                                                                            true -> xa_be_leaf_rw_r11_f64(Ref0);
                                                                                            false -> fail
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
            end
        end
    end.

%% Search state `(ref script-rev applied-p)`: try step; on success record it.
xa_be_leaf_ub_try(S, Step) ->
    R = xa_be_leaf_ub_step(al_nth(0, S), Step),
    case (R =:= fail) of
        true -> S;
        false -> [R, al_cons(Step, al_nth(1, S)), true]
    end.

%% Try `(rnd rule x)` for every x of xs.
xa_be_leaf_ub_try_each(S, Rnd, Rule, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> S;
        false -> xa_be_leaf_ub_try_each(xa_be_leaf_ub_try(S, [Rnd, Rule, al_car(Xs)]), Rnd, Rule, al_cdr(Xs))
    end.

%% Blocks of ref carrying `cold` with at least two incoming references (Step 3b candidates).
xa_be_leaf_ub_shared_cold(Ref, Ns) ->
    xa_be_leaf_ub_shared_cold_acc(Ref, Ns, nil).

xa_be_leaf_ub_shared_cold_acc(Ref, Ns, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_truthy(xa_be_leaf_rw_cold_p(xa_be_leaf_rw_blk(Ref, al_car(Ns)))) andalso
            (xa_list_len(xa_be_leaf_rw_refs_to(Ref, al_car(Ns))) >= 2)) of
            true -> xa_be_leaf_ub_shared_cold_acc(Ref, al_cdr(Ns), al_cons(al_car(Ns), Acc));
            false -> xa_be_leaf_ub_shared_cold_acc(Ref, al_cdr(Ns), Acc)
        end
    end.

%% Names of blocks of ref ending in `br` / `ret`, and of cold-or-trap blocks.
xa_be_leaf_ub_blks_by_top(Ref, Ns, Top) ->
    xa_be_leaf_ub_blks_by_top_acc(Ref, Ns, Top, nil).

xa_be_leaf_ub_blks_by_top_acc(Ref, Ns, Top, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false -> case (xa_be_leaf_rw_top(xa_be_leaf_rw_blk(Ref, al_car(Ns))) =:= Top) of
            true -> xa_be_leaf_ub_blks_by_top_acc(Ref, al_cdr(Ns), Top, al_cons(al_car(Ns), Acc));
            false -> xa_be_leaf_ub_blks_by_top_acc(Ref, al_cdr(Ns), Top, Acc)
        end
    end.

xa_be_leaf_ub_bail_cands(Ref, Ns) ->
    xa_be_leaf_ub_bail_cands_acc(Ref, Ns, nil).

xa_be_leaf_ub_bail_cands_acc(Ref, Ns, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(begin
            B = xa_be_leaf_rw_blk(Ref, al_car(Ns)),
            case (not al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(B)))) of
                true ->
                    case xa_be_leaf_rw_cold_p(B) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (xa_be_leaf_rw_top(B) =:= "trap")
                    end;
                false -> nil
            end
        end) of
            true -> xa_be_leaf_ub_bail_cands_acc(Ref, al_cdr(Ns), al_cons(al_car(Ns), Acc));
            false -> xa_be_leaf_ub_bail_cands_acc(Ref, al_cdr(Ns), Acc)
        end
    end.

%% Destinations of every `val` select (R7 candidates) and every division (R9 candidates).
xa_be_leaf_ub_insts_where(Ref, Ns, Ops, Ty, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_ub_insts_where(
                Ref,
                al_cdr(Ns),
                Ops,
                Ty,
                xa_be_leaf_ub_iw(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(Ref, al_car(Ns))), Ops, Ty, Acc)
            )
    end.

xa_be_leaf_ub_iw(Is, Ops, Ty, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Acc;
        false -> case (al_truthy(member(xa_be_leaf_rw_op(al_car(Is)), Ops)) andalso
            ((Ty =:= nil orelse Ty =:= []) orelse (xa_be_leaf_rw_dty(al_car(Is)) =:= Ty))) of
            true -> xa_be_leaf_ub_iw(al_cdr(Is), Ops, Ty, al_cons(xa_be_leaf_rw_d0(al_car(Is)), Acc));
            false -> xa_be_leaf_ub_iw(al_cdr(Is), Ops, Ty, Acc)
        end
    end.

%% Unused parameters `(blk . j)` of non-entry blocks (R10 all-edge prune candidates), highest index first.
xa_be_leaf_ub_dead_params(Ref, Ns, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Acc;
        false ->
            xa_be_leaf_ub_dead_params(
                Ref,
                al_cdr(Ns),
                xa_be_leaf_ub_dp(Ref, al_car(Ns), xa_be_leaf_rb_params(xa_be_leaf_rw_blk(Ref, al_car(Ns))), 0, Acc)
            )
    end.

xa_be_leaf_ub_dp(Ref, Bn, Ps, J, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> case (xa_be_leaf_rw_nuses(Ref, al_car(al_car(Ps))) =:= 0) of
            true -> xa_be_leaf_ub_dp(Ref, Bn, al_cdr(Ps), al_wrap((J + 1)), al_cons(al_cons(Bn, J), Acc));
            false -> xa_be_leaf_ub_dp(Ref, Bn, al_cdr(Ps), al_wrap((J + 1)), Acc)
        end
    end.

xa_be_leaf_ub_try_dps(S, Rnd, Dps) ->
    case (Dps =:= nil orelse Dps =:= []) of
        true -> S;
        false ->
            xa_be_leaf_ub_try_dps(
                xa_be_leaf_ub_try(S, [Rnd, r10p, al_car(al_car(Dps)), al_cdr(al_car(Dps))]),
                Rnd,
                al_cdr(Dps)
            )
    end.

%% R10 to a fixpoint over every dead pure instruction.
xa_be_leaf_ub_dce(S, Rnd, Fuel) ->
    S1 = xa_be_leaf_ub_try_each(
        [al_nth(0, S), al_nth(1, S), nil],
        Rnd,
        r10,
        lists:reverse(xa_be_leaf_rw_all_dsts(al_nth(0, S)))
    ),
    case ((not al_truthy(al_nth(2, S1))) orelse (Fuel =< 0)) of
        true ->
            [
                al_nth(0, S1),
                al_nth(1, S1),
                case al_nth(2, S) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        al_nth(2, S1)
                end
            ];
        false -> xa_be_leaf_ub_dce([al_nth(0, S1), al_nth(1, S1), true], Rnd, al_wrap((Fuel - 1)))
    end.

%% Phase 0 (Steps 3b, 3a, R11 carriers): split shared cold blocks, try each parameter carrier, the joint `raw-bool`
%% and `raw-f64` batches, the I1 sandbox folds (both `br` and loop-versioning `l.zext`), and box-only R5f.
xa_be_leaf_ub_phase0(S) ->
    Ref = al_nth(0, S),
    S1 = xa_be_leaf_ub_try_each(S, 0, r0, xa_be_leaf_ub_shared_cold(Ref, maps:get("order", Ref, nil))),
    S2 = xa_be_leaf_ub_carriers(S1, maps:get("params", al_nth(0, S1), nil)),
    S2b = case al_pairp(xa_be_leaf_rw_pending_bool(al_nth(0, S2), maps:get("params", al_nth(0, S2), nil))) of
        true -> xa_be_leaf_ub_try(S2, [0, r11bj]);
        false -> S2
    end,
    S3 = case al_pairp(xa_be_leaf_rw_pending_f64(al_nth(0, S2b), maps:get("params", al_nth(0, S2b), nil))) of
        true -> xa_be_leaf_ub_try(S2b, [0, r11f]);
        false -> S2b
    end,
    S4 = xa_be_leaf_ub_try_each(
        S3,
        0,
        r2,
        xa_be_leaf_ub_blks_by_top(al_nth(0, S3), maps:get("order", al_nth(0, S3), nil), "br")
    ),
    S4z = xa_be_leaf_ub_try_each(
        S4,
        0,
        r2z,
        xa_be_leaf_ub_insts_where(
            al_nth(0, S4),
            maps:get("order", al_nth(0, S4), nil),
            ["l.zext"],
            "i64",
            nil
        )
    ),
    xa_be_leaf_ub_try(S4z, [0, r5f]).

xa_be_leaf_ub_carriers(S, Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> S;
        false ->
            Pn = al_car(al_car(Ps)),
            Tg = maps:get(Pn, maps:get("tags", al_nth(0, S), nil), nil),
            xa_be_leaf_ub_carriers(
                case (Tg =:= "val-bool-pending") of
                    true -> xa_be_leaf_ub_try(S, [0, r11b, Pn]);
                    false -> case ((Tg =:= "tagged-60-unsigned") orelse (Tg =:= "tagged-61-signed")) of
                        true -> xa_be_leaf_ub_try(S, [0, r11u, Pn]);
                        false -> S
                    end
                end,
                al_cdr(Ps)
            )
    end.

%% One Step 3e round r: fold proven-constant branches (prune), collapse wide reads and wide writes, return boxes and
%% fixnum-range u64/i64 boxes, booleans (single select and closed networks), fresh f64 boxes, delete dead code, then
%% rewrite every cold/trap block strictly inside PRE to `(trap "leaf_bail")`.
xa_be_leaf_ub_round(S, R) ->
    S0 = [al_nth(0, S), al_nth(1, S), nil],
    S1 = xa_be_leaf_ub_try_each(
        S0,
        R,
        r1,
        xa_be_leaf_ub_blks_by_top(al_nth(0, S0), maps:get("order", al_nth(0, S0), nil), "br")
    ),
    S2 = xa_be_leaf_ub_try_each(S1, R, r3, maps:get("order", al_nth(0, S1), nil)),
    S2w = xa_be_leaf_ub_try_each(S2, R, r3w, maps:get("order", al_nth(0, S2), nil)),
    S3 = xa_be_leaf_ub_try_each(
        S2w,
        R,
        r5,
        xa_be_leaf_ub_blks_by_top(al_nth(0, S2w), maps:get("order", al_nth(0, S2w), nil), "ret")
    ),
    S3u = xa_be_leaf_ub_try_each(
        S3,
        R,
        r5u,
        xa_be_leaf_ub_insts_where(
            al_nth(0, S3),
            maps:get("order", al_nth(0, S3), nil),
            ["call.rt"],
            "val",
            nil
        )
    ),
    S4 = xa_be_leaf_ub_try_each(
        S3u,
        R,
        r7,
        xa_be_leaf_ub_insts_where(
            al_nth(0, S3u),
            maps:get("order", al_nth(0, S3u), nil),
            ["l.select"],
            "val",
            nil
        )
    ),
    S4b = xa_be_leaf_ub_try(S4, [R, r7b]),
    S5 = xa_be_leaf_ub_try(S4b, [R, r5f]),
    S6 = xa_be_leaf_ub_dce(S5, R, 64),
    S7 = xa_be_leaf_ub_try_dps(
        S6,
        R,
        xa_be_leaf_ub_dead_params(al_nth(0, S6), al_cdr(maps:get("order", al_nth(0, S6), nil)), nil)
    ),
    S8 = xa_be_leaf_ub_try_each(
        S7,
        R,
        r8,
        xa_be_leaf_ub_bail_cands(al_nth(0, S7), maps:get("order", al_nth(0, S7), nil))
    ),
    S8.

%% Iterate Step 3e rounds until no block changes (the CFG only shrinks, so at most one round per edge plus slack).
xa_be_leaf_ub_rounds(S, R, Cap) ->
    S1 = xa_be_leaf_ub_round(S, R),
    case ((not al_truthy(al_nth(2, S1))) orelse (R >= Cap)) of
        true -> al_cons(S1, R);
        false -> xa_be_leaf_ub_rounds(S1, al_wrap((R + 1)), Cap)
    end.

%% Step 3d tail and Step 3e division work in the final round f: per-`ret` conversions, the uniform return type,
%% `u32` stripping / witnessed `nz`, and dead-code removal.
xa_be_leaf_ub_finish(S, F) ->
    S1 = xa_be_leaf_ub_try_each(
        [al_nth(0, S), al_nth(1, S), nil],
        F,
        r6,
        xa_be_leaf_ub_blks_by_top(al_nth(0, S), maps:get("order", al_nth(0, S), nil), "ret")
    ),
    S2 = xa_be_leaf_ub_try(S1, [F, r6final]),
    S3 = xa_be_leaf_ub_try_each(
        S2,
        F,
        r9,
        xa_be_leaf_ub_insts_where(
            al_nth(0, S2),
            maps:get("order", al_nth(0, S2), nil),
            ["l.sdiv", "l.srem", "l.udiv", "l.urem"],
            nil,
            nil
        )
    ),
    S4 = xa_be_leaf_ub_dce(S3, F, 64),
    xa_be_leaf_ub_try_dps(
        S4,
        F,
        xa_be_leaf_ub_dead_params(al_nth(0, S4), al_cdr(maps:get("order", al_nth(0, S4), nil)), nil)
    ).

%% Audited AIR-L allowlist of unified leaf clones (Section 3.3): pure scalar ops, scalar FP, `ffi`-capable foreign
%% memory ops, carry/overflow, and division (destination `i64`). Every other opcode fails closed.
xa_be_leaf_ub_op_ok_p(Op) ->
    case xa_be_x64_leaf_air_op_ok_p(Op) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_be_x64_leaf_in_p(
                Op,
                [
                    "l.fadd",
                    "l.fsub",
                    "l.fmul",
                    "l.fdiv",
                    "l.fsqrt",
                    "l.fmin",
                    "l.fmax",
                    "l.fcmp",
                    "l.cvt.f64.i64",
                    "l.bitcast",
                    "l.i64.to.ptr",
                    "l.load",
                    "l.loadx",
                    "l.store",
                    "l.storex",
                    "l.memcpy",
                    "l.cvt.f64.f32",
                    "l.cvt.f32.f64",
                    "l.umulh",
                    "l.mulh",
                    "l.add.c",
                    "l.sub.c",
                    "l.add.ovf",
                    "l.sub.ovf",
                    "l.mul.ovf",
                    "l.sdiv",
                    "l.srem",
                    "l.udiv",
                    "l.urem"
                ]
            )
    end.

%% True when operand o names a `ptr-raw` value (produced by `l.i64.to.ptr`).
xa_be_leaf_ub_ptr_p(Ref, O) ->
    (not al_null(xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(O), "l.i64.to.ptr"))).

%% Per-instruction obligation: allowlisted op; `h.const` only an in-range fixnum `val`; foreign memory on `ptr-raw`
%% bases with an admitted width; `l.memcpy` length `0 <= k <= 64`; `l.i64.to.ptr` carrying `("cap" "ffi")`; no residual
%% `"u32"` on a division; overflow/division destinations `i64`.
xa_be_leaf_ub_inst_ok_p(Ref, I) ->
    Op = xa_be_leaf_rw_op(I),
    A0 = xa_be_leaf_rw_arg(I, 0),
    As = xa_air_inst_args(I),
    case al_truthy(xa_be_leaf_ub_op_ok_p(Op)) of
        true ->
            case (Op =:= "h.const") of
                true -> case (xa_be_leaf_rw_dty(I) =:= "val") of
                    true ->
                        case (is_list(A0) andalso A0 =/= []) of
                            true ->
                                case (al_car(A0) =:= 'imm-i') of true -> xa_be_leaf_iv_fix_p(al_nth(1, A0)); false -> nil end;
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> case ((Op =:= "l.load") orelse
                    (Op =:= "l.loadx") orelse
                    (Op =:= "l.store") orelse
                    (Op =:= "l.storex")) of
                    true -> case (is_list(A0) andalso A0 =/= []) of
                        true ->
                            case (al_car(A0) =:= 'imm-type') of
                                true ->
                                    case al_truthy(member(al_str(al_nth(1, A0)), ["i8", "i16", "i32", "i64", "f32", "f64"])) of
                                        true ->
                                            xa_be_leaf_ub_ptr_p(Ref, xa_be_leaf_rw_arg(I, 1));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case (Op =:= "l.memcpy") of
                        true -> case (xa_list_len(As) =:= 3) of
                            true ->
                                case al_truthy(xa_be_leaf_ub_ptr_p(Ref, al_nth(0, As))) of
                                    true ->
                                        case al_truthy(xa_be_leaf_ub_ptr_p(Ref, al_nth(1, As))) of
                                            true ->
                                                (al_pairp(al_nth(2, As)) andalso
                                                    (al_car(al_nth(2, As)) =:= 'imm-i') andalso
                                                    (al_nth(1, al_nth(2, As)) >= 0) andalso
                                                    (al_nth(1, al_nth(2, As)) =< 64));
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> case (Op =:= "l.i64.to.ptr") of
                            true -> C = xa_air_v_get_attr(xa_air_inst_attrs(I), "cap"),
                            case al_truthy(C) of true -> (al_str(al_cdr(C)) =:= "ffi"); false -> nil end;
                            false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ["l.sdiv", "l.srem", "l.udiv", "l.urem"])) of
                                true -> ((xa_be_leaf_rw_dty(I) =:= "i64") andalso
                                    al_null(xa_air_v_get_attr(xa_air_inst_attrs(I), "u32")));
                                false -> true
                            end
                        end
                    end
                end
            end;
        false -> nil
    end.

%% Every instruction of every block satisfies its obligation.
xa_be_leaf_ub_insts_ok_p(Ref, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_ub_is_ok_p(Ref, xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(Ref, al_car(Ns))))) of
            true -> xa_be_leaf_ub_insts_ok_p(Ref, al_cdr(Ns));
            false -> nil
        end
    end.

xa_be_leaf_ub_is_ok_p(Ref, Is) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_ub_inst_ok_p(Ref, al_car(Is))) of
            true -> xa_be_leaf_ub_is_ok_p(Ref, al_cdr(Is));
            false -> nil
        end
    end.

%% Terminator obligation: `jump`, `br`, `switch`, `ret`, or `(trap "leaf_bail")` with zero extra operands at
%% `touched-effect == false` (Step 3f: no surviving `call.rt`/`tailcall`/other trap anywhere).
xa_be_leaf_ub_terms_ok_p(Ref, Ns, Tch) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> true;
        false -> case al_truthy(begin
            B = xa_be_leaf_rw_blk(Ref, al_car(Ns)),
            Op = xa_be_leaf_rw_top(B),
            case member(Op, ["jump", "br", "switch", "ret"]) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(B))) of
                        true ->
                            (not maps:is_key(al_car(Ns), Tch));
                        false -> nil
                    end
            end
        end) of
            true -> xa_be_leaf_ub_terms_ok_p(Ref, al_cdr(Ns), Tch);
            false -> nil
        end
    end.

%% Closed-sort obligation for every `val` value (instruction destinations and block/function parameters): it must be
%% `val-fx` (re-derived `Z` at its definition); any `val` with no sort (nil, BigInt, heap, boxes) declines.
xa_be_leaf_ub_vals_fx_p(Ref, An, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_ub_blk_vals_fx_p(Ref, An, al_car(Ns))) of
            true -> xa_be_leaf_ub_vals_fx_p(Ref, An, al_cdr(Ns));
            false -> nil
        end
    end.

xa_be_leaf_ub_blk_vals_fx_p(Ref, An, Bn) ->
    B = xa_be_leaf_rw_blk(Ref, Bn),
    case al_truthy(xa_be_leaf_ub_names_fx_p(An, Bn, xa_be_leaf_ub_val_names(xa_be_leaf_rb_params(B), nil))) of
        true ->
            xa_be_leaf_ub_names_fx_p(An, Bn, xa_be_leaf_ub_val_dsts(xa_be_leaf_rb_insts(B), nil));
        false -> nil
    end.

xa_be_leaf_ub_val_names(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> case (al_str(xa_air_v_param_type(al_car(Ps))) =:= "val") of
            true -> xa_be_leaf_ub_val_names(al_cdr(Ps), al_cons(al_car(al_car(Ps)), Acc));
            false -> xa_be_leaf_ub_val_names(al_cdr(Ps), Acc)
        end
    end.

xa_be_leaf_ub_val_dsts(Is, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Acc;
        false -> xa_be_leaf_ub_val_dsts(al_cdr(Is), xa_be_leaf_ub_val_names(xa_air_inst_dsts(al_car(Is)), Acc))
    end.

xa_be_leaf_ub_names_fx_p(An, Bn, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_iv_z(xa_be_leaf_rw_av(An, Bn, [var, al_car(Ns)]))) of
            true -> xa_be_leaf_ub_names_fx_p(An, Bn, al_cdr(Ns));
            false -> nil
        end
    end.

%% Representation tags are final and agree with the parameter carriers: `val` for `tagged-*`/`raw-i32`/`raw-u32`,
%% `i64` for `raw-u64-mod`/`raw-bool`, `f64` for `raw-f64`.
xa_be_leaf_ub_tags_ok_p(Ref, Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_truthy(begin
            Tg = maps:get(al_car(al_car(Ps)), maps:get("tags", Ref, nil), nil),
            Ty = al_str(xa_air_v_param_type(al_car(Ps))),
            case al_truthy(member(Tg, ["tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-i32", "raw-u32"])) of
                true -> (Ty =:= "val");
                false -> case al_truthy(member(Tg, ["raw-u64-mod", "raw-bool"])) of
                    true -> (Ty =:= "i64");
                    false -> case (Tg =:= "raw-f64") of
                        true -> (Ty =:= "f64");
                        false -> nil
                    end
                end
            end
        end) of
            true -> xa_be_leaf_ub_tags_ok_p(Ref, al_cdr(Ps));
            false -> nil
        end
    end.

%% True when ref contains a `(trap "leaf_bail")`.
xa_be_leaf_ub_has_bail_p(Ref, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(Ref, al_car(Ns))))) of
            true -> true;
            false -> xa_be_leaf_ub_has_bail_p(Ref, al_cdr(Ns))
        end
    end.

%% True when some instruction of ref is `l.i64.to.ptr`.
xa_be_leaf_ub_has_i2p_p(Ref) ->
    al_pairp(xa_be_leaf_ub_insts_where(Ref, maps:get("order", Ref, nil), ["l.i64.to.ptr"], nil, nil)).

%% Re-derived final obligations on ref (shared by the unboxer and the validator): the final post-fixpoint exists,
%% tags and carriers agree, every instruction and terminator is admitted (Step 3f), every `val` is `val-fx`, the
%% return type is the uniform type, and `(caps ffi)` covers every `l.i64.to.ptr`.
xa_be_leaf_ub_final_ok_p(Ref) ->
    Ra = xa_be_leaf_rw_an(Ref),
    Ref1 = al_car(Ra),
    An = al_cdr(Ra),
    Ns = maps:get("order", Ref1, nil),
    case (not (An =:= fail)) of
        true ->
            case al_truthy(xa_be_leaf_ub_tags_ok_p(Ref1, maps:get("params", Ref1, nil))) of
                true ->
                    case (maps:get("rets", Ref1, nil) =:= [xa_be_leaf_rw_uniform_ret(maps:get("cret", Ref1, nil))]) of
                        true ->
                            case al_truthy(xa_be_leaf_ub_insts_ok_p(Ref1, Ns)) of
                                true ->
                                    case al_truthy(xa_be_leaf_ub_terms_ok_p(Ref1, Ns, xa_be_leaf_rw_touched(Ref1))) of
                                        true ->
                                            case al_truthy(xa_be_leaf_ub_vals_fx_p(Ref1, An, Ns)) of
                                                true ->
                                                    case (not al_truthy(xa_be_leaf_ub_has_i2p_p(Ref1))) of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            xa_air_cap_allowed_p(
                                                                xa_air_cap_bit("ffi"),
                                                                begin
                                                                    C = maps:get("caps", Ref1, nil),
                                                                    case (C =:= nil orelse C =:= []) of
                                                                        true -> 0;
                                                                        false -> C
                                                                    end
                                                                end
                                                            )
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

%% Used effect mask of AIR function f (body ops plus the loop `div` bit, as `xa-air-v-check-caps-and-effects`).
xa_be_leaf_ub_used_eff(F) ->
    Blks = xa_air_fn_blocks(F),
    Res = xa_air_v_caps_eff_blks(
        Blks,
        0,
        xa_air_v_nblks(Blks),
        nil,
        xa_air_fn_caps(F),
        #{},
        xa_air_fn_name(F),
        0,
        nil
    ),
    Cfg = xa_be_leaf_iv_cfg(F),
    Rpo = case (Cfg =:= fail) of
        true -> nil;
        false -> xa_be_leaf_iv_rpo(Cfg)
    end,
    Pos = xa_be_leaf_iv_rpo_pos(Rpo, 0, #{}),
    LoopP = case (not (Cfg =:= fail)) of true -> xa_be_leaf_ub_retreat_p(Cfg, Rpo, Pos); false -> nil end,
    (al_car(Res) bor case (al_truthy(LoopP) andalso al_null(xa_air_v_has_attr_p(xa_air_fn_attrs(F), "total"))) of
    true -> 64;
    false -> 0
end).

xa_be_leaf_ub_retreat_p(Cfg, Rpo, Pos) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_ub_retreat_rs(xa_be_leaf_iv_succs(Cfg, al_car(Rpo)), al_car(Rpo), Pos)) of
            true -> true;
            false -> xa_be_leaf_ub_retreat_p(Cfg, al_cdr(Rpo), Pos)
        end
    end.

xa_be_leaf_ub_retreat_rs(Rs, B, Pos) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> nil;
        false -> case (maps:get(al_nth(1, al_car(Rs)), Pos, nil) =< maps:get(B, Pos, nil)) of
            true -> true;
            false -> xa_be_leaf_ub_retreat_rs(al_cdr(Rs), B, Pos)
        end
    end.

%% Build the unprivileged clone function from ref: recomputed `used-eff`, caps verbatim, fn-pre attributes, and NO
%% `"no-tc"` / `"noguard"`.
xa_be_leaf_ub_mk_unpriv(Ref) ->
    F0 = xa_be_leaf_rw_to_fn(Ref),
    Ue = xa_be_leaf_ub_used_eff(F0),
    xa_air_mk_fn(
        xa_air_fn_name(F0),
        xa_air_fn_params(F0),
        xa_air_fn_rets(F0),
        Ue,
        xa_air_fn_caps(F0),
        xa_air_fn_blocks(F0),
        xa_air_fn_valtbl(F0),
        xa_air_fn_valord(F0),
        xa_air_fn_blkidx(F0),
        xa_air_fn_attrs(F0)
    ).

%% Comparable form of an instruction: destinations, op, operands, attributes (facts and source spans excluded).
xa_be_leaf_ub_inst_key(I) ->
    [xa_air_inst_dsts(I), al_str(xa_air_inst_op(I)), xa_air_inst_args(I), xa_air_inst_attrs(I)].

xa_be_leaf_ub_term_key(Tm) ->
    [al_str(xa_air_term_op(Tm)), xa_air_term_args(Tm)].

xa_be_leaf_ub_insts_key(Is, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_ub_insts_key(
                Is,
                al_wrap((I + 1)),
                N,
                al_cons(xa_be_leaf_ub_inst_key(xa_air_v_inst_at(Is, I)), Acc)
            )
    end.

xa_be_leaf_ub_blk_key(B) ->
    [
        xa_air_blk_name(B),
        xa_air_blk_params(B),
        xa_be_leaf_ub_insts_key(xa_air_blk_insts(B), 0, xa_air_v_ninsts(xa_air_blk_insts(B)), nil),
        xa_be_leaf_ub_term_key(xa_air_blk_term(B)),
        xa_air_blk_attrs(B)
    ].

xa_be_leaf_ub_blks_key(Bs, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_ub_blks_key(
                Bs,
                al_wrap((I + 1)),
                N,
                al_cons(xa_be_leaf_ub_blk_key(xa_air_v_blk_at(Bs, I)), Acc)
            )
    end.

%% Exact equality of two AIR functions in name, parameters, return types, function attributes, `used-eff`, caps, and
%% every block (labels, block parameters, ordered instructions with operands and attributes, terminators).
xa_be_leaf_ub_fn_equal_p(A, B) ->
    case (al_str(xa_air_fn_name(A)) =:= al_str(xa_air_fn_name(B))) of
        true ->
            case (xa_air_fn_params(A) =:= xa_air_fn_params(B)) of
                true ->
                    case (xa_air_fn_rets(A) =:= xa_air_fn_rets(B)) of
                        true ->
                            case (xa_air_fn_attrs(A) =:= xa_air_fn_attrs(B)) of
                                true ->
                                    case (xa_air_fn_effects(A) =:= xa_air_fn_effects(B)) of
                                        true ->
                                            case (xa_air_fn_caps(A) =:= xa_air_fn_caps(B)) of
                                                true ->
                                                    begin
                                                        Ba = xa_air_fn_blocks(A),
                                                        Bb = xa_air_fn_blocks(B),
                                                        ((xa_air_v_nblks(Ba) =:= xa_air_v_nblks(Bb)) andalso
                                                            (xa_be_leaf_ub_blks_key(Ba, 0, xa_air_v_nblks(Ba), nil) =:= xa_be_leaf_ub_blks_key(Bb, 0, xa_air_v_nblks(Bb), nil)))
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

%% Effect trace of a block: in-order `(op . dst)` of its allocation, memory, TC, call, division, and FP instructions.
xa_be_leaf_ub_effects(Is, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Ins = xa_air_v_inst_at(Is, I),
            xa_be_leaf_ub_effects(
                Is,
                al_wrap((I + 1)),
                N,
                case al_truthy(xa_be_leaf_rw_effect_op_p(xa_be_leaf_rw_op(Ins))) of
                    true -> al_cons(al_cons(xa_be_leaf_rw_op(Ins), xa_be_leaf_rw_d0(Ins)), Acc);
                    false -> Acc
                end
            )
    end.

%% Origin of clone block name bn in fn-pre through the replay log: itself, or the shared cold block it was split from
%% (with the copy suffix); nil for a fresh R6 block.
xa_be_leaf_ub_origin(Log, Bn) ->
    case (Log =:= nil orelse Log =:= []) of
        true -> al_cons(Bn, "");
        false -> case ((al_nth(0, al_car(Log)) =:= r0) andalso
            al_pairp(al_nth(2, al_car(Log))) andalso
            al_truthy(member(Bn, al_nth(2, al_car(Log))))) of
            true -> al_cons(al_nth(1, al_car(Log)), al_sub(Bn, al_len(al_nth(1, al_car(Log))), al_len(Bn)));
            false -> case ((al_nth(0, al_car(Log)) =:= r0) andalso
                (al_nth(1, al_car(Log)) =:= Bn) andalso
                (al_nth(2, al_car(Log)) =:= bail)) of
                true -> nil;
                false -> case ((al_nth(0, al_car(Log)) =:= r6ok) andalso (al_nth(1, al_car(Log)) =:= Bn)) of
                    true -> nil;
                    false -> xa_be_leaf_ub_origin(al_cdr(Log), Bn)
                end
            end
        end
    end.

%% Deleted `(op . dst)` effects of block bn recorded in the log (by any footprint), and whether R8 replaced its body.
xa_be_leaf_ub_deleted(Log, Bn, Acc) ->
    case (Log =:= nil orelse Log =:= []) of
        true -> Acc;
        false -> case (al_pairp(al_car(Log)) andalso
            (xa_list_len(al_car(Log)) =:= 4) andalso
            (al_nth(1, al_car(Log)) =:= Bn)) of
            true -> xa_be_leaf_ub_deleted(
                al_cdr(Log),
                Bn,
                al_cons(al_cons(al_nth(3, al_car(Log)), al_nth(2, al_car(Log))), Acc)
            );
            false -> xa_be_leaf_ub_deleted(al_cdr(Log), Bn, Acc)
        end
    end.

xa_be_leaf_ub_r8_p(Log, Bn) ->
    case (Log =:= nil orelse Log =:= []) of
        true -> nil;
        false -> case ((al_nth(0, al_car(Log)) =:= r8) andalso (al_nth(1, al_car(Log)) =:= Bn)) of
            true -> true;
            false -> xa_be_leaf_ub_r8_p(al_cdr(Log), Bn)
        end
    end.

%% Remove from effect list es every `(op . dst)` whose dst (suffixed) was deleted; a destination-less effect (a store)
%% consumes one logged `(op . nil)` deletion of the same block, in order (a multiset, never a wildcard).
xa_be_leaf_ub_minus_dels(Es, Dels, Sfx) ->
    xa_be_leaf_ub_minus_dels_acc(Es, Dels, Sfx, nil).

xa_be_leaf_ub_minus_dels_acc(Es, Dels, Sfx, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_truthy(al_cdr(al_car(Es))) andalso
            al_truthy(member(al_cons(al_car(al_car(Es)), (al_cdr(al_car(Es)) ++ Sfx)), Dels))) of
            true -> xa_be_leaf_ub_minus_dels_acc(al_cdr(Es), Dels, Sfx, Acc);
            false -> case (al_null(al_cdr(al_car(Es))) andalso al_truthy(member([al_car(al_car(Es))], Dels))) of
                true -> xa_be_leaf_ub_minus_dels_acc(
                    al_cdr(Es),
                    xa_be_leaf_rw_list_rm(Dels, [al_car(al_car(Es))]),
                    Sfx,
                    Acc
                );
                false -> xa_be_leaf_ub_minus_dels_acc(
                    al_cdr(Es),
                    Dels,
                    Sfx,
                    al_cons(al_cons(al_car(al_car(Es)), case al_truthy(al_cdr(al_car(Es))) of
                        true -> (al_cdr(al_car(Es)) ++ Sfx);
                        false -> nil
                    end), Acc)
                )
            end
        end
    end.

%% Complete, ordered effect accounting (Section 3.4 (b)), checked independently of the appliers: for every surviving
%% clone block, the fn-pre effects of its origin block minus exactly the logged footprint deletions equal the clone
%% block's effects in the same order (an R8 bailout block keeps none); a deleted, duplicated, or reordered effect
%% rejects.
xa_be_leaf_ub_effects_ok_p(FnPre, Lfn, Log) ->
    Pb = xa_be_leaf_ub_blk_index(xa_air_fn_blocks(FnPre), 0, #{}),
    Lb = xa_air_fn_blocks(Lfn),
    xa_be_leaf_ub_effects_blks(Pb, Lb, 0, xa_air_v_nblks(Lb), Log).

xa_be_leaf_ub_blk_index(Bs, I, M) ->
    case (I >= xa_air_v_nblks(Bs)) of
        true -> M;
        false ->
            xa_be_leaf_ub_blk_index(
                Bs,
                al_wrap((I + 1)),
                al_put(M, xa_air_blk_name(xa_air_v_blk_at(Bs, I)), xa_air_v_blk_at(Bs, I))
            )
    end.

xa_be_leaf_ub_effects_blks(Pb, Lb, I, N, Log) ->
    case (I >= N) of
        true -> true;
        false ->
            B = xa_air_v_blk_at(Lb, I),
            Bn = xa_air_blk_name(B),
            O = xa_be_leaf_ub_origin(Log, Bn),
            Le = xa_be_leaf_ub_effects(xa_air_blk_insts(B), 0, xa_air_v_ninsts(xa_air_blk_insts(B)), nil),
            case al_truthy(case (O =:= nil orelse O =:= []) of
                true -> (Le =:= nil orelse Le =:= []);
                false -> case (not maps:is_key(al_car(O), Pb)) of
                    true -> nil;
                    false -> case al_truthy(xa_be_leaf_ub_r8_p(Log, Bn)) of
                        true -> case (Le =:= nil orelse Le =:= []) of
                            true ->
                                xa_be_leaf_rw_bail_term_p(xa_air_blk_term(B));
                            false -> nil
                        end;
                        false -> P = maps:get(al_car(O), Pb, nil),
                        Pe = xa_be_leaf_ub_effects(xa_air_blk_insts(P), 0, xa_air_v_ninsts(xa_air_blk_insts(P)), nil),
                        (xa_be_leaf_ub_minus_dels(Pe, xa_be_leaf_ub_deleted(Log, Bn, nil), al_cdr(O)) =:= Le)
                    end
                end
            end) of
                true ->
                    xa_be_leaf_ub_effects_blks(Pb, Lb, al_wrap((I + 1)), N, Log);
                false -> nil
            end
    end.

%% True when the log records the removal of fn-pre block bn (pruned unreachable, or deleted by an R3/R4 footprint).
xa_be_leaf_ub_removed_p(Log, Bn) ->
    case (Log =:= nil orelse Log =:= []) of
        true -> nil;
        false -> case ((al_nth(0, al_car(Log)) =:= prune) andalso (al_nth(1, al_car(Log)) =:= Bn)) of
            true -> true;
            false -> case ((al_nth(0, al_car(Log)) =:= r0) andalso
                (al_nth(1, al_car(Log)) =:= Bn) andalso
                al_pairp(al_nth(2, al_car(Log)))) of
                true -> true;
                false -> xa_be_leaf_ub_removed_p(al_cdr(Log), Bn)
            end
        end
    end.

%% Exit accounting (Section 3.4 (b)): every `ret` / `trap` exit block of fn-pre appears in the clone in the same block
%% (a `ret` stays a `ret`, or becomes the `br` of its R6 range check; a `trap` becomes an R8 `(trap "leaf_bail")`), or
%% the log proves its block removed; the clone never gains an exit the replay does not explain.
xa_be_leaf_ub_exits_ok_p(FnPre, Lfn, Log) ->
    xa_be_leaf_ub_exits_blks(
        xa_air_fn_blocks(FnPre),
        0,
        xa_be_leaf_ub_blk_index(xa_air_fn_blocks(Lfn), 0, #{}),
        Log
    ).

xa_be_leaf_ub_exits_blks(Bs, I, Lm, Log) ->
    case (I >= xa_air_v_nblks(Bs)) of
        true -> true;
        false ->
            B = xa_air_v_blk_at(Bs, I),
            Bn = xa_air_blk_name(B),
            Op = al_str(xa_air_term_op(xa_air_blk_term(B))),
            C = case maps:is_key(Bn, Lm) of
                true -> maps:get(Bn, Lm, nil);
                false -> nil
            end,
            Cop = case al_truthy(C) of
                true -> al_str(xa_air_term_op(xa_air_blk_term(C)));
                false -> ""
            end,
            case al_truthy(case (not ((Op =:= "ret") orelse (Op =:= "trap"))) of
                true -> true;
                false -> case (C =:= nil orelse C =:= []) of
                    true -> case xa_be_leaf_ub_removed_p(Log, Bn) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_be_leaf_ub_r0_split_p(Log, Bn)
                    end;
                    false -> case (Op =:= "ret") of
                        true -> ((Cop =:= "ret") orelse (Cop =:= "br"));
                        false -> case al_truthy(xa_be_leaf_rw_bail_term_p(xa_air_blk_term(C))) of
                            true ->
                                case xa_be_leaf_ub_r8_p(Log, Bn) of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        xa_be_leaf_rw_bail_term_p(xa_air_blk_term(B))
                                end;
                            false -> nil
                        end
                    end
                end
            end) of
                true ->
                    xa_be_leaf_ub_exits_blks(Bs, al_wrap((I + 1)), Lm, Log);
                false -> nil
            end
    end.

%% True when bn was split by R0 (its exits live on in the copies, each checked through its own origin).
xa_be_leaf_ub_r0_split_p(Log, Bn) ->
    case (Log =:= nil orelse Log =:= []) of
        true -> nil;
        false -> case ((al_nth(0, al_car(Log)) =:= r0) andalso
            (al_nth(1, al_car(Log)) =:= Bn) andalso
            al_pairp(al_nth(2, al_car(Log)))) of
            true -> true;
            false -> xa_be_leaf_ub_r0_split_p(al_cdr(Log), Bn)
        end
    end.

%% Replay script steps from ref, returning the final ref or 'fail at the first step that fails to re-prove.
xa_be_leaf_ub_replay(Ref, Steps) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> Ref;
        false -> R = xa_be_leaf_ub_step(Ref, al_car(Steps)),
        case (R =:= fail) of
            true -> fail;
            false -> xa_be_leaf_ub_replay(R, al_cdr(Steps))
        end
    end.

%% The translation validator: both functions within the Section 6.3 size caps, then replay the untrusted ordered script
%% from `ref := fn-pre` through the checked appliers, re-derive every final obligation on `ref`, require
%% `ref == lfn-unpriv` EXACTLY (lfn-unpriv carrying neither `"no-tc"` nor `"noguard"`), the recomputed `used-eff` within
%% `fn-pre`'s effects (plus `trap | noreturn` with a bailout), and the independent ordered effect accounting. Returns t
%% or nil.
xa_be_leaf_ub_verify_fn(FnPre, LfnUnpriv, Cps, Cret, Script) ->
    (not al_null(xa_be_leaf_ub_verify_fn_ref(FnPre, LfnUnpriv, Cps, Cret, Script))).

%% The translation validator returning its final replay state `ref` (whose re-derived division witnesses the MIR
%% verifiers consume), or nil.
xa_be_leaf_ub_verify_fn_ref(FnPre, LfnUnpriv, Cps, Cret, Script) ->
    Ref = case (al_truthy(xa_be_leaf_ub_size_ok_p(FnPre)) andalso
        al_truthy(xa_be_leaf_ub_size_ok_p(LfnUnpriv))) of
        true -> xa_be_leaf_ub_replay(xa_be_leaf_rw_of_fn(FnPre, Cps, Cret), Script);
        false -> fail
    end,
    case ((not (Ref =:= fail)) andalso
        (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(LfnUnpriv), "no-tc"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(LfnUnpriv), "noguard"))) andalso
        al_truthy(xa_be_leaf_ub_final_ok_p(Ref)) andalso
        al_truthy(begin
            Rf = xa_be_leaf_ub_mk_unpriv(Ref),
            De = begin
                E = xa_air_fn_effects(FnPre),
                case (E =:= nil orelse E =:= []) of
                    true -> 0;
                    false -> E
                end
            end,
            Allow = (De bor case al_truthy(xa_be_leaf_ub_has_bail_p(Ref, maps:get("order", Ref, nil))) of
            true -> 288;
            false -> 0
        end),
            Ue = xa_air_fn_effects(Rf),
            case ((Ue band Allow) =:= Ue) of
                true ->
                    case al_truthy(xa_be_leaf_ub_fn_equal_p(Rf, LfnUnpriv)) of
                        true ->
                            case al_truthy(xa_be_leaf_ub_effects_ok_p(FnPre, LfnUnpriv, maps:get("log", Ref, nil))) of
                                true ->
                                    xa_be_leaf_ub_exits_ok_p(FnPre, LfnUnpriv, maps:get("log", Ref, nil));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end)) of
        true -> Ref;
        false -> nil
    end.

%% Per-division witness table of clone f in AIR order (blocks, then instructions): one record `(name kind . val)` per AIR
%% division keyed by its SSA destination name (the identity the selector tags its MIR division with in a clone context),
%% with the validator's re-derived R9 witness `('w1 . u)` / `('w2 . sar-p)` from replay map nz, or `('none . nil)` for a
%% division without one (Section 3.4: the validator passes the MIR verifier, per division, the witness kind and the
%% expected copy-chain shape).
xa_be_leaf_ub_wits(F, Nz) ->
    xa_be_leaf_ub_wits_b(
        xa_air_fn_blocks(F),
        0,
        case (Nz =:= nil orelse Nz =:= []) of
            true -> #{};
            false -> Nz
        end,
        nil
    ).

xa_be_leaf_ub_wits_b(Bs, I, Nz, Acc) ->
    case (I >= xa_air_v_nblks(Bs)) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_ub_wits_b(
                Bs,
                al_wrap((I + 1)),
                Nz,
                xa_be_leaf_ub_wits_is(xa_air_blk_insts(xa_air_v_blk_at(Bs, I)), 0, Nz, Acc)
            )
    end.

xa_be_leaf_ub_wits_is(Is, K, Nz, Acc) ->
    case (K >= xa_air_v_ninsts(Is)) of
        true -> Acc;
        false ->
            Ins = xa_air_v_inst_at(Is, K),
            D = xa_be_leaf_rw_d0(Ins),
            xa_be_leaf_ub_wits_is(
                Is,
                al_wrap((K + 1)),
                Nz,
                case al_truthy(xa_be_x64_leaf_in_p(xa_be_leaf_rw_op(Ins), ["l.sdiv", "l.srem", "l.udiv", "l.urem"])) of
                    true ->
                        al_cons(al_cons(D, case (al_truthy(D) andalso maps:is_key(D, Nz) andalso al_pairp(maps:get(D, Nz, nil))) of
                    true -> maps:get(D, Nz, nil);
                    false -> [none]
                end), Acc);
                    false -> Acc
                end
            )
    end.

%% Verify an AIR function unprivileged through `xa-air-v-verify-fn-opts2` with the given `allow-leaf-bail-p`.
xa_be_leaf_ub_verify_air_p(F, AllowLeafBailP) ->
    al_car(xa_air_v_verify_fn_opts2(F, nil, al_put(#{}, xa_air_fn_name(F), F), #{}, nil, AllowLeafBailP)).

%% Section 6.3 per-export clone caps (Sol R1 C4): at most 96 blocks and 640 AIR-L instructions (terminators excluded),
%% enforced on `fn-pre` at admission and on both `fn-pre` and `lfn-unpriv` by the replay validator.
xa_be_leaf_ub_max_blks() ->
    96.

xa_be_leaf_ub_max_insts() ->
    640.

xa_be_leaf_ub_ninsts(Bs, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_be_leaf_ub_ninsts(
                Bs,
                al_wrap((I + 1)),
                N,
                al_wrap((Acc + xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(Bs, I)))))
            )
    end.

xa_be_leaf_ub_size_ok_p(F) ->
    Bs = xa_air_fn_blocks(F),
    Nb = xa_air_v_nblks(Bs),
    ((Nb =< xa_be_leaf_ub_max_blks()) andalso
        (xa_be_leaf_ub_ninsts(Bs, 0, Nb, 0) =< xa_be_leaf_ub_max_insts())).

%% True when every C parameter type and the C return type are in the unified leaf signature gate (Section 3.1).
xa_be_leaf_ub_sig_p(Cps, Cret) ->
    case al_truthy(xa_be_x64_leaf_in_p(Cret, ["i64", "int", "u64", "i32", "u32", "bool", "void", "f64"])) of
        true ->
            xa_be_leaf_ub_cps_ok_p(Cps);
        false -> nil
    end.

xa_be_leaf_ub_cps_ok_p(Cps) ->
    case (Cps =:= nil orelse Cps =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_x64_leaf_in_p(
            xa_be_x64_param_fty(al_car(Cps)),
            ["i64", "int", "u64", "c-ptr", "i32", "u32", "bool", "f64"]
        )) of
            true -> xa_be_leaf_ub_cps_ok_p(al_cdr(Cps));
            false -> nil
        end
    end.

%% Run the unboxer search on fn-pre: `(lfn-unpriv script ref)` or nil.
xa_be_leaf_ub_search(FnPre, Cps, Cret) ->
    Ref0 = xa_be_leaf_rw_of_fn(FnPre, Cps, Cret),
    S0 = xa_be_leaf_ub_phase0([Ref0, nil, nil]),
    Rr = xa_be_leaf_ub_rounds(S0, 1, al_wrap((xa_list_len(maps:get("order", al_nth(0, S0), nil)) + 8))),
    S1 = xa_be_leaf_ub_finish(al_car(Rr), al_wrap((al_cdr(Rr) + 1))),
    Ref = al_nth(0, S1),
    case al_truthy(xa_be_leaf_ub_final_ok_p(Ref)) of
        true -> [xa_be_leaf_ub_mk_unpriv(Ref), lists:reverse(al_nth(1, S1)), Ref];
        false -> nil
    end.

%% Unified AIR-L leaf pipeline (Section 3.1 Steps 2-4) for export fn with C parameters cps and C return cret:
%% returns `(lfn lfn-unpriv script tags wits)` with `lfn = lfn-unpriv + ("no-tc" "noguard")` and the tags and per-division
%% witnesses re-derived by the validator's replay, or nil to decline cleanly.
xa_be_leaf_unify(Fn, Cps, Cret) ->
    case ((not al_truthy(xa_be_leaf_ub_sig_p(Cps, Cret))) orelse
        (not (xa_list_len(xa_air_fn_params(Fn)) =:= xa_list_len(Cps))) orelse
        (not al_truthy(xa_be_leaf_ub_size_ok_p(Fn))) orelse
        (not al_truthy(xa_be_leaf_ub_verify_air_p(Fn, nil)))) of
        true -> nil;
        false ->
            Sr = xa_be_leaf_ub_search(Fn, Cps, Cret),
            Vref = case (al_truthy(Sr) andalso al_truthy(xa_be_leaf_ub_verify_air_p(al_nth(0, Sr), true))) of
                true -> xa_be_leaf_ub_verify_fn_ref(Fn, al_nth(0, Sr), Cps, Cret, al_nth(1, Sr));
                false -> nil
            end,
            case (Vref =:= nil orelse Vref =:= []) of
                true -> nil;
                false ->
                    U = al_nth(0, Sr),
                    Lfn = xa_air_mk_fn(
                        xa_air_fn_name(U),
                        xa_air_fn_params(U),
                        xa_air_fn_rets(U),
                        xa_air_fn_effects(U),
                        xa_air_fn_caps(U),
                        xa_air_fn_blocks(U),
                        xa_air_fn_valtbl(U),
                        xa_air_fn_valord(U),
                        xa_air_fn_blkidx(U),
                        xa_append_fast(xa_air_fn_attrs(U), ["no-tc", "noguard"])
                    ),
                    case al_truthy(xa_be_leaf_ub_attrs_delta_p(Lfn, U)) of
                        true ->
                            [
                                Lfn,
                                U,
                                al_nth(1, Sr),
                                maps:get("tags", Vref, nil),
                                xa_be_leaf_ub_wits(U, maps:get("nz", Vref, nil))
                            ];
                        false -> nil
                    end
            end
    end.

%% `lfn` differs from `lfn-unpriv` in exactly the two function attributes `"no-tc"` and `"noguard"` and nothing else.
xa_be_leaf_ub_attrs_delta_p(Lfn, U) ->
    ((xa_air_fn_attrs(Lfn) =:= xa_append_fast(xa_air_fn_attrs(U), ["no-tc", "noguard"])) andalso
        (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(U), "no-tc"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(U), "noguard"))) andalso
        (xa_air_fn_params(Lfn) =:= xa_air_fn_params(U)) andalso
        (xa_air_fn_rets(Lfn) =:= xa_air_fn_rets(U)) andalso
        (xa_air_fn_blocks(Lfn) =:= xa_air_fn_blocks(U)) andalso
        (xa_air_fn_effects(Lfn) =:= xa_air_fn_effects(U)) andalso
        (xa_air_fn_caps(Lfn) =:= xa_air_fn_caps(U))).

%% True when AIR function f contains a `(trap "leaf_bail")` terminator.
xa_be_leaf_fn_has_bail_p(F) ->
    xa_be_leaf_fn_bail_blks(xa_air_fn_blocks(F), 0).

xa_be_leaf_fn_bail_blks(Bs, I) ->
    case (I >= xa_air_v_nblks(Bs)) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_rw_bail_term_p(xa_air_blk_term(xa_air_v_blk_at(Bs, I)))) of
            true -> true;
            false -> xa_be_leaf_fn_bail_blks(Bs, al_wrap((I + 1)))
        end
    end.

%% Representation tags of the C parameters in order, from the unified result's tag map.
xa_be_leaf_ub_tag_list(Fps, M) ->
    xa_be_leaf_ub_tag_list_acc(Fps, M, nil).

xa_be_leaf_ub_tag_list_acc(Fps, M, Acc) ->
    case (Fps =:= nil orelse Fps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_ub_tag_list_acc(
                al_cdr(Fps),
                M,
                al_cons(maps:get(xa_air_v_param_name(al_car(Fps)), M, nil), Acc)
            )
    end.

%% Backend entry: the unified clone `(lfn . tags)` (tags in C parameter order) of export fn, or nil.
xa_be_leaf_unbox_air_tags(Fn, Params, RetTy) ->
    R = xa_be_leaf_unify(Fn, Params, RetTy),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> al_cons(al_nth(0, R), xa_be_leaf_ub_tag_list(xa_air_fn_params(Fn), al_nth(3, R)))
    end.

%% Unified AIR-L leaf pipeline with optional Wave 4A-2 helper splicing (Section 3.1 Step 2): when fn contains direct
%% module-local calls/tailcalls, splices the acyclic helper DAG from fn-map into `fn-pre` first, then runs Step 3-4.
xa_be_leaf_unify_mod(Fn, FnMap, Cps, Cret) ->
    FnPre = xa_be_leaf_splice_helpers(Fn, FnMap),
    case (FnPre =:= nil orelse FnPre =:= []) of
        true -> nil;
        false -> xa_be_leaf_unify(FnPre, Cps, Cret)
    end.

%% Backend entry of the unified clone drivers with optional helper splicing: `(lfn tags wits)` or nil.
xa_be_leaf_unbox_air_wits_mod(Fn, FnMap, Params, RetTy) ->
    R = xa_be_leaf_unify_mod(Fn, FnMap, Params, RetTy),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> [al_nth(0, R), xa_be_leaf_ub_tag_list(xa_air_fn_params(Fn), al_nth(3, R)), al_nth(4, R)]
    end.

%% Backend entry of the unified clone drivers: `(lfn tags wits)` (tags in C parameter order, wits the validator's
%% per-division witnesses in AIR order for the MIR division check), or nil.
xa_be_leaf_unbox_air_wits(Fn, Params, RetTy) ->
    xa_be_leaf_unbox_air_wits_mod(Fn, nil, Params, RetTy).

%% Backend entry: the verified unified clone `lfn` of export fn (with exactly `("no-tc" "noguard")`), or nil.
xa_be_leaf_unbox_air(Fn, Params, RetTy) ->
    R = xa_be_leaf_unbox_air_tags(Fn, Params, RetTy),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> al_car(R)
    end.

%% True when tags only use the representations the shared legacy (freestanding) leaf entries pack identically.
xa_be_leaf_legacy_tags_p(Tags) ->
    case (Tags =:= nil orelse Tags =:= []) of
        true -> true;
        false -> case al_truthy(member(al_car(Tags), ["tagged-61-signed", "tagged-60-unsigned", "raw-i32", "raw-u32", "raw-f64"])) of
            true -> xa_be_leaf_legacy_tags_p(al_cdr(Tags));
            false -> nil
        end
    end.

%% Entry-packing view of C parameters under representation tags: `raw-u64-mod` -> "leaf-raw64" (no check, raw
%% register), `raw-bool` -> "leaf-rawbool" (`zext(low8 != 0)`), `tagged-56-ptr` -> "leaf-ptr56" (`x >> 56 == 0`, `shl 3`);
%% every other parameter keeps its C type.
xa_be_leaf_entry_params(Params, Tags) ->
    xa_be_leaf_entry_params_acc(Params, Tags, nil).

xa_be_leaf_entry_params_acc(Params, Tags, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Tg = case (is_list(Tags) andalso Tags =/= []) of
                true -> al_car(Tags);
                false -> nil
            end,
            Nm = case al_pairp(al_car(Params)) of
                true -> al_car(al_car(Params));
                false -> "p"
            end,
            xa_be_leaf_entry_params_acc(
                al_cdr(Params),
                case (is_list(Tags) andalso Tags =/= []) of
                    true -> al_cdr(Tags);
                    false -> nil
                end,
                al_cons(case (Tg =:= "raw-u64-mod") of
                    true -> al_cons(Nm, "leaf-raw64");
                    false -> case (Tg =:= "raw-bool") of
                        true -> al_cons(Nm, "leaf-rawbool");
                        false -> case (Tg =:= "tagged-56-ptr") of
                            true -> al_cons(Nm, "leaf-ptr56");
                            false -> al_car(Params)
                        end
                    end
                end, Acc)
            )
    end.

%% True when entry-packed parameter type fty holds a tagged fixnum after packing.
xa_be_leaf_tagged_fty_p(Fty) ->
    case xa_be_x64_leaf_int_fty_p(Fty) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (Fty =:= "leaf-ptr56")
    end.

%% MIR return-conversion selector of a unified clone: none (`"raw"`) for the uniform `i64`, `"f64"` for `f64`.
xa_be_leaf_clone_ret_ty(Lfn) ->
    case (xa_air_fn_rets(Lfn) =:= ["f64"]) of
        true -> "f64";
        false -> "raw"
    end.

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

