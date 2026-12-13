% [Alien pure view (erlang) | 214 fns, 0 structs | 5 effectful]
% effects: sys-exec=2
-module(alien_mod).
-export([xa_be_wasm_scfg_emit_inlif/6, xa_be_wasm_scfg_plan/3, xa_be_wasm_scfg_depth/4, xa_be_wasm_scfg_open_blks/3, xa_be_wasm_scfg_close_loops/4, xa_be_wasm_scfg_emit_body/3, xa_be_wasm_scfg_selftest_cli/0, xa_be_wasm_may_grow_p/2, xa_be_wasm_lh_add_params/2, xa_be_wasm_lh_sar3_zero/3, xa_be_wasm_lh_inv_p/4, xa_be_wasm_lh_match_idx/6, xa_be_wasm_lh_collect_chain/14, xa_be_wasm_lh_collect_insts/14, xa_be_wasm_lh_mark_skip/2, xa_be_wasm_lhoist_scale/3, xa_be_wasm_lhoist_push_ivmax/7, xa_be_wasm_mchk_plan/7, xa_be_wasm_inline_mem_p/3, xa_be_wasm_chk_limit_fx/3, xa_be_wasm_addr_inline/6, xa_be_wasm_addrx_inline/8, xa_be_wasm_emit_load_opt/6, xa_be_wasm_emit_store_opt/6, xa_be_wasm_emit_loadx_opt/6, xa_be_wasm_emit_storex_opt/6, xa_be_wasm_emit_call_inline/5, xa_be_wasm_q_vec_fill/4, xa_be_wasm_q_check_cap/2, xa_be_wasm_q_need_slots/1, xa_be_wasm_qs_build/2, xa_be_wasm_qs_unpack_body/0, xa_be_wasm_dwarf_customs/8, xa_be_wasm_p4_selftest_cli/0, xa_be_wasm_detect_darwin_cpus/0, xa_be_wasm_read_par_workers/0, xa_be_wasm_par_compile_chunk/1, xa_be_wasm_compile_fns_par/5, xa_be_wasm_peep_opt/2, xa_be_wasm_color_locals/3, xa_be_wasm_finish_chunk/1, xa_be_wasm_finish_funcs_live_par/6]).

%% Append unique elements of `xs` onto `acc` (preserving order of first appearance).
% local
xa_be_wasm_scfg_uniq(Xs, Seen, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not al_null(maps:get(al_car(Xs), Seen, nil))) of
            true -> xa_be_wasm_scfg_uniq(al_cdr(Xs), Seen, Acc);
            false -> xa_be_wasm_scfg_uniq(al_cdr(Xs), al_put(Seen, al_car(Xs), true), al_cons(al_car(Xs), Acc))
        end
    end.

%% Build unique block-index successor map `bi -> (list succ-idx ...)` for blocks `i..nb-1`.
% local
xa_be_wasm_scfg_succs(Blks, I, Nb, Bidx, M) ->
    case (I >= Nb) of
        true -> M;
        false ->
            Tm = xa_air_blk_term(xa_air_v_blk_at(Blks, I)),
            S0 = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_be_wasm_names_to_idx(xa_be_wasm_term_succs(Tm), Bidx, nil)
            end,
            xa_be_wasm_scfg_succs(
                Blks,
                al_wrap((I + 1)),
                Nb,
                Bidx,
                al_put(M, I, xa_be_wasm_scfg_uniq(S0, #{}, nil))
            )
    end.

%% Push unvisited children of `u` onto DFS stack and record active-stack back-edges `(u . v)`.
% local
xa_be_wasm_scfg_dfs_kids(U, Kids, Vis, OnStk, PushRev, Back) ->
    case (Kids =:= nil orelse Kids =:= []) of
        true -> al_cons(PushRev, Back);
        false ->
            V = al_car(Kids),
            case (not al_null(maps:get(V, OnStk, nil))) of
                true -> xa_be_wasm_scfg_dfs_kids(U, al_cdr(Kids), Vis, OnStk, PushRev, al_cons(al_cons(U, V), Back));
                false -> case al_null(maps:get(V, Vis, nil)) of
                    true -> xa_be_wasm_scfg_dfs_kids(U, al_cdr(Kids), Vis, OnStk, al_cons(al_cons(enter, V), PushRev), Back);
                    false -> xa_be_wasm_scfg_dfs_kids(U, al_cdr(Kids), Vis, OnStk, PushRev, Back)
                end
            end
    end.

%% Prepend reversed list `xs` onto `ys` (preserving original order of `xs` at front of `ys`).
% local
xa_be_wasm_scfg_push_rev(Xs, Ys) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Ys;
        false -> xa_be_wasm_scfg_push_rev(al_cdr(Xs), al_cons(al_car(Xs), Ys))
    end.

%% Iterative DFS from block 0 producing `(list rpo vis back-edges)`.
% local
xa_be_wasm_scfg_dfs(Stk, Succs, Vis, OnStk, Rpo, Back) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> [Rpo, Vis, Back];
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            Tag = al_car(Top),
            U = al_cdr(Top),
            case (Tag =:= exit) of
                true -> xa_be_wasm_scfg_dfs(Rem, Succs, Vis, al_put(OnStk, U, nil), al_cons(U, Rpo), Back);
                false -> case (not al_null(maps:get(U, Vis, nil))) of
                    true -> xa_be_wasm_scfg_dfs(Rem, Succs, Vis, OnStk, Rpo, Back);
                    false -> Vis1 = al_put(Vis, U, true),
                    On1 = al_put(OnStk, U, true),
                    Kr = xa_be_wasm_scfg_dfs_kids(U, maps:get(U, Succs, nil), Vis1, On1, nil, Back),
                    Stk1 = xa_be_wasm_scfg_push_rev(lists:reverse(al_car(Kr)), al_cons(al_cons(exit, U), Rem)),
                    xa_be_wasm_scfg_dfs(Stk1, Succs, Vis1, On1, Rpo, al_cdr(Kr))
                end
            end
    end.

%% Map each reachable block index in `rpo` to its RPO number `0..nr-1`, returning the `orig-bi -> rpo-idx` map.
% local
xa_be_wasm_scfg_rpo_pos(Rpo, I, M) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> M;
        false -> xa_be_wasm_scfg_rpo_pos(al_cdr(Rpo), al_wrap((I + 1)), al_put(M, al_car(Rpo), I))
    end.

%% Remap a single successor list from original block indices to RPO indices.
% local
xa_be_wasm_scfg_map_idxs(Xs, Rpos, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ri = maps:get(al_car(Xs), Rpos, nil),
            xa_be_wasm_scfg_map_idxs(
                al_cdr(Xs),
                Rpos,
                case (Ri =:= nil orelse Ri =:= []) of
                    true -> Acc;
                    false -> al_cons(Ri, Acc)
                end
            )
    end.

%% Record RPO predecessor `u` onto every RPO successor in `vs` inside `rpreds`.
% local
xa_be_wasm_scfg_add_preds(U, Vs, Rpreds) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Rpreds;
        false ->
            V = al_car(Vs),
            Cur = maps:get(V, Rpreds, nil),
            xa_be_wasm_scfg_add_preds(
                U,
                al_cdr(Vs),
                al_put(Rpreds, V, al_cons(U, case (Cur =:= nil orelse Cur =:= []) of
                    true -> nil;
                    false -> Cur
                end))
            )
    end.

%% Populate RPO-indexed `rsuccs` and `rpreds` across `rpo` list from index `ri`.
% local
xa_be_wasm_scfg_rgraph(Rpo, Ri, Rpos, Succs, Rsuccs, Rpreds) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> al_cons(Rsuccs, Rpreds);
        false ->
            Vs = xa_be_wasm_scfg_map_idxs(maps:get(al_car(Rpo), Succs, nil), Rpos, nil),
            xa_be_wasm_scfg_rgraph(
                al_cdr(Rpo),
                al_wrap((Ri + 1)),
                Rpos,
                Succs,
                al_put(Rsuccs, Ri, Vs),
                xa_be_wasm_scfg_add_preds(Ri, Vs, Rpreds)
            )
    end.

%% Intersect two dominator tree paths in RPO indices (`a`, `b`) until they meet.
% local
xa_be_wasm_scfg_dom_inter(A, B, Idom) ->
    case (A =:= B) of
        true -> A;
        false -> case (A > B) of
            true -> xa_be_wasm_scfg_dom_inter(maps:get(A, Idom, nil), B, Idom);
            false -> xa_be_wasm_scfg_dom_inter(A, maps:get(B, Idom, nil), Idom)
        end
    end.

%% Compute candidate immediate dominator of RPO node `i` from its processed predecessors `ps`.
% local
xa_be_wasm_scfg_idom_node(Ps, Idom, Cur) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Cur;
        false ->
            P = al_car(Ps),
            case al_null(maps:get(P, Idom, nil)) of
                true -> xa_be_wasm_scfg_idom_node(al_cdr(Ps), Idom, Cur);
                false -> case (Cur =:= nil orelse Cur =:= []) of
                    true -> xa_be_wasm_scfg_idom_node(al_cdr(Ps), Idom, P);
                    false -> xa_be_wasm_scfg_idom_node(al_cdr(Ps), Idom, xa_be_wasm_scfg_dom_inter(P, Cur, Idom))
                end
            end
    end.

%% One Cooper-Harvey-Kennedy sweep updating `idom` across RPO indices `1..nr-1`.
% local
xa_be_wasm_scfg_idom_sweep(I, Nr, Rpreds, Idom, Changed) ->
    case (I >= Nr) of
        true -> al_cons(Idom, Changed);
        false ->
            Ni = xa_be_wasm_scfg_idom_node(maps:get(I, Rpreds, nil), Idom, nil),
            Old = maps:get(I, Idom, nil),
            Ch = ((not (Ni =:= nil orelse Ni =:= [])) andalso (not (Ni =:= Old))),
            xa_be_wasm_scfg_idom_sweep(
                al_wrap((I + 1)),
                Nr,
                Rpreds,
                case al_truthy(Ch) of
                    true -> al_put(Idom, I, Ni);
                    false -> Idom
                end,
                case Changed of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Ch end
            )
    end.

%% Iterate dominator sweeps until fixed point.
% local
xa_be_wasm_scfg_idom_fix(Nr, Rpreds, Idom) ->
    R = xa_be_wasm_scfg_idom_sweep(1, Nr, Rpreds, Idom, nil),
    case al_truthy(al_cdr(R)) of
        true -> xa_be_wasm_scfg_idom_fix(Nr, Rpreds, al_car(R));
        false -> al_car(R)
    end.

%% True when RPO node `a` dominates RPO node `b` in dominator tree `idom`.
% local
xa_be_wasm_scfg_dom_p(A, B, Idom) ->
    case (A =:= B) of
        true -> true;
        false -> case ((B < A) orelse (B =:= 0)) of
            true -> nil;
            false -> xa_be_wasm_scfg_dom_p(A, maps:get(B, Idom, nil), Idom)
        end
    end.

%% Verify reducibility: every DFS retreating edge `(u . v)` must have `v` dominating `u`.
% local
xa_be_wasm_scfg_red_p(Back, Rpos, Idom) ->
    case (Back =:= nil orelse Back =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_wasm_scfg_dom_p(
            maps:get(al_cdr(al_car(Back)), Rpos, nil),
            maps:get(al_car(al_car(Back)), Rpos, nil),
            Idom
        )) of
            true -> xa_be_wasm_scfg_red_p(al_cdr(Back), Rpos, Idom);
            false -> nil
        end
    end.

%% Partition outgoing edges of RPO node `u` into DAG edges (`dsuccs`/`indeg`) and natural back-edges (`nbacks`).
% local
xa_be_wasm_scfg_split_u(U, Vs, Idom, Dacc, Indeg, Nbacks) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> [lists:reverse(Dacc), Indeg, Nbacks];
        false ->
            V = al_car(Vs),
            case al_truthy(xa_be_wasm_scfg_dom_p(V, U, Idom)) of
                true -> xa_be_wasm_scfg_split_u(U, al_cdr(Vs), Idom, Dacc, Indeg, al_cons(al_cons(U, V), Nbacks));
                false ->
                    C = maps:get(V, Indeg, nil),
                    xa_be_wasm_scfg_split_u(
                        U,
                        al_cdr(Vs),
                        Idom,
                        al_cons(V, Dacc),
                        al_put(Indeg, V, case (C =:= nil orelse C =:= []) of
                            true -> 1;
                            false -> al_wrap((C + 1))
                        end),
                        Nbacks
                    )
            end
    end.

%% Partition all edges across RPO nodes `i..nr-1` into `(list dsuccs indeg nbacks)`.
% local
xa_be_wasm_scfg_split_edges(I, Nr, Rsuccs, Idom, Dsuccs, Indeg, Nbacks) ->
    case (I >= Nr) of
        true -> [Dsuccs, Indeg, Nbacks];
        false ->
            R = xa_be_wasm_scfg_split_u(I, maps:get(I, Rsuccs, nil), Idom, nil, Indeg, Nbacks),
            xa_be_wasm_scfg_split_edges(
                al_wrap((I + 1)),
                Nr,
                Rsuccs,
                Idom,
                al_put(Dsuccs, I, al_nth(0, R)),
                al_nth(1, R),
                al_nth(2, R)
            )
    end.

%% Backward BFS collecting all RPO nodes belonging to the natural loop of `(u -> h)` into `body`.
% local
xa_be_wasm_scfg_loop_bfs(Wl, Rpreds, Body) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Body;
        false ->
            Ps = maps:get(al_car(Wl), Rpreds, nil),
            xa_be_wasm_scfg_loop_bfs_ps(Ps, al_cdr(Wl), Rpreds, Body)
    end.

%% Push unvisited predecessors `ps` onto backward BFS worklist `wl` and `body` set.
% local
xa_be_wasm_scfg_loop_bfs_ps(Ps, Wl, Rpreds, Body) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> xa_be_wasm_scfg_loop_bfs(Wl, Rpreds, Body);
        false ->
            P = al_car(Ps),
            case al_null(maps:get(P, Body, nil)) of
                true -> xa_be_wasm_scfg_loop_bfs_ps(al_cdr(Ps), al_cons(P, Wl), Rpreds, al_put(Body, P, true));
                false -> xa_be_wasm_scfg_loop_bfs_ps(al_cdr(Ps), Wl, Rpreds, Body)
            end
    end.

%% Build natural loop body sets `loops[h]` for every natural back-edge `(u . h)` in `nbacks`.
% local
xa_be_wasm_scfg_build_loops(Nbacks, Rpreds, Loops) ->
    case (Nbacks =:= nil orelse Nbacks =:= []) of
        true -> Loops;
        false ->
            U = al_car(al_car(Nbacks)),
            H = al_cdr(al_car(Nbacks)),
            Cur = begin
                B = maps:get(H, Loops, nil),
                case (B =:= nil orelse B =:= []) of
                    true -> al_put(#{}, H, true);
                    false -> B
                end
            end,
            B1 = case al_null(maps:get(U, Cur, nil)) of
                true -> xa_be_wasm_scfg_loop_bfs([U], Rpreds, al_put(Cur, U, true));
                false -> Cur
            end,
            xa_be_wasm_scfg_build_loops(al_cdr(Nbacks), Rpreds, al_put(Loops, H, B1))
    end.

%% Find the innermost enclosing loop header `h != x` containing `x` (or -1 if top-level).
% local
xa_be_wasm_scfg_parent_of(X, Hs, Loops, Best, BestSz) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> Best;
        false ->
            H = al_car(Hs),
            B = maps:get(H, Loops, nil),
            Sz = al_len(B),
            case ((not (H =:= X)) andalso (not al_null(maps:get(X, B, nil))) andalso (Sz < BestSz)) of
                true -> xa_be_wasm_scfg_parent_of(X, al_cdr(Hs), Loops, H, Sz);
                false -> xa_be_wasm_scfg_parent_of(X, al_cdr(Hs), Loops, Best, BestSz)
            end
    end.

%% Map every RPO node `0..nr-1` to its innermost enclosing scope (`-1` or parent loop header).
% local
xa_be_wasm_scfg_parents(I, Nr, Hs, Loops, M) ->
    case (I >= Nr) of
        true -> M;
        false ->
            xa_be_wasm_scfg_parents(
                al_wrap((I + 1)),
                Nr,
                Hs,
                Loops,
                al_put(M, I, xa_be_wasm_scfg_parent_of(I, Hs, Loops, -1, 1000000000))
            )
    end.

%% Pick the best ready node from queue `rq`: defer cold dead-end blocks (`dsuccs == nil`), else smallest RPO index.
% local
xa_be_wasm_scfg_pick_best(Rq, Cold, Dsuccs, Best) ->
    case (Rq =:= nil orelse Rq =:= []) of
        true -> Best;
        false ->
            X = al_car(Rq),
            Xc = ((not al_null(maps:get(X, Cold, nil))) andalso al_null(maps:get(X, Dsuccs, nil))),
            Bc = case (Best =:= nil orelse Best =:= []) of
                true -> true;
                false -> ((not al_null(maps:get(Best, Cold, nil))) andalso al_null(maps:get(Best, Dsuccs, nil)))
            end,
            Better = case (Best =:= nil orelse Best =:= []) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case case (not al_truthy(Xc)) of true -> Bc; false -> nil end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            ((Xc =:= Bc) andalso (X < Best))
                    end
            end,
            xa_be_wasm_scfg_pick_best(
                al_cdr(Rq),
                Cold,
                Dsuccs,
                case al_truthy(Better) of
                    true -> X;
                    false -> Best
                end
            )
    end.

%% Remove element `target` from list `xs`.
% local
xa_be_wasm_scfg_del(Xs, Target, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Xs) =:= Target) of
            true -> xa_be_wasm_scfg_push_rev(Acc, al_cdr(Xs));
            false -> xa_be_wasm_scfg_del(al_cdr(Xs), Target, al_cons(al_car(Xs), Acc))
        end
    end.

%% Decrement DAG in-degrees of `vs` and enqueue newly zero-in-degree nodes into their scope's ready queue.
% local
xa_be_wasm_scfg_release(Vs, Indeg, Ready, Parents) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> al_cons(Indeg, Ready);
        false ->
            V = al_car(Vs),
            D = al_wrap((maps:get(V, Indeg, nil) - 1)),
            Ind1 = al_put(Indeg, V, D),
            case (D =:= 0) of
                true ->
                    Sc = maps:get(V, Parents, nil),
                    Rq = maps:get(Sc, Ready, nil),
                    xa_be_wasm_scfg_release(
                        al_cdr(Vs),
                        Ind1,
                        al_put(Ready, Sc, al_cons(V, case (Rq =:= nil orelse Rq =:= []) of
                            true -> nil;
                            false -> Rq
                        end)),
                        Parents
                    );
                false -> xa_be_wasm_scfg_release(al_cdr(Vs), Ind1, Ready, Parents)
            end
    end.

%% Scope-respecting Kahn topological sort emitting every natural loop contiguously: `(list ord lstart lend)`.
% local
xa_be_wasm_scfg_kahn(Active, Ready, Indeg, Dsuccs, Loops, Parents, Cold, Pos, Emitted, Lstart, Lend) ->
    case (Active =:= nil orelse Active =:= []) of
        true -> [lists:reverse(Emitted), Lstart, Lend];
        false ->
            Sc = al_car(Active),
            Rq = maps:get(Sc, Ready, nil),
            case (Rq =:= nil orelse Rq =:= []) of
                true ->
                    xa_be_wasm_scfg_kahn(
                        al_cdr(Active),
                        Ready,
                        Indeg,
                        Dsuccs,
                        Loops,
                        Parents,
                        Cold,
                        Pos,
                        Emitted,
                        Lstart,
                        case (Sc >= 0) of
                            true -> al_put(Lend, Sc, al_wrap((Pos - 1)));
                            false -> Lend
                        end
                    );
                false ->
                    U = xa_be_wasm_scfg_pick_best(Rq, Cold, Dsuccs, nil),
                    Rdy0 = al_put(Ready, Sc, xa_be_wasm_scfg_del(Rq, U, nil)),
                    Rel = xa_be_wasm_scfg_release(maps:get(U, Dsuccs, nil), Indeg, Rdy0, Parents),
                    IsHdr = (not al_null(maps:get(U, Loops, nil))),
                    xa_be_wasm_scfg_kahn(
                        case al_truthy(IsHdr) of
                            true -> al_cons(U, Active);
                            false -> Active
                        end,
                        al_cdr(Rel),
                        al_car(Rel),
                        Dsuccs,
                        Loops,
                        Parents,
                        Cold,
                        al_wrap((Pos + 1)),
                        al_cons(U, Emitted),
                        case al_truthy(IsHdr) of
                            true -> al_put(Lstart, U, Pos);
                            false -> Lstart
                        end,
                        Lend
                    )
            end
    end.

%% Map RPO indices `0..nr-1` to whether the corresponding original block carries `(attrs cold)`.
% local
xa_be_wasm_scfg_cold_map(Rpo, Ri, Blks, M) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> M;
        false ->
            B = xa_air_v_blk_at(Blks, al_car(Rpo)),
            xa_be_wasm_scfg_cold_map(
                al_cdr(Rpo),
                al_wrap((Ri + 1)),
                Blks,
                case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(B), "cold")) of
                    true -> al_put(M, Ri, true);
                    false -> M
                end
            )
    end.

%% Build reordered block list from Kahn RPO order `ord` and RPO-to-orig vector `rpo-vec`.
% local
xa_be_wasm_scfg_reorder_blks(Ord, RpoVec, Blks, Acc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_be_wasm_scfg_reorder_blks(
                al_cdr(Ord),
                RpoVec,
                Blks,
                al_cons(xa_air_v_blk_at(Blks, al_at(RpoVec, al_car(Ord))), Acc)
            )
    end.

%% Translate `lstart`/`lend` from RPO header keys to new emitted positions `new-pos -> new-end`.
% local
xa_be_wasm_scfg_remap_loops(Hs, Lstart, Lend, M) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> M;
        false ->
            H = al_car(Hs),
            S = maps:get(H, Lstart, nil),
            E = maps:get(H, Lend, nil),
            xa_be_wasm_scfg_remap_loops(
                al_cdr(Hs),
                Lstart,
                Lend,
                case ((S =:= nil orelse S =:= []) orelse (E =:= nil orelse E =:= [])) of
                    true -> M;
                    false -> al_put(M, S, E)
                end
            )
    end.

%% Certify every edge `u -> v` of `blks1` is either strictly forward (`v > u`) or a back-edge inside `[v, lend[v]]`.
% local
xa_be_wasm_scfg_cert_vs(U, Vs, Lend) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> true;
        false -> case (al_car(Vs) > U) of
            true -> xa_be_wasm_scfg_cert_vs(U, al_cdr(Vs), Lend);
            false -> case al_truthy(begin
                E = maps:get(al_car(Vs), Lend, nil),
                ((not (E =:= nil orelse E =:= [])) andalso (U =< E))
            end) of
                true -> xa_be_wasm_scfg_cert_vs(U, al_cdr(Vs), Lend);
                false -> nil
            end
        end
    end.

%% Certify all blocks `i..nr-1` in `blks1` satisfy the structured edge invariant.
% local
xa_be_wasm_scfg_cert_edges(I, Nr, Succs1, Lend) ->
    case (I >= Nr) of
        true -> true;
        false -> case al_truthy(xa_be_wasm_scfg_cert_vs(I, maps:get(I, Succs1, nil), Lend)) of
            true -> xa_be_wasm_scfg_cert_edges(al_wrap((I + 1)), Nr, Succs1, Lend);
            false -> nil
        end
    end.

%% Certify loop intervals `lend` are pairwise disjoint or strictly nested (`h1 < h2` -> `e1 < h2` or `e2 <= e1`).
% local
xa_be_wasm_scfg_cert_pair(H1, E1, Hs, Lend) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> true;
        false ->
            H2 = al_car(Hs),
            E2 = maps:get(H2, Lend, nil),
            Ok = case (H1 =:= H2) of
                true -> true;
                false -> case (H1 < H2) of
                    true -> ((E1 < H2) orelse (E2 =< E1));
                    false -> ((E2 < H1) orelse (E1 =< E2))
                end
            end,
            case al_truthy(Ok) of
                true -> xa_be_wasm_scfg_cert_pair(H1, E1, al_cdr(Hs), Lend);
                false -> nil
            end
    end.

%% Certify all loop intervals in `hs` are properly nested.
% local
xa_be_wasm_scfg_cert_loops(Hs, AllHs, Lend) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_wasm_scfg_cert_pair(al_car(Hs), maps:get(al_car(Hs), Lend, nil), AllHs, Lend)) of
            true -> xa_be_wasm_scfg_cert_loops(al_cdr(Hs), AllHs, Lend);
            false -> nil
        end
    end.

%% Mark forward targets `j >= min-j` in `blks1` needing a structured `(block` label, skipping inlined diamond joins.
% local
xa_be_wasm_scfg_mark_vs(Vs, MinJ, SkipJ, M) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> M;
        false ->
            V = al_car(Vs),
            xa_be_wasm_scfg_mark_vs(
                al_cdr(Vs),
                MinJ,
                SkipJ,
                case ((V >= MinJ) andalso (not (V =:= SkipJ))) of
                    true -> al_put(M, V, true);
                    false -> M
                end
            )
    end.

%% Collect all forward label targets across blocks `i..nr-1` of `blks1`.
% local
xa_be_wasm_scfg_need_lbls(Blks1, Succs1, Inlif, I, Nr, M) ->
    case (I >= Nr) of
        true -> M;
        false ->
            Tm = xa_air_blk_term(xa_air_v_blk_at(Blks1, I)),
            MinJ = case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "switch")) of
                true -> al_wrap((I + 1));
                false -> al_wrap((I + 2))
            end,
            Il = maps:get(I, Inlif, nil),
            Is2 = ((not (Il =:= nil orelse Il =:= [])) andalso al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(Il)))))),
            M1 = case al_truthy(Is2) of
                true -> M;
                false ->
                    xa_be_wasm_scfg_mark_vs(
                        maps:get(I, Succs1, nil),
                        MinJ,
                        case (Il =:= nil orelse Il =:= []) of
                            true -> nil;
                            false -> al_nth(1, Il)
                        end,
                        M
                    )
            end,
            xa_be_wasm_scfg_need_lbls(
                Blks1,
                Succs1,
                Inlif,
                case al_truthy(Is2) of
                    true -> al_wrap((I + 3));
                    false -> al_wrap((I + 1))
                end,
                Nr,
                M1
            )
    end.

%% Build a set of block indices that are the closing end of any loop in `lend`.
% local
xa_be_wasm_scfg_end_set(Hs, Lend, M) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> M;
        false -> xa_be_wasm_scfg_end_set(al_cdr(Hs), Lend, al_put(M, maps:get(al_car(Hs), Lend, nil), true))
    end.

%% True when `mid`'s terminator can be emitted cleanly inline inside `(if 64 ... end)` falling through to `join`.
% local
xa_be_wasm_scfg_inlif_tm_ok_p(Tm, Bidx1, Mid, Join) ->
    case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false ->
            Op = al_str(xa_air_term_op(Tm)),
            Args = xa_air_term_args(Tm),
            case ((Op =:= "trap") orelse (Op =:= "ret") orelse (Op =:= "unreachable")) of
                true -> true;
                false -> case (Op =:= "jump") of
                    true -> (maps:get(xa_air_v_op_arg1(al_car(Args)), Bidx1, nil) =:= Join);
                    false -> case (Op =:= "br") of
                        true -> Bt = al_nth(1, Args),
                        Bf = al_nth(2, Args),
                        Ti = maps:get(xa_air_v_op_arg1(Bt), Bidx1, nil),
                        Fi = maps:get(xa_air_v_op_arg1(Bf), Bidx1, nil),
                        (((Ti =:= Join) andalso
                                (not (Fi =:= Join)) andalso
                                (not (Fi =:= Mid)) andalso
                                al_null(xa_air_v_op_arg2(Bf))) orelse
                            ((Fi =:= Join) andalso
                                (not (Ti =:= Join)) andalso
                                (not (Ti =:= Mid)) andalso
                                al_null(xa_air_v_op_arg2(Bt))));
                        false -> nil
                    end
                end
            end
    end.

%% Detect 1-block acyclic `if` diamonds `(bi, mid=bi+1, join=bi+2)` eligible for inline `(if 64 ... end)` emission.
% local
xa_be_wasm_scfg_inlif_scan(Blks1, Bidx1, Preds1, Lend, Ends, I, Nr, Inlif, Skip) ->
    case (al_wrap((I + 2)) >= Nr) of
        true -> al_cons(Inlif, Skip);
        false -> case (not al_null(maps:get(I, Skip, nil))) of
            true -> xa_be_wasm_scfg_inlif_scan(Blks1, Bidx1, Preds1, Lend, Ends, al_wrap((I + 1)), Nr, Inlif, Skip);
            false -> Bi = I,
            Mid = al_wrap((I + 1)),
            Join = al_wrap((I + 2)),
            Tm = xa_air_blk_term(xa_air_v_blk_at(Blks1, Bi)),
            Ok0 = case (not (Tm =:= nil orelse Tm =:= [])) of
                true ->
                    case (al_str(xa_air_term_op(Tm)) =:= "br") of
                        true ->
                            case (maps:get(Mid, Preds1, nil) =:= [Bi]) of
                                true ->
                                    case al_null(xa_air_blk_params(xa_air_v_blk_at(Blks1, Mid))) of
                                        true ->
                                            case al_null(maps:get(Mid, Lend, nil)) of
                                                true ->
                                                    case al_null(maps:get(Join, Lend, nil)) of
                                                        true ->
                                                            case al_null(maps:get(Bi, Ends, nil)) of
                                                                true ->
                                                                    case al_null(maps:get(Mid, Ends, nil)) of
                                                                        true ->
                                                                            xa_be_wasm_scfg_inlif_tm_ok_p(xa_air_blk_term(xa_air_v_blk_at(Blks1, Mid)), Bidx1, Mid, Join);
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
            case (not al_truthy(Ok0)) of
                true ->
                    Il2 = xa_be_wasm_scfg_inlif2_try(Blks1, Bidx1, Preds1, Lend, Ends, Bi, Nr),
                    case (not (Il2 =:= nil orelse Il2 =:= [])) of
                        true ->
                            xa_be_wasm_scfg_inlif_scan(
                                Blks1,
                                Bidx1,
                                Preds1,
                                Lend,
                                Ends,
                                al_wrap((I + 3)),
                                Nr,
                                al_put(Inlif, Bi, Il2),
                                al_put(al_put(Skip, al_wrap((Bi + 1)), true), al_wrap((Bi + 2)), true)
                            );
                        false -> xa_be_wasm_scfg_inlif_scan(Blks1, Bidx1, Preds1, Lend, Ends, al_wrap((I + 1)), Nr, Inlif, Skip)
                    end;
                false ->
                    Args = xa_air_term_args(Tm),
                    Bt = al_nth(1, Args),
                    Bf = al_nth(2, Args),
                    Ti = maps:get(xa_air_v_op_arg1(Bt), Bidx1, nil),
                    Fi = maps:get(xa_air_v_op_arg1(Bf), Bidx1, nil),
                    Case1 = ((Ti =:= Join) andalso (Fi =:= Mid) andalso al_null(xa_air_v_op_arg2(Bf))),
                    Case2 = ((Fi =:= Join) andalso (Ti =:= Mid) andalso al_null(xa_air_v_op_arg2(Bt))),
                    case (al_truthy(Case1) orelse al_truthy(Case2)) of
                        true ->
                            Ej = case al_truthy(Case1) of
                                true -> Bt;
                                false -> Bf
                            end,
                            InvP = Case1,
                            xa_be_wasm_scfg_inlif_scan(
                                Blks1,
                                Bidx1,
                                Preds1,
                                Lend,
                                Ends,
                                al_wrap((I + 2)),
                                Nr,
                                al_put(Inlif, Bi, [Mid, Join, Ej, InvP]),
                                al_put(Skip, Mid, true)
                            );
                        false -> xa_be_wasm_scfg_inlif_scan(Blks1, Bidx1, Preds1, Lend, Ends, al_wrap((I + 1)), Nr, Inlif, Skip)
                    end
            end
        end
    end.

%% Build `(cons inlif inlif-skip)` map of inlineable 1-block acyclic `if` diamonds for `blks1`.
% local
xa_be_wasm_scfg_inlif_plan(Blks1, Bidx1, Succs1, Lend, Nr) ->
    Preds1 = xa_be_wasm_scfg_preds_from_succs(0, Nr, Succs1, #{}),
    Ends = xa_be_wasm_scfg_end_set(maps:keys(Lend), Lend, #{}),
    xa_be_wasm_scfg_inlif_scan(Blks1, Bidx1, Preds1, Lend, Ends, 0, Nr, #{}, #{}).

%% Build predecessor map `preds[v]` from successor map `succs[i]` across `i..nr-1`.
% local
xa_be_wasm_scfg_preds_from_succs(I, Nr, Succs, Preds) ->
    case (I >= Nr) of
        true -> Preds;
        false ->
            xa_be_wasm_scfg_preds_from_succs(
                al_wrap((I + 1)),
                Nr,
                Succs,
                xa_be_wasm_scfg_add_preds(I, maps:get(I, Succs, nil), Preds)
            )
    end.

%% Emit the terminator of an inlined `mid` block inside `(if 64 ... end)` at nesting offset `d = 1`, falling out to `join`.
% local
xa_be_wasm_scfg_emit_mid_term(Tm, Mid, Join, Fx, Mc, Acc) ->
    Op = al_str(xa_air_term_op(Tm)),
    Args = xa_air_term_args(Tm),
    case (Op =:= "jump") of
        true -> xa_be_wasm_edge_copy(al_car(Args), Join, Fx, Mc, Acc);
        false -> case (Op =:= "br") of
            true -> C0 = al_nth(0, Args),
            Bt = al_nth(1, Args),
            Bf = al_nth(2, Args),
            Ti = xa_be_wasm_edge_idx(Bt, Fx),
            Other = case (Ti =:= Join) of
                true -> Bf;
                false -> Bt
            end,
            Jedge = case (Ti =:= Join) of
                true -> Bt;
                false -> Bf
            end,
            R0 = xa_be_wasm_push_br_cond(C0, (Ti =:= Join), Fx, Mc, Acc),
            A1 = xa_be_wasm_brif(Other, Mid, 1, Fx, al_car(R0)),
            xa_be_wasm_edge_copy(Jedge, Join, Fx, al_cdr(R0), A1);
            false -> xa_be_wasm_lower_term(Tm, Mid, Fx, Mc, Acc)
        end
    end.

%% Emit block `bi` together with its inlined 1-arm or 2-arm diamond (`select` when pure 1-param, else `if 64`).
xa_be_wasm_scfg_emit_inlif(Blks, Bi, Il, Fx, Mc, Acc) ->
    case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(Il))))) of
        true -> xa_be_wasm_scfg_emit_inlif2(Blks, Bi, Il, Fx, Mc, Acc);
        false ->
            Mid = al_nth(0, Il),
            Join = al_nth(1, Il),
            Ej = al_nth(2, Il),
            InvP = al_nth(3, Il),
            B0 = xa_air_v_blk_at(Blks, Bi),
            I0 = xa_air_blk_insts(B0),
            R0 = xa_be_wasm_emit_insts(I0, 0, xa_air_v_ninsts(I0), Bi, Fx, Mc, Acc),
            Bm = xa_air_v_blk_at(Blks, Mid),
            C0 = al_nth(0, xa_air_term_args(xa_air_blk_term(B0))),
            Sel = xa_be_wasm_scfg_try_select(Bm, Join, Ej, C0, InvP, Fx, al_cdr(R0), al_car(R0)),
            case (not (Sel =:= nil orelse Sel =:= [])) of
                true -> Sel;
                false ->
                    R1 = xa_be_wasm_edge_copy(Ej, Join, Fx, al_cdr(R0), al_car(R0)),
                    R2 = xa_be_wasm_push_br_cond(C0, InvP, Fx, al_cdr(R1), al_car(R1)),
                    Im = xa_air_blk_insts(Bm),
                    R3 = xa_be_wasm_emit_insts(
                        Im,
                        0,
                        xa_air_v_ninsts(Im),
                        Mid,
                        al_put(Fx, "cur-bi", Mid),
                        al_cdr(R2),
                        xa_obj_wasm_if(64, al_car(R2))
                    ),
                    R4 = xa_be_wasm_scfg_emit_mid_term(
                        xa_air_blk_term(Bm),
                        Mid,
                        Join,
                        al_put(Fx, "cur-bi", Mid),
                        al_cdr(R3),
                        al_car(R3)
                    ),
                    al_cons(xa_obj_wasm_end(al_car(R4)), al_cdr(R4))
            end
    end.

%% Find largest loop header `h < t` with `t <= lend[h]`, or `-1` if `t` belongs to root scope.
% local
xa_be_wasm_scfg_owner(T0, Hs, Lend, Best) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> Best;
        false ->
            H = al_car(Hs),
            E = maps:get(H, Lend, nil),
            xa_be_wasm_scfg_owner(
                T0,
                al_cdr(Hs),
                Lend,
                case ((H < T0) andalso (T0 =< E) andalso (H > Best)) of
                    true -> H;
                    false -> Best
                end
            )
    end.

%% Insert integer `x` into descending-sorted list `xs`.
% local
xa_be_wasm_scfg_ins_desc(X, Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_be_wasm_scfg_push_rev(Acc, [X]);
        false -> case (X > al_car(Xs)) of
            true -> xa_be_wasm_scfg_push_rev(Acc, al_cons(X, Xs));
            false -> xa_be_wasm_scfg_ins_desc(X, al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Group forward target blocks `ts` into `scope-targets[owner]`, sorted descending (largest opened outermost).
% local
xa_be_wasm_scfg_scope_tgts(Ts, Hs, Lend, M) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> M;
        false ->
            T0 = al_car(Ts),
            Ow = xa_be_wasm_scfg_owner(T0, Hs, Lend, -1),
            Cur = begin
                C = maps:get(Ow, M, nil),
                case (C =:= nil orelse C =:= []) of
                    true -> nil;
                    false -> C
                end
            end,
            xa_be_wasm_scfg_scope_tgts(
                al_cdr(Ts),
                Hs,
                Lend,
                al_put(M, Ow, xa_be_wasm_scfg_ins_desc(T0, Cur, nil))
            )
    end.

%% Mark all non-cold blocks inside any loop `[h, lend[h]]` into `m`.
% local
xa_be_wasm_scfg_in_loop_range(I, E, Blks1, M) ->
    case (I > E) of
        true -> M;
        false ->
            B = xa_air_v_blk_at(Blks1, I),
            xa_be_wasm_scfg_in_loop_range(
                al_wrap((I + 1)),
                E,
                Blks1,
                case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(B), "cold")) of
                    true -> M;
                    false -> al_put(M, I, true)
                end
            )
    end.

%% Build set of non-cold loop blocks across all loop headers `hs`.
% local
xa_be_wasm_scfg_in_loops(Hs, Lend, Blks1, M) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> M;
        false ->
            xa_be_wasm_scfg_in_loops(
                al_cdr(Hs),
                Lend,
                Blks1,
                xa_be_wasm_scfg_in_loop_range(al_car(Hs), maps:get(al_car(Hs), Lend, nil), Blks1, M)
            )
    end.

%% Plan reducible structured CFG for `blks`: returns `(list blks1 lend need-lbl scope-tgts in-loop-blks)` or `nil`.
xa_be_wasm_scfg_plan(Blks, Nb, HasHnd) ->
    case (al_truthy(HasHnd) orelse (Nb =< 0)) of
        true -> nil;
        false ->
            Bidx0 = xa_be_wasm_bidx_loop(Blks, 0, Nb, #{}),
            Succs0 = xa_be_wasm_scfg_succs(Blks, 0, Nb, Bidx0, #{}),
            Dr = xa_be_wasm_scfg_dfs([al_cons(enter, 0)], Succs0, #{}, #{}, nil, nil),
            Rpo = al_nth(0, Dr),
            Nr = xa_list_len(Rpo),
            Rpos = xa_be_wasm_scfg_rpo_pos(Rpo, 0, #{}),
            Rg = xa_be_wasm_scfg_rgraph(Rpo, 0, Rpos, Succs0, #{}, #{}),
            Idom = xa_be_wasm_scfg_idom_fix(Nr, al_cdr(Rg), al_put(#{}, 0, 0)),
            case (not al_truthy(xa_be_wasm_scfg_red_p(al_nth(2, Dr), Rpos, Idom))) of
                true -> nil;
                false ->
                    Sp = xa_be_wasm_scfg_split_edges(0, Nr, al_car(Rg), Idom, #{}, #{}, nil),
                    Loops = xa_be_wasm_scfg_build_loops(al_nth(2, Sp), al_cdr(Rg), #{}),
                    Hs = maps:keys(Loops),
                    Parents = xa_be_wasm_scfg_parents(0, Nr, Hs, Loops, #{}),
                    Cold = xa_be_wasm_scfg_cold_map(Rpo, 0, Blks, #{}),
                    Kr = xa_be_wasm_scfg_kahn(
                        [-1],
                        al_put(#{}, -1, [0]),
                        al_nth(1, Sp),
                        al_nth(0, Sp),
                        Loops,
                        Parents,
                        Cold,
                        0,
                        nil,
                        #{},
                        #{}
                    ),
                    Ord = al_nth(0, Kr),
                    case (not ((xa_list_len(Ord) =:= Nr) andalso
                        (is_list(Ord) andalso Ord =/= []) andalso
                        (al_car(Ord) =:= 0))) of
                        true -> nil;
                        false ->
                            Blks1 = xa_be_wasm_scfg_reorder_blks(Ord, xa_air_list_to_vec(Rpo), Blks, nil),
                            Lend = xa_be_wasm_scfg_remap_loops(Hs, al_nth(1, Kr), al_nth(2, Kr), #{}),
                            Bidx1 = xa_be_wasm_bidx_loop(Blks1, 0, Nr, #{}),
                            Succs1 = xa_be_wasm_scfg_succs(Blks1, 0, Nr, Bidx1, #{}),
                            Lhs = maps:keys(Lend),
                            case (al_truthy(xa_be_wasm_scfg_cert_edges(0, Nr, Succs1, Lend)) andalso
                                al_truthy(xa_be_wasm_scfg_cert_loops(Lhs, Lhs, Lend))) of
                                true ->
                                    Ilp = xa_be_wasm_scfg_inlif_plan(Blks1, Bidx1, Succs1, Lend, Nr),
                                    Nlbl = xa_be_wasm_scfg_need_lbls(Blks1, Succs1, al_car(Ilp), 0, Nr, #{}),
                                    Stgts = xa_be_wasm_scfg_scope_tgts(maps:keys(Nlbl), Lhs, Lend, #{}),
                                    Ilb = xa_be_wasm_scfg_in_loops(Lhs, Lend, Blks1, #{}),
                                    [Blks1, Lend, Nlbl, Stgts, Ilb, al_car(Ilp), al_cdr(Ilp)];
                                false -> nil
                            end
                    end
            end
    end.

%% Look up Wasm branch depth of `(cons kind target)` on label stack `lstack`, adding nesting offset `d`.
xa_be_wasm_scfg_depth(Kind, Target, D, Lstack) ->
    case (Lstack =:= nil orelse Lstack =:= []) of
        true -> error(("xa-be-wasm: missing structured label " ++ al_str(Target)));
        false -> case ((al_car(al_car(Lstack)) =:= Kind) andalso (al_cdr(al_car(Lstack)) =:= Target)) of
            true -> D;
            false -> xa_be_wasm_scfg_depth(Kind, Target, al_wrap((D + 1)), al_cdr(Lstack))
        end
    end.

%% Open `(block 64)` for each target in `ts` (already descending), pushing `(cons 'blk t)` onto `lstack`.
xa_be_wasm_scfg_open_blks(Ts, Lstack, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> al_cons(Lstack, Acc);
        false ->
            xa_be_wasm_scfg_open_blks(
                al_cdr(Ts),
                al_cons(al_cons(blk, al_car(Ts)), Lstack),
                xa_obj_wasm_block(64, Acc)
            )
    end.

%% Close any loops on top of `lstack` whose `lend` equals `bi`.
xa_be_wasm_scfg_close_loops(Bi, Lend, Lstack, Acc) ->
    case ((is_list(Lstack) andalso Lstack =/= []) andalso
        (al_car(al_car(Lstack)) =:= loop) andalso
        (maps:get(al_cdr(al_car(Lstack)), Lend, nil) =:= Bi)) of
        true -> xa_be_wasm_scfg_close_loops(Bi, Lend, al_cdr(Lstack), xa_obj_wasm_end(Acc));
        false -> al_cons(Lstack, Acc)
    end.

%% Emit a 2-version guarded SIMD loop (`if (all_in_bounds) { unchecked } else { checked } end`) for blocks `bi, bi+1`.
% local
xa_be_wasm_scfg_emit_vlh(Blks, Bi, Ve, Ls1, A1, Fx, Mc) ->
    Gr = xa_be_wasm_vlh_emit_guard(al_cdr(Ve), Fx, Mc, A1),
    LsIf = al_cons(al_cons('if', -1), Ls1),
    LsLp = al_cons(al_cons(loop, Bi), LsIf),
    AIf = xa_obj_wasm_loop(64, xa_obj_wasm_if(64, al_car(Gr))),
    Fskip = xa_be_wasm_vlh_merge_skip(maps:keys(al_car(Ve)), al_car(Ve), maps:get("mchk-skip", Fx, nil)),
    FxF = al_put(al_put(Fx, "mchk-skip", Fskip), "lstack", LsLp),
    Rf0 = xa_be_wasm_emit_blk(xa_air_v_blk_at(Blks, Bi), Bi, al_put(FxF, "cur-bi", Bi), al_cdr(Gr), AIf),
    Rf1 = xa_be_wasm_emit_blk(
        xa_air_v_blk_at(Blks, al_wrap((Bi + 1))),
        al_wrap((Bi + 1)),
        al_put(FxF, "cur-bi", al_wrap((Bi + 1))),
        al_cdr(Rf0),
        al_car(Rf0)
    ),
    AEl = xa_obj_wasm_loop(64, xa_obj_wasm_else(xa_obj_wasm_end(al_car(Rf1)))),
    FxS = al_put(Fx, "lstack", LsLp),
    Rs0 = xa_be_wasm_emit_blk(xa_air_v_blk_at(Blks, Bi), Bi, al_put(FxS, "cur-bi", Bi), al_cdr(Rf1), AEl),
    Rs1 = xa_be_wasm_emit_blk(
        xa_air_v_blk_at(Blks, al_wrap((Bi + 1))),
        al_wrap((Bi + 1)),
        al_put(FxS, "cur-bi", al_wrap((Bi + 1))),
        al_cdr(Rs0),
        al_car(Rs0)
    ),
    al_cons(xa_obj_wasm_end(xa_obj_wasm_end(al_car(Rs1))), al_cdr(Rs1)).

%% Emit blocks `bi..nb-1` of a certified structured CFG, maintaining exact Wasm label stack `lstack`.
% local
xa_be_wasm_scfg_emit_blks(Blks, Bi, Nb, Lend, Nlbl, Stgts, Inlif, Iskip, Lstack, Fx, Mc, Acc) ->
    case (Bi >= Nb) of
        true -> case (Lstack =:= nil orelse Lstack =:= []) of
            true -> al_cons(Acc, Mc);
            false -> error("xa-be-wasm: unclosed structured CFG labels at end of function")
        end;
        false -> case (not al_null(maps:get(Bi, Iskip, nil))) of
            true -> xa_be_wasm_scfg_emit_blks(
                Blks,
                al_wrap((Bi + 1)),
                Nb,
                Lend,
                Nlbl,
                Stgts,
                Inlif,
                Iskip,
                Lstack,
                Fx,
                Mc,
                Acc
            );
            false -> CloseB = ((is_list(Lstack) andalso Lstack =/= []) andalso
                (al_car(al_car(Lstack)) =:= blk) andalso
                (al_cdr(al_car(Lstack)) =:= Bi)),
            _Chk = case ((not al_null(maps:get(Bi, Nlbl, nil))) andalso (not al_truthy(CloseB))) of
                true -> error("xa-be-wasm: misaligned structured block label");
                false -> true
            end,
            Ls1 = case al_truthy(CloseB) of
                true -> al_cdr(Lstack);
                false -> Lstack
            end,
            A1 = case al_truthy(CloseB) of
                true -> xa_obj_wasm_end(Acc);
                false -> Acc
            end,
            IsLp = (not al_null(maps:get(Bi, Lend, nil))),
            Sp = case al_truthy(IsLp) of
                true -> maps:get("mchk-span", Fx, nil);
                false -> nil
            end,
            Gh = case (al_truthy(IsLp) andalso
                (not (Sp =:= nil orelse Sp =:= [])) andalso
                (not al_truthy(xa_be_wasm_o(Mc, "compact")))) of
                true ->
                    Gm = maps:get("ghoist", Sp, nil),
                    case (Gm =:= nil orelse Gm =:= []) of
                        true -> nil;
                        false -> maps:get(Bi, Gm, nil)
                    end;
                false -> nil
            end,
            Hlst = case (al_truthy(IsLp) andalso (not (Sp =:= nil orelse Sp =:= []))) of
                true ->
                    Lh = maps:get("lhoist", Sp, nil),
                    case (Lh =:= nil orelse Lh =:= []) of
                        true -> nil;
                        false -> maps:get(Bi, Lh, nil)
                    end;
                false -> nil
            end,
            Ve = case (al_truthy(IsLp) andalso
                (Gh =:= nil orelse Gh =:= []) andalso
                (Hlst =:= nil orelse Hlst =:= []) andalso
                (not al_truthy(xa_be_wasm_o(Mc, "compact"))) andalso
                (not (Sp =:= nil orelse Sp =:= [])) andalso
                al_null(maps:get(Bi, Inlif, nil)) andalso
                al_null(maps:get(al_wrap((Bi + 1)), Inlif, nil)) andalso
                al_null(maps:get(al_wrap((Bi + 1)), Nlbl, nil))) of
                true ->
                    Vlh = maps:get("vlh", Sp, nil),
                    case (Vlh =:= nil orelse Vlh =:= []) of
                        true -> nil;
                        false -> maps:get(Bi, Vlh, nil)
                    end;
                false -> nil
            end,
            case (not (Gh =:= nil orelse Gh =:= [])) of
                true -> Le = maps:get(Bi, Lend, nil),
                Gr = xa_be_wasm_scfg_emit_guarded_loop(
                    Blks,
                    Bi,
                    Le,
                    Lend,
                    Nlbl,
                    Stgts,
                    Inlif,
                    Iskip,
                    Gh,
                    Ls1,
                    Fx,
                    Mc,
                    A1
                ),
                xa_be_wasm_scfg_emit_blks(
                    Blks,
                    al_wrap((Le + 1)),
                    Nb,
                    Lend,
                    Nlbl,
                    Stgts,
                    Inlif,
                    Iskip,
                    al_nth(0, Gr),
                    Fx,
                    al_nth(2, Gr),
                    al_nth(1, Gr)
                );
                false -> case (not (Ve =:= nil orelse Ve =:= [])) of
                    true -> Vr = xa_be_wasm_scfg_emit_vlh(Blks, Bi, Ve, Ls1, A1, Fx, Mc),
                    Vcl = xa_be_wasm_scfg_close_loops(al_wrap((Bi + 1)), Lend, Ls1, al_car(Vr)),
                    xa_be_wasm_scfg_emit_blks(
                        Blks,
                        al_wrap((Bi + 2)),
                        Nb,
                        Lend,
                        Nlbl,
                        Stgts,
                        Inlif,
                        Iskip,
                        al_car(Vcl),
                        Fx,
                        al_cdr(Vr),
                        al_cdr(Vcl)
                    );
                    false -> Hr = case (Hlst =:= nil orelse Hlst =:= []) of
                        true -> al_cons(A1, Mc);
                        false -> xa_be_wasm_lhoist_emit_list(Hlst, Fx, Mc, A1)
                    end,
                    Ls2 = case al_truthy(IsLp) of
                        true -> al_cons(al_cons(loop, Bi), Ls1);
                        false -> Ls1
                    end,
                    A2 = case al_truthy(IsLp) of
                        true -> xa_obj_wasm_loop(64, al_car(Hr));
                        false -> al_car(Hr)
                    end,
                    Opn = case al_truthy(IsLp) of
                        true -> xa_be_wasm_scfg_open_blks(maps:get(Bi, Stgts, nil), Ls2, A2);
                        false -> al_cons(Ls2, A2)
                    end,
                    Fx1 = al_put(al_put(Fx, "lstack", al_car(Opn)), "cur-bi", Bi),
                    Il = maps:get(Bi, Inlif, nil),
                    R = case (Il =:= nil orelse Il =:= []) of
                        true -> xa_be_wasm_emit_blk(xa_air_v_blk_at(Blks, Bi), Bi, Fx1, al_cdr(Hr), al_cdr(Opn));
                        false -> xa_be_wasm_scfg_emit_inlif(Blks, Bi, Il, Fx1, al_cdr(Hr), al_cdr(Opn))
                    end,
                    Cl = xa_be_wasm_scfg_close_loops(Bi, Lend, al_car(Opn), al_car(R)),
                    xa_be_wasm_scfg_emit_blks(
                        Blks,
                        al_wrap((Bi + 1)),
                        Nb,
                        Lend,
                        Nlbl,
                        Stgts,
                        Inlif,
                        Iskip,
                        al_car(Cl),
                        Fx,
                        al_cdr(R),
                        al_cdr(Cl)
                    )
                end
            end
        end
    end.

%% Emit a function body using its certified reducible structured CFG plan (zero `$tpc`, zero `br_table`).
xa_be_wasm_scfg_emit_body(Fn, Fx, Mc) ->
    Scfg = maps:get("scfg", Fx, nil),
    Blks = al_nth(0, Scfg),
    Lend = al_nth(1, Scfg),
    Nlbl = al_nth(2, Scfg),
    Stgts = al_nth(3, Scfg),
    Inlif = al_nth(5, Scfg),
    Iskip = al_nth(6, Scfg),
    A0 = xa_be_wasm_init_slot_params(
        Fn,
        Fx,
        xa_be_wasm_pro(Fx, Mc, xa_be_wasm_alloc_pro(xa_air_fn_name(Fn), Mc, nil))
    ),
    A0b = case al_truthy(maps:get("use-tlim8", Fx, nil)) of
        true -> xa_obj_wasm_local_set(maps:get("tlim8", Fx, nil), xa_obj_wasm_global_get(xa_be_wasm_g_lim(8), A0));
        false -> A0
    end,
    Opn = xa_be_wasm_scfg_open_blks(maps:get(-1, Stgts, nil), nil, A0b),
    R = xa_be_wasm_scfg_emit_blks(
        Blks,
        0,
        maps:get("nb", Fx, nil),
        Lend,
        Nlbl,
        Stgts,
        Inlif,
        Iskip,
        al_car(Opn),
        Fx,
        Mc,
        al_cdr(Opn)
    ),
    al_cons(xa_obj_wasm_unreachable(al_car(R)), al_cdr(R)).

%% AIR fixture testing 2-deep nested natural loops, phi-swap diamonds, and 2-entry irreducible CFG fallback.
% local
xa_be_wasm_scfg_fixture() ->
    [
        'air-module',
        wasmscfg,
        [
            func,
            nested2,
            [[n, i64], [m, i64]],
            '->',
            [i64],
            [attrs, [effects, 'div'], [caps]],
            [block, entry, [[n, i64], [m, i64]], [jump, [outer, [i, 0], [i, 0]]]],
            [
                block,
                outer,
                [[i, i64], [acc, i64]],
                ['=', [co, b1], ['l.lt', i, n]],
                [br, co, [inner, [i, 0], acc], [done, acc]]
            ],
            [block, inner, [[j, i64], [s, i64]], ['=', [ci, b1], ['l.lt', j, m]], [br, ci, step, next]],
            [
                block,
                step,
                nil,
                ['=', [p, i64], ['l.mul', i, j]],
                ['=', [s1, i64], ['l.add', s, p]],
                ['=', [j1, i64], ['l.add', j, [i, 1]]],
                [jump, [inner, j1, s1]]
            ],
            [block, next, nil, ['=', [i1, i64], ['l.add', i, [i, 1]]], [jump, [outer, i1, s]]],
            [block, done, [[r, i64]], [ret, r]]
        ],
        [
            func,
            irred,
            [[c, b1], [n, i64]],
            '->',
            [i64],
            [attrs, [effects, 'div'], [caps]],
            [block, entry, [[c, b1], [n, i64]], [br, c, [ba, n, [i, 1]], [bb, n, [i, 2]]]],
            [
                block,
                ba,
                [[ka, i64], [sa, i64]],
                ['=', [da, b1], ['l.le', ka, [i, 0]]],
                ['=', [ka1, i64], ['l.sub', ka, [i, 1]]],
                ['=', [sa1, i64], ['l.add', sa, [i, 10]]],
                [br, da, [exit, sa], [bb, ka1, sa1]]
            ],
            [
                block,
                bb,
                [[kb, i64], [sb, i64]],
                ['=', [db, b1], ['l.le', kb, [i, 0]]],
                ['=', [kb1, i64], ['l.sub', kb, [i, 1]]],
                ['=', [sb1, i64], ['l.add', sb, [i, 3]]],
                [br, db, [exit, sb], [ba, kb1, sb1]]
            ],
            [block, exit, [[r, i64]], [ret, r]]
        ],
        [
            func,
            phi_swap,
            [[n, i64], [a, i64], [b, i64]],
            '->',
            [i64],
            [attrs, [effects, 'div'], [caps]],
            [block, entry, [[n, i64], [a, i64], [b, i64]], [jump, [hdr, n, a, b]]],
            [
                block,
                hdr,
                [[k, i64], [x, i64], [y, i64]],
                ['=', [z, b1], ['l.le', k, [i, 0]]],
                [br, z, done, step]
            ],
            [
                block,
                step,
                nil,
                ['=', [k1, i64], ['l.sub', k, [i, 1]]],
                ['=', [ny, i64], ['l.add', x, y]],
                [jump, [hdr, k1, y, ny]]
            ],
            [block, done, nil, [ret, x]]
        ]
    ].

%% Lower one fixture function from `xa-be-wasm-scfg-fixture`, verifying expected structured-vs-fallback dispatch mode.
% local
xa_be_wasm_scfg_fixture_fn(Fn, TypeI, ExpectScfg) ->
    Mc = al_put(#{}, "nogc", #{}),
    Fx = xa_be_wasm_mk_fx(Fn, nil, nil, nil, Mc),
    HasScfg = (not al_null(maps:get("scfg", Fx, nil))),
    HasDisp = (not al_null(maps:get("dispatch-depths", Fx, nil))),
    _ = case ((HasScfg =:= ExpectScfg) andalso (HasDisp =:= (not al_truthy(ExpectScfg)))) of
        true -> true;
        false -> error(("scfg fixture mode mismatch for " ++ al_str(xa_air_fn_name(Fn))))
    end,
    R = xa_be_wasm_emit_body(Fn, Fx, Mc),
    Pv = xa_be_wasm_param_vts(xa_air_fn_params(Fn), nil),
    Pp = xa_obj_wasm_pp_body(
        lists:reverse(al_car(R)),
        xa_list_len(Pv),
        lists:reverse(maps:get("ltypes", Fx, nil)),
        [126],
        0
    ),
    [TypeI, al_nth(2, Pp), xa_obj_wasm_pp_fix(al_nth(0, Pp), #{}, al_nth(3, Pp), nil)].

%% Emit the structured-CFG + irreducible-fallback selftest Wasm module to the path passed after `--`.
% !caps: (!io !fs)
xa_be_wasm_scfg_selftest_cli() ->
    Av = xa_obj_cli_after_dd(sys_argv()),
    Parsed = xa_air_parse_mod(xa_be_wasm_scfg_fixture()),
    M = case al_truthy(xa_air_err_p(Parsed)) of
        true -> error(al_cdr(Parsed));
        false -> al_cdr(Parsed)
    end,
    Chk = xa_air_verify_mod_opts(M, true),
    Fs = case al_truthy(al_car(Chk)) of
        true -> xa_air_mod_funcs(M);
        false -> error(xa_air_drv_join_errs(al_nth(1, Chk), ""))
    end,
    Bytes = xa_obj_wasm_emit(
        [
            [types | [[[126, 126], [126]], [[127, 126], [126]], [[126, 126, 126], [126]]]],
            [funcs | [
                xa_be_wasm_scfg_fixture_fn(al_nth(0, Fs), 0, true),
                xa_be_wasm_scfg_fixture_fn(al_nth(1, Fs), 1, nil),
                xa_be_wasm_scfg_fixture_fn(al_nth(2, Fs), 2, true)
            ]],
            [memory | [1, 1]],
            al_cons(globals, xa_be_wasm_globals(61440, 0, 0, #{})),
            [exports | [["nested2", 0, 0], ["irred", 0, 1], ["phi_swap", 0, 2], ["memory", 2, 0]]]
        ]
    ),
    xa_obj_write_file(al_car(Av), Bytes),
    0.

%% True when instruction `ins` may grow linear memory (requiring `$tlim8` refresh when hoisted).
xa_be_wasm_may_grow_p(Ins, Ng) ->
    Op = al_str(xa_air_inst_op(Ins)),
    case al_truthy(xa_be_wasm_safepoint_p(Ins, Ng)) of
        true -> true;
        false -> case (((Op =:= "call") orelse (Op =:= "call.u") orelse (Op =:= "call.rt")) andalso
            (not al_null(maps:get(xa_air_v_callee_name(xa_air_inst_args(Ins)), Ng, nil)))) of
            true -> nil;
            false -> case ((Op =:= "call.ext.raw") orelse
                (Op =:= "l.sys") orelse
                (Op =:= "l.store.wb") orelse
                (Op =:= "call") orelse
                (Op =:= "call.u") orelse
                (Op =:= "call.clo")) of
                true -> true;
                false -> case (Op =:= "call.rt") of
                    true -> Nm = xa_air_v_callee_name(xa_air_inst_args(Ins)),
                    (not ((Nm =:= "rt_w1d_vec_writable") orelse
    (Nm =:= "rt_w1d_in_nursery") orelse
    (Nm =:= "rt_w1d_hash_seed")));
                    false -> nil
                end
            end
        end
    end.

%% Key string for an indexed `l.loadx`/`l.storex` access `(base, idx, scale)` in `mchk` maps (NUL-separated).
% local
xa_be_wasm_mchk_xkey(Bnm, Inm, Sc) ->
    (al_str(Bnm) ++ (bytes_byte(0) ++ (al_str(Inm) ++ (bytes_byte(0) ++ al_str(Sc))))).

%% Record 64-bit SSA affine index aliases (`l.val.bits`, `l.val.from.i64`, `l.mov`, `(tag0)` `l.fix.word`, `l.add`/`l.sub` with small const) into `aff`.
% local
xa_be_wasm_mchk_aff_inst(Ins, Aff) ->
    Dsts = xa_air_inst_dsts(Ins),
    case ((Dsts =:= nil orelse Dsts =:= []) orelse
        al_pairp(al_cdr(Dsts)) orelse
        (not al_truthy(xa_be_wasm_vlh_i64_ty_p(xa_air_v_dst_type(al_car(Dsts)))))) of
        true -> Aff;
        false ->
            Dn = al_str(xa_air_v_dst_name(al_car(Dsts))),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            case ((Op =:= "l.val.bits") orelse
                (Op =:= "l.val.from.i64") orelse
                (Op =:= "l.mov") orelse
                ((Op =:= "l.fix.word") andalso al_truthy(xa_be_a64_attr_flag_p(xa_air_inst_attrs(Ins), "tag0")))) of
                true -> case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                    true ->
                        Vn = al_str(xa_air_v_op_arg1(al_car(Args))),
                        P = maps:get(Vn, Aff, nil),
                        al_put(Aff, Dn, case (P =:= nil orelse P =:= []) of
    true -> al_cons(Vn, 0);
    false -> P
end);
                    false -> Aff
                end;
                false -> case ((Op =:= "l.add") orelse (Op =:= "l.sub")) of
                    true -> case (not ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args)))) of
                        true -> Aff;
                        false ->
                            A0 = al_nth(0, Args),
                            A1 = al_nth(1, Args),
                            T0 = xa_air_v_op_tag(A0),
                            T1 = xa_air_v_op_tag(A1),
                            SubP = (Op =:= "l.sub"),
                            Vop = case ((T0 =:= var) andalso (T1 =:= 'imm-i')) of
                                true -> A0;
                                false -> case ((not al_truthy(SubP)) andalso (T0 =:= 'imm-i') andalso (T1 =:= var)) of
                                    true -> A1;
                                    false -> nil
                                end
                            end,
                            C0 = case ((T0 =:= var) andalso (T1 =:= 'imm-i')) of
                                true -> xa_air_v_op_arg1(A1);
                                false -> case ((not al_truthy(SubP)) andalso (T0 =:= 'imm-i') andalso (T1 =:= var)) of
                                    true -> xa_air_v_op_arg1(A0);
                                    false -> 0
                                end
                            end,
                            C = case al_truthy(SubP) of
                                true -> (0 - C0);
                                false -> C0
                            end,
                            case ((not (Vop =:= nil orelse Vop =:= [])) andalso (C >= -4096) andalso (C =< 4096)) of
                                true ->
                                    Vn_1 = al_str(xa_air_v_op_arg1(Vop)),
                                    P_1 = maps:get(Vn_1, Aff, nil),
                                    Rn = case (P_1 =:= nil orelse P_1 =:= []) of
                                        true -> Vn_1;
                                        false -> al_car(P_1)
                                    end,
                                    D = (case (P_1 =:= nil orelse P_1 =:= []) of
    true -> 0;
    false -> al_cdr(P_1)
end + C),
                                    case ((D >= -4096) andalso (D =< 4096)) of
                                        true -> al_put(Aff, Dn, al_cons(Rn, D));
                                        false -> Aff
                                    end;
                                false -> Aff
                            end
                    end;
                    false -> Aff
                end
            end
    end.

%% Collect SSA affine index map across instructions `ii..n-1` of a block.
% local
xa_be_wasm_mchk_aff_insts(Insts, Ii, N, Aff) ->
    case (Ii >= N) of
        true -> Aff;
        false ->
            xa_be_wasm_mchk_aff_insts(
                Insts,
                al_wrap((Ii + 1)),
                N,
                xa_be_wasm_mchk_aff_inst(xa_air_v_inst_at(Insts, Ii), Aff)
            )
    end.

%% Collect SSA affine index map across blocks `bi..nb-1`.
% local
xa_be_wasm_mchk_aff_blks(Blks, Bi, Nb, Aff) ->
    case (Bi >= Nb) of
        true -> Aff;
        false ->
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blks, Bi)),
            xa_be_wasm_mchk_aff_blks(
                Blks,
                al_wrap((Bi + 1)),
                Nb,
                xa_be_wasm_mchk_aff_insts(Insts, 0, xa_air_v_ninsts(Insts), Aff)
            )
    end.

%% Normalize `(inm0, sc, k0)` through affine map `aff` into `(cons norm-inm eff-k)`.
% local
xa_be_wasm_mchk_norm_idx(Inm0, Sc, K0, Aff) ->
    Ap = case ((not (Aff =:= nil orelse Aff =:= [])) andalso
        ((Sc == 1) orelse (Sc == 2) orelse (Sc == 4) orelse (Sc == 8))) of
        true -> maps:get(Inm0, Aff, nil);
        false -> nil
    end,
    case (Ap =:= nil orelse Ap =:= []) of
        true -> al_cons(Inm0, K0);
        false -> al_cons(al_car(Ap), (K0 + (al_cdr(Ap) * Sc)))
    end.

%% Extract `(list key eff-off width is-load raw-off)` for a fixed-offset or indexed `l.load*`/`l.store*`, or `nil`.
% local
xa_be_wasm_mchk_access(Ins, Valtbl, Aff) ->
    Op = al_str(xa_air_inst_op(Ins)),
    case ((Op =:= "l.load") orelse
        (Op =:= "l.load.imm") orelse
        (Op =:= "l.load.acq") orelse
        (Op =:= "l.load.sc")) of
        true -> Args = xa_air_inst_args(Ins),
        Ty = xa_be_wasm_imm_type(Args),
        Rest = case (Ty =:= nil orelse Ty =:= []) of
            true -> Args;
            false -> al_cdr(Args)
        end,
        Bop = al_nth(0, Rest),
        Off = case al_pairp(al_cdr(Rest)) of
            true -> al_nth(1, Rest);
            false -> ['imm-i', 0]
        end,
        D = al_car(xa_air_inst_dsts(Ins)),
        Mty = case (Ty =:= nil orelse Ty =:= []) of
            true -> xa_be_wasm_tyname(xa_air_v_dst_type(D));
            false -> Ty
        end,
        case ((xa_air_v_op_tag(Bop) =:= var) andalso
            (xa_air_v_op_tag(Off) =:= 'imm-i') andalso
            (xa_air_v_op_arg1(Off) >= -2147483648) andalso
            (xa_air_v_op_arg1(Off) =< 2147483647)) of
            true ->
                K = xa_air_v_op_arg1(Off),
                [al_str(xa_air_v_op_arg1(Bop)), K, xa_be_wasm_mem_width(Mty), true, K];
            false -> nil
        end;
        false -> case ((Op =:= "l.store") orelse (Op =:= "l.store.rel") orelse (Op =:= "l.store.sc")) of
            true -> Args_1 = xa_air_inst_args(Ins),
            Ty_1 = xa_be_wasm_imm_type(Args_1),
            Rest_1 = case (Ty_1 =:= nil orelse Ty_1 =:= []) of
                true -> Args_1;
                false -> al_cdr(Args_1)
            end,
            Bop_1 = al_nth(0, Rest_1),
            Off_1 = al_nth(1, Rest_1),
            Vop = al_nth(2, Rest_1),
            Mty_1 = case (Ty_1 =:= nil orelse Ty_1 =:= []) of
                true -> xa_be_wasm_tyname(xa_air_v_op_type(Vop, Valtbl));
                false -> Ty_1
            end,
            case ((xa_air_v_op_tag(Bop_1) =:= var) andalso
                (xa_air_v_op_tag(Off_1) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(Off_1) >= -2147483648) andalso
                (xa_air_v_op_arg1(Off_1) =< 2147483647)) of
                true ->
                    K_1 = xa_air_v_op_arg1(Off_1),
                    [al_str(xa_air_v_op_arg1(Bop_1)), K_1, xa_be_wasm_mem_width(Mty_1), nil, K_1];
                false -> nil
            end;
            false -> case (Op =:= "l.loadx") of
                true -> Args_2 = xa_air_inst_args(Ins),
                Ty_2 = xa_be_wasm_imm_type(Args_2),
                Rest_2 = case (Ty_2 =:= nil orelse Ty_2 =:= []) of
                    true -> Args_2;
                    false -> al_cdr(Args_2)
                end,
                Bop_2 = al_nth(0, Rest_2),
                Iop = al_nth(1, Rest_2),
                Sop = al_nth(2, Rest_2),
                Off_2 = case (xa_list_len(Rest_2) >= 4) of
                    true -> al_nth(3, Rest_2);
                    false -> ['imm-i', 0]
                end,
                D_1 = al_car(xa_air_inst_dsts(Ins)),
                Mty_2 = case (Ty_2 =:= nil orelse Ty_2 =:= []) of
                    true -> xa_be_wasm_tyname(xa_air_v_dst_type(D_1));
                    false -> Ty_2
                end,
                case ((xa_air_v_op_tag(Bop_2) =:= var) andalso
                    (xa_air_v_op_tag(Iop) =:= var) andalso
                    (xa_air_v_op_tag(Sop) =:= 'imm-i') andalso
                    (xa_air_v_op_tag(Off_2) =:= 'imm-i')) of
                    true ->
                        Sc = xa_air_v_op_arg1(Sop),
                        K0 = xa_air_v_op_arg1(Off_2),
                        Nm = xa_be_wasm_mchk_norm_idx(al_str(xa_air_v_op_arg1(Iop)), Sc, K0, Aff),
                        K_2 = al_cdr(Nm),
                        case ((K_2 >= -2147483648) andalso (K_2 =< 2147483647)) of
                            true ->
                                [
                                    xa_be_wasm_mchk_xkey(xa_air_v_op_arg1(Bop_2), al_car(Nm), Sc),
                                    K_2,
                                    xa_be_wasm_mem_width(Mty_2),
                                    true,
                                    K0
                                ];
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> case (Op =:= "l.storex") of
                    true -> Args_3 = xa_air_inst_args(Ins),
                    Ty_3 = xa_be_wasm_imm_type(Args_3),
                    Rest_3 = case (Ty_3 =:= nil orelse Ty_3 =:= []) of
                        true -> Args_3;
                        false -> al_cdr(Args_3)
                    end,
                    N = xa_list_len(Rest_3),
                    Bop_3 = al_nth(0, Rest_3),
                    Iop_1 = al_nth(1, Rest_3),
                    Sop_1 = al_nth(2, Rest_3),
                    Off_3 = case (N >= 5) of
                        true -> al_nth(3, Rest_3);
                        false -> ['imm-i', 0]
                    end,
                    Vop_1 = al_nth(al_wrap((N - 1)), Rest_3),
                    Mty_3 = case (Ty_3 =:= nil orelse Ty_3 =:= []) of
                        true -> xa_be_wasm_tyname(xa_air_v_op_type(Vop_1, Valtbl));
                        false -> Ty_3
                    end,
                    case ((xa_air_v_op_tag(Bop_3) =:= var) andalso
                        (xa_air_v_op_tag(Iop_1) =:= var) andalso
                        (xa_air_v_op_tag(Sop_1) =:= 'imm-i') andalso
                        (xa_air_v_op_tag(Off_3) =:= 'imm-i')) of
                        true ->
                            Sc_1 = xa_air_v_op_arg1(Sop_1),
                            K0_1 = xa_air_v_op_arg1(Off_3),
                            Nm_1 = xa_be_wasm_mchk_norm_idx(al_str(xa_air_v_op_arg1(Iop_1)), Sc_1, K0_1, Aff),
                            K_3 = al_cdr(Nm_1),
                            case ((K_3 >= -2147483648) andalso (K_3 =< 2147483647)) of
                                true ->
                                    [
                                        xa_be_wasm_mchk_xkey(xa_air_v_op_arg1(Bop_3), al_car(Nm_1), Sc_1),
                                        K_3,
                                        xa_be_wasm_mem_width(Mty_3),
                                        nil,
                                        K0_1
                                    ];
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> nil
                end
            end
        end
    end.

%% True when offset map `om` (`off -> width`) covers `[k, k + w)`.
% local
xa_be_wasm_mchk_covered_p(Ks, Om, K, W) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false ->
            K0 = al_car(Ks),
            W0 = maps:get(K0, Om, nil),
            case ((K0 =< K) andalso ((K + W) =< (K0 + W0))) of
                true -> true;
                false -> xa_be_wasm_mchk_covered_p(al_cdr(Ks), Om, K, W)
            end
    end.

%% Record proven checked span `[k, k + w)` for base `bnm` in check map `cm`.
% local
xa_be_wasm_mchk_add(Cm, Bnm, K, W) ->
    Om = begin
        V = maps:get(Bnm, Cm, nil),
        case (V =:= nil orelse V =:= []) of
            true -> #{};
            false -> V
        end
    end,
    Old = maps:get(K, Om, nil),
    al_put(Cm, Bnm, al_put(Om, K, case ((Old =:= nil orelse Old =:= []) orelse (W > Old)) of
    true -> W;
    false -> Old
end)).

%% Intersect two offset maps `om1` and `om2` (`off -> min(w1, w2)`).
% local
xa_be_wasm_mchk_inter_om(Ks, Om1, Om2, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            W1 = maps:get(K, Om1, nil),
            W2 = maps:get(K, Om2, nil),
            xa_be_wasm_mchk_inter_om(
                al_cdr(Ks),
                Om1,
                Om2,
                case (W2 =:= nil orelse W2 =:= []) of
                    true -> Acc;
                    false ->
                        al_put(Acc, K, case (W1 < W2) of
                    true -> W1;
                    false -> W2
                end)
                end
            )
    end.

%% Intersect two base-check maps `cm1` and `cm2`.
% local
xa_be_wasm_mchk_inter(Ks, Cm1, Cm2, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            B = al_car(Ks),
            Om2 = maps:get(B, Cm2, nil),
            case (Om2 =:= nil orelse Om2 =:= []) of
                true -> xa_be_wasm_mchk_inter(al_cdr(Ks), Cm1, Cm2, Acc);
                false ->
                    Om = xa_be_wasm_mchk_inter_om(maps:keys(maps:get(B, Cm1, nil)), maps:get(B, Cm1, nil), Om2, #{}),
                    xa_be_wasm_mchk_inter(
                        al_cdr(Ks),
                        Cm1,
                        Cm2,
                        case (al_len(Om) > 0) of
                            true -> al_put(Acc, B, Om);
                            false -> Acc
                        end
                    )
            end
    end.

%% Meet proven check maps across all strictly-preceding predecessors `ps` of block `bi`.
% local
xa_be_wasm_mchk_meet(Ps, Bi, Outs, Found, Cur) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true ->
            case al_truthy(Found) of
                true -> Cur;
                false -> #{}
            end;
        false ->
            P = al_car(Ps),
            case (P >= Bi) of
                true -> #{};
                false ->
                    Om = maps:get(P, Outs, nil),
                    case (Om =:= nil orelse Om =:= []) of
                        true -> #{};
                        false ->
                            xa_be_wasm_mchk_meet(
                                al_cdr(Ps),
                                Bi,
                                Outs,
                                true,
                                case (not al_truthy(Found)) of
                                    true -> Om;
                                    false -> xa_be_wasm_mchk_inter(maps:keys(Cur), Cur, Om, #{})
                                end
                            )
                    end
            end
    end.

%% True when `ins` is a pure, non-trapping, non-memory instruction safe to cross when coalescing loads on one base.
% local
xa_be_wasm_mchk_pure_p(Ins) ->
    Op = al_str(xa_air_inst_op(Ins)),
    xa_be_wasm_str_case(
        Op,
        (("h.const")("h.refine", "l.mov", "l.val.bits", "l.fix.word", "l.tag", "l.untag", "l.addr", "l.ptr.add", "l.i64.to.ptr", "l.ptr.to.i64", "l.add", "l.sub", "l.mul", "l.and", "l.or", "l.xor", "l.shl", "l.shr", "l.sar", "l.eq", "l.ne", "l.lt", "l.le", "l.gt", "l.ge", "l.ult", "l.ule", "l.ugt", "l.uge", "l.select", "l.zext", "l.sext", "l.trunc", "l.bitcast", "l.not", "l.neg", "l.clz", "l.ctz", "l.popcnt", "l.bswap", "l.fadd", "l.fsub", "l.fmul", "l.fdiv", "l.fcmp", "l.fmin", "l.fmax", "l.fsqrt", "l.ffloor", "l.fceil", "l.ftrunc", "l.cvt.i64.f64", "l.cvt.f64.i64", "l.cvt.f32.f64", "l.cvt.f64.f32", "l.tc.load", "l.cpu.has"))(true),
        else_(nil)
    ).

%% Look ahead across consecutive pure ops and loads on the same base `bnm` to compute coalescable `[lo, hi)`.
% local
xa_be_wasm_mchk_span_ahead(Insts, J, N, Bnm, Lo, Hi, Cnt, Valtbl, Aff) ->
    case (J >= N) of
        true ->
            case ((Cnt >= 2) andalso ((Hi - Lo) =< 4096)) of
                true -> al_cons(Lo, (Hi - Lo));
                false -> nil
            end;
        false ->
            Ins = xa_air_v_inst_at(Insts, J),
            Acc = xa_be_wasm_mchk_access(Ins, Valtbl, Aff),
            case ((not (Acc =:= nil orelse Acc =:= [])) andalso
                al_truthy(al_nth(3, Acc)) andalso
                (al_nth(0, Acc) =:= Bnm)) of
                true -> K = al_nth(1, Acc),
                E = (K + al_nth(2, Acc)),
                Nlo = case (K < Lo) of
                    true -> K;
                    false -> Lo
                end,
                Nhi = case (E > Hi) of
                    true -> E;
                    false -> Hi
                end,
                case ((Nhi - Nlo) =< 4096) of
                    true -> xa_be_wasm_mchk_span_ahead(
                        Insts,
                        al_wrap((J + 1)),
                        N,
                        Bnm,
                        Nlo,
                        Nhi,
                        al_wrap((Cnt + 1)),
                        Valtbl,
                        Aff
                    );
                    false -> case (Cnt >= 2) of
                        true -> al_cons(Lo, (Hi - Lo));
                        false -> nil
                    end
                end;
                false -> case al_truthy(xa_be_wasm_mchk_pure_p(Ins)) of
                    true -> xa_be_wasm_mchk_span_ahead(Insts, al_wrap((J + 1)), N, Bnm, Lo, Hi, Cnt, Valtbl, Aff);
                    false -> case ((Cnt >= 2) andalso ((Hi - Lo) =< 4096)) of
                        true -> al_cons(Lo, (Hi - Lo));
                        false -> nil
                    end
                end
            end
    end.

%% Scan instructions `ii..n-1` of block `bi` recording redundant checks (`skip`) and coalesced spans (`spans`).
% local
xa_be_wasm_mchk_insts(Insts, Ii, N, Bi, Cur, Skip, Spans, Ng, Valtbl, Aff) ->
    case (Ii >= N) of
        true -> [Cur, Skip, Spans];
        false ->
            Ins = xa_air_v_inst_at(Insts, Ii),
            case al_truthy(xa_be_wasm_safepoint_p(Ins, Ng)) of
                true ->
                    xa_be_wasm_mchk_insts(
                        Insts,
                        al_wrap((Ii + 1)),
                        N,
                        Bi,
                        xa_be_wasm_mchk_alloc_seed(Ins),
                        Skip,
                        Spans,
                        Ng,
                        Valtbl,
                        Aff
                    );
                false ->
                    Acc = xa_be_wasm_mchk_access(Ins, Valtbl, Aff),
                    case (Acc =:= nil orelse Acc =:= []) of
                        true -> xa_be_wasm_mchk_insts(Insts, al_wrap((Ii + 1)), N, Bi, Cur, Skip, Spans, Ng, Valtbl, Aff);
                        false ->
                            Bnm = al_nth(0, Acc),
                            K = al_nth(1, Acc),
                            W = al_nth(2, Acc),
                            IsLd = al_nth(3, Acc),
                            K0 = al_nth(4, Acc),
                            Om = maps:get(Bnm, Cur, nil),
                            Key = al_wrap((al_wrap((Bi * 4294967296)) + Ii)),
                            case (not al_null(maps:get(Key, Skip, nil))) of
                                true -> xa_be_wasm_mchk_insts(
                                    Insts,
                                    al_wrap((Ii + 1)),
                                    N,
                                    Bi,
                                    xa_be_wasm_mchk_add(Cur, Bnm, K, W),
                                    Skip,
                                    Spans,
                                    Ng,
                                    Valtbl,
                                    Aff
                                );
                                false -> case ((not (Om =:= nil orelse Om =:= [])) andalso
                                    al_truthy(xa_be_wasm_mchk_covered_p(maps:keys(Om), Om, K, W))) of
                                    true -> xa_be_wasm_mchk_insts(
                                        Insts,
                                        al_wrap((Ii + 1)),
                                        N,
                                        Bi,
                                        Cur,
                                        al_put(Skip, Key, true),
                                        Spans,
                                        Ng,
                                        Valtbl,
                                        Aff
                                    );
                                    false -> Sp = case al_truthy(IsLd) of
                                        true -> xa_be_wasm_mchk_span_ahead(Insts, al_wrap((Ii + 1)), N, Bnm, K, (K + W), 1, Valtbl, Aff);
                                        false -> nil
                                    end,
                                    case ((not (Sp =:= nil orelse Sp =:= [])) andalso (al_cdr(Sp) > W)) of
                                        true ->
                                            Kmin = (K0 + (al_car(Sp) - K)),
                                            xa_be_wasm_mchk_insts(
                                                Insts,
                                                al_wrap((Ii + 1)),
                                                N,
                                                Bi,
                                                xa_be_wasm_mchk_add(Cur, Bnm, al_car(Sp), al_cdr(Sp)),
                                                Skip,
                                                al_put(Spans, Key, al_cons(Kmin, al_cdr(Sp))),
                                                Ng,
                                                Valtbl,
                                                Aff
                                            );
                                        false ->
                                            xa_be_wasm_mchk_insts(
                                                Insts,
                                                al_wrap((Ii + 1)),
                                                N,
                                                Bi,
                                                xa_be_wasm_mchk_add(Cur, Bnm, K, W),
                                                Skip,
                                                Spans,
                                                Ng,
                                                Valtbl,
                                                Aff
                                            )
                                    end
                                end
                            end
                    end
            end
    end.

%% Run forward bounds-check elimination and intra-block load-span coalescing across blocks `bi..nb-1`.
% local
xa_be_wasm_mchk_blks(Blks, Bi, Nb, Preds, Lend, Outs, Skip, Spans, Ng, Valtbl, Aff) ->
    case (Bi >= Nb) of
        true -> al_cons(Skip, Spans);
        false ->
            InM = case ((Bi =:= 0) orelse (not al_null(maps:get(Bi, Lend, nil)))) of
                true -> #{};
                false -> xa_be_wasm_mchk_meet(maps:get(Bi, Preds, nil), Bi, Outs, nil, #{})
            end,
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blks, Bi)),
            R = xa_be_wasm_mchk_insts(Insts, 0, xa_air_v_ninsts(Insts), Bi, InM, Skip, Spans, Ng, Valtbl, Aff),
            xa_be_wasm_mchk_blks(
                Blks,
                al_wrap((Bi + 1)),
                Nb,
                Preds,
                Lend,
                al_put(Outs, Bi, al_nth(0, R)),
                al_nth(1, R),
                al_nth(2, R),
                Ng,
                Valtbl,
                Aff
            )
    end.

%% Scan instructions in `H..E` checking zero safepoints/growth, recording defined vars, stores, and trapping ops.
% local
xa_be_wasm_lh_scan_insts(Insts, Ii, N, Ng, Defs, HasSt, HasTrap) ->
    case (Ii >= N) of
        true -> [true, Defs, HasSt, HasTrap];
        false ->
            Ins = xa_air_v_inst_at(Insts, Ii),
            Op = al_str(xa_air_inst_op(Ins)),
            case (al_truthy(xa_be_wasm_safepoint_p(Ins, Ng)) orelse al_truthy(xa_be_wasm_may_grow_p(Ins, Ng))) of
                true -> [nil, Defs, HasSt, HasTrap];
                false ->
                    CallP = ((Op =:= "call") orelse (Op =:= "call.u") orelse (Op =:= "call.rt")),
                    St2 = case HasSt of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case CallP of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    ((Op =:= "l.store") orelse
                                        (Op =:= "l.store.rel") orelse
                                        (Op =:= "l.store.sc") orelse
                                        (Op =:= "l.store.vol") orelse
                                        (Op =:= "l.storex") orelse
                                        (Op =:= "v.store") orelse
                                        (Op =:= "l.tc.store") orelse
                                        (Op =:= "l.memcpy") orelse
                                        (Op =:= "l.memset") orelse
                                        (Op =:= "l.cas") orelse
                                        (Op =:= "l.xchg") orelse
                                        (Op =:= "l.xadd") orelse
                                        (Op =:= "l.hp.set") orelse
                                        (Op =:= "l.hl.set"))
                            end
                    end,
                    Tr2 = case HasTrap of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case CallP of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    ((Op =:= "l.sdiv") orelse (Op =:= "l.srem") orelse (Op =:= "l.udiv") orelse (Op =:= "l.urem"))
                            end
                    end,
                    Defs2 = xa_be_wasm_lh_add_params(xa_air_inst_dsts(Ins), Defs),
                    xa_be_wasm_lh_scan_insts(Insts, al_wrap((Ii + 1)), N, Ng, Defs2, St2, Tr2)
            end
    end.

%% True when terminator `tm` has no hidden back-edges (`jump`/`br`/`ret`/`tailcall`/`trap`/`unreachable`).
% local
xa_be_wasm_lh_term_safe_p(Tm) ->
    case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false ->
            Op = al_str(xa_air_term_op(Tm)),
            ((Op =:= "jump") orelse
                (Op =:= "br") orelse
                (Op =:= "ret") orelse
                (Op =:= "tailcall") orelse
                (Op =:= "trap") orelse
                (Op =:= "unreachable"))
    end.

%% Scan blocks `bi..le` for purity/no-grow, collecting `(list ok defs has-st has-early has-trap ninsts)`.
% local
xa_be_wasm_lh_scan_blks(Blks, Bi, Lh, Le, Bidx, Ng, Defs, HasSt, HasEarly, HasTrap, Ninsts) ->
    case (Bi > Le) of
        true -> [true, Defs, HasSt, HasEarly, HasTrap, Ninsts];
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Insts = xa_air_blk_insts(B),
            Ni = xa_air_v_ninsts(Insts),
            Defs0 = case (Bi =:= Lh) of
                true -> Defs;
                false -> xa_be_wasm_lh_add_params(xa_air_blk_params(B), Defs)
            end,
            Ir = xa_be_wasm_lh_scan_insts(Insts, 0, Ni, Ng, Defs0, HasSt, HasTrap),
            case (not al_truthy(al_nth(0, Ir))) of
                true -> [nil, Defs, HasSt, HasEarly, HasTrap, Ninsts];
                false ->
                    Tm = xa_air_blk_term(B),
                    SafeTm = case (Bi =:= Lh) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_be_wasm_lh_term_safe_p(Tm)
                    end,
                    case (not al_truthy(SafeTm)) of
                        true -> [nil, Defs, HasSt, HasEarly, HasTrap, Ninsts];
                        false ->
                            Early2 = case HasEarly of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    ((not (Bi =:= Lh)) andalso (not al_truthy(xa_be_wasm_lh_term_in_loop_p(Tm, Lh, Le, Bidx))))
                            end,
                            xa_be_wasm_lh_scan_blks(
                                Blks,
                                al_wrap((Bi + 1)),
                                Lh,
                                Le,
                                Bidx,
                                Ng,
                                al_nth(1, Ir),
                                al_nth(2, Ir),
                                Early2,
                                al_nth(3, Ir),
                                al_wrap((Ninsts + Ni))
                            )
                    end
            end
    end.

%% Add destination/parameter names `ps` to defined-in-loop map `defs`.
xa_be_wasm_lh_add_params(Ps, Defs) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Defs;
        false -> xa_be_wasm_lh_add_params(al_cdr(Ps), al_put(Defs, al_str(xa_air_v_dst_name(al_car(Ps))), true))
    end.

%% Extract the list of target operands from a `jump` or `br` terminator `tm`, or `nil`.
% local
xa_be_wasm_lh_term_tgts(Tm) ->
    case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false ->
            Op = al_str(xa_air_term_op(Tm)),
            Args = xa_air_term_args(Tm),
            case (Op =:= "jump") of
                true -> [al_nth(0, Args)];
                false -> case (Op =:= "br") of
                    true -> [al_nth(1, Args), al_nth(2, Args)];
                    false -> nil
                end
            end
    end.

%% True when terminator `tm` only branches/jumps to blocks within `[lh, le]` (no `ret`/`trap`/`tailcall`/external exit).
% local
xa_be_wasm_lh_term_in_loop_p(Tm, Lh, Le, Bidx) ->
    Ts = xa_be_wasm_lh_term_tgts(Tm),
    case (Ts =:= nil orelse Ts =:= []) of
        true -> nil;
        false -> xa_be_wasm_lh_tgts_in_p(Ts, Lh, Le, Bidx)
    end.

%% True when every target label in `ts` resolves to a block index in `[lh, le]`.
% local
xa_be_wasm_lh_tgts_in_p(Ts, Lh, Le, Bidx) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> true;
        false ->
            Ti = maps:get(al_str(xa_air_v_op_arg1(al_car(Ts))), Bidx, nil),
            case ((not (Ti =:= nil orelse Ti =:= [])) andalso (Ti >= Lh) andalso (Ti =< Le)) of
                true -> xa_be_wasm_lh_tgts_in_p(al_cdr(Ts), Lh, Le, Bidx);
                false -> nil
            end
    end.

%% Find index of block parameter named `nm` in `ps`, or -1.
% local
xa_be_wasm_lh_param_idx(Ps, Nm, I) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> -1;
        false -> case (al_str(xa_air_v_dst_name(al_car(Ps))) =:= Nm) of
            true -> I;
            false -> xa_be_wasm_lh_param_idx(al_cdr(Ps), Nm, al_wrap((I + 1)))
        end
    end.

%% Find instruction defining `nm` in `insts`, or `nil`.
% local
xa_be_wasm_lh_find_def(Insts, Ii, N, Nm) ->
    case (Ii >= N) of
        true -> nil;
        false ->
            Ins = xa_air_v_inst_at(Insts, Ii),
            Ds = xa_air_inst_dsts(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso (al_str(xa_air_v_dst_name(al_car(Ds))) =:= Nm)) of
                true -> Ins;
                false -> xa_be_wasm_lh_find_def(Insts, al_wrap((Ii + 1)), N, Nm)
            end
    end.

%% True when `st` is a supported power-of-two positive loop induction step (`1`, `8`, `16`, or `32`).
% local
xa_be_wasm_lh_step_ok_p(St) ->
    ((St == 1) orelse (St == 8) orelse (St == 16) orelse (St == 32)).

%% Record `(l.sar x (i 3))` affine untagging in `sar3` (`dst -> (cons root-nm delta-untagged)`).
% local
xa_be_wasm_lh_sar3_inst(Ins, Aff, Sar3) ->
    case (not (al_str(xa_air_inst_op(Ins)) =:= "l.sar")) of
        true -> Sar3;
        false ->
            Ds = xa_air_inst_dsts(Ins),
            Args = xa_air_inst_args(Ins),
            case (not ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                al_truthy(xa_be_wasm_vlh_i64_ty_p(xa_air_v_dst_type(al_car(Ds)))) andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args)))) of
                true -> Sar3;
                false ->
                    A0 = al_nth(0, Args),
                    A1 = al_nth(1, Args),
                    case (not ((xa_air_v_op_tag(A0) =:= var) andalso
                        (xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(A1) == 3))) of
                        true -> Sar3;
                        false ->
                            Dn = al_str(xa_air_v_dst_name(al_car(Ds))),
                            Vn = al_str(xa_air_v_op_arg1(A0)),
                            P = maps:get(Vn, Aff, nil),
                            case (P =:= nil orelse P =:= []) of
                                true -> al_put(Sar3, Dn, al_cons(Vn, 0));
                                false -> case ((al_div(al_cdr(P), 8) * 8) == al_cdr(P)) of
                                    true -> al_put(Sar3, Dn, al_cons(al_car(P), al_div(al_cdr(P), 8)));
                                    false -> Sar3
                                end
                            end
                    end
            end
    end.

%% Collect `(l.sar x (i 3))` untagging entries across instructions `ii..n-1` of a block.
% local
xa_be_wasm_lh_sar3_insts(Insts, Ii, N, Aff, Sar3) ->
    case (Ii >= N) of
        true -> Sar3;
        false ->
            xa_be_wasm_lh_sar3_insts(
                Insts,
                al_wrap((Ii + 1)),
                N,
                Aff,
                xa_be_wasm_lh_sar3_inst(xa_air_v_inst_at(Insts, Ii), Aff, Sar3)
            )
    end.

%% Collect `(l.sar x (i 3))` untagging entries across blocks `bi..nb-1`.
% local
xa_be_wasm_lh_sar3_blks(Blks, Bi, Nb, Aff, Sar3) ->
    case (Bi >= Nb) of
        true -> Sar3;
        false ->
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blks, Bi)),
            xa_be_wasm_lh_sar3_blks(
                Blks,
                al_wrap((Bi + 1)),
                Nb,
                Aff,
                xa_be_wasm_lh_sar3_insts(Insts, 0, xa_air_v_ninsts(Insts), Aff, Sar3)
            )
    end.

%% Keep only zero pre-shift delta `sar3` entries (sound for Mode 1 `lhoist` over all signed 64-bit `iv`).
xa_be_wasm_lh_sar3_zero(Ks, Sar3, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            V = maps:get(K, Sar3, nil),
            xa_be_wasm_lh_sar3_zero(
                al_cdr(Ks),
                Sar3,
                case ((is_list(V) andalso V =/= []) andalso (al_cdr(V) == 0)) of
                    true -> al_put(Acc, K, V);
                    false -> Acc
                end
            )
    end.

%% Check whether a single back-edge arg list `args` increments `iv-nm` (at `iv-pi`) by a uniform power-of-two step
%% (`1`, `8`, `16`, or `32`) and intersect `inv-map` to keep only loop-invariant header params.
% local
xa_be_wasm_lh_chk_edge(Args, IvPi, IvNm, Hps, Aff, InvMap, WantStep) ->
    case (IvPi >= xa_list_len(Args)) of
        true -> nil;
        false ->
            A = al_nth(IvPi, Args),
            case (not (xa_air_v_op_tag(A) =:= var)) of
                true -> nil;
                false ->
                    Ap = maps:get(al_str(xa_air_v_op_arg1(A)), Aff, nil),
                    case ((not (Ap =:= nil orelse Ap =:= [])) andalso
                        (al_car(Ap) =:= IvNm) andalso
                        al_truthy(xa_be_wasm_lh_step_ok_p(al_cdr(Ap))) andalso
                        ((WantStep == 0) orelse (al_cdr(Ap) == WantStep))) of
                        true -> al_cons(al_cdr(Ap), xa_be_wasm_lh_keep_inv(Hps, Args, InvMap));
                        false -> nil
                    end
            end
    end.

%% Keep only header params in `inv-map` whose incoming back-edge arg is that exact same param var.
% local
xa_be_wasm_lh_keep_inv(Hps, Args, InvMap) ->
    case ((Hps =:= nil orelse Hps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> InvMap;
        false ->
            Pn = al_str(xa_air_v_dst_name(al_car(Hps))),
            A = al_car(Args),
            Same = ((xa_air_v_op_tag(A) =:= var) andalso (al_str(xa_air_v_op_arg1(A)) =:= Pn)),
            xa_be_wasm_lh_keep_inv(
                al_cdr(Hps),
                al_cdr(Args),
                case al_truthy(Same) of
                    true -> InvMap;
                    false -> al_put(InvMap, Pn, nil)
                end
            )
    end.

%% Collect all back-edge arg lists targeting block label `hlbl` across blocks `bi..le` (chasing 1 trivial latch hop).
% local
xa_be_wasm_lh_back_args(Blks, Bi, Le, Hlbl, Acc) ->
    case (Bi > Le) of
        true -> Acc;
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Tm = xa_air_blk_term(B),
            xa_be_wasm_lh_back_args(
                Blks,
                al_wrap((Bi + 1)),
                Le,
                Hlbl,
                xa_be_wasm_lh_tgt_args(xa_be_wasm_lh_term_tgts(Tm), Hlbl, Acc)
            )
    end.

%% Append arg lists of targets matching `hlbl`.
% local
xa_be_wasm_lh_tgt_args(Ts, Hlbl, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Acc;
        false ->
            T0 = al_car(Ts),
            xa_be_wasm_lh_tgt_args(
                al_cdr(Ts),
                Hlbl,
                case (al_str(xa_air_v_op_arg1(T0)) =:= Hlbl) of
                    true -> al_cons(xa_air_v_op_arg2(T0), Acc);
                    false -> Acc
                end
            )
    end.

%% Resolve a trivial jump-only latch block (`0` insts, single `(jump hlbl ...)`) back 1 hop to its incoming edges.
% local
xa_be_wasm_lh_resolve_latch(Blks, Lh, Le, Hlbl, Bidx) ->
    Direct = xa_be_wasm_lh_back_args(Blks, Lh, Le, Hlbl, nil),
    case (not ((is_list(Direct) andalso Direct =/= []) andalso al_null(al_cdr(Direct)))) of
        true -> Direct;
        false ->
            Latch = xa_be_wasm_lh_find_latch(Blks, Lh, Le, Hlbl),
            case (Latch =:= nil orelse Latch =:= []) of
                true -> Direct;
                false ->
                    Lb = xa_air_v_blk_at(Blks, Latch),
                    Lps = xa_air_blk_params(Lb),
                    Largs = al_car(Direct),
                    Inc = xa_be_wasm_lh_back_args(Blks, Lh, Le, al_str(xa_air_blk_name(Lb)), nil),
                    case (Inc =:= nil orelse Inc =:= []) of
                        true -> Direct;
                        false -> xa_be_wasm_lh_subst_edges(Inc, Lps, Largs, nil)
                    end
            end
    end.

%% Find a jump-only latch block in `[lh+1, le]` whose sole terminator is `(jump hlbl ...)`.
% local
xa_be_wasm_lh_find_latch(Blks, Bi, Le, Hlbl) ->
    case (Bi > Le) of
        true -> nil;
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Tm = xa_air_blk_term(B),
            case ((xa_air_v_ninsts(xa_air_blk_insts(B)) =:= 0) andalso
                (not (Tm =:= nil orelse Tm =:= [])) andalso
                (al_str(xa_air_term_op(Tm)) =:= "jump") andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, xa_air_term_args(Tm)))) =:= Hlbl)) of
                true -> Bi;
                false -> xa_be_wasm_lh_find_latch(Blks, al_wrap((Bi + 1)), Le, Hlbl)
            end
    end.

%% Substitute latch params `lps` with each incoming edge's args in `largs`.
% local
xa_be_wasm_lh_subst_edges(Inc, Lps, Largs, Acc) ->
    case (Inc =:= nil orelse Inc =:= []) of
        true -> Acc;
        false ->
            Pm = xa_be_wasm_lh_zip_pm(Lps, al_car(Inc), #{}),
            xa_be_wasm_lh_subst_edges(
                al_cdr(Inc),
                Lps,
                Largs,
                al_cons(xa_be_wasm_lh_subst_args(Largs, Pm, nil), Acc)
            )
    end.

%% Zip latch param names to incoming arg operands.
% local
xa_be_wasm_lh_zip_pm(Ps, Xs, M) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Xs =:= nil orelse Xs =:= [])) of
        true -> M;
        false ->
            xa_be_wasm_lh_zip_pm(
                al_cdr(Ps),
                al_cdr(Xs),
                al_put(M, al_str(xa_air_v_dst_name(al_car(Ps))), al_car(Xs))
            )
    end.

%% Substitute latch param vars in `args` through `pm`.
% local
xa_be_wasm_lh_subst_args(Args, Pm, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Args),
            Rep = case (xa_air_v_op_tag(A) =:= var) of
                true -> maps:get(al_str(xa_air_v_op_arg1(A)), Pm, nil);
                false -> nil
            end,
            xa_be_wasm_lh_subst_args(
                al_cdr(Args),
                Pm,
                al_cons(case (Rep =:= nil orelse Rep =:= []) of
                    true -> A;
                    false -> Rep
                end, Acc)
            )
    end.

%% Validate all back-edges in `edges` for a uniform power-of-two positive `iv-nm` step, returning `(cons step inv-map)`.
% local
xa_be_wasm_lh_chk_edges(Edges, IvPi, IvNm, Hps, Aff, InvMap, WantStep) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true ->
            case (WantStep == 0) of
                true -> nil;
                false -> al_cons(WantStep, InvMap)
            end;
        false ->
            R = xa_be_wasm_lh_chk_edge(al_car(Edges), IvPi, IvNm, Hps, Aff, InvMap, WantStep),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> xa_be_wasm_lh_chk_edges(al_cdr(Edges), IvPi, IvNm, Hps, Aff, al_cdr(R), al_car(R))
            end
    end.

%% True when variable `nm` is loop-invariant in `H..E` (either invariant header param or defined outside `H..E`).
xa_be_wasm_lh_inv_p(Nm, Defs, Hpm, InvMap) ->
    case (not al_null(maps:get(Nm, Hpm, nil))) of
        true -> (not al_null(maps:get(Nm, InvMap, nil)));
        false -> al_null(maps:get(Nm, Defs, nil))
    end.

%% Match index var `inm` against loop counter `iv-nm` either directly (`sh = 0`) or via `(l.sar iv 3)` (`sh = 3`).
xa_be_wasm_lh_match_idx(Inm, Sc, OffVal, IvNm, Aff, Sar3) ->
    Nm = xa_be_wasm_mchk_norm_idx(Inm, Sc, OffVal, Aff),
    case (al_car(Nm) =:= IvNm) of
        true -> al_cons(0, al_cdr(Nm));
        false ->
            Ap0 = maps:get(Inm, Aff, nil),
            U = case (Ap0 =:= nil orelse Ap0 =:= []) of
                true -> Inm;
                false -> al_car(Ap0)
            end,
            Du = case (Ap0 =:= nil orelse Ap0 =:= []) of
                true -> 0;
                false -> al_cdr(Ap0)
            end,
            Sp = maps:get(U, Sar3, nil),
            case ((not (Sp =:= nil orelse Sp =:= [])) andalso (al_car(Sp) =:= IvNm)) of
                true -> al_cons(3, (OffVal + ((al_cdr(Sp) + Du) * Sc)));
                false -> nil
            end
    end.

%% Follow unconditional strictly-forward `(jump nxt ...)` chain from `cur` inside `[lh+1, le]` collecting hoistable accesses.
xa_be_wasm_lh_collect_chain(Blks, Cur, Lh, Le, Bidx, IvNm, Defs, Hpm, InvMap, Valtbl, Aff, Sar3, VpPos, Cands) ->
    B = xa_air_v_blk_at(Blks, Cur),
    Insts = xa_air_blk_insts(B),
    C2 = xa_be_wasm_lh_collect_insts(
        Insts,
        0,
        xa_air_v_ninsts(Insts),
        Cur,
        true,
        IvNm,
        Defs,
        Hpm,
        InvMap,
        Valtbl,
        Aff,
        Sar3,
        VpPos,
        Cands
    ),
    Tm = xa_air_blk_term(B),
    case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "jump")) of
        true ->
            Nxt = maps:get(al_str(xa_air_v_op_arg1(al_nth(0, xa_air_term_args(Tm)))), Bidx, nil),
            case ((not (Nxt =:= nil orelse Nxt =:= [])) andalso (Nxt > Cur) andalso (Nxt =< Le)) of
                true ->
                    xa_be_wasm_lh_collect_chain(
                        Blks,
                        Nxt,
                        Lh,
                        Le,
                        Bidx,
                        IvNm,
                        Defs,
                        Hpm,
                        InvMap,
                        Valtbl,
                        Aff,
                        Sar3,
                        VpPos,
                        C2
                    );
                false -> C2
            end;
        false -> C2
    end.

%% Scan instructions `ii..n-1` of block `bi` collecting hoistable `(base, iv-nm, scale, sh)` indexed & 32B-`vpair` accesses.
xa_be_wasm_lh_collect_insts(Insts, Ii, N, Bi, IsBody, IvNm, Defs, Hpm, InvMap, Valtbl, Aff, Sar3, VpPos, Cands) ->
    case (Ii >= N) of
        true -> Cands;
        false ->
            Ins = xa_air_v_inst_at(Insts, Ii),
            Op = al_str(xa_air_inst_op(Ins)),
            case ((Op =:= "v.load") orelse (Op =:= "v.store")) of
                true -> Vc = xa_be_wasm_lh_match_vpair(
                    Insts,
                    Ii,
                    N,
                    Bi,
                    IsBody,
                    IvNm,
                    Defs,
                    Hpm,
                    InvMap,
                    Valtbl,
                    Aff,
                    Sar3,
                    VpPos,
                    Cands
                ),
                case (not (Vc =:= nil orelse Vc =:= [])) of
                    true ->
                        xa_be_wasm_lh_collect_insts(
                            Insts,
                            al_wrap((Ii + 2)),
                            N,
                            Bi,
                            IsBody,
                            IvNm,
                            Defs,
                            Hpm,
                            InvMap,
                            Valtbl,
                            Aff,
                            Sar3,
                            VpPos,
                            Vc
                        );
                    false ->
                        Vc1 = xa_be_wasm_lh_match_v128(Ins, Ii, Bi, IsBody, IvNm, Defs, Hpm, InvMap, Valtbl, Aff, Sar3, Cands),
                        xa_be_wasm_lh_collect_insts(
                            Insts,
                            al_wrap((Ii + 1)),
                            N,
                            Bi,
                            IsBody,
                            IvNm,
                            Defs,
                            Hpm,
                            InvMap,
                            Valtbl,
                            Aff,
                            Sar3,
                            VpPos,
                            case (Vc1 =:= nil orelse Vc1 =:= []) of
                                true -> Cands;
                                false -> Vc1
                            end
                        )
                end;
                false -> case (not ((Op =:= "l.loadx") orelse (Op =:= "l.storex"))) of
                    true -> xa_be_wasm_lh_collect_insts(
                        Insts,
                        al_wrap((Ii + 1)),
                        N,
                        Bi,
                        IsBody,
                        IvNm,
                        Defs,
                        Hpm,
                        InvMap,
                        Valtbl,
                        Aff,
                        Sar3,
                        VpPos,
                        Cands
                    );
                    false -> Args = xa_air_inst_args(Ins),
                    Ty = xa_be_wasm_imm_type(Args),
                    Rest = case (Ty =:= nil orelse Ty =:= []) of
                        true -> Args;
                        false -> al_cdr(Args)
                    end,
                    Bop = al_nth(0, Rest),
                    Iop = al_nth(1, Rest),
                    Sop = al_nth(2, Rest),
                    Rn = xa_list_len(Rest),
                    Off = case ((Op =:= "l.loadx") andalso (Rn >= 4)) of
                        true -> al_nth(3, Rest);
                        false -> case ((Op =:= "l.storex") andalso (Rn >= 5)) of
                            true -> al_nth(3, Rest);
                            false -> ['imm-i', 0]
                        end
                    end,
                    Mty = case (Ty =:= nil orelse Ty =:= []) of
                        true ->
                            case (Op =:= "l.loadx") of
                                true -> xa_be_wasm_tyname(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins))));
                                false -> xa_be_wasm_tyname(xa_air_v_op_type(al_nth(al_wrap((Rn - 1)), Rest), Valtbl))
                            end;
                        false -> Ty
                    end,
                    case (not ((xa_air_v_op_tag(Bop) =:= var) andalso
                        (xa_air_v_op_tag(Iop) =:= var) andalso
                        (xa_air_v_op_tag(Sop) =:= 'imm-i') andalso
                        (xa_air_v_op_tag(Off) =:= 'imm-i'))) of
                        true ->
                            xa_be_wasm_lh_collect_insts(
                                Insts,
                                al_wrap((Ii + 1)),
                                N,
                                Bi,
                                IsBody,
                                IvNm,
                                Defs,
                                Hpm,
                                InvMap,
                                Valtbl,
                                Aff,
                                Sar3,
                                VpPos,
                                Cands
                            );
                        false ->
                            Bsym = xa_air_v_op_arg1(Bop),
                            Bnm = al_str(Bsym),
                            Sc = xa_air_v_op_arg1(Sop),
                            Mt = case ((Sc == 1) orelse (Sc == 2) orelse (Sc == 4) orelse (Sc == 8)) of
                                true -> xa_be_wasm_lh_match_idx(al_str(xa_air_v_op_arg1(Iop)), Sc, xa_air_v_op_arg1(Off), IvNm, Aff, Sar3);
                                false -> nil
                            end,
                            case ((not (Mt =:= nil orelse Mt =:= [])) andalso
                                al_truthy(xa_be_wasm_lh_inv_p(Bnm, Defs, Hpm, InvMap))) of
                                true ->
                                    Sh = al_car(Mt),
                                    K = al_cdr(Mt),
                                    E = (K + xa_be_wasm_mem_width(Mty)),
                                    Ck = (Bnm ++ (bytes_byte(0) ++ (al_str(Sc) ++ (":" ++ al_str(Sh))))),
                                    Prev = maps:get(Ck, Cands, nil),
                                    Key = al_wrap((al_wrap((Bi * 4294967296)) + Ii)),
                                    Ent = case (Prev =:= nil orelse Prev =:= []) of
                                        true -> [Bsym, Sc, Sh, K, E, [Key], IsBody, nil];
                                        false ->
                                            [
                                                Bsym,
                                                Sc,
                                                Sh,
                                                case (K < al_nth(3, Prev)) of
                                                    true -> K;
                                                    false -> al_nth(3, Prev)
                                                end,
                                                case (E > al_nth(4, Prev)) of
                                                    true -> E;
                                                    false -> al_nth(4, Prev)
                                                end,
                                                al_cons(Key, al_nth(5, Prev)),
                                                case al_nth(6, Prev) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> IsBody end,
                                                al_nth(7, Prev)
                                            ]
                                    end,
                                    xa_be_wasm_lh_collect_insts(
                                        Insts,
                                        al_wrap((Ii + 1)),
                                        N,
                                        Bi,
                                        IsBody,
                                        IvNm,
                                        Defs,
                                        Hpm,
                                        InvMap,
                                        Valtbl,
                                        Aff,
                                        Sar3,
                                        VpPos,
                                        al_put(Cands, Ck, Ent)
                                    );
                                false ->
                                    xa_be_wasm_lh_collect_insts(
                                        Insts,
                                        al_wrap((Ii + 1)),
                                        N,
                                        Bi,
                                        IsBody,
                                        IvNm,
                                        Defs,
                                        Hpm,
                                        InvMap,
                                        Valtbl,
                                        Aff,
                                        Sar3,
                                        VpPos,
                                        Cands
                                    )
                            end
                    end
                end
            end
    end.

%% Mark all instruction keys in `ks` in `skip`.
xa_be_wasm_lh_mark_skip(Ks, Skip) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Skip;
        false -> xa_be_wasm_lh_mark_skip(al_cdr(Ks), al_put(Skip, al_car(Ks), true))
    end.

%% Analyze one certified loop `lh..le` for Mode 1 or Mode 2 bounds-check hoisting, returning `(list skip vp-skip lhoist ghoist)`.
% local
xa_be_wasm_lh_one_loop(Blks, Lh, Le, AllHs, Bidx, Ng, Valtbl, Aff, Sar3, VpPos, Skip, VpSkip, Lhoist, Ghoist) ->
    Hb = xa_air_v_blk_at(Blks, Lh),
    Tm = xa_air_blk_term(Hb),
    Unch = [Skip, VpSkip, Lhoist, Ghoist],
    case ((Tm =:= nil orelse Tm =:= []) orelse (not (al_str(xa_air_term_op(Tm)) =:= "br"))) of
        true -> Unch;
        false ->
            Targs = xa_air_term_args(Tm),
            Ti0 = maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Targs))), Bidx, nil),
            Ti1 = maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Targs))), Bidx, nil),
            Exit0 = ((not (Ti0 =:= nil orelse Ti0 =:= [])) andalso ((Ti0 < Lh) orelse (Ti0 > Le))),
            Exit1 = ((not (Ti1 =:= nil orelse Ti1 =:= [])) andalso ((Ti1 < Lh) orelse (Ti1 > Le))),
            In0 = ((not (Ti0 =:= nil orelse Ti0 =:= [])) andalso (Ti0 > Lh) andalso (Ti0 =< Le)),
            In1 = ((not (Ti1 =:= nil orelse Ti1 =:= [])) andalso (Ti1 > Lh) andalso (Ti1 =< Le)),
            ExitTrue = case al_truthy(Exit0) of true -> In1; false -> nil end,
            BodyTrue = case al_truthy(Exit1) of true -> In0; false -> nil end,
            BodyBi = case al_truthy(ExitTrue) of
                true -> Ti1;
                false -> case al_truthy(BodyTrue) of
                    true -> Ti0;
                    false -> -1
                end
            end,
            case (BodyBi < 0) of
                true -> Unch;
                false ->
                    Hinsts = xa_air_blk_insts(Hb),
                    Ca = al_car(xa_air_term_args(Tm)),
                    Cins = case ((not (Ca =:= nil orelse Ca =:= [])) andalso (xa_air_v_op_tag(Ca) =:= var)) of
                        true -> xa_be_wasm_lh_find_def(Hinsts, 0, xa_air_v_ninsts(Hinsts), al_str(xa_air_v_op_arg1(Ca)));
                        false -> nil
                    end,
                    Cop = case (Cins =:= nil orelse Cins =:= []) of
                        true -> "";
                        false -> al_str(xa_air_inst_op(Cins))
                    end,
                    LtP = case case al_truthy(ExitTrue) of true -> (Cop =:= "l.ge"); false -> nil end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(BodyTrue) of true -> (Cop =:= "l.lt"); false -> nil end
                    end,
                    LeP = case case al_truthy(ExitTrue) of true -> (Cop =:= "l.gt"); false -> nil end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case al_truthy(BodyTrue) of true -> (Cop =:= "l.le"); false -> nil end
                    end,
                    case (not (al_truthy(LtP) orelse al_truthy(LeP))) of
                        true -> Unch;
                        false ->
                            Cargs = xa_air_inst_args(Cins),
                            Lhs = al_nth(0, Cargs),
                            LimOp = al_nth(1, Cargs),
                            IvAp = case (xa_air_v_op_tag(Lhs) =:= var) of
                                true -> xa_be_wasm_mchk_norm_idx(al_str(xa_air_v_op_arg1(Lhs)), 1, 0, Aff);
                                false -> nil
                            end,
                            Hps = xa_air_blk_params(Hb),
                            IvNm = case ((not (IvAp =:= nil orelse IvAp =:= [])) andalso (al_cdr(IvAp) == 0)) of
                                true -> al_car(IvAp);
                                false -> nil
                            end,
                            IvPi = case (IvNm =:= nil orelse IvNm =:= []) of
                                true -> -1;
                                false -> xa_be_wasm_lh_param_idx(Hps, IvNm, 0)
                            end,
                            case ((IvPi < 0) orelse
                                (not al_truthy(xa_be_wasm_vlh_i64_ty_p(xa_air_v_dst_type(al_nth(IvPi, Hps)))))) of
                                true -> Unch;
                                false ->
                                    Sc = xa_be_wasm_lh_scan_blks(Blks, Lh, Lh, Le, Bidx, Ng, #{}, nil, nil, nil, 0),
                                    IsWfh = xa_air_v_has_attr_p(xa_air_blk_attrs(Hb), "lv-wfh"),
                                    case (not al_truthy(al_nth(0, Sc))) of
                                        true -> Unch;
                                        false ->
                                            Defs = al_nth(1, Sc),
                                            Hpm = xa_be_wasm_lh_add_params(Hps, #{}),
                                            Edges = xa_be_wasm_lh_resolve_latch(Blks, Lh, Le, al_str(xa_air_blk_name(Hb)), Bidx),
                                            Er = case (Edges =:= nil orelse Edges =:= []) of
                                                true -> nil;
                                                false -> xa_be_wasm_lh_chk_edges(Edges, IvPi, IvNm, Hps, Aff, Hpm, 0)
                                            end,
                                            Step = case (Er =:= nil orelse Er =:= []) of
                                                true -> 0;
                                                false -> al_car(Er)
                                            end,
                                            InvMap = case (Er =:= nil orelse Er =:= []) of
                                                true -> nil;
                                                false -> al_cdr(Er)
                                            end,
                                            LimNorm = case ((not (InvMap =:= nil orelse InvMap =:= [])) andalso (xa_air_v_op_tag(LimOp) =:= var)) of
                                                true ->
                                                    Lnm = al_str(xa_air_v_op_arg1(LimOp)),
                                                    Lap = maps:get(Lnm, Aff, nil),
                                                    case ((not (Lap =:= nil orelse Lap =:= [])) andalso
                                                        (al_cdr(Lap) == 0) andalso
                                                        al_truthy(xa_be_wasm_lh_inv_p(al_car(Lap), Defs, Hpm, InvMap))) of
                                                        true ->
                                                            Nm = al_car(Lap),
                                                            case (not al_null(maps:get(Nm, Valtbl, nil))) of
                                                                true -> [var, Nm];
                                                                false -> case (not al_null(maps:get(al_sym(Nm), Valtbl, nil))) of
                                                                    true -> [var, al_sym(Nm)];
                                                                    false -> LimOp
                                                                end
                                                            end;
                                                        false -> LimOp
                                                    end;
                                                false -> LimOp
                                            end,
                                            LimOk = case (not (InvMap =:= nil orelse InvMap =:= [])) of
                                                true ->
                                                    case case (xa_air_v_op_tag(LimNorm) =:= 'imm-i') of
                                                        true ->
                                                            case al_truthy(case al_truthy(LeP) of
                                                                true -> (xa_air_v_op_arg1(LimNorm) >= -34359738368);
                                                                false -> (xa_air_v_op_arg1(LimNorm) > -34359738368)
                                                            end) of
                                                                true ->
                                                                    (xa_air_v_op_arg1(LimNorm) =< 34359738368);
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end of
                                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                        _ ->
                                                            case (xa_air_v_op_tag(LimNorm) =:= var) of
                                                                true ->
                                                                    case al_truthy(xa_be_wasm_vlh_i64_ty_p(xa_air_v_op_type(LimNorm, Valtbl))) of
                                                                        true ->
                                                                            xa_be_wasm_lh_inv_p(al_str(xa_air_v_op_arg1(LimNorm)), Defs, Hpm, InvMap);
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end
                                                    end;
                                                false -> nil
                                            end,
                                            case (not al_truthy(LimOk)) of
                                                true -> Unch;
                                                false ->
                                                    IvSym = xa_air_v_dst_name(al_nth(IvPi, Hps)),
                                                    TrapOk = case (not al_truthy(al_nth(3, Sc))) of
                                                        true ->
                                                            case (not al_truthy(al_nth(4, Sc))) of
                                                                true ->
                                                                    case IsWfh of
                                                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                                        _ ->
                                                                            (not al_truthy(al_nth(2, Sc)))
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end,
                                                    xa_be_wasm_lh_plan_loop(
                                                        Blks,
                                                        Lh,
                                                        Le,
                                                        BodyBi,
                                                        Bidx,
                                                        AllHs,
                                                        IvSym,
                                                        IvNm,
                                                        LimNorm,
                                                        Step,
                                                        LeP,
                                                        TrapOk,
                                                        al_nth(5, Sc),
                                                        Defs,
                                                        Hpm,
                                                        InvMap,
                                                        Valtbl,
                                                        Aff,
                                                        Sar3,
                                                        VpPos,
                                                        Skip,
                                                        VpSkip,
                                                        Lhoist,
                                                        Ghoist
                                                    )
                                            end
                                    end
                            end
                    end
            end
    end.

%% Run loop-invariant indexed bounds-check hoisting across all loops in `lend`.
% local
xa_be_wasm_lh_all_loops(Hs, AllHs, Blks, Lend, Bidx, Ng, Valtbl, Aff, Sar3, VpPos, Skip, VpSkip, Lhoist, Ghoist) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> [Skip, VpSkip, Lhoist, Ghoist];
        false ->
            Lh = al_car(Hs),
            R = xa_be_wasm_lh_one_loop(
                Blks,
                Lh,
                maps:get(Lh, Lend, nil),
                AllHs,
                Bidx,
                Ng,
                Valtbl,
                Aff,
                Sar3,
                VpPos,
                Skip,
                VpSkip,
                Lhoist,
                Ghoist
            ),
            xa_be_wasm_lh_all_loops(
                al_cdr(Hs),
                AllHs,
                Blks,
                Lend,
                Bidx,
                Ng,
                Valtbl,
                Aff,
                Sar3,
                VpPos,
                al_nth(0, R),
                al_nth(1, R),
                al_nth(2, R),
                al_nth(3, R)
            )
    end.

%% Map block name strings to block indices `0..nb-1`.
% local
xa_be_wasm_lh_bidx(Blks, Bi, Nb, M) ->
    case (Bi >= Nb) of
        true -> M;
        false ->
            xa_be_wasm_lh_bidx(
                Blks,
                al_wrap((Bi + 1)),
                Nb,
                al_put(M, al_str(xa_air_blk_name(xa_air_v_blk_at(Blks, Bi))), Bi)
            )
    end.

%% Apply optional arithmetic shift right by 3 (`sh = 3`) and power-of-two stride `sc` (`1`, `2`, `4`, or `8`) to `i64`.
xa_be_wasm_lhoist_scale(Sc, Sh, Acc) ->
    A0 = case (Sh == 3) of
        true -> xa_obj_wasm_op(135, xa_obj_wasm_i64_const(3, Acc));
        false -> Acc
    end,
    case (Sc == 1) of
        true -> A0;
        false -> case (Sc == 2) of
            true -> xa_obj_wasm_op(134, xa_obj_wasm_i64_const(1, A0));
            false -> case (Sc == 4) of
                true -> xa_obj_wasm_op(134, xa_obj_wasm_i64_const(2, A0));
                false -> xa_obj_wasm_op(134, xa_obj_wasm_i64_const(3, A0))
            end
        end
    end.

%% Push exact last loop-counter value `iv_max` (`hi - ((hi - iv_0) & (step - 1))`, where `hi = lim` if `le-p` else `lim - 1`).
xa_be_wasm_lhoist_push_ivmax(IvOp, LimOp, Step, LeP, Fx, Mc, Acc) ->
    R0 = xa_be_wasm_op(LimOp, 126, nil, Fx, Mc, Acc),
    A0 = case al_truthy(LeP) of
        true -> al_car(R0);
        false -> xa_obj_wasm_op(125, xa_obj_wasm_i64_const(1, al_car(R0)))
    end,
    case (Step == 1) of
        true -> al_cons(A0, al_cdr(R0));
        false ->
            R1 = xa_be_wasm_op(LimOp, 126, nil, Fx, al_cdr(R0), A0),
            A1 = case al_truthy(LeP) of
                true -> al_car(R1);
                false -> xa_obj_wasm_op(125, xa_obj_wasm_i64_const(1, al_car(R1)))
            end,
            R2 = xa_be_wasm_op(IvOp, 126, nil, Fx, al_cdr(R1), A1),
            A2 = begin
                _Th1 = al_car(R2),
                _Th2 = xa_obj_wasm_op(125, _Th1),
                _Th3 = xa_obj_wasm_i64_const((Step - 1), _Th2),
                _Th4 = xa_obj_wasm_op(131, _Th3),
                xa_obj_wasm_op(125, _Th4)
            end,
            al_cons(A2, al_cdr(R2))
    end.

%% Emit one hoisted pre-loop bounds check for `(list base-sym iv-sym lim-op sc sh step lo hi le-p)` before `loop`.
% local
xa_be_wasm_lhoist_emit_one(Ent, Fx, Mc, Acc) ->
    BaseOp = [var, al_nth(0, Ent)],
    IvOp = [var, al_nth(1, Ent)],
    LimOp = al_nth(2, Ent),
    Sc = al_nth(3, Ent),
    Sh = al_nth(4, Ent),
    Step = al_nth(5, Ent),
    Lo = al_nth(6, Ent),
    Hi = al_nth(7, Ent),
    LeP = al_nth(8, Ent),
    Span = (Hi - Lo),
    Tb = maps:get("tb", Fx, nil),
    R0 = xa_be_wasm_op(IvOp, 126, nil, Fx, Mc, Acc),
    R1 = xa_be_wasm_op(LimOp, 126, nil, Fx, al_cdr(R0), al_car(R0)),
    A1 = xa_obj_wasm_if(
        64,
        xa_obj_wasm_op(
            case al_truthy(LeP) of
                true -> 87;
                false -> 83
            end,
            al_car(R1)
        )
    ),
    Rmx = xa_be_wasm_lhoist_push_ivmax(IvOp, LimOp, Step, LeP, Fx, al_cdr(R1), A1),
    Amx = xa_obj_wasm_local_tee(Tb, al_car(Rmx)),
    R2 = xa_be_wasm_op(IvOp, 126, nil, Fx, al_cdr(Rmx), Amx),
    A2 = begin
        _Th1 = al_car(R2),
        _Th2 = xa_obj_wasm_op(125, _Th1),
        _Th3 = xa_obj_wasm_i64_const(34359738368, _Th2),
        _Th4 = xa_obj_wasm_op(86, _Th3),
        _Th5 = xa_be_wasm_oob_br(_Th4),
        _Th6 = xa_obj_wasm_local_get(Tb, _Th5),
        _Th7 = xa_obj_wasm_i64_const((9223372036854775807 - Step), _Th6),
        _Th8 = xa_obj_wasm_op(85, _Th7),
        xa_be_wasm_oob_br(_Th8)
    end,
    R4a = xa_be_wasm_op(BaseOp, 126, nil, Fx, al_cdr(R2), A2),
    R4b = xa_be_wasm_op(IvOp, 126, nil, Fx, al_cdr(R4a), al_car(R4a)),
    A4 = begin
        _Th1_1 = xa_be_wasm_lhoist_scale(Sc, Sh, al_car(R4b)),
        _Th2_1 = xa_obj_wasm_op(124, _Th1_1),
        _Th3_1 = xa_obj_wasm_i64_const((Lo - 4096), _Th2_1),
        _Th4_1 = xa_obj_wasm_op(124, _Th3_1),
        _Th5_1 = xa_be_wasm_chk_limit_fx(Span, Fx, _Th4_1),
        xa_be_wasm_oob_br(_Th5_1)
    end,
    R5 = xa_be_wasm_op(BaseOp, 126, nil, Fx, al_cdr(R4b), A4),
    A6 = begin
        _Th1_2 = xa_be_wasm_lhoist_scale(Sc, Sh, xa_obj_wasm_local_get(Tb, al_car(R5))),
        _Th2_2 = xa_obj_wasm_op(124, _Th1_2),
        _Th3_2 = xa_obj_wasm_i64_const((Lo - 4096), _Th2_2),
        _Th4_2 = xa_obj_wasm_op(124, _Th3_2),
        _Th5_2 = xa_be_wasm_chk_limit_fx(Span, Fx, _Th4_2),
        _Th6_1 = xa_be_wasm_oob_br(_Th5_2),
        xa_obj_wasm_end(_Th6_1)
    end,
    al_cons(A6, al_cdr(R5)).

%% Emit all hoisted pre-loop bounds checks in `hlst` before entering `loop`.
% local
xa_be_wasm_lhoist_emit_list(Hlst, Fx, Mc, Acc) ->
    case (Hlst =:= nil orelse Hlst =:= []) of
        true -> al_cons(Acc, Mc);
        false ->
            R = xa_be_wasm_lhoist_emit_one(al_car(Hlst), Fx, Mc, Acc),
            xa_be_wasm_lhoist_emit_list(al_cdr(Hlst), Fx, al_cdr(R), al_car(R))
    end.

%% Build `(cons skip-chk span-chk)` bounds-check plan (with affine index coalescing and loop hoisting) for a function.
xa_be_wasm_mchk_plan(Blks, Infos, Nb, Scfg, Ng, Valtbl, VpPos) ->
    Preds = xa_be_wasm_ssync_preds(Infos, 0, Nb, #{}),
    Lend = case (Scfg =:= nil orelse Scfg =:= []) of
        true -> #{};
        false -> al_nth(1, Scfg)
    end,
    Lhs = case ((Scfg =:= nil orelse Scfg =:= []) orelse (al_len(Lend) =:= 0)) of
        true -> nil;
        false -> maps:keys(Lend)
    end,
    Aff = xa_be_wasm_mchk_aff_blks(Blks, 0, Nb, #{}),
    Sar3 = case (Lhs =:= nil orelse Lhs =:= []) of
        true -> #{};
        false -> xa_be_wasm_lh_sar3_blks(Blks, 0, Nb, Aff, #{})
    end,
    LhR = case (Lhs =:= nil orelse Lhs =:= []) of
        true -> [#{}, #{}, #{}, #{}];
        false ->
            xa_be_wasm_lh_all_loops(
                Lhs,
                Lhs,
                Blks,
                Lend,
                xa_be_wasm_lh_bidx(Blks, 0, Nb, #{}),
                Ng,
                Valtbl,
                Aff,
                Sar3,
                VpPos,
                #{},
                #{},
                #{},
                #{}
            )
    end,
    Res = xa_be_wasm_mchk_blks(Blks, 0, Nb, Preds, Lend, #{}, al_nth(0, LhR), #{}, Ng, Valtbl, Aff),
    Vlh = xa_be_wasm_vlh_plan(Blks, Nb, Scfg, Ng, Valtbl, Aff),
    Sp0 = al_cdr(Res),
    Sp1 = case (al_len(al_nth(1, LhR)) > 0) of
        true -> al_put(Sp0, "vp-skip", al_nth(1, LhR));
        false -> Sp0
    end,
    Sp2 = case (al_len(al_nth(2, LhR)) > 0) of
        true -> al_put(Sp1, "lhoist", al_nth(2, LhR));
        false -> Sp1
    end,
    Sp3 = case (al_len(al_nth(3, LhR)) > 0) of
        true -> al_put(Sp2, "ghoist", al_nth(3, LhR));
        false -> Sp2
    end,
    Sp4 = case (al_len(Vlh) > 0) of
        true -> al_put(Sp3, "vlh", Vlh);
        false -> Sp3
    end,
    Sp5 = case (al_len(Aff) > 0) of
        true -> al_put(Sp4, "aff", Aff);
        false -> Sp4
    end,
    al_cons(al_car(Res), Sp5).

%% True when the current block should emit inline biased bounds checks rather than outlined `__wasm_chk*`/`ld64` calls.
xa_be_wasm_inline_mem_p(Bi, Fx, Mc) ->
    case (not al_truthy(xa_be_wasm_o(Mc, "compact"))) of
        true ->
            case (not al_truthy(maps:get("rt-p", Fx, nil))) of
                true ->
                    case begin
                        Ilb = maps:get("in-loop-blks", Fx, nil),
                        ((not (Ilb =:= nil orelse Ilb =:= [])) andalso (not al_null(maps:get(Bi, Ilb, nil))))
                    end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(maps:get("use-tlim8", Fx, nil)) of
                                true ->
                                    begin
                                        Scfg = maps:get("scfg", Fx, nil),
                                        ((not (Scfg =:= nil orelse Scfg =:= [])) andalso
                                            (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(al_nth(0, Scfg), Bi)), "cold"))))
                                    end;
                                false -> nil
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Compare `addr - 4096` on the stack against the `nb`-byte limit, reading hoisted `$tlim8` when active.
xa_be_wasm_chk_limit_fx(Nb, Fx, Acc) ->
    case ((Nb =:= 8) andalso al_truthy(maps:get("use-tlim8", Fx, nil))) of
        true -> xa_obj_wasm_op(86, xa_obj_wasm_local_get(maps:get("tlim8", Fx, nil), Acc));
        false -> xa_be_wasm_chk_limit(Nb, xa_be_wasm_g_lim(Nb), Acc)
    end.

%% Inline biased address check using `$tlim8` when hoisted: leaves biased i32 (`addr - 4096` if `bias-p`, else `addr`).
xa_be_wasm_addr_inline(Base, Off, Nb, Fx, Mc, Acc) ->
    Ta = maps:get("ta", Fx, nil),
    case al_truthy(xa_be_wasm_bias_p(Off)) of
        true ->
            R0 = xa_be_wasm_op(Base, 126, nil, Fx, Mc, Acc),
            al_cons(begin
    _Th1 = al_car(R0),
    _Th2 = xa_obj_wasm_i64_const((xa_air_v_op_arg1(Off) - 4096), _Th1),
    _Th3 = xa_obj_wasm_op(124, _Th2),
    _Th4 = xa_obj_wasm_local_tee(Ta, _Th3),
    _Th5 = xa_be_wasm_chk_limit_fx(Nb, Fx, _Th4),
    _Th6 = xa_be_wasm_oob_br(_Th5),
    _Th7 = xa_obj_wasm_local_get(Ta, _Th6),
    xa_obj_wasm_op(167, _Th7)
end, al_cdr(R0));
        false ->
            R0_1 = xa_be_wasm_op(Base, 126, nil, Fx, Mc, Acc),
            R1 = case ((xa_air_v_op_tag(Off) =:= 'imm-i') andalso (xa_air_v_op_arg1(Off) == 0)) of
                true -> R0_1;
                false ->
                    Ro = xa_be_wasm_op(Off, 126, nil, Fx, al_cdr(R0_1), al_car(R0_1)),
                    al_cons(al_cons(124, al_car(Ro)), al_cdr(Ro))
            end,
            al_cons(begin
    _Th1_1 = al_car(R1),
    _Th2_1 = xa_obj_wasm_local_tee(Ta, _Th1_1),
    _Th3_1 = xa_obj_wasm_i64_const(4096, _Th2_1),
    _Th4_1 = xa_obj_wasm_op(125, _Th3_1),
    _Th5_1 = xa_be_wasm_chk_limit_fx(Nb, Fx, _Th4_1),
    _Th6_1 = xa_be_wasm_oob_br(_Th5_1),
    _Th7_1 = xa_obj_wasm_local_get(Ta, _Th6_1),
    xa_obj_wasm_op(167, _Th7_1)
end, al_cdr(R1))
    end.

%% Inline indexed address check (`base + idx*scale + off`) using `$tlim8` when hoisted and biased memarg offset.
xa_be_wasm_addrx_inline(Base, Idx, Scale, Off, Nb, Fx, Mc, Acc) ->
    Ta = maps:get("ta", Fx, nil),
    R0 = xa_be_wasm_op(Base, 126, nil, Fx, Mc, Acc),
    R1 = xa_be_wasm_op(Idx, 126, nil, Fx, al_cdr(R0), al_car(R0)),
    Sk = case (xa_air_v_op_tag(Scale) =:= 'imm-i') of
        true -> xa_air_v_op_arg1(Scale);
        false -> 0
    end,
    R2 = case (Sk == 1) of
        true -> R1;
        false -> case (Sk == 2) of
            true -> al_cons(al_cons(134, xa_obj_wasm_i64_const(1, al_car(R1))), al_cdr(R1));
            false -> case (Sk == 4) of
                true -> al_cons(al_cons(134, xa_obj_wasm_i64_const(2, al_car(R1))), al_cdr(R1));
                false -> case (Sk == 8) of
                    true -> al_cons(al_cons(134, xa_obj_wasm_i64_const(3, al_car(R1))), al_cdr(R1));
                    false -> Rs = xa_be_wasm_op(Scale, 126, nil, Fx, al_cdr(R1), al_car(R1)),
                    al_cons(al_cons(126, al_car(Rs)), al_cdr(Rs))
                end
            end
        end
    end,
    A2 = al_cons(124, al_car(R2)),
    case al_truthy(xa_be_wasm_bias_p(Off)) of
        true ->
            al_cons(begin
    _Th1 = A2,
    _Th2 = xa_obj_wasm_i64_const((xa_air_v_op_arg1(Off) - 4096), _Th1),
    _Th3 = xa_obj_wasm_op(124, _Th2),
    _Th4 = xa_obj_wasm_local_tee(Ta, _Th3),
    _Th5 = xa_be_wasm_chk_limit_fx(Nb, Fx, _Th4),
    _Th6 = xa_be_wasm_oob_br(_Th5),
    _Th7 = xa_obj_wasm_local_get(Ta, _Th6),
    xa_obj_wasm_op(167, _Th7)
end, al_cdr(R2));
        false ->
            R3 = case ((xa_air_v_op_tag(Off) =:= 'imm-i') andalso (xa_air_v_op_arg1(Off) == 0)) of
                true -> al_cons(A2, al_cdr(R2));
                false ->
                    Ro = xa_be_wasm_op(Off, 126, nil, Fx, al_cdr(R2), A2),
                    al_cons(al_cons(124, al_car(Ro)), al_cdr(Ro))
            end,
            al_cons(begin
    _Th1_1 = al_car(R3),
    _Th2_1 = xa_obj_wasm_local_tee(Ta, _Th1_1),
    _Th3_1 = xa_obj_wasm_i64_const(4096, _Th2_1),
    _Th4_1 = xa_obj_wasm_op(125, _Th3_1),
    _Th5_1 = xa_be_wasm_chk_limit_fx(Nb, Fx, _Th4_1),
    _Th6_1 = xa_be_wasm_oob_br(_Th5_1),
    _Th7_1 = xa_obj_wasm_local_get(Ta, _Th6_1),
    xa_obj_wasm_op(167, _Th7_1)
end, al_cdr(R3))
    end.

%% Push an already-proven-safe i32 address; when `0 <= k <= 4096`, `k` folds into the Wasm memarg offset (0 extra ops).
% local
xa_be_wasm_unchecked_addr(Base, K, Fx, Mc, Acc) ->
    R0 = xa_be_wasm_op(Base, 126, nil, Fx, Mc, Acc),
    A1 = xa_obj_wasm_op(167, al_car(R0)),
    al_cons(case ((K >= 0) andalso (K =< 4096)) of
    true -> A1;
    false -> xa_obj_wasm_op(106, xa_obj_wasm_i32_const(K, A1))
end, al_cdr(R0)).

%% Memarg offset paired with `xa-be-wasm-unchecked-addr` / `xa-be-wasm-unchecked-addrx`.
% local
xa_be_wasm_unchecked_moff(K) ->
    case ((K >= 0) andalso (K =< 4096)) of
        true -> K;
        false -> 0
    end.

%% Push an already-proven-safe i32 indexed address `(wrap(base) + wrap(idx)*scale)` (+ k when outside 0..4096).
%% Reuses preheader-hoisted `i32` base/IV locals from `b32-map` when available to avoid redundant `i32.wrap_i64` ops.
% local
xa_be_wasm_unchecked_addrx(Base, Idx, Scale, K, Fx, Mc, Acc) ->
    Bm = maps:get("b32-map", Fx, nil),
    Bl = case ((not (Bm =:= nil orelse Bm =:= [])) andalso (xa_air_v_op_tag(Base) =:= var)) of
        true -> maps:get(al_str(xa_air_v_op_arg1(Base)), Bm, nil);
        false -> nil
    end,
    R0 = case (not (Bl =:= nil orelse Bl =:= [])) of
        true -> al_cons(xa_obj_wasm_local_get(Bl, Acc), Mc);
        false ->
            Rb = xa_be_wasm_op(Base, 126, nil, Fx, Mc, Acc),
            al_cons(xa_obj_wasm_op(167, al_car(Rb)), al_cdr(Rb))
    end,
    Il = case ((not (Bm =:= nil orelse Bm =:= [])) andalso (xa_air_v_op_tag(Idx) =:= var)) of
        true -> maps:get(al_str(xa_air_v_op_arg1(Idx)), Bm, nil);
        false -> nil
    end,
    R1 = case (not (Il =:= nil orelse Il =:= [])) of
        true -> al_cons(xa_obj_wasm_local_get(Il, al_car(R0)), al_cdr(R0));
        false ->
            Ri = xa_be_wasm_op(Idx, 126, nil, Fx, al_cdr(R0), al_car(R0)),
            al_cons(xa_obj_wasm_op(167, al_car(Ri)), al_cdr(Ri))
    end,
    A1 = al_car(R1),
    Sk = case (xa_air_v_op_tag(Scale) =:= 'imm-i') of
        true -> xa_air_v_op_arg1(Scale);
        false -> 0
    end,
    A2 = case (Sk == 1) of
        true -> A1;
        false -> case (Sk == 2) of
            true -> xa_obj_wasm_op(116, xa_obj_wasm_i32_const(1, A1));
            false -> case (Sk == 4) of
                true -> xa_obj_wasm_op(116, xa_obj_wasm_i32_const(2, A1));
                false -> case (Sk == 8) of
                    true -> xa_obj_wasm_op(116, xa_obj_wasm_i32_const(3, A1));
                    false -> xa_obj_wasm_op(108, xa_obj_wasm_i32_const(Sk, A1))
                end
            end
        end
    end,
    A3 = xa_obj_wasm_op(106, A2),
    al_cons(case ((K >= 0) andalso (K =< 4096)) of
    true -> A3;
    false -> xa_obj_wasm_op(106, xa_obj_wasm_i32_const(K, A3))
end, al_cdr(R1)).

%% Check coalesced span `[base + k-min, base + k-min + span)` once and return biased i32 `wrap(base + k-min - 4096)`.
% local
xa_be_wasm_span_addr(Base, KMin, Span, Fx, Mc, Acc) ->
    Ta = maps:get("ta", Fx, nil),
    R0 = xa_be_wasm_op(Base, 126, nil, Fx, Mc, Acc),
    A1 = begin
        _Th1 = al_car(R0),
        _Th2 = xa_obj_wasm_i64_const((KMin - 4096), _Th1),
        _Th3 = xa_obj_wasm_op(124, _Th2),
        _Th4 = xa_obj_wasm_local_tee(Ta, _Th3),
        _Th5 = xa_be_wasm_chk_limit_fx(Span, Fx, _Th4),
        _Th6 = xa_be_wasm_oob_br(_Th5),
        _Th7 = xa_obj_wasm_local_get(Ta, _Th6),
        xa_obj_wasm_op(167, _Th7)
    end,
    al_cons(A1, al_cdr(R0)).

%% Check coalesced indexed span `[base + idx*scale + k-min, +span)` once, returning biased i32 `wrap(addr - 4096)`.
% local
xa_be_wasm_span_addrx(Base, Idx, Scale, KMin, Span, Fx, Mc, Acc) ->
    Ta = maps:get("ta", Fx, nil),
    R0 = xa_be_wasm_op(Base, 126, nil, Fx, Mc, Acc),
    R1 = xa_be_wasm_op(Idx, 126, nil, Fx, al_cdr(R0), al_car(R0)),
    Sk = case (xa_air_v_op_tag(Scale) =:= 'imm-i') of
        true -> xa_air_v_op_arg1(Scale);
        false -> 0
    end,
    R2 = case (Sk == 1) of
        true -> R1;
        false -> case (Sk == 2) of
            true -> al_cons(al_cons(134, xa_obj_wasm_i64_const(1, al_car(R1))), al_cdr(R1));
            false -> case (Sk == 4) of
                true -> al_cons(al_cons(134, xa_obj_wasm_i64_const(2, al_car(R1))), al_cdr(R1));
                false -> case (Sk == 8) of
                    true -> al_cons(al_cons(134, xa_obj_wasm_i64_const(3, al_car(R1))), al_cdr(R1));
                    false -> Rs = xa_be_wasm_op(Scale, 126, nil, Fx, al_cdr(R1), al_car(R1)),
                    al_cons(al_cons(126, al_car(Rs)), al_cdr(Rs))
                end
            end
        end
    end,
    A2 = begin
        _Th1 = al_cons(124, al_car(R2)),
        _Th2 = xa_obj_wasm_i64_const((KMin - 4096), _Th1),
        _Th3 = xa_obj_wasm_op(124, _Th2),
        _Th4 = xa_obj_wasm_local_tee(Ta, _Th3),
        _Th5 = xa_be_wasm_chk_limit_fx(Span, Fx, _Th4),
        _Th6 = xa_be_wasm_oob_br(_Th5),
        _Th7 = xa_obj_wasm_local_get(Ta, _Th6),
        xa_obj_wasm_op(167, _Th7)
    end,
    al_cons(A2, al_cdr(R2)).

%% Optimized `l.load*` lowering: skips dominated redundant checks, coalesces same-base spans, inlines in hot loops.
xa_be_wasm_emit_load_opt(Ins, Bi, Ii, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Ty = xa_be_wasm_imm_type(Args),
    Rest = case (Ty =:= nil orelse Ty =:= []) of
        true -> Args;
        false -> al_cdr(Args)
    end,
    D = al_car(xa_air_inst_dsts(Ins)),
    Dn = xa_air_v_dst_name(D),
    Sk = xa_be_wasm_slot_of(Dn, Fx),
    Mty = case (Ty =:= nil orelse Ty =:= []) of
        true -> xa_be_wasm_tyname(xa_air_v_dst_type(D));
        false -> Ty
    end,
    Off = case al_pairp(al_cdr(Rest)) of
        true -> al_nth(1, Rest);
        false -> ['imm-i', 0]
    end,
    Key = al_wrap((al_wrap((Bi * 4294967296)) + Ii)),
    Skip = maps:get("mchk-skip", Fx, nil),
    Spans = maps:get("mchk-span", Fx, nil),
    case ((not (Skip =:= nil orelse Skip =:= [])) andalso (not al_null(maps:get(Key, Skip, nil)))) of
        true -> K = xa_air_v_op_arg1(Off),
        R = xa_be_wasm_unchecked_addr(al_nth(0, Rest), K, Fx, Mc, xa_be_wasm_slot_pre(Sk, Fx, Acc)),
        al_cons(xa_be_wasm_set_pre(
    Dn,
    Sk,
    xa_be_wasm_mem_vt(Mty),
    Fx,
    xa_be_wasm_load_ty_o(Mty, xa_be_wasm_unchecked_moff(K), al_car(R))
), al_cdr(R));
        false -> case ((not (Spans =:= nil orelse Spans =:= [])) andalso (not al_null(maps:get(Key, Spans, nil)))) of
            true -> Sp = maps:get(Key, Spans, nil),
            R_1 = xa_be_wasm_span_addr(
                al_nth(0, Rest),
                al_car(Sp),
                al_cdr(Sp),
                Fx,
                Mc,
                xa_be_wasm_slot_pre(Sk, Fx, Acc)
            ),
            Mo = (4096 + (xa_air_v_op_arg1(Off) - al_car(Sp))),
            al_cons(xa_be_wasm_set_pre(Dn, Sk, xa_be_wasm_mem_vt(Mty), Fx, xa_be_wasm_load_ty_o(Mty, Mo, al_car(R_1))), al_cdr(R_1));
            false -> case al_truthy(xa_be_wasm_inline_mem_p(Bi, Fx, Mc)) of
                true -> R_2 = xa_be_wasm_addr_inline(
                    al_nth(0, Rest),
                    Off,
                    xa_be_wasm_mem_width(Mty),
                    Fx,
                    Mc,
                    xa_be_wasm_slot_pre(Sk, Fx, Acc)
                ),
                al_cons(xa_be_wasm_set_pre(
    Dn,
    Sk,
    xa_be_wasm_mem_vt(Mty),
    Fx,
    xa_be_wasm_load_ty_o(Mty, xa_be_wasm_moff(Off), al_car(R_2))
), al_cdr(R_2));
                false -> xa_be_wasm_emit_load(Ins, Fx, Mc, Acc)
            end
        end
    end.

%% Optimized `l.store*` lowering: skips dominated redundant checks and inlines bounds checks in hot loops.
xa_be_wasm_emit_store_opt(Ins, Bi, Ii, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Ty = xa_be_wasm_imm_type(Args),
    Rest = case (Ty =:= nil orelse Ty =:= []) of
        true -> Args;
        false -> al_cdr(Args)
    end,
    Off = al_nth(1, Rest),
    Vop = al_nth(2, Rest),
    Mty = case (Ty =:= nil orelse Ty =:= []) of
        true -> xa_be_wasm_opty(Vop, Fx);
        false -> Ty
    end,
    Key = al_wrap((al_wrap((Bi * 4294967296)) + Ii)),
    Skip = maps:get("mchk-skip", Fx, nil),
    case ((not (Skip =:= nil orelse Skip =:= [])) andalso
        (not al_null(maps:get(Key, Skip, nil))) andalso
        (not (al_truthy(xa_be_wasm_o(Mc, "compact")) andalso
            (xa_be_wasm_mem_vt(Mty) =:= 126) andalso
            (xa_be_wasm_mem_width(Mty) =:= 8) andalso
            (not al_null(xa_be_wasm_st64_off_stub(xa_air_v_op_arg1(Off))))))) of
        true -> K = xa_air_v_op_arg1(Off),
        R0 = xa_be_wasm_unchecked_addr(al_nth(0, Rest), K, Fx, Mc, Acc),
        R1 = xa_be_wasm_op(Vop, xa_be_wasm_mem_vt(Mty), nil, Fx, al_cdr(R0), al_car(R0)),
        al_cons(xa_be_wasm_store_ty_o(Mty, xa_be_wasm_unchecked_moff(K), al_car(R1)), al_cdr(R1));
        false -> case al_truthy(xa_be_wasm_inline_mem_p(Bi, Fx, Mc)) of
            true -> R0_1 = xa_be_wasm_addr_inline(al_nth(0, Rest), Off, xa_be_wasm_mem_width(Mty), Fx, Mc, Acc),
            R1_1 = xa_be_wasm_op(Vop, xa_be_wasm_mem_vt(Mty), nil, Fx, al_cdr(R0_1), al_car(R0_1)),
            al_cons(xa_be_wasm_store_ty_o(Mty, xa_be_wasm_moff(Off), al_car(R1_1)), al_cdr(R1_1));
            false -> xa_be_wasm_emit_store(Ins, Fx, Mc, Acc)
        end
    end.

%% Optimized `l.loadx` lowering: skips dominated redundant indexed checks, coalesces spans, and inlines in hot loops.
xa_be_wasm_emit_loadx_opt(Ins, Bi, Ii, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Ty = xa_be_wasm_imm_type(Args),
    Rest = case (Ty =:= nil orelse Ty =:= []) of
        true -> Args;
        false -> al_cdr(Args)
    end,
    D = al_car(xa_air_inst_dsts(Ins)),
    Dn = xa_air_v_dst_name(D),
    Sk = xa_be_wasm_slot_of(Dn, Fx),
    Mty = case (Ty =:= nil orelse Ty =:= []) of
        true -> xa_be_wasm_tyname(xa_air_v_dst_type(D));
        false -> Ty
    end,
    Off = case (xa_list_len(Rest) >= 4) of
        true -> al_nth(3, Rest);
        false -> ['imm-i', 0]
    end,
    Key = al_wrap((al_wrap((Bi * 4294967296)) + Ii)),
    Skip = maps:get("mchk-skip", Fx, nil),
    Spans = maps:get("mchk-span", Fx, nil),
    case ((not (Skip =:= nil orelse Skip =:= [])) andalso (not al_null(maps:get(Key, Skip, nil)))) of
        true -> K = xa_air_v_op_arg1(Off),
        R = xa_be_wasm_unchecked_addrx(
            al_nth(0, Rest),
            al_nth(1, Rest),
            al_nth(2, Rest),
            K,
            Fx,
            Mc,
            xa_be_wasm_slot_pre(Sk, Fx, Acc)
        ),
        al_cons(xa_be_wasm_set_pre(
    Dn,
    Sk,
    xa_be_wasm_mem_vt(Mty),
    Fx,
    xa_be_wasm_load_ty_o(Mty, xa_be_wasm_unchecked_moff(K), al_car(R))
), al_cdr(R));
        false -> case ((not (Spans =:= nil orelse Spans =:= [])) andalso (not al_null(maps:get(Key, Spans, nil)))) of
            true -> Sp = maps:get(Key, Spans, nil),
            R_1 = xa_be_wasm_span_addrx(
                al_nth(0, Rest),
                al_nth(1, Rest),
                al_nth(2, Rest),
                al_car(Sp),
                al_cdr(Sp),
                Fx,
                Mc,
                xa_be_wasm_slot_pre(Sk, Fx, Acc)
            ),
            Mo = (4096 + (xa_air_v_op_arg1(Off) - al_car(Sp))),
            al_cons(xa_be_wasm_set_pre(Dn, Sk, xa_be_wasm_mem_vt(Mty), Fx, xa_be_wasm_load_ty_o(Mty, Mo, al_car(R_1))), al_cdr(R_1));
            false -> case al_truthy(xa_be_wasm_inline_mem_p(Bi, Fx, Mc)) of
                true -> R_2 = xa_be_wasm_addrx_inline(
                    al_nth(0, Rest),
                    al_nth(1, Rest),
                    al_nth(2, Rest),
                    Off,
                    xa_be_wasm_mem_width(Mty),
                    Fx,
                    Mc,
                    xa_be_wasm_slot_pre(Sk, Fx, Acc)
                ),
                al_cons(xa_be_wasm_set_pre(
    Dn,
    Sk,
    xa_be_wasm_mem_vt(Mty),
    Fx,
    xa_be_wasm_load_ty_o(Mty, xa_be_wasm_moff(Off), al_car(R_2))
), al_cdr(R_2));
                false -> xa_be_wasm_emit_loadx_diet(Ins, Fx, Mc, Acc)
            end
        end
    end.

%% Optimized `l.storex` lowering: skips dominated redundant indexed checks and inlines checks in hot loops.
xa_be_wasm_emit_storex_opt(Ins, Bi, Ii, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Ty = xa_be_wasm_imm_type(Args),
    Rest = case (Ty =:= nil orelse Ty =:= []) of
        true -> Args;
        false -> al_cdr(Args)
    end,
    N = xa_list_len(Rest),
    Vop = al_nth(al_wrap((N - 1)), Rest),
    Off = case (N >= 5) of
        true -> al_nth(3, Rest);
        false -> ['imm-i', 0]
    end,
    Mty = case (Ty =:= nil orelse Ty =:= []) of
        true -> xa_be_wasm_opty(Vop, Fx);
        false -> Ty
    end,
    Key = al_wrap((al_wrap((Bi * 4294967296)) + Ii)),
    Skip = maps:get("mchk-skip", Fx, nil),
    case ((not (Skip =:= nil orelse Skip =:= [])) andalso (not al_null(maps:get(Key, Skip, nil)))) of
        true -> K = xa_air_v_op_arg1(Off),
        R0 = xa_be_wasm_unchecked_addrx(al_nth(0, Rest), al_nth(1, Rest), al_nth(2, Rest), K, Fx, Mc, Acc),
        R1 = xa_be_wasm_op(Vop, xa_be_wasm_mem_vt(Mty), nil, Fx, al_cdr(R0), al_car(R0)),
        al_cons(xa_be_wasm_store_ty_o(Mty, xa_be_wasm_unchecked_moff(K), al_car(R1)), al_cdr(R1));
        false -> case al_truthy(xa_be_wasm_inline_mem_p(Bi, Fx, Mc)) of
            true -> R0_1 = xa_be_wasm_addrx_inline(
                al_nth(0, Rest),
                al_nth(1, Rest),
                al_nth(2, Rest),
                Off,
                xa_be_wasm_mem_width(Mty),
                Fx,
                Mc,
                Acc
            ),
            R1_1 = xa_be_wasm_op(Vop, xa_be_wasm_mem_vt(Mty), nil, Fx, al_cdr(R0_1), al_car(R0_1)),
            al_cons(xa_be_wasm_store_ty_o(Mty, xa_be_wasm_moff(Off), al_car(R1_1)), al_cdr(R1_1));
            false -> xa_be_wasm_emit_storex_diet(Ins, Fx, Mc, Acc)
        end
    end.

%% Inline Wasm32 fast path for `call.rt rt_w1d_vec_writable(obj)` and `rt_w1d_in_nursery(obj)` (zero call overhead).
%% Semantics match `src/xa_air_rt_w1_data.aln` exactly (with Wasm32 `tc[sandbox] == 0`); returns `(acc . mc)` or `nil`.
xa_be_wasm_emit_call_inline(Ins, Bi, Fx, Mc, Acc) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    Nm = xa_air_v_callee_name(Args),
    Ds = xa_air_inst_dsts(Ins),
    VwP = (Nm =:= "rt_w1d_vec_writable"),
    InP = (Nm =:= "rt_w1d_in_nursery"),
    case ((Op =:= "call.rt") andalso
        (al_truthy(VwP) orelse al_truthy(InP)) andalso
        (xa_list_len(Args) =:= 2) andalso
        (is_list(Ds) andalso Ds =/= []) andalso
        al_null(al_cdr(Ds)) andalso
        (not al_truthy(xa_be_wasm_o(Mc, "compact"))) andalso
        (not al_truthy(maps:get("rt-p", Fx, nil)))) of
        true ->
            Ta = maps:get("ta", Fx, nil),
            Tb = maps:get("tb", Fx, nil),
            B0 = xa_be_wasm_tc_base(),
            Ns = (B0 + al_nth(0, xa_air_tc_slot_info("nursery-start"))),
            Ab = (B0 + al_nth(0, xa_air_tc_slot_info("arena-base"))),
            Ne = (B0 + al_nth(0, xa_air_tc_slot_info("nursery-end"))),
            Ad = (B0 + al_nth(0, xa_air_tc_slot_info("arena-depth"))),
            Os = (B0 + al_nth(0, xa_air_tc_slot_info("old-start"))),
            Ob = (B0 + al_nth(0, xa_air_tc_slot_info("old-bump"))),
            R0 = xa_be_wasm_op(al_nth(1, Args), 126, nil, Fx, Mc, Acc),
            ANur = xa_be_wasm_asm(
                al_car(R0),
                ltee(Ta),
                i32(Ns),
                mem(41, 3, 0),
                Op(90),
                lget(Ta),
                i32(Ab),
                mem(41, 3, 0),
                ltee(Tb),
                Op(90),
                Op(113),
                lget(Ta),
                i32(Ne),
                mem(41, 3, 0),
                Op(84),
                Op(113)
            ),
            ARes = case al_truthy(InP) of
                true -> xa_obj_wasm_op(173, ANur);
                false ->
                    xa_be_wasm_asm(
                        ANur,
                        nil,
                        i64(1),
                        else_(),
                        lget(Tb),
                        i32(Ad),
                        mem(41, 3, 0),
                        Op(132),
                        Op(80),
                        lget(Ta),
                        i32(Os),
                        mem(41, 3, 0),
                        Op(90),
                        Op(113),
                        lget(Ta),
                        i32(Ob),
                        mem(41, 3, 0),
                        Op(84),
                        Op(113),
                        Op(173),
                        end_()
                    )
            end,
            al_cons(xa_be_wasm_set(xa_air_v_dst_name(al_car(Ds)), 126, Fx, ARes), al_cdr(R0));
        false -> nil
    end.

%% Push `(cons (fx+ d 1) elem)` onto `stk` for each element of a quoted list spine `xs`.
% local
xa_be_wasm_q_need_list(Xs, D, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> xa_be_wasm_q_need_list(al_cdr(Xs), D, al_cons(al_cons(al_wrap((D + 1)), al_car(Xs)), Stk))
    end.

%% Push `(cons k elem)` for each element of a quoted vector `xs` from slot `k` upward.
% local
xa_be_wasm_q_need_vec(Xs, K, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> xa_be_wasm_q_need_vec(al_cdr(Xs), al_wrap((K + 1)), al_cons(al_cons(K, al_car(Xs)), Stk))
    end.

%% Push `(visit (d+1) elem)` + `(vset d i)` tasks for an in-place O(1)-slot quoted vector (`rev-elems` is reversed).
xa_be_wasm_q_vec_fill(RevElems, D, I, Rest) ->
    case (RevElems =:= nil orelse RevElems =:= []) of
        true -> Rest;
        false ->
            xa_be_wasm_q_vec_fill(
                al_cdr(RevElems),
                D,
                al_wrap((I - 1)),
                [[visit, al_wrap((D + 1)), al_car(RevElems)] | al_cons([vset, D, I], Rest)]
            )
    end.

%% Fail closed at compile time if `nslots` startup shadow slots exceed usable Wasm32 shadow-stack capacity.
xa_be_wasm_q_check_cap(Nslots, Mc) ->
    Need = al_wrap((8 * al_wrap((Nslots + 2)))),
    Avail = al_wrap((al_wrap((xa_be_wasm_shadow_hi(Mc) - xa_be_wasm_shadow_soft_mc(Mc))) - 16384)),
    case (Need > Avail) of
        true -> error(("unsupported on wasm32: quoted literal requires " ++ al_str(Nslots) ++ " startup shadow slots (exceeds shadow stack capacity)"));
        false -> true
    end.

%% Tail-recursive worklist computing peak startup shadow-slot count needed by `xa-be-wasm-q-work`.
% local
xa_be_wasm_q_need_loop(Stk, Mx) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Mx;
        false ->
            Top = al_car(Stk),
            D = al_car(Top),
            Qv = al_cdr(Top),
            Rem = al_cdr(Stk),
            Mx1 = case (al_wrap((D + 1)) > Mx) of
                true -> al_wrap((D + 1));
                false -> Mx
            end,
            case ((is_list(Qv) andalso Qv =/= []) andalso (al_car(Qv) =:= '__xa_vec_lit')) of
                true -> case (not al_truthy(xa_air_proper_list_p(al_cdr(Qv)))) of
                    true -> error("Malformed vector literal: improper argument list");
                    false ->
                        N = xa_list_len(al_cdr(Qv)),
                        case (N >= 32) of
                            true ->
                                Mx2 = case (al_wrap((D + 2)) > Mx1) of
                                    true -> al_wrap((D + 2));
                                    false -> Mx1
                                end,
                                xa_be_wasm_q_need_loop(xa_be_wasm_q_need_list(al_cdr(Qv), D, Rem), Mx2);
                            false ->
                                Need = al_wrap((al_wrap((D + N)) + 1)),
                                Mx2_1 = case (Need > Mx1) of
                                    true -> Need;
                                    false -> Mx1
                                end,
                                xa_be_wasm_q_need_loop(xa_be_wasm_q_need_vec(al_cdr(Qv), al_wrap((D + 1)), Rem), Mx2_1)
                        end
                end;
                false -> case ((is_list(Qv) andalso Qv =/= []) andalso (al_car(Qv) =:= '__xa_map_lit')) of
                    true -> xa_be_wasm_q_need_loop(al_cons(al_cons(al_wrap((D + 1)), al_cdr(Qv)), Rem), Mx1);
                    false -> case (is_list(Qv) andalso Qv =/= []) of
                        true -> Sp = xa_qpair_split(Qv, nil),
                        xa_be_wasm_q_need_loop(
                            al_cons(al_cons(D, al_cdr(Sp)), xa_be_wasm_q_need_list(al_car(Sp), D, Rem)),
                            Mx1
                        );
                        false -> xa_be_wasm_q_need_loop(Rem, Mx1)
                    end
                end
            end
    end.

%% Compute exact startup shadow-slot count (minimum 16) needed across eager quotes `quos`.
xa_be_wasm_q_need_slots(Quos) ->
    xa_be_wasm_q_need_all(Quos, 16).

%% Accumulate peak shadow-slot count across quote entries `quos` into `mx`.
% local
xa_be_wasm_q_need_all(Quos, Mx) ->
    case (Quos =:= nil orelse Quos =:= []) of
        true -> Mx;
        false -> xa_be_wasm_q_need_all(al_cdr(Quos), xa_be_wasm_q_need_loop([al_cons(0, al_cdr(al_car(Quos)))], Mx))
    end.

%% Intern a Wasm32 static-quote source label into `st`, returning `(u32-word . st2)` with `(idx << 3) | tag`.
%% `st` is `#(mod src-map src-rev nsrc wide-map wide-rev nwide f64-map f64-rev nf64 hc-fast hc-slow bytes-rev ncells)`.
% local
xa_be_wasm_qs_src_word(Lbl, Tag, St) ->
    Hit = maps:get(Lbl, al_at(St, 1), nil),
    case (Hit =:= nil orelse Hit =:= []) of
        true ->
            Idx = al_at(St, 3),
            case (Idx >= 536870912) of
                true -> error("xa-be-wasm-qs: source table exceeds 29-bit index limit");
                false ->
                    St1 = al_put(al_put(al_put(St, 1, al_put(al_at(St, 1), Lbl, Idx)), 2, al_cons(Lbl, al_at(St, 2))), 3, al_wrap((Idx + 1))),
                    al_cons((al_wrap((Idx bsl 3)) bor Tag), St1)
            end;
        false -> al_cons((al_wrap((Hit bsl 3)) bor Tag), St)
    end.

%% Intern a wide 61-bit fixnum into a deduplicated 8-byte data slot `xqw_<i>` for Wasm32 static quotes.
% local
xa_be_wasm_qs_wide_word(X, St) ->
    Hit = maps:get(X, al_at(St, 4), nil),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> xa_be_wasm_qs_src_word(Hit, 2, St);
        false ->
            Wi = al_at(St, 6),
            Lbl = xa_obj_sym("xqw_", Wi, al_at(St, 0)),
            St1 = al_put(al_put(al_put(St, 4, al_put(al_at(St, 4), X, Lbl)), 5, al_cons(al_cons(Lbl, (X * 8)), al_at(St, 5))), 6, al_wrap((Wi + 1))),
            xa_be_wasm_qs_src_word(Lbl, 2, St1)
    end.

%% Intern a static boxed f64 `(4312, bits)` into `xbw_qsf64_<i>`, returning tag-5 source word `(word . st2)`.
% local
xa_be_wasm_qs_f64_word(X, St) ->
    Bits = xa_be_a64_f64_to_bits(X),
    Hit = maps:get(Bits, al_at(St, 7), nil),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> xa_be_wasm_qs_src_word(Hit, 5, St);
        false ->
            Fi = al_at(St, 9),
            Lbl = xa_obj_sym("xbw_qsf64_", Fi, al_at(St, 0)),
            St1 = al_put(al_put(al_put(St, 7, al_put(al_at(St, 7), Bits, Lbl)), 8, al_cons(al_cons(Lbl, Bits), al_at(St, 8))), 9, al_wrap((Fi + 1))),
            xa_be_wasm_qs_src_word(Lbl, 5, St1)
    end.

%% Encode one non-pair atom into a 32-bit Wasm32 DAG field word (`0..2^32-1`), returning `(word . st2)`.
% local
xa_be_wasm_qs_enc_atom(X, St) ->
    case (X =:= nil orelse X =:= []) of
        true -> al_cons(7, St);
        false -> case is_float(X) of
            true -> xa_be_wasm_qs_f64_word(X, St);
            false -> case is_number(X) of
                true -> case ((X >= -268435456) andalso (X =< 268435455)) of
                    true -> W0 = al_wrap((X * 8)),
                    al_cons(case (W0 < 0) of
    true -> (W0 + 4294967296);
    false -> W0
end, St);
                    false -> case al_truthy(xa_be_a64_fixnum_fits(X)) of
                        true -> xa_be_wasm_qs_wide_word(X, St);
                        false -> Pr = xa_cmod_intern_big(al_str(X), al_at(St, 0)),
                        xa_be_wasm_qs_src_word(xa_obj_sym("xbig_", al_car(Pr), al_cdr(Pr)), 2, al_put(St, 0, al_cdr(Pr)))
                    end
                end;
                false -> case is_list(X) of
                    true -> case (al_len(X) =:= 0) of
                        true -> xa_be_wasm_qs_src_word("rt_val_empty_str", 2, St);
                        false ->
                            Pr_1 = xa_cmod_intern_str(X, al_at(St, 0)),
                            xa_be_wasm_qs_src_word(
                                xa_obj_sym("xstr_", al_car(Pr_1), al_cdr(Pr_1)),
                                4,
                                al_put(St, 0, al_cdr(Pr_1))
                            )
                    end;
                    false -> Low = string:lowercase(al_str(X)),
                    case (Low =:= "t") of
                        true -> xa_be_wasm_qs_src_word("rt_val_t", 2, St);
                        false ->
                            Pr_2 = xa_cmod_intern_sym(Low, al_at(St, 0)),
                            xa_be_wasm_qs_src_word(
                                xa_obj_sym("xsym_", al_car(Pr_2), al_cdr(Pr_2)),
                                2,
                                al_put(St, 0, al_cdr(Pr_2))
                            )
                    end
                end
            end
        end
    end.

%% Append packed 8-byte little-endian `[car-w LE32][cdr-w LE32]` onto reversed chunk list `acc`.
% local
xa_be_wasm_qs_push_cell(CarW, CdrW, Acc) ->
    case (CdrW < 268435456) of
        true -> al_cons(bytes_u64((CarW bor al_wrap((CdrW bsl 32)))), Acc);
        false -> [bytes_u32(CdrW) | al_cons(bytes_u32(CarW), Acc)]
    end.

%% Hash-cons one pair `(car-w, cdr-w)` into the Wasm32 global DAG in `st`, returning `(cell-field-word . st2)`.
% local
xa_be_wasm_qs_intern_pair(CarW, CdrW, St) ->
    FastP = ((CarW < 1073741824) andalso (CdrW < 1073741824)),
    K = case al_truthy(FastP) of
        true -> (al_wrap((CarW bsl 30)) bor CdrW);
        false -> ((CarW * 4294967296) + CdrW)
    end,
    Slot = case al_truthy(FastP) of
        true -> 10;
        false -> 11
    end,
    Tbl = al_at(St, Slot),
    Hit = maps:get(K, Tbl, nil),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> al_cons((al_wrap((Hit bsl 3)) bor 1), St);
        false ->
            Idx = al_at(St, 13),
            case (Idx >= 536870912) of
                true -> error("xa-be-wasm-qs: static DAG exceeds 29-bit cell limit");
                false ->
                    B1 = xa_be_wasm_qs_push_cell(CarW, CdrW, al_at(St, 12)),
                    St1 = al_put(al_put(al_put(St, Slot, al_put(Tbl, K, Idx)), 12, B1), 13, al_wrap((Idx + 1))),
                    al_cons((al_wrap((Idx bsl 3)) bor 1), St1)
            end
    end.

%% Bottom-up iterative postorder hash-consing of one static quote into the Wasm32 DAG; returns `(root-idx . st2)`.
% local
xa_be_wasm_qs_hc_loop(Stk, WStk, St) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons((al_car(WStk) bsr 3), St);
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            case (al_car(Top) =:= 0) of
                true ->
                    X = al_cdr(Top),
                    case (is_list(X) andalso X =/= []) of
                        true ->
                            xa_be_wasm_qs_hc_loop(
                                [al_cons(0, al_car(X)) | [al_cons(0, al_cdr(X)) | al_cons([1], Rem)]],
                                WStk,
                                St
                            );
                        false ->
                            R = xa_be_wasm_qs_enc_atom(X, St),
                            xa_be_wasm_qs_hc_loop(Rem, al_cons(al_car(R), WStk), al_cdr(R))
                    end;
                false ->
                    CdrW = al_car(WStk),
                    CarW = al_car(al_cdr(WStk)),
                    R_1 = xa_be_wasm_qs_intern_pair(CarW, CdrW, St),
                    xa_be_wasm_qs_hc_loop(Rem, al_cons(al_car(R_1), al_cdr(al_cdr(WStk))), al_cdr(R_1))
            end
    end.

%% Hash-cons every static quote of `sq` into one shared Wasm32 DAG; returns `(cons roots-fwd st)`.
% local
xa_be_wasm_qs_images_loop(Sq, RootsRev, St) ->
    case (Sq =:= nil orelse Sq =:= []) of
        true -> al_cons(lists:reverse(RootsRev), St);
        false ->
            Ent = al_car(Sq),
            R = xa_be_wasm_qs_hc_loop([al_cons(0, al_cdr(Ent))], nil, St),
            xa_be_wasm_qs_images_loop(al_cdr(Sq), al_cons(al_cons(al_car(Ent), al_car(R)), RootsRev), al_cdr(R))
    end.

%% Prepend wide-fixnum 8-byte slots onto reversed data accumulator `acc`.
% local
xa_be_wasm_qs_wide_items(Ws, Acc) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> Acc;
        false ->
            W = al_car(Ws),
            xa_be_wasm_qs_wide_items(
                al_cdr(Ws),
                [[48, xa_qs_word_bytes(al_cdr(W))] | al_cons([0, al_car(W)], Acc)]
            )
    end.

%% Prepend static boxed f64 `(4312, bits)` records onto reversed data accumulator `acc`.
% local
xa_be_wasm_qs_f64_items(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false ->
            F = al_car(Fs),
            xa_be_wasm_qs_f64_items(
                al_cdr(Fs),
                [[46, al_cdr(F)] | [[46, 4312] | [[0, al_car(F)] | al_cons([50], Acc)]]]
            )
    end.

%% Prepend `(root-byte-off+1, &xq_<qid>)` quad pairs onto reversed data accumulator `acc`.
% local
xa_be_wasm_qs_root_items(Roots, Mod, Acc) ->
    case (Roots =:= nil orelse Roots =:= []) of
        true -> Acc;
        false ->
            R = al_car(Roots),
            xa_be_wasm_qs_root_items(
                al_cdr(Roots),
                Mod,
                [[47, xa_obj_sym("xq_", al_car(R), Mod)] | al_cons([46, al_wrap((al_wrap((al_cdr(R) * 24)) + 1))], Acc)]
            )
    end.

%% Build Wasm32 static-quote DAG plan for live quotes `lquos`.
%% Returns `(list equos qs-bss-rev qs-data-rev ncells nroots mc2)` (`ncells = 0` when no quotes qualify).
xa_be_wasm_qs_build(Lquos, Mc) ->
    Sq = xa_qs_static_quos(Lquos, nil),
    case (Sq =:= nil orelse Sq =:= []) of
        true -> [Lquos, nil, nil, 0, 0, Mc];
        false ->
            Sqm = xa_be_wasm_qs_qid_map(Sq, #{}),
            Equos = xa_qs_eager_quos(Lquos, Sqm, nil),
            St0 = al_vec([maps:get("cmod", Mc, nil), #{}, nil, 0, #{}, nil, 0, #{}, nil, 0, #{}, #{}, nil, 0]),
            Res = xa_be_wasm_qs_images_loop(Sq, nil, St0),
            Roots = al_car(Res),
            St = al_cdr(Res),
            Mod = al_at(St, 0),
            Ncells = al_at(St, 13),
            Nroots = xa_list_len(Roots),
            BssBytes = (al_wrap((al_wrap((Ncells * 24)) + 15)) band -16),
            Packed = bytes_concat(lists:reverse(al_at(St, 12))),
            Qbss = [[49, BssBytes], [0, "xa_qs_cells"], [51]],
            Qdata = begin
                _Th1 = [[50]],
                _Th2 = xa_be_wasm_qs_wide_items(lists:reverse(al_at(St, 5)), _Th1),
                _Th3 = xa_be_wasm_qs_f64_items(lists:reverse(al_at(St, 8)), _Th2),
                _Th4 = al_cons([50], _Th3),
                _Th5 = al_cons([0, "xa_qs_src"], _Th4),
                _Th6 = xa_qs_src_items(lists:reverse(al_at(St, 2)), _Th5),
                _Th7 = al_cons([0, "xa_qs_roots"], _Th6),
                _Th8 = xa_be_wasm_qs_root_items(Roots, Mod, _Th7),
                _Th9 = al_cons([0, "xqp_all"], _Th8),
                al_cons([48, Packed], _Th9)
            end,
            [Equos, Qbss, Qdata, Ncells, Nroots, al_put(Mc, "cmod", Mod)]
    end.

%% Build QID lookup map for static quote entries `sq`.
% local
xa_be_wasm_qs_qid_map(Sq, M) ->
    case (Sq =:= nil orelse Sq =:= []) of
        true -> M;
        false -> xa_be_wasm_qs_qid_map(al_cdr(Sq), al_put(M, al_car(al_car(Sq)), true))
    end.

%% Emit one field decode of `rt_wasm_qs_unpack`: load u32 `[xqp+src-off]`, decode tag 1/2/4/5/0/7, store at `[dst+dst-off]`.
%% Params: 0=cells_p, 1=xqp_p, 2=ncells, 3=src_p, 4=roots_p, 5=nroots. Locals: 6=dst, 7=w, 8=tag, 9=k.
% local
xa_be_wasm_qs_unpack_field(SrcOff, DstOff, Acc) ->
    _Th1 = Acc,
    _Th2 = xa_obj_wasm_local_get(6, _Th1),
    _Th3 = xa_obj_wasm_local_get(1, _Th2),
    _Th4 = xa_obj_wasm_mem(40, 2, SrcOff, _Th3),
    _Th5 = xa_obj_wasm_local_tee(7, _Th4),
    _Th6 = xa_obj_wasm_i32_const(7, _Th5),
    _Th7 = xa_obj_wasm_op(113, _Th6),
    _Th8 = xa_obj_wasm_local_tee(8, _Th7),
    _Th9 = xa_obj_wasm_i32_const(1, _Th8),
    _Th10 = xa_obj_wasm_op(70, _Th9),
    _Th11 = xa_obj_wasm_if(126, _Th10),
    _Th12 = xa_obj_wasm_local_get(0, _Th11),
    _Th13 = xa_obj_wasm_local_get(7, _Th12),
    _Th14 = xa_obj_wasm_i32_const(3, _Th13),
    _Th15 = xa_obj_wasm_op(118, _Th14),
    _Th16 = xa_obj_wasm_i32_const(24, _Th15),
    _Th17 = xa_obj_wasm_op(108, _Th16),
    _Th18 = xa_obj_wasm_op(106, _Th17),
    _Th19 = xa_obj_wasm_op(173, _Th18),
    _Th20 = xa_obj_wasm_i64_const(1, _Th19),
    _Th21 = xa_obj_wasm_op(132, _Th20),
    _Th22 = xa_obj_wasm_else(_Th21),
    _Th23 = xa_obj_wasm_local_get(8, _Th22),
    _Th24 = xa_obj_wasm_i32_const(2, _Th23),
    _Th25 = xa_obj_wasm_op(70, _Th24),
    _Th26 = xa_obj_wasm_if(126, _Th25),
    _Th27 = xa_obj_wasm_local_get(3, _Th26),
    _Th28 = xa_obj_wasm_local_get(7, _Th27),
    _Th29 = xa_obj_wasm_i32_const(-8, _Th28),
    _Th30 = xa_obj_wasm_op(113, _Th29),
    _Th31 = xa_obj_wasm_op(106, _Th30),
    _Th32 = xa_obj_wasm_mem(40, 2, 0, _Th31),
    _Th33 = xa_obj_wasm_mem(41, 3, 0, _Th32),
    _Th34 = xa_obj_wasm_else(_Th33),
    _Th35 = xa_obj_wasm_local_get(8, _Th34),
    _Th36 = xa_obj_wasm_i32_const(4, _Th35),
    _Th37 = xa_obj_wasm_op(70, _Th36),
    _Th38 = xa_obj_wasm_if(126, _Th37),
    _Th39 = xa_obj_wasm_local_get(3, _Th38),
    _Th40 = xa_obj_wasm_local_get(7, _Th39),
    _Th41 = xa_obj_wasm_i32_const(-8, _Th40),
    _Th42 = xa_obj_wasm_op(113, _Th41),
    _Th43 = xa_obj_wasm_op(106, _Th42),
    _Th44 = xa_obj_wasm_mem(40, 2, 0, _Th43),
    _Th45 = xa_obj_wasm_op(173, _Th44),
    _Th46 = xa_obj_wasm_i64_const(2, _Th45),
    _Th47 = xa_obj_wasm_op(132, _Th46),
    _Th48 = xa_obj_wasm_else(_Th47),
    _Th49 = xa_obj_wasm_local_get(8, _Th48),
    _Th50 = xa_obj_wasm_i32_const(5, _Th49),
    _Th51 = xa_obj_wasm_op(70, _Th50),
    _Th52 = xa_obj_wasm_if(126, _Th51),
    _Th53 = xa_obj_wasm_local_get(3, _Th52),
    _Th54 = xa_obj_wasm_local_get(7, _Th53),
    _Th55 = xa_obj_wasm_i32_const(-8, _Th54),
    _Th56 = xa_obj_wasm_op(113, _Th55),
    _Th57 = xa_obj_wasm_op(106, _Th56),
    _Th58 = xa_obj_wasm_mem(40, 2, 0, _Th57),
    _Th59 = xa_obj_wasm_op(173, _Th58),
    _Th60 = xa_obj_wasm_i64_const(5, _Th59),
    _Th61 = xa_obj_wasm_op(132, _Th60),
    _Th62 = xa_obj_wasm_else(_Th61),
    _Th63 = xa_obj_wasm_local_get(7, _Th62),
    _Th64 = xa_obj_wasm_op(172, _Th63),
    _Th65 = xa_obj_wasm_end(_Th64),
    _Th66 = xa_obj_wasm_end(_Th65),
    _Th67 = xa_obj_wasm_end(_Th66),
    _Th68 = xa_obj_wasm_end(_Th67),
    xa_obj_wasm_mem(55, 3, DstOff, _Th68).

%% Wasm32 stub body of `rt_wasm_qs_unpack(cells_p, xqp_p, ncells, src_p, roots_p, nroots)` (zero GC/allocs).
xa_be_wasm_qs_unpack_body() ->
    A0 = begin
        _Th1 = nil,
        _Th2 = xa_obj_wasm_local_get(0, _Th1),
        _Th3 = xa_obj_wasm_local_set(6, _Th2),
        _Th4 = xa_obj_wasm_local_get(2, _Th3),
        _Th5 = xa_obj_wasm_local_set(9, _Th4),
        _Th6 = xa_obj_wasm_block(64, _Th5),
        _Th7 = xa_obj_wasm_loop(64, _Th6),
        _Th8 = xa_obj_wasm_local_get(9, _Th7),
        _Th9 = xa_obj_wasm_op(69, _Th8),
        _Th10 = xa_obj_wasm_br_if(1, _Th9),
        _Th11 = xa_obj_wasm_local_get(6, _Th10),
        _Th12 = xa_obj_wasm_i64_const(6152, _Th11),
        xa_obj_wasm_mem(55, 3, 0, _Th12)
    end,
    A1 = xa_be_wasm_qs_unpack_field(4, 16, xa_be_wasm_qs_unpack_field(0, 8, A0)),
    A2 = begin
        _Th1_1 = A1,
        _Th2_1 = xa_obj_wasm_local_get(1, _Th1_1),
        _Th3_1 = xa_obj_wasm_i32_const(8, _Th2_1),
        _Th4_1 = xa_obj_wasm_op(106, _Th3_1),
        _Th5_1 = xa_obj_wasm_local_set(1, _Th4_1),
        _Th6_1 = xa_obj_wasm_local_get(6, _Th5_1),
        _Th7_1 = xa_obj_wasm_i32_const(24, _Th6_1),
        _Th8_1 = xa_obj_wasm_op(106, _Th7_1),
        _Th9_1 = xa_obj_wasm_local_set(6, _Th8_1),
        _Th10_1 = xa_obj_wasm_local_get(9, _Th9_1),
        _Th11_1 = xa_obj_wasm_i32_const(1, _Th10_1),
        _Th12_1 = xa_obj_wasm_op(107, _Th11_1),
        _Th13 = xa_obj_wasm_local_set(9, _Th12_1),
        _Th14 = xa_obj_wasm_br(0, _Th13),
        _Th15 = xa_obj_wasm_end(_Th14),
        _Th16 = xa_obj_wasm_end(_Th15),
        _Th17 = xa_obj_wasm_local_get(5, _Th16),
        _Th18 = xa_obj_wasm_local_set(9, _Th17),
        _Th19 = xa_obj_wasm_block(64, _Th18),
        _Th20 = xa_obj_wasm_loop(64, _Th19),
        _Th21 = xa_obj_wasm_local_get(9, _Th20),
        _Th22 = xa_obj_wasm_op(69, _Th21),
        _Th23 = xa_obj_wasm_br_if(1, _Th22),
        _Th24 = xa_obj_wasm_local_get(4, _Th23),
        _Th25 = xa_obj_wasm_mem(40, 2, 8, _Th24),
        _Th26 = xa_obj_wasm_local_get(0, _Th25),
        _Th27 = xa_obj_wasm_local_get(4, _Th26),
        _Th28 = xa_obj_wasm_mem(40, 2, 0, _Th27),
        _Th29 = xa_obj_wasm_op(106, _Th28),
        _Th30 = xa_obj_wasm_op(173, _Th29),
        _Th31 = xa_obj_wasm_mem(55, 3, 0, _Th30),
        _Th32 = xa_obj_wasm_local_get(4, _Th31),
        _Th33 = xa_obj_wasm_i32_const(16, _Th32),
        _Th34 = xa_obj_wasm_op(106, _Th33),
        _Th35 = xa_obj_wasm_local_set(4, _Th34),
        _Th36 = xa_obj_wasm_local_get(9, _Th35),
        _Th37 = xa_obj_wasm_i32_const(1, _Th36),
        _Th38 = xa_obj_wasm_op(107, _Th37),
        _Th39 = xa_obj_wasm_local_set(9, _Th38),
        _Th40 = xa_obj_wasm_br(0, _Th39),
        _Th41 = xa_obj_wasm_end(_Th40),
        xa_obj_wasm_end(_Th41)
    end,
    [[127, 127, 127, 127], A2].

%% Intern string `s` into `.debug_str` state `(list tbl parts-rev pos)`, returning `(cons off st2)`.
% local
xa_be_wasm_dw_str(S, St) ->
    Hit = maps:get(S, al_nth(0, St), nil),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> al_cons(Hit, St);
        false ->
            Pos = al_nth(2, St),
            Cs = xa_dw_cstr(S),
            St1 = [al_put(al_nth(0, St), S, Pos), al_cons(Cs, al_nth(1, St)), al_wrap((Pos + al_len(Cs)))],
            al_cons(Pos, St1)
    end.

%% Map surviving pre-shake user function indices `[i, end)` through `remap` into a post-shake membership set.
% local
xa_be_wasm_dw_user_set(I, End, Remap, M) ->
    case (I >= End) of
        true -> M;
        false ->
            Ni = maps:get(I, Remap, nil),
            xa_be_wasm_dw_user_set(
                al_wrap((I + 1)),
                End,
                Remap,
                case (Ni =:= nil orelse Ni =:= []) of
                    true -> M;
                    false -> al_put(M, Ni, true)
                end
            )
    end.

%% Look up `(file . line)` for Wasm debug function name `nm` in source scan `lmap`, returning `nil` if unresolved.
% local
xa_be_wasm_dw_fl(Nm, Lmap) ->
    K = xa_dw_line_key(Nm),
    H = maps:get(Nm, Lmap, nil),
    case (H =:= nil orelse H =:= []) of
        true -> maps:get(K, Lmap, nil);
        false -> H
    end.

%% Build DWARF subprogram records `(list name file line low-pc size stmts)` strictly for resolved user functions.
% local
xa_be_wasm_dw_subs(Spans, Names, Drows, UserSet, Lmap, Idx, Acc) ->
    case (Spans =:= nil orelse Spans =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Sp = al_car(Spans),
            Low = al_car(Sp),
            Sz = al_cdr(Sp),
            Nm = case (is_list(Names) andalso Names =/= []) of
                true -> al_car(Names);
                false -> nil
            end,
            Stmts = case (is_list(Drows) andalso Drows =/= []) of
                true -> al_car(Drows);
                false -> nil
            end,
            Fl = case ((not al_null(maps:get(Idx, UserSet, nil))) andalso is_list(Nm) andalso (Sz > 0)) of
                true -> xa_be_wasm_dw_fl(Nm, Lmap);
                false -> nil
            end,
            xa_be_wasm_dw_subs(
                al_cdr(Spans),
                case (is_list(Names) andalso Names =/= []) of
                    true -> al_cdr(Names);
                    false -> nil
                end,
                case (is_list(Drows) andalso Drows =/= []) of
                    true -> al_cdr(Drows);
                    false -> nil
                end,
                UserSet,
                Lmap,
                al_wrap((Idx + 1)),
                case (Fl =:= nil orelse Fl =:= []) of
                    true -> Acc;
                    false -> al_cons([Nm, al_car(Fl), al_cdr(Fl), Low, Sz, Stmts], Acc)
                end
            )
    end.

%% Compute `(cons min-low max-end)` across subprogram records `subs`.
% local
xa_be_wasm_dw_bounds(Subs, Lo, Hi) ->
    case (Subs =:= nil orelse Subs =:= []) of
        true -> al_cons(Lo, Hi);
        false ->
            S = al_car(Subs),
            A = al_nth(3, S),
            B = al_wrap((A + al_nth(4, S))),
            xa_be_wasm_dw_bounds(
                al_cdr(Subs),
                case (A < Lo) of
                    true -> A;
                    false -> Lo
                end,
                case (B > Hi) of
                    true -> B;
                    false -> Hi
                end
            )
    end.

%% Standard DWARF v4 `.debug_abbrev` for WebAssembly (`DW_TAG_compile_unit` + `DW_TAG_subprogram`, 32-bit PCs).
% local
xa_be_wasm_dw_abbrev() ->
    xa_dw_join(
        [
            xa_dw_u8(1),
            xa_dw_u8(17),
            xa_dw_u8(1),
            xa_dw_u8(37),
            xa_dw_u8(14),
            xa_dw_u8(19),
            xa_dw_u8(5),
            xa_dw_u8(3),
            xa_dw_u8(14),
            xa_dw_u8(27),
            xa_dw_u8(14),
            xa_dw_u8(16),
            xa_dw_u8(23),
            xa_dw_u8(17),
            xa_dw_u8(1),
            xa_dw_u8(18),
            xa_dw_u8(6),
            xa_dw_u8(0),
            xa_dw_u8(0),
            xa_dw_u8(2),
            xa_dw_u8(46),
            xa_dw_u8(0),
            xa_dw_u8(3),
            xa_dw_u8(14),
            xa_dw_u8(58),
            xa_dw_u8(6),
            xa_dw_u8(59),
            xa_dw_u8(6),
            xa_dw_u8(17),
            xa_dw_u8(1),
            xa_dw_u8(18),
            xa_dw_u8(6),
            xa_dw_u8(0),
            xa_dw_u8(0),
            xa_dw_u8(0)
        ]
    ).

%% Encode all `DW_TAG_subprogram` DIEs into reversed byte-string chunks, updating `.debug_str` state `st`.
% local
xa_be_wasm_dw_sub_dies(Subs, St, Acc) ->
    case (Subs =:= nil orelse Subs =:= []) of
        true -> al_cons(lists:reverse(Acc), St);
        false ->
            S = al_car(Subs),
            Sr = xa_be_wasm_dw_str(al_nth(0, S), St),
            Die = xa_dw_join(
                [
                    xa_dw_u8(2),
                    xa_dw_u32(al_car(Sr)),
                    xa_dw_u32(al_nth(1, S)),
                    xa_dw_u32(al_nth(2, S)),
                    xa_dw_u32(al_nth(3, S)),
                    xa_dw_u32(al_nth(4, S))
                ]
            ),
            xa_be_wasm_dw_sub_dies(al_cdr(Subs), al_cdr(Sr), al_cons(Die, Acc))
    end.

%% Emit statement-level line-program opcodes for one subprogram's exact `(rel-off . src)` list.
% local
xa_be_wasm_dw_line_stmts(Stmts, Sz, CurRel, CurFile, CurLine, Acc) ->
    case (Stmts =:= nil orelse Stmts =:= []) of
        true -> al_cons(CurRel, Acc);
        false ->
            R = al_car(Stmts),
            Ro = al_car(R),
            Src = al_cdr(R),
            F = xa_dws_src_file(Src),
            L = xa_dws_src_line(Src),
            case ((Ro =< CurRel) orelse
                (Ro >= Sz) orelse
                (F =< 0) orelse
                (L =< 0) orelse
                ((F =:= CurFile) andalso (L =:= CurLine))) of
                true -> xa_be_wasm_dw_line_stmts(al_cdr(Stmts), Sz, CurRel, CurFile, CurLine, Acc);
                false ->
                    A1 = case (F =:= CurFile) of
                        true -> Acc;
                        false -> [xa_dw_uleb(F) | al_cons(xa_dw_u8(4), Acc)]
                    end,
                    A2 = case (L =:= CurLine) of
                        true -> A1;
                        false -> [xa_dw_sleb(al_wrap((L - CurLine))) | al_cons(xa_dw_u8(3), A1)]
                    end,
                    A3 = [xa_dw_u8(1) | [xa_dw_uleb(al_wrap((Ro - CurRel))) | al_cons(xa_dw_u8(2), A2)]],
                    xa_be_wasm_dw_line_stmts(al_cdr(Stmts), Sz, Ro, F, L, A3)
            end
    end.

%% Emit `.debug_line` sequences for all subprograms `subs` (`addr_size = 4`, Code-section-relative PCs).
% local
xa_be_wasm_dw_line_seqs(Subs, Acc) ->
    case (Subs =:= nil orelse Subs =:= []) of
        true -> xa_dw_join(lists:reverse(Acc));
        false ->
            S = al_car(Subs),
            F = al_nth(1, S),
            L = al_nth(2, S),
            Low = al_nth(3, S),
            Sz = al_nth(4, S),
            Stmts = al_nth(5, S),
            A0 = [xa_dw_u8(1) | [xa_dw_sleb(al_wrap((L - 1))) | [xa_dw_u8(3) | [xa_dw_uleb(F) | [xa_dw_u8(4) | [xa_dw_u32(Low) | [xa_dw_u8(2) | [xa_dw_u8(5) | al_cons(xa_dw_u8(0), Acc)]]]]]]]],
            Sr = xa_be_wasm_dw_line_stmts(Stmts, Sz, 0, F, L, A0),
            A1 = [xa_dw_u8(1) | [xa_dw_u8(1) | [xa_dw_u8(0) | [xa_dw_uleb(al_wrap((Sz - al_car(Sr)))) | al_cons(xa_dw_u8(2), al_cdr(Sr))]]]],
            xa_be_wasm_dw_line_seqs(al_cdr(Subs), A1)
    end.

%% Build DWARF v4 `.debug_line` payload for `subs` and source file list `usrcs`.
% local
xa_be_wasm_dw_line(Subs, Usrcs) ->
    Files = case (Usrcs =:= nil orelse Usrcs =:= []) of
        true -> ["<alien>"];
        false -> Usrcs
    end,
    Pro = xa_dw_join(
        [
            xa_dw_u8(1),
            xa_dw_u8(1),
            xa_dw_u8(1),
            xa_dw_u8(251),
            xa_dw_u8(14),
            xa_dw_u8(13),
            xa_dw_u8(0),
            xa_dw_u8(1),
            xa_dw_u8(1),
            xa_dw_u8(1),
            xa_dw_u8(1),
            xa_dw_u8(0),
            xa_dw_u8(0),
            xa_dw_u8(0),
            xa_dw_u8(1),
            xa_dw_u8(0),
            xa_dw_u8(0),
            xa_dw_u8(1),
            xa_dw_u8(0),
            xa_dw_line_files(Files, nil)
        ]
    ),
    Prog = xa_be_wasm_dw_line_seqs(Subs, nil),
    Ulen = al_wrap((al_wrap((6 + al_len(Pro))) + al_len(Prog))),
    xa_dw_join([xa_dw_u32(Ulen), xa_dw_u16(4), xa_dw_u32(al_len(Pro)), Pro, Prog]).

%% Build WebAssembly DWARF v4 custom sections (`.debug_abbrev`, `.debug_info`, `.debug_line`, `.debug_str`)
%% when `-g` (`dbg`) is active; returns `nil` (zero bytes) when `dbg` is `nil`.
% !caps: (!fs-ro !try)
xa_be_wasm_dwarf_customs(Funcs, AllNames, DbgRows, Nimp, UStart, UEnd, Remap, Dbg) ->
    case (Dbg =:= nil orelse Dbg =:= []) of
        true -> nil;
        false ->
            Disp = xa_dw_display(Dbg),
            Cdir = al_at(Disp, 0),
            Usrcs = al_at(Disp, 1),
            Scan = xa_dw_scan_sources(al_nth(1, Dbg)),
            Lmap = al_at(Scan, 0),
            Spans = xa_obj_wasm_code_spans(Funcs),
            Kept = xa_be_wasm_keep_names(AllNames, 0, Remap, nil),
            Fnames = xa_be_wasm_drop_n(Kept, Nimp),
            Uset = xa_be_wasm_dw_user_set(UStart, UEnd, Remap, #{}),
            Subs = xa_be_wasm_dw_subs(Spans, Fnames, DbgRows, Uset, Lmap, Nimp, nil),
            Bnds = case (Subs =:= nil orelse Subs =:= []) of
                true -> al_cons(0, 0);
                false -> xa_be_wasm_dw_bounds(Subs, al_nth(3, al_car(Subs)), 0)
            end,
            CuLo = al_car(Bnds),
            CuSz = al_wrap((al_cdr(Bnds) - CuLo)),
            St0 = [al_put(#{}, "", 0), [xa_dw_u8(0)], 1],
            P0 = xa_be_wasm_dw_str(xa_dw_producer(), St0),
            P1 = xa_be_wasm_dw_str(
                case (is_list(Usrcs) andalso Usrcs =/= []) of
                    true -> al_car(Usrcs);
                    false -> "<alien>"
                end,
                al_cdr(P0)
            ),
            P2 = xa_be_wasm_dw_str(Cdir, al_cdr(P1)),
            Sd = xa_be_wasm_dw_sub_dies(Subs, al_cdr(P2), nil),
            CuDie = xa_dw_join(
                [
                    xa_dw_u8(1),
                    xa_dw_u32(al_car(P0)),
                    xa_dw_u16(xa_dw_lang()),
                    xa_dw_u32(al_car(P1)),
                    xa_dw_u32(al_car(P2)),
                    xa_dw_u32(0),
                    xa_dw_u32(CuLo),
                    xa_dw_u32(CuSz)
                ]
            ),
            Body = xa_dw_join(al_cons(CuDie, xa_append_fast(al_car(Sd), [xa_dw_u8(0)]))),
            Info = xa_dw_join([xa_dw_u32(al_wrap((7 + al_len(Body)))), xa_dw_u16(4), xa_dw_u32(0), xa_dw_u8(4), Body]),
            Abbrev = xa_be_wasm_dw_abbrev(),
            Line = xa_be_wasm_dw_line(Subs, Usrcs),
            Dstr = xa_dw_join(lists:reverse(al_nth(1, al_cdr(Sd)))),
            [[".debug_abbrev", Abbrev], [".debug_info", Info], [".debug_line", Line], [".debug_str", Dstr]]
    end.

%% AIR fixture testing indexed `mchk-skip` firing on same-width RMW and NOT firing on mixed-width accesses.
% local
xa_be_wasm_p4_mchk_fixture() ->
    [
        'air-module',
        wasmp4mchk,
        [
            func,
            rmw_same,
            [[p, ptr], [i, i64]],
            '->',
            [i64],
            [attrs, [effects, read, write, trap], [caps]],
            [
                block,
                entry,
                [[p, ptr], [i, i64]],
                ['=', [x, i64], ['l.loadx', [type, i64], p, i, [i, 8], [i, 16]]],
                ['=', [y, i64], ['l.add', x, [i, 1]]],
                ['l.storex', [type, i64], p, i, [i, 8], [i, 16], y],
                [ret, y]
            ]
        ],
        [
            func,
            rmw_diff,
            [[p, ptr], [i, i64], [j, i64]],
            '->',
            [i64],
            [attrs, [effects, read, write, trap], [caps]],
            [
                block,
                entry,
                [[p, ptr], [i, i64], [j, i64]],
                ['=', [x, i64], ['l.loadx', [type, i64], p, i, [i, 8], [i, 16]]],
                ['=', [y, i64], ['l.add', x, [i, 1]]],
                ['l.storex', [type, i64], p, j, [i, 8], [i, 16], y],
                [ret, y]
            ]
        ],
        [
            func,
            mix_idx,
            [[p, ptr], [i, i64]],
            '->',
            [i64],
            [attrs, [effects, read, write, trap], [caps]],
            [
                block,
                entry,
                [[p, ptr], [i, i64]],
                ['=', [b, i8], ['l.loadx', [type, i8], p, i, [i, 1], [i, 16]]],
                ['=', [x, i64], ['l.zext', [type, i64], b]],
                ['l.storex', [type, i64], p, i, [i, 1], [i, 16], x],
                [ret, x]
            ]
        ],
        [
            func,
            mix_fix,
            [[p, ptr]],
            '->',
            [i64],
            [attrs, [effects, read, write, trap], [caps]],
            [
                block,
                entry,
                [[p, ptr]],
                ['=', [b, i8], ['l.load', [type, i8], p, [i, 16]]],
                ['=', [x, i64], ['l.zext', [type, i64], b]],
                ['l.store', [type, i64], p, [i, 16], x],
                [ret, x]
            ]
        ]
    ].

%% Count `mchk-skip` entries for AIR function `fn`.
% local
xa_be_wasm_p4_skip_cnt(Fn) ->
    Mc = al_put(#{}, "nogc", #{}),
    Fx = xa_be_wasm_mk_fx(Fn, nil, nil, nil, Mc),
    Sk = maps:get("mchk-skip", Fx, nil),
    case (Sk =:= nil orelse Sk =:= []) of
        true -> 0;
        false -> al_len(Sk)
    end.

%% Unit self-test for `xa-be-wasm-peep-opt` (`prev-bool` soundness) and `xa-be-wasm-dedup-loop` (strict immutable allowlist).
% local
xa_be_wasm_p6_peep_dedup_selftest() ->
    P1 = xa_be_wasm_peep_opt([32, 69, 65, 0, 114, 69, 69, 11], 70),
    P2 = xa_be_wasm_peep_opt([65, 69, 65, 0, 26, 69, 69, 11], 1),
    P3 = xa_be_wasm_peep_opt([32, 0, 40, 2, 80, 65, 0, 106, 69, 69, 11], 1),
    P4 = xa_be_wasm_peep_opt([32, 0, 32, 1, 72, [tbr], 69, 69, 11], 2),
    P5 = xa_be_wasm_peep_opt([32, 0, 65, 0, 70, 69, 69, 11], 1),
    P6 = xa_be_wasm_peep_opt([32, 0, 65, 0, 70, [dbg, 42], 69, 69, 11], 1),
    Dd = xa_be_wasm_dedup_loop(
        [
            [50],
            [0, "rt_d_aead_hw_flags"],
            [46, 0],
            [50],
            [0, "rt_d_sha512_hw_flags"],
            [46, 0],
            [50],
            [0, "rt_d_sslot_hdr"],
            [46, 0],
            [50],
            [0, "rt_d_sym_t_obj"],
            [46, 0],
            [50],
            [0, "xbw_dr_0"],
            [46, 0],
            [50],
            [0, "xbw_dr_1"],
            [46, 0],
            [50],
            [0, "xstr_1"],
            [46, 42],
            [50],
            [0, "xstr_2"],
            [46, 42],
            [50],
            [0, "xbw_df64_0"],
            [46, 123],
            [50],
            [0, "xbw_df64_1"],
            [46, 123]
        ],
        0,
        #{},
        #{},
        nil
    ),
    Al = al_cdr(Dd),
    case (not (P1 =:= [32, 69, 69, 69, 11])) of
        true -> error(("p6 peep M1 local.get 69 failed: " ++ format_sexp(P1)));
        false -> case (not (P2 =:= [65, 69, 69, 69, 11])) of
            true -> error(("p6 peep M1 i32.const -59 failed: " ++ format_sexp(P2)));
            false -> case (not (P3 =:= [32, 0, 40, 2, 80, 69, 69, 11])) of
                true -> error(("p6 peep M1 i32.load off=80 failed: " ++ format_sexp(P3)));
                false -> case (not (P4 =:= [32, 0, 32, 1, 72, [tbr], 69, 69, 11])) of
                    true -> error(("p6 peep M1 tbr failed: " ++ format_sexp(P4)));
                    false -> case (not (P5 =:= [32, 0, 69, 11])) of
                        true -> error(("p6 peep M1 genuine i32.eq fold failed: " ++ format_sexp(P5)));
                        false -> case (not (P6 =:= [32, 0, 69, [dbg, 42], 11])) of
                            true -> error(("p6 peep M1 dbg fold failed: " ++ format_sexp(P6)));
                            false -> case ((not al_null(maps:get("rt_d_sha512_hw_flags", Al, nil))) orelse
                                (not al_null(maps:get("rt_d_sslot_hdr", Al, nil))) orelse
                                (not al_null(maps:get("rt_d_sym_t_obj", Al, nil))) orelse
                                (not al_null(maps:get("xbw_dr_1", Al, nil)))) of
                                true -> error(("p6 dedup M2 collapsed mutable data: " ++ format_sexp(Al)));
                                false -> case (not ((maps:get("xstr_2", Al, nil) =:= "xstr_1") andalso
                                    (maps:get("xbw_df64_1", Al, nil) =:= "xbw_df64_0"))) of
                                    true -> error(("p6 dedup M2 missed immutable dedup: " ++ format_sexp(Al)));
                                    false -> case (not al_truthy(xa_be_wasm_wave2_selftest())) of
                                        true -> error("wasm wave2 selftest failed");
                                        false -> true
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% CLI self-test (`alien-compiler --call xa-be-wasm-p4-selftest-cli`) verifying indexed check skip, mixed-width guard,
%% compile-time shadow-stack capacity fail-closed check, peephole `prev-bool` soundness, and strict immutable dedup.
% !caps: (!io !try)
xa_be_wasm_p4_selftest_cli() ->
    Parsed = xa_air_parse_mod(xa_be_wasm_p4_mchk_fixture()),
    M = case al_truthy(xa_air_err_p(Parsed)) of
        true -> error(al_cdr(Parsed));
        false -> al_cdr(Parsed)
    end,
    Chk = xa_air_verify_mod_opts(M, true),
    Fs = case al_truthy(al_car(Chk)) of
        true -> xa_air_mod_funcs(M);
        false -> error(xa_air_drv_join_errs(al_nth(1, Chk), ""))
    end,
    CSame = xa_be_wasm_p4_skip_cnt(al_nth(0, Fs)),
    CDiff = xa_be_wasm_p4_skip_cnt(al_nth(1, Fs)),
    CMixi = xa_be_wasm_p4_skip_cnt(al_nth(2, Fs)),
    CMixf = xa_be_wasm_p4_skip_cnt(al_nth(3, Fs)),
    McCmp = al_put(#{}, "wo", al_put(#{}, "compact", true)),
    McDef = al_put(#{}, "wo", #{}),
    _1 = case ((CSame =:= 1) andalso (CDiff =:= 0) andalso (CMixi =:= 0) andalso (CMixf =:= 0)) of
        true -> true;
        false -> error(("p4 mchk-skip mismatch: " ++ format_sexp([CSame, CDiff, CMixi, CMixf])))
    end,
    _2 = xa_be_wasm_q_check_cap(16, McCmp),
    _3 = xa_be_wasm_q_check_cap(20000, McDef),
    _4 = xa_be_wasm_p6_peep_dedup_selftest(),
    RCmp = al_try(fun() -> xa_be_wasm_q_check_cap(20000, McCmp) end),
    RDef = al_try(fun() -> xa_be_wasm_q_check_cap(150000, McDef) end),
    case ((al_at(RCmp, 0) =:= err) andalso (al_at(RDef, 0) =:= err)) of
        true ->
            print("[PASS] wasm p4 mchk-skip + mixed-width + shadow-cap + p6 peep/dedup self-test"),
            0;
        false -> error(("p4 shadow-cap guard did not fail closed: " ++ format_sexp([RCmp, RDef])))
    end.

%% Scan NUL-separated `/proc/self/environ` buffer `buf` for `key` (including `=`) and return its value or nil.
% local
xa_be_wasm_env_find(Buf, Pos, N, Key, Klen) ->
    case (Pos >= N) of
        true -> nil;
        false ->
            Z = string_find(Buf, bytes_byte(0), Pos),
            End = case (Z < 0) of
                true -> N;
                false -> Z
            end,
            case ((al_wrap((End - Pos)) >= Klen) andalso al_truthy(string_eq_at(Buf, Pos, Key))) of
                true -> al_sub(Buf, al_wrap((Pos + Klen)), End);
                false -> xa_be_wasm_env_find(Buf, al_wrap((End + 1)), N, Key, Klen)
            end
    end.

%% Overflow-safe decimal integer parser returning -1 on empty/non-digit, saturating above 64 to 65.
% local
xa_be_wasm_parse_u64_pos(S, I, N, Acc) ->
    case (I >= N) of
        true ->
            case (N =:= 0) of
                true -> -1;
                false -> Acc
            end;
        false ->
            C = al_at(S, I),
            case ((C >= 48) andalso (C =< 57)) of
                true ->
                    Nxt = case (Acc > 64) of
                        true -> 65;
                        false -> al_wrap((al_wrap((Acc * 10)) + al_wrap((C - 48))))
                    end,
                    xa_be_wasm_parse_u64_pos(S, al_wrap((I + 1)), N, Nxt);
                false -> -1
            end
    end.

%% Strip trailing ASCII whitespace/CR/LF bytes from string `s`.
% local
xa_be_wasm_trim_ws(S) ->
    N = al_len(S),
    case ((N > 0) andalso
        al_truthy(begin
            C = al_at(S, al_wrap((N - 1))),
            ((C =:= 10) orelse (C =:= 13) orelse (C =:= 32) orelse (C =:= 9))
        end)) of
        true -> xa_be_wasm_trim_ws(al_sub(S, 0, al_wrap((N - 1))));
        false -> S
    end.

%% Detect host CPU count on Darwin via `sysctl -n hw.ncpu` when `/proc/cpuinfo` is absent (0 on Linux/failure).
% !caps: (!fs-ro !exec !try)
xa_be_wasm_detect_darwin_cpus() ->
    Ci = al_try(fun() -> read_file("/proc/cpuinfo") end),
    case ((al_at(Ci, 0) =:= ok) andalso is_list(al_at(Ci, 1))) of
        true -> 0;
        false ->
            Sr = al_try(fun() -> sys_exec(["/usr/sbin/sysctl", "-n", "hw.ncpu"], "") end),
            case (not ((al_at(Sr, 0) =:= ok) andalso (al_at(al_at(Sr, 1), 0) =:= 0))) of
                true -> 0;
                false ->
                    S = xa_be_wasm_trim_ws(al_at(al_at(Sr, 1), 1)),
                    N = xa_be_wasm_parse_u64_pos(S, 0, al_len(S), 0),
                    case (N < 1) of
                        true -> 0;
                        false -> case (N > 16) of
                            true -> 16;
                            false -> N
                        end
                    end
            end
    end.

%% Read `ALIEN_PAR_WORKERS` (via `/proc/self/environ` on Linux or `/bin/sh` when procfs is absent) with Darwin `sysctl` fallback.
% !caps: (!fs-ro !exec !try)
xa_be_wasm_read_par_workers() ->
    Pr = al_try(fun() -> read_file("/proc/self/environ") end),
    V = case ((al_at(Pr, 0) =:= ok) andalso is_list(al_at(Pr, 1))) of
        true -> xa_be_wasm_env_find(al_at(Pr, 1), 0, al_len(al_at(Pr, 1)), "ALIEN_PAR_WORKERS=", 18);
        false ->
            Sr = al_try(fun() -> sys_exec(["/bin/sh", "-c", "printf '%s' \"$ALIEN_PAR_WORKERS\""], "") end),
            case ((al_at(Sr, 0) =:= ok) andalso (al_at(al_at(Sr, 1), 0) =:= 0)) of
                true -> al_at(al_at(Sr, 1), 1);
                false -> nil
            end
    end,
    N = case ((V =:= nil orelse V =:= []) orelse (al_len(V) =:= 0)) of
        true -> 0;
        false -> xa_be_wasm_parse_u64_pos(V, 0, al_len(V), 0)
    end,
    case (N > 64) of
        true -> 64;
        false -> case (N >= 1) of
            true -> N;
            false -> xa_be_wasm_detect_darwin_cpus()
        end
    end.

%% Choose parallel worker count for `n` Wasm32 work items honoring `par-workers` in `mc`.
% local
xa_be_wasm_choose_workers(N, Mc) ->
    W = maps:get("par-workers", Mc, nil),
    case (is_number(W) andalso (W =:= 1)) of
        true -> 1;
        false -> case (is_number(W) andalso (W >= 2)) of
            true -> case (W < N) of
                true -> W;
                false -> N
            end;
            false -> xa_air_choose_nchunks(N, nil)
        end
    end.

%% Pre-intern one AIR operand into `mc` so parallel workers share read-only constant tables.
% local
xa_be_wasm_preintern_op(Op, Boxed, Dm, RtP, Mc) ->
    Tag = xa_air_v_op_tag(Op),
    A1 = xa_air_v_op_arg1(Op),
    case ((Tag =:= 'imm-i') andalso al_truthy(Boxed) andalso (not al_truthy(xa_be_a64_fixnum_fits(A1)))) of
        true -> al_cdr(xa_be_wasm_int_val(A1, Mc, nil));
        false -> case ((Tag =:= 'imm-f') andalso al_truthy(Boxed)) of
            true -> al_cdr(xa_be_wasm_static_f64_box(xa_be_wasm_fbits(A1), Mc, nil));
            false -> case (Tag =:= 'imm-sym') of
                true -> al_cdr(xa_be_wasm_sym_const(al_str(A1), Mc, nil));
                false -> case (Tag =:= 'imm-str') of
                    true -> al_cdr(xa_be_wasm_str_const(A1, Mc, nil));
                    false -> case (Tag =:= 'imm-data') of
                        true -> Entry = case (Dm =:= nil orelse Dm =:= []) of
                            true -> nil;
                            false -> maps:get(A1, Dm, nil)
                        end,
                        case (Entry =:= nil orelse Entry =:= []) of
                            true -> Mc;
                            false ->
                                K = al_nth(0, Entry),
                                case ((K =:= "u8-vec") orelse (K =:= "i32-vec") orelse (K =:= "i64-vec")) of
                                    true -> Mc;
                                    false -> al_cdr(xa_be_wasm_data_const(A1, Boxed, al_put(al_put(#{}, "dm", Dm), "rt-p", RtP), Mc, nil))
                                end
                        end;
                        false -> Mc
                    end
                end
            end
        end
    end.

%% Pre-intern a list of AIR operands into `mc`.
% local
xa_be_wasm_preintern_ops(Ops, Boxed, Dm, RtP, Mc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Mc;
        false ->
            xa_be_wasm_preintern_ops(
                al_cdr(Ops),
                Boxed,
                Dm,
                RtP,
                xa_be_wasm_preintern_op(al_car(Ops), Boxed, Dm, RtP, Mc)
            )
    end.

%% Pre-intern constant operands of block instructions `i..n-1` into `mc`.
% local
xa_be_wasm_preintern_insts(Insts, I, N, Dm, RtP, Mc) ->
    case (I >= N) of
        true -> Mc;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Boxed = ((Op =:= "h.const") orelse (Op =:= "h.box")),
            xa_be_wasm_preintern_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Dm,
                RtP,
                xa_be_wasm_preintern_ops(xa_air_inst_args(Ins), Boxed, Dm, RtP, Mc)
            )
    end.

%% Pre-intern constant operands across blocks `bi..nb-1` of one function into `mc`.
% local
xa_be_wasm_preintern_blks(Blks, Bi, Nb, Dm, RtP, Mc) ->
    case (Bi >= Nb) of
        true -> Mc;
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Insts = xa_air_blk_insts(B),
            Mc1 = xa_be_wasm_preintern_insts(Insts, 0, xa_air_v_ninsts(Insts), Dm, RtP, Mc),
            Tm = xa_air_blk_term(B),
            Mc2 = case (Tm =:= nil orelse Tm =:= []) of
                true -> Mc1;
                false -> xa_be_wasm_preintern_ops(xa_air_term_args(Tm), nil, Dm, RtP, Mc1)
            end,
            xa_be_wasm_preintern_blks(Blks, al_wrap((Bi + 1)), Nb, Dm, RtP, Mc2)
    end.

%% Deterministically pre-intern constant operands across `fns` in module order before parallel lowering.
% local
xa_be_wasm_preintern_fns(Fns, Dm, RtP, Mc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Mc;
        false ->
            Blks = xa_air_fn_blocks(al_car(Fns)),
            xa_be_wasm_preintern_fns(
                al_cdr(Fns),
                Dm,
                RtP,
                xa_be_wasm_preintern_blks(Blks, 0, xa_air_v_nblks(Blks), Dm, RtP, Mc)
            )
    end.

%% Worker inner loop compiling one LPT bucket of `(idx . fn)` pairs against read-only `mc`.
% local
xa_be_wasm_par_compile_loop(Items, Dm, Flm, RtP, Mc, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Items),
            R = xa_be_wasm_compile_fn(al_cdr(It), Dm, Flm, RtP, Mc),
            xa_be_wasm_par_compile_loop(
                al_cdr(Items),
                Dm,
                Flm,
                RtP,
                Mc,
                al_cons(al_cons(al_car(It), case (al_cdr(R) =:= Mc) of
                    true -> al_car(R);
                    false -> nil
                end), Acc)
            )
    end.

%% `pmap-vec` worker compiling one LPT chunk of AIR functions into Wasm records.
xa_be_wasm_par_compile_chunk(Task) ->
    Sh = al_cdr(Task),
    xa_be_wasm_par_compile_loop(
        al_car(Task),
        al_nth(0, Sh),
        al_nth(1, Sh),
        al_nth(2, Sh),
        al_nth(3, Sh),
        nil
    ).

%% Collect non-empty index-sorted chunk result lists from a `pmap-vec` output vector.
% local
xa_be_wasm_par_collect_runs(ResVec, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Ps = al_at(ResVec, I),
            xa_be_wasm_par_collect_runs(
                ResVec,
                al_wrap((I + 1)),
                N,
                case (Ps =:= nil orelse Ps =:= []) of
                    true -> Acc;
                    false -> al_cons(Ps, Acc)
                end
            )
    end.

%% Reassemble compiled records in `0..n-1` order, recompiling any rare `mc`-mutating function sequentially.
% local
xa_be_wasm_par_merge_compile(Pairs, FnsVec, Dm, Flm, RtP, Mc, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> al_cons(Acc, Mc);
        false ->
            P = al_car(Pairs),
            Rec = al_cdr(P),
            case (not (Rec =:= nil orelse Rec =:= [])) of
                true -> xa_be_wasm_par_merge_compile(al_cdr(Pairs), FnsVec, Dm, Flm, RtP, Mc, al_cons(Rec, Acc));
                false ->
                    R = xa_be_wasm_compile_fn(al_at(FnsVec, al_car(P)), Dm, Flm, RtP, Mc),
                    xa_be_wasm_par_merge_compile(
                        al_cdr(Pairs),
                        FnsVec,
                        Dm,
                        Flm,
                        RtP,
                        al_cdr(R),
                        al_cons(al_car(R), Acc)
                    )
            end
    end.

%% Compile AIR functions to Wasm records using deterministic LPT `pmap-vec` waves when large enough.
xa_be_wasm_compile_fns_par(Fns, Dm, Flm, RtP, Mc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(nil, Mc);
        false ->
            Tg = xa_air_opt_par_tag_all(Fns, 0, nil, 0),
            N = al_nth(1, Tg),
            Tw = al_nth(2, Tg),
            case ((N < 16) orelse (Tw < 160)) of
                true -> xa_be_wasm_compile_fns(Fns, Dm, Flm, RtP, Mc, nil);
                false ->
                    Mc1 = xa_be_wasm_preintern_fns(Fns, Dm, RtP, Mc),
                    Nw = xa_be_wasm_choose_workers(N, Mc1),
                    case (Nw =< 1) of
                        true -> xa_be_wasm_compile_fns(Fns, Dm, Flm, RtP, Mc1, nil);
                        false ->
                            Buckets = xa_air_opt_par_lpt_buckets(al_nth(0, Tg), Nw),
                            Tasks = xa_air_opt_par_mk_tasks(Buckets, [Dm, Flm, RtP, Mc1], nil),
                            ResVec = pmap_vec(fun xa_be_wasm_par_compile_chunk/1, Tasks),
                            Merged = xa_air_opt_par_merge_runs_idx(xa_be_wasm_par_collect_runs(ResVec, 0, al_len(ResVec), nil)),
                            xa_be_wasm_par_merge_compile(Merged, xa_air_list_to_vec(Fns), Dm, Flm, RtP, Mc1, nil)
                    end
            end
    end.

%% True for pure side-effect-free 1-push opcodes whose output followed by `drop` can be elided.
% local
xa_be_wasm_peep_pure_push_p(Op) ->
    ((Op =:= 32) orelse (Op =:= 35) orelse ((Op >= 65) andalso (Op =< 68))).

%% Match `i32.const 0` (`65 0`) followed (across `(dbg src)`) by `i32.eq`, identity binop, `i32.ne+(br_if|if)`, or `drop`.
% local
xa_be_wasm_peep_i32z(Rest, Acc) ->
    Sk = xa_obj_wasm_pp_skip_dbg(Rest, Acc),
    R = al_car(Sk),
    case (not ((is_list(R) andalso R =/= []) andalso (not al_pairp(al_car(R))))) of
        true -> nil;
        false ->
            Op2 = al_car(R),
            case (Op2 =:= 70) of
                true -> [al_cdr(R), eqz, al_cons(69, al_cdr(Sk))];
                false -> case ((Op2 =:= 106) orelse
                    (Op2 =:= 107) orelse
                    (Op2 =:= 114) orelse
                    (Op2 =:= 115) orelse
                    (Op2 =:= 116) orelse
                    (Op2 =:= 117) orelse
                    (Op2 =:= 118) orelse
                    (Op2 =:= 26)) of
                    true -> [al_cdr(R), nil, al_cdr(Sk)];
                    false -> case (Op2 =:= 71) of
                        true -> Sk2 = xa_obj_wasm_pp_skip_dbg(al_cdr(R), al_cdr(Sk)),
                        R2 = al_car(Sk2),
                        case ((is_list(R2) andalso R2 =/= []) andalso
                            (not al_pairp(al_car(R2))) andalso
                            ((al_car(R2) =:= 13) orelse (al_car(R2) =:= 4))) of
                            true -> [R2, nil, al_cdr(Sk2)];
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% Match `i64.const 0` (`66 0`) followed (across `(dbg src)`) by `i64.eq`, `i64.ne` (+ `i32.eqz`/`if..else`), identity binop, or `drop`.
% local
xa_be_wasm_peep_i64z(Rest, Acc) ->
    Sk = xa_obj_wasm_pp_skip_dbg(Rest, Acc),
    R = al_car(Sk),
    case (not ((is_list(R) andalso R =/= []) andalso (not al_pairp(al_car(R))))) of
        true -> nil;
        false ->
            Op2 = al_car(R),
            case (Op2 =:= 81) of
                true -> [al_cdr(R), bool, al_cons(80, al_cdr(Sk))];
                false -> case ((Op2 =:= 124) orelse
                    (Op2 =:= 125) orelse
                    (Op2 =:= 132) orelse
                    (Op2 =:= 133) orelse
                    (Op2 =:= 134) orelse
                    (Op2 =:= 135) orelse
                    (Op2 =:= 136) orelse
                    (Op2 =:= 26)) of
                    true -> [al_cdr(R), nil, al_cdr(Sk)];
                    false -> case (Op2 =:= 82) of
                        true -> Sk2 = xa_obj_wasm_pp_skip_dbg(al_cdr(R), al_cdr(Sk)),
                        R2 = al_car(Sk2),
                        case ((is_list(R2) andalso R2 =/= []) andalso (not al_pairp(al_car(R2))) andalso (al_car(R2) =:= 69)) of
                            true -> [al_cdr(R2), bool, al_cons(80, al_cdr(Sk2))];
                            false -> case ((is_list(R2) andalso R2 =/= []) andalso
                                (not al_pairp(al_car(R2))) andalso
                                (al_car(R2) =:= 4) andalso
                                al_pairp(al_cdr(R2)) andalso
                                (not al_pairp(al_car(al_cdr(R2))))) of
                                true -> Sp = xa_be_wasm_peep_split_if(al_cdr(al_cdr(R2)), 0, nil, nil, nil),
                                case (Sp =:= nil orelse Sp =:= []) of
                                    true -> [al_cdr(R), i64ne0, [82 | [0 | al_cons(66, al_cdr(Sk))]]];
                                    false ->
                                        Reord = xa_append_fast(al_nth(1, Sp), al_cons(5, xa_append_fast(al_nth(0, Sp), al_cons(11, al_nth(2, Sp))))),
                                        [[4 | al_cons(al_car(al_cdr(R2)), Reord)], bool, al_cons(80, al_cdr(Sk2))]
                                end;
                                false -> [al_cdr(R), i64ne0, [82 | [0 | al_cons(66, al_cdr(Sk))]]]
                            end
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% Match `i32.eqz; i32.eqz` when top-of-stack is already boolean (`0`/`1`), preserving `(dbg src)` markers.
% local
xa_be_wasm_peep_eqz_bool(Rest, Acc) ->
    Sk = xa_obj_wasm_pp_skip_dbg(Rest, Acc),
    R = al_car(Sk),
    case ((is_list(R) andalso R =/= []) andalso (not al_pairp(al_car(R))) andalso (al_car(R) =:= 69)) of
        true -> [al_cdr(R), bool, al_cdr(Sk)];
        false -> nil
    end.

%% Match `i32.eqz; i32.eqz` followed (across `(dbg src)`) by `br_if` or `if`.
% local
xa_be_wasm_peep_eqz2(Rest, Acc) ->
    Sk = xa_obj_wasm_pp_skip_dbg(Rest, Acc),
    R = al_car(Sk),
    case (not ((is_list(R) andalso R =/= []) andalso (not al_pairp(al_car(R))) andalso (al_car(R) =:= 69))) of
        true -> nil;
        false ->
            Sk2 = xa_obj_wasm_pp_skip_dbg(al_cdr(R), al_cdr(Sk)),
            R2 = al_car(Sk2),
            case ((is_list(R2) andalso R2 =/= []) andalso
                (not al_pairp(al_car(R2))) andalso
                ((al_car(R2) =:= 13) orelse (al_car(R2) =:= 4))) of
                true -> [R2, nil, al_cdr(Sk2)];
                false -> nil
            end
    end.

%% Split body after `if <bt>` into `(list A-fwd B-fwd after-end)` if a depth-0 `else` exists, else `nil`.
% local
xa_be_wasm_peep_split_if(Xs, D, HasElse, ARev, Cur) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_pairp(al_car(Xs)) of
            true -> xa_be_wasm_peep_split_if(al_cdr(Xs), D, HasElse, ARev, al_cons(al_car(Xs), Cur));
            false -> Op = al_car(Xs),
            case ((D =:= 0) andalso (Op =:= 5)) of
                true -> case al_truthy(HasElse) of
                    true -> nil;
                    false -> xa_be_wasm_peep_split_if(al_cdr(Xs), 0, true, Cur, nil)
                end;
                false -> case ((D =:= 0) andalso (Op =:= 11)) of
                    true -> case al_truthy(HasElse) of
                        true -> [lists:reverse(ARev), lists:reverse(Cur), al_cdr(Xs)];
                        false -> nil
                    end;
                    false -> Cp = xa_obj_wasm_pp_copy_imm(Op, al_cdr(Xs), al_cons(Op, Cur)),
                    D2 = case ((Op =:= 2) orelse (Op =:= 3) orelse (Op =:= 4) orelse (Op =:= 6)) of
                        true -> al_wrap((D + 1));
                        false -> case ((Op =:= 11) orelse (Op =:= 24)) of
                            true -> al_wrap((D - 1));
                            false -> D
                        end
                    end,
                    xa_be_wasm_peep_split_if(al_car(Cp), D2, HasElse, ARev, al_cdr(Cp))
                end
            end
        end
    end.

%% Match `i32.eqz; if <bt> A else B end` -> `if <bt> B else A end`, splicing `if <bt>` back into `xs` for `cstk` parity.
% local
xa_be_wasm_peep_eqz_if(Rest, Acc) ->
    Sk = xa_obj_wasm_pp_skip_dbg(Rest, Acc),
    R = al_car(Sk),
    case (not ((is_list(R) andalso R =/= []) andalso
        (not al_pairp(al_car(R))) andalso
        (al_car(R) =:= 4) andalso
        al_pairp(al_cdr(R)) andalso
        (not al_pairp(al_car(al_cdr(R)))))) of
        true -> nil;
        false ->
            Sp = xa_be_wasm_peep_split_if(al_cdr(al_cdr(R)), 0, nil, nil, nil),
            case (Sp =:= nil orelse Sp =:= []) of
                true -> nil;
                false ->
                    Reord = xa_append_fast(al_nth(1, Sp), al_cons(5, xa_append_fast(al_nth(0, Sp), al_cons(11, al_nth(2, Sp))))),
                    [[4 | al_cons(al_car(al_cdr(R)), Reord)], nil, al_cdr(Sk)]
            end
    end.

%% True when `prev-op` proves top-of-stack is already a `0`/`1` boolean.
% local
xa_be_wasm_peep_bool_p(PrevOp) ->
    ((PrevOp =:= bool) orelse
        (PrevOp =:= eqz) orelse
        (PrevOp =:= i64ne0) orelse
        ((is_list(PrevOp) andalso PrevOp =/= []) andalso (al_car(PrevOp) =:= inv))).

%% Classify normal emitted opcode `op` for downstream peepholes without ever inspecting raw immediate bytes.
% local
xa_be_wasm_peep_next_prev(Op) ->
    case (Op =:= 69) of
        true -> eqz;
        false -> case (xa_obj_wasm_pp_inv_cmp(Op) >= 0) of
            true -> al_cons(inv, Op);
            false -> case ((Op >= 69) andalso (Op =< 102)) of
                true -> bool;
                false -> case al_truthy(xa_obj_wasm_pp_noreturn_p(Op)) of
                    true -> noret;
                    false -> nil
                end
            end
        end
    end.

%% Pass 2 of bytecode peephole: fold zero/tag comparisons, extends, `if; br; end`, `br_if 0; br L; end`, `unreachable`, `nop`, and pure-push+`drop`.
% local
xa_be_wasm_peep_bytes(Xs, PrevOp, Cstk, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_pairp(al_car(Xs)) of
            true -> xa_be_wasm_peep_bytes(
                al_cdr(Xs),
                case (al_car(al_car(Xs)) =:= dbg) of
                    true -> PrevOp;
                    false -> nil
                end,
                Cstk,
                al_cons(al_car(Xs), Acc)
            );
            false -> case (al_car(Xs) =:= 1) of
                true -> xa_be_wasm_peep_bytes(al_cdr(Xs), PrevOp, Cstk, Acc);
                false -> case ((al_car(Xs) =:= 0) andalso (PrevOp =:= noret)) of
                    true -> xa_be_wasm_peep_bytes(al_cdr(Xs), noret, Cstk, Acc);
                    false -> Op = al_car(Xs),
                    Rest = al_cdr(Xs),
                    M = case ((Op =:= 65) andalso
                        (is_list(Rest) andalso Rest =/= []) andalso
                        (not al_pairp(al_car(Rest))) andalso
                        (al_car(Rest) =:= 0)) of
                        true -> xa_be_wasm_peep_i32z(al_cdr(Rest), Acc);
                        false -> case ((Op =:= 65) andalso
                            (is_list(Rest) andalso Rest =/= []) andalso
                            (not al_pairp(al_car(Rest))) andalso
                            (((al_car(Rest) =:= 1) andalso al_truthy(xa_be_wasm_peep_bool_p(PrevOp))) orelse
                                (al_car(Rest) =:= 127))) of
                            true -> xa_be_wasm_peep_and_id(
                                113,
                                case (al_car(Rest) =:= 1) of
                                    true -> PrevOp;
                                    false -> nil
                                end,
                                al_cdr(Rest),
                                Acc
                            );
                            false -> case ((Op =:= 66) andalso
                                (is_list(Rest) andalso Rest =/= []) andalso
                                (not al_pairp(al_car(Rest))) andalso
                                (al_car(Rest) =:= 0)) of
                                true -> M0 = xa_be_wasm_peep_i64z(al_cdr(Rest), Acc),
                                case (not (M0 =:= nil orelse M0 =:= [])) of
                                    true -> M0;
                                    false -> xa_be_wasm_peep_i64_const(Rest, Acc)
                                end;
                                false -> case ((Op =:= 66) andalso
                                    (is_list(Rest) andalso Rest =/= []) andalso
                                    (not al_pairp(al_car(Rest))) andalso
                                    (al_car(Rest) =:= 127)) of
                                    true -> M0_1 = xa_be_wasm_peep_and_id(131, nil, al_cdr(Rest), Acc),
                                    case (not (M0_1 =:= nil orelse M0_1 =:= [])) of
                                        true -> M0_1;
                                        false -> xa_be_wasm_peep_i64_const(Rest, Acc)
                                    end;
                                    false -> case (Op =:= 66) of
                                        true -> M0_2 = xa_be_wasm_peep_i64and_ne0(Rest, Acc),
                                        case (not (M0_2 =:= nil orelse M0_2 =:= [])) of
                                            true -> [al_car(M0_2), nil, al_cdr(M0_2)];
                                            false -> xa_be_wasm_peep_i64_const(Rest, Acc)
                                        end;
                                        false -> case (Op =:= 167) of
                                            true -> xa_be_wasm_peep_wrap_ext(Rest, Acc);
                                            false -> case ((Op =:= 172) orelse (Op =:= 173)) of
                                                true -> M0_3 = xa_be_wasm_peep_ext_z(Rest, Acc),
                                                case (not (M0_3 =:= nil orelse M0_3 =:= [])) of
                                                    true -> [al_car(M0_3), al_car(al_cdr(M0_3)), al_cdr(al_cdr(M0_3))];
                                                    false ->
                                                        M1 = xa_be_wasm_peep_ext_dup(Op, Rest, Acc),
                                                        case (not (M1 =:= nil orelse M1 =:= [])) of
                                                            true -> M1;
                                                            false -> xa_be_wasm_peep_narrow_unscale(Rest, al_cons(Op, Acc))
                                                        end
                                                end;
                                                false -> case ((Op >= 48) andalso (Op =< 53)) of
                                                    true -> xa_be_wasm_peep_narrow_load(Op, Rest, Acc);
                                                    false -> case ((Op >= 194) andalso (Op =< 196)) of
                                                        true -> xa_be_wasm_peep_ext_dup(Op, Rest, Acc);
                                                        false -> case ((Op =:= 91) orelse (Op =:= 92) orelse (Op =:= 97) orelse (Op =:= 98)) of
                                                            true -> xa_be_wasm_peep_feq_eqz(Op, Rest, Acc);
                                                            false -> case (Op =:= 4) of
                                                                true -> xa_be_wasm_peep_if_br(Rest, PrevOp, Acc);
                                                                false -> case (Op =:= 13) of
                                                                    true -> M0_4 = xa_be_wasm_peep_brif0_br(Rest, Cstk, PrevOp, Acc),
                                                                    case (M0_4 =:= nil orelse M0_4 =:= []) of
                                                                        true -> nil;
                                                                        false -> [al_car(M0_4), nil, al_cdr(M0_4)]
                                                                    end;
                                                                    false -> case (Op =:= 69) of
                                                                        true -> M0_5 = case al_truthy(xa_be_wasm_peep_bool_p(PrevOp)) of
                                                                            true -> xa_be_wasm_peep_eqz_bool(Rest, Acc);
                                                                            false -> nil
                                                                        end,
                                                                        case (not (M0_5 =:= nil orelse M0_5 =:= [])) of
                                                                            true -> M0_5;
                                                                            false ->
                                                                                M1_1 = xa_be_wasm_peep_eqz2(Rest, Acc),
                                                                                case (not (M1_1 =:= nil orelse M1_1 =:= [])) of
                                                                                    true -> M1_1;
                                                                                    false -> xa_be_wasm_peep_eqz_if(Rest, Acc)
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
                            end
                        end
                    end,
                    case (not (M =:= nil orelse M =:= [])) of
                        true -> xa_be_wasm_peep_bytes(al_nth(0, M), al_nth(1, M), Cstk, al_nth(2, M));
                        false -> case al_truthy(xa_be_wasm_peep_pure_push_p(Op)) of
                            true -> After = al_car(xa_obj_wasm_pp_copy_imm(Op, Rest, nil)),
                            Sk = xa_obj_wasm_pp_skip_dbg(After, Acc),
                            R = al_car(Sk),
                            Pd = case ((is_list(R) andalso R =/= []) andalso (not al_pairp(al_car(R))) andalso (al_car(R) =:= 26)) of
                                true -> al_cons(al_cdr(R), al_cdr(Sk));
                                false -> xa_be_wasm_peep_push_drop(After, Acc)
                            end,
                            case (not (Pd =:= nil orelse Pd =:= [])) of
                                true -> xa_be_wasm_peep_bytes(al_car(Pd), nil, Cstk, al_cdr(Pd));
                                false ->
                                    Cp = xa_obj_wasm_pp_copy_imm(Op, Rest, al_cons(Op, Acc)),
                                    xa_be_wasm_peep_bytes(al_car(Cp), nil, Cstk, al_cdr(Cp))
                            end;
                            false -> Cp_1 = xa_obj_wasm_pp_copy_imm(Op, Rest, al_cons(Op, Acc)),
                            Cstk2 = case (Op =:= 2) of
                                true -> al_cons(case ((is_list(Rest) andalso Rest =/= []) andalso
    (not al_pairp(al_car(Rest))) andalso
    (al_car(Rest) =:= 64)) of
    true -> 0;
    false -> 2
end, Cstk);
                                false -> case (Op =:= 3) of
                                    true -> al_cons(1, Cstk);
                                    false -> case ((Op =:= 4) orelse (Op =:= 6)) of
                                        true -> al_cons(2, Cstk);
                                        false -> case ((Op =:= 11) orelse (Op =:= 24)) of
                                            true -> case (is_list(Cstk) andalso Cstk =/= []) of
                                                true -> al_cdr(Cstk);
                                                false -> nil
                                            end;
                                            false -> Cstk
                                        end
                                    end
                                end
                            end,
                            xa_be_wasm_peep_bytes(al_car(Cp_1), xa_be_wasm_peep_next_prev(Op), Cstk2, al_cdr(Cp_1))
                        end
                    end
                end
            end
        end
    end.

%% Run sound post-lowering bytecode peepholes, common-suffix hoisting, and dead-void-block stripping on a resolved Wasm body.
xa_be_wasm_peep_opt(Body, Np) ->
    B0 = xa_be_wasm_peep_copy_fwd(Body, Np),
    Cnt = xa_be_wasm_peep_count(B0, #{}, #{}, #{}),
    B1 = xa_be_wasm_hoist_blk_suf(xa_be_wasm_peep_dead_rw(B0, Np, al_nth(0, Cnt), al_nth(1, Cnt), al_nth(2, Cnt), nil)),
    B2 = xa_be_wasm_peep_bytes(B1, nil, nil, nil),
    xa_be_wasm_peep_dead_blocks(B2).

%% Map local index `idx + k` -> valtype from declared local type list `locals`.
% local
xa_be_wasm_clr_lvt_map(Locals, Idx, M) ->
    case (Locals =:= nil orelse Locals =:= []) of
        true -> M;
        false -> xa_be_wasm_clr_lvt_map(al_cdr(Locals), al_wrap((Idx + 1)), al_put(M, Idx, al_car(Locals)))
    end.

%% Intersect keys `ks` of definite-assignment map `m1` against `m2` into `acc`.
% local
xa_be_wasm_clr_inter_loop(Ks, M1, M2, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            xa_be_wasm_clr_inter_loop(
                al_cdr(Ks),
                M1,
                M2,
                case al_null(maps:get(K, M2, nil)) of
                    true -> Acc;
                    false -> al_put(Acc, K, true)
                end
            )
    end.

%% Lattice meet of two definite-assignment sets (`'top` = unreachable/identity, else map `v -> t`).
% local
xa_be_wasm_clr_inter(M1, M2) ->
    case (M1 =:= top) of
        true -> M2;
        false -> case (M2 =:= top) of
            true -> M1;
            false -> case (M1 =:= M2) of
                true -> M1;
                false -> case ((al_len(M1) =:= 0) orelse (al_len(M2) =:= 0)) of
                    true -> #{};
                    false -> case (al_len(M1) =< al_len(M2)) of
                        true -> xa_be_wasm_clr_inter_loop(maps:keys(M1), M1, M2, #{});
                        false -> xa_be_wasm_clr_inter_loop(maps:keys(M2), M2, M1, #{})
                    end
                end
            end
        end
    end.

%% Record a reachable branch targeting depth `d` on control stack `stk`, intersecting `cdef` into non-loop `exit-def`.
% local
xa_be_wasm_clr_br_loop(Stk, D, Cdef, Prev) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse al_null(al_cdr(Stk))) of
        true -> xa_rev_prepend(Prev, Stk);
        false -> case (D =:= 0) of
            true -> Fr = al_car(Stk),
            case (al_nth(0, Fr) =:= 1) of
                true -> xa_rev_prepend(Prev, Stk);
                false ->
                    Fr2 = [
                        al_nth(0, Fr),
                        al_nth(1, Fr),
                        al_nth(2, Fr),
                        al_nth(3, Fr),
                        al_nth(4, Fr),
                        xa_be_wasm_clr_inter(al_nth(5, Fr), Cdef),
                        al_nth(6, Fr)
                    ],
                    xa_rev_prepend(Prev, al_cons(Fr2, al_cdr(Stk)))
            end;
            false -> xa_be_wasm_clr_br_loop(al_cdr(Stk), al_wrap((D - 1)), Cdef, al_cons(al_car(Stk), Prev))
        end
    end.

%% Record a branch targeting depth `d` if current point is reachable (`not cdead`).
% local
xa_be_wasm_clr_br(Stk, D, Cdef, Cdead) ->
    case al_truthy(Cdead) of
        true -> Stk;
        false -> xa_be_wasm_clr_br_loop(Stk, D, Cdef, nil)
    end.

%% Record all `rem` ULEB target depths of `br_table` from `xs` into `stk`.
% local
xa_be_wasm_clr_br_table(Xs, Rem, Stk, Cdef, Cdead) ->
    case (Rem =< 0) of
        true -> Stk;
        false ->
            R = xa_obj_wasm_pp_uleb(Xs, 0, 1),
            xa_be_wasm_clr_br_table(
                al_cdr(R),
                al_wrap((Rem - 1)),
                xa_be_wasm_clr_br(Stk, al_car(R), Cdef, Cdead),
                Cdef,
                Cdead
            )
    end.

%% Record one `(loc op v)` access at `pos` under definite-assignment state `(cdef, cdead)`, returning `(cdef2 . linfo2)`.
% local
xa_be_wasm_clr_touch(V, Op, Pos, Cdef, Cdead, Linfo) ->
    IsR = (Op =:= 32),
    IsW = ((Op =:= 33) orelse (Op =:= 34)),
    BadR = case al_truthy(IsR) of
        true ->
            ((not al_truthy(Cdead)) andalso al_null(maps:get(V, Cdef, nil)));
        false -> nil
    end,
    Prev = maps:get(V, Linfo, nil),
    Li2 = case (Prev =:= nil orelse Prev =:= []) of
        true -> al_put(Linfo, V, [Pos, Pos, BadR]);
        false ->
            al_put(Linfo, V, [
    al_nth(0, Prev),
    Pos,
    case al_nth(2, Prev) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> BadR end
])
    end,
    Cd2 = case (al_truthy(IsW) andalso (not al_truthy(Cdead))) of
        true -> al_put(Cdef, V, true);
        false -> Cdef
    end,
    al_cons(Cd2, Li2).

%% Handle `else` (5), `catch` (7), or `catch_all` (25): save prior arm fallthrough into `alt-def` and restore entry state.
% local
xa_be_wasm_clr_alt(Stk, Cdef, Cdead) ->
    case al_null(al_cdr(Stk)) of
        true -> [Stk, Cdef, Cdead];
        false ->
            Top = al_car(Stk),
            Fdef = case al_truthy(Cdead) of
                true -> top;
                false -> Cdef
            end,
            Top2 = [
                al_nth(0, Top),
                al_nth(1, Top),
                al_nth(2, Top),
                al_nth(3, Top),
                xa_be_wasm_clr_inter(al_nth(4, Top), Fdef),
                al_nth(5, Top),
                true
            ],
            [al_cons(Top2, al_cdr(Stk)), al_nth(2, Top), al_nth(3, Top)]
    end.

%% Handle `end` (11) or `delegate` (24): merge all paths exiting the closing structured frame and record loop spans.
% local
xa_be_wasm_clr_end(Stk, Pos, Cdef, Cdead, Loops) ->
    case al_null(al_cdr(Stk)) of
        true -> [Stk, Cdef, Cdead, Loops];
        false ->
            Top = al_car(Stk),
            Kind = al_nth(0, Top),
            Fdef = case al_truthy(Cdead) of
                true -> top;
                false -> Cdef
            end,
            Loops2 = case (Kind =:= 1) of
                true -> al_cons(al_cons(al_nth(1, Top), Pos), Loops);
                false -> Loops
            end,
            Merged = case (Kind =:= 2) of
                true -> Td = case al_truthy(al_nth(6, Top)) of
                    true -> al_nth(4, Top);
                    false -> Fdef
                end,
                Ed = case al_truthy(al_nth(6, Top)) of
                    true -> Fdef;
                    false -> case al_truthy(al_nth(3, Top)) of
                        true -> top;
                        false -> al_nth(2, Top)
                    end
                end,
                xa_be_wasm_clr_inter(xa_be_wasm_clr_inter(Td, Ed), al_nth(5, Top));
                false -> case (Kind =:= 3) of
                    true -> xa_be_wasm_clr_inter(xa_be_wasm_clr_inter(al_nth(4, Top), Fdef), al_nth(5, Top));
                    false -> case (Kind =:= 1) of
                        true -> Fdef;
                        false -> xa_be_wasm_clr_inter(Fdef, al_nth(5, Top))
                    end
                end
            end,
            Ndead = (Merged =:= top),
            Ndef = case al_truthy(Ndead) of
                true -> #{};
                false -> Merged
            end,
            [al_cdr(Stk), Ndef, Ndead, Loops2]
    end.

%% Scan forward post-`pp-body-rw` stream for exact structured-CFG definite-assignment liveness and loop spans.
% local
xa_be_wasm_clr_scan(Xs, Np, Pos, Stk, Cdef, Cdead, Loops, Linfo) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(Loops, Linfo);
        false ->
            X = al_car(Xs),
            case (is_list(X) andalso X =/= []) of
                true -> case (al_car(X) =:= dbg) of
                    true -> xa_be_wasm_clr_scan(al_cdr(Xs), Np, Pos, Stk, Cdef, Cdead, Loops, Linfo);
                    false -> case (al_car(X) =:= loc) of
                        true -> V = al_nth(2, X),
                        case (V >= Np) of
                            true ->
                                Tr = xa_be_wasm_clr_touch(V, al_nth(1, X), Pos, Cdef, Cdead, Linfo),
                                xa_be_wasm_clr_scan(al_cdr(Xs), Np, al_wrap((Pos + 1)), Stk, al_car(Tr), Cdead, Loops, al_cdr(Tr));
                            false -> xa_be_wasm_clr_scan(al_cdr(Xs), Np, al_wrap((Pos + 1)), Stk, Cdef, Cdead, Loops, Linfo)
                        end;
                        false -> xa_be_wasm_clr_scan(al_cdr(Xs), Np, al_wrap((Pos + 1)), Stk, Cdef, Cdead, Loops, Linfo)
                    end
                end;
                false -> Rest = al_car(xa_obj_wasm_pp_copy_imm(X, al_cdr(Xs), nil)),
                case ((X =:= 2) orelse (X =:= 3) orelse (X =:= 4) orelse (X =:= 6)) of
                    true -> Kind = case (X =:= 3) of
                        true -> 1;
                        false -> case (X =:= 4) of
                            true -> 2;
                            false -> case (X =:= 6) of
                                true -> 3;
                                false -> 0
                            end
                        end
                    end,
                    Sp = case (X =:= 3) of
                        true -> Pos;
                        false -> -1
                    end,
                    xa_be_wasm_clr_scan(
                        Rest,
                        Np,
                        al_wrap((Pos + 1)),
                        al_cons([Kind, Sp, Cdef, Cdead, top, top, nil], Stk),
                        Cdef,
                        Cdead,
                        Loops,
                        Linfo
                    );
                    false -> case ((X =:= 5) orelse (X =:= 7) orelse (X =:= 25)) of
                        true -> Ar = xa_be_wasm_clr_alt(Stk, Cdef, Cdead),
                        xa_be_wasm_clr_scan(
                            Rest,
                            Np,
                            al_wrap((Pos + 1)),
                            al_nth(0, Ar),
                            al_nth(1, Ar),
                            al_nth(2, Ar),
                            Loops,
                            Linfo
                        );
                        false -> case ((X =:= 11) orelse (X =:= 24)) of
                            true -> Er = xa_be_wasm_clr_end(Stk, Pos, Cdef, Cdead, Loops),
                            xa_be_wasm_clr_scan(
                                Rest,
                                Np,
                                al_wrap((Pos + 1)),
                                al_nth(0, Er),
                                al_nth(1, Er),
                                al_nth(2, Er),
                                al_nth(3, Er),
                                Linfo
                            );
                            false -> case (X =:= 12) of
                                true -> D = al_car(xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1)),
                                xa_be_wasm_clr_scan(
                                    Rest,
                                    Np,
                                    al_wrap((Pos + 1)),
                                    xa_be_wasm_clr_br(Stk, D, Cdef, Cdead),
                                    #{},
                                    true,
                                    Loops,
                                    Linfo
                                );
                                false -> case (X =:= 13) of
                                    true -> D_1 = al_car(xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1)),
                                    xa_be_wasm_clr_scan(
                                        Rest,
                                        Np,
                                        al_wrap((Pos + 1)),
                                        xa_be_wasm_clr_br(Stk, D_1, Cdef, Cdead),
                                        Cdef,
                                        Cdead,
                                        Loops,
                                        Linfo
                                    );
                                    false -> case (X =:= 14) of
                                        true -> Rn = xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1),
                                        Stk2 = xa_be_wasm_clr_br_table(al_cdr(Rn), al_wrap((al_car(Rn) + 1)), Stk, Cdef, Cdead),
                                        xa_be_wasm_clr_scan(Rest, Np, al_wrap((Pos + 1)), Stk2, #{}, true, Loops, Linfo);
                                        false -> case ((X =:= 0) orelse (X =:= 8) orelse (X =:= 9) orelse (X =:= 15)) of
                                            true -> xa_be_wasm_clr_scan(Rest, Np, al_wrap((Pos + 1)), Stk, #{}, true, Loops, Linfo);
                                            false -> xa_be_wasm_clr_scan(Rest, Np, al_wrap((Pos + 1)), Stk, Cdef, Cdead, Loops, Linfo)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Extend interval end `e` past every loop `(ls . le)` that the live range enters from before `ls`.
% local
xa_be_wasm_clr_ext_loops(Loops, S, E) ->
    case (Loops =:= nil orelse Loops =:= []) of
        true -> E;
        false ->
            Lp = al_car(Loops),
            Ls = al_car(Lp),
            Le = al_cdr(Lp),
            E2 = case ((S < Ls) andalso (E >= Ls) andalso (Le > E)) of
                true -> Le;
                false -> E
            end,
            xa_be_wasm_clr_ext_loops(al_cdr(Loops), S, E2)
    end.

%% Group exact definite-assignment `(sort-key . (s v e))` live intervals by valtype.
% local
xa_be_wasm_clr_group_ivs(Ks, Linfo, Loops, Lvt, ByVt) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> ByVt;
        false ->
            V = al_car(Ks),
            Info = maps:get(V, Linfo, nil),
            Vt = maps:get(V, Lvt, nil),
            case (Vt =:= nil orelse Vt =:= []) of
                true -> xa_be_wasm_clr_group_ivs(al_cdr(Ks), Linfo, Loops, Lvt, ByVt);
                false ->
                    S = case al_truthy(al_nth(2, Info)) of
                        true -> -1;
                        false -> al_nth(0, Info)
                    end,
                    E = xa_be_wasm_clr_ext_loops(Loops, S, al_nth(1, Info)),
                    Key = al_wrap((al_wrap((al_wrap((S + 1)) * 1048576)) + V)),
                    Cur = maps:get(Vt, ByVt, nil),
                    xa_be_wasm_clr_group_ivs(
                        al_cdr(Ks),
                        Linfo,
                        Loops,
                        Lvt,
                        al_put(ByVt, Vt, al_cons([Key | [S, V, E]], Cur))
                    )
            end
    end.

%% Find first color bucket with `end < s` to reuse, or open a new bucket for `v`. Returns `(color . new-buckets)`.
% local
xa_be_wasm_clr_alloc_one(S, V, E, Buckets, Prev) ->
    case (Buckets =:= nil orelse Buckets =:= []) of
        true -> al_cons(V, xa_rev_prepend(Prev, [al_cons(E, V)]));
        false ->
            B = al_car(Buckets),
            case (al_car(B) < S) of
                true -> al_cons(al_cdr(B), xa_rev_prepend(Prev, al_cons(al_cons(E, al_cdr(B)), al_cdr(Buckets))));
                false -> xa_be_wasm_clr_alloc_one(S, V, E, al_cdr(Buckets), al_cons(B, Prev))
            end
    end.

%% Greedy linear-scan local coloring for one valtype's start-sorted interval list.
% local
xa_be_wasm_clr_assign_vt(Ivs, Buckets, Cmap, Changed) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> al_cons(Cmap, Changed);
        false ->
            Iv = al_cdr(al_car(Ivs)),
            S = al_nth(0, Iv),
            V = al_nth(1, Iv),
            E = al_nth(2, Iv),
            Al = xa_be_wasm_clr_alloc_one(S, V, E, Buckets, nil),
            C = al_car(Al),
            xa_be_wasm_clr_assign_vt(
                al_cdr(Ivs),
                al_cdr(Al),
                al_put(Cmap, V, C),
                case Changed of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (C =:= V)) end
            )
    end.

%% Run linear-scan local coloring across all Wasm valtypes.
% local
xa_be_wasm_clr_assign_all(Vts, ByVt, Cmap, Changed) ->
    case (Vts =:= nil orelse Vts =:= []) of
        true -> al_cons(Cmap, Changed);
        false ->
            Ivs = maps:get(al_car(Vts), ByVt, nil),
            case ((Ivs =:= nil orelse Ivs =:= []) orelse al_null(al_cdr(Ivs))) of
                true -> xa_be_wasm_clr_assign_all(al_cdr(Vts), ByVt, Cmap, Changed);
                false ->
                    R = xa_be_wasm_clr_assign_vt(xa_air_ra_sort_car(Ivs), nil, Cmap, Changed),
                    xa_be_wasm_clr_assign_all(al_cdr(Vts), ByVt, al_car(R), al_cdr(R))
            end
    end.

%% Rewrite `(loc op v)` placeholders in `rev` through color map `cmap`, keeping parameter indices unchanged.
% local
xa_be_wasm_clr_rewrite(Rev, Np, Cmap, Acc) ->
    case (Rev =:= nil orelse Rev =:= []) of
        true -> lists:reverse(Acc);
        false ->
            X = al_car(Rev),
            case ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= loc) andalso (al_nth(2, X) >= Np)) of
                true ->
                    C = maps:get(al_nth(2, X), Cmap, nil),
                    xa_be_wasm_clr_rewrite(
                        al_cdr(Rev),
                        Np,
                        Cmap,
                        al_cons(case (C =:= nil orelse C =:= []) of
                            true -> X;
                            false -> [loc, al_nth(1, X), C]
                        end, Acc)
                    );
                false -> xa_be_wasm_clr_rewrite(al_cdr(Rev), Np, Cmap, al_cons(X, Acc))
            end
    end.

%% Color non-interfering same-type Wasm locals with copy-affinity coalescing and dead-param reuse: `(crev . cmap)`.
% local
xa_be_wasm_color_locals_map(BodyRev, Np, Pvts, Locals) ->
    case ((Locals =:= nil orelse Locals =:= []) orelse
        (al_null(al_cdr(Locals)) andalso (Pvts =:= nil orelse Pvts =:= []))) of
        true -> [BodyRev];
        false ->
            Lvt = xa_be_wasm_clr_lvt_map(Locals, Np, #{}),
            Sc = xa_be_wasm_clr_scan(
                lists:reverse(BodyRev),
                Np,
                0,
                [[0, -1, #{}, nil, top, top, nil]],
                #{},
                nil,
                nil,
                #{}
            ),
            Linfo = al_cdr(Sc),
            case ((al_len(Linfo) =:= 0) orelse ((al_len(Linfo) =< 1) andalso (Pvts =:= nil orelse Pvts =:= []))) of
                true -> [BodyRev];
                false ->
                    Pa = xa_be_wasm_clr_scan_aff(lists:reverse(BodyRev), Np, 0, -1, #{}, #{}),
                    ByVt = xa_be_wasm_clr_group_ivs(maps:keys(Linfo), Linfo, al_car(Sc), Lvt, #{}),
                    Asgn = xa_be_wasm_clr_assign_aff(
                        [127, 126, 125, 124, 123],
                        ByVt,
                        Pvts,
                        al_car(Pa),
                        al_cdr(Pa),
                        al_car(Sc),
                        Np,
                        #{},
                        nil
                    ),
                    case (not al_truthy(al_cdr(Asgn))) of
                        true -> [BodyRev];
                        false -> al_cons(xa_be_wasm_clr_rewrite(BodyRev, Np, al_car(Asgn), nil), al_car(Asgn))
                    end
            end
    end.

%% Color non-interfering same-type Wasm locals in post-`pp-body-rw` reversed body `body-rev`.
xa_be_wasm_color_locals(BodyRev, Np, Locals) ->
    al_car(xa_be_wasm_color_locals_map(BodyRev, Np, nil, Locals)).

%% Compose coloring map `cmap` (`old -> colored`) into relocal map `lmap` (`colored -> final`) for `-g` local lookup.
% local
xa_be_wasm_clr_compose_lmap(Ks, Cmap, Lmap, Np) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Lmap;
        false ->
            K = al_car(Ks),
            C = maps:get(K, Cmap, nil),
            F = case (C =:= nil orelse C =:= []) of
                true -> nil;
                false -> case (C < Np) of
                    true -> C;
                    false -> maps:get(C, Lmap, nil)
                end
            end,
            xa_be_wasm_clr_compose_lmap(
                al_cdr(Ks),
                Cmap,
                case (F =:= nil orelse F =:= []) of
                    true -> Lmap;
                    false -> al_put(Lmap, K, F)
                end,
                Np
            )
    end.

%% Finish one live function record through resolve, peepholes, stub-folding, `pp-body-rw`, coloring, and relocal.
% local
xa_be_wasm_finish_one(R, Tidx, Amap, Thunks, TrapFn, StubM) ->
    Np = xa_obj_wasm_len(al_nth(1, R)),
    Res0 = xa_be_wasm_peep_opt(xa_be_wasm_resolve_body(al_nth(4, R), Amap, Thunks, nil), Np),
    Fnm = al_nth(0, R),
    Res1 = case (is_list(Fnm) andalso al_truthy(string_eq_at(Fnm, 0, "__wasm_"))) of
        true -> Res0;
        false ->
            xa_be_wasm_peep_stub_loads(
                Res0,
                StubM,
                (not (is_list(Fnm) andalso al_truthy(string_eq_at(Fnm, 0, "rt_"))))
            )
    end,
    Rw = xa_obj_wasm_pp_body_rw(Res1, Np, al_nth(3, R), al_nth(2, R), TrapFn),
    Cp = xa_be_wasm_color_locals_map(al_car(Rw), Np, al_nth(1, R), al_nth(3, R)),
    Crev = xa_be_wasm_pcp_ext(xa_be_wasm_post_color_peep(al_car(Cp)), Np, StubM),
    Cmap = al_cdr(Cp),
    Lr = xa_be_wasm_relocal_freq(Crev, Np, al_nth(3, R)),
    Nspec = case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(R)))))) of
        true -> al_nth(5, R);
        false -> nil
    end,
    Crev2 = case (Nspec =:= nil orelse Nspec =:= []) of
        true -> Crev;
        false -> xa_be_wasm_patch_nat(Crev, Np, xa_obj_wasm_len(al_car(Lr)), Nspec)
    end,
    Lmap = case is_map(Cmap) of
        true -> xa_be_wasm_clr_compose_lmap(maps:keys(Cmap), Cmap, al_cdr(Lr), Np);
        false -> al_cdr(Lr)
    end,
    [Tidx, al_car(Lr), Crev2, al_cdr(Rw), Lmap].

%% Pre-intern function types sequentially and tag live records as `(weight . (pos tidx rec))` for LPT finishing.
% local
xa_be_wasm_finish_prep(Recs, Idx, ThunkBase, LiveSeen, Mc, Pos, Witems, LiveCnt, Names) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> [Mc, lists:reverse(Names), lists:reverse(Witems), LiveCnt, Pos];
        false ->
            R = al_car(Recs),
            case ((Idx < ThunkBase) andalso al_null(maps:get(Idx, LiveSeen, nil))) of
                true ->
                    xa_be_wasm_finish_prep(
                        al_cdr(Recs),
                        al_wrap((Idx + 1)),
                        ThunkBase,
                        LiveSeen,
                        Mc,
                        al_wrap((Pos + 1)),
                        Witems,
                        LiveCnt,
                        al_cons(al_nth(0, R), Names)
                    );
                false ->
                    Tr = xa_be_wasm_type_idx(al_nth(1, R), al_nth(2, R), Mc),
                    W = al_wrap((1 + xa_list_len(al_nth(4, R)))),
                    xa_be_wasm_finish_prep(
                        al_cdr(Recs),
                        al_wrap((Idx + 1)),
                        ThunkBase,
                        LiveSeen,
                        al_cdr(Tr),
                        al_wrap((Pos + 1)),
                        al_cons([W | [Pos, al_car(Tr), R]], Witems),
                        al_wrap((LiveCnt + 1)),
                        al_cons(al_nth(0, R), Names)
                    )
            end
    end.

%% Worker inner loop finishing one LPT bucket of `(pos tidx rec)` items.
% local
xa_be_wasm_finish_loop(Items, Amap, Thunks, TrapFn, StubM, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Items),
            xa_be_wasm_finish_loop(
                al_cdr(Items),
                Amap,
                Thunks,
                TrapFn,
                StubM,
                al_cons(al_cons(al_nth(0, It), xa_be_wasm_finish_one(al_nth(2, It), al_nth(1, It), Amap, Thunks, TrapFn, StubM)), Acc)
            )
    end.

%% `pmap-vec` worker finishing one LPT chunk of live Wasm functions.
xa_be_wasm_finish_chunk(Task) ->
    Sh = al_cdr(Task),
    xa_be_wasm_finish_loop(
        al_car(Task),
        al_nth(0, Sh),
        al_nth(1, Sh),
        al_nth(2, Sh),
        al_nth(3, Sh),
        nil
    ).

%% Reassemble finished live records and empty stubs for dead records in exact `0..total-1` order.
% local
xa_be_wasm_finish_assemble(Pos, Total, LivePairs, Acc) ->
    case (Pos >= Total) of
        true -> lists:reverse(Acc);
        false -> case ((is_list(LivePairs) andalso LivePairs =/= []) andalso (al_car(al_car(LivePairs)) =:= Pos)) of
            true -> xa_be_wasm_finish_assemble(
                al_wrap((Pos + 1)),
                Total,
                al_cdr(LivePairs),
                al_cons(al_cdr(al_car(LivePairs)), Acc)
            );
            false -> xa_be_wasm_finish_assemble(
                al_wrap((Pos + 1)),
                Total,
                LivePairs,
                al_cons([0, nil, nil, nil, nil], Acc)
            )
        end
    end.

%% Finish live Wasm records in parallel LPT waves (or sequentially when small / `ALIEN_PAR_WORKERS=1`).
xa_be_wasm_finish_funcs_live_par(Recs, Idx, ThunkBase, LiveSeen, Amap, Mc) ->
    StubM = xa_be_wasm_stub_peep_map(Mc),
    Seen2 = xa_be_wasm_stub_peep_live(StubM, LiveSeen),
    Prep = xa_be_wasm_finish_prep(Recs, Idx, ThunkBase, Seen2, Mc, 0, nil, 0, nil),
    Mc2 = al_nth(0, Prep),
    Names = al_nth(1, Prep),
    Witems = al_nth(2, Prep),
    LiveCnt = al_nth(3, Prep),
    Total = al_nth(4, Prep),
    Thunks = maps:get("thunks", Mc2, nil),
    TrapFn = xa_be_wasm_fidx("rt_wasm_oob_trap", Mc2),
    Nw = xa_be_wasm_choose_workers(LiveCnt, Mc2),
    LivePairs = case ((LiveCnt < 16) orelse (Nw =< 1)) of
        true -> xa_be_wasm_finish_loop(xa_be_wasm_strip_weights(Witems, nil), Amap, Thunks, TrapFn, StubM, nil);
        false ->
            Buckets = xa_air_opt_par_lpt_buckets(Witems, Nw),
            Tasks = xa_air_opt_par_mk_tasks(Buckets, [Amap, Thunks, TrapFn, StubM], nil),
            ResVec = pmap_vec(fun xa_be_wasm_finish_chunk/1, Tasks),
            xa_air_opt_par_merge_runs_idx(xa_be_wasm_par_collect_runs(ResVec, 0, al_len(ResVec), nil))
    end,
    [xa_be_wasm_finish_assemble(0, Total, LivePairs, nil), Mc2, Names].

%% Strip `(weight . item)` wrappers from `witems` while preserving sequential order.
% local
xa_be_wasm_strip_weights(Witems, Acc) ->
    case (Witems =:= nil orelse Witems =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_wasm_strip_weights(al_cdr(Witems), al_cons(al_cdr(al_car(Witems)), Acc))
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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

