% [Alien pure view (erlang) | 26 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_opt_r22_fn/1]).

%% True when `k` is in integer list `ks`.
% local
% -spec xa_air_r22_mem_i(any(), integer()) -> boolean().
xa_air_r22_mem_i(Ks, K) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case (al_car(Ks) =:= K) of
            true -> true;
            false -> xa_air_r22_mem_i(al_cdr(Ks), K)
        end
    end.

%% Seed `s61-m` with every `i64` param whose `(range lo hi)` fact lies inside signed 61-bit `[-2^60, 2^60-1]`.
% local
xa_air_r22_seed_s61_ps(Ps, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            P = al_car(Ps),
            Nm = xa_air_v_param_name(P),
            Ty = al_str(xa_air_v_param_type(P)),
            Rg = xa_air_r18rf_range_fact(xa_air_v_param_facts(P)),
            xa_air_r22_seed_s61_ps(
                al_cdr(Ps),
                case ((Ty =:= "i64") andalso
                    (is_list(Rg) andalso Rg =/= []) andalso
                    (al_car(Rg) >= -1152921504606846976) andalso
                    (al_cdr(Rg) =< 1152921504606846975)) of
                    true -> al_put(M, Nm, true);
                    false -> M
                end
            )
    end.

%% Scan instructions of one block to mark every `i64` value guaranteed in `[-2^60, 2^60-1]` (`l.sar >= 3`, `l.sext`/`l.zext i32`).
% local
% -spec xa_air_r22_s61_iv(list(), integer(), integer(), any(), any()) -> any().
xa_air_r22_s61_iv(Iv, I, N, Vt, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            Ok = case (is_list(Ds) andalso Ds =/= []) of
                true ->
                    case al_null(al_cdr(Ds)) of
                        true ->
                            case (al_str(xa_air_v_dst_type(al_car(Ds))) =:= "i64") of
                                true ->
                                    case (xa_list_len(As) =:= 2) of
                                        true ->
                                            case case (Op =:= "l.sar") of
                                                true ->
                                                    case (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') of
                                                        true ->
                                                            case al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) of
                                                                true ->
                                                                    ((xa_air_v_op_arg1(al_nth(1, As)) >= 3) andalso (xa_air_v_op_arg1(al_nth(1, As)) =< 63));
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    (((Op =:= "l.sext") orelse (Op =:= "l.zext")) andalso
                                                        (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                                                        (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                                                        (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                                                        (al_str(xa_air_v_op_type(al_nth(1, As), Vt)) =:= "i32"))
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_r22_s61_iv(
                Iv,
                al_wrap((I + 1)),
                N,
                Vt,
                case al_truthy(Ok) of
                    true -> al_put(M, xa_air_v_dst_name(al_car(Ds)), true);
                    false -> M
                end
            )
    end.

%% Scan all blocks to collect initial `s61-m` and all block names targeted by any instruction-level `blk-ref`.
% local
% -spec xa_air_r22_s61_blks(list(), integer(), integer(), any(), any()) -> any().
xa_air_r22_s61_blks(Blks, B, Nb, Vt, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            M1 = xa_air_r22_seed_s61_ps(xa_air_blk_params(Blk), M),
            xa_air_r22_s61_blks(Blks, al_wrap((B + 1)), Nb, Vt, xa_air_r22_s61_iv(Iv, 0, al_len(Iv), Vt, M1))
    end.

%% Collect instruction-level `blk-ref` targets across `ops`.
% local
xa_air_r22_iref_ops(Ops, M) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> M;
        false -> case (xa_air_v_op_tag(al_car(Ops)) =:= 'blk-ref') of
            true -> xa_air_r22_iref_ops(al_cdr(Ops), al_put(M, al_str(xa_air_v_op_arg1(al_car(Ops))), true));
            false -> xa_air_r22_iref_ops(al_cdr(Ops), M)
        end
    end.

%% Collect instruction-level `blk-ref` targets across one block's instructions.
% local
% -spec xa_air_r22_iref_iv(list(), integer(), integer(), any()) -> any().
xa_air_r22_iref_iv(Iv, I, N, M) ->
    case (I >= N) of
        true -> M;
        false -> xa_air_r22_iref_iv(Iv, al_wrap((I + 1)), N, xa_air_r22_iref_ops(xa_air_inst_args(al_at(Iv, I)), M))
    end.

%% Collect instruction-level `blk-ref` targets across all blocks.
% local
% -spec xa_air_r22_iref_blks(list(), integer(), integer(), any()) -> any().
xa_air_r22_iref_blks(Blks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Iv = xa_air_blk_insts(al_at(Blks, B)),
            xa_air_r22_iref_blks(Blks, al_wrap((B + 1)), Nb, xa_air_r22_iref_iv(Iv, 0, al_len(Iv), M))
    end.

%% Check whether every incoming terminator edge to `(bnm, pidx)` passes a value in `s61-m` (or fixnum imm or self `pnm`).
%% Returns `(cons ok-p non-self-p)`.
% local
% -spec xa_air_r22_in_ops(any(), string(), integer(), string(), any(), any(), any()) -> any().
xa_air_r22_in_ops(Ops, Bnm, Pidx, Pnm, S61M, Ok, Nself) ->
    case ((not al_truthy(Ok)) orelse (Ops =:= nil orelse Ops =:= [])) of
        true -> al_cons(Ok, Nself);
        false ->
            A = al_car(Ops),
            case ((xa_air_v_op_tag(A) =:= 'blk-ref') andalso (al_str(xa_air_v_op_arg1(A)) =:= Bnm)) of
                true -> Ea = xa_air_v_op_arg2(A),
                case (xa_list_len(Ea) =< Pidx) of
                    true -> [nil];
                    false ->
                        V = al_nth(Pidx, Ea),
                        Tg = xa_air_v_op_tag(V),
                        case ((Tg =:= var) andalso (xa_air_v_op_arg1(V) =:= Pnm)) of
                            true -> xa_air_r22_in_ops(al_cdr(Ops), Bnm, Pidx, Pnm, S61M, Ok, Nself);
                            false -> case ((Tg =:= var) andalso maps:is_key(xa_air_v_op_arg1(V), S61M)) of
                                true -> xa_air_r22_in_ops(al_cdr(Ops), Bnm, Pidx, Pnm, S61M, Ok, true);
                                false -> case ((Tg =:= 'imm-i') andalso al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(V)))) of
                                    true -> xa_air_r22_in_ops(al_cdr(Ops), Bnm, Pidx, Pnm, S61M, Ok, true);
                                    false -> [nil]
                                end
                            end
                        end
                end;
                false -> case (xa_air_v_op_tag(A) =:= 'sw-arm') of
                    true -> xa_air_r22_in_ops(al_cons(al_nth(2, A), al_cdr(Ops)), Bnm, Pidx, Pnm, S61M, Ok, Nself);
                    false -> xa_air_r22_in_ops(al_cdr(Ops), Bnm, Pidx, Pnm, S61M, Ok, Nself)
                end
            end
    end.

%% Walk all blocks' terminators checking incoming args for param `(bnm, pidx, pnm)`.
% local
% -spec xa_air_r22_param_s61_p(list(), integer(), integer(), string(), integer(), string(), any(), any()) -> boolean().
xa_air_r22_param_s61_p(Blks, B, Nb, Bnm, Pidx, Pnm, S61M, Nself) ->
    case (B >= Nb) of
        true -> Nself;
        false ->
            Tm = xa_air_blk_term(al_at(Blks, B)),
            R = case (Tm =:= nil orelse Tm =:= []) of
                true -> al_cons(true, Nself);
                false -> xa_air_r22_in_ops(xa_air_term_args(Tm), Bnm, Pidx, Pnm, S61M, true, Nself)
            end,
            case (not al_truthy(al_car(R))) of
                true -> nil;
                false -> xa_air_r22_param_s61_p(Blks, al_wrap((B + 1)), Nb, Bnm, Pidx, Pnm, S61M, al_cdr(R))
            end
    end.

%% Promote block params of `blk` whose every incoming edge is already in `s61-m`.
% local
% -spec xa_air_r22_s61_blk_ps(any(), integer(), string(), list(), integer(), any()) -> any().
xa_air_r22_s61_blk_ps(Ps, Pidx, Bnm, Blks, Nb, S61M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> S61M;
        false ->
            P = al_car(Ps),
            Nm = xa_air_v_param_name(P),
            Ty = al_str(xa_air_v_param_type(P)),
            xa_air_r22_s61_blk_ps(
                al_cdr(Ps),
                al_wrap((Pidx + 1)),
                Bnm,
                Blks,
                Nb,
                case ((Ty =:= "i64") andalso
                    (not maps:is_key(Nm, S61M)) andalso
                    al_truthy(xa_air_r22_param_s61_p(Blks, 0, Nb, Bnm, Pidx, Nm, S61M, nil))) of
                    true -> al_put(S61M, Nm, true);
                    false -> S61M
                end
            )
    end.

%% Promote `s61-m` across all non-handler blocks without instruction-level `blk-ref`s.
% local
% -spec xa_air_r22_s61_params(list(), integer(), integer(), any(), any()) -> any().
xa_air_r22_s61_params(Blks, B, Nb, IrefM, S61M) ->
    case (B >= Nb) of
        true -> S61M;
        false ->
            Blk = al_at(Blks, B),
            Bnm = al_str(xa_air_blk_name(Blk)),
            S1 = case ((B =:= 0) orelse
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")) orelse
                maps:is_key(Bnm, IrefM)) of
                true -> S61M;
                false -> xa_air_r22_s61_blk_ps(xa_air_blk_params(Blk), 0, Bnm, Blks, Nb, S61M)
            end,
            xa_air_r22_s61_params(Blks, al_wrap((B + 1)), Nb, IrefM, S1)
    end.

%% True when `T` is a scalar memory type supported by alias-free `l.store -> l.load` forwarding / self-store DSE.
% local
% -spec xa_air_r22_mty_p(string()) -> boolean().
xa_air_r22_mty_p(Ty) ->
    ((Ty =:= "i8") orelse
        (Ty =:= "i16") orelse
        (Ty =:= "i32") orelse
        (Ty =:= "i64") orelse
        (Ty =:= "f64") orelse
        (Ty =:= "val")).

%% Derive sole-predecessor edge state `(list eq-m ne-m nn-m ld-m st-m)` for block `b` from `out-m`.
%% Inherits `eq-m`/`ne-m`/`nn-m` from `idom[b]`; inherits `ld-m`/`st-m` ONLY along a sole non-handler pred edge.
% local
% -spec xa_air_r22_edge_st(integer(), list(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r22_edge_st(B, Blks, Bi, PredsM, DefM, Vt, IrefM, OutM, Idom) ->
    Idb = maps:get(B, Idom, nil),
    IdSt = case ((B > 0) andalso (not (Idb =:= nil orelse Idb =:= [])) andalso maps:is_key(Idb, OutM)) of
        true -> maps:get(Idb, OutM, nil);
        false -> nil
    end,
    Eq0 = case (IdSt =:= nil orelse IdSt =:= []) of
        true -> #{};
        false -> al_nth(0, IdSt)
    end,
    Ne0 = case (IdSt =:= nil orelse IdSt =:= []) of
        true -> #{};
        false -> al_nth(1, IdSt)
    end,
    Nn0 = case (IdSt =:= nil orelse IdSt =:= []) of
        true -> #{};
        false -> al_nth(2, IdSt)
    end,
    Ps = maps:get(B, PredsM, nil),
    Bblk = case (B > 0) of
        true -> al_at(Blks, B);
        false -> nil
    end,
    Bnm = case (Bblk =:= nil orelse Bblk =:= []) of
        true -> "";
        false -> al_str(xa_air_blk_name(Bblk))
    end,
    SoleP = ((B > 0) andalso
        (is_list(Ps) andalso Ps =/= []) andalso
        al_null(al_cdr(Ps)) andalso
        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Bblk), "handler"))) andalso
        (not maps:is_key(Bnm, IrefM))),
    PSt = case (al_truthy(SoleP) andalso maps:is_key(al_car(Ps), OutM)) of
        true -> maps:get(al_car(Ps), OutM, nil);
        false -> nil
    end,
    Ld0 = case (PSt =:= nil orelse PSt =:= []) of
        true -> #{};
        false -> al_nth(3, PSt)
    end,
    St0 = case (PSt =:= nil orelse PSt =:= []) of
        true -> #{};
        false -> al_nth(4, PSt)
    end,
    case (not al_truthy(SoleP)) of
        true -> [Eq0, Ne0, Nn0, Ld0, St0];
        false ->
            P = al_car(Ps),
            Pblk = al_at(Blks, P),
            Tm = xa_air_blk_term(Pblk),
            Tas = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            case (not ((not (Tm =:= nil orelse Tm =:= [])) andalso
                (al_str(xa_air_term_op(Tm)) =:= "br") andalso
                (xa_list_len(Tas) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref'))) of
                true -> [Eq0, Ne0, Nn0, Ld0, St0];
                false ->
                    Tb = maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas))), Bi, nil),
                    Fb = maps:get(al_str(xa_air_v_op_arg1(al_nth(2, Tas))), Bi, nil),
                    case ((Tb =:= nil orelse Tb =:= []) orelse
                        (Fb =:= nil orelse Fb =:= []) orelse
                        (Tb =:= Fb) orelse
                        ((not (B =:= Tb)) andalso (not (B =:= Fb)))) of
                        true -> [Eq0, Ne0, Nn0, Ld0, St0];
                        false ->
                            IsT = (B =:= Tb),
                            Ci = maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), DefM, nil),
                            Cop = case (Ci =:= nil orelse Ci =:= []) of
                                true -> "";
                                false -> al_str(xa_air_inst_op(Ci))
                            end,
                            Cas = case (Ci =:= nil orelse Ci =:= []) of
                                true -> nil;
                                false -> xa_air_inst_args(Ci)
                            end,
                            case (not ((xa_list_len(Cas) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                                (al_str(xa_air_v_op_type(al_nth(0, Cas), Vt)) =:= "i64") andalso
                                (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Cas)))))) of
                                true -> [Eq0, Ne0, Nn0, Ld0, St0];
                                false ->
                                    X = xa_air_v_op_arg1(al_nth(0, Cas)),
                                    K = xa_air_v_op_arg1(al_nth(1, Cas)),
                                    Eq1 = case (((Cop =:= "l.eq") andalso al_truthy(IsT)) orelse
                                        ((Cop =:= "l.ne") andalso (not al_truthy(IsT)))) of
                                        true -> al_put(Eq0, X, K);
                                        false -> Eq0
                                    end,
                                    NeOld = maps:get(X, Ne0, nil),
                                    Ne1 = case ((((Cop =:= "l.eq") andalso (not al_truthy(IsT))) orelse
                                            ((Cop =:= "l.ne") andalso al_truthy(IsT))) andalso
                                        (not al_truthy(xa_air_r22_mem_i(NeOld, K))) andalso
                                        (xa_list_len(NeOld) < 8)) of
                                        true -> al_put(Ne0, X, al_cons(K, NeOld));
                                        false -> Ne0
                                    end,
                                    Nn1 = case (((Cop =:= "l.lt") andalso (not al_truthy(IsT)) andalso (K >= 0)) orelse
                                        ((Cop =:= "l.ge") andalso al_truthy(IsT) andalso (K >= 0)) orelse
                                        ((Cop =:= "l.le") andalso (not al_truthy(IsT)) andalso (K >= -1)) orelse
                                        ((Cop =:= "l.gt") andalso al_truthy(IsT) andalso (K >= -1)) orelse
                                        ((Cop =:= "l.ult") andalso al_truthy(IsT) andalso (K > 0)) orelse
                                        ((Cop =:= "l.ule") andalso al_truthy(IsT) andalso (K >= 0))) of
                                        true -> al_put(Nn0, X, true);
                                        false -> Nn0
                                    end,
                                    [Eq1, Ne1, Nn1, Ld0, St0]
                            end
                    end
            end
    end.

%% Rewrite one block's instructions for R22-A (eq/ne folding, sub-zero fold, 61-bit sar-shl unbox, self-store DSE & fwd).
% local
% -spec xa_air_r22_fold_iv(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r22_fold_iv(Iv, I, N, Vt, DefM, HrefM, S61M, EqM, NeM, NnM, LdM, StM, SubM, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Iv
                end,
                DefM,
                LdM,
                StM,
                SubM,
                Chg
            ];
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            Plain = (al_null(xa_air_inst_attrs(Ins)) andalso al_null(xa_air_inst_facts(Ins))),
            OneD = case al_truthy(Plain) of
                true ->
                    ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds)));
                false -> nil
            end,
            Dnm = case al_truthy(OneD) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> ""
            end,
            Dty = case al_truthy(OneD) of
                true -> al_str(xa_air_v_dst_type(al_car(Ds)));
                false -> ""
            end,
            case (al_truthy(Plain) andalso
                (Op =:= "l.store") andalso
                (xa_list_len(As) =:= 4) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                al_truthy(xa_air_r22_mty_p(al_str(xa_air_v_op_arg1(al_nth(0, As))))) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(2, As)))) andalso
                (xa_air_v_op_arg1(al_nth(2, As)) >= 0)) of
                true -> Ty = al_str(xa_air_v_op_arg1(al_nth(0, As))),
                B = xa_air_v_op_arg1(al_nth(1, As)),
                Off = xa_air_v_op_arg1(al_nth(2, As)),
                Vop = xa_air_opt_subst_resolve(al_nth(3, As), SubM, 0),
                Key = (Ty ++ "|" ++ B ++ "|" ++ al_str(Off)),
                Vnm = case (xa_air_v_op_tag(Vop) =:= var) of
                    true -> xa_air_v_op_arg1(Vop);
                    false -> ""
                end,
                VOk = ((not (Vnm =:= "")) andalso (al_str(xa_air_v_op_type(Vop, Vt)) =:= Ty)),
                case (al_truthy(VOk) andalso (maps:get(Vnm, LdM, nil) =:= Key)) of
                    true ->
                        xa_air_r22_fold_iv(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            Vt,
                            DefM,
                            HrefM,
                            S61M,
                            EqM,
                            NeM,
                            NnM,
                            LdM,
                            StM,
                            SubM,
                            Acc,
                            true
                        );
                    false ->
                        St1 = case al_truthy(VOk) of
                            true -> al_put(#{}, Key, al_cons(Vop, Ty));
                            false -> #{}
                        end,
                        xa_air_r22_fold_iv(
                            Iv,
                            al_wrap((I + 1)),
                            N,
                            Vt,
                            DefM,
                            HrefM,
                            S61M,
                            EqM,
                            NeM,
                            NnM,
                            #{},
                            St1,
                            SubM,
                            al_cons(Ins, Acc),
                            Chg
                        )
                end;
                false -> case (al_truthy(OneD) andalso
                    (Op =:= "l.load") andalso
                    (xa_list_len(As) =:= 3) andalso
                    al_truthy(xa_air_r22_mty_p(Dty)) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                    (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= Dty) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                    (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(2, As)))) andalso
                    (xa_air_v_op_arg1(al_nth(2, As)) >= 0)) of
                    true -> Key_1 = (Dty ++ "|" ++ xa_air_v_op_arg1(al_nth(1, As)) ++ "|" ++ al_str(xa_air_v_op_arg1(al_nth(2, As)))),
                    Hit = maps:get(Key_1, StM, nil),
                    case ((is_list(Hit) andalso Hit =/= []) andalso
                        (al_cdr(Hit) =:= Dty) andalso
                        (not maps:is_key(Dnm, HrefM))) of
                        true ->
                            xa_air_r22_fold_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                Vt,
                                DefM,
                                HrefM,
                                S61M,
                                EqM,
                                NeM,
                                NnM,
                                LdM,
                                StM,
                                al_put(SubM, Dnm, al_car(Hit)),
                                Acc,
                                true
                            );
                        false ->
                            xa_air_r22_fold_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                Vt,
                                DefM,
                                HrefM,
                                S61M,
                                EqM,
                                NeM,
                                NnM,
                                al_put(LdM, Dnm, Key_1),
                                al_put(StM, Key_1, al_cons([var, Dnm], Dty)),
                                SubM,
                                al_cons(Ins, Acc),
                                Chg
                            )
                    end;
                    false -> case (al_truthy(OneD) andalso
                        ((Op =:= "l.eq") orelse (Op =:= "l.ne")) andalso
                        (Dty =:= "b1") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (al_str(xa_air_v_op_type(al_nth(0, As), Vt)) =:= "i64") andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As))))) of
                        true -> X0 = xa_air_v_op_arg1(al_nth(0, As)),
                        K0 = xa_air_v_op_arg1(al_nth(1, As)),
                        Xi = case (K0 =:= 0) of
                            true -> maps:get(X0, DefM, nil);
                            false -> nil
                        end,
                        Xop = case (Xi =:= nil orelse Xi =:= []) of
                            true -> "";
                            false -> al_str(xa_air_inst_op(Xi))
                        end,
                        Xas = case (Xi =:= nil orelse Xi =:= []) of
                            true -> nil;
                            false -> xa_air_inst_args(Xi)
                        end,
                        SubOk = case (Xop =:= "l.sub") of
                            true ->
                                case al_null(xa_air_inst_attrs(Xi)) of
                                    true ->
                                        case al_null(xa_air_inst_facts(Xi)) of
                                            true ->
                                                case (xa_list_len(Xas) =:= 2) of
                                                    true ->
                                                        case (xa_air_v_op_tag(al_nth(0, Xas)) =:= var) of
                                                            true ->
                                                                case (al_str(xa_air_v_op_type(al_nth(0, Xas), Vt)) =:= "i64") of
                                                                    true ->
                                                                        case (xa_air_v_op_tag(al_nth(1, Xas)) =:= 'imm-i') of
                                                                            true ->
                                                                                xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Xas)));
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
                        X = case al_truthy(SubOk) of
                            true -> xa_air_v_op_arg1(al_nth(0, Xas));
                            false -> X0
                        end,
                        K = case al_truthy(SubOk) of
                            true -> xa_air_v_op_arg1(al_nth(1, Xas));
                            false -> K0
                        end,
                        IsEq = (Op =:= "l.eq"),
                        FoldV = case ((maps:is_key(X, EqM) andalso (maps:get(X, EqM, nil) =:= K)) orelse
                            (al_truthy(SubOk) andalso maps:is_key(X0, EqM) andalso (maps:get(X0, EqM, nil) =:= 0))) of
                            true -> case al_truthy(IsEq) of
                                true -> 'b1-t';
                                false -> 'b1-f'
                            end;
                            false -> case (maps:is_key(X, EqM) orelse
                                al_truthy(xa_air_r22_mem_i(maps:get(X, NeM, nil), K)) orelse
                                (al_truthy(SubOk) andalso
                                    (maps:is_key(X0, EqM) orelse al_truthy(xa_air_r22_mem_i(maps:get(X0, NeM, nil), 0))))) of
                                true -> case al_truthy(IsEq) of
                                    true -> 'b1-f';
                                    false -> 'b1-t'
                                end;
                                false -> nil
                            end
                        end,
                        case (not (FoldV =:= nil orelse FoldV =:= [])) of
                            true -> Ni = xa_air_mk_inst(
                                Ds,
                                "l.eq",
                                case (FoldV =:= 'b1-t') of
                                    true -> [['imm-i', 0], ['imm-i', 0]];
                                    false -> [['imm-i', 0], ['imm-i', 1]]
                                end,
                                nil,
                                xa_air_inst_src(Ins),
                                nil
                            ),
                            xa_air_r22_fold_iv(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                Vt,
                                al_put(DefM, Dnm, Ni),
                                HrefM,
                                S61M,
                                EqM,
                                NeM,
                                NnM,
                                LdM,
                                StM,
                                SubM,
                                al_cons(Ni, Acc),
                                true
                            );
                            false -> case al_truthy(SubOk) of
                                true -> Ni_1 = xa_air_mk_inst(Ds, Op, [al_nth(0, Xas), al_nth(1, Xas)], nil, xa_air_inst_src(Ins), nil),
                                xa_air_r22_fold_iv(
                                    Iv,
                                    al_wrap((I + 1)),
                                    N,
                                    Vt,
                                    al_put(DefM, Dnm, Ni_1),
                                    HrefM,
                                    S61M,
                                    EqM,
                                    NeM,
                                    NnM,
                                    LdM,
                                    StM,
                                    SubM,
                                    al_cons(Ni_1, Acc),
                                    true
                                );
                                false -> xa_air_r22_fold_iv(
                                    Iv,
                                    al_wrap((I + 1)),
                                    N,
                                    Vt,
                                    DefM,
                                    HrefM,
                                    S61M,
                                    EqM,
                                    NeM,
                                    NnM,
                                    LdM,
                                    StM,
                                    SubM,
                                    al_cons(Ins, Acc),
                                    Chg
                                )
                            end
                        end;
                        false -> case (al_truthy(OneD) andalso
                            (Op =:= "l.sar") andalso
                            (Dty =:= "i64") andalso
                            (xa_list_len(As) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                            (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                            true -> Xi_1 = maps:get(xa_air_v_op_arg1(al_nth(0, As)), DefM, nil),
                            Xop_1 = case (Xi_1 =:= nil orelse Xi_1 =:= []) of
                                true -> "";
                                false -> al_str(xa_air_inst_op(Xi_1))
                            end,
                            Xas_1 = case (Xi_1 =:= nil orelse Xi_1 =:= []) of
                                true -> nil;
                                false -> xa_air_inst_args(Xi_1)
                            end,
                            Ni_2 = case (((Xop_1 =:= "l.sub") orelse (Xop_1 =:= "l.add")) andalso
                                (xa_list_len(Xas_1) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, Xas_1)) =:= var) andalso
                                (xa_air_v_op_tag(al_nth(1, Xas_1)) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Xas_1))))) of
                                true ->
                                    K2 = xa_air_v_op_arg1(al_nth(1, Xas_1)),
                                    Shi = maps:get(xa_air_v_op_arg1(al_nth(0, Xas_1)), DefM, nil),
                                    case (((K2 band 7) =:= 0) andalso
                                        (K2 >= -8192) andalso
                                        (K2 =< 8192) andalso
                                        (not (Shi =:= nil orelse Shi =:= [])) andalso
                                        (al_str(xa_air_inst_op(Shi)) =:= "l.shl") andalso
                                        (xa_list_len(xa_air_inst_args(Shi)) =:= 2) andalso
                                        (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(Shi))) =:= var) andalso
                                        (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Shi))) =:= 'imm-i') andalso
                                        (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Shi))) =:= 3)) of
                                        true ->
                                            Wnm = xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(Shi))),
                                            Dk = (K2 bsr 3),
                                            Delta = case (Xop_1 =:= "l.sub") of
                                                true -> al_wrap((0 - Dk));
                                                false -> Dk
                                            end,
                                            case (maps:is_key(Wnm, S61M) andalso
                                                ((Delta =:= 0) orelse ((Delta < 0) andalso (Delta >= -1024) andalso maps:is_key(Wnm, NnM)))) of
                                                true -> xa_air_mk_inst(Ds, Xop_1, [[var, Wnm], ['imm-i', Dk]], nil, xa_air_inst_src(Ins), nil);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            case (not (Ni_2 =:= nil orelse Ni_2 =:= [])) of
                                true ->
                                    xa_air_r22_fold_iv(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        Vt,
                                        al_put(DefM, Dnm, Ni_2),
                                        HrefM,
                                        S61M,
                                        EqM,
                                        NeM,
                                        NnM,
                                        LdM,
                                        StM,
                                        SubM,
                                        al_cons(Ni_2, Acc),
                                        true
                                    );
                                false ->
                                    xa_air_r22_fold_iv(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        Vt,
                                        DefM,
                                        HrefM,
                                        S61M,
                                        EqM,
                                        NeM,
                                        NnM,
                                        LdM,
                                        StM,
                                        SubM,
                                        al_cons(Ins, Acc),
                                        Chg
                                    )
                            end;
                            false -> case (al_truthy(xa_air_r17sp_pure_op_p(Op)) orelse (Op =:= "l.load") orelse (Op =:= "l.loadx")) of
                                true -> xa_air_r22_fold_iv(
                                    Iv,
                                    al_wrap((I + 1)),
                                    N,
                                    Vt,
                                    DefM,
                                    HrefM,
                                    S61M,
                                    EqM,
                                    NeM,
                                    NnM,
                                    LdM,
                                    StM,
                                    SubM,
                                    al_cons(Ins, Acc),
                                    Chg
                                );
                                false -> xa_air_r22_fold_iv(
                                    Iv,
                                    al_wrap((I + 1)),
                                    N,
                                    Vt,
                                    DefM,
                                    HrefM,
                                    S61M,
                                    EqM,
                                    NeM,
                                    NnM,
                                    #{},
                                    #{},
                                    SubM,
                                    al_cons(Ins, Acc),
                                    Chg
                                )
                            end
                        end
                    end
                end
            end
    end.

%% RPO walk for R22-A across all blocks of a function.
% local
% -spec xa_air_r22_rpo(any(), list(), any(), any(), any(), any(), any(), any(), any(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_r22_rpo(Rpo, Blks, Bi, PredsM, Idom, Vt, DefM, HrefM, IrefM, S61M, Nb, OutM, SubM, Edits, Chg) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> [xa_air_r2_apply_edits(Blks, 0, Nb, Edits, nil), SubM, Chg];
        false ->
            B = al_car(Rpo),
            Blk = al_at(Blks, B),
            Iv = xa_air_blk_insts(Blk),
            Es = xa_air_r22_edge_st(B, Blks, Bi, PredsM, DefM, Vt, IrefM, OutM, Idom),
            R = xa_air_r22_fold_iv(
                Iv,
                0,
                al_len(Iv),
                Vt,
                DefM,
                HrefM,
                S61M,
                al_nth(0, Es),
                al_nth(1, Es),
                al_nth(2, Es),
                al_nth(3, Es),
                al_nth(4, Es),
                SubM,
                nil,
                nil
            ),
            Bchg = al_nth(5, R),
            Edits1 = case al_truthy(Bchg) of
                true ->
                    al_put(Edits, B, xa_air_mk_blk(
    B,
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    al_nth(0, R),
    xa_air_blk_term(Blk),
    xa_air_blk_attrs(Blk)
));
                false -> Edits
            end,
            Ost = [al_nth(0, Es), al_nth(1, Es), al_nth(2, Es), al_nth(2, R), al_nth(3, R)],
            xa_air_r22_rpo(
                al_cdr(Rpo),
                Blks,
                Bi,
                PredsM,
                Idom,
                Vt,
                al_nth(1, R),
                HrefM,
                IrefM,
                S61M,
                Nb,
                al_put(OutM, B, Ost),
                al_nth(4, R),
                Edits1,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Bchg end
            )
    end.

%% Extract `(len-is N)` when facts list `fs` carries both `(kind i32-vec)` and `(len-is N)` (`N > 0`), else -1.
% local
% -spec xa_air_r22_facts_i32len(any(), any(), integer()) -> integer().
xa_air_r22_facts_i32len(Fs, HasK, N) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> case (al_truthy(HasK) andalso (N > 0)) of
            true -> N;
            false -> -1
        end;
        false -> case (al_pairp(al_car(Fs)) andalso
            (al_str(al_car(al_car(Fs))) =:= "kind") andalso
            al_pairp(al_cdr(al_car(Fs))) andalso
            (al_str(al_car(al_cdr(al_car(Fs)))) =:= "i32-vec")) of
            true -> xa_air_r22_facts_i32len(al_cdr(Fs), true, N);
            false -> case (al_pairp(al_car(Fs)) andalso
                (al_str(al_car(al_car(Fs))) =:= "len-is") andalso
                al_pairp(al_cdr(al_car(Fs))) andalso
                al_truthy(xa_air_s3_fixnum_p(al_car(al_cdr(al_car(Fs))))) andalso
                (al_car(al_cdr(al_car(Fs))) > 0)) of
                true -> xa_air_r22_facts_i32len(al_cdr(Fs), HasK, al_car(al_cdr(al_car(Fs))));
                false -> xa_air_r22_facts_i32len(al_cdr(Fs), HasK, N)
            end
        end
    end.

%% Find `(kind i32-vec) (len-is N)` in parameter list `ps` for `base`, else -1.
% local
% -spec xa_air_r22_param_i32len(any(), string()) -> integer().
xa_air_r22_param_i32len(Ps, Base) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> -1;
        false -> case (xa_air_v_param_name(al_car(Ps)) =:= Base) of
            true -> xa_air_r22_facts_i32len(xa_air_v_param_facts(al_car(Ps)), nil, -1);
            false -> xa_air_r22_param_i32len(al_cdr(Ps), Base)
        end
    end.

%% Proven `i32-vec` length of `base` dominating block `b1`, or -1.
% local
% -spec xa_air_r22_i32v_len(any(), list(), string(), integer(), any(), any(), any(), integer()) -> integer().
xa_air_r22_i32v_len(Fn, Blks, Base, B1, Vt, DefM, Idom, Nb) ->
    Pl = xa_air_r22_param_i32len(xa_air_fn_params(Fn), Base),
    case (Pl > 0) of
        true -> Pl;
        false ->
            Ve = maps:get(Base, Vt, nil),
            Db = case (Ve =:= nil orelse Ve =:= []) of
                true -> -1;
                false -> al_nth(3, Ve)
            end,
            case ((not is_number(Db)) orelse
                (Db < 0) orelse
                (not ((Db =:= B1) orelse al_truthy(xa_air_r1_dom_p(Db, B1, Idom, Nb))))) of
                true -> -1;
                false ->
                    Bpl = xa_air_r22_param_i32len(xa_air_blk_params(al_at(Blks, Db)), Base),
                    case (Bpl > 0) of
                        true -> Bpl;
                        false ->
                            Ins = maps:get(Base, DefM, nil),
                            case (Ins =:= nil orelse Ins =:= []) of
                                true -> -1;
                                false -> xa_air_r22_facts_i32len(xa_air_inst_facts(Ins), nil, -1)
                            end
                    end
            end
    end.

%% True when instruction `ins` in `B2` is safe to speculate into `B1` (pure non-trapping ALU/cast or proven-in-bounds `i32-vec` load).
% local
% -spec xa_air_r22_za_inst_ok_p(any(), any(), list(), integer(), any(), any(), any(), integer(), any()) -> boolean().
xa_air_r22_za_inst_ok_p(Ins, Fn, Blks, B1, Vt, DefM, Idom, Nb, Rm) ->
    Op = al_str(xa_air_inst_op(Ins)),
    As = xa_air_inst_args(Ins),
    case ((not al_null(xa_air_inst_attrs(Ins))) orelse (not al_null(xa_air_inst_facts(Ins)))) of
        true -> nil;
        false -> case ((Op =:= "l.sext") orelse
            (Op =:= "l.zext") orelse
            (Op =:= "l.trunc") orelse
            (Op =:= "l.add") orelse
            (Op =:= "l.sub") orelse
            (Op =:= "l.and") orelse
            (Op =:= "l.or") orelse
            (Op =:= "l.xor") orelse
            (Op =:= "l.shl") orelse
            (Op =:= "l.sar") orelse
            (Op =:= "l.shr") orelse
            (Op =:= "l.eq") orelse
            (Op =:= "l.ne")) of
            true -> true;
            false -> case ((Op =:= "l.load") andalso
                (xa_list_len(As) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(2, As))))) of
                true -> Disp = xa_air_v_op_arg1(al_nth(2, As)),
                Blen = xa_air_r22_i32v_len(Fn, Blks, xa_air_v_op_arg1(al_nth(1, As)), B1, Vt, DefM, Idom, Nb),
                ((Blen > 0) andalso
                    (Blen =< 268435455) andalso
                    (Disp >= 11) andalso
                    ((al_wrap((Disp - 11)) band 3) =:= 0) andalso
                    ((al_wrap((Disp - 11)) bsr 2) < Blen));
                false -> case ((Op =:= "l.loadx") andalso
                    (xa_list_len(As) =:= 5) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                    (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i32") andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                    (xa_air_v_op_tag(al_nth(2, As)) =:= var) andalso
                    (xa_air_v_op_tag(al_nth(3, As)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_nth(3, As)) =:= 4) andalso
                    (xa_air_v_op_tag(al_nth(4, As)) =:= 'imm-i') andalso
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(4, As))))) of
                    true -> Disp_1 = xa_air_v_op_arg1(al_nth(4, As)),
                    Blen_1 = xa_air_r22_i32v_len(Fn, Blks, xa_air_v_op_arg1(al_nth(1, As)), B1, Vt, DefM, Idom, Nb),
                    Irg = maps:get(xa_air_v_op_arg1(al_nth(2, As)), Rm, nil),
                    ((Blen_1 > 0) andalso
                        (Blen_1 =< 268435455) andalso
                        (Disp_1 >= 11) andalso
                        ((al_wrap((Disp_1 - 11)) band 3) =:= 0) andalso
                        (is_list(Irg) andalso Irg =/= []) andalso
                        (al_car(Irg) >= 0) andalso
                        (al_cdr(Irg) =< 268435455) andalso
                        (al_wrap(((al_wrap((Disp_1 - 11)) bsr 2) + al_cdr(Irg))) < Blen_1));
                    false -> nil
                end
            end
        end
    end.

%% Check all instructions `i..lim-1` in `iv` are safe to speculate into `b1`.
% local
% -spec xa_air_r22_za_iv_ok_p(list(), integer(), integer(), any(), list(), integer(), any(), any(), any(), integer(), any()) -> boolean().
xa_air_r22_za_iv_ok_p(Iv, I, Lim, Fn, Blks, B1, Vt, DefM, Idom, Nb, Rm) ->
    case (I >= Lim) of
        true -> true;
        false -> case (not al_truthy(xa_air_r22_za_inst_ok_p(al_at(Iv, I), Fn, Blks, B1, Vt, DefM, Idom, Nb, Rm))) of
            true -> nil;
            false -> xa_air_r22_za_iv_ok_p(Iv, al_wrap((I + 1)), Lim, Fn, Blks, B1, Vt, DefM, Idom, Nb, Rm)
        end
    end.

%% Extract `v` when `ins` is plain `(= (cnm b1) (l.eq v (i 0)))` with `v` an `i64` var, else `""`.
% local
% -spec xa_air_r22_za_eq0_var(any(), string(), any()) -> string().
xa_air_r22_za_eq0_var(Ins, Cnm, Vt) ->
    Ds = xa_air_inst_dsts(Ins),
    As = xa_air_inst_args(Ins),
    case (al_null(xa_air_inst_attrs(Ins)) andalso
        al_null(xa_air_inst_facts(Ins)) andalso
        (al_str(xa_air_inst_op(Ins)) =:= "l.eq") andalso
        (is_list(Ds) andalso Ds =/= []) andalso
        al_null(al_cdr(Ds)) andalso
        (xa_air_v_dst_name(al_car(Ds)) =:= Cnm) andalso
        (al_str(xa_air_v_dst_type(al_car(Ds))) =:= "b1") andalso
        (xa_list_len(As) =:= 2) andalso
        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
        (al_str(xa_air_v_op_type(al_nth(0, As), Vt)) =:= "i64") andalso
        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
        (xa_air_v_op_arg1(al_nth(1, As)) =:= 0)) of
        true -> xa_air_v_op_arg1(al_nth(0, As));
        false -> ""
    end.

%% Collect elements `i..lim-1` of `iv` onto `acc`, replacing `(l.sext (type i64) x_i32)` with `(l.zext (type i64) x_i32)`
%% in-place when its dest equals `ztarget` (and `ztarget` has single use, so x86-64 fuses directly into `op 42`/`135`!).
% local
% -spec xa_air_r22_za_take_z(list(), integer(), integer(), string(), any(), any()) -> any().
xa_air_r22_za_take_z(Iv, I, Lim, Ztarget, Vt, Acc) ->
    case (I >= Lim) of
        true -> Acc;
        false ->
            Ins = al_at(Iv, I),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            Ni = case ((not (Ztarget =:= "")) andalso
                al_null(xa_air_inst_attrs(Ins)) andalso
                al_null(xa_air_inst_facts(Ins)) andalso
                (al_str(xa_air_inst_op(Ins)) =:= "l.sext") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_air_v_dst_name(al_car(Ds)) =:= Ztarget) andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (al_str(xa_air_v_op_type(al_nth(1, As), Vt)) =:= "i32")) of
                true -> xa_air_mk_inst(Ds, "l.zext", As, nil, xa_air_inst_src(Ins), nil);
                false -> Ins
            end,
            xa_air_r22_za_take_z(Iv, al_wrap((I + 1)), Lim, Ztarget, Vt, al_cons(Ni, Acc))
    end.

%% True when `b1` is itself a non-entry continuation of a short-circuit chain targeting `f-op`
%% (sole pred `p0` ends in `(br _ (blk b1) f-op)`), preserving the primary fast filter on `p0`.
% local
% -spec xa_air_r22_za_chained_p(integer(), list(), any(), any()) -> boolean().
xa_air_r22_za_chained_p(B1, Blks, PredsM, FOp) ->
    Ps1 = maps:get(B1, PredsM, nil),
    case (not ((is_list(Ps1) andalso Ps1 =/= []) andalso al_null(al_cdr(Ps1)))) of
        true -> nil;
        false ->
            P0 = al_car(Ps1),
            Tm0 = xa_air_blk_term(al_at(Blks, P0)),
            Tas0 = case (Tm0 =:= nil orelse Tm0 =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm0)
            end,
            ((not (Tm0 =:= nil orelse Tm0 =:= [])) andalso
                (al_str(xa_air_term_op(Tm0)) =:= "br") andalso
                (xa_list_len(Tas0) =:= 3) andalso
                (al_nth(2, Tas0) =:= FOp))
    end.

%% RPO pass collapsing `(v1 == 0) && (v2 == 0)` -> `((v1 | v2) == 0)` across sole-pred pure/in-bounds `B1 -> B2`
%% when `B1` is already a chained arm (`A && B && C` -> `A && ((B | C) == 0)`), rewriting single-use `l.sext(i32)`
%% in-place to zero-extending `l.zext(i32)` so x86-64 emits 1-cycle zero-STLF `op 42`/`op 135`.
% local
% -spec xa_air_r22_za_rpo(any(), any(), list(), any(), any(), any(), any(), any(), any(), any(), integer(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_r22_za_rpo(Rpo, Fn, Blks, Bi, PredsM, Idom, Vt, DefM, UcM, IrefM, Nb, RmEntry, OutRmM, Edits, Merged, Fid, Chg) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_r2_apply_edits(Blks, 0, Nb, Edits, nil);
    false -> Blks
end, Chg);
        false ->
            B1 = al_car(Rpo),
            Blk1 = al_at(Blks, B1),
            Iv1 = xa_air_blk_insts(Blk1),
            N1 = al_len(Iv1),
            RmIn = case (B1 =:= 0) of
                true -> RmEntry;
                false -> xa_air_r20_rf_edge_rm(B1, Blks, Bi, PredsM, DefM, Vt, OutRmM, Idom)
            end,
            Rm0 = xa_air_r18rf_seed_params(xa_air_blk_params(Blk1), RmIn),
            Tm1 = xa_air_blk_term(Blk1),
            Tas1 = case (Tm1 =:= nil orelse Tm1 =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm1)
            end,
            Ok1 = case (not maps:is_key(B1, Merged)) of
                true ->
                    case (N1 >= 1) of
                        true ->
                            case (not (Tm1 =:= nil orelse Tm1 =:= [])) of
                                true ->
                                    case (al_str(xa_air_term_op(Tm1)) =:= "br") of
                                        true ->
                                            case (xa_list_len(Tas1) =:= 3) of
                                                true ->
                                                    case (xa_air_v_op_tag(al_nth(0, Tas1)) =:= var) of
                                                        true ->
                                                            case (xa_air_v_op_tag(al_nth(1, Tas1)) =:= 'blk-ref') of
                                                                true ->
                                                                    case al_null(xa_air_v_op_arg2(al_nth(1, Tas1))) of
                                                                        true ->
                                                                            case (xa_air_v_op_tag(al_nth(2, Tas1)) =:= 'blk-ref') of
                                                                                true ->
                                                                                    xa_air_r22_za_chained_p(B1, Blks, PredsM, al_nth(2, Tas1));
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
            end,
            C1nm = case al_truthy(Ok1) of
                true -> xa_air_v_op_arg1(al_nth(0, Tas1));
                false -> ""
            end,
            V1nm = case (al_truthy(Ok1) andalso (maps:get(C1nm, UcM, nil) =:= 1)) of
                true -> xa_air_r22_za_eq0_var(al_at(Iv1, al_wrap((N1 - 1))), C1nm, Vt);
                false -> ""
            end,
            B2 = case (not (V1nm =:= "")) of
                true -> maps:get(al_str(xa_air_v_op_arg1(al_nth(1, Tas1))), Bi, nil);
                false -> nil
            end,
            Ps2 = case (B2 =:= nil orelse B2 =:= []) of
                true -> nil;
                false -> maps:get(B2, PredsM, nil)
            end,
            Blk2 = case ((not (B2 =:= nil orelse B2 =:= [])) andalso
                (not (B2 =:= B1)) andalso
                (not maps:is_key(B2, Merged)) andalso
                (is_list(Ps2) andalso Ps2 =/= []) andalso
                al_null(al_cdr(Ps2)) andalso
                (al_car(Ps2) =:= B1)) of
                true -> al_at(Blks, B2);
                false -> nil
            end,
            B2nm = case (Blk2 =:= nil orelse Blk2 =:= []) of
                true -> "";
                false -> al_str(xa_air_blk_name(Blk2))
            end,
            Iv2 = case (Blk2 =:= nil orelse Blk2 =:= []) of
                true -> nil;
                false -> xa_air_blk_insts(Blk2)
            end,
            N2 = case (Iv2 =:= nil orelse Iv2 =:= []) of
                true -> 0;
                false -> al_len(Iv2)
            end,
            Tm2 = case (Blk2 =:= nil orelse Blk2 =:= []) of
                true -> nil;
                false -> xa_air_blk_term(Blk2)
            end,
            Tas2 = case (Tm2 =:= nil orelse Tm2 =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm2)
            end,
            Ok2 = ((not (Blk2 =:= nil orelse Blk2 =:= [])) andalso
                al_null(xa_air_blk_params(Blk2)) andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk2), "handler"))) andalso
                (not maps:is_key(B2nm, IrefM)) andalso
                (N2 >= 1) andalso
                (N2 =< 4) andalso
                (not (Tm2 =:= nil orelse Tm2 =:= [])) andalso
                (al_str(xa_air_term_op(Tm2)) =:= "br") andalso
                (xa_list_len(Tas2) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Tas2)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Tas2)) =:= 'blk-ref') andalso
                (al_nth(2, Tas2) =:= al_nth(2, Tas1)) andalso
                (not (al_str(xa_air_v_op_arg1(al_nth(1, Tas2))) =:= B2nm))),
            C2nm = case al_truthy(Ok2) of
                true -> xa_air_v_op_arg1(al_nth(0, Tas2));
                false -> ""
            end,
            V2nm = case (al_truthy(Ok2) andalso (maps:get(C2nm, UcM, nil) =:= 1)) of
                true -> xa_air_r22_za_eq0_var(al_at(Iv2, al_wrap((N2 - 1))), C2nm, Vt);
                false -> ""
            end,
            Fire = case (not (V2nm =:= "")) of
                true ->
                    xa_air_r22_za_iv_ok_p(Iv2, 0, al_wrap((N2 - 1)), Fn, Blks, B1, Vt, DefM, Idom, Nb, Rm0);
                false -> nil
            end,
            case (not al_truthy(Fire)) of
                true ->
                    xa_air_r22_za_rpo(
                        al_cdr(Rpo),
                        Fn,
                        Blks,
                        Bi,
                        PredsM,
                        Idom,
                        Vt,
                        DefM,
                        UcM,
                        IrefM,
                        Nb,
                        RmEntry,
                        al_put(OutRmM, B1, Rm0),
                        Edits,
                        Merged,
                        Fid,
                        Chg
                    );
                false ->
                    Src2 = xa_air_inst_src(al_at(Iv2, al_wrap((N2 - 1)))),
                    Z1 = case (maps:get(V1nm, UcM, nil) =:= 1) of
                        true -> V1nm;
                        false -> ""
                    end,
                    Z2 = case (maps:get(V2nm, UcM, nil) =:= 1) of
                        true -> V2nm;
                        false -> ""
                    end,
                    P1 = xa_air_r22_za_take_z(Iv1, 0, al_wrap((N1 - 1)), Z1, Vt, nil),
                    P2 = xa_air_r22_za_take_z(Iv2, 0, al_wrap((N2 - 1)), Z2, Vt, P1),
                    Fr = xa_air_opt_fresh_var("_r22zo_", Fid, Vt),
                    Ornm = al_car(Fr),
                    Fid1 = al_cdr(Fr),
                    IOr = xa_air_mk_inst([[Ornm, "i64"]], "l.or", [[var, V1nm], [var, V2nm]], nil, Src2, nil),
                    IEq = xa_air_mk_inst([[C2nm, "b1"]], "l.eq", [[var, Ornm], ['imm-i', 0]], nil, Src2, nil),
                    Niv1 = xa_air_list_to_vec(lists:reverse([IEq | al_cons(IOr, P2)])),
                    Nb1 = xa_air_mk_blk(B1, xa_air_blk_name(Blk1), xa_air_blk_params(Blk1), Niv1, Tm2, xa_air_blk_attrs(Blk1)),
                    xa_air_r22_za_rpo(
                        al_cdr(Rpo),
                        Fn,
                        Blks,
                        Bi,
                        PredsM,
                        Idom,
                        Vt,
                        DefM,
                        UcM,
                        IrefM,
                        Nb,
                        RmEntry,
                        al_put(OutRmM, B1, Rm0),
                        al_put(Edits, B1, Nb1),
                        al_put(al_put(Merged, B1, true), B2, true),
                        Fid1,
                        true
                    )
            end
    end.

%% General-purpose AIR-L branchless zero-and pass: collapses `(v1 == 0) && (v2 == 0)` -> `((v1 | v2) == 0)` when
%% `B2` contains only pure ALU/cast or proven-in-bounds `i32-vec` loads (up to `rem` rounds).
% local
% -spec xa_air_r22_za_rounds(any(), integer()) -> any().
xa_air_r22_za_rounds(Fn, Rem) ->
    case ((Rem =< 0) orelse (not al_truthy(xa_air_opt_loop_enabled_p(Fn)))) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            Vt = xa_air_fn_valtbl(Fn),
            Bi = xa_air_fn_blkidx(Fn),
            Pri = xa_air_opt_blks_pri(Blks, Bi),
            PredsM = al_nth(0, Pri),
            Rpo = al_nth(1, Pri),
            Idom = al_nth(2, Pri),
            case (not (xa_list_len(Rpo) =:= Nb)) of
                true -> Fn;
                false ->
                    DefM = al_nth(0, xa_air_r1_scan_blks(Blks, 0, Nb, #{}, #{}, #{}, #{})),
                    UcM = xa_air_opt_count_uses_blks(Blks, 0, Nb, #{}),
                    IrefM = xa_air_r22_iref_blks(Blks, 0, Nb, #{}),
                    Rm0 = xa_air_r18rf_seed_params(xa_air_fn_params(Fn), #{}),
                    R = xa_air_r22_za_rpo(
                        Rpo,
                        Fn,
                        Blks,
                        Bi,
                        PredsM,
                        Idom,
                        Vt,
                        DefM,
                        UcM,
                        IrefM,
                        Nb,
                        Rm0,
                        #{},
                        #{},
                        #{},
                        0,
                        nil
                    ),
                    case (not al_truthy(al_cdr(R))) of
                        true -> Fn;
                        false ->
                            xa_air_r22_za_rounds(
                                xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn, al_car(R)))),
                                al_wrap((Rem - 1))
                            )
                    end
            end
    end.

%% General-purpose AIR-L R22 pass: dominated `l.eq`/`l.ne` folding, `(l.sub x C) == 0 -> x == C`,
%% 61-bit all-`sar-3` loop-param unbox, alias-free self-store DSE / forwarding, and branchless zero-and collapse.
xa_air_opt_r22_fn(Fn) ->
    F1 = case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            Vt = xa_air_fn_valtbl(Fn),
            Bi = xa_air_fn_blkidx(Fn),
            Pri = xa_air_opt_blks_pri(Blks, Bi),
            PredsM = al_nth(0, Pri),
            Rpo = al_nth(1, Pri),
            Idom = al_nth(2, Pri),
            case (not (xa_list_len(Rpo) =:= Nb)) of
                true -> Fn;
                false ->
                    DefM = al_nth(0, xa_air_r1_scan_blks(Blks, 0, Nb, #{}, #{}, #{}, #{})),
                    HrefM = xa_air_r18_href_blks(Blks, 0, Nb, #{}),
                    IrefM = xa_air_r22_iref_blks(Blks, 0, Nb, #{}),
                    S610 = xa_air_r22_s61_blks(Blks, 0, Nb, Vt, xa_air_r22_seed_s61_ps(xa_air_fn_params(Fn), #{})),
                    S61M = xa_air_r22_s61_params(Blks, 0, Nb, IrefM, S610),
                    R = xa_air_r22_rpo(Rpo, Blks, Bi, PredsM, Idom, Vt, DefM, HrefM, IrefM, S61M, Nb, #{}, #{}, #{}, nil),
                    case (not al_truthy(al_nth(2, R))) of
                        true -> Fn;
                        false ->
                            B1 = case (al_len(al_nth(1, R)) =:= 0) of
                                true -> al_nth(0, R);
                                false -> xa_air_opt_apply_subst_blks(al_nth(0, R), 0, Nb, al_nth(1, R), nil)
                            end,
                            Nf = xa_air_opt_rebuild_fn(Fn, B1),
                            xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(Nf))
                    end
            end
    end,
    xa_air_r22_za_rounds(F1, 2).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

