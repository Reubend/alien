% [Alien pure view (erlang) | 150 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xav_a64_csp_recognize/4, xav_a64_csp_check_ev/4, xav_a64_csp_check/4, xav_t2_phi_base_p/1, xav_t2_phi_has_p/2, xav_t2_phi_meet/2, xav_t2_val_key_p/1, xav_t2_phi_can_mint_p/3, xav_t2_drop_tok_sub/3, xav_t2_drop_hclean/1, xav_t2_us_meet/2, xav_t2_air_us_fix/3, xav_t2_us_key_p/1, xav_t2_tmap_meet_us2/4, xav_t2_air_pc_fix/6]).

%% Leader flags of v[i, n): index 0, every label and every instruction after a branch, return or trap.
% local
% -spec xav_a64_csp_leaders(list(), integer(), integer(), boolean(), list()) -> list().
xav_a64_csp_leaders(V, I, N, PrevBr, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Ld = case (I =:= 0) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case PrevBr of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            (al_car(al_at(V, I)) =:= lbl)
                    end
            end,
            xav_a64_csp_leaders(
                V,
                al_wrap((I + 1)),
                N,
                xav_a64_csp_br_p(al_at(V, I)),
                case al_truthy(Ld) of
                    true -> al_cons(I, Acc);
                    false -> Acc
                end
            )
    end.

%% Machine CFG of `v`: `(vec starts ends block-of-index succs preds refs)` over the basic blocks starting at the leaders
%% (successors: fallthrough, local branch targets, and for `br` the arm labels of its jump table among the entry's
%% manifests `jl`, xav-a64-csp-br-table); `refs` is the set of every atom an instruction operand or a jump table names
%% (the labels a block without predecessors may still be entered through).
% local
% -spec xav_a64_csp_cfg(list(), any()) -> list().
xav_a64_csp_cfg(V, Jl) ->
    N = al_len(V),
    Sv = al_apply(vec, xav_a64_csp_leaders(V, 0, N, nil, nil)),
    Nb = al_len(Sv),
    Ev = al_apply(vec, xav_a64_csp_ends(Sv, 1, Nb, N, nil)),
    Bo = xav_a64_csp_range_vec(xav_a64_csp_blk_ranges(Sv, Ev, al_wrap((Nb - 1)), nil), N),
    Lm = xav_a64_csp_lbl_map(V, 0, N, #{}),
    Su = al_apply(vec, xav_a64_csp_succ_list(V, Sv, Ev, Bo, Lm, Jl, 0, Nb, nil)),
    al_vec([
        Sv,
        Ev,
        Bo,
        Su,
        al_apply(vec, xav_a64_csp_map_list(xav_a64_csp_preds(Su, 0, Nb, #{}), al_wrap((Nb - 1)), nil, nil)),
        xav_a64_csp_atoms(Jl, xav_a64_csp_op_atoms(V, 0, N, #{}))
    ]).

%% `m` with every atom of the operands of the non-label instructions of v[i, n).
% local
% -spec xav_a64_csp_op_atoms(list(), integer(), integer(), map()) -> map().
xav_a64_csp_op_atoms(V, I, N, M) ->
    case (I >= N) of
        true -> M;
        false -> case (al_car(al_at(V, I)) =:= lbl) of
            true -> xav_a64_csp_op_atoms(V, al_wrap((I + 1)), N, M);
            false -> xav_a64_csp_op_atoms(V, al_wrap((I + 1)), N, xav_a64_csp_atoms(al_cdr(al_at(V, I)), M))
        end
    end.

%% `m` with every string and fixnum atom of the tree `x`.
% local
% -spec xav_a64_csp_atoms(any(), map()) -> map().
xav_a64_csp_atoms(X, M) ->
    case (is_list(X) orelse al_truthy(fixnump(X))) of
        true -> al_put(M, X, true);
        false -> case (is_list(X) andalso X =/= []) of
            true -> xav_a64_csp_atoms(al_cdr(X), xav_a64_csp_atoms(al_car(X), M));
            false -> M
        end
    end.

%% Block end indices (exclusive): the next leader, `n` for the last block.
% local
% -spec xav_a64_csp_ends(list(), integer(), integer(), integer(), list()) -> list().
xav_a64_csp_ends(Sv, I, Nb, N, Acc) ->
    case (I > Nb) of
        true -> lists:reverse(Acc);
        false ->
            xav_a64_csp_ends(
                Sv,
                al_wrap((I + 1)),
                Nb,
                N,
                al_cons(case (I < Nb) of
                    true -> al_at(Sv, I);
                    false -> N
                end, Acc)
            )
    end.

%% Ascending `(start end bid)` ranges of the blocks 0 .. `b`, onto `acc` (for the block-of-index vector).
% local
% -spec xav_a64_csp_blk_ranges(list(), list(), integer(), list()) -> list().
xav_a64_csp_blk_ranges(Sv, Ev, B, Acc) ->
    case (B < 0) of
        true -> Acc;
        false -> xav_a64_csp_blk_ranges(Sv, Ev, al_wrap((B - 1)), al_cons([al_at(Sv, B), al_at(Ev, B), B], Acc))
    end.

%% Successor lists of blocks [b, nb).
% local
% -spec xav_a64_csp_succ_list(list(), list(), list(), list(), map(), any(), integer(), integer(), list()) -> list().
xav_a64_csp_succ_list(V, Sv, Ev, Bo, Lm, Jl, B, Nb, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Li = al_at(V, al_wrap((al_at(Ev, B) - 1))),
            Tgt = xav_a64_csp_br_tgt(Li),
            Ti = case (Tgt =:= nil orelse Tgt =:= []) of
                true -> -1;
                false -> al_map_get_or(Lm, Tgt, -1)
            end,
            S1 = case (al_truthy(xav_a64_csp_uncond_p(Li)) orelse (al_wrap((B + 1)) >= Nb)) of
                true -> nil;
                false -> [al_wrap((B + 1))]
            end,
            S2 = case (Ti >= 0) of
                true -> al_cons(al_at(Bo, Ti), S1);
                false -> S1
            end,
            S3 = case (al_car(Li) =:= br) of
                true ->
                    xav_list_fold(
                        fun(A, L) -> case maps:is_key(L, Lm) of
                                true -> al_cons(al_at(Bo, maps:get(L, Lm, nil)), A);
                                false -> A
                            end end,
                        S2,
                        xav_a64_csp_br_table(V, al_wrap((al_at(Ev, B) - 2)), al_at(Sv, B), Jl)
                    );
                false -> S2
            end,
            xav_a64_csp_succ_list(V, Sv, Ev, Bo, Lm, Jl, al_wrap((B + 1)), Nb, al_cons(S3, Acc))
    end.

%% Arm labels of the jump table a `br` dispatches through: the table named by the nearest `adr-lbl` of a jump-table
%% label in its block (v[j] back to the block start `s`), every label of every table `jl` when none is found.
% local
% -spec xav_a64_csp_br_table(list(), integer(), integer(), any()) -> list().
xav_a64_csp_br_table(V, J, S, Jl) ->
    case (J < S) of
        true -> xav_a64_csp_jt_lbls(Jl, nil);
        false -> case (al_truthy(member(al_car(al_at(V, J)), ['adr-lbl', 'adr-lbl-add'])) andalso
            is_list(xav_i2(al_at(V, J)))) of
            true -> T1 = xav_list_fold(
                fun(Acc, Tb) -> case ((Acc =:= nil orelse Acc =:= []) andalso
                        (is_list(Tb) andalso Tb =/= []) andalso
                        (al_car(Tb) =:= xav_i2(al_at(V, J)))) of
                        true -> Tb;
                        false -> Acc
                    end end,
                nil,
                case (is_list(Jl) andalso Jl =/= []) of
                    true -> Jl;
                    false -> nil
                end
            ),
            case (is_list(T1) andalso T1 =/= []) of
                true -> xav_a64_csp_jt_lbls(al_cdr(T1), nil);
                false -> xav_a64_csp_jt_lbls(Jl, nil)
            end;
            false -> xav_a64_csp_br_table(V, al_wrap((J - 1)), S, Jl)
        end
    end.

%% Predecessor lists (a `bid -> list` map) from the successor lists.
% local
% -spec xav_a64_csp_preds(list(), integer(), integer(), map()) -> map().
xav_a64_csp_preds(Su, B, Nb, Pm) ->
    case (B >= Nb) of
        true -> Pm;
        false ->
            xav_a64_csp_preds(
                Su,
                al_wrap((B + 1)),
                Nb,
                xav_list_fold(fun(P, S) -> al_put(P, S, al_cons(B, al_map_get_or(P, S, nil))) end, Pm, al_at(Su, B))
            )
    end.

%% Local labels named by the entry's jump-table manifests (any string inside them).
% local
% -spec xav_a64_csp_jt_lbls(any(), list()) -> list().
xav_a64_csp_jt_lbls(X, Acc) ->
    case is_list(X) of
        true -> al_cons(X, Acc);
        false -> case (is_list(X) andalso X =/= []) of
            true -> xav_a64_csp_jt_lbls(al_cdr(X), xav_a64_csp_jt_lbls(al_car(X), Acc));
            false -> Acc
        end
    end.

%% Rename alists, in application order, for the CFG edge ending at index `j - 1` (owner `o`) into the start of AIR block
%% `bid` (`ax` = `(vec af fparams-layout owners aliases hot-map machine-vector param-registers tc-params gc-names consts)`): the edge
%% arguments of the owner block's edge to `bid`
%% become the block's parameters when the owner is its terminator or the last of its instructions with code, through a
%% chain of codeless blocks when the owner block reaches `bid` only through them (their code fused away, so the machine
%% edge skips them). When the owner block reaches `bid` by no such path but has a single successor and the edge leaves the
%% owner's range (target owner `tw`), the edge goes to that successor (a pass may own its entry label by another block,
%% such as a shrink-wrapped loop header). From the prologue into the entry block the function parameters' entry
%% registers become the parameters.
% local
% -spec xav_a64_csp_edge_ren(list(), any(), integer(), any()) -> list().
xav_a64_csp_edge_ren(Ax, O, Bid, Tw) ->
    Af = al_at(Ax, 0),
    case ((O =:= nil orelse O =:= []) andalso (Bid =:= 0)) of
        true -> [al_at(Ax, 1)];
        false -> case (O =:= nil orelse O =:= []) of
            true -> Ch = xav_a64_csp_edge_path(Ax, 0, Bid, 4),
            case (Ch =:= none) of
                true -> nil;
                false -> Ch
            end;
            false -> case (not ((is_tuple(O) andalso element(1, O) =:= al_vec) andalso
                (not al_truthy(al_at(O, 3))) andalso
                al_truthy(begin
                    Ni = al_len(al_at(al_at(al_at(Af, 10), al_at(O, 0)), 6)),
                    case (not (al_at(O, 0) =:= Bid)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (al_at(O, 1) =:= Ni) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xav_a64_csp_empty_between_p(
                                        al_at(Ax, 4),
                                        al_at(O, 0),
                                        al_wrap((al_at(O, 1) + 1)),
                                        al_wrap((Ni + 1))
                                    )
                            end
                    end
                end))) of
                true -> nil;
                false -> Ch_1 = xav_a64_csp_edge_path(Ax, al_at(O, 0), Bid, 4),
                Es = al_at(al_at(Af, 7), al_at(O, 0)),
                One = ((Ch_1 =:= none) andalso
                    (is_list(Es) andalso Es =/= []) andalso
                    al_null(al_cdr(Es)) andalso
                    (not (Tw =:= O))),
                case (not (Ch_1 =:= none)) of
                    true -> Ch_1;
                    false -> case al_truthy(One) of
                        true -> C2 = xav_a64_csp_edge_path(Ax, al_at(O, 0), al_car(al_car(Es)), 4),
                        case (C2 =:= none) of
                            true -> nil;
                            false -> C2
                        end;
                        false -> xav_a64_csp_pred_edge_ren(Ax, al_at(O, 0), Bid)
                    end
                end
            end
        end
    end.

%% Rename alists of the AIR path from block `x` to block `bid`: the direct edge, else the shortest path through codeless
%% blocks (breadth first, each block once), or `none`.
% local
% -spec xav_a64_csp_edge_path(list(), integer(), integer(), integer()) -> any().
xav_a64_csp_edge_path(Ax, X, Bid, Fuel) ->
    xav_a64_csp_edge_paths(Ax, X, Bid).

%% True when the hot ranges of block `bid` from position `i` through its terminator hold labels and unconditional
%% branches only (`ax` slot 5: the machine vector): a block whose code a pass threaded or fused away, or whose only code
%% is the jump a threaded branch skips (no data effect lies on the skipped path).
% local
% -spec xav_a64_csp_codeless_p(list(), integer(), integer()) -> boolean().
xav_a64_csp_codeless_p(Ax, Bid, I) ->
    Ni = al_len(al_at(al_at(al_at(al_at(Ax, 0), 10), Bid), 6)),
    H = al_map_get_or(al_at(Ax, 4), xav_a64_csp_pk(Bid, I), nil),
    case (I > Ni) of
        true -> true;
        false -> case ((is_list(H) andalso H =/= []) andalso
            (not al_truthy(xav_a64_csp_lbls_only_p(al_at(Ax, 5), al_nth(0, H), al_nth(1, H))))) of
            true -> nil;
            false -> xav_a64_csp_codeless_p(Ax, Bid, al_wrap((I + 1)))
        end
    end.

%% True when v[s, e) holds labels and unconditional `b` branches only.
% local
% -spec xav_a64_csp_lbls_only_p(list(), integer(), integer()) -> boolean().
xav_a64_csp_lbls_only_p(V, S, E) ->
    case (S >= E) of
        true -> true;
        false -> case (not al_truthy(member(al_car(al_at(V, S)), [lbl, b]))) of
            true -> nil;
            false -> xav_a64_csp_lbls_only_p(V, al_wrap((S + 1)), E)
        end
    end.

%% Rename alist of the edges `es` into block `bid`: the first edge's, plus the register-specific pairs of every further
%% edge to `bid` (a two-way branch into one block with different arguments: the register holding an argument decides, or
%% a fresh word there, the branchless select of the two, `(sel . 0)`).
% local
% -spec xav_a64_csp_edges_ren(list(), list(), integer()) -> list().
xav_a64_csp_edges_ren(Ax, Es, Bid) ->
    Ps = al_at(al_at(al_at(al_at(Ax, 0), 10), Bid), 2),
    N = xav_a64_csp_edges_to(Es, Bid, 0),
    Al = al_car(xav_list_fold(
    fun(Acc, E) -> case (not (al_car(E) =:= Bid)) of
            true -> Acc;
            false -> case (not al_truthy(al_cdr(Acc))) of
                true -> al_cons(xav_a64_csp_arg_ren(al_cdr(E), Ps, al_car(Acc), Ax, (N =:= 1)), true);
                false -> al_cons(xav_a64_csp_arg_ren(al_cdr(E), Ps, al_car(Acc), Ax, nil), true)
            end
        end end,
    [nil],
    Es
)),
    case (N > 1) of
        true -> xav_a64_csp_add_sel_pairs(Al);
        false -> Al
    end.

%% Number of the edges of `es` into block `bid`, plus `k`.
% local
% -spec xav_a64_csp_edges_to(list(), integer(), integer()) -> integer().
xav_a64_csp_edges_to(Es, Bid, K) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> K;
        false -> case (al_car(al_car(Es)) =:= Bid) of
            true -> xav_a64_csp_edges_to(al_cdr(Es), Bid, al_wrap((K + 1)));
            false -> xav_a64_csp_edges_to(al_cdr(Es), Bid, K)
        end
    end.

%% Rename chain from the search root to block `u` (parents `par`), followed by the alists `tail`.
% local
% -spec xav_a64_csp_edge_chain(list(), map(), integer(), list()) -> list().
xav_a64_csp_edge_chain(Ax, Par, U, Tail) ->
    P = al_map_get_or(Par, U, [-1]),
    case (al_car(P) < 0) of
        true -> Tail;
        false ->
            xav_a64_csp_edge_chain(
                Ax,
                Par,
                al_car(P),
                al_cons(xav_a64_csp_edges_ren(Ax, al_at(al_at(al_at(Ax, 0), 7), al_car(P)), U), Tail)
            )
    end.

%% `st` renamed by each alist of `chain` in turn (xav-a64-csp-rename).
% local
% -spec xav_a64_csp_rename_chain(list(), list(), map()) -> list().
xav_a64_csp_rename_chain(St, Chain, Gcs) ->
    xav_list_fold(fun(S1, Pairs) -> xav_a64_csp_rename(S1, Pairs, Gcs) end, St, Chain).

%% `((v . arg) . (v . param))` pairs of edge arguments `as` and block parameters `ps` (variable arguments only, each
%% argument through the alias map, `ax` slot 3), as `(slot . pair)` for a parameter whose entry register the binding
%% records (`ax` slot 6, xav-a64-csp-param-locs): that register takes the parameter's name, and every other copy of the
%% argument too when the edge is the only one from its block into the target (`uniq`; of a two-way branch into one
%% block with different arguments only the register can tell which edge ran); a constant argument (`ax` slot 9) of a
%% GC-safe parameter (slot 8) also matches a register holding any GC-safe word.
% local
% -spec xav_a64_csp_arg_ren(any(), list(), list(), list(), boolean()) -> list().
xav_a64_csp_arg_ren(As, Ps, Acc, Ax, Uniq) ->
    case ((not (is_list(As) andalso As =/= [])) orelse (Ps =:= nil orelse Ps =:= [])) of
        true -> Acc;
        false ->
            xav_a64_csp_arg_ren(
                al_cdr(As),
                al_cdr(Ps),
                case is_atom(al_car(As)) of
                    true -> Al = al_at(Ax, 3),
                    Fa = xav_a64_csp_root(Al, al_str(al_car(As)), 16),
                    Tp = xav_a64_csp_root(Al, al_car(al_car(Ps)), 16),
                    Sl = al_map_get_or(al_at(Ax, 6), al_car(al_car(Ps)), -1),
                    Kw = al_map_get_or(al_at(Ax, 9), Fa, nil),
                    Acc0 = case al_truthy(fixnump(Kw)) of
                        true ->
                            al_cons(case (not (Sl =:= -1)) of
                    true -> [Sl | [al_cons(k, Kw) | al_cons(w, Tp)]];
                    false -> [al_cons(k, Kw) | al_cons(w, Tp)]
                end, Acc);
                        false -> Acc
                    end,
                    case ((not (Sl =:= -1)) andalso maps:is_key(Tp, al_at(Ax, 8))) of
                        true -> Gt = maps:get(Tp, al_at(Ax, 8), nil),
                        Ck = case (Gt =:= tag0) of
                            true -> c0;
                            false -> case (Gt =:= b1) of
                                true -> cf;
                                false -> c
                            end
                        end,
                        A1 = [[Sl | [al_cons(Ck, al_at(Ax, 8)) | al_cons(w, Tp)]] | [[Sl | [al_cons(v, Fa) | al_cons(v, Tp)]] | al_cons([Sl | [al_cons(w, Fa) | al_cons(w, Tp)]], Acc0)]],
                        case al_truthy(Uniq) of
                            true -> [[al_cons(v, Fa) | al_cons(v, Tp)] | al_cons([al_cons(w, Fa) | al_cons(w, Tp)], A1)];
                            false -> A1
                        end;
                        false -> case (not (Sl =:= -1)) of
                            true -> A1_1 = [[Sl | [al_cons(v, Fa) | al_cons(v, Tp)]] | al_cons([Sl | [al_cons(w, Fa) | al_cons(w, Tp)]], Acc0)],
                            case al_truthy(Uniq) of
                                true -> [[al_cons(v, Fa) | al_cons(v, Tp)] | al_cons([al_cons(w, Fa) | al_cons(w, Tp)], A1_1)];
                                false -> A1_1
                            end;
                            false -> [[al_cons(v, Fa) | al_cons(v, Tp)] | al_cons([al_cons(w, Fa) | al_cons(w, Tp)], Acc0)]
                        end
                    end;
                    false -> case (al_pairp(al_car(As)) andalso
                        (al_car(al_car(As)) =:= i) andalso
                        al_pairp(al_cdr(al_car(As))) andalso
                        al_truthy(fixnump(al_car(al_cdr(al_car(As)))))) of
                        true -> Al_1 = al_at(Ax, 3),
                        Pty = al_cdr(al_car(Ps)),
                        N = al_car(al_cdr(al_car(As))),
                        Kw_1 = case (Pty =:= "val") of
                            true -> S = al_wrap((N bsl 3)),
                            case ((S bsr 3) =:= N) of
                                true -> S;
                                false -> nil
                            end;
                            false -> case al_truthy(member(Pty, ["i64", "i32", "i16", "i8", "b1"])) of
                                true -> N;
                                false -> nil
                            end
                        end,
                        Tp_1 = xav_a64_csp_root(Al_1, al_car(al_car(Ps)), 16),
                        Sl_1 = al_map_get_or(al_at(Ax, 6), al_car(al_car(Ps)), -1),
                        A0 = case (al_truthy(Uniq) andalso al_truthy(fixnump(Kw_1))) of
                            true -> al_cons([al_cons(k, Kw_1) | al_cons(w, Tp_1)], Acc);
                            false -> Acc
                        end,
                        case ((not (Sl_1 =:= -1)) andalso al_truthy(fixnump(Kw_1))) of
                            true -> al_cons([Sl_1 | [al_cons(k, Kw_1) | al_cons(v, Tp_1)]], A0);
                            false -> A0
                        end;
                        false -> Acc
                    end
                end,
                Ax,
                Uniq
            )
    end.

%% Entry rename of the function parameters `fparams`: GPR-class parameters arrive in `x0..x7`, `f64`/`f32` ones in
%% `d0..d7` (0..7) and `d16..d23` (8..15, raw-f64-v2 ABI), in order (others stay unbound or on the caller stack).
% local
% -spec xav_a64_csp_param_ren(list(), integer(), integer(), list(), map()) -> list().
xav_a64_csp_param_ren(Ps, G, F, Acc, Eqv) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            Ty = al_cdr(al_car(Ps)),
            FpP = member(Ty, ["f64", "f32"]),
            VecP = (Ty =:= "vec"),
            Slot = case al_truthy(VecP) of
                true -> -1;
                false -> case al_truthy(FpP) of
                    true -> case (F < 8) of
                        true -> al_wrap((32 + F));
                        false -> case (F < 16) of
                            true -> al_wrap((40 + F));
                            false -> -1
                        end
                    end;
                    false -> case (G < 8) of
                        true -> G;
                        false -> -1
                    end
                end
            end,
            xav_a64_csp_param_ren(
                al_cdr(Ps),
                case (al_truthy(FpP) orelse al_truthy(VecP)) of
                    true -> G;
                    false -> al_wrap((G + 1))
                end,
                case (al_truthy(FpP) orelse al_truthy(VecP)) of
                    true -> al_wrap((F + 1));
                    false -> F
                end,
                case (Slot >= 0) of
                    true -> al_cons([al_cons(e, Slot) | al_cons(v, xav_a64_csp_root(Eqv, al_car(al_car(Ps)), 16))], Acc);
                    false -> Acc
                end,
                Eqv
            )
    end.

%% Thread-context and Tier-2 stack words `(key . token)` of the overflow parameters `ps`: GPR parameters past the eighth
%% travel in `[x28 + 512 + 8 eidx]` (xav-a64-csp-tc-key); `f64`/`f32` parameters past the sixteenth travel on the caller
%% stack at `[x29 + 16 + 8*(f - 16)]`.
% local
% -spec xav_a64_csp_param_tc(list(), integer(), integer(), integer(), list(), map()) -> list().
xav_a64_csp_param_tc(Ps, G, F, E, Acc, Eqv) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            Ty = al_cdr(al_car(Ps)),
            FpP = member(Ty, ["f64", "f32"]),
            VecP = (Ty =:= "vec"),
            Fpv = case FpP of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> VecP end,
            OverTc = case al_truthy(FpP) of
                true -> nil;
                false -> case al_truthy(VecP) of
                    true -> (F >= 8);
                    false -> (G >= 8)
                end
            end,
            Tk = al_cons(v, xav_a64_csp_root(Eqv, al_car(al_car(Ps)), 16)),
            Acc1 = case (al_truthy(FpP) andalso (F >= 16)) of
                true -> al_cons(al_cons(al_wrap((16 + al_wrap((8 * al_wrap((F - 16)))))), Tk), Acc);
                false -> case (al_truthy(OverTc) andalso (not al_truthy(VecP))) of
                    true -> al_cons(al_cons(xav_a64_csp_tc_key(al_wrap((512 + al_wrap((8 * E))))), Tk), Acc);
                    false -> Acc
                end
            end,
            xav_a64_csp_param_tc(
                al_cdr(Ps),
                case al_truthy(Fpv) of
                    true -> G;
                    false -> al_wrap((G + 1))
                end,
                case al_truthy(Fpv) of
                    true -> al_wrap((F + 1));
                    false -> F
                end,
                case al_truthy(OverTc) of
                    true ->
                        al_wrap((E + case al_truthy(VecP) of
                    true -> 2;
                    false -> 1
                end));
                    false -> E
                end,
                Acc1,
                Eqv
            )
    end.

%% The thread-context and caller incoming stack-argument words of frame map `fm` (a frame push or pop starts a new frame,
%% while the thread context and caller Tier-2 stack-argument window `[x29 + 16 ..)` stay).
% local
% -spec xav_a64_csp_tc_words(map()) -> map().
xav_a64_csp_tc_words(Fm) ->
    al_map_fold(fun(M, K, T1) -> case ((K >= 1000000) orelse (K >= 16)) of
        true -> al_put(M, K, T1);
        false -> M
    end end, #{}, Fm).

%% Frame-map key of the thread-context word `[x28 + off]` of the extra-argument area (offsets 512 up to 8704; a call
%% clobbers them), or -1.
% local
% -spec xav_a64_csp_tc_key(integer()) -> integer().
xav_a64_csp_tc_key(Off) ->
    case ((Off >= 512) andalso (Off < 8704) andalso ((Off band 7) =:= 0)) of
        true -> al_wrap((1000000 + Off));
        false -> -1
    end.

%% In-state of machine block `b`: the join of its predecessors' out-states (each renamed on an edge into the AIR block
%% that `b` starts or lies in, xav-a64-csp-edge-ren: a pass may place a block's entry label, such as a shrink-wrapped
%% loop header, inside its range), the entry state for block 0 (its parameter registers already holding the parameters' tokens,
%% so a prologue spill of a parameter stores its token), nil while no predecessor has a state.
% local
% -spec xav_a64_csp_in_state(integer(), list(), map(), list(), map(), list()) -> any().
xav_a64_csp_in_state(B, Cfg, Outs, Ax, Bstart, V) ->
    S = al_at(al_at(Cfg, 0), B),
    E = al_at(al_at(Cfg, 1), B),
    Ov = al_at(Ax, 2),
    Tw = al_at(Ov, S),
    Bid = case maps:is_key(S, Bstart) of
        true -> maps:get(S, Bstart, nil);
        false -> case ((E =:= al_wrap((S + 1))) andalso (al_car(al_at(V, S)) =:= lbl) andalso maps:is_key(E, Bstart)) of
            true -> maps:get(E, Bstart, nil);
            false -> case (is_tuple(Tw) andalso element(1, Tw) =:= al_vec) of
                true -> al_at(Tw, 0);
                false -> -1
            end
        end
    end,
    xav_list_fold(
        fun(Acc, P) -> O = al_map_get_or(Outs, P, nil),
            case (O =:= nil orelse O =:= []) of
                true -> Acc;
                false ->
                    O1 = xav_a64_csp_edge_refine(O, V, Cfg, P, B, Ax, Bid),
                    Ps = al_at(al_at(Cfg, 0), P),
                    Pe = al_at(al_at(Cfg, 1), P),
                    DupLbl = (maps:is_key(S, Bstart) andalso
                        (not maps:is_key(Ps, Bstart)) andalso
                        (Pe =:= S) andalso
                        (Pe =:= al_wrap((Ps + 1))) andalso
                        (al_car(al_at(V, Ps)) =:= lbl)),
                    Ch = case ((Bid >= 0) andalso (not al_truthy(DupLbl))) of
                        true -> xav_a64_csp_edge_ren(Ax, xav_a64_csp_edge_owner(Cfg, Ov, P, 4), Bid, Tw);
                        false -> nil
                    end,
                    R0 = case (is_list(Ch) andalso Ch =/= []) of
                        true ->
                            xav_a64_csp_bad_sel_clob(
                                O1,
                                xav_a64_csp_rename_chain(O1, Ch, al_at(Ax, 8)),
                                V,
                                Cfg,
                                P,
                                Ch,
                                al_at(Ax, 8)
                            );
                        false -> O1
                    end,
                    R = case (Bid >= 0) of
                        true -> xav_a64_csp_edge_mov_sync(R0, V, Cfg, P);
                        false -> R0
                    end,
                    case (Acc =:= nil orelse Acc =:= []) of
                        true -> R;
                        false -> xav_a64_csp_st_join(Acc, R, al_at(Ax, 8))
                    end
            end end,
        case (B =:= 0) of
            true ->
                S0 = xav_a64_csp_rename(xav_a64_csp_st_entry(), al_at(Ax, 1), al_at(Ax, 8)),
                al_put(S0, 64, xav_list_fold(fun(M, Kt) -> al_put(M, al_car(Kt), al_cdr(Kt)) end, al_at(S0, 64), al_at(Ax, 7)));
            false -> nil
        end,
        al_at(al_at(Cfg, 4), B)
    ).

%% AIR owner of the edge leaving machine block `p`: the owner of its last instruction with one, else (a block of prologue
%% code only, such as a shrink-wrap bridge pushing the frame) the edge owner of its single predecessor (`k` such steps at
%% most), else nil (the prologue).
% local
% -spec xav_a64_csp_edge_owner(list(), list(), integer(), integer()) -> any().
xav_a64_csp_edge_owner(Cfg, Ov, P, K) ->
    O = xav_a64_csp_last_owner(Ov, al_wrap((al_at(al_at(Cfg, 1), P) - 1)), al_at(al_at(Cfg, 0), P)),
    Ps = al_at(al_at(Cfg, 4), P),
    case (is_tuple(O) andalso element(1, O) =:= al_vec) of
        true -> O;
        false -> case ((K > 0) andalso (is_list(Ps) andalso Ps =/= []) andalso al_null(al_cdr(Ps))) of
            true -> xav_a64_csp_edge_owner(Cfg, Ov, al_car(Ps), al_wrap((K - 1)));
            false -> nil
        end
    end.

%% The owner of the last instruction of ov[s, j] with an AIR owner, or nil.
% local
% -spec xav_a64_csp_last_owner(list(), integer(), integer()) -> any().
xav_a64_csp_last_owner(Ov, J, S) ->
    case (J < S) of
        true -> nil;
        false -> case al_vecp(al_at(Ov, J)) of
            true -> al_at(Ov, J);
            false -> xav_a64_csp_last_owner(Ov, al_wrap((J - 1)), S)
        end
    end.

%% Apply a mid-block AIR edge rename from `j - 1` into AIR block `bid` at `j`, clobbering any wrong-operand `csel`.
% local
% -spec xav_a64_csp_mid_ren(list(), list(), integer(), integer(), list()) -> list().
xav_a64_csp_mid_ren(St, V, J, Bid, Ax) ->
    Ch = xav_a64_csp_edge_ren(Ax, al_at(al_at(Ax, 2), al_wrap((J - 1))), Bid, al_at(al_at(Ax, 2), J)),
    case (is_list(Ch) andalso Ch =/= []) of
        true ->
            xav_a64_csp_bad_sel_clob_ins(
                St,
                xav_a64_csp_rename_chain(St, Ch, al_at(Ax, 8)),
                al_at(V, al_wrap((J - 1))),
                Ch,
                al_at(Ax, 8)
            );
        false -> St
    end.

%% Out-state of block `b` from in-state `st` (mid-block AIR block starts renamed from the previous owner, a wrong-operand
%% `csel` before the start clobbered on both arms, including the `csneg` arm that renames after its step).
% local
% -spec xav_a64_csp_run_blk(list(), integer(), integer(), list(), list(), list(), map(), integer()) -> list().
xav_a64_csp_run_blk(V, J, E, St, Cx, Ax, Bstart, S) ->
    case (J >= E) of
        true -> St;
        false ->
            Bid = case (J > S) of
                true -> al_map_get_or(Bstart, J, -1);
                false -> -1
            end,
            Ins = al_at(V, J),
            case ((Bid >= 0) andalso (al_car(Ins) =:= csneg)) of
                true ->
                    St1 = xav_a64_csp_step(St, Ins, J, Cx),
                    Ch = xav_a64_csp_edge_ren(Ax, al_at(al_at(Ax, 2), al_wrap((J - 1))), Bid, al_at(al_at(Ax, 2), J)),
                    St2 = xav_a64_csp_rename_chain(St1, Ch, al_at(Ax, 8)),
                    St3 = case (is_list(Ch) andalso Ch =/= []) of
                        true -> xav_a64_csp_bad_sel_clob_ins(St1, St2, al_at(V, al_wrap((J - 1))), Ch, al_at(Ax, 8));
                        false -> St2
                    end,
                    xav_a64_csp_run_blk(V, al_wrap((J + 1)), E, St3, Cx, Ax, Bstart, S);
                false ->
                    St1_1 = case (Bid >= 0) of
                        true -> xav_a64_csp_mid_ren(St, V, J, Bid, Ax);
                        false -> St
                    end,
                    xav_a64_csp_run_blk(V, al_wrap((J + 1)), E, xav_a64_csp_step(St1_1, Ins, J, Cx), Cx, Ax, Bstart, S)
            end
    end.

%% Sweep budget of the token fixpoint: far above the loop nesting depth plus the lattice height that bound the sweeps
%% of a monotone run.
% local
% -spec xav_a64_csp_fix_sweeps() -> integer().
xav_a64_csp_fix_sweeps() ->
    4096.

%% Worklist fixpoint of block in/out states: `(vec ins outs)` (vectors over the blocks), nil when it needs more than
%% `fuel` sweeps; blocks without a reaching predecessor get the unknown state (handler and address-taken entries) once
%% the worklist drains. The states live in `bid -> state` maps and the pending blocks in a set swept in block order
%% (the emission order, close to a reverse postorder), so each step costs no copy of the block table.
% local
% -spec xav_a64_csp_fix(list(), list(), list(), list(), map(), list(), map(), map(), integer()) -> any().
xav_a64_csp_fix(V, Cfg, Cx, Ax, Bstart, Wl, Ins, Outs, Fuel) ->
    Nb = al_len(al_at(Cfg, 0)),
    xav_a64_csp_fix_run(V, Cfg, Cx, Ax, Bstart, xav_a64_csp_set_of(Wl), 0, Ins, Outs, Fuel, Nb, 0).

%% Set of the elements of `xs`.
% local
% -spec xav_a64_csp_set_of(list()) -> map().
xav_a64_csp_set_of(Xs) ->
    xav_list_fold(fun(M, X) -> al_put(M, X, true) end, #{}, Xs).

%% First pending block of `pend` in [b, nb), or -1.
% local
% -spec xav_a64_csp_next_pend(map(), integer(), integer()) -> integer().
xav_a64_csp_next_pend(Pend, B, Nb) ->
    case (B >= Nb) of
        true -> -1;
        false -> case maps:is_key(B, Pend) of
            true -> B;
            false -> xav_a64_csp_next_pend(Pend, al_wrap((B + 1)), Nb)
        end
    end.

%% Sweep loop of xav-a64-csp-fix from block `c` over the pending set `pend`; `u0` is the first block that may still
%% lack an in-state, `fuel` the sweeps left.
% local
% -spec xav_a64_csp_fix_run(list(), list(), list(), list(), map(), map(), integer(), map(), map(), integer(), integer(), integer()) -> any().
xav_a64_csp_fix_run(V, Cfg, Cx, Ax, Bstart, Pend, C, Ins, Outs, Fuel, Nb, U0) ->
    B = case (al_len(Pend) =:= 0) of
        true -> -1;
        false -> xav_a64_csp_next_pend(Pend, C, Nb)
    end,
    case (Fuel =< 0) of
        true -> nil;
        false -> case ((B < 0) andalso (al_len(Pend) > 0)) of
            true -> xav_a64_csp_fix_run(V, Cfg, Cx, Ax, Bstart, Pend, 0, Ins, Outs, al_wrap((Fuel - 1)), Nb, U0);
            false -> case (B < 0) of
                true -> U = xav_a64_csp_first_null(Ins, U0, Nb, V, Cfg),
                case (U < 0) of
                    true ->
                        al_vec([
                            al_apply(vec, xav_a64_csp_map_list(Ins, al_wrap((Nb - 1)), nil, nil)),
                            al_apply(vec, xav_a64_csp_map_list(Outs, al_wrap((Nb - 1)), nil, nil))
                        ]);
                    false ->
                        xav_a64_csp_fix_run(
                            V,
                            Cfg,
                            Cx,
                            Ax,
                            Bstart,
                            al_put(#{}, U, true),
                            U,
                            al_put(Ins, U, xav_a64_csp_st_unknown()),
                            Outs,
                            Fuel,
                            Nb,
                            al_wrap((U + 1))
                        )
                end;
                false -> Rest = maps:remove(B, Pend),
                In0 = case ((B > 0) andalso al_null(al_at(al_at(Cfg, 4), B))) of
                    true -> al_map_get_or(Ins, B, nil);
                    false -> xav_a64_csp_in_state(B, Cfg, Outs, Ax, Bstart, V)
                end,
                case (In0 =:= nil orelse In0 =:= []) of
                    true -> xav_a64_csp_fix_run(V, Cfg, Cx, Ax, Bstart, Rest, B, Ins, Outs, Fuel, Nb, U0);
                    false ->
                        O1 = xav_a64_csp_run_blk(
                            V,
                            al_at(al_at(Cfg, 0), B),
                            al_at(al_at(Cfg, 1), B),
                            In0,
                            Cx,
                            Ax,
                            Bstart,
                            al_at(al_at(Cfg, 0), B)
                        ),
                        O0 = al_map_get_or(Outs, B, nil),
                        O = case (O0 =:= nil orelse O0 =:= []) of
                            true -> O1;
                            false -> xav_a64_csp_st_join(O0, O1, al_at(Ax, 8))
                        end,
                        case ((not (O0 =:= nil orelse O0 =:= [])) andalso al_truthy(xav_a64_csp_st_eq_p(O, O0))) of
                            true -> xav_a64_csp_fix_run(V, Cfg, Cx, Ax, Bstart, Rest, B, al_put(Ins, B, In0), Outs, Fuel, Nb, U0);
                            false ->
                                xav_a64_csp_fix_run(
                                    V,
                                    Cfg,
                                    Cx,
                                    Ax,
                                    Bstart,
                                    xav_list_fold(fun(M, S) -> al_put(M, S, true) end, Rest, al_at(al_at(Cfg, 3), B)),
                                    B,
                                    al_put(Ins, B, In0),
                                    al_put(Outs, B, O),
                                    Fuel,
                                    Nb,
                                    U0
                                )
                        end
                end
            end
        end
    end.

%% First block in [i, nb) of `ins` without an in-state that may still be entered (it begins with a label some operand or
%% jump table names), or -1: a block nothing reaches (code a pass left behind an unconditional branch) gets no state
%% and is never checked, since it never runs.
% local
% -spec xav_a64_csp_first_null(map(), integer(), integer(), list(), list()) -> integer().
xav_a64_csp_first_null(Ins, I, Nb, V, Cfg) ->
    case (I >= Nb) of
        true -> -1;
        false -> case ((not maps:is_key(I, Ins)) andalso
            al_null(al_at(al_at(Cfg, 4), I)) andalso
            al_truthy(begin
                L0 = al_at(V, al_at(al_at(Cfg, 0), I)),
                ((al_car(L0) =:= lbl) andalso
                    is_list(xav_i1(L0)) andalso
                    maps:is_key(xav_i1(L0), al_at(Cfg, 5)))
            end)) of
            true -> I;
            false -> xav_a64_csp_first_null(Ins, al_wrap((I + 1)), Nb, V, Cfg)
        end
    end.

%% Slot of a register location name ("x3" -> 3, "d5" -> 37), or -1.
% local
% -spec xav_a64_csp_loc_slot(string()) -> integer().
xav_a64_csp_loc_slot(S) ->
    Rg = xav_a64_csp_reg(S),
    case (Rg =:= nil orelse Rg =:= []) of
        true -> -1;
        false -> case (al_car(Rg) =:= "x") of
            true -> case (al_cdr(Rg) < 31) of
                true -> al_cdr(Rg);
                false -> -1
            end;
            false -> al_wrap((32 + al_cdr(Rg)))
        end
    end.

%% `(kind . num)` of a register name ("x3" -> (x . 3), "d16" -> (d . 16)), or nil.
% local
% -spec xav_a64_csp_reg(string()) -> any().
xav_a64_csp_reg(S) ->
    case (al_len(S) < 2) of
        true -> nil;
        false ->
            K = al_sub(S, 0, 1),
            Ds = al_sub(S, 1, al_len(S)),
            case (((K =:= "x") orelse (K =:= "d")) andalso
                (al_len(Ds) =< 2) andalso
                al_truthy(xav_a64_csp_digits_p(Ds, 0))) of
                true -> al_cons(K, al_int(Ds));
                false -> nil
            end
    end.

%% True when `s` from `i` holds only decimal digits.
% local
% -spec xav_a64_csp_digits_p(string(), integer()) -> boolean().
xav_a64_csp_digits_p(S, I) ->
    case (I >= al_len(S)) of
        true -> true;
        false -> case ((al_at(S, I) >= 48) andalso (al_at(S, I) =< 57)) of
            true -> xav_a64_csp_digits_p(S, al_wrap((I + 1)));
            false -> nil
        end
    end.

%% Diagnostic for a store outside every prologue region at `i` (frame span `fs`, count `nn`) whose bytes touch the count
%% header or the GC footprint, or nil: no store writes the header; a footprint store is an aligned 8-byte X store whose
%% every footprint word receives nil, a `val` token or a value of unknown provenance, never a raw AIR value, a frame
%% address or a clobbered register.
% local
% -spec xav_a64_csp_body_store_err(list(), list(), integer(), integer(), any(), any(), map()) -> string() | nil.
xav_a64_csp_body_store_err(St, Ins, I, Nn, Fs, Vt, Vr) ->
    Op = al_car(Ins),
    case ((al_car(Fs) < 0) andalso (al_cdr(Fs) > -8)) of
        true -> ("@" ++ al_str(I) ++ ": store to the count header [x29 - 8] outside the prologue");
        false -> case (not ((Nn > 0) andalso (al_car(Fs) < -8) andalso (al_cdr(Fs) > al_wrap((-8 * al_wrap((Nn + 1))))))) of
            true -> nil;
            false -> case (not (al_truthy(xav_a64_csp_xstore_p(Op)) andalso ((al_wrap((0 - al_car(Fs))) band 7) =:= 0))) of
                true -> ("@" ++ al_str(I) ++ ": " ++ al_str(Op) ++ " writes a raw, partial or misaligned word into the GC slot footprint");
                false -> Bad = xav_list_fold(
                    fun(Acc, W) -> case ((not (Acc =:= nil orelse Acc =:= [])) orelse
                            (not al_truthy(xav_a64_csp_in_fp_p(al_car(W), Nn)))) of
                            true -> Acc;
                            false -> xav_a64_csp_gc_word_bad(al_cdr(W), Vt, Vr)
                        end end,
                    nil,
                    xav_a64_csp_xstore_words(St, Ins, al_car(Fs))
                ),
                case (Bad =:= nil orelse Bad =:= []) of
                    true -> nil;
                    false -> ("@" ++ al_str(I) ++ ": " ++ al_str(Op) ++ " stores " ++ Bad ++ " into a GC slot")
                end
            end
        end
    end.

%% `(off . token)` words an aligned X store `ins` of span start `lo` writes.
% local
% -spec xav_a64_csp_xstore_words(list(), list(), integer()) -> list().
xav_a64_csp_xstore_words(St, Ins, Lo) ->
    case (al_car(Ins) =:= 'stp-off') of
        true ->
            [
                al_cons(Lo, xav_a64_csp_gtok(St, xav_i1(Ins), nil)),
                al_cons(al_wrap((Lo + 8)), xav_a64_csp_gtok(St, xav_i2(Ins), nil))
            ];
        false -> [al_cons(Lo, xav_a64_csp_gtok(St, xav_i1(Ins), nil))]
    end.

%% Description of a token no GC slot may hold, or nil. A GC slot word is nil or a fixnum constant (low 3 bits clear),
%% the token of a `val` value (strong or weak, by its identity class, xav-a64-csp-val-roots), or a `b1` value (0, or 1,
%% whose tag-1 word points into page 0, outside every heap, so the collector skips it); any other token (a raw `i64`,
%% `ptr`, `f64` or vector value, a frame address, a fresh or unknown word, an entry or clobbered register, a raw
%% constant) is rejected. An AIR-free dump (`vt` nil) has no value tokens: only constants, frame addresses and
%% clobbered registers are judged.
% local
% -spec xav_a64_csp_gc_word_bad(any(), any(), map()) -> string() | nil.
xav_a64_csp_gc_word_bad(X, Vt, Vr) ->
    Ty = case (al_pairp(xav_a64_csp_tnames(X)) andalso is_map(Vt)) of
        true -> al_map_get_or(Vt, al_car(xav_a64_csp_tnames(X)), "?");
        false -> ""
    end,
    case al_truthy(xav_a64_csp_frame_tok_p(X)) of
        true -> "a frame address";
        false -> case (X =:= clob) of
            true -> "a clobbered register";
            false -> case ((X =:= gcok) orelse (X =:= fxk) orelse (X =:= tag0) orelse (X =:= eroot)) of
                true -> nil;
                false -> case ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= f0)) of
                    true -> nil;
                    false -> case ((is_list(X) andalso X =/= []) andalso
                        (al_car(X) =:= e) andalso
                        (al_cdr(X) >= 19) andalso
                        (al_cdr(X) =< 22)) of
                        true -> nil;
                        false -> case ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= csel)) of
                            true -> case xav_a64_csp_gc_word_bad(al_nth(1, X), Vt, Vr) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xav_a64_csp_gc_word_bad(al_nth(2, X), Vt, Vr)
                            end;
                            false -> case ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= k)) of
                                true -> case ((al_cdr(X) =:= 7) orelse (al_cdr(X) =:= 15) orelse ((al_cdr(X) band 7) =:= 0)) of
                                    true -> nil;
                                    false -> ("the raw constant " ++ al_str(al_cdr(X)))
                                end;
                                false -> case (not is_map(Vt)) of
                                    true -> nil;
                                    false -> case al_pairp(xav_a64_csp_tnames(X)) of
                                        true -> case al_truthy(xav_list_fold(
                                            fun(Acc, Nm) -> case Acc of
                                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                    _ ->
                                                        case member(al_map_get_or(Vt, Nm, "?"), ["val", "b1"]) of
                                                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                            _ ->
                                                                maps:is_key(Nm, Vr)
                                                        end
                                                end end,
                                            nil,
                                            xav_a64_csp_tnames(X)
                                        )) of
                                            true -> nil;
                                            false -> ("the raw " ++ Ty ++ " value " ++ al_car(xav_a64_csp_tnames(X)))
                                        end;
                                        false -> ("a word of unproven type " ++ al_str(X))
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when a register of `regs` or a frame word of `st` admitted by `ok-w` holds a token naming `name`.
% local
% -spec xav_a64_csp_held_p(list(), string(), list(), fun((integer()) -> boolean())) -> boolean().
xav_a64_csp_held_p(St, Name, Regs, OkW) ->
    case xav_list_fold(
        fun(Acc, R) -> case Acc of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xav_a64_csp_tok_has_p(al_at(St, R), Name)
            end end,
        nil,
        Regs
    ) of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            al_map_fold(fun(Acc_1, K, T1) -> case Acc_1 of
        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
        _ ->
            case al_truthy(xav_a64_csp_tok_has_p(T1, Name)) of true -> OkW(K); false -> nil end
    end end, nil, al_at(St, 64))
    end.

%% Register slot lists of xav-a64-csp-held-p: every slot, the root registers, the raw callee-saved ones.
% local
% -spec xav_a64_csp_all_slots(integer(), list()) -> list().
xav_a64_csp_all_slots(R, Acc) ->
    case (R < 0) of
        true -> Acc;
        false ->
            xav_a64_csp_all_slots(
                al_wrap((R - 1)),
                case (R =:= 31) of
                    true -> Acc;
                    false -> al_cons(R, Acc)
                end
            )
    end.

%% A-CSP-2/3: diagnostic for the values `L(c)` (`(name . type)`) at a safepoint call `j` (pre-state `st`), or nil: no
%% `ptr` or vector is live across it (P1); every `val` of `L(c)` that some location holds by name is held in a root
%% register `x19..x22` or a counted GC slot (never only in a raw callee-saved register, a raw slot or a caller-saved
%% register). The call's token semantics then make every other copy, and every GC-relevant word of unknown name outside
%% the roots (`gcok`), stale, so no later instruction may read them (xav-a64-csp-stale).
% local
% -spec xav_a64_csp_r1_err(list(), integer(), list(), integer(), map(), map(), map()) -> string() | nil.
xav_a64_csp_r1_err(St, J, Lc, Nn, Pl, Gcs, Fp) ->
    case xav_list_fold(
        fun(Acc, Nt) -> Sl = al_map_get_or(Pl, al_car(Nt), -1),
            case (not (Acc =:= nil orelse Acc =:= [])) of
                true -> Acc;
                false -> case al_truthy(member(al_cdr(Nt), ["ptr", "vec"])) of
                    true -> ("@" ++ al_str(J) ++ ": " ++ al_cdr(Nt) ++ " value " ++ al_car(Nt) ++ " is live across a cold safepoint");
                    false -> case ((al_cdr(Nt) =:= "val") andalso
                        (al_truthy(xav_a64_csp_held_p(St, al_car(Nt), xav_a64_csp_all_slots(63, nil), fun(K) -> true end)) orelse
                            (maps:is_key(al_car(Nt), Fp) andalso
                                (Sl >= 19) andalso
                                (Sl =< 22) andalso
                                (not al_truthy(xav_a64_csp_gc_safe_p(al_at(St, Sl), Gcs))))) andalso
                        (not al_truthy(xav_a64_csp_held_p(St, al_car(Nt), [19, 20, 21, 22], fun(K_1) -> xav_a64_csp_in_fp_p(K_1, Nn) end)))) of
                        true -> ("@" ++ al_str(J) ++ ": val " ++ al_car(Nt) ++ " live across a cold safepoint is in no root register or GC slot");
                        false -> nil
                    end
                end
            end end,
        nil,
        Lc
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            nil
    end.

%% A-CSP-5: diagnostic for a value of `names` whose token no register or frame word holds at `j`, or nil.
% local
% -spec xav_a64_csp_avail_err(list(), integer(), list()) -> string() | nil.
xav_a64_csp_avail_err(St, J, Names) ->
    xav_list_fold(
        fun(Acc, Nm) -> case (not (Acc =:= nil orelse Acc =:= [])) of
                true -> Acc;
                false -> case al_truthy(xav_a64_csp_held_p(St, Nm, xav_a64_csp_all_slots(63, nil), fun(K) -> true end)) of
                    true -> nil;
                    false -> ("@" ++ al_str(J) ++ ": AIR value " ++ Nm ++ " used after a cold safepoint is no longer held anywhere (missing or wrong" ++ " reload)")
                end
            end end,
        nil,
        Names
    ).

%% Address-index mask of a frame store `ins` (the stored registers themselves may hold anything: a store of a clobbered
%% register into the frame is caught where its word is used, the GC footprint rejecting it outright).
% local
% -spec xav_a64_csp_store_src_mask(list()) -> integer().
xav_a64_csp_store_src_mask(Ins) ->
    D = xav_a64_dyn_index(Ins),
    case (al_truthy(fixnump(D)) andalso (D >= 0) andalso (D < 31)) of
        true -> xav_bit(D);
        false -> 0
    end.

%% Diagnostic for a read of a clobbered or stale register by `ins` at `j` (pre-state `st`), or nil: a value source of a
%% computation, compare, branch or call, an address base, or the stored register of any store outside the x29 frame
%% (only a frame store's token travels into a word the checks follow). A push through `sp` of a clobbered scratch
%% register (the Typed Alien-S `l.cas` lowering) is exempt only in an AIR-free dump (`air-p` nil).
% local
% -spec xav_a64_csp_clob_read_err(list(), list(), integer(), boolean(), list()) -> string() | nil.
xav_a64_csp_clob_read_err(St, Ins, J, AirP, V) ->
    Ss = xav_a64_csp_store_span(Ins),
    FrameP = ((is_list(Ss) andalso Ss =/= []) andalso
        al_pairp(xav_a64_csp_gtok(St, al_car(Ss), true)) andalso
        (al_car(xav_a64_csp_gtok(St, al_car(Ss), true)) =:= f)),
    Gm0 = (xav_a64_csp_gpr_reads(Ins) bor case (al_car(Ins) =:= ret) of
    true -> (xav_bit(30) bor al_wrap((127 bsl 19)));
    false -> 0
end),
    Gm = case al_truthy(FrameP) of
        true -> (xav_a64_csp_store_src_mask(Ins) bor case (al_car(Ss) < 31) of
    true -> xav_bit(al_car(Ss));
    false -> 0
end);
        false -> case ((not al_truthy(AirP)) andalso al_truthy(xav_a64_csp_sp_push_p(Ins))) of
            true -> 0;
            false -> case al_truthy(xav_a64_csp_far_x16_save_p(V, J)) of
                true -> 0;
                false -> case al_truthy(xav_a64_csp_arena_uw_push_p(V, J)) of
                    true -> 0;
                    false -> Gm0
                end
            end
        end
    end,
    Fm = case al_truthy(FrameP) of
        true -> 0;
        false -> xav_a64_csp_fp_reads(Ins)
    end,
    G = xav_a64_csp_first_clob(St, Gm, 0, 31, 0),
    F = xav_a64_csp_first_clob(St, Fm, 0, 32, 32),
    case (G >= 0) of
        true -> ("@" ++ al_str(J) ++ ": x" ++ al_str(G) ++ " read after a call clobbered it (live across the call or a label)");
        false -> case (F >= 0) of
            true -> ("@" ++ al_str(J) ++ ": d" ++ al_str(F) ++ " read after a call clobbered it");
            false -> case (xav_a64_csp_first_stale(St, Gm, 0, 31, 0) >= 0) of
                true -> ("@" ++ al_str(J) ++ ": x" ++ al_str(xav_a64_csp_first_stale(St, Gm, 0, 31, 0)) ++ " read after a safepoint left it stale (a GC word outside the roots)");
                false -> case (xav_a64_csp_first_stale(St, Fm, 0, 32, 32) >= 0) of
                    true -> ("@" ++ al_str(J) ++ ": d" ++ al_str(xav_a64_csp_first_stale(St, Fm, 0, 32, 32)) ++ " read after a safepoint left it stale (a GC word outside the roots)");
                    false -> nil
                end
            end
        end
    end.

%% True when `v[j]` is one of the 5 `stp-pre` saves of the exact 13-instruction `h.catch-ret` `rt_arena_unwind_to`
%% save/restore bracket (xav-a64-arena-uw-bracket-p): `stp-pre`/`ldp-post` preserves any clobbered tokens verbatim.
% local
% -spec xav_a64_csp_arena_uw_push_p(list(), integer()) -> boolean().
xav_a64_csp_arena_uw_push_p(V, J) ->
    N = al_len(V),
    case (J >= 0) of
        true ->
            case (J < N) of
                true ->
                    case (al_car(al_at(V, J)) =:= 'stp-pre') of
                        true ->
                            case xav_a64_arena_uw_bracket_p(V, J, N) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case case (J >= 1) of true -> xav_a64_arena_uw_bracket_p(V, al_wrap((J - 1)), N); false -> nil end of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            case case (J >= 2) of true -> xav_a64_arena_uw_bracket_p(V, al_wrap((J - 2)), N); false -> nil end of
                                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                _ ->
                                                    case case (J >= 3) of true -> xav_a64_arena_uw_bracket_p(V, al_wrap((J - 3)), N); false -> nil end of
                                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                        _ ->
                                                            case (J >= 4) of true -> xav_a64_arena_uw_bracket_p(V, al_wrap((J - 4)), N); false -> nil end
                                                    end
                                            end
                                    end
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True for an X store or pair store through `sp` (a register push below the frame, as the Typed Alien-S `l.cas`
%% lowering saves its scratch registers): the pushed registers' values travel into the stack, not into a computation.
% local
% -spec xav_a64_csp_sp_push_p(list()) -> boolean().
xav_a64_csp_sp_push_p(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 'stp-pre'; AlCase_1 =:= 'stp-off' -> (xav_i3(Ins) =:= 31);
        AlCase_2 when AlCase_2 =:= 'str-x'; AlCase_2 =:= 'stur-x'; AlCase_2 =:= 'str-pre' -> (xav_i2(Ins) =:= 31);
        _ -> nil
    end.

%% First register `r < lim` of mask `m` whose slot `base + r` is stale (a GC word a safepoint left outside the roots),
%% or -1.
% local
% -spec xav_a64_csp_first_stale(list(), integer(), integer(), integer(), integer()) -> integer().
xav_a64_csp_first_stale(St, M, R, Lim, Base) ->
    case ((R >= Lim) orelse (M =:= 0)) of
        true -> -1;
        false -> case ((not ((M band xav_bit(R)) =:= 0)) andalso (al_at(St, al_wrap((Base + R))) =:= stale)) of
            true -> R;
            false -> xav_a64_csp_first_stale(St, M, al_wrap((R + 1)), Lim, Base)
        end
    end.

%% First register `r < lim` of mask `m` whose slot `base + r` is clobbered, or -1.
% local
% -spec xav_a64_csp_first_clob(list(), integer(), integer(), integer(), integer()) -> integer().
xav_a64_csp_first_clob(St, M, R, Lim, Base) ->
    case ((R >= Lim) orelse (M =:= 0)) of
        true -> -1;
        false -> case ((not ((M band xav_bit(R)) =:= 0)) andalso (al_at(St, al_wrap((Base + R))) =:= clob)) of
            true -> R;
            false -> xav_a64_csp_first_clob(St, M, al_wrap((R + 1)), Lim, Base)
        end
    end.

%% Diagnostic for instruction `ins` at `j` in pre-state `st`, or nil (`k` = `(vec nn pro-map v vt watch gc-names)`, `vt`
%% nil for an AIR-free dump): clobbered reads, stores through an unknown x29-derived address, prologue and body
%% footprint stores, loads of a frame word below x29 that no path to the load wrote (GC or raw slot), and the root and
%% availability watches of the safepoint calls.
% local
% -spec xav_a64_csp_ins_err(list(), list(), integer(), list()) -> string() | nil.
xav_a64_csp_ins_err(St, Ins, J, K) ->
    Nn = al_at(K, 0),
    Ss = xav_a64_csp_store_span(Ins),
    Bt = case (is_list(Ss) andalso Ss =/= []) of
        true -> xav_a64_csp_gtok(St, al_car(Ss), true);
        false -> nil
    end,
    Fs = case ((is_list(Bt) andalso Bt =/= []) andalso (al_car(Bt) =:= f)) of
        true -> al_cons(al_wrap((al_cdr(Bt) + al_car(al_cdr(Ss)))), al_wrap((al_cdr(Bt) + al_cdr(al_cdr(Ss)))));
        false -> nil
    end,
    Ls = case (is_list(Ss) andalso Ss =/= []) of
        true -> nil;
        false -> xav_a64_csp_load_span(Ins)
    end,
    Lt = case (is_list(Ls) andalso Ls =/= []) of
        true -> xav_a64_csp_gtok(St, al_car(Ls), true);
        false -> nil
    end,
    Lw = case ((is_list(Lt) andalso Lt =/= []) andalso (al_car(Lt) =:= f)) of
        true -> al_wrap((al_cdr(Lt) + al_car(al_cdr(Ls))));
        false -> nil
    end,
    Pro = al_at(al_at(K, 1), J),
    case xav_a64_csp_clob_read_err(St, Ins, J, (not al_null(al_at(K, 3))), al_at(K, 2)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xav_a64_csp_dyn_addr_err(St, Ins, J) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xav_a64_csp_pp_err(St, Ins, J, Nn) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case case ((Bt =:= fpu) andalso (not al_truthy(xav_a64_csp_far_x16_save_p(al_at(K, 2), J)))) of
                                true -> ("@" ++ al_str(J) ++ ": store through an x29-derived register of unknown offset");
                                false -> case ((Lt =:= fpu) andalso (not al_truthy(xav_a64_csp_far_x16_reload_p(al_at(K, 2), J)))) of
                                    true -> ("@" ++ al_str(J) ++ ": load through an x29-derived register of unknown offset");
                                    false -> case (Lt =:= tcu) of
                                        true -> ("@" ++ al_str(J) ++ ": load through a thread-context register of unknown offset");
                                        false -> case ((is_list(Fs) andalso Fs =/= []) andalso (Pro >= 0)) of
                                            true -> xav_a64_csp_pro_store_err(al_at(K, 2), Pro, J, Nn, Fs);
                                            false -> case (is_list(Fs) andalso Fs =/= []) of
                                                true -> xav_a64_csp_body_store_err(St, Ins, J, Nn, Fs, al_at(K, 3), al_at(K, 5));
                                                false -> case (al_truthy(fixnump(Lw)) andalso
                                                    (Lw < 0) andalso
                                                    (al_map_get_or(al_at(St, 64), Lw, al_at(St, 65)) =:= undef)) of
                                                    true -> ("@" ++ al_str(J) ++ ": load of " ++ case al_truthy(xav_a64_csp_in_fp_p(Lw, Nn)) of
    true -> "a GC";
    false -> "a raw"
end ++ " frame slot [x29 - " ++ al_str(al_wrap((0 - Lw))) ++ "] that no store on some path to it writes");
                                                    false -> nil
                                                end
                                            end
                                        end
                                    end
                                end
                            end of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xav_list_fold(
                                        fun(Acc, W) -> case (not (Acc =:= nil orelse Acc =:= [])) of
                                                true -> Acc;
                                                false -> case (al_car(W) =:= r1) of
                                                    true -> xav_a64_csp_r1_err(St, J, al_cdr(W), Nn, al_at(K, 6), al_at(K, 5), al_at(K, 7));
                                                    false -> xav_a64_csp_avail_err(St, J, al_cdr(W))
                                                end
                                            end end,
                                        nil,
                                        al_map_get_or(al_at(K, 4), J, nil)
                                    )
                            end
                    end
            end
    end.

%% Check pass over blocks [b, nb) from their fixpoint in-states: the first diagnostic, or nil; records the x29 frame
%% span of every store and load on `spans` (`j -> (lo . hi)` / `j -> (lo . w)`).
% local
% -spec xav_a64_csp_check_blks(list(), list(), list(), list(), list(), map(), list(), integer(), integer()) -> string() | nil.
xav_a64_csp_check_blks(V, Cfg, InsV, Cx, Ax, Bstart, K, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            St = al_at(InsV, B),
            case (St =:= nil orelse St =:= []) of
                true -> xav_a64_csp_check_blks(V, Cfg, InsV, Cx, Ax, Bstart, K, al_wrap((B + 1)), Nb);
                false ->
                    E = xav_a64_csp_check_run(
                        V,
                        al_at(al_at(Cfg, 0), B),
                        al_at(al_at(Cfg, 1), B),
                        St,
                        Cx,
                        Ax,
                        Bstart,
                        K,
                        al_at(al_at(Cfg, 0), B)
                    ),
                    case (not (E =:= nil orelse E =:= [])) of
                        true -> E;
                        false -> xav_a64_csp_check_blks(V, Cfg, InsV, Cx, Ax, Bstart, K, al_wrap((B + 1)), Nb)
                    end
            end
    end.

%% xav-a64-csp-check-blks over one block's instructions v[j, e) (block start `s`): each instruction's pre-state checks,
%% then the post-instruction availability watches of xav-a64-csp-watches on its post-state.
% local
% -spec xav_a64_csp_check_run(list(), integer(), integer(), list(), list(), list(), map(), list(), integer()) -> string() | nil.
xav_a64_csp_check_run(V, J, E, St, Cx, Ax, Bstart, K, S) ->
    case (J >= E) of
        true -> nil;
        false ->
            Bid = case (J > S) of
                true -> al_map_get_or(Bstart, J, -1);
                false -> -1
            end,
            St1 = case (Bid >= 0) of
                true -> xav_a64_csp_mid_ren(St, V, J, Bid, Ax);
                false -> St
            end,
            Err = xav_a64_csp_ins_err(St1, al_at(V, J), J, K),
            St2 = case (Err =:= nil orelse Err =:= []) of
                true -> xav_a64_csp_step(St1, al_at(V, J), J, Cx);
                false -> St1
            end,
            Pw = case (Err =:= nil orelse Err =:= []) of
                true -> al_map_get_or(al_at(K, 4), al_wrap((-2 - J)), nil);
                false -> nil
            end,
            Err2 = case (Pw =:= nil orelse Pw =:= []) of
                true -> nil;
                false ->
                    xav_list_fold(
                        fun(Acc, W) -> case (Acc =:= nil orelse Acc =:= []) of
                                true -> xav_a64_csp_avail_err(St2, J, al_cdr(W));
                                false -> Acc
                            end end,
                        nil,
                        Pw
                    )
            end,
            case (not (Err =:= nil orelse Err =:= [])) of
                true -> Err;
                false -> case (not (Err2 =:= nil orelse Err2 =:= [])) of
                    true -> Err2;
                    false -> xav_a64_csp_check_run(V, al_wrap((J + 1)), E, St2, Cx, Ax, Bstart, K, S)
                end
            end
    end.

%% Straight-line x29 span vectors of `v`: `(vec stores loads)` with `stores[j] = (lo . hi)` and `loads[j] = (lo . w)`
%% for frame accesses through x29 or an adjacent x29-derived address register (xav-a64-csp-xb-step, reset at labels).
% local
% -spec xav_a64_csp_spans(list(), integer(), integer(), any(), any(), list(), list()) -> list().
xav_a64_csp_spans(V, J, N, Xb, Kb, Sa, La) ->
    case (J >= N) of
        true -> al_vec([al_apply(vec, lists:reverse(Sa)), al_apply(vec, lists:reverse(La))]);
        false ->
            Ins = al_at(V, J),
            Fs = xav_a64_csp_fspan(Ins, Xb),
            Ls = xav_a64_csp_load_span(Ins),
            Lb = case (is_list(Ls) andalso Ls =/= []) of
                true -> xav_a64_csp_fb(al_car(Ls), Xb);
                false -> nil
            end,
            Lsp = case al_truthy(fixnump(Lb)) of
                true -> al_cons(al_wrap((Lb + al_car(al_cdr(Ls)))), al_cdr(al_cdr(Ls)));
                false -> nil
            end,
            LblP = (al_car(Ins) =:= lbl),
            xav_a64_csp_spans(
                V,
                al_wrap((J + 1)),
                N,
                case al_truthy(LblP) of
                    true -> nil;
                    false -> xav_a64_csp_xb_step(Ins, Xb, Kb)
                end,
                case al_truthy(LblP) of
                    true -> nil;
                    false -> xav_a64_csp_kb_step(Ins, Kb)
                end,
                al_cons(case (is_list(Fs) andalso Fs =/= []) of
                    true -> Fs;
                    false -> nil
                end, Sa),
                al_cons(Lsp, La)
            )
    end.

%% True for a multi-value receiver label or branch (`.Lmvsng_`, `.Lmvdon_`, `.Lmv8n_`), which a site scan walks across.
% local
% -spec xav_a64_csp_mv_cut_p(list()) -> boolean().
xav_a64_csp_mv_cut_p(Ins) ->
    L = case (al_car(Ins) =:= lbl) of
        true -> xav_i1(Ins);
        false -> xav_a64_csp_br_tgt(Ins)
    end,
    case is_list(L) of
        true ->
            case xav_str_starts_with_p(L, ".Lmvsng_") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xav_str_starts_with_p(L, ".Lmvdon_") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xav_str_starts_with_p(L, ".Lmv8n_")
                    end
            end;
        false -> nil
    end.

%% True for an instruction that ends a site scan: a cut other than a multi-value receiver label or branch, or an
%% epilogue callee-saved restore `(ldp-off 20 19 29 -3)`.
% local
% -spec xav_a64_csp_site_cut_p(list()) -> boolean().
xav_a64_csp_site_cut_p(Ins) ->
    case case al_truthy(xav_a64_csp_cut_p(Ins)) of
        true ->
            (not al_truthy(xav_a64_csp_mv_cut_p(Ins)));
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (Ins =:= ['ldp-off', 20, 19, 29, -3])
    end.

%% True for a caller-saved register a cold-safepoint plan may hold (`x0..x15`, `d0..d7`, `d16..d31`).
% local
% -spec xav_a64_csp_cs_reg_p(any()) -> boolean().
xav_a64_csp_cs_reg_p(Rg) ->
    case (is_list(Rg) andalso Rg =/= []) of
        true ->
            case al_truthy(fixnump(al_cdr(Rg))) of
                true ->
                    case (al_cdr(Rg) >= 0) of
                        true ->
                            case (al_car(Rg) =:= "x") of
                                true -> (al_cdr(Rg) =< 15);
                                false -> ((al_cdr(Rg) =< 31) andalso ((al_cdr(Rg) =< 7) orelse (al_cdr(Rg) >= 16)))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% `(rg off)` entries of the 8-byte caller-saved register frame access at `j` (`ld-p`: loads, else stores), from the
%% span vectors `sp`.
% local
% -spec xav_a64_csp_acc_ents(list(), list(), integer(), boolean()) -> list().
xav_a64_csp_acc_ents(V, Sp, J, LdP) ->
    Ins = al_at(V, J),
    Op = al_car(Ins),
    S = case al_truthy(LdP) of
        true -> al_at(al_at(Sp, 1), J);
        false -> al_at(al_at(Sp, 0), J)
    end,
    Lo = case (is_list(S) andalso S =/= []) of
        true -> al_car(S);
        false -> 0
    end,
    Raw = case (not (is_list(S) andalso S =/= [])) of
        true -> nil;
        false -> case al_truthy(member(
            Op,
            case al_truthy(LdP) of
                true -> ['ldur-x', 'ldr-x'];
                false -> ['stur-x', 'str-x']
            end
        )) of
            true -> [[al_cons("x", xav_i1(Ins)), Lo]];
            false -> case al_truthy(member(
                Op,
                case al_truthy(LdP) of
                    true -> ['ldur-d', 'ldr-d'];
                    false -> ['stur-d', 'str-d']
                end
            )) of
                true -> [[al_cons("d", xav_i1(Ins)), Lo]];
                false -> case (Op =:= case al_truthy(LdP) of
                    true -> 'ldp-off';
                    false -> 'stp-off'
                end) of
                    true -> [[al_cons("x", xav_i1(Ins)), Lo], [al_cons("x", xav_i2(Ins)), al_wrap((Lo + 8))]];
                    false -> case (Op =:= case al_truthy(LdP) of
                        true -> 'ldp-d-off';
                        false -> 'stp-d-off'
                    end) of
                        true -> [[al_cons("d", xav_i1(Ins)), Lo], [al_cons("d", xav_i2(Ins)), al_wrap((Lo + 8))]];
                        false -> nil
                    end
                end
            end
        end
    end,
    xav_list_fold(
        fun(Acc, E) -> case al_truthy(xav_a64_csp_cs_reg_p(al_nth(0, E))) of
                true -> al_cons(E, Acc);
                false -> Acc
            end end,
        nil,
        Raw
    ).

%% First index of the run containing `k` (just after the previous site cut).
% local
% -spec xav_a64_csp_run_start(list(), integer()) -> integer().
xav_a64_csp_run_start(V, K) ->
    case ((K < 0) orelse al_truthy(xav_a64_csp_site_cut_p(al_at(V, K)))) of
        true -> al_wrap((K + 1));
        false -> xav_a64_csp_run_start(V, al_wrap((K - 1)))
    end.

%% True when the span `s` (`(lo . hi)` or `(lo . w)` when `w-p`) overlaps the word `[off, off + 8)`.
% local
% -spec xav_a64_csp_span_hits_p(any(), integer(), boolean()) -> boolean().
xav_a64_csp_span_hits_p(S, Off, WP) ->
    ((is_list(S) andalso S =/= []) andalso
        (al_car(S) < al_wrap((Off + 8))) andalso
        (case al_truthy(WP) of
            true -> al_wrap((al_car(S) + al_cdr(S)));
            false -> al_cdr(S)
        end > Off)).

%% Index of the last store to the word `off` in v[s, j], or -1 (scanning back from `j`).
% local
% -spec xav_a64_csp_last_store(list(), integer(), integer(), integer()) -> integer().
xav_a64_csp_last_store(Sp, J, S, Off) ->
    case (J < S) of
        true -> -1;
        false -> case al_truthy(xav_a64_csp_span_hits_p(al_at(al_at(Sp, 0), J), Off, nil)) of
            true -> J;
            false -> xav_a64_csp_last_store(Sp, al_wrap((J - 1)), S, Off)
        end
    end.

%% True when no load in v(i, k) reads the word `off`.
% local
% -spec xav_a64_csp_no_load_p(list(), integer(), integer(), integer()) -> boolean().
xav_a64_csp_no_load_p(Sp, I, K, Off) ->
    case (I >= K) of
        true -> true;
        false -> case al_truthy(xav_a64_csp_span_hits_p(al_at(al_at(Sp, 1), I), Off, true)) of
            true -> nil;
            false -> xav_a64_csp_no_load_p(Sp, al_wrap((I + 1)), K, Off)
        end
    end.

%% Index of the first instruction from `j` in its site scan that loads (`any-p`) or stores the word `off`, or -1.
% local
% -spec xav_a64_csp_first_touch(list(), list(), integer(), integer(), integer(), boolean()) -> integer().
xav_a64_csp_first_touch(V, Sp, J, N, Off, AnyP) ->
    case ((J >= N) orelse al_truthy(xav_a64_csp_site_cut_p(al_at(V, J)))) of
        true -> -1;
        false -> case ((al_truthy(AnyP) andalso al_truthy(xav_a64_csp_span_hits_p(al_at(al_at(Sp, 1), J), Off, true))) orelse
            al_truthy(xav_a64_csp_span_hits_p(al_at(al_at(Sp, 0), J), Off, nil))) of
            true -> J;
            false -> xav_a64_csp_first_touch(V, Sp, al_wrap((J + 1)), N, Off, AnyP)
        end
    end.

%% Register stored to the frame word `off` by the X store at `j` (single or either half of a pair), or -1.
% local
% -spec xav_a64_csp_word_src(list(), list(), integer(), integer()) -> integer().
xav_a64_csp_word_src(V, Sp, J, Off) ->
    Ins = al_at(V, J),
    S = al_at(al_at(Sp, 0), J),
    case (not (is_list(S) andalso S =/= [])) of
        true -> -1;
        false -> case (al_truthy(member(al_car(Ins), ['stur-x', 'str-x'])) andalso (al_car(S) =:= Off)) of
            true -> xav_i1(Ins);
            false -> case ((al_car(Ins) =:= 'stp-off') andalso (al_car(S) =:= Off)) of
                true -> xav_i1(Ins);
                false -> case ((al_car(Ins) =:= 'stp-off') andalso (al_wrap((al_car(S) + 8)) =:= Off)) of
                    true -> xav_i2(Ins);
                    false -> -1
                end
            end
        end
    end.

%% True when GPR `r` holds nil at the scrub store after `lo`: scanning back from `j`, a `(movz r 7 0)` comes before any
%% instruction other than a store or a frame address computation that names `r`.
% local
% -spec xav_a64_csp_nil_src_p(list(), integer(), integer(), integer()) -> boolean().
xav_a64_csp_nil_src_p(V, J, Lo, R) ->
    case (J =< Lo) of
        true -> nil;
        false -> case (al_at(V, J) =:= [movz, R, 7, 0]) of
            true -> true;
            false -> case al_pairp(xav_a64_csp_store_span(al_at(V, J))) of
                true -> xav_a64_csp_nil_src_p(V, al_wrap((J - 1)), Lo, R);
                false -> case (not ((xav_a64_gpr_write_mask(al_at(V, J)) band xav_bit(R)) =:= 0)) of
                    true -> nil;
                    false -> xav_a64_csp_nil_src_p(V, al_wrap((J - 1)), Lo, R)
                end
            end
        end
    end.

%% Reload index of save entry `e` = `(rg off)` of the `bl` at `k` (run start `s`), or -1 when it is no save/reload pair:
%% the word's last store before the call is the save of `rg` and no load reads it before the call, and the first access
%% after the call is the reload of `rg`.
% local
% -spec xav_a64_csp_save_reload(list(), list(), integer(), integer(), list()) -> integer().
xav_a64_csp_save_reload(V, Sp, K, S, E) ->
    Off = al_nth(1, E),
    Si = xav_a64_csp_last_store(Sp, al_wrap((K - 1)), S, Off),
    Ri = case ((Si >= 0) andalso
        (not al_null(member(E, xav_a64_csp_acc_ents(V, Sp, Si, nil)))) andalso
        al_truthy(xav_a64_csp_no_load_p(Sp, al_wrap((Si + 1)), K, Off))) of
        true -> xav_a64_csp_first_touch(V, Sp, al_wrap((K + 1)), al_len(V), Off, true);
        false -> -1
    end,
    case ((Ri >= 0) andalso (not al_null(member(E, xav_a64_csp_acc_ents(V, Sp, Ri, true))))) of
        true -> Ri;
        false -> -1
    end.

%% True when the GC slot `off` reloaded at `ri` is next stored with the nil scrub from `x16` / `x17` (set to nil after the
%% call at `k`).
% local
% -spec xav_a64_csp_scrubbed_p(list(), list(), integer(), integer(), integer()) -> boolean().
xav_a64_csp_scrubbed_p(V, Sp, Ri, Off, K) ->
    Sc = xav_a64_csp_first_touch(V, Sp, al_wrap((Ri + 1)), al_len(V), Off, nil),
    case (Sc >= 0) of
        true ->
            begin
                R = xav_a64_csp_word_src(V, Sp, Sc, Off),
                case ((R =:= 16) orelse (R =:= 17)) of
                    true ->
                        xav_a64_csp_nil_src_p(V, al_wrap((Sc - 1)), K, R);
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Class of a plan entry: `fp` for a D register, `val` for a GC slot, `raw` otherwise.
% local
% -spec xav_a64_csp_class(any(), integer(), integer()) -> string().
xav_a64_csp_class(Rg, Off, Nn) ->
    case (al_car(Rg) =:= "d") of
        true -> "fp";
        false -> case al_truthy(xav_a64_csp_in_fp_p(Off, Nn)) of
            true -> "val";
            false -> "raw"
        end
    end.

%% `(plan . unscrubbed)` of the `bl` at `k`: the save/reload pairs of caller-saved registers in its run (GC slots
%% only when scrubbed with nil after the reload) as `(rg class off)`, and the GC slot pairs left unscrubbed.
% -spec xav_a64_csp_recognize(list(), list(), integer(), integer()) -> any().
xav_a64_csp_recognize(V, Sp, K, Nn) ->
    S = xav_a64_csp_run_start(V, al_wrap((K - 1))),
    Ss = xav_list_fold(
        fun(Acc, J) -> (xav_a64_csp_acc_ents(V, Sp, J, nil) ++ Acc) end,
        nil,
        xav_a64_csp_range(S, K, nil)
    ),
    xav_list_fold(
        fun(Acc_1, E) -> Cls = xav_a64_csp_class(al_nth(0, E), al_nth(1, E), Nn),
            Ent = [al_nth(0, E), Cls, al_nth(1, E)],
            Ri = case al_truthy(member(Ent, al_car(Acc_1))) of
                true -> -1;
                false -> xav_a64_csp_save_reload(V, Sp, K, S, E)
            end,
            case (Ri < 0) of
                true -> Acc_1;
                false -> case ((not (Cls =:= "val")) orelse al_truthy(xav_a64_csp_scrubbed_p(V, Sp, Ri, al_nth(1, E), K))) of
                    true -> al_cons(al_cons(Ent, al_car(Acc_1)), al_cdr(Acc_1));
                    false -> [al_car(Acc_1) | al_cons(Ent, al_cdr(Acc_1))]
                end
            end end,
        [nil],
        Ss
    ).

%% Indices [s, e) as a list.
% local
% -spec xav_a64_csp_range(integer(), integer(), list()) -> list().
xav_a64_csp_range(S, E, Acc) ->
    case (S >= E) of
        true -> lists:reverse(Acc);
        false -> xav_a64_csp_range(al_wrap((S + 1)), E, al_cons(S, Acc))
    end.

%% True when the entry lists `a` and `b` hold the same members.
% local
% -spec xav_a64_csp_set_eq_p(list(), list()) -> boolean().
xav_a64_csp_set_eq_p(A, B) ->
    case (xav_list_len(A) =:= xav_list_len(B)) of
        true ->
            xav_list_fold(
                fun(Ok, X) -> case al_truthy(Ok) of true -> (not al_null(member(X, B))); false -> nil end end,
                true,
                A
            );
        false -> nil
    end.

%% True when `ins` writes plan register `rg`.
% local
% -spec xav_a64_csp_writes_p(list(), any()) -> boolean().
xav_a64_csp_writes_p(Ins, Rg) ->
    case (al_car(Rg) =:= "x") of
        true -> (not ((xav_a64_gpr_write_mask(Ins) band xav_bit(al_cdr(Rg))) =:= 0));
        false ->
            case member(al_car(Ins), [bl, blr]) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not ((xav_a64_fp_dest_mask(Ins) band xav_bit(al_cdr(Rg))) =:= 0))
            end
    end.

%% A-CSP-5: between the call at `k` and the reload at `ri`, a saved register (an ABI result register `x0..x7` / `d0..d7`
%% included: a result is captured by reading it, never by writing the saved register) is never written, except by the
%% far-offset address `sub Xr, x29, #k` of its own `ldr Xr, [Xr]` reload.
% local
% -spec xav_a64_csp_reload_err(list(), integer(), integer(), any()) -> string() | nil.
xav_a64_csp_reload_err(V, J, Ri, Rg) ->
    case (J >= Ri) of
        true -> nil;
        false -> case ((al_car(Rg) =:= "x") andalso
            (xav_i2(al_at(V, Ri)) =:= al_cdr(Rg)) andalso
            al_truthy(xav_a64_csp_addr_chain_p(V, J, Ri, al_cdr(Rg)))) of
            true -> nil;
            false -> case ((al_car(Rg) =:= "x") andalso
                (al_cdr(Rg) >= 1) andalso
                (al_cdr(Rg) =< 7) andalso
                (al_at(V, J) =:= [csel, al_cdr(Rg), al_cdr(Rg), 16, "gt"]) andalso
                (J > 0) andalso
                (al_car(al_at(V, al_wrap((J - 1)))) =:= 'ccmp-i')) of
                true -> xav_a64_csp_reload_err(V, al_wrap((J + 1)), Ri, Rg);
                false -> case al_truthy(xav_a64_csp_writes_p(al_at(V, J), Rg)) of
                    true -> ("@" ++ al_str(J) ++ ": saved " ++ al_car(Rg) ++ al_str(al_cdr(Rg)) ++ " written between the call and its reload");
                    false -> xav_a64_csp_reload_err(V, al_wrap((J + 1)), Ri, Rg)
                end
            end
        end
    end.

%% True when v[j, ri) is the far-offset address chain of register `r` for its reload at `ri`: immediate adds and
%% subtracts into `r`, the first from x29, the others from `r`.
% local
% -spec xav_a64_csp_addr_chain_p(list(), integer(), integer(), integer()) -> boolean().
xav_a64_csp_addr_chain_p(V, J, Ri, R) ->
    case (J >= Ri) of
        true -> true;
        false -> case al_truthy(begin
            Ins = al_at(V, J),
            case al_truthy(member(al_car(Ins), ['sub-i', 'sub-i12', 'add-i', 'add-i12'])) of
                true ->
                    ((xav_i1(Ins) =:= R) andalso ((xav_i2(Ins) =:= 29) orelse (xav_i2(Ins) =:= R)));
                false -> nil
            end
        end) of
            true -> xav_a64_csp_addr_chain_p(V, al_wrap((J + 1)), Ri, R);
            false -> nil
        end
    end.

%% All per-entry site rules for the plan `ents` of the `bl` at `k` (`nn` the counted slot count): the save area matches
%% the class and no saved register is overwritten before its reload.
% local
% -spec xav_a64_csp_site_ents_err(list(), list(), integer(), list(), integer()) -> string() | nil.
xav_a64_csp_site_ents_err(V, Sp, K, Ents, Nn) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> nil;
        false ->
            E = al_car(Ents),
            Off = al_nth(2, E),
            ValP = (al_nth(1, E) =:= "val"),
            S = xav_a64_csp_run_start(V, al_wrap((K - 1))),
            Ri = xav_a64_csp_save_reload(V, Sp, K, S, [al_nth(0, E), Off]),
            AreaOk = case al_truthy(ValP) of
                true -> xav_a64_csp_in_fp_p(Off, Nn);
                false -> (al_wrap((Off + 8)) =< al_wrap((-8 * al_wrap((Nn + 1)))))
            end,
            Re = case (al_truthy(AreaOk) andalso (Ri >= 0)) of
                true -> xav_a64_csp_reload_err(V, al_wrap((K + 1)), Ri, al_nth(0, E));
                false -> nil
            end,
            case (not al_truthy(AreaOk)) of
                true -> ("plan entry " ++ al_str(E) ++ " save slot does not match its class");
                false -> case (Ri < 0) of
                    true -> ("plan entry " ++ al_str(E) ++ " is not saved and reloaded around its call");
                    false -> case (not (Re =:= nil orelse Re =:= [])) of
                        true -> Re;
                        false -> xav_a64_csp_site_ents_err(V, Sp, K, al_cdr(Ents), Nn)
                    end
                end
            end
    end.

%% Normalized `(rg class off)` of a parsed plan entry, or nil when its register name is invalid.
% local
% -spec xav_a64_csp_norm_ent(list()) -> any().
xav_a64_csp_norm_ent(E) ->
    Rg = xav_a64_csp_reg(al_nth(0, E)),
    case (Rg =:= nil orelse Rg =:= []) of
        true -> nil;
        false -> [Rg, xav_a64_csp_atom(al_nth(1, E)), al_nth(2, E)]
    end.

%% Map `idx -> normalized plan` of the claimed sites, or a diagnostic (duplicate index, bad register name).
% local
% -spec xav_a64_csp_sites_map(any(), map()) -> any().
xav_a64_csp_sites_map(Sites, M) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> M;
        false ->
            S = al_car(Sites),
            Pl = xav_list_fold(
                fun(Acc, E) -> case (is_list(Acc) orelse al_null(xav_a64_csp_norm_ent(E))) of
                        true -> "bad";
                        false -> al_cons(xav_a64_csp_norm_ent(E), Acc)
                    end end,
                nil,
                al_cdr(al_nth(2, S))
            ),
            case maps:is_key(al_nth(1, S), M) of
                true -> ("duplicate site record at " ++ al_str(al_nth(1, S)));
                false -> case is_list(Pl) of
                    true -> ("site " ++ al_str(al_nth(1, S)) ++ " names an invalid plan register");
                    false -> xav_a64_csp_sites_map(
                        al_cdr(Sites),
                        al_put(M, al_nth(1, S), case (Pl =:= nil orelse Pl =:= []) of
                            true -> empty;
                            false -> Pl
                        end)
                    )
                end
            end
    end.

%% True for a call origin whose cold path may carry a cold-safepoint save plan: an allocation slow path `(rt alloc)` or
%% an unbound origin (a hot backend call such as a write-barrier `rt_rem_slot` keeps its spilled values in GC slots,
%% which are roots, and needs no scrub).
% local
% -spec xav_a64_csp_cold_capable_p(any()) -> boolean().
xav_a64_csp_cold_capable_p(O) ->
    H = xav_a64_csp_head(O),
    ((H =:= "none") orelse
        ((H =:= "rt") andalso al_pairp(al_cdr(O)) andalso (xav_a64_csp_atom(al_nth(1, O)) =:= "alloc"))).

% local
% -spec xav_a64_csp_sites_loop(list(), list(), integer(), integer(), integer(), map(), integer(), map(), map()) -> string() | nil.
xav_a64_csp_sites_loop(V, Sp, I, N, Nn, Sm, K, Cm, Skip) ->
    case (I >= N) of
        true -> case (K =:= al_len(Sm)) of
            true -> nil;
            false -> "site record names an instruction that is no bl"
        end;
        false -> case ((not (al_car(al_at(V, I)) =:= bl)) orelse
            (maps:is_key(I, Skip) andalso (not maps:is_key(I, Sm)))) of
            true -> xav_a64_csp_sites_loop(V, Sp, al_wrap((I + 1)), N, Nn, Sm, K, Cm, Skip);
            false -> Rr = xav_a64_csp_recognize(V, Sp, I, Nn),
            Rec = al_car(Rr),
            Cl0 = al_map_get_or(Sm, I, nil),
            Cl = case (Cl0 =:= empty) of
                true -> nil;
                false -> Cl0
            end,
            case (al_pairp(al_cdr(Rr)) andalso
                (al_nth(2, al_map_get_or(Cm, I, [I, [none], 1])) =:= 1) andalso
                ((not (Cl0 =:= nil orelse Cl0 =:= [])) orelse
                    al_truthy(xav_a64_csp_cold_capable_p(al_nth(1, al_map_get_or(Cm, I, [I, [none], 1])))))) of
                true -> ("@" ++ al_str(I) ++ ": GC slot saved and reloaded around the call without a nil scrub: " ++ al_str(al_cdr(Rr)));
                false -> case ((Rec =:= nil orelse Rec =:= []) andalso (Cl0 =:= nil orelse Cl0 =:= [])) of
                    true -> xav_a64_csp_sites_loop(V, Sp, al_wrap((I + 1)), N, Nn, Sm, K, Cm, Skip);
                    false -> case (Cl0 =:= nil orelse Cl0 =:= []) of
                        true -> ("@" ++ al_str(I) ++ ": bl saves and reloads caller-saved registers but has no site record");
                        false -> case (al_cdr(xav_a64_csp_origin(V, I, N)) =:= 0) of
                            true -> ("@" ++ al_str(I) ++ ": site record on a noreturn trap call");
                            false -> case (not al_truthy(xav_a64_csp_set_eq_p(Cl, Rec))) of
                                true -> ("@" ++ al_str(I) ++ ": site plan " ++ al_str(Cl) ++ " differs from the machine saves and reloads " ++ al_str(Rec));
                                false -> Ee = xav_a64_csp_site_ents_err(V, Sp, I, Cl, Nn),
                                case is_list(Ee) of
                                    true -> ("@" ++ al_str(I) ++ ": " ++ Ee);
                                    false -> xav_a64_csp_sites_loop(V, Sp, al_wrap((I + 1)), N, Nn, Sm, al_wrap((K + 1)), Cm, Skip)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Set of the call indices whose record is an `(air ...)` origin of an AIR call that is no eligible cold safepoint: an
%% ordinary call, whose frame stores and loads around it are spills, not a save plan.
% local
% -spec xav_a64_csp_ordinary(list(), any(), map()) -> map().
xav_a64_csp_ordinary(Prep, Af, Cm) ->
    case (not (is_tuple(Af) andalso element(1, Af) =:= al_vec)) of
        true -> #{};
        false ->
            al_map_fold(fun(M, J, R) -> O = al_nth(1, R),
    case ((xav_a64_csp_head(O) =:= "air") andalso
        (xav_list_len(O) =:= 4) andalso
        al_truthy(fixnump(al_nth(1, O))) andalso
        al_truthy(fixnump(al_nth(2, O))) andalso
        (not al_truthy(xav_a64_csp_eligible_p(Prep, Af, al_nth(1, O), al_nth(2, O))))) of
        true -> al_put(M, J, true);
        false -> M
    end end, #{}, Cm)
    end.

%% A-CSP-1 eligibility in both directions: a site record on an AIR call is on the main-path call of an eligible one (a
%% backend call of an AIR instruction's lowering, such as an `(rt alloc)` slow path, keeps its machine-checked save
%% plan), and every eligible AIR call's machine call has a site record.
% local
% -spec xav_a64_csp_elig_err(list(), list(), map(), map(), map(), list()) -> string() | nil.
xav_a64_csp_elig_err(Prep, Af, Cm, Sm, Bound, Ov) ->
    case al_map_fold(fun(Acc, J, Pl) -> case (not (Acc =:= nil orelse Acc =:= [])) of
        true -> Acc;
        false ->
            Rec = al_map_get_or(Cm, J, nil),
            O = case (is_list(Rec) andalso Rec =/= []) of
                true -> al_nth(1, Rec);
                false -> nil
            end,
            Ow = case (J < al_len(Ov)) of
                true -> al_at(Ov, J);
                false -> nil
            end,
            case ((xav_a64_csp_head(O) =:= "air") andalso
                (xav_a64_csp_path(al_nth(3, O)) =:= "main") andalso
                al_truthy(xav_a64_csp_eligible_p(Prep, Af, al_nth(1, O), al_nth(2, O)))) of
                true -> nil;
                false -> case (xav_a64_csp_head(O) =:= "air") of
                    true -> ("@" ++ al_str(J) ++ ": site record on a call that is no eligible cold safepoint");
                    false -> case ((is_tuple(Ow) andalso element(1, Ow) =:= al_vec) orelse (Ow =:= any)) of
                        true -> nil;
                        false -> ("@" ++ al_str(J) ++ ": site record on a call outside every AIR instruction")
                    end
                end
            end
    end end, nil, Sm) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            al_map_fold(fun(Acc_1, Key, Cs) -> case (not (Acc_1 =:= nil orelse Acc_1 =:= [])) of
        true -> Acc_1;
        false ->
            Bid = al_wrap(((Key bsr 16) - 1)),
            Idx = al_wrap(((Key band 65535) - 1)),
            M = xav_a64_csp_alist_v("main", Cs),
            case ((is_list(M) andalso M =/= []) andalso
                al_truthy(xav_a64_csp_eligible_p(Prep, Af, Bid, Idx)) andalso
                (not maps:is_key(al_car(M), Sm))) of
                true -> ("@" ++ al_str(al_car(M)) ++ ": eligible cold safepoint call (" ++ al_str(Bid) ++ " " ++ al_str(Idx) ++ ") has no site record");
                false -> nil
            end
    end end, nil, Bound)
    end.

%% Map `value name -> (bid idx pos)` of every instruction destination of `af`.
% local
% -spec xav_a64_csp_def_sites(list()) -> map().
xav_a64_csp_def_sites(Af) ->
    xav_list_fold(
        fun(M, B) -> al_car(xav_list_fold(
            fun(Acc, Pi) -> al_cons(al_car(xav_list_fold(
                fun(A, D) -> al_cons(al_put(al_car(A), al_car(D), [al_at(B, 0), al_cdr(Acc), al_cdr(A)]), al_wrap((al_cdr(A) + 1))) end,
                al_cons(al_car(Acc), 0),
                al_nth(0, Pi)
            )), al_wrap((al_cdr(Acc) + 1))) end,
            al_cons(M, 0),
            al_at(B, 3)
        )) end,
        #{},
        al_at(Af, 1)
    ).

%% Diagnostic for one def anchor `(path j res)` of value `nm` at `(bid idx pos)` with location `loc`, or nil: the
%% anchor lies in the instruction's range for its path, carries the value's result position, and writes the location
%% in a role of the op: an AIR call's result is written by its bound machine call (`x0`, `d0` for an `f64` / `f32`),
%% any other result by an instruction writing the register (a backend runtime call of the op's lowering: its `x0`),
%% never by the machine call of another AIR call.
% local
% -spec xav_a64_csp_anchor_err(list(), list(), list(), map(), list(), string(), list(), list(), string(), map(), map()) -> string() | nil.
xav_a64_csp_anchor_err(Af, V, Ov, Bound, Sp, Nm, Ds, A, Loc, Hm, Cm) ->
    case al_truthy(xav_a64_csp_dup_anchor_p(A)) of
        true -> xav_a64_csp_dup_anchor_err(Af, V, Ov, Nm, Ds, A);
        false -> xav_a64_csp_main_anchor_err(Af, V, Ov, Bound, Sp, Nm, Ds, A, Loc, Hm, Cm)
    end.

%% Diagnostic for a duplicate-range anchor `(dup J POS LOC)` of value `nm` at `(bid idx pos)`, or nil: index J lies in
%% a duplicate range of the value's AIR instruction, which is no call or identity copy, result position 0, and writes
%% register LOC.
% local
% -spec xav_a64_csp_dup_anchor_err(list(), list(), list(), string(), list(), list()) -> string() | nil.
xav_a64_csp_dup_anchor_err(Af, V, Ov, Nm, Ds, A) ->
    J = al_nth(1, A),
    Ow = case ((J >= 0) andalso (J < al_len(V))) of
        true -> al_at(Ov, J);
        false -> nil
    end,
    Pi = xav_a64_csp_air_ins(Af, al_nth(0, Ds), al_nth(1, Ds)),
    Slot = xav_a64_csp_loc_slot(al_nth(3, A)),
    case (not ((is_tuple(Ow) andalso element(1, Ow) =:= al_vec) andalso
        (al_at(Ow, 2) =:= "dup") andalso
        (al_at(Ow, 0) =:= al_nth(0, Ds)) andalso
        (al_at(Ow, 1) =:= al_nth(1, Ds)))) of
        true -> ("duplicate def anchor of " ++ Nm ++ " lies outside the duplicates of its AIR instruction");
        false -> case ((Pi =:= nil orelse Pi =:= []) orelse
            al_truthy(xav_a64_csp_call_op_p(al_nth(1, Pi))) orelse
            al_truthy(xav_a64_csp_copy_op_p(al_nth(1, Pi))) orelse
            (not (al_nth(2, A) =:= 0)) orelse
            (not (al_nth(2, Ds) =:= 0))) of
            true -> ("duplicate def anchor of " ++ Nm ++ " on no computed result");
            false -> case (Slot < 0) of
                true -> ("def location " ++ al_nth(3, A) ++ " of " ++ Nm ++ " is no register");
                false -> case al_truthy(case (Slot < 32) of
                    true -> ((xav_a64_gpr_write_mask(al_at(V, J)) band xav_bit(Slot)) =:= 0);
                    false -> ((xav_a64_fp_dest_mask(al_at(V, J)) band xav_bit(al_wrap((Slot - 32)))) =:= 0)
                end) of
                    true -> ("duplicate def anchor of " ++ Nm ++ " does not write " ++ al_nth(3, A));
                    false -> nil
                end
            end
        end
    end.

%% xav-a64-csp-anchor-err of a main, fast, slow or cold path anchor.
% local
% -spec xav_a64_csp_main_anchor_err(list(), list(), list(), map(), list(), string(), list(), list(), string(), map(), map()) -> string() | nil.
xav_a64_csp_main_anchor_err(Af, V, Ov, Bound, Sp, Nm, Ds, A, Loc, Hm, Cm) ->
    Path = xav_a64_csp_path(al_nth(0, A)),
    J = al_nth(1, A),
    Pi = xav_a64_csp_air_ins(Af, al_nth(0, Ds), al_nth(1, Ds)),
    Op = al_nth(1, Pi),
    Slot = xav_a64_csp_loc_slot(Loc),
    Ow = case ((J >= 0) andalso (J < al_len(V))) of
        true -> al_at(Ov, J);
        false -> nil
    end,
    Ins = case (is_tuple(Ow) andalso element(1, Ow) =:= al_vec) of
        true -> al_at(V, J);
        false -> nil
    end,
    FpP = member(al_map_get_or(al_at(Af, 3), Nm, "val"), ["f64", "f32"]),
    case al_truthy(xav_str_starts_with_p(Loc, "=")) of
        true -> xav_a64_csp_alias_err(Af, V, Hm, Nm, Ds, A, al_sub(Loc, 1, al_len(Loc)));
        false -> case (not ((is_tuple(Ow) andalso element(1, Ow) =:= al_vec) andalso
            (al_at(Ow, 0) =:= al_nth(0, Ds)) andalso
            (al_at(Ow, 2) =:= Path) andalso
            ((al_at(Ow, 1) =:= al_nth(1, Ds)) orelse
                al_truthy(xav_a64_csp_fused_into_p(Hm, V, al_nth(0, Ds), al_nth(1, Ds), al_at(Ow, 1)))))) of
            true -> ("def anchor of " ++ Nm ++ " lies outside the " ++ Path ++ " range of its AIR instruction");
            false -> case (not (al_nth(2, A) =:= al_nth(2, Ds))) of
                true -> ("def anchor of " ++ Nm ++ " names result position " ++ al_str(al_nth(2, A)));
                false -> case (Slot < 0) of
                    true -> ("def location " ++ Loc ++ " of " ++ Nm ++ " is no register");
                    false -> case (al_truthy(xav_a64_csp_call_op_p(Op)) andalso (al_nth(2, Ds) =:= 0)) of
                        true -> case ((xav_a64_csp_alist_v(Path, al_map_get_or(Bound, xav_a64_csp_pk(al_nth(0, Ds), al_nth(1, Ds)), nil)) =:= al_cons(J, Path)) andalso
                            (Loc =:= case al_truthy(FpP) of
                                true -> "d0";
                                false -> "x0"
                            end)) of
                            true -> nil;
                            false ->
                                ("def of call result " ++ Nm ++ " is not its machine call writing " ++ case al_truthy(FpP) of
    true -> "d0";
    false -> "x0"
end)
                        end;
                        false -> case (al_truthy(xav_a64_csp_call_op_p(Op)) andalso
                            (xav_a64_csp_alist_v(Path, al_map_get_or(Bound, xav_a64_csp_pk(al_nth(0, Ds), al_nth(1, Ds)), nil)) =:= al_cons(J, Path))) of
                            true -> case (Loc =:= xav_a64_csp_abi_res(al_nth(0, Pi), al_nth(2, Ds), 0, 0, 0)) of
                                true -> nil;
                                false -> ("def of call result " ++ Nm ++ " at its call is not its ABI result register")
                            end;
                            false -> case (al_truthy(member(al_car(Ins), [bl, blr])) andalso
                                (xav_a64_csp_head(al_nth(1, al_map_get_or(Cm, J, [J, [air], 0]))) =:= "air")) of
                                true -> ("def of " ++ Nm ++ " is bound to the call of another AIR instruction");
                                false -> case (al_truthy(member(al_car(Ins), [bl, blr])) andalso (not (Loc =:= "x0"))) of
                                    true -> ("def of " ++ Nm ++ " at a backend call is not its result x0");
                                    false -> case al_truthy(case (Slot < 32) of
                                        true -> ((xav_a64_gpr_write_mask(Ins) band xav_bit(Slot)) =:= 0);
                                        false -> ((xav_a64_fp_dest_mask(Ins) band xav_bit(al_wrap((Slot - 32)))) =:= 0)
                                    end) of
                                        true -> ("def anchor of " ++ Nm ++ " does not write " ++ Loc);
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

%% ABI register of result `pos` of the destinations `ds` (`(name . type)`) of a multi-result call: `x<g>` / `d<f>` with
%% `g` / `f` the GPR and FP results before it (from position `i`), "" past the eighth of its class.
% local
% -spec xav_a64_csp_abi_res(list(), integer(), integer(), integer(), integer()) -> string().
xav_a64_csp_abi_res(Ds, Pos, I, G, F) ->
    FpP = case (is_list(Ds) andalso Ds =/= []) of
        true ->
            member(al_cdr(al_car(Ds)), ["f64", "f32"]);
        false -> nil
    end,
    case (Ds =:= nil orelse Ds =:= []) of
        true -> "";
        false -> case (I =:= Pos) of
            true -> case (case al_truthy(FpP) of
                true -> F;
                false -> G
            end >= 8) of
                true -> "";
                false -> case al_truthy(FpP) of
                    true -> ("d" ++ al_str(F));
                    false -> ("x" ++ al_str(G))
                end
            end;
            false -> xav_a64_csp_abi_res(
                al_cdr(Ds),
                Pos,
                al_wrap((I + 1)),
                case al_truthy(FpP) of
                    true -> G;
                    false -> al_wrap((G + 1))
                end,
                case al_truthy(FpP) of
                    true -> al_wrap((F + 1));
                    false -> F
                end
            )
        end
    end.

%% True for the one-operand AIR-L identity ops (same-width bit reinterpretations, moves and refinements), whose result
%% holds its operand's bits (a load is no identity: it reads memory at its operand).
% local
% -spec xav_a64_csp_copy_op_p(string()) -> boolean().
xav_a64_csp_copy_op_p(Op) ->
    member(Op, ["l.val.bits", "l.bits.val", "l.bitcast", "l.mov", "h.refine", "l.ptr.val", "l.val.ptr"]).

%% True when no instruction of v[s, e) writes a register other than the scratch `x16` / `x17` (stores and compares
%% only: RA glue of a copy).
% local
% -spec xav_a64_csp_no_reg_write_p(list(), integer(), integer()) -> boolean().
xav_a64_csp_no_reg_write_p(V, S, E) ->
    case (S >= E) of
        true -> true;
        false -> case (al_at(V, S) =:= ['mov-rr', 29, 31]) of
            true -> xav_a64_csp_no_reg_write_p(V, al_wrap((S + 1)), E);
            false -> case (not ((xav_a64_gpr_write_mask(al_at(V, S)) band al_wrap((al_wrap((2147483647 - 65536)) - 131072))) =:= 0)) of
                true -> nil;
                false -> case (not (xav_a64_fp_dest_mask(al_at(V, S)) =:= 0)) of
                    true -> nil;
                    false -> xav_a64_csp_no_reg_write_p(V, al_wrap((S + 1)), E)
                end
            end
        end
    end.

%% Diagnostic for a copy binding `(main -1 0)` / `=SRC` of value `nm` at `(bid idx pos)`, or nil: an identity AIR
%% instruction (xav-a64-csp-copy-op-p, or `l.fix.word` of a tag-0 word) whose range writes no register and whose only
%% operand is `src` (the result shares its operand's token).
% local
% -spec xav_a64_csp_alias_err(list(), list(), map(), string(), list(), list(), string()) -> string() | nil.
xav_a64_csp_alias_err(Af, V, Hm, Nm, Ds, A, Src) ->
    Pi = xav_a64_csp_air_ins(Af, al_nth(0, Ds), al_nth(1, Ds)),
    H = al_map_get_or(Hm, xav_a64_csp_pk(al_nth(0, Ds), al_nth(1, Ds)), nil),
    Op = al_nth(1, Pi),
    case ((al_nth(1, A) =:= -1) andalso
        (al_nth(2, A) =:= 0) andalso
        (is_list(H) andalso H =/= []) andalso
        al_truthy(xav_a64_csp_no_reg_write_p(V, al_nth(0, H), al_nth(1, H))) andalso
        (xav_a64_csp_uses(Pi, nil) =:= [Src]) andalso
        (al_truthy(xav_a64_csp_copy_op_p(Op)) orelse
            ((Op =:= "l.fix.word") andalso al_truthy(xav_air_clauses_has_attr_p(al_nth(3, Pi), "tag0"))))) of
        true -> nil;
        false -> ("copy binding of " ++ Nm ++ " to " ++ Src ++ " is no codeless identity instruction")
    end.

%% True when AIR instruction `(bid, idx)` has a hot range of no code (empty, or its block's label only) and `i2` is the
%% nearest instruction of its block with code after it or before it (the neighbour its lowering was merged into).
% local
% -spec xav_a64_csp_fused_into_p(map(), list(), integer(), integer(), integer()) -> boolean().
xav_a64_csp_fused_into_p(Hm, V, Bid, Idx, I2) ->
    H = al_map_get_or(Hm, xav_a64_csp_pk(Bid, Idx), nil),
    case (is_list(H) andalso H =/= []) of
        true ->
            case al_truthy(xav_a64_csp_nocode_p(V, al_nth(0, H), al_nth(1, H))) of
                true ->
                    case case (I2 > Idx) of
                        true ->
                            xav_a64_csp_nocode_between_p(Hm, V, Bid, al_wrap((Idx + 1)), I2);
                        false -> nil
                    end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (I2 < Idx) of
                                true ->
                                    xav_a64_csp_nocode_between_p(Hm, V, Bid, al_wrap((I2 + 1)), Idx);
                                false -> nil
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when v[s, e) holds no instruction but labels.
% local
% -spec xav_a64_csp_nocode_p(list(), integer(), integer()) -> boolean().
xav_a64_csp_nocode_p(V, S, E) ->
    case (S >= E) of
        true -> true;
        false -> case (not (al_car(al_at(V, S)) =:= lbl)) of
            true -> nil;
            false -> xav_a64_csp_nocode_p(V, al_wrap((S + 1)), E)
        end
    end.

%% True when the hot ranges of instructions [i, k) of block `bid` hold no code (xav-a64-csp-nocode-p).
% local
% -spec xav_a64_csp_nocode_between_p(map(), list(), integer(), integer(), integer()) -> boolean().
xav_a64_csp_nocode_between_p(Hm, V, Bid, I, K) ->
    case (I >= K) of
        true -> true;
        false -> case al_truthy(begin
            H = al_map_get_or(Hm, xav_a64_csp_pk(Bid, I), nil),
            ((is_list(H) andalso H =/= []) andalso
                (not al_truthy(xav_a64_csp_nocode_p(V, al_nth(0, H), al_nth(1, H)))))
        end) of
            true -> nil;
            false -> xav_a64_csp_nocode_between_p(Hm, V, Bid, al_wrap((I + 1)), K)
        end
    end.

%% True when the hot ranges of instructions [i, k) of block `bid` are all empty.
% local
% -spec xav_a64_csp_empty_between_p(map(), integer(), integer(), integer()) -> boolean().
xav_a64_csp_empty_between_p(Hm, Bid, I, K) ->
    case (I >= K) of
        true -> true;
        false -> case al_truthy(begin
            H = al_map_get_or(Hm, xav_a64_csp_pk(Bid, I), nil),
            ((is_list(H) andalso H =/= []) andalso (al_nth(0, H) < al_nth(1, H)))
        end) of
            true -> nil;
            false -> xav_a64_csp_empty_between_p(Hm, Bid, al_wrap((I + 1)), K)
        end
    end.

%% A-CSP-0 def check: `(values err defmap aliases)` with `defmap` mapping each anchor index to its `(name . slot)` writes
%% (and -2 to the parameter register map of xav-a64-csp-param-locs); every record names an AIR value once, every anchor
%% checks (xav-a64-csp-anchor-err) and no two values share an anchor.
% local
% -spec xav_a64_csp_defs_check(list(), list(), list(), map(), list(), list(), map(), map()) -> {string() | nil, map(), map()}.
xav_a64_csp_defs_check(Af, V, Ov, Bound, Sp, Ds0, Hm, Cm) ->
    Dsites = xav_a64_csp_def_sites(Af),
    PrmP = fun(D) -> (al_nth(1, D) =:= [[main, -2, 0]]) end,
    Ds = xav_list_fold(
        fun(A, D_1) -> case al_truthy(PrmP(D_1)) of
                true -> A;
                false -> (A ++ [D_1])
            end end,
        nil,
        Ds0
    ),
    Pl = xav_a64_csp_param_locs(
        Af,
        xav_list_fold(
            fun(A_1, D_2) -> case al_truthy(PrmP(D_2)) of
                    true -> al_cons(D_2, A_1);
                    false -> A_1
                end end,
            nil,
            Ds0
        )
    ),
    R = case is_list(Pl) of
        true -> [Pl, #{}];
        false -> xav_a64_csp_defs_fold(Af, V, Ov, Bound, Sp, Ds, Dsites, Hm, Cm)
    end,
    {values, al_nth(0, R), case is_list(Pl) of
    true -> al_nth(1, R);
    false -> al_put(al_nth(1, R), -2, Pl)
end, xav_list_fold(
    fun(M, D_3) -> case al_truthy(xav_str_starts_with_p(al_nth(2, D_3), "=")) of
            true -> al_put(M, al_nth(0, D_3), al_sub(al_nth(2, D_3), 1, al_len(al_nth(2, D_3))));
            false -> M
        end end,
    #{},
    Ds
)}.

%% Map `parameter -> register slot` of the block-parameter records `ps` (`(NAME ((main -2 0)) LOC)`: the register a block
%% parameter takes at its block's entry), or a diagnostic (no block parameter of `af`, a duplicate, no register).
% local
% -spec xav_a64_csp_param_locs(list(), list()) -> any().
xav_a64_csp_param_locs(Af, Ps) ->
    All = xav_list_fold(
        fun(M, B) -> xav_list_fold(fun(M2, P) -> al_put(M2, al_car(P), true) end, M, al_at(B, 2)) end,
        #{},
        al_at(Af, 1)
    ),
    xav_list_fold(
        fun(Acc, D) -> case is_list(Acc) of
                true -> Acc;
                false -> case (not maps:is_key(al_nth(0, D), All)) of
                    true -> ("parameter record names no block parameter: " ++ al_nth(0, D));
                    false -> case maps:is_key(al_nth(0, D), Acc) of
                        true -> ("duplicate parameter record of " ++ al_nth(0, D));
                        false -> case (xav_a64_csp_param_loc_slot(al_nth(2, D)) =:= -1) of
                            true -> ("parameter location " ++ al_nth(2, D) ++ " of " ++ al_nth(0, D) ++ " is no register");
                            false -> al_put(Acc, al_nth(0, D), xav_a64_csp_param_loc_slot(al_nth(2, D)))
                        end
                    end
                end
            end end,
        #{},
        Ps
    ).

%% Fold of xav-a64-csp-defs-check over the def records `ds`: `(err defmap seen)`.
% local
% -spec xav_a64_csp_defs_fold(list(), list(), list(), map(), list(), list(), map(), map(), map()) -> list().
xav_a64_csp_defs_fold(Af, V, Ov, Bound, Sp, Ds, Dsites, Hm, Cm) ->
    xav_list_fold(
        fun(Acc, D) -> Err = al_nth(0, Acc),
            Dm = al_nth(1, Acc),
            Seen = al_nth(2, Acc),
            case (not (Err =:= nil orelse Err =:= [])) of
                true -> Acc;
                false -> case maps:is_key(al_nth(0, D), Seen) of
                    true -> [("duplicate def record of " ++ al_nth(0, D)), Dm, Seen];
                    false -> case (not maps:is_key(al_nth(0, D), Dsites)) of
                        true -> [("def record names no AIR-L value: " ++ al_nth(0, D)), Dm, Seen];
                        false -> Ae = xav_list_fold(
                            fun(E, A) -> case (E =:= nil orelse E =:= []) of
                                    true ->
                                        xav_a64_csp_anchor_err(
                                            Af,
                                            V,
                                            Ov,
                                            Bound,
                                            Sp,
                                            al_nth(0, D),
                                            maps:get(al_nth(0, D), Dsites, nil),
                                            A,
                                            al_nth(2, D),
                                            Hm,
                                            Cm
                                        );
                                    false -> E
                                end end,
                            nil,
                            al_nth(1, D)
                        ),
                        case (not (Ae =:= nil orelse Ae =:= [])) of
                            true -> [Ae, Dm, Seen];
                            false -> case ((not al_truthy(xav_str_starts_with_p(al_nth(2, D), "="))) andalso
                                al_truthy(xav_list_fold(
                                    fun(Acc2, A_1) -> case Acc2 of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                xav_list_fold(
                                                    fun(X, W) -> case X of
                                                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                            _ ->
                                                                (al_nth(1, W) =:= xav_a64_csp_loc_slot(xav_a64_csp_anchor_loc(A_1, al_nth(2, D))))
                                                        end end,
                                                    nil,
                                                    al_map_get_or(Dm, al_nth(1, A_1), nil)
                                                )
                                        end end,
                                    nil,
                                    al_nth(1, D)
                                ))) of
                                true -> [("two values share the def anchor of " ++ al_nth(0, D)), Dm, Seen];
                                false -> [
                                    nil,
                                    case al_truthy(xav_str_starts_with_p(al_nth(2, D), "=")) of
                                        true -> Dm;
                                        false ->
                                            xav_list_fold(
                                                fun(M, A_2) -> al_put(M, al_nth(1, A_2), al_cons([
                                                    al_nth(0, D),
                                                    xav_a64_csp_loc_slot(xav_a64_csp_anchor_loc(A_2, al_nth(2, D))),
                                                    case xav_a64_csp_dup_anchor_p(A_2) of
                                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                        _ ->
                                                            xav_a64_csp_in_own_p(Hm, maps:get(al_nth(0, D), Dsites, nil), al_nth(1, A_2))
                                                    end
                                                ], al_map_get_or(M, al_nth(1, A_2), nil))) end,
                                                Dm,
                                                al_nth(1, D)
                                            )
                                    end,
                                    al_put(Seen, al_nth(0, D), true)
                                ]
                            end
                        end
                    end
                end
            end end,
        [nil, #{}, #{}],
        Ds
    ).

%% Watch map `j -> ((r1 . names) | (avail . names) ...)` of the site calls `sites` (`(j bid idx held)`, `held` the names
%% some register or frame word holds just before the call): no `ptr` or vector live across the call and every `val` of
%% `L(c)` rooted (xav-a64-csp-r1-err), and every value of `L(c)` held before the call and every result of the call still
%% available after the call, at every later instruction of the call's block that reads it and,
%% when it is live out, where the call's straight-line run ends or at the block's terminator, or after the block's last
%% instruction when the terminator has no code of its own (key `-2 - j`, checked once instruction `j` ran) (A-CSP-5: a
%% missing or wrong reload, or a reload overwriting a result before its capture, loses a token).
% local
% -spec xav_a64_csp_watches(list(), list(), map(), map(), list(), map(), map(), list(), map(), map()) -> map().
xav_a64_csp_watches(Af, Li, Hm, CmCold, Sites, W, Al, V, Cs, Gcs) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> W;
        false ->
            S = al_car(Sites),
            J = al_nth(0, S),
            Bid = al_nth(1, S),
            Idx = al_nth(2, S),
            La = xav_a64_csp_live_across(Af, Li, Bid, Idx),
            Lc0 = xav_list_fold(
                fun(A, Nm) -> case maps:is_key(Nm, Cs) of
                        true -> A;
                        false -> al_cons(xav_a64_csp_root(Al, Nm, 16), A)
                    end end,
                nil,
                La
            ),
            Lty = xav_list_fold(
                fun(M, Nm_1) -> case maps:is_key(Nm_1, Cs) of
                        true -> M;
                        false ->
                            R = xav_a64_csp_root(Al, Nm_1, 16),
                            Ty = case al_truthy(member(al_map_get_or(Gcs, R, nil), [b1, tag0])) of
                                true -> "i64";
                                false -> al_map_get_or(al_at(Af, 3), Nm_1, "val")
                            end,
                            case (al_map_get_or(M, R, "") =:= "val") of
                                true -> M;
                                false -> al_put(M, R, Ty)
                            end
                    end end,
                #{},
                La
            ),
            Lc = xav_list_fold(
                fun(A_1, Nm_2) -> case maps:is_key(Nm_2, al_nth(3, S)) of
                        true -> al_cons(Nm_2, A_1);
                        false -> A_1
                    end end,
                nil,
                Lc0
            ),
            Pi = xav_a64_csp_air_ins(Af, Bid, Idx),
            Res = case al_truthy(xav_a64_csp_call_op_p(al_nth(1, Pi))) of
                true ->
                    xav_list_fold(
                        fun(A_2, D) -> al_cons(xav_a64_csp_root(Al, al_car(D), 16), A_2) end,
                        nil,
                        al_nth(0, Pi)
                    );
                false -> nil
            end,
            Ni = al_len(al_at(al_at(al_at(Af, 10), Bid), 6)),
            W1 = al_put(W, J, al_cons(al_cons(r1, al_map_fold(fun(A_3, Nm_3, Ty_1) -> al_cons(al_cons(Nm_3, Ty_1), A_3) end, nil, Lty)), al_map_get_or(W, J, nil))),
            Tr = al_map_get_or(Hm, xav_a64_csp_pk(Bid, Ni), nil),
            Lt = xav_a64_csp_live_before(Af, Li, Bid, al_wrap((Ni - 1))),
            Lco = xav_list_fold(
                fun(A_4, Nm_4) -> case al_truthy(xav_a64_csp_live_root_p(Lt, Al, Nm_4)) of
                        true -> al_cons(Nm_4, A_4);
                        false -> A_4
                    end end,
                nil,
                (Res ++ Lc)
            ),
            Tj0 = case (not (is_list(Tr) andalso Tr =/= [])) of
                true -> -1;
                false -> case (al_nth(0, Tr) < al_nth(1, Tr)) of
                    true -> al_nth(0, Tr);
                    false -> al_wrap((xav_a64_csp_blk_last_end(Hm, Bid, Ni, -1) - 1))
                end
            end,
            Cut = xav_a64_csp_first_cut(V, al_wrap((J + 1)), Tj0),
            LblCutP = (((Cut >= 0) andalso (al_car(al_at(V, Cut)) =:= lbl)) orelse
                ((Cut < 0) andalso (Tj0 > J) andalso (al_car(al_at(V, Tj0)) =:= lbl))),
            Tj = case ((Cut >= 0) andalso (al_car(al_at(V, Cut)) =:= lbl)) of
                true -> al_wrap((Cut - 1));
                false -> case (Cut >= 0) of
                    true -> Cut;
                    false -> case al_truthy(LblCutP) of
                        true -> al_wrap((Tj0 - 1));
                        false -> Tj0
                    end
                end
            end,
            PostP = case LblCutP of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((Cut < 0) andalso (is_list(Tr) andalso Tr =/= []) andalso (al_nth(0, Tr) >= al_nth(1, Tr)))
            end,
            Wk = case al_truthy(PostP) of
                true -> al_wrap((-2 - Tj));
                false -> Tj
            end,
            W2 = case ((Tj > J) orelse (al_truthy(PostP) andalso (Tj =:= J))) of
                true -> al_put(W1, Wk, al_cons(al_cons(avail, Lco), al_map_get_or(W1, Wk, nil)));
                false -> W1
            end,
            Iv = al_at(al_at(al_at(Af, 10), Bid), 6),
            W3 = xav_a64_csp_cold_watch(V, CmCold, Bid, Idx, J, Lc, Res, Lco, Iv, Ni, Al, W2),
            xav_a64_csp_watches(
                Af,
                Li,
                Hm,
                CmCold,
                al_cdr(Sites),
                xav_a64_csp_blk_watches(
                    Iv,
                    al_wrap((Idx + 1)),
                    Ni,
                    Hm,
                    Bid,
                    Idx,
                    J,
                    Tj,
                    Al,
                    xav_a64_csp_set_of((Res ++ Lc)),
                    W3
                ),
                Al,
                V,
                Cs,
                Gcs
            )
    end.

%% Watch point of a use at position `u` of block `bid` (hot range start `s0`) after the call at `j` (position `idx`):
%% `s0` when the use's range has code, else the start of the nearest earlier position's non-empty range after `j` (its
%% lowering merged into that code, which may read the value first), else `s0`.
% local
% -spec xav_a64_csp_use_point(map(), integer(), integer(), integer(), integer(), integer()) -> integer().
xav_a64_csp_use_point(Hm, Bid, U, Idx, J, S0) ->
    H = al_map_get_or(Hm, xav_a64_csp_pk(Bid, U), nil),
    case ((is_list(H) andalso H =/= []) andalso (al_nth(0, H) < al_nth(1, H))) of
        true -> case (al_nth(0, H) > J) of
            true -> al_nth(0, H);
            false -> S0
        end;
        false -> case (U =< al_wrap((Idx + 1))) of
            true -> S0;
            false -> P = xav_a64_csp_use_point(Hm, Bid, al_wrap((U - 1)), Idx, J, S0),
            case (P > J) of
                true -> P;
                false -> S0
            end
        end
    end.

%% Set of the constant values of `af`: `h.const` results and the one-operand identities of no variable (a constant `f64`
%% bit pattern), whose words the collector never moves, so they need no root and the register allocator rebuilds them at
%% their uses.
% local
% -spec xav_a64_csp_consts(list()) -> map().
xav_a64_csp_consts(Af) ->
    xav_list_fold(
        fun(M, B) -> xav_list_fold(
                fun(M2, Pi) -> Ds = al_nth(0, Pi),
                    case ((is_list(Ds) andalso Ds =/= []) andalso
                        al_null(al_cdr(Ds)) andalso
                        al_pairp(al_car(Ds)) andalso
                        al_null(xav_a64_csp_uses(Pi, nil)) andalso
                        ((al_nth(1, Pi) =:= "h.const") orelse al_truthy(xav_a64_csp_copy_op_p(al_nth(1, Pi))))) of
                        true -> al_put(M2, al_car(al_car(Ds)), xav_a64_csp_const_word(Pi));
                        false -> M2
                    end end,
                M,
                al_at(B, 3)
            ) end,
        #{},
        al_at(Af, 1)
    ).

%% Set of the value names state `st` holds (a register or frame word with its strong or weak token), nil: none.
% local
% -spec xav_a64_csp_held_names(any()) -> map().
xav_a64_csp_held_names(St) ->
    case (not (is_tuple(St) andalso element(1, St) =:= al_vec)) of
        true -> #{};
        false ->
            Add = fun(M, X) -> xav_list_fold(fun(M2, Nm) -> al_put(M2, Nm, true) end, M, xav_a64_csp_tnames(X)) end,
            al_map_fold(fun(M_1, K, X_1) -> Add(M_1, X_1) end, xav_list_fold(fun(M_2, R) -> Add(M_2, al_at(St, R)) end, #{}, xav_a64_csp_all_slots(63, nil)), al_at(St, 64))
    end.

%% Index of the first instruction of v[i, e) that ends a site scan (xav-a64-csp-site-cut-p), or -1: where the straight
%% line after a site call leaves it (code a pass duplicated after the call stays inside its owner's range).
% local
% -spec xav_a64_csp_first_cut(list(), integer(), integer()) -> integer().
xav_a64_csp_first_cut(V, I, E) ->
    case (I >= E) of
        true -> -1;
        false -> case al_truthy(xav_a64_csp_site_cut_p(al_at(V, I))) of
            true -> I;
            false -> xav_a64_csp_first_cut(V, al_wrap((I + 1)), E)
        end
    end.

%% End of the last non-empty hot range of block `bid` among its positions [0, i] (`best`: the largest so far), or -1.
% local
% -spec xav_a64_csp_blk_last_end(map(), integer(), integer(), integer()) -> integer().
xav_a64_csp_blk_last_end(Hm, Bid, I, Best) ->
    case (I < 0) of
        true -> Best;
        false ->
            H = al_map_get_or(Hm, xav_a64_csp_pk(Bid, I), nil),
            xav_a64_csp_blk_last_end(
                Hm,
                Bid,
                al_wrap((I - 1)),
                case ((is_list(H) andalso H =/= []) andalso
                    (al_nth(0, H) < al_nth(1, H)) andalso
                    (al_nth(1, H) > Best)) of
                    true -> al_nth(1, H);
                    false -> Best
                end
            )
    end.

%% `(vec af ranges)` of the imap section `im` under prepared module `prep`: the bound AIR function (nil for an AIR-free
%% dump or an `a64-aead-hw` leaf) and the range entries, or a diagnostic string.
% local
% -spec xav_a64_csp_bind_fn(list(), any(), any()) -> any().
xav_a64_csp_bind_fn(Prep, Im, Ds) ->
    Fnf = case al_pairp(al_cdr(Im)) of
        true -> al_nth(1, Im);
        false -> nil
    end,
    Named = ((is_list(Fnf) andalso Fnf =/= []) andalso
        (xav_a64_csp_head(Fnf) =:= "fn") andalso
        (xav_list_len(Fnf) =:= 2)),
    Nm = case al_truthy(Named) of
        true -> xav_a64_csp_atom(al_nth(1, Fnf));
        false -> ""
    end,
    Af = case al_truthy(Named) of
        true -> al_map_get_or(al_at(Prep, 2), Nm, nil);
        false -> nil
    end,
    case al_null(al_at(Prep, 1)) of
        true -> case (al_null(al_cdr(Im)) andalso (Ds =:= nil orelse Ds =:= [])) of
            true -> al_vec([nil, nil]);
            false -> "imap/def bindings in a dump without AIR-L"
        end;
        false -> case (not al_truthy(Named)) of
            true -> "csp-v1 imap does not name its AIR-L function";
            false -> case (Af =:= nil orelse Af =:= []) of
                true -> ("csp-v1 imap names no AIR-L function of the dump: " ++ Nm);
                false -> case al_truthy(xav_air_list_has_id_p(al_at(Af, 5), "a64-aead-hw")) of
                    true -> case (al_null(al_cdr(al_cdr(Im))) andalso (Ds =:= nil orelse Ds =:= [])) of
                        true -> al_vec([nil, nil]);
                        false -> "an a64-aead-hw leaf carries no AIR binding"
                    end;
                    false -> al_vec([Af, al_cdr(al_cdr(Im))])
                end
            end
        end
    end.

%% Diagnostic for the `(ev 1 ...)` element `ev` of entry `fent` over machine vector `v` (prepared module `prep`), or nil
%% when every csp-v1 record checks.
% -spec xav_a64_csp_check_ev(list(), list(), any(), list()) -> string() | nil.
xav_a64_csp_check_ev(Prep, Fent, Ev, V) ->
    Sec = case ((is_list(Ev) andalso Ev =/= []) andalso (xav_list_len(Ev) >= 3)) of
        true -> xav_a64_csp_find_sec(al_cdr(al_cdr(Ev)), nil);
        false -> "malformed evidence"
    end,
    OkShape = case (is_list(Sec) andalso Sec =/= []) of
        true ->
            case (xav_list_len(Sec) >= 7) of
                true ->
                    case al_truthy(fixnump(al_nth(1, Sec))) of
                        true ->
                            case al_truthy(fixnump(al_nth(2, Sec))) of
                                true ->
                                    ((al_nth(1, Sec) >= 0) andalso
                                        (al_nth(2, Sec) >= -1) andalso
                                        (xav_a64_csp_head(al_nth(3, Sec)) =:= "imap") andalso
                                        (xav_a64_csp_head(al_nth(4, Sec)) =:= "def") andalso
                                        (al_nth(5, Sec) =:= [use]) andalso
                                        (xav_a64_csp_head(al_nth(6, Sec)) =:= "calls"));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    case is_list(Sec) of
        true -> Sec;
        false -> case (not al_truthy(OkShape)) of
            true -> "malformed (csp-v1 N PEND (imap ...) (def ...) (use) (calls ...) site ...) section";
            false -> case (not al_null(xav_a64_csp_calls_shape_err(al_cdr(al_nth(6, Sec))))) of
                true -> xav_a64_csp_calls_shape_err(al_cdr(al_nth(6, Sec)));
                false -> case (not al_null(xav_a64_csp_sites_shape_err(xav_a64_csp_drop(Sec, 7)))) of
                    true -> xav_a64_csp_sites_shape_err(xav_a64_csp_drop(Sec, 7));
                    false -> case (not al_null(xav_a64_csp_def_shape_err(al_cdr(al_nth(4, Sec))))) of
                        true -> xav_a64_csp_def_shape_err(al_cdr(al_nth(4, Sec)));
                        false -> Bf = xav_a64_csp_bind_fn(Prep, al_nth(3, Sec), al_cdr(al_nth(4, Sec))),
                        case is_list(Bf) of
                            true -> Bf;
                            false -> case (not al_null(xav_a64_csp_imap_shape_err(al_at(Bf, 1)))) of
                                true -> xav_a64_csp_imap_shape_err(al_at(Bf, 1));
                                false -> xav_a64_csp_check_body(Prep, Fent, Sec, al_at(Bf, 0), al_at(Bf, 1), V)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Frame, binding and call checks of a well-formed csp-v1 section `sec` bound to `af` (nil: AIR-free).
% local
% -spec xav_a64_csp_check_body(list(), list(), list(), any(), list(), list()) -> string() | nil.
xav_a64_csp_check_body(Prep, Fent, Sec, Af, Es, V) ->
    N = al_len(V),
    Nn = al_nth(1, Sec),
    Fr = xav_a64_csp_frame(V),
    Cm = xav_a64_csp_calls_map(al_cdr(al_nth(6, Sec)), #{}),
    Sm = xav_a64_csp_sites_map(xav_a64_csp_drop(Sec, 7), #{}),
    case (not ((al_car(Fr) =:= Nn) andalso (al_cdr(Fr) =:= al_nth(2, Sec)))) of
        true -> ("csp-v1 frame (N " ++ al_str(Nn) ++ ", PEND " ++ al_str(al_nth(2, Sec)) ++ ") differs from the prologue (N " ++ al_str(al_car(Fr)) ++ ", PEND " ++ al_str(al_cdr(Fr)) ++ ")");
        false -> case ((Nn > 0) andalso (not (al_nth(1, Fent) =:= Nn))) of
            true -> ("csp-v1 N " ++ al_str(Nn) ++ " differs from the entry's counted slots " ++ al_str(al_nth(1, Fent)));
            false -> case is_list(Cm) of
                true -> Cm;
                false -> case is_list(Sm) of
                    true -> Sm;
                    false -> case (Af =:= nil orelse Af =:= []) of
                        true -> xav_a64_csp_check_full(Prep, nil, V, Cm, Sm, nil, al_cdr(al_nth(4, Sec)), Nn, Fent);
                        false -> {values, E1, B} = xav_a64_csp_imap_check(Es, Af, V),
                        case (not (E1 =:= nil orelse E1 =:= [])) of
                            true -> E1;
                            false -> xav_a64_csp_check_full(Prep, Af, V, Cm, Sm, B, al_cdr(al_nth(4, Sec)), Nn, Fent)
                        end
                    end
                end
            end
        end
    end.

%% Call inventory, eligibility, def anchors and the site and token checks of an entry (`af` nil: AIR-free). Every
%% AIR-bearing function takes the full binding (no binding-free fallback): an imap, call or def record the machine code
%% does not match is a rejection.
% local
% -spec xav_a64_csp_check_full(list(), any(), list(), map(), map(), any(), list(), integer(), list()) -> string() | nil.
xav_a64_csp_check_full(Prep, Af, V, Cm, Sm, B, Ds, Nn, Fent) ->
    N = al_len(V),
    Ov = case (is_tuple(B) andalso element(1, B) =:= al_vec) of
        true -> al_at(B, 0);
        false -> al_apply(vec, xav_a64_csp_nils(N, nil))
    end,
    {values, E2, Bound} = xav_a64_csp_calls_loop(Prep, Af, V, 0, N, Cm, Ov, 0, #{}),
    Sp = xav_a64_csp_spans(V, 0, N, nil, nil, nil, nil),
    E2m = case ((E2 =:= nil orelse E2 =:= []) andalso (is_tuple(Af) andalso element(1, Af) =:= al_vec)) of
        true -> xav_a64_csp_missing_calls(Prep, Af, V, al_at(B, 1), al_at(B, 2), Bound, 0);
        false -> nil
    end,
    case (not (E2 =:= nil orelse E2 =:= [])) of
        true -> E2;
        false -> case (not (E2m =:= nil orelse E2m =:= [])) of
            true -> E2m;
            false -> case ((is_tuple(Af) andalso element(1, Af) =:= al_vec) andalso
                al_truthy(xav_a64_csp_elig_err(Prep, Af, Cm, Sm, Bound, Ov))) of
                true -> xav_a64_csp_elig_err(Prep, Af, Cm, Sm, Bound, Ov);
                false -> case al_truthy(xav_a64_csp_sites_loop(V, Sp, 0, N, Nn, Sm, 0, Cm, xav_a64_csp_ordinary(Prep, Af, Cm))) of
                    true -> xav_a64_csp_sites_loop(V, Sp, 0, N, Nn, Sm, 0, Cm, xav_a64_csp_ordinary(Prep, Af, Cm));
                    false -> case (Af =:= nil orelse Af =:= []) of
                        true -> xav_a64_csp_tokens(Prep, nil, V, Cm, Sm, nil, #{}, #{}, Nn, Fent, Sp, #{});
                        false -> {values, E3, Dm, Al} = xav_a64_csp_defs_check(Af, V, Ov, Bound, Sp, Ds, al_at(B, 1), Cm),
                        case (not (E3 =:= nil orelse E3 =:= [])) of
                            true -> E3;
                            false -> xav_a64_csp_tokens(Prep, Af, V, Cm, Sm, B, Bound, Dm, Nn, Fent, Sp, Al)
                        end
                    end
                end
            end
        end
    end.

%% Map `j -> raw roots` over the safepoint calls of `cm` with an AIR owner in `ov`: the identity-class roots (`eqv`)
%% whose members live across the owner's instruction are all raw (an `l.val.bits` copy of a `val`, no `val` member) or
%% whose class is pointer-free anywhere (a `b1` or a fixnum, mapped to `b1` in the GC names `gcs`): the call leaves
%% their words alone (xav-a64-csp-stale).
% local
% -spec xav_a64_csp_raw_roots(list(), map(), list(), map(), map()) -> map().
xav_a64_csp_raw_roots(Af, Cm, Ov, Eqv, Gcs) ->
    Li = xav_a64_csp_live_in(Af),
    Pf = al_map_fold(fun(A, Nm, Ty) -> case al_truthy(member(al_map_get_or(Gcs, xav_a64_csp_root(Eqv, Nm, 16), nil), [b1, tag0])) of
        true -> al_put(A, Nm, true);
        false -> A
    end end, #{}, al_at(Af, 3)),
    al_map_fold(fun(M, J, R) -> Ow = case ((J >= 0) andalso (J < al_len(Ov))) of
        true -> al_at(Ov, J);
        false -> nil
    end,
    case ((is_tuple(Ow) andalso element(1, Ow) =:= al_vec) andalso (al_nth(2, R) =:= 1)) of
        true ->
            Ty_1 = xav_list_fold(
                fun(T1, Nm_1) -> Rt = xav_a64_csp_root(Eqv, Nm_1, 16),
                    case (al_map_get_or(T1, Rt, "") =:= "val") of
                        true -> T1;
                        false -> al_put(T1, Rt, al_map_get_or(al_at(Af, 3), Nm_1, "val"))
                    end end,
                #{},
                xav_a64_csp_live_across(Af, Li, al_at(Ow, 0), al_at(Ow, 1))
            ),
            al_put(M, J, al_map_fold(fun(A_1, Rt_1, T2) -> case ((T2 =:= "val") andalso (not al_truthy(member(al_map_get_or(Gcs, Rt_1, nil), [b1, tag0])))) of
        true -> A_1;
        false -> al_put(A_1, Rt_1, true)
    end end, Pf, Ty_1));
        false -> M
    end end, #{}, Cm).

%% Spec list `((v . root) ...)` / `((k . word) ...)` for one `l.select` arm `arg`, or `'skip` for non-scalar constants.
% local
% -spec xav_a64_csp_lsel_arm_specs(any(), map(), map()) -> any().
xav_a64_csp_lsel_arm_specs(Arg, Eqv, Consts) ->
    case (Arg =:= nil orelse Arg =:= []) of
        true -> [al_cons(k, 7)];
        false -> case (Arg =:= true) of
            true -> [al_cons(k, 15)];
            false -> case is_atom(Arg) of
                true -> V = xav_a64_csp_atom(Arg),
                R = xav_a64_csp_root(Eqv, V, 16),
                case maps:is_key(V, Consts) of
                    true ->
                        Cw = maps:get(V, Consts, nil),
                        case al_truthy(fixnump(Cw)) of
                            true -> [al_cons(v, R), al_cons(k, Cw)];
                            false -> skip
                        end;
                    false -> [al_cons(v, R)]
                end;
                false -> case ((is_list(Arg) andalso Arg =/= []) andalso
                    (xav_a64_csp_head(Arg) =:= "i") andalso
                    al_truthy(fixnump(al_nth(1, Arg)))) of
                    true -> [al_cons(k, al_wrap((al_nth(1, Arg) bsl 3)))];
                    false -> skip
                end
            end
        end
    end.

%% Map `root -> arm-specs` for heap-pointer `val`-typed `l.select` instructions in `af` with trackable arm operands.
% local
% -spec xav_a64_csp_lsel_map(list(), map(), map(), map()) -> map().
xav_a64_csp_lsel_map(Af, Eqv, Gcs, Consts) ->
    xav_list_fold(
        fun(M, B) -> xav_list_fold(
                fun(M2, Pi) -> Ds = al_nth(0, Pi),
                    Args = al_nth(2, Pi),
                    case ((al_nth(1, Pi) =:= "l.select") andalso
                        (is_list(Ds) andalso Ds =/= []) andalso
                        al_null(al_cdr(Ds)) andalso
                        (xav_list_len(Args) =:= 3)) of
                        true ->
                            Rt = xav_a64_csp_root(Eqv, al_car(al_car(Ds)), 16),
                            case (not al_truthy(member(al_map_get_or(Gcs, Rt, nil), [true, tag0]))) of
                                true -> M2;
                                false ->
                                    S1 = xav_a64_csp_lsel_arm_specs(al_nth(1, Args), Eqv, Consts),
                                    S2 = xav_a64_csp_lsel_arm_specs(al_nth(2, Args), Eqv, Consts),
                                    case ((S1 =:= skip) orelse (S2 =:= skip)) of
                                        true -> M2;
                                        false -> al_put(M2, Rt, (S1 ++ S2))
                                    end
                            end;
                        false -> M2
                    end end,
                M,
                al_at(B, 3)
            ) end,
        #{},
        al_at(Af, 1)
    ).

%% Refine `r` (and unmodified inputs of a preceding `orr-r`, skipping pure stores) to tag0, honoring GPR write mask `wr`.
% local
% -spec xav_a64_csp_refine_tag0_pair_wr(list(), list(), integer(), integer(), integer(), integer(), map()) -> list().
xav_a64_csp_refine_tag0_pair_wr(St, V, Ps, Idx, R, Wr, Gcs) ->
    S1 = xav_a64_csp_refine_tag0(St, R, Gcs),
    J0 = case ((Idx > al_wrap((Ps + 1))) andalso
        al_truthy(member(al_car(al_at(V, al_wrap((Idx - 1)))), ['stur-x', 'str-x', 'stp-off']))) of
        true -> al_wrap((Idx - 2));
        false -> al_wrap((Idx - 1))
    end,
    case (J0 >= Ps) of
        true ->
            P2 = al_at(V, J0),
            case ((al_car(P2) =:= 'orr-r') andalso
                (xav_i1(P2) =:= R) andalso
                al_truthy(fixnump(xav_i2(P2))) andalso
                al_truthy(fixnump(xav_i3(P2)))) of
                true ->
                    A = xav_i2(P2),
                    B = xav_i3(P2),
                    S2 = case ((A >= 0) andalso (A < 31) andalso ((Wr band xav_bit(A)) =:= 0)) of
                        true -> xav_a64_csp_refine_tag0(S1, A, Gcs);
                        false -> S1
                    end,
                    case ((B >= 0) andalso (B < 31) andalso ((Wr band xav_bit(B)) =:= 0)) of
                        true -> xav_a64_csp_refine_tag0(S2, B, Gcs);
                        false -> S2
                    end;
                false -> S1
            end;
        false -> S1
    end.

%% Scan backward in basic block `v[ps, idx]` for `(and-bm r src 0 2)` defining `r` before a zero-branch on `r`,
%% tracking GPRs written after the candidate in `wr` (stopping on calls or any other write to `r`); if found and
%% `src` was not overwritten in `(idx, branch)`, refine `src` (and unmodified `orr-r` inputs) to `tag0`.
% local
% -spec xav_a64_csp_refine_and_bm_zero(list(), list(), integer(), integer(), integer(), integer(), map()) -> list().
xav_a64_csp_refine_and_bm_zero(St, V, Ps, Idx, R, Wr, Gcs) ->
    case ((Idx < Ps) orelse (R < 0) orelse (R >= 31)) of
        true -> St;
        false ->
            Ins = al_at(V, Idx),
            Op = al_car(Ins),
            case al_truthy(member(Op, [bl, blr, hvc, smc, svc])) of
                true -> St;
                false -> case ((Op =:= 'and-bm') andalso
                    (xav_i1(Ins) =:= R) andalso
                    al_truthy(fixnump(xav_i2(Ins))) andalso
                    (xav_i3(Ins) =:= 0) andalso
                    (xav_i4(Ins) =:= 2)) of
                    true -> Src = xav_i2(Ins),
                    case ((Src >= 0) andalso (Src < 31) andalso ((Wr band xav_bit(Src)) =:= 0)) of
                        true -> xav_a64_csp_refine_tag0_pair_wr(St, V, Ps, Idx, Src, Wr, Gcs);
                        false -> St
                    end;
                    false -> Wm = xav_a64_gpr_write_mask(Ins),
                    case (not ((Wm band xav_bit(R)) =:= 0)) of
                        true -> St;
                        false -> xav_a64_csp_refine_and_bm_zero(St, V, Ps, al_wrap((Idx - 1)), R, (Wr bor Wm), Gcs)
                    end
                end
            end
    end.

%% Token abstract interpretation entry point (A-CSP-2..6) for one entry.
% local
% -spec xav_a64_csp_tokens(list(), any(), list(), map(), map(), any(), map(), map(), integer(), list(), list(), map()) -> string() | nil.
xav_a64_csp_tokens(Prep, Af, V, Cm, Sm, B, Bound, Dm, Nn, Fent, Sp, Al) ->
    N = al_len(V),
    Ov = case (is_tuple(B) andalso element(1, B) =:= al_vec) of
        true -> al_at(B, 0);
        false -> al_apply(vec, xav_a64_csp_nils(N, nil))
    end,
    Cfg = xav_a64_csp_cfg(
        V,
        case (xav_list_len(Fent) >= 6) of
            true -> al_nth(5, Fent);
            false -> nil
        end
    ),
    Nb = al_len(al_at(Cfg, 0)),
    Facts = al_map_fold(fun(M, J, R) -> al_put(M, J, xav_a64_csp_call_fact(Af, R)) end, #{}, Cm),
    Eqv = xav_a64_csp_eqv(Af, Al),
    Gcs = xav_a64_csp_gc_names(Eqv, Af, al_at(Prep, 7)),
    Consts = case (is_tuple(Af) andalso element(1, Af) =:= al_vec) of
        true -> xav_a64_csp_consts(Af);
        false -> #{}
    end,
    Cdm0 = xav_a64_csp_canon_defs(
        case maps:is_key(-2, Dm) of
            true -> maps:remove(-2, Dm);
            false -> Dm
        end,
        Eqv
    ),
    Cdm = case (is_tuple(Af) andalso element(1, Af) =:= al_vec) of
        true -> xav_a64_csp_dup_val_defs(Af, V, Ov, Eqv, Cdm0, 0, N);
        false -> Cdm0
    end,
    Smap = case (is_tuple(Af) andalso element(1, Af) =:= al_vec) of
        true -> xav_a64_csp_lsel_map(Af, Eqv, Gcs, Consts);
        false -> #{}
    end,
    Cx0 = al_vec([
        Cdm,
        Facts,
        case (is_tuple(Af) andalso element(1, Af) =:= al_vec) of
            true -> al_at(Af, 3);
            false -> nil
        end,
        Nn,
        #{},
        case (is_tuple(Af) andalso element(1, Af) =:= al_vec) of
            true -> xav_a64_csp_raw_roots(Af, Cm, Ov, Eqv, Gcs);
            false -> #{}
        end,
        Gcs,
        Smap
    ]),
    Li = case (is_tuple(Af) andalso element(1, Af) =:= al_vec) of
        true -> xav_a64_csp_live_in(Af);
        false -> nil
    end,
    Ax = al_vec([
        Af,
        case (is_tuple(Af) andalso element(1, Af) =:= al_vec) of
            true -> xav_a64_csp_param_ren(al_at(Af, 4), 0, 0, nil, Eqv);
            false -> nil
        end,
        Ov,
        Eqv,
        case (is_tuple(B) andalso element(1, B) =:= al_vec) of
            true -> al_at(B, 1);
            false -> #{}
        end,
        V,
        al_map_get_or(Dm, -2, #{}),
        case (is_tuple(Af) andalso element(1, Af) =:= al_vec) of
            true -> xav_a64_csp_param_tc(al_at(Af, 4), 0, 0, 0, nil, Eqv);
            false -> nil
        end,
        Gcs,
        Consts,
        Li
    ]),
    Bstart = case (is_tuple(B) andalso element(1, B) =:= al_vec) of
        true -> xav_a64_csp_dup_starts(Ov, 1, N, xav_a64_csp_bstarts(Af, al_at(B, 1)));
        false -> #{}
    end,
    Fx0 = xav_a64_csp_fix(V, Cfg, Cx0, Ax, Bstart, [0], #{}, #{}, xav_a64_csp_fix_sweeps()),
    Sg = case (is_tuple(Fx0) andalso element(1, Fx0) =:= al_vec) of
        true -> xav_a64_csp_move_names(V, Cfg, al_at(Fx0, 0), Cx0, Ax, Bstart);
        false -> #{}
    end,
    Cx = case (al_len(Sg) =:= 0) of
        true -> Cx0;
        false -> al_put(Cx0, 4, Sg)
    end,
    Fx = case (al_len(Sg) =:= 0) of
        true -> Fx0;
        false -> xav_a64_csp_fix(V, Cfg, Cx, Ax, Bstart, [0], #{}, #{}, xav_a64_csp_fix_sweeps())
    end,
    Sites = case (is_tuple(Fx) andalso element(1, Fx) =:= al_vec) of
        true ->
            al_map_fold(fun(Acc, J_1, R_1) -> Ow = al_at(Ov, J_1),
    case ((is_tuple(Ow) andalso element(1, Ow) =:= al_vec) andalso (al_nth(2, R_1) =:= 1)) of
        true ->
            al_cons([
    J_1,
    al_at(Ow, 0),
    al_at(Ow, 1),
    xav_a64_csp_held_names(xav_a64_csp_state_at(V, Cfg, al_at(Fx, 0), Cx, Ax, Bstart, J_1))
], Acc);
        false -> Acc
    end end, nil, Cm);
        false -> nil
    end,
    Watch = case (is_tuple(Af) andalso element(1, Af) =:= al_vec) of
        true -> xav_a64_csp_watches(Af, Li, al_at(B, 1), al_at(B, 2), Sites, #{}, Eqv, V, al_at(Ax, 9), Gcs);
        false -> #{}
    end,
    K = al_vec([Nn, xav_a64_csp_pro_map(V, 0, N, nil, -1, -1), V, Cx, Watch]),
    case (not (is_tuple(Fx) andalso element(1, Fx) =:= al_vec)) of
        true -> "the token fixpoint does not converge";
        false ->
            xav_a64_csp_check_blks(
                V,
                Cfg,
                al_at(Fx, 0),
                Cx,
                Ax,
                Bstart,
                al_vec([
                    Nn,
                    al_at(K, 1),
                    V,
                    al_at(Cx, 2),
                    Watch,
                    case (is_tuple(Af) andalso element(1, Af) =:= al_vec) of
                        true -> al_at(Ax, 8);
                        false -> #{}
                    end,
                    al_at(Ax, 6),
                    case (is_tuple(Af) andalso element(1, Af) =:= al_vec) of
                        true ->
                            xav_list_fold(
                                fun(M_1, P) -> al_put(M_1, xav_a64_csp_root(Eqv, al_car(P), 16), true) end,
                                #{},
                                al_at(Af, 4)
                            );
                        false -> #{}
                    end
                ]),
                0,
                Nb
            )
    end.

%% Fresh-word names `J -> ((fresh . token) ...)` from the def anchors on register moves and frame reloads (first
%% fixpoint `ins`): the fresh word `(i . n)` an anchored copy copies is the anchored value's word wherever it flows (its instruction `J = n / 64`
%% computes it), so the second fixpoint names it where `J` writes it (xav-a64-csp-step).
% local
% -spec xav_a64_csp_move_names(list(), list(), list(), list(), list(), map()) -> map().
xav_a64_csp_move_names(V, Cfg, Ins, Cx, Ax, Bstart) ->
    al_map_fold(fun(M, J, Ws) -> Op = al_car(al_at(V, J)),
    St = case al_truthy(member(
        Op,
        ['mov-rr', 'fmov-dd', 'v-mov', 'fmov-xd', 'fmov-dx', 'ldur-x', 'ldr-x', 'ldur-d', 'ldr-d']
    )) of
        true -> xav_a64_csp_state_at(V, Cfg, Ins, Cx, Ax, Bstart, J);
        false -> nil
    end,
    T0 = case (St =:= nil orelse St =:= []) of
        true -> nil;
        false ->
            xav_a64_csp_copy_src(
                St,
                al_at(V, J),
                case (is_list(Ws) andalso Ws =/= []) of
                    true -> al_car(al_cdr(al_car(Ws)));
                    false -> -1
                end
            )
    end,
    case ((is_list(T0) andalso T0 =/= []) andalso
        (al_car(T0) =:= i) andalso
        (is_list(Ws) andalso Ws =/= [])) of
        true ->
            Jj = (al_cdr(T0) bsr 6),
            al_put(M, Jj, al_cons(al_cons(T0, al_car(al_car(Ws))), al_map_get_or(M, Jj, nil)));
        false -> M
    end end, #{}, al_at(Cx, 0)).

%% The state just before instruction `j` (its block's fixpoint in-state run up to `j`), or nil when unreached.
% local
% -spec xav_a64_csp_state_at(list(), list(), list(), list(), list(), map(), integer()) -> any().
xav_a64_csp_state_at(V, Cfg, Ins, Cx, Ax, Bstart, J) ->
    B = al_at(al_at(Cfg, 2), J),
    S0 = case (B =:= nil orelse B =:= []) of
        true -> nil;
        false -> al_at(Ins, B)
    end,
    case (S0 =:= nil orelse S0 =:= []) of
        true -> nil;
        false -> xav_a64_csp_run_blk(V, al_at(al_at(Cfg, 0), B), J, S0, Cx, Ax, Bstart, al_at(al_at(Cfg, 0), B))
    end.

%% Mark `call`/`call.u`/`call.rt` destination lanes `dsts[i]` whose lane `i < 8` is proven fixnum in `air-fix` / `rt-fix` as `tag0`.
% local
% -spec xav_a64_csp_call_tag0(map(), list(), integer(), integer(), map()) -> map().
xav_a64_csp_call_tag0(Eqv, Dsts, I, Cm, M) ->
    case ((not (is_list(Dsts) andalso Dsts =/= [])) orelse (I >= 8) orelse (Cm =:= 0)) of
        true -> M;
        false ->
            D = al_car(Dsts),
            Hit = ((is_list(D) andalso D =/= []) andalso
                is_list(al_car(D)) andalso
                (al_cdr(D) =:= "val") andalso
                (not ((Cm band xav_bit(I)) =:= 0))),
            xav_a64_csp_call_tag0(
                Eqv,
                al_cdr(Dsts),
                al_wrap((I + 1)),
                Cm,
                case al_truthy(Hit) of
                    true -> al_put(M, xav_a64_csp_root(Eqv, al_car(D), 16), tag0);
                    false -> M
                end
            )
    end.

%% GC-safe value names of xav-a64-csp-gc-safe-p: the `val` identity-class roots (xav-a64-csp-val-roots), every `b1`
%% value (0, or 1: a tag-1 word into page 0, outside every heap; mapped to `b1`) and the root of every class holding an
%% `l.fix.word` of a tag-0 word, a verified-GFP fixnum call result (`air-fix`), or a declared fixnum (xav-a64-csp-fix-names).
% local
% -spec xav_a64_csp_gc_names(map(), any(), map()) -> map().
xav_a64_csp_gc_names(Eqv, Af, AirFix) ->
    case (is_tuple(Af) andalso element(1, Af) =:= al_vec) of
        true ->
            xav_a64_csp_tag0_prop(
                Af,
                Eqv,
                xav_a64_csp_entry_fix_names(
                    Af,
                    Eqv,
                    0,
                    16,
                    xav_list_fold(
                        fun(M, B) -> xav_list_fold(
                                fun(M2, Pi) -> Op = al_nth(1, Pi),
                                    Dsts = al_nth(0, Pi),
                                    case ((is_list(Dsts) andalso Dsts =/= []) andalso
                                        al_pairp(al_car(Dsts)) andalso
                                        (((Op =:= "l.fix.word") andalso al_truthy(xav_air_clauses_has_attr_p(al_nth(3, Pi), "tag0"))) orelse
                                            al_truthy(xav_a64_csp_air_tag0_p(Pi)))) of
                                        true -> al_put(M2, xav_a64_csp_root(Eqv, al_car(al_car(Dsts)), 16), tag0);
                                        false -> case ((is_list(Dsts) andalso Dsts =/= []) andalso al_truthy(member(Op, ["call", "call.u"]))) of
                                            true -> Cm = al_map_get_or(AirFix, xav_a64_csp_callee(al_nth(2, Pi)), 0),
                                            case (Cm > 0) of
                                                true -> xav_a64_csp_call_tag0(Eqv, Dsts, 0, Cm, M2);
                                                false -> M2
                                            end;
                                            false -> case ((is_list(Dsts) andalso Dsts =/= []) andalso
                                                (Op =:= "call.rt") andalso
                                                al_truthy(xav_a64_gc_rt_fix_ret_p(xav_a64_csp_callee(al_nth(2, Pi))))) of
                                                true -> xav_a64_csp_call_tag0(Eqv, Dsts, 0, 1, M2);
                                                false -> M2
                                            end
                                        end
                                    end end,
                                M,
                                al_at(B, 3)
                            ) end,
                        al_map_fold(fun(M_1, Nm, X) -> al_put(M_1, xav_a64_csp_root(Eqv, Nm, 16), tag0) end, al_map_fold(fun(M_2, Nm_1, Ty) -> case (Ty =:= "b1") of
                                true -> al_put(M_2, Nm_1, b1);
                                false -> M_2
                            end end, xav_a64_csp_val_roots(Eqv, al_at(Af, 3)), al_at(Af, 3)), al_at(Af, 11)),
                        al_at(Af, 1)
                    )
                ),
                3
            );
        false -> #{}
    end.

%% Token names a GC slot may hold: the identity-class root (xav-a64-csp-eqv) of every `val`-typed value (an
%% `l.fix.word` of a tag-0 word or a re-typing copy reuses its operand's bits).
% local
% -spec xav_a64_csp_val_roots(map(), any()) -> map().
xav_a64_csp_val_roots(Eqv, Vt) ->
    case is_map(Vt) of
        true ->
            al_map_fold(fun(M, Nm, Ty) -> case (Ty =:= "val") of
        true -> al_put(M, xav_a64_csp_root(Eqv, Nm, 16), true);
        false -> M
    end end, #{}, Vt);
        false -> #{}
    end.

%% Identity classes of `af`: every destination of a one-operand identity instruction (xav-a64-csp-copy-op-p, or
%% `l.fix.word` of a tag-0 word) maps to its operand, extended with the producer's copy bindings `al`; a value's
%% class root (xav-a64-csp-root) names its token.
% local
% -spec xav_a64_csp_eqv(any(), map()) -> map().
xav_a64_csp_eqv(Af, Al) ->
    case (not (is_tuple(Af) andalso element(1, Af) =:= al_vec)) of
        true -> Al;
        false ->
            xav_list_fold(
                fun(M, B) -> xav_list_fold(
                        fun(M2, Pi) -> Vs = xav_a64_csp_uses(Pi, nil),
                            case (al_pairp(al_nth(0, Pi)) andalso
                                al_null(al_cdr(al_nth(0, Pi))) andalso
                                (xav_list_len(Vs) =:= 1) andalso
                                (al_truthy(xav_a64_csp_copy_op_p(al_nth(1, Pi))) orelse
                                    ((al_nth(1, Pi) =:= "l.fix.word") andalso
                                        al_truthy(xav_air_clauses_has_attr_p(al_nth(3, Pi), "tag0"))))) of
                                true -> al_put(M2, al_car(al_car(al_nth(0, Pi))), al_car(Vs));
                                false -> M2
                            end end,
                        M,
                        al_at(B, 3)
                    ) end,
                Al,
                al_at(Af, 1)
            )
    end.

%% Def map `dm` (`j -> ((name slot strong-p) ...)`) as the token writes `j -> ((token slot . root-p) ...)`: `(v . ROOT)` for an
%% anchor inside its instruction's own range, the weak `(w . ROOT)` for one in a neighbour its lowering merged into (a
%% weak token proves availability but carries no type), ROOT the name's identity-class root.
% local
% -spec xav_a64_csp_canon_defs(map(), map()) -> map().
xav_a64_csp_canon_defs(Dm, Eqv) ->
    al_map_fold(fun(M, J, Ws) -> al_put(M, J, xav_list_fold(
    fun(A, W) -> al_cons([al_cons(case al_truthy(al_nth(2, W)) of
        true -> v;
        false -> w
    end, xav_a64_csp_root(Eqv, al_nth(0, W), 16)) | al_cons(al_nth(1, W), (xav_a64_csp_root(Eqv, al_nth(0, W), 16) =:= al_nth(0, W)))], A) end,
    nil,
    Ws
)) end, #{}, Dm).

%% True when anchor index `j` lies inside the own hot range of the AIR position `ds` = `(bid idx pos)` and the next
%% position of the block has code of its own (an empty next range means a two-instruction fusion whose code, owned by
%% this position, computes the next instruction's result: the binding is then weak).
% local
% -spec xav_a64_csp_in_own_p(map(), list(), integer()) -> boolean().
xav_a64_csp_in_own_p(Hm, Ds, J) ->
    H = al_map_get_or(Hm, xav_a64_csp_pk(al_nth(0, Ds), al_nth(1, Ds)), nil),
    H2 = al_map_get_or(Hm, xav_a64_csp_pk(al_nth(0, Ds), al_wrap((al_nth(1, Ds) + 1))), nil),
    ((is_list(H) andalso H =/= []) andalso
        (J >= al_nth(0, H)) andalso
        (J < al_nth(1, H)) andalso
        (not ((is_list(H2) andalso H2 =/= []) andalso (al_nth(0, H2) =:= al_nth(1, H2))))).

%% True when some value of the live set `live` has `nm` as its alias root.
% local
% -spec xav_a64_csp_live_root_p(map(), map(), string()) -> boolean().
xav_a64_csp_live_root_p(Live, Al, Nm) ->
    al_map_fold(fun(Acc, K, X) -> case Acc of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (xav_a64_csp_root(Al, K, 16) =:= Nm)
    end end, nil, Live).

%% `(g f sp-p)` call fact of call record `r`: result registers kept fresh (one GPR and one FP result for a single-result
%% AIR call, all eight of each otherwise) and whether the call is a safepoint.
% local
% -spec xav_a64_csp_call_fact(any(), list()) -> list().
xav_a64_csp_call_fact(Af, R) ->
    O = al_nth(1, R),
    case ((is_tuple(Af) andalso element(1, Af) =:= al_vec) andalso (xav_a64_csp_head(O) =:= "air")) of
        true ->
            Pi = xav_a64_csp_air_ins(Af, al_nth(1, O), al_nth(2, O)),
            case ((is_list(Pi) andalso Pi =/= []) andalso (xav_list_len(al_nth(0, Pi)) =< 1)) of
                true -> [1, 1, (al_nth(2, R) =:= 1)];
                false -> [8, 8, (al_nth(2, R) =:= 1)]
            end;
        false -> [8, 8, (al_nth(2, R) =:= 1)]
    end.

%% Root of value name `nm` through the alias map `al` (at most 16 steps).
% local
% -spec xav_a64_csp_root(map(), string(), integer()) -> string().
xav_a64_csp_root(Al, Nm, K) ->
    case ((K =< 0) orelse (not maps:is_key(Nm, Al))) of
        true -> Nm;
        false -> xav_a64_csp_root(Al, maps:get(Nm, Al, nil), al_wrap((K - 1)))
    end.

%% `m` with the start of every duplicate run of the owners ov[j, n) (an instruction owned by a `dup` range whose
%% predecessor is no duplicate of the same block) mapped to its block: control entering the copy enters that block (its
%% edge renames apply there, a pass placed the copy after other code without a label).
% local
% -spec xav_a64_csp_dup_starts(list(), integer(), integer(), map()) -> map().
xav_a64_csp_dup_starts(Ov, J, N, M) ->
    case (J >= N) of
        true -> M;
        false ->
            O = al_at(Ov, J),
            P = al_at(Ov, al_wrap((J - 1))),
            xav_a64_csp_dup_starts(
                Ov,
                al_wrap((J + 1)),
                N,
                case ((is_tuple(O) andalso element(1, O) =:= al_vec) andalso
                    (al_at(O, 2) =:= "dup") andalso
                    (not ((is_tuple(P) andalso element(1, P) =:= al_vec) andalso
                        (al_at(P, 2) =:= "dup") andalso
                        (al_at(P, 0) =:= al_at(O, 0)))) andalso
                    (not maps:is_key(J, M))) of
                    true -> al_put(M, J, al_at(O, 0));
                    false -> M
                end
            )
    end.

%% Map `index -> bid` of the start of every AIR block whose hot ranges hold code (the rename points of the token pass).
% local
% -spec xav_a64_csp_bstarts(list(), map()) -> map().
xav_a64_csp_bstarts(Af, Hm) ->
    xav_list_fold(
        fun(M, B) -> Bid = al_at(B, 0),
            H0 = al_map_get_or(Hm, xav_a64_csp_pk(Bid, 0), nil),
            Ht = al_map_get_or(Hm, xav_a64_csp_pk(Bid, al_len(al_at(B, 6))), nil),
            case ((is_list(H0) andalso H0 =/= []) andalso
                (is_list(Ht) andalso Ht =/= []) andalso
                (al_nth(0, H0) < al_nth(1, Ht)) andalso
                (not maps:is_key(al_nth(0, H0), M))) of
                true -> al_put(M, al_nth(0, H0), Bid);
                false -> M
            end end,
        #{},
        al_at(Af, 1)
    ).

%% Check one verified AArch64 MIR entry `fent` (instruction vector `imap`, liveness CFG `cfg` or nil) against the cold
%% safepoint rules under the prepared dump module `lmod` (xav-a64-csp-prep): (values ok msg). A `-v2` dump rejects an
%% entry without its 7th evidence element before this shard runs, and a `-v1` dump reaches it only with `--legacy-dump`.
% -spec xav_a64_csp_check(list(), any(), any(), any()) -> {boolean(), string()}.
xav_a64_csp_check(Fent, Imap, Cfg, Lmod) ->
    case (not (xav_list_len(Fent) =:= 7)) of
        true -> {values, true, "OK"};
        false ->
            Prep = case ((is_tuple(Lmod) andalso element(1, Lmod) =:= al_vec) andalso
                (al_len(Lmod) > 1) andalso
                (al_at(Lmod, 0) =:= 'csp-prep')) of
                true -> Lmod;
                false -> xav_a64_csp_prep(Lmod, nil, nil)
            end,
            Ev = al_nth(6, Fent),
            case (al_truthy(al_at(Prep, 4)) andalso
                (is_list(Ev) andalso Ev =/= []) andalso
                (xav_list_len(Ev) >= 3) andalso
                (xav_a64_csp_find_sec(al_cdr(al_cdr(Ev)), nil) =:= "evidence lacks its (csp-v1 ...) section")) of
                true -> {values, true, "OK"};
                false ->
                    Err = xav_a64_csp_check_ev(
                        Prep,
                        Fent,
                        Ev,
                        case (is_tuple(Imap) andalso element(1, Imap) =:= al_vec) of
                            true -> Imap;
                            false -> al_apply(vec, al_nth(4, Fent))
                        end
                    ),
                    case (Err =:= nil orelse Err =:= []) of
                        true -> {values, true, "OK"};
                        false -> {values, nil, (al_str(al_nth(0, Fent)) ++ ": [A-CSP] " ++ Err)}
                    end
            end
    end.

%% Lexicographical `<` on two strings for canonical 2-way Tier-2 phi tokens.
% local
% -spec xav_t2_phi_lt_loop(string(), string(), integer(), integer(), integer()) -> boolean().
xav_t2_phi_lt_loop(A, B, I, Na, Nb) ->
    case (I >= Na) of
        true -> (Na < Nb);
        false -> case (I >= Nb) of
            true -> nil;
            false -> Ca = al_at(A, I),
            Cb = al_at(B, I),
            case (Ca < Cb) of
                true -> true;
                false -> case (Ca > Cb) of
                    true -> nil;
                    false -> xav_t2_phi_lt_loop(A, B, al_wrap((I + 1)), Na, Nb)
                end
            end
        end
    end.

%% True when `tok` is a non-nested Tier-2 base token (`param:*` or `call:*`) eligible for 2-way loop-phi joining.
% -spec xav_t2_phi_base_p(any()) -> boolean().
xav_t2_phi_base_p(Tok) ->
    case is_list(Tok) of
        true ->
            case xav_str_starts_with_p(Tok, "param:") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xav_str_starts_with_p(Tok, "call:")
            end;
        false -> nil
    end.

%% True when canonical 2-way `"(phi A B)"` token `phi` contains exact constituent `base`.
% -spec xav_t2_phi_has_p(string(), string()) -> boolean().
xav_t2_phi_has_p(Phi, Base) ->
    Pre = ("(phi " ++ Base ++ " "),
    Suf = (" " ++ Base ++ ")"),
    case xav_str_starts_with_p(Phi, Pre) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (al_len(Phi) >= al_len(Suf)) of
                true ->
                    string_eq_at(Phi, al_wrap((al_len(Phi) - al_len(Suf))), Suf);
                false -> nil
            end
    end.

%% True when `ld1` is `"(load (phi ...) OFF)"` and `ld2` is `"(load BASE OFF)"` with the same `OFF` and `BASE` in `phi`.
% local
% -spec xav_t2_load_phi_sub_p(string(), string()) -> boolean().
xav_t2_load_phi_sub_p(Ld1, Ld2) ->
    case (al_truthy(xav_str_starts_with_p(Ld1, "(load (phi ")) andalso
        al_truthy(xav_str_starts_with_p(Ld2, "(load "))) of
        true ->
            P1 = string_find(Ld1, ") ", 11),
            P2 = string_find(Ld2, " ", 6),
            case (P1 > 11) of
                true ->
                    case (P2 > 6) of
                        true ->
                            case (al_sub(Ld1, al_wrap((P1 + 2)), al_len(Ld1)) =:= al_sub(Ld2, al_wrap((P2 + 1)), al_len(Ld2))) of
                                true ->
                                    begin
                                        Phi = al_sub(Ld1, 6, al_wrap((P1 + 1))),
                                        Base = al_sub(Ld2, 6, P2),
                                        case al_truthy(xav_t2_phi_base_p(Base)) of true -> xav_t2_phi_has_p(Phi, Base); false -> nil end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Finite-height (height 3) semilattice meet of two Tier-2 tokens: equal, 2-way `"(phi A B)"` of base tokens,
%% monotone `(load BASE OFF) <= (load (phi A B) OFF)` subsumption, or nil.
xav_t2_phi_meet(Va, Vb) ->
    case ((not is_list(Va)) orelse (not is_list(Vb))) of
        true -> nil;
        false -> case (Va =:= Vb) of
            true -> Va;
            false -> case (al_truthy(xav_t2_phi_base_p(Va)) andalso al_truthy(xav_t2_phi_base_p(Vb))) of
                true -> case al_truthy(xav_t2_phi_lt_loop(Vb, Va, 0, al_len(Vb), al_len(Va))) of
                    true -> ("(phi " ++ Vb ++ " " ++ Va ++ ")");
                    false -> ("(phi " ++ Va ++ " " ++ Vb ++ ")")
                end;
                false -> case (al_truthy(xav_str_starts_with_p(Va, "(phi ")) andalso
                    al_truthy(xav_t2_phi_base_p(Vb)) andalso
                    al_truthy(xav_t2_phi_has_p(Va, Vb))) of
                    true -> Va;
                    false -> case (al_truthy(xav_str_starts_with_p(Vb, "(phi ")) andalso
                        al_truthy(xav_t2_phi_base_p(Va)) andalso
                        al_truthy(xav_t2_phi_has_p(Vb, Va))) of
                        true -> Vb;
                        false -> case al_truthy(xav_t2_load_phi_sub_p(Va, Vb)) of
                            true -> Va;
                            false -> case al_truthy(xav_t2_load_phi_sub_p(Vb, Va)) of
                                true -> Vb;
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when `k` is a Tier-2 register/spill value key (`g:*`, `f:*`, `m:*`, or `tc:*`).
% -spec xav_t2_val_key_p(any()) -> boolean().
xav_t2_val_key_p(K) ->
    case is_list(K) of
        true ->
            case xav_str_starts_with_p(K, "g:") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xav_str_starts_with_p(K, "f:") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xav_str_starts_with_p(K, "m:") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    xav_str_starts_with_p(K, "tc:")
                            end
                    end
            end;
        false -> nil
    end.

%% True when any value slot in `m` holds token `tok`.
% local
% -spec xav_t2_tmap_has_tok_p(any(), any(), string()) -> boolean().
xav_t2_tmap_has_tok_p(Ks, M, Tok) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> nil;
        false -> case (al_truthy(xav_t2_val_key_p(al_car(Ks))) andalso (maps:get(al_car(Ks), M, nil) =:= Tok)) of
            true -> true;
            false -> xav_t2_tmap_has_tok_p(al_cdr(Ks), M, Tok)
        end
    end.

%% True when neither `m1` nor `m2` already carries `phi` in a heap-dirty state (without `"pc:<phi>"`).
% -spec xav_t2_phi_can_mint_p(any(), any(), string()) -> boolean().
xav_t2_phi_can_mint_p(M1, M2, Phi) ->
    Pk = ("pc:" ++ Phi),
    ((not ((not maps:is_key(Pk, M1)) andalso al_truthy(xav_t2_tmap_has_tok_p(maps:keys(M1), M1, Phi)))) andalso
        (not ((not maps:is_key(Pk, M2)) andalso al_truthy(xav_t2_tmap_has_tok_p(maps:keys(M2), M2, Phi))))).

%% Drop any value slot in `tmap` whose token contains `sub` (invalidating prior-iteration copies of a loop call result).
% -spec xav_t2_drop_tok_sub(any(), string(), any()) -> any().
xav_t2_drop_tok_sub(Ks, Sub, Tmap) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> Tmap;
        false ->
            K = al_car(Ks),
            case (al_truthy(xav_t2_val_key_p(K)) andalso
                is_list(maps:get(K, Tmap, nil)) andalso
                (string_find(maps:get(K, Tmap, nil), Sub, 0) >= 0)) of
                true -> xav_t2_drop_tok_sub(al_cdr(Ks), Sub, maps:remove(K, Tmap));
                false -> xav_t2_drop_tok_sub(al_cdr(Ks), Sub, Tmap)
            end
    end.

%% Remove `"hclean"` and all `"pc:*"` per-phi heap-clean epoch markers from `tmap` on any heap write.
xav_t2_drop_hclean(Tmap) ->
    xav_t2_drop_pc_loop(maps:keys(Tmap), maps:remove("hclean", Tmap)).

%% Tail loop dropping every `"pc:*"` key from `tmap`.
% local
xav_t2_drop_pc_loop(Ks, Tmap) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> Tmap;
        false ->
            K = al_car(Ks),
            xav_t2_drop_pc_loop(
                al_cdr(Ks),
                case (is_list(K) andalso al_truthy(xav_str_starts_with_p(K, "pc:"))) of
                    true -> maps:remove(K, Tmap);
                    false -> Tmap
                end
            )
    end.

%% Meet two per-callee single-site sets (`nil < site-id < "!"`), returning updated map `acc`.
xav_t2_us_meet(M1, M2) ->
    S1 = al_map_fold(fun(Acc, K, V1) -> case maps:is_key(K, M2) of
        true ->
            V2 = maps:get(K, M2, nil),
            al_put(Acc, K, case ((V1 =:= V2) andalso (not (V1 =:= "!"))) of
    true -> V1;
    false -> "!"
end);
        false -> al_put(Acc, K, V1)
    end end, #{}, M1),
    al_map_fold(fun(Acc_1, K_1, V2_1) -> case maps:is_key(K_1, S1) of
        true -> Acc_1;
        false -> al_put(Acc_1, K_1, V2_1)
    end end, S1, M2).

%% True when two `us` maps have identical keys and equal values.
% local
% -spec xav_t2_us_eq_p(any(), any(), any()) -> boolean().
xav_t2_us_eq_p(Ks, M1, M2) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> true;
        false -> case (maps:is_key(al_car(Ks), M2) andalso
            (maps:get(al_car(Ks), M1, nil) =:= maps:get(al_car(Ks), M2, nil))) of
            true -> xav_t2_us_eq_p(al_cdr(Ks), M1, M2);
            false -> nil
        end
    end.

%% Step single-site call map `us` across one AIR-L block body `forms` in block `bnm` from statement index `i`.
% local
% -spec xav_t2_air_us_body(any(), string(), integer(), any()) -> any().
xav_t2_air_us_body(Forms, Bnm, I, Us) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Us;
        false ->
            F = al_car(Forms),
            IsEq = ((is_list(F) andalso F =/= []) andalso
                (xav_air_id(al_car(F)) =:= "=") andalso
                (xav_list_len(F) >= 3)),
            Rhs = case al_truthy(IsEq) of
                true -> al_nth(2, F);
                false -> F
            end,
            Op = case (is_list(Rhs) andalso Rhs =/= []) of
                true -> xav_air_id(al_car(Rhs));
                false -> ""
            end,
            case (((Op =:= "call") orelse (Op =:= "call.dir") orelse (Op =:= "l.call.dir")) andalso
                (xav_list_len(Rhs) >= 2)) of
                true ->
                    C0 = al_nth(1, Rhs),
                    Cn = case ((is_list(C0) andalso C0 =/= []) andalso
                        (xav_list_len(C0) >= 2) andalso
                        (xav_air_id(al_car(C0)) =:= "sym")) of
                        true -> xav_air_id(al_nth(1, C0));
                        false -> case (not (is_list(C0) andalso C0 =/= [])) of
                            true -> xav_air_id(C0);
                            false -> nil
                        end
                    end,
                    Sid = (Bnm ++ ":" ++ al_str(I)),
                    Us1 = case (is_list(Cn) andalso (al_len(Cn) > 0)) of
                        true ->
                            Pv = al_map_get_or(Us, Cn, nil),
                            al_put(Us, Cn, case (Pv =:= nil orelse Pv =:= []) of
    true -> Sid;
    false -> case (Pv =:= Sid) of
        true -> Sid;
        false -> "!"
    end
end);
                        false -> Us
                    end,
                    xav_t2_air_us_body(al_cdr(Forms), Bnm, al_wrap((I + 1)), Us1);
                false -> xav_t2_air_us_body(al_cdr(Forms), Bnm, al_wrap((I + 1)), Us)
            end
    end.

%% Compute per-AIR-block entry single-site call map (`bnm -> (map cname -> site-id | "!")`) via CFG fixpoint.
xav_t2_air_us_fix(Entry, Bmap, SuccsFn) ->
    case (Entry =:= nil orelse Entry =:= []) of
        true -> #{};
        false ->
            xav_t2_air_us_wl(
                Bmap,
                al_put(#{}, Entry, #{}),
                [Entry],
                SuccsFn,
                al_wrap((32 * al_wrap((2 + al_len(Bmap)))))
            )
    end.

%% Worklist loop for `xav-t2-air-us-fix`.
% local
% -spec xav_t2_air_us_wl(any(), any(), any(), any(), integer()) -> any().
xav_t2_air_us_wl(Bmap, InM, Wl, SuccsFn, Steps) ->
    case ((not (is_list(Wl) andalso Wl =/= [])) orelse (Steps =< 0)) of
        true -> InM;
        false ->
            B = al_car(Wl),
            Body = al_map_get_or(Bmap, B, nil),
            case (not (is_list(Body) andalso Body =/= [])) of
                true -> xav_t2_air_us_wl(Bmap, InM, al_cdr(Wl), SuccsFn, al_wrap((Steps - 1)));
                false ->
                    OutUs = xav_t2_air_us_body(Body, B, 0, al_map_get_or(InM, B, #{})),
                    Succs = SuccsFn(al_car(lists:reverse(Body))),
                    {values, In1, Wl1} = xav_t2_air_us_succs(Succs, OutUs, InM, al_cdr(Wl)),
                    xav_t2_air_us_wl(Bmap, In1, Wl1, SuccsFn, al_wrap((Steps - 1)))
            end
    end.

%% Propagate `out-us` into CFG successors `succs`, returning `(values in-m wl)`.
% local
xav_t2_air_us_succs(Succs, OutUs, InM, Wl) ->
    case (not (is_list(Succs) andalso Succs =/= [])) of
        true -> {values, InM, Wl};
        false ->
            S = al_car(Succs),
            case (not maps:is_key(S, InM)) of
                true -> xav_t2_air_us_succs(al_cdr(Succs), OutUs, al_put(InM, S, OutUs), al_cons(S, Wl));
                false ->
                    Old = maps:get(S, InM, nil),
                    Nv = xav_t2_us_meet(Old, OutUs),
                    case (not ((al_len(Nv) =:= al_len(Old)) andalso al_truthy(xav_t2_us_eq_p(maps:keys(Nv), Nv, Old)))) of
                        true -> xav_t2_air_us_succs(al_cdr(Succs), OutUs, al_put(InM, S, Nv), al_cons(S, Wl));
                        false -> xav_t2_air_us_succs(al_cdr(Succs), OutUs, InM, Wl)
                    end
            end
    end.

%% True when `k` is a per-callee single-site tracker key `"us:<cname>"`.
% -spec xav_t2_us_key_p(any()) -> boolean().
xav_t2_us_key_p(K) ->
    case is_list(K) of true -> xav_str_starts_with_p(K, "us:"); false -> nil end.

%% Copy one-sided `"us:*"` keys from `m2` into `acc` during `xav-t2-tmap-meet`.
xav_t2_tmap_meet_us2(Ks, M1, M2, Acc) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            xav_t2_tmap_meet_us2(
                al_cdr(Ks),
                M1,
                M2,
                case (al_truthy(xav_t2_us_key_p(K)) andalso (not maps:is_key(K, M1))) of
                    true -> al_put(Acc, K, maps:get(K, M2, nil));
                    false -> Acc
                end
            )
    end.

%% Build per-block seed map (`bnm -> (map phi-tok -> t)`) for blocks defining `(phi ...)` block parameters.
% local
xav_t2_air_pc_seeds(Bks, Bparams, AirToks, Acc) ->
    case (not (is_list(Bks) andalso Bks =/= [])) of
        true -> Acc;
        false ->
            B = al_car(Bks),
            S = xav_list_fold(
                fun(M, Pn) -> Tk = al_map_get_or(AirToks, Pn, nil),
                    case (is_list(Tk) andalso al_truthy(xav_str_starts_with_p(Tk, "(phi "))) of
                        true -> al_put(M, Tk, true);
                        false -> M
                    end end,
                #{},
                maps:get(B, Bparams, nil)
            ),
            xav_t2_air_pc_seeds(
                al_cdr(Bks),
                Bparams,
                AirToks,
                case (al_len(S) > 0) of
                    true -> al_put(Acc, B, S);
                    false -> Acc
                end
            )
    end.

%% Intersect two `phi-tok -> t` sets and union with block seed `sd`.
% local
xav_t2_pc_meet_seed(M1, M2, Sd) ->
    Inter = al_map_fold(fun(Acc, K, _V) -> case maps:is_key(K, M2) of
        true -> al_put(Acc, K, true);
        false -> Acc
    end end, #{}, M1),
    al_map_fold(fun(Acc_1, K_1, _V_1) -> al_put(Acc_1, K_1, true) end, Inter, Sd).

%% Compute per-AIR-block entry clean phi-token set `bnm -> (map phi-tok -> t)` via fixed-point intersection.
xav_t2_air_pc_fix(Entry, Bmap, Bparams, AirToks, WritesFn, SuccsFn) ->
    Seeds = xav_t2_air_pc_seeds(maps:keys(Bparams), Bparams, AirToks, #{}),
    case ((Entry =:= nil orelse Entry =:= []) orelse (al_len(Seeds) =:= 0)) of
        true -> #{};
        false ->
            xav_t2_air_pc_wl(
                Bmap,
                Seeds,
                al_put(#{}, Entry, al_map_get_or(Seeds, Entry, #{})),
                [Entry],
                WritesFn,
                SuccsFn,
                al_wrap((32 * al_wrap((2 + al_len(Bmap)))))
            )
    end.

%% Worklist loop for `xav-t2-air-pc-fix`.
% local
% -spec xav_t2_air_pc_wl(any(), any(), any(), any(), any(), any(), integer()) -> any().
xav_t2_air_pc_wl(Bmap, Seeds, InM, Wl, WritesFn, SuccsFn, Steps) ->
    case ((not (is_list(Wl) andalso Wl =/= [])) orelse (Steps =< 0)) of
        true -> InM;
        false ->
            B = al_car(Wl),
            Body = al_map_get_or(Bmap, B, nil),
            case (not (is_list(Body) andalso Body =/= [])) of
                true -> xav_t2_air_pc_wl(Bmap, Seeds, InM, al_cdr(Wl), WritesFn, SuccsFn, al_wrap((Steps - 1)));
                false ->
                    OutPc = case al_truthy(WritesFn(Body)) of
                        true -> #{};
                        false -> al_map_get_or(InM, B, #{})
                    end,
                    Succs = SuccsFn(al_car(lists:reverse(Body))),
                    {values, In1, Wl1} = xav_t2_air_pc_succs(Succs, OutPc, Seeds, InM, al_cdr(Wl)),
                    xav_t2_air_pc_wl(Bmap, Seeds, In1, Wl1, WritesFn, SuccsFn, al_wrap((Steps - 1)))
            end
    end.

%% Propagate `out-pc` into CFG successors `succs`, returning `(values in-m wl)`.
% local
xav_t2_air_pc_succs(Succs, OutPc, Seeds, InM, Wl) ->
    case (not (is_list(Succs) andalso Succs =/= [])) of
        true -> {values, InM, Wl};
        false ->
            S = al_car(Succs),
            Sd = al_map_get_or(Seeds, S, #{}),
            case (not maps:is_key(S, InM)) of
                true ->
                    Nv = al_map_fold(fun(Acc, K, _V) -> al_put(Acc, K, true) end, OutPc, Sd),
                    xav_t2_air_pc_succs(al_cdr(Succs), OutPc, Seeds, al_put(InM, S, Nv), al_cons(S, Wl));
                false ->
                    Old = maps:get(S, InM, nil),
                    Nv_1 = xav_t2_pc_meet_seed(Old, OutPc, Sd),
                    case (al_len(Nv_1) < al_len(Old)) of
                        true -> xav_t2_air_pc_succs(al_cdr(Succs), OutPc, Seeds, al_put(InM, S, Nv_1), al_cons(S, Wl));
                        false -> xav_t2_air_pc_succs(al_cdr(Succs), OutPc, Seeds, InM, Wl)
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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

al_map_fold(Fn, Init, M) when is_function(Fn, 3), is_map(M) ->
    maps:fold(fun(K, V, Acc) -> Fn(Acc, K, V) end, Init, M);
al_map_fold(_, _, _) -> erlang:error(badarg).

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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

