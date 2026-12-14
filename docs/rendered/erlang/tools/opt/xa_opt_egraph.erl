% [Alien pure view (erlang) | 122 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xao_eg_empty/0, xao_eg_next/1, xao_eg_uf/1, xao_eg_raw/1, xao_eg_hcons/1, xao_eg_classes/1, xao_eg_pedges/1, xao_eg_reduced/1, xao_eg_opnids/1, xao_nd_enode/1, xao_nd_expr/1, xao_nd_size/1, xao_nd_pure/1, xao_find/2, xao_list_len_eq_fast/2, xao_canon_args_same_p/2, xao_canon_args_loop/3, xao_canon_enode/2, xao_build_expr_args/5, xao_enode_to_ndata/4, xao_add_opnid/3, xao_add_opnid_lin/3, xao_intern_fresh/5, xao_intern_existing/5, xao_intern_raw/4, xao_special_opaque_head_p/1, xao_add_expr_list/5, xao_add_expr/4, xao_union_roots/4, xao_union/4, xao_flatten_uf_loop/3, xao_maybe_queue_merge/4, xao_rebuild_scan_loop/6, xao_apply_cong_merges/2, xao_build_classes_loop/5, xao_rebuild/1, xao_ematch_pvar/3, xao_ematch_plit/4, xao_ematch_arg_envs/5, xao_ematch_args/4, xao_ematch_app_nids/7, xao_ematch_pat/4, xao_rhs_resolve_args/4, xao_rhs_resolve/3, xao_queue_envs/11, xao_ematch_root_nids/13, xao_ematch_rule_dir/4, xao_comm_swap_p/2, xao_rule_tier/3, xao_dir_literal_keys/2, xao_all_match_literals_p/2, xao_make_dir_rule/9, xao_index_add_dr/4, xao_reverse_map_lists/3, xao_add_cf_ops/1, xao_build_law_index_loop/6, xao_build_law_index/1, xao_ensure_law_index/1, xao_merge_two_dr/3, xao_merge_dr_lists/2, xao_collect_active_dr_lists/4, xao_match_active_drs/7, xao_collect_matches_indexed/3, xao_nd_size_eval/1, xao_scan_min_nid/4, xao_pick_min_nid/2, xao_concretize_env_loop/4, xao_check_cenv_pure_ctx/6, xao_check_cenv_pure/5, xao_check_cenv_reqs_ctx/6, xao_check_cenv_reqs/5, xao_cenv_exprs/4, xao_cenv_has_non_int_ctx_p/6, xao_cenv_has_non_int_p/5, xao_cenv_has_nonfix_typed_ctx_p/6, xao_cenv_has_nonfix_typed_p/4, xao_match_type_ok_ctx_p/8, xao_match_type_ok_p/7, xao_intern_subst_list/6, xao_intern_subst/5, xao_mark_reduced/2, xao_apply_one_match_ctx/8, xao_apply_one_match/7, xao_apply_matches_loop_ctx/9, xao_apply_matches_loop/8, xao_find_num_nid/2, xao_try_fold_nid/6, xao_try_fold_nid_g/7, xao_fold_op_nids/7, xao_const_fold_ops_loop/6, xao_const_fold_pass/4, xao_root_fold_pass/5, xao_root_fold_ops/7, xao_root_fold_nids/8, xao_root_const_opt_loop/3, xao_root_optimal_p/2, xao_sat_loop_ctx/11, xao_sat_loop/10, xao_op_cost/1, xao_compute_costs/1, xao_cost_best_nid/2, xao_extract_args_loop/7, xao_extract_best/6, xao_flip_dir/1, xao_add_adj/5, xao_add_adj_lin/5, xao_build_adj_loop/2, xao_trace_bfs/3, xao_bfs_step/8, xao_bfs_path/3, xao_exprs_of_nids/3, xao_lift_arg_steps/5, xao_expand_cong_args/8, xao_expand_one_edge/5, xao_expand_path/5, xao_explain_nodes/5, xao_prune_steps/2, xao_explain/3, al_toplevel/0]).

%% Construct an empty 8-slot HAMT-backed e-graph state vector.
xao_eg_empty() ->
    al_vec([0, #{}, #{}, #{}, #{}, nil, #{}, #{}]).

%% Return the next fresh e-node ID counter from an e-graph.
% -spec xao_eg_next(list()) -> integer().
xao_eg_next(Eg) ->
    al_at(Eg, 0).

%% Return the union-find parent HAMT from an e-graph.
% -spec xao_eg_uf(list()) -> xao_int_map().
xao_eg_uf(Eg) ->
    al_at(Eg, 1).

%% Return the node-ID to node-data HAMT from an e-graph.
% -spec xao_eg_raw(list()) -> xao_raw_table().
xao_eg_raw(Eg) ->
    al_at(Eg, 2).

%% Return the canonical e-node hash-consing HAMT from an e-graph.
% -spec xao_eg_hcons(list()) -> xao_hcons_map().
xao_eg_hcons(Eg) ->
    al_at(Eg, 3).

%% Return the root class-ID to member node-ID list HAMT from an e-graph.
% -spec xao_eg_classes(list()) -> xao_class_map().
xao_eg_classes(Eg) ->
    al_at(Eg, 4).

%% Return the accumulated proof-edge list recording every union and congruence merge.
% -spec xao_eg_pedges(list()) -> list(list()).
xao_eg_pedges(Eg) ->
    al_at(Eg, 5).

%% Return the HAMT of node IDs marked reduced by directional rewrites (for extraction tie-breaking).
% -spec xao_eg_reduced(list()) -> xao_int_set().
xao_eg_reduced(Eg) ->
    al_at(Eg, 6).

%% Return the operator-indexed HAMT mapping op symbols to canonical node IDs for fast e-matching.
% -spec xao_eg_opnids(list()) -> xao_opnids_map().
xao_eg_opnids(Eg) ->
    al_at(Eg, 7).

%% Return the (leaf ...) or (app op args) e-node shape from a node-data record.
% -spec xao_nd_enode(list()) -> any().
xao_nd_enode(Nd) ->
    al_at(Nd, 0).

%% Return the concrete representative S-expression stored in a node-data record.
% -spec xao_nd_expr(list()) -> any().
xao_nd_expr(Nd) ->
    al_at(Nd, 1).

%% Return the cached AST size stored in a node-data record.
% -spec xao_nd_size(list()) -> integer().
xao_nd_size(Nd) ->
    al_at(Nd, 2).

%% Return the cached purity flag stored in a node-data record.
% -spec xao_nd_pure(list()) -> any().
xao_nd_pure(Nd) ->
    al_at(Nd, 3).

%% Follow union-find parent links in the HAMT to find an e-class's canonical root ID.
% -spec xao_find(integer(), xao_int_map()) -> integer().
xao_find(Cid, Uf) ->
    Par = maps:get(Cid, Uf, nil),
    case (Par =:= nil orelse Par =:= []) of
        true -> Cid;
        false -> xao_find(Par, Uf)
    end.

%% Inline fast-path exact list-length check for arities 0..3 (falling back to `xao-list-len-eq`) used heavily during e-matching.
% -spec xao_list_len_eq_fast(any(), integer()) -> boolean().
xao_list_len_eq_fast(Xs, N) ->
    case (N =:= 2) of
        true -> ((is_list(Xs) andalso Xs =/= []) andalso
            al_pairp(al_cdr(Xs)) andalso
            al_null(al_cdr(al_cdr(Xs))));
        false -> case (N =:= 1) of
            true -> ((is_list(Xs) andalso Xs =/= []) andalso al_null(al_cdr(Xs)));
            false -> case (N =:= 3) of
                true -> ((is_list(Xs) andalso Xs =/= []) andalso
                    al_pairp(al_cdr(Xs)) andalso
                    al_pairp(al_cdr(al_cdr(Xs))) andalso
                    al_null(al_cdr(al_cdr(al_cdr(Xs)))));
                false -> case (N =:= 0) of
                    true -> (Xs =:= nil orelse Xs =:= []);
                    false -> xao_list_len_eq(Xs, N)
                end
            end
        end
    end.

%% Return true when every e-class ID in `args` is already a union-find root, letting e-node canonicalization skip list allocation.
% -spec xao_canon_args_same_p(xao_int_list(), xao_int_map()) -> boolean().
xao_canon_args_same_p(Args, Uf) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false -> case (not maps:is_key(al_car(Args), Uf)) of
            true -> xao_canon_args_same_p(al_cdr(Args), Uf);
            false -> nil
        end
    end.

%% Canonicalize a list of child e-node IDs via union-find lookup.
% -spec xao_canon_args_loop(xao_int_list(), xao_int_map(), xao_int_list()) -> xao_int_list().
xao_canon_args_loop(Args, Uf, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false -> xao_canon_args_loop(al_cdr(Args), Uf, al_cons(xao_find(al_car(Args), Uf), Acc))
    end.

%% Canonicalize common unary and binary nodes in one root pass; retain the original key if nothing changes.
% -spec xao_canon_enode(any(), xao_int_map()) -> any().
xao_canon_enode(Enode, Uf) ->
    case ((al_car(Enode) =:= leaf) orelse (al_len(Uf) =:= 0)) of
        true -> Enode;
        false ->
            Args = al_car(al_cdr(al_cdr(Enode))),
            case (Args =:= nil orelse Args =:= []) of
                true -> Enode;
                false -> case al_null(al_cdr(Args)) of
                    true -> A = al_car(Args),
                    R = xao_find(A, Uf),
                    case (A =:= R) of
                        true -> Enode;
                        false -> [app, al_car(al_cdr(Enode)), [R]]
                    end;
                    false -> case al_null(al_cdr(al_cdr(Args))) of
                        true -> A_1 = al_car(Args),
                        B = al_car(al_cdr(Args)),
                        Ra = xao_find(A_1, Uf),
                        Rb = xao_find(B, Uf),
                        case ((A_1 =:= Ra) andalso (B =:= Rb)) of
                            true -> Enode;
                            false -> [app, al_car(al_cdr(Enode)), [Ra, Rb]]
                        end;
                        false -> case al_truthy(xao_canon_args_same_p(Args, Uf)) of
                            true -> Enode;
                            false -> [app, al_car(al_cdr(Enode)), xao_canon_args_loop(Args, Uf, nil)]
                        end
                    end
                end
            end
    end.

%% Reconstruct argument expressions, total AST size, and combined purity from child node IDs.
% -spec xao_build_expr_args(xao_int_list(), xao_raw_table(), list(any()), integer(), any()) -> {list(any()), integer(), any()}.
xao_build_expr_args(Cids, Rawtbl, AccExprs, AccSz, AllPure) ->
    case (Cids =:= nil orelse Cids =:= []) of
        true -> {values, lists:reverse(AccExprs), AccSz, AllPure};
        false ->
            Nd = maps:get(al_car(Cids), Rawtbl, nil),
            Nsz = xao_nd_size(Nd),
            Np = xao_nd_pure(Nd),
            NextSz = case ((AccSz < 0) orelse (Nsz < 0)) of
                true -> -1;
                false -> al_wrap((AccSz + Nsz))
            end,
            NextP = case ((AllPure =:= nil orelse AllPure =:= []) orelse (Np =:= nil orelse Np =:= [])) of
                true -> nil;
                false -> case ((AllPure =:= lazy) orelse (Np =:= lazy)) of
                    true -> lazy;
                    false -> true
                end
            end,
            xao_build_expr_args(al_cdr(Cids), Rawtbl, al_cons(xao_nd_expr(Nd), AccExprs), NextSz, NextP)
    end.

%% Build a node-data vector (enode, concrete expr, AST size, purity) for a newly interned e-node.
% -spec xao_enode_to_ndata(any(), xao_raw_table(), any(), xao_shadow_set()) -> list().
xao_enode_to_ndata(Enode, Rawtbl, ImpureFns, Shadow) ->
    case (al_car(Enode) =:= leaf) of
        true ->
            V = al_cdr(Enode),
            case (not (is_list(V) andalso V =/= [])) of
                true -> al_vec([Enode, V, 1, true]);
                false -> al_vec([Enode, V, -1, lazy])
            end;
        false ->
            Op = al_nth(1, Enode),
            Cids = al_nth(2, Enode),
            {values, Aexprs, Asz, Apure} = xao_build_expr_args(Cids, Rawtbl, nil, 1, true),
            Expr = al_cons(Op, Aexprs),
            OpPure = case (not (Apure =:= nil orelse Apure =:= [])) of
                true ->
                    case (not maps:is_key(Op, Shadow)) of
                        true ->
                            case (not ((not (ImpureFns =:= nil orelse ImpureFns =:= [])) andalso maps:is_key(Op, ImpureFns))) of
                                true ->
                                    case xao_pure_op_p(Op) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            case ((Op =:= '/') orelse (Op =:= mod)) of
                                                true ->
                                                    case al_truthy(xao_list_len_eq_fast(Aexprs, 2)) of
                                                        true ->
                                                            xao_nonzero_int_lit_p(al_car(al_cdr(Aexprs)));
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
            end,
            Pure = case al_truthy(OpPure) of
                true -> Apure;
                false -> nil
            end,
            al_vec([Enode, Expr, Asz, Pure])
    end.

%% Register a newly interned operator application node ID in the op-indexed HAMT.
% -spec xao_add_opnid(atom(), integer(), xao_opnids_map()) -> xao_opnids_map().
xao_add_opnid(Op, Nid, OpNids) ->
    Old = al_map_get_or(OpNids, Op, nil),
    al_put(OpNids, Op, al_cons(Nid, Old)).

%% Linear-map variant registering an operator node ID during congruence-closure rebuild.
% -spec xao_add_opnid_lin(atom(), integer(), xao_uniq_opnids_map()) -> xao_uniq_opnids_map().
xao_add_opnid_lin(Op, Nid, OpNids) ->
    Old = al_map_get_or(OpNids, Op, nil),
    al_put(OpNids, Op, al_cons(Nid, Old)).

%% Allocate a new e-node ID and singleton e-class when hash-consing finds no canonical match.
% -spec xao_intern_fresh(any(), any(), list(), any(), xao_shadow_set()) -> {integer(), list()}.
xao_intern_fresh(Enode, Cn, Eg, ImpureFns, Shadow) ->
    Nid = xao_eg_next(Eg),
    Nd = xao_enode_to_ndata(Enode, xao_eg_raw(Eg), ImpureFns, Shadow),
    Nraw = al_put(xao_eg_raw(Eg), Nid, Nd),
    Nhc = al_put(xao_eg_hcons(Eg), Cn, Nid),
    Ncls = al_put(xao_eg_classes(Eg), Nid, [Nid]),
    Nop = case (al_car(Enode) =:= app) of
        true -> xao_add_opnid(al_nth(1, Enode), Nid, xao_eg_opnids(Eg));
        false -> xao_eg_opnids(Eg)
    end,
    Neg = al_vec([
        al_wrap((Nid + 1)),
        xao_eg_uf(Eg),
        Nraw,
        Nhc,
        Ncls,
        xao_eg_pedges(Eg),
        xao_eg_reduced(Eg),
        Nop
    ]),
    {values, Nid, Neg}.

%% Reuse an existing hash-consed node ID, or link a congruent concrete term with a 'cong proof edge.
% -spec xao_intern_existing(any(), integer(), list(), any(), xao_shadow_set()) -> {integer(), list()}.
xao_intern_existing(Enode, Oldnid, Eg, ImpureFns, Shadow) ->
    case (al_car(Enode) =:= leaf) of
        true -> {values, Oldnid, Eg};
        false ->
            Rawtbl = xao_eg_raw(Eg),
            Oldnd = maps:get(Oldnid, Rawtbl, nil),
            case (xao_nd_enode(Oldnd) =:= Enode) of
                true -> {values, Oldnid, Eg};
                false ->
                    Nd = xao_enode_to_ndata(Enode, Rawtbl, ImpureFns, Shadow),
                    case (xao_nd_expr(Oldnd) =:= xao_nd_expr(Nd)) of
                        true -> {values, Oldnid, Eg};
                        false ->
                            Nid = xao_eg_next(Eg),
                            Uf = xao_eg_uf(Eg),
                            Root = xao_find(Oldnid, Uf),
                            Nuf = al_put(Uf, Nid, Root),
                            Nraw = al_put(Rawtbl, Nid, Nd),
                            Edge = al_vec([Nid, Oldnid, cong, nil, nil]),
                            Npf = al_cons(Edge, xao_eg_pedges(Eg)),
                            Neg = al_vec([
                                al_wrap((Nid + 1)),
                                Nuf,
                                Nraw,
                                xao_eg_hcons(Eg),
                                xao_eg_classes(Eg),
                                Npf,
                                xao_eg_reduced(Eg),
                                xao_eg_opnids(Eg)
                            ]),
                            {values, Nid, Neg}
                    end
            end
    end.

%% Hash-cons an e-node into the e-graph, recording a congruence proof edge when shapes differ.
% -spec xao_intern_raw(any(), list(), any(), xao_shadow_set()) -> {integer(), list()}.
xao_intern_raw(Enode, Eg, ImpureFns, Shadow) ->
    Cn = xao_canon_enode(Enode, xao_eg_uf(Eg)),
    Hit = al_map_get_or(xao_eg_hcons(Eg), Cn, -1),
    case (Hit >= 0) of
        true -> xao_intern_existing(Enode, Hit, Eg, ImpureFns, Shadow);
        false -> xao_intern_fresh(Enode, Cn, Eg, ImpureFns, Shadow)
    end.

%% Recognize scoping, control, quoting, and mutation forms kept as opaque leaves inside the e-graph.
xao_special_opaque_head_p(Sym) ->
    case Sym of
        quote -> true;
        quasiquote -> true;
        unquote -> true;
        'unquote-splicing' -> true;
        'let' -> true;
        'par-let' -> true;
        'let*' -> true;
        '->>' -> true;
        'pack-dyn' -> true;
        future -> true;
        lambda -> true;
        'mv-let' -> true;
        bind -> true;
        match -> true;
        'recv-match' -> true;
        'if-some' -> true;
        'when-some' -> true;
        'if-match' -> true;
        'when-match' -> true;
        'with-arena' -> true;
        module -> true;
        import -> true;
        'cond' -> true;
        'case' -> true;
        progn -> true;
        while -> true;
        'catch-return' -> true;
        'return-val' -> true;
        setq -> true;
        defvar -> true;
        _ -> nil
    end.

%% Recursively intern a list of argument expressions into the e-graph.
xao_add_expr_list(Args, Eg, ImpureFns, Shadow, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> {values, lists:reverse(Acc), Eg};
        false ->
            {values, Cid, Eg1} = xao_add_expr(al_car(Args), Eg, ImpureFns, Shadow),
            xao_add_expr_list(al_cdr(Args), Eg1, ImpureFns, Shadow, al_cons(Cid, Acc))
    end.

%% Lower a concrete S-expression bottom-up into e-nodes, stopping at opaque or shadowed heads.
xao_add_expr(Expr, Eg, ImpureFns, Shadow) ->
    case ((not (is_list(Expr) andalso Expr =/= [])) orelse
        (not is_atom(al_car(Expr))) orelse
        (not al_truthy(xao_proper_list_p(Expr))) orelse
        al_truthy(xao_special_opaque_head_p(al_car(Expr))) orelse
        maps:is_key(al_car(Expr), Shadow)) of
        true -> xao_intern_raw(al_cons(leaf, Expr), Eg, ImpureFns, Shadow);
        false ->
            Op = al_car(Expr),
            Args = al_cdr(Expr),
            {values, Cids, Eg1} = xao_add_expr_list(Args, Eg, ImpureFns, Shadow, nil),
            xao_intern_raw([app, Op, Cids], Eg1, ImpureFns, Shadow)
    end.

%% Link distinct, already resolved roots without repeating union-find lookups. Keep the lowest root ID.
% -spec xao_union_roots(integer(), integer(), any(), list()) -> list().
xao_union_roots(R1, R2, Edge, Eg) ->
    Uf = xao_eg_uf(Eg),
    Nuf = case (R1 < R2) of
        true -> al_put(Uf, R2, R1);
        false -> al_put(Uf, R1, R2)
    end,
    Npf = al_cons(Edge, xao_eg_pedges(Eg)),
    al_vec([
        xao_eg_next(Eg),
        Nuf,
        xao_eg_raw(Eg),
        xao_eg_hcons(Eg),
        xao_eg_classes(Eg),
        Npf,
        xao_eg_reduced(Eg),
        xao_eg_opnids(Eg)
    ]).

%% Merge congruent nodes unless an earlier merge in the same batch already linked their roots.
% -spec xao_union(integer(), integer(), any(), list()) -> list().
xao_union(U, V, Edge, Eg) ->
    Uf = xao_eg_uf(Eg),
    R1 = xao_find(U, Uf),
    R2 = xao_find(V, Uf),
    case (R1 =:= R2) of
        true -> Eg;
        false -> xao_union_roots(R1, R2, Edge, Eg)
    end.

%% Congruence closure rebuild (HAMT-accelerated, 100% tail-recursive)
%% Compress all union-find parent pointers directly to their canonical roots after congruence closure.
% -spec xao_flatten_uf_loop(xao_int_list(), xao_int_map(), xao_uniq_int_map()) -> xao_uniq_int_map().
xao_flatten_uf_loop(Keys, Uf, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            K = al_car(Keys),
            R = xao_find(K, Uf),
            case (K =:= R) of
                true -> xao_flatten_uf_loop(al_cdr(Keys), Uf, Acc);
                false -> xao_flatten_uf_loop(al_cdr(Keys), Uf, al_put(Acc, K, R))
            end
    end.

%% Enqueue a congruence merge pair when two colliding canonical e-nodes belong to different classes.
% -spec xao_maybe_queue_merge(integer(), integer(), xao_int_map(), list({integer(), integer()})) -> list({integer(), integer()}).
xao_maybe_queue_merge(Kept, Dup, Uf, Merges) ->
    R1 = xao_find(Kept, Uf),
    R2 = xao_find(Dup, Uf),
    case (R1 =:= R2) of
        true -> Merges;
        false -> al_cons(al_cons(Kept, Dup), Merges)
    end.

%% Re-canonicalize old keys, propagating reduced flags and collecting collisions in the same order.
%% Resolving a previously resolved child is equivalent because unions only link roots.
% -spec xao_rebuild_scan_loop(list(any()), xao_hcons_map(), xao_int_map(), xao_uniq_hcons_map(), list({integer(), integer()}), xao_int_set()) -> {xao_hcons_map(), list({integer(), integer()}), xao_int_set()}.
xao_rebuild_scan_loop(Keys, Oldhc, Uf, Newhc, Merges, Red) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> {values, Newhc, Merges, Red};
        false ->
            K = al_car(Keys),
            Nid = maps:get(K, Oldhc, nil),
            Cn = xao_canon_enode(K, Uf),
            Hit = maps:get(Cn, Newhc, nil),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xao_rebuild_scan_loop(al_cdr(Keys), Oldhc, Uf, al_put(Newhc, Cn, Nid), Merges, Red);
                false -> case (Nid < Hit) of
                    true -> Newhc2 = al_put(Newhc, Cn, Nid),
                    Nred = case maps:is_key(Hit, Red) of
                        true -> al_put(Red, Nid, true);
                        false -> Red
                    end,
                    Nmerges = xao_maybe_queue_merge(Nid, Hit, Uf, Merges),
                    xao_rebuild_scan_loop(al_cdr(Keys), Oldhc, Uf, Newhc2, Nmerges, Nred);
                    false -> Nred_1 = case maps:is_key(Nid, Red) of
                        true -> al_put(Red, Hit, true);
                        false -> Red
                    end,
                    Nmerges_1 = xao_maybe_queue_merge(Hit, Nid, Uf, Merges),
                    xao_rebuild_scan_loop(al_cdr(Keys), Oldhc, Uf, Newhc, Nmerges_1, Nred_1)
                end
            end
    end.

%% Union every colliding node pair discovered during rebuild with an explicit 'cong proof edge.
% -spec xao_apply_cong_merges(list({integer(), integer()}), list()) -> list().
xao_apply_cong_merges(Merges, Eg) ->
    case (Merges =:= nil orelse Merges =:= []) of
        true -> Eg;
        false ->
            Mp = al_car(Merges),
            U = al_car(Mp),
            V = al_cdr(Mp),
            Edge = al_vec([U, V, cong, nil, nil]),
            Eg1 = xao_union(U, V, Edge, Eg),
            xao_apply_cong_merges(al_cdr(Merges), Eg1)
    end.

%% Rebuild class and operator buckets directly from canonical keys, keeping their member order.
% -spec xao_build_classes_loop(list(any()), xao_hcons_map(), xao_int_map(), xao_uniq_class_map(), xao_uniq_opnids_map()) -> {xao_class_map(), xao_opnids_map()}.
xao_build_classes_loop(Keys, Hc, Uf, Cls, Opnids) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> {values, Cls, Opnids};
        false ->
            K = al_car(Keys),
            Nid = maps:get(K, Hc, nil),
            Cid = xao_find(Nid, Uf),
            OldC = maps:get(Cid, Cls, nil),
            Ncls = al_put(Cls, Cid, al_cons(Nid, OldC)),
            Nop = case (al_car(K) =:= app) of
                true -> xao_add_opnid_lin(al_car(al_cdr(K)), Nid, Opnids);
                false -> Opnids
            end,
            xao_build_classes_loop(al_cdr(Keys), Hc, Uf, Ncls, Nop)
    end.

%% Restore e-graph hash-cons and congruence invariants iteratively until no new merges occur.
% -spec xao_rebuild(list()) -> list().
xao_rebuild(Eg) ->
    Uf = xao_eg_uf(Eg),
    Hc = xao_eg_hcons(Eg),
    Rawtbl = xao_eg_raw(Eg),
    {values, Newhc, Merges, Nred} = xao_rebuild_scan_loop(maps:keys(Hc), Hc, Uf, #{}, nil, xao_eg_reduced(Eg)),
    Eg1 = al_vec([
        xao_eg_next(Eg),
        Uf,
        Rawtbl,
        Newhc,
        xao_eg_classes(Eg),
        xao_eg_pedges(Eg),
        Nred,
        xao_eg_opnids(Eg)
    ]),
    case (not (Merges =:= nil orelse Merges =:= [])) of
        true -> xao_rebuild(xao_apply_cong_merges(Merges, Eg1));
        false ->
            Flatuf = xao_flatten_uf_loop(maps:keys(Uf), Uf, #{}),
            {values, Ncls, Nop} = xao_build_classes_loop(maps:keys(Newhc), Newhc, Flatuf, #{}, #{}),
            al_vec([xao_eg_next(Eg1), Flatuf, Rawtbl, Newhc, Ncls, xao_eg_pedges(Eg1), Nred, Nop])
    end.

%% E-matching (op-indexed via HAMT op-nids!)
%% Bind or unify a pattern variable against an e-class ID during e-matching.
% -spec xao_ematch_pvar(atom(), integer(), xao_sym_int_map()) -> list(xao_sym_int_map()).
xao_ematch_pvar(V, Cid, Env) ->
    Hit = maps:get(V, Env, nil),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> [al_put(Env, V, Cid)];
        false -> case (Hit =:= Cid) of
            true -> [Env];
            false -> nil
        end
    end.

%% Match a literal leaf pattern against an e-class via hash-cons lookup.
% -spec xao_ematch_plit(any(), integer(), xao_sym_int_map(), list()) -> list(xao_sym_int_map()).
xao_ematch_plit(Val, Cid, Env, Eg) ->
    Hit = al_map_get_or(xao_eg_hcons(Eg), al_cons(leaf, Val), -1),
    case (Hit < 0) of
        true -> nil;
        false -> case (xao_find(Hit, xao_eg_uf(Eg)) =:= Cid) of
            true -> [Env];
            false -> nil
        end
    end.

%% Extend a list of partial match environments against one argument pattern and child e-class.
% -spec xao_ematch_arg_envs(any(), integer(), list(xao_sym_int_map()), list(), list(xao_sym_int_map())) -> list(xao_sym_int_map()).
xao_ematch_arg_envs(Pat, Cid, Envs, Eg, Acc) ->
    case (Envs =:= nil orelse Envs =:= []) of
        true -> Acc;
        false ->
            Hits = xao_ematch_pat(Pat, Cid, al_car(Envs), Eg),
            xao_ematch_arg_envs(Pat, Cid, al_cdr(Envs), Eg, xao_rev_append(Hits, Acc))
    end.

%% E-match a sequence of argument patterns against an e-node's child e-classes.
% -spec xao_ematch_args(list(any()), xao_int_list(), list(xao_sym_int_map()), list()) -> list(xao_sym_int_map()).
xao_ematch_args(Pats, Cids, Envs, Eg) ->
    case ((Pats =:= nil orelse Pats =:= []) andalso (Cids =:= nil orelse Cids =:= [])) of
        true -> Envs;
        false -> case ((Pats =:= nil orelse Pats =:= []) orelse
            (Cids =:= nil orelse Cids =:= []) orelse
            (Envs =:= nil orelse Envs =:= [])) of
            true -> nil;
            false -> case al_null(al_cdr(Envs)) of
                true -> Pat = al_car(Pats),
                Tag = al_car(Pat),
                Env = al_car(Envs),
                Uf = xao_eg_uf(Eg),
                Rc = xao_find(al_car(Cids), Uf),
                case (Tag =:= pvar) of
                    true -> V = al_cdr(Pat),
                    Hit = maps:get(V, Env, nil),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> xao_ematch_args(al_cdr(Pats), al_cdr(Cids), [al_put(Env, V, Rc)], Eg);
                        false -> case (Hit =:= Rc) of
                            true -> xao_ematch_args(al_cdr(Pats), al_cdr(Cids), Envs, Eg);
                            false -> nil
                        end
                    end;
                    false -> case (Tag =:= plit) of
                        true -> Hit_1 = al_map_get_or(xao_eg_hcons(Eg), al_cons(leaf, al_cdr(Pat)), -1),
                        case ((Hit_1 >= 0) andalso (xao_find(Hit_1, Uf) =:= Rc)) of
                            true -> xao_ematch_args(al_cdr(Pats), al_cdr(Cids), Envs, Eg);
                            false -> nil
                        end;
                        false -> Nenvs = xao_ematch_pat(Pat, Rc, Env, Eg),
                        xao_ematch_args(al_cdr(Pats), al_cdr(Cids), Nenvs, Eg)
                    end
                end;
                false -> Rc_1 = xao_find(al_car(Cids), xao_eg_uf(Eg)),
                Nenvs_1 = xao_ematch_arg_envs(al_car(Pats), Rc_1, Envs, Eg, nil),
                xao_ematch_args(al_cdr(Pats), al_cdr(Cids), Nenvs_1, Eg)
            end
        end
    end.

%% Scan member e-nodes of an e-class matching a nested operator application pattern.
% -spec xao_ematch_app_nids(atom(), list(any()), integer(), xao_int_list(), xao_sym_int_map(), list(), list(xao_sym_int_map())) -> list(xao_sym_int_map()).
xao_ematch_app_nids(Op, Pargs, Parglen, Nids, Env, Eg, Acc) ->
    case (Nids =:= nil orelse Nids =:= []) of
        true -> Acc;
        false ->
            Nid = al_car(Nids),
            Enode = xao_nd_enode(maps:get(Nid, xao_eg_raw(Eg), nil)),
            case ((al_car(Enode) =:= app) andalso
                (al_nth(1, Enode) =:= Op) andalso
                al_truthy(xao_list_len_eq_fast(al_nth(2, Enode), Parglen))) of
                true ->
                    Hits = xao_ematch_args(Pargs, al_nth(2, Enode), [Env], Eg),
                    xao_ematch_app_nids(Op, Pargs, Parglen, al_cdr(Nids), Env, Eg, xao_rev_append(Hits, Acc));
                false -> xao_ematch_app_nids(Op, Pargs, Parglen, al_cdr(Nids), Env, Eg, Acc)
            end
    end.

%% E-match a compiled pattern node against an e-class, returning all consistent variable bindings.
% -spec xao_ematch_pat(any(), integer(), xao_sym_int_map(), list()) -> list(xao_sym_int_map()).
xao_ematch_pat(Pat, Cid, Env, Eg) ->
    Tag = al_car(Pat),
    case (Tag =:= pvar) of
        true -> xao_ematch_pvar(al_cdr(Pat), Cid, Env);
        false -> case (Tag =:= plit) of
            true -> xao_ematch_plit(al_cdr(Pat), Cid, Env, Eg);
            false -> case (Tag =:= papp) of
                true -> Op = al_car(al_cdr(Pat)),
                Pargs = al_car(al_cdr(al_cdr(Pat))),
                Nids = al_map_get_or(xao_eg_classes(Eg), Cid, nil),
                case (Nids =:= nil orelse Nids =:= []) of
                    true -> nil;
                    false -> xao_ematch_app_nids(Op, Pargs, xao_proper_list_len(Pargs), Nids, Env, Eg, nil)
                end;
                false -> nil
            end
        end
    end.

%% Look up existing canonical e-class IDs for every argument of a candidate RHS pattern.
% -spec xao_rhs_resolve_args(list(any()), xao_sym_int_map(), list(), xao_int_list()) -> {boolean(), xao_int_list()}.
xao_rhs_resolve_args(Pats, Env, Eg, Acc) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Rc = xao_rhs_resolve(al_car(Pats), Env, Eg),
            case (Rc =:= nil orelse Rc =:= []) of
                true -> [nil];
                false -> xao_rhs_resolve_args(al_cdr(Pats), Env, Eg, al_cons(Rc, Acc))
            end
    end.

%% Check whether a matched rewrite's RHS already exists in the e-graph so redundant matches are skipped.
% -spec xao_rhs_resolve(any(), xao_sym_int_map(), list()) -> any().
xao_rhs_resolve(Repl, Env, Eg) ->
    Tag = al_car(Repl),
    case (Tag =:= pvar) of
        true -> C = al_map_get_or(Env, al_cdr(Repl), -1),
        case (C < 0) of
            true -> nil;
            false -> xao_find(C, xao_eg_uf(Eg))
        end;
        false -> case (Tag =:= plit) of
            true -> Hit = al_map_get_or(xao_eg_hcons(Eg), al_cons(leaf, al_cdr(Repl)), -1),
            case (Hit < 0) of
                true -> nil;
                false -> xao_find(Hit, xao_eg_uf(Eg))
            end;
            false -> case (Tag =:= papp) of
                true -> Ra = xao_rhs_resolve_args(al_nth(2, Repl), Env, Eg, nil),
                case al_null(al_car(Ra)) of
                    true -> nil;
                    false ->
                        Hit_1 = al_map_get_or(xao_eg_hcons(Eg), [app, al_nth(1, Repl), al_cdr(Ra)], -1),
                        case (Hit_1 < 0) of
                            true -> nil;
                            false -> xao_find(Hit_1, xao_eg_uf(Eg))
                        end
                end;
                false -> nil
            end
        end
    end.

%% Match record: (vec cid env pat repl rname dir is-bidi pure-vars int-reqs)
xao_queue_envs(Envs, Cid, Pat, Repl, Rname, Dir, IsBidi, PureVars, Reqs, Eg, Acc) ->
    case (Envs =:= nil orelse Envs =:= []) of
        true -> Acc;
        false ->
            Env = al_car(Envs),
            Rcid = xao_rhs_resolve(Repl, Env, Eg),
            case ((not (Rcid =:= nil orelse Rcid =:= [])) andalso (Rcid =:= Cid)) of
                true -> xao_queue_envs(al_cdr(Envs), Cid, Pat, Repl, Rname, Dir, IsBidi, PureVars, Reqs, Eg, Acc);
                false ->
                    M = al_vec([Cid, Env, Pat, Repl, Rname, Dir, IsBidi, PureVars, Reqs]),
                    xao_queue_envs(
                        al_cdr(Envs),
                        Cid,
                        Pat,
                        Repl,
                        Rname,
                        Dir,
                        IsBidi,
                        PureVars,
                        Reqs,
                        Eg,
                        al_cons(M, Acc)
                    )
            end
    end.

%% Run e-matching from every op-indexed root e-node matching a law's top-level operator.
xao_ematch_root_nids(Nids, Pargs, Parglen, Pat, Repl, Rname, Dir, IsBidi, PureVars, Reqs, EmptyEnv, Eg, Acc) ->
    case (Nids =:= nil orelse Nids =:= []) of
        true -> Acc;
        false ->
            Nid = al_car(Nids),
            Enode = xao_nd_enode(maps:get(Nid, xao_eg_raw(Eg), nil)),
            Args = al_car(al_cdr(al_cdr(Enode))),
            case al_truthy(xao_list_len_eq_fast(Args, Parglen)) of
                true ->
                    Cid = xao_find(Nid, xao_eg_uf(Eg)),
                    Envs = xao_ematch_args(Pargs, Args, [EmptyEnv], Eg),
                    Nacc = xao_queue_envs(Envs, Cid, Pat, Repl, Rname, Dir, IsBidi, PureVars, Reqs, Eg, Acc),
                    xao_ematch_root_nids(
                        al_cdr(Nids),
                        Pargs,
                        Parglen,
                        Pat,
                        Repl,
                        Rname,
                        Dir,
                        IsBidi,
                        PureVars,
                        Reqs,
                        EmptyEnv,
                        Eg,
                        Nacc
                    );
                false ->
                    xao_ematch_root_nids(
                        al_cdr(Nids),
                        Pargs,
                        Parglen,
                        Pat,
                        Repl,
                        Rname,
                        Dir,
                        IsBidi,
                        PureVars,
                        Reqs,
                        EmptyEnv,
                        Eg,
                        Acc
                    )
            end
    end.

%% Collect non-redundant matches, skipping unavailable heads or literals before scanning e-classes.
% -spec xao_ematch_rule_dir(list(), xao_sym_int_map(), list(), xao_shadow_set()) -> list(list()).
xao_ematch_rule_dir(Dr, EmptyEnv, Eg, Shadow) ->
    Pat = al_at(Dr, 2),
    Tag = al_car(Pat),
    Hc = xao_eg_hcons(Eg),
    Repl = al_at(Dr, 3),
    case (Tag =:= papp) of
        true -> Nids = maps:get(al_car(al_cdr(Pat)), xao_eg_opnids(Eg), nil),
        case ((Nids =:= nil orelse Nids =:= []) orelse
            (not al_truthy(xao_all_match_literals_p(al_at(Dr, 10), Hc))) orelse
            (not al_truthy(xao_match_heads_present_p(al_at(Dr, 11), xao_eg_opnids(Eg)))) orelse
            al_truthy(xao_pat_uses_shadow_p(Pat, Shadow)) orelse
            al_truthy(xao_pat_uses_shadow_p(Repl, Shadow))) of
            true -> nil;
            false ->
                xao_ematch_root_nids(
                    Nids,
                    al_car(al_cdr(al_cdr(Pat))),
                    al_at(Dr, 9),
                    Pat,
                    Repl,
                    al_at(Dr, 4),
                    al_at(Dr, 5),
                    al_at(Dr, 6),
                    al_at(Dr, 7),
                    al_at(Dr, 8),
                    EmptyEnv,
                    Eg,
                    nil
                )
        end;
        false -> case (Tag =:= plit) of
            true -> Hit = maps:get(al_cons(leaf, al_cdr(Pat)), Hc, nil),
            case ((Hit =:= nil orelse Hit =:= []) orelse
                al_truthy(xao_pat_uses_shadow_p(Pat, Shadow)) orelse
                al_truthy(xao_pat_uses_shadow_p(Repl, Shadow))) of
                true -> nil;
                false ->
                    Cid = xao_find(Hit, xao_eg_uf(Eg)),
                    xao_queue_envs(
                        [EmptyEnv],
                        Cid,
                        Pat,
                        Repl,
                        al_at(Dr, 4),
                        al_at(Dr, 5),
                        al_at(Dr, 6),
                        al_at(Dr, 7),
                        al_at(Dr, 8),
                        Eg,
                        nil
                    )
            end;
            false -> nil
        end
    end.

%% Detect symmetric binary commutativity laws (op x y) <-> (op y x) to avoid redundant backward matching.
% -spec xao_comm_swap_p(any(), any()) -> boolean().
xao_comm_swap_p(Lhs, Rhs) ->
    case (not ((al_car(Lhs) =:= papp) andalso
        (al_car(Rhs) =:= papp) andalso
        (al_nth(1, Lhs) =:= al_nth(1, Rhs)))) of
        true -> nil;
        false ->
            La = al_nth(2, Lhs),
            Ra = al_nth(2, Rhs),
            case al_truthy(xao_list_len_eq_fast(La, 2)) of
                true ->
                    case al_truthy(xao_list_len_eq_fast(Ra, 2)) of
                        true ->
                            ((al_car(al_nth(0, La)) =:= pvar) andalso
                                (al_car(al_nth(1, La)) =:= pvar) andalso
                                (al_nth(0, La) =:= al_nth(1, Ra)) andalso
                                (al_nth(1, La) =:= al_nth(0, Ra)));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Pre-indexed law bundle (vec 'law-idx op-rules lit-rules rel-ops law-map empty-map):
%% eliminates O(|laws|) scans per saturation iteration while preserving exact rule order.
% -spec xao_rule_tier(boolean(), integer(), integer()) -> integer().
xao_rule_tier(IsBidi, Lsz, Rsz) ->
    case (not al_truthy(IsBidi)) of
        true -> 1;
        false -> case (Rsz =< Lsz) of
            true -> 2;
            false -> 3
        end
    end.

%% Record cheap atomic literal keys that must exist before an application pattern can match.
%% Leave compound literals to the matcher so a precheck cannot force a deep structural lookup.
% -spec xao_dir_literal_keys(list(any()), list(any())) -> list(any()).
xao_dir_literal_keys(Pats, Acc) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> Acc;
        false ->
            P = al_car(Pats),
            case al_car(P) of
                plit -> V = al_cdr(P),
                xao_dir_literal_keys(
                    al_cdr(Pats),
                    case (is_atom(V) orelse is_number(V) orelse (V =:= nil orelse V =:= []) orelse (V =:= true)) of
                        true -> al_cons(al_cons(leaf, V), Acc);
                        false -> Acc
                    end
                );
                papp -> xao_dir_literal_keys(al_cdr(Pats), xao_dir_literal_keys(al_car(al_cdr(al_cdr(P))), Acc));
                _ -> xao_dir_literal_keys(al_cdr(Pats), Acc)
            end
    end.

%% A missing literal prevents all matches; present literals still need the normal class and shadow checks.
% -spec xao_all_match_literals_p(list(any()), xao_hcons_map()) -> boolean().
xao_all_match_literals_p(Keys, Hc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case maps:is_key(al_car(Keys), Hc) of
                true ->
                    xao_all_match_literals_p(al_cdr(Keys), Hc);
                false -> nil
            end
    end.

%% Record operators required by nested application patterns, not heads from the replacement.
% local
% -spec xao_dir_match_heads(list(any()), xao_sym_list()) -> xao_sym_list().
xao_dir_match_heads(Pats, Acc) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> Acc;
        false ->
            P = al_car(Pats),
            case (al_car(P) =:= papp) of
                true ->
                    xao_dir_match_heads(
                        al_cdr(Pats),
                        xao_dir_match_heads(al_car(al_cdr(al_cdr(P))), al_cons(al_car(al_cdr(P)), Acc))
                    );
                false -> xao_dir_match_heads(al_cdr(Pats), Acc)
            end
    end.

%% A nested application cannot match unless its head occurs in some canonical e-node.
% local
% -spec xao_match_heads_present_p(xao_sym_list(), xao_opnids_map()) -> boolean().
xao_match_heads_present_p(Heads, Opnids) ->
    case (Heads =:= nil orelse Heads =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case maps:is_key(al_car(Heads), Opnids) of
                true ->
                    xao_match_heads_present_p(al_cdr(Heads), Opnids);
                false -> nil
            end
    end.

%% Pack one directed rewrite rule with its precomputed arity, literal keys and nested heads.
% -spec xao_make_dir_rule(integer(), integer(), any(), any(), atom(), atom(), boolean(), xao_sym_list(), xao_req_list()) -> list().
xao_make_dir_rule(Ridx, Tier, Pat, Repl, Rname, Dir, IsBidi, PureVars, Reqs) ->
    Pargs = case (al_car(Pat) =:= papp) of
        true -> al_car(al_cdr(al_cdr(Pat)));
        false -> nil
    end,
    al_vec([
        Ridx,
        Tier,
        Pat,
        Repl,
        Rname,
        Dir,
        IsBidi,
        PureVars,
        Reqs,
        xao_proper_list_len(Pargs),
        xao_dir_literal_keys(Pargs, nil),
        xao_dir_match_heads(Pargs, nil)
    ]).

%% Insert a directed rule into the operator-keyed map (for `'papp` patterns) or literal-rule list (for `'plit` patterns) and mark its head op relevant.
% -spec xao_index_add_dr(list(), xao_op_rules_map(), list(list()), xao_sym_set()) -> {xao_op_rules_map(), list(list()), xao_sym_set()}.
xao_index_add_dr(Dr, OpRules, LitRules, RelOps) ->
    Pat = al_at(Dr, 2),
    Tag = al_car(Pat),
    case (Tag =:= papp) of
        true -> Op = al_nth(1, Pat),
        Old = al_map_get_or(OpRules, Op, nil),
        {values, al_put(OpRules, Op, al_cons(Dr, Old)), LitRules, al_put(RelOps, Op, true)};
        false -> case (Tag =:= plit) of
            true -> {values, OpRules, al_cons(Dr, LitRules), RelOps};
            false -> {values, OpRules, LitRules, RelOps}
        end
    end.

%% Reverse every bucket list in `src` into `dst` so indexed rules stay in original declaration order.
% !unique: Dst: (!map k (list v)), -> (!map k (list v))
% -spec xao_reverse_map_lists(list(K), #{K => list(V)}, #{K => list(V)}) -> #{K => list(V)}.
xao_reverse_map_lists(Ks, Src, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false ->
            Key = al_car(Ks),
            xao_reverse_map_lists(
                al_cdr(Ks),
                Src,
                al_put(Dst, Key, lists:reverse(al_map_get_or(Src, Key, nil)))
            )
    end.

%% Seed the relevant-operator map with the constant-foldable fixnum ops (`fx+`, `fx-`, `fx*`) so pure fixnum
%% arithmetic always enters the e-graph.
% -spec xao_add_cf_ops(xao_sym_set()) -> xao_sym_set().
xao_add_cf_ops(M) ->
    al_put(al_put(al_put(M, 'fx+', true), 'fx-', true), 'fx*', true).

%% Compile parsed laws into forward and (for non-swap bidirectional laws) backward directed rules indexed by head operator and law name.
% -spec xao_build_law_index_loop(list(list()), integer(), xao_op_rules_map(), list(list()), xao_sym_set(), xao_uniq_law_map()) -> list().
xao_build_law_index_loop(Laws, Ridx, OpRules, LitRules, RelOps, LawMap) ->
    case (Laws =:= nil orelse Laws =:= []) of
        true ->
            RevOp = xao_reverse_map_lists(maps:keys(OpRules), OpRules, #{}),
            al_vec(['law-idx', RevOp, lists:reverse(LitRules), xao_add_cf_ops(RelOps), LawMap, #{}]);
        false ->
            Law = al_car(Laws),
            Rname = xao_law_name(Law),
            IsBidi = xao_law_bidi(Law),
            Lhs = xao_law_lhs(Law),
            Rhs = xao_law_rhs(Law),
            Lsz = xao_law_lhs_sz(Law),
            Rsz = xao_law_rhs_sz(Law),
            Lm1 = al_put(LawMap, Rname, Law),
            DrFwd = xao_make_dir_rule(
                Ridx,
                xao_rule_tier(IsBidi, Lsz, Rsz),
                Lhs,
                Rhs,
                Rname,
                fwd,
                IsBidi,
                xao_law_fwd_pure(Law),
                xao_law_fwd_reqs(Law)
            ),
            {values, Or1, Lr1, Ro1} = xao_index_add_dr(DrFwd, OpRules, LitRules, RelOps),
            case (al_truthy(IsBidi) andalso (not al_truthy(xao_comm_swap_p(Lhs, Rhs)))) of
                true ->
                    DrBwd = xao_make_dir_rule(
                        al_wrap((Ridx + 1)),
                        xao_rule_tier(true, Rsz, Lsz),
                        Rhs,
                        Lhs,
                        Rname,
                        bwd,
                        true,
                        xao_law_bwd_pure(Law),
                        xao_law_bwd_reqs(Law)
                    ),
                    {values, Or2, Lr2, Ro2} = xao_index_add_dr(DrBwd, Or1, Lr1, Ro1),
                    xao_build_law_index_loop(al_cdr(Laws), al_wrap((Ridx + 2)), Or2, Lr2, Ro2, Lm1);
                false -> xao_build_law_index_loop(al_cdr(Laws), al_wrap((Ridx + 2)), Or1, Lr1, Ro1, Lm1)
            end
    end.

%% Build the `'law-idx` dispatch structure indexing all active laws by head operator, literal patterns, relevant ops, and name.
% -spec xao_build_law_index(list(list())) -> list().
xao_build_law_index(Laws) ->
    xao_build_law_index_loop(Laws, 0, #{}, nil, #{}, #{}).

%% Return `laws` unchanged if already indexed as a `'law-idx` vector, otherwise build the index on demand.
% -spec xao_ensure_law_index(any()) -> list().
xao_ensure_law_index(Laws) ->
    case ((is_tuple(Laws) andalso element(1, Laws) =:= al_vec) andalso (al_at(Laws, 0) =:= 'law-idx')) of
        true -> Laws;
        false -> xao_build_law_index(Laws)
    end.

%% Merge two rule-index-sorted directed-rule lists while preserving deterministic declaration order across operators.
% -spec xao_merge_two_dr(list(list()), list(list()), list(list())) -> list(list()).
xao_merge_two_dr(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xao_rev_append(Acc, B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xao_rev_append(Acc, A);
            false -> case (al_at(al_car(A), 0) < al_at(al_car(B), 0)) of
                true -> xao_merge_two_dr(al_cdr(A), B, al_cons(al_car(A), Acc));
                false -> xao_merge_two_dr(A, al_cdr(B), al_cons(al_car(B), Acc))
            end
        end
    end.

%% K-way fold that merges active per-operator directed-rule lists into one index-ordered stream.
% -spec xao_merge_dr_lists(list(list(list())), list(list())) -> list(list()).
xao_merge_dr_lists(Lists, Acc) ->
    case (Lists =:= nil orelse Lists =:= []) of
        true -> Acc;
        false -> xao_merge_dr_lists(al_cdr(Lists), xao_merge_two_dr(Acc, al_car(Lists), nil))
    end.

%% Gather directed-rule buckets for unshadowed operators actually present in the current e-graph.
% -spec xao_collect_active_dr_lists(xao_sym_list(), xao_op_rules_map(), xao_shadow_set(), list(list(list()))) -> list(list(list())).
xao_collect_active_dr_lists(Ops, OpRules, Shadow, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            Op = al_car(Ops),
            case maps:is_key(Op, Shadow) of
                true -> xao_collect_active_dr_lists(al_cdr(Ops), OpRules, Shadow, Acc);
                false ->
                    Rs = al_map_get_or(OpRules, Op, nil),
                    case (Rs =:= nil orelse Rs =:= []) of
                        true -> xao_collect_active_dr_lists(al_cdr(Ops), OpRules, Shadow, Acc);
                        false -> xao_collect_active_dr_lists(al_cdr(Ops), OpRules, Shadow, al_cons(Rs, Acc))
                    end
            end
    end.

%% Run e-matching over the active directed rules and bucket hits into shrinking (tier 1), neutral (tier 2), and expanding (tier 3) priority queues.
xao_match_active_drs(Drs, EmptyEnv, Eg, Shadow, T1, T2, T3) ->
    case (Drs =:= nil orelse Drs =:= []) of
        true ->
            case ((T1 =:= nil orelse T1 =:= []) andalso
                (T2 =:= nil orelse T2 =:= []) andalso
                (T3 =:= nil orelse T3 =:= [])) of
                true -> nil;
                false -> xao_rev_append(T1, xao_rev_append(T2, lists:reverse(T3)))
            end;
        false ->
            Dr = al_car(Drs),
            Tier = al_at(Dr, 1),
            Hits = xao_ematch_rule_dir(Dr, EmptyEnv, Eg, Shadow),
            case (Hits =:= nil orelse Hits =:= []) of
                true -> xao_match_active_drs(al_cdr(Drs), EmptyEnv, Eg, Shadow, T1, T2, T3);
                false -> case (Tier =:= 1) of
                    true -> xao_match_active_drs(al_cdr(Drs), EmptyEnv, Eg, Shadow, xao_rev_append(Hits, T1), T2, T3);
                    false -> case (Tier =:= 2) of
                        true -> xao_match_active_drs(al_cdr(Drs), EmptyEnv, Eg, Shadow, T1, xao_rev_append(Hits, T2), T3);
                        false -> xao_match_active_drs(al_cdr(Drs), EmptyEnv, Eg, Shadow, T1, T2, xao_rev_append(Hits, T3))
                    end
                end
            end
    end.

%% Collect all tiered e-graph rewrite matches for the current iteration using only literal rules and unshadowed operators present in `eg`.
xao_collect_matches_indexed(LawIdx, Eg, Shadow) ->
    OpRules = al_at(LawIdx, 1),
    LitRules = al_at(LawIdx, 2),
    EmptyEnv = al_at(LawIdx, 5),
    Rlists0 = case (LitRules =:= nil orelse LitRules =:= []) of
        true -> nil;
        false -> [LitRules]
    end,
    Rlists = xao_collect_active_dr_lists(maps:keys(xao_eg_opnids(Eg)), OpRules, Shadow, Rlists0),
    case (Rlists =:= nil orelse Rlists =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Rlists)) of
            true -> xao_match_active_drs(al_car(Rlists), EmptyEnv, Eg, Shadow, nil, nil, nil);
            false -> Merged = xao_merge_dr_lists(al_cdr(Rlists), al_car(Rlists)),
            xao_match_active_drs(Merged, EmptyEnv, Eg, Shadow, nil, nil, nil)
        end
    end.

%% Concretize matched env vars -> smallest AST-size nid in each e-class
xao_nd_size_eval(Nd) ->
    Sz = xao_nd_size(Nd),
    case (Sz >= 0) of
        true -> Sz;
        false -> xao_ast_size(xao_nd_expr(Nd))
    end.

%% Select the smallest AST-size concrete node ID in an e-class (breaking ties by lower ID).
% -spec xao_scan_min_nid(xao_int_list(), integer(), integer(), xao_raw_table()) -> integer().
xao_scan_min_nid(Nids, Bnid, Bsz, Rawtbl) ->
    case (Nids =:= nil orelse Nids =:= []) of
        true -> Bnid;
        false ->
            N = al_car(Nids),
            Sz = xao_nd_size_eval(maps:get(N, Rawtbl, nil)),
            case ((Sz < Bsz) orelse ((Sz =:= Bsz) andalso (N < Bnid))) of
                true -> xao_scan_min_nid(al_cdr(Nids), N, Sz, Rawtbl);
                false -> xao_scan_min_nid(al_cdr(Nids), Bnid, Bsz, Rawtbl)
            end
    end.

%% Pick the minimal-AST concrete representative node ID from an e-class for proof-safe instantiation.
% -spec xao_pick_min_nid(integer(), list()) -> integer().
xao_pick_min_nid(Cid, Eg) ->
    Rcid = xao_find(Cid, xao_eg_uf(Eg)),
    Nids = al_map_get_or(xao_eg_classes(Eg), Rcid, nil),
    case (Nids =:= nil orelse Nids =:= []) of
        true -> Rcid;
        false -> case al_null(al_cdr(Nids)) of
            true -> al_car(Nids);
            false -> Rawtbl = xao_eg_raw(Eg),
            N0 = al_car(Nids),
            xao_scan_min_nid(al_cdr(Nids), N0, xao_nd_size_eval(maps:get(N0, Rawtbl, nil)), Rawtbl)
        end
    end.

%% Map every matched pattern variable from its e-class ID to a minimal concrete node ID.
% -spec xao_concretize_env_loop(xao_sym_list(), xao_sym_int_map(), list(), xao_uniq_sym_int_map()) -> xao_uniq_sym_int_map().
xao_concretize_env_loop(Keys, Env, Eg, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            V = al_car(Keys),
            Cid = maps:get(V, Env, nil),
            Nid = xao_pick_min_nid(Cid, Eg),
            xao_concretize_env_loop(al_cdr(Keys), Env, Eg, al_put(Acc, V, Nid))
    end.

%% Verify cached purity of all concretized pattern variables required pure by a rewrite rule under `tctx`.
% -spec xao_check_cenv_pure_ctx(xao_sym_list(), xao_sym_int_map(), xao_raw_table(), xao_shadow_set(), any(), any()) -> boolean().
xao_check_cenv_pure_ctx(Pvars, Cenv, Rawtbl, Shadow, ImpureFns, Tctx) ->
    case (Pvars =:= nil orelse Pvars =:= []) of
        true -> true;
        false ->
            V = al_car(Pvars),
            Nid = al_map_get_or(Cenv, V, -1),
            case (Nid < 0) of
                true -> nil;
                false ->
                    Nd = maps:get(Nid, Rawtbl, nil),
                    P = xao_nd_pure(Nd),
                    case (P =:= true) of
                        true -> xao_check_cenv_pure_ctx(al_cdr(Pvars), Cenv, Rawtbl, Shadow, ImpureFns, Tctx);
                        false -> case ((P =:= nil orelse P =:= []) andalso (Tctx =:= nil orelse Tctx =:= [])) of
                            true -> nil;
                            false -> case al_truthy(xao_pure_expr_sh_ctx_p(xao_nd_expr(Nd), Shadow, ImpureFns, Tctx)) of
                                true -> xao_check_cenv_pure_ctx(al_cdr(Pvars), Cenv, Rawtbl, Shadow, ImpureFns, Tctx);
                                false -> nil
                            end
                        end
                    end
            end
    end.

%% Verify cached purity of all concretized pattern variables required pure by a rewrite rule.
% -spec xao_check_cenv_pure(xao_sym_list(), xao_sym_int_map(), xao_raw_table(), xao_shadow_set(), any()) -> boolean().
xao_check_cenv_pure(Pvars, Cenv, Rawtbl, Shadow, ImpureFns) ->
    xao_check_cenv_pure_ctx(Pvars, Cenv, Rawtbl, Shadow, ImpureFns, nil).

%% Verify type and totality guards on the concrete expressions chosen for a matched rewrite under `tctx`.
% -spec xao_check_cenv_reqs_ctx(xao_req_list(), xao_sym_int_map(), xao_raw_table(), xao_shadow_set(), xao_sym_any_map(), any()) -> boolean().
xao_check_cenv_reqs_ctx(Reqs, Cenv, Rawtbl, Shadow, IntVars, Tctx) ->
    case (Reqs =:= nil orelse Reqs =:= []) of
        true -> true;
        false ->
            Rq = al_car(Reqs),
            V = al_car(Rq),
            Kind = al_cdr(Rq),
            Nid = al_map_get_or(Cenv, V, -1),
            case (Nid < 0) of
                true -> nil;
                false ->
                    Nd = maps:get(Nid, Rawtbl, nil),
                    case (Nd =:= nil orelse Nd =:= []) of
                        true -> nil;
                        false -> case al_truthy(xao_expr_satisfies_req_ctx_p(xao_nd_expr(Nd), Kind, Shadow, IntVars, Tctx)) of
                            true -> xao_check_cenv_reqs_ctx(al_cdr(Reqs), Cenv, Rawtbl, Shadow, IntVars, Tctx);
                            false -> nil
                        end
                    end
            end
    end.

%% Verify type and totality guards on the concrete expressions chosen for a matched rewrite.
% -spec xao_check_cenv_reqs(xao_req_list(), xao_sym_int_map(), xao_raw_table(), xao_shadow_set(), xao_sym_any_map()) -> boolean().
xao_check_cenv_reqs(Reqs, Cenv, Rawtbl, Shadow, IntVars) ->
    xao_check_cenv_reqs_ctx(Reqs, Cenv, Rawtbl, Shadow, IntVars, nil).

%% Concrete expression of every bound law variable of a concretized e-match.
% -spec xao_cenv_exprs(any(), xao_sym_int_map(), xao_raw_table(), any()) -> any().
xao_cenv_exprs(Ks, Cenv, Rawtbl, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            Nd = maps:get(maps:get(al_car(Ks), Cenv, nil), Rawtbl, nil),
            xao_cenv_exprs(
                al_cdr(Ks),
                Cenv,
                Rawtbl,
                case (Nd =:= nil orelse Nd =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, al_car(Ks), xao_nd_expr(Nd))
                end
            )
    end.

%% Return true if any concretized e-match variable maps to a potentially non-i64 expression under `shadow`, `int-vars`, and `tctx`.
% -spec xao_cenv_has_non_int_ctx_p(any(), xao_sym_int_map(), xao_raw_table(), xao_shadow_set(), xao_sym_any_map(), any()) -> boolean().
xao_cenv_has_non_int_ctx_p(Ks, Cenv, Rawtbl, Shadow, IntVars, Tctx) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false ->
            Nd = maps:get(maps:get(al_car(Ks), Cenv, nil), Rawtbl, nil),
            case ((not (Nd =:= nil orelse Nd =:= [])) andalso
                al_truthy(xao_expr_may_be_non_int_ctx_p(xao_nd_expr(Nd), Shadow, IntVars, Tctx))) of
                true -> true;
                false -> xao_cenv_has_non_int_ctx_p(al_cdr(Ks), Cenv, Rawtbl, Shadow, IntVars, Tctx)
            end
    end.

%% Return true if any concretized e-match variable maps to a potentially non-i64 expression under `shadow` and `int-vars`.
% -spec xao_cenv_has_non_int_p(any(), xao_sym_int_map(), xao_raw_table(), xao_shadow_set(), xao_sym_any_map()) -> boolean().
xao_cenv_has_non_int_p(Ks, Cenv, Rawtbl, Shadow, IntVars) ->
    xao_cenv_has_non_int_ctx_p(Ks, Cenv, Rawtbl, Shadow, IntVars, nil).

%% Return true if any concretized e-match variable mentions an `int`- or `num`-typed value under `shadow` and `tctx`.
% -spec xao_cenv_has_nonfix_typed_ctx_p(any(), xao_sym_int_map(), xao_raw_table(), xao_shadow_set(), xao_sym_any_map(), any()) -> boolean().
xao_cenv_has_nonfix_typed_ctx_p(Ks, Cenv, Rawtbl, Shadow, IntVars, Tctx) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false ->
            Nd = maps:get(maps:get(al_car(Ks), Cenv, nil), Rawtbl, nil),
            case ((not (Nd =:= nil orelse Nd =:= [])) andalso
                al_truthy(xao_expr_has_nonfix_typed_ctx_p(xao_nd_expr(Nd), Shadow, IntVars, Tctx))) of
                true -> true;
                false -> xao_cenv_has_nonfix_typed_ctx_p(al_cdr(Ks), Cenv, Rawtbl, Shadow, IntVars, Tctx)
            end
    end.

%% Return true if any concretized e-match variable mentions an `int`- or `num`-typed value.
% -spec xao_cenv_has_nonfix_typed_p(any(), xao_sym_int_map(), xao_raw_table(), xao_sym_any_map()) -> boolean().
xao_cenv_has_nonfix_typed_p(Ks, Cenv, Rawtbl, IntVars) ->
    xao_cenv_has_nonfix_typed_ctx_p(Ks, Cenv, Rawtbl, #{}, IntVars, nil).

%% E-graph form of xao-law-type-ok-k-ctx-p on the match's concrete expressions under `tctx`, with the same
%% fail-closed T11 exact-int gate in front of the i64 guard.
% -spec xao_match_type_ok_ctx_p(any(), any(), xao_sym_int_map(), xao_raw_table(), xao_shadow_set(), xao_sym_any_map(), any(), any()) -> boolean().
xao_match_type_ok_ctx_p(Rname, Repl, Cenv, Rawtbl, Shadow, IntVars, K, Tctx) ->
    case ((not al_truthy(xao_exact_int_safe_law_p(Rname))) andalso
        al_truthy(xao_cenv_has_nonfix_typed_ctx_p(maps:keys(Cenv), Cenv, Rawtbl, Shadow, IntVars, Tctx))) of
        true -> nil;
        false -> case (al_truthy(xao_i64_law_p(Rname)) andalso
            al_truthy(xao_cenv_has_non_int_ctx_p(maps:keys(Cenv), Cenv, Rawtbl, Shadow, IntVars, Tctx))) of
            true -> nil;
            false -> case (al_truthy(xao_type_narrowing_law_p(Rname)) andalso (K =:= nil orelse K =:= [])) of
                true -> nil;
                false -> case (al_truthy(xao_type_narrowing_law_p(Rname)) orelse
                    (Rname =:= 'if-true') orelse
                    (Rname =:= 'if-false')) of
                    true -> Xenv = xao_cenv_exprs(maps:keys(Cenv), Cenv, Rawtbl, #{}),
                    Res = xao_subst_sexp(Repl, Xenv),
                    case al_truthy(al_car(Res)) of
                        true ->
                            xao_law_type_ok_k_ctx_p(Rname, Xenv, al_cdr(Res), Shadow, IntVars, K, Tctx);
                        false -> nil
                    end;
                    false -> true
                end
            end
        end
    end.

%% E-graph form of xao-law-type-ok-k-p without extra effect/alias context.
% -spec xao_match_type_ok_p(any(), any(), xao_sym_int_map(), xao_raw_table(), xao_shadow_set(), xao_sym_any_map(), any()) -> boolean().
xao_match_type_ok_p(Rname, Repl, Cenv, Rawtbl, Shadow, IntVars, K) ->
    xao_match_type_ok_ctx_p(Rname, Repl, Cenv, Rawtbl, Shadow, IntVars, K, nil).

%% Recursively intern substituted argument patterns into the e-graph.
% -spec xao_intern_subst_list(list(any()), xao_sym_int_map(), list(), any(), xao_shadow_set(), xao_int_list()) -> {xao_int_list(), list()}.
xao_intern_subst_list(Pats, Cenv, Eg, ImpureFns, Shadow, Acc) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> {values, lists:reverse(Acc), Eg};
        false ->
            {values, Cid, Eg1} = xao_intern_subst(al_car(Pats), Cenv, Eg, ImpureFns, Shadow),
            xao_intern_subst_list(al_cdr(Pats), Cenv, Eg1, ImpureFns, Shadow, al_cons(Cid, Acc))
    end.

%% Instantiate and intern a compiled pattern under a concrete node-ID substitution.
% -spec xao_intern_subst(any(), xao_sym_int_map(), list(), any(), xao_shadow_set()) -> {integer(), list()}.
xao_intern_subst(Pat, Cenv, Eg, ImpureFns, Shadow) ->
    Tag = al_car(Pat),
    case (Tag =:= pvar) of
        true -> {values, maps:get(al_cdr(Pat), Cenv, nil), Eg};
        false -> case (Tag =:= plit) of
            true -> xao_intern_raw(al_cons(leaf, al_cdr(Pat)), Eg, ImpureFns, Shadow);
            false -> case (Tag =:= papp) of
                true -> {values, Cids, Eg1} = xao_intern_subst_list(al_nth(2, Pat), Cenv, Eg, ImpureFns, Shadow, nil),
                xao_intern_raw([app, al_nth(1, Pat), Cids], Eg1, ImpureFns, Shadow);
                false -> {values, 0, Eg}
            end
        end
    end.

%% Tag a node's canonical hash-cons entry as reduced so extraction prefers the simplified result on cost ties.
% -spec xao_mark_reduced(integer(), list()) -> list().
xao_mark_reduced(Nid, Eg) ->
    Nd = maps:get(Nid, xao_eg_raw(Eg), nil),
    Cn = xao_canon_enode(xao_nd_enode(Nd), xao_eg_uf(Eg)),
    Target = al_map_get_or(xao_eg_hcons(Eg), Cn, Nid),
    al_vec([
        xao_eg_next(Eg),
        xao_eg_uf(Eg),
        xao_eg_raw(Eg),
        xao_eg_hcons(Eg),
        xao_eg_classes(Eg),
        xao_eg_pedges(Eg),
        al_put(xao_eg_reduced(Eg), Target, true),
        xao_eg_opnids(Eg)
    ]).

%% Guard-check, concretize, intern, and union one e-match under the node cap and effect/alias context `tctx`.
xao_apply_one_match_ctx(M, NodeCap, Eg, ImpureFns, Shadow, IntVars, Rctx, Tctx) ->
    Hardcap = al_wrap((NodeCap * 4)),
    case ((NodeCap =< 0) orelse (xao_eg_next(Eg) >= Hardcap)) of
        true -> {values, nil, Eg};
        false ->
            Cid = xao_find(al_at(M, 0), xao_eg_uf(Eg)),
            Env = al_at(M, 1),
            Pat = al_at(M, 2),
            Repl = al_at(M, 3),
            Rname = al_at(M, 4),
            Dir = al_at(M, 5),
            IsBidi = al_at(M, 6),
            Pvars = al_at(M, 7),
            Reqs = al_at(M, 8),
            Rcid = xao_rhs_resolve(Repl, Env, Eg),
            case ((not (Rcid =:= nil orelse Rcid =:= [])) andalso (Rcid =:= Cid)) of
                true -> {values, nil, Eg};
                false -> case ((Rcid =:= nil orelse Rcid =:= []) andalso (al_len(xao_eg_hcons(Eg)) >= NodeCap)) of
                    true -> {values, nil, Eg};
                    false -> Cenv = xao_concretize_env_loop(maps:keys(Env), Env, Eg, #{}),
                    case (not (al_truthy(xao_check_cenv_pure_ctx(Pvars, Cenv, xao_eg_raw(Eg), Shadow, ImpureFns, Tctx)) andalso
                        al_truthy(xao_check_cenv_reqs_ctx(Reqs, Cenv, xao_eg_raw(Eg), Shadow, IntVars, Tctx)) andalso
                        al_truthy(xao_match_type_ok_ctx_p(
                            Rname,
                            Repl,
                            Cenv,
                            xao_eg_raw(Eg),
                            Shadow,
                            IntVars,
                            case ((not (Rctx =:= nil orelse Rctx =:= [])) andalso
                                (Cid =:= xao_find(al_car(Rctx), xao_eg_uf(Eg)))) of
                                true -> al_cdr(Rctx);
                                false -> nil
                            end,
                            Tctx
                        )))) of
                        true -> {values, nil, Eg};
                        false ->
                            {values, Nidl, Eg1} = xao_intern_subst(Pat, Cenv, Eg, ImpureFns, Shadow),
                            {values, Nidr, Eg2} = xao_intern_subst(Repl, Cenv, Eg1, ImpureFns, Shadow),
                            Eg3 = case al_truthy(IsBidi) of
                                true -> Eg2;
                                false -> xao_mark_reduced(Nidl, Eg2)
                            end,
                            Rl = xao_find(Nidl, xao_eg_uf(Eg3)),
                            Rr = xao_find(Nidr, xao_eg_uf(Eg3)),
                            case (Rl =:= Rr) of
                                true -> {values, nil, Eg3};
                                false ->
                                    Edge = al_vec([Nidl, Nidr, rule, Rname, Dir]),
                                    {values, true, xao_union_roots(Rl, Rr, Edge, Eg3)}
                            end
                    end
                end
            end
    end.

%% Guard-check, concretize, intern, and union one e-match without extra effect/alias context.
xao_apply_one_match(M, NodeCap, Eg, ImpureFns, Shadow, IntVars, Rctx) ->
    xao_apply_one_match_ctx(M, NodeCap, Eg, ImpureFns, Shadow, IntVars, Rctx, nil).

%% Apply a batch of tiered e-matches to the e-graph under `tctx` and report whether any union occurred.
xao_apply_matches_loop_ctx(Matches, NodeCap, Eg, ImpureFns, Shadow, IntVars, Rctx, Tctx, Chg) ->
    case (Matches =:= nil orelse Matches =:= []) of
        true -> {values, Chg, Eg};
        false ->
            {values, Schg, Eg1} = xao_apply_one_match_ctx(al_car(Matches), NodeCap, Eg, ImpureFns, Shadow, IntVars, Rctx, Tctx),
            xao_apply_matches_loop_ctx(
                al_cdr(Matches),
                NodeCap,
                Eg1,
                ImpureFns,
                Shadow,
                IntVars,
                Rctx,
                Tctx,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Schg end
            )
    end.

%% Apply a batch of tiered e-matches to the e-graph and report whether any union occurred.
xao_apply_matches_loop(Matches, NodeCap, Eg, ImpureFns, Shadow, IntVars, Rctx, Chg) ->
    xao_apply_matches_loop_ctx(Matches, NodeCap, Eg, ImpureFns, Shadow, IntVars, Rctx, nil, Chg).

%% Safe constant folding pass inside e-graph saturation
%% Find an exact integer literal leaf node inside an e-class for constant folding.
% -spec xao_find_num_nid(xao_int_list(), xao_raw_table()) -> any().
xao_find_num_nid(Nids, Rawtbl) ->
    case (Nids =:= nil orelse Nids =:= []) of
        true -> nil;
        false ->
            Nid = al_car(Nids),
            Enode = xao_nd_enode(maps:get(Nid, Rawtbl, nil)),
            case ((al_car(Enode) =:= leaf) andalso al_truthy(xao_int_lit_p(al_cdr(Enode)))) of
                true -> Nid;
                false -> xao_find_num_nid(al_cdr(Nids), Rawtbl)
            end
    end.

%% Constant-fold a binary arithmetic e-node when both child classes contain exact integer literals.
% -spec xao_try_fold_nid(atom(), integer(), integer(), list(), any(), xao_shadow_set()) -> {boolean(), list()}.
xao_try_fold_nid(Op, Nid, NodeCap, Eg, ImpureFns, Shadow) ->
    xao_try_fold_nid_g(Op, Nid, NodeCap, Eg, ImpureFns, Shadow, nil).

%% Constant-fold one e-node; gen selects the generic + - * evaluator (root exception only) over the fixnum one.
% -spec xao_try_fold_nid_g(atom(), integer(), integer(), list(), any(), xao_shadow_set(), any()) -> {boolean(), list()}.
xao_try_fold_nid_g(Op, Nid, NodeCap, Eg, ImpureFns, Shadow, Gen) ->
    case ((NodeCap =< 0) orelse
        maps:is_key(Op, Shadow) orelse
        (xao_eg_next(Eg) >= al_wrap((NodeCap * 4)))) of
        true -> {values, nil, Eg};
        false ->
            Enode = xao_nd_enode(maps:get(Nid, xao_eg_raw(Eg), nil)),
            Args = al_nth(2, Enode),
            case (not al_truthy(xao_list_len_eq(Args, 2))) of
                true -> {values, nil, Eg};
                false ->
                    Uf = xao_eg_uf(Eg),
                    Cls = xao_eg_classes(Eg),
                    Rawtbl = xao_eg_raw(Eg),
                    C1 = xao_find(al_nth(0, Args), Uf),
                    C2 = xao_find(al_nth(1, Args), Uf),
                    N1 = xao_find_num_nid(al_map_get_or(Cls, C1, nil), Rawtbl),
                    N2 = xao_find_num_nid(al_map_get_or(Cls, C2, nil), Rawtbl),
                    case ((N1 =:= nil orelse N1 =:= []) orelse (N2 =:= nil orelse N2 =:= [])) of
                        true -> {values, nil, Eg};
                        false ->
                            V1 = xao_nd_expr(maps:get(N1, Rawtbl, nil)),
                            V2 = xao_nd_expr(maps:get(N2, Rawtbl, nil)),
                            Ev = case al_truthy(Gen) of
                                true -> xao_eval_generic_fold(Op, V1, V2);
                                false -> xao_eval_const_fold(Op, V1, V2)
                            end,
                            case al_null(al_car(Ev)) of
                                true -> {values, nil, Eg};
                                false ->
                                    Res = al_cdr(Ev),
                                    Rcid = xao_find(Nid, Uf),
                                    Hit = al_map_get_or(xao_eg_hcons(Eg), al_cons(leaf, Res), -1),
                                    case ((Hit >= 0) andalso (xao_find(Hit, Uf) =:= Rcid)) of
                                        true -> {values, nil, Eg};
                                        false -> case ((Hit < 0) andalso (al_len(xao_eg_hcons(Eg)) >= NodeCap)) of
                                            true -> {values, nil, Eg};
                                            false -> {values, Nidl, Eg1} = xao_intern_raw([app, Op, [N1, N2]], Eg, ImpureFns, Shadow),
                                            {values, Nidr, Eg2} = xao_intern_raw(al_cons(leaf, Res), Eg1, ImpureFns, Shadow),
                                            Eg3 = xao_mark_reduced(Nidl, Eg2),
                                            Rl = xao_find(Nidl, xao_eg_uf(Eg3)),
                                            Rr = xao_find(Nidr, xao_eg_uf(Eg3)),
                                            case (Rl =:= Rr) of
                                                true -> {values, nil, Eg3};
                                                false ->
                                                    Edge = al_vec([Nidl, Nidr, 'const-fold', 'const-fold', fwd]),
                                                    {values, true, xao_union_roots(Rl, Rr, Edge, Eg3)}
                                            end
                                        end
                                    end
                            end
                    end
            end
    end.

%% Attempt constant folding across all e-nodes indexed under one arithmetic operator.
% -spec xao_fold_op_nids(atom(), xao_int_list(), integer(), list(), any(), xao_shadow_set(), boolean()) -> {boolean(), list()}.
xao_fold_op_nids(Op, Nids, NodeCap, Eg, ImpureFns, Shadow, Chg) ->
    case (Nids =:= nil orelse Nids =:= []) of
        true -> {values, Chg, Eg};
        false ->
            {values, Schg, Eg1} = xao_try_fold_nid(Op, al_car(Nids), NodeCap, Eg, ImpureFns, Shadow),
            xao_fold_op_nids(
                Op,
                al_cdr(Nids),
                NodeCap,
                Eg1,
                ImpureFns,
                Shadow,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Schg end
            )
    end.

%% Run constant folding across all foldable unshadowed arithmetic operators.
% -spec xao_const_fold_ops_loop(xao_sym_list(), integer(), list(), any(), xao_shadow_set(), boolean()) -> {boolean(), list()}.
xao_const_fold_ops_loop(Ops, NodeCap, Eg, ImpureFns, Shadow, Chg) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> {values, Chg, Eg};
        false ->
            Op = al_car(Ops),
            Nids = case maps:is_key(Op, Shadow) of
                true -> nil;
                false -> al_map_get_or(xao_eg_opnids(Eg), Op, nil)
            end,
            case (Nids =:= nil orelse Nids =:= []) of
                true -> xao_const_fold_ops_loop(al_cdr(Ops), NodeCap, Eg, ImpureFns, Shadow, Chg);
                false ->
                    {values, Schg, Eg1} = xao_fold_op_nids(Op, Nids, NodeCap, Eg, ImpureFns, Shadow, nil),
                    xao_const_fold_ops_loop(
                        al_cdr(Ops),
                        NodeCap,
                        Eg1,
                        ImpureFns,
                        Shadow,
                        case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Schg end
                    )
            end
    end.

%% Execute one saturation constant-folding pass over the fixnum ops fx+, fx- and fx* (see xao-const-fold-op-p).
% -spec xao_const_fold_pass(integer(), list(), any(), xao_shadow_set()) -> {boolean(), list()}.
xao_const_fold_pass(NodeCap, Eg, ImpureFns, Shadow) ->
    xao_const_fold_ops_loop(['fx+', 'fx-', 'fx*'], NodeCap, Eg, ImpureFns, Shadow, nil).

%% Generic + - * folding restricted to the root e-class of a def body root whose declared return class is i64.
% -spec xao_root_fold_pass(any(), integer(), list(), any(), xao_shadow_set()) -> {boolean(), list()}.
xao_root_fold_pass(Rctx, NodeCap, Eg, ImpureFns, Shadow) ->
    case ((Rctx =:= nil orelse Rctx =:= []) orelse (not (al_cdr(Rctx) =:= i64))) of
        true -> {values, nil, Eg};
        false -> xao_root_fold_ops(['+', '-', '*'], al_car(Rctx), NodeCap, Eg, ImpureFns, Shadow, nil)
    end.

%% Fold the root-class nodes of each unshadowed generic op in turn.
% -spec xao_root_fold_ops(any(), integer(), integer(), list(), any(), xao_shadow_set(), boolean()) -> {boolean(), list()}.
xao_root_fold_ops(Ops, RootNid, NodeCap, Eg, ImpureFns, Shadow, Chg) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> {values, Chg, Eg};
        false ->
            Nids = case maps:is_key(al_car(Ops), Shadow) of
                true -> nil;
                false -> al_map_get_or(xao_eg_opnids(Eg), al_car(Ops), nil)
            end,
            {values, Schg, Eg1} = xao_root_fold_nids(al_car(Ops), Nids, RootNid, NodeCap, Eg, ImpureFns, Shadow, nil),
            xao_root_fold_ops(
                al_cdr(Ops),
                RootNid,
                NodeCap,
                Eg1,
                ImpureFns,
                Shadow,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Schg end
            )
    end.

%% Fold only those nodes of one generic op that sit in the root e-class.
% -spec xao_root_fold_nids(atom(), xao_int_list(), integer(), integer(), list(), any(), xao_shadow_set(), boolean()) -> {boolean(), list()}.
xao_root_fold_nids(Op, Nids, RootNid, NodeCap, Eg, ImpureFns, Shadow, Chg) ->
    case (Nids =:= nil orelse Nids =:= []) of
        true -> {values, Chg, Eg};
        false -> case (xao_find(al_car(Nids), xao_eg_uf(Eg)) =:= xao_find(RootNid, xao_eg_uf(Eg))) of
            true -> {values, Schg, Eg1} = xao_try_fold_nid_g(Op, al_car(Nids), NodeCap, Eg, ImpureFns, Shadow, true),
            xao_root_fold_nids(
                Op,
                al_cdr(Nids),
                RootNid,
                NodeCap,
                Eg1,
                ImpureFns,
                Shadow,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Schg end
            );
            false -> xao_root_fold_nids(Op, al_cdr(Nids), RootNid, NodeCap, Eg, ImpureFns, Shadow, Chg)
        end
    end.

%% Check if an e-class already contains an unreduced leaf node (minimum possible cost).
% -spec xao_root_const_opt_loop(xao_int_list(), xao_raw_table(), xao_int_set()) -> boolean().
xao_root_const_opt_loop(Nids, Rawtbl, Red) ->
    case (Nids =:= nil orelse Nids =:= []) of
        true -> nil;
        false ->
            Nid = al_car(Nids),
            Enode = xao_nd_enode(maps:get(Nid, Rawtbl, nil)),
            case ((al_car(Enode) =:= leaf) andalso (not maps:is_key(Nid, Red))) of
                true -> true;
                false -> xao_root_const_opt_loop(al_cdr(Nids), Rawtbl, Red)
            end
    end.

%% Short-circuit saturation early once the root e-class contains an irreducible leaf.
% -spec xao_root_optimal_p(integer(), list()) -> boolean().
xao_root_optimal_p(RootNid, Eg) ->
    Rcid = xao_find(RootNid, xao_eg_uf(Eg)),
    Nids = al_map_get_or(xao_eg_classes(Eg), Rcid, nil),
    xao_root_const_opt_loop(Nids, xao_eg_raw(Eg), xao_eg_reduced(Eg)).

%% Drive equality saturation under effect/alias context `tctx` until fixed point, leaf optimality, or cap.
xao_sat_loop_ctx(Eg, RootNid, LawIdx, Iter, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, Rctx, Tctx) ->
    case ((MaxIters =< 0) orelse (NodeCap =< 0) orelse (Iter >= MaxIters)) of
        true -> {values, Iter, Eg};
        false -> case al_truthy(xao_root_optimal_p(RootNid, Eg)) of
            true -> {values, Iter, Eg};
            false -> Matches = xao_collect_matches_indexed(LawIdx, Eg, Shadow),
            {values, Fchg0, Eg0} = xao_const_fold_pass(NodeCap, Eg, ImpureFns, Shadow),
            {values, Gchg, Eg1} = xao_root_fold_pass(Rctx, NodeCap, Eg0, ImpureFns, Shadow),
            {values, Mchg, Eg2} = xao_apply_matches_loop_ctx(Matches, NodeCap, Eg1, ImpureFns, Shadow, IntVars, Rctx, Tctx, nil),
            case (not (al_truthy(Fchg0) orelse al_truthy(Gchg) orelse al_truthy(Mchg))) of
                true -> {values, Iter, Eg2};
                false ->
                    Eg3 = xao_rebuild(Eg2),
                    xao_sat_loop_ctx(
                        Eg3,
                        RootNid,
                        LawIdx,
                        al_wrap((Iter + 1)),
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        Shadow,
                        IntVars,
                        Rctx,
                        Tctx
                    )
            end
        end
    end.

%% Drive equality saturation without extra effect/alias context.
xao_sat_loop(Eg, RootNid, LawIdx, Iter, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, Rctx) ->
    xao_sat_loop_ctx(
        Eg,
        RootNid,
        LawIdx,
        Iter,
        MaxIters,
        NodeCap,
        ImpureFns,
        Shadow,
        IntVars,
        Rctx,
        nil
    ).

%% Cost model (scaled x10 so directional reduced tie-break +1 never alters real costs):
%%   leaf/constants: 10 (1)
%%   fxshl/fxshr:    10 (1)
%%   cheap ALU ops:  20 (2) (+, -, fx+, fx-, fxand, fxor, fxxor, not, car, cdr)
%%   general calls:  30 (3)
%%   expensive ops:  40 (4) (fx*, *, /, mod, fx/, fxmod, reverse, append)
xao_op_cost(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= fxshl; AlCase_1 =:= fxshr -> 10;
        AlCase_2 when AlCase_2 =:= '+'; AlCase_2 =:= '-'; AlCase_2 =:= 'fx+'; AlCase_2 =:= 'fx-'; AlCase_2 =:= fxand; AlCase_2 =:= fxor; AlCase_2 =:= fxxor; AlCase_2 =:= 'not'; AlCase_2 =:= car; AlCase_2 =:= cdr -> 20;
        AlCase_3 when AlCase_3 =:= 'fx*'; AlCase_3 =:= '*'; AlCase_3 =:= '/'; AlCase_3 =:= mod; AlCase_3 =:= 'fx/'; AlCase_3 =:= fxmod; AlCase_3 =:= reverse; AlCase_3 =:= append -> 40;
        _ -> 30
    end.

%% Generate packed and sparse relaxation from one class/member traversal.
%% Only cost lookup and updates differ; both preserve tail calls and the node ID tie-break.
% @macro
xao_define_cost_relax(Name, CostType, Packed) ->
    Skip = [Name, 'all-ckeys', ckeys, nids, cid, 0, nil, -1, cls, costs, uf, rawtbl, red, chg, lim],
    Total = case al_truthy(Packed) of
        true -> [[cost, [at, costs, ['fx*', rc, 2]]], [sum, ['fx+', 'cur-acc', cost]]];
        false -> [[entry, [get, costs, rc]], [sum, ['if', [null, entry], -1, ['fx+', 'cur-acc', [car, entry]]]]]
    end,
    Best = case al_truthy(Packed) of
        true -> [[slot, ['fx*', cid, 2]], [cur, [at, costs, slot]], ['best-slot', ['fx+', slot, 1]]];
        false -> [[cur, [get, costs, cid]]]
    end,
    [def, Name, [['all-ckeys', 'xao-int-list'], [ckeys, 'xao-int-list'], [nids, 'xao-int-list'], [cid, i64], ['cur-nid', i64], ['cur-args', 'xao-int-list'], ['cur-acc', i64], [cls, 'xao-class-map'], [costs, CostType], [uf, 'xao-int-map'], [rawtbl, 'xao-raw-table'], [red, 'xao-int-set'], [chg, bool], [lim, i64]], '->', CostType, ['cond', [['not', [null, 'cur-args']], ['let*', ([[rc, ['xao-find', [car, 'cur-args'], uf]]] ++ Total), ['if', case al_truthy(Packed) of
    true -> ['or', ['fx<', cost, 0], ['fx<', sum, 0]];
    false -> ['fx<', sum, 0]
end, Skip, [Name, 'all-ckeys', ckeys, nids, cid, 'cur-nid', [cdr, 'cur-args'], sum, cls, costs, uf, rawtbl, red, chg, lim]]]], [['fx>=', 'cur-acc', 0], ['let*', Best, ['if', case al_truthy(Packed) of
    true ->
        [
            'or',
            ['fx<', cur, 0],
            ['fx<', 'cur-acc', cur],
            ['and', ['fx=', 'cur-acc', cur], ['fx<', 'cur-nid', [at, costs, 'best-slot']]]
        ];
    false ->
        [
            'or',
            [null, cur],
            ['fx<', 'cur-acc', [car, cur]],
            ['and', ['fx=', 'cur-acc', [car, cur]], ['fx<', 'cur-nid', [cdr, cur]]]
        ]
end, case al_truthy(Packed) of
    true -> ['let', [[[c1, '!i64-vec'], [put, costs, slot, 'cur-acc']]], [Name, 'all-ckeys', ckeys, nids, cid, 0, nil, -1, cls, [put, c1, 'best-slot', 'cur-nid'], uf, rawtbl, red, true, lim]];
    false -> [Name, 'all-ckeys', ckeys, nids, cid, 0, nil, -1, cls, [put, costs, cid, [cons, 'cur-acc', 'cur-nid']], uf, rawtbl, red, true, lim]
end, Skip]]], [['not', [null, nids]], ['let*', [[nid, [car, nids]], [enode, ['xao-nd-enode', [get, rawtbl, nid]]], [pen, ['if', [has, red, nid], 1, 0]]], ['if', [eq, [car, enode], [quote, leaf]], [Name, 'all-ckeys', ckeys, [cdr, nids], cid, nid, nil, ['fx+', 10, pen], cls, costs, uf, rawtbl, red, chg, lim], ['let', [[base, ['fx+', ['xao-op-cost', [cadr, enode]], pen]]], [Name, 'all-ckeys', ckeys, [cdr, nids], cid, nid, [car, [cddr, enode]], base, cls, costs, uf, rawtbl, red, chg, lim]]]]], [['not', [null, ckeys]], ['let', [[ncid, [car, ckeys]]], [Name, 'all-ckeys', [cdr, ckeys], [get, cls, ncid], ncid, 0, nil, -1, cls, costs, uf, rawtbl, red, chg, lim]]], [['or', [null, chg], ['fx<=', lim, 1]], costs], [true, [Name, 'all-ckeys', 'all-ckeys', nil, 0, 0, nil, -1, cls, costs, uf, rawtbl, red, nil, ['fx-', lim, 1]]]]].

%% Use two packed slots per node ID for ordinary graphs; keep a sparse fallback for large inputs.
% -spec xao_compute_costs(list()) -> any().
xao_compute_costs(Eg) ->
    Cls = xao_eg_classes(Eg),
    Ckeys = maps:keys(Cls),
    Lim = al_wrap((al_len(Cls) + 2)),
    N = xao_eg_next(Eg),
    Uf = xao_eg_uf(Eg),
    Raw = xao_eg_raw(Eg),
    Red = xao_eg_reduced(Eg),
    case (N > 65536) of
        true -> xao_cost_relax_sparse(Ckeys, Ckeys, nil, 0, 0, nil, -1, Cls, #{}, Uf, Raw, Red, nil, Lim);
        false ->
            Costs = al_vec(lists:duplicate(al_wrap((N * 2)), -1)),
            xao_cost_relax_all(Ckeys, Ckeys, nil, 0, 0, nil, -1, Cls, Costs, Uf, Raw, Red, nil, Lim)
    end.

%% Read the chosen node from either representation, or -1 when no candidate resolved.
% -spec xao_cost_best_nid(any(), integer()) -> integer().
xao_cost_best_nid(Costs, Cid) ->
    case (is_tuple(Costs) andalso element(1, Costs) =:= al_vec) of
        true ->
            Slot = al_wrap((al_wrap((Cid * 2)) + 1)),
            case (Slot < al_len(Costs)) of
                true -> al_at(Costs, Slot);
                false -> -1
            end;
        false ->
            Entry = maps:get(Cid, Costs, nil),
            case (Entry =:= nil orelse Entry =:= []) of
                true -> -1;
                false -> al_cdr(Entry)
            end
    end.

%% Cycle-safe recursive extraction (interns best concrete node into eg for explanation)
%% Recursively extract optimal concrete child node IDs for an extracted operator application.
% -spec xao_extract_args_loop(xao_int_list(), any(), list(), xao_int_set(), any(), xao_shadow_set(), xao_int_list()) -> {xao_int_list(), list()}.
xao_extract_args_loop(Args, Costs, Eg, Vis, ImpureFns, Shadow, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> {values, lists:reverse(Acc), Eg};
        false ->
            {values, Bcid, Eg1} = xao_extract_best(al_car(Args), Costs, Eg, Vis, ImpureFns, Shadow),
            xao_extract_args_loop(al_cdr(Args), Costs, Eg1, Vis, ImpureFns, Shadow, al_cons(Bcid, Acc))
    end.

%% Extract a cycle-safe minimum-cost concrete node from an e-class and intern it for proof explanation.
% -spec xao_extract_best(integer(), any(), list(), xao_int_set(), any(), xao_shadow_set()) -> {integer(), list()}.
xao_extract_best(Cid, Costs, Eg, Vis, ImpureFns, Shadow) ->
    Rcid = xao_find(Cid, xao_eg_uf(Eg)),
    Bnid = xao_cost_best_nid(Costs, Rcid),
    case ((Bnid < 0) orelse maps:is_key(Rcid, Vis)) of
        true -> {values, xao_pick_min_nid(Rcid, Eg), Eg};
        false ->
            Nd = maps:get(Bnid, xao_eg_raw(Eg), nil),
            case (Nd =:= nil orelse Nd =:= []) of
                true -> {values, xao_pick_min_nid(Rcid, Eg), Eg};
                false ->
                    Enode = xao_nd_enode(Nd),
                    case (al_car(Enode) =:= leaf) of
                        true -> {values, Bnid, Eg};
                        false ->
                            Vis2 = al_put(Vis, Rcid, true),
                            {values, Bcids, Eg1} = xao_extract_args_loop(al_nth(2, Enode), Costs, Eg, Vis2, ImpureFns, Shadow, nil),
                            xao_intern_raw([app, al_nth(1, Enode), Bcids], Eg1, ImpureFns, Shadow)
                    end
            end
    end.

%% Spanning-forest proof explanation (HAMT adjacency + BFS + general N-ary congruence lifting)
%% Invert a rule direction ('fwd <-> 'bwd) when traversing a proof edge in reverse.
% -spec xao_flip_dir(atom()) -> atom().
xao_flip_dir(Dir) ->
    case (Dir =:= fwd) of
        true -> bwd;
        false -> fwd
    end.

%% Add a directed edge entry to the proof-graph adjacency map.
% -spec xao_add_adj(integer(), integer(), boolean(), list(), xao_adj_map()) -> xao_adj_map().
xao_add_adj(U, V, FwdP, Edge, Adj) ->
    Old = al_map_get_or(Adj, U, nil),
    al_put(Adj, U, al_cons(al_vec([V, FwdP, Edge]), Old)).

%% Linear-map variant adding a directed edge entry while constructing the proof-graph adjacency table.
% -spec xao_add_adj_lin(integer(), integer(), boolean(), list(), xao_uniq_adj_map()) -> xao_uniq_adj_map().
xao_add_adj_lin(U, V, FwdP, Edge, Adj) ->
    Old = al_map_get_or(Adj, U, nil),
    al_put(Adj, U, al_cons(al_vec([V, FwdP, Edge]), Old)).

%% Build an undirected adjacency HAMT from all recorded rule, const-fold, and congruence proof edges.
% -spec xao_build_adj_loop(list(list()), xao_uniq_adj_map()) -> xao_uniq_adj_map().
xao_build_adj_loop(Pf, Adj) ->
    case (Pf =:= nil orelse Pf =:= []) of
        true -> Adj;
        false ->
            Edge = al_car(Pf),
            U = al_at(Edge, 0),
            V = al_at(Edge, 1),
            Adj1 = xao_add_adj_lin(U, V, true, Edge, Adj),
            Adj2 = xao_add_adj_lin(V, U, nil, Edge, Adj1),
            xao_build_adj_loop(al_cdr(Pf), Adj2)
    end.

%% Reconstruct the shortest proof-edge path from BFS parent pointers.
% -spec xao_trace_bfs(integer(), xao_bfs_par_map(), list({boolean(), list()})) -> list({boolean(), list()}).
xao_trace_bfs(Node, Par, Acc) ->
    Hit = maps:get(Node, Par, nil),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> Acc;
        false -> xao_trace_bfs(al_car(Hit), Par, al_cons(al_cdr(Hit), Acc))
    end.

%% Two-stack BFS loop over the e-graph proof adjacency graph to find a shortest rewrite witness path from source to extracted e-node.
% -spec xao_bfs_step(list(list()), integer(), xao_int_list(), xao_int_list(), integer(), xao_adj_map(), xao_uniq_int_set(), xao_uniq_bfs_par_map()) -> list({boolean(), list()}).
xao_bfs_step(Nbrs, Cur, Qfront, Qback, Dst, Adj, Vis, Par) ->
    case (not (Nbrs =:= nil orelse Nbrs =:= [])) of
        true -> Rec = al_car(Nbrs),
        Nb = al_at(Rec, 0),
        case maps:is_key(Nb, Vis) of
            true -> xao_bfs_step(al_cdr(Nbrs), Cur, Qfront, Qback, Dst, Adj, Vis, Par);
            false ->
                Nvis = al_put(Vis, Nb, true),
                Steprec = [Cur | al_cons(al_at(Rec, 1), al_at(Rec, 2))],
                Npar = al_put(Par, Nb, Steprec),
                case (Nb =:= Dst) of
                    true -> xao_trace_bfs(Dst, Npar, nil);
                    false -> xao_bfs_step(al_cdr(Nbrs), Cur, Qfront, al_cons(Nb, Qback), Dst, Adj, Nvis, Npar)
                end
        end;
        false -> case (not (Qfront =:= nil orelse Qfront =:= [])) of
            true -> Ncur = al_car(Qfront),
            xao_bfs_step(al_map_get_or(Adj, Ncur, nil), Ncur, al_cdr(Qfront), Qback, Dst, Adj, Vis, Par);
            false -> case (not (Qback =:= nil orelse Qback =:= [])) of
                true -> Nf = lists:reverse(Qback),
                xao_bfs_step(al_map_get_or(Adj, al_car(Nf), nil), al_car(Nf), al_cdr(Nf), nil, Dst, Adj, Vis, Par);
                false -> nil
            end
        end
    end.

%% Find a shortest sequence of proof edges connecting two node IDs in the proof forest.
% -spec xao_bfs_path(integer(), integer(), xao_adj_map()) -> list({boolean(), list()}).
xao_bfs_path(Src, Dst, Adj) ->
    case (Src =:= Dst) of
        true -> nil;
        false ->
            V0 = al_put(#{}, Src, true),
            xao_bfs_step(al_map_get_or(Adj, Src, nil), Src, nil, nil, Dst, Adj, V0, #{})
    end.

%% Resolve a list of e-node IDs to their concrete S-expressions for congruence step lifting.
xao_exprs_of_nids(Nids, Rawtbl, Acc) ->
    case (Nids =:= nil orelse Nids =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xao_exprs_of_nids(
                al_cdr(Nids),
                Rawtbl,
                al_cons(xao_nd_expr(maps:get(al_car(Nids), Rawtbl, nil)), Acc)
            )
    end.

%% Lift sub-expression rewrite steps into an enclosing N-ary operator application context.
xao_lift_arg_steps(Op, RevPrefix, Suffix, Steps, Acc) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            St = al_car(Steps),
            Sfrom = al_nth(0, St),
            Sto = al_nth(1, St),
            Srule = al_nth(2, St),
            Sdir = al_nth(3, St),
            Nfrom = al_cons(Op, xao_rev_append(RevPrefix, al_cons(Sfrom, Suffix))),
            Nto = al_cons(Op, xao_rev_append(RevPrefix, al_cons(Sto, Suffix))),
            xao_lift_arg_steps(Op, RevPrefix, Suffix, al_cdr(Steps), al_cons([Nfrom, Nto, Srule, Sdir], Acc))
    end.

%% Lift only changed arguments, carrying a reversed output list so each lifted step is appended once.
xao_expand_cong_args(Op, ARem, BRem, RevPrefix, Adj, Rawtbl, Depth, RevSteps) ->
    case ((ARem =:= nil orelse ARem =:= []) orelse (BRem =:= nil orelse BRem =:= [])) of
        true -> lists:reverse(RevSteps);
        false ->
            Ai = al_car(ARem),
            Bi = al_car(BRem),
            TailA = al_cdr(ARem),
            TailB = al_cdr(BRem),
            Sub = xao_explain_nodes(Ai, Bi, Adj, Rawtbl, al_wrap((Depth - 1))),
            Next = case (Sub =:= nil orelse Sub =:= []) of
                true -> RevSteps;
                false ->
                    xao_rev_append(
                        xao_lift_arg_steps(Op, RevPrefix, xao_exprs_of_nids(TailA, Rawtbl, nil), Sub, nil),
                        RevSteps
                    )
            end,
            Bexpr = xao_nd_expr(maps:get(Bi, Rawtbl, nil)),
            xao_expand_cong_args(Op, TailA, TailB, al_cons(Bexpr, RevPrefix), Adj, Rawtbl, Depth, Next)
    end.

%% Expand one proof-forest edge into concrete rewrite steps (direct rule/fold or congruence expansion).
xao_expand_one_edge(FwdP, Edge, Adj, Rawtbl, Depth) ->
    Kind = al_at(Edge, 2),
    U = al_at(Edge, 0),
    V = al_at(Edge, 1),
    case ((Kind =:= rule) orelse (Kind =:= 'const-fold')) of
        true ->
            Src = case al_truthy(FwdP) of
                true -> U;
                false -> V
            end,
            Dst = case al_truthy(FwdP) of
                true -> V;
                false -> U
            end,
            Rname = al_at(Edge, 3),
            Dir = case al_truthy(FwdP) of
                true -> al_at(Edge, 4);
                false -> xao_flip_dir(al_at(Edge, 4))
            end,
            Tu = xao_nd_expr(maps:get(Src, Rawtbl, nil)),
            Tv = xao_nd_expr(maps:get(Dst, Rawtbl, nil)),
            case (Tu =:= Tv) of
                true -> nil;
                false -> [[Tu, Tv, Rname, Dir]]
            end;
        false ->
            N1 = case al_truthy(FwdP) of
                true -> U;
                false -> V
            end,
            N2 = case al_truthy(FwdP) of
                true -> V;
                false -> U
            end,
            E1 = xao_nd_enode(maps:get(N1, Rawtbl, nil)),
            E2 = xao_nd_enode(maps:get(N2, Rawtbl, nil)),
            case ((al_car(E1) =:= app) andalso (al_car(E2) =:= app)) of
                true -> xao_expand_cong_args(al_nth(1, E1), al_nth(2, E1), al_nth(2, E2), nil, Adj, Rawtbl, Depth, nil);
                false -> nil
            end
    end.

%% Flatten proof edges in order without re-copying the accumulated prefix on each edge.
xao_expand_path(Path, Adj, Rawtbl, Depth, RevSteps) ->
    case (Path =:= nil orelse Path =:= []) of
        true -> lists:reverse(RevSteps);
        false ->
            Rec = al_car(Path),
            Sub = xao_expand_one_edge(al_car(Rec), al_cdr(Rec), Adj, Rawtbl, Depth),
            xao_expand_path(al_cdr(Path), Adj, Rawtbl, Depth, xao_rev_append(Sub, RevSteps))
    end.

%% Generate an equational rewrite step sequence between two e-node IDs up to a recursion depth cap.
xao_explain_nodes(U, V, Adj, Rawtbl, Depth) ->
    case ((U =:= V) orelse (Depth =< 0)) of
        true -> nil;
        false ->
            Tu = xao_nd_expr(maps:get(U, Rawtbl, nil)),
            Tv = xao_nd_expr(maps:get(V, Rawtbl, nil)),
            case (Tu =:= Tv) of
                true -> nil;
                false ->
                    Path = xao_bfs_path(U, V, Adj),
                    xao_expand_path(Path, Adj, Rawtbl, Depth, nil)
            end
    end.

%% Record each step's destination expression mapped to its latest `(index . tail)` for O(K) cycle pruning.
% local
% -spec xao_index_step_tails(any(), integer(), any()) -> any().
xao_index_step_tails(Steps, Idx, Acc) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> Acc;
        false ->
            St = al_car(Steps),
            xao_index_step_tails(
                al_cdr(Steps),
                al_wrap((Idx + 1)),
                al_put(Acc, al_nth(1, St), al_cons(Idx, al_cdr(Steps)))
            )
    end.

%% Single-pass O(K) loop excision jumping directly past the last step that returns to `src`.
% local
% -spec xao_prune_steps_indexed(any(), integer(), any(), any()) -> any().
xao_prune_steps_indexed(Steps, Idx, LastTail, Acc) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            St = al_car(Steps),
            Hit = al_map_get_or(LastTail, al_nth(0, St), nil),
            case ((not (Hit =:= nil orelse Hit =:= [])) andalso (al_car(Hit) >= Idx)) of
                true -> xao_prune_steps_indexed(al_cdr(Hit), al_wrap((al_car(Hit) + 1)), LastTail, Acc);
                false -> xao_prune_steps_indexed(al_cdr(Steps), al_wrap((Idx + 1)), LastTail, al_cons(St, Acc))
            end
    end.

%% Excise redundant rewrite loops from a generated proof step chain in O(K) time.
xao_prune_steps(Steps, Acc) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> lists:reverse(Acc);
        false -> xao_prune_steps_indexed(Steps, 0, xao_index_step_tails(Steps, 0, #{}), Acc)
    end.

%% Extract a pruned, shortest-path equational proof certificate between original and extracted e-nodes.
xao_explain(Src, Dst, Eg) ->
    Adj = xao_build_adj_loop(xao_eg_pedges(Eg), #{}),
    Rawsteps = xao_explain_nodes(Src, Dst, Adj, xao_eg_raw(Eg), 64),
    xao_prune_steps(Rawsteps, nil).

al_toplevel() ->
    xao_define_cost_relax('xao-cost-relax-all', '!i64-vec', true),
    xao_define_cost_relax('xao-cost-relax-sparse', 'xao-uniq-sparse-costs', nil).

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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

