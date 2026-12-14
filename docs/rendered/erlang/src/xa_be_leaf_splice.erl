% [Alien pure view (erlang) | 70 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_leaf_idx_fn_map/1, xa_be_leaf_idx_fn_map_ks/3, xa_be_leaf_sp_call_op_p/1, xa_be_leaf_sp_tcall_op_p/1, xa_be_leaf_sp_callee_name/1, xa_be_leaf_fn_has_calls_p/1, xa_be_leaf_sp_has_calls_blks/3, xa_be_leaf_sp_has_calls_is/3, xa_be_leaf_sp_has_ret_p/1, xa_be_leaf_sp_has_ret_blks/3, xa_be_leaf_sp_mask/1, xa_be_leaf_sp_val_tys/1, xa_be_leaf_sp_param_tys/2, xa_be_leaf_sp_blk_tys/4, xa_be_leaf_sp_inst_tys/4, xa_be_leaf_sp_dst_tys/2, xa_be_leaf_sp_op_ty/2, xa_be_leaf_sp_args_match_p/3, xa_be_leaf_sp_ty_list/2, xa_be_leaf_sp_dsts_match_rets_p/2, xa_be_leaf_sp_dsts_params/2, xa_be_leaf_sp_callee_ok_p/3, xa_be_leaf_sp_call_callee/5, xa_be_leaf_sp_tcall_callee/6, xa_be_leaf_sp_mk_frame/2, xa_be_leaf_sp_fr_set/8, xa_be_leaf_sp_enq_refs/4, xa_be_leaf_sp_dag/2, xa_be_leaf_sp_dfs/10, xa_be_leaf_sp_dfs_inst/20, xa_be_leaf_sp_dfs_term/19, xa_be_leaf_sp_reach_counts/6, xa_be_leaf_sp_size_ok_p/5, xa_be_leaf_sp_size_dp/7, xa_be_leaf_sp_sum_sites/6, xa_be_leaf_sp_all_names/3, xa_be_leaf_sp_fn_names/2, xa_be_leaf_sp_blk_names/4, xa_be_leaf_sp_inst_names/4, xa_be_leaf_sp_pfx_free_p/2, xa_be_leaf_sp_next_pfx/2, xa_be_leaf_sp_ren_bref/2, xa_be_leaf_sp_ren_op/2, xa_be_leaf_sp_ren_ops/3, xa_be_leaf_sp_ren_params/3, xa_be_leaf_sp_ren_dsts/3, xa_be_leaf_sp_ren_insts/5, xa_be_leaf_sp_ren_term/3, xa_be_leaf_sp_clone_callee/3, xa_be_leaf_sp_clone_blks/6, xa_be_leaf_sp_split_call/2, xa_be_leaf_sp_reach_rbs_of/2, xa_be_leaf_sp_reach_rbs_loop/5, xa_be_leaf_sp_inline_fn/5, xa_be_leaf_sp_scan_blks/6, xa_be_leaf_sp_build_fn/2, xa_be_leaf_sp_mk_blks/3, xa_be_leaf_sp_insts_eq_p/2, xa_be_leaf_sp_insts_eq_loop/4, xa_be_leaf_sp_raw_term_eq_p/2, xa_be_leaf_sp_verify/3, xa_be_leaf_sp_verify_recs/5, xa_be_leaf_sp_verify_cblks/7, xa_be_leaf_sp_term_eq_p/4, xa_be_leaf_sp_verify_caller/6, xa_be_leaf_sp_verify_cwalk/9, xa_be_leaf_sp_verify_blk_chain/8, xa_be_leaf_sp_enq_names/3, xa_be_leaf_splice_helpers/2, xa_be_leaf_sp_topo_loop/7]).

%% Build `air-fn-name -> air-fn` map from a backend leaf index `idx` (`flbl -> (air-fn . mir-ir)`).
xa_be_leaf_idx_fn_map(Idx) ->
    case (Idx =:= nil orelse Idx =:= []) of
        true -> #{};
        false -> xa_be_leaf_idx_fn_map_ks(Idx, maps:keys(Idx), #{})
    end.

xa_be_leaf_idx_fn_map_ks(Idx, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            Hit = maps:get(al_car(Ks), Idx, nil),
            xa_be_leaf_idx_fn_map_ks(
                Idx,
                al_cdr(Ks),
                case ((is_list(Hit) andalso Hit =/= []) andalso (not al_null(al_car(Hit)))) of
                    true -> al_put(Acc, al_str(xa_air_fn_name(al_car(Hit))), al_car(Hit));
                    false -> Acc
                end
            )
    end.

%% True when opcode string op is a direct module-local call (`call` / `call.u`) or tailcall (`tailcall` / `tailcall.u`).
xa_be_leaf_sp_call_op_p(Op) ->
    ((Op =:= "call") orelse (Op =:= "call.u")).

xa_be_leaf_sp_tcall_op_p(Op) ->
    ((Op =:= "tailcall") orelse (Op =:= "tailcall.u")).

%% Callee name of a direct call/tailcall operand list `((imm-sym name) args...)`, or nil.
xa_be_leaf_sp_callee_name(Args) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_car(Args)) andalso
        (al_car(al_car(Args)) =:= 'imm-sym')) of
        true -> al_str(al_nth(1, al_car(Args)));
        false -> nil
    end.

%% Fast O(n) predicate: true when AIR function fn contains any direct `call`, `call.u`, `tailcall`, or `tailcall.u`.
xa_be_leaf_fn_has_calls_p(Fn) ->
    Blks = xa_air_fn_blocks(Fn),
    xa_be_leaf_sp_has_calls_blks(Blks, 0, xa_air_v_nblks(Blks)).

xa_be_leaf_sp_has_calls_blks(Blks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false -> case al_truthy(begin
            Blk = xa_air_v_blk_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            case xa_be_leaf_sp_tcall_op_p(al_str(xa_air_term_op(Tm))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_be_leaf_sp_has_calls_is(xa_air_blk_insts(Blk), 0, xa_air_v_ninsts(xa_air_blk_insts(Blk)))
            end
        end) of
            true -> true;
            false -> xa_be_leaf_sp_has_calls_blks(Blks, al_wrap((B + 1)), Nb)
        end
    end.

xa_be_leaf_sp_has_calls_is(Is, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_sp_call_op_p(al_str(xa_air_inst_op(xa_air_v_inst_at(Is, I))))) of
            true -> true;
            false -> xa_be_leaf_sp_has_calls_is(Is, al_wrap((I + 1)), N)
        end
    end.

%% True when AIR function fn contains at least one `ret` terminator.
xa_be_leaf_sp_has_ret_p(Fn) ->
    Blks = xa_air_fn_blocks(Fn),
    xa_be_leaf_sp_has_ret_blks(Blks, 0, xa_air_v_nblks(Blks)).

xa_be_leaf_sp_has_ret_blks(Blks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false -> case (al_str(xa_air_term_op(xa_air_blk_term(xa_air_v_blk_at(Blks, B)))) =:= "ret") of
            true -> true;
            false -> xa_be_leaf_sp_has_ret_blks(Blks, al_wrap((B + 1)), Nb)
        end
    end.

%% Normalized numeric bitmask (0 when nil).
xa_be_leaf_sp_mask(X) ->
    case is_number(X) of
        true -> X;
        false -> 0
    end.

%% Build `ssa-name -> air-type-string` map for AIR function fn (params, block params, and instruction dsts).
xa_be_leaf_sp_val_tys(Fn) ->
    M0 = xa_be_leaf_sp_param_tys(xa_air_fn_params(Fn), #{}),
    Blks = xa_air_fn_blocks(Fn),
    xa_be_leaf_sp_blk_tys(Blks, 0, xa_air_v_nblks(Blks), M0).

xa_be_leaf_sp_param_tys(Ps, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            xa_be_leaf_sp_param_tys(
                al_cdr(Ps),
                al_put(M, xa_air_v_param_name(al_car(Ps)), al_str(xa_air_v_param_type(al_car(Ps))))
            )
    end.

xa_be_leaf_sp_blk_tys(Blks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Blk = xa_air_v_blk_at(Blks, B),
            M1 = xa_be_leaf_sp_param_tys(xa_air_blk_params(Blk), M),
            Is = xa_air_blk_insts(Blk),
            xa_be_leaf_sp_blk_tys(
                Blks,
                al_wrap((B + 1)),
                Nb,
                xa_be_leaf_sp_inst_tys(Is, 0, xa_air_v_ninsts(Is), M1)
            )
    end.

xa_be_leaf_sp_inst_tys(Is, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            xa_be_leaf_sp_inst_tys(
                Is,
                al_wrap((I + 1)),
                N,
                xa_be_leaf_sp_dst_tys(xa_air_inst_dsts(xa_air_v_inst_at(Is, I)), M)
            )
    end.

xa_be_leaf_sp_dst_tys(Ds, M) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> M;
        false ->
            xa_be_leaf_sp_dst_tys(
                al_cdr(Ds),
                al_put(M, xa_air_v_dst_name(al_car(Ds)), al_str(xa_air_v_dst_type(al_car(Ds))))
            )
    end.

%% AIR type string of operand o under val-type map vt, or "" when untyped/unsupported.
xa_be_leaf_sp_op_ty(O, Vt) ->
    case (not (is_list(O) andalso O =/= [])) of
        true -> "";
        false -> case (al_car(O) =:= var) of
            true -> case maps:is_key(al_nth(1, O), Vt) of
                true -> maps:get(al_nth(1, O), Vt, nil);
                false -> ""
            end;
            false -> case (al_car(O) =:= 'imm-i') of
                true -> "i64";
                false -> case (al_car(O) =:= 'imm-f') of
                    true -> "f64";
                    false -> case ((al_car(O) =:= 'imm-nil') orelse (al_car(O) =:= 'imm-t')) of
                        true -> "val";
                        false -> ""
                    end
                end
            end
        end
    end.

%% True when call argument operands `aops` match callee parameter list `cparams` in exact arity and AIR type.
xa_be_leaf_sp_args_match_p(Aops, Cparams, Vt) ->
    case ((Aops =:= nil orelse Aops =:= []) andalso (Cparams =:= nil orelse Cparams =:= [])) of
        true -> true;
        false -> case ((Aops =:= nil orelse Aops =:= []) orelse (Cparams =:= nil orelse Cparams =:= [])) of
            true -> nil;
            false -> case (xa_be_leaf_sp_op_ty(al_car(Aops), Vt) =:= al_str(xa_air_v_param_type(al_car(Cparams)))) of
                true -> xa_be_leaf_sp_args_match_p(al_cdr(Aops), al_cdr(Cparams), Vt);
                false -> nil
            end
        end
    end.

%% True when callee fn is structurally eligible to be spliced into root-fn (zero cap/effect widening, exact-arity
%% single or multi-value return, non-privileged, non-variadic, non-entry, non-empty blocks whose entry params match).
xa_be_leaf_sp_ty_list(Rs, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_leaf_sp_ty_list(al_cdr(Rs), al_cons(al_str(al_car(Rs)), Acc))
    end.

xa_be_leaf_sp_dsts_match_rets_p(Ds, Rs) ->
    case ((Ds =:= nil orelse Ds =:= []) andalso (Rs =:= nil orelse Rs =:= [])) of
        true -> true;
        false -> case ((Ds =:= nil orelse Ds =:= []) orelse (Rs =:= nil orelse Rs =:= [])) of
            true -> nil;
            false -> case (al_str(xa_air_v_dst_type(al_car(Ds))) =:= al_str(al_car(Rs))) of
                true -> xa_be_leaf_sp_dsts_match_rets_p(al_cdr(Ds), al_cdr(Rs));
                false -> nil
            end
        end
    end.

xa_be_leaf_sp_dsts_params(Ds, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_sp_dsts_params(
                al_cdr(Ds),
                al_cons([xa_air_v_dst_name(al_car(Ds)), xa_air_v_dst_type(al_car(Ds)), nil], Acc)
            )
    end.

xa_be_leaf_sp_callee_ok_p(Callee, RootCaps, RootEff) ->
    At = xa_air_fn_attrs(Callee),
    Cc = xa_be_leaf_sp_mask(xa_air_fn_caps(Callee)),
    Ce = xa_be_leaf_sp_mask(xa_air_fn_effects(Callee)),
    Rs = xa_air_fn_rets(Callee),
    Blks = xa_air_fn_blocks(Callee),
    ((is_list(Rs) andalso Rs =/= []) andalso
        (xa_air_v_nblks(Blks) > 0) andalso
        (xa_be_x64_leaf_names(xa_air_fn_params(Callee), nil) =:= xa_be_x64_leaf_names(xa_air_blk_params(xa_air_v_blk_at(Blks, 0)), nil)) andalso
        (not al_truthy(xa_air_v_has_attr_p(At, "privileged"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(At, "no-tc"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(At, "noguard"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(At, "var-results"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(At, "entry"))) andalso
        ((Cc band RootCaps) =:= Cc) andalso
        ((Ce band RootEff) =:= Ce)).

%% Validate a direct `call` / `call.u` instruction against fn-map and caller caps/effects; return callee name or nil.
xa_be_leaf_sp_call_callee(Ins, Fm, Vt, Rc, Re) ->
    As = xa_air_inst_args(Ins),
    Ds = xa_air_inst_dsts(Ins),
    Cn = xa_be_leaf_sp_callee_name(As),
    Cfn = case (al_truthy(Cn) andalso maps:is_key(Cn, Fm)) of
        true -> maps:get(Cn, Fm, nil);
        false -> nil
    end,
    case (al_truthy(Cfn) andalso
        (is_list(Ds) andalso Ds =/= []) andalso
        al_truthy(xa_be_leaf_sp_callee_ok_p(Cfn, Rc, Re)) andalso
        al_truthy(xa_be_leaf_sp_dsts_match_rets_p(Ds, xa_air_fn_rets(Cfn))) andalso
        al_truthy(xa_be_leaf_sp_args_match_p(al_cdr(As), xa_air_fn_params(Cfn), Vt))) of
        true -> Cn;
        false -> nil
    end.

%% Validate a direct `tailcall` / `tailcall.u` terminator; return callee name or nil.
xa_be_leaf_sp_tcall_callee(Tm, Fm, Vt, Rtys, Rc, Re) ->
    As = xa_air_term_args(Tm),
    Cn = xa_be_leaf_sp_callee_name(As),
    Cfn = case (al_truthy(Cn) andalso maps:is_key(Cn, Fm)) of
        true -> maps:get(Cn, Fm, nil);
        false -> nil
    end,
    case (al_truthy(Cfn) andalso
        al_null(xa_air_v_get_attr(xa_air_term_attrs(Tm), "ret-guard")) andalso
        al_truthy(xa_be_leaf_sp_callee_ok_p(Cfn, Rc, Re)) andalso
        (xa_be_leaf_sp_ty_list(xa_air_fn_rets(Cfn), nil) =:= Rtys) andalso
        al_truthy(xa_be_leaf_sp_args_match_p(al_cdr(As), xa_air_fn_params(Cfn), Vt))) of
        true -> Cn;
        false -> nil
    end.

%% Build an iterative reachability-DFS frame `#(nm fn blks bidx vt rtys work seen rblks sites may-ret cur-b cur-i)`
%% for function nm, or 'fail when its signature or block table is malformed.
xa_be_leaf_sp_mk_frame(Nm, Fn) ->
    Frets = xa_air_fn_rets(Fn),
    Blks = xa_air_fn_blocks(Fn),
    Nb = xa_air_v_nblks(Blks),
    Bidx = case ((is_list(Frets) andalso Frets =/= []) andalso (Nb > 0)) of
        true -> xa_be_leaf_iv_cfg_names(Blks, 0, Nb, #{});
        false -> fail
    end,
    case (Bidx =:= fail) of
        true -> fail;
        false ->
            al_vec([
                Nm,
                Fn,
                Blks,
                Bidx,
                xa_be_leaf_sp_val_tys(Fn),
                xa_be_leaf_sp_ty_list(Frets, nil),
                [0],
                al_put(#{}, 0, true),
                #{},
                nil,
                nil,
                nil,
                0
            ])
    end.

%% Clone frame fr with updated mutable scan fields.
xa_be_leaf_sp_fr_set(Fr, Work, Seen, Rblks, Sites, Mr, Cb, Ci) ->
    al_vec([
        al_at(Fr, 0),
        al_at(Fr, 1),
        al_at(Fr, 2),
        al_at(Fr, 3),
        al_at(Fr, 4),
        al_at(Fr, 5),
        Work,
        Seen,
        Rblks,
        Sites,
        Mr,
        Cb,
        Ci
    ]).

%% Enqueue unseen successor block indices of terminator refs rs into `(work . seen)`, or 'fail on an unknown target.
xa_be_leaf_sp_enq_refs(Rs, Bidx, Work, Seen) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> al_cons(Work, Seen);
        false -> case (not maps:is_key(al_nth(1, al_car(Rs)), Bidx)) of
            true -> fail;
            false -> Idx = maps:get(al_nth(1, al_car(Rs)), Bidx, nil),
            case maps:is_key(Idx, Seen) of
                true -> xa_be_leaf_sp_enq_refs(al_cdr(Rs), Bidx, Work, Seen);
                false -> xa_be_leaf_sp_enq_refs(al_cdr(Rs), Bidx, al_cons(Idx, Work), al_put(Seen, Idx, true))
            end
        end
    end.

%% Demand-driven entry-reachability DFS over the acyclic helper DAG from root-fn (O(V+E), zero upfront expansion):
%% returns `(topo sites-map may-ret-map rblks-map)` (topo bottom-up, callees strictly before callers, root-fn last;
%% `rblks-map` maps each reachable block index to `'full` or `('cut . call-inst-idx)` when a non-returning call cuts
%% off the remainder of that block) or 'fail on any reachable cycle or ineligible call site.
xa_be_leaf_sp_dag(RootFn, FnMap) ->
    Rnm = al_str(xa_air_fn_name(RootFn)),
    Rrets = xa_air_fn_rets(RootFn),
    Rc = xa_be_leaf_sp_mask(xa_air_fn_caps(RootFn)),
    Re = xa_be_leaf_sp_mask(xa_air_fn_effects(RootFn)),
    Fm1 = al_put(FnMap, Rnm, RootFn),
    Fr0 = case ((is_list(Rrets) andalso Rrets =/= []) andalso al_null(al_cdr(Rrets))) of
        true -> xa_be_leaf_sp_mk_frame(Rnm, RootFn);
        false -> fail
    end,
    case (Fr0 =:= fail) of
        true -> fail;
        false -> xa_be_leaf_sp_dfs([Fr0], Fm1, Rc, Re, al_put(#{}, Rnm, true), #{}, #{}, #{}, #{}, nil)
    end.

xa_be_leaf_sp_dfs(Stk, Fm, Rc, Re, Grey, Black, Sm, Rm, BmR, Topo) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> [lists:reverse(Topo), Sm, Rm, BmR];
        false ->
            Fr = al_car(Stk),
            Rest = al_cdr(Stk),
            Nm = al_at(Fr, 0),
            Blks = al_at(Fr, 2),
            Work = al_at(Fr, 6),
            Seen = al_at(Fr, 7),
            Rblks = al_at(Fr, 8),
            Sites = al_at(Fr, 9),
            Mr = al_at(Fr, 10),
            Cb = al_at(Fr, 11),
            Ci = al_at(Fr, 12),
            case (Cb =:= nil orelse Cb =:= []) of
                true -> case (Work =:= nil orelse Work =:= []) of
                    true ->
                        xa_be_leaf_sp_dfs(
                            Rest,
                            Fm,
                            Rc,
                            Re,
                            maps:remove(Nm, Grey),
                            al_put(Black, Nm, true),
                            al_put(Sm, Nm, lists:reverse(Sites)),
                            al_put(Rm, Nm, Mr),
                            al_put(BmR, Nm, Rblks),
                            al_cons(Nm, Topo)
                        );
                    false ->
                        xa_be_leaf_sp_dfs(
                            al_cons(xa_be_leaf_sp_fr_set(Fr, al_cdr(Work), Seen, Rblks, Sites, Mr, al_car(Work), 0), Rest),
                            Fm,
                            Rc,
                            Re,
                            Grey,
                            Black,
                            Sm,
                            Rm,
                            BmR,
                            Topo
                        )
                end;
                false -> case (Ci >= 0) of
                    true -> xa_be_leaf_sp_dfs_inst(
                        Stk,
                        Fr,
                        Rest,
                        Blks,
                        Work,
                        Seen,
                        Rblks,
                        Sites,
                        Mr,
                        Cb,
                        Ci,
                        Fm,
                        Rc,
                        Re,
                        Grey,
                        Black,
                        Sm,
                        Rm,
                        BmR,
                        Topo
                    );
                    false -> xa_be_leaf_sp_dfs_term(
                        Stk,
                        Fr,
                        Rest,
                        Blks,
                        Work,
                        Seen,
                        Rblks,
                        Sites,
                        Mr,
                        Cb,
                        Fm,
                        Rc,
                        Re,
                        Grey,
                        Black,
                        Sm,
                        Rm,
                        BmR,
                        Topo
                    )
                end
            end
    end.

xa_be_leaf_sp_dfs_inst(Stk, Fr, Rest, Blks, Work, Seen, Rblks, Sites, Mr, Cb, Ci, Fm, Rc, Re, Grey, Black, Sm, Rm, BmR, Topo) ->
    Is = xa_air_blk_insts(xa_air_v_blk_at(Blks, Cb)),
    N = xa_air_v_ninsts(Is),
    case (Ci >= N) of
        true ->
            xa_be_leaf_sp_dfs(
                al_cons(xa_be_leaf_sp_fr_set(Fr, Work, Seen, Rblks, Sites, Mr, Cb, -1), Rest),
                Fm,
                Rc,
                Re,
                Grey,
                Black,
                Sm,
                Rm,
                BmR,
                Topo
            );
        false ->
            Ins = xa_air_v_inst_at(Is, Ci),
            Op = al_str(xa_air_inst_op(Ins)),
            case (not al_truthy(xa_be_leaf_sp_call_op_p(Op))) of
                true ->
                    xa_be_leaf_sp_dfs(
                        al_cons(xa_be_leaf_sp_fr_set(Fr, Work, Seen, Rblks, Sites, Mr, Cb, al_wrap((Ci + 1))), Rest),
                        Fm,
                        Rc,
                        Re,
                        Grey,
                        Black,
                        Sm,
                        Rm,
                        BmR,
                        Topo
                    );
                false ->
                    Cn = xa_be_leaf_sp_call_callee(Ins, Fm, al_at(Fr, 4), Rc, Re),
                    case ((Cn =:= nil orelse Cn =:= []) orelse maps:is_key(Cn, Grey)) of
                        true -> fail;
                        false -> case (not maps:is_key(Cn, Black)) of
                            true -> Nfr = xa_be_leaf_sp_mk_frame(Cn, maps:get(Cn, Fm, nil)),
                            case (Nfr =:= fail) of
                                true -> fail;
                                false -> xa_be_leaf_sp_dfs(al_cons(Nfr, Stk), Fm, Rc, Re, al_put(Grey, Cn, true), Black, Sm, Rm, BmR, Topo)
                            end;
                            false -> case al_truthy(maps:get(Cn, Rm, nil)) of
                                true -> xa_be_leaf_sp_dfs(
                                    al_cons(xa_be_leaf_sp_fr_set(
                                        Fr,
                                        Work,
                                        Seen,
                                        Rblks,
                                        al_cons(al_cons(call, Cn), Sites),
                                        Mr,
                                        Cb,
                                        al_wrap((Ci + 1))
                                    ), Rest),
                                    Fm,
                                    Rc,
                                    Re,
                                    Grey,
                                    Black,
                                    Sm,
                                    Rm,
                                    BmR,
                                    Topo
                                );
                                false -> xa_be_leaf_sp_dfs(
                                    al_cons(xa_be_leaf_sp_fr_set(
                                        Fr,
                                        Work,
                                        Seen,
                                        al_put(Rblks, Cb, al_cons(cut, Ci)),
                                        al_cons(al_cons(call, Cn), Sites),
                                        Mr,
                                        nil,
                                        0
                                    ), Rest),
                                    Fm,
                                    Rc,
                                    Re,
                                    Grey,
                                    Black,
                                    Sm,
                                    Rm,
                                    BmR,
                                    Topo
                                )
                            end
                        end
                    end
            end
    end.

xa_be_leaf_sp_dfs_term(Stk, Fr, Rest, Blks, Work, Seen, Rblks, Sites, Mr, Cb, Fm, Rc, Re, Grey, Black, Sm, Rm, BmR, Topo) ->
    Tm = xa_air_blk_term(xa_air_v_blk_at(Blks, Cb)),
    Op = al_str(xa_air_term_op(Tm)),
    case al_truthy(xa_be_leaf_sp_tcall_op_p(Op)) of
        true -> Cn = xa_be_leaf_sp_tcall_callee(Tm, Fm, al_at(Fr, 4), al_at(Fr, 5), Rc, Re),
        case ((Cn =:= nil orelse Cn =:= []) orelse maps:is_key(Cn, Grey)) of
            true -> fail;
            false -> case (not maps:is_key(Cn, Black)) of
                true -> Nfr = xa_be_leaf_sp_mk_frame(Cn, maps:get(Cn, Fm, nil)),
                case (Nfr =:= fail) of
                    true -> fail;
                    false -> xa_be_leaf_sp_dfs(al_cons(Nfr, Stk), Fm, Rc, Re, al_put(Grey, Cn, true), Black, Sm, Rm, BmR, Topo)
                end;
                false -> xa_be_leaf_sp_dfs(
                    al_cons(xa_be_leaf_sp_fr_set(
                        Fr,
                        Work,
                        Seen,
                        al_put(Rblks, Cb, full),
                        al_cons(al_cons(tail, Cn), Sites),
                        case Mr of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                maps:get(Cn, Rm, nil)
                        end,
                        nil,
                        0
                    ), Rest),
                    Fm,
                    Rc,
                    Re,
                    Grey,
                    Black,
                    Sm,
                    Rm,
                    BmR,
                    Topo
                )
            end
        end;
        false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ["tailcall.clo", "tailcall.rt", "h.catch-ret"])) of
            true -> fail;
            false -> case (Op =:= "ret") of
                true -> xa_be_leaf_sp_dfs(
                    al_cons(xa_be_leaf_sp_fr_set(Fr, Work, Seen, al_put(Rblks, Cb, full), Sites, true, nil, 0), Rest),
                    Fm,
                    Rc,
                    Re,
                    Grey,
                    Black,
                    Sm,
                    Rm,
                    BmR,
                    Topo
                );
                false -> Enq = xa_be_leaf_sp_enq_refs(xa_be_leaf_iv_term_refs(Tm), al_at(Fr, 3), Work, Seen),
                case (Enq =:= fail) of
                    true -> fail;
                    false ->
                        xa_be_leaf_sp_dfs(
                            al_cons(xa_be_leaf_sp_fr_set(Fr, al_car(Enq), al_cdr(Enq), al_put(Rblks, Cb, full), Sites, Mr, nil, 0), Rest),
                            Fm,
                            Rc,
                            Re,
                            Grey,
                            Black,
                            Sm,
                            Rm,
                            BmR,
                            Topo
                        )
                end
            end
        end
    end.

%% Reachable `(blocks . insts)` counts of AIR function fn under reachability map rblks (cut blocks count only `0..cut`).
xa_be_leaf_sp_reach_counts(Blks, B, Nb, Rblks, Nb0, Ni0) ->
    case (B >= Nb) of
        true -> al_cons(Nb0, Ni0);
        false -> case (not maps:is_key(B, Rblks)) of
            true -> xa_be_leaf_sp_reach_counts(Blks, al_wrap((B + 1)), Nb, Rblks, Nb0, Ni0);
            false -> St = maps:get(B, Rblks, nil),
            Cnt = case (St =:= full) of
                true -> xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(Blks, B)));
                false -> al_wrap((al_cdr(St) + 1))
            end,
            xa_be_leaf_sp_reach_counts(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Rblks,
                al_wrap((Nb0 + 1)),
                al_wrap((Ni0 + Cnt))
            )
        end
    end.

%% Exact O(V+E) reachability-aware transitive spliced block and instruction count DP over bottom-up topo (prevents
%% exponential blowup on diamond helper DAGs and ignores unreachable blocks/suffixes): true iff every reachable splice
%% stays within the pre-unbox admission caps (`<= 512` blocks, `<= 2560` insts); the tight emitted-clone cap
%% (`<= 96` blocks, `<= 640` insts) is enforced post-unbox after dead cold-block pruning and jump-chain merging.
xa_be_leaf_sp_size_ok_p(Topo, Sm, Rm, BmR, Fm) ->
    xa_be_leaf_sp_size_dp(Topo, Sm, Rm, BmR, Fm, #{}, #{}).

xa_be_leaf_sp_size_dp(Topo, Sm, Rm, BmR, Fm, Bm, Im) ->
    case (Topo =:= nil orelse Topo =:= []) of
        true -> true;
        false ->
            Nm = al_car(Topo),
            Fn = maps:get(Nm, Fm, nil),
            Blks = xa_air_fn_blocks(Fn),
            Rc = xa_be_leaf_sp_reach_counts(Blks, 0, xa_air_v_nblks(Blks), maps:get(Nm, BmR, nil), 0, 0),
            Tot = xa_be_leaf_sp_sum_sites(maps:get(Nm, Sm, nil), Bm, Im, Rm, al_car(Rc), al_cdr(Rc)),
            case ((al_car(Tot) > xa_be_leaf_ub_pre_max_blks()) orelse
                (al_cdr(Tot) > xa_be_leaf_ub_pre_max_insts())) of
                true -> nil;
                false ->
                    xa_be_leaf_sp_size_dp(
                        al_cdr(Topo),
                        Sm,
                        Rm,
                        BmR,
                        Fm,
                        al_put(Bm, Nm, al_car(Tot)),
                        al_put(Im, Nm, al_cdr(Tot))
                    )
            end
    end.

xa_be_leaf_sp_sum_sites(Ss, Bm, Im, Rm, Nb, Ni) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> al_cons(Nb, Ni);
        false ->
            K = al_car(al_car(Ss)),
            Cn = al_cdr(al_car(Ss)),
            Cb = maps:get(Cn, Bm, nil),
            Ci = maps:get(Cn, Im, nil),
            Chr = maps:get(Cn, Rm, nil),
            case (K =:= call) of
                true ->
                    xa_be_leaf_sp_sum_sites(
                        al_cdr(Ss),
                        Bm,
                        Im,
                        Rm,
                        al_wrap((Nb + al_wrap((Cb + case al_truthy(Chr) of
                            true -> 1;
                            false -> 0
                        end)))),
                        al_wrap((al_wrap((Ni - 1)) + Ci))
                    );
                false -> xa_be_leaf_sp_sum_sites(al_cdr(Ss), Bm, Im, Rm, al_wrap((Nb + Cb)), al_wrap((Ni + Ci)))
            end
    end.

%% Collect all existing block names and SSA names across every function in topo.
xa_be_leaf_sp_all_names(Topo, Fm, Acc) ->
    case (Topo =:= nil orelse Topo =:= []) of
        true -> Acc;
        false ->
            xa_be_leaf_sp_all_names(
                al_cdr(Topo),
                Fm,
                xa_be_leaf_sp_fn_names(maps:get(al_car(Topo), Fm, nil), Acc)
            )
    end.

xa_be_leaf_sp_fn_names(Fn, Acc) ->
    A1 = xa_rev_prepend(xa_be_x64_leaf_names(xa_air_fn_params(Fn), nil), Acc),
    Blks = xa_air_fn_blocks(Fn),
    xa_be_leaf_sp_blk_names(Blks, 0, xa_air_v_nblks(Blks), A1).

xa_be_leaf_sp_blk_names(Blks, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Blk = xa_air_v_blk_at(Blks, B),
            A1 = al_cons(xa_air_blk_name(Blk), xa_rev_prepend(xa_be_x64_leaf_names(xa_air_blk_params(Blk), nil), Acc)),
            Is = xa_air_blk_insts(Blk),
            xa_be_leaf_sp_blk_names(
                Blks,
                al_wrap((B + 1)),
                Nb,
                xa_be_leaf_sp_inst_names(Is, 0, xa_air_v_ninsts(Is), A1)
            )
    end.

xa_be_leaf_sp_inst_names(Is, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_be_leaf_sp_inst_names(
                Is,
                al_wrap((I + 1)),
                N,
                xa_rev_prepend(xa_be_x64_leaf_names(xa_air_inst_dsts(xa_air_v_inst_at(Is, I)), nil), Acc)
            )
    end.

%% True when no name of names starts with prefix pfx.
xa_be_leaf_sp_pfx_free_p(Pfx, Names) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> true;
        false -> case (is_list(al_car(Names)) andalso
            (al_len(al_car(Names)) >= al_len(Pfx)) andalso
            al_truthy(string_eq_at(al_car(Names), 0, Pfx))) of
            true -> nil;
            false -> xa_be_leaf_sp_pfx_free_p(Pfx, al_cdr(Names))
        end
    end.

%% Allocate the next globally disjoint prefix pair `(pfx join-name next-k)` (`_li<k>_` and `_lj<k>_join`) from
%% counter k; neither prefix matches any original name, and `_lj` can never collide with any `_li`-prefixed callee block.
xa_be_leaf_sp_next_pfx(K, Used) ->
    Pfx = ("_li" ++ al_str(K) ++ "_"),
    Jpfx = ("_lj" ++ al_str(K) ++ "_"),
    case (al_truthy(xa_be_leaf_sp_pfx_free_p(Pfx, Used)) andalso
        al_truthy(xa_be_leaf_sp_pfx_free_p(Jpfx, Used))) of
        true -> [Pfx, (Jpfx ++ "join"), al_wrap((K + 1))];
        false -> xa_be_leaf_sp_next_pfx(al_wrap((K + 1)), Used)
    end.

%% Rename a `blk-ref` operand with prefix pfx.
xa_be_leaf_sp_ren_bref(O, Pfx) ->
    case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'blk-ref')) of
        true -> ['blk-ref', (Pfx ++ al_nth(1, O)), xa_be_leaf_sp_ren_ops(al_nth(2, O), Pfx, nil)];
        false -> O
    end.

%% Rename one operand with prefix pfx (renames `var`, `blk-ref` target + args, `sw-arm` target + args; keeps all
%% immediates, symbols, types, facts, and data labels verbatim).
xa_be_leaf_sp_ren_op(O, Pfx) ->
    case (not (is_list(O) andalso O =/= [])) of
        true -> O;
        false -> case (al_car(O) =:= var) of
            true -> [var, (Pfx ++ al_nth(1, O))];
            false -> case (al_car(O) =:= 'blk-ref') of
                true -> xa_be_leaf_sp_ren_bref(O, Pfx);
                false -> case (al_car(O) =:= 'sw-arm') of
                    true -> ['sw-arm', al_nth(1, O), xa_be_leaf_sp_ren_bref(al_nth(2, O), Pfx)];
                    false -> O
                end
            end
        end
    end.

xa_be_leaf_sp_ren_ops(Os, Pfx, Acc) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_leaf_sp_ren_ops(al_cdr(Os), Pfx, al_cons(xa_be_leaf_sp_ren_op(al_car(Os), Pfx), Acc))
    end.

%% Rename block/function parameters with prefix pfx, stripping AIR facts to nil (interval domain never trusts facts).
xa_be_leaf_sp_ren_params(Ps, Pfx, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_sp_ren_params(
                al_cdr(Ps),
                Pfx,
                al_cons([(Pfx ++ xa_air_v_param_name(al_car(Ps))), xa_air_v_param_type(al_car(Ps)), nil], Acc)
            )
    end.

%% Rename instruction destinations with prefix pfx.
xa_be_leaf_sp_ren_dsts(Ds, Pfx, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_sp_ren_dsts(
                al_cdr(Ds),
                Pfx,
                al_cons([(Pfx ++ xa_air_v_dst_name(al_car(Ds))), xa_air_v_dst_type(al_car(Ds))], Acc)
            )
    end.

%% Rename instructions of a callee block with prefix pfx, stripping instruction facts to nil (preserving attrs).
xa_be_leaf_sp_ren_insts(Is, I, N, Pfx, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Ins = xa_air_v_inst_at(Is, I),
            xa_be_leaf_sp_ren_insts(
                Is,
                al_wrap((I + 1)),
                N,
                Pfx,
                al_cons(xa_air_mk_inst(
                    xa_be_leaf_sp_ren_dsts(xa_air_inst_dsts(Ins), Pfx, nil),
                    xa_air_inst_op(Ins),
                    xa_be_leaf_sp_ren_ops(xa_air_inst_args(Ins), Pfx, nil),
                    nil,
                    xa_air_inst_src(Ins),
                    xa_air_inst_attrs(Ins)
                ), Acc)
            )
    end.

%% Rename a callee terminator with prefix pfx; when join-blk is non-nil (non-tail splice), rewrite `(ret v)` to
%% `(jump join-blk (rename v))`.
xa_be_leaf_sp_ren_term(Tm, Pfx, JoinBlk) ->
    Op = al_str(xa_air_term_op(Tm)),
    Ta = xa_air_term_args(Tm),
    case (is_list(JoinBlk) andalso (Op =:= "ret")) of
        true ->
            xa_air_mk_term(
                "jump",
                [['blk-ref', JoinBlk, xa_be_leaf_sp_ren_ops(Ta, Pfx, nil)]],
                xa_air_term_src(Tm),
                nil
            );
        false ->
            xa_air_mk_term(
                xa_air_term_op(Tm),
                xa_be_leaf_sp_ren_ops(Ta, Pfx, nil),
                xa_air_term_src(Tm),
                xa_air_term_attrs(Tm)
            )
    end.

%% Clone every block of callee into block-record list `(rb ...)` prefixed by pfx under continuation join-blk (nil for
%% tail splice, string for non-tail splice).
xa_be_leaf_sp_clone_callee(Callee, Pfx, JoinBlk) ->
    Blks = xa_air_fn_blocks(Callee),
    xa_be_leaf_sp_clone_blks(Blks, 0, xa_air_v_nblks(Blks), Pfx, JoinBlk, nil).

xa_be_leaf_sp_clone_blks(Blks, B, Nb, Pfx, JoinBlk, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Blk = xa_air_v_blk_at(Blks, B),
            Is = xa_air_blk_insts(Blk),
            xa_be_leaf_sp_clone_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Pfx,
                JoinBlk,
                al_cons(xa_be_leaf_rb_mk(
                    (Pfx ++ xa_air_blk_name(Blk)),
                    xa_be_leaf_sp_ren_params(xa_air_blk_params(Blk), Pfx, nil),
                    xa_be_leaf_sp_ren_insts(Is, 0, xa_air_v_ninsts(Is), Pfx, nil),
                    xa_be_leaf_sp_ren_term(xa_air_blk_term(Blk), Pfx, JoinBlk),
                    xa_air_blk_attrs(Blk)
                ), Acc)
            )
    end.

%% Split instruction list `is` at the first `call` / `call.u`: `(pre call-inst post)` or nil.
xa_be_leaf_sp_split_call(Is, Pre) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_sp_call_op_p(al_str(xa_air_inst_op(al_car(Is))))) of
            true -> [lists:reverse(Pre), al_car(Is), al_cdr(Is)];
            false -> xa_be_leaf_sp_split_call(al_cdr(Is), al_cons(al_car(Is), Pre))
        end
    end.

%% Convert reachable blocks of AIR function fn (under reachability map rblks) to replay block records `(rb ...)`,
%% truncating any block cut by a non-returning call right after that call instruction.
xa_be_leaf_sp_reach_rbs_of(Fn, Rblks) ->
    Blks = xa_air_fn_blocks(Fn),
    xa_be_leaf_sp_reach_rbs_loop(Blks, 0, xa_air_v_nblks(Blks), Rblks, nil).

xa_be_leaf_sp_reach_rbs_loop(Blks, B, Nb, Rblks, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false -> case (not maps:is_key(B, Rblks)) of
            true -> xa_be_leaf_sp_reach_rbs_loop(Blks, al_wrap((B + 1)), Nb, Rblks, Acc);
            false -> Blk = xa_air_v_blk_at(Blks, B),
            Is = xa_air_blk_insts(Blk),
            St = maps:get(B, Rblks, nil),
            Lim = case (St =:= full) of
                true -> xa_air_v_ninsts(Is);
                false -> al_wrap((al_cdr(St) + 1))
            end,
            xa_be_leaf_sp_reach_rbs_loop(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Rblks,
                al_cons(xa_be_leaf_rb_mk(
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    xa_be_leaf_rw_insts_list(Is, 0, Lim, nil),
                    xa_air_blk_term(Blk),
                    xa_air_blk_attrs(Blk)
                ), Acc)
            )
        end
    end.

%% Splice all reachable direct calls/tailcalls in caller using already-spliced reachable callees `smap`: returns
%% `(spliced-fn next-k recs)` or 'fail. Non-returning callees omit dead joins and cut suffixes before scanning.
xa_be_leaf_sp_inline_fn(Caller, Rblks, Smap, Used, K) ->
    Res = xa_be_leaf_sp_scan_blks(xa_be_leaf_sp_reach_rbs_of(Caller, Rblks), Smap, Used, K, nil, nil),
    F1 = xa_be_leaf_sp_build_fn(Caller, al_nth(0, Res)),
    case al_truthy(xa_be_leaf_sp_verify(Caller, F1, al_nth(2, Res))) of
        true -> [F1, al_nth(1, Res), al_nth(2, Res)];
        false -> fail
    end.

%% Process pending block queue `wl`: split non-tail `call`/`call.u` (re-queuing the join block so multiple calls in
%% one block splice sequentially) and rewrite `tailcall`/`tailcall.u`.
xa_be_leaf_sp_scan_blks(Wl, Smap, Used, K, Out, Recs) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> [lists:reverse(Out), K, lists:reverse(Recs)];
        false ->
            B = al_car(Wl),
            Rest = al_cdr(Wl),
            Sp = xa_be_leaf_sp_split_call(xa_be_leaf_rb_insts(B), nil),
            case (not (Sp =:= nil orelse Sp =:= [])) of
                true -> Ci = al_nth(1, Sp),
                As = xa_air_inst_args(Ci),
                Ds = xa_air_inst_dsts(Ci),
                Cn = xa_be_leaf_sp_callee_name(As),
                Cfn = maps:get(Cn, Smap, nil),
                E0 = xa_air_blk_name(xa_air_v_blk_at(xa_air_fn_blocks(Cfn), 0)),
                Pk = xa_be_leaf_sp_next_pfx(K, Used),
                Pfx = al_nth(0, Pk),
                K1 = al_nth(2, Pk),
                Hr = xa_be_leaf_sp_has_ret_p(Cfn),
                Jn = case al_truthy(Hr) of
                    true -> al_nth(1, Pk);
                    false -> nil
                end,
                Top = xa_be_leaf_rb_mk(
                    xa_be_leaf_rb_name(B),
                    xa_be_leaf_rb_params(B),
                    al_nth(0, Sp),
                    xa_air_mk_term("jump", [['blk-ref', (Pfx ++ E0), al_cdr(As)]], xa_air_inst_src(Ci), nil),
                    xa_be_leaf_rb_attrs(B)
                ),
                Cln = xa_be_leaf_sp_clone_callee(Cfn, Pfx, Jn),
                Jb = case al_truthy(Hr) of
                    true ->
                        xa_be_leaf_rb_mk(
                            Jn,
                            xa_be_leaf_sp_dsts_params(Ds, nil),
                            al_nth(2, Sp),
                            xa_be_leaf_rb_term(B),
                            case al_truthy(xa_be_leaf_rw_cold_p(B)) of
                                true -> ["cold"];
                                false -> nil
                            end
                        );
                    false -> nil
                end,
                Rec = [
                    Pfx,
                    Cfn,
                    xa_be_leaf_rb_name(B),
                    al_cdr(As),
                    case al_truthy(Hr) of
                        true -> Jn;
                        false -> 'no-ret'
                    end
                ],
                xa_be_leaf_sp_scan_blks(
                    case al_truthy(Hr) of
                        true -> al_cons(Jb, Rest);
                        false -> Rest
                    end,
                    Smap,
                    Used,
                    K1,
                    xa_rev_prepend(Cln, al_cons(Top, Out)),
                    al_cons(Rec, Recs)
                );
                false -> case al_truthy(xa_be_leaf_sp_tcall_op_p(xa_be_leaf_rw_top(B))) of
                    true -> Tm = xa_be_leaf_rb_term(B),
                    As_1 = xa_air_term_args(Tm),
                    Cn_1 = xa_be_leaf_sp_callee_name(As_1),
                    Cfn_1 = maps:get(Cn_1, Smap, nil),
                    E0_1 = xa_air_blk_name(xa_air_v_blk_at(xa_air_fn_blocks(Cfn_1), 0)),
                    Pk_1 = xa_be_leaf_sp_next_pfx(K, Used),
                    Pfx_1 = al_nth(0, Pk_1),
                    K1_1 = al_nth(2, Pk_1),
                    Top_1 = xa_be_leaf_rb_mk(
                        xa_be_leaf_rb_name(B),
                        xa_be_leaf_rb_params(B),
                        xa_be_leaf_rb_insts(B),
                        xa_air_mk_term("jump", [['blk-ref', (Pfx_1 ++ E0_1), al_cdr(As_1)]], xa_air_term_src(Tm), nil),
                        xa_be_leaf_rb_attrs(B)
                    ),
                    Cln_1 = xa_be_leaf_sp_clone_callee(Cfn_1, Pfx_1, nil),
                    Rec_1 = [Pfx_1, Cfn_1, xa_be_leaf_rb_name(B), al_cdr(As_1), nil],
                    xa_be_leaf_sp_scan_blks(
                        Rest,
                        Smap,
                        Used,
                        K1_1,
                        xa_rev_prepend(Cln_1, al_cons(Top_1, Out)),
                        al_cons(Rec_1, Recs)
                    );
                    false -> xa_be_leaf_sp_scan_blks(Rest, Smap, Used, K, al_cons(B, Out), Recs)
                end
            end
    end.

%% Rebuild AIR-L function from caller header and block-record list rbs (keeping caller effects/caps/attrs verbatim).
xa_be_leaf_sp_build_fn(Caller, Rbs) ->
    Bv = xa_air_list_to_vec(xa_be_leaf_sp_mk_blks(Rbs, 0, nil)),
    F0 = xa_air_mk_fn(
        xa_air_fn_name(Caller),
        xa_air_fn_params(Caller),
        xa_air_fn_rets(Caller),
        xa_air_fn_effects(Caller),
        xa_air_fn_caps(Caller),
        Bv,
        nil,
        nil,
        nil,
        xa_air_fn_attrs(Caller)
    ),
    xa_air_opt_rebuild_fn(F0, Bv).

xa_be_leaf_sp_mk_blks(Rbs, I, Acc) ->
    case (Rbs =:= nil orelse Rbs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Rbs),
            xa_be_leaf_sp_mk_blks(
                al_cdr(Rbs),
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

%% Exact equality of a block's instruction vector `iv` and an expected instruction list `es` (dsts, op, args, attrs).
xa_be_leaf_sp_insts_eq_p(Iv, Es) ->
    xa_be_leaf_sp_insts_eq_loop(Iv, 0, xa_air_v_ninsts(Iv), Es).

xa_be_leaf_sp_insts_eq_loop(Iv, I, N, Es) ->
    case (I >= N) of
        true -> (Es =:= nil orelse Es =:= []);
        false -> case (Es =:= nil orelse Es =:= []) of
            true -> nil;
            false -> case (xa_be_leaf_ub_inst_key(xa_air_v_inst_at(Iv, I)) =:= xa_be_leaf_ub_inst_key(al_car(Es))) of
                true -> xa_be_leaf_sp_insts_eq_loop(Iv, al_wrap((I + 1)), N, al_cdr(Es));
                false -> nil
            end
        end
    end.

%% Exact equality of two raw AIR terminators (op, args, attrs).
xa_be_leaf_sp_raw_term_eq_p(A, B) ->
    ((al_str(xa_air_term_op(A)) =:= al_str(xa_air_term_op(B))) andalso
        (xa_air_term_args(A) =:= xa_air_term_args(B)) andalso
        (xa_air_term_attrs(A) =:= xa_air_term_attrs(B))).

%% Independent post-splice correspondence verifier (Section 3.7): checks exact caller header preservation, size caps,
%% zero remaining calls/tailcalls, well-formed all-reachable reducible CFG, exact presence and instruction/edge
%% correspondence of EVERY splice record and cloned callee block (zero silently skipped missing blocks!), and an
%% independent entry-reachability walk of `caller` establishing an exact bijection between reachable caller/join/clone
%% blocks (pruning ONLY blocks provably unreachable from caller entry or after verified zero-ret calls) and `f`.
xa_be_leaf_sp_verify(Caller, F, Recs) ->
    HdrOk = case (al_str(xa_air_fn_name(F)) =:= al_str(xa_air_fn_name(Caller))) of
        true ->
            case (xa_air_fn_params(F) =:= xa_air_fn_params(Caller)) of
                true ->
                    case (xa_air_fn_rets(F) =:= xa_air_fn_rets(Caller)) of
                        true ->
                            case (xa_air_fn_effects(F) =:= xa_air_fn_effects(Caller)) of
                                true ->
                                    case (xa_air_fn_caps(F) =:= xa_air_fn_caps(Caller)) of
                                        true ->
                                            case (xa_air_fn_attrs(F) =:= xa_air_fn_attrs(Caller)) of
                                                true ->
                                                    case al_truthy(xa_be_leaf_ub_pre_size_ok_p(F)) of
                                                        true ->
                                                            (not al_truthy(xa_be_leaf_fn_has_calls_p(F)));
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
    Cfg = case al_truthy(HdrOk) of
        true -> xa_be_leaf_iv_cfg(F);
        false -> fail
    end,
    case (Cfg =:= fail) of
        true -> nil;
        false ->
            Fblks = xa_air_fn_blocks(F),
            Nf = xa_air_v_nblks(Fblks),
            Cblks = xa_air_fn_blocks(Caller),
            Rpo = xa_be_leaf_iv_rpo(Cfg),
            Pos = xa_be_leaf_iv_rpo_pos(Rpo, 0, #{}),
            Idom = xa_be_leaf_iv_idom(Cfg, Rpo, Pos),
            Bm = xa_be_leaf_ub_blk_index(Fblks, 0, #{}),
            Rv = case ((Nf > 0) andalso
                (xa_air_v_nblks(Cblks) > 0) andalso
                (xa_list_len(Rpo) =:= Nf) andalso
                (xa_air_blk_name(xa_air_v_blk_at(Fblks, 0)) =:= xa_air_blk_name(xa_air_v_blk_at(Cblks, 0))) andalso
                al_truthy(xa_be_leaf_iv_reducible_p(Cfg, Rpo, Pos, Idom))) of
                true -> xa_be_leaf_sp_verify_recs(Recs, Bm, #{}, #{}, #{});
                false -> fail
            end,
            case (Rv =:= fail) of
                true -> nil;
                false -> xa_be_leaf_sp_verify_caller(Caller, F, Bm, al_nth(0, Rv), al_nth(1, Rv), Nf)
            end
    end.

%% Verify every splice record in `recs`: unique `cblk` and `pfx`, call-site entry jump MUST exist in `bm`, callee is
%% call-free with all blocks reachable, `cont` matches callee's reachable `ret` summary, and EVERY cloned callee block
%% MUST exist in `bm` with exact renamed params, instructions, and terminator. Returns `(rmap cseen)` or 'fail.
xa_be_leaf_sp_verify_recs(Recs, Bm, Rmap, Pfxs, Cseen) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> [Rmap, Cseen];
        false ->
            Rec = al_car(Recs),
            Pfx = al_nth(0, Rec),
            Callee = al_nth(1, Rec),
            Cblk = al_nth(2, Rec),
            Cargs = al_nth(3, Rec),
            Cont = al_nth(4, Rec),
            case ((not is_list(Pfx)) orelse
                (not is_list(Cblk)) orelse
                maps:is_key(Pfx, Pfxs) orelse
                maps:is_key(Cblk, Rmap) orelse
                (not maps:is_key(Cblk, Bm)) orelse
                al_truthy(xa_be_leaf_fn_has_calls_p(Callee))) of
                true -> fail;
                false ->
                    Ccfg = xa_be_leaf_iv_cfg(Callee),
                    Cblks = xa_air_fn_blocks(Callee),
                    Nc = xa_air_v_nblks(Cblks),
                    Hr = case (Ccfg =:= fail) of
                        true -> nil;
                        false -> xa_be_leaf_sp_has_ret_p(Callee)
                    end,
                    ContOk = case (Cont =:= nil orelse Cont =:= []) of
                        true -> true;
                        false -> case (Cont =:= 'no-ret') of
                            true -> (not al_truthy(Hr));
                            false -> case is_list(Cont) of
                                true -> case al_truthy(Hr) of true -> maps:is_key(Cont, Bm); false -> nil end;
                                false -> nil
                            end
                        end
                    end,
                    E0 = case (Nc > 0) of
                        true -> xa_air_blk_name(xa_air_v_blk_at(Cblks, 0));
                        false -> nil
                    end,
                    Ctm = xa_air_blk_term(maps:get(Cblk, Bm, nil)),
                    EntryOk = case (not (Ccfg =:= fail)) of
                        true ->
                            case (Nc > 0) of
                                true ->
                                    case (xa_list_len(xa_be_leaf_iv_rpo(Ccfg)) =:= Nc) of
                                        true ->
                                            case al_truthy(ContOk) of
                                                true ->
                                                    ((al_str(xa_air_term_op(Ctm)) =:= "jump") andalso
                                                        (xa_air_term_args(Ctm) =:= [['blk-ref', (Pfx ++ E0), Cargs]]) andalso
                                                        al_null(xa_air_term_attrs(Ctm)));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Cseen1 = case al_truthy(EntryOk) of
                        true -> xa_be_leaf_sp_verify_cblks(Cblks, 0, Nc, Pfx, Cont, Bm, Cseen);
                        false -> fail
                    end,
                    case (Cseen1 =:= fail) of
                        true -> fail;
                        false ->
                            xa_be_leaf_sp_verify_recs(
                                al_cdr(Recs),
                                Bm,
                                al_put(Rmap, Cblk, Rec),
                                al_put(Pfxs, Pfx, true),
                                Cseen1
                            )
                    end
            end
    end.

xa_be_leaf_sp_verify_cblks(Cblks, B, Nb, Pfx, Cont, Bm, Cseen) ->
    case (B >= Nb) of
        true -> Cseen;
        false ->
            Ob = xa_air_v_blk_at(Cblks, B),
            Sn = (Pfx ++ xa_air_blk_name(Ob)),
            Ois = xa_air_blk_insts(Ob),
            Sb = case (maps:is_key(Sn, Bm) andalso (not maps:is_key(Sn, Cseen))) of
                true -> maps:get(Sn, Bm, nil);
                false -> nil
            end,
            case (al_truthy(Sb) andalso
                (xa_air_blk_params(Sb) =:= xa_be_leaf_sp_ren_params(xa_air_blk_params(Ob), Pfx, nil)) andalso
                al_truthy(xa_be_leaf_sp_insts_eq_p(
                    xa_air_blk_insts(Sb),
                    xa_be_leaf_sp_ren_insts(Ois, 0, xa_air_v_ninsts(Ois), Pfx, nil)
                )) andalso
                al_truthy(xa_be_leaf_sp_term_eq_p(xa_air_blk_term(Ob), xa_air_blk_term(Sb), Pfx, Cont))) of
                true -> xa_be_leaf_sp_verify_cblks(Cblks, al_wrap((B + 1)), Nb, Pfx, Cont, Bm, al_put(Cseen, Sn, true));
                false -> fail
            end
    end.

xa_be_leaf_sp_term_eq_p(Ot, St, Pfx, Cont) ->
    Oop = al_str(xa_air_term_op(Ot)),
    Sop = al_str(xa_air_term_op(St)),
    case (Oop =:= "ret") of
        true -> case (Cont =:= nil orelse Cont =:= []) of
            true -> ((Sop =:= "ret") andalso
                (xa_air_term_args(St) =:= xa_be_leaf_sp_ren_ops(xa_air_term_args(Ot), Pfx, nil)) andalso
                (xa_air_term_attrs(St) =:= xa_air_term_attrs(Ot)));
            false -> case is_list(Cont) of
                true -> ((Sop =:= "jump") andalso
                    (xa_air_term_args(St) =:= [['blk-ref', Cont, xa_be_leaf_sp_ren_ops(xa_air_term_args(Ot), Pfx, nil)]]) andalso
                    al_null(xa_air_term_attrs(St)));
                false -> nil
            end
        end;
        false -> ((Oop =:= Sop) andalso
            (xa_be_leaf_sp_ren_ops(xa_air_term_args(Ot), Pfx, nil) =:= xa_air_term_args(St)) andalso
            (xa_air_term_attrs(Ot) =:= xa_air_term_attrs(St)))
    end.

%% Independent reachability walk of `caller` from entry block 0: every reachable caller block, call-site split, join
%% block, post-call instruction sequence, and terminator must exist verbatim in `f`, every splice record in `rmap`
%% must be matched, and the accounted-for blocks (`exp`) must equal the exact block set of `f`.
xa_be_leaf_sp_verify_caller(Caller, F, Bm, Rmap, Cseen, Nf) ->
    Cblks = xa_air_fn_blocks(Caller),
    Obm = xa_be_leaf_ub_blk_index(Cblks, 0, #{}),
    E0 = xa_air_blk_name(xa_air_v_blk_at(Cblks, 0)),
    xa_be_leaf_sp_verify_cwalk([E0], al_put(#{}, E0, true), Obm, Bm, Rmap, Cseen, Cseen, #{}, Nf).

xa_be_leaf_sp_verify_cwalk(Wl, Vis, Obm, Bm, Rmap, Cseen, Exp, Urecs, Nf) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> ((al_len(Urecs) =:= al_len(Rmap)) andalso (al_len(Exp) =:= Nf));
        false ->
            Bn = al_car(Wl),
            Rest = al_cdr(Wl),
            case ((not maps:is_key(Bn, Obm)) orelse
                (not maps:is_key(Bn, Bm)) orelse
                maps:is_key(Bn, Cseen) orelse
                maps:is_key(Bn, Exp)) of
                true -> nil;
                false ->
                    Ob = maps:get(Bn, Obm, nil),
                    Sb = maps:get(Bn, Bm, nil),
                    Ois = xa_air_blk_insts(Ob),
                    case (not (xa_air_blk_params(Sb) =:= xa_air_blk_params(Ob))) of
                        true -> nil;
                        false ->
                            R = xa_be_leaf_sp_verify_blk_chain(
                                Bn,
                                Sb,
                                xa_be_leaf_rw_insts_list(Ois, 0, xa_air_v_ninsts(Ois), nil),
                                xa_air_blk_term(Ob),
                                Bm,
                                Rmap,
                                al_put(Exp, Bn, true),
                                Urecs
                            ),
                            case (R =:= fail) of
                                true -> nil;
                                false ->
                                    Enq = xa_be_leaf_sp_enq_names(al_nth(2, R), Rest, Vis),
                                    xa_be_leaf_sp_verify_cwalk(
                                        al_car(Enq),
                                        al_cdr(Enq),
                                        Obm,
                                        Bm,
                                        Rmap,
                                        Cseen,
                                        al_nth(0, R),
                                        al_nth(1, R),
                                        Nf
                                    )
                            end
                    end
            end
    end.

xa_be_leaf_sp_verify_blk_chain(Cn, Cb, Ois, Otm, Bm, Rmap, Exp, Urecs) ->
    Sp = xa_be_leaf_sp_split_call(Ois, nil),
    case (not (Sp =:= nil orelse Sp =:= [])) of
        true ->
            Pre = al_nth(0, Sp),
            Ci = al_nth(1, Sp),
            Post = al_nth(2, Sp),
            As = xa_air_inst_args(Ci),
            Ds = xa_air_inst_dsts(Ci),
            Rec = case (maps:is_key(Cn, Rmap) andalso (not maps:is_key(Cn, Urecs))) of
                true -> maps:get(Cn, Rmap, nil);
                false -> nil
            end,
            case ((Rec =:= nil orelse Rec =:= []) orelse
                (not al_truthy(xa_be_leaf_sp_insts_eq_p(xa_air_blk_insts(Cb), Pre))) orelse
                (not (is_list(Ds) andalso Ds =/= [])) orelse
                (not al_truthy(xa_be_leaf_sp_dsts_match_rets_p(Ds, xa_air_fn_rets(al_nth(1, Rec))))) orelse
                (not (xa_be_leaf_sp_callee_name(As) =:= al_str(xa_air_fn_name(al_nth(1, Rec))))) orelse
                (not (al_cdr(As) =:= al_nth(3, Rec))) orelse
                al_null(al_nth(4, Rec))) of
                true -> fail;
                false ->
                    Cont = al_nth(4, Rec),
                    Urecs1 = al_put(Urecs, Cn, true),
                    case (Cont =:= 'no-ret') of
                        true -> [Exp, Urecs1, nil];
                        false -> case ((not is_list(Cont)) orelse (not maps:is_key(Cont, Bm)) orelse maps:is_key(Cont, Exp)) of
                            true -> fail;
                            false -> Jb = maps:get(Cont, Bm, nil),
                            case (not (xa_air_blk_params(Jb) =:= xa_be_leaf_sp_dsts_params(Ds, nil))) of
                                true -> fail;
                                false -> xa_be_leaf_sp_verify_blk_chain(Cont, Jb, Post, Otm, Bm, Rmap, al_put(Exp, Cont, true), Urecs1)
                            end
                        end
                    end
            end;
        false ->
            Oop = al_str(xa_air_term_op(Otm)),
            case (not al_truthy(xa_be_leaf_sp_insts_eq_p(xa_air_blk_insts(Cb), Ois))) of
                true -> fail;
                false -> case al_truthy(xa_be_leaf_sp_tcall_op_p(Oop)) of
                    true -> Rec_1 = case (maps:is_key(Cn, Rmap) andalso (not maps:is_key(Cn, Urecs))) of
                        true -> maps:get(Cn, Rmap, nil);
                        false -> nil
                    end,
                    As_1 = xa_air_term_args(Otm),
                    case (al_truthy(Rec_1) andalso
                        al_null(al_nth(4, Rec_1)) andalso
                        (xa_be_leaf_sp_callee_name(As_1) =:= al_str(xa_air_fn_name(al_nth(1, Rec_1)))) andalso
                        (al_cdr(As_1) =:= al_nth(3, Rec_1))) of
                        true -> [Exp, al_put(Urecs, Cn, true), nil];
                        false -> fail
                    end;
                    false -> case (maps:is_key(Cn, Rmap) orelse
                        (not al_truthy(xa_be_leaf_sp_raw_term_eq_p(Otm, xa_air_blk_term(Cb))))) of
                        true -> fail;
                        false -> [Exp, Urecs, xa_be_leaf_rw_ref_names(xa_be_leaf_iv_term_refs(Otm), nil)]
                    end
                end
            end
    end.

xa_be_leaf_sp_enq_names(Ns, Wl, Vis) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> al_cons(Wl, Vis);
        false -> case maps:is_key(al_car(Ns), Vis) of
            true -> xa_be_leaf_sp_enq_names(al_cdr(Ns), Wl, Vis);
            false -> xa_be_leaf_sp_enq_names(al_cdr(Ns), al_cons(al_car(Ns), Wl), al_put(Vis, al_car(Ns), true))
        end
    end.

%% Splice all reachable module-local helpers from `fn-map` into `fn` bottom-up in reverse topological order (Section
%% 3.7): returns `fn` unchanged when `fn` makes no direct calls, the verified spliced `fn-pre` on success, or nil to
%% decline cleanly on any reachable cycle, cap/effect mismatch, multi-value / `ret-guard`, type mismatch, or oversize DAG.
xa_be_leaf_splice_helpers(Fn, FnMap) ->
    case (not al_truthy(xa_be_leaf_fn_has_calls_p(Fn))) of
        true -> Fn;
        false -> case (FnMap =:= nil orelse FnMap =:= []) of
            true -> nil;
            false -> Dag = xa_be_leaf_sp_dag(Fn, FnMap),
            case (Dag =:= fail) of
                true -> nil;
                false ->
                    Topo = al_nth(0, Dag),
                    Sm = al_nth(1, Dag),
                    Rm = al_nth(2, Dag),
                    BmR = al_nth(3, Dag),
                    Fm = al_put(FnMap, al_str(xa_air_fn_name(Fn)), Fn),
                    case (not al_truthy(xa_be_leaf_sp_size_ok_p(Topo, Sm, Rm, BmR, Fm))) of
                        true -> nil;
                        false ->
                            Smap = xa_be_leaf_sp_topo_loop(Topo, Sm, BmR, Fm, xa_be_leaf_sp_all_names(Topo, Fm, nil), 0, #{}),
                            case (Smap =:= fail) of
                                true -> nil;
                                false -> maps:get(al_str(xa_air_fn_name(Fn)), Smap, nil)
                            end
                    end
            end
        end
    end.

%% Walk `topo` bottom-up, pruning unreachable blocks of leaf helpers, splicing each caller's reachable callees
%% (already call-free and reachable-pruned in `smap`), and verifying every step.
xa_be_leaf_sp_topo_loop(Topo, Sm, BmR, Fm, Used, K, Smap) ->
    case (Topo =:= nil orelse Topo =:= []) of
        true -> Smap;
        false ->
            Nm = al_car(Topo),
            F = maps:get(Nm, Fm, nil),
            Ss = maps:get(Nm, Sm, nil),
            Rblks = maps:get(Nm, BmR, nil),
            case (Ss =:= nil orelse Ss =:= []) of
                true ->
                    case (al_len(Rblks) < xa_air_v_nblks(xa_air_fn_blocks(F))) of
                        true ->
                            F1 = xa_be_leaf_sp_build_fn(F, xa_be_leaf_sp_reach_rbs_of(F, Rblks)),
                            case al_truthy(xa_be_leaf_sp_verify(F, F1, nil)) of
                                true -> xa_be_leaf_sp_topo_loop(al_cdr(Topo), Sm, BmR, Fm, Used, K, al_put(Smap, Nm, F1));
                                false -> fail
                            end;
                        false -> xa_be_leaf_sp_topo_loop(al_cdr(Topo), Sm, BmR, Fm, Used, K, al_put(Smap, Nm, F))
                    end;
                false ->
                    R = xa_be_leaf_sp_inline_fn(F, Rblks, Smap, Used, K),
                    case (R =:= fail) of
                        true -> fail;
                        false ->
                            xa_be_leaf_sp_topo_loop(
                                al_cdr(Topo),
                                Sm,
                                BmR,
                                Fm,
                                Used,
                                al_nth(1, R),
                                al_put(Smap, Nm, al_nth(0, R))
                            )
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

