% [Alien pure view (erlang) | 116 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_leaf_rb_mk/5, xa_be_leaf_rb_name/1, xa_be_leaf_rb_params/1, xa_be_leaf_rb_insts/1, xa_be_leaf_rb_term/1, xa_be_leaf_rb_attrs/1, xa_be_leaf_rw_insts_list/4, xa_be_leaf_rw_blks_of/5, xa_be_leaf_rw_of_fn/3, xa_be_leaf_rw_init_tags/3, xa_be_leaf_rw_to_fn/1, xa_be_leaf_rw_mk_blks/4, xa_be_leaf_rw_blk/2, xa_be_leaf_rw_put_blk/2, xa_be_leaf_rw_dirty/1, xa_be_leaf_rw_log/2, xa_be_leaf_rw_an/1, xa_be_leaf_rw_seeds/3, xa_be_leaf_rw_var_p/2, xa_be_leaf_rw_vname/1, xa_be_leaf_rw_count_ops/3, xa_be_leaf_rw_nuses/2, xa_be_leaf_rw_nuses_blks/4, xa_be_leaf_rw_nuses_insts/3, xa_be_leaf_rw_sites/2, xa_be_leaf_rw_sites_blks/4, xa_be_leaf_rw_sites_insts/4, xa_be_leaf_rw_def/2, xa_be_leaf_rw_def_blks/3, xa_be_leaf_rw_def_insts/2, xa_be_leaf_rw_dinst/2, xa_be_leaf_rw_op/1, xa_be_leaf_rw_d0/1, xa_be_leaf_rw_dty/1, xa_be_leaf_rw_subst_ops/3, xa_be_leaf_rw_subst_ops_acc/4, xa_be_leaf_rw_subst_flat/4, xa_be_leaf_rw_subst_inst/3, xa_be_leaf_rw_subst_inst1/3, xa_be_leaf_rw_subst_term/3, xa_be_leaf_rw_subst_term1/3, xa_be_leaf_rw_subst/3, xa_be_leaf_rw_subst_blks/4, xa_be_leaf_rw_subst_is/4, xa_be_leaf_rw_del_def/3, xa_be_leaf_rw_rm_inst/3, xa_be_leaf_rw_repl_inst/4, xa_be_leaf_rw_repl_is/4, xa_be_leaf_rw_repl_inst_many/4, xa_be_leaf_rw_repl_is_many/4, xa_be_leaf_rw_set_term/3, xa_be_leaf_rw_refs_to/2, xa_be_leaf_rw_refs_to_blks/4, xa_be_leaf_rw_refs_match/4, xa_be_leaf_rw_cold_p/1, xa_be_leaf_rw_top/1, xa_be_leaf_rw_fresh/2, xa_be_leaf_rw_retarget/4, xa_be_leaf_rw_rename_bref/2, xa_be_leaf_rw_retarget_sw/4, xa_be_leaf_rw_retarget_sw_acc/5, xa_be_leaf_rw_prune/1, xa_be_leaf_rw_reach/3, xa_be_leaf_rw_ref_names/2, xa_be_leaf_rw_unseen/3, xa_be_leaf_rw_rm_blks/2, xa_be_leaf_rw_list_rm/2, xa_be_leaf_rw_list_rm_acc/3, xa_be_leaf_rw_map_rm/2, xa_be_leaf_rw_map_rm_ks/4, xa_be_leaf_rw_pre_op_p/1, xa_be_leaf_rw_pre_inst_p/1, xa_be_leaf_rw_nonpre_blk_p/1, xa_be_leaf_rw_any_nonpre_p/1, xa_be_leaf_rw_touched/1, xa_be_leaf_rw_touched_fix/3, xa_be_leaf_rw_touched_pass/4, xa_be_leaf_rw_mark_succs/2, xa_be_leaf_rw_bail_term_p/1, xa_be_leaf_rw_bail_term/0, xa_be_leaf_rw_rename_blk/2, xa_be_leaf_rw_blk_dsts/2, xa_be_leaf_rw_rename_ps/2, xa_be_leaf_rw_rename_ps_acc/3, xa_be_leaf_rw_rename_is/2, xa_be_leaf_rw_rename_is_acc/3, xa_be_leaf_rw_rename_uses/3, xa_be_leaf_rw_local_defs_p/2, xa_be_leaf_rw_local_names_p/3, xa_be_leaf_rw_sites_all_in_p/2, xa_be_leaf_rw_r0/2, xa_be_leaf_rw_r0_copies/5, xa_be_leaf_rw_splice/3, xa_be_leaf_rw_splice_acc/4, xa_be_leaf_rw_r1/2, xa_be_leaf_rw_r2/2, xa_be_leaf_rw_r2z/2, xa_be_leaf_rw_sb_operand/2, xa_be_leaf_rw_sb_load_p/1, xa_be_leaf_rw_pure_op_p/1, xa_be_leaf_rw_effect_op_p/1, xa_be_leaf_rw_pure_p/1, xa_be_leaf_rw_r10/2, xa_be_leaf_rw_all_dead_p/2, xa_be_leaf_rw_r10p/3, xa_be_leaf_rw_drop_nth/2, xa_be_leaf_rw_drop_nth_acc/3, xa_be_leaf_rw_drop_arg_refs/4, xa_be_leaf_rw_drop_arg_ops/3, xa_be_leaf_rw_drop_arg_acc/4, xa_be_leaf_rw_r8_body_ok_p/2, xa_be_leaf_rw_r8_scan/4, xa_be_leaf_rw_names_any_p/2, xa_be_leaf_rw_r8_private_p/3, xa_be_leaf_rw_r8_sites_in_p/2, xa_be_leaf_rw_r8/2]).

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

%% Initial replay state `ref := fn-pre` for C parameters cps (FFI descriptors) and C return type cret.
xa_be_leaf_rw_of_fn(Fn, Cps, Cret) ->
    Blks = xa_air_fn_blocks(Fn),
    Ob = xa_be_leaf_rw_blks_of(Blks, 0, xa_air_v_nblks(Blks), nil, #{}),
    xa_be_leaf_iv_puts(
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
            "log",
            nil,
            "an",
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
    ).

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

%% Replace (or add) block record b.
xa_be_leaf_rw_put_blk(Ref, B) ->
    al_put(Ref, "blk", al_put(maps:get("blk", Ref, nil), xa_be_leaf_rb_name(B), B)).

%% Mark ref dirty (its cached analysis must be recomputed before the next interval proof).
xa_be_leaf_rw_dirty(Ref) ->
    al_put(al_put(Ref, "dirty", true), "an", nil).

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

%% Number of reads of SSA name nm anywhere in ref (instructions, terminators, edge arguments).
xa_be_leaf_rw_nuses(Ref, Nm) ->
    xa_be_leaf_rw_nuses_blks(Ref, maps:get("order", Ref, nil), Nm, 0).

xa_be_leaf_rw_nuses_blks(Ref, Names, Nm, N) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> N;
        false ->
            B = xa_be_leaf_rw_blk(Ref, al_car(Names)),
            xa_be_leaf_rw_nuses_blks(
                Ref,
                al_cdr(Names),
                Nm,
                xa_be_leaf_rw_count_ops(
                    xa_air_term_args(xa_be_leaf_rb_term(B)),
                    Nm,
                    xa_be_leaf_rw_nuses_insts(xa_be_leaf_rb_insts(B), Nm, N)
                )
            )
    end.

xa_be_leaf_rw_nuses_insts(Is, Nm, N) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> N;
        false ->
            xa_be_leaf_rw_nuses_insts(
                al_cdr(Is),
                Nm,
                xa_be_leaf_rw_count_ops(xa_air_inst_args(al_car(Is)), Nm, N)
            )
    end.

%% Use sites of nm: list of `(blkname kind inst)` with kind 'inst (inst record) or 'term (terminator).
xa_be_leaf_rw_sites(Ref, Nm) ->
    xa_be_leaf_rw_sites_blks(Ref, maps:get("order", Ref, nil), Nm, nil).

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

%% Defining `(blkname . inst)` of SSA name nm, `(blkname . 'param)` for a block parameter, or nil.
xa_be_leaf_rw_def(Ref, Nm) ->
    xa_be_leaf_rw_def_blks(Ref, maps:get("order", Ref, nil), Nm).

xa_be_leaf_rw_def_blks(Ref, Names, Nm) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false ->
            B = xa_be_leaf_rw_blk(Ref, al_car(Names)),
            I = xa_be_leaf_rw_def_insts(xa_be_leaf_rb_insts(B), Nm),
            case (not (I =:= nil orelse I =:= [])) of
                true -> al_cons(al_car(Names), I);
                false -> case al_truthy(xa_be_x64_leaf_in_p(Nm, xa_be_x64_leaf_names(xa_be_leaf_rb_params(B), nil))) of
                    true -> al_cons(al_car(Names), param);
                    false -> xa_be_leaf_rw_def_blks(Ref, al_cdr(Names), Nm)
                end
            end
    end.

xa_be_leaf_rw_def_insts(Is, Nm) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_leaf_in_p(Nm, xa_be_x64_leaf_names(xa_air_inst_dsts(al_car(Is)), nil))) of
            true -> al_car(Is);
            false -> xa_be_leaf_rw_def_insts(al_cdr(Is), Nm)
        end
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

%% Replace every read of nm in ref by operand o.
xa_be_leaf_rw_subst(Ref, Nm, O) ->
    xa_be_leaf_rw_subst_blks(Ref, maps:get("order", Ref, nil), Nm, O).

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

%% Delete the instruction defining nm (logged as `(rule blk dst op)`), wherever it is.
xa_be_leaf_rw_del_def(Ref, Nm, Rule) ->
    D = xa_be_leaf_rw_def(Ref, Nm),
    case ((D =:= nil orelse D =:= []) orelse (al_cdr(D) =:= param)) of
        true -> Ref;
        false ->
            B = xa_be_leaf_rw_blk(Ref, al_car(D)),
            xa_be_leaf_rw_log(
                xa_be_leaf_rw_put_blk(
                    Ref,
                    xa_be_leaf_rb_mk(
                        xa_be_leaf_rb_name(B),
                        xa_be_leaf_rb_params(B),
                        xa_be_leaf_rw_rm_inst(xa_be_leaf_rb_insts(B), al_cdr(D), nil),
                        xa_be_leaf_rb_term(B),
                        xa_be_leaf_rb_attrs(B)
                    )
                ),
                [Rule, al_car(D), Nm, xa_be_leaf_rw_op(al_cdr(D))]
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

%% Replace instruction old (by identity) with new in ref.
xa_be_leaf_rw_repl_inst(Ref, Bn, Old, New) ->
    B = xa_be_leaf_rw_blk(Ref, Bn),
    xa_be_leaf_rw_put_blk(
        Ref,
        xa_be_leaf_rb_mk(
            Bn,
            xa_be_leaf_rb_params(B),
            xa_be_leaf_rw_repl_is(xa_be_leaf_rb_insts(B), Old, New, nil),
            xa_be_leaf_rb_term(B),
            xa_be_leaf_rb_attrs(B)
        )
    ).

xa_be_leaf_rw_repl_is(Is, Old, New, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Is) =:= Old) of
            true -> xa_append_fast(lists:reverse(al_cons(New, Acc)), al_cdr(Is));
            false -> xa_be_leaf_rw_repl_is(al_cdr(Is), Old, New, al_cons(al_car(Is), Acc))
        end
    end.

%% Replace instruction old (by identity) with a list of instructions news in block bn of ref.
xa_be_leaf_rw_repl_inst_many(Ref, Bn, Old, News) ->
    B = xa_be_leaf_rw_blk(Ref, Bn),
    xa_be_leaf_rw_put_blk(
        Ref,
        xa_be_leaf_rb_mk(
            Bn,
            xa_be_leaf_rb_params(B),
            xa_be_leaf_rw_repl_is_many(xa_be_leaf_rb_insts(B), Old, News, nil),
            xa_be_leaf_rb_term(B),
            xa_be_leaf_rb_attrs(B)
        )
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

%% Every reference `(pblk slot args)` to block nm from the terminators of ref, in block order.
xa_be_leaf_rw_refs_to(Ref, Nm) ->
    xa_be_leaf_rw_refs_to_blks(Ref, maps:get("order", Ref, nil), Nm, nil).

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
            xa_be_leaf_rw_rm_blks(
                xa_be_leaf_rw_log(
                    al_put(al_put(Ref, "order", xa_be_leaf_rw_list_rm(maps:get("order", Ref, nil), al_car(Dead))), "blk", xa_be_leaf_rw_map_rm(maps:get("blk", Ref, nil), al_car(Dead))),
                    [prune, al_car(Dead)]
                ),
                al_cdr(Dead)
            )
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
    xa_be_leaf_rw_map_rm_ks(M, maps:keys(M), K, #{}).

xa_be_leaf_rw_map_rm_ks(M, Ks, K, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> case (al_car(Ks) =:= K) of
            true -> xa_be_leaf_rw_map_rm_ks(M, al_cdr(Ks), K, Acc);
            false -> xa_be_leaf_rw_map_rm_ks(M, al_cdr(Ks), K, al_put(Acc, al_car(Ks), maps:get(al_car(Ks), M, nil)))
        end
    end.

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

%% True when block b contains a NON_PRE instruction.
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

%% `touched-effect[b]` for every block: OR over ALL incoming edges of `touched-effect-out[pred]`, the entry block
%% receiving ONE synthetic `false` edge (the C call); real backedges into entry are ordinary edges. Returns a map
%% name -> t for every touched block.
xa_be_leaf_rw_touched(Ref) ->
    xa_be_leaf_rw_touched_fix(
        Ref,
        #{},
        al_wrap((al_wrap((2 * xa_list_len(maps:get("order", Ref, nil)))) + 2))
    ).

xa_be_leaf_rw_touched_fix(Ref, Tm, Fuel) ->
    R = xa_be_leaf_rw_touched_pass(Ref, maps:get("order", Ref, nil), Tm, nil),
    case ((not al_truthy(al_cdr(R))) orelse (Fuel =< 0)) of
        true -> al_car(R);
        false -> xa_be_leaf_rw_touched_fix(Ref, al_car(R), al_wrap((Fuel - 1)))
    end.

xa_be_leaf_rw_touched_pass(Ref, Names, Tm, Chg) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Tm, Chg);
        false ->
            B = xa_be_leaf_rw_blk(Ref, al_car(Names)),
            Out = case maps:is_key(al_car(Names), Tm) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_be_leaf_rw_nonpre_blk_p(B)
            end,
            Tm1 = case al_truthy(Out) of
                true -> xa_be_leaf_rw_mark_succs(xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(B)), Tm);
                false -> Tm
            end,
            xa_be_leaf_rw_touched_pass(
                Ref,
                al_cdr(Names),
                Tm1,
                case Chg of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        (not (al_len(Tm1) =:= al_len(Tm)))
                end
            )
    end.

xa_be_leaf_rw_mark_succs(Rs, Tm) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Tm;
        false -> xa_be_leaf_rw_mark_succs(al_cdr(Rs), al_put(Tm, al_nth(1, al_car(Rs)), true))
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
                    al_put(al_put(Ref, "order", Ord), "blk", xa_be_leaf_rw_map_rm(maps:get("blk", Ref, nil), xa_be_leaf_rb_name(B))),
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
%% remove every block unreachable after the fold (prove before prune: the decision is computed before any removal).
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
            xa_be_leaf_rw_prune(xa_be_leaf_rw_log(xa_be_leaf_rw_set_term(Ref1, Bn, Tm), [r1, Bn, D]))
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

%% (R10) Delete the pure instruction defining nm when none of its destinations has a remaining use.
xa_be_leaf_rw_r10(Ref, Nm) ->
    Ins = xa_be_leaf_rw_dinst(Ref, Nm),
    case ((Ins =:= nil orelse Ins =:= []) orelse
        (not al_truthy(xa_be_leaf_rw_pure_p(Ins))) orelse
        (not al_truthy(xa_be_leaf_rw_all_dead_p(Ref, xa_be_x64_leaf_names(xa_air_inst_dsts(Ins), nil))))) of
        true -> fail;
        false -> xa_be_leaf_rw_dirty(xa_be_leaf_rw_del_def(Ref, Nm, r10))
    end.

xa_be_leaf_rw_all_dead_p(Ref, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> true;
        false -> case (xa_be_leaf_rw_nuses(Ref, al_car(Ns)) =:= 0) of
            true -> xa_be_leaf_rw_all_dead_p(Ref, al_cdr(Ns));
            false -> nil
        end
    end.

%% (R10) Prune the unused parameter at index j of non-entry block bn together with the matching argument of EVERY
%% incoming CFG reference (every jump, both br targets, every switch target).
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
            xa_be_leaf_rw_dirty(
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
                        maps:get("order", Ref, nil),
                        Bn,
                        J
                    ),
                    [r10p, Bn, Pn]
                )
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
%% from its entry to the single terminator `(trap "leaf_bail")`, dropping dead boxing; the bailout re-runs the whole
%% call on `xa_lf_slow_<c-sym>` from unchanged inputs (Theorem 2).
xa_be_leaf_rw_r8(Ref, Bn) ->
    B = xa_be_leaf_rw_blk(Ref, Bn),
    Tch = xa_be_leaf_rw_touched(Ref),
    case ((B =:= nil orelse B =:= []) orelse
        maps:is_key(Bn, Tch) orelse
        al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(B))) orelse
        (not (al_truthy(xa_be_leaf_rw_cold_p(B)) orelse (xa_be_leaf_rw_top(B) =:= "trap"))) orelse
        (not al_truthy(xa_be_leaf_rw_r8_body_ok_p(Ref, B)))) of
        true -> fail;
        false ->
            xa_be_leaf_rw_dirty(
                xa_be_leaf_rw_prune(
                    xa_be_leaf_rw_log(
                        xa_be_leaf_rw_put_blk(
                            Ref,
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
                )
            )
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

