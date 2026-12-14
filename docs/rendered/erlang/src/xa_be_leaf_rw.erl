% [Alien pure view (erlang) | 160 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_leaf_rb_mk/5, xa_be_leaf_rb_name/1, xa_be_leaf_rb_params/1, xa_be_leaf_rb_insts/1, xa_be_leaf_rb_term/1, xa_be_leaf_rb_attrs/1, xa_be_leaf_rw_insts_list/4, xa_be_leaf_rw_blks_of/5, xa_be_leaf_rw_of_fn_ex/4, xa_be_leaf_rw_idx_init/2, xa_be_leaf_rw_idx_uop/4, xa_be_leaf_rw_idx_ops/4, xa_be_leaf_rw_idx_insts_u/4, xa_be_leaf_rw_idx_defs_ps/4, xa_be_leaf_rw_idx_defs_ds/5, xa_be_leaf_rw_idx_defs_is/4, xa_be_leaf_rw_idx_edges/4, xa_be_leaf_rw_idx_blk_delta/3, xa_be_leaf_rw_of_fn/3, xa_be_leaf_rw_init_tags/3, xa_be_leaf_rw_to_fn/1, xa_be_leaf_rw_mk_blks/4, xa_be_leaf_rw_blk/2, xa_be_leaf_rw_put_blk/2, xa_be_leaf_rw_del_blk/2, xa_be_leaf_rw_dirty/1, xa_be_leaf_rw_log/2, xa_be_leaf_rw_an/1, xa_be_leaf_rw_seeds/3, xa_be_leaf_rw_var_p/2, xa_be_leaf_rw_vname/1, xa_be_leaf_rw_count_ops/3, xa_be_leaf_rw_nuses/2, xa_be_leaf_rw_sites/2, xa_be_leaf_rw_sites_blks/4, xa_be_leaf_rw_sites_insts/4, xa_be_leaf_rw_def/2, xa_be_leaf_rw_dinst/2, xa_be_leaf_rw_op/1, xa_be_leaf_rw_d0/1, xa_be_leaf_rw_dty/1, xa_be_leaf_rw_subst_ops/3, xa_be_leaf_rw_subst_ops_acc/4, xa_be_leaf_rw_subst_flat/4, xa_be_leaf_rw_subst_inst/3, xa_be_leaf_rw_subst_inst1/3, xa_be_leaf_rw_subst_term/3, xa_be_leaf_rw_subst_term1/3, xa_be_leaf_rw_subst/3, xa_be_leaf_rw_subst_blks/4, xa_be_leaf_rw_subst_is/4, xa_be_leaf_rw_del_def/3, xa_be_leaf_rw_rm_inst/3, xa_be_leaf_rw_repl_inst/4, xa_be_leaf_rw_repl_is/4, xa_be_leaf_rw_repl_inst_many/4, xa_be_leaf_rw_repl_is_many/4, xa_be_leaf_rw_set_term/3, xa_be_leaf_rw_refs_to/2, xa_be_leaf_rw_refs_to_blks/4, xa_be_leaf_rw_refs_to_in/5, xa_be_leaf_rw_refs_match/4, xa_be_leaf_rw_cold_p/1, xa_be_leaf_rw_top/1, xa_be_leaf_rw_fresh/2, xa_be_leaf_rw_retarget/4, xa_be_leaf_rw_rename_bref/2, xa_be_leaf_rw_retarget_sw/4, xa_be_leaf_rw_retarget_sw_acc/5, xa_be_leaf_rw_prune/1, xa_be_leaf_rw_reach/3, xa_be_leaf_rw_ref_names/2, xa_be_leaf_rw_unseen/3, xa_be_leaf_rw_rm_blks/2, xa_be_leaf_rw_del_blks/2, xa_be_leaf_rw_order_keep/3, xa_be_leaf_rw_rm_blks_log/2, xa_be_leaf_rw_list_rm/2, xa_be_leaf_rw_list_rm_acc/3, xa_be_leaf_rw_map_rm/2, xa_be_leaf_rw_pre_op_p/1, xa_be_leaf_rw_pre_inst_p/1, xa_be_leaf_rw_pre_big_p/2, xa_be_leaf_rw_nonpre_blk_ref_p/2, xa_be_leaf_rw_any_nonpre_ref_p/2, xa_be_leaf_rw_nonpre_blk_p/1, xa_be_leaf_rw_any_nonpre_p/1, xa_be_leaf_rw_nonpre_blk_at_p/4, xa_be_leaf_rw_any_nonpre_at_p/4, xa_be_leaf_rw_nonpre_blk_wm_p/5, xa_be_leaf_rw_any_nonpre_wm_p/5, xa_be_leaf_rw_has_div_p/1, xa_be_leaf_rw_has_div_ns/2, xa_be_leaf_rw_has_div_is/1, xa_be_leaf_rw_use_counts/1, xa_be_leaf_rw_pred_counts/1, xa_be_leaf_rw_touched_res/1, xa_be_leaf_rw_touched/1, xa_be_leaf_rw_touched_wl/3, xa_be_leaf_rw_touched_seed/6, xa_be_leaf_rw_touched_bfs/3, xa_be_leaf_rw_push_succs/3, xa_be_leaf_rw_bail_term_p/1, xa_be_leaf_rw_bail_term/0, xa_be_leaf_rw_rename_blk/2, xa_be_leaf_rw_blk_dsts/2, xa_be_leaf_rw_rename_ps/2, xa_be_leaf_rw_rename_ps_acc/3, xa_be_leaf_rw_rename_is/2, xa_be_leaf_rw_rename_is_acc/3, xa_be_leaf_rw_rename_uses/3, xa_be_leaf_rw_local_defs_p/2, xa_be_leaf_rw_local_names_p/3, xa_be_leaf_rw_sites_all_in_p/2, xa_be_leaf_rw_r0/2, xa_be_leaf_rw_r0_copies/5, xa_be_leaf_rw_splice/3, xa_be_leaf_rw_splice_acc/4, xa_be_leaf_rw_r1/2, xa_be_leaf_rw_r1b/2, xa_be_leaf_rw_all_pure_p/1, xa_be_leaf_rw_big_cmp_eval/3, xa_be_leaf_rw_r1b_match/3, xa_be_leaf_rw_r1b_big_sym/3, xa_be_leaf_rw_r1b_tag_chain/3, xa_be_leaf_rw_r1bt/2, xa_be_leaf_rw_r1bt_match/3, xa_be_leaf_rw_r1bt_word/3, xa_be_leaf_rw_r2/2, xa_be_leaf_rw_r2z/2, xa_be_leaf_rw_sb_operand/2, xa_be_leaf_rw_sb_load_p/1, xa_be_leaf_rw_pure_op_p/1, xa_be_leaf_rw_effect_op_p/1, xa_be_leaf_rw_pure_p/1, xa_be_leaf_rw_r10/2, xa_be_leaf_rw_all_dead_p/2, xa_be_leaf_rw_r10s/2, xa_be_leaf_rw_r10s_subst/3, xa_be_leaf_rw_r10s_drop/4, xa_be_leaf_rw_r10p/3, xa_be_leaf_rw_drop_nth/2, xa_be_leaf_rw_drop_nth_acc/3, xa_be_leaf_rw_drop_arg_refs/4, xa_be_leaf_rw_drop_arg_ops/3, xa_be_leaf_rw_drop_arg_acc/4, xa_be_leaf_rw_r10m/2, xa_be_leaf_rw_all_vars_p/1, xa_be_leaf_rw_r10m_subst/3, xa_be_leaf_rw_r8_body_ok_p/2, xa_be_leaf_rw_r8_scan/4, xa_be_leaf_rw_names_any_p/2, xa_be_leaf_rw_r8_private_p/3, xa_be_leaf_rw_r8_sites_in_p/2, xa_be_leaf_rw_r8/2, xa_be_leaf_rw_has_ret_p/1, xa_be_leaf_rw_has_ret_ns/2, xa_be_leaf_rw_has_irred_p/2, xa_be_leaf_rw_any_irred_is/2, xa_be_leaf_rw_r8nc/2]).

%% Block record of the replay state: `(name params insts term attrs)` with insts a list.
xa_be_leaf_rb_mk(Name, Params, Insts, Term, Attrs) ->
    [Name, Params, Insts, Term, Attrs].

xa_be_leaf_rb_name(B) ->
    al_nth(0, B).

xa_be_leaf_rb_params(B) ->
    al_nth(1, B).

xa_be_leaf_rb_insts(B) ->
    al_nth(2, B).

xa_be_leaf_rb_term(B) ->
    al_nth(3, B).

xa_be_leaf_rb_attrs(B) ->
    al_nth(3, al_cdr(B)).

%% Convert an instruction vector or list to a list.
xa_be_leaf_rw_insts_list(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> xa_be_leaf_rw_insts_list(Insts, al_wrap((I + 1)), N, al_cons(xa_air_v_inst_at(Insts, I), Acc))
    end.

%% Collect the blocks of AIR function blocks into `(order . blkmap)`.
xa_be_leaf_rw_blks_of(Blks, B, Nb, Order, M) ->
    case (B >= Nb) of
        true -> al_cons(lists:reverse(Order), M);
        false ->
            Blk = xa_air_v_blk_at(Blks, B),
            Nm = xa_air_blk_name(Blk),
            Is = xa_air_blk_insts(Blk),
            xa_be_leaf_rw_blks_of(
                Blks,
                al_wrap((B + 1)),
                Nb,
                al_cons(Nm, Order),
                al_put(M, Nm, xa_be_leaf_rb_mk(
                    Nm,
                    xa_air_blk_params(Blk),
                    xa_be_leaf_rw_insts_list(Is, 0, xa_air_v_ninsts(Is), nil),
                    xa_air_blk_term(Blk),
                    xa_air_blk_attrs(Blk)
                ))
            )
    end.

%% Initial replay state `ref := fn-pre` for C parameters cps (FFI descriptors), C return type cret, and optional
%% immutable module BigInt map `bigs` (`sym -> exact-int` outside 61-bit fixnum range). Maintains exact incremental
%% indexes (`defm`, `uc`, `useb`, `pc`, `preds`) across all block mutations so def/use/pred lookups stay O(1).
xa_be_leaf_rw_of_fn_ex(Fn, Cps, Cret, Bigs) ->
    Blks = xa_air_fn_blocks(Fn),
    Ob = xa_be_leaf_rw_blks_of(Blks, 0, xa_air_v_nblks(Blks), nil, #{}),
    R0 = xa_be_leaf_iv_puts(
        #{},
        [
            "name",
            xa_air_fn_name(Fn),
            "params",
            xa_air_fn_params(Fn),
            "rets",
            xa_air_fn_rets(Fn),
            "eff",
            xa_air_fn_effects(Fn),
            "caps",
            xa_air_fn_caps(Fn),
            "attrs",
            xa_air_fn_attrs(Fn),
            "order",
            al_car(Ob),
            "blk",
            al_cdr(Ob),
            "tags",
            xa_be_leaf_rw_init_tags(xa_air_fn_params(Fn), Cps, #{}),
            "rp",
            #{},
            "nz",
            #{},
            "bigs",
            case is_map(Bigs) of
                true -> Bigs;
                false -> #{}
            end,
            "defm",
            #{},
            "uc",
            #{},
            "useb",
            #{},
            "pc",
            #{},
            "preds",
            #{},
            "tch",
            nil,
            "tch-stale",
            nil,
            "log",
            nil,
            "an",
            nil,
            "r6-an",
            nil,
            "r6-tch",
            nil,
            "dirty",
            true,
            "cps",
            Cps,
            "cret",
            Cret,
            "round",
            0,
            "fresh",
            0
        ]
    ),
    xa_be_leaf_rw_idx_init(R0, al_car(Ob)).

%% Populate incremental def/use/pred indexes across initial block list ns in O(N).
xa_be_leaf_rw_idx_init(Ref, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Ref;
        false ->
            xa_be_leaf_rw_idx_init(
                xa_be_leaf_rw_idx_blk_delta(Ref, xa_be_leaf_rw_blk(Ref, al_car(Ns)), 1),
                al_cdr(Ns)
            )
    end.

%% Incremental index helpers: update `uc`/`useb` for one var use, operand lists, instructions, `defm`, and `pc`/`preds`.
xa_be_leaf_rw_idx_uop(St, Bn, Nm, D) ->
    Uc = al_car(St),
    Ub = al_cdr(St),
    C = al_wrap((case maps:is_key(Nm, Uc) of
    true -> maps:get(Nm, Uc, nil);
    false -> 0
end + D)),
    Uc1 = case (C > 0) of
        true -> al_put(Uc, Nm, C);
        false -> maps:remove(Nm, Uc)
    end,
    Bm = case maps:is_key(Nm, Ub) of
        true -> maps:get(Nm, Ub, nil);
        false -> #{}
    end,
    Bc = al_wrap((case maps:is_key(Bn, Bm) of
    true -> maps:get(Bn, Bm, nil);
    false -> 0
end + D)),
    Bm1 = case (Bc > 0) of
        true -> al_put(Bm, Bn, Bc);
        false -> maps:remove(Bn, Bm)
    end,
    Ub1 = case (al_len(Bm1) > 0) of
        true -> al_put(Ub, Nm, Bm1);
        false -> maps:remove(Nm, Ub)
    end,
    al_cons(Uc1, Ub1).

xa_be_leaf_rw_idx_ops(St, Bn, Os, D) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> St;
        false -> case (not al_pairp(al_car(Os))) of
            true -> xa_be_leaf_rw_idx_ops(St, Bn, al_cdr(Os), D);
            false -> case ((al_car(al_car(Os)) =:= var) andalso is_list(al_nth(1, al_car(Os)))) of
                true -> xa_be_leaf_rw_idx_ops(xa_be_leaf_rw_idx_uop(St, Bn, al_nth(1, al_car(Os)), D), Bn, al_cdr(Os), D);
                false -> case (al_car(al_car(Os)) =:= 'blk-ref') of
                    true -> xa_be_leaf_rw_idx_ops(St, Bn, xa_append_fast(al_nth(2, al_car(Os)), al_cdr(Os)), D);
                    false -> case (al_car(al_car(Os)) =:= 'sw-arm') of
                        true -> xa_be_leaf_rw_idx_ops(St, Bn, xa_append_fast(al_cdr(al_cdr(al_car(Os))), al_cdr(Os)), D);
                        false -> xa_be_leaf_rw_idx_ops(St, Bn, al_cdr(Os), D)
                    end
                end
            end
        end
    end.

xa_be_leaf_rw_idx_insts_u(St, Bn, Is, D) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> St;
        false ->
            xa_be_leaf_rw_idx_insts_u(
                xa_be_leaf_rw_idx_ops(St, Bn, xa_air_inst_args(al_car(Is)), D),
                Bn,
                al_cdr(Is),
                D
            )
    end.

xa_be_leaf_rw_idx_defs_ps(Dm, Bn, Ps, AddP) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Dm;
        false ->
            Nm = al_car(al_car(Ps)),
            xa_be_leaf_rw_idx_defs_ps(
                case al_truthy(AddP) of
                    true -> al_put(Dm, Nm, al_cons(Bn, param));
                    false -> maps:remove(Nm, Dm)
                end,
                Bn,
                al_cdr(Ps),
                AddP
            )
    end.

xa_be_leaf_rw_idx_defs_ds(Dm, Bn, Ins, Ds, AddP) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Dm;
        false ->
            Nm = xa_air_v_dst_name(al_car(Ds)),
            xa_be_leaf_rw_idx_defs_ds(
                case al_truthy(AddP) of
                    true -> al_put(Dm, Nm, al_cons(Bn, Ins));
                    false -> maps:remove(Nm, Dm)
                end,
                Bn,
                Ins,
                al_cdr(Ds),
                AddP
            )
    end.

xa_be_leaf_rw_idx_defs_is(Dm, Bn, Is, AddP) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Dm;
        false ->
            xa_be_leaf_rw_idx_defs_is(
                xa_be_leaf_rw_idx_defs_ds(Dm, Bn, al_car(Is), xa_air_inst_dsts(al_car(Is)), AddP),
                Bn,
                al_cdr(Is),
                AddP
            )
    end.

xa_be_leaf_rw_idx_edges(St, Bn, Rs, D) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> St;
        false ->
            Pc = al_car(St),
            Pr = al_cdr(St),
            Tgt = al_nth(1, al_car(Rs)),
            C = al_wrap((case maps:is_key(Tgt, Pc) of
    true -> maps:get(Tgt, Pc, nil);
    false -> 0
end + D)),
            Pc1 = case (C > 0) of
                true -> al_put(Pc, Tgt, C);
                false -> maps:remove(Tgt, Pc)
            end,
            Pm = case maps:is_key(Tgt, Pr) of
                true -> maps:get(Tgt, Pr, nil);
                false -> #{}
            end,
            Ec = al_wrap((case maps:is_key(Bn, Pm) of
    true -> maps:get(Bn, Pm, nil);
    false -> 0
end + D)),
            Pm1 = case (Ec > 0) of
                true -> al_put(Pm, Bn, Ec);
                false -> maps:remove(Bn, Pm)
            end,
            Pr1 = case (al_len(Pm1) > 0) of
                true -> al_put(Pr, Tgt, Pm1);
                false -> maps:remove(Tgt, Pr)
            end,
            xa_be_leaf_rw_idx_edges(al_cons(Pc1, Pr1), Bn, al_cdr(Rs), D)
    end.

xa_be_leaf_rw_idx_blk_delta(Ref, B, D) ->
    Bn = xa_be_leaf_rb_name(B),
    AddP = (D > 0),
    Dm1 = xa_be_leaf_rw_idx_defs_is(
        xa_be_leaf_rw_idx_defs_ps(maps:get("defm", Ref, nil), Bn, xa_be_leaf_rb_params(B), AddP),
        Bn,
        xa_be_leaf_rb_insts(B),
        AddP
    ),
    U0 = al_cons(maps:get("uc", Ref, nil), maps:get("useb", Ref, nil)),
    U1 = xa_be_leaf_rw_idx_ops(
        xa_be_leaf_rw_idx_insts_u(U0, Bn, xa_be_leaf_rb_insts(B), D),
        Bn,
        xa_air_term_args(xa_be_leaf_rb_term(B)),
        D
    ),
    E1 = xa_be_leaf_rw_idx_edges(
        al_cons(maps:get("pc", Ref, nil), maps:get("preds", Ref, nil)),
        Bn,
        xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(B)),
        D
    ),
    xa_be_leaf_iv_puts(
        Ref,
        ["defm", Dm1, "uc", al_car(U1), "useb", al_cdr(U1), "pc", al_car(E1), "preds", al_cdr(E1)]
    ).

%% Legacy 3-arg wrapper without module BigInt map.
xa_be_leaf_rw_of_fn(Fn, Cps, Cret) ->
    xa_be_leaf_rw_of_fn_ex(Fn, Cps, Cret, nil).

%% Initial representation tag of every parameter from its C type (Section 3.4); `raw-u64-mod`, `raw-bool`, and
%% `raw-f64` are only reached through an R11 transaction, so `u64`/`i64`/`int` start tagged and bool/f64 untagged.
xa_be_leaf_rw_init_tags(Fps, Cps, M) ->
    case ((Fps =:= nil orelse Fps =:= []) orelse (Cps =:= nil orelse Cps =:= [])) of
        true -> M;
        false ->
            Fty = xa_be_x64_param_fty(al_car(Cps)),
            xa_be_leaf_rw_init_tags(
                al_cdr(Fps),
                al_cdr(Cps),
                al_put(M, xa_air_v_param_name(al_car(Fps)), case ((Fty =:= "i64") orelse (Fty =:= "int")) of
                    true -> "tagged-61-signed";
                    false -> case (Fty =:= "u64") of
                        true -> "tagged-60-unsigned";
                        false -> case (Fty =:= "c-ptr") of
                            true -> "tagged-56-ptr";
                            false -> case (Fty =:= "i32") of
                                true -> "raw-i32";
                                false -> case (Fty =:= "u32") of
                                    true -> "raw-u32";
                                    false -> case (Fty =:= "bool") of
                                        true -> "val-bool-pending";
                                        false -> case (Fty =:= "f64") of
                                            true -> "f64-pending";
                                            false -> "unsupported"
                                        end
                                    end
                                end
                            end
                        end
                    end
                end)
            )
    end.

%% Rebuild an AIR-L function from replay state ref (blocks numbered by position).
xa_be_leaf_rw_to_fn(Ref) ->
    Bl = xa_be_leaf_rw_mk_blks(Ref, maps:get("order", Ref, nil), 0, nil),
    Bv = xa_air_list_to_vec(Bl),
    F0 = xa_air_mk_fn(
        maps:get("name", Ref, nil),
        maps:get("params", Ref, nil),
        maps:get("rets", Ref, nil),
        maps:get("eff", Ref, nil),
        maps:get("caps", Ref, nil),
        Bv,
        nil,
        nil,
        nil,
        maps:get("attrs", Ref, nil)
    ),
    xa_air_opt_rebuild_fn(F0, Bv).

xa_be_leaf_rw_mk_blks(Ref, Names, I, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = xa_be_leaf_rw_blk(Ref, al_car(Names)),
            xa_be_leaf_rw_mk_blks(
                Ref,
                al_cdr(Names),
                al_wrap((I + 1)),
                al_cons(xa_air_mk_blk(
                    I,
                    xa_be_leaf_rb_name(B),
                    xa_be_leaf_rb_params(B),
                    xa_air_list_to_vec(xa_be_leaf_rb_insts(B)),
                    xa_be_leaf_rb_term(B),
                    xa_be_leaf_rb_attrs(B)
                ), Acc)
            )
    end.

%% Block record of name nm, or nil.
xa_be_leaf_rw_blk(Ref, Nm) ->
    M = maps:get("blk", Ref, nil),
    case maps:is_key(Nm, M) of
        true -> maps:get(Nm, M, nil);
        false -> nil
    end.

%% Replace (or add) block record b, incrementally updating `defm`/`uc`/`useb`/`pc`/`preds` on changed parts only.
xa_be_leaf_rw_put_blk(Ref, B) ->
    Bn = xa_be_leaf_rb_name(B),
    Old = xa_be_leaf_rw_blk(Ref, Bn),
    case (Old =:= nil orelse Old =:= []) of
        true -> al_put(xa_be_leaf_rw_idx_blk_delta(Ref, B, 1), "blk", al_put(maps:get("blk", Ref, nil), Bn, B));
        false ->
            PChg = (not (xa_be_leaf_rb_params(Old) =:= xa_be_leaf_rb_params(B))),
            IChg = (not (xa_be_leaf_rb_insts(Old) =:= xa_be_leaf_rb_insts(B))),
            TChg = (not (xa_be_leaf_rb_term(Old) =:= xa_be_leaf_rb_term(B))),
            Dm0 = maps:get("defm", Ref, nil),
            Dm1 = case al_truthy(PChg) of
                true -> xa_be_leaf_rw_idx_defs_ps(Dm0, Bn, xa_be_leaf_rb_params(Old), nil);
                false -> Dm0
            end,
            Dm2 = case al_truthy(IChg) of
                true -> xa_be_leaf_rw_idx_defs_is(Dm1, Bn, xa_be_leaf_rb_insts(Old), nil);
                false -> Dm1
            end,
            Dm3 = case al_truthy(PChg) of
                true -> xa_be_leaf_rw_idx_defs_ps(Dm2, Bn, xa_be_leaf_rb_params(B), true);
                false -> Dm2
            end,
            Dm4 = case al_truthy(IChg) of
                true -> xa_be_leaf_rw_idx_defs_is(Dm3, Bn, xa_be_leaf_rb_insts(B), true);
                false -> Dm3
            end,
            U0 = al_cons(maps:get("uc", Ref, nil), maps:get("useb", Ref, nil)),
            U1 = case al_truthy(IChg) of
                true ->
                    xa_be_leaf_rw_idx_insts_u(
                        xa_be_leaf_rw_idx_insts_u(U0, Bn, xa_be_leaf_rb_insts(Old), -1),
                        Bn,
                        xa_be_leaf_rb_insts(B),
                        1
                    );
                false -> U0
            end,
            U2 = case al_truthy(TChg) of
                true ->
                    xa_be_leaf_rw_idx_ops(
                        xa_be_leaf_rw_idx_ops(U1, Bn, xa_air_term_args(xa_be_leaf_rb_term(Old)), -1),
                        Bn,
                        xa_air_term_args(xa_be_leaf_rb_term(B)),
                        1
                    );
                false -> U1
            end,
            E0 = al_cons(maps:get("pc", Ref, nil), maps:get("preds", Ref, nil)),
            E1 = case al_truthy(TChg) of
                true ->
                    xa_be_leaf_rw_idx_edges(
                        xa_be_leaf_rw_idx_edges(E0, Bn, xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(Old)), -1),
                        Bn,
                        xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(B)),
                        1
                    );
                false -> E0
            end,
            xa_be_leaf_iv_puts(
                Ref,
                [
                    "blk",
                    al_put(maps:get("blk", Ref, nil), Bn, B),
                    "defm",
                    Dm4,
                    "uc",
                    al_car(U2),
                    "useb",
                    al_cdr(U2),
                    "pc",
                    al_car(E1),
                    "preds",
                    al_cdr(E1)
                ]
            )
    end.

%% Remove block record named bn and subtract its defs/uses/edges from incremental indexes.
xa_be_leaf_rw_del_blk(Ref, Bn) ->
    Old = xa_be_leaf_rw_blk(Ref, Bn),
    case (Old =:= nil orelse Old =:= []) of
        true -> Ref;
        false -> al_put(xa_be_leaf_rw_idx_blk_delta(Ref, Old, -1), "blk", maps:remove(Bn, maps:get("blk", Ref, nil)))
    end.

%% Mark ref dirty (its cached analysis and `touched` map must be recomputed before the next interval/PRE proof).
xa_be_leaf_rw_dirty(Ref) ->
    xa_be_leaf_iv_puts(
        Ref,
        ["dirty", true, "an", nil, "r6-an", nil, "r6-tch", nil, "tch", nil, "tch-stale", nil]
    ).

%% Append a deletion/rewrite record to the accounting log.
xa_be_leaf_rw_log(Ref, E) ->
    al_put(Ref, "log", al_cons(E, maps:get("log", Ref, nil))).

%% The analysis of the current ref (recomputed when dirty), or 'fail. Seeds come from the current tags.
xa_be_leaf_rw_an(Ref) ->
    case ((not al_truthy(maps:get("dirty", Ref, nil))) andalso (not al_null(maps:get("an", Ref, nil)))) of
        true -> al_cons(Ref, maps:get("an", Ref, nil));
        false ->
            An = xa_be_leaf_iv_analyze(
                xa_be_leaf_rw_to_fn(Ref),
                xa_be_leaf_rw_seeds(Ref, maps:get("params", Ref, nil), #{})
            ),
            al_cons(al_put(al_put(Ref, "an", An), "dirty", nil), An)
    end.

%% Analysis seeds of the function parameters from their current representation tags.
xa_be_leaf_rw_seeds(Ref, Ps, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            Pn = xa_air_v_param_name(al_car(Ps)),
            Tg = maps:get(Pn, maps:get("tags", Ref, nil), nil),
            xa_be_leaf_rw_seeds(Ref, al_cdr(Ps), al_put(M, Pn, xa_be_leaf_iv_seed(Tg)))
    end.

%% True when operand o is `(var nm)`.
xa_be_leaf_rw_var_p(O, Nm) ->
    ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= var) andalso (al_nth(1, O) =:= Nm)).

%% SSA name of `(var x)` operand o, else nil.
xa_be_leaf_rw_vname(O) ->
    case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= var) andalso is_list(al_nth(1, O))) of
        true -> al_nth(1, O);
        false -> nil
    end.

%% Count reads of nm inside operand list os (block-ref and switch-arm arguments included).
xa_be_leaf_rw_count_ops(Os, Nm, N) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> N;
        false -> case (not al_pairp(al_car(Os))) of
            true -> xa_be_leaf_rw_count_ops(al_cdr(Os), Nm, N);
            false -> case al_truthy(xa_be_leaf_rw_var_p(al_car(Os), Nm)) of
                true -> xa_be_leaf_rw_count_ops(al_cdr(Os), Nm, al_wrap((N + 1)));
                false -> case (al_car(al_car(Os)) =:= 'blk-ref') of
                    true -> xa_be_leaf_rw_count_ops(xa_append_fast(al_nth(2, al_car(Os)), al_cdr(Os)), Nm, N);
                    false -> case (al_car(al_car(Os)) =:= 'sw-arm') of
                        true -> xa_be_leaf_rw_count_ops(xa_append_fast(al_cdr(al_cdr(al_car(Os))), al_cdr(Os)), Nm, N);
                        false -> xa_be_leaf_rw_count_ops(al_cdr(Os), Nm, N)
                    end
                end
            end
        end
    end.

%% Number of reads of SSA name nm anywhere in ref (O(1) via incremental `uc` index).
xa_be_leaf_rw_nuses(Ref, Nm) ->
    Uc = maps:get("uc", Ref, nil),
    case maps:is_key(Nm, Uc) of
        true -> maps:get(Nm, Uc, nil);
        false -> 0
    end.

%% Use sites of nm: list of `(blkname kind inst)` with kind 'inst or 'term, scanning only blocks in `useb[nm]`.
xa_be_leaf_rw_sites(Ref, Nm) ->
    Ub = maps:get("useb", Ref, nil),
    Bm = case maps:is_key(Nm, Ub) of
        true -> maps:get(Nm, Ub, nil);
        false -> nil
    end,
    case (Bm =:= nil orelse Bm =:= []) of
        true -> nil;
        false -> xa_be_leaf_rw_sites_blks(Ref, maps:keys(Bm), Nm, nil)
    end.

xa_be_leaf_rw_sites_blks(Ref, Names, Nm, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = xa_be_leaf_rw_blk(Ref, al_car(Names)),
            A1 = xa_be_leaf_rw_sites_insts(al_car(Names), xa_be_leaf_rb_insts(B), Nm, Acc),
            A2 = case (xa_be_leaf_rw_count_ops(xa_air_term_args(xa_be_leaf_rb_term(B)), Nm, 0) > 0) of
                true -> al_cons([al_car(Names), term, xa_be_leaf_rb_term(B)], A1);
                false -> A1
            end,
            xa_be_leaf_rw_sites_blks(Ref, al_cdr(Names), Nm, A2)
    end.

xa_be_leaf_rw_sites_insts(Bn, Is, Nm, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Acc;
        false -> case (xa_be_leaf_rw_count_ops(xa_air_inst_args(al_car(Is)), Nm, 0) > 0) of
            true -> xa_be_leaf_rw_sites_insts(Bn, al_cdr(Is), Nm, al_cons([Bn, inst, al_car(Is)], Acc));
            false -> xa_be_leaf_rw_sites_insts(Bn, al_cdr(Is), Nm, Acc)
        end
    end.

%% Defining `(blkname . inst)` of SSA name nm, `(blkname . 'param)` for a block parameter, or nil (O(1) via `defm`).
xa_be_leaf_rw_def(Ref, Nm) ->
    Dm = maps:get("defm", Ref, nil),
    case (al_truthy(Nm) andalso maps:is_key(Nm, Dm)) of
        true -> maps:get(Nm, Dm, nil);
        false -> nil
    end.

%% Defining instruction of nm or nil.
xa_be_leaf_rw_dinst(Ref, Nm) ->
    D = xa_be_leaf_rw_def(Ref, Nm),
    case ((is_list(D) andalso D =/= []) andalso (not (al_cdr(D) =:= param))) of
        true -> al_cdr(D);
        false -> nil
    end.

%% Opcode string of instruction ins.
xa_be_leaf_rw_op(Ins) ->
    al_str(xa_air_inst_op(Ins)).

%% First destination name of ins, or nil.
xa_be_leaf_rw_d0(Ins) ->
    Ds = xa_air_inst_dsts(Ins),
    case (is_list(Ds) andalso Ds =/= []) of
        true -> xa_air_v_dst_name(al_car(Ds));
        false -> nil
    end.

%% First destination type string of ins, or "".
xa_be_leaf_rw_dty(Ins) ->
    Ds = xa_air_inst_dsts(Ins),
    case (is_list(Ds) andalso Ds =/= []) of
        true -> al_str(xa_air_v_dst_type(al_car(Ds)));
        false -> ""
    end.

%% Substitute operand o for every read of nm inside operand list os.
xa_be_leaf_rw_subst_ops(Os, Nm, O) ->
    xa_be_leaf_rw_subst_ops_acc(Os, Nm, O, nil).

xa_be_leaf_rw_subst_ops_acc(Os, Nm, O, Acc) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not al_pairp(al_car(Os))) of
            true -> xa_be_leaf_rw_subst_ops_acc(al_cdr(Os), Nm, O, al_cons(al_car(Os), Acc));
            false -> case al_truthy(xa_be_leaf_rw_var_p(al_car(Os), Nm)) of
                true -> xa_be_leaf_rw_subst_ops_acc(al_cdr(Os), Nm, O, al_cons(O, Acc));
                false -> case (al_car(al_car(Os)) =:= 'blk-ref') of
                    true -> xa_be_leaf_rw_subst_ops_acc(
                        al_cdr(Os),
                        Nm,
                        O,
                        al_cons(['blk-ref', al_nth(1, al_car(Os)), xa_be_leaf_rw_subst_flat(al_nth(2, al_car(Os)), Nm, O, nil)], Acc)
                    );
                    false -> case (al_car(al_car(Os)) =:= 'sw-arm') of
                        true -> xa_be_leaf_rw_subst_ops_acc(
                            al_cdr(Os),
                            Nm,
                            O,
                            al_cons(['sw-arm' | al_cons(al_nth(1, al_car(Os)), xa_be_leaf_rw_subst_ops(al_cdr(al_cdr(al_car(Os))), Nm, O))], Acc)
                        );
                        false -> xa_be_leaf_rw_subst_ops_acc(al_cdr(Os), Nm, O, al_cons(al_car(Os), Acc))
                    end
                end
            end
        end
    end.

%% Substitute o for `(var nm)` in a flat operand list (block-reference arguments).
xa_be_leaf_rw_subst_flat(Os, Nm, O, Acc) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_be_leaf_rw_var_p(al_car(Os), Nm)) of
            true -> xa_be_leaf_rw_subst_flat(al_cdr(Os), Nm, O, al_cons(O, Acc));
            false -> xa_be_leaf_rw_subst_flat(al_cdr(Os), Nm, O, al_cons(al_car(Os), Acc))
        end
    end.

%% Instruction ins with its operands rewritten by `(xa-be-leaf-rw-subst-ops args nm o)` (the identical record when
%% it does not read nm, so instruction identity survives unrelated substitutions).
xa_be_leaf_rw_subst_inst(Ins, Nm, O) ->
    case (xa_be_leaf_rw_count_ops(xa_air_inst_args(Ins), Nm, 0) =:= 0) of
        true -> Ins;
        false -> xa_be_leaf_rw_subst_inst1(Ins, Nm, O)
    end.

xa_be_leaf_rw_subst_inst1(Ins, Nm, O) ->
    xa_air_mk_inst(
        xa_air_inst_dsts(Ins),
        xa_air_inst_op(Ins),
        xa_be_leaf_rw_subst_ops(xa_air_inst_args(Ins), Nm, O),
        xa_air_inst_facts(Ins),
        xa_air_inst_src(Ins),
        xa_air_inst_attrs(Ins)
    ).

%% Terminator tm with operands rewritten (identical when it does not read nm).
xa_be_leaf_rw_subst_term(Tm, Nm, O) ->
    case (xa_be_leaf_rw_count_ops(xa_air_term_args(Tm), Nm, 0) =:= 0) of
        true -> Tm;
        false -> xa_be_leaf_rw_subst_term1(Tm, Nm, O)
    end.

xa_be_leaf_rw_subst_term1(Tm, Nm, O) ->
    xa_air_mk_term(
        xa_air_term_op(Tm),
        xa_be_leaf_rw_subst_ops(xa_air_term_args(Tm), Nm, O),
        xa_air_term_src(Tm),
        xa_air_term_attrs(Tm)
    ).

%% Replace every read of nm in ref by operand o, visiting only blocks in `useb[nm]`.
xa_be_leaf_rw_subst(Ref, Nm, O) ->
    Ub = maps:get("useb", Ref, nil),
    Bm = case maps:is_key(Nm, Ub) of
        true -> maps:get(Nm, Ub, nil);
        false -> nil
    end,
    case (Bm =:= nil orelse Bm =:= []) of
        true -> Ref;
        false -> xa_be_leaf_rw_subst_blks(Ref, maps:keys(Bm), Nm, O)
    end.

xa_be_leaf_rw_subst_blks(Ref, Names, Nm, O) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Ref;
        false ->
            B = xa_be_leaf_rw_blk(Ref, al_car(Names)),
            xa_be_leaf_rw_subst_blks(
                xa_be_leaf_rw_put_blk(
                    Ref,
                    xa_be_leaf_rb_mk(
                        xa_be_leaf_rb_name(B),
                        xa_be_leaf_rb_params(B),
                        xa_be_leaf_rw_subst_is(xa_be_leaf_rb_insts(B), Nm, O, nil),
                        xa_be_leaf_rw_subst_term(xa_be_leaf_rb_term(B), Nm, O),
                        xa_be_leaf_rb_attrs(B)
                    )
                ),
                al_cdr(Names),
                Nm,
                O
            )
    end.

xa_be_leaf_rw_subst_is(Is, Nm, O, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_leaf_rw_subst_is(al_cdr(Is), Nm, O, al_cons(xa_be_leaf_rw_subst_inst(al_car(Is), Nm, O), Acc))
    end.

%% Delete the instruction defining nm (logged as `(rule blk dst op)`): O(1) index lookup/delta on `defm`/`uc`/`useb`,
%% plus O(I) instruction-list prefix scan and rebuild via `xa-be-leaf-rw-rm-inst` (up to O(I^2) for I dead defs in one block).
xa_be_leaf_rw_del_def(Ref, Nm, Rule) ->
    D = xa_be_leaf_rw_def(Ref, Nm),
    case ((D =:= nil orelse D =:= []) orelse (al_cdr(D) =:= param)) of
        true -> Ref;
        false ->
            Bn = al_car(D),
            Ins = al_cdr(D),
            B = xa_be_leaf_rw_blk(Ref, Bn),
            Nb = xa_be_leaf_rb_mk(
                Bn,
                xa_be_leaf_rb_params(B),
                xa_be_leaf_rw_rm_inst(xa_be_leaf_rb_insts(B), Ins, nil),
                xa_be_leaf_rb_term(B),
                xa_be_leaf_rb_attrs(B)
            ),
            Dm1 = xa_be_leaf_rw_idx_defs_ds(maps:get("defm", Ref, nil), Bn, Ins, xa_air_inst_dsts(Ins), nil),
            U1 = xa_be_leaf_rw_idx_ops(
                al_cons(maps:get("uc", Ref, nil), maps:get("useb", Ref, nil)),
                Bn,
                xa_air_inst_args(Ins),
                -1
            ),
            xa_be_leaf_rw_log(
                xa_be_leaf_iv_puts(
                    Ref,
                    [
                        "blk",
                        al_put(maps:get("blk", Ref, nil), Bn, Nb),
                        "defm",
                        Dm1,
                        "uc",
                        al_car(U1),
                        "useb",
                        al_cdr(U1)
                    ]
                ),
                [Rule, Bn, Nm, xa_be_leaf_rw_op(Ins)]
            )
    end.

xa_be_leaf_rw_rm_inst(Is, Ins, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Is) =:= Ins) of
            true -> xa_append_fast(lists:reverse(Acc), al_cdr(Is));
            false -> xa_be_leaf_rw_rm_inst(al_cdr(Is), Ins, al_cons(al_car(Is), Acc))
        end
    end.

%% Replace instruction old (by identity) with new in ref, applying the index delta only when old was found in block bn.
xa_be_leaf_rw_repl_inst(Ref, Bn, Old, New) ->
    B = xa_be_leaf_rw_blk(Ref, Bn),
    Nis = case al_truthy(B) of
        true -> xa_be_leaf_rw_repl_is(xa_be_leaf_rb_insts(B), Old, New, nil);
        false -> nil
    end,
    case (Nis =:= nil orelse Nis =:= []) of
        true -> Ref;
        false ->
            Nb = xa_be_leaf_rb_mk(Bn, xa_be_leaf_rb_params(B), Nis, xa_be_leaf_rb_term(B), xa_be_leaf_rb_attrs(B)),
            Dm1 = xa_be_leaf_rw_idx_defs_ds(
                xa_be_leaf_rw_idx_defs_ds(maps:get("defm", Ref, nil), Bn, Old, xa_air_inst_dsts(Old), nil),
                Bn,
                New,
                xa_air_inst_dsts(New),
                true
            ),
            U1 = xa_be_leaf_rw_idx_ops(
                xa_be_leaf_rw_idx_ops(
                    al_cons(maps:get("uc", Ref, nil), maps:get("useb", Ref, nil)),
                    Bn,
                    xa_air_inst_args(Old),
                    -1
                ),
                Bn,
                xa_air_inst_args(New),
                1
            ),
            xa_be_leaf_iv_puts(
                Ref,
                [
                    "blk",
                    al_put(maps:get("blk", Ref, nil), Bn, Nb),
                    "defm",
                    Dm1,
                    "uc",
                    al_car(U1),
                    "useb",
                    al_cdr(U1)
                ]
            )
    end.

xa_be_leaf_rw_repl_is(Is, Old, New, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case (al_car(Is) =:= Old) of
            true -> xa_append_fast(lists:reverse(al_cons(New, Acc)), al_cdr(Is));
            false -> xa_be_leaf_rw_repl_is(al_cdr(Is), Old, New, al_cons(al_car(Is), Acc))
        end
    end.

%% Replace instruction old (by identity) with a list of instructions news in block bn of ref.
xa_be_leaf_rw_repl_inst_many(Ref, Bn, Old, News) ->
    B = xa_be_leaf_rw_blk(Ref, Bn),
    Nb = xa_be_leaf_rb_mk(
        Bn,
        xa_be_leaf_rb_params(B),
        xa_be_leaf_rw_repl_is_many(xa_be_leaf_rb_insts(B), Old, News, nil),
        xa_be_leaf_rb_term(B),
        xa_be_leaf_rb_attrs(B)
    ),
    Dm1 = xa_be_leaf_rw_idx_defs_is(
        xa_be_leaf_rw_idx_defs_ds(maps:get("defm", Ref, nil), Bn, Old, xa_air_inst_dsts(Old), nil),
        Bn,
        News,
        true
    ),
    U1 = xa_be_leaf_rw_idx_insts_u(
        xa_be_leaf_rw_idx_ops(
            al_cons(maps:get("uc", Ref, nil), maps:get("useb", Ref, nil)),
            Bn,
            xa_air_inst_args(Old),
            -1
        ),
        Bn,
        News,
        1
    ),
    xa_be_leaf_iv_puts(
        Ref,
        [
            "blk",
            al_put(maps:get("blk", Ref, nil), Bn, Nb),
            "defm",
            Dm1,
            "uc",
            al_car(U1),
            "useb",
            al_cdr(U1)
        ]
    ).

xa_be_leaf_rw_repl_is_many(Is, Old, News, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Is) =:= Old) of
            true -> xa_rev_prepend(Acc, xa_append_fast(News, al_cdr(Is)));
            false -> xa_be_leaf_rw_repl_is_many(al_cdr(Is), Old, News, al_cons(al_car(Is), Acc))
        end
    end.

%% Replace the terminator of block bn.
xa_be_leaf_rw_set_term(Ref, Bn, Tm) ->
    B = xa_be_leaf_rw_blk(Ref, Bn),
    xa_be_leaf_rw_put_blk(
        Ref,
        xa_be_leaf_rb_mk(Bn, xa_be_leaf_rb_params(B), xa_be_leaf_rb_insts(B), Tm, xa_be_leaf_rb_attrs(B))
    ).

%% Every reference `(pblk slot args)` to block nm from terminators of ref, in block order: avoids an `order` scan when
%% nm has 0 or 1 distinct predecessor via `preds[nm]` (scanned predecessor terminators and returned edges still cost
%% work), and scans `order` (O(V)) when nm has >= 2 distinct predecessor blocks to preserve block order.
xa_be_leaf_rw_refs_to(Ref, Nm) ->
    Pr = maps:get("preds", Ref, nil),
    Pm = case maps:is_key(Nm, Pr) of
        true -> maps:get(Nm, Pr, nil);
        false -> nil
    end,
    case (Pm =:= nil orelse Pm =:= []) of
        true -> nil;
        false -> case (al_len(Pm) =:= 1) of
            true -> xa_be_leaf_rw_refs_to_blks(Ref, maps:keys(Pm), Nm, nil);
            false -> xa_be_leaf_rw_refs_to_in(Ref, maps:get("order", Ref, nil), Pm, Nm, nil)
        end
    end.

xa_be_leaf_rw_refs_to_blks(Ref, Names, Nm, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_rw_refs_to_blks(
                Ref,
                al_cdr(Names),
                Nm,
                xa_be_leaf_rw_refs_match(
                    al_car(Names),
                    xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(Ref, al_car(Names)))),
                    Nm,
                    Acc
                )
            )
    end.

xa_be_leaf_rw_refs_to_in(Ref, Names, Pm, Nm, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false -> case maps:is_key(al_car(Names), Pm) of
            true -> xa_be_leaf_rw_refs_to_in(
                Ref,
                al_cdr(Names),
                Pm,
                Nm,
                xa_be_leaf_rw_refs_match(
                    al_car(Names),
                    xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(Ref, al_car(Names)))),
                    Nm,
                    Acc
                )
            );
            false -> xa_be_leaf_rw_refs_to_in(Ref, al_cdr(Names), Pm, Nm, Acc)
        end
    end.

xa_be_leaf_rw_refs_match(Pb, Rs, Nm, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Acc;
        false -> case (al_nth(1, al_car(Rs)) =:= Nm) of
            true -> xa_be_leaf_rw_refs_match(
                Pb,
                al_cdr(Rs),
                Nm,
                al_cons([Pb, al_nth(0, al_car(Rs)), al_nth(2, al_car(Rs))], Acc)
            );
            false -> xa_be_leaf_rw_refs_match(Pb, al_cdr(Rs), Nm, Acc)
        end
    end.

%% True when block attrs carry `cold`.
xa_be_leaf_rw_cold_p(B) ->
    xa_air_v_has_attr_p(xa_be_leaf_rb_attrs(B), "cold").

%% Terminator opcode string of block b.
xa_be_leaf_rw_top(B) ->
    al_str(xa_air_term_op(xa_be_leaf_rb_term(B))).

%% Fresh SSA/block name derived from base that is unused in ref; returns `(name . ref)`.
xa_be_leaf_rw_fresh(Ref, Base) ->
    K = maps:get("fresh", Ref, nil),
    Nm = (Base ++ "__lf" ++ al_str(K)),
    case (al_truthy(xa_be_leaf_rw_blk(Ref, Nm)) orelse
        al_truthy(xa_be_leaf_rw_def(Ref, Nm)) orelse
        (xa_be_leaf_rw_nuses(Ref, Nm) > 0)) of
        true -> xa_be_leaf_rw_fresh(al_put(Ref, "fresh", al_wrap((K + 1))), Base);
        false -> al_cons(Nm, al_put(Ref, "fresh", al_wrap((K + 1))))
    end.

%% Retarget slot `slot` of the terminator of block pb to block name tgt (keeping its arguments).
xa_be_leaf_rw_retarget(Ref, Pb, Slot, Tgt) ->
    Tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(Ref, Pb)),
    Op = al_str(xa_air_term_op(Tm)),
    Ta = xa_air_term_args(Tm),
    xa_be_leaf_rw_set_term(
        Ref,
        Pb,
        xa_air_mk_term(
            xa_air_term_op(Tm),
            case (Op =:= "jump") of
                true -> [xa_be_leaf_rw_rename_bref(al_car(Ta), Tgt)];
                false -> case (Op =:= "br") of
                    true -> [
                        al_car(Ta),
                        case (Slot =:= 1) of
                            true -> xa_be_leaf_rw_rename_bref(al_nth(1, Ta), Tgt);
                            false -> al_nth(1, Ta)
                        end,
                        case (Slot =:= 2) of
                            true -> xa_be_leaf_rw_rename_bref(al_nth(2, Ta), Tgt);
                            false -> al_nth(2, Ta)
                        end
                    ];
                    false -> al_cons(al_car(Ta), xa_be_leaf_rw_retarget_sw(al_cdr(Ta), 3, Slot, Tgt))
                end
            end,
            xa_air_term_src(Tm),
            xa_air_term_attrs(Tm)
        )
    ).

xa_be_leaf_rw_rename_bref(R, Tgt) ->
    ['blk-ref', Tgt, al_nth(2, R)].

xa_be_leaf_rw_retarget_sw(Os, K, Slot, Tgt) ->
    xa_be_leaf_rw_retarget_sw_acc(Os, K, Slot, Tgt, nil).

xa_be_leaf_rw_retarget_sw_acc(Os, K, Slot, Tgt, Acc) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Os)) andalso (al_car(al_car(Os)) =:= 'blk-ref')) of
            true -> xa_be_leaf_rw_retarget_sw_acc(
                al_cdr(Os),
                al_wrap((K + 1)),
                Slot,
                Tgt,
                al_cons(case (K =:= Slot) of
                    true -> xa_be_leaf_rw_rename_bref(al_car(Os), Tgt);
                    false -> al_car(Os)
                end, Acc)
            );
            false -> case (al_pairp(al_car(Os)) andalso (al_car(al_car(Os)) =:= 'sw-arm')) of
                true -> xa_be_leaf_rw_retarget_sw_acc(
                    al_cdr(Os),
                    al_wrap((K + 1)),
                    Slot,
                    Tgt,
                    al_cons(case (K =:= Slot) of
                        true -> ['sw-arm', al_nth(1, al_car(Os)), xa_be_leaf_rw_rename_bref(al_nth(2, al_car(Os)), Tgt)];
                        false -> al_car(Os)
                    end, Acc)
                );
                false -> xa_be_leaf_rw_retarget_sw_acc(al_cdr(Os), K, Slot, Tgt, al_cons(al_car(Os), Acc))
            end
        end
    end.

%% Remove every block not reachable from entry in the current ref structurally (logged as `('prune blk)`).
xa_be_leaf_rw_prune(Ref) ->
    Seen = xa_be_leaf_rw_reach(Ref, [al_car(maps:get("order", Ref, nil))], #{}),
    Dead = xa_be_leaf_rw_unseen(maps:get("order", Ref, nil), Seen, nil),
    xa_be_leaf_rw_rm_blks(Ref, Dead).

xa_be_leaf_rw_reach(Ref, Wl, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Seen;
        false -> case maps:is_key(al_car(Wl), Seen) of
            true -> xa_be_leaf_rw_reach(Ref, al_cdr(Wl), Seen);
            false -> xa_be_leaf_rw_reach(
                Ref,
                xa_be_leaf_rw_ref_names(
                    xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(Ref, al_car(Wl)))),
                    al_cdr(Wl)
                ),
                al_put(Seen, al_car(Wl), true)
            )
        end
    end.

xa_be_leaf_rw_ref_names(Rs, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Acc;
        false -> xa_be_leaf_rw_ref_names(al_cdr(Rs), al_cons(al_nth(1, al_car(Rs)), Acc))
    end.

xa_be_leaf_rw_unseen(Names, Seen, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false -> case maps:is_key(al_car(Names), Seen) of
            true -> xa_be_leaf_rw_unseen(al_cdr(Names), Seen, Acc);
            false -> xa_be_leaf_rw_unseen(al_cdr(Names), Seen, al_cons(al_car(Names), Acc))
        end
    end.

xa_be_leaf_rw_rm_blks(Ref, Dead) ->
    case (Dead =:= nil orelse Dead =:= []) of
        true -> Ref;
        false ->
            Dm = xa_be_leaf_rw_set_add(#{}, Dead),
            xa_be_leaf_rw_rm_blks_log(
                al_put(xa_be_leaf_rw_del_blks(Ref, Dead), "order", xa_be_leaf_rw_order_keep(maps:get("order", Ref, nil), Dm, nil)),
                Dead
            )
    end.

xa_be_leaf_rw_del_blks(Ref, Dead) ->
    case (Dead =:= nil orelse Dead =:= []) of
        true -> Ref;
        false -> xa_be_leaf_rw_del_blks(xa_be_leaf_rw_del_blk(Ref, al_car(Dead)), al_cdr(Dead))
    end.

xa_be_leaf_rw_order_keep(Ord, Dm, Acc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> lists:reverse(Acc);
        false -> case maps:is_key(al_car(Ord), Dm) of
            true -> xa_be_leaf_rw_order_keep(al_cdr(Ord), Dm, Acc);
            false -> xa_be_leaf_rw_order_keep(al_cdr(Ord), Dm, al_cons(al_car(Ord), Acc))
        end
    end.

xa_be_leaf_rw_rm_blks_log(Ref, Dead) ->
    case (Dead =:= nil orelse Dead =:= []) of
        true -> Ref;
        false -> xa_be_leaf_rw_rm_blks_log(xa_be_leaf_rw_log(Ref, [prune, al_car(Dead)]), al_cdr(Dead))
    end.

xa_be_leaf_rw_list_rm(Xs, X) ->
    xa_be_leaf_rw_list_rm_acc(Xs, X, nil).

xa_be_leaf_rw_list_rm_acc(Xs, X, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Xs) =:= X) of
            true -> xa_rev_prepend(Acc, al_cdr(Xs));
            false -> xa_be_leaf_rw_list_rm_acc(al_cdr(Xs), X, al_cons(al_car(Xs), Acc))
        end
    end.

xa_be_leaf_rw_map_rm(M, K) ->
    maps:remove(K, M).

%% Positive whitelist PRE_OPS (Section 3.5); every other opcode is NON_PRE.
xa_be_leaf_rw_pre_op_p(Op) ->
    xa_be_x64_leaf_in_p(
        Op,
        [
            "h.refine",
            "l.val.bits",
            "l.fix.word",
            "l.add",
            "l.sub",
            "l.mul",
            "l.and",
            "l.or",
            "l.xor",
            "l.not",
            "l.neg",
            "l.shl",
            "l.shr",
            "l.sar",
            "l.rotr32",
            "l.bswap",
            "l.clz",
            "l.ctz",
            "l.umulh",
            "l.mulh",
            "l.add.c",
            "l.sub.c",
            "l.add.ovf",
            "l.sub.ovf",
            "l.mul.ovf",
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
            "l.sext",
            "l.zext",
            "l.trunc",
            "l.select",
            "l.i64.to.ptr"
        ]
    ).

%% True when instruction ins is in PRE_OPS: `h.const` only for an in-range `imm-i` (signed 61-bit) or `imm-nil`
%% (NEVER `imm-data`, an out-of-range BigInt, or an uncanonicalized `imm-t`).
xa_be_leaf_rw_pre_inst_p(Ins) ->
    Op = xa_be_leaf_rw_op(Ins),
    A = xa_air_inst_args(Ins),
    case (Op =:= "h.const") of
        true ->
            case (is_list(A) andalso A =/= []) of
                true ->
                    case al_pairp(al_car(A)) of
                        true ->
                            case case (al_car(al_car(A)) =:= 'imm-i') of
                                true ->
                                    xa_be_leaf_iv_fix_p(al_nth(1, al_car(A)));
                                false -> nil
                            end of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    (al_car(al_car(A)) =:= 'imm-nil')
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> xa_be_leaf_rw_pre_op_p(Op)
    end.

%% True when ins is a pure immutable module BigInt constant `(h.const (data sym))` with `sym` in `bigs`.
xa_be_leaf_rw_pre_big_p(Ref, Ins) ->
    Bigs = maps:get("bigs", Ref, nil),
    A = xa_air_inst_args(Ins),
    (is_map(Bigs) andalso
        (al_len(Bigs) > 0) andalso
        (xa_be_leaf_rw_op(Ins) =:= "h.const") andalso
        (is_list(A) andalso A =/= []) andalso
        al_pairp(al_car(A)) andalso
        (al_car(al_car(A)) =:= 'imm-data') andalso
        maps:is_key(al_str(al_nth(1, al_car(A))), Bigs)).

%% True when block b contains a NON_PRE instruction under `ref` (divisions are NON_PRE here; read-only module
%% BigInt constants in `bigs` are side-effect-free in PRE, while `lfn-unpriv` still enforces empty `data-map`).
xa_be_leaf_rw_nonpre_blk_ref_p(Ref, B) ->
    xa_be_leaf_rw_any_nonpre_ref_p(Ref, xa_be_leaf_rb_insts(B)).

xa_be_leaf_rw_any_nonpre_ref_p(Ref, Is) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case (al_truthy(xa_be_leaf_rw_pre_inst_p(al_car(Is))) orelse
            al_truthy(xa_be_leaf_rw_pre_big_p(Ref, al_car(Is)))) of
            true -> xa_be_leaf_rw_any_nonpre_ref_p(Ref, al_cdr(Is));
            false -> true
        end
    end.

%% True when block b contains a NON_PRE instruction (context-free opcode check; divisions are NON_PRE here).
xa_be_leaf_rw_nonpre_blk_p(B) ->
    xa_be_leaf_rw_any_nonpre_p(xa_be_leaf_rb_insts(B)).

xa_be_leaf_rw_any_nonpre_p(Is) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case (not al_truthy(xa_be_leaf_rw_pre_inst_p(al_car(Is)))) of
            true -> true;
            false -> xa_be_leaf_rw_any_nonpre_p(al_cdr(Is))
        end
    end.

%% True when block bn contains a NON_PRE instruction under analysis an: a 64-bit integer division (`l.sdiv`/`l.srem`/
%% `l.udiv`/`l.urem`) is replayable in PRE ONLY when it already has a re-derived W1/W2 nonzero divisor witness
%% (every idiv is either guarded or has a proven non-INT64_MIN dividend, and the MIR re-verifies every division `#DE`-free).
xa_be_leaf_rw_nonpre_blk_at_p(Ref, An, Bn, B) ->
    xa_be_leaf_rw_any_nonpre_at_p(Ref, An, Bn, xa_be_leaf_rb_insts(B)).

xa_be_leaf_rw_any_nonpre_at_p(Ref, An, Bn, Is) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case (al_truthy(xa_be_leaf_rw_pre_inst_p(al_car(Is))) orelse
            al_truthy(xa_be_leaf_rw_pre_big_p(Ref, al_car(Is)))) of
            true -> xa_be_leaf_rw_any_nonpre_at_p(Ref, An, Bn, al_cdr(Is));
            false -> case ((not (An =:= fail)) andalso (not al_null(xa_be_leaf_rw_div_wit(Ref, An, Bn, al_car(Is))))) of
                true -> xa_be_leaf_rw_any_nonpre_at_p(Ref, An, Bn, al_cdr(Is));
                false -> true
            end
        end
    end.

%% Indexed variant of `nonpre-blk-at-p` using precomputed W2 witness index `wm` (alias resolution + `idom` walks per div).
xa_be_leaf_rw_nonpre_blk_wm_p(Ref, An, Wm, Bn, B) ->
    xa_be_leaf_rw_any_nonpre_wm_p(Ref, An, Wm, Bn, xa_be_leaf_rb_insts(B)).

xa_be_leaf_rw_any_nonpre_wm_p(Ref, An, Wm, Bn, Is) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case (al_truthy(xa_be_leaf_rw_pre_inst_p(al_car(Is))) orelse
            al_truthy(xa_be_leaf_rw_pre_big_p(Ref, al_car(Is)))) of
            true -> xa_be_leaf_rw_any_nonpre_wm_p(Ref, An, Wm, Bn, al_cdr(Is));
            false -> case ((not (An =:= fail)) andalso
                (not al_null(xa_be_leaf_rw_div_wit_wm(Ref, An, Wm, Bn, al_car(Is))))) of
                true -> xa_be_leaf_rw_any_nonpre_wm_p(Ref, An, Wm, Bn, al_cdr(Is));
                false -> true
            end
        end
    end.

%% True when any instruction of ref is a 64-bit integer division (`l.sdiv`/`l.srem`/`l.udiv`/`l.urem`).
xa_be_leaf_rw_has_div_p(Ref) ->
    xa_be_leaf_rw_has_div_ns(Ref, maps:get("order", Ref, nil)).

xa_be_leaf_rw_has_div_ns(Ref, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_rw_has_div_is(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(Ref, al_car(Ns))))) of
            true -> true;
            false -> xa_be_leaf_rw_has_div_ns(Ref, al_cdr(Ns))
        end
    end.

xa_be_leaf_rw_has_div_is(Is) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_leaf_in_p(xa_be_leaf_rw_op(al_car(Is)), ["l.sdiv", "l.srem", "l.udiv", "l.urem"])) of
            true -> true;
            false -> xa_be_leaf_rw_has_div_is(al_cdr(Is))
        end
    end.

%% Incremental use-count map `ssa-name -> count` across all instructions and terminators of ref (O(1) lookup).
xa_be_leaf_rw_use_counts(Ref) ->
    maps:get("uc", Ref, nil).

%% Incremental incoming CFG reference count map `blk-name -> count` across all terminators of ref (O(1) lookup).
xa_be_leaf_rw_pred_counts(Ref) ->
    maps:get("pc", Ref, nil).

%% Conservative cached `touched-effect` map `(ref1 . tm)`: OR over all incoming edges of `touched-effect-out[pred]`,
%% entry receiving one synthetic `false` edge. Cost separates into optional `iv-analyze`, W2 witness index construction
%% (`single-entry-p`/`refs-to` can scan `order` on multi-pred joins), NON_PRE seed classification (`alias-src` + `idom`
%% chain walks per division), and O(V + E) BFS worklist reachability propagation. Cached `tch` is a conservative
%% over-approximation: R10 deleting a dead pure non-PRE `h.const` can leave a stale positive bit that only declines a
%% subsequent R8 (never falsely authorizes a bailout) and is cleared on round reset or invalidation.
xa_be_leaf_rw_touched_res(Ref) ->
    case (not al_null(maps:get("tch", Ref, nil))) of
        true -> al_cons(Ref, maps:get("tch", Ref, nil));
        false ->
            DivP = xa_be_leaf_rw_has_div_p(Ref),
            Ra = case al_truthy(DivP) of
                true -> xa_be_leaf_rw_an(Ref);
                false -> [Ref]
            end,
            Ref1 = al_car(Ra),
            An = al_cdr(Ra),
            Wm = case (al_truthy(DivP) andalso (not (An =:= fail))) of
                true -> xa_be_leaf_rw_w2_index(Ref1, An);
                false -> nil
            end,
            Tm = xa_be_leaf_rw_touched_wl(Ref1, An, Wm),
            al_cons(al_put(al_put(Ref1, "tch", Tm), "tch-stale", nil), Tm)
    end.

xa_be_leaf_rw_touched(Ref) ->
    al_cdr(xa_be_leaf_rw_touched_res(Ref)).

xa_be_leaf_rw_touched_wl(Ref, An, Wm) ->
    Seed = xa_be_leaf_rw_touched_seed(Ref, An, Wm, maps:get("order", Ref, nil), #{}, nil),
    xa_be_leaf_rw_touched_bfs(Ref, al_cdr(Seed), al_car(Seed)).

xa_be_leaf_rw_touched_seed(Ref, An, Wm, Ns, Tm, Wl) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> al_cons(Tm, Wl);
        false ->
            Bn = al_car(Ns),
            B = xa_be_leaf_rw_blk(Ref, Bn),
            Np = case (An =:= nil orelse An =:= []) of
                true -> xa_be_leaf_rw_nonpre_blk_ref_p(Ref, B);
                false -> xa_be_leaf_rw_nonpre_blk_wm_p(Ref, An, Wm, Bn, B)
            end,
            case al_truthy(Np) of
                true ->
                    St = xa_be_leaf_rw_push_succs(xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(B)), Tm, Wl),
                    xa_be_leaf_rw_touched_seed(Ref, An, Wm, al_cdr(Ns), al_car(St), al_cdr(St));
                false -> xa_be_leaf_rw_touched_seed(Ref, An, Wm, al_cdr(Ns), Tm, Wl)
            end
    end.

xa_be_leaf_rw_touched_bfs(Ref, Wl, Tm) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Tm;
        false ->
            B = xa_be_leaf_rw_blk(Ref, al_car(Wl)),
            St = case al_truthy(B) of
                true -> xa_be_leaf_rw_push_succs(xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(B)), Tm, al_cdr(Wl));
                false -> al_cons(Tm, al_cdr(Wl))
            end,
            xa_be_leaf_rw_touched_bfs(Ref, al_cdr(St), al_car(St))
    end.

xa_be_leaf_rw_push_succs(Rs, Tm, Wl) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> al_cons(Tm, Wl);
        false ->
            T0 = al_nth(1, al_car(Rs)),
            case maps:is_key(T0, Tm) of
                true -> xa_be_leaf_rw_push_succs(al_cdr(Rs), Tm, Wl);
                false -> xa_be_leaf_rw_push_succs(al_cdr(Rs), al_put(Tm, T0, true), al_cons(T0, Wl))
            end
    end.

%% True when a `(trap "leaf_bail")` terminator tm is in its canonical form (kind operand only, no extra operands).
xa_be_leaf_rw_bail_term_p(Tm) ->
    ((al_str(xa_air_term_op(Tm)) =:= "trap") andalso
        (xa_air_v_trap_kind_norm(al_car(xa_air_term_args(Tm))) =:= "leaf_bail") andalso
        al_null(al_cdr(xa_air_term_args(Tm)))).

%% The canonical bailout terminator.
xa_be_leaf_rw_bail_term() ->
    xa_air_mk_term("trap", [['imm-str', "leaf_bail"]], nil, nil).

%% Rename every destination and block parameter of block b with suffix sfx, returning the renamed block.
xa_be_leaf_rw_rename_blk(B, Sfx) ->
    Names = xa_append_fast(
        xa_be_x64_leaf_names(xa_be_leaf_rb_params(B), nil),
        xa_be_leaf_rw_blk_dsts(xa_be_leaf_rb_insts(B), nil)
    ),
    B1 = xa_be_leaf_rb_mk(
        (xa_be_leaf_rb_name(B) ++ Sfx),
        xa_be_leaf_rw_rename_ps(xa_be_leaf_rb_params(B), Sfx),
        xa_be_leaf_rw_rename_is(xa_be_leaf_rb_insts(B), Sfx),
        xa_be_leaf_rb_term(B),
        xa_be_leaf_rb_attrs(B)
    ),
    xa_be_leaf_rw_rename_uses(B1, Names, Sfx).

xa_be_leaf_rw_blk_dsts(Is, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_rw_blk_dsts(
                al_cdr(Is),
                xa_rev_prepend(xa_be_x64_leaf_names(xa_air_inst_dsts(al_car(Is)), nil), Acc)
            )
    end.

xa_be_leaf_rw_rename_ps(Ps, Sfx) ->
    xa_be_leaf_rw_rename_ps_acc(Ps, Sfx, nil).

xa_be_leaf_rw_rename_ps_acc(Ps, Sfx, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_rw_rename_ps_acc(
                al_cdr(Ps),
                Sfx,
                al_cons(al_cons((al_car(al_car(Ps)) ++ Sfx), al_cdr(al_car(Ps))), Acc)
            )
    end.

xa_be_leaf_rw_rename_is(Is, Sfx) ->
    xa_be_leaf_rw_rename_is_acc(Is, Sfx, nil).

xa_be_leaf_rw_rename_is_acc(Is, Sfx, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_rw_rename_is_acc(
                al_cdr(Is),
                Sfx,
                al_cons(xa_air_mk_inst(
                    xa_be_leaf_rw_rename_ps(xa_air_inst_dsts(al_car(Is)), Sfx),
                    xa_air_inst_op(al_car(Is)),
                    xa_air_inst_args(al_car(Is)),
                    xa_air_inst_facts(al_car(Is)),
                    xa_air_inst_src(al_car(Is)),
                    xa_air_inst_attrs(al_car(Is))
                ), Acc)
            )
    end.

xa_be_leaf_rw_rename_uses(B, Names, Sfx) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> B;
        false ->
            O = [var, (al_car(Names) ++ Sfx)],
            xa_be_leaf_rw_rename_uses(
                xa_be_leaf_rb_mk(
                    xa_be_leaf_rb_name(B),
                    xa_be_leaf_rb_params(B),
                    xa_be_leaf_rw_subst_is(xa_be_leaf_rb_insts(B), al_car(Names), O, nil),
                    xa_be_leaf_rw_subst_term(xa_be_leaf_rb_term(B), al_car(Names), O),
                    xa_be_leaf_rb_attrs(B)
                ),
                al_cdr(Names),
                Sfx
            )
    end.

%% True when no value defined in block b (parameter or destination) is read outside b.
xa_be_leaf_rw_local_defs_p(Ref, B) ->
    xa_be_leaf_rw_local_names_p(
        Ref,
        xa_be_leaf_rb_name(B),
        xa_append_fast(
            xa_be_x64_leaf_names(xa_be_leaf_rb_params(B), nil),
            xa_be_leaf_rw_blk_dsts(xa_be_leaf_rb_insts(B), nil)
        )
    ).

xa_be_leaf_rw_local_names_p(Ref, Bn, Names) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_rw_sites_all_in_p(xa_be_leaf_rw_sites(Ref, al_car(Names)), Bn)) of
            true -> xa_be_leaf_rw_local_names_p(Ref, Bn, al_cdr(Names));
            false -> nil
        end
    end.

xa_be_leaf_rw_sites_all_in_p(Ss, Bn) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false -> case (al_nth(0, al_car(Ss)) =:= Bn) of
            true -> xa_be_leaf_rw_sites_all_in_p(al_cdr(Ss), Bn);
            false -> nil
        end
    end.

%% (R0) Split a shared `("cold")` block bn with multiple incoming references into one private copy per reference,
%% each repeating the original body exactly (SSA names suffixed `__e<k>`), placed at bn's position.
xa_be_leaf_rw_r0(Ref, Bn) ->
    B = xa_be_leaf_rw_blk(Ref, Bn),
    Rs = case al_truthy(B) of
        true -> xa_be_leaf_rw_refs_to(Ref, Bn);
        false -> nil
    end,
    case ((B =:= nil orelse B =:= []) orelse
        (not al_truthy(xa_be_leaf_rw_cold_p(B))) orelse
        (xa_list_len(Rs) < 2) orelse
        (Bn =:= al_car(maps:get("order", Ref, nil))) orelse
        (not al_truthy(xa_be_leaf_rw_local_defs_p(Ref, B)))) of
        true -> fail;
        false -> xa_be_leaf_rw_r0_copies(Ref, B, Rs, 0, nil)
    end.

xa_be_leaf_rw_r0_copies(Ref, B, Rs, K, Names) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true ->
            Ord = xa_be_leaf_rw_splice(maps:get("order", Ref, nil), xa_be_leaf_rb_name(B), lists:reverse(Names)),
            xa_be_leaf_rw_dirty(
                xa_be_leaf_rw_log(
                    al_put(xa_be_leaf_rw_del_blk(Ref, xa_be_leaf_rb_name(B)), "order", Ord),
                    [r0, xa_be_leaf_rb_name(B), lists:reverse(Names)]
                )
            );
        false ->
            Sfx = ("__e" ++ al_str(K)),
            C = xa_be_leaf_rw_rename_blk(B, Sfx),
            case al_truthy(xa_be_leaf_rw_blk(Ref, xa_be_leaf_rb_name(C))) of
                true -> fail;
                false ->
                    xa_be_leaf_rw_r0_copies(
                        xa_be_leaf_rw_retarget(
                            xa_be_leaf_rw_put_blk(Ref, C),
                            al_nth(0, al_car(Rs)),
                            al_nth(1, al_car(Rs)),
                            xa_be_leaf_rb_name(C)
                        ),
                        B,
                        al_cdr(Rs),
                        al_wrap((K + 1)),
                        al_cons(xa_be_leaf_rb_name(C), Names)
                    )
            end
    end.

xa_be_leaf_rw_splice(Order, Bn, Names) ->
    xa_be_leaf_rw_splice_acc(Order, Bn, Names, nil).

xa_be_leaf_rw_splice_acc(Order, Bn, Names, Acc) ->
    case (Order =:= nil orelse Order =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Order) =:= Bn) of
            true -> xa_rev_prepend(Acc, xa_append_fast(Names, al_cdr(Order)));
            false -> xa_be_leaf_rw_splice_acc(al_cdr(Order), Bn, Names, al_cons(al_car(Order), Acc))
        end
    end.

%% (R1) Fold the `br` of block bn to a `jump` on a b1 proved constant in the post-fixpoint of the CURRENT ref, then
%% prune unreachable blocks via a CFG walk (prove before prune: the decision is computed before any removal).
%% Keeps cached `an` valid within the current round (dead edges pruned) and clears cached `tch` so subsequent R8 sees
%% newly-untouched blocks immediately.
xa_be_leaf_rw_r1(Ref, Bn) ->
    Ra = xa_be_leaf_rw_an(Ref),
    Ref1 = al_car(Ra),
    An = al_cdr(Ra),
    B = xa_be_leaf_rw_blk(Ref1, Bn),
    Bi = case ((An =:= fail) orelse (B =:= nil orelse B =:= [])) of
        true -> nil;
        false -> xa_be_leaf_iv_bidx(An, Bn)
    end,
    D = case (al_truthy(Bi) andalso (xa_be_leaf_rw_top(B) =:= "br")) of
        true -> xa_be_leaf_iv_decision(An, Bi);
        false -> nil
    end,
    case (D =:= nil orelse D =:= []) of
        true -> fail;
        false ->
            Ta = xa_air_term_args(xa_be_leaf_rb_term(B)),
            Keep = case (D =:= '$alien:sym:true') of
                true -> al_nth(1, Ta);
                false -> al_nth(2, Ta)
            end,
            Tm = xa_air_mk_term(
                "jump",
                [Keep],
                xa_air_term_src(xa_be_leaf_rb_term(B)),
                xa_air_term_attrs(xa_be_leaf_rb_term(B))
            ),
            xa_be_leaf_iv_puts(
                xa_be_leaf_rw_prune(xa_be_leaf_rw_log(xa_be_leaf_rw_set_term(Ref1, Bn, Tm), [r1, Bn, D])),
                ["tch", nil, "tch-stale", nil]
            )
    end.

%% (R1b) Constant-BigInt comparison collapse at block hn: checks structural `H -> (F, C)` + `bigs` match FIRST
%% before computing/reading the post-fixpoint `an` to prove `Z(x) == true`.
xa_be_leaf_rw_r1b(Ref, Hn) ->
    Bigs = maps:get("bigs", Ref, nil),
    M = case (is_map(Bigs) andalso (al_len(Bigs) > 0)) of
        true -> xa_be_leaf_rw_r1b_match(Ref, Bigs, Hn);
        false -> nil
    end,
    case (M =:= nil orelse M =:= []) of
        true -> fail;
        false ->
            Ra = xa_be_leaf_rw_an(Ref),
            Ref1 = al_car(Ra),
            An = al_cdr(Ra),
            Xn = al_nth(3, M),
            case ((An =:= fail) orelse (not al_truthy(xa_be_leaf_iv_z(xa_be_leaf_rw_av(An, Hn, [var, Xn]))))) of
                true -> fail;
                false ->
                    Keep = al_nth(0, M),
                    Sw = al_nth(1, M),
                    Sym = al_nth(2, M),
                    R1 = xa_be_leaf_rw_set_term(Ref1, Hn, xa_air_mk_term("jump", [Keep], nil, nil)),
                    R2 = xa_be_leaf_rw_prune(R1),
                    R3 = xa_be_leaf_rw_sweep(R2, Sw),
                    xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(R3, [r1b, Hn, Sym]))
            end
    end.

%% True when every instruction in list is is pure.
xa_be_leaf_rw_all_pure_p(Is) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_rw_pure_p(al_car(Is))) of
            true -> xa_be_leaf_rw_all_pure_p(al_cdr(Is));
            false -> nil
        end
    end.

%% Exact boolean result of comparing any 61-bit fixnum `x in [-2^60, 2^60 - 1]` against exact BigInt B outside that range.
xa_be_leaf_rw_big_cmp_eval(Rtsym, Bval, Swapped) ->
    Bpos = (Bval > 1152921504606846975),
    case (Rtsym =:= "rt_b_num_eq") of
        true -> nil;
        false -> case ((Rtsym =:= "rt_b_lt") orelse (Rtsym =:= "rt_b_le")) of
            true -> case al_truthy(Swapped) of
                true -> (not al_truthy(Bpos));
                false -> Bpos
            end;
            false -> case ((Rtsym =:= "rt_b_gt") orelse (Rtsym =:= "rt_b_ge")) of
                true -> case al_truthy(Swapped) of
                    true -> Bpos;
                    false -> (not al_truthy(Bpos))
                end;
                false -> nil
            end
        end
    end.

%% Structural match of the R1b constant-BigInt comparison diamond headed by hn: `(keep-bref sweep-names sym xname)` or nil.
xa_be_leaf_rw_r1b_match(Ref, Bigs, Hn) ->
    Hb = xa_be_leaf_rw_blk(Ref, Hn),
    Ta = case (al_truthy(Hb) andalso (xa_be_leaf_rw_top(Hb) =:= "br")) of
        true -> xa_air_term_args(xa_be_leaf_rb_term(Hb));
        false -> nil
    end,
    C = case al_truthy(Ta) of
        true -> xa_be_leaf_rw_vname(al_car(Ta));
        false -> nil
    end,
    Fn = case al_truthy(Ta) of
        true -> al_nth(1, al_nth(1, Ta));
        false -> nil
    end,
    Cn = case al_truthy(Ta) of
        true -> al_nth(1, al_nth(2, Ta));
        false -> nil
    end,
    Fb = case al_truthy(Fn) of
        true -> xa_be_leaf_rw_blk(Ref, Fn);
        false -> nil
    end,
    Cb = case al_truthy(Cn) of
        true -> xa_be_leaf_rw_blk(Ref, Cn);
        false -> nil
    end,
    case (not (al_truthy(C) andalso
        al_truthy(Fb) andalso
        al_truthy(Cb) andalso
        (not (Fn =:= Cn)) andalso
        al_null(al_nth(2, al_nth(1, Ta))) andalso
        al_null(al_nth(2, al_nth(2, Ta))) andalso
        al_truthy(xa_be_leaf_rw_cold_p(Cb)) andalso
        (xa_list_len(xa_be_leaf_rb_insts(Cb)) =:= 3) andalso
        al_truthy(xa_be_leaf_rw_single_entry_p(Ref, Fn, Hn, 1)) andalso
        al_truthy(xa_be_leaf_rw_single_entry_p(Ref, Cn, Hn, 2)) andalso
        al_truthy(xa_be_leaf_rw_all_pure_p(xa_be_leaf_rb_insts(Fb))) andalso
        al_truthy(xa_be_leaf_rw_local_defs_p(Ref, Fb)) andalso
        al_truthy(xa_be_leaf_rw_local_defs_p(Ref, Cb)))) of
        true -> nil;
        false ->
            Cis = xa_be_leaf_rb_insts(Cb),
            Ctm = xa_be_leaf_rb_term(Cb),
            Cta = case (xa_be_leaf_rw_top(Cb) =:= "br") of
                true -> xa_air_term_args(Ctm);
                false -> nil
            end,
            I0 = case al_truthy(Cta) of
                true -> al_nth(0, Cis);
                false -> nil
            end,
            I1 = case al_truthy(I0) of
                true -> al_nth(1, Cis);
                false -> nil
            end,
            I2 = case al_truthy(I0) of
                true -> al_nth(2, Cis);
                false -> nil
            end,
            Rts = case al_truthy(I0) of
                true -> xa_be_leaf_rw_rt_sym(I0);
                false -> ""
            end,
            COk = case al_truthy(I0) of
                true ->
                    case al_truthy(xa_be_x64_leaf_in_p(Rts, ["rt_b_lt", "rt_b_le", "rt_b_gt", "rt_b_ge", "rt_b_num_eq"])) of
                        true ->
                            case (xa_list_len(xa_air_inst_args(I0)) =:= 3) of
                                true ->
                                    case (xa_be_leaf_rw_op(I1) =:= "l.val.bits") of
                                        true ->
                                            case al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I1, 0), xa_be_leaf_rw_d0(I0))) of
                                                true ->
                                                    case (xa_be_leaf_rw_op(I2) =:= "l.ne") of
                                                        true ->
                                                            case ((al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I2, 0), xa_be_leaf_rw_d0(I1))) andalso
                                                                    al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I2, 1), 7))) orelse
                                                                (al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I2, 1), xa_be_leaf_rw_d0(I1))) andalso
                                                                    al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I2, 0), 7)))) of
                                                                true ->
                                                                    xa_be_leaf_rw_var_p(al_car(Cta), xa_be_leaf_rw_d0(I2));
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
            A1 = case al_truthy(COk) of
                true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(I0, 1));
                false -> nil
            end,
            A2 = case al_truthy(COk) of
                true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(I0, 2));
                false -> nil
            end,
            K1 = case al_truthy(A1) of
                true -> xa_be_leaf_rw_r1b_big_sym(Ref, Bigs, A1);
                false -> nil
            end,
            K2 = case al_truthy(A2) of
                true -> xa_be_leaf_rw_r1b_big_sym(Ref, Bigs, A2);
                false -> nil
            end,
            Sw = case al_truthy(K1) of true -> (K2 =:= nil orelse K2 =:= []); false -> nil end,
            Kn = case (al_truthy(K2) andalso (K1 =:= nil orelse K1 =:= [])) of
                true -> A2;
                false -> case al_truthy(Sw) of
                    true -> A1;
                    false -> nil
                end
            end,
            Sym = case (al_truthy(K2) andalso (K1 =:= nil orelse K1 =:= [])) of
                true -> K2;
                false -> case al_truthy(Sw) of
                    true -> K1;
                    false -> nil
                end
            end,
            Xn = case (al_truthy(K2) andalso (K1 =:= nil orelse K1 =:= [])) of
                true -> A1;
                false -> case al_truthy(Sw) of
                    true -> A2;
                    false -> nil
                end
            end,
            Swp = case (al_truthy(Kn) andalso al_truthy(Xn) andalso (xa_be_leaf_rw_ty(Ref, Xn) =:= "val")) of
                true -> xa_be_leaf_rw_r1b_tag_chain(Ref, C, Kn);
                false -> nil
            end,
            case (Swp =:= nil orelse Swp =:= []) of
                true -> nil;
                false ->
                    [
                        case al_truthy(xa_be_leaf_rw_big_cmp_eval(Rts, maps:get(Sym, Bigs, nil), Sw)) of
                            true -> al_nth(1, Cta);
                            false -> al_nth(2, Cta)
                        end,
                        xa_append_fast(Swp, [Kn]),
                        Sym,
                        Xn
                    ]
            end
    end.

%% Immutable module BigInt symbol of `(h.const (data sym))` value vn when `bigs[sym]` is outside 61-bit fixnum range.
xa_be_leaf_rw_r1b_big_sym(Ref, Bigs, Vn) ->
    Hi = xa_be_leaf_rw_dop(Ref, Vn, "h.const"),
    A0 = case (al_truthy(Hi) andalso (xa_be_leaf_rw_dty(Hi) =:= "val")) of
        true -> xa_be_leaf_rw_arg(Hi, 0);
        false -> nil
    end,
    Sym = case ((is_list(A0) andalso A0 =/= []) andalso (al_car(A0) =:= 'imm-data')) of
        true -> al_str(al_nth(1, A0));
        false -> nil
    end,
    Bv = case (al_truthy(Sym) andalso maps:is_key(Sym, Bigs)) of
        true -> maps:get(Sym, Bigs, nil);
        false -> nil
    end,
    case (is_number(Bv) andalso (not is_float(Bv)) andalso (not al_truthy(xa_be_leaf_iv_fix_p(Bv)))) of
        true -> Sym;
        false -> nil
    end.

%% Verify `c = (l.eq (l.and (l.or _ wk | wk) 7) 0)` where `wk = (l.val.bits kn)`: returns dead chain names or nil.
xa_be_leaf_rw_r1b_tag_chain(Ref, C, Kn) ->
    Ci = xa_be_leaf_rw_dop(Ref, C, "l.eq"),
    Tv = case (Ci =:= nil orelse Ci =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ci, 1), 0)) of
            true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ci, 0));
            false -> case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ci, 0), 0)) of
                true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ci, 1));
                false -> nil
            end
        end
    end,
    Ti = xa_be_leaf_rw_dop(Ref, Tv, "l.and"),
    Mv = case (Ti =:= nil orelse Ti =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ti, 1), 7)) of
            true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ti, 0));
            false -> case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ti, 0), 7)) of
                true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ti, 1));
                false -> nil
            end
        end
    end,
    Oi = xa_be_leaf_rw_dop(Ref, Mv, "l.or"),
    Wk = case (al_truthy(Mv) andalso al_truthy(xa_be_leaf_rw_word_of_p(Ref, Mv, Kn))) of
        true -> Mv;
        false -> case (al_truthy(Oi) andalso
            al_truthy(xa_be_leaf_rw_word_of_p(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Oi, 0)), Kn))) of
            true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Oi, 0));
            false -> case (al_truthy(Oi) andalso
                al_truthy(xa_be_leaf_rw_word_of_p(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Oi, 1)), Kn))) of
                true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Oi, 1));
                false -> nil
            end
        end
    end,
    case al_truthy(Wk) of
        true -> [C, Tv, Mv, Wk];
        false -> nil
    end.

%% (R1bt) Constant-BigInt tag-6 non-fixnum branch fold at block hn: any `(br c T F)` where `c` is
%% `(l.eq (l.and (l.or _ wk | wk) 7) 0)` and `wk = (l.val.bits kn)` for an immutable out-of-fixnum module BigInt
%% constant `kn` (`bigs[sym]`) is unconditionally false (tag 6 sets bits 1..2), so `hn` folds to `(jump F)`.
xa_be_leaf_rw_r1bt(Ref, Hn) ->
    Bigs = maps:get("bigs", Ref, nil),
    Hb = case (is_map(Bigs) andalso (al_len(Bigs) > 0)) of
        true -> xa_be_leaf_rw_blk(Ref, Hn);
        false -> nil
    end,
    Ta = case (al_truthy(Hb) andalso (xa_be_leaf_rw_top(Hb) =:= "br")) of
        true -> xa_air_term_args(xa_be_leaf_rb_term(Hb));
        false -> nil
    end,
    C = case al_truthy(Ta) of
        true -> xa_be_leaf_rw_vname(al_car(Ta));
        false -> nil
    end,
    M = case al_truthy(C) of
        true -> xa_be_leaf_rw_r1bt_match(Ref, Bigs, C);
        false -> nil
    end,
    case (M =:= nil orelse M =:= []) of
        true -> fail;
        false ->
            R1 = xa_be_leaf_rw_set_term(Ref, Hn, xa_air_mk_term("jump", [al_nth(2, Ta)], nil, nil)),
            R2 = xa_be_leaf_rw_prune(R1),
            R3 = xa_be_leaf_rw_sweep(R2, al_cdr(M)),
            xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(R3, [r1bt, Hn, al_car(M)]))
    end.

xa_be_leaf_rw_r1bt_match(Ref, Bigs, C) ->
    Ci = xa_be_leaf_rw_dop(Ref, C, "l.eq"),
    Tv = case (Ci =:= nil orelse Ci =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ci, 1), 0)) of
            true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ci, 0));
            false -> case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ci, 0), 0)) of
                true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ci, 1));
                false -> nil
            end
        end
    end,
    Ti = xa_be_leaf_rw_dop(Ref, Tv, "l.and"),
    Mv = case (Ti =:= nil orelse Ti =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ti, 1), 7)) of
            true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ti, 0));
            false -> case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ti, 0), 7)) of
                true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ti, 1));
                false -> nil
            end
        end
    end,
    Oi = xa_be_leaf_rw_dop(Ref, Mv, "l.or"),
    Hit = case (Mv =:= nil orelse Mv =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_rw_r1bt_word(Ref, Bigs, Mv)) of
            true -> al_cons(Mv, xa_be_leaf_rw_r1bt_word(Ref, Bigs, Mv));
            false -> case (al_truthy(Oi) andalso
                al_truthy(xa_be_leaf_rw_r1bt_word(Ref, Bigs, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Oi, 0))))) of
                true -> al_cons(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Oi, 0)), xa_be_leaf_rw_r1bt_word(Ref, Bigs, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Oi, 0))));
                false -> case (al_truthy(Oi) andalso
                    al_truthy(xa_be_leaf_rw_r1bt_word(Ref, Bigs, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Oi, 1))))) of
                    true -> al_cons(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Oi, 1)), xa_be_leaf_rw_r1bt_word(Ref, Bigs, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Oi, 1))));
                    false -> nil
                end
            end
        end
    end,
    case al_truthy(Hit) of
        true -> [al_cdr(al_cdr(Hit)) | [C, Tv, Mv, al_car(Hit), al_car(al_cdr(Hit))]];
        false -> nil
    end.

xa_be_leaf_rw_r1bt_word(Ref, Bigs, W) ->
    Wi = xa_be_leaf_rw_dop(Ref, W, "l.val.bits"),
    Kn = case al_truthy(Wi) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Wi, 0));
        false -> nil
    end,
    Sym = case al_truthy(Kn) of
        true -> xa_be_leaf_rw_r1b_big_sym(Ref, Bigs, Kn);
        false -> nil
    end,
    case al_truthy(Sym) of
        true -> al_cons(Kn, Sym);
        false -> nil
    end.

%% (R2) Invariant I1 sandbox fold at the `br` of block bn: ONLY `(l.tc.load i64 sandbox) == 2 -> false` and
%% `!= 2 -> true` (never `== 0`, `== 3`, or a bare value use), deleting the compare and, when its only use was that
%% compare, the then-dead `l.tc.load`.
xa_be_leaf_rw_r2(Ref, Bn) ->
    B = xa_be_leaf_rw_blk(Ref, Bn),
    Ta = case (al_truthy(B) andalso (xa_be_leaf_rw_top(B) =:= "br")) of
        true -> xa_air_term_args(xa_be_leaf_rb_term(B));
        false -> nil
    end,
    Cn = case al_truthy(Ta) of
        true -> xa_be_leaf_rw_vname(al_car(Ta));
        false -> nil
    end,
    Ci = case al_truthy(Cn) of
        true -> xa_be_leaf_rw_dinst(Ref, Cn);
        false -> nil
    end,
    Cop = case al_truthy(Ci) of
        true -> xa_be_leaf_rw_op(Ci);
        false -> ""
    end,
    Tn = case al_truthy(Ci) of
        true -> xa_be_leaf_rw_sb_operand(Ref, Ci);
        false -> nil
    end,
    case ((Tn =:= nil orelse Tn =:= []) orelse
        (not ((Cop =:= "l.eq") orelse (Cop =:= "l.ne"))) orelse
        (not (xa_be_leaf_rw_nuses(Ref, Cn) =:= 1))) of
        true -> fail;
        false ->
            Keep = case (Cop =:= "l.eq") of
                true -> al_nth(2, Ta);
                false -> al_nth(1, Ta)
            end,
            R1 = xa_be_leaf_rw_set_term(
                Ref,
                Bn,
                xa_air_mk_term("jump", [Keep], xa_air_term_src(xa_be_leaf_rb_term(B)), nil)
            ),
            R2 = xa_be_leaf_rw_del_def(R1, Cn, r2),
            R3 = case (xa_be_leaf_rw_nuses(R2, Tn) =:= 0) of
                true -> xa_be_leaf_rw_del_def(R2, Tn, r2);
                false -> R2
            end,
            xa_be_leaf_rw_dirty(xa_be_leaf_rw_prune(xa_be_leaf_rw_log(R3, [r2, Bn])))
    end.

%% (R2z) Invariant I1 sandbox fold on a zext'd compare `z = (l.zext i64 (l.eq|l.ne (l.tc.load i64 sandbox) 2))`
%% (emitted by `-O2` loop versioning): `== 2 -> 0`, `!= 2 -> 1`, deleting z, the compare, and the then-dead `l.tc.load`.
xa_be_leaf_rw_r2z(Ref, Zn) ->
    Zi = xa_be_leaf_rw_dop(Ref, Zn, "l.zext"),
    Zas = case al_truthy(Zi) of
        true -> xa_air_inst_args(Zi);
        false -> nil
    end,
    Cn = case (al_truthy(Zi) andalso
        (xa_be_leaf_rw_dty(Zi) =:= "i64") andalso
        (xa_list_len(Zas) =:= 2) andalso
        al_pairp(al_car(Zas)) andalso
        (al_car(al_car(Zas)) =:= 'imm-type') andalso
        (al_str(al_nth(1, al_car(Zas))) =:= "i64")) of
        true -> xa_be_leaf_rw_vname(al_nth(1, Zas));
        false -> nil
    end,
    Ci = case al_truthy(Cn) of
        true -> xa_be_leaf_rw_dinst(Ref, Cn);
        false -> nil
    end,
    Cop = case al_truthy(Ci) of
        true -> xa_be_leaf_rw_op(Ci);
        false -> ""
    end,
    Tn = case al_truthy(Ci) of
        true -> xa_be_leaf_rw_sb_operand(Ref, Ci);
        false -> nil
    end,
    case ((Tn =:= nil orelse Tn =:= []) orelse
        (not ((Cop =:= "l.eq") orelse (Cop =:= "l.ne"))) orelse
        (not (xa_be_leaf_rw_nuses(Ref, Cn) =:= 1))) of
        true -> fail;
        false ->
            Imm = [
                'imm-i',
                case (Cop =:= "l.eq") of
                    true -> 0;
                    false -> 1
                end
            ],
            R1 = xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(Ref, Zn, Imm), Zn, r2),
            R2 = xa_be_leaf_rw_del_def(R1, Cn, r2),
            R3 = case (xa_be_leaf_rw_nuses(R2, Tn) =:= 0) of
                true -> xa_be_leaf_rw_del_def(R2, Tn, r2);
                false -> R2
            end,
            xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(R3, [r2z, Zn]))
    end.

%% Name of the `(l.tc.load (type i64) (sym sandbox))` operand of compare ci against the immediate 2, else nil.
xa_be_leaf_rw_sb_operand(Ref, Ci) ->
    As = xa_air_inst_args(Ci),
    A = case (is_list(As) andalso As =/= []) of
        true -> al_car(As);
        false -> nil
    end,
    B = case ((is_list(As) andalso As =/= []) andalso al_pairp(al_cdr(As))) of
        true -> al_nth(1, As);
        false -> nil
    end,
    Vn = case (al_truthy(xa_be_leaf_rw_vname(A)) andalso (B =:= ['imm-i', 2])) of
        true -> xa_be_leaf_rw_vname(A);
        false -> case (al_truthy(xa_be_leaf_rw_vname(B)) andalso (A =:= ['imm-i', 2])) of
            true -> xa_be_leaf_rw_vname(B);
            false -> nil
        end
    end,
    Ti = case al_truthy(Vn) of
        true -> xa_be_leaf_rw_dinst(Ref, Vn);
        false -> nil
    end,
    case (al_truthy(Ti) andalso
        (xa_be_leaf_rw_op(Ti) =:= "l.tc.load") andalso
        al_truthy(xa_be_leaf_rw_sb_load_p(Ti))) of
        true -> Vn;
        false -> nil
    end.

xa_be_leaf_rw_sb_load_p(Ti) ->
    As = xa_air_inst_args(Ti),
    ((xa_be_leaf_rw_dty(Ti) =:= "i64") andalso
        (xa_list_len(As) =:= 2) andalso
        al_pairp(al_car(As)) andalso
        (al_car(al_car(As)) =:= 'imm-type') andalso
        (al_str(al_nth(1, al_car(As))) =:= "i64") andalso
        al_pairp(al_nth(1, As)) andalso
        (al_car(al_nth(1, As)) =:= 'imm-sym') andalso
        (al_str(al_nth(1, al_nth(1, As))) =:= "sandbox")).

%% Positive purity whitelist (Sol R1 A2): the ONLY opcodes R10 and the transaction sweeps may delete once dead, and the
%% only ones the Section 3.4 (b) effect trace omits. An opcode is pure only when it is listed here AND the AIR operation
%% table (`xa-air-op-info`) gives it a zero effect mask, so an opcode whose AIR semantics allocate, read, write, trap,
%% divide or synchronize (`l.xadd`, `l.cas`, `l.alloc.fill`, `l.sys`, `l.fence`, ...) and every unknown or future opcode
%% is effectful. FP ops (status flags), `l.cvt.*` and `l.bitcast` stay effectful by design although their mask is 0.
xa_be_leaf_rw_pure_op_p(Op) ->
    case al_truthy(xa_be_x64_leaf_in_p(
        Op,
        [
            "h.const",
            "h.refine",
            "l.val.bits",
            "l.fix.word",
            "l.tag",
            "l.add",
            "l.sub",
            "l.mul",
            "l.and",
            "l.or",
            "l.xor",
            "l.not",
            "l.neg",
            "l.shl",
            "l.shr",
            "l.sar",
            "l.rotr32",
            "l.bswap",
            "l.clz",
            "l.ctz",
            "l.popcnt",
            "l.umulh",
            "l.mulh",
            "l.add.c",
            "l.sub.c",
            "l.add.ovf",
            "l.sub.ovf",
            "l.mul.ovf",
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
            "l.sext",
            "l.zext",
            "l.trunc",
            "l.select",
            "l.i64.to.ptr"
        ]
    )) of
        true ->
            begin
                Oi = xa_air_op_info(Op),
                ((is_list(Oi) andalso Oi =/= []) andalso (al_nth(4, Oi) =:= 0))
            end;
        false -> nil
    end.

%% Conservative effect classifier of the independent replay effect accounting (Section 3.4 (b)): every opcode outside
%% the purity whitelist is traced (allocation, memory, TC, calls, divisions, FP, atomics, syscalls, unknown ops).
xa_be_leaf_rw_effect_op_p(Op) ->
    (not al_truthy(xa_be_leaf_rw_pure_op_p(Op))).

%% True when ins is a pure instruction R10 may delete once dead (never an effect-traced op or a trap).
xa_be_leaf_rw_pure_p(Ins) ->
    xa_be_leaf_rw_pure_op_p(xa_be_leaf_rw_op(Ins)).

%% (R10) Delete the pure instruction defining nm when none of its destinations has a remaining use (O(1) `defm`/`uc`
%% lookup plus O(I) instruction-list prefix rebuild via `del-def`). Preserves live values, CFG edges, and dominance
%% (`an` stays valid); cached `tch` stays a conservative over-approximation (deleting a dead pure non-PRE `h.const` can
%% leave a stale positive bit that only declines a subsequent R8 until round reset/invalidation, never falsely allows one).
xa_be_leaf_rw_r10(Ref, Nm) ->
    Ins = xa_be_leaf_rw_dinst(Ref, Nm),
    case ((Ins =:= nil orelse Ins =:= []) orelse
        (not al_truthy(xa_be_leaf_rw_pure_p(Ins))) orelse
        (not al_truthy(xa_be_leaf_rw_all_dead_p(Ref, xa_be_x64_leaf_names(xa_air_inst_dsts(Ins), nil))))) of
        true -> fail;
        false -> xa_be_leaf_rw_del_def(Ref, Nm, r10)
    end.

xa_be_leaf_rw_all_dead_p(Ref, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> true;
        false -> case (xa_be_leaf_rw_nuses(Ref, al_car(Ns)) =:= 0) of
            true -> xa_be_leaf_rw_all_dead_p(Ref, al_cdr(Ns));
            false -> nil
        end
    end.

%% (R10p) Prune unused parameter j of non-entry block bn together with the matching argument of EVERY incoming CFG
%% reference, touching only predecessor blocks in `preds[bn]` (work scales with target parameter width plus the total
%% inspected predecessor terminator and operand size, including multi-arm switches, not the whole CFG). Preserves
%% live values, CFG edges, dominance, and conservative `an`/`tch`.
%% (R10s) Substitute and remove all block parameters of non-entry block `bn` when it has exactly one incoming edge
%% `(pbn slot args)` with `pbn != bn` (so `pbn` strictly dominates `bn` and every `args[j]` dominates all uses of `ps[j]`).
xa_be_leaf_rw_r10s(Ref, Bn) ->
    B = xa_be_leaf_rw_blk(Ref, Bn),
    Ps = case al_truthy(B) of
        true -> xa_be_leaf_rb_params(B);
        false -> nil
    end,
    Rs = case (al_truthy(Ps) andalso (not (Bn =:= al_car(maps:get("order", Ref, nil))))) of
        true -> xa_be_leaf_rw_refs_to(Ref, Bn);
        false -> nil
    end,
    case (not ((is_list(Rs) andalso Rs =/= []) andalso
        al_null(al_cdr(Rs)) andalso
        (not (al_nth(0, al_car(Rs)) =:= Bn)) andalso
        (xa_list_len(al_nth(2, al_car(Rs))) =:= xa_list_len(Ps)))) of
        true -> fail;
        false ->
            Pbn = al_nth(0, al_car(Rs)),
            As = al_nth(2, al_car(Rs)),
            R1 = xa_be_leaf_rw_r10s_subst(Ref, Ps, As),
            R2 = xa_be_leaf_rw_r10s_drop(R1, Pbn, Bn, al_wrap((xa_list_len(Ps) - 1))),
            xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(R2, [r10s, Bn]))
    end.

xa_be_leaf_rw_r10s_subst(Ref, Ps, As) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (As =:= nil orelse As =:= [])) of
        true -> Ref;
        false ->
            xa_be_leaf_rw_r10s_subst(
                xa_be_leaf_rw_subst(Ref, xa_air_v_param_name(al_car(Ps)), al_car(As)),
                al_cdr(Ps),
                al_cdr(As)
            )
    end.

xa_be_leaf_rw_r10s_drop(Ref, Pbn, Bn, J) ->
    case (J < 0) of
        true -> Ref;
        false ->
            B = xa_be_leaf_rw_blk(Ref, Bn),
            xa_be_leaf_rw_r10s_drop(
                xa_be_leaf_rw_drop_arg_refs(
                    xa_be_leaf_rw_put_blk(
                        Ref,
                        xa_be_leaf_rb_mk(
                            Bn,
                            xa_be_leaf_rw_drop_nth(xa_be_leaf_rb_params(B), J),
                            xa_be_leaf_rb_insts(B),
                            xa_be_leaf_rb_term(B),
                            xa_be_leaf_rb_attrs(B)
                        )
                    ),
                    [Pbn],
                    Bn,
                    J
                ),
                Pbn,
                Bn,
                al_wrap((J - 1))
            )
    end.

xa_be_leaf_rw_r10p(Ref, Bn, J) ->
    B = xa_be_leaf_rw_blk(Ref, Bn),
    Ps = case al_truthy(B) of
        true -> xa_be_leaf_rb_params(B);
        false -> nil
    end,
    Pn = case (al_truthy(Ps) andalso (J < xa_list_len(Ps))) of
        true -> xa_air_v_param_name(al_nth(J, Ps));
        false -> nil
    end,
    case ((Pn =:= nil orelse Pn =:= []) orelse
        (Bn =:= al_car(maps:get("order", Ref, nil))) orelse
        (not (xa_be_leaf_rw_nuses(Ref, Pn) =:= 0))) of
        true -> fail;
        false ->
            Pr = maps:get("preds", Ref, nil),
            Pns = case maps:is_key(Bn, Pr) of
                true -> maps:keys(maps:get(Bn, Pr, nil));
                false -> nil
            end,
            xa_be_leaf_rw_log(
                xa_be_leaf_rw_drop_arg_refs(
                    xa_be_leaf_rw_put_blk(
                        Ref,
                        xa_be_leaf_rb_mk(
                            Bn,
                            xa_be_leaf_rw_drop_nth(Ps, J),
                            xa_be_leaf_rb_insts(B),
                            xa_be_leaf_rb_term(B),
                            xa_be_leaf_rb_attrs(B)
                        )
                    ),
                    Pns,
                    Bn,
                    J
                ),
                [r10p, Bn, Pn]
            )
    end.

xa_be_leaf_rw_drop_nth(Xs, J) ->
    xa_be_leaf_rw_drop_nth_acc(Xs, J, nil).

xa_be_leaf_rw_drop_nth_acc(Xs, J, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (J =:= 0) of
            true -> xa_rev_prepend(Acc, al_cdr(Xs));
            false -> xa_be_leaf_rw_drop_nth_acc(al_cdr(Xs), al_wrap((J - 1)), al_cons(al_car(Xs), Acc))
        end
    end.

xa_be_leaf_rw_drop_arg_refs(Ref, Names, Bn, J) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Ref;
        false ->
            Tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(Ref, al_car(Names))),
            xa_be_leaf_rw_drop_arg_refs(
                xa_be_leaf_rw_set_term(
                    Ref,
                    al_car(Names),
                    xa_air_mk_term(
                        xa_air_term_op(Tm),
                        xa_be_leaf_rw_drop_arg_ops(xa_air_term_args(Tm), Bn, J),
                        xa_air_term_src(Tm),
                        xa_air_term_attrs(Tm)
                    )
                ),
                al_cdr(Names),
                Bn,
                J
            )
    end.

xa_be_leaf_rw_drop_arg_ops(Os, Bn, J) ->
    xa_be_leaf_rw_drop_arg_acc(Os, Bn, J, nil).

xa_be_leaf_rw_drop_arg_acc(Os, Bn, J, Acc) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Os)) andalso
            (al_car(al_car(Os)) =:= 'blk-ref') andalso
            (al_nth(1, al_car(Os)) =:= Bn)) of
            true -> xa_be_leaf_rw_drop_arg_acc(
                al_cdr(Os),
                Bn,
                J,
                al_cons(['blk-ref', Bn, xa_be_leaf_rw_drop_nth(al_nth(2, al_car(Os)), J)], Acc)
            );
            false -> case (al_pairp(al_car(Os)) andalso
                (al_car(al_car(Os)) =:= 'sw-arm') andalso
                al_pairp(al_nth(2, al_car(Os))) andalso
                (al_nth(1, al_nth(2, al_car(Os))) =:= Bn)) of
                true -> xa_be_leaf_rw_drop_arg_acc(
                    al_cdr(Os),
                    Bn,
                    J,
                    al_cons([
                        'sw-arm',
                        al_nth(1, al_car(Os)),
                        ['blk-ref', Bn, xa_be_leaf_rw_drop_nth(al_nth(2, al_nth(2, al_car(Os))), J)]
                    ], Acc)
                );
                false -> xa_be_leaf_rw_drop_arg_acc(al_cdr(Os), Bn, J, al_cons(al_car(Os), Acc))
            end
        end
    end.

%% (R10m) Merge non-cold single-predecessor jump successor `tgt` into non-cold block `pn` when `pn` ends in
%% `(jump tgt args)` (all block-arg values are `var`s so R6/R9 operand forms stay intact, `tgt != pn`, `tgt != entry`,
%% `tgt` is non-cold and not a `trap` block, and `tgt`'s sole incoming CFG reference is `pn` slot 0). Eliminates
%% trivial straight-line jump chains left behind by folded fixnum/FFI/sandbox guards before the post-unbox block cap.
xa_be_leaf_rw_r10m(Ref, Pn) ->
    Pb = xa_be_leaf_rw_blk(Ref, Pn),
    Ta = case (al_truthy(Pb) andalso
        (not al_truthy(xa_be_leaf_rw_cold_p(Pb))) andalso
        (xa_be_leaf_rw_top(Pb) =:= "jump")) of
        true -> xa_air_term_args(xa_be_leaf_rb_term(Pb));
        false -> nil
    end,
    Bref = case ((is_list(Ta) andalso Ta =/= []) andalso
        al_pairp(al_car(Ta)) andalso
        (al_car(al_car(Ta)) =:= 'blk-ref')) of
        true -> al_car(Ta);
        false -> nil
    end,
    Tgt = case al_truthy(Bref) of
        true -> al_nth(1, Bref);
        false -> nil
    end,
    Jargs = case al_truthy(Bref) of
        true -> al_nth(2, Bref);
        false -> nil
    end,
    Tb = case (al_truthy(Tgt) andalso
        (not (Tgt =:= Pn)) andalso
        (not (Tgt =:= al_car(maps:get("order", Ref, nil))))) of
        true -> xa_be_leaf_rw_blk(Ref, Tgt);
        false -> nil
    end,
    Rs = case al_truthy(Tb) of
        true -> xa_be_leaf_rw_refs_to(Ref, Tgt);
        false -> nil
    end,
    Tps = case al_truthy(Tb) of
        true -> xa_be_leaf_rb_params(Tb);
        false -> nil
    end,
    Cv = maps:get("conv", Ref, nil),
    case (not (al_truthy(Tb) andalso
        (not al_truthy(xa_be_leaf_rw_cold_p(Tb))) andalso
        (not (xa_be_leaf_rw_top(Tb) =:= "trap")) andalso
        (not (is_map(Cv) andalso (maps:is_key(Pn, Cv) orelse maps:is_key(Tgt, Cv)))) andalso
        (is_list(Rs) andalso Rs =/= []) andalso
        al_null(al_cdr(Rs)) andalso
        (al_nth(0, al_car(Rs)) =:= Pn) andalso
        (al_nth(1, al_car(Rs)) =:= 0) andalso
        (xa_list_len(Tps) =:= xa_list_len(Jargs)) andalso
        al_truthy(xa_be_leaf_rw_all_vars_p(Jargs)) andalso
        (not al_truthy(xa_be_leaf_rw_names_any_p(Jargs, xa_be_x64_leaf_names(Tps, nil)))))) of
        true -> fail;
        false ->
            R1 = xa_be_leaf_rw_r10m_subst(Ref, Tps, Jargs),
            case (R1 =:= fail) of
                true -> fail;
                false ->
                    Pb1 = xa_be_leaf_rw_blk(R1, Pn),
                    Tb1 = xa_be_leaf_rw_blk(R1, Tgt),
                    Mb = xa_be_leaf_rb_mk(
                        Pn,
                        xa_be_leaf_rb_params(Pb1),
                        xa_append_fast(xa_be_leaf_rb_insts(Pb1), xa_be_leaf_rb_insts(Tb1)),
                        xa_be_leaf_rb_term(Tb1),
                        xa_be_leaf_rb_attrs(Pb1)
                    ),
                    R2 = al_put(xa_be_leaf_rw_put_blk(xa_be_leaf_rw_del_blk(R1, Tgt), Mb), "order", xa_be_leaf_rw_list_rm(maps:get("order", R1, nil), Tgt)),
                    xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(R2, [r10m, Pn, Tgt]))
            end
    end.

%% True when every operand in os is a `(var nm)`.
xa_be_leaf_rw_all_vars_p(Os) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_rw_vname(al_car(Os))) of
            true -> xa_be_leaf_rw_all_vars_p(al_cdr(Os));
            false -> nil
        end
    end.

%% Substitute merged block parameters `tps` with their single-edge `var` arguments `jargs`, propagating `vb`/`rp`.
xa_be_leaf_rw_r10m_subst(Ref, Tps, Jargs) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> Ref;
        false ->
            Pnm = al_car(al_car(Tps)),
            Anm = xa_be_leaf_rw_vname(al_car(Jargs)),
            Rp = maps:get("rp", Ref, nil),
            Vb = case al_null(maps:get("vb", Ref, nil)) of
                true -> #{};
                false -> maps:get("vb", Ref, nil)
            end,
            Prp = case (al_truthy(Rp) andalso maps:is_key(Pnm, Rp)) of
                true -> maps:get(Pnm, Rp, nil);
                false -> nil
            end,
            Arp = case (al_truthy(Rp) andalso maps:is_key(Anm, Rp)) of
                true -> maps:get(Anm, Rp, nil);
                false -> nil
            end,
            case (al_truthy(Prp) andalso al_truthy(Arp) andalso (not (Prp =:= Arp))) of
                true -> fail;
                false ->
                    R1 = xa_be_leaf_rw_subst(Ref, Pnm, al_car(Jargs)),
                    R2 = case (al_truthy(Prp) andalso (Arp =:= nil orelse Arp =:= [])) of
                        true -> al_put(R1, "rp", al_put(maps:get("rp", R1, nil), Anm, Prp));
                        false -> R1
                    end,
                    R3 = case maps:is_key(Pnm, Vb) of
                        true -> al_put(R2, "vb", al_put(Vb, Anm, true));
                        false -> R2
                    end,
                    xa_be_leaf_rw_r10m_subst(R3, al_cdr(Tps), al_cdr(Jargs))
            end
    end.

%% R8 footprint (Theorem 2 dead cold-boxing, Sol R1 A3, Sol R2-M1; Sections 3.4-3.5), checked over the WHOLE block:
%% only PRE_OPS instructions and dead boxing (a fresh `l.alloc`, an `l.store` whose DESTINATION operand is such a box and
%% whose type, offset and value operands name no box, an `l.tag` of a box) precede the single slow `call.rt`, which MUST
%% be the block's LAST instruction, immediately before its `ret` / `jump` / `br` / `trap` terminator: no instruction,
%% not even a pure one, follows the call. A block without a call must end in `trap`. Every box and tagged box stays
%% private: read only by instructions of the block (its stores as their destination, its tag, the terminal call), never
%% by a terminator or another block. Returns t or nil.
xa_be_leaf_rw_r8_body_ok_p(Ref, B) ->
    R = xa_be_leaf_rw_r8_scan(xa_be_leaf_rb_insts(B), nil, nil, nil),
    case (not (R =:= fail)) of
        true ->
            case al_truthy(case al_truthy(al_nth(0, R)) of
                true -> xa_be_x64_leaf_in_p(xa_be_leaf_rw_top(B), ["ret", "jump", "br", "trap"]);
                false -> (xa_be_leaf_rw_top(B) =:= "trap")
            end) of
                true ->
                    xa_be_leaf_rw_r8_private_p(Ref, xa_be_leaf_rb_name(B), xa_append_fast(al_nth(1, R), al_nth(2, R)));
                false -> nil
            end;
        false -> nil
    end.

%% Scan state `(call-p boxes tags)` after instructions is, or 'fail (a second call, or any instruction after the call).
xa_be_leaf_rw_r8_scan(Is, CallP, Boxes, Tags) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> [CallP, Boxes, Tags];
        false ->
            I = al_car(Is),
            Op = xa_be_leaf_rw_op(I),
            As = xa_air_inst_args(I),
            Bt = xa_append_fast(Boxes, Tags),
            case al_truthy(CallP) of
                true -> fail;
                false -> case (Op =:= "call.rt") of
                    true -> xa_be_leaf_rw_r8_scan(al_cdr(Is), true, Boxes, Tags);
                    false -> case al_truthy(xa_be_leaf_rw_pre_inst_p(I)) of
                        true -> case al_truthy(xa_be_leaf_rw_names_any_p(As, Bt)) of
                            true -> fail;
                            false -> xa_be_leaf_rw_r8_scan(al_cdr(Is), nil, Boxes, Tags)
                        end;
                        false -> case ((Op =:= "l.alloc") andalso
                            (not al_truthy(xa_be_leaf_rw_names_any_p(As, Bt))) andalso
                            al_truthy(xa_be_leaf_rw_d0(I))) of
                            true -> xa_be_leaf_rw_r8_scan(al_cdr(Is), nil, al_cons(xa_be_leaf_rw_d0(I), Boxes), Tags);
                            false -> case ((Op =:= "l.store") andalso
                                (xa_list_len(As) =:= 4) andalso
                                al_truthy(xa_be_leaf_rw_vname(al_nth(1, As))) andalso
                                al_truthy(member(xa_be_leaf_rw_vname(al_nth(1, As)), Boxes)) andalso
                                (not al_truthy(xa_be_leaf_rw_names_any_p([al_nth(0, As), al_nth(2, As), al_nth(3, As)], Bt)))) of
                                true -> xa_be_leaf_rw_r8_scan(al_cdr(Is), nil, Boxes, Tags);
                                false -> case ((Op =:= "l.tag") andalso
                                    (xa_list_len(As) =:= 2) andalso
                                    al_truthy(xa_be_leaf_rw_vname(al_car(As))) andalso
                                    al_truthy(member(xa_be_leaf_rw_vname(al_car(As)), Boxes)) andalso
                                    (not al_truthy(xa_be_leaf_rw_names_any_p(al_cdr(As), Bt))) andalso
                                    al_truthy(xa_be_leaf_rw_d0(I))) of
                                    true -> xa_be_leaf_rw_r8_scan(al_cdr(Is), nil, Boxes, al_cons(xa_be_leaf_rw_d0(I), Tags));
                                    false -> fail
                                end
                            end
                        end
                    end
                end
            end
    end.

%% True when some operand of os reads a name of ns.
xa_be_leaf_rw_names_any_p(Os, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> nil;
        false -> case (xa_be_leaf_rw_count_ops(Os, al_car(Ns), 0) > 0) of
            true -> true;
            false -> xa_be_leaf_rw_names_any_p(Os, al_cdr(Ns))
        end
    end.

%% True when every read of every name of ns is an instruction of block bn (no terminator, no other block).
xa_be_leaf_rw_r8_private_p(Ref, Bn, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_rw_r8_sites_in_p(xa_be_leaf_rw_sites(Ref, al_car(Ns)), Bn)) of
            true -> xa_be_leaf_rw_r8_private_p(Ref, Bn, al_cdr(Ns));
            false -> nil
        end
    end.

xa_be_leaf_rw_r8_sites_in_p(Ss, Bn) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false -> case ((al_nth(0, al_car(Ss)) =:= Bn) andalso (al_nth(1, al_car(Ss)) =:= inst)) of
            true -> xa_be_leaf_rw_r8_sites_in_p(al_cdr(Ss), Bn);
            false -> nil
        end
    end.

%% (R8) Rewrite the reachable `("cold")` or trap block bn with `touched-effect[bn] == false` (strictly inside PRE)
%% from its entry to the single terminator `(trap "leaf_bail")`, dropping dead boxing (pruning unreachable blocks via
%% a CFG walk on success). Checks body shape FIRST before computing/reading conservative cached `tch`. Within a round,
%% keeps `an` and over-approximating `tch`, marking `"tch-stale"` when `bn` had outgoing edges so any later `R8` in the
%% same round hitting a positive `tch` entry refreshes `tch` once (reusing cached `an`, zero extra `iv-analyze`).
xa_be_leaf_rw_r8(Ref, Bn) ->
    B = xa_be_leaf_rw_blk(Ref, Bn),
    case ((B =:= nil orelse B =:= []) orelse
        al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(B))) orelse
        (not (al_truthy(xa_be_leaf_rw_cold_p(B)) orelse (xa_be_leaf_rw_top(B) =:= "trap"))) orelse
        (not al_truthy(xa_be_leaf_rw_r8_body_ok_p(Ref, B)))) of
        true -> fail;
        false ->
            Rt0 = xa_be_leaf_rw_touched_res(Ref),
            Rt = case (maps:is_key(Bn, al_cdr(Rt0)) andalso al_truthy(maps:get("tch-stale", al_car(Rt0), nil))) of
                true -> xa_be_leaf_rw_touched_res(al_put(al_put(al_car(Rt0), "tch", nil), "tch-stale", nil));
                false -> Rt0
            end,
            Ref1 = al_car(Rt),
            Tch = al_cdr(Rt),
            case maps:is_key(Bn, Tch) of
                true -> fail;
                false ->
                    HadOut = al_pairp(xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(B))),
                    R2 = xa_be_leaf_rw_prune(
                        xa_be_leaf_rw_log(
                            xa_be_leaf_rw_put_blk(
                                Ref1,
                                xa_be_leaf_rb_mk(
                                    Bn,
                                    xa_be_leaf_rb_params(B),
                                    nil,
                                    xa_be_leaf_rw_bail_term(),
                                    xa_be_leaf_rb_attrs(B)
                                )
                            ),
                            [r8, Bn]
                        )
                    ),
                    case al_truthy(HadOut) of
                        true -> al_put(R2, "tch-stale", true);
                        false -> R2
                    end
            end
    end.

%% True when ref has at least one reachable block ending in `ret`.
xa_be_leaf_rw_has_ret_p(Ref) ->
    xa_be_leaf_rw_has_ret_ns(Ref, maps:get("order", Ref, nil)).

xa_be_leaf_rw_has_ret_ns(Ref, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> nil;
        false -> case (xa_be_leaf_rw_top(xa_be_leaf_rw_blk(Ref, al_car(Ns))) =:= "ret") of
            true -> true;
            false -> xa_be_leaf_rw_has_ret_ns(Ref, al_cdr(Ns))
        end
    end.

%% True when block b contains at least one instruction not admitted by `xa-be-leaf-ub-inst-ok-p` or ends in a non-bail trap.
xa_be_leaf_rw_has_irred_p(Ref, B) ->
    case ((xa_be_leaf_rw_top(B) =:= "trap") andalso
        (not al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(B))))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_be_leaf_rw_any_irred_is(Ref, xa_be_leaf_rb_insts(B))
    end.

xa_be_leaf_rw_any_irred_is(Ref, Is) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            I = al_car(Is),
            A0 = case (xa_be_leaf_rw_op(I) =:= "h.const") of
                true -> xa_be_leaf_rw_arg(I, 0);
                false -> nil
            end,
            ((not al_truthy(xa_be_leaf_ub_inst_ok_p(Ref, I))) andalso
                (not ((is_list(A0) andalso A0 =/= []) andalso
                    ((al_car(A0) =:= 'imm-nil') orelse (al_car(A0) =:= 'imm-t')))))
        end) of
            true -> true;
            false -> xa_be_leaf_rw_any_irred_is(Ref, al_cdr(Is))
        end
    end.

%% (R8nc) Late Theorem-2 bailout of a non-entry (possibly non-cold) block bn strictly inside PRE (`touched-effect[bn] == false`):
%% replaces the whole block from its entry by `(trap "leaf_bail")` (zero instructions of bn execute before bailout), prunes
%% unreachable blocks, and requires at least one `ret` block to remain reachable so no degenerate all-bailout leaf is ever emitted.
xa_be_leaf_rw_r8nc(Ref, Bn) ->
    Ord = maps:get("order", Ref, nil),
    B = case ((is_list(Ord) andalso Ord =/= []) andalso (not (Bn =:= al_car(Ord)))) of
        true -> xa_be_leaf_rw_blk(Ref, Bn);
        false -> nil
    end,
    case ((B =:= nil orelse B =:= []) orelse al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(B)))) of
        true -> fail;
        false ->
            Rt0 = xa_be_leaf_rw_touched_res(Ref),
            Rt = case (maps:is_key(Bn, al_cdr(Rt0)) andalso al_truthy(maps:get("tch-stale", al_car(Rt0), nil))) of
                true -> xa_be_leaf_rw_touched_res(al_put(al_put(al_car(Rt0), "tch", nil), "tch-stale", nil));
                false -> Rt0
            end,
            Ref1 = al_car(Rt),
            Tch = al_cdr(Rt),
            case maps:is_key(Bn, Tch) of
                true -> fail;
                false ->
                    HadOut = al_pairp(xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(B))),
                    R2 = xa_be_leaf_rw_prune(
                        xa_be_leaf_rw_log(
                            xa_be_leaf_rw_put_blk(
                                Ref1,
                                xa_be_leaf_rb_mk(
                                    Bn,
                                    xa_be_leaf_rb_params(B),
                                    nil,
                                    xa_be_leaf_rw_bail_term(),
                                    xa_be_leaf_rb_attrs(B)
                                )
                            ),
                            [r8, Bn]
                        )
                    ),
                    case (not al_truthy(xa_be_leaf_rw_has_ret_p(R2))) of
                        true -> fail;
                        false -> case al_truthy(HadOut) of
                            true -> al_put(R2, "tch-stale", true);
                            false -> R2
                        end
                    end
            end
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

